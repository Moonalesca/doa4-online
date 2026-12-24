// Host test for src/doa4_achievements.h / src/doa4_achievements.cpp: achievement summary stats and bounded PNG-to-RGBA
// decoding over miniz. No SDK, no ImGui; opens no file and no socket.
#include "../../src/doa4_achievements.h"

#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>

#include "miniz.h"

namespace {

using namespace doa4::achievements;

int g_checks = 0;
int g_fails = 0;
const char* g_group = "";

void Check(bool ok, const char* expr, int line) {
  ++g_checks;
  if (!ok) {
    ++g_fails;
    std::printf("FAIL %s:%d [%s] : %s\n", __FILE__, line, g_group, expr);
  }
}

#define CHECK(expr) Check(static_cast<bool>(expr), #expr, __LINE__)

void PutBe32(std::vector<uint8_t>* out, uint32_t v) {
  out->push_back(static_cast<uint8_t>((v >> 24) & 0xFF));
  out->push_back(static_cast<uint8_t>((v >> 16) & 0xFF));
  out->push_back(static_cast<uint8_t>((v >> 8) & 0xFF));
  out->push_back(static_cast<uint8_t>(v & 0xFF));
}

void AppendChunk(std::vector<uint8_t>* out, const char type[4], std::span<const uint8_t> data) {
  PutBe32(out, static_cast<uint32_t>(data.size()));
  const size_t type_start = out->size();
  out->insert(out->end(), type, type + 4);
  out->insert(out->end(), data.begin(), data.end());
  const mz_ulong crc = mz_crc32(MZ_CRC32_INIT, out->data() + type_start, out->size() - type_start);
  PutBe32(out, static_cast<uint32_t>(crc));
}

std::vector<uint8_t> CompressZlib(std::span<const uint8_t> raw) {
  mz_ulong bound = mz_compressBound(static_cast<mz_ulong>(raw.size()));
  std::vector<uint8_t> z(bound);
  mz_ulong out_len = bound;
  const int rc = mz_compress(z.data(), &out_len, raw.data(), static_cast<mz_ulong>(raw.size()));
  CHECK(rc == MZ_OK);
  z.resize(out_len);
  return z;
}

std::vector<uint8_t> MakeCustomPng(uint32_t w, uint32_t h, uint8_t bit_depth, uint8_t color_type, uint8_t interlace,
                                   std::span<const uint8_t> filtered_scanlines,
                                   std::span<const uint8_t> plte = {},
                                   std::span<const uint8_t> trns = {},
                                   bool split_idat = false) {
  static constexpr uint8_t kSig[8] = {0x89, 'P', 'N', 'G', 0x0D, 0x0A, 0x1A, 0x0A};
  std::vector<uint8_t> png(kSig, kSig + 8);
  std::vector<uint8_t> ihdr;
  PutBe32(&ihdr, w);
  PutBe32(&ihdr, h);
  ihdr.push_back(bit_depth);
  ihdr.push_back(color_type);
  ihdr.push_back(0);
  ihdr.push_back(0);
  ihdr.push_back(interlace);
  AppendChunk(&png, "IHDR", ihdr);
  if (!plte.empty()) AppendChunk(&png, "PLTE", plte);
  if (!trns.empty()) AppendChunk(&png, "tRNS", trns);
  const std::vector<uint8_t> z = CompressZlib(filtered_scanlines);
  if (split_idat && z.size() > 4) {
    const size_t mid = z.size() / 2;
    AppendChunk(&png, "IDAT", std::span<const uint8_t>(z.data(), mid));
    AppendChunk(&png, "IDAT", std::span<const uint8_t>(z.data() + mid, z.size() - mid));
  } else {
    AppendChunk(&png, "IDAT", z);
  }
  AppendChunk(&png, "IEND", {});
  return png;
}

void test_summarize() {
  g_group = "summarize";
  {
    const Summary s = Summarize({});
    CHECK(s.unlocked == 0 && s.total == 0 && s.earned_gs == 0 && s.total_gs == 0 && s.progress == 0.0f);
  }
  {
    const std::vector<Item> items = {
        {1, 100, 10, true, "First", "Unlocked desc"},
        {2, 101, 25, false, "Second", "Locked desc"},
        {3, 102, 50, true, "Third", "Unlocked desc 3"},
        {4, 103, 15, false, "Fourth", "Locked desc 4"},
    };
    const Summary s = Summarize(items);
    CHECK(s.unlocked == 2);
    CHECK(s.total == 4);
    CHECK(s.earned_gs == 60);
    CHECK(s.total_gs == 100);
    CHECK(std::fabs(s.progress - 0.5f) < 1e-6f);
  }
}

void test_decode_miniz_roundtrip() {
  g_group = "decode_miniz_roundtrip";
  // RGBA 4x3 image via miniz PNG writer.
  const int w = 4, h = 3;
  std::vector<uint8_t> rgba(static_cast<size_t>(w * h * 4));
  for (int y = 0; y < h; ++y) {
    for (int x = 0; x < w; ++x) {
      const size_t off = static_cast<size_t>((y * w + x) * 4);
      rgba[off + 0] = static_cast<uint8_t>(x * 60 + 10);
      rgba[off + 1] = static_cast<uint8_t>(y * 80 + 20);
      rgba[off + 2] = static_cast<uint8_t>((x + y) * 30);
      rgba[off + 3] = static_cast<uint8_t>(255 - x * 40);
    }
  }
  size_t png_len = 0;
  void* png_buf = tdefl_write_image_to_png_file_in_memory(rgba.data(), w, h, 4, &png_len);
  CHECK(png_buf != nullptr && png_len > 8);
  const auto decoded =
      DecodePngRgba(std::span<const uint8_t>(static_cast<const uint8_t*>(png_buf), png_len));
  mz_free(png_buf);
  CHECK(decoded.has_value());
  if (decoded) {
    CHECK(decoded->width == w && decoded->height == h);
    CHECK(decoded->pixels == rgba);
  }

  // RGB 3x2 image -> alpha expanded to 255.
  const std::vector<uint8_t> rgb = {
      10, 20, 30, 40, 50, 60, 70, 80, 90,
      11, 22, 33, 44, 55, 66, 77, 88, 99,
  };
  png_len = 0;
  png_buf = tdefl_write_image_to_png_file_in_memory(rgb.data(), 3, 2, 3, &png_len);
  CHECK(png_buf != nullptr && png_len > 8);
  const auto decoded_rgb =
      DecodePngRgba(std::span<const uint8_t>(static_cast<const uint8_t*>(png_buf), png_len));
  mz_free(png_buf);
  CHECK(decoded_rgb.has_value());
  if (decoded_rgb) {
    CHECK(decoded_rgb->width == 3 && decoded_rgb->height == 2);
    CHECK(decoded_rgb->pixels.size() == 3u * 2u * 4u);
    CHECK(decoded_rgb->pixels[0] == 10 && decoded_rgb->pixels[1] == 20 && decoded_rgb->pixels[2] == 30 &&
          decoded_rgb->pixels[3] == 255);
    CHECK(decoded_rgb->pixels[20] == 77 && decoded_rgb->pixels[21] == 88 && decoded_rgb->pixels[22] == 99 &&
          decoded_rgb->pixels[23] == 255);
  }
}

void test_decode_all_filters_and_split_idat() {
  g_group = "decode_all_filters_and_split_idat";
  // 2x5 RGBA image exercising filter 0 (None), 1 (Sub), 2 (Up), 3 (Average), 4 (Paeth) across two IDAT chunks.
  const uint8_t expected[5][8] = {
      {10, 20, 30, 255, 50, 60, 70, 200},
      {15, 25, 35, 255, 65, 85, 105, 190},
      {25, 45, 65, 255, 75, 105, 135, 180},
      {30, 50, 70, 255, 90, 120, 150, 170},
      {40, 60, 80, 255, 110, 140, 170, 160},
  };
  auto paeth = [](uint8_t a, uint8_t b, uint8_t c) -> uint8_t {
    const int p = int(a) + int(b) - int(c);
    const int pa = std::abs(p - int(a));
    const int pb = std::abs(p - int(b));
    const int pc = std::abs(p - int(c));
    if (pa <= pb && pa <= pc) return a;
    if (pb <= pc) return b;
    return c;
  };
  std::vector<uint8_t> scan;
  for (int y = 0; y < 5; ++y) {
    const uint8_t f = static_cast<uint8_t>(y);  // 0..4
    scan.push_back(f);
    for (int i = 0; i < 8; ++i) {
      const uint8_t cur = expected[y][i];
      const uint8_t a = i >= 4 ? expected[y][i - 4] : 0;
      const uint8_t b = y > 0 ? expected[y - 1][i] : 0;
      const uint8_t c = (i >= 4 && y > 0) ? expected[y - 1][i - 4] : 0;
      uint8_t pred = 0;
      if (f == 1) pred = a;
      else if (f == 2) pred = b;
      else if (f == 3) pred = static_cast<uint8_t>((int(a) + int(b)) / 2);
      else if (f == 4) pred = paeth(a, b, c);
      scan.push_back(static_cast<uint8_t>(cur - pred));
    }
  }
  const std::vector<uint8_t> png = MakeCustomPng(2, 5, 8, 6, 0, scan, {}, {}, true);
  const auto decoded = DecodePngRgba(png);
  CHECK(decoded.has_value());
  if (decoded) {
    CHECK(decoded->width == 2 && decoded->height == 5);
    CHECK(decoded->pixels.size() == 40);
    CHECK(std::memcmp(decoded->pixels.data(), &expected[0][0], 40) == 0);
  }
}

void test_decode_indexed_and_grayscale() {
  g_group = "decode_indexed_and_grayscale";
  // Indexed 2x1 with PLTE (2 entries) + tRNS (1 alpha override).
  const std::vector<uint8_t> plte = {200, 100, 50, 10, 20, 30};
  const std::vector<uint8_t> trns = {128};
  const std::vector<uint8_t> idx_scan = {0, 0, 1};
  const auto idx_png = MakeCustomPng(2, 1, 8, 3, 0, idx_scan, plte, trns);
  const auto idx_dec = DecodePngRgba(idx_png);
  CHECK(idx_dec.has_value());
  if (idx_dec) {
    const std::vector<uint8_t> want = {200, 100, 50, 128, 10, 20, 30, 255};
    CHECK(idx_dec->pixels == want);
  }

  // Grayscale 2x1 (color type 0) and Grayscale+Alpha 2x1 (color type 4).
  const auto g_png = MakeCustomPng(2, 1, 8, 0, 0, std::vector<uint8_t>{0, 42, 200});
  const auto g_dec = DecodePngRgba(g_png);
  CHECK(g_dec.has_value());
  if (g_dec) {
    const std::vector<uint8_t> want = {42, 42, 42, 255, 200, 200, 200, 255};
    CHECK(g_dec->pixels == want);
  }
  const auto ga_png = MakeCustomPng(2, 1, 8, 4, 0, std::vector<uint8_t>{0, 99, 150, 10, 0});
  const auto ga_dec = DecodePngRgba(ga_png);
  CHECK(ga_dec.has_value());
  if (ga_dec) {
    const std::vector<uint8_t> want = {99, 99, 99, 150, 10, 10, 10, 0};
    CHECK(ga_dec->pixels == want);
  }
}

void test_decode_rejects_bad_inputs() {
  g_group = "decode_rejects_bad_inputs";
  CHECK(!DecodePngRgba({}).has_value());
  const std::vector<uint8_t> junk = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
  CHECK(!DecodePngRgba(junk).has_value());
  // Oversized dimension (> 1024).
  CHECK(!DecodePngRgba(MakeCustomPng(2048, 64, 8, 6, 0, std::vector<uint8_t>{0, 0, 0, 0, 0})).has_value());
  // Interlaced rejected cleanly.
  CHECK(!DecodePngRgba(MakeCustomPng(1, 1, 8, 6, 1, std::vector<uint8_t>{0, 1, 2, 3, 4})).has_value());
  // Unknown filter byte.
  CHECK(!DecodePngRgba(MakeCustomPng(1, 1, 8, 6, 0, std::vector<uint8_t>{9, 1, 2, 3, 4})).has_value());
  // Indexed without PLTE.
  CHECK(!DecodePngRgba(MakeCustomPng(1, 1, 8, 3, 0, std::vector<uint8_t>{0, 0})).has_value());
}

}  // namespace

int main() {
  test_summarize();
  test_decode_miniz_roundtrip();
  test_decode_all_filters_and_split_idat();
  test_decode_indexed_and_grayscale();
  test_decode_rejects_bad_inputs();
  if (g_fails == 0) {
    std::printf("PASSED: %d checks, 0 failures\n", g_checks);
    return 0;
  }
  std::printf("FAILED: %d checks, %d failures\n", g_checks, g_fails);
  return 1;
}
