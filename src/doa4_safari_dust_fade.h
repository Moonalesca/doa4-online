// Render-only cosmetic fix for Savannah Safari (Stage 0x18) buffalo stampede dust clouds.
//
// In retail DOA4, fx_StepTimedSpriteRecords198 (sub_826BF460) computes a 60-frame opacity curve
// (10-frame fade-in, 40-frame flat 1.0 hold, 10-frame linear fade-out) and stores it at
// record + 0x2C for each of the 198 stampede dust sprites, while gfx_DrawTimedSpriteRecordsStage18
// (sub_826BF5D0) ignores +0x2C and stamps hardcoded D3DCOLOR 0xFFFFE0D0 (100% alpha) onto all four
// vertices of every visible dust quad.
//
// Even retail's +0x2C curve holds 100% alpha for 40 frames while the cloud grows to maximum size
// and then drops 1.0 -> 0.0 in just 10 frames (0.167 s), which still reads as an abrupt pop-out.
// This module patches the 4 vertex color dwords of each quad emitted by sub_826BF5D0 in the
// transient D3D immediate command ring buffer (device->immediateVertexData) right after
// sub_826BF5D0 returns, before any GPU kick, using each visible record's lifetime counters
// (+0x38 frames_left, +0x3C life) to shape a smooth 10-frame fade-in and gradual ~50-frame
// smoothstep fade-out. No persistent guest simulation/.data/heap memory is ever modified.
//
// Pure C++ (no SDK dependency) so it can be unit-tested standalone on Windows and POSIX hosts.

#pragma once

#include <array>
#include <bit>
#include <cstddef>
#include <cstdint>

namespace doa4::safari_dust_fade {

// Verified guest addresses from sub_826BF030, sub_826BF460, sub_826BF5D0, and sub_82750AC8.
inline constexpr uint32_t kStageVariantByteAddr = 0x82FCC8E7u;
inline constexpr uint32_t kVisibleCountAddr = 0x83196218u;
inline constexpr uint32_t kRecordsPtrAddr = 0x831984ACu;
inline constexpr uint32_t kDeviceWrapperAddr = 0x83579C28u;
inline constexpr uint32_t kDeviceWrapperDeviceOff = 0x3Cu;

inline constexpr uint32_t kDeviceCmdPtrOff = 0x0000u;
inline constexpr uint32_t kDeviceImmediateDrawEndOff = 0x3544u;      // 13636
inline constexpr uint32_t kDeviceImmediateVertexDataOff = 0x3548u;   // 13640
inline constexpr uint32_t kDeviceImmediateDwordCountOff = 0x3550u;   // 13648

inline constexpr uint32_t kRecordCount = 198u;   // 0xC6 (6 sprites x 33 buffalo)
inline constexpr uint32_t kRecordStride = 0x50u; // 80 bytes per timed sprite record
inline constexpr uint32_t kRecordOpacityOff = 0x2Cu;
inline constexpr uint32_t kRecordVisibleOff = 0x34u;
inline constexpr uint32_t kRecordFramesLeftOff = 0x38u;
inline constexpr uint32_t kRecordLifeOff = 0x3Cu;

inline constexpr uint32_t kFadeInFrames = 10u;

inline constexpr uint32_t kQuadStride = 96u;     // 4 vertices x 24 bytes (PosColourUv)
inline constexpr uint32_t kQuadDwords = 24u;     // 96 / 4
inline constexpr std::array<uint32_t, 4> kVertexColorOffsets = {12u, 36u, 60u, 84u};

inline constexpr uint32_t kDustBaseRgb = 0x00FFE0D0u;
inline constexpr uint32_t kDustHardcodedColor = 0xFFFFE0D0u;

enum class SkipReason : uint8_t {
  kNone = 0u,
  kNullBase,
  kStageVariantZero,
  kVisibleCountZero,
  kVisibleCountOutOfRange,
  kNullRecords,
  kNullDevice,
  kDrawNotCommitted,
  kUnchangedSnapshot,
  kDwordCountMismatch,
};

inline const char* SkipReasonName(SkipReason reason) noexcept {
  switch (reason) {
    case SkipReason::kNone:
      return "none";
    case SkipReason::kNullBase:
      return "null_base";
    case SkipReason::kStageVariantZero:
      return "stage_variant_zero";
    case SkipReason::kVisibleCountZero:
      return "visible_count_zero";
    case SkipReason::kVisibleCountOutOfRange:
      return "visible_count_out_of_range";
    case SkipReason::kNullRecords:
      return "null_records";
    case SkipReason::kNullDevice:
      return "null_device";
    case SkipReason::kDrawNotCommitted:
      return "draw_not_committed";
    case SkipReason::kUnchangedSnapshot:
      return "unchanged_snapshot";
    case SkipReason::kDwordCountMismatch:
      return "dword_count_mismatch";
  }
  return "unknown";
}

struct PreDrawSnapshot {
  uint32_t device = 0u;
  uint32_t cmd_ptr = 0u;
  uint32_t immediate_draw_end = 0u;
  uint32_t immediate_vertex_data = 0u;
};

struct PatchResult {
  uint32_t visible_count = 0u;
  uint32_t patched = 0u;
  uint32_t color_mismatch = 0u;
  uint8_t min_alpha = 0u;
  uint8_t max_alpha = 0u;
  SkipReason skip_reason = SkipReason::kNone;
};

namespace detail {

// Matches REX_PHYS_HOST_OFFSET / rex::memory::GuestPtr on 16 KiB-page hosts (e.g. macOS arm64),
// where the 0xE0000000 physical view lies 0x1000 further in host memory than its guest address.
inline constexpr size_t PhysHostOffset(uint32_t addr) noexcept {
#if defined(REX_PHYSICAL_OFFSET_IN_CODE) && REX_PHYSICAL_OFFSET_IN_CODE
  return addr >= 0xE0000000u ? 0x1000u : 0u;
#else
  (void)addr;
  return 0u;
#endif
}

inline uint8_t LoadU8(const uint8_t* base, uint32_t addr) {
  return base[static_cast<size_t>(addr) + PhysHostOffset(addr)];
}

inline uint32_t LoadBe32(const uint8_t* base, uint32_t addr) {
  const uint8_t* p = base + static_cast<size_t>(addr) + PhysHostOffset(addr);
  return (static_cast<uint32_t>(p[0]) << 24) |
         (static_cast<uint32_t>(p[1]) << 16) |
         (static_cast<uint32_t>(p[2]) << 8) |
         static_cast<uint32_t>(p[3]);
}

inline void StoreBe32(uint8_t* base, uint32_t addr, uint32_t v) {
  uint8_t* p = base + static_cast<size_t>(addr) + PhysHostOffset(addr);
  p[0] = static_cast<uint8_t>((v >> 24) & 0xFFu);
  p[1] = static_cast<uint8_t>((v >> 16) & 0xFFu);
  p[2] = static_cast<uint8_t>((v >> 8) & 0xFFu);
  p[3] = static_cast<uint8_t>(v & 0xFFu);
}

inline float LoadBeF32(const uint8_t* base, uint32_t addr) {
  return std::bit_cast<float>(LoadBe32(base, addr));
}

}  // namespace detail

inline float ClampOpacity(float opacity) noexcept {
  // !(opacity > 0.0f) maps NaN, -inf, and <= 0.0f safely to 0.0f.
  return !(opacity > 0.0f) ? 0.0f : (opacity >= 1.0f ? 1.0f : opacity);
}

inline float Smoothstep(float t) noexcept {
  const float x = ClampOpacity(t);
  return x * x * (3.0f - 2.0f * x);
}

inline float ComputeDustOpacity(uint32_t frames_left, uint32_t life, float retail_opacity) noexcept {
  if (life <= kFadeInFrames || frames_left > life) {
    return ClampOpacity(retail_opacity);
  }
  const uint32_t age = life - frames_left;
  if (age < kFadeInFrames) {
    return Smoothstep(static_cast<float>(age) / static_cast<float>(kFadeInFrames));
  }
  const uint32_t fade_out_frames = life - kFadeInFrames;
  return Smoothstep(static_cast<float>(frames_left) / static_cast<float>(fade_out_frames));
}

inline uint32_t PackDustColor(float opacity) noexcept {
  const float clamped = ClampOpacity(opacity);
  const uint32_t alpha = static_cast<uint32_t>(clamped * 255.0f + 0.5f) & 0xFFu;
  return (alpha << 24) | kDustBaseRgb;
}

inline PreDrawSnapshot CapturePreDraw(const uint8_t* base, uint32_t device_wrapper_addr = kDeviceWrapperAddr) {
  PreDrawSnapshot snap{};
  if (!base) return snap;
  const uint32_t device = detail::LoadBe32(base, device_wrapper_addr + kDeviceWrapperDeviceOff);
  if (device == 0u) return snap;
  snap.device = device;
  snap.cmd_ptr = detail::LoadBe32(base, device + kDeviceCmdPtrOff);
  snap.immediate_draw_end = detail::LoadBe32(base, device + kDeviceImmediateDrawEndOff);
  snap.immediate_vertex_data = detail::LoadBe32(base, device + kDeviceImmediateVertexDataOff);
  return snap;
}

// Patches the vertex color dwords of the quads emitted by sub_826BF5D0 and reports detailed stats.
// Addresses default to retail guest globals and can be overridden for unit testing in flat buffers.
inline PatchResult PatchEmittedDustQuadsDetailed(uint8_t* base, const PreDrawSnapshot& pre,
                                                 uint32_t stage_variant_addr = kStageVariantByteAddr,
                                                 uint32_t visible_count_addr = kVisibleCountAddr,
                                                 uint32_t records_ptr_addr = kRecordsPtrAddr,
                                                 uint32_t device_wrapper_addr = kDeviceWrapperAddr) {
  PatchResult res{};
  if (!base) {
    res.skip_reason = SkipReason::kNullBase;
    return res;
  }
  if (detail::LoadU8(base, stage_variant_addr) == 0u) {
    res.skip_reason = SkipReason::kStageVariantZero;
    return res;
  }

  const uint32_t visible_count = detail::LoadBe32(base, visible_count_addr);
  res.visible_count = visible_count;
  if (visible_count == 0u) {
    res.skip_reason = SkipReason::kVisibleCountZero;
    return res;
  }
  if (visible_count > kRecordCount) {
    res.skip_reason = SkipReason::kVisibleCountOutOfRange;
    return res;
  }

  const uint32_t records_ptr = detail::LoadBe32(base, records_ptr_addr);
  if (records_ptr == 0u) {
    res.skip_reason = SkipReason::kNullRecords;
    return res;
  }

  const uint32_t device = detail::LoadBe32(base, device_wrapper_addr + kDeviceWrapperDeviceOff);
  if (device == 0u) {
    res.skip_reason = SkipReason::kNullDevice;
    return res;
  }

  const uint32_t cmd_ptr = detail::LoadBe32(base, device + kDeviceCmdPtrOff);
  const uint32_t draw_end = detail::LoadBe32(base, device + kDeviceImmediateDrawEndOff);
  const uint32_t vertex_data = detail::LoadBe32(base, device + kDeviceImmediateVertexDataOff);
  const uint32_t dword_count = detail::LoadBe32(base, device + kDeviceImmediateDwordCountOff);

  if (vertex_data == 0u || cmd_ptr == 0u || cmd_ptr != draw_end) {
    res.skip_reason = SkipReason::kDrawNotCommitted;
    return res;
  }
  if (device == pre.device && cmd_ptr == pre.cmd_ptr && draw_end == pre.immediate_draw_end &&
      vertex_data == pre.immediate_vertex_data) {
    res.skip_reason = SkipReason::kUnchangedSnapshot;
    return res;
  }
  if (dword_count != visible_count * kQuadDwords) {
    res.skip_reason = SkipReason::kDwordCountMismatch;
    return res;
  }

  uint32_t quad_idx = 0u;
  uint8_t min_alpha = 255u;
  uint8_t max_alpha = 0u;
  for (uint32_t i = 0u; i < kRecordCount && quad_idx < visible_count; ++i) {
    const uint32_t rec = records_ptr + i * kRecordStride;
    if (detail::LoadBe32(base, rec + kRecordVisibleOff) == 0u) continue;

    const uint32_t quad = vertex_data + quad_idx * kQuadStride;
    ++quad_idx;

    bool matches = true;
    for (uint32_t off : kVertexColorOffsets) {
      if (detail::LoadBe32(base, quad + off) != kDustHardcodedColor) {
        matches = false;
        break;
      }
    }
    if (!matches) {
      ++res.color_mismatch;
      continue;
    }

    const float retail_opacity = detail::LoadBeF32(base, rec + kRecordOpacityOff);
    const uint32_t frames_left = detail::LoadBe32(base, rec + kRecordFramesLeftOff);
    const uint32_t life = detail::LoadBe32(base, rec + kRecordLifeOff);
    const float opacity = ComputeDustOpacity(frames_left, life, retail_opacity);
    const uint32_t color = PackDustColor(opacity);
    for (uint32_t off : kVertexColorOffsets) {
      detail::StoreBe32(base, quad + off, color);
    }

    const uint8_t alpha = static_cast<uint8_t>((color >> 24) & 0xFFu);
    if (alpha < min_alpha) min_alpha = alpha;
    if (alpha > max_alpha) max_alpha = alpha;
    ++res.patched;
  }

  if (res.patched > 0u) {
    res.min_alpha = min_alpha;
    res.max_alpha = max_alpha;
  }
  return res;
}

inline uint32_t PatchEmittedDustQuads(uint8_t* base, const PreDrawSnapshot& pre,
                                      uint32_t stage_variant_addr = kStageVariantByteAddr,
                                      uint32_t visible_count_addr = kVisibleCountAddr,
                                      uint32_t records_ptr_addr = kRecordsPtrAddr,
                                      uint32_t device_wrapper_addr = kDeviceWrapperAddr) {
  return PatchEmittedDustQuadsDetailed(base, pre, stage_variant_addr, visible_count_addr, records_ptr_addr,
                                       device_wrapper_addr)
      .patched;
}

}  // namespace doa4::safari_dust_fade
