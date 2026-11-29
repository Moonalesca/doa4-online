// Host test for the ranking board screens' pure rules (src/retail/rp_board_ui.h; real online M1 B3, Task 5, rulings
// R317-R320, R337, R340). Built and run by run_rp_board_ui_test.bat (the header alone: no .cpp of the project is
// linked). Writes no file, opens no socket.
//
// Oracles: the task brief's rows (EarlyText ages 499/500/4999/5000, a start 3 ms in the future, the wrap start
// 0xFFFFFC18 at tick 0; P1's and P3's gates with each conjunct false alone; P2's frame sequences) and the addresses read
// from the generated code (written out here as literals, never taken from the header). M1 U16b-1 (R358): the mark
// kinds' text and S rules, the no-world text, and rp_board_fail.h's mark list (reached through rp_board_ui.h's include;
// this runner links nothing). Each FAIL line names its test.
// Wrong versions each test excludes are named at the test.
#include "../../src/retail/rp_board_ui.h"

#include <cstdint>
#include <cstdio>
#include <optional>
#include <string_view>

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

namespace ui = doa4::rp::board_ui;
using Act = ui::FailText::Act;
using Leave = ui::FailText::Leave;

namespace {

constexpr uint32_t kTick = 100000;
constexpr uint32_t kO = 0x40001230;  // a request object's address (any non-zero)

// Excludes: 500 exclusive (age 500 false), `<= 5000` (age 5000 true), a signed age (the future start), a lower bound
// only (5000 true), an upper bound only (499 true).
void EarlyTextAges() {
  g_test = "EarlyTextAges";
  CHECK(!ui::EarlyText(kTick, kTick - 499));
  CHECK(ui::EarlyText(kTick, kTick - 500));
  CHECK(ui::EarlyText(kTick, kTick - 4999));
  CHECK(!ui::EarlyText(kTick, kTick - 5000));
  CHECK(!ui::EarlyText(kTick, kTick - 6000));
  CHECK(!ui::EarlyText(kTick, kTick + 3));      // a start 3 ms in the future: age ~4.29e9
  CHECK(ui::EarlyText(0, 0xFFFFFC18u));          // the wrap: age 1000
  CHECK(!ui::EarlyText(0, 0xFFFFFE0Du));         // the wrap at age 499
}

// Excludes: tick + 5000, tick - 500 (the early time), a saturating subtraction (the wrap row).
void AdjustedStartRows() {
  g_test = "AdjustedStartRows";
  CHECK(ui::AdjustedStart(kTick) == kTick - 5000);
  CHECK(ui::AdjustedStart(1000) == 0xFFFFF060u);  // the wrap: 1000 - 5000
  CHECK(ui::AdjustedStart(5000) == 0);
  // the game's own compare (unsigned age >= 5000) fires at the adjusted start, and the rule does not adjust again
  CHECK(uint32_t(kTick - ui::AdjustedStart(kTick)) >= 5000u);
  CHECK(!ui::EarlyText(kTick, ui::AdjustedStart(kTick)));
  CHECK(!ui::EarlyText(1000, ui::AdjustedStart(1000)));
}

// P1's gate: S+0 == 3, S+56 == 1, S+12 == 0, age in range. Each conjunct false ALONE (age 1000) gives no adjust; the
// one-sided versions of each == gate (>=, <=) are excluded by a value on each side. Fix 1 (F3): the step's argument
// (sub_824BF230's r30, `cmpwi r30,0; beq` recomp.16.cpp:14113-14116) must be non-zero: 0 alone gives no adjust; a
// value with the sign bit set adjusts (excludes a signed `> 0` test).
void P1Gate() {
  g_test = "P1Gate";
  const ui::SView on{3, 1, 0, 1};
  CHECK(ui::SEarlyGate(on));
  CHECK(ui::P1Adjust(on, kTick, kTick - 1000));
  CHECK(!ui::P1Adjust(ui::SView{2, 1, 0, 1}, kTick, kTick - 1000));
  CHECK(!ui::P1Adjust(ui::SView{4, 1, 0, 1}, kTick, kTick - 1000));
  CHECK(!ui::P1Adjust(ui::SView{0, 1, 0, 1}, kTick, kTick - 1000));
  CHECK(!ui::P1Adjust(ui::SView{3, 0, 0, 1}, kTick, kTick - 1000));
  CHECK(!ui::P1Adjust(ui::SView{3, 2, 0, 1}, kTick, kTick - 1000));
  CHECK(!ui::P1Adjust(ui::SView{3, 1, 1, 1}, kTick, kTick - 1000));
  CHECK(!ui::P1Adjust(on, kTick, kTick - 400));
  CHECK(!ui::P1Adjust(on, kTick, kTick - 5000));
  CHECK(!ui::P1Adjust(on, kTick, kTick + 3));
  CHECK(!ui::SEarlyGate(ui::SView{3, 1, 1, 1}));
  CHECK(!ui::SEarlyGate(ui::SView{4, 1, 0, 1}));
  CHECK(!ui::P1Adjust(ui::SView{3, 1, 0, 0}, kTick, kTick - 1000));  // F3: argument 0
  CHECK(!ui::SEarlyGate(ui::SView{3, 1, 0, 0}));
  CHECK(ui::P1Adjust(ui::SView{3, 1, 0, 0x80000000u}, kTick, kTick - 1000));
}

// P3's gate: board wait screen, u8 WB+48 == 0, u8 WB+49 == 0, WB+44 in [0, 1063), age in range. Each conjunct false
// alone; the text id's bounds on both sides (0 and 1062 adjust, -1 and 1063 do not).
void P3Gate() {
  g_test = "P3Gate";
  const ui::WView on{true, 0, 0, 5};
  CHECK(ui::WEarlyGate(on));
  CHECK(ui::P3Adjust(on, kTick, kTick - 1000));
  CHECK(!ui::P3Adjust(ui::WView{false, 0, 0, 5}, kTick, kTick - 1000));
  CHECK(!ui::P3Adjust(ui::WView{true, 1, 0, 5}, kTick, kTick - 1000));
  CHECK(!ui::P3Adjust(ui::WView{true, 0, 1, 5}, kTick, kTick - 1000));
  CHECK(!ui::P3Adjust(ui::WView{true, 0, 0, -1}, kTick, kTick - 1000));
  CHECK(!ui::P3Adjust(ui::WView{true, 0, 0, 1063}, kTick, kTick - 1000));
  CHECK(ui::P3Adjust(ui::WView{true, 0, 0, 0}, kTick, kTick - 1000));
  CHECK(ui::P3Adjust(ui::WView{true, 0, 0, 1062}, kTick, kTick - 1000));
  CHECK(!ui::P3Adjust(on, kTick, kTick - 499));
  CHECK(!ui::P3Adjust(on, kTick, kTick - 5000));
  CHECK(ui::P3Adjust(on, 0, 0xFFFFFC18u));  // the wrap adjusts
}

// The filter: only the board wait screen's poll (vtable 0x822993A8 +44 = 0x824AAAE0). Excludes a check of the Live
// session wait's poll 0x824AB200 (vtable 0x8229945C +44) or of a nearby address.
void BoardWaitFilter() {
  g_test = "BoardWaitFilter";
  CHECK(ui::IsBoardWait(0x824AAAE0u));
  CHECK(!ui::IsBoardWait(0x824AB200u));
  CHECK(!ui::IsBoardWait(0x824AAAE4u));
  CHECK(!ui::IsBoardWait(0));
}

// Take in state 4, push in state 5 once over two frames; the raise happens once (excludes raise-every-frame and
// push-every-frame); no second take while a mark is held.
void P2TakeThenPushOnce() {
  g_test = "P2TakeThenPushOnce";
  ui::FailText f;
  CHECK(f.Before(4, kO, 0) == Act::kTake);
  f.Took(true);
  CHECK(f.taken() && !f.pushed());
  ui::FailText::After a = f.AfterOriginal(5);
  CHECK(a.push && a.raise);
  CHECK(f.Pushed(true));
  CHECK(f.Before(5, 0, 120) == Act::kNone);  // frame 2: nothing before
  a = f.AfterOriginal(5);
  CHECK(!a.push && !a.raise);                // frame 2: no second push, no second raise
  CHECK(f.Before(4, kO, 0) == Act::kPop);    // no second take while pushed: fix 1 (F1) pops the stale text first
}

// Fix 1 (F2): no second take while a mark is held and nothing is pushed (the `!taken_` arm; equivalent on reachable
// inputs, since state 4 stores 5 in the same call: a documenting row).
void P2NoSecondTakeWhileTaken() {
  g_test = "P2NoSecondTakeWhileTaken";
  ui::FailText f;
  f.Took(true);
  CHECK(f.Before(4, kO, 0) == Act::kNone);
}

// Fix 1 (F4): a push the game refused (the message text read back differs from ours) is never popped, raises nothing
// and spends the take. Excludes "pushed on a refused push" (the pops at the leaving frame and after state 5) and "the
// take kept" (a push every frame, no next take).
void P2RefusedPush() {
  g_test = "P2RefusedPush";
  ui::FailText f;
  CHECK(f.Before(4, kO, 0) == Act::kTake);
  f.Took(true);
  CHECK(f.AfterOriginal(5).push);
  CHECK(!f.Pushed(false));                  // refused: no raise, the "refused" line
  CHECK(!f.pushed() && !f.taken());         // the take is spent
  CHECK(!f.AfterOriginal(5).push);          // frame 2: no second push
  CHECK(f.Before(5, 0, 1) == Act::kNone);   // the leaving frame: no pop
  CHECK(f.Before(5, 0, 0) == Act::kNone);
  CHECK(f.Before(6, 0, 0) == Act::kNone);   // after state 5: no stale-text pop either
  CHECK(f.Before(4, kO, 0) == Act::kTake);  // the next failure takes again
  ui::FailText g;
  g.Took(true);
  CHECK(g.Pushed(true));  // accepted: raise and the "failure text" line
  CHECK(g.pushed() && g.taken());
}

// Fix 1 (F1): our text still up on a frame whose state is not 5 (S abandoned or re-initialised in the countdown) pops at
// once; after that pop a state-4 frame takes (the hook asks Before again), and nothing pops twice. Excludes "no reset
// when not 5".
void P2StalePushPops() {
  g_test = "P2StalePushPops";
  ui::FailText f;
  f.Took(true);
  CHECK(f.Pushed(true));
  CHECK(f.Before(5, 0, 50) == Act::kNone);  // the countdown: nothing
  CHECK(f.Before(3, kO, 50) == Act::kPop);  // waiting again (re-initialised): our text pops
  CHECK(f.Before(0, 0, 0) == Act::kPop);    // S init's state 0 (sub_824BEE48 stores 0 at S+0, recomp.16.cpp:13333)
  CHECK(f.Before(6, 0, 0) == Act::kPop);    // past state 5 without our pop
  CHECK(f.Before(4, kO, 0) == Act::kPop);   // the next failure's state 4: the pop first ...
  f.Popped();
  CHECK(!f.taken() && !f.pushed());
  CHECK(f.Before(4, kO, 0) == Act::kTake);  // ... then this frame's take
  CHECK(f.Before(3, kO, 0) == Act::kNone);  // reset: no second pop
}

// R342 (fix 1, F6): our text is taken down only while the game's message text still shows ours; the latch clears either
// way. Excludes "take down without the check" and "latch kept when the text is gone" (a pop on a later frame). Fix 3:
// Release returns Leave; "ours still up" with no snapshot is now kClose (R345), and the "gone" rows carry a matching
// snapshot so a version that ignores the text match would answer kPop.
void P2PopOnlyWhileShown() {
  g_test = "P2PopOnlyWhileShown";
  ui::FailText f;  // ours still up at the leaving frame, nothing saved: taken down (closed)
  f.Took(true);
  CHECK(f.Pushed(true));
  CHECK(f.Before(5, 0, 1) == Act::kPop);
  CHECK(f.Release(true, 1, false) == Leave::kClose);
  CHECK(!f.pushed() && !f.taken());
  ui::FailText g;  // replaced or removed by the game: nothing called, latch cleared, nothing later
  g.Took(true);
  g.Saved(true);
  CHECK(g.Pushed(true));
  CHECK(g.Before(5, 0, 1) == Act::kPop);
  CHECK(g.Release(false, 1, true) == Leave::kNone);
  CHECK(!g.pushed() && !g.taken() && !g.saved());
  CHECK(g.Before(5, 0, 0) == Act::kNone);
  CHECK(g.Before(6, 0, 0) == Act::kNone);
  ui::FailText h;  // F1's stale case with the text replaced: nothing called, then this frame's take
  h.Took(true);
  CHECK(h.Pushed(true));
  CHECK(h.Before(4, kO, 0) == Act::kPop);
  CHECK(h.Release(false, 1, false) == Leave::kNone);
  CHECK(h.Before(4, kO, 0) == Act::kTake);
  CHECK(h.Before(3, kO, 0) == Act::kNone);
}

// R343 (fix 2): the game's close (sub_823B2EF0, recomp.7.cpp:24297-24301) sets the kind word to 0x7FFFFFFF and leaves
// the text: text match + kind 0x7FFFFFFF -> nothing called, latch cleared (the "gone" line). Another kind (3, the other
// kind the push's priority rule groups with 1) does not count either. Excludes "kind ignored" (a matching snapshot is
// given, so that version answers kPop).
void P2PopOnlyWhileCurrent() {
  g_test = "P2PopOnlyWhileCurrent";
  ui::FailText f;
  f.Took(true);
  f.Saved(true);
  CHECK(f.Pushed(true));
  CHECK(f.Before(5, 0, 1) == Act::kPop);
  CHECK(f.Release(true, 0x7FFFFFFFu, true) == Leave::kNone);
  CHECK(!f.pushed() && !f.taken());
  CHECK(f.Before(5, 0, 0) == Act::kNone);
  ui::FailText g;
  g.Took(true);
  g.Saved(true);
  CHECK(g.Pushed(true));
  CHECK(g.Release(true, 3, true) == Leave::kNone);
  CHECK(g.Release(false, 0x7FFFFFFFu, true) == Leave::kNone);
  CHECK(!g.pushed() && !g.taken());
}

// Fix 3 (R344, R345): ours current at the leave frame is popped only when our push's snapshot is valid AND the history
// slot still equals it; otherwise closed. Each row names the wrong version it excludes.
void P2LeaveRule() {
  g_test = "P2LeaveRule";
  ui::FailText a;  // row 1 (R344): no snapshot -> close, even if the caller says "matches" (excludes close_never and
  a.Took(true);    // a rule on saved_matches alone; at a845222 Release said pop)
  CHECK(a.Pushed(true));
  CHECK(!a.saved());
  CHECK(a.Before(5, 0, 1) == Act::kPop);
  CHECK(a.Release(true, 1, true) == Leave::kClose);
  ui::FailText a2;  // row 1 with Saved(false) said explicitly
  a2.Took(true);
  a2.Saved(false);
  CHECK(a2.Pushed(true));
  CHECK(a2.Release(true, 1, false) == Leave::kClose);
  ui::FailText b;  // row 2: snapshot valid, history equals it -> pop (excludes pop_never)
  b.Took(true);
  b.Saved(true);
  CHECK(b.Pushed(true));
  CHECK(b.saved());
  CHECK(b.Before(5, 0, 1) == Act::kPop);
  CHECK(b.Release(true, 1, true) == Leave::kPop);
  CHECK(!b.saved() && !b.pushed() && !b.taken());
  b.Took(true);  // the next failure without a snapshot: the old one is spent (excludes Popped keeping saved_)
  CHECK(b.Pushed(true));
  CHECK(b.Release(true, 1, true) == Leave::kClose);
  ui::FailText c;  // row 3 (stale A): snapshot valid, history differs -> close (excludes saved_ignored)
  c.Took(true);
  c.Saved(true);
  CHECK(c.Pushed(true));
  CHECK(c.Release(true, 1, false) == Leave::kClose);
  ui::FailText d;  // row 4: text gone -> nothing; kind 0x7FFFFFFF with the text matching -> nothing
  d.Took(true);
  d.Saved(true);
  CHECK(d.Pushed(true));
  CHECK(d.Release(false, 1, true) == Leave::kNone);
  d.Took(true);
  d.Saved(true);
  CHECK(d.Pushed(true));
  CHECK(d.Release(true, 0x7FFFFFFFu, true) == Leave::kNone);
  CHECK(d.Release(true, 0x7FFFFFFFu, false) == Leave::kNone);
  ui::FailText e;  // row 6: fix 1's stale pop outside state 5 reaches the same rule (state 3, no snapshot -> close)
  e.Took(true);
  CHECK(e.Pushed(true));
  CHECK(e.Before(3, kO, 50) == Act::kPop);
  CHECK(e.Release(true, 1, false) == Leave::kClose);
  CHECK(e.Before(3, kO, 50) == Act::kNone);
  ui::FailText e2;  // ... and with a snapshot still in the history slot, the same route pops
  e2.Took(true);
  e2.Saved(true);
  CHECK(e2.Pushed(true));
  CHECK(e2.Before(3, kO, 50) == Act::kPop);
  CHECK(e2.Release(true, 1, true) == Leave::kPop);
  ui::FailText r;  // row 7: a refused push discards its snapshot; the next accepted push without one closes
  r.Took(true);
  r.Saved(true);
  CHECK(!r.Pushed(false));
  CHECK(!r.saved());
  r.Took(true);
  CHECK(r.Pushed(true));
  CHECK(r.Release(true, 1, true) == Leave::kClose);
}

// Fix 3 (R345, row 5): the snapshot counts only on the push's own save terms (present != 0, kind neither 0 nor 2,
// recomp.7.cpp:22417-22431). Excludes kind2_valid, kind 0 accepted, present ignored. Fix 4 (R346, rows 1, 3, 4 and 5
// re-pinned to (present, kind, closing, same_as_pre)): the close word non-zero (excludes closing_ignored), the empty
// kind 0x7FFFFFFF (the pin flipped; excludes empty_kind_valid) and same_as_pre (excludes pre_ignored) each make it
// invalid ALONE (the other terms at their valid values); kind 3 and 0x80000000 stay valid (excludes a signed or a
// "kind >= 0x7FFFFFFF" version of the empty test).
void SnapshotValidRows() {
  g_test = "SnapshotValidRows";
  CHECK(!ui::SnapshotValid(0, 1, 0, false));
  CHECK(!ui::SnapshotValid(1, 0, 0, false));
  CHECK(!ui::SnapshotValid(1, 2, 0, false));
  CHECK(ui::SnapshotValid(1, 1, 0, false));
  CHECK(ui::SnapshotValid(1, 3, 0, false));
  CHECK(ui::SnapshotValid(0x80000000u, 1, 0, false));
  CHECK(!ui::SnapshotValid(1, 0x7FFFFFFFu, 0, false));  // fix 4 row 4: the flipped pin
  CHECK(ui::SnapshotValid(1, 0x80000000u, 0, false));
  CHECK(!ui::SnapshotValid(1, 1, 1, false));            // fix 4 row 3: a message in its own close fade
  CHECK(!ui::SnapshotValid(1, 1, 0x80000000u, false));
  CHECK(!ui::SnapshotValid(1, 1, 0, true));             // fix 4 row 1: S's pop of its loading text changed nothing
}

// Fix 4 (R346): `same_as_pre` = SameMessage(snapshot, pre). Excludes a kind-only, a text-only and a "units ignored"
// compare (a shorter text that is a prefix, the terminators not compared), and a compare that stops at the first unit.
void SameMessageRows() {
  g_test = "SameMessageRows";
  const uint16_t loading[] = {u'D', u'o', u'w', u'n', 0};
  const uint16_t loading2[] = {u'D', u'o', u'w', u'n', 0};
  const uint16_t older[] = {u'D', u'o', u'w', u'x', 0};
  const uint16_t prefix[] = {u'D', u'o', u'w', 0};
  CHECK(ui::SameMessage(1, loading, 5, 1, loading2, 5));
  CHECK(!ui::SameMessage(1, loading, 5, 3, loading2, 5));  // the kind differs
  CHECK(!ui::SameMessage(1, loading, 5, 1, older, 5));     // the last unit before the terminator differs
  CHECK(!ui::SameMessage(1, loading, 3, 1, prefix, 4));    // the unit counts differ (equal over the first 3)
}

// Fix 4 (R346) row 1 through the leave: S's state-4 pop left its loading text current (same_as_pre), our push saved it,
// so at our leave the history equals the snapshot; the snapshot is invalid, so ours closes (at 647b196: valid, kPop,
// "loading" re-shown for good). Row 2: S's pop re-showed an older message (current differs from pre): valid, and with
// the history still equal our leave pops it back.
void P2LeaveAfterLoadingText() {
  g_test = "P2LeaveAfterLoadingText";
  ui::FailText f;
  f.Took(true);
  f.Saved(ui::SnapshotValid(1, 1, 0, true));
  CHECK(!f.saved());
  CHECK(f.Pushed(true));
  CHECK(f.Before(5, 0, 1) == Act::kPop);
  CHECK(f.Release(true, 1, true) == Leave::kClose);
  ui::FailText g;
  g.Took(true);
  g.Saved(ui::SnapshotValid(1, 1, 0, false));
  CHECK(g.saved());
  CHECK(g.Pushed(true));
  CHECK(g.Before(5, 0, 1) == Act::kPop);
  CHECK(g.Release(true, 1, true) == Leave::kPop);
  ui::FailText h;  // row 3 through the leave: a message closing at our push
  h.Took(true);
  h.Saved(ui::SnapshotValid(1, 1, 1, false));
  CHECK(h.Pushed(true));
  CHECK(h.Release(true, 1, true) == Leave::kClose);
}

// Fix 5 (R347): never restore a text S itself showed and meant to remove. Row 1 (L22dq): S+16's message M was pushed
// over S's loading text L; S's first pop re-showed L, the second changed nothing, so pre = M and the message at our push
// is L = the loading record. Only the record matches -> same_as_s_own -> invalid -> ours closes (at 569e385 the rule was
// same_as_pre alone: valid, kPop, L back for good; excludes record_ignored). Row 4: the record unknown (the rise's read
// failed) -> invalid whatever the texts (excludes unknown_valid). Row 5: S's pop re-showed an older message O that
// differs from pre and from the record -> valid, history equal -> kPop (a guard row: it passes at 569e385 too, which had
// no record; it excludes a version that makes every snapshot after a rise invalid). Each SameAsSOwn term alone counts.
void SOwnRows() {
  g_test = "SOwnRows";
  const uint16_t m[] = {u'M', u's', u'g', 0};
  const uint16_t loading[] = {u'D', u'o', u'w', u'n', 0};
  const uint16_t at_push[] = {u'D', u'o', u'w', u'n', 0};
  const uint16_t older[] = {u'O', u'l', u'd', 0};
  // row 1: the precondition first (only the record matches the message at our push)
  const bool pre1 = ui::SameMessage(1, at_push, 5, 1, m, 4);
  const bool rec1 = ui::SameMessage(1, at_push, 5, 1, loading, 5);
  CHECK(!pre1 && rec1);
  const bool own1 = ui::SameAsSOwn(pre1, false, rec1);
  CHECK(own1);
  CHECK(!ui::SnapshotValid(1, 1, 0, own1));
  ui::FailText f;
  f.Took(true);
  f.Saved(ui::SnapshotValid(1, 1, 0, own1));
  CHECK(!f.saved());
  CHECK(f.Pushed(true));
  CHECK(f.Before(5, 0, 1) == Act::kPop);
  CHECK(f.Release(true, 1, true) == Leave::kClose);
  // row 4: the record unknown -> invalid, even with neither text matching
  CHECK(ui::SameAsSOwn(false, true, false));
  ui::FailText g;
  g.Took(true);
  g.Saved(ui::SnapshotValid(1, 1, 0, ui::SameAsSOwn(false, true, false)));
  CHECK(!g.saved());
  CHECK(g.Pushed(true));
  CHECK(g.Release(true, 1, true) == Leave::kClose);
  // row 5: the re-show case still pops
  const bool pre5 = ui::SameMessage(1, older, 4, 1, m, 4);
  const bool rec5 = ui::SameMessage(1, older, 4, 1, loading, 5);
  CHECK(!pre5 && !rec5);
  const bool own5 = ui::SameAsSOwn(pre5, false, rec5);
  CHECK(!own5);
  ui::FailText h;
  h.Took(true);
  h.Saved(ui::SnapshotValid(1, 1, 0, own5));
  CHECK(h.saved());
  CHECK(h.Pushed(true));
  CHECK(h.Before(5, 0, 1) == Act::kPop);
  CHECK(h.Release(true, 1, true) == Leave::kPop);
  // each term alone (excludes a term dropped: fix 4's pre among them)
  CHECK(ui::SameAsSOwn(true, false, false));
  CHECK(ui::SameAsSOwn(false, false, true));
  CHECK(!ui::SameAsSOwn(false, false, false));
}

// Fix 5 (R347 (i)), row 2: `pre` is taken when S+16 != 0 OR S+12 != 0; an unreadable word counts as non-zero. At
// 569e385 the gate read S+12 alone: (0, 5) and (0, unreadable) were not taken (excludes s16_gate_dropped). 0x80000000
// excludes a signed `> 0` test.
void PreTakenRows() {
  g_test = "PreTakenRows";
  CHECK(ui::PreTaken(0u, 5u));           // row 2: only S+16 set
  CHECK(ui::PreTaken(0u, 0x80000000u));
  CHECK(ui::PreTaken(0u, std::nullopt));  // S+16 unreadable
  CHECK(ui::PreTaken(1u, 0u));           // fix 4's case: S+12 set alone
  CHECK(ui::PreTaken(std::nullopt, 0u));  // S+12 unreadable
  CHECK(ui::PreTaken(1u, 5u));
  CHECK(!ui::PreTaken(0u, 0u));           // nothing for S to pop: no pre
}

// Fix 5 (R347 (ii)), row 3: the loading record is written only at a rise of S+12 from a readable 0 (before the
// original) to a readable 1 (after it). Chosen and pinned: unreadable on either side is no rise (the record keeps what
// it held). (1, 1) excludes rose_any (a record on every state-3 frame with S+12 == 1); (0, 2) excludes `after != 0`.
void LoadingRoseRows() {
  g_test = "LoadingRoseRows";
  CHECK(ui::LoadingRose(0u, 1u));
  CHECK(!ui::LoadingRose(1u, 1u));
  CHECK(!ui::LoadingRose(0u, 0u));
  CHECK(!ui::LoadingRose(1u, 0u));
  CHECK(!ui::LoadingRose(0u, 2u));
  CHECK(!ui::LoadingRose(std::nullopt, 1u));
  CHECK(!ui::LoadingRose(0u, std::nullopt));
  CHECK(!ui::LoadingRose(std::nullopt, std::nullopt));
}

// State 5 with O already null and no take: nothing (a "read O in state 5" version never takes, so the row above kills
// it; this one kills a version that takes in state 5 with a request still there).
void P2NothingInStateFive() {
  g_test = "P2NothingInStateFive";
  ui::FailText f;
  CHECK(f.Before(5, 0, 30) == Act::kNone);
  CHECK(f.Before(5, kO, 30) == Act::kNone);
  CHECK(f.Before(3, kO, 30) == Act::kNone);
  CHECK(f.Before(6, kO, 30) == Act::kNone);
  const ui::FailText::After a = f.AfterOriginal(5);
  CHECK(!a.push && !a.raise);
  CHECK(f.Before(4, 0, 0) == Act::kNone);  // state 4 with no request object: nothing to take
}

// No take (a forced close, or a failure that was not the stand-in's): nothing is pushed and nothing is popped.
void P2NoTakeNothing() {
  g_test = "P2NoTakeNothing";
  ui::FailText f;
  CHECK(f.Before(4, kO, 0) == Act::kTake);
  f.Took(false);
  const ui::FailText::After a = f.AfterOriginal(5);
  CHECK(!a.push && !a.raise);
  CHECK(f.Before(5, 0, 1) == Act::kNone);  // the leaving frame: no pop without a push
  CHECK(f.Before(5, 0, 0) == Act::kNone);
}

// A pop only after a push (excludes pop-without-push): taken but not pushed (state after 4 was not 5) pops nothing.
void P2PopOnlyAfterPush() {
  g_test = "P2PopOnlyAfterPush";
  ui::FailText f;
  f.Took(true);
  CHECK(!f.AfterOriginal(4).push);  // the state after must be 5
  CHECK(!f.AfterOriginal(6).push);
  CHECK(f.Before(5, 0, 1) == Act::kNone);
}

// The pop boundary: S+92 == 1 (the game's r11 = 0, signed <= 0: state 5 leaves) pops; == 2 does not; 0 pops (the game
// leaves at once too). Excludes `count <= 0`, `count - 1 < 0` and an unsigned test.
void P2PopBoundary() {
  g_test = "P2PopBoundary";
  ui::FailText f;
  f.Took(true);
  CHECK(f.Pushed(true));
  CHECK(f.Before(5, 0, 2) == Act::kNone);
  CHECK(f.Before(5, 0, 120) == Act::kNone);
  CHECK(f.Before(5, 0, 1) == Act::kPop);
  CHECK(f.Before(5, 0, 0) == Act::kPop);
  CHECK(f.Before(5, 0, 0x80000000u) == Act::kNone);  // the game's signed r11 = 0x7FFFFFFF > 0
  CHECK(f.Before(4, 0, 1) == Act::kPop);             // the countdown pop is state 5's; outside 5 fix 1 (F1) pops at once
  f.Popped();
  CHECK(!f.taken() && !f.pushed());
  CHECK(f.Before(5, 0, 1) == Act::kNone);  // popped once
  CHECK(f.Before(4, kO, 0) == Act::kTake); // the next wait takes again
}

// W's take and swap (R340): only the board wait screen, only before its dialog is up, only with O; the swap only while
// armed and only at the error method's own call (lr 0x824AAC20).
void WFailure() {
  g_test = "WFailure";
  CHECK(ui::WTakeGate(true, 0, kO));
  CHECK(!ui::WTakeGate(false, 0, kO));
  CHECK(!ui::WTakeGate(true, 1, kO));
  CHECK(!ui::WTakeGate(true, 0, 0));
  CHECK(ui::SwapText(true, 0x824AAC20u));
  CHECK(!ui::SwapText(false, 0x824AAC20u));
  CHECK(!ui::SwapText(true, 0x824AAC24u));
  CHECK(!ui::SwapText(true, 0x824BF42Cu));  // S's own push site
}

// The addresses and the text, written out from the generated code and the brief (an edit of a constant goes red here).
void Constants() {
  g_test = "Constants";
  CHECK(ui::kS == 0x8341F3E8u);
  CHECK(ui::kSState == 0 && ui::kSStart == 8 && ui::kSTextUp == 12 && ui::kSRequest == 28 && ui::kSInner == 56 &&
        ui::kSCount == 92);
  CHECK(ui::kBoardW == 0x83405144u && ui::kBoardWRequest == 0x83405148u);
  CHECK(ui::kVtablePoll == 44 && ui::kBoardPoll == 0x824AAAE0u);
  CHECK(ui::kWbStart == 40 && ui::kWbTextId == 44 && ui::kWbTextUp == 48 && ui::kWbErrorUp == 49);
  CHECK(ui::kWDialogReturn == 0x824AAC20u && ui::kOverlapped == 4 && ui::kFailFrames == 120);
  CHECK(ui::kEarlyMs == 500 && ui::kGameMs == 5000);
  CHECK(ui::kMessageText == 0x831A5998u);  // fix 1 (F4): lis r11,-31974 + addi 22936 (recomp.7.cpp:22378-22384)
  CHECK(ui::kMessageKind == 0x82C79B1Cu && ui::kPushKind == 1);  // fix 2: lis r22,-32056 - 25828 (recomp.7.cpp:22472)
  // fix 3: present word lis -31974 + 22928; history slot lis -31996 + 144, text +8; the text buffer's 256 units
  CHECK(ui::kMessagePresent == 0x831A5990u && ui::kHistoryKind == 0x83040090u && ui::kHistoryText == 0x83040098u);
  CHECK(ui::kTextBufferUnits == 256);
  // fix 4: the close word lis -31974 + 22932 (sub_823B3570 stores 1, recomp.7.cpp:24335-24358); the empty kind
  CHECK(ui::kMessageClosing == 0x831A5994u && ui::kEmptyKind == 0x7FFFFFFFu);
  CHECK(ui::kSOther == 16);  // fix 5: lwz r11,16(r31), recomp.16.cpp:13767 (S's state-4 call) and :14123
  const std::u16string_view want = u"Failed to connect to the leaderboards. Please try again.";
  const std::u16string_view got(ui::kFailureText, sizeof(ui::kFailureText) / sizeof(char16_t) - 1);
  CHECK(got == want && got.size() == 56);
  CHECK(ui::kFailureText[sizeof(ui::kFailureText) / sizeof(char16_t) - 1] == 0);
}

// ---- M1 U16b-1 (R358; design 2026-11-28-world-ranking-message-design.md G2): the no-world text ----
namespace bf = doa4::rp::board_fail;
using Kind = bf::FailKind;

// W's dialog text by the mark's kind. Wrong: kNoWorld given the failure text, kNone given any text.
void KindPicksText() {
  g_test = "KindPicksText";
  CHECK(ui::WTextFor(Kind::kDownload) == ui::WText::kFailure);
  CHECK(ui::WTextFor(Kind::kNoWorld) == ui::WText::kNoWorld);
  CHECK(ui::WTextFor(Kind::kNone) == ui::WText::kNone);
}

// Screen S (grade) takes only a download failure's mark; a no-world mark is never S's. Wrong: any mark taken (kNoWorld
// true), kNone taken.
void SRefusesNoWorld() {
  g_test = "SRefusesNoWorld";
  CHECK(ui::STakes(Kind::kDownload));
  CHECK(!ui::STakes(Kind::kNoWorld));
  CHECK(!ui::STakes(Kind::kNone));
}

// The text, exact (the plan's Global constraints, D 2 G2), unit by unit with its terminator: 37 units and the zero.
// The B3 failure text is unchanged.
void NoWorldTextExact() {
  g_test = "NoWorldTextExact";
  constexpr char16_t kWant[] = u"World rankings are not available yet.";
  constexpr size_t kUnits = sizeof(kWant) / sizeof(char16_t);
  CHECK(kUnits == 38);
  CHECK(sizeof(ui::kNoWorldText) / sizeof(char16_t) == kUnits);
  if (sizeof(ui::kNoWorldText) / sizeof(char16_t) == kUnits) {
    size_t differ = 0;
    for (size_t i = 0; i < kUnits; ++i) differ += ui::kNoWorldText[i] != kWant[i];
    CHECK(differ == 0);
  }
  CHECK(ui::kNoWorldText[sizeof(ui::kNoWorldText) / sizeof(char16_t) - 1] == 0);
  const std::u16string_view failure(ui::kFailureText, sizeof(ui::kFailureText) / sizeof(char16_t) - 1);
  CHECK(failure == u"Failed to connect to the leaderboards. Please try again." && failure.size() == 56);
}

// The failed-mark list (rp_board_fail.h FailMarks, at most 16 = rp_live.cpp:227 kMaxFailedMarks): each mark keeps its
// kind until taken; Take removes it; Clear forgets it; a re-mark takes the new kind in place (one entry, no drop at
// full); a full list drops the OLDEST. Wrong: Take not removing, Clear doing nothing, a re-mark added twice or keeping
// the old kind, the newest (or the new mark) dropped when full, a bound of 15 or 17.
void MarkListKinds() {
  g_test = "MarkListKinds";
  constexpr uint32_t kA = 0x40001234, kB = 0x40005678;
  CHECK(bf::FailMarks::kMax == 16);
  {
    bf::FailMarks m;
    CHECK(m.size() == 0 && m.Take(kA) == Kind::kNone);
    m.Mark(kA, Kind::kNoWorld);
    m.Mark(kB, Kind::kDownload);
    CHECK(m.size() == 2);
    CHECK(m.Take(kA) == Kind::kNoWorld);
    CHECK(m.Take(kB) == Kind::kDownload);
    CHECK(m.Take(kA) == Kind::kNone);
    CHECK(m.size() == 0);
  }
  {
    bf::FailMarks m;
    m.Mark(kA, Kind::kDownload);
    m.Mark(kB, Kind::kDownload);
    m.Clear(kA);
    CHECK(m.size() == 1 && m.Take(kA) == Kind::kNone);
    CHECK(m.Take(kB) == Kind::kDownload);  // Clear forgets only its own
  }
  {
    bf::FailMarks m;
    m.Mark(kA, Kind::kDownload);
    m.Mark(kA, Kind::kNoWorld);
    CHECK(m.size() == 1);
    CHECK(m.Take(kA) == Kind::kNoWorld);
    CHECK(m.size() == 0);
  }
  {
    bf::FailMarks m;
    for (uint32_t i = 1; i <= 16; ++i) m.Mark(0x9000 + i, i % 2 ? Kind::kDownload : Kind::kNoWorld);
    CHECK(m.size() == 16);
    // Re-marks at full (1 and 5 held kDownload): in place, nothing dropped. Task 1 review Minor 1 (R363 (1)): the OLDEST
    // is re-marked, so its age is pinned: kept, 1 is still the oldest and the 17th drops it. Wrong: a re-mark moved to
    // the newest end (1 kept with kNoWorld, 2 dropped).
    m.Mark(0x9001, Kind::kNoWorld);
    m.Mark(0x9000 + 5, Kind::kNoWorld);
    CHECK(m.size() == 16);
    m.Mark(0x9000 + 17, Kind::kDownload);  // the 17th distinct mark: the oldest (1, re-marked in place) dropped
    CHECK(m.size() == 16);
    CHECK(m.Take(0x9001) == Kind::kNone);
    CHECK(m.Take(0x9000 + 17) == Kind::kDownload);
    CHECK(m.Take(0x9002) == Kind::kNoWorld);  // the second oldest kept
    CHECK(m.Take(0x9000 + 5) == Kind::kNoWorld);  // the re-mark's kind
    CHECK(m.Take(0x9000 + 16) == Kind::kNoWorld);
    CHECK(m.size() == 12);
  }
  // A Take keeps the rest in age order, so the drop at full takes the oldest (M1 U16b-1, final review Minor 1).
  {
    bf::FailMarks m;
    for (uint32_t i = 1; i <= 16; ++i) m.Mark(0x9000 + i, Kind::kDownload);
    CHECK(m.Take(0x9008) == Kind::kDownload);
    m.Mark(0x9011, Kind::kNoWorld);
    m.Mark(0x9012, Kind::kNoWorld);
    m.Mark(0x9013, Kind::kNoWorld);
    CHECK(m.size() == 16);
    CHECK(m.Take(0x9001) == Kind::kNone);
    CHECK(m.Take(0x9002) == Kind::kNone);
    CHECK(m.Take(0x9003) == Kind::kDownload);
    CHECK(m.Take(0x9010) == Kind::kDownload);
    CHECK(m.Take(0x9011) == Kind::kNoWorld);
  }
}

}  // namespace

int main() {
  EarlyTextAges();
  AdjustedStartRows();
  P1Gate();
  P3Gate();
  BoardWaitFilter();
  P2TakeThenPushOnce();
  P2NoSecondTakeWhileTaken();
  P2RefusedPush();
  P2StalePushPops();
  P2PopOnlyWhileShown();
  P2PopOnlyWhileCurrent();
  P2LeaveRule();
  SnapshotValidRows();
  SameMessageRows();
  P2LeaveAfterLoadingText();
  SOwnRows();
  PreTakenRows();
  LoadingRoseRows();
  P2NothingInStateFive();
  P2NoTakeNothing();
  P2PopOnlyAfterPush();
  P2PopBoundary();
  WFailure();
  Constants();
  KindPicksText();
  SRefusesNoWorld();
  NoWorldTextExact();
  MarkListKinds();
  if (g_failures == 0) {
    std::printf("PASSED: %d checks, 0 failures\n", g_checks);
    return 0;
  }
  std::printf("FAILED: %d checks, %d failures\n", g_checks, g_failures);
  return 1;
}
