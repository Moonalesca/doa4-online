// Host test for the rollback exe's park (T14; plan R-16, R-17 2, Step 2; brief t14-brief.md P4, P6): ParkOthers
// (src/rollback/rb_park.cpp) over a fake census and a fake clock, and both forms of DOA4_RB_WAIT
// (src/rollback/rb_wait.h). Built by run_rb_park_test.bat with clang-cl, no CMake; the SDK's headers only (ThreadRow),
// no SDK source. The park loop's model is tarball/doa4-recomp runtime/netplay/frame.cpp (GPL-3.0, commit 6f21122).
//
// The fake clock: now_us starts at 1,000,000 (not 0: a ceiling compared with the absolute reading fires at once), a
// yield adds 0 us, a sleep 2,000 us. The fake census: a table of rows, each with the census number from which it is
// parked (depth 1; before it depth 0): 1 = parked from the first census, kNever = never.
//
// This file includes rb_wait.h WITHOUT DOA4_ROLLBACK (the plain form); rb_park_host_test_rb.cpp, linked into the same
// exe, defines it first (the rollback form). The two SDK exports are counting stand-ins defined here.
// Last line: "PASSED: N checks, 0 failures" or "FAILED: N checks, F failures"; the exit code is non-zero on a failure.

#include "../../src/rollback/rb_park.h"
#include "../../src/rollback/rb_wait.h"

#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <string>
#include <vector>

namespace rb = doa4::rb;
namespace ss = rex::savestate;

static int g_checks = 0;
static int g_failures = 0;
static std::string g_groups_done;

static void Check(const std::string& name, bool ok) {
  ++g_checks;
  if (!ok) ++g_failures;
  std::printf("%s %s\n", ok ? "PASS" : "FAIL", name.c_str());
  std::fflush(stdout);
}

static void Group(const char* name) {
  std::printf("group: %s\n", name);
  std::fflush(stdout);
  g_groups_done += std::string(g_groups_done.empty() ? "" : ",") + name;
}

// ---- the counting stand-ins for the SDK's two exports (savestate.h:663-664)
static int g_enter = 0, g_leave = 0, g_last_site = -1;
extern "C" void rex_savestate_wait_enter(int site) {
  ++g_enter;
  g_last_site = site;
}
extern "C" void rex_savestate_wait_leave() { ++g_leave; }
int g_park_test_enter_minus_leave() { return g_enter - g_leave; }

// rb_park_host_test_rb.cpp (DOA4_ROLLBACK defined): one DOA4_RB_WAIT((++*evaluations, site)) scope around a body that
// records g_enter - g_leave inside it.
void RollbackWaitSite(int site, int* evaluations, int* depth_inside);
bool RollbackFormDefined();

// ---- the fake clock
static uint64_t g_now = 0;
static int g_yield_calls = 0, g_sleep_calls = 0, g_clock_reads = 0;
static void FakeYield() { ++g_yield_calls; }
static void FakeSleep() {
  ++g_sleep_calls;
  g_now += 2000;
}
static uint64_t FakeNow() {
  ++g_clock_reads;
  return g_now;
}
static const rb::ParkClock kFakeClock{&FakeYield, &FakeSleep, &FakeNow};

// ---- the fake census
// T14 fix 1 (F4, review I-1): the real census also lowers a row's depth again (site 1 leaves on every notify, site 4
// at least every 1 ms), lists depth 2 (a nested wait), and lists a thread created during the park from a later census
// on. A row may carry a depth script (depth at census k = script[k - 1], the last entry repeating) and a first census
// (listed from that census on); a row without a script keeps the parked_from rule.
constexpr uint32_t kNever = 0xFFFFFFFFu;
struct FakeRow {
  uint32_t id;
  uint8_t kind;
  uint32_t parked_from;  // census number (1-based) from which depth is 1 (rows without a script)
  std::vector<uint32_t> script{};  // depth at census 1, 2, ...; the last entry repeats; empty = parked_from
  uint32_t first = 1;              // the census number from which the row is listed
};
struct CensusSeen {  // ParkOthers' stats as the next census finds them: the judgement of the census before it
  uint32_t unparked;
  uint32_t id0;
};
struct FakeCensus {
  std::vector<FakeRow> rows;
  size_t ended = 0;
  uint32_t calls = 0;
  std::vector<CensusSeen> seen;  // seen[k] = the stats after census k (k >= 1), read at the start of census k + 1
};
static const rb::ParkStats* g_watch = nullptr;  // the running ParkOthers' stats (Run sets it), read by FakeTake
static uint32_t DepthAt(const FakeRow& f, uint32_t call) {
  if (f.script.empty()) {
    return call >= f.parked_from ? 1u : 0u;
  }
  const size_t k = call < f.script.size() ? call : f.script.size();
  return f.script[k - 1];
}
static size_t FakeTake(ss::ThreadRow* rows, size_t cap, size_t* ended, void* ctx) {
  FakeCensus* const c = static_cast<FakeCensus*>(ctx);
  if (g_watch && c->calls >= 1) {
    c->seen.resize(c->calls + 1);
    c->seen[c->calls] = CensusSeen{g_watch->unparked, g_watch->unparked_ids[0]};
  }
  ++c->calls;
  // Runaway guard: a loop with no ceiling would never end; from the 1000th census every row reads parked, so it ends
  // and its poll count (never 1000 in a right run) fails the case instead of hanging the runner.
  const bool runaway = c->calls >= 1000;
  size_t listed = 0;
  for (size_t i = 0; i < c->rows.size(); i++) {
    const FakeRow& f = c->rows[i];
    if (c->calls < f.first) continue;  // not created yet
    if (listed < cap) {
      ss::ThreadRow r{};
      r.id = f.id;
      r.start = 0x82000000u + f.id;
      r.depth = runaway ? 1u : DepthAt(f, c->calls);
      r.site = r.depth ? 1 : -1;
      r.kind = f.kind;
      r.kthread = 0x80070000u + f.id;
      r.ctx_hash = 0x1000u + c->calls;  // the census number, so a test can tell the last census's rows
      rows[listed] = r;
    }
    ++listed;
  }
  *ended = c->ended;
  return listed;
}
// The judgement of census k as the next census saw it (k >= 1); {kNever, kNever} when there was no next census.
static CensusSeen SeenAfter(const FakeCensus& c, uint32_t k) {
  return k < c.seen.size() ? c.seen[k] : CensusSeen{kNever, kNever};
}

struct Result {
  rb::Park park;
  rb::ParkStats stats;
  size_t n;
  ss::ThreadRow rows[16];
  int yields, sleeps, reads;
  uint32_t census_calls;
};

static Result Run(uint32_t caller, FakeCensus& census, size_t cap = 16) {
  g_now = 1000000;
  g_yield_calls = g_sleep_calls = g_clock_reads = 0;
  Result r{};
  for (ss::ThreadRow& row : r.rows) {
    row = ss::ThreadRow{0xEEEEEEEEu, 0, 0xEEEEEEEEu, -9, 0, 0, 0xEE, 0, 0xEEEEEEEEEEEEEEEEull};  // sentinel
  }
  // the stats start as garbage: ParkOthers must clear them
  for (size_t i = 0; i < sizeof(r.stats); i++) reinterpret_cast<unsigned char*>(&r.stats)[i] = 0xA5;
  r.n = cap;
  const rb::ParkCensus source{&FakeTake, &census};
  g_watch = &r.stats;
  r.park = rb::ParkOthers(caller, kFakeClock, source, r.rows, &r.n, &r.stats);
  g_watch = nullptr;
  r.yields = g_yield_calls;
  r.sleeps = g_sleep_calls;
  r.reads = g_clock_reads;
  r.census_calls = census.calls;
  return r;
}

static const char* Name(rb::Park p) {
  return p == rb::Park::kParked ? "kParked" : p == rb::Park::kTimeout ? "kTimeout" : p == rb::Park::kUnlisted ? "kUnlisted" : "?";
}

static void CheckPark(const char* tag, const Result& r, rb::Park want) {
  Check(std::string(tag) + ": result " + Name(r.park) + ", want " + Name(want), r.park == want);
}

static void CheckCounts(const char* tag, const Result& r, uint32_t polls, uint32_t yields, uint32_t sleeps) {
  Check(std::string(tag) + ": polls " + std::to_string(r.stats.polls) + " (census calls " +
            std::to_string(r.census_calls) + "), want " + std::to_string(polls),
        r.stats.polls == polls && r.census_calls == polls);
  Check(std::string(tag) + ": yields " + std::to_string(r.stats.yields) + " (calls " + std::to_string(r.yields) +
            "), want " + std::to_string(yields),
        r.stats.yields == yields && r.yields == int(yields));
  Check(std::string(tag) + ": sleeps " + std::to_string(r.stats.sleeps) + " (calls " + std::to_string(r.sleeps) +
            "), want " + std::to_string(sleeps),
        r.stats.sleeps == sleeps && r.sleeps == int(sleeps));
}

// The rows a team of game threads makes: the main thread (id 6, the caller unless a case says otherwise), pool
// entries (kind 1), the loader (kind 2), the D3D kick thread (kind 3).
static std::vector<FakeRow> Team(uint32_t pool_parked_from) {
  return {{6, 1, 1}, {7, 1, pool_parked_from}, {8, 1, 1}, {40, 2, 1}, {12, 3, 1}};
}

// (a) every kind 1 and 2 row except the caller at depth >= 1: kParked at the first census, no wait.
// Likeliest wrong: a loop that always waits once before reading (their model reads first): a yield shows.
static void TestAllParked() {
  Group("a (all parked)");
  FakeCensus c;
  c.rows = Team(1);
  c.rows[0].parked_from = kNever;  // the caller runs: it is the one asking
  c.ended = 2;
  const Result r = Run(6, c);
  CheckPark("(a)", r, rb::Park::kParked);
  CheckCounts("(a)", r, 1, 0, 0);
  Check("(a) *n = 5 rows of the last census, the caller's included (rows[0].id 6, depth 0)",
        r.n == 5 && r.rows[0].id == 6 && r.rows[0].depth == 0);
  Check("(a) rows[5] untouched (sentinel)", r.rows[5].id == 0xEEEEEEEEu);
  Check("(a) stats.ended = the census's 2", r.stats.ended == 2);
  Check("(a) stats.unparked 0, unlisted_id 0, overflow false, waited_us 0",
        r.stats.unparked == 0 && r.stats.unlisted_id == 0 && !r.stats.overflow && r.stats.waited_us == 0);
}

// (b) one row at depth 0 that is parked from the 71st census: 70 waits = 64 yields then 6 sleeps, kParked.
// Likeliest wrong: no yield phase (70 sleeps), or 63 / 65 yields (an off-by-one in the phase test).
static void TestRises() {
  Group("b (rises after 70 polls)");
  FakeCensus c;
  c.rows = Team(71);
  c.rows[0].parked_from = kNever;
  const Result r = Run(6, c);
  CheckPark("(b)", r, rb::Park::kParked);
  CheckCounts("(b)", r, 71, 64, 6);
  Check("(b) waited_us = 6 sleeps x 2000 = 12000: " + std::to_string(r.stats.waited_us), r.stats.waited_us == 12000);
  Check("(b) the rows are the LAST census's (row 7 depth 1, ctx_hash marker 0x1000 + 71)",
        r.n == 5 && r.rows[1].id == 7 && r.rows[1].depth == 1 && r.rows[1].ctx_hash == 0x1000u + 71);
  Check("(b) stats.unparked 0 at the end", r.stats.unparked == 0);
}

// (c) one row that never rises: kTimeout at the first clock reading at or past start + 50,000 us: 64 yields, then
// sleeps until the reading is 50,000 past the start: 25 sleeps (25 x 2 ms = 50 ms exactly).
// Likeliest wrong: '>' for '>=' (a 26th sleep), no ceiling (the loop never ends: the run hangs past its count), an
// absolute comparison (the clock starts at 1,000,000: kTimeout at once).
static void TestTimeout() {
  Group("c (never rises)");
  FakeCensus c;
  c.rows = Team(kNever);
  c.rows[0].parked_from = kNever;
  const Result r = Run(6, c);
  CheckPark("(c)", r, rb::Park::kTimeout);
  CheckCounts("(c)", r, 90, 64, 25);
  Check("(c) waited_us = 50000: " + std::to_string(r.stats.waited_us), r.stats.waited_us == 50000);
  Check("(c) the unparked id reported: unparked " + std::to_string(r.stats.unparked) + ", ids[0] " +
            std::to_string(r.stats.unparked_ids[0]) + ", want 1 and 7",
        r.stats.unparked == 1 && r.stats.unparked_ids[0] == 7);
  Check("(c) the caller (6) is not among the unparked ids", r.stats.unparked_ids[0] != 6);
}

// (c2) the last accepted edge: the row parks at the 90th census, the one right after the 25th sleep. The census comes
// before the clock reading, so it counts: kParked with the same 64 + 25 waits. Likeliest wrong: the clock read and
// compared before the census (kTimeout here).
static void TestParksAtCeiling() {
  Group("c2 (parks at the last census)");
  FakeCensus c;
  c.rows = Team(90);
  c.rows[0].parked_from = kNever;
  const Result r = Run(6, c);
  CheckPark("(c2)", r, rb::Park::kParked);
  CheckCounts("(c2)", r, 90, 64, 25);
  Check("(c2) waited_us = 50000 (the reading after the parked census): " + std::to_string(r.stats.waited_us),
        r.stats.waited_us == 50000);
}

// (c3) two rows that never rise and one that does: every still-running id listed in census order.
static void TestTimeoutIds() {
  Group("c3 (two never rise)");
  FakeCensus c;
  c.rows = {{6, 1, kNever}, {21, 1, kNever}, {8, 1, 3}, {33, 2, kNever}, {12, 3, kNever}};
  const Result r = Run(6, c);
  CheckPark("(c3)", r, rb::Park::kTimeout);
  Check("(c3) unparked 2, ids 21 then 33 (not the caller 6, not the kind 3 row 12, not row 8)",
        r.stats.unparked == 2 && r.stats.unparked_ids[0] == 21 && r.stats.unparked_ids[1] == 33);
}

// (d) a kind 0 row alive: kUnlisted at the first census, no wait, its id reported. The row is at depth 1, so the
// likeliest wrong versions (kind 0 skipped; kind 0 waited for like kind 1) both answer kParked; another row at depth 0
// makes "kind 0 skipped" and "waited for" wait too.
static void TestUnlisted() {
  Group("d (kind 0 alive)");
  FakeCensus c;
  c.rows = {{6, 1, kNever}, {7, 1, 1}, {55, 0, 1}, {40, 2, 1}};
  const Result r = Run(6, c);
  CheckPark("(d) kind 0 at depth 1", r, rb::Park::kUnlisted);
  CheckCounts("(d) kind 0 at depth 1", r, 1, 0, 0);
  Check("(d) unlisted_id 55, overflow false", r.stats.unlisted_id == 55 && !r.stats.overflow);
  FakeCensus c2;
  c2.rows = {{6, 1, kNever}, {7, 1, kNever}, {56, 0, kNever}};
  const Result r2 = Run(6, c2);
  CheckPark("(d) kind 0 at depth 0 beside a running kind 1 row", r2, rb::Park::kUnlisted);
  CheckCounts("(d) kind 0 at depth 0", r2, 1, 0, 0);
  Check("(d) unlisted_id 56", r2.stats.unlisted_id == 56);
  // The caller's own row skipped first, whatever its kind: a kind 0 caller is not refused.
  FakeCensus c3;
  c3.rows = {{9, 0, kNever}, {7, 1, 1}};
  const Result r3 = Run(9, c3);
  CheckPark("(d) the caller's own kind 0 row", r3, rb::Park::kParked);
}

// (e) kind 3 rows at depth 0 are never waited for. Likeliest wrong: kind 3 waited for (kTimeout, 64 yields).
static void TestKind3() {
  Group("e (kind 3)");
  FakeCensus c;
  c.rows = {{6, 1, kNever}, {12, 3, kNever}, {13, 3, kNever}, {7, 1, 1}, {40, 2, 1}};
  const Result r = Run(6, c);
  CheckPark("(e)", r, rb::Park::kParked);
  CheckCounts("(e)", r, 1, 0, 0);
}

// (f) the caller's row at depth 0 is skipped by id, not by position: the caller is the third row. Likeliest wrong:
// the caller not skipped (kTimeout), or the first row skipped (row 6 then runs: kTimeout).
static void TestCallerSkipped() {
  Group("f (caller skipped)");
  FakeCensus c;
  c.rows = {{6, 1, 1}, {7, 1, 1}, {31, 1, kNever}, {40, 2, 1}};
  const Result r = Run(31, c);
  CheckPark("(f)", r, rb::Park::kParked);
  CheckCounts("(f)", r, 1, 0, 0);
  FakeCensus c2;
  c2.rows = {{6, 1, kNever}, {7, 1, 1}, {31, 1, 1}};
  const Result r2 = Run(31, c2);
  CheckPark("(f) another row at depth 0 with the caller parked", r2, rb::Park::kTimeout);
  Check("(f) the running row 6 reported", r2.stats.unparked == 1 && r2.stats.unparked_ids[0] == 6);
}

// (i) more threads listed than rows can hold: kUnlisted at once (rows past the capacity were never seen), *n = the
// capacity, overflow set, unlisted_id 0. Likeliest wrong: the rows seen judged alone (kParked).
static void TestOverflow() {
  Group("i (overflow)");
  FakeCensus c;
  c.rows = {{6, 1, kNever}, {7, 1, 1}, {8, 1, 1}, {9, 1, kNever}, {10, 2, 1}};
  const Result r = Run(6, c, 3);
  CheckPark("(i)", r, rb::Park::kUnlisted);
  CheckCounts("(i)", r, 1, 0, 0);
  Check("(i) *n = 3, overflow true, unlisted_id 0, rows[3] untouched",
        r.n == 3 && r.stats.overflow && r.stats.unlisted_id == 0 && r.rows[3].id == 0xEEEEEEEEu);
}

// T14 fix 1 (F4, review I-1): the census as the real one behaves. Every census is judged afresh: a row parked earlier
// that is back at depth 0 is running again, a depth-2 row is parked, a row listed from a later census is waited for.
// (l) row 7 parked at census 1, at depth 0 at censuses 2-9 (its wait woke), parked again at census 10; row 8 runs at
// census 1 only, so the park is still waiting at census 2. Likeliest wrong: a latch (a row once seen parked stays
// parked: kParked at census 2, 1 yield). The snapshot of the stats at each next census shows id 7 reported while down.
static void TestDropsAndRises() {
  Group("l (drops and rises)");
  FakeCensus c;
  c.rows = {{6, 1, kNever}, {7, 1, 0, {1, 0, 0, 0, 0, 0, 0, 0, 0, 1}}, {8, 1, 2}, {40, 2, 1}, {12, 3, kNever}};
  const Result r = Run(6, c);
  CheckPark("(l)", r, rb::Park::kParked);
  CheckCounts("(l)", r, 10, 9, 0);
  const CensusSeen s1 = SeenAfter(c, 1), s2 = SeenAfter(c, 2), s9 = SeenAfter(c, 9);
  Check("(l) census 1 judged: unparked " + std::to_string(s1.unparked) + " id " + std::to_string(s1.id0) +
            ", want 1 and 8 (row 7 parked then)",
        s1.unparked == 1 && s1.id0 == 8);
  Check("(l) census 2 judged: unparked " + std::to_string(s2.unparked) + " id " + std::to_string(s2.id0) +
            ", want 1 and 7 (row 7 back at depth 0 is running again)",
        s2.unparked == 1 && s2.id0 == 7);
  Check("(l) census 9 judged: unparked " + std::to_string(s9.unparked) + " id " + std::to_string(s9.id0) +
            ", want 1 and 7",
        s9.unparked == 1 && s9.id0 == 7);
  Check("(l) the rows are census 10's: row 7 depth 1, marker 0x1000 + 10",
        r.n == 5 && r.rows[1].id == 7 && r.rows[1].depth == 1 && r.rows[1].ctx_hash == 0x1000u + 10);
  // (l2) the same row never parks again: kTimeout with id 7 reported (a latch answers kParked at census 2)
  FakeCensus c2;
  c2.rows = {{6, 1, kNever}, {7, 1, 0, {1, 0}}, {8, 1, 2}, {40, 2, 1}};
  const Result r2 = Run(6, c2);
  CheckPark("(l2) parked at census 1, running from census 2 on", r2, rb::Park::kTimeout);
  Check("(l2) unparked 1, id 7: unparked " + std::to_string(r2.stats.unparked) + " ids[0] " +
            std::to_string(r2.stats.unparked_ids[0]),
        r2.stats.unparked == 1 && r2.stats.unparked_ids[0] == 7);
}

// (m) depth 2 (a counted wait inside a counted wait) is parked: row 7 at depth 2 throughout, row 8 at depth 0 at
// census 1 and at depth 2 from census 2. Likeliest wrong: parked only at depth exactly 1 (row 7 never parks: kTimeout).
static void TestDepthTwo() {
  Group("m (depth 2)");
  FakeCensus c;
  c.rows = {{6, 1, kNever}, {7, 1, 0, {2}}, {8, 2, 0, {0, 2}}, {40, 2, 1}};
  const Result r = Run(6, c);
  CheckPark("(m)", r, rb::Park::kParked);
  CheckCounts("(m)", r, 2, 1, 0);
  Check("(m) census 1 judged: row 8 the one running (unparked " + std::to_string(SeenAfter(c, 1).unparked) + ", id " +
            std::to_string(SeenAfter(c, 1).id0) + ")",
        SeenAfter(c, 1).unparked == 1 && SeenAfter(c, 1).id0 == 8);
  Check("(m) the last rows show depth 2 for rows 7 and 8", r.rows[1].depth == 2 && r.rows[2].depth == 2);
}

// (n) a kind 1 row (id 50) that is first listed at census 3, at depth 0, and parks at census 5; row 8 runs until
// census 3, so the park is still waiting when row 50 appears. Likeliest wrong: only the ids of the first census are
// waited for (kParked at census 4, row 50 still running).
static void TestLateRow() {
  Group("n (late row)");
  FakeCensus c;
  c.rows = {{6, 1, kNever}, {8, 1, 4}, {50, 1, 0, {0, 0, 0, 0, 1}, 3}, {40, 2, 1}};
  const Result r = Run(6, c);
  CheckPark("(n)", r, rb::Park::kParked);
  CheckCounts("(n)", r, 5, 4, 0);
  const CensusSeen s2 = SeenAfter(c, 2), s3 = SeenAfter(c, 3), s4 = SeenAfter(c, 4);
  Check("(n) census 2 judged: unparked " + std::to_string(s2.unparked) + ", want 1 (row 50 not listed yet)",
        s2.unparked == 1 && s2.id0 == 8);
  Check("(n) census 3 judged: unparked " + std::to_string(s3.unparked) + ", want 2 (rows 8 and 50)",
        s3.unparked == 2 && s3.id0 == 8);
  Check("(n) census 4 judged: unparked " + std::to_string(s4.unparked) + " id " + std::to_string(s4.id0) +
            ", want 1 and 50 (the late row is waited for)",
        s4.unparked == 1 && s4.id0 == 50);
  Check("(n) *n = 4 rows in the last census, row 50 at depth 1",
        r.n == 4 && r.rows[2].id == 50 && r.rows[2].depth == 1);
}

// (k) stats may be null.
static void TestNullStats() {
  Group("k (null stats)");
  FakeCensus c;
  c.rows = Team(3);
  c.rows[0].parked_from = kNever;
  g_now = 1000000;
  g_yield_calls = g_sleep_calls = g_clock_reads = 0;
  ss::ThreadRow rows[8];
  size_t n = 8;
  const rb::ParkCensus source{&FakeTake, &c};
  const rb::Park p = rb::ParkOthers(6, kFakeClock, source, rows, &n, nullptr);
  Check("(k) null stats: kParked after 2 yields", p == rb::Park::kParked && g_yield_calls == 2 && n == 5);
}

// (h) DOA4_RB_WAIT: the plain form makes no call and does not evaluate its argument; the rollback form enters once
// before the body (depth 1 inside), with the site, and leaves once after it. Likeliest wrong: the rollback form empty
// (the plain one copied), or the leave missing.
static void TestWaitMacro() {
  Group("h (DOA4_RB_WAIT)");
  g_enter = g_leave = 0;
  g_last_site = -1;
  int evaluations = 0;
  {
    DOA4_RB_WAIT((++evaluations, 6));
    Check("(h) plain form inside the scope: no enter", g_enter == 0);
  }
  Check("(h) plain form: no call (enter 0, leave 0) and the argument not evaluated",
        g_enter == 0 && g_leave == 0 && evaluations == 0);
#if defined(DOA4_ROLLBACK)
  Check("(h) this file is the plain form (DOA4_ROLLBACK not defined here)", false);
#endif
  Check("(h) rb_park_host_test_rb.cpp is the rollback form", RollbackFormDefined());
  int depth_inside = -1;
  evaluations = 0;
  RollbackWaitSite(5, &evaluations, &depth_inside);
  Check("(h) rollback form: enter 1, leave 1, site 5, argument evaluated once: enter " + std::to_string(g_enter) +
            " leave " + std::to_string(g_leave) + " site " + std::to_string(g_last_site) + " evaluations " +
            std::to_string(evaluations),
        g_enter == 1 && g_leave == 1 && g_last_site == 5 && evaluations == 1);
  Check("(h) rollback form: inside the scope the depth is 1 (enter before the body, leave after): " +
            std::to_string(depth_inside),
        depth_inside == 1);
}

// (o) AnyKind2InTransientWait: host kind-2 audio callbacks and guest CRI sound threads in RtlEnterCriticalSection.
static void TestKind2TransientWait() {
  Group("o (kind 2 transient wait)");
  Check("(o) null rows returns false", !rb::AnyKind2InTransientWait(nullptr, 4));
  ss::ThreadRow rows[4]{};
  // Idle host kind-2 worker (start=0, site=0, lr=0) + idle guest CRI sound thread (Sleep lr=0x827939B8).
  rows[0].id = 3; rows[0].kind = 2; rows[0].start = 0; rows[0].site = 0; rows[0].lr = 0; rows[0].depth = 1;
  rows[1].id = 8; rows[1].kind = 2; rows[1].start = 0x829BC8F8u; rows[1].site = 0; rows[1].lr = 0x827939B8u; rows[1].depth = 1;
  rows[2].id = 9; rows[2].kind = 2; rows[2].start = 0x823FC5A0u; rows[2].site = 0; rows[2].lr = 0x829C8E94u; rows[2].depth = 1;
  rows[3].id = 10; rows[3].kind = 1; rows[3].start = 0x829BC8F8u; rows[3].site = 0; rows[3].lr = 0x829C8E94u; rows[3].depth = 1;
  Check("(o) idle host kind-2, idle CRI sleep, non-sound kind-2, and kind-1 all return false",
        !rb::AnyKind2InTransientWait(rows, 4));

  // Host kind-2 inside a guest callback (lr != 0 or site != 0).
  rows[0].lr = 0x82765540u;
  Check("(o) host kind-2 with lr != 0 returns true", rb::AnyKind2InTransientWait(rows, 4));
  rows[0].lr = 0;
  rows[0].site = 2;
  Check("(o) host kind-2 with site != 0 returns true", rb::AnyKind2InTransientWait(rows, 4));
  rows[0].site = 0;

  // All four guest CRI sound threads parked at sub_829C8E70 -> RtlEnterCriticalSection (0x829C8E94).
  const uint32_t sound_starts[] = {0x829C96B0u, 0x829BC8F8u, 0x829BC980u, 0x829BC458u};
  for (uint32_t s : sound_starts) {
    rows[1].start = s;
    rows[1].lr = 0x829C8E94u;
    Check("(o) guest sound thread " + std::to_string(s) + " at RtlEnterCriticalSection returns true",
          rb::AnyKind2InTransientWait(rows, 4));
    rows[1].lr = 0x827939B8u;
    Check("(o) guest sound thread " + std::to_string(s) + " at Sleep returns false",
          !rb::AnyKind2InTransientWait(rows, 4));
  }
}

int main() {
  TestAllParked();
  TestRises();
  TestTimeout();
  TestParksAtCeiling();
  TestTimeoutIds();
  TestUnlisted();
  TestKind3();
  TestCallerSkipped();
  TestOverflow();
  TestDropsAndRises();
  TestDepthTwo();
  TestLateRow();
  TestNullStats();
  TestWaitMacro();
  TestKind2TransientWait();
  const char* kGroups = "a (all parked),b (rises after 70 polls),c (never rises),c2 (parks at the last census),"
                        "c3 (two never rise),d (kind 0 alive),e (kind 3),f (caller skipped),i (overflow),"
                        "l (drops and rises),m (depth 2),n (late row),k (null stats),h (DOA4_RB_WAIT),"
                        "o (kind 2 transient wait)";
  if (g_groups_done != kGroups) {
    std::printf("FAIL a group did not run: ran [%s]\n", g_groups_done.c_str());
    ++g_failures;
  }
  if (g_failures != 0) {
    std::printf("FAILED: %d checks, %d failures\n", g_checks, g_failures);
    return 1;
  }
  std::printf("PASSED: %d checks, 0 failures\n", g_checks);
  return 0;
}
