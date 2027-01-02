// Guest Xenos texture descriptor parser, untiler, endian swapper, and 16-bit unpacker.
#include "render/doa4_native_texture.h"

#include <algorithm>
#include <bit>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <limits>
#include <utility>
#include <vector>

#include <rex/bit.h>
#include <rex/math.h>
#include <rex/xenos/fetch.h>
#include <rex/xenos/format.h>
#include <rex/xenos/texture.h>

namespace doa4::native_render {
namespace {

constexpr uint32_t kMax3DTexDim = 256u;
constexpr uint64_t kMaxDecodedTextureBytes = 64ULL * 1024ULL * 1024ULL;
constexpr uint64_t kPhysicalMemWindowBytes = 0x20000000ULL;

enum class UnpackKind : uint8_t {
  kNone = 0,
  k565,
  k1555,
  k4444,
  kCtx1,
  kDxt3a,
  kDxt5aSigned,
  kDxnSigned,
  kDxnMixed,
  kPromote8_8ToFp16,
  kPromote8_8_8_8ToFp16,
  kPromote16_16ToFp16,
  kPromote16_16_16_16ToFp16,
  kPromote2_10_10_10ToFp16,
};

struct FormatMapping {
  NativeTextureFormat native = NativeTextureFormat::kUnknown;
  uint32_t output_bytes_per_block = 0;
  UnpackKind unpack = UnpackKind::kNone;
  bool unpack_to_texels = false;
};

constexpr FormatMapping MapTextureFormat(rex::xenos::TextureFormat fmt) noexcept {
  switch (fmt) {
    case rex::xenos::TextureFormat::k_8:
      return {NativeTextureFormat::kR8Unorm, 1u, UnpackKind::kNone, false};
    case rex::xenos::TextureFormat::k_8_8:
      return {NativeTextureFormat::kR8G8Unorm, 2u, UnpackKind::kNone, false};
    case rex::xenos::TextureFormat::k_8_8_8_8:
    case rex::xenos::TextureFormat::k_8_8_8_8_AS_16_16_16_16:
    case rex::xenos::TextureFormat::k_8_8_8_8_A:
    case rex::xenos::TextureFormat::k_8_8_8_8_GAMMA_EDRAM:
      return {NativeTextureFormat::kR8G8B8A8Unorm, 4u, UnpackKind::kNone, false};
    case rex::xenos::TextureFormat::k_2_10_10_10:
      return {NativeTextureFormat::kR10G10B10A2Unorm, 4u, UnpackKind::kNone, false};
    case rex::xenos::TextureFormat::k_16_16:
      return {NativeTextureFormat::kR16G16Unorm, 4u, UnpackKind::kNone, false};
    case rex::xenos::TextureFormat::k_16_16_16_16:
      return {NativeTextureFormat::kR16G16B16A16Unorm, 8u, UnpackKind::kNone, false};
    case rex::xenos::TextureFormat::k_16_FLOAT:
      return {NativeTextureFormat::kR16Float, 2u, UnpackKind::kNone, false};
    case rex::xenos::TextureFormat::k_16_16_FLOAT:
      return {NativeTextureFormat::kR16G16Float, 4u, UnpackKind::kNone, false};
    case rex::xenos::TextureFormat::k_16_16_16_16_FLOAT:
      return {NativeTextureFormat::kR16G16B16A16Float, 8u, UnpackKind::kNone, false};
    case rex::xenos::TextureFormat::k_32_FLOAT:
      return {NativeTextureFormat::kR32Float, 4u, UnpackKind::kNone, false};
    case rex::xenos::TextureFormat::k_5_6_5:
      return {NativeTextureFormat::kR8G8B8A8Unorm, 4u, UnpackKind::k565, false};
    case rex::xenos::TextureFormat::k_1_5_5_5:
      return {NativeTextureFormat::kR8G8B8A8Unorm, 4u, UnpackKind::k1555, false};
    case rex::xenos::TextureFormat::k_4_4_4_4:
      return {NativeTextureFormat::kR8G8B8A8Unorm, 4u, UnpackKind::k4444, false};
    case rex::xenos::TextureFormat::k_DXT1:
    case rex::xenos::TextureFormat::k_DXT1_AS_16_16_16_16:
      return {NativeTextureFormat::kBc1RgbaUnorm, 8u, UnpackKind::kNone, false};
    case rex::xenos::TextureFormat::k_DXT2_3:
    case rex::xenos::TextureFormat::k_DXT2_3_AS_16_16_16_16:
      return {NativeTextureFormat::kBc2RgbaUnorm, 16u, UnpackKind::kNone, false};
    case rex::xenos::TextureFormat::k_DXT4_5:
    case rex::xenos::TextureFormat::k_DXT4_5_AS_16_16_16_16:
      return {NativeTextureFormat::kBc3RgbaUnorm, 16u, UnpackKind::kNone, false};
    case rex::xenos::TextureFormat::k_DXT3A:
      return {NativeTextureFormat::kR8Unorm, 1u, UnpackKind::kDxt3a, true};
    case rex::xenos::TextureFormat::k_DXT5A:
      return {NativeTextureFormat::kBc4RUnorm, 8u, UnpackKind::kNone, false};
    case rex::xenos::TextureFormat::k_DXN:
      return {NativeTextureFormat::kBc5RgUnorm, 16u, UnpackKind::kNone, false};
    case rex::xenos::TextureFormat::k_CTX1:
      return {NativeTextureFormat::kR8G8Unorm, 2u, UnpackKind::kCtx1, true};
    default:
      return {};
  }
}

constexpr void MapFormatSwizzle(rex::xenos::TextureFormat fmt, uint8_t out[4]) noexcept {
  switch (fmt) {
    case rex::xenos::TextureFormat::k_8:
    case rex::xenos::TextureFormat::k_DXT3A:
    case rex::xenos::TextureFormat::k_DXT5A:
    case rex::xenos::TextureFormat::k_16_FLOAT:
    case rex::xenos::TextureFormat::k_32_FLOAT:
      out[0] = 0u;
      out[1] = 0u;
      out[2] = 0u;
      out[3] = 0u;
      return;
    case rex::xenos::TextureFormat::k_8_8:
    case rex::xenos::TextureFormat::k_16_16:
    case rex::xenos::TextureFormat::k_16_16_FLOAT:
    case rex::xenos::TextureFormat::k_DXN:
    case rex::xenos::TextureFormat::k_CTX1:
      out[0] = 0u;
      out[1] = 1u;
      out[2] = 1u;
      out[3] = 1u;
      return;
    case rex::xenos::TextureFormat::k_5_6_5:
      out[0] = 0u;
      out[1] = 1u;
      out[2] = 2u;
      out[3] = 2u;
      return;
    default:
      out[0] = 0u;
      out[1] = 1u;
      out[2] = 2u;
      out[3] = 3u;
      return;
  }
}

constexpr bool IsHardwareSignedOrFloatFormat(NativeTextureFormat fmt) noexcept {
  switch (fmt) {
    case NativeTextureFormat::kR8Snorm:
    case NativeTextureFormat::kR8G8Snorm:
    case NativeTextureFormat::kR8G8B8A8Snorm:
    case NativeTextureFormat::kR16G16Snorm:
    case NativeTextureFormat::kR16G16B16A16Snorm:
    case NativeTextureFormat::kR16Float:
    case NativeTextureFormat::kR16G16Float:
    case NativeTextureFormat::kR16G16B16A16Float:
    case NativeTextureFormat::kR32Float:
      return true;
    default:
      return false;
  }
}

constexpr FormatMapping ResolveFormatMapping(rex::xenos::TextureFormat guest_fmt,
                                             FormatMapping base,
                                             const rex::xenos::TextureFetch& fetch) noexcept {
  const bool sx = (fetch.sign_x == rex::xenos::TextureSign::kSigned);
  const bool sy = (fetch.sign_y == rex::xenos::TextureSign::kSigned);
  const bool sz = (fetch.sign_z == rex::xenos::TextureSign::kSigned);
  const bool sw = (fetch.sign_w == rex::xenos::TextureSign::kSigned);
  switch (guest_fmt) {
    case rex::xenos::TextureFormat::k_8:
      if (sx) {
        return {NativeTextureFormat::kR8Snorm, 1u, UnpackKind::kNone, false};
      }
      return base;
    case rex::xenos::TextureFormat::k_8_8:
      if (sx && sy) {
        return {NativeTextureFormat::kR8G8Snorm, 2u, UnpackKind::kNone, false};
      }
      if (sx || sy) {
        return {NativeTextureFormat::kR16G16Float, 4u, UnpackKind::kPromote8_8ToFp16, false};
      }
      return base;
    case rex::xenos::TextureFormat::k_8_8_8_8:
    case rex::xenos::TextureFormat::k_8_8_8_8_AS_16_16_16_16:
      if (sx && sy && sz && sw) {
        return {NativeTextureFormat::kR8G8B8A8Snorm, 4u, UnpackKind::kNone, false};
      }
      if (sx || sy || sz || sw) {
        return {NativeTextureFormat::kR16G16B16A16Float, 8u, UnpackKind::kPromote8_8_8_8ToFp16,
                false};
      }
      return base;
    case rex::xenos::TextureFormat::k_16_16:
      if (sx && sy) {
        return {NativeTextureFormat::kR16G16Snorm, 4u, UnpackKind::kNone, false};
      }
      if (sx || sy) {
        return {NativeTextureFormat::kR16G16Float, 4u, UnpackKind::kPromote16_16ToFp16, false};
      }
      return base;
    case rex::xenos::TextureFormat::k_16_16_16_16:
      if (sx && sy && sz && sw) {
        return {NativeTextureFormat::kR16G16B16A16Snorm, 8u, UnpackKind::kNone, false};
      }
      if (sx || sy || sz || sw) {
        return {NativeTextureFormat::kR16G16B16A16Float, 8u, UnpackKind::kPromote16_16_16_16ToFp16,
                false};
      }
      return base;
    case rex::xenos::TextureFormat::k_2_10_10_10:
      if (sx || sy || sz || sw) {
        return {NativeTextureFormat::kR16G16B16A16Float, 8u, UnpackKind::kPromote2_10_10_10ToFp16,
                false};
      }
      return base;
    case rex::xenos::TextureFormat::k_CTX1:
      if (sx && sy) {
        return {NativeTextureFormat::kR8G8Snorm, 2u, UnpackKind::kCtx1, true};
      }
      if (sx || sy) {
        return {NativeTextureFormat::kR16G16Float, 4u, UnpackKind::kCtx1, true};
      }
      return base;
    case rex::xenos::TextureFormat::k_DXT5A:
      if (sx) {
        return {NativeTextureFormat::kR8Snorm, 1u, UnpackKind::kDxt5aSigned, true};
      }
      return base;
    case rex::xenos::TextureFormat::k_DXN:
      if (sx && sy) {
        return {NativeTextureFormat::kR8G8Snorm, 2u, UnpackKind::kDxnSigned, true};
      }
      if (sx || sy) {
        return {NativeTextureFormat::kR16G16Float, 4u, UnpackKind::kDxnMixed, true};
      }
      return base;
    default:
      return base;
  }
}

constexpr uint64_t Fnv1aMixU32(uint64_t hash, uint32_t value) noexcept {
  constexpr uint64_t kFnvPrime = 0x100000001B3ULL;
  for (uint32_t i = 0u; i < 4u; ++i) {
    hash ^= static_cast<uint64_t>((value >> (i * 8u)) & 0xFFu);
    hash *= kFnvPrime;
  }
  return hash;
}

constexpr uint64_t ComputeTextureKey(uint32_t phys_base,
                                     uint32_t guest_format,
                                     uint32_t dimension,
                                     uint32_t width,
                                     uint32_t height,
                                     uint32_t depth_or_layers,
                                     uint32_t tiled_and_packed,
                                     uint32_t pitch,
                                     uint32_t endianness,
                                     uint32_t sign_bits,
                                     uint32_t mip_phys_base,
                                     uint32_t mip_count) noexcept {
  uint64_t hash = 0xCBF29CE484222325ULL;
  hash = Fnv1aMixU32(hash, phys_base);
  hash = Fnv1aMixU32(hash, guest_format);
  hash = Fnv1aMixU32(hash, dimension);
  hash = Fnv1aMixU32(hash, width);
  hash = Fnv1aMixU32(hash, height);
  hash = Fnv1aMixU32(hash, depth_or_layers);
  hash = Fnv1aMixU32(hash, tiled_and_packed);
  hash = Fnv1aMixU32(hash, pitch);
  hash = Fnv1aMixU32(hash, endianness);
  hash = Fnv1aMixU32(hash, sign_bits);
  hash = Fnv1aMixU32(hash, mip_phys_base);
  hash = Fnv1aMixU32(hash, mip_count);
  return hash;
}

constexpr uint8_t Expand5To8(uint32_t v) noexcept {
  return static_cast<uint8_t>((v * 255u + 15u) / 31u);
}

constexpr uint8_t Expand6To8(uint32_t v) noexcept {
  return static_cast<uint8_t>((v * 255u + 31u) / 63u);
}

inline void SwapBytes(rex::xenos::Endian endian, void* dst, const void* src, size_t len) noexcept {
  if (len == 0u) {
    return;
  }
  auto* d = static_cast<uint8_t*>(dst);
  const auto* s = static_cast<const uint8_t*>(src);
  switch (endian) {
    case rex::xenos::Endian::kNone:
      if (d != s) {
        std::memmove(d, s, len);
      }
      return;
    case rex::xenos::Endian::k8in16: {
      size_t i = 0u;
      for (; i + 8u <= len; i += 8u) {
        uint64_t v = 0u;
        std::memcpy(&v, s + i, sizeof(v));
        v = ((v & 0x00FF00FF00FF00FFULL) << 8u) | ((v & 0xFF00FF00FF00FF00ULL) >> 8u);
        std::memcpy(d + i, &v, sizeof(v));
      }
      for (; i + 2u <= len; i += 2u) {
        uint16_t v = 0u;
        std::memcpy(&v, s + i, sizeof(v));
        v = std::byteswap(v);
        std::memcpy(d + i, &v, sizeof(v));
      }
      if (i < len) {
        d[i] = s[i];
      }
      return;
    }
    case rex::xenos::Endian::k8in32: {
      size_t i = 0u;
      for (; i + 8u <= len; i += 8u) {
        uint64_t v = 0u;
        std::memcpy(&v, s + i, sizeof(v));
        v = std::rotl(std::byteswap(v), 32);
        std::memcpy(d + i, &v, sizeof(v));
      }
      if (i + 4u <= len) {
        uint32_t v = 0u;
        std::memcpy(&v, s + i, sizeof(v));
        v = std::byteswap(v);
        std::memcpy(d + i, &v, sizeof(v));
        i += 4u;
      }
      if (i < len) {
        if (d != s) {
          std::memmove(d + i, s + i, len - i);
        }
      }
      return;
    }
    case rex::xenos::Endian::k16in32: {
      size_t i = 0u;
      for (; i + 8u <= len; i += 8u) {
        uint64_t v = 0u;
        std::memcpy(&v, s + i, sizeof(v));
        v = ((v & 0x0000FFFF0000FFFFULL) << 16u) | ((v & 0xFFFF0000FFFF0000ULL) >> 16u);
        std::memcpy(d + i, &v, sizeof(v));
      }
      if (i + 4u <= len) {
        uint32_t v = 0u;
        std::memcpy(&v, s + i, sizeof(v));
        v = std::rotl(v, 16);
        std::memcpy(d + i, &v, sizeof(v));
        i += 4u;
      }
      if (i < len) {
        if (d != s) {
          std::memmove(d + i, s + i, len - i);
        }
      }
      return;
    }
    default:
      if (d != s) {
        std::memmove(d, s, len);
      }
      return;
  }
}

template <uint32_t kBpb, rex::xenos::Endian kEndian>
inline void CopySwapFixedBlock(uint8_t* dst, const uint8_t* src) noexcept {
  if constexpr (kBpb == 1u) {
    dst[0] = src[0];
  } else if constexpr (kBpb == 2u) {
    uint16_t v = 0u;
    std::memcpy(&v, src, sizeof(v));
    if constexpr (kEndian == rex::xenos::Endian::k8in16) {
      v = std::byteswap(v);
    }
    std::memcpy(dst, &v, sizeof(v));
  } else if constexpr (kBpb == 4u) {
    uint32_t v = 0u;
    std::memcpy(&v, src, sizeof(v));
    if constexpr (kEndian == rex::xenos::Endian::k8in16) {
      v = ((v & 0x00FF00FFu) << 8u) | ((v & 0xFF00FF00u) >> 8u);
    } else if constexpr (kEndian == rex::xenos::Endian::k8in32) {
      v = std::byteswap(v);
    } else if constexpr (kEndian == rex::xenos::Endian::k16in32) {
      v = std::rotl(v, 16);
    }
    std::memcpy(dst, &v, sizeof(v));
  } else if constexpr (kBpb == 8u) {
    uint64_t v = 0u;
    std::memcpy(&v, src, sizeof(v));
    if constexpr (kEndian == rex::xenos::Endian::k8in16) {
      v = ((v & 0x00FF00FF00FF00FFULL) << 8u) | ((v & 0xFF00FF00FF00FF00ULL) >> 8u);
    } else if constexpr (kEndian == rex::xenos::Endian::k8in32) {
      v = std::rotl(std::byteswap(v), 32);
    } else if constexpr (kEndian == rex::xenos::Endian::k16in32) {
      v = ((v & 0x0000FFFF0000FFFFULL) << 16u) | ((v & 0xFFFF0000FFFF0000ULL) >> 16u);
    }
    std::memcpy(dst, &v, sizeof(v));
  } else if constexpr (kBpb == 16u) {
    if constexpr (kEndian == rex::xenos::Endian::kNone) {
      std::memcpy(dst, src, 16u);
    } else {
      CopySwapFixedBlock<8u, kEndian>(dst, src);
      CopySwapFixedBlock<8u, kEndian>(dst + 8u, src + 8u);
    }
  }
}

template <uint32_t kBpbLog2, rex::xenos::Endian kEndian>
void Untile2DFast(uint8_t* dst,
                  size_t dst_row_bytes,
                  const uint8_t* src,
                  uint32_t offset_x,
                  uint32_t offset_y,
                  uint32_t width,
                  uint32_t height,
                  uint32_t input_pitch) noexcept {
  constexpr uint32_t kBpb = 1u << kBpbLog2;
  const uint32_t pitch_tiles = (input_pitch >> 5u) + ((input_pitch & 31u) != 0u ? 1u : 0u);

  for (uint32_t y = 0u; y < height; ++y) {
    const uint32_t gy = offset_y + y;
    const uint32_t macro_y = (gy >> 5u) * pitch_tiles;
    const uint32_t micro_y = ((gy & 6u) << 2u) << kBpbLog2;
    const uint32_t row_base = (macro_y << (kBpbLog2 + 7u)) + ((micro_y & ~0xFu) << 1u) +
                              (micro_y & 0xFu) + ((gy & 8u) << (3u + kBpbLog2)) + ((gy & 1u) << 4u);
    const uint32_t y16_off = (gy & 16u) << 7u;
    const uint32_t y8_shift = (gy & 8u) >> 2u;
    uint8_t* dst_row = dst + static_cast<size_t>(y) * dst_row_bytes;

    for (uint32_t x = 0u; x < width; ++x) {
      const uint32_t gx = offset_x + x;
      const uint32_t macro_x = (gx >> 5u) << (kBpbLog2 + 7u);
      const uint32_t micro_x = (gx & 7u) << kBpbLog2;
      const uint32_t offset = row_base + macro_x + ((micro_x & ~0xFu) << 1u) + (micro_x & 0xFu);
      const uint32_t byte_off = ((offset & ~0x1FFu) << 3u) + ((offset & 0x1C0u) << 2u) +
                                (offset & 0x3Fu) + y16_off + (((y8_shift + (gx >> 3u)) & 3u) << 6u);
      CopySwapFixedBlock<kBpb, kEndian>(dst_row + static_cast<size_t>(x) * kBpb, src + byte_off);
    }
  }
}

template <uint32_t kBpbLog2>
void Untile2DFastByEndian(rex::xenos::Endian endian,
                          uint8_t* dst,
                          size_t dst_row_bytes,
                          const uint8_t* src,
                          uint32_t offset_x,
                          uint32_t offset_y,
                          uint32_t width,
                          uint32_t height,
                          uint32_t input_pitch) noexcept {
  switch (endian) {
    case rex::xenos::Endian::kNone:
      Untile2DFast<kBpbLog2, rex::xenos::Endian::kNone>(
          dst, dst_row_bytes, src, offset_x, offset_y, width, height, input_pitch);
      return;
    case rex::xenos::Endian::k8in16:
      Untile2DFast<kBpbLog2, rex::xenos::Endian::k8in16>(
          dst, dst_row_bytes, src, offset_x, offset_y, width, height, input_pitch);
      return;
    case rex::xenos::Endian::k8in32:
      Untile2DFast<kBpbLog2, rex::xenos::Endian::k8in32>(
          dst, dst_row_bytes, src, offset_x, offset_y, width, height, input_pitch);
      return;
    case rex::xenos::Endian::k16in32:
      Untile2DFast<kBpbLog2, rex::xenos::Endian::k16in32>(
          dst, dst_row_bytes, src, offset_x, offset_y, width, height, input_pitch);
      return;
    default:
      Untile2DFast<kBpbLog2, rex::xenos::Endian::kNone>(
          dst, dst_row_bytes, src, offset_x, offset_y, width, height, input_pitch);
      return;
  }
}

bool Untile2DFastDispatch(uint32_t bpb_log2,
                          rex::xenos::Endian endian,
                          uint8_t* dst,
                          size_t dst_row_bytes,
                          const uint8_t* src,
                          uint32_t offset_x,
                          uint32_t offset_y,
                          uint32_t width,
                          uint32_t height,
                          uint32_t input_pitch) noexcept {
  if (bpb_log2 > 4u) {
    return false;
  }
  if (width == 0u || height == 0u) {
    return true;
  }
  if (dst == nullptr || src == nullptr) {
    return false;
  }
  if (static_cast<size_t>(width) > (std::numeric_limits<size_t>::max() >> bpb_log2)) {
    return false;
  }
  const size_t min_row_bytes = static_cast<size_t>(width) << bpb_log2;
  if (dst_row_bytes < min_row_bytes) {
    return false;
  }
  const uint64_t pitch_tiles =
      static_cast<uint64_t>(input_pitch >> 5u) + ((input_pitch & 31u) != 0u ? 1u : 0u);
  if (pitch_tiles == 0u) {
    return false;
  }
  const uint64_t end_x = static_cast<uint64_t>(offset_x) + static_cast<uint64_t>(width);
  const uint64_t end_y = static_cast<uint64_t>(offset_y) + static_cast<uint64_t>(height);
  if (end_x > std::numeric_limits<uint32_t>::max() ||
      end_y > std::numeric_limits<uint32_t>::max() ||
      end_x > pitch_tiles * 32ULL) {
    return false;
  }
  const uint64_t max_macro_idx =
      ((end_x - 1u) >> 5u) + ((end_y - 1u) >> 5u) * pitch_tiles;
  // Matches i32 GetTiledOffset2D / ParseGuestTexture's 0x7FFFFFFF bound and prevents
  // uint32_t wraparound in macro_y, offset, and byte_off + kBpb.
  if (max_macro_idx >= (uint64_t{1u} << (21u - bpb_log2))) {
    return false;
  }
  switch (bpb_log2) {
    case 0u:
      Untile2DFastByEndian<0u>(endian, dst, dst_row_bytes, src, offset_x, offset_y, width, height,
                               input_pitch);
      return true;
    case 1u:
      Untile2DFastByEndian<1u>(endian, dst, dst_row_bytes, src, offset_x, offset_y, width, height,
                               input_pitch);
      return true;
    case 2u:
      Untile2DFastByEndian<2u>(endian, dst, dst_row_bytes, src, offset_x, offset_y, width, height,
                               input_pitch);
      return true;
    case 3u:
      Untile2DFastByEndian<3u>(endian, dst, dst_row_bytes, src, offset_x, offset_y, width, height,
                               input_pitch);
      return true;
    case 4u:
      Untile2DFastByEndian<4u>(endian, dst, dst_row_bytes, src, offset_x, offset_y, width, height,
                               input_pitch);
      return true;
    default:
      return false;
  }
}

template <uint32_t kBpbLog2, rex::xenos::Endian kEndian>
void Tile2DFast(uint8_t* dst_tiled,
                const uint8_t* src_linear,
                size_t src_row_bytes,
                uint32_t width,
                uint32_t height,
                uint32_t tiled_pitch_texels) noexcept {
  constexpr uint32_t kBpb = 1u << kBpbLog2;
  const uint32_t pitch_tiles =
      (tiled_pitch_texels >> 5u) + ((tiled_pitch_texels & 31u) != 0u ? 1u : 0u);

  for (uint32_t y = 0u; y < height; ++y) {
    const uint32_t macro_y = (y >> 5u) * pitch_tiles;
    const uint32_t micro_y = ((y & 6u) << 2u) << kBpbLog2;
    const uint32_t row_base = (macro_y << (kBpbLog2 + 7u)) + ((micro_y & ~0xFu) << 1u) +
                              (micro_y & 0xFu) + ((y & 8u) << (3u + kBpbLog2)) + ((y & 1u) << 4u);
    const uint32_t y16_off = (y & 16u) << 7u;
    const uint32_t y8_shift = (y & 8u) >> 2u;
    const uint8_t* src_row = src_linear + static_cast<size_t>(y) * src_row_bytes;

    for (uint32_t x = 0u; x < width; ++x) {
      const uint32_t macro_x = (x >> 5u) << (kBpbLog2 + 7u);
      const uint32_t micro_x = (x & 7u) << kBpbLog2;
      const uint32_t offset = row_base + macro_x + ((micro_x & ~0xFu) << 1u) + (micro_x & 0xFu);
      const uint32_t byte_off = ((offset & ~0x1FFu) << 3u) + ((offset & 0x1C0u) << 2u) +
                                (offset & 0x3Fu) + y16_off + (((y8_shift + (x >> 3u)) & 3u) << 6u);
      CopySwapFixedBlock<kBpb, kEndian>(dst_tiled + byte_off,
                                        src_row + static_cast<size_t>(x) * kBpb);
    }
  }
}

template <uint32_t kBpbLog2>
void Tile2DFastByEndian(rex::xenos::Endian endian,
                        uint8_t* dst_tiled,
                        const uint8_t* src_linear,
                        size_t src_row_bytes,
                        uint32_t width,
                        uint32_t height,
                        uint32_t tiled_pitch_texels) noexcept {
  switch (endian) {
    case rex::xenos::Endian::kNone:
      Tile2DFast<kBpbLog2, rex::xenos::Endian::kNone>(dst_tiled, src_linear, src_row_bytes, width,
                                                      height, tiled_pitch_texels);
      return;
    case rex::xenos::Endian::k8in16:
      Tile2DFast<kBpbLog2, rex::xenos::Endian::k8in16>(dst_tiled, src_linear, src_row_bytes, width,
                                                       height, tiled_pitch_texels);
      return;
    case rex::xenos::Endian::k8in32:
      Tile2DFast<kBpbLog2, rex::xenos::Endian::k8in32>(dst_tiled, src_linear, src_row_bytes, width,
                                                       height, tiled_pitch_texels);
      return;
    case rex::xenos::Endian::k16in32:
      Tile2DFast<kBpbLog2, rex::xenos::Endian::k16in32>(dst_tiled, src_linear, src_row_bytes, width,
                                                        height, tiled_pitch_texels);
      return;
    default:
      Tile2DFast<kBpbLog2, rex::xenos::Endian::kNone>(dst_tiled, src_linear, src_row_bytes, width,
                                                      height, tiled_pitch_texels);
      return;
  }
}

bool Tile2DFastDispatch(uint32_t bpb_log2,
                        uint32_t endian_mode,
                        uint8_t* dst_tiled,
                        size_t dst_tiled_bytes,
                        const uint8_t* src_linear,
                        size_t src_row_bytes,
                        uint32_t width,
                        uint32_t height,
                        uint32_t tiled_pitch_texels) noexcept {
  if (bpb_log2 > 4u || endian_mode > 3u) {
    return false;
  }
  if (width == 0u || height == 0u) {
    return true;
  }
  if (dst_tiled == nullptr || src_linear == nullptr) {
    return false;
  }
  if (static_cast<size_t>(width) > (std::numeric_limits<size_t>::max() >> bpb_log2)) {
    return false;
  }
  const size_t min_row_bytes = static_cast<size_t>(width) << bpb_log2;
  if (src_row_bytes < min_row_bytes) {
    return false;
  }
  if (height > 1u &&
      static_cast<size_t>(height - 1u) >
          (std::numeric_limits<size_t>::max() - min_row_bytes) / src_row_bytes) {
    return false;
  }
  if (tiled_pitch_texels > 0xFFFFFFE0u) {
    return false;
  }
  const uint64_t pitch_tiles =
      static_cast<uint64_t>(tiled_pitch_texels >> 5u) + ((tiled_pitch_texels & 31u) != 0u ? 1u : 0u);
  if (pitch_tiles == 0u || static_cast<uint64_t>(width) > pitch_tiles * 32ULL) {
    return false;
  }
  const uint64_t max_macro_idx =
      (static_cast<uint64_t>(width - 1u) >> 5u) +
      (static_cast<uint64_t>(height - 1u) >> 5u) * pitch_tiles;
  if (max_macro_idx >= (uint64_t{1u} << (21u - bpb_log2))) {
    return false;
  }
  const uint32_t needed_bytes =
      rex::xenos::GetTiledAddressUpperBound2D(width, height, tiled_pitch_texels, bpb_log2);
  if (needed_bytes == 0u || dst_tiled_bytes < static_cast<size_t>(needed_bytes)) {
    return false;
  }
  const auto endian = static_cast<rex::xenos::Endian>(endian_mode);
  switch (bpb_log2) {
    case 0u:
      Tile2DFastByEndian<0u>(endian, dst_tiled, src_linear, src_row_bytes, width, height,
                             tiled_pitch_texels);
      return true;
    case 1u:
      Tile2DFastByEndian<1u>(endian, dst_tiled, src_linear, src_row_bytes, width, height,
                             tiled_pitch_texels);
      return true;
    case 2u:
      Tile2DFastByEndian<2u>(endian, dst_tiled, src_linear, src_row_bytes, width, height,
                             tiled_pitch_texels);
      return true;
    case 3u:
      Tile2DFastByEndian<3u>(endian, dst_tiled, src_linear, src_row_bytes, width, height,
                             tiled_pitch_texels);
      return true;
    case 4u:
      Tile2DFastByEndian<4u>(endian, dst_tiled, src_linear, src_row_bytes, width, height,
                             tiled_pitch_texels);
      return true;
    default:
      return false;
  }
}

void Unpack16ToRgba8(UnpackKind kind,
                     const uint8_t* src,
                     uint8_t* dst,
                     size_t texel_count) noexcept {
  for (size_t i = 0u; i < texel_count; ++i) {
    uint16_t v = 0u;
    std::memcpy(&v, src + i * 2u, sizeof(v));
    uint8_t* out = dst + i * 4u;
    // Emit Xenos (X, Y, Z, W) into (R, G, B, A) so TextureFetch::swizzle applies uniformly.
    switch (kind) {
      case UnpackKind::k565:
        out[0] = Expand5To8(v & 0x1Fu);
        out[1] = Expand6To8((v >> 5u) & 0x3Fu);
        out[2] = Expand5To8((v >> 11u) & 0x1Fu);
        out[3] = 255u;
        break;
      case UnpackKind::k1555:
        out[0] = Expand5To8(v & 0x1Fu);
        out[1] = Expand5To8((v >> 5u) & 0x1Fu);
        out[2] = Expand5To8((v >> 10u) & 0x1Fu);
        out[3] = ((v >> 15u) & 1u) != 0u ? 255u : 0u;
        break;
      case UnpackKind::k4444:
        out[0] = static_cast<uint8_t>((v & 0x0Fu) * 17u);
        out[1] = static_cast<uint8_t>(((v >> 4u) & 0x0Fu) * 17u);
        out[2] = static_cast<uint8_t>(((v >> 8u) & 0x0Fu) * 17u);
        out[3] = static_cast<uint8_t>(((v >> 12u) & 0x0Fu) * 17u);
        break;
      default:
        out[0] = 0u;
        out[1] = 0u;
        out[2] = 0u;
        out[3] = 0u;
        break;
    }
  }
}

uint16_t FloatToHalfBits(float f) noexcept {
  const uint32_t bits = std::bit_cast<uint32_t>(f);
  const uint16_t sign = static_cast<uint16_t>((bits >> 16u) & 0x8000u);
  const uint32_t raw_exp = (bits >> 23u) & 0xFFu;
  uint32_t mant = bits & 0x7FFFFFu;
  if (raw_exp == 0xFFu) {
    return static_cast<uint16_t>(sign | 0x7C00u | (mant != 0u ? 0x0200u : 0u));
  }
  const int32_t exp = static_cast<int32_t>(raw_exp) - 127 + 15;
  if (exp <= 0) {
    if (exp < -10) {
      return sign;
    }
    mant |= 0x800000u;
    const uint32_t shift = static_cast<uint32_t>(14 - exp);
    const uint32_t half_bit = 1u << (shift - 1u);
    const uint32_t rem_mask = (1u << shift) - 1u;
    uint32_t res = mant >> shift;
    const uint32_t rem = mant & rem_mask;
    if (rem > half_bit || (rem == half_bit && (res & 1u) != 0u)) {
      ++res;
    }
    return static_cast<uint16_t>(sign | res);
  }
  if (exp >= 31) {
    return static_cast<uint16_t>(sign | 0x7C00u);
  }
  const uint32_t rem = mant & 0x1FFFu;
  uint32_t res = (static_cast<uint32_t>(exp) << 10u) | (mant >> 13u);
  if (rem > 0x1000u || (rem == 0x1000u && (res & 1u) != 0u)) {
    ++res;
  }
  return static_cast<uint16_t>(sign | res);
}

int8_t InterpSnorm8Thirds(int8_t a, int8_t b, int32_t wa, int32_t wb) noexcept {
  const float val =
      (static_cast<float>(wa) * static_cast<float>(a) +
       static_cast<float>(wb) * static_cast<float>(b)) /
      3.0f;
  return static_cast<int8_t>(std::clamp<long>(std::lround(val), -128L, 127L));
}

void DecodeCtx1ChannelToFp16(uint8_t b0, uint8_t b1, bool is_signed, uint16_t out[4]) noexcept {
  if (is_signed) {
    const int8_t s0 = static_cast<int8_t>(b0);
    const int8_t s1 = static_cast<int8_t>(b1);
    const int8_t c[4] = {s0, s1, InterpSnorm8Thirds(s0, s1, 2, 1), InterpSnorm8Thirds(s0, s1, 1, 2)};
    for (uint32_t i = 0u; i < 4u; ++i) {
      out[i] = FloatToHalfBits(std::max(static_cast<float>(c[i]) / 127.0f, -1.0f));
    }
  } else {
    const uint8_t c[4] = {
        b0, b1,
        static_cast<uint8_t>((2.0f / 3.0f) * static_cast<float>(b0) +
                             (1.0f / 3.0f) * static_cast<float>(b1)),
        static_cast<uint8_t>((1.0f / 3.0f) * static_cast<float>(b0) +
                             (2.0f / 3.0f) * static_cast<float>(b1))};
    for (uint32_t i = 0u; i < 4u; ++i) {
      out[i] = FloatToHalfBits(static_cast<float>(c[i]) / 255.0f);
    }
  }
}

void UnpackCtx1Slice(const uint8_t* swapped_blocks,
                     uint64_t w_blk,
                     uint64_t h_blk,
                     uint32_t width,
                     uint32_t height,
                     uint32_t dst_row_pitch,
                     bool is_signed_r,
                     bool is_signed_g,
                     bool to_fp16,
                     uint8_t* dst) {
  for (uint64_t by = 0u; by < h_blk; ++by) {
    const uint32_t copy_h =
        std::min<uint32_t>(4u, height - static_cast<uint32_t>(by * 4u));
    for (uint64_t bx = 0u; bx < w_blk; ++bx) {
      const uint32_t copy_w =
          std::min<uint32_t>(4u, width - static_cast<uint32_t>(bx * 4u));
      const uint8_t* blk = swapped_blocks + static_cast<size_t>((by * w_blk + bx) * 8u);
      if (to_fp16) {
        uint16_t cr[4]{};
        uint16_t cg[4]{};
        DecodeCtx1ChannelToFp16(blk[1], blk[3], is_signed_r, cr);
        DecodeCtx1ChannelToFp16(blk[0], blk[2], is_signed_g, cg);
        uint32_t xx = 0u;
        std::memcpy(&xx, blk + 4u, sizeof(xx));
        for (uint32_t oy = 0u; oy < copy_h; ++oy) {
          uint8_t* out_row = dst + static_cast<size_t>(by * 4u + oy) * dst_row_pitch +
                             static_cast<size_t>(bx * 4u) * 4u;
          for (uint32_t ox = 0u; ox < copy_w; ++ox) {
            const uint32_t sel = (xx >> ((ox + oy * 4u) * 2u)) & 3u;
            const uint16_t rg[2] = {cr[sel], cg[sel]};
            std::memcpy(out_row + static_cast<size_t>(ox) * 4u, rg, sizeof(rg));
          }
        }
      } else if (is_signed_r && is_signed_g) {
        const int8_t r0 = static_cast<int8_t>(blk[1]);
        const int8_t r1 = static_cast<int8_t>(blk[3]);
        const int8_t g0 = static_cast<int8_t>(blk[0]);
        const int8_t g1 = static_cast<int8_t>(blk[2]);
        const int8_t cr[4] = {r0, r1, InterpSnorm8Thirds(r0, r1, 2, 1),
                              InterpSnorm8Thirds(r0, r1, 1, 2)};
        const int8_t cg[4] = {g0, g1, InterpSnorm8Thirds(g0, g1, 2, 1),
                              InterpSnorm8Thirds(g0, g1, 1, 2)};
        uint32_t xx = 0u;
        std::memcpy(&xx, blk + 4u, sizeof(xx));
        for (uint32_t oy = 0u; oy < copy_h; ++oy) {
          uint8_t* out_row = dst + static_cast<size_t>(by * 4u + oy) * dst_row_pitch +
                             static_cast<size_t>(bx * 4u) * 2u;
          for (uint32_t ox = 0u; ox < copy_w; ++ox) {
            const uint32_t sel = (xx >> ((ox + oy * 4u) * 2u)) & 3u;
            out_row[static_cast<size_t>(ox) * 2u + 0u] = static_cast<uint8_t>(cr[sel]);
            out_row[static_cast<size_t>(ox) * 2u + 1u] = static_cast<uint8_t>(cg[sel]);
          }
        }
      } else {
        uint8_t block_out[4u * 4u * 2u]{};
        // Pass kNone because swapped_blocks is already byte-swapped by SwapBytes (avoids SDK
        // CopySwapBlock k16in32 overflow).
        rex::xenos::ConvertTexelCTX1ToR8G8(rex::xenos::Endian::kNone, block_out, blk, 8u);
        for (uint32_t oy = 0u; oy < copy_h; ++oy) {
          std::memcpy(
              dst + static_cast<size_t>(by * 4u + oy) * dst_row_pitch +
                  static_cast<size_t>(bx * 4u) * 2u,
              block_out + static_cast<size_t>(oy) * 8u,
              static_cast<size_t>(copy_w) * 2u);
        }
      }
    }
  }
}

void UnpackBc4SignedBlock(const uint8_t blk[8], int8_t out[16]) noexcept {
  const int32_t e0 = std::max<int32_t>(static_cast<int8_t>(blk[0]), -127);
  const int32_t e1 = std::max<int32_t>(static_cast<int8_t>(blk[1]), -127);
  int8_t palette[8]{};
  palette[0] = static_cast<int8_t>(e0);
  palette[1] = static_cast<int8_t>(e1);
  if (e0 > e1) {
    for (int32_t i = 0; i < 6; ++i) {
      const float v = static_cast<float>((6 - i) * e0 + (1 + i) * e1) / 7.0f;
      palette[2 + i] = static_cast<int8_t>(std::clamp<long>(std::lround(v), -127L, 127L));
    }
  } else {
    for (int32_t i = 0; i < 4; ++i) {
      const float v = static_cast<float>((4 - i) * e0 + (1 + i) * e1) / 5.0f;
      palette[2 + i] = static_cast<int8_t>(std::clamp<long>(std::lround(v), -127L, 127L));
    }
    palette[6] = -127;
    palette[7] = 127;
  }
  uint64_t idx_bits = 0u;
  for (uint32_t i = 0u; i < 6u; ++i) {
    idx_bits |= static_cast<uint64_t>(blk[2u + i]) << (i * 8u);
  }
  for (uint32_t i = 0u; i < 16u; ++i) {
    out[i] = palette[(idx_bits >> (i * 3u)) & 0x07u];
  }
}

void UnpackBc4UnsignedBlock(const uint8_t blk[8], uint8_t out[16]) noexcept {
  const uint32_t e0 = blk[0];
  const uint32_t e1 = blk[1];
  uint8_t palette[8]{};
  palette[0] = static_cast<uint8_t>(e0);
  palette[1] = static_cast<uint8_t>(e1);
  if (e0 > e1) {
    for (uint32_t i = 0u; i < 6u; ++i) {
      const float v = static_cast<float>((6u - i) * e0 + (1u + i) * e1) / 7.0f;
      palette[2u + i] = static_cast<uint8_t>(std::clamp<long>(std::lround(v), 0L, 255L));
    }
  } else {
    for (uint32_t i = 0u; i < 4u; ++i) {
      const float v = static_cast<float>((4u - i) * e0 + (1u + i) * e1) / 5.0f;
      palette[2u + i] = static_cast<uint8_t>(std::clamp<long>(std::lround(v), 0L, 255L));
    }
    palette[6] = 0u;
    palette[7] = 255u;
  }
  uint64_t idx_bits = 0u;
  for (uint32_t i = 0u; i < 6u; ++i) {
    idx_bits |= static_cast<uint64_t>(blk[2u + i]) << (i * 8u);
  }
  for (uint32_t i = 0u; i < 16u; ++i) {
    out[i] = palette[(idx_bits >> (i * 3u)) & 0x07u];
  }
}

void UnpackDxt5aSignedSlice(const uint8_t* swapped_blocks,
                            uint64_t w_blk,
                            uint64_t h_blk,
                            uint32_t width,
                            uint32_t height,
                            uint32_t dst_row_pitch,
                            uint8_t* dst) noexcept {
  for (uint64_t by = 0u; by < h_blk; ++by) {
    const uint32_t copy_h =
        std::min<uint32_t>(4u, height - static_cast<uint32_t>(by * 4u));
    for (uint64_t bx = 0u; bx < w_blk; ++bx) {
      const uint32_t copy_w =
          std::min<uint32_t>(4u, width - static_cast<uint32_t>(bx * 4u));
      const uint8_t* blk = swapped_blocks + static_cast<size_t>((by * w_blk + bx) * 8u);
      int8_t block_out[16]{};
      UnpackBc4SignedBlock(blk, block_out);
      for (uint32_t oy = 0u; oy < copy_h; ++oy) {
        std::memcpy(
            dst + static_cast<size_t>(by * 4u + oy) * dst_row_pitch + static_cast<size_t>(bx * 4u),
            block_out + static_cast<size_t>(oy) * 4u, copy_w);
      }
    }
  }
}

void UnpackDxnSignedSlice(const uint8_t* swapped_blocks,
                          uint64_t w_blk,
                          uint64_t h_blk,
                          uint32_t width,
                          uint32_t height,
                          uint32_t dst_row_pitch,
                          uint8_t* dst) noexcept {
  for (uint64_t by = 0u; by < h_blk; ++by) {
    const uint32_t copy_h =
        std::min<uint32_t>(4u, height - static_cast<uint32_t>(by * 4u));
    for (uint64_t bx = 0u; bx < w_blk; ++bx) {
      const uint32_t copy_w =
          std::min<uint32_t>(4u, width - static_cast<uint32_t>(bx * 4u));
      const uint8_t* blk = swapped_blocks + static_cast<size_t>((by * w_blk + bx) * 16u);
      int8_t r_out[16]{};
      int8_t g_out[16]{};
      UnpackBc4SignedBlock(blk, r_out);
      UnpackBc4SignedBlock(blk + 8u, g_out);
      for (uint32_t oy = 0u; oy < copy_h; ++oy) {
        uint8_t* out_row = dst + static_cast<size_t>(by * 4u + oy) * dst_row_pitch +
                           static_cast<size_t>(bx * 4u) * 2u;
        for (uint32_t ox = 0u; ox < copy_w; ++ox) {
          out_row[static_cast<size_t>(ox) * 2u + 0u] =
              static_cast<uint8_t>(r_out[oy * 4u + ox]);
          out_row[static_cast<size_t>(ox) * 2u + 1u] =
              static_cast<uint8_t>(g_out[oy * 4u + ox]);
        }
      }
    }
  }
}

void UnpackDxnMixedSlice(const uint8_t* swapped_blocks,
                         uint64_t w_blk,
                         uint64_t h_blk,
                         uint32_t width,
                         uint32_t height,
                         uint32_t dst_row_pitch,
                         bool is_signed_r,
                         bool is_signed_g,
                         uint8_t* dst) noexcept {
  for (uint64_t by = 0u; by < h_blk; ++by) {
    const uint32_t copy_h =
        std::min<uint32_t>(4u, height - static_cast<uint32_t>(by * 4u));
    for (uint64_t bx = 0u; bx < w_blk; ++bx) {
      const uint32_t copy_w =
          std::min<uint32_t>(4u, width - static_cast<uint32_t>(bx * 4u));
      const uint8_t* blk = swapped_blocks + static_cast<size_t>((by * w_blk + bx) * 16u);
      int8_t rs[16]{};
      uint8_t ru[16]{};
      int8_t gs[16]{};
      uint8_t gu[16]{};
      if (is_signed_r) {
        UnpackBc4SignedBlock(blk, rs);
      } else {
        UnpackBc4UnsignedBlock(blk, ru);
      }
      if (is_signed_g) {
        UnpackBc4SignedBlock(blk + 8u, gs);
      } else {
        UnpackBc4UnsignedBlock(blk + 8u, gu);
      }
      for (uint32_t oy = 0u; oy < copy_h; ++oy) {
        uint8_t* out_row = dst + static_cast<size_t>(by * 4u + oy) * dst_row_pitch +
                           static_cast<size_t>(bx * 4u) * 4u;
        for (uint32_t ox = 0u; ox < copy_w; ++ox) {
          const uint32_t idx = oy * 4u + ox;
          const float rf = is_signed_r ? std::max(static_cast<float>(rs[idx]) / 127.0f, -1.0f)
                                       : (static_cast<float>(ru[idx]) / 255.0f);
          const float gf = is_signed_g ? std::max(static_cast<float>(gs[idx]) / 127.0f, -1.0f)
                                       : (static_cast<float>(gu[idx]) / 255.0f);
          const uint16_t rg[2] = {FloatToHalfBits(rf), FloatToHalfBits(gf)};
          std::memcpy(out_row + static_cast<size_t>(ox) * 4u, rg, sizeof(rg));
        }
      }
    }
  }
}

uint16_t Norm8ToHalf(uint8_t raw, bool is_signed) noexcept {
  if (is_signed) {
    return FloatToHalfBits(std::max(static_cast<float>(static_cast<int8_t>(raw)) / 127.0f, -1.0f));
  }
  return FloatToHalfBits(static_cast<float>(raw) / 255.0f);
}

uint16_t Norm16ToHalf(const uint8_t* p, bool is_signed) noexcept {
  if (is_signed) {
    int16_t s = 0;
    std::memcpy(&s, p, sizeof(s));
    return FloatToHalfBits(std::max(static_cast<float>(s) / 32767.0f, -1.0f));
  }
  uint16_t u = 0u;
  std::memcpy(&u, p, sizeof(u));
  return FloatToHalfBits(static_cast<float>(u) / 65535.0f);
}

uint16_t NormBitsToHalf(uint32_t raw, uint32_t width, bool is_signed) noexcept {
  const uint32_t mask = (1u << width) - 1u;
  const uint32_t u = raw & mask;
  if (is_signed) {
    const uint32_t shift = 32u - width;
    const int32_t s = static_cast<int32_t>(u << shift) >> shift;
    const float max_pos = static_cast<float>((1u << (width - 1u)) - 1u);
    return FloatToHalfBits(std::max(static_cast<float>(s) / max_pos, -1.0f));
  }
  return FloatToHalfBits(static_cast<float>(u) / static_cast<float>(mask));
}

void UnpackMixedToFp16(UnpackKind kind,
                       const uint8_t* src,
                       uint8_t* dst,
                       size_t texel_count,
                       const rex::xenos::TextureFetch& fetch) noexcept {
  const bool sx = (fetch.sign_x == rex::xenos::TextureSign::kSigned);
  const bool sy = (fetch.sign_y == rex::xenos::TextureSign::kSigned);
  const bool sz = (fetch.sign_z == rex::xenos::TextureSign::kSigned);
  const bool sw = (fetch.sign_w == rex::xenos::TextureSign::kSigned);
  for (size_t i = 0u; i < texel_count; ++i) {
    switch (kind) {
      case UnpackKind::kPromote8_8ToFp16: {
        const uint8_t* p = src + i * 2u;
        const uint16_t out[2] = {Norm8ToHalf(p[0], sx), Norm8ToHalf(p[1], sy)};
        std::memcpy(dst + i * 4u, out, sizeof(out));
        break;
      }
      case UnpackKind::kPromote8_8_8_8ToFp16: {
        const uint8_t* p = src + i * 4u;
        const uint16_t out[4] = {Norm8ToHalf(p[0], sx), Norm8ToHalf(p[1], sy),
                                 Norm8ToHalf(p[2], sz), Norm8ToHalf(p[3], sw)};
        std::memcpy(dst + i * 8u, out, sizeof(out));
        break;
      }
      case UnpackKind::kPromote16_16ToFp16: {
        const uint8_t* p = src + i * 4u;
        const uint16_t out[2] = {Norm16ToHalf(p, sx), Norm16ToHalf(p + 2u, sy)};
        std::memcpy(dst + i * 4u, out, sizeof(out));
        break;
      }
      case UnpackKind::kPromote16_16_16_16ToFp16: {
        const uint8_t* p = src + i * 8u;
        const uint16_t out[4] = {Norm16ToHalf(p, sx), Norm16ToHalf(p + 2u, sy),
                                 Norm16ToHalf(p + 4u, sz), Norm16ToHalf(p + 6u, sw)};
        std::memcpy(dst + i * 8u, out, sizeof(out));
        break;
      }
      case UnpackKind::kPromote2_10_10_10ToFp16: {
        uint32_t word = 0u;
        std::memcpy(&word, src + i * 4u, sizeof(word));
        const uint16_t out[4] = {
            NormBitsToHalf(word, 10u, sx),
            NormBitsToHalf(word >> 10u, 10u, sy),
            NormBitsToHalf(word >> 20u, 10u, sz),
            NormBitsToHalf(word >> 30u, 2u, sw),
        };
        std::memcpy(dst + i * 8u, out, sizeof(out));
        break;
      }
      default:
        break;
    }
  }
}

void UnpackDxt3aSlice(const uint8_t* swapped_blocks,
                      uint64_t w_blk,
                      uint64_t h_blk,
                      uint32_t width,
                      uint32_t height,
                      uint32_t dst_row_pitch,
                      uint8_t* dst) noexcept {
  for (uint64_t by = 0u; by < h_blk; ++by) {
    const uint32_t copy_h =
        std::min<uint32_t>(4u, height - static_cast<uint32_t>(by * 4u));
    for (uint64_t bx = 0u; bx < w_blk; ++bx) {
      const uint32_t copy_w =
          std::min<uint32_t>(4u, width - static_cast<uint32_t>(bx * 4u));
      const uint8_t* blk = swapped_blocks + static_cast<size_t>((by * w_blk + bx) * 8u);
      for (uint32_t oy = 0u; oy < copy_h; ++oy) {
        uint16_t row_bits = 0u;
        std::memcpy(&row_bits, blk + oy * 2u, sizeof(row_bits));
        uint8_t* out_row = dst + static_cast<size_t>(by * 4u + oy) * dst_row_pitch +
                           static_cast<size_t>(bx * 4u);
        for (uint32_t ox = 0u; ox < copy_w; ++ox) {
          const uint8_t a4 = static_cast<uint8_t>((row_bits >> (ox * 4u)) & 0x0Fu);
          out_row[ox] = static_cast<uint8_t>((a4 << 4u) | a4);
        }
      }
    }
  }
}

struct ParsedGuestTexture {
  DecodedTextureInfo info;
  rex::xenos::TextureFetch fetch{};
  rex::xenos::TextureInfo tex_info{};
  const rex::xenos::FormatInfo* fmt_info = nullptr;
  FormatMapping mapping{};
  uint32_t bytes_per_block = 0;
  uint64_t visible_width_blocks = 0;
  uint64_t visible_height_blocks = 0;
  uint32_t packed_x_blk = 0;
  uint32_t packed_y_blk = 0;
  uint32_t packed_z = 0;
  uint64_t needed_bytes = 0;
  uint64_t guest_row_bytes = 0;
  uint64_t visible_row_bytes = 0;
  uint64_t guest_slice_stride = 0;
  uint32_t bpb_log2 = 0;
  uint64_t slice_output_bytes = 0;
  uint64_t output_total_bytes = 0;
  rex::xenos::GuestTextureLayout mip_layout{};
  bool has_mip_layout = false;
};

bool ParseGuestTexture(const uint32_t fetch_dwords[6], ParsedGuestTexture* out) noexcept {
  if (fetch_dwords == nullptr || out == nullptr) {
    return false;
  }

  rex::xenos::TextureFetch fetch{};
  std::memcpy(&fetch, fetch_dwords, sizeof(fetch));
  if (fetch.type != rex::xenos::FetchConstantType::kTexture) {
    return false;
  }

  const FormatMapping base_mapping = MapTextureFormat(fetch.format);
  if (base_mapping.native == NativeTextureFormat::kUnknown) {
    return false;
  }
  const FormatMapping mapping = ResolveFormatMapping(fetch.format, base_mapping, fetch);

  // Guard against SDK REX_ASSERT traps on malformed descriptors before FromFetchConstant.
  NativeTextureDimension native_dim = NativeTextureDimension::k2D;
  switch (fetch.dimension) {
    case rex::xenos::DataDimension::k1D:
      if (fetch.stacked || fetch.tiled || fetch.packed_mips) {
        return false;
      }
      native_dim = NativeTextureDimension::k2D;
      break;
    case rex::xenos::DataDimension::k2DOrStacked:
      native_dim = NativeTextureDimension::k2D;
      break;
    case rex::xenos::DataDimension::kCube:
      if (fetch.stacked || fetch.size_2d.stack_depth != 5u) {
        return false;
      }
      native_dim = NativeTextureDimension::kCube;
      break;
    case rex::xenos::DataDimension::k3D:
      if (fetch.stacked) {
        return false;
      }
      native_dim = NativeTextureDimension::k3D;
      break;
    default:
      return false;
  }
  // Accept mip_min_level > 0 only for base-resident descriptors (base_address != 0,
  // mip_address == 0, mip_max_level == 0), as set by DOA4 via D3DSAMP_MAXMIPLEVEL
  // (sub_82758318; e.g. fetch=[0x84000002, 0x14E34052, 0x003FE1FF, 0x00280D10,
  // 0x003D0007, 0x00000200]). Reject aliased/mip-only/chained mip_min_level > 0
  // descriptors so mip 1+ is never mis-decoded at mip-0 dimensions.
  if (fetch.mip_min_level > 0u &&
      (fetch.base_address == 0u || fetch.mip_address != 0u || fetch.mip_max_level != 0u)) {
    return false;
  }

  const rex::xenos::FormatInfo* fmt_info = rex::xenos::FormatInfo::Get(fetch.format);
  if (fmt_info == nullptr || fmt_info->block_width == 0u || fmt_info->block_height == 0u) {
    return false;
  }
  const uint32_t bytes_per_block = fmt_info->GetBytesPerBlock();
  if (bytes_per_block == 0u || !std::has_single_bit(bytes_per_block)) {
    return false;
  }

  rex::xenos::TextureInfo tex_info{};
  if (!rex::xenos::TextureInfo::FromFetchConstant(fetch, &tex_info)) {
    return false;
  }

  const uint32_t width = tex_info.width_minus_1 + 1u;
  const uint32_t height = tex_info.height_minus_1 + 1u;
  uint32_t depth_or_layers = 1u;
  if (native_dim == NativeTextureDimension::kCube) {
    depth_or_layers = 6u;
  } else if (native_dim == NativeTextureDimension::k3D) {
    depth_or_layers = tex_info.depth_or_array_size_minus_1 + 1u;
    if (width > kMax3DTexDim || height > kMax3DTexDim || depth_or_layers > kMax3DTexDim) {
      return false;
    }
  }
  if (width == 0u || height == 0u || depth_or_layers == 0u) {
    return false;
  }

  const uint64_t visible_width_blocks =
      (static_cast<uint64_t>(width) + fmt_info->block_width - 1u) / fmt_info->block_width;
  const uint64_t visible_height_blocks =
      (static_cast<uint64_t>(height) + fmt_info->block_height - 1u) / fmt_info->block_height;
  if (visible_width_blocks == 0u || visible_height_blocks == 0u) {
    return false;
  }
  if (tex_info.extent.block_pitch_h == 0u) {
    return false;
  }

  const bool is_3d = (native_dim == NativeTextureDimension::k3D);
  const bool is_cube = (native_dim == NativeTextureDimension::kCube);

  uint32_t packed_x_blk = 0u;
  uint32_t packed_y_blk = 0u;
  uint32_t packed_z = 0u;
  if (fetch.packed_mips != 0u && fetch.dimension != rex::xenos::DataDimension::k1D) {
    (void)rex::xenos::GetPackedMipOffset(
        width, height, is_3d ? static_cast<uint32_t>(depth_or_layers) : 1u, fetch.format, 0u,
        packed_x_blk, packed_y_blk, packed_z);
  }

  const uint64_t end_x_blk = static_cast<uint64_t>(packed_x_blk) + visible_width_blocks;
  const uint64_t end_y_blk = static_cast<uint64_t>(packed_y_blk) + visible_height_blocks;
  const uint64_t end_z = static_cast<uint64_t>(packed_z) + depth_or_layers;
  if (fetch.dimension != rex::xenos::DataDimension::k1D &&
      (visible_width_blocks > tex_info.extent.block_pitch_h ||
       end_x_blk > tex_info.extent.block_pitch_h)) {
    return false;
  }

  const uint64_t bpb = bytes_per_block;
  const uint64_t guest_pitch_blk = tex_info.extent.block_pitch_h;
  const uint64_t guest_height_blk = tex_info.extent.block_pitch_v;
  uint64_t needed_bytes = 0u;
  uint64_t guest_row_bytes = 0u;
  uint64_t visible_row_bytes = 0u;
  uint64_t guest_slice_stride = 0u;
  uint32_t bpb_log2 = 0u;

  if (tex_info.is_tiled) {
    if (end_x_blk > std::numeric_limits<uint32_t>::max() ||
        end_y_blk > std::numeric_limits<uint32_t>::max() ||
        end_z > std::numeric_limits<uint32_t>::max()) {
      return false;
    }
    bpb_log2 = static_cast<uint32_t>(std::countr_zero(bytes_per_block));
    if (is_3d) {
      const uint64_t aligned_depth = rex::RoundUpPow2(static_cast<uint32_t>(end_z), 4u);
      const uint64_t height_depth_factor =
          std::max<uint64_t>(guest_height_blk * std::max<uint64_t>(aligned_depth, 1u), 1u);
      if (guest_pitch_blk > (0x7FFFFFFFULL / bpb) / height_depth_factor) {
        return false;
      }
      needed_bytes = rex::xenos::GetTiledAddressUpperBound3D(
          static_cast<uint32_t>(end_x_blk), static_cast<uint32_t>(end_y_blk),
          static_cast<uint32_t>(end_z), static_cast<uint32_t>(guest_pitch_blk),
          static_cast<uint32_t>(guest_height_blk), bpb_log2);
      if (needed_bytes == 0u) {
        return false;
      }
    } else {
      const uint32_t padded_h = rex::RoundUpPow2(static_cast<uint32_t>(end_y_blk), 32u);
      if (guest_pitch_blk > (0x7FFFFFFFULL / bpb) / std::max<uint32_t>(padded_h, 1u)) {
        return false;
      }
      const uint64_t single_face_needed = rex::xenos::GetTiledAddressUpperBound2D(
          static_cast<uint32_t>(end_x_blk), static_cast<uint32_t>(end_y_blk),
          static_cast<uint32_t>(guest_pitch_blk), bpb_log2);
      if (single_face_needed == 0u) {
        return false;
      }
      if (is_cube) {
        guest_slice_stride = rex::RoundUpPow2(
            guest_pitch_blk * bpb * static_cast<uint64_t>(padded_h),
            static_cast<uint64_t>(rex::xenos::kTextureSubresourceAlignmentBytes));
        if (guest_slice_stride >
            (std::numeric_limits<uint64_t>::max() - single_face_needed) / (depth_or_layers - 1u)) {
          return false;
        }
        needed_bytes = guest_slice_stride * (depth_or_layers - 1u) + single_face_needed;
      } else {
        needed_bytes = single_face_needed;
      }
    }
  } else {
    if (guest_pitch_blk > std::numeric_limits<uint64_t>::max() / bpb ||
        end_x_blk > std::numeric_limits<uint64_t>::max() / bpb) {
      return false;
    }
    guest_row_bytes = guest_pitch_blk * bpb;
    visible_row_bytes = visible_width_blocks * bpb;
    const uint64_t end_row_bytes = end_x_blk * bpb;
    if (end_y_blk - 1u > (std::numeric_limits<uint64_t>::max() - end_row_bytes) /
                             std::max<uint64_t>(guest_row_bytes, 1u)) {
      return false;
    }
    const uint64_t single_slice_needed = (end_y_blk - 1u) * guest_row_bytes + end_row_bytes;
    if (is_3d || is_cube) {
      if (guest_height_blk == 0u ||
          guest_row_bytes > std::numeric_limits<uint64_t>::max() / guest_height_blk) {
        return false;
      }
      guest_slice_stride = guest_row_bytes * guest_height_blk;
      if (is_cube) {
        const uint64_t align_mask =
            static_cast<uint64_t>(rex::xenos::kTextureSubresourceAlignmentBytes) - 1u;
        if (guest_slice_stride > std::numeric_limits<uint64_t>::max() - align_mask) {
          return false;
        }
        guest_slice_stride = (guest_slice_stride + align_mask) & ~align_mask;
      }
      const uint64_t slice_end = is_3d ? end_z : static_cast<uint64_t>(depth_or_layers);
      if (slice_end > 1u) {
        if (guest_slice_stride >
            (std::numeric_limits<uint64_t>::max() - single_slice_needed) / (slice_end - 1u)) {
          return false;
        }
        needed_bytes = guest_slice_stride * (slice_end - 1u) + single_slice_needed;
      } else {
        needed_bytes = single_slice_needed;
      }
    } else {
      needed_bytes = single_slice_needed;
    }
  }

  if (needed_bytes == 0u || needed_bytes > std::numeric_limits<uint32_t>::max()) {
    return false;
  }

  const uint64_t output_row_pitch = mapping.unpack_to_texels
                                        ? static_cast<uint64_t>(width) * mapping.output_bytes_per_block
                                        : visible_width_blocks * mapping.output_bytes_per_block;
  const uint64_t output_rows =
      mapping.unpack_to_texels ? static_cast<uint64_t>(height) : visible_height_blocks;
  if (output_row_pitch == 0u || output_row_pitch > std::numeric_limits<uint32_t>::max()) {
    return false;
  }
  if (output_row_pitch > std::numeric_limits<uint32_t>::max() / output_rows) {
    return false;
  }
  const uint64_t slice_output_bytes = output_row_pitch * output_rows;
  if (slice_output_bytes > kMaxDecodedTextureBytes / depth_or_layers) {
    return false;
  }
  const uint64_t output_total_bytes = slice_output_bytes * depth_or_layers;
  if (output_total_bytes > std::numeric_limits<size_t>::max()) {
    return false;
  }

  // Mask physical base address to the 512 MB Xbox 360 RAM range (matches SDK).
  const uint32_t phys_base = (static_cast<uint32_t>(fetch.base_address) & 0x1FFFFu) << 12u;

  uint32_t mip_phys_base = 0u;
  uint32_t mip_phys_size_bytes = 0u;
  uint32_t mip_count = 1u;
  rex::xenos::GuestTextureLayout mip_layout{};
  bool has_mip_layout = false;

  if (fetch.mip_address != 0u && fetch.mip_max_level > 0u &&
      fetch.dimension != rex::xenos::DataDimension::k1D && fetch.mip_min_level == 0u) {
    const uint32_t candidate_mip_base =
        (static_cast<uint32_t>(fetch.mip_address) & 0x1FFFFu) << 12u;
    const uint32_t depth_for_mips = is_3d ? depth_or_layers : 1u;
    const uint32_t longest_axis = std::max(std::max(width, height), depth_for_mips);
    const uint32_t max_level_for_dims = rex::log2_floor(longest_axis);
    const uint32_t clamped_max_level =
        std::min<uint32_t>(static_cast<uint32_t>(fetch.mip_max_level), max_level_for_dims);
    if (candidate_mip_base != 0u && clamped_max_level > 0u) {
      // Stacked 2D array descriptors advance each mip level by array_size layers in guest RAM,
      // so pass the real stack depth to GetGuestTextureLayout even when sampling slice 0.
      const uint32_t layout_depth_or_layers =
          (fetch.dimension == rex::xenos::DataDimension::k2DOrStacked && tex_info.is_stacked)
              ? (tex_info.depth_or_array_size_minus_1 + 1u)
              : depth_or_layers;
      const rex::xenos::GuestTextureLayout layout = rex::xenos::GetGuestTextureLayout(
          fetch.dimension, static_cast<uint32_t>(fetch.pitch), width, height,
          layout_depth_or_layers, tex_info.is_tiled, fetch.format, tex_info.has_packed_mips, true,
          clamped_max_level);
      if (layout.max_level > 0u && layout.mips_total_extent_bytes > 0u &&
          static_cast<uint64_t>(candidate_mip_base) +
                  static_cast<uint64_t>(layout.mips_total_extent_bytes) <=
              kPhysicalMemWindowBytes) {
        uint64_t total_out = output_total_bytes;
        bool mips_size_ok = true;
        for (uint32_t level = 1u; level <= layout.max_level; ++level) {
          const uint32_t mip_w = std::max(1u, width >> level);
          const uint32_t mip_h = std::max(1u, height >> level);
          const uint32_t mip_d = is_3d ? std::max(1u, depth_or_layers >> level) : depth_or_layers;
          const uint64_t mip_w_blk =
              (static_cast<uint64_t>(mip_w) + fmt_info->block_width - 1u) / fmt_info->block_width;
          const uint64_t mip_h_blk =
              (static_cast<uint64_t>(mip_h) + fmt_info->block_height - 1u) / fmt_info->block_height;
          const uint64_t mip_out_row =
              mapping.unpack_to_texels
                  ? static_cast<uint64_t>(mip_w) * mapping.output_bytes_per_block
                  : mip_w_blk * mapping.output_bytes_per_block;
          const uint64_t mip_out_rows =
              mapping.unpack_to_texels ? static_cast<uint64_t>(mip_h) : mip_h_blk;
          if (mip_out_row == 0u || mip_out_row > std::numeric_limits<uint32_t>::max() ||
              mip_out_row > std::numeric_limits<uint32_t>::max() / mip_out_rows) {
            mips_size_ok = false;
            break;
          }
          const uint64_t mip_slice_bytes = mip_out_row * mip_out_rows;
          if (mip_slice_bytes > (kMaxDecodedTextureBytes - total_out) / mip_d) {
            mips_size_ok = false;
            break;
          }
          total_out += mip_slice_bytes * mip_d;
        }
        if (mips_size_ok && total_out <= std::numeric_limits<uint32_t>::max() &&
            total_out <= std::numeric_limits<size_t>::max()) {
          mip_phys_base = candidate_mip_base;
          mip_phys_size_bytes = layout.mips_total_extent_bytes;
          mip_count = layout.max_level + 1u;
          mip_layout = layout;
          has_mip_layout = true;
        }
      }
    }
  }

  const uint32_t sign_bits =
      static_cast<uint32_t>(fetch.sign_x) | (static_cast<uint32_t>(fetch.sign_y) << 2u) |
      (static_cast<uint32_t>(fetch.sign_z) << 4u) | (static_cast<uint32_t>(fetch.sign_w) << 6u);
  const uint32_t tiled_and_packed =
      static_cast<uint32_t>(fetch.tiled) | (static_cast<uint32_t>(fetch.packed_mips) << 1u);

  DecodedTextureInfo info;
  info.phys_base = phys_base;
  info.width = width;
  info.height = height;
  info.row_pitch_bytes = static_cast<uint32_t>(output_row_pitch);
  info.format = mapping.native;
  MapFormatSwizzle(fetch.format, info.format_swizzle);
  info.decoded_signed_mask = IsHardwareSignedOrFloatFormat(info.format) ? 0x0Fu : 0u;
  info.dimension = native_dim;
  info.depth_or_layers = depth_or_layers;
  info.phys_size_bytes = static_cast<uint32_t>(needed_bytes);
  info.mip_phys_base = mip_phys_base;
  info.mip_phys_size_bytes = mip_phys_size_bytes;
  info.mip_count = mip_count;
  for (uint32_t i = 0u; i < 4u; ++i) {
    info.swizzle[i] = DecodeSwizzleChannel(fetch_dwords[3], i);
  }
  // Hash the guest Xenos format and channel signedness so distinct guest formats/SNORM variants
  // that share dimensions never collide. Swizzle is applied solely in shaders (DecodeGuestTextureMip0
  // produces unswizzled texels), so omit fetch.swizzle to avoid duplicate GPU texture uploads.
  info.key = ComputeTextureKey(phys_base, static_cast<uint32_t>(fetch.format),
                               static_cast<uint32_t>(native_dim), width, height, depth_or_layers,
                               tiled_and_packed, static_cast<uint32_t>(fetch.pitch),
                               static_cast<uint32_t>(fetch.endianness), sign_bits,
                               mip_phys_base, mip_count);

  out->info = info;
  out->fetch = fetch;
  out->tex_info = tex_info;
  out->fmt_info = fmt_info;
  out->mapping = mapping;
  out->bytes_per_block = bytes_per_block;
  out->visible_width_blocks = visible_width_blocks;
  out->visible_height_blocks = visible_height_blocks;
  out->packed_x_blk = packed_x_blk;
  out->packed_y_blk = packed_y_blk;
  out->packed_z = packed_z;
  out->needed_bytes = needed_bytes;
  out->guest_row_bytes = guest_row_bytes;
  out->visible_row_bytes = visible_row_bytes;
  out->guest_slice_stride = guest_slice_stride;
  out->bpb_log2 = bpb_log2;
  out->slice_output_bytes = slice_output_bytes;
  out->output_total_bytes = output_total_bytes;
  out->mip_layout = mip_layout;
  out->has_mip_layout = has_mip_layout;
  return true;
}

bool DecodeTextureLevel(const ParsedGuestTexture& parsed,
                        const uint8_t* src_base,
                        uint64_t src_avail_bytes,
                        uint32_t level_w,
                        uint32_t level_h,
                        uint32_t level_depth_or_layers,
                        uint64_t w_blk,
                        uint64_t h_blk,
                        uint32_t packed_x_blk,
                        uint32_t packed_y_blk,
                        uint32_t packed_z,
                        uint64_t guest_pitch_blk,
                        uint64_t guest_height_blk,
                        uint64_t guest_row_bytes,
                        uint64_t guest_slice_stride,
                        uint32_t out_row_pitch,
                        uint64_t slice_output_bytes,
                        uint8_t* level_dst,
                        std::vector<uint8_t>& raw_slice) {
  const uint64_t bpb = parsed.bytes_per_block;
  const rex::xenos::Endian endian = parsed.tex_info.endianness;
  const bool is_3d = (parsed.info.dimension == NativeTextureDimension::k3D);
  const bool needs_unpack = (parsed.mapping.unpack != UnpackKind::kNone);
  const uint64_t visible_row_bytes = w_blk * bpb;
  if (needs_unpack) {
    raw_slice.resize(static_cast<size_t>(w_blk * h_blk * bpb));
  }

  for (uint64_t slice = 0u; slice < level_depth_or_layers; ++slice) {
    uint8_t* slice_out = level_dst + static_cast<size_t>(slice * slice_output_bytes);
    uint8_t* decode_dst = needs_unpack ? raw_slice.data() : slice_out;
    const uint64_t decode_row_bytes =
        needs_unpack ? visible_row_bytes : static_cast<uint64_t>(out_row_pitch);

    if (parsed.tex_info.is_tiled && is_3d) {
      for (uint64_t by = 0u; by < h_blk; ++by) {
        uint8_t* dst_row = decode_dst + static_cast<size_t>(by * decode_row_bytes);
        for (uint64_t bx = 0u; bx < w_blk; ++bx) {
          const int32_t off = rex::xenos::GetTiledOffset3D(
              static_cast<int32_t>(packed_x_blk + bx),
              static_cast<int32_t>(packed_y_blk + by),
              static_cast<int32_t>(packed_z + slice),
              static_cast<uint32_t>(guest_pitch_blk), static_cast<uint32_t>(guest_height_blk),
              parsed.bpb_log2);
          if (off < 0 || static_cast<uint64_t>(off) + bpb > src_avail_bytes) {
            return false;
          }
          SwapBytes(endian, dst_row + static_cast<size_t>(bx * bpb), src_base + off,
                    static_cast<size_t>(bpb));
        }
      }
    } else if (parsed.tex_info.is_tiled) {
      const uint64_t slice_off = slice * guest_slice_stride;
      if (slice_off > src_avail_bytes) {
        return false;
      }
      const uint8_t* src_slice = src_base + static_cast<size_t>(slice_off);
      if (!Untile2DFastDispatch(parsed.bpb_log2, endian, decode_dst,
                                static_cast<size_t>(decode_row_bytes), src_slice, packed_x_blk,
                                packed_y_blk, static_cast<uint32_t>(w_blk),
                                static_cast<uint32_t>(h_blk),
                                static_cast<uint32_t>(guest_pitch_blk))) {
        return false;
      }
    } else {
      const uint64_t src_slice_idx = is_3d ? (static_cast<uint64_t>(packed_z) + slice) : slice;
      const uint8_t* src_slice = src_base + static_cast<size_t>(src_slice_idx * guest_slice_stride);
      const size_t packed_x_bytes = static_cast<size_t>(packed_x_blk) * static_cast<size_t>(bpb);
      for (uint64_t y = 0u; y < h_blk; ++y) {
        SwapBytes(endian, decode_dst + static_cast<size_t>(y * decode_row_bytes),
                  src_slice +
                      static_cast<size_t>((static_cast<uint64_t>(packed_y_blk) + y) *
                                          guest_row_bytes) +
                      packed_x_bytes,
                  static_cast<size_t>(visible_row_bytes));
      }
    }

    if (needs_unpack) {
      const bool sx = (parsed.fetch.sign_x == rex::xenos::TextureSign::kSigned);
      const bool sy = (parsed.fetch.sign_y == rex::xenos::TextureSign::kSigned);
      switch (parsed.mapping.unpack) {
        case UnpackKind::k565:
        case UnpackKind::k1555:
        case UnpackKind::k4444:
          Unpack16ToRgba8(parsed.mapping.unpack, raw_slice.data(), slice_out,
                          static_cast<size_t>(w_blk * h_blk));
          break;
        case UnpackKind::kCtx1:
          UnpackCtx1Slice(raw_slice.data(), w_blk, h_blk, level_w, level_h, out_row_pitch, sx, sy,
                          parsed.mapping.native == NativeTextureFormat::kR16G16Float, slice_out);
          break;
        case UnpackKind::kDxt3a:
          UnpackDxt3aSlice(raw_slice.data(), w_blk, h_blk, level_w, level_h, out_row_pitch,
                           slice_out);
          break;
        case UnpackKind::kDxt5aSigned:
          UnpackDxt5aSignedSlice(raw_slice.data(), w_blk, h_blk, level_w, level_h, out_row_pitch,
                                 slice_out);
          break;
        case UnpackKind::kDxnSigned:
          UnpackDxnSignedSlice(raw_slice.data(), w_blk, h_blk, level_w, level_h, out_row_pitch,
                               slice_out);
          break;
        case UnpackKind::kDxnMixed:
          UnpackDxnMixedSlice(raw_slice.data(), w_blk, h_blk, level_w, level_h, out_row_pitch, sx,
                              sy, slice_out);
          break;
        case UnpackKind::kPromote8_8ToFp16:
        case UnpackKind::kPromote8_8_8_8ToFp16:
        case UnpackKind::kPromote16_16ToFp16:
        case UnpackKind::kPromote16_16_16_16ToFp16:
        case UnpackKind::kPromote2_10_10_10ToFp16:
          UnpackMixedToFp16(parsed.mapping.unpack, raw_slice.data(), slice_out,
                            static_cast<size_t>(w_blk * h_blk), parsed.fetch);
          break;
        default:
          return false;
      }
    }
  }
  return true;
}

}  // namespace

bool DescribeGuestTexture(const uint32_t fetch_dwords[6], DecodedTextureInfo* out) noexcept {
  if (out == nullptr) {
    return false;
  }
  ParsedGuestTexture parsed;
  if (!ParseGuestTexture(fetch_dwords, &parsed)) {
    return false;
  }
  *out = parsed.info;
  return true;
}

bool DecodeGuestTextureMip0(const uint32_t fetch_dwords[6],
                            const uint8_t* phys_mem,
                            size_t phys_mem_size,
                            TextureUploadCmd* out_upload,
                            DecodedTextureInfo* out_info) {
  if (phys_mem == nullptr || out_upload == nullptr) {
    return false;
  }

  ParsedGuestTexture parsed;
  if (!ParseGuestTexture(fetch_dwords, &parsed)) {
    return false;
  }

  // Mip 0 is absent when mip_min_level > 0 unless it is a base-resident descriptor
  // (base_address != 0, mip_address == 0, mip_max_level == 0; see ParseGuestTexture),
  // or when mip_max_level > 0 with base_address == 0 and mip_address != 0 (mip-only stream).
  if (parsed.fetch.mip_min_level > 0u &&
      (parsed.fetch.base_address == 0u || parsed.fetch.mip_address != 0u ||
       parsed.fetch.mip_max_level != 0u)) {
    return false;
  }
  if (parsed.tex_info.mip_max_level > 0u && parsed.fetch.base_address == 0u &&
      parsed.fetch.mip_address != 0u) {
    return false;
  }

  const uint64_t bpb = parsed.bytes_per_block;
  const uint64_t w_blk = parsed.visible_width_blocks;
  const uint64_t h_blk = parsed.visible_height_blocks;
  const uint32_t depth_or_layers = parsed.info.depth_or_layers;
  const uint64_t guest_pitch_blk = parsed.tex_info.extent.block_pitch_h;
  const uint64_t guest_height_blk = parsed.tex_info.extent.block_pitch_v;
  const rex::xenos::Endian endian = parsed.tex_info.endianness;
  const bool is_3d = (parsed.info.dimension == NativeTextureDimension::k3D);
  const bool is_cube = (parsed.info.dimension == NativeTextureDimension::kCube);
  const uint64_t needed_bytes = parsed.needed_bytes;
  const uint64_t guest_row_bytes = parsed.guest_row_bytes;
  const uint64_t guest_slice_stride = parsed.guest_slice_stride;

  if (parsed.tex_info.is_tiled) {
    // Untile invokes SwapBytes per block, so reject sub-word endian swaps wider than a block.
    if ((endian == rex::xenos::Endian::k8in16 && bpb < 2u) ||
        ((endian == rex::xenos::Endian::k8in32 || endian == rex::xenos::Endian::k16in32) &&
         bpb < 4u)) {
      return false;
    }
  }

  if (needed_bytes > phys_mem_size ||
      static_cast<uint64_t>(parsed.info.phys_base) > phys_mem_size - needed_bytes) {
    return false;
  }

  const uint8_t* src_base = phys_mem + parsed.info.phys_base;

  TextureUploadCmd result;
  result.key = parsed.info.key;
  result.width = parsed.info.width;
  result.height = parsed.info.height;
  result.row_pitch_bytes = parsed.info.row_pitch_bytes;
  result.format = parsed.info.format;
  result.dimension = parsed.info.dimension;
  result.depth_or_layers = parsed.info.depth_or_layers;
  result.slice_pitch_bytes = static_cast<uint32_t>(parsed.slice_output_bytes);
  result.phys_addr = parsed.info.phys_base;
  result.mip_count = 1u;
  result.mip_phys_addr = 0u;
  result.pixels.resize(static_cast<size_t>(parsed.output_total_bytes));

  std::vector<uint8_t> raw_slice;
  if (!DecodeTextureLevel(parsed, src_base, needed_bytes, parsed.info.width, parsed.info.height,
                          depth_or_layers, w_blk, h_blk, parsed.packed_x_blk, parsed.packed_y_blk,
                          parsed.packed_z, guest_pitch_blk, guest_height_blk, guest_row_bytes,
                          guest_slice_stride, result.row_pitch_bytes, parsed.slice_output_bytes,
                          result.pixels.data(), raw_slice)) {
    return false;
  }

  result.mips.reserve(parsed.info.mip_count);
  result.mips.push_back(TextureUploadCmd::MipSliceDesc{
      parsed.info.width,
      parsed.info.height,
      parsed.info.depth_or_layers,
      parsed.info.row_pitch_bytes,
      static_cast<uint32_t>(parsed.slice_output_bytes),
      0u,
  });

  if (parsed.has_mip_layout && parsed.info.mip_count > 1u && parsed.info.mip_phys_base != 0u) {
    bool mips_ok =
        parsed.info.mip_phys_size_bytes <= phys_mem_size &&
        static_cast<uint64_t>(parsed.info.mip_phys_base) <=
            phys_mem_size - static_cast<uint64_t>(parsed.info.mip_phys_size_bytes);
    const rex::xenos::GuestTextureLayout& layout = parsed.mip_layout;
    for (uint32_t level = 1u; mips_ok && level < parsed.info.mip_count; ++level) {
      const uint32_t guest_level = std::min(level, layout.packed_level);
      const rex::xenos::GuestTextureLayout::Level& lvl = layout.mips[guest_level];
      const uint32_t mip_off = layout.mip_offsets_bytes[guest_level];
      const uint32_t mip_w = std::max(1u, parsed.info.width >> level);
      const uint32_t mip_h = std::max(1u, parsed.info.height >> level);
      const uint32_t mip_d = is_3d ? std::max(1u, depth_or_layers >> level) : depth_or_layers;
      const uint64_t mip_w_blk =
          (static_cast<uint64_t>(mip_w) + parsed.fmt_info->block_width - 1u) /
          parsed.fmt_info->block_width;
      const uint64_t mip_h_blk =
          (static_cast<uint64_t>(mip_h) + parsed.fmt_info->block_height - 1u) /
          parsed.fmt_info->block_height;

      uint32_t px_blk = 0u;
      uint32_t py_blk = 0u;
      uint32_t pz = 0u;
      if (parsed.tex_info.has_packed_mips && level >= layout.packed_level) {
        (void)rex::xenos::GetPackedMipOffset(parsed.info.width, parsed.info.height,
                                             is_3d ? depth_or_layers : 1u, parsed.fetch.format,
                                             level, px_blk, py_blk, pz);
      }

      const uint64_t end_x = static_cast<uint64_t>(px_blk) + mip_w_blk;
      const uint64_t end_y = static_cast<uint64_t>(py_blk) + mip_h_blk;
      const uint64_t end_z = static_cast<uint64_t>(pz) + mip_d;
      const uint64_t mip_guest_row_bytes = lvl.row_pitch_bytes;
      const uint64_t mip_guest_height_blk = lvl.z_layer_stride_block_rows;
      if (mip_w_blk == 0u || mip_h_blk == 0u || mip_guest_row_bytes == 0u ||
          (mip_guest_row_bytes % bpb) != 0u) {
        mips_ok = false;
        break;
      }
      const uint64_t mip_guest_pitch_blk = mip_guest_row_bytes / bpb;
      if (end_x > mip_guest_pitch_blk) {
        mips_ok = false;
        break;
      }

      uint64_t mip_guest_slice_stride = 0u;
      uint64_t mip_needed_bytes = 0u;
      if (parsed.tex_info.is_tiled) {
        if (end_x > std::numeric_limits<uint32_t>::max() ||
            end_y > std::numeric_limits<uint32_t>::max() ||
            end_z > std::numeric_limits<uint32_t>::max()) {
          mips_ok = false;
          break;
        }
        if (is_3d) {
          mip_needed_bytes = rex::xenos::GetTiledAddressUpperBound3D(
              static_cast<uint32_t>(end_x), static_cast<uint32_t>(end_y),
              static_cast<uint32_t>(end_z), static_cast<uint32_t>(mip_guest_pitch_blk),
              static_cast<uint32_t>(mip_guest_height_blk), parsed.bpb_log2);
        } else {
          const uint64_t single_face = rex::xenos::GetTiledAddressUpperBound2D(
              static_cast<uint32_t>(end_x), static_cast<uint32_t>(end_y),
              static_cast<uint32_t>(mip_guest_pitch_blk), parsed.bpb_log2);
          if (single_face == 0u) {
            mips_ok = false;
            break;
          }
          if (is_cube) {
            mip_guest_slice_stride = lvl.array_layer_stride_bytes;
            if (mip_guest_slice_stride >
                (std::numeric_limits<uint64_t>::max() - single_face) / (mip_d - 1u)) {
              mips_ok = false;
              break;
            }
            mip_needed_bytes = mip_guest_slice_stride * (mip_d - 1u) + single_face;
          } else {
            mip_needed_bytes = single_face;
          }
        }
      } else {
        const uint64_t end_row_bytes = end_x * bpb;
        if (end_y - 1u > (std::numeric_limits<uint64_t>::max() - end_row_bytes) /
                             std::max<uint64_t>(mip_guest_row_bytes, 1u)) {
          mips_ok = false;
          break;
        }
        const uint64_t single_slice = (end_y - 1u) * mip_guest_row_bytes + end_row_bytes;
        if (is_3d) {
          if (mip_guest_height_blk == 0u ||
              mip_guest_row_bytes > std::numeric_limits<uint64_t>::max() / mip_guest_height_blk) {
            mips_ok = false;
            break;
          }
          mip_guest_slice_stride = mip_guest_row_bytes * mip_guest_height_blk;
          if (end_z > 1u) {
            if (mip_guest_slice_stride >
                (std::numeric_limits<uint64_t>::max() - single_slice) / (end_z - 1u)) {
              mips_ok = false;
              break;
            }
            mip_needed_bytes = mip_guest_slice_stride * (end_z - 1u) + single_slice;
          } else {
            mip_needed_bytes = single_slice;
          }
        } else if (is_cube) {
          mip_guest_slice_stride = lvl.array_layer_stride_bytes;
          if (mip_guest_slice_stride >
              (std::numeric_limits<uint64_t>::max() - single_slice) / (mip_d - 1u)) {
            mips_ok = false;
            break;
          }
          mip_needed_bytes = mip_guest_slice_stride * (mip_d - 1u) + single_slice;
        } else {
          mip_needed_bytes = single_slice;
        }
      }

      const uint64_t level_phys_start =
          static_cast<uint64_t>(parsed.info.mip_phys_base) + static_cast<uint64_t>(mip_off);
      if (mip_needed_bytes == 0u || level_phys_start > phys_mem_size ||
          mip_needed_bytes > phys_mem_size - level_phys_start) {
        mips_ok = false;
        break;
      }

      const uint64_t mip_out_row_pitch =
          parsed.mapping.unpack_to_texels
              ? static_cast<uint64_t>(mip_w) * parsed.mapping.output_bytes_per_block
              : mip_w_blk * parsed.mapping.output_bytes_per_block;
      const uint64_t mip_out_rows =
          parsed.mapping.unpack_to_texels ? static_cast<uint64_t>(mip_h) : mip_h_blk;
      const uint64_t mip_slice_out_bytes = mip_out_row_pitch * mip_out_rows;
      const uint64_t mip_total_out_bytes = mip_slice_out_bytes * mip_d;
      const uint64_t data_offset = result.pixels.size();
      if (data_offset > std::numeric_limits<uint32_t>::max() ||
          mip_total_out_bytes > kMaxDecodedTextureBytes - data_offset) {
        mips_ok = false;
        break;
      }

      result.pixels.resize(static_cast<size_t>(data_offset + mip_total_out_bytes));
      if (!DecodeTextureLevel(parsed, phys_mem + level_phys_start, mip_needed_bytes, mip_w, mip_h,
                              mip_d, mip_w_blk, mip_h_blk, px_blk, py_blk, pz, mip_guest_pitch_blk,
                              mip_guest_height_blk, mip_guest_row_bytes, mip_guest_slice_stride,
                              static_cast<uint32_t>(mip_out_row_pitch), mip_slice_out_bytes,
                              result.pixels.data() + static_cast<size_t>(data_offset), raw_slice)) {
        mips_ok = false;
        break;
      }

      result.mips.push_back(TextureUploadCmd::MipSliceDesc{
          mip_w,
          mip_h,
          mip_d,
          static_cast<uint32_t>(mip_out_row_pitch),
          static_cast<uint32_t>(mip_slice_out_bytes),
          static_cast<uint32_t>(data_offset),
      });
    }

    if (mips_ok && result.mips.size() == parsed.info.mip_count) {
      result.mip_count = static_cast<uint32_t>(result.mips.size());
      result.mip_phys_addr = parsed.info.mip_phys_base;
    } else {
      // Gracefully fall back to mip 0 only if mip pages are OOB or truncated.
      // Keep result.key / parsed.info.key matching DescribeGuestTexture() so capture cache
      // lookups hit instead of re-decoding the same OOB descriptor every draw.
      result.pixels.resize(static_cast<size_t>(parsed.output_total_bytes));
      result.mips.resize(1u);
      result.mip_count = 1u;
      result.mip_phys_addr = 0u;
      parsed.info.mip_count = 1u;
      parsed.info.mip_phys_base = 0u;
      parsed.info.mip_phys_size_bytes = 0u;
    }
  }

  *out_upload = std::move(result);
  if (out_info != nullptr) {
    *out_info = parsed.info;
  }
  return true;
}

void CopySwapXenosBytes(uint32_t endian_mode, void* dst, const void* src, size_t len) noexcept {
  if (len == 0u || dst == nullptr || src == nullptr) {
    return;
  }
  SwapBytes(static_cast<rex::xenos::Endian>(endian_mode), dst, src, len);
}

bool Untile2DBlocksFast(uint32_t bpb_log2,
                        uint32_t endian_mode,
                        uint8_t* dst,
                        size_t dst_row_bytes,
                        const uint8_t* src,
                        uint32_t offset_x,
                        uint32_t offset_y,
                        uint32_t width,
                        uint32_t height,
                        uint32_t input_pitch) noexcept {
  return Untile2DFastDispatch(bpb_log2, static_cast<rex::xenos::Endian>(endian_mode), dst,
                              dst_row_bytes, src, offset_x, offset_y, width, height, input_pitch);
}

bool Tile2DBlocksFast(uint32_t bpb_log2,
                      uint32_t endian_mode,
                      uint8_t* dst_tiled,
                      size_t dst_tiled_bytes,
                      const uint8_t* src_linear,
                      size_t src_row_bytes,
                      uint32_t width,
                      uint32_t height,
                      uint32_t tiled_pitch_texels) noexcept {
  return Tile2DFastDispatch(bpb_log2, endian_mode, dst_tiled, dst_tiled_bytes, src_linear,
                            src_row_bytes, width, height, tiled_pitch_texels);
}

size_t ComputeXenosArgb8888TiledBytes(uint32_t width, uint32_t height) noexcept {
  if (width == 0u || height == 0u || width > 0xFFFFFFE0u || height > 0xFFFFFFE0u) {
    return 0u;
  }
  const uint32_t pitch_aligned = (width + 31u) & ~31u;
  const uint64_t pitch_tiles = static_cast<uint64_t>(pitch_aligned >> 5u);
  const uint64_t max_macro_idx =
      (static_cast<uint64_t>(width - 1u) >> 5u) +
      (static_cast<uint64_t>(height - 1u) >> 5u) * pitch_tiles;
  if (max_macro_idx >= (uint64_t{1u} << 19u)) {
    return 0u;
  }
  const uint32_t ub = rex::xenos::GetTiledAddressUpperBound2D(width, height, pitch_aligned, 2u);
  return static_cast<size_t>(ub);
}

bool PackRgba8ToXenosArgb8888Tiled(const uint8_t* src_rgba8,
                                   uint32_t width,
                                   uint32_t height,
                                   uint8_t* dst_tiled,
                                   size_t dst_tiled_bytes) noexcept {
  if (src_rgba8 == nullptr || dst_tiled == nullptr || width == 0u || height == 0u) {
    return false;
  }
  const size_t needed_bytes = ComputeXenosArgb8888TiledBytes(width, height);
  if (needed_bytes == 0u || dst_tiled_bytes < needed_bytes) {
    return false;
  }
  const uint64_t src_row_bytes_u64 = static_cast<uint64_t>(width) * 4ull;
  if (src_row_bytes_u64 > std::numeric_limits<size_t>::max() / static_cast<uint64_t>(height)) {
    return false;
  }
  const size_t src_row_bytes = static_cast<size_t>(src_row_bytes_u64);
  const uint32_t pitch_aligned = (width + 31u) & ~31u;
  const uint32_t pitch_tiles = pitch_aligned >> 5u;

  // Single-pass 2D Xenos tiling (bpb_log2 = 2) packing host [R, G, B, A] into Xenos 0x18280186
  // big-endian [A, R, G, B] guest RAM layout (exact inverse of Untile2DBlocksFast(2, 2) + BGRA
  // swizzle, and exact byte layout expected by savemenu_ConvertTextureToBmp24).
  for (uint32_t y = 0u; y < height; ++y) {
    const uint32_t macro_y = (y >> 5u) * pitch_tiles;
    const uint32_t micro_y = ((y & 6u) << 2u) << 2u;
    const uint32_t row_base = (macro_y << 9u) + ((micro_y & ~0xFu) << 1u) + (micro_y & 0xFu) +
                              ((y & 8u) << 5u) + ((y & 1u) << 4u);
    const uint32_t y16_off = (y & 16u) << 7u;
    const uint32_t y8_shift = (y & 8u) >> 2u;
    const uint8_t* src_row = src_rgba8 + static_cast<size_t>(y) * src_row_bytes;

    for (uint32_t x = 0u; x < width; ++x) {
      const uint32_t macro_x = (x >> 5u) << 9u;
      const uint32_t micro_x = (x & 7u) << 2u;
      const uint32_t offset = row_base + macro_x + ((micro_x & ~0xFu) << 1u) + (micro_x & 0xFu);
      const uint32_t byte_off = ((offset & ~0x1FFu) << 3u) + ((offset & 0x1C0u) << 2u) +
                                (offset & 0x3Fu) + y16_off + (((y8_shift + (x >> 3u)) & 3u) << 6u);
      const uint8_t* p = src_row + static_cast<size_t>(x) * 4u;
      uint8_t* d = dst_tiled + byte_off;
      d[0] = p[3];  // A
      d[1] = p[0];  // R
      d[2] = p[1];  // G
      d[3] = p[2];  // B
    }
  }
  return true;
}

}  // namespace doa4::native_render
