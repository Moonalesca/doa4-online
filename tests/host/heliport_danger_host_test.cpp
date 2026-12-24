// Host tests for Tritower Heliport (Stage 0x25) electric-rope dangerzone SFX relay (doa4_heliport_danger.h).

#include <atomic>
#include <chrono>
#include <cstdint>
#include <cstdio>
#include <thread>

#include "../../src/doa4_heliport_danger.h"

namespace hd = doa4::heliport_danger;

namespace {

int g_checks = 0;
int g_failures = 0;

void Check(bool cond, const char* expr, int line) {
  ++g_checks;
  if (!cond) {
    std::printf("FAIL line %d: %s\n", line, expr);
    ++g_failures;
  }
}

#define CHECK(expr) Check((expr), #expr, __LINE__)

// Faithful model of the two guest words at 0x831A6B70 (P1) and 0x831A6B74 (P2) plus the
// two consumers: worker #10 sub_825FFB30(stage, 3) and main-thread sub_825FB828.
struct SimHeliport {
  std::atomic<uint32_t> flag0{0};
  std::atomic<uint32_t> flag1{0};
  int worker_sparks_fired = 0;
  int sfx_hel_danger_fired = 0;
  int sfx_flash_only_drops = 0;  // entry saw nonzero, sub_825ED4F8 saw 0 (mid-call race)

  // Models sub_825FFB30(stage, pass): pass 3 reads flags for spark particles (sub_825FCDF8),
  // does rope VB work, then clears both flags to 0 at 0x825FFCD0.
  void RunWorkerPass(uint32_t pass, hd::RopeHitRelay& relay) {
    if (pass == hd::kWorkerResetPass) {
      if (flag0.load(std::memory_order_relaxed) != 0 || flag1.load(std::memory_order_relaxed) != 0) {
        ++worker_sparks_fired;
      }
      flag0.store(0, std::memory_order_relaxed);
      flag1.store(0, std::memory_order_relaxed);
    }
    relay.OnWorkerPassDone(pass);
  }

  // Models sub_825FB828: reads flags at entry (0x825FB844..5C), then loops sides 0..1 and reads
  // flags a SECOND time in sub_825ED4F8 (0x825FB8E4) before calling sub_8257E060(484).
  void RunSub825FB828Raw() {
    if (flag0.load(std::memory_order_relaxed) != 0 || flag1.load(std::memory_order_relaxed) != 0) {
      bool fired = false;
      for (int side = 0; side < 2; ++side) {
        // sub_825ED4F8
        int tri = -1;
        if (flag0.load(std::memory_order_relaxed) != 0) {
          tri = 0;
        } else if (flag1.load(std::memory_order_relaxed) != 0) {
          tri = 1;
        }
        if (tri == side) {
          ++sfx_hel_danger_fired;
          fired = true;
        }
      }
      if (!fired) {
        ++sfx_flash_only_drops;
      }
    }
  }

  void RunSub825FB828Guarded(hd::RopeHitRelay& relay,
                             std::chrono::milliseconds timeout = std::chrono::milliseconds(50)) {
    const hd::Snapshot snap = relay.ConsumeBeforeSfx(timeout);
    if (!snap.restore) {
      RunSub825FB828Raw();
      return;
    }
    CHECK(!snap.timed_out);
    flag0.store(snap.flag0, std::memory_order_relaxed);
    flag1.store(snap.flag1, std::memory_order_relaxed);
    RunSub825FB828Raw();
    flag0.store(0, std::memory_order_relaxed);
    flag1.store(0, std::memory_order_relaxed);
  }
};

void TestIsHeliportActive() {
  CHECK(hd::IsHeliportActive(0u, 0x25u, 0x00u, 1u));
  CHECK(hd::IsHeliportActive(1u, 0x14u, 0x25u, 1u));
  CHECK(!hd::IsHeliportActive(0u, 0x25u, 0x00u, 0u));  // stage not active
  CHECK(!hd::IsHeliportActive(1u, 0x25u, 0x14u, 1u));  // active slot is 0x14
  CHECK(!hd::IsHeliportActive(2u, 0x25u, 0x25u, 1u));  // invalid slot
}

// Reproduces DOA ONLINE (RPO) and Direct Netplay Modes 3/4: worker #10 finishes sub_825FFB30(3)
// and clears DAT_831a6b70/74 BEFORE SetEvent(mid) returns to the main thread.
void TestDeterministicWorkerBeforeSfx() {
  hd::RopeHitRelay relay;
  SimHeliport sim;

  // P1 hits ropes
  sim.flag0.store(1);
  sim.flag1.store(0);
  relay.OnMidEvent(true, sim.flag0.load(), sim.flag1.load());
  sim.RunWorkerPass(2u, relay);
  sim.RunWorkerPass(3u, relay);  // clears flag0/flag1 before sub_825FB828!
  CHECK(sim.flag0.load() == 0u && sim.flag1.load() == 0u);
  sim.RunSub825FB828Guarded(relay);
  CHECK(sim.worker_sparks_fired == 1);
  CHECK(sim.sfx_hel_danger_fired == 1);
  CHECK(sim.sfx_flash_only_drops == 0);
  CHECK(sim.flag0.load() == 0u && sim.flag1.load() == 0u);

  // P2 hits ropes
  sim.flag0.store(0);
  sim.flag1.store(1);
  relay.OnMidEvent(true, sim.flag0.load(), sim.flag1.load());
  sim.RunWorkerPass(3u, relay);
  sim.RunSub825FB828Guarded(relay);
  CHECK(sim.worker_sparks_fired == 2);
  CHECK(sim.sfx_hel_danger_fired == 2);
  CHECK(sim.flag0.load() == 0u && sim.flag1.load() == 0u);

  // Both hit ropes simultaneously (retail sub_825ED4F8 fires once for side 0)
  sim.flag0.store(1);
  sim.flag1.store(1);
  relay.OnMidEvent(true, sim.flag0.load(), sim.flag1.load());
  sim.RunWorkerPass(3u, relay);
  sim.RunSub825FB828Guarded(relay);
  CHECK(sim.worker_sparks_fired == 3);
  CHECK(sim.sfx_hel_danger_fired == 3);
  CHECK(sim.flag0.load() == 0u && sim.flag1.load() == 0u);

  // Next frame with no rope hit must NOT replay hel_danger
  relay.OnMidEvent(true, 0u, 0u);
  sim.RunWorkerPass(3u, relay);
  sim.RunSub825FB828Guarded(relay);
  CHECK(sim.worker_sparks_fired == 3);
  CHECK(sim.sfx_hel_danger_fired == 3);
}

// Reproduces offline parallel execution: worker #10 runs on a separate OS thread concurrently
// with main thread calling sub_825FB828. Pass 2 finishing early must NOT release pass 3 wait.
void TestOfflineConcurrentWorkerRace() {
  hd::RopeHitRelay relay;
  SimHeliport sim;

  constexpr int kFrames = 200;
  for (int i = 0; i < kFrames; ++i) {
    const uint32_t f0 = (i % 2 == 0) ? 1u : 0u;
    const uint32_t f1 = (i % 2 == 1) ? 1u : 0u;
    sim.flag0.store(f0);
    sim.flag1.store(f1);

    relay.OnMidEvent(true, f0, f1);

    std::thread worker([&] {
      sim.RunWorkerPass(2u, relay);
      if ((i % 4) == 0) {
        std::this_thread::yield();
      }
      sim.RunWorkerPass(3u, relay);
    });

    if ((i % 4) == 1) {
      std::this_thread::yield();
    }
    sim.RunSub825FB828Guarded(relay);
    worker.join();
  }

  CHECK(sim.worker_sparks_fired == kFrames);
  CHECK(sim.sfx_hel_danger_fired == kFrames);
  CHECK(sim.sfx_flash_only_drops == 0);
  CHECK(sim.flag0.load() == 0u && sim.flag1.load() == 0u);
}

// A frame where sub_825FB828 was skipped (e.g., stage transition) must not leak its latch to
// the next frame's non-hit tick.
void TestStaleLatchClearedOnNextMidEvent() {
  hd::RopeHitRelay relay;
  relay.OnMidEvent(true, 1u, 0u);
  relay.OnWorkerPassDone(3u);
  // sub_825FB828 skipped this frame; next frame has no hit
  relay.OnMidEvent(true, 0u, 0u);
  const hd::Snapshot snap = relay.ConsumeBeforeSfx(std::chrono::milliseconds(50));
  CHECK(!snap.restore);
}

// Non-heliport stage must never latch even if memory words happen to be nonzero.
void TestOtherStageNeverLatches() {
  hd::RopeHitRelay relay;
  relay.OnMidEvent(false, 1u, 1u);
  const hd::Snapshot snap = relay.ConsumeBeforeSfx(std::chrono::milliseconds(50));
  CHECK(!snap.restore);
}

// Stop() must immediately unblock a main thread waiting for worker #10 during shutdown.
void TestStopUnblocksWaiter() {
  hd::RopeHitRelay relay;
  relay.OnMidEvent(true, 1u, 0u);

  std::atomic<bool> done{false};
  hd::Snapshot got{};
  std::thread main_sim([&] {
    got = relay.ConsumeBeforeSfx(std::chrono::milliseconds(2000));
    done.store(true, std::memory_order_release);
  });

  std::this_thread::sleep_for(std::chrono::milliseconds(15));
  CHECK(!done.load(std::memory_order_acquire));
  relay.Stop();
  main_sim.join();

  CHECK(done.load(std::memory_order_acquire));
  CHECK(got.restore);
  CHECK(!got.timed_out);
  CHECK(got.flag0 == 1u && got.flag1 == 0u);
}

}  // namespace

int main() {
  TestIsHeliportActive();
  TestDeterministicWorkerBeforeSfx();
  TestOfflineConcurrentWorkerRace();
  TestStaleLatchClearedOnNextMidEvent();
  TestOtherStageNeverLatches();
  TestStopUnblocksWaiter();
  if (g_failures) {
    std::printf("FAILED: %d checks, %d failures\n", g_checks, g_failures);
    return 1;
  }
  std::printf("PASSED: %d checks, 0 failures\n", g_checks);
  return 0;
}
