// Host unit test for copyright-safe Jukebox splash art decoding & caching (src/doa4_jukebox_art.cpp).
// Uses purely synthetic data (zero copyrighted assets); verifies XPR2, XPR0, DXT1, XBE $$XTIMAGE,
// PNG round-trip through doa4::achievements::DecodePngRgba, and atomic file caching.
#include <array>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <string>
#include <string_view>
#include <vector>

#include "../../src/doa4_achievements.h"
#include "../../src/doa4_jukebox_art.h"

namespace {

int g_checks = 0;
int g_failures = 0;

void Check(bool cond, const char* expr, int line) {
  ++g_checks;
  if (!cond) {
    ++g_failures;
    std::fprintf(stderr, "FAIL line %d: %s\n", line, expr);
  }
}

#define CHECK(x) Check((x), #x, __LINE__)

namespace fs = std::filesystem;
using namespace doa4::jukebox_art;
using doa4::jukebox::Game;

void PutLe16(std::vector<uint8_t>& b, size_t off, uint16_t v) {
  b[off + 0] = static_cast<uint8_t>(v & 0xFFu);
  b[off + 1] = static_cast<uint8_t>((v >> 8) & 0xFFu);
}

void PutLe32(std::vector<uint8_t>& b, size_t off, uint32_t v) {
  b[off + 0] = static_cast<uint8_t>(v & 0xFFu);
  b[off + 1] = static_cast<uint8_t>((v >> 8) & 0xFFu);
  b[off + 2] = static_cast<uint8_t>((v >> 16) & 0xFFu);
  b[off + 3] = static_cast<uint8_t>((v >> 24) & 0xFFu);
}

void PutBe32(std::vector<uint8_t>& b, size_t off, uint32_t v) {
  b[off + 0] = static_cast<uint8_t>((v >> 24) & 0xFFu);
  b[off + 1] = static_cast<uint8_t>((v >> 16) & 0xFFu);
  b[off + 2] = static_cast<uint8_t>((v >> 8) & 0xFFu);
  b[off + 3] = static_cast<uint8_t>(v & 0xFFu);
}

size_t XenosTiledIndex(uint32_t x, uint32_t y, uint32_t w_aligned, uint32_t log2_bpp) {
  const uint32_t macro = ((x >> 5) + (y >> 5) * (w_aligned >> 5)) << (log2_bpp + 7u);
  const uint32_t micro = ((x & 7u) + ((y & 6u) << 2)) << log2_bpp;
  const uint32_t offset =
      macro + ((micro & ~15u) << 1) + (micro & 15u) + ((y & 8u) << (3u + log2_bpp));
  const uint32_t tiled_bytes = ((offset & ~511u) << 3) + ((offset & 448u) << 2) + (offset & 63u) +
                               ((y & 16u) << 7) + (((((y & 8u) >> 2) + (x >> 3)) & 3u) << 6);
  return static_cast<size_t>(tiled_bytes >> log2_bpp);
}

size_t OgXboxSwizzle(uint32_t x, uint32_t y, uint32_t w, uint32_t h) {
  uint32_t idx = 0u, bit = 1u, mx = w, my = h;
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
  return idx;
}

void TestArtPathsAndPngRoundTrip() {
  const fs::path base = fs::temp_directory_path() / "doa4_art_unit";
  CHECK(ArtFilePath({}, Game::kDoa4).empty());
  CHECK(ArtFilePath(base, Game::kCount).empty());
  CHECK(ArtFilePath(base, Game::kDoa4).filename() == "doa4.png");
  CHECK(ArtFilePath(base, Game::kDoa2u).filename() == "doa2u.png");
  CHECK(ArtFilePath(base, Game::kDoa3).filename() == "doa3.png");
  CHECK(ArtFilePath(base, Game::kDoaX2).filename() == "doax2.png");

  RgbaImage img;
  img.width = 16;
  img.height = 12;
  img.pixels.resize(size_t(img.width) * size_t(img.height) * 4u);
  for (int y = 0; y < img.height; ++y) {
    for (int x = 0; x < img.width; ++x) {
      const size_t i = (size_t(y) * img.width + x) * 4u;
      img.pixels[i + 0] = static_cast<uint8_t>(x * 16);
      img.pixels[i + 1] = static_cast<uint8_t>(y * 20);
      img.pixels[i + 2] = static_cast<uint8_t>((x + y) * 9);
      img.pixels[i + 3] = static_cast<uint8_t>(200 + ((x ^ y) & 0x37));
    }
  }
  const std::vector<uint8_t> png = EncodePngRgba(img);
  CHECK(png.size() > 32u);
  const auto decoded = doa4::achievements::DecodePngRgba(png);
  CHECK(decoded.has_value());
  if (decoded) {
    CHECK(decoded->width == img.width);
    CHECK(decoded->height == img.height);
    CHECK(decoded->pixels == img.pixels);
  }
}

void TestSyntheticXpr2TiledAndIndexed() {
  // Build an XPR2 containing TX2D[0] = 32x32 tiled P8 (fmt=2) and TX2D[1] = 256x1 tiled RGBA8888
  // palette (fmt=6, endian=2, sw=[2,1,0,3]).
  constexpr uint32_t kHdrSz = 0x100u;
  constexpr uint32_t kDataStart = 12u + kHdrSz;
  constexpr uint32_t kIdxSize = 0x1000u;   // 4096 bytes aligned for base_off=0x1000
  constexpr uint32_t kPalSize = 0x8000u;   // 256x32 tiled 4bpp = 32KB
  std::vector<uint8_t> xpr(kDataStart + kIdxSize + kPalSize, 0u);
  std::memcpy(xpr.data(), "XPR2", 4);
  PutBe32(xpr, 4, kHdrSz);
  PutBe32(xpr, 8, kIdxSize + kPalSize);
  PutBe32(xpr, 12, 2u);

  // Resource table at offset 16 (2 entries * 16 bytes -> ends at 48); descriptors at offset 64 & 104.
  auto write_res = [&](size_t idx, uint32_t desc_rel, uint32_t base_off, uint32_t endian,
                       uint32_t fmt, uint32_t w, uint32_t h, std::array<uint8_t, 4> sw) {
    const size_t e = 16u + idx * 16u;
    std::memcpy(xpr.data() + e, "TX2D", 4);
    PutBe32(xpr, e + 4, desc_rel);
    PutBe32(xpr, e + 8, 40u);
    PutBe32(xpr, e + 12, 0u);
    const size_t fc_off = 12u + desc_rel + 16u;
    const uint32_t fc0 = (1u << 31);  // tiled
    const uint32_t fc1 = (base_off & 0xFFFFF000u) | ((endian & 3u) << 6) | (fmt & 0x3Fu);
    const uint32_t fc2 = ((w - 1u) & 0x1FFFu) | (((h - 1u) & 0x1FFFu) << 13);
    const uint32_t fc3 = (uint32_t(sw[0]) << 1) | (uint32_t(sw[1]) << 4) |
                         (uint32_t(sw[2]) << 7) | (uint32_t(sw[3]) << 10);
    PutBe32(xpr, fc_off + 0, fc0);
    PutBe32(xpr, fc_off + 4, fc1);
    PutBe32(xpr, fc_off + 8, fc2);
    PutBe32(xpr, fc_off + 12, fc3);
  };
  write_res(0u, 64u, 0x0u, 0u, 2u, 32u, 32u, {0, 0, 0, 5});
  write_res(1u, 112u, kIdxSize, 2u, 6u, 256u, 1u, {2, 1, 0, 3});

  // Populate tiled indices: pixel (x,y) gets palette index (x + y) & 0xFF.
  for (uint32_t y = 0; y < 32u; ++y) {
    for (uint32_t x = 0; x < 32u; ++x) {
      const size_t ti = XenosTiledIndex(x, y, 32u, 0u);
      xpr[kDataStart + ti] = static_cast<uint8_t>((x + y * 3u) & 0xFFu);
    }
  }
  // Populate tiled palette (BE A8R8G8B8 -> sw [2,1,0,3] -> RGBA).
  for (uint32_t i = 0; i < 256u; ++i) {
    const size_t ti = XenosTiledIndex(i, 0u, 256u, 2u);
    const size_t p = kDataStart + kIdxSize + ti * 4u;
    xpr[p + 0] = 255u;                         // A
    xpr[p + 1] = static_cast<uint8_t>(i);      // R
    xpr[p + 2] = static_cast<uint8_t>(255 - i);// G
    xpr[p + 3] = static_cast<uint8_t>(i ^ 85u);// B
  }

  const auto img = DecodeXpr2Texture(xpr, 0u);
  CHECK(img.has_value());
  if (img) {
    CHECK(img->width == 32 && img->height == 32);
    const uint8_t want_idx = static_cast<uint8_t>((13u + 7u * 3u) & 0xFFu);
    const size_t off = (7u * 32u + 13u) * 4u;
    CHECK(img->pixels[off + 0] == want_idx);
    CHECK(img->pixels[off + 1] == static_cast<uint8_t>(255 - want_idx));
    CHECK(img->pixels[off + 2] == static_cast<uint8_t>(want_idx ^ 85u));
    CHECK(img->pixels[off + 3] == 255u);
  }
  // Out-of-range index & truncated blob fail safely.
  CHECK(!DecodeXpr2Texture(xpr, 99u).has_value());
  CHECK(!DecodeXpr2Texture(std::span<const uint8_t>(xpr.data(), 10u), 0u).has_value());
}

void TestSyntheticXpr0AndXbeXtImage() {
  // Build XPR0 with 16x16 swizzled P8 + paired D3DPalette.
  constexpr uint32_t kHdrSz = 64u;
  constexpr uint32_t kTexSz = 256u;
  constexpr uint32_t kPalSz = 1024u;
  std::vector<uint8_t> xpr0(kHdrSz + kTexSz + kPalSz, 0u);
  std::memcpy(xpr0.data(), "XPR0", 4);
  PutLe32(xpr0, 4, static_cast<uint32_t>(xpr0.size()));
  PutLe32(xpr0, 8, kHdrSz);
  // TEX[0] at offset 12 (20 bytes): rtype=4, fmt=0x0b, w_log=4 (16), h_log=4 (16).
  PutLe32(xpr0, 12, 4u << 16);
  PutLe32(xpr0, 16, 0u);
  PutLe32(xpr0, 20, 0u);
  PutLe32(xpr0, 24, (0x0Bu << 8) | (4u << 20) | (4u << 24));
  PutLe32(xpr0, 28, 0u);
  // PAL[0] at offset 32 (12 bytes): rtype=3, data_off=256.
  PutLe32(xpr0, 32, 3u << 16);
  PutLe32(xpr0, 36, kTexSz);
  PutLe32(xpr0, 40, 0u);
  PutLe32(xpr0, 44, 0xFFFFFFFFu);

  for (uint32_t y = 0; y < 16u; ++y) {
    for (uint32_t x = 0; x < 16u; ++x) {
      xpr0[kHdrSz + OgXboxSwizzle(x, y, 16u, 16u)] = static_cast<uint8_t>(y * 16u + x);
    }
  }
  for (uint32_t i = 0; i < 256u; ++i) {
    const size_t p = kHdrSz + kTexSz + i * 4u;
    xpr0[p + 0] = static_cast<uint8_t>(i ^ 0xAAu);  // B
    xpr0[p + 1] = static_cast<uint8_t>(255 - i);    // G
    xpr0[p + 2] = static_cast<uint8_t>(i);          // R
    xpr0[p + 3] = 240u;                             // A
  }
  const auto p8 = DecodeXpr0Texture(xpr0, 0u);
  CHECK(p8.has_value());
  if (p8) {
    CHECK(p8->width == 16 && p8->height == 16);
    const size_t off = (9u * 16u + 5u) * 4u;
    const uint8_t idx = static_cast<uint8_t>(9u * 16u + 5u);
    CHECK(p8->pixels[off + 0] == idx);
    CHECK(p8->pixels[off + 1] == static_cast<uint8_t>(255 - idx));
    CHECK(p8->pixels[off + 2] == static_cast<uint8_t>(idx ^ 0xAAu));
    CHECK(p8->pixels[off + 3] == 240u);
  }

  // Build XBE with $$XTIMAGE containing a 4x4 DXT1 XPR0 (pure red block: RGB565 0xF800).
  constexpr uint32_t kDxtHdr = 40u;
  std::vector<uint8_t> dxt_xpr(kDxtHdr + 8u, 0u);
  std::memcpy(dxt_xpr.data(), "XPR0", 4);
  PutLe32(dxt_xpr, 4, static_cast<uint32_t>(dxt_xpr.size()));
  PutLe32(dxt_xpr, 8, kDxtHdr);
  PutLe32(dxt_xpr, 12, 4u << 16);
  PutLe32(dxt_xpr, 16, 0u);
  PutLe32(dxt_xpr, 24, (0x0Cu << 8) | (2u << 20) | (2u << 24));  // 4x4 DXT1
  PutLe32(dxt_xpr, 32, 0xFFFFFFFFu);
  PutLe16(dxt_xpr, kDxtHdr + 0, 0xF800u);  // pure red
  PutLe16(dxt_xpr, kDxtHdr + 2, 0x001Fu);  // pure blue
  PutLe32(dxt_xpr, kDxtHdr + 4, 0x00000000u);  // all pixels index 0 (red)

  constexpr uint32_t kBaseVa = 0x10000u;
  std::vector<uint8_t> xbe(0x400u, 0u);
  std::memcpy(xbe.data(), "XBEH", 4);
  PutLe32(xbe, 0x104, kBaseVa);
  PutLe32(xbe, 0x11C, 1u);
  PutLe32(xbe, 0x120, kBaseVa + 0x180u);
  PutLe32(xbe, 0x180 + 12, 0x240u);
  PutLe32(xbe, 0x180 + 16, static_cast<uint32_t>(dxt_xpr.size()));
  PutLe32(xbe, 0x180 + 20, kBaseVa + 0x200u);
  std::memcpy(xbe.data() + 0x200, "$$XTIMAGE", 10);
  std::memcpy(xbe.data() + 0x240, dxt_xpr.data(), dxt_xpr.size());

  const auto xt = DecodeXbeXtImage(xbe);
  CHECK(xt.has_value());
  if (xt) {
    CHECK(xt->width == 4 && xt->height == 4);
    CHECK(xt->pixels[0] == 255u && xt->pixels[1] == 0u && xt->pixels[2] == 0u &&
          xt->pixels[3] == 255u);
  }
  CHECK(!DecodeXbeXtImage(std::span<const uint8_t>(xbe.data(), 16u)).has_value());
}

void TestCacheMissAndSkipIfExists() {
  const fs::path tmp = fs::temp_directory_path() / "doa4_jukebox_art_cache_test";
  std::error_code ec;
  fs::remove_all(tmp, ec);
  fs::create_directories(tmp / "empty_src", ec);

  CHECK(!EnsureGameSplashArtCached(Game::kDoa4, tmp / "empty_src", tmp / "ud", false));
  CHECK(!fs::exists(ArtFilePath(tmp / "ud", Game::kDoa4)));

  // Seed a synthetic valid PNG >64 bytes and confirm force_overwrite=false preserves it.
  RgbaImage img;
  img.width = 8;
  img.height = 8;
  img.pixels.assign(8u * 8u * 4u, 0x7Fu);
  const std::vector<uint8_t> png = EncodePngRgba(img);
  const fs::path cached = ArtFilePath(tmp / "ud", Game::kDoa4);
  fs::create_directories(cached.parent_path(), ec);
  {
    std::ofstream out(cached, std::ios::binary | std::ios::trunc);
    out.write(reinterpret_cast<const char*>(png.data()), static_cast<std::streamsize>(png.size()));
  }
  CHECK(EnsureGameSplashArtCached(Game::kDoa4, tmp / "empty_src", tmp / "ud", false));
  CHECK(!EnsureGameSplashArtCached(Game::kDoa4, tmp / "empty_src", tmp / "ud", true));

  // Verify a stale-revision PNG (lacking the current art revision tag) triggers re-extraction.
  {
    std::ofstream out(cached, std::ios::binary | std::ios::trunc);
    std::string stale(128u, 'X');
    out.write(stale.data(), static_cast<std::streamsize>(stale.size()));
  }
  CHECK(!EnsureGameSplashArtCached(Game::kDoa4, tmp / "empty_src", tmp / "ud", false));
  fs::remove_all(tmp, ec);
}

void TestSyntheticMpeg1IFrame() {
  // Build a minimal valid 16x16 MPEG-1 elementary stream (1 macroblock, flat Y=200 Cb=128 Cr=128):
  // - Sequence header (00 00 01 B3): 16x16, default intra quant (load_intra=0)
  // - Picture header (00 00 01 00): coding_type=1 (I-frame)
  // - Slice 1 (00 00 01 01): quant_scale=8, extra=0, mb_inc=1 ("1"), mb_type=intra ("1"),
  //   4x Y blocks (dc_diff=+72 on block 0 -> size=7 "111110" + 72="1001000", then EOB "10";
  //   blocks 1..3 dc_diff=0 "100" + EOB "10"), Cb & Cr blocks (dc_diff=0 "00" + EOB "10").
  std::vector<uint8_t> es;
  auto push_sc = [&](uint8_t code) {
    es.push_back(0x00u);
    es.push_back(0x00u);
    es.push_back(0x01u);
    es.push_back(code);
  };
  struct BitWriter {
    std::vector<uint8_t>& out;
    uint32_t acc = 0;
    int cnt = 0;
    void Put(uint32_t v, int n) {
      for (int i = n - 1; i >= 0; --i) {
        acc = (acc << 1) | ((v >> i) & 1u);
        if (++cnt == 8) {
          out.push_back(static_cast<uint8_t>(acc & 0xFFu));
          acc = 0;
          cnt = 0;
        }
      }
    }
    void Flush() {
      if (cnt > 0) {
        out.push_back(static_cast<uint8_t>((acc << (8 - cnt)) & 0xFFu));
        acc = 0;
        cnt = 0;
      }
    }
  };

  push_sc(0xB3u);
  {
    BitWriter bw{es};
    bw.Put(16u, 12);   // width
    bw.Put(16u, 12);   // height
    bw.Put(1u, 4);     // aspect
    bw.Put(4u, 4);     // fps
    bw.Put(1000u, 18); // bitrate
    bw.Put(1u, 1);     // marker
    bw.Put(20u, 10);   // vbv
    bw.Put(0u, 1);     // constrained
    bw.Put(0u, 1);     // load_intra_quant=0
    bw.Put(0u, 1);     // load_non_intra_quant=0
    bw.Flush();
  }
  push_sc(0x00u);
  {
    BitWriter bw{es};
    bw.Put(0u, 10);    // temporal_ref
    bw.Put(1u, 3);     // coding_type=1 (I)
    bw.Put(0xFFFFu, 16);  // vbv_delay
    bw.Flush();
  }
  push_sc(0x01u);
  {
    BitWriter bw{es};
    bw.Put(8u, 5);     // quant_scale
    bw.Put(0u, 1);     // extra_bit_slice
    bw.Put(1u, 1);     // mb_addr_inc = 1
    bw.Put(1u, 1);     // mb_type = intra
    // Y0: dc_size=7 (111110, 6 bits), val=72 (7 bits) -> dc_pred = 128 + 72 = 200; EOB (10)
    bw.Put(0x3Eu, 6);
    bw.Put(72u, 7);
    bw.Put(0x2u, 2);
    // Y1..Y3: dc_size=0 (100, 3 bits), EOB (10)
    for (int i = 0; i < 3; ++i) {
      bw.Put(0x4u, 3);
      bw.Put(0x2u, 2);
    }
    // Cb, Cr: dc_size=0 (00, 2 bits), EOB (10) -> dc_pred stays 128
    for (int i = 0; i < 2; ++i) {
      bw.Put(0x0u, 2);
      bw.Put(0x2u, 2);
    }
    bw.Flush();
  }
  push_sc(0xB7u);

  const auto img = DecodeMpeg1IFrame(es);
  CHECK(img.has_value());
  if (img) {
    CHECK(img->width == 16 && img->height == 16);
    // BT.601 Y=200, Cb=128, Cr=128 -> R=G=B ~= round(1.164383*(200-16)) = 214.
    CHECK(img->pixels[0] >= 210u && img->pixels[0] <= 218u);
    CHECK(img->pixels[1] >= 210u && img->pixels[1] <= 218u);
    CHECK(img->pixels[2] >= 210u && img->pixels[2] <= 218u);
    CHECK(img->pixels[3] == 255u);
  }
  CHECK(!DecodeMpeg1IFrame(std::span<const uint8_t>(es.data(), 8u)).has_value());

  // Also test CRI Sofdec / TMPGEnc extended 11-bit intra DC precision ("\0TMPGEXS\0" + IDCPREC=3):
  // dc_reset = 1024, dc_scale = 1 -> dc_diff = +576 (size=10 "111111110", val=576) gives
  // dc = 1600 -> coeff[0] = 1600 -> Y = 1600/8 = 200 -> R=G=B ~= 214!
  std::vector<uint8_t> es_ext;
  auto push_sc_ext = [&](uint8_t code) {
    es_ext.push_back(0x00u);
    es_ext.push_back(0x00u);
    es_ext.push_back(0x01u);
    es_ext.push_back(code);
  };
  push_sc_ext(0xB3u);
  {
    BitWriter bw{es_ext};
    bw.Put(16u, 12);
    bw.Put(16u, 12);
    bw.Put(1u, 4);
    bw.Put(4u, 4);
    bw.Put(1000u, 18);
    bw.Put(1u, 1);
    bw.Put(20u, 10);
    bw.Put(0u, 1);
    bw.Put(0u, 1);
    bw.Put(0u, 1);
    bw.Flush();
  }
  push_sc_ext(0xB2u);
  {
    static constexpr char kTmpge[] =
        "\x00\x87qt\x01\x03o\x00TMPGEXS\x00" "00000028IDCPREC\x00" "0000000800000003TMPGEXE\x00"
        "00000000";
    es_ext.insert(es_ext.end(), reinterpret_cast<const uint8_t*>(kTmpge),
                  reinterpret_cast<const uint8_t*>(kTmpge) + (sizeof(kTmpge) - 1u));
  }
  push_sc_ext(0x00u);
  {
    BitWriter bw{es_ext};
    bw.Put(0u, 10);
    bw.Put(1u, 3);
    bw.Put(0xFFFFu, 16);
    bw.Flush();
  }
  push_sc_ext(0x01u);
  {
    BitWriter bw{es_ext};
    bw.Put(8u, 5);
    bw.Put(0u, 1);
    bw.Put(1u, 1);
    bw.Put(1u, 1);
    // Y0: dc_size=10 (0x1FE, 9 bits), val=576 (10 bits) -> dc_pred = 1024 + 576 = 1600 -> Y=200.
    bw.Put(0x1FEu, 9);
    bw.Put(576u, 10);
    bw.Put(0x2u, 2);
    for (int i = 0; i < 3; ++i) {
      bw.Put(0x4u, 3);
      bw.Put(0x2u, 2);
    }
    for (int i = 0; i < 2; ++i) {
      bw.Put(0x0u, 2);
      bw.Put(0x2u, 2);
    }
    bw.Flush();
  }
  push_sc_ext(0xB7u);

  const auto img_ext = DecodeMpeg1IFrame(es_ext);
  CHECK(img_ext.has_value());
  if (img_ext) {
    CHECK(img_ext->width == 16 && img_ext->height == 16);
    CHECK(img_ext->pixels[0] >= 210u && img_ext->pixels[0] <= 218u);
    CHECK(img_ext->pixels[1] >= 210u && img_ext->pixels[1] <= 218u);
    CHECK(img_ext->pixels[2] >= 210u && img_ext->pixels[2] <= 218u);
    CHECK(img_ext->pixels[3] == 255u);
  }
}

}  // namespace

int main(int argc, char** argv) {
  if (argc == 7 && std::string_view(argv[1]) == "--extract-preview") {
    const fs::path out_dir = fs::path(argv[2]);
    const std::array<std::pair<Game, fs::path>, 4> jobs = {{
        {Game::kDoa4, fs::path(argv[3])},
        {Game::kDoa2u, fs::path(argv[4])},
        {Game::kDoa3, fs::path(argv[5])},
        {Game::kDoaX2, fs::path(argv[6])},
    }};
    int ok = 0;
    for (const auto& [g, src] : jobs) {
      const bool saved = EnsureGameSplashArtCached(g, src, out_dir, true);
      std::printf("preview %s -> %s (%s)\n", std::string(doa4::jukebox::GameKey(g)).c_str(),
                  saved ? "OK" : "FAIL", ArtFilePath(out_dir, g).string().c_str());
      if (saved) ++ok;
    }
    return ok == 4 ? 0 : 1;
  }

  TestArtPathsAndPngRoundTrip();
  TestSyntheticXpr2TiledAndIndexed();
  TestSyntheticXpr0AndXbeXtImage();
  TestSyntheticMpeg1IFrame();
  TestCacheMissAndSkipIfExists();

  std::printf("%s: %d checks, %d failures\n", g_failures ? "FAILED" : "PASSED", g_checks, g_failures);
  return g_failures == 0 ? 0 : 1;
}
