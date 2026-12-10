// Guard for D3DDevice_SetTexture (sub_8274EB20): validates non-null Xbox 360 D3DTexture descriptors before the
// game increments the descriptor's bind count (+0 += 0x80000) and copies its 6-dword Xenos fetch constant into
// device->fetch_constants. If a stale D3DTexture* points into freed/reused memory (e.g. overwritten by newly-loaded
// DXT1 pixel data during a fighter/stage transition), rejecting it here prevents both guest memory corruption
// (writing +0x80000 / fence words into the reused buffer) and GPU DEVICE_REMOVED crashes, while logging the exact
// guest caller (lr) and descriptor fields.
//
// Header only, no SDK: host-tested by tests/host/texture_guard_host_test.cpp.

#pragma once

#include <cstdint>

namespace doa4::texture_guard {

inline constexpr uint32_t kMinGuestAddress = 0x00010000u;
inline constexpr uint32_t kMaxDescriptorAddress = 0xFFFFFFD0u;  // 40-byte descriptor fits in 32-bit space
inline constexpr uint32_t kCommonTypeShift = 16u;
inline constexpr uint32_t kCommonTypeMask = 0x7u;
inline constexpr uint32_t kCommonTypeTexture = 3u;  // D3DCOMMON_TYPE_TEXTURE (D3DBaseTexture)
inline constexpr uint32_t kFetchTypeMask = 0x3u;
inline constexpr uint32_t kFetchTypeTexture = 2u;   // xenos::FetchConstantType::kTexture
inline constexpr uint32_t kMax1DWidthMinus1 = 8191u;
inline constexpr uint32_t kCubeStackDepth = 5u;

enum class Verdict : uint8_t {
  kOk = 0,
  kBadAddress,
  kBadCommonType,
  kBadFetchType,
  kBad1D,
  kBad3D,
  kBadCube,
};

inline const char* VerdictName(Verdict v) {
  switch (v) {
    case Verdict::kOk: return "ok";
    case Verdict::kBadAddress: return "bad_address";
    case Verdict::kBadCommonType: return "common_type";
    case Verdict::kBadFetchType: return "fetch_type";
    case Verdict::kBad1D: return "invalid_1d";
    case Verdict::kBad3D: return "invalid_3d";
    case Verdict::kBadCube: return "invalid_cube";
  }
  return "unknown";
}

inline bool AddressPlausible(uint32_t addr) {
  return addr >= kMinGuestAddress && addr <= kMaxDescriptorAddress;
}

// Validates the 40-byte Xbox 360 D3DTexture descriptor header (+0 Common, +16..+36 Format dword_0..5).
// All checks are strict Xenos / D3D9 invariants (zero false positives on valid 1D/2D/3D/Cube textures).
inline Verdict ValidateDescriptor(uint32_t common, uint32_t dword_0, uint32_t dword_1, uint32_t dword_2,
                                  uint32_t dword_5) {
  if (((common >> kCommonTypeShift) & kCommonTypeMask) != kCommonTypeTexture) {
    return Verdict::kBadCommonType;
  }
  if ((dword_0 & kFetchTypeMask) != kFetchTypeTexture) {
    return Verdict::kBadFetchType;
  }
  const uint32_t dimension = (dword_5 >> 9u) & 3u;
  const bool stacked = ((dword_1 >> 10u) & 1u) != 0u;
  switch (dimension) {
    case 0u: {  // k1D
      const uint32_t width_minus_1 = dword_2 & 0x00FFFFFFu;
      const bool tiled = (dword_0 >> 31u) != 0u;
      const bool packed_mips = ((dword_5 >> 11u) & 1u) != 0u;
      if (width_minus_1 > kMax1DWidthMinus1 || tiled || packed_mips || stacked) {
        return Verdict::kBad1D;
      }
      break;
    }
    case 1u:  // k2DOrStacked
      break;
    case 2u:  // k3D
      if (stacked) {
        return Verdict::kBad3D;
      }
      break;
    case 3u: {  // kCube
      const uint32_t stack_depth = (dword_2 >> 26u) & 0x3Fu;
      if (stacked || stack_depth != kCubeStackDepth) {
        return Verdict::kBadCube;
      }
      break;
    }
  }
  return Verdict::kOk;
}

}  // namespace doa4::texture_guard
