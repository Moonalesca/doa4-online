// PC SETTINGS and QUIT GAME on MODE SELECT. See doa4_mode_select.h.
//
// The cut columns below were read off the captions file's image 3 (spr.afs entry 5): each word is a row of letters whose
// bright cores are 1-4 columns apart, joined by their dark outlines, with a soft shadow under them. A letter is cut in the
// middle of the outline on either side of it, so letters from different words join outline to outline; a word ends with
// the 7 columns after the last S of SETTINGS (its outline and shadow up to the middle of the gap before VERSUS). Only
// integer arithmetic and IEEE + - * / sqrt on doubles (the picture), so two PCs compose the same bytes.

#include "doa4_mode_select.h"

#include <algorithm>
#include <array>
#include <atomic>
#include <bit>
#include <cmath>
#include <cstring>
#include <limits>
#include <map>
#include <mutex>
#include <tuple>

namespace doa4::mode_select {

namespace {

// ---- XPR2 ----

uint32_t Be32(const std::vector<uint8_t>& b, size_t at) {
  return uint32_t(b[at]) << 24 | uint32_t(b[at + 1]) << 16 | uint32_t(b[at + 2]) << 8 | b[at + 3];
}

// Xenos 2D tiling (as title_word::TiledOffset). log_bpp: 0 for k_8 texels, 2 for 8888 palette entries.
uint32_t Tiled(uint32_t x, uint32_t y, uint32_t width, uint32_t log_bpp) {
  const uint32_t aligned = (width + 31) & ~31u;
  const uint32_t macro = ((x >> 5) + (y >> 5) * (aligned >> 5)) << (log_bpp + 7);
  const uint32_t micro = ((x & 7) + ((y & 6) << 2)) << log_bpp;
  const uint32_t offset = macro + ((micro & ~15u) << 1) + (micro & 15) + ((y & 8) << (3 + log_bpp)) + ((y & 1) << 4);
  const uint32_t element = (((offset & ~511u) << 3) + ((offset & 448) << 2) + (offset & 63) + ((y & 16) << 7) +
                            (((((y & 8) >> 2) + (x >> 3)) & 3) << 6)) >>
                           log_bpp;
  return element << log_bpp;
}

constexpr uint32_t kFormatK8 = 2, kFormat8888 = 6;

// The file offset of the index-th TX2D's texels, checked to be the format and size measured.
// swap: the fetch constant's endian field (0 for the k_8 images, 2 = 8-in-32 for their palettes, whose bytes then read
// A R G B in the file as the title word's do).
std::optional<size_t> FindTexture(const std::vector<uint8_t>& b, uint32_t index, uint32_t format, uint32_t swap,
                                  uint32_t width, uint32_t height, std::string* why) {
  if (b.size() < 16 || std::memcmp(b.data(), "XPR2", 4) != 0) {
    *why = "not an XPR2 file";
    return std::nullopt;
  }
  const uint64_t header = Be32(b, 4), data = Be32(b, 8), count = Be32(b, 12), header_end = 12 + header;
  if (header_end + data != b.size()) {
    *why = "its header and data sizes do not add up to the file's size";
    return std::nullopt;
  }
  const uint32_t log_bpp = format == kFormat8888 ? 2 : 0;
  uint32_t seen = 0;
  for (uint64_t i = 0; i < count && 16 + 16 * i + 16 <= header_end; ++i) {
    const size_t entry = size_t(16 + 16 * i);
    if (std::memcmp(b.data() + entry, "TX2D", 4) != 0) continue;
    if (seen++ != index) continue;
    const uint64_t at = 12 + uint64_t(Be32(b, entry + 4)), size = Be32(b, entry + 8);
    const std::string name = "texture " + std::to_string(index);
    if (size < 24 || at + size > header_end) {
      *why = name + "'s descriptor runs past the header";
      return std::nullopt;
    }
    uint32_t fc[6];
    for (int w = 0; w < 6; ++w) fc[w] = Be32(b, size_t(at + size - 24 + 4 * w));
    const uint32_t tex_w = (fc[2] & 0x1FFF) + 1, tex_h = ((fc[2] >> 13) & 0x1FFF) + 1;
    if ((fc[1] & 0x3F) != format) {
      *why = name + " is format " + std::to_string(fc[1] & 0x3F) + ", not " + std::to_string(format);
    } else if (((fc[1] >> 6) & 3) != swap) {
      *why = name + " has byte swap " + std::to_string((fc[1] >> 6) & 3) + ", not " + std::to_string(swap);
    } else if (tex_w != width || tex_h != height) {
      *why = name + " is " + std::to_string(tex_w) + "x" + std::to_string(tex_h) + ", not " + std::to_string(width) +
             "x" + std::to_string(height);
    } else if ((fc[0] >> 31) == 0) {
      *why = name + " is not tiled";
    } else if ((fc[5] & 0xFFFFF000u) != 0) {
      *why = name + " has mip levels stored";
    } else {
      uint64_t extent = 0;
      for (uint32_t y = 0; y < height; ++y) {
        for (uint32_t x = 0; x < width; ++x) extent = std::max<uint64_t>(extent, Tiled(x, y, width, log_bpp));
      }
      extent += uint64_t(1) << log_bpp;
      if (uint64_t(fc[1] & 0xFFFFF000u) + extent > data) {
        *why = name + "'s texels run past the data section";
      } else {
        return size_t(header_end + (fc[1] & 0xFFFFF000u));
      }
    }
    return std::nullopt;
  }
  *why = "it has no texture " + std::to_string(index);
  return std::nullopt;
}

struct Rgba {
  uint8_t r = 0, g = 0, b = 0, a = 0;
};

// A k_8 image with its palette, read from a file (linear indices, row by row).
struct Paletted {
  uint32_t width = 0, height = 0;
  size_t texels = 0;  // file offset (tiled)
  std::vector<uint8_t> index;
  std::array<Rgba, 256> palette{};
};

std::optional<Paletted> ReadPaletted(const std::vector<uint8_t>& b, uint32_t image_texture, uint32_t width,
                                     uint32_t height, std::string* why) {
  const std::optional<size_t> texels = FindTexture(b, image_texture, kFormatK8, 0, width, height, why);
  if (!texels) return std::nullopt;
  const std::optional<size_t> pal = FindTexture(b, image_texture + 1, kFormat8888, 2, 256, 1, why);
  if (!pal) return std::nullopt;
  Paletted p;
  p.width = width;
  p.height = height;
  p.texels = *texels;
  p.index.resize(size_t(width) * height);
  for (uint32_t y = 0; y < height; ++y) {
    for (uint32_t x = 0; x < width; ++x) p.index[size_t(y) * width + x] = b[*texels + Tiled(x, y, width, 0)];
  }
  for (uint32_t i = 0; i < 256; ++i) {
    const size_t at = *pal + Tiled(i, 0, 256, 2);
    p.palette[i] = Rgba{b[at + 1], b[at + 2], b[at + 3], b[at]};  // ARGB in the file
  }
  return p;
}

bool Clear(const Paletted& p, uint32_t x0, uint32_t y0, uint32_t w, uint32_t h) {
  for (uint32_t y = y0; y < y0 + h; ++y) {
    for (uint32_t x = x0; x < x0 + w; ++x) {
      if (p.palette[p.index[size_t(y) * p.width + x]].a != 0) return false;
    }
  }
  return true;
}

// The nearest palette entry to a premultiplied colour (r, g, b already times a / 255), alpha weighted like a channel.
class Nearest {
 public:
  explicit Nearest(const std::array<Rgba, 256>& palette) : palette_(palette) {
    for (uint32_t i = 0; i < 256 && clear_ < 0; ++i) {
      if (palette[i].a == 0) clear_ = int(i);
    }
  }
  int clear() const { return clear_; }
  uint8_t Pick(int r, int g, int b, int a) {
    if (a == 0) return uint8_t(clear_);
    const uint32_t key = uint32_t(r) << 24 | uint32_t(g) << 16 | uint32_t(b) << 8 | uint32_t(a);
    auto it = cache_.find(key);
    if (it != cache_.end()) return it->second;
    int64_t best = std::numeric_limits<int64_t>::max();
    uint8_t pick = uint8_t(clear_);
    for (uint32_t k = 0; k < 256; ++k) {
      const Rgba& q = palette_[k];
      if (q.a == 0) continue;
      const int qr = q.r * q.a / 255, qg = q.g * q.a / 255, qb = q.b * q.a / 255;
      const int64_t dr = r - qr, dg = g - qg, db = b - qb, da = a - q.a;
      const int64_t score = dr * dr + dg * dg + db * db + 2 * da * da;
      if (score < best) {
        best = score;
        pick = uint8_t(k);
      }
    }
    cache_.emplace(key, pick);
    return pick;
  }

 private:
  const std::array<Rgba, 256>& palette_;
  int clear_ = -1;
  std::map<uint32_t, uint8_t> cache_;
};

void WriteIndex(std::vector<uint8_t>* xpr, const Paletted& p, uint32_t x, uint32_t y, uint8_t v) {
  (*xpr)[p.texels + Tiled(x, y, p.width, 0)] = v;
}

// ---- The labels ----

constexpr uint32_t kCaptionImage = 6;  // texture 6 (image 3), its palette texture 7
constexpr uint32_t kCaptionSize = 512;

struct Piece {
  uint32_t band, x0, x1;  // rows band*32 .. +32, columns x0 .. x1
};
// QUIT GAME: Q U I of QUICK, T of STORY (shaded as the I before it: SETTINGS' Ts are brighter), the end of SETTINGS,
// G A of GALLERY (with the gap before it), M E of TIME (with the end of the word).
constexpr std::array<Piece, 5> kQuitPieces = {{{8, 0, 66}, {0, 30, 53}, {0, 316, 323}, {3, 299, 355}, {1, 38, 96}}};
// PC SETTINGS: P of PLAYER (with the start of the word), C of QUICK, the end of SETTINGS, SETTINGS (with the gap before it).
constexpr std::array<Piece, 4> kPcPieces = {{{14, 0, 30}, {8, 66, 89}, {0, 316, 323}, {0, 134, 323}}};

template <size_t N>
std::vector<uint8_t> Cut(const Paletted& p, const std::array<Piece, N>& pieces, uint32_t* width) {
  uint32_t w = 0;
  for (const Piece& c : pieces) w += c.x1 - c.x0;
  std::vector<uint8_t> out(size_t(w) * kLabelHeight);
  uint32_t pen = 0;
  for (const Piece& c : pieces) {
    for (uint32_t y = 0; y < kLabelHeight; ++y) {
      for (uint32_t x = c.x0; x < c.x1; ++x) {
        out[size_t(y) * w + pen + (x - c.x0)] = p.index[size_t(c.band * kLabelHeight + y) * p.width + x];
      }
    }
    pen += c.x1 - c.x0;
  }
  *width = w;
  return out;
}

// A label narrowed to `to` columns: each output column averages the source columns it covers (premultiplied, exact
// integer weights), then takes the nearest palette entry.
std::vector<uint8_t> Narrow(const std::vector<uint8_t>& label, uint32_t from, uint32_t to, const Paletted& p) {
  Nearest nearest(p.palette);
  std::vector<uint8_t> out(size_t(to) * kLabelHeight);
  for (uint32_t y = 0; y < kLabelHeight; ++y) {
    for (uint32_t i = 0; i < to; ++i) {
      // Output column i covers [i * from, (i + 1) * from) in units where a source column is `to` wide.
      const uint64_t lo = uint64_t(i) * from, hi = lo + from;
      int64_t r = 0, g = 0, b = 0, a = 0;
      for (uint32_t k = uint32_t(lo / to); k < from && uint64_t(k) * to < hi; ++k) {
        const uint64_t s0 = std::max<uint64_t>(lo, uint64_t(k) * to), s1 = std::min<uint64_t>(hi, uint64_t(k + 1) * to);
        if (s1 <= s0) continue;
        const int64_t wgt = int64_t(s1 - s0);
        const Rgba& c = p.palette[label[size_t(y) * from + k]];
        r += wgt * (c.r * c.a / 255);
        g += wgt * (c.g * c.a / 255);
        b += wgt * (c.b * c.a / 255);
        a += wgt * c.a;
      }
      const int64_t d = from;
      out[size_t(y) * to + i] =
          nearest.Pick(int((r + d / 2) / d), int((g + d / 2) / d), int((b + d / 2) / d), int((a + d / 2) / d));
    }
  }
  return out;
}

// ---- The pictures ----

constexpr uint32_t kPictureImage = 34;  // texture 34 (image 17, 512x512), its palette texture 35
constexpr uint32_t kPictureFileSize = 512;
constexpr int kSs = 4;

enum class Mark { kPower, kGear };

// Whether (x, y) is on the power symbol: a ring open at the top and a bar through the opening, rounded at both ends.
bool OnPower(double x, double y) {
  const double px = x - 64.0, py = y - 68.0;
  const double pd = std::sqrt(px * px + py * py);
  bool mark = pd >= 20.0 && pd <= 31.0 && !(py < 0.0 && std::fabs(px) < -py * 0.62);
  if (x >= 59.0 && x <= 69.0 && y >= 29.0 && y <= 64.0) mark = true;
  for (const double end : {29.0, 64.0}) {
    if ((x - 64.0) * (x - 64.0) + (y - end) * (y - end) <= 25.0) mark = true;
  }
  return mark;
}

// Whether (x, y) is on the gear: eight teeth around a wheel with a round hole.
bool OnGear(double x, double y) {
  constexpr double kPi = 3.14159265358979323846;
  const double gx = x - 64.0, gy = y - 64.0;
  const double d = std::sqrt(gx * gx + gy * gy);
  if (d < 12.0 || d > 35.0) return false;
  if (d <= 26.0) return true;
  // The angle in eighths of a turn, offset so a tooth points straight up; a tooth covers the middle 44% of an eighth.
  double t = (std::atan2(gy, gx) + kPi / 2.0) / (2.0 * kPi) * 8.0 + 0.5;
  t -= std::floor(t);
  return std::fabs(t - 0.5) < 0.22;
}

// One sample of a picture at (x, y) in its 128-pixel square: luminance and coverage (0 or 255).
void Sample(Mark which, double x, double y, double* lum, int* alpha) {
  const double dx = x - 64.0, dy = y - 64.0;
  const double d = std::sqrt(dx * dx + dy * dy);
  *alpha = 255;
  if (d > 62.0) {
    *alpha = 0;
    *lum = 0;
    return;
  }
  if (d > 58.0) {  // the rim: lighter at the top, as the game's round badges
    *lum = 170.0 - 50.0 * (y / 128.0);
    return;
  }
  if (d > 54.0) {  // the black ring
    *lum = 16.0;
    return;
  }
  // The disc: white towards the top left, grey at the far edge.
  const double hx = x - 50.0, hy = y - 46.0;
  double l = 252.0 - 150.0 * (hx * hx + hy * hy) / (70.0 * 70.0);
  if (which == Mark::kPower ? OnPower(x, y) : OnGear(x, y)) {
    const double g = std::clamp((x - 40.0) / 60.0, 0.0, 1.0);
    l = 18.0 + 24.0 * (1.0 - g);
  }
  *lum = l;
}

std::vector<uint8_t> PictureRgba(Mark which) {
  std::vector<uint8_t> out(size_t(kPictureSize) * kPictureSize * 4);
  for (uint32_t y = 0; y < kPictureSize; ++y) {
    for (uint32_t x = 0; x < kPictureSize; ++x) {
      double lum_sum = 0;
      int alpha_sum = 0;
      for (int j = 0; j < kSs; ++j) {
        for (int i = 0; i < kSs; ++i) {
          double lum = 0;
          int alpha = 0;
          Sample(which, x + (i + 0.5) / kSs, y + (j + 0.5) / kSs, &lum, &alpha);
          lum_sum += lum * alpha;
          alpha_sum += alpha;
        }
      }
      const int a = (alpha_sum + kSs * kSs / 2) / (kSs * kSs);
      const int l = alpha_sum == 0 ? 0 : std::clamp(int(std::floor(lum_sum / alpha_sum + 0.5)), 0, 255);
      uint8_t* p = &out[(size_t(y) * kPictureSize + x) * 4];
      p[0] = p[1] = p[2] = uint8_t(l);
      p[3] = uint8_t(a);
    }
  }
  return out;
}

}  // namespace

std::vector<uint8_t> QuitPictureRgba() { return PictureRgba(Mark::kPower); }
std::vector<uint8_t> PcPictureRgba() { return PictureRgba(Mark::kGear); }

std::string ComposeLabels(std::vector<uint8_t>* xpr, uint32_t* quit_width, uint32_t* pc_width) {
  std::string why;
  const std::optional<Paletted> p = ReadPaletted(*xpr, kCaptionImage, kCaptionSize, kCaptionSize, &why);
  if (!p) return "image 3: " + why;
  Nearest probe(p->palette);
  if (probe.clear() < 0) return "image 3's palette has no clear entry";
  uint32_t qw = 0, pw = 0;
  const std::vector<uint8_t> quit = Cut(*p, kQuitPieces, &qw);
  std::vector<uint8_t> pc = Cut(*p, kPcPieces, &pw);
  if (qw > kCaptionSize - kQuitLabelX) return "QUIT GAME is " + std::to_string(qw) + " columns, wider than its cell";
  if (!Clear(*p, kQuitLabelX, kQuitLabelY, qw, kLabelHeight) ||
      !Clear(*p, kPcLabelX, kPcLabelY, kPcLabelWidth, kLabelHeight)) {
    return "the cells right of RANKED MATCH and PLAYER MATCH are not empty";
  }
  const uint32_t pc_cell = std::min(pw, kPcLabelWidth);
  if (pw > kPcLabelWidth) pc = Narrow(pc, pw, kPcLabelWidth, *p);
  for (uint32_t y = 0; y < kLabelHeight; ++y) {
    for (uint32_t x = 0; x < qw; ++x) WriteIndex(xpr, *p, kQuitLabelX + x, kQuitLabelY + y, quit[size_t(y) * qw + x]);
    for (uint32_t x = 0; x < pc_cell; ++x) WriteIndex(xpr, *p, kPcLabelX + x, kPcLabelY + y, pc[size_t(y) * pc_cell + x]);
  }
  *quit_width = qw;
  *pc_width = pw;
  return {};
}

std::string DrawPictures(std::vector<uint8_t>* xpr) {
  std::string why;
  const std::optional<Paletted> p = ReadPaletted(*xpr, kPictureImage, kPictureFileSize, kPictureFileSize, &why);
  if (!p) return "image 17: " + why;
  if (!Clear(*p, kPictureX, kPictureY, kPictureSize, kPictureSize)) return "image 17's cell for the quit picture is not empty";
  if (!Clear(*p, kPcPictureX, kPcPictureY, kPictureSize, kPictureSize)) return "image 17's cell for the gear is not empty";
  Nearest nearest(p->palette);
  if (nearest.clear() < 0) return "image 17's palette has no clear entry";
  for (const auto& [rgba, x0, y0] : {std::tuple{QuitPictureRgba(), kPictureX, kPictureY},
                                      std::tuple{PcPictureRgba(), kPcPictureX, kPcPictureY}}) {
    for (uint32_t y = 0; y < kPictureSize; ++y) {
      for (uint32_t x = 0; x < kPictureSize; ++x) {
        const uint8_t* c = &rgba[(size_t(y) * kPictureSize + x) * 4];
        const uint8_t v = nearest.Pick(c[0] * c[3] / 255, c[1] * c[3] / 255, c[2] * c[3] / 255, c[3]);
        WriteIndex(xpr, *p, x0 + x, y0 + y, v);
      }
    }
  }
  return {};
}

namespace {

class OverlayAsSource final : public afs::Source {
 public:
  explicit OverlayAsSource(std::shared_ptr<const afs::Overlay> overlay) : overlay_(std::move(overlay)) {}
  uint64_t size() const override { return overlay_->size(); }
  bool Read(uint64_t offset, void* dst, size_t n) const override { return overlay_->Read(offset, dst, n); }

 private:
  std::shared_ptr<const afs::Overlay> overlay_;
};

}  // namespace

Art BuildArtFrom(std::shared_ptr<const afs::Source> spr, std::string* error) {
  Art art;
  error->clear();
  if (!spr) {
    *error = std::string("cannot open ") + kSprArchive + " in the game folder";
    return art;
  }
  std::string why;
  const std::optional<afs::Toc> toc = afs::ReadToc(*spr, &why);
  if (!toc) {
    *error = std::string(kSprArchive) + ": " + why;
    return art;
  }
  if (toc->count <= kSprPicturesW) {
    *error = std::string(kSprArchive) + " has only " + std::to_string(toc->count) + " entries";
    return art;
  }
  std::vector<afs::Replacement> replacements;
  for (const uint32_t entry : {kSprCaptions, kSprPicturesN, kSprPicturesW}) {
    const std::string name = std::string(kSprArchive) + " entry " + std::to_string(entry);
    std::vector<uint8_t> bytes(toc->sizes[entry]);
    if (!spr->Read(toc->offsets[entry], bytes.data(), bytes.size())) {
      *error = name + ": cannot be read";
      return art;
    }
    why = entry == kSprCaptions ? ComposeLabels(&bytes, &art.quit_label_width, &art.pc_label_width)
                                : DrawPictures(&bytes);
    if (!why.empty()) {
      *error = name + ": " + why;
      return art;
    }
    replacements.push_back(afs::Replacement{entry, std::make_shared<afs::MemorySource>(std::move(bytes))});
  }
  art.overlay = afs::Overlay::Build(std::move(spr), std::move(replacements), error);
  return art;
}

Art BuildArt(const std::filesystem::path& game_root, std::shared_ptr<const afs::Overlay> over, std::string* error) {
  std::shared_ptr<const afs::Source> spr;
  if (over) {
    spr = std::make_shared<OverlayAsSource>(std::move(over));
  } else {
    spr = afs::FileSource::Open(game_root / kSprArchive);
  }
  return BuildArtFrom(std::move(spr), error);
}

std::string FilesLine(const afs::Overlay* overlay) {
  const std::string none = "mode-select=none\n";
  if (!overlay) return none;
  uint64_t hash = 0xCBF29CE484222325ull;  // FNV-1a 64 over the three files as served
  for (const uint32_t entry : {kSprCaptions, kSprPicturesN, kSprPicturesW}) {
    std::vector<uint8_t> bytes(size_t(overlay->entry_size(entry)));
    if (!overlay->Read(overlay->entry_offset(entry), bytes.data(), bytes.size())) return none;
    for (const uint8_t b : bytes) {
      hash ^= b;
      hash *= 0x100000001B3ull;
    }
  }
  static constexpr char kHex[] = "0123456789abcdef";
  std::string line = "mode-select=";
  for (int shift = 60; shift >= 0; shift -= 4) line += kHex[(hash >> shift) & 15];
  return line + "\n";
}

// ---- The guest ----

namespace {

void Write32(const GuestBytes& guest, uint32_t address, uint32_t value) {
  if (guest.write_be32) {
    guest.write_be32(address, value);
    return;
  }
  for (int i = 0; i < 4; ++i) guest.Write(address + i, uint8_t(value >> (24 - 8 * i)));
}

void Put32(std::vector<uint8_t>* b, size_t at, uint32_t v) {
  for (int i = 0; i < 4; ++i) (*b)[at + i] = uint8_t(v >> (24 - 8 * i));
}

Record ReadRecord(const GuestBytes& guest, uint32_t table, uint32_t index) {
  uint16_t w[6];
  for (uint32_t i = 0; i < 6; ++i) {
    const uint32_t at = table + kRecordSize * index + 2 * i;
    w[i] = uint16_t(uint16_t(guest.Read(at)) << 8 | guest.Read(at + 1));
  }
  return Record{w[0], w[1], w[2], w[3], w[4], w[5]};
}

void WriteRecord(const GuestBytes& guest, uint32_t table, uint32_t index, const Record& r) {
  const uint16_t w[6] = {r.x0, r.y0, r.x1, r.y1, r.sheet, r.image};
  for (uint32_t i = 0; i < 6; ++i) {
    const uint32_t at = table + kRecordSize * index + 2 * i;
    guest.Write(at, uint8_t(w[i] >> 8));
    guest.Write(at + 1, uint8_t(w[i]));
  }
}

struct GameItem {
  uint32_t mode, caption;
};
// The game's 14 items as default.xex (Rev1) holds them: STORY, TIME ATTACK, SURVIVAL, TEAM BATTLE, VERSUS, SPARRING,
// SETTINGS, WATCH, ALBUM, MOVIE THEATER, RANKING, USER PROFILES, BATTLE VIEWER, DOA ONLINE.
constexpr std::array<GameItem, kGameItems> kGameItemList = {{{0, 0x40002}, {1, 0x40005}, {2, 0x40006}, {3, 0x40009},
                                                             {4, 0x4000a}, {5, 0x4000e}, {8, 0x40003}, {6, 0x4000c},
                                                             {13, 0x40013}, {9, 0x4000f}, {12, 0x40011}, {11, 0x40004},
                                                             {7, 0x4000b}, {10, 0x4000d}}};
constexpr uint32_t kSettingsItem = 6;  // PC SETTINGS takes its scene bytes (+4)

// The caption records the labels are cut from (and the two beside the new cells), as measured.
struct KnownRecord {
  uint32_t index;
  Record record;
};
constexpr std::array<KnownRecord, 6> kKnownCaptions = {{
    {0x03, {134, 0, 320, 32, 4, 3}},    // SETTINGS
    {0x05, {0, 32, 254, 64, 4, 3}},     // TIME ATTACK
    {0x08, {239, 96, 479, 128, 4, 3}},  // CG GALLERY
    {0x1c, {0, 256, 256, 288, 4, 3}},   // QUICK MATCH
    {0x14, {0, 416, 298, 448, 4, 3}},   // RANKED MATCH
    {0x15, {0, 448, 292, 480, 4, 3}},   // PLAYER MATCH
}};
constexpr KnownRecord kKnownPicture = {0x0c, {0, 0, 128, 128, 5, 12}};  // the computer (USER PROFILES)

// The help lines, ja en fr de it es zh-TW ko. Every character of the ja, zh and ko lines is in the game's own strings of
// that language (so in its font); fr, de, it and es use only accents the game's strings of that language use.
const std::array<std::u16string, kLanguages> kPcText = {
    u"このＰＣのグラフィック、サウンド、ゲー"
    u"ムの設定を変更します。",
    u"Display, graphics, audio and game settings for this PC.",
    u"Paramètres d’affichage, graphiques, audio et de jeu de ce PC.",
    u"Anzeige-, Grafik-, Audio- und Spieleinstellungen für diesen PC.",
    u"Impostazioni di schermo, grafica, audio e gioco di questo PC.",
    u"Ajustes de pantalla, gráficos, audio y juego de este PC.",
    u"變更這台PC的畫面、音效和遊戲設定。",
    u"이 PC의 화면, 사운드, 게임 설정을 변경합니다.",
};
const std::array<std::u16string, kLanguages> kQuitText = {
    u"ゲームを終了してデスクトップに戻ります"
    u"。",
    u"Quit the game and return to the desktop.",
    u"Quitter le jeu et revenir au bureau.",
    u"Das Spiel beenden und zum Desktop zurückkehren.",
    u"Esci dal gioco e torna al desktop.",
    u"Sal del juego y vuelve al escritorio.",
    u"離開遊戲。",
    u"게임을 종료합니다.",
};

std::atomic<bool> g_installed{false};
std::atomic<uint32_t> g_table{0};
std::array<std::array<std::atomic<uint32_t>, kLanguages>, 2> g_strings{};  // [0] PC SETTINGS, [1] QUIT GAME
std::atomic<uint32_t> g_stretch_bits{std::bit_cast<uint32_t>(1.0f)};
std::mutex g_handler_mutex;
std::function<void(Action)> g_handler;

std::vector<uint8_t> Item(uint32_t mode, uint32_t caption, uint32_t picture, uint32_t help) {
  std::vector<uint8_t> b(kItemSize, 0);
  Put32(&b, 0, mode);
  Put32(&b, 8, caption);
  Put32(&b, 12, picture);
  Put32(&b, 16, picture);
  Put32(&b, 20, help);
  return b;  // +4 (scene bytes) is the SETTINGS item's, copied in UseTable; +24 (state) is the init's to set
}

}  // namespace

std::vector<uint8_t> PcItem() { return Item(kPcMode, kPcCaption, kPcPicture, kPcHelp); }
std::vector<uint8_t> QuitItem() { return Item(kQuitMode, kQuitCaption, kQuitPicture, kQuitHelp); }

Record PcCaptionRecord(uint32_t pc_label_width) {
  return Record{uint16_t(kPcLabelX), uint16_t(kPcLabelY), uint16_t(kPcLabelX + std::min(pc_label_width, kPcLabelWidth)),
                uint16_t(kPcLabelY + kLabelHeight), uint16_t(kCaptionSheet), 3};
}
Record QuitCaptionRecord(uint32_t quit_label_width) {
  return Record{uint16_t(kQuitLabelX), uint16_t(kQuitLabelY), uint16_t(kQuitLabelX + quit_label_width),
                uint16_t(kQuitLabelY + kLabelHeight), uint16_t(kCaptionSheet), 3};
}
Record QuitPictureRecord() {
  return Record{uint16_t(kPictureX), uint16_t(kPictureY), uint16_t(kPictureX + kPictureSize),
                uint16_t(kPictureY + kPictureSize), uint16_t(kPictureSheet), 17};
}
Record PcPictureRecord() {
  return Record{uint16_t(kPcPictureX), uint16_t(kPcPictureY), uint16_t(kPcPictureX + kPictureSize),
                uint16_t(kPcPictureY + kPictureSize), uint16_t(kPictureSheet), 17};
}

std::u16string HelpText(uint32_t id, uint32_t language) {
  if (language >= kLanguages) language = 1;
  if (id == kPcHelp) return kPcText[language];
  if (id == kQuitHelp) return kQuitText[language];
  return {};
}

std::string CheckGuest(const GuestBytes& guest) {
  for (uint32_t i = 0; i < kGameItems; ++i) {
    const uint32_t item = kGameTable + kItemSize * i;
    const uint32_t mode = guest.ReadBe32(item), caption = guest.ReadBe32(item + 8);
    if (mode != kGameItemList[i].mode || caption != kGameItemList[i].caption) {
      return "MODE SELECT's item " + std::to_string(i) + " is mode " + std::to_string(mode) + " with caption " +
             std::to_string(caption) + ", not the one this build knows";
    }
  }
  const uint32_t captions = guest.ReadBe32(kSheetPointers + 4 * kCaptionSheet);
  const uint32_t pictures = guest.ReadBe32(kSheetPointers + 4 * kPictureSheet);
  if (captions != kCaptionTable || pictures != kPictureTable) {
    return "the sprite tables of sheets 4 and 5 are not where this build knows them (another change came first?)";
  }
  for (const KnownRecord& k : kKnownCaptions) {
    if (ReadRecord(guest, kCaptionTable, k.index) != k.record) {
      return "caption record " + std::to_string(k.index) + " is not the one the labels are cut from";
    }
  }
  if (ReadRecord(guest, kPictureTable, kKnownPicture.index) != kKnownPicture.record) {
    return "picture record 12 (the computer) is not the one this build knows";
  }
  return {};
}

std::string Install(const GuestBytes& guest, const AllocFn& alloc, uint32_t quit_label_width, uint32_t pc_label_width) {
  if (g_installed.load(std::memory_order_acquire)) return "already installed";
  if (std::string why = CheckGuest(guest); !why.empty()) return why;
  if (quit_label_width == 0 || kQuitLabelX + quit_label_width > 512) return "no QUIT GAME label";
  if (pc_label_width == 0) return "no PC SETTINGS label";
  // Everything is allocated first, so a failure leaves the game as it was.
  const uint32_t caption_bytes = (kCaptionRecords + 2) * kRecordSize;
  const uint32_t picture_bytes = (kPictureRecords + 2) * kRecordSize;
  const uint32_t caption_table = alloc(caption_bytes);
  const uint32_t picture_table = alloc(picture_bytes);
  const uint32_t items = alloc(kItems * kItemSize);
  uint32_t text_bytes = 0;
  for (uint32_t l = 0; l < kLanguages; ++l) text_bytes += 2 * uint32_t(kPcText[l].size() + kQuitText[l].size() + 2);
  const uint32_t text = alloc(text_bytes);
  if (!caption_table || !picture_table || !items || !text) return "no guest memory for the items";
  // The extended sprite tables: the game's records byte for byte, then ours.
  for (uint32_t i = 0; i < kCaptionRecords * kRecordSize; ++i) guest.Write(caption_table + i, guest.Read(kCaptionTable + i));
  WriteRecord(guest, caption_table, kCaptionRecords, PcCaptionRecord(pc_label_width));
  WriteRecord(guest, caption_table, kCaptionRecords + 1, QuitCaptionRecord(quit_label_width));
  for (uint32_t i = 0; i < kPictureRecords * kRecordSize; ++i) guest.Write(picture_table + i, guest.Read(kPictureTable + i));
  WriteRecord(guest, picture_table, kPictureRecords, QuitPictureRecord());
  WriteRecord(guest, picture_table, kPictureRecords + 1, PcPictureRecord());
  // The item table: the game's items as they are now (UseTable copies them again at every entry to the screen).
  for (uint32_t i = 0; i < kItems * kItemSize; ++i) guest.Write(items + i, 0);
  // The help lines, UTF-16BE with a 0 at the end.
  uint32_t at = text;
  for (uint32_t which = 0; which < 2; ++which) {
    for (uint32_t l = 0; l < kLanguages; ++l) {
      const std::u16string& s = which == 0 ? kPcText[l] : kQuitText[l];
      g_strings[which][l].store(at, std::memory_order_relaxed);
      for (const char16_t c : s) {
        guest.Write(at++, uint8_t(c >> 8));
        guest.Write(at++, uint8_t(c));
      }
      guest.Write(at++, 0);
      guest.Write(at++, 0);
    }
  }
  Write32(guest, kSheetPointers + 4 * kCaptionSheet, caption_table);
  Write32(guest, kSheetPointers + 4 * kPictureSheet, picture_table);
  g_table.store(items, std::memory_order_relaxed);
  g_stretch_bits.store(std::bit_cast<uint32_t>(LabelStretchFor(pc_label_width)), std::memory_order_relaxed);
  g_installed.store(true, std::memory_order_release);
  return {};
}

void ResetForTest() {
  ClosePrompt();
  g_installed.store(false, std::memory_order_release);
  g_table.store(0, std::memory_order_relaxed);
  g_stretch_bits.store(std::bit_cast<uint32_t>(1.0f), std::memory_order_relaxed);
}

bool Installed() { return g_installed.load(std::memory_order_acquire); }
uint32_t ItemTable() { return Installed() ? g_table.load(std::memory_order_relaxed) : 0; }

uint32_t UseTable(const GuestBytes& guest) {
  const uint32_t table = ItemTable();
  if (table == 0) return 0;
  ClosePrompt();  // a new visit to the screen: no prompt is up
  const std::vector<uint8_t> pc = PcItem(), quit = QuitItem();
  uint32_t out = table;
  const auto copy_game = [&](uint32_t i) {
    for (uint32_t k = 0; k < kItemSize; ++k) guest.Write(out + k, guest.Read(kGameTable + kItemSize * i + k));
    out += kItemSize;
  };
  const auto put = [&](const std::vector<uint8_t>& item) {
    for (uint32_t k = 0; k < kItemSize; ++k) guest.Write(out + k, item[k]);
    for (uint32_t k = 4; k < 8; ++k) guest.Write(out + k, guest.Read(kGameTable + kItemSize * kSettingsItem + k));
    out += kItemSize;
  };
  for (uint32_t i = 0; i < kInsertAt; ++i) copy_game(i);
  put(pc);
  put(quit);
  for (uint32_t i = kInsertAt; i < kGameItems; ++i) copy_game(i);
  Write32(guest, kMenuTable, table);
  Write32(guest, kMenuCount, kItems);
  return table;
}

Action ActionFor(uint32_t mode) {
  if (!Installed()) return Action::kNone;
  if (mode == kPcMode) return Action::kPcSettings;
  if (mode == kQuitMode) return Action::kQuit;
  return Action::kNone;
}

void SetActionHandler(std::function<void(Action)> handler) {
  std::lock_guard lk(g_handler_mutex);
  g_handler = std::move(handler);
}

void Run(Action action) {
  if (action == Action::kNone) return;
  std::function<void(Action)> handler;
  {
    std::lock_guard lk(g_handler_mutex);
    handler = g_handler;
  }
  if (handler) handler(action);
}

namespace {
// 0 closed; 1 open, the first frame still to come (the press that chose QUIT GAME); 2 open.
std::atomic<int> g_prompt{0};
}  // namespace

void OpenPrompt() { g_prompt.store(1, std::memory_order_relaxed); }
bool PromptOpen() { return g_prompt.load(std::memory_order_relaxed) != 0; }
void ClosePrompt() { g_prompt.store(0, std::memory_order_relaxed); }

uint32_t QuestionOf(const GuestBytes& guest, uint32_t text) {
  for (uint32_t i = 0; i < 256; ++i) {
    const uint32_t at = text + 2 * i;
    const uint32_t c = uint32_t(guest.Read(at)) << 8 | guest.Read(at + 1);
    if (c == 0) break;
    if (c == 0x000A || c == 0x3001 || c == 0xFF0C) return at + 2;
  }
  return text;
}

Answer Poll(const GuestBytes& guest) {
  const int state = g_prompt.load(std::memory_order_relaxed);
  if (state == 0) return Answer::kNone;
  if (state == 1) {
    g_prompt.store(2, std::memory_order_relaxed);
    return Answer::kNone;
  }
  uint32_t pressed = 0;
  for (uint32_t pad = 0; pad < kPadCount; ++pad) pressed |= guest.ReadBe32(kPads + kPadStride * pad + kPadPressed);
  const Answer answer = (pressed & kPadA) ? Answer::kYes : (pressed & kPadB) ? Answer::kNo : Answer::kNone;
  if (answer != Answer::kNone) ClosePrompt();
  return answer;
}

std::optional<uint32_t> HelpString(const GuestBytes& guest, uint32_t id, uint32_t language) {
  if (id != kPcHelp && id != kQuitHelp) return std::nullopt;
  if (!Installed()) return std::nullopt;
  uint32_t lang = language & 0xFF;
  // As sub_82388170: 255 = the game's language, the byte at 0x82FCC7AF once the profile pointer at 0x83035CC8 is set.
  if (lang == 255 && guest.ReadBe32(0x83035CC8) != 0) lang = guest.Read(0x82FCC7AF);
  if (lang >= kLanguages) lang = 1;
  return g_strings[id == kPcHelp ? 0 : 1][lang].load(std::memory_order_relaxed);
}

float LabelStretchFor(uint32_t pc_label_width) {
  return pc_label_width > kPcLabelWidth ? float(pc_label_width) / float(kPcLabelWidth) : 1.0f;
}

float LabelStretch(uint32_t sprite) {
  if (sprite != kPcCaption || !Installed()) return 1.0f;
  return std::bit_cast<float>(g_stretch_bits.load(std::memory_order_relaxed));
}

}  // namespace doa4::mode_select
