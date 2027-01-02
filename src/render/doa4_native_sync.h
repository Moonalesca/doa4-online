// Pure guest D3D9 sync policy, 60 Hz frame pacer, and VBlank gating helpers.
// Standalone C++23 header with zero SDL or SDK dependencies; POSIX-testable.
#pragma once

#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <string_view>

namespace doa4::native_render {

// Verified DOA4 Xbox 360 D3dDevice & D3dGpuFenceBlock byte offsets (re/ Round 34).
inline constexpr uint32_t kDevCmdPtrOffset = 0x0000u;              // D3dDevice::cmdPtr
inline constexpr uint32_t kDevFenceBlockOffset = 0x2890u;          // D3dDevice::fenceBlock
inline constexpr uint32_t kDevCurrentFenceOffset = 0x289Cu;        // D3dDevice::currentFence
inline constexpr uint32_t kDevCommandFlagsOffset = 0x28C1u;        // D3dDevice::commandFlags
inline constexpr uint8_t kDevCommandFlagSkipReplayBit = 0x04u;     // commandFlags bit 2
inline constexpr uint32_t kDevRingWrapCountOffset = 0x36B4u;       // D3dDevice::ringWrapCount
inline constexpr uint32_t kFenceCompletedFenceOffset = 0x00u;      // D3dGpuFenceBlock::completedFence
inline constexpr uint32_t kFenceCompletedSegmentPosOffset = 0x04u; // D3dGpuFenceBlock::completedSegmentPos

// gfx_SwapWorkerThreadLoop call site LR to gfx_SubmitVdSwap (keepalive swap).
inline constexpr uint32_t kKeepAliveSubmitSwapLr = 0x8275BDACu;

// Match XenosGraphicsDriverBase::AttachTitle host-thread creation order and count
// ("GPU Commands" followed by "GPU VSync"): each StartHostThread call reserves one kernel
// object handle (+4) and one 256 KB guest stack, keeping mixed doa4_native <-> Xenos
// (d3d12/vulkan) netplay sessions aligned with zero handle or heap drift.
inline constexpr uint32_t kCompatHostThreadCount = 2u;
inline constexpr std::string_view kCompatHostThreadNames[kCompatHostThreadCount] = {
    "Native Commands",
    "Native VSync",
};

// Combines the low 2 bits of ringWrapCount with the 4-byte-aligned cmdPtr so
// gfx_WaitFenceReached observes segment wrap modulo 4 across the 40 MB secondary ring.
constexpr uint32_t ComputeCompletedSegmentPos(uint32_t ring_wrap_count,
                                              uint32_t cmd_ptr) noexcept {
  return (ring_wrap_count & 3u) | (cmd_ptr & ~3u);
}

// Returns true when the guest swap originated from the keepalive worker call site.
constexpr bool IsKeepAliveSwapLr(uint32_t lr) noexcept {
  return lr == kKeepAliveSubmitSwapLr;
}

// Returns true when OnGuestSwap should pace to 60 Hz (disabled during rollback GPU
// discard or keepalive swaps).
constexpr bool ShouldPaceGuestSwap(bool gpu_discard_active,
                                   bool is_keepalive_swap) noexcept {
  return !gpu_discard_active && !is_keepalive_swap;
}

// Returns true when OnGuestSwap should signal frame_ready_ to the native renderer.
constexpr bool ShouldSignalNativeFrame(bool gpu_discard_active,
                                       bool is_keepalive_swap) noexcept {
  return !gpu_discard_active && !is_keepalive_swap;
}

// Returns true when SubmitNativeFrame should enqueue frame work or evictions onto the UI
// pending queue. Headless runs (no surface) never call BeginPresent/ExecutePendingFrames, so
// skipping enqueue prevents unbounded pending_queue_ growth while still pacing/signaling swaps.
constexpr bool ShouldEnqueueNativeFrame(bool has_surface,
                                        bool discard,
                                        bool has_evictions) noexcept {
  return has_surface && (!discard || has_evictions);
}

// Returns true iff an SDL custom event type returned by SDL_RegisterEvents(1) is valid to post
// as a UI loop wakeup (in [SDL_EVENT_USER (0x8000), UINT32_MAX - 1], rejecting 0 and (Uint32)-1).
constexpr bool ShouldPostUiWakeupEvent(uint32_t event_type) noexcept {
  return event_type >= 0x8000u && event_type != 0xFFFFFFFFu;
}

// Submits a native guest swap (when active and not a keepalive call site) before notifying
// SnapshotWatcher::OnSwap so SwapCount() already includes swap n when WaitAndCapture(n) runs.
template <typename SubmitFn, typename WatchFn>
constexpr void DispatchGuestSwapWithWatcher(bool native_driver_active,
                                            uint32_t lr,
                                            SubmitFn&& submit_native,
                                            WatchFn&& notify_watcher) {
  if (native_driver_active && !IsKeepAliveSwapLr(lr)) {
    submit_native();
  }
  notify_watcher();
}

// Returns true when the VBlank ticker should raise the guest VBlank interrupt.
constexpr bool ShouldRaiseNativeVblank(bool has_interrupts,
                                       bool stop_requested) noexcept {
  return has_interrupts && !stop_requested;
}

// Action to take before ImGui_ImplSDLGPU3_PrepareDrawData processes a WantUpdates texture.
enum class OverlayTexUpdateAction : uint8_t {
  kNone = 0,
  kFillFullUpdateRect,
  kRecreateTexture,
};

// Decides how to repair an ImTextureStatus_WantUpdates request (handles OverlayFrames::Apply
// leaving UpdateRect empty or stale/oversized on dynamic atlas updates and dimension changes).
constexpr OverlayTexUpdateAction DecideOverlayTextureUpdate(
    bool has_existing_tex,
    int existing_w,
    int existing_h,
    int new_w,
    int new_h,
    int update_rect_w,
    int update_rect_h) noexcept {
  if (new_w <= 0 || new_h <= 0) {
    return OverlayTexUpdateAction::kNone;
  }
  if (!has_existing_tex || existing_w != new_w || existing_h != new_h) {
    return OverlayTexUpdateAction::kRecreateTexture;
  }
  if (update_rect_w <= 0 || update_rect_h <= 0 ||
      update_rect_w > new_w || update_rect_h > new_h) {
    return OverlayTexUpdateAction::kFillFullUpdateRect;
  }
  return OverlayTexUpdateAction::kNone;
}

// Drift-free guest frame pacer (60 Hz default, dynamically adjustable in 0.01 Hz steps for
// rollback catch-up) with stall re-anchoring and backwards clock-jump guard.
class FramePacer60Hz {
 public:
  static constexpr int64_t kNsPerSecond = 1000000000LL;
  static constexpr int64_t kTargetHz = 60LL;
  static constexpr int64_t kRateScale = 100LL;
  static constexpr int64_t kDefaultRateX100 = kTargetHz * kRateScale;  // 60.00 Hz
  static constexpr int64_t kMinRateX100 = 100LL;                       // 1.00 Hz
  static constexpr int64_t kMaxRateX100 = 100000LL;                    // 1000.00 Hz
  static constexpr int64_t kMaxCatchupFrames = 2LL;

  static constexpr int64_t NormalizeRateX100(double target_hz) noexcept {
    if (!(target_hz > 0.0) || !(target_hz <= 10000.0)) {
      return kDefaultRateX100;
    }
    const double clamped = std::clamp(target_hz, 1.0, 1000.0);
    return std::clamp<int64_t>(static_cast<int64_t>(clamped * 100.0 + 0.5), kMinRateX100,
                               kMaxRateX100);
  }

  void Reset() noexcept {
    anchored_ = false;
    anchor_ns_ = 0;
    last_target_ns_ = 0;
    frame_index_ = 0;
    rate_x100_ = kDefaultRateX100;
    last_now_ns_ = 0;
  }

  int64_t NextSleepNs(int64_t now_ns, int64_t rate_x100 = kDefaultRateX100) noexcept {
    const int64_t eff_rate =
        (rate_x100 >= kMinRateX100 && rate_x100 <= kMaxRateX100) ? rate_x100 : kDefaultRateX100;
    if (!anchored_ || now_ns < last_now_ns_) {
      anchored_ = true;
      anchor_ns_ = now_ns;
      last_target_ns_ = now_ns;
      frame_index_ = 0;
      rate_x100_ = eff_rate;
      last_now_ns_ = now_ns;
      return 0;
    }

    if (eff_rate != rate_x100_) {
      // Smoothly pivot onto the new cadence from the last frame target without phase discontinuity.
      anchor_ns_ = last_target_ns_;
      frame_index_ = 0;
      rate_x100_ = eff_rate;
    }

    ++frame_index_;
    if (frame_index_ >= rate_x100_) {
      // Rebase anchor every 100 seconds (exact zero-remainder multiple for any 0.01 Hz rate).
      anchor_ns_ += kRateScale * kNsPerSecond;
      frame_index_ -= rate_x100_;
    }

    const int64_t target_ns = anchor_ns_ + (frame_index_ * kRateScale * kNsPerSecond) / rate_x100_;
    const int64_t max_catchup_ns = (kMaxCatchupFrames * kRateScale * kNsPerSecond) / rate_x100_;
    if (now_ns > target_ns + max_catchup_ns) {
      anchor_ns_ = now_ns;
      last_target_ns_ = now_ns;
      frame_index_ = 0;
      last_now_ns_ = now_ns;
      return 0;
    }

    last_target_ns_ = target_ns;
    last_now_ns_ = now_ns;
    return target_ns > now_ns ? (target_ns - now_ns) : 0;
  }

  // Shifts the pacing phase by `delta_ns` without introducing drift.
  void AdjustPhaseNs(int64_t delta_ns) noexcept {
    if (anchored_) {
      anchor_ns_ += delta_ns;
      last_target_ns_ += delta_ns;
    }
  }

  int64_t CurrentRateX100() const noexcept { return rate_x100_; }

 private:
  bool anchored_ = false;
  int64_t anchor_ns_ = 0;
  int64_t last_target_ns_ = 0;
  int64_t frame_index_ = 0;
  int64_t rate_x100_ = kDefaultRateX100;
  int64_t last_now_ns_ = 0;
};

// Pure offline 60 Hz VSync Frame Delay controller (POSIX-testable, zero SDL/Win32/SDK deps).
// Smoothly aligns the guest 60 Hz wake phase to `vblank_edge + delay_ns` so pad polling starts
// just-in-time before the next 60 Hz VBlank, shaving 7-11 ms of swapchain VSync wait while
// adapting immediately to heavy frames or VBlank overruns.
class NativeFrameDelayController {
 public:
  static constexpr int64_t kDefaultPeriodNs = 16666667LL;
  static constexpr int64_t kMinWorkBudgetNs = 4000000LL;
  static constexpr int64_t kMaxDelayNs = 12000000LL;
  static constexpr int64_t kAutoSafetyMarginNs = 2500000LL;
  static constexpr int64_t kMaxPhaseSlewForwardNs = 500000LL;
  static constexpr int64_t kMaxPhaseSlewBackNs = 1500000LL;
  static constexpr int64_t kOverrunBackoffStepNs = 2000000LL;
  static constexpr int64_t kMaxBackoffNs = 6000000LL;
  static constexpr int64_t kBackoffDecayStepNs = 50000LL;
  static constexpr int64_t kVblankStaleNs = 2000000000LL;

  struct StepInput {
    bool enabled = false;
    int32_t setting_ms = -1;  // -1 = Auto, 0 = Off, 1..12 = Manual ms
    int64_t now_ns = 0;
    int64_t base_sleep_ns = 0;
    int64_t vblank_anchor_ns = 0;
    int64_t refresh_period_ns = kDefaultPeriodNs;
    int64_t last_work_ns = 0;  // Measured guest-wake -> UI-present-submit work duration
    bool had_overrun = false;  // True if prior frame missed its VBlank or stalled in present/acquire
  };

  void Reset() noexcept {
    work_ewma_ns_ = 6000000LL;
    has_work_sample_ = false;
    backoff_ns_ = 0;
    last_delay_ns_ = 0;
    last_phase_adjust_ns_ = 0;
  }

  // Returns the bounded phase adjustment `delta_ns` to apply to `base_sleep_ns` (and to
  // `FramePacer60Hz::AdjustPhaseNs(delta_ns)`). Returns 0 whenever disabled or unanchored.
  int64_t ComputePhaseAdjustNs(const StepInput& in) noexcept {
    last_phase_adjust_ns_ = 0;
    if (!in.enabled || in.setting_ms == 0) {
      last_delay_ns_ = 0;
      return 0;
    }

    const int64_t period_ns =
        (in.refresh_period_ns >= 14000000LL && in.refresh_period_ns <= 20000000LL)
            ? in.refresh_period_ns
            : kDefaultPeriodNs;

    // Asymmetric EWMA for measured frame work: fast attack (0.5) on heavier frames so we never
    // drop a VBlank on scene transitions, slow decay (1/32) so latency recovers smoothly.
    if (in.last_work_ns > 0 && in.last_work_ns < period_ns * 2LL) {
      if (!has_work_sample_) {
        work_ewma_ns_ = in.last_work_ns;
        has_work_sample_ = true;
      } else if (in.last_work_ns > work_ewma_ns_) {
        work_ewma_ns_ = work_ewma_ns_ + (in.last_work_ns - work_ewma_ns_) / 2LL;
      } else {
        work_ewma_ns_ = work_ewma_ns_ - (work_ewma_ns_ - in.last_work_ns) / 32LL;
      }
    }

    if (in.had_overrun) {
      backoff_ns_ = std::min<int64_t>(backoff_ns_ + kOverrunBackoffStepNs, kMaxBackoffNs);
    } else if (backoff_ns_ > 0) {
      backoff_ns_ = std::max<int64_t>(0, backoff_ns_ - kBackoffDecayStepNs);
    }

    int64_t desired_delay_ns = 0;
    if (in.setting_ms > 0) {
      const int64_t clamped_ms = std::min<int64_t>(in.setting_ms, 12LL);
      desired_delay_ns = std::min<int64_t>(clamped_ms * 1000000LL, kMaxDelayNs);
    } else {
      const int64_t budget_ns =
          std::max<int64_t>(work_ewma_ns_ + kAutoSafetyMarginNs + backoff_ns_, kMinWorkBudgetNs);
      desired_delay_ns = std::clamp<int64_t>(period_ns - budget_ns, 0, kMaxDelayNs);
    }

    if (in.vblank_anchor_ns <= 0) {
      last_delay_ns_ = 0;
      return 0;
    }
    const int64_t anchor_age = (in.now_ns >= in.vblank_anchor_ns)
                                   ? (in.now_ns - in.vblank_anchor_ns)
                                   : (in.vblank_anchor_ns - in.now_ns);
    if (anchor_age > kVblankStaleNs) {
      last_delay_ns_ = 0;
      return 0;
    }
    last_delay_ns_ = desired_delay_ns;

    // Project `vblank_anchor_ns` modulo `period_ns` to find the VBlank edge `v_cur` immediately
    // following `now_ns` (which the frame just submitted at `now_ns` targets). Frame N+1 should
    // wake at `v_cur + desired_delay_ns` (i.e. `period_ns - desired_delay_ns` before `v_cur + period`).
    const int64_t diff = in.now_ns - in.vblank_anchor_ns;
    int64_t rem = diff % period_ns;
    if (rem < 0) {
      rem += period_ns;
    }
    const int64_t v_cur_ns = in.now_ns + (period_ns - rem);
    const int64_t desired_wake_ns = v_cur_ns + desired_delay_ns;
    const int64_t base_wake_ns = in.now_ns + std::max<int64_t>(in.base_sleep_ns, 0);

    // Choose the closest periodic phase equivalent to `desired_wake_ns` (within [-period/2, +period/2])
    // so we smoothly slew to the target VBlank phase without ever skipping or doubling a frame.
    int64_t phase_err = (desired_wake_ns - base_wake_ns) % period_ns;
    if (phase_err > period_ns / 2LL) {
      phase_err -= period_ns;
    } else if (phase_err < -(period_ns / 2LL)) {
      phase_err += period_ns;
    }

    int64_t delta_ns =
        std::clamp<int64_t>(phase_err, -kMaxPhaseSlewBackNs, kMaxPhaseSlewForwardNs);
    if (in.base_sleep_ns + delta_ns < 0) {
      delta_ns = -in.base_sleep_ns;
    }
    last_phase_adjust_ns_ = delta_ns;
    return delta_ns;
  }

  int64_t LastDelayNs() const noexcept { return last_delay_ns_; }
  int64_t WorkEwmaNs() const noexcept { return work_ewma_ns_; }
  int64_t BackoffNs() const noexcept { return backoff_ns_; }
  int64_t LastPhaseAdjustNs() const noexcept { return last_phase_adjust_ns_; }

 private:
  int64_t work_ewma_ns_ = 6000000LL;
  bool has_work_sample_ = false;
  int64_t backoff_ns_ = 0;
  int64_t last_delay_ns_ = 0;
  int64_t last_phase_adjust_ns_ = 0;
};

// Fixed-capacity FIFO ring for DOA4_LAG_TRACE=1 host present marks.
// Caller synchronizes cross-thread access; zero dynamic allocation.
template <typename T, size_t Capacity>
class NativeLagMarkRing {
 public:
  static_assert(Capacity > 0u, "NativeLagMarkRing capacity must be non-zero");

  bool Push(const T& item) noexcept {
    if (count_ >= Capacity) {
      ++dropped_;
      return false;
    }
    buf_[tail_] = item;
    tail_ = (tail_ + 1u) % Capacity;
    ++count_;
    return true;
  }

  uint32_t Drain(T* out, uint32_t max_count) noexcept {
    if (out == nullptr || max_count == 0u || count_ == 0u) {
      return 0u;
    }
    uint32_t n = 0u;
    while (n < max_count && count_ > 0u) {
      out[n++] = buf_[head_];
      head_ = (head_ + 1u) % Capacity;
      --count_;
    }
    return n;
  }

  uint64_t Dropped() const noexcept { return dropped_; }

  void Clear() noexcept {
    head_ = 0u;
    tail_ = 0u;
    count_ = 0u;
    dropped_ = 0u;
  }

 private:
  std::array<T, Capacity> buf_{};
  size_t head_ = 0u;
  size_t tail_ = 0u;
  size_t count_ = 0u;
  uint64_t dropped_ = 0u;
};

}  // namespace doa4::native_render
