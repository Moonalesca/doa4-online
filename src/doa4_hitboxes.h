// Live hitbox/hurtbox reader and 3D-to-2D projection for DOA4.
//
// Pure read-only consumer of guest RAM (no writes, no sim/netcode side effects)
// so it can be unit-tested on the host and safely used online as a local-only
// overlay.
//
// Guest addresses verified from decompiled hit_FighterSphereTestTask (0x823FB1A0),
// hit_TestFighterSpheresForSide (0x823FB2B8), hit_GetVolumeAxisPointOrDefault
// (0x823FABA8), fighter_BuildLimbColliderChain (0x82418618),
// fighter_BuildSphereColliderFromPairEntry (0x824188C8), cam_UpdateAllViews
// (0x82312980), and cam_BuildViewProjectionForSlot (0x8231A4D8).

#pragma once

#include <cstdint>
#include <vector>

#include "doa4_guest.h"

namespace doa4::hitboxes {

// Guest addresses (Xbox 360 big-endian).
constexpr uint32_t kFightPhaseAddr = 0x82FCC952u;        // u8: 0 outside fight, 1..6 in fight
constexpr uint32_t kPauseHoldAddr = 0x82FCCC3Fu;         // u8: non-zero when paused / hold / pause menu open
constexpr uint32_t kPauseMenuStateAddr = 0x83033A7Bu;    // u8: non-zero when in fight pause menu
constexpr uint32_t kWidescreenFlagAddr = 0x8357A0F4u;    // u32: 0 = 4:3, non-zero = 16:9

constexpr uint32_t kActiveViewIndexAddr = 0x8321AF6Du;   // u8: active camera slot (0..4)
constexpr uint32_t kCameraSlotsBase = 0x8320D110u;       // 5 slots, stride 0x10F0
constexpr uint32_t kCameraSlotStride = 0x10F0u;
constexpr uint32_t kCameraSlotCount = 5u;
constexpr uint32_t kCameraViewProjOffset = 0x210u;       // 4x4 row-major float matrix
constexpr uint32_t kCameraActiveOffset = 0xEFCu;         // u8: non-zero when slot is active

constexpr uint32_t kFighterRecordBase = 0x83033B40u;     // stride 0x9C per side
constexpr uint32_t kFighterRecordStride = 0x9Cu;
constexpr uint32_t kFighterAttackActiveOffset = 0x3Du;   // 0x83033B7D (side 0), 0x83033C19 (side 1)
constexpr uint32_t kHitLatchBase = 0x830369E0u;          // u8[2]: 1 once current attack connected
constexpr uint32_t kVolumeRemapPtrBase = 0x830AD840u;    // u32[2]: guest ptr to index remap table

constexpr uint32_t kHitboxCountPerSide = 15u;
constexpr uint32_t kHitboxKindBase = 0x83036790u;        // stride 2 bytes: kind 0=off, 1=sphere, 3=capsule
constexpr uint32_t kHitboxSpherePosBase = 0x83031120u;   // float[4] per slot (stride 0x10)
constexpr uint32_t kHitboxSphereRadBase = 0x83036890u;   // float per slot (stride 4)
constexpr uint32_t kHitboxCapsulePosBase = 0x830331A8u;  // two float[4] endpoints (stride 0x20)
constexpr uint32_t kHitboxCapsuleRadBase = 0x83035CD8u;  // float per slot (stride 4)

constexpr uint32_t kHurtboxCountPerSide = 16u;
constexpr uint32_t kHurtboxKindBase = 0x83036920u;       // stride 2 bytes: kind 0=off, 1=sphere, 3=capsule
constexpr uint32_t kHurtboxSpherePosBase = 0x83033630u;  // float[4] per slot (stride 0x10)
constexpr uint32_t kHurtboxSphereRadBase = 0x83031868u;  // float per slot (stride 4)
constexpr uint32_t kHurtboxCapsulePosBase = 0x83031460u; // two float[4] endpoints (stride 0x20)
constexpr uint32_t kHurtboxCapsuleRadBase = 0x83033A88u; // float per slot (stride 4)

constexpr uint8_t kVolumeKindSphere = 1u;
constexpr uint8_t kVolumeKindCapsule = 3u;

struct Vec2 {
  float x = 0.0f;
  float y = 0.0f;
};

struct Vec3 {
  float x = 0.0f;
  float y = 0.0f;
  float z = 0.0f;
};

// DirectX / XNA Math row-major 4x4 matrix: clip = (x, y, z, 1) * M.
struct Mat4 {
  float m[16] = {};
};

struct Viewport {
  float x = 0.0f;
  float y = 0.0f;
  float width = 0.0f;
  float height = 0.0f;
};

enum class BoxRole : uint8_t {
  kHurtbox = 0,
  kHitbox = 1,
};

enum class ShapeKind : uint8_t {
  kSphere = 0,
  kCapsule = 1,
};

struct Volume {
  BoxRole role = BoxRole::kHurtbox;
  ShapeKind shape = ShapeKind::kSphere;
  uint8_t side = 0;
  Vec3 a;  // center for spheres; first endpoint for capsules
  Vec3 b;  // same as a for spheres; second endpoint for capsules
  float radius = 0.0f;
};

struct FrameSnapshot {
  bool active = false;
  Mat4 view_proj{};
  float aspect = 16.0f / 9.0f;
  std::vector<Volume> volumes;
};

// Reads the active camera and all live hurtboxes/hitboxes from guest RAM.
// Returns `active == false` outside matches or when no valid camera is active.
FrameSnapshot ReadFrame(const GuestBytes& guest);

// Computes the centered letterboxed/pillarboxed game viewport inside a host display.
Viewport ComputeLetterboxedViewport(float display_w, float display_h, float game_aspect);

// Computes the presented game viewport inside a host display: letterboxed to `game_aspect` when
// `letterbox` is true, or stretched over the full display when `letterbox` is false (e.g. ultrawide).
Viewport ComputePresentViewport(float display_w, float display_h, float game_aspect, bool letterbox);

// Projects a world-space point into host display pixels. Returns false if behind
// the camera plane or non-finite.
bool ProjectPoint(const Mat4& vp, const Viewport& rect, const Vec3& world, Vec2* out_screen,
                  float* out_clip_w = nullptr);

// Projects a world-space sphere radius at `world_center` into host display pixels.
// Returns 0.0f if behind the camera or non-finite.
float ProjectRadius(const Mat4& vp, const Viewport& rect, const Vec3& world_center,
                    float world_radius);

}  // namespace doa4::hitboxes
