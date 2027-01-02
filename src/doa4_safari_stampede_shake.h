#pragma once

// Fix for Savannah Safari (Stage 0x18, Variant 2) stampede camera shake (sub_826BFF40).
//
// Retail sub_826BFF40 (stageobj_RequestCameraPatternNearLineStage18) tests g_cam_ActiveEyeX/Y/Z
// every 11 unpaused frames against a hardcoded stampede line and calls
// cam_RequestViewOffsetPattern(activeView, pattern) with pattern in {0, 10, 11, 12}:
//   - 10: strong vertical bounce (stream[6], +-0.0500 m, 7 frames)
//   - 11: medium vertical bounce (stream[7], +-0.0250 m, 7 frames)
//   - 12: light  vertical bounce (stream[8], +-0.0125 m, 7 frames)
//   -  0: stop
//
// Retail has three compounding geometry bugs in sub_826BFF40:
//   1. Endpoint A.z in .rdata (0x82BC4CD8) is -24.825 instead of -34.825 — a 10 m north typo
//      compared to the actual stampede collision wall SEG[93] in sSAF_dat.bin Section 1
//      ((-23.576, -10.800, -34.826) -> (-6.536, -10.800, -40.261)) and inner herd path 0.
//   2. The half-plane check computes (B.x - A.x) / (B.z - A.z) (inverted dx/dz instead of dz/dx),
//      forcing max shake (pattern 10) across a diagonal slicing through the western half of the arena.
//   3. Distance uses sub_826C3F28 (unclamped infinite line), extending the 7.5 m band indefinitely
//      northwest (up to 17.9 m north of SEG[93]) and southeast past the wall ends.
//
// This pure helper evaluates the corrected SEG[93] segment (-23.580, -10.0, -34.825) ->
// (-6.531, -10.0, -40.265) with clamped t in [0, 1], the true stampede-side half-plane
// restricted to the segment span and lower-savanna vertical range, and sqrt-free squared
// distance comparisons for exact cross-platform determinism in online play.

#include <algorithm>
#include <cmath>
#include <cstdint>

namespace doa4::safari_stampede_shake {

inline constexpr uint32_t kActiveEyeXAddr = 0x83033A74u;
inline constexpr uint32_t kActiveEyeYAddr = 0x83036910u;
inline constexpr uint32_t kActiveEyeZAddr = 0x83031934u;
inline constexpr uint32_t kStagePausedAddr = 0x83101F3Bu;
inline constexpr uint32_t kReactionCooldownAddr = 0x831A73CCu;
inline constexpr uint32_t kActiveViewAddr = 0x8321AF6Du;

inline constexpr uint32_t kCooldownResetFrames = 10u;

inline constexpr int32_t kPatternStop = 0;
inline constexpr int32_t kPatternStrong = 10;
inline constexpr int32_t kPatternMedium = 11;
inline constexpr int32_t kPatternLight = 12;

// Corrected SEG[93] stampede wall segment in Variant 2 (lower savanna).
inline constexpr float kWallAx = -23.580f;
inline constexpr float kWallAy = -10.000f;
inline constexpr float kWallAz = -34.825f;
inline constexpr float kWallBx = -6.531f;
inline constexpr float kWallBy = -10.000f;
inline constexpr float kWallBz = -40.265f;

inline constexpr float kDistStrong = 2.5f;
inline constexpr float kDistMedium = 5.0f;
inline constexpr float kDistLight = 7.5f;

inline constexpr float kDistStrongSq = kDistStrong * kDistStrong;  // 6.25f (exact)
inline constexpr float kDistMediumSq = kDistMedium * kDistMedium;  // 25.0f (exact)
inline constexpr float kDistLightSq = kDistLight * kDistLight;     // 56.25f (exact)

inline int32_t ComputeStampedeShakePattern(float eye_x, float eye_y, float eye_z) noexcept {
  if (!std::isfinite(eye_x) || !std::isfinite(eye_y) || !std::isfinite(eye_z)) {
    return kPatternStop;
  }

  const float py = eye_y - kWallAy;
  if (py <= -kDistLight || py >= kDistLight) {
    return kPatternStop;
  }

  const float dx = kWallBx - kWallAx;
  const float dz = kWallBz - kWallAz;
  const float rel_x = eye_x - kWallAx;
  const float rel_z = eye_z - kWallAz;
  const float len_sq = dx * dx + dz * dz;
  const float t_raw = (rel_x * dx + rel_z * dz) / len_sq;

  // Stampede-side half-plane: moving A -> B (west -> east, dx > 0), the playable arena lies
  // north (+Z, cross > 0) and the running herd lies south (-Z, cross < 0). When the camera
  // swings behind SEG[93] into the herd within the segment's span, hold maximum shake (10).
  const float cross = dx * rel_z - dz * rel_x;
  if (t_raw >= 0.0f && t_raw <= 1.0f && cross < 0.0f) {
    return kPatternStrong;
  }

  const float t = std::clamp(t_raw, 0.0f, 1.0f);
  const float cx = kWallAx + t * dx;
  const float cz = kWallAz + t * dz;
  const float px = eye_x - cx;
  const float pz = eye_z - cz;
  const float dist_sq = px * px + py * py + pz * pz;

  if (dist_sq < kDistStrongSq) return kPatternStrong;
  if (dist_sq < kDistMediumSq) return kPatternMedium;
  if (dist_sq < kDistLightSq) return kPatternLight;
  return kPatternStop;
}

struct StepDecision {
  bool write_cooldown = false;
  uint32_t next_cooldown = 0u;
  bool query_phase_five = false;
};

inline constexpr StepDecision StepCooldown(uint32_t cooldown, bool stage_paused) noexcept {
  if (cooldown == 0u) {
    return StepDecision{true, kCooldownResetFrames, true};
  }
  if (!stage_paused) {
    return StepDecision{true, cooldown - 1u, false};
  }
  return StepDecision{false, cooldown, false};
}

}  // namespace doa4::safari_stampede_shake
