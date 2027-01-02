// Host tests for Savannah Safari (Stage 0x18, Variant 2) stampede camera shake (doa4_safari_stampede_shake.h).

#include <cmath>
#include <cstdint>
#include <cstdio>
#include <limits>

#include "../../src/doa4_safari_stampede_shake.h"

namespace ss = doa4::safari_stampede_shake;

namespace {

int g_checks = 0;
int g_failures = 0;

void Check(bool cond, const char* expr, int line) {
  ++g_checks;
  if (!cond) {
    std::printf("FAIL line %d: %s\n", line, expr);
    ++g_failures;
  }
}

#define CHECK(expr) Check((expr), #expr, __LINE__)

void TestNearActualStampedeWall() {
  // Right at SEG[93] midpoint (-15.0555, -10.0, -37.545) -> strong shake (10).
  CHECK(ss::ComputeStampedeShakePattern(-15.0f, -9.8f, -37.0f) == ss::kPatternStrong);
  // Right at west and east endpoints of SEG[93] -> strong shake (10).
  CHECK(ss::ComputeStampedeShakePattern(-23.58f, -9.8f, -34.825f) == ss::kPatternStrong);
  CHECK(ss::ComputeStampedeShakePattern(-6.531f, -9.8f, -40.265f) == ss::kPatternStrong);
  // Camera swung behind SEG[93] into the stampede herd -> strong shake (10).
  CHECK(ss::ComputeStampedeShakePattern(-15.0f, -9.8f, -43.0f) == ss::kPatternStrong);
  // Falloff tiers moving north away from SEG[93] midpoint:
  // ~2.92 m -> medium (11), ~5.78 m -> light (12), ~8.64 m -> stop (0).
  CHECK(ss::ComputeStampedeShakePattern(-15.0f, -9.8f, -34.5f) == ss::kPatternMedium);
  CHECK(ss::ComputeStampedeShakePattern(-15.0f, -9.8f, -31.5f) == ss::kPatternLight);
  CHECK(ss::ComputeStampedeShakePattern(-15.0f, -9.8f, -28.5f) == ss::kPatternStop);
}

void TestAwayFromStampedeMustStop() {
  // Retail bug regression cases: points far from SEG[93] that retail sub_826BFF40 wrongly shook
  // because of the A.z = -24.825 typo, inverted dx/dz half-plane slope, and unclamped line.
  // West mid-arena (~10.9 m north of SEG[93]): retail gave 10.
  CHECK(ss::ComputeStampedeShakePattern(-22.0f, -9.8f, -24.0f) == ss::kPatternStop);
  // NW open grass (~14.8 m north of SEG[93]): retail gave 11.
  CHECK(ss::ComputeStampedeShakePattern(-24.0f, -9.8f, -20.0f) == ss::kPatternStop);
  // NW boundary (~17.9 m north of SEG[93]): retail gave 12.
  CHECK(ss::ComputeStampedeShakePattern(-22.0f, -9.8f, -17.0f) == ss::kPatternStop);
  // West wall (~8.0 m north of SEG[93] west end): retail gave 10.
  CHECK(ss::ComputeStampedeShakePattern(-25.0f, -9.8f, -27.0f) == ss::kPatternStop);
  // Far past west endpoint along extended line (t < 0, ~10.0 m west of A): unclamped line gave 10.
  CHECK(ss::ComputeStampedeShakePattern(-33.1f, -9.8f, -31.8f) == ss::kPatternStop);
  // Far past east endpoint along extended line (t > 1, ~10.0 m SE of B): unclamped line gave 10.
  CHECK(ss::ComputeStampedeShakePattern(3.0f, -9.8f, -43.3f) == ss::kPatternStop);
  // Center savanna, east watering hole, NE cliff landing: always 0.
  CHECK(ss::ComputeStampedeShakePattern(-10.0f, -9.8f, -25.0f) == ss::kPatternStop);
  CHECK(ss::ComputeStampedeShakePattern(8.0f, -9.8f, -20.0f) == ss::kPatternStop);
  CHECK(ss::ComputeStampedeShakePattern(5.5f, -9.8f, -11.5f) == ss::kPatternStop);
}

void TestVerticalHeightAndNonFiniteGuards() {
  // Upper cliff camera height (Y = +1.0, 11 m above lower savanna) even over stampede XZ -> stop (0).
  CHECK(ss::ComputeStampedeShakePattern(-15.0f, 1.0f, -40.0f) == ss::kPatternStop);
  CHECK(ss::ComputeStampedeShakePattern(-15.0f, 1.0f, -37.5f) == ss::kPatternStop);
  // Non-finite inputs must cleanly request stop (0), never propagate NaN into shake.
  const float nan = std::numeric_limits<float>::quiet_NaN();
  const float inf = std::numeric_limits<float>::infinity();
  CHECK(ss::ComputeStampedeShakePattern(nan, -9.8f, -37.0f) == ss::kPatternStop);
  CHECK(ss::ComputeStampedeShakePattern(-15.0f, nan, -37.0f) == ss::kPatternStop);
  CHECK(ss::ComputeStampedeShakePattern(-15.0f, -9.8f, inf) == ss::kPatternStop);
  CHECK(ss::ComputeStampedeShakePattern(-15.0f, -9.8f, -inf) == ss::kPatternStop);
}

void TestCooldownCadence() {
  // Cooldown 0 resets to 10 and queries phase 5 even if stage_paused is true (matches retail).
  const ss::StepDecision d0 = ss::StepCooldown(0u, false);
  CHECK(d0.write_cooldown);
  CHECK(d0.next_cooldown == 10u);
  CHECK(d0.query_phase_five);

  const ss::StepDecision d0p = ss::StepCooldown(0u, true);
  CHECK(d0p.write_cooldown);
  CHECK(d0p.next_cooldown == 10u);
  CHECK(d0p.query_phase_five);

  // Non-zero cooldown decrements when unpaused and stays untouched when paused.
  const ss::StepDecision d10 = ss::StepCooldown(10u, false);
  CHECK(d10.write_cooldown);
  CHECK(d10.next_cooldown == 9u);
  CHECK(!d10.query_phase_five);

  const ss::StepDecision d10p = ss::StepCooldown(10u, true);
  CHECK(!d10p.write_cooldown);
  CHECK(d10p.next_cooldown == 10u);
  CHECK(!d10p.query_phase_five);

  // Full 11-frame cycle returns to query_phase_five on frame 0 and frame 11.
  uint32_t cd = 0u;
  int queries = 0;
  for (int f = 0; f < 22; ++f) {
    const ss::StepDecision d = ss::StepCooldown(cd, false);
    if (d.write_cooldown) cd = d.next_cooldown;
    if (d.query_phase_five) ++queries;
  }
  CHECK(queries == 2);
  CHECK(cd == 0u);
}

}  // namespace

int main() {
  TestNearActualStampedeWall();
  TestAwayFromStampedeMustStop();
  TestVerticalHeightAndNonFiniteGuards();
  TestCooldownCadence();
  if (g_failures != 0) {
    std::printf("FAILED: %d checks, %d failures\n", g_checks, g_failures);
    return 1;
  }
  std::printf("PASSED: %d checks, 0 failures\n", g_checks);
  return 0;
}
