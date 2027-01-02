// Tier 1 build-time SM5_1 3D / post-FX shader registry with RF-3 signature-drift validation.
// Maps verified guest Xenos ucode SHA-256 digests to clean, hand-written HLSL bytecode compiled
// at build time so matching passes materialize in 0 ms without invoking d3dcompiler_47.dll.
// Zero game data or Xenos microcode bytes. No C++14 digit separators.
#pragma once

#include <algorithm>
#include <cstdint>
#include <span>
#include <utility>
#include <vector>

#include "render/doa4_native_config.h"
#include "render/doa4_native_shader_cache.h"
#include "render/doa4_native_shaders.h"
#include "render/doa4_native_ucode_hlsl.h"

namespace doa4::native_render {

struct Tier1OverrideMatchInput {
  XenosShaderStage stage = XenosShaderStage::kVertex;
  ShaderFormatKind format = ShaderFormatKind::kDxbc;
  Sha256Digest ucode_hash{};
  bool force_positional_interp = false;
  bool has_decl = false;
  uint32_t expected_samplers = 0u;
  uint32_t expected_vfetch_buffers = 0u;
  std::span<const uint8_t> expected_semantic_ids{};
};

struct Tier1OverrideShader {
  ShaderBytecode bytecode{};
  uint32_t const_vec4_count = 16u;
  std::vector<XenosConstSlotRange> const_ranges;
  std::vector<XenosUsedSamplerBinding> samplers;
  std::vector<XenosUsedVfetchBinding> vfetch_buffers;
  std::vector<uint8_t> semantic_ids;
  bool writes_depth = false;
  bool uses_discard = false;
  bool uses_param_gen = false;
  uint8_t param_gen_pos = 0u;
  const char* name = "";
};

namespace detail {

struct Tier1OverrideEntry {
  XenosShaderStage stage;
  Sha256Digest ucode_hash;
  bool force_positional_interp;
  bool has_decl;
  uint32_t expected_samplers;
  uint32_t expected_vfetch_buffers;
  ShaderBytecode (*get_bytecode)(ShaderFormatKind) noexcept;
  uint32_t const_vec4_count;
  std::span<const XenosConstSlotRange> const_ranges;
  std::span<const XenosUsedSamplerBinding> samplers;
  std::span<const XenosUsedVfetchBinding> vfetch_buffers;
  std::span<const uint8_t> semantic_ids;
  bool writes_depth;
  bool uses_discard;
  bool uses_param_gen;
  uint8_t param_gen_pos;
  const char* name;
};

inline constexpr XenosConstSlotRange kBlur12ConstRanges[] = {
    {26u, 3u},
};
inline constexpr XenosUsedSamplerBinding kBlur12Samplers[] = {
    {0u, 0u, 1u},
};
inline constexpr uint8_t kBlur12Semantics[] = {80u, 81u, 82u, 83u, 84u, 85u};

inline constexpr XenosConstSlotRange kBlur4AConstRanges[] = {
    {20u, 1u},
    {22u, 1u},
    {255u, 1u},
};
inline constexpr XenosConstSlotRange kBlur4BConstRanges[] = {
    {21u, 2u},
    {255u, 1u},
};
inline constexpr XenosUsedSamplerBinding kBlur4Samplers[] = {
    {10u, 0u, 1u},
};
inline constexpr uint8_t kBlur4Semantics[] = {80u, 81u, 82u, 83u, 84u, 85u, 86u, 87u};

inline constexpr XenosConstSlotRange kDofCompositeConstRanges[] = {
    {27u, 1u},
    {29u, 2u},
    {254u, 2u},
};
inline constexpr XenosUsedSamplerBinding kDofCompositeSamplers[] = {
    {0u, 0u, 1u},
    {1u, 1u, 1u},
    {2u, 2u, 1u},
};
inline constexpr uint8_t kDofCompositeSemantics[] = {80u};

inline constexpr XenosUsedSamplerBinding kCopyRgbaSamplers[] = {
    {0u, 0u, 1u},
};
inline constexpr uint8_t kCopyRgbaSemantics[] = {80u};

inline constexpr XenosConstSlotRange kBrightpassConstRanges[] = {
    {29u, 2u},
};
inline constexpr XenosUsedSamplerBinding kBrightpassSamplers[] = {
    {0u, 0u, 1u},
};
inline constexpr uint8_t kBrightpassSemantics[] = {80u};

// Top 6 full-screen post-FX PS hashes from Phase 2C hot-shader census (all 4 target stages).
inline constexpr Tier1OverrideEntry kTier1OverrideTable[] = {
    {
        XenosShaderStage::kPixel,
        {{0x0Eu, 0x9Eu, 0x3Eu, 0xDEu, 0xDEu, 0xD3u, 0x96u, 0x15u,
          0x45u, 0x8Du, 0x42u, 0x84u, 0x09u, 0xE3u, 0x9Au, 0xF2u,
          0x10u, 0xF1u, 0xABu, 0xD6u, 0x50u, 0x12u, 0x17u, 0xFDu,
          0xE5u, 0x53u, 0x9Au, 0x60u, 0x28u, 0x17u, 0xF5u, 0x24u}},
        false,
        false,
        1u,
        0u,
        &GetTier1Blur12Ps,
        16u,
        kBlur12ConstRanges,
        kBlur12Samplers,
        {},
        kBlur12Semantics,
        false,
        false,
        false,
        0u,
        "tier1_blur12_ps",
    },
    {
        XenosShaderStage::kPixel,
        {{0x05u, 0xBEu, 0x24u, 0xE3u, 0x72u, 0x74u, 0x2Bu, 0xF5u,
          0x78u, 0x5Cu, 0xBCu, 0xB9u, 0x05u, 0x33u, 0xCEu, 0xCEu,
          0x54u, 0xC2u, 0x04u, 0xC4u, 0xE2u, 0xA8u, 0xC5u, 0x5Cu,
          0x83u, 0x25u, 0xF0u, 0xB2u, 0xAEu, 0x73u, 0xABu, 0xF3u}},
        false,
        false,
        1u,
        0u,
        &GetTier1Blur4Ps,
        16u,
        kBlur4AConstRanges,
        kBlur4Samplers,
        {},
        kBlur4Semantics,
        false,
        false,
        false,
        0u,
        "tier1_blur4_a_ps",
    },
    {
        XenosShaderStage::kPixel,
        {{0x68u, 0x10u, 0xB0u, 0x70u, 0x8Fu, 0xFEu, 0x65u, 0x43u,
          0x12u, 0x7Eu, 0x47u, 0x04u, 0x05u, 0x7Fu, 0xD4u, 0x73u,
          0xE9u, 0xBAu, 0x90u, 0x40u, 0xFAu, 0xFDu, 0xB0u, 0x0Bu,
          0xC2u, 0x66u, 0x36u, 0xB0u, 0x68u, 0xFBu, 0x93u, 0xE2u}},
        false,
        false,
        1u,
        0u,
        &GetTier1Blur4Ps,
        16u,
        kBlur4BConstRanges,
        kBlur4Samplers,
        {},
        kBlur4Semantics,
        false,
        false,
        false,
        0u,
        "tier1_blur4_b_ps",
    },
    {
        XenosShaderStage::kPixel,
        {{0x28u, 0x24u, 0x9Cu, 0x6Eu, 0xE9u, 0x6Eu, 0x51u, 0xD5u,
          0xECu, 0x80u, 0x6Eu, 0xDAu, 0xF6u, 0xB1u, 0x0Cu, 0x4Au,
          0x55u, 0x7Bu, 0x6Du, 0x81u, 0x2Bu, 0x82u, 0xC9u, 0x80u,
          0x73u, 0x4Fu, 0xCCu, 0x7Fu, 0x8Du, 0xD9u, 0xFCu, 0x8Eu}},
        false,
        false,
        3u,
        0u,
        &GetTier1DofCompositePs,
        16u,
        kDofCompositeConstRanges,
        kDofCompositeSamplers,
        {},
        kDofCompositeSemantics,
        false,
        false,
        false,
        0u,
        "tier1_dof_composite_ps",
    },
    {
        XenosShaderStage::kPixel,
        {{0x62u, 0xC3u, 0xAEu, 0x9Du, 0xF9u, 0xDDu, 0xCFu, 0x8Bu,
          0x8Fu, 0xAEu, 0x7Fu, 0x5Eu, 0xF3u, 0xD0u, 0x51u, 0xD7u,
          0x0Cu, 0x61u, 0xFCu, 0xBAu, 0x83u, 0x61u, 0x6Cu, 0x8Fu,
          0xC3u, 0xC3u, 0xF5u, 0x85u, 0x03u, 0x98u, 0x97u, 0xA6u}},
        false,
        false,
        1u,
        0u,
        &GetTier1CopyRgbaPs,
        16u,
        {},
        kCopyRgbaSamplers,
        {},
        kCopyRgbaSemantics,
        false,
        false,
        false,
        0u,
        "tier1_copy_rgba_ps",
    },
    {
        XenosShaderStage::kPixel,
        {{0x71u, 0x02u, 0x9Cu, 0x6Bu, 0x0Fu, 0x18u, 0xD4u, 0x03u,
          0xC9u, 0x5Au, 0x26u, 0xB0u, 0x8Fu, 0x51u, 0xD1u, 0xE8u,
          0x21u, 0xEDu, 0x6Cu, 0xB2u, 0xEEu, 0xB0u, 0x2Bu, 0xD0u,
          0x75u, 0x19u, 0x28u, 0x70u, 0xB5u, 0x56u, 0x4Cu, 0x10u}},
        false,
        false,
        1u,
        0u,
        &GetTier1BrightpassPs,
        16u,
        kBrightpassConstRanges,
        kBrightpassSamplers,
        {},
        kBrightpassSemantics,
        false,
        false,
        false,
        0u,
        "tier1_brightpass_ps",
    },
};

}  // namespace detail

// Looks up a precompiled Tier 1 override shader by exact ucode hash and full RF-3 contract
// (stage, force_positional_interp, has_decl, sampler count, vfetch buffer count, and sorted PS
// semantic_ids when stage == kPixel).
// Returns false and leaves *out untouched on any mismatch or if out == nullptr.
inline bool LookupTier1OverrideShader(const Tier1OverrideMatchInput& in,
                                      Tier1OverrideShader* out) noexcept {
  if (out == nullptr) {
    return false;
  }
  for (const detail::Tier1OverrideEntry& entry : detail::kTier1OverrideTable) {
    if (entry.stage != in.stage || entry.ucode_hash != in.ucode_hash ||
        entry.force_positional_interp != in.force_positional_interp ||
        entry.has_decl != in.has_decl || entry.expected_samplers != in.expected_samplers ||
        entry.expected_vfetch_buffers != in.expected_vfetch_buffers) {
      continue;
    }
    if (in.stage == XenosShaderStage::kPixel &&
        !std::equal(entry.semantic_ids.begin(), entry.semantic_ids.end(),
                    in.expected_semantic_ids.begin(), in.expected_semantic_ids.end())) {
      continue;
    }
    try {
      Tier1OverrideShader matched{};
      matched.bytecode = entry.get_bytecode(in.format);
      matched.const_vec4_count = entry.const_vec4_count;
      matched.const_ranges.assign(entry.const_ranges.begin(), entry.const_ranges.end());
      matched.samplers.assign(entry.samplers.begin(), entry.samplers.end());
      matched.vfetch_buffers.assign(entry.vfetch_buffers.begin(), entry.vfetch_buffers.end());
      matched.semantic_ids.assign(entry.semantic_ids.begin(), entry.semantic_ids.end());
      matched.writes_depth = entry.writes_depth;
      matched.uses_discard = entry.uses_discard;
      matched.uses_param_gen = entry.uses_param_gen;
      matched.param_gen_pos = entry.param_gen_pos;
      matched.name = entry.name;
      *out = std::move(matched);
      return true;
    } catch (...) {
      return false;
    }
  }
  return false;
}

// Looks up a precompiled Tier 1 override shader by exact stage and ucode SHA-256 hash (for
// startup PSO manifest prewarming where full guest shader metadata is not yet parsed).
// Returns false and leaves *out untouched if not found, bytecode is empty, or out == nullptr.
inline bool LookupTier1OverrideByHash(XenosShaderStage stage,
                                      ShaderFormatKind format,
                                      const Sha256Digest& ucode_hash,
                                      Tier1OverrideShader* out) noexcept {
  if (out == nullptr) {
    return false;
  }
  for (const detail::Tier1OverrideEntry& entry : detail::kTier1OverrideTable) {
    if (entry.stage != stage || entry.ucode_hash != ucode_hash) {
      continue;
    }
    const ShaderBytecode bytecode = entry.get_bytecode(format);
    if (bytecode.data == nullptr || bytecode.size == 0u) {
      return false;
    }
    try {
      Tier1OverrideShader matched{};
      matched.bytecode = bytecode;
      matched.const_vec4_count = entry.const_vec4_count;
      matched.const_ranges.assign(entry.const_ranges.begin(), entry.const_ranges.end());
      matched.samplers.assign(entry.samplers.begin(), entry.samplers.end());
      matched.vfetch_buffers.assign(entry.vfetch_buffers.begin(), entry.vfetch_buffers.end());
      matched.semantic_ids.assign(entry.semantic_ids.begin(), entry.semantic_ids.end());
      matched.writes_depth = entry.writes_depth;
      matched.uses_discard = entry.uses_discard;
      matched.uses_param_gen = entry.uses_param_gen;
      matched.param_gen_pos = entry.param_gen_pos;
      matched.name = entry.name;
      *out = std::move(matched);
      return true;
    } catch (...) {
      return false;
    }
  }
  return false;
}

}  // namespace doa4::native_render
