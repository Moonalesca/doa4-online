// Clean-binding Xenos microcode -> HLSL SM5_1 translator for doa4_native Tier 2 shaders.
// Targets SDL_GPU_SHADERFORMAT_DXBC register spaces with zero shared-memory/ROV emulation.
// Defines 16-byte-aligned uniform PODs shared 1:1 with the SDL_GPU backend (Pre-flight Ruling #2).
#pragma once

#include <array>
#include <cstddef>
#include <cstdint>
#include <span>
#include <string>
#include <vector>

#include "render/doa4_native_3d.h"

namespace doa4::native_render {

// Bumped whenever generated HLSL codegen or meta uniform ABI changes (invalidates disk cache).
inline constexpr uint32_t kTranslatorVersion = 11u;

// Bit 20 of Native3DPsMetaUniforms::tex_swiz[k][0] marks explicit swizzle/sign data present;
// when clear (zero-initialized struct), shader treats the texture as identity RGBA unsigned.
inline constexpr uint32_t kTexSwizValidFlag = 1u << 20u;

// Bit 21 marks a UNORM integer texture where channels still carrying sign_mode == 1 require
// shader-side two's-complement 8-bit decode (left clear for float and hardware *_SNORM textures).
inline constexpr uint32_t kTexSwizSignedIntFlag = 1u << 21u;

// Binary layout matching HLSL `cbuffer VsMeta : register(b1, space1)` 1:1.
struct Native3DVsMetaUniforms {
  uint32_t bools[4]{};         // HLSL: uint4 bools;
  uint32_t loops[16]{};        // HLSL: uint4 loops[4]; (packed LoopConstant: count|start<<8|step<<16)
  uint32_t vf_info[8][4]{};    // HLSL: uint4 vf_info[8]; ({byte_offset_in_buf, byte_size, endian_mode, 0})
  float ndc_scale[4]{};        // HLSL: float4 ndc_scale;
  float ndc_offset[4]{};       // HLSL: float4 ndc_offset;
  uint32_t flags[4]{};         // HLSL: uint4 flags; ({vte_cntl, indx_offset, pix_center, 0})
};
static_assert(sizeof(Native3DVsMetaUniforms) == 256u);
static_assert(sizeof(Native3DVsMetaUniforms) % 16u == 0u);
static_assert(offsetof(Native3DVsMetaUniforms, bools) == 0u);
static_assert(offsetof(Native3DVsMetaUniforms, loops) == 16u);
static_assert(offsetof(Native3DVsMetaUniforms, vf_info) == 80u);
static_assert(offsetof(Native3DVsMetaUniforms, ndc_scale) == 208u);
static_assert(offsetof(Native3DVsMetaUniforms, ndc_offset) == 224u);
static_assert(offsetof(Native3DVsMetaUniforms, flags) == 240u);

// Binary layout matching HLSL `cbuffer PsMeta : register(b1, space3)` 1:1.
struct Native3DPsMetaUniforms {
  uint32_t bools[4]{};         // HLSL: uint4 bools;
  uint32_t loops[16]{};        // HLSL: uint4 loops[4]; (packed LoopConstant: count|start<<8|step<<16)
  float alpha_test[4]{};       // HLSL: float4 alpha_test; ({enable, func, ref, exp_bias_scale})
  uint32_t tex_swiz[16][4]{};  // HLSL: uint4 tex_swiz[16]; ({packed_swiz|sign<<12|flags<<20, asuint(exp_adjust_scale), border_flags (bit0=clamp_u==6, bit1=clamp_v==6, bit2=clamp_w==6, bits3..4=border_color), 0})
  float tex_dims[16][4]{};     // HLSL: float4 tex_dims[16]; ({inv_w, inv_h, inv_d, lod_bias})
};
static_assert(sizeof(Native3DPsMetaUniforms) == 608u);
static_assert(sizeof(Native3DPsMetaUniforms) % 16u == 0u);
static_assert(offsetof(Native3DPsMetaUniforms, bools) == 0u);
static_assert(offsetof(Native3DPsMetaUniforms, loops) == 16u);
static_assert(offsetof(Native3DPsMetaUniforms, alpha_test) == 80u);
static_assert(offsetof(Native3DPsMetaUniforms, tex_swiz) == 96u);
static_assert(offsetof(Native3DPsMetaUniforms, tex_dims) == 352u);

enum class XenosShaderStage : uint8_t {
  kVertex = 0,
  kPixel = 1,
};

struct XenosInterpolatorBinding {
  uint8_t reg_index = 0;
  uint8_t semantic_id = 0;
  uint8_t comp_mask = 0xFu;
};

struct XenosVfetchPatchSlot {
  uint16_t instr_index = 0;  // Index relative to start of fetch/ALU body (after CF pairs).
  uint8_t usage = 0;
  uint8_t usage_index = 0;
  uint32_t orig_dwords[3]{};
};

struct XenosShaderTranslateInput {
  XenosShaderStage stage = XenosShaderStage::kVertex;
  const uint32_t* host_ucode_dwords = nullptr;  // Already byte-swapped to host little-endian.
  uint32_t ucode_dword_count = 0;
  uint32_t sq_program_cntl = 0;
  uint32_t sq_context_misc = 0;
  bool no_remap = false;
  bool force_positional_interp = false;
  bool enable_alpha_test = true;  // PS only: false omits discard epilogue to restore hardware Early-Z.
  std::vector<XenosInterpolatorBinding> interpolators;
  bool filter_vs_to_ps_semantics = false;
  std::vector<uint8_t> ps_required_semantics;
  std::vector<XenosVfetchPatchSlot> vfetch_patches;
  const GuestVertexDeclKey* vertex_decl = nullptr;  // nullptr for direct vfetch mode.
  uint8_t override_stream0_stride_dwords = 0;
};

struct XenosUsedSamplerBinding {
  uint8_t guest_slot = 0;
  uint8_t host_register = 0;
  uint8_t dimension = 1;  // 0=1D/2D, 1=2D, 2=3D, 3=Cube
};

struct XenosUsedVfetchBinding {
  uint8_t vf_slot = 0;  // 78..95
  uint8_t host_register = 0;
};

// XenosConstSlotRange is defined in render/doa4_native_3d.h.

struct XenosConstSlotMap {
  bool compacted = false;
  uint32_t packed_vec4_count = 256u;
  std::vector<XenosConstSlotRange> ranges;
  std::array<uint16_t, 256u> guest_to_packed{};
};

struct XenosShaderIoContracts {
  bool ok = false;
  uint32_t sampler_count = 0u;
  uint32_t vfetch_buffer_count = 0u;
};

struct TranslatedHlslResult {
  bool ok = false;
  std::string error;
  std::string hlsl;
  uint32_t num_samplers = 0;
  uint32_t num_storage_buffers = 0;
  uint32_t num_uniform_buffers = 2;  // b0 float consts + b1 meta
  uint32_t const_vec4_count = 256u;
  std::vector<XenosConstSlotRange> const_ranges;
  std::vector<XenosUsedSamplerBinding> samplers;
  std::vector<XenosUsedVfetchBinding> vfetch_buffers;
  std::vector<uint8_t> semantic_ids;  // Sorted unique VS exported or PS required semantic IDs.
  bool writes_depth = false;
  bool uses_discard = false;
  bool uses_param_gen = false;
  uint8_t param_gen_pos = 0;
  bool used_cf_state_machine = false;
};

// Computes a conservative 16-vec4-aligned constant register count in [16, 256] covering every
// float4 constant register `c[k]` reachable by ALU instructions in `host_ucode_dwords`.
// Returns 256 whenever any ALU instruction uses relative constant addressing (a0/aL).
uint32_t ComputeShaderConstVec4Count(const uint32_t* host_ucode_dwords,
                                     uint32_t ucode_dword_count) noexcept;

// Computes a sparse, 16-vec4-aligned constant slot mapping covering every float4 constant
// register `c[k]` statically reachable by ALU instructions in `host_ucode_dwords`.
// Returns compacted == false (identity 0..255, packed_vec4_count == 256, empty ranges)
// whenever input is invalid or any ALU instruction uses relative constant addressing (a0/aL).
XenosConstSlotMap ComputeShaderConstSlotMap(const uint32_t* host_ucode_dwords,
                                            uint32_t ucode_dword_count) noexcept;

// Copies guest constant vec4 ranges into tightly packed `out_packed` floats and zero-fills
// trailing alignment padding (and any slots past `guest_float_count`).
void PackUniformConstantsFromRanges(const float* guest_consts,
                                    uint32_t guest_float_count,
                                    std::span<const XenosConstSlotRange> ranges,
                                    float* out_packed,
                                    uint32_t packed_float_count) noexcept;

// Scans guest CF EXEC blocks using the exact RunPreScan semantics (tracking prev_full for
// mini-fetches, ignoring vfetch instructions where uses_memory == false, and deduplicating
// samplers with NormalizeSamplerDim). Returns ok == false on malformed microcode.
XenosShaderIoContracts CountXenosShaderIoContracts(const uint32_t* host_ucode_dwords,
                                                   uint32_t ucode_dword_count) noexcept;

TranslatedHlslResult TranslateXenosUcodeToHlsl(const XenosShaderTranslateInput& input);

// Translates guest Xenos microcode to Vulkan GLSL 450 targeting SDL_GPU_SHADERFORMAT_SPIRV
// descriptor sets (VS: set=0 samplers+vfetch buffers, set=1 UBOs; FS: set=2 samplers, set=3 UBOs).
// Reuses the exact same pre-scan, constant compaction, and IO-contract logic as HLSL; generated
// GLSL source is returned in `TranslatedHlslResult::hlsl`.
TranslatedHlslResult TranslateXenosUcodeToGlsl(const XenosShaderTranslateInput& input);

}  // namespace doa4::native_render
