// ParkOthers (rollback savestate core, Stage 3, T14; design 6.6; plan R-16, R-17 2, interfaces :1329-1331; brief
// t14-brief.md P4, ledger R182-R183): before a save, the caller (the main thread, at the cut) waits until every other
// game thread is parked in a counted wait, with a ceiling. Rollback target only (dead_or_alive_4_rb).
//
// The loop is the model of tarball/doa4-recomp runtime/netplay/frame.cpp WaitForGameThreads (GPL-3.0, commit 6f21122):
// take the census; if a thread still runs, the first 64 waits call SwitchToThread and the later ones Sleep(1), until
// the steady clock says the limit has passed.
//
// ParkOthers is pure: the census, the clock and the caller's id come in as parameters (a host test drives it with a
// fake census and a fake clock: tests/host/run_rb_park_test.bat). ParkOthersNow (rb_park_glue.cpp) binds the real
// ones: rex::savestate::ThreadCensus, SwitchToThread / Sleep(1) / std::chrono::steady_clock, the calling XThread's id.
// Its caller (T15) calls it outside the global critical region (the census takes it) and holding no host lock that a
// parked thread needs to leave its wait.

#pragma once

#include <cstddef>
#include <cstdint>

#include <rex/savestate.h>

namespace doa4::rb {

// The clock seam. yield: give the processor away once (SwitchToThread); sleep_1ms: sleep about one millisecond
// (Sleep(1)); now_us: a monotonic clock in microseconds (std::chrono::steady_clock).
struct ParkClock {
  void (*yield)();
  void (*sleep_1ms)();
  uint64_t (*now_us)();
};

// The census seam (the planned signature widened, brief P4): take(rows, cap, &ended, ctx) writes at most cap rows and
// returns the number of threads listed (above cap when rows was too small), with *ended = the threads left out as
// ended (ThreadCensus's ended_left_out). The real one is rex::savestate::ThreadCensus (ctx unused).
struct ParkCensus {
  size_t (*take)(rex::savestate::ThreadRow* rows, size_t cap, size_t* ended, void* ctx);
  void* ctx;
};

enum class Park : uint8_t {
  kParked,    // every row but the caller's and the kind 3 rows is at depth 1 or more
  kTimeout,   // some kind 1 or 2 row was still at depth 0 at the first clock reading at or past start + the ceiling
  kUnlisted,  // a kind 0 (or other unknown kind) row alive (R-17 2), or more rows listed than *n could hold
};

inline constexpr uint32_t kParkYields = 64;           // waits 0-63 yield, the later ones sleep (their model's 64)
// The ceiling is a time, not a count (R-16, recon Q10.8): with the host test's fake clock (2 ms a sleep, 0 a yield)
// it is the 64 yields and then 25 sleeps (Step 2 (c)); with the real Sleep(1) at the default 15.6 ms timer tick it is
// 3 to 4 sleeps, and about 25 to 50 with a 1 ms timer (SDL's, census S2; m4 measured 1.0 to 3.0 ms a sleep, B1).
inline constexpr uint64_t kParkCeilingUs = 50000;
inline constexpr size_t kParkIdsKept = 8;

// What one ParkOthers call did (the stats seam, brief P4).
struct ParkStats {
  uint32_t polls;    // census takes
  uint32_t yields;   // yield calls
  uint32_t sleeps;   // sleep_1ms calls
  uint64_t waited_us;  // the time waited: kTimeout the reading that ended it, kParked after a wait one more reading
                       // (minus the start reading); 0 when the first census already answered
  size_t ended;      // the last census's ended threads (left out, T9f)
  bool overflow;     // the last census listed more threads than *n could hold (then kUnlisted)
  uint32_t unlisted_id;  // kUnlisted for a kind 0 row: its id (the first such row); 0 otherwise
  uint32_t unparked;     // the kind 1 and 2 rows (not the caller) at depth 0 in the last census
  uint32_t unparked_ids[kParkIdsKept];  // the first kParkIdsKept of them, in census order (kTimeout: still running)
};

// rows: room for *n rows on entry; on return *n = the rows of the LAST census written there (the caller's own row
// included), at most the entry's *n. stats may be null. Per census, row by row: the caller's id is skipped (whatever
// its kind and depth); kind 3 is never waited for; kind 1 and 2 count as parked at depth >= 1; any other kind (0) gives
// kUnlisted at once. The census comes BEFORE the clock reading, so a thread that parks by the last census before the
// ceiling counts as parked. No lock of its own; any thread; it calls only its parameters.
Park ParkOthers(uint32_t caller_id, const ParkClock& clock, const ParkCensus& census, rex::savestate::ThreadRow* rows,
                size_t* n, ParkStats* stats);

// rb_park_glue.cpp (the rollback exe only): ParkOthers with the real census, the real clock and the calling thread's
// XThread id (0 on a thread with no XThread: it has no row, so no row is skipped).
Park ParkOthersNow(rex::savestate::ThreadRow* rows, size_t* n, ParkStats* stats);

// Pure predicate (rb_park.cpp): true when any kind-2 thread is in a transient mid-work wait where taking or
// loading a savestate cut would spuriously fail kSitesDiffer:
//  - host kind-2 workers (audio_worker / xma_decoder, start == 0) inside a brief guest callback (site != 0 || lr != 0);
//  - guest CRI sound threads (0x829C96B0, 0x829BC8F8, 0x829BC980, 0x829BC458) momentarily blocked inside
//    sub_829C8E70 -> RtlEnterCriticalSection (lr == 0x829C8E94) instead of their steady-state idle wait.
bool AnyKind2InTransientWait(const rex::savestate::ThreadRow* rows, size_t count);

// rb_park_glue.cpp: yields briefly (up to 5 ms) outside CutBegin until AnyKind2InTransientWait is false.
// Prevents kSitesDiffer when rex_audio_lockstep is off.
void WaitHostKind2Idle();

}  // namespace doa4::rb
