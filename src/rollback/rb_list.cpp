// The saved list (rollback savestate core, Stage 3, T11; rb_list.h). Pure: no SDK call, no generated code, no lock.
// The image plan is after tarball/doa4-recomp's runtime/game/netplay_state.cpp:211-255 and the physical owners rule
// after its :167-176 and runtime/game/heap.cpp:233-263 (GPL-3.0, commit 6f21122).

#include "rb_list.h"

#include <algorithm>
#include <chrono>
#include <map>
#include <thread>

#include "rb_bracket.h"
#include "rb_changed.h"

namespace doa4::rb {

namespace {

// The 55 ranges (rb_data_owners.inc: census + 16B vRNG + 16B cam vec + 1084B 0x8357A970/C07C + 556B 0x83303A9C..D3C).
constexpr ByteRange kGameData[] = {
#include "rb_data_owners.inc"
};

// Their two holes: the job ring's critical section (netplay_state.cpp:221, reset :235-236) and the asynchronous
// operation's state (:237, reset :238-239).
constexpr ByteRange kHoles[] = {
    {0x830ADBCCu, 0x830ADBCCu + 28u},
    {0x82E476A0u, 0x82E476A0u + 320u},
};

constexpr uint32_t kPage = 0x1000u;

bool PageAligned(uint32_t a) { return (a & (kPage - 1)) == 0; }

void SetBit(PageMask& m, uint32_t byte) { m[byte >> 3] = uint8_t(m[byte >> 3] | (1u << (byte & 7))); }
void ClearBit(PageMask& m, uint32_t byte) { m[byte >> 3] = uint8_t(m[byte >> 3] & ~(1u << (byte & 7))); }

bool AllSet(const PageMask& m) {
  for (uint8_t b : m) {
    if (b != 0xFFu) return false;
  }
  return true;
}
bool AnySet(const PageMask& m) {
  for (uint8_t b : m) {
    if (b != 0) return true;
  }
  return false;
}

}  // namespace

// ---- the image ---------------------------------------------------------------------------------------------------------
const ByteRange* ImageRanges(size_t* count) {
  *count = sizeof(kGameData) / sizeof(kGameData[0]);
  return kGameData;
}

const ByteRange* ImageHoles(size_t* count) {
  *count = sizeof(kHoles) / sizeof(kHoles[0]);
  return kHoles;
}

ImagePlan BuildImagePlanFrom(const ByteRange* ranges, size_t range_count, const ByteRange* holes, size_t hole_count) {
  std::map<uint32_t, PageMask> masks;  // page number -> the bytes saved
  for (size_t i = 0; i < range_count; ++i) {
    for (uint64_t a = ranges[i].start; a < ranges[i].end;) {
      const uint32_t page = uint32_t(a >> 12);
      const uint64_t stop = std::min<uint64_t>(ranges[i].end, (uint64_t(page) + 1) << 12);
      PageMask& m = masks.try_emplace(page, PageMask{}).first->second;
      for (uint64_t b = a; b < stop; ++b) SetBit(m, uint32_t(b & (kPage - 1)));
      a = stop;
    }
  }
  // The holes first, then the split: a page whole only once its holes are out.
  for (size_t i = 0; i < hole_count; ++i) {
    for (uint64_t a = holes[i].start; a < holes[i].end; ++a) {
      auto it = masks.find(uint32_t(a >> 12));
      if (it != masks.end()) ClearBit(it->second, uint32_t(a & (kPage - 1)));
    }
  }
  ImagePlan plan;
  for (const auto& [page, mask] : masks) {
    if (AllSet(mask)) {
      if (!plan.whole.empty() && plan.whole.back().first + plan.whole.back().second == page) {
        ++plan.whole.back().second;
      } else {
        plan.whole.emplace_back(page, 1u);
      }
    } else if (AnySet(mask)) {
      plan.masked.emplace_back(page, mask);
    }
  }
  return plan;
}

ImagePlan BuildImagePlan() {
  size_t n = 0, nh = 0;
  const ByteRange* r = ImageRanges(&n);
  const ByteRange* h = ImageHoles(&nh);
  return BuildImagePlanFrom(r, n, h, nh);
}

// ---- DecideMem ---------------------------------------------------------------------------------------------------------
ListAction DecideMem(const rex::savestate::MemEvent& e, const OwnerResult& owner, bool inside_heap_call,
                     bool overlaps_listed) {
  switch (e.op) {
    case 1:
      return !inside_heap_call && owner.kind == Owner::kGame ? ListAction::kWatch : ListAction::kNone;
    case 2:
      return !inside_heap_call && overlaps_listed ? ListAction::kUnwatch : ListAction::kNone;
    case 3:
      return owner.function == kArenaFunction || owner.function == kFileBlockFunction ? ListAction::kWatch
                                                                                      : ListAction::kNone;
    case 4:
      return overlaps_listed ? ListAction::kUnwatch : ListAction::kNone;
    default:
      return ListAction::kNone;
  }
}

// ---- the physical owner ------------------------------------------------------------------------------------------------
uint32_t PhysicalOwner(const uint32_t* chain, size_t n, FunctionOf f) {
  if (chain == nullptr || f == nullptr) return 0;
  for (size_t i = 0; i < n; ++i) {
    if (IsAllocatorAddress(chain[i])) continue;
    const uint32_t function = f(chain[i]);
    if (function == kPhysicalAllocFunction || function == kPhysicalFreeFunction) continue;
    return function;
  }
  return 0;
}

// ---- pages -------------------------------------------------------------------------------------------------------------
void PagesOfRange(uint32_t lo, uint64_t hi, uint32_t* first, uint32_t* count) {
  *first = lo >> 12;
  if (hi <= lo) {
    *count = 0;
    return;
  }
  const uint64_t end_page = (hi + (kPage - 1)) >> 12;
  *count = uint32_t(end_page - *first);
}

uint64_t PagesOfSpans(const std::vector<Span>& spans) {
  uint64_t pages = 0;
  for (const Span& s : spans) {
    uint32_t first = 0, count = 0;
    PagesOfRange(s.lo, s.hi, &first, &count);
    pages += count;
  }
  return pages;
}

// ---- the state ---------------------------------------------------------------------------------------------------------
ListState::ListState(const WatchOps& ops, size_t end_capacity, bool watch_stacks)
    : ops_(ops),
      slots_(new EndSlot[end_capacity > 0 ? end_capacity : 1]),
      capacity_(end_capacity),
      watch_stacks_(watch_stacks),
      wait_bound_ns_(std::chrono::duration_cast<std::chrono::nanoseconds>(kDrainWaitBound).count()) {}

ListState::~ListState() { delete[] slots_; }

ImageCounts ListState::WatchImage(const ImagePlan& plan, void (*refused)(uint32_t page)) {
  ImageCounts c;
  for (const auto& [first, count] : plan.whole) {
    if (ops_.watch != nullptr) ops_.watch(first, count, 0);  // stamp 0: the image is never released
    ++c.whole_runs;
    c.whole_pages += count;
  }
  for (const auto& [page, mask] : plan.masked) {
    const bool ok = ops_.watch_masked != nullptr && ops_.watch_masked(page, mask.data(), 0);
    if (ok) {
      ++c.masked_pages;
    } else {
      ++c.masked_refused;
      if (refused != nullptr) refused(page);
    }
  }
  return c;
}

ListAction ListState::OnMem(const rex::savestate::MemEvent& e, const OwnerResult& owner, bool inside_heap_call,
                            bool drain) {
  if (e.seq == 0) seq0_.fetch_add(1, std::memory_order_relaxed);  // R158-4: the SDK's wiring check (bar 0)
  if (drain) Drain();
  SpanTable* table = e.op == 1 || e.op == 2 ? &regions_ : e.op == 3 || e.op == 4 ? &physical_ : nullptr;
  const uint64_t hi = uint64_t(e.base) + e.size;
  std::vector<Span> parts;  // R158-1: the listed parts OLDER than the event (a newer add's part is not its to remove)
  if (table != nullptr && (e.op == 2 || e.op == 4)) {
    const auto snapshot = table->Snapshot();
    parts = OlderOverlapOf(*snapshot, e.base, hi, e.seq);
    CountTableSkipped(*snapshot, e.base, hi, e.seq);  // T13 (R163 Minor 1): what the filter dropped
  }
  const ListAction action = DecideMem(e, owner, inside_heap_call, !parts.empty());
  if (table == nullptr) return action;
  if (action == ListAction::kWatch) {
    // J6: Watch first, then the table: a reader may see "listed" a moment after the page is watched, never before.
    uint32_t first = 0, count = 0;
    PagesOfRange(e.base, hi, &first, &count);
    if (ops_.watch != nullptr) ops_.watch(first, count, e.seq);
    const SpanEvent add{1, e.base, e.size, e.seq};
    table->Apply(&add, 1);
    // T15g fix 1 F1 (rb_changed.h): the table changed; noted AFTER the change and its Watch (b2; no host row measures
    // this order).
    NoteWindowChanged();
  } else if (action == ListAction::kUnwatch) {
    // J4: only the older listed parts of the event's range; J6: out of the table first, then Unwatch. Both at e.seq,
    // so a part another thread lists newer between the snapshot and here stays in the table and watched.
    for (const Span& p : parts) {
      const SpanEvent remove{2, p.lo, uint32_t(p.hi - p.lo), e.seq};
      table->Apply(&remove, 1);
      uint32_t first = 0, count = 0;
      PagesOfRange(p.lo, p.hi, &first, &count);
      if (ops_.unwatch != nullptr) ops_.unwatch(first, count, e.seq);
      // F1: after the removal and its Unwatch (b2; unmeasured); kUnwatch means parts were removed.
      NoteWindowChanged();  // G1: directly after this part's removal and Unwatch
    }
  }
  return action;
}

uint64_t ListState::CurrentSeq() const { return ops_.current_seq != nullptr ? ops_.current_seq() : 0; }

StackResult ListState::OnThreadCreated(uint8_t kind, uint32_t lo, uint32_t hi, bool drain) {
  if (drain) DrainWaiting();  // J18: never skip a drain another thread is running
  if (kind != 1) return StackResult::kIgnored;
  if (!PageAligned(lo) || !PageAligned(hi) || lo >= hi) {
    misaligned_.fetch_add(1, std::memory_order_relaxed);
    return StackResult::kMisaligned;
  }
  uint32_t first = 0, count = 0;
  PagesOfRange(lo, hi, &first, &count);
  // R158-2: the stamp read now, after the stack exists (the created event comes after AllocateStack): at or above the
  // stack's allocation, below its later release. Mode 2 (!watch_stacks_) skips ops_.watch because rb_driver snapshots
  // live thread stacks directly in HostBlock.
  if (watch_stacks_ && ops_.watch != nullptr) ops_.watch(first, count, CurrentSeq());
  // F1 (cautious, T15g fix 1): no table here, but the watched set changed (a kind-1 thread's stack); after the Watch
  // (b2; unmeasured), directly (G1: before the counters). Cost: each kind-1 thread start marks its frame.
  NoteWindowChanged();
  if (watch_stacks_) {
    thread_stack_pages_.fetch_add(count, std::memory_order_relaxed);
    threads_watched_.fetch_add(1, std::memory_order_relaxed);
  }
  return StackResult::kWatched;
}

StackResult ListState::OnThreadEnded(uint8_t kind, uint32_t lo, uint32_t hi) {
  if (kind != 1) return StackResult::kIgnored;
  if (!PageAligned(lo) || !PageAligned(hi) || lo >= hi) {
    misaligned_.fetch_add(1, std::memory_order_relaxed);
    return StackResult::kMisaligned;
  }
  return FillEndSlot(next_.fetch_add(1, std::memory_order_acq_rel), lo, hi);
}

StackResult ListState::FillEndSlot(uint64_t claim, uint32_t lo, uint32_t hi) {
  if (claim >= capacity_) {
    overflow_.store(true, std::memory_order_release);
    return StackResult::kFull;
  }
  slots_[claim].lo = lo;
  slots_[claim].hi = hi;
  // R158 "+1": read at the push, which runs before XThread::FreeStack on every route (review M1). Above the stack's own
  // watch even with no change since its creation; below any new owner's watch (that follows the release's stamp).
  slots_[claim].seq = CurrentSeq() + 1;
  slots_[claim].state.store(1, std::memory_order_release);
  return StackResult::kQueued;
}

uint64_t ListState::ClaimEndSlotForTest() { return next_.fetch_add(1, std::memory_order_acq_rel); }

StackResult ListState::FillEndSlotForTest(uint64_t claim, uint32_t lo, uint32_t hi) {
  return FillEndSlot(claim, lo, hi);
}

StackResult ListState::OnFiberCreated(uint32_t lo, uint32_t hi, bool drain) {
  if (drain) DrainWaiting();  // J18
  if (!PageAligned(lo) || !PageAligned(hi) || lo >= hi) {
    misaligned_.fetch_add(1, std::memory_order_relaxed);
    return StackResult::kMisaligned;
  }
  uint32_t first = 0, count = 0;
  PagesOfRange(lo, hi, &first, &count);
  const uint64_t seq = CurrentSeq();  // R158-2: read after the guest CreateFiber returned (the stack exists)
  if (watch_stacks_ && ops_.watch != nullptr) ops_.watch(first, count, seq);
  const SpanEvent add{1, lo, hi - lo, seq};
  fibers_.Apply(&add, 1);
  NoteWindowChanged();  // F1: after the Watch and the table (b2; unmeasured), directly (G1: before the counter)
  if (watch_stacks_) fibers_watched_.fetch_add(1, std::memory_order_relaxed);
  return StackResult::kWatched;
}

StackResult ListState::OnFiberDeleted(uint32_t lo, uint32_t hi) {
  if (!PageAligned(lo) || !PageAligned(hi) || lo >= hi) {
    misaligned_.fetch_add(1, std::memory_order_relaxed);
    return StackResult::kMisaligned;
  }
  // R158 "+1": read first, before the original DeleteFiber releases the stack (the hook calls this before it).
  const uint64_t seq = CurrentSeq() + 1;
  const auto snapshot = fibers_.Snapshot();
  const std::vector<Span> parts = OlderOverlapOf(*snapshot, lo, hi, seq);
  CountTableSkipped(*snapshot, lo, hi, seq);  // T13 (R163 Minor 1)
  if (parts.empty()) return StackResult::kIgnored;
  for (const Span& p : parts) {  // J6's order: out of the table, then Unwatch
    const SpanEvent remove{2, p.lo, uint32_t(p.hi - p.lo), seq};
    fibers_.Apply(&remove, 1);
    uint32_t first = 0, count = 0;
    PagesOfRange(p.lo, p.hi, &first, &count);
    if (watch_stacks_ && ops_.unwatch != nullptr) ops_.unwatch(first, count, seq);
    // F1: after the removal and its Unwatch (b2; unmeasured); not on kIgnored (nothing changed). G1: per part.
    NoteWindowChanged();
  }
  return StackResult::kUnwatched;
}

size_t ListState::Drain() {
  bool expected = false;
  if (!draining_.compare_exchange_strong(expected, true, std::memory_order_acq_rel)) return 0;  // another drainer
  return DrainHeld();
}

size_t ListState::DrainWaiting() {
  const auto deadline =
      std::chrono::steady_clock::now() + std::chrono::nanoseconds(wait_bound_ns_.load(std::memory_order_relaxed));
  for (;;) {
    bool expected = false;
    if (draining_.compare_exchange_strong(expected, true, std::memory_order_acq_rel)) return DrainHeld();
    if (std::chrono::steady_clock::now() >= deadline) {
      drain_wait_timeouts_.fetch_add(1, std::memory_order_relaxed);  // proceed undrained: counted, never a hang
      return 0;
    }
    std::this_thread::yield();
  }
}

void ListState::SetDrainWaitBound(std::chrono::nanoseconds bound) {
  wait_bound_ns_.store(int64_t(bound.count()), std::memory_order_relaxed);
}

// T11 fix 2 (R158-3, review M1): the drain passes a slot still being written (claimed, state 0) instead of stopping
// there, and drains every ready slot (state 1) up to the claims made (bounded by the capacity). drained_ advances only
// over the contiguous prefix of drained slots (state 2), so a passed slot is reached again by the next drain and
// drained once it is ready; a slot goes 1 -> 2 only here, under draining_ (one drainer at a time), so none is drained
// twice. Why passing is safe: a passed slot belongs to a thread A whose push has claimed it and not yet written it, and
// A's own stack cannot be released before A's push completes, since every route pushes before XThread::FreeStack
// (review M1, SDK xthread.cpp: FreeStack runs only in ~XThread, after that destructor's own ended site; the Execute
// return, Exit and Terminate sites run while the XThread is alive, so before its destructor; the ended observer
// pushes synchronously). So no new owner can be on A's range while its slot is passed, and when A's
// entry is drained later its stamp (A's push read + 1) is below any later owner's watch: the late Unwatch skips it.
// Even a second Unwatch of an entry would clear nothing newer than the entry, for the same reason.
size_t ListState::DrainHeld() {
  size_t drained = 0;
  const uint64_t claimed = std::min<uint64_t>(next_.load(std::memory_order_acquire), capacity_);
  uint64_t prefix = drained_.load(std::memory_order_relaxed);
  bool contiguous = true;
  for (uint64_t i = prefix; i < claimed; ++i) {
    EndSlot& slot = slots_[i];
    const uint32_t state = slot.state.load(std::memory_order_acquire);
    if (state == 1) {
      uint32_t first = 0, count = 0;
      PagesOfRange(slot.lo, slot.hi, &first, &count);
      // T13 (R163 Minor 1): the net count drops by the pages this Unwatch cleared, read as the page log's
      // UnwatchSkippedPages() delta around it (a page a newer Watch holds stays watched and stays counted). An
      // Unwatch another thread makes at the same moment can land in the delta: clamped to the count, a log count only.
      const uint64_t skipped_before =
          (watch_stacks_ && ops_.unwatch_skipped != nullptr) ? ops_.unwatch_skipped() : 0;
      if (watch_stacks_ && ops_.unwatch != nullptr) ops_.unwatch(first, count, slot.seq);
      // F1 (cautious, T15g fix 1): no table here, but the watched set changed (an ended thread's stack unwatched);
      // after the Unwatch (b2; unmeasured), directly (G1: before the count and the slot's state). Cost: each drain of a
      // kind-1 thread's end marks its frame.
      NoteWindowChanged();
      if (watch_stacks_) {
        const uint64_t skipped = ops_.unwatch_skipped != nullptr ? ops_.unwatch_skipped() - skipped_before : 0;
        thread_stack_pages_.fetch_sub(count - std::min<uint64_t>(skipped, count), std::memory_order_relaxed);
      }
      slot.state.store(2, std::memory_order_release);
      ++drained;
      drained_count_.fetch_add(1, std::memory_order_relaxed);
    } else if (state != 2) {
      contiguous = false;  // claimed, still being written: passed, drained by a later drain
      continue;
    }
    if (contiguous) prefix = i + 1;
  }
  drained_.store(prefix, std::memory_order_release);
  draining_.store(false, std::memory_order_release);
  return drained;
}

ListCounts ListState::Counts() const {
  ListCounts c;
  c.region_pages = PagesOfSpans(*regions_.Snapshot());
  c.physical_pages = PagesOfSpans(*physical_.Snapshot());
  c.thread_stack_pages = thread_stack_pages_.load(std::memory_order_relaxed);
  c.fiber_stack_pages = PagesOfSpans(*fibers_.Snapshot());
  c.threads_watched = threads_watched_.load(std::memory_order_relaxed);
  c.fibers_watched = fibers_watched_.load(std::memory_order_relaxed);
  c.misaligned = misaligned_.load(std::memory_order_relaxed);
  c.end_queued = uint32_t(std::min<uint64_t>(next_.load(std::memory_order_acquire), capacity_));
  c.end_drained = drained_count_.load(std::memory_order_relaxed);
  c.end_overflow = overflow_.load(std::memory_order_acquire);
  c.drain_wait_timeouts = drain_wait_timeouts_.load(std::memory_order_relaxed);
  c.seq0_events = seq0_.load(std::memory_order_relaxed);
  c.table_skipped = table_skipped_.load(std::memory_order_relaxed);
  return c;
}

void ListState::CountTableSkipped(const std::vector<Span>& spans, uint32_t lo, uint64_t hi, uint64_t seq) {
  std::vector<Span> dropped = OverlapOf(spans, lo, hi);
  dropped.erase(std::remove_if(dropped.begin(), dropped.end(), [seq](const Span& p) { return p.seq < seq; }),
                dropped.end());
  if (!dropped.empty()) table_skipped_.fetch_add(PagesOfSpans(dropped), std::memory_order_relaxed);
}

}  // namespace doa4::rb
