// Host test for src/render/doa4_native_config.h (doa4_native configuration & lifecycle policy).
// Built and run by run_native_renderer_config_test.bat (pure game-only, POSIX-compatible).

#include "render/doa4_native_config.h"

#include <cstddef>
#include <cstdint>
#include <cstdio>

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

using doa4::native_render::ChooseNativePresentMode;
using doa4::native_render::ChooseNativePresentModeForRate;
using doa4::native_render::ComputeNativePrewarmWorkerCount;
using doa4::native_render::ComputeNativeRenderExtent;
using doa4::native_render::ComputePresentRect;
using doa4::native_render::DefaultShaderFormat;
using doa4::native_render::IsNativeDriverName;
using doa4::native_render::IsSwapchainDrawable;
using doa4::native_render::kDriverName;
using doa4::native_render::MaxIdleRtPoolBytes;
using doa4::native_render::NativeAspect;
using doa4::native_render::NativePostEffect;
using doa4::native_render::NativePresentMode;
using doa4::native_render::NativePresentModeSupport;
using doa4::native_render::NormalizeNativeFurMode;
using doa4::native_render::NormalizeNativeReflectionsMode;
using doa4::native_render::NormalizeNativeShadowScalePct;
using doa4::native_render::Platform;
using doa4::native_render::PresentRect;
using doa4::native_render::RenderExtent;
using doa4::native_render::ResolveNativeReflectionScalePct;
using doa4::native_render::ResolveNativeShaderFormat;
using doa4::native_render::ShaderFormatKind;
using doa4::native_render::ShouldClearSwapchainOnBlit;
using doa4::native_render::ShouldCycleResolveAlias;
using doa4::native_render::ShouldEmitNativeFurShell;
using doa4::native_render::ShouldFallbackD3d12ToVulkan;
using doa4::native_render::ShouldFoldExecuteIntoPresentCmd;
using doa4::native_render::ShouldShutdownImGuiBackend;
using doa4::native_render::ShouldStanddownUnlockedFps;
using doa4::native_render::ShouldUsePresentShader;
using doa4::native_render::ShowUnlockedFpsRestartPrompt;

constexpr bool RectEq(PresentRect a, PresentRect b) noexcept {
  return a.x == b.x && a.y == b.y && a.w == b.w && a.h == b.h;
}

constexpr bool ExtentEq(RenderExtent a, RenderExtent b) noexcept {
  return a.width == b.width && a.height == b.height;
}

// Compile-time constexpr verification.
static_assert(kDriverName == "doa4_native");
static_assert(IsNativeDriverName("doa4_native"));
static_assert(!IsNativeDriverName("d3d12"));
static_assert(!IsNativeDriverName("vulkan"));
static_assert(!IsNativeDriverName("any"));
static_assert(!IsNativeDriverName(""));

static_assert(DefaultShaderFormat(Platform::kWindows) == ShaderFormatKind::kDxbc);
static_assert(DefaultShaderFormat(Platform::kLinux) == ShaderFormatKind::kSpirv);
static_assert(DefaultShaderFormat(Platform::kMacOS) == ShaderFormatKind::kMsl);

static_assert(ResolveNativeShaderFormat(Platform::kWindows, "") == ShaderFormatKind::kDxbc);
static_assert(ResolveNativeShaderFormat(Platform::kWindows, "vulkan") == ShaderFormatKind::kSpirv);
static_assert(ResolveNativeShaderFormat(Platform::kWindows, "d3d12") == ShaderFormatKind::kDxbc);
static_assert(ResolveNativeShaderFormat(Platform::kWindows, "unknown") == ShaderFormatKind::kDxbc);
static_assert(ResolveNativeShaderFormat(Platform::kLinux, "") == ShaderFormatKind::kSpirv);
static_assert(ResolveNativeShaderFormat(Platform::kLinux, "d3d12") == ShaderFormatKind::kSpirv);
static_assert(ResolveNativeShaderFormat(Platform::kLinux, "vulkan") == ShaderFormatKind::kSpirv);
static_assert(ResolveNativeShaderFormat(Platform::kMacOS, "") == ShaderFormatKind::kMsl);
static_assert(ResolveNativeShaderFormat(Platform::kMacOS, "d3d12") == ShaderFormatKind::kMsl);
static_assert(ResolveNativeShaderFormat(Platform::kMacOS, "metal") == ShaderFormatKind::kMsl);
static_assert(ResolveNativeShaderFormat(Platform::kMacOS, "METAL") == ShaderFormatKind::kMsl);
static_assert(ResolveNativeShaderFormat(Platform::kMacOS, "msl") == ShaderFormatKind::kMsl);
static_assert(ResolveNativeShaderFormat(Platform::kMacOS, "MSL") == ShaderFormatKind::kMsl);
static_assert(ResolveNativeShaderFormat(Platform::kWindows, "metal") == ShaderFormatKind::kDxbc);
static_assert(ResolveNativeShaderFormat(Platform::kWindows, "msl") == ShaderFormatKind::kDxbc);
static_assert(ResolveNativeShaderFormat(Platform::kLinux, "metal") == ShaderFormatKind::kSpirv);
static_assert(ResolveNativeShaderFormat(Platform::kLinux, "msl") == ShaderFormatKind::kSpirv);

static_assert(!ShouldStanddownUnlockedFps(true, 120));
static_assert(!ShouldStanddownUnlockedFps(true, 240));
static_assert(!ShouldStanddownUnlockedFps(true, 0));
static_assert(!ShouldStanddownUnlockedFps(true, 60));
static_assert(!ShouldStanddownUnlockedFps(false, 120));
static_assert(!ShouldStanddownUnlockedFps(false, 240));
static_assert(!ShouldStanddownUnlockedFps(false, 0));
static_assert(!ShouldStanddownUnlockedFps(false, 60));

static_assert(!ShowUnlockedFpsRestartPrompt(true, 120, 60));
static_assert(!ShowUnlockedFpsRestartPrompt(true, 60, 120));
static_assert(!ShowUnlockedFpsRestartPrompt(true, 240, 60));
static_assert(!ShowUnlockedFpsRestartPrompt(true, 0, 60));
static_assert(!ShowUnlockedFpsRestartPrompt(true, 60, 60));
static_assert(ShowUnlockedFpsRestartPrompt(false, 120, 60));
static_assert(ShowUnlockedFpsRestartPrompt(false, 60, 120));
static_assert(!ShowUnlockedFpsRestartPrompt(false, 60, 60));

static_assert(RectEq(ComputePresentRect(1920, 1080, 1280, 720, true), {0, 0, 1920, 1080}));
static_assert(RectEq(ComputePresentRect(2560, 1080, 1280, 720, true), {320, 0, 1920, 1080}));
static_assert(RectEq(ComputePresentRect(2560, 1080, 1280, 720, false), {0, 0, 2560, 1080}));
static_assert(RectEq(ComputePresentRect(0, 1080, 1280, 720, true), {0, 0, 0, 0}));
static_assert(RectEq(ComputePresentRect(1920, 0, 1280, 720, true), {0, 0, 0, 0}));

static_assert(IsSwapchainDrawable(true, true, 1280, 720));
static_assert(!IsSwapchainDrawable(false, true, 1280, 720));
static_assert(!IsSwapchainDrawable(true, false, 1280, 720));
static_assert(!IsSwapchainDrawable(true, true, 0, 720));
static_assert(!IsSwapchainDrawable(true, true, 1280, 0));

static_assert(ShouldShutdownImGuiBackend(true, true));
static_assert(!ShouldShutdownImGuiBackend(false, true));
static_assert(!ShouldShutdownImGuiBackend(true, false));
static_assert(!ShouldShutdownImGuiBackend(false, false));

static_assert(ExtentEq(ComputeNativeRenderExtent(1, 0), {1280u, 720u}));
static_assert(ExtentEq(ComputeNativeRenderExtent(2, 0), {2560u, 1440u}));
static_assert(ExtentEq(ComputeNativeRenderExtent(5, 0), {6400u, 3600u}));
static_assert(ExtentEq(ComputeNativeRenderExtent(0, 0), {1280u, 720u}));
static_assert(ExtentEq(ComputeNativeRenderExtent(9, 0), {6400u, 3600u}));
static_assert(ExtentEq(ComputeNativeRenderExtent(2, 50), {640u, 360u}));
static_assert(ExtentEq(ComputeNativeRenderExtent(1, 75), {960u, 540u}));
static_assert(ExtentEq(ComputeNativeRenderExtent(1, 100), {1280u, 720u}));
static_assert(ExtentEq(ComputeNativeRenderExtent(1, 200), {2560u, 1440u}));
static_assert(ExtentEq(ComputeNativeRenderExtent(1, 300), {3840u, 2160u}));
static_assert(ExtentEq(ComputeNativeRenderExtent(1, 400), {5120u, 2880u}));
static_assert(ExtentEq(ComputeNativeRenderExtent(1, 10), {640u, 360u}));
static_assert(ExtentEq(ComputeNativeRenderExtent(1, 999), {5120u, 2880u}));

// Native-aspect ultrawide extents (64:27 for 21:9 matching camera_aspect 27/64, 32:9 for 32:9).
static_assert(ExtentEq(ComputeNativeRenderExtent(1, 100, NativeAspect::k16x9), {1280u, 720u}));
static_assert(ExtentEq(ComputeNativeRenderExtent(1, 50, NativeAspect::k21x9), {854u, 360u}));
static_assert(ExtentEq(ComputeNativeRenderExtent(1, 75, NativeAspect::k21x9), {1280u, 540u}));
static_assert(ExtentEq(ComputeNativeRenderExtent(1, 100, NativeAspect::k21x9), {1706u, 720u}));
static_assert(ExtentEq(ComputeNativeRenderExtent(1, 200, NativeAspect::k21x9), {3414u, 1440u}));
static_assert(ExtentEq(ComputeNativeRenderExtent(1, 300, NativeAspect::k21x9), {5120u, 2160u}));
static_assert(ExtentEq(ComputeNativeRenderExtent(1, 400, NativeAspect::k21x9), {6826u, 2880u}));
static_assert(ExtentEq(ComputeNativeRenderExtent(5, 0, NativeAspect::k21x9), {8192u, 3456u}));
static_assert(ExtentEq(ComputeNativeRenderExtent(1, 50, NativeAspect::k32x9), {1280u, 360u}));
static_assert(ExtentEq(ComputeNativeRenderExtent(1, 75, NativeAspect::k32x9), {1920u, 540u}));
static_assert(ExtentEq(ComputeNativeRenderExtent(1, 100, NativeAspect::k32x9), {2560u, 720u}));
static_assert(ExtentEq(ComputeNativeRenderExtent(1, 200, NativeAspect::k32x9), {5120u, 1440u}));
static_assert(ExtentEq(ComputeNativeRenderExtent(1, 300, NativeAspect::k32x9), {7680u, 2160u}));
static_assert(ExtentEq(ComputeNativeRenderExtent(1, 400, NativeAspect::k32x9), {8192u, 2304u}));
static_assert(ExtentEq(ComputeNativeRenderExtent(5, 0, NativeAspect::k32x9), {8192u, 2304u}));

static_assert(NormalizeNativeReflectionsMode(-1) == 0);
static_assert(NormalizeNativeReflectionsMode(0) == 0);
static_assert(NormalizeNativeReflectionsMode(1) == 1);
static_assert(NormalizeNativeReflectionsMode(2) == 2);
static_assert(NormalizeNativeReflectionsMode(9) == 2);
static_assert(ResolveNativeReflectionScalePct(0) == 100u);
static_assert(ResolveNativeReflectionScalePct(1) == 50u);
static_assert(ResolveNativeReflectionScalePct(2) == 100u);
static_assert(NormalizeNativeShadowScalePct(0) == 50);
static_assert(NormalizeNativeShadowScalePct(50) == 50);
static_assert(NormalizeNativeShadowScalePct(75) == 50);
static_assert(NormalizeNativeShadowScalePct(76) == 100);
static_assert(NormalizeNativeShadowScalePct(100) == 100);
static_assert(NormalizeNativeShadowScalePct(150) == 100);
static_assert(NormalizeNativeShadowScalePct(151) == 200);
static_assert(NormalizeNativeShadowScalePct(200) == 200);
static_assert(NormalizeNativeShadowScalePct(400) == 200);

static_assert(NormalizeNativeFurMode(-1) == 0);
static_assert(NormalizeNativeFurMode(0) == 0);
static_assert(NormalizeNativeFurMode(1) == 1);
static_assert(NormalizeNativeFurMode(2) == 2);
static_assert(NormalizeNativeFurMode(7) == 2);

static_assert(!ShouldEmitNativeFurShell(0, 0u));
static_assert(!ShouldEmitNativeFurShell(0, 1u));
static_assert(ShouldEmitNativeFurShell(1, 0u));
static_assert(!ShouldEmitNativeFurShell(1, 1u));
static_assert(ShouldEmitNativeFurShell(1, 6u));
static_assert(!ShouldEmitNativeFurShell(1, 7u));
static_assert(ShouldEmitNativeFurShell(2, 0u));
static_assert(ShouldEmitNativeFurShell(2, 7u));

static_assert(!ShouldUsePresentShader(NativePostEffect::kNone, false));
static_assert(ShouldUsePresentShader(NativePostEffect::kNone, true));
static_assert(ShouldUsePresentShader(NativePostEffect::kFxaa, false));
static_assert(ShouldUsePresentShader(NativePostEffect::kFxaa, true));
static_assert(ShouldUsePresentShader(NativePostEffect::kFxaaExtreme, false));
static_assert(ShouldUsePresentShader(NativePostEffect::kFxaaExtreme, true));

static_assert(!ShouldCycleResolveAlias(ShaderFormatKind::kSpirv, false, false));
static_assert(!ShouldCycleResolveAlias(ShaderFormatKind::kSpirv, true, false));
static_assert(!ShouldCycleResolveAlias(ShaderFormatKind::kSpirv, false, true));
static_assert(!ShouldCycleResolveAlias(ShaderFormatKind::kSpirv, true, true));
static_assert(!ShouldCycleResolveAlias(ShaderFormatKind::kDxbc, false, false));
static_assert(!ShouldCycleResolveAlias(ShaderFormatKind::kDxbc, true, false));
static_assert(!ShouldCycleResolveAlias(ShaderFormatKind::kDxbc, false, true));
static_assert(!ShouldCycleResolveAlias(ShaderFormatKind::kDxbc, true, true));
static_assert(!ShouldClearSwapchainOnBlit(1280, 720, PresentRect{0, 0, 1280, 720}));
static_assert(ShouldClearSwapchainOnBlit(1920, 1080, PresentRect{0, 40, 1920, 1000}));
static_assert(ComputeNativePrewarmWorkerCount(2u) == 1u);
static_assert(ComputeNativePrewarmWorkerCount(8u) == 4u);
static_assert(!ShouldCycleResolveAlias(ShaderFormatKind::kMsl, false, false));
static_assert(ShouldCycleResolveAlias(ShaderFormatKind::kMsl, true, false));
static_assert(ShouldCycleResolveAlias(ShaderFormatKind::kMsl, false, true));

static_assert(!ShouldFoldExecuteIntoPresentCmd(ShaderFormatKind::kSpirv, 0u));
static_assert(ShouldFoldExecuteIntoPresentCmd(ShaderFormatKind::kSpirv, 1u));
static_assert(!ShouldFoldExecuteIntoPresentCmd(ShaderFormatKind::kSpirv, 2u));
static_assert(!ShouldFoldExecuteIntoPresentCmd(ShaderFormatKind::kSpirv, 5u));
static_assert(!ShouldFoldExecuteIntoPresentCmd(ShaderFormatKind::kDxbc, 0u));
static_assert(!ShouldFoldExecuteIntoPresentCmd(ShaderFormatKind::kDxbc, 1u));
static_assert(!ShouldFoldExecuteIntoPresentCmd(ShaderFormatKind::kDxbc, 2u));
static_assert(!ShouldFoldExecuteIntoPresentCmd(ShaderFormatKind::kMsl, 1u));

static_assert(MaxIdleRtPoolBytes(ShaderFormatKind::kSpirv) == size_t{128u} * 1024u * 1024u);
static_assert(MaxIdleRtPoolBytes(ShaderFormatKind::kDxbc) == size_t{512u} * 1024u * 1024u);
static_assert(MaxIdleRtPoolBytes(ShaderFormatKind::kMsl) == size_t{512u} * 1024u * 1024u);

static_assert(ShouldFallbackD3d12ToVulkan(Platform::kWindows, "", ShaderFormatKind::kDxbc));
static_assert(ShouldFallbackD3d12ToVulkan(Platform::kWindows, "auto", ShaderFormatKind::kDxbc));
static_assert(ShouldFallbackD3d12ToVulkan(Platform::kWindows, "unknown", ShaderFormatKind::kDxbc));
static_assert(!ShouldFallbackD3d12ToVulkan(Platform::kWindows, "d3d12", ShaderFormatKind::kDxbc));
static_assert(!ShouldFallbackD3d12ToVulkan(Platform::kWindows, "D3D12", ShaderFormatKind::kDxbc));
static_assert(!ShouldFallbackD3d12ToVulkan(Platform::kWindows, "D3d12", ShaderFormatKind::kDxbc));
static_assert(!ShouldFallbackD3d12ToVulkan(Platform::kWindows, "vulkan", ShaderFormatKind::kSpirv));
static_assert(!ShouldFallbackD3d12ToVulkan(Platform::kWindows, "", ShaderFormatKind::kSpirv));
static_assert(!ShouldFallbackD3d12ToVulkan(Platform::kLinux, "", ShaderFormatKind::kDxbc));
static_assert(!ShouldFallbackD3d12ToVulkan(Platform::kMacOS, "", ShaderFormatKind::kDxbc));

void TestIsNativeDriverName() {
  CHECK(kDriverName == "doa4_native");
  CHECK(IsNativeDriverName("doa4_native") == true);
  CHECK(IsNativeDriverName("d3d12") == false);
  CHECK(IsNativeDriverName("vulkan") == false);
  CHECK(IsNativeDriverName("any") == false);
  CHECK(IsNativeDriverName("") == false);
  CHECK(IsNativeDriverName("DOA4_NATIVE") == false);
}

void TestDefaultShaderFormat() {
  CHECK(DefaultShaderFormat(Platform::kWindows) == ShaderFormatKind::kDxbc);
  CHECK(DefaultShaderFormat(Platform::kLinux) == ShaderFormatKind::kSpirv);
  CHECK(DefaultShaderFormat(Platform::kMacOS) == ShaderFormatKind::kMsl);
}

void TestResolveNativeShaderFormat() {
  CHECK(ResolveNativeShaderFormat(Platform::kWindows, "") == ShaderFormatKind::kDxbc);
  CHECK(ResolveNativeShaderFormat(Platform::kWindows, "vulkan") == ShaderFormatKind::kSpirv);
  CHECK(ResolveNativeShaderFormat(Platform::kWindows, "VULKAN") == ShaderFormatKind::kSpirv);
  CHECK(ResolveNativeShaderFormat(Platform::kWindows, "d3d12") == ShaderFormatKind::kDxbc);
  CHECK(ResolveNativeShaderFormat(Platform::kWindows, "D3D12") == ShaderFormatKind::kDxbc);
  CHECK(ResolveNativeShaderFormat(Platform::kWindows, "bogus") == ShaderFormatKind::kDxbc);
  CHECK(ResolveNativeShaderFormat(Platform::kLinux, "") == ShaderFormatKind::kSpirv);
  CHECK(ResolveNativeShaderFormat(Platform::kLinux, "vulkan") == ShaderFormatKind::kSpirv);
  CHECK(ResolveNativeShaderFormat(Platform::kLinux, "d3d12") == ShaderFormatKind::kSpirv);
  CHECK(ResolveNativeShaderFormat(Platform::kMacOS, "") == ShaderFormatKind::kMsl);
  CHECK(ResolveNativeShaderFormat(Platform::kMacOS, "vulkan") == ShaderFormatKind::kSpirv);
  CHECK(ResolveNativeShaderFormat(Platform::kMacOS, "d3d12") == ShaderFormatKind::kMsl);
  CHECK(ResolveNativeShaderFormat(Platform::kMacOS, "metal") == ShaderFormatKind::kMsl);
  CHECK(ResolveNativeShaderFormat(Platform::kMacOS, "METAL") == ShaderFormatKind::kMsl);
  CHECK(ResolveNativeShaderFormat(Platform::kMacOS, "msl") == ShaderFormatKind::kMsl);
  CHECK(ResolveNativeShaderFormat(Platform::kMacOS, "MSL") == ShaderFormatKind::kMsl);
  CHECK(ResolveNativeShaderFormat(Platform::kWindows, "metal") == ShaderFormatKind::kDxbc);
  CHECK(ResolveNativeShaderFormat(Platform::kWindows, "msl") == ShaderFormatKind::kDxbc);
  CHECK(ResolveNativeShaderFormat(Platform::kLinux, "metal") == ShaderFormatKind::kSpirv);
  CHECK(ResolveNativeShaderFormat(Platform::kLinux, "msl") == ShaderFormatKind::kSpirv);
}

void TestShouldStanddownUnlockedFps() {
  CHECK(ShouldStanddownUnlockedFps(true, 120) == false);
  CHECK(ShouldStanddownUnlockedFps(true, 240) == false);
  CHECK(ShouldStanddownUnlockedFps(true, 0) == false);
  CHECK(ShouldStanddownUnlockedFps(true, 60) == false);
  CHECK(ShouldStanddownUnlockedFps(false, 120) == false);
  CHECK(ShouldStanddownUnlockedFps(false, 240) == false);
  CHECK(ShouldStanddownUnlockedFps(false, 0) == false);
  CHECK(ShouldStanddownUnlockedFps(false, 60) == false);
}

void TestShowUnlockedFpsRestartPrompt() {
  CHECK(ShowUnlockedFpsRestartPrompt(true, 120, 60) == false);
  CHECK(ShowUnlockedFpsRestartPrompt(true, 60, 120) == false);
  CHECK(ShowUnlockedFpsRestartPrompt(true, 240, 60) == false);
  CHECK(ShowUnlockedFpsRestartPrompt(true, 0, 60) == false);
  CHECK(ShowUnlockedFpsRestartPrompt(true, 60, 60) == false);
  CHECK(ShowUnlockedFpsRestartPrompt(false, 120, 60) == true);
  CHECK(ShowUnlockedFpsRestartPrompt(false, 60, 120) == true);
  CHECK(ShowUnlockedFpsRestartPrompt(false, 60, 60) == false);
}

void TestComputePresentRect() {
  CHECK(RectEq(ComputePresentRect(1920, 1080, 1280, 720, true), {0, 0, 1920, 1080}));
  CHECK(RectEq(ComputePresentRect(2560, 1080, 1280, 720, true), {320, 0, 1920, 1080}));
  CHECK(RectEq(ComputePresentRect(2560, 1080, 1280, 720, false), {0, 0, 2560, 1080}));
  // Taller than 16:9 window -> letterboxed top/bottom.
  CHECK(RectEq(ComputePresentRect(1280, 1024, 1280, 720, true), {0, 152, 1280, 720}));
  // Degenerate window sizes.
  CHECK(RectEq(ComputePresentRect(0, 1080, 1280, 720, true), {0, 0, 0, 0}));
  CHECK(RectEq(ComputePresentRect(1920, 0, 1280, 720, true), {0, 0, 0, 0}));
  CHECK(RectEq(ComputePresentRect(-100, 1080, 1280, 720, true), {0, 0, 0, 0}));
  CHECK(RectEq(ComputePresentRect(1920, -100, 1280, 720, false), {0, 0, 0, 0}));
  // Degenerate source size with valid window fills window without div-by-zero.
  CHECK(RectEq(ComputePresentRect(1920, 1080, 0, 720, true), {0, 0, 1920, 1080}));
  CHECK(RectEq(ComputePresentRect(1920, 1080, 1280, 0, true), {0, 0, 1920, 1080}));
}

void TestIsSwapchainDrawable() {
  CHECK(IsSwapchainDrawable(true, true, 1280, 720) == true);
  CHECK(IsSwapchainDrawable(false, true, 1280, 720) == false);
  CHECK(IsSwapchainDrawable(true, false, 1280, 720) == false);
  CHECK(IsSwapchainDrawable(true, true, 0, 720) == false);
  CHECK(IsSwapchainDrawable(true, true, 1280, 0) == false);
  CHECK(IsSwapchainDrawable(true, false, 0, 0) == false);
  CHECK(IsSwapchainDrawable(false, false, 0, 0) == false);
}

void TestShouldShutdownImGuiBackend() {
  CHECK(ShouldShutdownImGuiBackend(true, true) == true);
  CHECK(ShouldShutdownImGuiBackend(false, true) == false);
  CHECK(ShouldShutdownImGuiBackend(true, false) == false);
  CHECK(ShouldShutdownImGuiBackend(false, false) == false);
}

void TestComputeNativeRenderExtent() {
  // scale_pct == 0 follows resolution_scale clamped to [1, 5].
  CHECK(ExtentEq(ComputeNativeRenderExtent(1, 0), {1280u, 720u}));
  CHECK(ExtentEq(ComputeNativeRenderExtent(2, 0), {2560u, 1440u}));
  CHECK(ExtentEq(ComputeNativeRenderExtent(3, 0), {3840u, 2160u}));
  CHECK(ExtentEq(ComputeNativeRenderExtent(4, 0), {5120u, 2880u}));
  CHECK(ExtentEq(ComputeNativeRenderExtent(5, 0), {6400u, 3600u}));
  CHECK(ExtentEq(ComputeNativeRenderExtent(0, 0), {1280u, 720u}));
  CHECK(ExtentEq(ComputeNativeRenderExtent(-3, 0), {1280u, 720u}));
  CHECK(ExtentEq(ComputeNativeRenderExtent(9, 0), {6400u, 3600u}));
  CHECK(ExtentEq(ComputeNativeRenderExtent(2, -50), {2560u, 1440u}));

  // Explicit scale_pct overrides resolution_scale and clamps to [50, 400].
  CHECK(ExtentEq(ComputeNativeRenderExtent(4, 50), {640u, 360u}));
  CHECK(ExtentEq(ComputeNativeRenderExtent(1, 75), {960u, 540u}));
  CHECK(ExtentEq(ComputeNativeRenderExtent(3, 100), {1280u, 720u}));
  CHECK(ExtentEq(ComputeNativeRenderExtent(1, 150), {1920u, 1080u}));
  CHECK(ExtentEq(ComputeNativeRenderExtent(1, 200), {2560u, 1440u}));
  CHECK(ExtentEq(ComputeNativeRenderExtent(1, 300), {3840u, 2160u}));
  CHECK(ExtentEq(ComputeNativeRenderExtent(1, 400), {5120u, 2880u}));
  CHECK(ExtentEq(ComputeNativeRenderExtent(2, 10), {640u, 360u}));
  CHECK(ExtentEq(ComputeNativeRenderExtent(2, 49), {640u, 360u}));
  CHECK(ExtentEq(ComputeNativeRenderExtent(1, 401), {5120u, 2880u}));
  CHECK(ExtentEq(ComputeNativeRenderExtent(1, 999), {5120u, 2880u}));

  // Arbitrary intermediate scale percentages always produce positive even dimensions.
  for (int32_t pct = 50; pct <= 400; ++pct) {
    const RenderExtent e = ComputeNativeRenderExtent(1, pct);
    CHECK(e.width >= 640u && e.width <= 5120u && (e.width & 1u) == 0u);
    CHECK(e.height >= 360u && e.height <= 2880u && (e.height & 1u) == 0u);
  }
}

void TestFurShellPolicy() {
  CHECK(NormalizeNativeFurMode(-100) == 0);
  CHECK(NormalizeNativeFurMode(-1) == 0);
  CHECK(NormalizeNativeFurMode(0) == 0);
  CHECK(NormalizeNativeFurMode(1) == 1);
  CHECK(NormalizeNativeFurMode(2) == 2);
  CHECK(NormalizeNativeFurMode(3) == 2);
  CHECK(NormalizeNativeFurMode(99) == 2);

  for (uint32_t shell = 0u; shell < 8u; ++shell) {
    CHECK(!ShouldEmitNativeFurShell(0, shell));
    CHECK(!ShouldEmitNativeFurShell(-5, shell));
    CHECK(ShouldEmitNativeFurShell(1, shell) == ((shell & 1u) == 0u));
    CHECK(ShouldEmitNativeFurShell(2, shell));
    CHECK(ShouldEmitNativeFurShell(9, shell));
  }
}

void TestPresentPacingPoolTrimAndPooledRtInitOps() {
  using namespace doa4::native_render;
  // Minimized or occluded windows always skip swapchain acquire/present.
  {
    NativePresentPolicyInput in{};
    in.focused = true;
    in.minimized = true;
    in.has_guest_frame = true;
    in.force_present = true;
    in.elapsed_since_present_ns = 1000000000LL;
    CHECK(DecideNativePresentAction(in) == NativePresentAction::kSkip);
  }
  {
    NativePresentPolicyInput in{};
    in.focused = true;
    in.occluded = true;
    in.has_guest_frame = true;
    in.force_present = true;
    in.elapsed_since_present_ns = 1000000000LL;
    CHECK(DecideNativePresentAction(in) == NativePresentAction::kSkip);
  }

  // Focused + new guest frame presents immediately (blocking) regardless of elapsed time.
  {
    NativePresentPolicyInput in{};
    in.focused = true;
    in.has_guest_frame = true;
    in.elapsed_since_present_ns = 1000000LL;  // 1 ms
    CHECK(DecideNativePresentAction(in) == NativePresentAction::kPresentBlocking);
  }

  // Focused + idle skips redundant blits across a full 60 Hz frame (> 16.67 ms), and uses
  // non-blocking acquire at/above kFocusedIdlePresentIntervalNs so idle repaints cannot steal a
  // VSync slot from a slightly late guest frame. Explicit force_present and clock jumps still
  // present blocking.
  {
    CHECK(kFocusedIdlePresentIntervalNs > 16667000LL);
    NativePresentPolicyInput in{};
    in.focused = true;
    in.has_guest_frame = false;
    in.elapsed_since_present_ns = 16667000LL;  // 16.67 ms (1 full 60 Hz tick)
    CHECK(DecideNativePresentAction(in) == NativePresentAction::kSkip);
    in.elapsed_since_present_ns = kFocusedIdlePresentIntervalNs - 1LL;
    CHECK(DecideNativePresentAction(in) == NativePresentAction::kSkip);
    in.elapsed_since_present_ns = kFocusedIdlePresentIntervalNs;
    CHECK(DecideNativePresentAction(in) == NativePresentAction::kPresentNonBlocking);
    in.elapsed_since_present_ns = 0LL;
    in.force_present = true;
    CHECK(DecideNativePresentAction(in) == NativePresentAction::kPresentBlocking);
    // Negative elapsed (clock jump) fails safe to presenting.
    in.force_present = false;
    in.elapsed_since_present_ns = -1LL;
    CHECK(DecideNativePresentAction(in) == NativePresentAction::kPresentBlocking);
  }

  // Unfocused visible window uses non-blocking acquire immediately on fresh guest frames
  // (60 FPS for multi-monitor/gamepad play) and throttles idle repaints to ~4 Hz (250 ms).
  {
    NativePresentPolicyInput in{};
    in.focused = false;
    in.has_guest_frame = true;
    in.elapsed_since_present_ns = 1000000LL;  // 1 ms
    CHECK(DecideNativePresentAction(in) == NativePresentAction::kPresentNonBlocking);
  }
  {
    NativePresentPolicyInput in{};
    in.focused = false;
    in.has_guest_frame = false;
    in.elapsed_since_present_ns = kUnfocusedIdlePresentIntervalNs - 1LL;
    CHECK(DecideNativePresentAction(in) == NativePresentAction::kSkip);
    in.elapsed_since_present_ns = kUnfocusedIdlePresentIntervalNs;
    CHECK(DecideNativePresentAction(in) == NativePresentAction::kPresentNonBlocking);
    in.elapsed_since_present_ns = 0LL;
    in.force_present = true;
    CHECK(DecideNativePresentAction(in) == NativePresentAction::kPresentNonBlocking);
  }

  // Idle pool trim fires once on active -> inactive transitions only.
  CHECK(ShouldTrimIdlePoolsOnVisibilityChange(true, false, false, false) == true);
  CHECK(ShouldTrimIdlePoolsOnVisibilityChange(true, true, true, false) == true);
  CHECK(ShouldTrimIdlePoolsOnVisibilityChange(true, true, false, true) == true);
  CHECK(ShouldTrimIdlePoolsOnVisibilityChange(true, true, false, false) == false);
  CHECK(ShouldTrimIdlePoolsOnVisibilityChange(false, false, false, false) == false);
  CHECK(ShouldTrimIdlePoolsOnVisibilityChange(false, false, true, false) == false);
  CHECK(ShouldTrimIdlePoolsOnVisibilityChange(false, true, false, false) == false);

  // Recycled pooled RT/DS upgrades LOAD -> CLEAR on first use without touching unwanted targets.
  {
    const PooledRtInitLoadOps ops = ResolvePooledRtInitLoadOps(
        /*want_color=*/true, /*req_clear_color=*/false, /*color_needs_init_clear=*/true,
        /*want_depth=*/true, /*req_clear_depth=*/false, /*req_clear_stencil=*/false,
        /*depth_needs_init_clear=*/true);
    CHECK(ops.clear_color && ops.clear_depth && ops.clear_stencil);
  }
  {
    const PooledRtInitLoadOps ops = ResolvePooledRtInitLoadOps(
        /*want_color=*/true, /*req_clear_color=*/false, /*color_needs_init_clear=*/false,
        /*want_depth=*/true, /*req_clear_depth=*/true, /*req_clear_stencil=*/false,
        /*depth_needs_init_clear=*/false);
    CHECK(!ops.clear_color && ops.clear_depth && !ops.clear_stencil);
  }
  {
    const PooledRtInitLoadOps ops = ResolvePooledRtInitLoadOps(
        /*want_color=*/false, /*req_clear_color=*/true, /*color_needs_init_clear=*/true,
        /*want_depth=*/false, /*req_clear_depth=*/true, /*req_clear_stencil=*/true,
        /*depth_needs_init_clear=*/true);
    CHECK(!ops.clear_color && !ops.clear_depth && !ops.clear_stencil);
  }
}

void TestNativeCompatGuestSettings() {
  using namespace doa4::native_render;
  // Every netplay hand-off GPU setting carried for Windows (10 gpu.xenos + 2 gpu.d3d12)
  // and POSIX (10 gpu.xenos + 2 gpu.vulkan) must be registered as a compat setting under
  // doa4_native so mixed doa4_native <-> Xenos (d3d12/vulkan) sessions do not refuse hand-offs.
  static constexpr const char* kWinCarried[] = {
      "readback_resolve",
      "readback_resolve_half_pixel_offset",
      "readback_memexport",
      "readback_memexport_fast",
      "d3d12_readback_resolve",
      "d3d12_readback_memexport",
      "query_occlusion_fake_sample_count",
      "occlusion_query_enable",
      "clear_memory_page_state",
      "gpu_upload_prefetch",
      "gpu_submit_snapshot",
      "async_shader_compilation",
  };
  static constexpr const char* kPosixCarried[] = {
      "readback_resolve",
      "readback_resolve_half_pixel_offset",
      "readback_memexport",
      "readback_memexport_fast",
      "vulkan_readback_resolve",
      "vulkan_readback_memexport",
      "query_occlusion_fake_sample_count",
      "occlusion_query_enable",
      "clear_memory_page_state",
      "gpu_upload_prefetch",
      "gpu_submit_snapshot",
      "async_shader_compilation",
  };
  for (const char* name : kWinCarried) {
    CHECK(FindNativeCompatGuestSetting(Platform::kWindows, name) != nullptr);
  }
  CHECK(FindNativeCompatGuestSetting(Platform::kWindows, "vulkan_readback_resolve") == nullptr);
  CHECK(FindNativeCompatGuestSetting(Platform::kWindows, "vulkan_readback_memexport") == nullptr);
  for (const char* name : kPosixCarried) {
    CHECK(FindNativeCompatGuestSetting(Platform::kLinux, name) != nullptr);
    CHECK(FindNativeCompatGuestSetting(Platform::kMacOS, name) != nullptr);
  }
  CHECK(FindNativeCompatGuestSetting(Platform::kLinux, "d3d12_readback_resolve") == nullptr);
  CHECK(FindNativeCompatGuestSetting(Platform::kLinux, "d3d12_readback_memexport") == nullptr);

  // Spot-check defaults match XenosSettings / D3D12Settings / VulkanSettings verbatim.
  const NativeCompatSettingSpec* rr =
      FindNativeCompatGuestSetting(Platform::kWindows, "readback_resolve");
  CHECK(rr != nullptr && rr->owner == "gpu.xenos" && rr->default_text == "none");
  const NativeCompatSettingSpec* rm =
      FindNativeCompatGuestSetting(Platform::kWindows, "readback_memexport");
  CHECK(rm != nullptr && rm->owner == "gpu.xenos" && rm->default_text == "true");
  const NativeCompatSettingSpec* occ =
      FindNativeCompatGuestSetting(Platform::kWindows, "query_occlusion_fake_sample_count");
  CHECK(occ != nullptr && occ->owner == "gpu.xenos" && occ->default_text == "1000");
  const NativeCompatSettingSpec* d3d_rr =
      FindNativeCompatGuestSetting(Platform::kWindows, "d3d12_readback_resolve");
  CHECK(d3d_rr != nullptr && d3d_rr->owner == "gpu.d3d12" && d3d_rr->default_text == "false");
  const NativeCompatSettingSpec* vk_rm =
      FindNativeCompatGuestSetting(Platform::kLinux, "vulkan_readback_memexport");
  CHECK(vk_rm != nullptr && vk_rm->owner == "gpu.vulkan" && vk_rm->default_text == "false");
  CHECK(FindNativeCompatGuestSetting(Platform::kWindows, "unknown_setting") == nullptr);
}

void TestShouldUsePresentShader() {
  CHECK(!ShouldUsePresentShader(NativePostEffect::kNone, false));
  CHECK(ShouldUsePresentShader(NativePostEffect::kNone, true));
  CHECK(ShouldUsePresentShader(NativePostEffect::kFxaa, false));
  CHECK(ShouldUsePresentShader(NativePostEffect::kFxaa, true));
  CHECK(ShouldUsePresentShader(NativePostEffect::kFxaaExtreme, false));
  CHECK(ShouldUsePresentShader(NativePostEffect::kFxaaExtreme, true));
}

void TestVulkanVramPolicy() {
  // Both Vulkan (SPIR-V) and D3D12 (DXBC) execute FIFO with SDL3 resource barriers, so resolve
  // alias passes never cycle duplicate full-res RTs under frames_in_flight=3. Metal preserves
  // full_dst || is_new.
  CHECK(!ShouldCycleResolveAlias(ShaderFormatKind::kSpirv, false, false));
  CHECK(!ShouldCycleResolveAlias(ShaderFormatKind::kSpirv, true, false));
  CHECK(!ShouldCycleResolveAlias(ShaderFormatKind::kSpirv, false, true));
  CHECK(!ShouldCycleResolveAlias(ShaderFormatKind::kSpirv, true, true));

  CHECK(!ShouldCycleResolveAlias(ShaderFormatKind::kDxbc, false, false));
  CHECK(!ShouldCycleResolveAlias(ShaderFormatKind::kDxbc, true, false));
  CHECK(!ShouldCycleResolveAlias(ShaderFormatKind::kDxbc, false, true));
  CHECK(!ShouldCycleResolveAlias(ShaderFormatKind::kDxbc, true, true));

  CHECK(!ShouldCycleResolveAlias(ShaderFormatKind::kMsl, false, false));
  CHECK(ShouldCycleResolveAlias(ShaderFormatKind::kMsl, true, false));
  CHECK(ShouldCycleResolveAlias(ShaderFormatKind::kMsl, false, true));
  CHECK(ShouldCycleResolveAlias(ShaderFormatKind::kMsl, true, true));

  // Full-swapchain present blit skips full-surface clear; letterbox/pillarbox margins keep clear.
  CHECK(!ShouldClearSwapchainOnBlit(1280, 720, PresentRect{0, 0, 1280, 720}));
  CHECK(ShouldClearSwapchainOnBlit(1920, 1080, PresentRect{0, 40, 1920, 1000}));
  CHECK(ShouldClearSwapchainOnBlit(2560, 1080, PresentRect{320, 0, 1920, 1080}));
  CHECK(ShouldClearSwapchainOnBlit(0, 720, PresentRect{0, 0, 0, 720}));

  // Low-core CPUs cap shader-prewarm workers to 1; higher-core CPUs clamp hw/2 to [2, 8].
  CHECK(ComputeNativePrewarmWorkerCount(0u) == 1u);
  CHECK(ComputeNativePrewarmWorkerCount(1u) == 1u);
  CHECK(ComputeNativePrewarmWorkerCount(2u) == 1u);
  CHECK(ComputeNativePrewarmWorkerCount(4u) == 1u);
  CHECK(ComputeNativePrewarmWorkerCount(5u) == 2u);
  CHECK(ComputeNativePrewarmWorkerCount(6u) == 3u);
  CHECK(ComputeNativePrewarmWorkerCount(8u) == 4u);
  CHECK(ComputeNativePrewarmWorkerCount(16u) == 8u);
  CHECK(ComputeNativePrewarmWorkerCount(32u) == 8u);

  // Only single-frame Vulkan execution folds onto the swapchain-owning present command buffer.
  CHECK(!ShouldFoldExecuteIntoPresentCmd(ShaderFormatKind::kSpirv, 0u));
  CHECK(ShouldFoldExecuteIntoPresentCmd(ShaderFormatKind::kSpirv, 1u));
  CHECK(!ShouldFoldExecuteIntoPresentCmd(ShaderFormatKind::kSpirv, 2u));
  CHECK(!ShouldFoldExecuteIntoPresentCmd(ShaderFormatKind::kSpirv, 8u));
  CHECK(!ShouldFoldExecuteIntoPresentCmd(ShaderFormatKind::kDxbc, 0u));
  CHECK(!ShouldFoldExecuteIntoPresentCmd(ShaderFormatKind::kDxbc, 1u));
  CHECK(!ShouldFoldExecuteIntoPresentCmd(ShaderFormatKind::kDxbc, 2u));
  CHECK(!ShouldFoldExecuteIntoPresentCmd(ShaderFormatKind::kMsl, 0u));
  CHECK(!ShouldFoldExecuteIntoPresentCmd(ShaderFormatKind::kMsl, 1u));
  CHECK(!ShouldFoldExecuteIntoPresentCmd(ShaderFormatKind::kMsl, 2u));

  // Idle RT pool cap is tightened on Vulkan to limit pinned 64 MiB allocation slabs.
  const size_t vk_cap = MaxIdleRtPoolBytes(ShaderFormatKind::kSpirv);
  const size_t d3d_cap = MaxIdleRtPoolBytes(ShaderFormatKind::kDxbc);
  const size_t msl_cap = MaxIdleRtPoolBytes(ShaderFormatKind::kMsl);
  CHECK(vk_cap == size_t{128u} * 1024u * 1024u);
  CHECK(d3d_cap == size_t{512u} * 1024u * 1024u);
  CHECK(msl_cap == size_t{512u} * 1024u * 1024u);
  CHECK(vk_cap < d3d_cap);
}

void TestShouldFallbackD3d12ToVulkan() {
  // Explicit DOA4_NATIVE_GPU_BACKEND=d3d12 (case-insensitive) fails loud instead of switching to Vulkan.
  CHECK(!ShouldFallbackD3d12ToVulkan(Platform::kWindows, "d3d12", ShaderFormatKind::kDxbc));
  CHECK(!ShouldFallbackD3d12ToVulkan(Platform::kWindows, "D3D12", ShaderFormatKind::kDxbc));
  CHECK(!ShouldFallbackD3d12ToVulkan(Platform::kWindows, "d3D12", ShaderFormatKind::kDxbc));
  // Empty or non-d3d12 overrides on Windows DXBC still allow fallback to Vulkan SPIR-V.
  CHECK(ShouldFallbackD3d12ToVulkan(Platform::kWindows, "", ShaderFormatKind::kDxbc));
  CHECK(ShouldFallbackD3d12ToVulkan(Platform::kWindows, "auto", ShaderFormatKind::kDxbc));
  CHECK(ShouldFallbackD3d12ToVulkan(Platform::kWindows, "bogus", ShaderFormatKind::kDxbc));
  // Non-DXBC or non-Windows never fall back from D3D12 to Vulkan.
  CHECK(!ShouldFallbackD3d12ToVulkan(Platform::kWindows, "vulkan", ShaderFormatKind::kSpirv));
  CHECK(!ShouldFallbackD3d12ToVulkan(Platform::kWindows, "", ShaderFormatKind::kSpirv));
  CHECK(!ShouldFallbackD3d12ToVulkan(Platform::kLinux, "", ShaderFormatKind::kDxbc));
  CHECK(!ShouldFallbackD3d12ToVulkan(Platform::kMacOS, "", ShaderFormatKind::kDxbc));
}

void TestPresentModeAndLatencyPolicy() {
  using namespace doa4::native_render;
  const NativePresentModeSupport both{true, true};
  const NativePresentModeSupport imm_only{true, false};
  const NativePresentModeSupport mbx_only{false, true};
  const NativePresentModeSupport vsync_only{false, false};

  // Default policy (no override): present_vsync=true -> VSYNC; false -> IMMEDIATE -> MAILBOX -> VSYNC.
  CHECK(ChooseNativePresentMode(true, both, "") == NativePresentMode::kVsync);
  CHECK(ChooseNativePresentMode(true, imm_only, "") == NativePresentMode::kVsync);
  CHECK(ChooseNativePresentMode(true, mbx_only, "") == NativePresentMode::kVsync);
  CHECK(ChooseNativePresentMode(false, both, "") == NativePresentMode::kImmediate);
  CHECK(ChooseNativePresentMode(false, imm_only, "") == NativePresentMode::kImmediate);
  CHECK(ChooseNativePresentMode(false, mbx_only, "") == NativePresentMode::kMailbox);
  CHECK(ChooseNativePresentMode(false, vsync_only, "") == NativePresentMode::kVsync);

  // Explicit DOA4_NATIVE_PRESENT_MODE override (case-insensitive) when supported; falls back cleanly.
  CHECK(ChooseNativePresentMode(false, both, "mailbox") == NativePresentMode::kMailbox);
  CHECK(ChooseNativePresentMode(true, both, "MAILBOX") == NativePresentMode::kMailbox);
  CHECK(ChooseNativePresentMode(true, both, "immediate") == NativePresentMode::kImmediate);
  CHECK(ChooseNativePresentMode(false, both, "VSYNC") == NativePresentMode::kVsync);
  CHECK(ChooseNativePresentMode(false, mbx_only, "immediate") == NativePresentMode::kMailbox);
  CHECK(ChooseNativePresentMode(false, vsync_only, "mailbox") == NativePresentMode::kVsync);
  // Unknown override falls back to normal present_vsync policy.
  CHECK(ChooseNativePresentMode(false, both, "unknown") == NativePresentMode::kImmediate);
  CHECK(ChooseNativePresentMode(true, both, "unknown") == NativePresentMode::kVsync);

  // LagPresentMark flags match np_lag.py / sdk pace_stats.h bit definitions.
  CHECK(EncodeNativeLagPresentFlags(NativePresentMode::kImmediate) == 1u);
  CHECK(EncodeNativeLagPresentFlags(NativePresentMode::kMailbox) == 0u);
  CHECK(EncodeNativeLagPresentFlags(NativePresentMode::kVsync) == 4u);

  // Allowed frames in flight defaults to 3 (triple-buffered swapchain) and parses valid overrides in [1, 3].
  CHECK(ResolveNativeAllowedFramesInFlight("") == 3u);
  CHECK(ResolveNativeAllowedFramesInFlight("1") == 1u);
  CHECK(ResolveNativeAllowedFramesInFlight("2") == 2u);
  CHECK(ResolveNativeAllowedFramesInFlight("3") == 3u);
  CHECK(ResolveNativeAllowedFramesInFlight("0") == 3u);
  CHECK(ResolveNativeAllowedFramesInFlight("4") == 3u);
  CHECK(ResolveNativeAllowedFramesInFlight("-1") == 3u);
  CHECK(ResolveNativeAllowedFramesInFlight("abc") == 3u);
}

void TestChooseNativePresentModeForRate() {
  const NativePresentModeSupport both{true, true};
  const NativePresentModeSupport mbx_only{false, true};
  const NativePresentModeSupport vsync_only{false, false};

  CHECK(ChooseNativePresentModeForRate(true, true, both, "") == NativePresentMode::kImmediate);
  CHECK(ChooseNativePresentModeForRate(true, true, mbx_only, "") == NativePresentMode::kMailbox);
  CHECK(ChooseNativePresentModeForRate(true, true, vsync_only, "") == NativePresentMode::kVsync);
  CHECK(ChooseNativePresentModeForRate(true, true, both, "vsync") == NativePresentMode::kVsync);
  CHECK(ChooseNativePresentModeForRate(true, false, both, "") == NativePresentMode::kVsync);
  CHECK(ChooseNativePresentModeForRate(true, true, both, "mailbox") ==
        NativePresentMode::kMailbox);
  CHECK(ChooseNativePresentModeForRate(false, false, both, "") == NativePresentMode::kImmediate);
  CHECK(ChooseNativePresentModeForRate(true, true, both, "unknown") ==
        NativePresentMode::kImmediate);
}

void TestUltrawideAndOffscreenTuningPolicy() {
  // 21:9 native render extents follow DOA4's 64:27 camera aspect with even dims <= 8192.
  CHECK(ExtentEq(ComputeNativeRenderExtent(1, 0, NativeAspect::k21x9), {1706u, 720u}));
  CHECK(ExtentEq(ComputeNativeRenderExtent(2, 0, NativeAspect::k21x9), {3414u, 1440u}));
  CHECK(ExtentEq(ComputeNativeRenderExtent(3, 0, NativeAspect::k21x9), {5120u, 2160u}));
  CHECK(ExtentEq(ComputeNativeRenderExtent(4, 0, NativeAspect::k21x9), {6826u, 2880u}));
  CHECK(ExtentEq(ComputeNativeRenderExtent(5, 0, NativeAspect::k21x9), {8192u, 3456u}));
  CHECK(ExtentEq(ComputeNativeRenderExtent(1, 50, NativeAspect::k21x9), {854u, 360u}));
  CHECK(ExtentEq(ComputeNativeRenderExtent(1, 75, NativeAspect::k21x9), {1280u, 540u}));

  // 32:9 native render extents double horizontal resolution, clamped to 8192 preserving aspect.
  CHECK(ExtentEq(ComputeNativeRenderExtent(1, 0, NativeAspect::k32x9), {2560u, 720u}));
  CHECK(ExtentEq(ComputeNativeRenderExtent(2, 0, NativeAspect::k32x9), {5120u, 1440u}));
  CHECK(ExtentEq(ComputeNativeRenderExtent(3, 0, NativeAspect::k32x9), {7680u, 2160u}));
  CHECK(ExtentEq(ComputeNativeRenderExtent(4, 0, NativeAspect::k32x9), {8192u, 2304u}));
  CHECK(ExtentEq(ComputeNativeRenderExtent(1, 50, NativeAspect::k32x9), {1280u, 360u}));
  CHECK(ExtentEq(ComputeNativeRenderExtent(1, 75, NativeAspect::k32x9), {1920u, 540u}));

  // Reflection mode & shadow scale normalization.
  CHECK(NormalizeNativeReflectionsMode(-5) == 0);
  CHECK(NormalizeNativeReflectionsMode(0) == 0);
  CHECK(NormalizeNativeReflectionsMode(1) == 1);
  CHECK(NormalizeNativeReflectionsMode(2) == 2);
  CHECK(NormalizeNativeReflectionsMode(99) == 2);
  CHECK(ResolveNativeReflectionScalePct(-1) == 100u);
  CHECK(ResolveNativeReflectionScalePct(0) == 100u);
  CHECK(ResolveNativeReflectionScalePct(1) == 50u);
  CHECK(ResolveNativeReflectionScalePct(2) == 100u);
  CHECK(ResolveNativeReflectionScalePct(5) == 100u);

  CHECK(NormalizeNativeShadowScalePct(-10) == 50);
  CHECK(NormalizeNativeShadowScalePct(50) == 50);
  CHECK(NormalizeNativeShadowScalePct(75) == 50);
  CHECK(NormalizeNativeShadowScalePct(76) == 100);
  CHECK(NormalizeNativeShadowScalePct(100) == 100);
  CHECK(NormalizeNativeShadowScalePct(150) == 100);
  CHECK(NormalizeNativeShadowScalePct(151) == 200);
  CHECK(NormalizeNativeShadowScalePct(200) == 200);
  CHECK(NormalizeNativeShadowScalePct(999) == 200);
}

void TestAspectResizeRetryTracker() {
  using doa4::native_render::kMaxAspectResizeRetries;
  using doa4::native_render::NativeAspect;
  using doa4::native_render::NativeAspectResizeTracker;

  NativeAspectResizeTracker tracker{};
  CHECK(!tracker.NeedsResize(NativeAspect::k16x9));
  CHECK(tracker.NeedsResize(NativeAspect::k21x9));

  // Transient failure retries and then succeeds on attempt 2.
  {
    const auto r1 = tracker.RecordAttempt(NativeAspect::k21x9, false);
    CHECK(!r1.accepted);
    CHECK(!r1.gave_up);
    CHECK(r1.attempts == 1u);
    CHECK(tracker.NeedsResize(NativeAspect::k21x9));

    const auto r2 = tracker.RecordAttempt(NativeAspect::k21x9, true);
    CHECK(r2.accepted);
    CHECK(!r2.gave_up);
    CHECK(r2.attempts == 0u);
    CHECK(!tracker.NeedsResize(NativeAspect::k21x9));
    CHECK(tracker.applied == NativeAspect::k21x9);
  }

  // Persistent failure gives up after kMaxAspectResizeRetries (3) to prevent infinite retry loops.
  {
    const auto f1 = tracker.RecordAttempt(NativeAspect::k32x9, false);
    CHECK(!f1.accepted && !f1.gave_up && f1.attempts == 1u);
    CHECK(tracker.NeedsResize(NativeAspect::k32x9));

    const auto f2 = tracker.RecordAttempt(NativeAspect::k32x9, false);
    CHECK(!f2.accepted && !f2.gave_up && f2.attempts == 2u);
    CHECK(tracker.NeedsResize(NativeAspect::k32x9));

    const auto f3 = tracker.RecordAttempt(NativeAspect::k32x9, false);
    CHECK(!f3.accepted && f3.gave_up && f3.attempts == kMaxAspectResizeRetries);
    CHECK(!tracker.NeedsResize(NativeAspect::k32x9));
    CHECK(tracker.applied == NativeAspect::k32x9);
  }

  // Changing requested aspect resets the failure counter cleanly.
  {
    tracker.Reset(NativeAspect::k16x9);
    CHECK(tracker.RecordAttempt(NativeAspect::k21x9, false).attempts == 1u);
    CHECK(tracker.RecordAttempt(NativeAspect::k21x9, false).attempts == 2u);
    const auto switched = tracker.RecordAttempt(NativeAspect::k32x9, false);
    CHECK(!switched.gave_up && switched.attempts == 1u);
    CHECK(tracker.NeedsResize(NativeAspect::k32x9));
  }
}

void TestLatencyReductionPolicies() {
  using doa4::native_render::ChooseNativeFramesInFlight;
  using doa4::native_render::kMaxMidFrameChunksPerFrame;
  using doa4::native_render::kMidFrameChunkMinDraws;
  using doa4::native_render::kNativeFrameDelayAuto;
  using doa4::native_render::kNativeFrameDelayMaxMs;
  using doa4::native_render::kNativeFrameDelayOff;
  using doa4::native_render::NativePresentMode;
  using doa4::native_render::NormalizeNativeFrameDelayMs;
  using doa4::native_render::ShouldEnableMidFrameChunkStreaming;
  using doa4::native_render::ShouldEnableNativeFrameDelay;
  using doa4::native_render::ShouldFlushMidFrameChunk;

  // Mid-frame chunk streaming policy (#3): 60 FPS active non-capture windows only.
  CHECK(ShouldEnableMidFrameChunkStreaming(60, true, false));
  CHECK(!ShouldEnableMidFrameChunkStreaming(120, true, false));
  CHECK(!ShouldEnableMidFrameChunkStreaming(240, true, false));
  CHECK(!ShouldEnableMidFrameChunkStreaming(0, true, false));
  CHECK(!ShouldEnableMidFrameChunkStreaming(60, false, false));
  CHECK(!ShouldEnableMidFrameChunkStreaming(60, true, true));

  CHECK(ShouldFlushMidFrameChunk(true, true, false, false, 0u, kMidFrameChunkMinDraws));
  CHECK(!ShouldFlushMidFrameChunk(true, true, false, false, 0u, kMidFrameChunkMinDraws - 1u));
  CHECK(!ShouldFlushMidFrameChunk(true, true, false, false, kMaxMidFrameChunksPerFrame, 500u));
  CHECK(!ShouldFlushMidFrameChunk(false, true, false, false, 0u, 500u));
  CHECK(!ShouldFlushMidFrameChunk(true, false, false, false, 0u, 500u));
  CHECK(!ShouldFlushMidFrameChunk(true, true, true, false, 0u, 500u));
  CHECK(!ShouldFlushMidFrameChunk(true, true, false, true, 0u, 500u));

  // Allowed frames in flight (#4): 1 on 60 Hz VSync, 2 on VSync Off or >60 FPS.
  CHECK(ChooseNativeFramesInFlight(NativePresentMode::kVsync, 60) == 1u);
  CHECK(ChooseNativeFramesInFlight(NativePresentMode::kImmediate, 60) == 2u);
  CHECK(ChooseNativeFramesInFlight(NativePresentMode::kMailbox, 60) == 2u);
  CHECK(ChooseNativeFramesInFlight(NativePresentMode::kVsync, 120) == 2u);
  CHECK(ChooseNativeFramesInFlight(NativePresentMode::kVsync, 240) == 2u);
  CHECK(ChooseNativeFramesInFlight(NativePresentMode::kVsync, 0) == 2u);

  // Frame delay normalization & offline 60 Hz VSync gating (#4).
  CHECK(NormalizeNativeFrameDelayMs(-99) == kNativeFrameDelayAuto);
  CHECK(NormalizeNativeFrameDelayMs(-1) == kNativeFrameDelayAuto);
  CHECK(NormalizeNativeFrameDelayMs(0) == kNativeFrameDelayOff);
  CHECK(NormalizeNativeFrameDelayMs(6) == 6);
  CHECK(NormalizeNativeFrameDelayMs(kNativeFrameDelayMaxMs) == kNativeFrameDelayMaxMs);
  CHECK(NormalizeNativeFrameDelayMs(99) == kNativeFrameDelayMaxMs);

  CHECK(ShouldEnableNativeFrameDelay(NativePresentMode::kVsync, 60, 60.0f, false, false, -1));
  CHECK(ShouldEnableNativeFrameDelay(NativePresentMode::kVsync, 60, 59.94f, false, false, 6));
  CHECK(!ShouldEnableNativeFrameDelay(NativePresentMode::kVsync, 60, 60.0f, true, false, -1));   // online
  CHECK(!ShouldEnableNativeFrameDelay(NativePresentMode::kVsync, 60, 60.0f, false, true, -1));   // discard
  CHECK(!ShouldEnableNativeFrameDelay(NativePresentMode::kImmediate, 60, 60.0f, false, false, -1));
  CHECK(!ShouldEnableNativeFrameDelay(NativePresentMode::kMailbox, 60, 60.0f, false, false, -1));
  CHECK(!ShouldEnableNativeFrameDelay(NativePresentMode::kVsync, 120, 60.0f, false, false, -1));
  CHECK(!ShouldEnableNativeFrameDelay(NativePresentMode::kVsync, 60, 144.0f, false, false, -1)); // non-60Hz
  CHECK(!ShouldEnableNativeFrameDelay(NativePresentMode::kVsync, 60, 50.0f, false, false, -1));
  CHECK(!ShouldEnableNativeFrameDelay(NativePresentMode::kVsync, 60, 60.0f, false, false, 0));   // Off
}

}  // namespace

int main() {
  TestIsNativeDriverName();
  TestDefaultShaderFormat();
  TestResolveNativeShaderFormat();
  TestShouldStanddownUnlockedFps();
  TestShowUnlockedFpsRestartPrompt();
  TestComputePresentRect();
  TestIsSwapchainDrawable();
  TestShouldShutdownImGuiBackend();
  TestComputeNativeRenderExtent();
  TestFurShellPolicy();
  TestPresentPacingPoolTrimAndPooledRtInitOps();
  TestNativeCompatGuestSettings();
  TestShouldUsePresentShader();
  TestVulkanVramPolicy();
  TestShouldFallbackD3d12ToVulkan();
  TestPresentModeAndLatencyPolicy();
  TestChooseNativePresentModeForRate();
  TestUltrawideAndOffscreenTuningPolicy();
  TestAspectResizeRetryTracker();
  TestLatencyReductionPolicies();
  if (g_failures != 0) {
    std::printf("FAILED: %d checks, %d failures\n", g_checks, g_failures);
    return 1;
  }
  std::printf("PASSED: %d checks, 0 failures\n", g_checks);
  return 0;
}
