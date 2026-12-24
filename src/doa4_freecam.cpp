#include "doa4_freecam.h"

#include <algorithm>
#include <cmath>

namespace doa4::freecam {

namespace {

constexpr float kPi = 3.14159265358979323846f;
constexpr float kTwoPi = 2.0f * kPi;
constexpr float kLookRateRadPerSec = 3.0f;  // at FOV = 1 rad, sensitivity = 1.0
constexpr float kZoomRateLogPerSec = 1.2f;
constexpr float kRollRateRadPerSec = 1.5f;
constexpr float kMinFocus = 0.001f;

bool Finite3(const float v[3]) {
  return std::isfinite(v[0]) && std::isfinite(v[1]) && std::isfinite(v[2]);
}

float WrapPi(float angle) {
  angle = std::fmod(angle + kPi, kTwoPi);
  if (angle < 0.0f) angle += kTwoPi;
  return angle - kPi;
}

}  // namespace

bool BeginFromView(CameraState* out, const float eye[3], const float target[3],
                   float fov, float roll) {
  if (!out || !eye || !target) return false;
  if (!Finite3(eye) || !Finite3(target) || !std::isfinite(fov) || !std::isfinite(roll)) {
    return false;
  }
  const float dx = target[0] - eye[0];
  const float dy = target[1] - eye[1];
  const float dz = target[2] - eye[2];
  const float dist = std::sqrt(dx * dx + dy * dy + dz * dz);
  if (!std::isfinite(dist) || dist < kMinFocus) return false;

  const float horiz = std::hypot(dx, dz);
  out->position[0] = eye[0];
  out->position[1] = eye[1];
  out->position[2] = eye[2];
  out->heading = (horiz > 1e-6f) ? std::atan2(dx, dz) : 0.0f;
  out->pitch = std::clamp(std::atan2(dy, horiz), -kPitchLimit, kPitchLimit);
  out->fov = std::clamp(fov, kFovMin, kFovMax);
  out->roll = WrapPi(roll);
  out->focus = dist;
  out->speed = std::max(1.25f, dist * kSpeedScale);
  return true;
}

void StepCamera(CameraState* cam, const CameraInput& in, float dt_seconds) {
  if (!cam) return;
  const float dt = std::clamp(std::isfinite(dt_seconds) ? dt_seconds : 0.0f, 0.0f, kMaxStepSeconds);

  // Zoom (logarithmic so narrow and wide FOV feel uniform).
  if (std::isfinite(in.zoom) && in.zoom != 0.0f) {
    cam->fov = std::clamp(cam->fov * std::exp(-in.zoom * kZoomRateLogPerSec * dt), kFovMin, kFovMax);
  }

  // Look: heading grows turning left (+X), so positive right-turn subtracts heading.
  const float fov_scale = cam->fov;
  const float sens = std::clamp(std::isfinite(in.look_sensitivity) ? in.look_sensitivity : 1.0f,
                                kLookSensMin, kLookSensMax);
  const float d_yaw = ((std::isfinite(in.look[0]) ? in.look[0] * kLookRateRadPerSec * dt : 0.0f) +
                       (std::isfinite(in.turn[0]) ? in.turn[0] : 0.0f)) *
                      sens;
  const float d_pitch = ((std::isfinite(in.look[1]) ? in.look[1] * kLookRateRadPerSec * dt : 0.0f) +
                         (std::isfinite(in.turn[1]) ? in.turn[1] : 0.0f)) *
                        sens;
  cam->heading = WrapPi(cam->heading - d_yaw * fov_scale);
  cam->pitch = std::clamp(cam->pitch + d_pitch * fov_scale, -kPitchLimit, kPitchLimit);

  // Roll.
  if (std::isfinite(in.roll) && in.roll != 0.0f) {
    cam->roll = WrapPi(cam->roll + in.roll * kRollRateRadPerSec * dt);
  }

  // Movement: level right/up basis regardless of roll; forward follows pitch+heading.
  const float sin_h = std::sin(cam->heading);
  const float cos_h = std::cos(cam->heading);
  const float sin_p = std::sin(cam->pitch);
  const float cos_p = std::cos(cam->pitch);

  const float fwd[3] = {sin_h * cos_p, sin_p, cos_h * cos_p};
  // Right-handed Y-up: looking down +Z (h=0), world +X is left, so right is -X.
  const float right[3] = {-cos_h, 0.0f, sin_h};

  const float mx = std::isfinite(in.move[0]) ? in.move[0] : 0.0f;
  const float my = std::isfinite(in.move[1]) ? in.move[1] : 0.0f;
  const float mz = std::isfinite(in.move[2]) ? in.move[2] : 0.0f;
  const float step = cam->speed * (in.fast ? kBoostScale : 1.0f) * dt;

  cam->position[0] += (right[0] * mx + fwd[0] * mz) * step;
  cam->position[1] += (my + fwd[1] * mz) * step;
  cam->position[2] += (right[2] * mx + fwd[2] * mz) * step;
}

void ComputeTarget(const CameraState& cam, float out_target[3]) {
  if (!out_target) return;
  const float sin_h = std::sin(cam.heading);
  const float cos_h = std::cos(cam.heading);
  const float sin_p = std::sin(cam.pitch);
  const float cos_p = std::cos(cam.pitch);
  out_target[0] = cam.position[0] + sin_h * cos_p * cam.focus;
  out_target[1] = cam.position[1] + sin_p * cam.focus;
  out_target[2] = cam.position[2] + cos_h * cos_p * cam.focus;
}

float NormalizeStick(int16_t raw, float deadzone) {
  const float norm = (raw < 0) ? (float(raw) / 32768.0f) : (float(raw) / 32767.0f);
  const float mag = std::fabs(norm);
  if (mag <= deadzone) return 0.0f;
  const float scaled = std::clamp((mag - deadzone) / (1.0f - deadzone), 0.0f, 1.0f);
  return norm < 0.0f ? -scaled : scaled;
}

float NormalizeTrigger(uint8_t raw, float deadzone) {
  const float norm = float(raw) / 255.0f;
  if (norm <= deadzone) return 0.0f;
  return std::clamp((norm - deadzone) / (1.0f - deadzone), 0.0f, 1.0f);
}

}  // namespace doa4::freecam
