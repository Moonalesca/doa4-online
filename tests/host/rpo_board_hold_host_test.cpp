// Host test for the board holds' pure logic (src/retail/rpo_board_hold.h; real online M1 B3, rulings R314, R318; design
// 2026-11-27-b3-board-loading-design.md sections 5.7 and 6). Built and run by run_rpo_board_hold_test.bat (the header
// alone: no .cpp of the project is linked). Writes no file, opens no socket.
//
// Oracles: the task brief's Decide rows 1-11 in their order, its constants (kHoldSendMs 10000, kHoldMaxMs 30000,
// kMaxHolds 8), its 21 board views (written out here as literals, never read from the header), the HoldList rules
// (keyed by handle; full drops the oldest UNCLAIMED mark; refused when every entry is claimed; kAgain for a second
// enumerate; kNotMine for an unmarked handle or another enumerator; a claim on an overlapped another hold has drops that
// hold). M1 U16b-1 (R358): Decide's no_world row before row 1, the vote-totals views 0x12-0x15 (literals) and a hold's
// mark kind. Each FAIL line names its test, so a mutant's verdict is read by the named test.
//
// Wrong versions each test excludes are named at the test.
#include "../../src/retail/rpo_board_hold.h"

#include <algorithm>
#include <array>
#include <cstdint>
#include <cstdio>
#include <optional>
#include <string>
#include <vector>

static int g_checks = 0;
static int g_failures = 0;
static const char* g_test = "";
#define CHECK(cond)                                                          \
  do {                                                                       \
    ++g_checks;                                                              \
    if (!(cond)) {                                                           \
      std::printf("FAIL %s %s:%d: %s\n", g_test, __FILE__, __LINE__, #cond); \
      std::fflush(stdout);                                                   \
      ++g_failures;                                                          \
    }                                                                        \
  } while (0)

namespace bh = doa4::rpo::board_hold;
namespace rs = doa4::rpo::stats;
namespace wire = doa4::rpo::wire;
namespace se = doa4::rp::stats_enum;
using View = doa4::rp::stats::View;
using Vd = bh::Verdict;
using Fate = rs::FetchFate;

namespace {

constexpr uint32_t kBegan = 1000;
constexpr uint64_t kOwn = 0x0009000000010203ull;

rs::BoardKey Key(uint32_t view, uint8_t mode, uint32_t start, uint64_t xuid, uint8_t rows) {
  rs::BoardKey k;
  k.view = view;
  k.mode = mode;
  k.start_rank = start;
  k.xuid = xuid;
  k.rows = rows;
  return k;
}
rs::BoardKey Around() { return Key(0x0F, 1, 0, kOwn, 10); }  // the game's own-position create (type 0, pivot own)

bh::Hold HoldOf(const rs::BoardKey& key, uint32_t began = kBegan) {
  bh::Hold h;
  h.handle = 0x40001000;
  h.enumerator = 0x40002000;
  h.key = key;
  h.began_ms = began;
  return h;
}

// A page of `rows` rows (ranks 1..rows) out of `total`.
wire::BoardPage PageOf(uint32_t total, uint32_t rows) {
  wire::BoardPage p;
  p.view_id = 0x0F;
  p.rating_prop = 0x2018;
  p.total = total;
  for (uint32_t i = 0; i < rows; ++i) {
    wire::BoardRow r;
    r.rank = i + 1;
    r.xuid = kOwn + i;
    r.name = "A";
    p.rows.push_back(r);
  }
  return p;
}

bh::BoardState State(Fate fate, std::optional<uint32_t> sent = std::nullopt,
                     std::optional<wire::BoardPage> fresh = std::nullopt, bool up = true) {
  bh::BoardState s;
  s.fresh = std::move(fresh);
  s.fate = fate;
  s.sent_ms = sent;
  s.client_up = up;
  return s;
}

bool Is(const bh::Decision& d, Vd v, const char* why = "") {
  const bool ok = d.verdict == v && d.why == why;
  if (!ok) std::printf("  got verdict %d why \"%s\"\n", int(d.verdict), d.why.c_str());
  return ok;
}

// Row 1 first: a ready block is served whatever else holds (refused want, client down, dropped, past the cap). Wrong:
// row 1 checked after rows 2 or 3 (a built answer failed). The controls show rows 2 and 3 fire on the same state.
void ReadyServedFirstStep() {
  g_test = "ReadyServedFirstStep";
  bh::Hold h = HoldOf(Around());
  h.ready = true;
  h.want_refused = true;
  const bh::BoardState s = State(Fate::kFailed, kBegan, std::nullopt, false);
  CHECK(Is(bh::Decide(h, kBegan + 40000, s), Vd::kServeBuilt));
  h.ready = false;
  CHECK(Is(bh::Decide(h, kBegan + 40000, s), Vd::kFail, "want refused"));  // row 2 before row 3
  h.want_refused = false;
  CHECK(Is(bh::Decide(h, kBegan + 40000, s), Vd::kFail, "no client"));  // row 3 before rows 7-9
}

// Row 4: a fresh page with rows is served before any failure row (kFailed, past the cap, sent long ago). Wrong: rows
// 7-9 before row 4.
void ServeFresh() {
  g_test = "ServeFresh";
  const bh::Hold h = HoldOf(Around());
  CHECK(Is(bh::Decide(h, kBegan + 100, State(Fate::kNone, std::nullopt, PageOf(3, 3))), Vd::kServe));
  CHECK(Is(bh::Decide(h, kBegan + 40000, State(Fate::kFailed, kBegan, PageOf(3, 3))), Vd::kServe));
}

// Row 5 (R318): an around-me page with no row of a non-empty board -> kWantTop (no empty page answered). Wrong: the
// own row (the design's G7 empty answer route), or kServe of an empty page.
void EmptyAroundMe() {
  g_test = "EmptyAroundMe";
  const bh::Hold h = HoldOf(Around());
  CHECK(Is(bh::Decide(h, kBegan + 100, State(Fate::kNone, std::nullopt, PageOf(5, 0))), Vd::kWantTop));
  CHECK(Is(bh::Decide(h, kBegan + 100, State(Fate::kNone, std::nullopt, PageOf(1, 0))), Vd::kWantTop));  // total 1
}

// TopKeyOf's shape (its equality with AskFor(1, 1, rows, {view}) is in rpo_stats_host_test.cpp TopKeyShape: AskFor is
// not linked here). Wrong: the xuid kept, the start rank 0, the mode kept, the rows reset to 10.
void TopKeyLocal() {
  g_test = "TopKeyLocal";
  const rs::BoardKey t = bh::TopKeyOf(Key(0x0F, 1, 0, kOwn, 7));
  CHECK(t.view == 0x0F && t.mode == 0 && t.start_rank == 1 && t.xuid == 0 && t.rows == 7);
}

// A hold re-keyed to the top key: its fresh page with rows is served; an empty top page (mode 0) is the own row, never
// kWantTop again (no loop). Wrong: row 5 without the mode test (kWantTop forever).
void ToppedServed() {
  g_test = "ToppedServed";
  const bh::Hold h = HoldOf(bh::TopKeyOf(Around()));
  CHECK(Is(bh::Decide(h, kBegan + 100, State(Fate::kNone, std::nullopt, PageOf(5, 5))), Vd::kServe));
  CHECK(Is(bh::Decide(h, kBegan + 100, State(Fate::kNone, std::nullopt, PageOf(5, 0))), Vd::kServeOwnRow));
}

// Row 6: a by-rank page with no row (a start past the board's end) is the own row. Wrong: row 5 without the mode test.
void EmptyByRankIsOwnRow() {
  g_test = "EmptyByRankIsOwnRow";
  const bh::Hold h = HoldOf(Key(0x0F, 0, 21, 0, 10));
  CHECK(Is(bh::Decide(h, kBegan + 100, State(Fate::kNone, std::nullopt, PageOf(5, 0))), Vd::kServeOwnRow));
}

// Row 6: nobody on the board (total 0) is the own row, around-me included. Wrong: row 5 without the total test.
void NobodyOnBoard() {
  g_test = "NobodyOnBoard";
  const bh::Hold h = HoldOf(Around());
  CHECK(Is(bh::Decide(h, kBegan + 100, State(Fate::kNone, std::nullopt, PageOf(0, 0))), Vd::kServeOwnRow));
}

// Row 7: a drop fails at once (100 ms in, sent 50 ms in). Wrong: kFailed read as kNone (kWantAgain), or waited out.
void DropFailsNow() {
  g_test = "DropFailsNow";
  const bh::Hold h = HoldOf(Around());
  CHECK(Is(bh::Decide(h, kBegan + 100, State(Fate::kFailed, kBegan + 50)), Vd::kFail, "dropped"));
  CHECK(Is(bh::Decide(h, kBegan + 100, State(Fate::kFailed)), Vd::kFail, "dropped"));
}

// Row 2: a hold whose want was refused fails at once. Wrong: row 2 missing (kWantAgain on kNone).
void WantRefusedFails() {
  g_test = "WantRefusedFails";
  bh::Hold h = HoldOf(Around());
  h.want_refused = true;
  CHECK(Is(bh::Decide(h, kBegan + 1, State(Fate::kNone)), Vd::kFail, "want refused"));
}

// Row 9: the 10 s count from the SEND: sent 1000 ms in, waiting at 10,999 after it, failed at 11,000 (G3). Wrong: > for
// >=, counted from began (failed at 10,000), no send row (waited to the cap).
void NoAnswerFromSend() {
  g_test = "NoAnswerFromSend";
  const bh::Hold h = HoldOf(Around());
  CHECK(Is(bh::Decide(h, kBegan + 10000, State(Fate::kInFlight, kBegan + 1000)), Vd::kWait));  // not from began
  CHECK(Is(bh::Decide(h, kBegan + 10999, State(Fate::kInFlight, kBegan + 1000)), Vd::kWait));
  CHECK(Is(bh::Decide(h, kBegan + 11000, State(Fate::kInFlight, kBegan + 1000)), Vd::kFail, "no answer"));
}

// Row 9's exception: a want held back by an own write (kWaitingWrite) does not count the send clock; the cap bounds it.
// Wrong: the kWaitingWrite clause dropped (a send time from before the write fails the hold).
void OwnWriteWait() {
  g_test = "OwnWriteWait";
  const bh::Hold h = HoldOf(Around());
  CHECK(Is(bh::Decide(h, kBegan + 29999, State(Fate::kWaitingWrite)), Vd::kWait));
  CHECK(Is(bh::Decide(h, kBegan + 20000, State(Fate::kWaitingWrite, kBegan + 1)), Vd::kWait));
}

// Row 8: the 30 s cap, ahead of row 9. Wrong: > for >= (waiting at 30,000), rows 8 and 9 swapped ("no answer" where both
// fire: sent 1000 ms in, now 30,000 in).
void MaxCap() {
  g_test = "MaxCap";
  const bh::Hold h = HoldOf(Around());
  CHECK(Is(bh::Decide(h, kBegan + 30000, State(Fate::kWaitingWrite)), Vd::kFail, "max wait"));
  CHECK(Is(bh::Decide(h, kBegan + 30000, State(Fate::kInFlight, kBegan + 1000)), Vd::kFail, "max wait"));
  CHECK(Is(bh::Decide(h, kBegan + 30000, State(Fate::kWanted)), Vd::kFail, "max wait"));
}

// Row 10: a stale-stored arrival (kNone, no fresh page) wants again; the resend restarts the send clock. Wrong: row 10
// missing (kWait until the cap), the send clock not restarted (failed at 11,000 after the first send).
void StaleArrivalRewants() {
  g_test = "StaleArrivalRewants";
  const bh::Hold h = HoldOf(Around());
  CHECK(Is(bh::Decide(h, kBegan + 3000, State(Fate::kNone, kBegan + 2000)), Vd::kWantAgain));
  CHECK(Is(bh::Decide(h, kBegan + 3000, State(Fate::kNone)), Vd::kWantAgain));
  CHECK(Is(bh::Decide(h, kBegan + 3001, State(Fate::kWanted)), Vd::kWait));  // wanted again: waiting
  CHECK(Is(bh::Decide(h, kBegan + 24999, State(Fate::kInFlight, kBegan + 15000)), Vd::kWait));
  CHECK(Is(bh::Decide(h, kBegan + 25000, State(Fate::kInFlight, kBegan + 15000)), Vd::kFail, "no answer"));
  // the cap first: a resend at 25,000 in, so the send count would end at 35,000
  CHECK(Is(bh::Decide(h, kBegan + 30000, State(Fate::kInFlight, kBegan + 25000)), Vd::kFail, "max wait"));
}

// Both clocks across the uint32 wrap (began 0xFFFFF000), the longest age (2^31 - 1), and stamps from the future across
// the wrap (fix 1, R324: an age is uint32_t(now - stamp) read as int32_t, a negative one counts as 0). Wrong: a
// difference in a wider signed type (negative across the wrap: never fails), the old unsigned age (a stamp a few ms
// after now reads about 4.29e9: failed at once).
void Wraps() {
  g_test = "Wraps";
  const uint32_t b = 0xFFFFF000u;
  const bh::Hold h = HoldOf(Around(), b);
  CHECK(Is(bh::Decide(h, b + 10999u, State(Fate::kInFlight, b + 1000u)), Vd::kWait));
  CHECK(Is(bh::Decide(h, b + 11000u, State(Fate::kInFlight, b + 1000u)), Vd::kFail, "no answer"));
  CHECK(Is(bh::Decide(h, b + 29999u, State(Fate::kWanted)), Vd::kWait));
  CHECK(Is(bh::Decide(h, b + 30000u, State(Fate::kWanted)), Vd::kFail, "max wait"));
  CHECK(Is(bh::Decide(HoldOf(Around(), 5), 5u + 0x7FFFFFFFu, State(Fate::kWanted)), Vd::kFail, "max wait"));
  // from the future across the wrap: began = now + 5 (now 0xFFFFFFFE, began 3), kWanted; sent = now + 3 (sent 1, began
  // 4094 ms before now), kInFlight
  CHECK(Is(bh::Decide(HoldOf(Around(), 0xFFFFFFFEu + 5u), 0xFFFFFFFEu, State(Fate::kWanted)), Vd::kWait));
  CHECK(Is(bh::Decide(h, 0xFFFFFFFEu, State(Fate::kInFlight, 0xFFFFFFFEu + 3u)), Vd::kWait));
}

// Fix 1 (R324, the review's probe rows): a stamp a few ms NEWER than now (the frame read its clock before the create
// stamped began_ms, or before NextWant(Now()) stamped the send) is age 0: waiting, not failed. Wrong: the old unsigned
// age ("max wait" for row 1, "no answer" for row 2). Row 3 is the control (both stamps at or before now).
void FutureStamp() {
  g_test = "FutureStamp";
  const uint32_t now = 100000;
  CHECK(Is(bh::Decide(HoldOf(Around(), now + 5), now, State(Fate::kWanted)), Vd::kWait));  // probe row 1
  CHECK(Is(bh::Decide(HoldOf(Around(), now - 50), now, State(Fate::kInFlight, now + 3)), Vd::kWait));  // probe row 2
  CHECK(Is(bh::Decide(HoldOf(Around(), now - 50), now, State(Fate::kInFlight, now)), Vd::kWait));  // probe row 3
}

// Fix 1 (R325, F3 a and b): row precedence no other test separates. (a) A dropped fetch that is also past the cap, or
// 10 s after its send, is "dropped" (row 7 before rows 8 and 9). (b) Fate kNone with a send 10 s or more old gives "no
// answer" (row 9 before row 10). Wrong: row 8 or row 9 moved before row 7, row 10 moved before row 9 (kWantAgain).
void RowPrecedence() {
  g_test = "RowPrecedence";
  const bh::Hold h = HoldOf(Around());
  CHECK(Is(bh::Decide(h, kBegan + 30000, State(Fate::kFailed)), Vd::kFail, "dropped"));                // (a) row 8
  CHECK(Is(bh::Decide(h, kBegan + 11000, State(Fate::kFailed, kBegan + 1000)), Vd::kFail, "dropped"));  // (a) row 9
  CHECK(Is(bh::Decide(h, kBegan + 11000, State(Fate::kNone, kBegan + 1000)), Vd::kFail, "no answer"));  // (b)
  CHECK(Is(bh::Decide(h, kBegan + 10999, State(Fate::kNone, kBegan + 1000)), Vd::kWantAgain));  // (b) the control
}

// Row 3: no client fails, before a fresh page (row 4). Wrong: row 3 missing or after row 4.
void NoClient() {
  g_test = "NoClient";
  const bh::Hold h = HoldOf(Around());
  CHECK(Is(bh::Decide(h, kBegan + 1, State(Fate::kInFlight, kBegan, std::nullopt, false)), Vd::kFail, "no client"));
  CHECK(Is(bh::Decide(h, kBegan + 1, State(Fate::kNone, std::nullopt, PageOf(3, 3), false)), Vd::kFail, "no client"));
  CHECK(Is(bh::Decide(h, kBegan + 1, State(Fate::kInFlight, kBegan)), Vd::kWait));  // the control: client up
}

se::Request Req(uint32_t type, uint32_t rows, uint32_t specs) {
  se::Request r;
  r.type = type;
  r.pivot = 1;
  r.rows = rows;
  r.specs_count = specs;
  return r;
}
std::vector<View> One(uint32_t view) { return {View{view, {1, 2}}}; }

// The allow list: the brief's 21 views (literals), types 0-2, rows <= 10, one spec. Wrong: the list read from the code
// under test, 0x12 (vote totals) or 0x16 (no board screen) let in, rows < 10, type 3 let in, two specs let in.
void AllowList() {
  g_test = "AllowList";
  constexpr std::array<uint32_t, 24> kViews = {0x01, 0x02, 0x04, 0x05, 0x06, 0x08, 0x09, 0x0A, 0x0C, 0x0D, 0x0F, 0x10,
                                               0x11, 0x12, 0x13, 0x14, 0x15, 0x1C, 0x1D, 0x21, 0x22, 0x31, 0x32, 0x33};
  CHECK(bh::kBoardViews == kViews);
  for (const uint32_t v : kViews) {
    if (!bh::InAllowList(Req(1, 10, 1), One(v))) std::printf("  view 0x%X refused\n", v);
    CHECK(bh::InAllowList(Req(1, 10, 1), One(v)));
  }
  CHECK(bh::InAllowList(Req(0, 10, 1), One(0x0F)) && bh::InAllowList(Req(2, 10, 1), One(0x0F)));
  CHECK(bh::InAllowList(Req(0, 1, 1), One(0x0F)));
  // Easy views (0x03, 0x07, 0x1B, 0x20, 0x30) are strictly local-only and never held on the online board path.
  for (const uint32_t v : {0x03u, 0x07u, 0x0Bu, 0x0Eu, 0x16u, 0x1Au, 0x1Bu, 0x1Eu, 0x20u, 0x23u, 0x30u}) {
    CHECK(!bh::InAllowList(Req(1, 10, 1), One(v)));
  }
  CHECK(!bh::InAllowList(Req(1, 11, 1), One(0x0F)));
  CHECK(!bh::InAllowList(Req(3, 10, 1), One(0x0F)));
  CHECK(!bh::InAllowList(Req(1, 10, 2), {View{0x0F, {1}}, View{0x04, {1}}}));
  CHECK(!bh::InAllowList(Req(1, 10, 2), One(0x0F)));
  CHECK(!bh::InAllowList(Req(1, 10, 1), {}));
  CHECK(bh::kHoldSendMs == 10000 && bh::kHoldMaxMs == 30000 && bh::kMaxHolds == 8);
}

bh::Hold Marked(uint32_t handle, uint32_t enumerator = 0x50000000) {
  bh::Hold h = HoldOf(Around());
  h.handle = handle;
  h.enumerator = enumerator;
  return h;
}

// Claim then Remove gives the hold with the claim's values; a later Remove gives none. Wrong: Remove keyed by handle,
// the claim's buffer not kept, a removed hold still listed.
void CancelThenPage() {
  g_test = "CancelThenPage";
  bh::HoldList l;
  CHECK(l.Mark(Marked(0x100, 0x500)));
  CHECK(l.Claim(0x100, 0x500, 0x7000, 0x200, 0x9000) == bh::ClaimResult::kClaimed);
  CHECK(!l.Remove(0x100).has_value());  // a handle is not an overlapped
  const std::optional<bh::Hold> got = l.Remove(0x9000);
  CHECK(got && got->handle == 0x100 && got->enumerator == 0x500 && got->buffer == 0x7000 && got->length == 0x200 &&
        got->overlapped == 0x9000 && got->enumerated);
  CHECK(!l.Remove(0x9000).has_value() && l.All().empty());
}

// A second enumerate on a claimed handle: kAgain (answer 0x12), the hold unchanged. Wrong: claimed twice (the buffer
// replaced), kNotMine.
void ClaimAgain() {
  g_test = "ClaimAgain";
  bh::HoldList l;
  CHECK(l.Mark(Marked(0x100, 0x500)));
  CHECK(l.Claim(0x100, 0x500, 0x7000, 0x200, 0x9000) == bh::ClaimResult::kClaimed);
  CHECK(l.Claim(0x100, 0x500, 0x7100, 0x300, 0x9100) == bh::ClaimResult::kAgain);
  CHECK(l.All().size() == 1 && l.All()[0].buffer == 0x7000 && l.All()[0].overlapped == 0x9000);
}

// Another enumerator or an unmarked handle: kNotMine, the mark untouched. Wrong: the enumerator not compared.
void ClaimOtherEnumerator() {
  g_test = "ClaimOtherEnumerator";
  bh::HoldList l;
  CHECK(l.Mark(Marked(0x100, 0x500)));
  CHECK(l.Claim(0x100, 0x504, 0x7000, 0x200, 0x9000) == bh::ClaimResult::kNotMine);
  CHECK(l.Claim(0x104, 0x500, 0x7000, 0x200, 0x9000) == bh::ClaimResult::kNotMine);
  CHECK(l.All().size() == 1 && !l.All()[0].enumerated);
  CHECK(l.Claim(0x100, 0x500, 0x7000, 0x200, 0x9000) == bh::ClaimResult::kClaimed);
}

// A claim on an overlapped another hold has replaces that hold (dropped, counted); Remove gives the new one only.
// Wrong: two holds of one overlapped (Remove gives the old), the old one not counted.
void ReplaceSameOverlapped() {
  g_test = "ReplaceSameOverlapped";
  bh::HoldList l;
  CHECK(l.Mark(Marked(0x100)) && l.Mark(Marked(0x200)));
  CHECK(l.Claim(0x100, 0x50000000, 0x7000, 0x200, 0x9000) == bh::ClaimResult::kClaimed);
  CHECK(l.Claim(0x200, 0x50000000, 0x7400, 0x200, 0x9000) == bh::ClaimResult::kClaimed);
  CHECK(l.counters().replaced == 1 && l.All().size() == 1);
  const std::optional<bh::Hold> got = l.Remove(0x9000);
  CHECK(got && got->handle == 0x200 && got->buffer == 0x7400);
  CHECK(!l.Remove(0x9000).has_value());
}

// Marks never claimed: a full list drops the oldest UNCLAIMED mark (counted), never a claimed one; a Mark of a handle
// already marked replaces it (no drop); DropMark removes a mark. Wrong: the oldest entry dropped (a claim lost), a
// re-Mark added twice, the 9th refused.
void MarkNeverClaimed() {
  g_test = "MarkNeverClaimed";
  bh::HoldList l;
  for (uint32_t i = 1; i <= 8; ++i) CHECK(l.Mark(Marked(i)));
  CHECK(l.Claim(1, 0x50000000, 0x7000, 0x200, 0x9001) == bh::ClaimResult::kClaimed);  // the oldest is claimed
  bh::Hold again = Marked(3);
  again.key = Key(0x04, 0, 1, 0, 10);
  CHECK(l.Mark(again) && l.All().size() == 8 && l.counters().marks_dropped == 0);  // a replace
  CHECK(l.Mark(Marked(9)) && l.All().size() == 8 && l.counters().marks_dropped == 1);
  CHECK(l.Claim(2, 0x50000000, 0x7000, 0x200, 0x9002) == bh::ClaimResult::kNotMine);  // 2 was the oldest unclaimed
  CHECK(l.Remove(0x9001).has_value());  // the claimed 1 kept
  size_t threes = 0;
  for (const bh::Hold& h : l.All()) threes += h.handle == 3 && h.key == Key(0x04, 0, 1, 0, 10);
  CHECK(threes == 1);
  l.DropMark(4);
  CHECK(l.All().size() == 6 && l.Claim(4, 0x50000000, 0x7000, 0x200, 0x9004) == bh::ClaimResult::kNotMine);
}

// Every entry claimed: Mark refused (false, counted); a Remove makes room. Wrong: a claimed hold dropped for a mark, 9
// entries held.
void FullOfClaims() {
  g_test = "FullOfClaims";
  bh::HoldList l;
  for (uint32_t i = 1; i <= 8; ++i) {
    CHECK(l.Mark(Marked(i)));
    CHECK(l.Claim(i, 0x50000000, 0x7000, 0x200, 0x9000 + i) == bh::ClaimResult::kClaimed);
  }
  CHECK(!l.Mark(Marked(9)) && l.All().size() == 8 && l.counters().marks_refused == 1);
  CHECK(l.counters().marks_dropped == 0);
  CHECK(l.Remove(0x9005).has_value());
  CHECK(l.Mark(Marked(9)) && l.All().size() == 8);
}

// Fix 1 (R326, F4): a Mark of a handle whose hold is already CLAIMED adds a second, unclaimed entry (the claimed one
// kept); both count toward kMaxHolds; the next Claim of that handle and enumerator takes the new mark, and one more
// gives kAgain. Wrong: the claimed hold replaced by the mark (a claim lost), the mark refused, the second entry not
// counted toward the bound, the next Claim answered kAgain while an unclaimed mark of the handle waits.
void MarkOverClaimed() {
  g_test = "MarkOverClaimed";
  bh::HoldList l;
  bh::Hold first = Marked(1);
  first.began_ms = 11;
  CHECK(l.Mark(first));
  CHECK(l.Claim(1, 0x50000000, 0x7000, 0x200, 0x9001) == bh::ClaimResult::kClaimed);
  bh::Hold second = Marked(1);
  second.began_ms = 22;
  CHECK(l.Mark(second) && l.All().size() == 2 && l.counters().marks_dropped == 0);
  CHECK(l.All()[0].enumerated && l.All()[0].began_ms == 11 && !l.All()[1].enumerated && l.All()[1].began_ms == 22);
  CHECK(l.Claim(1, 0x50000000, 0x7100, 0x200, 0x9002) == bh::ClaimResult::kClaimed);
  CHECK(l.Claim(1, 0x50000000, 0x7200, 0x200, 0x9003) == bh::ClaimResult::kAgain);
  const std::optional<bh::Hold> got2 = l.Remove(0x9002);
  CHECK(got2 && got2->began_ms == 22 && got2->buffer == 0x7100);
  const std::optional<bh::Hold> got1 = l.Remove(0x9001);
  CHECK(got1 && got1->began_ms == 11 && got1->buffer == 0x7000 && l.All().empty());
  // the bound: the claimed hold and its new mark are two of the 8; a 9th entry drops the oldest unclaimed (the new mark)
  bh::HoldList m;
  CHECK(m.Mark(Marked(1)) && m.Claim(1, 0x50000000, 0x7000, 0x200, 0x9001) == bh::ClaimResult::kClaimed);
  CHECK(m.Mark(Marked(1)));
  for (uint32_t i = 2; i <= 7; ++i) CHECK(m.Mark(Marked(i)));
  CHECK(m.All().size() == 8 && m.counters().marks_dropped == 0);
  CHECK(m.Mark(Marked(8)) && m.All().size() == 8 && m.counters().marks_dropped == 1);
  CHECK(m.Claim(1, 0x50000000, 0x7000, 0x200, 0x9002) == bh::ClaimResult::kAgain);  // its new mark was dropped
}

// ---- M1 B3 Task 3b (R335/R336): ReleaseOrphans, the entries' enumerator references ----
// The fake is a hypothesis about rp_live.cpp's object_ref<XEnumerator> (sdk-ro xobject.h:251-328): default-constructed
// empty, move-only here (the real one copies only explicitly), a move leaves the source empty (release()), and a value
// is RELEASED when its holder is destroyed or overwritten (the real ~object_ref / operator= Release). Every release of
// a live id is recorded in g_released, so a run that destroys a reference instead of moving it out is seen.
std::vector<int> g_released;
struct FakeRef {
  int id = 0;
  FakeRef() = default;
  explicit FakeRef(int i) : id(i) {}
  FakeRef(FakeRef&& o) noexcept : id(o.id) { o.id = 0; }
  FakeRef& operator=(FakeRef&& o) noexcept {
    if (this != &o) {
      if (id != 0) g_released.push_back(id);
      id = o.id;
      o.id = 0;
    }
    return *this;
  }
  FakeRef(const FakeRef&) = delete;
  FakeRef& operator=(const FakeRef&) = delete;
  ~FakeRef() {
    if (id != 0) g_released.push_back(id);
  }
};
using Kept = std::vector<bh::KeptRef<FakeRef>>;
using Out = bh::OutRefs<FakeRef>;

// As rp_live.cpp's State reserves it (kMaxHolds + 1, R336e).
Kept NewKept() {
  Kept k;
  k.reserve(bh::kMaxHolds + 1);
  return k;
}
void Keep(Kept& k, uint32_t handle, uint32_t enumerator, int id) {
  bh::KeptRef<FakeRef> r;
  r.handle = handle;
  r.enumerator = enumerator;
  r.ref = FakeRef(id);
  k.push_back(std::move(r));
}
std::vector<int> Ids(const Kept& k) {
  std::vector<int> v;
  for (const auto& r : k) v.push_back(r.ref.id);
  return v;
}
std::vector<int> OutIds(const Out& o) {
  std::vector<int> v;
  for (size_t i = 0; i < o.count && i < o.refs.size(); ++i) v.push_back(o.refs[i].id);
  return v;
}
// One run of the template, with the checks every run owes: nothing released inside it (a reference leaves only into
// `out`), `out` never full (R336d: orphans <= kept.size() <= kMaxHolds), nothing allocated (kept's buffer unchanged).
void Run(const bh::HoldList& l, Kept& k, Out& o) {
  const size_t before = k.size(), out_before = o.count;
  const auto* data = k.data();
  const size_t cap = k.capacity();
  const size_t released = g_released.size();
  CHECK(before <= bh::kMaxHolds);
  bh::ReleaseOrphans(l, k, o);
  CHECK(g_released.size() == released);
  CHECK(o.count - out_before <= before && o.count < bh::kMaxHolds);
  CHECK(k.size() + (o.count - out_before) == before);
  CHECK(k.data() == data && k.capacity() == cap);
}
uint32_t Claimed(bh::HoldList& l, uint32_t handle, uint32_t enumerator, uint32_t overlapped) {
  return l.Claim(handle, enumerator, 0x7000, 0x200, overlapped) == bh::ClaimResult::kClaimed ? 1u : 0u;
}

// Row 1: a Mark replace on the same handle with a NEW enumerator (4/A, then 4/B): A's reference out, B's kept, in
// StatsEnum's order (the run after the Mark, then the new mark's add). Wrong: keyed by handle alone (A kept for B).
void OrphanMarkReplace() {
  g_test = "OrphanMarkReplace";
  g_released.clear();
  {
    bh::HoldList l;
    Kept k = NewKept();
    Out o;
    CHECK(l.Mark(Marked(4, 0xA000)));
    Keep(k, 4, 0xA000, 1);
    CHECK(l.Mark(Marked(4, 0xB000)) && l.All().size() == 1);
    Run(l, k, o);
    Keep(k, 4, 0xB000, 2);
    CHECK(OutIds(o) == std::vector<int>{1} && o.count == 1);
    CHECK(Ids(k) == std::vector<int>{2});
  }
  std::sort(g_released.begin(), g_released.end());
  CHECK(g_released == (std::vector<int>{1, 2}));  // each released exactly once, at the scope's end (never twice)
}

// Row 2: eviction when full. The OLDEST entry is claimed, the oldest UNCLAIMED mark is second: the second's reference
// out, the claimed oldest's and every other claim's kept. Wrong: every claimed entry's reference out (m4), or none.
void OrphanEviction() {
  g_test = "OrphanEviction";
  g_released.clear();
  bh::HoldList l;
  Kept k = NewKept();
  Out o;
  for (uint32_t i = 1; i <= 8; ++i) {
    CHECK(l.Mark(Marked(i, 0x100 * i)));
    Keep(k, i, 0x100 * i, int(i));
  }
  CHECK(Claimed(l, 1, 0x100, 0x9001) + Claimed(l, 3, 0x300, 0x9003) + Claimed(l, 4, 0x400, 0x9004) == 3);
  CHECK(l.All().size() == bh::kMaxHolds);
  CHECK(l.Mark(Marked(9, 0x900)) && l.counters().marks_dropped == 1);
  Run(l, k, o);
  Keep(k, 9, 0x900, 9);
  CHECK(OutIds(o) == std::vector<int>{2});
  CHECK(Ids(k) == (std::vector<int>{1, 3, 4, 5, 6, 7, 8, 9}));
  CHECK(k.size() <= bh::kMaxHolds && l.All().size() == bh::kMaxHolds);
}

// Row 3: a claim PROMOTES the mark's reference: nothing out, the reference still kept. Wrong: a claimed entry's
// reference treated as an orphan (m4).
void OrphanClaimPromotes() {
  g_test = "OrphanClaimPromotes";
  g_released.clear();
  bh::HoldList l;
  Kept k = NewKept();
  Out o;
  CHECK(l.Mark(Marked(5, 0xC000)));
  Keep(k, 5, 0xC000, 1);
  CHECK(Claimed(l, 5, 0xC000, 0x9100) == 1);
  Run(l, k, o);
  CHECK(o.count == 0 && Ids(k) == std::vector<int>{1});
}

// Row 4: a claim on an overlapped another claimed hold has drops that hold (counted replaced): its reference out, the
// new claim's kept. Wrong: never moved out (m3), or the new claim's moved out too (m4).
void OrphanClaimReplaces() {
  g_test = "OrphanClaimReplaces";
  g_released.clear();
  bh::HoldList l;
  Kept k = NewKept();
  Out o;
  CHECK(l.Mark(Marked(1, 0xA000)) && Claimed(l, 1, 0xA000, 0x9000) == 1);
  Keep(k, 1, 0xA000, 1);
  CHECK(l.Mark(Marked(2, 0xB000)));
  Keep(k, 2, 0xB000, 2);
  CHECK(Claimed(l, 2, 0xB000, 0x9000) == 1 && l.counters().replaced == 1 && l.All().size() == 1);
  Run(l, k, o);
  CHECK(OutIds(o) == std::vector<int>{1});
  CHECK(Ids(k) == std::vector<int>{2});
}

// Row 5: Remove(overlapped) on the R326 shape, a claimed (H, A) beside an unclaimed (H, B): A's reference out, B's
// kept. Wrong: keyed by handle alone (A matches B's entry and stays: m1).
void OrphanRemoveBesideMark() {
  g_test = "OrphanRemoveBesideMark";
  g_released.clear();
  bh::HoldList l;
  Kept k = NewKept();
  Out o;
  CHECK(l.Mark(Marked(7, 0xA000)) && Claimed(l, 7, 0xA000, 0x9200) == 1);
  Keep(k, 7, 0xA000, 1);
  CHECK(l.Mark(Marked(7, 0xB000)) && l.All().size() == 2);  // R326: beside the claimed hold
  Keep(k, 7, 0xB000, 2);
  const std::optional<bh::Hold> got = l.Remove(0x9200);
  CHECK(got && got->enumerator == 0xA000 && l.All().size() == 1);
  Run(l, k, o);
  CHECK(OutIds(o) == std::vector<int>{1});
  CHECK(Ids(k) == std::vector<int>{2});
}

// Row 6: DropMark(handle): its reference out, another mark's kept. Wrong: never moved out (m3).
void OrphanDropMark() {
  g_test = "OrphanDropMark";
  g_released.clear();
  bh::HoldList l;
  Kept k = NewKept();
  Out o;
  CHECK(l.Mark(Marked(3, 0xD000)) && l.Mark(Marked(6, 0xE000)));
  Keep(k, 3, 0xD000, 1);
  Keep(k, 6, 0xE000, 2);
  l.DropMark(3);
  CHECK(l.All().size() == 1);
  Run(l, k, o);
  CHECK(OutIds(o) == std::vector<int>{1});
  CHECK(Ids(k) == std::vector<int>{2});
}

// Row 7: a Mark refused (every entry claimed): nothing out, the kept set unchanged (StatsEnum keeps no reference for a
// refused Mark). Wrong: claimed entries' references out (m4).
void OrphanMarkRefused() {
  g_test = "OrphanMarkRefused";
  g_released.clear();
  bh::HoldList l;
  Kept k = NewKept();
  Out o;
  uint32_t claimed = 0;
  for (uint32_t i = 1; i <= 8; ++i) {
    CHECK(l.Mark(Marked(i, 0x100 * i)));
    Keep(k, i, 0x100 * i, int(i));
    claimed += Claimed(l, i, 0x100 * i, 0x9000 + i);
  }
  CHECK(claimed == 8);
  CHECK(!l.Mark(Marked(9, 0x900)) && l.counters().marks_refused == 1);
  Run(l, k, o);
  CHECK(o.count == 0);
  CHECK(Ids(k) == (std::vector<int>{1, 2, 3, 4, 5, 6, 7, 8}));
}

// Row 8: order and the in-place erase. P, Q, R kept and Q orphaned: P and R stay in order in the same buffer (Run
// checks kept.data(): a version that builds a new vector and assigns it fails), `out` holds exactly Q, count 1.
void OrphanOrderInPlace() {
  g_test = "OrphanOrderInPlace";
  g_released.clear();
  bh::HoldList l;
  Kept k = NewKept();
  Out o;
  CHECK(l.Mark(Marked(1, 0xA000)) && l.Mark(Marked(2, 0xB000)) && l.Mark(Marked(3, 0xC000)));
  Keep(k, 1, 0xA000, 11);  // P
  Keep(k, 2, 0xB000, 12);  // Q
  Keep(k, 3, 0xC000, 13);  // R
  l.DropMark(2);
  Run(l, k, o);
  CHECK(Ids(k) == (std::vector<int>{11, 13}));
  CHECK(o.count == 1 && o.refs[0].id == 12 && o.refs[1].id == 0);
}

// Row 9 (the out-full arm, a state the wiring cannot reach: R336d): with `out` already full, an orphan stays in `kept`
// and nothing is released or overwritten. Wrong: the orphan written past the array, or released in place.
void OrphanOutFull() {
  g_test = "OrphanOutFull";
  g_released.clear();
  bh::HoldList l;
  Kept k = NewKept();
  Out o;
  for (size_t i = 0; i < o.refs.size(); ++i) o.refs[i] = FakeRef(100 + int(i));
  o.count = o.refs.size();
  CHECK(l.Mark(Marked(1, 0xA000)));
  Keep(k, 1, 0xA000, 1);
  Keep(k, 2, 0xB000, 2);  // no entry: an orphan
  const size_t released = g_released.size();
  bh::ReleaseOrphans(l, k, o);
  CHECK(g_released.size() == released && o.count == bh::kMaxHolds && o.refs[0].id == 100 && o.refs[7].id == 107);
  CHECK(Ids(k) == (std::vector<int>{1, 2}));
}

// ---- M1 U16b-1 (R358; design 2026-11-28-world-ranking-message-design.md G1, D4): vote-totals boards ----
// Decide's row 0: a no_world hold fails "no world rankings" before every other row, `ready` included, so it never
// serves. Each state below is a row the hold would otherwise take (the controls without no_world name it). Wrong: the
// row after `ready` (kServeBuilt), after row 2 ("want refused"), row 3 ("no client"), rows 4-6 (kServe, kWantTop) or
// row 7 ("dropped"); a row that fails with another why.
void NoWorldFailsFirst() {
  g_test = "NoWorldFailsFirst";
  const uint32_t now = kBegan + 100;
  struct Case {
    bool want_refused;
    bh::BoardState s;
    Vd control;  // the verdict without no_world, ready false
    const char* control_why;
  };
  const Case cases[] = {
      {false, bh::BoardState{}, Vd::kFail, "no client"},                                // a default state: client down
      {false, State(Fate::kNone, std::nullopt, PageOf(3, 3)), Vd::kServe, ""},          // a fresh page with rows
      {false, State(Fate::kNone, std::nullopt, PageOf(5, 0)), Vd::kWantTop, ""},        // empty, total 5, around key
      {true, State(Fate::kNone), Vd::kFail, "want refused"},                            // want refused
      {false, State(Fate::kFailed, kBegan + 50), Vd::kFail, "dropped"},                 // the fetch dropped
  };
  for (const Case& c : cases) {
    for (const bool ready : {true, false}) {
      bh::Hold h = HoldOf(Around());
      h.ready = ready;
      h.want_refused = c.want_refused;
      h.no_world = true;
      CHECK(Is(bh::Decide(h, now, c.s), Vd::kFail, "no world rankings"));
      h.no_world = false;  // the controls: the same hold and state without no_world
      if (ready) {
        CHECK(Is(bh::Decide(h, now, c.s), Vd::kServeBuilt));
      } else {
        CHECK(Is(bh::Decide(h, now, c.s), c.control, c.control_why));
      }
    }
  }
}

// Rows 1-11 are the Decide tests above, unedited; they build their holds by HoldOf, so the field's default decides
// them. Wrong: no_world defaulting to true (every hold failed).
void DecideRowsUnchanged() {
  g_test = "DecideRowsUnchanged";
  const bh::Hold h;
  CHECK(!h.no_world);
  CHECK(!HoldOf(Around()).no_world);
}

// The vote-totals views 0x12-0x15 (rpo_stats.h:154 kVoteTotalViews, written out here as literals), and their two
// neighbours. Wrong: the list without one of them (0x15 dropped), a range test one past either end (0x11, 0x16).
void HasVoteTotalViewSet() {
  g_test = "HasVoteTotalViewSet";
  for (const uint32_t v : {0x12u, 0x13u, 0x14u, 0x15u}) {
    if (!bh::HasVoteTotalView(One(v))) std::printf("  view 0x%X not vote totals\n", v);
    CHECK(bh::HasVoteTotalView(One(v)));
  }
  for (const uint32_t v : {0x11u, 0x16u, 0x0Fu}) CHECK(!bh::HasVoteTotalView(One(v)));
  CHECK(!bh::HasVoteTotalView({}));
}

// Any view of the list, not only the first. Wrong: views[0] only, every view required.
void MixedViewsNoWorld() {
  g_test = "MixedViewsNoWorld";
  CHECK(bh::HasVoteTotalView({View{0x0F, {1}}, View{0x12, {1}}}));
}

// The mark kind a hold's failure carries. Wrong: always kDownload, always kNoWorld.
void FailKindOfHold() {
  g_test = "FailKindOfHold";
  namespace bf = doa4::rp::board_fail;
  bh::Hold h = HoldOf(Around());
  h.no_world = true;
  CHECK(bh::FailKindOf(h) == bf::FailKind::kNoWorld);
  h.no_world = false;
  CHECK(bh::FailKindOf(h) == bf::FailKind::kDownload);
  CHECK(bh::FailKindOf(h, "no world rankings") == bf::FailKind::kNoWorld);
  CHECK(bh::FailKindOf(h, "dropped") == bf::FailKind::kDownload);
}

// World-aggregate views 0x12-0x15: a fresh non-empty page is served (live server), whereas an empty fresh page
// (total=0, rows=[] from an older server) fails with "no world rankings" (FailKind::kNoWorld) instead of kServeOwnRow,
// preventing DOA4's rank_ListScreenUpdate dwRank!=1 retry loop; a network drop still fails with kDownload.
void EmptyVoteTotalFailsNoWorld() {
  g_test = "EmptyVoteTotalFailsNoWorld";
  namespace bf = doa4::rp::board_fail;
  for (const uint32_t v : {0x12u, 0x13u, 0x14u, 0x15u}) {
    bh::Hold h = HoldOf(Key(v, 1, 0, kOwn, 10));
    h.views = One(v);
    h.no_world = false;
    // Live server: rank-1 aggregate row -> kServe
    wire::BoardPage live_page = PageOf(1, 1);
    live_page.view_id = v;
    live_page.rating_prop = 0x2047;
    bh::BoardState live = State(Fate::kNone, std::nullopt, live_page);
    CHECK(Is(bh::Decide(h, kBegan + 50, live), Vd::kServe));
    // Older server: empty page (total=0, rows=[]) -> kFail "no world rankings" -> kNoWorld
    wire::BoardPage old_page = PageOf(0, 0);
    old_page.view_id = v;
    old_page.rating_prop = 0x2047;
    bh::BoardState old = State(Fate::kNone, std::nullopt, old_page);
    const bh::Decision d = bh::Decide(h, kBegan + 50, old);
    CHECK(Is(d, Vd::kFail, "no world rankings"));
    CHECK(bh::FailKindOf(h, d.why) == bf::FailKind::kNoWorld);
    // Network drop -> kFail "dropped" -> kDownload
    const bh::Decision drop = bh::Decide(h, kBegan + 50, State(Fate::kFailed));
    CHECK(Is(drop, Vd::kFail, "dropped"));
    CHECK(bh::FailKindOf(h, drop.why) == bf::FailKind::kDownload);
  }
}

}  // namespace

int main() {
  ReadyServedFirstStep();
  ServeFresh();
  EmptyAroundMe();
  TopKeyLocal();
  ToppedServed();
  EmptyByRankIsOwnRow();
  NobodyOnBoard();
  DropFailsNow();
  WantRefusedFails();
  NoAnswerFromSend();
  OwnWriteWait();
  MaxCap();
  StaleArrivalRewants();
  Wraps();
  FutureStamp();
  RowPrecedence();
  NoClient();
  AllowList();
  CancelThenPage();
  ClaimAgain();
  ClaimOtherEnumerator();
  ReplaceSameOverlapped();
  MarkNeverClaimed();
  FullOfClaims();
  MarkOverClaimed();
  OrphanMarkReplace();
  OrphanEviction();
  OrphanClaimPromotes();
  OrphanClaimReplaces();
  OrphanRemoveBesideMark();
  OrphanDropMark();
  OrphanMarkRefused();
  OrphanOrderInPlace();
  OrphanOutFull();
  NoWorldFailsFirst();
  DecideRowsUnchanged();
  HasVoteTotalViewSet();
  MixedViewsNoWorld();
  FailKindOfHold();
  EmptyVoteTotalFailsNoWorld();
  if (g_failures == 0) {
    std::printf("PASSED: %d checks, 0 failures\n", g_checks);
    return 0;
  }
  std::printf("FAILED: %d checks, %d failures\n", g_checks, g_failures);
  return 1;
}
