// The saved list (rollback savestate core, Stage 3, T11; design 6.4, plan T11 with B6, R-8, R-9, M2; brief rulings
// J1-J14, ledger R150): which guest pages the savestate saves. Rollback target only; this header and rb_list.cpp are
// pure (no SDK call, no generated code): tests/host/rb_list_host_test.cpp drives them with fakes, and
// tests/host/rb_list_log_host_test.cpp with the SDK's real page log. rb_list_glue.cpp (the rollback exe) wires them
// to the real observers, hooks and Watch / Unwatch / WatchMasked.
//
// The parts of the list: the game's image data (BuildImagePlan, after tarball/doa4-recomp's
// runtime/game/netplay_state.cpp:211-255, GPL-3.0, commit 6f21122: their census ranges + 16B vector RNG + 16B camera vec
// + 1084B 0x8357A970/C07C matrix/light gaps + 556B 0x83303A9C..D3C EffectHandle[4] gaps in rb_data_owners.inc (55 ranges), less their two holes), the game's own virtual regions (DecideMem ops 1 and 2), the physical blocks of sub_82404E20 and
// sub_823FC310 (ops 3 and 4; theirs netplay_state.cpp:167-176, the rest OUT: R-9), the stacks of kind-1 threads and
// the game's fiber stacks. The game heap is T12's (rb_heap.cpp watches its segments).

#pragma once

#include <array>
#include <atomic>
#include <chrono>
#include <cstddef>
#include <cstdint>
#include <utility>
#include <vector>

#include "rb_owner.h"
#include "rb_spans.h"

// The memory event: the SDK's own type where the SDK is on the include path (the rollback exe, the log host test);
// the pure host test, which has no SDK, gets the same fields (rex/system/savestate.h, struct MemEvent; seq is the
// order stamp of T11 fix 2, its last member there too).
#if __has_include(<rex/savestate.h>)
#include <rex/savestate.h>
#else
namespace rex::savestate {
struct MemEvent {
  uint8_t op;
  uint32_t base, size, flags, lr, r1, thread_id;
  uint64_t seq;
};
}  // namespace rex::savestate
#endif

namespace rex::savestate {
struct ThreadEvent;
}  // namespace rex::savestate

struct PPCContext;  // rex/ppc/context.h (global namespace); ListFrame passes the frame hook's to the driver (T15)

namespace doa4::rb {

// ---- the image (J3; R-8, M2) ----------------------------------------------------------------------------------------
// One [start, end) byte range.
struct ByteRange {
  uint32_t start;
  uint32_t end;  // exclusive
};

// The 55 ranges (rb_data_owners.inc: census + vRNG + cam vec + 0x8357A970/C07C + 0x83303A9C..D3C fx handles), in file order.
const ByteRange* ImageRanges(size_t* count);
// Their two holes (netplay_state.cpp:221 the job ring's critical section 0x830ADBCC + 28, :237 the asynchronous
// operation 0x82E476A0 + 320): bytes that are never saved, whatever range holds them.
const ByteRange* ImageHoles(size_t* count);

inline constexpr size_t kMaskBytes = 512;  // one bit a byte of a 4 KiB page
using PageMask = std::array<uint8_t, kMaskBytes>;

// whole: runs of pages saved whole, [first page, count) as page numbers (address >> 12), sorted, adjacent pages
// merged into one run. masked: pages saved through a byte mask (bit i & 7 of mask[i >> 3] = byte i of the page is
// saved), sorted by page number.
struct ImagePlan {
  std::vector<std::pair<uint32_t, uint32_t>> whole;
  std::vector<std::pair<uint32_t, PageMask>> masked;
};

// The plan for any ranges and holes: per page, the bytes the ranges cover, less the holes' bytes; THEN a page whose
// every byte is left is whole, a page with some left is masked, a page with none is in neither (theirs :239-253).
ImagePlan BuildImagePlanFrom(const ByteRange* ranges, size_t range_count, const ByteRange* holes, size_t hole_count);
// The plan of their ranges and holes.
ImagePlan BuildImagePlan();

// ---- DecideMem (J4: B6 as amended, R137 K3) ------------------------------------------------------------------------
enum class ListAction : uint8_t { kNone, kWatch, kUnwatch };

// The physical owners kept (R-9: the rest are OUT).
inline constexpr uint32_t kArenaFunction = 0x82404E20u;      // sub_82404E20: the mode's arenas
inline constexpr uint32_t kFileBlockFunction = 0x823FC310u;  // sub_823FC310: a file's block
inline constexpr uint32_t kPhysicalAllocFunction = 0x82791B50u;  // XPhysicalAlloc
inline constexpr uint32_t kPhysicalFreeFunction = 0x82791BE8u;   // XPhysicalFree

// inside_heap_call: T12's HeapBracketObserve result (true inside ANY bracketed heap call, the process heap's
// included). overlaps_listed: the event's range meets a range this list watched for the same op family (ops 1/2:
// the virtual regions; ops 3/4: the physical blocks).
//   op 1: kWatch iff !inside_heap_call and owner.kind == kGame, else kNone;
//   op 2: kUnwatch iff !inside_heap_call and overlaps_listed, else kNone;
//   op 3: kWatch iff owner.function is kArenaFunction or kFileBlockFunction, else kNone;
//   op 4: kUnwatch iff overlaps_listed, else kNone;
//   any other op: kNone.
// A kUnwatch acts on the intersection of the event's pages with the listed ranges (ListState::OnMem), never on the
// whole event range.
ListAction DecideMem(const rex::savestate::MemEvent& e, const OwnerResult& owner, bool inside_heap_call,
                     bool overlaps_listed);

// ---- the physical owner (J5) ---------------------------------------------------------------------------------------
// f(entry) of the first chain entry that is neither an allocator address (IsAllocatorAddress, RAW address) nor inside
// XPhysicalAlloc / XPhysicalFree (f(entry) == kPhysicalAllocFunction / kPhysicalFreeFunction); 0 if none (or a null
// f). An op 3 event's lr lies inside XPhysicalAlloc, so chain[0] never decides.
uint32_t PhysicalOwner(const uint32_t* chain, size_t n, FunctionOf f);

// ---- the list's state (J6, J8, J9, J12; T11 fix 2, R158) -----------------------------------------------------------
// What the state calls to change the page log's watched set (the exe: rex::savestate::Watch, Unwatch, WatchMasked
// and CurrentMemSeq; the host tests: fakes, or the real log with a counter of the test's own). Page numbers as Watch
// takes them. seq is the order stamp (T11 fix 2, R158-2): Watch stores it per page, and Unwatch clears only the pages
// whose stamp is strictly below its own. The pure code reads the current stamp only through current_seq (null: 0),
// so a host test that links no savestate_observe.cpp still runs it.
struct WatchOps {
  void (*watch)(uint32_t first_page, uint32_t page_count, uint64_t seq) = nullptr;
  void (*unwatch)(uint32_t first_page, uint32_t page_count, uint64_t seq) = nullptr;
  bool (*watch_masked)(uint32_t page, const uint8_t* mask_512, uint64_t seq) = nullptr;
  uint64_t (*current_seq)() = nullptr;
  // T13 (R163 Minor 1): the page log's UnwatchSkippedPages() (null: 0). The drain reads it around its Unwatch to
  // count only the pages that Unwatch cleared in thread_stack_pages.
  uint64_t (*unwatch_skipped)() = nullptr;
};

// The end queue's capacity (J9): a run makes about 40 guest threads.
inline constexpr size_t kEndQueueCapacity = 1024;
// J18: how long a thread or fiber creation waits for a drain another thread is running.
inline constexpr std::chrono::milliseconds kDrainWaitBound{100};

enum class StackResult : uint8_t {
  kIgnored,     // not a kind-1 thread: nothing done
  kWatched,     // watched (a created kind-1 thread, a created fiber)
  kUnwatched,   // unwatched (a deleted fiber)
  kMisaligned,  // a bound not page aligned, or lo >= hi: nothing done (the exe logs an ERROR line where it may)
  kQueued,      // an ended kind-1 thread's stack: queued for the next drain
  kFull,        // the end queue is full: not queued, the overflow flag set (the stack stays watched: an over-save)
};

struct ImageCounts {
  uint32_t whole_runs = 0;
  uint32_t whole_pages = 0;
  uint32_t masked_pages = 0;    // WatchMasked returned true
  uint32_t masked_refused = 0;  // WatchMasked returned false
};

struct ListCounts {
  uint64_t region_pages = 0;    // the virtual regions listed now
  uint64_t physical_pages = 0;  // the physical blocks listed now
  uint64_t thread_stack_pages = 0;
  uint64_t fiber_stack_pages = 0;
  uint32_t threads_watched = 0;
  uint32_t fibers_watched = 0;
  uint32_t misaligned = 0;
  uint32_t end_queued = 0;   // entries pushed (claims, a claim still being written included)
  uint32_t end_drained = 0;  // entries unwatched by a drain (each once)
  bool end_overflow = false;
  uint32_t drain_wait_timeouts = 0;  // J18: DrainWaiting calls that reached the bound
  uint32_t seq0_events = 0;  // T11 fix 2 (R158-4): memory events OnMem received with seq == 0 (bar 0: the SDK's wiring)
  // T13 (R163 Minor 1, observation 0945): pages of listed parts the stamp filter (OlderOverlapOf) dropped from a
  // removal before any Unwatch: parts listed at a stamp at or above the removal's (OnMem ops 2 and 4,
  // OnFiberDeleted). The page log's unwatch_skipped cannot see these: no Unwatch is made for them. Counted ever.
  uint64_t table_skipped = 0;
};

// No lock anywhere (J6, R137 K1): the tables are SpanTables (lock-free), the counters atomics, the end queue a fixed
// array with an atomic index, the drain one thread at a time by an atomic flag that is tried, never waited on.
//
// The order (T11 fix 2, R155, R158): every Watch and Unwatch carries a stamp, and the tables and the page log both
// remove only what is strictly older than the removal (on the forward timeline: a Load rewinds the page log's watched
// set and not these tables, so after a load they would disagree; T15g fix 1 F1 keeps every load from crossing a change
// to them: each route below that changes a table, watches a thread stack or drains the end queue sets rb_changed.h's
// flag, after its change, and the driver marks the frame not loadable). Memory events carry their change's stamp (MemEvent::seq). A
// range watched outside an event (a created kind-1 thread's stack, a created fiber's) is watched at current_seq() read
// after the stack exists: at or above its allocation's stamp, below its release's. An unwatch made BEFORE its range is
// released (an ended thread's queue entry, pushed before XThread::FreeStack; a fiber delete, before the original
// releases the stack) carries current_seq() + 1 read at that point: above the owner's own watch even when nothing
// changed in between (two equal reads would never clear: ledger R158), and below any new owner's watch, which comes
// after the release's own stamp (>= the read + 1) and so is at least the read + 2.
class ListState {
 public:
  // Allocates the end queue once (end_capacity entries); nothing allocates in the ended path after this.
  // watch_stacks: true = Mode 1 (watch kind-1 thread & fiber stacks in the page log); false = Mode 2 (live stacks are
  // saved/restored directly in HostBlock by rb_driver, so stack pages skip Watch/Unwatch while keeping fibers_ &
  // NoteWindowChanged tracking).
  explicit ListState(const WatchOps& ops, size_t end_capacity = kEndQueueCapacity, bool watch_stacks = true);
  ~ListState();
  ListState(const ListState&) = delete;
  ListState& operator=(const ListState&) = delete;

  // J3: every whole run Watched, every masked page WatchMasked. refused (may be null) is called once per false. Stamp
  // 0 (T11 fix 2): the image is never released, so nothing ever unwatches it with a stamp of its own.
  ImageCounts WatchImage(const ImagePlan& plan, void (*refused)(uint32_t page) = nullptr);

  // One memory event (J4, J6; T11 fix 2, R158-1). drain first when `drain` (J9). overlaps_listed and the
  // intersection come from the table of the event's family, over the listed parts OLDER than the event (stamp below
  // e.seq): a part a newer add listed is never the event's to remove. kWatch: Watch at e.seq, then add to the table at
  // e.seq. kUnwatch: per older listed part of the event's range, remove from the table at e.seq, then Unwatch at e.seq.
  // Returns DecideMem's action. An event with seq 0 is counted (seq0_events).
  ListAction OnMem(const rex::savestate::MemEvent& e, const OwnerResult& owner, bool inside_heap_call, bool drain);

  // J8: a thread created (on the creating thread). When `drain`, DrainWaiting first (J18); then kind 1 (KindOfStart):
  // Watch the pages of [lo, hi) at current_seq() (page aligned, lo < hi, else kMisaligned). Any other kind: kIgnored.
  StackResult OnThreadCreated(uint8_t kind, uint32_t lo, uint32_t hi, bool drain);
  // J9: a thread ended. Never calls Watch or Unwatch, never allocates, takes no lock: a kind-1 thread's aligned
  // [lo, hi) is pushed on the end queue with stamp current_seq() + 1 (kQueued), or the overflow flag set when it is
  // full (kFull). Any other kind: kIgnored.
  StackResult OnThreadEnded(uint8_t kind, uint32_t lo, uint32_t hi);
  // J12: a fiber created (its record's [low, top), the stack existing): when `drain`, DrainWaiting first (J18), then
  // Watch at current_seq(), then the fibers' table at that stamp.
  StackResult OnFiberCreated(uint32_t lo, uint32_t hi, bool drain);
  // J12: a fiber about to be deleted (before its stack is released): the stamp is current_seq() + 1, read first; the
  // parts of [low, top) that OnFiberCreated listed at a stamp below it leave the fibers' table, then are unwatched at
  // it (kUnwatched); nothing such listed there: kIgnored, no call (a record made by ConvertThreadToFiber names the
  // thread's own stack, which is not the fiber hook's to unwatch).
  StackResult OnFiberDeleted(uint32_t lo, uint32_t hi);
  // J9 (T11 fix 2, R158-3): Unwatch each queued entry not yet drained, once, at the entry's stamp; an entry still being
  // written is passed, not waited for, and drained by a later drain once it is ready. One drainer at a time: a call
  // that finds another drain running returns 0 at once. Returns the entries drained.
  size_t Drain();
  // J18 (ledger R151): Drain for the two paths that Watch a range a released stack may be reused for (a created thread,
  // a created fiber). When another thread holds the drain, this waits for it (yield in a loop) up to the bound by a
  // steady clock, then drains itself. On the bound it returns 0 without draining and counts drain_wait_timeouts (a
  // drainer killed at window close must not hang thread or fiber creation). The memory observer and the frame switch
  // keep Drain (skip on a held flag). With the stamps (T11 fix 2, R155 M2) the wait is no longer what keeps a late
  // Unwatch off the new owner: the new owner's Watch is newer than any queued entry's stamp, so a late drain skips its
  // pages; a timeout costs a stall of up to the bound, counted, and nothing else.
  size_t DrainWaiting();
  // The bound DrainWaiting waits (default kDrainWaitBound); the host test sets a few ms.
  void SetDrainWaitBound(std::chrono::nanoseconds bound);

  ListCounts Counts() const;
  // The listed tables (tests, and J6's order checks).
  const SpanTable& Regions() const { return regions_; }
  const SpanTable& Physical() const { return physical_; }
  const SpanTable& Fibers() const { return fibers_; }

  // Test seam (host tests only; T11 fix 2, R158-3): OnThreadEnded's two halves. ClaimEndSlotForTest claims the next
  // slot as OnThreadEnded does and writes nothing (a push preempted between its claim and its write); FillEndSlotForTest
  // completes that claim with [lo, hi) and its stamp, as OnThreadEnded does (kQueued, or kFull past the capacity).
  uint64_t ClaimEndSlotForTest();
  StackResult FillEndSlotForTest(uint64_t claim, uint32_t lo, uint32_t hi);

 private:
  struct EndSlot {
    std::atomic<uint32_t> state{0};  // 0 empty (or claimed, being written), 1 ready, 2 drained
    uint32_t lo = 0;
    uint32_t hi = 0;
    uint64_t seq = 0;  // the push's current_seq() + 1
  };

  WatchOps ops_;
  SpanTable regions_;
  SpanTable physical_;
  SpanTable fibers_;
  EndSlot* slots_;
  size_t capacity_;
  bool watch_stacks_ = true;
  std::atomic<uint64_t> next_{0};     // pushes claimed (may pass capacity_)
  std::atomic<uint64_t> drained_{0};  // every slot below it is drained (the contiguous drained prefix)
  std::atomic<uint32_t> drained_count_{0};  // entries drained, each once
  std::atomic<bool> draining_{false};
  std::atomic<bool> overflow_{false};
  std::atomic<uint64_t> thread_stack_pages_{0};
  std::atomic<uint32_t> threads_watched_{0};
  std::atomic<uint32_t> fibers_watched_{0};
  std::atomic<uint32_t> misaligned_{0};
  std::atomic<int64_t> wait_bound_ns_;
  std::atomic<uint32_t> drain_wait_timeouts_{0};
  std::atomic<uint32_t> seq0_{0};
  std::atomic<uint64_t> table_skipped_{0};  // ListCounts::table_skipped

  uint64_t CurrentSeq() const;  // ops_.current_seq(), 0 when there is none
  // The parts of [lo, hi) in `spans` at a stamp at or above seq (what OlderOverlapOf drops), counted in pages.
  void CountTableSkipped(const std::vector<Span>& spans, uint32_t lo, uint64_t hi, uint64_t seq);
  StackResult FillEndSlot(uint64_t claim, uint32_t lo, uint32_t hi);  // OnThreadEnded's write half
  size_t DrainHeld();  // the drain itself; the caller holds draining_, which it releases
};

// The pages of the byte range [lo, hi): first page and count (0 for hi <= lo).
void PagesOfRange(uint32_t lo, uint64_t hi, uint32_t* first, uint32_t* count);
// The pages a sorted, disjoint span list covers.
uint64_t PagesOfSpans(const std::vector<Span>& spans);

// ---- the exe's side (defined in rb_list_glue.cpp, rollback target only) -------------------------------------------
// At Enable (rb_main.cpp, after PrepareHeap): makes the list state, builds the image plan and watches it (an ERROR
// line per refused mask), logs "[rb] list image ...". False only when the state cannot be made (Enable refuses).
bool PrepareList();
// The thread observer rb_main.cpp passes to rex::savestate::SetThreadObserver (J8, J9).
void ListThreadObserver(const rex::savestate::ThreadEvent& event);
// The frame step (J11; T15 K1): called by the frame hook REX_HOOK_RAW(sub_824F4498) (np_session.cpp) on the main
// thread before the frame function, with the hook's context. Drains the end queue, then calls the driver's cut
// (rb_driver.h DriverCut) as its last step: the driver starts, seals and stops the log.
void ListFrame(::PPCContext& ctx, uint8_t* base);
// T16c (rulings Z5; ledger R288): the fight's guest CreateFiber / DeleteFiber sums (from the counts taken after each
// Boundary since the fight's Start), non-destructive (never TakeCounts). The cut's thread (the judge's AtCut).
void FiberEventSums(uint64_t* made, uint64_t* freed);
// T18c (ledger R404 (3), R408 B2): read only, for rung 2's report's part classes (Regions, Physical, Fibers): the list
// state PrepareList made, or null before it.
const ListState* ListStateForRung2();

}  // namespace doa4::rb
