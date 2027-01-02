// Pure 2D vertex unpacking, Xenos blend/swizzle/sampler state decoding, and frame command PODs.
// Standalone C++23 header with zero SDK or SDL dependencies; POSIX-testable.
#pragma once

#include <algorithm>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <limits>
#include <string_view>
#include <unordered_map>
#include <utility>
#include <vector>

namespace doa4::native_render {

// Verified DOA4 Xbox 360 D3dDevice byte offsets (re/ Round 34).
inline constexpr uint32_t kDevTextureFetchOffset = 0x0480u;
inline constexpr uint32_t kDevVsConstantsOffset = 0x0780u;
inline constexpr uint32_t kDevBlendAndPresentFlagsOffset = 0x2CBCu;
inline constexpr uint32_t kDevRbColorMaskOffset = 0x2D1Cu;
inline constexpr uint32_t kDevRbBlendRedOffset = 0x2D20u;
inline constexpr uint32_t kDevRbAlphaRefOffset = 0x2D44u;
inline constexpr uint32_t kDevRbBlendControl0Offset = 0x2D78u;
inline constexpr uint32_t kDevRbColorControlOffset = 0x2D7Cu;
inline constexpr uint32_t kDevPaSuScModeCntlOffset = 0x2D88u;
inline constexpr uint32_t kDevScissorTestEnableOffset = 0x2EB0u;
inline constexpr uint32_t kDevRenderTargetsOffset = 0x30F8u;
inline constexpr uint32_t kDevDepthStencilOffset = 0x3108u;
inline constexpr uint32_t kDevTexturesOffset = 0x31A0u;
inline constexpr uint32_t kDevViewportOffset = 0x3208u;
inline constexpr uint32_t kDevScissorRectOffset = 0x3220u;
inline constexpr uint32_t kDevPixelShaderOffset = 0x3290u;
inline constexpr uint32_t kDevActiveVertexShaderOffset = 0x3294u;

// Verified DOA4 Xbox 360 D3dTexture byte offsets (re/ Round 34).
inline constexpr uint32_t kTexBaseFlushOffset = 0x08u;
inline constexpr uint32_t kTexFetchOffset = 0x10u;
inline constexpr uint32_t kTexFetchSizeOffset = 0x18u;
inline constexpr uint32_t kTexFetch5DimMask = 0x600u;
inline constexpr uint32_t kTexFetch5Dim3D = 0x400u;
inline constexpr uint32_t kTexFetch5DimCube = 0x600u;
// Standalone Xbox 360 D3DSurface sentinel in kTexFetchSizeOffset (+0x18): ((8191 << 13) | 8191).
inline constexpr uint32_t kGuestSurfaceSentinelSize = 0x03FFFFFFu;

// Known 2D/video shader & default render-target global addresses (re/ Round 34).
inline constexpr uint32_t kGlobalYuvHandles = 0x831A5FD8u;  // [0]=VS, [1]=VD, [2]=PS1, [3]=PS2
inline constexpr uint32_t kGlobalBlitPsPaletted = 0x8319FC00u;
inline constexpr uint32_t kGlobalBlitPs8BitScreen = 0x8319FC04u;
inline constexpr uint32_t kGlobalBlitPs8BitPreset2 = 0x8319FC08u;
inline constexpr uint32_t kGlobalBlitPs8Bit = 0x8319FC0Cu;
inline constexpr uint32_t kGlobalBlitPsUntextured = 0x8319FC10u;
inline constexpr uint32_t kGlobalBlitPsTextured = 0x8319F4CCu;
inline constexpr uint32_t kGlobalBlitVsUv2 = 0x8319FC44u;
inline constexpr uint32_t kGlobalBlitVsUv1 = 0x8319FC48u;
inline constexpr uint32_t kGlobalBlitVsUv0 = 0x8319FC4Cu;
inline constexpr uint32_t kGlobalDefaultTargetsPtr = 0x8357A144u;
inline constexpr uint32_t kFrameTargetColorSurfaceOffset = 0x100u;
inline constexpr uint32_t kFrameTargetDepthSurfaceOffset = 0x118u;

// Xenos primitive type constants.
inline constexpr uint32_t kPrimTriangleList = 0x04u;
inline constexpr uint32_t kPrimTriangleStrip = 0x06u;
inline constexpr uint32_t kPrimRectList = 0x08u;
inline constexpr uint32_t kPrimQuadList = 0x0Du;

enum class NativeTextureFormat : uint8_t {
  kUnknown = 0,
  kR8Unorm,
  kR8G8Unorm,
  kR8G8B8A8Unorm,
  kBc1RgbaUnorm,
  kBc2RgbaUnorm,
  kBc3RgbaUnorm,
  kBc4RUnorm,
  kBc5RgUnorm,
  kR16Float,
  kR16G16Float,
  kR16G16B16A16Float,
  kR32Float,
  kR10G10B10A2Unorm,
  kR16G16Unorm,
  kR16G16B16A16Unorm,
  kD24UnormS8Uint,
  kR8Snorm,
  kR8G8Snorm,
  kR8G8B8A8Snorm,
  kR16G16Snorm,
  kR16G16B16A16Snorm,
};

enum class NativeTextureDimension : uint8_t {
  k2D = 0,
  kCube = 1,
  k3D = 2,
};

enum class NativeShaderKind : uint8_t {
  kUnknown = 0,
  kBlitUntextured,
  kBlitTextured,
  kBlit8Bit,
  kBlit8BitScreen,
  kBlitPaletted,
  kYuvVideo,
};

struct Known2DShaders {
  uint32_t yuv_vs = 0;
  uint32_t yuv_ps1 = 0;
  uint32_t yuv_ps2 = 0;
  uint32_t blit_vs_uv0 = 0;
  uint32_t blit_vs_uv1 = 0;
  uint32_t blit_vs_uv2 = 0;
  uint32_t blit_ps_untextured = 0;
  uint32_t blit_ps_textured = 0;
  uint32_t blit_ps_8bit = 0;
  uint32_t blit_ps_8bit_preset2 = 0;
  uint32_t blit_ps_8bit_screen = 0;
  uint32_t blit_ps_paletted = 0;
};

constexpr NativeShaderKind Classify2DShader(uint32_t ps_handle,
                                            const Known2DShaders& known) noexcept {
  if (ps_handle == 0u) {
    return NativeShaderKind::kUnknown;
  }
  if (ps_handle == known.yuv_ps1 || ps_handle == known.yuv_ps2) {
    return NativeShaderKind::kYuvVideo;
  }
  if (ps_handle == known.blit_ps_untextured) {
    return NativeShaderKind::kBlitUntextured;
  }
  if (ps_handle == known.blit_ps_textured) {
    return NativeShaderKind::kBlitTextured;
  }
  if (ps_handle == known.blit_ps_8bit || ps_handle == known.blit_ps_8bit_preset2) {
    return NativeShaderKind::kBlit8Bit;
  }
  if (ps_handle == known.blit_ps_8bit_screen) {
    return NativeShaderKind::kBlit8BitScreen;
  }
  if (ps_handle == known.blit_ps_paletted) {
    return NativeShaderKind::kBlitPaletted;
  }
  return NativeShaderKind::kUnknown;
}

struct Native2DVertex {
  float pos[3];
  float color[4];
  float uv0[2];
  float uv1[2];
};
static_assert(sizeof(Native2DVertex) == 44);

namespace detail {

inline uint32_t ReadBeU32(const uint8_t* p) noexcept {
  return (static_cast<uint32_t>(p[0]) << 24u) | (static_cast<uint32_t>(p[1]) << 16u) |
         (static_cast<uint32_t>(p[2]) << 8u) | static_cast<uint32_t>(p[3]);
}

inline float ReadBeF32(const uint8_t* p) noexcept {
  return std::bit_cast<float>(ReadBeU32(p));
}

inline void UnpackColorArgb(uint32_t argb, float out_rgba[4]) noexcept {
  constexpr float kInv255 = 1.0f / 255.0f;
  out_rgba[0] = static_cast<float>((argb >> 16u) & 0xFFu) * kInv255;
  out_rgba[1] = static_cast<float>((argb >> 8u) & 0xFFu) * kInv255;
  out_rgba[2] = static_cast<float>(argb & 0xFFu) * kInv255;
  out_rgba[3] = static_cast<float>((argb >> 24u) & 0xFFu) * kInv255;
}

inline Native2DVertex UnpackOneVertex(const uint8_t* src,
                                      uint32_t stride,
                                      bool is_yuv_ndc) noexcept {
  Native2DVertex v{};
  v.pos[0] = ReadBeF32(src + 0u);
  v.pos[1] = ReadBeF32(src + 4u);
  v.pos[2] = ReadBeF32(src + 8u);
  if (stride == 20u) {
    v.color[0] = 1.0f;
    v.color[1] = 1.0f;
    v.color[2] = 1.0f;
    v.color[3] = 1.0f;
    v.uv0[0] = ReadBeF32(src + 12u);
    v.uv0[1] = ReadBeF32(src + 16u);
    return v;
  }
  if (is_yuv_ndc) {
    v.color[0] = 1.0f;
    v.color[1] = 1.0f;
    v.color[2] = 1.0f;
    v.color[3] = 1.0f;
  } else {
    UnpackColorArgb(ReadBeU32(src + 12u), v.color);
  }
  if (stride >= 24u) {
    v.uv0[0] = ReadBeF32(src + 16u);
    v.uv0[1] = ReadBeF32(src + 20u);
  }
  if (stride == 32u) {
    v.uv1[0] = ReadBeF32(src + 24u);
    v.uv1[1] = ReadBeF32(src + 28u);
  }
  return v;
}

inline bool IsAllZeroBytes(const uint8_t* p, size_t len) noexcept {
  for (size_t i = 0; i < len; ++i) {
    if (p[i] != 0u) {
      return false;
    }
  }
  return true;
}

inline Native2DVertex InferRectFourthVertex(const Native2DVertex& v0,
                                            const Native2DVertex& v1,
                                            const Native2DVertex& v2) noexcept {
  Native2DVertex v3{};
  for (size_t i = 0; i < 3; ++i) {
    v3.pos[i] = v1.pos[i] + v2.pos[i] - v0.pos[i];
  }
  for (size_t i = 0; i < 4; ++i) {
    v3.color[i] = v1.color[i] + v2.color[i] - v0.color[i];
  }
  for (size_t i = 0; i < 2; ++i) {
    v3.uv0[i] = v1.uv0[i] + v2.uv0[i] - v0.uv0[i];
    v3.uv1[i] = v1.uv1[i] + v2.uv1[i] - v0.uv1[i];
  }
  return v3;
}

}  // namespace detail

// Unpacks big-endian guest vertices into TRIANGLELIST Native2DVertex entries appended to `out`.
// Returns count of vertices appended (0 on invalid/truncated input or all-zero pad quads).
inline size_t UnpackImmediateVertices(uint32_t prim_type,
                                      uint32_t vertex_count,
                                      uint32_t stride,
                                      const uint8_t* guest_be_bytes,
                                      size_t guest_byte_len,
                                      bool is_yuv_ndc,
                                      std::vector<Native2DVertex>& out) {
  if (guest_be_bytes == nullptr || vertex_count == 0u) {
    return 0u;
  }
  if (stride != 16u && stride != 20u && stride != 24u && stride != 32u) {
    return 0u;
  }
  const size_t stride_sz = static_cast<size_t>(stride);
  if (static_cast<size_t>(vertex_count) > guest_byte_len / stride_sz) {
    return 0u;
  }

  const size_t start_size = out.size();
  switch (prim_type) {
    case kPrimTriangleList: {
      const uint32_t tri_count = vertex_count / 3u;
      if (tri_count == 0u) {
        return 0u;
      }
      out.reserve(start_size + static_cast<size_t>(tri_count) * 3u);
      for (uint32_t i = 0u; i < tri_count * 3u; ++i) {
        out.push_back(detail::UnpackOneVertex(
            guest_be_bytes + static_cast<size_t>(i) * stride_sz, stride, is_yuv_ndc));
      }
      break;
    }
    case kPrimTriangleStrip: {
      if (vertex_count < 3u) {
        return 0u;
      }
      const uint32_t tri_count = vertex_count - 2u;
      out.reserve(start_size + static_cast<size_t>(tri_count) * 3u);
      for (uint32_t i = 0u; i < tri_count; ++i) {
        const Native2DVertex v0 = detail::UnpackOneVertex(
            guest_be_bytes + static_cast<size_t>(i) * stride_sz, stride, is_yuv_ndc);
        const Native2DVertex v1 = detail::UnpackOneVertex(
            guest_be_bytes + static_cast<size_t>(i + 1u) * stride_sz, stride, is_yuv_ndc);
        const Native2DVertex v2 = detail::UnpackOneVertex(
            guest_be_bytes + static_cast<size_t>(i + 2u) * stride_sz, stride, is_yuv_ndc);
        if ((i & 1u) == 0u) {
          out.push_back(v0);
          out.push_back(v1);
          out.push_back(v2);
        } else {
          out.push_back(v1);
          out.push_back(v0);
          out.push_back(v2);
        }
      }
      break;
    }
    case kPrimRectList: {
      const uint32_t rect_count = vertex_count / 3u;
      if (rect_count == 0u) {
        return 0u;
      }
      out.reserve(start_size + static_cast<size_t>(rect_count) * 6u);
      for (uint32_t r = 0u; r < rect_count; ++r) {
        const uint8_t* base = guest_be_bytes + static_cast<size_t>(r) * 3u * stride_sz;
        const Native2DVertex v0 = detail::UnpackOneVertex(base, stride, is_yuv_ndc);
        const Native2DVertex v1 = detail::UnpackOneVertex(base + stride_sz, stride, is_yuv_ndc);
        const Native2DVertex v2 =
            detail::UnpackOneVertex(base + 2u * stride_sz, stride, is_yuv_ndc);
        const Native2DVertex v3 = detail::InferRectFourthVertex(v0, v1, v2);
        out.push_back(v0);
        out.push_back(v1);
        out.push_back(v2);
        out.push_back(v1);
        out.push_back(v3);
        out.push_back(v2);
      }
      break;
    }
    case kPrimQuadList: {
      const uint32_t quad_count = vertex_count / 4u;
      if (quad_count == 0u) {
        return 0u;
      }
      const size_t quad_bytes = 4u * stride_sz;
      out.reserve(start_size + static_cast<size_t>(quad_count) * 6u);
      for (uint32_t q = 0u; q < quad_count; ++q) {
        const uint8_t* base = guest_be_bytes + static_cast<size_t>(q) * quad_bytes;
        // D3dSpriteBatch pads trailing vertex slots with all-zero quads; skip without emitting.
        if (detail::IsAllZeroBytes(base, quad_bytes)) {
          continue;
        }
        const Native2DVertex v0 = detail::UnpackOneVertex(base, stride, is_yuv_ndc);
        const Native2DVertex v1 = detail::UnpackOneVertex(base + stride_sz, stride, is_yuv_ndc);
        const Native2DVertex v2 =
            detail::UnpackOneVertex(base + 2u * stride_sz, stride, is_yuv_ndc);
        const Native2DVertex v3 =
            detail::UnpackOneVertex(base + 3u * stride_sz, stride, is_yuv_ndc);
        out.push_back(v0);
        out.push_back(v1);
        out.push_back(v2);
        out.push_back(v0);
        out.push_back(v2);
        out.push_back(v3);
      }
      break;
    }
    default:
      return 0u;
  }
  return out.size() - start_size;
}

struct NativeBlendKey {
  bool enable_blend = false;
  uint8_t color_src = 1;
  uint8_t color_dst = 0;
  uint8_t color_op = 0;
  uint8_t alpha_src = 1;
  uint8_t alpha_dst = 0;
  uint8_t alpha_op = 0;
  uint8_t write_mask = 0x0Fu;
  constexpr bool operator==(const NativeBlendKey&) const noexcept = default;
};

// Decodes D3dDevice blend_and_present_flags (bit 31 = blend enable, bit 30 = separate alpha),
// Xenos RB_BLENDCONTROL0, and RB_COLOR_MASK RT0 nibble.
constexpr NativeBlendKey DecodeBlendState(uint32_t blend_and_present_flags,
                                          uint32_t rb_blendcontrol0,
                                          uint32_t rb_color_mask) noexcept {
  NativeBlendKey key;
  key.write_mask = static_cast<uint8_t>(rb_color_mask & 0x0Fu);
  key.enable_blend = (blend_and_present_flags & 0x80000000u) != 0u;
  if (!key.enable_blend) {
    return key;
  }

  key.color_src = static_cast<uint8_t>(rb_blendcontrol0 & 0x1Fu);
  key.color_op = static_cast<uint8_t>((rb_blendcontrol0 >> 5u) & 0x07u);
  key.color_dst = static_cast<uint8_t>((rb_blendcontrol0 >> 8u) & 0x1Fu);

  const bool separate_alpha = (blend_and_present_flags & 0x40000000u) != 0u;
  if (separate_alpha) {
    key.alpha_src = static_cast<uint8_t>((rb_blendcontrol0 >> 16u) & 0x1Fu);
    key.alpha_op = static_cast<uint8_t>((rb_blendcontrol0 >> 21u) & 0x07u);
    key.alpha_dst = static_cast<uint8_t>((rb_blendcontrol0 >> 24u) & 0x1Fu);
  } else {
    key.alpha_src = key.color_src;
    key.alpha_op = key.color_op;
    key.alpha_dst = key.color_dst;
  }
  return key;
}

struct NativeSamplerKey {
  uint8_t clamp_u = 2;      // Xenos ClampMode (2 = clamp-to-edge, 0 = repeat/wrap)
  uint8_t clamp_v = 2;
  uint8_t clamp_w = 2;
  uint8_t mag_linear = 1;   // 1 = linear, 0 = point
  uint8_t min_linear = 1;   // 1 = linear, 0 = point
  uint8_t mip_filter = 2;   // Xenos TextureFilter: 0 = kPoint, 1 = kLinear, 2 = kBaseMap
  uint8_t aniso_filter = 0; // Xenos AnisoFilter: 0 = kDisabled, 1 = 1x .. 5 = 16x
  uint8_t min_lod = 0;      // 0..15
  uint8_t max_lod = 15;     // 0..15
  constexpr bool operator==(const NativeSamplerKey&) const noexcept = default;
};

// Xenos TextureFetch dword_0: clamp_x bits 10..12, clamp_y bits 13..15, clamp_z bits 16..18.
// Xenos TextureFetch dword_3: mag_filter bits 19..20 (1=linear, 0=point), min_filter bits 21..22,
//                             mip_filter bits 23..24 (0=point, 1=linear, 2=base_map),
//                             aniso_filter bits 25..27 (0=disabled, 1=1x..5=16x).
// Xenos TextureFetch dword_4: mip_min_level bits 2..5, mip_max_level bits 6..9.
constexpr NativeSamplerKey DecodeSamplerKey(uint32_t fetch_dword0,
                                            uint32_t fetch_dword3,
                                            uint32_t fetch_dword4 = 0u,
                                            bool allow_mips = true) noexcept {
  NativeSamplerKey key;
  key.clamp_u = static_cast<uint8_t>((fetch_dword0 >> 10u) & 0x07u);
  key.clamp_v = static_cast<uint8_t>((fetch_dword0 >> 13u) & 0x07u);
  key.clamp_w = static_cast<uint8_t>((fetch_dword0 >> 16u) & 0x07u);
  const uint32_t mag_filter = (fetch_dword3 >> 19u) & 0x03u;
  const uint32_t min_filter = (fetch_dword3 >> 21u) & 0x03u;
  key.mag_linear = (mag_filter == 1u) ? 1u : 0u;
  key.min_linear = (min_filter == 1u) ? 1u : 0u;

  if (!allow_mips) {
    key.mip_filter = 2u;
    key.aniso_filter = 0u;
    key.min_lod = 0u;
    key.max_lod = 0u;
    return key;
  }

  const uint32_t raw_mip = (fetch_dword3 >> 23u) & 0x03u;
  key.mip_filter = (raw_mip <= 2u) ? static_cast<uint8_t>(raw_mip) : 2u;

  const uint32_t raw_aniso = (fetch_dword3 >> 25u) & 0x07u;
  key.aniso_filter = (raw_aniso <= 5u) ? static_cast<uint8_t>(raw_aniso) : 0u;

  const uint8_t min_lod = static_cast<uint8_t>((fetch_dword4 >> 2u) & 0x0Fu);
  const uint8_t max_lod = static_cast<uint8_t>((fetch_dword4 >> 6u) & 0x0Fu);
  key.min_lod = min_lod;
  key.max_lod = (max_lod >= min_lod) ? max_lod : min_lod;
  return key;
}

// Xenos TextureFetch dword_3: swizzle is 12 bits starting at bit 1 (4 x 3-bit channels X/Y/Z/W).
// Values: 0=R, 1=G, 2=B, 3=A, 4=0.0, 5=1.0 (clamp >= 6 to 5).
constexpr uint8_t DecodeSwizzleChannel(uint32_t fetch_dword3, uint32_t channel_idx) noexcept {
  if (channel_idx >= 4u) {
    return 5u;
  }
  const uint32_t shift = 1u + channel_idx * 3u;
  const uint8_t sel = static_cast<uint8_t>((fetch_dword3 >> shift) & 0x07u);
  return sel >= 6u ? 5u : sel;
}

struct TextureUploadCmd {
  struct MipSliceDesc {
    uint32_t width = 0;
    uint32_t height = 0;
    uint32_t depth_or_layers = 1;
    uint32_t row_pitch_bytes = 0;
    uint32_t slice_pitch_bytes = 0;
    uint32_t data_offset = 0;
  };

  uint64_t key = 0;
  uint32_t width = 0;
  uint32_t height = 0;
  uint32_t row_pitch_bytes = 0;
  NativeTextureFormat format = NativeTextureFormat::kUnknown;
  std::vector<uint8_t> pixels;
  NativeTextureDimension dimension = NativeTextureDimension::k2D;
  uint32_t depth_or_layers = 1;
  uint32_t slice_pitch_bytes = 0;
  uint32_t phys_addr = 0;
  uint32_t mip_count = 1;
  uint32_t mip_phys_addr = 0;
  std::vector<MipSliceDesc> mips;
};

// Merges incoming uploads into pending, replacing matching keys with newer payloads while
// preserving untouched earlier keys and insertion order.
inline void CoalesceTextureUploads(std::vector<TextureUploadCmd>& pending,
                                   std::vector<TextureUploadCmd>&& incoming) {
  if (incoming.empty()) {
    return;
  }
  if (pending.size() + incoming.size() > 16u) {
    std::unordered_map<uint64_t, size_t> index;
    index.reserve(pending.size() + incoming.size());
    for (size_t i = 0u; i < pending.size(); ++i) {
      index.emplace(pending[i].key, i);
    }
    for (TextureUploadCmd& cmd : incoming) {
      auto [it, inserted] = index.emplace(cmd.key, pending.size());
      if (inserted) {
        pending.push_back(std::move(cmd));
      } else {
        pending[it->second] = std::move(cmd);
      }
    }
    incoming.clear();
    return;
  }
  for (TextureUploadCmd& cmd : incoming) {
    bool updated = false;
    for (TextureUploadCmd& existing : pending) {
      if (existing.key == cmd.key) {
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

struct ClearCmd {
  uint32_t flags = 0;
  float color[4] = {0.0f, 0.0f, 0.0f, 1.0f};
  float depth = 1.0f;
  uint32_t stencil = 0;
  bool has_rect = false;
  int32_t rect[4] = {0, 0, 0, 0};
};

struct SetRenderTargetCmd {
  uint32_t rt_guest_addr = 0;
  uint32_t width = 1280;
  uint32_t height = 720;
  bool is_main_rt = true;
  NativeTextureFormat format = NativeTextureFormat::kR8G8B8A8Unorm;
  bool has_color_target = true;
  uint16_t offscreen_scale_pct = 100u;
};

struct SetDepthStencilCmd {
  uint32_t ds_guest_addr = 0;
  uint32_t width = 1280;
  uint32_t height = 720;
  bool is_main_ds = true;
  bool enabled = true;
  uint16_t offscreen_scale_pct = 100u;
};

struct EvictResourceCmd {
  enum class Kind : uint8_t {
    kTextureAddr,
    kRtAddr,
    kVertexBufPhys,
    kIndexBufPhys,
    kShaderHandle,
  };
  Kind kind = Kind::kTextureAddr;
  uint32_t addr_or_handle = 0;
  bool run_before_copy = false;
};

// Appends incoming eviction commands in FIFO order without dropping prior entries.
inline void AppendEvictions(std::vector<EvictResourceCmd>& pending,
                            std::vector<EvictResourceCmd>&& incoming) {
  if (incoming.empty()) {
    return;
  }
  pending.insert(pending.end(), incoming.begin(), incoming.end());
  incoming.clear();
}

struct ResolveCmd {
  uint32_t dest_tex_addr = 0;
  uint32_t dest_w = 0;
  uint32_t dest_h = 0;
  uint32_t src_rt_w = 1280u;
  uint32_t src_rt_h = 720u;
  bool has_src_rect = false;
  int32_t src_rect[4] = {0, 0, 0, 0};
  bool has_dest_point = false;
  int32_t dest_point[2] = {0, 0};
  bool is_depth = false;
  uint32_t clear_flags = 0;
  float clear_color[4] = {};
  float clear_depth = 1.0f;
  uint32_t clear_stencil = 0;
  uint16_t offscreen_scale_pct = 100u;
};

struct Draw2DCmd {
  NativeShaderKind shader_kind = NativeShaderKind::kUnknown;
  NativeBlendKey blend_key{};
  uint32_t first_vertex = 0;
  uint32_t vertex_count = 0;
  float mvp_rows[16] = {};
  float uv_scale[4] = {1.0f, 1.0f, 0.0f, 0.0f};
  float alpha_test[4] = {0.0f, 7.0f, 0.0f, 0.0f};
  uint32_t mode_flags[4] = {0, 0, 0, 0};
  uint64_t tex_keys[3] = {0, 0, 0};
  uint32_t tex_rt_aliases[3] = {0, 0, 0};
  NativeSamplerKey samplers[3]{};
  uint32_t swizzles[3][4] = {{0, 1, 2, 3}, {0, 1, 2, 3}, {0, 1, 2, 3}};
  uint32_t guest_rt_w = 1280;
  uint32_t guest_rt_h = 720;
  float viewport[6] = {0.0f, 0.0f, 1280.0f, 720.0f, 0.0f, 1.0f};
  bool scissor_enabled = false;
  int32_t scissor[4] = {0, 0, 1280, 720};
  float blend_factor[4] = {1.0f, 1.0f, 1.0f, 1.0f};
};

enum class NativeCmdType : uint8_t {
  kClear = 0,
  kSetRt,
  kResolve,
  kDraw2D,
  kSetDs,
  kDraw3D,
  kEvict,
};

struct NativeCmdEntry {
  NativeCmdType type = NativeCmdType::kClear;
  uint32_t index = 0;
};

struct NativeFrameCommands {
  std::vector<Native2DVertex> vertices;
  std::vector<ClearCmd> clears;
  std::vector<SetRenderTargetCmd> set_rts;
  std::vector<SetDepthStencilCmd> set_ds;
  std::vector<ResolveCmd> resolves;
  std::vector<Draw2DCmd> draws;
  std::vector<EvictResourceCmd> evictions;
  std::vector<NativeCmdEntry> order;
  uint32_t front_buffer_addr = 0u;

  void Clear() {
    vertices.clear();
    clears.clear();
    set_rts.clear();
    set_ds.clear();
    resolves.clear();
    draws.clear();
    evictions.clear();
    order.clear();
    front_buffer_addr = 0u;
  }
  bool Empty() const noexcept { return order.empty(); }
};

enum class NativePostEffect : uint8_t {
  kNone = 0,
  kFxaa = 1,
  kFxaaExtreme = 2,
};

constexpr NativePostEffect ParseSwapPostEffect(std::string_view value) noexcept {
  if (value == "fxaa") {
    return NativePostEffect::kFxaa;
  }
  if (value == "fxaa_extreme") {
    return NativePostEffect::kFxaaExtreme;
  }
  return NativePostEffect::kNone;
}

inline constexpr uint32_t kXboxGammaRampBytes = 1536u;

// Fills a 256x1 RGBA16_UNORM texture buffer with an identity ramp (R=G=B=round(i*65535/255), A=65535).
inline void FillIdentityXboxGammaLutRgba16(uint16_t out_rgba16[256u * 4u]) noexcept {
  if (out_rgba16 == nullptr) {
    return;
  }
  for (uint32_t i = 0u; i < 256u; ++i) {
    const uint16_t v = static_cast<uint16_t>((i * 65535u + 127u) / 255u);
    const size_t dst = static_cast<size_t>(i) * 4u;
    out_rgba16[dst + 0u] = v;
    out_rgba16[dst + 1u] = v;
    out_rgba16[dst + 2u] = v;
    out_rgba16[dst + 3u] = 65535u;
  }
}

// Decodes a 1536-byte big-endian planar Xbox 360 display gamma ramp (256 u16 R @ +0, G @ +512,
// B @ +1024) matching sub_82761560 (DC_LUT_30_COLOR: top 10 bits be16 >> 6) into a 256x1
// RGBA16_UNORM LUT. On null or byte_len < 1536, fills identity and returns false.
inline bool DecodeXbox360GammaRampToRgba16Unorm(const uint8_t* ramp_be,
                                                size_t byte_len,
                                                uint16_t out_rgba16[256u * 4u]) noexcept {
  if (out_rgba16 == nullptr) {
    return false;
  }
  if (ramp_be == nullptr || byte_len < kXboxGammaRampBytes) {
    FillIdentityXboxGammaLutRgba16(out_rgba16);
    return false;
  }
  for (uint32_t i = 0u; i < 256u; ++i) {
    const size_t off = static_cast<size_t>(i) * 2u;
    const uint16_t r_be = static_cast<uint16_t>((static_cast<uint16_t>(ramp_be[off]) << 8u) |
                                                static_cast<uint16_t>(ramp_be[off + 1u]));
    const uint16_t g_be =
        static_cast<uint16_t>((static_cast<uint16_t>(ramp_be[512u + off]) << 8u) |
                              static_cast<uint16_t>(ramp_be[512u + off + 1u]));
    const uint16_t b_be =
        static_cast<uint16_t>((static_cast<uint16_t>(ramp_be[1024u + off]) << 8u) |
                              static_cast<uint16_t>(ramp_be[1024u + off + 1u]));
    const uint32_t r10 = static_cast<uint32_t>(r_be >> 6u);
    const uint32_t g10 = static_cast<uint32_t>(g_be >> 6u);
    const uint32_t b10 = static_cast<uint32_t>(b_be >> 6u);
    const size_t dst = static_cast<size_t>(i) * 4u;
    out_rgba16[dst + 0u] = static_cast<uint16_t>((r10 * 65535u + 511u) / 1023u);
    out_rgba16[dst + 1u] = static_cast<uint16_t>((g10 * 65535u + 511u) / 1023u);
    out_rgba16[dst + 2u] = static_cast<uint16_t>((b10 * 65535u + 511u) / 1023u);
    out_rgba16[dst + 3u] = 65535u;
  }
  return true;
}

// Packs tightly or row-padded RGBA8 pixels into tightly packed R8G8B8X8 pixels (alpha forced to
// 0xFF) matching rex::gpu::CapturedFrame. Leaves `out_rgbx` untouched on failure.
inline bool PackRgba8ToRgbx8(const uint8_t* src,
                             uint32_t src_row_pitch,
                             uint32_t width,
                             uint32_t height,
                             std::vector<uint8_t>& out_rgbx) {
  if (src == nullptr || width == 0u || height == 0u) {
    return false;
  }
  const uint64_t row_bytes = static_cast<uint64_t>(width) * 4ull;
  if (static_cast<uint64_t>(src_row_pitch) < row_bytes) {
    return false;
  }
  const uint64_t max_u64 = std::numeric_limits<uint64_t>::max();
  if (static_cast<uint64_t>(height) > max_u64 / row_bytes) {
    return false;
  }
  const uint64_t total_bytes = row_bytes * static_cast<uint64_t>(height);
  const uint64_t max_size = static_cast<uint64_t>(std::numeric_limits<size_t>::max());
  if (total_bytes > max_size) {
    return false;
  }
  if (static_cast<uint64_t>(height) > max_size / static_cast<uint64_t>(src_row_pitch)) {
    return false;
  }

  const size_t dst_row_bytes = static_cast<size_t>(row_bytes);
  const size_t pitch = static_cast<size_t>(src_row_pitch);
  out_rgbx.resize(static_cast<size_t>(total_bytes));
  for (uint32_t y = 0u; y < height; ++y) {
    const uint8_t* src_row = src + static_cast<size_t>(y) * pitch;
    uint8_t* dst_row = out_rgbx.data() + static_cast<size_t>(y) * dst_row_bytes;
    std::memcpy(dst_row, src_row, dst_row_bytes);
    for (uint32_t x = 0u; x < width; ++x) {
      dst_row[static_cast<size_t>(x) * 4u + 3u] = 0xFFu;
    }
  }
  return true;
}

struct ScaledRect {
  int32_t x = 0;
  int32_t y = 0;
  int32_t w = 0;
  int32_t h = 0;
  constexpr bool operator==(const ScaledRect&) const noexcept = default;
};

// Scales full-screen RT/depth aliases (>= 1280x720) to the native render resolution; preserves
// smaller offscreen RTs at their exact guest dimensions unless an explicit offscreen_scale_pct
// (e.g. 50% low-spec reflections/shadows or 200% sharp shadows) is active for targets >= 32x32.
constexpr void ComputeScaledAliasDims(uint32_t guest_w,
                                      uint32_t guest_h,
                                      uint32_t render_w,
                                      uint32_t render_h,
                                      uint32_t& out_w,
                                      uint32_t& out_h,
                                      uint32_t offscreen_scale_pct = 100u) noexcept {
  if (guest_w >= 1280u && guest_h >= 720u && render_w > 0u && render_h > 0u) {
    out_w = render_w;
    out_h = render_h;
    return;
  }
  if (offscreen_scale_pct != 100u && offscreen_scale_pct > 0u && guest_w >= 32u &&
      guest_h >= 32u) {
    const uint32_t pct = std::clamp<uint32_t>(offscreen_scale_pct, 25u, 400u);
    uint32_t w = (guest_w * pct + 50u) / 100u;
    uint32_t h = (guest_h * pct + 50u) / 100u;
    w = (w + 1u) & ~1u;
    h = (h + 1u) & ~1u;
    out_w = std::clamp<uint32_t>(w, 16u, 8192u);
    out_h = std::clamp<uint32_t>(h, 16u, 8192u);
    return;
  }
  out_w = guest_w;
  out_h = guest_h;
}

// Computes a clamped destination rectangle in scaled alias pixels for a D3DDevice_Resolve command.
constexpr ScaledRect ComputeScaledResolveDestRect(uint32_t guest_w,
                                                  uint32_t guest_h,
                                                  uint32_t alias_w,
                                                  uint32_t alias_h,
                                                  bool has_src_rect,
                                                  const int32_t src_rect[4],
                                                  bool has_dest_point,
                                                  const int32_t dest_point[2]) noexcept {
  constexpr uint32_t kMaxI32 = static_cast<uint32_t>(std::numeric_limits<int32_t>::max());
  if (alias_w == 0u || alias_h == 0u || alias_w > kMaxI32 || alias_h > kMaxI32) {
    return {};
  }
  if (!has_src_rect && !has_dest_point) {
    return ScaledRect{0, 0, static_cast<int32_t>(alias_w), static_cast<int32_t>(alias_h)};
  }
  const int64_t eff_gw = static_cast<int64_t>(guest_w > 0u ? guest_w : alias_w);
  const int64_t eff_gh = static_cast<int64_t>(guest_h > 0u ? guest_h : alias_h);
  const int64_t gx0 = std::clamp<int64_t>(
      (has_dest_point && dest_point != nullptr) ? static_cast<int64_t>(dest_point[0]) : 0, 0,
      eff_gw);
  const int64_t gy0 = std::clamp<int64_t>(
      (has_dest_point && dest_point != nullptr) ? static_cast<int64_t>(dest_point[1]) : 0, 0,
      eff_gh);
  const int64_t rem_gw = eff_gw - gx0;
  const int64_t rem_gh = eff_gh - gy0;
  int64_t gw = rem_gw;
  int64_t gh = rem_gh;
  if (has_src_rect && src_rect != nullptr) {
    gw = std::clamp<int64_t>(static_cast<int64_t>(src_rect[2]) - static_cast<int64_t>(src_rect[0]),
                             0, rem_gw);
    gh = std::clamp<int64_t>(static_cast<int64_t>(src_rect[3]) - static_cast<int64_t>(src_rect[1]),
                             0, rem_gh);
  }
  if (gw <= 0 || gh <= 0) {
    return {};
  }
  const uint64_t ux0 = static_cast<uint64_t>(gx0);
  const uint64_t uy0 = static_cast<uint64_t>(gy0);
  const uint64_t ux1 = static_cast<uint64_t>(gx0 + gw);
  const uint64_t uy1 = static_cast<uint64_t>(gy0 + gh);
  const uint64_t uden_w = static_cast<uint64_t>(eff_gw);
  const uint64_t uden_h = static_cast<uint64_t>(eff_gh);
  const uint64_t unum_w = static_cast<uint64_t>(alias_w);
  const uint64_t unum_h = static_cast<uint64_t>(alias_h);
  const auto scale_coord = [](uint64_t v, uint64_t num, uint64_t den) noexcept -> int32_t {
    const uint64_t scaled = (v * num + (den / 2ull)) / den;
    return static_cast<int32_t>(std::min<uint64_t>(scaled, num));
  };
  const int32_t ax0 = scale_coord(ux0, unum_w, uden_w);
  const int32_t ay0 = scale_coord(uy0, unum_h, uden_h);
  const int32_t ax1 = scale_coord(ux1, unum_w, uden_w);
  const int32_t ay1 = scale_coord(uy1, unum_h, uden_h);
  if (ax1 <= ax0 || ay1 <= ay0) {
    return {};
  }
  return ScaledRect{ax0, ay0, ax1 - ax0, ay1 - ay0};
}

// Decodes guest texture or render/depth surface dimensions from Xenos fetch words, falling back
// to (fallback_w, fallback_h) when fetch_size holds the standalone D3DSurface sentinel.
constexpr void ResolveGuestSurfaceDims(uint32_t fetch_size,
                                       uint32_t fetch5,
                                       uint32_t fallback_w,
                                       uint32_t fallback_h,
                                       uint32_t& out_w,
                                       uint32_t& out_h,
                                       uint32_t* out_d = nullptr) noexcept {
  if (fetch_size == kGuestSurfaceSentinelSize && fallback_w > 0u && fallback_h > 0u) {
    out_w = fallback_w;
    out_h = fallback_h;
    if (out_d != nullptr) {
      *out_d = 1u;
    }
    return;
  }
  const uint32_t dim_bits = fetch5 & kTexFetch5DimMask;
  if (dim_bits == kTexFetch5Dim3D) {
    out_w = (fetch_size & 0x7FFu) + 1u;
    out_h = ((fetch_size >> 11u) & 0x7FFu) + 1u;
    if (out_d != nullptr) {
      *out_d = ((fetch_size >> 22u) & 0x3FFu) + 1u;
    }
  } else if (dim_bits == kTexFetch5DimCube) {
    out_w = (fetch_size & 0x1FFFu) + 1u;
    out_h = ((fetch_size >> 13u) & 0x1FFFu) + 1u;
    if (out_d != nullptr) {
      *out_d = 6u;
    }
  } else {
    out_w = (fetch_size & 0x1FFFu) + 1u;
    out_h = ((fetch_size >> 13u) & 0x1FFFu) + 1u;
    if (out_d != nullptr) {
      *out_d = 1u;
    }
  }
}

}  // namespace doa4::native_render
