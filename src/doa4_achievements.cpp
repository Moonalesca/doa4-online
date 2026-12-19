// Pure helper for the ESC menu's Achievements tab (see doa4_achievements.h).
#include "doa4_achievements.h"

#include <algorithm>
#include <cstdlib>
#include <cstring>

#include "miniz.h"

namespace doa4::achievements {

Summary Summarize(std::span<const Item> items) {
  Summary s;
  s.total = static_cast<int>(items.size());
  for (const Item& item : items) {
    s.total_gs += static_cast<int>(item.gamerscore);
    if (item.unlocked) {
      ++s.unlocked;
      s.earned_gs += static_cast<int>(item.gamerscore);
    }
  }
  s.progress = s.total > 0 ? static_cast<float>(s.unlocked) / static_cast<float>(s.total) : 0.0f;
  return s;
}

namespace {

constexpr uint32_t kMaxIconDim = 1024;
constexpr size_t kMaxIdatBytes = 4u * 1024u * 1024u;

uint32_t ReadBe32(const uint8_t* p) {
  return (static_cast<uint32_t>(p[0]) << 24) | (static_cast<uint32_t>(p[1]) << 16) |
         (static_cast<uint32_t>(p[2]) << 8) | static_cast<uint32_t>(p[3]);
}

uint8_t PaethPredictor(uint8_t a, uint8_t b, uint8_t c) {
  const int p = static_cast<int>(a) + static_cast<int>(b) - static_cast<int>(c);
  const int pa = std::abs(p - static_cast<int>(a));
  const int pb = std::abs(p - static_cast<int>(b));
  const int pc = std::abs(p - static_cast<int>(c));
  if (pa <= pb && pa <= pc) return a;
  if (pb <= pc) return b;
  return c;
}

}  // namespace

std::optional<RgbaImage> DecodePngRgba(std::span<const uint8_t> png_bytes) {
  static constexpr uint8_t kSig[8] = {0x89, 'P', 'N', 'G', 0x0D, 0x0A, 0x1A, 0x0A};
  if (png_bytes.size() < 8 || std::memcmp(png_bytes.data(), kSig, 8) != 0) return std::nullopt;

  bool have_ihdr = false;
  uint32_t width = 0, height = 0;
  uint8_t bit_depth = 0, color_type = 0, interlace = 0;
  std::vector<uint8_t> palette;
  std::vector<uint8_t> trns;
  std::vector<uint8_t> idat;

  size_t pos = 8;
  while (pos + 12 <= png_bytes.size()) {
    const uint32_t len = ReadBe32(png_bytes.data() + pos);
    const uint8_t* type = png_bytes.data() + pos + 4;
    if (len > png_bytes.size() - pos - 12) return std::nullopt;
    const uint8_t* data = png_bytes.data() + pos + 8;
    pos += 12 + static_cast<size_t>(len);

    if (std::memcmp(type, "IHDR", 4) == 0) {
      if (have_ihdr || len != 13) return std::nullopt;
      width = ReadBe32(data);
      height = ReadBe32(data + 4);
      bit_depth = data[8];
      color_type = data[9];
      const uint8_t compression = data[10];
      const uint8_t filter = data[11];
      interlace = data[12];
      if (width == 0 || height == 0 || width > kMaxIconDim || height > kMaxIconDim) return std::nullopt;
      if (bit_depth != 8 || compression != 0 || filter != 0 || interlace != 0) return std::nullopt;
      if (color_type != 0 && color_type != 2 && color_type != 3 && color_type != 4 && color_type != 6) {
        return std::nullopt;
      }
      have_ihdr = true;
    } else if (std::memcmp(type, "PLTE", 4) == 0) {
      if (len == 0 || (len % 3) != 0 || len > 768) return std::nullopt;
      palette.assign(data, data + len);
    } else if (std::memcmp(type, "tRNS", 4) == 0) {
      if (len > 256) return std::nullopt;
      trns.assign(data, data + len);
    } else if (std::memcmp(type, "IDAT", 4) == 0) {
      if (!have_ihdr || idat.size() + len > kMaxIdatBytes) return std::nullopt;
      idat.insert(idat.end(), data, data + len);
    } else if (std::memcmp(type, "IEND", 4) == 0) {
      break;
    }
  }

  if (!have_ihdr || idat.empty()) return std::nullopt;
  if (color_type == 3 && palette.empty()) return std::nullopt;

  size_t bpp = 0;
  switch (color_type) {
    case 0: bpp = 1; break;
    case 2: bpp = 3; break;
    case 3: bpp = 1; break;
    case 4: bpp = 2; break;
    case 6: bpp = 4; break;
    default: return std::nullopt;
  }

  const size_t stride = static_cast<size_t>(width) * bpp;
  const size_t raw_size = (stride + 1) * static_cast<size_t>(height);
  std::vector<uint8_t> raw(raw_size);

  mz_stream strm{};
  strm.next_in = idat.data();
  strm.avail_in = static_cast<unsigned int>(idat.size());
  strm.next_out = raw.data();
  strm.avail_out = static_cast<unsigned int>(raw.size());
  if (mz_inflateInit(&strm) != MZ_OK) return std::nullopt;
  const int rc = mz_inflate(&strm, MZ_FINISH);
  const size_t got = static_cast<size_t>(strm.total_out);
  mz_inflateEnd(&strm);
  if (rc != MZ_STREAM_END || got != raw_size) return std::nullopt;

  // Unfilter scanlines in place.
  std::vector<uint8_t> prev(stride, 0);
  std::vector<uint8_t> curr(stride, 0);
  RgbaImage out;
  out.width = static_cast<int>(width);
  out.height = static_cast<int>(height);
  out.pixels.resize(static_cast<size_t>(width) * static_cast<size_t>(height) * 4u);

  const size_t palette_entries = palette.size() / 3u;
  for (uint32_t y = 0; y < height; ++y) {
    const uint8_t* src = raw.data() + static_cast<size_t>(y) * (stride + 1);
    const uint8_t filter = src[0];
    const uint8_t* in_row = src + 1;
    switch (filter) {
      case 0:
        std::memcpy(curr.data(), in_row, stride);
        break;
      case 1:
        for (size_t i = 0; i < stride; ++i) {
          const uint8_t a = i >= bpp ? curr[i - bpp] : 0;
          curr[i] = static_cast<uint8_t>(in_row[i] + a);
        }
        break;
      case 2:
        for (size_t i = 0; i < stride; ++i) {
          curr[i] = static_cast<uint8_t>(in_row[i] + prev[i]);
        }
        break;
      case 3:
        for (size_t i = 0; i < stride; ++i) {
          const uint8_t a = i >= bpp ? curr[i - bpp] : 0;
          const uint8_t b = prev[i];
          curr[i] = static_cast<uint8_t>(in_row[i] + ((static_cast<int>(a) + static_cast<int>(b)) >> 1));
        }
        break;
      case 4:
        for (size_t i = 0; i < stride; ++i) {
          const uint8_t a = i >= bpp ? curr[i - bpp] : 0;
          const uint8_t b = prev[i];
          const uint8_t c = i >= bpp ? prev[i - bpp] : 0;
          curr[i] = static_cast<uint8_t>(in_row[i] + PaethPredictor(a, b, c));
        }
        break;
      default:
        return std::nullopt;
    }

    uint8_t* dst = out.pixels.data() + static_cast<size_t>(y) * static_cast<size_t>(width) * 4u;
    switch (color_type) {
      case 0:
        for (uint32_t x = 0; x < width; ++x) {
          const uint8_t v = curr[x];
          dst[x * 4 + 0] = v;
          dst[x * 4 + 1] = v;
          dst[x * 4 + 2] = v;
          dst[x * 4 + 3] = 255;
        }
        break;
      case 2:
        for (uint32_t x = 0; x < width; ++x) {
          dst[x * 4 + 0] = curr[x * 3 + 0];
          dst[x * 4 + 1] = curr[x * 3 + 1];
          dst[x * 4 + 2] = curr[x * 3 + 2];
          dst[x * 4 + 3] = 255;
        }
        break;
      case 3:
        for (uint32_t x = 0; x < width; ++x) {
          const size_t idx = curr[x];
          if (idx >= palette_entries) return std::nullopt;
          dst[x * 4 + 0] = palette[idx * 3 + 0];
          dst[x * 4 + 1] = palette[idx * 3 + 1];
          dst[x * 4 + 2] = palette[idx * 3 + 2];
          dst[x * 4 + 3] = idx < trns.size() ? trns[idx] : 255;
        }
        break;
      case 4:
        for (uint32_t x = 0; x < width; ++x) {
          const uint8_t v = curr[x * 2 + 0];
          dst[x * 4 + 0] = v;
          dst[x * 4 + 1] = v;
          dst[x * 4 + 2] = v;
          dst[x * 4 + 3] = curr[x * 2 + 1];
        }
        break;
      case 6:
        std::memcpy(dst, curr.data(), static_cast<size_t>(width) * 4u);
        break;
    }
    prev.swap(curr);
  }
  return out;
}

}  // namespace doa4::achievements
