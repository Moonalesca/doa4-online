// Live hitbox/hurtbox reader and 3D-to-2D projection for DOA4.

#include "doa4_hitboxes.h"

#include <bit>
#include <cmath>

namespace doa4::hitboxes {

namespace {

constexpr uint32_t kGuestImageMin = 0x82000000u;
constexpr uint32_t kGuestImageMax = 0x84000000u;
constexpr float kMinRadius = 0.0001f;
constexpr float kMaxRadius = 50.0f;
constexpr float kMaxCoordAbs = 100000.0f;
constexpr float kMinClipW = 1e-4f;

float ReadBeFloat(const GuestBytes& guest, uint32_t address) {
  return std::bit_cast<float>(guest.ReadBe32(address));
}

Vec3 ReadBeVec3(const GuestBytes& guest, uint32_t address) {
  return Vec3{ReadBeFloat(guest, address), ReadBeFloat(guest, address + 4u),
              ReadBeFloat(guest, address + 8u)};
}

bool IsValidCoord(const Vec3& v) {
  return std::isfinite(v.x) && std::isfinite(v.y) && std::isfinite(v.z) &&
         std::fabs(v.x) < kMaxCoordAbs && std::fabs(v.y) < kMaxCoordAbs &&
         std::fabs(v.z) < kMaxCoordAbs;
}

bool IsValidRadius(float r) {
  return std::isfinite(r) && r >= kMinRadius && r <= kMaxRadius;
}

bool IsValidRemapPtr(uint32_t ptr) {
  return ptr >= kGuestImageMin && ptr < kGuestImageMax;
}

int FindActiveCameraSlot(const GuestBytes& guest) {
  const uint8_t preferred = guest.Read(kActiveViewIndexAddr);
  if (preferred < kCameraSlotCount) {
    const uint32_t slot_base = kCameraSlotsBase + uint32_t(preferred) * kCameraSlotStride;
    if (guest.Read(slot_base + kCameraActiveOffset) != 0) {
      return int(preferred);
    }
  }
  for (uint32_t slot = 0; slot < kCameraSlotCount; ++slot) {
    const uint32_t slot_base = kCameraSlotsBase + slot * kCameraSlotStride;
    if (guest.Read(slot_base + kCameraActiveOffset) != 0) {
      return int(slot);
    }
  }
  return -1;
}

bool ReadCameraMatrix(const GuestBytes& guest, int slot, Mat4* out) {
  const uint32_t base =
      kCameraSlotsBase + uint32_t(slot) * kCameraSlotStride + kCameraViewProjOffset;
  bool any_nonzero = false;
  for (uint32_t i = 0; i < 16u; ++i) {
    const float v = ReadBeFloat(guest, base + i * 4u);
    if (!std::isfinite(v)) return false;
    if (v != 0.0f) any_nonzero = true;
    out->m[i] = v;
  }
  return any_nonzero;
}

}  // namespace

FrameSnapshot ReadFrame(const GuestBytes& guest) {
  FrameSnapshot out;
  if (!guest.read) return out;

  // Outside a match (menus, lobby, title, loading), fight phase is 0.
  // Also hide while the in-game Start/pause menu or hold is active so boxes
  // never draw on top of menus.
  const uint8_t fight_phase = guest.Read(kFightPhaseAddr);
  if (fight_phase == 0u) return out;
  if (guest.Read(kPauseHoldAddr) != 0u || guest.Read(kPauseMenuStateAddr) != 0u) return out;

  const int cam_slot = FindActiveCameraSlot(guest);
  if (cam_slot < 0) return out;
  if (!ReadCameraMatrix(guest, cam_slot, &out.view_proj)) return out;

  const uint32_t widescreen = guest.ReadBe32(kWidescreenFlagAddr);
  out.aspect = (widescreen != 0u) ? (16.0f / 9.0f) : (4.0f / 3.0f);
  out.active = true;
  out.volumes.reserve(64);

  for (uint8_t side = 0; side < 2u; ++side) {
    const uint32_t remap_ptr = guest.ReadBe32(kVolumeRemapPtrBase + uint32_t(side) * 4u);
    if (!IsValidRemapPtr(remap_ptr)) continue;

    // Hurtboxes (16 slots per side) — exact spheres and capsules tested by hit_TestFighterSpheresForSide.
    for (uint32_t j = 0; j < kHurtboxCountPerSide; ++j) {
      const uint8_t mapped = guest.Read(remap_ptr + j);
      if (mapped >= kHurtboxCountPerSide) continue;
      const uint32_t kind_idx = uint32_t(side) * kHurtboxCountPerSide + uint32_t(mapped);
      const uint8_t kind = guest.Read(kHurtboxKindBase + kind_idx * 2u);
      const uint32_t slot_idx = uint32_t(side) * kHurtboxCountPerSide + j;

      if (kind == kVolumeKindSphere) {
        const Vec3 center = ReadBeVec3(guest, kHurtboxSpherePosBase + slot_idx * 0x10u);
        const float radius = ReadBeFloat(guest, kHurtboxSphereRadBase + slot_idx * 4u);
        if (IsValidCoord(center) && IsValidRadius(radius)) {
          out.volumes.push_back(
              Volume{BoxRole::kHurtbox, ShapeKind::kSphere, side, center, center, radius});
        }
      } else if (kind == kVolumeKindCapsule) {
        const uint32_t cap_addr = kHurtboxCapsulePosBase + slot_idx * 0x20u;
        const Vec3 a = ReadBeVec3(guest, cap_addr);
        const Vec3 b = ReadBeVec3(guest, cap_addr + 0x10u);
        const float radius = ReadBeFloat(guest, kHurtboxCapsuleRadBase + slot_idx * 4u);
        if (IsValidCoord(a) && IsValidCoord(b) && IsValidRadius(radius)) {
          out.volumes.push_back(
              Volume{BoxRole::kHurtbox, ShapeKind::kCapsule, side, a, b, radius});
        }
      }
    }

    // Hitboxes (15 slots per side) — active whenever fighter_BuildLimbColliderChain updates
    // them (attack_active == 1). We intentionally do NOT hide them on hit_latch == 1 because
    // the sim sets hit_latch = 1 on the very first frame of contact before presentation, which
    // would otherwise hide the hitbox on hits, blocks, and hitstop frames.
    const uint32_t attack_active_addr =
        kFighterRecordBase + uint32_t(side) * kFighterRecordStride + kFighterAttackActiveOffset;
    if (guest.Read(attack_active_addr) != 1u) continue;

    for (uint32_t i = 0; i < kHitboxCountPerSide; ++i) {
      const uint8_t mapped = guest.Read(remap_ptr + i);
      if (mapped >= kHitboxCountPerSide) continue;
      const uint32_t kind_idx = uint32_t(side) * kHitboxCountPerSide + uint32_t(mapped);
      const uint8_t kind = guest.Read(kHitboxKindBase + kind_idx * 2u);
      const uint32_t slot_idx = uint32_t(side) * kHitboxCountPerSide + i;

      if (kind == kVolumeKindSphere) {
        const Vec3 center = ReadBeVec3(guest, kHitboxSpherePosBase + slot_idx * 0x10u);
        const float radius = ReadBeFloat(guest, kHitboxSphereRadBase + slot_idx * 4u);
        if (IsValidCoord(center) && IsValidRadius(radius)) {
          out.volumes.push_back(
              Volume{BoxRole::kHitbox, ShapeKind::kSphere, side, center, center, radius});
        }
      } else if (kind == kVolumeKindCapsule) {
        const uint32_t cap_addr = kHitboxCapsulePosBase + slot_idx * 0x20u;
        const Vec3 a = ReadBeVec3(guest, cap_addr);
        const Vec3 b = ReadBeVec3(guest, cap_addr + 0x10u);
        const float radius = ReadBeFloat(guest, kHitboxCapsuleRadBase + slot_idx * 4u);
        if (IsValidCoord(a) && IsValidCoord(b) && IsValidRadius(radius)) {
          out.volumes.push_back(
              Volume{BoxRole::kHitbox, ShapeKind::kCapsule, side, a, b, radius});
        }
      }
    }
  }

  return out;
}

Viewport ComputeLetterboxedViewport(float display_w, float display_h, float game_aspect) {
  Viewport rect{};
  if (display_w <= 0.0f || display_h <= 0.0f) return rect;
  if (game_aspect <= 0.0f || !std::isfinite(game_aspect)) {
    return Viewport{0.0f, 0.0f, display_w, display_h};
  }
  const float display_aspect = display_w / display_h;
  if (display_aspect > game_aspect) {
    rect.height = display_h;
    rect.width = display_h * game_aspect;
    rect.x = (display_w - rect.width) * 0.5f;
    rect.y = 0.0f;
  } else {
    rect.width = display_w;
    rect.height = display_w / game_aspect;
    rect.x = 0.0f;
    rect.y = (display_h - rect.height) * 0.5f;
  }
  return rect;
}

Viewport ComputePresentViewport(float display_w, float display_h, float game_aspect,
                                bool letterbox) {
  if (display_w <= 0.0f || display_h <= 0.0f) return Viewport{};
  if (!letterbox) return Viewport{0.0f, 0.0f, display_w, display_h};
  return ComputeLetterboxedViewport(display_w, display_h, game_aspect);
}

bool ProjectPoint(const Mat4& vp, const Viewport& rect, const Vec3& world, Vec2* out_screen,
                  float* out_clip_w) {
  const float* m = vp.m;
  const float cx = world.x * m[0] + world.y * m[4] + world.z * m[8] + m[12];
  const float cy = world.x * m[1] + world.y * m[5] + world.z * m[9] + m[13];
  const float cw = world.x * m[3] + world.y * m[7] + world.z * m[11] + m[15];
  if (!std::isfinite(cw) || cw <= kMinClipW) return false;

  const float inv_w = 1.0f / cw;
  const float ndc_x = cx * inv_w;
  const float ndc_y = cy * inv_w;
  if (!std::isfinite(ndc_x) || !std::isfinite(ndc_y)) return false;

  if (out_screen) {
    out_screen->x = rect.x + (ndc_x * 0.5f + 0.5f) * rect.width;
    out_screen->y = rect.y + (0.5f - ndc_y * 0.5f) * rect.height;
  }
  if (out_clip_w) *out_clip_w = cw;
  return true;
}

float ProjectRadius(const Mat4& vp, const Viewport& rect, const Vec3& world_center,
                    float world_radius) {
  if (world_radius <= 0.0f || rect.height <= 0.0f) return 0.0f;
  const float* m = vp.m;
  const float cw =
      world_center.x * m[3] + world_center.y * m[7] + world_center.z * m[11] + m[15];
  if (!std::isfinite(cw) || cw <= kMinClipW) return 0.0f;

  // Since View is orthonormal, |(m[1], m[5], m[9])| equals the vertical focal scale P[5].
  // Dividing by depth cw gives the exact projected sphere radius without off-center skew.
  const float fy = std::sqrt(m[1] * m[1] + m[5] * m[5] + m[9] * m[9]);
  const float px = (fy * world_radius / cw) * (rect.height * 0.5f);
  return std::isfinite(px) ? px : 0.0f;
}

}  // namespace doa4::hitboxes
