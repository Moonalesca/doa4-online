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

static void TestRenderers() {
  CHECK(kRenderers.size() == 2);
  CHECK(std::string(kRenderers[0].label) == "Native (SDL_GPU)");
  CHECK(std::string(kRenderers[0].value) == "doa4_native");
#if defined(_WIN32)
  CHECK(std::string(kRenderers[1].label) == "Xenos (D3D12)");
#else
  CHECK(std::string(kRenderers[1].label) == "Xenos (Vulkan)");
#endif
  // "any" maps to d3d12 on Windows and vulkan on Linux/macOS in SDK GraphicsSystem::GetDriverName.
  CHECK(std::string(kRenderers[1].value) == "any");
  CHECK(std::string(XenosRendererLabel(true)) == "Xenos (D3D12)");
  CHECK(std::string(XenosRendererLabel(false)) == "Xenos (Vulkan)");

  CHECK(IsKnownXenosDriverName("any"));
  CHECK(IsKnownXenosDriverName("d3d12"));
  CHECK(IsKnownXenosDriverName("vulkan"));
  CHECK(!IsKnownXenosDriverName("doa4_native"));
  CHECK(!IsKnownXenosDriverName(""));
  CHECK(!IsKnownXenosDriverName("D3D12"));
  CHECK(!IsKnownXenosDriverName("unknown"));

  CHECK(RendererIndex("doa4_native") == 0);
  CHECK(RendererIndex("") == 0);
  CHECK(RendererIndex("unknown") == 0);
  CHECK(RendererIndex("D3D12") == 0);
  CHECK(RendererIndex("any") == 1);
  CHECK(RendererIndex("d3d12") == 1);
  CHECK(RendererIndex("vulkan") == 1);

  // Per-platform driver fallback safety.
  CHECK(ResolveGpuDriverFallback("doa4_native", true) == "doa4_native");
  CHECK(ResolveGpuDriverFallback("doa4_native", false) == "doa4_native");
  CHECK(ResolveGpuDriverFallback("any", true) == "any");
  CHECK(ResolveGpuDriverFallback("any", false) == "any");
  CHECK(ResolveGpuDriverFallback("d3d12", true) == "d3d12");
  CHECK(ResolveGpuDriverFallback("d3d12", false) == "vulkan");
  CHECK(ResolveGpuDriverFallback("vulkan", true) == "vulkan");
  CHECK(ResolveGpuDriverFallback("vulkan", false) == "vulkan");
  CHECK(ResolveGpuDriverFallback("null", false) == "null");
  CHECK(ResolveGpuDriverFallback("unknown", true) == "doa4_native");
  CHECK(ResolveGpuDriverFallback("", false) == "doa4_native");
}

static void TestNativeRenderScales() {
  CHECK(kNativeRenderScales.size() == 6);
  CHECK(std::string(kNativeRenderScales[0].label) == "50% (640x360, Low-Spec)");
  CHECK(std::string(kNativeRenderScales[0].value) == "50");
  CHECK(std::string(kNativeRenderScales[1].label) == "75% (960x540, Low-Spec)");
  CHECK(std::string(kNativeRenderScales[1].value) == "75");
  CHECK(std::string(kNativeRenderScales[2].label) == "100% (1280x720, Native)");
  CHECK(std::string(kNativeRenderScales[2].value) == "100");
  CHECK(std::string(kNativeRenderScales[3].label) == "200% (2560x1440)");
  CHECK(std::string(kNativeRenderScales[3].value) == "200");
  CHECK(std::string(kNativeRenderScales[4].label) == "300% (3840x2160)");
  CHECK(std::string(kNativeRenderScales[4].value) == "300");
  CHECK(std::string(kNativeRenderScales[5].label) == "400% (5120x2880)");
  CHECK(std::string(kNativeRenderScales[5].value) == "400");

  CHECK(NativeScalePercentForIndex(0) == 50);
  CHECK(NativeScalePercentForIndex(1) == 75);
  CHECK(NativeScalePercentForIndex(2) == 100);
  CHECK(NativeScalePercentForIndex(3) == 200);
  CHECK(NativeScalePercentForIndex(4) == 300);
  CHECK(NativeScalePercentForIndex(5) == 400);
  CHECK(NativeScalePercentForIndex(-1) == 100);
  CHECK(NativeScalePercentForIndex(6) == 100);

  CHECK(std::string(NativeScaleShortName(0)) == "50% (640x360)");
  CHECK(std::string(NativeScaleShortName(1)) == "75% (960x540)");
  CHECK(std::string(NativeScaleShortName(2)) == "100% (1280x720)");
  CHECK(std::string(NativeScaleShortName(3)) == "200% (2560x1440)");
  CHECK(std::string(NativeScaleShortName(4)) == "300% (3840x2160)");
  CHECK(std::string(NativeScaleShortName(5)) == "400% (5120x2880)");
  CHECK(std::string(NativeScaleShortName(-1)) == "100% (1280x720)");
  CHECK(std::string(NativeScaleShortName(6)) == "100% (1280x720)");

  // Explicit scale_pct overrides resolution_scale.
  CHECK(NativeScaleIndex(1, 50) == 0);
  CHECK(NativeScaleIndex(3, 50) == 0);
  CHECK(NativeScaleIndex(1, 75) == 1);
  CHECK(NativeScaleIndex(2, 100) == 2);
  CHECK(NativeScaleIndex(1, 200) == 3);
  CHECK(NativeScaleIndex(1, 300) == 4);
  CHECK(NativeScaleIndex(1, 400) == 5);
  // Clamping / nearest-preset behavior for hand-edited positive values.
  CHECK(NativeScaleIndex(1, 10) == 0);
  CHECK(NativeScaleIndex(1, 60) == 0);
  CHECK(NativeScaleIndex(1, 85) == 1);
  CHECK(NativeScaleIndex(1, 125) == 2);
  CHECK(NativeScaleIndex(1, 260) == 4);
  CHECK(NativeScaleIndex(1, 999) == 5);
  // scale_pct <= 0 falls back to resolution_scale.
  CHECK(NativeScaleIndex(-1, 0) == 2);
  CHECK(NativeScaleIndex(0, 0) == 2);
  CHECK(NativeScaleIndex(1, 0) == 2);
  CHECK(NativeScaleIndex(2, 0) == 3);
  CHECK(NativeScaleIndex(3, 0) == 4);
  CHECK(NativeScaleIndex(4, 0) == 5);
  CHECK(NativeScaleIndex(5, 0) == 5);
  CHECK(NativeScaleIndex(2, -10) == 3);
}

static void TestNativeFurChoices() {
  CHECK(kNativeFurChoices.size() == 3);
  CHECK(std::string(kNativeFurChoices[0].label) == "Off");
  CHECK(std::string(kNativeFurChoices[0].value) == "0");
  CHECK(std::string(kNativeFurChoices[1].label) == "Half (4 shells)");
  CHECK(std::string(kNativeFurChoices[1].value) == "1");
  CHECK(std::string(kNativeFurChoices[2].label) == "Full (8 shells)");
  CHECK(std::string(kNativeFurChoices[2].value) == "2");
  CHECK(NativeFurIndex(-5) == 0);
  CHECK(NativeFurIndex(0) == 0);
  CHECK(NativeFurIndex(1) == 1);
  CHECK(NativeFurIndex(2) == 2);
  CHECK(NativeFurIndex(3) == 2);
  CHECK(NativeFurIndex(99) == 2);
}

static void TestNativeReflectionsAndShadowScaleChoices() {
  CHECK(kNativeReflectionChoices.size() == 3);
  CHECK(std::string(kNativeReflectionChoices[0].label) == "Off");
  CHECK(std::string(kNativeReflectionChoices[0].value) == "0");
  CHECK(std::string(kNativeReflectionChoices[1].label) == "Half");
  CHECK(std::string(kNativeReflectionChoices[1].value) == "1");
  CHECK(std::string(kNativeReflectionChoices[2].label) == "Full");
  CHECK(std::string(kNativeReflectionChoices[2].value) == "2");
  CHECK(NativeReflectionsIndex(-5) == 0);
  CHECK(NativeReflectionsIndex(0) == 0);
  CHECK(NativeReflectionsIndex(1) == 1);
  CHECK(NativeReflectionsIndex(2) == 2);
  CHECK(NativeReflectionsIndex(9) == 2);

  CHECK(kNativeShadowScaleChoices.size() == 3);
  CHECK(std::string(kNativeShadowScaleChoices[0].label) == "Low (50%)");
  CHECK(std::string(kNativeShadowScaleChoices[0].value) == "50");
  CHECK(std::string(kNativeShadowScaleChoices[1].label) == "Native (100%)");
  CHECK(std::string(kNativeShadowScaleChoices[1].value) == "100");
  CHECK(std::string(kNativeShadowScaleChoices[2].label) == "High (200%)");
  CHECK(std::string(kNativeShadowScaleChoices[2].value) == "200");
  CHECK(NativeShadowScaleIndex(0) == 0);
  CHECK(NativeShadowScaleIndex(50) == 0);
  CHECK(NativeShadowScaleIndex(75) == 0);
  CHECK(NativeShadowScaleIndex(76) == 1);
  CHECK(NativeShadowScaleIndex(100) == 1);
  CHECK(NativeShadowScaleIndex(150) == 1);
  CHECK(NativeShadowScaleIndex(151) == 2);
  CHECK(NativeShadowScaleIndex(200) == 2);
  CHECK(NativeShadowScaleIndex(400) == 2);

  CHECK(kNativeFrameDelayChoices.size() == 6);
  CHECK(std::string(kNativeFrameDelayChoices[0].label) == "Auto (60 Hz VSync)");
  CHECK(std::string(kNativeFrameDelayChoices[0].value) == "-1");
  CHECK(std::string(kNativeFrameDelayChoices[1].label) == "Off");
  CHECK(std::string(kNativeFrameDelayChoices[1].value) == "0");
  CHECK(std::string(kNativeFrameDelayChoices[2].value) == "4");
  CHECK(std::string(kNativeFrameDelayChoices[3].value) == "6");
  CHECK(std::string(kNativeFrameDelayChoices[4].value) == "8");
  CHECK(std::string(kNativeFrameDelayChoices[5].value) == "10");
  CHECK(NativeFrameDelayIndex(-5) == 0);
  CHECK(NativeFrameDelayIndex(-1) == 0);
  CHECK(NativeFrameDelayIndex(0) == 1);
  CHECK(NativeFrameDelayIndex(4) == 2);
  CHECK(NativeFrameDelayIndex(6) == 3);
  CHECK(NativeFrameDelayIndex(8) == 4);
  CHECK(NativeFrameDelayIndex(10) == 5);
  CHECK(NativeFrameDelayIndex(1) == -1);
  CHECK(NativeFrameDelayIndex(5) == -1);
  CHECK(NativeFrameDelayIndex(12) == -1);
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
  // Any non-fight, paused, pause-menu overlay, replay, free camera, or KO slow-mo state stands down cleanly;
  // both DOA4 Online PC netplay and DOA ONLINE (fighters and spectators) are allowed.
  { auto x = s; x.scene_state = 3; CHECK(!SceneAllowsUnlocked(x)); }
  { auto x = s; x.fight_state = 1; CHECK(!SceneAllowsUnlocked(x)); }
  { auto x = s; x.fight_phase = 1; CHECK(!SceneAllowsUnlocked(x)); }
  { auto x = s; x.fight_phase = 4; CHECK(!SceneAllowsUnlocked(x)); }
  { auto x = s; x.pause_flag = 1; CHECK(!SceneAllowsUnlocked(x)); }
  { auto x = s; x.pause_menu = 1; CHECK(!SceneAllowsUnlocked(x)); }
  { auto x = s; x.replay_flag = 1; CHECK(!SceneAllowsUnlocked(x)); }
  { auto x = s; x.freecam_active = true; CHECK(!SceneAllowsUnlocked(x)); }
  { auto x = s; x.retail_online = 1; CHECK(SceneAllowsUnlocked(x)); }
  { auto x = s; x.retail_online = 1; x.pause_menu = 1; CHECK(!SceneAllowsUnlocked(x)); }
  { auto x = s; x.retail_online = 1; x.pause_flag = 1; CHECK(!SceneAllowsUnlocked(x)); }
  { auto x = s; x.retail_online = 1; x.time_scale = 0.5f; CHECK(!SceneAllowsUnlocked(x)); }
  { auto x = s; x.retail_online = 1; x.time_scale = std::nanf(""); CHECK(!SceneAllowsUnlocked(x)); }
  { auto x = s; x.retail_online = 1; x.fight_phase = 1; CHECK(!SceneAllowsUnlocked(x)); }
  { auto x = s; x.retail_online = 1; x.fight_phase = 4; CHECK(!SceneAllowsUnlocked(x)); }
  { auto x = s; x.retail_online = 1; x.replay_flag = 1; CHECK(!SceneAllowsUnlocked(x)); }
  { auto x = s; x.retail_online = 1; x.freecam_active = true; CHECK(!SceneAllowsUnlocked(x)); }
  // DOA ONLINE fullscreen spectator: fight_state=6, fight_phase=6, actual phase in received_phase (0x82FCC8E6).
  {
    auto sp = s;
    sp.retail_online = 1;
    sp.fight_state = kFightStateSpectate;
    sp.fight_phase = kFightPhaseSpectate;
    sp.received_phase = kFightPhaseActiveA;
    CHECK(SceneAllowsUnlocked(sp));
    sp.received_phase = kFightPhaseActiveB;
    CHECK(SceneAllowsUnlocked(sp));
    // Spectator stands down in intro/KO/outro/idle received phases, lobby PIP TV (scene_state=2), stalls, pause menu, slow-mo, or offline.
    { auto x = sp; x.received_phase = 0; CHECK(!SceneAllowsUnlocked(x)); }
    { auto x = sp; x.received_phase = 1; CHECK(!SceneAllowsUnlocked(x)); }
    { auto x = sp; x.received_phase = 4; CHECK(!SceneAllowsUnlocked(x)); }
    { auto x = sp; x.received_phase = 5; CHECK(!SceneAllowsUnlocked(x)); }
    { auto x = sp; x.scene_state = 2; CHECK(!SceneAllowsUnlocked(x)); }
    { auto x = sp; x.pause_flag = 1; CHECK(!SceneAllowsUnlocked(x)); }
    { auto x = sp; x.pause_menu = 1; CHECK(!SceneAllowsUnlocked(x)); }
    { auto x = sp; x.time_scale = 0.5f; CHECK(!SceneAllowsUnlocked(x)); }
    { auto x = sp; x.retail_online = 0; CHECK(!SceneAllowsUnlocked(x)); }
    // Camera/presentation transiently swaps fight_phase 6 -> received_phase; still gated on received_phase 2/3.
    { auto x = sp; x.fight_phase = kFightPhaseActiveA; CHECK(SceneAllowsUnlocked(x)); }
    { auto x = sp; x.fight_phase = kFightPhaseActiveA; x.received_phase = 4; CHECK(!SceneAllowsUnlocked(x)); }
  }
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
  TestRenderers();
  TestNativeRenderScales();
  TestNativeFurChoices();
  TestNativeReflectionsAndShadowScaleChoices();
  TestFrameRatesAndUnlockedGate();
  if (g_failures) {
    std::printf("%d check(s) failed\n", g_failures);
    return 1;
  }
  std::printf("graphics: all checks passed\n");
  return 0;
}
