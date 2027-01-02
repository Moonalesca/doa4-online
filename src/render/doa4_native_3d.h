// Pure 3D state decoding, index/rect primitive expansion, vertex declaration hashing,
// buffer upload coalescing, and 3D frame command PODs.
// Standalone C++23 header with zero SDK, SDL, or Win32 dependencies; POSIX-testable.
#pragma once

#include <algorithm>
#include <atomic>
#include <bit>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <deque>
#include <limits>
#include <list>
#include <optional>
#include <span>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <vector>

#if defined(__SSSE3__)
#include <tmmintrin.h>
#endif

#include "render/doa4_native_2d.h"

namespace doa4::native_render {

// Verified DOA4 Xbox 360 D3dDevice and resource byte offsets.
inline constexpr uint32_t kDevVertexFetchOffset = 0x06F0u;
inline constexpr uint32_t kDevPsConstantsOffset = 0x1780u;
inline constexpr uint32_t kDevVsBoolConstantsOffset = 0x2780u;
inline constexpr uint32_t kDevPsBoolConstantsOffset = 0x2790u;
inline constexpr uint32_t kDevVsIntConstantsOffset = 0x27A0u;
inline constexpr uint32_t kDevPsIntConstantsOffset = 0x27E0u;
inline constexpr uint32_t kDevRbBcControlOffset = 0x28A0u;
inline constexpr uint32_t kDevRecordFlagsOffset = 0x28C0u;
inline constexpr uint32_t kDevVertexDeclOffset = 0x2C90u;
inline constexpr uint32_t kDevRbColorInfoOffset = 0x2CC4u;
inline constexpr uint32_t kDevRbDepthInfoOffset = 0x2CC8u;
inline constexpr uint32_t kDevVgtIndxOffset = 0x2D14u;
inline constexpr uint32_t kDevVgtMultiPrimResetOffset = 0x2D18u;
inline constexpr uint32_t kDevRbStencilRefMaskBfOffset = 0x2D3Cu;
inline constexpr uint32_t kDevRbStencilRefMaskOffset = 0x2D40u;
inline constexpr uint32_t kDevRbDepthControlOffset = 0x2D74u;
inline constexpr uint32_t kDevPaClVteCntlOffset = 0x2D8Cu;
inline constexpr uint32_t kDevPaSuVtxCntlOffset = 0x2E00u;
inline constexpr uint32_t kDevPaSuPolyOffsetFrontScaleOffset = 0x2E90u;
inline constexpr uint32_t kDevPaSuPolyOffsetBackScaleOffset = 0x2E98u;
inline constexpr uint32_t kDevPaSuPolyOffsetBackOffsetOffset = 0x2E9Cu;
inline constexpr uint32_t kDevIndexBufferOffset = 0x30F4u;
inline constexpr uint32_t kDevStreamsOffset = 0x310Cu;
inline constexpr uint32_t kDevStreamStridesOffset = 0x3190u;
inline constexpr uint32_t kDevTilingWidthOffset = 0x34A4u;
inline constexpr uint32_t kDevTilingHeightOffset = 0x34A8u;

inline constexpr uint32_t kResCommonOffset = 0x00u;
inline constexpr uint32_t kResTypeMask = 0x70000u;
inline constexpr uint32_t kResTypeVb = 0x10000u;
inline constexpr uint32_t kResTypeIb = 0x20000u;
inline constexpr uint32_t kResTypeTex = 0x30000u;

// Additional Xenos primitive type constants (list/strip/rect/quad live in doa4_native_2d.h).
inline constexpr uint32_t kPrimPointList = 0x01u;
inline constexpr uint32_t kPrimLineList = 0x02u;
inline constexpr uint32_t kPrimLineStrip = 0x03u;
inline constexpr uint32_t kPrimTriangleFan = 0x05u;
inline constexpr uint32_t kPrimLineLoop = 0x0Cu;
inline constexpr uint32_t kPrimQuadStrip = 0x0Eu;

// Converts a guest virtual address to a physical RAM offset (handles the +0x1000 0xE0000000+ gap).
constexpr uint32_t GuestVaToPhys(uint32_t va) noexcept {
  return (((va >> 20u) + 0x200u) & 0x1000u) + (va & 0x1FFFFFFFu);
}

struct NativeDepthStencilKey {
  bool enable_depth_test = false;
  bool enable_depth_write = false;
  uint8_t depth_func = 7u;  // Xenos CompareFunction (7 = kAlways)
  bool enable_stencil_test = false;
  uint8_t front_stencil_func = 7u;
  uint8_t front_fail_op = 0u;
  uint8_t front_pass_op = 0u;
  uint8_t front_depth_fail_op = 0u;
  uint8_t back_stencil_func = 7u;
  uint8_t back_fail_op = 0u;
  uint8_t back_pass_op = 0u;
  uint8_t back_depth_fail_op = 0u;
  uint8_t stencil_compare_mask = 0xFFu;
  uint8_t stencil_write_mask = 0xFFu;
  uint8_t back_stencil_compare_mask = 0xFFu;
  uint8_t back_stencil_write_mask = 0xFFu;
  uint8_t stencil_ref = 0u;
  uint8_t back_stencil_ref = 0u;
  constexpr bool operator==(const NativeDepthStencilKey&) const noexcept = default;
};

// Decodes host-endian Xenos RB_DEPTHCONTROL, RB_STENCILREFMASK, and RB_STENCILREFMASK_BF.
// When has_depth_target is false, forces both depth and stencil disabled.
constexpr NativeDepthStencilKey DecodeDepthStencilState(uint32_t rb_depthcontrol,
                                                        uint32_t rb_stencil_ref_mask,
                                                        uint32_t rb_stencil_ref_mask_bf,
                                                        bool has_depth_target) noexcept {
  NativeDepthStencilKey key;
  if (!has_depth_target) {
    return key;
  }

  key.enable_stencil_test = (rb_depthcontrol & 1u) != 0u;
  key.enable_depth_test = (rb_depthcontrol & (1u << 1u)) != 0u;
  key.enable_depth_write = key.enable_depth_test && ((rb_depthcontrol & (1u << 2u)) != 0u);
  key.depth_func = static_cast<uint8_t>((rb_depthcontrol >> 4u) & 0x07u);

  key.front_stencil_func = static_cast<uint8_t>((rb_depthcontrol >> 8u) & 0x07u);
  key.front_fail_op = static_cast<uint8_t>((rb_depthcontrol >> 11u) & 0x07u);
  key.front_pass_op = static_cast<uint8_t>((rb_depthcontrol >> 14u) & 0x07u);
  key.front_depth_fail_op = static_cast<uint8_t>((rb_depthcontrol >> 17u) & 0x07u);

  key.stencil_ref = static_cast<uint8_t>(rb_stencil_ref_mask & 0xFFu);
  key.stencil_compare_mask = static_cast<uint8_t>((rb_stencil_ref_mask >> 8u) & 0xFFu);
  key.stencil_write_mask = static_cast<uint8_t>((rb_stencil_ref_mask >> 16u) & 0xFFu);

  const bool backface_enable = (rb_depthcontrol & (1u << 7u)) != 0u;
  if (backface_enable) {
    key.back_stencil_func = static_cast<uint8_t>((rb_depthcontrol >> 20u) & 0x07u);
    key.back_fail_op = static_cast<uint8_t>((rb_depthcontrol >> 23u) & 0x07u);
    key.back_pass_op = static_cast<uint8_t>((rb_depthcontrol >> 26u) & 0x07u);
    key.back_depth_fail_op = static_cast<uint8_t>((rb_depthcontrol >> 29u) & 0x07u);
    key.back_stencil_ref = static_cast<uint8_t>(rb_stencil_ref_mask_bf & 0xFFu);
    key.back_stencil_compare_mask = static_cast<uint8_t>((rb_stencil_ref_mask_bf >> 8u) & 0xFFu);
    key.back_stencil_write_mask = static_cast<uint8_t>((rb_stencil_ref_mask_bf >> 16u) & 0xFFu);
  } else {
    key.back_stencil_func = key.front_stencil_func;
    key.back_fail_op = key.front_fail_op;
    key.back_pass_op = key.front_pass_op;
    key.back_depth_fail_op = key.front_depth_fail_op;
    key.back_stencil_ref = key.stencil_ref;
    key.back_stencil_compare_mask = key.stencil_compare_mask;
    key.back_stencil_write_mask = key.stencil_write_mask;
  }
  return key;
}

struct NativeRasterizerKey {
  uint8_t cull_mode = 0u;  // 0 = none, 1 = front, 2 = back, 3 = front+back
  bool front_face_cw = false;
  bool fill_wireframe = false;
  bool enable_depth_bias = false;
  float depth_bias_constant = 0.0f;
  float slope_scale_depth_bias = 0.0f;
  bool enable_depth_clip = true;
  constexpr bool operator==(const NativeRasterizerKey&) const noexcept = default;
};

// Supported native main depth-stencil surface formats. Prefers D24_UNORM_S8_UINT (matching Xenos
// 24-bit depth + 8-bit stencil); falls back to D32_FLOAT_S8_UINT on AMD Vulkan drivers (RADV /
// AMDVLK) that do not expose VK_FORMAT_D24_UNORM_S8_UINT.
enum class NativeDepthFormatKind : uint8_t {
  kD24UnormS8 = 0,
  kD32FloatS8 = 1,
};

constexpr NativeDepthFormatKind ChooseNativeDepthFormat(bool supports_d24_s8,
                                                        bool supports_d32f_s8) noexcept {
  if (supports_d24_s8) {
    return NativeDepthFormatKind::kD24UnormS8;
  }
  if (supports_d32f_s8) {
    return NativeDepthFormatKind::kD32FloatS8;
  }
  return NativeDepthFormatKind::kD24UnormS8;
}

// Converts a normalized Xenos PA_SU_POLY_OFFSET_FRONT_OFFSET float into integer depth bias ULP
// units. Both D24_UNORM_S8_UINT and unorm24-emulated D32_FLOAT_S8_UINT use 2^24 - 1 (matching
// SDK Xenos draw_state.h: float depth bias unit is 2^(exponent - 23), which is 2^-24 on [0.5, 1)).
inline constexpr float kXenosDepthBiasUnorm24Factor = 16777215.0f;
inline constexpr float kXenosDepthBiasFloat32Factor = 16777215.0f;

inline float ScaleXenosDepthBiasConstantUnorm24(float front_offset) noexcept {
  if (!std::isfinite(front_offset) || front_offset == 0.0f) {
    return 0.0f;
  }
  const float scaled = std::ceil(std::fabs(front_offset) * kXenosDepthBiasUnorm24Factor);
  const float clamped = std::fmin(scaled, kXenosDepthBiasUnorm24Factor);
  return std::copysign(clamped, front_offset);
}

inline float ScaleXenosDepthBiasConstantForFormat(float front_offset,
                                                  NativeDepthFormatKind depth_fmt) noexcept {
  if (depth_fmt == NativeDepthFormatKind::kD24UnormS8) {
    return ScaleXenosDepthBiasConstantUnorm24(front_offset);
  }
  if (!std::isfinite(front_offset) || front_offset == 0.0f) {
    return 0.0f;
  }
  const float scaled = std::ceil(std::fabs(front_offset) * kXenosDepthBiasFloat32Factor);
  const float clamped = std::fmin(scaled, kXenosDepthBiasFloat32Factor);
  return std::copysign(clamped, front_offset);
}

// Packed 12-bit identity RGBA swizzle constant: (0 | (1 << 3) | (2 << 6) | (3 << 9)) == 0x688.
inline constexpr uint32_t kIdentityTexSwizzleMask = 0x688u;

// Returns true when all 4 channels use identity RGBA swizzle and unsigned sign_mode (0),
// allowing the PS meta uniform to leave kTexSwizValidFlag clear and skip shader swizzle/sign ALU.
constexpr bool IsIdentityUnsignedTexSwizzle(const uint8_t swizzle[4],
                                            const uint8_t sign_mode[4]) noexcept {
  return (swizzle[0] & 0x07u) == 0u && (swizzle[1] & 0x07u) == 1u &&
         (swizzle[2] & 0x07u) == 2u && (swizzle[3] & 0x07u) == 3u &&
         (sign_mode[0] & 0x03u) == 0u && (sign_mode[1] & 0x03u) == 0u &&
         (sign_mode[2] & 0x03u) == 0u && (sign_mode[3] & 0x03u) == 0u;
}

// Encodes texture exp_adjust_scale into PsMeta tex_swiz[slot].y. Returns 0u when the scale is
// an identity no-op (0.0f or 1.0f) so the pixel shader skips the runtime multiply branch.
inline uint32_t PackPsTexExpAdjustBits(float exp_adjust_scale) noexcept {
  if (exp_adjust_scale == 0.0f || exp_adjust_scale == 1.0f) {
    return 0u;
  }
  return std::bit_cast<uint32_t>(exp_adjust_scale);
}

// Decodes host-endian Xenos PA_SU_SC_MODE_CNTL, polygon offset registers, and clip_disable.
// Divides slope scale by 16.0f (subpixel unit scale per 82757048.asm).
constexpr NativeRasterizerKey DecodeRasterizerState(uint32_t pa_su_sc_mode_cntl,
                                                    float front_scale,
                                                    float front_offset,
                                                    bool clip_disable,
                                                    float back_scale = 0.0f,
                                                    float back_offset = 0.0f) noexcept {
  NativeRasterizerKey key;
  const bool cull_front = (pa_su_sc_mode_cntl & 1u) != 0u;
  const bool cull_back = (pa_su_sc_mode_cntl & (1u << 1u)) != 0u;
  key.cull_mode =
      static_cast<uint8_t>((cull_front ? 1u : 0u) | (cull_back ? 2u : 0u));
  key.front_face_cw = (pa_su_sc_mode_cntl & (1u << 2u)) != 0u;

  const uint32_t poly_mode = (pa_su_sc_mode_cntl >> 3u) & 0x03u;
  if (poly_mode == 1u) {
    const uint32_t front_ptype = (pa_su_sc_mode_cntl >> 5u) & 0x07u;
    const uint32_t back_ptype = (pa_su_sc_mode_cntl >> 8u) & 0x07u;
    const uint32_t active_ptype = (key.cull_mode == 1u) ? back_ptype : front_ptype;
    key.fill_wireframe = (active_ptype == 1u);
  }

  const bool front_enable = (pa_su_sc_mode_cntl & (1u << 11u)) != 0u;
  const bool back_enable = (pa_su_sc_mode_cntl & (1u << 12u)) != 0u;
  const bool para_enable = (pa_su_sc_mode_cntl & (1u << 13u)) != 0u;
  const bool front_active = (front_enable || para_enable) && !cull_front;
  const bool back_active = back_enable && !cull_back;
  if (front_active) {
    if (back_active && front_scale == 0.0f && front_offset == 0.0f &&
        (back_scale != 0.0f || back_offset != 0.0f)) {
      key.enable_depth_bias = true;
      key.depth_bias_constant = back_offset;
      key.slope_scale_depth_bias = back_scale * (1.0f / 16.0f);
    } else {
      key.enable_depth_bias = true;
      key.depth_bias_constant = front_offset;
      key.slope_scale_depth_bias = front_scale * (1.0f / 16.0f);
    }
  } else if (back_active) {
    key.enable_depth_bias = true;
    key.depth_bias_constant = back_offset;
    key.slope_scale_depth_bias = back_scale * (1.0f / 16.0f);
  }
  key.enable_depth_clip = !clip_disable;
  return key;
}

// Maps a 6-bit Xenos TextureFormat value to NativeTextureFormat.
constexpr NativeTextureFormat DecodeXenosSurfaceFormat(uint32_t xenos_fmt_6bit) noexcept {
  switch (xenos_fmt_6bit & 0x3Fu) {
    case 2u:   // k_8
    case 8u:   // k_8_A
    case 9u:   // k_8_B
    case 58u:  // k_DXT3A
      return NativeTextureFormat::kR8Unorm;
    case 10u:  // k_8_8
    case 60u:  // k_CTX1
      return NativeTextureFormat::kR8G8Unorm;
    case 3u:   // k_1_5_5_5
    case 4u:   // k_5_6_5
    case 6u:   // k_8_8_8_8
    case 14u:  // k_8_8_8_8_A
    case 15u:  // k_4_4_4_4
    case 50u:  // k_8_8_8_8_AS_16_16_16_16
    case 62u:  // k_8_8_8_8_GAMMA_EDRAM
      return NativeTextureFormat::kR8G8B8A8Unorm;
    case 7u:   // k_2_10_10_10
    case 54u:  // k_2_10_10_10_AS_16_16_16_16
      return NativeTextureFormat::kR10G10B10A2Unorm;
    case 18u:  // k_DXT1
    case 51u:  // k_DXT1_AS_16_16_16_16
      return NativeTextureFormat::kBc1RgbaUnorm;
    case 19u:  // k_DXT2_3
    case 52u:  // k_DXT2_3_AS_16_16_16_16
      return NativeTextureFormat::kBc2RgbaUnorm;
    case 20u:  // k_DXT4_5
    case 53u:  // k_DXT4_5_AS_16_16_16_16
      return NativeTextureFormat::kBc3RgbaUnorm;
    case 22u:  // k_24_8
    case 23u:  // k_24_8_FLOAT
      return NativeTextureFormat::kD24UnormS8Uint;
    case 25u:  // k_16_16
      return NativeTextureFormat::kR16G16Unorm;
    case 26u:  // k_16_16_16_16
      return NativeTextureFormat::kR16G16B16A16Unorm;
    case 27u:  // k_16_EXPAND
    case 30u:  // k_16_FLOAT
      return NativeTextureFormat::kR16Float;
    case 28u:  // k_16_16_EXPAND
    case 31u:  // k_16_16_FLOAT
      return NativeTextureFormat::kR16G16Float;
    case 29u:  // k_16_16_16_16_EXPAND
    case 32u:  // k_16_16_16_16_FLOAT
      return NativeTextureFormat::kR16G16B16A16Float;
    case 36u:  // k_32_FLOAT
      return NativeTextureFormat::kR32Float;
    case 49u:  // k_DXN
      return NativeTextureFormat::kBc5RgUnorm;
    case 59u:  // k_DXT5A
      return NativeTextureFormat::kBc4RUnorm;
    default:
      return NativeTextureFormat::kUnknown;
  }
}

struct GuestVertexElement {
  uint16_t stream = 0;
  uint16_t offset = 0;
  uint32_t type = 0;
  uint8_t method = 0;
  uint8_t usage = 0;
  uint8_t usage_index = 0;
  constexpr bool operator==(const GuestVertexElement&) const noexcept = default;
};

struct GuestVertexDeclKey {
  uint32_t element_count = 0;
  GuestVertexElement elements[32]{};
  uint8_t stream_strides_dwords[16]{};

  uint64_t ComputeHash() const noexcept {
    uint64_t h = 0xCBF29CE484222325ULL;
    auto mix_u8 = [&h](uint8_t b) noexcept {
      h ^= static_cast<uint64_t>(b);
      h *= 0x100000001B3ULL;
    };
    auto mix_u16 = [&mix_u8](uint16_t v) noexcept {
      mix_u8(static_cast<uint8_t>(v & 0xFFu));
      mix_u8(static_cast<uint8_t>((v >> 8u) & 0xFFu));
    };
    auto mix_u32 = [&mix_u8](uint32_t v) noexcept {
      for (uint32_t i = 0u; i < 4u; ++i) {
        mix_u8(static_cast<uint8_t>((v >> (i * 8u)) & 0xFFu));
      }
    };
    const uint32_t count = element_count <= 32u ? element_count : 32u;
    mix_u32(count);
    for (uint32_t i = 0u; i < count; ++i) {
      const GuestVertexElement& e = elements[i];
      mix_u16(e.stream);
      mix_u16(e.offset);
      mix_u32(e.type);
      mix_u8(e.method);
      mix_u8(e.usage);
      mix_u8(e.usage_index);
    }
    for (uint32_t s = 0u; s < 16u; ++s) {
      mix_u8(stream_strides_dwords[s]);
    }
    return h;
  }

  constexpr bool operator==(const GuestVertexDeclKey&) const noexcept = default;
};

enum class NativePrimTopology : uint8_t {
  kTriangleList = 0,
  kLineList = 1,
  kPointList = 2,
};

namespace detail {

inline bool PrimTypeToTopology(uint32_t prim_type, NativePrimTopology* out_topology) noexcept {
  switch (prim_type) {
    case kPrimTriangleList:
    case kPrimTriangleStrip:
    case kPrimTriangleFan:
    case kPrimQuadList:
    case kPrimQuadStrip:
      *out_topology = NativePrimTopology::kTriangleList;
      return true;
    case kPrimLineList:
    case kPrimLineStrip:
    case kPrimLineLoop:
      *out_topology = NativePrimTopology::kLineList;
      return true;
    case kPrimPointList:
      *out_topology = NativePrimTopology::kPointList;
      return true;
    default:
      return false;
  }
}

inline uint16_t ReadBeU16(const uint8_t* p) noexcept {
  return static_cast<uint16_t>((static_cast<uint32_t>(p[0]) << 8u) | static_cast<uint32_t>(p[1]));
}

inline void WriteBeF32(uint8_t* p, float f) noexcept {
  const uint32_t u = std::bit_cast<uint32_t>(f);
  p[0] = static_cast<uint8_t>((u >> 24u) & 0xFFu);
  p[1] = static_cast<uint8_t>((u >> 16u) & 0xFFu);
  p[2] = static_cast<uint8_t>((u >> 8u) & 0xFFu);
  p[3] = static_cast<uint8_t>(u & 0xFFu);
}

inline void EmitTriIfNonDegenerate(std::vector<uint32_t>& out,
                                   uint32_t a,
                                   uint32_t b,
                                   uint32_t c) {
  if (a != b && b != c && a != c) {
    out.push_back(a);
    out.push_back(b);
    out.push_back(c);
  }
}

struct PrimListBuilder {
  uint32_t prim_type = 0u;
  uint32_t buf[4]{};
  uint32_t count = 0u;
  uint32_t first = 0u;
  uint32_t prev = 0u;
  std::vector<uint32_t>& out;

  void Reset() noexcept { count = 0u; }

  void Push(uint32_t idx) {
    switch (prim_type) {
      case kPrimTriangleList:
        buf[count++] = idx;
        if (count == 3u) {
          EmitTriIfNonDegenerate(out, buf[0], buf[1], buf[2]);
          count = 0u;
        }
        break;
      case kPrimTriangleStrip:
        if (count < 2u) {
          buf[count++] = idx;
          break;
        }
        // Swap (v1, v2) on odd triangles to keep consistent winding and preserve provoking v0.
        if (((count - 2u) & 1u) == 0u) {
          EmitTriIfNonDegenerate(out, buf[0], buf[1], idx);
        } else {
          EmitTriIfNonDegenerate(out, buf[0], idx, buf[1]);
        }
        buf[0] = buf[1];
        buf[1] = idx;
        ++count;
        break;
      case kPrimTriangleFan:
        if (count == 0u) {
          first = idx;
          count = 1u;
        } else if (count == 1u) {
          prev = idx;
          count = 2u;
        } else {
          EmitTriIfNonDegenerate(out, first, prev, idx);
          prev = idx;
          ++count;
        }
        break;
      case kPrimQuadList:
        buf[count++] = idx;
        if (count == 4u) {
          EmitTriIfNonDegenerate(out, buf[0], buf[1], buf[2]);
          EmitTriIfNonDegenerate(out, buf[0], buf[2], buf[3]);
          count = 0u;
        }
        break;
      case kPrimQuadStrip:
        buf[count++] = idx;
        if (count == 4u) {
          EmitTriIfNonDegenerate(out, buf[0], buf[1], buf[2]);
          EmitTriIfNonDegenerate(out, buf[1], buf[3], buf[2]);
          buf[0] = buf[2];
          buf[1] = buf[3];
          count = 2u;
        }
        break;
      case kPrimLineList:
        buf[count++] = idx;
        if (count == 2u) {
          out.push_back(buf[0]);
          out.push_back(buf[1]);
          count = 0u;
        }
        break;
      case kPrimLineStrip:
        if (count == 0u) {
          prev = idx;
          count = 1u;
        } else {
          out.push_back(prev);
          out.push_back(idx);
          prev = idx;
          ++count;
        }
        break;
      case kPrimLineLoop:
        if (count == 0u) {
          first = idx;
          prev = idx;
          count = 1u;
        } else {
          out.push_back(prev);
          out.push_back(idx);
          prev = idx;
          ++count;
        }
        break;
      case kPrimPointList:
        out.push_back(idx);
        break;
      default:
        break;
    }
  }

  void Cut() {
    if (prim_type == kPrimLineLoop && count >= 2u) {
      out.push_back(prev);
      out.push_back(first);
    }
    count = 0u;
  }

  void Finish() {
    if (prim_type == kPrimLineLoop && count >= 2u) {
      out.push_back(prev);
      out.push_back(first);
    }
    count = 0u;
  }
};

inline uint32_t FloatComponentCountForXenosVertexFormat(uint32_t fmt) noexcept {
  switch (fmt) {
    case 36u:  // k_32_FLOAT
      return 1u;
    case 37u:  // k_32_32_FLOAT
      return 2u;
    case 57u:  // k_32_32_32_FLOAT
      return 3u;
    case 38u:  // k_32_32_32_32_FLOAT
      return 4u;
    default:
      return 0u;
  }
}

inline void InferBeFloatOffset(const uint8_t* v0,
                               const uint8_t* v1,
                               const uint8_t* v2,
                               uint8_t* v3,
                               size_t byte_off) noexcept {
  const float f0 = ReadBeF32(v0 + byte_off);
  const float f1 = ReadBeF32(v1 + byte_off);
  const float f2 = ReadBeF32(v2 + byte_off);
  if (std::isfinite(f0) && std::isfinite(f1) && std::isfinite(f2)) {
    WriteBeF32(v3 + byte_off, f1 + f2 - f0);
  } else {
    std::memcpy(v3 + byte_off, v0 + byte_off, 4u);
  }
}

}  // namespace detail

// Expands big-endian 16-bit or 32-bit guest indices to native TRIANGLELIST / LINELIST / POINTLIST
// indices, handling primitive restart cuts, alternating strip winding, and degenerate culling.
// Leaves out_topology and out_indices untouched when returning false.
inline bool ExpandGuestIndicesToNativeList(uint32_t prim_type,
                                           bool is_32bit,
                                           bool reset_enabled,
                                           uint32_t reset_index,
                                           uint32_t start_index,
                                           uint32_t index_count,
                                           const uint8_t* guest_be_bytes,
                                           size_t guest_byte_len,
                                           NativePrimTopology* out_topology,
                                           std::vector<uint32_t>& out_indices) {
  if (guest_be_bytes == nullptr || out_topology == nullptr || index_count == 0u) {
    return false;
  }
  NativePrimTopology topo = NativePrimTopology::kTriangleList;
  if (!detail::PrimTypeToTopology(prim_type, &topo)) {
    return false;
  }
  const size_t idx_bytes = is_32bit ? 4u : 2u;
  const uint64_t end_index =
      static_cast<uint64_t>(start_index) + static_cast<uint64_t>(index_count);
  if (end_index > guest_byte_len / idx_bytes) {
    return false;
  }

  const uint32_t effective_reset = is_32bit ? reset_index : (reset_index & 0xFFFFu);
  std::vector<uint32_t> result;
  result.reserve(static_cast<size_t>(index_count) * 2u);
  detail::PrimListBuilder builder{prim_type, {}, 0u, 0u, 0u, result};
  for (uint32_t i = 0u; i < index_count; ++i) {
    const size_t off = (static_cast<size_t>(start_index) + i) * idx_bytes;
    const uint32_t idx =
        is_32bit ? detail::ReadBeU32(guest_be_bytes + off)
                 : static_cast<uint32_t>(detail::ReadBeU16(guest_be_bytes + off));
    if (reset_enabled && idx == effective_reset) {
      builder.Cut();
      continue;
    }
    builder.Push(idx);
  }
  builder.Finish();
  *out_topology = topo;
  out_indices = std::move(result);
  return true;
}

// Generates sequential native list indices for auto-indexed draws.
inline bool BuildAutoIndexList(uint32_t prim_type,
                               uint32_t vertex_count,
                               NativePrimTopology* out_topology,
                               std::vector<uint32_t>& out_indices) {
  if (out_topology == nullptr || vertex_count == 0u) {
    return false;
  }
  NativePrimTopology topo = NativePrimTopology::kTriangleList;
  if (!detail::PrimTypeToTopology(prim_type, &topo)) {
    return false;
  }
  std::vector<uint32_t> result;
  result.reserve(static_cast<size_t>(vertex_count) * 2u);
  detail::PrimListBuilder builder{prim_type, {}, 0u, 0u, 0u, result};
  for (uint32_t i = 0u; i < vertex_count; ++i) {
    builder.Push(i);
  }
  builder.Finish();
  *out_topology = topo;
  out_indices = std::move(result);
  return true;
}

// Expands raw big-endian RECTLIST vertices (3 per rectangle) into 4 BE vertices per rect with
// inferred 4th vertex (v3 = v1 + v2 - v0 on float components) and 6 TRIANGLELIST indices
// {0, 1, 2, 1, 3, 2} per rect. Leaves output vectors untouched when returning false.
inline bool ExpandRectListRawVertices(uint32_t vertex_count,
                                      uint32_t stride_bytes,
                                      const GuestVertexDeclKey* decl,
                                      const uint8_t* guest_be_bytes,
                                      size_t guest_byte_len,
                                      std::vector<uint8_t>& out_be_vertices,
                                      std::vector<uint32_t>& out_indices) {
  if (guest_be_bytes == nullptr || stride_bytes == 0u || (stride_bytes % 4u) != 0u) {
    return false;
  }
  const uint32_t rect_count = vertex_count / 3u;
  if (rect_count == 0u) {
    return false;
  }
  const size_t stride_sz = static_cast<size_t>(stride_bytes);
  if (static_cast<uint64_t>(rect_count) * 3u > guest_byte_len / stride_sz) {
    return false;
  }

  std::vector<uint8_t> verts;
  verts.resize(static_cast<size_t>(rect_count) * 4u * stride_sz);
  std::vector<uint32_t> indices;
  indices.reserve(static_cast<size_t>(rect_count) * 6u);

  for (uint32_t r = 0u; r < rect_count; ++r) {
    const uint8_t* src = guest_be_bytes + static_cast<size_t>(r) * 3u * stride_sz;
    const uint8_t* v0 = src;
    const uint8_t* v1 = src + stride_sz;
    const uint8_t* v2 = src + 2u * stride_sz;

    uint8_t* dst = verts.data() + static_cast<size_t>(r) * 4u * stride_sz;
    std::memcpy(dst, src, 3u * stride_sz);
    uint8_t* v3 = dst + 3u * stride_sz;
    std::memcpy(v3, v0, stride_sz);

    if (decl == nullptr) {
      for (size_t off = 0u; off + 4u <= stride_sz; off += 4u) {
        detail::InferBeFloatOffset(v0, v1, v2, v3, off);
      }
    } else {
      const uint32_t elem_count = decl->element_count <= 32u ? decl->element_count : 32u;
      for (uint32_t e_idx = 0u; e_idx < elem_count; ++e_idx) {
        const GuestVertexElement& e = decl->elements[e_idx];
        if (e.stream != 0u) {
          continue;
        }
        const uint32_t comps = detail::FloatComponentCountForXenosVertexFormat(e.type & 0x3Fu);
        for (uint32_t c = 0u; c < comps; ++c) {
          const size_t off = static_cast<size_t>(e.offset) + static_cast<size_t>(c) * 4u;
          if (off + 4u <= stride_sz) {
            detail::InferBeFloatOffset(v0, v1, v2, v3, off);
          }
        }
      }
    }

    const uint32_t base = r * 4u;
    indices.push_back(base + 0u);
    indices.push_back(base + 1u);
    indices.push_back(base + 2u);
    indices.push_back(base + 1u);
    indices.push_back(base + 3u);
    indices.push_back(base + 2u);
  }

  out_be_vertices = std::move(verts);
  out_indices = std::move(indices);
  return true;
}

struct BufferUploadCmd {
  uint64_t key = 0;
  uint32_t phys_addr = 0;
  bool is_index = false;
  std::vector<uint8_t> data;
};

// Derives a distinct non-zero buffer cache key for versioned or per-draw overflow fallback
// uploads from a stable base_key and monotonic version counter (version 0 returns base_key).
constexpr uint64_t ApplyBufVersion(uint64_t base_key, uint64_t version) noexcept {
  if (version == 0u) {
    return base_key;
  }
  uint64_t h = base_key ^ (version * 0x9E3779B97F4A7C15ULL);
  h = (h ^ (h >> 30u)) * 0xBF58476D1CE4E5B9ULL;
  h = (h ^ (h >> 27u)) * 0x94D049BB133111EBULL;
  h = h ^ (h >> 31u);
  if (h == 0u || h == base_key) {
    h ^= 0x517CC1B727220A95ULL;
  }
  return h != 0u ? h : 1u;
}

// Merges incoming buffer uploads into pending, replacing matching keys with newer payloads while
// preserving untouched earlier keys and insertion order (mirrors CoalesceTextureUploads).
inline void CoalesceBufferUploads(std::vector<BufferUploadCmd>& pending,
                                  std::vector<BufferUploadCmd>&& incoming) {
  if (incoming.empty()) {
    return;
  }
  if (pending.size() + incoming.size() > 16u) {
    struct BufMapKey {
      uint64_t key = 0u;
      bool is_index = false;
      bool operator==(const BufMapKey&) const noexcept = default;
    };
    struct BufMapKeyHash {
      size_t operator()(const BufMapKey& k) const noexcept {
        return static_cast<size_t>(k.key ^ (k.is_index ? 0x9E3779B97F4A7C15ULL : 0ULL));
      }
    };
    std::unordered_map<BufMapKey, size_t, BufMapKeyHash> index;
    index.reserve(pending.size() + incoming.size());
    for (size_t i = 0u; i < pending.size(); ++i) {
      index.emplace(BufMapKey{pending[i].key, pending[i].is_index}, i);
    }
    for (BufferUploadCmd& cmd : incoming) {
      auto [it, inserted] = index.emplace(BufMapKey{cmd.key, cmd.is_index}, pending.size());
      if (inserted) {
        pending.push_back(std::move(cmd));
      } else {
        pending[it->second] = std::move(cmd);
      }
    }
    incoming.clear();
    return;
  }
  for (BufferUploadCmd& cmd : incoming) {
    bool updated = false;
    for (BufferUploadCmd& existing : pending) {
      if (existing.key == cmd.key && existing.is_index == cmd.is_index) {
        existing = std::move(cmd);
        updated = true;
        break;
      }
    }
    if (!updated) {
      pending.push_back(std::move(cmd));
    }
  }
  incoming.clear();
}

// Handle returned by NativeBufferArena::Allocate representing a sub-allocated slice of a GPU slab.
struct BufferArenaAlloc {
  static constexpr uint32_t kInvalidSlab = 0xFFFFFFFFu;
  uint32_t slab_index = kInvalidSlab;
  uint32_t offset = 0u;
  uint32_t size = 0u;

  constexpr bool IsValid() const noexcept {
    return slab_index != kInvalidSlab && size > 0u;
  }
};

// Pure free-list slab sub-allocator for static GPU vertex/index buffers (POSIX-testable, lock-free
// / single-owner on the UI thread; zero SDL/SDK/Windows dependencies).
class NativeBufferArena {
 public:
  explicit NativeBufferArena(uint32_t slab_size,
                             uint32_t align = 4u,
                             uint32_t max_suballoc_size = 0u) noexcept
      : slab_size_(slab_size),
        align_(align == 0u ? 1u : align),
        max_suballoc_size_(max_suballoc_size == 0u ? (slab_size / 2u)
                                                   : std::min(max_suballoc_size, slab_size)) {}

  BufferArenaAlloc Allocate(uint32_t byte_size) {
    if (byte_size == 0u || slab_size_ == 0u || max_suballoc_size_ == 0u) {
      return {};
    }
    if (byte_size > std::numeric_limits<uint32_t>::max() - (align_ - 1u)) {
      return {};
    }
    const uint32_t aligned_size =
        ((align_ & (align_ - 1u)) == 0u)
            ? ((byte_size + (align_ - 1u)) & ~(align_ - 1u))
            : (((byte_size + align_ - 1u) / align_) * align_);
    if (aligned_size == 0u || aligned_size > max_suballoc_size_ || aligned_size > slab_size_) {
      return {};
    }

    for (size_t s = 0u; s < slabs_.size(); ++s) {
      Slab& slab = slabs_[s];
      if (slab_size_ - slab.allocated_bytes < aligned_size) {
        continue;
      }
      for (auto it = slab.free_blocks.begin(); it != slab.free_blocks.end(); ++it) {
        if (it->size >= aligned_size) {
          const uint32_t off = it->offset;
          if (it->size > aligned_size) {
            it->offset += aligned_size;
            it->size -= aligned_size;
          } else {
            slab.free_blocks.erase(it);
          }
          slab.allocated_bytes += aligned_size;
          return BufferArenaAlloc{static_cast<uint32_t>(s), off, aligned_size};
        }
      }
    }

    if (slabs_.size() >= static_cast<size_t>(BufferArenaAlloc::kInvalidSlab)) {
      return {};
    }
    const uint32_t new_idx = static_cast<uint32_t>(slabs_.size());
    Slab new_slab{};
    new_slab.allocated_bytes = aligned_size;
    if (slab_size_ > aligned_size) {
      new_slab.free_blocks.push_back(FreeBlock{aligned_size, slab_size_ - aligned_size});
    }
    slabs_.push_back(std::move(new_slab));
    return BufferArenaAlloc{new_idx, 0u, aligned_size};
  }

  void Free(const BufferArenaAlloc& alloc) {
    if (!alloc.IsValid() || alloc.slab_index >= slabs_.size()) {
      return;
    }
    if (alloc.offset > slab_size_ || alloc.size > slab_size_ - alloc.offset) {
      return;
    }
    Slab& slab = slabs_[alloc.slab_index];
    auto it = std::lower_bound(
        slab.free_blocks.begin(), slab.free_blocks.end(), alloc.offset,
        [](const FreeBlock& b, uint32_t off) noexcept { return b.offset < off; });

    // Defensive guard against double-free or overlapping free blocks.
    if (it != slab.free_blocks.begin()) {
      const auto prev = it - 1;
      if (prev->offset + prev->size > alloc.offset) {
        return;
      }
    }
    if (it != slab.free_blocks.end()) {
      if (alloc.offset + alloc.size > it->offset) {
        return;
      }
    }

    const bool merge_prev =
        (it != slab.free_blocks.begin()) && ((it - 1)->offset + (it - 1)->size == alloc.offset);
    const bool merge_next =
        (it != slab.free_blocks.end()) && (alloc.offset + alloc.size == it->offset);
    if (merge_prev && merge_next) {
      (it - 1)->size += alloc.size + it->size;
      slab.free_blocks.erase(it);
    } else if (merge_prev) {
      (it - 1)->size += alloc.size;
    } else if (merge_next) {
      it->offset = alloc.offset;
      it->size += alloc.size;
    } else {
      slab.free_blocks.insert(it, FreeBlock{alloc.offset, alloc.size});
    }
    slab.allocated_bytes -= std::min(slab.allocated_bytes, alloc.size);
  }

  uint32_t SlabSize() const noexcept { return slab_size_; }
  uint32_t Alignment() const noexcept { return align_; }
  uint32_t MaxSuballocSize() const noexcept { return max_suballoc_size_; }
  size_t SlabCount() const noexcept { return slabs_.size(); }
  bool IsSlabEmpty(size_t idx) const noexcept {
    return idx < slabs_.size() && slabs_[idx].allocated_bytes == 0u;
  }
  uint32_t SlabAllocatedBytes(size_t idx) const noexcept {
    return idx < slabs_.size() ? slabs_[idx].allocated_bytes : 0u;
  }
  size_t FreeBlockCount(size_t idx) const noexcept {
    return idx < slabs_.size() ? slabs_[idx].free_blocks.size() : 0u;
  }
  void Reset() { slabs_.clear(); }

 private:
  struct FreeBlock {
    uint32_t offset = 0u;
    uint32_t size = 0u;
  };

  struct Slab {
    std::vector<FreeBlock> free_blocks;
    uint32_t allocated_bytes = 0u;
  };

  uint32_t slab_size_ = 0u;
  uint32_t align_ = 4u;
  uint32_t max_suballoc_size_ = 0u;
  std::vector<Slab> slabs_;
};

struct Draw3DVfSlot {
  uint8_t vf_index = 0;
  uint64_t vb_cache_key = 0;
  uint32_t phys_addr = 0;
  uint32_t byte_size = 0;
  uint8_t endian = 0;
  uint32_t inline_offset = 0;
};

// Xenos TextureFetch dword_3: exp_adjust is a 6-bit signed exponent at bits 13..18.
constexpr float DecodeTextureExpAdjustScale(uint32_t fetch_dw3) noexcept {
  const int32_t exp = static_cast<int32_t>(fetch_dw3 << 13u) >> 26;
  if (exp == 0) {
    return 1.0f;
  }
  float scale = 1.0f;
  if (exp > 0) {
    for (int32_t i = 0; i < exp; ++i) {
      scale *= 2.0f;
    }
  } else {
    for (int32_t i = 0; i < -exp; ++i) {
      scale *= 0.5f;
    }
  }
  return scale;
}

// Composes guest TextureFetch swizzle through a format's implicit swizzle (e.g. RRRR, RGGG, RGBB),
// maps pre-swizzle guest sign modes onto the post-swizzle output lanes (forcing sign 0 on constant
// 0/1 lanes), and clears sign_mode==1 on channels already decoded as signed SNORM/float texels.
inline void ResolveGuestTextureSwizzleAndSigns(const uint8_t guest_swizzle[4],
                                               const uint8_t guest_sign_mode[4],
                                               const uint8_t format_swizzle[4],
                                               uint8_t decoded_signed_mask,
                                               bool is_unorm_fallback_int,
                                               uint8_t out_swizzle[4],
                                               uint8_t out_sign_mode[4],
                                               bool& out_is_unorm_signed_int) noexcept {
  bool any_unorm_signed = false;
  for (uint32_t c = 0u; c < 4u; ++c) {
    const uint8_t gs = guest_swizzle[c] >= 6u ? 5u : guest_swizzle[c];
    if (gs >= 4u) {
      out_swizzle[c] = gs;
      out_sign_mode[c] = 0u;
      continue;
    }
    const uint8_t fs = format_swizzle[gs] >= 6u ? 5u : format_swizzle[gs];
    out_swizzle[c] = fs;
    if (fs >= 4u) {
      out_sign_mode[c] = 0u;
      continue;
    }
    uint8_t sgn = guest_sign_mode[gs] & 0x03u;
    if (sgn == 1u && (decoded_signed_mask & (1u << fs)) != 0u) {
      sgn = 0u;
    }
    if (sgn == 1u && is_unorm_fallback_int) {
      any_unorm_signed = true;
    }
    out_sign_mode[c] = sgn;
  }
  out_is_unorm_signed_int = is_unorm_fallback_int && any_unorm_signed;
}

// Computes host-storage format swizzle + decoded-signed mask for resolved RT and depth aliases,
// then composes guest fetch swizzle and sign modes via ResolveGuestTextureSwizzleAndSigns.
inline void ResolveRtAliasSwizzleAndSigns(uint32_t guest_fmt_6bit,
                                          bool is_depth_alias,
                                          bool copy_dest_swap,
                                          const uint8_t guest_swizzle[4],
                                          const uint8_t guest_sign_mode[4],
                                          uint8_t out_swizzle[4],
                                          uint8_t out_sign_mode[4],
                                          bool& out_is_unorm_signed_int) noexcept {
  guest_fmt_6bit &= 0x3Fu;
  uint8_t format_swizzle[4] = {0u, 1u, 2u, 3u};
  uint8_t decoded_signed_mask = 0u;
  bool is_unorm_fallback_int = true;
  if (is_depth_alias || guest_fmt_6bit == 36u || guest_fmt_6bit == 27u || guest_fmt_6bit == 30u) {
    format_swizzle[0] = 0u;
    format_swizzle[1] = 0u;
    format_swizzle[2] = 0u;
    format_swizzle[3] = 0u;
    decoded_signed_mask = 0x0Fu;
    is_unorm_fallback_int = false;
  } else if (guest_fmt_6bit == 28u || guest_fmt_6bit == 31u || guest_fmt_6bit == 37u) {
    format_swizzle[0] = 0u;
    format_swizzle[1] = 1u;
    format_swizzle[2] = 1u;
    format_swizzle[3] = 1u;
    decoded_signed_mask = 0x0Fu;
    is_unorm_fallback_int = false;
  } else if (guest_fmt_6bit == 29u || guest_fmt_6bit == 32u || guest_fmt_6bit == 38u) {
    format_swizzle[0] = copy_dest_swap ? 2u : 0u;
    format_swizzle[1] = 1u;
    format_swizzle[2] = copy_dest_swap ? 0u : 2u;
    format_swizzle[3] = 3u;
    decoded_signed_mask = 0x0Fu;
    is_unorm_fallback_int = false;
  } else if (guest_fmt_6bit == 2u || guest_fmt_6bit == 8u || guest_fmt_6bit == 9u ||
             guest_fmt_6bit == 24u) {
    format_swizzle[0] = 0u;
    format_swizzle[1] = 0u;
    format_swizzle[2] = 0u;
    format_swizzle[3] = 0u;
    decoded_signed_mask = 0u;
    is_unorm_fallback_int = true;
  } else if (guest_fmt_6bit == 10u || guest_fmt_6bit == 25u) {
    format_swizzle[0] = 0u;
    format_swizzle[1] = 1u;
    format_swizzle[2] = 1u;
    format_swizzle[3] = 1u;
    decoded_signed_mask = 0u;
    is_unorm_fallback_int = true;
  } else if (guest_fmt_6bit == 4u) {
    format_swizzle[0] = copy_dest_swap ? 2u : 0u;
    format_swizzle[1] = 1u;
    format_swizzle[2] = copy_dest_swap ? 0u : 2u;
    format_swizzle[3] = copy_dest_swap ? 0u : 2u;
    decoded_signed_mask = 0u;
    is_unorm_fallback_int = true;
  } else {
    format_swizzle[0] = copy_dest_swap ? 2u : 0u;
    format_swizzle[1] = 1u;
    format_swizzle[2] = copy_dest_swap ? 0u : 2u;
    format_swizzle[3] = 3u;
    decoded_signed_mask = 0u;
    is_unorm_fallback_int = true;
  }
  ResolveGuestTextureSwizzleAndSigns(guest_swizzle, guest_sign_mode, format_swizzle,
                                     decoded_signed_mask, is_unorm_fallback_int, out_swizzle,
                                     out_sign_mode, out_is_unorm_signed_int);
}

// Packs Xenos kClampToBorder (clamp == 6) axis bits (bits 0..2) and border_color (bits 3..4)
// for Native3DPsMetaUniforms::tex_swiz[k][2]. Returns 0 when no axis uses kClampToBorder.
constexpr uint32_t PackTexBorderFlags(const NativeSamplerKey& smp, uint8_t border_color) noexcept {
  const uint32_t mask = (smp.clamp_u == 6u ? 1u : 0u) | (smp.clamp_v == 6u ? 2u : 0u) |
                        (smp.clamp_w == 6u ? 4u : 0u);
  return mask == 0u ? 0u : (mask | (static_cast<uint32_t>(border_color & 3u) << 3u));
}

struct Draw3DTexBinding {
  uint64_t tex_key = 0;
  uint32_t rt_alias = 0;
  bool is_depth_alias = false;
  bool is_unorm_signed_int = false;
  NativeSamplerKey sampler_key{};
  uint8_t border_color = 0u;
  uint8_t swizzle[4] = {0u, 1u, 2u, 3u};
  uint8_t sign_mode[4] = {0u, 0u, 0u, 0u};
  uint32_t dims[3] = {1u, 1u, 1u};
  float lod_bias = 0.0f;
  float exp_adjust_scale = 1.0f;
};

struct XenosConstSlotRange {
  uint16_t guest_start = 0u;
  uint16_t count = 0u;
  constexpr bool operator==(const XenosConstSlotRange&) const noexcept = default;
};

// Computes a deterministic non-zero 64-bit hash identifying a sparse compacted constant-range
// layout; returns 0 when `ranges` is empty (uncompacted identity layout).
inline uint64_t HashConstSlotRanges(std::span<const XenosConstSlotRange> ranges) noexcept {
  if (ranges.empty()) {
    return 0u;
  }
  uint64_t h = 0xCBF29CE484222325ULL;
  for (const XenosConstSlotRange& r : ranges) {
    const uint32_t packed =
        (static_cast<uint32_t>(r.guest_start) << 16u) | static_cast<uint32_t>(r.count);
    h ^= static_cast<uint64_t>(packed);
    h *= 0x100000001B3ULL;
  }
  h ^= h >> 33u;
  h *= 0xFF51AFD7ED558CCDULL;
  h ^= h >> 33u;
  return h != 0u ? h : 1u;
}

struct Draw3DCmd {
  uint32_t vs_handle = 0;
  uint32_t ps_handle = 0;
  uint64_t decl_hash = 0;
  GuestVertexDeclKey decl{};
  NativeBlendKey blend_key{};
  NativeDepthStencilKey ds_key{};
  NativeRasterizerKey raster_key{};
  NativePrimTopology topology = NativePrimTopology::kTriangleList;
  uint8_t stencil_ref = 0;
  float blend_factor[4] = {1.0f, 1.0f, 1.0f, 1.0f};
  float alpha_test[4] = {0.0f, 7.0f, 0.0f, 0.0f};  // {enable, func, ref, exp_bias_scale (ldexp(1.0f, exp_bias); 0.0f defaults to 1.0f)}
  float viewport[6] = {0.0f, 0.0f, 1280.0f, 720.0f, 0.0f, 1.0f};
  bool scissor_enabled = false;
  int32_t scissor[4] = {0, 0, 1280, 720};
  uint32_t guest_rt_w = 1280u;
  uint32_t guest_rt_h = 720u;
  uint32_t vte_cntl = 0;
  uint32_t pix_center = 0;
  int32_t indx_offset = 0;
  uint32_t index_count = 0;
  uint32_t vertex_count = 0;
  bool is_indexed = false;
  uint64_t ib_cache_key = 0;
  uint32_t inline_vb_offset = 0;
  uint32_t inline_vb_size = 0;
  uint32_t inline_ib_first = 0;
  uint32_t inline_ib_count = 0;
  Draw3DVfSlot vf_slots[8]{};
  Draw3DTexBinding ps_textures[16]{};
  Draw3DTexBinding vs_textures[4]{};
  uint32_t vs_const_offset = 0;
  uint32_t vs_const_count = 0;
  uint64_t vs_const_layout_hash = 0;
  uint32_t ps_const_offset = 0;
  uint32_t ps_const_count = 0;
  uint64_t ps_const_layout_hash = 0;
  uint32_t vs_bools[4]{};
  uint32_t ps_bools[4]{};
  int32_t vs_ints[16]{};
  int32_t ps_ints[16]{};
  uint8_t param_gen_pos = 0;
  bool has_param_gen = false;
};

struct Native3DFrameData {
  std::vector<float> const_pool;
  std::vector<uint8_t> inline_vb_bytes;
  std::vector<uint32_t> inline_indices;
  std::vector<Draw3DCmd> draws_3d;

  void Clear() {
    const_pool.clear();
    inline_vb_bytes.clear();
    inline_indices.clear();
    draws_3d.clear();
  }
  bool Empty() const noexcept { return draws_3d.empty(); }
};

struct NativeFrameBundle {
  NativeFrameCommands cmds;
  Native3DFrameData d3d;

  void Clear() {
    cmds.Clear();
    d3d.Clear();
  }
  bool Empty() const noexcept { return cmds.Empty() && d3d.Empty(); }
};

// Bounded warm-capacity NativeFrameBundle recycler (mutex-free core; caller synchronizes across
// threads). Eliminates per-frame multi-megabyte heap allocations and OS page faults while capping
// post-burst retained memory.
class NativeFrameBundlePool {
 public:
  static constexpr size_t kMaxPooledBundles = 4u;
  static constexpr size_t kMaxRetainedDraws3D = 4096u;
  static constexpr size_t kMaxRetainedConstFloats = 524288u;
  static constexpr size_t kMaxRetainedInlineVbBytes = 8u * 1024u * 1024u;
  static constexpr size_t kMaxRetainedInlineIndices = 524288u;
  static constexpr size_t kMaxRetainedOrderEntries = 8192u;
  static constexpr size_t kMaxRetained2DVertices = 65536u;

  size_t Size() const noexcept { return pool_.size(); }

  NativeFrameBundle Acquire() {
    if (pool_.empty()) {
      return NativeFrameBundle{};
    }
    NativeFrameBundle out = std::move(pool_.back());
    pool_.pop_back();
    out.Clear();
    return out;
  }

  void Recycle(NativeFrameBundle&& bundle) {
    bundle.Clear();
    if (pool_.size() >= kMaxPooledBundles) {
      return;
    }
    if (bundle.d3d.draws_3d.capacity() > kMaxRetainedDraws3D) {
      std::vector<Draw3DCmd>().swap(bundle.d3d.draws_3d);
    }
    if (bundle.d3d.const_pool.capacity() > kMaxRetainedConstFloats) {
      std::vector<float>().swap(bundle.d3d.const_pool);
    }
    if (bundle.d3d.inline_vb_bytes.capacity() > kMaxRetainedInlineVbBytes) {
      std::vector<uint8_t>().swap(bundle.d3d.inline_vb_bytes);
    }
    if (bundle.d3d.inline_indices.capacity() > kMaxRetainedInlineIndices) {
      std::vector<uint32_t>().swap(bundle.d3d.inline_indices);
    }
    if (bundle.cmds.order.capacity() > kMaxRetainedOrderEntries) {
      std::vector<NativeCmdEntry>().swap(bundle.cmds.order);
    }
    if (bundle.cmds.vertices.capacity() > kMaxRetained2DVertices) {
      std::vector<Native2DVertex>().swap(bundle.cmds.vertices);
    }
    pool_.push_back(std::move(bundle));
  }

  void Clear() { pool_.clear(); }

 private:
  std::vector<NativeFrameBundle> pool_;
};

struct FrameEvictionQueues {
  std::vector<EvictResourceCmd> prior_frame;
  std::vector<EvictResourceCmd> current_frame;
};

// Routes incoming evictions so evictions with run_before_copy == true or from overwritten frames
// run before the next frame's copy pass (prior_frame), while post-render evictions for the latest
// pending frame wait until after its render passes close (current_frame).
inline void EnqueueFrameEvictions(FrameEvictionQueues& queues,
                                  bool has_existing_frame,
                                  bool incoming_is_discard,
                                  std::vector<EvictResourceCmd>&& incoming) {
  if (incoming_is_discard) {
    if (has_existing_frame) {
      AppendEvictions(queues.current_frame, std::move(incoming));
    } else {
      AppendEvictions(queues.prior_frame, std::move(incoming));
    }
    return;
  }
  if (has_existing_frame) {
    AppendEvictions(queues.prior_frame, std::move(queues.current_frame));
  }
  for (const EvictResourceCmd& ev : incoming) {
    if (ev.run_before_copy) {
      queues.prior_frame.push_back(ev);
    } else {
      queues.current_frame.push_back(ev);
    }
  }
  incoming.clear();
}

struct LruEvictCandidate {
  uint64_t key = 0u;
  uint64_t last_used_frame = 0u;
  uint64_t bytes = 0u;
};

// Selects keys to evict oldest last_used_frame first until remaining bytes <= target_bytes.
// Never selects entries with last_used_frame >= current_frame.
inline std::vector<uint64_t> SelectLruEvictions(std::vector<LruEvictCandidate> candidates,
                                                uint64_t current_frame,
                                                uint64_t total_bytes,
                                                uint64_t target_bytes) {
  std::vector<uint64_t> evicted;
  if (total_bytes <= target_bytes || candidates.empty()) {
    return evicted;
  }
  candidates.erase(
      std::remove_if(candidates.begin(), candidates.end(),
                     [current_frame](const LruEvictCandidate& c) noexcept {
                       return c.last_used_frame >= current_frame;
                     }),
      candidates.end());
  std::sort(candidates.begin(), candidates.end(),
            [](const LruEvictCandidate& a, const LruEvictCandidate& b) noexcept {
              if (a.last_used_frame != b.last_used_frame) {
                return a.last_used_frame < b.last_used_frame;
              }
              return a.key < b.key;
            });
  uint64_t remaining = total_bytes;
  for (const LruEvictCandidate& c : candidates) {
    if (remaining <= target_bytes) {
      break;
    }
    evicted.push_back(c.key);
    remaining -= std::min(remaining, c.bytes);
  }
  return evicted;
}

// Mutex-free core state for backend->capture eviction feedback (guarded externally by a mutex
// and a release/acquire generation atomic in Doa4NativeBackend).
struct BackendEvictionFeedback {
  uint64_t generation = 0u;
  std::vector<uint64_t> tex_keys;
  std::vector<uint64_t> vb_keys;
  std::vector<uint64_t> ib_keys;

  void RecordTexture(uint64_t key) {
    tex_keys.push_back(key);
    ++generation;
  }

  void RecordVertexBuffer(uint64_t key) {
    vb_keys.push_back(key);
    ++generation;
  }

  void RecordIndexBuffer(uint64_t key) {
    ib_keys.push_back(key);
    ++generation;
  }

  void RecordBatch(const std::vector<uint64_t>& evicted_tex,
                   const std::vector<uint64_t>& evicted_vb,
                   const std::vector<uint64_t>& evicted_ib) {
    if (evicted_tex.empty() && evicted_vb.empty() && evicted_ib.empty()) {
      return;
    }
    tex_keys.insert(tex_keys.end(), evicted_tex.begin(), evicted_tex.end());
    vb_keys.insert(vb_keys.end(), evicted_vb.begin(), evicted_vb.end());
    ib_keys.insert(ib_keys.end(), evicted_ib.begin(), evicted_ib.end());
    ++generation;
  }

  bool Drain(uint64_t& io_last_gen,
             std::vector<uint64_t>& out_tex_keys,
             std::vector<uint64_t>& out_vb_keys,
             std::vector<uint64_t>& out_ib_keys) {
    out_tex_keys.clear();
    out_vb_keys.clear();
    out_ib_keys.clear();
    if (generation == io_last_gen) {
      return false;
    }
    out_tex_keys.swap(tex_keys);
    out_vb_keys.swap(vb_keys);
    out_ib_keys.swap(ib_keys);
    io_last_gen = generation;
    return !out_tex_keys.empty() || !out_vb_keys.empty() || !out_ib_keys.empty();
  }

  void Clear() noexcept {
    tex_keys.clear();
    vb_keys.clear();
    ib_keys.clear();
    generation = 0u;
  }
};

// Lock-free 4 KiB physical page dirty tracker covering the 512 MiB Xbox 360 physical RAM window.
// Safe to call RecordWriteAndCheckOverlap from IPhysicalWriteListener under the SDK write-watch
// lock without acquiring any capture/driver mutex (eliminates AB-BA lock inversion).
class PhysicalDirtyPageTracker {
 public:
  static constexpr uint32_t kPhysicalPageSize = 4096u;
  static constexpr uint32_t kPhysicalPageShift = 12u;
  static constexpr uint32_t kPhysicalMemorySize = 0x20000000u;
  static constexpr uint32_t kPhysicalPageCount = kPhysicalMemorySize >> kPhysicalPageShift;
  static constexpr uint32_t kPhysicalBitmapWords = kPhysicalPageCount >> 6u;
  static constexpr uint32_t kSoftWatchFrames = 8u;

  void Reset() noexcept {
    for (uint32_t i = 0u; i < kPhysicalBitmapWords; ++i) {
      watched_pages_[i].store(0u, std::memory_order_relaxed);
      dirty_pages_[i].store(0u, std::memory_order_relaxed);
      soft_pages_[0][i].store(0u, std::memory_order_relaxed);
      soft_pages_[1][i].store(0u, std::memory_order_relaxed);
      soft_dirty_pages_[i].store(0u, std::memory_order_relaxed);
    }
    dirty_gen_.store(0u, std::memory_order_release);
    soft_dirty_gen_.store(0u, std::memory_order_release);
    soft_watch_frames_ = 0u;
  }

  // Marks all 4 KiB pages covering [phys_addr, phys_addr + length) as watched.
  // Returns true iff at least one page transitioned from 0 -> 1 (caller must arm OS write watch).
  bool MarkWatchedRange(uint32_t phys_addr, uint32_t length) noexcept {
    uint32_t first_page = 0u;
    uint32_t last_page = 0u;
    if (!ComputePageBounds(phys_addr, length, first_page, last_page)) {
      return false;
    }
    const uint32_t first_word = first_page >> 6u;
    const uint32_t last_word = last_page >> 6u;
    bool newly_watched = false;
    for (uint32_t w = first_word; w <= last_word; ++w) {
      const uint64_t mask = WordMask(w, first_word, last_word, first_page, last_page);
      const uint64_t prev = watched_pages_[w].fetch_or(mask, std::memory_order_acq_rel);
      if ((prev & mask) != mask) {
        newly_watched = true;
      }
    }
    return newly_watched;
  }

  // Records pages returned as soft-watched by IPhysicalWriteWatch::WatchPhysicalWritesSoft.
  // Masks against watched_pages_ so a page unwatched concurrently cannot be resurrected in
  // soft_pages_, while pages already tracked in soft_pages_[0] | soft_pages_[1] keep their
  // existing age so repeated frame-end refreshes do not postpone promotion to hard watches.
  void NoteSoftWatchedRange(uint32_t phys_addr, uint32_t length) noexcept {
    uint32_t first_page = 0u;
    uint32_t last_page = 0u;
    if (!ComputePageBounds(phys_addr, length, first_page, last_page)) {
      return;
    }
    const uint32_t first_word = first_page >> 6u;
    const uint32_t last_word = last_page >> 6u;
    for (uint32_t w = first_word; w <= last_word; ++w) {
      const uint64_t mask = WordMask(w, first_word, last_word, first_page, last_page);
      const uint64_t watched = watched_pages_[w].load(std::memory_order_acquire);
      const uint64_t existing = soft_pages_[0][w].load(std::memory_order_acquire) |
                                soft_pages_[1][w].load(std::memory_order_acquire);
      const uint64_t add = (mask & watched) & ~existing;
      if (add != 0u) {
        soft_pages_[0][w].fetch_or(add, std::memory_order_acq_rel);
      }
    }
  }

  // Clears soft-watch tracking bits for [phys_addr, phys_addr + length) when arming an explicit
  // hard watch so EndSoftWatchFrame never treats a newly hard-watched page as soft-watched.
  // Any previously soft-watched pages upgraded to hard are also recorded into soft_dirty_pages_
  // so a same-frame soft->hard upgrade on a shared 4 KiB page flushes cleanly.
  void ForgetSoftWatchedRange(uint32_t phys_addr, uint32_t length) noexcept {
    uint32_t first_page = 0u;
    uint32_t last_page = 0u;
    if (!ComputePageBounds(phys_addr, length, first_page, last_page)) {
      return;
    }
    const uint32_t first_word = first_page >> 6u;
    const uint32_t last_word = last_page >> 6u;
    bool any_soft_cleared = false;
    for (uint32_t w = first_word; w <= last_word; ++w) {
      const uint64_t mask = WordMask(w, first_word, last_word, first_page, last_page);
      const uint64_t prev_s0 = soft_pages_[0][w].fetch_and(~mask, std::memory_order_acq_rel);
      const uint64_t prev_s1 = soft_pages_[1][w].fetch_and(~mask, std::memory_order_acq_rel);
      const uint64_t cleared = (prev_s0 | prev_s1) & mask;
      if (cleared != 0u) {
        soft_dirty_pages_[w].fetch_or(cleared, std::memory_order_acq_rel);
        any_soft_cleared = true;
      }
    }
    if (any_soft_cleared) {
      soft_dirty_gen_.fetch_add(1u, std::memory_order_release);
    }
  }

  // Returns true if any 4 KiB page covering [phys_addr, phys_addr + length) is currently tracked
  // in soft_pages_[0] | soft_pages_[1].
  bool HasSoftWatchedRange(uint32_t phys_addr, uint32_t length) const noexcept {
    uint32_t first_page = 0u;
    uint32_t last_page = 0u;
    if (!ComputePageBounds(phys_addr, length, first_page, last_page)) {
      return false;
    }
    const uint32_t first_word = first_page >> 6u;
    const uint32_t last_word = last_page >> 6u;
    for (uint32_t w = first_word; w <= last_word; ++w) {
      const uint64_t mask = WordMask(w, first_word, last_word, first_page, last_page);
      const uint64_t soft = soft_pages_[0][w].load(std::memory_order_acquire) |
                            soft_pages_[1][w].load(std::memory_order_acquire);
      if ((soft & mask) != 0u) {
        return true;
      }
    }
    return false;
  }

  // Atomically clears watched and soft-watch bits across the write range (widened to enclosing
  // 64 KiB / 16-page blocks when !exact), records any previously watched or soft-watched pages
  // into dirty_pages_, and outputs the aligned physical range for the SDK write watch to unprotect.
  bool RecordWriteAndUnwatch(uint32_t phys_addr,
                             uint32_t length,
                             bool exact,
                             uint32_t& out_unwatch_addr,
                             uint32_t& out_unwatch_len) noexcept {
    uint32_t first_page = 0u;
    uint32_t last_page = 0u;
    if (!ComputePageBounds(phys_addr, length, first_page, last_page)) {
      out_unwatch_addr = 0u;
      out_unwatch_len = 0xFFFFFFFFu;
      return false;
    }
    if (!exact) {
      first_page = first_page & ~15u;
      last_page = std::min<uint32_t>(last_page | 15u, kPhysicalPageCount - 1u);
    }
    const uint32_t first_word = first_page >> 6u;
    const uint32_t last_word = last_page >> 6u;
    bool overlapped = false;
    for (uint32_t w = first_word; w <= last_word; ++w) {
      const uint64_t mask = WordMask(w, first_word, last_word, first_page, last_page);
      const uint64_t prev_watched = watched_pages_[w].fetch_and(~mask, std::memory_order_acq_rel);
      const uint64_t prev_s0 = soft_pages_[0][w].fetch_and(~mask, std::memory_order_acq_rel);
      const uint64_t prev_s1 = soft_pages_[1][w].fetch_and(~mask, std::memory_order_acq_rel);
      const uint64_t hit = (prev_watched | prev_s0 | prev_s1) & mask;
      if (hit != 0u) {
        dirty_pages_[w].fetch_or(hit, std::memory_order_acq_rel);
        overlapped = true;
      }
    }
    if (overlapped) {
      dirty_gen_.fetch_add(1u, std::memory_order_release);
    }
    out_unwatch_addr = first_page << kPhysicalPageShift;
    out_unwatch_len = (last_page - first_page + 1u) << kPhysicalPageShift;
    return overlapped;
  }

  // Flushes currently soft-watched pages for next-frame defensive refresh via soft_dirty_pages_,
  // and when advance_age is true advances the soft-watch frame counter so every kSoftWatchFrames
  // ages soft_pages_[0] -> [1] while promoting still-watched aged pages to hard watches in
  // out_promote_to_hard_ranges as coalesced ascending (phys_addr, byte_len) pairs.
  void EndSoftWatchFrame(std::vector<std::pair<uint32_t, uint32_t>>& out_promote_to_hard_ranges,
                         bool advance_age = true) {
    out_promote_to_hard_ranges.clear();
    const bool age = advance_age && ((++soft_watch_frames_ % kSoftWatchFrames) == 0u);
    bool any_soft_dirty = false;
    for (uint32_t w = 0u; w < kPhysicalBitmapWords; ++w) {
      const uint64_t s0 = soft_pages_[0][w].load(std::memory_order_relaxed);
      const uint64_t s1 = soft_pages_[1][w].load(std::memory_order_relaxed);
      if ((s0 | s1) == 0u) {
        continue;
      }
      if (age) {
        const uint64_t old = soft_pages_[1][w].exchange(0u, std::memory_order_acq_rel);
        const uint64_t cur = soft_pages_[0][w].exchange(0u, std::memory_order_acq_rel);
        if (cur != 0u) {
          soft_pages_[1][w].fetch_or(cur, std::memory_order_acq_rel);
        }
        const uint64_t watched = watched_pages_[w].load(std::memory_order_acquire);
        const uint64_t promote = old & watched;
        if (promote != 0u) {
          const uint32_t base_page = w << 6u;
          uint64_t bits = promote;
          while (bits != 0u) {
            const uint32_t tz = static_cast<uint32_t>(std::countr_zero(bits));
            const uint32_t page_addr = (base_page + tz) << kPhysicalPageShift;
            bits &= (bits - 1u);
            if (!out_promote_to_hard_ranges.empty() &&
                out_promote_to_hard_ranges.back().first +
                        out_promote_to_hard_ranges.back().second ==
                    page_addr) {
              out_promote_to_hard_ranges.back().second += kPhysicalPageSize;
            } else {
              out_promote_to_hard_ranges.emplace_back(page_addr, kPhysicalPageSize);
            }
          }
          watched_pages_[w].fetch_or(promote, std::memory_order_acq_rel);
          soft_dirty_pages_[w].fetch_or(promote, std::memory_order_acq_rel);
          any_soft_dirty = true;
        }
        const uint64_t still_soft = (cur & ~old) & watched;
        if (still_soft != 0u) {
          watched_pages_[w].fetch_and(~still_soft, std::memory_order_acq_rel);
          soft_dirty_pages_[w].fetch_or(still_soft, std::memory_order_acq_rel);
          any_soft_dirty = true;
        }
      } else {
        const uint64_t soft = s0 | s1;
        const uint64_t watched = watched_pages_[w].load(std::memory_order_acquire);
        const uint64_t still_soft = soft & watched;
        if (still_soft != 0u) {
          watched_pages_[w].fetch_and(~still_soft, std::memory_order_acq_rel);
          soft_dirty_pages_[w].fetch_or(still_soft, std::memory_order_acq_rel);
          any_soft_dirty = true;
        }
      }
    }
    if (any_soft_dirty) {
      soft_dirty_gen_.fetch_add(1u, std::memory_order_release);
    }
  }

  bool RecordWriteAndCheckOverlap(uint32_t phys_addr, uint32_t length) noexcept {
    uint32_t dummy_addr = 0u;
    uint32_t dummy_len = 0u;
    return RecordWriteAndUnwatch(phys_addr, length, true, dummy_addr, dummy_len);
  }

  uint64_t DirtyGen() const noexcept { return dirty_gen_.load(std::memory_order_acquire); }

  bool DrainDirtyPages(uint64_t& io_last_gen,
                       std::vector<std::pair<uint32_t, uint32_t>>& out_ranges) {
    return DrainBitmapPages(dirty_pages_, dirty_gen_, io_last_gen, out_ranges);
  }

  uint64_t SoftDirtyGen() const noexcept {
    return soft_dirty_gen_.load(std::memory_order_acquire);
  }

  bool DrainSoftDirtyPages(uint64_t& io_last_gen,
                           std::vector<std::pair<uint32_t, uint32_t>>& out_ranges) {
    return DrainBitmapPages(soft_dirty_pages_, soft_dirty_gen_, io_last_gen, out_ranges);
  }

  static bool RangesOverlapAny(
      uint32_t start,
      uint32_t end,
      const std::vector<std::pair<uint32_t, uint32_t>>& sorted_ranges) noexcept {
    if (start >= end || sorted_ranges.empty()) {
      return false;
    }
    size_t lo = 0u;
    size_t hi = sorted_ranges.size();
    while (lo < hi) {
      const size_t mid = lo + (hi - lo) / 2u;
      if (sorted_ranges[mid].second <= start) {
        lo = mid + 1u;
      } else {
        hi = mid;
      }
    }
    return lo < sorted_ranges.size() && sorted_ranges[lo].first < end;
  }

 private:
  static bool ComputePageBounds(uint32_t phys_addr,
                                uint32_t length,
                                uint32_t& out_first_page,
                                uint32_t& out_last_page) noexcept {
    if (length == 0u || phys_addr >= kPhysicalMemorySize) {
      return false;
    }
    const uint64_t start = static_cast<uint64_t>(phys_addr);
    const uint64_t end =
        std::min<uint64_t>(start + static_cast<uint64_t>(length),
                           static_cast<uint64_t>(kPhysicalMemorySize));
    if (end <= start) {
      return false;
    }
    out_first_page = static_cast<uint32_t>(start >> kPhysicalPageShift);
    out_last_page = static_cast<uint32_t>((end - 1u) >> kPhysicalPageShift);
    return true;
  }

  static constexpr uint64_t WordMask(uint32_t word_idx,
                                     uint32_t first_word,
                                     uint32_t last_word,
                                     uint32_t first_page,
                                     uint32_t last_page) noexcept {
    const uint32_t lo = (word_idx == first_word) ? (first_page & 63u) : 0u;
    const uint32_t hi = (word_idx == last_word) ? (last_page & 63u) : 63u;
    return (~uint64_t{0u} >> (63u - (hi - lo))) << lo;
  }

  static bool DrainBitmapPages(std::atomic<uint64_t> (&pages)[kPhysicalBitmapWords],
                               const std::atomic<uint64_t>& gen,
                               uint64_t& io_last_gen,
                               std::vector<std::pair<uint32_t, uint32_t>>& out_ranges) {
    out_ranges.clear();
    const uint64_t cur_gen = gen.load(std::memory_order_acquire);
    if (cur_gen == io_last_gen) {
      return false;
    }
    bool in_run = false;
    uint32_t run_start_page = 0u;
    uint32_t run_end_page = 0u;
    for (uint32_t w = 0u; w < kPhysicalBitmapWords; ++w) {
      if (pages[w].load(std::memory_order_relaxed) == 0u) {
        if (in_run) {
          out_ranges.emplace_back(run_start_page << kPhysicalPageShift,
                                  run_end_page << kPhysicalPageShift);
          in_run = false;
        }
        continue;
      }
      uint64_t bits = pages[w].exchange(0u, std::memory_order_acq_rel);
      if (bits == 0u) {
        if (in_run) {
          out_ranges.emplace_back(run_start_page << kPhysicalPageShift,
                                  run_end_page << kPhysicalPageShift);
          in_run = false;
        }
        continue;
      }
      const uint32_t base_page = w << 6u;
      while (bits != 0u) {
        const uint32_t tz = static_cast<uint32_t>(std::countr_zero(bits));
        const uint32_t page = base_page + tz;
        bits &= (bits - 1u);
        if (!in_run) {
          run_start_page = page;
          run_end_page = page + 1u;
          in_run = true;
        } else if (page == run_end_page) {
          ++run_end_page;
        } else {
          out_ranges.emplace_back(run_start_page << kPhysicalPageShift,
                                  run_end_page << kPhysicalPageShift);
          run_start_page = page;
          run_end_page = page + 1u;
        }
      }
    }
    if (in_run) {
      out_ranges.emplace_back(run_start_page << kPhysicalPageShift,
                              run_end_page << kPhysicalPageShift);
    }
    io_last_gen = cur_gen;
    return !out_ranges.empty();
  }

  std::atomic<uint64_t> watched_pages_[kPhysicalBitmapWords]{};
  std::atomic<uint64_t> dirty_pages_[kPhysicalBitmapWords]{};
  std::atomic<uint64_t> dirty_gen_{0u};
  std::atomic<uint64_t> soft_pages_[2][kPhysicalBitmapWords]{};
  std::atomic<uint64_t> soft_dirty_pages_[kPhysicalBitmapWords]{};
  std::atomic<uint64_t> soft_dirty_gen_{0u};
  uint32_t soft_watch_frames_ = 0u;
};

// Coarse 1 MiB refcounted occupancy mask covering the 512 MiB Xbox 360 physical RAM window.
// Exact per-bucket refcounts guarantee overlapping insertions/erasures never clear a live bit
// or leave a stale bit behind.
class PhysSpanMask512 {
 public:
  static constexpr uint32_t kPhysicalMemorySize = 0x20000000u;
  static constexpr uint32_t kBucketShift = 20u;
  static constexpr uint32_t kBucketCount = 512u;
  static constexpr uint32_t kWordCount = 8u;

  void Clear() noexcept {
    std::memset(bits_, 0, sizeof(bits_));
    std::memset(counts_, 0, sizeof(counts_));
  }

  bool Empty() const noexcept {
    uint64_t any = 0u;
    for (uint32_t w = 0u; w < kWordCount; ++w) {
      any |= bits_[w];
    }
    return any == 0u;
  }

  void AddSpan(uint32_t start, uint32_t end) noexcept {
    uint32_t first = 0u;
    uint32_t last = 0u;
    if (!ComputeBucketBounds(start, end, first, last)) {
      return;
    }
    for (uint32_t b = first; b <= last; ++b) {
      if (counts_[b] == 0u) {
        bits_[b >> 6u] |= (uint64_t{1u} << (b & 63u));
      }
      ++counts_[b];
    }
  }

  void RemoveSpan(uint32_t start, uint32_t end) noexcept {
    uint32_t first = 0u;
    uint32_t last = 0u;
    if (!ComputeBucketBounds(start, end, first, last)) {
      return;
    }
    for (uint32_t b = first; b <= last; ++b) {
      if (counts_[b] > 0u) {
        --counts_[b];
        if (counts_[b] == 0u) {
          bits_[b >> 6u] &= ~(uint64_t{1u} << (b & 63u));
        }
      }
    }
  }

  bool Overlaps(uint32_t start, uint32_t end) const noexcept {
    uint32_t first = 0u;
    uint32_t last = 0u;
    if (!ComputeBucketBounds(start, end, first, last)) {
      return false;
    }
    const uint32_t first_word = first >> 6u;
    const uint32_t last_word = last >> 6u;
    for (uint32_t w = first_word; w <= last_word; ++w) {
      const uint32_t lo = (w == first_word) ? (first & 63u) : 0u;
      const uint32_t hi = (w == last_word) ? (last & 63u) : 63u;
      const uint64_t mask = (~uint64_t{0u} >> (63u - (hi - lo))) << lo;
      if ((bits_[w] & mask) != 0u) {
        return true;
      }
    }
    return false;
  }

 private:
  static bool ComputeBucketBounds(uint32_t start,
                                  uint32_t end,
                                  uint32_t& out_first,
                                  uint32_t& out_last) noexcept {
    if (start >= end || start >= kPhysicalMemorySize) {
      return false;
    }
    const uint32_t clamped_end = std::min<uint32_t>(end, kPhysicalMemorySize);
    if (clamped_end <= start) {
      return false;
    }
    out_first = start >> kBucketShift;
    out_last = (clamped_end - 1u) >> kBucketShift;
    return true;
  }

  uint64_t bits_[kWordCount]{};
  uint32_t counts_[kBucketCount]{};
};

// Direct-mapped epoch-tagged cache for validated 4 KiB guest pages.
// Any protect/destroy/reset epoch bump invalidates every slot in O(1).
class GuestPageValidationCache {
 public:
  static constexpr uint32_t kPageShift = 12u;
  static constexpr uint32_t kSlots = 512u;

  void Clear() noexcept { std::memset(slots_, 0, sizeof(slots_)); }

  bool IsPageValid(uint32_t page_idx, uint64_t epoch) const noexcept {
    if (epoch == 0u || page_idx == std::numeric_limits<uint32_t>::max()) {
      return false;
    }
    const Slot& s = slots_[page_idx & (kSlots - 1u)];
    return s.page_plus_one == (page_idx + 1u) && s.epoch == epoch;
  }

  void MarkPageValid(uint32_t page_idx, uint64_t epoch) noexcept {
    if (epoch == 0u || page_idx == std::numeric_limits<uint32_t>::max()) {
      return;
    }
    Slot& s = slots_[page_idx & (kSlots - 1u)];
    s.page_plus_one = page_idx + 1u;
    s.epoch = epoch;
  }

 private:
  struct Slot {
    uint32_t page_plus_one = 0u;
    uint32_t pad = 0u;
    uint64_t epoch = 0u;
  };

  Slot slots_[kSlots]{};
};

// Copies big-endian float words in a single pass from guest_be into both raw BE cache and
// host-endian LE float destination. Preserves exact NaN, -0.0f, inf, and subnormal bit patterns.
inline void CopyBeFloatsToLeAndSaveRaw(const uint8_t* guest_be,
                                       uint32_t* last_raw_be,
                                       float* dst_le,
                                       uint32_t float_count) noexcept {
  uint32_t i = 0u;
#if defined(__SSSE3__)
  const __m128i bswap_mask =
      _mm_set_epi8(12, 13, 14, 15, 8, 9, 10, 11, 4, 5, 6, 7, 0, 1, 2, 3);
  for (; i + 4u <= float_count; i += 4u) {
    const __m128i raw = _mm_loadu_si128(
        reinterpret_cast<const __m128i*>(guest_be + static_cast<size_t>(i) * 4u));
    _mm_storeu_si128(reinterpret_cast<__m128i*>(last_raw_be + i), raw);
    const __m128i swapped = _mm_shuffle_epi8(raw, bswap_mask);
    _mm_storeu_si128(reinterpret_cast<__m128i*>(dst_le + i), swapped);
  }
#else
  for (; i + 4u <= float_count; i += 4u) {
    uint32_t r[4]{};
    std::memcpy(r, guest_be + static_cast<size_t>(i) * 4u, sizeof(r));
    std::memcpy(last_raw_be + i, r, sizeof(r));
    uint32_t s[4] = {std::byteswap(r[0]), std::byteswap(r[1]), std::byteswap(r[2]),
                     std::byteswap(r[3])};
    std::memcpy(dst_le + i, s, sizeof(s));
  }
#endif
  for (; i < float_count; ++i) {
    uint32_t r = 0u;
    std::memcpy(&r, guest_be + static_cast<size_t>(i) * 4u, sizeof(r));
    last_raw_be[i] = r;
    const uint32_t s = std::byteswap(r);
    std::memcpy(dst_le + i, &s, sizeof(s));
  }
}

// Fast memcmp short-circuit; on mismatch, performs a single read pass over guest_be updating
// both last_raw_be (raw BE words) and dst_le (host-endian floats). Returns true iff changed.
inline bool SnapshotBeFloatsIfChanged(const uint8_t* guest_be,
                                      uint32_t* last_raw_be,
                                      float* dst_le,
                                      uint32_t float_count) noexcept {
  if (float_count == 0u || guest_be == nullptr || last_raw_be == nullptr || dst_le == nullptr) {
    return false;
  }
  if (std::memcmp(guest_be, last_raw_be, static_cast<size_t>(float_count) * sizeof(uint32_t)) ==
      0) {
    return false;
  }
  CopyBeFloatsToLeAndSaveRaw(guest_be, last_raw_be, dst_le, float_count);
  return true;
}

// Returns true iff every guest float4 range in `ranges` matches the tightly packed raw BE words
// cached in `last_raw_be` (capped at `packed_float_count`).
inline bool CompactedBeFloatsMatchRaw(const uint8_t* guest_be_base,
                                      std::span<const XenosConstSlotRange> ranges,
                                      const uint32_t* last_raw_be,
                                      uint32_t packed_float_count) noexcept {
  if (guest_be_base == nullptr || last_raw_be == nullptr || packed_float_count == 0u) {
    return false;
  }
  uint32_t dst_floats = 0u;
  for (const XenosConstSlotRange& r : ranges) {
    if (dst_floats >= packed_float_count) {
      break;
    }
    const uint32_t want_floats = static_cast<uint32_t>(r.count) * 4u;
    const uint32_t take = std::min(want_floats, packed_float_count - dst_floats);
    const uint8_t* src = guest_be_base + static_cast<size_t>(r.guest_start) * 16u;
    if (std::memcmp(src, last_raw_be + dst_floats, static_cast<size_t>(take) * sizeof(uint32_t)) !=
        0) {
      return false;
    }
    dst_floats += take;
  }
  return true;
}

// Single-pass sparse BE->LE snapshot of `ranges` from `guest_be_base` into tightly packed
// `dst_le[0..packed_float_count)` while saving raw BE words into `last_raw_be` and zero-filling
// any trailing 16-vec4 alignment padding.
inline void CopyCompactedBeFloatsToLeAndSaveRaw(const uint8_t* guest_be_base,
                                                std::span<const XenosConstSlotRange> ranges,
                                                uint32_t* last_raw_be,
                                                float* dst_le,
                                                uint32_t packed_float_count) noexcept {
  if (dst_le == nullptr || packed_float_count == 0u) {
    return;
  }
  uint32_t dst_floats = 0u;
  if (guest_be_base != nullptr && last_raw_be != nullptr) {
    for (const XenosConstSlotRange& r : ranges) {
      if (dst_floats >= packed_float_count) {
        break;
      }
      const uint32_t want_floats = static_cast<uint32_t>(r.count) * 4u;
      const uint32_t take = std::min(want_floats, packed_float_count - dst_floats);
      const uint8_t* src = guest_be_base + static_cast<size_t>(r.guest_start) * 16u;
      CopyBeFloatsToLeAndSaveRaw(src, last_raw_be + dst_floats, dst_le + dst_floats, take);
      dst_floats += take;
    }
  }
  if (dst_floats < packed_float_count) {
    const uint32_t rem = packed_float_count - dst_floats;
    std::memset(dst_le + dst_floats, 0, static_cast<size_t>(rem) * sizeof(float));
    if (last_raw_be != nullptr) {
      std::memset(last_raw_be + dst_floats, 0, static_cast<size_t>(rem) * sizeof(uint32_t));
    }
  }
}

// Pure telemetry formatting helpers (POSIX-testable).
constexpr double ComputeNativeExecCpuMs(uint64_t exec_cpu_us_total,
                                        uint64_t blit_cpu_us_total,
                                        uint64_t exec_frames_timed) noexcept {
  if (exec_frames_timed == 0u) {
    return 0.0;
  }
  const double total_us =
      static_cast<double>(exec_cpu_us_total) + static_cast<double>(blit_cpu_us_total);
  return total_us / (static_cast<double>(exec_frames_timed) * 1000.0);
}

constexpr double ComputeNativeAvgKbPerFrame(uint64_t total_bytes, uint64_t frames) noexcept {
  if (frames == 0u) {
    return 0.0;
  }
  return static_cast<double>(total_bytes) / (static_cast<double>(frames) * 1024.0);
}

inline constexpr uint64_t kSlowFrameLogThresholdUs = 25000u;
inline constexpr uint32_t kMaxSlowFrameLogs = 32u;

constexpr bool ShouldLogSlowFrame(uint64_t exec_us, uint32_t logged_count) noexcept {
  return exec_us >= kSlowFrameLogThresholdUs && logged_count < kMaxSlowFrameLogs;
}

struct NativeTimingWindowSnapshot {
  double gpu_thread_cpu_ms = 0.0;
  double window_seconds = 0.0;
  uint64_t window_frames = 0u;
  uint64_t window_submissions = 0u;
};

// Rolling 1-second window accumulator for native BeginPresent (ExecuteFrame + BlitToSwapchain)
// CPU time. Standalone pure policy with backwards clock-jump guard (POSIX-testable).
class NativeFrameTimingWindow {
 public:
  static constexpr int64_t kDefaultWindowNs = 1000000000LL;

  explicit constexpr NativeFrameTimingWindow(int64_t window_ns = kDefaultWindowNs) noexcept
      : window_ns_(window_ns > 0 ? window_ns : kDefaultWindowNs) {}

  void Reset() noexcept {
    anchored_ = false;
    window_start_ns_ = 0;
    last_now_ns_ = 0;
    accum_cpu_us_ = 0u;
    accum_frames_ = 0u;
    accum_submissions_ = 0u;
    snapshot_ = {};
  }

  // Records one BeginPresent sample at monotonic timestamp `now_ns`.
  // Returns true iff a rolling window completed and Snapshot() was updated.
  bool RecordSample(int64_t now_ns,
                    uint64_t cpu_us,
                    uint64_t executed_frames,
                    uint64_t submissions) noexcept {
    if (!anchored_ || now_ns < last_now_ns_) {
      anchored_ = true;
      window_start_ns_ = now_ns;
      last_now_ns_ = now_ns;
      accum_cpu_us_ = cpu_us;
      accum_frames_ = executed_frames;
      accum_submissions_ = submissions;
      return false;
    }
    last_now_ns_ = now_ns;
    accum_cpu_us_ += cpu_us;
    accum_frames_ += executed_frames;
    accum_submissions_ += submissions;

    const uint64_t elapsed_ns =
        static_cast<uint64_t>(now_ns) - static_cast<uint64_t>(window_start_ns_);
    if (elapsed_ns < static_cast<uint64_t>(window_ns_)) {
      return false;
    }

    NativeTimingWindowSnapshot next{};
    next.window_seconds = static_cast<double>(elapsed_ns) * 1e-9;
    next.window_frames = accum_frames_;
    next.window_submissions = accum_submissions_;
    if (accum_frames_ > 0u) {
      next.gpu_thread_cpu_ms =
          (static_cast<double>(accum_cpu_us_) * 1e-3) / static_cast<double>(accum_frames_);
    } else {
      next.gpu_thread_cpu_ms = 0.0;
    }
    snapshot_ = next;
    window_start_ns_ = now_ns;
    accum_cpu_us_ = 0u;
    accum_frames_ = 0u;
    accum_submissions_ = 0u;
    return true;
  }

  constexpr const NativeTimingWindowSnapshot& Snapshot() const noexcept { return snapshot_; }

 private:
  int64_t window_ns_ = kDefaultWindowNs;
  bool anchored_ = false;
  int64_t window_start_ns_ = 0;
  int64_t last_now_ns_ = 0;
  uint64_t accum_cpu_us_ = 0u;
  uint64_t accum_frames_ = 0u;
  uint64_t accum_submissions_ = 0u;
  NativeTimingWindowSnapshot snapshot_{};
};

// Soft-watch buffer size cap: only small dynamic buffers (<= 64 KiB) enter the multi-frame
// soft-watch ring; larger static stage/character buffers arm hard write watches directly so
// stage/character loads upload static geometry once instead of re-uploading for 8-16 frames.
inline constexpr uint32_t kMaxSoftWatchBufBytes = 64u * 1024u;

constexpr bool ShouldAllowSoftWatchForBuffer(uint32_t byte_size) noexcept {
  return byte_size > 0u && byte_size <= kMaxSoftWatchBufBytes;
}

// Routes large burst uploads (> steady_max_bytes) to a dedicated burst transfer buffer so
// normal frames never cycle a 32 MB upload heap resource for small (< 1 MB) uploads.
constexpr bool ShouldUseBurstTransferBuffer(uint32_t needed_bytes,
                                            uint32_t steady_max_bytes) noexcept {
  return needed_bytes > steady_max_bytes;
}

// Bounded FIFO-per-key / global-oldest-eviction GPU resource free-pool.
// Popping the oldest recycled handle per key maximizes GPU fence aging before reuse,
// avoiding synchronous D3D12 CreateCommittedResource and CleanCommandBuffer release storms.
template <typename Key, typename Handle, typename KeyHash = std::hash<Key>>
class NativeResourcePool {
 public:
  NativeResourcePool(size_t max_count, uint64_t max_bytes) noexcept
      : max_count_(max_count), max_bytes_(max_bytes) {}

  size_t Count() const noexcept { return lru_.size(); }
  uint64_t Bytes() const noexcept { return total_bytes_; }
  uint64_t MaxBytes() const noexcept { return max_bytes_; }
  void SetMaxBytes(uint64_t max_bytes) noexcept { max_bytes_ = max_bytes; }

  std::optional<Handle> Acquire(const Key& key) {
    auto bit = buckets_.find(key);
    if (bit == buckets_.end() || bit->second.empty()) {
      return std::nullopt;
    }
    auto list_it = bit->second.front();
    bit->second.pop_front();
    if (bit->second.empty()) {
      buckets_.erase(bit);
    }
    Handle out = list_it->handle;
    total_bytes_ -= std::min<uint64_t>(total_bytes_, list_it->approx_bytes);
    lru_.erase(list_it);
    return out;
  }

  template <typename EvictFn>
  void Recycle(const Key& key, Handle handle, uint64_t approx_bytes, EvictFn&& evict_fn) {
    if (max_count_ == 0u || max_bytes_ == 0u || approx_bytes > max_bytes_) {
      evict_fn(handle);
      return;
    }
    while (!lru_.empty() &&
           (lru_.size() + 1u > max_count_ || total_bytes_ + approx_bytes > max_bytes_)) {
      EvictOldest(evict_fn);
    }
    auto list_it = lru_.emplace(lru_.end(), Entry{key, handle, approx_bytes});
    buckets_[key].push_back(list_it);
    total_bytes_ += approx_bytes;
  }

  template <typename EvictFn>
  void DrainAll(EvictFn&& evict_fn) {
    for (Entry& e : lru_) {
      evict_fn(e.handle);
    }
    lru_.clear();
    buckets_.clear();
    total_bytes_ = 0u;
  }

 private:
  struct Entry {
    Key key{};
    Handle handle{};
    uint64_t approx_bytes = 0u;
  };

  using ListType = std::list<Entry>;
  using ListIter = typename ListType::iterator;

  template <typename EvictFn>
  void EvictOldest(EvictFn&& evict_fn) {
    if (lru_.empty()) {
      return;
    }
    ListIter oldest = lru_.begin();
    if (auto bit = buckets_.find(oldest->key); bit != buckets_.end() && !bit->second.empty()) {
      if (bit->second.front() == oldest) {
        bit->second.pop_front();
      } else {
        for (auto dit = bit->second.begin(); dit != bit->second.end(); ++dit) {
          if (*dit == oldest) {
            bit->second.erase(dit);
            break;
          }
        }
      }
      if (bit->second.empty()) {
        buckets_.erase(bit);
      }
    }
    Handle victim = oldest->handle;
    total_bytes_ -= std::min<uint64_t>(total_bytes_, oldest->approx_bytes);
    lru_.erase(oldest);
    evict_fn(victim);
  }

  size_t max_count_ = 0u;
  uint64_t max_bytes_ = 0u;
  uint64_t total_bytes_ = 0u;
  ListType lru_;
  std::unordered_map<Key, std::deque<ListIter>, KeyHash> buckets_;
};

// Deduplicates identical (kind, addr_or_handle) entries in a contiguous eviction batch while
// preserving first-seen FIFO order (back-to-back evictions with no intervening copy/render are
// idempotent).
inline void DeduplicateEvictions(std::vector<EvictResourceCmd>& evictions) {
  if (evictions.size() <= 1u) {
    return;
  }
  std::unordered_set<uint64_t> seen;
  seen.reserve(evictions.size());
  size_t write_idx = 0u;
  for (size_t i = 0u; i < evictions.size(); ++i) {
    const uint64_t key = (static_cast<uint64_t>(evictions[i].kind) << 32u) |
                         static_cast<uint64_t>(evictions[i].addr_or_handle);
    if (seen.insert(key).second) {
      if (write_idx != i) {
        evictions[write_idx] = evictions[i];
      }
      ++write_idx;
    }
  }
  evictions.resize(write_idx);
}

struct PendingNativeFrame {
  NativeFrameBundle bundle{};
  std::vector<TextureUploadCmd> tex_uploads{};
  std::vector<BufferUploadCmd> buf_uploads{};
  std::vector<EvictResourceCmd> pre_evictions{};
  std::vector<EvictResourceCmd> post_evictions{};
  uint32_t swap_ordinal = 0u;
  int64_t guest_wake_ns = 0;
  bool is_partial_chunk = false;
};

// Bounded RT-preserving FIFO frame queue between the guest submission thread and the UI present
// thread. Unlike a 1-slot latest-frame overwrite, frames that populate persistent / one-shot RT
// aliases (such as Kyoto's startup 256x256 water textures) or temporal read-before-resolve RT
// chains are preserved across shader-compile stalls and Alt-Tab pauses while purely redundant
// frames compact away with coalesced uploads and deduplicated evictions.
class PendingNativeFrameQueue {
 public:
  static constexpr size_t kMaxPendingFrames = 8u;
  static constexpr size_t kHardMaxPendingFrames = 16u;

  size_t FrameCount() const noexcept { return frames_.size(); }
  bool HasPendingFrames() const noexcept { return !frames_.empty(); }
  bool HasCompletedFrames() const noexcept {
    for (const PendingNativeFrame& f : frames_) {
      if (!f.is_partial_chunk) {
        return true;
      }
    }
    return false;
  }
  bool HasLeadingPartialChunk() const noexcept {
    return !frames_.empty() && frames_.front().is_partial_chunk;
  }
  bool CanEnqueuePartialChunk() const noexcept { return frames_.empty(); }
  bool TryEnqueueChunk(NativeFrameBundle& bundle,
                       std::vector<TextureUploadCmd>& tex_uploads,
                       std::vector<BufferUploadCmd>& buf_uploads,
                       std::vector<EvictResourceCmd>& evictions) {
    if (!CanEnqueuePartialChunk()) {
      return false;
    }
    Enqueue(std::move(bundle), std::move(tex_uploads), std::move(buf_uploads),
            std::move(evictions), /*is_discard=*/false, /*swap_ordinal=*/0u,
            /*is_partial_chunk=*/true);
    return true;
  }
  bool HasPendingOrphanEvictions() const noexcept { return !orphan_evictions_.empty(); }
  bool HasPendingWork() const noexcept { return !frames_.empty() || !orphan_evictions_.empty(); }

  void Clear() {
    frames_.clear();
    orphan_evictions_.clear();
  }

  void Enqueue(NativeFrameBundle&& bundle,
               std::vector<TextureUploadCmd>&& tex_uploads,
               std::vector<BufferUploadCmd>&& buf_uploads,
               std::vector<EvictResourceCmd>&& evictions,
               bool is_discard,
               uint32_t swap_ordinal = 0u,
               bool is_partial_chunk = false,
               int64_t guest_wake_ns = 0) {
    if (is_discard) {
      if (!evictions.empty()) {
        if (!frames_.empty()) {
          AppendEvictions(frames_.back().post_evictions, std::move(evictions));
          DeduplicateEvictions(frames_.back().post_evictions);
        } else {
          AppendEvictions(orphan_evictions_, std::move(evictions));
          DeduplicateEvictions(orphan_evictions_);
        }
      }
      return;
    }

    PendingNativeFrame next{};
    next.bundle = std::move(bundle);
    next.tex_uploads = std::move(tex_uploads);
    next.buf_uploads = std::move(buf_uploads);
    next.swap_ordinal = is_partial_chunk ? 0u : swap_ordinal;
    next.guest_wake_ns = is_partial_chunk ? 0 : guest_wake_ns;
    next.is_partial_chunk = is_partial_chunk;
    for (const EvictResourceCmd& ev : evictions) {
      if (ev.run_before_copy) {
        next.pre_evictions.push_back(ev);
      } else {
        next.post_evictions.push_back(ev);
      }
    }
    DeduplicateEvictions(next.pre_evictions);
    DeduplicateEvictions(next.post_evictions);
    frames_.push_back(std::move(next));

    if (frames_.size() > 1u) {
      Compact();
    }
  }

  void DrainAll(std::vector<PendingNativeFrame>& out_frames,
                std::vector<EvictResourceCmd>& out_orphan_evictions) {
    out_orphan_evictions = std::move(orphan_evictions_);
    orphan_evictions_.clear();
    out_frames.clear();
    out_frames.reserve(frames_.size());
    for (PendingNativeFrame& f : frames_) {
      out_frames.push_back(std::move(f));
    }
    frames_.clear();
  }

  void DrainLeadingPartialChunks(std::vector<PendingNativeFrame>& out_chunks,
                                 std::vector<EvictResourceCmd>& out_orphan_evictions) {
    out_orphan_evictions = std::move(orphan_evictions_);
    orphan_evictions_.clear();
    out_chunks.clear();
    while (!frames_.empty() && frames_.front().is_partial_chunk) {
      out_chunks.push_back(std::move(frames_.front()));
      frames_.pop_front();
    }
  }

  void DrainOrphanEvictions(std::vector<EvictResourceCmd>& out_orphan_evictions) {
    out_orphan_evictions = std::move(orphan_evictions_);
    orphan_evictions_.clear();
  }

  void RestoreUnconsumedFront(std::vector<PendingNativeFrame>&& remaining_frames,
                              std::vector<TextureUploadCmd>&& unconsumed_tex,
                              std::vector<BufferUploadCmd>&& unconsumed_buf,
                              std::vector<EvictResourceCmd>&& unconsumed_pre_ev,
                              std::vector<EvictResourceCmd>&& unconsumed_post_ev) {
    // Re-attach remaining_frames first, then any unconsumed uploads/evictions from the earlier
    // frame strictly at the front so chronological order stays [stub, remaining..., newer...].
    for (auto it = remaining_frames.rbegin(); it != remaining_frames.rend(); ++it) {
      frames_.push_front(std::move(*it));
    }
    if (!unconsumed_tex.empty() || !unconsumed_buf.empty() || !unconsumed_pre_ev.empty() ||
        !unconsumed_post_ev.empty()) {
      PendingNativeFrame stub{};
      stub.tex_uploads = std::move(unconsumed_tex);
      stub.buf_uploads = std::move(unconsumed_buf);
      stub.pre_evictions = std::move(unconsumed_pre_ev);
      AppendEvictions(stub.pre_evictions, std::move(unconsumed_post_ev));
      DeduplicateEvictions(stub.pre_evictions);
      frames_.push_front(std::move(stub));
    }
    if (frames_.size() > 1u) {
      Compact();
    }
  }

 private:
  static constexpr uint64_t MakeRtTargetKey(uint32_t addr, bool is_depth) noexcept {
    return (static_cast<uint64_t>(addr) << 1u) | (is_depth ? 1ull : 0ull);
  }

  static bool IsFullDestResolve(const ResolveCmd& r) noexcept {
    if (r.has_dest_point && (r.dest_point[0] != 0 || r.dest_point[1] != 0)) {
      return false;
    }
    if (!r.has_src_rect) {
      return true;
    }
    const int64_t sw = static_cast<int64_t>(r.src_rect[2]) - static_cast<int64_t>(r.src_rect[0]);
    const int64_t sh = static_cast<int64_t>(r.src_rect[3]) - static_cast<int64_t>(r.src_rect[1]);
    if (sw <= 0 || sh <= 0) {
      return false;
    }
    return (r.dest_w == 0u || static_cast<uint64_t>(sw) >= static_cast<uint64_t>(r.dest_w)) &&
           (r.dest_h == 0u || static_cast<uint64_t>(sh) >= static_cast<uint64_t>(r.dest_h));
  }

  struct FrameSummary {
    std::unordered_set<uint64_t> resolved;
    std::unordered_set<uint64_t> full_resolved;
    std::unordered_set<uint64_t> sampled_before_full_resolve;
    std::unordered_set<uint64_t> sampled_any;
    std::unordered_set<uint32_t> pre_evicted_rts;
    std::unordered_set<uint32_t> post_evicted_rts;
    uint32_t front_buffer_addr = 0u;
  };

  static FrameSummary SummarizeFrame(const PendingNativeFrame& f) {
    FrameSummary s{};
    s.front_buffer_addr = f.bundle.cmds.front_buffer_addr;
    for (const EvictResourceCmd& ev : f.pre_evictions) {
      if (ev.addr_or_handle != 0u &&
          (ev.kind == EvictResourceCmd::Kind::kRtAddr ||
           ev.kind == EvictResourceCmd::Kind::kTextureAddr)) {
        s.pre_evicted_rts.insert(ev.addr_or_handle);
      }
    }
    auto record_post_ev = [&](const std::vector<EvictResourceCmd>& evs) {
      for (const EvictResourceCmd& ev : evs) {
        if (ev.addr_or_handle != 0u &&
            (ev.kind == EvictResourceCmd::Kind::kRtAddr ||
             ev.kind == EvictResourceCmd::Kind::kTextureAddr)) {
          s.post_evicted_rts.insert(ev.addr_or_handle);
        }
      }
    };
    record_post_ev(f.post_evictions);
    record_post_ev(f.bundle.cmds.evictions);

    auto note_sample = [&](uint32_t addr, bool is_depth) {
      if (addr == 0u) {
        return;
      }
      const uint64_t key = MakeRtTargetKey(addr, is_depth);
      s.sampled_any.insert(key);
      if (!s.full_resolved.contains(key)) {
        s.sampled_before_full_resolve.insert(key);
      }
    };

    const NativeFrameCommands& cmds = f.bundle.cmds;
    const Native3DFrameData& d3d = f.bundle.d3d;
    for (const NativeCmdEntry& e : cmds.order) {
      if (e.type == NativeCmdType::kResolve) {
        if (e.index >= cmds.resolves.size()) {
          continue;
        }
        const ResolveCmd& r = cmds.resolves[e.index];
        if (r.dest_tex_addr == 0u) {
          continue;
        }
        const uint64_t key = MakeRtTargetKey(r.dest_tex_addr, r.is_depth);
        s.resolved.insert(key);
        if (IsFullDestResolve(r)) {
          s.full_resolved.insert(key);
        }
      } else if (e.type == NativeCmdType::kDraw2D) {
        if (e.index >= cmds.draws.size()) {
          continue;
        }
        const Draw2DCmd& d = cmds.draws[e.index];
        for (uint32_t slot = 0u; slot < 3u; ++slot) {
          note_sample(d.tex_rt_aliases[slot], false);
        }
      } else if (e.type == NativeCmdType::kDraw3D) {
        if (e.index >= d3d.draws_3d.size()) {
          continue;
        }
        const Draw3DCmd& d = d3d.draws_3d[e.index];
        for (uint32_t slot = 0u; slot < 16u; ++slot) {
          if (d.ps_textures[slot].rt_alias != 0u) {
            note_sample(d.ps_textures[slot].rt_alias, d.ps_textures[slot].is_depth_alias);
          }
        }
        for (uint32_t slot = 0u; slot < 4u; ++slot) {
          if (d.vs_textures[slot].rt_alias != 0u) {
            note_sample(d.vs_textures[slot].rt_alias, d.vs_textures[slot].is_depth_alias);
          }
        }
      }
    }
    return s;
  }

  static bool CanDropFrame(size_t idx,
                           const std::vector<FrameSummary>& summaries,
                           bool allow_pingpong_drop) {
    const FrameSummary& cur = summaries[idx];
    for (uint64_t key : cur.resolved) {
      const uint32_t addr = static_cast<uint32_t>(key >> 1u);
      const bool is_depth = (key & 1ull) != 0ull;
      if (cur.post_evicted_rts.contains(addr)) {
        continue;
      }
      bool covered = false;
      bool sampled_by_any_later = false;
      for (size_t j = idx + 1u; j < summaries.size(); ++j) {
        const FrameSummary& later = summaries[j];
        if (later.pre_evicted_rts.contains(addr)) {
          covered = true;
          break;
        }
        if (later.sampled_any.contains(key)) {
          sampled_by_any_later = true;
        }
        if (!allow_pingpong_drop && later.sampled_before_full_resolve.contains(key)) {
          return false;
        }
        if (later.full_resolved.contains(key) || later.post_evicted_rts.contains(addr)) {
          covered = true;
          break;
        }
      }
      if (!covered) {
        if (!is_depth && addr == cur.front_buffer_addr && !sampled_by_any_later) {
          continue;
        }
        return false;
      }
    }
    return true;
  }

  void MergeFrameIntoNext(size_t idx) {
    PendingNativeFrame& older = frames_[idx];
    PendingNativeFrame& newer = frames_[idx + 1u];

    if (!older.tex_uploads.empty() || !older.buf_uploads.empty()) {
      std::unordered_set<uint32_t> obsolete_tex;
      std::unordered_set<uint32_t> obsolete_vb;
      std::unordered_set<uint32_t> obsolete_ib;
      auto record_obsolete = [&](const std::vector<EvictResourceCmd>& evs) {
        for (const EvictResourceCmd& ev : evs) {
          if (ev.addr_or_handle == 0u) {
            continue;
          }
          if (ev.kind == EvictResourceCmd::Kind::kTextureAddr) {
            obsolete_tex.insert(ev.addr_or_handle);
          } else if (ev.kind == EvictResourceCmd::Kind::kVertexBufPhys) {
            obsolete_vb.insert(ev.addr_or_handle);
          } else if (ev.kind == EvictResourceCmd::Kind::kIndexBufPhys) {
            obsolete_ib.insert(ev.addr_or_handle);
          }
        }
      };
      record_obsolete(older.bundle.cmds.evictions);
      record_obsolete(older.post_evictions);
      record_obsolete(newer.pre_evictions);

      if (!obsolete_tex.empty()) {
        older.tex_uploads.erase(
            std::remove_if(older.tex_uploads.begin(), older.tex_uploads.end(),
                           [&](const TextureUploadCmd& u) {
                             return obsolete_tex.contains(u.phys_addr) ||
                                    (u.mip_phys_addr != 0u &&
                                     obsolete_tex.contains(u.mip_phys_addr));
                           }),
            older.tex_uploads.end());
      }
      if (!obsolete_vb.empty() || !obsolete_ib.empty()) {
        older.buf_uploads.erase(
            std::remove_if(older.buf_uploads.begin(), older.buf_uploads.end(),
                           [&](const BufferUploadCmd& u) {
                             return u.is_index ? obsolete_ib.contains(u.phys_addr)
                                               : obsolete_vb.contains(u.phys_addr);
                           }),
            older.buf_uploads.end());
      }
    }

    // Forward all evictions from older ahead of newer.pre_evictions and deduplicate.
    std::vector<EvictResourceCmd> merged_pre = std::move(older.pre_evictions);
    AppendEvictions(merged_pre, std::move(older.bundle.cmds.evictions));
    AppendEvictions(merged_pre, std::move(older.post_evictions));
    AppendEvictions(merged_pre, std::move(newer.pre_evictions));
    DeduplicateEvictions(merged_pre);
    newer.pre_evictions = std::move(merged_pre);

    // Coalesce surviving older uploads ahead of newer uploads (newer wins on duplicate keys).
    if (!older.tex_uploads.empty()) {
      CoalesceTextureUploads(older.tex_uploads, std::move(newer.tex_uploads));
      newer.tex_uploads = std::move(older.tex_uploads);
    }
    if (!older.buf_uploads.empty()) {
      CoalesceBufferUploads(older.buf_uploads, std::move(newer.buf_uploads));
      newer.buf_uploads = std::move(older.buf_uploads);
    }
    if (newer.swap_ordinal == 0u && older.swap_ordinal != 0u) {
      newer.swap_ordinal = older.swap_ordinal;
    }
    if (newer.guest_wake_ns == 0 && older.guest_wake_ns != 0) {
      newer.guest_wake_ns = older.guest_wake_ns;
    }

    frames_.erase(frames_.begin() + static_cast<ptrdiff_t>(idx));
  }

  void Compact() {
    auto rebuild_summaries = [&]() {
      std::vector<FrameSummary> summaries;
      summaries.reserve(frames_.size());
      for (const PendingNativeFrame& f : frames_) {
        summaries.push_back(SummarizeFrame(f));
      }
      return summaries;
    };

    // Pass 1: strictly lossless compaction (never drops one-shot or read-before-resolve RTs).
    while (frames_.size() > 1u) {
      const std::vector<FrameSummary> summaries = rebuild_summaries();
      bool merged = false;
      for (size_t i = 0u; i + 1u < frames_.size(); ++i) {
        if (!frames_[i].is_partial_chunk &&
            CanDropFrame(i, summaries, /*allow_pingpong_drop=*/false)) {
          MergeFrameIntoNext(i);
          merged = true;
          break;
        }
      }
      if (!merged) {
        break;
      }
    }

    // Pass 2: if ping-pong chains exceed kMaxPendingFrames (e.g., during a long minimize),
    // compact oldest superseded ping-pong frames while still protecting one-shot RTs.
    while (frames_.size() > kMaxPendingFrames) {
      const std::vector<FrameSummary> summaries = rebuild_summaries();
      bool merged = false;
      for (size_t i = 0u; i + 1u < frames_.size(); ++i) {
        if (!frames_[i].is_partial_chunk &&
            CanDropFrame(i, summaries, /*allow_pingpong_drop=*/true)) {
          MergeFrameIntoNext(i);
          merged = true;
          break;
        }
      }
      if (!merged) {
        break;
      }
    }

    // Pass 3: hard OOM cap if an unusual workload queues > kHardMaxPendingFrames unique RTs.
    while (frames_.size() > kHardMaxPendingFrames) {
      MergeFrameIntoNext(0u);
    }
  }

  std::deque<PendingNativeFrame> frames_{};
  std::vector<EvictResourceCmd> orphan_evictions_{};
};

}  // namespace doa4::native_render
