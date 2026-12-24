// Pure 3D free-roam fly camera math (no SDK, no ImGui); host-tested by
// tests/host/freecam_host_test.cpp.
//
// Right-handed Y-up world space matching DOA4 / DOA2U:
//   heading = 0 looks down +Z; +X is to the left (heading increases turning left);
//   pitch > 0 looks up; roll in [-pi, pi] (0 = level).
// Movement and look stay level regardless of camera roll.
#pragma once

#include <cstdint>

namespace doa4::freecam {

inline constexpr float kFovMin = 0.05f;
inline constexpr float kFovMax = 2.6f;
inline constexpr float kPitchLimit = 1.55f;
inline constexpr float kBoostScale = 4.0f;
inline constexpr float kSpeedScale = 1.25f;
inline constexpr float kMaxStepSeconds = 0.05f;
inline constexpr float kStickDeadzone = 0.15f;
inline constexpr float kTriggerDeadzone = 0.05f;
inline constexpr float kMouseRadiansPerPixel = 0.0055f;
inline constexpr float kLookSensMin = 0.25f;
inline constexpr float kLookSensMax = 3.0f;
inline constexpr int kLookSensPercentMin = 25;
inline constexpr int kLookSensPercentMax = 300;
inline constexpr int kLookSensPercentDefault = 100;

struct CameraState {
  float position[3]{};
  float heading = 0.0f;  // radians; 0 looks down +Z, grows turning left toward +X
  float pitch = 0.0f;    // radians; positive looks up
  float fov = 0.6f;      // vertical FOV in radians
  float roll = 0.0f;     // radians in [-pi, pi]
  float speed = 4.0f;    // world units/sec at full stick
  float focus = 8.0f;    // initial eye-to-target distance
};

struct CameraInput {
  float move[3]{};  // right, up, forward in [-1, 1]
  float look[2]{};  // yaw (positive turns right), pitch (positive looks up) in [-1, 1]
  float turn[2]{};  // instant yaw/pitch delta in radians (mouse drag)
  float zoom = 0.0f;  // positive narrows FOV (zoom in)
  float roll = 0.0f;  // positive rolls right
  float look_sensitivity = 1.0f;  // multiplier in [kLookSensMin, kLookSensMax]
  bool fast = false;
};

// Initializes camera from the game's eye/target/FOV/roll. Returns false and
// leaves `out` untouched if eye == target or any component is non-finite.
bool BeginFromView(CameraState* out, const float eye[3], const float target[3],
                   float fov, float roll);

// Advances camera state by `dt_seconds` (clamped to [0, kMaxStepSeconds]).
void StepCamera(CameraState* cam, const CameraInput& in, float dt_seconds);

// Computes the look-at target `cam.focus` units ahead of `cam.position`.
void ComputeTarget(const CameraState& cam, float out_target[3]);

// Normalizes signed 16-bit XInput stick axis to [-1, 1] with deadzone rescaling.
float NormalizeStick(int16_t raw, float deadzone = kStickDeadzone);

// Normalizes unsigned 8-bit XInput trigger to [0, 1] with deadzone rescaling.
float NormalizeTrigger(uint8_t raw, float deadzone = kTriggerDeadzone);

}  // namespace doa4::freecam
