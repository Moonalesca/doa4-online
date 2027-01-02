// Pure configuration & lifecycle policy helpers for the doa4_native renderer.
// Standalone C++23 header with zero SDL or SDK dependencies; POSIX-testable.
#pragma once

#include <cstddef>
#include <cstdint>
#include <string_view>

#include "render/doa4_native_2d.h"

namespace doa4::native_render {

inline constexpr std::string_view kDriverName = "doa4_native";

enum class Platform : uint8_t {
  kWindows,
  kLinux,
  kMacOS,
};

// Default shader bytecode/source format per platform so zero external shader-compiler
// DLLs (e.g. dxcompiler/dxil) are required at runtime.
enum class ShaderFormatKind : uint8_t {
  kDxbc,
  kSpirv,
  kMsl,
};

// Returns true only for the exact native renderer driver name ("doa4_native").
constexpr bool IsNativeDriverName(std::string_view name) noexcept {
  return name == kDriverName;
}

// Returns the built-in shader format for a target platform.
constexpr ShaderFormatKind DefaultShaderFormat(Platform p) noexcept {
  switch (p) {
    case Platform::kWindows:
      return ShaderFormatKind::kDxbc;
    case Platform::kLinux:
      return ShaderFormatKind::kSpirv;
    case Platform::kMacOS:
      return ShaderFormatKind::kMsl;
  }
  return ShaderFormatKind::kDxbc;
}

// ASCII case-insensitive equality helper for backend override strings.
constexpr bool AsciiEqualsIgnoreCase(std::string_view a, std::string_view b) noexcept {
  if (a.size() != b.size()) {
    return false;
  }
  for (size_t i = 0u; i < a.size(); ++i) {
    char ca = a[i];
    char cb = b[i];
    if (ca >= 'A' && ca <= 'Z') {
      ca = static_cast<char>(ca + ('a' - 'A'));
    }
    if (cb >= 'A' && cb <= 'Z') {
      cb = static_cast<char>(cb + ('a' - 'A'));
    }
    if (ca != cb) {
      return false;
    }
  }
  return true;
}

// Resolves the active shader format from platform default and optional DOA4_NATIVE_GPU_BACKEND
// override ("vulkan" -> kSpirv; "d3d12" -> kDxbc on Windows; "metal"/"msl" -> kMsl on macOS;
// empty/unknown -> platform default).
constexpr ShaderFormatKind ResolveNativeShaderFormat(
    Platform platform,
    std::string_view env_backend_override) noexcept {
  if (AsciiEqualsIgnoreCase(env_backend_override, "vulkan")) {
    return ShaderFormatKind::kSpirv;
  }
  if (platform == Platform::kWindows && AsciiEqualsIgnoreCase(env_backend_override, "d3d12")) {
    return ShaderFormatKind::kDxbc;
  }
  if (platform == Platform::kMacOS &&
      (AsciiEqualsIgnoreCase(env_backend_override, "metal") ||
       AsciiEqualsIgnoreCase(env_backend_override, "msl"))) {
    return ShaderFormatKind::kMsl;
  }
  return DefaultShaderFormat(platform);
}

// Returns true when a failed D3D12 SDL_CreateGPUDevice on Windows may fall back to Vulkan SPIR-V.
// Explicit DOA4_NATIVE_GPU_BACKEND=d3d12 disables fallback so misconfigurations fail loud.
constexpr bool ShouldFallbackD3d12ToVulkan(Platform platform,
                                           std::string_view env_override,
                                           ShaderFormatKind active_format) noexcept {
  return platform == Platform::kWindows && active_format == ShaderFormatKind::kDxbc &&
         !AsciiEqualsIgnoreCase(env_override, "d3d12");
}

// Returns true when unlocked FPS pacing must stand down. Always false now that doa4_native
// supports >60 FPS natively with live switching (signature retained for call-site compatibility).
constexpr bool ShouldStanddownUnlockedFps(bool /*is_native_driver*/,
                                          int32_t /*unlocked_fps_setting*/) noexcept {
  return false;
}

// Returns true when the menu should prompt the user to restart for an unlocked FPS change;
// suppressed on doa4_native because rate switching is live (no restart needed).
constexpr bool ShowUnlockedFpsRestartPrompt(bool is_native_driver,
                                            int32_t saved_fps,
                                            int32_t running_fps) noexcept {
  if (is_native_driver) return false;
  return saved_fps != running_fps;
}

struct PresentRect {
  int32_t x, y, w, h;
};

// Computes the destination swapchain rectangle for presenting a source frame of
// size (src_w, src_h) inside a window of size (win_w, win_h).
constexpr PresentRect ComputePresentRect(int32_t win_w,
                                         int32_t win_h,
                                         int32_t src_w,
                                         int32_t src_h,
                                         bool letterbox) noexcept {
  if (win_w <= 0 || win_h <= 0) {
    return PresentRect{0, 0, 0, 0};
  }
  if (!letterbox || src_w <= 0 || src_h <= 0) {
    return PresentRect{0, 0, win_w, win_h};
  }

  const int64_t lhs = int64_t{win_w} * int64_t{src_h};
  const int64_t rhs = int64_t{src_w} * int64_t{win_h};
  if (lhs == rhs) {
    return PresentRect{0, 0, win_w, win_h};
  }
  if (lhs > rhs) {
    // Window is wider than source aspect ratio -> pillarbox left and right.
    const int32_t dst_h = win_h;
    const int32_t dst_w = static_cast<int32_t>((int64_t{win_h} * int64_t{src_w}) / int64_t{src_h});
    return PresentRect{(win_w - dst_w) / 2, 0, dst_w, dst_h};
  }
  // Window is taller than source aspect ratio -> letterbox top and bottom.
  const int32_t dst_w = win_w;
  const int32_t dst_h = static_cast<int32_t>((int64_t{win_w} * int64_t{src_h}) / int64_t{src_w});
  return PresentRect{0, (win_h - dst_h) / 2, dst_w, dst_h};
}

// Returns true only when an acquired swapchain image is safe to render into
// (guards against minimized/zero-sized windows or failed acquire).
constexpr bool IsSwapchainDrawable(bool acquire_ok,
                                   bool has_texture,
                                   uint32_t w,
                                   uint32_t h) noexcept {
  return acquire_ok && has_texture && w > 0u && h > 0u;
}

// Returns true only when both the ImGui backend was initialized and a valid ImGui
// context still exists to tear down.
constexpr bool ShouldShutdownImGuiBackend(bool imgui_initialized,
                                          bool has_imgui_ctx) noexcept {
  return imgui_initialized && has_imgui_ctx;
}

struct RenderExtent {
  uint32_t width;
  uint32_t height;
  constexpr bool operator==(const RenderExtent&) const noexcept = default;
};

enum class NativeAspect : uint8_t {
  k16x9 = 0,
  k21x9 = 1,
  k32x9 = 2,
};

inline constexpr uint32_t kMaxNativeRenderDim = 8192u;

// Computes the native internal render target extent from resolution_scale (1..5), explicit
// doa4_native_scale_pct (0 = follow resolution_scale; >0 clamps to [50, 400] with even dims),
// and the active ultrawide aspect ratio (16:9, 21:9 = exact 64:27 matching DOA4's camera_aspect
// 27/64, or 32:9 = 2x width), clamped to kMaxNativeRenderDim while preserving exact aspect.
constexpr RenderExtent ComputeNativeRenderExtent(int32_t resolution_scale,
                                                 int32_t scale_pct,
                                                 NativeAspect aspect) noexcept {
  uint32_t base_w = 1280u;
  uint32_t base_h = 720u;
  if (scale_pct <= 0) {
    const int32_t clamped_scale =
        resolution_scale < 1 ? 1 : (resolution_scale > 5 ? 5 : resolution_scale);
    base_w = 1280u * static_cast<uint32_t>(clamped_scale);
    base_h = 720u * static_cast<uint32_t>(clamped_scale);
  } else {
    const int32_t clamped_pct = scale_pct < 50 ? 50 : (scale_pct > 400 ? 400 : scale_pct);
    const uint32_t pct = static_cast<uint32_t>(clamped_pct);
    base_w = ((1280u * pct + 50u) / 100u + 1u) & ~1u;
    base_h = ((720u * pct + 50u) / 100u + 1u) & ~1u;
  }

  if (aspect == NativeAspect::k21x9) {
    // Nearest even integer to base_w * 4 / 3 (exact match to DOA4 21:9 inverse scale 4/3).
    uint32_t wide_w = ((base_w * 4u + 3u) / 6u) * 2u;
    uint32_t wide_h = base_h;
    if (wide_w > kMaxNativeRenderDim) {
      wide_w = kMaxNativeRenderDim;
      wide_h = ((kMaxNativeRenderDim * 27u + 64u) / 128u) * 2u;
    }
    return RenderExtent{wide_w, wide_h};
  }
  if (aspect == NativeAspect::k32x9) {
    uint32_t wide_w = base_w * 2u;
    uint32_t wide_h = base_h;
    if (wide_w > kMaxNativeRenderDim) {
      wide_w = kMaxNativeRenderDim;
      wide_h = ((kMaxNativeRenderDim * 9u + 32u) / 64u) * 2u;
    }
    return RenderExtent{wide_w, wide_h};
  }
  return RenderExtent{base_w, base_h};
}

constexpr RenderExtent ComputeNativeRenderExtent(int32_t resolution_scale,
                                                 int32_t scale_pct) noexcept {
  return ComputeNativeRenderExtent(resolution_scale, scale_pct, NativeAspect::k16x9);
}

// Normalizes doa4_native_fur into [0, 2] (0 = Off, 1 = Half, 2 = Full).
constexpr int32_t NormalizeNativeFurMode(int32_t raw) noexcept {
  if (raw < 0) {
    return 0;
  }
  if (raw > 2) {
    return 2;
  }
  return raw;
}

// Normalizes doa4_native_reflections into [0, 2] (0 = Off, 1 = Half, 2 = Full).
constexpr int32_t NormalizeNativeReflectionsMode(int32_t raw) noexcept {
  if (raw < 0) {
    return 0;
  }
  if (raw > 2) {
    return 2;
  }
  return raw;
}

// Returns the offscreen RT scale percentage applied to planar mirror/water reflection targets.
// Mode 1 (Half) halves reflection RT width & height (75% fewer pixels); Off keeps 100% for the
// transparent clear/resolve path while draws are suppressed; Full keeps 100%.
constexpr uint32_t ResolveNativeReflectionScalePct(int32_t reflections_mode) noexcept {
  return (NormalizeNativeReflectionsMode(reflections_mode) == 1) ? 50u : 100u;
}

// Normalizes doa4_native_shadow_scale into the three supported presets: 50 (Low), 100 (Native),
// or 200 (High).
constexpr int32_t NormalizeNativeShadowScalePct(int32_t raw) noexcept {
  if (raw <= 75) {
    return 50;
  }
  if (raw <= 150) {
    return 100;
  }
  return 200;
}

// Returns whether a fur shell draw (shell_index 0..7) should be emitted on the host side.
constexpr bool ShouldEmitNativeFurShell(int32_t fur_mode, uint32_t shell_index) noexcept {
  const int32_t mode = NormalizeNativeFurMode(fur_mode);
  if (mode == 0) {
    return false;
  }
  if (mode == 1) {
    return (shell_index & 1u) == 0u;
  }
  return true;
}

// Returns true when presentation must run through the unified present shader (FXAA and/or Xbox 360
// DC_LUT gamma ramp).
constexpr bool ShouldUsePresentShader(NativePostEffect effect, bool xbox_gamma) noexcept {
  return effect != NativePostEffect::kNone || xbox_gamma;
}

// Returns true when full-dest or newly acquired resolve aliases should request SDL_GPU texture
// cycling. Both Vulkan (SPIR-V) and D3D12 (DXBC) execute FIFO on a single command queue and
// insert layout/state resource barriers automatically (SDL_gpu_vulkan.c:6119,
// SDL_gpu_d3d12.c:4315), so disabling cycling avoids allocating 2-3x duplicate full-res RTs
// under frames_in_flight=3 (critical on 459 MiB-2 GiB iGPUs). Metal preserves full_dst || is_new.
constexpr bool ShouldCycleResolveAlias(ShaderFormatKind format,
                                       bool full_dst,
                                       bool is_new) noexcept {
  if (format == ShaderFormatKind::kSpirv || format == ShaderFormatKind::kDxbc) {
    return false;
  }
  return full_dst || is_new;
}

// Returns true when the present blit destination rect leaves letterbox/pillarbox margins that
// must be cleared before drawing. Full-swapchain coverage skips the full-surface clear write.
constexpr bool ShouldClearSwapchainOnBlit(int32_t swap_w,
                                          int32_t swap_h,
                                          const PresentRect& dst) noexcept {
  if (swap_w <= 0 || swap_h <= 0) {
    return true;
  }
  return !(dst.x == 0 && dst.y == 0 && dst.w == swap_w && dst.h == swap_h);
}

// Chooses background shader-prewarm worker count so dual-core/low-core CPUs (<= 4 logical threads)
// keep 1 worker without starving the guest main thread and UI present thread.
constexpr uint32_t ComputeNativePrewarmWorkerCount(uint32_t hw_concurrency) noexcept {
  if (hw_concurrency <= 4u) {
    return 1u;
  }
  const uint32_t half = hw_concurrency / 2u;
  if (half < 2u) {
    return 2u;
  }
  return (half > 8u) ? 8u : half;
}

// Returns true when a single queued Vulkan frame should execute directly on the swapchain-owning
// present command buffer so VULKAN_Submit runs performCleanups every frame.
constexpr bool ShouldFoldExecuteIntoPresentCmd(ShaderFormatKind format,
                                               size_t pending_frame_count) noexcept {
  return format == ShaderFormatKind::kSpirv && pending_frame_count == 1u;
}

// Maximum idle pooled render-target bytes before recycled targets are immediately released.
// Tightened on Vulkan to avoid pinning excess 64 MiB allocation slabs for unused scaled RTs.
constexpr size_t MaxIdleRtPoolBytes(ShaderFormatKind format) noexcept {
  return (format == ShaderFormatKind::kSpirv) ? (size_t{128u} * 1024u * 1024u)
                                              : (size_t{512u} * 1024u * 1024u);
}

// Host swapchain present mode policy (mirrors rex::gpu::ChoosePresentSync /
// ChooseVulkanPresentMode so present_vsync behaves identically on doa4_native and Xenos).
enum class NativePresentMode : uint8_t {
  kVsync = 0,
  kImmediate = 1,
  kMailbox = 2,
};

struct NativePresentModeSupport {
  bool immediate = false;
  bool mailbox = false;
};

// Selects the host SDL_GPU present mode from gpu.present_vsync, swapchain support, and an
// optional DOA4_NATIVE_PRESENT_MODE override ("immediate", "mailbox", "vsync").
constexpr NativePresentMode ChooseNativePresentMode(
    bool present_vsync,
    const NativePresentModeSupport& support,
    std::string_view env_override = {}) noexcept {
  if (AsciiEqualsIgnoreCase(env_override, "vsync")) {
    return NativePresentMode::kVsync;
  }
  if (AsciiEqualsIgnoreCase(env_override, "immediate")) {
    if (support.immediate) {
      return NativePresentMode::kImmediate;
    }
    return support.mailbox ? NativePresentMode::kMailbox : NativePresentMode::kVsync;
  }
  if (AsciiEqualsIgnoreCase(env_override, "mailbox")) {
    return support.mailbox ? NativePresentMode::kMailbox : NativePresentMode::kVsync;
  }
  if (present_vsync) {
    return NativePresentMode::kVsync;
  }
  if (support.immediate) {
    return NativePresentMode::kImmediate;
  }
  if (support.mailbox) {
    return NativePresentMode::kMailbox;
  }
  return NativePresentMode::kVsync;
}

// Selects the host SDL_GPU present mode while factoring in active >60 FPS frame prediction.
// Explicit DOA4_NATIVE_PRESENT_MODE overrides always win; otherwise, when unlocked_active is true,
// VSync is bypassed in favor of IMMEDIATE -> MAILBOX -> VSYNC so sub-frame pacing stays responsive.
constexpr NativePresentMode ChooseNativePresentModeForRate(
    bool user_present_vsync,
    bool unlocked_active,
    const NativePresentModeSupport& support,
    std::string_view env_override = {}) noexcept {
  return ChooseNativePresentMode(unlocked_active ? false : user_present_vsync, support,
                                 env_override);
}

// Encodes rex::pace_stats::LagPresentMark::flags bits matching tools/np_lag.py:
// bit 0 = tearing allowed (IMMEDIATE), bit 1 = exclusive fullscreen (unused), bit 2 = interval 1.
constexpr uint32_t EncodeNativeLagPresentFlags(NativePresentMode mode) noexcept {
  switch (mode) {
    case NativePresentMode::kImmediate:
      return 1u;
    case NativePresentMode::kVsync:
      return 4u;
    case NativePresentMode::kMailbox:
    default:
      return 0u;
  }
}

// Resolves SDL_SetGPUAllowedFramesInFlight from DOA4_NATIVE_FRAMES_IN_FLIGHT ("1", "2", "3").
// Defaults to 3 (triple-buffered swapchain, matching Xenos kSwapChainBufferCount=3): prevents
// Windows DWM holding 1 buffer from starving slower iGPUs into 20-30 ms Present() stalls while
// adding zero latency under 60 Hz guest pacing.
constexpr uint32_t ResolveNativeAllowedFramesInFlight(std::string_view env_override) noexcept {
  if (env_override == "1") {
    return 1u;
  }
  if (env_override == "2") {
    return 2u;
  }
  if (env_override == "3") {
    return 3u;
  }
  return 3u;
}

// Swapchain presentation decision for main-thread presentation (prevents redundant FXAA blits
// when no new guest frame arrived, avoids blocking the UI thread when unfocused, and skips
// swapchain work completely when minimized or occluded).
enum class NativePresentAction : uint8_t {
  kSkip = 0,
  kPresentBlocking = 1,
  kPresentNonBlocking = 2,
};

struct NativePresentPolicyInput {
  bool focused = true;
  bool minimized = false;
  bool occluded = false;
  bool has_guest_frame = false;
  bool force_present = false;
  int64_t elapsed_since_present_ns = 0;
};

// Focused idle repaint cadence (~30 Hz, strictly > 16.67 ms 60 Hz guest frame interval) so an
// idle UI repaint never steals a VSync refresh slot from a slightly late guest frame. Pure idle
// repaints also use non-blocking swapchain acquire so they cannot stall an incoming guest frame.
inline constexpr int64_t kFocusedIdlePresentIntervalNs = 33000000LL;
inline constexpr int64_t kUnfocusedIdlePresentIntervalNs = 250000000LL;

constexpr NativePresentAction DecideNativePresentAction(
    const NativePresentPolicyInput& in) noexcept {
  if (in.minimized || in.occluded) {
    return NativePresentAction::kSkip;
  }
  const bool clock_jumped = (in.elapsed_since_present_ns < 0);
  if (in.focused) {
    if (in.has_guest_frame || in.force_present || clock_jumped) {
      return NativePresentAction::kPresentBlocking;
    }
    if (in.elapsed_since_present_ns >= kFocusedIdlePresentIntervalNs) {
      return NativePresentAction::kPresentNonBlocking;
    }
    return NativePresentAction::kSkip;
  }
  // Visible unfocused windows still present fresh guest frames immediately via non-blocking
  // acquire (matching Xenos 60 FPS for multi-monitor/gamepad play and spectators while never
  // stalling the UI pump if WDDM is busy), and throttle only idle overlay-only repaints to 4 Hz.
  if (in.has_guest_frame || in.force_present || clock_jumped ||
      in.elapsed_since_present_ns >= kUnfocusedIdlePresentIntervalNs) {
    return NativePresentAction::kPresentNonBlocking;
  }
  return NativePresentAction::kSkip;
}

// Returns true once on transitioning from active/focused to inactive (unfocused, minimized, or
// occluded) so idle pooled GPU textures/RTs are released back to WDDM before another app claims VRAM.
constexpr bool ShouldTrimIdlePoolsOnVisibilityChange(bool was_active,
                                                     bool is_focused,
                                                     bool is_minimized,
                                                     bool is_occluded) noexcept {
  const bool now_active = is_focused && !is_minimized && !is_occluded;
  return was_active && !now_active;
}

struct PooledRtInitLoadOps {
  bool clear_color = false;
  bool clear_depth = false;
  bool clear_stencil = false;
};

// Upgrades LOAD -> CLEAR on the first render pass touching a recycled pooled offscreen RT/DS so
// stale pixels/depth/stencil from a previously pooled render target can never leak into a LOAD pass.
constexpr PooledRtInitLoadOps ResolvePooledRtInitLoadOps(bool want_color,
                                                         bool req_clear_color,
                                                         bool color_needs_init_clear,
                                                         bool want_depth,
                                                         bool req_clear_depth,
                                                         bool req_clear_stencil,
                                                         bool depth_needs_init_clear) noexcept {
  PooledRtInitLoadOps out{};
  out.clear_color = want_color && (req_clear_color || color_needs_init_clear);
  out.clear_depth = want_depth && (req_clear_depth || depth_needs_init_clear);
  out.clear_stencil = want_depth && (req_clear_stencil || depth_needs_init_clear);
  return out;
}

struct NativeCompatSettingSpec {
  std::string_view cvar_name;
  std::string_view owner;
  std::string_view default_text;
  bool windows_only = false;
  bool posix_only = false;
};

// Netplay hand-off GPU settings (src/net/np_handoff.cpp kSdkSettings) that Doa4NativeGraphicsDriver
// registers under gpu.xenos / gpu.d3d12 (Windows) / gpu.vulkan (POSIX) so mixed doa4_native <->
// Xenos sessions accept and echo identical guest settings without refusing the hand-off.
inline constexpr NativeCompatSettingSpec kNativeCompatGuestSettings[] = {
    {"readback_resolve", "gpu.xenos", "none", false, false},
    {"readback_resolve_half_pixel_offset", "gpu.xenos", "false", false, false},
    {"readback_memexport", "gpu.xenos", "true", false, false},
    {"readback_memexport_fast", "gpu.xenos", "true", false, false},
    {"d3d12_readback_resolve", "gpu.d3d12", "false", true, false},
    {"d3d12_readback_memexport", "gpu.d3d12", "false", true, false},
    {"vulkan_readback_resolve", "gpu.vulkan", "false", false, true},
    {"vulkan_readback_memexport", "gpu.vulkan", "false", false, true},
    {"query_occlusion_fake_sample_count", "gpu.xenos", "1000", false, false},
    {"occlusion_query_enable", "gpu.xenos", "true", false, false},
    {"clear_memory_page_state", "gpu.xenos", "true", false, false},
    {"gpu_upload_prefetch", "gpu.xenos", "false", false, false},
    {"gpu_submit_snapshot", "gpu.xenos", "false", false, false},
    {"async_shader_compilation", "gpu.xenos", "true", false, false},
};

constexpr const NativeCompatSettingSpec* FindNativeCompatGuestSetting(
    Platform p,
    std::string_view cvar_name) noexcept {
  const bool is_windows = (p == Platform::kWindows);
  for (const NativeCompatSettingSpec& spec : kNativeCompatGuestSettings) {
    if (spec.cvar_name != cvar_name) {
      continue;
    }
    if (spec.windows_only && !is_windows) {
      return nullptr;
    }
    if (spec.posix_only && is_windows) {
      return nullptr;
    }
    return &spec;
  }
  return nullptr;
}

inline constexpr uint8_t kMaxAspectResizeRetries = 3u;

struct NativeAspectResizeOutcome {
  bool accepted = false;
  bool gave_up = false;
  uint8_t attempts = 0u;
};

// Tracks pending native-aspect render-extent resizes with bounded retry on failure.
// Transient ResizeRenderExtent failures are retried up to kMaxAspectResizeRetries times, while
// persistent failures stop spinning and preserve a single clear failure boundary.
struct NativeAspectResizeTracker {
  NativeAspect applied = NativeAspect::k16x9;
  NativeAspect failed_target = NativeAspect::k16x9;
  uint8_t failure_count = 0u;

  constexpr void Reset(NativeAspect current) noexcept {
    applied = current;
    failed_target = current;
    failure_count = 0u;
  }

  constexpr bool NeedsResize(NativeAspect requested) const noexcept {
    return requested != applied;
  }

  constexpr NativeAspectResizeOutcome RecordAttempt(NativeAspect requested,
                                                    bool succeeded) noexcept {
    if (succeeded) {
      applied = requested;
      failed_target = requested;
      failure_count = 0u;
      return NativeAspectResizeOutcome{true, false, 0u};
    }
    if (failed_target != requested) {
      failed_target = requested;
      failure_count = 1u;
    } else if (failure_count < kMaxAspectResizeRetries) {
      ++failure_count;
    }
    const bool exhausted = (failure_count >= kMaxAspectResizeRetries);
    if (exhausted) {
      applied = requested;
    }
    return NativeAspectResizeOutcome{false, exhausted, failure_count};
  }
};

// Mid-frame streaming chunk policy: overlaps UI-thread CopyPass + early RenderPass recording
// (shadow/reflection/early scene passes) with the guest CPU capturing the second half of the
// frame during 60 FPS gameplay. Disabled at >60 FPS so predicted sub-frame slots are never
// preempted and active_bundle_ inline buffers remain intact for ExecutePredictedFrame.
inline constexpr uint32_t kMidFrameChunkMinDraws = 200u;
inline constexpr uint32_t kMaxMidFrameChunksPerFrame = 1u;

constexpr bool ShouldEnableMidFrameChunkStreaming(int32_t unlocked_rate,
                                                  bool window_active,
                                                  bool capture_pending) noexcept {
  return unlocked_rate == 60 && window_active && !capture_pending;
}

constexpr bool ShouldFlushMidFrameChunk(bool enabled,
                                        bool has_surface,
                                        bool discard_active,
                                        bool pending_draw_active,
                                        uint32_t chunks_emitted_this_frame,
                                        uint32_t accumulated_draws_3d) noexcept {
  return enabled && has_surface && !discard_active && !pending_draw_active &&
         chunks_emitted_this_frame < kMaxMidFrameChunksPerFrame &&
         accumulated_draws_3d >= kMidFrameChunkMinDraws;
}

// Chooses SDL_SetGPUAllowedFramesInFlight for minimum swapchain queue latency under 60 Hz VSync
// (1 frame in flight eliminates the extra swapchain queue frame) while keeping 2 frames in flight
// for VSync Off and >60 FPS so fast submits never stall on the prior GPU frame.
constexpr uint32_t ChooseNativeFramesInFlight(NativePresentMode mode,
                                              int32_t unlocked_rate) noexcept {
  return (mode == NativePresentMode::kVsync && unlocked_rate == 60) ? 1u : 2u;
}

// Normalizes doa4_native_frame_delay: -1 = Auto (60 Hz VSync), 0 = Off, 1..12 = manual ms.
inline constexpr int32_t kNativeFrameDelayAuto = -1;
inline constexpr int32_t kNativeFrameDelayOff = 0;
inline constexpr int32_t kNativeFrameDelayMaxMs = 12;

constexpr int32_t NormalizeNativeFrameDelayMs(int32_t raw) noexcept {
  if (raw < 0) {
    return kNativeFrameDelayAuto;
  }
  if (raw == 0) {
    return kNativeFrameDelayOff;
  }
  return raw > kNativeFrameDelayMaxMs ? kNativeFrameDelayMaxMs : raw;
}

// Offline 60 Hz VSync Frame Delay gate: strictly disabled during online/record/replay sessions,
// rollback GPU discard, VSync Off, >60 FPS, or non-60 Hz displays (where VSync wait is already
// <= 8 ms and a 60 Hz guest cadence would beat against a 120/144/240 Hz VBlank).
constexpr bool ShouldEnableNativeFrameDelay(NativePresentMode mode,
                                            int32_t unlocked_rate,
                                            float display_hz,
                                            bool online_session_active,
                                            bool discard_active,
                                            int32_t frame_delay_setting) noexcept {
  return !online_session_active && !discard_active && unlocked_rate == 60 &&
         mode == NativePresentMode::kVsync &&
         NormalizeNativeFrameDelayMs(frame_delay_setting) != kNativeFrameDelayOff &&
         display_hz >= 55.0f && display_hz <= 65.0f;
}

}  // namespace doa4::native_render
