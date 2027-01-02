// Real DOA2U Stage Select thumbnails composed from the player's own DOA2U copy into DOA4 Sheet 8.
// See doa4_doa2u_stage_thumbs.h.
#include "doa4_doa2u_stage_thumbs.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <cstring>
#include <fstream>
#include <numeric>
#include <optional>
#include <system_error>

#include "doa4_xdvdfs.h"

namespace doa4::doa2u_thumbs {

namespace {

constexpr uint32_t kMaxSpStgselBytes = 8u << 20;  // 8 MiB safety cap (real spStgsel.xpr is ~630 KiB)

uint32_t Be32(const uint8_t* p) {
  return (uint32_t(p[0]) << 24) | (uint32_t(p[1]) << 16) | (uint32_t(p[2]) << 8) | uint32_t(p[3]);
}

uint32_t Be32(std::span<const uint8_t> b, size_t off) { return Be32(b.data() + off); }

uint32_t Le32(const uint8_t* p) {
  return uint32_t(p[0]) | (uint32_t(p[1]) << 8) | (uint32_t(p[2]) << 16) | (uint32_t(p[3]) << 24);
}

void PutBe16(uint8_t* p, uint16_t v) {
  p[0] = uint8_t(v >> 8);
  p[1] = uint8_t(v & 0xFFu);
}

void PutBe32(uint8_t* p, uint32_t v) {
  p[0] = uint8_t(v >> 24);
  p[1] = uint8_t((v >> 16) & 0xFFu);
  p[2] = uint8_t((v >> 8) & 0xFFu);
  p[3] = uint8_t(v & 0xFFu);
}

uint16_t GuestReadBe16(const GuestBytes& guest, uint32_t addr) {
  return static_cast<uint16_t>((uint16_t(guest.Read(addr)) << 8) | uint16_t(guest.Read(addr + 1u)));
}

void GuestWriteBe16(const GuestBytes& guest, uint32_t addr, uint16_t v) {
  guest.Write(addr, static_cast<uint8_t>(v >> 8));
  guest.Write(addr + 1u, static_cast<uint8_t>(v & 0xFFu));
}

void GuestWriteBe32(const GuestBytes& guest, uint32_t addr, uint32_t v) {
  if (guest.write_be32) {
    guest.write_be32(addr, v);
    return;
  }
  guest.Write(addr, static_cast<uint8_t>(v >> 24));
  guest.Write(addr + 1u, static_cast<uint8_t>((v >> 16) & 0xFFu));
  guest.Write(addr + 2u, static_cast<uint8_t>((v >> 8) & 0xFFu));
  guest.Write(addr + 3u, static_cast<uint8_t>(v & 0xFFu));
}

std::string ToLowerAscii(std::string_view s) {
  std::string out;
  out.reserve(s.size());
  for (char c : s) {
    out.push_back((c >= 'A' && c <= 'Z') ? static_cast<char>(c - 'A' + 'a') : c);
  }
  return out;
}

bool EqualsIgnoreCaseAscii(std::string_view a, std::string_view b) {
  if (a.size() != b.size()) return false;
  for (size_t i = 0; i < a.size(); ++i) {
    const char ca = (a[i] >= 'A' && a[i] <= 'Z') ? static_cast<char>(a[i] - 'A' + 'a') : a[i];
    const char cb = (b[i] >= 'A' && b[i] <= 'Z') ? static_cast<char>(b[i] - 'A' + 'a') : b[i];
    if (ca != cb) return false;
  }
  return true;
}

// Xenos 2D texture tiling offset (identical to doa4_title_word.cpp and DOA4's own Sheet 8 textures).
uint32_t TiledOffset(uint32_t x, uint32_t y, uint32_t width, uint32_t log_bpp) {
  const uint32_t aligned = (width + 31u) & ~31u;
  const uint32_t macro = ((x >> 5) + (y >> 5) * (aligned >> 5)) << (log_bpp + 7u);
  const uint32_t micro = ((x & 7u) + ((y & 6u) << 2)) << log_bpp;
  const uint32_t offset = macro + ((micro & ~15u) << 1) + (micro & 15u) +
                          ((y & 8u) << (3u + log_bpp)) + ((y & 1u) << 4);
  const uint32_t element = (((offset & ~511u) << 3) + ((offset & 448u) << 2) + (offset & 63u) +
                            ((y & 16u) << 7) + (((((y & 8u) >> 2) + (x >> 3)) & 3u) << 6)) >>
                           log_bpp;
  return element << log_bpp;
}

uint32_t Morton128(uint32_t x, uint32_t y) {
  uint32_t r = 0u;
  for (uint32_t bit = 0u; bit < 7u; ++bit) {
    r |= ((x >> bit) & 1u) << (2u * bit);
    r |= ((y >> bit) & 1u) << (2u * bit + 1u);
  }
  return r;
}

// Sub-range view into an opened xdvdfs::FileSource (for reading datahdd.afs directly inside an Xbox .iso).
class XisoSubSource final : public afs::Source {
 public:
  XisoSubSource(std::shared_ptr<xdvdfs::FileSource> iso, uint64_t base_offset, uint64_t byte_size)
      : iso_(std::move(iso)), base_(base_offset), size_(byte_size) {}
  uint64_t size() const override { return size_; }
  bool Read(uint64_t offset, void* dst, size_t n) const override {
    if (offset > size_ || n > size_ - offset) return false;
    return iso_->Read(base_ + offset, dst, n);
  }

 private:
  std::shared_ptr<xdvdfs::FileSource> iso_;
  uint64_t base_ = 0u;
  uint64_t size_ = 0u;
};

class OverlayAsSource final : public afs::Source {
 public:
  explicit OverlayAsSource(std::shared_ptr<const afs::Overlay> overlay) : overlay_(std::move(overlay)) {}
  uint64_t size() const override { return overlay_->size(); }
  bool Read(uint64_t offset, void* dst, size_t n) const override { return overlay_->Read(offset, dst, n); }

 private:
  std::shared_ptr<const afs::Overlay> overlay_;
};

std::string ReadNamedAfsEntry(const afs::Source& afs_src, std::string_view target_name, std::vector<uint8_t>* out) {
  std::string why;
  const std::optional<afs::Toc> toc = afs::ReadToc(afs_src, &why);
  if (!toc) return "datahdd.afs: " + why;
  if (toc->names_size < uint64_t(toc->count) * 48ull) {
    return "datahdd.afs: name table is too short";
  }
  std::vector<uint8_t> names(size_t(toc->count) * 48u);
  if (!afs_src.Read(toc->names_offset, names.data(), names.size())) {
    return "datahdd.afs: cannot read name table";
  }
  for (uint32_t i = 0u; i < toc->count; ++i) {
    const char* raw = reinterpret_cast<const char*>(names.data() + size_t(i) * 48u);
    size_t len = 0u;
    while (len < 32u && raw[len] != '\0') ++len;
    if (!EqualsIgnoreCaseAscii(std::string_view(raw, len), target_name)) continue;
    const uint32_t sz = toc->sizes[i];
    if (sz == 0u || sz > kMaxSpStgselBytes) {
      return "datahdd.afs: spStgsel.xpr has unexpected size " + std::to_string(sz);
    }
    out->resize(sz);
    if (!afs_src.Read(toc->offsets[i], out->data(), sz)) {
      out->clear();
      return "datahdd.afs: cannot read spStgsel.xpr";
    }
    return {};
  }
  return "datahdd.afs does not contain spStgsel.xpr";
}

// Catmull-Rom cubic weight (pure IEEE arithmetic, no libm transcendentals).
double CatmullRom(double x) {
  const double ax = x < 0.0 ? -x : x;
  if (ax >= 2.0) return 0.0;
  if (ax < 1.0) return (1.5 * ax - 2.5) * ax * ax + 1.0;
  return ((-0.5 * ax + 2.5) * ax - 4.0) * ax + 2.0;
}

uint8_t ClampByte(double v) {
  if (v <= 0.0) return 0u;
  if (v >= 255.0) return 255u;
  return static_cast<uint8_t>(std::floor(v + 0.5));
}

// Fallback rounded-corner alpha mask matching retail DOA4 160x96 stage cards (7px corner radius).
std::vector<uint8_t> FallbackRoundedMask() {
  std::vector<uint8_t> mask(size_t(kThumbWidth) * kThumbHeight, 255u);
  constexpr double kRadius = 6.5;
  for (uint32_t y = 0u; y < kThumbHeight; ++y) {
    for (uint32_t x = 0u; x < kThumbWidth; ++x) {
      const double cx = (x < 8u) ? kRadius : (x >= kThumbWidth - 8u ? (double(kThumbWidth) - 1.0 - kRadius) : double(x));
      const double cy = (y < 8u) ? kRadius : (y >= kThumbHeight - 8u ? (double(kThumbHeight) - 1.0 - kRadius) : double(y));
      const double dx = double(x) - cx;
      const double dy = double(y) - cy;
      const double dist = std::sqrt(dx * dx + dy * dy);
      if (dist > kRadius - 0.5) {
        const double cov = std::clamp((kRadius + 0.5) - dist, 0.0, 1.0);
        mask[size_t(y) * kThumbWidth + x] = ClampByte(cov * 255.0);
      }
    }
  }
  return mask;
}

// Reads DOA4's exact 160x96 rounded-corner alpha mask from img[3] (res[6] image + res[7] palette) in spStgN/spStgW.
std::optional<std::vector<uint8_t>> ExtractRetailThumbAlphaMask(std::span<const uint8_t> xpr, uint32_t hdr_sz,
                                                                uint32_t data_sz, uint32_t res_cnt) {
  if (res_cnt < 8u) return std::nullopt;
  const size_t data_base = size_t(12u) + hdr_sz;
  const auto load_res = [&](uint32_t idx, uint32_t* out_ro, uint32_t* out_rs) -> bool {
    const size_t e = 16u + size_t(idx) * 16u;
    if (e + 16u > data_base || std::memcmp(xpr.data() + e, "TX2D", 4) != 0) return false;
    *out_ro = Be32(xpr, e + 4u);
    *out_rs = Be32(xpr, e + 8u);
    return *out_rs == 40u && size_t(12u) + *out_ro + 40u <= data_base;
  };
  uint32_t img_ro = 0u, img_rs = 0u, pal_ro = 0u, pal_rs = 0u;
  if (!load_res(6u, &img_ro, &img_rs) || !load_res(7u, &pal_ro, &pal_rs)) return std::nullopt;

  const uint8_t* img_d = xpr.data() + 12u + img_ro;
  const uint8_t* pal_d = xpr.data() + 12u + pal_ro;
  const uint32_t img_dw1 = Be32(img_d + 20u);
  const uint32_t img_dw2 = Be32(img_d + 24u);
  const uint32_t pal_dw1 = Be32(pal_d + 20u);
  const uint32_t pal_dw2 = Be32(pal_d + 24u);
  const uint32_t img_w = (img_dw2 & 0x1FFFu) + 1u;
  const uint32_t img_h = ((img_dw2 >> 13) & 0x1FFFu) + 1u;
  const uint32_t pal_w = (pal_dw2 & 0x1FFFu) + 1u;
  if ((img_dw1 & 0x3Fu) != 0x02u || (pal_dw1 & 0x3Fu) != 0x06u) return std::nullopt;
  if (img_w < kThumbWidth || img_h < kThumbHeight || pal_w != 256u) return std::nullopt;

  const uint32_t img_off = img_dw1 & 0xFFFFF000u;
  const uint32_t pal_off = pal_dw1 & 0xFFFFF000u;
  const uint32_t aligned_w = (img_w + 31u) & ~31u;
  const uint32_t aligned_h = (img_h + 31u) & ~31u;
  if (uint64_t(img_off) + uint64_t(aligned_w) * aligned_h > data_sz) return std::nullopt;
  if (uint64_t(pal_off) + 0x8000u > data_sz) return std::nullopt;

  std::array<uint8_t, 256> pal_alpha{};
  for (uint32_t i = 0u; i < 256u; ++i) {
    pal_alpha[i] = xpr[data_base + pal_off + TiledOffset(i, 0u, 256u, 2u)];
  }
  std::vector<uint8_t> mask(size_t(kThumbWidth) * kThumbHeight);
  uint32_t opaque_center = 0u;
  for (uint32_t y = 0u; y < kThumbHeight; ++y) {
    for (uint32_t x = 0u; x < kThumbWidth; ++x) {
      const uint8_t idx = xpr[data_base + img_off + TiledOffset(x, y, img_w, 0u)];
      const uint8_t a = pal_alpha[idx];
      mask[size_t(y) * kThumbWidth + x] = a;
      if (x >= 16u && x < kThumbWidth - 16u && y >= 16u && y < kThumbHeight - 16u && a >= 250u) {
        ++opaque_center;
      }
    }
  }
  // Sanity-check that img[3] actually holds a filled stage card (otherwise use the fallback mask).
  if (opaque_center < 4000u) return std::nullopt;
  return mask;
}

struct ColorBox {
  size_t begin = 0u;
  size_t end = 0u;
  int r_min = 255, r_max = 0;
  int g_min = 255, g_max = 0;
  int b_min = 255, b_max = 0;
  int a_min = 255, a_max = 0;

  void Fit(const std::vector<Rgba>& pts) {
    r_min = g_min = b_min = a_min = 255;
    r_max = g_max = b_max = a_max = 0;
    for (size_t i = begin; i < end; ++i) {
      const Rgba& c = pts[i];
      r_min = std::min(r_min, int(c.r));
      r_max = std::max(r_max, int(c.r));
      g_min = std::min(g_min, int(c.g));
      g_max = std::max(g_max, int(c.g));
      b_min = std::min(b_min, int(c.b));
      b_max = std::max(b_max, int(c.b));
      a_min = std::min(a_min, int(c.a));
      a_max = std::max(a_max, int(c.a));
    }
  }

  int LongestSpan(int* out_axis) const {
    const int dr = r_max - r_min;
    const int dg = g_max - g_min;
    const int db = b_max - b_min;
    const int da = (a_max - a_min) * 2;  // prioritize separating corner AA alpha cleanly
    int best = dr;
    int axis = 0;
    if (dg > best) { best = dg; axis = 1; }
    if (db > best) { best = db; axis = 2; }
    if (da > best) { best = da; axis = 3; }
    if (out_axis) *out_axis = axis;
    return best;
  }
};

}  // namespace

const StageThumbSpec* LookupThumbSpecByName(std::string_view name) {
  const std::string lower = ToLowerAscii(name);
  for (const auto& spec : kThumbSpecs) {
    if (lower == spec.canonical_name) return &spec;
  }
  if (lower.find("frozen_peaks") != std::string::npos) return &kThumbSpecs[0];
  if (lower.find("zack") != std::string::npos || lower.find("_bc") != std::string::npos) return &kThumbSpecs[1];
  if (lower.find("aquarium") != std::string::npos || lower.find("_sea") != std::string::npos) return &kThumbSpecs[2];
  return nullptr;
}

std::string ReadSpStgselFromSource(const std::filesystem::path& doa2u_source, std::vector<uint8_t>* out) {
  if (!out) return "missing output buffer";
  out->clear();
  if (doa2u_source.empty()) return "no DOA2U source path configured";

  std::error_code ec;
  const std::filesystem::file_status st = std::filesystem::status(doa2u_source, ec);
  if (ec || !std::filesystem::exists(st)) {
    return "DOA2U source path does not exist";
  }

  if (std::filesystem::is_directory(st)) {
    const std::array<std::filesystem::path, 3> candidates = {
        doa2u_source / "datahdd.afs",
        doa2u_source / "DOA2" / "datahdd.afs",
        doa2u_source / "doa2" / "datahdd.afs",
    };
    for (const auto& cand : candidates) {
      if (auto src = afs::FileSource::Open(cand)) {
        return ReadNamedAfsEntry(*src, "spStgsel.xpr", out);
      }
    }
    return "datahdd.afs not found in DOA2U source folder";
  }

  if (std::filesystem::is_regular_file(st)) {
    auto iso = std::make_shared<xdvdfs::FileSource>();
    if (!iso->Open(doa2u_source)) return "cannot open DOA2U disc image";
    xdvdfs::Error err = xdvdfs::Error::kNone;
    const std::optional<xdvdfs::Volume> vol = xdvdfs::ReadVolume(*iso, &err);
    if (!vol) return "DOA2U source file is not a valid Xbox disc image";
    const xdvdfs::Entry* found = nullptr;
    for (const auto& ent : vol->entries) {
      if (ent.folder) continue;
      const size_t slash = ent.path.find_last_of('/');
      const std::string_view base = (slash == std::string::npos) ? std::string_view(ent.path)
                                                                 : std::string_view(ent.path).substr(slash + 1u);
      if (EqualsIgnoreCaseAscii(base, "datahdd.afs")) {
        found = &ent;
        break;
      }
    }
    if (!found) return "DOA2U disc image does not contain datahdd.afs";
    XisoSubSource afs_src(std::move(iso), found->offset, found->size);
    return ReadNamedAfsEntry(afs_src, "spStgsel.xpr", out);
  }

  return "DOA2U source is neither a folder nor a disc image";
}

std::string ExtractDoa2uThumb(std::span<const uint8_t> sp_stgsel, uint32_t pair_idx, bool bottom_half,
                              std::vector<Rgba>* out_90x64) {
  if (!out_90x64) return "missing output buffer";
  out_90x64->clear();
  if (sp_stgsel.size() < 12u || std::memcmp(sp_stgsel.data(), "XPR0", 4) != 0) {
    return "spStgsel.xpr is not an XPR0 archive";
  }
  const uint32_t total_sz = Le32(sp_stgsel.data() + 4u);
  const uint32_t hdr_sz = Le32(sp_stgsel.data() + 8u);
  if (hdr_sz < 12u || hdr_sz > sp_stgsel.size() || total_sz > sp_stgsel.size()) {
    return "spStgsel.xpr header sizes are out of bounds";
  }

  struct Pair {
    uint32_t tex_off = 0u;
    uint32_t pal_off = 0u;
    uint32_t fmt = 0u;
    uint32_t w = 0u;
    uint32_t h = 0u;
  };
  std::vector<Pair> pairs;
  size_t pos = 12u;
  while (pos + 4u <= hdr_sz) {
    const uint32_t c0 = Le32(sp_stgsel.data() + pos);
    if (c0 == 0xFFFFFFFFu) break;
    const uint32_t rtype0 = (c0 >> 16) & 7u;
    if (rtype0 != 4u || pos + 20u + 12u > hdr_sz) break;
    const uint32_t tex_off = Le32(sp_stgsel.data() + pos + 4u);
    const uint32_t tex_fmt = Le32(sp_stgsel.data() + pos + 12u);
    pos += 20u;
    const uint32_t c1 = Le32(sp_stgsel.data() + pos);
    const uint32_t rtype1 = (c1 >> 16) & 7u;
    if (rtype1 != 3u) break;
    const uint32_t pal_off = Le32(sp_stgsel.data() + pos + 4u);
    pos += 12u;
    const uint32_t dfmt = (tex_fmt >> 8) & 0xFFu;
    const uint32_t w = 1u << ((tex_fmt >> 20) & 0xFu);
    const uint32_t h = 1u << ((tex_fmt >> 24) & 0xFu);
    pairs.push_back(Pair{tex_off, pal_off, dfmt, w, h});
  }

  if (pair_idx >= pairs.size()) {
    return "spStgsel.xpr has only " + std::to_string(pairs.size()) + " texture pairs (need " +
           std::to_string(pair_idx) + ")";
  }
  const Pair& p = pairs[pair_idx];
  if (p.fmt != 0x0Bu || p.w != 128u || p.h != 128u) {
    return "spStgsel.xpr pair " + std::to_string(pair_idx) + " is not 128x128 P8";
  }
  if (uint64_t(hdr_sz) + p.tex_off + 16384ull > sp_stgsel.size() ||
      uint64_t(hdr_sz) + p.pal_off + 1024ull > sp_stgsel.size()) {
    return "spStgsel.xpr pair " + std::to_string(pair_idx) + " runs past end of file";
  }

  const uint8_t* tex = sp_stgsel.data() + hdr_sz + p.tex_off;
  const uint8_t* pal = sp_stgsel.data() + hdr_sz + p.pal_off;
  std::array<Rgba, 256> palette{};
  for (uint32_t i = 0u; i < 256u; ++i) {
    palette[i] = Rgba{pal[i * 4u + 2u], pal[i * 4u + 1u], pal[i * 4u + 0u], 255u};
  }

  out_90x64->resize(size_t(kDoa2uCropWidth) * kDoa2uCropHeight);
  const uint32_t y_base = bottom_half ? 64u : 0u;
  for (uint32_t y = 0u; y < kDoa2uCropHeight; ++y) {
    for (uint32_t x = 0u; x < kDoa2uCropWidth; ++x) {
      const uint8_t idx = tex[Morton128(x, y_base + y)];
      (*out_90x64)[size_t(y) * kDoa2uCropWidth + x] = palette[idx];
    }
  }
  return {};
}

std::vector<Rgba> ScaleThumb90x64To160x96(std::span<const Rgba> src_90x64) {
  std::vector<Rgba> out(size_t(kThumbWidth) * kThumbHeight);
  if (src_90x64.size() != size_t(kDoa2uCropWidth) * kDoa2uCropHeight) return out;

  const int sw = int(kDoa2uCropWidth);
  const int sh = int(kDoa2uCropHeight);
  for (uint32_t dy = 0u; dy < kThumbHeight; ++dy) {
    const double sy = (double(dy) + 0.5) * double(sh) / double(kThumbHeight) - 0.5;
    const int iy = int(std::floor(sy));
    double wy[4];
    for (int k = 0; k < 4; ++k) wy[k] = CatmullRom(sy - double(iy + k - 1));

    for (uint32_t dx = 0u; dx < kThumbWidth; ++dx) {
      const double sx = (double(dx) + 0.5) * double(sw) / double(kThumbWidth) - 0.5;
      const int ix = int(std::floor(sx));
      double wx[4];
      for (int k = 0; k < 4; ++k) wx[k] = CatmullRom(sx - double(ix + k - 1));

      double r = 0.0, g = 0.0, b = 0.0, wsum = 0.0;
      for (int ky = 0; ky < 4; ++ky) {
        const int py = std::clamp(iy + ky - 1, 0, sh - 1);
        for (int kx = 0; kx < 4; ++kx) {
          const int px = std::clamp(ix + kx - 1, 0, sw - 1);
          const double w = wx[kx] * wy[ky];
          const Rgba& c = src_90x64[size_t(py) * kDoa2uCropWidth + size_t(px)];
          r += double(c.r) * w;
          g += double(c.g) * w;
          b += double(c.b) * w;
          wsum += w;
        }
      }
      if (wsum > 1e-9) {
        r /= wsum;
        g /= wsum;
        b /= wsum;
      }
      out[size_t(dy) * kThumbWidth + dx] = Rgba{ClampByte(r), ClampByte(g), ClampByte(b), 255u};
    }
  }
  return out;
}

void QuantizeThumb(std::span<const Rgba> rgba_160x96, std::array<Rgba, 256>* out_palette,
                   std::vector<uint8_t>* out_indices) {
  out_palette->fill(Rgba{0u, 0u, 0u, 0u});
  out_indices->assign(rgba_160x96.size(), 0u);

  std::vector<Rgba> visible;
  visible.reserve(rgba_160x96.size());
  for (const Rgba& c : rgba_160x96) {
    if (c.a > 0u) visible.push_back(c);
  }
  if (visible.empty()) return;

  std::vector<ColorBox> boxes;
  boxes.reserve(255u);
  ColorBox root{0u, visible.size()};
  root.Fit(visible);
  boxes.push_back(root);

  while (boxes.size() < 255u) {
    size_t best_idx = boxes.size();
    int best_score = 0;
    int best_axis = 0;
    for (size_t i = 0u; i < boxes.size(); ++i) {
      if (boxes[i].end - boxes[i].begin < 2u) continue;
      int axis = 0;
      const int span = boxes[i].LongestSpan(&axis);
      if (span <= 0) continue;
      // Bias slightly toward larger boxes with wide color spread so dominant tones keep crisp gradients.
      const int score = span * int(std::min<size_t>(boxes[i].end - boxes[i].begin, 256u));
      if (score > best_score) {
        best_score = score;
        best_idx = i;
        best_axis = axis;
      }
    }
    if (best_idx == boxes.size()) break;

    ColorBox box = boxes[best_idx];
    const size_t mid = box.begin + (box.end - box.begin) / 2u;
    std::nth_element(visible.begin() + std::ptrdiff_t(box.begin), visible.begin() + std::ptrdiff_t(mid),
                     visible.begin() + std::ptrdiff_t(box.end), [best_axis](const Rgba& a, const Rgba& b) {
                       if (best_axis == 0) return a.r < b.r;
                       if (best_axis == 1) return a.g < b.g;
                       if (best_axis == 2) return a.b < b.b;
                       return a.a < b.a;
                     });
    ColorBox left{box.begin, mid};
    ColorBox right{mid, box.end};
    left.Fit(visible);
    right.Fit(visible);
    boxes[best_idx] = left;
    boxes.push_back(right);
  }

  const size_t pal_count = boxes.size();
  for (size_t bi = 0u; bi < pal_count; ++bi) {
    uint64_t sr = 0u, sg = 0u, sb = 0u, sa = 0u;
    const size_t n = boxes[bi].end - boxes[bi].begin;
    for (size_t i = boxes[bi].begin; i < boxes[bi].end; ++i) {
      sr += visible[i].r;
      sg += visible[i].g;
      sb += visible[i].b;
      sa += visible[i].a;
    }
    (*out_palette)[1u + bi] = Rgba{
        static_cast<uint8_t>((sr + n / 2u) / n),
        static_cast<uint8_t>((sg + n / 2u) / n),
        static_cast<uint8_t>((sb + n / 2u) / n),
        static_cast<uint8_t>((sa + n / 2u) / n),
    };
  }

  for (size_t pi = 0u; pi < rgba_160x96.size(); ++pi) {
    const Rgba& c = rgba_160x96[pi];
    if (c.a == 0u) {
      (*out_indices)[pi] = 0u;
      continue;
    }
    uint8_t best = 1u;
    int best_d = 0x7FFFFFFF;
    for (size_t bi = 1u; bi <= pal_count; ++bi) {
      const Rgba& p = (*out_palette)[bi];
      const int dr = int(c.r) - int(p.r);
      const int dg = int(c.g) - int(p.g);
      const int db = int(c.b) - int(p.b);
      const int da = (int(c.a) - int(p.a)) * 2;
      const int d = dr * dr + dg * dg + db * db + da * da;
      if (d < best_d) {
        best_d = d;
        best = static_cast<uint8_t>(bi);
        if (d == 0) break;
      }
    }
    (*out_indices)[pi] = best;
  }
}

std::string AppendThumbsToStageXpr(std::vector<uint8_t>* xpr, std::span<const std::vector<Rgba>> thumbs_160x96,
                                   uint32_t* out_first_img_idx) {
  if (!xpr || !out_first_img_idx) return "missing arguments";
  if (thumbs_160x96.empty()) return "no thumbnails to append";
  const std::vector<uint8_t>& src = *xpr;
  if (src.size() < 16u || std::memcmp(src.data(), "XPR2", 4) != 0) return "not an XPR2 file";

  const uint32_t old_hdr_sz = Be32(src, 4u);
  const uint32_t old_data_sz = Be32(src, 8u);
  const uint32_t old_res_cnt = Be32(src, 12u);
  if (uint64_t(12u) + old_hdr_sz + old_data_sz != src.size()) {
    return "XPR2 header and data sizes do not match file size";
  }
  if (old_res_cnt == 0u || (old_res_cnt & 1u) != 0u) {
    return "XPR2 resource count must be non-zero and even";
  }
  const size_t old_data_base = size_t(12u) + old_hdr_sz;
  if (16u + uint64_t(old_res_cnt) * 16u > old_data_base) {
    return "XPR2 resource table runs past header";
  }

  // Validate existing resource descriptors (must all be 40-byte TX2D descriptors).
  std::vector<std::array<uint8_t, 40>> existing_descs(old_res_cnt);
  for (uint32_t i = 0u; i < old_res_cnt; ++i) {
    const size_t ent = 16u + size_t(i) * 16u;
    if (std::memcmp(src.data() + ent, "TX2D", 4) != 0) {
      return "XPR2 resource " + std::to_string(i) + " is not TX2D";
    }
    const uint32_t ro = Be32(src, ent + 4u);
    const uint32_t rs = Be32(src, ent + 8u);
    if (rs != 40u || uint64_t(12u) + ro + 40u > old_data_base) {
      return "XPR2 TX2D descriptor " + std::to_string(i) + " has unexpected size or offset";
    }
    std::memcpy(existing_descs[i].data(), src.data() + 12u + ro, 40u);
  }

  for (size_t k = 0u; k < thumbs_160x96.size(); ++k) {
    if (thumbs_160x96[k].size() != size_t(kThumbWidth) * kThumbHeight) {
      return "thumbnail " + std::to_string(k) + " is not 160x96";
    }
  }

  const std::vector<uint8_t> alpha_mask =
      ExtractRetailThumbAlphaMask(src, old_hdr_sz, old_data_sz, old_res_cnt).value_or(FallbackRoundedMask());

  const uint32_t add_count = static_cast<uint32_t>(thumbs_160x96.size());
  const uint32_t new_res_cnt = old_res_cnt + add_count * 2u;
  const uint64_t new_data_sz_64 = uint64_t(old_data_sz) + uint64_t(add_count) * kAppendedPairBytes;
  const uint32_t table_bytes = 16u + new_res_cnt * 16u;
  const uint32_t empty_name_file_off = table_bytes;  // 4-byte zero slot holding ""
  const uint32_t desc_base_file_off = empty_name_file_off + 4u;
  const uint32_t need_hdr_end = desc_base_file_off + new_res_cnt * 40u;

  uint32_t new_hdr_end = static_cast<uint32_t>(old_data_base);
  if (need_hdr_end > new_hdr_end) {
    new_hdr_end = (need_hdr_end + 0xFFFu) & ~0xFFFu;
  }
  const uint32_t new_hdr_sz = new_hdr_end - 12u;
  if (uint64_t(new_hdr_end) + new_data_sz_64 > kSlotBuffer2Limit) {
    return "appended Sheet 8 XPR2 would exceed 8 MiB SlotBuffer[2] capacity";
  }

  std::vector<uint8_t> out(size_t(new_hdr_end) + size_t(new_data_sz_64), 0u);
  std::memcpy(out.data(), "XPR2", 4);
  PutBe32(out.data() + 4u, new_hdr_sz);
  PutBe32(out.data() + 8u, static_cast<uint32_t>(new_data_sz_64));
  PutBe32(out.data() + 12u, new_res_cnt);

  // Copy existing data section verbatim (all existing TX2D offsets remain unchanged!).
  std::memcpy(out.data() + new_hdr_end, src.data() + old_data_base, old_data_sz);

  const uint32_t name_rel_off = empty_name_file_off - 12u;
  const auto write_entry = [&](uint32_t idx, const uint8_t desc[40]) {
    const uint32_t desc_file_off = desc_base_file_off + idx * 40u;
    uint8_t* ent = out.data() + 16u + size_t(idx) * 16u;
    std::memcpy(ent, "TX2D", 4);
    PutBe32(ent + 4u, desc_file_off - 12u);
    PutBe32(ent + 8u, 40u);
    PutBe32(ent + 12u, name_rel_off);
    std::memcpy(out.data() + desc_file_off, desc, 40u);
  };

  for (uint32_t i = 0u; i < old_res_cnt; ++i) {
    write_entry(i, existing_descs[i].data());
  }

  // Write each appended 256x128 k_8 image + 256x1 8888 palette pair.
  for (uint32_t k = 0u; k < add_count; ++k) {
    std::vector<Rgba> masked = thumbs_160x96[k];
    for (size_t i = 0u; i < masked.size(); ++i) {
      masked[i].a = alpha_mask[i];
      if (masked[i].a == 0u) {
        masked[i].r = masked[i].g = masked[i].b = 0u;
      }
    }

    std::array<Rgba, 256> pal{};
    std::vector<uint8_t> indices;
    QuantizeThumb(masked, &pal, &indices);

    const uint32_t img_data_off = old_data_sz + k * kAppendedPairBytes;
    const uint32_t pal_data_off = img_data_off + 0x8000u;

    // Verified TX2D header layout from retail spStgN.xpr res[22] (256x128 k_8) and res[1] (256x1 8888 endian=2).
    uint8_t img_desc[40] = {};
    PutBe32(img_desc + 0u, 0x00030001u);
    PutBe32(img_desc + 4u, 0x00000000u);
    PutBe32(img_desc + 8u, 0xFFFF0000u);
    PutBe32(img_desc + 12u, 0xFFFF0000u);
    PutBe32(img_desc + 16u, 0x82000002u);
    PutBe32(img_desc + 20u, (img_data_off & 0xFFFFF000u) | 0x02u);
    PutBe32(img_desc + 24u, ((kAppendedTexHeight - 1u) << 13) | (kAppendedTexWidth - 1u));
    PutBe32(img_desc + 28u, 0x00001400u);
    PutBe32(img_desc + 32u, 0x00000000u);
    PutBe32(img_desc + 36u, 0x00000200u);

    uint8_t pal_desc[40] = {};
    PutBe32(pal_desc + 0u, 0x00030001u);
    PutBe32(pal_desc + 4u, 0x00000000u);
    PutBe32(pal_desc + 8u, 0xFFFF0000u);
    PutBe32(pal_desc + 12u, 0xFFFF0000u);
    PutBe32(pal_desc + 16u, 0x82000002u);
    PutBe32(pal_desc + 20u, (pal_data_off & 0xFFFFF000u) | 0x86u);
    PutBe32(pal_desc + 24u, 0x000000FFu);
    PutBe32(pal_desc + 28u, 0x00000C14u);
    PutBe32(pal_desc + 32u, 0x00000000u);
    PutBe32(pal_desc + 36u, 0x00000200u);

    write_entry(old_res_cnt + k * 2u, img_desc);
    write_entry(old_res_cnt + k * 2u + 1u, pal_desc);

    uint8_t* img_dst = out.data() + new_hdr_end + img_data_off;
    for (uint32_t y = 0u; y < kThumbHeight; ++y) {
      for (uint32_t x = 0u; x < kThumbWidth; ++x) {
        img_dst[TiledOffset(x, y, kAppendedTexWidth, 0u)] = indices[size_t(y) * kThumbWidth + x];
      }
    }

    uint8_t* pal_dst = out.data() + new_hdr_end + pal_data_off;
    for (uint32_t i = 0u; i < 256u; ++i) {
      const uint32_t at = TiledOffset(i, 0u, 256u, 2u);
      pal_dst[at + 0u] = pal[i].a;
      pal_dst[at + 1u] = pal[i].r;
      pal_dst[at + 2u] = pal[i].g;
      pal_dst[at + 3u] = pal[i].b;
    }
  }

  *out_first_img_idx = old_res_cnt / 2u;
  *xpr = std::move(out);
  return {};
}

namespace {

// Foreground glyph cell (luminance 0..255, alpha 0..255) over a 32-row strip matching Sheet 8 pair 1.
struct BannerGlyph {
  uint32_t width = 0u;
  std::vector<float> lum;    // [32 * width]
  std::vector<float> alpha;  // [32 * width]
};

float DistToSegment(float px, float py, float ax, float ay, float bx, float by) {
  const float vx = bx - ax;
  const float vy = by - ay;
  const float l2 = vx * vx + vy * vy;
  if (l2 < 1e-9f) return std::hypot(px - ax, py - ay);
  const float t = std::clamp(((px - ax) * vx + (py - ay) * vy) / l2, 0.0f, 1.0f);
  return std::hypot(px - (ax + t * vx), py - (ay + t * vy));
}

template <typename SdfFn>
BannerGlyph RenderBevelSdfGlyph(uint32_t gw, SdfFn&& sdf_fn) {
  std::vector<float> cov(size_t(32u) * gw, 0.0f);
  for (uint32_t y = 2u; y < 25u; ++y) {
    for (uint32_t x = 0u; x < gw; ++x) {
      float sum = 0.0f;
      for (int sy = 0; sy < 4; ++sy) {
        for (int sx = 0; sx < 4; ++sx) {
          const float px = static_cast<float>(x) + (static_cast<float>(sx) + 0.5f) * 0.25f;
          const float py = static_cast<float>(y) + (static_cast<float>(sy) + 0.5f) * 0.25f;
          const float d = sdf_fn(px, py);
          sum += std::clamp(0.5f - d * 1.55f, 0.0f, 1.0f);
        }
      }
      cov[size_t(y) * gw + x] = sum * (1.0f / 16.0f);
    }
  }
  const auto sample_cov = [&](float fx, float fy) -> float {
    const int ix = static_cast<int>(std::floor(fx));
    const int iy = static_cast<int>(std::floor(fy));
    const float tx = fx - static_cast<float>(ix);
    const float ty = fy - static_cast<float>(iy);
    const auto at = [&](int cx, int cy) -> float {
      if (cy < 0 || cy >= 32 || cx < 0 || cx >= static_cast<int>(gw)) return 0.0f;
      return cov[size_t(cy) * gw + size_t(cx)];
    };
    return (at(ix, iy) * (1.0f - tx) + at(ix + 1, iy) * tx) * (1.0f - ty) +
           (at(ix, iy + 1) * (1.0f - tx) + at(ix + 1, iy + 1) * tx) * ty;
  };
  BannerGlyph g;
  g.width = gw;
  g.lum.assign(size_t(32u) * gw, 0.0f);
  g.alpha.assign(size_t(32u) * gw, 0.0f);
  for (uint32_t y = 2u; y < 25u; ++y) {
    for (uint32_t x = 0u; x < gw; ++x) {
      const float a = cov[size_t(y) * gw + x];
      if (a < 0.03f) continue;
      const float fx = static_cast<float>(x);
      const float fy = static_cast<float>(y);
      const float in_x = sample_cov(fx - 1.0f, fy);
      const float in_y = sample_cov(fx, fy - 1.0f);
      const float in_xy = sample_cov(fx - 0.85f, fy - 0.85f);
      const float in2 = sample_cov(fx - 1.55f, fy - 1.55f);
      const float bevel = std::min(1.0f, 0.55f * std::min(in_x, in_y) + 0.45f * in_xy);
      const float lum = std::clamp(122.0f + 95.0f * bevel + 46.0f * in2, 80.0f, 255.0f);
      g.lum[size_t(y) * gw + x] = lum;
      g.alpha[size_t(y) * gw + x] = std::min(255.0f, a * 255.0f);
    }
  }
  return g;
}

BannerGlyph ExtractRetailPair1Glyph(const std::vector<uint8_t>& pair1_img, const std::array<Rgba, 256>& pal,
                                    uint32_t row, uint32_t x0, uint32_t x1) {
  BannerGlyph g;
  g.width = x1 - x0;
  g.lum.assign(size_t(32u) * g.width, 0.0f);
  g.alpha.assign(size_t(32u) * g.width, 0.0f);
  const uint32_t y_base = row * 32u;
  for (uint32_t y = 2u; y < 23u; ++y) {
    for (uint32_t dx = 0u; dx < g.width; ++dx) {
      const Rgba c = pal[pair1_img[size_t(y_base + y) * 512u + (x0 + dx)]];
      if (c.r > 0u && c.a > 0u) {
        g.lum[size_t(y) * g.width + dx] = static_cast<float>(c.r);
        g.alpha[size_t(y) * g.width + dx] = static_cast<float>(c.a);
      }
    }
  }
  return g;
}

BannerGlyph BuildSynthGlyphZ() {
  return RenderBevelSdfGlyph(18u, [](float px, float py) {
    const float d1 = DistToSegment(px, py, 2.0f, 5.65f, 15.2f, 5.65f) - 1.62f;
    const float d2 = DistToSegment(px, py, 1.8f, 20.1f, 15.4f, 20.1f) - 1.62f;
    const float d3 = DistToSegment(px, py, 14.3f, 6.1f, 2.9f, 19.7f) - 1.82f;
    const float d = std::min({d1, d2, d3});
    return std::max({d, 4.0f - py, py - 21.75f, 0.9f - px, px - 16.5f});
  });
}

BannerGlyph BuildSynthGlyphQ(const BannerGlyph& glyph_o) {
  BannerGlyph q;
  q.width = glyph_o.width + 1u;
  q.lum.assign(size_t(32u) * q.width, 0.0f);
  q.alpha.assign(size_t(32u) * q.width, 0.0f);
  for (uint32_t y = 0u; y < 32u; ++y) {
    for (uint32_t x = 0u; x < glyph_o.width; ++x) {
      q.lum[size_t(y) * q.width + x] = glyph_o.lum[size_t(y) * glyph_o.width + x];
      q.alpha[size_t(y) * q.width + x] = glyph_o.alpha[size_t(y) * glyph_o.width + x];
    }
  }
  const BannerGlyph tail = RenderBevelSdfGlyph(q.width, [](float px, float py) {
    const float d = DistToSegment(px, py, 11.4f, 16.2f, 18.7f, 22.3f) - 1.48f;
    return std::max({d, 15.0f - py, py - 23.2f, px - 19.8f});
  });
  for (size_t i = 0u; i < q.lum.size(); ++i) {
    if (tail.alpha[i] > 10.0f) {
      if (q.alpha[i] < 20.0f) {
        q.lum[i] = tail.lum[i];
        q.alpha[i] = tail.alpha[i];
      } else {
        q.alpha[i] = std::min(255.0f, q.alpha[i] + tail.alpha[i] * (1.0f - q.alpha[i] / 255.0f));
        q.lum[i] = std::max(q.lum[i], tail.lum[i]);
      }
    }
  }
  return q;
}

BannerGlyph BuildSynthGlyph2() {
  std::vector<std::pair<float, float>> pts;
  pts.reserve(42u);
  constexpr float kPi = 3.14159265358979323846f;
  for (int i = 0; i < 25; ++i) {
    const float ang = (-175.0f + (208.0f * static_cast<float>(i)) / 24.0f) * (kPi / 180.0f);
    pts.push_back({8.4f + 5.15f * std::cos(ang), 9.25f + 3.70f * std::sin(ang)});
  }
  const auto p0 = pts.back();
  const float p1x = 11.8f, p1y = 13.7f;
  const float p2x = 6.1f, p2y = 16.3f;
  const float p3x = 3.0f, p3y = 20.05f;
  for (int i = 1; i <= 16; ++i) {
    const float t = static_cast<float>(i) / 16.0f;
    const float u = 1.0f - t;
    const float bx = u * u * u * p0.first + 3.0f * u * u * t * p1x + 3.0f * u * t * t * p2x + t * t * t * p3x;
    const float by = u * u * u * p0.second + 3.0f * u * u * t * p1y + 3.0f * u * t * t * p2y + t * t * t * p3y;
    pts.push_back({bx, by});
  }
  return RenderBevelSdfGlyph(17u, [&pts](float px, float py) {
    float d = 1e9f;
    for (size_t i = 0u; i + 1u < pts.size(); ++i) {
      d = std::min(d, DistToSegment(px, py, pts[i].first, pts[i].second, pts[i + 1u].first, pts[i + 1u].second) - 1.72f);
    }
    d = std::min(d, DistToSegment(px, py, 2.5f, 20.1f, 14.3f, 20.1f) - 1.62f);
    return std::max({d, 4.0f - py, py - 21.75f});
  });
}

int BannerKerningGap(char prev, char cur) {
  const uint16_t pair = static_cast<uint16_t>((uint16_t(uint8_t(prev)) << 8) | uint8_t(cur));
  switch (pair) {
    case ('T' << 8) | 'A':
    case ('A' << 8) | 'T':
    case ('L' << 8) | 'A':
    case ('A' << 8) | 'V':
    case ('V' << 8) | 'A':
    case ('W' << 8) | 'A':
    case ('A' << 8) | 'W':
    case ('F' << 8) | 'A':
      return 0;
    case ('T' << 8) | 'H':
    case ('T' << 8) | 'O':
    case ('T' << 8) | 'E':
    case ('D' << 8) | 'O':
    case ('O' << 8) | 'A':
    case ('A' << 8) | '2':
    case ('2' << 8) | 'U':
    case ('R' << 8) | 'A':
    case ('A' << 8) | 'R':
    case ('A' << 8) | 'Q':
    case ('Q' << 8) | 'U':
    case ('S' << 8) | 'T':
    case ('S' << 8) | 'L':
    case ('O' << 8) | 'R':
    case ('R' << 8) | 'O':
    case ('R' << 8) | 'M':
    case ('A' << 8) | 'C':
    case ('A' << 8) | 'D':
    case ('A' << 8) | 'N':
    case ('K' << 8) | 'S':
    case ('E' << 8) | 'A':
    case ('A' << 8) | 'K':
      return 1;
    default:
      return 2;
  }
}

std::pair<uint32_t, uint32_t> BannerGlyphTrimBounds(const BannerGlyph& g) {
  uint32_t lo = g.width;
  uint32_t hi = 0u;
  for (uint32_t y = 0u; y < 32u; ++y) {
    for (uint32_t x = 0u; x < g.width; ++x) {
      const size_t idx = size_t(y) * g.width + x;
      if (g.alpha[idx] > 95.0f && g.lum[idx] > 95.0f) {
        if (x < lo) lo = x;
        if (x + 1u > hi) hi = x + 1u;
      }
    }
  }
  if (lo >= hi) return {0u, g.width};
  return {lo, hi};
}

}  // namespace

std::string AppendTitleBannersToStageXpr(std::vector<uint8_t>* xpr, std::span<const StageTitleSpec> specs,
                                         uint32_t* out_banner_img_idx) {
  if (!xpr || !out_banner_img_idx) return "missing arguments";
  if (specs.empty()) return "no title banners to append";
  if (specs.size() > kTitleAtlasHeight / kTitleBannerHeight) return "too many title banners for 512x128 sheet";
  const std::vector<uint8_t>& src = *xpr;
  if (src.size() < 16u || std::memcmp(src.data(), "XPR2", 4) != 0) return "not an XPR2 file";

  const uint32_t old_hdr_sz = Be32(src, 4u);
  const uint32_t old_data_sz = Be32(src, 8u);
  const uint32_t old_res_cnt = Be32(src, 12u);
  if (uint64_t(12u) + old_hdr_sz + old_data_sz != src.size()) {
    return "XPR2 header and data sizes do not match file size";
  }
  if (old_res_cnt < 4u || (old_res_cnt & 1u) != 0u) {
    return "XPR2 resource count must be at least 4 and even";
  }
  const size_t old_data_base = size_t(12u) + old_hdr_sz;
  if (16u + uint64_t(old_res_cnt) * 16u > old_data_base) {
    return "XPR2 resource table runs past header";
  }

  std::vector<std::array<uint8_t, 40>> existing_descs(old_res_cnt);
  for (uint32_t i = 0u; i < old_res_cnt; ++i) {
    const size_t ent = 16u + size_t(i) * 16u;
    if (std::memcmp(src.data() + ent, "TX2D", 4) != 0) {
      return "XPR2 resource " + std::to_string(i) + " is not TX2D";
    }
    const uint32_t ro = Be32(src, ent + 4u);
    const uint32_t rs = Be32(src, ent + 8u);
    if (rs != 40u || uint64_t(12u) + ro + 40u > old_data_base) {
      return "XPR2 TX2D descriptor " + std::to_string(i) + " has unexpected size or offset";
    }
    for (size_t b = 0u; b < 40u; ++b) existing_descs[i][b] = src[12u + ro + b];
  }

  // Validate retail Sheet 8 pair 1 (res[2] = 512x512 k_8 stage title sheet, res[3] = 256x1 8888 palette).
  const uint32_t p1_img_dw1 = Be32(existing_descs[2].data() + 20u);
  const uint32_t p1_img_dw2 = Be32(existing_descs[2].data() + 24u);
  const uint32_t p1_pal_dw1 = Be32(existing_descs[3].data() + 20u);
  const uint32_t p1_w = (p1_img_dw2 & 0x1FFFu) + 1u;
  const uint32_t p1_h = ((p1_img_dw2 >> 13) & 0x1FFFu) + 1u;
  const uint32_t p1_img_off = p1_img_dw1 & 0xFFFFF000u;
  const uint32_t p1_pal_off = p1_pal_dw1 & 0xFFFFF000u;
  const uint32_t p1_pal_endian = (p1_pal_dw1 >> 6) & 3u;
  if ((p1_img_dw1 & 0x3Fu) != 2u || p1_w != 512u || p1_h != 512u ||
      uint64_t(p1_img_off) + 512u * 512u > old_data_sz ||
      uint64_t(p1_pal_off) + 0x8000u > old_data_sz) {
    return "Sheet 8 pair 1 is not the retail 512x512 k_8 stage title sheet";
  }

  std::array<Rgba, 256> pal{};
  for (uint32_t i = 0u; i < 256u; ++i) {
    const size_t at = old_data_base + p1_pal_off + TiledOffset(i, 0u, 256u, 2u);
    if (p1_pal_endian == 2u) {
      pal[i] = {src[at + 1u], src[at + 2u], src[at + 3u], src[at + 0u]};
    } else {
      pal[i] = {src[at + 2u], src[at + 1u], src[at + 0u], src[at + 3u]};
    }
  }
  std::vector<uint8_t> pair1_img(512u * 512u, 0u);
  for (uint32_t y = 0u; y < 512u; ++y) {
    for (uint32_t x = 0u; x < 512u; ++x) {
      pair1_img[size_t(y) * 512u + x] = src[old_data_base + p1_img_off + TiledOffset(x, y, 512u, 0u)];
    }
  }

  // Extract retail glyphs directly from Sheet 8 pair 1 + synthesize only the 3 glyphs absent from retail titles.
  std::array<BannerGlyph, 128> glyphs{};
  struct RetailCut { char ch; uint32_t row, x0, x1; };
  constexpr RetailCut kCuts[] = {
      {'A', 10u, 157u, 177u}, {'C', 11u, 144u, 162u}, {'D', 10u, 195u, 213u}, {'E', 4u, 100u, 115u},
      {'H', 11u, 100u, 118u}, {'I', 2u, 115u, 122u},  {'K', 0u, 82u, 101u},   {'L', 3u, 153u, 169u},
      {'M', 10u, 233u, 254u}, {'N', 10u, 177u, 195u}, {'O', 10u, 213u, 233u}, {'P', 9u, 263u, 279u},
      {'R', 10u, 140u, 157u}, {'S', 4u, 83u, 99u},    {'T', 11u, 83u, 101u},  {'U', 2u, 262u, 280u},
      {'W', 7u, 141u, 164u},
  };
  for (const RetailCut& cut : kCuts) {
    glyphs[uint8_t(cut.ch)] = ExtractRetailPair1Glyph(pair1_img, pal, cut.row, cut.x0, cut.x1);
  }
  {
    BannerGlyph f = glyphs[uint8_t('E')];
    for (uint32_t y = 16u; y < 23u; ++y) {
      for (uint32_t x = 5u; x < f.width; ++x) {
        f.lum[size_t(y) * f.width + x] = 0.0f;
        f.alpha[size_t(y) * f.width + x] = 0.0f;
      }
    }
    glyphs[uint8_t('F')] = std::move(f);
  }
  glyphs[uint8_t('Z')] = BuildSynthGlyphZ();
  glyphs[uint8_t('Q')] = BuildSynthGlyphQ(glyphs[uint8_t('O')]);
  glyphs[uint8_t('2')] = BuildSynthGlyph2();

  // Separable Gaussian kernel matching pair 1's exact soft drop shadow (sigma = 2.1, radius = 5).
  constexpr int kRad = 5;
  std::array<float, 2 * kRad + 1> kern{};
  float ksum = 0.0f;
  for (int k = -kRad; k <= kRad; ++k) {
    const float v = std::exp(-0.5f * (static_cast<float>(k) / 2.1f) * (static_cast<float>(k) / 2.1f));
    kern[size_t(k + kRad)] = v;
    ksum += v;
  }
  for (float& v : kern) v /= ksum;

  std::vector<uint8_t> atlas_indices(size_t(kTitleAtlasWidth) * kTitleAtlasHeight, 0u);
  for (size_t row = 0u; row < specs.size(); ++row) {
    const std::string_view text = specs[row].text;
    struct Placed { int gx; const BannerGlyph* g; };
    std::vector<Placed> placed;
    int cur_x = 0;
    for (size_t i = 0u; i < text.size(); ++i) {
      const char ch = text[i];
      if (ch == ' ') {
        cur_x += 10;
        continue;
      }
      if (static_cast<unsigned char>(ch) >= 128u || glyphs[uint8_t(ch)].width == 0u) {
        return std::string("unsupported glyph in stage title banner: ") + ch;
      }
      const BannerGlyph& g = glyphs[uint8_t(ch)];
      const auto [lo, hi] = BannerGlyphTrimBounds(g);
      if (i > 0u && text[i - 1u] != ' ') {
        cur_x += BannerKerningGap(text[i - 1u], ch);
      }
      placed.push_back({cur_x - static_cast<int>(lo), &g});
      cur_x += static_cast<int>(hi - lo);
    }
    const int ox = (static_cast<int>(kTitleBannerWidth) - cur_x) / 2;

    std::vector<float> fg_l(size_t(kTitleBannerHeight) * kTitleBannerWidth, 0.0f);
    std::vector<float> fg_a(size_t(kTitleBannerHeight) * kTitleBannerWidth, 0.0f);
    for (const Placed& pl : placed) {
      for (uint32_t y = 0u; y < kTitleBannerHeight; ++y) {
        for (uint32_t x = 0u; x < pl.g->width; ++x) {
          const int tx = ox + pl.gx + static_cast<int>(x);
          if (tx < 0 || tx >= static_cast<int>(kTitleBannerWidth)) continue;
          const size_t si = size_t(y) * pl.g->width + x;
          const size_t di = size_t(y) * kTitleBannerWidth + static_cast<size_t>(tx);
          if (pl.g->alpha[si] > fg_a[di]) {
            fg_l[di] = pl.g->lum[si];
            fg_a[di] = pl.g->alpha[si];
          }
        }
      }
    }

    std::vector<float> sh_raw(size_t(kTitleBannerHeight) * kTitleBannerWidth, 0.0f);
    for (uint32_t y = 3u; y < kTitleBannerHeight; ++y) {
      for (uint32_t x = 1u; x < kTitleBannerWidth; ++x) {
        sh_raw[size_t(y) * kTitleBannerWidth + x] =
            fg_a[size_t(y - 3u) * kTitleBannerWidth + (x - 1u)] * (1.0f / 255.0f);
      }
    }
    std::vector<float> sh_tmp(size_t(kTitleBannerHeight) * kTitleBannerWidth, 0.0f);
    for (uint32_t y = 0u; y < kTitleBannerHeight; ++y) {
      for (uint32_t x = 0u; x < kTitleBannerWidth; ++x) {
        float acc = 0.0f;
        for (int k = -kRad; k <= kRad; ++k) {
          const int xx = static_cast<int>(x) + k;
          if (xx >= 0 && xx < static_cast<int>(kTitleBannerWidth)) {
            acc += sh_raw[size_t(y) * kTitleBannerWidth + static_cast<size_t>(xx)] * kern[size_t(k + kRad)];
          }
        }
        sh_tmp[size_t(y) * kTitleBannerWidth + x] = acc;
      }
    }
    for (uint32_t y = 0u; y < kTitleBannerHeight; ++y) {
      for (uint32_t x = 0u; x < kTitleBannerWidth; ++x) {
        float acc = 0.0f;
        for (int k = -kRad; k <= kRad; ++k) {
          const int yy = static_cast<int>(y) + k;
          if (yy >= 0 && yy < static_cast<int>(kTitleBannerHeight)) {
            acc += sh_tmp[size_t(yy) * kTitleBannerWidth + x] * kern[size_t(k + kRad)];
          }
        }
        const size_t di = size_t(y) * kTitleBannerWidth + x;
        const float fa = fg_a[di] * (1.0f / 255.0f);
        const float sa = std::min(1.0f, acc * 1.15f) * (168.0f / 255.0f);
        const float oa = fa + sa * (1.0f - fa);
        int lum_i = 0;
        int alpha_i = 0;
        if (oa >= 0.004f) {
          lum_i = static_cast<int>(std::lround((fg_l[di] * fa) / oa));
          alpha_i = static_cast<int>(std::lround(oa * 255.0f));
        }
        uint8_t best_idx = 0u;
        int64_t best_d = (1ll << 60);
        for (uint32_t pi = 0u; pi < 256u; ++pi) {
          if (alpha_i == 0 && pal[pi].a == 0u) {
            best_idx = static_cast<uint8_t>(pi);
            break;
          }
          const int64_t dr = int64_t(lum_i) - int64_t(pal[pi].r);
          const int64_t da = int64_t(alpha_i) - int64_t(pal[pi].a);
          const int64_t d = dr * dr + da * da * 2ll;
          if (d < best_d) {
            best_d = d;
            best_idx = static_cast<uint8_t>(pi);
          }
        }
        atlas_indices[size_t(row * kTitleBannerHeight + y) * kTitleAtlasWidth + x] = best_idx;
      }
    }
  }

  const uint32_t new_res_cnt = old_res_cnt + 2u;
  const uint64_t new_data_sz_64 = uint64_t(old_data_sz) + kTitleAtlasPairBytes;
  const uint32_t table_bytes = 16u + new_res_cnt * 16u;
  const uint32_t empty_name_file_off = table_bytes;
  const uint32_t desc_base_file_off = empty_name_file_off + 4u;
  const uint32_t need_hdr_end = desc_base_file_off + new_res_cnt * 40u;

  uint32_t new_hdr_end = static_cast<uint32_t>(old_data_base);
  if (need_hdr_end > new_hdr_end) {
    new_hdr_end = (need_hdr_end + 0xFFFu) & ~0xFFFu;
  }
  const uint32_t new_hdr_sz = new_hdr_end - 12u;
  if (uint64_t(new_hdr_end) + new_data_sz_64 > kSlotBuffer2Limit) {
    return "appended Sheet 8 title atlas would exceed 8 MiB SlotBuffer[2] capacity";
  }

  std::vector<uint8_t> out(size_t(new_hdr_end) + size_t(new_data_sz_64), 0u);
  out[0] = 'X'; out[1] = 'P'; out[2] = 'R'; out[3] = '2';
  PutBe32(out.data() + 4u, new_hdr_sz);
  PutBe32(out.data() + 8u, static_cast<uint32_t>(new_data_sz_64));
  PutBe32(out.data() + 12u, new_res_cnt);
  for (size_t i = 0u; i < old_data_sz; ++i) out[new_hdr_end + i] = src[old_data_base + i];

  const uint32_t name_rel_off = empty_name_file_off - 12u;
  const auto write_entry = [&](uint32_t idx, const uint8_t desc[40]) {
    const uint32_t desc_file_off = desc_base_file_off + idx * 40u;
    uint8_t* ent = out.data() + 16u + size_t(idx) * 16u;
    ent[0] = 'T'; ent[1] = 'X'; ent[2] = '2'; ent[3] = 'D';
    PutBe32(ent + 4u, desc_file_off - 12u);
    PutBe32(ent + 8u, 40u);
    PutBe32(ent + 12u, name_rel_off);
    for (size_t b = 0u; b < 40u; ++b) out[desc_file_off + b] = desc[b];
  };
  for (uint32_t i = 0u; i < old_res_cnt; ++i) {
    write_entry(i, existing_descs[i].data());
  }

  const uint32_t img_data_off = old_data_sz;
  const uint32_t pal_data_off = old_data_sz + 0x10000u;

  // Verified 512-wide k_8 TX2D descriptor from retail spStgW.xpr res[0]/res[2] (dw0 = 0x84000002 -> pitch 16 = 512 px).
  uint8_t img_desc[40] = {};
  PutBe32(img_desc + 0u, 0x00030001u);
  PutBe32(img_desc + 4u, 0x00000000u);
  PutBe32(img_desc + 8u, 0xFFFF0000u);
  PutBe32(img_desc + 12u, 0xFFFF0000u);
  PutBe32(img_desc + 16u, 0x84000002u);
  PutBe32(img_desc + 20u, (img_data_off & 0xFFFFF000u) | 0x02u);
  PutBe32(img_desc + 24u, ((kTitleAtlasHeight - 1u) << 13) | (kTitleAtlasWidth - 1u));
  PutBe32(img_desc + 28u, 0x00001400u);
  PutBe32(img_desc + 32u, 0x00000000u);
  PutBe32(img_desc + 36u, 0x00000200u);

  uint8_t pal_desc[40] = {};
  PutBe32(pal_desc + 0u, 0x00030001u);
  PutBe32(pal_desc + 4u, 0x00000000u);
  PutBe32(pal_desc + 8u, 0xFFFF0000u);
  PutBe32(pal_desc + 12u, 0xFFFF0000u);
  PutBe32(pal_desc + 16u, 0x82000002u);
  PutBe32(pal_desc + 20u, (pal_data_off & 0xFFFFF000u) | 0x86u);
  PutBe32(pal_desc + 24u, 0x000000FFu);
  PutBe32(pal_desc + 28u, 0x00000C14u);
  PutBe32(pal_desc + 32u, 0x00000000u);
  PutBe32(pal_desc + 36u, 0x00000200u);

  write_entry(old_res_cnt + 0u, img_desc);
  write_entry(old_res_cnt + 1u, pal_desc);

  uint8_t* img_dst = out.data() + new_hdr_end + img_data_off;
  for (uint32_t y = 0u; y < kTitleAtlasHeight; ++y) {
    for (uint32_t x = 0u; x < kTitleAtlasWidth; ++x) {
      img_dst[TiledOffset(x, y, kTitleAtlasWidth, 0u)] = atlas_indices[size_t(y) * kTitleAtlasWidth + x];
    }
  }
  uint8_t* pal_dst = out.data() + new_hdr_end + pal_data_off;
  for (uint32_t i = 0u; i < 256u; ++i) {
    const uint32_t at = TiledOffset(i, 0u, 256u, 2u);
    pal_dst[at + 0u] = pal[i].a;
    pal_dst[at + 1u] = pal[i].r;
    pal_dst[at + 2u] = pal[i].g;
    pal_dst[at + 3u] = pal[i].b;
  }

  *out_banner_img_idx = old_res_cnt / 2u;
  *xpr = std::move(out);
  return {};
}

ThumbBuildResult BuildStageThumbOverlay(const std::filesystem::path& game_root,
                                        const std::filesystem::path& doa2u_source,
                                        std::span<const std::string> listed_stage_names,
                                        std::shared_ptr<const afs::Overlay> over) {
  ThumbBuildResult res;
  std::vector<const StageThumbSpec*> specs;
  for (const std::string& name : listed_stage_names) {
    const StageThumbSpec* sp = LookupThumbSpecByName(name);
    if (!sp) continue;
    const bool dup = std::any_of(specs.begin(), specs.end(),
                                 [sp](const StageThumbSpec* cur) { return cur->virtual_base_id == sp->virtual_base_id; });
    if (!dup) specs.push_back(sp);
  }

  std::vector<std::vector<Rgba>> thumbs_43;
  std::vector<std::vector<Rgba>> thumbs_169;
  if (specs.empty()) {
    res.thumb_warning = "no recognized DOA2U stages listed";
  } else if (doa2u_source.empty()) {
    res.thumb_warning = "no doa4_doa2u_source configured";
  } else {
    std::vector<uint8_t> sp_stgsel;
    std::string stg_err = ReadSpStgselFromSource(doa2u_source, &sp_stgsel);
    if (!stg_err.empty()) {
      res.thumb_warning = std::move(stg_err);
    } else {
      thumbs_43.reserve(specs.size());
      thumbs_169.reserve(specs.size());
      bool thumbs_ok = true;
      for (const StageThumbSpec* sp : specs) {
        std::vector<Rgba> raw_43, raw_169;
        std::string e43 = ExtractDoa2uThumb(sp_stgsel, sp->pair_43, sp->bottom_43, &raw_43);
        if (!e43.empty()) {
          res.thumb_warning = std::move(e43);
          thumbs_ok = false;
          break;
        }
        std::string e169 = ExtractDoa2uThumb(sp_stgsel, sp->pair_169, sp->bottom_169, &raw_169);
        if (!e169.empty()) {
          res.thumb_warning = std::move(e169);
          thumbs_ok = false;
          break;
        }
        thumbs_43.push_back(ScaleThumb90x64To160x96(raw_43));
        thumbs_169.push_back(ScaleThumb90x64To160x96(raw_169));
      }
      if (thumbs_ok) {
        for (const StageThumbSpec* sp : specs) res.virtual_base_ids.push_back(sp->virtual_base_id);
      } else {
        thumbs_43.clear();
        thumbs_169.clear();
      }
    }
  }

  std::shared_ptr<const afs::Source> original;
  if (over) {
    original = std::make_shared<OverlayAsSource>(std::move(over));
  } else {
    original = afs::FileSource::Open(game_root / kSprArchive);
  }
  if (!original) {
    res.error = "cannot open spr.afs";
    return res;
  }
  std::string why;
  const std::optional<afs::Toc> toc = afs::ReadToc(*original, &why);
  if (!toc) {
    res.error = "spr.afs: " + why;
    return res;
  }
  if (toc->count <= kSprStgW) {
    res.error = "spr.afs has only " + std::to_string(toc->count) + " entries";
    return res;
  }

  std::vector<uint8_t> stg_n(toc->sizes[kSprStgN]);
  std::vector<uint8_t> stg_w(toc->sizes[kSprStgW]);
  if (!original->Read(toc->offsets[kSprStgN], stg_n.data(), stg_n.size()) ||
      !original->Read(toc->offsets[kSprStgW], stg_w.data(), stg_w.size())) {
    res.error = "spr.afs: cannot read spStgN.xpr or spStgW.xpr";
    return res;
  }

  if (!thumbs_43.empty()) {
    uint32_t first_n = 0u, first_w = 0u;
    res.error = AppendThumbsToStageXpr(&stg_n, thumbs_43, &first_n);
    if (!res.error.empty()) {
      res.error = "spStgN.xpr: " + res.error;
      return res;
    }
    res.error = AppendThumbsToStageXpr(&stg_w, thumbs_169, &first_w);
    if (!res.error.empty()) {
      res.error = "spStgW.xpr: " + res.error;
      return res;
    }
    if (first_n != kSheet8OrigEntryCount || first_w != kSheet8OrigEntryCount || stg_n.size() != stg_w.size()) {
      res.error = "spStgN.xpr and spStgW.xpr layouts do not match retail Sheet 8";
      return res;
    }
  }

  // Compose retail-font DOA2U Stage Select title banners directly from Sheet 8 pair 1 into both spStgN and spStgW.
  {
    std::vector<uint8_t> cand_n = stg_n;
    std::vector<uint8_t> cand_w = stg_w;
    uint32_t banner_n = 0u, banner_w = 0u;
    const std::string en = AppendTitleBannersToStageXpr(&cand_n, kTitleSpecs, &banner_n);
    const std::string ew = AppendTitleBannersToStageXpr(&cand_w, kTitleSpecs, &banner_w);
    if (en.empty() && ew.empty() && banner_n == banner_w && cand_n.size() == cand_w.size()) {
      stg_n = std::move(cand_n);
      stg_w = std::move(cand_w);
      for (const StageTitleSpec& ts : kTitleSpecs) res.title_virtual_ids.push_back(ts.virtual_base_id);
    } else if (res.virtual_base_ids.empty()) {
      res.error = !en.empty() ? ("spStgN.xpr titles: " + en)
                              : (!ew.empty() ? ("spStgW.xpr titles: " + ew) : "title banner sheets mismatched");
      return res;
    }
  }

  if (res.virtual_base_ids.empty() && res.title_virtual_ids.empty()) {
    res.error = res.thumb_warning.empty() ? "nothing composed into Sheet 8" : res.thumb_warning;
    return res;
  }

  const uint32_t new_size = static_cast<uint32_t>(stg_n.size());
  std::vector<afs::Replacement> replacements;
  replacements.push_back({kSprStgN, std::make_shared<afs::MemorySource>(std::move(stg_n))});
  replacements.push_back({kSprStgW, std::make_shared<afs::MemorySource>(std::move(stg_w))});
  res.overlay = afs::Overlay::Build(original, std::move(replacements), &why);
  if (!res.overlay) {
    res.error = "spr.afs: " + why;
    return res;
  }
  res.new_xpr_size = new_size;
  return res;
}

std::string InstallSheet8Extension(const GuestBytes& guest, const AllocFn& alloc,
                                   std::span<const uint8_t> virtual_base_ids, uint32_t new_xpr_size,
                                   std::vector<std::pair<uint8_t, uint32_t>>* out_sprites,
                                   std::span<const uint8_t> title_virtual_ids,
                                   std::vector<std::pair<uint8_t, uint32_t>>* out_title_sprites) {
  if (!alloc || !out_sprites) return "missing allocator or output";
  out_sprites->clear();
  if (out_title_sprites) out_title_sprites->clear();
  if (virtual_base_ids.empty() && title_virtual_ids.empty()) return "no stage thumbnails or titles to register";
  if (title_virtual_ids.size() > kTitleAtlasHeight / kTitleBannerHeight) return "too many stage title banners";
  if (new_xpr_size < kSheet8OrigSlotSize || new_xpr_size > kSlotBuffer2Limit) {
    return "new Sheet 8 size out of SlotBuffer[2] bounds";
  }

  const uint32_t orig_rects = guest.ReadBe32(kSheet8RectsPtrAddr);
  const uint32_t orig_planes = guest.ReadBe32(kSheet8PlanesPtrAddr);
  const uint16_t orig_entries = GuestReadBe16(guest, kSheet8EntryCountAddr);
  const uint32_t orig_slot_sz = guest.ReadBe32(kSheet8SlotSizeAddr);
  if (orig_rects != kSheet8OrigRectsAddr || orig_planes != kSheet8OrigPlanesAddr ||
      orig_entries != kSheet8OrigEntryCount || orig_slot_sz != kSheet8OrigSlotSize) {
    return "Sheet 8 guest tables do not match retail layout";
  }

  const uint32_t thumb_cnt = static_cast<uint32_t>(virtual_base_ids.size());
  const uint32_t title_cnt = static_cast<uint32_t>(title_virtual_ids.size());
  const uint32_t new_rect_count = kSheet8OrigRectCount + thumb_cnt + title_cnt;
  const uint32_t new_entry_count = kSheet8OrigEntryCount + thumb_cnt + (title_cnt > 0u ? 1u : 0u);
  const uint32_t new_rects_addr = alloc(new_rect_count * 12u);
  const uint32_t new_planes_addr = alloc(new_entry_count * 8u);
  if (new_rects_addr == 0u || new_planes_addr == 0u) {
    return "guest heap allocation for extended Sheet 8 failed";
  }

  // Copy all 45 original Sheet 8 UiSpriteRect records verbatim.
  for (uint32_t i = 0u; i < kSheet8OrigRectCount * 12u; ++i) {
    guest.Write(new_rects_addr + i, guest.Read(orig_rects + i));
  }
  // Append new 160x96 thumbnail UiSpriteRect records (sheet=8, img=15+k) -> sprite IDs 0x0008002D + k.
  for (uint32_t k = 0u; k < thumb_cnt; ++k) {
    uint8_t rec[12] = {};
    PutBe16(rec + 0u, 0u);
    PutBe16(rec + 2u, 0u);
    PutBe16(rec + 4u, static_cast<uint16_t>(kThumbWidth));
    PutBe16(rec + 6u, static_cast<uint16_t>(kThumbHeight));
    PutBe16(rec + 8u, static_cast<uint16_t>(kSheet8Index));
    PutBe16(rec + 10u, static_cast<uint16_t>(kSheet8OrigEntryCount + k));
    const uint32_t dst = new_rects_addr + (kSheet8OrigRectCount + k) * 12u;
    for (uint32_t j = 0u; j < 12u; ++j) guest.Write(dst + j, rec[j]);
    const uint32_t sprite_id = (kSheet8Index << 16) | (kSheet8OrigRectCount + k);
    out_sprites->push_back({virtual_base_ids[k], sprite_id});
  }
  // Append new 393x32 retail-font title banner UiSpriteRect records (sheet=8, img=15+thumb_cnt).
  const uint16_t banner_img = static_cast<uint16_t>(kSheet8OrigEntryCount + thumb_cnt);
  for (uint32_t j = 0u; j < title_cnt; ++j) {
    const uint16_t y0 = static_cast<uint16_t>(j * kTitleBannerHeight);
    const uint16_t y1 = static_cast<uint16_t>(y0 + kTitleBannerHeight);
    uint8_t rec[12] = {};
    PutBe16(rec + 0u, 0u);
    PutBe16(rec + 2u, y0);
    PutBe16(rec + 4u, static_cast<uint16_t>(kTitleBannerWidth));
    PutBe16(rec + 6u, y1);
    PutBe16(rec + 8u, static_cast<uint16_t>(kSheet8Index));
    PutBe16(rec + 10u, banner_img);
    const uint32_t rec_idx = kSheet8OrigRectCount + thumb_cnt + j;
    const uint32_t dst = new_rects_addr + rec_idx * 12u;
    for (uint32_t b = 0u; b < 12u; ++b) guest.Write(dst + b, rec[b]);
    if (out_title_sprites) {
      out_title_sprites->push_back({title_virtual_ids[j], (kSheet8Index << 16) | rec_idx});
    }
  }

  // Zero-initialize the extended GfxTexturePlanes array.
  for (uint32_t i = 0u; i < new_entry_count * 8u; ++i) {
    guest.Write(new_planes_addr + i, 0u);
  }

  // Commit the 4 Sheet 8 pointers/sizes once both allocations are fully populated.
  GuestWriteBe32(guest, kSheet8RectsPtrAddr, new_rects_addr);
  GuestWriteBe32(guest, kSheet8PlanesPtrAddr, new_planes_addr);
  GuestWriteBe16(guest, kSheet8EntryCountAddr, static_cast<uint16_t>(new_entry_count));
  GuestWriteBe32(guest, kSheet8SlotSizeAddr, new_xpr_size);
  return {};
}

}  // namespace doa4::doa2u_thumbs
