// Host test for the ranking board screens' pure rules (src/retail/rp_board_ui.h; real online M1 B3, Task 5, rulings
// R317-R320, R337, R340). Built and run by run_rp_board_ui_test.bat (the header alone: no .cpp of the project is
// linked). Writes no file, opens no socket.
//
// Oracles: the task brief's rows (EarlyText ages 499/500/4999/5000, a start 3 ms in the future, the wrap start
// 0xFFFFFC18 at tick 0; P1's and P3's gates with each conjunct false alone; P2's frame sequences) and the addresses read
// from the generated code (written out here as literals, never taken from the header). Each FAIL line names its test.
// Wrong versions each test excludes are named at the test.
#include "../../src/retail/rp_board_ui.h"

#include <cstdint>
#include <cstdio>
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

// R342 (fix 1, F6): the pop is called only while the game's message text still shows ours; the latch clears either way.
// Excludes "pop without the check" and "latch kept when the text is gone" (a pop on a later frame).
void P2PopOnlyWhileShown() {
  g_test = "P2PopOnlyWhileShown";
  ui::FailText f;  // ours still up at the leaving frame: pop
  f.Took(true);
  CHECK(f.Pushed(true));
  CHECK(f.Before(5, 0, 1) == Act::kPop);
  CHECK(f.Release(true, 1));
  CHECK(!f.pushed() && !f.taken());
  ui::FailText g;  // replaced or removed by the game: no pop, latch cleared, no pop later
  g.Took(true);
  CHECK(g.Pushed(true));
  CHECK(g.Before(5, 0, 1) == Act::kPop);
  CHECK(!g.Release(false, 1));
  CHECK(!g.pushed() && !g.taken());
  CHECK(g.Before(5, 0, 0) == Act::kNone);
  CHECK(g.Before(6, 0, 0) == Act::kNone);
  ui::FailText h;  // F1's stale case with the text replaced: no pop, then this frame's take
  h.Took(true);
  CHECK(h.Pushed(true));
  CHECK(h.Before(4, kO, 0) == Act::kPop);
  CHECK(!h.Release(false, 1));
  CHECK(h.Before(4, kO, 0) == Act::kTake);
  CHECK(h.Before(3, kO, 0) == Act::kNone);
}

// R343 (fix 2): the game's close (sub_823B2EF0, recomp.7.cpp:24297-24301) sets the kind word to 0x7FFFFFFF and leaves
// the text: text match + kind 0x7FFFFFFF -> no pop, latch cleared (the "gone" line). Another kind (3, the other kind the
// push's priority rule groups with 1) does not count either. Excludes "kind ignored".
void P2PopOnlyWhileCurrent() {
  g_test = "P2PopOnlyWhileCurrent";
  ui::FailText f;
  f.Took(true);
  CHECK(f.Pushed(true));
  CHECK(f.Before(5, 0, 1) == Act::kPop);
  CHECK(!f.Release(true, 0x7FFFFFFFu));
  CHECK(!f.pushed() && !f.taken());
  CHECK(f.Before(5, 0, 0) == Act::kNone);
  ui::FailText g;
  g.Took(true);
  CHECK(g.Pushed(true));
  CHECK(!g.Release(true, 3));
  CHECK(!g.Release(false, 0x7FFFFFFFu));
  CHECK(!g.pushed() && !g.taken());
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
  const std::u16string_view want = u"Failed to connect to the leaderboards. Please try again.";
  const std::u16string_view got(ui::kFailureText, sizeof(ui::kFailureText) / sizeof(char16_t) - 1);
  CHECK(got == want && got.size() == 56);
  CHECK(ui::kFailureText[sizeof(ui::kFailureText) / sizeof(char16_t) - 1] == 0);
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
  P2NothingInStateFive();
  P2NoTakeNothing();
  P2PopOnlyAfterPush();
  P2PopBoundary();
  WFailure();
  Constants();
  if (g_failures == 0) {
    std::printf("PASSED: %d checks, 0 failures\n", g_checks);
    return 0;
  }
  std::printf("FAILED: %d checks, %d failures\n", g_checks, g_failures);
  return 1;
}
