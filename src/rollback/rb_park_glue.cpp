// The park's glue (rollback savestate core, Stage 3, T14; brief t14-brief.md P1, P4). Rollback target only
// (dead_or_alive_4_rb). ParkOthersNow binds the pure ParkOthers (rb_park.h) to the exe: the SDK's thread census, the
// host clock (their model's SwitchToThread, Sleep(1) and std::chrono::steady_clock: tarball/doa4-recomp
// runtime/netplay/frame.cpp, GPL-3.0, commit 6f21122) and the calling thread's XThread id. Its caller (since T15): the
// driver's cut, through DriverOps::park_others (rb_driver_glue.cpp binds it), outside the global critical region
// (ThreadCensus takes it) and holding no lock of ours.
// What no host test shows (wiring, judged by T15g's runs): the census rows of real threads and their depth from the
// game's wait sites (DOA4_RB_WAIT, rb_wait.h), the real clock's sleep length.

#include "rollback/rb_park.h"

#include <chrono>
#include <cstddef>
#include <cstdint>
#include <thread>

#if defined(_WIN32)
#ifndef NOMINMAX
#define NOMINMAX
#endif
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>
#endif

#include <rex/kernel/object/kernel_thread.h>
#include <rex/kernel/savestate_glue.h>
#include <rex/logging/log_category.h>
#include <rex/savestate.h>

namespace doa4::rb {

namespace {

void HostYield() {
#if defined(_WIN32)
  SwitchToThread();
#else
  std::this_thread::yield();
#endif
}

void HostSleep1ms() {
#if defined(_WIN32)
  Sleep(1);
#else
  std::this_thread::sleep_for(std::chrono::milliseconds(1));
#endif
}

uint64_t HostNowUs() {
  return uint64_t(
      std::chrono::duration_cast<std::chrono::microseconds>(std::chrono::steady_clock::now().time_since_epoch())
          .count());
}

size_t SdkCensus(rex::savestate::ThreadRow* rows, size_t cap, size_t* ended, void*) {
  const size_t n = rex::savestate::ThreadCensusNoHash(rows, cap, ended);
  const size_t count = n < cap ? n : cap;
  for (size_t i = 0; i < count; ++i) {
    // DOA ONLINE Xbox Live / XHV voice threads (sub_829B0A68 event waiter on 0x82F6C910;
    // sub_829A1F18 10ms XNotifyGetNext / XamVoiceHeadsetPresent poller): created only in DOA ONLINE,
    // operate strictly outside rb_data_owners.inc and game heap, and never touch gameplay state during fights.
    // Classify as kind 3 (free-running) so lobby rollback cuts stay loadable.
    if (rows[i].kind == 0 && (rows[i].start == 0x829B0A68u || rows[i].start == 0x829A1F18u)) {
      rows[i].kind = 3;
    }
  }
  return n;
}

bool AnyHostKind2InGuest(const rex::savestate::ThreadRow* rows, size_t count) {
  for (size_t i = 0; i < count; ++i) {
    if (rows[i].kind == 2 && rows[i].start == 0 && (rows[i].lr != 0 || rows[i].site != 0)) {
      return true;
    }
  }
  return false;
}

}  // namespace

void WaitHostKind2Idle() {
  constexpr size_t kCap = 64;
  rex::savestate::ThreadRow rows[kCap];
  const uint64_t t0 = HostNowUs();
  for (uint32_t iter = 0; iter < 512; ++iter) {
    size_t ended = 0;
    const size_t n = rex::savestate::ThreadCensusNoHash(rows, kCap, &ended);
    const size_t count = n < kCap ? n : kCap;
    if (!AnyHostKind2InGuest(rows, count)) return;
    if (HostNowUs() - t0 >= 5000u) return;
    if (iter < 64) {
      HostYield();
    } else {
      HostSleep1ms();
    }
  }
}

Park ParkOthersNow(rex::savestate::ThreadRow* rows, size_t* n, ParkStats* stats) {
  uint32_t caller = 0;
  if (rex::kernel::KernelThread::IsInThread()) {
    if (rex::kernel::KernelThread* const thread = rex::kernel::KernelThread::GetCallingThread())
      caller = thread->GetThreadID();
  }
  const size_t cap = n != nullptr ? *n : 0;
  static constexpr ParkClock kClock{&HostYield, &HostSleep1ms, &HostNowUs};
  static constexpr ParkCensus kCensus{&SdkCensus, nullptr};
  Park result = ParkOthers(caller, kClock, kCensus, rows, n, stats);
  // When rex_audio_lockstep is off (DOA ONLINE lobby rollback), a host kind-2 worker (audio_worker / xma_decoder)
  // can enter a ~50 us guest callback right before CutBegin and get gated at depth=1 with lr != 0. Release CutEnd,
  // let the callback finish (~50 us), re-acquire CutBegin, and re-park so every cut & load sees lr == 0.
  for (int retry = 0;
       retry < 4 && result == Park::kParked && rows != nullptr && n != nullptr && AnyHostKind2InGuest(rows, *n);
       ++retry) {
    rex::savestate::CutEnd();
    WaitHostKind2Idle();
    if (!rex::savestate::CutBegin()) return Park::kTimeout;
    *n = cap;
    result = ParkOthers(caller, kClock, kCensus, rows, n, stats);
  }
  if (result == Park::kUnlisted && rows != nullptr && n != nullptr) {
    static uint32_t logged_unlisted = 0;
    if (logged_unlisted < 8) {
      ++logged_unlisted;
      const uint32_t uid = stats ? stats->unlisted_id : 0u;
      for (size_t i = 0; i < *n; ++i) {
        if ((uid != 0 && rows[i].id == uid) || (uid == 0 && rows[i].kind == 0)) {
          REXLOG_WARN("[rb] park unlisted thread: id={} start={:08X} lr={:08X} depth={} kind={} overflow={}",
                      rows[i].id, rows[i].start, rows[i].lr, rows[i].depth, unsigned(rows[i].kind),
                      (stats && stats->overflow) ? 1 : 0);
          break;
        }
      }
    }
  }
  if (result == Park::kParked && rows != nullptr && n != nullptr && *n > 0) {
    rex::savestate::FillThreadHashes(rows, *n);
  }
  return result;
}

}  // namespace doa4::rb
