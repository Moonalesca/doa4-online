// Host test of src/rollback/rb_judge.cpp, the rollback exe's pure load judge (plan T16, T16 rulings Z2, Z12, Z17 and
// the S5 check's b1-b9; ledger R281-R283): PageHash against an XXH3 oracle and MaskedCopy's bit order, the sampling
// Schedule, Judge's verdict rows and why tokens, ClassifyPage's allowance, and the exact text of the point and totals
// lines (tools/rb_judge_report.py's fixtures are made from these strings). Run by run_rb_judge_test.bat; the last line
// is "PASSED: N checks, 0 failures" or "FAILED: N checks, M failures".
#include "../../src/rollback/rb_judge.h"

#ifndef XXH_INLINE_ALL
#define XXH_INLINE_ALL
#endif
#include <xxhash.h>

#include <cstdint>
#include <cstdio>
#include <string>
#include <vector>

using namespace doa4::rb::judge;

namespace {

int g_checks = 0;
int g_failures = 0;

void Check(bool ok, const std::string& what) {
  ++g_checks;
  if (!ok) {
    ++g_failures;
    std::printf("FAIL %s\n", what.c_str());
    std::fflush(stdout);
  }
}

constexpr size_t kPage = 4096;

void FillPattern(uint8_t* p, uint32_t seed) {
  uint32_t x = seed;
  for (size_t i = 0; i < kPage; i++) {
    x = x * 1664525u + 1013904223u;
    p[i] = static_cast<uint8_t>((x >> 24) | 1);  // never 0: a masked-out byte always differs from its zeroed form
  }
}

void CopyPage(uint8_t* to, const uint8_t* from) {
  for (size_t i = 0; i < kPage; i++) to[i] = from[i];
}

bool Covered(const uint8_t* mask, size_t i) { return ((mask[i >> 3] >> (i & 7)) & 1) != 0; }

// ---- PageHash ----------------------------------------------------------------------------------------------------
void TestPageHash() {
  static uint8_t page[kPage], other[kPage], zeroed[kPage];
  uint8_t mask[512], ones[512];
  FillPattern(page, 7);
  for (size_t j = 0; j < 512; j++) {
    mask[j] = static_cast<uint8_t>(0x5A ^ (j * 37));
    ones[j] = 0xFF;
  }
  mask[0] = 0x5A;  // bit 0 clear: page byte 0 masked out; bit 1 set: page byte 1 in
  const uint64_t h = PageHash(page, mask);

  // the oracle: XXH3_64bits (seed 0) over the page with every masked-out byte zeroed, MaskedCopy's bit order
  for (size_t i = 0; i < kPage; i++) zeroed[i] = Covered(mask, i) ? page[i] : 0;
  const uint64_t oracle = XXH3_64bits(zeroed, kPage);
  Check(h == oracle, "PageHash: equals XXH3_64bits of the page with its masked-out bytes zeroed");
  Check(PageHash(page, nullptr) == XXH3_64bits(page, kPage), "PageHash: mask null equals XXH3_64bits of the page");
  Check(XXH3_64bits(page, kPage) == XXH3_64bits_withSeed(page, kPage, 0), "oracle: XXH3_64bits is seed 0");

  CopyPage(other, page);
  other[0] ^= 0x80;  // masked out
  Check(PageHash(other, mask) == h, "PageHash: a masked-out byte changed leaves the hash");
  CopyPage(other, page);
  other[1] ^= 0x80;  // masked in
  Check(PageHash(other, mask) != h, "PageHash: a mask byte changed moves the hash");
  Check(PageHash(page, ones) == PageHash(page, nullptr), "PageHash: an all-ones mask equals mask null");
  Check(PageHash(page, mask) != PageHash(page, nullptr), "PageHash: the masked form differs from the whole form");

  // bit order: mask byte 0 = 0x01 alone covers page byte 0 (bit (i & 7) of mask[i >> 3]); the reversed order would
  // cover page byte 7 instead
  uint8_t one[512] = {};
  one[0] = 0x01;
  static uint8_t blank[kPage] = {}, b0[kPage] = {}, b7[kPage] = {};
  b0[0] = 0xFF;
  b7[7] = 0xFF;
  const uint64_t hb = PageHash(blank, one);
  Check(PageHash(b0, one) != hb, "PageHash bit order: bit 0 of mask byte 0 covers page byte 0");
  Check(PageHash(b7, one) == hb, "PageHash bit order: bit 0 of mask byte 0 does not cover page byte 7");
  Check(hb == XXH3_64bits(blank, kPage), "PageHash: an all-zero page under any mask hashes as the zero page");
}

// ---- Schedule ----------------------------------------------------------------------------------------------------
std::string ActName(Act a) { return a == Act::kSample ? "S" : a == Act::kLoad ? "L" : "-"; }

// Drives b = from .. to; appends "<S|L>@b:i,k" for every act and "R:i,k" for every round-ended point taken after a cut.
void Drive(Schedule& s, uint64_t from, uint64_t to, std::string& log) {
  for (uint64_t b = from; b <= to; b++) {
    uint32_t i = 999, k = 999;
    const Act a = s.OnCut(b, &i, &k);
    if (a != Act::kNone) log += ActName(a) + "@" + std::to_string(b) + ":" + std::to_string(i) + "," + std::to_string(k) + " ";
    uint32_t ri = 999, rk = 999;
    while (s.TakeRoundEnded(&ri, &rk)) log += "R:" + std::to_string(ri) + "," + std::to_string(rk) + " ";
  }
}

void TestSchedule() {
  {
    Schedule s;
    std::string log;
    Drive(s, 1, 60, log);
    Check(log == "S@16:0,1 L@17:0,1 S@32:1,2 L@34:1,2 S@48:2,3 L@51:2,3 ",
          "Schedule: points at b 16, 32, 48, loads at b_F + k, k 1 2 3: " + log);
  }
  {
    Schedule s;
    std::string log;
    Drive(s, 1, 160, log);
    std::string ks;
    for (size_t p = log.find("S@"); p != std::string::npos; p = log.find("S@", p + 1)) {
      const size_t comma = log.find(',', p);
      ks += log.substr(comma + 1, log.find(' ', comma) - comma - 1) + " ";
    }
    Check(ks == "1 2 3 4 5 6 7 8 1 2 ", "Schedule: k cycles 1..8 then 1: " + ks);
  }
  {
    Schedule s;
    uint32_t i = 999, k = 999;
    const Act a = s.OnCut(0, &i, &k);
    Check(a == Act::kNone, "Schedule: b = 0 is never a point (GUARD against the stub)");
    std::string log;
    Drive(s, 1, 15, log);
    Check(log.empty(), "Schedule: no act before b = 16: " + log);
  }
  {
    // a new fight (b goes back) while a point waits: round-ended once; the new fight's first point is its b = 16,
    // with i = 1 and k = 2 (k from i, carried across fights; never from b)
    Schedule s;
    std::string log;
    Drive(s, 1, 16, log);
    Drive(s, 1, 20, log);
    Check(log == "S@16:0,1 R:0,1 S@16:1,2 L@18:1,2 ", "Schedule: a fight change while a point waits: " + log);
    uint32_t i = 0, k = 0;
    Check(!s.TakeRoundEnded(&i, &k), "Schedule: the round-ended point is given once");
  }
  {
    // a fight change with no point waiting ends nothing, and the next point is at the new fight's b = 16
    Schedule s;
    std::string log;
    Drive(s, 1, 20, log);
    Drive(s, 1, 16, log);
    Check(log == "S@16:0,1 L@17:0,1 S@16:1,2 ", "Schedule: a fight change between points: " + log);
  }
  {
    Schedule s;
    std::string log;
    Drive(s, 1, 16, log);
    s.Finish();
    uint32_t i = 999, k = 999;
    const bool first = s.TakeRoundEnded(&i, &k);
    Check(first && i == 0 && k == 1, "Schedule: Finish with a waiting point makes it round-ended");
    Check(!s.TakeRoundEnded(&i, &k), "Schedule: Finish's round-ended point is given once");
  }
  {
    Schedule s;
    std::string log;
    Drive(s, 1, 20, log);
    s.Finish();
    uint32_t i = 0, k = 0;
    Check(!s.TakeRoundEnded(&i, &k), "Schedule: Finish with no waiting point ends nothing");
  }
  {
    // Drop: the waiting point's load never comes, and the next point takes the next index
    Schedule s;
    std::string log;
    Drive(s, 1, 16, log);
    s.Drop();
    Drive(s, 17, 40, log);
    Check(log == "S@16:0,1 S@32:1,2 L@34:1,2 ", "Schedule: Drop gives up the waiting point: " + log);
  }
  {
    // a cut past b_F + k without b going back (ruled round-ended)
    Schedule s;
    std::string log;
    Drive(s, 1, 16, log);
    Drive(s, 20, 33, log);
    Check(log == "S@16:0,1 R:0,1 S@32:1,2 ", "Schedule: a cut past b_F + k ends the point round-ended: " + log);
  }
  {
    Schedule s(4, 3);  // the parameters are used: points every 4, k = 1 + (i mod 3)
    std::string log;
    Drive(s, 1, 17, log);
    Check(log == "S@4:0,1 L@5:0,1 S@8:1,2 L@10:1,2 S@12:2,3 L@15:2,3 S@16:3,1 L@17:3,1 ",
          "Schedule(4, 3): every and kmax used: " + log);
  }
}

// ---- Skip names --------------------------------------------------------------------------------------------------
const char* const kNames[kSkipCount] = {"none", "fiber_event", "round_ended", "window_changed", "gpu_busy",
                                        "not_loadable", "sites_differ", "fiber_running", "no_memory", "protect",
                                        "list_unannounced"};

void TestSkips() {
  for (size_t s = 0; s < kSkipCount; s++) {
    const Skip sk = static_cast<Skip>(s);
    const std::string name = SkipName(sk);
    Check(name == kNames[s], "SkipName(" + std::to_string(s) + ") == " + kNames[s] + ": got " + name);
    const bool allowed = Allowed(sk);
    Check(allowed == (s <= 4), "Allowed(" + std::string(kNames[s]) + ") == " + (s <= 4 ? "true" : "false"));
  }
}

// ---- Judge -------------------------------------------------------------------------------------------------------
PointResult Executed(uint32_t i, uint32_t kmax = 8) {
  PointResult p{};
  p.index = i;
  p.n_f = 100 + i;
  p.b_f = 16 * (i + 1);
  p.np_f = 50 + i;
  p.k = 1 + (i % kmax);
  p.skip = Skip::kNone;
  p.present_differ = 3;
  p.us = 1000;
  return p;
}

std::vector<PointResult> AllExecuted(uint32_t n) {
  std::vector<PointResult> v;
  for (uint32_t i = 0; i < n; i++) v.push_back(Executed(i));
  return v;
}

void ExpectVerdict(const std::vector<PointResult>& v, uint32_t nlo, const std::string& want_why, const std::string& row) {
  const Verdict got = Judge(v, nlo);
  const bool want_pass = want_why == "-";
  const std::string msg = "Judge " + row + ": want " + (want_pass ? "PASS" : "FAIL") + " why=" + want_why + ", got " +
                          (got.pass ? "PASS" : "FAIL") + " why=" + got.why;
  Check(got.pass == want_pass && got.why == want_why, msg);
}

void TestJudge() {
  ExpectVerdict(AllExecuted(200), 0, "-", "200 points all executed (GUARD against the stub)");
  {
    auto v = AllExecuted(200);
    v[0].skip = Skip::kSitesDiffer;
    ExpectVerdict(v, 0, "sites_differ", "1 of 200 skipped kSitesDiffer (99.5 % executed)");
  }
  {
    // 10 %: 1000 points, 125 a k, the first 100 skipped with the four allowed reasons in turn: 10 * 900 == 9 * 1000
    // (integer form, no rounding: fail only if 10 * executed < 9 * points); each k keeps 112 or more executed
    auto v = AllExecuted(1000);
    const Skip allowed[4] = {Skip::kFiberEvent, Skip::kRoundEnded, Skip::kWindowChanged, Skip::kGpuBusy};
    for (uint32_t i = 0; i < 100; i++) v[i].skip = allowed[i % 4];
    ExpectVerdict(v, 0, "-", "900 of 1000 executed, 100 allowed skips (exactly 90 %; GUARD against the stub)");
    v[100].skip = Skip::kGpuBusy;
    ExpectVerdict(v, 0, "executed_below_90", "899 of 1000 executed, 101 allowed skips (10.1 %)");
  }
  {
    // the same boundary with round-ended skips only (round-ended points are never executed)
    auto v = AllExecuted(1000);
    for (uint32_t i = 0; i <= 100; i++) v[i].skip = Skip::kRoundEnded;
    ExpectVerdict(v, 0, "executed_below_90", "899 of 1000 executed, 101 round-ended");
  }
  {
    // per k over EXECUTED points: k = 3 has 25 points; 5 skipped leaves 20 (passes), 6 skipped leaves 19 (fails)
    auto v = AllExecuted(200);
    int n = 0;
    for (auto& p : v) {
      if (p.k == 3 && n < 5) {
        p.skip = Skip::kWindowChanged;
        n++;
      }
    }
    ExpectVerdict(v, 0, "-", "k 3 with 20 executed of 25 (GUARD against the stub)");
    for (auto& p : v) {
      if (p.k == 3 && p.skip == Skip::kNone) {
        p.skip = Skip::kFiberEvent;
        break;
      }
    }
    ExpectVerdict(v, 0, "k3_below_20", "k 3 with 19 executed of 25 (its total stays 25)");
  }
  {
    auto v = AllExecuted(200);
    int n1 = 0, n8 = 0;
    for (auto& p : v) {
      if (p.k == 1 && n1 < 6) {
        p.skip = Skip::kGpuBusy;
        n1++;
      }
      if (p.k == 8 && n8 < 6) {
        p.skip = Skip::kGpuBusy;
        n8++;
      }
    }
    ExpectVerdict(v, 0, "k1_below_20+k8_below_20", "k 1 and k 8 with 19 executed (the first and last k)");
  }
  ExpectVerdict({}, 0, "k1_below_20+k2_below_20+k3_below_20+k4_below_20+k5_below_20+k6_below_20+k7_below_20+k8_below_20",
                "no points");
  {
    const char* fail_names[] = {"not_loadable", "sites_differ", "fiber_running", "no_memory", "protect",
                                "list_unannounced"};
    for (uint32_t s = 5; s < kSkipCount; s++) {
      auto v = AllExecuted(200);
      v[7].skip = static_cast<Skip>(s);
      ExpectVerdict(v, 0, fail_names[s - 5], std::string("one point skipped ") + fail_names[s - 5]);
    }
    const char* allowed_names[] = {"fiber_event", "round_ended", "window_changed", "gpu_busy"};
    for (uint32_t s = 1; s <= 4; s++) {
      auto v = AllExecuted(200);
      v[7].skip = static_cast<Skip>(s);
      ExpectVerdict(v, 0, "-", std::string("one point skipped ") + allowed_names[s - 1] + " (allowed; GUARD)");
    }
  }
  {
    struct Field { const char* name; uint32_t PointResult::*m; };
    const Field failing[] = {{"still_differ", &PointResult::still_differ},       {"stacks_bad", &PointResult::stacks_bad},
                             {"block_bad", &PointResult::block_bad},             {"outside_changed", &PointResult::outside_changed},
                             {"putback_bad", &PointResult::putback_bad},         {"commit_changed", &PointResult::commit_changed},
                             {"outside_fault", &PointResult::outside_fault}};
    for (const auto& f : failing) {
      auto v = AllExecuted(200);
      v[11].*(f.m) = 1;
      ExpectVerdict(v, 0, f.name, std::string(f.name) + " = 1 at one point");
    }
    const Field free[] = {{"free_running", &PointResult::free_running},
                          {"listed_uncommitted", &PointResult::listed_uncommitted},
                          {"det", &PointResult::det},
                          {"us", &PointResult::us}};
    for (const auto& f : free) {
      auto v = AllExecuted(200);
      for (auto& p : v) p.*(f.m) = 4000000000u;
      ExpectVerdict(v, 0, "-", std::string(f.name) + " large at every point (never fails; GUARD)");
    }
  }
  ExpectVerdict(AllExecuted(200), 1, "not_loadable_other", "not_loadable_other = 1");
  {
    // tested nothing: fail if 20 * zero_pd > executed; 10 of 200 (5 %) passes, 11 fails
    auto v = AllExecuted(200);
    for (uint32_t i = 0; i < 10; i++) v[i * 3].present_differ = 0;
    ExpectVerdict(v, 0, "-", "10 of 200 executed with present_differ 0 (5 %; GUARD)");
    v[100].present_differ = 0;
    ExpectVerdict(v, 0, "tested_nothing", "11 of 200 executed with present_differ 0");
    // a skipped point's present_differ 0 does not count: 201 points, 200 executed, 10 of them with 0
    auto w = AllExecuted(201);
    for (uint32_t i = 0; i < 10; i++) w[i * 3].present_differ = 0;
    w[101].present_differ = 0;
    w[101].skip = Skip::kRoundEnded;
    ExpectVerdict(w, 0, "-", "10 executed + 1 skipped with present_differ 0");
  }
  {
    // the why order (b6): every token kind at once
    auto v = AllExecuted(200);
    for (auto& p : v) {
      if (p.k == 1) p.skip = Skip::kNotLoadable;  // 25 points: executed 175, k 1 has 0
    }
    v[1].skip = Skip::kProtect;      // k 2
    v[2].skip = Skip::kSitesDiffer;  // k 3
    v[3].still_differ = 2;
    v[4].outside_fault = 1;
    v[5].commit_changed = 3;
    for (uint32_t i = 0; i < 10; i++) v[9 + i].present_differ = 0;  // 9..18; 16 is a k 1 point (skipped): reset
    v[16].present_differ = 3;
    v[19].present_differ = 0;  // 10 executed with 0 of 173 executed: 20 * 10 > 173
    ExpectVerdict(v, 2, "executed_below_90+k1_below_20+not_loadable+sites_differ+protect+still_differ+commit_changed+outside_fault+not_loadable_other+tested_nothing",
                  "every token, in order");
  }
}

// ---- ClassifyPage ------------------------------------------------------------------------------------------------
void TestClassify() {
  static uint8_t before[kPage], after[kPage];
  const uint32_t page = 0x831A7000;  // holds the vblank count 0x831A7AC0 (4 bytes)
  const Range vblank{0x831A7AC0, 4};
  FillPattern(before, 99);
  auto reset = [&] { CopyPage(after, before); };
  auto cls = [&](const uint8_t* mask, const Range* r, size_t n) { return ClassifyPage(page, before, after, mask, r, n); };

  reset();
  Check(cls(nullptr, &vblank, 1) == Change::kSame, "ClassifyPage: no change -> kSame (GUARD)");
  Check(cls(nullptr, nullptr, 0) == Change::kSame, "ClassifyPage: no change, no ranges -> kSame (GUARD)");
  after[0xAC1] ^= 1;
  after[0xAC3] ^= 1;
  Check(cls(nullptr, &vblank, 1) == Change::kFreeRunning, "ClassifyPage: changes only inside the range -> kFreeRunning");
  Check(cls(nullptr, nullptr, 0) == Change::kChanged, "ClassifyPage: the same change with no range -> kChanged");
  after[0x100] ^= 1;
  Check(cls(nullptr, &vblank, 1) == Change::kChanged, "ClassifyPage: one byte outside beside changes inside -> kChanged");
  reset();
  after[0xAC4] ^= 1;  // address + bytes, just past the range
  Check(cls(nullptr, &vblank, 1) == Change::kChanged, "ClassifyPage: the byte at address + bytes -> kChanged");
  reset();
  after[0xABF] ^= 1;  // address - 1
  Check(cls(nullptr, &vblank, 1) == Change::kChanged, "ClassifyPage: the byte at address - 1 -> kChanged");
  reset();
  after[0xAC0] ^= 1;
  Check(cls(nullptr, &vblank, 1) == Change::kFreeRunning, "ClassifyPage: the range's first byte -> kFreeRunning");

  // the compare mask: only bytes whose bit is 1 are compared (MaskedCopy's order)
  uint8_t mask[512];
  for (auto& m : mask) m = 0xFF;
  mask[0x100 >> 3] = 0xFE;  // page byte 0x100 out
  reset();
  after[0x100] ^= 1;
  Check(cls(mask, nullptr, 0) == Change::kSame, "ClassifyPage: a change in a byte the compare mask excludes -> kSame");
  after[0x101] ^= 1;
  Check(cls(mask, nullptr, 0) == Change::kChanged, "ClassifyPage: a change in a compared byte beside it -> kChanged");
  uint8_t one[512] = {};
  one[0x100 >> 3] = 0x01;  // compares page byte 0x100 only; the reversed order would compare 0x107
  reset();
  after[0x107] ^= 1;
  Check(cls(one, nullptr, 0) == Change::kSame, "ClassifyPage bit order: bit 0 of mask byte 0x20 does not cover 0x107");
  after[0x100] ^= 1;
  Check(cls(one, nullptr, 0) == Change::kChanged, "ClassifyPage bit order: bit 0 of mask byte 0x20 covers 0x100");

  // a range crossing the page's start (2 bytes before it) and its end
  const Range cross_start{page - 2, 4};  // covers page bytes 0 and 1
  reset();
  after[0] ^= 1;
  after[1] ^= 1;
  Check(cls(nullptr, &cross_start, 1) == Change::kFreeRunning, "ClassifyPage: a range from 2 bytes before the page");
  after[2] ^= 1;
  Check(cls(nullptr, &cross_start, 1) == Change::kChanged, "ClassifyPage: byte 2 past a range from 2 bytes before");
  const Range cross_end{page + 4094, 4};
  reset();
  after[4095] ^= 1;
  Check(cls(nullptr, &cross_end, 1) == Change::kFreeRunning, "ClassifyPage: a range running past the page's end");
  {
    // the top of the address space: address + bytes does not fit 32 bits
    static uint8_t b2[kPage], a2[kPage];
    FillPattern(b2, 5);
    CopyPage(a2, b2);
    a2[4095] ^= 1;
    const Range top{0xFFFFFFFE, 4};
    Check(ClassifyPage(0xFFFFF000, b2, a2, nullptr, &top, 1) == Change::kFreeRunning,
          "ClassifyPage: a range whose end passes 2^32 still covers its bytes");
    a2[0] ^= 1;
    Check(ClassifyPage(0xFFFFF000, b2, a2, nullptr, &top, 1) == Change::kChanged,
          "ClassifyPage: ... and does not wrap round to the page's start");
  }
  // two allowed ranges on one page
  const Range two[2] = {{page + 0x200, 8}, vblank};
  reset();
  after[0x204] ^= 1;
  after[0xAC2] ^= 1;
  Check(cls(nullptr, two, 2) == Change::kFreeRunning, "ClassifyPage: changes in two ranges on one page");
  after[0x208] ^= 1;
  Check(cls(nullptr, two, 2) == Change::kChanged, "ClassifyPage: one byte past the first of two ranges");
}

// ---- T17b (ledger R330, R332, R333): the D3D vblank record and the host-only threads' guest stacks, each its own
// class. Precedence for a page holding more than one: host stack > the record > free-running; one changed byte in none
// of them = kChanged. Wrong versions each row separates: the class folded into kFreeRunning, the high bound inclusive,
// the record's 16 bytes cut to 4, the precedence reversed, the stack list ignored.
void TestT17bClassify() {
  static uint8_t before[kPage], after[kPage];
  const uint32_t page = 0x700EF000;  // jp2a's changed stack page (thread 4's [0x700D0000, 0x700F0000), R328)
  FillPattern(before, 41);
  auto reset = [&] { CopyPage(after, before); };
  const Range fr{page + 0x010, 4};               // a free-running word on the page
  const Range stack_whole{0x700D0000, 0x20000};  // covers the whole page
  const Range stack_part{page + 0x800, 0x100};   // [page + 0x800, page + 0x900)
  const Range record{page + 0x4F0, 16};          // [page + 0x4F0, page + 0x500)
  auto cls = [&](const Range* rec, size_t nrec, const Range* st, size_t nst) {
    return ClassifyPage(page, before, after, nullptr, &fr, 1, rec, nrec, st, nst);
  };
  reset();
  Check(cls(&record, 1, &stack_whole, 1) == Change::kSame, "T17b: no change with a record and a stack -> kSame (GUARD)");
  after[0xF23] ^= 1;  // jp2a's byte 0x700EFF23
  Check(cls(nullptr, 0, &stack_whole, 1) == Change::kHostStack, "T17b: a byte only in a host stack -> kHostStack");
  Check(cls(nullptr, 0, nullptr, 0) == Change::kChanged, "T17b: the same byte with no stack list -> kChanged");
  after[0x011] ^= 1;
  Check(cls(nullptr, 0, &stack_part, 1) == Change::kChanged,
        "T17b: a free-running byte and a byte outside the stack range -> kChanged");
  reset();
  after[0x810] ^= 1;
  after[0x011] ^= 1;
  Check(cls(nullptr, 0, &stack_part, 1) == Change::kHostStack, "T17b: stack + free-running bytes -> kHostStack");
  after[0x100] ^= 1;
  Check(cls(nullptr, 0, &stack_part, 1) == Change::kChanged, "T17b: stack + one byte outside both -> kChanged");
  reset();
  after[0x011] ^= 1;
  Check(cls(&record, 1, &stack_part, 1) == Change::kFreeRunning,
        "T17b: free-running only, with a record and a stack list -> kFreeRunning");
  reset();
  after[0x900] ^= 1;  // stack_part's high bound, excluded
  Check(cls(nullptr, 0, &stack_part, 1) == Change::kChanged, "T17b: the byte at the stack's high bound -> kChanged");
  reset();
  after[0x7FF] ^= 1;  // one below its low bound
  Check(cls(nullptr, 0, &stack_part, 1) == Change::kChanged, "T17b: the byte at the stack's low - 1 -> kChanged");
  reset();
  after[0x8FF] ^= 1;
  Check(cls(nullptr, 0, &stack_part, 1) == Change::kHostStack, "T17b: the stack's last byte (high - 1) -> kHostStack");
  after[0x800] ^= 1;
  Check(cls(nullptr, 0, &stack_part, 1) == Change::kHostStack, "T17b: the stack's first byte (low) -> kHostStack");
  // the record (device + 15600, 16 bytes)
  reset();
  after[0x4FF] ^= 1;  // record + 15 (device + 15615)
  Check(cls(&record, 1, nullptr, 0) == Change::kVblankRecord, "T17b: the record's last byte -> kVblankRecord");
  Check(cls(nullptr, 0, nullptr, 0) == Change::kChanged, "T17b: the same byte with no record -> kChanged");
  after[0x4F0] ^= 1;
  Check(cls(&record, 1, nullptr, 0) == Change::kVblankRecord, "T17b: the record's first and last bytes -> kVblankRecord");
  reset();
  after[0x500] ^= 1;  // device + 15616
  Check(cls(&record, 1, nullptr, 0) == Change::kChanged, "T17b: the byte after the record -> kChanged");
  reset();
  after[0x4EF] ^= 1;  // device + 15599
  Check(cls(&record, 1, nullptr, 0) == Change::kChanged, "T17b: the byte before the record -> kChanged");
  reset();
  after[0x4F4] ^= 1;  // inside the 16 bytes, past a 4-byte cut
  after[0x011] ^= 1;
  Check(cls(&record, 1, nullptr, 0) == Change::kVblankRecord,
        "T17b: record + free-running bytes -> kVblankRecord (record over free-running)");
  after[0x810] ^= 1;
  Check(cls(&record, 1, &stack_part, 1) == Change::kHostStack,
        "T17b: stack + record + free-running bytes -> kHostStack (stack first)");
  // a record across a page boundary (its range from 6 bytes before the page's end)
  {
    static uint8_t b2[kPage], a2[kPage];
    FillPattern(b2, 7);
    const Range cross{0x40005000u - 6, 16};
    CopyPage(a2, b2);
    a2[0x009] ^= 1;  // the record's 16th byte, on the second page
    Check(ClassifyPage(0x40005000u, b2, a2, nullptr, nullptr, 0, &cross, 1, nullptr, 0) == Change::kVblankRecord,
          "T17b: a record across a page: its bytes on the second page -> kVblankRecord");
    a2[0x00A] ^= 1;
    Check(ClassifyPage(0x40005000u, b2, a2, nullptr, nullptr, 0, &cross, 1, nullptr, 0) == Change::kChanged,
          "T17b: ... and the byte after it -> kChanged");
  }
  // two stacks on one page (the list holds every host-only thread)
  const Range two[2] = {{page + 0x000, 0x10}, stack_part};
  reset();
  after[0x005] ^= 1;
  after[0x8F0] ^= 1;
  Check(cls(nullptr, 0, two, 2) == Change::kHostStack, "T17b: bytes in two stacks of the list -> kHostStack");
}

void TestT17bLines() {
  // Judge: the two new counts never fail by themselves (R330: "each counted apart").
  auto all = AllExecuted(200);
  for (auto& p : all) {
    p.host_stack = 3;
    p.vblank_record = 2;
  }
  const Verdict v = Judge(all, 0);
  Check(v.pass && v.why == "-", "T17b: Judge with host_stack > 0 and vblank_record > 0 and nothing else -> PASS: " + v.why);
  // no_vblank_record right before stopped (W1: stopped stays last)
  const Verdict s = Judge(all, 0, 8, kNoVblankRecordStop);
  Check(!s.pass && s.why == "no_vblank_record+stopped", "T17b: the no-record stop -> why no_vblank_record+stopped: " + s.why);
  auto none = all;
  for (auto& p : none) p.present_differ = 0;
  const Verdict s2 = Judge(none, 0, 8, kNoVblankRecordStop);
  Check(!s2.pass && s2.why == "tested_nothing+no_vblank_record+stopped",
        "T17b: no_vblank_record after tested_nothing, before stopped: " + s2.why);
  const Verdict s3 = Judge(all, 0, 8, "retire refused");
  Check(s3.why == "stopped", "T17b: another stop reason gives no no_vblank_record (GUARD): " + s3.why);
  Check(std::string(kNoVblankRecordStop) == "no vblank record", "T17b: the stop reason's text");
  // PointLine: the two fields right after free_running=
  PointResult a{};
  a.index = 7;
  a.n_f = 4321;
  a.b_f = 112;
  a.np_f = 888;
  a.k = 7;
  a.skip = Skip::kNone;
  a.present_differ = 9;
  a.free_running = 2;
  a.vblank_record = 1;
  a.host_stack = 3;
  a.det = 1;
  a.us = 201234;
  const std::string la = PointLine(a);
  // this exact string is a line of tests/tools/test_rb_judge_report.py's fixtures (T17b)
  Check(la == "[rb] judge point i=7 n_F=4321 b_F=112 np_F=888 k=7 skip=none reasons=0x0 present_differ=9 still_differ=0 "
              "stacks_bad=0 block_bad=0 outside_changed=0 putback_bad=0 commit_changed=0 listed_uncommitted=0 "
              "free_running=2 vblank_record=1 host_stack=3 host_pcr=0 outside_fault=0 det=1 us=201234",
        "T17b: PointLine with the record and host-stack counts: " + la);
  // TotalsLine: host_stack_skipped before control= and acted= (W2: those two stay last)
  const auto pass = AllExecuted(200);
  Check(TotalsLine(pass, Judge(pass, 0), 0, 8, 0, false, 5) ==
            "[rb] judge totals: points=200 executed=200 per_k=25,25,25,25,25,25,25,25 slow=0 verdict=PASS why=- "
            "host_stack_skipped=5 control=- acted=0",
        "T17b: TotalsLine host_stack_skipped before control and acted");
}

// ---- the lines ---------------------------------------------------------------------------------------------------
void TestLines() {
  PointResult a{};
  a.index = 5;
  a.n_f = 1234;
  a.b_f = 96;
  a.np_f = 777;
  a.k = 6;
  a.skip = Skip::kNone;
  a.reasons = 0;
  a.present_differ = 12;
  a.listed_uncommitted = 3;
  a.free_running = 1;
  a.det = 4;
  a.us = 81234;
  const std::string la = PointLine(a);
  // this exact string is a line of tests/tools/test_rb_judge_report.py's fixtures
  Check(la == "[rb] judge point i=5 n_F=1234 b_F=96 np_F=777 k=6 skip=none reasons=0x0 present_differ=12 still_differ=0 "
              "stacks_bad=0 block_bad=0 outside_changed=0 putback_bad=0 commit_changed=0 listed_uncommitted=3 "
              "free_running=1 vblank_record=0 host_stack=0 host_pcr=0 outside_fault=0 det=4 us=81234",
        "PointLine: the tool's fixture line: " + la);
  PointResult b{1, 2, 3, 4, 5, Skip::kListUnannounced, 0xab, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17};
  const std::string lb = PointLine(b);
  Check(lb == "[rb] judge point i=1 n_F=2 b_F=3 np_F=4 k=5 skip=list_unannounced reasons=0xab present_differ=6 "
              "still_differ=7 stacks_bad=8 block_bad=9 outside_changed=10 putback_bad=11 commit_changed=12 "
              "listed_uncommitted=13 free_running=14 vblank_record=0 host_stack=0 host_pcr=0 outside_fault=15 det=16 "
              "us=17",
        "PointLine: every field distinct: " + lb);

  // a FAIL totals line: 5 points, k 1 2 3 1 8, skips round_ended and sites_differ
  std::vector<PointResult> v;
  const uint32_t ks[5] = {1, 2, 3, 1, 8};
  const Skip sk[5] = {Skip::kNone, Skip::kRoundEnded, Skip::kNone, Skip::kSitesDiffer, Skip::kNone};
  for (uint32_t i = 0; i < 5; i++) {
    PointResult p = Executed(i);
    p.k = ks[i];
    p.skip = sk[i];
    v.push_back(p);
  }
  const Verdict fv = Judge(v, 0);
  const std::string lt = TotalsLine(v, fv, 2);
  Check(lt == "[rb] judge totals: points=5 executed=3 skipped_round_ended=1 skipped_sites_differ=1 per_k=1,0,1,0,0,0,0,1 "
              "slow=2 verdict=FAIL why=executed_below_90+k1_below_20+k2_below_20+k3_below_20+k4_below_20+k5_below_20+"
              "k6_below_20+k7_below_20+k8_below_20+sites_differ control=- acted=0",
        "TotalsLine: the FAIL fixture: " + lt);
  const auto all = AllExecuted(200);
  const std::string lp = TotalsLine(all, Judge(all, 0), 0);
  Check(lp == "[rb] judge totals: points=200 executed=200 per_k=25,25,25,25,25,25,25,25 slow=0 verdict=PASS why=- "
              "control=- acted=0",
        "TotalsLine: the PASS fixture: " + lp);

  // T16 fix 1 W2 (B3): the control and whether it acted, the last two fields.
  const std::string pre = "[rb] judge totals: points=200 executed=200 per_k=25,25,25,25,25,25,25,25 slow=0 ";
  Check(TotalsLine(all, Judge(all, 0), 0, 8, 'b', false) == pre + "verdict=PASS why=- control=b acted=0",
        "W2: TotalsLine control b, not acted: control=b acted=0 last");
  Check(TotalsLine(all, Judge(all, 0), 0, 8, 'f', true) == pre + "verdict=PASS why=- control=f acted=1",
        "W2: TotalsLine control f, acted: control=f acted=1 last");

  // T16 fix 1 W1 (m1): a stop other than closing fails the verdict, token "stopped" last.
  const Verdict s1 = Judge(all, 0, 8, "fiber event inside a load");
  Check(!s1.pass && s1.why == "stopped", "W1: stop reason set -> FAIL why=stopped: " + s1.why);
  const Verdict s2 = Judge(all, 0, 8, "closing");
  Check(s2.pass && s2.why == "-", "W1: stop closing -> unchanged PASS why=-: " + s2.why);
  const Verdict s3 = Judge(all, 0, 8, "dead");
  Check(!s3.pass && s3.why == "stopped", "W1: stop dead -> FAIL why=stopped (dead is not closing): " + s3.why);
  const Verdict s4 = Judge(all, 0, 8, "");
  Check(s4.pass && s4.why == "-", "W1: empty stop -> PASS why=- (GUARD)");
  const Verdict s5 = Judge(v, 0, 8, "retire refused");
  Check(!s5.pass && s5.why == fv.why + "+stopped", "W1: the FAIL fixture plus a stop: why ends +stopped: " + s5.why);
  // T18-0 (R397 J-F2, R398 (1)): a close after a kOk load whose put-back finished clean is the run's own end (PASS);
  // a bad put-back after a close is a non-closing stop (FAIL).
  const Verdict t1 = Judge(all, 0, 8, "closing after load");
  Check(t1.pass && t1.why == "-", "T18-0: stop closing after load -> PASS why=-: " + t1.why);
  const Verdict t2 = Judge(all, 0, 8, "put-back bad after close");
  Check(!t2.pass && t2.why == "stopped", "T18-0: stop put-back bad after close -> FAIL why=stopped: " + t2.why);
  auto none = all;
  for (auto& p : none) p.present_differ = 0;
  const Verdict s6 = Judge(none, 0, 8, "no memory");
  Check(!s6.pass && s6.why == "tested_nothing+stopped", "W1: stopped after tested_nothing: " + s6.why);
}

// ---- T17c (ledger R347): the host-only threads' PCR pages, their own class, second in the order (host stack > host
// PCR page > the record > free-running); one changed byte in none of them = kChanged. Wrong versions each row
// separates: the PCR page folded into kHostStack or kFreeRunning, the PCR list ignored, the order host PCR before host
// stack, the record before the host PCR, the class given to the neighbouring pages (the TLS page before, the page
// after). The whole-page and straddle rules live in PointJudge (rb_judge_point_host_test.cpp): here a PCR range is
// whatever page range the judge passes.
void TestT17cClassify() {
  static uint8_t before[kPage], after[kPage];
  const uint32_t page = 0x30020000;  // jp2a's thread 4 PCR page (R346's finding T17-F1)
  FillPattern(before, 43);
  auto reset = [&] { CopyPage(after, before); };
  const Range pcr_page{page, 0x1000};
  const Range fr{page + 0x400, 4};               // synthetic: an allowed word on the PCR page
  const Range stack{page + 0x800, 0x100};        // synthetic: a host stack on the PCR page
  const Range record{page + 0x4F0, 16};          // synthetic: the record on the PCR page
  const Range straddle[2] = {{page, 0x1000}, {page + 0x1000, 0x1000}};  // a PCR at page + 0xF00: its two pages
  auto cls = [&](uint32_t at, const Range* al, size_t nal, const Range* rec, size_t nrec, const Range* st, size_t nst,
                 const Range* pc, size_t npc) {
    return ClassifyPage(at, before, after, nullptr, al, nal, rec, nrec, st, nst, pc, npc);
  };
  reset();
  Check(cls(page, nullptr, 0, nullptr, 0, nullptr, 0, &pcr_page, 1) == Change::kSame,
        "T17c: no change with a PCR page -> kSame (GUARD)");
  after[0x010] ^= 1;
  Check(cls(page, nullptr, 0, nullptr, 0, nullptr, 0, &pcr_page, 1) == Change::kHostPcr,
        "T17c: a byte only on a PCR page -> kHostPcr");
  Check(cls(page, nullptr, 0, nullptr, 0, nullptr, 0, nullptr, 0) == Change::kChanged,
        "T17c: the same byte with no PCR list -> kChanged");
  reset();
  after[0x2D8] ^= 1;  // pcr + sizeof(X_KPCR): past the struct, the same page
  Check(cls(page, nullptr, 0, nullptr, 0, nullptr, 0, &pcr_page, 1) == Change::kHostPcr,
        "T17c: the byte at pcr + 0x2D8 (beyond the PCR, the same page) -> kHostPcr");
  reset();
  after[0xFFF] ^= 1;  // classed as the page before the PCR page (the TLS page): 0x3001FFFF
  Check(cls(page - 0x1000, nullptr, 0, nullptr, 0, nullptr, 0, &pcr_page, 1) == Change::kChanged,
        "T17c: the last byte of the page before (the TLS page) -> kChanged");
  reset();
  after[0x000] ^= 1;  // classed as the page after: 0x30021000
  Check(cls(page + 0x1000, nullptr, 0, nullptr, 0, nullptr, 0, &pcr_page, 1) == Change::kChanged,
        "T17c: the first byte of the page after -> kChanged");
  reset();
  after[0x010] ^= 1;
  after[0x401] ^= 1;
  Check(cls(page, &fr, 1, nullptr, 0, nullptr, 0, &pcr_page, 1) == Change::kHostPcr,
        "T17c: PCR byte + free-running byte (an allowed word on the PCR page) -> kHostPcr");
  reset();
  after[0x401] ^= 1;
  Check(cls(page, &fr, 1, nullptr, 0, nullptr, 0, nullptr, 0) == Change::kFreeRunning,
        "T17c: the free-running byte alone, no PCR list -> kFreeRunning (GUARD)");
  reset();
  after[0x010] ^= 1;
  Check(cls(page + 0x1000, nullptr, 0, nullptr, 0, nullptr, 0, straddle, 2) == Change::kHostPcr,
        "T17c: a straddling PCR given as two pages: a byte on the second page -> kHostPcr");
  Check(cls(page + 0x1000, nullptr, 0, nullptr, 0, nullptr, 0, straddle, 1) == Change::kChanged,
        "T17c: ... and with the first page only -> kChanged");
  reset();
  after[0x810] ^= 1;  // in the stack and on the PCR page
  after[0x010] ^= 1;  // on the PCR page only
  Check(cls(page, nullptr, 0, nullptr, 0, &stack, 1, &pcr_page, 1) == Change::kHostStack,
        "T17c: a host stack and a PCR page over one page -> kHostStack (order: stack first)");
  reset();
  after[0x4F4] ^= 1;  // in the record and on the PCR page
  Check(cls(page, nullptr, 0, &record, 1, nullptr, 0, &pcr_page, 1) == Change::kHostPcr,
        "T17c: the record and a PCR page over one page -> kHostPcr (order: PCR before the record)");
  Check(cls(page, nullptr, 0, &record, 1, nullptr, 0, nullptr, 0) == Change::kVblankRecord,
        "T17c: the same byte with no PCR list -> kVblankRecord (GUARD)");
  // the compare mask: a byte it leaves out does not class the page
  uint8_t mask[512];
  for (auto& m : mask) m = 0xFF;
  mask[0x010 >> 3] = uint8_t(~(1u << (0x010 & 7)));
  reset();
  after[0x010] ^= 1;
  Check(ClassifyPage(page, before, after, mask, nullptr, 0, nullptr, 0, nullptr, 0, &pcr_page, 1) == Change::kSame,
        "T17c: a PCR-page byte the compare mask leaves out -> kSame");
}

void TestT17cLines() {
  auto all = AllExecuted(200);
  for (auto& p : all) p.host_pcr = 2;
  const Verdict v = Judge(all, 0);
  Check(v.pass && v.why == "-", "T17c: Judge with only host_pcr > 0 -> PASS: " + v.why);
  PointResult a{};
  a.index = 9;
  a.n_f = 5555;
  a.b_f = 144;
  a.np_f = 999;
  a.k = 2;
  a.skip = Skip::kNone;
  a.present_differ = 11;
  a.free_running = 1;
  a.vblank_record = 2;
  a.host_stack = 3;
  a.host_pcr = 4;
  a.det = 0;
  a.us = 301234;
  const std::string la = PointLine(a);
  // this exact string is a line of tests/tools/test_rb_judge_report.py's fixtures (T17c)
  Check(la == "[rb] judge point i=9 n_F=5555 b_F=144 np_F=999 k=2 skip=none reasons=0x0 present_differ=11 "
              "still_differ=0 stacks_bad=0 block_bad=0 outside_changed=0 putback_bad=0 commit_changed=0 "
              "listed_uncommitted=0 free_running=1 vblank_record=2 host_stack=3 host_pcr=4 outside_fault=0 det=0 "
              "us=301234",
        "T17c: PointLine with host_pcr right after host_stack: " + la);
}

}  // namespace

int main() {
  TestPageHash();
  TestSchedule();
  TestSkips();
  TestJudge();
  TestClassify();
  TestLines();
  TestT17bClassify();
  TestT17bLines();
  TestT17cClassify();
  TestT17cLines();
  if (g_failures == 0) {
    std::printf("PASSED: %d checks, 0 failures\n", g_checks);
    return 0;
  }
  std::printf("FAILED: %d checks, %d failures\n", g_checks, g_failures);
  return 1;
}
