// The heap range table (rollback savestate core, Stage 3, T12 fix 1; ruling K1, ledger R137): a set of disjoint,
// sorted address spans that readers search without ever waiting and writers replace without ever blocking a reader or
// another writer. Pure: no SDK, no generated code; rb_heap.cpp keeps the game heap's spans in one SpanTable, and the
// host test (tests/host/rb_spans_host_test.cpp) checks it against a bitmap model and under threads.
//
// Why no lock (R137, review I1): at window close KernelState::TerminateTitle force-kills guest threads, possibly one
// inside a heap hook, while host threads that run guest code go on; a guest thread can also be suspended
// (NtSuspendThread) or preempted anywhere. With a lock, a holder killed or stalled there left every later reader
// without the table, and a free of a game-heap block then went to the process heap. Here a reader loads one pointer
// and searches the immutable vector it names; a writer copies the vector, edits the copy and publishes it with one
// compare-exchange. A thread killed or stalled anywhere holds nothing of the table: a stalled writer's copy is its own,
// and the others publish past it.
//
// A replaced vector is never freed: a stalled or killed reader may still be searching it, and since no address is
// ever reused, a compare-exchange cannot mistake a new vector for an old one (no ABA). Cost (accepted, R137): one
// vector per Apply call that publishes, kept for the life of the process; Published() counts them.
//
// Order stamps (T11 fix 2, ledger R155, R158-1). The SDK delivers a memory event after the heap call returned and
// dropped its lock, so two events about the same addresses can arrive in the other order than their changes took
// effect (T11 review I1). Every event carries the stamp of its change (rex::savestate::MemEvent::seq, larger = later),
// and the table keeps, for every listed address, the stamp of the add that listed it (Span::seq). An add with stamp t
// lists its range at t over every part held at a stamp below t (or not held) and leaves the parts held at t or above
// as they are; a removal with stamp s removes only the parts held at a stamp strictly below s (the SDK's Unwatch rule)
// and leaves the rest. So a late release never removes what a newer owner listed, and a late add never takes a part a
// newer add listed. Spans of different stamps never merge (each keeps its own stamp); touching spans of the same
// stamp merge. With stamps given in the order the changes were made, the addresses held are BASE's (only the split
// into spans differs).

#pragma once

#include <atomic>
#include <cstddef>
#include <cstdint>
#include <vector>

namespace doa4::rb {

struct Span {
  uint32_t lo;
  uint64_t hi;   // exclusive
  uint64_t seq;  // the stamp of the add that listed [lo, hi)
};

// Lists [lo, hi) at stamp seq in a sorted list of disjoint spans: every part of the range not held, or held at a stamp
// below seq, is held at seq afterwards; a part held at seq or above keeps its span and stamp. Touching spans of one
// stamp merge. Nothing for hi <= lo.
void AddSpan(std::vector<Span>& spans, uint32_t lo, uint64_t hi, uint64_t seq);
// Removes from a sorted list of disjoint spans the parts of [lo, hi) held at a stamp strictly below seq (splitting a
// span it cuts); a part held at seq or above stays. Nothing for hi <= lo.
void SubtractSpan(std::vector<Span>& spans, uint32_t lo, uint64_t hi, uint64_t seq);
// True when a lies in one of the spans (a sorted list of disjoint spans).
bool InSpans(const std::vector<Span>& spans, uint32_t a);

// One reservation (op 1: AddSpan of [base, base + size) at seq) or release (op 2: SubtractSpan of it at seq); any
// other op changes nothing. seq: the stamp of the memory change the event reports (MemEvent::seq), or the value a
// caller outside an event read from CurrentMemSeq (rb_list.h, rb_heap.cpp). Every construction names it.
struct SpanEvent {
  uint8_t op;
  uint32_t base, size;
  uint64_t seq;
};

class SpanTable {
 public:
  // Test seam: when given to Apply, called on every attempt after the copy is built with every event applied and
  // before its compare-exchange (attempt = 0, 1, ...). Production passes none.
  using BeforePublish = void (*)(void* arg, int attempt);

  SpanTable();  // publishes an empty vector (not counted by Published)
  SpanTable(const SpanTable&) = delete;
  SpanTable& operator=(const SpanTable&) = delete;

  // The vector published last (acquire). Never null, never freed, never changed after it was published.
  const std::vector<Span>* Snapshot() const;
  // InSpans on Snapshot(). Never waits, never locks.
  bool Contains(uint32_t a) const;
  // Applies events[0..count) in order (each by its own stamp: AddSpan / SubtractSpan above) to a copy of the current
  // vector and publishes the copy (compare-exchange: release
  // on success, acquire on failure). When another writer published first, the copy is deleted and the call starts
  // again from the new vector, so no writer's events are lost. Never waits, never locks. count 0: nothing published.
  void Apply(const SpanEvent* events, size_t count, BeforePublish before_publish = nullptr, void* arg = nullptr);
  // The number of vectors Apply has published (each kept for good).
  uint64_t Published() const;

 private:
  std::atomic<const std::vector<Span>*> current_;
  std::atomic<uint64_t> published_{0};
};

}  // namespace doa4::rb
