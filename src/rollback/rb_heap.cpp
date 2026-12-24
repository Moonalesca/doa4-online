// The game's heap (rollback savestate core, Stage 3, T12; design 6.8, plan T12 with B6 and M7, rulings H2-H10).
// Rollback target only (dead_or_alive_4_rb): the hooks below are strong symbols, so they replace the generated weak
// sub_X only in the rollback exe; the plain exe never compiles this file.
//
// The hooks are after tarball/doa4-recomp's runtime/game/heap.cpp:131-229 (GPL-3.0, commit 6f21122), and the bracket
// and the range table after its runtime/netplay/heaps.cpp:445-478 and :549-564. XAPI's heap functions: RtlCreateHeap
// sub_82795D28(flags, base, reserve, commit, lock, parameters), RtlAllocateHeap sub_827962D0(heap, flags, size),
// RtlFreeHeap sub_82796BC0(heap, flags, block), RtlReAllocateHeap sub_82796EA8(heap, flags, block, size) (which
// allocates and frees through the other two), RtlSizeHeap sub_82795570(heap, flags, block), and XMemAlloc
// sub_827930E0(size, attributes), whose attributes' bits 16-23 are the caller's allocator ID. XMemFree (sub_82793178,
// sub_82793260) and the physical pair (sub_82791B50, sub_82791BE8: T11's) are not hooked here.
//
// Per-thread state (ruling H8; observation 0919). Every thread_local below is keyed by the host (OS) thread, and a
// guest fiber switch is a host fiber switch on the same OS thread, so a switch between a write and its read would let
// two fibers share one value. None can happen: each value is written at a hook's entry and read inside the call it
// brackets, and the heap functions' call trees reach neither fiber swap (sub_82793F80, sub_827925E8) nor a wait
// import (T12 recon Q5); their one indirect call (sub_82794830 through *(heap + 1412)) is the heap's CommitRoutine,
// which RtlCreateHeap copies from the RTL_HEAP_PARAMETERS its one caller sub_82793260 zeroes (Length 48, the rest 0),
// so it is 0 in both heaps and never called. The bracket (t_bracket, T12 fix 2) is such a value too: each hook's Begin
// writes the heap of its call (and clears its early range) at its entry, the MemObserver reads them inside that call
// (HeapBracketObserve runs on the calling thread inside the kernel export the guest heap calls), and End gives the
// enclosing call's back before the hook returns. The one wait the heap functions can reach, RtlEnterCriticalSection on
// the heap's own lock when another thread holds it (xboxkrnl_rtl.cpp: xeKeWaitForSingleObject), blocks the OS thread
// and runs no other fiber on it, so it cannot put another fiber's bracket between a Begin and its End.

#include "rollback/rb_heap.h"
#include "rollback/rb_announce.h"
#include "rollback/rb_bracket.h"
#include "rollback/rb_chain.h"
#include "rollback/rb_changed.h"
#include "rollback/rb_owner.h"
#include "rollback/rb_spans.h"

#include <atomic>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <mutex>
#include <string>
#include <unordered_map>
#include <vector>

#include <rex/kernel/heap.h>
#include <rex/kernel/object/kernel_thread.h>
#include <rex/logging/log_category.h>
#include <rex/memory/endian.h>
#include <rex/ppc/context.h>
#include <rex/ppc/hook.h>
#include <rex/savestate.h>

#include "dead_or_alive_4_pch.h"

extern "C" {
REX_EXTERN(__imp__sub_827930E0);  // XMemAlloc
REX_EXTERN(__imp__sub_82795D28);  // RtlCreateHeap
REX_EXTERN(__imp__sub_827962D0);  // RtlAllocateHeap
REX_EXTERN(__imp__sub_82796BC0);  // RtlFreeHeap
REX_EXTERN(__imp__sub_82795570);  // RtlSizeHeap
REX_EXTERN(__imp__sub_82796EA8);  // RtlReAllocateHeap
}

namespace doa4::rb {

namespace {

// ---- set once at Enable, before any guest thread exists (read-only after) ----------------------------------------
std::vector<uint32_t> g_starts;                 // the generated functions' starts, sorted, unique
uint8_t* g_membase = nullptr;                   // guest virtual memory as the generated code reads it (base + address)
bool g_log_4001d = false;                       // DOA4_RB_LOG_4001D=1

// ---- the two heaps ------------------------------------------------------------------------------------------------
std::atomic<uint32_t> g_process_heap{0};  // the first heap RtlCreateHeap made
std::atomic<uint32_t> g_game_heap{0};     // the second, ours; 0 = no routing
// T15 (K3): new allocations routed to the game heap while true; StopGameHeapRouting clears it for good (the close
// sequence). g_game_heap stays set: frees, sizes and reallocs of existing blocks still follow the range table.
std::atomic<bool> g_routing{true};

// ---- per thread (H8: see the file's head) -------------------------------------------------------------------------
thread_local int t_allocator_id = kNoAllocatorId;  // inside XMemAlloc: its caller's allocator ID
thread_local bool t_reallocating = false;          // inside RtlReAllocateHeap: its own allocate and free are its
thread_local bool t_process_heap_only = false;     // inside FIX 2's XMemAlloc call (ProcessHeapScope)
// The heap bracket (rb_bracket.h, T12 fix 2): the depth of the heap hooks running on this thread, the heap of the
// innermost call (set by Begin at the hook's entry, given back by End), its early range (K18), and the events kept for
// the outermost end (only a call whose heap is not known yet: RtlCreateHeap).
thread_local Bracket t_bracket;

// ---- the range table (H6, T12 fix 1 K1, fix 2 K11 K18 K19): the disjoint sorted spans the game heap's calls reserved
// and have not released. Lock-free (rb_spans.h): free, size and realloc search it without ever waiting, so a thread
// killed or stalled anywhere (window close's TerminateTitle, a guest NtSuspendThread, preemption) holds nothing of it
// (T12 review I1, ledger R137). Fix 2 (R140, R143): on the forward timeline it never lacks a range the game heap can
// hand out or hold a block in, and never holds a range another owner took. A load does not rewind it (after a load
// across a segment event the guest heap could hold blocks in a range the table lacks): T15g fix 1 F1 keeps every load
// from crossing a change to it (PublishGame and EvictOther set rb_changed.h's flag; the driver marks the frame). The
// forward-timeline rules:
//   - K11: a game-heap segment event is applied when the MemObserver delivers it (HeapBracketObserve), on the thread
//     that made it, inside the export the guest heap calls while holding its own lock (sub_827962D0, sub_82796EA8 and
//     the small path of sub_82796BC0 make every NtAllocateVirtualMemory / NtFreeVirtualMemory under it), so the table
//     changes in the heap's own order and before another thread can be handed a block there;
//   - K18: a big game block's release (sub_82796BC0 loc_82796DBC) runs AFTER the heap left its lock, so the free hook
//     removes its range before the guest call and the release it later delivers is dropped;
//   - K19: a virtual allocate not inside a game-heap call takes its addresses out of the table (another owner has
//     them; a late game release then subtracts nothing).
// Each publish keeps one vector for good (g_game_spans.Published() counts them): one per game-heap segment event
// applied (a dropped K18 release applies nothing), one per K18 re-add after a failed free, one per eviction. The
// process heap's segments are not recorded (nothing reads them: K7).
SpanTable g_game_spans;
std::atomic<uint64_t> g_evictions{0};  // K19: the parts of the table another owner's reservation took

// Theirs InGameHeap (heaps.cpp:549-564).
bool InGameHeap(uint32_t a) {
  if (g_game_heap.load(std::memory_order_acquire) == 0) return false;
  return g_game_spans.Contains(a);
}

// Theirs HeapOf (heap.cpp:42-48): the game heap when a block passed with the process heap lies in its memory.
uint32_t HeapOf(uint32_t heap, uint32_t block) {
  const uint32_t game = g_game_heap.load(std::memory_order_acquire);
  if (game != 0 && block != 0 && heap == g_process_heap.load(std::memory_order_acquire) && InGameHeap(block)) {
    return game;
  }
  return heap;
}

const char* HeapName(uint32_t heap) {
  if (heap != 0 && heap == g_game_heap.load(std::memory_order_acquire)) return "game";
  if (heap != 0 && heap == g_process_heap.load(std::memory_order_acquire)) return "process";
  return "other";
}

// The byte 0x830ACF85 == 2: in a fight (R-12).
int FightFlag() { return g_membase != nullptr && g_membase[0x830ACF85u] == 2 ? 1 : 0; }

// The pages of [base, base + size): first and count.
void PagesOf(uint32_t base, uint64_t size, uint32_t* first, uint32_t* count) {
  *first = base >> 12;
  const uint64_t end_page = (uint64_t(base) + size + 0xFFFu) >> 12;
  *count = uint32_t(end_page - *first);
}

// The bracket's Sink (rb_bracket.h). publish: one game-heap event, in the order the bracket hands them over: the
// table first (K1), then Watch / Unwatch, the counter and the heapseg line, as BASE's bracket end did per event.
// Every caller is inside a game-heap call on this thread (Bracket::Observe inside the export, Bracket::End of a
// create, Bracket::BeforeFree / AfterFree in the free hook). T11 fix 2 (R158-2): the table and the page log both take
// the event's stamp (MemEvent::seq at the event and at a create's end; K18's CurrentMemSeq() + 1 read before the guest
// free, and CurrentMemSeq() after it for a re-add), so a late release removes and unwatches only what is older than it.
void PublishGame(void*, const SpanEvent& e, Why why) {
  g_game_spans.Apply(&e, 1);
  uint32_t first_page = 0, page_count = 0;
  PagesOf(e.base, e.size, &first_page, &page_count);
  // T15g fix 1 F1 (rb_changed.h): g_game_spans changed (a segment event, a K18 early release or a kReadd); noted AFTER
  // the table and its Watch / Unwatch (b2), and (T15g fix 2 G1) directly after them, before the counter and the log
  // line. No host runner compiles this file: the order and the Note are unmeasured here; run C's "[rb] heapseg" lines
  // beside list_changed are the evidence.
  if (e.op == 1) {
    rex::savestate::Watch(first_page, page_count, e.seq);
    NoteWindowChanged();
    rex::savestate::Count(rex::savestate::Counter::kHeapSegAlloc);
  } else {
    rex::savestate::Unwatch(first_page, page_count, e.seq);
    NoteWindowChanged();
    rex::savestate::Count(rex::savestate::Counter::kHeapSegFree);
  }
  if (why == Why::kReadd) {
    REXLOG_ERROR("[rb] heap big free failed: range back in the table base={:08X} size={:X} fight={}", e.base, e.size,
                 FightFlag());
  } else {
    REXLOG_INFO("[rb] heapseg {} base={:08X} size={:X} fight={}{}", e.op == 1 ? '+' : '-', e.base, e.size,
                FightFlag(), why == Why::kEarly ? " early=1" : "");
  }
}

// evict (K19): an op-1 event not inside a game-heap call, on any thread, inside or outside another heap's lock. Reads
// the snapshot and publishes only on an overlap older than the event (EvictOverlap; T11 fix 2: a game segment listed
// by a newer add stays), so a reservation that misses the table costs one lock-free search and nothing else. The
// Unwatch is at the event's stamp too: ListMemObserver's list then watches the new owner's region at the same stamp,
// after this.
void EvictOther(void*, const SpanEvent& e, uint32_t heap) {
  if (g_game_heap.load(std::memory_order_acquire) == 0) return;  // no table yet
  const std::vector<Span> parts = EvictOverlap(g_game_spans, e);
  if (parts.empty()) return;
  // T15g fix 1 F1: only when the eviction took parts out of g_game_spans, after those removals and their Unwatch (b2;
  // unmeasured: no host runner compiles this file). T15g fix 2 G1: the Unwatch calls first, then the Note directly,
  // then the counters and the log lines (no other work between the change and its Note).
  for (const Span& p : parts) {
    uint32_t first_page = 0, page_count = 0;
    PagesOf(p.lo, p.hi - p.lo, &first_page, &page_count);
    rex::savestate::Unwatch(first_page, page_count, e.seq);
  }
  NoteWindowChanged();
  const bool process = heap != 0 && heap == g_process_heap.load(std::memory_order_acquire);
  for (const Span& p : parts) {
    g_evictions.fetch_add(1, std::memory_order_relaxed);
    REXLOG_INFO("[rb] heapseg evict base={:08X} size={:X} by={} fight={}", p.lo, uint64_t(p.hi - p.lo),
                process ? "process" : "other", FightFlag());
  }
}

// unverified (K18): the block's flag says big (or could not be read) and a check failed: nothing was done early, its
// release goes at the event (K11).
void UnverifiedBig(void*, uint32_t block, const BigFreeResult& r) {
  REXLOG_INFO("[rb] heap big free unverified block={:08X} why={} base={:08X} size={:X}", block, BigFreeWhy(r.why),
              r.base, r.size);
}

// mismatch (K18, T12 fix 3 L2): a release in a big free's call met its early range and was not exactly it: a wrong
// layout read (or a release the layout did not predict). Bracket::Observe has dropped it (inside the range, already
// out) or publishes it at the event (overlapping without lying inside); either way it must not pass silently.
std::atomic<uint64_t> g_big_mismatches{0};
void BigMismatch(void*, uint32_t early_lo, uint64_t early_hi, const SpanEvent& late) {
  g_big_mismatches.fetch_add(1, std::memory_order_relaxed);
  REXLOG_ERROR("[rb] heap big free mismatch early={:08X}-{:08X} late={:08X}-{:08X}", early_lo, early_hi, late.base,
               uint64_t(late.base) + late.size);
}

// other_heap (T11 J14, R136's carry): a reservation (op 1) or release (op 2) made inside a call on another heap than
// the game's, as the bracket applies or drops it (at the event, or at the outermost end for a create's): the process
// heap's are logged, so a routing miss into the process heap is visible in the log.
void OtherHeapSegment(void*, const SpanEvent& e, uint32_t heap) {
  if (heap == 0 || heap != g_process_heap.load(std::memory_order_acquire)) return;
  REXLOG_INFO("[rb] heapseg-p {} base={:08X} size={:X} fight={}", e.op == 1 ? '+' : '-', e.base, e.size, FightFlag());
}

const Sink kSink{&PublishGame, &EvictOther, &UnverifiedBig, &BigMismatch, nullptr, &OtherHeapSegment};

// ---- the owner of a call ------------------------------------------------------------------------------------------
// The chain holds kChainMax (rb_chain.h) = 17 entries: lr plus 16 frames, theirs' depth (H3, K5).
struct CallOwner {
  OwnerResult owner{Owner::kUnknown, 0};
  uint32_t start = 0;
  int id = kNoAllocatorId;
  size_t n = 0;
  uint32_t chain[kChainMax] = {};
};

// lr, r1 and r13 as at the hook's entry. No current XThread = a host thread: no walk, kUnknown (H3). The chain is
// HookCallChain's (rb_chain.h, K4): the walk inside StackBounds' stack, or lr alone.
CallOwner OwnerOfCall(uint32_t lr, uint32_t r1, uint32_t r13, int allocator_id) {
  CallOwner c;
  c.id = allocator_id;
  // IsInThread first: GetCallingThread asserts on a thread with no KernelThread.
  if (!rex::kernel::KernelThread::IsInThread()) return c;
  rex::kernel::KernelThread* const thread = rex::kernel::KernelThread::GetCallingThread();
  if (thread == nullptr) return c;
  c.start = thread->GetCreationParams()->start_address;
  c.n = HookCallChain(&ReadGuestBe32, lr, r1, r13, c.chain, kChainMax);
  c.owner = OwnerOf(c.chain, c.n, c.start, allocator_id, &FunctionOfGuest);
  return c;
}

// ---- the 4001D log (H10; R43 D4) ----------------------------------------------------------------------------------
constexpr uint32_t kPage4001D = 0x4001D000u;
std::mutex g_4001d_mu;
std::unordered_map<uint32_t, uint32_t> g_4001d_blocks;  // live blocks touching the page: block -> size

bool Touches4001D(uint32_t block, uint32_t size) {
  const uint64_t end = uint64_t(block) + (size != 0 ? size : 1u);
  return block < kPage4001D + 0x1000u && end > kPage4001D;
}

void Remember4001D(uint32_t block, uint32_t size) {
  std::lock_guard<std::mutex> lock(g_4001d_mu);
  g_4001d_blocks[block] = size;
}

// True when a block being freed touches the page (a remembered block, or one starting in it); *size = its size, 0
// when not remembered.
bool Forget4001D(uint32_t block, uint32_t* size) {
  *size = 0;
  {
    std::lock_guard<std::mutex> lock(g_4001d_mu);
    auto it = g_4001d_blocks.find(block);
    if (it != g_4001d_blocks.end()) {
      *size = it->second;
      g_4001d_blocks.erase(it);
      return true;
    }
  }
  return Touches4001D(block, 0);
}

// The line's fields (H10; T12 review M4, ruling K6): block = the block granted (alloc, realloc: the call's result) or
// handed back (free, realloc-from); size = the size REQUESTED (r5 for alloc, r6 for realloc), not the block granted;
// on free and realloc-from the requested size remembered at its alloc, or 0 when not remembered; heap = the heap the
// call ran on (after routing, or HeapOf for a free); owner, fn, id, start and chain = those of the call that makes
// THIS line: on free, the freeing call's, computed with no allocator ID (id = -1), not the allocating call's.
void Log4001D(const char* op, uint32_t block, uint32_t size, uint32_t heap, const CallOwner& c) {
  std::string chain;
  char hex[12];
  for (size_t i = 0; i < c.n; ++i) {
    std::snprintf(hex, sizeof(hex), i == 0 ? "%08X" : ",%08X", c.chain[i]);
    chain += hex;
  }
  REXLOG_INFO("[rb] 4001D {} block={:08X} size={:X} heap={} owner={} fn={:08X} id={} start={:08X} chain={}", op, block,
              size, HeapName(heap), OwnerText(c.owner.kind), c.owner.function, c.id, c.start, chain);
}

}  // namespace

// ---- the public part ----------------------------------------------------------------------------------------------
bool PrepareHeap(rex::kernel::GuestAddressSpace* memory) {
  if (memory == nullptr || memory->GetVirtualMembase() == nullptr) {
    REXLOG_ERROR("[rb] enable REFUSED: no guest memory for the heap hooks");
    return false;
  }
  std::vector<uint32_t> starts;
  starts.reserve(32768);
  constexpr size_t kMaxEntries = 1u << 20;  // a table without its {0, nullptr} end must not run on forever
  for (size_t i = 0; i < kMaxEntries && kPPCFuncMappings[i].address != 0; ++i) {
    starts.push_back(uint32_t(kPPCFuncMappings[i].address));
  }
  if (starts.empty() || starts.size() >= kMaxEntries) {
    REXLOG_ERROR("[rb] enable REFUSED: function table has {} starts (empty, or no end entry)", starts.size());
    return false;
  }
  for (size_t i = 1; i < starts.size(); ++i) {
    if (starts[i] <= starts[i - 1]) {
      REXLOG_ERROR("[rb] enable REFUSED: function table not sorted and unique at entry {} ({:08X} after {:08X})", i,
                   starts[i], starts[i - 1]);
      return false;
    }
  }
  g_starts.swap(starts);
  g_membase = memory->GetVirtualMembase();
  REXLOG_INFO("[rb] function table: {} starts", g_starts.size());
  const char* log = std::getenv("DOA4_RB_LOG_4001D");
  g_log_4001d = log != nullptr && std::strcmp(log, "1") == 0;
  if (g_log_4001d) REXLOG_INFO("[rb] 4001D log on");
  return true;
}

uint32_t FunctionOfGuest(uint32_t guest_address) {
  return FunctionContaining(g_starts.data(), g_starts.size(), guest_address);
}

// The guest word reader: the walk's (rb_chain.h: only 4-aligned words inside the current stack's [lo, hi), committed
// guest memory) and StackBounds' (rb_chain.h); T11's fiber hooks read a fiber record's two bounds with it. An unaligned
// address, or one in the first 64 KiB (a null pointer's page), is refused; nothing else is checked, so a caller passes
// only addresses the guest itself reads (the PCR, the KTHREAD, the current fiber's record, the stack). No lock: the
// SDK's heap queries take a heap mutex a thread killed at window close could leave held (H9).
bool ReadGuestBe32(uint32_t a, uint32_t* out) {
  if (g_membase == nullptr || (a & 3u) != 0 || a < 0x10000u) return false;
  *out = rex::memory::load_and_swap<uint32_t>(g_membase + a);
  return true;
}

bool InsideHeapCall() { return t_bracket.Depth() > 0; }

uint64_t GameHeapPages() {
  uint64_t pages = 0;
  for (const Span& s : *g_game_spans.Snapshot()) {
    uint32_t first = 0, count = 0;
    PagesOf(s.lo, s.hi - s.lo, &first, &count);
    pages += count;
  }
  return pages;
}

std::vector<Span> GameHeapSpansForRung2() { return *g_game_spans.Snapshot(); }  // T18c (R408 B2): a copy, read only

bool HeapBracketObserve(const rex::savestate::MemEvent& event) {
  return t_bracket.Observe(SpanEvent{event.op, event.base, event.size, event.seq},
                           g_game_heap.load(std::memory_order_acquire), kSink);
}

void StopGameHeapRouting() { g_routing.store(false, std::memory_order_release); }

ProcessHeapScope::ProcessHeapScope() : previous_(t_process_heap_only) { t_process_heap_only = true; }
ProcessHeapScope::~ProcessHeapScope() { t_process_heap_only = previous_; }

}  // namespace doa4::rb

// ---- the hooks (after theirs, heap.cpp:131-229) ---------------------------------------------------------------------
using namespace doa4::rb;

// XMemAlloc: keeps its caller's allocator ID for the RtlAllocateHeap it makes (nested calls restore).
REX_HOOK_RAW(sub_827930E0) {
  const int previous = t_allocator_id;
  t_allocator_id = int((ctx.r4.u32 >> 16) & 0xFFu);
  __imp__sub_827930E0(ctx, base);
  t_allocator_id = previous;
}

// RtlCreateHeap: the first successful create is the process heap; right after it, when its base argument is 0, a
// second create with the same arguments makes the game heap; the caller still gets the process heap.
REX_HOOK_RAW(sub_82795D28) {
  const uint32_t flags = ctx.r3.u32, address = ctx.r4.u32, reserve = ctx.r5.u32, commit = ctx.r6.u32,
                 lock = ctx.r7.u32, parameters = ctx.r8.u32;
  const uint64_t lr = ctx.lr;
  const Bracket::Saved saved = t_bracket.Begin(0);  // the heap is not known until the create returns
  __imp__sub_82795D28(ctx, base);
  const uint32_t heap = ctx.r3.u32;
  uint32_t none = 0;
  const bool first = heap != 0 && g_process_heap.compare_exchange_strong(none, heap, std::memory_order_acq_rel);
  t_bracket.End(saved, heap, g_game_heap.load(std::memory_order_acquire), kSink);
  if (!first) return;
  if (address != 0) {
    REXLOG_ERROR("[rb] game heap not made: the process heap {:08X} was created at a fixed base {:08X}", heap, address);
    return;
  }
  // Pre-reserve and pre-commit 4 MiB for the rollback game heap (vs Xbox default 1 MiB / 64 KiB) with high decommit
  // thresholds so RtlAllocateHeap / RtlFreeHeap do not commit/decommit 64 KiB tail segments mid-fight (which sets
  // NoteWindowChanged / kListChanged and invalidates the rollback window mid-match). Dirty-page COW only saves pages
  // actually written each frame, so untouched pre-committed pages add zero per-frame savestate cost.
  constexpr uint32_t kGameHeapInitBytes = 4u * 1024u * 1024u;
  constexpr uint32_t kNoDecommitThreshold = 0x7FFFFFFFu;
  uint32_t saved_decommit_free = 0, saved_decommit_total = 0;
  const bool patch_params = parameters != 0 && rex::memory::load_and_swap<uint32_t>(base + parameters) >= 20u;
  if (patch_params) {
    saved_decommit_free = rex::memory::load_and_swap<uint32_t>(base + parameters + 12u);
    saved_decommit_total = rex::memory::load_and_swap<uint32_t>(base + parameters + 16u);
    DOA4_RB_ANNOUNCE(base + parameters + 12u, 4);
    rex::memory::store_and_swap<uint32_t>(base + parameters + 12u, kNoDecommitThreshold);
    DOA4_RB_ANNOUNCE(base + parameters + 16u, 4);
    rex::memory::store_and_swap<uint32_t>(base + parameters + 16u, kNoDecommitThreshold);
  }
  ctx.r3.u64 = flags;
  ctx.r4.u64 = address;
  ctx.r5.u64 = reserve > kGameHeapInitBytes ? reserve : kGameHeapInitBytes;
  ctx.r6.u64 = commit > kGameHeapInitBytes ? commit : kGameHeapInitBytes;
  ctx.r7.u64 = lock;
  ctx.r8.u64 = parameters;
  ctx.lr = lr;
  const Bracket::Saved saved_game = t_bracket.Begin(0);
  __imp__sub_82795D28(ctx, base);
  const uint32_t game = ctx.r3.u32;
  if (patch_params) {
    DOA4_RB_ANNOUNCE(base + parameters + 12u, 4);
    rex::memory::store_and_swap<uint32_t>(base + parameters + 12u, saved_decommit_free);
    DOA4_RB_ANNOUNCE(base + parameters + 16u, 4);
    rex::memory::store_and_swap<uint32_t>(base + parameters + 16u, saved_decommit_total);
  }
  // Table first, then routing (T12 fix 3, L1): End publishes the create's kept events (its first segment) to the table
  // as the game heap's (end_heap = game = this create's result; PublishGame never reads g_game_heap), and only then is
  // g_game_heap stored, so no call is routed to the game heap, and no block of it handed out, before its segment is in
  // the table. In the other order an allocation routed there in between could get a block a free would misroute.
  t_bracket.End(saved_game, game, game, kSink);
  if (game != 0) g_game_heap.store(game, std::memory_order_release);
  if (game != 0) {
    REXLOG_INFO("[rb] game heap {:08X} (process heap {:08X})", game, heap);
  } else {
    REXLOG_ERROR("[rb] game heap create failed");
  }
  ctx.r3.u64 = heap;
}

// RtlAllocateHeap: routes the process heap's allocation to the game heap when OwnerOf says the game's.
REX_HOOK_RAW(sub_827962D0) {
  const uint32_t size = ctx.r5.u32, lr = uint32_t(ctx.lr), r1 = ctx.r1.u32, r13 = ctx.r13.u32;
  const int id = t_allocator_id;
  const uint32_t game = g_game_heap.load(std::memory_order_acquire);
  CallOwner who;
  bool known = false;
  if (game != 0 && g_routing.load(std::memory_order_acquire) && !t_reallocating && !t_process_heap_only &&
      ctx.r3.u32 == g_process_heap.load(std::memory_order_acquire)) {
    who = OwnerOfCall(lr, r1, r13, id);
    known = true;
    if (who.owner.kind == Owner::kGame) ctx.r3.u64 = game;
  }
  const uint32_t heap = ctx.r3.u32;
  const Bracket::Saved saved = t_bracket.Begin(heap);
  __imp__sub_827962D0(ctx, base);
  t_bracket.End(saved, heap, g_game_heap.load(std::memory_order_acquire), kSink);
  if (g_log_4001d && !t_reallocating) {
    const uint32_t block = ctx.r3.u32;
    if (block != 0 && Touches4001D(block, size)) {
      if (!known) who = OwnerOfCall(lr, r1, r13, id);
      Log4001D("alloc", block, size, heap, who);
      Remember4001D(block, size);
    }
  }
}

// RtlFreeHeap: the block's heap. Logged before the free, while the block cannot be handed out again (as theirs).
REX_HOOK_RAW(sub_82796BC0) {
  ctx.r3.u64 = HeapOf(ctx.r3.u32, ctx.r5.u32);
  const uint32_t heap = ctx.r3.u32, block = ctx.r5.u32;
  if (g_log_4001d && !t_reallocating && block != 0) {
    uint32_t size = 0;
    if (Forget4001D(block, &size)) {
      Log4001D("free", block, size, heap, OwnerOfCall(uint32_t(ctx.lr), ctx.r1.u32, ctx.r13.u32, kNoAllocatorId));
    }
  }
  const Bracket::Saved saved = t_bracket.Begin(heap);
  // K18: a big game block's range leaves the table before the guest free, which releases it after leaving its lock.
  // T11 fix 2 (R158 "+1"): the early removal's stamp is CurrentMemSeq() + 1 read here, before the guest call: the free's
  // own release takes a stamp at or above it (BaseHeap::Release), and any later owner of the range one above that.
  const uint32_t game = g_game_heap.load(std::memory_order_acquire);
  const uint64_t early_seq = rex::savestate::CurrentMemSeq() + 1;
  const BigFreeResult big =
      t_bracket.BeforeFree(&ReadGuestBe32, block, game, *g_game_spans.Snapshot(), early_seq, kSink);
  __imp__sub_82796BC0(ctx, base);
  if (big.kind == BigFree::kEarly) {
    // RtlFreeHeap: FALSE = failed; a re-add is watched at CurrentMemSeq() read after the call (the range never left).
    t_bracket.AfterFree(ctx.r3.u32 != 0, rex::savestate::CurrentMemSeq(), kSink);
  }
  t_bracket.End(saved, heap, game, kSink);
}

// RtlReAllocateHeap: an existing block follows its heap; a new one (block 0) is routed by its owner, without an ID
// (theirs). Its own allocate and free are its (t_reallocating): not routed again, not logged again.
REX_HOOK_RAW(sub_82796EA8) {
  const uint32_t block = ctx.r5.u32, size = ctx.r6.u32, lr = uint32_t(ctx.lr), r1 = ctx.r1.u32, r13 = ctx.r13.u32;
  const uint32_t game = g_game_heap.load(std::memory_order_acquire);
  CallOwner who;
  bool known = false;
  if (game != 0 && ctx.r3.u32 == g_process_heap.load(std::memory_order_acquire)) {
    bool to_game = false;
    if (block != 0) {
      to_game = InGameHeap(block);
    } else if (g_routing.load(std::memory_order_acquire)) {  // T15 (K3): a new block is routed only while routing is on
      who = OwnerOfCall(lr, r1, r13, kNoAllocatorId);
      known = true;
      to_game = who.owner.kind == Owner::kGame;
    }
    if (to_game) ctx.r3.u64 = game;
  }
  const uint32_t heap = ctx.r3.u32;
  const bool was_reallocating = t_reallocating;
  t_reallocating = true;
  const Bracket::Saved saved = t_bracket.Begin(heap);
  __imp__sub_82796EA8(ctx, base);
  t_bracket.End(saved, heap, g_game_heap.load(std::memory_order_acquire), kSink);
  t_reallocating = was_reallocating;
  if (g_log_4001d && !was_reallocating) {
    const uint32_t result = ctx.r3.u32;
    if (result != 0) {
      uint32_t old_size = 0;
      const bool old_touches = block != 0 && Forget4001D(block, &old_size);
      const bool new_touches = Touches4001D(result, size);
      if (old_touches || new_touches) {
        if (!known) who = OwnerOfCall(lr, r1, r13, kNoAllocatorId);
        if (old_touches) Log4001D("realloc-from", block, old_size, heap, who);
        if (new_touches) {
          Log4001D("realloc", result, size, heap, who);
          Remember4001D(result, size);
        }
      }
    }
  }
}

// RtlSizeHeap: the block's heap.
REX_HOOK_RAW(sub_82795570) {
  ctx.r3.u64 = HeapOf(ctx.r3.u32, ctx.r5.u32);
  const uint32_t heap = ctx.r3.u32;
  const Bracket::Saved saved = t_bracket.Begin(heap);
  __imp__sub_82795570(ctx, base);
  t_bracket.End(saved, heap, g_game_heap.load(std::memory_order_acquire), kSink);
}
