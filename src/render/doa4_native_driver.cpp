#include "render/doa4_native_driver.h"

#if defined(_WIN32)
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <dwmapi.h>
#endif

#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstddef>
#include <cstdlib>
#include <cstdint>
#include <format>
#include <span>
#include <stop_token>
#include <string>
#include <unordered_set>

#include <SDL3/SDL_events.h>
#include <SDL3/SDL_gpu.h>
#include <SDL3/SDL_properties.h>
#include <SDL3/SDL_video.h>
#include <backends/imgui_impl_sdlgpu3.h>
#include <imgui.h>

#include <rex/chrono.h>
#include <rex/driver_context.h>
#include <rex/logging/log_category.h>
#include <rex/logging/logger.h>
#include <rex/path_settings.h>
#include <rex/platform/thread.h>
#include <rex/savestate.h>

#include "doa4_sdk.h"
#include "net/np_session.h"
#include "render/doa4_native_capture.h"
#include "render/doa4_native_config.h"
#include "render/doa4_native_shaders.h"
#include "render/doa4_native_sync.h"
#include "retail/rpo_live.h"
#include "retail/rpo_rollback_runtime.h"
#include "rollback/rb_wait.h"

namespace doa4::native_render {

namespace {

std::atomic<Doa4NativeGraphicsDriver*> g_active_driver{nullptr};

constexpr Platform CurrentPlatform() noexcept {
#if defined(_WIN32)
  return Platform::kWindows;
#elif defined(__APPLE__)
  return Platform::kMacOS;
#else
  return Platform::kLinux;
#endif
}

constexpr const char* ShaderFormatName(ShaderFormatKind kind) noexcept {
  switch (kind) {
    case ShaderFormatKind::kDxbc:
      return "dxbc";
    case ShaderFormatKind::kSpirv:
      return "spirv";
    case ShaderFormatKind::kMsl:
      return "msl";
  }
  return "unknown";
}

std::string ReadEnvString(const char* name) {
#if defined(_WIN32)
  char* value = nullptr;
  size_t len = 0;
  if (_dupenv_s(&value, &len, name) != 0 || value == nullptr) {
    return {};
  }
  std::string out(value);
  std::free(value);
  return out;
#else
  const char* value = std::getenv(name);
  return value != nullptr ? std::string(value) : std::string{};
#endif
}

constexpr const char* PostEffectName(NativePostEffect effect) noexcept {
  switch (effect) {
    case NativePostEffect::kFxaa:
      return "fxaa";
    case NativePostEffect::kFxaaExtreme:
      return "fxaa_extreme";
    case NativePostEffect::kNone:
    default:
      return "none";
  }
}

constexpr const char* PresentModeName(NativePresentMode mode) noexcept {
  switch (mode) {
    case NativePresentMode::kImmediate:
      return "immediate";
    case NativePresentMode::kMailbox:
      return "mailbox";
    case NativePresentMode::kVsync:
    default:
      return "vsync";
  }
}

#if defined(_WIN32)
// Queries Windows DWM's exact hardware QPC VBlank timestamp and converts it to steady_clock ns
// without linking dwmapi.lib directly (safe no-op on Wine/non-DWM/exclusive fullscreen).
bool QueryDwmVblankSteadyNs(int64_t steady_now_ns,
                            int64_t& out_vblank_ns,
                            int64_t& out_period_ns) noexcept {
  using DwmGetCompFn = HRESULT(WINAPI*)(HWND, void*);
  static std::once_flag s_init;
  static DwmGetCompFn s_fn = nullptr;
  static int64_t s_qpc_freq = 0;
  std::call_once(s_init, [] {
    LARGE_INTEGER freq{};
    if (QueryPerformanceFrequency(&freq) && freq.QuadPart > 0) {
      s_qpc_freq = static_cast<int64_t>(freq.QuadPart);
    }
    HMODULE mod = GetModuleHandleA("dwmapi.dll");
    if (mod == nullptr) {
      mod = LoadLibraryA("dwmapi.dll");
    }
    if (mod != nullptr) {
      s_fn = reinterpret_cast<DwmGetCompFn>(GetProcAddress(mod, "DwmGetCompositionTimingInfo"));
    }
  });
  if (s_fn == nullptr || s_qpc_freq <= 0) {
    return false;
  }
  static_assert(sizeof(DWM_TIMING_INFO) == 292u,
                "Unexpected DWM_TIMING_INFO size (expected 1-byte packed 292 bytes)");
  static_assert(offsetof(DWM_TIMING_INFO, qpcVBlank) == 28u,
                "Unexpected DWM_TIMING_INFO::qpcVBlank byte offset");
  DWM_TIMING_INFO info{};
  info.cbSize = sizeof(info);
  if (FAILED(s_fn(nullptr, &info))) {
    return false;
  }
  const uint32_t rate_num = info.rateRefresh.uiNumerator;
  const uint32_t rate_den = info.rateRefresh.uiDenominator;
  const uint64_t qpc_vblank = info.qpcVBlank;
  if (qpc_vblank == 0u) {
    return false;
  }
  LARGE_INTEGER qpc_now{};
  if (!QueryPerformanceCounter(&qpc_now) || qpc_now.QuadPart <= 0) {
    return false;
  }
  const int64_t dqpc = static_cast<int64_t>(qpc_vblank) - static_cast<int64_t>(qpc_now.QuadPart);
  const double delta_ns =
      (static_cast<double>(dqpc) * 1e9) / static_cast<double>(s_qpc_freq);
  if (!std::isfinite(delta_ns) || std::fabs(delta_ns) > 5e8) {
    return false;
  }
  out_vblank_ns = steady_now_ns + static_cast<int64_t>(std::llround(delta_ns));
  if (rate_num > 0u && rate_den > 0u) {
    const double hz = static_cast<double>(rate_num) / static_cast<double>(rate_den);
    if (hz >= 24.0 && hz <= 500.0) {
      out_period_ns = static_cast<int64_t>(std::llround(1e9 / hz));
    }
  }
  return true;
}
#else
bool QueryDwmVblankSteadyNs(int64_t, int64_t&, int64_t&) noexcept {
  return false;
}
#endif

constexpr SDL_GPUPresentMode ToSdlPresentMode(NativePresentMode mode) noexcept {
  switch (mode) {
    case NativePresentMode::kImmediate:
      return SDL_GPU_PRESENTMODE_IMMEDIATE;
    case NativePresentMode::kMailbox:
      return SDL_GPU_PRESENTMODE_MAILBOX;
    case NativePresentMode::kVsync:
    default:
      return SDL_GPU_PRESENTMODE_VSYNC;
  }
}

int64_t SteadyNowNs() noexcept {
  return std::chrono::duration_cast<std::chrono::nanoseconds>(
             std::chrono::steady_clock::now().time_since_epoch())
      .count();
}

int32_t NormalizeUnlockedRateValue(int32_t raw) noexcept {
  const auto choice = rex::gpu::unlocked::ChooseRate(raw);
  switch (choice.rate) {
    case rex::gpu::unlocked::Rate::k120:
      return 120;
    case rex::gpu::unlocked::Rate::k240:
      return 240;
    case rex::gpu::unlocked::Rate::kUnlocked:
      return 0;
    case rex::gpu::unlocked::Rate::k60:
    default:
      return 60;
  }
}

bool IsGpuFenceComplete(SDL_GPUDevice* dev,
                        SDL_GPUFence* fence,
                        bool signaled_polarity) noexcept {
  if (dev == nullptr || fence == nullptr) {
    return false;
  }
  return SDL_QueryGPUFence(dev, fence) == signaled_polarity;
}

bool IsEnvFlagEnabled(const char* name) noexcept {
#if defined(_WIN32)
  char* value = nullptr;
  size_t len = 0;
  if (_dupenv_s(&value, &len, name) != 0 || value == nullptr) {
    return false;
  }
  const bool enabled = value[0] == '1';
  std::free(value);
  return enabled;
#else
  const char* value = std::getenv(name);
  return value != nullptr && value[0] == '1';
#endif
}

bool IsEnvFlagDefaultTrue(const char* name) noexcept {
#if defined(_WIN32)
  char* value = nullptr;
  size_t len = 0;
  if (_dupenv_s(&value, &len, name) != 0 || value == nullptr) {
    return true;
  }
  const bool disabled = (value[0] == '0' && value[1] == '\0');
  std::free(value);
  return !disabled;
#else
  const char* value = std::getenv(name);
  return !(value != nullptr && value[0] == '0' && value[1] == '\0');
#endif
}

SDL_GPUDevice* CreateNativeGpuDevice(ShaderFormatKind format,
                                     bool debug_mode,
                                     bool prefer_low_power,
                                     bool relaxed_fallback = false) {
  SDL_PropertiesID props = SDL_CreateProperties();
  if (props == 0) {
    return SDL_CreateGPUDevice(ToSdlDeviceShaderFormats(format), debug_mode, nullptr);
  }
  const SDL_GPUShaderFormat fmt_flags = ToSdlDeviceShaderFormats(format);
  SDL_SetBooleanProperty(props, SDL_PROP_GPU_DEVICE_CREATE_SHADERS_DXBC_BOOLEAN,
                         (fmt_flags & SDL_GPU_SHADERFORMAT_DXBC) != 0);
  SDL_SetBooleanProperty(props, SDL_PROP_GPU_DEVICE_CREATE_SHADERS_SPIRV_BOOLEAN,
                         (fmt_flags & SDL_GPU_SHADERFORMAT_SPIRV) != 0);
  SDL_SetBooleanProperty(props, SDL_PROP_GPU_DEVICE_CREATE_SHADERS_MSL_BOOLEAN,
                         (fmt_flags & SDL_GPU_SHADERFORMAT_MSL) != 0);
  SDL_SetBooleanProperty(props, SDL_PROP_GPU_DEVICE_CREATE_SHADERS_METALLIB_BOOLEAN,
                         (fmt_flags & SDL_GPU_SHADERFORMAT_METALLIB) != 0);
  SDL_SetBooleanProperty(props, SDL_PROP_GPU_DEVICE_CREATE_DEBUGMODE_BOOLEAN, debug_mode);
  SDL_SetBooleanProperty(props, SDL_PROP_GPU_DEVICE_CREATE_PREFERLOWPOWER_BOOLEAN,
                         prefer_low_power);
  // doa4_native uses zero compute/UAV slots, zero SV_ClipDistance, and zero indirect draws;
  // relaxing these requirements enables older D3D12 Resource Binding Tier 1 and Vulkan 1.0 iGPUs.
  SDL_SetBooleanProperty(
      props, SDL_PROP_GPU_DEVICE_CREATE_D3D12_ALLOW_FEWER_RESOURCE_SLOTS_BOOLEAN, true);
  SDL_SetBooleanProperty(props, SDL_PROP_GPU_DEVICE_CREATE_FEATURE_CLIP_DISTANCE_BOOLEAN, false);
  SDL_SetBooleanProperty(
      props, SDL_PROP_GPU_DEVICE_CREATE_FEATURE_INDIRECT_DRAW_FIRST_INSTANCE_BOOLEAN, false);
  if (relaxed_fallback) {
    SDL_SetBooleanProperty(props, SDL_PROP_GPU_DEVICE_CREATE_FEATURE_ANISOTROPY_BOOLEAN, false);
    SDL_SetBooleanProperty(props, SDL_PROP_GPU_DEVICE_CREATE_FEATURE_DEPTH_CLAMPING_BOOLEAN, false);
  }
  SDL_GPUDevice* device = SDL_CreateGPUDeviceWithProperties(props);
  SDL_DestroyProperties(props);
  return device;
}

class ScopedImGuiContext {
 public:
  explicit ScopedImGuiContext(ImGuiContext* ctx) : previous_(ImGui::GetCurrentContext()) {
    ImGui::SetCurrentContext(ctx);
  }
  ~ScopedImGuiContext() { ImGui::SetCurrentContext(previous_); }

  ScopedImGuiContext(const ScopedImGuiContext&) = delete;
  ScopedImGuiContext& operator=(const ScopedImGuiContext&) = delete;

 private:
  ImGuiContext* previous_;
};

}  // namespace

Doa4NativeGraphicsDriver::~Doa4NativeGraphicsDriver() {
  Shutdown();
}

void Doa4NativeGraphicsDriver::NativeSubtickPacer::SignalWakeLocked(bool broadcast) noexcept {
  if (broadcast) {
    cv_.notify_all();
  } else {
    cv_.notify_one();
  }
#if defined(_WIN32)
  if (win_wake_event_ != nullptr) {
    SetEvent(static_cast<HANDLE>(win_wake_event_));
  }
#endif
}

void Doa4NativeGraphicsDriver::NativeSubtickPacer::EnsureWin32WaitHandlesLocked() noexcept {
#if defined(_WIN32)
  if (win_wake_event_ == nullptr) {
    win_wake_event_ = CreateEventW(nullptr, FALSE, FALSE, nullptr);
  }
  if (win_hr_timer_ == nullptr) {
    win_hr_timer_ = CreateWaitableTimerExW(nullptr, nullptr, CREATE_WAITABLE_TIMER_HIGH_RESOLUTION,
                                           TIMER_MODIFY_STATE | SYNCHRONIZE);
    if (win_hr_timer_ == nullptr) {
      win_hr_timer_ = CreateWaitableTimerW(nullptr, FALSE, nullptr);
    }
  }
#endif
}

void Doa4NativeGraphicsDriver::NativeSubtickPacer::DestroyWin32WaitHandles() noexcept {
#if defined(_WIN32)
  if (win_hr_timer_ != nullptr) {
    CloseHandle(static_cast<HANDLE>(win_hr_timer_));
    win_hr_timer_ = nullptr;
  }
  if (win_wake_event_ != nullptr) {
    CloseHandle(static_cast<HANDLE>(win_wake_event_));
    win_wake_event_ = nullptr;
  }
#endif
}

void Doa4NativeGraphicsDriver::NativeSubtickPacer::Arm(int64_t target_ns) {
  std::lock_guard<std::mutex> lock(mutex_);
  if (stopping_) {
    return;
  }
  if (!thread_.joinable()) {
    EnsureWin32WaitHandlesLocked();
    thread_ = std::thread([this] { RunLoop(); });
  }
  if (armed_ && target_ns_ == target_ns) {
    return;
  }
  armed_ = true;
  target_ns_ = target_ns;
  SignalWakeLocked();
}

void Doa4NativeGraphicsDriver::NativeSubtickPacer::Disarm() noexcept {
  std::lock_guard<std::mutex> lock(mutex_);
  if (!armed_) {
    return;
  }
  armed_ = false;
  target_ns_ = 0;
  SignalWakeLocked();
}

void Doa4NativeGraphicsDriver::NativeSubtickPacer::WatchFence(uint32_t slot,
                                                              SDL_GPUDevice* device,
                                                              bool signaled_polarity,
                                                              SDL_GPUFence* fence,
                                                              uint64_t watch_id) {
  if (slot >= kWatchSlotCount || device == nullptr || fence == nullptr || watch_id == 0u) {
    return;
  }
  std::lock_guard<std::mutex> lock(mutex_);
  if (stopping_) {
    return;
  }
  if (!thread_.joinable()) {
    EnsureWin32WaitHandlesLocked();
    thread_ = std::thread([this] { RunLoop(); });
  }
  WatchSlot& w = watches_[slot];
  w.device = device;
  w.polarity = signaled_polarity;
  w.fence = fence;
  w.id = watch_id;
  w.done = false;
  w.done_ns = 0;
  SignalWakeLocked();
}

void Doa4NativeGraphicsDriver::NativeSubtickPacer::ClearWatchFence(SDL_GPUFence* fence) noexcept {
  if (fence == nullptr) {
    return;
  }
  std::lock_guard<std::mutex> lock(mutex_);
  bool cleared = false;
  for (WatchSlot& w : watches_) {
    if (w.fence == fence) {
      w.fence = nullptr;
      w.device = nullptr;
      cleared = true;
    }
  }
  if (cleared) {
    SignalWakeLocked();
  }
}

bool Doa4NativeGraphicsDriver::NativeSubtickPacer::TakeWatchDoneNs(
    uint32_t slot,
    uint64_t watch_id,
    int64_t& out_done_ns) noexcept {
  if (slot >= kWatchSlotCount || watch_id == 0u) {
    return false;
  }
  std::lock_guard<std::mutex> lock(mutex_);
  WatchSlot& w = watches_[slot];
  if (w.id == watch_id && w.done) {
    out_done_ns = w.done_ns;
    w.done = false;
    w.done_ns = 0;
    w.id = 0u;
    return true;
  }
  return false;
}

void Doa4NativeGraphicsDriver::NativeSubtickPacer::Stop() noexcept {
  std::thread to_join;
  {
    std::lock_guard<std::mutex> lock(mutex_);
    stopping_ = true;
    armed_ = false;
    target_ns_ = 0;
    watches_.fill(WatchSlot{});
    to_join = std::move(thread_);
    SignalWakeLocked(true);
  }
  if (to_join.joinable()) {
    to_join.join();
  }
}

void Doa4NativeGraphicsDriver::NativeSubtickPacer::ResetForStart() noexcept {
  std::lock_guard<std::mutex> lock(mutex_);
  if (!thread_.joinable()) {
    stopping_ = false;
    armed_ = false;
    target_ns_ = 0;
    watches_.fill(WatchSlot{});
  }
}

void Doa4NativeGraphicsDriver::NativeSubtickPacer::RunLoop() {
  constexpr int64_t kCoarseMarginNs = 1000000LL;
  constexpr int64_t kFineStepMaxNs = 250000LL;
  constexpr int64_t kFencePollNs = 250000LL;

  // Interruptible high-resolution timed wait that avoids Windows 11 SleepConditionVariableSRW
  // 15.6 ms timer coalescing on unfocused windows while keeping 0% CPU when idle.
  auto wait_interruptible = [this](std::unique_lock<std::mutex>& lock, int64_t wait_ns,
                                   auto&& wake_pred) {
    if (wait_ns <= 0 || wake_pred()) {
      return;
    }
#if defined(_WIN32)
    if (win_wake_event_ != nullptr && win_hr_timer_ != nullptr) {
      HANDLE wake_h = static_cast<HANDLE>(win_wake_event_);
      HANDLE timer_h = static_cast<HANDLE>(win_hr_timer_);
      // Reset while holding mutex_ so any SignalWakeLocked() after unlock latches immediately.
      ResetEvent(wake_h);
      LARGE_INTEGER due{};
      due.QuadPart = -std::max<int64_t>(1LL, (wait_ns + 99LL) / 100LL);
      const bool armed_timer = SetWaitableTimer(timer_h, &due, 0, nullptr, nullptr, FALSE) != 0;
      lock.unlock();
      if (armed_timer) {
        HANDLE handles[2] = {wake_h, timer_h};
        WaitForMultipleObjects(2u, handles, FALSE, INFINITE);
      } else {
        rex::platform::SleepFor(std::chrono::nanoseconds(wait_ns));
      }
      lock.lock();
      return;
    }
#endif
    const auto wake_tp =
        std::chrono::steady_clock::now() + std::chrono::nanoseconds(wait_ns);
    cv_.wait_until(lock, wake_tp, wake_pred);
  };

  for (;;) {
    int64_t target_ns = 0;
    bool is_armed = false;
    bool should_wake_now = false;
    {
      std::unique_lock<std::mutex> lock(mutex_);
      cv_.wait(lock, [this] { return stopping_ || armed_ || AnyWatchActiveLocked(); });
      if (stopping_) {
        return;
      }

      if (AnyWatchActiveLocked()) {
        // SDL_QueryGPUFence is lock-free and read-only on D3D12/Vulkan/Metal; holding mutex_
        // guarantees ClearWatchFence() cannot race SDL_ReleaseGPUFence().
        for (WatchSlot& w : watches_) {
          if (w.fence != nullptr && IsGpuFenceComplete(w.device, w.fence, w.polarity)) {
            w.done_ns = SteadyNowNs();
            w.done = true;
            w.fence = nullptr;
            w.device = nullptr;
          }
        }
        if (!AnyWatchActiveLocked()) {
          if (!armed_) {
            continue;
          }
          target_ns = target_ns_;
          is_armed = true;
        } else {
          int64_t wait_ns = kFencePollNs;
          if (armed_) {
            const int64_t now_ns = SteadyNowNs();
            const int64_t rem_ns = target_ns_ - now_ns;
            if (rem_ns <= 0) {
              armed_ = false;
              target_ns_ = 0;
              should_wake_now = true;
            } else {
              wait_ns = std::min<int64_t>(wait_ns, rem_ns);
            }
          }
          if (!should_wake_now) {
            const SDL_GPUFence* f0 = watches_[0].fence;
            const uint64_t id0 = watches_[0].id;
            const SDL_GPUFence* f1 = watches_[1].fence;
            const uint64_t id1 = watches_[1].id;
            const int64_t cur_target = target_ns_;
            const bool cur_armed = armed_;
            wait_interruptible(lock, wait_ns, [this, f0, id0, f1, id1, cur_target, cur_armed] {
              return stopping_ || watches_[0].fence != f0 || watches_[0].id != id0 ||
                     watches_[1].fence != f1 || watches_[1].id != id1 || armed_ != cur_armed ||
                     (cur_armed && target_ns_ != cur_target);
            });
            if (stopping_) {
              return;
            }
            if (armed_ && SteadyNowNs() >= target_ns_) {
              armed_ = false;
              target_ns_ = 0;
              should_wake_now = true;
            }
          }
          if (!should_wake_now) {
            continue;
          }
        }
      } else {
        target_ns = target_ns_;
        is_armed = armed_;
      }
    }

    if (should_wake_now) {
      if (owner_ != nullptr) {
        owner_->WakeUiLoop();
      }
      continue;
    }
    if (!is_armed) {
      continue;
    }

    bool should_wake = false;
    {
      std::unique_lock<std::mutex> lock(mutex_);
      for (;;) {
        if (stopping_) {
          return;
        }
        if (!armed_ || target_ns_ != target_ns || AnyWatchActiveLocked()) {
          break;
        }
        const int64_t now_ns = SteadyNowNs();
        const int64_t rem_ns = target_ns - now_ns;
        if (rem_ns <= 0) {
          armed_ = false;
          target_ns_ = 0;
          should_wake = true;
          break;
        }
        const int64_t step_ns =
            (rem_ns > kCoarseMarginNs) ? (rem_ns - kCoarseMarginNs)
                                       : std::min<int64_t>(rem_ns, kFineStepMaxNs);
        wait_interruptible(lock, step_ns, [this, target_ns] {
          return stopping_ || !armed_ || target_ns_ != target_ns || AnyWatchActiveLocked();
        });
      }
    }

    if (should_wake && owner_ != nullptr) {
      owner_->WakeUiLoop();
    }
  }
}

std::string_view Doa4NativeGraphicsDriver::GetName() const {
  return kDriverName;
}

rex::Result<void> Doa4NativeGraphicsDriver::Initialize(rex::IDriverContext& context) {
  if (settings_registry_ == nullptr) {
    if (auto reg = context.GetSettingsRegistry().Register(compat_settings_); !reg) {
      return rex::Err(rex::ErrorCategory::kConfig,
                      std::format("doa4_native gpu.xenos settings: {}", reg.error().message));
    }
    if (auto reg = context.GetSettingsRegistry().Register(backend_compat_settings_); !reg) {
      context.GetSettingsRegistry().Unregister(compat_settings_);
      const char* owner = CurrentPlatform() == Platform::kWindows ? "gpu.d3d12" : "gpu.vulkan";
      return rex::Err(rex::ErrorCategory::kConfig,
                      std::format("doa4_native {} settings: {}", owner, reg.error().message));
    }
    settings_registry_ = &context.GetSettingsRegistry();
    post_effect_watch_ = compat_settings_.swap_post_effect.Bind(
        [this](const std::string& val) { SetPostEffect(ParseSwapPostEffect(val)); });
  } else {
    SetPostEffect(ParseSwapPostEffect(compat_settings_.swap_post_effect.Get()));
  }
  BindOrRefreshAnisoOverride();
  BindOrRefreshPresentVsync();
  BindOrRefreshVblankRate();
  present_mode_override_ = ReadEnvString("DOA4_NATIVE_PRESENT_MODE");
  allowed_frames_in_flight_ =
      ResolveNativeAllowedFramesInFlight(ReadEnvString("DOA4_NATIVE_FRAMES_IN_FLIGHT"));
  int32_t raw_unlocked_rate = 60;
  if (settings_registry_ != nullptr) {
    auto res = settings_registry_->Find("gpu.unlocked_frame_rate");
    if (res && *res != nullptr && (*res)->GetType() == rex::SettingType::kI32) {
      raw_unlocked_rate = static_cast<rex::Setting<rex::i32>*>(*res)->Get();
    } else if (!rex::cvar::GetFlagByName("unlocked_frame_rate").empty()) {
      raw_unlocked_rate = rex::cvar::Query<int32_t>("unlocked_frame_rate");
    }
  } else if (!rex::cvar::GetFlagByName("unlocked_frame_rate").empty()) {
    raw_unlocked_rate = rex::cvar::Query<int32_t>("unlocked_frame_rate");
  }
  double raw_damp = 1.0;
  if (settings_registry_ != nullptr) {
    auto res = settings_registry_->Find("gpu.unlocked_damp");
    if (res && *res != nullptr && (*res)->GetType() == rex::SettingType::kF64) {
      raw_damp = static_cast<rex::Setting<rex::f64>*>(*res)->Get();
    } else if (!rex::cvar::GetFlagByName("unlocked_damp").empty()) {
      raw_damp = rex::cvar::Query<double>("unlocked_damp");
    }
  } else if (!rex::cvar::GetFlagByName("unlocked_damp").empty()) {
    raw_damp = rex::cvar::Query<double>("unlocked_damp");
  }
  unlocked_damp_ = std::isfinite(raw_damp) ? std::clamp(raw_damp, 0.0, 1.0) : 1.0;
  env_override_t_ = 0.0f;
  if (const std::string uf_t = ReadEnvString("DOA4_UF_T"); !uf_t.empty()) {
    char* end = nullptr;
    const float parsed = std::strtof(uf_t.c_str(), &end);
    if (end != uf_t.c_str() && std::isfinite(parsed) && parsed > 0.0f) {
      env_override_t_ = std::min(parsed, 1.0f);
    }
  }
  env_force_scene_on_ = (ReadEnvString("DOA4_UF_FORCE") == "scene_on");
  const int32_t norm_rate = NormalizeUnlockedRateValue(raw_unlocked_rate);
  unlocked_rate_requested_.store(norm_rate, std::memory_order_release);
  applied_unlocked_rate_ = norm_rate;
  rollback_epoch_.store(0u, std::memory_order_release);
  ui_seen_rollback_epoch_ = 0u;
  ResetUnlockedStateOnUiThread();
  rex::gpu::unlocked::SetActiveRate(norm_rate);
  rex::gpu::unlocked::SetStoodDown(norm_rate != 60);
  if (!rex::cvar::GetFlagByName("doa4_native_xbox_gamma").empty()) {
    xbox_gamma_enabled_.store(rex::cvar::Query<bool>("doa4_native_xbox_gamma"),
                              std::memory_order_relaxed);
  }
  if (!rex::cvar::GetFlagByName("doa4_native_frame_delay").empty()) {
    frame_delay_ms_.store(
        NormalizeNativeFrameDelayMs(rex::cvar::Query<int32_t>("doa4_native_frame_delay")),
        std::memory_order_relaxed);
  }
  static std::once_flag s_xbox_gamma_cb_once;
  std::call_once(s_xbox_gamma_cb_once, [] {
    rex::cvar::RegisterChangeCallback(
        "doa4_native_xbox_gamma", [](std::string_view, std::string_view val) {
          if (auto* drv = ActiveNativeDriver()) {
            const bool on = AsciiEqualsIgnoreCase(val, "true") || val == "1" ||
                            AsciiEqualsIgnoreCase(val, "yes") || AsciiEqualsIgnoreCase(val, "on");
            drv->SetXboxGammaEnabled(on);
          }
        });
    rex::cvar::RegisterChangeCallback(
        "doa4_native_frame_delay", [](std::string_view, std::string_view val) {
          if (auto* drv = ActiveNativeDriver()) {
            int32_t parsed = kNativeFrameDelayAuto;
            if (!val.empty()) {
              char* end = nullptr;
              const std::string s(val);
              const long v = std::strtol(s.c_str(), &end, 10);
              if (end != s.c_str()) {
                parsed = static_cast<int32_t>(v);
              }
            }
            drv->SetFrameDelayMs(parsed);
          }
        });
  });
  env_midframe_chunks_enabled_ = IsEnvFlagDefaultTrue("DOA4_NATIVE_MIDFRAME_CHUNKS");
  chunk_streaming_enabled_.store(false, std::memory_order_release);
  diag_midframe_chunks_exec_ = 0u;
  pending_chunk_work_us_ = 0;
  vsync_active_for_delay_.store(false, std::memory_order_release);
  display_hz_x100_.store(6000, std::memory_order_release);
  refresh_period_ns_.store(NativeFrameDelayController::kDefaultPeriodNs, std::memory_order_release);
  last_vblank_anchor_ns_.store(0, std::memory_order_release);
  last_guest_wake_ns_.store(0, std::memory_order_release);
  last_frame_work_ns_.store(0, std::memory_order_release);
  frame_delay_active_last_.store(false, std::memory_order_release);
  frame_delay_overrun_.store(false, std::memory_order_release);
  diag_frame_delay_frames_.store(0u, std::memory_order_relaxed);
  diag_frame_delay_us_sum_.store(0u, std::memory_order_relaxed);
  frame_delay_ctrl_.Reset();
  has_surface_.store(false, std::memory_order_release);
  present_dirty_.store(false, std::memory_order_release);
  frame_ready_.store(false, std::memory_order_release);
  ui_wakeup_active_.store(false, std::memory_order_release);
  gpu_discard_active_.store(false, std::memory_order_release);
  gpu_discard_frames_.store(0, std::memory_order_release);
  gpu_discard_draws_.store(0, std::memory_order_release);
  gpu_discard_waits_.store(0, std::memory_order_release);
  swap_count_.store(0, std::memory_order_release);
  present_count_.store(0, std::memory_order_release);
  last_swap_qpc_.store(0, std::memory_order_release);
  last_swap_ordinal_.store(0, std::memory_order_release);
  last_executed_swap_ordinal_ = 0u;
  present_swap_ordinal_ = 0u;
  last_executed_guest_wake_ns_ = 0;
  present_guest_wake_ns_ = 0;
  {
    std::lock_guard<std::mutex> lock(lag_marks_mutex_);
    lag_marks_.Clear();
  }
  detached_tex_failed_cap_.store(0, std::memory_order_release);
  watch_arms_.store(0u, std::memory_order_release);
  soft_watch_hits_.store(0u, std::memory_order_release);
  write_faults_.store(0u, std::memory_order_release);
  write_faults_total_.store(0u, std::memory_order_release);
  backend_frames_executed_.store(0u, std::memory_order_release);
  soft_watch_enabled_ = IsEnvFlagDefaultTrue("DOA4_SOFT_WATCH");
  timing_window_.Reset();
  {
    std::lock_guard<std::mutex> lock(timing_stats_mutex_);
    timing_snapshot_ = {};
  }
  {
    std::lock_guard<std::mutex> lock(capture_telemetry_mutex_);
    detached_capture_telemetry_ = {};
  }
  {
    std::lock_guard<std::mutex> lock(capture_mutex_);
    ui_thread_id_ = std::thread::id{};
    capture_device_ready_ = false;
    capture_shutdown_ = false;
    active_capture_.reset();
    capture_pending_.store(false, std::memory_order_release);
  }
  in_present_ = false;
  logged_backend_ = false;
  {
    std::lock_guard<std::mutex> lock(active_adapter_mutex_);
    active_backend_name_.clear();
    active_adapter_name_.clear();
    active_driver_name_.clear();
  }
  g_active_driver.store(this, std::memory_order_release);
  return rex::Ok();
}

rex::Result<void> Doa4NativeGraphicsDriver::SetSurface(const rex::NativeWindow& window) {
  if (window.sdl == nullptr) {
    return rex::Err(rex::ErrorCategory::kPlatform,
                    "doa4_native requires an SDL window handle (NativeWindow::sdl is null)");
  }

  // Tear down any previously claimed surface/device before creating a replacement.
  if (device_ || window_ || cmd_ || imgui_initialized_) {
    ReleaseSurfaceResources();
  }

  const std::string backend_override = ReadEnvString("DOA4_NATIVE_GPU_BACKEND");
  ShaderFormatKind active_format =
      ResolveNativeShaderFormat(CurrentPlatform(), backend_override);
  const bool debug_mode = IsEnvFlagEnabled("DOA4_NATIVE_GPU_DEBUG");
  const bool prefer_low_power = IsEnvFlagEnabled("DOA4_NATIVE_PREFER_LOW_POWER");

  auto* sdl_window = static_cast<SDL_Window*>(window.sdl);
  const NativeAspect initial_aspect =
      static_cast<NativeAspect>(requested_aspect_.load(std::memory_order_acquire));
  aspect_resize_.Reset(initial_aspect);
  const RenderExtent extent = ComputeNativeRenderExtent(
      rex::cvar::Query<int32_t>("resolution_scale"),
      rex::cvar::Query<int32_t>("doa4_native_scale_pct"), initial_aspect);
  const uint32_t render_w = extent.width;
  const uint32_t render_h = extent.height;
  const std::filesystem::path shader_cache_dir = REX_PATHS().cache_root.Get();

  auto init_device_and_backend = [&](ShaderFormatKind fmt, bool& out_supports_aniso,
                                     std::string& out_error) -> bool {
    out_supports_aniso = true;
    SDL_GPUDevice* device = CreateNativeGpuDevice(fmt, debug_mode, prefer_low_power, false);
    if (!device) {
      device = CreateNativeGpuDevice(fmt, debug_mode, prefer_low_power, true);
      if (device) {
        out_supports_aniso = false;
        REXLOG_WARN(
            "[doa4][NATIVE] Created {} device with relaxed low-spec features "
            "(anisotropy/depthClamp off)",
            ShaderFormatName(fmt));
      }
    }
    if (!device) {
      out_error = std::format("SDL_CreateGPUDevice ({}) failed: {}", ShaderFormatName(fmt),
                              SDL_GetError());
      return false;
    }
    if (!SDL_SetGPUAllowedFramesInFlight(device, allowed_frames_in_flight_)) {
      REXLOG_WARN("[doa4][NATIVE] SDL_SetGPUAllowedFramesInFlight({}) failed: {}",
                  allowed_frames_in_flight_, SDL_GetError());
    }
    if (!SDL_ClaimWindowForGPUDevice(device, sdl_window)) {
      out_error = std::format("SDL_ClaimWindowForGPUDevice ({}) failed: {}", ShaderFormatName(fmt),
                              SDL_GetError());
      SDL_DestroyGPUDevice(device);
      return false;
    }
    device_ = device;
    shader_format_ = fmt;
    window_ = sdl_window;
    // Auto-probe SDL_QueryGPUFence polarity once per device to work around vendored SDL 3.4.14
    // METAL_QueryFence returning inverted busy polarity (false when signaled, true when busy).
    fence_signaled_polarity_ = true;
    if (SDL_GPUCommandBuffer* probe_cmd = SDL_AcquireGPUCommandBuffer(device_)) {
      if (SDL_GPUFence* probe_fence = SDL_SubmitGPUCommandBufferAndAcquireFence(probe_cmd)) {
        if (SDL_WaitForGPUFences(device_, true, &probe_fence, 1)) {
          fence_signaled_polarity_ = SDL_QueryGPUFence(device_, probe_fence);
        }
        // Drain submittedCommandBuffers on all backends (including Metal, where WaitForFences does
        // not run CleanCommandBuffer) before releasing probe_fence.
        SDL_WaitForGPUIdle(device_);
        SDL_ReleaseGPUFence(device_, probe_fence);
      }
    }
    const bool backend_ok = backend_.Initialize(device_, render_w, render_h, shader_cache_dir, fmt,
                                                out_supports_aniso);
    if (!backend_ok) {
      out_error = std::format("Native renderer ({}) backend initialization failed at {}x{}",
                              ShaderFormatName(fmt), render_w, render_h);
      ReleaseSurfaceResources();
      return false;
    }
    return true;
  };

  bool supports_anisotropy = true;
  std::string init_error;
  bool init_ok = init_device_and_backend(active_format, supports_anisotropy, init_error);
  if (!init_ok && ShouldFallbackD3d12ToVulkan(CurrentPlatform(), backend_override, active_format)) {
    REXLOG_WARN("[doa4][NATIVE] D3D12 init failed ({}); falling back to Vulkan SPIR-V", init_error);
    active_format = ShaderFormatKind::kSpirv;
    init_ok = init_device_and_backend(active_format, supports_anisotropy, init_error);
  }
  if (!init_ok) {
    REXLOG_ERROR("[doa4][NATIVE] {}", init_error);
    return rex::Err(
        rex::ErrorCategory::kPlatform,
        std::format("{}. Update your GPU driver or switch to Xenos in dead_or_alive_4.toml "
                    "(gpu_driver = \"any\").",
                    init_error));
  }

  pacer_.ResetForStart();
  applied_unlocked_rate_ =
      NormalizeUnlockedRateValue(unlocked_rate_requested_.load(std::memory_order_acquire));
  rex::gpu::unlocked::SetActiveRate(applied_unlocked_rate_);
  rex::gpu::unlocked::SetStoodDown(applied_unlocked_rate_ != 60);
  BindOrRefreshPresentVsync();
  BindOrRefreshVblankRate();
  ApplyPresentModeOnUiThread(present_vsync_requested_.load(std::memory_order_acquire));
  has_presented_once_ = false;
  was_window_active_ = false;
  force_present_ = true;
  last_present_ns_ = 0;
  last_executed_swap_ordinal_ = 0u;
  present_swap_ordinal_ = 0u;
  last_executed_guest_wake_ns_ = 0;
  present_guest_wake_ns_ = 0;
  diag_focused_presents_ = 0u;
  diag_unfocused_presents_ = 0u;
  diag_skip_occluded_ = 0u;
  diag_acquire_fails_ = 0u;
  diag_wake_us_sum_ = 0u;
  diag_wake_samples_ = 0u;
  diag_wake_gt5ms_ = 0u;
  diag_acquire_us_sum_ = 0u;
  diag_acquire_gt5ms_ = 0u;
  diag_submit_us_sum_ = 0u;
  diag_submit_samples_ = 0u;
  diag_submit_gt5ms_ = 0u;
  last_swap_steady_ns_.store(0, std::memory_order_relaxed);
  BindOrRefreshAnisoOverride();

  int px_w = 0;
  int px_h = 0;
  if (SDL_GetWindowSizeInPixels(window_, &px_w, &px_h) && px_w > 0 && px_h > 0) {
    surface_w_ = static_cast<rex::u32>(px_w);
    surface_h_ = static_cast<rex::u32>(px_h);
  }

  const SDL_GPUTextureFormat swap_fmt = SDL_GetGPUSwapchainTextureFormat(device_, window_);

  const char* backend_name = SDL_GetGPUDeviceDriver(device_);
  const char* adapter_name = nullptr;
  const char* driver_name = nullptr;
  if (const SDL_PropertiesID dev_props = SDL_GetGPUDeviceProperties(device_); dev_props != 0) {
    adapter_name = SDL_GetStringProperty(dev_props, SDL_PROP_GPU_DEVICE_NAME_STRING, nullptr);
    driver_name = SDL_GetStringProperty(dev_props, SDL_PROP_GPU_DEVICE_DRIVER_NAME_STRING, nullptr);
  }
  {
    std::lock_guard<std::mutex> lock(active_adapter_mutex_);
    active_backend_name_ = backend_name ? backend_name : "";
    active_adapter_name_ = adapter_name ? adapter_name : "";
    active_driver_name_ = driver_name ? driver_name : "";
  }

  if (!logged_backend_) {
    logged_backend_ = true;
    // Match Xenos GPU Present thread priority (GraphicsSystem::Start) so guest CPU workers cannot
    // preempt main-thread presentation after WakeUiLoop().
    rex::platform::SetCurrentThreadPriority(rex::platform::ThreadPriority::kAboveNormal);
    REXLOG_INFO(
        "[doa4][NATIVE] SDL_GPU backend='{}' adapter='{}' shader_format={} render={}x{} "
        "swapchain_format={} debug={} low_power={} msaa=1 post_effect={} present_mode={} "
        "present_vsync={} frames_in_flight={} unlocked_rate={} display_hz={:.1f} fence_pol={}",
        backend_name ? backend_name : "unknown", adapter_name ? adapter_name : "unknown",
        ShaderFormatName(active_format), render_w, render_h, static_cast<int>(swap_fmt), debug_mode,
        prefer_low_power ? "true" : "false", PostEffectName(GetPostEffect()),
        PresentModeName(active_present_mode_), applied_present_vsync_ ? "true" : "false",
        allowed_frames_in_flight_, applied_unlocked_rate_, display_hz_,
        fence_signaled_polarity_ ? "true" : "false");
  }

  {
    std::lock_guard<std::mutex> lock(capture_mutex_);
    ui_thread_id_ = std::this_thread::get_id();
    capture_device_ready_ = true;
    capture_shutdown_ = false;
    active_capture_.reset();
    capture_pending_.store(false, std::memory_order_release);
  }
  uint32_t wakeup_ev = ui_wakeup_event_.load(std::memory_order_acquire);
  if (!ShouldPostUiWakeupEvent(wakeup_ev)) {
    wakeup_ev = SDL_RegisterEvents(1);
    if (ShouldPostUiWakeupEvent(wakeup_ev)) {
      ui_wakeup_event_.store(wakeup_ev, std::memory_order_release);
    }
  }
  ui_wakeup_active_.store(ShouldPostUiWakeupEvent(wakeup_ev), std::memory_order_release);
  in_present_ = false;
  has_surface_.store(true, std::memory_order_release);

  return rex::Ok();
}

rex::Result<void> Doa4NativeGraphicsDriver::AttachTitle(const rex::TitleInfo& info,
                                                        rex::IPhysicalMemory& memory,
                                                        rex::IPhysicalWriteWatch& watch,
                                                        rex::IGuestInterrupts& interrupts) {
  (void)info;
  // Clean re-attach safety if AttachTitle is called again without an intervening DetachTitle.
  DetachTitle();

  physical_memory_.store(&memory, std::memory_order_release);
  write_watch_guard_ = watch.AddWriteListener(write_listener_);
  write_watch_.store(&watch, std::memory_order_release);
  backend_.SetShaderCacheDir(REX_PATHS().cache_root.Get());
  guest_interrupts_ = &interrupts;
  rex::IGuestInterrupts* const interrupts_ptr = &interrupts;
  pacer_.ResetForStart();
  swap_pacer_.Reset();
  frame_delay_ctrl_.Reset();
  last_guest_wake_ns_.store(0, std::memory_order_release);
  last_frame_work_ns_.store(0, std::memory_order_release);
  frame_delay_active_last_.store(false, std::memory_order_release);
  frame_delay_overrun_.store(false, std::memory_order_release);
  vsync_running_.store(true, std::memory_order_release);

  // Match XenosGraphicsDriverBase::AttachTitle host-thread layout ("GPU Commands" before
  // "GPU VSync") so kernel object handles and 256 KB guest host-thread stacks stay bit-exact
  // in mixed doa4_native <-> Xenos (d3d12/vulkan) rollback netplay sessions.
  auto cmd_thread = interrupts.StartHostThread(
      kCompatHostThreadNames[0], [this](std::stop_token stop) {
        rex::savestate::BindHostThreadKind(3, rex::savestate::kNameGpuCommands);
        std::stop_callback wake(stop, [this] {
          std::lock_guard<std::mutex> lock(cmd_thread_mutex_);
          cmd_thread_cv_.notify_all();
        });
        std::unique_lock<std::mutex> lock(cmd_thread_mutex_);
        rex::savestate::WaitScope ss_wait(true);
        cmd_thread_cv_.wait(lock, [this, &stop] {
          return stop.stop_requested() || !vsync_running_.load(std::memory_order_acquire);
        });
      });
  if (!cmd_thread) {
    vsync_running_.store(false, std::memory_order_release);
    write_watch_.store(nullptr, std::memory_order_release);
    write_watch_guard_ = rex::ScopeGuard{};
    write_tracker_.Reset();
    physical_memory_.store(nullptr, std::memory_order_release);
    guest_interrupts_ = nullptr;
    return rex::Err(std::move(cmd_thread.error()));
  }
  cmd_thread_ = std::move(*cmd_thread);

  auto thread =
      interrupts.StartHostThread(kCompatHostThreadNames[1], [this, interrupts_ptr](std::stop_token stop) {
        rex::savestate::BindHostThreadKind(3, rex::savestate::kNameGpuVsync);
        FramePacer60Hz vblank_pacer;
        while (vsync_running_.load(std::memory_order_acquire) && !stop.stop_requested()) {
          const int64_t sleep_ns = vblank_pacer.NextSleepNs(
              SteadyNowNs(), vblank_rate_x100_.load(std::memory_order_acquire));
          if (sleep_ns > 0) {
            const int64_t clamped_ns = std::min<int64_t>(sleep_ns, 50000000LL);
            rex::savestate::WaitScope ss_wait(true);
            rex::platform::SleepFor(std::chrono::nanoseconds(clamped_ns));
          }
          if (ShouldRaiseNativeVblank(
                  interrupts_ptr != nullptr,
                  stop.stop_requested() || !vsync_running_.load(std::memory_order_acquire))) {
            (void)interrupts_ptr->RaiseGraphicsInterrupt(0, 2);
          }
        }
      });
  if (!thread) {
    {
      std::lock_guard<std::mutex> lock(cmd_thread_mutex_);
      vsync_running_.store(false, std::memory_order_release);
    }
    cmd_thread_cv_.notify_all();
    cmd_thread_ = rex::ScopeGuard{};
    write_watch_.store(nullptr, std::memory_order_release);
    write_watch_guard_ = rex::ScopeGuard{};
    write_tracker_.Reset();
    physical_memory_.store(nullptr, std::memory_order_release);
    guest_interrupts_ = nullptr;
    return rex::Err(std::move(thread.error()));
  }
  vsync_thread_ = std::move(*thread);
  {
    std::lock_guard<std::mutex> lock(capture_mutex_);
    if (capture_device_ready_) {
      capture_shutdown_ = false;
    }
  }
  return rex::Ok();
}

void Doa4NativeGraphicsDriver::DetachTitle() {
  chunk_streaming_enabled_.store(false, std::memory_order_release);
  pacer_.Stop();
  rollback_epoch_.fetch_add(1u, std::memory_order_acq_rel);
  rex::gpu::unlocked::SetStoodDown(true);
  {
    std::lock_guard<std::mutex> lock(capture_mutex_);
    capture_shutdown_ = true;
    active_capture_.reset();
    capture_pending_.store(false, std::memory_order_release);
  }
  capture_cv_.notify_all();
  {
    std::lock_guard<std::mutex> lock(cmd_thread_mutex_);
    vsync_running_.store(false, std::memory_order_release);
  }
  cmd_thread_cv_.notify_all();
  vsync_thread_ = rex::ScopeGuard{};
  cmd_thread_ = rex::ScopeGuard{};
  write_watch_.store(nullptr, std::memory_order_release);
  write_watch_guard_ = rex::ScopeGuard{};
  {
    std::lock_guard<std::mutex> watch_lock(watch_range_mutex_);
    write_tracker_.Reset();
    soft_ranges_scratch_.clear();
    hard_promote_scratch_.clear();
    hard_promote_ranges_scratch_.clear();
  }
  physical_memory_.store(nullptr, std::memory_order_release);
  guest_interrupts_ = nullptr;
  detached_tex_failed_cap_.fetch_add(CaptureGetTexFailedCount(), std::memory_order_relaxed);
  {
    std::lock_guard<std::mutex> lock(capture_telemetry_mutex_);
    detached_capture_telemetry_.Accumulate(CaptureGetTelemetry());
  }
  {
    std::lock_guard<std::mutex> lock(frame_mutex_);
    pending_queue_.Clear();
  }
  {
    std::lock_guard<std::mutex> lock(bundle_pool_mutex_);
    bundle_pool_.Clear();
  }
  backend_.ClearGuestShaders();
  backend_.ResetXboxGammaLut();
  CaptureReset();
}

rex::gpu::FrameStatus Doa4NativeGraphicsDriver::WaitForFrame(rex::u32 timeout_ms) {
  (void)timeout_ms;
  const bool new_frame = frame_ready_.exchange(false, std::memory_order_acq_rel);
  if (capture_pending_.load(std::memory_order_acquire)) {
    return rex::gpu::FrameStatus{.new_frame = true};
  }
  return rex::gpu::FrameStatus{.new_frame = new_frame};
}

void Doa4NativeGraphicsDriver::ServicePendingCaptureOnUiThread() {
  if (!capture_pending_.load(std::memory_order_acquire)) {
    return;
  }
  std::shared_ptr<PendingCapture> req;
  {
    std::lock_guard<std::mutex> lock(capture_mutex_);
    req = active_capture_;
    capture_pending_.store(false, std::memory_order_release);
  }
  if (!req) {
    return;
  }
  uint32_t w = 0u;
  uint32_t h = 0u;
  std::vector<uint8_t> data;
  std::vector<float> floats;
  float depth = 1.0f;
  bool ok = false;
  switch (req->kind) {
    case PendingCapture::Kind::kPresentOutput:
      ok = backend_.CapturePresentOutput(w, h, data, GetPostEffect(), GetXboxGammaEnabled());
      break;
    case PendingCapture::Kind::kRtAliasRgba8:
      ok = backend_.ReadbackRtAliasRgba8(req->tex_addr, req->target_w, req->target_h, data);
      w = req->target_w;
      h = req->target_h;
      break;
    case PendingCapture::Kind::kRtAliasR32FBatch:
      ok = backend_.ReadbackRtAliasR32FBatch(req->batch_tex_addrs, floats);
      break;
    case PendingCapture::Kind::kDepthSampleR32F:
      ok = backend_.ReadbackDepthSampleR32F(req->tex_addr, req->sample_u, req->sample_v, depth);
      break;
  }
  {
    std::lock_guard<std::mutex> lock(capture_mutex_);
    req->width = w;
    req->height = h;
    req->data = std::move(data);
    req->floats = std::move(floats);
    req->depth = depth;
    req->ok = ok;
    req->done = true;
    if (active_capture_ == req) {
      active_capture_.reset();
    }
  }
  capture_cv_.notify_all();
}

void Doa4NativeGraphicsDriver::ResizeSurface(rex::u32 width, rex::u32 height) {
  surface_w_ = width;
  surface_h_ = height;
  force_present_ = true;
}

void Doa4NativeGraphicsDriver::DrainOrphanEvictionsOnUiThread() {
  std::vector<EvictResourceCmd> local_orphans;
  {
    std::lock_guard<std::mutex> lock(frame_mutex_);
    pending_queue_.DrainOrphanEvictions(local_orphans);
  }
  if (!local_orphans.empty()) {
    backend_.ExecuteEvictionsOnly(local_orphans);
  }
}

void Doa4NativeGraphicsDriver::ExecuteDrainedFramesOnUiThread(
    std::vector<PendingNativeFrame>& local_frames,
    bool allow_prediction_capture) {
  const bool cap_pending_now = capture_pending_.load(std::memory_order_acquire);
  for (size_t i = 0u; i < local_frames.size(); ++i) {
    PendingNativeFrame& f = local_frames[i];
    const bool is_partial = f.is_partial_chunk;
    const bool is_final = (i + 1u == local_frames.size());
    const bool defer_evict =
        (!is_partial && applied_unlocked_rate_ != 60 && is_final && !cap_pending_now &&
         allow_prediction_capture);
    // Use a dedicated command buffer so ExecuteFrame can split submissions before overflowing
    // SDL3 D3D12's per-command-buffer GPU sampler/view descriptor heaps (SDL_gpu_d3d12.c:5041).
    SDL_GPUCommandBuffer* exec_cmd = SDL_AcquireGPUCommandBuffer(device_);
    if (!exec_cmd) {
      std::vector<PendingNativeFrame> remaining;
      remaining.reserve(local_frames.size() - i);
      for (size_t j = i; j < local_frames.size(); ++j) {
        remaining.push_back(std::move(local_frames[j]));
      }
      std::lock_guard<std::mutex> lock(frame_mutex_);
      pending_queue_.RestoreUnconsumedFront(std::move(remaining), {}, {}, {}, {});
      break;
    }
    backend_.ExecuteFrame(exec_cmd, f.bundle, f.tex_uploads, f.buf_uploads, f.pre_evictions,
                          f.post_evictions, defer_evict,
                          defer_evict ? &deferred_post_evictions_ : nullptr, is_partial);
    if (is_partial) {
      ++diag_midframe_chunks_exec_;
    } else {
      if (f.swap_ordinal != 0u) {
        last_executed_swap_ordinal_ = f.swap_ordinal;
      }
      if (f.guest_wake_ns > 0) {
        last_executed_guest_wake_ns_ = f.guest_wake_ns;
      }
    }
    const bool cmd_ok = (exec_cmd != nullptr);
    if (exec_cmd) {
      if (!is_partial && allow_prediction_capture && is_final) {
        // Stamp when the final real-frame GPU work enters the queue; real_fence_ is acquired on
        // the swapchain-presenting cmd_ in EndPresent() so it covers BlitToSwapchain + ImGui too.
        real_exec_submit_ns_ = SteadyNowNs();
      }
      SDL_SubmitGPUCommandBuffer(exec_cmd);
    }
    if (!f.tex_uploads.empty() || !f.buf_uploads.empty() || !f.pre_evictions.empty() ||
        !f.post_evictions.empty()) {
      if (defer_evict) {
        FlushDeferredPostEvictionsOnUiThread();
        ReleaseActiveBundleToPool();
      }
      RecycleBundle(std::move(f.bundle));
      std::vector<PendingNativeFrame> remaining;
      remaining.reserve(local_frames.size() - (i + 1u));
      for (size_t j = i + 1u; j < local_frames.size(); ++j) {
        remaining.push_back(std::move(local_frames[j]));
      }
      std::lock_guard<std::mutex> lock(frame_mutex_);
      pending_queue_.RestoreUnconsumedFront(std::move(remaining), std::move(f.tex_uploads),
                                            std::move(f.buf_uploads), std::move(f.pre_evictions),
                                            std::move(f.post_evictions));
      break;
    }
    if (defer_evict) {
      if (cmd_ok) {
        CaptureActiveBundleFromFrame(std::move(f.bundle));
      } else {
        RecycleBundle(std::move(f.bundle));
        FlushDeferredPostEvictionsOnUiThread();
        ReleaseActiveBundleToPool();
      }
    } else {
      RecycleBundle(std::move(f.bundle));
    }
  }
}

void Doa4NativeGraphicsDriver::ExecutePartialChunksOnUiThread(
    std::vector<PendingNativeFrame>& local_chunks) {
  const auto t0 = std::chrono::steady_clock::now();
  for (size_t i = 0u; i < local_chunks.size(); ++i) {
    PendingNativeFrame& f = local_chunks[i];
    SDL_GPUCommandBuffer* exec_cmd = SDL_AcquireGPUCommandBuffer(device_);
    if (!exec_cmd) {
      std::vector<PendingNativeFrame> remaining;
      remaining.reserve(local_chunks.size() - i);
      for (size_t j = i; j < local_chunks.size(); ++j) {
        remaining.push_back(std::move(local_chunks[j]));
      }
      std::lock_guard<std::mutex> lock(frame_mutex_);
      pending_queue_.RestoreUnconsumedFront(std::move(remaining), {}, {}, {}, {});
      break;
    }
    backend_.ExecuteFrame(exec_cmd, f.bundle, f.tex_uploads, f.buf_uploads, f.pre_evictions,
                          f.post_evictions, false, nullptr, /*is_partial_chunk=*/true);
    ++diag_midframe_chunks_exec_;
    if (exec_cmd) {
      SDL_SubmitGPUCommandBuffer(exec_cmd);
    }
    RecycleBundle(std::move(f.bundle));
    if (!f.tex_uploads.empty() || !f.buf_uploads.empty() || !f.pre_evictions.empty() ||
        !f.post_evictions.empty()) {
      std::vector<PendingNativeFrame> remaining;
      remaining.reserve(local_chunks.size() - (i + 1u));
      for (size_t j = i + 1u; j < local_chunks.size(); ++j) {
        remaining.push_back(std::move(local_chunks[j]));
      }
      std::lock_guard<std::mutex> lock(frame_mutex_);
      pending_queue_.RestoreUnconsumedFront(std::move(remaining), std::move(f.tex_uploads),
                                            std::move(f.buf_uploads), std::move(f.pre_evictions),
                                            std::move(f.post_evictions));
      break;
    }
  }
  const auto dt_us = std::chrono::duration_cast<std::chrono::microseconds>(
                         std::chrono::steady_clock::now() - t0)
                         .count();
  if (dt_us > 0) {
    pending_chunk_work_us_ += dt_us;
  }
}

void Doa4NativeGraphicsDriver::ExecutePendingFramesOnUiThread(bool allow_prediction_capture) {
  std::vector<PendingNativeFrame> local_frames;
  std::vector<EvictResourceCmd> local_orphans;
  {
    std::lock_guard<std::mutex> lock(frame_mutex_);
    pending_queue_.DrainAll(local_frames, local_orphans);
  }
  if (!local_orphans.empty()) {
    backend_.ExecuteEvictionsOnly(local_orphans);
  }
  ExecuteDrainedFramesOnUiThread(local_frames, allow_prediction_capture);
}

void Doa4NativeGraphicsDriver::FlushDeferredPostEvictionsOnUiThread() {
  if (deferred_post_evictions_.empty()) {
    return;
  }
  if (device_) {
    backend_.ExecuteEvictionsOnly(deferred_post_evictions_);
  }
  deferred_post_evictions_.clear();
}

void Doa4NativeGraphicsDriver::ReleaseActiveBundleToPool() {
  if (has_active_bundle_) {
    RecycleBundle(std::move(active_bundle_));
    has_active_bundle_ = false;
  } else {
    active_bundle_.Clear();
  }
}

void Doa4NativeGraphicsDriver::CaptureActiveBundleFromFrame(NativeFrameBundle&& bundle) {
  ReleaseActiveBundleToPool();
  active_bundle_ = std::move(bundle);
  // inline_vb_bytes is upload-only; clear its logical size while retaining heap capacity so
  // ReleaseActiveBundleToPool() hands a warm buffer back to the guest capture thread at >60 FPS.
  // Retain cmds.vertices and d3d.inline_indices because ExecuteRenderCommands bounds-checks their
  // sizes for 2D draws and inline-IB 3D draws.
  active_bundle_.d3d.inline_vb_bytes.clear();
  has_active_bundle_ = !active_bundle_.Empty();
  if (!has_active_bundle_) {
    FlushDeferredPostEvictionsOnUiThread();
  }
}

void Doa4NativeGraphicsDriver::ClearPredictedSchedule(bool record_pacing) noexcept {
  if (pred_schedule_active_ && record_pacing) {
    budget_guard_.NoteTickPacing(pred_extra_count_, pred_tick_presented_, pred_tick_missed_,
                                 pred_tick_busy_skips_);
  }
  pred_schedule_active_ = false;
  pred_extra_count_ = 0u;
  pred_next_slot_ = 0u;
  pred_tick_presented_ = 0u;
  pred_tick_missed_ = 0u;
  pred_tick_busy_skips_ = 0u;
  pred_real_swap_ns_ = 0;
  pred_real_anchor_ns_ = 0;
}

void Doa4NativeGraphicsDriver::AdvanceOrFinalizePredictedSlotAfterSkip() noexcept {
  ++pred_next_slot_;
  if (pred_next_slot_ < pred_extra_count_) {
    pacer_.Arm(PredictedSlotTargetNs(pred_real_anchor_ns_, pred_next_slot_, pred_extra_count_));
  } else {
    ClearPredictedSchedule(true);
    pacer_.Disarm();
  }
}

void Doa4NativeGraphicsDriver::StandDownAndFlushPredictionOnUiThread() {
  rex::gpu::unlocked::SetStoodDown(applied_unlocked_rate_ != 60);
  FlushDeferredPostEvictionsOnUiThread();
  backend_.ClearPredictedPresentOverride();
  ReleaseActiveBundleToPool();
  pending_real_scene_word_ = rex::gpu::unlocked::kSceneWordDefault;
  has_pending_real_scene_word_ = false;
}

void Doa4NativeGraphicsDriver::RetireCompletedFence(SDL_GPUFence*& fence) {
  if (fence != nullptr) {
    // Detach from pacer before retiring; SDL_ReleaseGPUFence is deferred until after the next
    // swapchain-presenting SDL_SubmitGPUCommandBuffer (or SDL_WaitForGPUIdle) cleans the command
    // buffer in SDL 3.4.14 D3D12/Metal.
    pacer_.ClearWatchFence(fence);
    if (device_ != nullptr) {
      retired_fences_.push_back(fence);
    }
    fence = nullptr;
  }
}

void Doa4NativeGraphicsDriver::DeferOrRetireFence(SDL_GPUFence*& fence) {
  if (fence != nullptr) {
    pacer_.ClearWatchFence(fence);
    if (device_ != nullptr) {
      if (IsGpuFenceComplete(device_, fence, fence_signaled_polarity_)) {
        retired_fences_.push_back(fence);
      } else {
        pending_release_fences_.push_back(fence);
      }
    }
    fence = nullptr;
  }
}

void Doa4NativeGraphicsDriver::FlushRetiredFencesOnUiThread() noexcept {
  if (retired_fences_.empty()) {
    return;
  }
  if (device_ != nullptr) {
    for (SDL_GPUFence* f : retired_fences_) {
      if (f != nullptr) {
        SDL_ReleaseGPUFence(device_, f);
      }
    }
  }
  retired_fences_.clear();
}

void Doa4NativeGraphicsDriver::DrainAndReleaseAllFencesOnUiThread(bool gpu_already_idle) noexcept {
  pacer_.ClearWatchFence(real_fence_);
  pacer_.ClearWatchFence(pred_fence_);
  const bool any_fences = (real_fence_ != nullptr) || (pred_fence_ != nullptr) ||
                          !pending_release_fences_.empty() || !retired_fences_.empty();
  if (device_ != nullptr && any_fences) {
    if (!gpu_already_idle) {
      SDL_WaitForGPUIdle(device_);
    }
    if (real_fence_ != nullptr) {
      SDL_ReleaseGPUFence(device_, real_fence_);
    }
    if (pred_fence_ != nullptr) {
      SDL_ReleaseGPUFence(device_, pred_fence_);
    }
    for (SDL_GPUFence* f : pending_release_fences_) {
      if (f != nullptr) {
        SDL_ReleaseGPUFence(device_, f);
      }
    }
    for (SDL_GPUFence* f : retired_fences_) {
      if (f != nullptr) {
        SDL_ReleaseGPUFence(device_, f);
      }
    }
  }
  real_fence_ = nullptr;
  real_fence_watch_id_ = 0u;
  real_exec_submit_ns_ = 0;
  real_submit_ns_ = 0;
  real_fence_observed_ = false;
  pred_fence_ = nullptr;
  pred_fence_watch_id_ = 0u;
  pred_exec_submit_ns_ = 0;
  pred_submit_ns_ = 0;
  pred_fence_observed_ = false;
  pred_fence_allocated_scratch_ = false;
  pred_pending_extra_count_ = 1u;
  pred_pending_cpu_ms_ = 0.0;
  pred_pending_allocated_scratch_ = false;
  present_track_real_fence_ = false;
  present_allow_prediction_ = false;
  pending_release_fences_.clear();
  retired_fences_.clear();
}

void Doa4NativeGraphicsDriver::PollGpuFencesNonBlocking(int64_t now_ns) {
  if (!device_) {
    DrainAndReleaseAllFencesOnUiThread(/*gpu_already_idle=*/true);
    return;
  }
  if (real_fence_ != nullptr) {
    int64_t done_ns = 0;
    const bool watch_done =
        pacer_.TakeWatchDoneNs(NativeSubtickPacer::kWatchReal, real_fence_watch_id_, done_ns);
    if (watch_done || IsGpuFenceComplete(device_, real_fence_, fence_signaled_polarity_)) {
      const int64_t complete_ns = watch_done ? done_ns : now_ns;
      if (!real_fence_observed_) {
        const double wall_ms = (complete_ns >= real_submit_ns_)
                                   ? static_cast<double>(complete_ns - real_submit_ns_) * 1e-6
                                   : 0.0;
        budget_guard_.ObserveRealFrame(pred_real_cpu_ms_, wall_ms);
        real_fence_observed_ = true;
      }
      RetireCompletedFence(real_fence_);
      real_fence_watch_id_ = 0u;
    }
  }
  if (pred_fence_ != nullptr) {
    int64_t done_ns = 0;
    const bool watch_done =
        pacer_.TakeWatchDoneNs(NativeSubtickPacer::kWatchPred, pred_fence_watch_id_, done_ns);
    if (watch_done || IsGpuFenceComplete(device_, pred_fence_, fence_signaled_polarity_)) {
      const int64_t complete_ns = watch_done ? done_ns : now_ns;
      if (!pred_fence_observed_) {
        const double wall_ms = (complete_ns >= pred_submit_ns_)
                                   ? static_cast<double>(complete_ns - pred_submit_ns_) * 1e-6
                                   : 0.0;
        const double observed_cpu_ms = pred_fence_allocated_scratch_ ? -1.0 : pred_fence_cpu_ms_;
        budget_guard_.ObservePredFrame(observed_cpu_ms, wall_ms, pred_fence_extra_count_);
        pred_fence_observed_ = true;
      }
      RetireCompletedFence(pred_fence_);
      pred_fence_watch_id_ = 0u;
      pred_fence_allocated_scratch_ = false;
    }
  }
  for (size_t i = pending_release_fences_.size(); i > 0u; --i) {
    SDL_GPUFence* f = pending_release_fences_[i - 1u];
    if (f == nullptr) {
      pending_release_fences_[i - 1u] = pending_release_fences_.back();
      pending_release_fences_.pop_back();
    } else if (IsGpuFenceComplete(device_, f, fence_signaled_polarity_)) {
      retired_fences_.push_back(f);
      pending_release_fences_[i - 1u] = pending_release_fences_.back();
      pending_release_fences_.pop_back();
    }
  }
}

void Doa4NativeGraphicsDriver::ResetUnlockedStateOnUiThread() noexcept {
  ClearPredictedSchedule(false);
  deferred_post_evictions_.clear();
  for (auto& slot : capture_slots_) {
    slot.Reset();
  }
  partners_[0].clear();
  partners_[1].clear();
  partners_swap_[0] = UINT32_MAX;
  partners_swap_[1] = UINT32_MAX;
  view_cur_.clear();
  view_prev_.clear();
  active_bundle_.Clear();
  has_active_bundle_ = false;
  active_plan_ = {};
  active_rt_scan_.Clear();
  pred_const_patch_.Clear();
  budget_guard_.Reset();
  ui_seen_rollback_epoch_ = rollback_epoch_.load(std::memory_order_acquire);
  scene_span_ = {};
  scene_prev_ = rex::gpu::unlocked::kSceneWordDefault;
  pending_real_scene_word_ = rex::gpu::unlocked::kSceneWordDefault;
  has_pending_real_scene_word_ = false;
  pred_swap_counter_ = 0u;
  pred_cur_swap_ = 0u;
  pred_real_cpu_ms_ = 0.0;
  next_fence_watch_id_ = 0u;
  real_fence_watch_id_ = 0u;
  real_exec_submit_ns_ = 0;
  real_submit_ns_ = 0;
  real_fence_observed_ = false;
  pred_fence_watch_id_ = 0u;
  pred_exec_submit_ns_ = 0;
  pred_submit_ns_ = 0;
  pred_fence_observed_ = false;
  pred_fence_extra_count_ = 1u;
  pred_fence_cpu_ms_ = 0.0;
  pred_fence_allocated_scratch_ = false;
  pred_pending_extra_count_ = 1u;
  pred_pending_cpu_ms_ = 0.0;
  pred_pending_allocated_scratch_ = false;
  present_is_predicted_ = false;
  present_had_real_frame_ = false;
  present_track_real_fence_ = false;
  present_allow_prediction_ = false;
  last_present_was_predicted_ = false;
  uf_fight_ticks_ = 0u;
  uf_made_ = 0u;
  uf_presented_ = 0u;
  uf_late_ = 0u;
  uf_late_real_submit_ = 0u;
  uf_busy_skip_ = 0u;
  uf_acq_skip_ = 0u;
  uf_cut_ = 0u;
  uf_nocam_ = 0u;
  uf_noprev_ = 0u;
  uf_vsync_sd_ = 0u;
  uf_rb_cancels_ = 0u;
  uf_prot_offscreen_max_ = 0u;
  uf_prot_alias_max_ = 0u;
}

void Doa4NativeGraphicsDriver::HandlePendingRollbackOnUiThread() {
  const uint64_t epoch = rollback_epoch_.load(std::memory_order_acquire);
  if (epoch == ui_seen_rollback_epoch_) {
    return;
  }
  ui_seen_rollback_epoch_ = epoch;
  pacer_.Disarm();
  ClearPredictedSchedule(false);
  if (applied_unlocked_rate_ != 60) {
    ++uf_rb_cancels_;
  }
  const auto rate_choice = rex::gpu::unlocked::ChooseRate(applied_unlocked_rate_);
  const uint32_t target_extra =
      ComputeNativeTargetExtraPasses(rate_choice.rate, active_present_mode_, display_hz_);
  budget_guard_.NoteRollbackDrain(pred_swap_counter_, target_extra);
  FlushDeferredPostEvictionsOnUiThread();
  backend_.ClearPredictedPresentOverride();
  for (auto& slot : capture_slots_) {
    slot.Reset();
  }
  partners_[0].clear();
  partners_[1].clear();
  partners_swap_[0] = UINT32_MAX;
  partners_swap_[1] = UINT32_MAX;
  active_plan_ = {};
  active_rt_scan_.Clear();
  pred_const_patch_.Clear();
  ReleaseActiveBundleToPool();
  scene_prev_ = rex::gpu::unlocked::kSceneWordDefault;
  pending_real_scene_word_ = rex::gpu::unlocked::kSceneWordDefault;
  has_pending_real_scene_word_ = false;
  last_present_was_predicted_ = false;
  rex::gpu::unlocked::SetStoodDown(applied_unlocked_rate_ != 60);
}

void Doa4NativeGraphicsDriver::ApplyUnlockedRateChangeOnUiThread(int32_t want_rate,
                                                                 bool want_present_vsync) {
  chunk_streaming_enabled_.store(false, std::memory_order_release);
  pacer_.Disarm();
  ClearPredictedSchedule(false);
  DrainAndReleaseAllFencesOnUiThread(/*gpu_already_idle=*/false);
  FlushDeferredPostEvictionsOnUiThread();
  backend_.ReleasePredictedScratchRts();
  ReleaseActiveBundleToPool();
  for (auto& slot : capture_slots_) {
    slot.Reset();
  }
  partners_[0].clear();
  partners_[1].clear();
  partners_swap_[0] = UINT32_MAX;
  partners_swap_[1] = UINT32_MAX;
  active_plan_ = {};
  active_rt_scan_.Clear();
  pred_const_patch_.Clear();
  budget_guard_.Reset();
  ui_seen_rollback_epoch_ = rollback_epoch_.load(std::memory_order_acquire);
  scene_span_ = {};
  scene_prev_ = rex::gpu::unlocked::kSceneWordDefault;
  pending_real_scene_word_ = rex::gpu::unlocked::kSceneWordDefault;
  has_pending_real_scene_word_ = false;
  last_present_was_predicted_ = false;
  present_is_predicted_ = false;
  present_had_real_frame_ = false;
  applied_unlocked_rate_ = want_rate;
  ApplyPresentModeOnUiThread(want_present_vsync);
  rex::gpu::unlocked::SetActiveRate(want_rate);
  rex::gpu::unlocked::SetStoodDown(want_rate != 60);
  if (logged_backend_) {
    REXLOG_INFO(
        "[doa4][NATIVE] unlocked_rate updated: rate={} present_mode={} display_hz={:.1f}",
        applied_unlocked_rate_, PresentModeName(active_present_mode_), display_hz_);
  }
}

bool Doa4NativeGraphicsDriver::TryBeginPredictedPresent() {
  if (!device_ || !window_ || !pred_schedule_active_ || !has_active_bundle_ ||
      applied_unlocked_rate_ == 60) {
    return false;
  }
  while (pred_schedule_active_) {
    const int64_t eval_now_ns = SteadyNowNs();
    const int64_t slot_target_ns =
        PredictedSlotTargetNs(pred_real_anchor_ns_, pred_next_slot_, pred_extra_count_);
    const int64_t slot_latest_ns =
        PredictedSlotLatestNs(pred_real_anchor_ns_, pred_next_slot_, pred_extra_count_);
    const int64_t est_pred_total_ns =
        static_cast<int64_t>(std::max(0.0, budget_guard_.EstimatedPredTotalMs()) * 1e6);
    const int64_t est_pred_cpu_ns =
        static_cast<int64_t>(std::max(0.0, budget_guard_.pred_cpu_est_ms()) * 1e6);
    const bool real_fence_pending = (real_fence_ != nullptr);
    // Honor early-wake ordering: unrelated UI events waking before slot_target_ns must not skip
    // this slot as kSkipBusyGpu solely because the prior predicted fence is still completing.
    const bool prev_pred_fence_pending =
        (eval_now_ns >= slot_target_ns) && (pred_fence_ != nullptr);

    const NativeSlotDecision decision = DecidePredictedSlotAction(NativeSlotEvalInput{
        /*has_pending_real_frame=*/false,
        /*rollback_cancelled=*/rollback_epoch_.load(std::memory_order_acquire) !=
            ui_seen_rollback_epoch_,
        /*prev_pred_fence_pending=*/prev_pred_fence_pending,
        /*real_fence_pending=*/real_fence_pending,
        /*now_ns=*/eval_now_ns,
        /*real_swap_ns=*/pred_real_swap_ns_,
        /*slot_target_ns=*/slot_target_ns,
        /*slot_latest_ns=*/slot_latest_ns,
        /*est_pred_total_ns=*/est_pred_total_ns,
        /*est_pred_cpu_ns=*/est_pred_cpu_ns,
    });

    switch (decision) {
      case NativeSlotDecision::kWait:
        if (real_fence_pending && eval_now_ns >= slot_target_ns) {
          pacer_.Arm(std::min<int64_t>(eval_now_ns + 500000LL, slot_latest_ns));
        } else {
          pacer_.Arm(slot_target_ns);
        }
        return false;

      case NativeSlotDecision::kSkipBusyGpu:
        ++pred_tick_busy_skips_;
        ++uf_busy_skip_;
        AdvanceOrFinalizePredictedSlotAfterSkip();
        return false;

      case NativeSlotDecision::kSkipLate:
        ++pred_tick_missed_;
        ++uf_late_;
        ++pred_next_slot_;
        if (pred_next_slot_ >= pred_extra_count_) {
          ClearPredictedSchedule(true);
          pacer_.Disarm();
          return false;
        }
        continue;

      case NativeSlotDecision::kCancelPastGuard:
        if (pred_next_slot_ < pred_extra_count_) {
          const uint32_t rem = pred_extra_count_ - pred_next_slot_;
          pred_tick_missed_ += rem;
          uf_late_ += rem;
          pred_next_slot_ = pred_extra_count_;
        }
        ClearPredictedSchedule(true);
        pacer_.Disarm();
        return false;

      case NativeSlotDecision::kPreemptedByReal:
        HandlePendingRollbackOnUiThread();
        return false;

      case NativeSlotDecision::kPresentNow: {
        pacer_.Disarm();
        in_present_ = true;
        cmd_ = SDL_AcquireGPUCommandBuffer(device_);
        if (!cmd_) {
          ++uf_acq_skip_;
          ++pred_tick_missed_;
          AdvanceOrFinalizePredictedSlotAfterSkip();
          in_present_ = false;
          return false;
        }
        swapchain_tex_ = nullptr;
        swap_w_ = 0;
        swap_h_ = 0;
        // Latency Invariant #4: predicted sub-frames exclusively use non-blocking acquire.
        const bool ok =
            SDL_AcquireGPUSwapchainTexture(cmd_, window_, &swapchain_tex_, &swap_w_, &swap_h_);
        if (!IsSwapchainDrawable(ok, swapchain_tex_ != nullptr, swap_w_, swap_h_)) {
          SDL_SubmitGPUCommandBuffer(cmd_);
          cmd_ = nullptr;
          swapchain_tex_ = nullptr;
          swap_w_ = 0;
          swap_h_ = 0;
          ++uf_acq_skip_;
          ++pred_tick_missed_;
          AdvanceOrFinalizePredictedSlotAfterSkip();
          in_present_ = false;
          return false;
        }
        const int64_t post_acq_ns = SteadyNowNs();
        const int64_t post_acq_elapsed_ns =
            (post_acq_ns >= pred_real_swap_ns_) ? (post_acq_ns - pred_real_swap_ns_) : 0;
        const bool post_acq_late =
            (post_acq_ns > slot_latest_ns) ||
            (post_acq_elapsed_ns > (kTickDurationNs - kNextTickGuardNs - est_pred_cpu_ns)) ||
            (post_acq_elapsed_ns > (kTickDurationNs - kSlotGpuGuardNs - est_pred_total_ns));
        if (post_acq_late) {
          // Swapchain acquire stalled past this slot's window: re-blit the existing real frame
          // onto the acquired swapchain image (zero 3D replay) so we neither cancel an acquired
          // swapchain command buffer nor bleed predicted GPU work into the next real 60 Hz tick.
          backend_.ClearPredictedPresentOverride();
          const bool letterbox = compat_settings_.present_letterbox.Get();
          const int32_t swap_fmt =
              static_cast<int32_t>(SDL_GetGPUSwapchainTextureFormat(device_, window_));
          (void)backend_.BlitToSwapchain(cmd_, swapchain_tex_, swap_w_, swap_h_, swap_fmt,
                                         letterbox, GetPostEffect(), GetXboxGammaEnabled());
          if (SDL_SubmitGPUCommandBuffer(cmd_)) {
            FlushRetiredFencesOnUiThread();
          }
          cmd_ = nullptr;
          swapchain_tex_ = nullptr;
          swap_w_ = 0;
          swap_h_ = 0;
          ++uf_acq_skip_;
          ++pred_tick_missed_;
          AdvanceOrFinalizePredictedSlotAfterSkip();
          in_present_ = false;
          return false;
        }
        // Start predicted CPU recording timer strictly AFTER swapchain acquire so driver acquire
        // latency never contaminates pred_cpu_est_ms_.
        const auto pred_cpu_t0 = std::chrono::steady_clock::now();
        const float t = PredictedSlotFraction(pred_next_slot_, pred_extra_count_, env_override_t_);
        const NativeCaptureSlot& cur_slot = capture_slots_[pred_cur_swap_ % 3u];
        const NativeCaptureSlot& prev_slot = capture_slots_[(pred_cur_swap_ + 2u) % 3u];
        PatchDrawConstantsForFraction(t, active_bundle_.d3d, cur_slot, prev_slot, active_plan_,
                                      pred_const_patch_);
        SDL_GPUCommandBuffer* pred_exec_cmd = SDL_AcquireGPUCommandBuffer(device_);
        if (!pred_exec_cmd) {
          if (SDL_SubmitGPUCommandBuffer(cmd_)) {
            FlushRetiredFencesOnUiThread();
          }
          cmd_ = nullptr;
          swapchain_tex_ = nullptr;
          swap_w_ = 0;
          swap_h_ = 0;
          ++uf_acq_skip_;
          ++pred_tick_missed_;
          AdvanceOrFinalizePredictedSlotAfterSkip();
          in_present_ = false;
          return false;
        }
        bool allocated_scratch = false;
        backend_.ExecutePredictedFrame(pred_exec_cmd, active_bundle_, pred_const_patch_,
                                       active_rt_scan_, &allocated_scratch);
        if (!pred_exec_cmd) {
          backend_.ClearPredictedPresentOverride();
          if (SDL_SubmitGPUCommandBuffer(cmd_)) {
            FlushRetiredFencesOnUiThread();
          }
          cmd_ = nullptr;
          swapchain_tex_ = nullptr;
          swap_w_ = 0;
          swap_h_ = 0;
          ++uf_acq_skip_;
          ++pred_tick_missed_;
          AdvanceOrFinalizePredictedSlotAfterSkip();
          in_present_ = false;
          return false;
        }
        // Stamp when predicted 3D work enters the queue; pred_fence_ is acquired on the
        // swapchain-presenting cmd_ in EndPresent() so it covers BlitToSwapchain + ImGui too.
        pred_exec_submit_ns_ = SteadyNowNs();
        SDL_SubmitGPUCommandBuffer(pred_exec_cmd);
        pred_pending_extra_count_ = pred_extra_count_;
        pred_pending_allocated_scratch_ = allocated_scratch;
        const bool letterbox = compat_settings_.present_letterbox.Get();
        const int32_t swap_fmt =
            static_cast<int32_t>(SDL_GetGPUSwapchainTextureFormat(device_, window_));
        if (!backend_.BlitToSwapchain(cmd_, swapchain_tex_, swap_w_, swap_h_, swap_fmt, letterbox,
                                      GetPostEffect(), GetXboxGammaEnabled())) {
          pred_exec_submit_ns_ = 0;
          pred_pending_cpu_ms_ = -1.0;
          backend_.ClearPredictedPresentOverride();
          if (SDL_SubmitGPUCommandBuffer(cmd_)) {
            FlushRetiredFencesOnUiThread();
          }
          cmd_ = nullptr;
          swapchain_tex_ = nullptr;
          swap_w_ = 0;
          swap_h_ = 0;
          ++uf_acq_skip_;
          ++pred_tick_missed_;
          AdvanceOrFinalizePredictedSlotAfterSkip();
          in_present_ = false;
          return false;
        }
        const auto pred_cpu_us = std::chrono::duration_cast<std::chrono::microseconds>(
                                     std::chrono::steady_clock::now() - pred_cpu_t0)
                                     .count();
        pred_pending_cpu_ms_ = static_cast<double>(pred_cpu_us > 0 ? pred_cpu_us : 0) * 1e-3;
        present_is_predicted_ = true;
        present_had_real_frame_ = false;
        present_track_real_fence_ = false;
        present_allow_prediction_ = false;
        has_presented_once_ = true;
        last_present_ns_ = SteadyNowNs();
        return true;
      }
    }
  }
  return false;
}

void Doa4NativeGraphicsDriver::PreparePredictionAfterRealPresent(int64_t real_submit_ns) {
  if (!device_ || !window_ || applied_unlocked_rate_ == 60 || !has_active_bundle_) {
    return;
  }
  const uint32_t swap = pred_swap_counter_++;
  const uint64_t scene_now =
      env_force_scene_on_
          ? rex::gpu::unlocked::PackScene(true, swap + 1u)
          : (has_pending_real_scene_word_ ? pending_real_scene_word_
                                          : rex::gpu::unlocked::ReadScene());
  pending_real_scene_word_ = rex::gpu::unlocked::kSceneWordDefault;
  has_pending_real_scene_word_ = false;
  const bool gate_ok = rex::gpu::unlocked::SceneGate(scene_now, scene_prev_);
  scene_prev_ = scene_now;

  if (rex::gpu::unlocked::SceneAllows(scene_now)) {
    BuildNativeCaptureSlot(
        swap, active_bundle_.d3d,
        [this](const Draw3DCmd& draw, uint64_t& vs_key, uint64_t& ps_key, uint32_t& used_mask,
               std::array<uint16_t, rex::gpu::unlocked::kPredRegCount>& pred_slots) {
          backend_.QueryDrawPredictionMeta(draw, vs_key, ps_key, used_mask, &pred_slots);
        },
        capture_slots_[swap % 3u]);
  } else {
    capture_slots_[swap % 3u].Reset();
  }

  if (!gate_ok) {
    StandDownAndFlushPredictionOnUiThread();
    return;
  }

  if (scene_span_.IsNewScene(swap)) {
    budget_guard_.OnSceneEnter();
  }
  scene_span_.NoteFightSwap(swap);
  ++uf_fight_ticks_;

  if (pred_real_swap_ns_ > 0 && real_submit_ns > pred_real_swap_ns_ &&
      (real_submit_ns - pred_real_swap_ns_) >= (kTickDurationNs - kNextTickGuardNs - 1000000LL)) {
    // Real frame itself finished too close to the next 60 Hz tick (e.g. OS/DWM/OBS stall); skip
    // prediction prep for this tick without tripping false budget/late cooldowns.
    ++uf_late_real_submit_;
    StandDownAndFlushPredictionOnUiThread();
    return;
  }

  RefreshDisplayHzOnUiThread();
  if (ShouldStandDownForNativeVsync(active_present_mode_, display_hz_)) {
    ++uf_vsync_sd_;
    StandDownAndFlushPredictionOnUiThread();
    return;
  }

  const auto rate_choice = rex::gpu::unlocked::ChooseRate(applied_unlocked_rate_);
  const uint32_t target_extra =
      ComputeNativeTargetExtraPasses(rate_choice.rate, active_present_mode_, display_hz_);
  const uint32_t allowed = budget_guard_.AllowedExtraPasses(target_extra);
  if (allowed == 0u) {
    budget_guard_.NoteSkipped();
    StandDownAndFlushPredictionOnUiThread();
    return;
  }

  AnalyzeFrameStatefulRts(active_bundle_, active_rt_scan_);
  uf_prot_offscreen_max_ =
      std::max<uint64_t>(uf_prot_offscreen_max_, active_rt_scan_.protected_offscreen_rts.size());
  uf_prot_alias_max_ = std::max<uint64_t>(
      uf_prot_alias_max_, active_rt_scan_.protected_color_aliases.size() +
                              active_rt_scan_.protected_depth_aliases.size());

  NativeCaptureSlot& cur_slot = capture_slots_[swap % 3u];
  NativeCaptureSlot& prev_slot = capture_slots_[(swap + 2u) % 3u];
  if (swap == 0u || prev_slot.swap != swap - 1u) {
    ++uf_noprev_;
    partners_swap_[swap & 1u] = UINT32_MAX;
    StandDownAndFlushPredictionOnUiThread();
    return;
  }
  const NativeCaptureSlot* prev2_ptr =
      (swap >= 2u && capture_slots_[(swap + 1u) % 3u].swap == swap - 2u)
          ? &capture_slots_[(swap + 1u) % 3u]
          : nullptr;
  const std::span<const uint32_t> prev_partners =
      (partners_swap_[(swap + 1u) & 1u] == swap - 1u)
          ? std::span<const uint32_t>(partners_[(swap + 1u) & 1u])
          : std::span<const uint32_t>{};
  std::vector<uint32_t>& cur_partners = partners_[swap & 1u];

  BuildNativePredictedPlan(cur_slot, prev_slot, prev2_ptr, prev_partners, unlocked_damp_,
                           pair_scratch_, cam_scratch_, view_cur_, view_prev_, cur_partners,
                           active_plan_);
  if (active_plan_.status != rex::gpu::unlocked::StandDown::kNone) {
    partners_swap_[swap & 1u] = UINT32_MAX;
    if (active_plan_.status == rex::gpu::unlocked::StandDown::kNoCamera) {
      ++uf_nocam_;
    } else if (active_plan_.status == rex::gpu::unlocked::StandDown::kCut) {
      ++uf_cut_;
    } else {
      ++uf_noprev_;
    }
    StandDownAndFlushPredictionOnUiThread();
    return;
  }
  partners_swap_[swap & 1u] = swap;

  // Anchor predicted slot targets to the guest 60 Hz swap timestamp so slots stay evenly
  // distributed across [S_N, S_{N+1}] without drifting into the next tick by wake + exec CPU time.
  const int64_t slot_anchor_ns =
      (pred_real_swap_ns_ > 0 && pred_real_swap_ns_ <= real_submit_ns &&
       (real_submit_ns - pred_real_swap_ns_) < kTickDurationNs)
          ? pred_real_swap_ns_
          : real_submit_ns;
  pred_schedule_active_ = true;
  pred_extra_count_ = allowed;
  pred_next_slot_ = 0u;
  pred_tick_presented_ = 0u;
  pred_tick_missed_ = 0u;
  pred_tick_busy_skips_ = 0u;
  pred_cur_swap_ = swap;
  pred_real_anchor_ns_ = slot_anchor_ns;
  budget_guard_.NoteSubmittedExtra(allowed);
  rex::gpu::unlocked::SetStoodDown(false);
  ++uf_made_;
  pacer_.Arm(PredictedSlotTargetNs(slot_anchor_ns, 0u, allowed));
}

bool Doa4NativeGraphicsDriver::BeginPresent() {
  if (!device_ || !window_) {
    return false;
  }

  const int32_t want_rate =
      NormalizeUnlockedRateValue(unlocked_rate_requested_.load(std::memory_order_acquire));
  const bool want_present_vsync = present_vsync_requested_.load(std::memory_order_acquire);
  if (want_rate != applied_unlocked_rate_) {
    ApplyUnlockedRateChangeOnUiThread(want_rate, want_present_vsync);
  } else if (want_present_vsync != applied_present_vsync_) {
    ApplyPresentModeOnUiThread(want_present_vsync);
  }
  ApplyPendingRenderExtentOnUiThread();

  const int64_t now_ns = SteadyNowNs();
  present_track_real_fence_ = false;
  present_allow_prediction_ = false;
  real_exec_submit_ns_ = 0;
  HandlePendingRollbackOnUiThread();
  PollGpuFencesNonBlocking(now_ns);

  const SDL_WindowFlags wf = SDL_GetWindowFlags(window_);
  const bool focused = (wf & SDL_WINDOW_INPUT_FOCUS) != 0;
  const bool minimized = (wf & SDL_WINDOW_MINIMIZED) != 0;
  const bool occluded = (wf & SDL_WINDOW_OCCLUDED) != 0;
  const bool now_active = focused && !minimized && !occluded;
  if (ShouldTrimIdlePoolsOnVisibilityChange(was_window_active_, focused, minimized, occluded)) {
    backend_.TrimIdlePools();
  }
  if (!was_window_active_ && now_active) {
    force_present_ = true;
    // Clear any unfocused/background DWM throttle history and stale pre-unfocus capture slots
    // immediately upon regaining focus so foreground >60 FPS resumes cleanly without cooldown
    // hangover or pairing against seconds-old draw constants.
    if (applied_unlocked_rate_ != 60) {
      budget_guard_.Reset();
      for (auto& slot : capture_slots_) {
        slot.Reset();
      }
      partners_[0].clear();
      partners_[1].clear();
      partners_swap_[0] = UINT32_MAX;
      partners_swap_[1] = UINT32_MAX;
      scene_prev_ = rex::gpu::unlocked::kSceneWordDefault;
      if (real_fence_ != nullptr) {
        real_fence_observed_ = true;
      }
      if (pred_fence_ != nullptr) {
        pred_fence_observed_ = true;
      }
    }
  }
  was_window_active_ = now_active;
  const bool cap_pending = capture_pending_.load(std::memory_order_acquire);
  chunk_streaming_enabled_.store(
      env_midframe_chunks_enabled_ &&
          ShouldEnableMidFrameChunkStreaming(applied_unlocked_rate_, !minimized && !occluded,
                                             cap_pending),
      std::memory_order_release);

  bool has_guest_frames = false;
  bool has_leading_chunk = false;
  bool has_orphans = false;
  {
    std::lock_guard<std::mutex> lock(frame_mutex_);
    has_guest_frames = pending_queue_.HasCompletedFrames();
    has_leading_chunk = pending_queue_.HasLeadingPartialChunk();
    has_orphans = pending_queue_.HasPendingOrphanEvictions();
  }

  // Mid-frame streaming submission (#3): when Chunk 0 arrives before VdSwap, record & submit it
  // immediately on a non-swapchain command buffer while the guest finishes Chunk 1, then return
  // false without touching the swapchain (zero half-frame presents, zero FPS double-counting).
  if (has_leading_chunk && !has_guest_frames && !minimized && !occluded &&
      applied_unlocked_rate_ == 60) {
    std::vector<PendingNativeFrame> local_chunks;
    std::vector<EvictResourceCmd> local_orphans;
    {
      std::lock_guard<std::mutex> lock(frame_mutex_);
      pending_queue_.DrainLeadingPartialChunks(local_chunks, local_orphans);
    }
    if (!local_orphans.empty()) {
      backend_.ExecuteEvictionsOnly(local_orphans);
    }
    if (!local_chunks.empty()) {
      in_present_ = true;
      ExecutePartialChunksOnUiThread(local_chunks);
      in_present_ = false;
    }
    return false;
  }

  const bool dirty_present = present_dirty_.exchange(false, std::memory_order_acq_rel);
  const int64_t elapsed_ns =
      has_presented_once_ ? (now_ns - last_present_ns_) : kFocusedIdlePresentIntervalNs;
  const NativePresentAction action = DecideNativePresentAction(NativePresentPolicyInput{
      focused,
      minimized,
      occluded,
      has_guest_frames,
      force_present_ || dirty_present,
      elapsed_ns,
  });

  const bool stand_down_window = ShouldStandDownPredictionForWindowState(
      focused || env_force_scene_on_, minimized, occluded);
  if (stand_down_window) {
    if (pred_schedule_active_ || has_active_bundle_ || !deferred_post_evictions_.empty()) {
      pacer_.Disarm();
      ClearPredictedSchedule(false);
      FlushDeferredPostEvictionsOnUiThread();
      backend_.ClearPredictedPresentOverride();
      ReleaseActiveBundleToPool();
      rex::gpu::unlocked::SetStoodDown(applied_unlocked_rate_ != 60);
    }
  } else if (has_guest_frames) {
    // Latency Invariant #2: real 60 Hz frames always preempt predicted sub-frames.
    if (pred_schedule_active_ || has_active_bundle_ || !deferred_post_evictions_.empty() ||
        applied_unlocked_rate_ != 60) {
      pacer_.Disarm();
      ClearPredictedSchedule(true);
      FlushDeferredPostEvictionsOnUiThread();
      backend_.ClearPredictedPresentOverride();
      ReleaseActiveBundleToPool();
    }
  } else if (cap_pending || has_orphans) {
    if (pred_schedule_active_ || has_active_bundle_ || !deferred_post_evictions_.empty()) {
      pacer_.Disarm();
      ClearPredictedSchedule(false);
      FlushDeferredPostEvictionsOnUiThread();
      backend_.ClearPredictedPresentOverride();
      ReleaseActiveBundleToPool();
    }
  } else if (pred_schedule_active_ && has_active_bundle_ && applied_unlocked_rate_ != 60) {
    if (TryBeginPredictedPresent()) {
      return true;
    }
  }

  if (action == NativePresentAction::kSkip) {
    if (minimized || occluded) {
      ++diag_skip_occluded_;
    }
    if (cap_pending) {
      if (has_guest_frames) {
    const int64_t swap_ns = last_swap_steady_ns_.load(std::memory_order_acquire);
    if (swap_ns > 0 && now_ns >= swap_ns) {
      const uint64_t wake_us = static_cast<uint64_t>((now_ns - swap_ns) / 1000LL);
      diag_wake_us_sum_ += wake_us;
      ++diag_wake_samples_;
      if (wake_us > 5000u) {
        ++diag_wake_gt5ms_;
      }
    }
  }
  in_present_ = true;
      const uint64_t frames_before = backend_.FramesExecuted();
      ExecutePendingFramesOnUiThread();
      const uint64_t frames_after = backend_.FramesExecuted();
      if (frames_after > frames_before) {
        backend_frames_executed_.store(frames_after, std::memory_order_release);
      }
      ServicePendingCaptureOnUiThread();
      in_present_ = false;
    } else if (has_orphans) {
      DrainOrphanEvictionsOnUiThread();
    }
    return false;
  }

  if (has_guest_frames) {
    const int64_t swap_ns = last_swap_steady_ns_.load(std::memory_order_acquire);
    if (swap_ns > 0 && now_ns >= swap_ns) {
      const uint64_t wake_us = static_cast<uint64_t>((now_ns - swap_ns) / 1000LL);
      diag_wake_us_sum_ += wake_us;
      ++diag_wake_samples_;
      if (wake_us > 5000u) {
        ++diag_wake_gt5ms_;
      }
    }
  }
  in_present_ = true;
  const uint64_t frames_before = backend_.FramesExecuted();
  int64_t pre_acquire_work_us = 0;
  bool ran_pending_frames = false;
  bool folded_into_cmd = false;

  if ((has_guest_frames || has_orphans) && shader_format_ == ShaderFormatKind::kSpirv &&
      applied_unlocked_rate_ == 60) {
    // Execute single-frame Vulkan work on `cmd_` before acquiring the swapchain texture so any
    // mid-frame split remains safe before swapchain acquire, and EndPresent()'s submit runs with
    // swapchainRequested == true so VULKAN_Submit triggers performCleanups every frame.
    const auto fold_t0 = std::chrono::steady_clock::now();
    ran_pending_frames = true;
    std::vector<PendingNativeFrame> local_frames;
    std::vector<EvictResourceCmd> local_orphans;
    {
      std::lock_guard<std::mutex> lock(frame_mutex_);
      pending_queue_.DrainAll(local_frames, local_orphans);
    }
    if (!local_orphans.empty()) {
      backend_.ExecuteEvictionsOnly(local_orphans);
    }
    if (ShouldFoldExecuteIntoPresentCmd(shader_format_, local_frames.size()) &&
        !local_frames[0].is_partial_chunk) {
      cmd_ = SDL_AcquireGPUCommandBuffer(device_);
      if (!cmd_) {
        std::lock_guard<std::mutex> lock(frame_mutex_);
        pending_queue_.RestoreUnconsumedFront(std::move(local_frames), {}, {}, {}, {});
        if (!focused) {
          last_present_ns_ = now_ns;
        }
        in_present_ = false;
        return false;
      }
      folded_into_cmd = true;
      PendingNativeFrame& f = local_frames[0];
      backend_.ExecuteFrame(cmd_, f.bundle, f.tex_uploads, f.buf_uploads, f.pre_evictions,
                            f.post_evictions, false, nullptr, false);
      if (f.swap_ordinal != 0u) {
        last_executed_swap_ordinal_ = f.swap_ordinal;
      }
      if (f.guest_wake_ns > 0) {
        last_executed_guest_wake_ns_ = f.guest_wake_ns;
      }
      RecycleBundle(std::move(f.bundle));
      if (!f.tex_uploads.empty() || !f.buf_uploads.empty() || !f.pre_evictions.empty() ||
          !f.post_evictions.empty()) {
        std::lock_guard<std::mutex> lock(frame_mutex_);
        pending_queue_.RestoreUnconsumedFront({}, std::move(f.tex_uploads),
                                              std::move(f.buf_uploads),
                                              std::move(f.pre_evictions),
                                              std::move(f.post_evictions));
      }
      if (!cmd_) {
        folded_into_cmd = false;
      } else if (capture_pending_.load(std::memory_order_acquire)) {
        // Submit before readback so CapturePresentOutput/Readback* reads the frame just executed.
        SDL_SubmitGPUCommandBuffer(cmd_);
        cmd_ = nullptr;
        folded_into_cmd = false;
        ServicePendingCaptureOnUiThread();
      }
    } else if (!local_frames.empty()) {
      ExecuteDrainedFramesOnUiThread(local_frames);
    }
    pre_acquire_work_us = std::chrono::duration_cast<std::chrono::microseconds>(
                              std::chrono::steady_clock::now() - fold_t0)
                              .count();
  }

  if (!cmd_) {
    cmd_ = SDL_AcquireGPUCommandBuffer(device_);
    if (!cmd_) {
      FlushDeferredPostEvictionsOnUiThread();
      ReleaseActiveBundleToPool();
      const uint64_t frames_after = backend_.FramesExecuted();
      if (frames_after > frames_before) {
        backend_frames_executed_.store(frames_after, std::memory_order_release);
      }
      if (!focused) {
        last_present_ns_ = now_ns;
      }
      in_present_ = false;
      return false;
    }
  }

  swapchain_tex_ = nullptr;
  swap_w_ = 0;
  swap_h_ = 0;
  const auto acq_t0 = std::chrono::steady_clock::now();
  const bool ok = (action == NativePresentAction::kPresentBlocking)
                      ? SDL_WaitAndAcquireGPUSwapchainTexture(cmd_, window_, &swapchain_tex_,
                                                              &swap_w_, &swap_h_)
                      : SDL_AcquireGPUSwapchainTexture(cmd_, window_, &swapchain_tex_, &swap_w_,
                                                       &swap_h_);
  const auto acq_t1 = std::chrono::steady_clock::now();
  const uint64_t acq_us = static_cast<uint64_t>(
      std::chrono::duration_cast<std::chrono::microseconds>(acq_t1 - acq_t0).count());
  present_acq_us_ = acq_us;
  present_acq_done_ns_ =
      std::chrono::duration_cast<std::chrono::nanoseconds>(acq_t1.time_since_epoch()).count();
  diag_acquire_us_sum_ += acq_us;
  if (acq_us > 5000u) {
    ++diag_acquire_gt5ms_;
  }
  if (has_guest_frames && last_present_was_predicted_ && acq_us > 2000u) {
    budget_guard_.NoteRealFrameAcquireStall(static_cast<double>(acq_us) * 1e-3);
  }
  // Review Focus #1 guard: always submit an acquired command buffer even when the swapchain
  // texture is unavailable (e.g., minimized, zero-sized, or busy unfocused GPU) so SDL never leaks it.
  if (!IsSwapchainDrawable(ok, swapchain_tex_ != nullptr, swap_w_, swap_h_)) {
    ++diag_acquire_fails_;
    FlushDeferredPostEvictionsOnUiThread();
    ReleaseActiveBundleToPool();
    SDL_SubmitGPUCommandBuffer(cmd_);
    cmd_ = nullptr;
    swapchain_tex_ = nullptr;
    swap_w_ = 0;
    swap_h_ = 0;
    if (cap_pending) {
      if (!ran_pending_frames) {
        ExecutePendingFramesOnUiThread();
      }
      ServicePendingCaptureOnUiThread();
    } else if (has_orphans && !ran_pending_frames) {
      DrainOrphanEvictionsOnUiThread();
    }
    const uint64_t frames_after = backend_.FramesExecuted();
    if (frames_after > frames_before) {
      backend_frames_executed_.store(frames_after, std::memory_order_release);
    }
    if (!focused) {
      last_present_ns_ = now_ns;
    }
    in_present_ = false;
    return false;
  }

  if (focused) {
    ++diag_focused_presents_;
  } else {
    ++diag_unfocused_presents_;
  }
  const auto present_work_t0 = std::chrono::steady_clock::now();

  if ((has_guest_frames || has_orphans) && !ran_pending_frames) {
    // Only acquire a GPU timing fence during active focused fight scenes (zero extra fence
    // overhead in menus, loading screens, or background windows). ReadScene() atomically clears
    // kSceneFalseSeen, so read it once here and pass it via pending_real_scene_word_ to
    // PreparePredictionAfterRealPresent().
    const bool allow_pred = (applied_unlocked_rate_ != 60 && !stand_down_window);
    bool track_real_fence = false;
    pending_real_scene_word_ = rex::gpu::unlocked::kSceneWordDefault;
    has_pending_real_scene_word_ = false;
    if (allow_pred && has_guest_frames) {
      if (env_force_scene_on_) {
        track_real_fence = true;
      } else {
        pending_real_scene_word_ = rex::gpu::unlocked::ReadScene();
        has_pending_real_scene_word_ = true;
        track_real_fence = rex::gpu::unlocked::SceneAllows(pending_real_scene_word_);
      }
    }
    present_allow_prediction_ = allow_pred;
    present_track_real_fence_ = track_real_fence;
    ExecutePendingFramesOnUiThread(allow_pred);
  }
  present_swap_ordinal_ = last_executed_swap_ordinal_;
  present_guest_wake_ns_ = last_executed_guest_wake_ns_;

  // Service any cross-thread CaptureGuestOutput request right after ExecuteFrame and before
  // BlitToSwapchain / RenderOverlays so the newest guest frame is captured with zero overlays.
  // Skip when `cmd_` still holds unsubmitted folded Vulkan work; the next WaitForFrame tick
  // services the pending capture immediately after EndPresent() submits `cmd_`.
  if (!folded_into_cmd) {
    ServicePendingCaptureOnUiThread();
  }
  if (!has_guest_frames) {
    backend_.ClearPredictedPresentOverride();
  }

  const bool letterbox = compat_settings_.present_letterbox.Get();
  const int32_t swap_fmt = static_cast<int32_t>(SDL_GetGPUSwapchainTextureFormat(device_, window_));
  if (!backend_.BlitToSwapchain(cmd_, swapchain_tex_, swap_w_, swap_h_, swap_fmt, letterbox,
                                GetPostEffect(), GetXboxGammaEnabled())) {
    // Phase 0 fallback clear pass before the first native frame executes.
    SDL_GPUColorTargetInfo color_target{};
    color_target.texture = swapchain_tex_;
    color_target.clear_color = SDL_FColor{0.06f, 0.08f, 0.12f, 1.0f};
    color_target.load_op = SDL_GPU_LOADOP_CLEAR;
    color_target.store_op = SDL_GPU_STOREOP_STORE;

    SDL_GPURenderPass* pass = SDL_BeginGPURenderPass(cmd_, &color_target, 1, nullptr);
    if (!pass) {
      if (has_pending_real_scene_word_) {
        if (!rex::gpu::unlocked::SceneGate(pending_real_scene_word_, scene_prev_)) {
          scene_prev_ = rex::gpu::unlocked::kSceneWordDefault;
        }
        pending_real_scene_word_ = rex::gpu::unlocked::kSceneWordDefault;
        has_pending_real_scene_word_ = false;
      }
      FlushDeferredPostEvictionsOnUiThread();
      ReleaseActiveBundleToPool();
      present_track_real_fence_ = false;
      present_allow_prediction_ = false;
      real_exec_submit_ns_ = 0;
      SDL_SubmitGPUCommandBuffer(cmd_);
      cmd_ = nullptr;
      swapchain_tex_ = nullptr;
      swap_w_ = 0;
      swap_h_ = 0;
      in_present_ = false;
      return false;
    }
    // End the clear pass immediately so RenderOverlays can call ImGui_ImplSDLGPU3_PrepareDrawData
    // (which opens a copy pass) outside any active render pass.
    SDL_EndGPURenderPass(pass);
  }

  const uint64_t frames_after = backend_.FramesExecuted();
  const uint64_t executed_delta =
      frames_after >= frames_before ? (frames_after - frames_before) : 0u;
  if (executed_delta > 0u) {
    backend_frames_executed_.store(frames_after, std::memory_order_release);
  }
  const auto present_work_t1 = std::chrono::steady_clock::now();
  const int64_t chunk_work_us = pending_chunk_work_us_;
  pending_chunk_work_us_ = 0;
  const int64_t work_us = chunk_work_us + pre_acquire_work_us +
                          std::chrono::duration_cast<std::chrono::microseconds>(
                              present_work_t1 - present_work_t0)
                              .count();
  const int64_t present_now_ns = std::chrono::duration_cast<std::chrono::nanoseconds>(
                                     present_work_t1.time_since_epoch())
                                     .count();
  if (timing_window_.RecordSample(present_now_ns,
                                  work_us > 0 ? static_cast<uint64_t>(work_us) : 0u,
                                  executed_delta, executed_delta)) {
    std::lock_guard<std::mutex> lock(timing_stats_mutex_);
    timing_snapshot_ = timing_window_.Snapshot();
  }
  has_presented_once_ = true;
  force_present_ = false;
  last_present_ns_ = SteadyNowNs();
  present_is_predicted_ = false;
  present_had_real_frame_ = (has_guest_frames && executed_delta > 0u);
  if (present_had_real_frame_) {
    pred_real_cpu_ms_ = static_cast<double>(work_us > 0 ? work_us : 0) * 1e-3;
    const int64_t swap_ns = last_swap_steady_ns_.load(std::memory_order_acquire);
    pred_real_swap_ns_ = (swap_ns > 0) ? swap_ns : now_ns;
  }
  return true;
}

void Doa4NativeGraphicsDriver::RenderOverlays(ImDrawData& draw_data) {
  if (!cmd_ || !swapchain_tex_ || draw_data.CmdListsCount == 0) {
    return;
  }

  // Use a dedicated driver-owned ImGuiContext so ImGui_ImplSDLGPU3 never attaches to ImGuiHost's
  // context (whose PlatformIO.Textures holds OverlayFrames' sentinel TexID=1 under async overlays,
  // which would otherwise cause SDL_ReleaseGPUTexture((SDL_GPUTexture*)1) on shutdown).
  ImGuiContext* prev_ctx = ImGui::GetCurrentContext();
  if (!imgui_initialized_) {
    const SDL_GPUTextureFormat swap_fmt = SDL_GetGPUSwapchainTextureFormat(device_, window_);
    if (swap_fmt == SDL_GPU_TEXTUREFORMAT_INVALID) {
      return;
    }
    ImGuiContext* ctx = ImGui::CreateContext(nullptr);
    if (!ctx) {
      return;
    }
    ImGui::SetCurrentContext(ctx);
    ImGui_ImplSDLGPU3_InitInfo init_info{};
    init_info.Device = device_;
    init_info.ColorTargetFormat = swap_fmt;
    init_info.MSAASamples = SDL_GPU_SAMPLECOUNT_1;
    if (!ImGui_ImplSDLGPU3_Init(&init_info)) {
      ImGui::DestroyContext(ctx);
      ImGui::SetCurrentContext(prev_ctx);
      return;
    }
    imgui_ctx_ = ctx;
    imgui_initialized_ = true;
    ImGui::SetCurrentContext(prev_ctx);
  }
  if (!imgui_ctx_) {
    return;
  }

  ScopedImGuiContext scope(imgui_ctx_);

  // Lazily creates the sampler and graphics pipeline on first use (no-op once created).
  ImGui_ImplSDLGPU3_NewFrame();

  // Track SDL_GPUTexture* handles created/destroyed via draw_data.Textures (detached from our
  // private context's empty PlatformIO.Textures) so Shutdown() releases every live texture.
  overlay_tex_snapshot_.clear();
  if (draw_data.Textures != nullptr) {
    overlay_tex_snapshot_.reserve(static_cast<size_t>(draw_data.Textures->Size));
    for (ImTextureData* tex : *draw_data.Textures) {
      if (tex && tex->Status == ImTextureStatus_WantDestroy && tex->UnusedFrames == 0) {
        tex->UnusedFrames = 1;
      }
      if (tex && tex->Status == ImTextureStatus_WantUpdates) {
        SDL_GPUTexture* cur_tex =
            reinterpret_cast<SDL_GPUTexture*>(static_cast<uintptr_t>(tex->GetTexID()));
        const auto it = overlay_textures_.find(cur_tex);
        const bool found = (cur_tex != nullptr && it != overlay_textures_.end());
        const int existing_w = found ? it->second.width : 0;
        const int existing_h = found ? it->second.height : 0;
        const int rect_x = static_cast<int>(tex->UpdateRect.x);
        const int rect_y = static_cast<int>(tex->UpdateRect.y);
        const int rect_w = static_cast<int>(tex->UpdateRect.w);
        const int rect_h = static_cast<int>(tex->UpdateRect.h);
        OverlayTexUpdateAction action = DecideOverlayTextureUpdate(
            found, existing_w, existing_h, tex->Width, tex->Height, rect_w, rect_h);
        if (action == OverlayTexUpdateAction::kNone && tex->Width > 0 && tex->Height > 0 &&
            (rect_x + rect_w > tex->Width || rect_y + rect_h > tex->Height)) {
          action = OverlayTexUpdateAction::kFillFullUpdateRect;
        }
        if (action == OverlayTexUpdateAction::kFillFullUpdateRect) {
          tex->UpdateRect = ImTextureRect{
              0, 0, static_cast<unsigned short>(std::min(tex->Width, 65535)),
              static_cast<unsigned short>(std::min(tex->Height, 65535))};
        } else if (action == OverlayTexUpdateAction::kRecreateTexture) {
          if (found) {
            SDL_ReleaseGPUTexture(device_, cur_tex);
            overlay_textures_.erase(it);
          }
          tex->SetTexID(ImTextureID_Invalid);
          tex->SetStatus(ImTextureStatus_WantCreate);
          tex->UpdateRect = ImTextureRect{0, 0, 0, 0};
        }
      }
      overlay_tex_snapshot_.push_back(
          tex ? reinterpret_cast<SDL_GPUTexture*>(static_cast<uintptr_t>(tex->GetTexID()))
              : nullptr);
    }
  }

  ImGui_ImplSDLGPU3_PrepareDrawData(&draw_data, cmd_);

  if (draw_data.Textures != nullptr) {
    const int count = draw_data.Textures->Size;
    for (int i = 0; i < count && static_cast<size_t>(i) < overlay_tex_snapshot_.size(); ++i) {
      ImTextureData* tex = (*draw_data.Textures)[i];
      SDL_GPUTexture* before_tex = overlay_tex_snapshot_[static_cast<size_t>(i)];
      SDL_GPUTexture* after_tex =
          tex ? reinterpret_cast<SDL_GPUTexture*>(static_cast<uintptr_t>(tex->GetTexID()))
              : nullptr;
      if (before_tex != after_tex) {
        if (before_tex != nullptr) {
          overlay_textures_.erase(before_tex);
        }
        if (after_tex != nullptr) {
          overlay_textures_[after_tex] = OverlayTextureInfo{tex->Width, tex->Height};
        }
      } else if (tex && tex->Status == ImTextureStatus_Destroyed && before_tex != nullptr) {
        overlay_textures_.erase(before_tex);
      }
      if (tex && tex->Status == ImTextureStatus_OK) {
        // Clear stale UpdateRect (ImGui resets it in ImFontAtlasUpdateNewFrame on live atlases,
        // while OverlayFrames::Apply never updates or clears it between frames).
        tex->UpdateRect = ImTextureRect{0, 0, 0, 0};
      }
    }
  }

  SDL_GPUColorTargetInfo color_target{};
  color_target.texture = swapchain_tex_;
  color_target.load_op = SDL_GPU_LOADOP_LOAD;
  color_target.store_op = SDL_GPU_STOREOP_STORE;

  SDL_GPURenderPass* pass = SDL_BeginGPURenderPass(cmd_, &color_target, 1, nullptr);
  if (!pass) {
    return;
  }
  ImGui_ImplSDLGPU3_RenderDrawData(&draw_data, cmd_, pass);
  SDL_EndGPURenderPass(pass);
}

void Doa4NativeGraphicsDriver::EndPresent() {
  in_present_ = false;
  if (!cmd_) {
    present_is_predicted_ = false;
    present_had_real_frame_ = false;
    present_track_real_fence_ = false;
    present_allow_prediction_ = false;
    real_exec_submit_ns_ = 0;
    pred_exec_submit_ns_ = 0;
    return;
  }
  auto record_submit_diag = [this](int64_t t0, int64_t t1) {
    const uint64_t submit_us = (t1 > t0) ? static_cast<uint64_t>((t1 - t0) / 1000LL) : 0u;
    diag_submit_us_sum_ += submit_us;
    ++diag_submit_samples_;
    if (submit_us > 5000u) {
      ++diag_submit_gt5ms_;
    }
  };
  if (present_is_predicted_) {
    // Latency Invariant #5: predicted sub-frames never emit LagPresentMark.
    // Acquire pred_fence_ on cmd_ so GPU completion covers both pred_exec_cmd and the 4K
    // BlitToSwapchain/post-process pass, preventing back-to-back predicted submits from piling up
    // behind the prior slot's blit on the command queue.
    DeferOrRetireFence(pred_fence_);
    pred_fence_watch_id_ = 0u;
    pred_fence_observed_ = false;
    const int64_t submit_t0 = SteadyNowNs();
    pred_submit_ns_ =
        (pred_exec_submit_ns_ > 0 && pred_exec_submit_ns_ <= submit_t0) ? pred_exec_submit_ns_
                                                                        : submit_t0;
    pred_exec_submit_ns_ = 0;
    pred_fence_extra_count_ = pred_pending_extra_count_;
    pred_fence_allocated_scratch_ = pred_pending_allocated_scratch_;
    pred_fence_cpu_ms_ = pred_pending_cpu_ms_;
    pred_fence_ = SDL_SubmitGPUCommandBufferAndAcquireFence(cmd_);
    const bool submitted = (pred_fence_ != nullptr);
    const int64_t submit_t1 = SteadyNowNs();
    record_submit_diag(submit_t0, submit_t1);
    if (submitted) {
      // Flush previously retired fences BEFORE retiring pred_fence_ so cmd_'s own fence waits for
      // a subsequent swapchain submit to clean cmd_ before SDL_ReleaseGPUFence.
      FlushRetiredFencesOnUiThread();
    }
    if (pred_fence_ != nullptr) {
      const double submit_cpu_ms =
          (submit_t1 >= submit_t0) ? static_cast<double>(submit_t1 - submit_t0) * 1e-6 : 0.0;
      if (IsGpuFenceComplete(device_, pred_fence_, fence_signaled_polarity_)) {
        const double observed_cpu_ms = pred_fence_allocated_scratch_ ? -1.0 : pred_fence_cpu_ms_;
        const double observed_gpu_ms =
            ShouldObserveImmediateFenceWallMs(submit_cpu_ms)
                ? ((submit_t1 >= pred_submit_ns_)
                       ? static_cast<double>(submit_t1 - pred_submit_ns_) * 1e-6
                       : 0.0)
                : -1.0;
        budget_guard_.ObservePredFrame(observed_cpu_ms, observed_gpu_ms, pred_fence_extra_count_);
        pred_fence_observed_ = true;
        pred_fence_allocated_scratch_ = false;
        RetireCompletedFence(pred_fence_);
      } else {
        pred_fence_watch_id_ = ++next_fence_watch_id_;
        pacer_.WatchFence(NativeSubtickPacer::kWatchPred, device_, fence_signaled_polarity_,
                          pred_fence_, pred_fence_watch_id_);
      }
    }
    cmd_ = nullptr;
    swapchain_tex_ = nullptr;
    swap_w_ = 0;
    swap_h_ = 0;
    present_swap_ordinal_ = 0u;
    present_guest_wake_ns_ = 0;
    present_is_predicted_ = false;
    present_had_real_frame_ = false;
    present_track_real_fence_ = false;
    present_allow_prediction_ = false;
    last_present_was_predicted_ = true;
    present_count_.fetch_add(1, std::memory_order_relaxed);
    rex::gpu::unlocked::AddPresentedCount(1);
    ++pred_tick_presented_;
    ++uf_presented_;
    ++pred_next_slot_;
    if (pred_schedule_active_) {
      if (rollback_epoch_.load(std::memory_order_acquire) != ui_seen_rollback_epoch_) {
        ClearPredictedSchedule(false);
        pacer_.Disarm();
      } else if (pred_next_slot_ < pred_extra_count_) {
        pacer_.Arm(PredictedSlotTargetNs(pred_real_anchor_ns_, pred_next_slot_, pred_extra_count_));
      } else {
        ClearPredictedSchedule(true);
        pacer_.Disarm();
      }
    }
    return;
  }

  const bool run_prepare = (applied_unlocked_rate_ != 60 && present_allow_prediction_ &&
                            present_had_real_frame_ && has_active_bundle_);
  const bool acquire_real_fence = (present_track_real_fence_ && present_had_real_frame_);
  present_track_real_fence_ = false;
  present_allow_prediction_ = false;
  const int64_t submit_t0 = SteadyNowNs();
  if (acquire_real_fence) {
    // Acquire real_fence_ on cmd_ so GPU completion covers both exec_cmd and BlitToSwapchain +
    // ImGui, preventing Slot 0's pred_exec_cmd from piling up behind real cmd_ and inflating
    // pred_gpu_ms with real post-process/capture backlog.
    DeferOrRetireFence(real_fence_);
    real_fence_watch_id_ = 0u;
    real_fence_observed_ = false;
    real_submit_ns_ =
        (real_exec_submit_ns_ > 0 && real_exec_submit_ns_ <= submit_t0) ? real_exec_submit_ns_
                                                                        : submit_t0;
  }
  real_exec_submit_ns_ = 0;

  bool submitted = false;
  if (lag_marks_enabled_.load(std::memory_order_relaxed)) {
    rex::pace_stats::LagPresentMark mark{};
    mark.swap_index = present_swap_ordinal_;
    mark.flags = EncodeNativeLagPresentFlags(active_present_mode_);
    mark.qpc_before = static_cast<rex::i64>(rex::Clock::GetHostTickCount());
    if (acquire_real_fence) {
      real_fence_ = SDL_SubmitGPUCommandBufferAndAcquireFence(cmd_);
      submitted = (real_fence_ != nullptr);
    } else {
      submitted = SDL_SubmitGPUCommandBuffer(cmd_);
    }
    mark.qpc_after = static_cast<rex::i64>(rex::Clock::GetHostTickCount());
    std::lock_guard<std::mutex> lock(lag_marks_mutex_);
    lag_marks_.Push(mark);
  } else if (acquire_real_fence) {
    real_fence_ = SDL_SubmitGPUCommandBufferAndAcquireFence(cmd_);
    submitted = (real_fence_ != nullptr);
  } else {
    submitted = SDL_SubmitGPUCommandBuffer(cmd_);
  }
  const int64_t submit_t1 = SteadyNowNs();
  record_submit_diag(submit_t0, submit_t1);
  if (submitted && active_present_mode_ == NativePresentMode::kVsync &&
      applied_unlocked_rate_ == 60 && present_had_real_frame_) {
    const int64_t wake_ns = present_guest_wake_ns_;
    const int64_t acq_wait_ns = static_cast<int64_t>(present_acq_us_) * 1000LL;
    const int64_t raw_elapsed_ns = (wake_ns > 0 && submit_t0 >= wake_ns) ? (submit_t0 - wake_ns) : 0;
    // Discard anomalous samples where acquire wait exceeds elapsed time since this frame's wake.
    const int64_t work_ns =
        (raw_elapsed_ns > acq_wait_ns) ? (raw_elapsed_ns - acq_wait_ns) : 0;
    if (work_ns > 0) {
      last_frame_work_ns_.store(work_ns, std::memory_order_release);
    }
    int64_t dwm_vblank_ns = 0;
    int64_t dwm_period_ns = 0;
    if (QueryDwmVblankSteadyNs(submit_t1, dwm_vblank_ns, dwm_period_ns)) {
      last_vblank_anchor_ns_.store(dwm_vblank_ns, std::memory_order_release);
      if (dwm_period_ns > 0) {
        refresh_period_ns_.store(dwm_period_ns, std::memory_order_release);
      }
    } else {
      const int64_t submit_wait_ns = (submit_t1 > submit_t0) ? (submit_t1 - submit_t0) : 0;
      if (acq_wait_ns >= 1000000LL && acq_wait_ns >= submit_wait_ns && present_acq_done_ns_ > 0) {
        last_vblank_anchor_ns_.store(present_acq_done_ns_, std::memory_order_release);
      } else if (submit_wait_ns >= 1000000LL) {
        last_vblank_anchor_ns_.store(submit_t1, std::memory_order_release);
      }
    }
    if (frame_delay_active_last_.load(std::memory_order_acquire)) {
      const int64_t active_delay_ns = last_applied_delay_ns_.load(std::memory_order_acquire);
      const int64_t period_ns = refresh_period_ns_.load(std::memory_order_acquire);
      const int64_t total_ns = (wake_ns > 0 && submit_t1 >= wake_ns) ? (submit_t1 - wake_ns) : 0;
      const int64_t budget_ns = std::max<int64_t>(0, period_ns - active_delay_ns);
      if (active_delay_ns > 0 &&
          ((work_ns > 0 && work_ns + 1000000LL > budget_ns) ||
           (total_ns > period_ns + 1500000LL))) {
        frame_delay_overrun_.store(true, std::memory_order_release);
      }
    }
  }
  if (submitted) {
    // Flush previously retired fences BEFORE retiring real_fence_ so cmd_'s own fence waits for a
    // subsequent swapchain submit to clean cmd_ before SDL_ReleaseGPUFence.
    FlushRetiredFencesOnUiThread();
  }
  if (acquire_real_fence && real_fence_ != nullptr) {
    const double submit_cpu_ms =
        (submit_t1 >= submit_t0) ? static_cast<double>(submit_t1 - submit_t0) * 1e-6 : 0.0;
    if (IsGpuFenceComplete(device_, real_fence_, fence_signaled_polarity_)) {
      if (ShouldObserveImmediateFenceWallMs(submit_cpu_ms)) {
        const double wall_ms = (submit_t1 >= real_submit_ns_)
                                   ? static_cast<double>(submit_t1 - real_submit_ns_) * 1e-6
                                   : 0.0;
        budget_guard_.ObserveRealFrame(pred_real_cpu_ms_, wall_ms);
      }
      real_fence_observed_ = true;
      RetireCompletedFence(real_fence_);
    } else {
      real_fence_watch_id_ = ++next_fence_watch_id_;
      pacer_.WatchFence(NativeSubtickPacer::kWatchReal, device_, fence_signaled_polarity_,
                        real_fence_, real_fence_watch_id_);
    }
  }
  const int64_t real_present_submit_ns = run_prepare ? submit_t1 : 0;
  cmd_ = nullptr;
  swapchain_tex_ = nullptr;
  swap_w_ = 0;
  swap_h_ = 0;
  present_swap_ordinal_ = 0u;
  present_guest_wake_ns_ = 0;
  present_is_predicted_ = false;
  present_had_real_frame_ = false;
  last_present_was_predicted_ = false;
  present_count_.fetch_add(1, std::memory_order_relaxed);

  // Latency Invariant #3: prediction preparation runs strictly after real-frame GPU submission.
  if (run_prepare &&
      rollback_epoch_.load(std::memory_order_acquire) == ui_seen_rollback_epoch_) {
    PreparePredictionAfterRealPresent(real_present_submit_ns);
  } else if (has_pending_real_scene_word_) {
    if (!rex::gpu::unlocked::SceneGate(pending_real_scene_word_, scene_prev_)) {
      scene_prev_ = rex::gpu::unlocked::kSceneWordDefault;
    }
    pending_real_scene_word_ = rex::gpu::unlocked::kSceneWordDefault;
    has_pending_real_scene_word_ = false;
  }
}

uint32_t Doa4NativeGraphicsDriver::RecordGuestSwap() noexcept {
  swap_count_.fetch_add(1, std::memory_order_acq_rel);
  rex::u32 next_ord = last_swap_ordinal_.load(std::memory_order_relaxed) + 1u;
  if (next_ord == 0u) {
    next_ord = 1u;
  }
  last_swap_qpc_.store(static_cast<rex::i64>(rex::Clock::GetHostTickCount()),
                       std::memory_order_relaxed);
  last_swap_steady_ns_.store(SteadyNowNs(), std::memory_order_release);
  last_swap_ordinal_.store(next_ord, std::memory_order_release);
  return next_ord;
}

void Doa4NativeGraphicsDriver::OnGuestSwap(bool gpu_discard_active, bool swap_already_recorded) {
  const bool discard = gpu_discard_active || gpu_discard_active_.load(std::memory_order_acquire);
  if (discard) {
    gpu_discard_frames_.fetch_add(1, std::memory_order_relaxed);
  }
  if (ShouldSignalNativeFrame(discard, false)) {
    if (!swap_already_recorded) {
      (void)RecordGuestSwap();
    }
    frame_ready_.store(true, std::memory_order_release);
    WakeUiLoop();
  }
  if (ShouldPaceGuestSwap(discard, false)) {
    const int64_t pace_now_ns = SteadyNowNs();
    const int64_t ext_phase_ns =
        pending_swap_phase_adjust_ns_.exchange(0, std::memory_order_acq_rel);
    if (ext_phase_ns != 0) {
      swap_pacer_.AdjustPhaseNs(ext_phase_ns);
    }
    int64_t sleep_ns =
        swap_pacer_.NextSleepNs(pace_now_ns, vblank_rate_x100_.load(std::memory_order_acquire));
    const bool online_active =
        doa4::np::Active() || doa4::rpo::live::InRoom() || doa4::rpo::rollback::Active();
    const bool vsync_on = vsync_active_for_delay_.load(std::memory_order_acquire);
    const float disp_hz =
        static_cast<float>(display_hz_x100_.load(std::memory_order_acquire)) * 0.01f;
    const int32_t delay_setting = frame_delay_ms_.load(std::memory_order_acquire);
    const bool delay_enabled = ShouldEnableNativeFrameDelay(
        vsync_on ? NativePresentMode::kVsync : NativePresentMode::kImmediate,
        unlocked_rate_requested_.load(std::memory_order_acquire), disp_hz, online_active, discard,
        delay_setting);
    if (delay_enabled) {
      const bool overrun = frame_delay_overrun_.exchange(false, std::memory_order_acq_rel);
      const int64_t delta_ns = frame_delay_ctrl_.ComputePhaseAdjustNs(
          NativeFrameDelayController::StepInput{
              /*enabled=*/true,
              /*setting_ms=*/delay_setting,
              /*now_ns=*/pace_now_ns,
              /*base_sleep_ns=*/sleep_ns,
              /*vblank_anchor_ns=*/last_vblank_anchor_ns_.load(std::memory_order_acquire),
              /*refresh_period_ns=*/refresh_period_ns_.load(std::memory_order_acquire),
              /*last_work_ns=*/last_frame_work_ns_.load(std::memory_order_acquire),
              /*had_overrun=*/overrun,
          });
      if (delta_ns != 0) {
        swap_pacer_.AdjustPhaseNs(delta_ns);
        sleep_ns = std::max<int64_t>(0, sleep_ns + delta_ns);
      }
      const int64_t cur_delay_ns = frame_delay_ctrl_.LastDelayNs();
      last_applied_delay_ns_.store(cur_delay_ns, std::memory_order_release);
      frame_delay_active_last_.store(cur_delay_ns > 0, std::memory_order_release);
      if (cur_delay_ns > 0) {
        diag_frame_delay_frames_.fetch_add(1u, std::memory_order_relaxed);
        diag_frame_delay_us_sum_.fetch_add(static_cast<uint64_t>(cur_delay_ns / 1000LL),
                                           std::memory_order_relaxed);
      }
    } else if (frame_delay_active_last_.exchange(false, std::memory_order_acq_rel)) {
      frame_delay_ctrl_.Reset();
      last_applied_delay_ns_.store(0, std::memory_order_release);
      frame_delay_overrun_.store(false, std::memory_order_release);
    }
    if (sleep_ns > 0) {
      DOA4_RB_WAIT(4);
      rex::platform::SleepFor(std::chrono::nanoseconds(sleep_ns));
    }
    last_guest_wake_ns_.store(SteadyNowNs(), std::memory_order_release);
  }
}

rex::IPhysicalMemory* Doa4NativeGraphicsDriver::PhysicalMemory() const noexcept {
  return physical_memory_.load(std::memory_order_acquire);
}

void Doa4NativeGraphicsDriver::WatchPhysicalRange(uint32_t phys_addr,
                                                  uint32_t length,
                                                  bool allow_soft_watch) {
  if (length == 0u || phys_addr >= PhysicalDirtyPageTracker::kPhysicalMemorySize) {
    return;
  }
  const uint32_t clamped_len =
      std::min<uint32_t>(length, PhysicalDirtyPageTracker::kPhysicalMemorySize - phys_addr);
  if (clamped_len == 0u) {
    return;
  }
  if (write_watch_.load(std::memory_order_acquire) == nullptr) {
    return;
  }
  // Serialize MarkWatchedRange + WatchPhysicalWrites[Soft] across callers so a second caller never
  // observes already-watched=true before the OS write watch is actually armed. Lock order is
  // strictly watch_range_mutex_ -> SDK watch_mutex_ (OnPhysicalWrite never takes this mutex).
  // A concurrent sibling-page unwatch between MarkWatchedRange and WatchPhysicalWrites can only
  // fail safe (setting dirty_pages_ and re-arming PAGE_READONLY conservatively).
  std::lock_guard<std::mutex> watch_lock(watch_range_mutex_);
  rex::IPhysicalWriteWatch* w = write_watch_.load(std::memory_order_acquire);
  if (w == nullptr) {
    return;
  }
  const bool use_soft = soft_watch_enabled_ && allow_soft_watch;
  const bool newly_watched = write_tracker_.MarkWatchedRange(phys_addr, clamped_len);
  const bool promote_soft_to_hard =
      !newly_watched && !use_soft && soft_watch_enabled_ &&
      write_tracker_.HasSoftWatchedRange(phys_addr, clamped_len);
  if (!newly_watched && !promote_soft_to_hard) {
    return;
  }
  watch_arms_.fetch_add(1u, std::memory_order_relaxed);
  const rex::PhysicalRange range{phys_addr, clamped_len};
  if (use_soft) {
    soft_ranges_scratch_.clear();
    w->WatchPhysicalWritesSoft(std::span<const rex::PhysicalRange>(&range, 1u),
                               soft_ranges_scratch_);
    if (!soft_ranges_scratch_.empty()) {
      {
        rex::ScopeGuard sdk_lock = w->LockWriteWatches();
        for (const rex::PhysicalRange& sr : soft_ranges_scratch_) {
          write_tracker_.NoteSoftWatchedRange(sr.address, sr.length);
        }
      }
      soft_watch_hits_.fetch_add(static_cast<uint64_t>(soft_ranges_scratch_.size()),
                                 std::memory_order_relaxed);
    }
  } else {
    w->WatchPhysicalWrites(range);
    if (soft_watch_enabled_) {
      rex::ScopeGuard sdk_lock = w->LockWriteWatches();
      write_tracker_.ForgetSoftWatchedRange(phys_addr, clamped_len);
    }
  }
}

void Doa4NativeGraphicsDriver::EndSoftWatchFrame(bool advance_age) {
  if (!soft_watch_enabled_) {
    return;
  }
  std::lock_guard<std::mutex> watch_lock(watch_range_mutex_);
  rex::IPhysicalWriteWatch* w = write_watch_.load(std::memory_order_acquire);
  if (w == nullptr) {
    return;
  }
  {
    rex::ScopeGuard sdk_lock = w->LockWriteWatches();
    write_tracker_.EndSoftWatchFrame(hard_promote_scratch_, advance_age);
  }
  if (!hard_promote_scratch_.empty()) {
    hard_promote_ranges_scratch_.clear();
    hard_promote_ranges_scratch_.reserve(hard_promote_scratch_.size());
    for (const auto& [addr, len] : hard_promote_scratch_) {
      hard_promote_ranges_scratch_.push_back(rex::PhysicalRange{addr, len});
    }
    watch_arms_.fetch_add(static_cast<uint64_t>(hard_promote_ranges_scratch_.size()),
                          std::memory_order_relaxed);
    w->WatchPhysicalWrites(std::span<const rex::PhysicalRange>(hard_promote_ranges_scratch_));
  }
}

void Doa4NativeGraphicsDriver::RegisterGuestShader(uint32_t handle, ParsedGuestShader shader) {
  backend_.RegisterGuestShader(handle, std::move(shader));
}

void Doa4NativeGraphicsDriver::EvictGuestShader(uint32_t handle) {
  backend_.EvictGuestShader(handle);
}

uint64_t Doa4NativeGraphicsDriver::EvictedFeedbackGen() const noexcept {
  return backend_.EvictedFeedbackGen();
}

bool Doa4NativeGraphicsDriver::DrainEvictedFeedback(uint64_t& io_last_gen,
                                                    std::vector<uint64_t>& out_tex_keys,
                                                    std::vector<uint64_t>& out_vb_keys,
                                                    std::vector<uint64_t>& out_ib_keys) {
  return backend_.DrainEvictedFeedback(io_last_gen, out_tex_keys, out_vb_keys, out_ib_keys);
}

NativeFrameBundle Doa4NativeGraphicsDriver::AcquireRecycledBundle() {
  std::lock_guard<std::mutex> lock(bundle_pool_mutex_);
  return bundle_pool_.Acquire();
}

void Doa4NativeGraphicsDriver::RecycleBundle(NativeFrameBundle&& bundle) {
  std::lock_guard<std::mutex> lock(bundle_pool_mutex_);
  bundle_pool_.Recycle(std::move(bundle));
}

bool Doa4NativeGraphicsDriver::CanStreamMidFrameChunk() {
  if (!chunk_streaming_enabled_.load(std::memory_order_acquire) || !HasSurface() ||
      gpu_discard_active_.load(std::memory_order_acquire)) {
    return false;
  }
  std::lock_guard<std::mutex> lock(frame_mutex_);
  return pending_queue_.CanEnqueuePartialChunk();
}

bool Doa4NativeGraphicsDriver::SubmitNativeChunk(NativeFrameBundle&& bundle,
                                                 std::vector<TextureUploadCmd>&& tex_uploads,
                                                 std::vector<BufferUploadCmd>&& buf_uploads,
                                                 std::vector<EvictResourceCmd>&& pre_evictions) {
  if (!HasSurface() || gpu_discard_active_.load(std::memory_order_acquire)) {
    RecycleBundle(std::move(bundle));
    return false;
  }
  {
    // CanStreamMidFrameChunk() already verified the queue was empty before capture split the
    // bundle; enqueue unconditionally here so a rare UI restore race never drops half a frame.
    std::lock_guard<std::mutex> lock(frame_mutex_);
    pending_queue_.Enqueue(std::move(bundle), std::move(tex_uploads), std::move(buf_uploads),
                           std::move(pre_evictions), /*is_discard=*/false, /*swap_ordinal=*/0u,
                           /*is_partial_chunk=*/true);
  }
  WakeUiLoop();
  return true;
}

void Doa4NativeGraphicsDriver::SetFrameDelayMs(int32_t ms) noexcept {
  frame_delay_ms_.store(NormalizeNativeFrameDelayMs(ms), std::memory_order_release);
}

int32_t Doa4NativeGraphicsDriver::GetFrameDelayMs() const noexcept {
  return frame_delay_ms_.load(std::memory_order_acquire);
}

void Doa4NativeGraphicsDriver::AdjustSwapPacerPhaseNs(int64_t delta_ns) noexcept {
  if (delta_ns != 0) {
    pending_swap_phase_adjust_ns_.fetch_add(delta_ns, std::memory_order_acq_rel);
  }
}

bool Doa4NativeGraphicsDriver::SubmitNativeFrame(NativeFrameBundle&& bundle,
                                                 std::vector<TextureUploadCmd>&& tex_uploads,
                                                 std::vector<BufferUploadCmd>&& buf_uploads,
                                                 std::vector<EvictResourceCmd>&& evictions,
                                                 bool gpu_discard_active) {
  const bool discard = gpu_discard_active || gpu_discard_active_.load(std::memory_order_acquire);
  if (discard) {
    rollback_epoch_.fetch_add(1u, std::memory_order_acq_rel);
    pacer_.Disarm();
  }
  uint32_t swap_ordinal = 0u;
  const bool signal = ShouldSignalNativeFrame(discard, false);
  if (signal) {
    // Stamp swap_ordinal and QPC strictly before enqueueing so the UI thread never drains or
    // presents a frame with an unassigned ordinal or a present timestamp earlier than t_guest_swap.
    swap_ordinal = RecordGuestSwap();
  }
  const int64_t frame_wake_ns = last_guest_wake_ns_.load(std::memory_order_acquire);
  if (ShouldEnqueueNativeFrame(HasSurface(), discard, !evictions.empty())) {
    // Preserve one-shot & read-before-resolve RT-producing frames in FIFO order while compacting
    // redundant frames with coalesced uploads and deduplicated evictions.
    std::lock_guard<std::mutex> lock(frame_mutex_);
    pending_queue_.Enqueue(std::move(bundle), std::move(tex_uploads), std::move(buf_uploads),
                           std::move(evictions), discard, swap_ordinal,
                           /*is_partial_chunk=*/false, frame_wake_ns);
    if (discard) {
      RecycleBundle(std::move(bundle));
    }
  } else {
    RecycleBundle(std::move(bundle));
  }
  OnGuestSwap(discard, signal);
  return !discard;
}

bool Doa4NativeGraphicsDriver::SubmitNativeFrame(NativeFrameCommands&& frame,
                                                 std::vector<TextureUploadCmd>&& uploads,
                                                 bool gpu_discard_active) {
  NativeFrameBundle bundle{};
  bundle.cmds = std::move(frame);
  std::vector<BufferUploadCmd> empty_buf_uploads;
  std::vector<EvictResourceCmd> empty_evictions;
  return SubmitNativeFrame(std::move(bundle), std::move(uploads), std::move(empty_buf_uploads),
                           std::move(empty_evictions), gpu_discard_active);
}

void Doa4NativeGraphicsDriver::BindOrRefreshAnisoOverride() {
  if (!aniso_watch_bound_ && settings_registry_ != nullptr) {
    auto aniso_res = settings_registry_->Find("gpu.anisotropic_override");
    if (aniso_res && *aniso_res != nullptr && (*aniso_res)->GetType() == rex::SettingType::kI32) {
      auto* aniso_setting = static_cast<rex::Setting<rex::i32>*>(*aniso_res);
      aniso_watch_ = aniso_setting->Bind([this](const rex::i32& val) {
        backend_.SetAnisoOverride(std::clamp<int32_t>(val, -1, 5));
      });
      aniso_watch_bound_ = true;
      return;
    }
  }
  if (!aniso_watch_bound_) {
    const std::string raw = rex::cvar::GetFlagByName("anisotropic_override");
    if (!raw.empty()) {
      backend_.SetAnisoOverride(
          std::clamp<int32_t>(rex::cvar::Query<int32_t>("anisotropic_override"), -1, 5));
    } else {
      backend_.SetAnisoOverride(-1);
    }
  }
}

void Doa4NativeGraphicsDriver::BindOrRefreshPresentVsync() {
  if (!present_vsync_watch_bound_ && settings_registry_ != nullptr) {
    auto res = settings_registry_->Find("gpu.present_vsync");
    if (res && *res != nullptr && (*res)->GetType() == rex::SettingType::kBool) {
      auto* setting = static_cast<rex::Setting<bool>*>(*res);
      present_vsync_watch_ = setting->Bind([this](const bool& val) {
        present_vsync_requested_.store(val, std::memory_order_release);
        present_dirty_.store(true, std::memory_order_release);
        WakeUiLoop();
      });
      present_vsync_watch_bound_ = true;
      return;
    }
  }
  if (!present_vsync_watch_bound_) {
    const std::string raw = rex::cvar::GetFlagByName("present_vsync");
    const bool val = !raw.empty() ? rex::cvar::Query<bool>("present_vsync") : false;
    present_vsync_requested_.store(val, std::memory_order_release);
  }
}

void Doa4NativeGraphicsDriver::BindOrRefreshVblankRate() {
  if (!vblank_rate_watch_bound_ && settings_registry_ != nullptr) {
    auto res = settings_registry_->Find("gpu.vblank_rate");
    if (res && *res != nullptr && (*res)->GetType() == rex::SettingType::kF64) {
      auto* setting = static_cast<rex::Setting<rex::f64>*>(*res);
      vblank_rate_watch_ = setting->Bind([this](const rex::f64& val) {
        vblank_rate_x100_.store(FramePacer60Hz::NormalizeRateX100(val), std::memory_order_release);
      });
      vblank_rate_watch_bound_ = true;
      return;
    }
  }
  if (!vblank_rate_watch_bound_) {
    const double val = rex::cvar::Query<double>("vblank_rate");
    vblank_rate_x100_.store(FramePacer60Hz::NormalizeRateX100(val), std::memory_order_release);
  }
}

void Doa4NativeGraphicsDriver::RefreshDisplayHzOnUiThread() noexcept {
  if (!window_) {
    display_hz_ = 60.0f;
    return;
  }
  const SDL_DisplayID display_id = SDL_GetDisplayForWindow(window_);
  if (display_id == 0) {
    display_hz_ = 60.0f;
    return;
  }
  const SDL_DisplayMode* mode = SDL_GetCurrentDisplayMode(display_id);
  if (mode != nullptr && std::isfinite(mode->refresh_rate) && mode->refresh_rate > 0.0f) {
    display_hz_ = mode->refresh_rate;
  } else {
    display_hz_ = 60.0f;
  }
}

void Doa4NativeGraphicsDriver::ApplyPresentModeOnUiThread(bool present_vsync) {
  if (!device_ || !window_) {
    applied_present_vsync_ = present_vsync;
    display_hz_ = 60.0f;
    return;
  }
  NativePresentModeSupport support{};
  support.immediate =
      SDL_WindowSupportsGPUPresentMode(device_, window_, SDL_GPU_PRESENTMODE_IMMEDIATE);
  support.mailbox =
      SDL_WindowSupportsGPUPresentMode(device_, window_, SDL_GPU_PRESENTMODE_MAILBOX);
  const NativePresentMode target = ChooseNativePresentModeForRate(
      present_vsync, applied_unlocked_rate_ != 60, support, present_mode_override_);

  NativePresentMode applied = NativePresentMode::kVsync;
  if (SDL_SetGPUSwapchainParameters(device_, window_, SDL_GPU_SWAPCHAINCOMPOSITION_SDR,
                                    ToSdlPresentMode(target))) {
    applied = target;
  } else if (target == NativePresentMode::kImmediate && support.mailbox &&
             SDL_SetGPUSwapchainParameters(device_, window_, SDL_GPU_SWAPCHAINCOMPOSITION_SDR,
                                           SDL_GPU_PRESENTMODE_MAILBOX)) {
    applied = NativePresentMode::kMailbox;
  } else {
    (void)SDL_SetGPUSwapchainParameters(device_, window_, SDL_GPU_SWAPCHAINCOMPOSITION_SDR,
                                        SDL_GPU_PRESENTMODE_VSYNC);
    applied = NativePresentMode::kVsync;
  }
  RefreshDisplayHzOnUiThread();
  const uint32_t want_fif = ChooseNativeFramesInFlight(applied, applied_unlocked_rate_);
  if (want_fif != allowed_frames_in_flight_) {
    DrainAndReleaseAllFencesOnUiThread(/*gpu_already_idle=*/false);
    if (SDL_SetGPUAllowedFramesInFlight(device_, want_fif)) {
      allowed_frames_in_flight_ = want_fif;
    }
  }
  const bool changed = (applied != active_present_mode_) || (present_vsync != applied_present_vsync_);
  active_present_mode_ = applied;
  applied_present_vsync_ = present_vsync;
  vsync_active_for_delay_.store(active_present_mode_ == NativePresentMode::kVsync,
                                std::memory_order_release);
  display_hz_x100_.store(static_cast<int32_t>(std::lround(display_hz_ * 100.0f)),
                         std::memory_order_release);
  refresh_period_ns_.store(
      (std::isfinite(display_hz_) && display_hz_ >= 24.0f)
          ? static_cast<int64_t>(std::llround(1e9 / static_cast<double>(display_hz_)))
          : NativeFrameDelayController::kDefaultPeriodNs,
      std::memory_order_release);
  if (logged_backend_ && changed) {
    REXLOG_INFO(
        "[doa4][NATIVE] present_mode updated: present_mode={} present_vsync={} display_hz={:.1f} "
        "frames_in_flight={}",
        PresentModeName(active_present_mode_), applied_present_vsync_ ? "true" : "false",
        display_hz_, allowed_frames_in_flight_);
  }
}

void Doa4NativeGraphicsDriver::WakeUiLoop() noexcept {
  if (!ui_wakeup_active_.load(std::memory_order_acquire)) {
    return;
  }
  const uint32_t event_type = ui_wakeup_event_.load(std::memory_order_acquire);
  if (!ShouldPostUiWakeupEvent(event_type)) {
    return;
  }
  SDL_Event ev{};
  ev.type = event_type;
  (void)SDL_PushEvent(&ev);
}

void Doa4NativeGraphicsDriver::ReleaseSurfaceResources() {
  has_surface_.store(false, std::memory_order_release);
  chunk_streaming_enabled_.store(false, std::memory_order_release);
  vsync_active_for_delay_.store(false, std::memory_order_release);
  ui_wakeup_active_.store(false, std::memory_order_release);
  pacer_.Stop();
  rex::gpu::unlocked::SetStoodDown(true);
  {
    std::lock_guard<std::mutex> lock(capture_mutex_);
    capture_shutdown_ = true;
    capture_device_ready_ = false;
    ui_thread_id_ = std::thread::id{};
    active_capture_.reset();
    capture_pending_.store(false, std::memory_order_release);
  }
  capture_cv_.notify_all();
  in_present_ = false;

  if (cmd_) {
    SDL_SubmitGPUCommandBuffer(cmd_);
    cmd_ = nullptr;
    swapchain_tex_ = nullptr;
    swap_w_ = 0;
    swap_h_ = 0;
  }

  const uint64_t tex_failed_cap =
      detached_tex_failed_cap_.exchange(0u, std::memory_order_relaxed) +
      CaptureGetTexFailedCount();
  CaptureTelemetry cap_tel{};
  {
    std::lock_guard<std::mutex> lock(capture_telemetry_mutex_);
    cap_tel = detached_capture_telemetry_;
    detached_capture_telemetry_ = {};
  }
  cap_tel.Accumulate(CaptureGetTelemetry());
  const uint64_t watch_arms = watch_arms_.exchange(0u, std::memory_order_relaxed);
  const uint64_t soft_hits = soft_watch_hits_.exchange(0u, std::memory_order_relaxed);
  const uint64_t write_faults = write_faults_.exchange(0u, std::memory_order_relaxed);
  const uint64_t write_faults_total = write_faults_total_.exchange(0u, std::memory_order_relaxed);
  if (device_) {
    SDL_WaitForGPUIdle(device_);
    DrainAndReleaseAllFencesOnUiThread(/*gpu_already_idle=*/true);
    FlushDeferredPostEvictionsOnUiThread();
    const Doa4NativeBackend::Stats stats = backend_.GetStats();
    REXLOG_INFO(
        "[doa4][NATIVE] unlocked: rate={} mode={} display_hz={:.1f} fight_ticks={} made={} "
        "presented={} late={} late_real={} busy_skip={} acq_skip={} cut={} nocam={} noprev={} "
        "vsync_sd={} rb_cancels={} skips={} stall_bumps={} late_bumps={} rb_bumps={} cap={} "
        "real_ms={:.2f} pred_gpu_ms={:.2f} pred_cpu_ms={:.2f} prot_off={} prot_alias={} "
        "pred_exec={}",
        applied_unlocked_rate_, PresentModeName(active_present_mode_), display_hz_, uf_fight_ticks_,
        uf_made_, uf_presented_, uf_late_, uf_late_real_submit_, uf_busy_skip_, uf_acq_skip_,
        uf_cut_, uf_nocam_, uf_noprev_, uf_vsync_sd_, uf_rb_cancels_, budget_guard_.skips(),
        budget_guard_.stall_bumps(), budget_guard_.late_bumps(), budget_guard_.rollback_bumps(),
        budget_guard_.max_extra_cap(), budget_guard_.real_est_ms(), budget_guard_.pred_est_ms(),
        budget_guard_.pred_cpu_est_ms(), uf_prot_offscreen_max_, uf_prot_alias_max_,
        stats.pred_frames_executed);
    REXLOG_INFO(
        "[doa4][NATIVE] shutdown stats: frames={} draws={} yuv_draws={} draws_3d={} textures={} "
        "textures_unique={} tex_failed_cap={} tex_failed_gpu={} resolves={} depth_resolves={} "
        "rt_aliases={} offscreen_rts={} pipelines={} shaders_compiled={} shaders_cached={} "
        "shaders_failed={} vbs_cached={} ibs_cached={} evictions={}",
        stats.frames_executed, stats.draws_executed, stats.yuv_draws_executed,
        stats.draws_3d_executed, stats.textures_uploaded, stats.textures_unique, tex_failed_cap,
        stats.textures_failed, stats.resolves_executed, stats.depth_resolves_executed,
        stats.rt_aliases, stats.offscreen_rts, stats.pipeline_count, stats.shaders_tier2_compiled,
        stats.shaders_tier2_cached, stats.shaders_tier2_failed, stats.vbs_cached, stats.ibs_cached,
        stats.evictions_executed);
    const double exec_cpu_ms = ComputeNativeExecCpuMs(
        stats.exec_cpu_us_total, stats.blit_cpu_us_total, stats.exec_frames_timed);
    const double untile_ms = static_cast<double>(cap_tel.untile_us_total) * 1e-3;
    const double avg_const_kb =
        ComputeNativeAvgKbPerFrame(cap_tel.const_pool_bytes_total, cap_tel.capture_frames);
    const double avg_inline_vb_kb =
        ComputeNativeAvgKbPerFrame(cap_tel.inline_vb_bytes_total, cap_tel.capture_frames);
    const double avg_pushed_const_kb =
        ComputeNativeAvgKbPerFrame(stats.pushed_const_bytes, stats.frames_executed);
    const double avg_uncompacted_const_kb =
        ComputeNativeAvgKbPerFrame(stats.uncompacted_const_bytes, stats.frames_executed);
    const double exec_max_ms = static_cast<double>(stats.exec_max_us) * 1e-3;
    const double sc_tr_ms = static_cast<double>(stats.shader_cache.translate_us) * 1e-3;
    const double sc_cmp_ms = static_cast<double>(stats.shader_cache.compile_us) * 1e-3;
    const double sc_disk_ms = static_cast<double>(stats.shader_cache.disk_read_us) * 1e-3;
    const double pre_ms = static_cast<double>(stats.precompile_us) * 1e-3;
    const double create_sh_ms = static_cast<double>(stats.create_shader_us) * 1e-3;
    const double create_pso_ms = static_cast<double>(stats.create_pso_us) * 1e-3;
    const double upload_ms = static_cast<double>(stats.upload_us_total) * 1e-3;
    const double max_upload_ms = static_cast<double>(stats.max_frame_upload_us) * 1e-3;
    const double pso_pre_ms = static_cast<double>(stats.pso_pre_us_total) * 1e-3;
    const double max_pso_pre_ms = static_cast<double>(stats.max_frame_pso_pre_us) * 1e-3;
    const double wf_upload_ms = static_cast<double>(stats.worst_frame_upload_us) * 1e-3;
    const double wf_pso_pre_ms = static_cast<double>(stats.worst_frame_pso_pre_us) * 1e-3;
    const double wf_pre_ms = static_cast<double>(stats.worst_frame_precompile_us) * 1e-3;
    const double wf_sh_ms = static_cast<double>(stats.worst_frame_shader_us) * 1e-3;
    const double wf_pso_ms = static_cast<double>(stats.worst_frame_pso_us) * 1e-3;
    const double cap_max_untile_ms = static_cast<double>(cap_tel.max_frame_untile_us) * 1e-3;
    const double cap_max_drain_ms = static_cast<double>(cap_tel.max_frame_drain_us) * 1e-3;
    const double avg_wake_ms =
        diag_wake_samples_ > 0u
            ? (static_cast<double>(diag_wake_us_sum_) / static_cast<double>(diag_wake_samples_)) *
                  1e-3
            : 0.0;
    const uint64_t total_acq_calls =
        diag_focused_presents_ + diag_unfocused_presents_ + diag_acquire_fails_;
    const double avg_acq_ms =
        total_acq_calls > 0u
            ? (static_cast<double>(diag_acquire_us_sum_) / static_cast<double>(total_acq_calls)) *
                  1e-3
            : 0.0;
    const double avg_submit_ms =
        diag_submit_samples_ > 0u
            ? (static_cast<double>(diag_submit_us_sum_) /
               static_cast<double>(diag_submit_samples_)) *
                  1e-3
            : 0.0;
    const uint64_t fd_frames = diag_frame_delay_frames_.exchange(0u, std::memory_order_relaxed);
    const uint64_t fd_us_sum = diag_frame_delay_us_sum_.exchange(0u, std::memory_order_relaxed);
    const double avg_fd_ms =
        fd_frames > 0u ? (static_cast<double>(fd_us_sum) / static_cast<double>(fd_frames)) * 1e-3
                       : 0.0;
    REXLOG_INFO(
        "[doa4][NATIVE] present diag: focused={} unfocused={} skip_occl={} acq_fail={} "
        "wake_ms={:.3f}(gt5={}/{}) acq_ms={:.3f}(gt5={}) submit_ms={:.3f}(gt5={}) "
        "midframe_chunks={} frame_delay_ms={:.2f}(n={}) fif={}",
        diag_focused_presents_, diag_unfocused_presents_, diag_skip_occluded_, diag_acquire_fails_,
        avg_wake_ms, diag_wake_gt5ms_, diag_wake_samples_, avg_acq_ms, diag_acquire_gt5ms_,
        avg_submit_ms, diag_submit_gt5ms_, diag_midframe_chunks_exec_, avg_fd_ms, fd_frames,
        allowed_frames_in_flight_);
    REXLOG_INFO(
        "[doa4][NATIVE] shutdown diag: exec_cpu_ms={:.3f} max_ms={:.2f} gt16={} "
        "pool_hits=tex:{}/rt:{} untile_ms={:.1f} watch_arms={} "
        "soft_hits={} write_faults={}/{} evict_kind=tex:{}/vb:{}/ib:{}/rt:{}/sh:{} "
        "destroy_evict=vb:{}/ib:{}/tex:{}/rt:{} dirty=vb_big:{}(max={}B)/ib:{}/tex:{} "
        "stream_vb=hits:{}/prom:{}/dem:{} midmut={}(max={}B) avg_kb=const:{:.1f}/inline_vb:{:.1f} "
        "pushed_const_kb={:.1f}/pre_compact_kb={:.1f} tier1_3d_hits={} "
        "page_cache=hit:{}/miss:{}/unc:{} epoch={} "
        "shader_timing_ms=tr:{:.1f}/cmp:{:.1f}/disk:{:.1f}/hit:{}/miss:{} "
        "backend_timing_ms=pre:{:.1f}/sh:{:.1f}/pso:{:.1f}(n={}) "
        "upload_ms={:.1f}(max={:.2f}) pso_pre_ms={:.1f}(max={:.2f}) "
        "pso_prewarm=built:{}/hit:{} pso_par=batches:{}/n:{} "
        "worst_frame_ms=upload:{:.2f}/pre:{:.2f}/pso_pre:{:.2f}/sh:{:.2f}/pso:{:.2f} "
        "cap_max_ms=untile:{:.2f}(gt8={})/drain:{:.2f} max_tex_frame={}",
        exec_cpu_ms, exec_max_ms, stats.exec_spikes_gt16ms, stats.tex_pool_hits, stats.rt_pool_hits,
        untile_ms, watch_arms, soft_hits, write_faults, write_faults_total,
        stats.evictions_tex, stats.evictions_vb, stats.evictions_ib, stats.evictions_rt,
        stats.evictions_shader, cap_tel.destroy_vb_evicts, cap_tel.destroy_ib_evicts,
        cap_tel.destroy_tex_evicts, cap_tel.destroy_rt_evicts, cap_tel.dirty_vb_over_cap_count,
        cap_tel.max_dirty_vb_bytes, cap_tel.dirty_ib_count, cap_tel.dirty_tex_count,
        cap_tel.stream_vb_hits, cap_tel.stream_vb_promotions, cap_tel.stream_vb_demotions,
        cap_tel.stream_vb_midframe_mutations, cap_tel.max_stream_vb_midframe_mut_bytes,
        avg_const_kb, avg_inline_vb_kb, avg_pushed_const_kb, avg_uncompacted_const_kb,
        stats.tier1_3d_hits, cap_tel.page_cache_hits, cap_tel.page_cache_misses,
        cap_tel.page_cache_uncacheable, CaptureProtectEpoch(),
        sc_tr_ms, sc_cmp_ms, sc_disk_ms, stats.shader_cache.cache_hits,
        stats.shader_cache.cache_misses, pre_ms, create_sh_ms, create_pso_ms, stats.psos_created,
        upload_ms, max_upload_ms, pso_pre_ms, max_pso_pre_ms, stats.prewarmed_psos_built,
        stats.prewarmed_pso_hits, stats.parallel_pso_batches, stats.parallel_psos_created,
        wf_upload_ms, wf_pre_ms, wf_pso_pre_ms, wf_sh_ms, wf_pso_ms, cap_max_untile_ms,
        cap_tel.untile_spikes_gt8ms, cap_max_drain_ms, cap_tel.max_frame_tex_uploads);
    backend_.Shutdown();
    for (const auto& [tex, info] : overlay_textures_) {
      (void)info;
      SDL_ReleaseGPUTexture(device_, tex);
    }
  } else {
    DrainAndReleaseAllFencesOnUiThread(/*gpu_already_idle=*/true);
    deferred_post_evictions_.clear();
    backend_.Shutdown();
  }
  ResetUnlockedStateOnUiThread();
  CaptureReset();
  backend_frames_executed_.store(0u, std::memory_order_release);
  timing_window_.Reset();
  {
    std::lock_guard<std::mutex> lock(timing_stats_mutex_);
    timing_snapshot_ = {};
  }
  {
    std::lock_guard<std::mutex> lock(frame_mutex_);
    pending_queue_.Clear();
  }
  {
    std::lock_guard<std::mutex> lock(bundle_pool_mutex_);
    bundle_pool_.Clear();
  }
  diag_midframe_chunks_exec_ = 0u;
  pending_chunk_work_us_ = 0;
  has_presented_once_ = false;
  was_window_active_ = false;
  force_present_ = true;
  last_present_ns_ = 0;
  last_executed_swap_ordinal_ = 0u;
  present_swap_ordinal_ = 0u;
  last_executed_guest_wake_ns_ = 0;
  present_guest_wake_ns_ = 0;
  diag_focused_presents_ = 0u;
  diag_unfocused_presents_ = 0u;
  diag_skip_occluded_ = 0u;
  diag_acquire_fails_ = 0u;
  diag_wake_us_sum_ = 0u;
  diag_wake_samples_ = 0u;
  diag_wake_gt5ms_ = 0u;
  diag_acquire_us_sum_ = 0u;
  diag_acquire_gt5ms_ = 0u;
  diag_submit_us_sum_ = 0u;
  diag_submit_samples_ = 0u;
  diag_submit_gt5ms_ = 0u;
  last_swap_steady_ns_.store(0, std::memory_order_relaxed);
  overlay_textures_.clear();
  overlay_tex_snapshot_.clear();

  // Review Focus #2 guard: shut down ImGui_ImplSDLGPU3 and destroy our dedicated ImGuiContext.
  // Because imgui_ctx_ owns an empty PlatformIO.Textures, ImGui_ImplSDLGPU3_DestroyDeviceObjects()
  // never touches ImGuiHost's sentinel TexID=1 or double-releases overlay_textures_.
  if (ShouldShutdownImGuiBackend(imgui_initialized_, imgui_ctx_ != nullptr)) {
    ImGuiContext* prev_ctx = ImGui::GetCurrentContext();
    ImGuiContext* ctx = imgui_ctx_;
    imgui_initialized_ = false;
    imgui_ctx_ = nullptr;
    ImGui::SetCurrentContext(ctx);
    ImGui_ImplSDLGPU3_Shutdown();
    ImGui::DestroyContext(ctx);
    ImGui::SetCurrentContext(prev_ctx == ctx ? nullptr : prev_ctx);
  } else if (imgui_ctx_ != nullptr) {
    ImGuiContext* prev_ctx = ImGui::GetCurrentContext();
    ImGuiContext* ctx = imgui_ctx_;
    imgui_ctx_ = nullptr;
    ImGui::DestroyContext(ctx);
    ImGui::SetCurrentContext(prev_ctx == ctx ? nullptr : prev_ctx);
  }

  if (device_ && window_) {
    SDL_ReleaseWindowFromGPUDevice(device_, window_);
  }
  window_ = nullptr;

  if (device_) {
    SDL_DestroyGPUDevice(device_);
    device_ = nullptr;
  }
  shader_format_ = ShaderFormatKind::kDxbc;

  surface_w_ = 0;
  surface_h_ = 0;
  logged_backend_ = false;
}

void Doa4NativeGraphicsDriver::Shutdown() {
  DetachTitle();
  Doa4NativeGraphicsDriver* expected = this;
  g_active_driver.compare_exchange_strong(expected, nullptr, std::memory_order_acq_rel);
  aniso_watch_ = rex::ScopeGuard{};
  aniso_watch_bound_ = false;
  present_vsync_watch_ = rex::ScopeGuard{};
  present_vsync_watch_bound_ = false;
  vblank_rate_watch_ = rex::ScopeGuard{};
  vblank_rate_watch_bound_ = false;
  vblank_rate_x100_.store(FramePacer60Hz::kDefaultRateX100, std::memory_order_release);
  pending_swap_phase_adjust_ns_.store(0, std::memory_order_release);
  post_effect_watch_ = rex::ScopeGuard{};
  ReleaseSurfaceResources();
  if (settings_registry_ != nullptr) {
    settings_registry_->Unregister(backend_compat_settings_);
    settings_registry_->Unregister(compat_settings_);
    settings_registry_ = nullptr;
  }
}

void Doa4NativeGraphicsDriver::SetUnlockedFrameRate(int32_t rate) {
  const int32_t normalized = NormalizeUnlockedRateValue(rate);
  unlocked_rate_requested_.store(normalized, std::memory_order_release);
  rex::gpu::unlocked::SetActiveRate(normalized);
  present_dirty_.store(true, std::memory_order_release);
  WakeUiLoop();
}

int32_t Doa4NativeGraphicsDriver::GetUnlockedFrameRate() const noexcept {
  return unlocked_rate_requested_.load(std::memory_order_acquire);
}

void Doa4NativeGraphicsDriver::SetPostEffect(NativePostEffect effect) noexcept {
  post_effect_.store(static_cast<uint8_t>(effect), std::memory_order_relaxed);
  present_dirty_.store(true, std::memory_order_release);
  WakeUiLoop();
}

NativePostEffect Doa4NativeGraphicsDriver::GetPostEffect() const noexcept {
  return static_cast<NativePostEffect>(post_effect_.load(std::memory_order_relaxed));
}

void Doa4NativeGraphicsDriver::SetXboxGammaEnabled(bool enabled) noexcept {
  const bool prev = xbox_gamma_enabled_.exchange(enabled, std::memory_order_relaxed);
  if (prev != enabled) {
    present_dirty_.store(true, std::memory_order_release);
    WakeUiLoop();
  }
}

bool Doa4NativeGraphicsDriver::GetXboxGammaEnabled() const noexcept {
  return xbox_gamma_enabled_.load(std::memory_order_relaxed);
}

void Doa4NativeGraphicsDriver::SetRenderAspect(NativeAspect aspect) noexcept {
  const uint8_t raw = static_cast<uint8_t>(aspect);
  const uint8_t prev = requested_aspect_.exchange(raw, std::memory_order_acq_rel);
  if (prev != raw) {
    present_dirty_.store(true, std::memory_order_release);
    WakeUiLoop();
  }
}

NativeAspect Doa4NativeGraphicsDriver::GetRenderAspect() const noexcept {
  return static_cast<NativeAspect>(requested_aspect_.load(std::memory_order_acquire));
}

void Doa4NativeGraphicsDriver::ApplyPendingRenderExtentOnUiThread() {
  const NativeAspect want_aspect =
      static_cast<NativeAspect>(requested_aspect_.load(std::memory_order_acquire));
  if (!aspect_resize_.NeedsResize(want_aspect) || !device_) {
    return;
  }
  const RenderExtent extent = ComputeNativeRenderExtent(
      rex::cvar::Query<int32_t>("resolution_scale"),
      rex::cvar::Query<int32_t>("doa4_native_scale_pct"), want_aspect);
  if (extent.width == backend_.RenderWidth() && extent.height == backend_.RenderHeight()) {
    (void)aspect_resize_.RecordAttempt(want_aspect, true);
    return;
  }
  StandDownAndFlushPredictionOnUiThread();
  DrainAndReleaseAllFencesOnUiThread(false);
  const bool ok = backend_.ResizeRenderExtent(extent.width, extent.height);
  const NativeAspectResizeOutcome outcome = aspect_resize_.RecordAttempt(want_aspect, ok);
  const char* aspect_name = (want_aspect == NativeAspect::k32x9)
                                ? "32:9"
                                : ((want_aspect == NativeAspect::k21x9) ? "21:9" : "16:9");
  if (outcome.accepted) {
    force_present_ = true;
    REXLOG_INFO("[doa4][NATIVE] render extent updated to {}x{} (aspect={})", extent.width,
                extent.height, aspect_name);
  } else if (outcome.gave_up) {
    REXLOG_ERROR(
        "[doa4][NATIVE] render extent resize to {}x{} (aspect={}) failed {} times; keeping {}x{}",
        extent.width, extent.height, aspect_name, outcome.attempts, backend_.RenderWidth(),
        backend_.RenderHeight());
  } else {
    REXLOG_WARN(
        "[doa4][NATIVE] render extent resize to {}x{} (aspect={}) failed (attempt {}/{}); will retry",
        extent.width, extent.height, aspect_name, outcome.attempts, kMaxAspectResizeRetries);
  }
}

void Doa4NativeGraphicsDriver::UpdateXboxGammaRamp(const uint8_t* ramp_be, size_t byte_len) {
  if (backend_.UpdateXboxGammaRamp(ramp_be, byte_len) &&
      xbox_gamma_enabled_.load(std::memory_order_relaxed)) {
    present_dirty_.store(true, std::memory_order_release);
    WakeUiLoop();
  }
}

rex::u64 Doa4NativeGraphicsDriver::GetSwapCount() const {
  return swap_count_.load(std::memory_order_acquire);
}

rex::u32 Doa4NativeGraphicsDriver::GetLastGuestSwap(rex::i64* qpc_out) const {
  const rex::u32 ord = last_swap_ordinal_.load(std::memory_order_acquire);
  if (qpc_out) {
    *qpc_out = last_swap_qpc_.load(std::memory_order_relaxed);
  }
  return ord;
}

void Doa4NativeGraphicsDriver::SetLagMarksEnabled(bool enabled) noexcept {
  lag_marks_enabled_.store(enabled, std::memory_order_release);
  if (!enabled) {
    std::lock_guard<std::mutex> lock(lag_marks_mutex_);
    lag_marks_.Clear();
  }
}

bool Doa4NativeGraphicsDriver::IsLagMarksEnabled() const noexcept {
  return lag_marks_enabled_.load(std::memory_order_acquire);
}

uint32_t Doa4NativeGraphicsDriver::DrainLagMarks(rex::pace_stats::LagPresentMark* out,
                                                 uint32_t max_count) {
  std::lock_guard<std::mutex> lock(lag_marks_mutex_);
  return lag_marks_.Drain(out, max_count);
}

uint64_t Doa4NativeGraphicsDriver::LagMarksDropped() const noexcept {
  std::lock_guard<std::mutex> lock(lag_marks_mutex_);
  return lag_marks_.Dropped();
}

rex::savestate::GpuDrain Doa4NativeGraphicsDriver::DrainGpu(rex::u32 timeout_ms) {
  (void)timeout_ms;
  // doa4_native captures and deep-copies all guest textures, buffers, shaders, and draw state
  // synchronously on the guest thread before OnGuestSwap(). Neither the UI thread nor SDL_GPU
  // reads or writes guest RAM, and calling SDL_WaitForGPUIdle off the UI thread ignores
  // timeout_ms and races SDL3 Metal's submittedCommandBuffers. Bumping rollback_epoch_ and
  // disarming the sub-tick pacer cancels any pending predicted passes safely without touching
  // SDL_GPU from the guest thread.
  rollback_epoch_.fetch_add(1u, std::memory_order_acq_rel);
  pacer_.Disarm();
  if (!has_surface_.load(std::memory_order_acquire)) {
    return rex::savestate::GpuDrain::kNoGpu;
  }
  return rex::savestate::GpuDrain::kIdle;
}

void Doa4NativeGraphicsDriver::BeginGpuDiscard() {
  gpu_discard_active_.store(true, std::memory_order_release);
  rollback_epoch_.fetch_add(1u, std::memory_order_acq_rel);
  pacer_.Disarm();
}

void Doa4NativeGraphicsDriver::EndGpuDiscard() {
  gpu_discard_active_.store(false, std::memory_order_release);
  EndSoftWatchFrame(false);
}

void Doa4NativeGraphicsDriver::ResetGpuDiscard() {
  gpu_discard_active_.store(false, std::memory_order_release);
  gpu_discard_frames_.store(0, std::memory_order_relaxed);
  gpu_discard_draws_.store(0, std::memory_order_relaxed);
  gpu_discard_waits_.store(0, std::memory_order_relaxed);
}

bool Doa4NativeGraphicsDriver::IsGpuDiscardActive() const noexcept {
  return gpu_discard_active_.load(std::memory_order_acquire);
}

rex::savestate::GpuDiscardStats Doa4NativeGraphicsDriver::GetGpuDiscardStats() const {
  return rex::savestate::GpuDiscardStats{
      gpu_discard_frames_.load(std::memory_order_relaxed),
      gpu_discard_draws_.load(std::memory_order_relaxed),
      gpu_discard_waits_.load(std::memory_order_relaxed),
  };
}

bool Doa4NativeGraphicsDriver::DispatchCaptureRequest(const std::shared_ptr<PendingCapture>& req) {
  if (!req) {
    return false;
  }
  bool is_ui_thread = false;
  bool ready = false;
  {
    std::lock_guard<std::mutex> lock(capture_mutex_);
    is_ui_thread =
        (ui_thread_id_ != std::thread::id{} && std::this_thread::get_id() == ui_thread_id_);
    ready = capture_device_ready_ && !capture_shutdown_;
  }
  if (!ready) {
    return false;
  }

  if (is_ui_thread) {
    // Only accessed on the UI thread; reject re-entrant calls inside BeginPresent..EndPresent.
    if (in_present_ || !device_) {
      return false;
    }
    switch (req->kind) {
      case PendingCapture::Kind::kPresentOutput:
        req->ok = backend_.CapturePresentOutput(req->width, req->height, req->data, GetPostEffect(),
                                                GetXboxGammaEnabled());
        break;
      case PendingCapture::Kind::kRtAliasRgba8:
        req->ok =
            backend_.ReadbackRtAliasRgba8(req->tex_addr, req->target_w, req->target_h, req->data);
        req->width = req->target_w;
        req->height = req->target_h;
        break;
      case PendingCapture::Kind::kRtAliasR32FBatch:
        req->ok = backend_.ReadbackRtAliasR32FBatch(req->batch_tex_addrs, req->floats);
        break;
      case PendingCapture::Kind::kDepthSampleR32F:
        req->ok =
            backend_.ReadbackDepthSampleR32F(req->tex_addr, req->sample_u, req->sample_v, req->depth);
        break;
    }
    req->done = true;
    return req->ok;
  }

  DOA4_RB_WAIT(4);
  std::lock_guard<std::mutex> caller_lock(capture_caller_mutex_);
  {
    std::lock_guard<std::mutex> lock(capture_mutex_);
    if (capture_shutdown_ || !capture_device_ready_) {
      return false;
    }
    active_capture_ = req;
    capture_pending_.store(true, std::memory_order_release);
  }
  WakeUiLoop();
  {
    std::unique_lock<std::mutex> lock(capture_mutex_);
    capture_cv_.wait_for(lock, std::chrono::milliseconds(2000),
                         [&]() { return req->done || capture_shutdown_; });
    if (!req->done) {
      if (active_capture_ == req) {
        active_capture_.reset();
        capture_pending_.store(false, std::memory_order_release);
      }
      return false;
    }
  }
  return req->ok;
}

bool Doa4NativeGraphicsDriver::CaptureGuestOutput(rex::gpu::CapturedFrame& out) {
  auto req = std::make_shared<PendingCapture>();
  req->kind = PendingCapture::Kind::kPresentOutput;
  if (!DispatchCaptureRequest(req)) {
    return false;
  }
  if (req->width == 0u || req->height == 0u ||
      req->data.size() !=
          static_cast<size_t>(req->width) * static_cast<size_t>(req->height) * 4u) {
    return false;
  }
  out.width = req->width;
  out.height = req->height;
  out.stride = static_cast<size_t>(req->width) * 4u;
  out.data = std::move(req->data);
  return true;
}

bool Doa4NativeGraphicsDriver::ReadbackRtAliasToRgba8(uint32_t tex_addr,
                                                      uint32_t target_w,
                                                      uint32_t target_h,
                                                      std::vector<uint8_t>& out_rgba8) {
  if (tex_addr == 0u || target_w == 0u || target_h == 0u || IsGpuDiscardActive()) {
    return false;
  }
  auto req = std::make_shared<PendingCapture>();
  req->kind = PendingCapture::Kind::kRtAliasRgba8;
  req->tex_addr = tex_addr;
  req->target_w = target_w;
  req->target_h = target_h;
  if (!DispatchCaptureRequest(req)) {
    return false;
  }
  const uint64_t expected_bytes =
      static_cast<uint64_t>(target_w) * static_cast<uint64_t>(target_h) * 4ull;
  if (req->data.size() != expected_bytes) {
    return false;
  }
  out_rgba8 = std::move(req->data);
  return true;
}

bool Doa4NativeGraphicsDriver::ReadbackRtAliasR32FBatch(std::span<const uint32_t> tex_addrs,
                                                        std::vector<float>& out_values) {
  if (tex_addrs.empty() || IsGpuDiscardActive()) {
    return false;
  }
  auto req = std::make_shared<PendingCapture>();
  req->kind = PendingCapture::Kind::kRtAliasR32FBatch;
  req->batch_tex_addrs.assign(tex_addrs.begin(), tex_addrs.end());
  if (!DispatchCaptureRequest(req)) {
    return false;
  }
  if (req->floats.size() != tex_addrs.size()) {
    return false;
  }
  out_values = std::move(req->floats);
  return true;
}

bool Doa4NativeGraphicsDriver::ReadbackDepthSampleR32F(uint32_t depth_tex_addr,
                                                       float u,
                                                       float v,
                                                       float& out_depth) {
  if (depth_tex_addr == 0u || IsGpuDiscardActive()) {
    return false;
  }
  auto req = std::make_shared<PendingCapture>();
  req->kind = PendingCapture::Kind::kDepthSampleR32F;
  req->tex_addr = depth_tex_addr;
  req->sample_u = u;
  req->sample_v = v;
  if (!DispatchCaptureRequest(req)) {
    return false;
  }
  out_depth = req->depth;
  return true;
}

bool Doa4NativeGraphicsDriver::GetGpuTimingStats(rex::pace_stats::GpuTimingStats* out) const {
  if (!out) {
    return false;
  }
  NativeTimingWindowSnapshot snap{};
  {
    std::lock_guard<std::mutex> lock(timing_stats_mutex_);
    snap = timing_snapshot_;
  }
  rex::pace_stats::GpuTimingStats stats{};
  stats.gpu_thread_cpu_ms = snap.gpu_thread_cpu_ms;
  stats.window_seconds = snap.window_seconds;
  stats.window_frames = snap.window_frames;
  stats.window_submissions = snap.window_submissions;
  stats.command_submissions = backend_frames_executed_.load(std::memory_order_acquire);
  stats.guest_swap_count = swap_count_.load(std::memory_order_acquire);
  stats.host_present_count = present_count_.load(std::memory_order_acquire);
  stats.gpu_timestamps_valid = false;
  *out = stats;
  return true;
}

std::string Doa4NativeGraphicsDriver::ActiveAdapterName() const {
  std::lock_guard<std::mutex> lock(active_adapter_mutex_);
  return active_adapter_name_;
}

std::string Doa4NativeGraphicsDriver::ActiveDriverName() const {
  std::lock_guard<std::mutex> lock(active_adapter_mutex_);
  return active_driver_name_;
}

std::string Doa4NativeGraphicsDriver::ActiveBackendName() const {
  std::lock_guard<std::mutex> lock(active_adapter_mutex_);
  return active_backend_name_;
}

std::unique_ptr<rex::IDriver> CreateDoa4NativeDriver() {
  return std::make_unique<Doa4NativeGraphicsDriver>();
}

Doa4NativeGraphicsDriver* ActiveNativeDriver() noexcept {
  return g_active_driver.load(std::memory_order_acquire);
}

void AdjustActiveSwapPacerPhaseNs(int64_t delta_ns) noexcept {
  if (Doa4NativeGraphicsDriver* drv = ActiveNativeDriver(); drv != nullptr) {
    drv->AdjustSwapPacerPhaseNs(delta_ns);
  }
}

}  // namespace doa4::native_render
