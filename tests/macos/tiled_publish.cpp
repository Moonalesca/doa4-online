#include <rex/xenos/fetch.h>
#include "rex/graphics/metal/metal_scaled_cover_predicate.h"
// Compare bulk publication against the SDK's per-texel Xenos address mapping.
#include <rex/graphics/metal/metal_upstream_compat.h>
#include <rex/graphics/metal/metal_tiled_publish_run.h>
#include <rex/graphics/texture_address.h>
#include <cstdio>
#include <cstdlib>
#include <vector>
#include <random>
#include <bit>

using rex::graphics::metal::PublishTiled32;
using rex::graphics::texture_address::Tiled2D;

static unsigned Check(unsigned x, unsigned y, unsigned w, unsigned h, unsigned pitch) {
  const unsigned size = pitch * ((y + h + 31) & ~31u) * 4;
  std::vector<unsigned char> expected(size), actual(size);
  for (unsigned j = y; j < y + h; ++j) {
    for (unsigned i = x; i < x + w; ++i) {
      unsigned off = Tiled2D(i, j, pitch, 2);
      for (unsigned k = 0; k < 4; ++k) ++expected.at(off + k);
    }
  }
  unsigned calls = 0;
  if (!PublishTiled32(x, y, w, h, pitch, size, [&](unsigned off, unsigned len) {
        ++calls;
        for (unsigned i = 0; i < len; ++i) ++actual.at(off + i);
      }) || actual != expected) std::abort();
  std::printf("%ux%u at %u,%u passed, %u copies\n", w, h, x, y, calls);
  return calls;
}

static void CheckSceneCopies() {
  using namespace rex::graphics::metal;
  constexpr unsigned size = 1280 * 736 * 4;
  std::vector<uint8_t> src(size);
  for (unsigned i = 0; i < size; ++i) src[i] = (i * 97u ^ (i >> 13)) & 255u;
  for (unsigned w : {640u, 1280u}) {
    for (unsigned x = 0; x + w <= 1280; x += w) {
      std::vector<uint8_t> expected(size, 0xAB);
      unsigned end = 0;
      for (unsigned y = 0; y < 720; ++y) {
        for (unsigned i = x; i < x + w; ++i) {
          unsigned off = Tiled2D(i, y, 1280, 2);
          if (off + 4 > end) end = off + 4;
          std::memcpy(expected.data() + off, src.data() + off, 4);
        }
      }
      for (unsigned workers : {1u, 2u, 4u}) {
        std::vector<uint8_t> actual(size, 0xAB);
        if (CopySceneTiles(actual.data(), src.data(), x, w, end - 1, workers) ||
            actual != std::vector<uint8_t>(size, 0xAB)) std::abort();
        if (!CopySceneTiles(actual.data(), src.data(), x, w, end, workers) ||
            actual != expected) std::abort();
      }
    }
  }
  if (CopySceneTiles(nullptr, nullptr, 32, 640, size, 4) ||
      CopySceneTiles(nullptr, nullptr, 0, 320, size, 4) ||
      CopySceneTiles(nullptr, nullptr, 0, 1280, size, 3)) std::abort();
  for (int test = 0; test < 4; ++test) {
    SceneCopyTrial trial;
    for (unsigned i = 0; i < 64; ++i) {
      bool parallel = (i % 4 == 1 || i % 4 == 2);
      if (trial.UseWorkers() != parallel) std::abort();
      unsigned ns = 100;
      if (parallel) ns = test == 0 ? 75 : test == 1 ? 95 :
                         test == 2 ? (i < 4 ? 150 : 70) : 120;
      if (trial.Record(ns) != (i == 63)) std::abort();
    }
    if (trial.UseWorkers() != (test == 0) || trial.Record(1)) std::abort();
  }
  for (unsigned winner : {1u, 2u, 4u}) {
    SceneCopyChoice choice;
    do {
      if (choice.TrySmaller()) std::abort();
      for (unsigned i = 0; i < 64; ++i) {
        const unsigned lanes = choice.Lanes();
        if (choice.trial.Record(lanes == winner ? 70 : 100) != (i == 63)) std::abort();
      }
    } while (choice.TrySmaller());
    if (choice.Lanes() != winner || choice.TrySmaller()) std::abort();
  }
  puts("Parallel and serial tiles, padding, bounds and copy selection passed");
}

static void CheckCachedSpans() {
  using namespace rex::graphics::metal;
  TiledPublishPlanCache cache;
  std::mt19937 rng(91);
  for (unsigned bpp : {1u, 2u, 4u, 8u, 16u}) {
    const unsigned log2 = std::countr_zero(bpp);
    for (unsigned trial = 0; trial < 300; ++trial) {
      const unsigned pitch = 128;
      const unsigned x = rng() % 64, y = rng() % 32;
      const unsigned w = 1 + rng() % (pitch - x), h = 1 + rng() % 100;
      const unsigned extent = pitch * ((y + h + 31) & ~31u) * bpp * 4;
      std::vector<unsigned char> expected(extent), actual(extent);
      for (unsigned row = y; row < y + h; ++row) {
        for (unsigned col = x; col < x + w; ++col) {
          const unsigned off = Tiled2D(col, row, pitch, log2);
          for (unsigned k = 0; k < bpp; ++k) ++expected.at(off + k);
        }
      }
      auto addr = [&](unsigned a, unsigned b) { return unsigned(Tiled2D(a, b, pitch, log2)); };
      const TiledPublishLayout layout{x, y, w, h, pitch, extent, bpp};
      const auto* spans = cache.Get(layout, addr);
      if (!spans || spans != cache.Get(layout, addr)) std::abort();
      for (auto span : *spans) {
        for (unsigned k = 0; k < span.length; ++k) ++actual.at(span.offset + k);
      }
      if (actual != expected) std::abort();
      if (cache.Get({x, y, w, h, pitch, 1, bpp}, addr)) std::abort();
    }
  }
  puts("1,500 cached exact tiled-span layouts and clipped-extent fallbacks passed");
}

int main() {
  CheckCachedSpans();
  CheckSceneCopies();
  using rex::graphics::metal::SceneStripCoverage;
  constexpr auto left = SceneStripCoverage(1280, 0, false, true);
  static_assert(left == 640);
  static_assert(SceneStripCoverage(left, 640, true, true) == 1280);
  static_assert(SceneStripCoverage(0, 640, true, true) == 0);
  static_assert(SceneStripCoverage(left, 640, false, true) == 0);
  static_assert(SceneStripCoverage(left, 640, true, false) == 0);
  static_assert(SceneStripCoverage(1280, 0, true, true) == 640);
  static_assert(SceneStripCoverage(left, 320, true, true) == 0);
  if (Check(0, 0, 1280, 720, 1280) != 41 ||
      Check(0, 0, 320, 184, 320) != 11 ||
      Check(0, 0, 256, 256, 256) != 1) return 1;
  for (unsigned y = 0; y < 32; y += 8) {
    for (unsigned h = 8; h <= 72; h += 8) {
      Check(32, y, 64, h, 128);
      Check(0, y, 96, h, 96);
    }
  }
  Check(0, 0, 640, 720, 1280);
  Check(640, 0, 640, 720, 1280);
  Check(0, 0, 512, 512, 544);
  Check(32, 16, 96, 64, 192);
  Check(32, 48, 32, 16, 96);
  auto fail = [](unsigned, unsigned) { std::abort(); };
  if (PublishTiled32(0, 0, 32, 16, 32, 2047, fail) ||
      PublishTiled32(1, 0, 32, 16, 64, 8192, fail) ||
      PublishTiled32(0, 0, 320, 184, 320, 244735, fail) ||
      PublishTiled32(0, 0, 320, 183, 320, 245760, fail) ||
      PublishTiled32(32, 0, 32, 32, 32, 8192, fail)) return 1;
}
