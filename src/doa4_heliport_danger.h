#pragma once

// Guard for Tritower Heliport (Stage 0x25) electric-rope dangerzone SFX (hel_danger, 0x30250010).
//
// In retail DOA4, Stage 0x25 sets DAT_831a6b70 (P1) / DAT_831a6b74 (P2) inside sub_825FD9D8 during
// frame_RunFiberTaskTable. After SetEvent(g_worker_SharedGateEvent) at 0x824F491C:
//   - Worker #10 (0x825689E8) runs sub_825FFB30(stage, 3), which reads DAT_831a6b70/74 in
//     stageobj_StepFourParticleListsPhase2And3 (sub_825FCDF8) and then zeroes both flags at 0x825FFCD0.
//   - Meanwhile the main thread runs stage_RunFrameCallback -> sub_825FFE00 -> sub_825FB828, which
//     reads DAT_831a6b70/74 (at entry and again inside sub_825ED4F8) to fire hel_danger (0x1E4).
//
// On fast PCs worker #10 races ahead and clears the flags before/during sub_825FB828; under
// deterministic worker lanes (DOA ONLINE RPO & Direct Netplay Modes 3/4), SetEvent(mid) waits for
// worker #10 to finish before returning to the main thread, dropping hel_danger 100% of the time.
//
// Fix: right before SetEvent(mid) (0x824F491C), latch nonzero (DAT_831a6b70, DAT_831a6b74) for this
// round. Inside sub_825FB828, if a rope hit was latched, wait until worker #10 exits
// sub_825FFB30(stage, 3) (already done in deterministic modes; microseconds offline), restore the
// latched flags around __imp__sub_825FB828, and restore both flags to 0 afterward. Zero overhead
// on frames without a rope hit (99.9%+ of frames).

#include <atomic>
#include <chrono>
#include <condition_variable>
#include <cstdint>
#include <mutex>

namespace doa4::heliport_danger {

inline constexpr uint8_t kStageHeliport = 0x25u;
inline constexpr uint32_t kActiveStageIdxAddr = 0x82FCC967u;
inline constexpr uint32_t kActiveStageSlotsAddr = 0x83035CC4u;
inline constexpr uint32_t kStageActiveFlagAddr = 0x83033A84u;
inline constexpr uint32_t kRopeHitFlag0Addr = 0x831A6B70u;
inline constexpr uint32_t kRopeHitFlag1Addr = 0x831A6B74u;
inline constexpr uint32_t kWorkerResetPass = 3u;
inline constexpr uint32_t kMidEventCallSite = 0x824F491Cu;

inline constexpr bool IsHeliportActive(uint8_t active_slot, uint8_t slot0_stage, uint8_t slot1_stage,
                                       uint8_t stage_active) noexcept {
  return stage_active != 0u && active_slot < 2u &&
         ((active_slot == 0u ? slot0_stage : slot1_stage) == kStageHeliport);
}

struct Snapshot {
  bool restore = false;
  bool timed_out = false;
  uint32_t flag0 = 0;
  uint32_t flag1 = 0;
};

class RopeHitRelay {
 public:
  // Called on the main thread right BEFORE SetEvent(g_worker_SharedGateEvent) at 0x824F491C.
  void OnMidEvent(bool heliport_active, uint32_t flag0, uint32_t flag1) noexcept {
    if (!heliport_active || (flag0 == 0u && flag1 == 0u)) {
      if (active_round_.load(std::memory_order_relaxed) != 0u) {
        std::lock_guard lk(mu_);
        active_round_.store(0u, std::memory_order_release);
        flag0_ = 0u;
        flag1_ = 0u;
      }
      return;
    }
    std::lock_guard lk(mu_);
    ++round_;
    flag0_ = flag0;
    flag1_ = flag1;
    active_round_.store(round_, std::memory_order_release);
  }

  // Called on worker #10 right AFTER sub_825FFB30 (or CopyOf_sub_825FFB30) returns.
  void OnWorkerPassDone(uint32_t pass) noexcept {
    if (pass != kWorkerResetPass) return;
    const uint64_t active = active_round_.load(std::memory_order_acquire);
    if (active == 0u) return;
    {
      std::lock_guard lk(mu_);
      if (worker_done_round_ < active) {
        worker_done_round_ = active;
      }
    }
    cv_.notify_one();
  }

  // Called on the main thread at the entry of sub_825FB828.
  Snapshot ConsumeBeforeSfx(std::chrono::milliseconds timeout) noexcept {
    const uint64_t target = active_round_.load(std::memory_order_acquire);
    if (target == 0u) return {};

    std::unique_lock lk(mu_);
    const Snapshot snap_base{true, false, flag0_, flag1_};
    const bool ready = cv_.wait_for(lk, timeout, [&] {
      return stopped_ || worker_done_round_ >= target;
    });
    active_round_.store(0u, std::memory_order_release);
    flag0_ = 0u;
    flag1_ = 0u;
    Snapshot out = snap_base;
    out.timed_out = !stopped_ && !ready;
    return out;
  }

  void Stop() noexcept {
    {
      std::lock_guard lk(mu_);
      stopped_ = true;
    }
    cv_.notify_all();
  }

  void ResetForTest() noexcept {
    std::lock_guard lk(mu_);
    stopped_ = false;
    round_ = 0u;
    worker_done_round_ = 0u;
    flag0_ = 0u;
    flag1_ = 0u;
    active_round_.store(0u, std::memory_order_release);
  }

 private:
  std::mutex mu_;
  std::condition_variable cv_;
  std::atomic<uint64_t> active_round_{0u};
  uint64_t round_ = 0u;
  uint64_t worker_done_round_ = 0u;
  uint32_t flag0_ = 0u;
  uint32_t flag1_ = 0u;
  bool stopped_ = false;
};

}  // namespace doa4::heliport_danger
