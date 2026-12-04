// DOA4 Online's own code (not the DOA2U import patch's): the per-model lock around DOA4's alternate-binding swap (fix 2b
// flicker, PLAN-fix2b-hair-layer-swing progress.md ruling R12).
//
// DOA4's sub_823391D0 walks a model's hair chains; for a chain with an alternate record (*(chain+100) != 0) it saves
// chain+80..96, copies the alternate record over them, calls the writer and restores them. CopyOf_sub_82338668 does the
// same swap. Two passes of sub_823391D0 for one model run on different pool threads at once; a save taken inside the
// other pass's swap window restores the alternate as the "original" and the chain stays on the alternate (the flicker).
// The wrappers of sub_823391D0 and sub_82338668 (doa4_doa2u_hooks.cpp) hold this lock for the body (sub_823391D0's
// also for its stuck check and the after-check probe) and release it before Record / RecordReset (R13: no log I/O
// under the stripes).
//
// A striped table of 16 recursive timed mutexes keyed by the chain owner (chain+104). A call takes the distinct stripes
// of all its chains' owners in ascending order. Each stripe is tried once, then waited for up to kTimeout; on a timeout
// every stripe taken is released and the caller runs the original unlocked (stand down, counted and warned once: Record
// for sub_823391D0, RecordReset for sub_82338668).
// DOA4_D2U_SWAPLOCK=off runs unlocked (the before-half in the same build). Counters are logged on the first call and
// every 3600th.
#pragma once

#include <chrono>
#include <cstdint>
#include <mutex>
#include <thread>
#include <vector>

namespace doa4::doa2u_swap_lock {

constexpr int kStripes = 16;
constexpr std::chrono::milliseconds kTimeout{100};

// The stripe of an owner address: the top 4 bits of owner * 0x9E3779B1 (32-bit multiply, wraps).
int StripeOf(uint32_t owner);
// Zero-allocation 16-bit stripe mask of owners[0..n); bit s is set when stripe s is needed.
// Strong wrapper type so brace-init like Guard({5}, timeout) still selects the std::vector<int> overload.
struct StripeMask {
  uint16_t bits = 0;
  constexpr StripeMask() = default;
  explicit constexpr StripeMask(uint16_t b) : bits(b) {}
};
StripeMask StripeMaskFor(const uint32_t* owners, int n);
// The distinct stripes of owners[0..n), ascending; n <= 0 gives an empty list.
std::vector<int> StripesFor(const uint32_t* owners, int n);

// nullptr -> true; exactly "off" -> false; anything else -> true.
bool ParseSwitch(const char* value);
// ParseSwitch(getenv("DOA4_D2U_SWAPLOCK")), read once.
bool Enabled();

// Takes the given stripes in the given order: try_lock first (a failure sets contended), then try_lock_for(timeout);
// if that fails too, every stripe already taken is released (reverse order) and locked() is false. The destructor
// releases what is held, in reverse order. An empty list is locked(). A destructor on another OS thread than the
// constructor's counts `migrated` and still releases. `migrated` sees only a guard released on another OS thread; it
// cannot see a guest fiber switch inside the region on the same thread (DOA4 runs guest fibers as Win32 fibers on
// shared host threads, doa4_app_hooks.cpp). With a recursive mutex, a second fiber on that thread would pass the
// stripe without a sign. The direct-call census found no fiber switch reachable from the body (review M1); a chain
// left on its alternate would still show in `stuck`.
class Guard {
 public:
  Guard(StripeMask stripe_mask, std::chrono::milliseconds timeout);
  Guard(const std::vector<int>& stripes, std::chrono::milliseconds timeout);
  ~Guard();
  Guard(const Guard&) = delete;
  Guard& operator=(const Guard&) = delete;
  bool locked() const { return locked_; }
  bool contended() const { return contended_; }

 private:
  void LockMask(uint16_t mask, std::chrono::milliseconds timeout);
  uint16_t held_mask_ = 0;
  bool locked_ = true;
  bool contended_ = false;
  std::thread::id thread_;
};

// The stripe mutexes, for the host test only.
std::recursive_timed_mutex& StripeMutexForTest(int stripe);

// A chain stays on its alternate when it has one and its main pattern word equals the alternate record's first word.
bool StuckOnAlternate(uint32_t alt_record, uint32_t main_pattern, uint32_t alt_pattern);

struct Counts {
  uint64_t calls, contended, timeouts, stuck, checked, migrated;  // sub_823391D0's wrapper (Record)
  uint64_t reset_calls, reset_contended, reset_timeouts;          // sub_82338668's wrapper (RecordReset)
};
Counts Snapshot();
// The sub_823391D0 wrapper's, called after its guard is released: adds one call and the given values; logs
// "DOA2U swap lock: calls=... enabled=... reset_calls=... reset_contended=... reset_timeouts=..." on the first call and
// every 3600th, and one warning (same fields) the first time timeouts, stuck or migrated becomes non-zero.
void Record(bool contended, bool timed_out, uint64_t stuck, uint64_t checked);
// The sub_82338668 wrapper's, called after its guard is released (also when the switch is off: both flags false): adds
// one reset call and the two flags; never touches `calls`; no INFO line; one warning (Record's fields) the first time
// reset_timeouts becomes non-zero.
void RecordReset(bool contended, bool timed_out);

// Host-test seam: the sub_823391D0 wrapper calls RunAfterCheckProbe right after its stuck loop, before the guard is
// released, with that call's stuck and checked; it calls the probe set here, if any (null by default, never set in the
// game).
using AfterCheckProbe = void (*)(uint64_t stuck, uint64_t checked);
void SetAfterCheckProbeForTest(AfterCheckProbe probe);
void RunAfterCheckProbe(uint64_t stuck, uint64_t checked);

}  // namespace doa4::doa2u_swap_lock
