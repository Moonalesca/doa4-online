// Build-time Tier 1 GLSL 450 -> SPIR-V 1.0 (and optional MSL 2.2) header generator using vendored
// glslang and SPIRV-Cross.
// Emits deterministic C++ headers with uint8_t byte arrays (zero external Vulkan SDK or DXC).

#include "render/doa4_native_msl.h"
#include "render/doa4_native_ucode_hlsl.h"

#include <SPIRV/GlslangToSpv.h>
#include <glslang/Public/ShaderLang.h>

#include <cstdint>
#include <cstdio>
#include <filesystem>
#include <fstream>
#include <memory>
#include <sstream>
#include <string>
#include <string_view>
#include <vector>

namespace {

constexpr uint32_t kSpirvMagic = 0x07230203u;
constexpr size_t kBytesPerLine = 12u;

struct ShaderSpec {
  const char* filename;
  EShLanguage stage;
  const char* spv_symbol;
  const char* msl_symbol;
  uint32_t num_samplers;
  uint32_t num_uniform_buffers;
};

constexpr ShaderSpec kShaders[] = {
    {"blit_2d.vert", EShLangVertex, "kBlit2dVsSpv", "kBlit2dVsMsl", 0u, 1u},
    {"blit_untextured.frag", EShLangFragment, "kBlitUntexturedPsSpv", "kBlitUntexturedPsMsl", 0u, 1u},
    {"blit_textured.frag", EShLangFragment, "kBlitTexturedPsSpv", "kBlitTexturedPsMsl", 2u, 1u},
    {"blit_paletted.frag", EShLangFragment, "kBlitPalettedPsSpv", "kBlitPalettedPsMsl", 2u, 1u},
    {"yuv_video.frag", EShLangFragment, "kYuvVideoPsSpv", "kYuvVideoPsMsl", 3u, 0u},
    {"dummy_depth.frag", EShLangFragment, "kDummyDepthPsSpv", "kDummyDepthPsMsl", 0u, 0u},
    {"depth_resolve.frag", EShLangFragment, "kDepthResolvePsSpv", "kDepthResolvePsMsl", 1u, 0u},
    {"clear_rect.vert", EShLangVertex, "kClearRectVsSpv", "kClearRectVsMsl", 0u, 1u},
    {"clear_rect.frag", EShLangFragment, "kClearRectPsSpv", "kClearRectPsMsl", 0u, 1u},
    {"fxaa_present.frag", EShLangFragment, "kFxaaPresentPsSpv", "kFxaaPresentPsMsl", 2u, 1u},
    {"tier1_blur12.frag", EShLangFragment, "kTier1Blur12PsSpv", "kTier1Blur12PsMsl", 1u, 2u},
    {"tier1_blur4.frag", EShLangFragment, "kTier1Blur4PsSpv", "kTier1Blur4PsMsl", 1u, 2u},
    {"tier1_dof_composite.frag", EShLangFragment, "kTier1DofCompositePsSpv", "kTier1DofCompositePsMsl", 3u, 2u},
    {"tier1_copy_rgba.frag", EShLangFragment, "kTier1CopyRgbaPsSpv", "kTier1CopyRgbaPsMsl", 1u, 2u},
    {"tier1_brightpass.frag", EShLangFragment, "kTier1BrightpassPsSpv", "kTier1BrightpassPsMsl", 1u, 2u},
};

constexpr TBuiltInResource kDefaultBuiltInResource = {
    32,    // maxLights
    6,     // maxClipPlanes
    32,    // maxTextureUnits
    32,    // maxTextureCoords
    64,    // maxVertexAttribs
    4096,  // maxVertexUniformComponents
    64,    // maxVaryingFloats
    32,    // maxVertexTextureImageUnits
    80,    // maxCombinedTextureImageUnits
    32,    // maxTextureImageUnits
    4096,  // maxFragmentUniformComponents
    32,    // maxDrawBuffers
    128,   // maxVertexUniformVectors
    16,    // maxVaryingVectors
    16,    // maxFragmentUniformVectors
    16,    // maxVertexOutputVectors
    16,    // maxFragmentInputVectors
    -8,    // minProgramTexelOffset
    7,     // maxProgramTexelOffset
    8,     // maxClipDistances
    65535, // maxComputeWorkGroupCountX
    65535, // maxComputeWorkGroupCountY
    65535, // maxComputeWorkGroupCountZ
    1024,  // maxComputeWorkGroupSizeX
    1024,  // maxComputeWorkGroupSizeY
    64,    // maxComputeWorkGroupSizeZ
    1024,  // maxComputeUniformComponents
    16,    // maxComputeTextureImageUnits
    8,     // maxComputeImageUniforms
    8,     // maxComputeAtomicCounters
    1,     // maxComputeAtomicCounterBuffers
    64,    // maxVaryingComponents
    64,    // maxVertexOutputComponents
    64,    // maxGeometryInputComponents
    128,   // maxGeometryOutputComponents
    128,   // maxFragmentInputComponents
    8,     // maxImageUnits
    8,     // maxCombinedImageUnitsAndFragmentOutputs
    8,     // maxCombinedShaderOutputResources
    0,     // maxImageSamples
    0,     // maxVertexImageUniforms
    0,     // maxTessControlImageUniforms
    0,     // maxTessEvaluationImageUniforms
    0,     // maxGeometryImageUniforms
    8,     // maxFragmentImageUniforms
    8,     // maxCombinedImageUniforms
    16,    // maxGeometryTextureImageUnits
    256,   // maxGeometryOutputVertices
    1024,  // maxGeometryTotalOutputComponents
    1024,  // maxGeometryUniformComponents
    64,    // maxGeometryVaryingComponents
    128,   // maxTessControlInputComponents
    128,   // maxTessControlOutputComponents
    16,    // maxTessControlTextureImageUnits
    1024,  // maxTessControlUniformComponents
    4096,  // maxTessControlTotalOutputComponents
    128,   // maxTessEvaluationInputComponents
    128,   // maxTessEvaluationOutputComponents
    16,    // maxTessEvaluationTextureImageUnits
    1024,  // maxTessEvaluationUniformComponents
    120,   // maxTessPatchComponents
    32,    // maxPatchVertices
    64,    // maxTessGenLevel
    16,    // maxViewports
    0,     // maxVertexAtomicCounters
    0,     // maxTessControlAtomicCounters
    0,     // maxTessEvaluationAtomicCounters
    0,     // maxGeometryAtomicCounters
    8,     // maxFragmentAtomicCounters
    8,     // maxCombinedAtomicCounters
    1,     // maxAtomicCounterBindings
    0,     // maxVertexAtomicCounterBuffers
    0,     // maxTessControlAtomicCounterBuffers
    0,     // maxTessEvaluationAtomicCounterBuffers
    0,     // maxGeometryAtomicCounterBuffers
    1,     // maxFragmentAtomicCounterBuffers
    1,     // maxCombinedAtomicCounterBuffers
    16384, // maxAtomicCounterBufferSize
    4,     // maxTransformFeedbackBuffers
    64,    // maxTransformFeedbackInterleavedComponents
    8,     // maxCullDistances
    8,     // maxCombinedClipAndCullDistances
    4,     // maxSamples
    256,   // maxMeshOutputVerticesNV
    512,   // maxMeshOutputPrimitivesNV
    32,    // maxMeshWorkGroupSizeX_NV
    1,     // maxMeshWorkGroupSizeY_NV
    1,     // maxMeshWorkGroupSizeZ_NV
    32,    // maxTaskWorkGroupSizeX_NV
    1,     // maxTaskWorkGroupSizeY_NV
    1,     // maxTaskWorkGroupSizeZ_NV
    4,     // maxMeshViewCountNV
    1,     // maxDualSourceDrawBuffersEXT
    {
        1, // nonInductiveForLoops
        1, // whileLoops
        1, // doWhileLoops
        1, // generalUniformIndexing
        1, // generalAttributeMatrixVectorIndexing
        1, // generalVaryingIndexing
        1, // generalSamplerIndexing
        1, // generalVariableIndexing
        1, // generalConstantMatrixVectorIndexing
    },
};

bool ReadTextFile(const std::filesystem::path& path, std::string& out_text) {
  std::ifstream ifs(path, std::ios::binary);
  if (!ifs.is_open()) {
    return false;
  }
  std::ostringstream oss;
  oss << ifs.rdbuf();
  if (!ifs.good() && !ifs.eof()) {
    return false;
  }
  out_text = oss.str();
  return true;
}

class ShaderDirIncluder final : public glslang::TShader::Includer {
 public:
  explicit ShaderDirIncluder(std::filesystem::path root_dir) : root_dir_(std::move(root_dir)) {}

  IncludeResult* includeLocal(const char* header_name,
                              const char* /*includer_name*/,
                              size_t /*inclusion_depth*/) override {
    if (header_name == nullptr || header_name[0] == '\0') {
      return nullptr;
    }
    const std::filesystem::path rel(header_name);
    if (rel.is_absolute()) {
      return nullptr;
    }
    std::error_code ec;
    const std::filesystem::path root_canon = std::filesystem::weakly_canonical(root_dir_, ec);
    if (ec) {
      return nullptr;
    }
    const std::filesystem::path full_canon =
        std::filesystem::weakly_canonical(root_dir_ / rel, ec);
    if (ec) {
      return nullptr;
    }
    const auto rel_check = std::filesystem::relative(full_canon, root_canon, ec);
    if (ec || rel_check.empty() || *rel_check.begin() == "..") {
      return nullptr;
    }
    auto text = std::make_unique<std::string>();
    if (!ReadTextFile(full_canon, *text)) {
      return nullptr;
    }
    const std::string resolved_name = rel_check.generic_string();
    const char* data = text->data();
    const size_t len = text->size();
    return new IncludeResult(resolved_name, data, len, text.release());
  }

  void releaseInclude(IncludeResult* result) override {
    if (result == nullptr) {
      return;
    }
    delete static_cast<std::string*>(result->userData);
    delete result;
  }

 private:
  std::filesystem::path root_dir_;
};

bool CompileShader(const std::filesystem::path& shader_dir,
                   const ShaderSpec& spec,
                   std::vector<uint32_t>& out_words,
                   std::string& out_error) {
  const std::filesystem::path src_path = shader_dir / spec.filename;
  std::string source;
  if (!ReadTextFile(src_path, source)) {
    out_error = "failed to read shader source: " + src_path.string();
    return false;
  }

  const char* src_ptr = source.c_str();
  const int src_len = static_cast<int>(source.size());
  const char* src_name = spec.filename;
  glslang::TShader shader(spec.stage);
  shader.setStringsWithLengthsAndNames(&src_ptr, &src_len, &src_name, 1);
  shader.setEnvInput(glslang::EShSourceGlsl, spec.stage, glslang::EShClientVulkan, 450);
  shader.setEnvClient(glslang::EShClientVulkan, glslang::EShTargetVulkan_1_0);
  shader.setEnvTarget(glslang::EShTargetSpv, glslang::EShTargetSpv_1_0);

  ShaderDirIncluder includer(shader_dir);
  const EShMessages messages = static_cast<EShMessages>(EShMsgSpvRules | EShMsgVulkanRules);
  if (!shader.parse(&kDefaultBuiltInResource, 450, false, messages, includer)) {
    out_error = std::string(spec.filename) + ": glslang parse failed:\n" + shader.getInfoLog();
    return false;
  }

  glslang::TProgram program;
  program.addShader(&shader);
  if (!program.link(messages)) {
    out_error = std::string(spec.filename) + ": glslang link failed:\n" + program.getInfoLog();
    return false;
  }

  const glslang::TIntermediate* intermediate = program.getIntermediate(spec.stage);
  if (intermediate == nullptr) {
    out_error = std::string(spec.filename) + ": glslang produced no stage intermediate";
    return false;
  }

  glslang::SpvOptions spv_options{};
  spv_options.disableOptimizer = true;
  spv_options.optimizeSize = false;
  out_words.clear();
  glslang::GlslangToSpv(*intermediate, out_words, &spv_options);
  if (out_words.size() < 5u || out_words[0] != kSpirvMagic) {
    out_error = std::string(spec.filename) + ": invalid SPIR-V output";
    return false;
  }
  return true;
}

std::vector<uint8_t> WordsToLittleEndianBytes(const std::vector<uint32_t>& words) {
  std::vector<uint8_t> bytes;
  bytes.reserve(words.size() * 4u);
  for (uint32_t w : words) {
    bytes.push_back(static_cast<uint8_t>(w & 0xFFu));
    bytes.push_back(static_cast<uint8_t>((w >> 8u) & 0xFFu));
    bytes.push_back(static_cast<uint8_t>((w >> 16u) & 0xFFu));
    bytes.push_back(static_cast<uint8_t>((w >> 24u) & 0xFFu));
  }
  return bytes;
}

void AppendByteArray(std::string& out,
                     const char* decl_prefix,
                     const char* symbol,
                     const std::vector<uint8_t>& bytes) {
  out += decl_prefix;
  out += symbol;
  out += "[] = {\n";
  char buf[8];
  for (size_t off = 0u; off < bytes.size(); off += kBytesPerLine) {
    out += "   ";
    const size_t end = (off + kBytesPerLine < bytes.size()) ? (off + kBytesPerLine) : bytes.size();
    for (size_t i = off; i < end; ++i) {
      std::snprintf(buf, sizeof(buf), " 0x%02X,", bytes[i]);
      out += buf;
    }
    out += "\n";
  }
  out += "};\n\n";
}

bool WriteIfChanged(const std::filesystem::path& out_path, const std::string& content) {
  std::string existing;
  if (ReadTextFile(out_path, existing) && existing == content) {
    return true;
  }
  std::error_code ec;
  if (out_path.has_parent_path()) {
    std::filesystem::create_directories(out_path.parent_path(), ec);
    if (ec) {
      std::fprintf(stderr, "doa4_glsl_to_spv: failed to create output directory: %s\n",
                   out_path.parent_path().string().c_str());
      return false;
    }
  }
  std::ofstream ofs(out_path, std::ios::binary | std::ios::trunc);
  if (!ofs.is_open()) {
    std::fprintf(stderr, "doa4_glsl_to_spv: failed to open output file: %s\n",
                 out_path.string().c_str());
    return false;
  }
  ofs.write(content.data(), static_cast<std::streamsize>(content.size()));
  return ofs.good();
}

}  // namespace

int main(int argc, char** argv) {
  std::filesystem::path shader_dir;
  std::filesystem::path out_path;
  std::filesystem::path msl_out_path;
  for (int i = 1; i < argc; ++i) {
    const std::string_view arg(argv[i]);
    if (arg == "--shader-dir" && i + 1 < argc) {
      shader_dir = argv[++i];
    } else if (arg == "--out" && i + 1 < argc) {
      out_path = argv[++i];
    } else if (arg == "--msl-out" && i + 1 < argc) {
      msl_out_path = argv[++i];
    } else {
      std::fprintf(stderr, "Usage: %s --shader-dir <dir> --out <header> [--msl-out <msl_header>]\n",
                   argc > 0 ? argv[0] : "doa4_glsl_to_spv");
      return 1;
    }
  }
  if (shader_dir.empty() || out_path.empty()) {
    std::fprintf(stderr, "Usage: %s --shader-dir <dir> --out <header> [--msl-out <msl_header>]\n",
                 argc > 0 ? argv[0] : "doa4_glsl_to_spv");
    return 1;
  }

  glslang::InitializeProcess();
  std::string header =
      "// Generated by tools/compile_spirv_shaders.cpp. Do not edit by hand.\n"
      "#pragma once\n\n"
      "#include <cstdint>\n\n"
      "namespace doa4::native_render::spirv {\n\n";
  std::string msl_header =
      "// Generated by tools/compile_spirv_shaders.cpp. Do not edit by hand.\n"
      "#pragma once\n\n"
      "#include <cstdint>\n\n"
      "namespace doa4::native_render::msl {\n\n";

  bool ok = true;
  for (const ShaderSpec& spec : kShaders) {
    std::vector<uint32_t> words;
    std::string error;
    if (!CompileShader(shader_dir, spec, words, error)) {
      std::fprintf(stderr, "doa4_glsl_to_spv: %s\n", error.c_str());
      ok = false;
      break;
    }
    const std::vector<uint8_t> spv_bytes = WordsToLittleEndianBytes(words);
    AppendByteArray(header, "alignas(4) inline constexpr uint8_t ", spec.spv_symbol, spv_bytes);
    if (!msl_out_path.empty()) {
      const doa4::native_render::XenosShaderStage stage =
          (spec.stage == EShLangVertex) ? doa4::native_render::XenosShaderStage::kVertex
                                        : doa4::native_render::XenosShaderStage::kPixel;
      std::vector<uint8_t> msl_bytes;
      if (!doa4::native_render::TranspileSpirvToMsl(spv_bytes.data(), spv_bytes.size(), stage,
                                                    msl_bytes, error, spec.num_uniform_buffers,
                                                    spec.num_samplers)) {
        std::fprintf(stderr, "doa4_glsl_to_spv: %s: %s\n", spec.filename, error.c_str());
        ok = false;
        break;
      }
      AppendByteArray(msl_header, "inline constexpr uint8_t ", spec.msl_symbol, msl_bytes);
    }
  }
  glslang::FinalizeProcess();

  if (!ok) {
    return 1;
  }
  header += "}  // namespace doa4::native_render::spirv\n";
  if (!WriteIfChanged(out_path, header)) {
    return 1;
  }
  if (!msl_out_path.empty()) {
    msl_header += "}  // namespace doa4::native_render::msl\n";
    if (!WriteIfChanged(msl_out_path, msl_header)) {
      return 1;
    }
  }
  return 0;
}
