// The heap range table (rollback savestate core, Stage 3, T12 fix 1; ruling K1, ledger R137). Pure; see rb_spans.h.
// AddSpan, SubtractSpan and InSpans were rb_heap.cpp's (T12, 64e725b); the span arithmetic is after
// tarball/doa4-recomp's runtime/netplay/heaps.cpp (GPL-3.0, commit 6f21122). T11 fix 2 (R158-1) gave AddSpan and
// SubtractSpan the order stamp: every part keeps its own stamp, so both walk the list once and emit its parts in order.

#include "rb_spans.h"

#include <algorithm>

namespace doa4::rb {

namespace {

// Appends [lo, hi) at seq to a list being built in address order: nothing when empty, merged into the last span when
// it touches it with the same stamp (so the list stays canonical), else a span of its own.
void Emit(std::vector<Span>& out, uint64_t lo, uint64_t hi, uint64_t seq) {
  if (hi <= lo) return;
  if (!out.empty() && out.back().hi == lo && out.back().seq == seq) {
    out.back().hi = hi;
    return;
  }
  out.push_back({uint32_t(lo), hi, seq});
}

}  // namespace

void AddSpan(std::vector<Span>& spans, uint32_t lo, uint64_t hi, uint64_t seq) {
  if (hi <= lo) return;
  std::vector<Span> out;
  out.reserve(spans.size() + 3);
  uint64_t next = lo;  // the first byte of [lo, hi) not yet emitted
  for (const Span& s : spans) {
    if (s.hi <= lo) {  // wholly below the range
      Emit(out, s.lo, s.hi, s.seq);
      continue;
    }
    if (s.lo >= hi) {  // wholly above: the range's rest first
      Emit(out, next, hi, seq);
      next = hi;
      Emit(out, s.lo, s.hi, s.seq);
      continue;
    }
    // s meets [lo, hi): its part below lo keeps its stamp; a gap of the range before s is the add's; the part inside
    // goes to the newer of the two (the add's only when s is older: strictly below seq); its part above hi keeps its own.
    Emit(out, s.lo, std::max<uint64_t>(s.lo, lo), s.seq);
    const uint64_t a = std::max<uint64_t>(s.lo, lo), b = std::min<uint64_t>(s.hi, hi);
    Emit(out, next, a, seq);
    Emit(out, a, b, s.seq < seq ? seq : s.seq);
    next = b;
    Emit(out, hi, s.hi, s.seq);  // nothing when s ends inside the range
  }
  Emit(out, next, hi, seq);
  spans.swap(out);
}

void SubtractSpan(std::vector<Span>& spans, uint32_t lo, uint64_t hi, uint64_t seq) {
  if (hi <= lo) return;
  std::vector<Span> out;
  out.reserve(spans.size() + 1);
  for (const Span& s : spans) {
    if (s.hi <= lo || s.lo >= hi) {
      Emit(out, s.lo, s.hi, s.seq);
      continue;
    }
    // the parts outside [lo, hi) stay; the part inside stays only when it is not older than the removal (strict)
    Emit(out, s.lo, std::max<uint64_t>(s.lo, lo), s.seq);
    if (s.seq >= seq) Emit(out, std::max<uint64_t>(s.lo, lo), std::min<uint64_t>(s.hi, hi), s.seq);
    Emit(out, std::min<uint64_t>(s.hi, hi), s.hi, s.seq);
  }
  spans.swap(out);
}

bool InSpans(const std::vector<Span>& spans, uint32_t a) {
  auto it = std::upper_bound(spans.begin(), spans.end(), a, [](uint32_t v, const Span& s) { return v < s.lo; });
  if (it == spans.begin()) return false;
  --it;
  return a >= it->lo && uint64_t(a) < it->hi;
}

SpanTable::SpanTable() : current_(new std::vector<Span>()) {}

const std::vector<Span>* SpanTable::Snapshot() const { return current_.load(std::memory_order_acquire); }

bool SpanTable::Contains(uint32_t a) const { return InSpans(*Snapshot(), a); }

void SpanTable::Apply(const SpanEvent* events, size_t count, BeforePublish before_publish, void* arg) {
  if (events == nullptr || count == 0) return;
  const std::vector<Span>* cur = current_.load(std::memory_order_acquire);
  for (int attempt = 0;; ++attempt) {
    auto* copy = new std::vector<Span>(*cur);
    for (size_t i = 0; i < count; ++i) {
      const uint64_t end = uint64_t(events[i].base) + events[i].size;
      if (events[i].op == 1) {
        AddSpan(*copy, events[i].base, end, events[i].seq);
      } else if (events[i].op == 2) {
        SubtractSpan(*copy, events[i].base, end, events[i].seq);
      }
    }
    if (before_publish != nullptr) before_publish(arg, attempt);
    // On failure cur becomes the vector another writer published (acquire): start again from it. The vector replaced
    // on success is never freed (rb_spans.h).
    if (current_.compare_exchange_strong(cur, copy, std::memory_order_release, std::memory_order_acquire)) {
      published_.fetch_add(1, std::memory_order_relaxed);
      return;
    }
    delete copy;
  }
}

uint64_t SpanTable::Published() const { return published_.load(std::memory_order_relaxed); }

}  // namespace doa4::rb
