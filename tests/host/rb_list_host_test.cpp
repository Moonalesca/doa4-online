// Host test of the saved list (src/rollback/rb_list.h, plan T11 with B6, R-8, M2; brief t11-brief.md rulings J3-J9,
// J12, J14). Built by run_rb_list_test.bat with clang-cl, no CMake, no SDK: it compiles rb_list.cpp and what it calls
// into (rb_spans.cpp: the tables; rb_bracket.cpp: OverlapOf and the bracket of J14; rb_owner.cpp: IsAllocatorAddress,
// FunctionContaining). The image's ranges are tarball/doa4-recomp's (GPL-3.0, commit 6f21122, rb_data_owners.inc).
//
// Each group names the function it calls. The pins of group "image" are the recon script's
// (np_runs/rbk/scratch/T11/recon/image_plan.out, computed apart from this code: plan M2), not values this code made.
// Watch, Unwatch and WatchMasked are fakes that record each call and keep a model of the watched set with the SDK's
// stamped rule (T11 fix 2, ledger R158: a stamp per page, Unwatch clears only pages strictly older than its own);
// CurrentMemSeq is a counter of the test's own (Tick, FakeCurrentSeq). Group order holds the fix-2 sequences (g)-(l)
// of brief t11-fix2g-brief.md (the review's probes P1-P4, the "+1" case, the fiber delete) and the seq0 count.

#include "../../src/rollback/rb_bracket.h"
#include "../../src/rollback/rb_changed.h"
#include "../../src/rollback/rb_list.h"
#include "../../src/rollback/rb_owner.h"
#include "../../src/rollback/rb_spans.h"

#include <algorithm>
#include <atomic>
#include <bit>
#include <chrono>
#include <mutex>
#include <thread>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <iterator>
#include <map>
#include <set>
#include <string>
#include <utility>
#include <vector>

static int g_checks = 0;
static int g_failures = 0;
static std::string g_groups_done;

static void Check(const char* name, bool ok) {
  ++g_checks;
  if (!ok) ++g_failures;
  std::printf("%s %s\n", ok ? "PASS" : "FAIL", name);
  std::fflush(stdout);
}

static void Group(const char* name) {
  std::printf("group: %s\n", name);
  std::fflush(stdout);
  g_groups_done += std::string(g_groups_done.empty() ? "" : ",") + name;
}

namespace {

using doa4::rb::ByteRange;
using doa4::rb::DecideMem;
using doa4::rb::ImagePlan;
using doa4::rb::ListAction;
using doa4::rb::ListState;
using doa4::rb::Owner;
using doa4::rb::OwnerResult;
using doa4::rb::PageMask;
using doa4::rb::StackResult;
using doa4::rb::WatchOps;
using rex::savestate::MemEvent;

bool MaskBit(const PageMask& m, uint32_t byte) { return (m[byte >> 3] >> (byte & 7)) & 1; }

// ---- fakes: Watch / Unwatch / WatchMasked / CurrentMemSeq ----------------------------------------------------------
struct Call {
  char kind;  // 'W' watch, 'U' unwatch, 'M' watch_masked
  uint32_t first;
  uint32_t count;
  bool listed_at_call;  // the call's first page was in one of the state's tables when the call was made (J6 order)
  uint64_t seq;         // the stamp the call passed (T11 fix 2)
};
std::vector<Call> g_calls;
// The pages watched, as the SDK keeps them (savestate_log.cpp at bbc29502: a watched bit and a stamp per page): page ->
// its stamp. The fake has the SDK's stamped rule (savestate.h Watch / Unwatch, T11 fix 2): Watch sets the stamp to the
// larger of the stored one and its own; Unwatch clears a watched page only when its stamp is STRICTLY below the
// Unwatch's, else leaves it watched and counts a skip; a page watched twice and unwatched once (newer) is not watched.
std::map<uint32_t, uint64_t> g_model;
uint64_t g_skipped = 0;  // pages a fake Unwatch left watched (UnwatchSkippedPages)
// The memory order stamp (CurrentMemSeq's stand-in): Tick() is a change of allocation state (a release, an
// allocation), taking the next stamp; FakeCurrentSeq reads the largest so far. It starts at 100 and only goes up.
std::atomic<uint64_t> g_seq{100};
uint64_t Tick() { return g_seq.fetch_add(1) + 1; }
// Group order (l): when set, the next FakeCurrentSeq call runs it once, after reading its value and before returning
// it: another thread's work landing between a caller's read of the stamp and the caller's next step.
std::atomic<void (*)()> g_on_read{nullptr};
uint64_t FakeCurrentSeq() {
  const uint64_t v = g_seq.load();
  if (void (*f)() = g_on_read.exchange(nullptr)) f();
  return v;
}
const ListState* g_state = nullptr;
ListState* g_reenter = nullptr;  // when set, the fake Unwatch calls g_reenter->Drain() and records what it returned
std::vector<size_t> g_reenter_results;
std::set<uint32_t> g_refuse_masked;  // pages the fake WatchMasked refuses

bool Listed(uint32_t page) {
  if (g_state == nullptr) return false;
  const uint32_t a = page << 12;
  return g_state->Regions().Contains(a) || g_state->Physical().Contains(a) || g_state->Fibers().Contains(a);
}

// Group wait (J18) runs two threads through the fakes: the record and the model are kept under a mutex (never held
// while the fake Unwatch blocks), and the fake Unwatch of g_block_page blocks until g_latch_open (bounded at 10 s, so a
// wrong build fails the checks instead of hanging the runner).
std::mutex g_fake_mu;
std::atomic<uint32_t> g_block_page{0};   // 0 = no fake Unwatch blocks
std::atomic<bool> g_latch_open{true};
std::atomic<bool> g_entered{false};      // the blocking Unwatch has been entered
std::atomic<uint32_t> g_probe_page{0};   // the fake Watch of this page records whether the latch was open
std::atomic<bool> g_probe_seen{false};
std::atomic<bool> g_probe_latch_open{false};

bool WaitFor(const std::atomic<bool>& flag, std::chrono::milliseconds bound) {
  const auto end = std::chrono::steady_clock::now() + bound;
  while (!flag.load(std::memory_order_acquire)) {
    if (std::chrono::steady_clock::now() >= end) return false;
    std::this_thread::yield();
  }
  return true;
}

void FakeWatch(uint32_t first, uint32_t count, uint64_t seq) {
  if (first == g_probe_page.load() && first != 0) {
    g_probe_latch_open.store(g_latch_open.load());
    g_probe_seen.store(true, std::memory_order_release);
  }
  std::lock_guard<std::mutex> lock(g_fake_mu);
  g_calls.push_back({'W', first, count, Listed(first), seq});
  for (uint32_t p = first; p < first + count; ++p) {
    auto it = g_model.find(p);
    if (it == g_model.end()) {
      g_model.emplace(p, seq);
    } else if (it->second < seq) {
      it->second = seq;
    }
  }
}

void FakeUnwatch(uint32_t first, uint32_t count, uint64_t seq) {
  if (first == g_block_page.load() && first != 0) {
    g_entered.store(true, std::memory_order_release);
    WaitFor(g_latch_open, std::chrono::milliseconds(10000));
  }
  {
    std::lock_guard<std::mutex> lock(g_fake_mu);
    g_calls.push_back({'U', first, count, Listed(first), seq});
    for (uint32_t p = first; p < first + count; ++p) {
      auto it = g_model.find(p);
      if (it == g_model.end()) continue;
      if (it->second < seq) {
        g_model.erase(it);
      } else {
        ++g_skipped;
      }
    }
  }
  if (g_reenter != nullptr) {  // one level only: the inner drain's own Unwatch calls do not re-enter again
    ListState* const s = g_reenter;
    g_reenter = nullptr;
    g_reenter_results.push_back(s->Drain());
    g_reenter = s;
  }
}

bool FakeWatchMasked(uint32_t page, const uint8_t*, uint64_t seq) {
  g_calls.push_back({'M', page, 1, false, seq});
  return g_refuse_masked.count(page) == 0;
}

const WatchOps kOps{&FakeWatch, &FakeUnwatch, &FakeWatchMasked, &FakeCurrentSeq};

void Reset(const ListState* s) {
  g_calls.clear();
  g_model.clear();
  g_skipped = 0;  // g_seq is never reset: stamps only go up, as the SDK's (a state's tables keep theirs across Resets)
  g_state = s;
  g_reenter = nullptr;
  g_reenter_results.clear();
  g_refuse_masked.clear();
}

bool ModelHas(uint32_t first, uint32_t count) {
  for (uint32_t p = first; p < first + count; ++p) {
    if (g_model.count(p) == 0) return false;
  }
  return true;
}
bool ModelHasNone(uint32_t first, uint32_t count) {
  for (uint32_t p = first; p < first + count; ++p) {
    if (g_model.count(p) != 0) return false;
  }
  return true;
}

size_t CountKind(char kind) {
  return size_t(std::count_if(g_calls.begin(), g_calls.end(), [kind](const Call& c) { return c.kind == kind; }));
}

// A memory event with its change's stamp (Tick() for a change made now, in program order).
MemEvent Ev(uint8_t op, uint32_t base, uint32_t size, uint64_t seq) { return MemEvent{op, base, size, 0, 0, 0, 0, seq}; }

// The stamp a page holds in the fake page log, 0 when it is not watched.
uint64_t StampOf(uint32_t page) {
  auto it = g_model.find(page);
  return it == g_model.end() ? 0 : it->second;
}

constexpr OwnerResult kGameOwner{Owner::kGame, 0x82404E20u};
constexpr OwnerResult kLibraryOwner{Owner::kLibrary, 0x8274E6B0u};
constexpr OwnerResult kUnknownOwner{Owner::kUnknown, 0};

// ---- group image: BuildImagePlan, BuildImagePlanFrom, ImageRanges, ImageHoles (J3, R-8, M2) -------------------------
void TestImage() {
  Group("image (BuildImagePlan, BuildImagePlanFrom, ImageRanges, ImageHoles)");
  size_t n = 0, nh = 0;
  const ByteRange* r = doa4::rb::ImageRanges(&n);
  const ByteRange* h = doa4::rb::ImageHoles(&nh);
  // Data checks (green at RED by construction: the stub keeps the real tables; they pin the copy of their file).
  uint64_t total = 0;
  bool sorted_apart = n == 53;
  for (size_t i = 0; i < n; ++i) {
    total += r[i].end - r[i].start;
    if (r[i].end <= r[i].start) sorted_apart = false;
    if (i > 0 && r[i].start <= r[i - 1].end) sorted_apart = false;  // no overlap, no touching (end == next start)
  }
  Check("data: 53 ranges (census + vRNG + cam vec + 8357A970/C07C + 83303A9C..D3C + 831A7AD4..DC/8357C2A0..A4 merged), sorted, apart",
        sorted_apart);
  Check("data: the ranges hold 9,461,151 bytes (+8B 831A7AD4..DC KO audio fade + 4B 8357C2A0..A4)",
        total == 9461151u);
  Check("data: the holes are 0x830ADBCC+28 and 0x82E476A0+320 (their netplay_state.cpp:221, :237)",
        nh == 2 && h[0].start == 0x830ADBCCu && h[0].end == 0x830ADBE8u && h[1].start == 0x82E476A0u &&
            h[1].end == 0x82E477E0u);

  const ImagePlan plan = doa4::rb::BuildImagePlan();
  uint64_t whole_pages = 0;
  for (const auto& w : plan.whole) whole_pages += w.second;
  uint64_t bits = 0;
  for (const auto& m : plan.masked) {
    for (uint8_t b : m.second) bits += uint64_t(std::popcount(b));
  }
  Check("M2 pin: 2,285 whole pages (page 83033 whole after closing 83033B30..40 gap; holes ignored)", whole_pages == 2285u);
  Check("M2 pin: 38 masked pages (page 83033 promoted to whole)", plan.masked.size() == 38u);
  Check("M2 pin: 101,443 mask bits (+8B 831A7AD4..DC + 4B 8357C2A0..A4)",
        bits == 101443u);
  Check("M2 pin: whole x 4096 + mask bits = 9,460,803 (NOT 9,461,151)", whole_pages * 4096u + bits == 9460803u);

  static const uint32_t kMaskedPages[] = {
      0x82B94, 0x82B95, 0x82B96, 0x82B97, 0x82DA0, 0x82E0B, 0x82E46, 0x82E47, 0x82E50, 0x82F52,
      0x82F53, 0x82F6A, 0x82F6B, 0x82F6C, 0x82FCC, 0x82FCD, 0x830AD, 0x83103, 0x83107,
      0x8319F, 0x831A4, 0x831A7, 0x831A8, 0x831A9, 0x831EB, 0x8320C, 0x8320D, 0x83212, 0x83213,
      0x8321B, 0x83301, 0x83303, 0x83579, 0x8357A, 0x8357B, 0x8357C, 0x8357D, 0x8357E};
  bool list_ok = plan.masked.size() == std::size(kMaskedPages);
  for (size_t i = 0; list_ok && i < plan.masked.size(); ++i) list_ok = plan.masked[i].first == kMaskedPages[i];
  Check("M2 pin: the 38 masked pages are in order (83033 promoted to whole)", list_ok);

  const PageMask* job = nullptr;
  const PageMask* async = nullptr;
  const PageMask* p95 = nullptr;
  const PageMask* p57d = nullptr;
  const PageMask* p3303 = nullptr;
  for (const auto& m : plan.masked) {
    if (m.first == 0x830ADu) job = &m.second;
    if (m.first == 0x82E47u) async = &m.second;
    if (m.first == 0x82B95u) p95 = &m.second;
    if (m.first == 0x8357Du) p57d = &m.second;
    if (m.first == 0x83303u) p3303 = &m.second;
  }
  bool job_in_whole = false;
  for (const auto& w : plan.whole) {
    if (0x830ADu >= w.first && 0x830ADu < w.first + w.second) job_in_whole = true;
  }
  Check("page 830AD000 is MASKED, not whole (holes removed BEFORE the whole/masked split)",
        job != nullptr && !job_in_whole);
  bool job_hole_clear = job != nullptr;
  for (uint32_t b = 0xBCC; job && b < 0xBE8; ++b) job_hole_clear = job_hole_clear && !MaskBit(*job, b);
  Check("page 830AD000: the job lock's 28 bytes (BCC-BE7) are clear in its mask", job_hole_clear);
  Check("page 830AD000: the bytes beside the hole (BCB, BE8) and the page's first byte are set",
        job != nullptr && MaskBit(*job, 0xBCB) && MaskBit(*job, 0xBE8) && MaskBit(*job, 0));
  bool async_clear = async != nullptr;
  for (uint32_t b = 0x6A0; async && b < 0x7E0; ++b) async_clear = async_clear && !MaskBit(*async, b);
  Check("page 82E47000: the asynchronous operation's 320 bytes (6A0-7DF) are clear in its mask", async_clear);
  Check("page 82E47000: byte 69F set, 7E0-85F clear (no range), 860 set",
        async != nullptr && MaskBit(*async, 0x69F) && !MaskBit(*async, 0x7E0) && !MaskBit(*async, 0x85F) &&
            MaskBit(*async, 0x860));
  bool p95_ok = p95 != nullptr && (*p95)[0xCC] == 0xC0u;
  for (size_t i = 0; p95 && i < p95->size(); ++i) {
    if (i != 0xCC && (*p95)[i] != 0) p95_ok = false;
  }
  Check("bit order (G2-I): page 82B95000 holds only bytes 666-667: mask[0xCC] == 0xC0 (NOT 0x03), the rest 0", p95_ok);
  bool vrng_ok = p57d != nullptr;
  for (uint32_t b = 0x0A0; vrng_ok && b < 0x0B0; ++b) vrng_ok = MaskBit(*p57d, b);
  for (uint32_t b = 0x0B0; vrng_ok && b < 0x0CC; ++b) vrng_ok = !MaskBit(*p57d, b);
  Check("page 8357D000: vector RNG 0A0-0AF saved, critical section 0B0-0CB unsaved", vrng_ok);
  bool p3033_whole = false;
  for (const auto& w : plan.whole) {
    if (0x83033u >= w.first && 0x83033u < w.first + w.second) p3033_whole = true;
  }
  Check("page 83033000 is WHOLE (camera vec 83033B30-83033B3F / stage 0x0F hazard gate saved)", p3033_whole);
  bool fx_handles_ok = p3303 != nullptr;
  for (uint32_t b = 0xA9C; fx_handles_ok && b < 0xD3C; ++b) fx_handles_ok = MaskBit(*p3303, b);
  Check("page 83303000: all 14 EffectHandle[4] arrays (A9C-D3B, including +4 node ptrs) saved", fx_handles_ok);

  // Structure: whole runs sorted, apart (adjacent ones merged), no masked page inside a whole run (TS2).
  bool runs_ok = true;
  for (size_t i = 0; i < plan.whole.size(); ++i) {
    if (plan.whole[i].second == 0) runs_ok = false;
    if (i > 0 && plan.whole[i].first <= plan.whole[i - 1].first + plan.whole[i - 1].second) runs_ok = false;
  }
  Check("whole runs: non-empty, sorted, apart (adjacent pages merged into one run)", runs_ok && !plan.whole.empty());
  bool masked_apart = true;
  for (size_t i = 0; i < plan.masked.size(); ++i) {
    const uint32_t p = plan.masked[i].first;
    if (i > 0 && p <= plan.masked[i - 1].first) masked_apart = false;
    for (const auto& w : plan.whole) {
      if (p >= w.first && p < w.first + w.second) masked_apart = false;
    }
  }
  Check("masked pages: sorted, unique, none inside a whole run (no whole Watch over a masked page)", masked_apart);

  // Consistency pin (computed from the same ranges, byte by byte, apart from the code's page walk): every page's
  // bytes are the ranges' less the holes'; a page with all 4096 is whole, some masked, none in neither.
  std::vector<uint32_t> pages;
  for (size_t i = 0; i < n; ++i) {
    for (uint32_t p = r[i].start >> 12; p <= (r[i].end - 1) >> 12; ++p) pages.push_back(p);
  }
  std::sort(pages.begin(), pages.end());
  pages.erase(std::unique(pages.begin(), pages.end()), pages.end());
  size_t mismatches = 0;
  for (uint32_t p : pages) {
    PageMask want{};
    uint32_t count = 0;
    for (uint32_t b = 0; b < 4096; ++b) {
      const uint32_t a = (p << 12) + b;
      bool in = false;
      for (size_t i = 0; i < n && !in; ++i) in = a >= r[i].start && a < r[i].end;
      for (size_t i = 0; i < nh && in; ++i) in = !(a >= h[i].start && a < h[i].end);
      if (in) {
        want[b >> 3] = uint8_t(want[b >> 3] | (1u << (b & 7)));
        ++count;
      }
    }
    bool whole = false;
    for (const auto& w : plan.whole) whole = whole || (p >= w.first && p < w.first + w.second);
    const PageMask* got = nullptr;
    for (const auto& m : plan.masked) {
      if (m.first == p) got = &m.second;
    }
    const bool ok = count == 4096 ? (whole && got == nullptr)
                                  : (count > 0 ? (!whole && got != nullptr && *got == want) : (!whole && got == nullptr));
    if (!ok) ++mismatches;
  }
  Check("consistency: each of the 2,323 pages touched is whole / masked with the bytes of the ranges less the holes",
        pages.size() == 2323u && mismatches == 0);

  // BuildImagePlanFrom on a hand-built input: a full page with a 4-byte hole is masked (not whole); two full adjacent
  // pages are one run; a page apart is another run; a partial page is masked with only its bytes.
  const ByteRange rr[] = {{0x10000u, 0x12000u}, {0x13000u, 0x14000u}, {0x15010u, 0x15012u}, {0x16000u, 0x17000u}};
  const ByteRange hh[] = {{0x16100u, 0x16104u}};
  const ImagePlan small = doa4::rb::BuildImagePlanFrom(rr, 4, hh, 1);
  const bool runs = small.whole.size() == 2 && small.whole[0] == std::make_pair(0x10u, 2u) &&
                    small.whole[1] == std::make_pair(0x13u, 1u);
  Check("hand-built: whole runs [0x10,2) and [0x13,1) (adjacent merged, apart kept)", runs);
  bool small_masked = small.masked.size() == 2 && small.masked[0].first == 0x15u && small.masked[1].first == 0x16u;
  if (small_masked) {
    const PageMask& a = small.masked[0].second;
    const PageMask& b = small.masked[1].second;
    int a_bits = 0, b_bits = 0;
    for (uint8_t x : a) a_bits += std::popcount(x);
    for (uint8_t x : b) b_bits += std::popcount(x);
    small_masked = a_bits == 2 && MaskBit(a, 0x10) && MaskBit(a, 0x11) && b_bits == 4092 && !MaskBit(b, 0x100) &&
                   !MaskBit(b, 0x103) && MaskBit(b, 0xFF) && MaskBit(b, 0x104);
  }
  Check("hand-built: page 0x15 masked with bytes 10-11 only; page 0x16 (full less a hole) masked, hole bytes clear",
        small_masked);
  const ImagePlan none = doa4::rb::BuildImagePlanFrom(rr, 0, hh, 1);
  Check("hand-built: no ranges give an empty plan", none.whole.empty() && none.masked.empty());
}

// ---- group decide: DecideMem (J4), every row with both values of each flag -----------------------------------------
void TestDecide() {
  Group("decide (DecideMem)");
  const auto D = [](uint8_t op, const OwnerResult& o, bool inside, bool overlaps) {
    return DecideMem(Ev(op, 0x40000000u, 0x10000u, Tick()), o, inside, overlaps);
  };
  Check("op 1 game, outside a heap call: kWatch", D(1, kGameOwner, false, false) == ListAction::kWatch);
  Check("op 1 game, outside, overlapping a listed range: kWatch", D(1, kGameOwner, false, true) == ListAction::kWatch);
  Check("op 1 game, INSIDE a heap call: kNone (T12's)", D(1, kGameOwner, true, false) == ListAction::kNone);
  Check("op 1 library: kNone", D(1, kLibraryOwner, false, false) == ListAction::kNone);
  Check("op 1 unknown: kNone", D(1, kUnknownOwner, false, false) == ListAction::kNone);
  Check("op 1 library inside: kNone", D(1, kLibraryOwner, true, true) == ListAction::kNone);
  Check("op 2 outside, overlapping a listed range: kUnwatch", D(2, kUnknownOwner, false, true) == ListAction::kUnwatch);
  Check("op 2 outside, overlapping, owner game (owner not read): kUnwatch",
        D(2, kGameOwner, false, true) == ListAction::kUnwatch);
  Check("op 2 outside, not overlapping: kNone", D(2, kGameOwner, false, false) == ListAction::kNone);
  Check("op 2 INSIDE a heap call, overlapping: kNone (a heap call's frees are T12's)",
        D(2, kGameOwner, true, true) == ListAction::kNone);
  Check("op 3 owner function 82404E20: kWatch",
        D(3, OwnerResult{Owner::kUnknown, 0x82404E20u}, false, false) == ListAction::kWatch);
  Check("op 3 owner function 823FC310: kWatch",
        D(3, OwnerResult{Owner::kLibrary, 0x823FC310u}, false, false) == ListAction::kWatch);
  Check("op 3 owner function 823BAAA8 (the drawing pool, R-9 OUT), kind game: kNone",
        D(3, OwnerResult{Owner::kGame, 0x823BAAA8u}, false, false) == ListAction::kNone);
  Check("op 3 owner function 825410E8 (XACT, R-9 OUT): kNone",
        D(3, OwnerResult{Owner::kGame, 0x825410E8u}, false, false) == ListAction::kNone);
  Check("op 3 owner function 0: kNone", D(3, OwnerResult{Owner::kGame, 0}, false, false) == ListAction::kNone);
  Check("op 3 owner 82404E20 with inside / overlaps true (not read): kWatch",
        D(3, OwnerResult{Owner::kGame, 0x82404E20u}, true, true) == ListAction::kWatch);
  Check("op 3 owner function 82404E24 (an address, not a start): kNone",
        D(3, OwnerResult{Owner::kGame, 0x82404E24u}, false, false) == ListAction::kNone);
  Check("op 4 overlapping a listed block: kUnwatch", D(4, kUnknownOwner, false, true) == ListAction::kUnwatch);
  Check("op 4 overlapping, inside a heap call (not read): kUnwatch", D(4, kGameOwner, true, true) == ListAction::kUnwatch);
  Check("op 4 not overlapping: kNone", D(4, kGameOwner, false, false) == ListAction::kNone);
  Check("op 0 and op 5 (any other op): kNone",
        D(0, kGameOwner, false, true) == ListAction::kNone && D(5, kGameOwner, false, true) == ListAction::kNone);
}

// ---- group physical: PhysicalOwner (J5) over REAL starts --------------------------------------------------------------
// Starts copied from generated/default/dead_or_alive_4_init.cpp (PPCFuncMappings, the line of each), sorted.
constexpr uint32_t kStarts[] = {
    0x823BAAA8u,  // :1706 the drawing pool
    0x823BB078u,  // :1707
    0x823FC280u,  // :2318
    0x823FC310u,  // :2319 a file's block
    0x823FC370u,  // :2320
    0x82404CC0u,  // :2469
    0x82404E20u,  // :2470 the arenas
    0x82405170u,  // :2471
    0x82791B40u,  // :10227
    0x82791B50u,  // :10228 XPhysicalAlloc
    0x82791BD8u,  // :10229
    0x82791BE4u,  // :10230
    0x82791BE8u,  // :10231 XPhysicalFree
    0x82791BF8u,  // :10232
    0x82792EE0u,  // :10280
    0x827930E0u,  // :10281 XMemAlloc
    0x82793178u,  // :10282
};
uint32_t FunctionOfTest(uint32_t a) { return doa4::rb::FunctionContaining(kStarts, std::size(kStarts), a); }

void TestPhysical() {
  Group("physical (PhysicalOwner)");
  // Return addresses from the generated code: 82791BAC (sub_82791B50 after its MmAllocatePhysicalMemoryEx, .45),
  // 82404E5C (sub_82404E20's first call of it, .9:68654), 82793134 (XMemAlloc's physical path, .45:36104),
  // 823FC344 (sub_823FC310's, .9:48477), 823BAB58 (sub_823BAAA8's, .7).
  const uint32_t a[] = {0x82791BACu, 0x82404E5Cu};
  Check("[inside B50, inside 82404E20] gives 82404E20 (NOT 82791B50: chain[0] never decides)",
        doa4::rb::PhysicalOwner(a, 2, &FunctionOfTest) == 0x82404E20u);
  const uint32_t b[] = {0x82791BACu, 0x82793134u, 0x823FC344u};
  Check("[inside B50, inside XMemAlloc, inside 823FC310] gives 823FC310 (XMemAlloc skipped as an allocator)",
        doa4::rb::PhysicalOwner(b, 3, &FunctionOfTest) == 0x823FC310u);
  const uint32_t c[] = {0x82791BACu, 0x823BAB58u};
  Check("[inside B50, inside 823BAAA8] gives 823BAAA8 (OUT at DecideMem)",
        doa4::rb::PhysicalOwner(c, 2, &FunctionOfTest) == 0x823BAAA8u);
  const uint32_t d[] = {0x82791BACu};
  Check("[inside B50 only] gives 0", doa4::rb::PhysicalOwner(d, 1, &FunctionOfTest) == 0);
  Check("an empty chain gives 0", doa4::rb::PhysicalOwner(d, 0, &FunctionOfTest) == 0);
  Check("a null FunctionOf gives 0", doa4::rb::PhysicalOwner(a, 2, nullptr) == 0);
  const uint32_t e[] = {0x82791BF0u, 0x82404E5Cu};
  Check("[inside BE8 (XPhysicalFree), inside 82404E20] gives 82404E20",
        doa4::rb::PhysicalOwner(e, 2, &FunctionOfTest) == 0x82404E20u);
  const uint32_t f[] = {0x82791BACu, 0x82405174u};
  const uint32_t g[] = {0x82791BACu, 0x82404E1Cu};
  Check("just outside 82404E20 (82405174, 82404E1C) gives 82405170 / 82404CC0, so DecideMem gives kNone",
        doa4::rb::PhysicalOwner(f, 2, &FunctionOfTest) == 0x82405170u &&
            doa4::rb::PhysicalOwner(g, 2, &FunctionOfTest) == 0x82404CC0u &&
            DecideMem(Ev(3, 0xA0000000u, 0x10000u, Tick()), OwnerResult{Owner::kGame, 0x82405170u}, false, false) ==
                ListAction::kNone);
  const uint32_t i[] = {0x82791BACu, 0x823FC374u};
  const uint32_t j[] = {0x82791BACu, 0x823FC30Cu};
  Check("just outside 823FC310 (823FC374, 823FC30C) gives 823FC370 / 823FC280",
        doa4::rb::PhysicalOwner(i, 2, &FunctionOfTest) == 0x823FC370u &&
            doa4::rb::PhysicalOwner(j, 2, &FunctionOfTest) == 0x823FC280u);
}

// ---- group mem: ListState::OnMem (J4's intersection, J6's tables and order) ----------------------------------------
void TestMem() {
  Group("mem (ListState::OnMem)");
  ListState s(kOps);
  Reset(&s);
  const uint32_t A = 0x40000000u;  // 16 pages
  Check("op 1 game outside a heap call: kWatch",
        s.OnMem(Ev(1, A, 0x10000u, Tick()), kGameOwner, false, false) == ListAction::kWatch);
  Check("  Watch(0x40000, 16) called once", g_calls.size() == 1 && g_calls[0].kind == 'W' &&
                                                 g_calls[0].first == 0x40000u && g_calls[0].count == 16u);
  Check("  J6: Watch made BEFORE the range was in the table", g_calls.size() == 1 && !g_calls[0].listed_at_call);
  Check("  the range is in the regions table afterwards, not in the physical one",
        s.Regions().Contains(A) && s.Regions().Contains(A + 0xFFFFu) && !s.Regions().Contains(A + 0x10000u) &&
            !s.Physical().Contains(A));
  Reset(&s);
  Check("op 1 library: kNone, no call", s.OnMem(Ev(1, 0x41000000u, 0x1000u, Tick()), kLibraryOwner, false, false) ==
                                            ListAction::kNone && g_calls.empty() && !s.Regions().Contains(0x41000000u));
  Check("op 1 game INSIDE a heap call: kNone, no call",
        s.OnMem(Ev(1, 0x42000000u, 0x1000u, Tick()), kGameOwner, true, false) == ListAction::kNone && g_calls.empty() &&
            !s.Regions().Contains(0x42000000u));
  // A decommit of part of the region: only those pages.
  Reset(&s);
  Check("op 2 of pages 4-7 of the region: kUnwatch",
        s.OnMem(Ev(2, A + 0x4000u, 0x4000u, Tick()), kUnknownOwner, false, false) == ListAction::kUnwatch);
  Check("  Unwatch(0x40004, 4) once", g_calls.size() == 1 && g_calls[0].kind == 'U' && g_calls[0].first == 0x40004u &&
                                          g_calls[0].count == 4u);
  Check("  J6: Unwatch made AFTER the range left the table", g_calls.size() == 1 && !g_calls[0].listed_at_call);
  Check("  table: pages 0-3 and 8-15 left, 4-7 gone", s.Regions().Contains(A) && s.Regions().Contains(A + 0x3FFFu) &&
                                                         !s.Regions().Contains(A + 0x4000u) &&
                                                         !s.Regions().Contains(A + 0x7FFFu) &&
                                                         s.Regions().Contains(A + 0x8000u));
  // A release wider than what is listed: the intersection only (two parts), never the whole event range.
  Reset(&s);
  Check("op 2 of [A - 2 pages, A + 20 pages): kUnwatch",
        s.OnMem(Ev(2, A - 0x2000u, 0x16000u, Tick()), kUnknownOwner, false, false) == ListAction::kUnwatch);
  Check("  Unwatch(0x40000, 4) and Unwatch(0x40008, 8): the listed parts only (NOT (0x3FFFE, 22))",
        g_calls.size() == 2 && g_calls[0].kind == 'U' && g_calls[0].first == 0x40000u && g_calls[0].count == 4u &&
            g_calls[1].kind == 'U' && g_calls[1].first == 0x40008u && g_calls[1].count == 8u);
  Check("  J6: each Unwatch made after its part left the table",
        g_calls.size() == 2 && !g_calls[0].listed_at_call && !g_calls[1].listed_at_call);
  Check("  the regions table is empty", s.Regions().Snapshot()->empty());
  Reset(&s);
  Check("op 2 of a range not listed: kNone, no call",
        s.OnMem(Ev(2, A, 0x10000u, Tick()), kUnknownOwner, false, false) == ListAction::kNone && g_calls.empty());
  // A release inside a heap call is T12's even when it meets a listed range.
  s.OnMem(Ev(1, A, 0x2000u, Tick()), kGameOwner, false, false);
  Reset(&s);
  Check("op 2 inside a heap call over a listed range: kNone, no call, the range stays listed",
        s.OnMem(Ev(2, A, 0x2000u, Tick()), kUnknownOwner, true, false) == ListAction::kNone && g_calls.empty() &&
            s.Regions().Contains(A));
  // Physical: ops 3 and 4 use the physical table; the families do not mix.
  const uint32_t P = 0xA0100000u;  // 64 KiB
  Reset(&s);
  Check("op 3 owner 82404E20: kWatch, Watch(0xA0100, 16), in the physical table only",
        s.OnMem(Ev(3, P, 0x10000u, Tick()), OwnerResult{Owner::kUnknown, 0x82404E20u}, false, false) == ListAction::kWatch &&
            g_calls.size() == 1 && g_calls[0].kind == 'W' && g_calls[0].first == 0xA0100u &&
            g_calls[0].count == 16u && !g_calls[0].listed_at_call && s.Physical().Contains(P) &&
            !s.Regions().Contains(P));
  Reset(&s);
  Check("op 3 owner 823BAAA8: kNone, no call", s.OnMem(Ev(3, 0xA0200000u, 0x10000u, Tick()),
                                                       OwnerResult{Owner::kGame, 0x823BAAA8u}, false, false) ==
                                                   ListAction::kNone && g_calls.empty());
  Reset(&s);
  Check("op 2 (virtual family) over the physical block: kNone, no call, the block stays listed",
        s.OnMem(Ev(2, P, 0x10000u, Tick()), kUnknownOwner, false, false) == ListAction::kNone && g_calls.empty() &&
            s.Physical().Contains(P));
  Check("op 4 (physical family) over the virtual region A: kNone, no call",
        s.OnMem(Ev(4, A, 0x2000u, Tick()), kUnknownOwner, false, false) == ListAction::kNone && g_calls.empty() &&
            s.Regions().Contains(A));
  Check("op 4 of the block: kUnwatch, Unwatch(0xA0100, 16) after it left the table",
        s.OnMem(Ev(4, P, 0x10000u, Tick()), kUnknownOwner, false, false) == ListAction::kUnwatch && g_calls.size() == 1 &&
            g_calls[0].kind == 'U' && g_calls[0].first == 0xA0100u && g_calls[0].count == 16u &&
            !g_calls[0].listed_at_call && !s.Physical().Contains(P));
  Reset(&s);
  Check("op 4 of a block not listed: kNone, no call",
        s.OnMem(Ev(4, P, 0x10000u, Tick()), kUnknownOwner, false, false) == ListAction::kNone && g_calls.empty());
  const doa4::rb::ListCounts lc = s.Counts();
  Check("Counts: 2 region pages (A's first two), 0 physical", lc.region_pages == 2u && lc.physical_pages == 0u);
}

// ---- group threads: ListState::OnThreadCreated (J8) -------------------------------------------------------------------
void TestThreads() {
  Group("threads (ListState::OnThreadCreated)");
  ListState s(kOps);
  Reset(&s);
  const uint32_t lo = 0x70010000u, hi = 0x70040000u;  // 48 pages
  Check("kind 1: kWatched, Watch(0x70010, 48)",
        s.OnThreadCreated(1, lo, hi, true) == StackResult::kWatched && g_calls.size() == 1 && g_calls[0].kind == 'W' &&
            g_calls[0].first == 0x70010u && g_calls[0].count == 48u);
  Reset(&s);
  Check("kind 0 (unlisted, a host thread's start 0): kIgnored, no call",
        s.OnThreadCreated(0, lo, hi, true) == StackResult::kIgnored && g_calls.empty());
  Check("kind 2 (idle at the cut): kIgnored, no call",
        s.OnThreadCreated(2, lo, hi, true) == StackResult::kIgnored && g_calls.empty());
  Check("kind 3 (free running): kIgnored, no call",
        s.OnThreadCreated(3, lo, hi, true) == StackResult::kIgnored && g_calls.empty());
  Check("kind 1, lo not page aligned: kMisaligned, no call",
        s.OnThreadCreated(1, lo + 0x10u, hi, true) == StackResult::kMisaligned && g_calls.empty());
  Check("kind 1, hi not page aligned: kMisaligned, no call",
        s.OnThreadCreated(1, lo, hi - 4u, true) == StackResult::kMisaligned && g_calls.empty());
  Check("kind 1, lo == hi: kMisaligned, no call", s.OnThreadCreated(1, lo, lo, true) == StackResult::kMisaligned &&
                                                     g_calls.empty());
  const doa4::rb::ListCounts lc = s.Counts();
  Check("Counts: 1 thread watched, 48 stack pages, 3 misaligned",
        lc.threads_watched == 1u && lc.thread_stack_pages == 48u && lc.misaligned == 3u);
}

// ---- group ended: ListState::OnThreadEnded, Drain, and the drain at OnThreadCreated / OnMem / OnFiberCreated (J9) -----
void TestEnded() {
  Group("ended (ListState::OnThreadEnded, Drain)");
  {
    ListState s(kOps);
    Reset(&s);
    const uint32_t ylo = 0x70100000u, yhi = 0x70130000u;
    s.OnThreadCreated(1, ylo, yhi, true);
    g_calls.clear();
    Check("an ended kind-1 thread: kQueued", s.OnThreadEnded(1, ylo, yhi) == StackResult::kQueued);
    Check("  the ended event called neither Watch nor Unwatch", g_calls.empty());
    Check("  its stack is still watched until a drain", ModelHas(0x70100u, 0x30u));
    Check("an ended kind-2 thread: kIgnored, nothing queued, no call",
          s.OnThreadEnded(2, 0x70200000u, 0x70210000u) == StackResult::kIgnored && g_calls.empty() &&
              s.Counts().end_queued == 1u);
    Check("an ended kind-1 thread with a misaligned range: kMisaligned, nothing queued, no call",
          s.OnThreadEnded(1, 0x70300010u, 0x70310000u) == StackResult::kMisaligned && g_calls.empty() &&
              s.Counts().end_queued == 1u);
    Check("Drain: 1 entry, Unwatch(0x70100, 0x30)", s.Drain() == 1u && g_calls.size() == 1 && g_calls[0].kind == 'U' &&
                                                        g_calls[0].first == 0x70100u && g_calls[0].count == 0x30u);
    Check("  a second Drain unwatches nothing again", s.Drain() == 0u && g_calls.size() == 1);
    Check("  Counts: 1 queued, 1 drained, 0 stack pages, no overflow",
          s.Counts().end_queued == 1u && s.Counts().end_drained == 1u && s.Counts().thread_stack_pages == 0u &&
              !s.Counts().end_overflow);
  }
  {
    // end(Y), then create(X) on Y's range: the drain comes first, so X's stack stays watched.
    ListState s(kOps);
    Reset(&s);
    const uint32_t lo = 0x70400000u, hi = 0x70420000u;
    s.OnThreadCreated(1, lo, hi, true);  // Y
    s.OnThreadEnded(1, lo, hi);
    g_calls.clear();
    Check("end(Y) then create(X) on Y's range: kWatched", s.OnThreadCreated(1, lo, hi, true) == StackResult::kWatched);
    Check("  the drain's Unwatch(Y) came BEFORE the Watch(X)", g_calls.size() == 2 && g_calls[0].kind == 'U' &&
                                                                    g_calls[1].kind == 'W' &&
                                                                    g_calls[1].first == 0x70400u);
    Check("  X's stack is watched afterwards", ModelHas(0x70400u, 0x20u));
    Check("  a later Drain unwatches nothing", s.Drain() == 0u && ModelHas(0x70400u, 0x20u));
  }
  {
    // The same through OnMem and OnFiberCreated (both drain first when asked) and NOT when not asked.
    ListState s(kOps);
    Reset(&s);
    s.OnThreadCreated(1, 0x70500000u, 0x70510000u, true);
    s.OnThreadEnded(1, 0x70500000u, 0x70510000u);
    g_calls.clear();
    s.OnThreadCreated(1, 0x70600000u, 0x70610000u, false);
    Check("create with drain = false: no Unwatch made", CountKind('U') == 0);
    s.OnMem(Ev(1, 0x40000000u, 0x1000u, Tick()), kGameOwner, false, true);
    Check("OnMem with drain = true: the queued stack unwatched before the Watch",
          g_calls.size() == 3 && g_calls[1].kind == 'U' && g_calls[1].first == 0x70500u && g_calls[2].kind == 'W' &&
              g_calls[2].first == 0x40000u);
    s.OnThreadEnded(1, 0x70600000u, 0x70610000u);
    g_calls.clear();
    s.OnFiberCreated(0x70600000u, 0x70608000u, true);
    Check("OnFiberCreated with drain = true: Unwatch(the ended stack) before Watch(the fiber's)",
          g_calls.size() == 2 && g_calls[0].kind == 'U' && g_calls[0].first == 0x70600u && g_calls[1].kind == 'W' &&
              g_calls[1].first == 0x70600u && ModelHas(0x70600u, 8u));
  }
  {
    // A full queue: the overflow flag, nothing already queued dropped, the refused stack stays watched.
    ListState s(kOps, 2);
    Reset(&s);
    s.OnThreadCreated(1, 0x70700000u, 0x70710000u, true);
    s.OnThreadCreated(1, 0x70800000u, 0x70810000u, true);
    s.OnThreadCreated(1, 0x70900000u, 0x70910000u, true);
    g_calls.clear();
    const StackResult r1 = s.OnThreadEnded(1, 0x70700000u, 0x70710000u);
    const StackResult r2 = s.OnThreadEnded(1, 0x70800000u, 0x70810000u);
    Check("capacity 2: two ends kQueued, overflow flag still clear",
          r1 == StackResult::kQueued && r2 == StackResult::kQueued && !s.Counts().end_overflow);
    const StackResult r3 = s.OnThreadEnded(1, 0x70900000u, 0x70910000u);
    Check("  the third end: kFull, the overflow flag set, no call", r3 == StackResult::kFull &&
                                                                         s.Counts().end_overflow && g_calls.empty());
    Check("  Drain unwatches both queued stacks (none dropped), in push order",
          s.Drain() == 2u && g_calls.size() == 2 && g_calls[0].first == 0x70700u && g_calls[1].first == 0x70800u);
    Check("  the third stack stays watched (an over-save)", ModelHas(0x70900u, 0x10u) &&
                                                               ModelHasNone(0x70700u, 0x10u));
    Check("  a fourth end after the drain is still kFull (the queue is never reused)",
          s.OnThreadEnded(1, 0x70A00000u, 0x70A10000u) == StackResult::kFull);
  }
  {
    // One drainer at a time: a Drain called from inside a drain's Unwatch returns 0 and unwatches nothing.
    ListState s(kOps);
    Reset(&s);
    s.OnThreadCreated(1, 0x70B00000u, 0x70B10000u, true);
    s.OnThreadCreated(1, 0x70C00000u, 0x70C10000u, true);
    s.OnThreadEnded(1, 0x70B00000u, 0x70B10000u);
    s.OnThreadEnded(1, 0x70C00000u, 0x70C10000u);
    g_calls.clear();
    g_reenter = &s;
    const size_t drained = s.Drain();
    g_reenter = nullptr;
    Check("a drain inside a drain: the inner calls return 0 at once, the outer drains both, each once",
          drained == 2u && g_reenter_results.size() == 2 && g_reenter_results[0] == 0u && g_reenter_results[1] == 0u &&
              CountKind('U') == 2);
  }
}

// ---- group fibers: ListState::OnFiberCreated / OnFiberDeleted (J12) ---------------------------------------------------
void TestFibers() {
  Group("fibers (ListState::OnFiberCreated, OnFiberDeleted)");
  ListState s(kOps);
  Reset(&s);
  const uint32_t lo = 0x703B0000u, hi = 0x703B8000u;  // 32 KiB, as CreateFiber's one caller asks
  Check("created: kWatched, Watch(0x703B0, 8)", s.OnFiberCreated(lo, hi, true) == StackResult::kWatched &&
                                                   g_calls.size() == 1 && g_calls[0].kind == 'W' &&
                                                   g_calls[0].first == 0x703B0u && g_calls[0].count == 8u);
  Check("  Counts: 1 fiber, 8 pages; the fibers' table holds it; Watch made before it was listed",
        s.Counts().fibers_watched == 1u && s.Counts().fiber_stack_pages == 8u && s.Fibers().Contains(lo) &&
            g_calls.size() == 1 && !g_calls[0].listed_at_call);
  g_calls.clear();
  Check("deleted: kUnwatched, Unwatch(0x703B0, 8) at once, after it left the fibers' table",
        s.OnFiberDeleted(lo, hi) == StackResult::kUnwatched && g_calls.size() == 1 && g_calls[0].kind == 'U' &&
            g_calls[0].first == 0x703B0u && g_calls[0].count == 8u && !g_calls[0].listed_at_call &&
            !s.Fibers().Contains(lo));
  Check("  Counts: 0 fiber pages", s.Counts().fiber_stack_pages == 0u);
  g_calls.clear();
  Check("deleted again (or a record ConvertThreadToFiber made: a range never created here): kIgnored, no call",
        s.OnFiberDeleted(lo, hi) == StackResult::kIgnored && g_calls.empty() &&
            s.OnFiberDeleted(0x70020000u, 0x70050000u) == StackResult::kIgnored && g_calls.empty());
  g_calls.clear();
  Check("created with a misaligned low: kMisaligned, no call",
        s.OnFiberCreated(lo + 4u, hi, true) == StackResult::kMisaligned && g_calls.empty());
  Check("deleted with a misaligned top: kMisaligned, no call",
        s.OnFiberDeleted(lo, hi + 8u) == StackResult::kMisaligned && g_calls.empty());
}

// ---- group wait: ListState::DrainWaiting through OnThreadCreated / OnFiberCreated (J18, ledger R151) -----------------
// Two real threads. Thread 1 is a drain stalled between reading ended stack Y's entry and its Unwatch (the fake
// Unwatch of Y's first page blocks on a latch). Thread 2 then creates X on Y's range. Right: X's Watch waits for the
// stalled drain to end, so the late Unwatch of Y can never follow X's Watch. The likeliest wrong version (the loser
// skips, BASE bd64fad): X's Watch at once, then Y's late Unwatch takes X's pages out.
struct RaceResult {
  bool entered = false;          // thread 1 reached the blocking Unwatch
  bool watched_early = false;    // X's Watch was made while the latch was still closed (seen by main before release)
  bool probe_seen = false;       // X's Watch was made at all
  bool latch_open_at_watch = false;
  bool x_watched = false;        // X's pages in the model (after both threads, or at thread 2's return for a timeout)
  bool x_watched_after = false;  // X's pages in the model after both threads (the stalled drain's late Unwatch done)
  uint32_t timeouts = 0;
  StackResult result = StackResult::kIgnored;
};

RaceResult Race(bool fiber, std::chrono::nanoseconds bound, bool release) {
  RaceResult out;
  ListState s(kOps);
  Reset(&s);
  s.SetDrainWaitBound(bound);
  const uint32_t lo = 0x70D00000u, hi = 0x70D10000u, xhi = fiber ? 0x70D08000u : hi;
  s.OnThreadCreated(1, lo, hi, false);  // Y
  s.OnThreadEnded(1, lo, hi);
  Tick();  // Y's stack released (FreeStack takes a stamp)
  Tick();  // X's stack allocated on Y's range (AllocRange takes a stamp)
  g_latch_open = false;
  g_entered = false;
  g_probe_seen = false;
  g_probe_latch_open = false;
  g_block_page = lo >> 12;
  g_probe_page = lo >> 12;
  std::thread t1([&s] { s.Drain(); });
  out.entered = WaitFor(g_entered, std::chrono::milliseconds(5000));
  std::atomic<bool> t2_started{false}, t2_done{false};
  std::thread t2([&] {
    t2_started = true;
    out.result = fiber ? s.OnFiberCreated(lo, xhi, true) : s.OnThreadCreated(1, lo, hi, true);
    t2_done = true;
  });
  WaitFor(t2_started, std::chrono::milliseconds(5000));
  if (release) {
    std::this_thread::sleep_for(std::chrono::milliseconds(30));  // thread 2 is inside its creation call by now
    out.watched_early = g_probe_seen.load();
    g_latch_open = true;
    t1.join();
    t2.join();
    std::lock_guard<std::mutex> lock(g_fake_mu);
    out.x_watched = ModelHas(lo >> 12, (xhi - lo) >> 12);
  } else {
    WaitFor(t2_done, std::chrono::milliseconds(5000));  // the bound ends thread 2's wait; the latch stays closed
    t2.join();
    {
      std::lock_guard<std::mutex> lock(g_fake_mu);
      out.x_watched = ModelHas(lo >> 12, (xhi - lo) >> 12);
    }
    out.watched_early = g_probe_seen.load() && !g_probe_latch_open.load();
    g_latch_open = true;
    t1.join();
  }
  {
    std::lock_guard<std::mutex> lock(g_fake_mu);
    out.x_watched_after = ModelHas(lo >> 12, (xhi - lo) >> 12);
  }
  out.probe_seen = g_probe_seen.load();
  out.latch_open_at_watch = g_probe_latch_open.load();
  out.timeouts = s.Counts().drain_wait_timeouts;
  g_block_page = 0;
  g_probe_page = 0;
  g_latch_open = true;
  return out;
}

void TestWait() {
  Group("wait (ListState::DrainWaiting via OnThreadCreated, OnFiberCreated)");
  {
    const RaceResult r = Race(false, std::chrono::seconds(2), true);
    Check("precondition: thread 1's drain is stalled inside Y's Unwatch", r.entered);
    Check("created(X) on Y's range: no Watch of X while the stalled drain runs (NOT at once, as a skipping loser)",
          !r.watched_early);
    Check("  X's Watch made after the latch opened (after Y's late Unwatch)", r.probe_seen && r.latch_open_at_watch);
    Check("  after both threads: X's stack is watched, kWatched, no timeout counted",
          r.x_watched && r.result == StackResult::kWatched && r.timeouts == 0);
  }
  {
    const RaceResult r = Race(true, std::chrono::seconds(2), true);
    Check("created fiber on Y's range: Watch only after the stalled drain ended, then watched, no timeout",
          r.entered && !r.watched_early && r.probe_seen && r.latch_open_at_watch && r.x_watched &&
              r.result == StackResult::kWatched && r.timeouts == 0);
  }
  {
    const RaceResult r = Race(false, std::chrono::milliseconds(5), false);
    Check("timeout: the latch never opens, bound 5 ms: created(X) returns kWatched with drain_wait_timeouts == 1",
          r.entered && r.result == StackResult::kWatched && r.timeouts == 1);
    Check("  timeout: X watched when created(X) returned (it proceeded without the drain)", r.x_watched);
    Check("(i) P2 (R155 M2): the stalled drain then ends with Y's late Unwatch: X STAYS watched (its Watch is newer than "
          "Y's entry; NOT cleared, as without stamps or with the creation's Watch at stamp 0)",
          r.x_watched_after);
  }
  {
    // The other drainers keep skipping: OnMem with drain = true returns at once while a drain is stalled.
    ListState s(kOps);
    Reset(&s);
    s.SetDrainWaitBound(std::chrono::seconds(2));
    s.OnThreadCreated(1, 0x70E00000u, 0x70E10000u, false);
    s.OnThreadEnded(1, 0x70E00000u, 0x70E10000u);
    g_latch_open = false;
    g_entered = false;
    g_block_page = 0x70E00u;
    std::thread t1([&s] { s.Drain(); });
    const bool entered = WaitFor(g_entered, std::chrono::milliseconds(5000));
    const auto t0 = std::chrono::steady_clock::now();
    const ListAction a = s.OnMem(Ev(1, 0x40000000u, 0x1000u, Tick()), kGameOwner, false, true);
    const auto took = std::chrono::steady_clock::now() - t0;
    g_latch_open = true;
    t1.join();
    g_block_page = 0;
    Check("OnMem (drain = true) during a stalled drain: kWatch at once (< 500 ms), no wait, no timeout counted",
          entered && a == ListAction::kWatch && took < std::chrono::milliseconds(500) &&
              s.Counts().drain_wait_timeouts == 0);
  }
}

// ---- group order: the stamps through OnMem, the end queue and the fiber hooks (T11 fix 2, R158; tests (g)-(l)) ------
// Each sequence is the review's probe (rv_probe.cpp P1-P4) or a case R158 names, with the stamps the SDK gives: Tick()
// for each change of allocation state (an allocation, a release), the creations' reads through FakeCurrentSeq. The
// fake page log has the SDK's strict rule (see the fakes), so "watched" below is what the real log would answer.
ListState* g_l_state = nullptr;

uint64_t SpanSeqAt(const doa4::rb::SpanTable& t, uint32_t a) {
  for (const doa4::rb::Span& sp : *t.Snapshot()) {
    if (a >= sp.lo && uint64_t(a) < sp.hi) return sp.seq;
  }
  return 0;
}

void TestOrder() {
  Group("order (stamps: OnMem, OnThreadEnded, Drain, OnFiberDeleted)");
  {
    // (g) P4: T1's region R; T1 releases it (s1) and T2 reserves it again (t2), T2's op 1 delivered first.
    ListState s(kOps);
    Reset(&s);
    const uint32_t R = 0x40400000u;  // 16 pages
    const uint64_t t1 = Tick();
    s.OnMem(Ev(1, R, 0x10000u, t1), kGameOwner, false, false);
    const uint64_t s1 = Tick();
    const uint64_t t2 = Tick();
    s.OnMem(Ev(1, R, 0x10000u, t2), kGameOwner, false, false);
    Check("(g) fixture: T2's op 1 watched R at t2 and listed it at t2 (over T1's part at t1)",
          StampOf(R >> 12) == t2 && SpanSeqAt(s.Regions(), R) == t2 && g_calls.size() == 2 && g_calls[1].seq == t2);
    g_calls.clear();
    const ListAction a = s.OnMem(Ev(2, R, 0x10000u, s1), kUnknownOwner, false, false);
    Check("(g) P4: T1's late op 2 (s1 < t2): kNone, no Unwatch (NOT kUnwatch of T2's region, as without stamps)",
          a == ListAction::kNone && CountKind('U') == 0);
    Check("(g)   T2's region stays listed (at t2) and watched (stamp t2)",
          s.Regions().Contains(R) && s.Regions().Contains(R + 0xFFFFu) && SpanSeqAt(s.Regions(), R) == t2 &&
              ModelHas(R >> 12, 16) && StampOf(R >> 12) == t2);
  }
  {
    // (g) across parts (review I1): T1's region R released (s1), a kind-1 thread X then gets a stack on R's pages (a
    // top-down reservation's range reused: M3's shape), and T1's late op 2 arrives. The region is T1's and leaves; the
    // Unwatch at s1 must leave X's newer watch.
    ListState s(kOps);
    Reset(&s);
    const uint32_t R = 0x70F00000u;  // 16 pages
    s.OnMem(Ev(1, R, 0x10000u, Tick()), kGameOwner, false, false);
    const uint64_t s1 = Tick();
    Tick();  // X's stack allocated there
    s.OnThreadCreated(1, R, R + 0x10000u, false);
    const uint64_t x = FakeCurrentSeq();
    g_calls.clear();
    const ListAction a = s.OnMem(Ev(2, R, 0x10000u, s1), kUnknownOwner, false, false);
    Check("(g) across parts: the late op 2 removes T1's region (listed below s1) and Unwatches it at s1",
          a == ListAction::kUnwatch && !s.Regions().Contains(R) && g_calls.size() == 1 && g_calls[0].kind == 'U' &&
              g_calls[0].first == (R >> 12) && g_calls[0].count == 16u && g_calls[0].seq == s1);
    Check("(g)   thread X's stack on those pages stays watched at its own stamp (NOT cleared, as an Unwatch without the "
          "event's stamp would)",
          x > s1 && ModelHas(R >> 12, 16) && StampOf(R >> 12) == x && g_skipped == 16u);
  }
  {
    // (h) P1 (review M1): A's push claims slot 0 and is preempted before its write; B's push fills slot 1; B's stack
    // is released and X is created on it.
    ListState s(kOps);
    Reset(&s);
    const uint32_t alo = 0x71000000u, ahi = 0x71010000u, blo = 0x71100000u, bhi = 0x71110000u;
    s.OnThreadCreated(1, alo, ahi, false);
    s.OnThreadCreated(1, blo, bhi, false);
    const uint64_t claim = s.ClaimEndSlotForTest();
    Check("(h) fixture: A's claim is slot 0 and B's push then queues", claim == 0u &&
                                                                         s.OnThreadEnded(1, blo, bhi) ==
                                                                             StackResult::kQueued);
    Tick();  // B's stack released
    Tick();  // X's stack allocated on B's range
    g_calls.clear();
    s.OnThreadCreated(1, blo, bhi, true);
    Check("(h) P1: X's creation drains B's entry PAST A's claimed slot (1 drained; NOT 0, as a drain stopping at the "
          "first slot still being written)",
          s.Counts().end_drained == 1u && g_calls.size() == 2 && g_calls[0].kind == 'U' &&
              g_calls[0].first == (blo >> 12) && g_calls[1].kind == 'W' && g_calls[1].first == (blo >> 12));
    Check("(h)   X's stack is watched; A's stack is still watched (its entry is not written yet)",
          ModelHas(blo >> 12, 16) && ModelHas(alo >> 12, 16));
    Check("(h)   A's push completes: kQueued", s.FillEndSlotForTest(claim, alo, ahi) == StackResult::kQueued);
    g_calls.clear();
    Check("(h)   the next drain drains A's entry, once, and nothing else; X stays watched",
          s.Drain() == 1u && g_calls.size() == 1 && g_calls[0].kind == 'U' && g_calls[0].first == (alo >> 12) &&
              ModelHasNone(alo >> 12, 16) && ModelHas(blo >> 12, 16) && s.Counts().end_drained == 2u);
    Check("(h)   a further drain drains nothing (no slot drained twice)",
          s.Drain() == 0u && s.Counts().end_drained == 2u && g_calls.size() == 1);
  }
  {
    // (j) P3 (review M3): a queued stack range reused by a region (a top-down op 1, newer), then the late drain.
    ListState s(kOps);
    Reset(&s);
    const uint32_t lo = 0x71200000u, hi = 0x71210000u;
    s.OnThreadCreated(1, lo, hi, false);
    s.OnThreadEnded(1, lo, hi);
    Tick();  // the stack released
    const uint64_t t = Tick();
    Check("(j) P3: an op 1 at a newer stamp on the queued stack's range (no drain asked): kWatch at t",
          s.OnMem(Ev(1, lo, hi - lo, t), kGameOwner, false, false) == ListAction::kWatch && CountKind('U') == 0 &&
              StampOf(lo >> 12) == t);
    g_calls.clear();
    Check("(j)   the late drain unwatches the stack's entry (1 drained)",
          s.Drain() == 1u && g_calls.size() == 1 && g_calls[0].kind == 'U' && g_calls[0].first == (lo >> 12));
    Check("(j)   the region stays watched (stamp t) and listed (NOT cleared under a listed region, as without stamps)",
          ModelHas(lo >> 12, 16) && StampOf(lo >> 12) == t && s.Regions().Contains(lo) &&
              s.Regions().Contains(hi - 1u));
  }
  {
    // (k) the "+1" case (ledger R158, observation #0942): a thread ends with no change of allocation state since its
    // creation, so the two reads of the stamp are equal.
    ListState s(kOps);
    Reset(&s);
    const uint32_t lo = 0x71300000u, hi = 0x71308000u;
    s.OnThreadCreated(1, lo, hi, false);
    const uint64_t c = FakeCurrentSeq();
    Check("(k) fixture: the creation watched at the current stamp c", g_calls.size() == 1 && g_calls[0].seq == c);
    s.OnThreadEnded(1, lo, hi);
    g_calls.clear();
    Check("(k) its own end: the entry's stamp is c + 1 and the drain clears its stack (NOT left watched, as an entry "
          "at c would be)",
          s.Drain() == 1u && g_calls.size() == 1 && g_calls[0].seq == c + 1 && ModelHasNone(lo >> 12, 8) &&
              g_skipped == 0u);
  }
  {
    // (l) a fiber delete after a newer owner took part of its range: fiber A's delete reads its stamp, and fiber B is
    // created over A's upper half (on another thread) before the delete removes anything: B's stamp is newer.
    ListState s(kOps);
    Reset(&s);
    g_l_state = &s;
    const uint32_t lo = 0x71400000u, hi = 0x71408000u;  // A: 8 pages; B: [lo + 4 pages, lo + 12 pages)
    s.OnFiberCreated(lo, hi, false);
    const uint64_t c = FakeCurrentSeq();
    Check("(l) fixture: A watched and listed at the current stamp c",
          g_calls.size() == 1 && g_calls[0].seq == c && SpanSeqAt(s.Fibers(), lo) == c);
    g_on_read = [] {
      Tick();
      Tick();
      g_l_state->OnFiberCreated(0x71404000u, 0x7140C000u, false);
    };
    g_calls.clear();
    const StackResult r = s.OnFiberDeleted(lo, hi);
    g_on_read = nullptr;
    Check("(l) fixture: B was created inside the delete, after its read, at a stamp above c + 1",
          g_calls.size() >= 1 && g_calls[0].kind == 'W' && g_calls[0].first == 0x71404u && g_calls[0].seq > c + 1);
    Check("(l) the delete: kUnwatched; only A's older part leaves the fibers' table (NOT B's part, as without stamps)",
          r == StackResult::kUnwatched && !s.Fibers().Contains(lo) && !s.Fibers().Contains(lo + 0x3FFFu) &&
              s.Fibers().Contains(lo + 0x4000u) && s.Fibers().Contains(0x7140BFFFu));
    Check("(l)   one Unwatch, of A's older part only, at c + 1; B's pages stay watched",
          CountKind('U') == 1 && g_calls.back().kind == 'U' && g_calls.back().first == (lo >> 12) &&
              g_calls.back().count == 4u && g_calls.back().seq == c + 1 && ModelHasNone(lo >> 12, 4) &&
              ModelHas(0x71404u, 8));
    g_l_state = nullptr;
  }
  {
    // seq0 (R158-4): the wiring count of events with no stamp.
    ListState s(kOps);
    Reset(&s);
    s.OnMem(Ev(1, 0x41000000u, 0x1000u, Tick()), kLibraryOwner, false, false);
    s.OnMem(Ev(2, 0x41000000u, 0x1000u, 0), kUnknownOwner, false, false);
    s.OnMem(Ev(3, 0xA0300000u, 0x1000u, 0), kUnknownOwner, false, false);
    Check("seq0: the two events with seq 0 are counted, the stamped one is not", s.Counts().seq0_events == 2u);
  }
}

// ---- group skipped: ListCounts::table_skipped, Drain's net thread_stack_pages (T13, R163 Minor 1, ledger R169) ------
// table_skipped counts the pages of the listed parts the stamp filter (OlderOverlapOf) drops from a removal: parts of
// the removal's range listed at a stamp at or above its own (rb_list.cpp CountTableSkipped, called by OnMem ops 2/4 and
// OnFiberDeleted). The drain lowers thread_stack_pages by the pages its Unwatch cleared: the count less the delta of
// WatchOps::unwatch_skipped read around that Unwatch (here the fake page log's g_skipped). Each fixture is built so
// that the right count and its likeliest wrong versions give different numbers; each check names those it excludes.
uint64_t FakeUnwatchSkipped() { return g_skipped; }
const WatchOps kOpsSkip{&FakeWatch, &FakeUnwatch, &FakeWatchMasked, &FakeCurrentSeq, &FakeUnwatchSkipped};
ListState* g_ts_state = nullptr;  // the fiber case's state, for the captureless g_on_read hook

uint64_t TableSkipped(const ListState& s) { return s.Counts().table_skipped; }

void TestSkipped() {
  Group("skipped (ListCounts::table_skipped, Drain's net thread_stack_pages)");
  {
    // op 2: T1's region [R, R + 8 pages) listed at t1; T1 releases it (s); T2 reserves [R + 5, R + 11 pages) at t3,
    // delivered first. T1's late op 2 at s keeps the 5 older pages and drops the 3 of T2's part inside [R, R + 8).
    // Separating input: kept 5, dropped-in-range 3, T2's part whole 6, all overlapped 8 are four different numbers.
    ListState s(kOps);
    Reset(&s);
    const uint32_t R = 0x72000000u;
    const uint64_t t1 = Tick();
    s.OnMem(Ev(1, R, 0x8000u, t1), kGameOwner, false, false);
    const uint64_t sr = Tick();
    const uint64_t t3 = Tick();
    s.OnMem(Ev(1, R + 0x5000u, 0x6000u, t3), kGameOwner, false, false);
    const uint64_t before = TableSkipped(s);
    Check("skipped op 2 fixture: R's first 5 pages listed at t1, the next 6 at t3 > s; nothing counted yet",
          SpanSeqAt(s.Regions(), R) == t1 && SpanSeqAt(s.Regions(), R + 0x4FFFu) == t1 &&
              SpanSeqAt(s.Regions(), R + 0x5000u) == t3 && SpanSeqAt(s.Regions(), R + 0xAFFFu) == t3 && t1 < sr &&
              sr < t3 && before == 0u);
    g_calls.clear();
    const ListAction a = s.OnMem(Ev(2, R, 0x8000u, sr), kUnknownOwner, false, false);
    Check("skipped op 2: kUnwatch of the 5 older pages at s, table_skipped +3 (NOT 0 uncounted, NOT 5 the kept part, "
          "NOT 6 T2's part whole, NOT 8 every overlapped page); the page log skipped none (g_skipped 0)",
          a == ListAction::kUnwatch && g_calls.size() == 1 && g_calls[0].kind == 'U' && g_calls[0].first == (R >> 12) &&
              g_calls[0].count == 5u && g_calls[0].seq == sr && TableSkipped(s) - before == 3u && g_skipped == 0u);
  }
  {
    // op 4: physical block P1 [P, P + 2 pages) listed at a, P2 [P + 2, P + 6 pages) at b. An op 4 at exactly b over
    // both: P1 is older (removed), P2 is at the removal's own stamp ("at or above": dropped, counted). Separating
    // input: the equal stamp (a strict "above" count gives 0); kept 2 vs dropped 4. Then a late op 4 at x (a < x < b)
    // over P2 alone: every part is newer, so kNone and no Unwatch (observation 0945: the page log's count cannot see it).
    ListState s(kOps);
    Reset(&s);
    const uint32_t P = 0xA0500000u;
    const uint64_t ta = Tick();
    s.OnMem(Ev(3, P, 0x2000u, ta), kGameOwner, false, false);
    const uint64_t x = Tick();
    const uint64_t tb = Tick();
    s.OnMem(Ev(3, P + 0x2000u, 0x4000u, tb), kGameOwner, false, false);
    const uint64_t before = TableSkipped(s);
    Check("skipped op 4 fixture: P1 listed at a, P2 at b, a < x < b; nothing counted yet",
          SpanSeqAt(s.Physical(), P) == ta && SpanSeqAt(s.Physical(), P + 0x2000u) == tb && ta < x && x < tb &&
              before == 0u);
    g_calls.clear();
    const ListAction a4 = s.OnMem(Ev(4, P, 0x6000u, tb), kUnknownOwner, false, false);
    Check("skipped op 4 at P2's own stamp: kUnwatch of P1's 2 pages only, table_skipped +4 (NOT 0 as a strict 'above' "
          "compare, NOT 2 the kept part, NOT 6 all)",
          a4 == ListAction::kUnwatch && g_calls.size() == 1 && g_calls[0].kind == 'U' && g_calls[0].first == (P >> 12) &&
              g_calls[0].count == 2u && TableSkipped(s) - before == 4u);
    const uint64_t mid = TableSkipped(s);
    g_calls.clear();
    const ListAction late = s.OnMem(Ev(4, P + 0x2000u, 0x4000u, x), kUnknownOwner, false, false);
    Check("skipped late op 4 below P2's stamp: kNone, no Unwatch, table_skipped +4 (NOT 0 because no Unwatch was "
          "made), g_skipped still 0 (the page log never saw it)",
          late == ListAction::kNone && g_calls.empty() && TableSkipped(s) - mid == 4u && g_skipped == 0u &&
              s.Physical().Contains(P + 0x2000u) && ModelHas((P >> 12) + 2u, 4));
  }
  {
    // OnFiberDeleted: fiber A [lo, lo + 8 pages) listed at c; inside A's delete, after its stamp read (c + 1), fiber B
    // is created over [lo + 5, lo + 12 pages) at c + 2 (group order (l)'s hook). Kept 5 (A's older part), dropped 3
    // (B's part inside A's range), B whole 7, all 8: four different numbers.
    ListState s(kOps);
    Reset(&s);
    g_ts_state = &s;
    const uint32_t lo = 0x72100000u, hi = 0x72108000u;
    s.OnFiberCreated(lo, hi, false);
    const uint64_t c = FakeCurrentSeq();
    const uint64_t before = TableSkipped(s);
    g_on_read = [] {
      Tick();
      Tick();
      g_ts_state->OnFiberCreated(0x72105000u, 0x7210C000u, false);
    };
    g_calls.clear();
    const StackResult r = s.OnFiberDeleted(lo, hi);
    g_on_read = nullptr;
    Check("skipped fiber fixture: B was created inside the delete at a stamp above c + 1; nothing counted before",
          g_calls.size() >= 1 && g_calls[0].kind == 'W' && g_calls[0].first == 0x72105u && g_calls[0].seq > c + 1 &&
              before == 0u);
    Check("skipped fiber delete: kUnwatched, one Unwatch of A's 5 older pages at c + 1, table_skipped +3 (NOT 0 "
          "uncounted, NOT 5 the kept part, NOT 7 B whole, NOT 8 every overlapped page)",
          r == StackResult::kUnwatched && CountKind('U') == 1 && g_calls.back().kind == 'U' &&
              g_calls.back().first == (lo >> 12) && g_calls.back().count == 5u && g_calls.back().seq == c + 1 &&
              TableSkipped(s) - before == 3u);
    g_ts_state = nullptr;
  }
  {
    // The drain with a skip: kind-1 thread X's stack [lo, lo + 8 pages) watched at c and counted (8); X ends (entry at
    // c + 1); its last 3 pages are then reserved by a region at t = c + 2 (newer). The drain's Unwatch at c + 1 clears
    // 5 pages and skips 3. The page log's skip count is a running total (UnwatchSkippedPages): it starts at 20 here, so
    // a drain reading the total instead of the delta differs too. Right: 8 - (23 - 20) = 5 off, 3 left. Wrong: the
    // full count off (0 left), the skip off (5 left), the total read clamped to 8 (8 left).
    ListState s(kOpsSkip);
    Reset(&s);
    g_skipped = 20;  // the page log's earlier skips (a running total, never reset by the drain)
    const uint32_t lo = 0x72200000u, hi = 0x72208000u;
    s.OnThreadCreated(1, lo, hi, false);
    const uint64_t c = FakeCurrentSeq();
    const uint64_t pages_after_create = s.Counts().thread_stack_pages;
    s.OnThreadEnded(1, lo, hi);
    Tick();  // X's stack released
    const uint64_t t = Tick();
    s.OnMem(Ev(1, lo + 0x5000u, 0x3000u, t), kGameOwner, false, false);
    Check("skipped drain fixture: X counted 8 pages at c; its last 3 pages watched again at t = c + 2",
          pages_after_create == 8u && t == c + 2 && StampOf((lo >> 12) + 5u) == t && StampOf(lo >> 12) == c);
    g_calls.clear();
    const size_t drained = s.Drain();
    Check("skipped drain: 1 drained, one Unwatch of 8 pages at c + 1; the page log cleared 5 and skipped 3 "
          "(its total 20 -> 23)",
          drained == 1u && g_calls.size() == 1 && g_calls[0].kind == 'U' && g_calls[0].first == (lo >> 12) &&
              g_calls[0].count == 8u && g_calls[0].seq == c + 1 && g_skipped == 23u && ModelHasNone(lo >> 12, 5) &&
              ModelHas((lo >> 12) + 5u, 3));
    Check("skipped drain: thread_stack_pages 8 -> 3, down by 8 - 3 cleared pages (NOT 0 as subtracting the full count, "
          "NOT 5 as subtracting the skip, NOT 8 as reading the log's total 23 for the delta)",
          s.Counts().thread_stack_pages == 3u);
  }
  {
    // The drain without a skip: nothing newer on the stack, the Unwatch clears all 8 pages, the delta is 0 and the
    // count falls to 0. The log's total is 20 again, so a drain reading the total (clamped to 8) leaves 8 here.
    ListState s(kOpsSkip);
    Reset(&s);
    g_skipped = 20;
    const uint32_t lo = 0x72300000u, hi = 0x72308000u;
    s.OnThreadCreated(1, lo, hi, false);
    const uint64_t pages_after_create = s.Counts().thread_stack_pages;
    s.OnThreadEnded(1, lo, hi);
    g_calls.clear();
    const size_t drained = s.Drain();
    Check("skipped drain, no skip: one Unwatch clears all 8 pages, the log's total stays 20, thread_stack_pages 8 -> 0 "
          "(NOT 8 as reading the total for the delta); table_skipped untouched by the drain",
          pages_after_create == 8u && drained == 1u && g_calls.size() == 1 && g_calls[0].count == 8u &&
              g_skipped == 20u && ModelHasNone(lo >> 12, 8) && s.Counts().thread_stack_pages == 0u &&
              TableSkipped(s) == 0u);
  }
}

// ---- group image-watch: ListState::WatchImage (J3) --------------------------------------------------------------------
std::vector<uint32_t> g_refused_seen;
void Refused(uint32_t page) { g_refused_seen.push_back(page); }

void TestWatchImage() {
  Group("image-watch (ListState::WatchImage)");
  ListState s(kOps);
  Reset(&s);
  const ByteRange rr[] = {{0x10000u, 0x12000u}, {0x13000u, 0x14000u}, {0x15010u, 0x15012u}, {0x16000u, 0x16004u}};
  const ImagePlan plan = doa4::rb::BuildImagePlanFrom(rr, 4, nullptr, 0);
  g_refuse_masked.insert(0x16u);
  g_refused_seen.clear();
  const doa4::rb::ImageCounts c = s.WatchImage(plan, &Refused);
  Check("Watch per whole run: (0x10, 2), (0x13, 1)", CountKind('W') == 2 && g_calls[0].kind == 'W' &&
                                                         g_calls[0].first == 0x10u && g_calls[0].count == 2u &&
                                                         g_calls[1].first == 0x13u && g_calls[1].count == 1u);
  Check("WatchMasked per masked page: 0x15, 0x16", CountKind('M') == 2);
  Check("counts: 2 runs, 3 whole pages, 1 masked, 1 refused (the fake refuses 0x16), refused called with 0x16",
        c.whole_runs == 2u && c.whole_pages == 3u && c.masked_pages == 1u && c.masked_refused == 1u &&
            g_refused_seen.size() == 1 && g_refused_seen[0] == 0x16u);
}

// ---- group bracket: the Sink's other_heap member (J14) over Bracket (rb_bracket.cpp) ---------------------------------
struct SegSink {
  int publish = 0, evict = 0, other = 0;
  std::vector<std::pair<uint8_t, uint32_t>> others;  // (op, heap)
  static void Publish(void* a, const doa4::rb::SpanEvent&, doa4::rb::Why) { static_cast<SegSink*>(a)->publish++; }
  static void Evict(void* a, const doa4::rb::SpanEvent&, uint32_t) { static_cast<SegSink*>(a)->evict++; }
  static void Other(void* a, const doa4::rb::SpanEvent& e, uint32_t heap) {
    auto* s = static_cast<SegSink*>(a);
    s->other++;
    s->others.emplace_back(e.op, heap);
  }
  doa4::rb::Sink sink() {
    doa4::rb::Sink s{&Publish, &Evict, nullptr, nullptr, this};
    s.other_heap = &Other;
    return s;
  }
};

void TestBracketOther() {
  Group("bracket (Bracket::Observe, Bracket::End: Sink::other_heap)");
  constexpr uint32_t kProcess = 0x40000000u, kGame = 0x50000000u;
  {
    SegSink t;
    doa4::rb::Bracket b;
    const doa4::rb::Sink s = t.sink();
    const auto saved = b.Begin(kProcess);
    b.Observe(doa4::rb::SpanEvent{1, 0x40100000u, 0x100000u, Tick()}, kGame, s);
    b.Observe(doa4::rb::SpanEvent{2, 0x40100000u, 0x100000u, Tick()}, kGame, s);
    b.End(saved, kProcess, kGame, s);
    Check("a process-heap call's op 1 and op 2: other_heap twice, at the events, with the process heap",
          t.other == 2 && t.others.size() == 2 && t.others[0] == std::make_pair(uint8_t(1), kProcess) &&
              t.others[1] == std::make_pair(uint8_t(2), kProcess));
    Check("  its op 1 still goes to evict (K19), nothing published", t.evict == 1 && t.publish == 0);
  }
  {
    SegSink t;
    doa4::rb::Bracket b;
    const doa4::rb::Sink s = t.sink();
    const auto saved = b.Begin(kGame);
    b.Observe(doa4::rb::SpanEvent{1, 0x50100000u, 0x100000u, Tick()}, kGame, s);
    b.End(saved, kGame, kGame, s);
    Check("a game-heap call's op 1: published, other_heap not called", t.publish == 1 && t.other == 0);
  }
  {
    SegSink t;
    doa4::rb::Bracket b;
    const doa4::rb::Sink s = t.sink();
    const auto saved = b.Begin(0);  // a create: the heap is not known yet
    b.Observe(doa4::rb::SpanEvent{1, 0x40000000u, 0x100000u, Tick()}, 0, s);
    Check("a create's op 1: kept, other_heap not called yet", t.other == 0);
    b.End(saved, kProcess, 0, s);
    Check("  the create ended as the process heap: other_heap at the outermost end, with the process heap",
          t.other == 1 && t.others.size() == 1 && t.others[0] == std::make_pair(uint8_t(1), kProcess) &&
              t.evict == 1);
  }
  {
    SegSink t;
    doa4::rb::Bracket b;
    const doa4::rb::Sink s = t.sink();
    const auto saved = b.Begin(0);
    b.Observe(doa4::rb::SpanEvent{1, 0x50000000u, 0x100000u, Tick()}, 0, s);
    b.End(saved, kGame, kGame, s);
    Check("a create ended as the game heap: published, other_heap not called", t.publish == 1 && t.other == 0);
  }
  {
    SegSink t;
    doa4::rb::Bracket b;
    const doa4::rb::Sink s = t.sink();
    b.Observe(doa4::rb::SpanEvent{1, 0x60000000u, 0x10000u, Tick()}, kGame, s);
    Check("outside any heap call: evict only, other_heap not called", t.evict == 1 && t.other == 0);
  }
  {
    SegSink t;
    doa4::rb::Bracket b;
    const doa4::rb::Sink s{&SegSink::Publish, &SegSink::Evict, nullptr, nullptr, &t};  // the five-member form
    const auto saved = b.Begin(kProcess);
    b.Observe(doa4::rb::SpanEvent{1, 0x40100000u, 0x100000u, Tick()}, kGame, s);
    b.End(saved, kProcess, kGame, s);
    Check("a Sink made in the five-member form has no other_heap: nothing called, no crash",
          s.other_heap == nullptr && t.other == 0 && t.evict == 1);
  }
}

// ---- group changed: T15g fix 1 F1 (ledger R233): every ListState route that changes a table a load does not rewind
// (or watches / drains a thread stack) sets rb_changed.h's flag; a call that changes nothing leaves it clear ------------
// Flag(): the flag taken (cleared), so each step reads only its own call.
bool Flag() { return doa4::rb::TakeWindowChanged(); }

void TestChanged() {
  Group("changed (rb_changed.h: ListState's Notes)");
  Check("changed: the flag is clear at the group's start", !doa4::rb::PeekWindowChanged());
  ListState s(kOps);
  Reset(&s);
  const uint32_t r = 0x51000000u, ph = 0x52000000u, stk = 0x53000000u, fib = 0x54000000u;
  // OnMem op 1 (regions_): a watch changes the table; another owner's op 1 is kNone.
  Check("changed: OnMem op 1 not the game's (kNone): flag clear",
        s.OnMem(Ev(1, r, 0x2000, Tick()), kLibraryOwner, false, false) == ListAction::kNone && !Flag());
  Check("changed: OnMem op 1 the game's (kWatch): flag set",
        s.OnMem(Ev(1, r, 0x2000, Tick()), kGameOwner, false, false) == ListAction::kWatch && Flag());
  // OnMem op 2 (regions_): an unwatch of the listed range; a release of an unlisted range is kNone.
  Check("changed: OnMem op 2 of an unlisted range (kNone): flag clear",
        s.OnMem(Ev(2, r + 0x100000, 0x1000, Tick()), kUnknownOwner, false, false) == ListAction::kNone && !Flag());
  Check("changed: OnMem op 2 of the listed range (kUnwatch): flag set",
        s.OnMem(Ev(2, r, 0x2000, Tick()), kUnknownOwner, false, false) == ListAction::kUnwatch && Flag());
  // OnMem op 3 / op 4 (physical_).
  const OwnerResult arena{Owner::kUnknown, doa4::rb::kArenaFunction};
  Check("changed: OnMem op 3 of another function (kNone): flag clear",
        s.OnMem(Ev(3, ph, 0x1000, Tick()), kUnknownOwner, false, false) == ListAction::kNone && !Flag());
  Check("changed: OnMem op 3 of the arena (kWatch): flag set",
        s.OnMem(Ev(3, ph, 0x1000, Tick()), arena, false, false) == ListAction::kWatch && Flag());
  Check("changed: OnMem op 4 of the listed range (kUnwatch): flag set",
        s.OnMem(Ev(4, ph, 0x1000, Tick()), kUnknownOwner, false, false) == ListAction::kUnwatch && Flag());
  // OnThreadCreated: a kind-1 stack's watch; kind 0 is ignored.
  Check("changed: OnThreadCreated kind 0 (kIgnored): flag clear",
        s.OnThreadCreated(0, stk, stk + 0x4000, false) == StackResult::kIgnored && !Flag());
  Check("changed: OnThreadCreated kind 1 (kWatched): flag set",
        s.OnThreadCreated(1, stk, stk + 0x4000, false) == StackResult::kWatched && Flag());
  // OnThreadEnded pushes only (no table change, no Note); the drain unwatches (Note); an empty drain changes nothing.
  Check("changed: OnThreadEnded kind 1 (kQueued, a push only): flag clear",
        s.OnThreadEnded(1, stk, stk + 0x4000) == StackResult::kQueued && !Flag());
  Check("changed: Drain of the queued entry (1 drained): flag set", s.Drain() == 1 && Flag());
  Check("changed: Drain of an empty queue (0 drained): flag clear", s.Drain() == 0 && !Flag());
  // OnFiberCreated / OnFiberDeleted (fibers_).
  Check("changed: OnFiberCreated misaligned (kMisaligned): flag clear",
        s.OnFiberCreated(fib + 8, fib + 0x4000, false) == StackResult::kMisaligned && !Flag());
  Check("changed: OnFiberCreated (kWatched): flag set",
        s.OnFiberCreated(fib, fib + 0x4000, false) == StackResult::kWatched && Flag());
  Check("changed: OnFiberDeleted of an unlisted stack (kIgnored): flag clear",
        s.OnFiberDeleted(fib + 0x100000, fib + 0x104000) == StackResult::kIgnored && !Flag());
  Check("changed: OnFiberDeleted of the listed stack (kUnwatched): flag set",
        s.OnFiberDeleted(fib, fib + 0x4000) == StackResult::kUnwatched && Flag());
  Reset(nullptr);
  doa4::rb::TakeWindowChanged();
}

void TestMode2NoWatchStacks() {
  Group("mode2 (watch_stacks=false skips Watch/Unwatch on thread & fiber stacks)");
  ListState s(kOps, doa4::rb::kEndQueueCapacity, /*watch_stacks=*/false);
  Reset(&s);
  doa4::rb::TakeWindowChanged();
  const uint32_t stk = 0x70E00000u;
  const uint32_t fib = 0x70E80000u;
  Check("mode2: OnThreadCreated kind 1 returns kWatched with no Watch call and sets changed flag",
        s.OnThreadCreated(1, stk, stk + 0x4000, false) == StackResult::kWatched && g_calls.empty() &&
            s.Counts().thread_stack_pages == 0u && s.Counts().threads_watched == 0u && doa4::rb::TakeWindowChanged());
  Check("mode2: OnThreadEnded + Drain skips Unwatch and sets changed flag",
        s.OnThreadEnded(1, stk, stk + 0x4000) == StackResult::kQueued && s.Drain() == 1 && g_calls.empty() &&
            doa4::rb::TakeWindowChanged());
  Check("mode2: OnFiberCreated tracks Fibers() with no Watch call and sets changed flag",
        s.OnFiberCreated(fib, fib + 0x8000, false) == StackResult::kWatched && g_calls.empty() &&
            s.Fibers().Contains(fib) && s.Counts().fiber_stack_pages == 8u && s.Counts().fibers_watched == 0u &&
            doa4::rb::TakeWindowChanged());
  Check("mode2: OnFiberDeleted removes from Fibers() with no Unwatch call and sets changed flag",
        s.OnFiberDeleted(fib, fib + 0x8000) == StackResult::kUnwatched && g_calls.empty() &&
            !s.Fibers().Contains(fib) && s.Counts().fiber_stack_pages == 0u && doa4::rb::TakeWindowChanged());
  Reset(nullptr);
}

}  // namespace

int main() {
  TestImage();
  TestDecide();
  TestPhysical();
  TestMem();
  TestThreads();
  TestEnded();
  TestFibers();
  TestWait();
  TestOrder();
  TestSkipped();
  TestWatchImage();
  TestBracketOther();
  doa4::rb::TakeWindowChanged();  // the groups above change the tables (their Notes): changed starts from a clear flag
  TestChanged();
  TestMode2NoWatchStacks();
  const char* kGroups = "image (BuildImagePlan, BuildImagePlanFrom, ImageRanges, ImageHoles),decide (DecideMem),"
                        "physical (PhysicalOwner),mem (ListState::OnMem),threads (ListState::OnThreadCreated),"
                        "ended (ListState::OnThreadEnded, Drain),fibers (ListState::OnFiberCreated, OnFiberDeleted),"
                        "wait (ListState::DrainWaiting via OnThreadCreated, OnFiberCreated),"
                        "order (stamps: OnMem, OnThreadEnded, Drain, OnFiberDeleted),"
                        "skipped (ListCounts::table_skipped, Drain's net thread_stack_pages),"
                        "image-watch (ListState::WatchImage),"
                        "bracket (Bracket::Observe, Bracket::End: Sink::other_heap),"
                        "changed (rb_changed.h: ListState's Notes),"
                        "mode2 (watch_stacks=false skips Watch/Unwatch on thread & fiber stacks)";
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
