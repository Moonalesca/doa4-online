// Host test for src/render/doa4_native_sync.h (pure guest D3D9 sync policy, 60 Hz pacer, vblank gating).
// Built and run by run_native_sync_test.bat (pure game-only, POSIX-compatible).

#include "render/doa4_native_sync.h"

#include <cstdint>
#include <cstdio>
#include <string_view>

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

using doa4::native_render::ComputeCompletedSegmentPos;
using doa4::native_render::DecideOverlayTextureUpdate;
using doa4::native_render::FramePacer60Hz;
using doa4::native_render::IsKeepAliveSwapLr;
using doa4::native_render::kDevCmdPtrOffset;
using doa4::native_render::kDevCommandFlagsOffset;
using doa4::native_render::kDevCommandFlagSkipReplayBit;
using doa4::native_render::kDevCurrentFenceOffset;
using doa4::native_render::kDevFenceBlockOffset;
using doa4::native_render::kDevRingWrapCountOffset;
using doa4::native_render::kFenceCompletedFenceOffset;
using doa4::native_render::kFenceCompletedSegmentPosOffset;
using doa4::native_render::kKeepAliveSubmitSwapLr;
using doa4::native_render::OverlayTexUpdateAction;
using doa4::native_render::ShouldEnqueueNativeFrame;
using doa4::native_render::ShouldPaceGuestSwap;
using doa4::native_render::ShouldPostUiWakeupEvent;
using doa4::native_render::ShouldRaiseNativeVblank;
using doa4::native_render::ShouldSignalNativeFrame;

// Compile-time constexpr verification.
static_assert(kDevCmdPtrOffset == 0x0000u);
static_assert(kDevFenceBlockOffset == 0x2890u);
static_assert(kDevCurrentFenceOffset == 0x289Cu);
static_assert(kDevCommandFlagsOffset == 0x28C1u);
static_assert(kDevCommandFlagSkipReplayBit == 0x04u);
static_assert(kDevRingWrapCountOffset == 0x36B4u);
static_assert(kFenceCompletedFenceOffset == 0x00u);
static_assert(kFenceCompletedSegmentPosOffset == 0x04u);
static_assert(kKeepAliveSubmitSwapLr == 0x8275BDACu);

static_assert(ComputeCompletedSegmentPos(0u, 0xA0100000u) == 0xA0100000u);
static_assert(ComputeCompletedSegmentPos(1u, 0xA0100004u) == 0xA0100005u);
static_assert(ComputeCompletedSegmentPos(3u, 0xA0100008u) == 0xA010000Bu);
static_assert(ComputeCompletedSegmentPos(4u, 0xA0100008u) == 0xA0100008u);
static_assert(ComputeCompletedSegmentPos(7u, 0xA010000Fu) == 0xA010000Fu);

static_assert(IsKeepAliveSwapLr(0x8275BDACu));
static_assert(!IsKeepAliveSwapLr(0x82765C5Cu));
static_assert(ShouldPaceGuestSwap(false, false));
static_assert(!ShouldPaceGuestSwap(true, false));
static_assert(!ShouldPaceGuestSwap(false, true));
static_assert(!ShouldPaceGuestSwap(true, true));
static_assert(ShouldSignalNativeFrame(false, false));
static_assert(!ShouldSignalNativeFrame(true, false));
static_assert(!ShouldSignalNativeFrame(false, true));
static_assert(!ShouldSignalNativeFrame(true, true));
static_assert(ShouldEnqueueNativeFrame(true, false, false));
static_assert(ShouldEnqueueNativeFrame(true, false, true));
static_assert(ShouldEnqueueNativeFrame(true, true, true));
static_assert(!ShouldEnqueueNativeFrame(true, true, false));
static_assert(!ShouldEnqueueNativeFrame(false, false, false));
static_assert(!ShouldEnqueueNativeFrame(false, false, true));
static_assert(!ShouldEnqueueNativeFrame(false, true, false));
static_assert(!ShouldEnqueueNativeFrame(false, true, true));

static_assert(ShouldRaiseNativeVblank(true, false));
static_assert(!ShouldRaiseNativeVblank(false, false));
static_assert(!ShouldRaiseNativeVblank(true, true));
static_assert(!ShouldRaiseNativeVblank(false, true));

static_assert(!ShouldPostUiWakeupEvent(0u));
static_assert(!ShouldPostUiWakeupEvent(0x7FFFu));
static_assert(ShouldPostUiWakeupEvent(0x8000u));
static_assert(ShouldPostUiWakeupEvent(0x8001u));
static_assert(ShouldPostUiWakeupEvent(0xFFFFFFFEu));
static_assert(!ShouldPostUiWakeupEvent(0xFFFFFFFFu));

static_assert(FramePacer60Hz::kNsPerSecond == 1'000'000'000LL);
static_assert(FramePacer60Hz::kTargetHz == 60LL);
static_assert(FramePacer60Hz::kMaxCatchupFrames == 2LL);

static_assert(DecideOverlayTextureUpdate(true, 512, 256, 512, 256, 0, 0) ==
              OverlayTexUpdateAction::kFillFullUpdateRect);
static_assert(DecideOverlayTextureUpdate(true, 512, 256, 512, 256, 32, 16) ==
              OverlayTexUpdateAction::kNone);
static_assert(DecideOverlayTextureUpdate(true, 512, 256, 512, 512, 0, 0) ==
              OverlayTexUpdateAction::kRecreateTexture);
static_assert(DecideOverlayTextureUpdate(false, 0, 0, 512, 256, 0, 0) ==
              OverlayTexUpdateAction::kRecreateTexture);
static_assert(DecideOverlayTextureUpdate(true, 512, 256, 0, 256, 0, 0) ==
              OverlayTexUpdateAction::kNone);
static_assert(DecideOverlayTextureUpdate(true, 512, 256, 512, -1, 0, 0) ==
              OverlayTexUpdateAction::kNone);
static_assert(DecideOverlayTextureUpdate(true, 256, 256, 256, 256, 512, 512) ==
              OverlayTexUpdateAction::kFillFullUpdateRect);
static_assert(DecideOverlayTextureUpdate(true, 256, 256, 256, 256, 512, 128) ==
              OverlayTexUpdateAction::kFillFullUpdateRect);
static_assert(DecideOverlayTextureUpdate(true, 256, 256, 256, 256, 128, 512) ==
              OverlayTexUpdateAction::kFillFullUpdateRect);

void TestOffsets() {
  CHECK(kDevCmdPtrOffset == 0x0000u);
  CHECK(kDevFenceBlockOffset == 0x2890u);
  CHECK(kDevCurrentFenceOffset == 0x289Cu);
  CHECK(kDevCommandFlagsOffset == 0x28C1u);
  CHECK(kDevCommandFlagSkipReplayBit == 0x04u);
  CHECK(kDevRingWrapCountOffset == 0x36B4u);
  CHECK(kFenceCompletedFenceOffset == 0x00u);
  CHECK(kFenceCompletedSegmentPosOffset == 0x04u);
  CHECK(kKeepAliveSubmitSwapLr == 0x8275BDACu);
}

void TestComputeCompletedSegmentPos() {
  CHECK(ComputeCompletedSegmentPos(0u, 0xA0100000u) == 0xA0100000u);
  CHECK(ComputeCompletedSegmentPos(1u, 0xA0100004u) == 0xA0100005u);
  CHECK(ComputeCompletedSegmentPos(3u, 0xA0100008u) == 0xA010000Bu);
  CHECK(ComputeCompletedSegmentPos(4u, 0xA0100008u) == 0xA0100008u);
  CHECK(ComputeCompletedSegmentPos(7u, 0xA010000Fu) == 0xA010000Fu);
}

void TestKeepAliveAndSwapPolicy() {
  CHECK(IsKeepAliveSwapLr(0x8275BDACu) == true);
  CHECK(IsKeepAliveSwapLr(0x82765C5Cu) == false);
  CHECK(ShouldPaceGuestSwap(false, false) == true);
  CHECK(ShouldPaceGuestSwap(true, false) == false);
  CHECK(ShouldPaceGuestSwap(false, true) == false);
  CHECK(ShouldPaceGuestSwap(true, true) == false);
  CHECK(ShouldSignalNativeFrame(false, false) == true);
  CHECK(ShouldSignalNativeFrame(true, false) == false);
  CHECK(ShouldSignalNativeFrame(false, true) == false);
  CHECK(ShouldSignalNativeFrame(true, true) == false);
}

void TestVblankTickAction() {
  CHECK(ShouldRaiseNativeVblank(true, false) == true);
  CHECK(ShouldRaiseNativeVblank(false, false) == false);
  CHECK(ShouldRaiseNativeVblank(true, true) == false);
  CHECK(ShouldRaiseNativeVblank(false, true) == false);
}

void TestShouldPostUiWakeupEvent() {
  CHECK(ShouldPostUiWakeupEvent(0u) == false);
  CHECK(ShouldPostUiWakeupEvent(0x7FFFu) == false);
  CHECK(ShouldPostUiWakeupEvent(0x8000u) == true);
  CHECK(ShouldPostUiWakeupEvent(0x8001u) == true);
  CHECK(ShouldPostUiWakeupEvent(0xFFFFFFFEu) == true);
  CHECK(ShouldPostUiWakeupEvent(0xFFFFFFFFu) == false);
}

void TestFramePacer60Hz() {
  // First call anchors origin and returns 0; immediate next frame requests 1/60 s.
  {
    FramePacer60Hz pacer;
    CHECK(pacer.NextSleepNs(1'000'000'000LL) == 0LL);
    CHECK(pacer.NextSleepNs(1'000'000'000LL) == 16'666'666LL);
  }

  // 60 frames starting at 0 accumulate to exactly 1'000'000'000 ns (zero cumulative drift),
  // and 120 frames accumulate to 2'000'000'000 ns across the 1-second rebase boundary.
  {
    FramePacer60Hz pacer;
    int64_t total_target = 0LL;
    CHECK(pacer.NextSleepNs(total_target) == 0LL);
    for (int i = 0; i < 60; ++i) {
      total_target += pacer.NextSleepNs(total_target);
    }
    CHECK(total_target == 1'000'000'000LL);
    for (int i = 0; i < 60; ++i) {
      total_target += pacer.NextSleepNs(total_target);
    }
    CHECK(total_target == 2'000'000'000LL);
  }

  // 500 ms stall re-anchors without bursting catchup frames.
  {
    FramePacer60Hz pacer;
    CHECK(pacer.NextSleepNs(10'000'000LL) == 0LL);
    CHECK(pacer.NextSleepNs(510'000'000LL) == 0LL);
    CHECK(pacer.NextSleepNs(510'000'000LL) == 16'666'666LL);
  }

  // Backwards clock jump returns 0 and re-anchors cleanly.
  {
    FramePacer60Hz pacer;
    CHECK(pacer.NextSleepNs(100'000'000LL) == 0LL);
    CHECK(pacer.NextSleepNs(50'000'000LL) == 0LL);
    CHECK(pacer.NextSleepNs(50'000'000LL) == 16'666'666LL);
  }

  // Small 1-frame overrun (within kMaxCatchupFrames = 2) returns 0 without re-anchoring
  // and catches up cleanly on the following frame.
  {
    FramePacer60Hz pacer;
    CHECK(pacer.NextSleepNs(0LL) == 0LL);
    // Frame 1 target is 16'666'666; arrive late at 20'000'000 (within 2 frames = 33'333'333).
    CHECK(pacer.NextSleepNs(20'000'000LL) == 0LL);
    // Frame 2 target is 33'333'333; arriving at 20'000'000 sleeps 13'333'333 (kept anchor).
    CHECK(pacer.NextSleepNs(20'000'000LL) == 13'333'333LL);
  }

  // Reset clears anchor state cleanly.
  {
    FramePacer60Hz pacer;
    CHECK(pacer.NextSleepNs(500'000'000LL) == 0LL);
    pacer.Reset();
    CHECK(pacer.NextSleepNs(500'000'000LL) == 0LL);
    CHECK(pacer.NextSleepNs(500'000'000LL) == 16'666'666LL);
  }

  // M2: Adjustable rollback catch-up rate (62.50 Hz = 16 ms exact, zero drift across 125 frames,
  // and smooth 60.00 -> 62.50 -> 60.00 Hz transitions with zero phase jump).
  {
    CHECK(FramePacer60Hz::NormalizeRateX100(0.0) == 6000LL);
    CHECK(FramePacer60Hz::NormalizeRateX100(-5.0) == 6000LL);
    CHECK(FramePacer60Hz::NormalizeRateX100(62.5) == 6250LL);
    CHECK(FramePacer60Hz::NormalizeRateX100(60.25) == 6025LL);

    FramePacer60Hz pacer;
    int64_t t = 0LL;
    CHECK(pacer.NextSleepNs(t, 6250LL) == 0LL);
    for (int i = 0; i < 125; ++i) {
      const int64_t sl = pacer.NextSleepNs(t, 6250LL);
      CHECK(sl == 16'000'000LL);
      t += sl;
    }
    CHECK(t == 2'000'000'000LL);

    // Mid-stream 60 -> 62.5 -> 60 Hz transition.
    pacer.Reset();
    int64_t now = 1'000'000'000LL;
    CHECK(pacer.NextSleepNs(now, 6000LL) == 0LL);
    now += pacer.NextSleepNs(now, 6000LL);
    CHECK(now == 1'016'666'666LL);
    const int64_t s_fast = pacer.NextSleepNs(now, 6250LL);
    CHECK(s_fast == 16'000'000LL);
    now += s_fast;
    const int64_t s_back = pacer.NextSleepNs(now, 6000LL);
    CHECK(s_back == 16'666'666LL);
  }

  // M3: Sustained rollback braking (17.167 ms/frame) with AdjustPhaseNs(+rem) keeps inter-frame
  // idle wait (~13.67 ms) ahead of OnFrameHead instead of migrating into PaceLiveFrame.
  {
    FramePacer60Hz swap_pacer;
    constexpr int64_t kWorkNs = 3'000'000LL;
    constexpr int64_t kBrakePeriodNs = 17'167'000LL;
    int64_t frame_head_ns = 1'000'000'000LL;
    int64_t pace_deadline_ns = frame_head_ns;
    // Anchor swap_pacer on frame 0 swap.
    CHECK(swap_pacer.NextSleepNs(frame_head_ns + kWorkNs, 6000LL) == 0LL);
    for (int f = 1; f <= 60; ++f) {
      const int64_t swap_ns = frame_head_ns + kWorkNs;
      const int64_t swap_sleep = swap_pacer.NextSleepNs(swap_ns, 6000LL);
      // Idle wait before OnFrameHead must stay >= 13.5 ms on every single braking frame!
      CHECK(swap_sleep >= 13'500'000LL);
      const int64_t next_head_ns = swap_ns + swap_sleep;
      pace_deadline_ns += kBrakePeriodNs;
      const int64_t brake_rem =
          (pace_deadline_ns > next_head_ns) ? (pace_deadline_ns - next_head_ns) : 0LL;
      // Braking sleep after OnFrameHead disarm must stay bounded to ~500 us (never grows to ms).
      CHECK(brake_rem <= 600'000LL);
      swap_pacer.AdjustPhaseNs(brake_rem);
      frame_head_ns = next_head_ns + brake_rem;
    }
  }
}

void TestDecideOverlayTextureUpdate() {
  // OverlayFrames::Apply F7 FPS counter bug: existing atlas, same dims, empty UpdateRect.
  CHECK(DecideOverlayTextureUpdate(true, 512, 256, 512, 256, 0, 0) ==
        OverlayTexUpdateAction::kFillFullUpdateRect);
  CHECK(DecideOverlayTextureUpdate(true, 512, 256, 512, 256, 32, 0) ==
        OverlayTexUpdateAction::kFillFullUpdateRect);
  CHECK(DecideOverlayTextureUpdate(true, 512, 256, 512, 256, 0, 16) ==
        OverlayTexUpdateAction::kFillFullUpdateRect);
  // Valid sub-rect update is preserved untouched.
  CHECK(DecideOverlayTextureUpdate(true, 512, 256, 512, 256, 32, 16) ==
        OverlayTexUpdateAction::kNone);
  // Atlas dimension change requires destroying old texture and forcing WantCreate.
  CHECK(DecideOverlayTextureUpdate(true, 512, 256, 512, 512, 0, 0) ==
        OverlayTexUpdateAction::kRecreateTexture);
  CHECK(DecideOverlayTextureUpdate(true, 512, 256, 1024, 256, 32, 16) ==
        OverlayTexUpdateAction::kRecreateTexture);
  // Missing GPU texture handle requires forcing WantCreate.
  CHECK(DecideOverlayTextureUpdate(false, 0, 0, 512, 256, 0, 0) ==
        OverlayTexUpdateAction::kRecreateTexture);
  // Non-positive target dimensions are safely ignored.
  CHECK(DecideOverlayTextureUpdate(true, 512, 256, 0, 256, 0, 0) ==
        OverlayTexUpdateAction::kNone);
  CHECK(DecideOverlayTextureUpdate(true, 512, 256, 512, 0, 0, 0) ==
        OverlayTexUpdateAction::kNone);
  CHECK(DecideOverlayTextureUpdate(false, 0, 0, -16, 256, 0, 0) ==
        OverlayTexUpdateAction::kNone);
  // Resize-then-update growth sequence: after kRecreateTexture resets UpdateRect to (0, 0),
  // the next WantUpdates at the grown dimensions fills the full new rect instead of clipping.
  CHECK(DecideOverlayTextureUpdate(true, 512, 256, 512, 512, 512, 256) ==
        OverlayTexUpdateAction::kRecreateTexture);
  CHECK(DecideOverlayTextureUpdate(true, 512, 512, 512, 512, 0, 0) ==
        OverlayTexUpdateAction::kFillFullUpdateRect);
  // Resize-then-update shrink sequence: even if a stale oversized UpdateRect persists after
  // kRecreateTexture, defense-in-depth replaces it with the full new rect to avoid OOB upload.
  CHECK(DecideOverlayTextureUpdate(true, 512, 512, 256, 256, 512, 512) ==
        OverlayTexUpdateAction::kRecreateTexture);
  CHECK(DecideOverlayTextureUpdate(true, 256, 256, 256, 256, 512, 512) ==
        OverlayTexUpdateAction::kFillFullUpdateRect);
  CHECK(DecideOverlayTextureUpdate(true, 256, 256, 256, 256, 512, 128) ==
        OverlayTexUpdateAction::kFillFullUpdateRect);
  CHECK(DecideOverlayTextureUpdate(true, 256, 256, 256, 256, 128, 512) ==
        OverlayTexUpdateAction::kFillFullUpdateRect);
  // Exact-fit UpdateRect remains untouched.
  CHECK(DecideOverlayTextureUpdate(true, 256, 256, 256, 256, 256, 256) ==
        OverlayTexUpdateAction::kNone);
}

void TestDispatchGuestSwapWithWatcher() {
  using doa4::native_render::DispatchGuestSwapWithWatcher;
  // Normal native swap: submit runs before watcher so SwapCount() already includes swap n.
  {
    uint32_t gpu_swaps = 0u;
    int step = 0;
    int submit_step = -1;
    int watch_step = -1;
    uint32_t observed_gpu_swaps = 999u;
    DispatchGuestSwapWithWatcher(
        true, 0x82765C5Cu,
        [&] {
          submit_step = step++;
          ++gpu_swaps;
        },
        [&] {
          watch_step = step++;
          observed_gpu_swaps = gpu_swaps;
        });
    CHECK(submit_step == 0);
    CHECK(watch_step == 1);
    CHECK(observed_gpu_swaps == 1u);
  }
  // Keepalive swap LR: native submission is skipped, watcher still executes.
  {
    int submit_calls = 0;
    int watch_calls = 0;
    DispatchGuestSwapWithWatcher(
        true, kKeepAliveSubmitSwapLr,
        [&] { ++submit_calls; },
        [&] { ++watch_calls; });
    CHECK(submit_calls == 0);
    CHECK(watch_calls == 1);
  }
  // Inactive native driver (Xenos d3d12/vulkan): native submission is skipped, watcher runs.
  {
    int submit_calls = 0;
    int watch_calls = 0;
    DispatchGuestSwapWithWatcher(
        false, 0x82765C5Cu,
        [&] { ++submit_calls; },
        [&] { ++watch_calls; });
    CHECK(submit_calls == 0);
    CHECK(watch_calls == 1);
  }
}

void TestShouldEnqueueNativeFrame() {
  // With a surface attached, enqueue non-discard frames and discard frames that carry evictions.
  CHECK(ShouldEnqueueNativeFrame(true, false, false) == true);
  CHECK(ShouldEnqueueNativeFrame(true, false, true) == true);
  CHECK(ShouldEnqueueNativeFrame(true, true, true) == true);
  CHECK(ShouldEnqueueNativeFrame(true, true, false) == false);
  // Headless (no surface): never enqueue frames or evictions into pending_queue_.
  CHECK(ShouldEnqueueNativeFrame(false, false, false) == false);
  CHECK(ShouldEnqueueNativeFrame(false, false, true) == false);
  CHECK(ShouldEnqueueNativeFrame(false, true, false) == false);
  CHECK(ShouldEnqueueNativeFrame(false, true, true) == false);
}

void TestLagMarkRing() {
  using doa4::native_render::NativeLagMarkRing;
  NativeLagMarkRing<uint32_t, 4u> ring;
  uint32_t out[8] = {};
  CHECK(ring.Drain(out, 8u) == 0u);
  CHECK(ring.Dropped() == 0u);

  // Push 3 items, drain 2, push 3 more (wraps around), verify FIFO order and drop count.
  CHECK(ring.Push(10u));
  CHECK(ring.Push(20u));
  CHECK(ring.Push(30u));
  CHECK(ring.Drain(out, 2u) == 2u);
  CHECK(out[0] == 10u);
  CHECK(out[1] == 20u);

  CHECK(ring.Push(40u));
  CHECK(ring.Push(50u));
  CHECK(ring.Push(60u));
  // Capacity is 4 (holding 30, 40, 50, 60); next push drops and increments Dropped().
  CHECK(!ring.Push(70u));
  CHECK(!ring.Push(80u));
  CHECK(ring.Dropped() == 2u);

  CHECK(ring.Drain(out, 8u) == 4u);
  CHECK(out[0] == 30u);
  CHECK(out[1] == 40u);
  CHECK(out[2] == 50u);
  CHECK(out[3] == 60u);
  CHECK(ring.Drain(out, 8u) == 0u);

  // Clear empties buffered marks and resets dropped counter.
  CHECK(ring.Push(99u));
  ring.Clear();
  CHECK(ring.Drain(out, 8u) == 0u);
  CHECK(ring.Dropped() == 0u);
}

void TestFrameDelayControllerAndPacerPhaseAdjust() {
  using doa4::native_render::NativeFrameDelayController;

  // 1) FramePacer60Hz::AdjustPhaseNs shifts anchor forward/backward without breaking cadence.
  {
    FramePacer60Hz pacer;
    CHECK(pacer.NextSleepNs(1'000'000'000LL) == 0LL);
    pacer.AdjustPhaseNs(500'000LL);
    CHECK(pacer.NextSleepNs(1'000'000'000LL) == 17'166'666LL);
    pacer.AdjustPhaseNs(-1'000'000LL);
    CHECK(pacer.NextSleepNs(1'017'166'666LL) == 15'666'667LL);
  }

  // 2) Disabled, Off, unanchored, or stale VBlank anchor must return 0.
  {
    NativeFrameDelayController ctrl;
    NativeFrameDelayController::StepInput in{};
    in.enabled = false;
    in.setting_ms = -1;
    in.now_ns = 1'000'000'000LL;
    in.base_sleep_ns = 12'000'000LL;
    in.vblank_anchor_ns = 995'000'000LL;
    CHECK(ctrl.ComputePhaseAdjustNs(in) == 0LL);

    in.enabled = true;
    in.setting_ms = 0;
    CHECK(ctrl.ComputePhaseAdjustNs(in) == 0LL);

    in.setting_ms = -1;
    in.vblank_anchor_ns = 0LL;
    CHECK(ctrl.ComputePhaseAdjustNs(in) == 0LL);
    CHECK(ctrl.LastDelayNs() == 0LL);

    in.vblank_anchor_ns = in.now_ns - (NativeFrameDelayController::kVblankStaleNs + 1LL);
    CHECK(ctrl.ComputePhaseAdjustNs(in) == 0LL);
    CHECK(ctrl.LastDelayNs() == 0LL);
  }

  // 3) Auto mode: asymmetric EWMA adapts fast on heavy work, converges wake phase to VBlank + delay,
  //    and instantly backs off on overrun then decays smoothly.
  {
    NativeFrameDelayController ctrl;
    constexpr int64_t kPeriod = 16'666'667LL;
    const int64_t vblank0 = 10'000'000'000LL;
    // Start guest wake right at VBlank + 1 ms, work = 4 ms; target delay = 16.67 - (4.0 + 2.5) = 10.17 ms.
    int64_t wake_ns = vblank0 + 1'000'000LL;
    for (int f = 0; f < 30; ++f) {
      const int64_t swap_ns = wake_ns + 4'000'000LL;
      const int64_t base_sleep_ns = kPeriod - 4'000'000LL;
      NativeFrameDelayController::StepInput in{};
      in.enabled = true;
      in.setting_ms = -1;
      in.now_ns = swap_ns;
      in.base_sleep_ns = base_sleep_ns;
      in.vblank_anchor_ns = vblank0;
      in.refresh_period_ns = kPeriod;
      in.last_work_ns = 4'000'000LL;
      in.had_overrun = false;
      const int64_t adj = ctrl.ComputePhaseAdjustNs(in);
      CHECK(adj <= NativeFrameDelayController::kMaxPhaseSlewForwardNs);
      CHECK(adj >= -NativeFrameDelayController::kMaxPhaseSlewBackNs);
      wake_ns = swap_ns + base_sleep_ns + adj;
    }
    // After 30 frames, wake_ns mod kPeriod should be locked right onto desired delay (~10.17 ms)!
    int64_t phase = (wake_ns - vblank0) % kPeriod;
    if (phase < 0) phase += kPeriod;
    const int64_t target_delay = ctrl.LastDelayNs();
    CHECK(target_delay >= 9'500'000LL && target_delay <= 10'500'000LL);
    int64_t err = phase - target_delay;
    if (err < 0) err = -err;
    CHECK(err <= 250'000LL);

    // Overrun triggers immediate +2 ms backoff (reducing desired delay by 2 ms).
    NativeFrameDelayController::StepInput over{};
    over.enabled = true;
    over.setting_ms = -1;
    over.now_ns = wake_ns + 4'000'000LL;
    over.base_sleep_ns = kPeriod - 4'000'000LL;
    over.vblank_anchor_ns = vblank0;
    over.refresh_period_ns = kPeriod;
    over.last_work_ns = 4'000'000LL;
    over.had_overrun = true;
    const int64_t backoff_adj = ctrl.ComputePhaseAdjustNs(over);
    CHECK(ctrl.BackoffNs() == NativeFrameDelayController::kOverrunBackoffStepNs);
    CHECK(ctrl.LastDelayNs() == target_delay - NativeFrameDelayController::kOverrunBackoffStepNs);
    CHECK(backoff_adj < 0LL);

    // Next clean frame decays backoff by kBackoffDecayStepNs.
    over.had_overrun = false;
    (void)ctrl.ComputePhaseAdjustNs(over);
    CHECK(ctrl.BackoffNs() == NativeFrameDelayController::kOverrunBackoffStepNs -
                                  NativeFrameDelayController::kBackoffDecayStepNs);
  }

  // 4) Manual setting (e.g. 8 ms) overrides auto budget and clamps at 12 ms.
  {
    NativeFrameDelayController ctrl;
    NativeFrameDelayController::StepInput in{};
    in.enabled = true;
    in.setting_ms = 8;
    in.now_ns = 1'000'000'000LL;
    in.base_sleep_ns = 12'000'000LL;
    in.vblank_anchor_ns = 995'000'000LL;
    in.last_work_ns = 10'000'000LL;
    (void)ctrl.ComputePhaseAdjustNs(in);
    CHECK(ctrl.LastDelayNs() == 8'000'000LL);

    in.setting_ms = 25;
    (void)ctrl.ComputePhaseAdjustNs(in);
    CHECK(ctrl.LastDelayNs() == NativeFrameDelayController::kMaxDelayNs);
  }
}

}  // namespace

int main() {
  TestOffsets();
  TestComputeCompletedSegmentPos();
  TestKeepAliveAndSwapPolicy();
  TestShouldEnqueueNativeFrame();
  TestVblankTickAction();
  TestShouldPostUiWakeupEvent();
  TestFramePacer60Hz();
  TestDecideOverlayTextureUpdate();
  TestDispatchGuestSwapWithWatcher();
  TestLagMarkRing();
  TestFrameDelayControllerAndPacerPhaseAdjust();
  // Match XenosGraphicsDriverBase::AttachTitle host-thread count (GPU Commands + GPU VSync)
  // so guest object handles (+4) and 256 KB host-thread stacks stay aligned in crossplay.
  CHECK(doa4::native_render::kCompatHostThreadCount == 2u);
  CHECK(doa4::native_render::kCompatHostThreadNames[0] == std::string_view("Native Commands"));
  CHECK(doa4::native_render::kCompatHostThreadNames[1] == std::string_view("Native VSync"));
  if (g_failures != 0) {
    std::printf("FAILED: %d checks, %d failures\n", g_checks, g_failures);
    return 1;
  }
  std::printf("PASSED: %d checks, 0 failures\n", g_checks);
  return 0;
}
