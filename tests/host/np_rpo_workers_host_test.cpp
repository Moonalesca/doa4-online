// Host tests for DOA ONLINE job-worker lane synchronization (src/net/np_rpo_workers_pure.h).
// Tests boot placement, full 25-thread concurrent rounds matching the s6v1 chain/lane table,
// zero lane workers beside main invariant, toggling active on/off across frames, skipped mid-event
// release before join, safety timeout stand-down, and clean shutdown.

#include <atomic>
#include <chrono>
#include <condition_variable>
#include <cstdio>
#include <mutex>
#include <thread>
#include <vector>

#include "../../src/net/np_rpo_workers_pure.h"

using namespace doa4::np;
using namespace doa4::np::rpo_workers;

namespace {

int g_checks = 0;
int g_fails = 0;

void Check(bool cond, const char* msg, int line) {
  ++g_checks;
  if (!cond) {
    ++g_fails;
    std::fprintf(stderr, "FAIL line %d: %s\n", line, msg);
  }
}

#define CHECK(c) Check((c), #c, __LINE__)

struct FakeEvent {
  std::mutex mu;
  std::condition_variable cv;
  bool set = false;
  void Set() {
    {
      std::lock_guard lk(mu);
      set = true;
    }
    cv.notify_all();
  }
  void Reset() {
    std::lock_guard lk(mu);
    set = false;
  }
  void WaitAutoReset() {
    std::unique_lock lk(mu);
    cv.wait(lk, [this] { return set; });
    set = false;
  }
  void WaitManual() {
    std::unique_lock lk(mu);
    cv.wait(lk, [this] { return set; });
  }
};

// Build synthetic handles matching s6v1 chains: start[c] = 0x100 + c, done[w] = 0x200 + w.
void MakeS6v1Handles(uint32_t starts[lanes::kChains], uint32_t done[lanes::kWorkers],
                     uint32_t wait[lanes::kWorkers]) {
  for (int c = 0; c < lanes::kChains; ++c) starts[c] = 0x100u + uint32_t(c);
  for (int w = 0; w < lanes::kWorkers; ++w) done[w] = 0x200u + uint32_t(w);
  for (int c = 0; c < lanes::kChains; ++c) {
    for (int p = 0; p < lanes::kChainLen[c]; ++p) {
      const int w = lanes::kChain[c][p];
      wait[w] = (p == 0) ? starts[c] : done[lanes::kChain[c][p - 1]];
    }
  }
}

void ArmController(Controller& ctl) {
  uint32_t starts[lanes::kChains], done[lanes::kWorkers], wait[lanes::kWorkers];
  MakeS6v1Handles(starts, done, wait);
  for (int w = 0; w < lanes::kWorkers; ++w) {
    CHECK(ctl.RegisterCreated(lanes::kEntryOf[w], uint32_t(1000 + w)));
  }
  for (int w = 0; w < lanes::kWorkers; ++w) {
    bool armed = false, failed = false;
    const int rank = ctl.PlaceWorker(uint32_t(1000 + w), lanes::kEntryOf[w], done[w], wait[w], starts, &armed, &failed);
    CHECK(rank == w);
    CHECK(!failed);
    CHECK(armed == (w == lanes::kWorkers - 1));
  }
  CHECK(ctl.Armed());
  CHECK(!ctl.Broken());
}

void TestPlacementAndRejection() {
  Controller ctl;
  uint32_t starts[lanes::kChains], done[lanes::kWorkers], wait[lanes::kWorkers];
  MakeS6v1Handles(starts, done, wait);
  // Non-worker thread entries are ignored cleanly.
  CHECK(ctl.RegisterCreated(0x82000000u, 9999));
  CHECK(!ctl.Armed());
  CHECK(!ctl.Broken());

  // Arm normally.
  ArmController(ctl);

  // 26th worker marks broken.
  CHECK(!ctl.RegisterCreated(lanes::kEntryOf[0], 2000));
  CHECK(ctl.Broken());
  CHECK(!ctl.Armed());
  CHECK(!ctl.BeginRound(true));

  // Mismatched handles reject cleanly.
  Controller bad;
  for (int w = 0; w < lanes::kWorkers; ++w) {
    CHECK(bad.RegisterCreated(lanes::kEntryOf[w], uint32_t(1000 + w)));
  }
  std::swap(wait[0], wait[2]);  // break chain 0 / chain 1 heads
  bool saw_fail = false;
  for (int w = 0; w < lanes::kWorkers; ++w) {
    bool armed = false, failed = false;
    bad.PlaceWorker(uint32_t(1000 + w), lanes::kEntryOf[w], done[w], wait[w], starts, &armed, &failed);
    CHECK(!armed);
    if (failed) saw_fail = true;
  }
  CHECK(saw_fail);
  CHECK(bad.Broken());
  CHECK(!bad.Armed());
}

void TestFull25ThreadSimulation() {
  Controller ctl;
  ArmController(ctl);

  FakeEvent start_ev[lanes::kChains];
  FakeEvent done_ev[lanes::kWorkers];
  FakeEvent mid_ev;
  std::atomic<bool> quit{false};

  // Track exact lane execution order and verify zero lane workers overlap with main's update halves.
  std::atomic<int> lane_running[lanes::kLanes] = {0, 0};
  std::atomic<bool> main_running_work{false};
  std::atomic<int> overlap_with_main{0};
  std::atomic<int> overlap_in_lane{0};
  std::mutex order_mu;
  std::vector<int> lane_order[lanes::kLanes];

  std::atomic<int> ready_count{0};
  std::vector<std::thread> threads;
  threads.reserve(lanes::kWorkers);
  for (int w = 0; w < lanes::kWorkers; ++w) {
    threads.emplace_back([&, w] {
      // Determine which event this worker waits on (start_ev[c] for chain head, else done_ev[prev]).
      FakeEvent* wait_ev = nullptr;
      for (int c = 0; c < lanes::kChains; ++c) {
        for (int p = 0; p < lanes::kChainLen[c]; ++p) {
          if (lanes::kChain[c][p] == w) {
            wait_ev = (p == 0) ? &start_ev[c] : &done_ev[lanes::kChain[c][p - 1]];
          }
        }
      }
      const int lane = LaneOfWorker(w);
      uint64_t active_round = 0;
      ready_count.fetch_add(1, std::memory_order_release);
      while (true) {
        wait_ev->WaitAutoReset();
        if (quit.load(std::memory_order_acquire)) break;

        ctl.WorkerWake(w, std::chrono::milliseconds(2000), &active_round);

        // Workers 1..24 wait on mid event before doing their work (just like DOA4).
        if (w >= 1) {
          if (active_round != 0) ctl.WorkerMidWaitBegin(w, active_round);
          mid_ev.WaitManual();
          if (active_round != 0) ctl.WorkerMidWaitEnd(w, active_round);
        }

        if (active_round != 0 && lane >= 0) {
          if (main_running_work.load(std::memory_order_acquire)) {
            overlap_with_main.fetch_add(1, std::memory_order_relaxed);
          }
          if (lane_running[lane].fetch_add(1, std::memory_order_acq_rel) != 0) {
            overlap_in_lane.fetch_add(1, std::memory_order_relaxed);
          }
          {
            std::lock_guard lk(order_mu);
            lane_order[lane].push_back(w);
          }
          std::this_thread::yield();
          lane_running[lane].fetch_sub(1, std::memory_order_acq_rel);
        } else {
          std::this_thread::yield();
        }

        if (active_round != 0) {
          ctl.WorkerEnd(w, active_round);
          active_round = 0;
        }
        done_ev[w].Set();
      }
    });
  }

  // Wait for all 25 workers to reach their initial idle wait.
  while (ready_count.load(std::memory_order_acquire) < lanes::kWorkers) {
    std::this_thread::yield();
  }

  const int chain_tails[lanes::kChains] = {20, 21, 22, 23, 24};
  constexpr int kFrames = 60;
  for (int f = 0; f < kFrames; ++f) {
    // Toggle room active: frames 0..9 off, 10..44 on, 45..49 off, 50..59 on.
    const bool in_room = (f >= 10 && f < 45) || (f >= 50);
    // On frame 25, simulate a skipped mid-event scene transition to prove MainBeforeJoin releases cleanly.
    const bool skip_mid = (f == 25);

    {
      std::lock_guard lk(order_mu);
      lane_order[0].clear();
      lane_order[1].clear();
    }

    mid_ev.Reset();
    const bool active = ctl.BeginRound(in_room);
    CHECK(active == in_room);

    for (int c = 0; c < lanes::kChains; ++c) start_ev[c].Set();
    CHECK(ctl.MainWaitFirst(std::chrono::milliseconds(2000)));

    // Simulate frame_RunFiberTaskTable() (including ResyncSceneGenerator).
    main_running_work.store(true, std::memory_order_release);
    std::this_thread::yield();
    main_running_work.store(false, std::memory_order_release);

    if (!skip_mid) {
      ctl.MainReachedMid();
      mid_ev.Set();
      CHECK(ctl.MainWaitSecond(std::chrono::milliseconds(2000)));

      // Simulate post-mid main update (stage_RunFrameCallback, sub_82566920, etc.).
      main_running_work.store(true, std::memory_order_release);
      std::this_thread::yield();
      main_running_work.store(false, std::memory_order_release);
    } else {
      // Skipped mid: release any lane-held workers before setting mid_ev so threads can reach join.
      ctl.MainBeforeJoin();
      mid_ev.Set();
    }

    ctl.MainBeforeJoin();
    for (int c = 0; c < lanes::kChains; ++c) done_ev[chain_tails[c]].WaitAutoReset();
    ctl.MainAfterJoin();

    if (active && !skip_mid) {
      std::lock_guard lk(order_mu);
      CHECK(int(lane_order[0].size()) == lanes::kLaneLen[0]);
      CHECK(int(lane_order[1].size()) == lanes::kLaneLen[1]);
      for (int i = 0; i < lanes::kLaneLen[0] && i < int(lane_order[0].size()); ++i) {
        CHECK(lane_order[0][i] == lanes::kLane[0][i]);
      }
      for (int i = 0; i < lanes::kLaneLen[1] && i < int(lane_order[1].size()); ++i) {
        CHECK(lane_order[1][i] == lanes::kLane[1][i]);
      }
    }
  }

  CHECK(overlap_with_main.load() == 0);
  CHECK(overlap_in_lane.load() == 0);
  CHECK(ctl.MaxLaneBesideMain() == 0);
  CHECK(ctl.Timeouts() == 0);
  CHECK(ctl.RoundsActive() == 45);

  quit.store(true, std::memory_order_release);
  ctl.Stop();
  mid_ev.Set();
  for (int c = 0; c < lanes::kChains; ++c) start_ev[c].Set();
  for (int w = 0; w < lanes::kWorkers; ++w) done_ev[w].Set();
  for (auto& t : threads) t.join();
}

void TestTimeoutStandsDownWithoutDeadlock() {
  Controller ctl;
  ArmController(ctl);
  CHECK(ctl.BeginRound(true));
  // No workers run: MainWaitFirst must time out cleanly and stand down the round.
  CHECK(!ctl.MainWaitFirst(std::chrono::milliseconds(10)));
  CHECK(!ctl.RoundActive());
  CHECK(ctl.Timeouts() == 1);
  // Subsequent worker wake sees inactive round and returns immediately.
  uint64_t rid = 99;
  CHECK(!ctl.WorkerWake(2, std::chrono::milliseconds(10), &rid));
  CHECK(rid == 0);
  ctl.MainAfterJoin();

  // Next round works normally again.
  CHECK(ctl.BeginRound(true));
  CHECK(ctl.RoundActive());
  ctl.Stop();
  CHECK(!ctl.RoundActive());
}

}  // namespace

int main() {
  TestPlacementAndRejection();
  TestFull25ThreadSimulation();
  TestTimeoutStandsDownWithoutDeadlock();
  std::printf("%s: %d checks, %d failures\n", g_fails ? "FAILED" : "PASSED", g_checks, g_fails);
  return g_fails == 0 ? 0 : 1;
}
