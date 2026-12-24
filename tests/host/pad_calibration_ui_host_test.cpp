// Standalone host test for src/doa4_pad_calibration_ui.cpp (pure C++, no SDK, no ImGui).
#include "doa4_pad_calibration_ui.h"

#include <cstdio>

namespace {

int g_checks = 0;
int g_failures = 0;

void Check(bool ok, const char* expr, int line) {
  ++g_checks;
  if (!ok) {
    ++g_failures;
    std::fprintf(stderr, "FAIL line %d: %s\n", line, expr);
  }
}

#define EXPECT(expr) Check((expr), #expr, __LINE__)

using namespace doa4::pad_cal_ui;

void TestHeldAButtonEntryGuard() {
  // Review Focus #2: A button held when opening the wizard must NOT skip Step 1.
  Wizard wiz;
  EXPECT(!wiz.Active());
  EXPECT(wiz.CurrentStep() == Step::kIdle);

  wiz.Start(kButtonA);
  EXPECT(wiz.Active());
  EXPECT(wiz.CurrentStep() == Step::kHoldCenter);

  // Frame while A is still held -> stays on Step 1.
  Result r1 = wiz.Poll({kButtonA, 0, 0, 0, 0}, true);
  EXPECT(!r1.finished && !r1.cancelled);
  EXPECT(wiz.CurrentStep() == Step::kHoldCenter);

  // Release A -> stays on Step 1.
  Result r2 = wiz.Poll({0, 0, 0, 0, 0}, true);
  EXPECT(!r2.finished && !r2.cancelled);
  EXPECT(wiz.CurrentStep() == Step::kHoldCenter);

  // Fresh A press -> advances to Step 2.
  Result r3 = wiz.Poll({kButtonA, 120, -80, -50, 60}, true);
  EXPECT(!r3.finished && !r3.cancelled);
  EXPECT(wiz.CurrentStep() == Step::kSweepRim);
  EXPECT(wiz.Left().center_x == 120 && wiz.Left().center_y == -80);
  EXPECT(wiz.Right().center_x == -50 && wiz.Right().center_y == 60);

  // A still held on Step 2 must NOT immediately finish.
  Result r4 = wiz.Poll({kButtonA, 120, -80, -50, 60}, true);
  EXPECT(!r4.finished && !r4.cancelled);
  EXPECT(wiz.CurrentStep() == Step::kSweepRim);
}

void TestStep1CenterValidation() {
  Wizard wiz;
  wiz.Start(0);

  // Stick deflected past kMaxCenterOffset (16384) -> rejected with warning, stays on Step 1.
  Result bad_l = wiz.Advance({0, 20000, 0, 0, 0});
  EXPECT(!bad_l.finished && !bad_l.cancelled);
  EXPECT(wiz.CurrentStep() == Step::kHoldCenter);
  EXPECT(!wiz.Warning().empty());

  Result bad_r = wiz.Advance({0, 0, 0, 0, -16385});
  EXPECT(!bad_r.finished && !bad_r.cancelled);
  EXPECT(wiz.CurrentStep() == Step::kHoldCenter);
  EXPECT(!wiz.Warning().empty());

  // Valid resting sticks -> advances and clears warning.
  Result ok = wiz.Advance({0, 500, -400, -300, 200});
  EXPECT(!ok.finished && !ok.cancelled);
  EXPECT(wiz.CurrentStep() == Step::kSweepRim);
  EXPECT(wiz.Warning().empty());
  EXPECT(wiz.Left().center_x == 500 && wiz.Left().min_x == 500 && wiz.Left().max_x == 500);
  EXPECT(wiz.Left().center_y == -400 && wiz.Left().min_y == -400 && wiz.Left().max_y == -400);
  EXPECT(wiz.Right().center_x == -300 && wiz.Right().min_x == -300 && wiz.Right().max_x == -300);
}

void TestStep2RimSweepAndPartialFinish() {
  Wizard wiz;
  wiz.Start(0);
  wiz.Advance({0, 500, -400, -300, 200});
  EXPECT(wiz.CurrentStep() == Step::kSweepRim);
  EXPECT(!wiz.Left().Ready());
  EXPECT(!wiz.Right().Ready());

  // Sweep only the left stick around all 4 directions.
  wiz.Poll({0, -26000, -400, -300, 200}, true);
  EXPECT(wiz.Left().left_ok && !wiz.Left().right_ok && !wiz.Left().Ready());

  wiz.Poll({0, 25000, -400, -300, 200}, true);
  EXPECT(wiz.Left().right_ok && !wiz.Left().up_ok && !wiz.Left().Ready());

  wiz.Poll({0, 500, 24000, -300, 200}, true);
  EXPECT(wiz.Left().up_ok && !wiz.Left().down_ok && !wiz.Left().Ready());

  wiz.Poll({0, 500, -25000, -300, 200}, true);
  EXPECT(wiz.Left().down_ok && wiz.Left().Ready());
  EXPECT(!wiz.Right().Ready());

  // Fresh A finishes with Left ready (full range) and Right untouched (center-only).
  Result done = wiz.Poll({kButtonA, 500, -400, -300, 200}, true);
  EXPECT(done.finished && !done.cancelled);
  EXPECT(!wiz.Active());
  EXPECT(done.left.Ready());
  EXPECT(done.left.min_x == -26000 && done.left.max_x == 25000);
  EXPECT(done.left.min_y == -25000 && done.left.max_y == 24000);
  EXPECT(!done.right.Ready());
  EXPECT(done.right.center_x == -300 && done.right.center_y == 200);
}

void TestCancelByBAndDisconnect() {
  // Review Focus #5: B press edge cancels; held B on entry does not cancel; disconnect cancels.
  Wizard wiz;
  wiz.Start(kButtonB);
  Result held_b = wiz.Poll({kButtonB, 0, 0, 0, 0}, true);
  EXPECT(!held_b.cancelled && wiz.Active());

  wiz.Poll({0, 0, 0, 0, 0}, true);  // release B
  Result cancel_b = wiz.Poll({kButtonB, 0, 0, 0, 0}, true);
  EXPECT(cancel_b.cancelled && !cancel_b.finished && !wiz.Active());

  // Disconnect during Step 2 cancels cleanly.
  wiz.Start(0);
  wiz.Advance({0, 0, 0, 0, 0});
  EXPECT(wiz.CurrentStep() == Step::kSweepRim);
  Result disc = wiz.Poll({0, 0, 0, 0, 0}, false);
  EXPECT(disc.cancelled && !disc.finished && !wiz.Active());
}

}  // namespace

int main() {
  TestHeldAButtonEntryGuard();
  TestStep1CenterValidation();
  TestStep2RimSweepAndPartialFinish();
  TestCancelByBAndDisconnect();

  if (g_failures == 0) {
    std::printf("PASSED: %d checks, 0 failures\n", g_checks);
    return 0;
  }
  std::printf("FAILED: %d checks, %d failures\n", g_checks, g_failures);
  return 1;
}
