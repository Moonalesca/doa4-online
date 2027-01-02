#include "render/doa4_native_backend.h"

#include <algorithm>
#include <array>
#include <bit>
#include <chrono>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <limits>
#include <unordered_set>
#include <utility>
#include <vector>

#include <SDL3/SDL_gpu.h>
#include <SDL3/SDL_pixels.h>

#include <rex/logging/log_category.h>
#include <rex/logging/logger.h>

#include "render/doa4_native_config.h"
#include "render/doa4_native_msl.h"
#include "render/doa4_native_shaders.h"
#include "render/doa4_native_tier1_3d.h"
#include "render/doa4_native_ucode_hlsl.h"

namespace doa4::native_render {
namespace {

constexpr uint32_t kMaxOffscreenRtDim = 8192u;
constexpr uint32_t kMaxTextureDim = 16384u;
constexpr uint32_t kMaxTexture3DDim = 2048u;
constexpr uint32_t kTexTransferAlign = 512u;
constexpr uint32_t kBufTransferAlign = 16u;
constexpr uint32_t kMinTransferBufBytes = 65536u;
constexpr uint32_t kMinVertexBufBytes = 65536u;
constexpr uint32_t kMinInline3DBufBytes = 65536u;
constexpr uint32_t kDummyVbBytes = 16u;
constexpr uint32_t kMaxSamplersPer2DDraw = 3u;
constexpr uint32_t kMaxVsSamplersPer3DDraw = 16u;
constexpr uint32_t kMaxPsSamplersPer3DDraw = 16u;
constexpr uint32_t kMaxVsStorageBufsPer3DDraw = 8u;
constexpr uint32_t kMaxTier2FailureLogs = 16u;

constexpr bool IsSupportedShaderFormat(ShaderFormatKind format) noexcept {
  return format == ShaderFormatKind::kDxbc || format == ShaderFormatKind::kSpirv ||
         format == ShaderFormatKind::kMsl;
}

constexpr const char* ShaderFormatDisplayName(ShaderFormatKind format) noexcept {
  switch (format) {
    case ShaderFormatKind::kSpirv:
      return "SPIR-V";
    case ShaderFormatKind::kMsl:
      return "MSL";
    case ShaderFormatKind::kDxbc:
    default:
      return "DXBC";
  }
}

uint64_t ElapsedUs(std::chrono::steady_clock::time_point t0) noexcept {
  const auto elapsed = std::chrono::duration_cast<std::chrono::microseconds>(
                           std::chrono::steady_clock::now() - t0)
                           .count();
  return elapsed > 0 ? static_cast<uint64_t>(elapsed) : 0u;
}

bool TryMatchTier1OverrideForGuest(const ParsedGuestShader& parsed,
                                   ShaderFormatKind format,
                                   bool has_decl,
                                   bool force_positional_interp,
                                   Tier1OverrideShader* out) noexcept {
  const XenosShaderIoContracts io = CountXenosShaderIoContracts(
      parsed.host_ucode_dwords.data(), static_cast<uint32_t>(parsed.host_ucode_dwords.size()));
  if (!io.ok) {
    return false;
  }
  try {
    Tier1OverrideMatchInput match{};
    match.stage = parsed.stage;
    match.format = format;
    match.ucode_hash = parsed.ucode_hash;
    match.force_positional_interp = force_positional_interp;
    match.has_decl = has_decl;
    match.expected_samplers = io.sampler_count;
    match.expected_vfetch_buffers = io.vfetch_buffer_count;
    std::vector<uint8_t> expected_sems;
    if (parsed.stage == XenosShaderStage::kPixel) {
      const bool param_gen_bit = ((parsed.sq_program_cntl >> 18u) & 1u) != 0u;
      if (param_gen_bit ||
          (parsed.interpolators.empty() && (parsed.no_remap || force_positional_interp))) {
        return false;
      }
      std::array<bool, 16u> seen_regs{};
      expected_sems.reserve(parsed.interpolators.size());
      for (const XenosInterpolatorBinding& b : parsed.interpolators) {
        if (b.reg_index >= 16u || seen_regs[b.reg_index]) {
          continue;
        }
        seen_regs[b.reg_index] = true;
        const uint8_t sem =
            force_positional_interp ? static_cast<uint8_t>(80u + b.reg_index) : b.semantic_id;
        expected_sems.push_back(sem);
      }
      std::sort(expected_sems.begin(), expected_sems.end());
      expected_sems.erase(std::unique(expected_sems.begin(), expected_sems.end()),
                          expected_sems.end());
      match.expected_semantic_ids = expected_sems;
    }
    if (!LookupTier1OverrideShader(match, out)) {
      return false;
    }
    const uint32_t full_vec4 = ComputeShaderConstVec4Count(
        parsed.host_ucode_dwords.data(), static_cast<uint32_t>(parsed.host_ucode_dwords.size()));
    const XenosConstSlotMap slot_map = ComputeShaderConstSlotMap(
        parsed.host_ucode_dwords.data(), static_cast<uint32_t>(parsed.host_ucode_dwords.size()));
    const bool use_sparse = slot_map.compacted && (slot_map.packed_vec4_count < full_vec4);
    const std::span<const XenosConstSlotRange> expected_ranges =
        use_sparse ? std::span<const XenosConstSlotRange>(slot_map.ranges)
                   : std::span<const XenosConstSlotRange>{};
    if (HashConstSlotRanges(out->const_ranges) != HashConstSlotRanges(expected_ranges)) {
      return false;
    }
    return true;
  } catch (...) {
    return false;
  }
}
constexpr size_t kMaxPrewarmQueueSize = 1024u;
constexpr uint64_t kMaxBufferCacheBytes = 512ull * 1024ull * 1024ull;
constexpr uint64_t kMaxTextureCacheBytes = 512ull * 1024ull * 1024ull;
constexpr uint32_t kClearColorMask = 0x0Fu;
constexpr uint32_t kClearDepthBit = 0x10u;
constexpr uint32_t kClearStencilBit = 0x20u;
constexpr uint32_t kVsConstMaxFloats = 256u * 4u;
constexpr uint32_t kPsConstMaxFloats = 256u * 4u;
constexpr uint32_t kSteadyTexTransferMaxBytes = 4u * 1024u * 1024u;
constexpr uint32_t kSteadyBufTransferMaxBytes = 2u * 1024u * 1024u;
constexpr uint32_t kD3d12TexRowPitchAlign = 256u;
constexpr uint32_t kPrewarmUniformBufferCount = 192u;
constexpr uint32_t kPrewarmUniformPushBytes = 30720u;
constexpr uint64_t kFrameSpikeThresholdUs = 16667u;

constexpr SDL_GPUTextureFormat kMainColorFormat = SDL_GPU_TEXTUREFORMAT_R8G8B8A8_UNORM;
constexpr SDL_GPUTextureFormat kDepthAliasFormat = SDL_GPU_TEXTUREFORMAT_R32_FLOAT;

static_assert(sizeof(Native2DVertex) == 44u);
static_assert(offsetof(Native2DVertex, pos) == 0u);
static_assert(offsetof(Native2DVertex, color) == 12u);
static_assert(offsetof(Native2DVertex, uv0) == 28u);
static_assert(offsetof(Native2DVertex, uv1) == 36u);

struct TextureFormatLayout {
  SDL_GPUTextureFormat sdl_format = SDL_GPU_TEXTUREFORMAT_INVALID;
  uint32_t block_dim = 0;
  uint32_t bytes_per_block = 0;
};

constexpr TextureFormatLayout GetTextureFormatLayout(NativeTextureFormat fmt) noexcept {
  switch (fmt) {
    case NativeTextureFormat::kR8Unorm:
      return {SDL_GPU_TEXTUREFORMAT_R8_UNORM, 1u, 1u};
    case NativeTextureFormat::kR8G8Unorm:
      return {SDL_GPU_TEXTUREFORMAT_R8G8_UNORM, 1u, 2u};
    case NativeTextureFormat::kR8G8B8A8Unorm:
      return {SDL_GPU_TEXTUREFORMAT_R8G8B8A8_UNORM, 1u, 4u};
    case NativeTextureFormat::kBc1RgbaUnorm:
      return {SDL_GPU_TEXTUREFORMAT_BC1_RGBA_UNORM, 4u, 8u};
    case NativeTextureFormat::kBc2RgbaUnorm:
      return {SDL_GPU_TEXTUREFORMAT_BC2_RGBA_UNORM, 4u, 16u};
    case NativeTextureFormat::kBc3RgbaUnorm:
      return {SDL_GPU_TEXTUREFORMAT_BC3_RGBA_UNORM, 4u, 16u};
    case NativeTextureFormat::kBc4RUnorm:
      return {SDL_GPU_TEXTUREFORMAT_BC4_R_UNORM, 4u, 8u};
    case NativeTextureFormat::kBc5RgUnorm:
      return {SDL_GPU_TEXTUREFORMAT_BC5_RG_UNORM, 4u, 16u};
    case NativeTextureFormat::kR16Float:
      return {SDL_GPU_TEXTUREFORMAT_R16_FLOAT, 1u, 2u};
    case NativeTextureFormat::kR16G16Float:
      return {SDL_GPU_TEXTUREFORMAT_R16G16_FLOAT, 1u, 4u};
    case NativeTextureFormat::kR16G16B16A16Float:
      return {SDL_GPU_TEXTUREFORMAT_R16G16B16A16_FLOAT, 1u, 8u};
    case NativeTextureFormat::kR32Float:
      return {SDL_GPU_TEXTUREFORMAT_R32_FLOAT, 1u, 4u};
    case NativeTextureFormat::kR10G10B10A2Unorm:
      return {SDL_GPU_TEXTUREFORMAT_R10G10B10A2_UNORM, 1u, 4u};
    case NativeTextureFormat::kR16G16Unorm:
      return {SDL_GPU_TEXTUREFORMAT_R16G16_UNORM, 1u, 4u};
    case NativeTextureFormat::kR16G16B16A16Unorm:
      return {SDL_GPU_TEXTUREFORMAT_R16G16B16A16_UNORM, 1u, 8u};
    case NativeTextureFormat::kR8Snorm:
      return {SDL_GPU_TEXTUREFORMAT_R8_SNORM, 1u, 1u};
    case NativeTextureFormat::kR8G8Snorm:
      return {SDL_GPU_TEXTUREFORMAT_R8G8_SNORM, 1u, 2u};
    case NativeTextureFormat::kR8G8B8A8Snorm:
      return {SDL_GPU_TEXTUREFORMAT_R8G8B8A8_SNORM, 1u, 4u};
    case NativeTextureFormat::kR16G16Snorm:
      return {SDL_GPU_TEXTUREFORMAT_R16G16_SNORM, 1u, 4u};
    case NativeTextureFormat::kR16G16B16A16Snorm:
      return {SDL_GPU_TEXTUREFORMAT_R16G16B16A16_SNORM, 1u, 8u};
    case NativeTextureFormat::kD24UnormS8Uint:
    case NativeTextureFormat::kUnknown:
    default:
      return {};
  }
}

constexpr uint32_t BytesPerPixelForSdlFormat(int32_t sdl_fmt) noexcept {
  switch (static_cast<SDL_GPUTextureFormat>(sdl_fmt)) {
    case SDL_GPU_TEXTUREFORMAT_R8_UNORM:
    case SDL_GPU_TEXTUREFORMAT_R8_SNORM:
      return 1u;
    case SDL_GPU_TEXTUREFORMAT_R8G8_UNORM:
    case SDL_GPU_TEXTUREFORMAT_R8G8_SNORM:
    case SDL_GPU_TEXTUREFORMAT_R16_FLOAT:
      return 2u;
    case SDL_GPU_TEXTUREFORMAT_R16G16B16A16_FLOAT:
    case SDL_GPU_TEXTUREFORMAT_R16G16B16A16_UNORM:
    case SDL_GPU_TEXTUREFORMAT_R16G16B16A16_SNORM:
      return 8u;
    default:
      return 4u;
  }
}

SDL_GPUTextureFormat ToSdlColorTargetFormat(SDL_GPUDevice* device,
                                            NativeTextureFormat fmt) noexcept {
  SDL_GPUTextureFormat candidate = kMainColorFormat;
  switch (fmt) {
    case NativeTextureFormat::kR8G8B8A8Unorm:
      candidate = SDL_GPU_TEXTUREFORMAT_R8G8B8A8_UNORM;
      break;
    case NativeTextureFormat::kR16G16B16A16Float:
      candidate = SDL_GPU_TEXTUREFORMAT_R16G16B16A16_FLOAT;
      break;
    case NativeTextureFormat::kR16G16Float:
      candidate = SDL_GPU_TEXTUREFORMAT_R16G16_FLOAT;
      break;
    case NativeTextureFormat::kR16Float:
      candidate = SDL_GPU_TEXTUREFORMAT_R16_FLOAT;
      break;
    case NativeTextureFormat::kR32Float:
      candidate = SDL_GPU_TEXTUREFORMAT_R32_FLOAT;
      break;
    case NativeTextureFormat::kR10G10B10A2Unorm:
      candidate = SDL_GPU_TEXTUREFORMAT_R10G10B10A2_UNORM;
      break;
    case NativeTextureFormat::kR16G16Unorm:
      candidate = SDL_GPU_TEXTUREFORMAT_R16G16_UNORM;
      break;
    case NativeTextureFormat::kR16G16B16A16Unorm:
      candidate = SDL_GPU_TEXTUREFORMAT_R16G16B16A16_UNORM;
      break;
    default:
      candidate = kMainColorFormat;
      break;
  }
  if (candidate != kMainColorFormat && device &&
      !SDL_GPUTextureSupportsFormat(
          device, candidate, SDL_GPU_TEXTURETYPE_2D,
          SDL_GPU_TEXTUREUSAGE_COLOR_TARGET | SDL_GPU_TEXTUREUSAGE_SAMPLER)) {
    return kMainColorFormat;
  }
  return candidate;
}

constexpr SDL_GPUBlendFactor ToSdlBlendFactor(uint8_t xenos_factor,
                                              SDL_GPUBlendFactor fallback) noexcept {
  switch (xenos_factor) {
    case 0u:
      return SDL_GPU_BLENDFACTOR_ZERO;
    case 1u:
      return SDL_GPU_BLENDFACTOR_ONE;
    case 4u:
      return SDL_GPU_BLENDFACTOR_SRC_COLOR;
    case 5u:
      return SDL_GPU_BLENDFACTOR_ONE_MINUS_SRC_COLOR;
    case 6u:
      return SDL_GPU_BLENDFACTOR_SRC_ALPHA;
    case 7u:
      return SDL_GPU_BLENDFACTOR_ONE_MINUS_SRC_ALPHA;
    case 8u:
      return SDL_GPU_BLENDFACTOR_DST_COLOR;
    case 9u:
      return SDL_GPU_BLENDFACTOR_ONE_MINUS_DST_COLOR;
    case 10u:
      return SDL_GPU_BLENDFACTOR_DST_ALPHA;
    case 11u:
      return SDL_GPU_BLENDFACTOR_ONE_MINUS_DST_ALPHA;
    case 12u:
      return SDL_GPU_BLENDFACTOR_CONSTANT_COLOR;
    case 13u:
      return SDL_GPU_BLENDFACTOR_ONE_MINUS_CONSTANT_COLOR;
    case 14u:
      return SDL_GPU_BLENDFACTOR_CONSTANT_COLOR;
    case 15u:
      return SDL_GPU_BLENDFACTOR_ONE_MINUS_CONSTANT_COLOR;
    case 16u:
      return SDL_GPU_BLENDFACTOR_SRC_ALPHA_SATURATE;
    default:
      return fallback;
  }
}

constexpr SDL_GPUBlendOp ToSdlBlendOp(uint8_t xenos_op) noexcept {
  switch (xenos_op) {
    case 0u:
      return SDL_GPU_BLENDOP_ADD;
    case 1u:
      return SDL_GPU_BLENDOP_SUBTRACT;
    case 2u:
      return SDL_GPU_BLENDOP_MIN;
    case 3u:
      return SDL_GPU_BLENDOP_MAX;
    case 4u:
      return SDL_GPU_BLENDOP_REVERSE_SUBTRACT;
    default:
      return SDL_GPU_BLENDOP_ADD;
  }
}

constexpr SDL_GPUCompareOp ToSdlCompareOp(uint8_t xenos_func) noexcept {
  switch (xenos_func & 7u) {
    case 0u:
      return SDL_GPU_COMPAREOP_NEVER;
    case 1u:
      return SDL_GPU_COMPAREOP_LESS;
    case 2u:
      return SDL_GPU_COMPAREOP_EQUAL;
    case 3u:
      return SDL_GPU_COMPAREOP_LESS_OR_EQUAL;
    case 4u:
      return SDL_GPU_COMPAREOP_GREATER;
    case 5u:
      return SDL_GPU_COMPAREOP_NOT_EQUAL;
    case 6u:
      return SDL_GPU_COMPAREOP_GREATER_OR_EQUAL;
    case 7u:
    default:
      return SDL_GPU_COMPAREOP_ALWAYS;
  }
}

constexpr SDL_GPUStencilOp ToSdlStencilOp(uint8_t xenos_op) noexcept {
  switch (xenos_op & 7u) {
    case 0u:
      return SDL_GPU_STENCILOP_KEEP;
    case 1u:
      return SDL_GPU_STENCILOP_ZERO;
    case 2u:
      return SDL_GPU_STENCILOP_REPLACE;
    case 3u:
      return SDL_GPU_STENCILOP_INCREMENT_AND_CLAMP;
    case 4u:
      return SDL_GPU_STENCILOP_DECREMENT_AND_CLAMP;
    case 5u:
      return SDL_GPU_STENCILOP_INVERT;
    case 6u:
      return SDL_GPU_STENCILOP_INCREMENT_AND_WRAP;
    case 7u:
    default:
      return SDL_GPU_STENCILOP_DECREMENT_AND_WRAP;
  }
}

constexpr SDL_GPUPrimitiveType ToSdlPrimType(NativePrimTopology topo) noexcept {
  switch (topo) {
    case NativePrimTopology::kLineList:
      return SDL_GPU_PRIMITIVETYPE_LINELIST;
    case NativePrimTopology::kPointList:
      return SDL_GPU_PRIMITIVETYPE_POINTLIST;
    case NativePrimTopology::kTriangleList:
    default:
      return SDL_GPU_PRIMITIVETYPE_TRIANGLELIST;
  }
}

constexpr SDL_GPUCullMode ToSdlCullMode(uint8_t cull_mode) noexcept {
  switch (cull_mode) {
    case 1u:
      return SDL_GPU_CULLMODE_FRONT;
    case 2u:
      return SDL_GPU_CULLMODE_BACK;
    default:
      return SDL_GPU_CULLMODE_NONE;
  }
}

constexpr bool BlendKeyUsesFactorPair(const NativeBlendKey& key,
                                      uint8_t f0,
                                      uint8_t f1) noexcept {
  if (!key.enable_blend) {
    return false;
  }
  const uint8_t factors[4] = {key.color_src, key.color_dst, key.alpha_src, key.alpha_dst};
  for (uint8_t f : factors) {
    if (f == f0 || f == f1) {
      return true;
    }
  }
  return false;
}

void ApplyBlendConstantsFiltered(SDL_GPURenderPass* pass,
                                 const NativeBlendKey& blend_key,
                                 const float blend_factor[4],
                                 bool& has_bound,
                                 float bound[4]) noexcept {
  const bool uses_const_alpha = BlendKeyUsesFactorPair(blend_key, 14u, 15u);
  const bool uses_const_color = BlendKeyUsesFactorPair(blend_key, 12u, 13u);
  if (!uses_const_color && !uses_const_alpha) {
    return;
  }
  float vals[4];
  if (uses_const_alpha && !uses_const_color) {
    const float a = blend_factor[3];
    vals[0] = a;
    vals[1] = a;
    vals[2] = a;
    vals[3] = a;
  } else {
    vals[0] = blend_factor[0];
    vals[1] = blend_factor[1];
    vals[2] = blend_factor[2];
    vals[3] = blend_factor[3];
  }
  if (has_bound &&
      std::bit_cast<uint32_t>(bound[0]) == std::bit_cast<uint32_t>(vals[0]) &&
      std::bit_cast<uint32_t>(bound[1]) == std::bit_cast<uint32_t>(vals[1]) &&
      std::bit_cast<uint32_t>(bound[2]) == std::bit_cast<uint32_t>(vals[2]) &&
      std::bit_cast<uint32_t>(bound[3]) == std::bit_cast<uint32_t>(vals[3])) {
    return;
  }
  SDL_SetGPUBlendConstants(pass, SDL_FColor{vals[0], vals[1], vals[2], vals[3]});
  has_bound = true;
  bound[0] = vals[0];
  bound[1] = vals[1];
  bound[2] = vals[2];
  bound[3] = vals[3];
}

constexpr SDL_GPUSamplerAddressMode ToSdlAddressMode(uint8_t clamp_mode) noexcept {
  switch (clamp_mode) {
    case 0u:
      return SDL_GPU_SAMPLERADDRESSMODE_REPEAT;
    case 1u:
      return SDL_GPU_SAMPLERADDRESSMODE_MIRRORED_REPEAT;
    default:
      return SDL_GPU_SAMPLERADDRESSMODE_CLAMP_TO_EDGE;
  }
}

constexpr NativeTextureDimension SamplerDimToTexDim(uint8_t sampler_dim) noexcept {
  if (sampler_dim == 2u) {
    return NativeTextureDimension::k3D;
  }
  if (sampler_dim == 3u) {
    return NativeTextureDimension::kCube;
  }
  return NativeTextureDimension::k2D;
}

constexpr uint32_t AlignUpU32(uint32_t value, uint32_t align) noexcept {
  const uint32_t mask = align - 1u;
  return (value + mask) & ~mask;
}

constexpr size_t Fnv1aByte(size_t hash, uint8_t b) noexcept {
  if constexpr (sizeof(size_t) >= 8u) {
    hash ^= static_cast<size_t>(b);
    hash *= static_cast<size_t>(0x100000001B3ULL);
  } else {
    hash ^= static_cast<size_t>(b);
    hash *= static_cast<size_t>(0x01000193u);
  }
  return hash;
}

constexpr size_t Fnv1aInit() noexcept {
  if constexpr (sizeof(size_t) >= 8u) {
    return static_cast<size_t>(0xCBF29CE484222325ULL);
  } else {
    return static_cast<size_t>(0x811C9DC5u);
  }
}

constexpr size_t HashU32(size_t hash, uint32_t value) noexcept {
  hash = Fnv1aByte(hash, static_cast<uint8_t>(value & 0xFFu));
  hash = Fnv1aByte(hash, static_cast<uint8_t>((value >> 8u) & 0xFFu));
  hash = Fnv1aByte(hash, static_cast<uint8_t>((value >> 16u) & 0xFFu));
  hash = Fnv1aByte(hash, static_cast<uint8_t>((value >> 24u) & 0xFFu));
  return hash;
}

constexpr size_t HashU64(size_t hash, uint64_t value) noexcept {
  hash = HashU32(hash, static_cast<uint32_t>(value & 0xFFFFFFFFu));
  hash = HashU32(hash, static_cast<uint32_t>(value >> 32u));
  return hash;
}

constexpr size_t HashBlendKey(size_t hash, const NativeBlendKey& b) noexcept {
  hash = Fnv1aByte(hash, static_cast<uint8_t>(b.enable_blend ? 1u : 0u));
  hash = Fnv1aByte(hash, b.color_src);
  hash = Fnv1aByte(hash, b.color_dst);
  hash = Fnv1aByte(hash, b.color_op);
  hash = Fnv1aByte(hash, b.alpha_src);
  hash = Fnv1aByte(hash, b.alpha_dst);
  hash = Fnv1aByte(hash, b.alpha_op);
  hash = Fnv1aByte(hash, b.write_mask);
  return hash;
}

void FillBlendStateDesc(SDL_GPUColorTargetBlendState& dst,
                        const NativeBlendKey& blend_key) noexcept {
  dst.enable_blend = blend_key.enable_blend;
  dst.enable_color_write_mask = true;
  dst.color_write_mask = static_cast<SDL_GPUColorComponentFlags>(blend_key.write_mask & 0x0Fu);
  if (blend_key.enable_blend) {
    dst.src_color_blendfactor = ToSdlBlendFactor(blend_key.color_src, SDL_GPU_BLENDFACTOR_ONE);
    dst.dst_color_blendfactor = ToSdlBlendFactor(blend_key.color_dst, SDL_GPU_BLENDFACTOR_ZERO);
    dst.color_blend_op = ToSdlBlendOp(blend_key.color_op);
    dst.src_alpha_blendfactor = ToSdlBlendFactor(blend_key.alpha_src, SDL_GPU_BLENDFACTOR_ONE);
    dst.dst_alpha_blendfactor = ToSdlBlendFactor(blend_key.alpha_dst, SDL_GPU_BLENDFACTOR_ZERO);
    dst.alpha_blend_op = ToSdlBlendOp(blend_key.alpha_op);
  } else {
    dst.src_color_blendfactor = SDL_GPU_BLENDFACTOR_ONE;
    dst.dst_color_blendfactor = SDL_GPU_BLENDFACTOR_ZERO;
    dst.color_blend_op = SDL_GPU_BLENDOP_ADD;
    dst.src_alpha_blendfactor = SDL_GPU_BLENDFACTOR_ONE;
    dst.dst_alpha_blendfactor = SDL_GPU_BLENDFACTOR_ZERO;
    dst.alpha_blend_op = SDL_GPU_BLENDOP_ADD;
  }
}

void FillDefaultStencilOps(SDL_GPUStencilOpState& st) noexcept {
  st.fail_op = SDL_GPU_STENCILOP_KEEP;
  st.pass_op = SDL_GPU_STENCILOP_KEEP;
  st.depth_fail_op = SDL_GPU_STENCILOP_KEEP;
  st.compare_op = SDL_GPU_COMPAREOP_ALWAYS;
}

uint32_t PackPsTexSwizzle(const Draw3DTexBinding& binding) noexcept {
  if (binding.tex_key == 0u && binding.rt_alias == 0u) {
    return 0u;
  }
  if (IsIdentityUnsignedTexSwizzle(binding.swizzle, binding.sign_mode)) {
    return 0u;
  }
  uint32_t packed = kTexSwizValidFlag | (binding.is_unorm_signed_int ? kTexSwizSignedIntFlag : 0u);
  for (uint32_t c = 0u; c < 4u; ++c) {
    packed |= static_cast<uint32_t>(binding.swizzle[c] & 0x07u) << (c * 3u);
    packed |= static_cast<uint32_t>(binding.sign_mode[c] & 0x03u) << (12u + c * 2u);
  }
  return packed;
}

ScaledRect ScaleAndClampRect(const int32_t guest_rect[4],
                             uint32_t guest_w,
                             uint32_t guest_h,
                             uint32_t native_w,
                             uint32_t native_h) noexcept {
  if (guest_w == 0u || guest_h == 0u || native_w == 0u || native_h == 0u) {
    return {};
  }
  const double sx = static_cast<double>(native_w) / static_cast<double>(guest_w);
  const double sy = static_cast<double>(native_h) / static_cast<double>(guest_h);
  const int64_t max_w = static_cast<int64_t>(native_w);
  const int64_t max_h = static_cast<int64_t>(native_h);
  const auto clamp_coord = [](double value, int64_t max_val) -> int32_t {
    const double clamped = std::clamp(value, 0.0, static_cast<double>(max_val));
    return static_cast<int32_t>(std::clamp<long long>(std::llround(clamped), 0, max_val));
  };
  const int32_t x0 = clamp_coord(static_cast<double>(guest_rect[0]) * sx, max_w);
  const int32_t y0 = clamp_coord(static_cast<double>(guest_rect[1]) * sy, max_h);
  const int32_t x1 = clamp_coord(static_cast<double>(guest_rect[2]) * sx, max_w);
  const int32_t y1 = clamp_coord(static_cast<double>(guest_rect[3]) * sy, max_h);
  if (x1 <= x0 || y1 <= y0) {
    return {};
  }
  return ScaledRect{x0, y0, x1 - x0, y1 - y0};
}

SDL_GPUTexture* CreateTextureWithType(SDL_GPUDevice* device,
                                      SDL_GPUTextureType type,
                                      SDL_GPUTextureFormat format,
                                      SDL_GPUTextureUsageFlags usage,
                                      uint32_t width,
                                      uint32_t height,
                                      uint32_t layer_count_or_depth,
                                      uint32_t num_levels = 1u) {
  SDL_GPUTextureCreateInfo info{};
  info.type = type;
  info.format = format;
  info.usage = usage;
  info.width = width;
  info.height = height;
  info.layer_count_or_depth = layer_count_or_depth;
  info.num_levels = std::max(1u, num_levels);
  info.sample_count = SDL_GPU_SAMPLECOUNT_1;
  return SDL_CreateGPUTexture(device, &info);
}

SDL_GPUTexture* CreateTexture2D(SDL_GPUDevice* device,
                                SDL_GPUTextureFormat format,
                                SDL_GPUTextureUsageFlags usage,
                                uint32_t width,
                                uint32_t height) {
  return CreateTextureWithType(device, SDL_GPU_TEXTURETYPE_2D, format, usage, width, height, 1u);
}

uint32_t ComputeGrowSize(uint32_t current, uint32_t needed, uint32_t min_size) noexcept {
  uint64_t next = std::max<uint64_t>(current, min_size);
  if (next < needed) {
    const uint64_t doubled = static_cast<uint64_t>(current) * 2u;
    next = std::max<uint64_t>(needed, std::max<uint64_t>(doubled, min_size));
  }
  if (next > std::numeric_limits<uint32_t>::max()) {
    return needed;
  }
  return static_cast<uint32_t>(next);
}

}  // namespace

size_t Doa4NativeBackend::SamplerKeyHash::operator()(const NativeSamplerKey& k) const noexcept {
  size_t hash = Fnv1aInit();
  hash = Fnv1aByte(hash, k.clamp_u);
  hash = Fnv1aByte(hash, k.clamp_v);
  hash = Fnv1aByte(hash, k.clamp_w);
  hash = Fnv1aByte(hash, k.mag_linear);
  hash = Fnv1aByte(hash, k.min_linear);
  hash = Fnv1aByte(hash, k.mip_filter);
  hash = Fnv1aByte(hash, k.aniso_filter);
  hash = Fnv1aByte(hash, k.min_lod);
  hash = Fnv1aByte(hash, k.max_lod);
  return hash;
}

size_t Doa4NativeBackend::PipelineKeyHash::operator()(const PipelineKey& k) const noexcept {
  size_t hash = Fnv1aInit();
  hash = Fnv1aByte(hash, static_cast<uint8_t>(k.shader_kind));
  hash = HashBlendKey(hash, k.blend_key);
  hash = HashU32(hash, static_cast<uint32_t>(k.format));
  return hash;
}

size_t Doa4NativeBackend::HelperPipelineKeyHash::operator()(
    const HelperPipelineKey& k) const noexcept {
  size_t hash = Fnv1aInit();
  hash = Fnv1aByte(hash, k.kind);
  hash = Fnv1aByte(hash, static_cast<uint8_t>(k.has_color ? 1u : 0u));
  hash = HashU32(hash, static_cast<uint32_t>(k.color_fmt));
  hash = Fnv1aByte(hash, static_cast<uint8_t>(k.has_depth ? 1u : 0u));
  hash = Fnv1aByte(hash, k.color_write_mask);
  hash = Fnv1aByte(hash, static_cast<uint8_t>(k.clear_depth ? 1u : 0u));
  hash = Fnv1aByte(hash, static_cast<uint8_t>(k.clear_stencil ? 1u : 0u));
  return hash;
}

size_t Doa4NativeBackend::Tier2PipelineKeyHash::operator()(
    const Tier2PipelineKey& k) const noexcept {
  size_t hash = Fnv1aInit();
  hash = HashU64(hash, k.vs_shader_id);
  hash = HashU64(hash, k.ps_shader_id);
  hash = HashU32(hash, static_cast<uint32_t>(k.color_fmt));
  hash = Fnv1aByte(hash, static_cast<uint8_t>(k.has_color ? 1u : 0u));
  hash = HashU32(hash, static_cast<uint32_t>(k.depth_fmt));
  hash = Fnv1aByte(hash, static_cast<uint8_t>(k.has_depth ? 1u : 0u));
  hash = HashBlendKey(hash, k.blend_key);
  hash = Fnv1aByte(hash, static_cast<uint8_t>(k.ds_key.enable_depth_test ? 1u : 0u));
  hash = Fnv1aByte(hash, static_cast<uint8_t>(k.ds_key.enable_depth_write ? 1u : 0u));
  hash = Fnv1aByte(hash, k.ds_key.depth_func);
  hash = Fnv1aByte(hash, static_cast<uint8_t>(k.ds_key.enable_stencil_test ? 1u : 0u));
  hash = Fnv1aByte(hash, k.ds_key.front_stencil_func);
  hash = Fnv1aByte(hash, k.ds_key.front_fail_op);
  hash = Fnv1aByte(hash, k.ds_key.front_pass_op);
  hash = Fnv1aByte(hash, k.ds_key.front_depth_fail_op);
  hash = Fnv1aByte(hash, k.ds_key.back_stencil_func);
  hash = Fnv1aByte(hash, k.ds_key.back_fail_op);
  hash = Fnv1aByte(hash, k.ds_key.back_pass_op);
  hash = Fnv1aByte(hash, k.ds_key.back_depth_fail_op);
  hash = Fnv1aByte(hash, k.ds_key.stencil_compare_mask);
  hash = Fnv1aByte(hash, k.ds_key.stencil_write_mask);
  hash = Fnv1aByte(hash, k.rast_key.cull_mode);
  hash = Fnv1aByte(hash, static_cast<uint8_t>(k.rast_key.front_face_cw ? 1u : 0u));
  hash = Fnv1aByte(hash, static_cast<uint8_t>(k.rast_key.fill_wireframe ? 1u : 0u));
  hash = Fnv1aByte(hash, static_cast<uint8_t>(k.rast_key.enable_depth_bias ? 1u : 0u));
  hash = HashU32(hash, k.rast_key.depth_bias_constant_bits);
  hash = HashU32(hash, k.rast_key.slope_scale_depth_bias_bits);
  hash = Fnv1aByte(hash, static_cast<uint8_t>(k.rast_key.enable_depth_clip ? 1u : 0u));
  hash = Fnv1aByte(hash, static_cast<uint8_t>(k.topology));
  hash = Fnv1aByte(hash, k.slope_bias_scale);
  return hash;
}

size_t Doa4NativeBackend::Tier2ShaderKeyHash::operator()(const Tier2ShaderKey& k) const noexcept {
  size_t hash = Fnv1aInit();
  hash = HashU32(hash, k.handle);
  hash = HashU64(hash, k.generation);
  hash = HashU64(hash, k.decl_hash);
  hash = Fnv1aByte(hash, static_cast<uint8_t>(k.force_positional_interp ? 1u : 0u));
  hash = Fnv1aByte(hash, static_cast<uint8_t>(k.filter_vs_to_ps_semantics ? 1u : 0u));
  hash = Fnv1aByte(hash, static_cast<uint8_t>(k.enable_alpha_test ? 1u : 0u));
  hash = Fnv1aByte(hash, k.ps_required_sems_count);
  for (uint8_t i = 0u; i < k.ps_required_sems_count; ++i) {
    hash = Fnv1aByte(hash, k.ps_required_sems[i]);
  }
  return hash;
}

size_t Doa4NativeBackend::ReadyDrawShaderKeyHash::operator()(
    const ReadyDrawShaderKey& k) const noexcept {
  size_t hash = Fnv1aInit();
  hash = HashU32(hash, k.vs_handle);
  hash = HashU32(hash, k.ps_handle);
  hash = HashU64(hash, k.decl_hash);
  hash = Fnv1aByte(hash, static_cast<uint8_t>(k.enable_alpha_test ? 1u : 0u));
  return hash;
}

size_t Doa4NativeBackend::TexPoolKeyHash::operator()(const TexPoolKey& k) const noexcept {
  size_t hash = Fnv1aInit();
  hash = HashU32(hash, k.width);
  hash = HashU32(hash, k.height);
  hash = HashU32(hash, k.depth_or_layers);
  hash = HashU32(hash, k.num_levels);
  hash = HashU32(hash, static_cast<uint32_t>(k.format));
  hash = Fnv1aByte(hash, static_cast<uint8_t>(k.dimension));
  return hash;
}

size_t Doa4NativeBackend::RtPoolKeyHash::operator()(const RtPoolKey& k) const noexcept {
  size_t hash = Fnv1aInit();
  hash = HashU32(hash, k.width);
  hash = HashU32(hash, k.height);
  hash = HashU32(hash, static_cast<uint32_t>(k.format));
  hash = HashU32(hash, k.usage);
  return hash;
}

Doa4NativeBackend::~Doa4NativeBackend() {
  Shutdown();
}

SDL_GPUShader* Doa4NativeBackend::CreateShaderFromBytecode(const ShaderBytecode& bc,
                                                           bool is_vertex) {
  if (!device_ || bc.data == nullptr || bc.size == 0u ||
      (shader_format_ == ShaderFormatKind::kSpirv && (bc.size % 4u) != 0u) ||
      (shader_format_ == ShaderFormatKind::kMsl && !IsValidMslPayload(bc.data, bc.size))) {
    if (!logged_missing_shaders_) {
      logged_missing_shaders_ = true;
      REXLOG_WARN(
          "[doa4][NATIVE] Tier 1 {} shader bytecode unavailable; draws will no-op",
          ShaderFormatDisplayName(shader_format_));
    }
    return nullptr;
  }

  SDL_GPUShaderCreateInfo info{};
  info.code_size = bc.size;
  info.code = bc.data;
  info.entrypoint = ShaderEntrypointName(shader_format_);
  info.format = ToSdlShaderFormat(shader_format_);
  info.stage = is_vertex ? SDL_GPU_SHADERSTAGE_VERTEX : SDL_GPU_SHADERSTAGE_FRAGMENT;
  info.num_samplers = bc.num_samplers;
  info.num_storage_textures = 0u;
  info.num_storage_buffers = 0u;
  info.num_uniform_buffers = bc.num_uniform_buffers;

  const auto sh_t0 = std::chrono::steady_clock::now();
  SDL_GPUShader* shader = SDL_CreateGPUShader(device_, &info);
  const uint64_t sh_us = ElapsedUs(sh_t0);
  stats_.create_shader_us += sh_us;
  if (!shader && !logged_missing_shaders_) {
    logged_missing_shaders_ = true;
    REXLOG_WARN("[doa4][NATIVE] SDL_CreateGPUShader failed (is_vertex={}): {}", is_vertex,
                SDL_GetError());
  }
  return shader;
}

SDL_GPUShader* Doa4NativeBackend::SelectFragmentShader(NativeShaderKind kind) const noexcept {
  switch (kind) {
    case NativeShaderKind::kBlitUntextured:
      return ps_untextured_;
    case NativeShaderKind::kBlitTextured:
    case NativeShaderKind::kBlit8Bit:
    case NativeShaderKind::kBlit8BitScreen:
      return ps_textured_;
    case NativeShaderKind::kBlitPaletted:
      return ps_paletted_;
    case NativeShaderKind::kYuvVideo:
      return ps_yuv_;
    case NativeShaderKind::kUnknown:
    default:
      return nullptr;
  }
}

SDL_GPUTexture* Doa4NativeBackend::GetFallbackTextureForDim(uint8_t dim) const noexcept {
  if (dim == 2u) {
    return white_3d_;
  }
  if (dim == 3u) {
    return white_cube_;
  }
  return white_tex_;
}

void Doa4NativeBackend::SetAnisoOverride(int32_t aniso_override) noexcept {
  aniso_override_.store(std::clamp<int32_t>(aniso_override, -1, 5), std::memory_order_relaxed);
}

void Doa4NativeBackend::SetShaderCacheDir(const std::filesystem::path& shader_cache_dir) {
  shader_cache_.SetCacheDirectory(shader_cache_dir);
  const std::filesystem::path version_dir = shader_cache_.GetCacheDirectory();
  if (version_dir.empty()) {
    {
      std::lock_guard<std::mutex> lock(variant_manifest_mutex_);
      variant_manifest_path_.clear();
      variant_manifest_loaded_ = false;
    }
    (void)LoadPipelineManifestForActiveFormat();
    return;
  }

  const std::filesystem::path manifest_path = version_dir / "variants.bin";
  bool need_variant_load = true;
  {
    std::lock_guard<std::mutex> lock(variant_manifest_mutex_);
    if (variant_manifest_loaded_ && variant_manifest_path_ == manifest_path) {
      need_variant_load = false;
    }
  }

  if (need_variant_load) {
    std::vector<ShaderVariantManifestEntry> loaded;
    (void)LoadShaderVariantManifest(manifest_path, loaded);

    std::lock_guard<std::mutex> lock(variant_manifest_mutex_);
    variant_manifest_path_ = manifest_path;
    variant_manifest_loaded_ = true;
    for (ShaderVariantManifestEntry& entry : loaded) {
      if (variant_manifest_total_entries_ >= kMaxVariantManifestEntries) {
        break;
      }
      auto& vec = variant_manifest_[entry.ucode_hash];
      bool dup = false;
      for (const ShaderVariantManifestEntry& existing : vec) {
        if (existing == entry) {
          dup = true;
          break;
        }
      }
      if (!dup) {
        vec.push_back(std::move(entry));
        ++variant_manifest_total_entries_;
      }
    }
  }

  if (LoadPipelineManifestForActiveFormat() && device_ != nullptr) {
    EnqueueStartupPipelinePrewarm();
  }
}

void Doa4NativeBackend::RecordObservedVsVariant(const Sha256Digest& ucode_hash,
                                                const GuestVertexDeclKey* decl,
                                                bool force_positional_interp,
                                                bool filter_vs_to_ps_semantics,
                                                const std::vector<uint8_t>& ps_required_sems) {
  ShaderVariantManifestEntry entry{};
  entry.ucode_hash = ucode_hash;
  entry.has_decl = (decl != nullptr);
  if (decl != nullptr) {
    if (decl->element_count > 32u) {
      return;
    }
    entry.decl.element_count = decl->element_count;
    for (uint32_t i = 0u; i < decl->element_count; ++i) {
      entry.decl.elements[i] = decl->elements[i];
    }
    std::memcpy(entry.decl.stream_strides_dwords, decl->stream_strides_dwords,
                sizeof(entry.decl.stream_strides_dwords));
  }
  entry.force_positional_interp = force_positional_interp;
  entry.filter_vs_to_ps_semantics = filter_vs_to_ps_semantics;
  if (filter_vs_to_ps_semantics) {
    entry.ps_required_semantics = ps_required_sems;
    std::sort(entry.ps_required_semantics.begin(), entry.ps_required_semantics.end());
    entry.ps_required_semantics.erase(
        std::unique(entry.ps_required_semantics.begin(), entry.ps_required_semantics.end()),
        entry.ps_required_semantics.end());
    if (entry.ps_required_semantics.size() > 32u) {
      return;
    }
  }

  std::lock_guard<std::mutex> lock(variant_manifest_mutex_);
  auto& vec = variant_manifest_[ucode_hash];
  for (const ShaderVariantManifestEntry& existing : vec) {
    if (existing == entry) {
      return;
    }
  }
  if (variant_manifest_total_entries_ >= kMaxVariantManifestEntries) {
    return;
  }
  vec.push_back(std::move(entry));
  ++variant_manifest_total_entries_;
  variant_manifest_dirty_ = true;
}

void Doa4NativeBackend::FlushVariantManifest() {
  std::filesystem::path path;
  std::vector<ShaderVariantManifestEntry> entries;
  {
    std::lock_guard<std::mutex> lock(variant_manifest_mutex_);
    if (!variant_manifest_dirty_ || variant_manifest_path_.empty()) {
      return;
    }
    path = variant_manifest_path_;
    entries.reserve(variant_manifest_total_entries_);
    for (const auto& [hash, vec] : variant_manifest_) {
      (void)hash;
      for (const ShaderVariantManifestEntry& e : vec) {
        entries.push_back(e);
      }
    }
    variant_manifest_dirty_ = false;
  }
  if (!SaveShaderVariantManifest(path, entries)) {
    std::lock_guard<std::mutex> lock(variant_manifest_mutex_);
    if (variant_manifest_path_ == path) {
      variant_manifest_dirty_ = true;
    }
  }
}

bool Doa4NativeBackend::LoadPipelineManifestForActiveFormat() {
  const std::filesystem::path version_dir = shader_cache_.GetCacheDirectory();
  const std::string_view filename = PipelineManifestFilename(shader_format_);
  if (version_dir.empty() || filename.empty()) {
    FlushPipelineManifest();
    std::lock_guard<std::mutex> lock(pipeline_manifest_mutex_);
    pipeline_manifest_path_.clear();
    pipeline_manifest_loaded_ = false;
    pipeline_manifest_dirty_ = false;
    pipeline_manifest_new_since_flush_ = 0u;
    pipeline_manifest_set_.clear();
    pipeline_manifest_ordered_.clear();
    return false;
  }

  const std::filesystem::path manifest_path = version_dir / filename;
  bool path_changed = false;
  {
    std::lock_guard<std::mutex> lock(pipeline_manifest_mutex_);
    if (pipeline_manifest_loaded_ && pipeline_manifest_path_ == manifest_path) {
      return false;
    }
    path_changed = !pipeline_manifest_path_.empty() && (pipeline_manifest_path_ != manifest_path);
  }

  if (path_changed) {
    FlushPipelineManifest();
  }

  std::vector<Tier2PipelineContentKey> loaded;
  (void)LoadPipelineManifest(manifest_path, loaded);

  std::lock_guard<std::mutex> lock(pipeline_manifest_mutex_);
  if (pipeline_manifest_loaded_ && pipeline_manifest_path_ == manifest_path) {
    return false;
  }
  if (!pipeline_manifest_path_.empty() && pipeline_manifest_path_ != manifest_path) {
    pipeline_manifest_set_.clear();
    pipeline_manifest_ordered_.clear();
    pipeline_manifest_dirty_ = false;
    pipeline_manifest_new_since_flush_ = 0u;
    pipeline_manifest_last_flush_ = std::chrono::steady_clock::now();
  } else if (pipeline_manifest_last_flush_ == std::chrono::steady_clock::time_point{}) {
    pipeline_manifest_last_flush_ = std::chrono::steady_clock::now();
  }
  pipeline_manifest_path_ = manifest_path;
  pipeline_manifest_loaded_ = true;
  for (const Tier2PipelineContentKey& entry : loaded) {
    if (pipeline_manifest_ordered_.size() >= kMaxPipelineManifestEntries) {
      break;
    }
    if (pipeline_manifest_set_.insert(entry).second) {
      pipeline_manifest_ordered_.push_back(entry);
    }
  }
  return true;
}

void Doa4NativeBackend::RecordObservedPipeline(const Tier2PipelineContentKey& raw_key) {
  const Tier2PipelineContentKey ckey = CanonicalizeTier2PipelineContentKey(raw_key);
  if (!IsValidTier2PipelineContentKey(ckey)) {
    return;
  }
  std::lock_guard<std::mutex> lock(pipeline_manifest_mutex_);
  if (pipeline_manifest_set_.contains(ckey)) {
    return;
  }
  if (pipeline_manifest_ordered_.size() >= kMaxPipelineManifestEntries) {
    return;
  }
  pipeline_manifest_set_.insert(ckey);
  pipeline_manifest_ordered_.push_back(ckey);
  pipeline_manifest_dirty_ = true;
  ++pipeline_manifest_new_since_flush_;
}

void Doa4NativeBackend::FlushPipelineManifest() {
  std::lock_guard<std::mutex> write_lock(pipeline_manifest_write_mutex_);
  std::filesystem::path path;
  std::vector<Tier2PipelineContentKey> entries;
  {
    std::lock_guard<std::mutex> lock(pipeline_manifest_mutex_);
    if (!pipeline_manifest_dirty_ || pipeline_manifest_path_.empty()) {
      return;
    }
    path = pipeline_manifest_path_;
    entries = pipeline_manifest_ordered_;
    pipeline_manifest_dirty_ = false;
    pipeline_manifest_new_since_flush_ = 0u;
    pipeline_manifest_last_flush_ = std::chrono::steady_clock::now();
  }
  if (!SavePipelineManifest(path, entries)) {
    std::lock_guard<std::mutex> lock(pipeline_manifest_mutex_);
    if (pipeline_manifest_path_ == path) {
      pipeline_manifest_dirty_ = true;
    }
  }
}

void Doa4NativeBackend::MaybeSchedulePeriodicPipelineManifestFlush() {
  if (pipeline_manifest_flush_queued_.load(std::memory_order_acquire)) {
    return;
  }
  bool should_flush = false;
  {
    std::lock_guard<std::mutex> lock(pipeline_manifest_mutex_);
    if (!pipeline_manifest_dirty_ || pipeline_manifest_path_.empty()) {
      return;
    }
    uint64_t elapsed_ms = 0u;
    if (pipeline_manifest_last_flush_ != std::chrono::steady_clock::time_point{}) {
      const auto dt = std::chrono::duration_cast<std::chrono::milliseconds>(
                          std::chrono::steady_clock::now() - pipeline_manifest_last_flush_)
                          .count();
      elapsed_ms = (dt > 0) ? static_cast<uint64_t>(dt) : 0u;
    }
    should_flush = ShouldFlushPipelineManifest(
        pipeline_manifest_dirty_, pipeline_manifest_new_since_flush_, elapsed_ms);
  }
  if (!should_flush) {
    return;
  }
  bool expected = false;
  if (!pipeline_manifest_flush_queued_.compare_exchange_strong(
          expected, true, std::memory_order_acq_rel, std::memory_order_acquire)) {
    return;
  }
  bool queued = false;
  {
    std::lock_guard<std::mutex> lock(prewarm_mutex_);
    if (!prewarm_stop_ && !prewarm_workers_.empty()) {
      PrewarmJob job{};
      job.is_manifest_flush = true;
      prewarm_queue_.push_back(std::move(job));
      queued = true;
    }
  }
  if (queued) {
    prewarm_cv_.notify_one();
  } else {
    pipeline_manifest_flush_queued_.store(false, std::memory_order_release);
  }
}

void Doa4NativeBackend::RegisterGuestShader(uint32_t handle, ParsedGuestShader shader) {
  if (handle == 0u) {
    return;
  }
  auto ptr = std::make_shared<const ParsedGuestShader>(std::move(shader));
  {
    std::lock_guard<std::mutex> lock(guest_shaders_mutex_);
    const uint64_t gen = next_guest_shader_gen_++;
    if (guest_shaders_.contains(handle)) {
      pending_shader_evictions_.push_back(handle);
    }
    guest_shaders_[handle] = GuestShaderEntry{ptr, gen};
    guest_shaders_version_.fetch_add(1u, std::memory_order_release);
  }
  if (ptr->stage == XenosShaderStage::kPixel) {
    // Skip wasting background worker compiles on shaders served directly by Tier 1 overrides.
    Tier1OverrideShader t1_probe{};
    if (TryMatchTier1OverrideForGuest(*ptr, shader_format_, false, ptr->no_remap, &t1_probe) &&
        t1_probe.bytecode.data != nullptr && t1_probe.bytecode.size > 0u) {
      return;
    }
    bool notify = false;
    {
      std::lock_guard<std::mutex> lock(prewarm_mutex_);
      if (!prewarm_stop_ && !prewarm_workers_.empty() &&
          prewarm_shader_jobs_queued_ < kMaxPrewarmQueueSize) {
        PrewarmJob job;
        job.parsed = std::move(ptr);
        job.force_positional_interp = job.parsed->no_remap;
        prewarm_queue_.push_back(std::move(job));
        ++prewarm_shader_jobs_queued_;
        notify = true;
      }
    }
    if (notify) {
      prewarm_cv_.notify_one();
    }
  } else if (ptr->stage == XenosShaderStage::kVertex) {
    std::vector<ShaderVariantManifestEntry> variants;
    {
      std::lock_guard<std::mutex> lock(variant_manifest_mutex_);
      if (auto it = variant_manifest_.find(ptr->ucode_hash); it != variant_manifest_.end()) {
        variants = it->second;
      }
    }
    if (!variants.empty()) {
      size_t pushed = 0u;
      {
        std::lock_guard<std::mutex> lock(prewarm_mutex_);
        if (!prewarm_stop_ && !prewarm_workers_.empty()) {
          for (const ShaderVariantManifestEntry& v : variants) {
            if (prewarm_shader_jobs_queued_ >= kMaxPrewarmQueueSize) {
              break;
            }
            PrewarmJob job;
            job.parsed = ptr;
            job.has_decl = v.has_decl;
            if (v.has_decl) {
              job.decl = v.decl;
            }
            job.force_positional_interp = v.force_positional_interp;
            job.filter_vs_to_ps_semantics = v.filter_vs_to_ps_semantics;
            job.ps_required_sems = v.ps_required_semantics;
            prewarm_queue_.push_back(std::move(job));
            ++prewarm_shader_jobs_queued_;
            ++pushed;
          }
        }
      }
      if (pushed == 1u) {
        prewarm_cv_.notify_one();
      } else if (pushed > 1u) {
        prewarm_cv_.notify_all();
      }
    }
  }
}

void Doa4NativeBackend::EvictGuestShader(uint32_t handle) {
  if (handle == 0u) {
    return;
  }
  std::lock_guard<std::mutex> lock(guest_shaders_mutex_);
  guest_shaders_.erase(handle);
  pending_shader_evictions_.push_back(handle);
  guest_shaders_version_.fetch_add(1u, std::memory_order_release);
}

void Doa4NativeBackend::ClearGuestShaders() {
  {
    std::lock_guard<std::mutex> lock(guest_shaders_mutex_);
    for (const auto& [handle, entry] : guest_shaders_) {
      (void)entry;
      pending_shader_evictions_.push_back(handle);
    }
    guest_shaders_.clear();
    guest_shaders_version_.fetch_add(1u, std::memory_order_release);
  }
  {
    std::lock_guard<std::mutex> lock(prewarm_mutex_);
    // Only drop unstarted guest-shader pre-warm jobs; preserve startup PSO prewarm,
    // compiler warmup, and async manifest flush jobs (and never drop BatchLatch jobs).
    std::erase_if(prewarm_queue_, [](const PrewarmJob& job) {
      return !job.is_pso_prewarm && !job.is_warmup && !job.is_manifest_flush;
    });
    prewarm_shader_jobs_queued_ = 0u;
  }
}

uint64_t Doa4NativeBackend::EvictedFeedbackGen() const noexcept {
  return evicted_feedback_gen_.load(std::memory_order_acquire);
}

bool Doa4NativeBackend::DrainEvictedFeedback(uint64_t& io_last_gen,
                                             std::vector<uint64_t>& out_tex_keys,
                                             std::vector<uint64_t>& out_vb_keys,
                                             std::vector<uint64_t>& out_ib_keys) {
  if (evicted_feedback_gen_.load(std::memory_order_acquire) == io_last_gen) {
    out_tex_keys.clear();
    out_vb_keys.clear();
    out_ib_keys.clear();
    return false;
  }
  std::lock_guard<std::mutex> lock(evicted_feedback_mutex_);
  return evicted_feedback_.Drain(io_last_gen, out_tex_keys, out_vb_keys, out_ib_keys);
}

void Doa4NativeBackend::StartPrewarmWorkers() {
  StopPrewarmWorkers();
  const unsigned hw = std::thread::hardware_concurrency();
  const unsigned worker_count = ComputeNativePrewarmWorkerCount(hw);
  bool notify_warmup = false;
  {
    std::lock_guard<std::mutex> lock(prewarm_mutex_);
    prewarm_stop_ = false;
    prewarm_stop_flag_.store(false, std::memory_order_release);
    prewarm_workers_.reserve(worker_count);
    for (unsigned i = 0u; i < worker_count; ++i) {
      prewarm_workers_.emplace_back(&Doa4NativeBackend::PrewarmWorkerLoop, this);
    }
    if (shader_format_ == ShaderFormatKind::kSpirv ||
        shader_format_ == ShaderFormatKind::kMsl) {
      PrewarmJob warmup{};
      warmup.is_warmup = true;
      prewarm_queue_.push_back(std::move(warmup));
      notify_warmup = true;
    }
  }
  if (notify_warmup) {
    prewarm_cv_.notify_one();
  }
}

void Doa4NativeBackend::StopPrewarmWorkers() {
  prewarm_stop_flag_.store(true, std::memory_order_release);
  std::vector<std::thread> workers;
  {
    std::lock_guard<std::mutex> lock(prewarm_mutex_);
    prewarm_stop_ = true;
    prewarm_queue_.clear();
    prewarm_shader_jobs_queued_ = 0u;
    prewarm_pso_jobs_queued_ = 0u;
    workers = std::move(prewarm_workers_);
    prewarm_workers_.clear();
  }
  prewarm_cv_.notify_all();
  for (std::thread& t : workers) {
    if (t.joinable()) {
      t.join();
    }
  }
  {
    std::lock_guard<std::mutex> lock(prewarm_mutex_);
    while (!batch_queue_.empty()) {
      PrewarmJob job = std::move(batch_queue_.front());
      batch_queue_.pop_front();
      if (job.latch) {
        job.latch->SignalOne();
      }
    }
    prewarm_stop_ = false;
  }
  pipeline_manifest_flush_queued_.store(false, std::memory_order_release);
}

void Doa4NativeBackend::PrewarmWorkerLoop() {
  for (;;) {
    PrewarmJob job;
    {
      std::unique_lock<std::mutex> lock(prewarm_mutex_);
      prewarm_cv_.wait(lock, [this]() {
        return prewarm_stop_ || !batch_queue_.empty() || !prewarm_queue_.empty();
      });
      if (!batch_queue_.empty()) {
        job = std::move(batch_queue_.front());
        batch_queue_.pop_front();
      } else if (prewarm_stop_) {
        return;
      } else {
        job = std::move(prewarm_queue_.front());
        prewarm_queue_.pop_front();
        if (job.is_pso_prewarm) {
          if (prewarm_pso_jobs_queued_ > 0u) {
            --prewarm_pso_jobs_queued_;
          }
        } else if (job.parsed) {
          if (prewarm_shader_jobs_queued_ > 0u) {
            --prewarm_shader_jobs_queued_;
          }
        }
      }
    }
    ExecutePrewarmJob(job);
  }
}

void Doa4NativeBackend::EnqueueStartupPipelinePrewarm() {
  if (!device_ || !SupportsParallelPipelineCreation(is_d3d12_, shader_format_)) {
    return;
  }
  {
    std::lock_guard<std::mutex> lock(prewarm_mutex_);
    if (prewarm_stop_ || prewarm_workers_.empty()) {
      return;
    }
  }

  const uint8_t active_depth_kind = static_cast<uint8_t>(main_depth_kind_);
  const int32_t active_depth_fmt = main_depth_format_;
  std::vector<Tier2PipelineContentKey> candidates;
  {
    std::lock_guard<std::mutex> lock(pipeline_manifest_mutex_);
    if (pipeline_manifest_ordered_.empty()) {
      return;
    }
    candidates.reserve(pipeline_manifest_ordered_.size());
    for (const Tier2PipelineContentKey& entry : pipeline_manifest_ordered_) {
      if (entry.main_depth_kind != active_depth_kind) {
        continue;
      }
      if (entry.has_depth && entry.depth_fmt != active_depth_fmt) {
        continue;
      }
      candidates.push_back(entry);
    }
  }
  if (candidates.empty()) {
    return;
  }

  size_t pushed = 0u;
  {
    std::lock_guard<std::mutex> lock(prewarm_mutex_);
    if (prewarm_stop_ || prewarm_workers_.empty()) {
      return;
    }
    for (const Tier2PipelineContentKey& ckey : candidates) {
      if (prewarm_pso_jobs_queued_ >= kMaxPipelineManifestEntries) {
        break;
      }
      PrewarmJob job{};
      job.is_pso_prewarm = true;
      job.pso_key = ckey;
      prewarm_queue_.push_back(std::move(job));
      ++prewarm_pso_jobs_queued_;
      ++pushed;
    }
  }
  if (pushed == 1u) {
    prewarm_cv_.notify_one();
  } else if (pushed > 1u) {
    prewarm_cv_.notify_all();
  }
  if (pushed > 0u) {
    REXLOG_INFO("[doa4][NATIVE] queued {} startup Tier 2 PSO prewarm jobs ({})", pushed,
                ShaderFormatDisplayName(shader_format_));
  }
}

SDL_GPUShader* Doa4NativeBackend::MaterializePrewarmShader(PipelineShaderSource source,
                                                           const Sha256Digest& key,
                                                           XenosShaderStage stage,
                                                           bool& out_owned) {
  out_owned = false;
  if (!device_ || prewarm_stop_flag_.load(std::memory_order_acquire)) {
    return nullptr;
  }
  if (source == PipelineShaderSource::kDummyDepth) {
    if (stage != XenosShaderStage::kPixel || !ps_dummy_depth_) {
      return nullptr;
    }
    return ps_dummy_depth_;
  }

  const SDL_GPUShaderStage sdl_stage = (stage == XenosShaderStage::kVertex)
                                           ? SDL_GPU_SHADERSTAGE_VERTEX
                                           : SDL_GPU_SHADERSTAGE_FRAGMENT;
  if (source == PipelineShaderSource::kTier1Override) {
    Tier1OverrideShader tier1{};
    if (!LookupTier1OverrideByHash(stage, shader_format_, key, &tier1) ||
        tier1.bytecode.data == nullptr || tier1.bytecode.size == 0u ||
        (shader_format_ == ShaderFormatKind::kSpirv && (tier1.bytecode.size % 4u) != 0u) ||
        (shader_format_ == ShaderFormatKind::kMsl &&
         !IsValidMslPayload(tier1.bytecode.data, tier1.bytecode.size))) {
      return nullptr;
    }
    if (prewarm_stop_flag_.load(std::memory_order_acquire)) {
      return nullptr;
    }
    SDL_GPUShaderCreateInfo info{};
    info.code_size = tier1.bytecode.size;
    info.code = tier1.bytecode.data;
    info.entrypoint = ShaderEntrypointName(shader_format_);
    info.format = ToSdlShaderFormat(shader_format_);
    info.stage = sdl_stage;
    info.num_samplers = tier1.bytecode.num_samplers;
    info.num_storage_textures = 0u;
    info.num_storage_buffers = static_cast<uint32_t>(tier1.vfetch_buffers.size());
    info.num_uniform_buffers = tier1.bytecode.num_uniform_buffers;
    SDL_GPUShader* shader = SDL_CreateGPUShader(device_, &info);
    if (shader) {
      out_owned = true;
    }
    return shader;
  }

  if (source == PipelineShaderSource::kDiskCache) {
    const CompiledTier2Shader compiled =
        shader_cache_.LoadCachedByDigest(key, stage, shader_format_);
    if (!compiled.ok || compiled.dxbc.empty() ||
        (shader_format_ == ShaderFormatKind::kSpirv && (compiled.dxbc.size() % 4u) != 0u) ||
        (shader_format_ == ShaderFormatKind::kMsl &&
         !IsValidMslPayload(compiled.dxbc.data(), compiled.dxbc.size()))) {
      return nullptr;
    }
    if (prewarm_stop_flag_.load(std::memory_order_acquire)) {
      return nullptr;
    }
    SDL_GPUShaderCreateInfo info{};
    info.code_size = compiled.dxbc.size();
    info.code = compiled.dxbc.data();
    info.entrypoint = ShaderEntrypointName(shader_format_);
    info.format = ToSdlShaderFormat(shader_format_);
    info.stage = sdl_stage;
    info.num_samplers = compiled.num_samplers;
    info.num_storage_textures = 0u;
    info.num_storage_buffers = compiled.num_storage_buffers;
    info.num_uniform_buffers = compiled.num_uniform_buffers;
    SDL_GPUShader* shader = SDL_CreateGPUShader(device_, &info);
    if (shader) {
      out_owned = true;
    }
    return shader;
  }

  return nullptr;
}

void Doa4NativeBackend::ExecutePrewarmPsoJob(const Tier2PipelineContentKey& raw_ckey) {
  if (prewarm_stop_flag_.load(std::memory_order_acquire) || !device_ ||
      !SupportsParallelPipelineCreation(is_d3d12_, shader_format_)) {
    return;
  }
  const Tier2PipelineContentKey ckey = CanonicalizeTier2PipelineContentKey(raw_ckey);
  if (!IsValidTier2PipelineContentKey(ckey)) {
    return;
  }

  std::shared_ptr<InFlightPsoEntry> flight;
  {
    std::lock_guard<std::mutex> lock(prewarmed_pipelines_mutex_);
    if (prewarmed_pipelines_.contains(ckey) || adopted_pso_keys_.contains(ckey) ||
        in_flight_psos_.contains(ckey)) {
      return;
    }
    flight = std::make_shared<InFlightPsoEntry>();
    in_flight_psos_.emplace(ckey, flight);
  }

  struct InFlightPsoGuard {
    Doa4NativeBackend* self;
    const Tier2PipelineContentKey& key;
    std::shared_ptr<InFlightPsoEntry> entry;
    bool finished = false;

    void PublishAndFinish(SDL_GPUGraphicsPipeline* pipe) {
      SDL_GPUGraphicsPipeline* to_release = nullptr;
      {
        std::lock_guard<std::mutex> lock(self->prewarmed_pipelines_mutex_);
        if (pipe != nullptr) {
          if (!self->prewarm_stop_flag_.load(std::memory_order_acquire) &&
              !self->prewarmed_pipelines_.contains(key) &&
              !self->adopted_pso_keys_.contains(key)) {
            try {
              self->prewarmed_pipelines_.emplace(key, pipe);
              self->prewarmed_psos_built_.fetch_add(1u, std::memory_order_relaxed);
            } catch (...) {
              to_release = pipe;
            }
          } else {
            to_release = pipe;
          }
        }
        if (auto it = self->in_flight_psos_.find(key);
            it != self->in_flight_psos_.end() && it->second == entry) {
          self->in_flight_psos_.erase(it);
        }
      }
      if (to_release != nullptr) {
        SDL_ReleaseGPUGraphicsPipeline(self->device_, to_release);
      }
      {
        std::lock_guard<std::mutex> elock(entry->m);
        entry->done = true;
      }
      entry->cv.notify_all();
      finished = true;
    }

    ~InFlightPsoGuard() {
      if (finished) {
        return;
      }
      try {
        std::lock_guard<std::mutex> lock(self->prewarmed_pipelines_mutex_);
        if (auto it = self->in_flight_psos_.find(key);
            it != self->in_flight_psos_.end() && it->second == entry) {
          self->in_flight_psos_.erase(it);
        }
      } catch (...) {
      }
      {
        std::lock_guard<std::mutex> elock(entry->m);
        entry->done = true;
      }
      entry->cv.notify_all();
    }
  } flight_guard{this, ckey, flight};

  struct ScopedTempShader {
    SDL_GPUDevice* dev = nullptr;
    SDL_GPUShader* shader = nullptr;
    bool owned = false;
    void Reset() noexcept {
      if (owned && shader != nullptr && dev != nullptr) {
        SDL_ReleaseGPUShader(dev, shader);
      }
      shader = nullptr;
      owned = false;
    }
    ~ScopedTempShader() { Reset(); }
  };

  ScopedTempShader vs_temp{device_, nullptr, false};
  vs_temp.shader = MaterializePrewarmShader(ckey.vs_source, ckey.vs_key, XenosShaderStage::kVertex,
                                            vs_temp.owned);
  if (!vs_temp.shader || prewarm_stop_flag_.load(std::memory_order_acquire)) {
    return;
  }

  ScopedTempShader ps_temp{device_, nullptr, false};
  ps_temp.shader = MaterializePrewarmShader(ckey.ps_source, ckey.ps_key, XenosShaderStage::kPixel,
                                            ps_temp.owned);
  if (!ps_temp.shader || prewarm_stop_flag_.load(std::memory_order_acquire)) {
    return;
  }

  SDL_GPUColorTargetDescription color_desc{};
  SDL_GPUGraphicsPipelineCreateInfo pso_info{};
  BuildTier2PipelineCreateInfo(ckey, vs_temp.shader, ps_temp.shader, color_desc, pso_info);
  SDL_GPUGraphicsPipeline* pipe = SDL_CreateGPUGraphicsPipeline(device_, &pso_info);

  // Immediately release owned temporary shaders (never ps_dummy_depth_).
  ps_temp.Reset();
  vs_temp.Reset();

  if (pipe == nullptr) {
    return;
  }
  if (prewarm_stop_flag_.load(std::memory_order_acquire)) {
    SDL_ReleaseGPUGraphicsPipeline(device_, pipe);
    return;
  }
  flight_guard.PublishAndFinish(pipe);
}

bool Doa4NativeBackend::TryAdoptPrewarmedPipeline(const Tier2PipelineContentKey& ckey,
                                                  SDL_GPUGraphicsPipeline** out_pipeline,
                                                  uint64_t* out_wait_us) {
  if (out_wait_us != nullptr) {
    *out_wait_us = 0u;
  }
  if (out_pipeline == nullptr) {
    return false;
  }
  *out_pipeline = nullptr;

  std::shared_ptr<InFlightPsoEntry> flight;
  {
    std::lock_guard<std::mutex> lock(prewarmed_pipelines_mutex_);
    if (auto it = prewarmed_pipelines_.find(ckey); it != prewarmed_pipelines_.end()) {
      *out_pipeline = it->second;
      prewarmed_pipelines_.erase(it);
      adopted_pso_keys_.insert(ckey);
      if (*out_pipeline != nullptr) {
        stats_.prewarmed_pso_hits += 1u;
        return true;
      }
      return false;
    }
    if (auto fit = in_flight_psos_.find(ckey); fit != in_flight_psos_.end()) {
      flight = fit->second;
    } else {
      adopted_pso_keys_.insert(ckey);
      return false;
    }
  }

  if (flight) {
    const auto wait_t0 = std::chrono::steady_clock::now();
    std::unique_lock<std::mutex> wait_lock(flight->m);
    flight->cv.wait(wait_lock, [&flight]() { return flight->done; });
    const uint64_t wait_us = ElapsedUs(wait_t0);
    if (out_wait_us != nullptr) {
      *out_wait_us = wait_us;
    }
  }

  {
    std::lock_guard<std::mutex> lock(prewarmed_pipelines_mutex_);
    adopted_pso_keys_.insert(ckey);
    if (auto it = prewarmed_pipelines_.find(ckey); it != prewarmed_pipelines_.end()) {
      *out_pipeline = it->second;
      prewarmed_pipelines_.erase(it);
      if (*out_pipeline != nullptr) {
        stats_.prewarmed_pso_hits += 1u;
        return true;
      }
    }
  }
  return false;
}

void Doa4NativeBackend::ExecutePrewarmJob(const PrewarmJob& job) {
  struct LatchGuard {
    BatchLatch* latch;
    ~LatchGuard() {
      if (latch) {
        latch->SignalOne();
      }
    }
  } guard{job.latch.get()};

  if (job.is_warmup) {
    shader_cache_.WarmupSpirvCompiler();
    return;
  }

  if (job.is_manifest_flush) {
    struct FlushFlagGuard {
      std::atomic<bool>& flag;
      ~FlushFlagGuard() { flag.store(false, std::memory_order_release); }
    } flush_guard{pipeline_manifest_flush_queued_};
    if (!prewarm_stop_flag_.load(std::memory_order_acquire)) {
      FlushPipelineManifest();
    }
    return;
  }

  if (job.is_pso_prewarm) {
    ExecutePrewarmPsoJob(job.pso_key);
    return;
  }

  if (job.is_pso_batch) {
    if (job.out_pipeline != nullptr && device_ != nullptr && job.batch_vs != nullptr &&
        job.batch_ps != nullptr) {
      SDL_GPUColorTargetDescription color_desc{};
      SDL_GPUGraphicsPipelineCreateInfo pso_info{};
      BuildTier2PipelineCreateInfo(job.pso_key, job.batch_vs, job.batch_ps, color_desc, pso_info);
      *job.out_pipeline = SDL_CreateGPUGraphicsPipeline(device_, &pso_info);
    }
    return;
  }

  if (job.parsed) {
    const GuestVertexDeclKey* decl_ptr = job.has_decl ? &job.decl : nullptr;
    const CompiledTier2Shader res =
        shader_cache_.GetOrCompile(*job.parsed, decl_ptr, 0u, job.force_positional_interp,
                                   job.filter_vs_to_ps_semantics, job.ps_required_sems,
                                   shader_format_, job.enable_alpha_test);
    if (job.out_ok != nullptr) {
      *job.out_ok = (res.ok && !res.dxbc.empty()) ? 1u : 0u;
    }
  }
}

void Doa4NativeBackend::RunBatchJobs(std::vector<PrewarmJob> jobs) {
  if (jobs.empty()) {
    return;
  }
  // Schedule largest microcode payloads first (LPT) to minimize tail latency across workers.
  if (jobs.size() > 2u) {
    std::stable_sort(jobs.begin(), jobs.end(), [](const PrewarmJob& a, const PrewarmJob& b) {
      const size_t sa = a.parsed ? a.parsed->host_ucode_dwords.size() : 0u;
      const size_t sb = b.parsed ? b.parsed->host_ucode_dwords.size() : 0u;
      return sa > sb;
    });
  }

  const size_t job_count = jobs.size();
  auto latch = std::make_shared<BatchLatch>();
  latch->remaining.store(job_count, std::memory_order_relaxed);
  bool run_inline_only = false;
  {
    std::lock_guard<std::mutex> lock(prewarm_mutex_);
    if (prewarm_workers_.empty() || prewarm_stop_) {
      run_inline_only = true;
    } else {
      // Push in reverse order so jobs[0] (largest payload) executes first from batch_queue_.
      for (auto it = jobs.rbegin(); it != jobs.rend(); ++it) {
        it->latch = latch;
        batch_queue_.push_front(std::move(*it));
      }
    }
  }
  if (run_inline_only) {
    for (const PrewarmJob& job : jobs) {
      ExecutePrewarmJob(job);
    }
    return;
  }
  if (job_count == 1u) {
    prewarm_cv_.notify_one();
  } else {
    prewarm_cv_.notify_all();
  }

  // Help execute batch jobs on the UI thread while background workers drain the rest.
  for (;;) {
    PrewarmJob job;
    bool have_job = false;
    {
      std::lock_guard<std::mutex> lock(prewarm_mutex_);
      if (!batch_queue_.empty()) {
        job = std::move(batch_queue_.front());
        batch_queue_.pop_front();
        have_job = true;
      }
    }
    if (!have_job) {
      break;
    }
    ExecutePrewarmJob(job);
  }

  if (latch->remaining.load(std::memory_order_acquire) != 0u) {
    std::unique_lock<std::mutex> lock(latch->mutex);
    latch->cv.wait(lock, [&latch]() {
      return latch->remaining.load(std::memory_order_acquire) == 0u;
    });
  }
}

void Doa4NativeBackend::PrecompileFrameShaders(const Native3DFrameData& d3d) {
  if (d3d.draws_3d.empty() || !IsSupportedShaderFormat(shader_format_)) {
    return;
  }

  auto make_ready_key = [](const Draw3DCmd& draw) noexcept -> ReadyDrawShaderKey {
    const uint64_t eff_decl_hash =
        (draw.decl_hash != 0u && draw.decl.element_count > 0u) ? draw.decl_hash : 0u;
    const bool enable_alpha_test = (draw.ps_handle != 0u && draw.alpha_test[0] > 0.5f);
    return ReadyDrawShaderKey{draw.vs_handle, draw.ps_handle, eff_decl_hash, enable_alpha_test};
  };

  // Warm-frame O(1) fast-path: invalidate on any guest shader register/evict/clear, then
  // skip all mutexes, allocations, and sorting when every draw combo is already ready.
  const uint64_t cur_ver = guest_shaders_version_.load(std::memory_order_acquire);
  if (cur_ver != ready_shader_combos_version_) {
    ready_draw_shader_combos_.clear();
    ready_shader_combos_version_ = cur_ver;
  }
  if (!ready_draw_shader_combos_.empty()) {
    bool all_ready = true;
    for (const Draw3DCmd& draw : d3d.draws_3d) {
      if (draw.raster_key.cull_mode == 3u) {
        continue;
      }
      if (!ready_draw_shader_combos_.contains(make_ready_key(draw))) {
        all_ready = false;
        break;
      }
    }
    if (all_ready) {
      return;
    }
  }

  {
    std::lock_guard<std::mutex> lock(prewarm_mutex_);
    if (prewarm_workers_.empty()) {
      return;
    }
  }

  const auto pre_t0 = std::chrono::steady_clock::now();
  struct PrecompileTimerGuard {
    uint64_t& total_us;
    uint64_t& frame_us;
    std::chrono::steady_clock::time_point t0;
    ~PrecompileTimerGuard() noexcept {
      const uint64_t us = ElapsedUs(t0);
      total_us += us;
      frame_us += us;
    }
  } pre_timer{stats_.precompile_us, cur_frame_precompile_us_, pre_t0};

  struct ResolvedDraw {
    const Draw3DCmd* draw = nullptr;
    GuestShaderEntry vs_guest{};
    GuestShaderEntry ps_guest{};
    bool force_pos = false;
    bool depth_only = false;
    bool enable_alpha_test = false;
  };

  struct PsToMaterialize {
    uint32_t handle = 0u;
    GuestShaderEntry guest{};
    bool force_pos = false;
    bool enable_alpha_test = false;
  };

  std::vector<ResolvedDraw> resolved;
  resolved.reserve(d3d.draws_3d.size());
  std::unordered_set<Tier2ShaderKey, Tier2ShaderKeyHash> seen_ps;
  std::vector<PrewarmJob> ps_jobs;
  std::vector<PsToMaterialize> ps_to_materialize;
  uint64_t snapshot_ver = 0u;

  {
    std::lock_guard<std::mutex> lock(guest_shaders_mutex_);
    snapshot_ver = guest_shaders_version_.load(std::memory_order_relaxed);
    for (const Draw3DCmd& draw : d3d.draws_3d) {
      if (draw.raster_key.cull_mode == 3u) {
        continue;
      }
      const auto vit = guest_shaders_.find(draw.vs_handle);
      if (vit == guest_shaders_.end() || !vit->second.parsed) {
        continue;
      }
      const bool depth_only = (draw.ps_handle == 0u);
      GuestShaderEntry ps_guest{};
      if (!depth_only) {
        const auto pit = guest_shaders_.find(draw.ps_handle);
        if (pit == guest_shaders_.end() || !pit->second.parsed) {
          continue;
        }
        ps_guest = pit->second;
      }
      const GuestShaderEntry& vs_guest = vit->second;
      const bool force_pos =
          depth_only ? vs_guest.parsed->no_remap
                     : (vs_guest.parsed->no_remap || ps_guest.parsed->no_remap ||
                        (vs_guest.parsed->interpolators.empty() &&
                         !ps_guest.parsed->interpolators.empty()) ||
                        (!vs_guest.parsed->interpolators.empty() &&
                         ps_guest.parsed->interpolators.empty()));

      const bool enable_alpha_test = (!depth_only && draw.alpha_test[0] > 0.5f);
      resolved.push_back(
          ResolvedDraw{&draw, vs_guest, ps_guest, force_pos, depth_only, enable_alpha_test});

      if (!depth_only) {
        Tier2ShaderKey ps_key{};
        ps_key.handle = draw.ps_handle;
        ps_key.generation = ps_guest.generation;
        ps_key.decl_hash = 0u;
        ps_key.force_positional_interp = force_pos;
        ps_key.filter_vs_to_ps_semantics = false;
        ps_key.enable_alpha_test = enable_alpha_test;
        if (!tier2_ps_cache_.contains(ps_key) && seen_ps.insert(ps_key).second) {
          Tier1OverrideShader t1_probe{};
          if (!TryMatchTier1OverrideForGuest(*ps_guest.parsed, shader_format_, false, force_pos,
                                             &t1_probe) ||
              t1_probe.bytecode.data == nullptr || t1_probe.bytecode.size == 0u) {
            PrewarmJob job;
            job.parsed = ps_guest.parsed;
            job.force_positional_interp = force_pos;
            job.enable_alpha_test = enable_alpha_test;
            ps_jobs.push_back(std::move(job));
          }
          ps_to_materialize.push_back(
              PsToMaterialize{draw.ps_handle, ps_guest, force_pos, enable_alpha_test});
        }
      }
    }
  }

  cur_frame_ps_jobs_ += static_cast<uint32_t>(ps_jobs.size());
  if (!ps_jobs.empty()) {
    RunBatchJobs(std::move(ps_jobs));
  }

  // Materialize missing PS entries on the UI thread so every draw's semantic_ids are known.
  for (const PsToMaterialize& item : ps_to_materialize) {
    (void)GetOrCompileTier2Shader(item.handle, item.guest, nullptr, 0u, item.force_pos, false, {},
                                  item.enable_alpha_test);
  }

  struct PendingReadyCombo {
    ReadyDrawShaderKey key{};
    int32_t vs_job_index = -1;  // -1 = already valid in tier2_vs_cache_
  };
  struct VsBatchVariantRecord {
    Sha256Digest ucode_hash{};
    bool has_decl = false;
    GuestVertexDeclKey decl{};
    bool force_pos = false;
    std::vector<uint8_t> ps_required_sems;
  };

  std::unordered_map<Tier2ShaderKey, int32_t, Tier2ShaderKeyHash> seen_vs_job;
  std::vector<PrewarmJob> vs_jobs;
  std::vector<VsBatchVariantRecord> vs_job_records;
  std::vector<PendingReadyCombo> candidate_ready;
  candidate_ready.reserve(resolved.size());

  for (const ResolvedDraw& rd : resolved) {
    const std::vector<uint8_t>* req_sorted_ptr = nullptr;
    if (!rd.depth_only) {
      Tier2ShaderKey ps_key{};
      ps_key.handle = rd.draw->ps_handle;
      ps_key.generation = rd.ps_guest.generation;
      ps_key.decl_hash = 0u;
      ps_key.force_positional_interp = rd.force_pos;
      ps_key.filter_vs_to_ps_semantics = false;
      ps_key.enable_alpha_test = rd.enable_alpha_test;
      const auto pit = tier2_ps_cache_.find(ps_key);
      if (pit == tier2_ps_cache_.end() || pit->second.failed || !pit->second.shader) {
        continue;
      }
      req_sorted_ptr = &pit->second.semantic_ids;
    }

    const GuestVertexDeclKey* decl_ptr =
        (rd.draw->decl_hash != 0u && rd.draw->decl.element_count > 0u) ? &rd.draw->decl : nullptr;
    const uint64_t decl_hash = decl_ptr ? rd.draw->decl_hash : 0u;

    Tier2ShaderKey vs_key{};
    vs_key.handle = rd.draw->vs_handle;
    vs_key.generation = rd.vs_guest.generation;
    vs_key.decl_hash = decl_hash;
    vs_key.force_positional_interp = rd.force_pos;
    vs_key.filter_vs_to_ps_semantics = true;
    if (req_sorted_ptr != nullptr) {
      const size_t n = std::min<size_t>(req_sorted_ptr->size(), vs_key.ps_required_sems.size());
      vs_key.ps_required_sems_count = static_cast<uint8_t>(n);
      for (size_t i = 0u; i < n; ++i) {
        vs_key.ps_required_sems[i] = (*req_sorted_ptr)[i];
      }
    }

    const ReadyDrawShaderKey ready_key = make_ready_key(*rd.draw);
    if (auto vit = tier2_vs_cache_.find(vs_key); vit != tier2_vs_cache_.end()) {
      if (!vit->second.failed && vit->second.shader != nullptr) {
        candidate_ready.push_back(PendingReadyCombo{ready_key, -1});
      }
      continue;
    }

    if (auto sit = seen_vs_job.find(vs_key); sit != seen_vs_job.end()) {
      candidate_ready.push_back(PendingReadyCombo{ready_key, sit->second});
      continue;
    }

    // Probe Tier 1 override before queuing VS batch compilation (matches PS above).
    Tier1OverrideShader t1_probe{};
    if (TryMatchTier1OverrideForGuest(*rd.vs_guest.parsed, shader_format_, decl_ptr != nullptr,
                                      rd.force_pos, &t1_probe) &&
        t1_probe.bytecode.data != nullptr && t1_probe.bytecode.size > 0u) {
      candidate_ready.push_back(PendingReadyCombo{ready_key, -1});
      continue;
    }

    const int32_t job_idx = static_cast<int32_t>(vs_jobs.size());
    seen_vs_job.emplace(std::move(vs_key), job_idx);

    std::vector<uint8_t> req_sorted =
        (req_sorted_ptr != nullptr) ? *req_sorted_ptr : std::vector<uint8_t>{};
    VsBatchVariantRecord rec{};
    rec.ucode_hash = rd.vs_guest.parsed->ucode_hash;
    rec.has_decl = (decl_ptr != nullptr);
    if (decl_ptr != nullptr) {
      rec.decl = *decl_ptr;
    }
    rec.force_pos = rd.force_pos;
    rec.ps_required_sems = req_sorted;
    vs_job_records.push_back(std::move(rec));

    PrewarmJob job;
    job.parsed = rd.vs_guest.parsed;
    if (decl_ptr != nullptr) {
      job.has_decl = true;
      job.decl = *decl_ptr;
    }
    job.force_positional_interp = rd.force_pos;
    job.filter_vs_to_ps_semantics = true;
    job.ps_required_sems = std::move(req_sorted);
    vs_jobs.push_back(std::move(job));
    candidate_ready.push_back(PendingReadyCombo{ready_key, job_idx});
  }

  cur_frame_vs_jobs_ += static_cast<uint32_t>(vs_jobs.size());
  std::vector<uint8_t> vs_job_ok;
  bool ran_vs_batch = false;
  if (!vs_jobs.empty()) {
    vs_job_ok.assign(vs_jobs.size(), 0u);
    for (size_t i = 0u; i < vs_jobs.size(); ++i) {
      vs_jobs[i].out_ok = &vs_job_ok[i];
    }
    RunBatchJobs(std::move(vs_jobs));
    ran_vs_batch = true;
    for (size_t i = 0u; i < vs_job_ok.size(); ++i) {
      if (vs_job_ok[i] != 0u) {
        const VsBatchVariantRecord& rec = vs_job_records[i];
        RecordObservedVsVariant(rec.ucode_hash, rec.has_decl ? &rec.decl : nullptr, rec.force_pos,
                                true, rec.ps_required_sems);
      }
    }
  }

  if (guest_shaders_version_.load(std::memory_order_acquire) == snapshot_ver) {
    if (snapshot_ver != ready_shader_combos_version_) {
      ready_draw_shader_combos_.clear();
      ready_shader_combos_version_ = snapshot_ver;
    }
    for (const PendingReadyCombo& cand : candidate_ready) {
      if (cand.vs_job_index < 0 ||
          (ran_vs_batch && static_cast<size_t>(cand.vs_job_index) < vs_job_ok.size() &&
           vs_job_ok[static_cast<size_t>(cand.vs_job_index)] != 0u)) {
        ready_draw_shader_combos_.insert(cand.key);
      }
    }
  }
}

void Doa4NativeBackend::PrecompileFramePipelines(const NativeFrameCommands& frame,
                                                 const Native3DFrameData& d3d) {
  if (!device_ || !main_color_ || d3d.draws_3d.empty() ||
      !IsSupportedShaderFormat(shader_format_) ||
      !SupportsParallelPipelineCreation(is_d3d12_, shader_format_)) {
    return;
  }

  struct PendingPsoJob {
    Tier2PipelineKey pkey{};
    Tier2PipelineContentKey ckey{};
    SDL_GPUShader* vs_gpu = nullptr;
    SDL_GPUShader* ps_gpu = nullptr;
  };

  Tier2PipelineTargetTracker targets{};
  targets.Reset(render_w_, render_h_, static_cast<int32_t>(kMainColorFormat),
                main_depth_ != nullptr, main_depth_format_, kMaxOffscreenRtDim);

  std::unordered_set<Tier2PipelineKey, Tier2PipelineKeyHash> seen_keys;
  std::vector<PendingPsoJob> pending_psos;
  bool adopted_any = false;

  for (const NativeCmdEntry& entry : frame.order) {
    switch (entry.type) {
      case NativeCmdType::kSetRt: {
        if (entry.index >= frame.set_rts.size()) {
          break;
        }
        const SetRenderTargetCmd& rt = frame.set_rts[entry.index];
        int32_t resolved_offscreen_fmt = 0;
        if (rt.has_color_target && !rt.is_main_rt) {
          resolved_offscreen_fmt =
              static_cast<int32_t>(ToSdlColorTargetFormat(device_, rt.format));
        }
        targets.ApplySetRt(rt, resolved_offscreen_fmt);
        break;
      }

      case NativeCmdType::kSetDs: {
        if (entry.index >= frame.set_ds.size()) {
          break;
        }
        targets.ApplySetDs(frame.set_ds[entry.index]);
        break;
      }

      case NativeCmdType::kDraw3D: {
        if (entry.index >= d3d.draws_3d.size()) {
          break;
        }
        const Draw3DCmd& draw = d3d.draws_3d[entry.index];
        if (draw.raster_key.cull_mode == 3u) {
          break;
        }

        bool depth_only = false;
        const Tier2PipelineTargetInfo target_info =
            targets.ResolveDrawTargetInfo(draw.ps_handle, depth_only);
        if (!target_info.has_color && !target_info.has_depth) {
          break;
        }
        if (draw.is_indexed) {
          if (draw.inline_ib_count == 0u &&
              (draw.ib_cache_key == 0u || draw.index_count == 0u)) {
            break;
          }
        } else if (draw.vertex_count == 0u) {
          break;
        }

        const uint32_t target_w =
            target_info.has_color ? targets.active_w : targets.active_depth_w;
        const uint32_t target_h =
            target_info.has_color ? targets.active_h : targets.active_depth_h;
        if (target_w == 0u || target_h == 0u) {
          break;
        }

        const GuestShaderEntry* vs_guest_ptr = nullptr;
        const GuestShaderEntry* ps_guest_ptr = nullptr;
        if (auto vit = exec_guest_shaders_.find(draw.vs_handle);
            vit != exec_guest_shaders_.end()) {
          vs_guest_ptr = &vit->second;
        }
        if (!depth_only) {
          if (auto pit = exec_guest_shaders_.find(draw.ps_handle);
              pit != exec_guest_shaders_.end()) {
            ps_guest_ptr = &pit->second;
          }
        }
        if (!vs_guest_ptr || !vs_guest_ptr->parsed ||
            (!depth_only && (!ps_guest_ptr || !ps_guest_ptr->parsed))) {
          break;
        }
        const GuestShaderEntry& vs_guest = *vs_guest_ptr;

        const bool force_pos =
            depth_only ? vs_guest.parsed->no_remap
                       : (vs_guest.parsed->no_remap || ps_guest_ptr->parsed->no_remap ||
                          (vs_guest.parsed->interpolators.empty() &&
                           !ps_guest_ptr->parsed->interpolators.empty()) ||
                          (!vs_guest.parsed->interpolators.empty() &&
                           ps_guest_ptr->parsed->interpolators.empty()));

        const Tier2ShaderEntry* ps_entry = nullptr;
        SDL_GPUShader* ps_gpu = ps_dummy_depth_;
        uint64_t ps_id = 0u;
        if (!depth_only) {
          const bool draw_alpha_test = (draw.alpha_test[0] > 0.5f);
          ps_entry = GetOrCompileTier2Shader(draw.ps_handle, *ps_guest_ptr, nullptr, 0u, force_pos,
                                             false, {}, draw_alpha_test);
          if (!ps_entry || !ps_entry->shader) {
            break;
          }
          ps_gpu = ps_entry->shader;
          ps_id = ps_entry->shader_id;
        } else if (!ps_dummy_depth_) {
          break;
        }

        const GuestVertexDeclKey* decl_ptr =
            (draw.decl_hash != 0u && draw.decl.element_count > 0u) ? &draw.decl : nullptr;
        const Tier2ShaderEntry* vs_entry = GetOrCompileTier2VsForPs(
            vs_guest, draw.vs_handle, decl_ptr, decl_ptr ? draw.decl_hash : 0u, force_pos,
            ps_entry);
        if (!vs_entry || !vs_entry->shader) {
          break;
        }

        const Tier2PipelineKey pkey =
            BuildTier2PipelineKey(vs_entry->shader_id, ps_id, draw, target_info);
        if (tier2_pipeline_cache_.contains(pkey)) {
          break;
        }
        if (!seen_keys.insert(pkey).second) {
          break;
        }

        const Tier2PipelineContentKey ckey =
            BuildTier2PipelineContentKey(pkey, *vs_entry, ps_entry);
        SDL_GPUGraphicsPipeline* adopted = nullptr;
        uint64_t adopt_wait_us = 0u;
        const bool hit = TryAdoptPrewarmedPipeline(ckey, &adopted, &adopt_wait_us);
        if (adopt_wait_us > 0u) {
          stats_.create_pso_us += adopt_wait_us;
          cur_frame_pso_us_ += adopt_wait_us;
        }
        if (hit && adopted != nullptr) {
          tier2_pipeline_cache_.emplace(pkey, adopted);
          RecordObservedPipeline(ckey);
          adopted_any = true;
          break;
        }

        pending_psos.push_back(PendingPsoJob{pkey, ckey, vs_entry->shader, ps_gpu});
        break;
      }

      default:
        break;
    }
  }

  if (adopted_any) {
    UpdatePipelineCount();
  }
  if (pending_psos.size() <= 1u) {
    return;
  }

  {
    std::lock_guard<std::mutex> lock(prewarm_mutex_);
    if (prewarm_workers_.empty() || prewarm_stop_) {
      return;
    }
  }

  std::vector<SDL_GPUGraphicsPipeline*> results(pending_psos.size(), nullptr);
  std::vector<PrewarmJob> batch_jobs;
  batch_jobs.reserve(pending_psos.size());
  for (size_t i = 0u; i < pending_psos.size(); ++i) {
    PrewarmJob job{};
    job.is_pso_batch = true;
    job.pso_key = pending_psos[i].ckey;
    job.batch_vs = pending_psos[i].vs_gpu;
    job.batch_ps = pending_psos[i].ps_gpu;
    job.out_pipeline = &results[i];
    batch_jobs.push_back(std::move(job));
  }

  const auto pso_t0 = std::chrono::steady_clock::now();
  RunBatchJobs(std::move(batch_jobs));
  const uint64_t pso_us = ElapsedUs(pso_t0);
  stats_.create_pso_us += pso_us;
  cur_frame_pso_us_ += pso_us;

  for (size_t i = 0u; i < pending_psos.size(); ++i) {
    if (results[i] != nullptr) {
      tier2_pipeline_cache_.emplace(pending_psos[i].pkey, results[i]);
      stats_.psos_created += 1u;
      cur_frame_psos_created_ += 1u;
      stats_.parallel_psos_created += 1u;
      RecordObservedPipeline(pending_psos[i].ckey);
    } else {
      if (logged_tier2_pipeline_failures_ < kMaxTier2FailureLogs) {
        logged_tier2_pipeline_failures_ += 1u;
        REXLOG_WARN(
            "[doa4][NATIVE] Tier 2 parallel PSO creation failed (vs={} ps={} color={} depth={})",
            pending_psos[i].pkey.vs_shader_id, pending_psos[i].pkey.ps_shader_id,
            pending_psos[i].pkey.has_color, pending_psos[i].pkey.has_depth);
      }
      tier2_pipeline_cache_.emplace(pending_psos[i].pkey, nullptr);
    }
  }
  stats_.parallel_pso_batches += 1u;
  UpdatePipelineCount();
}

bool Doa4NativeBackend::Initialize(SDL_GPUDevice* device,
                                   uint32_t render_w,
                                   uint32_t render_h,
                                   const std::filesystem::path& shader_cache_dir,
                                   ShaderFormatKind shader_format,
                                   bool supports_anisotropy) {
  Shutdown();
  if (!device || render_w == 0u || render_h == 0u) {
    return false;
  }

  {
    std::lock_guard<std::mutex> lock(evicted_feedback_mutex_);
    evicted_feedback_.Clear();
    evicted_feedback_gen_.store(0u, std::memory_order_release);
  }

  device_ = device;
  shader_format_ = shader_format;
  supports_anisotropy_ = supports_anisotropy;
  const char* gpu_driver = SDL_GetGPUDeviceDriver(device_);
  is_d3d12_ = (gpu_driver != nullptr && std::strcmp(gpu_driver, "direct3d12") == 0);
  rt_pool_.SetMaxBytes(static_cast<uint64_t>(MaxIdleRtPoolBytes(shader_format_)));
  render_w_ = render_w;
  render_h_ = render_h;

  {
    std::lock_guard<std::mutex> lock(pipeline_manifest_mutex_);
    pipeline_manifest_last_flush_ = std::chrono::steady_clock::now();
  }
  pipeline_manifest_flush_queued_.store(false, std::memory_order_release);

  if (!shader_cache_dir.empty()) {
    SetShaderCacheDir(shader_cache_dir);
  } else {
    (void)LoadPipelineManifestForActiveFormat();
  }

  main_color_ = CreateTexture2D(
      device_, kMainColorFormat,
      SDL_GPU_TEXTUREUSAGE_COLOR_TARGET | SDL_GPU_TEXTUREUSAGE_SAMPLER, render_w_, render_h_);
  if (!main_color_) {
    REXLOG_ERROR("[doa4][NATIVE] failed to create main color RT {}x{}: {}", render_w_, render_h_,
                 SDL_GetError());
    Shutdown();
    return false;
  }

  const SDL_GPUTextureUsageFlags depth_usage =
      SDL_GPU_TEXTUREUSAGE_DEPTH_STENCIL_TARGET | SDL_GPU_TEXTUREUSAGE_SAMPLER;
  const bool supports_d24_s8 = SDL_GPUTextureSupportsFormat(
      device_, SDL_GPU_TEXTUREFORMAT_D24_UNORM_S8_UINT, SDL_GPU_TEXTURETYPE_2D, depth_usage);
  const bool supports_d32f_s8 = SDL_GPUTextureSupportsFormat(
      device_, SDL_GPU_TEXTUREFORMAT_D32_FLOAT_S8_UINT, SDL_GPU_TEXTURETYPE_2D, depth_usage);
  main_depth_kind_ = ChooseNativeDepthFormat(supports_d24_s8, supports_d32f_s8);
  const SDL_GPUTextureFormat resolved_depth_fmt =
      (main_depth_kind_ == NativeDepthFormatKind::kD32FloatS8)
          ? SDL_GPU_TEXTUREFORMAT_D32_FLOAT_S8_UINT
          : SDL_GPU_TEXTUREFORMAT_D24_UNORM_S8_UINT;
  main_depth_format_ = static_cast<int32_t>(resolved_depth_fmt);
  if (main_depth_kind_ == NativeDepthFormatKind::kD32FloatS8) {
    REXLOG_INFO("[doa4][NATIVE] D24_UNORM_S8_UINT unsupported on adapter; using D32_FLOAT_S8_UINT");
  }

  main_depth_ = CreateTexture2D(device_, resolved_depth_fmt, depth_usage, render_w_, render_h_);
  if (!main_depth_) {
    REXLOG_ERROR("[doa4][NATIVE] failed to create main depth RT {}x{} (fmt={}): {}", render_w_,
                 render_h_, main_depth_format_, SDL_GetError());
    Shutdown();
    return false;
  }

  white_tex_ = CreateTexture2D(device_, SDL_GPU_TEXTUREFORMAT_R8G8B8A8_UNORM,
                               SDL_GPU_TEXTUREUSAGE_SAMPLER, 1u, 1u);
  if (!white_tex_) {
    REXLOG_ERROR("[doa4][NATIVE] failed to create 1x1 white fallback texture: {}", SDL_GetError());
    Shutdown();
    return false;
  }

  white_cube_ = CreateTextureWithType(device_, SDL_GPU_TEXTURETYPE_CUBE,
                                      SDL_GPU_TEXTUREFORMAT_R8G8B8A8_UNORM,
                                      SDL_GPU_TEXTUREUSAGE_SAMPLER, 1u, 1u, 6u);
  if (!white_cube_) {
    REXLOG_ERROR("[doa4][NATIVE] failed to create 1x1x6 white cube fallback texture: {}",
                 SDL_GetError());
    Shutdown();
    return false;
  }

  white_3d_ = CreateTextureWithType(device_, SDL_GPU_TEXTURETYPE_3D,
                                    SDL_GPU_TEXTUREFORMAT_R8G8B8A8_UNORM,
                                    SDL_GPU_TEXTUREUSAGE_SAMPLER, 1u, 1u, 1u);
  if (!white_3d_) {
    REXLOG_ERROR("[doa4][NATIVE] failed to create 1x1x1 white 3D fallback texture: {}",
                 SDL_GetError());
    Shutdown();
    return false;
  }

  const bool supports_rgba16_unorm = SDL_GPUTextureSupportsFormat(
      device_, SDL_GPU_TEXTUREFORMAT_R16G16B16A16_UNORM, SDL_GPU_TEXTURETYPE_2D,
      SDL_GPU_TEXTUREUSAGE_SAMPLER);
  gamma_lut_is_rgba8_ = !supports_rgba16_unorm;
  const SDL_GPUTextureFormat gamma_lut_fmt = gamma_lut_is_rgba8_
                                                 ? SDL_GPU_TEXTUREFORMAT_R8G8B8A8_UNORM
                                                 : SDL_GPU_TEXTUREFORMAT_R16G16B16A16_UNORM;
  gamma_lut_tex_ =
      CreateTexture2D(device_, gamma_lut_fmt, SDL_GPU_TEXTUREUSAGE_SAMPLER, 256u, 1u);
  if (!gamma_lut_tex_) {
    REXLOG_ERROR("[doa4][NATIVE] failed to create 256x1 Xbox 360 gamma LUT texture: {}",
                 SDL_GetError());
    Shutdown();
    return false;
  }
  {
    SDL_GPUTransferBufferCreateInfo lut_tb_info{};
    lut_tb_info.usage = SDL_GPU_TRANSFERBUFFERUSAGE_UPLOAD;
    lut_tb_info.size = gamma_lut_is_rgba8_
                           ? static_cast<Uint32>(256u * 4u * sizeof(uint8_t))
                           : static_cast<Uint32>(256u * 4u * sizeof(uint16_t));
    gamma_lut_transfer_buf_ = SDL_CreateGPUTransferBuffer(device_, &lut_tb_info);
    if (!gamma_lut_transfer_buf_) {
      REXLOG_ERROR("[doa4][NATIVE] failed to create Xbox 360 gamma LUT transfer buffer: {}",
                   SDL_GetError());
      Shutdown();
      return false;
    }
    std::lock_guard<std::mutex> lock(gamma_lut_mutex_);
    if (!gamma_lut_has_guest_ramp_) {
      FillIdentityXboxGammaLutRgba16(gamma_lut_staging_.data());
    }
    gamma_lut_dirty_ = true;
  }
  if (SDL_GPUCommandBuffer* init_cmd = SDL_AcquireGPUCommandBuffer(device_)) {
    (void)UploadGammaLutIfDirty(init_cmd);
    SDL_SubmitGPUCommandBuffer(init_cmd);
  }

  SDL_GPUBufferCreateInfo dummy_info{};
  dummy_info.usage = SDL_GPU_BUFFERUSAGE_GRAPHICS_STORAGE_READ;
  dummy_info.size = kDummyVbBytes;
  dummy_vb_ = SDL_CreateGPUBuffer(device_, &dummy_info);
  if (!dummy_vb_) {
    REXLOG_ERROR("[doa4][NATIVE] failed to create dummy VB storage buffer: {}", SDL_GetError());
    Shutdown();
    return false;
  }

  white_tex_uploaded_ = false;
  white_cube_uploaded_ = false;
  white_3d_uploaded_ = false;
  dummy_vb_uploaded_ = false;

  vs_blit_ = CreateShaderFromBytecode(GetTier1VertexShader(shader_format_), true);
  ps_untextured_ = CreateShaderFromBytecode(
      GetTier1PixelShader(NativeShaderKind::kBlitUntextured, shader_format_), false);
  ps_textured_ = CreateShaderFromBytecode(
      GetTier1PixelShader(NativeShaderKind::kBlitTextured, shader_format_), false);
  ps_paletted_ = CreateShaderFromBytecode(
      GetTier1PixelShader(NativeShaderKind::kBlitPaletted, shader_format_), false);
  ps_yuv_ = CreateShaderFromBytecode(
      GetTier1PixelShader(NativeShaderKind::kYuvVideo, shader_format_), false);
  vs_clear_rect_ = CreateShaderFromBytecode(GetTier1ClearRectVertexShader(shader_format_), true);
  ps_clear_rect_ = CreateShaderFromBytecode(GetTier1ClearRectPixelShader(shader_format_), false);
  ps_depth_resolve_ =
      CreateShaderFromBytecode(GetTier1DepthResolvePixelShader(shader_format_), false);
  ps_fxaa_present_ =
      CreateShaderFromBytecode(GetTier1FxaaPresentPixelShader(shader_format_), false);
  ps_dummy_depth_ = CreateShaderFromBytecode(GetTier1DummyDepthPixelShader(shader_format_), false);

  if (IsSupportedShaderFormat(shader_format_)) {
    StartPrewarmWorkers();
    EnqueueStartupPipelinePrewarm();
  }
  PrewarmUniformBufferPool();
  return true;
}

void Doa4NativeBackend::PrewarmUniformBufferPool() {
  if (!device_ || !is_d3d12_) {
    return;
  }
  SDL_GPUCommandBuffer* cmd = SDL_AcquireGPUCommandBuffer(device_);
  if (!cmd) {
    return;
  }
  std::vector<uint8_t> zeros(kPrewarmUniformPushBytes, 0u);
  for (uint32_t i = 0u; i < kPrewarmUniformBufferCount; ++i) {
    SDL_PushGPUVertexUniformData(cmd, 0u, zeros.data(), kPrewarmUniformPushBytes);
  }
  if (!SDL_SubmitGPUCommandBuffer(cmd)) {
    return;
  }
  SDL_WaitForGPUIdle(device_);
  // SDL3 D3D12 returns completed command buffers' uniform buffers to uniformBufferPool during
  // the next D3D12_Submit cleanup sweep; submit an empty command buffer so all pre-warmed
  // 32 KiB uniform buffers are immediately available before frame 1.
  if (SDL_GPUCommandBuffer* sweep_cmd = SDL_AcquireGPUCommandBuffer(device_)) {
    (void)SDL_SubmitGPUCommandBuffer(sweep_cmd);
  }
}

bool Doa4NativeBackend::ResizeRenderExtent(uint32_t render_w, uint32_t render_h) {
  if (!device_ || render_w == 0u || render_h == 0u || render_w > kMaxOffscreenRtDim ||
      render_h > kMaxOffscreenRtDim) {
    return false;
  }
  if (render_w_ == render_w && render_h_ == render_h && main_color_ != nullptr &&
      main_depth_ != nullptr) {
    return true;
  }

  SDL_WaitForGPUIdle(device_);

  SDL_GPUTexture* const new_color = CreateTexture2D(
      device_, kMainColorFormat,
      SDL_GPU_TEXTUREUSAGE_COLOR_TARGET | SDL_GPU_TEXTUREUSAGE_SAMPLER, render_w, render_h);
  if (!new_color) {
    REXLOG_WARN("[doa4][NATIVE] ResizeRenderExtent failed to create main color RT {}x{}: {}",
                render_w, render_h, SDL_GetError());
    return false;
  }

  const SDL_GPUTextureUsageFlags depth_usage =
      SDL_GPU_TEXTUREUSAGE_DEPTH_STENCIL_TARGET | SDL_GPU_TEXTUREUSAGE_SAMPLER;
  const SDL_GPUTextureFormat resolved_depth_fmt =
      static_cast<SDL_GPUTextureFormat>(main_depth_format_);
  SDL_GPUTexture* const new_depth =
      CreateTexture2D(device_, resolved_depth_fmt, depth_usage, render_w, render_h);
  if (!new_depth) {
    REXLOG_WARN("[doa4][NATIVE] ResizeRenderExtent failed to create main depth RT {}x{}: {}",
                render_w, render_h, SDL_GetError());
    SDL_ReleaseGPUTexture(device_, new_color);
    return false;
  }

  ReleasePredictedScratchRts();
  if (main_color_) SDL_ReleaseGPUTexture(device_, main_color_);
  if (main_depth_) SDL_ReleaseGPUTexture(device_, main_depth_);
  if (capture_rgba8_) {
    SDL_ReleaseGPUTexture(device_, capture_rgba8_);
    capture_rgba8_ = nullptr;
    capture_rgba8_w_ = 0u;
    capture_rgba8_h_ = 0u;
  }
  auto release_rt_map = [this](std::unordered_map<uint32_t, CachedTexture>& cache) {
    for (auto& [key, entry] : cache) {
      (void)key;
      if (entry.texture) {
        SDL_ReleaseGPUTexture(device_, entry.texture);
      }
    }
    cache.clear();
  };
  release_rt_map(offscreen_rts_);
  release_rt_map(offscreen_depths_);
  release_rt_map(rt_aliases_);
  release_rt_map(depth_aliases_);
  rt_pool_.DrainAll([this](SDL_GPUTexture* t) {
    if (t) SDL_ReleaseGPUTexture(device_, t);
  });

  present_alias_addr_ = 0u;
  pred_present_override_ = {};
  main_color_ = new_color;
  main_depth_ = new_depth;
  render_w_ = render_w;
  render_h_ = render_h;
  return true;
}

void Doa4NativeBackend::Shutdown() {
  StopPrewarmWorkers();
  FlushVariantManifest();
  FlushPipelineManifest();
  {
    std::lock_guard<std::mutex> lock(pipeline_manifest_mutex_);
    if (pipeline_manifest_path_.empty()) {
      pipeline_manifest_set_.clear();
      pipeline_manifest_ordered_.clear();
      pipeline_manifest_dirty_ = false;
      pipeline_manifest_new_since_flush_ = 0u;
    }
  }
  {
    std::unordered_map<Tier2PipelineContentKey, SDL_GPUGraphicsPipeline*,
                       Tier2PipelineContentKeyHash>
        unadopted;
    {
      std::lock_guard<std::mutex> lock(prewarmed_pipelines_mutex_);
      unadopted.swap(prewarmed_pipelines_);
      in_flight_psos_.clear();
      adopted_pso_keys_.clear();
    }
    if (device_) {
      for (auto& [key, pipeline] : unadopted) {
        (void)key;
        if (pipeline) {
          SDL_ReleaseGPUGraphicsPipeline(device_, pipeline);
        }
      }
    }
  }
  prewarmed_psos_built_.store(0u, std::memory_order_relaxed);
  ReleasePredictedScratchRts();
  if (device_) {
    for (auto& [key, pipeline] : pipeline_cache_) {
      (void)key;
      if (pipeline) {
        SDL_ReleaseGPUGraphicsPipeline(device_, pipeline);
      }
    }
    for (auto& [key, pipeline] : helper_pipeline_cache_) {
      (void)key;
      if (pipeline) {
        SDL_ReleaseGPUGraphicsPipeline(device_, pipeline);
      }
    }
    for (auto& [fmt, pipeline] : fxaa_pipelines_) {
      (void)fmt;
      if (pipeline) {
        SDL_ReleaseGPUGraphicsPipeline(device_, pipeline);
      }
    }
    for (auto& [key, pipeline] : tier2_pipeline_cache_) {
      (void)key;
      if (pipeline) {
        SDL_ReleaseGPUGraphicsPipeline(device_, pipeline);
      }
    }
    for (auto& [key, entry] : tier2_vs_cache_) {
      (void)key;
      if (entry.shader) {
        SDL_ReleaseGPUShader(device_, entry.shader);
      }
    }
    for (auto& [key, entry] : tier2_ps_cache_) {
      (void)key;
      if (entry.shader) {
        SDL_ReleaseGPUShader(device_, entry.shader);
      }
    }
    for (auto& [key, sampler] : sampler_cache_) {
      (void)key;
      if (sampler) {
        SDL_ReleaseGPUSampler(device_, sampler);
      }
    }
    if (vs_blit_) SDL_ReleaseGPUShader(device_, vs_blit_);
    if (ps_untextured_) SDL_ReleaseGPUShader(device_, ps_untextured_);
    if (ps_textured_) SDL_ReleaseGPUShader(device_, ps_textured_);
    if (ps_paletted_) SDL_ReleaseGPUShader(device_, ps_paletted_);
    if (ps_yuv_) SDL_ReleaseGPUShader(device_, ps_yuv_);
    if (vs_clear_rect_) SDL_ReleaseGPUShader(device_, vs_clear_rect_);
    if (ps_clear_rect_) SDL_ReleaseGPUShader(device_, ps_clear_rect_);
    if (ps_depth_resolve_) SDL_ReleaseGPUShader(device_, ps_depth_resolve_);
    if (ps_fxaa_present_) SDL_ReleaseGPUShader(device_, ps_fxaa_present_);
    if (ps_dummy_depth_) SDL_ReleaseGPUShader(device_, ps_dummy_depth_);

    if (vertex_buf_) SDL_ReleaseGPUBuffer(device_, vertex_buf_);
    if (vertex_transfer_buf_) SDL_ReleaseGPUTransferBuffer(device_, vertex_transfer_buf_);
    if (tex_transfer_buf_) SDL_ReleaseGPUTransferBuffer(device_, tex_transfer_buf_);
    if (burst_tex_transfer_buf_) SDL_ReleaseGPUTransferBuffer(device_, burst_tex_transfer_buf_);
    if (dummy_vb_) SDL_ReleaseGPUBuffer(device_, dummy_vb_);
    if (inline_3d_vb_) SDL_ReleaseGPUBuffer(device_, inline_3d_vb_);
    if (inline_3d_ib_) SDL_ReleaseGPUBuffer(device_, inline_3d_ib_);
    if (buf_transfer_buf_) SDL_ReleaseGPUTransferBuffer(device_, buf_transfer_buf_);
    if (burst_buf_transfer_buf_) SDL_ReleaseGPUTransferBuffer(device_, burst_buf_transfer_buf_);

    for (auto& [key, entry] : vb_cache_) {
      (void)key;
      if (!entry.alloc.IsValid() && entry.buffer) SDL_ReleaseGPUBuffer(device_, entry.buffer);
    }
    for (auto& [key, entry] : ib_cache_) {
      (void)key;
      if (!entry.alloc.IsValid() && entry.buffer) SDL_ReleaseGPUBuffer(device_, entry.buffer);
    }
    for (SDL_GPUBuffer* slab : vb_slabs_) {
      if (slab) SDL_ReleaseGPUBuffer(device_, slab);
    }
    for (SDL_GPUBuffer* slab : ib_slabs_) {
      if (slab) SDL_ReleaseGPUBuffer(device_, slab);
    }

    if (main_color_) SDL_ReleaseGPUTexture(device_, main_color_);
    if (main_depth_) SDL_ReleaseGPUTexture(device_, main_depth_);
    if (capture_rgba8_) SDL_ReleaseGPUTexture(device_, capture_rgba8_);
    if (capture_download_buf_) SDL_ReleaseGPUTransferBuffer(device_, capture_download_buf_);
    if (readback_r32f_buf_) SDL_ReleaseGPUTransferBuffer(device_, readback_r32f_buf_);
    if (white_tex_) SDL_ReleaseGPUTexture(device_, white_tex_);
    if (white_cube_) SDL_ReleaseGPUTexture(device_, white_cube_);
    if (white_3d_) SDL_ReleaseGPUTexture(device_, white_3d_);
    if (gamma_lut_tex_) SDL_ReleaseGPUTexture(device_, gamma_lut_tex_);
    if (gamma_lut_transfer_buf_) SDL_ReleaseGPUTransferBuffer(device_, gamma_lut_transfer_buf_);

    for (auto& [key, entry] : offscreen_rts_) {
      (void)key;
      if (entry.texture) SDL_ReleaseGPUTexture(device_, entry.texture);
    }
    for (auto& [key, entry] : offscreen_depths_) {
      (void)key;
      if (entry.texture) SDL_ReleaseGPUTexture(device_, entry.texture);
    }
    for (auto& [key, entry] : rt_aliases_) {
      (void)key;
      if (entry.texture) SDL_ReleaseGPUTexture(device_, entry.texture);
    }
    for (auto& [key, entry] : depth_aliases_) {
      (void)key;
      if (entry.texture) SDL_ReleaseGPUTexture(device_, entry.texture);
    }
    for (auto& [key, entry] : texture_cache_) {
      (void)key;
      if (entry.texture) SDL_ReleaseGPUTexture(device_, entry.texture);
    }
    auto release_pooled_tex = [this](SDL_GPUTexture* t) {
      if (t) SDL_ReleaseGPUTexture(device_, t);
    };
    tex_pool_.DrainAll(release_pooled_tex);
    rt_pool_.DrainAll(release_pooled_tex);
  } else {
    auto noop = [](SDL_GPUTexture*) {};
    tex_pool_.DrainAll(noop);
    rt_pool_.DrainAll(noop);
  }

  {
    std::vector<uint64_t> evicted_tex;
    std::vector<uint64_t> evicted_vb;
    std::vector<uint64_t> evicted_ib;
    evicted_tex.reserve(texture_cache_.size());
    for (const auto& [key, entry] : texture_cache_) {
      (void)entry;
      evicted_tex.push_back(key);
    }
    evicted_vb.reserve(vb_cache_.size());
    for (const auto& [key, entry] : vb_cache_) {
      (void)entry;
      evicted_vb.push_back(key);
    }
    evicted_ib.reserve(ib_cache_.size());
    for (const auto& [key, entry] : ib_cache_) {
      (void)entry;
      evicted_ib.push_back(key);
    }
    if (!evicted_tex.empty() || !evicted_vb.empty() || !evicted_ib.empty()) {
      std::lock_guard<std::mutex> lock(evicted_feedback_mutex_);
      evicted_feedback_.RecordBatch(evicted_tex, evicted_vb, evicted_ib);
      evicted_feedback_gen_.store(evicted_feedback_.generation, std::memory_order_release);
    }
  }

  pipeline_cache_.clear();
  helper_pipeline_cache_.clear();
  fxaa_pipelines_.clear();
  tier2_pipeline_cache_.clear();
  tier2_vs_cache_.clear();
  tier2_ps_cache_.clear();
  ready_draw_shader_combos_.clear();
  ready_shader_combos_version_ = 0u;
  exec_guest_shaders_.clear();
  exec_guest_shaders_version_ = UINT64_MAX;
  sampler_cache_.clear();
  offscreen_rts_.clear();
  offscreen_depths_.clear();
  rt_aliases_.clear();
  depth_aliases_.clear();
  texture_cache_.clear();
  texture_cache_bytes_ = 0u;
  vb_cache_.clear();
  vb_cache_bytes_ = 0u;
  vb_slabs_.clear();
  vb_arena_.Reset();
  ib_cache_.clear();
  ib_cache_bytes_ = 0u;
  ib_slabs_.clear();
  ib_arena_.Reset();

  vs_blit_ = nullptr;
  ps_untextured_ = nullptr;
  ps_textured_ = nullptr;
  ps_paletted_ = nullptr;
  ps_yuv_ = nullptr;
  vs_clear_rect_ = nullptr;
  ps_clear_rect_ = nullptr;
  ps_depth_resolve_ = nullptr;
  ps_fxaa_present_ = nullptr;
  ps_dummy_depth_ = nullptr;

  vertex_buf_ = nullptr;
  vertex_buf_capacity_ = 0u;
  vertex_transfer_buf_ = nullptr;
  vertex_transfer_capacity_ = 0u;
  tex_transfer_buf_ = nullptr;
  tex_transfer_capacity_ = 0u;
  burst_tex_transfer_buf_ = nullptr;
  burst_tex_transfer_capacity_ = 0u;
  dummy_vb_ = nullptr;
  dummy_vb_uploaded_ = false;
  inline_3d_vb_ = nullptr;
  inline_3d_vb_capacity_ = 0u;
  inline_3d_ib_ = nullptr;
  inline_3d_ib_capacity_ = 0u;
  buf_transfer_buf_ = nullptr;
  buf_transfer_capacity_ = 0u;
  burst_buf_transfer_buf_ = nullptr;
  burst_buf_transfer_capacity_ = 0u;

  main_color_ = nullptr;
  main_depth_ = nullptr;
  present_alias_addr_ = 0u;
  pred_present_override_ = {};
  last_vtx_uploaded_ = false;
  last_inline_3d_vb_uploaded_ = false;
  last_inline_3d_ib_uploaded_ = false;
  last_inline_3d_vb_valid_bytes_ = 0u;
  chunk_drew_to_main_color_ = false;
  chunk_color_resolves_count_ = 0u;
  chunk_last_full_color_resolve_alias_ = 0u;
  chunk_exec_us_accum_ = 0u;
  chunk_upload_us_accum_ = 0u;
  chunk_pso_pre_us_accum_ = 0u;
  chunk_precompile_us_accum_ = 0u;
  chunk_shader_us_accum_ = 0u;
  chunk_pso_us_accum_ = 0u;
  chunk_ps_jobs_accum_ = 0u;
  chunk_vs_jobs_accum_ = 0u;
  chunk_psos_created_accum_ = 0u;
  capture_rgba8_ = nullptr;
  capture_rgba8_w_ = 0u;
  capture_rgba8_h_ = 0u;
  capture_download_buf_ = nullptr;
  capture_download_capacity_ = 0u;
  readback_r32f_buf_ = nullptr;
  readback_r32f_capacity_ = 0u;
  white_tex_ = nullptr;
  white_cube_ = nullptr;
  white_3d_ = nullptr;
  gamma_lut_tex_ = nullptr;
  gamma_lut_transfer_buf_ = nullptr;
  {
    std::lock_guard<std::mutex> lock(gamma_lut_mutex_);
    gamma_lut_dirty_ = true;
  }
  white_tex_uploaded_ = false;
  white_cube_uploaded_ = false;
  white_3d_uploaded_ = false;

  logged_missing_shaders_ = false;
  logged_pipeline_failure_ = false;
  logged_tier2_shader_failures_ = 0u;
  logged_tier2_pipeline_failures_ = 0u;
  render_w_ = 0u;
  render_h_ = 0u;
  stats_ = {};
  cur_frame_upload_us_ = 0u;
  cur_frame_pso_pre_us_ = 0u;
  cur_frame_precompile_us_ = 0u;
  cur_frame_shader_us_ = 0u;
  cur_frame_pso_us_ = 0u;
  cur_frame_ps_jobs_ = 0u;
  cur_frame_vs_jobs_ = 0u;
  cur_frame_psos_created_ = 0u;
  logged_slow_frames_ = 0u;
  is_d3d12_ = false;
  shader_format_ = ShaderFormatKind::kDxbc;
  device_ = nullptr;
}

bool Doa4NativeBackend::HasExecutedFrame() const noexcept {
  return stats_.frames_executed > 0u;
}

void Doa4NativeBackend::UpdatePipelineCount() noexcept {
  stats_.pipeline_count = pipeline_cache_.size() + helper_pipeline_cache_.size() +
                          fxaa_pipelines_.size() + tier2_pipeline_cache_.size();
}

Doa4NativeBackend::Stats Doa4NativeBackend::GetStats() const noexcept {
  Stats s = stats_;
  s.textures_unique = texture_cache_.size();
  s.rt_aliases = rt_aliases_.size() + depth_aliases_.size();
  s.offscreen_rts = offscreen_rts_.size() + offscreen_depths_.size();
  s.vbs_cached = vb_cache_.size();
  s.ibs_cached = ib_cache_.size();
  s.pipeline_count = pipeline_cache_.size() + helper_pipeline_cache_.size() +
                     fxaa_pipelines_.size() + tier2_pipeline_cache_.size();
  s.shader_cache = shader_cache_.GetStats();
  s.prewarmed_psos_built = prewarmed_psos_built_.load(std::memory_order_relaxed);
  return s;
}

SDL_GPUSampler* Doa4NativeBackend::GetOrCreateSampler(const NativeSamplerKey& key,
                                                      int32_t aniso_override) {
  const bool mip_base_map = (key.mip_filter >= 2u);
  const bool has_mips = !mip_base_map && (key.max_lod > key.min_lod);
  const bool min_mag_linear = (key.min_linear != 0u) && (key.mag_linear != 0u);
  const bool mip_bi_or_tri = (key.mip_filter == 0u || key.mip_filter == 1u);
  uint8_t eff_aniso = (key.aniso_filter <= 5u) ? key.aniso_filter : 0u;
  if (aniso_override >= 0 && aniso_override <= 5 && has_mips && min_mag_linear && mip_bi_or_tri) {
    eff_aniso = static_cast<uint8_t>(aniso_override);
  }

  NativeSamplerKey resolved{};
  resolved.clamp_u = key.clamp_u;
  resolved.clamp_v = key.clamp_v;
  resolved.clamp_w = key.clamp_w;
  resolved.min_lod = key.min_lod;
  resolved.max_lod = mip_base_map ? key.min_lod : std::max(key.min_lod, key.max_lod);
  if (eff_aniso >= 1u) {
    resolved.min_linear = 1u;
    resolved.mag_linear = 1u;
    resolved.mip_filter = 1u;
    resolved.aniso_filter = (eff_aniso >= 2u) ? eff_aniso : 0u;
  } else {
    resolved.min_linear = key.min_linear != 0u ? 1u : 0u;
    resolved.mag_linear = key.mag_linear != 0u ? 1u : 0u;
    resolved.mip_filter = mip_base_map ? 2u : ((key.mip_filter == 1u) ? 1u : 0u);
    resolved.aniso_filter = 0u;
  }

  if (auto it = sampler_cache_.find(resolved); it != sampler_cache_.end()) {
    return it->second;
  }

  SDL_GPUSamplerCreateInfo info{};
  info.min_filter = resolved.min_linear != 0u ? SDL_GPU_FILTER_LINEAR : SDL_GPU_FILTER_NEAREST;
  info.mag_filter = resolved.mag_linear != 0u ? SDL_GPU_FILTER_LINEAR : SDL_GPU_FILTER_NEAREST;
  info.mipmap_mode = (resolved.mip_filter == 1u) ? SDL_GPU_SAMPLERMIPMAPMODE_LINEAR
                                                 : SDL_GPU_SAMPLERMIPMAPMODE_NEAREST;
  info.address_mode_u = ToSdlAddressMode(resolved.clamp_u);
  info.address_mode_v = ToSdlAddressMode(resolved.clamp_v);
  info.address_mode_w = ToSdlAddressMode(resolved.clamp_w);
  info.mip_lod_bias = 0.0f;
  info.enable_compare = false;
  info.compare_op = SDL_GPU_COMPAREOP_NEVER;
  if (supports_anisotropy_ && resolved.aniso_filter >= 2u && resolved.aniso_filter <= 5u) {
    info.enable_anisotropy = true;
    info.max_anisotropy = static_cast<float>(1u << (resolved.aniso_filter - 1u));
  } else {
    info.enable_anisotropy = false;
    info.max_anisotropy = 1.0f;
  }
  info.min_lod = static_cast<float>(resolved.min_lod);
  // kBaseMap uses NEAREST mip selection with max_lod = min_lod + 0.25 so mip 0 is always chosen
  // while LOD > 0 still engages min_filter instead of mag_filter (matches SDK D3D12 sampler).
  info.max_lod = (resolved.mip_filter == 2u) ? (info.min_lod + 0.25f)
                                             : static_cast<float>(resolved.max_lod);

  SDL_GPUSampler* sampler = SDL_CreateGPUSampler(device_, &info);
  if (sampler) {
    sampler_cache_.emplace(resolved, sampler);
  }
  return sampler;
}

SDL_GPUGraphicsPipeline* Doa4NativeBackend::GetOrCreatePipeline(NativeShaderKind kind,
                                                                const NativeBlendKey& blend_key,
                                                                int32_t sdl_format) {
  const PipelineKey key{kind, blend_key, sdl_format};
  if (auto it = pipeline_cache_.find(key); it != pipeline_cache_.end()) {
    return it->second;
  }

  SDL_GPUShader* frag = SelectFragmentShader(kind);
  if (!vs_blit_ || !frag) {
    return nullptr;
  }

  SDL_GPUVertexBufferDescription vb_desc{};
  vb_desc.slot = 0u;
  vb_desc.pitch = static_cast<Uint32>(sizeof(Native2DVertex));
  vb_desc.input_rate = SDL_GPU_VERTEXINPUTRATE_VERTEX;
  vb_desc.instance_step_rate = 0u;

  const SDL_GPUVertexAttribute attrs[4] = {
      {0u, 0u, SDL_GPU_VERTEXELEMENTFORMAT_FLOAT3,
       static_cast<Uint32>(offsetof(Native2DVertex, pos))},
      {1u, 0u, SDL_GPU_VERTEXELEMENTFORMAT_FLOAT4,
       static_cast<Uint32>(offsetof(Native2DVertex, color))},
      {2u, 0u, SDL_GPU_VERTEXELEMENTFORMAT_FLOAT2,
       static_cast<Uint32>(offsetof(Native2DVertex, uv0))},
      {3u, 0u, SDL_GPU_VERTEXELEMENTFORMAT_FLOAT2,
       static_cast<Uint32>(offsetof(Native2DVertex, uv1))},
  };

  SDL_GPUColorTargetDescription color_desc{};
  color_desc.format = static_cast<SDL_GPUTextureFormat>(sdl_format);
  FillBlendStateDesc(color_desc.blend_state, blend_key);

  SDL_GPUGraphicsPipelineCreateInfo info{};
  info.vertex_shader = vs_blit_;
  info.fragment_shader = frag;
  info.vertex_input_state.vertex_buffer_descriptions = &vb_desc;
  info.vertex_input_state.num_vertex_buffers = 1u;
  info.vertex_input_state.vertex_attributes = attrs;
  info.vertex_input_state.num_vertex_attributes = 4u;
  info.primitive_type = SDL_GPU_PRIMITIVETYPE_TRIANGLELIST;
  info.rasterizer_state.fill_mode = SDL_GPU_FILLMODE_FILL;
  info.rasterizer_state.cull_mode = SDL_GPU_CULLMODE_NONE;
  info.rasterizer_state.front_face = SDL_GPU_FRONTFACE_COUNTER_CLOCKWISE;
  info.rasterizer_state.enable_depth_clip = true;
  info.multisample_state.sample_count = SDL_GPU_SAMPLECOUNT_1;
  info.depth_stencil_state.enable_depth_test = false;
  info.depth_stencil_state.enable_depth_write = false;
  info.depth_stencil_state.enable_stencil_test = false;
  info.depth_stencil_state.compare_op = SDL_GPU_COMPAREOP_ALWAYS;
  FillDefaultStencilOps(info.depth_stencil_state.front_stencil_state);
  FillDefaultStencilOps(info.depth_stencil_state.back_stencil_state);
  info.target_info.color_target_descriptions = &color_desc;
  info.target_info.num_color_targets = 1u;
  info.target_info.has_depth_stencil_target = false;

  const auto pso_t0 = std::chrono::steady_clock::now();
  SDL_GPUGraphicsPipeline* pipeline = SDL_CreateGPUGraphicsPipeline(device_, &info);
  const uint64_t pso_us = ElapsedUs(pso_t0);
  stats_.create_pso_us += pso_us;
  cur_frame_pso_us_ += pso_us;
  if (!pipeline) {
    if (!logged_pipeline_failure_) {
      logged_pipeline_failure_ = true;
      REXLOG_WARN("[doa4][NATIVE] SDL_CreateGPUGraphicsPipeline failed: {}", SDL_GetError());
    }
    return nullptr;
  }
  stats_.psos_created += 1u;
  cur_frame_psos_created_ += 1u;
  pipeline_cache_.emplace(key, pipeline);
  UpdatePipelineCount();
  return pipeline;
}

SDL_GPUGraphicsPipeline* Doa4NativeBackend::GetOrCreateHelperPipeline(
    const HelperPipelineKey& key) {
  if (auto it = helper_pipeline_cache_.find(key); it != helper_pipeline_cache_.end()) {
    return it->second;
  }
  if (!vs_clear_rect_) {
    return nullptr;
  }
  SDL_GPUShader* frag = nullptr;
  if (key.kind == 1u) {
    frag = ps_depth_resolve_;
  } else {
    frag = key.has_color ? ps_clear_rect_ : ps_dummy_depth_;
  }
  if (!frag) {
    return nullptr;
  }

  SDL_GPUColorTargetDescription color_desc{};
  if (key.has_color) {
    color_desc.format = static_cast<SDL_GPUTextureFormat>(key.color_fmt);
    NativeBlendKey no_blend{};
    no_blend.enable_blend = false;
    no_blend.write_mask = static_cast<uint8_t>(key.color_write_mask & 0x0Fu);
    FillBlendStateDesc(color_desc.blend_state, no_blend);
  }

  SDL_GPUGraphicsPipelineCreateInfo info{};
  info.vertex_shader = vs_clear_rect_;
  info.fragment_shader = frag;
  info.vertex_input_state = {};
  info.primitive_type = SDL_GPU_PRIMITIVETYPE_TRIANGLELIST;
  info.rasterizer_state.fill_mode = SDL_GPU_FILLMODE_FILL;
  info.rasterizer_state.cull_mode = SDL_GPU_CULLMODE_NONE;
  info.rasterizer_state.front_face = SDL_GPU_FRONTFACE_COUNTER_CLOCKWISE;
  info.rasterizer_state.enable_depth_clip = true;
  info.multisample_state.sample_count = SDL_GPU_SAMPLECOUNT_1;

  info.depth_stencil_state.compare_op = SDL_GPU_COMPAREOP_ALWAYS;
  FillDefaultStencilOps(info.depth_stencil_state.front_stencil_state);
  FillDefaultStencilOps(info.depth_stencil_state.back_stencil_state);
  if (key.has_depth) {
    info.depth_stencil_state.enable_depth_test = key.clear_depth;
    info.depth_stencil_state.enable_depth_write = key.clear_depth;
    info.depth_stencil_state.enable_stencil_test = key.clear_stencil;
    if (key.clear_stencil) {
      const SDL_GPUStencilOpState repl{
          SDL_GPU_STENCILOP_REPLACE,
          SDL_GPU_STENCILOP_REPLACE,
          SDL_GPU_STENCILOP_REPLACE,
          SDL_GPU_COMPAREOP_ALWAYS,
      };
      info.depth_stencil_state.front_stencil_state = repl;
      info.depth_stencil_state.back_stencil_state = repl;
      info.depth_stencil_state.compare_mask = 0xFFu;
      info.depth_stencil_state.write_mask = 0xFFu;
    }
  }

  if (key.has_color) {
    info.target_info.color_target_descriptions = &color_desc;
    info.target_info.num_color_targets = 1u;
  } else {
    info.target_info.color_target_descriptions = nullptr;
    info.target_info.num_color_targets = 0u;
  }
  info.target_info.has_depth_stencil_target = key.has_depth;
  info.target_info.depth_stencil_format =
      key.has_depth ? static_cast<SDL_GPUTextureFormat>(main_depth_format_)
                    : SDL_GPU_TEXTUREFORMAT_INVALID;

  const auto pso_t0 = std::chrono::steady_clock::now();
  SDL_GPUGraphicsPipeline* pipeline = SDL_CreateGPUGraphicsPipeline(device_, &info);
  const uint64_t pso_us = ElapsedUs(pso_t0);
  stats_.create_pso_us += pso_us;
  cur_frame_pso_us_ += pso_us;
  if (!pipeline) {
    if (!logged_pipeline_failure_) {
      logged_pipeline_failure_ = true;
      REXLOG_WARN("[doa4][NATIVE] helper SDL_CreateGPUGraphicsPipeline failed (kind={}): {}",
                  static_cast<uint32_t>(key.kind), SDL_GetError());
    }
    return nullptr;
  }
  stats_.psos_created += 1u;
  cur_frame_psos_created_ += 1u;
  helper_pipeline_cache_.emplace(key, pipeline);
  UpdatePipelineCount();
  return pipeline;
}

SDL_GPUGraphicsPipeline* Doa4NativeBackend::GetOrCreateFxaaPipeline(int32_t dst_fmt) {
  if (!device_ || !vs_clear_rect_ || !ps_fxaa_present_ ||
      dst_fmt == static_cast<int32_t>(SDL_GPU_TEXTUREFORMAT_INVALID)) {
    return nullptr;
  }
  if (auto it = fxaa_pipelines_.find(dst_fmt); it != fxaa_pipelines_.end()) {
    return it->second;
  }

  SDL_GPUColorTargetDescription color_desc{};
  color_desc.format = static_cast<SDL_GPUTextureFormat>(dst_fmt);
  NativeBlendKey no_blend{};
  no_blend.enable_blend = false;
  no_blend.write_mask = 0x0Fu;
  FillBlendStateDesc(color_desc.blend_state, no_blend);

  SDL_GPUGraphicsPipelineCreateInfo info{};
  info.vertex_shader = vs_clear_rect_;
  info.fragment_shader = ps_fxaa_present_;
  info.vertex_input_state = {};
  info.primitive_type = SDL_GPU_PRIMITIVETYPE_TRIANGLELIST;
  info.rasterizer_state.fill_mode = SDL_GPU_FILLMODE_FILL;
  info.rasterizer_state.cull_mode = SDL_GPU_CULLMODE_NONE;
  info.rasterizer_state.front_face = SDL_GPU_FRONTFACE_COUNTER_CLOCKWISE;
  info.rasterizer_state.enable_depth_clip = true;
  info.multisample_state.sample_count = SDL_GPU_SAMPLECOUNT_1;
  info.depth_stencil_state.enable_depth_test = false;
  info.depth_stencil_state.enable_depth_write = false;
  info.depth_stencil_state.enable_stencil_test = false;
  info.depth_stencil_state.compare_op = SDL_GPU_COMPAREOP_ALWAYS;
  FillDefaultStencilOps(info.depth_stencil_state.front_stencil_state);
  FillDefaultStencilOps(info.depth_stencil_state.back_stencil_state);
  info.target_info.color_target_descriptions = &color_desc;
  info.target_info.num_color_targets = 1u;
  info.target_info.has_depth_stencil_target = false;
  info.target_info.depth_stencil_format = SDL_GPU_TEXTUREFORMAT_INVALID;

  const auto pso_t0 = std::chrono::steady_clock::now();
  SDL_GPUGraphicsPipeline* pipeline = SDL_CreateGPUGraphicsPipeline(device_, &info);
  const uint64_t pso_us = ElapsedUs(pso_t0);
  stats_.create_pso_us += pso_us;
  if (!pipeline) {
    if (!logged_pipeline_failure_) {
      logged_pipeline_failure_ = true;
      REXLOG_WARN("[doa4][NATIVE] FXAA SDL_CreateGPUGraphicsPipeline failed (fmt={}): {}",
                  dst_fmt, SDL_GetError());
    }
    return nullptr;
  }
  stats_.psos_created += 1u;
  fxaa_pipelines_.emplace(dst_fmt, pipeline);
  UpdatePipelineCount();
  return pipeline;
}

bool Doa4NativeBackend::UpdateXboxGammaRamp(const uint8_t* ramp_be, size_t byte_len) {
  std::array<uint16_t, 256u * 4u> decoded{};
  if (!DecodeXbox360GammaRampToRgba16Unorm(ramp_be, byte_len, decoded.data())) {
    return false;
  }
  bool first_ramp = false;
  {
    std::lock_guard<std::mutex> lock(gamma_lut_mutex_);
    if (gamma_lut_has_guest_ramp_ && decoded == gamma_lut_staging_) {
      return false;
    }
    first_ramp = !gamma_lut_has_guest_ramp_;
    gamma_lut_staging_ = decoded;
    gamma_lut_has_guest_ramp_ = true;
    gamma_lut_dirty_ = true;
  }
  if (first_ramp) {
    REXLOG_INFO(
        "[doa4][NATIVE] Xbox 360 gamma ramp (DC_LUT) received: s0=({},{},{}) "
        "s128=({},{},{}) s255=({},{},{})",
        decoded[0u], decoded[1u], decoded[2u], decoded[128u * 4u + 0u], decoded[128u * 4u + 1u],
        decoded[128u * 4u + 2u], decoded[255u * 4u + 0u], decoded[255u * 4u + 1u],
        decoded[255u * 4u + 2u]);
  }
  return true;
}

void Doa4NativeBackend::ResetXboxGammaLut() noexcept {
  std::lock_guard<std::mutex> lock(gamma_lut_mutex_);
  FillIdentityXboxGammaLutRgba16(gamma_lut_staging_.data());
  gamma_lut_has_guest_ramp_ = false;
  gamma_lut_dirty_ = true;
}

bool Doa4NativeBackend::UploadGammaLutIfDirty(SDL_GPUCommandBuffer* cmd, bool* out_uploaded) {
  if (out_uploaded != nullptr) {
    *out_uploaded = false;
  }
  if (!device_ || !cmd || !gamma_lut_tex_ || !gamma_lut_transfer_buf_) {
    return false;
  }
  std::array<uint16_t, 256u * 4u> local{};
  {
    std::lock_guard<std::mutex> lock(gamma_lut_mutex_);
    if (!gamma_lut_dirty_) {
      return true;
    }
    local = gamma_lut_staging_;
    gamma_lut_dirty_ = false;
  }
  void* mapped = SDL_MapGPUTransferBuffer(device_, gamma_lut_transfer_buf_, true);
  if (!mapped) {
    std::lock_guard<std::mutex> lock(gamma_lut_mutex_);
    gamma_lut_dirty_ = true;
    return false;
  }
  if (gamma_lut_is_rgba8_) {
    auto* dst8 = static_cast<uint8_t*>(mapped);
    for (size_t i = 0u; i < local.size(); ++i) {
      dst8[i] = static_cast<uint8_t>((static_cast<uint32_t>(local[i]) + 128u) >> 8u);
    }
  } else {
    constexpr uint32_t kGammaLutBytes = 256u * 4u * sizeof(uint16_t);
    std::memcpy(mapped, local.data(), kGammaLutBytes);
  }
  SDL_UnmapGPUTransferBuffer(device_, gamma_lut_transfer_buf_);

  SDL_GPUCopyPass* copy_pass = SDL_BeginGPUCopyPass(cmd);
  if (!copy_pass) {
    std::lock_guard<std::mutex> lock(gamma_lut_mutex_);
    gamma_lut_dirty_ = true;
    return false;
  }
  SDL_GPUTextureTransferInfo src_info{};
  src_info.transfer_buffer = gamma_lut_transfer_buf_;
  src_info.offset = 0u;
  src_info.pixels_per_row = 256u;
  src_info.rows_per_layer = 1u;

  SDL_GPUTextureRegion dst_region{};
  dst_region.texture = gamma_lut_tex_;
  dst_region.mip_level = 0u;
  dst_region.layer = 0u;
  dst_region.x = 0u;
  dst_region.y = 0u;
  dst_region.z = 0u;
  dst_region.w = 256u;
  dst_region.h = 1u;
  dst_region.d = 1u;

  SDL_UploadToGPUTexture(copy_pass, &src_info, &dst_region, true);
  SDL_EndGPUCopyPass(copy_pass);
  if (out_uploaded != nullptr) {
    *out_uploaded = true;
  }
  return true;
}

bool Doa4NativeBackend::RenderFxaaPass(SDL_GPUCommandBuffer* cmd,
                                       SDL_GPUTexture* src_tex,
                                       uint32_t src_w,
                                       uint32_t src_h,
                                       SDL_GPUTexture* dst_tex,
                                       int32_t dst_fmt,
                                       const PresentRect& dst_rect,
                                       bool clear_dst,
                                       NativePostEffect effect,
                                       bool xbox_gamma,
                                       bool* out_lut_uploaded) {
  if (out_lut_uploaded != nullptr) {
    *out_lut_uploaded = false;
  }
  if (!device_ || !cmd || !src_tex || !dst_tex || src_tex == dst_tex || src_w == 0u ||
      src_h == 0u || dst_rect.x < 0 || dst_rect.y < 0 || dst_rect.w <= 0 || dst_rect.h <= 0 ||
      !ShouldUsePresentShader(effect, xbox_gamma) || !gamma_lut_tex_) {
    return false;
  }

  if (!UploadGammaLutIfDirty(cmd, out_lut_uploaded)) {
    return false;
  }

  SDL_GPUGraphicsPipeline* pipeline = GetOrCreateFxaaPipeline(dst_fmt);
  if (!pipeline) {
    return false;
  }
  SDL_GPUSampler* linear_clamp =
      GetOrCreateSampler(NativeSamplerKey{2u, 2u, 2u, 1u, 1u, 2u, 0u, 0u, 0u});
  if (!linear_clamp) {
    return false;
  }

  SDL_GPUColorTargetInfo ct{};
  ct.texture = dst_tex;
  ct.clear_color = SDL_FColor{0.0f, 0.0f, 0.0f, 1.0f};
  ct.load_op = clear_dst ? SDL_GPU_LOADOP_CLEAR : SDL_GPU_LOADOP_DONT_CARE;
  ct.store_op = SDL_GPU_STOREOP_STORE;
  ct.cycle = false;

  SDL_GPURenderPass* pass = SDL_BeginGPURenderPass(cmd, &ct, 1u, nullptr);
  if (!pass) {
    return false;
  }

  SDL_BindGPUGraphicsPipeline(pass, pipeline);
  const SDL_GPUViewport vp{static_cast<float>(dst_rect.x), static_cast<float>(dst_rect.y),
                           static_cast<float>(dst_rect.w), static_cast<float>(dst_rect.h),
                           0.0f, 1.0f};
  SDL_SetGPUViewport(pass, &vp);
  const SDL_Rect sc{dst_rect.x, dst_rect.y, dst_rect.w, dst_rect.h};
  SDL_SetGPUScissor(pass, &sc);

  const SDL_GPUTextureSamplerBinding sbs[2] = {
      {src_tex, linear_clamp},
      {gamma_lut_tex_, linear_clamp},
  };
  SDL_BindGPUFragmentSamplers(pass, 0u, sbs, 2u);

  ClearRectVsUniforms vs_u{};
  vs_u.rect_ndc[0] = -1.0f;
  vs_u.rect_ndc[1] = 1.0f;
  vs_u.rect_ndc[2] = 1.0f;
  vs_u.rect_ndc[3] = -1.0f;
  SDL_PushGPUVertexUniformData(cmd, 0u, &vs_u, static_cast<Uint32>(sizeof(vs_u)));

  FxaaPresentPsUniforms ps_u{};
  ps_u.inv_size_and_mode[0] = 1.0f / static_cast<float>(src_w);
  ps_u.inv_size_and_mode[1] = 1.0f / static_cast<float>(src_h);
  ps_u.inv_size_and_mode[2] = (effect == NativePostEffect::kFxaaExtreme)
                                  ? 2.0f
                                  : (effect == NativePostEffect::kFxaa ? 1.0f : 0.0f);
  ps_u.inv_size_and_mode[3] = xbox_gamma ? 1.0f : 0.0f;
  SDL_PushGPUFragmentUniformData(cmd, 0u, &ps_u, static_cast<Uint32>(sizeof(ps_u)));

  SDL_DrawGPUPrimitives(pass, 6u, 1u, 0u, 0u);
  SDL_EndGPURenderPass(pass);
  return true;
}

Doa4NativeBackend::Tier2PipelineKey Doa4NativeBackend::BuildTier2PipelineKey(
    uint64_t vs_shader_id,
    uint64_t ps_shader_id,
    const Draw3DCmd& draw,
    const Tier2PipelineTargetInfo& target) const noexcept {
  const Tier2PipelineState st = BuildTier2PipelineState(draw, target);
  Tier2PipelineKey pkey{};
  pkey.vs_shader_id = vs_shader_id;
  pkey.ps_shader_id = ps_shader_id;
  pkey.has_color = st.has_color;
  pkey.color_fmt = st.color_fmt;
  pkey.has_depth = st.has_depth;
  pkey.depth_fmt = st.depth_fmt;
  pkey.blend_key = st.blend_key;
  pkey.ds_key = st.ds_key;
  pkey.rast_key = st.rast_key;
  pkey.topology = st.topology;
  pkey.slope_bias_scale = st.slope_bias_scale;
  return pkey;
}

void Doa4NativeBackend::BuildTier2PipelineCreateInfo(
    const Tier2PipelineContentKey& ckey,
    SDL_GPUShader* vs,
    SDL_GPUShader* ps,
    SDL_GPUColorTargetDescription& out_color_desc,
    SDL_GPUGraphicsPipelineCreateInfo& out_info) const noexcept {
  out_color_desc = {};
  if (ckey.has_color) {
    out_color_desc.format = static_cast<SDL_GPUTextureFormat>(ckey.color_fmt);
    FillBlendStateDesc(out_color_desc.blend_state, ckey.blend_key);
  }

  out_info = {};
  out_info.vertex_shader = vs;
  out_info.fragment_shader = ps;
  out_info.vertex_input_state = {};  // SV_VertexID + ByteAddressBuffer vfetch.
  out_info.primitive_type = ToSdlPrimType(ckey.topology);
  out_info.rasterizer_state.fill_mode =
      ckey.rast_key.fill_wireframe ? SDL_GPU_FILLMODE_LINE : SDL_GPU_FILLMODE_FILL;
  out_info.rasterizer_state.cull_mode = ToSdlCullMode(ckey.rast_key.cull_mode);
  out_info.rasterizer_state.front_face = ckey.rast_key.front_face_cw
                                             ? SDL_GPU_FRONTFACE_CLOCKWISE
                                             : SDL_GPU_FRONTFACE_COUNTER_CLOCKWISE;
  out_info.rasterizer_state.enable_depth_bias = ckey.rast_key.enable_depth_bias;
  out_info.rasterizer_state.depth_bias_constant_factor =
      ckey.rast_key.enable_depth_bias
          ? ScaleXenosDepthBiasConstantForFormat(
                std::bit_cast<float>(ckey.rast_key.depth_bias_constant_bits),
                static_cast<NativeDepthFormatKind>(ckey.main_depth_kind))
          : 0.0f;
  out_info.rasterizer_state.depth_bias_slope_factor =
      ckey.rast_key.enable_depth_bias
          ? (std::bit_cast<float>(ckey.rast_key.slope_scale_depth_bias_bits) *
             static_cast<float>(std::max<uint8_t>(ckey.slope_bias_scale, 1u)))
          : 0.0f;
  out_info.rasterizer_state.depth_bias_clamp = 0.0f;
  out_info.rasterizer_state.enable_depth_clip = ckey.rast_key.enable_depth_clip;
  out_info.multisample_state.sample_count = SDL_GPU_SAMPLECOUNT_1;

  out_info.depth_stencil_state.enable_depth_test = ckey.has_depth && ckey.ds_key.enable_depth_test;
  out_info.depth_stencil_state.enable_depth_write = ckey.has_depth && ckey.ds_key.enable_depth_write;
  out_info.depth_stencil_state.compare_op =
      out_info.depth_stencil_state.enable_depth_test ? ToSdlCompareOp(ckey.ds_key.depth_func)
                                                     : SDL_GPU_COMPAREOP_ALWAYS;
  out_info.depth_stencil_state.enable_stencil_test =
      ckey.has_depth && ckey.ds_key.enable_stencil_test;
  out_info.depth_stencil_state.front_stencil_state = SDL_GPUStencilOpState{
      ToSdlStencilOp(ckey.ds_key.front_fail_op),
      ToSdlStencilOp(ckey.ds_key.front_pass_op),
      ToSdlStencilOp(ckey.ds_key.front_depth_fail_op),
      ToSdlCompareOp(ckey.ds_key.front_stencil_func),
  };
  out_info.depth_stencil_state.back_stencil_state = SDL_GPUStencilOpState{
      ToSdlStencilOp(ckey.ds_key.back_fail_op),
      ToSdlStencilOp(ckey.ds_key.back_pass_op),
      ToSdlStencilOp(ckey.ds_key.back_depth_fail_op),
      ToSdlCompareOp(ckey.ds_key.back_stencil_func),
  };
  out_info.depth_stencil_state.compare_mask = ckey.ds_key.stencil_compare_mask;
  out_info.depth_stencil_state.write_mask = ckey.ds_key.stencil_write_mask;

  if (ckey.has_color) {
    out_info.target_info.color_target_descriptions = &out_color_desc;
    out_info.target_info.num_color_targets = 1u;
  } else {
    out_info.target_info.color_target_descriptions = nullptr;
    out_info.target_info.num_color_targets = 0u;
  }
  out_info.target_info.has_depth_stencil_target = ckey.has_depth;
  out_info.target_info.depth_stencil_format =
      ckey.has_depth ? static_cast<SDL_GPUTextureFormat>(ckey.depth_fmt)
                     : SDL_GPU_TEXTUREFORMAT_INVALID;
}

Tier2PipelineContentKey Doa4NativeBackend::BuildTier2PipelineContentKey(
    const Tier2PipelineKey& key,
    const Tier2ShaderEntry& vs_entry,
    const Tier2ShaderEntry* ps_entry) const noexcept {
  Tier2PipelineContentKey raw{};
  raw.vs_source = vs_entry.content_source;
  raw.vs_key = vs_entry.content_key;
  if (ps_entry != nullptr) {
    raw.ps_source = ps_entry->content_source;
    raw.ps_key = ps_entry->content_key;
  } else {
    raw.ps_source = PipelineShaderSource::kDummyDepth;
    raw.ps_key = Sha256Digest{};
  }
  raw.has_color = key.has_color;
  raw.color_fmt = key.color_fmt;
  raw.has_depth = key.has_depth;
  raw.depth_fmt = key.depth_fmt;
  raw.blend_key = key.blend_key;
  raw.ds_key = key.ds_key;
  raw.rast_key = key.rast_key;
  raw.topology = key.topology;
  raw.slope_bias_scale = key.slope_bias_scale;
  raw.main_depth_kind = static_cast<uint8_t>(main_depth_kind_);
  return CanonicalizeTier2PipelineContentKey(raw);
}

SDL_GPUGraphicsPipeline* Doa4NativeBackend::GetOrCreateTier2Pipeline(
    const Tier2PipelineKey& key,
    const Tier2ShaderEntry& vs_entry,
    const Tier2ShaderEntry* ps_entry,
    SDL_GPUShader* ps_gpu) {
  if (auto it = tier2_pipeline_cache_.find(key); it != tier2_pipeline_cache_.end()) {
    return it->second;
  }
  if (!vs_entry.shader || !ps_gpu) {
    return nullptr;
  }

  const Tier2PipelineContentKey ckey = BuildTier2PipelineContentKey(key, vs_entry, ps_entry);
  if (SupportsParallelPipelineCreation(is_d3d12_, shader_format_)) {
    SDL_GPUGraphicsPipeline* adopted = nullptr;
    uint64_t adopt_wait_us = 0u;
    const bool hit = TryAdoptPrewarmedPipeline(ckey, &adopted, &adopt_wait_us);
    if (adopt_wait_us > 0u) {
      stats_.create_pso_us += adopt_wait_us;
      cur_frame_pso_us_ += adopt_wait_us;
    }
    if (hit && adopted != nullptr) {
      tier2_pipeline_cache_.emplace(key, adopted);
      UpdatePipelineCount();
      RecordObservedPipeline(ckey);
      return adopted;
    }
  }

  SDL_GPUColorTargetDescription color_desc{};
  SDL_GPUGraphicsPipelineCreateInfo info{};
  BuildTier2PipelineCreateInfo(ckey, vs_entry.shader, ps_gpu, color_desc, info);

  const auto pso_t0 = std::chrono::steady_clock::now();
  SDL_GPUGraphicsPipeline* pipeline = SDL_CreateGPUGraphicsPipeline(device_, &info);
  const uint64_t pso_us = ElapsedUs(pso_t0);
  stats_.create_pso_us += pso_us;
  cur_frame_pso_us_ += pso_us;
  if (!pipeline) {
    if (logged_tier2_pipeline_failures_ < kMaxTier2FailureLogs) {
      logged_tier2_pipeline_failures_ += 1u;
      REXLOG_WARN(
          "[doa4][NATIVE] Tier 2 PSO creation failed (vs={} ps={} color={} depth={}): {}",
          key.vs_shader_id, key.ps_shader_id, key.has_color, key.has_depth, SDL_GetError());
    }
    tier2_pipeline_cache_.emplace(key, nullptr);
    return nullptr;
  }
  stats_.psos_created += 1u;
  cur_frame_psos_created_ += 1u;
  tier2_pipeline_cache_.emplace(key, pipeline);
  UpdatePipelineCount();
  RecordObservedPipeline(ckey);
  return pipeline;
}

void Doa4NativeBackend::RecycleTextureToPool(const CachedTexture& entry) {
  if (!device_ || !entry.texture) {
    return;
  }
  const TexPoolKey key{entry.width, entry.height, entry.depth_or_layers,
                       entry.num_levels, entry.format, entry.dimension};
  const uint64_t approx_bytes =
      (entry.approx_bytes > 0u)
          ? entry.approx_bytes
          : (static_cast<uint64_t>(std::max<uint32_t>(entry.width, 1u)) *
             static_cast<uint64_t>(std::max<uint32_t>(entry.height, 1u)) * 4ull);
  tex_pool_.Recycle(key, entry.texture, approx_bytes, [this](SDL_GPUTexture* t) {
    if (t) SDL_ReleaseGPUTexture(device_, t);
  });
}

void Doa4NativeBackend::RecycleRtToPool(const CachedTexture& entry) {
  if (!device_ || !entry.texture) {
    return;
  }
  if (entry.usage == 0u || entry.width == 0u || entry.height == 0u) {
    SDL_ReleaseGPUTexture(device_, entry.texture);
    return;
  }
  const RtPoolKey key{entry.width, entry.height, entry.format, entry.usage};
  const uint64_t approx_bytes =
      (entry.approx_bytes > 0u)
          ? entry.approx_bytes
          : (static_cast<uint64_t>(entry.width) * static_cast<uint64_t>(entry.height) *
             static_cast<uint64_t>(BytesPerPixelForSdlFormat(entry.format)));
  rt_pool_.Recycle(key, entry.texture, approx_bytes, [this](SDL_GPUTexture* t) {
    if (t) SDL_ReleaseGPUTexture(device_, t);
  });
}

SDL_GPUTexture* Doa4NativeBackend::GetOrCreateRenderTarget(
    std::unordered_map<uint32_t, CachedTexture>& cache,
    uint32_t key,
    uint32_t width,
    uint32_t height,
    int32_t sdl_format,
    uint32_t usage,
    uint32_t* out_w,
    uint32_t* out_h,
    bool* out_newly_acquired) {
  const uint32_t clamped_w = std::clamp(width, 1u, kMaxOffscreenRtDim);
  const uint32_t clamped_h = std::clamp(height, 1u, kMaxOffscreenRtDim);

  auto it = cache.find(key);
  if (it != cache.end() && it->second.texture && it->second.width == clamped_w &&
      it->second.height == clamped_h && it->second.format == sdl_format &&
      it->second.usage == usage) {
    if (out_w) *out_w = clamped_w;
    if (out_h) *out_h = clamped_h;
    if (out_newly_acquired) *out_newly_acquired = false;
    return it->second.texture;
  }

  if (it != cache.end() && it->second.texture) {
    RecycleRtToPool(it->second);
    it->second.texture = nullptr;
  }

  SDL_GPUTexture* tex = nullptr;
  bool from_pool = false;
  const RtPoolKey pool_key{clamped_w, clamped_h, sdl_format, usage};
  if (auto pooled = rt_pool_.Acquire(pool_key); pooled.has_value()) {
    tex = *pooled;
    from_pool = true;
    stats_.rt_pool_hits += 1u;
  } else {
    tex = CreateTexture2D(device_, static_cast<SDL_GPUTextureFormat>(sdl_format), usage, clamped_w,
                          clamped_h);
  }
  if (!tex) {
    if (it != cache.end()) {
      cache.erase(it);
    }
    if (out_newly_acquired) *out_newly_acquired = false;
    return nullptr;
  }
  const uint64_t approx_bytes = static_cast<uint64_t>(clamped_w) *
                                static_cast<uint64_t>(clamped_h) *
                                static_cast<uint64_t>(BytesPerPixelForSdlFormat(sdl_format));
  cache[key] = CachedTexture{tex, clamped_w, clamped_h, 1u, 1u, sdl_format,
                             NativeTextureDimension::k2D, key, 0u, approx_bytes,
                             stats_.frames_executed, usage, from_pool};
  if (out_w) *out_w = clamped_w;
  if (out_h) *out_h = clamped_h;
  if (out_newly_acquired) *out_newly_acquired = true;
  return tex;
}

const Doa4NativeBackend::Tier2ShaderEntry* Doa4NativeBackend::GetOrCompileTier2Shader(
    uint32_t handle,
    const GuestShaderEntry& entry,
    const GuestVertexDeclKey* decl,
    uint64_t decl_hash,
    bool force_positional_interp,
    bool filter_vs_to_ps_semantics,
    const std::vector<uint8_t>& ps_required_sems,
    bool enable_alpha_test) {
  if (!entry.parsed) {
    return nullptr;
  }
  const bool is_vs = (entry.parsed->stage == XenosShaderStage::kVertex);
  const bool filter_vs = is_vs && filter_vs_to_ps_semantics;
  const bool eff_alpha_test = (!is_vs && enable_alpha_test);

  Tier2ShaderKey key{};
  key.handle = handle;
  key.generation = entry.generation;
  key.decl_hash = is_vs ? decl_hash : 0u;
  key.force_positional_interp = force_positional_interp;
  key.filter_vs_to_ps_semantics = filter_vs;
  key.enable_alpha_test = eff_alpha_test;
  if (filter_vs && !ps_required_sems.empty()) {
    // Callers pass pre-sorted deduplicated semantic_ids from Tier2ShaderEntry; handle unsorted
    // inputs safely on stack without heap allocation.
    const size_t raw_n = std::min<size_t>(ps_required_sems.size(), key.ps_required_sems.size());
    bool already_sorted = true;
    for (size_t i = 0u; i < raw_n; ++i) {
      key.ps_required_sems[i] = ps_required_sems[i];
      if (i > 0u && key.ps_required_sems[i] <= key.ps_required_sems[i - 1u]) {
        already_sorted = false;
      }
    }
    if (!already_sorted) {
      std::sort(key.ps_required_sems.begin(), key.ps_required_sems.begin() + raw_n);
      auto end_it =
          std::unique(key.ps_required_sems.begin(), key.ps_required_sems.begin() + raw_n);
      key.ps_required_sems_count =
          static_cast<uint8_t>(end_it - key.ps_required_sems.begin());
      for (size_t i = key.ps_required_sems_count; i < raw_n; ++i) {
        key.ps_required_sems[i] = 0u;
      }
    } else {
      key.ps_required_sems_count = static_cast<uint8_t>(raw_n);
    }
  }

  auto& cache = is_vs ? tier2_vs_cache_ : tier2_ps_cache_;
  if (auto it = cache.find(key); it != cache.end()) {
    return it->second.failed ? nullptr : &it->second;
  }

  std::vector<uint8_t> req_sorted;
  if (filter_vs && key.ps_required_sems_count > 0u) {
    req_sorted.assign(key.ps_required_sems.begin(),
                      key.ps_required_sems.begin() + key.ps_required_sems_count);
  }

  // Tier 1 3D / post-FX override lookup: materialize precompiled build-time bytecode in 0 ms
  // without invoking shader_cache_.GetOrCompile() or a runtime compiler. Any mismatch or create
  // failure falls through cleanly to Tier 2 so unusual states / Photo Mode never render black.
  Tier1OverrideShader tier1{};
  if (TryMatchTier1OverrideForGuest(*entry.parsed, shader_format_, is_vs && decl != nullptr,
                                    force_positional_interp, &tier1) &&
      tier1.bytecode.data != nullptr && tier1.bytecode.size > 0u &&
      (shader_format_ != ShaderFormatKind::kMsl ||
       IsValidMslPayload(tier1.bytecode.data, tier1.bytecode.size))) {
    SDL_GPUShaderCreateInfo t1_info{};
    t1_info.code_size = tier1.bytecode.size;
    t1_info.code = tier1.bytecode.data;
    t1_info.entrypoint = ShaderEntrypointName(shader_format_);
    t1_info.format = ToSdlShaderFormat(shader_format_);
    t1_info.stage = is_vs ? SDL_GPU_SHADERSTAGE_VERTEX : SDL_GPU_SHADERSTAGE_FRAGMENT;
    t1_info.num_samplers = tier1.bytecode.num_samplers;
    t1_info.num_storage_textures = 0u;
    t1_info.num_storage_buffers = static_cast<uint32_t>(tier1.vfetch_buffers.size());
    t1_info.num_uniform_buffers = tier1.bytecode.num_uniform_buffers;

    const auto sh_t0 = std::chrono::steady_clock::now();
    SDL_GPUShader* t1_gpu_shader = SDL_CreateGPUShader(device_, &t1_info);
    const uint64_t sh_us = ElapsedUs(sh_t0);
    stats_.create_shader_us += sh_us;
    cur_frame_shader_us_ += sh_us;
    if (t1_gpu_shader) {
      stats_.tier1_3d_hits += 1u;
      if (is_vs) {
        RecordObservedVsVariant(entry.parsed->ucode_hash, decl, force_positional_interp, filter_vs,
                                req_sorted);
      }
      Tier2ShaderEntry created{};
      created.shader_id = next_tier2_shader_id_++;
      created.handle = handle;
      created.shader = t1_gpu_shader;
      created.content_source = PipelineShaderSource::kTier1Override;
      created.content_key = entry.parsed->ucode_hash;
      created.failed = false;
      created.num_samplers = tier1.bytecode.num_samplers;
      created.num_storage_buffers = static_cast<uint32_t>(tier1.vfetch_buffers.size());
      created.uncompacted_const_vec4_count = ComputeShaderConstVec4Count(
          entry.parsed->host_ucode_dwords.data(),
          static_cast<uint32_t>(entry.parsed->host_ucode_dwords.size()));
      created.const_ranges = std::move(tier1.const_ranges);
      created.const_ranges_hash = HashConstSlotRanges(created.const_ranges);
      if (!created.const_ranges.empty()) {
        uint32_t sum_vec4 = 0u;
        for (const XenosConstSlotRange& r : created.const_ranges) {
          sum_vec4 += static_cast<uint32_t>(r.count);
        }
        created.const_vec4_count = std::clamp<uint32_t>((sum_vec4 + 15u) & ~15u, 16u, 256u);
      } else {
        created.const_vec4_count = std::clamp<uint32_t>(tier1.const_vec4_count, 16u, 256u);
      }
      if (is_vs) {
        BuildPredRegPackedSlots(created.const_ranges, created.pred_reg_packed_slots);
        created.pred_cf_program = BuildPredRegCfProgramFromUcode(
            entry.parsed->host_ucode_dwords.data(),
            static_cast<uint32_t>(entry.parsed->host_ucode_dwords.size()));
        created.pred_reg_used_mask = created.pred_cf_program.static_mask;
      } else {
        created.pred_reg_used_mask = 0u;
      }
      created.samplers = std::move(tier1.samplers);
      created.vfetch_buffers = std::move(tier1.vfetch_buffers);
      created.semantic_ids = std::move(tier1.semantic_ids);
      std::sort(created.semantic_ids.begin(), created.semantic_ids.end());
      created.semantic_ids.erase(
          std::unique(created.semantic_ids.begin(), created.semantic_ids.end()),
          created.semantic_ids.end());
      REXLOG_INFO("[doa4][NATIVE] Tier 1 {} override hit: {} (0x{:08X})",
                  is_vs ? "VS" : "PS", tier1.name, handle);
      auto [ins_it, inserted] = cache.emplace(std::move(key), std::move(created));
      (void)inserted;
      return &ins_it->second;
    }
    if (logged_tier2_shader_failures_ < kMaxTier2FailureLogs) {
      logged_tier2_shader_failures_ += 1u;
      REXLOG_WARN(
          "[doa4][NATIVE] SDL_CreateGPUShader failed for Tier 1 {} {} (0x{:08X}); falling back to "
          "Tier 2: {}",
          is_vs ? "VS" : "PS", tier1.name, handle, SDL_GetError());
    }
  }

  if (!IsSupportedShaderFormat(shader_format_)) {
    stats_.shaders_tier2_failed += 1u;
    if (logged_tier2_shader_failures_ < kMaxTier2FailureLogs) {
      logged_tier2_shader_failures_ += 1u;
      REXLOG_WARN(
          "[doa4][NATIVE] Tier 2 {} shader 0x{:08X} unavailable for unsupported shader format",
          is_vs ? "VS" : "PS", handle);
    }
    Tier2ShaderEntry failed{};
    failed.handle = handle;
    failed.failed = true;
    cache.emplace(std::move(key), std::move(failed));
    return nullptr;
  }

  const CompiledTier2Shader compiled = shader_cache_.GetOrCompile(
      *entry.parsed, is_vs ? decl : nullptr, 0u, force_positional_interp, filter_vs, req_sorted,
      shader_format_, eff_alpha_test);
  if (!compiled.ok || compiled.dxbc.empty() ||
      (shader_format_ == ShaderFormatKind::kSpirv && (compiled.dxbc.size() % 4u) != 0u) ||
      (shader_format_ == ShaderFormatKind::kMsl &&
       !IsValidMslPayload(compiled.dxbc.data(), compiled.dxbc.size()))) {
    stats_.shaders_tier2_failed += 1u;
    if (logged_tier2_shader_failures_ < kMaxTier2FailureLogs) {
      logged_tier2_shader_failures_ += 1u;
      REXLOG_WARN("[doa4][NATIVE] Tier 2 {} shader 0x{:08X} compile failed: {}",
                  is_vs ? "VS" : "PS", handle, compiled.error);
    }
    Tier2ShaderEntry failed{};
    failed.handle = handle;
    failed.failed = true;
    cache.emplace(std::move(key), std::move(failed));
    return nullptr;
  }

  if (compiled.from_disk_cache) {
    stats_.shaders_tier2_cached += 1u;
  } else {
    stats_.shaders_tier2_compiled += 1u;
  }
  if (is_vs) {
    RecordObservedVsVariant(entry.parsed->ucode_hash, decl, force_positional_interp, filter_vs,
                            req_sorted);
  }

  SDL_GPUShaderCreateInfo info{};
  info.code_size = compiled.dxbc.size();
  info.code = compiled.dxbc.data();
  info.entrypoint = ShaderEntrypointName(shader_format_);
  info.format = ToSdlShaderFormat(shader_format_);
  info.stage = is_vs ? SDL_GPU_SHADERSTAGE_VERTEX : SDL_GPU_SHADERSTAGE_FRAGMENT;
  info.num_samplers = compiled.num_samplers;
  info.num_storage_textures = 0u;
  info.num_storage_buffers = compiled.num_storage_buffers;
  info.num_uniform_buffers = compiled.num_uniform_buffers;

  const auto sh_t0 = std::chrono::steady_clock::now();
  SDL_GPUShader* gpu_shader = SDL_CreateGPUShader(device_, &info);
  const uint64_t sh_us = ElapsedUs(sh_t0);
  stats_.create_shader_us += sh_us;
  cur_frame_shader_us_ += sh_us;
  if (!gpu_shader) {
    stats_.shaders_tier2_failed += 1u;
    if (logged_tier2_shader_failures_ < kMaxTier2FailureLogs) {
      logged_tier2_shader_failures_ += 1u;
      REXLOG_WARN("[doa4][NATIVE] SDL_CreateGPUShader failed for Tier 2 {} 0x{:08X}: {}",
                  is_vs ? "VS" : "PS", handle, SDL_GetError());
    }
    Tier2ShaderEntry failed{};
    failed.handle = handle;
    failed.failed = true;
    cache.emplace(std::move(key), std::move(failed));
    return nullptr;
  }

  Tier2ShaderEntry created{};
  created.shader_id = next_tier2_shader_id_++;
  created.handle = handle;
  created.shader = gpu_shader;
  created.content_source = PipelineShaderSource::kDiskCache;
  created.content_key = compiled.variant_key;
  created.failed = false;
  created.num_samplers = compiled.num_samplers;
  created.num_storage_buffers = compiled.num_storage_buffers;
  created.uncompacted_const_vec4_count = ComputeShaderConstVec4Count(
      entry.parsed->host_ucode_dwords.data(),
      static_cast<uint32_t>(entry.parsed->host_ucode_dwords.size()));
  created.const_ranges = compiled.const_ranges;
  created.const_ranges_hash = HashConstSlotRanges(created.const_ranges);
  if (!created.const_ranges.empty()) {
    uint32_t sum_vec4 = 0u;
    for (const XenosConstSlotRange& r : created.const_ranges) {
      sum_vec4 += static_cast<uint32_t>(r.count);
    }
    created.const_vec4_count = std::clamp<uint32_t>((sum_vec4 + 15u) & ~15u, 16u, 256u);
  } else {
    created.const_vec4_count = created.uncompacted_const_vec4_count;
  }
  if (is_vs) {
    BuildPredRegPackedSlots(created.const_ranges, created.pred_reg_packed_slots);
    created.pred_cf_program = BuildPredRegCfProgramFromUcode(
        entry.parsed->host_ucode_dwords.data(),
        static_cast<uint32_t>(entry.parsed->host_ucode_dwords.size()));
    created.pred_reg_used_mask = created.pred_cf_program.static_mask;
  } else {
    created.pred_reg_used_mask = 0u;
  }
  created.samplers = compiled.samplers;
  created.vfetch_buffers = compiled.vfetch_buffers;
  created.semantic_ids = compiled.semantic_ids;
  std::sort(created.semantic_ids.begin(), created.semantic_ids.end());
  created.semantic_ids.erase(
      std::unique(created.semantic_ids.begin(), created.semantic_ids.end()),
      created.semantic_ids.end());

  auto [ins_it, inserted] = cache.emplace(std::move(key), std::move(created));
  (void)inserted;
  return &ins_it->second;
}

const Doa4NativeBackend::Tier2ShaderEntry* Doa4NativeBackend::GetOrCompileTier2VsForPs(
    const GuestShaderEntry& vs_guest,
    uint32_t vs_handle,
    const GuestVertexDeclKey* decl,
    uint64_t decl_hash,
    bool force_pos,
    const Tier2ShaderEntry* ps_entry) {
  if (!ps_entry) {
    // Depth-only pass: export SV_Position only (o0).
    return GetOrCompileTier2Shader(vs_handle, vs_guest, decl, decl_hash, force_pos, true, {});
  }
  // Match VSOut register layout 1:1 with PSIn (o1..oN == v1..vN in sorted TEXCOORD order).
  return GetOrCompileTier2Shader(vs_handle, vs_guest, decl, decl_hash, force_pos, true,
                                 ps_entry->semantic_ids);
}

void Doa4NativeBackend::QueryDrawPredictionMeta(
    const Draw3DCmd& draw,
    uint64_t& out_vs_key,
    uint64_t& out_ps_key,
    uint32_t& out_used_mask,
    std::array<uint16_t, rex::gpu::unlocked::kPredRegCount>* out_pred_slots) const noexcept {
  out_vs_key = static_cast<uint64_t>(draw.vs_handle);
  out_ps_key = static_cast<uint64_t>(draw.ps_handle);
  out_used_mask = 0u;
  if (out_pred_slots != nullptr) {
    for (uint32_t r = 0u; r < rex::gpu::unlocked::kPredRegCount; ++r) {
      (*out_pred_slots)[r] = static_cast<uint16_t>(kPredXenosRegIndices[r]);
    }
  }

  auto vit = exec_guest_shaders_.find(draw.vs_handle);
  if (vit == exec_guest_shaders_.end() || !vit->second.parsed) {
    return;
  }
  const GuestShaderEntry& vs_guest = vit->second;
  const bool depth_only = (draw.ps_handle == 0u);
  const GuestShaderEntry* ps_guest_ptr = nullptr;
  if (!depth_only) {
    auto pit = exec_guest_shaders_.find(draw.ps_handle);
    if (pit == exec_guest_shaders_.end() || !pit->second.parsed) {
      return;
    }
    ps_guest_ptr = &pit->second;
  }

  const bool force_pos =
      depth_only ? vs_guest.parsed->no_remap
                 : (vs_guest.parsed->no_remap || ps_guest_ptr->parsed->no_remap ||
                    (vs_guest.parsed->interpolators.empty() &&
                     !ps_guest_ptr->parsed->interpolators.empty()) ||
                    (!vs_guest.parsed->interpolators.empty() &&
                     ps_guest_ptr->parsed->interpolators.empty()));

  const Tier2ShaderEntry* ps_entry = nullptr;
  if (!depth_only) {
    Tier2ShaderKey ps_key{};
    ps_key.handle = draw.ps_handle;
    ps_key.generation = ps_guest_ptr->generation;
    ps_key.decl_hash = 0u;
    ps_key.force_positional_interp = force_pos;
    ps_key.filter_vs_to_ps_semantics = false;
    ps_key.enable_alpha_test = (draw.alpha_test[0] > 0.5f);
    auto ps_it = tier2_ps_cache_.find(ps_key);
    if (ps_it == tier2_ps_cache_.end() || ps_it->second.failed || !ps_it->second.shader) {
      return;
    }
    ps_entry = &ps_it->second;
    out_ps_key = ps_entry->shader_id;
  } else {
    out_ps_key = 0u;
  }

  const uint64_t decl_hash =
      (draw.decl_hash != 0u && draw.decl.element_count > 0u) ? draw.decl_hash : 0u;
  Tier2ShaderKey vs_key{};
  vs_key.handle = draw.vs_handle;
  vs_key.generation = vs_guest.generation;
  vs_key.decl_hash = decl_hash;
  vs_key.force_positional_interp = force_pos;
  vs_key.filter_vs_to_ps_semantics = true;
  vs_key.enable_alpha_test = false;
  if (ps_entry && !ps_entry->semantic_ids.empty()) {
    // ps_entry->semantic_ids is pre-sorted and deduplicated at creation time.
    const size_t n = std::min<size_t>(ps_entry->semantic_ids.size(), vs_key.ps_required_sems.size());
    for (size_t i = 0u; i < n; ++i) {
      vs_key.ps_required_sems[i] = ps_entry->semantic_ids[i];
    }
    vs_key.ps_required_sems_count = static_cast<uint8_t>(n);
  }
  auto vs_it = tier2_vs_cache_.find(vs_key);
  if (vs_it == tier2_vs_cache_.end() || vs_it->second.failed || !vs_it->second.shader) {
    out_ps_key = static_cast<uint64_t>(draw.ps_handle);
    return;
  }
  const Tier2ShaderEntry& vs_entry = vs_it->second;
  out_vs_key = vs_entry.shader_id;
  if (draw.vs_const_layout_hash != 0u) {
    if (draw.vs_const_layout_hash != vs_entry.const_ranges_hash) {
      return;
    }
    if (out_pred_slots != nullptr) {
      *out_pred_slots = vs_entry.pred_reg_packed_slots;
    }
  }
  if (!vs_entry.pred_cf_program.has_bool_dep) {
    out_used_mask = vs_entry.pred_reg_used_mask;
    return;
  }
  uint32_t key_bools[4]{};
  for (uint32_t w = 0u; w < 4u; ++w) {
    key_bools[w] = draw.vs_bools[w] & vs_entry.pred_cf_program.bool_dep_mask[w];
  }
  for (uint32_t s = 0u; s < 8u; ++s) {
    const auto& slot = vs_entry.pred_bool_cache[s];
    if (slot.valid && slot.masked_bools[0] == key_bools[0] &&
        slot.masked_bools[1] == key_bools[1] && slot.masked_bools[2] == key_bools[2] &&
        slot.masked_bools[3] == key_bools[3]) {
      out_used_mask = slot.used_mask;
      return;
    }
  }
  const uint32_t active_mask = EvaluatePredRegUsedMask(vs_entry.pred_cf_program, draw.vs_bools);
  auto& dst_slot = vs_entry.pred_bool_cache[vs_entry.pred_bool_cache_next & 7u];
  vs_entry.pred_bool_cache_next = static_cast<uint8_t>((vs_entry.pred_bool_cache_next + 1u) & 7u);
  for (uint32_t w = 0u; w < 4u; ++w) {
    dst_slot.masked_bools[w] = key_bools[w];
  }
  dst_slot.used_mask = active_mask;
  dst_slot.valid = true;
  out_used_mask = active_mask;
}

bool Doa4NativeBackend::EnsureTransferBuffer(SDL_GPUTransferBuffer** buf,
                                             uint32_t* cap,
                                             uint32_t needed_bytes) {
  if (*buf && *cap >= needed_bytes) {
    return true;
  }
  const uint32_t alloc_size = ComputeGrowSize(*cap, needed_bytes, kMinTransferBufBytes);
  if (*buf) {
    SDL_ReleaseGPUTransferBuffer(device_, *buf);
    *buf = nullptr;
    *cap = 0u;
  }
  SDL_GPUTransferBufferCreateInfo info{};
  info.usage = SDL_GPU_TRANSFERBUFFERUSAGE_UPLOAD;
  info.size = alloc_size;
  *buf = SDL_CreateGPUTransferBuffer(device_, &info);
  if (!*buf) {
    return false;
  }
  *cap = alloc_size;
  return true;
}

bool Doa4NativeBackend::EnsureGpuBuffer(SDL_GPUBuffer** buf,
                                        uint32_t* cap,
                                        uint32_t usage,
                                        uint32_t needed_bytes) {
  if (*buf && *cap >= needed_bytes) {
    return true;
  }
  const uint32_t new_cap = ComputeGrowSize(*cap, needed_bytes, kMinInline3DBufBytes);
  if (*buf) {
    SDL_ReleaseGPUBuffer(device_, *buf);
    *buf = nullptr;
    *cap = 0u;
  }
  SDL_GPUBufferCreateInfo info{};
  info.usage = usage;
  info.size = new_cap;
  *buf = SDL_CreateGPUBuffer(device_, &info);
  if (!*buf) {
    return false;
  }
  *cap = new_cap;
  return true;
}

SDL_GPUTransferBuffer* Doa4NativeBackend::SelectTransferBuffer(uint32_t needed_bytes,
                                                               uint32_t steady_max_bytes,
                                                               SDL_GPUTransferBuffer** steady_buf,
                                                               uint32_t* steady_cap,
                                                               SDL_GPUTransferBuffer** burst_buf,
                                                               uint32_t* burst_cap) {
  if (needed_bytes == 0u) {
    return nullptr;
  }
  if (ShouldUseBurstTransferBuffer(needed_bytes, steady_max_bytes)) {
    return EnsureTransferBuffer(burst_buf, burst_cap, needed_bytes) ? *burst_buf : nullptr;
  }
  return EnsureTransferBuffer(steady_buf, steady_cap, needed_bytes) ? *steady_buf : nullptr;
}

bool Doa4NativeBackend::EnsureVertexBuffers(uint32_t needed_bytes) {
  if (!vertex_buf_ || vertex_buf_capacity_ < needed_bytes) {
    const uint32_t new_cap =
        ComputeGrowSize(vertex_buf_capacity_, needed_bytes, kMinVertexBufBytes);
    if (vertex_buf_) {
      SDL_ReleaseGPUBuffer(device_, vertex_buf_);
      vertex_buf_ = nullptr;
      vertex_buf_capacity_ = 0u;
    }
    SDL_GPUBufferCreateInfo buf_info{};
    buf_info.usage = SDL_GPU_BUFFERUSAGE_VERTEX;
    buf_info.size = new_cap;
    vertex_buf_ = SDL_CreateGPUBuffer(device_, &buf_info);
    if (!vertex_buf_) {
      return false;
    }
    vertex_buf_capacity_ = new_cap;
  }
  return EnsureTransferBuffer(&vertex_transfer_buf_, &vertex_transfer_capacity_, needed_bytes);
}

bool Doa4NativeBackend::EnsureInline3DBuffers(uint32_t vb_bytes, uint32_t ib_bytes) {
  if (vb_bytes > 0u) {
    if (!EnsureGpuBuffer(&inline_3d_vb_, &inline_3d_vb_capacity_,
                         SDL_GPU_BUFFERUSAGE_GRAPHICS_STORAGE_READ, vb_bytes)) {
      return false;
    }
  }
  if (ib_bytes > 0u) {
    if (!EnsureGpuBuffer(&inline_3d_ib_, &inline_3d_ib_capacity_, SDL_GPU_BUFFERUSAGE_INDEX,
                         ib_bytes)) {
      return false;
    }
  }
  return true;
}

void Doa4NativeBackend::DrainPendingShaderEvictions() {
  std::vector<uint32_t> handles;
  {
    std::lock_guard<std::mutex> lock(guest_shaders_mutex_);
    if (pending_shader_evictions_.empty()) {
      return;
    }
    handles = std::move(pending_shader_evictions_);
    pending_shader_evictions_.clear();
  }
  for (uint32_t h : handles) {
    EvictShaderHandleOnUiThread(h);
  }
}

void Doa4NativeBackend::EvictShaderHandleOnUiThread(uint32_t handle) {
  if (!device_ || handle == 0u) {
    return;
  }
  ready_draw_shader_combos_.clear();
  std::unordered_set<uint64_t> dead_ids;
  auto erase_from = [&](auto& cache) {
    for (auto it = cache.begin(); it != cache.end();) {
      if (it->first.handle == handle) {
        if (it->second.shader_id != 0u) {
          dead_ids.insert(it->second.shader_id);
        }
        if (it->second.shader) {
          SDL_ReleaseGPUShader(device_, it->second.shader);
        }
        it = cache.erase(it);
      } else {
        ++it;
      }
    }
  };
  erase_from(tier2_vs_cache_);
  erase_from(tier2_ps_cache_);

  if (!dead_ids.empty()) {
    for (auto it = tier2_pipeline_cache_.begin(); it != tier2_pipeline_cache_.end();) {
      if (dead_ids.contains(it->first.vs_shader_id) ||
          dead_ids.contains(it->first.ps_shader_id)) {
        if (it->second) {
          SDL_ReleaseGPUGraphicsPipeline(device_, it->second);
        }
        it = tier2_pipeline_cache_.erase(it);
      } else {
        ++it;
      }
    }
    UpdatePipelineCount();
  }
}

void Doa4NativeBackend::ReleaseCachedBuffer(CachedBuffer& entry, bool is_index) {
  if (entry.alloc.IsValid()) {
    auto& arena = is_index ? ib_arena_ : vb_arena_;
    arena.Free(entry.alloc);
    entry.alloc = BufferArenaAlloc{};
    entry.buffer = nullptr;
    entry.offset = 0u;
  } else if (entry.buffer) {
    if (device_) {
      SDL_ReleaseGPUBuffer(device_, entry.buffer);
    }
    entry.buffer = nullptr;
    entry.offset = 0u;
  }
}

void Doa4NativeBackend::ExecuteEviction(const EvictResourceCmd& ev) {
  if (!device_) {
    return;
  }
  const uint32_t target = ev.addr_or_handle;
  if (target == 0u) {
    return;
  }
  auto erase_pred_rt = [&](std::unordered_map<uint32_t, CachedTexture>& m) {
    if (auto it = m.find(target); it != m.end()) {
      if (pred_present_override_.texture == it->second.texture) {
        pred_present_override_ = {};
      }
      RecycleRtToPool(it->second);
      m.erase(it);
    }
  };
  switch (ev.kind) {
    case EvictResourceCmd::Kind::kTextureAddr: {
      if (target == present_alias_addr_) {
        present_alias_addr_ = 0u;
      }
      erase_pred_rt(pred_rt_overrides_);
      erase_pred_rt(pred_depth_overrides_);
      erase_pred_rt(pred_offscreen_overrides_);
      if (auto it = rt_aliases_.find(target); it != rt_aliases_.end()) {
        RecycleRtToPool(it->second);
        rt_aliases_.erase(it);
      }
      if (auto it = depth_aliases_.find(target); it != depth_aliases_.end()) {
        RecycleRtToPool(it->second);
        depth_aliases_.erase(it);
      }
      for (auto it = texture_cache_.begin(); it != texture_cache_.end();) {
        if (it->first == static_cast<uint64_t>(target) ||
            (it->second.phys_addr != 0u && it->second.phys_addr == target) ||
            (it->second.mip_phys_addr != 0u && it->second.mip_phys_addr == target)) {
          RecycleTextureToPool(it->second);
          texture_cache_bytes_ -= std::min(texture_cache_bytes_, it->second.approx_bytes);
          it = texture_cache_.erase(it);
        } else {
          ++it;
        }
      }
      stats_.evictions_tex += 1u;
      stats_.evictions_executed += 1u;
      break;
    }
    case EvictResourceCmd::Kind::kRtAddr: {
      if (target == present_alias_addr_) {
        present_alias_addr_ = 0u;
      }
      erase_pred_rt(pred_rt_overrides_);
      erase_pred_rt(pred_depth_overrides_);
      erase_pred_rt(pred_offscreen_overrides_);
      auto erase_rt = [&](std::unordered_map<uint32_t, CachedTexture>& m) {
        if (auto it = m.find(target); it != m.end()) {
          RecycleRtToPool(it->second);
          m.erase(it);
        }
      };
      erase_rt(offscreen_rts_);
      erase_rt(offscreen_depths_);
      erase_rt(rt_aliases_);
      erase_rt(depth_aliases_);
      stats_.evictions_rt += 1u;
      stats_.evictions_executed += 1u;
      break;
    }
    case EvictResourceCmd::Kind::kVertexBufPhys: {
      for (auto it = vb_cache_.begin(); it != vb_cache_.end();) {
        if (it->second.phys_addr == target) {
          vb_cache_bytes_ -= std::min<uint64_t>(vb_cache_bytes_, it->second.size);
          ReleaseCachedBuffer(it->second, false);
          it = vb_cache_.erase(it);
        } else {
          ++it;
        }
      }
      stats_.evictions_vb += 1u;
      stats_.evictions_executed += 1u;
      break;
    }
    case EvictResourceCmd::Kind::kIndexBufPhys: {
      for (auto it = ib_cache_.begin(); it != ib_cache_.end();) {
        if (it->second.phys_addr == target) {
          ib_cache_bytes_ -= std::min<uint64_t>(ib_cache_bytes_, it->second.size);
          ReleaseCachedBuffer(it->second, true);
          it = ib_cache_.erase(it);
        } else {
          ++it;
        }
      }
      stats_.evictions_ib += 1u;
      stats_.evictions_executed += 1u;
      break;
    }
    case EvictResourceCmd::Kind::kShaderHandle: {
      EvictGuestShader(target);
      DrainPendingShaderEvictions();
      stats_.evictions_shader += 1u;
      stats_.evictions_executed += 1u;
      break;
    }
  }
}

void Doa4NativeBackend::ExecuteEvictionsOnly(std::vector<EvictResourceCmd>& evictions) {
  if (!device_) {
    evictions.clear();
    return;
  }
  for (const EvictResourceCmd& ev : evictions) {
    ExecuteEviction(ev);
  }
  evictions.clear();
  DrainPendingShaderEvictions();
}

void Doa4NativeBackend::ClearPredictedPresentOverride() noexcept {
  pred_present_override_ = {};
}

void Doa4NativeBackend::ReleasePredictedScratchRts() {
  pred_present_override_ = {};
  for (auto& [key, entry] : pred_rt_overrides_) {
    (void)key;
    if (entry.texture) {
      if (device_) {
        RecycleRtToPool(entry);
      }
      entry.texture = nullptr;
    }
  }
  pred_rt_overrides_.clear();
  for (auto& [key, entry] : pred_depth_overrides_) {
    (void)key;
    if (entry.texture) {
      if (device_) {
        RecycleRtToPool(entry);
      }
      entry.texture = nullptr;
    }
  }
  pred_depth_overrides_.clear();
  for (auto& [key, entry] : pred_offscreen_overrides_) {
    (void)key;
    if (entry.texture) {
      if (device_) {
        RecycleRtToPool(entry);
      }
      entry.texture = nullptr;
    }
  }
  pred_offscreen_overrides_.clear();
}

void Doa4NativeBackend::TrimIdlePools() {
  if (!device_) {
    return;
  }
  ReleasePredictedScratchRts();
  auto release_tex = [this](SDL_GPUTexture* t) {
    if (t) SDL_ReleaseGPUTexture(device_, t);
  };
  rt_pool_.DrainAll(release_tex);
  tex_pool_.DrainAll(release_tex);
}

void Doa4NativeBackend::EnforceCacheCaps(uint64_t current_frame) {
  if (!device_) {
    return;
  }
  constexpr uint64_t kBufTargetBytes = (kMaxBufferCacheBytes * 85ull) / 100ull;
  constexpr uint64_t kTexTargetBytes = (kMaxTextureCacheBytes * 85ull) / 100ull;

  std::vector<uint64_t> evicted_tex;
  std::vector<uint64_t> evicted_vb;
  std::vector<uint64_t> evicted_ib;

  auto trim_buf_cache = [&](std::unordered_map<uint64_t, CachedBuffer>& cache, uint64_t& bytes,
                            bool is_index, std::vector<uint64_t>& evicted_keys) {
    if (bytes <= kMaxBufferCacheBytes) {
      return;
    }
    std::vector<LruEvictCandidate> candidates;
    candidates.reserve(cache.size());
    for (const auto& [key, entry] : cache) {
      if (entry.last_used_frame < current_frame) {
        candidates.push_back(LruEvictCandidate{key, entry.last_used_frame, entry.size});
      }
    }
    const std::vector<uint64_t> victim_keys =
        SelectLruEvictions(std::move(candidates), current_frame, bytes, kBufTargetBytes);
    evicted_keys.reserve(victim_keys.size());
    for (uint64_t key : victim_keys) {
      auto it = cache.find(key);
      if (it == cache.end()) {
        continue;
      }
      bytes -= std::min<uint64_t>(bytes, it->second.size);
      ReleaseCachedBuffer(it->second, is_index);
      cache.erase(it);
      evicted_keys.push_back(key);
      if (is_index) {
        stats_.evictions_ib += 1u;
      } else {
        stats_.evictions_vb += 1u;
      }
      stats_.evictions_executed += 1u;
    }
  };
  trim_buf_cache(vb_cache_, vb_cache_bytes_, false, evicted_vb);
  trim_buf_cache(ib_cache_, ib_cache_bytes_, true, evicted_ib);

  auto release_empty_slabs = [&](NativeBufferArena& arena, std::vector<SDL_GPUBuffer*>& slabs) {
    for (uint32_t i = 0u; i < static_cast<uint32_t>(slabs.size()); ++i) {
      if (slabs[i] != nullptr && arena.IsSlabEmpty(i)) {
        SDL_ReleaseGPUBuffer(device_, slabs[i]);
        slabs[i] = nullptr;
      }
    }
  };
  release_empty_slabs(vb_arena_, vb_slabs_);
  release_empty_slabs(ib_arena_, ib_slabs_);

  if (texture_cache_bytes_ > kMaxTextureCacheBytes) {
    std::vector<LruEvictCandidate> candidates;
    candidates.reserve(texture_cache_.size());
    for (const auto& [key, entry] : texture_cache_) {
      if (entry.last_used_frame < current_frame) {
        candidates.push_back(LruEvictCandidate{key, entry.last_used_frame, entry.approx_bytes});
      }
    }
    const std::vector<uint64_t> victim_keys = SelectLruEvictions(
        std::move(candidates), current_frame, texture_cache_bytes_, kTexTargetBytes);
    evicted_tex.reserve(victim_keys.size());
    for (uint64_t key : victim_keys) {
      auto it = texture_cache_.find(key);
      if (it == texture_cache_.end()) {
        continue;
      }
      if (it->second.texture) {
        SDL_ReleaseGPUTexture(device_, it->second.texture);
      }
      texture_cache_bytes_ -= std::min(texture_cache_bytes_, it->second.approx_bytes);
      texture_cache_.erase(it);
      evicted_tex.push_back(key);
      stats_.evictions_tex += 1u;
      stats_.evictions_executed += 1u;
    }
  }

  if (!evicted_tex.empty() || !evicted_vb.empty() || !evicted_ib.empty()) {
    std::lock_guard<std::mutex> lock(evicted_feedback_mutex_);
    evicted_feedback_.RecordBatch(evicted_tex, evicted_vb, evicted_ib);
    evicted_feedback_gen_.store(evicted_feedback_.generation, std::memory_order_release);
  }
}

void Doa4NativeBackend::ExecuteFrame(SDL_GPUCommandBuffer*& cmd,
                                     const NativeFrameBundle& bundle,
                                     std::vector<TextureUploadCmd>& tex_uploads,
                                     std::vector<BufferUploadCmd>& buf_uploads,
                                     std::vector<EvictResourceCmd>& prior_evictions,
                                     std::vector<EvictResourceCmd>& post_evictions,
                                     bool defer_post_evictions,
                                     std::vector<EvictResourceCmd>* deferred_evictions_out,
                                     bool is_partial_chunk) {
  pred_present_override_ = {};
  const NativeFrameCommands& frame = bundle.cmds;
  const Native3DFrameData& d3d = bundle.d3d;
  if (!device_ || !cmd || !main_color_) {
    tex_uploads.clear();
    buf_uploads.clear();
    if (device_) {
      for (const EvictResourceCmd& ev : prior_evictions) {
        ExecuteEviction(ev);
      }
      for (const EvictResourceCmd& ev : frame.evictions) {
        ExecuteEviction(ev);
      }
      for (const EvictResourceCmd& ev : post_evictions) {
        ExecuteEviction(ev);
      }
      DrainPendingShaderEvictions();
    }
    prior_evictions.clear();
    post_evictions.clear();
    return;
  }

  const auto exec_t0 = std::chrono::steady_clock::now();
  const uint64_t current_frame = stats_.frames_executed + 1u;
  cur_frame_upload_us_ = 0u;
  cur_frame_pso_pre_us_ = 0u;
  cur_frame_precompile_us_ = 0u;
  cur_frame_shader_us_ = 0u;
  cur_frame_pso_us_ = 0u;
  cur_frame_ps_jobs_ = 0u;
  cur_frame_vs_jobs_ = 0u;
  cur_frame_psos_created_ = 0u;
  const NativeShaderCacheStats frame_sc_start = shader_cache_.GetStats();

  const int32_t aniso_override = aniso_override_.load(std::memory_order_relaxed);

  // Execute evictions from superseded/overwritten frames BEFORE the copy pass so stale entries
  // at reused physical addresses are released before the new frame uploads replacements.
  for (const EvictResourceCmd& ev : prior_evictions) {
    ExecuteEviction(ev);
  }
  prior_evictions.clear();
  DrainPendingShaderEvictions();

  // Review Focus #2 & #5: All texture, cached VB/IB, 2D vertex, and 3D inline buffer uploads
  // execute in a SINGLE copy pass BEFORE any render pass opens.
  const bool need_white_2d = !white_tex_uploaded_ && (white_tex_ != nullptr);
  const bool need_white_cube = !white_cube_uploaded_ && (white_cube_ != nullptr);
  const bool need_white_3d = !white_3d_uploaded_ && (white_3d_ != nullptr);
  const bool need_tex_uploads =
      need_white_2d || need_white_cube || need_white_3d || !tex_uploads.empty();
  const bool need_vtx_upload = !frame.vertices.empty();
  const bool need_dummy_vb = !dummy_vb_uploaded_ && (dummy_vb_ != nullptr);
  const bool need_inline_vb = !d3d.inline_vb_bytes.empty();
  const bool need_inline_ib = !d3d.inline_indices.empty();
  const bool need_buf_uploads =
      need_dummy_vb || !buf_uploads.empty() || need_inline_vb || need_inline_ib;

  bool vtx_uploaded = false;
  bool inline_3d_vb_uploaded = false;
  bool inline_3d_ib_uploaded = false;
  uint32_t inline_3d_vb_valid_bytes = 0u;

  if (need_tex_uploads || need_vtx_upload || need_buf_uploads) {
    const auto upload_t0 = std::chrono::steady_clock::now();
    struct PlannedTexSlice {
      uint64_t key = 0u;
      uint32_t phys_addr = 0u;
      uint32_t mip_phys_addr = 0u;
      SDL_GPUTexture* dst_tex = nullptr;
      uint32_t offset = 0u;
      uint32_t base_w = 0u;
      uint32_t base_h = 0u;
      uint32_t base_depth_or_layers = 1u;
      uint32_t num_levels = 1u;
      uint32_t mip_level = 0u;
      uint32_t w = 0u;
      uint32_t h = 0u;
      uint32_t layer = 0u;
      uint32_t z = 0u;
      int32_t sdl_fmt = 0;
      NativeTextureDimension dim = NativeTextureDimension::k2D;
      const uint8_t* src = nullptr;
      uint32_t src_row_pitch = 0u;
      uint32_t dst_row_pitch = 0u;
      uint32_t copy_row_bytes = 0u;
      uint32_t pixels_per_row = 0u;
      uint32_t rows_count = 0u;
      uint32_t size = 0u;
      uint64_t approx_total_bytes = 0u;
      uint8_t fallback_kind = 0u;  // 0=normal, 1=white2d, 2=white_cube, 3=white_3d
      bool is_new_tex = false;
      bool is_first_slice = false;
      bool is_last_slice = false;
    };

    struct PlannedBufUpload {
      uint64_t key = 0u;
      uint32_t phys_addr = 0u;
      bool is_index = false;
      bool is_dummy = false;
      bool is_inline_vb = false;
      bool is_inline_ib = false;
      bool is_new_buf = false;
      SDL_GPUBuffer* dst_buf = nullptr;
      uint32_t dst_offset = 0u;
      uint32_t offset = 0u;
      const uint8_t* src = nullptr;
      uint32_t src_size = 0u;
      uint32_t upload_size = 0u;
      BufferArenaAlloc new_alloc{};
    };

    static constexpr uint8_t kWhitePixel[4] = {0xFFu, 0xFFu, 0xFFu, 0xFFu};
    static constexpr uint8_t kZeroDummyVb[kDummyVbBytes] = {};

    std::vector<PlannedTexSlice> planned_tex;
    uint32_t tex_cursor = 0u;
    size_t tex_overflow_start = tex_uploads.size();

    auto plan_fallback_slice = [&](SDL_GPUTexture* tex, uint32_t layer, uint32_t z,
                                   uint8_t fb_kind, bool first, bool last) {
      const uint32_t off = AlignUpU32(tex_cursor, kTexTransferAlign);
      const uint32_t dst_row_pitch = is_d3d12_ ? kD3d12TexRowPitchAlign : 4u;
      const uint32_t pixels_per_row = is_d3d12_ ? (kD3d12TexRowPitchAlign / 4u) : 0u;
      planned_tex.push_back(PlannedTexSlice{
          0u, 0u, 0u, tex, off, 1u, 1u, fb_kind == 2u ? 6u : 1u, 1u, 0u, 1u, 1u, layer, z,
          static_cast<int32_t>(kMainColorFormat),
          fb_kind == 2u ? NativeTextureDimension::kCube
                        : (fb_kind == 3u ? NativeTextureDimension::k3D
                                         : NativeTextureDimension::k2D),
          kWhitePixel, 4u, dst_row_pitch, 4u, pixels_per_row, 1u, dst_row_pitch, 4u, fb_kind,
          false, first, last,
      });
      tex_cursor = off + dst_row_pitch;
    };

    if (need_white_2d) {
      plan_fallback_slice(white_tex_, 0u, 0u, 1u, true, true);
    }
    if (need_white_cube) {
      for (uint32_t face = 0u; face < 6u; ++face) {
        plan_fallback_slice(white_cube_, face, 0u, 2u, face == 0u, face == 5u);
      }
    }
    if (need_white_3d) {
      plan_fallback_slice(white_3d_, 0u, 0u, 3u, true, true);
    }

    planned_tex.reserve(planned_tex.size() + tex_uploads.size());
    for (size_t idx = 0u; idx < tex_uploads.size(); ++idx) {
      const TextureUploadCmd& u = tex_uploads[idx];
      if (u.width == 0u || u.height == 0u || u.pixels.empty()) {
        stats_.textures_failed += 1u;
        continue;
      }
      const TextureFormatLayout layout = GetTextureFormatLayout(u.format);
      if (layout.sdl_format == SDL_GPU_TEXTUREFORMAT_INVALID || layout.block_dim == 0u ||
          layout.bytes_per_block == 0u) {
        stats_.textures_failed += 1u;
        continue;
      }
      const bool is_cube = (u.dimension == NativeTextureDimension::kCube);
      const bool is_3d = (u.dimension == NativeTextureDimension::k3D);
      uint32_t slices = 1u;
      if (is_cube) {
        if (u.depth_or_layers != 6u) {
          stats_.textures_failed += 1u;
          continue;
        }
        slices = 6u;
      } else if (is_3d) {
        slices = u.depth_or_layers;
        if (slices == 0u || slices > kMaxTexture3DDim || u.width > kMaxTexture3DDim ||
            u.height > kMaxTexture3DDim) {
          stats_.textures_failed += 1u;
          continue;
        }
      } else if (u.width > kMaxTextureDim || u.height > kMaxTextureDim) {
        stats_.textures_failed += 1u;
        continue;
      }

      const uint32_t block_dim = layout.block_dim;
      const uint32_t tex_w = (block_dim == 4u) ? AlignUpU32(u.width, 4u) : u.width;
      const uint32_t tex_h = (block_dim == 4u) ? AlignUpU32(u.height, 4u) : u.height;
      const uint32_t max_dim = is_3d ? kMaxTexture3DDim : kMaxTextureDim;
      if (tex_w == 0u || tex_h == 0u || tex_w > max_dim || tex_h > max_dim) {
        stats_.textures_failed += 1u;
        continue;
      }

      TextureUploadCmd::MipSliceDesc single_mip_fallback{};
      const TextureUploadCmd::MipSliceDesc* mip_descs = nullptr;
      uint32_t mip_count = 1u;
      if (!u.mips.empty()) {
        mip_descs = u.mips.data();
        mip_count = static_cast<uint32_t>(u.mips.size());
      } else {
        single_mip_fallback.width = u.width;
        single_mip_fallback.height = u.height;
        single_mip_fallback.depth_or_layers = slices;
        single_mip_fallback.row_pitch_bytes = u.row_pitch_bytes;
        single_mip_fallback.slice_pitch_bytes = u.slice_pitch_bytes;
        single_mip_fallback.data_offset = 0u;
        mip_descs = &single_mip_fallback;
        mip_count = 1u;
      }

      const uint32_t max_possible_dim = std::max(std::max(tex_w, tex_h), is_3d ? slices : 1u);
      const uint32_t max_valid_levels =
          static_cast<uint32_t>(std::bit_width(max_possible_dim));
      if (mip_count == 0u || mip_count > max_valid_levels) {
        stats_.textures_failed += 1u;
        continue;
      }

      struct ValidatedMip {
        uint32_t upload_w = 0u;
        uint32_t upload_h = 0u;
        uint32_t mip_slices = 1u;
        uint32_t src_row_pitch = 0u;
        uint32_t dst_row_pitch = 0u;
        uint32_t min_row_bytes = 0u;
        uint32_t pixels_per_row = 0u;
        uint32_t block_h = 0u;
        uint64_t slice_pitch = 0u;
        uint32_t slice_upload_bytes = 0u;
        uint32_t data_offset = 0u;
      };
      std::array<ValidatedMip, 16u> validated_mips{};
      if (mip_count > validated_mips.size()) {
        stats_.textures_failed += 1u;
        continue;
      }

      uint64_t approx_total = 0u;
      bool mips_valid = true;
      for (uint32_t m = 0u; m < mip_count; ++m) {
        const TextureUploadCmd::MipSliceDesc& md = mip_descs[m];
        if (md.width == 0u || md.height == 0u || md.data_offset >= u.pixels.size()) {
          mips_valid = false;
          break;
        }
        const uint32_t mip_block_w = (block_dim == 4u) ? AlignUpU32(md.width, 4u) : md.width;
        const uint32_t mip_block_h = (block_dim == 4u) ? AlignUpU32(md.height, 4u) : md.height;
        // Pinned SDL3 D3D12 copies dst_region.w/h verbatim into D3D12_SUBRESOURCE_FOOTPRINT,
        // which requires 4x4 block-multiple extents for BC mips (including 2x2/1x1). Vulkan and
        // Metal copy dst_region.w/h into imageExtent/sourceSize, which must be a multiple of the
        // 4x4 block extent (unless reaching the mip edge) and must not exceed the mip dimensions.
        const uint32_t mip_edge_w = std::max(1u, tex_w >> m);
        const uint32_t mip_edge_h = std::max(1u, tex_h >> m);
        const uint32_t mip_upload_w = (block_dim == 4u)
                                          ? (is_d3d12_ ? mip_block_w
                                                       : std::min(mip_block_w, mip_edge_w))
                                          : md.width;
        const uint32_t mip_upload_h = (block_dim == 4u)
                                          ? (is_d3d12_ ? mip_block_h
                                                       : std::min(mip_block_h, mip_edge_h))
                                          : md.height;
        const uint32_t max_mip_w = (block_dim == 4u && is_d3d12_)
                                       ? AlignUpU32(mip_edge_w, 4u)
                                       : mip_edge_w;
        const uint32_t max_mip_h = (block_dim == 4u && is_d3d12_)
                                       ? AlignUpU32(mip_edge_h, 4u)
                                       : mip_edge_h;
        const uint32_t expected_slices = is_cube ? 6u : (is_3d ? std::max(1u, slices >> m) : 1u);
        const uint32_t mip_slices = is_cube ? 6u : (is_3d ? md.depth_or_layers : 1u);
        if (mip_upload_w == 0u || mip_upload_h == 0u || mip_upload_w > max_mip_w ||
            mip_upload_h > max_mip_h || mip_slices == 0u || mip_slices > expected_slices) {
          mips_valid = false;
          break;
        }

        const uint32_t block_w = mip_block_w / block_dim;
        const uint32_t block_h = mip_block_h / block_dim;
        const uint32_t min_row_bytes = block_w * layout.bytes_per_block;
        const size_t avail_bytes = u.pixels.size() - static_cast<size_t>(md.data_offset);
        if (block_h == 0u || md.row_pitch_bytes < min_row_bytes || avail_bytes < min_row_bytes) {
          mips_valid = false;
          break;
        }
        if (static_cast<uint64_t>(block_h - 1u) >
            (avail_bytes - min_row_bytes) / static_cast<size_t>(md.row_pitch_bytes)) {
          mips_valid = false;
          break;
        }
        const uint64_t min_slice_needed =
            static_cast<uint64_t>(block_h - 1u) * static_cast<uint64_t>(md.row_pitch_bytes) +
            static_cast<uint64_t>(min_row_bytes);
        const uint64_t slice_pitch =
            (mip_slices > 1u)
                ? ((md.slice_pitch_bytes > 0u)
                       ? static_cast<uint64_t>(md.slice_pitch_bytes)
                       : static_cast<uint64_t>(md.row_pitch_bytes) * static_cast<uint64_t>(block_h))
                : min_slice_needed;
        if (slice_pitch < min_slice_needed) {
          mips_valid = false;
          break;
        }
        if (mip_slices > 1u &&
            static_cast<uint64_t>(mip_slices - 1u) >
                (avail_bytes - static_cast<size_t>(min_slice_needed)) / slice_pitch) {
          mips_valid = false;
          break;
        }

        // Pad staging row pitch to 256 bytes on D3D12 so SDL3's D3D12_UploadToTexture skips
        // per-slice temporary upload buffer allocation (CreateCommittedResource) on small mips.
        const uint32_t dst_row_pitch =
            (is_d3d12_ && (kD3d12TexRowPitchAlign % layout.bytes_per_block == 0u))
                ? AlignUpU32(min_row_bytes, kD3d12TexRowPitchAlign)
                : min_row_bytes;
        const uint32_t pixels_per_row =
            (dst_row_pitch > min_row_bytes)
                ? ((dst_row_pitch / layout.bytes_per_block) * block_dim)
                : 0u;
        const uint64_t dst_slice_bytes_64 =
            static_cast<uint64_t>(dst_row_pitch) * static_cast<uint64_t>(block_h);
        const uint64_t approx_slice_bytes_64 =
            static_cast<uint64_t>(min_row_bytes) * static_cast<uint64_t>(block_h);
        if (dst_slice_bytes_64 == 0u ||
            dst_slice_bytes_64 > std::numeric_limits<uint32_t>::max()) {
          mips_valid = false;
          break;
        }
        validated_mips[m] = ValidatedMip{
            mip_upload_w,
            mip_upload_h,
            mip_slices,
            md.row_pitch_bytes,
            dst_row_pitch,
            min_row_bytes,
            pixels_per_row,
            block_h,
            slice_pitch,
            static_cast<uint32_t>(dst_slice_bytes_64),
            md.data_offset,
        };
        approx_total += approx_slice_bytes_64 * static_cast<uint64_t>(mip_slices);
      }
      if (!mips_valid) {
        stats_.textures_failed += 1u;
        continue;
      }

      // Dry-run transfer buffer space for all mips and slices before creating/modifying textures.
      uint32_t sim_cursor = tex_cursor;
      bool fits = true;
      for (uint32_t m = 0u; fits && m < mip_count; ++m) {
        const ValidatedMip& vm = validated_mips[m];
        for (uint32_t s = 0u; s < vm.mip_slices; ++s) {
          if (sim_cursor > std::numeric_limits<uint32_t>::max() - (kTexTransferAlign - 1u)) {
            fits = false;
            break;
          }
          const uint32_t off = AlignUpU32(sim_cursor, kTexTransferAlign);
          if (off > std::numeric_limits<uint32_t>::max() - vm.slice_upload_bytes) {
            fits = false;
            break;
          }
          sim_cursor = off + vm.slice_upload_bytes;
        }
      }
      if (!fits) {
        tex_overflow_start = idx;
        break;
      }

      const int32_t sdl_fmt_int = static_cast<int32_t>(layout.sdl_format);
      auto it = texture_cache_.find(u.key);
      SDL_GPUTexture* dst_tex = nullptr;
      bool is_new_tex = false;
      if (it != texture_cache_.end() && it->second.texture && it->second.width == tex_w &&
          it->second.height == tex_h && it->second.depth_or_layers == slices &&
          it->second.num_levels == mip_count && it->second.format == sdl_fmt_int &&
          it->second.dimension == u.dimension) {
        dst_tex = it->second.texture;
      } else {
        const TexPoolKey pool_key{tex_w, tex_h, slices, mip_count, sdl_fmt_int, u.dimension};
        if (auto pooled = tex_pool_.Acquire(pool_key); pooled.has_value()) {
          dst_tex = *pooled;
          stats_.tex_pool_hits += 1u;
        } else {
          const SDL_GPUTextureType sdl_type =
              is_cube ? SDL_GPU_TEXTURETYPE_CUBE
                      : (is_3d ? SDL_GPU_TEXTURETYPE_3D : SDL_GPU_TEXTURETYPE_2D);
          dst_tex = CreateTextureWithType(device_, sdl_type, layout.sdl_format,
                                          SDL_GPU_TEXTUREUSAGE_SAMPLER, tex_w, tex_h, slices,
                                          mip_count);
        }
        if (!dst_tex) {
          stats_.textures_failed += 1u;
          continue;
        }
        is_new_tex = true;
      }

      // Upload Cube faces as separate layers (layer=0..5, d=1) and 3D slices one Z-slice at a time
      // (z=slice, d=1) across every mip level, each 512B aligned (and 256B row-pitched on D3D12).
      for (uint32_t m = 0u; m < mip_count; ++m) {
        const ValidatedMip& vm = validated_mips[m];
        const uint8_t* mip_src = u.pixels.data() + static_cast<size_t>(vm.data_offset);
        for (uint32_t s = 0u; s < vm.mip_slices; ++s) {
          const uint32_t aligned_offset = AlignUpU32(tex_cursor, kTexTransferAlign);
          const uint8_t* slice_src = mip_src + static_cast<size_t>(s) * vm.slice_pitch;
          const bool is_first = (m == 0u && s == 0u);
          const bool is_last = (m + 1u == mip_count && s + 1u == vm.mip_slices);
          planned_tex.push_back(PlannedTexSlice{
              u.key,
              u.phys_addr,
              u.mip_phys_addr,
              dst_tex,
              aligned_offset,
              tex_w,
              tex_h,
              slices,
              mip_count,
              m,
              vm.upload_w,
              vm.upload_h,
              is_cube ? s : 0u,
              is_3d ? s : 0u,
              sdl_fmt_int,
              u.dimension,
              slice_src,
              vm.src_row_pitch,
              vm.dst_row_pitch,
              vm.min_row_bytes,
              vm.pixels_per_row,
              vm.block_h,
              vm.slice_upload_bytes,
              approx_total,
              0u,
              is_new_tex,
              is_first,
              is_last,
          });
          tex_cursor = aligned_offset + vm.slice_upload_bytes;
        }
      }
    }

    bool copy_tex_ready = false;
    SDL_GPUTransferBuffer* active_tex_transfer = nullptr;
    if (!planned_tex.empty() && tex_cursor > 0u) {
      active_tex_transfer = SelectTransferBuffer(
          tex_cursor, kSteadyTexTransferMaxBytes, &tex_transfer_buf_, &tex_transfer_capacity_,
          &burst_tex_transfer_buf_, &burst_tex_transfer_capacity_);
    }
    if (active_tex_transfer) {
      void* mapped = SDL_MapGPUTransferBuffer(device_, active_tex_transfer, true);
      if (mapped) {
        auto* dst = static_cast<uint8_t*>(mapped);
        for (const PlannedTexSlice& p : planned_tex) {
          if (p.src_row_pitch == p.dst_row_pitch && p.dst_row_pitch == p.copy_row_bytes) {
            std::memcpy(dst + p.offset, p.src, p.size);
          } else {
            for (uint32_t row = 0u; row < p.rows_count; ++row) {
              std::memcpy(dst + p.offset + static_cast<size_t>(row) * p.dst_row_pitch,
                          p.src + static_cast<size_t>(row) * p.src_row_pitch, p.copy_row_bytes);
            }
          }
        }
        SDL_UnmapGPUTransferBuffer(device_, active_tex_transfer);
        copy_tex_ready = true;
      }
    }

    bool copy_vtx_ready = false;
    uint32_t vtx_bytes = 0u;
    if (need_vtx_upload) {
      const uint64_t vtx_bytes_64 =
          static_cast<uint64_t>(frame.vertices.size()) * static_cast<uint64_t>(sizeof(Native2DVertex));
      if (vtx_bytes_64 > 0u && vtx_bytes_64 <= std::numeric_limits<uint32_t>::max()) {
        vtx_bytes = static_cast<uint32_t>(vtx_bytes_64);
        if (EnsureVertexBuffers(vtx_bytes)) {
          void* mapped = SDL_MapGPUTransferBuffer(device_, vertex_transfer_buf_, true);
          if (mapped) {
            std::memcpy(mapped, frame.vertices.data(), vtx_bytes);
            SDL_UnmapGPUTransferBuffer(device_, vertex_transfer_buf_);
            copy_vtx_ready = true;
          }
        }
      }
    }

    std::vector<PlannedBufUpload> planned_bufs;
    uint32_t buf_cursor = 0u;
    size_t buf_overflow_start = buf_uploads.size();
    bool copy_buf_ready = false;
    SDL_GPUTransferBuffer* active_buf_transfer = nullptr;
    if (need_buf_uploads) {
      if (need_dummy_vb) {
        planned_bufs.push_back(PlannedBufUpload{
            0u, 0u, false, true, false, false, false, dummy_vb_, 0u, 0u, kZeroDummyVb, kDummyVbBytes,
            kDummyVbBytes, BufferArenaAlloc{},
        });
        buf_cursor = kDummyVbBytes;
      }

      planned_bufs.reserve(planned_bufs.size() + buf_uploads.size() + 2u);
      for (size_t idx = 0u; idx < buf_uploads.size(); ++idx) {
        const BufferUploadCmd& u = buf_uploads[idx];
        if (u.data.empty() || u.data.size() > std::numeric_limits<uint32_t>::max() - 16u) {
          continue;
        }
        const uint32_t src_size = static_cast<uint32_t>(u.data.size());
        const uint32_t upload_size =
            u.is_index ? AlignUpU32(src_size, 4u) : std::max<uint32_t>(4u, AlignUpU32(src_size, 4u));
        if (buf_cursor > std::numeric_limits<uint32_t>::max() - (kBufTransferAlign - 1u)) {
          buf_overflow_start = idx;
          break;
        }
        const uint32_t aligned_off = AlignUpU32(buf_cursor, kBufTransferAlign);
        if (aligned_off > std::numeric_limits<uint32_t>::max() - upload_size) {
          buf_overflow_start = idx;
          break;
        }

        auto& cache = u.is_index ? ib_cache_ : vb_cache_;
        auto it = cache.find(u.key);
        SDL_GPUBuffer* dst_buf = nullptr;
        uint32_t dst_offset = 0u;
        bool is_new = false;
        BufferArenaAlloc new_alloc{};
        if (it != cache.end() && it->second.buffer && it->second.size == upload_size) {
          dst_buf = it->second.buffer;
          dst_offset = it->second.offset;
        } else {
          auto& arena = u.is_index ? ib_arena_ : vb_arena_;
          auto& slabs = u.is_index ? ib_slabs_ : vb_slabs_;
          const SDL_GPUBufferUsageFlags usage =
              u.is_index ? SDL_GPU_BUFFERUSAGE_INDEX : SDL_GPU_BUFFERUSAGE_GRAPHICS_STORAGE_READ;
          const BufferArenaAlloc alloc = arena.Allocate(upload_size);
          if (alloc.IsValid()) {
            if (alloc.slab_index >= slabs.size()) {
              slabs.resize(static_cast<size_t>(alloc.slab_index) + 1u, nullptr);
            }
            if (!slabs[alloc.slab_index]) {
              SDL_GPUBufferCreateInfo sinfo{};
              sinfo.usage = usage;
              sinfo.size = arena.SlabSize();
              slabs[alloc.slab_index] = SDL_CreateGPUBuffer(device_, &sinfo);
              if (!slabs[alloc.slab_index]) {
                arena.Free(alloc);
              }
            }
            if (slabs[alloc.slab_index]) {
              dst_buf = slabs[alloc.slab_index];
              dst_offset = alloc.offset;
              new_alloc = alloc;
              is_new = true;
            }
          }
          if (!dst_buf) {
            SDL_GPUBufferCreateInfo binfo{};
            binfo.usage = usage;
            binfo.size = upload_size;
            dst_buf = SDL_CreateGPUBuffer(device_, &binfo);
            if (!dst_buf) {
              continue;
            }
            dst_offset = 0u;
            is_new = true;
          }
        }

        planned_bufs.push_back(PlannedBufUpload{
            u.key, u.phys_addr, u.is_index, false, false, false, is_new, dst_buf, dst_offset,
            aligned_off, u.data.data(), src_size, upload_size, new_alloc,
        });
        buf_cursor = aligned_off + upload_size;
      }

      uint32_t inline_vb_upload_size = 0u;
      uint32_t inline_ib_upload_size = 0u;
      if (need_inline_vb && d3d.inline_vb_bytes.size() <= std::numeric_limits<uint32_t>::max() - 16u) {
        const uint32_t src_sz = static_cast<uint32_t>(d3d.inline_vb_bytes.size());
        inline_vb_upload_size = std::max<uint32_t>(4u, AlignUpU32(src_sz, 4u));
      }
      if (need_inline_ib) {
        const uint64_t ib_bytes_64 =
            static_cast<uint64_t>(d3d.inline_indices.size()) * sizeof(uint32_t);
        if (ib_bytes_64 > 0u && ib_bytes_64 <= std::numeric_limits<uint32_t>::max() - 16u) {
          inline_ib_upload_size = static_cast<uint32_t>(ib_bytes_64);
        }
      }

      if ((inline_vb_upload_size > 0u || inline_ib_upload_size > 0u) &&
          EnsureInline3DBuffers(inline_vb_upload_size, inline_ib_upload_size)) {
        if (inline_vb_upload_size > 0u && inline_3d_vb_ &&
            buf_cursor <= std::numeric_limits<uint32_t>::max() - (kBufTransferAlign - 1u)) {
          const uint32_t off = AlignUpU32(buf_cursor, kBufTransferAlign);
          if (off <= std::numeric_limits<uint32_t>::max() - inline_vb_upload_size) {
            planned_bufs.push_back(PlannedBufUpload{
                0u, 0u, false, false, true, false, false, inline_3d_vb_, 0u, off,
                d3d.inline_vb_bytes.data(), static_cast<uint32_t>(d3d.inline_vb_bytes.size()),
                inline_vb_upload_size, BufferArenaAlloc{},
            });
            buf_cursor = off + inline_vb_upload_size;
          }
        }
        if (inline_ib_upload_size > 0u && inline_3d_ib_ &&
            buf_cursor <= std::numeric_limits<uint32_t>::max() - (kBufTransferAlign - 1u)) {
          const uint32_t off = AlignUpU32(buf_cursor, kBufTransferAlign);
          if (off <= std::numeric_limits<uint32_t>::max() - inline_ib_upload_size) {
            planned_bufs.push_back(PlannedBufUpload{
                0u, 0u, true, false, false, true, false, inline_3d_ib_, 0u, off,
                reinterpret_cast<const uint8_t*>(d3d.inline_indices.data()), inline_ib_upload_size,
                inline_ib_upload_size, BufferArenaAlloc{},
            });
            buf_cursor = off + inline_ib_upload_size;
          }
        }
      }

      if (!planned_bufs.empty() && buf_cursor > 0u) {
        active_buf_transfer = SelectTransferBuffer(
            buf_cursor, kSteadyBufTransferMaxBytes, &buf_transfer_buf_, &buf_transfer_capacity_,
            &burst_buf_transfer_buf_, &burst_buf_transfer_capacity_);
      }
      if (active_buf_transfer) {
        void* mapped = SDL_MapGPUTransferBuffer(device_, active_buf_transfer, true);
        if (mapped) {
          auto* dst = static_cast<uint8_t*>(mapped);
          for (const PlannedBufUpload& pb : planned_bufs) {
            std::memcpy(dst + pb.offset, pb.src, pb.src_size);
            if (pb.upload_size > pb.src_size) {
              std::memset(dst + pb.offset + pb.src_size, 0, pb.upload_size - pb.src_size);
            }
          }
          SDL_UnmapGPUTransferBuffer(device_, active_buf_transfer);
          copy_buf_ready = true;
        }
      }
    }

    bool tex_committed = false;
    bool buf_committed = false;
    if (copy_tex_ready || copy_vtx_ready || copy_buf_ready) {
      SDL_GPUCopyPass* copy_pass = SDL_BeginGPUCopyPass(cmd);
      if (copy_pass) {
        if (copy_tex_ready) {
          for (const PlannedTexSlice& p : planned_tex) {
            SDL_GPUTextureTransferInfo src_info{};
            src_info.transfer_buffer = active_tex_transfer;
            src_info.offset = p.offset;
            src_info.pixels_per_row = p.pixels_per_row;
            src_info.rows_per_layer = 0u;

            SDL_GPUTextureRegion dst_region{};
            dst_region.texture = p.dst_tex;
            dst_region.mip_level = p.mip_level;
            dst_region.layer = p.layer;
            dst_region.x = 0u;
            dst_region.y = 0u;
            dst_region.z = p.z;
            dst_region.w = p.w;
            dst_region.h = p.h;
            dst_region.d = 1u;

            // Only cycle on mip 0 / slice 0 so subsequent mips/slices/faces never discard earlier ones.
            SDL_UploadToGPUTexture(copy_pass, &src_info, &dst_region, p.is_first_slice);
            if (p.is_last_slice) {
              if (p.fallback_kind == 1u) {
                white_tex_uploaded_ = true;
              } else if (p.fallback_kind == 2u) {
                white_cube_uploaded_ = true;
              } else if (p.fallback_kind == 3u) {
                white_3d_uploaded_ = true;
              } else {
                if (p.is_new_tex) {
                  auto it = texture_cache_.find(p.key);
                  if (it != texture_cache_.end() && it->second.texture &&
                      it->second.texture != p.dst_tex) {
                    RecycleTextureToPool(it->second);
                    texture_cache_bytes_ -=
                        std::min(texture_cache_bytes_, it->second.approx_bytes);
                  }
                  texture_cache_[p.key] = CachedTexture{
                      p.dst_tex, p.base_w, p.base_h, p.base_depth_or_layers, p.num_levels,
                      p.sdl_fmt, p.dim, p.phys_addr, p.mip_phys_addr, p.approx_total_bytes,
                      current_frame, static_cast<uint32_t>(SDL_GPU_TEXTUREUSAGE_SAMPLER), false,
                  };
                  texture_cache_bytes_ += p.approx_total_bytes;
                } else if (auto it = texture_cache_.find(p.key); it != texture_cache_.end()) {
                  it->second.phys_addr = p.phys_addr;
                  it->second.mip_phys_addr = p.mip_phys_addr;
                  it->second.last_used_frame = current_frame;
                }
                stats_.textures_uploaded += 1u;
              }
            }
          }
          tex_committed = true;
        }
        if (copy_vtx_ready) {
          SDL_GPUTransferBufferLocation src_loc{vertex_transfer_buf_, 0u};
          SDL_GPUBufferRegion dst_reg{vertex_buf_, 0u, vtx_bytes};
          SDL_UploadToGPUBuffer(copy_pass, &src_loc, &dst_reg, true);
          vtx_uploaded = true;
        }
        if (copy_buf_ready) {
          for (const PlannedBufUpload& pb : planned_bufs) {
            SDL_GPUTransferBufferLocation src_loc{active_buf_transfer, pb.offset};
            SDL_GPUBufferRegion dst_reg{pb.dst_buf, pb.dst_offset, pb.upload_size};
            // Never cycle slab-backed or cached buffers (cycling a slab would discard sibling
            // allocations); keep cycling enabled for per-frame inline/dummy buffers.
            const bool cycle = pb.is_dummy || pb.is_inline_vb || pb.is_inline_ib;
            SDL_UploadToGPUBuffer(copy_pass, &src_loc, &dst_reg, cycle);
            if (pb.is_dummy) {
              dummy_vb_uploaded_ = true;
            } else if (pb.is_inline_vb) {
              inline_3d_vb_uploaded = true;
              inline_3d_vb_valid_bytes = pb.upload_size;
            } else if (pb.is_inline_ib) {
              inline_3d_ib_uploaded = true;
            } else {
              auto& cache = pb.is_index ? ib_cache_ : vb_cache_;
              uint64_t& bytes = pb.is_index ? ib_cache_bytes_ : vb_cache_bytes_;
              auto it = cache.find(pb.key);
              if (pb.is_new_buf) {
                if (it != cache.end()) {
                  bytes -= std::min<uint64_t>(bytes, it->second.size);
                  ReleaseCachedBuffer(it->second, pb.is_index);
                }
                cache[pb.key] = CachedBuffer{pb.dst_buf, pb.dst_offset, pb.upload_size,
                                             pb.phys_addr, current_frame, pb.new_alloc};
                bytes += pb.upload_size;
              } else if (it != cache.end()) {
                it->second.phys_addr = pb.phys_addr;
                it->second.last_used_frame = current_frame;
              }
            }
          }
          buf_committed = true;
        }
        SDL_EndGPUCopyPass(copy_pass);
      }
    }

    if (tex_committed) {
      if (tex_overflow_start >= tex_uploads.size()) {
        tex_uploads.clear();
      } else if (tex_overflow_start > 0u) {
        tex_uploads.erase(tex_uploads.begin(),
                          tex_uploads.begin() + static_cast<ptrdiff_t>(tex_overflow_start));
      }
    } else if (planned_tex.empty()) {
      tex_uploads.clear();
    } else {
      std::unordered_set<SDL_GPUTexture*> released;
      for (const PlannedTexSlice& p : planned_tex) {
        if (p.fallback_kind == 0u && p.is_last_slice) {
          stats_.textures_failed += 1u;
        }
        if (p.is_new_tex && p.dst_tex && released.insert(p.dst_tex).second) {
          SDL_ReleaseGPUTexture(device_, p.dst_tex);
        }
      }
    }

    if (buf_committed) {
      if (buf_overflow_start >= buf_uploads.size()) {
        buf_uploads.clear();
      } else if (buf_overflow_start > 0u) {
        buf_uploads.erase(buf_uploads.begin(),
                          buf_uploads.begin() + static_cast<ptrdiff_t>(buf_overflow_start));
      }
    } else if (planned_bufs.empty()) {
      buf_uploads.clear();
    } else {
      for (const PlannedBufUpload& pb : planned_bufs) {
        if (pb.is_new_buf) {
          if (pb.new_alloc.IsValid()) {
            auto& arena = pb.is_index ? ib_arena_ : vb_arena_;
            arena.Free(pb.new_alloc);
          } else if (pb.dst_buf) {
            SDL_ReleaseGPUBuffer(device_, pb.dst_buf);
          }
        }
      }
    }
    const uint64_t upload_us = ElapsedUs(upload_t0);
    stats_.upload_us_total += upload_us;
    cur_frame_upload_us_ += upload_us;
  }

  last_vtx_uploaded_ = vtx_uploaded;
  last_inline_3d_vb_uploaded_ = inline_3d_vb_uploaded;
  last_inline_3d_ib_uploaded_ = inline_3d_ib_uploaded;
  last_inline_3d_vb_valid_bytes_ = inline_3d_vb_valid_bytes;

  if (frame.Empty() && d3d.Empty()) {
    if (defer_post_evictions && deferred_evictions_out != nullptr) {
      deferred_evictions_out->insert(deferred_evictions_out->end(), frame.evictions.begin(),
                                     frame.evictions.end());
      deferred_evictions_out->insert(deferred_evictions_out->end(), post_evictions.begin(),
                                     post_evictions.end());
      post_evictions.clear();
    } else {
      for (const EvictResourceCmd& ev : frame.evictions) {
        ExecuteEviction(ev);
      }
      for (const EvictResourceCmd& ev : post_evictions) {
        ExecuteEviction(ev);
      }
      post_evictions.clear();
      DrainPendingShaderEvictions();
    }
    const auto exec_elapsed = std::chrono::duration_cast<std::chrono::microseconds>(
                                  std::chrono::steady_clock::now() - exec_t0)
                                  .count();
    const uint64_t us = exec_elapsed > 0 ? static_cast<uint64_t>(exec_elapsed) : 0u;
    if (is_partial_chunk) {
      chunk_exec_us_accum_ += us;
      chunk_upload_us_accum_ += cur_frame_upload_us_;
      chunk_pso_pre_us_accum_ += cur_frame_pso_pre_us_;
      return;
    }
    const uint64_t total_upload_us = cur_frame_upload_us_ + chunk_upload_us_accum_;
    const uint64_t total_pso_pre_us = cur_frame_pso_pre_us_ + chunk_pso_pre_us_accum_;
    const uint64_t total_us = us + chunk_exec_us_accum_;
    chunk_drew_to_main_color_ = false;
    chunk_color_resolves_count_ = 0u;
    chunk_last_full_color_resolve_alias_ = 0u;
    chunk_exec_us_accum_ = 0u;
    chunk_upload_us_accum_ = 0u;
    chunk_pso_pre_us_accum_ = 0u;
    chunk_precompile_us_accum_ = 0u;
    chunk_shader_us_accum_ = 0u;
    chunk_pso_us_accum_ = 0u;
    chunk_ps_jobs_accum_ = 0u;
    chunk_vs_jobs_accum_ = 0u;
    chunk_psos_created_accum_ = 0u;
    if (total_upload_us > stats_.max_frame_upload_us) {
      stats_.max_frame_upload_us = total_upload_us;
    }
    if (total_pso_pre_us > stats_.max_frame_pso_pre_us) {
      stats_.max_frame_pso_pre_us = total_pso_pre_us;
    }
    if (total_us > 0u) {
      stats_.exec_cpu_us_total += total_us;
      if (total_us > stats_.exec_max_us) {
        stats_.exec_max_us = total_us;
        stats_.worst_frame_upload_us = total_upload_us;
        stats_.worst_frame_pso_pre_us = total_pso_pre_us;
        stats_.worst_frame_precompile_us = cur_frame_precompile_us_;
        stats_.worst_frame_shader_us = cur_frame_shader_us_;
        stats_.worst_frame_pso_us = cur_frame_pso_us_;
      }
      if (total_us >= kFrameSpikeThresholdUs) {
        stats_.exec_spikes_gt16ms += 1u;
      }
    }
    return;
  }

  PrecompileFrameShaders(d3d);

  // Sync UI-thread guest_shaders_ snapshot once per version change (zero per-draw mutex traffic).
  const uint64_t cur_gs_ver = guest_shaders_version_.load(std::memory_order_acquire);
  if (cur_gs_ver != exec_guest_shaders_version_) {
    std::lock_guard<std::mutex> lock(guest_shaders_mutex_);
    exec_guest_shaders_ = guest_shaders_;
    exec_guest_shaders_version_ = guest_shaders_version_.load(std::memory_order_relaxed);
  }

  {
    const auto pso_pre_t0 = std::chrono::steady_clock::now();
    PrecompileFramePipelines(frame, d3d);
    const uint64_t pso_pre_us = ElapsedUs(pso_pre_t0);
    stats_.pso_pre_us_total += pso_pre_us;
    cur_frame_pso_pre_us_ += pso_pre_us;
  }

  bool drew_to_main_color = false;
  uint32_t color_resolves_count = 0u;
  uint32_t last_full_color_resolve_alias = 0u;
  ExecuteRenderCommands(cmd, bundle, current_frame, vtx_uploaded, inline_3d_vb_uploaded,
                        inline_3d_ib_uploaded, inline_3d_vb_valid_bytes, nullptr, nullptr,
                        drew_to_main_color, color_resolves_count, last_full_color_resolve_alias,
                        nullptr, nullptr, is_partial_chunk);

  // Execute current-frame evictions strictly after all render passes close so no in-pass handle
  // is released, and even if a mid-frame descriptor split returned !cmd.
  if (defer_post_evictions && deferred_evictions_out != nullptr) {
    deferred_evictions_out->insert(deferred_evictions_out->end(), frame.evictions.begin(),
                                   frame.evictions.end());
    deferred_evictions_out->insert(deferred_evictions_out->end(), post_evictions.begin(),
                                   post_evictions.end());
    post_evictions.clear();
  } else {
    for (const EvictResourceCmd& ev : frame.evictions) {
      ExecuteEviction(ev);
    }
    for (const EvictResourceCmd& ev : post_evictions) {
      ExecuteEviction(ev);
    }
    post_evictions.clear();
    DrainPendingShaderEvictions();
  }

  const auto exec_elapsed = std::chrono::duration_cast<std::chrono::microseconds>(
                                std::chrono::steady_clock::now() - exec_t0)
                                .count();
  const uint64_t this_us = exec_elapsed > 0 ? static_cast<uint64_t>(exec_elapsed) : 0u;
  if (is_partial_chunk) {
    chunk_drew_to_main_color_ = chunk_drew_to_main_color_ || drew_to_main_color;
    chunk_color_resolves_count_ += color_resolves_count;
    if (last_full_color_resolve_alias != 0u) {
      chunk_last_full_color_resolve_alias_ = last_full_color_resolve_alias;
    }
    chunk_exec_us_accum_ += this_us;
    chunk_upload_us_accum_ += cur_frame_upload_us_;
    chunk_pso_pre_us_accum_ += cur_frame_pso_pre_us_;
    chunk_precompile_us_accum_ += cur_frame_precompile_us_;
    chunk_shader_us_accum_ += cur_frame_shader_us_;
    chunk_pso_us_accum_ += cur_frame_pso_us_;
    chunk_ps_jobs_accum_ += cur_frame_ps_jobs_;
    chunk_vs_jobs_accum_ += cur_frame_vs_jobs_;
    chunk_psos_created_accum_ += cur_frame_psos_created_;
    return;
  }

  drew_to_main_color = drew_to_main_color || chunk_drew_to_main_color_;
  color_resolves_count += chunk_color_resolves_count_;
  if (last_full_color_resolve_alias == 0u) {
    last_full_color_resolve_alias = chunk_last_full_color_resolve_alias_;
  }
  const uint64_t total_us = this_us + chunk_exec_us_accum_;
  const uint64_t total_upload_us = cur_frame_upload_us_ + chunk_upload_us_accum_;
  const uint64_t total_pso_pre_us = cur_frame_pso_pre_us_ + chunk_pso_pre_us_accum_;
  const uint64_t total_precompile_us = cur_frame_precompile_us_ + chunk_precompile_us_accum_;
  const uint64_t total_shader_us = cur_frame_shader_us_ + chunk_shader_us_accum_;
  const uint64_t total_pso_us = cur_frame_pso_us_ + chunk_pso_us_accum_;
  const uint32_t total_ps_jobs = cur_frame_ps_jobs_ + chunk_ps_jobs_accum_;
  const uint32_t total_vs_jobs = cur_frame_vs_jobs_ + chunk_vs_jobs_accum_;
  const uint32_t total_psos_created = cur_frame_psos_created_ + chunk_psos_created_accum_;
  chunk_drew_to_main_color_ = false;
  chunk_color_resolves_count_ = 0u;
  chunk_last_full_color_resolve_alias_ = 0u;
  chunk_exec_us_accum_ = 0u;
  chunk_upload_us_accum_ = 0u;
  chunk_pso_pre_us_accum_ = 0u;
  chunk_precompile_us_accum_ = 0u;
  chunk_shader_us_accum_ = 0u;
  chunk_pso_us_accum_ = 0u;
  chunk_ps_jobs_accum_ = 0u;
  chunk_vs_jobs_accum_ = 0u;
  chunk_psos_created_accum_ = 0u;

  // Safe even when post-evictions are deferred: EnforceCacheCaps/SelectLruEvictions never evict
  // entries with last_used_frame >= current_frame, so every resource used by tick N (and its
  // predicted replays) stays resident while keeping caches strictly bounded under sustained >60 FPS.
  EnforceCacheCaps(current_frame);
  MaybeSchedulePeriodicPipelineManifestFlush();

  if (frame.front_buffer_addr != 0u && rt_aliases_.contains(frame.front_buffer_addr)) {
    present_alias_addr_ = frame.front_buffer_addr;
  } else if (last_full_color_resolve_alias != 0u &&
             rt_aliases_.contains(last_full_color_resolve_alias)) {
    present_alias_addr_ = last_full_color_resolve_alias;
  } else if (drew_to_main_color && color_resolves_count == 0u && frame.front_buffer_addr == 0u) {
    present_alias_addr_ = 0u;
  }
  stats_.frames_executed = current_frame;
  if (total_upload_us > stats_.max_frame_upload_us) {
    stats_.max_frame_upload_us = total_upload_us;
  }
  if (total_pso_pre_us > stats_.max_frame_pso_pre_us) {
    stats_.max_frame_pso_pre_us = total_pso_pre_us;
  }
  if (total_us > 0u) {
    stats_.exec_cpu_us_total += total_us;
    if (total_us > stats_.exec_max_us) {
      stats_.exec_max_us = total_us;
      stats_.worst_frame_upload_us = total_upload_us;
      stats_.worst_frame_pso_pre_us = total_pso_pre_us;
      stats_.worst_frame_precompile_us = total_precompile_us;
      stats_.worst_frame_shader_us = total_shader_us;
      stats_.worst_frame_pso_us = total_pso_us;
    }
    if (total_us >= kFrameSpikeThresholdUs) {
      stats_.exec_spikes_gt16ms += 1u;
    }
    if (ShouldLogSlowFrame(total_us, logged_slow_frames_)) {
      logged_slow_frames_ += 1u;
      const NativeShaderCacheStats sc_now = shader_cache_.GetStats();
      REXLOG_INFO(
          "[doa4][NATIVE] slow frame {}: exec_ms={:.2f} upload_ms={:.2f} "
          "pre_ms={:.2f}(ps_jobs={} vs_jobs={}) pso_pre_ms={:.2f} sh_ms={:.2f} pso_ms={:.2f}(+{}) "
          "cache_delta_ms=tr:{:.1f}/cmp:{:.1f}/disk:{:.1f} hit:+{} miss:+{}",
          current_frame, static_cast<double>(total_us) * 1e-3,
          static_cast<double>(total_upload_us) * 1e-3,
          static_cast<double>(total_precompile_us) * 1e-3, total_ps_jobs,
          total_vs_jobs, static_cast<double>(total_pso_pre_us) * 1e-3,
          static_cast<double>(total_shader_us) * 1e-3,
          static_cast<double>(total_pso_us) * 1e-3, total_psos_created,
          static_cast<double>(sc_now.translate_us - frame_sc_start.translate_us) * 1e-3,
          static_cast<double>(sc_now.compile_us - frame_sc_start.compile_us) * 1e-3,
          static_cast<double>(sc_now.disk_read_us - frame_sc_start.disk_read_us) * 1e-3,
          sc_now.cache_hits - frame_sc_start.cache_hits,
          sc_now.cache_misses - frame_sc_start.cache_misses);
    }
  }
  stats_.exec_frames_timed += 1u;
}

void Doa4NativeBackend::ExecutePredictedFrame(SDL_GPUCommandBuffer*& cmd,
                                              const NativeFrameBundle& bundle,
                                              const NativePredConstPatch& patch,
                                              const NativeStatefulRtScan& rt_scan,
                                              bool* out_allocated_scratch) {
  if (out_allocated_scratch != nullptr) {
    *out_allocated_scratch = false;
  }
  pred_present_override_ = {};
  if (!device_ || !cmd || !main_color_) {
    return;
  }
  if (bundle.cmds.Empty() && bundle.d3d.Empty()) {
    return;
  }
  const auto pred_t0 = std::chrono::steady_clock::now();
  bool drew_to_main_color = false;
  uint32_t color_resolves_count = 0u;
  uint32_t last_full_color_resolve_alias = 0u;
  unlocked_detail::SmallAddrSet<16u> resolved_protected_color;

  ExecuteRenderCommands(cmd, bundle, stats_.frames_executed, last_vtx_uploaded_,
                        last_inline_3d_vb_uploaded_, last_inline_3d_ib_uploaded_,
                        last_inline_3d_vb_valid_bytes_, &patch, &rt_scan, drew_to_main_color,
                        color_resolves_count, last_full_color_resolve_alias,
                        &resolved_protected_color, out_allocated_scratch);

  const NativeFrameCommands& frame = bundle.cmds;
  uint32_t chosen_alias = 0u;
  if (frame.front_buffer_addr != 0u &&
      (resolved_protected_color.Contains(frame.front_buffer_addr) ||
       rt_aliases_.contains(frame.front_buffer_addr))) {
    chosen_alias = frame.front_buffer_addr;
  } else if (last_full_color_resolve_alias != 0u &&
             (resolved_protected_color.Contains(last_full_color_resolve_alias) ||
              rt_aliases_.contains(last_full_color_resolve_alias))) {
    chosen_alias = last_full_color_resolve_alias;
  }
  if (chosen_alias != 0u && resolved_protected_color.Contains(chosen_alias)) {
    if (auto it = pred_rt_overrides_.find(chosen_alias);
        it != pred_rt_overrides_.end() && it->second.texture && it->second.width > 0u &&
        it->second.height > 0u) {
      pred_present_override_ = PresentSource{
          it->second.texture,
          it->second.width,
          it->second.height,
          it->second.format,
      };
    }
  }

  stats_.pred_frames_executed += 1u;
  stats_.pred_cpu_us_total += ElapsedUs(pred_t0);
}

void Doa4NativeBackend::ExecuteRenderCommands(
    SDL_GPUCommandBuffer*& cmd,
    const NativeFrameBundle& bundle,
    uint64_t current_frame,
    bool vtx_uploaded,
    bool inline_3d_vb_uploaded,
    bool inline_3d_ib_uploaded,
    uint32_t inline_3d_vb_valid_bytes,
    const NativePredConstPatch* pred_patch,
    const NativeStatefulRtScan* rt_scan,
    bool& out_drew_to_main_color,
    uint32_t& out_color_resolves_count,
    uint32_t& out_last_full_color_resolve_alias,
    unlocked_detail::SmallAddrSet<16u>* out_resolved_protected_color,
    bool* out_allocated_scratch,
    bool is_partial_chunk) {
  const NativeFrameCommands& frame = bundle.cmds;
  const Native3DFrameData& d3d = bundle.d3d;
  const bool is_predicted = (pred_patch != nullptr);
  const int32_t aniso_override = aniso_override_.load(std::memory_order_relaxed);
  unlocked_detail::SmallAddrSet<16u> local_resolved_protected_color;
  auto& resolved_protected_color =
      out_resolved_protected_color ? *out_resolved_protected_color : local_resolved_protected_color;
  unlocked_detail::SmallAddrSet<8u> resolved_protected_depth;
  unlocked_detail::SmallAddrSet<16u> initialized_protected_offscreen;

  // Exact dead-pass pre-scan for depth resolves: record every depth_alias address actually
  // sampled by a 3D draw in this frame so unused full-res D24S8->R32F depth resolves (e.g., when
  // doa4_native_dof == false or during menus) are skipped cleanly with zero visual impact.
  std::array<uint32_t, 8u> frame_read_depth_aliases{};
  uint32_t frame_read_depth_alias_count = 0u;
  auto mark_depth_alias_read = [&](uint32_t addr) noexcept {
    if (addr == 0u) {
      return;
    }
    for (uint32_t i = 0u; i < frame_read_depth_alias_count; ++i) {
      if (frame_read_depth_aliases[i] == addr) {
        return;
      }
    }
    if (frame_read_depth_alias_count < frame_read_depth_aliases.size()) {
      frame_read_depth_aliases[frame_read_depth_alias_count++] = addr;
    }
  };
  for (const Draw3DCmd& d : d3d.draws_3d) {
    if (d.raster_key.cull_mode == 3u) {
      continue;
    }
    for (uint32_t s = 0u; s < 16u; ++s) {
      if (d.ps_textures[s].is_depth_alias && d.ps_textures[s].rt_alias != 0u) {
        mark_depth_alias_read(d.ps_textures[s].rt_alias);
      }
    }
    for (uint32_t s = 0u; s < 4u; ++s) {
      if (d.vs_textures[s].is_depth_alias && d.vs_textures[s].rt_alias != 0u) {
        mark_depth_alias_read(d.vs_textures[s].rt_alias);
      }
    }
  }
  auto is_depth_alias_read_in_frame = [&](uint32_t addr) noexcept -> bool {
    if (is_partial_chunk) {
      return true;  // Partial chunk cannot know whether a later chunk in the same frame reads it.
    }
    if (frame_read_depth_alias_count >= frame_read_depth_aliases.size()) {
      return true;  // Overflowed small set: fail-safe to keeping the depth resolve.
    }
    for (uint32_t i = 0u; i < frame_read_depth_alias_count; ++i) {
      if (frame_read_depth_aliases[i] == addr) {
        return true;
      }
    }
    return false;
  };

  SDL_GPUTexture* active_rt = main_color_;
  uint32_t active_rt_key = 0u;
  bool active_rt_is_pred_offscreen = false;
  bool active_has_color = true;
  uint32_t active_w = render_w_;
  uint32_t active_h = render_h_;
  uint32_t active_guest_w = 1280u;
  uint32_t active_guest_h = 720u;
  int32_t active_fmt = static_cast<int32_t>(kMainColorFormat);

  SDL_GPUTexture* active_depth_tex = main_depth_;
  uint32_t active_depth_key = 0u;
  bool active_depth_enabled = (main_depth_ != nullptr);
  uint32_t active_depth_w = render_w_;
  uint32_t active_depth_h = render_h_;
  uint32_t active_depth_guest_w = 1280u;
  uint32_t active_depth_guest_h = 720u;

  SDL_GPURenderPass* pass = nullptr;
  bool pass_has_color = false;
  SDL_GPUTexture* pass_color_tex = nullptr;
  bool pass_has_depth = false;
  SDL_GPUTexture* pass_depth_tex = nullptr;

  struct PassBindState {
    SDL_GPUGraphicsPipeline* pipeline = nullptr;
    bool has_vp = false;
    SDL_GPUViewport vp{};
    bool has_scissor = false;
    SDL_Rect scissor{};
    bool has_stencil_ref = false;
    uint8_t stencil_ref = 0u;
    bool has_blend_factor = false;
    float blend_factor[4]{};
    SDL_GPUBuffer* ib = nullptr;
    uint32_t ib_off = 0u;
    bool has_vs_c0 = false;
    uint64_t vs_c0_shader_id = 0u;
    uint32_t vs_c0_src_offset = 0u;
    uint32_t vs_c0_src_count = 0u;
    uint32_t vs_c0_bytes = 0u;
    std::array<float, kVsConstMaxFloats> vs_c0_data{};
    bool has_ps_c0 = false;
    uint64_t ps_c0_shader_id = 0u;
    uint32_t ps_c0_src_offset = 0u;
    uint32_t ps_c0_src_count = 0u;
    uint32_t ps_c0_bytes = 0u;
    std::array<float, kPsConstMaxFloats> ps_c0_data{};
    bool has_vs_meta = false;
    Native3DVsMetaUniforms last_vs_meta{};
    bool has_ps_meta = false;
    Native3DPsMetaUniforms last_ps_meta{};
    bool has_vs_samplers = false;
    uint32_t vs_samplers_count = 0u;
    std::array<SDL_GPUTextureSamplerBinding, kMaxVsSamplersPer3DDraw> vs_samplers{};
    bool has_vs_storage_bufs = false;
    uint32_t vs_storage_bufs_count = 0u;
    std::array<SDL_GPUBuffer*, kMaxVsStorageBufsPer3DDraw> vs_storage_bufs{};
    bool has_ps_samplers = false;
    uint32_t ps_samplers_count = 0u;
    std::array<SDL_GPUTextureSamplerBinding, kMaxPsSamplersPer3DDraw> ps_samplers{};

    void ResetPass() noexcept {
      pipeline = nullptr;
      has_vp = false;
      has_scissor = false;
      has_stencil_ref = false;
      has_blend_factor = false;
      ib = nullptr;
      ib_off = 0u;
      has_vs_c0 = false;
      has_ps_c0 = false;
      has_vs_meta = false;
      has_ps_meta = false;
      has_vs_samplers = false;
      vs_samplers_count = 0u;
      has_vs_storage_bufs = false;
      vs_storage_bufs_count = 0u;
      has_ps_samplers = false;
      ps_samplers_count = 0u;
    }
  };
  PassBindState pass_state{};

  auto bind_pipeline = [&](SDL_GPUGraphicsPipeline* p) {
    if (pass_state.pipeline != p) {
      SDL_BindGPUGraphicsPipeline(pass, p);
      pass_state.pipeline = p;
    }
  };

  auto set_viewport = [&](const SDL_GPUViewport& vp) {
    if (!pass_state.has_vp ||
        std::bit_cast<uint32_t>(pass_state.vp.x) != std::bit_cast<uint32_t>(vp.x) ||
        std::bit_cast<uint32_t>(pass_state.vp.y) != std::bit_cast<uint32_t>(vp.y) ||
        std::bit_cast<uint32_t>(pass_state.vp.w) != std::bit_cast<uint32_t>(vp.w) ||
        std::bit_cast<uint32_t>(pass_state.vp.h) != std::bit_cast<uint32_t>(vp.h) ||
        std::bit_cast<uint32_t>(pass_state.vp.min_depth) !=
            std::bit_cast<uint32_t>(vp.min_depth) ||
        std::bit_cast<uint32_t>(pass_state.vp.max_depth) !=
            std::bit_cast<uint32_t>(vp.max_depth)) {
      SDL_SetGPUViewport(pass, &vp);
      pass_state.vp = vp;
      pass_state.has_vp = true;
    }
  };

  auto set_scissor = [&](const SDL_Rect& sc) {
    if (!pass_state.has_scissor || pass_state.scissor.x != sc.x ||
        pass_state.scissor.y != sc.y || pass_state.scissor.w != sc.w ||
        pass_state.scissor.h != sc.h) {
      SDL_SetGPUScissor(pass, &sc);
      pass_state.scissor = sc;
      pass_state.has_scissor = true;
    }
  };

  auto set_stencil_ref = [&](uint8_t ref) {
    if (!pass_state.has_stencil_ref || pass_state.stencil_ref != ref) {
      SDL_SetGPUStencilReference(pass, ref);
      pass_state.stencil_ref = ref;
      pass_state.has_stencil_ref = true;
    }
  };

  auto apply_blend_constants = [&](const NativeBlendKey& blend_key, const float blend_factor[4]) {
    ApplyBlendConstantsFiltered(pass, blend_key, blend_factor, pass_state.has_blend_factor,
                                pass_state.blend_factor);
  };

  auto bind_index_buffer = [&](SDL_GPUBuffer* buf, uint32_t off) {
    if (pass_state.ib != buf || pass_state.ib_off != off) {
      const SDL_GPUBufferBinding ib_binding{buf, off};
      SDL_BindGPUIndexBuffer(pass, &ib_binding, SDL_GPU_INDEXELEMENTSIZE_32BIT);
      pass_state.ib = buf;
      pass_state.ib_off = off;
    }
  };

  auto end_pass = [&]() {
    if (pass) {
      SDL_EndGPURenderPass(pass);
      pass = nullptr;
      pass_has_color = false;
      pass_color_tex = nullptr;
      pass_has_depth = false;
      pass_depth_tex = nullptr;
    }
    pass_state.ResetPass();
  };

  // Work around upstream SDL_gpu_d3d12.c:5041 off-by-count descriptor overflow check
  // (SAMPLER_GPU_DESCRIPTOR_COUNT=2048, VIEW_GPU_DESCRIPTOR_COUNT=65536). Splitting the
  // non-swapchain command buffer well below those limits prevents INVALID_DESCRIPTOR_HANDLE
  // crashes and heap corruption in heavy 3D frames without modifying the read-only SDK.
  static constexpr uint32_t kMaxSamplersPerCmd = 1536u;
  static constexpr uint32_t kMaxViewsPerCmd = 49152u;
  uint32_t cmd_samplers_used = 0u;
  uint32_t cmd_views_used = 0u;
  auto ensure_cmd_descriptors = [&](uint32_t add_samplers, uint32_t add_views) -> bool {
    if (!cmd) {
      return false;
    }
    // Vulkan grows descriptor pools dynamically per layout; only D3D12 has fixed per-CB limits.
    if (!is_d3d12_) {
      return true;
    }
    if (cmd_samplers_used + add_samplers <= kMaxSamplersPerCmd &&
        cmd_views_used + add_views <= kMaxViewsPerCmd) {
      cmd_samplers_used += add_samplers;
      cmd_views_used += add_views;
      return true;
    }
    end_pass();
    if (!SDL_SubmitGPUCommandBuffer(cmd)) {
      cmd = nullptr;
      return false;
    }
    cmd = SDL_AcquireGPUCommandBuffer(device_);
    if (!cmd) {
      return false;
    }
    cmd_samplers_used = add_samplers;
    cmd_views_used = add_views;
    return true;
  };

  auto active_depth_matches_color = [&]() -> bool {
    if (!active_depth_enabled || !active_depth_tex) {
      return false;
    }
    if (!active_has_color || !active_rt) {
      return true;
    }
    return active_depth_w == active_w && active_depth_h == active_h;
  };

  auto seed_partial_scratch_alias =
      [&](const std::unordered_map<uint32_t, CachedTexture>& real_cache, uint32_t addr,
          SDL_GPUTexture* dst_tex, uint32_t dst_w, uint32_t dst_h, int32_t dst_fmt,
          bool& io_is_new) -> bool {
    auto real_it = real_cache.find(addr);
    if (real_it == real_cache.end() || !real_it->second.texture || real_it->second.width == 0u ||
        real_it->second.height == 0u) {
      return true;
    }
    SDL_GPUBlitInfo seed_blit{};
    seed_blit.source.texture = real_it->second.texture;
    seed_blit.source.x = 0u;
    seed_blit.source.y = 0u;
    seed_blit.source.w = real_it->second.width;
    seed_blit.source.h = real_it->second.height;
    seed_blit.destination.texture = dst_tex;
    seed_blit.destination.x = 0u;
    seed_blit.destination.y = 0u;
    seed_blit.destination.w = dst_w;
    seed_blit.destination.h = dst_h;
    seed_blit.clear_color = SDL_FColor{0.0f, 0.0f, 0.0f, 0.0f};
    seed_blit.load_op = SDL_GPU_LOADOP_DONT_CARE;
    seed_blit.flip_mode = SDL_FLIP_NONE;
    const bool seed_nearest =
        (real_it->second.format == static_cast<int32_t>(SDL_GPU_TEXTUREFORMAT_R32_FLOAT)) ||
        (dst_fmt == static_cast<int32_t>(SDL_GPU_TEXTUREFORMAT_R32_FLOAT)) ||
        (real_it->second.width == dst_w && real_it->second.height == dst_h);
    seed_blit.filter = seed_nearest ? SDL_GPU_FILTER_NEAREST : SDL_GPU_FILTER_LINEAR;
    seed_blit.cycle = ShouldCycleResolveAlias(shader_format_, true, io_is_new);
    if (!ensure_cmd_descriptors(1u, 1u)) {
      return false;
    }
    SDL_BlitGPUTexture(cmd, &seed_blit);
    io_is_new = false;
    return true;
  };

  auto ensure_protected_offscreen_seeded = [&](bool will_clear_full_color) -> bool {
    if (!active_rt_is_pred_offscreen || active_rt_key == 0u || !active_rt) {
      return true;
    }
    if (will_clear_full_color) {
      initialized_protected_offscreen.Insert(active_rt_key);
      return true;
    }
    if (initialized_protected_offscreen.Contains(active_rt_key)) {
      return true;
    }
    CachedTexture* pred_entry = nullptr;
    bool seed_is_new = false;
    if (auto it = pred_offscreen_overrides_.find(active_rt_key);
        it != pred_offscreen_overrides_.end() && it->second.texture == active_rt) {
      pred_entry = &it->second;
      seed_is_new = pred_entry->needs_init_clear;
    }
    if (auto real_it = offscreen_rts_.find(active_rt_key);
        real_it != offscreen_rts_.end() && real_it->second.texture && real_it->second.width > 0u &&
        real_it->second.height > 0u) {
      if (!seed_partial_scratch_alias(offscreen_rts_, active_rt_key, active_rt, active_w, active_h,
                                      active_fmt, seed_is_new)) {
        return false;
      }
      if (pred_entry) {
        pred_entry->needs_init_clear = false;
      }
    }
    initialized_protected_offscreen.Insert(active_rt_key);
    return true;
  };

  auto begin_pass = [&](bool want_color, bool want_depth, bool clr_color, const float clr_rgba[4],
                        bool clr_depth, float clr_z, bool clr_stencil, uint32_t clr_s) -> bool {
    if (!want_color && !want_depth) {
      return false;
    }
    if (want_color && active_rt_is_pred_offscreen) {
      if (!ensure_protected_offscreen_seeded(clr_color)) {
        return false;
      }
    }
    CachedTexture* color_entry = nullptr;
    bool color_needs_init_clear = false;
    if (want_color && active_rt_key != 0u) {
      auto& off_cache = active_rt_is_pred_offscreen ? pred_offscreen_overrides_ : offscreen_rts_;
      if (auto it = off_cache.find(active_rt_key);
          it != off_cache.end() && it->second.texture == active_rt) {
        color_entry = &it->second;
        color_needs_init_clear = color_entry->needs_init_clear;
      }
    }
    CachedTexture* depth_entry = nullptr;
    bool depth_needs_init_clear = false;
    if (want_depth && active_depth_key != 0u) {
      if (auto it = offscreen_depths_.find(active_depth_key);
          it != offscreen_depths_.end() && it->second.texture == active_depth_tex) {
        depth_entry = &it->second;
        depth_needs_init_clear = depth_entry->needs_init_clear;
      }
    }
    const PooledRtInitLoadOps init_ops = ResolvePooledRtInitLoadOps(
        want_color, clr_color, color_needs_init_clear, want_depth, clr_depth, clr_stencil,
        depth_needs_init_clear);

    SDL_GPUColorTargetInfo ct{};
    if (want_color) {
      ct.texture = active_rt;
      ct.load_op = init_ops.clear_color ? SDL_GPU_LOADOP_CLEAR : SDL_GPU_LOADOP_LOAD;
      ct.store_op = SDL_GPU_STOREOP_STORE;
      if (clr_color) {
        ct.clear_color = SDL_FColor{clr_rgba[0], clr_rgba[1], clr_rgba[2], clr_rgba[3]};
      } else if (init_ops.clear_color) {
        ct.clear_color = SDL_FColor{0.0f, 0.0f, 0.0f, 0.0f};
      }
    }
    SDL_GPUDepthStencilTargetInfo dt{};
    if (want_depth) {
      dt.texture = active_depth_tex;
      dt.load_op = init_ops.clear_depth ? SDL_GPU_LOADOP_CLEAR : SDL_GPU_LOADOP_LOAD;
      dt.store_op = SDL_GPU_STOREOP_STORE;
      dt.clear_depth = clr_depth ? std::clamp(clr_z, 0.0f, 1.0f) : 1.0f;
      dt.stencil_load_op = init_ops.clear_stencil ? SDL_GPU_LOADOP_CLEAR : SDL_GPU_LOADOP_LOAD;
      dt.stencil_store_op = SDL_GPU_STOREOP_STORE;
      dt.clear_stencil = clr_stencil ? static_cast<Uint8>(clr_s & 0xFFu) : 0u;
      dt.cycle = false;
    }
    pass = SDL_BeginGPURenderPass(cmd, want_color ? &ct : nullptr, want_color ? 1u : 0u,
                                  want_depth ? &dt : nullptr);
    if (!pass) {
      return false;
    }
    if (color_entry && init_ops.clear_color) {
      color_entry->needs_init_clear = false;
    }
    if (depth_entry && init_ops.clear_depth && init_ops.clear_stencil) {
      depth_entry->needs_init_clear = false;
    }
    pass_has_color = want_color;
    pass_color_tex = want_color ? active_rt : nullptr;
    pass_has_depth = want_depth;
    pass_depth_tex = want_depth ? active_depth_tex : nullptr;
    pass_state.ResetPass();
    return true;
  };

  auto ensure_load_pass = [&](bool want_color, bool want_depth) -> bool {
    if (!want_color && !want_depth) {
      return false;
    }
    SDL_GPUTexture* expected_color = want_color ? active_rt : nullptr;
    SDL_GPUTexture* expected_depth = want_depth ? active_depth_tex : nullptr;
    if (pass && pass_has_color == want_color && pass_color_tex == expected_color &&
        pass_has_depth == want_depth && pass_depth_tex == expected_depth) {
      return true;
    }
    end_pass();
    static constexpr float kZeroRgba[4] = {};
    return begin_pass(want_color, want_depth, false, kZeroRgba, false, 1.0f, false, 0u);
  };

  auto execute_full_clear = [&](uint32_t flags, const float rgba[4], float clear_z,
                                uint32_t clear_s) {
    const bool has_color = active_has_color && (active_rt != nullptr);
    const bool has_depth = active_depth_matches_color();
    const bool do_color = has_color && ((flags & kClearColorMask) != 0u);
    const bool do_depth = has_depth && ((flags & kClearDepthBit) != 0u);
    const bool do_stencil = has_depth && ((flags & kClearStencilBit) != 0u);
    if (!do_color && !do_depth && !do_stencil) {
      return;
    }
    end_pass();
    const bool want_color = has_color && (do_color || (!do_depth && !do_stencil));
    const bool want_depth = do_depth || do_stencil || (has_depth && do_color);
    begin_pass(want_color, want_depth, do_color, rgba, do_depth, clear_z, do_stencil, clear_s);
  };

  uint32_t last_full_color_resolve_alias = 0u;
  uint32_t color_resolves_count = 0u;
  bool drew_to_main_color = false;

  for (const NativeCmdEntry& entry : frame.order) {
    if (!cmd) {
      break;
    }
    switch (entry.type) {
      case NativeCmdType::kClear: {
        if (entry.index >= frame.clears.size()) {
          break;
        }
        const ClearCmd& clr = frame.clears[entry.index];
        if (!clr.has_rect) {
          execute_full_clear(clr.flags, clr.color, clr.depth, clr.stencil);
          break;
        }

        const bool has_color = active_has_color && (active_rt != nullptr);
        const bool has_depth = active_depth_matches_color();
        const bool do_color = has_color && ((clr.flags & kClearColorMask) != 0u);
        const bool do_depth = has_depth && ((clr.flags & kClearDepthBit) != 0u);
        const bool do_stencil = has_depth && ((clr.flags & kClearStencilBit) != 0u);
        if (!do_color && !do_depth && !do_stencil) {
          break;
        }

        const uint32_t target_w = has_color ? active_w : active_depth_w;
        const uint32_t target_h = has_color ? active_h : active_depth_h;
        const uint32_t guest_w = has_color ? active_guest_w : active_depth_guest_w;
        const uint32_t guest_h = has_color ? active_guest_h : active_depth_guest_h;
        const ScaledRect sc =
            ScaleAndClampRect(clr.rect, guest_w, guest_h, target_w, target_h);
        if (sc.w <= 0 || sc.h <= 0) {
          break;
        }

        const bool want_color = has_color && do_color;
        const bool want_depth = do_depth || do_stencil || (has_depth && want_color && pass_has_depth);
        if (!ensure_load_pass(want_color, want_depth)) {
          break;
        }

        HelperPipelineKey pkey{};
        pkey.kind = 0u;
        pkey.has_color = want_color;
        pkey.color_fmt = want_color ? active_fmt : 0;
        pkey.has_depth = want_depth;
        pkey.color_write_mask = do_color ? 0x0Fu : 0u;
        pkey.clear_depth = do_depth;
        pkey.clear_stencil = do_stencil;
        SDL_GPUGraphicsPipeline* pipe = GetOrCreateHelperPipeline(pkey);
        if (!pipe) {
          break;
        }

        bind_pipeline(pipe);
        const SDL_GPUViewport vp{0.0f, 0.0f, static_cast<float>(target_w),
                                 static_cast<float>(target_h), 0.0f, 1.0f};
        set_viewport(vp);
        const SDL_Rect scissor{sc.x, sc.y, sc.w, sc.h};
        set_scissor(scissor);
        if (do_stencil) {
          set_stencil_ref(static_cast<Uint8>(clr.stencil & 0xFFu));
        }

        ClearRectVsUniforms vs_u{};
        vs_u.rect_ndc[0] = -1.0f;
        vs_u.rect_ndc[1] = 1.0f;
        vs_u.rect_ndc[2] = 1.0f;
        vs_u.rect_ndc[3] = -1.0f;
        vs_u.depth_val[0] = std::clamp(clr.depth, 0.0f, 1.0f);
        SDL_PushGPUVertexUniformData(cmd, 0u, &vs_u, static_cast<Uint32>(sizeof(vs_u)));
        pass_state.has_vs_c0 = false;
        if (want_color) {
          ClearRectPsUniforms ps_u{};
          std::memcpy(ps_u.clear_color, clr.color, sizeof(ps_u.clear_color));
          SDL_PushGPUFragmentUniformData(cmd, 0u, &ps_u, static_cast<Uint32>(sizeof(ps_u)));
          pass_state.has_ps_c0 = false;
        }
        SDL_DrawGPUPrimitives(pass, 6u, 1u, 0u, 0u);
        break;
      }

      case NativeCmdType::kSetRt: {
        if (entry.index >= frame.set_rts.size()) {
          break;
        }
        const SetRenderTargetCmd& rt = frame.set_rts[entry.index];
        end_pass();
        if (!rt.has_color_target) {
          active_has_color = false;
          active_rt = nullptr;
          active_rt_key = 0u;
          active_rt_is_pred_offscreen = false;
          active_w = 0u;
          active_h = 0u;
          active_guest_w = std::clamp(rt.width, 1u, kMaxOffscreenRtDim);
          active_guest_h = std::clamp(rt.height, 1u, kMaxOffscreenRtDim);
        } else if (rt.is_main_rt) {
          active_has_color = true;
          active_rt = main_color_;
          active_rt_key = 0u;
          active_rt_is_pred_offscreen = false;
          active_w = render_w_;
          active_h = render_h_;
          active_guest_w = (rt.width > 0u) ? rt.width : 1280u;
          active_guest_h = (rt.height > 0u) ? rt.height : 720u;
          active_fmt = static_cast<int32_t>(kMainColorFormat);
        } else {
          const SDL_GPUTextureFormat sdl_fmt = ToSdlColorTargetFormat(device_, rt.format);
          uint32_t target_rt_w = 0u;
          uint32_t target_rt_h = 0u;
          ComputeScaledAliasDims(rt.width, rt.height, render_w_, render_h_, target_rt_w,
                                 target_rt_h, rt.offscreen_scale_pct);
          const bool protect_offscreen =
              is_predicted && rt_scan && rt_scan->IsOffscreenRtProtected(rt.rt_guest_addr);
          auto& target_offscreen_cache =
              protect_offscreen ? pred_offscreen_overrides_ : offscreen_rts_;
          uint32_t new_w = 0u;
          uint32_t new_h = 0u;
          bool off_new = false;
          SDL_GPUTexture* off = GetOrCreateRenderTarget(
              target_offscreen_cache, rt.rt_guest_addr, target_rt_w, target_rt_h,
              static_cast<int32_t>(sdl_fmt),
              SDL_GPU_TEXTUREUSAGE_COLOR_TARGET | SDL_GPU_TEXTUREUSAGE_SAMPLER, &new_w, &new_h,
              &off_new);
          if (protect_offscreen && off_new && out_allocated_scratch != nullptr) {
            *out_allocated_scratch = true;
          }
          if (off) {
            active_has_color = true;
            active_rt = off;
            active_rt_key = rt.rt_guest_addr;
            active_rt_is_pred_offscreen = protect_offscreen;
            active_w = new_w;
            active_h = new_h;
            active_guest_w = std::clamp(rt.width, 1u, kMaxOffscreenRtDim);
            active_guest_h = std::clamp(rt.height, 1u, kMaxOffscreenRtDim);
            active_fmt = static_cast<int32_t>(sdl_fmt);
          } else {
            active_has_color = false;
            active_rt = nullptr;
            active_rt_key = 0u;
            active_rt_is_pred_offscreen = false;
            active_w = 0u;
            active_h = 0u;
          }
        }
        break;
      }

      case NativeCmdType::kSetDs: {
        if (entry.index >= frame.set_ds.size()) {
          break;
        }
        const SetDepthStencilCmd& ds = frame.set_ds[entry.index];
        end_pass();
        if (!ds.enabled) {
          active_depth_enabled = false;
          active_depth_tex = nullptr;
          active_depth_key = 0u;
          active_depth_w = 0u;
          active_depth_h = 0u;
        } else if (ds.is_main_ds) {
          active_depth_enabled = (main_depth_ != nullptr);
          active_depth_tex = main_depth_;
          active_depth_key = 0u;
          active_depth_w = render_w_;
          active_depth_h = render_h_;
          active_depth_guest_w = (ds.width > 0u) ? ds.width : 1280u;
          active_depth_guest_h = (ds.height > 0u) ? ds.height : 720u;
        } else {
          uint32_t target_ds_w = 0u;
          uint32_t target_ds_h = 0u;
          ComputeScaledAliasDims(ds.width, ds.height, render_w_, render_h_, target_ds_w,
                                 target_ds_h, ds.offscreen_scale_pct);
          uint32_t new_w = 0u;
          uint32_t new_h = 0u;
          SDL_GPUTexture* off_ds = GetOrCreateRenderTarget(
              offscreen_depths_, ds.ds_guest_addr, target_ds_w, target_ds_h,
              main_depth_format_,
              SDL_GPU_TEXTUREUSAGE_DEPTH_STENCIL_TARGET | SDL_GPU_TEXTUREUSAGE_SAMPLER, &new_w,
              &new_h);
          if (off_ds) {
            active_depth_enabled = true;
            active_depth_tex = off_ds;
            active_depth_key = ds.ds_guest_addr;
            active_depth_w = new_w;
            active_depth_h = new_h;
            active_depth_guest_w = std::clamp(ds.width, 1u, kMaxOffscreenRtDim);
            active_depth_guest_h = std::clamp(ds.height, 1u, kMaxOffscreenRtDim);
          } else {
            active_depth_enabled = false;
            active_depth_tex = nullptr;
            active_depth_key = 0u;
            active_depth_w = 0u;
            active_depth_h = 0u;
          }
        }
        break;
      }

      case NativeCmdType::kResolve: {
        if (entry.index >= frame.resolves.size()) {
          break;
        }
        const ResolveCmd& res = frame.resolves[entry.index];
        // Review Focus #2 & #5: End active render pass before blit or depth-resolve pass.
        end_pass();

        if (res.is_depth) {
          if (!is_depth_alias_read_in_frame(res.dest_tex_addr)) {
            if (res.clear_flags != 0u) {
              execute_full_clear(res.clear_flags, res.clear_color, res.clear_depth,
                                 res.clear_stencil);
            }
            break;
          }
          if (active_depth_enabled && active_depth_tex && active_depth_key != 0u) {
            if (auto it = offscreen_depths_.find(active_depth_key);
                it != offscreen_depths_.end() && it->second.texture == active_depth_tex &&
                it->second.needs_init_clear) {
              static constexpr float kZeroRgba[4] = {};
              if (begin_pass(false, true, false, kZeroRgba, true, 1.0f, true, 0u)) {
                end_pass();
              }
            }
          }
          if (active_depth_enabled && active_depth_tex && vs_clear_rect_ && ps_depth_resolve_) {
            uint32_t target_alias_w = 0u;
            uint32_t target_alias_h = 0u;
            ComputeScaledAliasDims(res.dest_w, res.dest_h, render_w_, render_h_, target_alias_w,
                                   target_alias_h, res.offscreen_scale_pct);
            const bool protect_depth =
                is_predicted && rt_scan && rt_scan->IsDepthAliasProtected(res.dest_tex_addr);
            auto& target_depth_cache = protect_depth ? pred_depth_overrides_ : depth_aliases_;
            uint32_t alias_w = 0u;
            uint32_t alias_h = 0u;
            bool depth_alias_new = false;
            SDL_GPUTexture* depth_alias = GetOrCreateRenderTarget(
                target_depth_cache, res.dest_tex_addr, target_alias_w, target_alias_h,
                static_cast<int32_t>(kDepthAliasFormat),
                SDL_GPU_TEXTUREUSAGE_COLOR_TARGET | SDL_GPU_TEXTUREUSAGE_SAMPLER, &alias_w,
                &alias_h, &depth_alias_new);
            if (protect_depth && depth_alias_new && out_allocated_scratch != nullptr) {
              *out_allocated_scratch = true;
            }
            SDL_GPUSampler* point_clamp = GetOrCreateSampler(NativeSamplerKey{2u, 2u, 2u, 0u, 0u});
            HelperPipelineKey pkey{};
            pkey.kind = 1u;
            pkey.has_color = true;
            pkey.color_fmt = static_cast<int32_t>(kDepthAliasFormat);
            pkey.has_depth = false;
            pkey.color_write_mask = 0x0Fu;
            SDL_GPUGraphicsPipeline* pipe = GetOrCreateHelperPipeline(pkey);
            if (depth_alias && point_clamp && pipe) {
              const ScaledRect dr = ComputeScaledResolveDestRect(
                  res.dest_w, res.dest_h, alias_w, alias_h, res.has_src_rect, res.src_rect,
                  res.has_dest_point, res.dest_point);
              const uint32_t dst_x = static_cast<uint32_t>(dr.x);
              const uint32_t dst_y = static_cast<uint32_t>(dr.y);
              const uint32_t dst_w = static_cast<uint32_t>(dr.w);
              const uint32_t dst_h = static_cast<uint32_t>(dr.h);
              uint32_t sx0 = 0u;
              uint32_t sy0 = 0u;
              uint32_t sw = active_depth_w;
              uint32_t sh = active_depth_h;
              if (res.has_src_rect) {
                const uint32_t src_guest_w =
                    (res.src_rt_w > 0u) ? res.src_rt_w : active_depth_guest_w;
                const uint32_t src_guest_h =
                    (res.src_rt_h > 0u) ? res.src_rt_h : active_depth_guest_h;
                const ScaledRect sr = ScaleAndClampRect(res.src_rect, src_guest_w, src_guest_h,
                                                        active_depth_w, active_depth_h);
                sx0 = static_cast<uint32_t>(sr.x);
                sy0 = static_cast<uint32_t>(sr.y);
                sw = static_cast<uint32_t>(sr.w);
                sh = static_cast<uint32_t>(sr.h);
              }
              if (sw > 0u && sh > 0u && dst_w > 0u && dst_h > 0u && alias_w > 0u && alias_h > 0u) {
                const double scale_x = static_cast<double>(dst_w) / static_cast<double>(sw);
                const double scale_y = static_cast<double>(dst_h) / static_cast<double>(sh);
                const double px_left =
                    static_cast<double>(dst_x) - static_cast<double>(sx0) * scale_x;
                const double px_right = px_left + static_cast<double>(active_depth_w) * scale_x;
                const double py_top =
                    static_cast<double>(dst_y) - static_cast<double>(sy0) * scale_y;
                const double py_bot = py_top + static_cast<double>(active_depth_h) * scale_y;
                const double inv_aw = 1.0 / static_cast<double>(alias_w);
                const double inv_ah = 1.0 / static_cast<double>(alias_h);
                const bool full_dst =
                    (dst_x == 0u && dst_y == 0u && dst_w == alias_w && dst_h == alias_h);
                if (protect_depth && rt_scan->IsDepthAliasPartial(res.dest_tex_addr) &&
                    !resolved_protected_depth.Contains(res.dest_tex_addr) && !full_dst) {
                  if (!seed_partial_scratch_alias(depth_aliases_, res.dest_tex_addr, depth_alias,
                                                  alias_w, alias_h,
                                                  static_cast<int32_t>(kDepthAliasFormat),
                                                  depth_alias_new)) {
                    break;
                  }
                }
                if (!ensure_cmd_descriptors(1u, 1u)) {
                  break;
                }
                SDL_GPUColorTargetInfo ct{};
                ct.texture = depth_alias;
                ct.clear_color = SDL_FColor{0.0f, 0.0f, 0.0f, 0.0f};
                ct.load_op = full_dst
                                 ? SDL_GPU_LOADOP_DONT_CARE
                                 : (depth_alias_new ? SDL_GPU_LOADOP_CLEAR : SDL_GPU_LOADOP_LOAD);
                ct.store_op = SDL_GPU_STOREOP_STORE;
                ct.cycle = ShouldCycleResolveAlias(shader_format_, full_dst, depth_alias_new);
                SDL_GPURenderPass* rpass = SDL_BeginGPURenderPass(cmd, &ct, 1u, nullptr);
                if (rpass) {
                  SDL_BindGPUGraphicsPipeline(rpass, pipe);
                  const SDL_GPUViewport vp{0.0f, 0.0f, static_cast<float>(alias_w),
                                           static_cast<float>(alias_h), 0.0f, 1.0f};
                  SDL_SetGPUViewport(rpass, &vp);
                  const SDL_Rect sc{static_cast<int>(dst_x), static_cast<int>(dst_y),
                                    static_cast<int>(dst_w), static_cast<int>(dst_h)};
                  SDL_SetGPUScissor(rpass, &sc);
                  ClearRectVsUniforms vs_u{};
                  vs_u.rect_ndc[0] = static_cast<float>(2.0 * (px_left * inv_aw) - 1.0);
                  vs_u.rect_ndc[1] = static_cast<float>(1.0 - 2.0 * (py_top * inv_ah));
                  vs_u.rect_ndc[2] = static_cast<float>(2.0 * (px_right * inv_aw) - 1.0);
                  vs_u.rect_ndc[3] = static_cast<float>(1.0 - 2.0 * (py_bot * inv_ah));
                  SDL_PushGPUVertexUniformData(cmd, 0u, &vs_u, static_cast<Uint32>(sizeof(vs_u)));
                  pass_state.has_vs_c0 = false;
                  const SDL_GPUTextureSamplerBinding sb{active_depth_tex, point_clamp};
                  SDL_BindGPUFragmentSamplers(rpass, 0u, &sb, 1u);
                  SDL_DrawGPUPrimitives(rpass, 6u, 1u, 0u, 0u);
                  SDL_EndGPURenderPass(rpass);
                  if (!is_predicted) {
                    stats_.depth_resolves_executed += 1u;
                    stats_.resolves_executed += 1u;
                  }
                  if (protect_depth) {
                    resolved_protected_depth.Insert(res.dest_tex_addr);
                  }
                }
              }
            }
          }
        } else if (active_has_color && active_rt) {
          if (active_rt_is_pred_offscreen && !ensure_protected_offscreen_seeded(false)) {
            break;
          }
          if (active_rt_key != 0u) {
            auto& off_cache =
                active_rt_is_pred_offscreen ? pred_offscreen_overrides_ : offscreen_rts_;
            if (auto it = off_cache.find(active_rt_key);
                it != off_cache.end() && it->second.texture == active_rt &&
                it->second.needs_init_clear) {
              static constexpr float kZeroRgba[4] = {};
              if (begin_pass(true, false, true, kZeroRgba, false, 1.0f, false, 0u)) {
                end_pass();
              }
            }
          }
          uint32_t target_alias_w = 0u;
          uint32_t target_alias_h = 0u;
          ComputeScaledAliasDims(res.dest_w, res.dest_h, render_w_, render_h_, target_alias_w,
                                 target_alias_h, res.offscreen_scale_pct);
          const bool protect_color =
              is_predicted && rt_scan && rt_scan->IsColorAliasProtected(res.dest_tex_addr);
          auto& target_color_cache = protect_color ? pred_rt_overrides_ : rt_aliases_;
          uint32_t alias_w = 0u;
          uint32_t alias_h = 0u;
          bool alias_new = false;
          SDL_GPUTexture* alias = GetOrCreateRenderTarget(
              target_color_cache, res.dest_tex_addr, target_alias_w, target_alias_h, active_fmt,
              SDL_GPU_TEXTUREUSAGE_COLOR_TARGET | SDL_GPU_TEXTUREUSAGE_SAMPLER, &alias_w, &alias_h,
              &alias_new);
          if (protect_color && alias_new && out_allocated_scratch != nullptr) {
            *out_allocated_scratch = true;
          }
          if (alias) {
            uint32_t src_x = 0u;
            uint32_t src_y = 0u;
            uint32_t src_w = active_w;
            uint32_t src_h = active_h;
            if (res.has_src_rect) {
              const uint32_t src_guest_w = (res.src_rt_w > 0u) ? res.src_rt_w : active_guest_w;
              const uint32_t src_guest_h = (res.src_rt_h > 0u) ? res.src_rt_h : active_guest_h;
              const ScaledRect sr =
                  ScaleAndClampRect(res.src_rect, src_guest_w, src_guest_h, active_w, active_h);
              src_x = static_cast<uint32_t>(sr.x);
              src_y = static_cast<uint32_t>(sr.y);
              src_w = static_cast<uint32_t>(sr.w);
              src_h = static_cast<uint32_t>(sr.h);
            }
            const ScaledRect dr = ComputeScaledResolveDestRect(
                res.dest_w, res.dest_h, alias_w, alias_h, res.has_src_rect, res.src_rect,
                res.has_dest_point, res.dest_point);
            const uint32_t dst_x = static_cast<uint32_t>(dr.x);
            const uint32_t dst_y = static_cast<uint32_t>(dr.y);
            const uint32_t dst_w = static_cast<uint32_t>(dr.w);
            const uint32_t dst_h = static_cast<uint32_t>(dr.h);
            if (src_w > 0u && src_h > 0u && dst_w > 0u && dst_h > 0u) {
              const bool full_dst =
                  (dst_x == 0u && dst_y == 0u && dst_w == alias_w && dst_h == alias_h);
              if (protect_color && rt_scan->IsColorAliasPartial(res.dest_tex_addr) &&
                  !resolved_protected_color.Contains(res.dest_tex_addr) && !full_dst) {
                if (!seed_partial_scratch_alias(rt_aliases_, res.dest_tex_addr, alias, alias_w,
                                                alias_h, active_fmt, alias_new)) {
                  break;
                }
              }
              SDL_GPUBlitInfo blit{};
              blit.source.texture = active_rt;
              blit.source.x = src_x;
              blit.source.y = src_y;
              blit.source.w = src_w;
              blit.source.h = src_h;
              blit.destination.texture = alias;
              blit.destination.x = dst_x;
              blit.destination.y = dst_y;
              blit.destination.w = dst_w;
              blit.destination.h = dst_h;
              // SDL3 SDL_gpu.c:1813 forbids cycle = true with SDL_GPU_LOADOP_LOAD.
              blit.clear_color = SDL_FColor{0.0f, 0.0f, 0.0f, 0.0f};
              blit.load_op = full_dst ? SDL_GPU_LOADOP_DONT_CARE
                                      : (alias_new ? SDL_GPU_LOADOP_CLEAR : SDL_GPU_LOADOP_LOAD);
              blit.flip_mode = SDL_FLIP_NONE;
              const bool use_nearest =
                  (active_fmt == static_cast<int32_t>(SDL_GPU_TEXTUREFORMAT_R32_FLOAT)) ||
                  (src_w == dst_w && src_h == dst_h);
              blit.filter = use_nearest ? SDL_GPU_FILTER_NEAREST : SDL_GPU_FILTER_LINEAR;
              blit.cycle = ShouldCycleResolveAlias(shader_format_, full_dst, alias_new);
              if (!ensure_cmd_descriptors(1u, 1u)) {
                break;
              }
              SDL_BlitGPUTexture(cmd, &blit);
              if (!is_predicted) {
                stats_.resolves_executed += 1u;
              }
              if (protect_color) {
                resolved_protected_color.Insert(res.dest_tex_addr);
              }
              color_resolves_count += 1u;
              if (res.dest_tex_addr != 0u &&
                  (res.dest_tex_addr == frame.front_buffer_addr ||
                   (res.dest_w >= 1280u && res.dest_h >= 720u))) {
                last_full_color_resolve_alias = res.dest_tex_addr;
              }
            }
          }
        }

        if (res.clear_flags != 0u) {
          execute_full_clear(res.clear_flags, res.clear_color, res.clear_depth, res.clear_stencil);
        }
        break;
      }

      case NativeCmdType::kDraw2D: {
        if (entry.index >= frame.draws.size() || !active_has_color || !active_rt || !vertex_buf_ ||
            !vtx_uploaded) {
          break;
        }
        const Draw2DCmd& draw = frame.draws[entry.index];
        if (draw.vertex_count == 0u || draw.shader_kind == NativeShaderKind::kUnknown) {
          break;
        }
        if (draw.first_vertex > frame.vertices.size() ||
            draw.vertex_count > frame.vertices.size() - draw.first_vertex) {
          break;
        }

        const uint32_t guest_w = (draw.guest_rt_w > 0u) ? draw.guest_rt_w : active_guest_w;
        const uint32_t guest_h = (draw.guest_rt_h > 0u) ? draw.guest_rt_h : active_guest_h;

        SDL_Rect scissor{0, 0, static_cast<int>(active_w), static_cast<int>(active_h)};
        if (draw.scissor_enabled) {
          const ScaledRect sc =
              ScaleAndClampRect(draw.scissor, guest_w, guest_h, active_w, active_h);
          if (sc.w <= 0 || sc.h <= 0) {
            break;
          }
          scissor = SDL_Rect{sc.x, sc.y, sc.w, sc.h};
        }

        SDL_GPUGraphicsPipeline* pipeline =
            GetOrCreatePipeline(draw.shader_kind, draw.blend_key, active_fmt);
        if (!pipeline) {
          break;
        }

        const ShaderBytecode ps_bc = GetTier1PixelShader(draw.shader_kind, shader_format_);
        const uint32_t num_samplers = std::min<uint32_t>(ps_bc.num_samplers, kMaxSamplersPer2DDraw);
        std::array<SDL_GPUTextureSamplerBinding, kMaxSamplersPer2DDraw> bindings{};
        bool samplers_ok = true;
        for (uint32_t i = 0u; i < num_samplers; ++i) {
          SDL_GPUTexture* tex = nullptr;
          const uint32_t alias_addr = draw.tex_rt_aliases[i];
          if (alias_addr != 0u) {
            const auto& alias_map =
                (is_predicted && rt_scan && rt_scan->IsColorAliasProtected(alias_addr) &&
                 resolved_protected_color.Contains(alias_addr))
                    ? pred_rt_overrides_
                    : rt_aliases_;
            if (auto it = alias_map.find(alias_addr); it != alias_map.end()) {
              tex = it->second.texture;
            }
          } else if (draw.tex_keys[i] != 0u) {
            if (auto it = texture_cache_.find(draw.tex_keys[i]); it != texture_cache_.end() &&
                it->second.dimension == NativeTextureDimension::k2D) {
              tex = it->second.texture;
              if (!is_predicted) {
                it->second.last_used_frame = current_frame;
              }
            }
          }
          if (!tex) {
            tex = white_tex_;
          }
          SDL_GPUSampler* samp = GetOrCreateSampler(draw.samplers[i]);
          if (!tex || !samp) {
            samplers_ok = false;
            break;
          }
          bindings[i] = SDL_GPUTextureSamplerBinding{tex, samp};
        }
        if (!samplers_ok) {
          break;
        }

        if (num_samplers > 0u && !ensure_cmd_descriptors(num_samplers, num_samplers)) {
          break;
        }
        if (!ensure_load_pass(true, false)) {
          break;
        }

        bind_pipeline(pipeline);
        const SDL_GPUBufferBinding vb_binding{vertex_buf_, 0u};
        SDL_BindGPUVertexBuffers(pass, 0u, &vb_binding, 1u);

        const float sx =
            (guest_w > 0u) ? static_cast<float>(active_w) / static_cast<float>(guest_w) : 1.0f;
        const float sy =
            (guest_h > 0u) ? static_cast<float>(active_h) / static_cast<float>(guest_h) : 1.0f;
        SDL_GPUViewport vp{};
        if (draw.viewport[2] > 0.0f && draw.viewport[3] > 0.0f) {
          vp.x = draw.viewport[0] * sx;
          vp.y = draw.viewport[1] * sy;
          vp.w = draw.viewport[2] * sx;
          vp.h = draw.viewport[3] * sy;
        } else {
          vp.x = 0.0f;
          vp.y = 0.0f;
          vp.w = static_cast<float>(active_w);
          vp.h = static_cast<float>(active_h);
        }
        vp.min_depth = std::clamp(draw.viewport[4], 0.0f, 1.0f);
        vp.max_depth = std::clamp(draw.viewport[5], 0.0f, 1.0f);
        set_viewport(vp);
        set_scissor(scissor);
        apply_blend_constants(draw.blend_key, draw.blend_factor);

        Blit2DVsUniforms vs_u{};
        std::memcpy(vs_u.mvp_rows, draw.mvp_rows, sizeof(vs_u.mvp_rows));
        std::memcpy(vs_u.uv_scale, draw.uv_scale, sizeof(vs_u.uv_scale));
        SDL_PushGPUVertexUniformData(cmd, 0u, &vs_u, static_cast<Uint32>(sizeof(vs_u)));
        pass_state.has_vs_c0 = false;

        if (draw.shader_kind != NativeShaderKind::kYuvVideo) {
          Blit2DPsUniforms ps_u{};
          std::memcpy(ps_u.swizzle0, draw.swizzles[0], sizeof(ps_u.swizzle0));
          std::memcpy(ps_u.swizzle1, draw.swizzles[1], sizeof(ps_u.swizzle1));
          std::memcpy(ps_u.alpha_test, draw.alpha_test, sizeof(ps_u.alpha_test));
          std::memcpy(ps_u.mode_flags, draw.mode_flags, sizeof(ps_u.mode_flags));
          if (draw.blend_key.enable_blend) {
            // C9a: mirror Xenos d3d12 command_processor.cpp:3730-3757 for MIN/MAX + SRC_ALPHA.
            const bool color_min_max =
                (draw.blend_key.color_op == 2u || draw.blend_key.color_op == 3u);
            const bool alpha_min_max =
                (draw.blend_key.alpha_op == 2u || draw.blend_key.alpha_op == 3u);
            const auto reads_src_alpha = [](uint8_t f) {
              return f == 6u || f == 7u || f == 16u;
            };
            const bool color_reads_sa =
                !color_min_max && (reads_src_alpha(draw.blend_key.color_src) ||
                                   reads_src_alpha(draw.blend_key.color_dst));
            const bool alpha_src_is_sa =
                (draw.blend_key.alpha_src == 6u || draw.blend_key.alpha_src == 4u);
            if (color_min_max && draw.blend_key.color_src == 6u) {
              ps_u.mode_flags[2] = 1u;
            }
            if (alpha_min_max && alpha_src_is_sa && !color_reads_sa) {
              ps_u.mode_flags[3] = 1u;
            }
          }
          SDL_PushGPUFragmentUniformData(cmd, 0u, &ps_u, static_cast<Uint32>(sizeof(ps_u)));
          pass_state.has_ps_c0 = false;
        }

        if (num_samplers > 0u) {
          SDL_BindGPUFragmentSamplers(pass, 0u, bindings.data(), num_samplers);
          pass_state.has_ps_samplers = false;
        }

        SDL_DrawGPUPrimitives(pass, draw.vertex_count, 1u, draw.first_vertex, 0u);
        if (!is_predicted) {
          stats_.draws_executed += 1u;
          if (draw.shader_kind == NativeShaderKind::kYuvVideo) {
            stats_.yuv_draws_executed += 1u;
          }
        }
        if (active_rt == main_color_) {
          drew_to_main_color = true;
        }
        break;
      }

      case NativeCmdType::kDraw3D: {
        if (entry.index >= d3d.draws_3d.size()) {
          break;
        }
        const Draw3DCmd& draw = d3d.draws_3d[entry.index];
        if (draw.raster_key.cull_mode == 3u) {
          break;
        }

        const bool rt_has_color = active_has_color && (active_rt != nullptr);
        const bool has_depth = active_depth_matches_color();
        const bool depth_only = (!rt_has_color) || (draw.ps_handle == 0u);
        const bool pass_color = !depth_only;
        if (!pass_color && !has_depth) {
          break;
        }

        SDL_GPUBuffer* index_buf = nullptr;
        uint32_t index_buf_offset = 0u;
        uint32_t first_index = 0u;
        uint32_t draw_count = 0u;
        if (draw.is_indexed) {
          if (draw.inline_ib_count > 0u) {
            if (!inline_3d_ib_uploaded || !inline_3d_ib_ ||
                draw.inline_ib_first > d3d.inline_indices.size() ||
                draw.inline_ib_count > d3d.inline_indices.size() - draw.inline_ib_first) {
              break;
            }
            index_buf = inline_3d_ib_;
            index_buf_offset = 0u;
            first_index = draw.inline_ib_first;
            draw_count = draw.inline_ib_count;
          } else if (draw.ib_cache_key != 0u && draw.index_count > 0u) {
            auto it = ib_cache_.find(draw.ib_cache_key);
            if (it == ib_cache_.end() || !it->second.buffer ||
                static_cast<uint64_t>(draw.index_count) * sizeof(uint32_t) > it->second.size) {
              break;
            }
            index_buf = it->second.buffer;
            index_buf_offset = it->second.offset;
            first_index = 0u;
            draw_count = draw.index_count;
            if (!is_predicted) {
              it->second.last_used_frame = current_frame;
            }
          } else {
            break;
          }
        } else {
          if (draw.vertex_count == 0u) {
            break;
          }
          draw_count = draw.vertex_count;
        }

        const uint32_t target_w = pass_color ? active_w : active_depth_w;
        const uint32_t target_h = pass_color ? active_h : active_depth_h;
        const uint32_t guest_w = (draw.guest_rt_w > 0u)
                                     ? draw.guest_rt_w
                                     : (pass_color ? active_guest_w : active_depth_guest_w);
        const uint32_t guest_h = (draw.guest_rt_h > 0u)
                                     ? draw.guest_rt_h
                                     : (pass_color ? active_guest_h : active_depth_guest_h);
        if (target_w == 0u || target_h == 0u) {
          break;
        }

        SDL_Rect scissor{0, 0, static_cast<int>(target_w), static_cast<int>(target_h)};
        if (draw.scissor_enabled) {
          const ScaledRect sc =
              ScaleAndClampRect(draw.scissor, guest_w, guest_h, target_w, target_h);
          if (sc.w <= 0 || sc.h <= 0) {
            break;
          }
          scissor = SDL_Rect{sc.x, sc.y, sc.w, sc.h};
        }

        const GuestShaderEntry* vs_guest_ptr = nullptr;
        const GuestShaderEntry* ps_guest_ptr = nullptr;
        if (auto vit = exec_guest_shaders_.find(draw.vs_handle);
            vit != exec_guest_shaders_.end()) {
          vs_guest_ptr = &vit->second;
        }
        if (!depth_only) {
          if (auto pit = exec_guest_shaders_.find(draw.ps_handle);
              pit != exec_guest_shaders_.end()) {
            ps_guest_ptr = &pit->second;
          }
        }
        if (!vs_guest_ptr || !vs_guest_ptr->parsed ||
            (!depth_only && (!ps_guest_ptr || !ps_guest_ptr->parsed))) {
          break;
        }
        const GuestShaderEntry& vs_guest = *vs_guest_ptr;

        const bool force_pos =
            depth_only ? vs_guest.parsed->no_remap
                       : (vs_guest.parsed->no_remap || ps_guest_ptr->parsed->no_remap ||
                          (vs_guest.parsed->interpolators.empty() &&
                           !ps_guest_ptr->parsed->interpolators.empty()) ||
                          (!vs_guest.parsed->interpolators.empty() &&
                           ps_guest_ptr->parsed->interpolators.empty()));

        const Tier2ShaderEntry* ps_entry = nullptr;
        SDL_GPUShader* ps_gpu = ps_dummy_depth_;
        uint64_t ps_id = 0u;
        if (!depth_only) {
          const bool draw_alpha_test = (draw.alpha_test[0] > 0.5f);
          ps_entry = GetOrCompileTier2Shader(draw.ps_handle, *ps_guest_ptr, nullptr, 0u, force_pos,
                                             false, {}, draw_alpha_test);
          if (!ps_entry || !ps_entry->shader) {
            break;
          }
          ps_gpu = ps_entry->shader;
          ps_id = ps_entry->shader_id;
        } else if (!ps_dummy_depth_) {
          break;
        }

        const GuestVertexDeclKey* decl_ptr =
            (draw.decl_hash != 0u && draw.decl.element_count > 0u) ? &draw.decl : nullptr;
        const Tier2ShaderEntry* vs_entry = GetOrCompileTier2VsForPs(
            vs_guest, draw.vs_handle, decl_ptr, decl_ptr ? draw.decl_hash : 0u, force_pos,
            ps_entry);
        if (!vs_entry || !vs_entry->shader) {
          break;
        }

        Tier2PipelineTargetInfo target_info{};
        target_info.has_color = pass_color;
        target_info.color_fmt = pass_color ? active_fmt : 0;
        target_info.has_depth = has_depth;
        target_info.depth_fmt = has_depth ? main_depth_format_ : 0;
        target_info.depth_w = active_depth_w;
        target_info.depth_h = active_depth_h;
        target_info.depth_guest_w = active_depth_guest_w;
        target_info.depth_guest_h = active_depth_guest_h;
        const Tier2PipelineKey pkey =
            BuildTier2PipelineKey(vs_entry->shader_id, ps_id, draw, target_info);

        SDL_GPUGraphicsPipeline* pipeline =
            GetOrCreateTier2Pipeline(pkey, *vs_entry, ps_entry, ps_gpu);
        if (!pipeline) {
          break;
        }

        // Resolve VS storage buffers (vf slots) densely in host_register order.
        const uint32_t num_vs_vbs =
            std::min<uint32_t>(vs_entry->num_storage_buffers, kMaxVsStorageBufsPer3DDraw);
        if (num_vs_vbs > 0u && !dummy_vb_) {
          break;
        }
        std::array<SDL_GPUBuffer*, kMaxVsStorageBufsPer3DDraw> vs_storage_bufs{};
        Native3DVsMetaUniforms vs_meta{};
        for (const XenosUsedVfetchBinding& vb : vs_entry->vfetch_buffers) {
          const uint32_t host = vb.host_register;
          if (host >= num_vs_vbs) {
            continue;
          }
          SDL_GPUBuffer* bound = dummy_vb_;
          uint32_t off = 0u;
          uint32_t sz = 0u;
          uint32_t em = 0u;
          for (const Draw3DVfSlot& slot : draw.vf_slots) {
            if (slot.vf_index != vb.vf_slot) {
              continue;
            }
            if (slot.vb_cache_key != 0u) {
              if (auto it = vb_cache_.find(slot.vb_cache_key);
                  it != vb_cache_.end() && it->second.buffer) {
                bound = it->second.buffer;
                off = it->second.offset;
                sz = (slot.byte_size > 0u && slot.byte_size <= it->second.size) ? slot.byte_size
                                                                                 : it->second.size;
                em = static_cast<uint32_t>(slot.endian & 3u);
                if (!is_predicted) {
                  it->second.last_used_frame = current_frame;
                }
              }
            } else if (slot.byte_size > 0u && inline_3d_vb_uploaded && inline_3d_vb_) {
              const uint32_t in_off = slot.inline_offset;
              if (in_off <= inline_3d_vb_valid_bytes &&
                  slot.byte_size <= inline_3d_vb_valid_bytes - in_off) {
                bound = inline_3d_vb_;
                off = in_off;
                sz = slot.byte_size;
                em = static_cast<uint32_t>(slot.endian & 3u);
              }
            }
            break;
          }
          vs_storage_bufs[host] = bound;
          vs_meta.vf_info[host][0] = off;
          vs_meta.vf_info[host][1] = sz;
          vs_meta.vf_info[host][2] = em;
          vs_meta.vf_info[host][3] = 0u;
        }
        for (uint32_t i = 0u; i < num_vs_vbs; ++i) {
          if (!vs_storage_bufs[i]) {
            vs_storage_bufs[i] = dummy_vb_;
          }
        }

        auto resolve_tex_binding = [&](const Draw3DTexBinding& tb, uint8_t req_dim,
                                       uint32_t out_dims[3],
                                       SDL_GPUSampler** out_samp) -> SDL_GPUTexture* {
          const NativeTextureDimension expected = SamplerDimToTexDim(req_dim);
          SDL_GPUTexture* tex = nullptr;
          uint32_t w = 1u;
          uint32_t h = 1u;
          uint32_t d = 1u;
          if (tb.is_depth_alias && tb.rt_alias != 0u && expected == NativeTextureDimension::k2D) {
            auto& alias_map =
                (is_predicted && rt_scan && rt_scan->IsDepthAliasProtected(tb.rt_alias) &&
                 resolved_protected_depth.Contains(tb.rt_alias))
                    ? pred_depth_overrides_
                    : depth_aliases_;
            if (auto it = alias_map.find(tb.rt_alias);
                it != alias_map.end() && it->second.texture) {
              tex = it->second.texture;
              // Keep guest-space texel dims so unnormalized texel coords & offsets stay resolution-independent.
              w = (tb.dims[0] > 0u) ? tb.dims[0] : it->second.width;
              h = (tb.dims[1] > 0u) ? tb.dims[1] : it->second.height;
              d = 1u;
              if (!is_predicted) {
                it->second.last_used_frame = current_frame;
              }
            }
          } else if (tb.rt_alias != 0u && expected == NativeTextureDimension::k2D) {
            auto& alias_map =
                (is_predicted && rt_scan && rt_scan->IsColorAliasProtected(tb.rt_alias) &&
                 resolved_protected_color.Contains(tb.rt_alias))
                    ? pred_rt_overrides_
                    : rt_aliases_;
            if (auto it = alias_map.find(tb.rt_alias);
                it != alias_map.end() && it->second.texture) {
              tex = it->second.texture;
              w = (tb.dims[0] > 0u) ? tb.dims[0] : it->second.width;
              h = (tb.dims[1] > 0u) ? tb.dims[1] : it->second.height;
              d = 1u;
              if (!is_predicted) {
                it->second.last_used_frame = current_frame;
              }
            }
          } else if (tb.tex_key != 0u) {
            if (auto it = texture_cache_.find(tb.tex_key);
                it != texture_cache_.end() && it->second.texture &&
                it->second.dimension == expected) {
              tex = it->second.texture;
              w = it->second.width;
              h = it->second.height;
              d = it->second.depth_or_layers;
              if (!is_predicted) {
                it->second.last_used_frame = current_frame;
              }
            }
          }
          if (!tex) {
            tex = GetFallbackTextureForDim(req_dim);
          }
          out_dims[0] = std::max(w, 1u);
          out_dims[1] = std::max(h, 1u);
          out_dims[2] = std::max(d, 1u);
          *out_samp = GetOrCreateSampler(tb.sampler_key, aniso_override);
          return tex;
        };

        const uint32_t num_vs_samps =
            std::min<uint32_t>(vs_entry->num_samplers, kMaxVsSamplersPer3DDraw);
        std::array<SDL_GPUTextureSamplerBinding, kMaxVsSamplersPer3DDraw> vs_samplers{};
        bool samplers_ok = true;
        for (const XenosUsedSamplerBinding& sb : vs_entry->samplers) {
          const uint32_t host = sb.host_register;
          if (host >= num_vs_samps) {
            continue;
          }
          const uint32_t slot_idx =
              (sb.guest_slot >= 16u && sb.guest_slot < 20u) ? (sb.guest_slot - 16u) : sb.guest_slot;
          const Draw3DTexBinding tb =
              (slot_idx < 4u) ? draw.vs_textures[slot_idx] : Draw3DTexBinding{};
          uint32_t dims[3] = {1u, 1u, 1u};
          SDL_GPUSampler* samp = nullptr;
          SDL_GPUTexture* tex = resolve_tex_binding(tb, sb.dimension, dims, &samp);
          if (!tex || !samp) {
            samplers_ok = false;
            break;
          }
          vs_samplers[host] = SDL_GPUTextureSamplerBinding{tex, samp};
        }
        if (!samplers_ok) {
          break;
        }
        for (uint32_t i = 0u; i < num_vs_samps; ++i) {
          if (!vs_samplers[i].texture) {
            SDL_GPUSampler* fallback_samp = GetOrCreateSampler(NativeSamplerKey{2u, 2u, 2u, 0u, 0u});
            if (!white_tex_ || !fallback_samp) {
              samplers_ok = false;
              break;
            }
            vs_samplers[i] = SDL_GPUTextureSamplerBinding{white_tex_, fallback_samp};
          }
        }
        if (!samplers_ok) {
          break;
        }

        Native3DPsMetaUniforms ps_meta{};
        std::array<SDL_GPUTextureSamplerBinding, kMaxPsSamplersPer3DDraw> ps_samplers{};
        uint32_t num_ps_samps = 0u;
        if (!depth_only && ps_entry) {
          num_ps_samps = std::min<uint32_t>(ps_entry->num_samplers, kMaxPsSamplersPer3DDraw);
          std::memcpy(ps_meta.bools, draw.ps_bools, sizeof(ps_meta.bools));
          std::memcpy(ps_meta.loops, draw.ps_ints, sizeof(ps_meta.loops));
          std::memcpy(ps_meta.alpha_test, draw.alpha_test, sizeof(ps_meta.alpha_test));
          for (const XenosUsedSamplerBinding& sb : ps_entry->samplers) {
            const uint32_t host = sb.host_register;
            if (host >= num_ps_samps) {
              continue;
            }
            const Draw3DTexBinding tb =
                (sb.guest_slot < 16u) ? draw.ps_textures[sb.guest_slot] : Draw3DTexBinding{};
            uint32_t dims[3] = {1u, 1u, 1u};
            SDL_GPUSampler* samp = nullptr;
            SDL_GPUTexture* tex = resolve_tex_binding(tb, sb.dimension, dims, &samp);
            if (!tex || !samp) {
              samplers_ok = false;
              break;
            }
            ps_samplers[host] = SDL_GPUTextureSamplerBinding{tex, samp};
            ps_meta.tex_swiz[host][0] = PackPsTexSwizzle(tb);
            ps_meta.tex_swiz[host][1] = PackPsTexExpAdjustBits(tb.exp_adjust_scale);
            ps_meta.tex_swiz[host][2] = (tb.tex_key != 0u || tb.rt_alias != 0u)
                                            ? PackTexBorderFlags(tb.sampler_key, tb.border_color)
                                            : 0u;
            ps_meta.tex_swiz[host][3] = 0u;
            ps_meta.tex_dims[host][0] = 1.0f / static_cast<float>(dims[0]);
            ps_meta.tex_dims[host][1] = 1.0f / static_cast<float>(dims[1]);
            ps_meta.tex_dims[host][2] = 1.0f / static_cast<float>(dims[2]);
            ps_meta.tex_dims[host][3] = tb.lod_bias;
          }
          if (!samplers_ok) {
            break;
          }
          for (uint32_t i = 0u; i < num_ps_samps; ++i) {
            if (!ps_samplers[i].texture) {
              SDL_GPUSampler* fallback_samp = GetOrCreateSampler(NativeSamplerKey{2u, 2u, 2u, 0u, 0u});
              if (!white_tex_ || !fallback_samp) {
                samplers_ok = false;
                break;
              }
              ps_samplers[i] = SDL_GPUTextureSamplerBinding{white_tex_, fallback_samp};
            }
          }
          if (!samplers_ok) {
            break;
          }
        }

        auto same_tex_samplers = [](const SDL_GPUTextureSamplerBinding* a, uint32_t a_n,
                                    const SDL_GPUTextureSamplerBinding* b,
                                    uint32_t b_n) noexcept -> bool {
          if (a_n != b_n) {
            return false;
          }
          for (uint32_t i = 0u; i < a_n; ++i) {
            if (a[i].texture != b[i].texture || a[i].sampler != b[i].sampler) {
              return false;
            }
          }
          return true;
        };
        auto same_storage_bufs = [](SDL_GPUBuffer* const* a, uint32_t a_n,
                                    SDL_GPUBuffer* const* b, uint32_t b_n) noexcept -> bool {
          if (a_n != b_n) {
            return false;
          }
          for (uint32_t i = 0u; i < a_n; ++i) {
            if (a[i] != b[i]) {
              return false;
            }
          }
          return true;
        };
        SDL_GPUTexture* expected_color = pass_color ? active_rt : nullptr;
        SDL_GPUTexture* expected_depth = has_depth ? active_depth_tex : nullptr;
        const bool pass_will_restart =
            (!pass || pass_has_color != pass_color || pass_color_tex != expected_color ||
             pass_has_depth != has_depth || pass_depth_tex != expected_depth);
        const bool pipe_will_change = pass_will_restart || (pass_state.pipeline != pipeline);
        const bool vs_samps_need_desc =
            num_vs_samps > 0u &&
            (pipe_will_change || !pass_state.has_vs_samplers ||
             !same_tex_samplers(pass_state.vs_samplers.data(), pass_state.vs_samplers_count,
                                vs_samplers.data(), num_vs_samps));
        const bool vs_vbs_need_desc =
            num_vs_vbs > 0u &&
            (pipe_will_change || !pass_state.has_vs_storage_bufs ||
             !same_storage_bufs(pass_state.vs_storage_bufs.data(),
                                pass_state.vs_storage_bufs_count, vs_storage_bufs.data(),
                                num_vs_vbs));
        const bool ps_samps_need_desc =
            (!depth_only && num_ps_samps > 0u) &&
            (pipe_will_change || !pass_state.has_ps_samplers ||
             !same_tex_samplers(pass_state.ps_samplers.data(), pass_state.ps_samplers_count,
                                ps_samplers.data(), num_ps_samps));

        const uint32_t need_cmd_samps =
            (vs_samps_need_desc ? num_vs_samps : 0u) + (ps_samps_need_desc ? num_ps_samps : 0u);
        const uint32_t need_cmd_views = need_cmd_samps + (vs_vbs_need_desc ? num_vs_vbs : 0u);
        if ((need_cmd_samps > 0u || need_cmd_views > 0u) &&
            !ensure_cmd_descriptors(need_cmd_samps, need_cmd_views)) {
          break;
        }
        if (!ensure_load_pass(pass_color, has_depth)) {
          break;
        }

        bind_pipeline(pipeline);

        const float sx =
            (guest_w > 0u) ? static_cast<float>(target_w) / static_cast<float>(guest_w) : 1.0f;
        const float sy =
            (guest_h > 0u) ? static_cast<float>(target_h) / static_cast<float>(guest_h) : 1.0f;
        const bool has_vp = (draw.viewport[2] > 0.0f && draw.viewport[3] > 0.0f);
        const float guest_vp_x = has_vp ? draw.viewport[0] : 0.0f;
        const float guest_vp_y = has_vp ? draw.viewport[1] : 0.0f;
        const float guest_vp_w = has_vp ? draw.viewport[2] : static_cast<float>(std::max(guest_w, 1u));
        const float guest_vp_h = has_vp ? draw.viewport[3] : static_cast<float>(std::max(guest_h, 1u));

        SDL_GPUViewport vp{};
        vp.x = guest_vp_x * sx;
        vp.y = guest_vp_y * sy;
        vp.w = guest_vp_w * sx;
        vp.h = guest_vp_h * sy;
        vp.min_depth = std::clamp(draw.viewport[4], 0.0f, 1.0f);
        vp.max_depth = std::clamp(draw.viewport[5], 0.0f, 1.0f);
        bool reverse_z = false;
        if (vp.min_depth > vp.max_depth) {
          std::swap(vp.min_depth, vp.max_depth);
          reverse_z = true;
        }
        set_viewport(vp);
        set_scissor(scissor);
        if (has_depth && draw.ds_key.enable_stencil_test) {
          set_stencil_ref(draw.stencil_ref);
        }
        if (pass_color) {
          apply_blend_constants(draw.blend_key, draw.blend_factor);
        }

        // Populate VsMeta (b1, space1).
        std::memcpy(vs_meta.bools, draw.vs_bools, sizeof(vs_meta.bools));
        std::memcpy(vs_meta.loops, draw.vs_ints, sizeof(vs_meta.loops));
        const float half_px = ((draw.pix_center & 1u) == 0u) ? 0.5f : 0.0f;
        if ((draw.vte_cntl & 0x0Fu) != 0u) {
          vs_meta.ndc_scale[0] = 1.0f;
          vs_meta.ndc_scale[1] = 1.0f;
          vs_meta.ndc_scale[2] = 1.0f;
          vs_meta.ndc_offset[0] = (half_px * 2.0f) / guest_vp_w;
          vs_meta.ndc_offset[1] = -(half_px * 2.0f) / guest_vp_h;
          vs_meta.ndc_offset[2] = 0.0f;
        } else {
          const float sx_ndc = 2.0f / guest_vp_w;
          const float sy_ndc = -2.0f / guest_vp_h;
          vs_meta.ndc_scale[0] = sx_ndc;
          vs_meta.ndc_scale[1] = sy_ndc;
          vs_meta.ndc_scale[2] = 1.0f;
          vs_meta.ndc_offset[0] = (half_px - guest_vp_x) * sx_ndc - 1.0f;
          vs_meta.ndc_offset[1] = 1.0f + (half_px - guest_vp_y) * sy_ndc;
          vs_meta.ndc_offset[2] = 0.0f;
        }
        if (reverse_z) {
          vs_meta.ndc_scale[2] = -vs_meta.ndc_scale[2];
          vs_meta.ndc_offset[2] = 1.0f - vs_meta.ndc_offset[2];
        }
        vs_meta.flags[0] = draw.vte_cntl;
        vs_meta.flags[1] = static_cast<uint32_t>(draw.indx_offset);
        vs_meta.flags[2] = draw.pix_center;
        vs_meta.flags[3] = 0u;

        // Push VS b0 (sparse-packed or trimmed float4 c[N]) and b1 (VsMeta).
        float stage_c0_scratch[kVsConstMaxFloats];
        auto push_stage_c0 = [&](bool is_vs, const Tier2ShaderEntry* shader_entry,
                                 uint32_t const_offset, uint32_t const_count,
                                 uint64_t const_layout_hash, const float* override_ptr,
                                 uint32_t override_avail_floats, uint32_t cache_offset_key) {
          const uint32_t max_floats = is_vs ? kVsConstMaxFloats : kPsConstMaxFloats;
          const uint32_t need_floats =
              std::clamp<uint32_t>(shader_entry->const_vec4_count * 4u, 64u, max_floats);
          const uint32_t need_bytes = need_floats * static_cast<uint32_t>(sizeof(float));
          const uint32_t uncompacted_floats = std::clamp<uint32_t>(
              shader_entry->uncompacted_const_vec4_count * 4u, 64u, max_floats);
          const uint32_t uncompacted_bytes =
              uncompacted_floats * static_cast<uint32_t>(sizeof(float));

          const uint32_t effective_src_off =
              (cache_offset_key != UINT32_MAX) ? cache_offset_key : const_offset;

          bool& has_c0 = is_vs ? pass_state.has_vs_c0 : pass_state.has_ps_c0;
          uint64_t& cached_shader_id =
              is_vs ? pass_state.vs_c0_shader_id : pass_state.ps_c0_shader_id;
          uint32_t& cached_src_off =
              is_vs ? pass_state.vs_c0_src_offset : pass_state.ps_c0_src_offset;
          uint32_t& cached_src_cnt =
              is_vs ? pass_state.vs_c0_src_count : pass_state.ps_c0_src_count;
          uint32_t& cached_bytes = is_vs ? pass_state.vs_c0_bytes : pass_state.ps_c0_bytes;
          float* cached_data =
              is_vs ? pass_state.vs_c0_data.data() : pass_state.ps_c0_data.data();

          // O(1) short-circuit before repacking/memcmp when the exact same shader + const_pool
          // slice was just pushed inside this pass.
          if (has_c0 && cached_shader_id == shader_entry->shader_id &&
              cached_src_off == effective_src_off && cached_src_cnt == const_count &&
              cached_bytes == need_bytes) {
            return;
          }

          const float* src_ptr = nullptr;
          uint32_t avail_floats = 0u;
          if (override_ptr != nullptr) {
            src_ptr = override_ptr;
            avail_floats = override_avail_floats;
          } else if (const_count > 0u && const_offset < d3d.const_pool.size()) {
            src_ptr = d3d.const_pool.data() + const_offset;
            avail_floats = static_cast<uint32_t>(
                std::min<size_t>(const_count, d3d.const_pool.size() - const_offset));
          }

          const bool precompacted =
              (const_layout_hash != 0u && const_layout_hash == shader_entry->const_ranges_hash);
          const float* push_ptr = nullptr;
          if (!precompacted && !shader_entry->const_ranges.empty()) {
            PackUniformConstantsFromRanges(src_ptr, avail_floats, shader_entry->const_ranges,
                                           stage_c0_scratch, need_floats);
            push_ptr = stage_c0_scratch;
          } else if (src_ptr != nullptr && avail_floats >= need_floats) {
            push_ptr = src_ptr;
          } else {
            if (src_ptr != nullptr && avail_floats > 0u) {
              std::memcpy(stage_c0_scratch, src_ptr,
                          static_cast<size_t>(avail_floats) * sizeof(float));
            }
            if (avail_floats < need_floats) {
              std::memset(stage_c0_scratch + avail_floats, 0,
                          static_cast<size_t>(need_floats - avail_floats) * sizeof(float));
            }
            push_ptr = stage_c0_scratch;
          }

          if (has_c0 && cached_bytes == need_bytes &&
              std::memcmp(cached_data, push_ptr, need_bytes) == 0) {
            cached_shader_id = shader_entry->shader_id;
            cached_src_off = effective_src_off;
            cached_src_cnt = const_count;
            return;
          }
          if (is_vs) {
            SDL_PushGPUVertexUniformData(cmd, 0u, push_ptr, need_bytes);
          } else {
            SDL_PushGPUFragmentUniformData(cmd, 0u, push_ptr, need_bytes);
          }
          std::memcpy(cached_data, push_ptr, need_bytes);
          cached_shader_id = shader_entry->shader_id;
          cached_src_off = effective_src_off;
          cached_src_cnt = const_count;
          cached_bytes = need_bytes;
          has_c0 = true;
          if (!is_predicted) {
            stats_.pushed_const_bytes += need_bytes;
            stats_.uncompacted_const_bytes += uncompacted_bytes;
          }
        };

        const float* vs_override_ptr = nullptr;
        uint32_t vs_override_avail = 0u;
        uint32_t vs_cache_off_key = UINT32_MAX;
        if (pred_patch != nullptr && entry.index < pred_patch->draw_override_offset.size()) {
          const uint32_t override_off = pred_patch->draw_override_offset[entry.index];
          if (override_off != UINT32_MAX && override_off < pred_patch->patched_const_pool.size()) {
            vs_override_ptr = pred_patch->patched_const_pool.data() + override_off;
            vs_override_avail = static_cast<uint32_t>(std::min<size_t>(
                draw.vs_const_count, pred_patch->patched_const_pool.size() - override_off));
            // Bit 31 tags patched offsets (guaranteed < 0x80000000u) to prevent aliasing real ones.
            vs_cache_off_key = 0x80000000u | override_off;
          }
        }
        push_stage_c0(true, vs_entry, draw.vs_const_offset, draw.vs_const_count,
                      draw.vs_const_layout_hash, vs_override_ptr, vs_override_avail,
                      vs_cache_off_key);
        if (!pass_state.has_vs_meta ||
            std::memcmp(&pass_state.last_vs_meta, &vs_meta, sizeof(vs_meta)) != 0) {
          SDL_PushGPUVertexUniformData(cmd, 1u, &vs_meta, static_cast<Uint32>(sizeof(vs_meta)));
          pass_state.last_vs_meta = vs_meta;
          pass_state.has_vs_meta = true;
        }

        if (!depth_only && ps_entry) {
          // Push PS b0 (sparse-packed or trimmed float4 c[N]) and b1 (PsMeta).
          push_stage_c0(false, ps_entry, draw.ps_const_offset, draw.ps_const_count,
                        draw.ps_const_layout_hash, nullptr, 0u, UINT32_MAX);
          if (!pass_state.has_ps_meta ||
              std::memcmp(&pass_state.last_ps_meta, &ps_meta, sizeof(ps_meta)) != 0) {
            SDL_PushGPUFragmentUniformData(cmd, 1u, &ps_meta, static_cast<Uint32>(sizeof(ps_meta)));
            pass_state.last_ps_meta = ps_meta;
            pass_state.has_ps_meta = true;
          }
        } else {
          pass_state.has_ps_c0 = false;
        }

        if (num_vs_samps > 0u &&
            (!pass_state.has_vs_samplers ||
             !same_tex_samplers(pass_state.vs_samplers.data(), pass_state.vs_samplers_count,
                                vs_samplers.data(), num_vs_samps))) {
          SDL_BindGPUVertexSamplers(pass, 0u, vs_samplers.data(), num_vs_samps);
          pass_state.vs_samplers = vs_samplers;
          pass_state.vs_samplers_count = num_vs_samps;
          pass_state.has_vs_samplers = true;
        }
        if (num_vs_vbs > 0u &&
            (!pass_state.has_vs_storage_bufs ||
             !same_storage_bufs(pass_state.vs_storage_bufs.data(),
                                pass_state.vs_storage_bufs_count, vs_storage_bufs.data(),
                                num_vs_vbs))) {
          SDL_BindGPUVertexStorageBuffers(pass, 0u, vs_storage_bufs.data(), num_vs_vbs);
          pass_state.vs_storage_bufs = vs_storage_bufs;
          pass_state.vs_storage_bufs_count = num_vs_vbs;
          pass_state.has_vs_storage_bufs = true;
        }
        if (!depth_only && num_ps_samps > 0u &&
            (!pass_state.has_ps_samplers ||
             !same_tex_samplers(pass_state.ps_samplers.data(), pass_state.ps_samplers_count,
                                ps_samplers.data(), num_ps_samps))) {
          SDL_BindGPUFragmentSamplers(pass, 0u, ps_samplers.data(), num_ps_samps);
          pass_state.ps_samplers = ps_samplers;
          pass_state.ps_samplers_count = num_ps_samps;
          pass_state.has_ps_samplers = true;
        }

        if (draw.is_indexed) {
          bind_index_buffer(index_buf, index_buf_offset);
          SDL_DrawGPUIndexedPrimitives(pass, draw_count, 1u, first_index, 0, 0u);
        } else {
          SDL_DrawGPUPrimitives(pass, draw_count, 1u, 0u, 0u);
        }
        if (!is_predicted) {
          stats_.draws_3d_executed += 1u;
        }
        if (pass_color && active_rt == main_color_) {
          drew_to_main_color = true;
        }
        break;
      }

      case NativeCmdType::kEvict: {
        // Evictions execute unconditionally after render passes close (even if !cmd broke early).
        break;
      }
    }
  }

  end_pass();
  out_drew_to_main_color = drew_to_main_color;
  out_color_resolves_count = color_resolves_count;
  out_last_full_color_resolve_alias = last_full_color_resolve_alias;
}

Doa4NativeBackend::PresentSource Doa4NativeBackend::ResolvePresentSource() const noexcept {
  if (pred_present_override_.texture != nullptr && pred_present_override_.width > 0u &&
      pred_present_override_.height > 0u) {
    return pred_present_override_;
  }
  PresentSource src{};
  if (!main_color_ || render_w_ == 0u || render_h_ == 0u) {
    return src;
  }
  src.texture = main_color_;
  src.width = render_w_;
  src.height = render_h_;
  src.format = static_cast<int32_t>(kMainColorFormat);
  if (present_alias_addr_ != 0u) {
    if (auto it = rt_aliases_.find(present_alias_addr_);
        it != rt_aliases_.end() && it->second.texture && it->second.width > 0u &&
        it->second.height > 0u) {
      src.texture = it->second.texture;
      src.width = it->second.width;
      src.height = it->second.height;
      src.format = it->second.format;
    }
  }
  return src;
}

bool Doa4NativeBackend::BlitToSwapchain(SDL_GPUCommandBuffer* cmd,
                                        SDL_GPUTexture* swapchain,
                                        uint32_t swap_w,
                                        uint32_t swap_h,
                                        int32_t swap_fmt,
                                        bool letterbox,
                                        NativePostEffect post_effect,
                                        bool xbox_gamma) {
  if (!cmd || !swapchain || swap_w == 0u || swap_h == 0u || stats_.frames_executed == 0u) {
    return false;
  }

  const auto blit_t0 = std::chrono::steady_clock::now();

  const PresentSource src = ResolvePresentSource();
  if (!src.texture || src.width == 0u || src.height == 0u) {
    return false;
  }

  const PresentRect dst =
      ComputePresentRect(static_cast<int32_t>(swap_w), static_cast<int32_t>(swap_h),
                         static_cast<int32_t>(src.width), static_cast<int32_t>(src.height),
                         letterbox);
  if (dst.x < 0 || dst.y < 0 || dst.w <= 0 || dst.h <= 0) {
    return false;
  }

  const bool clear_dst =
      ShouldClearSwapchainOnBlit(static_cast<int32_t>(swap_w), static_cast<int32_t>(swap_h), dst);
  bool presented = false;
  if (ShouldUsePresentShader(post_effect, xbox_gamma)) {
    presented = RenderFxaaPass(cmd, src.texture, src.width, src.height, swapchain, swap_fmt, dst,
                               clear_dst, post_effect, xbox_gamma);
  }
  if (!presented) {
    SDL_GPUBlitInfo blit{};
    blit.source.texture = src.texture;
    blit.source.x = 0u;
    blit.source.y = 0u;
    blit.source.w = src.width;
    blit.source.h = src.height;

    blit.destination.texture = swapchain;
    blit.destination.x = static_cast<uint32_t>(dst.x);
    blit.destination.y = static_cast<uint32_t>(dst.y);
    blit.destination.w = static_cast<uint32_t>(dst.w);
    blit.destination.h = static_cast<uint32_t>(dst.h);

    blit.load_op = clear_dst ? SDL_GPU_LOADOP_CLEAR : SDL_GPU_LOADOP_DONT_CARE;
    blit.clear_color = SDL_FColor{0.0f, 0.0f, 0.0f, 1.0f};
    blit.flip_mode = SDL_FLIP_NONE;
    blit.filter = SDL_GPU_FILTER_LINEAR;
    blit.cycle = false;

    SDL_BlitGPUTexture(cmd, &blit);
  }

  const auto blit_elapsed = std::chrono::duration_cast<std::chrono::microseconds>(
                                std::chrono::steady_clock::now() - blit_t0)
                                .count();
  if (blit_elapsed > 0) {
    stats_.blit_cpu_us_total += static_cast<uint64_t>(blit_elapsed);
  }
  return true;
}

bool Doa4NativeBackend::EnsureCaptureRgba8Texture(uint32_t width, uint32_t height) {
  if (!device_ || width == 0u || height == 0u || width > kMaxOffscreenRtDim ||
      height > kMaxOffscreenRtDim) {
    return false;
  }
  if (capture_rgba8_ && capture_rgba8_w_ == width && capture_rgba8_h_ == height) {
    return true;
  }
  if (capture_rgba8_) {
    SDL_ReleaseGPUTexture(device_, capture_rgba8_);
    capture_rgba8_ = nullptr;
    capture_rgba8_w_ = 0u;
    capture_rgba8_h_ = 0u;
  }
  capture_rgba8_ = CreateTexture2D(
      device_, SDL_GPU_TEXTUREFORMAT_R8G8B8A8_UNORM,
      SDL_GPU_TEXTUREUSAGE_COLOR_TARGET | SDL_GPU_TEXTUREUSAGE_SAMPLER, width, height);
  if (!capture_rgba8_) {
    REXLOG_WARN("[doa4][NATIVE] failed to create capture_rgba8_ {}x{}: {}", width, height,
                SDL_GetError());
    return false;
  }
  capture_rgba8_w_ = width;
  capture_rgba8_h_ = height;
  return true;
}

bool Doa4NativeBackend::EnsureDownloadTransferBuffer(SDL_GPUTransferBuffer** buf,
                                                     uint32_t* cap,
                                                     uint32_t needed_bytes) {
  if (!device_ || !buf || !cap || needed_bytes == 0u) {
    return false;
  }
  if (*buf && *cap >= needed_bytes) {
    return true;
  }
  if (*buf) {
    SDL_ReleaseGPUTransferBuffer(device_, *buf);
    *buf = nullptr;
    *cap = 0u;
  }
  SDL_GPUTransferBufferCreateInfo tb_info{};
  tb_info.usage = SDL_GPU_TRANSFERBUFFERUSAGE_DOWNLOAD;
  tb_info.size = needed_bytes;
  *buf = SDL_CreateGPUTransferBuffer(device_, &tb_info);
  if (!*buf) {
    REXLOG_WARN("[doa4][NATIVE] failed to create download transfer buffer ({} bytes): {}",
                needed_bytes, SDL_GetError());
    return false;
  }
  *cap = needed_bytes;
  return true;
}

bool Doa4NativeBackend::CapturePresentOutput(uint32_t& out_w,
                                             uint32_t& out_h,
                                             std::vector<uint8_t>& out_rgbx,
                                             NativePostEffect post_effect,
                                             bool xbox_gamma) {
  if (!device_ || stats_.frames_executed == 0u) {
    return false;
  }
  const PresentSource src = ResolvePresentSource();
  if (!src.texture || src.width == 0u || src.height == 0u) {
    return false;
  }

  const uint32_t pixels_per_row = AlignUpU32(src.width, 64u);
  const uint64_t row_bytes_u64 = static_cast<uint64_t>(pixels_per_row) * 4ull;
  const uint64_t max_u32 = std::numeric_limits<uint32_t>::max();
  if (row_bytes_u64 == 0ull || row_bytes_u64 > max_u32 ||
      static_cast<uint64_t>(src.height) > max_u32 / row_bytes_u64) {
    return false;
  }
  const uint32_t row_bytes = static_cast<uint32_t>(row_bytes_u64);
  const uint32_t total_bytes =
      static_cast<uint32_t>(row_bytes_u64 * static_cast<uint64_t>(src.height));
  if (total_bytes == 0u) {
    return false;
  }

  const bool use_present_shader = ShouldUsePresentShader(post_effect, xbox_gamma);
  const bool needs_intermediate =
      use_present_shader ||
      (static_cast<SDL_GPUTextureFormat>(src.format) != SDL_GPU_TEXTUREFORMAT_R8G8B8A8_UNORM);
  SDL_GPUTexture* download_tex = src.texture;
  if (needs_intermediate) {
    if (!EnsureCaptureRgba8Texture(src.width, src.height)) {
      return false;
    }
    download_tex = capture_rgba8_;
  }

  if (!EnsureDownloadTransferBuffer(&capture_download_buf_, &capture_download_capacity_,
                                    total_bytes)) {
    return false;
  }

  SDL_GPUCommandBuffer* dl_cmd = SDL_AcquireGPUCommandBuffer(device_);
  if (!dl_cmd) {
    REXLOG_WARN("[doa4][NATIVE] CapturePresentOutput: SDL_AcquireGPUCommandBuffer failed: {}",
                SDL_GetError());
    return false;
  }

  bool gamma_lut_uploaded = false;
  if (needs_intermediate) {
    bool fxaa_rendered = false;
    if (use_present_shader) {
      const PresentRect full_rect{0, 0, static_cast<int32_t>(src.width),
                                  static_cast<int32_t>(src.height)};
      fxaa_rendered = RenderFxaaPass(
          dl_cmd, src.texture, src.width, src.height, capture_rgba8_,
          static_cast<int32_t>(SDL_GPU_TEXTUREFORMAT_R8G8B8A8_UNORM), full_rect,
          /*clear_dst=*/false, post_effect, xbox_gamma, &gamma_lut_uploaded);
    }
    if (!fxaa_rendered) {
      SDL_GPUBlitInfo blit{};
      blit.source.texture = src.texture;
      blit.source.x = 0u;
      blit.source.y = 0u;
      blit.source.w = src.width;
      blit.source.h = src.height;
      blit.destination.texture = capture_rgba8_;
      blit.destination.x = 0u;
      blit.destination.y = 0u;
      blit.destination.w = src.width;
      blit.destination.h = src.height;
      blit.load_op = SDL_GPU_LOADOP_DONT_CARE;
      blit.flip_mode = SDL_FLIP_NONE;
      blit.filter = SDL_GPU_FILTER_NEAREST;
      blit.cycle = false;
      SDL_BlitGPUTexture(dl_cmd, &blit);
    }
  }

  SDL_GPUCopyPass* copy_pass = SDL_BeginGPUCopyPass(dl_cmd);
  if (!copy_pass) {
    REXLOG_WARN("[doa4][NATIVE] CapturePresentOutput: SDL_BeginGPUCopyPass failed: {}",
                SDL_GetError());
    if (gamma_lut_uploaded) {
      std::lock_guard<std::mutex> lock(gamma_lut_mutex_);
      gamma_lut_dirty_ = true;
    }
    SDL_CancelGPUCommandBuffer(dl_cmd);
    return false;
  }

  SDL_GPUTextureRegion src_region{};
  src_region.texture = download_tex;
  src_region.mip_level = 0u;
  src_region.layer = 0u;
  src_region.x = 0u;
  src_region.y = 0u;
  src_region.z = 0u;
  src_region.w = src.width;
  src_region.h = src.height;
  src_region.d = 1u;

  SDL_GPUTextureTransferInfo dst_region{};
  dst_region.transfer_buffer = capture_download_buf_;
  dst_region.offset = 0u;
  dst_region.pixels_per_row = pixels_per_row;
  dst_region.rows_per_layer = src.height;

  SDL_DownloadFromGPUTexture(copy_pass, &src_region, &dst_region);
  SDL_EndGPUCopyPass(copy_pass);

  // SDL_SubmitGPUCommandBufferAndAcquireFence always consumes dl_cmd even if it returns nullptr.
  SDL_GPUFence* fence = SDL_SubmitGPUCommandBufferAndAcquireFence(dl_cmd);
  if (!fence) {
    REXLOG_WARN(
        "[doa4][NATIVE] CapturePresentOutput: SDL_SubmitGPUCommandBufferAndAcquireFence failed: {}",
        SDL_GetError());
    if (gamma_lut_uploaded) {
      std::lock_guard<std::mutex> lock(gamma_lut_mutex_);
      gamma_lut_dirty_ = true;
    }
    return false;
  }

  const bool waited = SDL_WaitForGPUFences(device_, true, &fence, 1u);
  SDL_ReleaseGPUFence(device_, fence);
  if (!waited) {
    REXLOG_WARN("[doa4][NATIVE] CapturePresentOutput: SDL_WaitForGPUFences failed: {}",
                SDL_GetError());
    return false;
  }

  const void* mapped = SDL_MapGPUTransferBuffer(device_, capture_download_buf_, false);
  if (!mapped) {
    REXLOG_WARN("[doa4][NATIVE] CapturePresentOutput: SDL_MapGPUTransferBuffer failed: {}",
                SDL_GetError());
    return false;
  }

  std::vector<uint8_t> frame_data;
  const bool packed = PackRgba8ToRgbx8(static_cast<const uint8_t*>(mapped), row_bytes, src.width,
                                       src.height, frame_data);
  SDL_UnmapGPUTransferBuffer(device_, capture_download_buf_);
  if (!packed) {
    return false;
  }

  out_w = src.width;
  out_h = src.height;
  out_rgbx = std::move(frame_data);
  return true;
}

bool Doa4NativeBackend::ReadbackRtAliasRgba8(uint32_t tex_addr,
                                             uint32_t target_w,
                                             uint32_t target_h,
                                             std::vector<uint8_t>& out_rgba8) {
  if (!device_ || tex_addr == 0u || target_w == 0u || target_h == 0u ||
      target_w > kMaxOffscreenRtDim || target_h > kMaxOffscreenRtDim) {
    return false;
  }
  const auto it = rt_aliases_.find(tex_addr);
  if (it == rt_aliases_.end() || !it->second.texture || it->second.width == 0u ||
      it->second.height == 0u) {
    return false;
  }

  const uint32_t pixels_per_row = AlignUpU32(target_w, 64u);
  const uint64_t pitch_bytes_u64 = static_cast<uint64_t>(pixels_per_row) * 4ull;
  const uint64_t max_u32 = std::numeric_limits<uint32_t>::max();
  if (pitch_bytes_u64 == 0ull || pitch_bytes_u64 > max_u32 ||
      static_cast<uint64_t>(target_h) > max_u32 / pitch_bytes_u64) {
    return false;
  }
  const uint32_t total_bytes =
      static_cast<uint32_t>(pitch_bytes_u64 * static_cast<uint64_t>(target_h));
  const bool needs_blit =
      (it->second.width != target_w) || (it->second.height != target_h) ||
      (static_cast<SDL_GPUTextureFormat>(it->second.format) !=
       SDL_GPU_TEXTUREFORMAT_R8G8B8A8_UNORM);

  SDL_GPUTexture* download_tex = it->second.texture;
  if (needs_blit) {
    if (!EnsureCaptureRgba8Texture(target_w, target_h)) {
      return false;
    }
    download_tex = capture_rgba8_;
  }

  if (!EnsureDownloadTransferBuffer(&capture_download_buf_, &capture_download_capacity_,
                                    total_bytes)) {
    return false;
  }

  SDL_GPUCommandBuffer* dl_cmd = SDL_AcquireGPUCommandBuffer(device_);
  if (!dl_cmd) {
    REXLOG_WARN("[doa4][NATIVE] ReadbackRtAliasRgba8: SDL_AcquireGPUCommandBuffer failed: {}",
                SDL_GetError());
    return false;
  }

  if (needs_blit) {
    SDL_GPUBlitInfo blit{};
    blit.source.texture = it->second.texture;
    blit.source.x = 0u;
    blit.source.y = 0u;
    blit.source.w = it->second.width;
    blit.source.h = it->second.height;
    blit.destination.texture = capture_rgba8_;
    blit.destination.x = 0u;
    blit.destination.y = 0u;
    blit.destination.w = target_w;
    blit.destination.h = target_h;
    blit.load_op = SDL_GPU_LOADOP_DONT_CARE;
    blit.flip_mode = SDL_FLIP_NONE;
    blit.filter = (it->second.width == target_w && it->second.height == target_h)
                      ? SDL_GPU_FILTER_NEAREST
                      : SDL_GPU_FILTER_LINEAR;
    blit.cycle = false;
    SDL_BlitGPUTexture(dl_cmd, &blit);
  }

  SDL_GPUCopyPass* copy_pass = SDL_BeginGPUCopyPass(dl_cmd);
  if (!copy_pass) {
    REXLOG_WARN("[doa4][NATIVE] ReadbackRtAliasRgba8: SDL_BeginGPUCopyPass failed: {}",
                SDL_GetError());
    SDL_CancelGPUCommandBuffer(dl_cmd);
    return false;
  }

  SDL_GPUTextureRegion src_region{};
  src_region.texture = download_tex;
  src_region.mip_level = 0u;
  src_region.layer = 0u;
  src_region.x = 0u;
  src_region.y = 0u;
  src_region.z = 0u;
  src_region.w = target_w;
  src_region.h = target_h;
  src_region.d = 1u;

  SDL_GPUTextureTransferInfo dst_region{};
  dst_region.transfer_buffer = capture_download_buf_;
  dst_region.offset = 0u;
  dst_region.pixels_per_row = pixels_per_row;
  dst_region.rows_per_layer = target_h;

  SDL_DownloadFromGPUTexture(copy_pass, &src_region, &dst_region);
  SDL_EndGPUCopyPass(copy_pass);

  SDL_GPUFence* fence = SDL_SubmitGPUCommandBufferAndAcquireFence(dl_cmd);
  if (!fence) {
    REXLOG_WARN(
        "[doa4][NATIVE] ReadbackRtAliasRgba8: SDL_SubmitGPUCommandBufferAndAcquireFence failed: {}",
        SDL_GetError());
    return false;
  }

  const bool waited = SDL_WaitForGPUFences(device_, true, &fence, 1u);
  SDL_ReleaseGPUFence(device_, fence);
  if (!waited) {
    REXLOG_WARN("[doa4][NATIVE] ReadbackRtAliasRgba8: SDL_WaitForGPUFences failed: {}",
                SDL_GetError());
    return false;
  }

  const void* mapped = SDL_MapGPUTransferBuffer(device_, capture_download_buf_, false);
  if (!mapped) {
    REXLOG_WARN("[doa4][NATIVE] ReadbackRtAliasRgba8: SDL_MapGPUTransferBuffer failed: {}",
                SDL_GetError());
    return false;
  }

  const size_t dst_row_bytes = static_cast<size_t>(target_w) * 4u;
  const size_t src_row_bytes = static_cast<size_t>(pitch_bytes_u64);
  std::vector<uint8_t> rgba(dst_row_bytes * static_cast<size_t>(target_h));
  const auto* src_bytes = static_cast<const uint8_t*>(mapped);
  if (src_row_bytes == dst_row_bytes) {
    std::memcpy(rgba.data(), src_bytes, rgba.size());
  } else {
    for (uint32_t y = 0u; y < target_h; ++y) {
      std::memcpy(rgba.data() + static_cast<size_t>(y) * dst_row_bytes,
                  src_bytes + static_cast<size_t>(y) * src_row_bytes, dst_row_bytes);
    }
  }
  SDL_UnmapGPUTransferBuffer(device_, capture_download_buf_);

  out_rgba8 = std::move(rgba);
  return true;
}

bool Doa4NativeBackend::ReadbackRtAliasR32FBatch(std::span<const uint32_t> tex_addrs,
                                                 std::vector<float>& out_values) {
  constexpr uint32_t kMaxBatchCount = 4096u;
  constexpr uint32_t kR32FSlotStride = 512u;
  if (!device_ || tex_addrs.empty() || tex_addrs.size() > kMaxBatchCount) {
    return false;
  }

  struct SlotEntry {
    size_t out_index = 0u;
    SDL_GPUTexture* texture = nullptr;
  };
  std::vector<SlotEntry> slots;
  slots.reserve(tex_addrs.size());
  for (size_t i = 0u; i < tex_addrs.size(); ++i) {
    const uint32_t addr = tex_addrs[i];
    if (addr == 0u) {
      continue;
    }
    const auto it = rt_aliases_.find(addr);
    if (it != rt_aliases_.end() && it->second.texture && it->second.width >= 1u &&
        it->second.height >= 1u &&
        it->second.format == static_cast<int32_t>(SDL_GPU_TEXTUREFORMAT_R32_FLOAT)) {
      slots.push_back(SlotEntry{i, it->second.texture});
    }
  }
  if (slots.empty()) {
    return false;
  }

  const uint32_t needed_bytes = static_cast<uint32_t>(slots.size()) * kR32FSlotStride;
  if (!EnsureDownloadTransferBuffer(&readback_r32f_buf_, &readback_r32f_capacity_, needed_bytes)) {
    return false;
  }

  SDL_GPUCommandBuffer* dl_cmd = SDL_AcquireGPUCommandBuffer(device_);
  if (!dl_cmd) {
    REXLOG_WARN("[doa4][NATIVE] ReadbackRtAliasR32FBatch: SDL_AcquireGPUCommandBuffer failed: {}",
                SDL_GetError());
    return false;
  }

  SDL_GPUCopyPass* copy_pass = SDL_BeginGPUCopyPass(dl_cmd);
  if (!copy_pass) {
    REXLOG_WARN("[doa4][NATIVE] ReadbackRtAliasR32FBatch: SDL_BeginGPUCopyPass failed: {}",
                SDL_GetError());
    SDL_CancelGPUCommandBuffer(dl_cmd);
    return false;
  }

  for (size_t s = 0u; s < slots.size(); ++s) {
    SDL_GPUTextureRegion src_region{};
    src_region.texture = slots[s].texture;
    src_region.mip_level = 0u;
    src_region.layer = 0u;
    src_region.x = 0u;
    src_region.y = 0u;
    src_region.z = 0u;
    src_region.w = 1u;
    src_region.h = 1u;
    src_region.d = 1u;

    SDL_GPUTextureTransferInfo dst_region{};
    dst_region.transfer_buffer = readback_r32f_buf_;
    dst_region.offset = static_cast<uint32_t>(s) * kR32FSlotStride;
    dst_region.pixels_per_row = 64u;
    dst_region.rows_per_layer = 1u;

    SDL_DownloadFromGPUTexture(copy_pass, &src_region, &dst_region);
  }
  SDL_EndGPUCopyPass(copy_pass);

  SDL_GPUFence* fence = SDL_SubmitGPUCommandBufferAndAcquireFence(dl_cmd);
  if (!fence) {
    REXLOG_WARN(
        "[doa4][NATIVE] ReadbackRtAliasR32FBatch: SDL_SubmitGPUCommandBufferAndAcquireFence "
        "failed: {}",
        SDL_GetError());
    return false;
  }

  const bool waited = SDL_WaitForGPUFences(device_, true, &fence, 1u);
  SDL_ReleaseGPUFence(device_, fence);
  if (!waited) {
    REXLOG_WARN("[doa4][NATIVE] ReadbackRtAliasR32FBatch: SDL_WaitForGPUFences failed: {}",
                SDL_GetError());
    return false;
  }

  const void* mapped = SDL_MapGPUTransferBuffer(device_, readback_r32f_buf_, false);
  if (!mapped) {
    REXLOG_WARN("[doa4][NATIVE] ReadbackRtAliasR32FBatch: SDL_MapGPUTransferBuffer failed: {}",
                SDL_GetError());
    return false;
  }

  std::vector<float> result(tex_addrs.size(), 1.0f);
  const auto* src_bytes = static_cast<const uint8_t*>(mapped);
  for (size_t s = 0u; s < slots.size(); ++s) {
    float val = 1.0f;
    std::memcpy(&val, src_bytes + s * kR32FSlotStride, sizeof(float));
    result[slots[s].out_index] = val;
  }
  SDL_UnmapGPUTransferBuffer(device_, readback_r32f_buf_);

  out_values = std::move(result);
  return true;
}

bool Doa4NativeBackend::ReadbackDepthSampleR32F(uint32_t depth_tex_addr,
                                                float u,
                                                float v,
                                                float& out_depth) {
  constexpr uint32_t kR32FSlotStride = 512u;
  if (!device_ || depth_tex_addr == 0u) {
    return false;
  }

  const CachedTexture* found = nullptr;
  if (auto it = depth_aliases_.find(depth_tex_addr);
      it != depth_aliases_.end() && it->second.texture && it->second.width > 0u &&
      it->second.height > 0u &&
      it->second.format == static_cast<int32_t>(SDL_GPU_TEXTUREFORMAT_R32_FLOAT)) {
    found = &it->second;
  } else if (auto rit = rt_aliases_.find(depth_tex_addr);
             rit != rt_aliases_.end() && rit->second.texture && rit->second.width > 0u &&
             rit->second.height > 0u &&
             rit->second.format == static_cast<int32_t>(SDL_GPU_TEXTUREFORMAT_R32_FLOAT)) {
    found = &rit->second;
  }
  if (!found) {
    return false;
  }

  const float cu = (u >= 0.0f) ? std::min(u, 1.0f) : 0.0f;
  const float cv = (v >= 0.0f) ? std::min(v, 1.0f) : 0.0f;
  const uint32_t px =
      std::min<uint32_t>(static_cast<uint32_t>(cu * static_cast<float>(found->width)),
                         found->width - 1u);
  const uint32_t py =
      std::min<uint32_t>(static_cast<uint32_t>(cv * static_cast<float>(found->height)),
                         found->height - 1u);

  if (!EnsureDownloadTransferBuffer(&readback_r32f_buf_, &readback_r32f_capacity_,
                                    kR32FSlotStride)) {
    return false;
  }

  SDL_GPUCommandBuffer* dl_cmd = SDL_AcquireGPUCommandBuffer(device_);
  if (!dl_cmd) {
    REXLOG_WARN("[doa4][NATIVE] ReadbackDepthSampleR32F: SDL_AcquireGPUCommandBuffer failed: {}",
                SDL_GetError());
    return false;
  }

  SDL_GPUCopyPass* copy_pass = SDL_BeginGPUCopyPass(dl_cmd);
  if (!copy_pass) {
    REXLOG_WARN("[doa4][NATIVE] ReadbackDepthSampleR32F: SDL_BeginGPUCopyPass failed: {}",
                SDL_GetError());
    SDL_CancelGPUCommandBuffer(dl_cmd);
    return false;
  }

  SDL_GPUTextureRegion src_region{};
  src_region.texture = found->texture;
  src_region.mip_level = 0u;
  src_region.layer = 0u;
  src_region.x = px;
  src_region.y = py;
  src_region.z = 0u;
  src_region.w = 1u;
  src_region.h = 1u;
  src_region.d = 1u;

  SDL_GPUTextureTransferInfo dst_region{};
  dst_region.transfer_buffer = readback_r32f_buf_;
  dst_region.offset = 0u;
  dst_region.pixels_per_row = 64u;
  dst_region.rows_per_layer = 1u;

  SDL_DownloadFromGPUTexture(copy_pass, &src_region, &dst_region);
  SDL_EndGPUCopyPass(copy_pass);

  SDL_GPUFence* fence = SDL_SubmitGPUCommandBufferAndAcquireFence(dl_cmd);
  if (!fence) {
    REXLOG_WARN(
        "[doa4][NATIVE] ReadbackDepthSampleR32F: SDL_SubmitGPUCommandBufferAndAcquireFence "
        "failed: {}",
        SDL_GetError());
    return false;
  }

  const bool waited = SDL_WaitForGPUFences(device_, true, &fence, 1u);
  SDL_ReleaseGPUFence(device_, fence);
  if (!waited) {
    REXLOG_WARN("[doa4][NATIVE] ReadbackDepthSampleR32F: SDL_WaitForGPUFences failed: {}",
                SDL_GetError());
    return false;
  }

  const void* mapped = SDL_MapGPUTransferBuffer(device_, readback_r32f_buf_, false);
  if (!mapped) {
    REXLOG_WARN("[doa4][NATIVE] ReadbackDepthSampleR32F: SDL_MapGPUTransferBuffer failed: {}",
                SDL_GetError());
    return false;
  }

  float sample = 1.0f;
  std::memcpy(&sample, mapped, sizeof(float));
  SDL_UnmapGPUTransferBuffer(device_, readback_r32f_buf_);
  out_depth = sample;
  return true;
}

}  // namespace doa4::native_render
