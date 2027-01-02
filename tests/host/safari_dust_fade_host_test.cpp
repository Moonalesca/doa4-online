// Host unit test for src/doa4_safari_dust_fade.h (Savannah Safari stampede dust fade fix).
// Pure C++23, no SDK dependency, runs on Windows and Linux/POSIX.

#include "../../src/doa4_safari_dust_fade.h"

#include <bit>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <limits>
#include <vector>

namespace {

using namespace doa4::safari_dust_fade;

int g_checks = 0;
int g_failures = 0;

void Check(bool ok, const char* expr, int line) {
  ++g_checks;
  if (!ok) {
    ++g_failures;
    std::fprintf(stderr, "FAIL line %d: %s\n", line, expr);
  }
}

#define CHECK(expr) Check((expr), #expr, __LINE__)

void StoreBe32(uint8_t* base, uint32_t addr, uint32_t v) {
  base[addr + 0u] = static_cast<uint8_t>((v >> 24) & 0xFFu);
  base[addr + 1u] = static_cast<uint8_t>((v >> 16) & 0xFFu);
  base[addr + 2u] = static_cast<uint8_t>((v >> 8) & 0xFFu);
  base[addr + 3u] = static_cast<uint8_t>(v & 0xFFu);
}

uint32_t LoadBe32(const uint8_t* base, uint32_t addr) {
  return (static_cast<uint32_t>(base[addr + 0u]) << 24) |
         (static_cast<uint32_t>(base[addr + 1u]) << 16) |
         (static_cast<uint32_t>(base[addr + 2u]) << 8) |
         static_cast<uint32_t>(base[addr + 3u]);
}

void StoreBeF32(uint8_t* base, uint32_t addr, float v) {
  StoreBe32(base, addr, std::bit_cast<uint32_t>(v));
}

struct SyntheticSafari {
  static constexpr uint32_t kVariantAddr = 0x0100u;
  static constexpr uint32_t kVisibleAddr = 0x0104u;
  static constexpr uint32_t kRecordsPtrSlot = 0x0108u;
  static constexpr uint32_t kWrapperAddr = 0x0200u;
  static constexpr uint32_t kDeviceAddr = 0x1000u;
  static constexpr uint32_t kRecordsAddr = 0x6000u;
  static constexpr uint32_t kVertexAddr = 0x10000u;

  std::vector<uint8_t> mem;

  SyntheticSafari() : mem(0x20000u, 0u) {
    mem[kVariantAddr] = 2u;
    StoreBe32(mem.data(), kRecordsPtrSlot, kRecordsAddr);
    StoreBe32(mem.data(), kWrapperAddr + kDeviceWrapperDeviceOff, kDeviceAddr);
    StoreBe32(mem.data(), kDeviceAddr + kDeviceCmdPtrOff, 0x0800u);
    StoreBe32(mem.data(), kDeviceAddr + kDeviceImmediateDrawEndOff, 0x0800u);
    StoreBe32(mem.data(), kDeviceAddr + kDeviceImmediateVertexDataOff, 0x0900u);
  }

  void SetRecord(uint32_t idx, bool visible, float opacity, uint32_t frames_left = 50u, uint32_t life = 60u) {
    const uint32_t rec = kRecordsAddr + idx * kRecordStride;
    StoreBe32(mem.data(), rec + kRecordVisibleOff, visible ? 1u : 0u);
    StoreBeF32(mem.data(), rec + kRecordOpacityOff, opacity);
    StoreBe32(mem.data(), rec + kRecordFramesLeftOff, frames_left);
    StoreBe32(mem.data(), rec + kRecordLifeOff, life);
  }

  // Simulates sub_826BF5D0 emitting hardcoded 0xFFFFE0D0 quads and committing cmdPtr = immediateDrawEnd.
  void SimulateDraw(uint32_t visible_count, uint32_t vertex_addr = kVertexAddr,
                    uint32_t color_word = kDustHardcodedColor) {
    StoreBe32(mem.data(), kVisibleAddr, visible_count);
    for (uint32_t q = 0u; q < visible_count; ++q) {
      const uint32_t quad = vertex_addr + q * kQuadStride;
      // Write sentinel position/UV floats so we can verify they are never touched.
      StoreBe32(mem.data(), quad + 0u, 0x3F800000u + q);
      StoreBe32(mem.data(), quad + 16u, 0x00000000u);
      StoreBe32(mem.data(), quad + 92u, 0x3F800000u);
      for (uint32_t off : kVertexColorOffsets) {
        StoreBe32(mem.data(), quad + off, color_word);
      }
    }
    const uint32_t new_end = 0x0828u;
    StoreBe32(mem.data(), kDeviceAddr + kDeviceImmediateDrawEndOff, new_end);
    StoreBe32(mem.data(), kDeviceAddr + kDeviceImmediateVertexDataOff, vertex_addr);
    StoreBe32(mem.data(), kDeviceAddr + kDeviceImmediateDwordCountOff, visible_count * kQuadDwords);
    StoreBe32(mem.data(), kDeviceAddr + kDeviceCmdPtrOff, new_end);
  }

  PatchResult PatchDetailed(const PreDrawSnapshot& pre) {
    return PatchEmittedDustQuadsDetailed(mem.data(), pre, kVariantAddr, kVisibleAddr, kRecordsPtrSlot, kWrapperAddr);
  }

  uint32_t Patch(const PreDrawSnapshot& pre) {
    return PatchEmittedDustQuads(mem.data(), pre, kVariantAddr, kVisibleAddr, kRecordsPtrSlot, kWrapperAddr);
  }
};

void TestPackDustColor() {
  CHECK(PackDustColor(0.0f) == 0x00FFE0D0u);
  CHECK(PackDustColor(1.0f) == 0xFFFFE0D0u);
  CHECK(PackDustColor(0.5f) == 0x80FFE0D0u);
  CHECK(PackDustColor(0.1f) == 0x1AFFE0D0u);  // round(25.5) = 26 = 0x1A
  CHECK(PackDustColor(0.9f) == 0xE6FFE0D0u);  // round(229.5) = 230 = 0xE6
  CHECK(PackDustColor(-0.5f) == 0x00FFE0D0u);
  CHECK(PackDustColor(2.5f) == 0xFFFFE0D0u);
  CHECK(PackDustColor(std::numeric_limits<float>::quiet_NaN()) == 0x00FFE0D0u);
  CHECK(PackDustColor(std::numeric_limits<float>::infinity()) == 0xFFFFE0D0u);
  CHECK(PackDustColor(-std::numeric_limits<float>::infinity()) == 0x00FFE0D0u);
}

bool Near(float a, float b, float eps = 1e-4f) {
  return std::fabs(a - b) <= eps;
}

void TestComputeDustOpacityCurve() {
  // Endpoints & peak of 60-frame sprite life (10-frame smoothstep fade-in, 50-frame smoothstep fade-out).
  CHECK(Near(ComputeDustOpacity(60u, 60u, 0.0f), 0.0f));
  CHECK(Near(ComputeDustOpacity(55u, 60u, 0.5f), 0.5f));
  CHECK(Near(ComputeDustOpacity(50u, 60u, 1.0f), 1.0f));
  CHECK(Near(ComputeDustOpacity(25u, 60u, 1.0f), 0.5f));
  CHECK(Near(ComputeDustOpacity(0u, 60u, 0.0f), 0.0f));

  // Monotonically increasing during fade-in (age 0..10 -> frames_left 60..50).
  float prev = ComputeDustOpacity(60u, 60u, 0.0f);
  for (uint32_t fl = 59u; fl >= 50u; --fl) {
    const float cur = ComputeDustOpacity(fl, 60u, 1.0f);
    CHECK(cur > prev);
    prev = cur;
  }

  // Monotonically decreasing across the entire 50-frame fade-out (frames_left 50..0).
  prev = ComputeDustOpacity(50u, 60u, 1.0f);
  for (int fl = 49; fl >= 0; --fl) {
    const float cur = ComputeDustOpacity(static_cast<uint32_t>(fl), 60u, 1.0f);
    CHECK(cur < prev);
    prev = cur;
  }

  // Gradual feathered tail near disappearance (no 10-frame cliff from 1.0 -> 0.0).
  const float at_10 = ComputeDustOpacity(10u, 60u, 1.0f);
  const float at_5 = ComputeDustOpacity(5u, 60u, 0.5f);
  CHECK(at_10 > 0.05f && at_10 < 0.15f);  // smoothstep(0.2) = 0.104
  CHECK(at_5 > 0.01f && at_5 < 0.05f);    // smoothstep(0.1) = 0.028

  // Fallback to clamped retail opacity when life/frames_left metadata is invalid.
  CHECK(Near(ComputeDustOpacity(10u, 0u, 0.35f), 0.35f));
  CHECK(Near(ComputeDustOpacity(70u, 60u, 0.4f), 0.4f));
  CHECK(Near(ComputeDustOpacity(5u, 10u, 0.25f), 0.25f));
  CHECK(Near(ComputeDustOpacity(5u, 0u, std::numeric_limits<float>::quiet_NaN()), 0.0f));
}

void TestPatchesVisibleRecordsInOrderAndPreservesGeometry() {
  SyntheticSafari s;
  // Mix visible and invisible records across the 198-record pool (including first and last slots).
  s.SetRecord(0u, true, 0.0f, 60u, 60u);     // quad 0: age 0 -> 0.0 (alpha 0x00)
  s.SetRecord(1u, false, 0.5f, 30u, 60u);    // skipped
  s.SetRecord(5u, true, 1.0f, 25u, 60u);     // quad 1: midpoint of 50-frame fade-out -> 0.5 (alpha 0x80)
  s.SetRecord(100u, true, 1.0f, 50u, 60u);   // quad 2: peak -> 1.0 (alpha 0xFF)
  s.SetRecord(197u, true, 1.0f, 10u, 60u);   // quad 3: feathered tail -> smoothstep(0.2) = 0.104

  const PreDrawSnapshot pre = CapturePreDraw(s.mem.data(), SyntheticSafari::kWrapperAddr);
  s.SimulateDraw(4u);

  const PatchResult res = s.PatchDetailed(pre);
  CHECK(res.skip_reason == SkipReason::kNone);
  CHECK(res.visible_count == 4u);
  CHECK(res.patched == 4u);
  CHECK(res.color_mismatch == 0u);
  CHECK(res.min_alpha == 0u);
  CHECK(res.max_alpha == 255u);

  const uint32_t expected[4] = {
      PackDustColor(ComputeDustOpacity(60u, 60u, 0.0f)),
      PackDustColor(ComputeDustOpacity(25u, 60u, 1.0f)),
      PackDustColor(ComputeDustOpacity(50u, 60u, 1.0f)),
      PackDustColor(ComputeDustOpacity(10u, 60u, 1.0f)),
  };
  for (uint32_t q = 0u; q < 4u; ++q) {
    const uint32_t quad = SyntheticSafari::kVertexAddr + q * kQuadStride;
    for (uint32_t off : kVertexColorOffsets) {
      CHECK(LoadBe32(s.mem.data(), quad + off) == expected[q]);
    }
    // Position and UV words untouched
    CHECK(LoadBe32(s.mem.data(), quad + 0u) == 0x3F800000u + q);
    CHECK(LoadBe32(s.mem.data(), quad + 92u) == 0x3F800000u);
  }
}

void TestSkipsWhenStageVariantZeroOrNoDrawCommitted() {
  // 1) stage_variant == 0 -> early out
  {
    SyntheticSafari s;
    s.mem[SyntheticSafari::kVariantAddr] = 0u;
    s.SetRecord(0u, true, 0.2f);
    const PreDrawSnapshot pre = CapturePreDraw(s.mem.data(), SyntheticSafari::kWrapperAddr);
    s.SimulateDraw(1u);
    const PatchResult r = s.PatchDetailed(pre);
    CHECK(r.patched == 0u);
    CHECK(r.skip_reason == SkipReason::kStageVariantZero);
    CHECK(LoadBe32(s.mem.data(), SyntheticSafari::kVertexAddr + 12u) == kDustHardcodedColor);
  }

  // 2) BeginVertices returned NULL (device state unchanged from pre-draw snapshot)
  {
    SyntheticSafari s;
    s.SetRecord(0u, true, 0.2f);
    StoreBe32(s.mem.data(), SyntheticSafari::kVisibleAddr, 1u);
    StoreBe32(s.mem.data(), SyntheticSafari::kDeviceAddr + kDeviceImmediateDwordCountOff, 1u * kQuadDwords);
    const PreDrawSnapshot pre = CapturePreDraw(s.mem.data(), SyntheticSafari::kWrapperAddr);
    // No SimulateDraw: cmdPtr, drawEnd, vertexData all match pre
    const PatchResult r = s.PatchDetailed(pre);
    CHECK(r.patched == 0u);
    CHECK(r.skip_reason == SkipReason::kUnchangedSnapshot);
  }

  // 3) cmdPtr != immediateDrawEnd (uncommitted draw)
  {
    SyntheticSafari s;
    s.SetRecord(0u, true, 0.2f);
    const PreDrawSnapshot pre = CapturePreDraw(s.mem.data(), SyntheticSafari::kWrapperAddr);
    s.SimulateDraw(1u);
    StoreBe32(s.mem.data(), SyntheticSafari::kDeviceAddr + kDeviceCmdPtrOff, 0x0804u);
    const PatchResult r = s.PatchDetailed(pre);
    CHECK(r.patched == 0u);
    CHECK(r.skip_reason == SkipReason::kDrawNotCommitted);
    CHECK(LoadBe32(s.mem.data(), SyntheticSafari::kVertexAddr + 12u) == kDustHardcodedColor);
  }

  // 4) immediateDwordCount mismatch (not our visible_count * 24 draw)
  {
    SyntheticSafari s;
    s.SetRecord(0u, true, 0.2f);
    const PreDrawSnapshot pre = CapturePreDraw(s.mem.data(), SyntheticSafari::kWrapperAddr);
    s.SimulateDraw(1u);
    StoreBe32(s.mem.data(), SyntheticSafari::kDeviceAddr + kDeviceImmediateDwordCountOff, 99u);
    const PatchResult r = s.PatchDetailed(pre);
    CHECK(r.patched == 0u);
    CHECK(r.skip_reason == SkipReason::kDwordCountMismatch);
  }

  // 5) visible_count == 0 or > 198
  {
    SyntheticSafari s;
    const PreDrawSnapshot pre = CapturePreDraw(s.mem.data(), SyntheticSafari::kWrapperAddr);
    s.SimulateDraw(0u);
    const PatchResult r0 = s.PatchDetailed(pre);
    CHECK(r0.patched == 0u);
    CHECK(r0.skip_reason == SkipReason::kVisibleCountZero);
    StoreBe32(s.mem.data(), SyntheticSafari::kVisibleAddr, kRecordCount + 1u);
    const PatchResult r_over = s.PatchDetailed(pre);
    CHECK(r_over.patched == 0u);
    CHECK(r_over.skip_reason == SkipReason::kVisibleCountOutOfRange);
  }
}

void TestRefusesUnexpectedQuadColorAndClampsVisibleCount() {
  // 1) Quad color does not match hardcoded 0xFFFFE0D0 -> left untouched
  {
    SyntheticSafari s;
    s.SetRecord(0u, true, 0.2f);
    const PreDrawSnapshot pre = CapturePreDraw(s.mem.data(), SyntheticSafari::kWrapperAddr);
    s.SimulateDraw(1u, SyntheticSafari::kVertexAddr, 0xFF112233u);
    const PatchResult r = s.PatchDetailed(pre);
    CHECK(r.skip_reason == SkipReason::kNone);
    CHECK(r.patched == 0u);
    CHECK(r.color_mismatch == 1u);
    CHECK(r.min_alpha == 0u && r.max_alpha == 0u);
    CHECK(LoadBe32(s.mem.data(), SyntheticSafari::kVertexAddr + 12u) == 0xFF112233u);
  }

  // 2) More visible flags than visible_count -> never writes past visible_count quads
  {
    SyntheticSafari s;
    s.SetRecord(0u, true, 0.2f);
    s.SetRecord(1u, true, 0.4f);
    s.SetRecord(2u, true, 0.6f);
    const PreDrawSnapshot pre = CapturePreDraw(s.mem.data(), SyntheticSafari::kWrapperAddr);
    s.SimulateDraw(2u);
    // Sentinel past quad 1
    StoreBe32(s.mem.data(), SyntheticSafari::kVertexAddr + 2u * kQuadStride + 12u, 0xDEADBEEFu);
    CHECK(s.Patch(pre) == 2u);
    CHECK(LoadBe32(s.mem.data(), SyntheticSafari::kVertexAddr + 2u * kQuadStride + 12u) == 0xDEADBEEFu);
  }

  // 3) Null base / null records / null device safe
  {
    PreDrawSnapshot pre{};
    const PatchResult r_null = PatchEmittedDustQuadsDetailed(nullptr, pre);
    CHECK(r_null.patched == 0u);
    CHECK(r_null.skip_reason == SkipReason::kNullBase);

    SyntheticSafari s;
    StoreBe32(s.mem.data(), SyntheticSafari::kRecordsPtrSlot, 0u);
    const PreDrawSnapshot p2 = CapturePreDraw(s.mem.data(), SyntheticSafari::kWrapperAddr);
    s.SimulateDraw(1u);
    const PatchResult r_rec = s.PatchDetailed(p2);
    CHECK(r_rec.patched == 0u);
    CHECK(r_rec.skip_reason == SkipReason::kNullRecords);

    StoreBe32(s.mem.data(), SyntheticSafari::kRecordsPtrSlot, SyntheticSafari::kRecordsAddr);
    StoreBe32(s.mem.data(), SyntheticSafari::kWrapperAddr + kDeviceWrapperDeviceOff, 0u);
    const PatchResult r_dev = s.PatchDetailed(p2);
    CHECK(r_dev.patched == 0u);
    CHECK(r_dev.skip_reason == SkipReason::kNullDevice);
  }

  // 4) Physical-offset helper & SkipReasonName sanity
  {
    CHECK(detail::PhysHostOffset(0x831984ACu) == 0u);
#if defined(REX_PHYSICAL_OFFSET_IN_CODE) && REX_PHYSICAL_OFFSET_IN_CODE
    CHECK(detail::PhysHostOffset(0xE0000000u) == 0x1000u);
    CHECK(detail::PhysHostOffset(0xFFFFEFFCu) == 0x1000u);
#else
    CHECK(detail::PhysHostOffset(0xE0000000u) == 0u);
#endif
    CHECK(SkipReasonName(SkipReason::kNone)[0] != '\0');
    CHECK(SkipReasonName(SkipReason::kDwordCountMismatch)[0] != '\0');
  }
}

}  // namespace

int main() {
  TestPackDustColor();
  TestComputeDustOpacityCurve();
  TestPatchesVisibleRecordsInOrderAndPreservesGeometry();
  TestSkipsWhenStageVariantZeroOrNoDrawCommitted();
  TestRefusesUnexpectedQuadColorAndClampsVisibleCount();

  if (g_failures == 0) {
    std::printf("PASSED: %d checks, 0 failures\n", g_checks);
    return 0;
  }
  std::printf("FAILED: %d checks, %d failures\n", g_checks, g_failures);
  return 1;
}
