// The game's heap (rollback savestate core, Stage 3, T12; design 6.8, plan T12 with B6 and M7, rulings H5-H10).
// Rollback target only: rb_heap.cpp and rb_list_glue.cpp are compiled into dead_or_alive_4_rb, never into the plain
// target; the plain target's one includer (doa4_app_hooks.cpp, FIX 2) includes this under #if defined(DOA4_ROLLBACK).
//
// rb_heap.cpp hooks XAPI's heap (after tarball/doa4-recomp's runtime/game/heap.cpp:131-229, GPL-3.0, commit 6f21122):
// a second guest heap, the game heap, is created beside the process heap; RtlAllocateHeap routes an allocation to it
// when OwnerOf (rb_owner.h) says the game's; free, size and realloc follow a block to its heap by the game heap's
// ranges. The ranges are the virtual memory events the MemObserver reports while a heap call runs on that thread (the
// bracket, rb_bracket.h, T12 fix 2); the game heap's are applied to a lock-free range table (rb_spans.h, T12 fix 1)
// when they are delivered, inside the guest heap's lock (K11), watched (rex::savestate::Watch) and counted
// kHeapSegAlloc, their releases unwatched and counted kHeapSegFree; a big game block's release is applied before the
// guest free instead (K18); the process heap's are neither recorded nor watched; a virtual allocate outside a
// game-heap call takes the addresses it overlaps out of the table (K19).

#pragma once

#include <cstdint>
#include <vector>

#include <rex/savestate.h>

#include "rb_spans.h"  // T18c: Span (GameHeapSpansForRung2)

namespace rex::kernel {
class GuestAddressSpace;
}  // namespace rex::kernel

namespace doa4::rb {

// At Enable (rb_main.cpp, after EnableFor, with no guest thread yet): builds the sorted function-start table FunctionOf
// searches from the generated PPCFuncMappings (until its {0, nullptr} entry), checks it sorted and unique, logs
// "[rb] function table: <n> starts", keeps the memory's virtual_membase (for reading guest memory), and reads
// DOA4_RB_LOG_4001D once ("[rb] 4001D log on" when it is "1"). False (with a "[rb] enable REFUSED: ..." line naming the
// failure) when there is no memory or the table is empty, unsorted or not unique: Enable refuses.
bool PrepareHeap(rex::kernel::GuestAddressSpace* memory);

// The start of the generated function holding a guest address (FunctionContaining over the table PrepareHeap built);
// 0 below the first start or before PrepareHeap.
uint32_t FunctionOfGuest(uint32_t guest_address);

// The heap bracket's observer half (M7): called by the exe's one MemObserver (ListMemObserver) for every event, on the
// thread that made it. Inside a heap call on this thread (a hook's bracket open), a virtual allocate (op 1) or a
// virtual free or decommit (op 2) is the call's and true is returned: the event is T12's (T11's DecideMem gets
// inside_heap_call = true and decides nothing for it, kNone). That is ANY bracketed heap call, the process heap's
// included: the process heap is not saved, so its segment events get kNone too. By the innermost call's heap (T12 fix
// 2): the game heap's event is applied to the table now (K11; a big block's release already applied before the free is
// dropped, K18); a create's (heap not known yet) is kept for the bracket's end; another heap's op 1 takes what it
// overlaps out of the table (K19), its op 2 changes nothing. Otherwise false; an op 1 outside any heap call also takes
// what it overlaps out of the table (K19). No lock of its own; the table's publish allocates (the CRT heap's lock),
// and Watch / Unwatch take the page log's lock (Q2 of the fix-2 report).
bool HeapBracketObserve(const rex::savestate::MemEvent& event);

// The exe's one MemObserver (plan M7), defined in rb_list_glue.cpp: the heap bracket first, then T11's list
// (DecideMem). rb_main.cpp passes it to rex::savestate::SetMemObserver at Enable.
void ListMemObserver(const rex::savestate::MemEvent& event);

// T11 (exported for rb_list_glue.cpp; no behaviour change). The guest word reader the heap hooks use (big-endian,
// guest virtual memory; false for an unaligned address, one in the first 64 KiB, or before PrepareHeap; no lock).
bool ReadGuestBe32(uint32_t guest_address, uint32_t* out);
// True while a bracketed heap hook runs on this thread (the bracket's depth above 0; any heap). Reads this thread's
// bracket only.
bool InsideHeapCall();
// The pages the game heap's range table holds now (a lock-free snapshot), for the "[rb] list" line.
uint64_t GameHeapPages();
// T18c (ledger R404 (3), R408 B2): a copy of the game heap's range table now (its Snapshot(); guest addresses), read
// only, for rung 2's report's part classes.
std::vector<Span> GameHeapSpansForRung2();

// T15 (K3, the close sequence's step 4; ledger R137 carry (a)): routing off for good, before Disable stops the
// observer. From then on RtlAllocateHeap and a RtlReAllocateHeap of no block (a new one) stay in the process heap;
// free, size and a realloc of an existing block keep following a block to its heap by the range table (InGameHeap,
// HeapOf), so a game-heap block is never freed through the process heap. One atomic store; any thread; idempotent.
void StopGameHeapRouting();

// FIX 2 (doa4_app_hooks.cpp GuestHeapAllocZero, ruling H7): while one lives on this thread, the RtlAllocateHeap hook
// does not route (the allocation stays in the process heap). Thread-local; nested scopes restore the previous state.
class ProcessHeapScope {
 public:
  ProcessHeapScope();
  ~ProcessHeapScope();
  ProcessHeapScope(const ProcessHeapScope&) = delete;
  ProcessHeapScope& operator=(const ProcessHeapScope&) = delete;

 private:
  bool previous_;
};

}  // namespace doa4::rb
