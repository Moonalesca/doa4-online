// ParkOthers (T14): see rb_park.h. Pure: it calls only its parameters. The loop's model is tarball/doa4-recomp
// runtime/netplay/frame.cpp WaitForGameThreads (GPL-3.0, commit 6f21122): read the threads first, then 64
// SwitchToThread, then Sleep(1), until a steady-clock limit.

#include "rb_park.h"

namespace doa4::rb {

namespace {

// Guest CRI sound library thread entry points classified as kind 2 ("sound") in rex::savestate::kKindOfStart.
bool IsGuestSoundThreadStart(uint32_t start) {
  return start == 0x829C96B0u || start == 0x829BC8F8u || start == 0x829BC980u || start == 0x829BC458u;
}

// sub_829C8E70 -> RtlEnterCriticalSection return address: transient mutex wait during a ~50 us CRI audio tick
// (steady-state idle wait is KeDelayExecutionThread at 0x827939B8 or event wait).
constexpr uint32_t kCriEnterCritSecLr = 0x829C8E94u;

}  // namespace

bool AnyKind2InTransientWait(const rex::savestate::ThreadRow* rows, size_t count) {
  if (rows == nullptr) return false;
  for (size_t i = 0; i < count; ++i) {
    if (rows[i].kind != 2) continue;
    if (rows[i].start == 0) {
      if (rows[i].lr != 0 || rows[i].site != 0) return true;
    } else if (IsGuestSoundThreadStart(rows[i].start) && rows[i].lr == kCriEnterCritSecLr) {
      return true;
    }
  }
  return false;
}

Park ParkOthers(uint32_t caller_id, const ParkClock& clock, const ParkCensus& census, rex::savestate::ThreadRow* rows,
                size_t* n, ParkStats* stats) {
  ParkStats local{};
  ParkStats& st = stats ? *stats : local;
  st = ParkStats{};
  const size_t capacity = *n;
  *n = 0;
  const uint64_t start = clock.now_us();  // steady: never below an earlier reading, so now - start does not wrap
  for (uint32_t wait = 0;; ++wait) {
    size_t ended = 0;
    const size_t listed = census.take(rows, capacity, &ended, census.ctx);
    ++st.polls;
    st.ended = ended;
    *n = listed < capacity ? listed : capacity;
    if (listed > capacity) {  // rows past the capacity were never seen: nothing can be said about them
      st.overflow = true;
      return Park::kUnlisted;
    }
    st.unparked = 0;
    for (size_t i = 0; i < listed; ++i) {
      const rex::savestate::ThreadRow& row = rows[i];
      if (row.id == caller_id) continue;  // the caller is the one saving (by id, whatever its kind or place)
      if (row.kind == 3) continue;        // free running: never waited for (D6)
      if (row.kind != 1 && row.kind != 2) {  // kind 0, an unlisted thread alive (R-17 2): refused at once
        st.unlisted_id = row.id;
        return Park::kUnlisted;
      }
      if (row.depth == 0) {
        if (st.unparked < kParkIdsKept) st.unparked_ids[st.unparked] = row.id;
        ++st.unparked;
      }
    }
    if (st.unparked == 0) {
      if (wait > 0) st.waited_us = clock.now_us() - start;  // the whole wait, its last yield or sleep included
      return Park::kParked;
    }
    const uint64_t now = clock.now_us();
    st.waited_us = now - start;
    if (now - start >= kParkCeilingUs) return Park::kTimeout;  // the first reading at or past the ceiling
    if (wait < kParkYields) {
      clock.yield();
      ++st.yields;
    } else {
      clock.sleep_1ms();
      ++st.sleeps;
    }
  }
}

}  // namespace doa4::rb
