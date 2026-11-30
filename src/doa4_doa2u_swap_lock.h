// DOA4 Online's own code (not the DOA2U import patch's): the per-model lock around DOA4's alternate-binding swap (fix 2b
// flicker, PLAN-fix2b-hair-layer-swing progress.md ruling R12).
//
// DOA4's sub_823391D0 walks a model's hair chains; for a chain with an alternate record (*(chain+100) != 0) it saves
// chain+80..96, copies the alternate record over them, calls the writer and restores them. CopyOf_sub_82338668 does the
// same swap. Two passes of sub_823391D0 for one model run on different pool threads at once; a save taken inside the
// other pass's swap window restores the alternate as the "original" and the chain stays on the alternate (the flicker).
// The wrappers of sub_823391D0 and sub_82338668 (doa4_doa2u_hooks.cpp) hold this lock around the whole call.
//
// A striped table of 16 recursive timed mutexes keyed by the chain owner (chain+104). A call takes the distinct stripes
// of all its chains' owners in ascending order. Each stripe is tried once, then waited for up to kTimeout; on a timeout
// every stripe taken is released and the caller runs the original unlocked (stand down, counted and logged once).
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
// The distinct stripes of owners[0..n), ascending; n <= 0 gives an empty list.
std::vector<int> StripesFor(const uint32_t* owners, int n);

// nullptr -> true; exactly "off" -> false; anything else -> true.
bool ParseSwitch(const char* value);
// ParseSwitch(getenv("DOA4_D2U_SWAPLOCK")), read once.
bool Enabled();

// Takes the given stripes in the given order: try_lock first (a failure sets contended), then try_lock_for(timeout);
// if that fails too, every stripe already taken is released (reverse order) and locked() is false. The destructor
// releases what is held, in reverse order. An empty list is locked(). A destructor on another thread than the
// constructor's counts `migrated` (pool workers are OS threads, so this stays 0) and still releases.
class Guard {
 public:
  Guard(const std::vector<int>& stripes, std::chrono::milliseconds timeout);
  ~Guard();
  Guard(const Guard&) = delete;
  Guard& operator=(const Guard&) = delete;
  bool locked() const { return locked_; }
  bool contended() const { return contended_; }

 private:
  std::vector<int> held_;
  bool locked_ = true;
  bool contended_ = false;
  std::thread::id thread_;
};

// The stripe mutexes, for the host test only.
std::recursive_timed_mutex& StripeMutexForTest(int stripe);

// A chain stays on its alternate when it has one and its main pattern word equals the alternate record's first word.
bool StuckOnAlternate(uint32_t alt_record, uint32_t main_pattern, uint32_t alt_pattern);

struct Counts {
  uint64_t calls, contended, timeouts, stuck, checked, migrated;
};
Counts Snapshot();
// Adds one call and the given values; logs "DOA2U swap lock: calls=..." on the first call and every 3600th, and one
// warning the first time timeouts, stuck or migrated becomes non-zero.
void Record(bool contended, bool timed_out, uint64_t stuck, uint64_t checked);

}  // namespace doa4::doa2u_swap_lock
