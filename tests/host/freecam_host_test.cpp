#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <limits>

#include "../../src/doa4_freecam.h"

namespace {

int g_checks = 0;
int g_failures = 0;

void Check(bool cond, const char* expr, int line) {
  ++g_checks;
  if (!cond) {
    ++g_failures;
    std::fprintf(stderr, "FAIL line %d: %s\n", line, expr);
  }
}

bool Near(float a, float b, float eps = 1e-4f) {
  return std::isfinite(a) && std::isfinite(b) && std::fabs(a - b) <= eps;
}

#define CHECK(x) Check((x), #x, __LINE__)

using namespace doa4::freecam;

void TestBeginAndTargetRoundTrip() {
  CameraState cam{};
  const float eye[3] = {1.0f, 2.0f, -5.0f};
  const float target[3] = {1.0f, 2.0f, 5.0f};
  CHECK(BeginFromView(&cam, eye, target, 0.5f, 0.25f));
  CHECK(Near(cam.position[0], 1.0f));
  CHECK(Near(cam.position[1], 2.0f));
  CHECK(Near(cam.position[2], -5.0f));
  CHECK(Near(cam.focus, 10.0f));
  CHECK(kSpeedScale >= 1.2f);
  CHECK(Near(cam.speed, 10.0f * kSpeedScale));
  CHECK(Near(cam.fov, 0.5f));
  CHECK(Near(cam.roll, 0.25f));

  float out_target[3] = {};
  ComputeTarget(cam, out_target);
  CHECK(Near(out_target[0], 1.0f));
  CHECK(Near(out_target[1], 2.0f));
  CHECK(Near(out_target[2], 5.0f));
}

void TestBeginRejectsDegenerateAndNan() {
  CameraState cam{};
  cam.position[0] = 7.0f;
  cam.fov = 0.7f;
  const float same[3] = {3.0f, 4.0f, 5.0f};
  CHECK(!BeginFromView(&cam, same, same, 0.6f, 0.0f));
  CHECK(Near(cam.position[0], 7.0f));
  CHECK(Near(cam.fov, 0.7f));

  const float nan = std::numeric_limits<float>::quiet_NaN();
  const float bad_eye[3] = {nan, 0.0f, 0.0f};
  const float ok_target[3] = {0.0f, 0.0f, 5.0f};
  CHECK(!BeginFromView(&cam, bad_eye, ok_target, 0.6f, 0.0f));
  CHECK(!BeginFromView(&cam, same, ok_target, nan, 0.0f));
  CHECK(!BeginFromView(&cam, same, ok_target, 0.6f, nan));

  const float eye[3] = {0.0f, 0.0f, 0.0f};
  const float tgt[3] = {0.0f, 0.0f, 2.0f};
  CHECK(BeginFromView(&cam, eye, tgt, 10.0f, 0.0f));
  CHECK(Near(cam.fov, kFovMax));
  CHECK(BeginFromView(&cam, eye, tgt, 0.001f, 0.0f));
  CHECK(Near(cam.fov, kFovMin));
}

void TestMoveAndBoostLevelWithRoll() {
  CameraState cam{};
  const float eye[3] = {0.0f, 1.0f, 0.0f};
  const float tgt[3] = {0.0f, 1.0f, 4.0f};
  CHECK(BeginFromView(&cam, eye, tgt, 0.6f, 1.0f));

  CameraInput in{};
  in.move[0] = 1.0f;  // right -> world -X when looking down +Z (right-handed Y-up)
  const float dt = 0.02f;
  StepCamera(&cam, in, dt);
  const float expected_dx = -cam.speed * dt;
  CHECK(Near(cam.position[0], expected_dx));
  CHECK(Near(cam.position[1], 1.0f));  // stays level despite roll=1.0
  CHECK(Near(cam.position[2], 0.0f));

  // Boost moves 4x farther.
  CameraState boosted{};
  CHECK(BeginFromView(&boosted, eye, tgt, 0.6f, 1.0f));
  in.fast = true;
  StepCamera(&boosted, in, dt);
  CHECK(Near(boosted.position[0], expected_dx * kBoostScale));
  CHECK(Near(boosted.position[1], 1.0f));

  // dt above kMaxStepSeconds clamps to kMaxStepSeconds.
  CameraState clamped{};
  CHECK(BeginFromView(&clamped, eye, tgt, 0.6f, 0.0f));
  in.fast = false;
  StepCamera(&clamped, in, 2.0f);
  CHECK(Near(clamped.position[0], -clamped.speed * kMaxStepSeconds));
}

void TestLookPitchClampZoomAndRollWrap() {
  CameraState cam{};
  const float eye[3] = {0.0f, 0.0f, 0.0f};
  const float tgt[3] = {0.0f, 0.0f, 5.0f};
  CHECK(BeginFromView(&cam, eye, tgt, 1.0f, 3.0f));

  CameraInput in{};
  in.look[1] = 1.0f;
  for (int i = 0; i < 200; ++i) StepCamera(&cam, in, 0.05f);
  CHECK(cam.pitch <= kPitchLimit + 1e-5f);
  CHECK(cam.pitch >= kPitchLimit - 1e-3f);

  in = {};
  in.zoom = 1.0f;
  for (int i = 0; i < 200; ++i) StepCamera(&cam, in, 0.05f);
  CHECK(Near(cam.fov, kFovMin));

  in = {};
  in.zoom = -1.0f;
  for (int i = 0; i < 200; ++i) StepCamera(&cam, in, 0.05f);
  CHECK(Near(cam.fov, kFovMax));

  in = {};
  in.roll = 1.0f;
  for (int i = 0; i < 40; ++i) StepCamera(&cam, in, 0.05f);
  constexpr float kPi = 3.14159265358979323846f;
  CHECK(cam.roll >= -kPi - 1e-5f && cam.roll <= kPi + 1e-5f);

  // Mouse turn scales proportionally with fov.
  CameraState wide{}, narrow{};
  CHECK(BeginFromView(&wide, eye, tgt, 1.0f, 0.0f));
  CHECK(BeginFromView(&narrow, eye, tgt, 0.5f, 0.0f));
  CameraInput mouse{};
  mouse.turn[0] = 0.2f;
  StepCamera(&wide, mouse, 0.016f);
  StepCamera(&narrow, mouse, 0.016f);
  CHECK(Near(wide.heading, -0.2f));
  CHECK(Near(narrow.heading, -0.1f));

  // Look sensitivity scales both stick/key look and mouse turn, clamped to [kLookSensMin, kLookSensMax].
  CameraState base{}, fast_look{}, clamped_look{};
  CHECK(BeginFromView(&base, eye, tgt, 1.0f, 0.0f));
  CHECK(BeginFromView(&fast_look, eye, tgt, 1.0f, 0.0f));
  CHECK(BeginFromView(&clamped_look, eye, tgt, 1.0f, 0.0f));
  CameraInput l1{};
  l1.look[0] = 0.5f;
  l1.look_sensitivity = 1.0f;
  StepCamera(&base, l1, 0.02f);
  CameraInput l2 = l1;
  l2.look_sensitivity = 2.0f;
  StepCamera(&fast_look, l2, 0.02f);
  CHECK(Near(fast_look.heading, base.heading * 2.0f));
  CameraInput l3 = l1;
  l3.look_sensitivity = 100.0f;  // clamps to kLookSensMax
  StepCamera(&clamped_look, l3, 0.02f);
  CHECK(Near(clamped_look.heading, base.heading * kLookSensMax));
}

void TestNormalizeStickAndTrigger() {
  CHECK(Near(NormalizeStick(0), 0.0f));
  CHECK(Near(NormalizeStick(4000), 0.0f));
  CHECK(Near(NormalizeStick(-4000), 0.0f));
  CHECK(Near(NormalizeStick(32767), 1.0f));
  CHECK(Near(NormalizeStick(-32768), -1.0f));
  const float mid = NormalizeStick(20000);
  CHECK(mid > 0.0f && mid < 1.0f);

  CHECK(Near(NormalizeTrigger(0), 0.0f));
  CHECK(Near(NormalizeTrigger(10), 0.0f));
  CHECK(Near(NormalizeTrigger(255), 1.0f));
  const float tmid = NormalizeTrigger(140);
  CHECK(tmid > 0.0f && tmid < 1.0f);
}

}  // namespace

int main() {
  TestBeginAndTargetRoundTrip();
  TestBeginRejectsDegenerateAndNan();
  TestMoveAndBoostLevelWithRoll();
  TestLookPitchClampZoomAndRollWrap();
  TestNormalizeStickAndTrigger();
  if (g_failures != 0) {
    std::fprintf(stderr, "FAILED: %d checks, %d failures\n", g_checks, g_failures);
    return 1;
  }
  std::printf("PASSED: %d checks, 0 failures\n", g_checks);
  return 0;
}
