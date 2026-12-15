// Host test of the saved list against the SDK's REAL page log (plan T11 Step 1 (c), (d); brief t11-brief.md J10):
// ListState's apply path (event in, DecideMem, Watch / Unwatch / WatchMasked) wired to rex::savestate's Watch,
// Unwatch, WatchMasked, Start, Boundary, Stop and Load on the fake guest space the SDK's own log test uses
// (sdk tests/host/savestate_test_space.h, included from %REXSDK_DIR%, not copied). Built by run_rb_list_log_test.bat
// (the SDK's log sources compiled from %REXSDK_DIR% as its run_savestate_log_test.bat compiles them).
//
// One process, one Enable; five groups on pages of their own, with Stop between them:
//   c: design 6.4's rule: a page allocated (watched) in frame F, written, released (unwatched) in F+2, reused
//      (watched again) in F+3 with new bytes; Load(F+1) gives F+1's bytes.
//   d: membership changes between the hops (observation 0870): page P is listed at F and not at F+2 (released in
//      F+1: it LEAVES the set), page Q is listed at F+2 and not at F (allocated in F+1: it JOINS the set); Load(F+2),
//      then Load(F): P as at F, Q not put back to F (F does not list it).
//   m: one masked image page (the real plan's page 830AD000, the job lock's hole in it) through WatchImage: a store
//      into a hole byte and one into a saved byte; Load keeps the hole byte's live value and restores the saved one.
//   p: (T11 fix 2) the review's P4 and its cross-part form through the real stamped Watch / Unwatch: the newer
//      owner's pages are armed at the next Boundary.
//   q: (T11 fix 2) the "+1" case: a thread's stack unwatched at its own end is not armed at the next Boundary.
// Prints "PASSED: N checks, 0 failures" or "FAILED: N checks, M failures"; exits non-zero on a failure or a group
// that did not run.

#include <rex/memory/map_table.h>
#include <rex/memory/virtual_memory.h>
#include <rex/savestate.h>

#include <array>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <string>

#include "savestate_test_space.h"

#include "../../src/rollback/rb_changed.h"
#include "../../src/rollback/rb_list.h"

namespace {

Space g_space;

uint8_t* Host(uint32_t guest_address) { return HostOf(g_space, guest_address); }

uint8_t MapAt(uint32_t page) {
  uint8_t* const map = ss::Map();
  return map ? std::atomic_ref<uint8_t>(map[page & 0xFFFFFu]).load(std::memory_order_acquire) : 0xEE;
}

// A store as the generated code makes it (the SDK log test's Store32): the map byte test, the miss, the store.
void Store32(uint32_t address, uint32_t value) {
  uint8_t* const map = ss::Map();
  if (map) {
    const uint8_t first = *reinterpret_cast<volatile uint8_t*>(&map[address >> 12]);
    const uint8_t last = *reinterpret_cast<volatile uint8_t*>(&map[(address + 3) >> 12]);
    if (first != 0 || last != 0) rex_savestate_miss(address, 4);
  }
  *reinterpret_cast<volatile uint32_t*>(Host(address)) = value;
}

uint32_t Load32(uint32_t address) { return *reinterpret_cast<volatile uint32_t*>(Host(address)); }

using PageBytes = std::array<uint8_t, 4096>;
PageBytes Snap(uint32_t page) {
  PageBytes bytes;
  std::memcpy(bytes.data(), Host(page << 12), bytes.size());
  return bytes;
}
bool Same(uint32_t page, const PageBytes& bytes) { return std::memcmp(Host(page << 12), bytes.data(), 4096) == 0; }

bool Prepare(uint32_t page, uint8_t seed) {
  if (!CommitPage(Host(page << 12))) return false;
  uint8_t* const host = Host(page << 12);
  for (uint32_t i = 0; i < 4096; i++) host[i] = uint8_t((i * 7u + seed) & 0x7Fu);
  return true;
}

// The real page log behind the list's WatchOps, with its stamps (T11 fix 2). The memory order stamp is a counter of
// this test's own (Tick: a change of allocation state; TestCurrentSeq: the largest so far), passed through the seam's
// current_seq: this runner does not compile the SDK's savestate_observe.cpp (where CurrentMemSeq lives), and the
// pure code reads the stamp only through the seam (ledger R158, part S concern 2).
uint64_t g_seq = 100;
uint64_t Tick() { return ++g_seq; }
uint64_t TestCurrentSeq() { return g_seq; }
void RealWatch(uint32_t first, uint32_t count, uint64_t seq) { ss::Watch(first, count, seq); }
void RealUnwatch(uint32_t first, uint32_t count, uint64_t seq) { ss::Unwatch(first, count, seq); }
bool RealWatchMasked(uint32_t page, const uint8_t* mask, uint64_t seq) {
  return ss::WatchMasked(page, *reinterpret_cast<const uint8_t(*)[512]>(mask), seq);
}
const doa4::rb::WatchOps kRealOps{&RealWatch, &RealUnwatch, &RealWatchMasked, &TestCurrentSeq};

using doa4::rb::ListAction;
using doa4::rb::Owner;
using doa4::rb::OwnerResult;
constexpr OwnerResult kGame{Owner::kGame, 0x82404E20u};
constexpr OwnerResult kNobody{Owner::kUnknown, 0};

// A memory event with its change's stamp (Tick() for a change made now, in program order).
ss::MemEvent Ev(uint8_t op, uint32_t base, uint32_t size, uint64_t seq) {
  return ss::MemEvent{op, base, size, 0, 0, 0, 0, seq};
}

const char* ActionName(ListAction a) {
  return a == ListAction::kWatch ? "kWatch" : a == ListAction::kUnwatch ? "kUnwatch" : "kNone";
}

void ExpectAction(ListAction got, ListAction want, const char* what) {
  CHECK(got == want, "%s: %s, want %s", what, ActionName(got), ActionName(want));
}

void ExpectLoad(uint32_t frame) {
  const ss::LoadResult r = ss::Load(frame);
  CHECK(r == ss::LoadResult::kOk, "Load(%u) = %d, want kOk", unsigned(frame), int(r));
}

// ---- c: allocate in F, release in F+2, reuse in F+3; Load(F+1) --------------------------------------------------------
void RunC(doa4::rb::ListState& list) {
  BeginGroup("c");
  const uint32_t g0 = 0x40200, g1 = 0x40201;
  CHECK(Prepare(g0, 1) && Prepare(g1, 14), "precondition: the pages could not be committed");
  ss::Start(10);
  ss::Boundary(1);  // F
  ExpectAction(list.OnMem(Ev(1, g0 << 12, 0x2000u, Tick()), kGame, false, false), ListAction::kWatch, "F: the game's allocate");
  CHECK(MapAt(g0) == 1 && MapAt(g1) == 1, "F: the allocated pages are not armed (watched while frame F is open)");
  Store32((g0 << 12) + 0x10, 0x80000001u);
  Store32((g1 << 12) + 0x10, 0x80000002u);
  ss::Boundary(2);  // F+1
  const PageBytes f1_g0 = Snap(g0), f1_g1 = Snap(g1);
  Store32((g0 << 12) + 0x10, 0x80000011u);
  ss::Boundary(3);  // F+2
  ExpectAction(list.OnMem(Ev(2, g0 << 12, 0x2000u, Tick()), kNobody, false, false), ListAction::kUnwatch, "F+2: the release");
  CHECK(!list.Regions().Contains(g0 << 12), "F+2: the released range is still in the regions table");
  Store32((g0 << 12) + 0x14, 0x80000021u);
  ss::Boundary(4);  // F+3
  ExpectAction(list.OnMem(Ev(1, g0 << 12, 0x2000u, Tick()), kGame, false, false), ListAction::kWatch, "F+3: the reuse");
  Store32((g0 << 12) + 0x10, 0x80000031u);
  Store32((g1 << 12) + 0x10, 0x80000032u);
  CHECK(Load32((g0 << 12) + 0x10) == 0x80000031u && Load32((g1 << 12) + 0x10) == 0x80000032u,
        "precondition: the reuse's new bytes are not in the pages");
  ExpectLoad(2);  // F+1
  CHECK(Same(g0, f1_g0), "Load(F+1): page 0 (written in F+1, released in F+2, reused in F+3) not as at F+1");
  CHECK(Same(g1, f1_g1), "Load(F+1): page 1 (written in F, reused in F+3) not as at F+1");
  CHECK(Load32((g0 << 12) + 0x10) == 0x80000001u, "Load(F+1): page 0 word 0x10 is %08X, want F+1's 80000001",
        unsigned(Load32((g0 << 12) + 0x10)));
  ss::Stop();
  EndGroup();
}

// ---- d: P leaves the set, Q joins it; Load(F+2), then Load(F) ----------------------------------------------------------
void RunD(doa4::rb::ListState& list) {
  BeginGroup("d");
  const uint32_t p = 0x40300, q = 0x40310;
  CHECK(Prepare(p, 27) && Prepare(q, 40), "precondition: the pages could not be committed");
  ExpectAction(list.OnMem(Ev(1, p << 12, 0x1000u, Tick()), kGame, false, false), ListAction::kWatch, "before F: P allocated");
  ss::Start(10);
  ss::Boundary(10);  // F: lists P, not Q
  const PageBytes f_p = Snap(p), f_q = Snap(q);
  CHECK(MapAt(p) == 1 && MapAt(q) == 0, "F: P armed %u (want 1), Q armed %u (want 0)", unsigned(MapAt(p)),
        unsigned(MapAt(q)));
  Store32((p << 12) + 0x10, 0x80000101u);
  ss::Boundary(11);
  ExpectAction(list.OnMem(Ev(2, p << 12, 0x1000u, Tick()), kNobody, false, false), ListAction::kUnwatch, "F+1: P released");
  ExpectAction(list.OnMem(Ev(1, q << 12, 0x1000u, Tick()), kGame, false, false), ListAction::kWatch, "F+1: Q allocated");
  Store32((p << 12) + 0x14, 0x80000111u);
  Store32((q << 12) + 0x10, 0x80000112u);
  ss::Boundary(12);  // F+2: lists Q, not P
  const PageBytes f2_q = Snap(q);
  Store32((p << 12) + 0x18, 0x80000121u);
  Store32((q << 12) + 0x14, 0x80000122u);
  const PageBytes live_p = Snap(p);
  ExpectLoad(12);  // F+2
  CHECK(Same(q, f2_q), "Load(F+2): Q (joined in F+1) not as at F+2");
  CHECK(Same(p, live_p), "Load(F+2): P (left in F+1; F+2 does not list it) was written");
  ExpectLoad(10);  // F, across the change of membership
  CHECK(Same(p, f_p), "Load(F) after Load(F+2): P (listed at F, not at F+2) not as at F");
  CHECK(Same(q, f2_q), "Load(F) after Load(F+2): Q (listed at F+2, not at F) was written (F does not list it)");
  CHECK(!Same(q, f_q), "precondition: Q's bytes at F equal its bytes at F+2 (the check above could not fail)");
  ss::Stop();
  EndGroup();
}

// ---- m: a masked image page through WatchImage -------------------------------------------------------------------------
void RunM() {
  BeginGroup("m");
  const doa4::rb::ImagePlan full = doa4::rb::BuildImagePlan();
  doa4::rb::ImagePlan one;
  for (const auto& m : full.masked) {
    if (m.first == 0x830ADu) one.masked.push_back(m);
  }
  CHECK(one.masked.size() == 1, "the real plan has no masked page 830AD000 (%zu)", one.masked.size());
  const uint32_t page = 0x830AD;
  CHECK(Prepare(page, 53), "precondition: the page could not be committed");
  doa4::rb::ListState list(kRealOps);
  const doa4::rb::ImageCounts c = list.WatchImage(one);
  CHECK(c.masked_pages == 1 && c.masked_refused == 0 && c.whole_pages == 0, "WatchImage: masked %u refused %u whole %u",
        unsigned(c.masked_pages), unsigned(c.masked_refused), unsigned(c.whole_pages));
  ss::Start(10);
  ss::Boundary(20);
  const uint32_t saved_before = Load32(0x830ADBC0u), hole_before = Load32(0x830ADBCCu);
  CHECK(MapAt(page) == 1, "the masked page is not armed after Boundary");
  Store32(0x830ADBCCu, 0x80000201u);  // the job lock's first word: a hole byte run
  Store32(0x830ADBC0u, 0x80000202u);  // four saved bytes before it
  CHECK(Load32(0x830ADBCCu) != hole_before && Load32(0x830ADBC0u) != saved_before,
        "precondition: the stores did not change the words");
  ss::Boundary(21);
  ExpectLoad(20);
  CHECK(Load32(0x830ADBC0u) == saved_before, "Load: the saved bytes at 830ADBC0 are %08X, want %08X",
        unsigned(Load32(0x830ADBC0u)), unsigned(saved_before));
  CHECK(Load32(0x830ADBCCu) == 0x80000201u, "Load: the hole bytes at 830ADBCC are %08X, want their live 80000201",
        unsigned(Load32(0x830ADBCCu)));
  ss::Stop();
  EndGroup();
}

// ---- p: the review's P4 through the real log, and its cross-part form (T11 fix 2, brief test (p)) --------------------
// R: T1's region released (s1), T2 reserves it again (t2) and T2's op 1 is delivered before T1's late op 2. X: a
// region released (s2), a kind-1 thread's stack then allocated on its page and watched, and the region's late op 2.
// "Watched" is read as "armed at the first Boundary of a fresh Start" (no kept frame lists anything yet).
void RunP(doa4::rb::ListState& list) {
  BeginGroup("p");
  const uint32_t r = 0x40500, x = 0x40600;
  CHECK(Prepare(r, 61) && Prepare(r + 1, 62) && Prepare(x, 63), "precondition: the pages could not be committed");
  ExpectAction(list.OnMem(Ev(1, r << 12, 0x2000u, Tick()), kGame, false, false), ListAction::kWatch, "T1 allocates R");
  const uint64_t s1 = Tick();
  ExpectAction(list.OnMem(Ev(1, r << 12, 0x2000u, Tick()), kGame, false, false), ListAction::kWatch,
               "T2 allocates R again (delivered first)");
  ExpectAction(list.OnMem(Ev(2, r << 12, 0x2000u, s1), kNobody, false, false), ListAction::kNone,
               "T1's late release of R (older than T2's allocate)");
  CHECK(list.Regions().Contains(r << 12) && list.Regions().Contains(((r + 2) << 12) - 1),
        "P4: T2's region R is no longer listed after T1's late release");
  ExpectAction(list.OnMem(Ev(1, x << 12, 0x1000u, Tick()), kGame, false, false), ListAction::kWatch,
               "a region allocated at X");
  const uint64_t s2 = Tick();
  Tick();  // a thread's stack allocated on X's page
  CHECK(list.OnThreadCreated(1, x << 12, (x + 1) << 12, false) == doa4::rb::StackResult::kWatched,
        "across parts: the thread's stack was not watched");
  const uint64_t skipped0 = ss::UnwatchSkippedPages();
  ExpectAction(list.OnMem(Ev(2, x << 12, 0x1000u, s2), kNobody, false, false), ListAction::kUnwatch,
               "the region's late release at X (the region is older: it leaves)");
  const uint64_t skipped = ss::UnwatchSkippedPages() - skipped0;
  CHECK(skipped == 1, "across parts: the late Unwatch skipped %llu pages, want 1 (the thread's newer page)",
        (unsigned long long)skipped);
  ss::Start(10);
  ss::Boundary(30);
  CHECK(MapAt(r) == 1 && MapAt(r + 1) == 1, "P4: R's pages armed %u %u at the next Boundary, want 1 1 (T1's late "
        "release unwatched T2's region)", unsigned(MapAt(r)), unsigned(MapAt(r + 1)));
  CHECK(MapAt(x) == 1, "across parts: the thread's stack page is armed %u, want 1 (the region's late release "
        "unwatched it)", unsigned(MapAt(x)));
  ss::Stop();
  EndGroup();
}

// ---- q: the "+1" case through the real log (T11 fix 2, brief test (q); ledger R158) -----------------------------------
// A kind-1 thread created and ended with no change of allocation state in between: the entry's stamp is the
// creation's read + 1, so the drain's Unwatch clears the stack (an entry at the creation's read would leave it watched
// for good). Group p's armed pages are this check's positive control (MapAt does read 1 for a watched page).
void RunQ(doa4::rb::ListState& list) {
  BeginGroup("q");
  const uint32_t y = 0x40700;
  CHECK(Prepare(y, 71) && Prepare(y + 1, 72), "precondition: the pages could not be committed");
  CHECK(list.OnThreadCreated(1, y << 12, (y + 2) << 12, false) == doa4::rb::StackResult::kWatched,
        "the thread's stack was not watched");
  CHECK(list.OnThreadEnded(1, y << 12, (y + 2) << 12) == doa4::rb::StackResult::kQueued, "the end was not queued");
  const size_t drained = list.Drain();
  CHECK(drained == 1, "the drain drained %zu entries, want 1", drained);
  ss::Start(10);
  ss::Boundary(40);
  CHECK(MapAt(y) == 0 && MapAt(y + 1) == 0, "the stack unwatched at its own end is armed %u %u, want 0 0 (still "
        "watched)", unsigned(MapAt(y)), unsigned(MapAt(y + 1)));
  ss::Stop();
  EndGroup();
}

// ---- z: T15g fix 1 F1 (ledger R233; review C's probe_z shape): a region released after F flags the window changed --
// Load(F) rewinds the page log's watched set, not ListState's regions table, so a load across the release would leave
// R watched for good (C-I1: the re-run's release finds R unlisted, kNone). The fix refuses such a load: the release
// sets rb_changed.h's flag (checked here: clear before the release, set after it), and the driver's take at the next
// cut marks the sealed frame kListChanged, so CanLoad(F) is false (done here by hand, as rb_driver.cpp does it). The raw
// load (no mark) is run too and its armed= printed as INFO: the list and the SDK are unchanged, R stays armed there by
// design; the driver's host rows carry the refusal.
uint8_t RunZOnce(uint32_t r, int mode) {  // mode 0: no load (control); 1: the driver's mark, the load refused; 2: raw load
  doa4::rb::ListState list(kRealOps);
  CHECK(Prepare(r, 81), "precondition: the page could not be committed");
  ExpectAction(list.OnMem(Ev(1, r << 12, 0x1000u, Tick()), kGame, false, false), ListAction::kWatch,
               "z: before F: the game allocates R");
  doa4::rb::TakeWindowChanged();  // before the fight: the driver's Start discards it
  ss::Start(10);
  ss::Boundary(50);  // F lists R
  Store32((r << 12) + 0x10, 0x80000501u);
  ss::Boundary(51);
  CHECK(!doa4::rb::PeekWindowChanged(), "z: the flag is set before R's release");
  ExpectAction(list.OnMem(Ev(2, r << 12, 0x1000u, Tick()), kNobody, false, false), ListAction::kUnwatch,
               "z: F+1: R released");
  CHECK(doa4::rb::PeekWindowChanged(), "z: R's release (frame 51) did not set the window-changed flag");
  const bool taken = doa4::rb::TakeWindowChanged();  // the driver's take at cut 52, before Boundary(52)
  ss::Boundary(52);
  if (mode == 1 && taken) ss::MarkNotLoadable(51, 6);  // the driver's mark of the sealed frame (kListChanged)
  if (mode == 1) {
    CHECK(!ss::CanLoad(50), "z: CanLoad(F) true after frame 51 was marked 6: the load would cross the release");
    CHECK(ss::Load(50) == ss::LoadResult::kNotLoadable, "z: Load(F) across the marked frame did not refuse");
  } else if (mode == 2) {
    ExpectLoad(50);  // the raw load: the watched set is F's again, R watched
    const ListAction rerun = list.OnMem(Ev(2, r << 12, 0x1000u, Tick()), kNobody, false, false);
    std::printf("INFO z: raw load (no mark): re-run release after Load(F): %s; regions table lists R: %d\n",
                ActionName(rerun), list.Regions().Contains(r << 12) ? 1 : 0);
    doa4::rb::TakeWindowChanged();
  }
  ss::Stop();
  ss::Start(10);
  ss::Boundary(60);
  const uint8_t armed = MapAt(r);
  ss::Stop();
  return armed;
}

void RunZ() {
  BeginGroup("z");
  CHECK(!doa4::rb::PeekWindowChanged(), "z: the window-changed flag is set at the group's start");
  const uint8_t ctl = RunZOnce(0x40800, 0);
  const uint8_t marked = RunZOnce(0x40900, 1);
  const uint8_t raw = RunZOnce(0x40A00, 2);
  std::printf("INFO z: control (no load) armed=%u; marked (load refused) armed=%u; raw load armed=%u\n", unsigned(ctl),
              unsigned(marked), unsigned(raw));
  CHECK(ctl == 0, "z: control: released once, still armed %u", unsigned(ctl));
  CHECK(marked == 0, "z: the refused load left R armed %u", unsigned(marked));
  doa4::rb::TakeWindowChanged();
  EndGroup();
}

}  // namespace

int main() {
  if (!MakeSpace(g_space, "rb_list_log") || !ss::Enable(SetupOf(g_space))) {
    std::printf("FAILED: 0 checks, 1 failures (the test space could not be made or Enable failed)\n");
    return 1;
  }
  doa4::rb::ListState list(kRealOps);
  RunC(list);
  RunD(list);
  RunM();
  RunP(list);
  RunQ(list);
  doa4::rb::TakeWindowChanged();  // groups c-q change the tables (their Notes): z starts from a clear flag
  RunZ();
  if (g_groups_done != "c,d,m,p,q,z") {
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
