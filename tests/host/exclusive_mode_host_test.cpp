// Host test for the SDK's display mode and resolution preset rules on ReXGlue v0.13.0
// (sdk src/ui/resolution_preset.h and src/gpu/xenos/host/present_policy.h, used by
// src/ui/window_settings.cpp / src/ui/video_mode.cpp and the D3D12/Vulkan presenters).
// Built and run by run_exclusive_mode_test.bat.

#include "gpu/xenos/host/present_policy.h"
#include "ui/resolution_preset.h"

#include <cstdio>
#include <string>

static int g_checks = 0;
static int g_failures = 0;
#define CHECK(cond)                                               \
  do {                                                            \
    ++g_checks;                                                   \
    if (!(cond)) {                                                \
      std::printf("FAIL %s:%d: %s\n", __FILE__, __LINE__, #cond); \
      ++g_failures;                                               \
    }                                                             \
  } while (0)

static void TestResolutionPresets() {
  struct Case {
    const char* text;
    bool ok;
    int32_t w;
    int32_t h;
  };
  const Case cases[] = {
      {"480p", true, 640, 480},
      {"540p", true, 960, 540},
      {"720p", true, 1280, 720},
      {"900p", true, 1600, 900},
      {"1080p", true, 1920, 1080},
      {"1440p", true, 2560, 1440},
      {"1800p", true, 3200, 1800},
      {"2160p", true, 3840, 2160},
      {"4K", true, 3840, 2160},
      {" 1920 x 1080 ", true, 1920, 1080},
      {"2560X1440", true, 2560, 1440},
      {"1280_x_720", true, 1280, 720},
      {"1920-x-1080", true, 1920, 1080},
      {"", false, -1, -1},
      {"0x720", false, -1, -1},
      {"1280x0", false, -1, -1},
      {"+1280x720", false, -1, -1},
      {"1280x", false, -1, -1},
      {"x720", false, -1, -1},
      {"1280x720@60", false, -1, -1},
      {"garbage", false, -1, -1},
  };
  for (const Case& c : cases) {
    rex::i32 w = -1, h = -1;
    const bool ok = rex::ui::TryParseResolutionPreset(c.text, w, h);
    CHECK(ok == c.ok);
    if (c.ok) {
      CHECK(w == c.w && h == c.h);
    } else {
      CHECK(w == -1 && h == -1);
    }
  }
}

static void TestPresentAspectAndRect() {
  rex::u32 ax = 7, ay = 7;
  CHECK(rex::gpu::TryParsePresentAspect("16:9", ax, ay) && ax == 16 && ay == 9);
  CHECK(rex::gpu::TryParsePresentAspect("4:3", ax, ay) && ax == 4 && ay == 3);
  CHECK(!rex::gpu::TryParsePresentAspect("", ax, ay) && ax == 4 && ay == 3);
  CHECK(!rex::gpu::TryParsePresentAspect("0:9", ax, ay));
  CHECK(!rex::gpu::TryParsePresentAspect("16:0", ax, ay));
  CHECK(!rex::gpu::TryParsePresentAspect("100:1", ax, ay));
  CHECK(!rex::gpu::TryParsePresentAspect("16:9:1", ax, ay));

  // 16:9 on 2560x1440 fills exactly
  const rex::gpu::PresentRect fill = rex::gpu::ComputePresentRect(2560, 1440, 16, 9, 90, 90, false, true);
  CHECK(fill.x == 0 && fill.y == 0 && fill.width == 2560 && fill.height == 1440);
  // 16:9 on ultrawide 3440x1440 with letterbox keeps 16:9 centered
  const rex::gpu::PresentRect ultra = rex::gpu::ComputePresentRect(3440, 1440, 16, 9, 90, 90, false, true);
  CHECK(ultra.height == 1440 && ultra.width == 2560 && ultra.x == 440 && ultra.y == 0);
  // without letterbox stretches to full width
  const rex::gpu::PresentRect stretch = rex::gpu::ComputePresentRect(3440, 1440, 16, 9, 90, 90, false, false);
  CHECK(stretch.width == 3440 && stretch.height == 1440 && stretch.x == 0 && stretch.y == 0);
}

int main() {
  TestResolutionPresets();
  TestPresentAspectAndRect();
  if (g_failures) {
    std::printf("FAILED: %d checks, %d failures\n", g_checks, g_failures);
    return 1;
  }
  std::printf("PASSED: %d checks, 0 failures\n", g_checks);
  return 0;
}
