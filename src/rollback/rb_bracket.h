// The heap bracket's bookkeeping (rollback savestate core, Stage 3, T12 fix 2; rulings K11, K12, K18, K19; ledger
// R140, R143). Pure: no SDK, no generated code. rb_heap.cpp keeps one Bracket per OS thread and passes it a Sink that
// does the table, Watch / Unwatch, the counters and the log lines; the host test (tests/host/rb_bracket_host_test.cpp)
// passes a Sink over a plain SpanTable.
//
// The goal (R143): the range table never lacks a range in which the game heap can hand out or hold a live block, and
// never holds a range another owner has taken, whatever another thread was doing when it stopped. So:
//   - K11: a game-heap segment event is applied when it is observed, on the thread that made it, inside the export the
//     guest heap calls while it holds its own lock, in the order the heap made them. Only a call whose heap is not
//     known yet (0: RtlCreateHeap) keeps its events until the outermost bracket end.
//   - K18: a big game block (its own virtual allocation) is released by the guest heap AFTER it left its lock (Q1:
//     RtlFreeHeap's loc_82796DBC), so its range is removed before the guest free (Bracket::BeforeFree), and the
//     release the free later delivers inside that range is dropped (already applied); a release that meets the
//     range and is not exactly it is reported (Sink::mismatch, T12 fix 3, L2), and applied when not inside it.
//   - K19: a virtual allocate (op 1) that is not inside a game-heap call removes from the table whatever of the table
//     it overlaps (EvictOverlap): another owner holds those addresses now.

#pragma once

#include <cstddef>
#include <cstdint>
#include <vector>

#include "rb_spans.h"

namespace doa4::rb {

using BracketRead = bool (*)(uint32_t guest_address, uint32_t* out);  // a big-endian guest word (ReadBe32's shape)

// The big-block layout (K18; Q1 of the fix-2 report). RtlAllocateHeap's big path (sub_827962D0 loc_82796A24) asks
// NtAllocateVirtualMemory for V, the region size S, and stores at V+24 and V+28 the size it was granted (S), at V+37
// the entry flags 11 (0x08 = a block of its own virtual allocation), and hands out V+48; its entry is V+32. RtlFreeHeap
// (sub_82796BC0) takes the entry as block-16, tests [entry+5] & 0x08, and for such a block releases V = entry-32 whole
// (MEM_RELEASE, size 0: the reservation, S) after leaving its lock.
inline constexpr uint32_t kBigEntryBack = 16;     // entry = block - 16
inline constexpr uint32_t kBigFlagOffset = 5;     // [entry + 5]
inline constexpr uint32_t kBigFlag = 0x08u;       // its own virtual allocation
inline constexpr uint32_t kBigBaseBack = 48;      // V = block - 48
// [V + 28] = the reservation's size. V + 24 holds the same at the alloc, but not always after: RtlReAllocateHeap's
// big path shrinks a big block in place, frees the tail (NtFreeVirtualMemory) and lowers V + 24 by what it freed,
// leaving V + 28 alone (T12 fix 3, L3). A shrunk block's later free then reads the old size at V + 28; when the tail
// really went, [V, V + 28's size) is not wholly in the table and K18 takes the unverified route (one logged line, its
// release at the event). No check that V + 24 equals V + 28 is made.
inline constexpr uint32_t kBigSizeOffset = 28;
// A big block's request is above the heap's VirtualMemoryThreshold: RtlCreateHeap sets it to 0xF0000 bytes when the
// parameters give 0 (sub_82795D28: lis r11,15 -> heap+28 = 0xF000 units of 16), and both heaps are made by
// sub_82793260 with zeroed parameters. Its reservation is larger still.
inline constexpr uint32_t kBigMinSize = 0xF0000u;

// What BeforeFree found.
enum class BigFree : uint8_t {
  kNotBig,      // the flag is clear (or the call is not a game-heap free): nothing done early
  kEarly,       // verified: the range was removed and is remembered for this call
  kUnverified,  // the flag is set (or could not be read) and a check failed: nothing done early, K11 at the event
};
const char* BigFreeWhy(uint8_t why);  // the text of BigFreeResult::why (for the log line)

struct BigFreeResult {
  BigFree kind = BigFree::kNotBig;
  uint8_t why = 0;  // kUnverified: 1 flag read, 2 size read, 3 base not page-aligned, 4 size not page-aligned,
                    // 5 size below kBigMinSize, 6 range not wholly in the table, 7 base below the block (wraps)
  uint32_t base = 0;
  uint32_t size = 0;
};

// The checks of K18 on a block the game heap is asked to free: read the flag; when set, read the size and check it.
// Pure: reads only through `read`; `spans` is the table's snapshot.
BigFreeResult CheckBigFree(BracketRead read, uint32_t block, const std::vector<Span>& spans);

// True when [lo, hi) lies wholly inside the union of the spans (a sorted, disjoint list): one span, or a run of
// touching spans (T11 fix 2: spans of different stamps no longer merge, so the coverage of K18's check is read over
// the run, as BASE's merged list read it; the check does not look at stamps).
bool CoversRange(const std::vector<Span>& spans, uint32_t lo, uint64_t hi);

// The parts of [lo, hi) that lie in the spans, in order, each with its span's stamp.
std::vector<Span> OverlapOf(const std::vector<Span>& spans, uint32_t lo, uint64_t hi);
// T11 fix 2 (R158-1): the parts of [lo, hi) held at a stamp strictly below seq, in order: what a removal at seq takes.
std::vector<Span> OlderOverlapOf(const std::vector<Span>& spans, uint32_t lo, uint64_t hi, uint64_t seq);

// K19: removes from the table the part of op-1 event e's range that the table holds at a stamp below e.seq (T11 fix
// 2: a part listed by a newer add stays). Reads the snapshot first and publishes only when such a part exists (one
// vector per eviction). Returns the parts removed (empty: nothing published).
std::vector<Span> EvictOverlap(SpanTable& table, const SpanEvent& e);

// How a Sink is asked to apply an event.
enum class Why : uint8_t {
  kAtEvent,  // K11: a game-heap event inside its call
  kAtEnd,    // a kept event (heap 0 at the event) published at the outermost end, whose heap was the game heap
  kEarly,    // K18: a big game block's release, before the guest free
  kReadd,    // K18: that guest free failed, the range goes back
};

// The bracket's effects. publish: apply one game-heap event (op 1 add, op 2 remove) to the table and its watch, in
// the order called. evict: an op-1 event not inside a game-heap call (heap = the innermost call's heap, or 0 outside
// any call or for a create whose heap was not the game's). unverified: a big free's check failed (K18). mismatch
// (T12 fix 3, L2): an op-2 event in a call with an early range meets that range [early_lo, early_hi) and is not
// exactly it (a wrong size or base read, or a release the layout did not predict); called before the event is dropped
// (inside the range) or published (kAtEvent, overlapping it without lying inside).
struct Sink {
  void (*publish)(void* arg, const SpanEvent& e, Why why) = nullptr;
  void (*evict)(void* arg, const SpanEvent& e, uint32_t heap) = nullptr;
  void (*unverified)(void* arg, uint32_t block, const BigFreeResult& r) = nullptr;
  void (*mismatch)(void* arg, uint32_t early_lo, uint64_t early_hi, const SpanEvent& late) = nullptr;
  void* arg = nullptr;
  // T11 (brief J14, R136's carry): an op-1 or op-2 event made inside a heap call whose heap is not the game heap,
  // with that heap: at the event when the innermost call's heap is known, at the outermost end for the events a create
  // kept (heap = end_heap). rb_heap.cpp logs the process heap's ("[rb] heapseg-p"). The last member, so a Sink made in
  // the five-member form has none (null: nothing called).
  void (*other_heap)(void* arg, const SpanEvent& e, uint32_t heap) = nullptr;
};

// One OS thread's heap bracket. Not shared between threads (rb_heap.cpp: one thread_local each).
class Bracket {
 public:
  // What Begin saved of the enclosing call; End gives it back.
  struct Saved {
    uint32_t heap;
    uint32_t early_lo;
    uint64_t early_hi;
  };

  // A heap hook opens its call: heap = the heap the call runs on after routing (0 = not known yet: RtlCreateHeap).
  // The call has no early range of its own yet.
  Saved Begin(uint32_t heap);
  // The hook's call returned. end_heap = the call's heap as known now (RtlCreateHeap: its result), game = the game
  // heap now. At the outermost end the kept events go: to publish (kAtEnd) when end_heap is the game heap, else their
  // op-1 events to evict. Then the enclosing call's heap and early range come back.
  void End(const Saved& saved, uint32_t end_heap, uint32_t game, const Sink& sink);
  // A memory event on this thread. Outside any call: an op-1 event goes to evict, and false. Inside a call, an op other
  // than 1 and 2: false, nothing done. Inside a call, op 1 or 2: true (the event is the heap's, K3), and by the
  // innermost call's heap: 0 kept for the end; the game heap (game != 0): an op-2 event wholly inside this call's early
  // range dropped, any other published at once (kAtEvent), and an op-2 event that meets the early range without being
  // exactly it told to mismatch first; another heap: an op-1 event to evict, an op-2 nothing.
  bool Observe(const SpanEvent& e, uint32_t game, const Sink& sink);
  // K18, before the guest free of `block` by the innermost call (whose heap is the game heap, game != 0): when the
  // block is a verified big block, publish its range's removal (kEarly) at stamp seq and remember it for this call;
  // when its flag is set but a check fails, tell unverified. Not a game-heap call, or block 0: kNotBig, nothing done.
  // seq (T11 fix 2, R158 "+1"): the caller's CurrentMemSeq() + 1, read before the guest free: the free's own release
  // takes a stamp at or above it, and any later owner of the range one above that.
  BigFreeResult BeforeFree(BracketRead read, uint32_t block, uint32_t game, const std::vector<Span>& spans,
                           uint64_t seq, const Sink& sink);
  // K18, after that guest free: when it failed (ok false) and BeforeFree removed a range early, publish it again
  // (kReadd) at stamp seq (the caller's CurrentMemSeq() read after the call). The range stays this call's (a late op-2
  // inside it is still dropped).
  void AfterFree(bool ok, uint64_t seq, const Sink& sink);

  int Depth() const { return depth_; }
  uint32_t Heap() const { return heap_; }
  size_t Kept() const { return kept_.size(); }

 private:
  int depth_ = 0;
  uint32_t heap_ = 0;
  uint32_t early_lo_ = 0;
  uint64_t early_hi_ = 0;  // 0: no early range
  std::vector<SpanEvent> kept_;
};

}  // namespace doa4::rb
