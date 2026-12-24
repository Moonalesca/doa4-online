// Host test for src/doa4_graphics.cpp (the Game tab's graphics choices).
// Built and run by run_graphics_test.bat.

#include "../../src/doa4_graphics.h"
#include "../../src/doa4_unlocked_fps.h"

#include <cstdio>
#include <cstdlib>
#include <string>
#include <string_view>

static int g_failures = 0;
#define CHECK(cond)                                               \
  do {                                                            \
    if (!(cond)) {                                                \
      std::printf("FAIL %s:%d: %s\n", __FILE__, __LINE__, #cond); \
      ++g_failures;                                               \
    }                                                             \
  } while (0)

using namespace doa4::graphics;

// The SDK's accepted values, copied from rexglue-sdk:
// src/graphics/graphics_system.cpp:44-45  .allowed({"none", "fxaa", "fxaa_extreme"})
// src/graphics/pipeline/texture/cache.cpp:52-63  anisotropic_override .range(-1, 5),
//   " 0 = Disable", " 2 = Force 2x", " 3 = Force 4x", " 4 = Force 8x", " 5 = Force 16x"
static bool SdkAllowsPostEffect(std::string_view v) {
  return v == "none" || v == "fxaa" || v == "fxaa_extreme";
}

static void TestAntiAliasing() {
  CHECK(kAntiAliasing.size() == 3);
  for (size_t i = 0; i < kAntiAliasing.size(); ++i) {
    CHECK(SdkAllowsPostEffect(kAntiAliasing[i].value));
    CHECK(AntiAliasingIndex(kAntiAliasing[i].value) == int(i));
  }
  CHECK(std::string(kAntiAliasing[0].label) == "Off");
  CHECK(std::string(kAntiAliasing[0].value) == "none");
  CHECK(std::string(kAntiAliasing[2].value) == "fxaa_extreme");
  // Unknown or empty values show as Off (the SDK rejects them at load anyway).
  CHECK(AntiAliasingIndex("smaa") == 0);
  CHECK(AntiAliasingIndex("") == 0);
}

static void TestTextureFiltering() {
  CHECK(kTextureFiltering.size() == 5);
  for (size_t i = 0; i < kTextureFiltering.size(); ++i) {
    const int value = std::atoi(kTextureFiltering[i].value);
    CHECK(value >= -1 && value <= 5);
    CHECK(TextureFilteringIndex(value) == int(i));
  }
  // The SDK numbers anisotropy by its enum, not by the sample count: 4x is 3.
  CHECK(std::string(kTextureFiltering[2].label) == "4x");
  CHECK(std::string(kTextureFiltering[2].value) == "3");
  CHECK(std::string(kTextureFiltering[4].label) == "16x");
  CHECK(std::string(kTextureFiltering[4].value) == "5");
  CHECK(std::string(kTextureFiltering[0].value) == "0");
  // The SDK default (3) is a row; -1 (no override) and 1 (1x) are not offered.
  CHECK(TextureFilteringIndex(3) == 2);
  CHECK(TextureFilteringIndex(-1) == -1);
  CHECK(TextureFilteringIndex(1) == -1);
  CHECK(TextureFilteringIndex(6) == -1);
}

static void TestRenderScales() {
  CHECK(kRenderScales.size() == 5);
  CHECK(std::string(kRenderScales[1]).find("2560x1440") != std::string::npos);
  CHECK(std::string(kRenderScales[3]).find("5120x2880") != std::string::npos);
  CHECK(std::string(kRenderScales[4]).find("6400x3600") != std::string::npos);
}

static void TestFrameRatesAndUnlockedGate() {
  CHECK(kFrameRates.size() == 4);
  CHECK(FrameRateIndex(60) == 0);
  CHECK(FrameRateIndex(120) == 1);
  CHECK(FrameRateIndex(240) == 2);
  CHECK(FrameRateIndex(0) == 3);
  CHECK(FrameRateIndex(99) == 0);
  CHECK(std::string(FrameRateShortName(60)) == "60 FPS");
  CHECK(std::string(FrameRateShortName(120)) == "120 FPS");
  CHECK(std::string(FrameRateShortName(240)) == "240 FPS");
  CHECK(std::string(FrameRateShortName(0)) == "Unlocked");

  using namespace doa4::unlocked_fps;
  SceneSample s;
  s.scene_state = kSceneFight;
  s.fight_state = kFightStateRound;
  s.fight_phase = kFightPhaseActiveA;
  s.pause_flag = 0;
  s.replay_flag = 0;
  s.retail_online = 0;
  s.time_scale = 1.0f;
  s.np_online = false;
  CHECK(SceneAllowsUnlocked(s));
  s.fight_phase = kFightPhaseActiveB;
  CHECK(SceneAllowsUnlocked(s));
  // Any non-fight, paused, replay, retail online, or KO slow-mo state stands down cleanly; PC netplay is allowed.
  { auto x = s; x.scene_state = 3; CHECK(!SceneAllowsUnlocked(x)); }
  { auto x = s; x.fight_state = 1; CHECK(!SceneAllowsUnlocked(x)); }
  { auto x = s; x.fight_phase = 1; CHECK(!SceneAllowsUnlocked(x)); }
  { auto x = s; x.fight_phase = 4; CHECK(!SceneAllowsUnlocked(x)); }
  { auto x = s; x.pause_flag = 1; CHECK(!SceneAllowsUnlocked(x)); }
  { auto x = s; x.replay_flag = 1; CHECK(!SceneAllowsUnlocked(x)); }
  { auto x = s; x.retail_online = 1; CHECK(!SceneAllowsUnlocked(x)); }
  { auto x = s; x.np_online = true; CHECK(SceneAllowsUnlocked(x)); }
  { auto x = s; x.time_scale = 0.5f; CHECK(!SceneAllowsUnlocked(x)); }
  { auto x = s; x.time_scale = std::nanf(""); CHECK(!SceneAllowsUnlocked(x)); }

  // F7 FPS readout: unchanged at 60 (G4), shows total effective rate in parens when >60 active.
  CHECK(FpsText("FPS 60", 60.0, false) == "FPS 60");
  CHECK(FpsText("FPS 60", 60.0, true) == "FPS 60 (120)");
  CHECK(FpsText("FPS 60", 180.0, true) == "FPS 60 (240)");
  CHECK(FpsText("FPS 60", 0.0, true) == "FPS 60 (60)");
  CHECK(FpsText("FPS 60", 59.6, true) == "FPS 60 (120)");
  CHECK(FpsText("FPS 60", 29.4, true) == "FPS 60 (89)");
  CHECK(FpsText("FPS --", 60.0, true) == "FPS --");

  PresentedRateMeter m;
  m.Sample(0, 1.0);
  CHECK(m.Rate() == 0.0);
  m.Sample(60, 1.5);
  CHECK(m.Rate() > 119.5 && m.Rate() < 120.5);
}

int main() {
  TestAntiAliasing();
  TestTextureFiltering();
  TestRenderScales();
  TestFrameRatesAndUnlockedGate();
  if (g_failures) {
    std::printf("%d check(s) failed\n", g_failures);
    return 1;
  }
  std::printf("graphics: all checks passed\n");
  return 0;
}
