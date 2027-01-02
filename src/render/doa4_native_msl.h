// SPIR-V 1.0 -> Metal Shading Language 2.2 transpiler targeting SDL3 GPU Metal's resource-binding ABI.
// Used both at build time (tools/compile_spirv_shaders.cpp -> doa4_native_shaders_msl.h) and at runtime
// (NativeShaderCache::CompileGlslToMsl) so macOS requires zero external shader-converter dylibs.
// No C++14 digit separators (tools/rollback_patch.py compatibility).
#pragma once

#include <cstddef>
#include <cstdint>
#include <string>
#include <string_view>
#include <vector>

#include "render/doa4_native_ucode_hlsl.h"

namespace doa4::native_render {

// Metal buffer slot reserved by SDL3 GPU (SDL_gpu_metal.m:33 METAL_FIRST_VERTEX_BUFFER_SLOT) for
// [[stage_in]] vertex input buffers. Vertex uniform + storage buffer slots must stay strictly below
// this limit so they never collide with vertex input buffers.
inline constexpr uint32_t kSdlMetalFirstVertexBufferSlot = 14u;

// Validates a Metal Shading Language (MSL) UTF-8 source payload suitable for SDL_GPU_SHADERFORMAT_MSL:
// non-empty, no embedded or trailing NUL bytes, and contains Metal stdlib include + main0 entry point.
// Defined inline so standalone host tests (without SPIRV-Cross linked) can validate MSL cache payloads.
inline bool IsValidMslPayload(const uint8_t* bytes, size_t len) noexcept {
  if (bytes == nullptr || len < 16u) {
    return false;
  }
  const std::string_view text(reinterpret_cast<const char*>(bytes), len);
  if (text.find('\0') != std::string_view::npos) {
    return false;
  }
  if (text.find("#include <metal_stdlib>") == std::string_view::npos) {
    return false;
  }
  if (text.find("main0") == std::string_view::npos) {
    return false;
  }
  return true;
}

// Transpiles a SPIR-V 1.0 module (compiled from GLSL 450 targeting SDL3 GPU Vulkan descriptor sets)
// into Metal Shading Language 2.2 UTF-8 source bytes (without a trailing NUL terminator) matching
// SDL3 GPU Metal's exact binding layout (SDL_gpu_metal.m:2679-2785):
//   - Vertex stage:
//       * Uniform buffers: set=1, binding=b -> [[buffer(b)]]
//       * Sampled textures + samplers: set=0, binding=s -> [[texture(s)]], [[sampler(s)]]
//       * Storage buffers: set=0, binding=tex_slots+j -> [[buffer(ubo_slots + j)]] (< 14)
//   - Fragment stage:
//       * Uniform buffers: set=3, binding=b -> [[buffer(b)]]
//       * Sampled textures + samplers: set=2, binding=s -> [[texture(s)]], [[sampler(s)]]
//       * Storage buffers: set=2, binding=tex_slots+j -> [[buffer(ubo_slots + j)]]
//
// `declared_uniform_buffers` and `declared_samplers` (optional; 0 = infer solely from declared SPIR-V
// resources) provide lower bounds matching SDL_GPUShaderCreateInfo::num_uniform_buffers and
// num_samplers so dead/optimized-out UBOs or samplers never shift storage buffer slots.
bool TranspileSpirvToMsl(const uint8_t* spirv_bytes,
                         size_t spirv_byte_size,
                         XenosShaderStage stage,
                         std::vector<uint8_t>& out_msl,
                         std::string& out_error,
                         uint32_t declared_uniform_buffers = 0u,
                         uint32_t declared_samplers = 0u);

}  // namespace doa4::native_render
