// Guest Xbox 360 shader container/runtime parser, SHA-256 digest, runtime OS
// d3dcompiler_47.dll compiler, and persistent D4SC disk cache for doa4_native Tier 2 shaders.
// Zero link-time d3dcompiler.lib dependency; zero game bytes.
#pragma once

#include <atomic>
#include <condition_variable>
#include <cstddef>
#include <cstdint>
#include <filesystem>
#include <memory>
#include <mutex>
#include <span>
#include <string>
#include <string_view>
#include <unordered_map>
#include <vector>

#include "render/doa4_native_3d.h"
#include "render/doa4_native_config.h"
#include "render/doa4_native_ucode_hlsl.h"

namespace doa4::native_render {

struct Sha256Digest {
  uint8_t bytes[32]{};
  uint64_t Low64() const noexcept;
  std::string Hex() const;
  bool operator==(const Sha256Digest&) const noexcept = default;
};

// Self-contained RFC 6234 / FIPS 180-4 SHA-256 (zero OpenSSL/WinCrypt dependency).
Sha256Digest ComputeSha256(const void* data, size_t len) noexcept;

struct ParsedGuestShader {
  XenosShaderStage stage = XenosShaderStage::kVertex;
  Sha256Digest ucode_hash{};
  std::vector<uint32_t> host_ucode_dwords;  // Immutable unpatched microcode in host LE.
  uint32_t sq_program_cntl = 0;
  uint32_t sq_context_misc = 0;
  uint32_t sq_interpolator_cntl = 0;
  bool no_remap = false;
  std::vector<XenosInterpolatorBinding> interpolators;
  // VS only: instr_index stores the container's 12-byte microcode-relative index (desc & 0xFFF,
  // per 82751A20.c / 8275D1A0.c). GetOrCompile subtracts cf_pair_bound before calling
  // TranslateXenosUcodeToHlsl, which indexes relative to the fetch/ALU body.
  std::vector<XenosVfetchPatchSlot> vfetch_patches;
};

// Parses a big-endian Xbox 360 shader container blob passed to 0x82751AF0 / 0x827517E8.
// Safely bounds-checks all offsets; leaves *out untouched on failure.
bool ParseGuestShaderContainer(const uint8_t* blob_be, size_t max_bytes, ParsedGuestShader* out);

// Lazy fallback reading directly from runtime D3dVertexShader (+0x28/+0x34/+0x38/+0xB8/+0x250,
// restoring unpatched vfetch instructions from +0xB8) or D3dPixelShader (+0x0C/+0x34) via GuestPtr.
// Leaves *out untouched on failure.
bool ParseGuestShaderRuntimeObject(const uint8_t* guest_base,
                                   uint32_t shader_obj_va,
                                   XenosShaderStage stage,
                                   ParsedGuestShader* out);

struct CompiledTier2Shader {
  bool ok = false;
  bool from_disk_cache = false;
  XenosShaderStage stage = XenosShaderStage::kVertex;
  ShaderFormatKind format = ShaderFormatKind::kDxbc;
  Sha256Digest variant_key{};
  std::vector<uint8_t> dxbc;
  uint32_t num_samplers = 0;
  uint32_t num_storage_buffers = 0;
  uint32_t num_uniform_buffers = 2;
  std::vector<XenosUsedSamplerBinding> samplers;
  std::vector<XenosUsedVfetchBinding> vfetch_buffers;
  std::vector<uint8_t> semantic_ids;
  std::vector<XenosConstSlotRange> const_ranges;
  bool writes_depth = false;
  bool uses_discard = false;
  bool uses_param_gen = false;
  uint8_t param_gen_pos = 0;
  std::string error;
};

inline constexpr uint32_t kMaxVariantManifestEntries = 8192u;

struct ShaderVariantManifestEntry {
  Sha256Digest ucode_hash{};
  GuestVertexDeclKey decl{};
  bool has_decl = false;
  bool force_positional_interp = false;
  bool filter_vs_to_ps_semantics = false;
  std::vector<uint8_t> ps_required_semantics;

  bool operator==(const ShaderVariantManifestEntry&) const noexcept = default;
};

// Atomically persists deduplicated VS variant manifest entries tagged with kTranslatorVersion.
// Returns false on empty path, invalid element/semantic counts (> 32), or I/O error.
bool SaveShaderVariantManifest(const std::filesystem::path& path,
                               std::span<const ShaderVariantManifestEntry> entries);

// Loads and validates a VS variant manifest file. Rejects missing files, bad magic/version/
// translator version, CRC mismatch, truncated/trailing payloads, or oversized counts (> 8192
// entries, > 32 elements, > 32 semantics). Leaves out_entries untouched on failure.
bool LoadShaderVariantManifest(const std::filesystem::path& path,
                               std::vector<ShaderVariantManifestEntry>& out_entries);

// Computes the canonical SHA-256 variant digest used as the D4SC disk/memory cache key.
Sha256Digest ComputeVariantKey(const ParsedGuestShader& shader,
                               const GuestVertexDeclKey* decl,
                               uint8_t override_stream0_stride_dwords,
                               bool force_positional_interp,
                               bool filter_vs_to_ps_semantics,
                               const std::vector<uint8_t>& ps_req_sorted,
                               bool enable_alpha_test) noexcept;

struct NativeShaderCacheStats {
  uint64_t translate_us = 0;
  uint64_t compile_us = 0;
  uint64_t disk_read_us = 0;
  uint64_t cache_hits = 0;
  uint64_t cache_misses = 0;
};

class NativeShaderCache {
 public:
  // Empty path disables disk persistence. Non-empty creates
  // <dir>/doa4_native_shaders/v<kTranslatorVersion>/ (DXBC), v<kTranslatorVersion>_spv/ (SPIR-V),
  // and v<kTranslatorVersion>_msl/ (MSL).
  void SetCacheDirectory(std::filesystem::path dir);
  std::filesystem::path GetCacheDirectory() const;
  std::filesystem::path GetSpvCacheDirectory() const;
  std::filesystem::path GetMslCacheDirectory() const;

  // Dynamically loads OS d3dcompiler_47.dll once via std::call_once on Windows and compiles
  // SM5_1 HLSL ("vs_5_1"/"ps_5_1", entry "main") to DXBC using D3DCOMPILE_OPTIMIZATION_LEVEL1
  // (or D3DCOMPILE_OPTIMIZATION_LEVEL0 when use_opt_level_0 is true for irreducible CF fallbacks).
  bool CompileHlslToDxbc(std::string_view hlsl,
                         XenosShaderStage stage,
                         std::vector<uint8_t>& out_dxbc,
                         std::string& out_error,
                         bool use_opt_level_0 = false) const;

  // Compiles GLSL 450 Vulkan source to SPIR-V 1.0 using statically linked glslang when built with
  // DOA4_HAS_GLSLANG=1. Returns false with a diagnostic message when unavailable or invalid.
  bool CompileGlslToSpirv(std::string_view glsl,
                          XenosShaderStage stage,
                          std::vector<uint8_t>& out_spirv,
                          std::string& out_error) const;

  // Compiles GLSL 450 Vulkan source to SPIR-V 1.0 (glslang) and transpiles to MSL 2.2 (SPIRV-Cross)
  // targeting SDL3 GPU Metal's resource-binding ABI when built with DOA4_HAS_GLSLANG=1 and
  // DOA4_HAS_SPIRV_CROSS=1. Returns false with a diagnostic message when unavailable or invalid.
  bool CompileGlslToMsl(std::string_view glsl,
                        XenosShaderStage stage,
                        std::vector<uint8_t>& out_msl,
                        std::string& out_error,
                        uint32_t declared_uniform_buffers = 0u,
                        uint32_t declared_samplers = 0u) const;

  // Idempotent one-time background warm-up for glslang process initialization when
  // DOA4_HAS_GLSLANG=1; safe to call concurrently from prewarm workers.
  void WarmupSpirvCompiler() const noexcept;

  uint64_t GetCompileCount() const noexcept {
    return compile_count_.load(std::memory_order_relaxed);
  }

  NativeShaderCacheStats GetStats() const noexcept;
  void ResetStats() noexcept;

  CompiledTier2Shader GetOrCompile(const ParsedGuestShader& shader,
                                   const GuestVertexDeclKey* decl,
                                   uint8_t override_stream0_stride_dwords,
                                   bool force_positional_interp,
                                   bool filter_vs_to_ps_semantics,
                                   const std::vector<uint8_t>& ps_required_semantics,
                                   ShaderFormatKind format = ShaderFormatKind::kDxbc,
                                   bool enable_alpha_test = true);

  // Loads a previously compiled Tier 2 shader directly by its SHA-256 variant digest from memory
  // or disk cache without invoking any compiler or incrementing cache_misses_ on miss.
  CompiledTier2Shader LoadCachedByDigest(const Sha256Digest& key_digest,
                                         XenosShaderStage stage,
                                         ShaderFormatKind format);

 private:
  struct InFlightEntry {
    std::mutex m;
    std::condition_variable cv;
    bool done = false;
    bool load_only = false;
    CompiledTier2Shader result;
  };
  struct InFlightGuard;

  mutable std::mutex mutex_;
  std::filesystem::path cache_dir_;
  std::filesystem::path spv_cache_dir_;
  std::filesystem::path msl_cache_dir_;
  std::unordered_map<std::string, CompiledTier2Shader> memory_cache_;
  std::unordered_map<std::string, std::shared_ptr<InFlightEntry>> in_flight_;
  mutable std::atomic<uint64_t> compile_count_{0};
  mutable std::atomic<uint64_t> translate_us_{0};
  mutable std::atomic<uint64_t> compile_us_{0};
  mutable std::atomic<uint64_t> disk_read_us_{0};
  mutable std::atomic<uint64_t> cache_hits_{0};
  mutable std::atomic<uint64_t> cache_misses_{0};
};

}  // namespace doa4::native_render
