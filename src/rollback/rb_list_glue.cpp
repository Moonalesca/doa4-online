// The saved list's glue (rollback savestate core, Stage 3, T11; plan M7; brief rulings J4-J12). Rollback target only
// (dead_or_alive_4_rb). It wires the pure list (rb_list.h) to the exe: the one MemObserver and the ThreadObserver
// rb_main.cpp sets at Enable, the guest fiber hooks, the frame switch, the "[rb] list" lines; Watch / Unwatch /
// WatchMasked are the SDK's.
//
// The MemObserver: every memory event the SDK's four exports deliver comes here, on the thread that made it, while
// the switch is on. The heap bracket first (rb_heap.h): inside_heap_call is true inside ANY bracketed heap call, the
// process heap's included (T12 fix 1, ruling K3), and such an event is T12's or the process heap's, so DecideMem gives
// kNone for it and nothing is watched twice. The bracket also acts on events outside any heap call (T12 fix 2, K19: an
// op 1 there takes what it overlaps out of the game heap's table) and still answers false for them. Then the list
// (J4): an op 1 outside a heap call is owned by OwnerOf over the event's chain (J7), an op 3 by PhysicalOwner (J5).
//
// Locks (J6, J9): none here. The ended-thread event (TerminateTitle at window close may deliver it while killed guest
// threads hold the page log's lock) only pushes onto the list's end queue (and reads CurrentMemSeq: one atomic load);
// the queue is drained at the start of the calls that may Watch, on a guest thread outside any heap bracket. The
// created-thread observer and the CreateFiber hook wait (up to 100 ms, counted on the bound) for a drain another thread
// is running (J18, ListState::DrainWaiting); the memory observer and the frame switch skip it.
//
// Order (T11 fix 2, ledger R155, R158): every Watch and Unwatch here carries the SDK's order stamp, and the page log
// clears a page only for an Unwatch strictly newer than the page's Watch. A memory event's stamp is its change's
// (MemEvent::seq); a created thread's or fiber's stack is watched at CurrentMemSeq() read after the stack exists; an
// ended thread's queue entry and a fiber delete carry CurrentMemSeq() + 1 read before the stack's release. So a late
// release event, a late drain or a late fiber delete never unwatches a range a newer owner watched, whatever the order
// the events arrive in (review I1, M2, M3); the drain-before-Watch order of J9 and J18 is no longer what protects the
// new owner, it only keeps the end queue short.
//
// Per-thread state (J13, observation 0919): no thread_local here. InsideHeapCall reads rb_heap.cpp's t_bracket through
// its accessor only. The fight's list counters (g_miss_at_start, the fiber sums) are written and read by the driver's
// cut on the main thread only (ListFrame returns on any other thread; T15: the driver calls ListFightStart,
// ListFrameSealed and ListFightStop inside its cut).
//
// T15 (ledger R214 K1, brief P2): ListFrame's own Start / Boundary / Stop switch is replaced by the driver
// (rb_driver.h): ListFrame drains, then calls DriverCut as its last step; never two drivers.

#include "rollback/rb_list.h"
#include "rollback/rb_chain.h"
#include "rollback/rb_driver.h"
#include "rollback/rb_fiber.h"
#include "rollback/rb_heap.h"
#include "rollback/rb_owner.h"

#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>

#include <rex/kernel/object/kernel_thread.h>
#include <rex/kernel/thread_state.h>
#include <rex/logging/log_category.h>
#include <rex/ppc/context.h>
#include <rex/ppc/hook.h>
#include <rex/savestate.h>

#include "net/np_session.h"  // T18c: the events line's closed_np (np::Active, np::CurrentFrame)

extern "C" {
REX_EXTERN(__imp__sub_827924A0);  // CreateFiber(size, function, parameter): returns the fiber record
REX_EXTERN(__imp__sub_82792588);  // DeleteFiber(record)
}

namespace doa4::rb {

namespace {

void SdkWatch(uint32_t first_page, uint32_t page_count, uint64_t seq) {
  rex::savestate::Watch(first_page, page_count, seq);
}
void SdkUnwatch(uint32_t first_page, uint32_t page_count, uint64_t seq) {
  rex::savestate::Unwatch(first_page, page_count, seq);
}
bool SdkWatchMasked(uint32_t page, const uint8_t* mask, uint64_t seq) {
  return rex::savestate::WatchMasked(page, *reinterpret_cast<const uint8_t(*)[kMaskBytes]>(mask), seq);
}
uint64_t SdkCurrentSeq() { return rex::savestate::CurrentMemSeq(); }
uint64_t SdkUnwatchSkipped() { return rex::savestate::UnwatchSkippedPages(); }

// ---- set once at Enable (PrepareList), before any guest thread exists; never freed --------------------------------
ListState* g_list = nullptr;
ImageCounts g_image{};

// ---- the fight's list counters (the driver's cut on the main thread only) ---------------------------------------------
uint64_t g_miss_at_start = 0;
// T13 (plan Step 4, D2): the fiber counters over the fight, from TakeCounts after each fight frame's Boundary (one of
// the two callers of TakeCounts, beside ListFightStart's discarding take at Start).
uint64_t g_fib_new_sum = 0, g_fib_del_sum = 0;
uint32_t g_fib_new_max = 0, g_fib_del_max = 0;

// The current XThread when it is a guest thread, else null (a host thread, or one with no XThread). IsInThread first:
// GetCurrentThread asserts on a thread with no XThread.
rex::kernel::KernelThread* CurrentGuestThread() {
  if (!rex::kernel::KernelThread::IsInThread()) return nullptr;
  rex::kernel::KernelThread* const thread = rex::kernel::KernelThread::GetCallingThread();
  return thread != nullptr && thread->IsGuestThread() ? thread : nullptr;
}

// J9: the end queue is drained only on a guest thread outside any heap bracket.
bool MayDrain() { return CurrentGuestThread() != nullptr && !InsideHeapCall(); }

// J5 / J7: the event's chain, T12's HookCallChain from the event's lr and r1 (the SDK's read_sp_lr seam read them from
// this thread's context at the export) and r13 from the same context (np_det.cpp's route); no context: empty.
size_t EventChain(const rex::savestate::MemEvent& e, rex::kernel::KernelThread* thread, uint32_t* out) {
  if (thread == nullptr) return 0;
  rex::kernel::ThreadState* const state = thread->GetThreadState();
  if (state == nullptr || state->GetContext() == nullptr) return 0;
  return HookCallChain(&ReadGuestBe32, e.lr, e.r1, state->GetContext()->r13.u32, out, kChainMax);
}

void LogRefusedMask(uint32_t page) {
  REXLOG_ERROR("[rb] list image mask refused: page={:08X} (WatchMasked false)", page << 12);
}

// The "[rb] list pages" line's fields (review M4):
//   listed now (a table snapshot): game_heap, regions, physical, fiber_stacks;
//   listed now, as a net count (+ at a created kind-1 thread's Watch, - at its entry's drain): thread_stacks;
//   counted ever (since Enable): threads, fibers, misaligned, endq (claims, a claim still being written included),
//     drained (entries drained), drain_wait_timeouts;
//   requested: image_whole (pages Watch was asked for; Watch returns nothing);
//   granted / refused: image_masked (WatchMasked returned true), masked_refused (it returned false).
// "Listed" is this list's own record: an Unwatch another part made, or one the page log skipped for a newer stamp,
// does not show here (the stop line's unwatch_skipped counts the skips).
void LogList() {
  const ListCounts c = g_list->Counts();
  REXLOG_INFO(
      "[rb] list pages: image_whole={} image_masked={} masked_refused={} game_heap={} regions={} physical={} "
      "thread_stacks={} fiber_stacks={} (threads={} fibers={} misaligned={}) endq={} drained={} overflow={} "
      "drain_wait_timeouts={}",
      g_image.whole_pages, g_image.masked_pages, g_image.masked_refused, GameHeapPages(), c.region_pages,
      c.physical_pages, c.thread_stack_pages, c.fiber_stack_pages, c.threads_watched, c.fibers_watched, c.misaligned,
      c.end_queued, c.end_drained, c.end_overflow ? 1 : 0, c.drain_wait_timeouts);
}

// A fiber record's stack: [[rec + 12], [rec + 4]) (the guest CreateFiber's stores; rb_chain.h).
bool FiberBounds(uint32_t record, uint32_t* low, uint32_t* top) {
  return ReadGuestBe32(record + 12u, low) && ReadGuestBe32(record + 4u, top);
}

}  // namespace

bool PrepareList() {
  // Mode 2 (watch_stacks = false): REX_STACK_STORE_* are exempt from the store-map test; live thread & fiber stacks
  // are saved and restored directly in HostBlock by rb_driver instead of page-logged via Watch/Unwatch.
  g_list = new ListState(WatchOps{&SdkWatch, &SdkUnwatch, &SdkWatchMasked, &SdkCurrentSeq, &SdkUnwatchSkipped},
                         kEndQueueCapacity, /*watch_stacks=*/false);
  const ImagePlan plan = BuildImagePlan();
  g_image = g_list->WatchImage(plan, &LogRefusedMask);
  REXLOG_INFO("[rb] list image: whole runs={} pages={} masked={} refused={}", g_image.whole_runs, g_image.whole_pages,
              g_image.masked_pages, g_image.masked_refused);
  return true;
}

void ListMemObserver(const rex::savestate::MemEvent& event) {
  const bool inside_heap_call = HeapBracketObserve(event);
  ListState* const list = g_list;
  if (list == nullptr) return;
  rex::kernel::KernelThread* const thread = CurrentGuestThread();
  OwnerResult owner{Owner::kUnknown, 0};
  if (thread != nullptr && ((event.op == 1 && !inside_heap_call) || event.op == 3)) {
    uint32_t chain[kChainMax] = {};
    const size_t n = EventChain(event, thread, chain);
    if (event.op == 1) {
      // J7: the creation start, compared as a thread start; no allocator ID outside a heap call.
      owner = OwnerOf(chain, n, thread->GetCreationParams()->start_address, kNoAllocatorId, &FunctionOfGuest);
    } else {
      owner = OwnerResult{Owner::kUnknown, PhysicalOwner(chain, n, &FunctionOfGuest)};
    }
  }
  list->OnMem(event, owner, inside_heap_call, thread != nullptr && !InsideHeapCall());
}

void ListThreadObserver(const rex::savestate::ThreadEvent& event) {
  ListState* const list = g_list;
  if (list == nullptr) return;
  const uint8_t kind = rex::savestate::KindOfStart(event.start);  // pure, no lock
  if (event.op == 1) {
    if (list->OnThreadCreated(kind, event.stack_lo, event.stack_hi, MayDrain()) == StackResult::kMisaligned) {
      REXLOG_ERROR("[rb] list thread stack not page aligned: id={} start={:08X} lo={:08X} hi={:08X} (not watched)",
                   event.id, event.start, event.stack_lo, event.stack_hi);
    }
  } else if (event.op == 2) {
    list->OnThreadEnded(kind, event.stack_lo, event.stack_hi);  // J9: a push only (no Watch, Unwatch, lock or log)
  }
}

void ListFrame(::PPCContext& ctx, uint8_t* base) {
  ListState* const list = g_list;
  if (list == nullptr) return;
  rex::kernel::KernelThread* const thread = CurrentGuestThread();
  if (thread == nullptr || !thread->IsMainThread()) return;
  if (!InsideHeapCall()) list->Drain();
  DriverCut(ctx, base);  // T15 (K1): the driver's cut, the last step before the original frame function
}

// T15 (Q4): what ListFrame's removed switch did at a fight's start, after each Boundary and after Stop, now called by
// the driver inside its cut (main thread).
void ListFightStart() {
  if (g_list == nullptr) return;
  LogList();
  g_miss_at_start = rex::savestate::MissCalls();
  rex::savestate::FrameCounts discard{};
  rex::savestate::TakeCounts(&discard);
  g_fib_new_sum = g_fib_del_sum = 0;
  g_fib_new_max = g_fib_del_max = 0;
}

void ListFrameSealed() {
  rex::savestate::FrameCounts counts{};
  rex::savestate::TakeCounts(&counts);
  g_fib_new_sum += counts.fib_new;
  g_fib_del_sum += counts.fib_del;
  g_fib_new_max = counts.fib_new > g_fib_new_max ? counts.fib_new : g_fib_new_max;
  g_fib_del_max = counts.fib_del > g_fib_del_max ? counts.fib_del : g_fib_del_max;
  // T18c (G4-R2 as G4-F M2 (a), ledger R404 (2)): the sealed frame's SDK event counts, from this one take, printed
  // only when one of the 12 is non-zero. closed_np: the np frame that just closed (this cut's block carries
  // CurrentFrame(); the sealed frame is the one before), -1 when np is off.
  const bool any = counts.va_alloc | counts.va_free | counts.pa_alloc | counts.pa_free | counts.thr_new |
                   counts.thr_end | counts.susp | counts.detector | counts.heap_seg_alloc | counts.heap_seg_free |
                   counts.fib_new | counts.fib_del;
  if (any) {
    static const bool verbose = []() {
      const char* e = std::getenv("DOA4_RB_VERBOSE_LOG");
      return e != nullptr && e[0] == '1';
    }();
    if (verbose || counts.detector != 0 || counts.susp != 0) {
      const int64_t closed_np = doa4::np::Active() ? int64_t(doa4::np::CurrentFrame()) - 1 : -1;
      REXLOG_INFO("[rb] events closed_np={} va=+{}/-{} pa=+{}/-{} thr=+{}/-{} seg=+{}/-{} fib=+{}/-{} susp={} det={}",
                  closed_np, counts.va_alloc, counts.va_free, counts.pa_alloc, counts.pa_free, counts.thr_new,
                  counts.thr_end, counts.heap_seg_alloc, counts.heap_seg_free, counts.fib_new, counts.fib_del,
                  counts.susp, counts.detector);
    }
  }
}

const ListState* ListStateForRung2() { return g_list; }

// T16c (rulings Z5; ledger R288): the fight's guest CreateFiber / DeleteFiber sums as they stand, never TakeCounts.
// Written by ListFightStart and ListFrameSealed, which the driver calls inside its cut (main thread); read by the
// judge from AtCut, inside the same cut, on the same thread.
void FiberEventSums(uint64_t* made, uint64_t* freed) {
  *made = g_fib_new_sum;
  *freed = g_fib_del_sum;
}

void ListFightStop(const FightTotals& t) {
  ListState* const list = g_list;
  if (list == nullptr) return;
  const uint64_t misses = rex::savestate::MissCalls() - g_miss_at_start;
  // The old fields: fight frames = the Boundary calls of the fight (with no load: the last frame number); sealed = one
  // fewer; kept frames = the ring's (the log's) at Stop; pages and overflow over them, read before Stop.
  // T11 fix 2 (R158-4): unwatch_skipped = the page log's UnwatchSkippedPages() (counted ever since the process
  // started: pages an Unwatch left watched because a newer Watch held them); drain_timeouts = J18's count (counted ever);
  // seq0 = memory events the list received with seq 0 (counted ever; the SDK's wiring check, bar 0).
  // T13: table_skipped = the list's own stamp filter's drops (counted ever; R163 Minor 1, rb_list.h ListCounts);
  // fib_new / fib_del = the guest CreateFiber / DeleteFiber hooks below (T15g fix 1 F2: record != 0) over this fight's
  // frames, sums and the largest frame (D2); rb_fiber's host flows are no longer counted (the product binds no counter).
  // T15 (P7): last = the open frame at Stop; not_loadable by R-17 reason; park = ParkOthers' answers; park_us and
  // boundary_us (sum, max; waited = cuts that waited above 0 us); det = detector writes in sealed frames, by site;
  // kind3_miss; sealed_pages (every sealed frame); bytes_max (the largest host block); cuts_refused (CutBegin false);
  // stop_deferred; loads by result; gpu_none (DrainGpu kNoGpu, the load went on).
  // T15g fix 1 F1: not_loadable 5= and 6= (kRoundCrossed, kListChanged); list_changed (cuts whose take found the window
  // changed, a sealed frame marked 6 or keeping an earlier reason) and load_refused_changed (LoadFrame refused while
  // the flag was set), at the end of the line.
  // T15f (plan R-22): det_keys = the fight's first 16 distinct detector page keys (hex, in order of arrival, comma
  // separated; "none" when the fight's sealed frames kept none), at the very end.
  char det_keys[16 * 9 + 8] = "none";
  {
    size_t at = 0;
    for (uint32_t i = 0; i < t.det_key_count && i < FightTotals::kDetKeysKept; ++i) {
      const int w = std::snprintf(det_keys + at, sizeof det_keys - at, i == 0 ? "%X" : ",%X", t.det_keys[i]);
      if (w <= 0 || size_t(w) >= sizeof det_keys - at) break;
      at += size_t(w);
    }
  }
  const ListCounts c = list->Counts();
  REXLOG_INFO(
      "[rb] list stop: fight frames={} sealed={} misses={} kept frames {}-{} ({}): pages sum={} max={} overflow sum={} "
      "max={} unwatch_skipped={} table_skipped={} drain_timeouts={} seq0={} fib_new={} fib_new_max={} fib_del={} "
      "fib_del_max={} last={} not_loadable 1={} 2={} 3={} 4={} 5={} 6={} park parked={} timeout={} unlisted={} park_us sum={} "
      "max={} waited={} boundary_us sum={} max={} det={} det_sites={}/{}/{}/{}/{}/{}/{} kind3_miss={} sealed_pages "
      "sum={} max={} bytes_max={} cuts_refused={} stop_deferred={} loads ok={} not_loadable={} sites_differ={} "
      "gpu_busy={} fiber_running={} no_memory={} not_at_cut={} protect={} gpu_none={} records_skipped={} "
      "list_changed={} load_refused_changed={} det_keys={}",
      t.boundaries, t.boundaries > 0 ? t.boundaries - 1 : 0, misses, t.kept_first, t.kept_last, t.kept, t.pages_sum,
      t.pages_max, t.overflow_sum, t.overflow_max, rex::savestate::UnwatchSkippedPages(), c.table_skipped,
      c.drain_wait_timeouts, c.seq0_events, g_fib_new_sum, g_fib_new_max, g_fib_del_sum, g_fib_del_max, t.last,
      t.not_loadable[1], t.not_loadable[2], t.not_loadable[3], t.not_loadable[4], t.not_loadable[5],
      t.not_loadable[6], t.park_parked, t.park_timeout,
      t.park_unlisted, t.park_us_sum, t.park_us_max, t.park_waited, t.boundary_us_sum, t.boundary_us_max, t.det_count,
      t.det_site[0], t.det_site[1], t.det_site[2], t.det_site[3], t.det_site[4], t.det_site[5], t.det_site[6],
      t.kind3_miss, t.sealed_pages_sum, t.sealed_pages_max, t.bytes_max, t.cuts_refused, t.stop_deferred, t.loads[0],
      t.loads[1], t.loads[2], t.loads[3], t.loads[4], t.loads[5], t.loads[6], t.loads[7], t.gpu_none,
      t.records_skipped, t.list_changed, t.load_refused_changed, det_keys);
  // T13 (plan Step 4, R-14): the flows now; headroom = the lowest saved rsp seen at a switch-out that was later resumed,
  // minus the stack's limit (fix 1, K6: the field's name says so; FiberStats::min_headroom).
  const FiberStats f = GetFiberStats();
  REXLOG_INFO("[rb] fibers flows={} initial={} free={} created={} restarted={} cross_thread={} min_headroom_resumed={} "
              "(serial {})",
              f.flows, f.initial, f.free, f.created, f.restarted, f.cross_thread,
              f.have_headroom ? std::to_string(f.min_headroom) : std::string("none"), f.min_serial);
}

}  // namespace doa4::rb

// ---- the fiber hooks (J12) ---------------------------------------------------------------------------------------------
using namespace doa4::rb;

// CreateFiber: its stack comes from MmCreateKernelStack, which sends no event. After the original (the stack exists),
// the list drains and watches [low, top) of the record it returns (r3; 0 = failed).
// T15g fix 1 F2 (review C-I2): Count(kFibNew) here, after the original, for every record it returned (the SDK counts
// nothing while the switch is off); the window-changed flag (F1) is set by OnFiberCreated when it lists the stack.
REX_HOOK_RAW(sub_827924A0) {
  __imp__sub_827924A0(ctx, base);
  ListState* const list = g_list;
  const uint32_t record = ctx.r3.u32;
  if (record != 0) rex::savestate::Count(rex::savestate::Counter::kFibNew);
  if (list == nullptr || record == 0) return;
  uint32_t low = 0, top = 0;
  if (!FiberBounds(record, &low, &top)) {
    REXLOG_ERROR("[rb] list fiber record {:08X} unreadable (stack not watched)", record);
    return;
  }
  if (list->OnFiberCreated(low, top, MayDrain()) == StackResult::kMisaligned) {
    REXLOG_ERROR("[rb] list fiber stack not page aligned: record={:08X} low={:08X} top={:08X} (not watched)", record,
                 low, top);
  }
}

// DeleteFiber(record in r3; it calls MmDeleteKernelStack(top = [rec + 4], low = [rec + 12]) then XMemFree(record)):
// the stack is unwatched BEFORE the original releases it, so a reuse can only follow the unwatch. T11 fix 2: the
// stamp (CurrentMemSeq() + 1) is read inside OnFiberDeleted, here, before the original: the release inside it takes a
// stamp at or above it, and a later owner of the range watches above that.
// T15g fix 1 F2 (review C-I2): Count(kFibDel) here, before the original, for every record != 0; the window-changed flag
// (F1) is set by OnFiberDeleted when it unlists the stack (not for a record it never listed: kIgnored).
REX_HOOK_RAW(sub_82792588) {
  ListState* const list = g_list;
  const uint32_t record = ctx.r3.u32;
  if (record != 0) rex::savestate::Count(rex::savestate::Counter::kFibDel);
  if (list != nullptr && record != 0) {
    uint32_t low = 0, top = 0;
    if (!FiberBounds(record, &low, &top)) {
      REXLOG_ERROR("[rb] list fiber record {:08X} unreadable at delete (stack left watched)", record);
    } else if (list->OnFiberDeleted(low, top) == StackResult::kMisaligned) {
      REXLOG_ERROR("[rb] list fiber stack not page aligned at delete: record={:08X} low={:08X} top={:08X}", record,
                   low, top);
    }
  }
  __imp__sub_82792588(ctx, base);
}
