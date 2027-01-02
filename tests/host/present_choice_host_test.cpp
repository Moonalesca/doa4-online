// Host test for the SDK's Present call choice (sdk src/gpu/xenos/host/present_policy.h, used by
// src/gpu/xenos/host/d3d12/d3d12_presenter.cpp and vulkan_presenter.cpp). Built and run by
// run_present_choice_test.bat.
//
// The contract on ReXGlue v0.13.0:
// - vsync off: sync interval 0, allow_tearing when the swap chain supports tearing (VRR / tearing);
// - vsync on: sync interval 1 and never allow_tearing (DXGI_PRESENT_ALLOW_TEARING is valid only
//   with sync interval 0);
// - IsVsyncImplicit tracks sync_interval != 0; IsPaintConnectionVsyncStale detects a vsync flip;
// - Vulkan present mode selection honors vsync and surface/cvar support flags.

#include "gpu/xenos/host/present_policy.h"

#include <cstdio>
#include <initializer_list>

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

using rex::gpu::ChooseFrameLatencyWaitMs;
using rex::gpu::ChoosePresentSync;
using rex::gpu::ChooseSwapChainLatencyFlags;
using rex::gpu::ChooseVulkanPresentMode;
using rex::gpu::IsPaintConnectionVsyncStale;
using rex::gpu::IsVsyncImplicit;
using rex::gpu::kWaitableSwapChainMaxLatency;
using rex::gpu::PresentSync;
using rex::gpu::SwapChainLatencyFlags;
using rex::gpu::VulkanPresentMode;
using rex::gpu::VulkanPresentModeSupport;

static void TestVsyncOffIsTodaysCall() {
  const PresentSync a = ChoosePresentSync(false, true);
  CHECK(a.sync_interval == 0 && a.allow_tearing);
  CHECK(!IsVsyncImplicit(a));
  const PresentSync b = ChoosePresentSync(false, false);
  CHECK(b.sync_interval == 0 && !b.allow_tearing);
  CHECK(!IsVsyncImplicit(b));
}

static void TestVsyncOnWaitsWithoutTheFlag() {
  for (bool tearing : {false, true}) {
    const PresentSync c = ChoosePresentSync(true, tearing);
    CHECK(c.sync_interval == 1);
    CHECK(!c.allow_tearing);
    CHECK(IsVsyncImplicit(c));
  }
}

static void TestTheSwitchMovesOnlyTheInterval() {
  const PresentSync off = ChoosePresentSync(false, true), on = ChoosePresentSync(true, true);
  CHECK(off.sync_interval == 0 && on.sync_interval == 1);
  CHECK(off.allow_tearing && !on.allow_tearing);
  CHECK(!IsPaintConnectionVsyncStale(false, false));
  CHECK(!IsPaintConnectionVsyncStale(true, true));
  CHECK(IsPaintConnectionVsyncStale(false, true));
  CHECK(IsPaintConnectionVsyncStale(true, false));
}

static void TestVulkanPresentModeChoice() {
  const VulkanPresentModeSupport all{true, true, true};
  CHECK(ChooseVulkanPresentMode(true, all) == VulkanPresentMode::kFifo);
  CHECK(ChooseVulkanPresentMode(false, all) == VulkanPresentMode::kImmediate);
  const VulkanPresentModeSupport mailbox_and_relaxed{false, true, true};
  CHECK(ChooseVulkanPresentMode(true, mailbox_and_relaxed) == VulkanPresentMode::kFifo);
  CHECK(ChooseVulkanPresentMode(false, mailbox_and_relaxed) == VulkanPresentMode::kMailbox);
  const VulkanPresentModeSupport fifo_only{false, false, false};
  CHECK(ChooseVulkanPresentMode(true, fifo_only) == VulkanPresentMode::kFifo);
  CHECK(ChooseVulkanPresentMode(false, fifo_only) == VulkanPresentMode::kFifo);
  const VulkanPresentModeSupport relaxed_only{false, false, true};
  CHECK(ChooseVulkanPresentMode(true, relaxed_only) == VulkanPresentMode::kFifo);
  CHECK(ChooseVulkanPresentMode(false, relaxed_only) == VulkanPresentMode::kFifoRelaxed);
}

static void TestFrameLatencyPolicy() {
  // Waitable DXGI swap chain always targets 1-frame max latency to prevent DWM/flip-queue buildup in windowed mode.
  CHECK(kWaitableSwapChainMaxLatency == 1u);

  // At 60 Hz (VSync on or off), wait with a bounded timeout so windowed DWM cannot accumulate 2-3 queued frames.
  CHECK(ChooseFrameLatencyWaitMs(false, 60) > 0u);
  CHECK(ChooseFrameLatencyWaitMs(false, 60) <= 200u);
  CHECK(ChooseFrameLatencyWaitMs(true, 60) > 0u);
  CHECK(ChooseFrameLatencyWaitMs(true, 60) <= 200u);

  // At unlocked rates (120 / 240 / 0 = unlocked) without display VSync, use 0 ms non-blocking drain so predicted
  // sub-frames never stall the GPU command thread on a 60 Hz windowed desktop.
  for (int rate : {120, 240, 0}) {
    CHECK(ChooseFrameLatencyWaitMs(false, rate) == 0u);
    // If display VSync is somehow requested alongside an unlocked rate, VSync still wins.
    CHECK(ChooseFrameLatencyWaitMs(true, rate) > 0u);
  }

  // Swap-chain creation/resize flag pairing preserves tearing + waitable independently.
  const SwapChainLatencyFlags both = ChooseSwapChainLatencyFlags(true, true);
  CHECK(both.allow_tearing && both.waitable_object);
  const SwapChainLatencyFlags wait_only = ChooseSwapChainLatencyFlags(false, true);
  CHECK(!wait_only.allow_tearing && wait_only.waitable_object);
  const SwapChainLatencyFlags tear_only = ChooseSwapChainLatencyFlags(true, false);
  CHECK(tear_only.allow_tearing && !tear_only.waitable_object);
  const SwapChainLatencyFlags neither = ChooseSwapChainLatencyFlags(false, false);
  CHECK(!neither.allow_tearing && !neither.waitable_object);
}

int main() {
  TestVsyncOffIsTodaysCall();
  TestVsyncOnWaitsWithoutTheFlag();
  TestTheSwitchMovesOnlyTheInterval();
  TestVulkanPresentModeChoice();
  TestFrameLatencyPolicy();
  if (g_failures) {
    std::printf("FAILED: %d checks, %d failures\n", g_checks, g_failures);
    return 1;
  }
  std::printf("PASSED: %d checks, 0 failures\n", g_checks);
  return 0;
}
