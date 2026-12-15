// The heap bracket's bookkeeping (rollback savestate core, Stage 3, T12 fix 2; rulings K11, K12, K18, K19; ledger
// R140, R143). Pure; see rb_bracket.h.

#include "rb_bracket.h"

#include <algorithm>

namespace doa4::rb {

const char* BigFreeWhy(uint8_t why) {
  switch (why) {
    case 1: return "flag-read";
    case 2: return "size-read";
    case 3: return "base-unaligned";
    case 4: return "size-unaligned";
    case 5: return "size-small";
    case 6: return "not-in-table";
    case 7: return "base-wraps";
    default: return "none";
  }
}

bool CoversRange(const std::vector<Span>& spans, uint32_t lo, uint64_t hi) {
  if (hi <= lo) return false;
  uint64_t covered = lo;  // [lo, covered) is covered by the run met so far
  for (const Span& s : spans) {
    if (s.hi <= covered) continue;
    if (s.lo > covered) {
      if (covered > lo) return false;  // a gap after the run started
      continue;                        // the run has not started yet
    }
    covered = s.hi;  // s.lo <= covered < s.hi: the run goes on (touching spans of any stamps)
    if (covered >= hi) return true;
  }
  return false;
}

std::vector<Span> OverlapOf(const std::vector<Span>& spans, uint32_t lo, uint64_t hi) {
  std::vector<Span> out;
  for (const Span& s : spans) {
    const uint64_t a = s.lo > lo ? s.lo : lo;
    const uint64_t b = s.hi < hi ? s.hi : hi;
    if (a < b) out.push_back({uint32_t(a), b, s.seq});
  }
  return out;
}

std::vector<Span> OlderOverlapOf(const std::vector<Span>& spans, uint32_t lo, uint64_t hi, uint64_t seq) {
  std::vector<Span> out = OverlapOf(spans, lo, hi);
  out.erase(std::remove_if(out.begin(), out.end(), [seq](const Span& p) { return p.seq >= seq; }), out.end());
  return out;
}

std::vector<Span> EvictOverlap(SpanTable& table, const SpanEvent& e) {
  if (e.op != 1) return {};
  const uint64_t hi = uint64_t(e.base) + e.size;
  std::vector<Span> parts = OlderOverlapOf(*table.Snapshot(), e.base, hi, e.seq);
  if (parts.empty()) return parts;  // nothing of the table: publish nothing
  const SpanEvent remove{2, e.base, e.size, e.seq};
  table.Apply(&remove, 1);
  return parts;
}

BigFreeResult CheckBigFree(BracketRead read, uint32_t block, const std::vector<Span>& spans) {
  BigFreeResult r;
  if (block < kBigBaseBack) {
    // The entry and the reservation would lie below address 0 (the reads would wrap): nothing can be verified.
    r.kind = BigFree::kUnverified;
    r.why = 7;
    return r;
  }
  const uint32_t entry = block - kBigEntryBack;
  const uint32_t flag_word_at = (entry + kBigFlagOffset) & ~3u;
  uint32_t word = 0;
  if (read == nullptr || !read(flag_word_at, &word)) {
    r.kind = BigFree::kUnverified;
    r.why = 1;
    return r;
  }
  // Big-endian: the byte at address a is bits (24 - 8 * (a & 3)) .. +7 of the word at a & ~3.
  const uint32_t shift = 24u - 8u * ((entry + kBigFlagOffset) & 3u);
  const uint32_t flags = (word >> shift) & 0xFFu;
  if ((flags & kBigFlag) == 0) return r;  // kNotBig
  r.base = block - kBigBaseBack;
  uint32_t size = 0;
  if (!read(r.base + kBigSizeOffset, &size)) {
    r.kind = BigFree::kUnverified;
    r.why = 2;
    return r;
  }
  r.size = size;
  r.kind = BigFree::kUnverified;
  if ((r.base & 0xFFFu) != 0) {
    r.why = 3;
  } else if ((size & 0xFFFu) != 0) {
    r.why = 4;
  } else if (size < kBigMinSize) {
    r.why = 5;
  } else if (!CoversRange(spans, r.base, uint64_t(r.base) + size)) {
    r.why = 6;
  } else {
    r.kind = BigFree::kEarly;
  }
  return r;
}

Bracket::Saved Bracket::Begin(uint32_t heap) {
  const Saved saved{heap_, early_lo_, early_hi_};
  ++depth_;
  heap_ = heap;
  early_lo_ = 0;
  early_hi_ = 0;
  return saved;
}

void Bracket::End(const Saved& saved, uint32_t end_heap, uint32_t game, const Sink& sink) {
  if (depth_ > 0) --depth_;
  if (depth_ == 0 && !kept_.empty()) {
    std::vector<SpanEvent> events;
    events.swap(kept_);
    const bool to_game = end_heap != 0 && end_heap == game;
    for (const SpanEvent& e : events) {
      if (to_game) {
        if (sink.publish != nullptr) sink.publish(sink.arg, e, Why::kAtEnd);
      } else {
        if (e.op == 1 && sink.evict != nullptr) sink.evict(sink.arg, e, end_heap);
        if (sink.other_heap != nullptr) sink.other_heap(sink.arg, e, end_heap);  // T11 J14
      }
    }
  }
  heap_ = saved.heap;
  early_lo_ = saved.early_lo;
  early_hi_ = saved.early_hi;
}

bool Bracket::Observe(const SpanEvent& e, uint32_t game, const Sink& sink) {
  if (depth_ <= 0) {
    if (e.op == 1 && sink.evict != nullptr) sink.evict(sink.arg, e, 0);
    return false;
  }
  if (e.op != 1 && e.op != 2) return false;
  if (heap_ == 0) {
    kept_.push_back(e);
    return true;
  }
  if (heap_ == game) {
    const uint64_t hi = uint64_t(e.base) + e.size;
    const bool inside = e.base >= early_lo_ && hi <= early_hi_;
    const bool overlaps = e.base < early_hi_ && hi > early_lo_;
    if (e.op == 2 && early_hi_ != 0 && (inside || overlaps)) {
      // K18 + L2: the release of the range removed early. Exactly it: dropped, silent. Inside it but not it: dropped
      // (the range is already out) and reported. Overlapping it without lying inside: reported and applied below.
      const bool exact = e.base == early_lo_ && hi == early_hi_;
      if (!exact && sink.mismatch != nullptr) sink.mismatch(sink.arg, early_lo_, early_hi_, e);
      if (inside) return true;
    }
    if (sink.publish != nullptr) sink.publish(sink.arg, e, Why::kAtEvent);
    return true;
  }
  if (e.op == 1 && sink.evict != nullptr) sink.evict(sink.arg, e, heap_);
  if (sink.other_heap != nullptr) sink.other_heap(sink.arg, e, heap_);  // T11 J14
  return true;
}

BigFreeResult Bracket::BeforeFree(BracketRead read, uint32_t block, uint32_t game, const std::vector<Span>& spans,
                                  uint64_t seq, const Sink& sink) {
  if (depth_ <= 0 || game == 0 || heap_ != game || block == 0) return {};
  BigFreeResult r = CheckBigFree(read, block, spans);
  if (r.kind == BigFree::kUnverified) {
    if (sink.unverified != nullptr) sink.unverified(sink.arg, block, r);
  } else if (r.kind == BigFree::kEarly) {
    early_lo_ = r.base;
    early_hi_ = uint64_t(r.base) + r.size;
    if (sink.publish != nullptr) sink.publish(sink.arg, SpanEvent{2, r.base, r.size, seq}, Why::kEarly);
  }
  return r;
}

void Bracket::AfterFree(bool ok, uint64_t seq, const Sink& sink) {
  if (ok || early_hi_ == 0) return;
  if (sink.publish != nullptr) {
    sink.publish(sink.arg, SpanEvent{1, early_lo_, uint32_t(early_hi_ - early_lo_), seq}, Why::kReadd);
  }
}

}  // namespace doa4::rb
