// Host test of the heap bracket's bookkeeping (src/rollback/rb_bracket.h; T12 fix 2, rulings K11, K12, K18, K19,
// ledger R140, R143). Built by run_rb_bracket_test.bat with clang-cl, no CMake, no SDK; links rb_spans.cpp (the table).
// The Sink here applies the bracket's decisions to a SpanTable as rb_heap.cpp's does (Watch, counters and log lines
// are rb_heap.cpp's and not seen here). Groups:
//   (a) event time: a game-heap op 1 is in the table when Observe returns, before the bracket ends;
//   (b) the re-review's interleaving (IMPORTANT-1), threaded and sequenced by flags (no sleep orders anything): A
//       commits R under a mutex standing for the guest heap's lock and stops before its bracket end; B then takes the
//       lock and must find R;
//   (c) order: A decommits R and B recommits it under the lock, ends run B first, A last: R stays;
//   (d) create: a heap-0 call's events wait for the outermost end, and go in only when that end's heap is the game's;
//   (e) nested: each event goes by its innermost call's heap; the outer's heap comes back after an inner call;
//   (f) drop: another heap's events never reach the table, and Observe still answers true;
//   (g) outside any call: Observe answers false and keeps nothing;
//   (h) big free (K18): the range leaves before the guest free, the free's own release is dropped, a failed free puts
//       it back, and each sanity check falls back to the event (one fixture per check);
//   (h2) big free beside touching game ranges (T12 fix 3, L2): the table merges them, so a size read too large passes
//       the coverage check; the right read takes out exactly its range, the wrong one is reported (Sink::mismatch);
//   (h3) the late release against the early range (L2): equal = dropped, no report; strictly inside = dropped and
//       reported; starting below or ending above = applied at the event and reported; missing it = applied, no report;
//   (i) big free in the reverse order, threaded and sequenced as (b): A removes R early and releases it outside the
//       lock, B reserves R (+R at once), A's late release arrives: R stays;
//   (j) eviction (K19): an op 1 outside a game-heap call removes what it overlaps, one that overlaps nothing publishes
//       nothing, one inside a game-heap call adds.
//   (m)-(o) (T11 fix 2, ledger R158; brief t11-fix2g-brief.md): the order stamps: a late game release after another
//       owner's newer reservation removes nothing newer; an eviction older than a game segment takes nothing of it;
//       K18's early removal at current + 1 and a late release applied at the event that must leave a newer owner.
//   Every event carries its change's stamp (S(), in the order the changes are made); the Sink also keeps rb_heap.cpp's
//   page-log side as a stamped model (TestSink).
// A watchdog ends the program with a FAIL line and the FAILED summary when it runs over 60 s (T12 fix 2, K13).

#include "../../src/rollback/rb_bracket.h"
#include "../../src/rollback/rb_spans.h"

#include <atomic>
#include <chrono>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <mutex>
#include <thread>
#include <unordered_map>
#include <vector>

static std::atomic<int> g_checks{0};
static std::atomic<int> g_failures{0};
static std::atomic<const char*> g_group{"start"};
static std::atomic<bool> g_done{false};

static void Check(const char* name, bool ok) {
  g_checks.fetch_add(1);
  if (!ok) g_failures.fetch_add(1);
  std::printf("%s %s\n", ok ? "PASS" : "FAIL", name);
  std::fflush(stdout);
}

static void Group(const char* name) {
  g_group.store(name);
  std::printf("group: %s\n", name);
  std::fflush(stdout);
}

// K13: a hang is a FAIL. Polls every 20 ms, so a finished run is not held up.
static void Watchdog() {
  const auto end = std::chrono::steady_clock::now() + std::chrono::seconds(60);
  while (!g_done.load()) {
    if (std::chrono::steady_clock::now() >= end) {
      std::printf("FAIL watchdog: %s still running after 60 s\n", g_group.load());
      std::printf("FAILED: %d checks, %d failures\n", g_checks.load() + 1, g_failures.load() + 1);
      std::fflush(stdout);
      std::_Exit(3);
    }
    std::this_thread::sleep_for(std::chrono::milliseconds(20));
  }
}

namespace {

using doa4::rb::BigFree;
using doa4::rb::BigFreeResult;
using doa4::rb::Bracket;
using doa4::rb::Sink;
using doa4::rb::Span;
using doa4::rb::SpanEvent;
using doa4::rb::SpanTable;
using doa4::rb::Why;

constexpr uint32_t kGame = 0x40100000u;     // the game heap
constexpr uint32_t kProcess = 0x40000000u;  // the process heap

// The memory order stamp (T11 fix 2): S() is a change of allocation state made now, the next stamp. Events take their
// stamps in the order their changes are made, so the groups written before fix 2 keep BASE's expectations; the stamp
// groups (m)-(o) build their orders explicitly.
std::atomic<uint64_t> g_seq{100};
uint64_t S() { return g_seq.fetch_add(1) + 1; }

// A Sink over a SpanTable, as rb_heap.cpp's: publish applies the event, evict removes the overlap (EvictOverlap). It
// also keeps rb_heap.cpp's page-log side as a model with the SDK's stamped rule (T11 fix 2; rb_heap.cpp is not built
// by any host runner, so this half mirrors its PublishGame / EvictOther: Watch an op 1's pages at e.seq, Unwatch an
// op 2's pages at e.seq, Unwatch an eviction's removed parts at the evicting event's seq). Watch keeps the larger
// stamp; Unwatch clears a page only when its stamp is strictly below its own.
struct TestSink {
  SpanTable table;
  std::mutex mu;  // the records below (threads in (b), (c), (i))
  std::vector<Why> whys;
  int evicted = 0;     // evict calls that removed something
  int evict_calls = 0;
  int unverified = 0;
  uint8_t last_why = 0;
  int mismatches = 0;  // L2 (fix 3): a late op 2 that meets the early range and is not exactly it
  uint32_t mm_early_lo = 0;
  uint64_t mm_early_hi = 0;
  SpanEvent mm_late{0, 0, 0, 0};
  std::unordered_map<uint32_t, uint64_t> pages;  // the page-log model: page -> stamp

  void Watch(uint32_t lo, uint64_t hi, uint64_t seq) {
    for (uint64_t p = lo >> 12; p < (hi + 0xFFFu) >> 12; ++p) {
      uint64_t& st = pages[uint32_t(p)];
      if (st < seq) st = seq;
    }
  }
  void Unwatch(uint32_t lo, uint64_t hi, uint64_t seq) {
    for (uint64_t p = lo >> 12; p < (hi + 0xFFFu) >> 12; ++p) {
      auto it = pages.find(uint32_t(p));
      if (it != pages.end() && it->second < seq) pages.erase(it);
    }
  }
  bool Watched(uint32_t a) {
    std::lock_guard<std::mutex> lock(mu);
    return pages.count(a >> 12) != 0;
  }
  uint64_t StampAt(uint32_t a) {
    std::lock_guard<std::mutex> lock(mu);
    auto it = pages.find(a >> 12);
    return it == pages.end() ? 0 : it->second;
  }

  static void Publish(void* arg, const SpanEvent& e, Why why) {
    auto* s = static_cast<TestSink*>(arg);
    s->table.Apply(&e, 1);
    std::lock_guard<std::mutex> lock(s->mu);
    s->whys.push_back(why);
    if (e.op == 1) {
      s->Watch(e.base, uint64_t(e.base) + e.size, e.seq);
    } else {
      s->Unwatch(e.base, uint64_t(e.base) + e.size, e.seq);
    }
  }
  static void Evict(void* arg, const SpanEvent& e, uint32_t) {
    auto* s = static_cast<TestSink*>(arg);
    const std::vector<Span> parts = doa4::rb::EvictOverlap(s->table, e);
    std::lock_guard<std::mutex> lock(s->mu);
    ++s->evict_calls;
    if (!parts.empty()) ++s->evicted;
    for (const Span& p : parts) s->Unwatch(p.lo, p.hi, e.seq);
  }
  static void Unverified(void* arg, uint32_t, const BigFreeResult& r) {
    auto* s = static_cast<TestSink*>(arg);
    std::lock_guard<std::mutex> lock(s->mu);
    ++s->unverified;
    s->last_why = r.why;
  }
  static void Mismatch(void* arg, uint32_t early_lo, uint64_t early_hi, const SpanEvent& late) {
    auto* s = static_cast<TestSink*>(arg);
    std::lock_guard<std::mutex> lock(s->mu);
    ++s->mismatches;
    s->mm_early_lo = early_lo;
    s->mm_early_hi = early_hi;
    s->mm_late = late;
  }
  Sink sink() { return Sink{&Publish, &Evict, &Unverified, &Mismatch, this}; }
  void Seed(uint32_t base, uint32_t size, uint64_t seq = S()) {  // a game segment listed (and watched) earlier
    const SpanEvent e{1, base, size, seq};
    table.Apply(&e, 1);
    std::lock_guard<std::mutex> lock(mu);
    Watch(base, uint64_t(base) + size, seq);
  }
};

// A spin wait on a flag another thread sets; bounded by the watchdog, never by a sleep that orders anything.
void WaitFor(const std::atomic<bool>& flag) {
  while (!flag.load(std::memory_order_acquire)) std::this_thread::yield();
}

// ---- (a) -----------------------------------------------------------------------------------------------------------
void TestEventTime() {
  Group("(a) event time");
  TestSink t;
  const Sink s = t.sink();
  Bracket b;
  const Bracket::Saved saved = b.Begin(kGame);
  const bool inside = b.Observe(SpanEvent{1, 0x40200000u, 0x10000u, S()}, kGame, s);
  Check("event time: a game-heap op 1 is in the table when Observe returns (before the bracket's end)",
        inside && t.table.Contains(0x40200000u) && t.table.Contains(0x4020FFFFu) && b.Kept() == 0);
  b.End(saved, kGame, kGame, s);
  Check("event time: the end publishes nothing more (one vector, the event's), depth back to 0",
        t.table.Published() == 1 && b.Depth() == 0 && t.table.Contains(0x40200000u));
}

// ---- (b) -----------------------------------------------------------------------------------------------------------
void TestInterleaving() {
  Group("(b) the reviewer's interleaving");
  TestSink t;
  const Sink s = t.sink();
  std::mutex guest_lock;  // the guest heap's critical section
  std::atomic<bool> a_left_lock{false}, b_done{false};
  bool b_saw = false;
  std::thread a([&] {
    Bracket br;
    const Bracket::Saved saved = br.Begin(kGame);
    {
      std::lock_guard<std::mutex> lock(guest_lock);
      br.Observe(SpanEvent{1, 0x40300000u, 0x10000u, S()}, kGame, s);  // the commit, inside the heap's lock
    }
    a_left_lock.store(true, std::memory_order_release);  // left the lock; stalls before its bracket end
    WaitFor(b_done);
    br.End(saved, kGame, kGame, s);
  });
  std::thread bt([&] {
    WaitFor(a_left_lock);
    {
      std::lock_guard<std::mutex> lock(guest_lock);  // handed a block in R: its free asks the table
      b_saw = t.table.Contains(0x40308000u);
    }
    b_done.store(true, std::memory_order_release);
  });
  a.join();
  bt.join();
  Check("interleaving: B, holding the lock after A left it and before A's bracket end, finds R in the table", b_saw);
}

// ---- (c) -----------------------------------------------------------------------------------------------------------
void TestOrder() {
  Group("(c) order");
  TestSink t;
  const Sink s = t.sink();
  t.Seed(0x401F0000u, 0x10000u);  // R committed before
  std::mutex guest_lock;
  std::atomic<bool> a_observed{false}, b_ended{false};
  std::thread a([&] {
    Bracket br;
    const Bracket::Saved saved = br.Begin(kGame);
    {
      std::lock_guard<std::mutex> lock(guest_lock);
      br.Observe(SpanEvent{2, 0x401F0000u, 0x10000u, S()}, kGame, s);  // decommit of R
    }
    a_observed.store(true, std::memory_order_release);
    WaitFor(b_ended);
    br.End(saved, kGame, kGame, s);  // A's end last
  });
  std::thread bt([&] {
    WaitFor(a_observed);
    Bracket br;
    const Bracket::Saved saved = br.Begin(kGame);
    {
      std::lock_guard<std::mutex> lock(guest_lock);
      br.Observe(SpanEvent{1, 0x401F0000u, 0x10000u, S()}, kGame, s);  // recommit of R, after A's decommit
    }
    br.End(saved, kGame, kGame, s);  // B's end first
    b_ended.store(true, std::memory_order_release);
  });
  a.join();
  bt.join();
  Check("order: decommit by A then recommit by B under the lock, B's end first and A's last: R is in the table",
        t.table.Contains(0x401F0000u) && t.table.Contains(0x401FFFFFu));
}

// ---- (d) -----------------------------------------------------------------------------------------------------------
void TestCreate() {
  Group("(d) create");
  {
    TestSink t;
    const Sink s = t.sink();
    Bracket b;
    const Bracket::Saved saved = b.Begin(0);  // RtlCreateHeap: heap not known yet
    const bool inside = b.Observe(SpanEvent{1, 0x40100000u, 0x10000u, S()}, 0, s);
    Check("create: a heap-0 call's event is kept, not in the table before the end (game heap not known yet)",
          inside && !t.table.Contains(0x40100000u) && b.Kept() == 1 && t.table.Published() == 0);
    b.Observe(SpanEvent{1, 0x40110000u, 0x10000u, S()}, 0, s);
    b.End(saved, kGame, kGame, s);  // the hook set the game heap before the end
    Check("create: at the end whose heap is the game heap, every kept event goes in, at the end (kAtEnd)",
          t.table.Contains(0x40100000u) && t.table.Contains(0x40110000u) && b.Kept() == 0 && t.whys.size() == 2 &&
              t.whys[0] == Why::kAtEnd && t.whys[1] == Why::kAtEnd);
  }
  {
    TestSink t;
    const Sink s = t.sink();
    Bracket b;
    const Bracket::Saved saved = b.Begin(0);
    b.Observe(SpanEvent{1, 0x40000000u, 0x10000u, S()}, 0, s);
    b.End(saved, kProcess, 0, s);  // the process heap's create: no game heap yet
    Check("create: at an end whose heap is not the game heap, nothing goes in (and the evict finds nothing)",
          !t.table.Contains(0x40000000u) && t.table.Published() == 0 && b.Kept() == 0 && t.evict_calls == 1);
  }
}

// ---- (e) -----------------------------------------------------------------------------------------------------------
void TestNested() {
  Group("(e) nested");
  TestSink t;
  const Sink s = t.sink();
  Bracket b;
  const Bracket::Saved outer = b.Begin(kGame);  // realloc on the game heap
  {
    const Bracket::Saved inner = b.Begin(kGame);  // its own alloc, same heap
    b.Observe(SpanEvent{1, 0x40400000u, 0x10000u, S()}, kGame, s);
    Check("nested: an inner call on the same heap publishes at the event",
          t.table.Contains(0x40400000u) && b.Heap() == kGame && b.Depth() == 2);
    b.End(inner, kGame, kGame, s);
  }
  Check("nested: the outer's heap is back after the inner call ends", b.Heap() == kGame && b.Depth() == 1);
  {
    const Bracket::Saved inner = b.Begin(kProcess);  // an inner call on another heap
    b.Observe(SpanEvent{1, 0x40500000u, 0x10000u, S()}, kGame, s);
    Check("nested: an inner call on another heap: its event goes by the inner heap (not in the table)",
          !t.table.Contains(0x40500000u) && b.Heap() == kProcess);
    b.End(inner, kProcess, kGame, s);
  }
  Check("nested: the outer's heap is back after an inner call on another heap", b.Heap() == kGame);
  b.Observe(SpanEvent{1, 0x40600000u, 0x10000u, S()}, kGame, s);
  Check("nested: the outer call's next event goes by the outer heap again (in the table)",
        t.table.Contains(0x40600000u));
  b.End(outer, kGame, kGame, s);
  Check("nested: depth 0 and the heap of no call (0) after the outer end", b.Depth() == 0 && b.Heap() == 0);
  {
    Bracket c;
    const Bracket::Saved o = c.Begin(kProcess);  // outer on the process heap, inner on the game heap
    const Bracket::Saved i = c.Begin(kGame);
    c.Observe(SpanEvent{1, 0x40700000u, 0x10000u, S()}, kGame, s);
    c.End(i, kGame, kGame, s);
    c.End(o, kProcess, kGame, s);
    Check("nested: an inner game-heap call inside a process-heap call: its event goes by the inner (game) heap",
          t.table.Contains(0x40700000u));
  }
}

// ---- (f) -----------------------------------------------------------------------------------------------------------
void TestDrop() {
  Group("(f) drop");
  TestSink t;
  const Sink s = t.sink();
  t.Seed(0x40100000u, 0x10000u);
  const uint64_t before = t.table.Published();
  Bracket b;
  const Bracket::Saved saved = b.Begin(kProcess);
  const bool r1 = b.Observe(SpanEvent{1, 0x40000000u, 0x10000u, S()}, kGame, s);
  const bool r2 = b.Observe(SpanEvent{2, 0x40100000u, 0x10000u, S()}, kGame, s);  // inside the game range: must not cut it
  b.End(saved, kProcess, kGame, s);
  Check("drop: process-heap events answer true (they are a heap call's)", r1 && r2);
  Check("drop: process-heap events never reach the table (no add, no cut of a game range, nothing published)",
        !t.table.Contains(0x40000000u) && t.table.Contains(0x40100000u) && t.table.Published() == before &&
            t.whys.empty());
}

// ---- (g) -----------------------------------------------------------------------------------------------------------
void TestOutside() {
  Group("(g) outside any call");
  TestSink t;
  const Sink s = t.sink();
  t.Seed(0x40100000u, 0x10000u);
  Bracket b;
  const bool r1 = b.Observe(SpanEvent{1, 0x50000000u, 0x10000u, S()}, kGame, s);
  const bool r2 = b.Observe(SpanEvent{2, 0x40100000u, 0x10000u, S()}, kGame, s);
  const bool r3 = b.Observe(SpanEvent{3, 0x40100000u, 0x10000u, S()}, kGame, s);
  Check("outside: Observe answers false for ops 1, 2 and 3", !r1 && !r2 && !r3);
  Check("outside: nothing kept, nothing published, an op 2 cuts nothing",
        b.Kept() == 0 && t.table.Published() == 1 && t.table.Contains(0x40100000u) && t.whys.empty());
}

// ---- (h) -----------------------------------------------------------------------------------------------------------
std::unordered_map<uint32_t, uint32_t> g_mem;  // the fake guest: big-endian words by aligned address
bool FakeRead(uint32_t a, uint32_t* out) {
  auto it = g_mem.find(a);
  if ((a & 3u) != 0 || it == g_mem.end()) return false;
  *out = it->second;
  return true;
}

constexpr uint32_t kV = 0x40310000u;  // the s3h run's range (heapseg +/- base=40310000 size=290000)
constexpr uint32_t kS = 0x290000u;

// The layout the guest's big alloc leaves (rb_bracket.h): V+24 and V+28 the size, V+37 the flags 11; block = V+48.
void PutBig(uint32_t v, uint32_t size, uint8_t flags) {
  g_mem[v + 24] = size;
  g_mem[v + 28] = size;
  g_mem[v + 36] = uint32_t(flags) << 16;  // byte V+37 = bits 16..23 of the word at V+36
}

struct BigRun {
  BigFreeResult r;
  bool gone_before_call = false;  // R out of the table after BeforeFree
  bool late_in_after_release = false;
  uint64_t published_delta = 0;
  int unverified = 0;
  uint8_t why = 0;
};

// One free of `block` on the game heap: BeforeFree, the guest free's release (op 2 of [rv, rv+rs)), AfterFree(ok).
BigRun FreeOnce(uint32_t block, uint32_t seed_base, uint32_t seed_size, uint32_t rv, uint32_t rs, bool ok) {
  TestSink t;
  const Sink s = t.sink();
  t.Seed(seed_base, seed_size);
  const uint64_t p0 = t.table.Published();
  Bracket b;
  const Bracket::Saved saved = b.Begin(kGame);
  BigRun out;
  out.r = b.BeforeFree(&FakeRead, block, kGame, *t.table.Snapshot(), S(), s);
  out.gone_before_call = !t.table.Contains(rv);
  if (ok) b.Observe(SpanEvent{2, rv, rs, S()}, kGame, s);  // the release, from inside the guest free
  b.AfterFree(ok, S(), s);
  out.late_in_after_release = t.table.Contains(rv);
  b.End(saved, kGame, kGame, s);
  out.published_delta = t.table.Published() - p0;
  out.unverified = t.unverified;
  out.why = t.last_why;
  return out;
}

void TestBigFree() {
  Group("(h) big free");
  g_mem.clear();
  PutBig(kV, kS, 11);
  {
    const BigRun r = FreeOnce(kV + 48, kV, kS, kV, kS, true);
    Check("big free: a verified big block's range leaves the table BEFORE the guest call",
          r.r.kind == BigFree::kEarly && r.r.base == kV && r.r.size == kS && r.gone_before_call);
    Check("big free: the guest free's own release inside that range is dropped (one publish in all, the early one)",
          !r.late_in_after_release && r.published_delta == 1 && r.unverified == 0);
  }
  {
    const BigRun r = FreeOnce(kV + 48, kV, kS, kV, kS, false);
    Check("big free: a failed guest free puts the range back (early removal, then re-add: 2 publishes)",
          r.r.kind == BigFree::kEarly && r.gone_before_call && r.late_in_after_release && r.published_delta == 2);
  }
  {
    g_mem.clear();
    PutBig(kV, kS, 0x01);  // a busy small block: flag 0x08 clear
    const BigRun r = FreeOnce(kV + 48, kV, kS, kV, kS, true);
    Check("big free: flag clear = not big: nothing early, no line; the release then goes at the event",
          r.r.kind == BigFree::kNotBig && !r.gone_before_call && r.unverified == 0 && !r.late_in_after_release &&
              r.published_delta == 1);
  }
  // Each sanity check: the flag set and one thing wrong -> unverified, nothing early, the release at the event.
  struct Case {
    const char* name;
    uint8_t why;
    void (*setup)();
    uint32_t block;
    uint32_t seed_base, seed_size;
  };
  const Case cases[] = {
      {"big free sanity: the flag cannot be read -> unverified (flag-read), K11 at the event", 1,
       [] { g_mem.clear(); }, kV + 48, kV, kS},
      {"big free sanity: the size cannot be read -> unverified (size-read), K11 at the event", 2,
       [] {
         g_mem.clear();
         g_mem[kV + 36] = uint32_t(11) << 16;
       },
       kV + 48, kV, kS},
      {"big free sanity: base not page-aligned -> unverified (base-unaligned), K11 at the event", 3,
       [] {
         g_mem.clear();
         PutBig(kV + 0x10, kS, 11);
       },
       kV + 0x10 + 48, kV, kS},
      {"big free sanity: size not page-aligned -> unverified (size-unaligned), K11 at the event", 4,
       [] {
         g_mem.clear();
         PutBig(kV, kS + 0x10, 11);
       },
       kV + 48, kV, kS + 0x1000},
      {"big free sanity: size below 0xF0000 -> unverified (size-small), K11 at the event", 5,
       [] {
         g_mem.clear();
         PutBig(kV, 0xEF000u, 11);
       },
       kV + 48, kV, kS},
      {"big free sanity: range not wholly in the table -> unverified (not-in-table), K11 at the event", 6,
       [] {
         g_mem.clear();
         PutBig(kV, kS, 11);
       },
       kV + 48, kV, kS - 0x10000u},
  };
  for (const Case& c : cases) {
    c.setup();
    const BigRun r = FreeOnce(c.block, c.seed_base, c.seed_size, kV, kS, true);
    Check(c.name, r.r.kind == BigFree::kUnverified && r.why == c.why && r.unverified == 1 && !r.gone_before_call &&
                      !r.late_in_after_release);
  }
  {
    TestSink t;
    const Sink s = t.sink();
    Bracket b;
    const Bracket::Saved saved = b.Begin(kGame);
    const BigFreeResult r = b.BeforeFree(&FakeRead, 0x20u, kGame, *t.table.Snapshot(), S(), s);
    b.End(saved, kGame, kGame, s);
    Check("big free sanity: a block below 48 (the reads would wrap) -> unverified (base-wraps)",
          r.kind == BigFree::kUnverified && r.why == 7 && t.unverified == 1);
  }
  {
    g_mem.clear();
    PutBig(kV, kS, 11);
    TestSink t;
    const Sink s = t.sink();
    t.Seed(kV, kS);
    Bracket b;
    const Bracket::Saved saved = b.Begin(kProcess);  // a process-heap free of the same bytes
    const BigFreeResult r1 = b.BeforeFree(&FakeRead, kV + 48, kGame, *t.table.Snapshot(), S(), s);
    b.End(saved, kProcess, kGame, s);
    Bracket c;
    const BigFreeResult r2 = c.BeforeFree(&FakeRead, kV + 48, kGame, *t.table.Snapshot(), S(), s);  // no call open
    Check("big free: only inside a game-heap call (a process-heap free and no call at all do nothing early)",
          r1.kind == BigFree::kNotBig && r2.kind == BigFree::kNotBig && t.table.Contains(kV) && t.unverified == 0);
  }
  {
    g_mem.clear();
    PutBig(kV, kS, 11);
    TestSink t;
    const Sink s = t.sink();
    t.Seed(kV, kS);
    Bracket b;
    const Bracket::Saved outer = b.Begin(kGame);  // realloc on the game heap
    const Bracket::Saved inner = b.Begin(kGame);  // its own free of the old big block
    b.BeforeFree(&FakeRead, kV + 48, kGame, *t.table.Snapshot(), S(), s);
    b.Observe(SpanEvent{2, kV, kS, S()}, kGame, s);
    b.End(inner, kGame, kGame, s);
    b.Observe(SpanEvent{1, kV, kS, S()}, kGame, s);  // the outer call later gets the same range again
    b.Observe(SpanEvent{2, kV, 0x10000u, S()}, kGame, s);  // and decommits a part of it: NOT dropped (no early range now)
    b.End(outer, kGame, kGame, s);
    Check("big free: the early range is the inner call's only (an outer op 2 inside it is applied, not dropped)",
          !t.table.Contains(kV) && t.table.Contains(kV + 0x10000u));
  }
}

// ---- (h2), (h3) (T12 fix 3, ruling L2, ledger R146) ----------------------------------------------------------------
// The s3i run's game range below the big one (heapseg + base=40200000 size=110000 ends at 40310000 = kV), and a game
// range starting where the big one ends: the table merges all three into one span, so CoversRange passes a size read
// that is too large (the re-review's MINOR-1).
constexpr uint32_t kBelow = 0x40200000u;
constexpr uint32_t kBelowSize = 0x110000u;
constexpr uint32_t kAbove = kV + kS;  // 405A0000
constexpr uint32_t kAboveSize = 0x40000u;

// The free of the big block at kV in a table holding kBelow, the big range and kAbove; the guest free's release is
// `late`. *published = the publishes after the seeds.
BigFreeResult FreeBeside(TestSink& t, const SpanEvent& late, uint64_t* published) {
  const Sink s = t.sink();
  t.Seed(kBelow, kBelowSize);
  t.Seed(kV, kS);
  t.Seed(kAbove, kAboveSize);
  const uint64_t p0 = t.table.Published();
  Bracket b;
  const Bracket::Saved saved = b.Begin(kGame);
  const BigFreeResult r = b.BeforeFree(&FakeRead, kV + 48, kGame, *t.table.Snapshot(), S(), s);
  SpanEvent release = late;
  release.seq = S();  // T11 fix 2: the release's change comes after the seeds and the early removal (the caller's
                      // argument was built before them)
  b.Observe(release, kGame, s);  // the release, from inside the guest free
  b.AfterFree(true, S(), s);
  b.End(saved, kGame, kGame, s);
  *published = t.table.Published() - p0;
  return r;
}

void TestBigBeside() {
  Group("(h2) big free beside touching game ranges");
  {
    TestSink t;
    t.Seed(kBelow, kBelowSize);
    t.Seed(kV, kS);
    t.Seed(kAbove, kAboveSize);
    const auto snap = t.table.Snapshot();
    // T11 fix 2: three segments of three stamps are three spans (they no longer merge); they touch, so CoversRange
    // reads them as one run, as BASE's merged span.
    Check("big beside: fixture: the three ranges are one run [40200000, 405E0000) in the table (three touching spans)",
          snap->size() == 3 && (*snap)[0].lo == kBelow && (*snap)[0].hi == (*snap)[1].lo &&
              (*snap)[1].hi == (*snap)[2].lo && (*snap)[2].hi == uint64_t(kAbove) + kAboveSize &&
              doa4::rb::CoversRange(*snap, kBelow, uint64_t(kAbove) + kAboveSize));
  }
  {
    g_mem.clear();
    PutBig(kV, kS, 11);
    TestSink t;
    uint64_t published = 0;
    const BigFreeResult r = FreeBeside(t, SpanEvent{2, kV, kS, S()}, &published);
    Check("big beside: exactly [V, V+S) leaves early; the ranges below and above stay whole; no mismatch report",
          r.kind == BigFree::kEarly && r.base == kV && r.size == kS && !t.table.Contains(kV) &&
              !t.table.Contains(kAbove - 1) && t.table.Contains(kV - 1) && t.table.Contains(kBelow) &&
              t.table.Contains(kAbove) && t.table.Contains(kAbove + kAboveSize - 1) && t.mismatches == 0 &&
              t.unverified == 0);
  }
  {
    g_mem.clear();
    PutBig(kV, kS + 0x10000u, 11);  // a size read too large by 0x10000: the merged table still covers it
    TestSink t;
    uint64_t published = 0;
    const BigFreeResult r = FreeBeside(t, SpanEvent{2, kV, kS, S()}, &published);
    Check("big beside: a size read too large by 0x10000 is reported when the real release arrives "
          "(early=40310000-405B0000 late=40310000-405A0000), not passed silently",
          r.kind == BigFree::kEarly && t.mismatches == 1 && t.mm_early_lo == kV &&
              t.mm_early_hi == uint64_t(kV) + kS + 0x10000u && t.mm_late.op == 2 && t.mm_late.base == kV &&
              t.mm_late.size == kS);
  }
}

// (h4) (T13, R163 Minor 3): CoversRange's gap. Two spans with one page between them do not cover the range across
// the gap; the same two spans touching do (the control), and so does each span's own range.
void TestCoversGap() {
  Group("(h4) CoversRange across a gap");
  constexpr uint32_t lo = 0x40200000u, m = 0x40300000u;
  constexpr uint64_t hi = 0x40400000u;
  const std::vector<Span> gap{{lo, m, 1}, {m + 0x1000u, hi, 2}};
  const std::vector<Span> touching{{lo, m, 1}, {m, hi, 2}};
  Check("covers gap: spans [40200000, 40300000) and [40301000, 40400000) do not cover [40200000, 40400000)",
        !doa4::rb::CoversRange(gap, lo, hi));
  Check("covers gap (control): the same spans touching at 40300000 cover [40200000, 40400000)",
        doa4::rb::CoversRange(touching, lo, hi));
  Check("covers gap (control): each side of the gap covers its own range",
        doa4::rb::CoversRange(gap, lo, m) && doa4::rb::CoversRange(gap, m + 0x1000u, hi));
}

void TestBigLate() {
  Group("(h3) the late release against the early range");
  g_mem.clear();
  PutBig(kV, kS, 11);  // the early range is [kV, kV+kS)
  {
    TestSink t;
    uint64_t published = 0;
    FreeBeside(t, SpanEvent{2, kV, kS, S()}, &published);
    Check("big late: a release equal to the early range is dropped (one publish, the early one), no report",
          published == 1 && !t.table.Contains(kV) && !t.table.Contains(kAbove - 1) && t.mismatches == 0);
  }
  {
    TestSink t;
    uint64_t published = 0;
    FreeBeside(t, SpanEvent{2, kV + 0x10000u, kS - 0x20000u, S()}, &published);
    Check("big late: a release strictly inside the early range is dropped AND reported (early=V-(V+S), late its own)",
          published == 1 && t.table.Contains(kV - 1) && t.table.Contains(kAbove) && t.mismatches == 1 &&
              t.mm_early_lo == kV && t.mm_early_hi == uint64_t(kV) + kS && t.mm_late.base == kV + 0x10000u &&
              t.mm_late.size == kS - 0x20000u);
  }
  {
    TestSink t;
    uint64_t published = 0;
    FreeBeside(t, SpanEvent{2, kV - 0x10000u, kS + 0x10000u, S()}, &published);
    Check("big late: a release starting below the early range is applied at the event (the 0x10000 below goes) and "
          "reported",
          published == 2 && !t.table.Contains(kV - 0x10000u) && !t.table.Contains(kV - 1) &&
              t.table.Contains(kV - 0x10001u) && t.table.Contains(kAbove) && t.mismatches == 1 &&
              t.mm_late.base == kV - 0x10000u && t.mm_late.size == kS + 0x10000u);
  }
  {
    TestSink t;
    uint64_t published = 0;
    FreeBeside(t, SpanEvent{2, kV, kS + 0x10000u, S()}, &published);
    Check("big late: a release ending above the early range is applied at the event (the 0x10000 above goes) and "
          "reported",
          published == 2 && !t.table.Contains(kAbove) && !t.table.Contains(kAbove + 0xFFFFu) &&
              t.table.Contains(kAbove + 0x10000u) && t.table.Contains(kV - 1) && t.mismatches == 1 &&
              t.mm_late.base == kV && t.mm_late.size == kS + 0x10000u);
  }
  {
    TestSink t;
    uint64_t published = 0;
    FreeBeside(t, SpanEvent{2, kAbove + 0x20000u, 0x10000u, S()}, &published);
    Check("big late: a release that misses the early range is applied at the event, no report",
          published == 2 && !t.table.Contains(kAbove + 0x20000u) && t.table.Contains(kAbove) &&
              t.table.Contains(kAbove + 0x30000u) && t.mismatches == 0);
  }
}

// ---- (i) -----------------------------------------------------------------------------------------------------------
void TestBigReverse() {
  Group("(i) big free in the reverse order");
  g_mem.clear();
  PutBig(kV, kS, 11);
  TestSink t;
  const Sink s = t.sink();
  t.Seed(kV, kS);
  std::mutex guest_lock;
  std::atomic<bool> a_released{false}, b_done{false};
  std::thread a([&] {
    Bracket br;
    const Bracket::Saved saved = br.Begin(kGame);
    br.BeforeFree(&FakeRead, kV + 48, kGame, *t.table.Snapshot(), S(), s);  // K18: removed before the guest free
    {
      std::lock_guard<std::mutex> lock(guest_lock);  // the free unlinks the block under the lock, then leaves it
    }
    const uint64_t released = S();  // the kernel's release takes its stamp now (before B's reservation)
    a_released.store(true, std::memory_order_release);  // released by the kernel; stalls before its note
    WaitFor(b_done);
    br.Observe(SpanEvent{2, kV, kS, released}, kGame, s);  // the late release note, with its change's stamp
    br.AfterFree(true, S(), s);
    br.End(saved, kGame, kGame, s);
  });
  std::thread bt([&] {
    WaitFor(a_released);
    Bracket br;
    const Bracket::Saved saved = br.Begin(kGame);
    {
      std::lock_guard<std::mutex> lock(guest_lock);
      br.Observe(SpanEvent{1, kV, kS, S()}, kGame, s);  // a big alloc gets the same range
    }
    br.End(saved, kGame, kGame, s);
    b_done.store(true, std::memory_order_release);
  });
  a.join();
  bt.join();
  Check("big reverse: A removes R early and releases it, B reserves R (+R at once), A's late release arrives: "
        "R is in the table",
        t.table.Contains(kV) && t.table.Contains(kV + kS - 1));
}

// ---- (j) -----------------------------------------------------------------------------------------------------------
void TestEvict() {
  Group("(j) eviction");
  TestSink t;
  const Sink s = t.sink();
  t.Seed(0x40100000u, 0x100000u);  // a game range [40100000, 40200000)
  {
    Bracket b;
    const uint64_t p0 = t.table.Published();
    const bool r = b.Observe(SpanEvent{1, 0x401F0000u, 0x20000u, S()}, kGame, s);  // outside any call, overlaps the top
    Check("eviction: an op 1 outside any call removes the part of the table it overlaps (one publish)",
          !r && !t.table.Contains(0x401F0000u) && t.table.Contains(0x401EFFFFu) && !t.table.Contains(0x40200000u) &&
              t.table.Published() == p0 + 1 && t.evicted == 1);
  }
  {
    Bracket b;
    const uint64_t p0 = t.table.Published();
    b.Observe(SpanEvent{1, 0x50000000u, 0x10000u, S()}, kGame, s);  // outside, overlaps nothing
    const Bracket::Saved saved = b.Begin(kProcess);
    b.Observe(SpanEvent{1, 0x50100000u, 0x10000u, S()}, kGame, s);  // a process-heap call, overlaps nothing
    b.End(saved, kProcess, kGame, s);
    Check("eviction: op 1 events that overlap nothing publish nothing (count unchanged)",
          t.table.Published() == p0 && t.evicted == 1 && t.evict_calls == 3);
  }
  {
    Bracket b;
    const uint64_t p0 = t.table.Published();
    const Bracket::Saved saved = b.Begin(kProcess);
    b.Observe(SpanEvent{1, 0x40100000u, 0x10000u, S()}, kGame, s);  // a process-heap call takes game addresses
    b.End(saved, kProcess, kGame, s);
    Check("eviction: an op 1 inside a process-heap call evicts the overlap too (one publish)",
          !t.table.Contains(0x40100000u) && t.table.Contains(0x40110000u) && t.table.Published() == p0 + 1 &&
              t.evicted == 2);
  }
  {
    Bracket b;
    const uint64_t p0 = t.table.Published();
    const Bracket::Saved saved = b.Begin(kGame);
    b.Observe(SpanEvent{1, 0x40100000u, 0x10000u, S()}, kGame, s);  // the game heap's own op 1 over its own range
    b.End(saved, kGame, kGame, s);
    Check("eviction: an op 1 inside a game-heap call adds as K11 (one publish, no eviction)",
          t.table.Contains(0x40100000u) && t.table.Published() == p0 + 1 && t.evicted == 2 && t.evict_calls == 4);
  }
  {
    Bracket b;
    const uint64_t p0 = t.table.Published();
    b.Observe(SpanEvent{2, 0x40100000u, 0x10000u, S()}, kGame, s);  // an op 2 outside any call
    Check("eviction: an op 2 outside any call evicts nothing", t.table.Contains(0x40100000u) &&
                                                                    t.table.Published() == p0);
  }
}

// ---- (m) (T11 fix 2, R158; review I1 across parts) -------------------------------------------------------------------
// A game segment G is released by the game heap (its note late); another owner reserves G's range, and its op 1 is
// delivered first: K19 evicts G at that newer stamp and T11 watches the other owner's region at it. Then the game
// heap's late release note arrives. The table half is the bracket's and the span table's; the page half is the Sink's
// mirror of rb_heap.cpp's PublishGame (see TestSink).
void TestCrossPart() {
  Group("(m) a late game-heap release after another owner's reservation");
  TestSink t;
  const Sink s = t.sink();
  constexpr uint32_t G = 0x40800000u, GS = 0x100000u;
  t.Seed(G, GS);
  const uint64_t released = S();  // the game heap's release (note late)
  const uint64_t other = S();     // another owner's reservation of the same range (note first)
  Bracket o;
  o.Observe(SpanEvent{1, G, GS, other}, kGame, s);  // outside any game-heap call: K19
  {
    std::lock_guard<std::mutex> lock(t.mu);
    t.Watch(G, uint64_t(G) + GS, other);  // T11's Watch of the other owner's region (ListMemObserver: after the bracket)
  }
  Check("(m) fixture: the eviction at the newer stamp took G out of the table; the other owner's pages are watched at "
        "its stamp",
        !t.table.Contains(G) && t.evicted == 1 && t.StampAt(G) == other && t.StampAt(G + GS - 1) == other);
  Bracket b;
  const Bracket::Saved saved = b.Begin(kGame);
  b.Observe(SpanEvent{2, G, GS, released}, kGame, s);  // the game heap's late release note
  b.End(saved, kGame, kGame, s);
  Check("(m) the late game release (older) removes nothing newer: the other owner's pages stay watched at its stamp "
        "(NOT unwatched, as a release without its stamp would), and the table holds nothing of G",
        t.StampAt(G) == other && t.StampAt(G + GS - 1) == other && !t.table.Contains(G));
}

// ---- (n) (T11 fix 2, R158-2: K19's eviction removes only older parts) -------------------------------------------------
void TestEvictStamp() {
  Group("(n) an eviction does not take a newer game segment");
  TestSink t;
  const Sink s = t.sink();
  constexpr uint32_t G = 0x40900000u, GS = 0x20000u;
  const uint64_t other = S();  // another owner reserves the range (its op 1 is late) ...
  S();                         // ... and releases it again
  t.Seed(G, GS);               // the game heap then reserves it: a newer segment
  const uint64_t p0 = t.table.Published();
  Bracket o;
  o.Observe(SpanEvent{1, G, 0x10000u, other}, kGame, s);  // the other owner's late op 1, outside any game-heap call
  Check("(n) an eviction at a stamp below the game segment's removes nothing: no publish, the segment whole and watched "
        "(NOT cut, as an eviction without its stamp)",
        t.table.Contains(G) && t.table.Contains(G + GS - 1) && t.evicted == 0 && t.evict_calls == 1 &&
            t.table.Published() == p0 && t.Watched(G));
  o.Observe(SpanEvent{1, G, 0x10000u, S()}, kGame, s);  // control: a newer reservation of the lower half
  Check("(n) control: an eviction at a newer stamp takes the overlap (one publish) and unwatches it",
        !t.table.Contains(G) && t.table.Contains(G + 0x10000u) && t.evicted == 1 && t.table.Published() == p0 + 1 &&
            !t.Watched(G) && t.Watched(G + 0x10000u));
}

// ---- (o) (T11 fix 2, R158-2: K18 with stamps, as (h) and (i)) ---------------------------------------------------------
void TestBigStamps() {
  Group("(o) big free with stamps");
  g_mem.clear();
  PutBig(kV, kS, 11);
  {
    // The "+1" case: nothing changed since the block's reservation, so the current stamp equals its stamp a; the free
    // hook reads current + 1 (rb_heap.cpp).
    TestSink t;
    const Sink s = t.sink();
    const uint64_t a = S();
    t.Seed(kV, kS, a);
    const uint64_t p0 = t.table.Published();
    Bracket b;
    const Bracket::Saved saved = b.Begin(kGame);
    const BigFreeResult r = b.BeforeFree(&FakeRead, kV + 48, kGame, *t.table.Snapshot(), a + 1, s);
    Check("(o) K18 at current + 1 (a + 1): the range and its pages' watch leave before the guest call",
          r.kind == BigFree::kEarly && !t.table.Contains(kV) && !t.Watched(kV) && !t.Watched(kV + kS - 1));
    const uint64_t rel = S();  // the guest free's release: its stamp is at or above a + 1
    b.Observe(SpanEvent{2, kV, kS, rel}, kGame, s);
    b.AfterFree(true, S(), s);
    b.End(saved, kGame, kGame, s);
    Check("(o)   the free's own release (stamp >= a + 1) is dropped: one publish in all", rel >= a + 1 &&
                                                                                         t.table.Published() == p0 + 1);
  }
  {
    // As (i), with a release that is applied at the event (it starts below the early range: L2's report path): B's
    // newer reservation of the early range must survive A's older release.
    TestSink t;
    const Sink s = t.sink();
    t.Seed(kV - 0x10000u, kS + 0x10000u);
    Bracket a;
    const Bracket::Saved sa = a.Begin(kGame);
    const BigFreeResult r = a.BeforeFree(&FakeRead, kV + 48, kGame, *t.table.Snapshot(), S(), s);
    const uint64_t released = S();  // A's release, outside the heap's lock; its note is late
    Bracket b;
    const Bracket::Saved sb = b.Begin(kGame);
    const uint64_t newer = S();
    b.Observe(SpanEvent{1, kV, kS, newer}, kGame, s);  // B reserves [kV, kV + kS) again (+R at once)
    b.End(sb, kGame, kGame, s);
    a.Observe(SpanEvent{2, kV - 0x10000u, kS + 0x10000u, released}, kGame, s);  // A's late note: applied at the event
    a.AfterFree(true, S(), s);
    a.End(sa, kGame, kGame, s);
    Check("(o) fixture: A's free went early and its late release was reported (L2) and applied",
          r.kind == BigFree::kEarly && t.mismatches == 1 && !t.table.Contains(kV - 0x10000u));
    Check("(o) A's older release leaves B's newer reservation listed and watched (NOT removed, as without stamps)",
          t.table.Contains(kV) && t.table.Contains(kV + kS - 1) && t.StampAt(kV) == newer &&
              t.StampAt(kV + kS - 1) == newer);
  }
}

}  // namespace

int main() {
  std::thread watchdog(Watchdog);
  TestEventTime();
  TestInterleaving();
  TestOrder();
  TestCreate();
  TestNested();
  TestDrop();
  TestOutside();
  TestBigFree();
  TestBigBeside();
  TestCoversGap();
  TestBigLate();
  TestBigReverse();
  TestEvict();
  TestCrossPart();
  TestEvictStamp();
  TestBigStamps();
  g_done.store(true);
  watchdog.join();
  if (g_failures.load() != 0) {
    std::printf("FAILED: %d checks, %d failures\n", g_checks.load(), g_failures.load());
    return 1;
  }
  std::printf("PASSED: %d checks, 0 failures\n", g_checks.load());
  return 0;
}
