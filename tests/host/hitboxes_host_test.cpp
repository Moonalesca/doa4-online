// Host test for src/doa4_hitboxes.cpp. Built and run by run_hitboxes_test.bat.

#include "../../src/doa4_hitboxes.h"

#include <bit>
#include <cmath>
#include <cstdio>
#include <limits>
#include <map>

static int g_checks = 0;
static int g_failures = 0;
#define CHECK(cond)                                               \
  do {                                                            \
    ++g_checks;                                                   \
    if (!(cond)) {                                                \
      std::printf("FAIL %s:%d: %s\n", __FILE__, __LINE__, #cond); \
      ++g_failures;                                               \
    }                                                             \
  } while (0)

#define CHECK_NEAR(a, b, eps) CHECK(std::fabs((a) - (b)) <= (eps))

using namespace doa4::hitboxes;

struct FakeGuest {
  std::map<uint32_t, uint8_t> bytes;
  int writes = 0;

  doa4::GuestBytes guest{[this](uint32_t a) {
                           auto it = bytes.find(a);
                           return it == bytes.end() ? uint8_t(0) : it->second;
                         },
                         [this](uint32_t a, uint8_t v) {
                           bytes[a] = v;
                           ++writes;
                         }};

  void PutU8(uint32_t addr, uint8_t v) { bytes[addr] = v; }
  void PutBe32(uint32_t addr, uint32_t v) {
    bytes[addr + 0] = uint8_t((v >> 24) & 0xFF);
    bytes[addr + 1] = uint8_t((v >> 16) & 0xFF);
    bytes[addr + 2] = uint8_t((v >> 8) & 0xFF);
    bytes[addr + 3] = uint8_t(v & 0xFF);
  }
  void PutBeFloat(uint32_t addr, float f) { PutBe32(addr, std::bit_cast<uint32_t>(f)); }
  void PutBeVec3(uint32_t addr, Vec3 v) {
    PutBeFloat(addr + 0, v.x);
    PutBeFloat(addr + 4, v.y);
    PutBeFloat(addr + 8, v.z);
  }
  void PutIdentityCamera(uint32_t slot) {
    const uint32_t slot_base = kCameraSlotsBase + slot * kCameraSlotStride;
    PutU8(slot_base + kCameraActiveOffset, 1);
    const float m[16] = {
        1.0f, 0.0f, 0.0f, 0.0f,
        0.0f, 1.0f, 0.0f, 0.0f,
        0.0f, 0.0f, 1.0f, 1.0f,
        0.0f, 0.0f, 0.0f, 0.0f,
    };
    for (uint32_t i = 0; i < 16; ++i) {
      PutBeFloat(slot_base + kCameraViewProjOffset + i * 4u, m[i]);
    }
  }
};

void TestInactiveOutsideMatch() {
  FakeGuest fg;
  fg.PutU8(kFightPhaseAddr, 0);
  fg.PutU8(kActiveViewIndexAddr, 0);
  fg.PutIdentityCamera(0);

  const FrameSnapshot snap = ReadFrame(fg.guest);
  CHECK(!snap.active);
  CHECK(snap.volumes.empty());
  CHECK(fg.writes == 0);

  // Active fight phase, but Start/pause menu open -> must also be inactive.
  fg.PutU8(kFightPhaseAddr, 2);
  fg.PutU8(kPauseHoldAddr, 1);
  CHECK(!ReadFrame(fg.guest).active);
  fg.PutU8(kPauseHoldAddr, 0);
  fg.PutU8(kPauseMenuStateAddr, 1);
  CHECK(!ReadFrame(fg.guest).active);
}

void TestReadHurtboxesAndLiveHitboxes() {
  FakeGuest fg;
  fg.PutU8(kFightPhaseAddr, 2);
  fg.PutBe32(kWidescreenFlagAddr, 1);
  fg.PutU8(kActiveViewIndexAddr, 1);
  fg.PutIdentityCamera(1);

  constexpr uint32_t kRemap0 = 0x82CB0EB0u;
  constexpr uint32_t kRemap1 = 0x82CB0ED0u;
  fg.PutBe32(kVolumeRemapPtrBase + 0, kRemap0);
  fg.PutBe32(kVolumeRemapPtrBase + 4, kRemap1);
  for (uint32_t i = 0; i < 16; ++i) {
    fg.PutU8(kRemap0 + i, uint8_t(i));
    fg.PutU8(kRemap1 + i, uint8_t(i));
  }
  fg.PutU8(kRemap0 + 0, 5);

  // Side 0 hurtbox slot 0 (sphere), mapped kind at index 5.
  fg.PutU8(kHurtboxKindBase + (0 * 16 + 5) * 2, kVolumeKindSphere);
  fg.PutBeVec3(kHurtboxSpherePosBase + (0 * 16 + 0) * 0x10, Vec3{1.0f, 2.0f, 5.0f});
  fg.PutBeFloat(kHurtboxSphereRadBase + (0 * 16 + 0) * 4, 0.35f);

  // Side 1 hurtbox slot 2 (capsule).
  fg.PutU8(kHurtboxKindBase + (1 * 16 + 2) * 2, kVolumeKindCapsule);
  fg.PutBeVec3(kHurtboxCapsulePosBase + (1 * 16 + 2) * 0x20 + 0x00, Vec3{-1.0f, 0.5f, 4.0f});
  fg.PutBeVec3(kHurtboxCapsulePosBase + (1 * 16 + 2) * 0x20 + 0x10, Vec3{-1.0f, 1.5f, 4.0f});
  fg.PutBeFloat(kHurtboxCapsuleRadBase + (1 * 16 + 2) * 4, 0.25f);

  // Side 0 hitbox slot 3 (capsule) — attack active, latch 0 -> SHOULD appear.
  fg.PutU8(kFighterRecordBase + 0 * kFighterRecordStride + kFighterAttackActiveOffset, 1);
  fg.PutU8(kHitLatchBase + 0, 0);
  fg.PutU8(kHitboxKindBase + (0 * 15 + 3) * 2, kVolumeKindCapsule);
  fg.PutBeVec3(kHitboxCapsulePosBase + (0 * 15 + 3) * 0x20 + 0x00, Vec3{0.0f, 1.0f, 3.0f});
  fg.PutBeVec3(kHitboxCapsulePosBase + (0 * 15 + 3) * 0x20 + 0x10, Vec3{0.5f, 1.0f, 3.0f});
  fg.PutBeFloat(kHitboxCapsuleRadBase + (0 * 15 + 3) * 4, 0.2f);

  // Side 1 hitbox slot 1 (sphere) — attack active, latch 1 (just hit/blocked) -> SHOULD STILL appear!
  fg.PutU8(kFighterRecordBase + 1 * kFighterRecordStride + kFighterAttackActiveOffset, 1);
  fg.PutU8(kHitLatchBase + 1, 1);
  fg.PutU8(kHitboxKindBase + (1 * 15 + 1) * 2, kVolumeKindSphere);
  fg.PutBeVec3(kHitboxSpherePosBase + (1 * 15 + 1) * 0x10, Vec3{0.0f, 1.0f, 3.0f});
  fg.PutBeFloat(kHitboxSphereRadBase + (1 * 15 + 1) * 4, 0.3f);

  // Invalid NaN hurtbox on side 0 slot 4 -> must be ignored.
  fg.PutU8(kHurtboxKindBase + (0 * 16 + 4) * 2, kVolumeKindSphere);
  fg.PutBeVec3(kHurtboxSpherePosBase + (0 * 16 + 4) * 0x10,
               Vec3{std::numeric_limits<float>::quiet_NaN(), 0.0f, 0.0f});
  fg.PutBeFloat(kHurtboxSphereRadBase + (0 * 16 + 4) * 4, 0.3f);

  const FrameSnapshot snap = ReadFrame(fg.guest);
  CHECK(snap.active);
  CHECK_NEAR(snap.aspect, 16.0f / 9.0f, 1e-5f);
  CHECK(snap.volumes.size() == 4);
  CHECK(fg.writes == 0);

  // When side 1 attack_active drops to 0, its hitbox disappears.
  fg.PutU8(kFighterRecordBase + 1 * kFighterRecordStride + kFighterAttackActiveOffset, 0);
  const FrameSnapshot snap2 = ReadFrame(fg.guest);
  CHECK(snap2.volumes.size() == 3);
}

void TestViewportAndProjection() {
  const Viewport wide = ComputeLetterboxedViewport(2560.0f, 1080.0f, 16.0f / 9.0f);
  CHECK_NEAR(wide.width, 1920.0f, 0.1f);
  CHECK_NEAR(wide.height, 1080.0f, 0.1f);
  CHECK_NEAR(wide.x, 320.0f, 0.1f);
  CHECK_NEAR(wide.y, 0.0f, 0.1f);

  const Viewport tall = ComputeLetterboxedViewport(1600.0f, 1200.0f, 16.0f / 9.0f);
  CHECK_NEAR(tall.width, 1600.0f, 0.1f);
  CHECK_NEAR(tall.height, 900.0f, 0.1f);
  CHECK_NEAR(tall.x, 0.0f, 0.1f);
  CHECK_NEAR(tall.y, 150.0f, 0.1f);

  // Present viewport with letterbox on matches ComputeLetterboxedViewport.
  const Viewport lb_on = ComputePresentViewport(2560.0f, 1080.0f, 16.0f / 9.0f, true);
  CHECK_NEAR(lb_on.width, 1920.0f, 0.1f);
  CHECK_NEAR(lb_on.height, 1080.0f, 0.1f);
  CHECK_NEAR(lb_on.x, 320.0f, 0.1f);
  CHECK_NEAR(lb_on.y, 0.0f, 0.1f);

  // Present viewport with letterbox off (ultrawide 21:9 / 32:9) fills the full display.
  const Viewport lb_off_21 = ComputePresentViewport(3440.0f, 1440.0f, 16.0f / 9.0f, false);
  CHECK_NEAR(lb_off_21.x, 0.0f, 0.1f);
  CHECK_NEAR(lb_off_21.y, 0.0f, 0.1f);
  CHECK_NEAR(lb_off_21.width, 3440.0f, 0.1f);
  CHECK_NEAR(lb_off_21.height, 1440.0f, 0.1f);

  const Viewport lb_off_32 = ComputePresentViewport(5120.0f, 1440.0f, 16.0f / 9.0f, false);
  CHECK_NEAR(lb_off_32.x, 0.0f, 0.1f);
  CHECK_NEAR(lb_off_32.y, 0.0f, 0.1f);
  CHECK_NEAR(lb_off_32.width, 5120.0f, 0.1f);
  CHECK_NEAR(lb_off_32.height, 1440.0f, 0.1f);

  // Degenerate display dimensions stay zeroed even when letterbox is off.
  const Viewport empty = ComputePresentViewport(0.0f, 1440.0f, 16.0f / 9.0f, false);
  CHECK_NEAR(empty.width, 0.0f, 0.1f);
  CHECK_NEAR(empty.height, 0.0f, 0.1f);

  Mat4 vp{};
  vp.m[0] = 1.0f;
  vp.m[5] = 2.0f;
  vp.m[10] = 1.0f;
  vp.m[11] = 1.0f;
  const Viewport rect{0.0f, 0.0f, 1280.0f, 720.0f};

  Vec2 out{};
  CHECK(ProjectPoint(vp, rect, Vec3{0.0f, 0.0f, 10.0f}, &out));
  CHECK_NEAR(out.x, 640.0f, 1e-3f);
  CHECK_NEAR(out.y, 360.0f, 1e-3f);

  CHECK(ProjectPoint(vp, rect, Vec3{0.0f, 2.5f, 10.0f}, &out));
  CHECK_NEAR(out.y, 180.0f, 1e-3f);

  CHECK(!ProjectPoint(vp, rect, Vec3{0.0f, 0.0f, -5.0f}, &out));

  // Analytical radius at (0, 0, 10) with fy = 2.0, r = 0.5 -> 36.0 px.
  CHECK_NEAR(ProjectRadius(vp, rect, Vec3{0.0f, 0.0f, 10.0f}, 0.5f), 36.0f, 1e-3f);
  // Off-center at same depth z = 10 -> still 36.0 px (no off-center inflation).
  CHECK_NEAR(ProjectRadius(vp, rect, Vec3{0.0f, 4.0f, 10.0f}, 0.5f), 36.0f, 1e-3f);
}

int main() {
  TestInactiveOutsideMatch();
  TestReadHurtboxesAndLiveHitboxes();
  TestViewportAndProjection();
  if (g_failures == 0) {
    std::printf("PASSED: %d checks, 0 failures\n", g_checks);
    return 0;
  }
  std::printf("FAILED: %d checks, %d failures\n", g_checks, g_failures);
  return 1;
}
