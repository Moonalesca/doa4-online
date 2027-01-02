// Persistent Tier 2 graphics pipeline recipe manifest ('D4PM') and pure policy helpers.
// Standalone C++23 module with zero SDL or SDK dependencies; POSIX-testable.
// No C++14 digit separators are used in this file.
#pragma once

#include <algorithm>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <filesystem>
#include <string_view>
#include <vector>

#include "render/doa4_native_3d.h"
#include "render/doa4_native_config.h"
#include "render/doa4_native_shader_cache.h"

namespace doa4::native_render {

struct Tier2DepthStencilKey {
  bool enable_depth_test = false;
  bool enable_depth_write = false;
  uint8_t depth_func = 7u;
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
  bool operator==(const Tier2DepthStencilKey&) const noexcept = default;
};

struct Tier2RasterizerKey {
  uint8_t cull_mode = 0u;
  bool front_face_cw = false;
  bool fill_wireframe = false;
  bool enable_depth_bias = false;
  uint32_t depth_bias_constant_bits = 0u;
  uint32_t slope_scale_depth_bias_bits = 0u;
  bool enable_depth_clip = true;
  bool operator==(const Tier2RasterizerKey&) const noexcept = default;
};

enum class PipelineShaderSource : uint8_t {
  kDiskCache = 0u,
  kDummyDepth = 1u,
  kTier1Override = 2u,
};

struct Tier2PipelineContentKey {
  PipelineShaderSource vs_source = PipelineShaderSource::kDiskCache;
  Sha256Digest vs_key{};  // variant_key for kDiskCache, ucode_hash for kTier1Override
  PipelineShaderSource ps_source = PipelineShaderSource::kDiskCache;
  Sha256Digest ps_key{};  // variant_key for kDiskCache, ucode_hash for kTier1Override, zero for kDummyDepth
  int32_t color_fmt = 0;
  bool has_color = false;
  int32_t depth_fmt = 0;
  bool has_depth = false;
  NativeBlendKey blend_key{};
  Tier2DepthStencilKey ds_key{};
  Tier2RasterizerKey rast_key{};
  NativePrimTopology topology = NativePrimTopology::kTriangleList;
  uint8_t slope_bias_scale = 1u;
  uint8_t main_depth_kind = 0u;
  bool operator==(const Tier2PipelineContentKey&) const noexcept = default;
};

struct Tier2PipelineContentKeyHash {
  size_t operator()(const Tier2PipelineContentKey& k) const noexcept;
};

inline constexpr uint32_t kPipelineManifestMagic = 0x4D503444u;  // 'D4PM' little-endian bytes.
inline constexpr uint32_t kPipelineManifestFormatVersion = 1u;
inline constexpr uint32_t kPipelineManifestHeaderBytes = 24u;
inline constexpr uint32_t kPipelineManifestRecordBytes = 108u;
inline constexpr size_t kMaxPipelineManifestEntries = 4096u;
inline constexpr uint32_t kMaxPipelineManifestFileBytes = 4u * 1024u * 1024u;
inline constexpr size_t kPipelineManifestFlushEntryThreshold = 32u;
inline constexpr uint64_t kPipelineManifestFlushIntervalMs = 15000u;

constexpr bool ShouldFlushPipelineManifest(bool dirty,
                                           size_t new_entries_since_flush,
                                           uint64_t elapsed_ms) noexcept {
  return dirty && (new_entries_since_flush >= kPipelineManifestFlushEntryThreshold ||
                   elapsed_ms >= kPipelineManifestFlushIntervalMs);
}

constexpr std::string_view PipelineManifestFilename(ShaderFormatKind format) noexcept {
  switch (format) {
    case ShaderFormatKind::kDxbc:
      return "pipelines_dxbc.bin";
    case ShaderFormatKind::kSpirv:
      return "pipelines_spv.bin";
    case ShaderFormatKind::kMsl:
      return "pipelines_msl.bin";
  }
  return "";
}

constexpr bool SupportsParallelPipelineCreation(bool is_d3d12,
                                                ShaderFormatKind format) noexcept {
  return (is_d3d12 && format == ShaderFormatKind::kDxbc) ||
         (format == ShaderFormatKind::kSpirv);
}

// Validates enum and range invariants of a Tier2PipelineContentKey before persistence.
bool IsValidTier2PipelineContentKey(const Tier2PipelineContentKey& in) noexcept;

// Canonicalizes inactive fields of a Tier2PipelineContentKey identically to
// SavePipelineManifest/LoadPipelineManifest so runtime keys always equal manifest-loaded keys.
Tier2PipelineContentKey CanonicalizeTier2PipelineContentKey(
    const Tier2PipelineContentKey& in) noexcept;

// Loads, validates, zero-normalizes, and deduplicates a persistent D4PM pipeline manifest.
// Always clears out_entries on entry and on any validation or I/O failure.
bool LoadPipelineManifest(const std::filesystem::path& path,
                          std::vector<Tier2PipelineContentKey>& out_entries);

// Atomically persists deduplicated, normalized pipeline manifest entries (capped at
// kMaxPipelineManifestEntries). Returns false on empty path, invalid entry fields, or I/O error.
bool SavePipelineManifest(const std::filesystem::path& path,
                          const std::vector<Tier2PipelineContentKey>& entries);

// Normalizes +0.0f and -0.0f to 0u while preserving exact IEEE-754 bit patterns for non-zero
// depth-bias floats so pipeline keys never split on signed zero.
inline uint32_t CanonicalDepthBiasFloatBits(float v) noexcept {
  if (v == 0.0f) {
    return 0u;
  }
  return std::bit_cast<uint32_t>(v);
}

// Computes the integer upscaling multiplier [1..8] applied to slope-scaled depth bias when the
// native depth buffer is larger than the guest depth dimensions.
constexpr uint8_t ComputeDepthBiasSlopeScale(bool enable_depth_bias,
                                             bool has_depth,
                                             uint32_t depth_w,
                                             uint32_t depth_h,
                                             uint32_t depth_guest_w,
                                             uint32_t depth_guest_h) noexcept {
  if (!enable_depth_bias || !has_depth) {
    return 1u;
  }
  if (depth_w <= depth_guest_w && depth_h <= depth_guest_h) {
    return 1u;
  }
  const uint32_t gw = (depth_guest_w > 0u) ? depth_guest_w : 1u;
  const uint32_t gh = (depth_guest_h > 0u) ? depth_guest_h : 1u;
  const uint32_t sx = depth_w / gw;
  const uint32_t sy = depth_h / gh;
  const uint32_t m = (sx >= sy) ? sx : sy;
  return static_cast<uint8_t>(std::clamp<uint32_t>(m, 1u, 8u));
}

struct Tier2PipelineTargetInfo {
  bool has_color = false;
  int32_t color_fmt = 0;
  bool has_depth = false;
  int32_t depth_fmt = 0;
  uint32_t depth_w = 0u;
  uint32_t depth_h = 0u;
  uint32_t depth_guest_w = 1280u;
  uint32_t depth_guest_h = 720u;
  constexpr bool operator==(const Tier2PipelineTargetInfo&) const noexcept = default;
};

struct Tier2PipelineState {
  int32_t color_fmt = 0;
  bool has_color = false;
  int32_t depth_fmt = 0;
  bool has_depth = false;
  NativeBlendKey blend_key{};
  Tier2DepthStencilKey ds_key{};
  Tier2RasterizerKey rast_key{};
  NativePrimTopology topology = NativePrimTopology::kTriangleList;
  uint8_t slope_bias_scale = 1u;
  bool operator==(const Tier2PipelineState&) const noexcept = default;
};

// Shared pure pipeline-state normalizer used identically by PrecompileFramePipelines and
// ExecuteFrame's kDraw3D execution path so pre-scan and draw loop can never diverge.
inline Tier2PipelineState BuildTier2PipelineState(const Draw3DCmd& draw,
                                                  const Tier2PipelineTargetInfo& target) noexcept {
  Tier2PipelineState state{};
  state.has_color = target.has_color;
  state.color_fmt = target.has_color ? target.color_fmt : 0;
  state.has_depth = target.has_depth;
  state.depth_fmt = target.has_depth ? target.depth_fmt : 0;
  state.blend_key = target.has_color ? draw.blend_key : NativeBlendKey{};
  if (target.has_depth) {
    state.ds_key.enable_depth_test = draw.ds_key.enable_depth_test;
    state.ds_key.enable_depth_write = draw.ds_key.enable_depth_write;
    state.ds_key.depth_func = draw.ds_key.depth_func;
    state.ds_key.enable_stencil_test = draw.ds_key.enable_stencil_test;
    state.ds_key.front_stencil_func = draw.ds_key.front_stencil_func;
    state.ds_key.front_fail_op = draw.ds_key.front_fail_op;
    state.ds_key.front_pass_op = draw.ds_key.front_pass_op;
    state.ds_key.front_depth_fail_op = draw.ds_key.front_depth_fail_op;
    state.ds_key.back_stencil_func = draw.ds_key.back_stencil_func;
    state.ds_key.back_fail_op = draw.ds_key.back_fail_op;
    state.ds_key.back_pass_op = draw.ds_key.back_pass_op;
    state.ds_key.back_depth_fail_op = draw.ds_key.back_depth_fail_op;
    state.ds_key.stencil_compare_mask = draw.ds_key.stencil_compare_mask;
    state.ds_key.stencil_write_mask = draw.ds_key.stencil_write_mask;
  }
  state.rast_key.cull_mode = draw.raster_key.cull_mode;
  state.rast_key.front_face_cw = draw.raster_key.front_face_cw;
  state.rast_key.fill_wireframe = draw.raster_key.fill_wireframe;
  state.rast_key.enable_depth_bias = draw.raster_key.enable_depth_bias;
  state.rast_key.depth_bias_constant_bits =
      draw.raster_key.enable_depth_bias
          ? CanonicalDepthBiasFloatBits(draw.raster_key.depth_bias_constant)
          : 0u;
  state.rast_key.slope_scale_depth_bias_bits =
      draw.raster_key.enable_depth_bias
          ? CanonicalDepthBiasFloatBits(draw.raster_key.slope_scale_depth_bias)
          : 0u;
  state.rast_key.enable_depth_clip = draw.raster_key.enable_depth_clip;
  state.topology = draw.topology;
  state.slope_bias_scale = ComputeDepthBiasSlopeScale(
      draw.raster_key.enable_depth_bias, target.has_depth, target.depth_w, target.depth_h,
      target.depth_guest_w, target.depth_guest_h);
  return state;
}

// Pure render-target and depth-stencil state simulator mirroring ExecuteFrame's kSetRt/kSetDs
// handling for PrecompileFramePipelines without creating or mutating GPU textures.
struct Tier2PipelineTargetTracker {
  uint32_t render_w = 0u;
  uint32_t render_h = 0u;
  int32_t main_color_fmt = 0;
  bool has_main_depth = false;
  int32_t main_depth_fmt = 0;
  uint32_t max_offscreen_dim = 8192u;

  bool active_has_color = false;
  uint32_t active_w = 0u;
  uint32_t active_h = 0u;
  uint32_t active_guest_w = 1280u;
  uint32_t active_guest_h = 720u;
  int32_t active_fmt = 0;

  bool active_depth_enabled = false;
  uint32_t active_depth_w = 0u;
  uint32_t active_depth_h = 0u;
  uint32_t active_depth_guest_w = 1280u;
  uint32_t active_depth_guest_h = 720u;

  constexpr void Reset(uint32_t in_render_w,
                       uint32_t in_render_h,
                       int32_t in_main_color_fmt,
                       bool in_has_main_depth,
                       int32_t in_main_depth_fmt,
                       uint32_t in_max_offscreen_dim = 8192u) noexcept {
    render_w = in_render_w;
    render_h = in_render_h;
    main_color_fmt = in_main_color_fmt;
    has_main_depth = in_has_main_depth;
    main_depth_fmt = in_main_depth_fmt;
    max_offscreen_dim = (in_max_offscreen_dim > 0u) ? in_max_offscreen_dim : 8192u;

    active_has_color = true;
    active_w = render_w;
    active_h = render_h;
    active_guest_w = 1280u;
    active_guest_h = 720u;
    active_fmt = main_color_fmt;

    active_depth_enabled = has_main_depth;
    active_depth_w = render_w;
    active_depth_h = render_h;
    active_depth_guest_w = 1280u;
    active_depth_guest_h = 720u;
  }

  constexpr void ApplySetRt(const SetRenderTargetCmd& rt,
                            int32_t resolved_offscreen_fmt) noexcept {
    if (!rt.has_color_target) {
      active_has_color = false;
      active_w = 0u;
      active_h = 0u;
      active_guest_w = std::clamp(rt.width, 1u, max_offscreen_dim);
      active_guest_h = std::clamp(rt.height, 1u, max_offscreen_dim);
    } else if (rt.is_main_rt) {
      active_has_color = true;
      active_w = render_w;
      active_h = render_h;
      active_guest_w = (rt.width > 0u) ? rt.width : 1280u;
      active_guest_h = (rt.height > 0u) ? rt.height : 720u;
      active_fmt = main_color_fmt;
    } else {
      uint32_t target_rt_w = 0u;
      uint32_t target_rt_h = 0u;
      ComputeScaledAliasDims(rt.width, rt.height, render_w, render_h, target_rt_w, target_rt_h,
                             rt.offscreen_scale_pct);
      active_has_color = true;
      active_w = std::clamp(target_rt_w, 1u, max_offscreen_dim);
      active_h = std::clamp(target_rt_h, 1u, max_offscreen_dim);
      active_guest_w = std::clamp(rt.width, 1u, max_offscreen_dim);
      active_guest_h = std::clamp(rt.height, 1u, max_offscreen_dim);
      active_fmt = resolved_offscreen_fmt;
    }
  }

  constexpr void ApplySetDs(const SetDepthStencilCmd& ds) noexcept {
    if (!ds.enabled) {
      active_depth_enabled = false;
      active_depth_w = 0u;
      active_depth_h = 0u;
    } else if (ds.is_main_ds) {
      active_depth_enabled = has_main_depth;
      active_depth_w = render_w;
      active_depth_h = render_h;
      active_depth_guest_w = (ds.width > 0u) ? ds.width : 1280u;
      active_depth_guest_h = (ds.height > 0u) ? ds.height : 720u;
    } else {
      uint32_t target_ds_w = 0u;
      uint32_t target_ds_h = 0u;
      ComputeScaledAliasDims(ds.width, ds.height, render_w, render_h, target_ds_w, target_ds_h,
                             ds.offscreen_scale_pct);
      active_depth_enabled = true;
      active_depth_w = std::clamp(target_ds_w, 1u, max_offscreen_dim);
      active_depth_h = std::clamp(target_ds_h, 1u, max_offscreen_dim);
      active_depth_guest_w = std::clamp(ds.width, 1u, max_offscreen_dim);
      active_depth_guest_h = std::clamp(ds.height, 1u, max_offscreen_dim);
    }
  }

  constexpr bool DepthMatchesColor() const noexcept {
    if (!active_depth_enabled) {
      return false;
    }
    if (!active_has_color) {
      return true;
    }
    return active_depth_w == active_w && active_depth_h == active_h;
  }

  constexpr Tier2PipelineTargetInfo ResolveDrawTargetInfo(uint32_t ps_handle,
                                                          bool& out_depth_only) const noexcept {
    const bool has_depth = DepthMatchesColor();
    const bool depth_only = (!active_has_color) || (ps_handle == 0u);
    const bool pass_color = !depth_only;
    out_depth_only = depth_only;
    Tier2PipelineTargetInfo info{};
    info.has_color = pass_color;
    info.color_fmt = pass_color ? active_fmt : 0;
    info.has_depth = has_depth;
    info.depth_fmt = has_depth ? main_depth_fmt : 0;
    info.depth_w = active_depth_w;
    info.depth_h = active_depth_h;
    info.depth_guest_w = active_depth_guest_w;
    info.depth_guest_h = active_depth_guest_h;
    return info;
  }
};

}  // namespace doa4::native_render
