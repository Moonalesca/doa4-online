// Guest Xbox 360 shader container/runtime parser, SHA-256 digest, runtime OS
// d3dcompiler_47.dll compiler, and persistent D4SC disk cache for doa4_native Tier 2 shaders.
// No C++14 digit separators are used in this file (tools/rollback_patch.py compatibility).

#include "render/doa4_native_shader_cache.h"

#include <algorithm>
#include <atomic>
#include <chrono>
#include <cstdio>
#include <cstring>
#include <fstream>
#include <functional>
#include <thread>
#include <unordered_set>

#include <rex/memory.h>
#include <rex/xenos/ucode.h>

#include "render/doa4_native_msl.h"

#ifdef DOA4_HAS_GLSLANG
#include <SPIRV/GlslangToSpv.h>
#include <glslang/Public/ShaderLang.h>
#endif

#ifdef _WIN32
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#else
#include <unistd.h>
#endif

namespace doa4::native_render {
namespace {

constexpr uint32_t kMaxMicrocodeBytes = 65536u;
constexpr uint32_t kMaxHeaderBytes = 65536u;
constexpr uint32_t kMinContainerHeaderBytes = 0x18u;
constexpr uint32_t kMaxVertexFetchSlots = 32u;
constexpr uint32_t kDiskCacheMagic = 0x43533444u;  // 'D4SC' little-endian bytes.
constexpr uint32_t kDiskCacheHeaderBytes = 16u;
constexpr uint32_t kMaxDiskCacheFileBytes = 64u * 1024u * 1024u;
constexpr uint32_t kMaxCachedSamplers = 64u;
constexpr uint32_t kMaxCachedVfetchBuffers = 32u;
constexpr uint32_t kMaxCachedSemantics = 64u;
constexpr uint32_t kMaxCachedConstRanges = 256u;

constexpr uint32_t kVariantManifestMagic = 0x4D563444u;  // 'D4VM' little-endian bytes.
constexpr uint32_t kVariantManifestFormatVersion = 1u;
constexpr uint32_t kVariantManifestHeaderBytes = 24u;
constexpr uint32_t kMaxVariantManifestFileBytes = 16u * 1024u * 1024u;
constexpr uint32_t kMaxVariantManifestElements = 32u;
constexpr uint32_t kMaxVariantManifestSemantics = 32u;

constexpr uint32_t kVsObjMicrocodeOff = 0x28u;
constexpr uint32_t kVsObjVfetchCountOff = 0x34u;
constexpr uint32_t kVsObjVfetchDescsOff = 0x38u;
constexpr uint32_t kVsObjOrigVfetchOff = 0xB8u;
constexpr uint32_t kVsObjContainerHdrOff = 0x250u;
constexpr uint32_t kPsObjMicrocodeOff = 0x0Cu;
constexpr uint32_t kPsObjContainerHdrOff = 0x34u;

uint32_t ReadBeU32(const uint8_t* p) noexcept {
  return (static_cast<uint32_t>(p[0]) << 24u) | (static_cast<uint32_t>(p[1]) << 16u) |
         (static_cast<uint32_t>(p[2]) << 8u) | static_cast<uint32_t>(p[3]);
}

uint16_t ReadLeU16(const uint8_t* p) noexcept {
  return static_cast<uint16_t>(static_cast<uint32_t>(p[0]) |
                               (static_cast<uint32_t>(p[1]) << 8u));
}

uint32_t ReadLeU32(const uint8_t* p) noexcept {
  return static_cast<uint32_t>(p[0]) | (static_cast<uint32_t>(p[1]) << 8u) |
         (static_cast<uint32_t>(p[2]) << 16u) | (static_cast<uint32_t>(p[3]) << 24u);
}

void AppendU8(std::vector<uint8_t>& out, uint8_t v) {
  out.push_back(v);
}

void AppendU16Le(std::vector<uint8_t>& out, uint16_t v) {
  out.push_back(static_cast<uint8_t>(v & 0xFFu));
  out.push_back(static_cast<uint8_t>((v >> 8u) & 0xFFu));
}

void AppendU32Le(std::vector<uint8_t>& out, uint32_t v) {
  out.push_back(static_cast<uint8_t>(v & 0xFFu));
  out.push_back(static_cast<uint8_t>((v >> 8u) & 0xFFu));
  out.push_back(static_cast<uint8_t>((v >> 16u) & 0xFFu));
  out.push_back(static_cast<uint8_t>((v >> 24u) & 0xFFu));
}

uint32_t Rotr32(uint32_t x, uint32_t n) noexcept {
  return (x >> n) | (x << (32u - n));
}

// Self-contained RFC 6234 SHA-256 incremental state for key hashing.
struct Sha256State {
  uint32_t h[8] = {0x6A09E667u, 0xBB67AE85u, 0x3C6EF372u, 0xA54FF53Au,
                   0x510E527Fu, 0x9B05688Cu, 0x1F83D9ABu, 0x5BE0CD19u};
  uint8_t block[64]{};
  size_t buffered = 0;
  uint64_t total_bytes = 0;

  void Compress(const uint8_t* chunk) noexcept {
    static constexpr uint32_t kK[64] = {
        0x428A2F98u, 0x71374491u, 0xB5C0FBCFu, 0xE9B5DBA5u, 0x3956C25Bu, 0x59F111F1u, 0x923F82A4u,
        0xAB1C5ED5u, 0xD807AA98u, 0x12835B01u, 0x243185BEu, 0x550C7DC3u, 0x72BE5D74u, 0x80DEB1FEu,
        0x9BDC06A7u, 0xC19BF174u, 0xE49B69C1u, 0xEFBE4786u, 0x0FC19DC6u, 0x240CA1CCu, 0x2DE92C6Fu,
        0x4A7484AAu, 0x5CB0A9DCu, 0x76F988DAu, 0x983E5152u, 0xA831C66Du, 0xB00327C8u, 0xBF597FC7u,
        0xC6E00BF3u, 0xD5A79147u, 0x06CA6351u, 0x14292967u, 0x27B70A85u, 0x2E1B2138u, 0x4D2C6DFCu,
        0x53380D13u, 0x650A7354u, 0x766A0ABBu, 0x81C2C92Eu, 0x92722C85u, 0xA2BFE8A1u, 0xA81A664Bu,
        0xC24B8B70u, 0xC76C51A3u, 0xD192E819u, 0xD6990624u, 0xF40E3585u, 0x106AA070u, 0x19A4C116u,
        0x1E376C08u, 0x2748774Cu, 0x34B0BCB5u, 0x391C0CB3u, 0x4ED8AA4Au, 0x5B9CCA4Fu, 0x682E6FF3u,
        0x748F82EEu, 0x78A5636Fu, 0x84C87814u, 0x8CC70208u, 0x90BEFFFAu, 0xA4506CEBu, 0xBEF9A3F7u,
        0xC67178F2u};

    uint32_t w[64];
    for (uint32_t i = 0u; i < 16u; ++i) {
      w[i] = ReadBeU32(chunk + i * 4u);
    }
    for (uint32_t i = 16u; i < 64u; ++i) {
      const uint32_t s0 = Rotr32(w[i - 15u], 7u) ^ Rotr32(w[i - 15u], 18u) ^ (w[i - 15u] >> 3u);
      const uint32_t s1 = Rotr32(w[i - 2u], 17u) ^ Rotr32(w[i - 2u], 19u) ^ (w[i - 2u] >> 10u);
      w[i] = w[i - 16u] + s0 + w[i - 7u] + s1;
    }

    uint32_t a = h[0];
    uint32_t b = h[1];
    uint32_t c = h[2];
    uint32_t d = h[3];
    uint32_t e = h[4];
    uint32_t f = h[5];
    uint32_t g = h[6];
    uint32_t hh = h[7];
    for (uint32_t i = 0u; i < 64u; ++i) {
      const uint32_t s1 = Rotr32(e, 6u) ^ Rotr32(e, 11u) ^ Rotr32(e, 25u);
      const uint32_t ch = (e & f) ^ ((~e) & g);
      const uint32_t temp1 = hh + s1 + ch + kK[i] + w[i];
      const uint32_t s0 = Rotr32(a, 2u) ^ Rotr32(a, 13u) ^ Rotr32(a, 22u);
      const uint32_t maj = (a & b) ^ (a & c) ^ (b & c);
      const uint32_t temp2 = s0 + maj;
      hh = g;
      g = f;
      f = e;
      e = d + temp1;
      d = c;
      c = b;
      b = a;
      a = temp1 + temp2;
    }
    h[0] += a;
    h[1] += b;
    h[2] += c;
    h[3] += d;
    h[4] += e;
    h[5] += f;
    h[6] += g;
    h[7] += hh;
  }

  void Update(const void* data, size_t len) noexcept {
    if (len == 0u || data == nullptr) {
      return;
    }
    const auto* p = static_cast<const uint8_t*>(data);
    total_bytes += static_cast<uint64_t>(len);
    while (len > 0u) {
      const size_t take = std::min(len, 64u - buffered);
      std::memcpy(block + buffered, p, take);
      buffered += take;
      p += take;
      len -= take;
      if (buffered == 64u) {
        Compress(block);
        buffered = 0u;
      }
    }
  }

  Sha256Digest Finalize() noexcept {
    const uint64_t bits = total_bytes * 8ull;
    block[buffered++] = 0x80u;
    if (buffered > 56u) {
      while (buffered < 64u) {
        block[buffered++] = 0x00u;
      }
      Compress(block);
      buffered = 0u;
    }
    while (buffered < 56u) {
      block[buffered++] = 0x00u;
    }
    for (uint32_t i = 0u; i < 8u; ++i) {
      block[56u + i] = static_cast<uint8_t>((bits >> (56u - i * 8u)) & 0xFFu);
    }
    Compress(block);

    Sha256Digest out;
    for (uint32_t i = 0u; i < 8u; ++i) {
      out.bytes[i * 4u + 0u] = static_cast<uint8_t>((h[i] >> 24u) & 0xFFu);
      out.bytes[i * 4u + 1u] = static_cast<uint8_t>((h[i] >> 16u) & 0xFFu);
      out.bytes[i * 4u + 2u] = static_cast<uint8_t>((h[i] >> 8u) & 0xFFu);
      out.bytes[i * 4u + 3u] = static_cast<uint8_t>(h[i] & 0xFFu);
    }
    return out;
  }
};

uint32_t ComputeCrc32(const uint8_t* data, size_t len, uint32_t seed = 0xFFFFFFFFu) noexcept {
  uint32_t crc = seed;
  for (size_t i = 0u; i < len; ++i) {
    crc ^= static_cast<uint32_t>(data[i]);
    for (uint32_t b = 0u; b < 8u; ++b) {
      const uint32_t mask = 0u - (crc & 1u);
      crc = (crc >> 1u) ^ (0xEDB88320u & mask);
    }
  }
  return crc;
}

uint32_t FinalizeCrc32(uint32_t state) noexcept {
  return ~state;
}

bool ValidateMicrocodeSize(uint32_t microcode_size) noexcept {
  return microcode_size != 0u && microcode_size <= kMaxMicrocodeBytes &&
         (microcode_size % 12u) == 0u;
}

// Parses big-endian Xbox 360 progHdr starting at hdr_base + prog_hdr_off, bounded by hdr_limit.
bool ParseProgramHeader(const uint8_t* hdr_base,
                        uint32_t hdr_limit,
                        uint32_t prog_hdr_off,
                        XenosShaderStage stage,
                        uint32_t instr_count,
                        bool extract_vfetch_table,
                        ParsedGuestShader* result) {
  if ((prog_hdr_off & 3u) != 0u || prog_hdr_off < kMinContainerHeaderBytes ||
      prog_hdr_off > hdr_limit) {
    return false;
  }
  const uint64_t avail = static_cast<uint64_t>(hdr_limit) - static_cast<uint64_t>(prog_hdr_off);
  const uint8_t* ph = hdr_base + prog_hdr_off;

  if (stage == XenosShaderStage::kVertex) {
    if (avail < 0x28ull) {
      return false;
    }
    const uint32_t io_summary = ReadBeU32(ph + 0x10u);
    const uint32_t io_count = (io_summary >> 5u) & 0x1Fu;
    const uint32_t v_in_count = ReadBeU32(ph + 0x18u);
    const uint32_t v_fetch_count = ReadBeU32(ph + 0x1Cu);
    if (v_fetch_count > kMaxVertexFetchSlots) {
      return false;
    }
    const uint64_t table_bytes = (static_cast<uint64_t>(v_in_count) +
                                  static_cast<uint64_t>(v_fetch_count) +
                                  static_cast<uint64_t>(io_count)) *
                                 4ull;
    if (0x28ull + table_bytes > avail) {
      return false;
    }

    result->stage = XenosShaderStage::kVertex;
    result->sq_program_cntl = ReadBeU32(ph + 0x00u);
    result->sq_context_misc = ReadBeU32(ph + 0x04u);
    result->sq_interpolator_cntl = 0u;
    result->no_remap = (io_summary & 0x40000u) != 0u;

    const uint8_t* vf_ptr = ph + 0x28u + static_cast<size_t>(v_in_count) * 4u;
    if (extract_vfetch_table) {
      result->vfetch_patches.clear();
      result->vfetch_patches.reserve(v_fetch_count);
      for (uint32_t i = 0u; i < v_fetch_count; ++i) {
        const uint32_t word = ReadBeU32(vf_ptr + i * 4u);
        const uint16_t instr_index = static_cast<uint16_t>(word & 0xFFFu);
        if (instr_index >= instr_count) {
          return false;
        }
        XenosVfetchPatchSlot slot;
        slot.instr_index = instr_index;
        slot.usage = static_cast<uint8_t>((word >> 12u) & 0xFu);
        slot.usage_index = static_cast<uint8_t>((word >> 16u) & 0xFu);
        const size_t dw_off = static_cast<size_t>(instr_index) * 3u;
        slot.orig_dwords[0] = result->host_ucode_dwords[dw_off + 0u];
        slot.orig_dwords[1] = result->host_ucode_dwords[dw_off + 1u];
        slot.orig_dwords[2] = result->host_ucode_dwords[dw_off + 2u];
        result->vfetch_patches.push_back(slot);
      }
    }

    const uint8_t* out_ptr = vf_ptr + static_cast<size_t>(v_fetch_count) * 4u;
    result->interpolators.clear();
    result->interpolators.reserve(io_count);
    for (uint32_t i = 0u; i < io_count; ++i) {
      const uint32_t word = ReadBeU32(out_ptr + i * 4u);
      XenosInterpolatorBinding b;
      b.semantic_id = static_cast<uint8_t>(word & 0xFFu);
      b.reg_index = static_cast<uint8_t>((word >> 8u) & 0xFu);
      b.comp_mask = static_cast<uint8_t>((word >> 12u) & 0xFu);
      result->interpolators.push_back(b);
    }
    return true;
  }

  // Pixel shader progHdr.
  if (avail < 0x20ull) {
    return false;
  }
  const uint32_t io_summary = ReadBeU32(ph + 0x10u);
  const uint32_t io_count = (io_summary >> 5u) & 0x1Fu;
  if (0x20ull + static_cast<uint64_t>(io_count) * 4ull > avail) {
    return false;
  }
  result->stage = XenosShaderStage::kPixel;
  result->sq_program_cntl = ReadBeU32(ph + 0x00u);
  result->sq_context_misc = ReadBeU32(ph + 0x04u);
  result->sq_interpolator_cntl = ReadBeU32(ph + 0x18u);
  result->no_remap = (io_summary & 0x20000u) != 0u;
  result->vfetch_patches.clear();

  const uint8_t* in_ptr = ph + 0x20u;
  result->interpolators.clear();
  result->interpolators.reserve(io_count);
  for (uint32_t i = 0u; i < io_count; ++i) {
    const uint32_t word = ReadBeU32(in_ptr + i * 4u);
    XenosInterpolatorBinding b;
    b.semantic_id = static_cast<uint8_t>(word & 0xFFu);
    b.reg_index = static_cast<uint8_t>((word >> 8u) & 0xFu);
    b.comp_mask = static_cast<uint8_t>((word >> 12u) & 0xFu);
    result->interpolators.push_back(b);
  }
  return true;
}

uint32_t ComputeCfPairBound(const std::vector<uint32_t>& host_ucode_dwords) noexcept {
  using rex::xenos::ucode::ControlFlowOpcode;
  const uint32_t total_triples = static_cast<uint32_t>(host_ucode_dwords.size() / 3u);
  uint32_t bound = total_triples;
  for (uint32_t i = 0u; i < bound; ++i) {
    rex::xenos::ucode::ControlFlowInstruction ab[2]{};
    rex::xenos::ucode::UnpackControlFlowInstructions(
        host_ucode_dwords.data() + static_cast<size_t>(i) * 3u, ab);
    for (uint32_t j = 0u; j < 2u; ++j) {
      const ControlFlowOpcode op = ab[j].GetOpcode();
      if (!rex::xenos::ucode::IsControlFlowOpcodeExec(op)) {
        continue;
      }
      uint32_t exec_addr = 0u;
      uint32_t exec_count = 0u;
      if (op == ControlFlowOpcode::kExec || op == ControlFlowOpcode::kExecEnd) {
        exec_addr = ab[j].exec.GetAddress();
        exec_count = ab[j].exec.GetCount();
      } else if (op == ControlFlowOpcode::kCondExecPred ||
                 op == ControlFlowOpcode::kCondExecPredEnd) {
        exec_addr = ab[j].cond_exec_pred.GetAddress();
        exec_count = ab[j].cond_exec_pred.GetCount();
      } else {
        exec_addr = ab[j].cond_exec.GetAddress();
        exec_count = ab[j].cond_exec.GetCount();
      }
      if (exec_count > 0u) {
        bound = std::min(bound, exec_addr);
      }
    }
  }
  return bound;
}

bool IsValidSpirvPayload(const uint8_t* bytes, size_t len) noexcept {
  return bytes != nullptr && len >= 20u && (len % 4u) == 0u && bytes[0] == 0x03u &&
         bytes[1] == 0x02u && bytes[2] == 0x23u && bytes[3] == 0x07u;
}

bool IsValidShaderPayload(const uint8_t* bytes, size_t len, ShaderFormatKind format) noexcept {
  if (format == ShaderFormatKind::kDxbc) {
    return bytes != nullptr && len >= 4u && std::memcmp(bytes, "DXBC", 4u) == 0;
  }
  if (format == ShaderFormatKind::kSpirv) {
    return IsValidSpirvPayload(bytes, len);
  }
  if (format == ShaderFormatKind::kMsl) {
    return IsValidMslPayload(bytes, len);
  }
  return false;
}

#ifdef DOA4_HAS_GLSLANG
constexpr TBuiltInResource kGlslangBuiltInResource = {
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
#endif

bool LoadFromDiskCache(const std::filesystem::path& path,
                       XenosShaderStage expected_stage,
                       ShaderFormatKind expected_format,
                       CompiledTier2Shader* out) {
  if (expected_format != ShaderFormatKind::kDxbc &&
      expected_format != ShaderFormatKind::kSpirv &&
      expected_format != ShaderFormatKind::kMsl) {
    return false;
  }
  std::error_code ec;
  const uint64_t fsize = std::filesystem::file_size(path, ec);
  if (ec || fsize < kDiskCacheHeaderBytes || fsize > kMaxDiskCacheFileBytes) {
    return false;
  }

  std::ifstream ifs(path, std::ios::binary);
  if (!ifs.is_open()) {
    return false;
  }
  std::vector<uint8_t> raw(static_cast<size_t>(fsize));
  if (!ifs.read(reinterpret_cast<char*>(raw.data()), static_cast<std::streamsize>(fsize))) {
    return false;
  }

  const uint32_t magic = ReadLeU32(raw.data() + 0u);
  const uint32_t version = ReadLeU32(raw.data() + 4u);
  const uint32_t payload_size = ReadLeU32(raw.data() + 8u);
  const uint32_t stored_crc = ReadLeU32(raw.data() + 12u);
  if (magic != kDiskCacheMagic || version != kTranslatorVersion ||
      static_cast<uint64_t>(kDiskCacheHeaderBytes) + static_cast<uint64_t>(payload_size) != fsize) {
    return false;
  }

  uint32_t crc_state = ComputeCrc32(raw.data(), 12u);
  crc_state = ComputeCrc32(raw.data() + kDiskCacheHeaderBytes, payload_size, crc_state);
  if (FinalizeCrc32(crc_state) != stored_crc) {
    return false;
  }

  const uint8_t* p = raw.data() + kDiskCacheHeaderBytes;
  const uint8_t* const end = p + payload_size;
  auto need = [&](size_t n) noexcept { return static_cast<size_t>(end - p) >= n; };
  auto read_u8 = [&](uint8_t& v) noexcept {
    if (!need(1u)) return false;
    v = *p++;
    return true;
  };
  auto read_u16 = [&](uint16_t& v) noexcept {
    if (!need(2u)) return false;
    v = ReadLeU16(p);
    p += 2u;
    return true;
  };
  auto read_u32 = [&](uint32_t& v) noexcept {
    if (!need(4u)) return false;
    v = ReadLeU32(p);
    p += 4u;
    return true;
  };

  CompiledTier2Shader loaded;
  uint8_t stage_byte = 0u;
  uint8_t writes_depth = 0u;
  uint8_t uses_discard = 0u;
  uint8_t uses_param_gen = 0u;
  uint8_t reserved[3]{};
  if (!read_u8(stage_byte) || !read_u8(writes_depth) || !read_u8(uses_discard) ||
      !read_u8(uses_param_gen) || !read_u8(loaded.param_gen_pos) || !read_u8(reserved[0]) ||
      !read_u8(reserved[1]) || !read_u8(reserved[2])) {
    return false;
  }
  if (stage_byte != static_cast<uint8_t>(expected_stage)) {
    return false;
  }
  loaded.writes_depth = (writes_depth != 0u);
  loaded.uses_discard = (uses_discard != 0u);
  loaded.uses_param_gen = (uses_param_gen != 0u);

  if (!read_u32(loaded.num_samplers) || !read_u32(loaded.num_storage_buffers) ||
      !read_u32(loaded.num_uniform_buffers)) {
    return false;
  }

  uint32_t sampler_count = 0u;
  if (!read_u32(sampler_count) || sampler_count > kMaxCachedSamplers) {
    return false;
  }
  loaded.samplers.reserve(sampler_count);
  for (uint32_t i = 0u; i < sampler_count; ++i) {
    XenosUsedSamplerBinding b;
    if (!read_u8(b.guest_slot) || !read_u8(b.host_register) || !read_u8(b.dimension)) {
      return false;
    }
    loaded.samplers.push_back(b);
  }

  uint32_t vfetch_count = 0u;
  if (!read_u32(vfetch_count) || vfetch_count > kMaxCachedVfetchBuffers) {
    return false;
  }
  loaded.vfetch_buffers.reserve(vfetch_count);
  for (uint32_t i = 0u; i < vfetch_count; ++i) {
    XenosUsedVfetchBinding b;
    if (!read_u8(b.vf_slot) || !read_u8(b.host_register)) {
      return false;
    }
    loaded.vfetch_buffers.push_back(b);
  }

  uint32_t sem_count = 0u;
  if (!read_u32(sem_count) || sem_count > kMaxCachedSemantics || !need(sem_count)) {
    return false;
  }
  loaded.semantic_ids.assign(p, p + sem_count);
  p += sem_count;

  uint32_t const_range_count = 0u;
  if (!read_u32(const_range_count) || const_range_count > kMaxCachedConstRanges) {
    return false;
  }
  loaded.const_ranges.reserve(const_range_count);
  uint32_t const_range_vec4_sum = 0u;
  for (uint32_t i = 0u; i < const_range_count; ++i) {
    XenosConstSlotRange r;
    if (!read_u16(r.guest_start) || !read_u16(r.count)) {
      return false;
    }
    if (r.count == 0u ||
        static_cast<uint32_t>(r.guest_start) + static_cast<uint32_t>(r.count) > 256u) {
      return false;
    }
    const_range_vec4_sum += static_cast<uint32_t>(r.count);
    if (const_range_vec4_sum > 256u) {
      return false;
    }
    loaded.const_ranges.push_back(r);
  }

  uint32_t bytecode_size = 0u;
  if (!read_u32(bytecode_size) || !need(bytecode_size) ||
      !IsValidShaderPayload(p, bytecode_size, expected_format)) {
    return false;
  }
  loaded.dxbc.assign(p, p + bytecode_size);
  p += bytecode_size;
  if (p != end) {
    return false;
  }

  loaded.ok = true;
  loaded.from_disk_cache = true;
  loaded.stage = expected_stage;
  loaded.format = expected_format;
  *out = std::move(loaded);
  return true;
}

bool WriteFileAtomic(const std::filesystem::path& final_path,
                     const std::vector<uint8_t>& file_bytes) {
  static std::atomic<uint64_t> s_tmp_seq{0};
#ifdef _WIN32
  const unsigned long pid = static_cast<unsigned long>(GetCurrentProcessId());
#else
  const unsigned long pid = static_cast<unsigned long>(getpid());
#endif
  const uint64_t seq = s_tmp_seq.fetch_add(1u, std::memory_order_relaxed);
  char tmp_name[48];
  std::snprintf(tmp_name, sizeof(tmp_name), ".tmp.%lx.%llx", pid,
                static_cast<unsigned long long>(seq));
  const std::filesystem::path tmp_path = final_path.parent_path().empty()
                                             ? std::filesystem::path(tmp_name)
                                             : (final_path.parent_path() / tmp_name);

  std::error_code ec;
  {
    std::ofstream ofs(tmp_path, std::ios::binary | std::ios::trunc);
    if (!ofs.is_open()) {
      return false;
    }
    if (!file_bytes.empty()) {
      ofs.write(reinterpret_cast<const char*>(file_bytes.data()),
                static_cast<std::streamsize>(file_bytes.size()));
    }
    ofs.flush();
    if (!ofs.good()) {
      ofs.close();
      std::filesystem::remove(tmp_path, ec);
      return false;
    }
  }
  std::filesystem::rename(tmp_path, final_path, ec);
  if (ec) {
    std::error_code rm_ec;
    std::filesystem::remove(tmp_path, rm_ec);
    return false;
  }
  return true;
}

bool CanonicalizeVariantEntry(const ShaderVariantManifestEntry& in,
                              ShaderVariantManifestEntry& out) {
  ShaderVariantManifestEntry norm{};
  norm.ucode_hash = in.ucode_hash;
  norm.has_decl = in.has_decl;
  if (in.has_decl) {
    if (in.decl.element_count > kMaxVariantManifestElements) {
      return false;
    }
    norm.decl.element_count = in.decl.element_count;
    for (uint32_t i = 0u; i < in.decl.element_count; ++i) {
      norm.decl.elements[i] = in.decl.elements[i];
    }
    std::memcpy(norm.decl.stream_strides_dwords, in.decl.stream_strides_dwords,
                sizeof(norm.decl.stream_strides_dwords));
  }
  norm.force_positional_interp = in.force_positional_interp;
  norm.filter_vs_to_ps_semantics = in.filter_vs_to_ps_semantics;
  if (in.filter_vs_to_ps_semantics) {
    norm.ps_required_semantics = in.ps_required_semantics;
    std::sort(norm.ps_required_semantics.begin(), norm.ps_required_semantics.end());
    norm.ps_required_semantics.erase(
        std::unique(norm.ps_required_semantics.begin(), norm.ps_required_semantics.end()),
        norm.ps_required_semantics.end());
    if (norm.ps_required_semantics.size() > kMaxVariantManifestSemantics) {
      return false;
    }
  }
  out = std::move(norm);
  return true;
}

struct VariantManifestEntryHash {
  size_t operator()(const ShaderVariantManifestEntry& e) const noexcept {
    uint64_t h = 0xCBF29CE484222325ULL;
    auto mix_u8 = [&h](uint8_t b) noexcept {
      h ^= static_cast<uint64_t>(b);
      h *= 0x100000001B3ULL;
    };
    auto mix_u64 = [&mix_u8](uint64_t v) noexcept {
      for (uint32_t i = 0u; i < 8u; ++i) {
        mix_u8(static_cast<uint8_t>((v >> (i * 8u)) & 0xFFu));
      }
    };
    mix_u64(e.ucode_hash.Low64());
    mix_u8(static_cast<uint8_t>((e.has_decl ? 1u : 0u) |
                                (e.force_positional_interp ? 2u : 0u) |
                                (e.filter_vs_to_ps_semantics ? 4u : 0u)));
    if (e.has_decl) {
      mix_u64(e.decl.ComputeHash());
    }
    mix_u8(static_cast<uint8_t>(e.ps_required_semantics.size()));
    for (uint8_t sem : e.ps_required_semantics) {
      mix_u8(sem);
    }
    return static_cast<size_t>(h);
  }
};

void SaveToDiskCacheAtomic(const std::filesystem::path& final_path,
                           XenosShaderStage stage,
                           const CompiledTier2Shader& shader) {
  std::vector<uint8_t> payload;
  payload.reserve(64u + shader.samplers.size() * 3u + shader.vfetch_buffers.size() * 2u +
                  shader.semantic_ids.size() + shader.const_ranges.size() * 4u +
                  shader.dxbc.size());

  AppendU8(payload, static_cast<uint8_t>(stage));
  AppendU8(payload, shader.writes_depth ? 1u : 0u);
  AppendU8(payload, shader.uses_discard ? 1u : 0u);
  AppendU8(payload, shader.uses_param_gen ? 1u : 0u);
  AppendU8(payload, shader.param_gen_pos);
  AppendU8(payload, 0u);
  AppendU8(payload, 0u);
  AppendU8(payload, 0u);

  AppendU32Le(payload, shader.num_samplers);
  AppendU32Le(payload, shader.num_storage_buffers);
  AppendU32Le(payload, shader.num_uniform_buffers);

  AppendU32Le(payload, static_cast<uint32_t>(shader.samplers.size()));
  for (const XenosUsedSamplerBinding& b : shader.samplers) {
    AppendU8(payload, b.guest_slot);
    AppendU8(payload, b.host_register);
    AppendU8(payload, b.dimension);
  }

  AppendU32Le(payload, static_cast<uint32_t>(shader.vfetch_buffers.size()));
  for (const XenosUsedVfetchBinding& b : shader.vfetch_buffers) {
    AppendU8(payload, b.vf_slot);
    AppendU8(payload, b.host_register);
  }

  AppendU32Le(payload, static_cast<uint32_t>(shader.semantic_ids.size()));
  payload.insert(payload.end(), shader.semantic_ids.begin(), shader.semantic_ids.end());

  AppendU32Le(payload, static_cast<uint32_t>(shader.const_ranges.size()));
  for (const XenosConstSlotRange& r : shader.const_ranges) {
    AppendU16Le(payload, r.guest_start);
    AppendU16Le(payload, r.count);
  }

  AppendU32Le(payload, static_cast<uint32_t>(shader.dxbc.size()));
  payload.insert(payload.end(), shader.dxbc.begin(), shader.dxbc.end());

  std::vector<uint8_t> file_bytes;
  file_bytes.reserve(kDiskCacheHeaderBytes + payload.size());
  AppendU32Le(file_bytes, kDiskCacheMagic);
  AppendU32Le(file_bytes, kTranslatorVersion);
  AppendU32Le(file_bytes, static_cast<uint32_t>(payload.size()));
  const uint32_t crc_hdr = ComputeCrc32(file_bytes.data(), 12u);
  const uint32_t crc = FinalizeCrc32(ComputeCrc32(payload.data(), payload.size(), crc_hdr));
  AppendU32Le(file_bytes, crc);
  file_bytes.insert(file_bytes.end(), payload.begin(), payload.end());

  (void)WriteFileAtomic(final_path, file_bytes);
}

#ifdef _WIN32
struct D3dBlobVtbl;
struct D3dBlob {
  D3dBlobVtbl* vtbl;
};
struct D3dBlobVtbl {
  HRESULT(STDMETHODCALLTYPE* QueryInterface)(D3dBlob*, const GUID*, void**);
  ULONG(STDMETHODCALLTYPE* AddRef)(D3dBlob*);
  ULONG(STDMETHODCALLTYPE* Release)(D3dBlob*);
  void*(STDMETHODCALLTYPE* GetBufferPointer)(D3dBlob*);
  SIZE_T(STDMETHODCALLTYPE* GetBufferSize)(D3dBlob*);
};
using PFN_D3DCompile = HRESULT(WINAPI*)(LPCVOID src_data,
                                        SIZE_T src_data_size,
                                        LPCSTR source_name,
                                        const void* defines,
                                        void* include,
                                        LPCSTR entrypoint,
                                        LPCSTR target,
                                        UINT flags1,
                                        UINT flags2,
                                        D3dBlob** code,
                                        D3dBlob** error_msgs);

// D3DCOMPILE_* flags from Windows SDK d3dcompiler.h:
// LEVEL1 (0u) is the default FXC optimization level for tiny shaders (< 2 KiB HLSL).
// SKIP_OPTIMIZATION (1u << 2u) skips FXC's quadratic global SSA/CSE passes on mid-size and large
// translated shaders (>= 2 KiB HLSL) and irreducible CF state machines (cutting cold compile
// stalls down to single-digit / tens of milliseconds while the GPU driver's D3D12 PSO compiler
// optimizes DXBC into native ISA);
// LEVEL0 (1u << 14u) serves as an automatic fallback if SKIP_OPTIMIZATION fails.
constexpr UINT kD3dCompileSkipOptimization = 1u << 2u;
constexpr UINT kD3dCompileOptimizationLevel0 = 1u << 14u;
constexpr UINT kD3dCompileOptimizationLevel1 = 0u;

PFN_D3DCompile LoadOsD3dCompile() noexcept {
  static std::once_flag s_once;
  static PFN_D3DCompile s_fn = nullptr;
  std::call_once(s_once, []() noexcept {
    HMODULE dll = LoadLibraryA("d3dcompiler_47.dll");
    if (dll != nullptr) {
      s_fn = reinterpret_cast<PFN_D3DCompile>(GetProcAddress(dll, "D3DCompile"));
    }
  });
  return s_fn;
}
#endif

constexpr size_t kFastCompileHlslBytesThreshold = 2048u;

struct ScopedUsAccumulator {
  std::atomic<uint64_t>& target;
  std::chrono::steady_clock::time_point t0 = std::chrono::steady_clock::now();

  ~ScopedUsAccumulator() noexcept {
    const auto elapsed = std::chrono::duration_cast<std::chrono::microseconds>(
                             std::chrono::steady_clock::now() - t0)
                             .count();
    if (elapsed > 0) {
      target.fetch_add(static_cast<uint64_t>(elapsed), std::memory_order_relaxed);
    }
  }
};

#ifdef DOA4_HAS_GLSLANG
void EnsureGlslangInitialized() {
  static std::once_flag s_glslang_init_once;
  std::call_once(s_glslang_init_once, []() { glslang::InitializeProcess(); });
}
#endif

}  // namespace

uint64_t Sha256Digest::Low64() const noexcept {
  uint64_t v = 0u;
  for (uint32_t i = 0u; i < 8u; ++i) {
    v |= static_cast<uint64_t>(bytes[i]) << (i * 8u);
  }
  return v;
}

std::string Sha256Digest::Hex() const {
  static constexpr char kHex[] = "0123456789abcdef";
  std::string out;
  out.resize(64u);
  for (size_t i = 0u; i < 32u; ++i) {
    out[i * 2u + 0u] = kHex[(bytes[i] >> 4u) & 0xFu];
    out[i * 2u + 1u] = kHex[bytes[i] & 0xFu];
  }
  return out;
}

Sha256Digest ComputeSha256(const void* data, size_t len) noexcept {
  Sha256State state;
  state.Update(data, len);
  return state.Finalize();
}

Sha256Digest ComputeVariantKey(const ParsedGuestShader& shader,
                               const GuestVertexDeclKey* decl,
                               uint8_t override_stream0_stride_dwords,
                               bool force_positional_interp,
                               bool filter_vs_to_ps_semantics,
                               const std::vector<uint8_t>& ps_req_sorted,
                               bool enable_alpha_test) noexcept {
  std::vector<uint8_t> buf;
  buf.reserve(256u + shader.interpolators.size() * 3u + shader.vfetch_patches.size() * 16u +
              ps_req_sorted.size());

  const bool filter_vs =
      (shader.stage == XenosShaderStage::kVertex) && filter_vs_to_ps_semantics;

  AppendU32Le(buf, kTranslatorVersion);
  AppendU8(buf, static_cast<uint8_t>(shader.stage));
  AppendU8(buf, shader.no_remap ? 1u : 0u);
  AppendU8(buf, force_positional_interp ? 1u : 0u);
  AppendU8(buf, override_stream0_stride_dwords);
  AppendU8(buf, (shader.stage == XenosShaderStage::kPixel && enable_alpha_test) ? 1u : 0u);

  const Sha256Digest ucode_digest =
      !shader.host_ucode_dwords.empty()
          ? ComputeSha256(shader.host_ucode_dwords.data(),
                          shader.host_ucode_dwords.size() * sizeof(uint32_t))
          : shader.ucode_hash;
  buf.insert(buf.end(), ucode_digest.bytes, ucode_digest.bytes + 32u);

  AppendU32Le(buf, shader.sq_program_cntl);
  AppendU32Le(buf, shader.sq_context_misc);
  AppendU32Le(buf, shader.sq_interpolator_cntl);

  AppendU32Le(buf, static_cast<uint32_t>(shader.interpolators.size()));
  for (const XenosInterpolatorBinding& b : shader.interpolators) {
    AppendU8(buf, b.reg_index);
    AppendU8(buf, b.semantic_id);
    AppendU8(buf, b.comp_mask);
  }

  AppendU32Le(buf, static_cast<uint32_t>(shader.vfetch_patches.size()));
  for (const XenosVfetchPatchSlot& s : shader.vfetch_patches) {
    AppendU16Le(buf, s.instr_index);
    AppendU8(buf, s.usage);
    AppendU8(buf, s.usage_index);
    AppendU32Le(buf, s.orig_dwords[0]);
    AppendU32Le(buf, s.orig_dwords[1]);
    AppendU32Le(buf, s.orig_dwords[2]);
  }

  AppendU8(buf, decl != nullptr ? 1u : 0u);
  if (decl != nullptr) {
    const uint32_t count = std::min<uint32_t>(decl->element_count, 32u);
    AppendU32Le(buf, count);
    for (uint32_t i = 0u; i < count; ++i) {
      const GuestVertexElement& e = decl->elements[i];
      AppendU16Le(buf, e.stream);
      AppendU16Le(buf, e.offset);
      AppendU32Le(buf, e.type);
      AppendU8(buf, e.method);
      AppendU8(buf, e.usage);
      AppendU8(buf, e.usage_index);
    }
    buf.insert(buf.end(), decl->stream_strides_dwords, decl->stream_strides_dwords + 16u);
  }

  AppendU8(buf, filter_vs ? 1u : 0u);
  if (filter_vs) {
    AppendU32Le(buf, static_cast<uint32_t>(ps_req_sorted.size()));
    buf.insert(buf.end(), ps_req_sorted.begin(), ps_req_sorted.end());
  } else {
    AppendU32Le(buf, 0u);
  }
  return ComputeSha256(buf.data(), buf.size());
}

bool ParseGuestShaderContainer(const uint8_t* blob_be, size_t max_bytes, ParsedGuestShader* out) {
  if (blob_be == nullptr || out == nullptr || max_bytes < kMinContainerHeaderBytes) {
    return false;
  }

  const uint32_t version_and_type = ReadBeU32(blob_be + 0x00u);
  const uint32_t header_size = ReadBeU32(blob_be + 0x04u);
  const uint32_t microcode_size = ReadBeU32(blob_be + 0x08u);
  const uint32_t prog_hdr_off = ReadBeU32(blob_be + 0x14u);

  if ((header_size & 3u) != 0u || header_size < kMinContainerHeaderBytes ||
      header_size > kMaxHeaderBytes || !ValidateMicrocodeSize(microcode_size)) {
    return false;
  }
  if (static_cast<uint64_t>(header_size) + static_cast<uint64_t>(microcode_size) > max_bytes) {
    return false;
  }

  const XenosShaderStage stage =
      ((version_and_type & 0x7Fu) != 0u) ? XenosShaderStage::kVertex : XenosShaderStage::kPixel;
  const uint32_t dword_count = microcode_size >> 2u;
  const uint32_t instr_count = microcode_size / 12u;

  ParsedGuestShader result;
  result.host_ucode_dwords.resize(dword_count);
  const uint8_t* ucode_be = blob_be + header_size;
  for (uint32_t i = 0u; i < dword_count; ++i) {
    result.host_ucode_dwords[i] = ReadBeU32(ucode_be + i * 4u);
  }

  if (!ParseProgramHeader(blob_be, header_size, prog_hdr_off, stage, instr_count, true, &result)) {
    return false;
  }
  result.ucode_hash =
      ComputeSha256(result.host_ucode_dwords.data(), result.host_ucode_dwords.size() * 4u);
  *out = std::move(result);
  return true;
}

bool ParseGuestShaderRuntimeObject(const uint8_t* guest_base,
                                   uint32_t shader_obj_va,
                                   XenosShaderStage stage,
                                   ParsedGuestShader* out) {
  if (guest_base == nullptr || shader_obj_va == 0u || out == nullptr) {
    return false;
  }

  uint8_t* const base_mut = const_cast<uint8_t*>(guest_base);
  const uint8_t* obj = rex::memory::GuestPtr<const uint8_t*>(base_mut, shader_obj_va);

  const uint32_t microcode_va = (stage == XenosShaderStage::kVertex)
                                    ? ReadBeU32(obj + kVsObjMicrocodeOff)
                                    : ReadBeU32(obj + kPsObjMicrocodeOff);
  if (microcode_va == 0u) {
    return false;
  }

  const uint8_t* hdr = obj + ((stage == XenosShaderStage::kVertex) ? kVsObjContainerHdrOff
                                                                   : kPsObjContainerHdrOff);
  const uint32_t version_and_type = ReadBeU32(hdr + 0x00u);
  const bool hdr_is_vs = (version_and_type & 0x7Fu) != 0u;
  if (hdr_is_vs != (stage == XenosShaderStage::kVertex)) {
    return false;
  }

  const uint32_t header_size = ReadBeU32(hdr + 0x04u);
  const uint32_t microcode_size = ReadBeU32(hdr + 0x08u);
  const uint32_t prog_hdr_off = ReadBeU32(hdr + 0x14u);
  if ((header_size & 3u) != 0u || header_size < kMinContainerHeaderBytes ||
      header_size > kMaxHeaderBytes || !ValidateMicrocodeSize(microcode_size)) {
    return false;
  }

  const uint32_t dword_count = microcode_size >> 2u;
  const uint32_t instr_count = microcode_size / 12u;
  const uint8_t* ucode_be = rex::memory::GuestPtr<const uint8_t*>(base_mut, microcode_va);

  ParsedGuestShader result;
  result.host_ucode_dwords.resize(dword_count);
  for (uint32_t i = 0u; i < dword_count; ++i) {
    result.host_ucode_dwords[i] = ReadBeU32(ucode_be + i * 4u);
  }

  if (stage == XenosShaderStage::kVertex) {
    const uint32_t vf_count = ReadBeU32(obj + kVsObjVfetchCountOff);
    if (vf_count > kMaxVertexFetchSlots) {
      return false;
    }
    result.vfetch_patches.reserve(vf_count);
    for (uint32_t i = 0u; i < vf_count; ++i) {
      const uint32_t desc = ReadBeU32(obj + kVsObjVfetchDescsOff + i * 4u);
      const uint16_t instr_index = static_cast<uint16_t>(desc & 0xFFFu);
      if (instr_index >= instr_count) {
        return false;
      }
      const uint8_t* orig_be = obj + kVsObjOrigVfetchOff + i * 12u;
      const uint32_t orig0 = ReadBeU32(orig_be + 0u);
      const uint32_t orig1 = ReadBeU32(orig_be + 4u);
      const uint32_t orig2 = ReadBeU32(orig_be + 8u);

      const size_t dw_off = static_cast<size_t>(instr_index) * 3u;
      result.host_ucode_dwords[dw_off + 0u] = orig0;
      result.host_ucode_dwords[dw_off + 1u] = orig1;
      result.host_ucode_dwords[dw_off + 2u] = orig2;

      XenosVfetchPatchSlot slot;
      slot.instr_index = instr_index;
      slot.usage = static_cast<uint8_t>((desc >> 12u) & 0xFu);
      slot.usage_index = static_cast<uint8_t>((desc >> 16u) & 0xFu);
      slot.orig_dwords[0] = orig0;
      slot.orig_dwords[1] = orig1;
      slot.orig_dwords[2] = orig2;
      result.vfetch_patches.push_back(slot);
    }
  }

  // VS vfetch_patches were already restored from +0x38/+0xB8 above.
  if (!ParseProgramHeader(hdr, header_size, prog_hdr_off, stage, instr_count, false, &result)) {
    return false;
  }
  result.ucode_hash =
      ComputeSha256(result.host_ucode_dwords.data(), result.host_ucode_dwords.size() * 4u);
  *out = std::move(result);
  return true;
}

bool SaveShaderVariantManifest(const std::filesystem::path& path,
                               std::span<const ShaderVariantManifestEntry> entries) {
  if (path.empty()) {
    return false;
  }

  std::vector<ShaderVariantManifestEntry> unique_entries;
  unique_entries.reserve(std::min<size_t>(entries.size(), kMaxVariantManifestEntries));
  std::unordered_set<ShaderVariantManifestEntry, VariantManifestEntryHash> seen;
  seen.reserve(std::min<size_t>(entries.size(), kMaxVariantManifestEntries));

  for (const ShaderVariantManifestEntry& raw_entry : entries) {
    ShaderVariantManifestEntry norm{};
    if (!CanonicalizeVariantEntry(raw_entry, norm)) {
      return false;
    }
    if (unique_entries.size() >= kMaxVariantManifestEntries) {
      continue;
    }
    if (seen.insert(norm).second) {
      unique_entries.push_back(std::move(norm));
    }
  }

  std::vector<uint8_t> payload;
  payload.reserve(unique_entries.size() * 64u);
  for (const ShaderVariantManifestEntry& e : unique_entries) {
    payload.insert(payload.end(), e.ucode_hash.bytes, e.ucode_hash.bytes + 32u);
    const uint8_t flags = static_cast<uint8_t>((e.has_decl ? 0x01u : 0u) |
                                               (e.force_positional_interp ? 0x02u : 0u) |
                                               (e.filter_vs_to_ps_semantics ? 0x04u : 0u));
    const uint8_t elem_count =
        e.has_decl ? static_cast<uint8_t>(e.decl.element_count) : static_cast<uint8_t>(0u);
    const uint8_t sem_count = static_cast<uint8_t>(e.ps_required_semantics.size());
    AppendU8(payload, flags);
    AppendU8(payload, elem_count);
    AppendU8(payload, sem_count);
    AppendU8(payload, 0u);
    if (e.has_decl) {
      payload.insert(payload.end(), e.decl.stream_strides_dwords,
                     e.decl.stream_strides_dwords + 16u);
      for (uint32_t i = 0u; i < e.decl.element_count; ++i) {
        const GuestVertexElement& el = e.decl.elements[i];
        AppendU16Le(payload, el.stream);
        AppendU16Le(payload, el.offset);
        AppendU32Le(payload, el.type);
        AppendU8(payload, el.method);
        AppendU8(payload, el.usage);
        AppendU8(payload, el.usage_index);
      }
    }
    if (sem_count > 0u) {
      payload.insert(payload.end(), e.ps_required_semantics.begin(),
                     e.ps_required_semantics.end());
    }
  }

  if (payload.size() > kMaxVariantManifestFileBytes - kVariantManifestHeaderBytes) {
    return false;
  }

  std::vector<uint8_t> file_bytes;
  file_bytes.reserve(kVariantManifestHeaderBytes + payload.size());
  AppendU32Le(file_bytes, kVariantManifestMagic);
  AppendU32Le(file_bytes, kVariantManifestFormatVersion);
  AppendU32Le(file_bytes, kTranslatorVersion);
  AppendU32Le(file_bytes, static_cast<uint32_t>(unique_entries.size()));
  AppendU32Le(file_bytes, static_cast<uint32_t>(payload.size()));
  const uint32_t crc_hdr = ComputeCrc32(file_bytes.data(), 20u);
  const uint32_t crc = FinalizeCrc32(ComputeCrc32(payload.data(), payload.size(), crc_hdr));
  AppendU32Le(file_bytes, crc);
  file_bytes.insert(file_bytes.end(), payload.begin(), payload.end());

  if (!path.parent_path().empty()) {
    std::error_code ec;
    std::filesystem::create_directories(path.parent_path(), ec);
  }
  return WriteFileAtomic(path, file_bytes);
}

bool LoadShaderVariantManifest(const std::filesystem::path& path,
                               std::vector<ShaderVariantManifestEntry>& out_entries) {
  if (path.empty()) {
    return false;
  }
  std::error_code ec;
  const uint64_t fsize = std::filesystem::file_size(path, ec);
  if (ec || fsize < kVariantManifestHeaderBytes || fsize > kMaxVariantManifestFileBytes) {
    return false;
  }

  std::ifstream ifs(path, std::ios::binary);
  if (!ifs.is_open()) {
    return false;
  }
  std::vector<uint8_t> raw(static_cast<size_t>(fsize));
  if (!ifs.read(reinterpret_cast<char*>(raw.data()), static_cast<std::streamsize>(fsize))) {
    return false;
  }

  const uint32_t magic = ReadLeU32(raw.data() + 0u);
  const uint32_t format_version = ReadLeU32(raw.data() + 4u);
  const uint32_t translator_version = ReadLeU32(raw.data() + 8u);
  const uint32_t entry_count = ReadLeU32(raw.data() + 12u);
  const uint32_t payload_size = ReadLeU32(raw.data() + 16u);
  const uint32_t stored_crc = ReadLeU32(raw.data() + 20u);
  if (magic != kVariantManifestMagic || format_version != kVariantManifestFormatVersion ||
      translator_version != kTranslatorVersion || entry_count > kMaxVariantManifestEntries ||
      static_cast<uint64_t>(kVariantManifestHeaderBytes) + static_cast<uint64_t>(payload_size) !=
          fsize) {
    return false;
  }

  uint32_t crc_state = ComputeCrc32(raw.data(), 20u);
  crc_state = ComputeCrc32(raw.data() + kVariantManifestHeaderBytes, payload_size, crc_state);
  if (FinalizeCrc32(crc_state) != stored_crc) {
    return false;
  }

  const uint8_t* p = raw.data() + kVariantManifestHeaderBytes;
  const uint8_t* const end = p + payload_size;
  auto need = [&](size_t n) noexcept { return static_cast<size_t>(end - p) >= n; };

  std::vector<ShaderVariantManifestEntry> loaded;
  loaded.reserve(entry_count);
  std::unordered_set<ShaderVariantManifestEntry, VariantManifestEntryHash> seen;
  seen.reserve(entry_count);

  for (uint32_t idx = 0u; idx < entry_count; ++idx) {
    if (!need(36u)) {
      return false;
    }
    ShaderVariantManifestEntry raw_entry{};
    std::memcpy(raw_entry.ucode_hash.bytes, p, 32u);
    p += 32u;
    const uint8_t flags = p[0];
    const uint8_t elem_count = p[1];
    const uint8_t sem_count = p[2];
    const uint8_t reserved = p[3];
    p += 4u;

    if ((flags & ~0x07u) != 0u || reserved != 0u) {
      return false;
    }
    raw_entry.has_decl = (flags & 0x01u) != 0u;
    raw_entry.force_positional_interp = (flags & 0x02u) != 0u;
    raw_entry.filter_vs_to_ps_semantics = (flags & 0x04u) != 0u;

    if (!raw_entry.has_decl) {
      if (elem_count != 0u) {
        return false;
      }
    } else {
      if (elem_count > kMaxVariantManifestElements) {
        return false;
      }
      const size_t decl_bytes = 16u + static_cast<size_t>(elem_count) * 11u;
      if (!need(decl_bytes)) {
        return false;
      }
      std::memcpy(raw_entry.decl.stream_strides_dwords, p, 16u);
      p += 16u;
      raw_entry.decl.element_count = elem_count;
      for (uint32_t e = 0u; e < elem_count; ++e) {
        GuestVertexElement& el = raw_entry.decl.elements[e];
        el.stream = ReadLeU16(p + 0u);
        el.offset = ReadLeU16(p + 2u);
        el.type = ReadLeU32(p + 4u);
        el.method = p[8];
        el.usage = p[9];
        el.usage_index = p[10];
        p += 11u;
      }
    }

    if (!raw_entry.filter_vs_to_ps_semantics) {
      if (sem_count != 0u) {
        return false;
      }
    } else {
      if (sem_count > kMaxVariantManifestSemantics || !need(sem_count)) {
        return false;
      }
      raw_entry.ps_required_semantics.assign(p, p + sem_count);
      p += sem_count;
    }

    ShaderVariantManifestEntry norm{};
    if (!CanonicalizeVariantEntry(raw_entry, norm)) {
      return false;
    }
    if (seen.insert(norm).second) {
      loaded.push_back(std::move(norm));
    }
  }

  if (p != end) {
    return false;
  }

  out_entries = std::move(loaded);
  return true;
}

void NativeShaderCache::SetCacheDirectory(std::filesystem::path dir) {
  std::lock_guard<std::mutex> lock(mutex_);
  if (dir.empty()) {
    cache_dir_.clear();
    spv_cache_dir_.clear();
    msl_cache_dir_.clear();
    return;
  }
  const std::string ver = std::to_string(kTranslatorVersion);
  cache_dir_ = dir / "doa4_native_shaders" / ("v" + ver);
  spv_cache_dir_ = dir / "doa4_native_shaders" / ("v" + ver + "_spv");
  msl_cache_dir_ = dir / "doa4_native_shaders" / ("v" + ver + "_msl");
  std::error_code ec;
  std::filesystem::create_directories(cache_dir_, ec);
  std::filesystem::create_directories(spv_cache_dir_, ec);
  std::filesystem::create_directories(msl_cache_dir_, ec);
}

std::filesystem::path NativeShaderCache::GetCacheDirectory() const {
  std::lock_guard<std::mutex> lock(mutex_);
  return cache_dir_;
}

std::filesystem::path NativeShaderCache::GetSpvCacheDirectory() const {
  std::lock_guard<std::mutex> lock(mutex_);
  return spv_cache_dir_;
}

std::filesystem::path NativeShaderCache::GetMslCacheDirectory() const {
  std::lock_guard<std::mutex> lock(mutex_);
  return msl_cache_dir_;
}

bool NativeShaderCache::CompileHlslToDxbc(std::string_view hlsl,
                                          XenosShaderStage stage,
                                          std::vector<uint8_t>& out_dxbc,
                                          std::string& out_error,
                                          bool use_opt_level_0) const {
  out_dxbc.clear();
  out_error.clear();
#ifdef _WIN32
  const PFN_D3DCompile compile_fn = LoadOsD3dCompile();
  if (compile_fn == nullptr) {
    out_error = "Failed to load OS d3dcompiler_47.dll (D3DCompile export unavailable)";
    return false;
  }

  D3dBlob* code = nullptr;
  D3dBlob* errors = nullptr;
  const char* target = (stage == XenosShaderStage::kVertex) ? "vs_5_1" : "ps_5_1";
  const UINT opt_flags =
      use_opt_level_0 ? kD3dCompileSkipOptimization : kD3dCompileOptimizationLevel1;
  compile_count_.fetch_add(1u, std::memory_order_relaxed);
  ScopedUsAccumulator compile_timer{compile_us_};
  HRESULT hr = compile_fn(hlsl.data(), hlsl.size(), "doa4_native", nullptr, nullptr, "main",
                          target, opt_flags, 0u, &code, &errors);
  if (use_opt_level_0 && (FAILED(hr) || code == nullptr || code->vtbl == nullptr)) {
    if (code != nullptr && code->vtbl != nullptr) {
      code->vtbl->Release(code);
      code = nullptr;
    }
    if (errors != nullptr && errors->vtbl != nullptr) {
      errors->vtbl->Release(errors);
      errors = nullptr;
    }
    hr = compile_fn(hlsl.data(), hlsl.size(), "doa4_native", nullptr, nullptr, "main", target,
                    kD3dCompileOptimizationLevel0, 0u, &code, &errors);
  }

  if (FAILED(hr) || code == nullptr || code->vtbl == nullptr) {
    if (errors != nullptr && errors->vtbl != nullptr && errors->vtbl->GetBufferPointer != nullptr) {
      const char* msg = static_cast<const char*>(errors->vtbl->GetBufferPointer(errors));
      const SIZE_T len = errors->vtbl->GetBufferSize(errors);
      if (msg != nullptr && len > 0u) {
        SIZE_T trimmed = len;
        while (trimmed > 0u && msg[trimmed - 1u] == '\0') {
          --trimmed;
        }
        out_error.assign(msg, trimmed);
      }
    }
    if (out_error.empty()) {
      char buf[64];
      std::snprintf(buf, sizeof(buf), "D3DCompile(%s) failed: hr=0x%08lX", target,
                    static_cast<unsigned long>(hr));
      out_error = buf;
    }
    if (code != nullptr && code->vtbl != nullptr) {
      code->vtbl->Release(code);
    }
    if (errors != nullptr && errors->vtbl != nullptr) {
      errors->vtbl->Release(errors);
    }
    return false;
  }

  const auto* bytes = static_cast<const uint8_t*>(code->vtbl->GetBufferPointer(code));
  const SIZE_T len = code->vtbl->GetBufferSize(code);
  const bool valid_dxbc = (bytes != nullptr && len >= 4u && std::memcmp(bytes, "DXBC", 4u) == 0);
  if (valid_dxbc) {
    out_dxbc.assign(bytes, bytes + len);
  } else {
    out_error = "D3DCompile returned invalid DXBC payload";
  }

  code->vtbl->Release(code);
  if (errors != nullptr && errors->vtbl != nullptr) {
    errors->vtbl->Release(errors);
  }
  return valid_dxbc;
#else
  (void)hlsl;
  (void)stage;
  (void)use_opt_level_0;
  out_error = "Runtime HLSL-to-DXBC compilation requires Windows d3dcompiler_47.dll";
  return false;
#endif
}

void NativeShaderCache::WarmupSpirvCompiler() const noexcept {
#ifdef DOA4_HAS_GLSLANG
  try {
    EnsureGlslangInitialized();
  } catch (...) {
  }
#endif
}

bool NativeShaderCache::CompileGlslToSpirv(std::string_view glsl,
                                            XenosShaderStage stage,
                                            std::vector<uint8_t>& out_spirv,
                                            std::string& out_error) const {
  out_spirv.clear();
  out_error.clear();
#ifdef DOA4_HAS_GLSLANG
  if (glsl.empty()) {
    out_error = "GLSL source is empty";
    return false;
  }

  ScopedUsAccumulator compile_timer{compile_us_};
  EnsureGlslangInitialized();

  const EShLanguage lang =
      (stage == XenosShaderStage::kVertex) ? EShLangVertex : EShLangFragment;
  const char* src_ptr = glsl.data();
  const int src_len = static_cast<int>(glsl.size());
  const char* src_name = "doa4_native";

  compile_count_.fetch_add(1u, std::memory_order_relaxed);
  glslang::TShader shader(lang);
  shader.setStringsWithLengthsAndNames(&src_ptr, &src_len, &src_name, 1);
  shader.setEnvInput(glslang::EShSourceGlsl, lang, glslang::EShClientVulkan, 450);
  shader.setEnvClient(glslang::EShClientVulkan, glslang::EShTargetVulkan_1_0);
  shader.setEnvTarget(glslang::EShTargetSpv, glslang::EShTargetSpv_1_0);

  const EShMessages messages = static_cast<EShMessages>(EShMsgSpvRules | EShMsgVulkanRules);
  if (!shader.parse(&kGlslangBuiltInResource, 450, false, messages)) {
    out_error = "glslang shader parse failed";
    if (const char* log = shader.getInfoLog(); log != nullptr && log[0] != '\0') {
      out_error += ": ";
      out_error += log;
    }
    return false;
  }

  glslang::TProgram program;
  program.addShader(&shader);
  if (!program.link(messages)) {
    out_error = "glslang program link failed";
    if (const char* log = program.getInfoLog(); log != nullptr && log[0] != '\0') {
      out_error += ": ";
      out_error += log;
    }
    return false;
  }

  const glslang::TIntermediate* intermediate = program.getIntermediate(lang);
  if (intermediate == nullptr) {
    out_error = "glslang produced no stage intermediate";
    return false;
  }

  glslang::SpvOptions spv_options{};
  spv_options.disableOptimizer = true;
  spv_options.optimizeSize = false;
  std::vector<uint32_t> words;
  glslang::GlslangToSpv(*intermediate, words, &spv_options);
  const size_t byte_size = words.size() * sizeof(uint32_t);
  const auto* bytes = reinterpret_cast<const uint8_t*>(words.data());
  if (!IsValidSpirvPayload(bytes, byte_size)) {
    out_error = "glslang returned invalid SPIR-V payload";
    return false;
  }
  out_spirv.assign(bytes, bytes + byte_size);
  return true;
#else
  (void)glsl;
  (void)stage;
  out_error = "In-process GLSL-to-SPIR-V compilation requires DOA4_HAS_GLSLANG=1";
  return false;
#endif
}

bool NativeShaderCache::CompileGlslToMsl(std::string_view glsl,
                                         XenosShaderStage stage,
                                         std::vector<uint8_t>& out_msl,
                                         std::string& out_error,
                                         uint32_t declared_uniform_buffers,
                                         uint32_t declared_samplers) const {
  out_msl.clear();
  out_error.clear();
#if defined(DOA4_HAS_GLSLANG) && defined(DOA4_HAS_SPIRV_CROSS)
  std::vector<uint8_t> spirv;
  if (!CompileGlslToSpirv(glsl, stage, spirv, out_error)) {
    return false;
  }
  ScopedUsAccumulator compile_timer{compile_us_};
  return TranspileSpirvToMsl(spirv.data(), spirv.size(), stage, out_msl, out_error,
                             declared_uniform_buffers, declared_samplers);
#else
  (void)glsl;
  (void)stage;
  (void)declared_uniform_buffers;
  (void)declared_samplers;
  out_error =
      "In-process GLSL-to-MSL compilation requires DOA4_HAS_GLSLANG=1 and DOA4_HAS_SPIRV_CROSS=1";
  return false;
#endif
}

NativeShaderCacheStats NativeShaderCache::GetStats() const noexcept {
  NativeShaderCacheStats s{};
  s.translate_us = translate_us_.load(std::memory_order_relaxed);
  s.compile_us = compile_us_.load(std::memory_order_relaxed);
  s.disk_read_us = disk_read_us_.load(std::memory_order_relaxed);
  s.cache_hits = cache_hits_.load(std::memory_order_relaxed);
  s.cache_misses = cache_misses_.load(std::memory_order_relaxed);
  return s;
}

void NativeShaderCache::ResetStats() noexcept {
  translate_us_.store(0u, std::memory_order_relaxed);
  compile_us_.store(0u, std::memory_order_relaxed);
  disk_read_us_.store(0u, std::memory_order_relaxed);
  cache_hits_.store(0u, std::memory_order_relaxed);
  cache_misses_.store(0u, std::memory_order_relaxed);
}

struct NativeShaderCache::InFlightGuard {
  NativeShaderCache* self;
  const std::string& mem_key;
  std::shared_ptr<InFlightEntry> entry;
  bool finished = false;

  void Finish(const CompiledTier2Shader& res, bool cache_if_ok) {
    {
      std::lock_guard<std::mutex> lock(self->mutex_);
      if (cache_if_ok && res.ok) {
        self->memory_cache_[mem_key] = res;
      }
      const auto it = self->in_flight_.find(mem_key);
      if (it != self->in_flight_.end() && it->second == entry) {
        self->in_flight_.erase(it);
      }
    }
    {
      std::lock_guard<std::mutex> elock(entry->m);
      entry->result = res;
      entry->done = true;
    }
    entry->cv.notify_all();
    finished = true;
  }

  ~InFlightGuard() {
    if (finished) {
      return;
    }
    try {
      std::lock_guard<std::mutex> lock(self->mutex_);
      const auto it = self->in_flight_.find(mem_key);
      if (it != self->in_flight_.end() && it->second == entry) {
        self->in_flight_.erase(it);
      }
    } catch (...) {
    }
    {
      std::lock_guard<std::mutex> elock(entry->m);
      if (!entry->done) {
        try {
          entry->result.ok = false;
          entry->result.error = "Shader compilation aborted unexpectedly";
        } catch (...) {
        }
        entry->done = true;
      }
    }
    entry->cv.notify_all();
  }
};

CompiledTier2Shader NativeShaderCache::LoadCachedByDigest(const Sha256Digest& key_digest,
                                                          XenosShaderStage stage,
                                                          ShaderFormatKind format) {
  if (format != ShaderFormatKind::kDxbc && format != ShaderFormatKind::kSpirv &&
      format != ShaderFormatKind::kMsl) {
    CompiledTier2Shader unsupported;
    unsupported.format = format;
    unsupported.error = "Unsupported shader bytecode format for cached digest lookup";
    return unsupported;
  }

  const bool is_spirv = (format == ShaderFormatKind::kSpirv);
  const bool is_msl = (format == ShaderFormatKind::kMsl);
  const std::string key_hex = key_digest.Hex();
  const std::string mem_key =
      (is_msl ? "msl:" : (is_spirv ? "spv:" : "dxbc:")) + key_hex;

  std::filesystem::path disk_path;
  std::shared_ptr<InFlightEntry> flight_entry;
  bool is_loader_owner = false;
  {
    std::lock_guard<std::mutex> lock(mutex_);
    const auto it = memory_cache_.find(mem_key);
    if (it != memory_cache_.end()) {
      if (it->second.stage != stage) {
        CompiledTier2Shader mismatch;
        mismatch.format = format;
        mismatch.error = "Cached shader stage mismatch";
        return mismatch;
      }
      cache_hits_.fetch_add(1u, std::memory_order_relaxed);
      return it->second;
    }
    const auto inflight_it = in_flight_.find(mem_key);
    if (inflight_it != in_flight_.end()) {
      flight_entry = inflight_it->second;
    } else {
      const std::filesystem::path& target_dir =
          is_msl ? msl_cache_dir_ : (is_spirv ? spv_cache_dir_ : cache_dir_);
      if (target_dir.empty()) {
        CompiledTier2Shader not_found;
        not_found.format = format;
        return not_found;
      }
      disk_path = target_dir / (key_hex + (is_msl ? ".msl" : (is_spirv ? ".spv" : ".dxbc")));
      flight_entry = std::make_shared<InFlightEntry>();
      flight_entry->load_only = true;
      in_flight_.emplace(mem_key, flight_entry);
      is_loader_owner = true;
    }
  }

  if (!is_loader_owner) {
    std::unique_lock<std::mutex> wait_lock(flight_entry->m);
    flight_entry->cv.wait(wait_lock, [&flight_entry]() { return flight_entry->done; });
    if (!flight_entry->result.ok || flight_entry->result.stage != stage) {
      CompiledTier2Shader not_found;
      not_found.format = format;
      return not_found;
    }
    cache_hits_.fetch_add(1u, std::memory_order_relaxed);
    return flight_entry->result;
  }

  InFlightGuard guard{this, mem_key, flight_entry};

  CompiledTier2Shader disk_loaded;
  bool loaded_ok = false;
  {
    ScopedUsAccumulator disk_timer{disk_read_us_};
    loaded_ok = LoadFromDiskCache(disk_path, stage, format, &disk_loaded);
  }
  if (loaded_ok) {
    disk_loaded.variant_key = key_digest;
    cache_hits_.fetch_add(1u, std::memory_order_relaxed);
    guard.Finish(disk_loaded, true);
    return disk_loaded;
  }

  CompiledTier2Shader not_found;
  not_found.format = format;
  guard.Finish(not_found, false);
  return not_found;
}

CompiledTier2Shader NativeShaderCache::GetOrCompile(
    const ParsedGuestShader& shader,
    const GuestVertexDeclKey* decl,
    uint8_t override_stream0_stride_dwords,
    bool force_positional_interp,
    bool filter_vs_to_ps_semantics,
    const std::vector<uint8_t>& ps_required_semantics,
    ShaderFormatKind format,
    bool enable_alpha_test) {
  if (format != ShaderFormatKind::kDxbc && format != ShaderFormatKind::kSpirv &&
      format != ShaderFormatKind::kMsl) {
    CompiledTier2Shader unsupported;
    unsupported.format = format;
    unsupported.error = "Unsupported shader bytecode format for Tier 2 compilation";
    return unsupported;
  }

  const bool is_spirv = (format == ShaderFormatKind::kSpirv);
  const bool is_msl = (format == ShaderFormatKind::kMsl);
  const bool use_glsl = is_spirv || is_msl;
  const bool filter_vs =
      (shader.stage == XenosShaderStage::kVertex) && filter_vs_to_ps_semantics;
  const bool eff_alpha_test =
      (shader.stage == XenosShaderStage::kPixel) ? enable_alpha_test : false;
  std::vector<uint8_t> ps_req_sorted;
  if (filter_vs) {
    ps_req_sorted = ps_required_semantics;
    std::sort(ps_req_sorted.begin(), ps_req_sorted.end());
    ps_req_sorted.erase(std::unique(ps_req_sorted.begin(), ps_req_sorted.end()),
                        ps_req_sorted.end());
  }

  const Sha256Digest key_digest =
      ComputeVariantKey(shader, decl, override_stream0_stride_dwords, force_positional_interp,
                        filter_vs, ps_req_sorted, eff_alpha_test);
  const std::string key_hex = key_digest.Hex();
  const std::string mem_key =
      (is_msl ? "msl:" : (is_spirv ? "spv:" : "dxbc:")) + key_hex;

  std::filesystem::path disk_path;
  std::shared_ptr<InFlightEntry> flight_entry;
  for (;;) {
    bool is_compiler_owner = false;
    {
      std::lock_guard<std::mutex> lock(mutex_);
      const auto it = memory_cache_.find(mem_key);
      if (it != memory_cache_.end()) {
        cache_hits_.fetch_add(1u, std::memory_order_relaxed);
        return it->second;
      }
      const auto inflight_it = in_flight_.find(mem_key);
      if (inflight_it != in_flight_.end()) {
        flight_entry = inflight_it->second;
      } else {
        flight_entry = std::make_shared<InFlightEntry>();
        in_flight_.emplace(mem_key, flight_entry);
        is_compiler_owner = true;
        const std::filesystem::path& target_dir =
            is_msl ? msl_cache_dir_ : (is_spirv ? spv_cache_dir_ : cache_dir_);
        if (!target_dir.empty()) {
          disk_path =
              target_dir / (key_hex + (is_msl ? ".msl" : (is_spirv ? ".spv" : ".dxbc")));
        }
      }
    }

    if (is_compiler_owner) {
      break;
    }

    std::unique_lock<std::mutex> wait_lock(flight_entry->m);
    flight_entry->cv.wait(wait_lock, [&flight_entry]() { return flight_entry->done; });
    if (flight_entry->load_only && !flight_entry->result.ok) {
      flight_entry.reset();
      continue;
    }
    if (flight_entry->result.ok) {
      cache_hits_.fetch_add(1u, std::memory_order_relaxed);
    }
    return flight_entry->result;
  }

  InFlightGuard guard{this, mem_key, flight_entry};

  if (!disk_path.empty()) {
    CompiledTier2Shader disk_loaded;
    bool loaded_ok = false;
    {
      ScopedUsAccumulator disk_timer{disk_read_us_};
      loaded_ok = LoadFromDiskCache(disk_path, shader.stage, format, &disk_loaded);
    }
    if (loaded_ok) {
      disk_loaded.variant_key = key_digest;
      cache_hits_.fetch_add(1u, std::memory_order_relaxed);
      guard.Finish(disk_loaded, true);
      return disk_loaded;
    }
  }

  cache_misses_.fetch_add(1u, std::memory_order_relaxed);

  CompiledTier2Shader compiled;
  compiled.format = format;
  if (shader.host_ucode_dwords.empty() || (shader.host_ucode_dwords.size() % 3u) != 0u) {
    compiled.error = "Parsed guest shader microcode is empty or misaligned";
    guard.Finish(compiled, false);
    return compiled;
  }

  XenosShaderTranslateInput in;
  in.stage = shader.stage;
  in.host_ucode_dwords = shader.host_ucode_dwords.data();
  in.ucode_dword_count = static_cast<uint32_t>(shader.host_ucode_dwords.size());
  in.sq_program_cntl = shader.sq_program_cntl;
  in.sq_context_misc = shader.sq_context_misc;
  in.no_remap = shader.no_remap;
  in.force_positional_interp = force_positional_interp;
  in.enable_alpha_test = eff_alpha_test;
  in.interpolators = shader.interpolators;
  in.filter_vs_to_ps_semantics = filter_vs;
  in.ps_required_semantics = ps_req_sorted;
  in.vertex_decl = decl;
  in.override_stream0_stride_dwords = override_stream0_stride_dwords;

  if (shader.stage == XenosShaderStage::kVertex && !shader.vfetch_patches.empty()) {
    const uint32_t cf_pair_bound = ComputeCfPairBound(shader.host_ucode_dwords);
    in.vfetch_patches.reserve(shader.vfetch_patches.size());
    for (const XenosVfetchPatchSlot& slot : shader.vfetch_patches) {
      if (slot.instr_index < cf_pair_bound) {
        continue;
      }
      XenosVfetchPatchSlot adj = slot;
      adj.instr_index = static_cast<uint16_t>(slot.instr_index - cf_pair_bound);
      in.vfetch_patches.push_back(adj);
    }
  }

  TranslatedHlslResult translated;
  {
    ScopedUsAccumulator translate_timer{translate_us_};
    translated = use_glsl ? TranslateXenosUcodeToGlsl(in) : TranslateXenosUcodeToHlsl(in);
  }
  if (!translated.ok) {
    compiled.error = translated.error;
    guard.Finish(compiled, false);
    return compiled;
  }

  if (is_msl) {
    if (!CompileGlslToMsl(translated.hlsl, shader.stage, compiled.dxbc, compiled.error,
                          translated.num_uniform_buffers, translated.num_samplers)) {
      guard.Finish(compiled, false);
      return compiled;
    }
  } else if (is_spirv) {
    if (!CompileGlslToSpirv(translated.hlsl, shader.stage, compiled.dxbc, compiled.error)) {
      guard.Finish(compiled, false);
      return compiled;
    }
  } else {
    // Mid-size and large translated shaders (>= 2 KiB HLSL) and irreducible CF state-machine
    // fallbacks can stall FXC's global SSA optimizer on cold compile; use fast SKIP_OPTIMIZATION
    // compile (with automatic LEVEL0 fallback) and let the GPU driver optimize DXBC at PSO
    // creation time.
    const bool use_opt_level_0 =
        translated.used_cf_state_machine ||
        (translated.hlsl.size() >= kFastCompileHlslBytesThreshold);
    if (!CompileHlslToDxbc(translated.hlsl, shader.stage, compiled.dxbc, compiled.error,
                           use_opt_level_0)) {
      guard.Finish(compiled, false);
      return compiled;
    }
  }

  compiled.ok = true;
  compiled.from_disk_cache = false;
  compiled.stage = shader.stage;
  compiled.format = format;
  compiled.variant_key = key_digest;
  compiled.num_samplers = translated.num_samplers;
  compiled.num_storage_buffers = translated.num_storage_buffers;
  compiled.num_uniform_buffers = translated.num_uniform_buffers;
  compiled.samplers = translated.samplers;
  compiled.vfetch_buffers = translated.vfetch_buffers;
  compiled.semantic_ids = translated.semantic_ids;
  compiled.const_ranges = translated.const_ranges;
  compiled.writes_depth = translated.writes_depth;
  compiled.uses_discard = translated.uses_discard;
  compiled.uses_param_gen = translated.uses_param_gen;
  compiled.param_gen_pos = translated.param_gen_pos;

  if (!disk_path.empty()) {
    SaveToDiskCacheAtomic(disk_path, shader.stage, compiled);
  }

  guard.Finish(compiled, true);
  return compiled;
}

}  // namespace doa4::native_render
