// DOA ONLINE deterministic job-worker ordering (reusing np_lanes_pure.h Placement & Turns).
//
// In Direct Netplay (doa4::np::Active()), np_det_workers.cpp runs Mode 4 ("lanes") so the 20 lane
// workers (sound, 11 stage workers, 4 morphs, 4 model workers) run in deterministic lane order and
// never run beside the main thread. In DOA ONLINE (doa4::np::Active() == false), worker ordering
// was previously off (mode 0), leaving the 25 job workers racing with each other and with the main
// thread on kSceneMt (0x8357B5C0) and stage-light timers -- the same race documented in
// np_det_workers.cpp as causing Tag fights to diverge ~1 in 3 runs, compounded by
// ResyncSceneGenerator (custom_sync=1) running inside frame_RunFiberTaskTable while Worker 0 ran.
//
// RpoWorkerSync records the 25 workers' boot-time creation order and first SignalObjectAndWait
// handles (without touching Direct Netplay's Mode() once-flag), arms once Placement matches s6v1,
// and latches round_active_ cleanly on the main thread at the top of each frame (before the five
// start events, while all 25 workers are parked in SignalObjectAndWait) iff inside a DOA ONLINE
// room. Unlike Direct Netplay Mode 4, any timeout or skipped mid-event cleanly stands down for the
// rest of that round instead of aborting the process.

#pragma once

#include <algorithm>
#include <array>
#include <atomic>
#include <chrono>
#include <condition_variable>
#include <cstdint>
#include <mutex>
#include <string>
#include <vector>

#include "np_lanes_pure.h"

namespace doa4::np::rpo_workers {

inline bool IsJobWorkerEntry(uint32_t entry) {
  for (int w = 0; w < lanes::kWorkers; ++w) {
    if (lanes::kEntryOf[w] == entry) return true;
  }
  return false;
}

inline int LaneOfWorker(int w) {
  for (int l = 0; l < lanes::kLanes; ++l) {
    for (int k = 0; k < lanes::kLaneLen[l]; ++k) {
      if (lanes::kLane[l][k] == w) return l;
    }
  }
  return -1;
}

inline int NextInLane(int w) {
  for (int l = 0; l < lanes::kLanes; ++l) {
    for (int k = 0; k + 1 < lanes::kLaneLen[l]; ++k) {
      if (lanes::kLane[l][k] == w) return lanes::kLane[l][k + 1];
    }
  }
  return -1;
}

class Controller {
 public:
  // Boot-time registration of a job worker thread (creation order = rank 0..24).
  // Returns false if a 26th worker or duplicate tid appears (stands the controller down).
  bool RegisterCreated(uint32_t entry, uint32_t tid) {
    if (!IsJobWorkerEntry(entry) || tid == 0) return true;
    std::lock_guard lk(mu_);
    if (broken_) return false;
    if (std::find(tids_.begin(), tids_.end(), tid) != tids_.end()) {
      broken_ = true;
      mismatch_ = "duplicate worker thread id";
      return false;
    }
    if (int(tids_.size()) >= lanes::kWorkers) {
      broken_ = true;
      mismatch_ = "more than 25 job workers created";
      return false;
    }
    tids_.push_back(tid);
    return true;
  }

  // Called on each worker's first SignalObjectAndWait (outside Direct Netplay).
  // Returns the worker's rank (0..24), or -1 if unranked / broken.
  // Sets *just_armed = true on the 25th worker if placement matched s6v1, or *just_failed = true on mismatch.
  int PlaceWorker(uint32_t tid, uint32_t entry, uint32_t done, uint32_t wait,
                  const uint32_t pool_starts[lanes::kChains], bool* just_armed = nullptr,
                  bool* just_failed = nullptr) {
    if (just_armed) *just_armed = false;
    if (just_failed) *just_failed = false;
    std::lock_guard lk(mu_);
    if (broken_ || tid == 0) return -1;
    const auto it = std::find(tids_.begin(), tids_.end(), tid);
    if (it == tids_.end()) return -1;
    const int rank = int(it - tids_.begin());
    place_.Set(rank, entry, done, wait);
    if (!armed_ && place_.Complete()) {
      place_.Resolve(pool_starts);
      const char* err = place_.Mismatch();
      if (err == nullptr) {
        armed_ = true;
        if (just_armed) *just_armed = true;
      } else {
        broken_ = true;
        mismatch_ = err;
        if (just_failed) *just_failed = true;
      }
    }
    return rank;
  }

  // Main thread at the first start event (0x824F48AC, pool+20), before waking any worker.
  // Latches round_active_ for this entire frame.
  bool BeginRound(bool want_active) {
    std::lock_guard lk(mu_);
    if (want_active && armed_ && !broken_ && !stopped_) {
      ++round_id_;
      round_active_ = true;
      mid_reached_ = false;
      turns_.FrameReset();
      turns_.MainWaiting(true);
      ++rounds_active_;
      return true;
    }
    round_active_ = false;
    return false;
  }

  // Main thread after setting the fifth start event (0x824F48AC, pool+36).
  // Waits until pre-mid work (Worker 0) is done and chains are parked on mid or held by lanes.
  bool MainWaitFirst(std::chrono::milliseconds timeout) {
    std::unique_lock lk(mu_);
    if (!round_active_ || stopped_) return true;
    turns_.MainWaiting(true);
    main_waiting_ = true;
    main_waiting_second_ = false;
    const bool ok = main_cv_.wait_for(lk, timeout, [this] {
      return !round_active_ || stopped_ || turns_.FirstWaitReady();
    });
    main_waiting_ = false;
    turns_.MainWaiting(false);
    if (!ok && round_active_ && !stopped_) {
      AbortRoundLocked();
      ++timeouts_;
      return false;
    }
    return true;
  }

  // Main thread immediately before setting the mid event (0x824F491C).
  void MainReachedMid() {
    std::lock_guard lk(mu_);
    if (!round_active_ || stopped_) return;
    mid_reached_ = true;
    turns_.MainReachedMid();
    turns_.MainWaiting(true);
  }

  // Main thread immediately after setting the mid event (0x824F491C).
  // Waits until all 20 lane workers have finished this frame (free cloth workers 20..24 may still run).
  bool MainWaitSecond(std::chrono::milliseconds timeout) {
    std::unique_lock lk(mu_);
    if (!round_active_ || stopped_) return true;
    turns_.MainWaiting(true);
    main_waiting_ = true;
    main_waiting_second_ = true;
    const bool ok = main_cv_.wait_for(lk, timeout, [this] {
      return !round_active_ || stopped_ || turns_.SecondWaitReady();
    });
    main_waiting_ = false;
    turns_.MainWaiting(false);
    if (!ok && round_active_ && !stopped_) {
      AbortRoundLocked();
      ++timeouts_;
      return false;
    }
    return true;
  }

  // Main thread immediately before WaitForMultipleObjects join (0x824F4AE8).
  // If this frame skipped the mid event (e.g. a menu/load path), release any lane-held workers so join cannot deadlock.
  void MainBeforeJoin() {
    std::lock_guard lk(mu_);
    if (!round_active_) return;
    if (!mid_reached_ || !turns_.SecondWaitReady()) {
      AbortRoundLocked();
    }
  }

  // Main thread immediately after WaitForMultipleObjects join returns (all 25 workers are back in SignalObjectAndWait).
  void MainAfterJoin() {
    std::lock_guard lk(mu_);
    if (round_active_) {
      if (turns_.MaxLaneBesideMain() > max_lane_beside_main_) {
        max_lane_beside_main_ = turns_.MaxLaneBesideMain();
      }
    }
    round_active_ = false;
  }

  // Worker right after SignalObjectAndWait returns.
  // If this round is active, waits for the worker's lane turn (free workers never wait), begins its section,
  // stores the round id into *out_round_id, and returns true.
  // Returns false when inactive, stopped, or on safety timeout (caller runs unthrottled without calling End).
  bool WorkerWake(int rank, std::chrono::milliseconds timeout, uint64_t* out_round_id) {
    if (out_round_id) *out_round_id = 0;
    if (rank < 0 || rank >= lanes::kWorkers) return false;
    std::unique_lock lk(mu_);
    if (!round_active_ || stopped_) return false;
    const int lane = LaneOfWorker(rank);
    if (lane >= 0 && !turns_.MayRun(rank)) {
      worker_waiting_[rank] = true;
      const bool ok = worker_cv_[rank].wait_for(lk, timeout, [this, rank] {
        return !round_active_ || stopped_ || turns_.MayRun(rank);
      });
      worker_waiting_[rank] = false;
      if (!round_active_ || stopped_) return false;
      if (!ok) {
        AbortRoundLocked();
        ++timeouts_;
        return false;
      }
    }
    turns_.Begin(rank);
    if (out_round_id) *out_round_id = round_id_;
    return true;
  }

  // Worker right before WaitForSingleObject(pool+60).
  void WorkerMidWaitBegin(int rank, uint64_t active_round) {
    if (rank < 0 || rank >= lanes::kWorkers || active_round == 0) return;
    bool wake_main = false;
    {
      std::lock_guard lk(mu_);
      if (!round_active_ || active_round != round_id_) return;
      turns_.MidWaitBegin(rank);
      wake_main = main_waiting_ && !main_waiting_second_ && turns_.FirstWaitReady();
    }
    if (wake_main) main_cv_.notify_one();
  }

  // Worker right after WaitForSingleObject(pool+60).
  void WorkerMidWaitEnd(int rank, uint64_t active_round) {
    if (rank < 0 || rank >= lanes::kWorkers || active_round == 0) return;
    std::lock_guard lk(mu_);
    if (!round_active_ || active_round != round_id_) return;
    turns_.MidWaitEnd(rank);
  }

  // Worker right before its next SignalObjectAndWait.
  void WorkerEnd(int rank, uint64_t active_round) {
    if (rank < 0 || rank >= lanes::kWorkers || active_round == 0) return;
    int wake_next = -1;
    bool wake_main = false;
    {
      std::lock_guard lk(mu_);
      if (!round_active_ || active_round != round_id_) return;
      turns_.End(rank);
      const int next = NextInLane(rank);
      if (next >= 0 && worker_waiting_[next]) wake_next = next;
      wake_main = main_waiting_ && (main_waiting_second_ ? turns_.SecondWaitReady() : turns_.FirstWaitReady());
    }
    if (wake_next >= 0) worker_cv_[wake_next].notify_one();
    if (wake_main) main_cv_.notify_one();
  }

  // Shutdown: wakes all waiters cleanly.
  void Stop() {
    std::lock_guard lk(mu_);
    stopped_ = true;
    AbortRoundLocked();
  }

  bool Armed() const {
    std::lock_guard lk(mu_);
    return armed_ && !broken_;
  }
  bool Broken() const {
    std::lock_guard lk(mu_);
    return broken_;
  }
  bool RoundActive() const {
    std::lock_guard lk(mu_);
    return round_active_;
  }
  std::string Mismatch() const {
    std::lock_guard lk(mu_);
    return mismatch_;
  }
  uint64_t RoundsActive() const {
    std::lock_guard lk(mu_);
    return rounds_active_;
  }
  uint64_t Timeouts() const {
    std::lock_guard lk(mu_);
    return timeouts_;
  }
  int MaxLaneBesideMain() const {
    std::lock_guard lk(mu_);
    return max_lane_beside_main_;
  }

 private:
  void AbortRoundLocked() {
    round_active_ = false;
    for (int w = 0; w < lanes::kWorkers; ++w) {
      if (worker_waiting_[w]) worker_cv_[w].notify_one();
    }
    main_cv_.notify_all();
  }

  mutable std::mutex mu_;
  std::condition_variable worker_cv_[lanes::kWorkers];
  std::condition_variable main_cv_;
  bool worker_waiting_[lanes::kWorkers] = {};
  bool main_waiting_ = false;
  bool main_waiting_second_ = false;
  std::vector<uint32_t> tids_;
  lanes::Placement place_;
  lanes::Turns turns_;
  bool armed_ = false;
  bool broken_ = false;
  bool stopped_ = false;
  bool round_active_ = false;
  bool mid_reached_ = false;
  uint64_t round_id_ = 0;
  uint64_t rounds_active_ = 0;
  uint64_t timeouts_ = 0;
  int max_lane_beside_main_ = 0;
  std::string mismatch_;
};

}  // namespace doa4::np::rpo_workers
