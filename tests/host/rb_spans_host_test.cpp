// Host test of the heap range table (src/rollback/rb_spans.h; T12 fix 1, rulings K1 and K2, ledger R137). Built by
// run_rb_spans_test.bat with clang-cl, no CMake, no SDK. Groups:
//   (a) the model: AddSpan / SubtractSpan / InSpans against a bitmap of 64 KiB units on fixed-seed random sequences that
//       reach hi = 0x100000000 (after the T12 reviewer's spans_model_test.cpp), and SpanTable::Apply against the same
//       sequences in batches;
//   fixed cases: merging, splitting, empty spans, other ops, a call with no events;
//   (b0) a lost publish forced on one thread: a writer's BeforePublish runs a second writer to completion, so the first
//        one's compare-exchange must fail and retry (the plain-store mutant loses the second writer's span here every
//        time); its discarded copy must be freed (the allocation counter below);
//   (b) threads: writers add and subtract their own spans through Apply while readers search; the final table equals
//       the model and every vector a reader saw was sorted and disjoint (a race test: see the report for the plain-store
//       mutant's catch rate);
//   (c) a stopped writer: one sits between its copy and its publish while a reader and another writer finish within a
//       bound.
//   stamps (T11 fix 2, brief t11-fix2g ruling R158-1, tests (a)-(e)): fixed cases of the order stamp: an add at t then
//       a removal at s > t, s < t, s == t; a removal over two parts below and above s; an add over an older part and
//       over a newer one;
//   (f) the stamped model: (a)'s bitmap extended with each unit's stamp and the strict rule, on random stamps that go
//       back and forth, checked after every step.
// (a), the fixed cases and (b) give their events stamps in the order the changes are made (each add or removal newer
// than the one before it), so their expectations are BASE's: in that order the stamps change nothing.
// Every vector SpanTable publishes is kept for good (by design), so the test leaks them; the sizes below keep that to a
// few MB.

#include "../../src/rollback/rb_spans.h"

#include <algorithm>
#include <atomic>
#include <chrono>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <new>
#include <random>
#include <thread>
#include <vector>

// ---- an allocation counter (operator new / delete replaced for this program): the live count of allocations ---------
static std::atomic<long long> g_live{0};

void* operator new(std::size_t n) {
  void* p = std::malloc(n != 0 ? n : 1);
  if (p == nullptr) throw std::bad_alloc();
  g_live.fetch_add(1, std::memory_order_relaxed);
  return p;
}
void operator delete(void* p) noexcept {
  if (p == nullptr) return;
  g_live.fetch_sub(1, std::memory_order_relaxed);
  std::free(p);
}
void operator delete(void* p, std::size_t) noexcept { operator delete(p); }
void* operator new[](std::size_t n) { return operator new(n); }
void operator delete[](void* p) noexcept { operator delete(p); }
void operator delete[](void* p, std::size_t) noexcept { operator delete(p); }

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

// The group header line, and the name the watchdog reports.
static void Group(const char* name) {
  g_group.store(name);
  std::printf("group: %s\n", name);
  std::fflush(stdout);
}

// T12 fix 2, K13 (re-review MINOR-2): a hang is a FAIL. The suite runs this exe with no time bound, so the bound lives
// here: after 60 s, one FAIL line naming the running group, the FAILED summary, and a non-zero exit. Polls every
// 20 ms, so a finished run is not held up.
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

using doa4::rb::AddSpan;
using doa4::rb::InSpans;
using doa4::rb::Span;
using doa4::rb::SpanEvent;
using doa4::rb::SpanTable;
using doa4::rb::SubtractSpan;

bool SortedDisjoint(const std::vector<Span>& v) {
  for (size_t i = 0; i < v.size(); ++i) {
    if (v[i].hi <= v[i].lo) return false;
    if (v[i].hi > 0x100000000ull) return false;
    if (i != 0 && v[i].lo < v[i - 1].hi) return false;
  }
  return true;
}

bool Same(const std::vector<Span>& a, const std::vector<Span>& b) {
  if (a.size() != b.size()) return false;
  for (size_t i = 0; i < a.size(); ++i) {
    if (a[i].lo != b[i].lo || a[i].hi != b[i].hi || a[i].seq != b[i].seq) return false;
  }
  return true;
}

// The stamp of the span holding a, or kNone when no span holds it.
constexpr uint64_t kNone = ~0ull;
uint64_t SeqAt(const std::vector<Span>& v, uint32_t a) {
  for (const Span& s : v) {
    if (a >= s.lo && uint64_t(a) < s.hi) return s.seq;
  }
  return kNone;
}

// The canonical form with stamps: sorted, disjoint, no empty span, and no two touching spans of one stamp.
bool Canonical(const std::vector<Span>& v) {
  if (!SortedDisjoint(v)) return false;
  for (size_t i = 1; i < v.size(); ++i) {
    if (v[i].lo == v[i - 1].hi && v[i].seq == v[i - 1].seq) return false;
  }
  return true;
}

// ---- (a) the model ----------------------------------------------------------------------------------------------------
void TestModel() {
  Group("(a) the bitmap model");
  // 4096 units of 0x10000 bytes at the top of the address space, so hi = 0x100000000 is reached.
  constexpr uint32_t kUnit = 0x10000u, kUnits = 4096u;
  constexpr uint32_t kBase = uint32_t(0x100000000ull - uint64_t(kUnits) * kUnit);
  std::mt19937 rng(12345);
  long long probes = 0, wrong = 0, shape_bad = 0, in_true = 0, in_false = 0, top_reached = 0;
  long long batches = 0, table_differs = 0;
  for (int round = 0; round < 40; ++round) {
    std::vector<Span> spans;
    std::vector<bool> model(kUnits, false);
    SpanTable table;
    std::vector<SpanEvent> batch;
    size_t batch_size = 1 + rng() % 4;
    for (int step = 0; step < 300; ++step) {
      const uint32_t a = rng() % kUnits, len = 1 + rng() % 64;
      const uint32_t b = std::min(kUnits, a + len);
      const bool add = (rng() % 3) != 0;
      const uint32_t lo = kBase + a * kUnit;
      const uint64_t hi = uint64_t(kBase) + uint64_t(b) * kUnit;
      const uint64_t seq = uint64_t(step) + 1;  // in order: each change newer than every one before it
      if (hi == 0x100000000ull) ++top_reached;
      if (add) {
        AddSpan(spans, lo, hi, seq);
      } else {
        SubtractSpan(spans, lo, hi, seq);
      }
      for (uint32_t u = a; u < b; ++u) model[u] = add;
      if (!SortedDisjoint(spans)) ++shape_bad;
      for (uint32_t u = 0; u < kUnits; u += 1 + rng() % 7) {
        const uint32_t probe = kBase + u * kUnit + (rng() % kUnit);
        ++probes;
        const bool in = InSpans(spans, probe);
        (in ? in_true : in_false) += 1;
        if (in != model[u]) ++wrong;
      }
      batch.push_back({uint8_t(add ? 1 : 2), lo, uint32_t(hi - lo), seq});
      if (batch.size() == batch_size || step == 299) {
        table.Apply(batch.data(), batch.size());
        ++batches;
        if (!Same(*table.Snapshot(), spans)) ++table_differs;
        batch.clear();
        batch_size = 1 + rng() % 4;
      }
    }
  }
  std::printf("model: %lld probes (%lld in, %lld out), %lld wrong; %lld lists not sorted and disjoint; hi = 0x100000000 "
              "%lld times; %lld batches, %lld tables differ\n",
              probes, in_true, in_false, wrong, shape_bad, top_reached, batches, table_differs);
  Check("model: the fixture is not vacuous (over 1,000,000 probes, both answers over 100,000 times each, "
        "hi = 0x100000000 reached)",
        probes > 1000000 && in_true > 100000 && in_false > 100000 && top_reached > 0);
  Check("model: InSpans agrees with the bitmap on every probe", wrong == 0);
  Check("model: every list stays sorted and disjoint with no empty span", shape_bad == 0);
  Check("model: SpanTable::Apply in batches of 1-4 publishes exactly the list the helpers build", batches > 1000 &&
        table_differs == 0);
}

// ---- fixed cases ------------------------------------------------------------------------------------------------------
void TestFixed() {
  Group("fixed cases");
  {
    std::vector<Span> v;
    AddSpan(v, 0x40000000u, 0x40010000u, 1);
    AddSpan(v, 0x40010000u, 0x40020000u, 1);  // touches the first at 0x40010000, same stamp
    Check("touching spans of one stamp merge into one span (the canonical form; a list kept apart would answer "
          "lookups the same)",
          v.size() == 1 && v[0].lo == 0x40000000u && v[0].hi == 0x40020000u);
    AddSpan(v, 0x40030000u, 0x40040000u, 1);
    AddSpan(v, 0x3FFF0000u, 0x3FFF8000u, 1);
    Check("a span below the first and one after the last are placed in order",
          v.size() == 3 && v[0].lo == 0x3FFF0000u && v[1].lo == 0x40000000u && v[2].lo == 0x40030000u);
    SubtractSpan(v, 0x40008000u, 0x40018000u, 2);
    Check("a release inside a span splits it in two",
          v.size() == 4 && v[1].lo == 0x40000000u && v[1].hi == 0x40008000u && v[2].lo == 0x40018000u &&
              v[2].hi == 0x40020000u);
    Check("lookup at a span's lo is in, at its hi is out, one below lo is out",
          InSpans(v, 0x40018000u) && !InSpans(v, 0x40008000u) && !InSpans(v, 0x40017FFFu) && InSpans(v, 0x40007FFFu));
    const std::vector<Span> before = v;
    AddSpan(v, 0x50000000u, 0x50000000u, 3);
    SubtractSpan(v, 0x40000000u, 0x40000000u, 4);
    Check("an empty span (hi == lo) changes nothing", Same(v, before));
  }
  {
    std::vector<Span> v;
    AddSpan(v, 0xFFFF0000u, 0x100000000ull, 1);
    Check("the last page of the address space: in at 0xFFFFFFFF, out at 0xFFFEFFFF",
          InSpans(v, 0xFFFFFFFFu) && !InSpans(v, 0xFFFEFFFFu));
  }
  {
    SpanTable t;
    const std::vector<Span>* empty = t.Snapshot();
    Check("a new table: empty, not null, nothing published", empty != nullptr && empty->empty() && t.Published() == 0);
    t.Apply(nullptr, 0);
    Check("Apply with no events publishes nothing", t.Snapshot() == empty && t.Published() == 0);
    // Op 3 lies inside the added span (an "any other op subtracts" version cuts it), op 0 outside it (an "any other op
    // adds" version gives a second span).
    const SpanEvent e[3] = {{1, 0x40100000u, 0x100000u, 1}, {3, 0x40100000u, 0x10000u, 2},
                            {0, 0x40400000u, 0x10000u, 3}};
    t.Apply(e, 3);
    const std::vector<Span>* one = t.Snapshot();
    Check("op 1 adds, ops 0 and 3 change nothing (NOT a cut at 0x40100000, NOT a span at 0x40400000), one published",
          one->size() == 1 && (*one)[0].lo == 0x40100000u && (*one)[0].hi == 0x40200000u && t.Published() == 1);
    Check("the old vector is left as it was (never changed after publishing)", empty->empty());
    const SpanEvent r[1] = {{2, 0x40100000u, 0x10000u, 4}};
    t.Apply(r, 1);
    Check("op 2 subtracts: Contains follows the new vector",
          !t.Contains(0x40100000u) && t.Contains(0x40110000u) && t.Published() == 2);
    Check("the replaced vector still answers as it did (a reader holding it is safe)",
          one->size() == 1 && InSpans(*one, 0x40100000u));
  }
}

// ---- (b0) a lost publish on one thread ----------------------------------------------------------------------------------
struct Nested {
  SpanTable* table;
  const SpanEvent* inner;
  int attempts;
};

void RunInnerOnFirstAttempt(void* arg, int attempt) {
  Nested* n = static_cast<Nested*>(arg);
  ++n->attempts;
  if (attempt == 0) n->table->Apply(n->inner, 1);  // another writer publishes between this copy and its publish
}

void TestLostPublish() {
  Group("(b0) a lost publish on one thread");
  const SpanEvent e1[1] = {{1, 0x40100000u, 0x10000u, 1}};
  const SpanEvent e2[1] = {{1, 0x40300000u, 0x10000u, 2}};
  {
    // The counter sees a vector's allocations (the object and its buffer): the allocation check below is not vacuous.
    const long long l0 = g_live.load();
    auto* v = new std::vector<Span>(1);
    const long long l1 = g_live.load();
    delete v;
    const long long l2 = g_live.load();
    Check("allocation counter: a one-element vector counts 2 and its delete gives them back", l1 - l0 == 2 && l2 == l0);
  }
  // The same two writers in sequence: what the forced race must also leave.
  SpanTable serial;
  const long long s0 = g_live.load();
  serial.Apply(e1, 1);
  serial.Apply(e2, 1);
  const long long serial_live = g_live.load() - s0;
  SpanTable raced;
  Nested n{&raced, e1, 0};
  const long long r0 = g_live.load();
  raced.Apply(e2, 1, &RunInnerOnFirstAttempt, &n);
  const long long raced_live = g_live.load() - r0;
  const std::vector<Span>& v = *raced.Snapshot();
  std::printf("lost publish: attempts %d, published %llu, spans %zu, live allocations serial %lld raced %lld\n",
              n.attempts, (unsigned long long)raced.Published(), v.size(), serial_live, raced_live);
  Check("forced race: the first writer's publish fails once and it tries again (2 attempts)", n.attempts == 2);
  Check("forced race: both writers' spans are in the table (NOT the second lost to a plain store)",
        raced.Contains(0x40100000u) && raced.Contains(0x40300000u) && Same(v, *serial.Snapshot()));
  Check("forced race: 2 vectors published, as in sequence", raced.Published() == 2 && serial.Published() == 2);
  Check("forced race: the discarded copy is freed (live allocations equal the sequential run's)",
        raced_live == serial_live);
}

// ---- (b) threads --------------------------------------------------------------------------------------------------------
constexpr int kWriters = 4;
constexpr int kReaders = 2;
constexpr uint32_t kPerWriter = 64;  // units per writer
constexpr uint32_t kUnitB = 0x10000u;
constexpr uint32_t kBaseB = 0x40000000u;

void TestThreads() {
  Group("(b) threads");
  constexpr int kRounds = 30;
  int lost_rounds = 0, bad_reader_vectors = 0, published_wrong = 0;
  long long distinct_seen = 0, reader_lookups = 0;
  for (int round = 0; round < kRounds; ++round) {
    SpanTable table;
    std::atomic<int> ready{0};
    std::atomic<bool> go{false};
    std::atomic<int> writers_done{0};
    std::atomic<int> bad{0};
    std::atomic<long long> seen{0}, lookups{0};
    std::vector<std::thread> threads;
    for (int w = 0; w < kWriters; ++w) {
      threads.emplace_back([&, w] {
        ready.fetch_add(1);
        while (!go.load(std::memory_order_acquire)) std::this_thread::yield();
        const uint32_t first = kBaseB + uint32_t(w) * kPerWriter * kUnitB;
        for (uint32_t i = 0; i < kPerWriter; ++i) {
          const SpanEvent e{1, first + i * kUnitB, kUnitB, 1};
          table.Apply(&e, 1);
        }
        for (uint32_t i = 0; i < kPerWriter; i += 2) {  // the even units are released again (newer: stamp 2)
          const SpanEvent e{2, first + i * kUnitB, kUnitB, 2};
          table.Apply(&e, 1);
        }
        writers_done.fetch_add(1, std::memory_order_release);
      });
    }
    for (int r = 0; r < kReaders; ++r) {
      threads.emplace_back([&, r] {
        std::mt19937 rng(777u + unsigned(r) + unsigned(round) * 10u);
        ready.fetch_add(1);
        while (!go.load(std::memory_order_acquire)) std::this_thread::yield();
        const std::vector<Span>* last = nullptr;
        long long s = 0, l = 0;
        while (writers_done.load(std::memory_order_acquire) < kWriters) {
          const std::vector<Span>* v = table.Snapshot();
          if (v != last) {
            ++s;
            last = v;
            if (!SortedDisjoint(*v)) bad.fetch_add(1);
          }
          (void)table.Contains(kBaseB + rng() % (uint32_t(kWriters) * kPerWriter * kUnitB));
          ++l;
        }
        seen.fetch_add(s);
        lookups.fetch_add(l);
      });
    }
    while (ready.load() < kWriters + kReaders) std::this_thread::yield();
    go.store(true, std::memory_order_release);
    for (auto& t : threads) t.join();
    // The model: each writer's odd units.
    std::vector<Span> want;
    for (int w = 0; w < kWriters; ++w) {
      const uint32_t first = kBaseB + uint32_t(w) * kPerWriter * kUnitB;
      for (uint32_t i = 1; i < kPerWriter; i += 2) {
        AddSpan(want, first + i * kUnitB, uint64_t(first) + (i + 1) * kUnitB, 1);
      }
    }
    if (!Same(*table.Snapshot(), want)) ++lost_rounds;
    if (table.Published() != uint64_t(kWriters) * (kPerWriter + kPerWriter / 2)) ++published_wrong;
    bad_reader_vectors += bad.load();
    distinct_seen += seen.load();
    reader_lookups += lookups.load();
  }
  std::printf("threads: %d rounds, %d with a lost update, %d bad vectors seen, %lld distinct vectors seen by readers, "
              "%lld lookups, %d rounds with a wrong publish count\n",
              kRounds, lost_rounds, bad_reader_vectors, distinct_seen, reader_lookups, published_wrong);
  Check("threads: the readers ran beside the writers (over 100 distinct vectors seen in all)", distinct_seen > 100);
  Check("threads: the final table equals the model in every round (no update lost)", lost_rounds == 0);
  Check("threads: every vector a reader saw was sorted and disjoint", bad_reader_vectors == 0);
  Check("threads: one vector published per Apply call", published_wrong == 0);
}

// ---- (c) a stopped writer ----------------------------------------------------------------------------------------------
struct Stall {
  std::atomic<bool> stalled{false};
  std::atomic<bool> release{false};
  std::atomic<int> attempts{0};
};

void SitUntilReleased(void* arg, int attempt) {
  Stall* s = static_cast<Stall*>(arg);
  s->attempts.fetch_add(1);
  if (attempt != 0) return;
  s->stalled.store(true, std::memory_order_release);
  const auto give_up = std::chrono::steady_clock::now() + std::chrono::seconds(20);
  while (!s->release.load(std::memory_order_acquire) && std::chrono::steady_clock::now() < give_up) {
    std::this_thread::sleep_for(std::chrono::milliseconds(1));
  }
}

void TestStoppedWriter() {
  Group("(c) a stopped writer");
  SpanTable table;
  const SpanEvent base{1, 0x40100000u, 0x100000u, 1};
  table.Apply(&base, 1);
  Stall stall;
  const SpanEvent mine{1, 0x40800000u, 0x10000u, 2};
  std::thread stopped([&] { table.Apply(&mine, 1, &SitUntilReleased, &stall); });
  const auto wait_until = std::chrono::steady_clock::now() + std::chrono::seconds(10);
  while (!stall.stalled.load(std::memory_order_acquire) && std::chrono::steady_clock::now() < wait_until) {
    std::this_thread::yield();
  }
  Check("stopped writer: it sits between its copy and its publish", stall.stalled.load());
  std::atomic<bool> reader_done{false}, writer_done{false};
  std::atomic<int> reader_right{0};
  std::thread reader([&] {
    int right = 0;
    for (int i = 0; i < 1000; ++i) right += table.Contains(0x40180000u) && !table.Contains(0x40800000u) ? 1 : 0;
    reader_right.store(right);
    reader_done.store(true, std::memory_order_release);
  });
  std::thread writer([&] {
    for (uint32_t i = 0; i < 100; ++i) {
      const SpanEvent e{1, 0x50000000u + i * 0x20000u, 0x10000u, 3 + i};
      table.Apply(&e, 1);
    }
    writer_done.store(true, std::memory_order_release);
  });
  const auto bound = std::chrono::steady_clock::now() + std::chrono::seconds(5);
  while ((!reader_done.load() || !writer_done.load()) && std::chrono::steady_clock::now() < bound) {
    std::this_thread::sleep_for(std::chrono::milliseconds(1));
  }
  const bool reader_in_time = reader_done.load(), writer_in_time = writer_done.load();
  stall.release.store(true, std::memory_order_release);  // whatever happened: let it go, so every join returns
  reader.join();
  writer.join();
  stopped.join();
  Check("stopped writer: a reader finishes 1000 lookups within 5 s while it sits, with the right answers",
        reader_in_time && reader_right.load() == 1000);
  Check("stopped writer: another writer publishes 100 times within 5 s while it sits", writer_in_time);
  bool others = true;
  for (uint32_t i = 0; i < 100; ++i) others = others && table.Contains(0x50000000u + i * 0x20000u);
  Check("stopped writer: once let go it retries and its span joins the others' (nothing lost on either side)",
        stall.attempts.load() == 2 && table.Contains(0x40800000u) && table.Contains(0x40100000u) && others);
}

// ---- stamps: the order stamp's fixed cases (T11 fix 2, R158-1; brief tests (a)-(e)) ----------------------------------
// Each case names the likeliest wrong rule it excludes: the strict compare made "<=" (removes at equal stamps), the
// compare reversed (removes the NEWER parts), no stamps at all (BASE: every removal removes, every add takes).
void TestStamps() {
  Group("stamps (AddSpan, SubtractSpan, SpanTable::Apply with stamps)");
  constexpr uint32_t A = 0x40000000u, U = 0x10000u;
  {
    std::vector<Span> v;
    AddSpan(v, A, uint64_t(A) + U, 5);
    SubtractSpan(v, A, uint64_t(A) + U, 6);
    Check("(a) add at 5, remove at 6 (newer): gone", v.empty() && !InSpans(v, A));
  }
  {
    std::vector<Span> v;
    AddSpan(v, A, uint64_t(A) + U, 5);
    SubtractSpan(v, A, uint64_t(A) + U, 4);
    Check("(b) add at 5, remove at 4 (a late, older release): stays, at 5 (NOT gone, as without stamps or reversed)",
          v.size() == 1 && v[0].lo == A && v[0].hi == uint64_t(A) + U && v[0].seq == 5u);
  }
  {
    std::vector<Span> v;
    AddSpan(v, A, uint64_t(A) + U, 5);
    SubtractSpan(v, A, uint64_t(A) + U, 5);
    Check("(c) add at 5, remove at 5: stays (strictly below only; NOT gone, as '<=' would)",
          v.size() == 1 && v[0].seq == 5u && InSpans(v, A));
  }
  {
    std::vector<Span> v;
    AddSpan(v, A, uint64_t(A) + U, 3);
    AddSpan(v, A + U, uint64_t(A) + 2 * U, 7);
    Check("(d) fixture: two touching parts of stamps 3 and 7 stay two spans (different stamps never merge)",
          v.size() == 2 && v[0].seq == 3u && v[1].seq == 7u && Canonical(v));
    SubtractSpan(v, A, uint64_t(A) + 2 * U, 5);
    Check("(d) a removal at 5 over both: the part at 3 goes, the part at 7 stays (NOT both gone, NOT the newer one gone)",
          v.size() == 1 && v[0].lo == A + U && v[0].hi == uint64_t(A) + 2 * U && v[0].seq == 7u && !InSpans(v, A));
  }
  {
    std::vector<Span> v;
    AddSpan(v, A, uint64_t(A) + U, 3);
    AddSpan(v, A, uint64_t(A) + 2 * U, 5);
    Check("(e) an add at 5 over a part at 3 takes it: one span at 5 (merged with the rest of the add)",
          v.size() == 1 && v[0].lo == A && v[0].hi == uint64_t(A) + 2 * U && v[0].seq == 5u);
    std::vector<Span> w;
    AddSpan(w, A, uint64_t(A) + U, 9);
    AddSpan(w, A - U, uint64_t(A) + 2 * U, 5);  // the late add (Q3): older than the part it meets
    Check("(e) an add at 5 over a part at 9 leaves it: [A-U, A) at 5, [A, A+U) at 9, [A+U, A+2U) at 5",
          w.size() == 3 && w[0].lo == A - U && w[0].seq == 5u && w[1].lo == A && w[1].hi == uint64_t(A) + U &&
              w[1].seq == 9u && w[2].lo == A + U && w[2].hi == uint64_t(A) + 2 * U && w[2].seq == 5u && Canonical(w));
    SubtractSpan(w, A - U, uint64_t(A) + 2 * U, 6);
    Check("(e) then a removal at 6 over all three: only the part at 9 stays",
          w.size() == 1 && w[0].lo == A && w[0].seq == 9u);
  }
  {
    SpanTable t;
    const SpanEvent add{1, A, 2 * U, 10};
    t.Apply(&add, 1);
    const SpanEvent late[2] = {{2, A, U, 9}, {2, A + U, U, 11}};  // one older than the add, one newer
    t.Apply(late, 2);
    Check("Apply: a batch's removals act by their own stamps (9 leaves [A, A+U), 11 removes [A+U, A+2U))",
          t.Contains(A) && !t.Contains(A + U) && SeqAt(*t.Snapshot(), A) == 10u);
  }
}

// ---- (f) the stamped bitmap model ------------------------------------------------------------------------------------
void TestStampModel() {
  Group("(f) the stamped bitmap model");
  constexpr uint32_t kUnit = 0x10000u, kUnits = 512u;
  constexpr uint32_t kBase = uint32_t(0x100000000ull - uint64_t(kUnits) * kUnit);
  std::mt19937 rng(424242);
  long long steps = 0, wrong_in = 0, wrong_seq = 0, shape_bad = 0, table_differs = 0, top_reached = 0;
  long long kept_by_stamp = 0, removed = 0, add_left_newer = 0, add_took = 0, listed_units = 0;
  for (int round = 0; round < 30; ++round) {
    std::vector<Span> spans;
    std::vector<uint64_t> model(kUnits, kNone);  // each unit's stamp, kNone = not held
    SpanTable table;
    for (int step = 0; step < 300; ++step) {
      const uint32_t a = rng() % kUnits, len = 1 + rng() % 48;
      const uint32_t b = std::min(kUnits, a + len);
      const bool add = (rng() % 2) != 0;
      const uint64_t seq = 1 + rng() % 40;  // back and forth: late adds and late removals both occur
      const uint32_t lo = kBase + a * kUnit;
      const uint64_t hi = uint64_t(kBase) + uint64_t(b) * kUnit;
      if (hi == 0x100000000ull) ++top_reached;
      if (add) {
        AddSpan(spans, lo, hi, seq);
      } else {
        SubtractSpan(spans, lo, hi, seq);
      }
      for (uint32_t u = a; u < b; ++u) {  // the strict rule, unit by unit
        if (add) {
          if (model[u] == kNone || model[u] < seq) {
            model[u] = seq;
            ++add_took;
          } else {
            ++add_left_newer;
          }
        } else if (model[u] != kNone) {
          if (model[u] < seq) {
            model[u] = kNone;
            ++removed;
          } else {
            ++kept_by_stamp;
          }
        }
      }
      const SpanEvent e{uint8_t(add ? 1 : 2), lo, uint32_t(hi - lo), seq};
      table.Apply(&e, 1);
      ++steps;
      if (!Canonical(spans)) ++shape_bad;
      if (!Same(*table.Snapshot(), spans)) ++table_differs;
      for (uint32_t u = 0; u < kUnits; ++u) {
        const uint32_t probe = kBase + u * kUnit + (rng() % kUnit);
        if (InSpans(spans, probe) != (model[u] != kNone)) ++wrong_in;
        if (SeqAt(spans, probe) != model[u]) ++wrong_seq;
        if (model[u] != kNone) ++listed_units;
      }
    }
  }
  std::printf("stamped model: %lld steps, %lld membership wrong, %lld stamps wrong, %lld lists not canonical, %lld tables "
              "differ; removals: %lld units removed, %lld kept by a newer stamp; adds: %lld units taken, %lld left to a "
              "newer stamp; %lld listed unit probes; hi = 0x100000000 %lld times\n",
              steps, wrong_in, wrong_seq, shape_bad, table_differs, removed, kept_by_stamp, add_took, add_left_newer,
              listed_units, top_reached);
  Check("(f) the fixture is not vacuous (each of: units removed, kept by a newer stamp, taken by an add, left by an "
        "add to a newer stamp, over 10,000 times; hi = 0x100000000 reached)",
        removed > 10000 && kept_by_stamp > 10000 && add_took > 10000 && add_left_newer > 10000 && top_reached > 0);
  Check("(f) membership agrees with the stamped model after every step", wrong_in == 0);
  Check("(f) every held unit's stamp agrees with the model after every step", wrong_seq == 0);
  Check("(f) every list stays canonical (sorted, disjoint, no empty span, no touching spans of one stamp)",
        shape_bad == 0);
  Check("(f) SpanTable::Apply publishes exactly the list the helpers build", table_differs == 0);
}

}  // namespace

int main() {
  std::thread watchdog(Watchdog);
  TestModel();
  TestFixed();
  TestLostPublish();
  TestThreads();
  TestStoppedWriter();
  TestStamps();
  TestStampModel();
  g_done.store(true);
  watchdog.join();
  if (g_failures.load() != 0) {
    std::printf("FAILED: %d checks, %d failures\n", g_checks.load(), g_failures.load());
    return 1;
  }
  std::printf("PASSED: %d checks, 0 failures\n", g_checks.load());
  return 0;
}
