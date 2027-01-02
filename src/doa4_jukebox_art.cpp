#include "doa4_jukebox_art.h"

#include <algorithm>
#include <array>
#include <cctype>
#include <cmath>
#include <cstring>
#include <fstream>
#include <initializer_list>
#include <limits>
#include <string>
#include <string_view>

#include "doa4_durable.h"
#include "doa4_jukebox_containers.h"
#include "doa4_utf8.h"
#include "doa4_xdvdfs.h"
#include "miniz.h"

namespace doa4::jukebox_art {

namespace fs = std::filesystem;
namespace containers = doa4::jukebox::containers;
using doa4::jukebox::Game;
using doa4::jukebox::GameKey;

namespace {

constexpr int kCardSize = 512;
constexpr uint32_t kMaxTexDim = 4096u;
constexpr uint64_t kMaxAfsEntryBytes = 32ull * 1024ull * 1024ull;
constexpr uint64_t kMaxXbeBytes = 32ull * 1024ull * 1024ull;
constexpr uint64_t kMaxXtImageBytes = 1024ull * 1024ull;
constexpr char kArtRevisionTag[] = "doa4_art_rev\0" "4";
constexpr size_t kArtRevisionTagLen = sizeof(kArtRevisionTag) - 1u;

uint16_t ReadLe16(const uint8_t* p) noexcept {
  return static_cast<uint16_t>(uint32_t(p[0]) | (uint32_t(p[1]) << 8));
}

uint32_t ReadLe32(const uint8_t* p) noexcept {
  return uint32_t(p[0]) | (uint32_t(p[1]) << 8) | (uint32_t(p[2]) << 16) | (uint32_t(p[3]) << 24);
}

uint32_t ReadBe32(const uint8_t* p) noexcept {
  return (uint32_t(p[0]) << 24) | (uint32_t(p[1]) << 16) | (uint32_t(p[2]) << 8) | uint32_t(p[3]);
}

void AppendBe32(std::vector<uint8_t>& out, uint32_t v) {
  out.push_back(static_cast<uint8_t>((v >> 24) & 0xFFu));
  out.push_back(static_cast<uint8_t>((v >> 16) & 0xFFu));
  out.push_back(static_cast<uint8_t>((v >> 8) & 0xFFu));
  out.push_back(static_cast<uint8_t>(v & 0xFFu));
}

void AppendPngChunk(std::vector<uint8_t>& out, const char type[4], std::span<const uint8_t> data) {
  AppendBe32(out, static_cast<uint32_t>(data.size()));
  const size_t type_pos = out.size();
  out.insert(out.end(), type, type + 4);
  out.insert(out.end(), data.begin(), data.end());
  mz_ulong crc = mz_crc32(MZ_CRC32_INIT, out.data() + type_pos, 4u + data.size());
  AppendBe32(out, static_cast<uint32_t>(crc));
}

bool EqualsIgnoreCaseAscii(std::string_view a, std::string_view b) {
  if (a.size() != b.size()) return false;
  for (size_t i = 0; i < a.size(); ++i) {
    if (std::tolower(static_cast<unsigned char>(a[i])) !=
        std::tolower(static_cast<unsigned char>(b[i]))) {
      return false;
    }
  }
  return true;
}

fs::path FindChildCaseInsensitive(const fs::path& dir, std::string_view name) {
  const fs::path exact = dir / doa4::PathFromUtf8(name);
  std::error_code ec;
  if (fs::exists(exact, ec) && !ec) return exact;

  ec.clear();
  if (!fs::is_directory(dir, ec) || ec) return {};
  for (const auto& entry : fs::directory_iterator(dir, ec)) {
    if (ec) break;
    const std::string entry_name = doa4::Utf8(entry.path().filename());
    if (EqualsIgnoreCaseAscii(entry_name, name)) return entry.path();
  }
  return {};
}

fs::path FindRelPathCaseInsensitive(const fs::path& root, std::string_view rel_path) {
  fs::path cur = root;
  size_t pos = 0u;
  while (pos < rel_path.size()) {
    const size_t slash = rel_path.find('/', pos);
    const std::string_view part =
        (slash == std::string_view::npos) ? rel_path.substr(pos) : rel_path.substr(pos, slash - pos);
    if (!part.empty()) {
      cur = FindChildCaseInsensitive(cur, part);
      if (cur.empty()) return {};
    }
    if (slash == std::string_view::npos) break;
    pos = slash + 1u;
  }
  return cur;
}

// Local source reader supporting both extracted folders and Xbox/360 XDVDFS .iso files.
struct ArtSource {
  bool is_iso = false;
  fs::path folder_root;
  doa4::xdvdfs::FileSource iso_source;
  std::optional<doa4::xdvdfs::Volume> iso_volume;

  struct Blob {
    bool is_iso = false;
    fs::path disk_path;
    uint64_t iso_offset = 0;
    uint64_t size = 0;
  };

  bool Open(const fs::path& path) {
    if (path.empty()) return false;
    std::error_code ec;
    if (fs::is_directory(path, ec) && !ec) {
      is_iso = false;
      folder_root = path;
      return true;
    }
    ec.clear();
    if (!fs::is_regular_file(path, ec) || ec) return false;
    if (!iso_source.Open(path)) return false;
    doa4::xdvdfs::Error err = doa4::xdvdfs::Error::kNone;
    auto vol = doa4::xdvdfs::ReadVolume(iso_source, &err);
    if (!vol) {
      return false;
    }
    is_iso = true;
    iso_volume = std::move(*vol);
    return true;
  }

  std::optional<Blob> FindFile(std::initializer_list<std::string_view> candidates,
                               bool check_parent_dir = false) const {
    if (is_iso) {
      if (!iso_volume) return std::nullopt;
      for (std::string_view rel : candidates) {
        if (const auto* entry = doa4::xdvdfs::FindFile(*iso_volume, rel)) {
          Blob b;
          b.is_iso = true;
          b.iso_offset = entry->offset;
          b.size = entry->size;
          return b;
        }
      }
      return std::nullopt;
    }

    auto try_root = [](const fs::path& root,
                       std::initializer_list<std::string_view> rels) -> std::optional<Blob> {
      if (root.empty()) return std::nullopt;
      for (std::string_view rel : rels) {
        const fs::path p = FindRelPathCaseInsensitive(root, rel);
        if (p.empty()) continue;
        std::error_code ec;
        if (!fs::is_regular_file(p, ec) || ec) continue;
        const uint64_t sz = fs::file_size(p, ec);
        if (ec) continue;
        Blob b;
        b.is_iso = false;
        b.disk_path = p;
        b.size = sz;
        return b;
      }
      return std::nullopt;
    };

    if (auto found = try_root(folder_root, candidates)) return found;
    if (check_parent_dir) {
      const fs::path parent = folder_root.parent_path();
      if (!parent.empty() && parent != folder_root) {
        return try_root(parent, candidates);
      }
    }
    return std::nullopt;
  }

  bool OpenBlobReader(const Blob& blob, std::ifstream& file_out, containers::ReadAtFn& read_at) {
    if (blob.is_iso) {
      read_at = [this, off0 = blob.iso_offset, sz = blob.size](uint64_t off, void* dst,
                                                                size_t n) -> bool {
        if (off > sz || n > sz - off) return false;
        return iso_source.Read(off0 + off, dst, n);
      };
      return true;
    }
    file_out.close();
    file_out.clear();
    file_out.open(blob.disk_path, std::ios::binary);
    if (!file_out.is_open()) return false;
    read_at = [&file_out, sz = blob.size](uint64_t off, void* dst, size_t n) -> bool {
      if (off > sz || n > sz - off) return false;
      file_out.clear();
      file_out.seekg(static_cast<std::streamoff>(off), std::ios::beg);
      if (!file_out) return false;
      file_out.read(static_cast<char*>(dst), static_cast<std::streamsize>(n));
      return file_out.gcount() == static_cast<std::streamsize>(n);
    };
    return true;
  }

  std::optional<std::vector<uint8_t>> ReadBlobAll(const Blob& blob, uint64_t max_bytes) {
    if (blob.size == 0u || blob.size > max_bytes) return std::nullopt;
    std::ifstream file;
    containers::ReadAtFn read_at;
    if (!OpenBlobReader(blob, file, read_at)) return std::nullopt;
    std::vector<uint8_t> buf(static_cast<size_t>(blob.size));
    if (!read_at(0u, buf.data(), buf.size())) return std::nullopt;
    return buf;
  }

  std::optional<std::vector<uint8_t>> ReadAfsEntryByName(const Blob& afs_blob,
                                                         std::string_view entry_name) {
    std::ifstream file;
    containers::ReadAtFn read_at;
    if (!OpenBlobReader(afs_blob, file, read_at)) return std::nullopt;
    std::vector<containers::AfsEntry> entries;
    if (!containers::ParseAfsTable(read_at, afs_blob.size, entries)) return std::nullopt;
    for (const auto& e : entries) {
      if (EqualsIgnoreCaseAscii(e.name, entry_name)) {
        if (e.size == 0u || e.size > kMaxAfsEntryBytes) return std::nullopt;
        if (uint64_t(e.offset) + uint64_t(e.size) > afs_blob.size) return std::nullopt;
        std::vector<uint8_t> out(e.size);
        if (!read_at(e.offset, out.data(), out.size())) return std::nullopt;
        return out;
      }
    }
    return std::nullopt;
  }

  std::optional<std::vector<uint8_t>> ReadAfsEntryBySlot(const Blob& afs_blob, uint32_t slot) {
    std::ifstream file;
    containers::ReadAtFn read_at;
    if (!OpenBlobReader(afs_blob, file, read_at)) return std::nullopt;
    std::vector<containers::AfsEntry> entries;
    if (!containers::ParseAfsTable(read_at, afs_blob.size, entries) || slot >= entries.size()) {
      return std::nullopt;
    }
    const auto& e = entries[slot];
    if (e.size == 0u || e.size > kMaxAfsEntryBytes) return std::nullopt;
    if (uint64_t(e.offset) + uint64_t(e.size) > afs_blob.size) return std::nullopt;
    std::vector<uint8_t> out(e.size);
    if (!read_at(e.offset, out.data(), out.size())) return std::nullopt;
    return out;
  }
};

// ---- Xbox 360 Xenos 2D Untiling & XPR2 Decoder --------------------------------------------------

size_t XenosTiled2DTexelIndex(uint32_t x, uint32_t y, uint32_t width_aligned,
                              uint32_t log2_bpp) noexcept {
  const uint32_t macro = ((x >> 5) + (y >> 5) * (width_aligned >> 5)) << (log2_bpp + 7u);
  const uint32_t micro = ((x & 7u) + ((y & 6u) << 2)) << log2_bpp;
  const uint32_t offset =
      macro + ((micro & ~15u) << 1) + (micro & 15u) + ((y & 8u) << (3u + log2_bpp));
  const uint32_t tiled_bytes = ((offset & ~511u) << 3) + ((offset & 448u) << 2) + (offset & 63u) +
                               ((y & 16u) << 7) + (((((y & 8u) >> 2) + (x >> 3)) & 3u) << 6);
  return static_cast<size_t>(tiled_bytes >> log2_bpp);
}

struct Xpr2Tx2d {
  bool tiled = false;
  uint32_t base_off = 0;
  uint32_t endian = 0;
  uint32_t fmt = 0;
  uint32_t width = 0;
  uint32_t height = 0;
  std::array<uint8_t, 4> swizzle{};
};

std::optional<Xpr2Tx2d> ParseXpr2Tx2dAt(std::span<const uint8_t> blob, size_t idx,
                                        uint32_t res_cnt) {
  if (idx >= res_cnt) return std::nullopt;
  const size_t entry_off = 16u + idx * 16u;
  if (entry_off + 16u > blob.size()) return std::nullopt;
  if (std::memcmp(blob.data() + entry_off, "TX2D", 4) != 0) return std::nullopt;
  const uint32_t desc_off = ReadBe32(blob.data() + entry_off + 4u);
  const uint32_t desc_sz = ReadBe32(blob.data() + entry_off + 8u);
  if (desc_sz < 24u) return std::nullopt;
  const uint64_t desc_start = 12ull + uint64_t(desc_off);
  if (desc_start + uint64_t(desc_sz) > blob.size()) return std::nullopt;
  const uint8_t* fc_ptr = blob.data() + static_cast<size_t>(desc_start + desc_sz - 24u);
  const uint32_t fc0 = ReadBe32(fc_ptr + 0u);
  const uint32_t fc1 = ReadBe32(fc_ptr + 4u);
  const uint32_t fc2 = ReadBe32(fc_ptr + 8u);
  const uint32_t fc3 = ReadBe32(fc_ptr + 12u);

  Xpr2Tx2d tx;
  tx.tiled = ((fc0 >> 31) & 1u) != 0u;
  tx.base_off = fc1 & 0xFFFFF000u;
  tx.endian = (fc1 >> 6) & 3u;
  tx.fmt = fc1 & 0x3Fu;
  tx.width = (fc2 & 0x1FFFu) + 1u;
  tx.height = ((fc2 >> 13) & 0x1FFFu) + 1u;
  for (int k = 0; k < 4; ++k) {
    tx.swizzle[static_cast<size_t>(k)] = static_cast<uint8_t>((fc3 >> (1 + 3 * k)) & 7u);
  }
  if (tx.width == 0u || tx.height == 0u || tx.width > kMaxTexDim || tx.height > kMaxTexDim) {
    return std::nullopt;
  }
  return tx;
}

std::array<uint8_t, 4> DecodeXenosRgba8888Texel(const uint8_t* p, uint32_t endian,
                                               const std::array<uint8_t, 4>& sw) noexcept {
  uint32_t v = 0u;
  if (endian == 2u) {
    v = ReadBe32(p);
  } else if (endian == 1u) {
    v = (uint32_t(p[1]) << 0) | (uint32_t(p[0]) << 8) | (uint32_t(p[3]) << 16) |
        (uint32_t(p[2]) << 24);
  } else {
    v = ReadLe32(p);
  }
  const uint8_t comp[4] = {
      static_cast<uint8_t>(v & 0xFFu),
      static_cast<uint8_t>((v >> 8) & 0xFFu),
      static_cast<uint8_t>((v >> 16) & 0xFFu),
      static_cast<uint8_t>((v >> 24) & 0xFFu),
  };
  auto pick = [&](uint8_t s) -> uint8_t {
    if (s < 4u) return comp[s];
    if (s == 4u) return 0u;
    if (s == 5u) return 255u;
    return 255u;
  };
  return {pick(sw[0]), pick(sw[1]), pick(sw[2]), pick(sw[3])};
}

std::optional<RgbaImage> DecodeXpr2Rgba8888(std::span<const uint8_t> data_region,
                                            const Xpr2Tx2d& tx) {
  if (tx.base_off >= data_region.size()) return std::nullopt;
  const uint8_t* base = data_region.data() + tx.base_off;
  const size_t avail = data_region.size() - tx.base_off;
  const uint32_t w_aligned = tx.tiled ? ((tx.width + 31u) & ~31u) : tx.width;

  RgbaImage img;
  img.width = static_cast<int>(tx.width);
  img.height = static_cast<int>(tx.height);
  img.pixels.resize(static_cast<size_t>(tx.width) * static_cast<size_t>(tx.height) * 4u);

  for (uint32_t y = 0; y < tx.height; ++y) {
    for (uint32_t x = 0; x < tx.width; ++x) {
      const size_t tex_idx = tx.tiled ? XenosTiled2DTexelIndex(x, y, w_aligned, 2u)
                                      : (static_cast<size_t>(y) * tx.width + x);
      const size_t byte_off = tex_idx * 4u;
      if (byte_off + 4u > avail) return std::nullopt;
      const auto rgba = DecodeXenosRgba8888Texel(base + byte_off, tx.endian, tx.swizzle);
      const size_t dst = (static_cast<size_t>(y) * tx.width + x) * 4u;
      img.pixels[dst + 0] = rgba[0];
      img.pixels[dst + 1] = rgba[1];
      img.pixels[dst + 2] = rgba[2];
      img.pixels[dst + 3] = rgba[3];
    }
  }
  return img;
}

// ---- OG Xbox Morton Unswizzle & DXT1 Decoder ----------------------------------------------------

size_t OgXboxSwizzleIndex(uint32_t x, uint32_t y, uint32_t width, uint32_t height) noexcept {
  uint32_t idx = 0u;
  uint32_t bit = 1u;
  uint32_t mx = width;
  uint32_t my = height;
  while (mx > 1u || my > 1u) {
    if (mx > 1u) {
      if (x & 1u) idx |= bit;
      x >>= 1;
      bit <<= 1;
      mx >>= 1;
    }
    if (my > 1u) {
      if (y & 1u) idx |= bit;
      y >>= 1;
      bit <<= 1;
      my >>= 1;
    }
  }
  return static_cast<size_t>(idx);
}

std::optional<RgbaImage> DecodeDxt1(const uint8_t* src, size_t avail, uint32_t width,
                                    uint32_t height) {
  if ((width % 4u) != 0u || (height % 4u) != 0u) return std::nullopt;
  const uint32_t bw = width / 4u;
  const uint32_t bh = height / 4u;
  const size_t need = static_cast<size_t>(bw) * static_cast<size_t>(bh) * 8u;
  if (need > avail) return std::nullopt;

  RgbaImage img;
  img.width = static_cast<int>(width);
  img.height = static_cast<int>(height);
  img.pixels.resize(static_cast<size_t>(width) * static_cast<size_t>(height) * 4u, 255u);

  auto expand565 = [](uint16_t c) -> std::array<uint8_t, 4> {
    const uint8_t r = static_cast<uint8_t>(((c >> 11) & 31u) * 255u / 31u);
    const uint8_t g = static_cast<uint8_t>(((c >> 5) & 63u) * 255u / 63u);
    const uint8_t b = static_cast<uint8_t>((c & 31u) * 255u / 31u);
    return {r, g, b, 255u};
  };

  for (uint32_t by = 0; by < bh; ++by) {
    for (uint32_t bx = 0; bx < bw; ++bx) {
      const uint8_t* blk = src + (static_cast<size_t>(by) * bw + bx) * 8u;
      const uint16_t c0 = ReadLe16(blk);
      const uint16_t c1 = ReadLe16(blk + 2);
      const uint32_t bits = ReadLe32(blk + 4);
      std::array<std::array<uint8_t, 4>, 4> pal{};
      pal[0] = expand565(c0);
      pal[1] = expand565(c1);
      if (c0 > c1) {
        for (size_t k = 0; k < 3; ++k) {
          pal[2][k] = static_cast<uint8_t>((2u * pal[0][k] + pal[1][k] + 1u) / 3u);
          pal[3][k] = static_cast<uint8_t>((pal[0][k] + 2u * pal[1][k] + 1u) / 3u);
        }
        pal[2][3] = 255u;
        pal[3][3] = 255u;
      } else {
        for (size_t k = 0; k < 3; ++k) {
          pal[2][k] = static_cast<uint8_t>((pal[0][k] + pal[1][k]) / 2u);
        }
        pal[2][3] = 255u;
        pal[3] = {0u, 0u, 0u, 0u};
      }
      for (uint32_t py = 0; py < 4u; ++py) {
        for (uint32_t px = 0; px < 4u; ++px) {
          const uint32_t ci = (bits >> (2u * (py * 4u + px))) & 3u;
          const size_t dst =
              (static_cast<size_t>(by * 4u + py) * width + (bx * 4u + px)) * 4u;
          img.pixels[dst + 0] = pal[ci][0];
          img.pixels[dst + 1] = pal[ci][1];
          img.pixels[dst + 2] = pal[ci][2];
          img.pixels[dst + 3] = pal[ci][3];
        }
      }
    }
  }
  return img;
}

// ---- Image Processing & Compositing Helpers -----------------------------------------------------

struct Rect {
  int x = 0;
  int y = 0;
  int w = 0;
  int h = 0;
};

RgbaImage CropImage(const RgbaImage& src, Rect r) {
  r.x = std::clamp(r.x, 0, src.width);
  r.y = std::clamp(r.y, 0, src.height);
  r.w = std::clamp(r.w, 0, src.width - r.x);
  r.h = std::clamp(r.h, 0, src.height - r.y);
  RgbaImage out;
  out.width = r.w;
  out.height = r.h;
  out.pixels.resize(static_cast<size_t>(r.w) * static_cast<size_t>(r.h) * 4u);
  for (int y = 0; y < r.h; ++y) {
    const uint8_t* row = src.pixels.data() +
                         (static_cast<size_t>(r.y + y) * static_cast<size_t>(src.width) +
                          static_cast<size_t>(r.x)) *
                             4u;
    std::memcpy(out.pixels.data() + static_cast<size_t>(y) * static_cast<size_t>(r.w) * 4u, row,
                static_cast<size_t>(r.w) * 4u);
  }
  return out;
}

std::optional<RgbaImage> TrimByAlpha(const RgbaImage& src, uint8_t min_alpha, int pad = 2) {
  int min_x = src.width, min_y = src.height, max_x = -1, max_y = -1;
  for (int y = 0; y < src.height; ++y) {
    for (int x = 0; x < src.width; ++x) {
      const uint8_t a = src.pixels[(static_cast<size_t>(y) * src.width + x) * 4u + 3u];
      if (a >= min_alpha) {
        min_x = std::min(min_x, x);
        min_y = std::min(min_y, y);
        max_x = std::max(max_x, x);
        max_y = std::max(max_y, y);
      }
    }
  }
  if (max_x < min_x || max_y < min_y) return std::nullopt;
  min_x = std::max(0, min_x - pad);
  min_y = std::max(0, min_y - pad);
  max_x = std::min(src.width - 1, max_x + pad);
  max_y = std::min(src.height - 1, max_y + pad);
  return CropImage(src, {min_x, min_y, max_x - min_x + 1, max_y - min_y + 1});
}

std::optional<RgbaImage> TrimByLuminance(const RgbaImage& src, uint8_t min_luma, int pad = 4) {
  int min_x = src.width, min_y = src.height, max_x = -1, max_y = -1;
  for (int y = 0; y < src.height; ++y) {
    for (int x = 0; x < src.width; ++x) {
      const uint8_t* p = src.pixels.data() + (static_cast<size_t>(y) * src.width + x) * 4u;
      const uint8_t m = std::max({p[0], p[1], p[2]});
      if (m >= min_luma) {
        min_x = std::min(min_x, x);
        min_y = std::min(min_y, y);
        max_x = std::max(max_x, x);
        max_y = std::max(max_y, y);
      }
    }
  }
  if (max_x < min_x || max_y < min_y) return std::nullopt;
  min_x = std::max(0, min_x - pad);
  min_y = std::max(0, min_y - pad);
  max_x = std::min(src.width - 1, max_x + pad);
  max_y = std::min(src.height - 1, max_y + pad);
  return CropImage(src, {min_x, min_y, max_x - min_x + 1, max_y - min_y + 1});
}

float CubicWeight(float t) noexcept {
  const float a = -0.5f;
  const float x = std::fabs(t);
  if (x <= 1.0f) return (a + 2.0f) * x * x * x - (a + 3.0f) * x * x + 1.0f;
  if (x < 2.0f) return a * x * x * x - 5.0f * a * x * x + 8.0f * a * x - 4.0f * a;
  return 0.0f;
}

uint8_t ClampByte(float v) noexcept {
  if (v <= 0.0f) return 0u;
  if (v >= 255.0f) return 255u;
  return static_cast<uint8_t>(v + 0.5f);
}

// High-quality resizer: box-averaged area filter when downscaling, Catmull-Rom bicubic when
// upscaling (keeps premultiplied alpha crisp on transparent logos).
RgbaImage ResizeImage(const RgbaImage& src, int dst_w, int dst_h) {
  RgbaImage dst;
  if (src.width <= 0 || src.height <= 0 || dst_w <= 0 || dst_h <= 0) return dst;
  dst.width = dst_w;
  dst.height = dst_h;
  dst.pixels.resize(static_cast<size_t>(dst_w) * static_cast<size_t>(dst_h) * 4u, 0u);

  const bool downscaling = (dst_w < src.width || dst_h < src.height);
  const float scale_x = static_cast<float>(src.width) / static_cast<float>(dst_w);
  const float scale_y = static_cast<float>(src.height) / static_cast<float>(dst_h);

  if (downscaling) {
    for (int y = 0; y < dst_h; ++y) {
      const float sy0 = y * scale_y;
      const float sy1 = (y + 1) * scale_y;
      const int iy0 = std::max(0, static_cast<int>(std::floor(sy0)));
      const int iy1 = std::min(src.height - 1, static_cast<int>(std::floor(sy1)));
      for (int x = 0; x < dst_w; ++x) {
        const float sx0 = x * scale_x;
        const float sx1 = (x + 1) * scale_x;
        const int ix0 = std::max(0, static_cast<int>(std::floor(sx0)));
        const int ix1 = std::min(src.width - 1, static_cast<int>(std::floor(sx1)));

        double sum_r = 0.0, sum_g = 0.0, sum_b = 0.0, sum_a = 0.0, sum_w = 0.0;
        for (int sy = iy0; sy <= iy1; ++sy) {
          const float wy = std::min(sy1, static_cast<float>(sy + 1)) -
                           std::max(sy0, static_cast<float>(sy));
          if (wy <= 0.0f) continue;
          for (int sx = ix0; sx <= ix1; ++sx) {
            const float wx = std::min(sx1, static_cast<float>(sx + 1)) -
                             std::max(sx0, static_cast<float>(sx));
            if (wx <= 0.0f) continue;
            const double w = static_cast<double>(wx) * static_cast<double>(wy);
            const uint8_t* p = src.pixels.data() + (static_cast<size_t>(sy) * src.width + sx) * 4u;
            const double a = p[3] / 255.0;
            sum_r += p[0] * a * w;
            sum_g += p[1] * a * w;
            sum_b += p[2] * a * w;
            sum_a += p[3] * w;
            sum_w += w;
          }
        }
        uint8_t* out = dst.pixels.data() + (static_cast<size_t>(y) * dst_w + x) * 4u;
        if (sum_w > 0.0) {
          const double a_avg = sum_a / sum_w;
          if (a_avg > 0.5) {
            const double a_norm = a_avg / 255.0;
            out[0] = ClampByte(static_cast<float>((sum_r / sum_w) / a_norm));
            out[1] = ClampByte(static_cast<float>((sum_g / sum_w) / a_norm));
            out[2] = ClampByte(static_cast<float>((sum_b / sum_w) / a_norm));
            out[3] = ClampByte(static_cast<float>(a_avg));
          }
        }
      }
    }
    return dst;
  }

  // Catmull-Rom bicubic upscale (clamped premultiplied).
  for (int y = 0; y < dst_h; ++y) {
    const float gy = (y + 0.5f) * scale_y - 0.5f;
    const int iy = static_cast<int>(std::floor(gy));
    const float fy = gy - iy;
    float wy[4];
    for (int j = 0; j < 4; ++j) wy[j] = CubicWeight(fy - (j - 1));

    for (int x = 0; x < dst_w; ++x) {
      const float gx = (x + 0.5f) * scale_x - 0.5f;
      const int ix = static_cast<int>(std::floor(gx));
      const float fx = gx - ix;
      float wx[4];
      for (int i = 0; i < 4; ++i) wx[i] = CubicWeight(fx - (i - 1));

      float r = 0.0f, g = 0.0f, b = 0.0f, a = 0.0f;
      for (int j = 0; j < 4; ++j) {
        const int sy = std::clamp(iy + j - 1, 0, src.height - 1);
        for (int i = 0; i < 4; ++i) {
          const int sx = std::clamp(ix + i - 1, 0, src.width - 1);
          const float w = wx[i] * wy[j];
          const uint8_t* p = src.pixels.data() + (static_cast<size_t>(sy) * src.width + sx) * 4u;
          const float pa = p[3] / 255.0f;
          r += p[0] * pa * w;
          g += p[1] * pa * w;
          b += p[2] * pa * w;
          a += p[3] * w;
        }
      }
      uint8_t* out = dst.pixels.data() + (static_cast<size_t>(y) * dst_w + x) * 4u;
      const float ac = std::clamp(a, 0.0f, 255.0f);
      if (ac > 0.5f) {
        const float an = ac / 255.0f;
        out[0] = ClampByte(r / an);
        out[1] = ClampByte(g / an);
        out[2] = ClampByte(b / an);
        out[3] = ClampByte(ac);
      }
    }
  }
  return dst;
}

void ForceOpaque(RgbaImage& img) {
  for (size_t i = 3; i < img.pixels.size(); i += 4u) {
    img.pixels[i] = 255u;
  }
}

void ApplyBottomScrim(RgbaImage& card, float start_y_frac, float max_dark_alpha) {
  const int y0 = std::clamp(static_cast<int>(card.height * start_y_frac), 0, card.height);
  const float span = std::max(1.0f, static_cast<float>(card.height - y0));
  for (int y = y0; y < card.height; ++y) {
    const float t = static_cast<float>(y - y0) / span;
    const float a = std::clamp(t * t * max_dark_alpha, 0.0f, 0.92f);
    const float keep = 1.0f - a;
    for (int x = 0; x < card.width; ++x) {
      uint8_t* p = card.pixels.data() + (static_cast<size_t>(y) * card.width + x) * 4u;
      p[0] = ClampByte(p[0] * keep);
      p[1] = ClampByte(p[1] * keep);
      p[2] = ClampByte(p[2] * keep);
    }
  }
}

// Alpha-composites a transparent logo onto `card` with a crisp multi-offset drop shadow.
void CompositeLogoAlpha(RgbaImage& card, const RgbaImage& logo, int dst_x, int dst_y,
                        float shadow_strength = 0.78f) {
  static constexpr std::array<std::pair<int, int>, 9> kShadowOffsets = {{
      {-3, 3}, {0, 4}, {3, 3}, {-2, 2}, {2, 2}, {0, 2}, {-2, 0}, {2, 0}, {0, -1},
  }};
  for (const auto& [ox, oy] : kShadowOffsets) {
    const float pass_a = shadow_strength * 0.28f;
    for (int y = 0; y < logo.height; ++y) {
      const int cy = dst_y + y + oy;
      if (cy < 0 || cy >= card.height) continue;
      for (int x = 0; x < logo.width; ++x) {
        const int cx = dst_x + x + ox;
        if (cx < 0 || cx >= card.width) continue;
        const uint8_t sa = logo.pixels[(static_cast<size_t>(y) * logo.width + x) * 4u + 3u];
        if (sa == 0u) continue;
        const float a = (sa / 255.0f) * pass_a;
        const float keep = 1.0f - a;
        uint8_t* dst = card.pixels.data() + (static_cast<size_t>(cy) * card.width + cx) * 4u;
        dst[0] = ClampByte(dst[0] * keep);
        dst[1] = ClampByte(dst[1] * keep);
        dst[2] = ClampByte(dst[2] * keep);
      }
    }
  }

  for (int y = 0; y < logo.height; ++y) {
    const int cy = dst_y + y;
    if (cy < 0 || cy >= card.height) continue;
    for (int x = 0; x < logo.width; ++x) {
      const int cx = dst_x + x;
      if (cx < 0 || cx >= card.width) continue;
      const uint8_t* s = logo.pixels.data() + (static_cast<size_t>(y) * logo.width + x) * 4u;
      if (s[3] == 0u) continue;
      const float a = s[3] / 255.0f;
      const float inv = 1.0f - a;
      uint8_t* d = card.pixels.data() + (static_cast<size_t>(cy) * card.width + cx) * 4u;
      d[0] = ClampByte(s[0] * a + d[0] * inv);
      d[1] = ClampByte(s[1] * a + d[1] * inv);
      d[2] = ClampByte(s[2] * a + d[2] * inv);
      d[3] = 255u;
    }
  }
}

// Screen-blends a glowing-on-black logo (like DOA2U's emerald "ULTIMATE" plate) onto `card`.
void CompositeLogoScreenGlow(RgbaImage& card, const RgbaImage& glow, int dst_x, int dst_y) {
  for (int y = 0; y < glow.height; ++y) {
    const int cy = dst_y + y;
    if (cy < 0 || cy >= card.height) continue;
    for (int x = 0; x < glow.width; ++x) {
      const int cx = dst_x + x;
      if (cx < 0 || cx >= card.width) continue;
      const uint8_t* s = glow.pixels.data() + (static_cast<size_t>(y) * glow.width + x) * 4u;
      uint8_t* d = card.pixels.data() + (static_cast<size_t>(cy) * card.width + cx) * 4u;
      // Screen blend keeps bright neon halo transparent over black while boosting glow cleanly.
      for (int c = 0; c < 3; ++c) {
        const float sv = s[c] / 255.0f;
        const float dv = d[c] / 255.0f;
        const float out = 1.0f - (1.0f - dv) * (1.0f - sv);
        d[c] = ClampByte(out * 255.0f);
      }
      d[3] = 255u;
    }
  }
}

// Fits `logo` into (max_w, max_h) preserving aspect ratio and composites centered at (card_w/2, cy).
void PlaceAlphaLogoCentered(RgbaImage& card, const RgbaImage& raw_logo, int max_w, int max_h,
                            int center_y, uint8_t alpha_thresh = 16u) {
  const auto trimmed = TrimByAlpha(raw_logo, alpha_thresh, 2);
  if (!trimmed || trimmed->width <= 0 || trimmed->height <= 0) return;
  const float sx = static_cast<float>(max_w) / static_cast<float>(trimmed->width);
  const float sy = static_cast<float>(max_h) / static_cast<float>(trimmed->height);
  const float sc = std::min(sx, sy);
  const int rw = std::max(1, static_cast<int>(std::lround(trimmed->width * sc)));
  const int rh = std::max(1, static_cast<int>(std::lround(trimmed->height * sc)));
  const RgbaImage scaled = ResizeImage(*trimmed, rw, rh);
  const int dx = (card.width - rw) / 2;
  const int dy = center_y - rh / 2;
  CompositeLogoAlpha(card, scaled, dx, dy);
}

  // ---- ISO/IEC 11172-2 MPEG-1 Intra-Frame (I-Frame) Decoder & SFD Demuxer -----------------------

struct BitReader {
  const uint8_t* data = nullptr;
  size_t size = 0;
  size_t byte_pos = 0;
  uint64_t bit_buf = 0;
  int bit_cnt = 0;

  void Refill() noexcept {
    while (bit_cnt <= 56 && byte_pos < size) {
      bit_buf = (bit_buf << 8) | data[byte_pos++];
      bit_cnt += 8;
    }
  }

  bool HasBits(int n) noexcept {
    if (bit_cnt < n) Refill();
    return bit_cnt >= n;
  }

  uint32_t Peek(int n) noexcept {
    if (bit_cnt < n) Refill();
    if (bit_cnt < n) return 0u;
    return static_cast<uint32_t>((bit_buf >> (bit_cnt - n)) & ((1ull << n) - 1ull));
  }

  // Left-aligns remaining bits with zero padding when fewer than `n` bits remain before slice end.
  uint32_t PeekPadded(int n) noexcept {
    if (bit_cnt < n) Refill();
    if (bit_cnt >= n) {
      return static_cast<uint32_t>((bit_buf >> (bit_cnt - n)) & ((1ull << n) - 1ull));
    }
    if (bit_cnt <= 0) return 0u;
    const uint64_t mask = (1ull << bit_cnt) - 1ull;
    return static_cast<uint32_t>((bit_buf & mask) << (n - bit_cnt));
  }

  void Drop(int n) noexcept {
    if (n <= bit_cnt) {
      bit_cnt -= n;
    } else {
      bit_cnt = 0;
    }
  }

  uint32_t Read(int n) noexcept {
    const uint32_t v = Peek(n);
    Drop(n);
    return v;
  }

  void AlignByte() noexcept {
    const int rem = bit_cnt & 7;
    if (rem != 0) Drop(rem);
  }
};

constexpr std::array<uint8_t, 64> kMpeg1ZigZag = {{
    0,  1,  8,  16, 9,  2,  3,  10, 17, 24, 32, 25, 18, 11, 4,  5,
    12, 19, 26, 33, 40, 48, 41, 34, 27, 20, 13, 6,  7,  14, 21, 28,
    35, 42, 49, 56, 57, 50, 43, 36, 29, 22, 15, 23, 30, 37, 44, 51,
    58, 59, 52, 45, 38, 31, 39, 46, 53, 60, 61, 54, 47, 55, 62, 63,
}};

// ISO 11172-2 default intra quantizer matrix in zigzag scan order.
constexpr std::array<uint8_t, 64> kMpeg1DefaultIntraQuant = {{
    8,  16, 16, 19, 16, 19, 22, 22, 22, 22, 22, 22, 26, 24, 26, 27,
    27, 27, 26, 26, 26, 26, 27, 27, 27, 29, 29, 29, 34, 34, 34, 29,
    29, 29, 27, 27, 29, 29, 32, 32, 34, 34, 37, 38, 37, 35, 35, 34,
    35, 38, 38, 40, 40, 40, 48, 48, 46, 46, 56, 56, 58, 69, 69, 83,
}};

struct Mpeg1AcEntry {
  uint16_t code;
  uint8_t bits;
  uint8_t run;
  uint8_t level;
};

// Complete ISO/IEC 11172-2 Annex B Table B.5g (111 run/level codes + escape + EOB).
constexpr std::array<Mpeg1AcEntry, 111> kMpeg1AcTable = {{
    {0x03, 2, 0, 1},   {0x04, 4, 0, 2},   {0x05, 5, 0, 3},   {0x06, 7, 0, 4},
    {0x26, 8, 0, 5},   {0x21, 8, 0, 6},   {0x0a, 10, 0, 7},  {0x1d, 12, 0, 8},
    {0x18, 12, 0, 9},  {0x13, 12, 0, 10}, {0x10, 12, 0, 11}, {0x1a, 13, 0, 12},
    {0x19, 13, 0, 13}, {0x18, 13, 0, 14}, {0x17, 13, 0, 15}, {0x1f, 14, 0, 16},
    {0x1e, 14, 0, 17}, {0x1d, 14, 0, 18}, {0x1c, 14, 0, 19}, {0x1b, 14, 0, 20},
    {0x1a, 14, 0, 21}, {0x19, 14, 0, 22}, {0x18, 14, 0, 23}, {0x17, 14, 0, 24},
    {0x16, 14, 0, 25}, {0x15, 14, 0, 26}, {0x14, 14, 0, 27}, {0x13, 14, 0, 28},
    {0x12, 14, 0, 29}, {0x11, 14, 0, 30}, {0x10, 14, 0, 31}, {0x18, 15, 0, 32},
    {0x17, 15, 0, 33}, {0x16, 15, 0, 34}, {0x15, 15, 0, 35}, {0x14, 15, 0, 36},
    {0x13, 15, 0, 37}, {0x12, 15, 0, 38}, {0x11, 15, 0, 39}, {0x10, 15, 0, 40},
    {0x03, 3, 1, 1},   {0x06, 6, 1, 2},   {0x25, 8, 1, 3},   {0x0c, 10, 1, 4},
    {0x1b, 12, 1, 5},  {0x16, 13, 1, 6},  {0x15, 13, 1, 7},  {0x1f, 15, 1, 8},
    {0x1e, 15, 1, 9},  {0x1d, 15, 1, 10}, {0x1c, 15, 1, 11}, {0x1b, 15, 1, 12},
    {0x1a, 15, 1, 13}, {0x19, 15, 1, 14}, {0x13, 16, 1, 15}, {0x12, 16, 1, 16},
    {0x11, 16, 1, 17}, {0x10, 16, 1, 18}, {0x05, 4, 2, 1},   {0x04, 7, 2, 2},
    {0x0b, 10, 2, 3},  {0x14, 12, 2, 4},  {0x14, 13, 2, 5},  {0x07, 5, 3, 1},
    {0x24, 8, 3, 2},   {0x1c, 12, 3, 3},  {0x13, 13, 3, 4},  {0x06, 5, 4, 1},
    {0x0f, 10, 4, 2},  {0x12, 12, 4, 3},  {0x07, 6, 5, 1},   {0x09, 10, 5, 2},
    {0x12, 13, 5, 3},  {0x05, 6, 6, 1},   {0x1e, 12, 6, 2},  {0x14, 16, 6, 3},
    {0x04, 6, 7, 1},   {0x15, 12, 7, 2},  {0x07, 7, 8, 1},   {0x11, 12, 8, 2},
    {0x05, 7, 9, 1},   {0x11, 13, 9, 2},  {0x27, 8, 10, 1},  {0x10, 13, 10, 2},
    {0x23, 8, 11, 1},  {0x1a, 16, 11, 2}, {0x22, 8, 12, 1},  {0x19, 16, 12, 2},
    {0x20, 8, 13, 1},  {0x18, 16, 13, 2}, {0x0e, 10, 14, 1}, {0x17, 16, 14, 2},
    {0x0d, 10, 15, 1}, {0x16, 16, 15, 2}, {0x08, 10, 16, 1}, {0x15, 16, 16, 2},
    {0x1f, 12, 17, 1}, {0x1a, 12, 18, 1}, {0x19, 12, 19, 1}, {0x17, 12, 20, 1},
    {0x16, 12, 21, 1}, {0x1f, 13, 22, 1}, {0x1e, 13, 23, 1}, {0x1d, 13, 24, 1},
    {0x1c, 13, 25, 1}, {0x1b, 13, 26, 1}, {0x1f, 16, 27, 1}, {0x1e, 16, 28, 1},
    {0x1d, 16, 29, 1}, {0x1c, 16, 30, 1}, {0x1b, 16, 31, 1},
}};

int DecodeMpeg1MbAddrInc(BitReader& br) noexcept {
  struct MbInc {
    uint16_t code;
    uint8_t bits;
    int val;
  };
  static constexpr std::array<MbInc, 35> kTable = {{
      {0x01, 1, 1},    {0x03, 3, 2},    {0x02, 3, 3},    {0x03, 4, 4},    {0x02, 4, 5},
      {0x03, 5, 6},    {0x02, 5, 7},    {0x07, 7, 8},    {0x06, 7, 9},    {0x0b, 8, 10},
      {0x0a, 8, 11},   {0x09, 8, 12},   {0x08, 8, 13},   {0x07, 8, 14},   {0x06, 8, 15},
      {0x17, 10, 16},  {0x16, 10, 17},  {0x15, 10, 18},  {0x14, 10, 19},  {0x13, 10, 20},
      {0x12, 10, 21},  {0x23, 11, 22},  {0x22, 11, 23},  {0x21, 11, 24},  {0x20, 11, 25},
      {0x1f, 11, 26},  {0x1e, 11, 27},  {0x1d, 11, 28},  {0x1c, 11, 29},  {0x1b, 11, 30},
      {0x1a, 11, 31},  {0x19, 11, 32},  {0x18, 11, 33},
      {0x0f, 11, -1},  // macroblock_stuffing
      {0x08, 11, -2},  // macroblock_escape (+33)
  }};
  int inc = 0;
  for (int guard = 0; guard < 128; ++guard) {
    bool matched = false;
    for (const MbInc& e : kTable) {
      if (br.HasBits(e.bits) && br.Peek(e.bits) == e.code) {
        br.Drop(e.bits);
        matched = true;
        if (e.val == -1) break;       // stuffing
        if (e.val == -2) {
          inc += 33;
          break;
        }
        return inc + e.val;
      }
    }
    if (!matched) return -1;
  }
  return -1;
}

int DecodeMpeg1DcSize(BitReader& br, bool is_chroma) noexcept {
  struct DcVlc {
    uint16_t code;
    uint8_t bits;
    int size;
  };
  // Full 12-entry MPEG-1/2 DC size VLC tables (0..11, needed for 11-bit TMPGEnc/Sofdec DC precision).
  static constexpr std::array<DcVlc, 12> kLum = {{
      {0x004, 3, 0}, {0x000, 2, 1}, {0x001, 2, 2}, {0x005, 3, 3},
      {0x006, 3, 4}, {0x00e, 4, 5}, {0x01e, 5, 6}, {0x03e, 6, 7},
      {0x07e, 7, 8}, {0x0fe, 8, 9}, {0x1fe, 9, 10}, {0x1ff, 9, 11},
  }};
  static constexpr std::array<DcVlc, 12> kChr = {{
      {0x000, 2, 0}, {0x001, 2, 1}, {0x002, 2, 2}, {0x006, 3, 3},
      {0x00e, 4, 4}, {0x01e, 5, 5}, {0x03e, 6, 6}, {0x07e, 7, 7},
      {0x0fe, 8, 8}, {0x1fe, 9, 9}, {0x3fe, 10, 10}, {0x3ff, 10, 11},
  }};
  const auto& tbl = is_chroma ? kChr : kLum;
  for (const DcVlc& e : tbl) {
    if (br.HasBits(e.bits) && br.Peek(e.bits) == e.code) {
      br.Drop(e.bits);
      return e.size;
    }
  }
  return -1;
}

// Lookup table for fast 16-bit prefix decoding of ISO 11172-2 Table B.5g AC VLCs.
struct Mpeg1AcLut {
  struct Entry {
    uint8_t bits = 0;  // 0=invalid, >0=valid (run,level), 254=escape, 255=EOB
    uint8_t run = 0;
    uint8_t level = 0;
  };
  std::vector<Entry> lut;

  Mpeg1AcLut() : lut(65536u) {
    auto fill = [&](uint16_t code, uint8_t bits, uint8_t tag_bits, uint8_t run, uint8_t level) {
      const uint32_t shift = 16u - bits;
      const uint32_t lo = uint32_t(code) << shift;
      const uint32_t hi = lo + (1u << shift);
      for (uint32_t v = lo; v < hi; ++v) {
        lut[v] = {tag_bits, run, level};
      }
    };
    fill(0x02u, 2u, 255u, 0u, 0u);  // EOB (2 bits: 10)
    fill(0x01u, 6u, 254u, 0u, 0u);  // Escape (6 bits: 000001)
    for (const Mpeg1AcEntry& e : kMpeg1AcTable) {
      fill(e.code, e.bits, e.bits, e.run, e.level);
    }
  }
};

const Mpeg1AcLut& GetMpeg1AcLut() {
  static const Mpeg1AcLut instance;
  return instance;
}

// Separable IEEE-accurate 8x8 2D IDCT (runs once per block on a single I-frame).
void Idct8x8(const std::array<int32_t, 64>& coeff, std::array<uint8_t, 64>& out) noexcept {
  static const auto kCos = [] {
    std::array<std::array<float, 8>, 8> t{};
    constexpr double kPi = 3.14159265358979323846;
    for (int k = 0; k < 8; ++k) {
      const double scale = (k == 0) ? 0.35355339059327376 : 0.5;
      for (int n = 0; n < 8; ++n) {
        t[static_cast<size_t>(k)][static_cast<size_t>(n)] =
            static_cast<float>(scale * std::cos(((2.0 * n + 1.0) * k * kPi) / 16.0));
      }
    }
    return t;
  }();

  std::array<float, 64> tmp{};
  for (int y = 0; y < 8; ++y) {
    const int32_t* row = &coeff[static_cast<size_t>(y) * 8u];
    for (int x = 0; x < 8; ++x) {
      float s = 0.0f;
      for (int u = 0; u < 8; ++u) {
        if (row[u] != 0) s += static_cast<float>(row[u]) * kCos[static_cast<size_t>(u)][static_cast<size_t>(x)];
      }
      tmp[static_cast<size_t>(y) * 8u + static_cast<size_t>(x)] = s;
    }
  }
  for (int x = 0; x < 8; ++x) {
    for (int y = 0; y < 8; ++y) {
      float s = 0.0f;
      for (int v = 0; v < 8; ++v) {
        s += tmp[static_cast<size_t>(v) * 8u + static_cast<size_t>(x)] *
             kCos[static_cast<size_t>(v)][static_cast<size_t>(y)];
      }
      const int iv = static_cast<int>(std::lround(s));
      out[static_cast<size_t>(y) * 8u + static_cast<size_t>(x)] =
          static_cast<uint8_t>(std::clamp(iv, 0, 255));
    }
  }
}

bool DecodeMpeg1IntraBlock(BitReader& br, bool is_chroma, int quant_scale, int dc_scale,
                           const std::array<uint8_t, 64>& intra_q, int& dc_pred,
                           std::array<uint8_t, 64>& out_pixels) noexcept {
  const int dc_size = DecodeMpeg1DcSize(br, is_chroma);
  if (dc_size < 0) return false;
  int dc_diff = 0;
  if (dc_size > 0) {
    if (!br.HasBits(dc_size)) return false;
    const uint32_t raw = br.Read(dc_size);
    if ((raw & (1u << (dc_size - 1))) == 0u) {
      dc_diff = static_cast<int>(raw) - ((1 << dc_size) - 1);
    } else {
      dc_diff = static_cast<int>(raw);
    }
  }
  dc_pred += dc_diff;

  std::array<int32_t, 64> coeff{};
  coeff[0] = dc_pred * dc_scale;

  const auto& lut = GetMpeg1AcLut().lut;
  int idx = 0;
  while (true) {
    if (!br.HasBits(2)) return false;
    const uint32_t peek16 = br.PeekPadded(16);
    const auto entry = lut[peek16];
    if (entry.bits == 255u) {
      br.Drop(2);  // EOB
      break;
    }
    int run = 0;
    int level = 0;
    if (entry.bits == 254u) {
      br.Drop(6);  // Escape
      if (!br.HasBits(14)) return false;
      run = static_cast<int>(br.Read(6));
      const uint32_t raw_l = br.Read(8);
      if (raw_l == 0u) {
        if (!br.HasBits(8)) return false;
        level = static_cast<int>(br.Read(8));
      } else if (raw_l == 128u) {
        if (!br.HasBits(8)) return false;
        level = static_cast<int>(br.Read(8)) - 256;
      } else {
        level = (raw_l >= 128u) ? (static_cast<int>(raw_l) - 256) : static_cast<int>(raw_l);
      }
    } else if (entry.bits > 0u) {
      if (!br.HasBits(entry.bits + 1)) return false;
      br.Drop(entry.bits);
      run = entry.run;
      level = entry.level;
      if (br.Read(1) != 0u) level = -level;
    } else {
      return false;
    }

    idx += run + 1;
    if (idx >= 64) return false;

    // ISO 11172-2 §2.4.4.1 intra AC dequantization with oddification toward zero.
    const int sign = (level < 0) ? -1 : 1;
    int val = sign * ((2 * std::abs(level) * quant_scale * static_cast<int>(intra_q[static_cast<size_t>(idx)])) / 16);
    if ((val & 1) == 0 && val != 0) {
      val -= sign;
    }
    val = std::clamp(val, -2048, 2047);
    coeff[kMpeg1ZigZag[static_cast<size_t>(idx)]] = val;
  }

  Idct8x8(coeff, out_pixels);
  return true;
}

size_t FindStartCode(std::span<const uint8_t> buf, size_t start) noexcept {
  for (size_t i = start; i + 3u < buf.size(); ++i) {
    if (buf[i] == 0u && buf[i + 1u] == 0u && buf[i + 2u] == 1u) return i;
  }
  return std::string_view::npos;
}

std::optional<double> ParsePesPts(std::span<const uint8_t> buf, size_t pes_start,
                                  size_t& payload_start, size_t& payload_end) noexcept {
  if (pes_start + 6u > buf.size()) return std::nullopt;
  const uint16_t pes_len = static_cast<uint16_t>((uint32_t(buf[pes_start + 4u]) << 8) |
                                                 uint32_t(buf[pes_start + 5u]));
  const size_t end = std::min(buf.size(), pes_start + 6u + static_cast<size_t>(pes_len));
  size_t j = pes_start + 6u;
  std::optional<double> pts_sec;

  if (j < end && (buf[j] & 0xC0u) == 0x80u) {
    // MPEG-2 PES header.
    if (j + 3u > end) return std::nullopt;
    const uint8_t flags = buf[j + 1u];
    const uint8_t hlen = buf[j + 2u];
    if ((flags & 0x80u) != 0u && j + 8u <= end) {
      const uint8_t* p = buf.data() + j + 3u;
      const uint64_t pts = ((uint64_t(p[0] >> 1) & 7ull) << 30) | (uint64_t(p[1]) << 22) |
                           ((uint64_t(p[2] >> 1) & 0x7Full) << 15) | (uint64_t(p[3]) << 7) |
                           (uint64_t(p[4] >> 1) & 0x7Full);
      pts_sec = static_cast<double>(pts) / 90000.0;
    }
    j = std::min(end, j + 3u + static_cast<size_t>(hlen));
  } else {
    // MPEG-1 PES header.
    while (j < end && buf[j] == 0xFFu) ++j;
    if (j < end && (buf[j] & 0xC0u) == 0x40u) j = std::min(end, j + 2u);
    if (j < end && (buf[j] & 0xE0u) == 0x20u) {
      if (j + 5u <= end) {
        const uint8_t* p = buf.data() + j;
        const uint64_t pts = ((uint64_t(p[0] >> 1) & 7ull) << 30) | (uint64_t(p[1]) << 22) |
                             ((uint64_t(p[2] >> 1) & 0x7Full) << 15) | (uint64_t(p[3]) << 7) |
                             (uint64_t(p[4] >> 1) & 0x7Full);
        pts_sec = static_cast<double>(pts) / 90000.0;
      }
      j = std::min(end, j + (((buf[j] & 0xF0u) == 0x30u) ? 10u : 5u));
    } else if (j < end && buf[j] == 0x0Fu) {
      ++j;
    }
  }
  payload_start = j;
  payload_end = end;
  return pts_sec;
}

void DemuxVideoPes(std::span<const uint8_t> chunk, std::vector<uint8_t>& out_es,
                   std::vector<std::pair<size_t, double>>& out_pts) {
  // Fast path for 2048-byte sector-aligned MPEG-1/2 Program Streams (CRI Sofdec .sfd).
  // Walking pack/PES packet lengths avoids false 00 00 01 Ex matches inside ADX audio payloads.
  if (chunk.size() >= 2048u && chunk[0] == 0x00u && chunk[1] == 0x00u && chunk[2] == 0x01u &&
      chunk[3] == 0xBAu) {
    for (size_t sec = 0u; sec + 2048u <= chunk.size(); sec += 2048u) {
      if (chunk[sec] != 0x00u || chunk[sec + 1u] != 0x00u || chunk[sec + 2u] != 0x01u ||
          chunk[sec + 3u] != 0xBAu) {
        continue;
      }
      const size_t sec_end = sec + 2048u;
      size_t j = sec + 4u;
      if ((chunk[j] & 0xF0u) == 0x20u) {
        j = sec + 12u;  // MPEG-1 pack header
      } else if ((chunk[j] & 0xC0u) == 0x40u) {
        if (sec + 14u > sec_end) continue;
        j = sec + 14u + static_cast<size_t>(chunk[sec + 13u] & 7u);  // MPEG-2 pack header
      } else {
        continue;
      }
      while (j + 6u <= sec_end && chunk[j] == 0x00u && chunk[j + 1u] == 0x00u &&
             chunk[j + 2u] == 0x01u) {
        const uint8_t code = chunk[j + 3u];
        const uint16_t plen =
            static_cast<uint16_t>((uint32_t(chunk[j + 4u]) << 8) | uint32_t(chunk[j + 5u]));
        const size_t pkt_end = std::min(sec_end, j + 6u + static_cast<size_t>(plen));
        if (code == 0xE0u) {
          size_t p_start = 0u, p_end = 0u;
          const auto pts = ParsePesPts(chunk.subspan(0u, sec_end), j, p_start, p_end);
          if (p_end > p_start) {
            if (pts) out_pts.emplace_back(out_es.size(), *pts);
            out_es.insert(out_es.end(), chunk.begin() + static_cast<std::ptrdiff_t>(p_start),
                          chunk.begin() + static_cast<std::ptrdiff_t>(p_end));
          }
        }
        j = std::max(j + 6u, pkt_end);
      }
    }
    return;
  }

  // Generic MPEG-PS fallback for non-sector-aligned streams.
  size_t pos = 0u;
  while (pos + 6u <= chunk.size()) {
    const size_t sc = FindStartCode(chunk, pos);
    if (sc == std::string_view::npos || sc + 6u > chunk.size()) break;
    const uint8_t code = chunk[sc + 3u];
    if (code >= 0xE0u && code <= 0xEFu) {
      size_t p_start = 0u, p_end = 0u;
      const auto pts = ParsePesPts(chunk, sc, p_start, p_end);
      if (p_end > p_start) {
        if (pts) out_pts.emplace_back(out_es.size(), *pts);
        out_es.insert(out_es.end(), chunk.begin() + static_cast<std::ptrdiff_t>(p_start),
                      chunk.begin() + static_cast<std::ptrdiff_t>(p_end));
      }
      pos = std::max(sc + 4u, p_end);
    } else if (code == 0xBBu || code >= 0xBCu) {
      const uint16_t plen =
          static_cast<uint16_t>((uint32_t(chunk[sc + 4u]) << 8) | uint32_t(chunk[sc + 5u]));
      pos = std::min(chunk.size(), sc + 6u + static_cast<size_t>(plen));
    } else {
      pos = sc + 4u;
    }
  }
}

size_t FindSeqHeaderBlockEnd(std::span<const uint8_t> es, size_t seq_sc) noexcept {
  size_t cur = seq_sc + 4u;
  while (cur < es.size()) {
    const size_t nxt = FindStartCode(es, cur);
    if (nxt == std::string_view::npos) return es.size();
    const uint8_t nc = es[nxt + 3u];
    // Keep sequence extension (0xB5) and user data (0xB2, e.g. TMPGEXS/IDCPREC) attached.
    if (nc == 0xB2u || nc == 0xB5u) {
      cur = nxt + 4u;
      continue;
    }
    return nxt;
  }
  return es.size();
}

std::optional<RgbaImage> ExtractSfdIFrameAt(ArtSource& src, const ArtSource::Blob& sfd_blob,
                                            double target_sec) {
  if (sfd_blob.size < 4096u) return std::nullopt;
  std::ifstream file;
  containers::ReadAtFn read_at;
  if (!src.OpenBlobReader(sfd_blob, file, read_at)) return std::nullopt;

  // Read initial 64 KB to capture the stream's fallback MPEG-1 sequence header (00 00 01 B3)
  // plus any attached user-data header (00 00 01 B2, such as CRI Sofdec's TMPGEXS/IDCPREC).
  std::vector<uint8_t> head_chunk(static_cast<size_t>(std::min<uint64_t>(65536u, sfd_blob.size)));
  if (!read_at(0u, head_chunk.data(), head_chunk.size())) return std::nullopt;
  std::vector<uint8_t> head_es;
  std::vector<std::pair<size_t, double>> head_pts;
  DemuxVideoPes(head_chunk, head_es, head_pts);
  std::vector<uint8_t> fallback_seq_hdr;
  std::vector<uint8_t> fallback_user_data;
  {
    size_t cur = FindStartCode(head_es, 0u);
    while (cur != std::string_view::npos && cur + 4u <= head_es.size()) {
      const uint8_t code = head_es[cur + 3u];
      if (code == 0xB3u && fallback_seq_hdr.empty()) {
        const size_t seq_end = FindSeqHeaderBlockEnd(head_es, cur);
        fallback_seq_hdr.assign(head_es.begin() + static_cast<std::ptrdiff_t>(cur),
                                head_es.begin() + static_cast<std::ptrdiff_t>(seq_end));
      } else if (code == 0xB2u && fallback_user_data.empty()) {
        const size_t nxt = FindStartCode(head_es, cur + 4u);
        const size_t ud_end = (nxt == std::string_view::npos) ? head_es.size() : nxt;
        fallback_user_data.assign(head_es.begin() + static_cast<std::ptrdiff_t>(cur),
                                  head_es.begin() + static_cast<std::ptrdiff_t>(ud_end));
      } else if (code == 0x00u && !fallback_seq_hdr.empty()) {
        break;
      }
      cur = FindStartCode(head_es, cur + 4u);
    }
  }

  // Binary-search 2048-byte sector-aligned video PES PTS to locate byte offset just before target_sec.
  const double seek_target = std::max(0.0, target_sec - 0.6);
  uint64_t lo = 0u;
  uint64_t hi = sfd_blob.size;
  std::vector<uint8_t> probe(256u * 1024u);
  auto probe_pts_at = [&](uint64_t off) -> std::optional<double> {
    off &= ~2047ull;
    if (off >= sfd_blob.size) return std::nullopt;
    const size_t n = static_cast<size_t>(std::min<uint64_t>(probe.size(), sfd_blob.size - off));
    if (!read_at(off, probe.data(), n)) return std::nullopt;
    std::vector<uint8_t> tmp_es;
    std::vector<std::pair<size_t, double>> tmp_pts;
    DemuxVideoPes(std::span<const uint8_t>(probe.data(), n), tmp_es, tmp_pts);
    if (!tmp_pts.empty()) return tmp_pts.front().second;
    return std::nullopt;
  };

  for (int iter = 0; iter < 14 && (hi - lo) > 256u * 1024u; ++iter) {
    const uint64_t mid = (lo + (hi - lo) / 2u) & ~2047ull;
    const auto pts = probe_pts_at(mid);
    if (!pts) break;
    if (*pts < seek_target) {
      lo = mid;
    } else {
      hi = mid;
    }
  }

  // Demux a 3 MiB sector-aligned window (~1.5s of MPEG-1 SFD video) and pick the closest I-frame.
  const uint64_t win_off = ((lo > 128u * 1024u) ? (lo - 128u * 1024u) : 0u) & ~2047ull;
  const size_t win_len =
      static_cast<size_t>(std::min<uint64_t>(3ull * 1024ull * 1024ull, sfd_blob.size - win_off));
  std::vector<uint8_t> window(win_len);
  if (!read_at(win_off, window.data(), window.size())) return std::nullopt;

  std::vector<uint8_t> es;
  es.reserve(win_len);
  std::vector<std::pair<size_t, double>> pts_map;
  DemuxVideoPes(window, es, pts_map);

  auto pts_for_es_offset = [&](size_t off) -> double {
    double best = -1.0;
    for (const auto& [poff, psec] : pts_map) {
      if (poff <= off) {
        best = psec;
      } else {
        break;
      }
    }
    return best;
  };

  std::vector<uint8_t> active_seq = fallback_seq_hdr;
  std::vector<uint8_t> best_seq;
  size_t best_iframe_start = std::string_view::npos;
  size_t best_iframe_end = std::string_view::npos;
  double best_dist = 1e9;

  size_t pos = 0u;
  while (pos + 6u <= es.size()) {
    const size_t sc = FindStartCode(es, pos);
    if (sc == std::string_view::npos || sc + 6u > es.size()) break;
    const uint8_t code = es[sc + 3u];
    if (code == 0xB3u) {
      const size_t end = FindSeqHeaderBlockEnd(es, sc);
      active_seq.assign(es.begin() + static_cast<std::ptrdiff_t>(sc),
                        es.begin() + static_cast<std::ptrdiff_t>(end));
      pos = end;
      continue;
    }
    if (code == 0x00u) {
      const uint8_t coding_type = static_cast<uint8_t>((es[sc + 5u] >> 3) & 7u);
      // Locate end of this picture (next picture, GOP, sequence header, or end).
      size_t end = sc + 4u;
      while (end < es.size()) {
        const size_t nxt = FindStartCode(es, end);
        if (nxt == std::string_view::npos) {
          end = es.size();
          break;
        }
        const uint8_t nc = es[nxt + 3u];
        if (nc == 0x00u || nc == 0xB3u || nc == 0xB8u || nc == 0xB7u) {
          end = nxt;
          break;
        }
        end = nxt + 4u;
      }
      if (coding_type == 1u && !active_seq.empty() && end < es.size()) {
        const double pts = pts_for_es_offset(sc);
        const double dist = (pts >= 0.0) ? std::fabs(pts - target_sec) : 1000.0;
        if (dist < best_dist) {
          best_dist = dist;
          best_seq = active_seq;
          best_iframe_start = sc;
          best_iframe_end = end;
        }
      }
      pos = end;
      continue;
    }
    pos = sc + 4u;
  }

  if (best_iframe_start == std::string_view::npos || best_seq.empty()) return std::nullopt;
  std::vector<uint8_t> combined;
  combined.reserve(best_seq.size() + fallback_user_data.size() +
                   (best_iframe_end - best_iframe_start) + 4u);
  combined.insert(combined.end(), best_seq.begin(), best_seq.end());
  // Preserve stream-level TMPGEXS/user-data header if the local GOP's sequence header omitted it.
  bool seq_has_user_data = false;
  for (size_t s = 0u; s + 4u <= best_seq.size(); ++s) {
    if (best_seq[s] == 0x00u && best_seq[s + 1u] == 0x00u && best_seq[s + 2u] == 0x01u &&
        best_seq[s + 3u] == 0xB2u) {
      seq_has_user_data = true;
      break;
    }
  }
  if (!seq_has_user_data && !fallback_user_data.empty()) {
    combined.insert(combined.end(), fallback_user_data.begin(), fallback_user_data.end());
  }
  combined.insert(combined.end(), es.begin() + static_cast<std::ptrdiff_t>(best_iframe_start),
                  es.begin() + static_cast<std::ptrdiff_t>(best_iframe_end));
  // Append clean sequence-end start code so the final slice terminates cleanly.
  combined.push_back(0x00u);
  combined.push_back(0x00u);
  combined.push_back(0x01u);
  combined.push_back(0xB7u);
  return DecodeMpeg1IFrame(combined);
}

bool HasCurrentArtRevision(const fs::path& path) {
  std::error_code ec;
  if (!fs::is_regular_file(path, ec) || ec) return false;
  const uint64_t sz = fs::file_size(path, ec);
  if (ec || sz <= 64u) return false;
  std::ifstream in(path, std::ios::binary);
  if (!in.is_open()) return false;
  const size_t tail_n = static_cast<size_t>(std::min<uint64_t>(160u, sz));
  std::string tail(tail_n, '\0');
  in.seekg(static_cast<std::streamoff>(sz - tail_n), std::ios::beg);
  in.read(tail.data(), static_cast<std::streamsize>(tail_n));
  if (in.gcount() != static_cast<std::streamsize>(tail_n)) return false;
  const std::string_view needle(kArtRevisionTag, kArtRevisionTagLen);
  return tail.find(needle) != std::string::npos;
}

// ---- Per-Game Splash Composers ------------------------------------------------------------------

std::optional<RgbaImage> ComposeDoa4(ArtSource& src) {
  std::optional<RgbaImage> card_opt;

  // Primary backdrop: Helena in Flames at DOATEC Tritower from the user's own movie/helena.sfd
  // (full-res 720x480 anamorphic 16:9 MPEG-1 I-frame at t=37.5s -> 854x480 -> crisp 480x480 square).
  if (const auto helena_sfd = src.FindFile({"movie/helena.sfd", "helena.sfd"})) {
    if (const auto frame = ExtractSfdIFrameAt(src, *helena_sfd, 37.5)) {
      RgbaImage wide =
          (frame->width == 720 && frame->height == 480) ? ResizeImage(*frame, 854, 480) : *frame;
      const int sq = std::min(wide.width, wide.height);
      const int x0 = std::clamp(static_cast<int>(std::lround((wide.width - sq) * 0.62f)), 0,
                                wide.width - sq);
      card_opt = ResizeImage(CropImage(wide, {x0, 0, sq, sq}), kCardSize, kCardSize);
      ForceOpaque(*card_opt);
      ApplyBottomScrim(*card_opt, 0.56f, 0.68f);
    }
  }

  const auto spr = src.FindFile({"spr.afs"});
  // Fallback backdrop if movie/helena.sfd is missing: DOA4 phoenix artwork from spr.afs.
  if (!card_opt && spr) {
    for (std::string_view bg_name : {"spChrBG1.xpr", "spmovie.xpr"}) {
      if (const auto blob = src.ReadAfsEntryByName(*spr, bg_name)) {
        if (auto tex = DecodeXpr2Texture(*blob, 0u); tex && tex->width >= 720 && tex->height >= 720) {
          RgbaImage c = ResizeImage(CropImage(*tex, {0, 0, 720, 720}), kCardSize, kCardSize);
          ForceOpaque(c);
          ApplyBottomScrim(c, 0.56f, 0.58f);
          card_opt = std::move(c);
          break;
        }
      }
    }
  }
  if (!card_opt) return std::nullopt;

  if (spr) {
    if (const auto logo_blob = src.ReadAfsEntryByName(*spr, "spLogoW.xpr")) {
      if (const auto logo = DecodeXpr2Texture(*logo_blob, 0u)) {
        PlaceAlphaLogoCentered(*card_opt, *logo, 444, 110, 412, 16u);
      }
    }
  }
  return card_opt;
}

std::optional<RgbaImage> ComposeDoa2u(ArtSource& src) {
  std::optional<RgbaImage> card_opt;
  const auto datahdd = src.FindFile({"datahdd.afs", "DOA2/datahdd.afs"});

  // Primary backdrop: Ayane Moonlight Blade (HD) from doa2_op.sfd at t=184.0s
  // (720x480 anamorphic 16:9 MPEG-1 I-frame -> 854x480 -> centered 480x480 square).
  if (const auto op_sfd = src.FindFile({"doa2_op.sfd", "DOA2/doa2_op.sfd"})) {
    if (const auto frame = ExtractSfdIFrameAt(src, *op_sfd, 184.0)) {
      RgbaImage wide =
          (frame->width == 720 && frame->height == 480) ? ResizeImage(*frame, 854, 480) : *frame;
      const int sq = std::min(wide.width, wide.height);
      const int x0 = std::clamp(static_cast<int>(std::lround((wide.width - sq) * 0.50f)), 0,
                                wide.width - sq);
      card_opt = ResizeImage(CropImage(wide, {x0, 0, sq, sq}), kCardSize, kCardSize);
      ForceOpaque(*card_opt);
    }
  }

  // Fallback 1: datahdd.afs -> spEnd.xpr (Hooded Ayane).
  if (!card_opt && datahdd) {
    if (const auto end_blob = src.ReadAfsEntryByName(*datahdd, "spEnd.xpr")) {
      if (const auto tex = DecodeXpr0Texture(*end_blob, 0u);
          tex && tex->width >= 322 && tex->height >= 186) {
        RgbaImage sq = CropImage(*tex, {140, 4, 182, 182});
        card_opt = ResizeImage(sq, kCardSize, kCardSize);
        ForceOpaque(*card_opt);
      }
    }
  }

  // Fallback 2: default.xbe / DOA2.xbe $$XTIMAGE.
  if (!card_opt) {
    if (const auto xbe = src.FindFile({"default.xbe", "DOA2.xbe", "DOA2/DOA2.xbe"}, true)) {
      if (const auto bytes = src.ReadBlobAll(*xbe, kMaxXbeBytes)) {
        if (const auto icon = DecodeXbeXtImage(*bytes)) {
          card_opt = ResizeImage(*icon, kCardSize, kCardSize);
          ForceOpaque(*card_opt);
        }
      }
    }
  }
  if (!card_opt) return std::nullopt;

  RgbaImage& card = *card_opt;
  ApplyBottomScrim(card, 0.56f, 0.72f);

  // Official DOA2U title logo: spLogo.xpr TEX[0] ("DEAD OR ALIVE 2") + TEX[1] (emerald "ULTIMATE").
  if (datahdd) {
    if (const auto logo_blob = src.ReadAfsEntryByName(*datahdd, "spLogo.xpr")) {
      if (const auto doa2_logo = DecodeXpr0Texture(*logo_blob, 0u)) {
        PlaceAlphaLogoCentered(card, *doa2_logo, 444, 68, 396, 18u);
      }
      if (const auto ult_logo = DecodeXpr0Texture(*logo_blob, 1u)) {
        if (const auto trimmed = TrimByLuminance(*ult_logo, 36u, 6)) {
          const float sx = 360.0f / static_cast<float>(trimmed->width);
          const float sy = 68.0f / static_cast<float>(trimmed->height);
          const float sc = std::min(sx, sy);
          const int rw = std::max(1, static_cast<int>(std::lround(trimmed->width * sc)));
          const int rh = std::max(1, static_cast<int>(std::lround(trimmed->height * sc)));
          const RgbaImage scaled = ResizeImage(*trimmed, rw, rh);
          CompositeLogoScreenGlow(card, scaled, (card.width - rw) / 2, 452 - rh / 2);
        }
      }
    }
  }
  return card;
}

std::optional<RgbaImage> ComposeDoa3(ArtSource& src) {
  std::optional<RgbaImage> card_opt;
  const auto loadfile = src.FindFile({"loadfile.afs", "DOA3/loadfile.afs"});

  // Primary backdrop: 3-G Kasumi Golden Leaf (CG) from mv_ks.sfd at t=11.7s
  // (720x480 anamorphic 16:9 MPEG-1 I-frame -> 854x480 -> 480x480 square at x_bias=0.72).
  if (const auto ks_sfd = src.FindFile({"mv_ks.sfd", "DOA3/mv_ks.sfd"})) {
    if (const auto frame = ExtractSfdIFrameAt(src, *ks_sfd, 11.7)) {
      RgbaImage wide =
          (frame->width == 720 && frame->height == 480) ? ResizeImage(*frame, 854, 480) : *frame;
      const int sq = std::min(wide.width, wide.height);
      const int x0 = std::clamp(static_cast<int>(std::lround((wide.width - sq) * 0.72f)), 0,
                                wide.width - sq);
      card_opt = ResizeImage(CropImage(wide, {x0, 0, sq, sq}), kCardSize, kCardSize);
      ForceOpaque(*card_opt);
    }
  }

  // Fallback 1: DOA3 loadfile.afs slot 24 TEX[0] (1024x512 P8, active 720x480 sunset Kasumi art).
  if (!card_opt && loadfile) {
    if (const auto s24 = src.ReadAfsEntryBySlot(*loadfile, 24u)) {
      if (const auto tex = DecodeXpr0Texture(*s24, 0u);
          tex && tex->width == 1024 && tex->height == 512) {
        RgbaImage sq = CropImage(*tex, {110, 0, 480, 480});
        card_opt = ResizeImage(sq, kCardSize, kCardSize);
        ForceOpaque(*card_opt);
      }
    }
  }

  // Fallback 2: Default.xbe $$XTIMAGE (128x128 DXT1 sunset Kasumi).
  if (!card_opt) {
    if (const auto xbe = src.FindFile({"Default.xbe", "default.xbe", "DOA3/default.xbe"}, true)) {
      if (const auto bytes = src.ReadBlobAll(*xbe, kMaxXbeBytes)) {
        if (const auto icon = DecodeXbeXtImage(*bytes)) {
          card_opt = ResizeImage(*icon, kCardSize, kCardSize);
          ForceOpaque(*card_opt);
        }
      }
    }
  }
  if (!card_opt) return std::nullopt;

  RgbaImage& card = *card_opt;
  ApplyBottomScrim(card, 0.58f, 0.68f);

  // Official DOA3 metallic title logo: loadfile.afs slot 23 TEX[12] (512x64 P8).
  if (loadfile) {
    if (const auto s23 = src.ReadAfsEntryBySlot(*loadfile, 23u)) {
      if (const auto logo = DecodeXpr0Texture(*s23, 12u);
          logo && logo->width == 512 && logo->height == 64) {
        PlaceAlphaLogoCentered(card, *logo, 444, 72, 424, 16u);
      }
    }
  }
  return card;
}

std::optional<RgbaImage> ComposeDoax2(ArtSource& src) {
  const auto spr = src.FindFile({"spr.afs", "dat/spr.afs"});
  if (!spr) return std::nullopt;

  // Primary backdrop: DOAX2 spSublim.xpr TX2D[6] (1024x1024 P8; top 1024x720 is Helena at golden
  // sunset — square crop x=240..960, y=0..720 frames Helena against the glowing ocean rock arch).
  const auto sub_blob = src.ReadAfsEntryByName(*spr, "spSublim.xpr");
  if (!sub_blob) return std::nullopt;
  auto bg = DecodeXpr2Texture(*sub_blob, 6u);
  if (!bg || bg->width < 960 || bg->height < 720) {
    bg = DecodeXpr2Texture(*sub_blob, 0u);
  }
  if (!bg || bg->width < 960 || bg->height < 720) return std::nullopt;

  RgbaImage card = ResizeImage(CropImage(*bg, {240, 0, 720, 720}), kCardSize, kCardSize);
  ForceOpaque(card);
  ApplyBottomScrim(card, 0.54f, 0.58f);

  // Official DOAX2 full-color logo with lime swoosh: spLogoW.xpr TX2D[0] (1024x512 RGBA8888).
  if (const auto logo_blob = src.ReadAfsEntryByName(*spr, "spLogoW.xpr")) {
    if (const auto logo = DecodeXpr2Texture(*logo_blob, 0u)) {
      PlaceAlphaLogoCentered(card, *logo, 444, 210, 392, 16u);
    }
  }
  return card;
}

}  // namespace

fs::path ArtFilePath(const fs::path& user_data, Game game) {
  if (user_data.empty()) return {};
  const std::string_view key = GameKey(game);
  if (key.empty() || key == "unknown") return {};
  return user_data / "jukebox" / "art" / doa4::PathFromUtf8(std::string(key) + ".png");
}

std::vector<uint8_t> EncodePngRgba(const RgbaImage& img) {
  if (img.width <= 0 || img.height <= 0 || img.width > static_cast<int>(kMaxTexDim) ||
      img.height > static_cast<int>(kMaxTexDim)) {
    return {};
  }
  const size_t stride = static_cast<size_t>(img.width) * 4u;
  if (img.pixels.size() != stride * static_cast<size_t>(img.height)) return {};

  // Build filtered scanlines using PNG filter type 1 (Sub) for crisp compression ratios.
  std::vector<uint8_t> raw((stride + 1u) * static_cast<size_t>(img.height));
  for (int y = 0; y < img.height; ++y) {
    const uint8_t* src_row = img.pixels.data() + static_cast<size_t>(y) * stride;
    uint8_t* dst_row = raw.data() + static_cast<size_t>(y) * (stride + 1u);
    dst_row[0] = 1u;  // Sub filter
    for (size_t i = 0; i < stride; ++i) {
      const uint8_t left = (i >= 4u) ? src_row[i - 4u] : 0u;
      dst_row[1u + i] = static_cast<uint8_t>(src_row[i] - left);
    }
  }

  mz_ulong comp_bound = mz_compressBound(static_cast<mz_ulong>(raw.size()));
  std::vector<uint8_t> comp(static_cast<size_t>(comp_bound));
  mz_ulong comp_len = comp_bound;
  if (mz_compress2(comp.data(), &comp_len, raw.data(), static_cast<mz_ulong>(raw.size()), 6) !=
      MZ_OK) {
    return {};
  }
  comp.resize(static_cast<size_t>(comp_len));

  std::vector<uint8_t> png;
  png.reserve(64u + comp.size());
  static constexpr uint8_t kSig[8] = {0x89, 'P', 'N', 'G', 0x0D, 0x0A, 0x1A, 0x0A};
  png.insert(png.end(), kSig, kSig + 8);

  std::vector<uint8_t> ihdr;
  ihdr.reserve(13u);
  AppendBe32(ihdr, static_cast<uint32_t>(img.width));
  AppendBe32(ihdr, static_cast<uint32_t>(img.height));
  ihdr.push_back(8u);  // bit depth
  ihdr.push_back(6u);  // color type: RGBA
  ihdr.push_back(0u);  // compression
  ihdr.push_back(0u);  // filter
  ihdr.push_back(0u);  // interlace
  AppendPngChunk(png, "IHDR", ihdr);
  AppendPngChunk(png, "IDAT", comp);
  AppendPngChunk(
      png, "tEXt",
      std::span<const uint8_t>(reinterpret_cast<const uint8_t*>(kArtRevisionTag), kArtRevisionTagLen));
  AppendPngChunk(png, "IEND", {});
  return png;
}

std::optional<RgbaImage> DecodeXpr2Texture(std::span<const uint8_t> xpr2_blob, size_t tx2d_index) {
  if (xpr2_blob.size() < 16u || std::memcmp(xpr2_blob.data(), "XPR2", 4) != 0) {
    return std::nullopt;
  }
  const uint32_t hdr_sz = ReadBe32(xpr2_blob.data() + 4u);
  const uint32_t res_cnt = ReadBe32(xpr2_blob.data() + 12u);
  const uint64_t data_start = 12ull + uint64_t(hdr_sz);
  if (data_start >= xpr2_blob.size() || tx2d_index >= res_cnt) return std::nullopt;

  const auto tx = ParseXpr2Tx2dAt(xpr2_blob, tx2d_index, res_cnt);
  if (!tx) return std::nullopt;
  const std::span<const uint8_t> data_region = xpr2_blob.subspan(static_cast<size_t>(data_start));

  if (tx->fmt == 6u) {
    return DecodeXpr2Rgba8888(data_region, *tx);
  }
  if (tx->fmt == 2u) {
    // 8-bit indexed texture paired with the immediately following 256x1 RGBA8888 palette TX2D.
    const auto pal_tx = ParseXpr2Tx2dAt(xpr2_blob, tx2d_index + 1u, res_cnt);
    if (!pal_tx || pal_tx->fmt != 6u || pal_tx->width < 256u) return std::nullopt;
    const auto pal_img = DecodeXpr2Rgba8888(data_region, *pal_tx);
    if (!pal_img || pal_img->pixels.size() < 256u * 4u) return std::nullopt;

    if (tx->base_off >= data_region.size()) return std::nullopt;
    const uint8_t* base = data_region.data() + tx->base_off;
    const size_t avail = data_region.size() - tx->base_off;
    const uint32_t w_aligned = tx->tiled ? ((tx->width + 31u) & ~31u) : tx->width;

    RgbaImage img;
    img.width = static_cast<int>(tx->width);
    img.height = static_cast<int>(tx->height);
    img.pixels.resize(static_cast<size_t>(tx->width) * static_cast<size_t>(tx->height) * 4u);

    for (uint32_t y = 0; y < tx->height; ++y) {
      for (uint32_t x = 0; x < tx->width; ++x) {
        const size_t tex_idx = tx->tiled ? XenosTiled2DTexelIndex(x, y, w_aligned, 0u)
                                         : (static_cast<size_t>(y) * tx->width + x);
        if (tex_idx >= avail) return std::nullopt;
        const size_t pi = static_cast<size_t>(base[tex_idx]) * 4u;
        const size_t dst = (static_cast<size_t>(y) * tx->width + x) * 4u;
        img.pixels[dst + 0] = pal_img->pixels[pi + 0];
        img.pixels[dst + 1] = pal_img->pixels[pi + 1];
        img.pixels[dst + 2] = pal_img->pixels[pi + 2];
        img.pixels[dst + 3] = pal_img->pixels[pi + 3];
      }
    }
    return img;
  }
  return std::nullopt;
}

std::optional<RgbaImage> DecodeXpr0Texture(std::span<const uint8_t> xpr0_blob, size_t tex_index) {
  if (xpr0_blob.size() < 16u || std::memcmp(xpr0_blob.data(), "XPR0", 4) != 0) {
    return std::nullopt;
  }
  const uint32_t hdr_sz = ReadLe32(xpr0_blob.data() + 8u);
  if (hdr_sz < 16u || hdr_sz > xpr0_blob.size()) return std::nullopt;

  struct Xpr0Tex {
    uint32_t data_off = 0;
    uint32_t fmt = 0;
    uint32_t width = 0;
    uint32_t height = 0;
    int palette_idx = -1;
  };
  std::vector<Xpr0Tex> texs;
  std::vector<uint32_t> pals;

  size_t pos = 12u;
  int next_p8_pal = 0;
  while (pos + 4u <= hdr_sz) {
    const uint32_t common = ReadLe32(xpr0_blob.data() + pos);
    if (common == 0xFFFFFFFFu) break;
    const uint32_t rtype = (common >> 16) & 7u;
    if (rtype == 4u) {
      if (pos + 20u > hdr_sz) return std::nullopt;
      Xpr0Tex t;
      t.data_off = ReadLe32(xpr0_blob.data() + pos + 4u);
      const uint32_t fmt_w = ReadLe32(xpr0_blob.data() + pos + 12u);
      const uint32_t sz_w = ReadLe32(xpr0_blob.data() + pos + 16u);
      t.fmt = (fmt_w >> 8) & 0xFFu;
      const uint32_t w_log = (fmt_w >> 20) & 0xFu;
      const uint32_t h_log = (fmt_w >> 24) & 0xFu;
      if (w_log != 0u || h_log != 0u) {
        if (w_log > 12u || h_log > 12u) return std::nullopt;
        t.width = 1u << w_log;
        t.height = 1u << h_log;
      } else {
        t.width = (sz_w & 0xFFFu) + 1u;
        t.height = ((sz_w >> 12) & 0xFFFu) + 1u;
      }
      if (t.fmt == 0x0Bu) {
        t.palette_idx = next_p8_pal++;
      }
      texs.push_back(t);
      pos += 20u;
    } else if (rtype == 3u) {
      if (pos + 12u > hdr_sz) return std::nullopt;
      pals.push_back(ReadLe32(xpr0_blob.data() + pos + 4u));
      pos += 12u;
    } else {
      break;
    }
  }

  if (tex_index >= texs.size()) return std::nullopt;
  const Xpr0Tex& t = texs[tex_index];
  if (t.width == 0u || t.height == 0u || t.width > kMaxTexDim || t.height > kMaxTexDim) {
    return std::nullopt;
  }
  const uint64_t base_off = uint64_t(hdr_sz) + uint64_t(t.data_off);
  if (base_off >= xpr0_blob.size()) return std::nullopt;
  const uint8_t* base = xpr0_blob.data() + static_cast<size_t>(base_off);
  const size_t avail = xpr0_blob.size() - static_cast<size_t>(base_off);

  if (t.fmt == 0x0Cu) {
    return DecodeDxt1(base, avail, t.width, t.height);
  }
  if (t.fmt == 0x0Bu) {
    if (t.palette_idx < 0 || static_cast<size_t>(t.palette_idx) >= pals.size()) {
      return std::nullopt;
    }
    const uint64_t pal_off = uint64_t(hdr_sz) + uint64_t(pals[static_cast<size_t>(t.palette_idx)]);
    if (pal_off + 1024ull > xpr0_blob.size()) return std::nullopt;
    const uint8_t* pal = xpr0_blob.data() + static_cast<size_t>(pal_off);
    const size_t px_count = static_cast<size_t>(t.width) * static_cast<size_t>(t.height);
    if (px_count > avail) return std::nullopt;

    RgbaImage img;
    img.width = static_cast<int>(t.width);
    img.height = static_cast<int>(t.height);
    img.pixels.resize(px_count * 4u);
    for (uint32_t y = 0; y < t.height; ++y) {
      for (uint32_t x = 0; x < t.width; ++x) {
        const size_t si = OgXboxSwizzleIndex(x, y, t.width, t.height);
        if (si >= avail) return std::nullopt;
        const uint8_t idx = base[si];
        const uint8_t* pe = pal + static_cast<size_t>(idx) * 4u;
        const size_t dst = (static_cast<size_t>(y) * t.width + x) * 4u;
        // OG Xbox P8 palettes are BGRA (B, G, R, A).
        img.pixels[dst + 0] = pe[2];
        img.pixels[dst + 1] = pe[1];
        img.pixels[dst + 2] = pe[0];
        img.pixels[dst + 3] = pe[3];
      }
    }
    return img;
  }
  if (t.fmt == 0x06u || t.fmt == 0x07u) {
    const size_t px_count = static_cast<size_t>(t.width) * static_cast<size_t>(t.height);
    if (px_count * 4u > avail) return std::nullopt;
    RgbaImage img;
    img.width = static_cast<int>(t.width);
    img.height = static_cast<int>(t.height);
    img.pixels.resize(px_count * 4u);
    for (uint32_t y = 0; y < t.height; ++y) {
      for (uint32_t x = 0; x < t.width; ++x) {
        const size_t si = OgXboxSwizzleIndex(x, y, t.width, t.height) * 4u;
        if (si + 4u > avail) return std::nullopt;
        const uint8_t* sp = base + si;
        const size_t dst = (static_cast<size_t>(y) * t.width + x) * 4u;
        img.pixels[dst + 0] = sp[2];
        img.pixels[dst + 1] = sp[1];
        img.pixels[dst + 2] = sp[0];
        img.pixels[dst + 3] = (t.fmt == 0x07u) ? 255u : sp[3];
      }
    }
    return img;
  }
  return std::nullopt;
}

std::optional<RgbaImage> DecodeXbeXtImage(std::span<const uint8_t> xbe_bytes) {
  if (xbe_bytes.size() < 0x128u || std::memcmp(xbe_bytes.data(), "XBEH", 4) != 0) {
    return std::nullopt;
  }
  const uint32_t base_addr = ReadLe32(xbe_bytes.data() + 0x104u);
  const uint32_t num_sections = ReadLe32(xbe_bytes.data() + 0x11Cu);
  const uint32_t sec_hdr_va = ReadLe32(xbe_bytes.data() + 0x120u);
  if (sec_hdr_va < base_addr || num_sections == 0u || num_sections > 256u) return std::nullopt;
  const uint64_t sec_hdr_off = uint64_t(sec_hdr_va - base_addr);
  if (sec_hdr_off + uint64_t(num_sections) * 56ull > xbe_bytes.size()) return std::nullopt;

  for (uint32_t i = 0; i < num_sections; ++i) {
    const size_t o = static_cast<size_t>(sec_hdr_off + uint64_t(i) * 56ull);
    const uint32_t raw_addr = ReadLe32(xbe_bytes.data() + o + 12u);
    const uint32_t raw_size = ReadLe32(xbe_bytes.data() + o + 16u);
    const uint32_t name_va = ReadLe32(xbe_bytes.data() + o + 20u);
    if (name_va < base_addr) continue;
    const uint64_t name_off = uint64_t(name_va - base_addr);
    if (name_off >= xbe_bytes.size()) continue;

    size_t name_len = 0u;
    while (name_off + name_len < xbe_bytes.size() && name_len < 64u &&
           xbe_bytes[static_cast<size_t>(name_off + name_len)] != 0u) {
      ++name_len;
    }
    const std::string_view sec_name(
        reinterpret_cast<const char*>(xbe_bytes.data() + static_cast<size_t>(name_off)), name_len);
    if (sec_name == "$$XTIMAGE") {
      if (raw_size == 0u || raw_size > kMaxXtImageBytes) return std::nullopt;
      if (uint64_t(raw_addr) + uint64_t(raw_size) > xbe_bytes.size()) return std::nullopt;
      return DecodeXpr0Texture(xbe_bytes.subspan(raw_addr, raw_size), 0u);
    }
  }
  return std::nullopt;
}

std::optional<RgbaImage> DecodeMpeg1IFrame(std::span<const uint8_t> mpeg1_es) {
  if (mpeg1_es.size() < 16u) return std::nullopt;

  // Locate sequence header (00 00 01 B3) for dimensions and optional custom intra quant matrix,
  // plus optional user data (00 00 01 B2) for CRI Sofdec / TMPGEnc extended DC precision.
  uint32_t width = 0u;
  uint32_t height = 0u;
  std::array<uint8_t, 64> intra_q = kMpeg1DefaultIntraQuant;
  bool have_seq = false;
  int intra_dc_precision = 0;

  size_t pos = 0u;
  size_t pic_start = std::string_view::npos;
  while (pos + 4u <= mpeg1_es.size()) {
    const size_t sc = FindStartCode(mpeg1_es, pos);
    if (sc == std::string_view::npos || sc + 4u > mpeg1_es.size()) break;
    const uint8_t code = mpeg1_es[sc + 3u];
    if (code == 0xB3u && sc + 12u <= mpeg1_es.size()) {
      BitReader br{mpeg1_es.data() + sc + 4u, mpeg1_es.size() - (sc + 4u)};
      width = br.Read(12);
      height = br.Read(12);
      br.Drop(4 + 4 + 18 + 1 + 10 + 1);  // aspect, fps, bitrate, marker, vbv, constrained
      const uint32_t load_intra = br.Read(1);
      if (load_intra != 0u) {
        for (size_t i = 0; i < 64u; ++i) {
          if (!br.HasBits(8)) return std::nullopt;
          const uint32_t qv = br.Read(8);
          intra_q[i] = static_cast<uint8_t>(qv == 0u ? 1u : qv);
        }
      } else {
        intra_q = kMpeg1DefaultIntraQuant;
      }
      have_seq = true;
    } else if (code == 0xB2u && sc + 4u < mpeg1_es.size()) {
      // Detect TMPGEnc / CRI Sofdec extended sequence header ("\0TMPGEXS\0"), which enables
      // 11-bit intra DC precision (intra_dc_precision = 3, dc_scale = 1, dc_pred reset = 1024).
      const size_t ud_start = sc + 4u;
      const size_t nxt = FindStartCode(mpeg1_es, ud_start);
      const size_t ud_end = (nxt == std::string_view::npos) ? mpeg1_es.size() : nxt;
      const size_t ud_len = ud_end - ud_start;
      if (ud_len > 29u) {
        const uint8_t* p = mpeg1_es.data() + ud_start;
        for (size_t i = 0u; i < 20u && i + 9u <= ud_len; ++i) {
          if (std::memcmp(p + i, "\0TMPGEXS\0", 9u) == 0) {
            intra_dc_precision = 3;
            // Honor explicit IDCPREC field if present (8-byte tag + 8-byte len + 8-byte ASCII digit).
            for (size_t k = i + 9u; k + 24u <= ud_len; ++k) {
              if (std::memcmp(p + k, "IDCPREC\0", 8u) == 0) {
                const char digit = static_cast<char>(p[k + 23u]);
                if (digit >= '0' && digit <= '3') {
                  intra_dc_precision = digit - '0';
                }
                break;
              }
            }
            break;
          }
        }
      }
    } else if (code == 0x00u && sc + 6u <= mpeg1_es.size()) {
      const uint8_t coding_type = static_cast<uint8_t>((mpeg1_es[sc + 5u] >> 3) & 7u);
      if (coding_type == 1u) {
        pic_start = sc;
        break;
      }
    }
    pos = sc + 4u;
  }

  const int dc_reset = 1 << (7 + intra_dc_precision);
  const int dc_scale = 1 << (3 - intra_dc_precision);

  if (!have_seq || pic_start == std::string_view::npos) return std::nullopt;
  if (width == 0u || height == 0u || width > kMaxTexDim || height > kMaxTexDim) {
    return std::nullopt;
  }

  const uint32_t mb_w = (width + 15u) / 16u;
  const uint32_t mb_h = (height + 15u) / 16u;
  const uint32_t y_stride = mb_w * 16u;
  const uint32_t y_rows = mb_h * 16u;
  const uint32_t c_stride = mb_w * 8u;
  const uint32_t c_rows = mb_h * 8u;
  std::vector<uint8_t> plane_y(static_cast<size_t>(y_stride) * y_rows, 16u);
  std::vector<uint8_t> plane_cb(static_cast<size_t>(c_stride) * c_rows, 128u);
  std::vector<uint8_t> plane_cr(static_cast<size_t>(c_stride) * c_rows, 128u);

  auto blit8x8 = [](std::vector<uint8_t>& plane, uint32_t stride, uint32_t ox, uint32_t oy,
                    const std::array<uint8_t, 64>& blk) {
    for (uint32_t r = 0; r < 8u; ++r) {
      std::memcpy(plane.data() + static_cast<size_t>(oy + r) * stride + ox, &blk[r * 8u], 8u);
    }
  };

  size_t cur = pic_start + 4u;
  uint32_t decoded_mbs = 0u;
  while (cur + 4u <= mpeg1_es.size()) {
    const size_t sc = FindStartCode(mpeg1_es, cur);
    if (sc == std::string_view::npos || sc + 4u > mpeg1_es.size()) break;
    const uint8_t code = mpeg1_es[sc + 3u];
    if (code == 0x00u || code == 0xB3u || code == 0xB7u || code == 0xB8u) break;
    if (code < 0x01u || code > 0xAFu) {
      cur = sc + 4u;
      continue;
    }

    const size_t next_sc = FindStartCode(mpeg1_es, sc + 4u);
    const size_t slice_end = (next_sc == std::string_view::npos) ? mpeg1_es.size() : next_sc;
    const uint32_t slice_row = static_cast<uint32_t>(code - 1u);
    if (slice_row >= mb_h) {
      cur = slice_end;
      continue;
    }

    BitReader br{mpeg1_es.data() + sc + 4u, slice_end - (sc + 4u)};
    if (!br.HasBits(6)) {
      cur = slice_end;
      continue;
    }
    int quant_scale = static_cast<int>(br.Read(5));
    if (quant_scale <= 0) quant_scale = 1;
    while (br.HasBits(1) && br.Read(1) == 1u) {
      if (!br.HasBits(8)) break;
      br.Drop(8);
    }

    int dc_pred[3] = {dc_reset, dc_reset, dc_reset};
    int mb_idx = static_cast<int>(slice_row * mb_w) - 1;
    const int total_mbs = static_cast<int>(mb_w * mb_h);

    while (br.HasBits(1) && br.PeekPadded(23) != 0u) {
      const int inc = DecodeMpeg1MbAddrInc(br);
      if (inc <= 0) break;
      mb_idx += inc;
      if (mb_idx < 0 || mb_idx >= total_mbs) break;

      // I-picture macroblock_type (ISO 11172-2 Table B.2a): "1" = intra, "01" = intra + quant.
      if (!br.HasBits(1)) break;
      if (br.Read(1) == 0u) {
        if (!br.HasBits(6) || br.Read(1) != 1u) break;
        quant_scale = static_cast<int>(br.Read(5));
        if (quant_scale <= 0) quant_scale = 1;
      }

      const uint32_t mb_x = static_cast<uint32_t>(mb_idx) % mb_w;
      const uint32_t mb_y = static_cast<uint32_t>(mb_idx) / mb_w;
      std::array<uint8_t, 64> blk{};
      bool ok = true;
      for (int b = 0; b < 6; ++b) {
        const bool is_chroma = (b >= 4);
        int& pred = (b < 4) ? dc_pred[0] : (b == 4 ? dc_pred[1] : dc_pred[2]);
        if (!DecodeMpeg1IntraBlock(br, is_chroma, quant_scale, dc_scale, intra_q, pred, blk)) {
          ok = false;
          break;
        }
        if (b == 0) blit8x8(plane_y, y_stride, mb_x * 16u, mb_y * 16u, blk);
        else if (b == 1) blit8x8(plane_y, y_stride, mb_x * 16u + 8u, mb_y * 16u, blk);
        else if (b == 2) blit8x8(plane_y, y_stride, mb_x * 16u, mb_y * 16u + 8u, blk);
        else if (b == 3) blit8x8(plane_y, y_stride, mb_x * 16u + 8u, mb_y * 16u + 8u, blk);
        else if (b == 4) blit8x8(plane_cb, c_stride, mb_x * 8u, mb_y * 8u, blk);
        else blit8x8(plane_cr, c_stride, mb_x * 8u, mb_y * 8u, blk);
      }
      if (!ok) break;
      ++decoded_mbs;
    }

    cur = slice_end;
  }

  if (decoded_mbs == 0u) return std::nullopt;

  // Convert YCbCr 4:2:0 to RGBA32 (BT.601 studio swing with bilinear chroma upsampling).
  RgbaImage img;
  img.width = static_cast<int>(width);
  img.height = static_cast<int>(height);
  img.pixels.resize(static_cast<size_t>(width) * static_cast<size_t>(height) * 4u);

  const uint32_t cw = (width + 1u) / 2u;
  const uint32_t ch = (height + 1u) / 2u;
  auto sample_chroma = [&](const std::vector<uint8_t>& plane, float fx, float fy) -> float {
    const int x0 = std::clamp(static_cast<int>(std::floor(fx)), 0, static_cast<int>(cw) - 1);
    const int y0 = std::clamp(static_cast<int>(std::floor(fy)), 0, static_cast<int>(ch) - 1);
    const int x1 = std::min(x0 + 1, static_cast<int>(cw) - 1);
    const int y1 = std::min(y0 + 1, static_cast<int>(ch) - 1);
    const float tx = std::clamp(fx - x0, 0.0f, 1.0f);
    const float ty = std::clamp(fy - y0, 0.0f, 1.0f);
    const float p00 = plane[static_cast<size_t>(y0) * c_stride + static_cast<size_t>(x0)];
    const float p10 = plane[static_cast<size_t>(y0) * c_stride + static_cast<size_t>(x1)];
    const float p01 = plane[static_cast<size_t>(y1) * c_stride + static_cast<size_t>(x0)];
    const float p11 = plane[static_cast<size_t>(y1) * c_stride + static_cast<size_t>(x1)];
    return (p00 * (1.0f - tx) + p10 * tx) * (1.0f - ty) +
           (p01 * (1.0f - tx) + p11 * tx) * ty;
  };

  for (uint32_t y = 0; y < height; ++y) {
    const float cy = (static_cast<float>(y) + 0.5f) * 0.5f - 0.5f;
    for (uint32_t x = 0; x < width; ++x) {
      const float cx = (static_cast<float>(x) + 0.5f) * 0.5f - 0.5f;
      const float Y = static_cast<float>(plane_y[static_cast<size_t>(y) * y_stride + x]);
      const float Cb = sample_chroma(plane_cb, cx, cy) - 128.0f;
      const float Cr = sample_chroma(plane_cr, cx, cy) - 128.0f;
      const float y_l = 1.164383f * (Y - 16.0f);
      const size_t dst = (static_cast<size_t>(y) * width + x) * 4u;
      img.pixels[dst + 0] = ClampByte(y_l + 1.596027f * Cr);
      img.pixels[dst + 1] = ClampByte(y_l - 0.391762f * Cb - 0.812968f * Cr);
      img.pixels[dst + 2] = ClampByte(y_l + 2.017232f * Cb);
      img.pixels[dst + 3] = 255u;
    }
  }
  return img;
}

std::optional<RgbaImage> ExtractGameSplashArt(Game game, const fs::path& source) {
  ArtSource src;
  if (!src.Open(source)) return std::nullopt;
  switch (game) {
    case Game::kDoa4:
      return ComposeDoa4(src);
    case Game::kDoa2u:
      return ComposeDoa2u(src);
    case Game::kDoa3:
      return ComposeDoa3(src);
    case Game::kDoaX2:
      return ComposeDoax2(src);
    case Game::kCount:
      return std::nullopt;
  }
  return std::nullopt;
}

bool EnsureGameSplashArtCached(Game game, const fs::path& source, const fs::path& user_data,
                               bool force_overwrite) {
  const fs::path dst = ArtFilePath(user_data, game);
  if (dst.empty()) return false;
  std::error_code ec;
  if (!force_overwrite && HasCurrentArtRevision(dst)) {
    return true;
  }
  const auto img = ExtractGameSplashArt(game, source);
  if (!img) return false;
  const std::vector<uint8_t> png = EncodePngRgba(*img);
  if (png.empty()) return false;
  fs::create_directories(dst.parent_path(), ec);
  if (ec) return false;
  const std::string err = doa4::durable::WriteFile(
      dst, std::string_view(reinterpret_cast<const char*>(png.data()), png.size()));
  return err.empty();
}

}  // namespace doa4::jukebox_art
