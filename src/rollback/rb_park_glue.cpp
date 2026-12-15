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
  return rex::savestate::ThreadCensusNoHash(rows, cap, ended);
}

}  // namespace

Park ParkOthersNow(rex::savestate::ThreadRow* rows, size_t* n, ParkStats* stats) {
  uint32_t caller = 0;
  if (rex::kernel::KernelThread::IsInThread()) {
    if (rex::kernel::KernelThread* const thread = rex::kernel::KernelThread::GetCallingThread())
      caller = thread->GetThreadID();
  }
  static constexpr ParkClock kClock{&HostYield, &HostSleep1ms, &HostNowUs};
  static constexpr ParkCensus kCensus{&SdkCensus, nullptr};
  const Park result = ParkOthers(caller, kClock, kCensus, rows, n, stats);
  if (result == Park::kParked && rows != nullptr && n != nullptr && *n > 0) {
    rex::savestate::FillThreadHashes(rows, *n);
  }
  return result;
}

}  // namespace doa4::rb
