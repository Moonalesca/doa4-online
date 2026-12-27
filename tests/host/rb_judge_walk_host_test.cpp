// Host test of the judge's exe walk parts (plan T16; T16e brief Z31, Z33, Z34, Z35's helper and section 2, with its
// S5 check m1, m5-m7; ledger R296, R297; T16 fix 2, R314-R316): src/rollback/rb_judge_walk_win.cpp (ParseJudgeSwitches,
// PageCommitted, CommittedKeys, RangeCommitted, CommitRunOver, GuardedCopy, ReadOnlyPages, GuestViewRuns) over its own VirtualAlloc
// fixture. No SDK source, no SDK handler: Z34's exception chain in the exe is read, not run (the walk cpp's head).
//
// Fixture: one reservation of 16 pages: 0-3 committed RW, 4-5 reserved only, 6 PAGE_READONLY, 7 PAGE_NOACCESS,
// 8 RW + PAGE_GUARD, 9-15 RW; a fake page_ptr over it (key k -> page k), a jumping one (key 12 -> a page of a second
// reservation) and a null one. The execute rows use an allocation of their own (inside 9-15 they would split the
// region the "from 9" row needs); page 8's guard bit clears at its first touch, so every row that reads page 8's state
// runs before the one guard-page copy row, which runs last (m5). Each row names the likeliest wrong version it
// separates; rows a do-nothing stub already passes are named GUARD-on-stub with the mutant that turns them red.
// Prints "PASSED: N checks, 0 failures" (or FAILED) as its last line.

#ifndef NOMINMAX
#define NOMINMAX
#endif
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>

#include "../../src/rollback/rb_judge_walk_win.h"

#include <algorithm>
#include <cstdio>
#include <cstring>
#include <string>
#include <vector>

using namespace doa4::rb::judge;

namespace {

int g_checks = 0, g_failures = 0;
void Check(const std::string& what, bool ok) {
  ++g_checks;
  if (!ok) {
    ++g_failures;
    std::printf("FAIL %s\n", what.c_str());
    std::fflush(stdout);
  }
}
template <typename A, typename B>
void CheckEq(const std::string& what, const A& got, const B& want) {
  Check(what, got == want);
}
void Group(const char* name) {
  std::printf("-- %s\n", name);
  std::fflush(stdout);
}

constexpr size_t kPage = 4096;
uint8_t* g_res = nullptr;    // the 16-page reservation
uint8_t* g_other = nullptr;  // the jumping fake's page 12
uint8_t* Page(uint32_t k) { return g_res + size_t(k) * kPage; }

uint8_t* LinearPtr(uint32_t key) { return key < 16 ? Page(key) : nullptr; }
uint8_t* JumpPtr(uint32_t key) {
  if (key == 12) return g_other;
  return key < 16 ? Page(key) : nullptr;
}
// A jump inside the same VirtualQuery region (key 12 -> page 14 of 9-15, as two heaps' keys inside one save-view
// region would): only the linearity test stops the run there (the second reservation may lie above the region's
// end, where the region edge alone would stop it: the mutant round showed the first jump row passing without it).
uint8_t* JumpInRegionPtr(uint32_t key) {
  if (key == 12) return Page(14);
  return key < 16 ? Page(key) : nullptr;
}
uint8_t* NullPtr(uint32_t) { return nullptr; }

bool Commit(uint32_t first, uint32_t count, DWORD protect) {
  return VirtualAlloc(Page(first), count * kPage, MEM_COMMIT, protect) != nullptr;
}

bool BuildFixture() {
  g_res = static_cast<uint8_t*>(VirtualAlloc(nullptr, 16 * kPage, MEM_RESERVE, PAGE_NOACCESS));
  g_other = static_cast<uint8_t*>(VirtualAlloc(nullptr, kPage, MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE));
  if (g_res == nullptr || g_other == nullptr) return false;
  if (!Commit(0, 4, PAGE_READWRITE) || !Commit(9, 7, PAGE_READWRITE) || !Commit(6, 1, PAGE_READWRITE) ||
      !Commit(7, 1, PAGE_READWRITE) || !Commit(8, 1, PAGE_READWRITE)) {
    return false;
  }
  for (size_t i = 0; i < 4 * kPage; ++i) g_res[i] = uint8_t(i * 7 + 3);
  DWORD old = 0;
  return VirtualProtect(Page(6), kPage, PAGE_READONLY, &old) && VirtualProtect(Page(7), kPage, PAGE_NOACCESS, &old) &&
         VirtualProtect(Page(8), kPage, PAGE_READWRITE | PAGE_GUARD, &old);
}

// Page 8 still guarded (a VirtualQuery does not touch it).
bool Guarded8() {
  MEMORY_BASIC_INFORMATION info{};
  return VirtualQuery(Page(8), &info, sizeof info) != 0 && (info.Protect & PAGE_GUARD) != 0;
}

void TestPageCommitted() {
  Group("PageCommitted (Z33)");
  Check("committed: page 0 (RW) true", PageCommitted(Page(0)));
  Check("committed: page 6 (READONLY) true (wrong: a write bit demanded)", PageCommitted(Page(6)));
  Check("committed: page 9 (RW) true", PageCommitted(Page(9)));
  Check("committed: page 4 (reserved) false (wrong: VirtualQuery success alone; GUARD-on-stub, mutant break)",
        !PageCommitted(Page(4)));
  Check("committed: page 7 (NOACCESS) false (wrong: State alone; mutant state_only)", !PageCommitted(Page(7)));
  Check("committed: page 8 (GUARD) false (wrong: PAGE_GUARD not tested; mutant no_guard_test)", !PageCommitted(Page(8)));
  Check("committed: null false (GUARD-on-stub)", !PageCommitted(nullptr));
  Check("fixture: page 8 still guarded after PageCommitted", Guarded8());
}

void TestCommitRun() {
  Group("CommitRunOver (Z33, m7)");
  bool c = false;
  uint32_t r = CommitRunOver(&LinearPtr, 0, 16, &c);
  CheckEq("run: from 0 end 16 -> 4 (wrong: run ignoring the region edge)", r, 4u);
  Check("run: from 0 committed", c);
  c = true;
  r = CommitRunOver(&LinearPtr, 4, 16, &c);
  CheckEq("run: from 4 end 16 -> 2 (reserved 4-5)", r, 2u);
  Check("run: from 4 not committed", !c);
  r = CommitRunOver(&LinearPtr, 2, 3, &c);
  CheckEq("run: from 2 end 3 -> 1 (wrong: end not clamped; mutant no_end_clamp)", r, 1u);
  Check("run: from 2 end 3 committed", c);
  r = CommitRunOver(&LinearPtr, 6, 16, &c);
  CheckEq("run: from 6 end 16 -> 1 (wrong: a protect change counted as one run)", r, 1u);
  Check("run: from 6 committed (READONLY)", c);
  c = true;
  r = CommitRunOver(&LinearPtr, 7, 16, &c);
  CheckEq("run: from 7 end 16 -> 1", r, 1u);
  Check("run: from 7 not committed (wrong: State alone; mutant state_only)", !c);
  c = true;
  r = CommitRunOver(&LinearPtr, 8, 16, &c);
  CheckEq("run: from 8 end 16 -> 1", r, 1u);
  Check("run: from 8 not committed (wrong: PAGE_GUARD not tested; mutant no_guard_test)", !c);
  r = CommitRunOver(&LinearPtr, 9, 16, &c);
  CheckEq("run: from 9 end 16 over the linear fake -> 7", r, 7u);
  r = CommitRunOver(&JumpPtr, 9, 16, &c);
  CheckEq("run: from 9 end 16, key 12 in a second reservation -> 3 (section 2's row; separates region_only only when "
          "that reservation lies below the region's end)",
          r, 3u);
  Check("run: from 9 jumping committed", c);
  r = CommitRunOver(&JumpInRegionPtr, 9, 16, &c);
  CheckEq("run: from 9 end 16, a jump inside the region -> 3 (wrong: RegionSize only; mutant region_only)", r, 3u);
  c = true;
  r = CommitRunOver(&NullPtr, 5, 16, &c);
  CheckEq("run: null page_ptr -> 1 (GUARD-on-stub)", r, 1u);
  Check("run: null page_ptr not committed", !c);
  Check("fixture: page 8 still guarded after CommitRunOver", Guarded8());
}

void TestReadOnly() {
  Group("ReadOnlyPages (Z35's helper, m1)");
  CheckEq("read-only: pages 0-9 -> 1, page 6 (wrong: no-access counted; mutant noaccess_counted)",
          ReadOnlyPages(Page(0), 10), 1u);
  CheckEq("read-only: page 6 alone -> 1", ReadOnlyPages(Page(6), 1), 1u);
  CheckEq("read-only: pages 7-8 -> 0 (no access and guard are not read-only)", ReadOnlyPages(Page(7), 2), 0u);
  CheckEq("read-only: pages 0-3 (RW) -> 0 (GUARD-on-stub, mutant break)", ReadOnlyPages(Page(0), 4), 0u);
  uint8_t* const x = static_cast<uint8_t*>(VirtualAlloc(nullptr, 2 * kPage, MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE));
  DWORD old = 0;
  const bool made = x != nullptr && VirtualProtect(x, kPage, PAGE_EXECUTE_READ, &old) &&
                    VirtualProtect(x + kPage, kPage, PAGE_EXECUTE_READWRITE, &old);
  Check("fixture: the execute pages", made);
  if (made) {
    CheckEq("read-only: PAGE_EXECUTE_READ counted", ReadOnlyPages(x, 1), 1u);
    CheckEq("read-only: PAGE_EXECUTE_READWRITE not counted (wrong: only PAGE_READWRITE as a write bit)",
            ReadOnlyPages(x + kPage, 1), 0u);
    CheckEq("read-only: both -> 1", ReadOnlyPages(x, 2), 1u);
  }
  Check("fixture: page 8 still guarded after ReadOnlyPages", Guarded8());
}

// ---- T16 fix 2 (X2, X6, the S5 check B1, B2, M1, M4, M5; ledger R314-R316) ------------------------------------------
// Query counts are derived from the fixture's regions before any run ([0-3] RW, [4-5] reserved, [6] READONLY, [7]
// NOACCESS, [8] GUARD, [9-15] RW): VirtualQuery's region starts at the queried page, so a key is answered from the
// cache only when it lies at or above the last queried page and below that region's end.
size_t g_ptr_calls = 0;
uint8_t* CountingPtr(uint32_t key) {
  ++g_ptr_calls;
  return LinearPtr(key);
}
constexpr uint32_t kFailKey = 100;
uint8_t* g_fail = nullptr;  // lpMaximumApplicationAddress + 0x10000: VirtualQuery fails there (B1)
uint8_t* FailPtr(uint32_t key) { return key == kFailKey ? g_fail : LinearPtr(key); }

struct KeysRun {
  std::string answers;   // CommittedKeys' out, one digit a key
  std::string expected;  // PageCommitted(page_ptr(key)) a key, the contract
  size_t queries = 0;
};
KeysRun RunKeys(uint8_t* (*ptr)(uint32_t), const std::vector<uint32_t>& keys) {
  KeysRun r;
  std::vector<uint8_t> out(keys.size() + 1, 7);  // 7: never written by the function
  r.queries = CommittedKeys(ptr, keys.data(), keys.size(), out.data());
  for (size_t i = 0; i < keys.size(); ++i) {
    r.answers += char('0' + out[i]);
    r.expected += PageCommitted(ptr(keys[i])) ? '1' : '0';
  }
  if (out[keys.size()] != 7) r.answers += "!past n";
  return r;
}
std::vector<uint32_t> Range(uint32_t from, uint32_t to) {  // from..to inclusive, either direction
  std::vector<uint32_t> v;
  for (uint32_t k = from;; k = from <= to ? k + 1 : k - 1) {
    v.push_back(k);
    if (k == to) break;
  }
  return v;
}

void TestCommittedKeys() {
  Group("CommittedKeys (T16 fix 2 X2: one VirtualQuery per region)");
  struct Row {
    const char* what;
    uint8_t* (*ptr)(uint32_t);
    std::vector<uint32_t> keys;
    size_t queries;
  };
  const std::vector<Row> rows = {
      {"sorted 0..16 (16 -> null)", &LinearPtr, Range(0, 16), 6},
      {"reversed 16..0", &LinearPtr, Range(16, 0), 16},
      {"duplicates (3, 3, 3)", &LinearPtr, {3, 3, 3}, 1},
      {"interleaved (0, 9, 1, 10)", &LinearPtr, {0, 9, 1, 10}, 4},
      {"a null key inside one region (0, 16, 1)", &LinearPtr, {0, 16, 1}, 1},
      {"JumpPtr 0..15 (key 12 -> g_other)", &JumpPtr, Range(0, 15), 8},
      {"JumpInRegionPtr 0..15 (key 12 -> page 14)", &JumpInRegionPtr, Range(0, 15), 6},
  };
  for (const Row& row : rows) {
    const KeysRun r = RunKeys(row.ptr, row.keys);
    CheckEq(std::string("keys: ") + row.what + ": answers equal per-key PageCommitted (" + r.expected + ")",
            r.answers, r.expected);
    CheckEq(std::string("keys: ") + row.what + ": " + std::to_string(row.queries) + " queries", r.queries,
            row.queries);
  }
  // [0-3] 1, [4-5] 0, 6 1, 7 0, 8 0, [9-15] 1, 16 (null) 0: written from the layout.
  CheckEq("keys: sorted 0..16 answers pinned", RunKeys(&LinearPtr, Range(0, 16)).answers,
          std::string("11110010011111110"));
  if (g_fail != nullptr) {
    const KeysRun r = RunKeys(&FailPtr, {0, kFailKey, 1});
    CheckEq("keys: a failed query (0, F, 1) -> 1 0 1", r.answers, std::string("101"));
    CheckEq("keys: a failed query empties the cache -> 3 queries (mutant fail_keeps_cache: 2)", r.queries, size_t(3));
  }
  {
    MEMORY_BASIC_INFORMATION info{};
    Check("fixture (precondition): VirtualQuery fails at the failing address",
          g_fail != nullptr && VirtualQuery(g_fail, &info, sizeof info) == 0);
  }
  uint8_t none = 9;
  CheckEq("keys: n = 0 -> 0 queries (GUARD-on-stub)", CommittedKeys(&LinearPtr, nullptr, 0, &none), size_t(0));
  CheckEq("keys: n = 0 writes nothing", int(none), 9);
  g_ptr_calls = 0;
  const std::vector<uint32_t> sorted = Range(0, 16);
  std::vector<uint8_t> out(sorted.size(), 0);
  CommittedKeys(&CountingPtr, sorted.data(), sorted.size(), out.data());
  CheckEq("keys: page_ptr called once a key (17; GUARD-on-stub)", g_ptr_calls, sorted.size());
  Check("fixture: page 8 still guarded after CommittedKeys", Guarded8());
}

uint8_t* AddrPtr(uint32_t a) { return LinearPtr(a >> 12); }
uint8_t* AddrJumpPtr(uint32_t a) { return JumpPtr(a >> 12); }

void TestRangeCommitted() {
  Group("RangeCommitted (the driver's per-frame check: equal to PageCommitted page by page)");
  struct Row {
    uint32_t first, pages;
    bool want;
  };
  // From the layout: 0-3 RW, 4-5 reserved, 6 READONLY, 7 NOACCESS, 8 GUARD, 9-15 RW, 16 null.
  const Row rows[] = {{0, 1, true},  {0, 4, true},  {0, 5, false}, {4, 1, false},  {4, 2, false}, {3, 2, false}, {5, 2, false},
                      {6, 1, true},  {6, 2, false}, {7, 1, false}, {8, 1, false},  {8, 2, false}, {9, 7, true},  {15, 1, true},
                      {15, 2, false}, {16, 1, false}};
  for (const Row& r : rows) {
    CheckEq("range: pages " + std::to_string(r.first) + "+" + std::to_string(r.pages) + (r.want ? " true" : " false"),
            RangeCommitted(&AddrPtr, r.first << 12, r.pages << 12), r.want);
  }
  size_t bad = 0, both[2] = {};
  for (uint8_t* (*ptr)(uint32_t) : {&AddrPtr, &AddrJumpPtr}) {
    for (uint32_t a = 0; a < 17; ++a) {
      for (uint32_t n = 1; n <= 17 - a; ++n) {
        bool want = true;
        for (uint32_t i = 0; i < n; ++i) want = want && PageCommitted(ptr((a + i) << 12));
        ++both[want];
        if (RangeCommitted(ptr, a << 12, n << 12) != want) ++bad;
      }
    }
  }
  CheckEq("range: every (first, pages) over both layouts equals the per-page loop", bad, size_t(0));
  Check("range: the loop above saw both answers", both[0] > 20 && both[1] > 20);
  Check("range: 4 bytes over the edge 3|4 false (the last byte's page counts)", !RangeCommitted(&AddrPtr, 0x3FFE, 4));
  Check("range: 2 bytes up to the edge 3|4 true", RangeCommitted(&AddrPtr, 0x3FFE, 2));
  Check("range: 4 bytes over the edge 0|1 true", RangeCommitted(&AddrPtr, 0x0FFE, 4));
  Check("range: n = 0 false", !RangeCommitted(&AddrPtr, 0, 0));
  Check("range: past 4 GB false", !RangeCommitted([](uint32_t) { return Page(0); }, 0xFFFFFFFCu, 8));
  Check("range: up to 4 GB true", RangeCommitted([](uint32_t) { return Page(0); }, 0xFFFFFFFCu, 4));
  // Two pages of one range may lie anywhere: here the second below the first, both unknown to the working set.
  Check("range: a reserved page below the committed one before it: false",
        !RangeCommitted([](uint32_t a) { return a < kPage ? Page(9) : Page(4); }, 0, 2 * kPage));
  Check("fixture: page 8 still guarded after RangeCommitted", Guarded8());

  // A second view of one section, as the save view is: its pages are committed but in no working set until read there.
  constexpr uint32_t kPages = 80;
  HANDLE map = CreateFileMappingW(INVALID_HANDLE_VALUE, nullptr, PAGE_READWRITE | SEC_RESERVE, 0, 100 * kPage, nullptr);
  uint8_t* const guest = map ? static_cast<uint8_t*>(MapViewOfFile(map, FILE_MAP_ALL_ACCESS, 0, 0, 0)) : nullptr;
  static uint8_t* save = nullptr;
  save = map ? static_cast<uint8_t*>(MapViewOfFile(map, FILE_MAP_ALL_ACCESS, 0, 0, 0)) : nullptr;
  const bool made = guest != nullptr && save != nullptr && VirtualAlloc(guest, kPages * kPage, MEM_COMMIT, PAGE_READWRITE);
  Check("fixture: two views, 80 of 100 pages committed", made);
  if (!made) return;
  const auto ptr = [](uint32_t a) { return save + a; };
  uint32_t slow = 99;
  Check("range: committed, never read through this view: true", RangeCommitted(ptr, 0, kPages << 12, &slow));
  CheckEq("range: never read: one region, one slow query", slow, 1u);
  Check("range: past the committed pages: false", !RangeCommitted(ptr, 0, (kPages + 1) << 12));
  volatile uint8_t sink = 0;
  for (uint32_t i = 0; i < kPages; ++i) sink = uint8_t(sink + save[i * kPage]);
  slow = 99;
  Check("range: read through this view: true", RangeCommitted(ptr, 0, kPages << 12, &slow));
  CheckEq("range: read: no slow query (wrong: VirtualQuery as before)", slow, 0u);
  slow = 99;
  Check("range: the first page not committed, alone: false", !RangeCommitted(ptr, kPages << 12, 4096, &slow));
  CheckEq("range: that page asked of VirtualQuery", slow, 1u);
  // Page 40 of the read pages closed: the working set no longer answers for it, so VirtualQuery says no.
  DWORD old = 0;
  Check("fixture: page 40 made no access", VirtualProtect(save + 40 * kPage, kPage, PAGE_NOACCESS, &old));
  Check("range: a page closed after it was read: false", !RangeCommitted(ptr, 0, kPages << 12));
  Check("range: the pages before it: true", RangeCommitted(ptr, 0, 40 << 12));
  Check("range: the pages after it: true", RangeCommitted(ptr, 41 << 12, (kPages - 41) << 12));
}

void TestReadOnlySum() {
  Group("ReadOnlyPages sums (T16 fix 2 B2: the wrapper's per-run count rests on it)");
  uint8_t* const x = static_cast<uint8_t*>(VirtualAlloc(nullptr, 6 * kPage, MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE));
  DWORD old = 0;
  const bool made = x != nullptr && VirtualProtect(x + 2 * kPage, 3 * kPage, PAGE_READONLY, &old);
  Check("fixture: six pages [0-1] RW, [2-4] READONLY, [5] RW", made);
  if (made) {
    for (size_t a = 0; a < 6; ++a) {
      for (size_t n = 1; n <= 6 - a; ++n) {
        uint32_t sum = 0;
        for (size_t i = 0; i < n; ++i) sum += ReadOnlyPages(x + (a + i) * kPage, 1);
        CheckEq("ro-sum6 a=" + std::to_string(a) + " n=" + std::to_string(n) + " equals the per-page sum " +
                    std::to_string(sum),
                ReadOnlyPages(x + a * kPage, n), sum);
      }
    }
    CheckEq("ro-sum6: the per-page sum over [2-4] is 3 (the fixture holds a 3-page read-only span)",
            ReadOnlyPages(x + 2 * kPage, 1) + ReadOnlyPages(x + 3 * kPage, 1) + ReadOnlyPages(x + 4 * kPage, 1), 3u);
    // The sums above compare the function with itself at n = 1; this pins the per-page side from the layout (the
    // mutant no_end_clamp moves both sides at a=3 n=1, 2 = 2, and is red here: 0 0 3 2 1 0).
    std::string per_page;
    for (size_t a = 0; a < 6; ++a) per_page += char('0' + ReadOnlyPages(x + a * kPage, 1));
    CheckEq("ro-sum6: per page 0 0 1 1 1 0 (mutant no_end_clamp)", per_page, std::string("001110"));
  }
  size_t bad = 0;
  for (uint32_t a = 0; a < 16; ++a) {
    for (uint32_t n = 1; n <= 16 - a; ++n) {
      uint32_t sum = 0;
      for (uint32_t i = 0; i < n; ++i) sum += ReadOnlyPages(Page(a + i), 1);
      if (ReadOnlyPages(Page(a), n) != sum) ++bad;
    }
  }
  CheckEq("ro-sum16: every (a, n) over the 16-page fixture equals the per-page sum (not the guard)", bad, size_t(0));
  Check("fixture: page 8 still guarded after the sums", Guarded8());
}

// The oracle: T16 fix 1's per-page loop (rb_judge_glue.cpp InvalidateGpuCounted at 2b3b4a8), copied, the queries
// replaced by the view offsets they were made at.
uint32_t OracleRuns(uint32_t address, uint32_t length, uint32_t off, std::vector<uint64_t> views[3]) {
  constexpr uint64_t kA0 = 0xA0000000u, kC0 = 0xC0000000u, kE0 = 0xE0000000u, kP = 0x1000u;
  uint32_t checked = 0;
  if (address >= kA0 && address < kC0 && length != 0) {
    const uint64_t last = std::min<uint64_t>(uint64_t(address) + length, kC0);
    for (uint64_t a = address & ~(kP - 1); a < last; a += kP) {
      const uint64_t pa = a - kA0;
      ++checked;
      views[0].push_back(kA0 + pa);
      views[1].push_back(kC0 + pa);
      if (pa >= kP) views[2].push_back(kE0 + pa - kP + off);
    }
  }
  return checked;
}

void TestGuestViewRuns() {
  Group("GuestViewRuns (T16 fix 2 X6, M1) against fix 1's per-page loop");
  const uint32_t addrs[] = {0xA0000000u, 0xA0001000u, 0xA0001234u, 0xBFFFF000u, 0xBFFFFFFFu, 0x9FFFF000u, 0xC0000000u};
  const uint32_t lens[] = {0u, 1u, 0x1000u, 0x1001u, 0x3000u, 0x10000000u, 0xFFFFFFFFu};
  const uint32_t offs[] = {0u, 0x1000u};
  const char* const names[3] = {"A0", "C0", "E0"};
  char tag[96];
  for (uint32_t a : addrs) {
    for (uint32_t l : lens) {
      for (uint32_t off : offs) {
        std::snprintf(tag, sizeof tag, "gvr 0x%08X+0x%X off 0x%X", a, l, off);
        std::vector<uint64_t> want[3];
        const uint32_t want_checked = OracleRuns(a, l, off, want);
        ViewRun out[3] = {{1, 1}, {1, 1}, {1, 1}};
        const uint32_t checked = GuestViewRuns(a, l, off, out);
        CheckEq(std::string(tag) + ": checked " + std::to_string(want_checked), checked, want_checked);
        for (int v = 0; v < 3; ++v) {
          std::vector<uint64_t> got;  // increasing, no repeats: equal as lists = equal as sets (the oracle's too)
          for (uint32_t i = 0; i < out[v].pages; ++i) got.push_back(out[v].offset + uint64_t(i) * 0x1000u);
          Check(std::string(tag) + ": " + names[v] + " pages " + std::to_string(want[v].size()), got == want[v]);
        }
      }
    }
  }
  ViewRun out[3];
  CheckEq("gvr: 0xA0000000 + 0x10000000 -> 65536 pages (mutant break)", GuestViewRuns(0xA0000000u, 0x10000000u, 0, out),
          65536u);
  CheckEq("gvr: E0 from pa = 0x1000 on: 65535 pages at 0xE0000000", out[2].pages, 65535u);
  CheckEq("gvr: E0's offset at pa = 0x1000 with off 0 is 0xE0000000", out[2].offset, uint64_t(0xE0000000u));
}

// The test's own handler around GuardedCopy over the guard page: 1 = the guard violation reached it (right), 2 =
// GuardedCopy returned true, 3 = it returned false (it caught the guard violation: "catch every exception").
int GuardCopyOuter(uint8_t* dst) {
  __try {
    return GuardedCopy(dst, Page(8), 16) ? 2 : 3;
  } __except (GetExceptionCode() == STATUS_GUARD_PAGE_VIOLATION ? EXCEPTION_EXECUTE_HANDLER
                                                                 : EXCEPTION_CONTINUE_SEARCH) {
    return 1;
  }
}

void TestGuardedCopy() {
  Group("GuardedCopy (Z34; the exe's chain is read, not run here)");
  uint8_t buf[2 * kPage] = {};
  Check("copy: page 0 -> true", GuardedCopy(buf, Page(0), kPage));
  Check("copy: page 0 bytes equal", std::memcmp(buf, Page(0), kPage) == 0);
  Check("copy: page 4 (reserved) -> false (GUARD-on-stub, mutant never_catch)", !GuardedCopy(buf, Page(4), kPage));
  Check("copy: page 7 (NOACCESS) -> false", !GuardedCopy(buf, Page(7), kPage));
  Check("copy: from page 3 into 4 -> false", !GuardedCopy(buf, Page(3) + kPage - 8, 16));
  Check("copy: page 0 again -> true (the walk goes on after a fault)", GuardedCopy(buf, Page(0), 64));
  Check("fixture: page 8 still guarded before the guard row", Guarded8());
  CheckEq("copy: page 8 (GUARD): STATUS_GUARD_PAGE_VIOLATION reaches the caller's handler (wrong: catch every "
          "exception; mutant catch_all)",
          GuardCopyOuter(buf), 1);
}

void TestSwitches() {
  Group("ParseJudgeSwitches (Z31)");
  const std::string s40(40, 'x'), s32(32, 'x');
  {
    const JudgeSwitches s = ParseJudgeSwitches(nullptr, "a", "1");
    Check("switch: judge null -> off (GUARD-on-stub)", !s.on);
    Check("switch: judge null -> no off line, no refusal (control and noload ignored)", s.off_line.empty() && s.refused.empty());
  }
  {
    const JudgeSwitches s = ParseJudgeSwitches("0", "zz", "2");
    Check("switch: judge 0 -> off (wrong: any value on)", !s.on);
    Check("switch: judge 0 -> no line; bad control and noload ignored when off", s.off_line.empty() && s.refused.empty());
  }
  {
    const JudgeSwitches s = ParseJudgeSwitches("1", nullptr, nullptr);
    Check("switch: judge 1 -> on", s.on);
    Check("switch: judge 1 -> control 0, noload false, no lines",
          s.config.control == 0 && !s.config.noload && s.off_line.empty() && s.refused.empty());
  }
  {
    const JudgeSwitches s = ParseJudgeSwitches("yes", "A", "2");
    Check("switch: judge yes -> off (wrong: yes read as on; mutant yes_on)", !s.on);
    CheckEq("switch: judge yes -> the off line", s.off_line, std::string("[rb] judge off (DOA4_RB_JUDGE=yes)"));
    Check("switch: judge yes -> control and noload not read", s.refused.empty());
  }
  {
    const JudgeSwitches s = ParseJudgeSwitches(s40.c_str(), nullptr, nullptr);
    CheckEq("switch: the off line's value cut at 32", s.off_line, "[rb] judge off (DOA4_RB_JUDGE=" + s32 + ")");
  }
  for (char ch = 'a'; ch <= 'f'; ++ch) {
    const char v[2] = {ch, 0};
    const JudgeSwitches s = ParseJudgeSwitches("1", v, nullptr);
    Check(std::string("switch: control ") + ch + " accepted", s.on && s.config.control == ch && s.refused.empty());
  }
  {
    const JudgeSwitches s = ParseJudgeSwitches("1", "", nullptr);
    Check("switch: control empty -> 0, no refusal", s.config.control == 0 && s.refused.empty());
  }
  CheckEq("switch: control ab refused", ParseJudgeSwitches("1", "ab", nullptr).refused, std::string("control ab"));
  CheckEq("switch: control A refused (mutant upper_accepted)", ParseJudgeSwitches("1", "A", nullptr).refused,
          std::string("control A"));
  CheckEq("switch: control g refused", ParseJudgeSwitches("1", "g", nullptr).refused, std::string("control g"));
  CheckEq("switch: control value cut at 32", ParseJudgeSwitches("1", s40.c_str(), nullptr).refused, "control " + s32);
  Check("switch: noload 1 -> true", ParseJudgeSwitches("1", nullptr, "1").config.noload);
  {
    const JudgeSwitches s = ParseJudgeSwitches("1", nullptr, "0");
    Check("switch: noload 0 -> false, no refusal", !s.config.noload && s.refused.empty());
  }
  {
    const JudgeSwitches s = ParseJudgeSwitches("1", nullptr, "2");
    CheckEq("switch: noload 2 refused (mutant noload_any_on)", s.refused, std::string("noload 2"));
    Check("switch: noload 2 not read as on", !s.config.noload);
  }
  CheckEq("switch: noload value cut at 32", ParseJudgeSwitches("1", nullptr, s40.c_str()).refused, "noload " + s32);
  {
    const JudgeSwitches s = ParseJudgeSwitches("1", "b", "1");
    Check("switch: control b and noload together", s.config.control == 'b' && s.config.noload && s.refused.empty());
  }
}

}  // namespace

int main() {
  {
    SYSTEM_INFO si{};
    GetSystemInfo(&si);
    g_fail = static_cast<uint8_t*>(si.lpMaximumApplicationAddress) + 0x10000;
  }
  if (!BuildFixture()) {
    std::printf("FAIL fixture: VirtualAlloc / VirtualProtect\nFAILED: 1 checks, 1 failures\n");
    return 1;
  }
  TestSwitches();
  TestPageCommitted();
  TestCommitRun();
  TestReadOnly();
  TestCommittedKeys();  // T16 fix 2: before TestGuardedCopy (page 8 must still be its own region, M5)
  TestRangeCommitted();
  TestReadOnlySum();
  TestGuestViewRuns();
  TestGuardedCopy();  // last: its guard row clears page 8's guard bit
  if (g_failures == 0) {
    std::printf("PASSED: %d checks, 0 failures\n", g_checks);
    return 0;
  }
  std::printf("FAILED: %d checks, %d failures\n", g_checks, g_failures);
  return 1;
}
