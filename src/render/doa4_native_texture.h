// Guest Xenos texture descriptor parser, untiler, endian swapper, and 16-bit unpacker
// for native SDL_GPU texture uploads.
#pragma once

#include <bit>
#include <cstddef>
#include <cstdint>

#include "render/doa4_native_2d.h"

namespace doa4::native_render {

struct DecodedTextureInfo {
  uint64_t key = 0;
  uint32_t phys_base = 0;
  uint32_t width = 0;
  uint32_t height = 0;
  uint32_t row_pitch_bytes = 0;
  NativeTextureFormat format = NativeTextureFormat::kUnknown;
  uint8_t swizzle[4] = {0, 1, 2, 3};
  uint8_t format_swizzle[4] = {0u, 1u, 2u, 3u};
  uint8_t decoded_signed_mask = 0u;
  NativeTextureDimension dimension = NativeTextureDimension::k2D;
  uint32_t depth_or_layers = 1;
  uint32_t phys_size_bytes = 0u;
  uint32_t mip_phys_base = 0u;
  uint32_t mip_phys_size_bytes = 0u;
  uint32_t mip_count = 1u;
};

// Parses 6 host-endian Xenos TextureFetch dwords (already swapped from guest BE).
// Returns false if fetch.type != kTexture or format is unsupported or width/height == 0.
bool DescribeGuestTexture(const uint32_t fetch_dwords[6], DecodedTextureInfo* out) noexcept;

// Untiles/endian-swaps mip 0 from `phys_mem` (length `phys_mem_size`) into `out_upload`
// (and optionally populates `out_info`). Returns false cleanly on any invalid or OOB input.
bool DecodeGuestTextureMip0(const uint32_t fetch_dwords[6],
                            const uint8_t* phys_mem,
                            size_t phys_mem_size,
                            TextureUploadCmd* out_upload,
                            DecodedTextureInfo* out_info = nullptr);

// Linearly copies `len` bytes from `src` to `dst` applying Xenos endian mode
// (0 = kNone, 1 = k8in16, 2 = k8in32, 3 = k16in32; any trailing partial word is copied verbatim).
// `dst` and `src` must either be disjoint or identical (`dst == src`); partial overlap is not
// supported.
void CopySwapXenosBytes(uint32_t endian_mode, void* dst, const void* src, size_t len) noexcept;

// Untiles a 2D block region from Xenos tiled layout (`src`) into linear rows (`dst`)
// with byte-swapping applied per block (`bpb_log2` in 0..4 for 1/2/4/8/16 bytes/block).
bool Untile2DBlocksFast(uint32_t bpb_log2,
                        uint32_t endian_mode,
                        uint8_t* dst,
                        size_t dst_row_bytes,
                        const uint8_t* src,
                        uint32_t offset_x,
                        uint32_t offset_y,
                        uint32_t width,
                        uint32_t height,
                        uint32_t input_pitch) noexcept;

// Tiles a 2D block region from linear rows (`src_linear`) into Xenos 2D tiled layout
// (`dst_tiled`) with byte-swapping applied per block (`bpb_log2` in 0..4, `endian_mode` in 0..3).
bool Tile2DBlocksFast(uint32_t bpb_log2,
                      uint32_t endian_mode,
                      uint8_t* dst_tiled,
                      size_t dst_tiled_bytes,
                      const uint8_t* src_linear,
                      size_t src_row_bytes,
                      uint32_t width,
                      uint32_t height,
                      uint32_t tiled_pitch_texels) noexcept;

// Returns the required guest RAM byte span for a Xenos 2D tiled A8R8G8B8 (0x18280186) surface of
// size `width` x `height` (pitch aligned up to 32 texels), or 0 on invalid/overflowing dimensions.
size_t ComputeXenosArgb8888TiledBytes(uint32_t width, uint32_t height) noexcept;

// Converts tightly packed host RGBA8 (`[R, G, B, A]`) into Xenos 0x18280186 tiled A8R8G8B8
// guest RAM layout (big-endian `[A, R, G, B]` per texel, pitch aligned up to 32 texels).
bool PackRgba8ToXenosArgb8888Tiled(const uint8_t* src_rgba8,
                                   uint32_t width,
                                   uint32_t height,
                                   uint8_t* dst_tiled,
                                   size_t dst_tiled_bytes) noexcept;

// Packs a host IEEE-754 float into a big-endian uint32_t whose raw memory bytes match PPC
// `*(float*)locked_ptr` reads on guest RAM.
constexpr uint32_t PackR32FloatToXenosBe32(float v) noexcept {
  const uint32_t bits = std::bit_cast<uint32_t>(v);
  if constexpr (std::endian::native == std::endian::little) {
    return std::byteswap(bits);
  }
  return bits;
}

}  // namespace doa4::native_render
