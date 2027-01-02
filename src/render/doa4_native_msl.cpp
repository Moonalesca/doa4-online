// SPIR-V 1.0 -> Metal Shading Language 2.2 transpiler targeting SDL3 GPU Metal's resource-binding ABI.
// No C++14 digit separators (tools/rollback_patch.py compatibility).

#include "render/doa4_native_msl.h"

#include <algorithm>
#include <cstring>
#include <exception>
#include <string>
#include <string_view>
#include <vector>

#ifdef DOA4_HAS_SPIRV_CROSS
#include <spirv_msl.hpp>
#endif

namespace doa4::native_render {
namespace {

constexpr uint32_t kSpirvMagic = 0x07230203u;

bool IsValidSpirvBytes(const uint8_t* bytes, size_t len) noexcept {
  if (bytes == nullptr || len < 20u || (len % 4u) != 0u) {
    return false;
  }
  uint32_t magic = 0u;
  std::memcpy(&magic, bytes, sizeof(magic));
  return magic == kSpirvMagic;
}

}  // namespace

bool TranspileSpirvToMsl(const uint8_t* spirv_bytes,
                         size_t spirv_byte_size,
                         XenosShaderStage stage,
                         std::vector<uint8_t>& out_msl,
                         std::string& out_error,
                         uint32_t declared_uniform_buffers,
                         uint32_t declared_samplers) {
  out_msl.clear();
  out_error.clear();

  if (!IsValidSpirvBytes(spirv_bytes, spirv_byte_size)) {
    out_error = "Invalid SPIR-V payload (must be 4-byte aligned, >= 20 bytes, with valid magic)";
    return false;
  }

#ifdef DOA4_HAS_SPIRV_CROSS
  try {
    const size_t word_count = spirv_byte_size / sizeof(uint32_t);
    std::vector<uint32_t> words(word_count);
    std::memcpy(words.data(), spirv_bytes, spirv_byte_size);

    spirv_cross::CompilerMSL compiler(std::move(words));

    const spv::ExecutionModel expected_model =
        (stage == XenosShaderStage::kVertex) ? spv::ExecutionModelVertex
                                             : spv::ExecutionModelFragment;
    if (compiler.get_execution_model() != expected_model) {
      out_error = "SPIR-V execution model does not match requested shader stage";
      return false;
    }

    // SDL3 Metal, D3D12, and SDL3's negative-height Vulkan viewport all share +Y = UP NDC, so
    // vertex positions must not be Y-flipped.
    spirv_cross::CompilerGLSL::Options common_opts = compiler.get_common_options();
    common_opts.vertex.flip_vert_y = false;
    compiler.set_common_options(common_opts);

    // MSL 2.2 (macOS 10.15+, well within ReXGlue's macOS 13.3 minimum) is required for
    // OpImageQueryLod (calculate_unclamped_lod) used by Xenos kGetTextureComputedLOD.
    spirv_cross::CompilerMSL::Options msl_opts{};
    msl_opts.platform = spirv_cross::CompilerMSL::Options::macOS;
    msl_opts.msl_version = spirv_cross::CompilerMSL::Options::make_msl_version(2, 2);
    msl_opts.enable_decoration_binding = false;
    msl_opts.argument_buffers = false;
    compiler.set_msl_options(msl_opts);

    const uint32_t tex_and_storage_set = (stage == XenosShaderStage::kVertex) ? 0u : 2u;
    const uint32_t uniform_set = (stage == XenosShaderStage::kVertex) ? 1u : 3u;

    // Reflect ALL declared resources (not just active variables) so dead/optimized-out UBOs or
    // samplers never shift storage buffer Metal slot indices out of sync with SDL_gpu_metal.m's
    // NSMakeRange(numUniformBuffers, numStorageBuffers) layout.
    const spirv_cross::ShaderResources resources = compiler.get_shader_resources();

    uint32_t tex_slots = declared_samplers;
    auto bind_texture_like = [&](const spirv_cross::Resource& res, bool with_sampler) -> bool {
      if (!compiler.has_decoration(res.id, spv::DecorationDescriptorSet) ||
          !compiler.has_decoration(res.id, spv::DecorationBinding)) {
        out_error = "SPIR-V texture resource missing descriptor set or binding decoration";
        return false;
      }
      const uint32_t desc_set = compiler.get_decoration(res.id, spv::DecorationDescriptorSet);
      const uint32_t binding = compiler.get_decoration(res.id, spv::DecorationBinding);
      if (desc_set != tex_and_storage_set) {
        out_error = "SPIR-V texture resource descriptor set does not match SDL3 GPU stage ABI";
        return false;
      }
      spirv_cross::MSLResourceBinding rb{};
      rb.stage = expected_model;
      rb.desc_set = desc_set;
      rb.binding = binding;
      rb.count = 1u;
      rb.msl_texture = binding;
      rb.msl_sampler = with_sampler ? binding : 0u;
      compiler.add_msl_resource_binding(rb);
      tex_slots = std::max(tex_slots, binding + 1u);
      return true;
    };

    for (const spirv_cross::Resource& res : resources.sampled_images) {
      if (!bind_texture_like(res, true)) {
        return false;
      }
    }
    for (const spirv_cross::Resource& res : resources.storage_images) {
      if (!bind_texture_like(res, false)) {
        return false;
      }
    }

    uint32_t ubo_slots = declared_uniform_buffers;
    for (const spirv_cross::Resource& res : resources.uniform_buffers) {
      if (!compiler.has_decoration(res.id, spv::DecorationDescriptorSet) ||
          !compiler.has_decoration(res.id, spv::DecorationBinding)) {
        out_error = "SPIR-V uniform buffer missing descriptor set or binding decoration";
        return false;
      }
      const uint32_t desc_set = compiler.get_decoration(res.id, spv::DecorationDescriptorSet);
      const uint32_t binding = compiler.get_decoration(res.id, spv::DecorationBinding);
      if (desc_set != uniform_set) {
        out_error = "SPIR-V uniform buffer descriptor set does not match SDL3 GPU stage ABI";
        return false;
      }
      if (stage == XenosShaderStage::kVertex && binding >= kSdlMetalFirstVertexBufferSlot) {
        out_error = "Vertex uniform buffer slot collides with SDL3 Metal vertex buffer slot 14";
        return false;
      }
      spirv_cross::MSLResourceBinding rb{};
      rb.stage = expected_model;
      rb.desc_set = desc_set;
      rb.binding = binding;
      rb.count = 1u;
      rb.msl_buffer = binding;
      compiler.add_msl_resource_binding(rb);
      ubo_slots = std::max(ubo_slots, binding + 1u);
    }

    for (const spirv_cross::Resource& res : resources.storage_buffers) {
      if (!compiler.has_decoration(res.id, spv::DecorationDescriptorSet) ||
          !compiler.has_decoration(res.id, spv::DecorationBinding)) {
        out_error = "SPIR-V storage buffer missing descriptor set or binding decoration";
        return false;
      }
      const uint32_t desc_set = compiler.get_decoration(res.id, spv::DecorationDescriptorSet);
      const uint32_t binding = compiler.get_decoration(res.id, spv::DecorationBinding);
      if (desc_set != tex_and_storage_set) {
        out_error = "SPIR-V storage buffer descriptor set does not match SDL3 GPU stage ABI";
        return false;
      }
      if (binding < tex_slots) {
        out_error = "SPIR-V storage buffer binding overlaps sampled texture bindings";
        return false;
      }
      const uint32_t msl_buffer = ubo_slots + (binding - tex_slots);
      if (stage == XenosShaderStage::kVertex && msl_buffer >= kSdlMetalFirstVertexBufferSlot) {
        out_error = "Vertex storage buffer slot collides with SDL3 Metal vertex buffer slot 14";
        return false;
      }
      spirv_cross::MSLResourceBinding rb{};
      rb.stage = expected_model;
      rb.desc_set = desc_set;
      rb.binding = binding;
      rb.count = 1u;
      rb.msl_buffer = msl_buffer;
      compiler.add_msl_resource_binding(rb);
    }

    const std::string msl_source = compiler.compile();
    const auto* raw_bytes = reinterpret_cast<const uint8_t*>(msl_source.data());
    if (!IsValidMslPayload(raw_bytes, msl_source.size())) {
      out_error = "SPIRV-Cross emitted invalid or empty MSL payload";
      return false;
    }

    // Store exact UTF-8 bytes without a trailing NUL (SDL_gpu_metal.m uses initWithBytes:length:).
    out_msl.assign(raw_bytes, raw_bytes + msl_source.size());
    return true;
  } catch (const spirv_cross::CompilerError& e) {
    out_error = std::string("SPIRV-Cross MSL compile error: ") + e.what();
    return false;
  } catch (const std::exception& e) {
    out_error = std::string("SPIRV-Cross MSL exception: ") + e.what();
    return false;
  }
#else
  (void)stage;
  (void)declared_uniform_buffers;
  (void)declared_samplers;
  out_error = "SPIR-V to MSL transpilation requires DOA4_HAS_SPIRV_CROSS=1";
  return false;
#endif
}

}  // namespace doa4::native_render
