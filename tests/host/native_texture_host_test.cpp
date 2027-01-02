// Host test for src/render/doa4_native_texture.h/.cpp (Xenos guest texture decoder & untiler).
// Built and run by run_native_texture_test.bat (uses rex::xenos from %REXSDK_DIR%).

#include "render/doa4_native_texture.h"

#include <bit>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <vector>

#include <rex/memory/endian.h>
#include <rex/xenos/fetch.h>
#include <rex/xenos/format.h>
#include <rex/xenos/texture.h>

namespace {

int g_checks = 0;
int g_failures = 0;

#define CHECK(cond)                                               \
  do {                                                            \
    ++g_checks;                                                   \
    if (!(cond)) {                                                \
      std::printf("FAIL %s:%d: %s\n", __FILE__, __LINE__, #cond); \
      std::fflush(stdout);                                        \
      ++g_failures;                                               \
    }                                                             \
  } while (0)

using doa4::native_render::ComputeXenosArgb8888TiledBytes;
using doa4::native_render::CopySwapXenosBytes;
using doa4::native_render::DecodedTextureInfo;
using doa4::native_render::DecodeGuestTextureMip0;
using doa4::native_render::DescribeGuestTexture;
using doa4::native_render::NativeTextureDimension;
using doa4::native_render::NativeTextureFormat;
using doa4::native_render::PackR32FloatToXenosBe32;
using doa4::native_render::PackRgba8ToXenosArgb8888Tiled;
using doa4::native_render::TextureUploadCmd;
using doa4::native_render::Tile2DBlocksFast;
using doa4::native_render::Untile2DBlocksFast;

void PackFetch(const rex::xenos::TextureFetch& fetch, uint32_t out[6]) {
  std::memcpy(out, &fetch, sizeof(fetch));
}

rex::xenos::TextureFetch MakeBase2DFetch(rex::xenos::TextureFormat fmt,
                                         uint32_t width,
                                         uint32_t height,
                                         uint32_t pitch_div_32,
                                         bool tiled,
                                         rex::xenos::Endian endian,
                                         uint32_t base_page = 0u) {
  rex::xenos::TextureFetch f{};
  f.type = rex::xenos::FetchConstantType::kTexture;
  f.dimension = rex::xenos::DataDimension::k2DOrStacked;
  f.format = fmt;
  f.tiled = tiled ? 1u : 0u;
  f.endianness = endian;
  f.pitch = pitch_div_32;
  f.base_address = base_page;
  f.size_2d.width = width - 1u;
  f.size_2d.height = height - 1u;
  f.swizzle = REXGPU_SWIZZLE(R, G, B, A);
  return f;
}

uint8_t Expand5To8(uint32_t v) {
  return static_cast<uint8_t>((v * 255u + 15u) / 31u);
}

uint8_t Expand6To8(uint32_t v) {
  return static_cast<uint8_t>((v * 255u + 31u) / 63u);
}

void TestDecodeLinearK8() {
  constexpr uint32_t kWidth = 32u;
  constexpr uint32_t kHeight = 16u;
  constexpr uint32_t kGuestRowPitch = 256u;

  rex::xenos::TextureFetch fetch = MakeBase2DFetch(
      rex::xenos::TextureFormat::k_8, kWidth, kHeight, 1u, false, rex::xenos::Endian::kNone, 0u);
  fetch.swizzle = REXGPU_SWIZZLE(0, 0, 0, R);  // A8-style swizzle: (4, 4, 4, 0)
  uint32_t dwords[6]{};
  PackFetch(fetch, dwords);

  std::vector<uint8_t> phys_mem(static_cast<size_t>(kHeight) * kGuestRowPitch, 0xCCu);
  for (uint32_t y = 0u; y < kHeight; ++y) {
    for (uint32_t x = 0u; x < kWidth; ++x) {
      phys_mem[static_cast<size_t>(y) * kGuestRowPitch + x] =
          static_cast<uint8_t>((y * 17u + x * 5u + 3u) & 0xFFu);
    }
  }

  TextureUploadCmd upload;
  DecodedTextureInfo info;
  CHECK(DecodeGuestTextureMip0(dwords, phys_mem.data(), phys_mem.size(), &upload, &info));
  CHECK(upload.format == NativeTextureFormat::kR8Unorm);
  CHECK(upload.width == kWidth);
  CHECK(upload.height == kHeight);
  CHECK(upload.row_pitch_bytes == kWidth);
  CHECK(upload.pixels.size() == static_cast<size_t>(kWidth) * kHeight);
  CHECK(info.key == upload.key);
  CHECK(info.key != 0u);
  CHECK(info.phys_base == 0u);
  CHECK(info.format == NativeTextureFormat::kR8Unorm);
  CHECK(info.row_pitch_bytes == kWidth);
  CHECK(info.swizzle[0] == 4u);
  CHECK(info.swizzle[1] == 4u);
  CHECK(info.swizzle[2] == 4u);
  CHECK(info.swizzle[3] == 0u);

  for (uint32_t y = 0u; y < kHeight; ++y) {
    for (uint32_t x = 0u; x < kWidth; ++x) {
      const uint8_t expected = static_cast<uint8_t>((y * 17u + x * 5u + 3u) & 0xFFu);
      CHECK(upload.pixels[static_cast<size_t>(y) * kWidth + x] == expected);
    }
  }
}

void TestDecodeTiledK8888() {
  constexpr uint32_t kWidth = 32u;
  constexpr uint32_t kHeight = 32u;
  constexpr uint32_t kBasePage = 1u;
  constexpr uint32_t kPhysBase = kBasePage << 12u;

  rex::xenos::TextureFetch fetch = MakeBase2DFetch(
      rex::xenos::TextureFormat::k_8_8_8_8, kWidth, kHeight, 1u, true,
      rex::xenos::Endian::k8in32, kBasePage);
  fetch.swizzle = REXGPU_SWIZZLE(B, G, R, A);
  uint32_t dwords[6]{};
  PackFetch(fetch, dwords);

  const uint32_t upper_bound = rex::xenos::GetTiledAddressUpperBound2D(kWidth, kHeight, 32u, 2u);
  std::vector<uint8_t> phys_mem(static_cast<size_t>(kPhysBase) + upper_bound, 0u);

  for (uint32_t y = 0u; y < kHeight; ++y) {
    for (uint32_t x = 0u; x < kWidth; ++x) {
      const int32_t off =
          rex::xenos::GetTiledOffset2D(static_cast<int32_t>(x), static_cast<int32_t>(y), 32u, 2u);
      CHECK(off >= 0 && static_cast<uint32_t>(off) + 4u <= upper_bound);
      uint8_t* dst = phys_mem.data() + kPhysBase + off;
      // Guest big-endian 32-bit word: [A, B, C, D] -> after k8in32 swap: [D, C, B, A].
      dst[0] = static_cast<uint8_t>(0x10u + (y & 0x3Fu));
      dst[1] = static_cast<uint8_t>(0x40u + (x & 0x3Fu));
      dst[2] = static_cast<uint8_t>((x * 7u + y * 3u) & 0xFFu);
      dst[3] = static_cast<uint8_t>((x ^ y) | 0x80u);
    }
  }

  TextureUploadCmd upload;
  DecodedTextureInfo info;
  CHECK(DecodeGuestTextureMip0(dwords, phys_mem.data(), phys_mem.size(), &upload, &info));
  CHECK(upload.format == NativeTextureFormat::kR8G8B8A8Unorm);
  CHECK(upload.width == kWidth);
  CHECK(upload.height == kHeight);
  CHECK(upload.row_pitch_bytes == kWidth * 4u);
  CHECK(upload.pixels.size() == static_cast<size_t>(kWidth) * kHeight * 4u);
  CHECK(info.phys_base == kPhysBase);
  CHECK(info.swizzle[0] == 2u && info.swizzle[1] == 1u && info.swizzle[2] == 0u &&
        info.swizzle[3] == 3u);

  for (uint32_t y = 0u; y < kHeight; ++y) {
    for (uint32_t x = 0u; x < kWidth; ++x) {
      const uint8_t* px = upload.pixels.data() + (static_cast<size_t>(y) * kWidth + x) * 4u;
      CHECK(px[0] == static_cast<uint8_t>((x ^ y) | 0x80u));
      CHECK(px[1] == static_cast<uint8_t>((x * 7u + y * 3u) & 0xFFu));
      CHECK(px[2] == static_cast<uint8_t>(0x40u + (x & 0x3Fu)));
      CHECK(px[3] == static_cast<uint8_t>(0x10u + (y & 0x3Fu)));
    }
  }
}

void TestDecodeTiledDxt1() {
  constexpr uint32_t kWidth = 32u;
  constexpr uint32_t kHeight = 32u;
  constexpr uint32_t kBlocksX = kWidth / 4u;
  constexpr uint32_t kBlocksY = kHeight / 4u;
  constexpr uint32_t kBlockBytes = 8u;

  rex::xenos::TextureFetch fetch = MakeBase2DFetch(
      rex::xenos::TextureFormat::k_DXT1, kWidth, kHeight, 1u, true, rex::xenos::Endian::k8in16);
  uint32_t dwords[6]{};
  PackFetch(fetch, dwords);

  const uint32_t upper_bound = rex::xenos::GetTiledAddressUpperBound2D(kBlocksX, kBlocksY, 32u, 3u);
  std::vector<uint8_t> phys_mem(upper_bound, 0u);

  for (uint32_t by = 0u; by < kBlocksY; ++by) {
    for (uint32_t bx = 0u; bx < kBlocksX; ++bx) {
      const int32_t off =
          rex::xenos::GetTiledOffset2D(static_cast<int32_t>(bx), static_cast<int32_t>(by), 32u, 3u);
      CHECK(off >= 0 && static_cast<uint32_t>(off) + kBlockBytes <= upper_bound);
      uint8_t* dst = phys_mem.data() + off;
      for (uint32_t i = 0u; i < kBlockBytes; ++i) {
        dst[i] = static_cast<uint8_t>((by * 31u + bx * 13u + i * 7u + 1u) & 0xFFu);
      }
    }
  }

  TextureUploadCmd upload;
  DecodedTextureInfo info;
  CHECK(DecodeGuestTextureMip0(dwords, phys_mem.data(), phys_mem.size(), &upload, &info));
  CHECK(upload.format == NativeTextureFormat::kBc1RgbaUnorm);
  CHECK(upload.width == kWidth);
  CHECK(upload.height == kHeight);
  CHECK(upload.row_pitch_bytes == 64u);
  CHECK(upload.pixels.size() == static_cast<size_t>(kBlocksY) * 64u);
  CHECK(info.row_pitch_bytes == 64u);

  for (uint32_t by = 0u; by < kBlocksY; ++by) {
    for (uint32_t bx = 0u; bx < kBlocksX; ++bx) {
      const uint8_t* blk = upload.pixels.data() + static_cast<size_t>(by) * 64u + bx * kBlockBytes;
      for (uint32_t i = 0u; i < kBlockBytes; ++i) {
        const uint32_t src_i = i ^ 1u;  // k8in16 byte swap inside each 16-bit halfword
        const uint8_t expected =
            static_cast<uint8_t>((by * 31u + bx * 13u + src_i * 7u + 1u) & 0xFFu);
        CHECK(blk[i] == expected);
      }
    }
  }
}

void TestDecode16BitFormats() {
  constexpr uint32_t kWidth = 8u;
  constexpr uint32_t kHeight = 2u;
  constexpr uint32_t kGuestRowPitch = 256u;

  auto write_be16 = [](std::vector<uint8_t>& mem, uint32_t x, uint32_t y, uint16_t host_val) {
    const size_t off = static_cast<size_t>(y) * kGuestRowPitch + static_cast<size_t>(x) * 2u;
    mem[off + 0u] = static_cast<uint8_t>((host_val >> 8u) & 0xFFu);
    mem[off + 1u] = static_cast<uint8_t>(host_val & 0xFFu);
  };

  // k_5_6_5: bits 0..4 = X, bits 5..10 = Y, bits 11..15 = Z, W = 255
  {
    rex::xenos::TextureFetch fetch = MakeBase2DFetch(
        rex::xenos::TextureFormat::k_5_6_5, kWidth, kHeight, 1u, false, rex::xenos::Endian::k8in16);
    uint32_t dwords[6]{};
    PackFetch(fetch, dwords);

    std::vector<uint8_t> mem(static_cast<size_t>(kHeight) * kGuestRowPitch, 0u);
    const uint16_t samples[4] = {
        static_cast<uint16_t>(31u | (0u << 5u) | (0u << 11u)),
        static_cast<uint16_t>(0u | (63u << 5u) | (0u << 11u)),
        static_cast<uint16_t>(0u | (0u << 5u) | (31u << 11u)),
        static_cast<uint16_t>(3u | (32u << 5u) | (16u << 11u)),
    };
    for (uint32_t y = 0u; y < kHeight; ++y) {
      for (uint32_t x = 0u; x < kWidth; ++x) {
        write_be16(mem, x, y, samples[(y * kWidth + x) & 3u]);
      }
    }

    TextureUploadCmd upload;
    CHECK(DecodeGuestTextureMip0(dwords, mem.data(), mem.size(), &upload));
    CHECK(upload.format == NativeTextureFormat::kR8G8B8A8Unorm);
    CHECK(upload.row_pitch_bytes == kWidth * 4u);
    CHECK(upload.pixels.size() == static_cast<size_t>(kWidth) * kHeight * 4u);

    const uint8_t* p0 = upload.pixels.data() + 0u;
    const uint8_t* p1 = upload.pixels.data() + 4u;
    const uint8_t* p2 = upload.pixels.data() + 8u;
    const uint8_t* p3 = upload.pixels.data() + 12u;
    CHECK(p0[0] == 255u && p0[1] == 0u && p0[2] == 0u && p0[3] == 255u);
    CHECK(p1[0] == 0u && p1[1] == 255u && p1[2] == 0u && p1[3] == 255u);
    CHECK(p2[0] == 0u && p2[1] == 0u && p2[2] == 255u && p2[3] == 255u);
    CHECK(p3[0] == Expand5To8(3u) && p3[1] == Expand6To8(32u) && p3[2] == Expand5To8(16u) &&
          p3[3] == 255u);
  }

  // k_4_4_4_4: bits 0..3 = X, 4..7 = Y, 8..11 = Z, 12..15 = W (each * 17)
  {
    rex::xenos::TextureFetch fetch = MakeBase2DFetch(
        rex::xenos::TextureFormat::k_4_4_4_4, kWidth, kHeight, 1u, false,
        rex::xenos::Endian::k8in16);
    uint32_t dwords[6]{};
    PackFetch(fetch, dwords);

    std::vector<uint8_t> mem(static_cast<size_t>(kHeight) * kGuestRowPitch, 0u);
    write_be16(mem, 0u, 0u, 0xF5A1u);
    write_be16(mem, 1u, 1u, 0x0C83u);

    TextureUploadCmd upload;
    CHECK(DecodeGuestTextureMip0(dwords, mem.data(), mem.size(), &upload));
    CHECK(upload.format == NativeTextureFormat::kR8G8B8A8Unorm);
    CHECK(upload.row_pitch_bytes == kWidth * 4u);

    const uint8_t* p0 = upload.pixels.data() + 0u;
    CHECK(p0[0] == 0x11u && p0[1] == 0xAAu && p0[2] == 0x55u && p0[3] == 0xFFu);
    const uint8_t* p1 = upload.pixels.data() + (static_cast<size_t>(kWidth) + 1u) * 4u;
    CHECK(p1[0] == 0x33u && p1[1] == 0x88u && p1[2] == 0xCCu && p1[3] == 0x00u);
  }

  // k_1_5_5_5: bits 0..4 = X, 5..9 = Y, 10..14 = Z, bit 15 = W (0 or 255)
  {
    rex::xenos::TextureFetch fetch = MakeBase2DFetch(
        rex::xenos::TextureFormat::k_1_5_5_5, kWidth, kHeight, 1u, false,
        rex::xenos::Endian::k8in16);
    uint32_t dwords[6]{};
    PackFetch(fetch, dwords);

    std::vector<uint8_t> mem(static_cast<size_t>(kHeight) * kGuestRowPitch, 0u);
    write_be16(mem, 0u, 0u, static_cast<uint16_t>(31u | (16u << 5u) | (3u << 10u) | (1u << 15u)));
    write_be16(mem, 1u, 0u, static_cast<uint16_t>(0u | (31u << 5u) | (15u << 10u) | (0u << 15u)));

    TextureUploadCmd upload;
    CHECK(DecodeGuestTextureMip0(dwords, mem.data(), mem.size(), &upload));
    CHECK(upload.format == NativeTextureFormat::kR8G8B8A8Unorm);
    CHECK(upload.row_pitch_bytes == kWidth * 4u);

    const uint8_t* p0 = upload.pixels.data() + 0u;
    CHECK(p0[0] == 255u && p0[1] == Expand5To8(16u) && p0[2] == Expand5To8(3u) && p0[3] == 255u);
    const uint8_t* p1 = upload.pixels.data() + 4u;
    CHECK(p1[0] == 0u && p1[1] == 255u && p1[2] == Expand5To8(15u) && p1[3] == 0u);
  }
}

void TestDescribeFormatMappingsAndKeys() {
  struct Case {
    rex::xenos::TextureFormat guest;
    NativeTextureFormat native;
    uint32_t expected_row_pitch;
  };
  const Case cases[] = {
      {rex::xenos::TextureFormat::k_8, NativeTextureFormat::kR8Unorm, 32u},
      {rex::xenos::TextureFormat::k_8_8, NativeTextureFormat::kR8G8Unorm, 64u},
      {rex::xenos::TextureFormat::k_8_8_8_8, NativeTextureFormat::kR8G8B8A8Unorm, 128u},
      {rex::xenos::TextureFormat::k_8_8_8_8_AS_16_16_16_16, NativeTextureFormat::kR8G8B8A8Unorm,
       128u},
      {rex::xenos::TextureFormat::k_8_8_8_8_A, NativeTextureFormat::kR8G8B8A8Unorm, 128u},
      {rex::xenos::TextureFormat::k_5_6_5, NativeTextureFormat::kR8G8B8A8Unorm, 128u},
      {rex::xenos::TextureFormat::k_1_5_5_5, NativeTextureFormat::kR8G8B8A8Unorm, 128u},
      {rex::xenos::TextureFormat::k_4_4_4_4, NativeTextureFormat::kR8G8B8A8Unorm, 128u},
      {rex::xenos::TextureFormat::k_DXT1, NativeTextureFormat::kBc1RgbaUnorm, 64u},
      {rex::xenos::TextureFormat::k_DXT1_AS_16_16_16_16, NativeTextureFormat::kBc1RgbaUnorm, 64u},
      {rex::xenos::TextureFormat::k_DXT2_3, NativeTextureFormat::kBc2RgbaUnorm, 128u},
      {rex::xenos::TextureFormat::k_DXT2_3_AS_16_16_16_16, NativeTextureFormat::kBc2RgbaUnorm,
       128u},
      {rex::xenos::TextureFormat::k_DXT4_5, NativeTextureFormat::kBc3RgbaUnorm, 128u},
      {rex::xenos::TextureFormat::k_DXT4_5_AS_16_16_16_16, NativeTextureFormat::kBc3RgbaUnorm,
       128u},
      {rex::xenos::TextureFormat::k_DXT5A, NativeTextureFormat::kBc4RUnorm, 64u},
      {rex::xenos::TextureFormat::k_DXN, NativeTextureFormat::kBc5RgUnorm, 128u},
  };

  for (const Case& c : cases) {
    rex::xenos::TextureFetch f =
        MakeBase2DFetch(c.guest, 32u, 32u, 1u, true, rex::xenos::Endian::k8in16, 2u);
    uint32_t dwords[6]{};
    PackFetch(f, dwords);
    DecodedTextureInfo info;
    CHECK(DescribeGuestTexture(dwords, &info));
    CHECK(info.format == c.native);
    CHECK(info.row_pitch_bytes == c.expected_row_pitch);
    CHECK(info.width == 32u);
    CHECK(info.height == 32u);
    CHECK(info.phys_base == (2u << 12u));
  }

  // Verify key changes when key fields change (format, dims, tiled, pitch, endianness),
  // while descriptors differing ONLY in fetch.swizzle share the same key and preserve swizzle.
  rex::xenos::TextureFetch base = MakeBase2DFetch(
      rex::xenos::TextureFormat::k_8_8_8_8, 32u, 32u, 1u, true, rex::xenos::Endian::k8in32, 4u);
  uint32_t dwords[6]{};
  DecodedTextureInfo k_base, k_alt;
  PackFetch(base, dwords);
  CHECK(DescribeGuestTexture(dwords, &k_base));

  auto check_diff = [&](rex::xenos::TextureFetch alt) {
    PackFetch(alt, dwords);
    CHECK(DescribeGuestTexture(dwords, &k_alt));
    CHECK(k_alt.key != k_base.key);
  };
  {
    auto a = base;
    a.format = rex::xenos::TextureFormat::k_8_8_8_8_A;
    check_diff(a);
  }
  {
    auto a = base;
    a.format = rex::xenos::TextureFormat::k_5_6_5;
    check_diff(a);
  }
  {
    auto a = base;
    a.size_2d.width = 15u;
    check_diff(a);
  }
  {
    auto a = base;
    a.tiled = 0u;
    check_diff(a);
  }
  {
    auto a = base;
    a.pitch = 2u;
    check_diff(a);
  }
  {
    auto a = base;
    a.endianness = rex::xenos::Endian::kNone;
    check_diff(a);
  }
  {
    auto a = base;
    a.swizzle = REXGPU_SWIZZLE(B, G, R, A);
    PackFetch(a, dwords);
    CHECK(DescribeGuestTexture(dwords, &k_alt));
    CHECK(k_alt.key == k_base.key);
    CHECK(k_base.swizzle[0] == 0u && k_base.swizzle[1] == 1u && k_base.swizzle[2] == 2u &&
          k_base.swizzle[3] == 3u);
    CHECK(k_alt.swizzle[0] == 2u && k_alt.swizzle[1] == 1u && k_alt.swizzle[2] == 0u &&
          k_alt.swizzle[3] == 3u);
  }
}

void TestDecodeInvalidAndOutOfBounds() {
  std::vector<uint8_t> phys_mem(16384u, 0u);
  TextureUploadCmd upload;
  DecodedTextureInfo info;

  rex::xenos::TextureFetch valid_linear = MakeBase2DFetch(
      rex::xenos::TextureFormat::k_8, 32u, 16u, 1u, false, rex::xenos::Endian::kNone, 0u);
  uint32_t valid_dwords[6]{};
  PackFetch(valid_linear, valid_dwords);

  // Null pointers.
  CHECK(!DescribeGuestTexture(nullptr, &info));
  CHECK(!DescribeGuestTexture(valid_dwords, nullptr));
  CHECK(!DecodeGuestTextureMip0(nullptr, phys_mem.data(), phys_mem.size(), &upload, &info));
  CHECK(!DecodeGuestTextureMip0(valid_dwords, nullptr, phys_mem.size(), &upload, &info));
  CHECK(!DecodeGuestTextureMip0(valid_dwords, phys_mem.data(), phys_mem.size(), nullptr, &info));

  // Invalid fetch constant types.
  for (auto bad_type : {rex::xenos::FetchConstantType::kInvalidTexture,
                        rex::xenos::FetchConstantType::kInvalidVertex,
                        rex::xenos::FetchConstantType::kVertex}) {
    auto f = valid_linear;
    f.type = bad_type;
    uint32_t d[6]{};
    PackFetch(f, d);
    CHECK(!DescribeGuestTexture(d, &info));
    CHECK(!DecodeGuestTextureMip0(d, phys_mem.data(), phys_mem.size(), &upload, &info));
  }

  // Unsupported format.
  for (auto bad_fmt : {rex::xenos::TextureFormat::k_32_32_32_32_FLOAT,
                       rex::xenos::TextureFormat::k_1, rex::xenos::TextureFormat::k_24_8}) {
    auto f = valid_linear;
    f.format = bad_fmt;
    uint32_t d[6]{};
    PackFetch(f, d);
    CHECK(!DescribeGuestTexture(d, &info));
    CHECK(!DecodeGuestTextureMip0(d, phys_mem.data(), phys_mem.size(), &upload, &info));
  }

  // phys_base beyond phys_mem_size.
  {
    auto f = valid_linear;
    f.base_address = 4u;  // 16384 == phys_mem.size()
    uint32_t d[6]{};
    PackFetch(f, d);
    CHECK(!DecodeGuestTextureMip0(d, phys_mem.data(), phys_mem.size(), &upload, &info));
  }

  // High address bits masked to 512 MB RAM and near top of range (no overflow).
  {
    auto f = valid_linear;
    f.base_address = 0x1FFFFu;  // 512 MB - 4 KB
    uint32_t d[6]{};
    PackFetch(f, d);
    CHECK(!DecodeGuestTextureMip0(d, phys_mem.data(), phys_mem.size(), &upload, &info));
  }

  // Linear phys_base + size > phys_mem_size (1 byte short).
  {
    // Linear 32x16 k_8: guest row stride 256 -> last visible byte at 15*256 + 32 = 3872.
    const size_t needed = 15u * 256u + 32u;
    CHECK(!DecodeGuestTextureMip0(valid_dwords, phys_mem.data(), needed - 1u, &upload, &info));
    CHECK(DecodeGuestTextureMip0(valid_dwords, phys_mem.data(), needed, &upload, &info));
  }

  // Tiled phys_base + size > phys_mem_size (1 byte short).
  {
    auto f = MakeBase2DFetch(rex::xenos::TextureFormat::k_8_8_8_8, 32u, 32u, 1u, true,
                             rex::xenos::Endian::k8in32, 1u);
    uint32_t d[6]{};
    PackFetch(f, d);
    const size_t needed = (1u << 12u) + rex::xenos::GetTiledAddressUpperBound2D(32u, 32u, 32u, 2u);
    CHECK(!DecodeGuestTextureMip0(d, phys_mem.data(), needed - 1u, &upload, &info));
    CHECK(DecodeGuestTextureMip0(d, phys_mem.data(), needed, &upload, &info));
  }

  // Linear pitch narrower than visible width must fail cleanly.
  {
    auto f = MakeBase2DFetch(rex::xenos::TextureFormat::k_8_8_8_8, 256u, 4u, 1u, false,
                             rex::xenos::Endian::k8in32, 0u);
    uint32_t d[6]{};
    PackFetch(f, d);
    CHECK(!DecodeGuestTextureMip0(d, phys_mem.data(), phys_mem.size(), &upload, &info));
  }

  // k16in32 swaps 16-bit halves cleanly without overreading (guards SDK CopySwapBlock bug).
  {
    auto f = MakeBase2DFetch(rex::xenos::TextureFormat::k_8_8_8_8, 4u, 1u, 1u, false,
                             rex::xenos::Endian::k16in32, 0u);
    uint32_t d[6]{};
    PackFetch(f, d);
    uint8_t small_mem[16] = {
        0x01u, 0x02u, 0x03u, 0x04u, 0x11u, 0x12u, 0x13u, 0x14u,
        0x21u, 0x22u, 0x23u, 0x24u, 0x31u, 0x32u, 0x33u, 0x34u,
    };
    CHECK(DecodeGuestTextureMip0(d, small_mem, sizeof(small_mem), &upload, &info));
    CHECK(upload.pixels.size() == 16u);
    CHECK(upload.pixels[0] == 0x03u && upload.pixels[1] == 0x04u &&
          upload.pixels[2] == 0x01u && upload.pixels[3] == 0x02u);
    CHECK(upload.pixels[12] == 0x33u && upload.pixels[13] == 0x34u &&
          upload.pixels[14] == 0x31u && upload.pixels[15] == 0x32u);
  }

  // Mip-only descriptor (mip_min_level > 0, base_address == 0, mip_address != 0) must not decode
  // phys_mem + 0 as mip 0.
  {
    auto f = valid_linear;
    f.mip_min_level = 1u;
    f.mip_max_level = 1u;
    f.base_address = 0u;
    f.mip_address = 2u;
    uint32_t d[6]{};
    PackFetch(f, d);
    CHECK(!DecodeGuestTextureMip0(d, phys_mem.data(), phys_mem.size(), &upload, &info));
  }

  // Base-resident descriptor with mip_min_level > 0 (e.g. D3DSAMP_MAXMIPLEVEL clamp via
  // sub_82758318: base_address != 0, mip_address == 0, mip_max_level == 0) must describe and
  // decode from phys_base cleanly without failing or tripping SDK REX_ASSERT_ALWAYS.
  {
    auto f = valid_linear;
    f.mip_min_level = 1u;
    f.mip_max_level = 0u;
    f.base_address = 1u;
    f.mip_address = 0u;
    uint32_t d[6]{};
    PackFetch(f, d);
    std::vector<uint8_t> mem(4096u + 16u * 256u, 0x5Au);
    DecodedTextureInfo min_info;
    CHECK(DescribeGuestTexture(d, &min_info));
    CHECK(min_info.phys_base == 4096u);
    TextureUploadCmd min_upload;
    CHECK(DecodeGuestTextureMip0(d, mem.data(), mem.size(), &min_upload, &min_info));
    CHECK(min_upload.pixels[0] == 0x5Au);

    // Chained/aliased/zero-base descriptors with mip_min_level > 0 must be rejected.
    const struct {
      uint32_t base_addr;
      uint32_t mip_addr;
      uint32_t mip_max;
    } kBadMipMinCases[] = {
        {1u, 1u, 2u},
        {0u, 0u, 0u},
        {1u, 2u, 0u},
    };
    for (const auto& c : kBadMipMinCases) {
      auto bad = valid_linear;
      bad.mip_min_level = 1u;
      bad.base_address = c.base_addr;
      bad.mip_address = c.mip_addr;
      bad.mip_max_level = c.mip_max;
      uint32_t bd[6]{};
      PackFetch(bad, bd);
      DecodedTextureInfo bad_info;
      TextureUploadCmd bad_upload;
      CHECK(!DescribeGuestTexture(bd, &bad_info));
      CHECK(!DecodeGuestTextureMip0(bd, mem.data(), mem.size(), &bad_upload, &bad_info));
    }
  }

  // Incompatible tiled sub-word endian modes must fail cleanly instead of copying unswapped bytes.
  {
    struct BadTiledEndian {
      rex::xenos::TextureFormat fmt;
      rex::xenos::Endian endian;
    };
    const BadTiledEndian bad_cases[] = {
        {rex::xenos::TextureFormat::k_8, rex::xenos::Endian::k8in16},
        {rex::xenos::TextureFormat::k_8, rex::xenos::Endian::k8in32},
        {rex::xenos::TextureFormat::k_8, rex::xenos::Endian::k16in32},
        {rex::xenos::TextureFormat::k_8_8, rex::xenos::Endian::k8in32},
        {rex::xenos::TextureFormat::k_5_6_5, rex::xenos::Endian::k16in32},
    };
    for (const BadTiledEndian& bc : bad_cases) {
      auto f = MakeBase2DFetch(bc.fmt, 32u, 32u, 1u, true, bc.endian, 0u);
      uint32_t d[6]{};
      PackFetch(f, d);
      CHECK(!DecodeGuestTextureMip0(d, phys_mem.data(), phys_mem.size(), &upload, &info));
    }

    // Compatible tiled endian modes still succeed.
    {
      auto f = MakeBase2DFetch(rex::xenos::TextureFormat::k_8, 32u, 32u, 1u, true,
                               rex::xenos::Endian::kNone, 0u);
      uint32_t d[6]{};
      PackFetch(f, d);
      CHECK(DecodeGuestTextureMip0(d, phys_mem.data(), phys_mem.size(), &upload, &info));
    }
    {
      auto f = MakeBase2DFetch(rex::xenos::TextureFormat::k_5_6_5, 32u, 32u, 1u, true,
                               rex::xenos::Endian::k8in16, 0u);
      uint32_t d[6]{};
      PackFetch(f, d);
      CHECK(DecodeGuestTextureMip0(d, phys_mem.data(), phys_mem.size(), &upload, &info));
    }
  }
}

void TestDecodeHdrAndPackedAndCompressedExtFormats() {
  // k_16_16_16_16_FLOAT linear (8 bytes/texel, k16in32 or k8in16).
  {
    constexpr uint32_t kW = 8u;
    constexpr uint32_t kH = 2u;
    constexpr uint32_t kGuestRowPitch = 256u;
    rex::xenos::TextureFetch f = MakeBase2DFetch(
        rex::xenos::TextureFormat::k_16_16_16_16_FLOAT, kW, kH, 1u, false,
        rex::xenos::Endian::k8in16, 0u);
    uint32_t d[6]{};
    PackFetch(f, d);
    std::vector<uint8_t> mem(static_cast<size_t>(kH) * kGuestRowPitch, 0u);
    const uint16_t vals[4] = {0x3C00u, 0x4000u, 0x3800u, 0xBC00u};  // 1.0, 2.0, 0.5, -1.0
    for (uint32_t c = 0u; c < 4u; ++c) {
      mem[c * 2u + 0u] = static_cast<uint8_t>((vals[c] >> 8u) & 0xFFu);
      mem[c * 2u + 1u] = static_cast<uint8_t>(vals[c] & 0xFFu);
    }
    TextureUploadCmd upload;
    DecodedTextureInfo info;
    CHECK(DecodeGuestTextureMip0(d, mem.data(), mem.size(), &upload, &info));
    CHECK(upload.format == NativeTextureFormat::kR16G16B16A16Float);
    CHECK(upload.dimension == NativeTextureDimension::k2D);
    CHECK(upload.depth_or_layers == 1u);
    CHECK(upload.row_pitch_bytes == kW * 8u);
    CHECK(upload.pixels.size() == static_cast<size_t>(kW) * kH * 8u);
    uint16_t out_vals[4]{};
    std::memcpy(out_vals, upload.pixels.data(), sizeof(out_vals));
    CHECK(out_vals[0] == 0x3C00u && out_vals[1] == 0x4000u && out_vals[2] == 0x3800u &&
          out_vals[3] == 0xBC00u);
  }

  // k_16_16_16_16_FLOAT tiled (8 bytes/texel, k8in16).
  {
    constexpr uint32_t kW = 4u;
    constexpr uint32_t kH = 4u;
    rex::xenos::TextureFetch f = MakeBase2DFetch(
        rex::xenos::TextureFormat::k_16_16_16_16_FLOAT, kW, kH, 1u, true,
        rex::xenos::Endian::k8in16, 0u);
    uint32_t d[6]{};
    PackFetch(f, d);
    const uint32_t ub = rex::xenos::GetTiledAddressUpperBound2D(kW, kH, 32u, 3u);
    std::vector<uint8_t> mem(ub, 0u);
    for (uint32_t y = 0u; y < kH; ++y) {
      for (uint32_t x = 0u; x < kW; ++x) {
        const int32_t off =
            rex::xenos::GetTiledOffset2D(static_cast<int32_t>(x), static_cast<int32_t>(y), 32u, 3u);
        CHECK(off >= 0 && static_cast<uint32_t>(off) + 8u <= ub);
        const uint16_t r = static_cast<uint16_t>(0x3C00u + x);
        const uint16_t g = static_cast<uint16_t>(0x4000u + y);
        uint8_t* p = mem.data() + off;
        p[0] = static_cast<uint8_t>(r >> 8u);
        p[1] = static_cast<uint8_t>(r & 0xFFu);
        p[2] = static_cast<uint8_t>(g >> 8u);
        p[3] = static_cast<uint8_t>(g & 0xFFu);
      }
    }
    TextureUploadCmd upload;
    CHECK(DecodeGuestTextureMip0(d, mem.data(), mem.size(), &upload));
    CHECK(upload.format == NativeTextureFormat::kR16G16B16A16Float);
    uint16_t px[4]{};
    std::memcpy(px, upload.pixels.data() + (static_cast<size_t>(2u) * kW + 3u) * 8u, sizeof(px));
    CHECK(px[0] == 0x3C03u && px[1] == 0x4002u);
  }

  // k_32_FLOAT linear (k8in32).
  {
    constexpr uint32_t kW = 4u;
    constexpr uint32_t kH = 2u;
    constexpr uint32_t kGuestRowPitch = 256u;
    rex::xenos::TextureFetch f = MakeBase2DFetch(
        rex::xenos::TextureFormat::k_32_FLOAT, kW, kH, 1u, false, rex::xenos::Endian::k8in32, 0u);
    uint32_t d[6]{};
    PackFetch(f, d);
    std::vector<uint8_t> mem(static_cast<size_t>(kH) * kGuestRowPitch, 0u);
    const uint32_t expected_bits = 0x3FC00000u;  // 1.5f
    mem[0] = static_cast<uint8_t>((expected_bits >> 24u) & 0xFFu);
    mem[1] = static_cast<uint8_t>((expected_bits >> 16u) & 0xFFu);
    mem[2] = static_cast<uint8_t>((expected_bits >> 8u) & 0xFFu);
    mem[3] = static_cast<uint8_t>(expected_bits & 0xFFu);
    TextureUploadCmd upload;
    CHECK(DecodeGuestTextureMip0(d, mem.data(), mem.size(), &upload));
    CHECK(upload.format == NativeTextureFormat::kR32Float);
    CHECK(upload.row_pitch_bytes == kW * 4u);
    uint32_t got_bits = 0u;
    std::memcpy(&got_bits, upload.pixels.data(), sizeof(got_bits));
    CHECK(got_bits == expected_bits);
  }

  // k_2_10_10_10 linear (k8in32) -> kR10G10B10A2Unorm.
  {
    rex::xenos::TextureFetch f = MakeBase2DFetch(
        rex::xenos::TextureFormat::k_2_10_10_10, 4u, 1u, 1u, false, rex::xenos::Endian::k8in32, 0u);
    uint32_t d[6]{};
    PackFetch(f, d);
    const uint32_t word = (0x3FFu << 0u) | (0x200u << 10u) | (0x100u << 20u) | (3u << 30u);
    std::vector<uint8_t> mem(256u, 0u);
    mem[0] = static_cast<uint8_t>((word >> 24u) & 0xFFu);
    mem[1] = static_cast<uint8_t>((word >> 16u) & 0xFFu);
    mem[2] = static_cast<uint8_t>((word >> 8u) & 0xFFu);
    mem[3] = static_cast<uint8_t>(word & 0xFFu);
    TextureUploadCmd upload;
    CHECK(DecodeGuestTextureMip0(d, mem.data(), mem.size(), &upload));
    CHECK(upload.format == NativeTextureFormat::kR10G10B10A2Unorm);
    uint32_t got = 0u;
    std::memcpy(&got, upload.pixels.data(), sizeof(got));
    CHECK(got == word);
  }

  // k_16_FLOAT, k_16_16_FLOAT, k_16_16, k_16_16_16_16, k_8_8_8_8_GAMMA_EDRAM mappings.
  {
    const struct {
      rex::xenos::TextureFormat guest;
      NativeTextureFormat native;
      uint32_t bpp;
    } cases[] = {
        {rex::xenos::TextureFormat::k_16_FLOAT, NativeTextureFormat::kR16Float, 2u},
        {rex::xenos::TextureFormat::k_16_16_FLOAT, NativeTextureFormat::kR16G16Float, 4u},
        {rex::xenos::TextureFormat::k_16_16, NativeTextureFormat::kR16G16Unorm, 4u},
        {rex::xenos::TextureFormat::k_16_16_16_16, NativeTextureFormat::kR16G16B16A16Unorm, 8u},
        {rex::xenos::TextureFormat::k_8_8_8_8_GAMMA_EDRAM, NativeTextureFormat::kR8G8B8A8Unorm, 4u},
    };
    for (const auto& c : cases) {
      rex::xenos::TextureFetch f =
          MakeBase2DFetch(c.guest, 8u, 8u, 1u, false, rex::xenos::Endian::kNone, 0u);
      uint32_t d[6]{};
      PackFetch(f, d);
      DecodedTextureInfo info;
      CHECK(DescribeGuestTexture(d, &info));
      CHECK(info.format == c.native);
      CHECK(info.row_pitch_bytes == 8u * c.bpp);
    }
  }

  // k_CTX1 -> kR8G8Unorm (4x4 block with endpoints g0=0, r0=255, g1=128, r1=0, selector=0/1).
  // Also verifies k16in32 does not trigger SDK CopySwapBlock overflow.
  {
    rex::xenos::TextureFetch f = MakeBase2DFetch(
        rex::xenos::TextureFormat::k_CTX1, 4u, 4u, 1u, false, rex::xenos::Endian::k8in16, 0u);
    uint32_t d[6]{};
    PackFetch(f, d);
    // Logical host CTX1 bytes: {g0=0x20, r0=0xF0, g1=0x80, r1=0x30, xx=0x00000004 (texel 0->0, texel 1->1)}.
    // Under k8in16 each 16-bit halfword is byte-swapped in guest RAM.
    const uint8_t logical[8] = {0x20u, 0xF0u, 0x80u, 0x30u, 0x04u, 0x00u, 0x00u, 0x00u};
    std::vector<uint8_t> mem(256u, 0u);
    for (size_t i = 0u; i < 8u; ++i) {
      mem[i] = logical[i ^ 1u];
    }
    TextureUploadCmd upload;
    CHECK(DecodeGuestTextureMip0(d, mem.data(), mem.size(), &upload));
    CHECK(upload.format == NativeTextureFormat::kR8G8Unorm);
    CHECK(upload.row_pitch_bytes == 8u);
    CHECK(upload.pixels.size() == 32u);
    CHECK(upload.pixels[0] == 0xF0u && upload.pixels[1] == 0x20u);  // texel 0: (r0, g0)
    CHECK(upload.pixels[2] == 0x30u && upload.pixels[3] == 0x80u);  // texel 1: (r1, g1)

    // Safe under k16in32 too (guards SDK CopySwapBlock bug).
    f.endianness = rex::xenos::Endian::k16in32;
    PackFetch(f, d);
    CHECK(DecodeGuestTextureMip0(d, mem.data(), mem.size(), &upload));
  }

  // k_DXT3A -> kR8Unorm (expand 4-bit alpha a -> (a << 4) | a).
  {
    rex::xenos::TextureFetch f = MakeBase2DFetch(
        rex::xenos::TextureFormat::k_DXT3A, 4u, 4u, 1u, false, rex::xenos::Endian::k8in16, 0u);
    uint32_t d[6]{};
    PackFetch(f, d);
    // Row 0 logical LE word = 0xF840 (texels: 0, 4, 8, 15). Under k8in16: bytes [0xF8, 0x40].
    std::vector<uint8_t> mem(256u, 0u);
    mem[0] = 0xF8u;
    mem[1] = 0x40u;
    TextureUploadCmd upload;
    CHECK(DecodeGuestTextureMip0(d, mem.data(), mem.size(), &upload));
    CHECK(upload.format == NativeTextureFormat::kR8Unorm);
    CHECK(upload.row_pitch_bytes == 4u);
    CHECK(upload.pixels.size() == 16u);
    CHECK(upload.pixels[0] == 0x00u);
    CHECK(upload.pixels[1] == 0x44u);
    CHECK(upload.pixels[2] == 0x88u);
    CHECK(upload.pixels[3] == 0xFFu);
  }
}

void TestDecodeCubeAnd3D() {
  // Cube texture: 6 faces stacked contiguously with depth_or_layers == 6.
  {
    constexpr uint32_t kW = 4u;
    constexpr uint32_t kH = 4u;
    constexpr uint32_t kGuestRowPitch = 256u;
    constexpr uint32_t kFaceStride = 256u * 32u;  // 8192 bytes (4KB aligned)
    rex::xenos::TextureFetch f = MakeBase2DFetch(
        rex::xenos::TextureFormat::k_8_8_8_8, kW, kH, 1u, false, rex::xenos::Endian::kNone, 0u);
    f.dimension = rex::xenos::DataDimension::kCube;
    f.size_2d.stack_depth = 5u;
    uint32_t d[6]{};
    PackFetch(f, d);

    std::vector<uint8_t> mem(6u * kFaceStride, 0u);
    for (uint32_t face = 0u; face < 6u; ++face) {
      uint8_t* dst = mem.data() + static_cast<size_t>(face) * kFaceStride;
      dst[0] = static_cast<uint8_t>(0x10u + face);
      dst[1] = 0x22u;
      dst[2] = 0x33u;
      dst[3] = 0xFFu;
      // Also write last pixel (3,3) of face 5 to verify full extent.
      uint8_t* last = dst + 3u * kGuestRowPitch + 3u * 4u;
      last[0] = static_cast<uint8_t>(0xA0u + face);
      last[3] = 0xFFu;
    }

    TextureUploadCmd upload;
    DecodedTextureInfo info;
    CHECK(DecodeGuestTextureMip0(d, mem.data(), mem.size(), &upload, &info));
    CHECK(upload.dimension == NativeTextureDimension::kCube);
    CHECK(upload.depth_or_layers == 6u);
    CHECK(upload.slice_pitch_bytes == kW * kH * 4u);
    CHECK(upload.pixels.size() == 6u * kW * kH * 4u);
    CHECK(info.dimension == NativeTextureDimension::kCube);
    CHECK(info.depth_or_layers == 6u);
    for (uint32_t face = 0u; face < 6u; ++face) {
      const uint8_t* px = upload.pixels.data() + static_cast<size_t>(face) * upload.slice_pitch_bytes;
      CHECK(px[0] == static_cast<uint8_t>(0x10u + face) && px[1] == 0x22u && px[2] == 0x33u &&
            px[3] == 0xFFu);
      const uint8_t* last = px + (3u * kW + 3u) * 4u;
      CHECK(last[0] == static_cast<uint8_t>(0xA0u + face) && last[3] == 0xFFu);
    }

    // Reject stack_depth != 5.
    f.size_2d.stack_depth = 4u;
    PackFetch(f, d);
    CHECK(!DescribeGuestTexture(d, &info));
    CHECK(!DecodeGuestTextureMip0(d, mem.data(), mem.size(), &upload, &info));
  }

  // 3D untiled 4x4x4 texture (11-bit width/height, 10-bit depth).
  {
    constexpr uint32_t kW = 4u;
    constexpr uint32_t kH = 4u;
    constexpr uint32_t kD = 4u;
    constexpr uint32_t kGuestRowPitch = 256u;
    constexpr uint32_t kZStride = 256u * 32u;
    rex::xenos::TextureFetch f{};
    f.type = rex::xenos::FetchConstantType::kTexture;
    f.dimension = rex::xenos::DataDimension::k3D;
    f.format = rex::xenos::TextureFormat::k_8_8_8_8;
    f.tiled = 0u;
    f.endianness = rex::xenos::Endian::kNone;
    f.pitch = 1u;
    f.base_address = 0u;
    f.size_3d.width = kW - 1u;
    f.size_3d.height = kH - 1u;
    f.size_3d.depth = kD - 1u;
    f.swizzle = REXGPU_SWIZZLE(R, G, B, A);
    uint32_t d[6]{};
    PackFetch(f, d);

    std::vector<uint8_t> mem(static_cast<size_t>(kD) * kZStride, 0u);
    for (uint32_t z = 0u; z < kD; ++z) {
      for (uint32_t y = 0u; y < kH; ++y) {
        for (uint32_t x = 0u; x < kW; ++x) {
          uint8_t* p = mem.data() + static_cast<size_t>(z) * kZStride +
                       static_cast<size_t>(y) * kGuestRowPitch + x * 4u;
          p[0] = static_cast<uint8_t>(x * 40u);
          p[1] = static_cast<uint8_t>(y * 40u);
          p[2] = static_cast<uint8_t>(z * 40u);
          p[3] = 0xFFu;
        }
      }
    }

    TextureUploadCmd upload;
    DecodedTextureInfo info;
    CHECK(DecodeGuestTextureMip0(d, mem.data(), mem.size(), &upload, &info));
    CHECK(upload.dimension == NativeTextureDimension::k3D);
    CHECK(upload.width == kW && upload.height == kH && upload.depth_or_layers == kD);
    CHECK(upload.slice_pitch_bytes == kW * kH * 4u);
    CHECK(upload.pixels.size() == kW * kH * kD * 4u);
    CHECK(info.dimension == NativeTextureDimension::k3D);
    CHECK(info.depth_or_layers == kD);
    for (uint32_t z = 0u; z < kD; ++z) {
      for (uint32_t y = 0u; y < kH; ++y) {
        for (uint32_t x = 0u; x < kW; ++x) {
          const uint8_t* p = upload.pixels.data() +
                             static_cast<size_t>(z) * upload.slice_pitch_bytes +
                             (static_cast<size_t>(y) * kW + x) * 4u;
          CHECK(p[0] == static_cast<uint8_t>(x * 40u) && p[1] == static_cast<uint8_t>(y * 40u) &&
                p[2] == static_cast<uint8_t>(z * 40u) && p[3] == 0xFFu);
        }
      }
    }

    // Reject oversized 3D axis (> 256).
    f.size_3d.width = 256u;  // 257 > 256
    PackFetch(f, d);
    CHECK(!DescribeGuestTexture(d, &info));
  }

  // 3D tiled 4x4x4 texture (k8in32).
  {
    constexpr uint32_t kW = 4u;
    constexpr uint32_t kH = 4u;
    constexpr uint32_t kD = 4u;
    rex::xenos::TextureFetch f{};
    f.type = rex::xenos::FetchConstantType::kTexture;
    f.dimension = rex::xenos::DataDimension::k3D;
    f.format = rex::xenos::TextureFormat::k_8_8_8_8;
    f.tiled = 1u;
    f.endianness = rex::xenos::Endian::k8in32;
    f.pitch = 1u;
    f.base_address = 0u;
    f.size_3d.width = kW - 1u;
    f.size_3d.height = kH - 1u;
    f.size_3d.depth = kD - 1u;
    f.swizzle = REXGPU_SWIZZLE(R, G, B, A);
    uint32_t d[6]{};
    PackFetch(f, d);

    const uint32_t ub = rex::xenos::GetTiledAddressUpperBound3D(kW, kH, kD, 32u, 32u, 2u);
    std::vector<uint8_t> mem(ub, 0u);
    for (uint32_t z = 0u; z < kD; ++z) {
      for (uint32_t y = 0u; y < kH; ++y) {
        for (uint32_t x = 0u; x < kW; ++x) {
          const int32_t off = rex::xenos::GetTiledOffset3D(
              static_cast<int32_t>(x), static_cast<int32_t>(y), static_cast<int32_t>(z), 32u, 32u,
              2u);
          CHECK(off >= 0 && static_cast<uint32_t>(off) + 4u <= ub);
          uint8_t* p = mem.data() + off;
          // BE word [A, B, G, R] -> k8in32 host [R, G, B, A].
          p[0] = 0xFFu;
          p[1] = static_cast<uint8_t>(z * 50u + 5u);
          p[2] = static_cast<uint8_t>(y * 50u + 3u);
          p[3] = static_cast<uint8_t>(x * 50u + 1u);
        }
      }
    }

    TextureUploadCmd upload;
    CHECK(DecodeGuestTextureMip0(d, mem.data(), mem.size(), &upload));
    CHECK(upload.dimension == NativeTextureDimension::k3D);
    CHECK(upload.depth_or_layers == kD);
    for (uint32_t z = 0u; z < kD; ++z) {
      for (uint32_t y = 0u; y < kH; ++y) {
        for (uint32_t x = 0u; x < kW; ++x) {
          const uint8_t* p = upload.pixels.data() +
                             static_cast<size_t>(z) * upload.slice_pitch_bytes +
                             (static_cast<size_t>(y) * kW + x) * 4u;
          CHECK(p[0] == static_cast<uint8_t>(x * 50u + 1u) &&
                p[1] == static_cast<uint8_t>(y * 50u + 3u) &&
                p[2] == static_cast<uint8_t>(z * 50u + 5u) && p[3] == 0xFFu);
        }
      }
    }
  }

  // Mipmapped 3D texture with mip_min_level == 0 and mip_max_level > 0 decodes mip 0 cleanly.
  {
    rex::xenos::TextureFetch f{};
    f.type = rex::xenos::FetchConstantType::kTexture;
    f.dimension = rex::xenos::DataDimension::k3D;
    f.format = rex::xenos::TextureFormat::k_8_8_8_8;
    f.tiled = 0u;
    f.endianness = rex::xenos::Endian::kNone;
    f.pitch = 1u;
    f.base_address = 1u;
    f.mip_address = 16u;
    f.mip_min_level = 0u;
    f.mip_max_level = 2u;
    f.size_3d.width = 3u;
    f.size_3d.height = 3u;
    f.size_3d.depth = 3u;
    f.swizzle = REXGPU_SWIZZLE(R, G, B, A);
    uint32_t d[6]{};
    PackFetch(f, d);
    std::vector<uint8_t> mem(4096u + 4u * 256u * 32u, 0xABu);
    TextureUploadCmd upload;
    CHECK(DecodeGuestTextureMip0(d, mem.data(), mem.size(), &upload));
    CHECK(upload.pixels[0] == 0xABu);
  }

  // Linear k3D with depth == 1 (size_3d.depth == 0) must not divide by zero.
  {
    constexpr uint32_t kW = 4u;
    constexpr uint32_t kH = 4u;
    constexpr uint32_t kD = 1u;
    constexpr uint32_t kGuestRowPitch = 256u;
    constexpr size_t kNeeded = static_cast<size_t>(kH - 1u) * kGuestRowPitch + kW * 4u;
    rex::xenos::TextureFetch f{};
    f.type = rex::xenos::FetchConstantType::kTexture;
    f.dimension = rex::xenos::DataDimension::k3D;
    f.format = rex::xenos::TextureFormat::k_8_8_8_8;
    f.tiled = 0u;
    f.endianness = rex::xenos::Endian::kNone;
    f.pitch = 1u;
    f.base_address = 0u;
    f.size_3d.width = kW - 1u;
    f.size_3d.height = kH - 1u;
    f.size_3d.depth = 0u;
    f.swizzle = REXGPU_SWIZZLE(R, G, B, A);
    uint32_t d[6]{};
    PackFetch(f, d);

    std::vector<uint8_t> mem(kNeeded, 0u);
    for (uint32_t y = 0u; y < kH; ++y) {
      for (uint32_t x = 0u; x < kW; ++x) {
        uint8_t* p = mem.data() + static_cast<size_t>(y) * kGuestRowPitch + x * 4u;
        p[0] = static_cast<uint8_t>(x * 31u + 7u);
        p[1] = static_cast<uint8_t>(y * 47u + 11u);
        p[2] = static_cast<uint8_t>(x ^ y);
        p[3] = 0xFEu;
      }
    }

    DecodedTextureInfo info;
    CHECK(DescribeGuestTexture(d, &info));
    CHECK(info.dimension == NativeTextureDimension::k3D);
    CHECK(info.width == kW && info.height == kH && info.depth_or_layers == kD);
    CHECK(info.row_pitch_bytes == kW * 4u);

    TextureUploadCmd upload;
    CHECK(DecodeGuestTextureMip0(d, mem.data(), mem.size(), &upload, &info));
    CHECK(upload.dimension == NativeTextureDimension::k3D);
    CHECK(upload.width == kW && upload.height == kH && upload.depth_or_layers == kD);
    CHECK(upload.slice_pitch_bytes == kW * kH * 4u);
    CHECK(upload.pixels.size() == kW * kH * 4u);
    for (uint32_t y = 0u; y < kH; ++y) {
      for (uint32_t x = 0u; x < kW; ++x) {
        const uint8_t* p = upload.pixels.data() + (static_cast<size_t>(y) * kW + x) * 4u;
        CHECK(p[0] == static_cast<uint8_t>(x * 31u + 7u) &&
              p[1] == static_cast<uint8_t>(y * 47u + 11u) &&
              p[2] == static_cast<uint8_t>(x ^ y) && p[3] == 0xFEu);
      }
    }
    CHECK(!DecodeGuestTextureMip0(d, mem.data(), mem.size() - 1u, &upload, &info));
  }
}

void TestSignedSnormFormatsAndKeys() {
  struct Case {
    rex::xenos::TextureFormat guest;
    NativeTextureFormat unorm;
    NativeTextureFormat snorm;
  };
  const Case cases[] = {
      {rex::xenos::TextureFormat::k_8, NativeTextureFormat::kR8Unorm, NativeTextureFormat::kR8Snorm},
      {rex::xenos::TextureFormat::k_8_8, NativeTextureFormat::kR8G8Unorm,
       NativeTextureFormat::kR8G8Snorm},
      {rex::xenos::TextureFormat::k_8_8_8_8, NativeTextureFormat::kR8G8B8A8Unorm,
       NativeTextureFormat::kR8G8B8A8Snorm},
      {rex::xenos::TextureFormat::k_16_16, NativeTextureFormat::kR16G16Unorm,
       NativeTextureFormat::kR16G16Snorm},
      {rex::xenos::TextureFormat::k_16_16_16_16, NativeTextureFormat::kR16G16B16A16Unorm,
       NativeTextureFormat::kR16G16B16A16Snorm},
      {rex::xenos::TextureFormat::k_CTX1, NativeTextureFormat::kR8G8Unorm,
       NativeTextureFormat::kR8G8Snorm},
  };
  for (const Case& c : cases) {
    rex::xenos::TextureFetch f =
        MakeBase2DFetch(c.guest, 4u, 4u, 1u, false, rex::xenos::Endian::kNone, 0u);
    uint32_t d[6]{};
    PackFetch(f, d);
    DecodedTextureInfo u_info;
    CHECK(DescribeGuestTexture(d, &u_info));
    CHECK(u_info.format == c.unorm);

    f.sign_x = rex::xenos::TextureSign::kSigned;
    f.sign_y = rex::xenos::TextureSign::kSigned;
    f.sign_z = rex::xenos::TextureSign::kSigned;
    f.sign_w = rex::xenos::TextureSign::kSigned;
    PackFetch(f, d);
    DecodedTextureInfo s_info;
    CHECK(DescribeGuestTexture(d, &s_info));
    CHECK(s_info.format == c.snorm);
    CHECK(s_info.key != u_info.key);
  }

  // Mixed-channel signedness on k_8_8_8_8 promotes to kR16G16B16A16Float with distinct key.
  {
    rex::xenos::TextureFetch f = MakeBase2DFetch(
        rex::xenos::TextureFormat::k_8_8_8_8, 4u, 4u, 1u, false, rex::xenos::Endian::kNone, 0u);
    uint32_t d[6]{};
    PackFetch(f, d);
    DecodedTextureInfo u_info;
    CHECK(DescribeGuestTexture(d, &u_info));

    f.sign_x = rex::xenos::TextureSign::kSigned;
    f.sign_y = rex::xenos::TextureSign::kSigned;
    f.sign_z = rex::xenos::TextureSign::kSigned;
    f.sign_w = rex::xenos::TextureSign::kUnsigned;
    PackFetch(f, d);
    DecodedTextureInfo m_info;
    CHECK(DescribeGuestTexture(d, &m_info));
    CHECK(m_info.format == NativeTextureFormat::kR16G16B16A16Float);
    CHECK(m_info.decoded_signed_mask == 0x0Fu);
    CHECK(m_info.row_pitch_bytes == 4u * 8u);
    CHECK(m_info.key != u_info.key);
  }

  // DecodeGuestTextureMip0 preserves raw two's-complement bytes for k_8_8 SNORM.
  {
    rex::xenos::TextureFetch f = MakeBase2DFetch(
        rex::xenos::TextureFormat::k_8_8, 4u, 2u, 1u, false, rex::xenos::Endian::kNone, 0u);
    f.sign_x = rex::xenos::TextureSign::kSigned;
    f.sign_y = rex::xenos::TextureSign::kSigned;
    uint32_t d[6]{};
    PackFetch(f, d);
    std::vector<uint8_t> mem(2u * 256u, 0u);
    mem[0] = 0x80u;  // -128
    mem[1] = 0x7Fu;  // +127
    TextureUploadCmd upload;
    DecodedTextureInfo info;
    CHECK(DecodeGuestTextureMip0(d, mem.data(), mem.size(), &upload, &info));
    CHECK(upload.format == NativeTextureFormat::kR8G8Snorm);
    CHECK(upload.pixels[0] == 0x80u && upload.pixels[1] == 0x7Fu);
  }
}

float HalfBitsToFloat(uint16_t h) {
  const uint32_t sign = (static_cast<uint32_t>(h) & 0x8000u) << 16u;
  uint32_t exp = (static_cast<uint32_t>(h) >> 10u) & 0x1Fu;
  uint32_t mant = static_cast<uint32_t>(h) & 0x03FFu;
  uint32_t fbits = 0u;
  if (exp == 0u) {
    if (mant != 0u) {
      exp = 127u - 14u;
      while ((mant & 0x0400u) == 0u) {
        mant <<= 1u;
        --exp;
      }
      mant &= 0x03FFu;
      fbits = sign | (exp << 23u) | (mant << 13u);
    } else {
      fbits = sign;
    }
  } else if (exp == 31u) {
    fbits = sign | 0x7F800000u | (mant << 13u);
  } else {
    fbits = sign | ((exp + (127u - 15u)) << 23u) | (mant << 13u);
  }
  float out = 0.0f;
  std::memcpy(&out, &fbits, sizeof(out));
  return out;
}

bool NearHalf(uint16_t h, float expected, float tol = 1e-3f) {
  return std::fabs(HalfBitsToFloat(h) - expected) <= tol;
}

void PackBc4Indices(uint8_t blk[8], const uint8_t idx[16]) {
  uint64_t bits = 0u;
  for (uint32_t i = 0u; i < 16u; ++i) {
    bits |= static_cast<uint64_t>(idx[i] & 0x07u) << (i * 3u);
  }
  for (uint32_t i = 0u; i < 6u; ++i) {
    blk[2u + i] = static_cast<uint8_t>((bits >> (i * 8u)) & 0xFFu);
  }
}

void TestSignedCtx1OppositeSignInterpolation() {
  rex::xenos::TextureFetch f = MakeBase2DFetch(
      rex::xenos::TextureFormat::k_CTX1, 4u, 4u, 1u, false, rex::xenos::Endian::kNone, 0u);
  f.sign_x = rex::xenos::TextureSign::kSigned;
  f.sign_y = rex::xenos::TextureSign::kSigned;
  uint32_t d[6]{};
  PackFetch(f, d);

  // {g0=-6 (0xFA), r0=-2 (0xFE), g1=+6 (0x06), r1=+2 (0x02), xx: indices 0,1,2,3}
  std::vector<uint8_t> mem(256u, 0u);
  mem[0] = 0xFAu;
  mem[1] = 0xFEu;
  mem[2] = 0x06u;
  mem[3] = 0x02u;
  mem[4] = 0xE4u;

  TextureUploadCmd upload;
  DecodedTextureInfo info;
  CHECK(DecodeGuestTextureMip0(d, mem.data(), mem.size(), &upload, &info));
  CHECK(info.format == NativeTextureFormat::kR8G8Snorm);
  CHECK(info.format_swizzle[0] == 0u && info.format_swizzle[1] == 1u &&
        info.format_swizzle[2] == 1u && info.format_swizzle[3] == 1u);
  CHECK(info.decoded_signed_mask == 0x0Fu);
  CHECK(upload.row_pitch_bytes == 8u);
  CHECK(upload.pixels.size() == 32u);

  const auto* px = reinterpret_cast<const int8_t*>(upload.pixels.data());
  CHECK(px[0] == -2 && px[1] == -6);  // idx 0
  CHECK(px[2] == 2 && px[3] == 6);    // idx 1
  CHECK(px[4] == -1 && px[5] == -2);  // idx 2 (NOT unsigned -86)
  CHECK(px[6] == 1 && px[7] == 2);    // idx 3 (NOT unsigned +86)

  // Mixed-sign k_CTX1 (Signed, Unsigned) promotes to kR16G16Float.
  f.sign_y = rex::xenos::TextureSign::kUnsigned;
  PackFetch(f, d);
  TextureUploadCmd m_upload;
  DecodedTextureInfo m_info;
  CHECK(DecodeGuestTextureMip0(d, mem.data(), mem.size(), &m_upload, &m_info));
  CHECK(m_info.format == NativeTextureFormat::kR16G16Float);
  CHECK(m_info.format_swizzle[0] == 0u && m_info.format_swizzle[1] == 1u &&
        m_info.format_swizzle[2] == 1u && m_info.format_swizzle[3] == 1u);
  CHECK(m_info.decoded_signed_mask == 0x0Fu);
  CHECK(m_upload.row_pitch_bytes == 16u);
  uint16_t rg[2]{};
  std::memcpy(rg, m_upload.pixels.data() + 8u, sizeof(rg));  // idx 2
  CHECK(NearHalf(rg[0], -1.0f / 127.0f));
  CHECK(NearHalf(rg[1], 168.0f / 255.0f, 2e-3f));  // (2*250 + 6)/3 = 168
}

void TestSignedDxnAndDxt5aCpuDecode() {
  const uint8_t seq_idx[16] = {0u, 1u, 2u, 3u, 4u, 5u, 6u, 7u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u};
  const int8_t exp_8level[8] = {4, -4, 3, 2, 1, -1, -2, -3};
  const int8_t exp_6level[8] = {-4, 4, -2, -1, 1, 2, -127, 127};

  // Unsigned k_DXT5A remains hardware kBc4RUnorm.
  {
    rex::xenos::TextureFetch f = MakeBase2DFetch(
        rex::xenos::TextureFormat::k_DXT5A, 4u, 4u, 1u, false, rex::xenos::Endian::kNone, 0u);
    uint32_t d[6]{};
    PackFetch(f, d);
    DecodedTextureInfo info;
    CHECK(DescribeGuestTexture(d, &info));
    CHECK(info.format == NativeTextureFormat::kBc4RUnorm);
    CHECK(info.format_swizzle[0] == 0u && info.format_swizzle[1] == 0u &&
          info.format_swizzle[2] == 0u && info.format_swizzle[3] == 0u);
    CHECK(info.decoded_signed_mask == 0u);
    CHECK(info.row_pitch_bytes == 8u);
  }

  // Signed k_DXT5A 8-level (+4, -4) and 6-level (-4, +4).
  for (int mode = 0; mode < 2; ++mode) {
    rex::xenos::TextureFetch f = MakeBase2DFetch(
        rex::xenos::TextureFormat::k_DXT5A, 4u, 4u, 1u, false, rex::xenos::Endian::kNone, 0u);
    f.sign_x = rex::xenos::TextureSign::kSigned;
    uint32_t d[6]{};
    PackFetch(f, d);
    std::vector<uint8_t> mem(256u, 0u);
    mem[0] = (mode == 0) ? 0x04u : 0xFCu;
    mem[1] = (mode == 0) ? 0xFCu : 0x04u;
    PackBc4Indices(mem.data(), seq_idx);

    TextureUploadCmd upload;
    DecodedTextureInfo info;
    CHECK(DecodeGuestTextureMip0(d, mem.data(), mem.size(), &upload, &info));
    CHECK(info.format == NativeTextureFormat::kR8Snorm);
    CHECK(info.format_swizzle[0] == 0u && info.format_swizzle[1] == 0u &&
          info.format_swizzle[2] == 0u && info.format_swizzle[3] == 0u);
    CHECK(info.decoded_signed_mask == 0x0Fu);
    CHECK(upload.row_pitch_bytes == 4u);
    CHECK(upload.pixels.size() == 16u);
    const auto* px = reinterpret_cast<const int8_t*>(upload.pixels.data());
    const int8_t* expected = (mode == 0) ? exp_8level : exp_6level;
    for (uint32_t i = 0u; i < 8u; ++i) {
      CHECK(px[i] == expected[i]);
    }
  }

  // Unsigned k_DXN remains hardware kBc5RgUnorm.
  {
    rex::xenos::TextureFetch f = MakeBase2DFetch(
        rex::xenos::TextureFormat::k_DXN, 4u, 4u, 1u, false, rex::xenos::Endian::kNone, 0u);
    uint32_t d[6]{};
    PackFetch(f, d);
    DecodedTextureInfo info;
    CHECK(DescribeGuestTexture(d, &info));
    CHECK(info.format == NativeTextureFormat::kBc5RgUnorm);
    CHECK(info.format_swizzle[0] == 0u && info.format_swizzle[1] == 1u &&
          info.format_swizzle[2] == 1u && info.format_swizzle[3] == 1u);
    CHECK(info.decoded_signed_mask == 0u);
    CHECK(info.row_pitch_bytes == 16u);
  }

  // Signed k_DXN: R = 8-level (+4, -4), G = 6-level (-4, +4).
  {
    rex::xenos::TextureFetch f = MakeBase2DFetch(
        rex::xenos::TextureFormat::k_DXN, 4u, 4u, 1u, false, rex::xenos::Endian::kNone, 0u);
    f.sign_x = rex::xenos::TextureSign::kSigned;
    f.sign_y = rex::xenos::TextureSign::kSigned;
    uint32_t d[6]{};
    PackFetch(f, d);
    std::vector<uint8_t> mem(256u, 0u);
    mem[0] = 0x04u;
    mem[1] = 0xFCu;
    PackBc4Indices(mem.data(), seq_idx);
    mem[8] = 0xFCu;
    mem[9] = 0x04u;
    PackBc4Indices(mem.data() + 8u, seq_idx);

    TextureUploadCmd upload;
    DecodedTextureInfo info;
    CHECK(DecodeGuestTextureMip0(d, mem.data(), mem.size(), &upload, &info));
    CHECK(info.format == NativeTextureFormat::kR8G8Snorm);
    CHECK(info.format_swizzle[0] == 0u && info.format_swizzle[1] == 1u &&
          info.format_swizzle[2] == 1u && info.format_swizzle[3] == 1u);
    CHECK(info.decoded_signed_mask == 0x0Fu);
    CHECK(upload.row_pitch_bytes == 8u);
    CHECK(upload.pixels.size() == 32u);
    const auto* px = reinterpret_cast<const int8_t*>(upload.pixels.data());
    for (uint32_t i = 0u; i < 8u; ++i) {
      CHECK(px[i * 2u + 0u] == exp_8level[i]);
      CHECK(px[i * 2u + 1u] == exp_6level[i]);
    }

    // Mixed-sign k_DXN (Signed, Unsigned) promotes to kR16G16Float.
    // G bytes (0xFC, 0x04) are unsigned 252 > 4 (8-level mode): idx 6 -> 75/255, idx 7 -> 39/255.
    f.sign_y = rex::xenos::TextureSign::kUnsigned;
    PackFetch(f, d);
    TextureUploadCmd m_upload;
    DecodedTextureInfo m_info;
    CHECK(DecodeGuestTextureMip0(d, mem.data(), mem.size(), &m_upload, &m_info));
    CHECK(m_info.format == NativeTextureFormat::kR16G16Float);
    CHECK(m_info.decoded_signed_mask == 0x0Fu);
    CHECK(m_upload.row_pitch_bytes == 16u);
    uint16_t rg[2]{};
    std::memcpy(rg, m_upload.pixels.data() + 6u * 4u, sizeof(rg));  // idx 6
    CHECK(NearHalf(rg[0], -2.0f / 127.0f));
    CHECK(NearHalf(rg[1], 75.0f / 255.0f));
    std::memcpy(rg, m_upload.pixels.data() + 7u * 4u, sizeof(rg));  // idx 7
    CHECK(NearHalf(rg[0], -3.0f / 127.0f));
    CHECK(NearHalf(rg[1], 39.0f / 255.0f));

    // Also test unsigned 6-level mode (e0 <= e1) on G channel: idx 6 -> 0.0, idx 7 -> 1.0.
    mem[8] = 0x10u;
    mem[9] = 0xF0u;
    CHECK(DecodeGuestTextureMip0(d, mem.data(), mem.size(), &m_upload, &m_info));
    std::memcpy(rg, m_upload.pixels.data() + 6u * 4u, sizeof(rg));
    CHECK(NearHalf(rg[1], 0.0f));
    std::memcpy(rg, m_upload.pixels.data() + 7u * 4u, sizeof(rg));
    CHECK(NearHalf(rg[1], 1.0f));
  }
}

void TestMixedSignFormatsPromoteToFloat16() {
  // k_8_8_8_8 (Signed, Signed, Unsigned, Unsigned) -> kR16G16B16A16Float.
  {
    rex::xenos::TextureFetch f = MakeBase2DFetch(
        rex::xenos::TextureFormat::k_8_8_8_8, 4u, 1u, 1u, false, rex::xenos::Endian::kNone, 0u);
    f.sign_x = rex::xenos::TextureSign::kSigned;
    f.sign_y = rex::xenos::TextureSign::kSigned;
    f.sign_z = rex::xenos::TextureSign::kUnsigned;
    f.sign_w = rex::xenos::TextureSign::kUnsigned;
    uint32_t d[6]{};
    PackFetch(f, d);
    std::vector<uint8_t> mem(256u, 0u);
    mem[0] = 0x80u;  // -128 -> -1.0f
    mem[1] = 0x7Fu;  // +127 -> +1.0f
    mem[2] = 0x00u;  // 0 -> 0.0f
    mem[3] = 0xFFu;  // 255 -> 1.0f
    mem[4] = 0xC0u;  // -64 -> -64/127
    mem[5] = 0x40u;  // +64 -> +64/127
    mem[6] = 0x80u;  // 128 -> 128/255
    mem[7] = 0x80u;  // 128 -> 128/255

    TextureUploadCmd upload;
    DecodedTextureInfo info;
    CHECK(DecodeGuestTextureMip0(d, mem.data(), mem.size(), &upload, &info));
    CHECK(info.format == NativeTextureFormat::kR16G16B16A16Float);
    CHECK(info.decoded_signed_mask == 0x0Fu);
    CHECK(upload.row_pitch_bytes == 32u);
    uint16_t p[4]{};
    std::memcpy(p, upload.pixels.data(), sizeof(p));
    CHECK(NearHalf(p[0], -1.0f) && NearHalf(p[1], 1.0f) && NearHalf(p[2], 0.0f) &&
          NearHalf(p[3], 1.0f));
    std::memcpy(p, upload.pixels.data() + 8u, sizeof(p));
    CHECK(NearHalf(p[0], -64.0f / 127.0f) && NearHalf(p[1], 64.0f / 127.0f) &&
          NearHalf(p[2], 128.0f / 255.0f) && NearHalf(p[3], 128.0f / 255.0f));
  }

  // k_8_8_8_8_AS_16_16_16_16 mixed sign promotes identically.
  {
    rex::xenos::TextureFetch f = MakeBase2DFetch(
        rex::xenos::TextureFormat::k_8_8_8_8_AS_16_16_16_16, 4u, 1u, 1u, false,
        rex::xenos::Endian::kNone, 0u);
    f.sign_x = rex::xenos::TextureSign::kSigned;
    f.sign_y = rex::xenos::TextureSign::kUnsigned;
    f.sign_z = rex::xenos::TextureSign::kUnsigned;
    f.sign_w = rex::xenos::TextureSign::kUnsigned;
    uint32_t d[6]{};
    PackFetch(f, d);
    DecodedTextureInfo info;
    CHECK(DescribeGuestTexture(d, &info));
    CHECK(info.format == NativeTextureFormat::kR16G16B16A16Float);
    CHECK(info.decoded_signed_mask == 0x0Fu);
    CHECK(info.row_pitch_bytes == 32u);
  }

  // k_2_10_10_10 (Signed, Signed, Signed, Unsigned) -> kR16G16B16A16Float.
  {
    rex::xenos::TextureFetch f = MakeBase2DFetch(
        rex::xenos::TextureFormat::k_2_10_10_10, 4u, 1u, 1u, false, rex::xenos::Endian::kNone, 0u);
    f.sign_x = rex::xenos::TextureSign::kSigned;
    f.sign_y = rex::xenos::TextureSign::kSigned;
    f.sign_z = rex::xenos::TextureSign::kSigned;
    f.sign_w = rex::xenos::TextureSign::kUnsigned;
    uint32_t d[6]{};
    PackFetch(f, d);
    std::vector<uint8_t> mem(256u, 0u);
    const uint32_t w0 = 0x200u | (0x1FFu << 10u) | (0x301u << 20u) | (3u << 30u);
    const uint32_t w1 = 0x000u | (0x000u << 10u) | (0x000u << 20u) | (1u << 30u);
    std::memcpy(mem.data(), &w0, sizeof(w0));
    std::memcpy(mem.data() + 4u, &w1, sizeof(w1));

    TextureUploadCmd upload;
    DecodedTextureInfo info;
    CHECK(DecodeGuestTextureMip0(d, mem.data(), mem.size(), &upload, &info));
    CHECK(info.format == NativeTextureFormat::kR16G16B16A16Float);
    CHECK(info.decoded_signed_mask == 0x0Fu);
    CHECK(upload.row_pitch_bytes == 32u);
    uint16_t p[4]{};
    std::memcpy(p, upload.pixels.data(), sizeof(p));
    CHECK(NearHalf(p[0], -1.0f) && NearHalf(p[1], 1.0f) &&
          NearHalf(p[2], -255.0f / 511.0f) && NearHalf(p[3], 1.0f));
    std::memcpy(p, upload.pixels.data() + 8u, sizeof(p));
    CHECK(NearHalf(p[0], 0.0f) && NearHalf(p[1], 0.0f) && NearHalf(p[2], 0.0f) &&
          NearHalf(p[3], 1.0f / 3.0f));
  }

  // k_8_8, k_16_16, and k_16_16_16_16 mixed sign promote to fp16 with exact signed/unsigned values.
  {
    rex::xenos::TextureFetch f88 = MakeBase2DFetch(
        rex::xenos::TextureFormat::k_8_8, 4u, 1u, 1u, false, rex::xenos::Endian::kNone, 0u);
    f88.sign_x = rex::xenos::TextureSign::kSigned;
    f88.sign_y = rex::xenos::TextureSign::kUnsigned;
    uint32_t d[6]{};
    PackFetch(f88, d);
    std::vector<uint8_t> mem88(256u, 0u);
    mem88[0] = 0x80u;
    mem88[1] = 0xFFu;
    TextureUploadCmd u88;
    DecodedTextureInfo i88;
    CHECK(DecodeGuestTextureMip0(d, mem88.data(), mem88.size(), &u88, &i88));
    CHECK(i88.format == NativeTextureFormat::kR16G16Float && i88.decoded_signed_mask == 0x0Fu);
    CHECK(u88.row_pitch_bytes == 16u);
    uint16_t h2[2]{};
    std::memcpy(h2, u88.pixels.data(), sizeof(h2));
    CHECK(NearHalf(h2[0], -1.0f) && NearHalf(h2[1], 1.0f));

    rex::xenos::TextureFetch f1616 = MakeBase2DFetch(
        rex::xenos::TextureFormat::k_16_16, 4u, 1u, 1u, false, rex::xenos::Endian::kNone, 0u);
    f1616.sign_x = rex::xenos::TextureSign::kSigned;
    f1616.sign_y = rex::xenos::TextureSign::kUnsigned;
    PackFetch(f1616, d);
    std::vector<uint8_t> mem1616(256u, 0u);
    const int16_t s16 = -32768;
    const uint16_t u16 = 65535u;
    std::memcpy(mem1616.data(), &s16, sizeof(s16));
    std::memcpy(mem1616.data() + 2u, &u16, sizeof(u16));
    TextureUploadCmd u1616;
    DecodedTextureInfo i1616;
    CHECK(DecodeGuestTextureMip0(d, mem1616.data(), mem1616.size(), &u1616, &i1616));
    CHECK(i1616.format == NativeTextureFormat::kR16G16Float && i1616.decoded_signed_mask == 0x0Fu);
    CHECK(u1616.row_pitch_bytes == 16u);
    std::memcpy(h2, u1616.pixels.data(), sizeof(h2));
    CHECK(NearHalf(h2[0], -1.0f) && NearHalf(h2[1], 1.0f));

    rex::xenos::TextureFetch f16x4 = MakeBase2DFetch(
        rex::xenos::TextureFormat::k_16_16_16_16, 4u, 1u, 1u, false, rex::xenos::Endian::kNone,
        0u);
    f16x4.sign_x = rex::xenos::TextureSign::kSigned;
    f16x4.sign_y = rex::xenos::TextureSign::kSigned;
    f16x4.sign_z = rex::xenos::TextureSign::kUnsigned;
    f16x4.sign_w = rex::xenos::TextureSign::kUnsigned;
    PackFetch(f16x4, d);
    std::vector<uint8_t> mem16x4(256u, 0u);
    const int16_t sp = 32767;
    const uint16_t uz = 0u;
    std::memcpy(mem16x4.data() + 0u, &s16, sizeof(s16));
    std::memcpy(mem16x4.data() + 2u, &sp, sizeof(sp));
    std::memcpy(mem16x4.data() + 4u, &uz, sizeof(uz));
    std::memcpy(mem16x4.data() + 6u, &u16, sizeof(u16));
    TextureUploadCmd u16x4;
    DecodedTextureInfo i16x4;
    CHECK(DecodeGuestTextureMip0(d, mem16x4.data(), mem16x4.size(), &u16x4, &i16x4));
    CHECK(i16x4.format == NativeTextureFormat::kR16G16B16A16Float &&
          i16x4.decoded_signed_mask == 0x0Fu);
    CHECK(u16x4.row_pitch_bytes == 32u);
    uint16_t h4[4]{};
    std::memcpy(h4, u16x4.pixels.data(), sizeof(h4));
    CHECK(NearHalf(h4[0], -1.0f) && NearHalf(h4[1], 1.0f) && NearHalf(h4[2], 0.0f) &&
          NearHalf(h4[3], 1.0f));
  }

  // Implicit format swizzles for k_8 (RRRR) and k_5_6_5 (RGBB).
  {
    rex::xenos::TextureFetch f8 = MakeBase2DFetch(
        rex::xenos::TextureFormat::k_8, 4u, 4u, 1u, false, rex::xenos::Endian::kNone, 0u);
    uint32_t d[6]{};
    PackFetch(f8, d);
    DecodedTextureInfo info8;
    CHECK(DescribeGuestTexture(d, &info8));
    CHECK(info8.format_swizzle[0] == 0u && info8.format_swizzle[1] == 0u &&
          info8.format_swizzle[2] == 0u && info8.format_swizzle[3] == 0u);
    CHECK(info8.decoded_signed_mask == 0u);

    rex::xenos::TextureFetch f565 = MakeBase2DFetch(
        rex::xenos::TextureFormat::k_5_6_5, 4u, 4u, 1u, false, rex::xenos::Endian::k8in16, 0u);
    PackFetch(f565, d);
    DecodedTextureInfo info565;
    CHECK(DescribeGuestTexture(d, &info565));
    CHECK(info565.format_swizzle[0] == 0u && info565.format_swizzle[1] == 1u &&
          info565.format_swizzle[2] == 2u && info565.format_swizzle[3] == 2u);
    CHECK(info565.decoded_signed_mask == 0u);
  }
}

void TestDecodePackedMip0AndPhysSize() {
  // 1) 8x8 tiled k_DXT1 with packed_mips=1: offset (x=4, y=0) in blocks; distinct key vs packed_mips=0.
  {
    constexpr uint32_t kW = 8u;
    constexpr uint32_t kH = 8u;
    constexpr uint32_t kBlocksX = kW / 4u;
    constexpr uint32_t kBlocksY = kH / 4u;
    constexpr uint32_t kPackX = 4u;
    constexpr uint32_t kPackY = 0u;
    constexpr uint32_t kBlockBytes = 8u;

    uint32_t px = 99u;
    uint32_t py = 99u;
    uint32_t pz = 99u;
    CHECK(rex::xenos::GetPackedMipOffset(kW, kH, 1u, rex::xenos::TextureFormat::k_DXT1, 0u, px, py,
                                         pz));
    CHECK(px == kPackX && py == kPackY && pz == 0u);

    rex::xenos::TextureFetch f_unpacked = MakeBase2DFetch(
        rex::xenos::TextureFormat::k_DXT1, kW, kH, 1u, true, rex::xenos::Endian::k8in16, 0u);
    f_unpacked.packed_mips = 0u;
    rex::xenos::TextureFetch f_packed = f_unpacked;
    f_packed.packed_mips = 1u;

    uint32_t d_unpacked[6]{};
    uint32_t d_packed[6]{};
    PackFetch(f_unpacked, d_unpacked);
    PackFetch(f_packed, d_packed);

    DecodedTextureInfo info_unpacked;
    DecodedTextureInfo info_packed;
    CHECK(DescribeGuestTexture(d_unpacked, &info_unpacked));
    CHECK(DescribeGuestTexture(d_packed, &info_packed));
    CHECK(info_packed.key != info_unpacked.key);

    const uint32_t expected_ub =
        rex::xenos::GetTiledAddressUpperBound2D(kPackX + kBlocksX, kPackY + kBlocksY, 32u, 3u);
    CHECK(info_packed.phys_size_bytes == expected_ub);

    std::vector<uint8_t> mem(expected_ub, 0xAAu);
    // Put distinct garbage at (0, 0)..(1, 1) to ensure it is NOT read.
    for (uint32_t by = 0u; by < kBlocksY; ++by) {
      for (uint32_t bx = 0u; bx < kBlocksX; ++bx) {
        const int32_t off_bad =
            rex::xenos::GetTiledOffset2D(static_cast<int32_t>(bx), static_cast<int32_t>(by), 32u, 3u);
        CHECK(off_bad >= 0 && static_cast<uint32_t>(off_bad) + kBlockBytes <= expected_ub);
        std::memset(mem.data() + off_bad, 0xEE, kBlockBytes);

        const int32_t off_good = rex::xenos::GetTiledOffset2D(
            static_cast<int32_t>(kPackX + bx), static_cast<int32_t>(kPackY + by), 32u, 3u);
        CHECK(off_good >= 0 && static_cast<uint32_t>(off_good) + kBlockBytes <= expected_ub);
        for (uint32_t i = 0u; i < kBlockBytes; ++i) {
          mem[static_cast<size_t>(off_good) + i] =
              static_cast<uint8_t>(0x10u + by * 32u + bx * 16u + i);
        }
      }
    }

    TextureUploadCmd upload;
    DecodedTextureInfo out_info;
    CHECK(DecodeGuestTextureMip0(d_packed, mem.data(), mem.size(), &upload, &out_info));
    CHECK(out_info.phys_size_bytes == expected_ub);
    CHECK(upload.pixels.size() == kBlocksX * kBlocksY * kBlockBytes);
    for (uint32_t by = 0u; by < kBlocksY; ++by) {
      for (uint32_t bx = 0u; bx < kBlocksX; ++bx) {
        const uint8_t* blk =
            upload.pixels.data() + static_cast<size_t>(by * kBlocksX + bx) * kBlockBytes;
        for (uint32_t i = 0u; i < kBlockBytes; ++i) {
          const uint8_t expected = static_cast<uint8_t>(0x10u + by * 32u + bx * 16u + (i ^ 1u));
          CHECK(blk[i] == expected);
        }
      }
    }
    CHECK(!DecodeGuestTextureMip0(d_packed, mem.data(), mem.size() - 1u, &upload, &out_info));
  }

  // 2) 16x16 tiled k_8_8_8_8 with packed_mips=1: offset (x=16, y=0).
  {
    constexpr uint32_t kW = 16u;
    constexpr uint32_t kH = 16u;
    constexpr uint32_t kPackX = 16u;
    constexpr uint32_t kPackY = 0u;

    rex::xenos::TextureFetch f = MakeBase2DFetch(
        rex::xenos::TextureFormat::k_8_8_8_8, kW, kH, 1u, true, rex::xenos::Endian::k8in32, 0u);
    f.packed_mips = 1u;
    uint32_t d[6]{};
    PackFetch(f, d);

    const uint32_t expected_ub =
        rex::xenos::GetTiledAddressUpperBound2D(kPackX + kW, kPackY + kH, 32u, 2u);
    std::vector<uint8_t> mem(expected_ub, 0xFFu);
    for (uint32_t y = 0u; y < kH; ++y) {
      for (uint32_t x = 0u; x < kW; ++x) {
        const int32_t off_bad =
            rex::xenos::GetTiledOffset2D(static_cast<int32_t>(x), static_cast<int32_t>(y), 32u, 2u);
        std::memset(mem.data() + off_bad, 0xDD, 4u);

        const int32_t off_good = rex::xenos::GetTiledOffset2D(
            static_cast<int32_t>(kPackX + x), static_cast<int32_t>(kPackY + y), 32u, 2u);
        CHECK(off_good >= 0 && static_cast<uint32_t>(off_good) + 4u <= expected_ub);
        uint8_t* p = mem.data() + off_good;
        // Guest BE [A, B, G, R] -> host [R, G, B, A].
        p[0] = 0xFEu;
        p[1] = static_cast<uint8_t>((x ^ y) + 1u);
        p[2] = static_cast<uint8_t>(y * 11u + 2u);
        p[3] = static_cast<uint8_t>(x * 13u + 3u);
      }
    }

    TextureUploadCmd upload;
    DecodedTextureInfo info;
    CHECK(DecodeGuestTextureMip0(d, mem.data(), mem.size(), &upload, &info));
    CHECK(info.phys_size_bytes == expected_ub);
    for (uint32_t y = 0u; y < kH; ++y) {
      for (uint32_t x = 0u; x < kW; ++x) {
        const uint8_t* px = upload.pixels.data() + (static_cast<size_t>(y) * kW + x) * 4u;
        CHECK(px[0] == static_cast<uint8_t>(x * 13u + 3u) &&
              px[1] == static_cast<uint8_t>(y * 11u + 2u) &&
              px[2] == static_cast<uint8_t>((x ^ y) + 1u) && px[3] == 0xFEu);
      }
    }
  }

  // 3) 16x8 (width > height, log2_w > log2_h) tiled k_DXT1 with packed_mips=1: offset (x=0, y=4).
  {
    constexpr uint32_t kW = 16u;
    constexpr uint32_t kH = 8u;
    constexpr uint32_t kBlocksX = kW / 4u;
    constexpr uint32_t kBlocksY = kH / 4u;
    constexpr uint32_t kPackX = 0u;
    constexpr uint32_t kPackY = 4u;
    constexpr uint32_t kBlockBytes = 8u;

    rex::xenos::TextureFetch f = MakeBase2DFetch(
        rex::xenos::TextureFormat::k_DXT1, kW, kH, 1u, true, rex::xenos::Endian::k8in16, 0u);
    f.packed_mips = 1u;
    uint32_t d[6]{};
    PackFetch(f, d);

    const uint32_t expected_ub =
        rex::xenos::GetTiledAddressUpperBound2D(kPackX + kBlocksX, kPackY + kBlocksY, 32u, 3u);
    std::vector<uint8_t> mem(expected_ub, 0x00u);
    for (uint32_t by = 0u; by < kBlocksY; ++by) {
      for (uint32_t bx = 0u; bx < kBlocksX; ++bx) {
        const int32_t off_bad =
            rex::xenos::GetTiledOffset2D(static_cast<int32_t>(bx), static_cast<int32_t>(by), 32u, 3u);
        std::memset(mem.data() + off_bad, 0xCC, kBlockBytes);

        const int32_t off_good = rex::xenos::GetTiledOffset2D(
            static_cast<int32_t>(kPackX + bx), static_cast<int32_t>(kPackY + by), 32u, 3u);
        CHECK(off_good >= 0 && static_cast<uint32_t>(off_good) + kBlockBytes <= expected_ub);
        for (uint32_t i = 0u; i < kBlockBytes; ++i) {
          mem[static_cast<size_t>(off_good) + i] =
              static_cast<uint8_t>(0x40u + by * 40u + bx * 10u + i);
        }
      }
    }

    TextureUploadCmd upload;
    DecodedTextureInfo info;
    CHECK(DecodeGuestTextureMip0(d, mem.data(), mem.size(), &upload, &info));
    CHECK(info.phys_size_bytes == expected_ub);
    for (uint32_t by = 0u; by < kBlocksY; ++by) {
      for (uint32_t bx = 0u; bx < kBlocksX; ++bx) {
        const uint8_t* blk =
            upload.pixels.data() + static_cast<size_t>(by * kBlocksX + bx) * kBlockBytes;
        for (uint32_t i = 0u; i < kBlockBytes; ++i) {
          const uint8_t expected = static_cast<uint8_t>(0x40u + by * 40u + bx * 10u + (i ^ 1u));
          CHECK(blk[i] == expected);
        }
      }
    }
  }

  // 4) 8x8 linear k_8_8_8_8 with packed_mips=1: offset (x=16, y=0) + exact phys_size_bytes.
  {
    constexpr uint32_t kW = 8u;
    constexpr uint32_t kH = 8u;
    constexpr uint32_t kPackX = 16u;
    constexpr uint32_t kPackY = 0u;
    constexpr uint32_t kGuestRowBytes = 256u;
    constexpr uint32_t kExpectedPhysSize =
        (kPackY + kH - 1u) * kGuestRowBytes + (kPackX + kW) * 4u;  // 7*256 + 24*4 = 1888

    rex::xenos::TextureFetch f = MakeBase2DFetch(
        rex::xenos::TextureFormat::k_8_8_8_8, kW, kH, 1u, false, rex::xenos::Endian::kNone, 0u);
    f.packed_mips = 1u;
    uint32_t d[6]{};
    PackFetch(f, d);

    DecodedTextureInfo desc_info;
    CHECK(DescribeGuestTexture(d, &desc_info));
    CHECK(desc_info.phys_size_bytes == kExpectedPhysSize);

    std::vector<uint8_t> mem(kExpectedPhysSize, 0xCCu);
    for (uint32_t y = 0u; y < kH; ++y) {
      for (uint32_t x = 0u; x < kW; ++x) {
        uint8_t* p = mem.data() + static_cast<size_t>(kPackY + y) * kGuestRowBytes +
                     static_cast<size_t>(kPackX + x) * 4u;
        p[0] = static_cast<uint8_t>(x * 21u + 5u);
        p[1] = static_cast<uint8_t>(y * 23u + 7u);
        p[2] = static_cast<uint8_t>((x + y) * 9u);
        p[3] = 0xFDu;
      }
    }

    TextureUploadCmd upload;
    DecodedTextureInfo out_info;
    CHECK(!DecodeGuestTextureMip0(d, mem.data(), kExpectedPhysSize - 1u, &upload, &out_info));
    CHECK(DecodeGuestTextureMip0(d, mem.data(), kExpectedPhysSize, &upload, &out_info));
    CHECK(out_info.phys_size_bytes == kExpectedPhysSize);
    for (uint32_t y = 0u; y < kH; ++y) {
      for (uint32_t x = 0u; x < kW; ++x) {
        const uint8_t* px = upload.pixels.data() + (static_cast<size_t>(y) * kW + x) * 4u;
        CHECK(px[0] == static_cast<uint8_t>(x * 21u + 5u) &&
              px[1] == static_cast<uint8_t>(y * 23u + 7u) &&
              px[2] == static_cast<uint8_t>((x + y) * 9u) && px[3] == 0xFDu);
      }
    }
  }

  // 5) 8x8x4 tiled 3D k_8_8_8_8 with packed_mips=1: offset (x=16, y=0, z=0).
  {
    constexpr uint32_t kW = 8u;
    constexpr uint32_t kH = 8u;
    constexpr uint32_t kD = 4u;
    constexpr uint32_t kPackX = 16u;

    rex::xenos::TextureFetch f{};
    f.type = rex::xenos::FetchConstantType::kTexture;
    f.dimension = rex::xenos::DataDimension::k3D;
    f.format = rex::xenos::TextureFormat::k_8_8_8_8;
    f.tiled = 1u;
    f.packed_mips = 1u;
    f.endianness = rex::xenos::Endian::kNone;
    f.pitch = 1u;
    f.base_address = 0u;
    f.size_3d.width = kW - 1u;
    f.size_3d.height = kH - 1u;
    f.size_3d.depth = kD - 1u;
    f.swizzle = REXGPU_SWIZZLE(R, G, B, A);
    uint32_t d[6]{};
    PackFetch(f, d);

    const uint32_t expected_ub =
        rex::xenos::GetTiledAddressUpperBound3D(kPackX + kW, kH, kD, 32u, 32u, 2u);
    std::vector<uint8_t> mem(expected_ub, 0xBBu);
    for (uint32_t z = 0u; z < kD; ++z) {
      for (uint32_t y = 0u; y < kH; ++y) {
        for (uint32_t x = 0u; x < kW; ++x) {
          const int32_t off = rex::xenos::GetTiledOffset3D(
              static_cast<int32_t>(kPackX + x), static_cast<int32_t>(y), static_cast<int32_t>(z),
              32u, 32u, 2u);
          CHECK(off >= 0 && static_cast<uint32_t>(off) + 4u <= expected_ub);
          uint8_t* p = mem.data() + off;
          p[0] = static_cast<uint8_t>(x * 19u + 1u);
          p[1] = static_cast<uint8_t>(y * 17u + 2u);
          p[2] = static_cast<uint8_t>(z * 53u + 3u);
          p[3] = 0xFAu;
        }
      }
    }

    TextureUploadCmd upload;
    DecodedTextureInfo info;
    CHECK(DecodeGuestTextureMip0(d, mem.data(), mem.size(), &upload, &info));
    CHECK(info.phys_size_bytes == expected_ub);
    for (uint32_t z = 0u; z < kD; ++z) {
      for (uint32_t y = 0u; y < kH; ++y) {
        for (uint32_t x = 0u; x < kW; ++x) {
          const uint8_t* p = upload.pixels.data() +
                             static_cast<size_t>(z) * upload.slice_pitch_bytes +
                             (static_cast<size_t>(y) * kW + x) * 4u;
          CHECK(p[0] == static_cast<uint8_t>(x * 19u + 1u) &&
                p[1] == static_cast<uint8_t>(y * 17u + 2u) &&
                p[2] == static_cast<uint8_t>(z * 53u + 3u) && p[3] == 0xFAu);
        }
      }
    }
  }

  // 6) Cube 8x8x6 tiled k_DXT1 with packed_mips=1: each face uses offset (x=4, y=0).
  {
    constexpr uint32_t kW = 8u;
    constexpr uint32_t kH = 8u;
    constexpr uint32_t kBlocksX = kW / 4u;
    constexpr uint32_t kBlocksY = kH / 4u;
    constexpr uint32_t kPackX = 4u;
    constexpr uint32_t kPackY = 0u;
    constexpr uint32_t kBlockBytes = 8u;
    constexpr uint32_t kFaceStride = 32u * 8u * 32u;  // 8192 (4KB aligned)

    rex::xenos::TextureFetch f = MakeBase2DFetch(
        rex::xenos::TextureFormat::k_DXT1, kW, kH, 1u, true, rex::xenos::Endian::k8in16, 0u);
    f.dimension = rex::xenos::DataDimension::kCube;
    f.size_2d.stack_depth = 5u;
    f.packed_mips = 1u;
    uint32_t d[6]{};
    PackFetch(f, d);

    rex::xenos::TextureFetch f_unpacked = f;
    f_unpacked.packed_mips = 0u;
    uint32_t d_unpacked[6]{};
    PackFetch(f_unpacked, d_unpacked);

    DecodedTextureInfo info_packed;
    DecodedTextureInfo info_unpacked;
    CHECK(DescribeGuestTexture(d, &info_packed));
    CHECK(DescribeGuestTexture(d_unpacked, &info_unpacked));
    CHECK(info_packed.key != info_unpacked.key);

    const uint32_t single_face_ub =
        rex::xenos::GetTiledAddressUpperBound2D(kPackX + kBlocksX, kPackY + kBlocksY, 32u, 3u);
    const uint32_t expected_total = 5u * kFaceStride + single_face_ub;
    CHECK(info_packed.phys_size_bytes == expected_total);

    std::vector<uint8_t> mem(expected_total, 0x77u);
    for (uint32_t face = 0u; face < 6u; ++face) {
      uint8_t* face_base = mem.data() + static_cast<size_t>(face) * kFaceStride;
      for (uint32_t by = 0u; by < kBlocksY; ++by) {
        for (uint32_t bx = 0u; bx < kBlocksX; ++bx) {
          const int32_t off_bad = rex::xenos::GetTiledOffset2D(
              static_cast<int32_t>(bx), static_cast<int32_t>(by), 32u, 3u);
          std::memset(face_base + off_bad, 0xEE, kBlockBytes);

          const int32_t off_good = rex::xenos::GetTiledOffset2D(
              static_cast<int32_t>(kPackX + bx), static_cast<int32_t>(kPackY + by), 32u, 3u);
          CHECK(off_good >= 0 && static_cast<uint32_t>(off_good) + kBlockBytes <= single_face_ub);
          for (uint32_t i = 0u; i < kBlockBytes; ++i) {
            face_base[static_cast<size_t>(off_good) + i] =
                static_cast<uint8_t>((face * 37u + by * 13u + bx * 5u + i) & 0xFFu);
          }
        }
      }
    }

    TextureUploadCmd upload;
    DecodedTextureInfo out_info;
    CHECK(!DecodeGuestTextureMip0(d, mem.data(), expected_total - 1u, &upload, &out_info));
    CHECK(DecodeGuestTextureMip0(d, mem.data(), expected_total, &upload, &out_info));
    CHECK(upload.dimension == NativeTextureDimension::kCube);
    CHECK(upload.depth_or_layers == 6u);
    CHECK(out_info.phys_size_bytes == expected_total);
    for (uint32_t face = 0u; face < 6u; ++face) {
      const uint8_t* face_out =
          upload.pixels.data() + static_cast<size_t>(face) * upload.slice_pitch_bytes;
      for (uint32_t by = 0u; by < kBlocksY; ++by) {
        for (uint32_t bx = 0u; bx < kBlocksX; ++bx) {
          const uint8_t* blk = face_out + static_cast<size_t>(by * kBlocksX + bx) * kBlockBytes;
          for (uint32_t i = 0u; i < kBlockBytes; ++i) {
            const uint8_t expected =
                static_cast<uint8_t>((face * 37u + by * 13u + bx * 5u + (i ^ 1u)) & 0xFFu);
            CHECK(blk[i] == expected);
          }
        }
      }
    }
  }

  // 7) >16 x >16 (32x32 tiled k_DXT1) with packed_mips=1 keeps mip-0 offset at (0, 0, 0).
  {
    constexpr uint32_t kW = 32u;
    constexpr uint32_t kH = 32u;
    constexpr uint32_t kBlocksX = kW / 4u;
    constexpr uint32_t kBlocksY = kH / 4u;
    constexpr uint32_t kBlockBytes = 8u;

    uint32_t px = 99u;
    uint32_t py = 99u;
    uint32_t pz = 99u;
    CHECK(!rex::xenos::GetPackedMipOffset(kW, kH, 1u, rex::xenos::TextureFormat::k_DXT1, 0u, px, py,
                                          pz));
    CHECK(px == 0u && py == 0u && pz == 0u);

    rex::xenos::TextureFetch f = MakeBase2DFetch(
        rex::xenos::TextureFormat::k_DXT1, kW, kH, 1u, true, rex::xenos::Endian::k8in16, 0u);
    f.packed_mips = 1u;
    uint32_t d[6]{};
    PackFetch(f, d);

    rex::xenos::TextureFetch f_unpacked = f;
    f_unpacked.packed_mips = 0u;
    uint32_t d_unpacked[6]{};
    PackFetch(f_unpacked, d_unpacked);

    DecodedTextureInfo info_packed;
    DecodedTextureInfo info_unpacked;
    CHECK(DescribeGuestTexture(d, &info_packed));
    CHECK(DescribeGuestTexture(d_unpacked, &info_unpacked));
    CHECK(info_packed.key != info_unpacked.key);

    const uint32_t expected_ub =
        rex::xenos::GetTiledAddressUpperBound2D(kBlocksX, kBlocksY, 32u, 3u);
    CHECK(info_packed.phys_size_bytes == expected_ub);
    CHECK(info_unpacked.phys_size_bytes == expected_ub);

    std::vector<uint8_t> mem(expected_ub, 0u);
    for (uint32_t by = 0u; by < kBlocksY; ++by) {
      for (uint32_t bx = 0u; bx < kBlocksX; ++bx) {
        const int32_t off =
            rex::xenos::GetTiledOffset2D(static_cast<int32_t>(bx), static_cast<int32_t>(by), 32u, 3u);
        for (uint32_t i = 0u; i < kBlockBytes; ++i) {
          mem[static_cast<size_t>(off) + i] =
              static_cast<uint8_t>((by * 29u + bx * 11u + i * 3u + 1u) & 0xFFu);
        }
      }
    }

    TextureUploadCmd upload;
    CHECK(DecodeGuestTextureMip0(d, mem.data(), mem.size(), &upload));
    for (uint32_t by = 0u; by < kBlocksY; ++by) {
      for (uint32_t bx = 0u; bx < kBlocksX; ++bx) {
        const uint8_t* blk =
            upload.pixels.data() + static_cast<size_t>(by * kBlocksX + bx) * kBlockBytes;
        for (uint32_t i = 0u; i < kBlockBytes; ++i) {
          const uint8_t expected =
              static_cast<uint8_t>((by * 29u + bx * 11u + (i ^ 1u) * 3u + 1u) & 0xFFu);
          CHECK(blk[i] == expected);
        }
      }
    }
  }
}

void TestDecodeMipmapChains() {
  // 1) Tiled DXT1 2D 64x64 with unpacked mips (packed_mips=0, 7 levels: 64..1) + mip_max_level
  //    clamping (requesting 15 clamps to 6 without asserting).
  {
    constexpr uint32_t kW = 64u;
    constexpr uint32_t kH = 64u;
    constexpr uint32_t kBasePage = 1u;
    constexpr uint32_t kMipPage = 4u;
    constexpr uint32_t kPhysBase = kBasePage << 12u;
    constexpr uint32_t kMipPhysBase = kMipPage << 12u;
    constexpr uint32_t kBlockBytes = 8u;

    rex::xenos::TextureFetch f = MakeBase2DFetch(
        rex::xenos::TextureFormat::k_DXT1, kW, kH, 2u, true, rex::xenos::Endian::k8in16,
        kBasePage);
    f.packed_mips = 0u;
    f.mip_address = kMipPage;
    f.mip_min_level = 0u;
    f.mip_max_level = 15u;  // intentionally > log2(64)=6 to verify safe clamping
    uint32_t d[6]{};
    PackFetch(f, d);

    const rex::xenos::GuestTextureLayout layout = rex::xenos::GetGuestTextureLayout(
        rex::xenos::DataDimension::k2DOrStacked, 2u, kW, kH, 1u, true,
        rex::xenos::TextureFormat::k_DXT1, false, true, 6u);
    CHECK(layout.max_level == 6u);
    CHECK(layout.packed_level == UINT32_MAX);
    CHECK(layout.mips_total_extent_bytes > 0u);

    const size_t total_mem =
        static_cast<size_t>(kMipPhysBase) + static_cast<size_t>(layout.mips_total_extent_bytes);
    std::vector<uint8_t> mem(total_mem, 0u);

    auto block_byte = [](uint32_t level, uint32_t bx, uint32_t by, uint32_t i) -> uint8_t {
      return static_cast<uint8_t>((level * 41u + by * 19u + bx * 7u + i * 3u + 5u) & 0xFFu);
    };

    // Write mip 0 (tiled, pitch=32 blocks).
    for (uint32_t by = 0u; by < kH / 4u; ++by) {
      for (uint32_t bx = 0u; bx < kW / 4u; ++bx) {
        const int32_t off =
            rex::xenos::GetTiledOffset2D(static_cast<int32_t>(bx), static_cast<int32_t>(by), 32u,
                                         3u);
        CHECK(off >= 0);
        uint8_t* dst = mem.data() + kPhysBase + static_cast<size_t>(off);
        for (uint32_t i = 0u; i < kBlockBytes; ++i) {
          dst[i] = block_byte(0u, bx, by, i);
        }
      }
    }

    // Write mips 1..6 (unpacked).
    for (uint32_t level = 1u; level <= 6u; ++level) {
      const uint32_t mw = (kW >> level) > 0u ? (kW >> level) : 1u;
      const uint32_t mh = (kH >> level) > 0u ? (kH >> level) : 1u;
      const uint32_t bx_cnt = (mw + 3u) / 4u;
      const uint32_t by_cnt = (mh + 3u) / 4u;
      const uint32_t pitch_blk = layout.mips[level].row_pitch_bytes / kBlockBytes;
      uint8_t* level_base = mem.data() + kMipPhysBase + layout.mip_offsets_bytes[level];
      for (uint32_t by = 0u; by < by_cnt; ++by) {
        for (uint32_t bx = 0u; bx < bx_cnt; ++bx) {
          const int32_t off = rex::xenos::GetTiledOffset2D(
              static_cast<int32_t>(bx), static_cast<int32_t>(by), pitch_blk, 3u);
          CHECK(off >= 0);
          uint8_t* dst = level_base + static_cast<size_t>(off);
          for (uint32_t i = 0u; i < kBlockBytes; ++i) {
            dst[i] = block_byte(level, bx, by, i);
          }
        }
      }
    }

    DecodedTextureInfo desc_info;
    CHECK(DescribeGuestTexture(d, &desc_info));
    CHECK(desc_info.mip_count == 7u);
    CHECK(desc_info.mip_phys_base == kMipPhysBase);
    CHECK(desc_info.mip_phys_size_bytes == layout.mips_total_extent_bytes);

    TextureUploadCmd upload;
    DecodedTextureInfo dec_info;
    CHECK(DecodeGuestTextureMip0(d, mem.data(), mem.size(), &upload, &dec_info));
    CHECK(upload.key == desc_info.key);
    CHECK(dec_info.key == desc_info.key);
    CHECK(upload.mip_count == 7u);
    CHECK(upload.mip_phys_addr == kMipPhysBase);
    CHECK(upload.mips.size() == 7u);
    CHECK(dec_info.mip_count == 7u);

    for (uint32_t level = 0u; level <= 6u; ++level) {
      const uint32_t mw = (kW >> level) > 0u ? (kW >> level) : 1u;
      const uint32_t mh = (kH >> level) > 0u ? (kH >> level) : 1u;
      const uint32_t bx_cnt = (mw + 3u) / 4u;
      const uint32_t by_cnt = (mh + 3u) / 4u;
      const auto& md = upload.mips[level];
      CHECK(md.width == mw);
      CHECK(md.height == mh);
      CHECK(md.depth_or_layers == 1u);
      CHECK(md.row_pitch_bytes == bx_cnt * kBlockBytes);
      CHECK(md.slice_pitch_bytes == bx_cnt * by_cnt * kBlockBytes);
      const uint8_t* lvl_out = upload.pixels.data() + md.data_offset;
      for (uint32_t by = 0u; by < by_cnt; ++by) {
        for (uint32_t bx = 0u; bx < bx_cnt; ++bx) {
          const uint8_t* blk = lvl_out + static_cast<size_t>(by * bx_cnt + bx) * kBlockBytes;
          for (uint32_t i = 0u; i < kBlockBytes; ++i) {
            CHECK(blk[i] == block_byte(level, bx, by, i ^ 1u));
          }
        }
      }
    }

    // 5) Graceful fallback to mip 0 when mip data is OOB (1 byte short of mip_phys_size_bytes).
    {
      TextureUploadCmd fb_upload;
      DecodedTextureInfo fb_info;
      CHECK(DecodeGuestTextureMip0(d, mem.data(), mem.size() - 1u, &fb_upload, &fb_info));
      CHECK(fb_upload.key == desc_info.key);
      CHECK(fb_info.key == desc_info.key);
      CHECK(fb_upload.mip_count == 1u);
      CHECK(fb_upload.mip_phys_addr == 0u);
      CHECK(fb_upload.mips.size() == 1u);
      CHECK(fb_upload.pixels.size() == (kW / 4u) * (kH / 4u) * kBlockBytes);
      CHECK(fb_info.mip_count == 1u);
      CHECK(fb_info.mip_phys_base == 0u);
      CHECK(fb_info.mip_phys_size_bytes == 0u);
      // Verify mip 0 data is still completely intact.
      for (uint32_t by = 0u; by < kH / 4u; ++by) {
        for (uint32_t bx = 0u; bx < kW / 4u; ++bx) {
          const uint8_t* blk =
              fb_upload.pixels.data() + static_cast<size_t>(by * (kW / 4u) + bx) * kBlockBytes;
          for (uint32_t i = 0u; i < kBlockBytes; ++i) {
            CHECK(blk[i] == block_byte(0u, bx, by, i ^ 1u));
          }
        }
      }
    }
  }

  // 2) Tiled RGBA8 2D 64x64 with packed mip tail (packed_mips=1: mip 1 unpacked, mips 2..6 packed).
  {
    constexpr uint32_t kW = 64u;
    constexpr uint32_t kH = 64u;
    constexpr uint32_t kBasePage = 1u;
    constexpr uint32_t kMipPage = 8u;
    constexpr uint32_t kPhysBase = kBasePage << 12u;
    constexpr uint32_t kMipPhysBase = kMipPage << 12u;

    rex::xenos::TextureFetch f = MakeBase2DFetch(
        rex::xenos::TextureFormat::k_8_8_8_8, kW, kH, 2u, true, rex::xenos::Endian::k8in32,
        kBasePage);
    f.packed_mips = 1u;
    f.mip_address = kMipPage;
    f.mip_min_level = 0u;
    f.mip_max_level = 6u;
    uint32_t d[6]{};
    PackFetch(f, d);

    const rex::xenos::GuestTextureLayout layout = rex::xenos::GetGuestTextureLayout(
        rex::xenos::DataDimension::k2DOrStacked, 2u, kW, kH, 1u, true,
        rex::xenos::TextureFormat::k_8_8_8_8, true, true, 6u);
    CHECK(layout.max_level == 6u);
    CHECK(layout.packed_level == 2u);

    const size_t total_mem =
        static_cast<size_t>(kMipPhysBase) + static_cast<size_t>(layout.mips_total_extent_bytes);
    std::vector<uint8_t> mem(total_mem, 0u);

    auto write_be_rgba = [](uint8_t* dst, uint32_t level, uint32_t x, uint32_t y) {
      // Guest big-endian [A, B, G, R] -> after k8in32 swap: [R, G, B, A].
      dst[0] = static_cast<uint8_t>(0xC0u | (level & 0x0Fu));
      dst[1] = static_cast<uint8_t>((x * 5u + y * 3u + level) & 0xFFu);
      dst[2] = static_cast<uint8_t>((y * 7u + level * 11u) & 0xFFu);
      dst[3] = static_cast<uint8_t>((x * 13u + level * 29u + 1u) & 0xFFu);
    };

    // Write mip 0 (pitch = 64 blocks).
    for (uint32_t y = 0u; y < kH; ++y) {
      for (uint32_t x = 0u; x < kW; ++x) {
        const int32_t off =
            rex::xenos::GetTiledOffset2D(static_cast<int32_t>(x), static_cast<int32_t>(y), 64u,
                                         2u);
        write_be_rgba(mem.data() + kPhysBase + static_cast<size_t>(off), 0u, x, y);
      }
    }

    // Write mips 1..6 (mip 1 unpacked; mips 2..6 inside the packed mip tail).
    for (uint32_t level = 1u; level <= 6u; ++level) {
      const uint32_t mw = (kW >> level) > 0u ? (kW >> level) : 1u;
      const uint32_t mh = (kH >> level) > 0u ? (kH >> level) : 1u;
      const uint32_t guest_lvl = (level >= layout.packed_level) ? layout.packed_level : level;
      const uint32_t pitch_blk = layout.mips[guest_lvl].row_pitch_bytes / 4u;
      uint32_t px = 0u;
      uint32_t py = 0u;
      uint32_t pz = 0u;
      if (level >= layout.packed_level) {
        CHECK(rex::xenos::GetPackedMipOffset(kW, kH, 1u, rex::xenos::TextureFormat::k_8_8_8_8,
                                             level, px, py, pz));
      }
      uint8_t* level_base = mem.data() + kMipPhysBase + layout.mip_offsets_bytes[guest_lvl];
      for (uint32_t y = 0u; y < mh; ++y) {
        for (uint32_t x = 0u; x < mw; ++x) {
          const int32_t off = rex::xenos::GetTiledOffset2D(
              static_cast<int32_t>(px + x), static_cast<int32_t>(py + y), pitch_blk, 2u);
          CHECK(off >= 0);
          write_be_rgba(level_base + static_cast<size_t>(off), level, x, y);
        }
      }
    }

    TextureUploadCmd upload;
    DecodedTextureInfo info;
    CHECK(DecodeGuestTextureMip0(d, mem.data(), mem.size(), &upload, &info));
    CHECK(upload.mip_count == 7u);
    CHECK(upload.mips.size() == 7u);
    CHECK(upload.mip_phys_addr == kMipPhysBase);

    for (uint32_t level = 0u; level <= 6u; ++level) {
      const uint32_t mw = (kW >> level) > 0u ? (kW >> level) : 1u;
      const uint32_t mh = (kH >> level) > 0u ? (kH >> level) : 1u;
      const auto& md = upload.mips[level];
      CHECK(md.width == mw && md.height == mh);
      const uint8_t* lvl_out = upload.pixels.data() + md.data_offset;
      for (uint32_t y = 0u; y < mh; ++y) {
        for (uint32_t x = 0u; x < mw; ++x) {
          const uint8_t* p = lvl_out + (static_cast<size_t>(y) * mw + x) * 4u;
          CHECK(p[0] == static_cast<uint8_t>((x * 13u + level * 29u + 1u) & 0xFFu));
          CHECK(p[1] == static_cast<uint8_t>((y * 7u + level * 11u) & 0xFFu));
          CHECK(p[2] == static_cast<uint8_t>((x * 5u + y * 3u + level) & 0xFFu));
          CHECK(p[3] == static_cast<uint8_t>(0xC0u | (level & 0x0Fu)));
        }
      }
    }
  }

  // 3) Linear RGBA8 2D non-square 32x16 with 6 mip levels (32x16, 16x8, 8x4, 4x2, 2x1, 1x1).
  {
    constexpr uint32_t kW = 32u;
    constexpr uint32_t kH = 16u;
    constexpr uint32_t kBasePage = 1u;
    constexpr uint32_t kMipPage = 4u;
    constexpr uint32_t kPhysBase = kBasePage << 12u;
    constexpr uint32_t kMipPhysBase = kMipPage << 12u;

    rex::xenos::TextureFetch f = MakeBase2DFetch(
        rex::xenos::TextureFormat::k_8_8_8_8, kW, kH, 1u, false, rex::xenos::Endian::k8in32,
        kBasePage);
    f.packed_mips = 0u;
    f.mip_address = kMipPage;
    f.mip_min_level = 0u;
    f.mip_max_level = 5u;
    uint32_t d[6]{};
    PackFetch(f, d);

    const rex::xenos::GuestTextureLayout layout = rex::xenos::GetGuestTextureLayout(
        rex::xenos::DataDimension::k2DOrStacked, 1u, kW, kH, 1u, false,
        rex::xenos::TextureFormat::k_8_8_8_8, false, true, 5u);
    CHECK(layout.max_level == 5u);

    const size_t total_mem =
        static_cast<size_t>(kMipPhysBase) + static_cast<size_t>(layout.mips_total_extent_bytes);
    std::vector<uint8_t> mem(total_mem, 0u);

    // Mip 0 linear pitch = 256 bytes (pitch=1 -> 32 texels -> 128B, rounded to 256B linear align).
    constexpr uint32_t kBaseLinearPitch = 256u;
    for (uint32_t y = 0u; y < kH; ++y) {
      for (uint32_t x = 0u; x < kW; ++x) {
        uint8_t* dst = mem.data() + kPhysBase + static_cast<size_t>(y) * kBaseLinearPitch +
                       static_cast<size_t>(x) * 4u;
        dst[0] = 0xAAu;
        dst[1] = static_cast<uint8_t>(y);
        dst[2] = static_cast<uint8_t>(x);
        dst[3] = 0x10u;
      }
    }

    for (uint32_t level = 1u; level <= 5u; ++level) {
      const uint32_t mw = (kW >> level) > 0u ? (kW >> level) : 1u;
      const uint32_t mh = (kH >> level) > 0u ? (kH >> level) : 1u;
      const uint32_t row_pitch = layout.mips[level].row_pitch_bytes;
      uint8_t* level_base = mem.data() + kMipPhysBase + layout.mip_offsets_bytes[level];
      for (uint32_t y = 0u; y < mh; ++y) {
        for (uint32_t x = 0u; x < mw; ++x) {
          uint8_t* dst =
              level_base + static_cast<size_t>(y) * row_pitch + static_cast<size_t>(x) * 4u;
          dst[0] = static_cast<uint8_t>(0xAAu + level);
          dst[1] = static_cast<uint8_t>(y);
          dst[2] = static_cast<uint8_t>(x);
          dst[3] = static_cast<uint8_t>(0x10u + level);
        }
      }
    }

    TextureUploadCmd upload;
    DecodedTextureInfo info;
    CHECK(DecodeGuestTextureMip0(d, mem.data(), mem.size(), &upload, &info));
    CHECK(upload.mip_count == 6u);
    CHECK(upload.mips.size() == 6u);
    for (uint32_t level = 0u; level <= 5u; ++level) {
      const uint32_t mw = (kW >> level) > 0u ? (kW >> level) : 1u;
      const uint32_t mh = (kH >> level) > 0u ? (kH >> level) : 1u;
      const auto& md = upload.mips[level];
      CHECK(md.width == mw && md.height == mh);
      const uint8_t* lvl_out = upload.pixels.data() + md.data_offset;
      for (uint32_t y = 0u; y < mh; ++y) {
        for (uint32_t x = 0u; x < mw; ++x) {
          const uint8_t* p = lvl_out + (static_cast<size_t>(y) * mw + x) * 4u;
          CHECK(p[0] == static_cast<uint8_t>(0x10u + level));
          CHECK(p[1] == static_cast<uint8_t>(x));
          CHECK(p[2] == static_cast<uint8_t>(y));
          CHECK(p[3] == static_cast<uint8_t>(0xAAu + level));
        }
      }
    }
  }

  // 4) ComputeTextureKey distinctness for different mip_address / mip_count.
  {
    rex::xenos::TextureFetch base = MakeBase2DFetch(
        rex::xenos::TextureFormat::k_DXT1, 64u, 64u, 2u, true, rex::xenos::Endian::k8in16, 1u);
    uint32_t d[6]{};
    DecodedTextureInfo k_nomip, k_mip3_p4, k_mip6_p4, k_mip6_p9;

    PackFetch(base, d);
    CHECK(DescribeGuestTexture(d, &k_nomip));
    CHECK(k_nomip.mip_count == 1u && k_nomip.mip_phys_base == 0u);

    auto f1 = base;
    f1.mip_address = 4u;
    f1.mip_max_level = 3u;
    PackFetch(f1, d);
    CHECK(DescribeGuestTexture(d, &k_mip3_p4));
    CHECK(k_mip3_p4.mip_count == 4u && k_mip3_p4.mip_phys_base == (4u << 12u));

    auto f2 = base;
    f2.mip_address = 4u;
    f2.mip_max_level = 6u;
    PackFetch(f2, d);
    CHECK(DescribeGuestTexture(d, &k_mip6_p4));
    CHECK(k_mip6_p4.mip_count == 7u && k_mip6_p4.mip_phys_base == (4u << 12u));

    auto f3 = base;
    f3.mip_address = 9u;
    f3.mip_max_level = 6u;
    PackFetch(f3, d);
    CHECK(DescribeGuestTexture(d, &k_mip6_p9));
    CHECK(k_mip6_p9.mip_count == 7u && k_mip6_p9.mip_phys_base == (9u << 12u));

    CHECK(k_nomip.key != k_mip3_p4.key);
    CHECK(k_nomip.key != k_mip6_p4.key);
    CHECK(k_mip3_p4.key != k_mip6_p4.key);
    CHECK(k_mip6_p4.key != k_mip6_p9.key);
  }
}

void RefSwapBytesSdk(rex::xenos::Endian endian, void* dst, const void* src, size_t len) {
  if (len == 0u) {
    return;
  }
  switch (endian) {
    case rex::xenos::Endian::kNone:
      std::memcpy(dst, src, len);
      return;
    case rex::xenos::Endian::k8in16: {
      const size_t aligned = len & ~size_t(1u);
      if (aligned != 0u) {
        rex::xenos::CopySwapBlock(endian, dst, src, aligned);
      }
      if (aligned < len) {
        static_cast<uint8_t*>(dst)[aligned] = static_cast<const uint8_t*>(src)[aligned];
      }
      return;
    }
    case rex::xenos::Endian::k8in32: {
      const size_t aligned = len & ~size_t(3u);
      if (aligned != 0u) {
        rex::xenos::CopySwapBlock(endian, dst, src, aligned);
      }
      if (aligned < len) {
        std::memcpy(static_cast<uint8_t*>(dst) + aligned,
                    static_cast<const uint8_t*>(src) + aligned, len - aligned);
      }
      return;
    }
    case rex::xenos::Endian::k16in32: {
      const size_t words = len / 4u;
      const size_t aligned = words * 4u;
      if (words != 0u) {
        rex::memory::copy_and_swap_16_in_32_unaligned(dst, src, words);
      }
      if (aligned < len) {
        std::memcpy(static_cast<uint8_t*>(dst) + aligned,
                    static_cast<const uint8_t*>(src) + aligned, len - aligned);
      }
      return;
    }
    default:
      std::memcpy(dst, src, len);
      return;
  }
}

void FillDeterministicPattern(std::vector<uint8_t>& buf, uint32_t seed) {
  uint32_t state = seed ^ 0x9E3779B9u;
  for (size_t i = 0u; i < buf.size(); ++i) {
    state ^= state << 13u;
    state ^= state >> 17u;
    state ^= state << 5u;
    buf[i] = static_cast<uint8_t>((state + static_cast<uint32_t>(i * 29u)) & 0xFFu);
  }
}

void TestCopySwapXenosBytesParity() {
  constexpr size_t kBufSize = 96u;
  constexpr size_t kCanaryBytes = 16u;
  std::vector<uint8_t> src_storage(kBufSize + 16u, 0u);
  FillDeterministicPattern(src_storage, 0x13572468u);

  const rex::xenos::Endian endians[] = {
      rex::xenos::Endian::kNone,
      rex::xenos::Endian::k8in16,
      rex::xenos::Endian::k8in32,
      rex::xenos::Endian::k16in32,
  };
  const size_t ptr_offsets[] = {0u, 1u, 2u, 3u, 5u, 7u};

  for (rex::xenos::Endian endian : endians) {
    for (size_t src_off : ptr_offsets) {
      for (size_t dst_off : ptr_offsets) {
        for (size_t len = 0u; len <= 67u; ++len) {
          std::vector<uint8_t> got_buf(kCanaryBytes + dst_off + len + kCanaryBytes, 0xA5u);
          std::vector<uint8_t> ref_buf(kCanaryBytes + dst_off + len + kCanaryBytes, 0xA5u);
          const uint8_t* s = src_storage.data() + src_off;
          uint8_t* g = got_buf.data() + kCanaryBytes + dst_off;
          uint8_t* r = ref_buf.data() + kCanaryBytes + dst_off;

          CopySwapXenosBytes(static_cast<uint32_t>(endian), g, s, len);
          RefSwapBytesSdk(endian, r, s, len);
          CHECK(got_buf == ref_buf);
        }
      }
    }
  }

  // Unknown endian mode falls back to verbatim copy, and in-place dst == src works safely.
  for (size_t len : {size_t(0u), size_t(1u), size_t(3u), size_t(7u), size_t(16u), size_t(35u)}) {
    std::vector<uint8_t> got(len, 0u);
    CopySwapXenosBytes(99u, got.data(), src_storage.data(), len);
    CHECK(len == 0u || std::memcmp(got.data(), src_storage.data(), len) == 0);

    {
      std::vector<uint8_t> inplace_unknown(src_storage.begin(), src_storage.begin() + len);
      std::vector<uint8_t> expected_unknown(src_storage.begin(), src_storage.begin() + len);
      CopySwapXenosBytes(99u, inplace_unknown.data(), inplace_unknown.data(), len);
      CHECK(inplace_unknown == expected_unknown);
    }

    for (rex::xenos::Endian endian : endians) {
      std::vector<uint8_t> inplace(src_storage.begin(), src_storage.begin() + len);
      std::vector<uint8_t> expected(len, 0u);
      RefSwapBytesSdk(endian, expected.data(), src_storage.data(), len);
      CopySwapXenosBytes(static_cast<uint32_t>(endian), inplace.data(), inplace.data(), len);
      CHECK(inplace == expected);
    }
  }
}

void TestUntile2DFastDifferentialParity() {
  struct FormatSpec {
    rex::xenos::TextureFormat fmt;
    uint32_t bpb_log2;
    uint32_t bpb;
  };
  const FormatSpec formats[] = {
      {rex::xenos::TextureFormat::k_8, 0u, 1u},
      {rex::xenos::TextureFormat::k_8_8, 1u, 2u},
      {rex::xenos::TextureFormat::k_8_8_8_8, 2u, 4u},
      {rex::xenos::TextureFormat::k_DXT1, 3u, 8u},
      {rex::xenos::TextureFormat::k_DXT4_5, 4u, 16u},
  };
  const rex::xenos::Endian all_endians[] = {
      rex::xenos::Endian::kNone,
      rex::xenos::Endian::k8in16,
      rex::xenos::Endian::k8in32,
      rex::xenos::Endian::k16in32,
  };
  auto is_valid_endian_for_bpb = [](uint32_t bpb, rex::xenos::Endian e) -> bool {
    if (e == rex::xenos::Endian::k8in16) {
      return bpb >= 2u;
    }
    if (e == rex::xenos::Endian::k8in32 || e == rex::xenos::Endian::k16in32) {
      return bpb >= 4u;
    }
    return true;
  };

  auto ref_untile_2d = [](const rex::xenos::FormatInfo* fmt_info, rex::xenos::Endian endian,
                          uint8_t* dst, const uint8_t* src, uint32_t off_x, uint32_t off_y,
                          uint32_t w_blk, uint32_t h_blk, uint32_t pitch_blk) {
    rex::xenos::UntileRegion region{};
    region.offset_x = off_x;
    region.offset_y = off_y;
    region.width = w_blk;
    region.height = h_blk;
    region.input_pitch = pitch_blk;
    region.output_pitch = w_blk;
    region.input_format_info = fmt_info;
    region.output_format_info = fmt_info;
    region.copy_callback = [endian](void* d, const void* s, size_t len) {
      RefSwapBytesSdk(endian, d, s, len);
    };
    rex::xenos::Untile(dst, src, &region);
  };

  // 1) Guard checks + direct Untile2DBlocksFast vs rex::xenos::Untile with non-zero offsets & padded stride.
  {
    uint8_t dummy[64]{};
    CHECK(!Untile2DBlocksFast(5u, 0u, dummy, 16u, dummy, 0u, 0u, 4u, 4u, 32u));
    CHECK(Untile2DBlocksFast(2u, 0u, nullptr, 0u, nullptr, 0u, 0u, 0u, 4u, 32u));
    CHECK(Untile2DBlocksFast(2u, 0u, nullptr, 0u, nullptr, 0u, 0u, 4u, 0u, 32u));
    CHECK(!Untile2DBlocksFast(2u, 0u, nullptr, 16u, dummy, 0u, 0u, 4u, 4u, 32u));
    CHECK(!Untile2DBlocksFast(2u, 0u, dummy, 16u, nullptr, 0u, 0u, 4u, 4u, 32u));
    // dst_row_bytes < width * bpb must be rejected.
    CHECK(!Untile2DBlocksFast(2u, 0u, dummy, 15u, dummy, 0u, 0u, 4u, 1u, 32u));
    CHECK(!Untile2DBlocksFast(4u, 0u, dummy, 31u, dummy, 0u, 0u, 2u, 1u, 32u));
    // input_pitch == 0 must be rejected.
    CHECK(!Untile2DBlocksFast(2u, 0u, dummy, 16u, dummy, 0u, 0u, 4u, 1u, 0u));
    // offset_x + width or offset_y + height uint32_t wraparound must be rejected.
    CHECK(!Untile2DBlocksFast(2u, 0u, dummy, 32u, dummy, 0xFFFFFFFCu, 0u, 8u, 1u, 32u));
    CHECK(!Untile2DBlocksFast(2u, 0u, dummy, 16u, dummy, 0u, 0xFFFFFFFCu, 4u, 8u, 32u));
    // offset_x + width exceeding rounded pitch_tiles * 32 must be rejected.
    CHECK(!Untile2DBlocksFast(2u, 0u, dummy, 64u, dummy, 24u, 0u, 16u, 1u, 32u));
    CHECK(!Untile2DBlocksFast(0u, 0u, dummy, 33u, dummy, 0u, 0u, 33u, 1u, 32u));
    CHECK(!Untile2DBlocksFast(0u, 0u, dummy, 33u, dummy, 32u, 0u, 33u, 1u, 40u));
    // Large-pitch / large-offset uint32_t overflow (max_macro_idx >= 1 << (21 - bpb_log2)).
    CHECK(!Untile2DBlocksFast(4u, 0u, dummy, 16u, dummy, 0u, 2048u, 1u, 1u, 65536u));
    CHECK(!Untile2DBlocksFast(2u, 0u, dummy, 4u, dummy, 0u, 2048u, 1u, 1u, 262144u));
    CHECK(!Untile2DBlocksFast(0u, 0u, dummy, 1u, dummy, 0u, 2048u, 1u, 1u, 1048576u));
    CHECK(!Untile2DBlocksFast(0u, 0u, dummy, 1u, dummy, 0u, 32u, 1u, 1u, 0xFFFFFFFFu));

    // Non-multiple-of-32 input_pitch parity directly against rex::xenos::GetTiledOffset2D
    // across all bpb_log2 in {0..4}.
    for (const FormatSpec& fs : formats) {
      constexpr uint32_t kNonAlignedPitch = 40u;  // rounds up to 2 macro-tile columns (64 blocks)
      constexpr uint32_t kOffX = 5u;
      constexpr uint32_t kOffY = 7u;
      constexpr uint32_t kW = 45u;
      constexpr uint32_t kH = 39u;
      const uint32_t ub = rex::xenos::GetTiledAddressUpperBound2D(
          kOffX + kW, kOffY + kH, kNonAlignedPitch, fs.bpb_log2);
      std::vector<uint8_t> src(ub, 0u);
      FillDeterministicPattern(src, 0x5100u + fs.bpb_log2 * 131u);
      for (rex::xenos::Endian e : all_endians) {
        if (!is_valid_endian_for_bpb(fs.bpb, e)) {
          continue;
        }
        const size_t row_bytes = static_cast<size_t>(kW) * fs.bpb;
        std::vector<uint8_t> ref(static_cast<size_t>(kH) * row_bytes, 0x55u);
        for (uint32_t y = 0u; y < kH; ++y) {
          for (uint32_t x = 0u; x < kW; ++x) {
            const int32_t tiled_off = rex::xenos::GetTiledOffset2D(
                static_cast<int32_t>(kOffX + x), static_cast<int32_t>(kOffY + y),
                kNonAlignedPitch, fs.bpb_log2);
            CHECK(tiled_off >= 0 && static_cast<uint32_t>(tiled_off) + fs.bpb <= ub);
            RefSwapBytesSdk(e, ref.data() + static_cast<size_t>(y) * row_bytes +
                                   static_cast<size_t>(x) * fs.bpb,
                            src.data() + static_cast<uint32_t>(tiled_off), fs.bpb);
          }
        }
        std::vector<uint8_t> fast(static_cast<size_t>(kH) * row_bytes, 0xAAu);
        CHECK(Untile2DBlocksFast(fs.bpb_log2, static_cast<uint32_t>(e), fast.data(), row_bytes,
                                 src.data(), kOffX, kOffY, kW, kH, kNonAlignedPitch));
        CHECK(fast == ref);
      }
    }

    struct OffsetCase {
      uint32_t off_x;
      uint32_t off_y;
      uint32_t w;
      uint32_t h;
      uint32_t pitch;
    };
    const OffsetCase off_cases[] = {
        {0u, 0u, 13u, 17u, 32u},
        {16u, 0u, 16u, 16u, 32u},
        {0u, 16u, 8u, 16u, 32u},
        {8u, 4u, 9u, 11u, 32u},
        {4u, 12u, 37u, 29u, 64u},
    };
    for (const FormatSpec& fs : formats) {
      const rex::xenos::FormatInfo* fi = rex::xenos::FormatInfo::Get(fs.fmt);
      CHECK(fi != nullptr);
      for (const OffsetCase& oc : off_cases) {
        const uint32_t ub = rex::xenos::GetTiledAddressUpperBound2D(
            oc.off_x + oc.w, oc.off_y + oc.h, oc.pitch, fs.bpb_log2);
        std::vector<uint8_t> src(ub, 0u);
        FillDeterministicPattern(src, 0x2000u + fs.bpb * 31u + oc.off_x * 7u + oc.off_y * 13u);
        for (rex::xenos::Endian e : all_endians) {
          if (!is_valid_endian_for_bpb(fs.bpb, e)) {
            continue;
          }
          const size_t tight_row = static_cast<size_t>(oc.w) * fs.bpb;
          const size_t pad_row = tight_row + 13u;
          std::vector<uint8_t> ref(static_cast<size_t>(oc.h) * tight_row, 0x55u);
          std::vector<uint8_t> fast_tight(static_cast<size_t>(oc.h) * tight_row, 0xAAu);
          std::vector<uint8_t> fast_padded(static_cast<size_t>(oc.h) * pad_row, 0xCCu);

          ref_untile_2d(fi, e, ref.data(), src.data(), oc.off_x, oc.off_y, oc.w, oc.h, oc.pitch);
          CHECK(Untile2DBlocksFast(fs.bpb_log2, static_cast<uint32_t>(e), fast_tight.data(),
                                   tight_row, src.data(), oc.off_x, oc.off_y, oc.w, oc.h,
                                   oc.pitch));
          CHECK(fast_tight == ref);

          CHECK(Untile2DBlocksFast(fs.bpb_log2, static_cast<uint32_t>(e), fast_padded.data(),
                                   pad_row, src.data(), oc.off_x, oc.off_y, oc.w, oc.h, oc.pitch));
          for (uint32_t y = 0u; y < oc.h; ++y) {
            const uint8_t* got_row = fast_padded.data() + static_cast<size_t>(y) * pad_row;
            const uint8_t* ref_row = ref.data() + static_cast<size_t>(y) * tight_row;
            CHECK(std::memcmp(got_row, ref_row, tight_row) == 0);
            for (size_t p = tight_row; p < pad_row; ++p) {
              CHECK(got_row[p] == 0xCCu);
            }
          }
        }
      }
    }
  }

  // 2) End-to-end DecodeGuestTextureMip0 vs rex::xenos::Untile across all 5 bpb x all valid
  //    endians x small/non-pow2 and multi-macro-tile dimensions.
  {
    struct DimCase {
      uint32_t w;
      uint32_t h;
    };
    const DimCase dims[] = {
        {13u, 17u},
        {36u, 28u},
        {100u, 68u},
        {160u, 160u},
        {256u, 128u},
        {260u, 260u},
    };
    for (const FormatSpec& fs : formats) {
      const rex::xenos::FormatInfo* fi = rex::xenos::FormatInfo::Get(fs.fmt);
      CHECK(fi != nullptr);
      for (const DimCase& dc : dims) {
        const uint32_t pitch_div_32 = (dc.w + 31u) / 32u;
        const uint32_t w_blk = (dc.w + fi->block_width - 1u) / fi->block_width;
        const uint32_t h_blk = (dc.h + fi->block_height - 1u) / fi->block_height;
        const uint32_t guest_pitch_blk =
            ((pitch_div_32 * 32u + fi->block_width - 1u) / fi->block_width + 31u) & ~31u;
        const uint32_t ub =
            rex::xenos::GetTiledAddressUpperBound2D(w_blk, h_blk, guest_pitch_blk, fs.bpb_log2);
        constexpr uint32_t kBasePage = 1u;
        constexpr uint32_t kPhysBase = kBasePage << 12u;
        std::vector<uint8_t> phys_mem(static_cast<size_t>(kPhysBase) + ub, 0u);
        FillDeterministicPattern(phys_mem, 0x7000u + fs.bpb * 97u + dc.w * 11u + dc.h * 5u);

        for (rex::xenos::Endian e : all_endians) {
          if (!is_valid_endian_for_bpb(fs.bpb, e)) {
            continue;
          }
          rex::xenos::TextureFetch f =
              MakeBase2DFetch(fs.fmt, dc.w, dc.h, pitch_div_32, true, e, kBasePage);
          uint32_t d[6]{};
          PackFetch(f, d);

          TextureUploadCmd upload;
          CHECK(DecodeGuestTextureMip0(d, phys_mem.data(), phys_mem.size(), &upload));
          const size_t expected_bytes = static_cast<size_t>(w_blk) * h_blk * fs.bpb;
          CHECK(upload.pixels.size() == expected_bytes);

          std::vector<uint8_t> expected(expected_bytes, 0u);
          ref_untile_2d(fi, e, expected.data(), phys_mem.data() + kPhysBase, 0u, 0u, w_blk, h_blk,
                        guest_pitch_blk);
          CHECK(upload.pixels == expected);
        }
      }
    }
  }

  // 3) Packed mip chains (packed_mips = 1) verifying non-zero (offset_x, offset_y) tail offsets
  //    across all 5 block sizes.
  {
    uint32_t nonzero_packed_levels_tested = 0u;
    for (const FormatSpec& fs : formats) {
      const rex::xenos::FormatInfo* fi = rex::xenos::FormatInfo::Get(fs.fmt);
      CHECK(fi != nullptr);
      const rex::xenos::Endian endian =
          (fs.bpb == 1u) ? rex::xenos::Endian::kNone
                         : ((fs.bpb == 2u) ? rex::xenos::Endian::k8in16
                                           : ((fs.bpb == 4u) ? rex::xenos::Endian::k8in32
                                                             : rex::xenos::Endian::k16in32));
      constexpr uint32_t kW = 128u;
      constexpr uint32_t kH = 64u;
      constexpr uint32_t kMaxLevel = 6u;
      constexpr uint32_t kBasePage = 1u;
      constexpr uint32_t kPhysBase = kBasePage << 12u;

      const rex::xenos::GuestTextureLayout layout = rex::xenos::GetGuestTextureLayout(
          rex::xenos::DataDimension::k2DOrStacked, kW / 32u, kW, kH, 1u, true, fs.fmt, true, true,
          kMaxLevel);
      CHECK(layout.max_level == kMaxLevel);
      const uint32_t base_ub = rex::xenos::GetTiledAddressUpperBound2D(
          (kW + fi->block_width - 1u) / fi->block_width,
          (kH + fi->block_height - 1u) / fi->block_height,
          layout.base.row_pitch_bytes / fs.bpb, fs.bpb_log2);
      const uint32_t mip_page = kBasePage + ((base_ub + 4095u) >> 12u) + 1u;
      const uint32_t mip_phys_base = mip_page << 12u;

      std::vector<uint8_t> phys_mem(
          static_cast<size_t>(mip_phys_base) + layout.mips_total_extent_bytes, 0u);
      FillDeterministicPattern(phys_mem, 0xB000u + fs.bpb * 53u);

      rex::xenos::TextureFetch f =
          MakeBase2DFetch(fs.fmt, kW, kH, kW / 32u, true, endian, kBasePage);
      f.packed_mips = 1u;
      f.mip_address = mip_page;
      f.mip_min_level = 0u;
      f.mip_max_level = kMaxLevel;
      uint32_t d[6]{};
      PackFetch(f, d);

      TextureUploadCmd upload;
      CHECK(DecodeGuestTextureMip0(d, phys_mem.data(), phys_mem.size(), &upload));
      CHECK(upload.mip_count == kMaxLevel + 1u);
      CHECK(upload.mips.size() == kMaxLevel + 1u);

      for (uint32_t level = 0u; level <= kMaxLevel; ++level) {
        const uint32_t mw = (kW >> level) > 0u ? (kW >> level) : 1u;
        const uint32_t mh = (kH >> level) > 0u ? (kH >> level) : 1u;
        const uint32_t mw_blk = (mw + fi->block_width - 1u) / fi->block_width;
        const uint32_t mh_blk = (mh + fi->block_height - 1u) / fi->block_height;
        uint32_t px_blk = 0u;
        uint32_t py_blk = 0u;
        uint32_t pz = 0u;
        const uint8_t* lvl_src = nullptr;
        uint32_t lvl_pitch_blk = 0u;
        if (level == 0u) {
          lvl_src = phys_mem.data() + kPhysBase;
          lvl_pitch_blk = layout.base.row_pitch_bytes / fs.bpb;
        } else {
          const uint32_t guest_lvl = (level < layout.packed_level) ? level : layout.packed_level;
          lvl_src = phys_mem.data() + mip_phys_base + layout.mip_offsets_bytes[guest_lvl];
          lvl_pitch_blk = layout.mips[guest_lvl].row_pitch_bytes / fs.bpb;
          if (level >= layout.packed_level) {
            (void)rex::xenos::GetPackedMipOffset(kW, kH, 1u, fs.fmt, level, px_blk, py_blk, pz);
            if (px_blk != 0u || py_blk != 0u) {
              ++nonzero_packed_levels_tested;
            }
          }
        }
        std::vector<uint8_t> expected(static_cast<size_t>(mw_blk) * mh_blk * fs.bpb, 0u);
        ref_untile_2d(fi, endian, expected.data(), lvl_src, px_blk, py_blk, mw_blk, mh_blk,
                      lvl_pitch_blk);
        const auto& md = upload.mips[level];
        CHECK(md.width == mw && md.height == mh);
        CHECK(std::memcmp(upload.pixels.data() + md.data_offset, expected.data(),
                          expected.size()) == 0);
      }
    }
    CHECK(nonzero_packed_levels_tested > 0u);
  }

  // 4) Tiled Cube Map (6 faces) + packed mip chain vs rex::xenos::Untile.
  {
    const FormatSpec cube_specs[] = {
        {rex::xenos::TextureFormat::k_8_8_8_8, 2u, 4u},
        {rex::xenos::TextureFormat::k_DXT1, 3u, 8u},
    };
    const rex::xenos::Endian cube_endians[] = {
        rex::xenos::Endian::k8in32,
        rex::xenos::Endian::k8in16,
    };
    for (size_t idx = 0u; idx < 2u; ++idx) {
      const FormatSpec& fs = cube_specs[idx];
      const rex::xenos::Endian endian = cube_endians[idx];
      const rex::xenos::FormatInfo* fi = rex::xenos::FormatInfo::Get(fs.fmt);
      CHECK(fi != nullptr);

      constexpr uint32_t kSize = 64u;
      constexpr uint32_t kMaxLevel = 5u;
      constexpr uint32_t kBasePage = 1u;
      constexpr uint32_t kPhysBase = kBasePage << 12u;

      const rex::xenos::GuestTextureLayout layout = rex::xenos::GetGuestTextureLayout(
          rex::xenos::DataDimension::kCube, kSize / 32u, kSize, kSize, 6u, true, fs.fmt, true, true,
          kMaxLevel);
      CHECK(layout.max_level == kMaxLevel);
      const uint32_t mip_page =
          kBasePage + ((layout.base.level_data_extent_bytes + 4095u) >> 12u) + 2u;
      const uint32_t mip_phys_base = mip_page << 12u;

      std::vector<uint8_t> phys_mem(
          static_cast<size_t>(mip_phys_base) + layout.mips_total_extent_bytes, 0u);
      FillDeterministicPattern(phys_mem, 0xD000u + static_cast<uint32_t>(idx) * 199u);

      rex::xenos::TextureFetch f =
          MakeBase2DFetch(fs.fmt, kSize, kSize, kSize / 32u, true, endian, kBasePage);
      f.dimension = rex::xenos::DataDimension::kCube;
      f.size_2d.stack_depth = 5u;  // 6 faces - 1
      f.packed_mips = 1u;
      f.mip_address = mip_page;
      f.mip_min_level = 0u;
      f.mip_max_level = kMaxLevel;
      uint32_t d[6]{};
      PackFetch(f, d);

      TextureUploadCmd upload;
      CHECK(DecodeGuestTextureMip0(d, phys_mem.data(), phys_mem.size(), &upload));
      CHECK(upload.dimension == NativeTextureDimension::kCube);
      CHECK(upload.depth_or_layers == 6u);
      CHECK(upload.mip_count == kMaxLevel + 1u);

      for (uint32_t level = 0u; level <= kMaxLevel; ++level) {
        const uint32_t ms = (kSize >> level) > 0u ? (kSize >> level) : 1u;
        const uint32_t ms_blk = (ms + fi->block_width - 1u) / fi->block_width;
        uint32_t px_blk = 0u;
        uint32_t py_blk = 0u;
        uint32_t pz = 0u;
        const uint8_t* lvl_src = nullptr;
        uint32_t lvl_pitch_blk = 0u;
        uint32_t face_stride = 0u;
        if (level == 0u) {
          lvl_src = phys_mem.data() + kPhysBase;
          lvl_pitch_blk = layout.base.row_pitch_bytes / fs.bpb;
          face_stride = layout.base.array_layer_stride_bytes;
        } else {
          const uint32_t guest_lvl = (level < layout.packed_level) ? level : layout.packed_level;
          lvl_src = phys_mem.data() + mip_phys_base + layout.mip_offsets_bytes[guest_lvl];
          lvl_pitch_blk = layout.mips[guest_lvl].row_pitch_bytes / fs.bpb;
          face_stride = layout.mips[guest_lvl].array_layer_stride_bytes;
          if (level >= layout.packed_level) {
            (void)rex::xenos::GetPackedMipOffset(kSize, kSize, 1u, fs.fmt, level, px_blk, py_blk,
                                                 pz);
          }
        }
        const auto& md = upload.mips[level];
        CHECK(md.width == ms && md.height == ms && md.depth_or_layers == 6u);
        const size_t face_out_bytes = static_cast<size_t>(ms_blk) * ms_blk * fs.bpb;
        CHECK(md.slice_pitch_bytes == face_out_bytes);
        std::vector<uint8_t> expected(face_out_bytes, 0u);
        for (uint32_t face = 0u; face < 6u; ++face) {
          ref_untile_2d(fi, endian, expected.data(),
                        lvl_src + static_cast<size_t>(face) * face_stride, px_blk, py_blk, ms_blk,
                        ms_blk, lvl_pitch_blk);
          const uint8_t* got_face =
              upload.pixels.data() + md.data_offset + static_cast<size_t>(face) * face_out_bytes;
          CHECK(std::memcmp(got_face, expected.data(), face_out_bytes) == 0);
        }
      }
    }
  }
}

void TestTile2DBlocksFastAndPackers() {
  // 1) Tile2DBlocksFast <-> Untile2DBlocksFast round-trip across 1x1, 64x64, non-pow2, and
  //    1280x720, across bpb_log2 0..4 and endian modes 0..3.
  {
    struct DimCase {
      uint32_t w;
      uint32_t h;
      uint32_t pitch;
    };
    const DimCase all_bpb_dims[] = {
        {1u, 1u, 32u},
        {64u, 64u, 64u},
        {37u, 29u, 40u},
    };
    for (uint32_t bpb_log2 = 0u; bpb_log2 <= 4u; ++bpb_log2) {
      const uint32_t bpb = 1u << bpb_log2;
      for (const DimCase& dc : all_bpb_dims) {
        const size_t tight_row = static_cast<size_t>(dc.w) * bpb;
        const size_t pad_row = tight_row + 7u;
        const uint32_t ub =
            rex::xenos::GetTiledAddressUpperBound2D(dc.w, dc.h, dc.pitch, bpb_log2);
        std::vector<uint8_t> src(static_cast<size_t>(dc.h) * pad_row, 0xCCu);
        for (uint32_t y = 0u; y < dc.h; ++y) {
          for (size_t i = 0u; i < tight_row; ++i) {
            src[static_cast<size_t>(y) * pad_row + i] =
                static_cast<uint8_t>(((y * 73u + i * 19u + bpb * 7u) ^ 0x5Au) & 0xFFu);
          }
        }
        for (uint32_t endian_mode = 0u; endian_mode <= 3u; ++endian_mode) {
          std::vector<uint8_t> tiled(ub, 0xEEu);
          CHECK(Tile2DBlocksFast(bpb_log2, endian_mode, tiled.data(), tiled.size(), src.data(),
                                 pad_row, dc.w, dc.h, dc.pitch));
          std::vector<uint8_t> untiled(static_cast<size_t>(dc.h) * tight_row, 0xAAu);
          CHECK(Untile2DBlocksFast(bpb_log2, endian_mode, untiled.data(), tight_row, tiled.data(),
                                   0u, 0u, dc.w, dc.h, dc.pitch));
          for (uint32_t y = 0u; y < dc.h; ++y) {
            CHECK(std::memcmp(untiled.data() + static_cast<size_t>(y) * tight_row,
                              src.data() + static_cast<size_t>(y) * pad_row, tight_row) == 0);
          }
        }
      }
    }

    // Full 1280x720 round-trip at bpb_log2=2 (4 bytes/texel) across all 4 endian modes.
    {
      constexpr uint32_t kW = 1280u;
      constexpr uint32_t kH = 720u;
      constexpr size_t kRow = static_cast<size_t>(kW) * 4u;
      const uint32_t ub = rex::xenos::GetTiledAddressUpperBound2D(kW, kH, kW, 2u);
      std::vector<uint8_t> src(static_cast<size_t>(kH) * kRow, 0u);
      for (size_t i = 0u; i < src.size(); ++i) {
        src[i] = static_cast<uint8_t>((i * 131u + (i >> 8u) * 17u) & 0xFFu);
      }
      std::vector<uint8_t> tiled(ub, 0u);
      std::vector<uint8_t> untiled(src.size(), 0u);
      for (uint32_t endian_mode = 0u; endian_mode <= 3u; ++endian_mode) {
        CHECK(Tile2DBlocksFast(2u, endian_mode, tiled.data(), tiled.size(), src.data(), kRow, kW,
                               kH, kW));
        CHECK(Untile2DBlocksFast(2u, endian_mode, untiled.data(), kRow, tiled.data(), 0u, 0u, kW,
                                 kH, kW));
        CHECK(untiled == src);
      }
    }

    // Tile2DBlocksFast bounds & overflow rejection guards.
    {
      uint8_t dummy[256]{};
      CHECK(Tile2DBlocksFast(2u, 0u, nullptr, 0u, nullptr, 0u, 0u, 4u, 32u));
      CHECK(Tile2DBlocksFast(2u, 0u, nullptr, 0u, nullptr, 0u, 4u, 0u, 32u));
      CHECK(!Tile2DBlocksFast(5u, 0u, dummy, sizeof(dummy), dummy, 16u, 4u, 4u, 32u));
      CHECK(!Tile2DBlocksFast(2u, 4u, dummy, sizeof(dummy), dummy, 16u, 4u, 4u, 32u));
      CHECK(!Tile2DBlocksFast(2u, 0u, nullptr, sizeof(dummy), dummy, 16u, 4u, 4u, 32u));
      CHECK(!Tile2DBlocksFast(2u, 0u, dummy, sizeof(dummy), nullptr, 16u, 4u, 4u, 32u));
      CHECK(!Tile2DBlocksFast(2u, 0u, dummy, sizeof(dummy), dummy, 15u, 4u, 1u, 32u));
      CHECK(!Tile2DBlocksFast(2u, 0u, dummy, sizeof(dummy), dummy, 16u, 4u, 1u, 0u));
      CHECK(!Tile2DBlocksFast(0u, 0u, dummy, sizeof(dummy), dummy, 33u, 33u, 1u, 32u));
      const uint32_t ub_4x4 = rex::xenos::GetTiledAddressUpperBound2D(4u, 4u, 32u, 2u);
      std::vector<uint8_t> exact_tiled(ub_4x4, 0u);
      CHECK(!Tile2DBlocksFast(2u, 0u, exact_tiled.data(), ub_4x4 - 1u, dummy, 16u, 4u, 4u, 32u));
      CHECK(Tile2DBlocksFast(2u, 0u, exact_tiled.data(), ub_4x4, dummy, 16u, 4u, 4u, 32u));
      // Overflow guards.
      CHECK(!Tile2DBlocksFast(4u, 0u, dummy, sizeof(dummy), dummy, 16u, 1u, 2049u, 65536u));
      CHECK(!Tile2DBlocksFast(2u, 0u, dummy, sizeof(dummy), dummy, 4u, 1u, 2049u, 262144u));
      CHECK(!Tile2DBlocksFast(0u, 0u, dummy, sizeof(dummy), dummy, 1u, 1u, 33u, 0xFFFFFFFFu));
      CHECK(!Tile2DBlocksFast(0u, 0u, dummy, sizeof(dummy), dummy, 1u, 1u, 1u, 0xFFFFFFFFu));
      CHECK(!Tile2DBlocksFast(2u, 0u, dummy, sizeof(dummy), dummy, 4u, 1u, 1u, 0xFFFFFFE1u));
    }
  }

  // 2) PackRgba8ToXenosArgb8888Tiled: verify guest RAM layout matches savemenu_ConvertTextureToBmp24
  //    (gfx_UntileTextureLevelCore -> big-endian [A, R, G, B]) AND DecodeGuestTextureMip0
  //    (Untile2DBlocksFast(2, 2 /*k8in32*/) -> host 0xAARRGGBB = [B, G, R, A] with BGRA swizzle).
  {
    struct PackCase {
      uint32_t w;
      uint32_t h;
    };
    const PackCase cases[] = {
        {1u, 1u},
        {37u, 29u},
        {64u, 64u},
        {1280u, 720u},
    };
    for (const PackCase& pc : cases) {
      const uint32_t pitch_aligned = (pc.w + 31u) & ~31u;
      const size_t tiled_bytes = ComputeXenosArgb8888TiledBytes(pc.w, pc.h);
      CHECK(tiled_bytes ==
            rex::xenos::GetTiledAddressUpperBound2D(pc.w, pc.h, pitch_aligned, 2u));
      std::vector<uint8_t> rgba(static_cast<size_t>(pc.w) * pc.h * 4u, 0u);
      for (uint32_t y = 0u; y < pc.h; ++y) {
        for (uint32_t x = 0u; x < pc.w; ++x) {
          const size_t idx = (static_cast<size_t>(y) * pc.w + x) * 4u;
          rgba[idx + 0u] = static_cast<uint8_t>((x * 3u + y * 5u + 11u) & 0xFFu);   // R
          rgba[idx + 1u] = static_cast<uint8_t>((x * 7u + y * 13u + 23u) & 0xFFu);  // G
          rgba[idx + 2u] = static_cast<uint8_t>((x * 17u + y * 29u + 37u) & 0xFFu); // B
          rgba[idx + 3u] = static_cast<uint8_t>((x ^ y ^ 0xA5u) & 0xFFu);           // A
        }
      }

      std::vector<uint8_t> tiled(tiled_bytes, 0xCCu);
      CHECK(!PackRgba8ToXenosArgb8888Tiled(rgba.data(), pc.w, pc.h, tiled.data(),
                                           tiled_bytes - 1u));
      CHECK(PackRgba8ToXenosArgb8888Tiled(rgba.data(), pc.w, pc.h, tiled.data(), tiled.size()));

      // A) Untile raw bytes without swap (exact match to gfx_UntileTextureLevelCore in
      //    savemenu_ConvertTextureToBmp24): bytes in guest RAM are [A, R, G, B].
      std::vector<uint8_t> raw_linear(rgba.size(), 0u);
      CHECK(Untile2DBlocksFast(2u, 0u, raw_linear.data(), static_cast<size_t>(pc.w) * 4u,
                               tiled.data(), 0u, 0u, pc.w, pc.h, pitch_aligned));
      // B) Untile with k8in32 (endian_mode=2): recovers host uint32_t 0xAARRGGBB ([B, G, R, A]).
      std::vector<uint8_t> swapped_linear(rgba.size(), 0u);
      CHECK(Untile2DBlocksFast(2u, 2u, swapped_linear.data(), static_cast<size_t>(pc.w) * 4u,
                               tiled.data(), 0u, 0u, pc.w, pc.h, pitch_aligned));
      for (size_t px = 0u; px < static_cast<size_t>(pc.w) * pc.h; ++px) {
        const uint8_t r = rgba[px * 4u + 0u];
        const uint8_t g = rgba[px * 4u + 1u];
        const uint8_t b = rgba[px * 4u + 2u];
        const uint8_t a = rgba[px * 4u + 3u];
        // savemenu_ConvertTextureToBmp24 reads B=byte[3], G=byte[2], R=byte[1], A=byte[0].
        CHECK(raw_linear[px * 4u + 0u] == a);
        CHECK(raw_linear[px * 4u + 1u] == r);
        CHECK(raw_linear[px * 4u + 2u] == g);
        CHECK(raw_linear[px * 4u + 3u] == b);
        // k8in32 untile yields host LE [B, G, R, A] (0xAARRGGBB).
        CHECK(swapped_linear[px * 4u + 0u] == b);
        CHECK(swapped_linear[px * 4u + 1u] == g);
        CHECK(swapped_linear[px * 4u + 2u] == r);
        CHECK(swapped_linear[px * 4u + 3u] == a);
      }

      // C) For 64x64, also verify end-to-end DecodeGuestTextureMip0 round-trip with 0x18280186
      //    (k_8_8_8_8, tiled=1, k8in32, swizzle=(B, G, R, A)).
      if (pc.w == 64u && pc.h == 64u) {
        rex::xenos::TextureFetch f = MakeBase2DFetch(
            rex::xenos::TextureFormat::k_8_8_8_8, 64u, 64u, 2u, true, rex::xenos::Endian::k8in32,
            0u);
        f.swizzle = REXGPU_SWIZZLE(B, G, R, A);
        uint32_t dwords[6]{};
        PackFetch(f, dwords);
        TextureUploadCmd upload;
        DecodedTextureInfo info;
        CHECK(DecodeGuestTextureMip0(dwords, tiled.data(), tiled.size(), &upload, &info));
        CHECK(upload.pixels == swapped_linear);
        CHECK(info.swizzle[0] == 2u && info.swizzle[1] == 1u && info.swizzle[2] == 0u &&
              info.swizzle[3] == 3u);
      }
    }

    // Invalid/overflow guards for PackRgba8ToXenosArgb8888Tiled and ComputeXenosArgb8888TiledBytes.
    uint8_t dummy[16]{};
    CHECK(!PackRgba8ToXenosArgb8888Tiled(nullptr, 4u, 4u, dummy, sizeof(dummy)));
    CHECK(!PackRgba8ToXenosArgb8888Tiled(dummy, 4u, 4u, nullptr, sizeof(dummy)));
    CHECK(!PackRgba8ToXenosArgb8888Tiled(dummy, 0u, 4u, dummy, sizeof(dummy)));
    CHECK(!PackRgba8ToXenosArgb8888Tiled(dummy, 4u, 0u, dummy, sizeof(dummy)));
    CHECK(!PackRgba8ToXenosArgb8888Tiled(dummy, 0xFFFFFFFFu, 1u, dummy, sizeof(dummy)));
    CHECK(!PackRgba8ToXenosArgb8888Tiled(dummy, 65536u, 65536u, dummy, sizeof(dummy)));
    CHECK(ComputeXenosArgb8888TiledBytes(0u, 64u) == 0u);
    CHECK(ComputeXenosArgb8888TiledBytes(64u, 0u) == 0u);
    CHECK(ComputeXenosArgb8888TiledBytes(0xFFFFFFFFu, 1u) == 0u);
    CHECK(ComputeXenosArgb8888TiledBytes(65536u, 65536u) == 0u);
  }

  // 3) PackR32FloatToXenosBe32: host float -> big-endian u32 matching PPC *(float*)locked_ptr.
  {
    static_assert(PackR32FloatToXenosBe32(0.0f) == 0x00000000u);
    static_assert(PackR32FloatToXenosBe32(1.0f) == 0x0000803Fu);
    static_assert(PackR32FloatToXenosBe32(0.5f) == 0x0000003Fu);
    const float samples[] = {0.0f, -0.0f, 1.0f, 0.5f, -1.5f, 0.1234567f, 1e-30f, 3.4e38f};
    for (float v : samples) {
      const uint32_t packed = PackR32FloatToXenosBe32(v);
      uint8_t bytes[4]{};
      std::memcpy(bytes, &packed, sizeof(bytes));
      const uint32_t expected_bits = std::bit_cast<uint32_t>(v);
      CHECK(bytes[0] == static_cast<uint8_t>((expected_bits >> 24u) & 0xFFu));
      CHECK(bytes[1] == static_cast<uint8_t>((expected_bits >> 16u) & 0xFFu));
      CHECK(bytes[2] == static_cast<uint8_t>((expected_bits >> 8u) & 0xFFu));
      CHECK(bytes[3] == static_cast<uint8_t>(expected_bits & 0xFFu));
      const uint32_t guest_read = rex::memory::load_and_swap<uint32_t>(bytes);
      CHECK(guest_read == expected_bits);
    }
  }
}

}  // namespace

int main() {
  TestDecodeLinearK8();
  TestDecodeTiledK8888();
  TestDecodeTiledDxt1();
  TestDecode16BitFormats();
  TestDescribeFormatMappingsAndKeys();
  TestDecodeInvalidAndOutOfBounds();
  TestDecodeHdrAndPackedAndCompressedExtFormats();
  TestDecodeCubeAnd3D();
  TestSignedSnormFormatsAndKeys();
  TestSignedCtx1OppositeSignInterpolation();
  TestSignedDxnAndDxt5aCpuDecode();
  TestMixedSignFormatsPromoteToFloat16();
  TestDecodePackedMip0AndPhysSize();
  TestDecodeMipmapChains();
  TestCopySwapXenosBytesParity();
  TestUntile2DFastDifferentialParity();
  TestTile2DBlocksFastAndPackers();
  if (g_failures != 0) {
    std::printf("FAILED: %d checks, %d failures\n", g_checks, g_failures);
    return 1;
  }
  std::printf("PASSED: %d checks, 0 failures\n", g_checks);
  return 0;
}
