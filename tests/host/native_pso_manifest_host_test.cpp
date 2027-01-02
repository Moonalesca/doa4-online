// Host test for src/render/doa4_native_pso_manifest.h/.cpp (persistent Tier 2 PSO recipe
// manifest D4PM, content key hashing/equality, format policy helpers, validation & atomic I/O).
// Built and run by run_native_pso_manifest_test.bat (zero SDL, zero SDK, POSIX-compatible).

#include "render/doa4_native_pso_manifest.h"

#include <atomic>
#include <bit>
#include <chrono>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <string>
#include <unordered_set>
#include <vector>

namespace {

int g_checks = 0;
int g_failures = 0;

#define CHECK(cond)                                               \
  do {                                                            \
    ++g_checks;                                                   \
    if (!(cond)) {                                                \
      std::printf("FAIL %s:%d: %s\n", __FILE__, __LINE__, #cond); \
      std::fflush(stdout);                                        \
      ++g_failures;                                               \
    }                                                             \
  } while (0)

using doa4::native_render::BuildTier2PipelineState;
using doa4::native_render::CanonicalDepthBiasFloatBits;
using doa4::native_render::CanonicalizeTier2PipelineContentKey;
using doa4::native_render::ComputeDepthBiasSlopeScale;
using doa4::native_render::Draw3DCmd;
using doa4::native_render::IsValidTier2PipelineContentKey;
using doa4::native_render::kMaxPipelineManifestEntries;
using doa4::native_render::kMaxPipelineManifestFileBytes;
using doa4::native_render::kPipelineManifestFlushEntryThreshold;
using doa4::native_render::kPipelineManifestFlushIntervalMs;
using doa4::native_render::kPipelineManifestFormatVersion;
using doa4::native_render::kPipelineManifestHeaderBytes;
using doa4::native_render::kPipelineManifestMagic;
using doa4::native_render::kPipelineManifestRecordBytes;
using doa4::native_render::kTranslatorVersion;
using doa4::native_render::LoadPipelineManifest;
using doa4::native_render::NativeBlendKey;
using doa4::native_render::NativePrimTopology;
using doa4::native_render::NativeTextureFormat;
using doa4::native_render::PipelineManifestFilename;
using doa4::native_render::PipelineShaderSource;
using doa4::native_render::SavePipelineManifest;
using doa4::native_render::SetDepthStencilCmd;
using doa4::native_render::SetRenderTargetCmd;
using doa4::native_render::Sha256Digest;
using doa4::native_render::ShaderFormatKind;
using doa4::native_render::ShouldFlushPipelineManifest;
using doa4::native_render::SupportsParallelPipelineCreation;
using doa4::native_render::Tier2DepthStencilKey;
using doa4::native_render::Tier2PipelineContentKey;
using doa4::native_render::Tier2PipelineContentKeyHash;
using doa4::native_render::Tier2PipelineState;
using doa4::native_render::Tier2PipelineTargetInfo;
using doa4::native_render::Tier2PipelineTargetTracker;
using doa4::native_render::Tier2RasterizerKey;

// Compile-time verification of constants and constexpr policy helpers.
static_assert(kPipelineManifestMagic == 0x4D503444u);
static_assert(kPipelineManifestFormatVersion == 1u);
static_assert(kMaxPipelineManifestEntries == 4096u);
static_assert(kMaxPipelineManifestFileBytes == 4u * 1024u * 1024u);
static_assert(kPipelineManifestFlushEntryThreshold == 32u);
static_assert(kPipelineManifestFlushIntervalMs == 15000u);

static_assert(!ShouldFlushPipelineManifest(false, 0u, 0u));
static_assert(!ShouldFlushPipelineManifest(false, 32u, 15000u));
static_assert(!ShouldFlushPipelineManifest(false, 1000u, 999999u));
static_assert(!ShouldFlushPipelineManifest(true, 0u, 0u));
static_assert(!ShouldFlushPipelineManifest(true, 31u, 14999u));
static_assert(ShouldFlushPipelineManifest(true, 32u, 0u));
static_assert(ShouldFlushPipelineManifest(true, 0u, 15000u));
static_assert(ShouldFlushPipelineManifest(true, 32u, 15000u));

static_assert(SupportsParallelPipelineCreation(true, ShaderFormatKind::kDxbc));
static_assert(!SupportsParallelPipelineCreation(false, ShaderFormatKind::kDxbc));
static_assert(SupportsParallelPipelineCreation(false, ShaderFormatKind::kSpirv));
static_assert(SupportsParallelPipelineCreation(true, ShaderFormatKind::kSpirv));
static_assert(!SupportsParallelPipelineCreation(false, ShaderFormatKind::kMsl));
static_assert(!SupportsParallelPipelineCreation(true, ShaderFormatKind::kMsl));
static_assert(!SupportsParallelPipelineCreation(true, static_cast<ShaderFormatKind>(99u)));
static_assert(!SupportsParallelPipelineCreation(false, static_cast<ShaderFormatKind>(99u)));

Sha256Digest MakeDigest(uint32_t seed) noexcept {
  Sha256Digest d{};
  uint32_t x = seed * 0x9E3779B1u + 0x85EBCA77u;
  for (size_t i = 0u; i < 32u; ++i) {
    x ^= x >> 13u;
    x *= 0x27D4EB2Du;
    x ^= x >> 15u;
    d.bytes[i] = static_cast<uint8_t>((x >> ((i & 3u) * 8u)) & 0xFFu);
  }
  return d;
}

Tier2PipelineContentKey MakeRichKey(uint32_t seed) noexcept {
  Tier2PipelineContentKey k{};
  k.vs_source = PipelineShaderSource::kDiskCache;
  k.vs_key = MakeDigest(seed * 2u + 1u);
  k.ps_source = PipelineShaderSource::kDiskCache;
  k.ps_key = MakeDigest(seed * 2u + 2u);
  k.has_color = true;
  k.color_fmt = 12;
  k.has_depth = true;
  k.depth_fmt = 46;
  k.blend_key.enable_blend = true;
  k.blend_key.color_src = 4u;
  k.blend_key.color_dst = 5u;
  k.blend_key.color_op = 2u;
  k.blend_key.alpha_src = 1u;
  k.blend_key.alpha_dst = 6u;
  k.blend_key.alpha_op = 1u;
  k.blend_key.write_mask = 0x07u;
  k.ds_key.enable_depth_test = true;
  k.ds_key.enable_depth_write = true;
  k.ds_key.depth_func = 3u;
  k.ds_key.enable_stencil_test = true;
  k.ds_key.front_stencil_func = 5u;
  k.ds_key.front_fail_op = 1u;
  k.ds_key.front_pass_op = 2u;
  k.ds_key.front_depth_fail_op = 3u;
  k.ds_key.back_stencil_func = 4u;
  k.ds_key.back_fail_op = 5u;
  k.ds_key.back_pass_op = 6u;
  k.ds_key.back_depth_fail_op = 7u;
  k.ds_key.stencil_compare_mask = 0xF0u;
  k.ds_key.stencil_write_mask = 0x0Fu;
  k.rast_key.cull_mode = 2u;
  k.rast_key.front_face_cw = true;
  k.rast_key.fill_wireframe = true;
  k.rast_key.enable_depth_bias = true;
  k.rast_key.depth_bias_constant_bits = std::bit_cast<uint32_t>(-0.0005f);
  k.rast_key.slope_scale_depth_bias_bits = std::bit_cast<uint32_t>(1.5f);
  k.rast_key.enable_depth_clip = false;
  k.topology = NativePrimTopology::kTriangleList;
  k.slope_bias_scale = 4u;
  k.main_depth_kind = 1u;
  return k;
}

std::filesystem::path MakeUniqueTempDir() {
  static std::atomic<uint64_t> seq{0};
  const auto now = std::chrono::steady_clock::now().time_since_epoch().count();
  return std::filesystem::temp_directory_path() /
         ("doa4_native_pso_manifest_test_" + std::to_string(now) + "_" +
          std::to_string(seq.fetch_add(1u)));
}

bool ReadRawFile(const std::filesystem::path& path, std::vector<uint8_t>& out) {
  std::ifstream ifs(path, std::ios::binary | std::ios::ate);
  if (!ifs.is_open()) {
    return false;
  }
  const std::streamoff sz = ifs.tellg();
  if (sz < 0) {
    return false;
  }
  out.resize(static_cast<size_t>(sz));
  ifs.seekg(0);
  if (sz > 0) {
    ifs.read(reinterpret_cast<char*>(out.data()), sz);
  }
  return ifs.good();
}

bool WriteRawFile(const std::filesystem::path& path, const std::vector<uint8_t>& bytes) {
  std::ofstream ofs(path, std::ios::binary | std::ios::trunc);
  if (!ofs.is_open()) {
    return false;
  }
  if (!bytes.empty()) {
    ofs.write(reinterpret_cast<const char*>(bytes.data()),
              static_cast<std::streamsize>(bytes.size()));
  }
  ofs.flush();
  return ofs.good();
}

void WriteLeU32(std::vector<uint8_t>& buf, size_t off, uint32_t v) {
  buf[off + 0u] = static_cast<uint8_t>(v & 0xFFu);
  buf[off + 1u] = static_cast<uint8_t>((v >> 8u) & 0xFFu);
  buf[off + 2u] = static_cast<uint8_t>((v >> 16u) & 0xFFu);
  buf[off + 3u] = static_cast<uint8_t>((v >> 24u) & 0xFFu);
}

uint32_t TestCrc32(const uint8_t* data, size_t len, uint32_t seed = 0xFFFFFFFFu) noexcept {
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

void PatchManifestCrc(std::vector<uint8_t>& raw) {
  if (raw.size() < kPipelineManifestHeaderBytes) {
    return;
  }
  uint32_t crc = TestCrc32(raw.data(), 20u);
  crc = TestCrc32(raw.data() + kPipelineManifestHeaderBytes,
                  raw.size() - kPipelineManifestHeaderBytes, crc);
  WriteLeU32(raw, 20u, ~crc);
}

void TestFilenameAndParallelPolicy() {
  CHECK(PipelineManifestFilename(ShaderFormatKind::kDxbc) == "pipelines_dxbc.bin");
  CHECK(PipelineManifestFilename(ShaderFormatKind::kSpirv) == "pipelines_spv.bin");
  CHECK(PipelineManifestFilename(ShaderFormatKind::kMsl) == "pipelines_msl.bin");
  CHECK(PipelineManifestFilename(static_cast<ShaderFormatKind>(99u)).empty());
  CHECK(PipelineManifestFilename(static_cast<ShaderFormatKind>(0xFFu)).empty());

  CHECK(SupportsParallelPipelineCreation(true, ShaderFormatKind::kDxbc));
  CHECK(!SupportsParallelPipelineCreation(false, ShaderFormatKind::kDxbc));
  CHECK(SupportsParallelPipelineCreation(false, ShaderFormatKind::kSpirv));
  CHECK(SupportsParallelPipelineCreation(true, ShaderFormatKind::kSpirv));
  CHECK(!SupportsParallelPipelineCreation(false, ShaderFormatKind::kMsl));
  CHECK(!SupportsParallelPipelineCreation(true, ShaderFormatKind::kMsl));
  CHECK(!SupportsParallelPipelineCreation(true, static_cast<ShaderFormatKind>(99u)));
  CHECK(!SupportsParallelPipelineCreation(false, static_cast<ShaderFormatKind>(99u)));

  // Periodic manifest flush policy checks.
  CHECK(!ShouldFlushPipelineManifest(false, 0u, 0u));
  CHECK(!ShouldFlushPipelineManifest(false, kPipelineManifestFlushEntryThreshold, 0u));
  CHECK(!ShouldFlushPipelineManifest(false, 0u, kPipelineManifestFlushIntervalMs));
  CHECK(!ShouldFlushPipelineManifest(false, kPipelineManifestFlushEntryThreshold + 10u,
                                     kPipelineManifestFlushIntervalMs + 1000u));
  CHECK(!ShouldFlushPipelineManifest(true, 0u, 0u));
  CHECK(!ShouldFlushPipelineManifest(true, kPipelineManifestFlushEntryThreshold - 1u,
                                     kPipelineManifestFlushIntervalMs - 1u));
  CHECK(ShouldFlushPipelineManifest(true, kPipelineManifestFlushEntryThreshold, 0u));
  CHECK(ShouldFlushPipelineManifest(true, kPipelineManifestFlushEntryThreshold + 5u, 100u));
  CHECK(ShouldFlushPipelineManifest(true, 0u, kPipelineManifestFlushIntervalMs));
  CHECK(ShouldFlushPipelineManifest(true, 1u, kPipelineManifestFlushIntervalMs + 5000u));
  CHECK(ShouldFlushPipelineManifest(true, kPipelineManifestFlushEntryThreshold,
                                    kPipelineManifestFlushIntervalMs));
}

void TestContentKeyHashAndEquality() {
  const Tier2PipelineContentKey base = MakeRichKey(7u);
  const Tier2PipelineContentKey copy = base;
  const Tier2PipelineContentKeyHash hasher{};
  const size_t base_hash = hasher(base);
  CHECK(base == copy);
  CHECK(hasher(copy) == base_hash);

  auto check_mutation = [&](auto mutate_fn) {
    Tier2PipelineContentKey m = base;
    mutate_fn(m);
    CHECK(!(m == base));
    CHECK(m != base);
    CHECK(hasher(m) != base_hash);
  };

  check_mutation([](auto& k) { k.vs_source = PipelineShaderSource::kTier1Override; });
  check_mutation([](auto& k) { k.vs_key.bytes[0] ^= 0x01u; });
  check_mutation([](auto& k) { k.vs_key.bytes[31] ^= 0x80u; });
  check_mutation([](auto& k) { k.ps_source = PipelineShaderSource::kDummyDepth; });
  check_mutation([](auto& k) { k.ps_key.bytes[0] ^= 0x01u; });
  check_mutation([](auto& k) { k.ps_key.bytes[31] ^= 0x80u; });
  check_mutation([](auto& k) { k.color_fmt = 25; });
  check_mutation([](auto& k) { k.has_color = false; });
  check_mutation([](auto& k) { k.depth_fmt = 47; });
  check_mutation([](auto& k) { k.has_depth = false; });
  check_mutation([](auto& k) { k.blend_key.enable_blend = false; });
  check_mutation([](auto& k) { k.blend_key.color_src = 9u; });
  check_mutation([](auto& k) { k.blend_key.color_dst = 9u; });
  check_mutation([](auto& k) { k.blend_key.color_op = 4u; });
  check_mutation([](auto& k) { k.blend_key.alpha_src = 9u; });
  check_mutation([](auto& k) { k.blend_key.alpha_dst = 9u; });
  check_mutation([](auto& k) { k.blend_key.alpha_op = 4u; });
  check_mutation([](auto& k) { k.blend_key.write_mask = 0x0Fu; });
  check_mutation([](auto& k) { k.ds_key.enable_depth_test = false; });
  check_mutation([](auto& k) { k.ds_key.enable_depth_write = false; });
  check_mutation([](auto& k) { k.ds_key.depth_func = 1u; });
  check_mutation([](auto& k) { k.ds_key.enable_stencil_test = false; });
  check_mutation([](auto& k) { k.ds_key.front_stencil_func = 2u; });
  check_mutation([](auto& k) { k.ds_key.front_fail_op = 4u; });
  check_mutation([](auto& k) { k.ds_key.front_pass_op = 4u; });
  check_mutation([](auto& k) { k.ds_key.front_depth_fail_op = 4u; });
  check_mutation([](auto& k) { k.ds_key.back_stencil_func = 2u; });
  check_mutation([](auto& k) { k.ds_key.back_fail_op = 4u; });
  check_mutation([](auto& k) { k.ds_key.back_pass_op = 4u; });
  check_mutation([](auto& k) { k.ds_key.back_depth_fail_op = 4u; });
  check_mutation([](auto& k) { k.ds_key.stencil_compare_mask = 0x55u; });
  check_mutation([](auto& k) { k.ds_key.stencil_write_mask = 0xAAu; });
  check_mutation([](auto& k) { k.rast_key.cull_mode = 1u; });
  check_mutation([](auto& k) { k.rast_key.front_face_cw = false; });
  check_mutation([](auto& k) { k.rast_key.fill_wireframe = false; });
  check_mutation([](auto& k) { k.rast_key.enable_depth_bias = false; });
  check_mutation([](auto& k) { k.rast_key.depth_bias_constant_bits ^= 1u; });
  check_mutation([](auto& k) { k.rast_key.slope_scale_depth_bias_bits ^= 1u; });
  check_mutation([](auto& k) { k.rast_key.enable_depth_clip = true; });
  check_mutation([](auto& k) { k.topology = NativePrimTopology::kLineList; });
  check_mutation([](auto& k) { k.slope_bias_scale = 2u; });
  check_mutation([](auto& k) { k.main_depth_kind = 0u; });

  std::unordered_set<Tier2PipelineContentKey, Tier2PipelineContentKeyHash> set;
  CHECK(set.insert(base).second);
  CHECK(!set.insert(copy).second);
  CHECK(set.insert(MakeRichKey(8u)).second);
  CHECK(set.size() == 2u);
}

void TestRoundTripNormalizationDedupAndCap() {
  const std::filesystem::path tmp_root = MakeUniqueTempDir();
  std::error_code ec;
  std::filesystem::remove_all(tmp_root, ec);

  const std::filesystem::path nested_path = tmp_root / "sub" / "pipelines_dxbc.bin";

  // Empty and trailing-separator directory paths rejected; LoadPipelineManifest clears out_entries.
  CHECK(!SavePipelineManifest({}, {}));
  {
    const std::filesystem::path dir_only = tmp_root / "dir_only" / "";
    CHECK(!dir_only.has_filename());
    CHECK(!SavePipelineManifest(dir_only, {}));
    CHECK(!std::filesystem::exists(tmp_root / "dir_only"));
  }
  {
    std::vector<Tier2PipelineContentKey> out = {MakeRichKey(1u)};
    CHECK(!LoadPipelineManifest({}, out));
    CHECK(out.empty());
  }
  {
    std::vector<Tier2PipelineContentKey> out = {MakeRichKey(1u)};
    CHECK(!LoadPipelineManifest(nested_path, out));
    CHECK(out.empty());
  }

  // Empty manifest round-trip creates parent directories and clears out_entries.
  CHECK(SavePipelineManifest(nested_path, {}));
  {
    std::vector<Tier2PipelineContentKey> out = {MakeRichKey(1u)};
    CHECK(LoadPipelineManifest(nested_path, out));
    CHECK(out.empty());
  }

  // Bare relative filename (empty parent_path) round-trips cleanly.
  {
    struct ScopedCwd {
      std::filesystem::path prev;
      explicit ScopedCwd(const std::filesystem::path& target) {
        std::error_code cwd_ec;
        prev = std::filesystem::current_path(cwd_ec);
        if (!cwd_ec) {
          std::filesystem::current_path(target, cwd_ec);
        }
      }
      ~ScopedCwd() {
        if (!prev.empty()) {
          std::error_code cwd_ec;
          std::filesystem::current_path(prev, cwd_ec);
        }
      }
    };
    const std::filesystem::path bare_dir = tmp_root / "bare_cwd";
    std::filesystem::create_directories(bare_dir, ec);
    const Tier2PipelineContentKey bare_entry = MakeRichKey(55u);
    {
      ScopedCwd cwd_guard(bare_dir);
      const std::filesystem::path bare_name("bare_pipelines.bin");
      CHECK(bare_name.parent_path().empty());
      CHECK(bare_name.has_filename());
      CHECK(SavePipelineManifest(bare_name, {bare_entry}));
      std::vector<Tier2PipelineContentKey> bare_loaded;
      CHECK(LoadPipelineManifest(bare_name, bare_loaded));
      CHECK(bare_loaded.size() == 1u && bare_loaded[0] == bare_entry);
    }
    CHECK(std::filesystem::exists(bare_dir / "bare_pipelines.bin"));
  }

  // Round-trip covering kDiskCache, kDummyDepth, and kTier1Override entries.
  const Tier2PipelineContentKey e_disk = MakeRichKey(10u);

  Tier2PipelineContentKey e_dummy{};
  e_dummy.vs_source = PipelineShaderSource::kDiskCache;
  e_dummy.vs_key = MakeDigest(20u);
  e_dummy.ps_source = PipelineShaderSource::kDummyDepth;
  e_dummy.ps_key = MakeDigest(21u);  // Must normalize to zero because ps_source == kDummyDepth.
  e_dummy.has_color = false;
  e_dummy.color_fmt = 99;            // Must normalize to 0 because !has_color.
  e_dummy.blend_key.enable_blend = true;
  e_dummy.blend_key.color_src = 7u;
  e_dummy.has_depth = true;
  e_dummy.depth_fmt = 46;
  e_dummy.ds_key.enable_depth_test = true;
  e_dummy.ds_key.enable_depth_write = true;
  e_dummy.ds_key.depth_func = 1u;
  e_dummy.rast_key.cull_mode = 1u;
  e_dummy.rast_key.enable_depth_bias = false;
  e_dummy.rast_key.depth_bias_constant_bits = 0x12345678u;  // Normalizes to 0 when !enable_depth_bias.
  e_dummy.rast_key.slope_scale_depth_bias_bits = 0x9ABCDEF0u;
  e_dummy.topology = NativePrimTopology::kLineList;
  e_dummy.slope_bias_scale = 8u;
  e_dummy.main_depth_kind = 0u;

  Tier2PipelineContentKey e_dummy_clean = e_dummy;
  e_dummy_clean.ps_key = Sha256Digest{};
  e_dummy_clean.color_fmt = 0;
  e_dummy_clean.blend_key = NativeBlendKey{};
  e_dummy_clean.rast_key.depth_bias_constant_bits = 0u;
  e_dummy_clean.rast_key.slope_scale_depth_bias_bits = 0u;
  e_dummy_clean.slope_bias_scale = 1u;  // Normalizes to 1 when !enable_depth_bias.

  Tier2PipelineContentKey e_tier1{};
  e_tier1.vs_source = PipelineShaderSource::kTier1Override;
  e_tier1.vs_key = MakeDigest(30u);
  e_tier1.ps_source = PipelineShaderSource::kTier1Override;
  e_tier1.ps_key = MakeDigest(31u);
  e_tier1.has_color = true;
  e_tier1.color_fmt = 12;
  e_tier1.has_depth = false;
  e_tier1.depth_fmt = 88;  // Must normalize to 0 because !has_depth.
  e_tier1.ds_key.enable_depth_test = true;
  e_tier1.ds_key.depth_func = 2u;
  e_tier1.rast_key.enable_depth_bias = true;
  e_tier1.rast_key.depth_bias_constant_bits = 0x80000000u;      // -0.0f -> 0u
  e_tier1.rast_key.slope_scale_depth_bias_bits = 0x80000000u;   // -0.0f -> 0u
  e_tier1.topology = NativePrimTopology::kPointList;
  e_tier1.slope_bias_scale = 6u;  // Normalizes to 1 because !has_depth.
  e_tier1.main_depth_kind = 1u;

  Tier2PipelineContentKey e_tier1_clean = e_tier1;
  e_tier1_clean.depth_fmt = 0;
  e_tier1_clean.ds_key = Tier2DepthStencilKey{};
  e_tier1_clean.rast_key.depth_bias_constant_bits = 0u;
  e_tier1_clean.rast_key.slope_scale_depth_bias_bits = 0u;
  e_tier1_clean.slope_bias_scale = 1u;

  // Include duplicates (both exact and post-normalization) to verify dedup + order preservation.
  const std::vector<Tier2PipelineContentKey> in_entries = {
      e_disk, e_dummy, e_disk, e_dummy_clean, e_tier1, e_tier1_clean,
  };
  CHECK(SavePipelineManifest(nested_path, in_entries));

  // Verify magic bytes and zero leftover .tmp.* files.
  std::vector<uint8_t> raw;
  CHECK(ReadRawFile(nested_path, raw));
  CHECK(raw.size() == kPipelineManifestHeaderBytes + 3u * kPipelineManifestRecordBytes);
  CHECK(std::memcmp(raw.data(), "D4PM", 4u) == 0);

  size_t tmp_count = 0u;
  for (const auto& entry : std::filesystem::directory_iterator(nested_path.parent_path(), ec)) {
    if (entry.path().filename().string().find(".tmp.") != std::string::npos) {
      ++tmp_count;
    }
  }
  CHECK(tmp_count == 0u);

  std::vector<Tier2PipelineContentKey> loaded = {MakeRichKey(999u)};
  CHECK(LoadPipelineManifest(nested_path, loaded));
  CHECK(loaded.size() == 3u);
  if (loaded.size() == 3u) {
    CHECK(loaded[0] == e_disk);
    CHECK(loaded[1] == e_dummy_clean);
    CHECK(loaded[2] == e_tier1_clean);
  }

  // Save rejects invalid enum/range values cleanly.
  {
    Tier2PipelineContentKey bad = e_disk;
    bad.vs_source = PipelineShaderSource::kDummyDepth;
    CHECK(!SavePipelineManifest(nested_path, {bad}));
  }
  {
    Tier2PipelineContentKey bad = e_disk;
    bad.vs_source = static_cast<PipelineShaderSource>(99u);
    CHECK(!SavePipelineManifest(nested_path, {bad}));
  }
  {
    Tier2PipelineContentKey bad = e_disk;
    bad.ps_source = static_cast<PipelineShaderSource>(99u);
    CHECK(!SavePipelineManifest(nested_path, {bad}));
  }
  {
    Tier2PipelineContentKey bad = e_disk;
    bad.topology = static_cast<NativePrimTopology>(3u);
    CHECK(!SavePipelineManifest(nested_path, {bad}));
  }
  {
    Tier2PipelineContentKey bad = e_disk;
    bad.slope_bias_scale = 0u;
    CHECK(!SavePipelineManifest(nested_path, {bad}));
  }
  {
    Tier2PipelineContentKey bad = e_disk;
    bad.slope_bias_scale = 9u;
    CHECK(!SavePipelineManifest(nested_path, {bad}));
  }
  {
    Tier2PipelineContentKey bad = e_disk;
    bad.main_depth_kind = 2u;
    CHECK(!SavePipelineManifest(nested_path, {bad}));
  }
  {
    Tier2PipelineContentKey bad = e_disk;
    bad.main_depth_kind = 3u;
    CHECK(!SavePipelineManifest(nested_path, {bad}));
  }

  // Cap at kMaxPipelineManifestEntries (4096) preserving order of the first 4096 unique entries.
  {
    std::vector<Tier2PipelineContentKey> many;
    many.reserve(kMaxPipelineManifestEntries + 17u);
    for (uint32_t i = 0u; i < kMaxPipelineManifestEntries + 17u; ++i) {
      many.push_back(MakeRichKey(1000u + i));
    }
    const std::filesystem::path cap_path = tmp_root / "cap.bin";
    CHECK(SavePipelineManifest(cap_path, many));
    std::vector<Tier2PipelineContentKey> cap_loaded;
    CHECK(LoadPipelineManifest(cap_path, cap_loaded));
    CHECK(cap_loaded.size() == kMaxPipelineManifestEntries);
    if (cap_loaded.size() == kMaxPipelineManifestEntries) {
      CHECK(cap_loaded.front() == many.front());
      CHECK(cap_loaded.back() == many[kMaxPipelineManifestEntries - 1u]);
    }
  }

  std::filesystem::remove_all(tmp_root, ec);
}

void TestCorruptionAndValidationRejections() {
  const std::filesystem::path tmp_root = MakeUniqueTempDir();
  std::error_code ec;
  std::filesystem::remove_all(tmp_root, ec);
  std::filesystem::create_directories(tmp_root, ec);

  const std::filesystem::path good_path = tmp_root / "good.bin";
  const Tier2PipelineContentKey base = MakeRichKey(42u);
  CHECK(SavePipelineManifest(good_path, {base}));

  std::vector<uint8_t> valid_raw;
  CHECK(ReadRawFile(good_path, valid_raw));
  CHECK(valid_raw.size() == kPipelineManifestHeaderBytes + kPipelineManifestRecordBytes);

  const std::filesystem::path bad_path = tmp_root / "bad.bin";
  auto expect_fail = [&](const std::vector<uint8_t>& bytes) {
    CHECK(WriteRawFile(bad_path, bytes));
    std::vector<Tier2PipelineContentKey> out = {MakeRichKey(1u)};
    CHECK(!LoadPipelineManifest(bad_path, out));
    CHECK(out.empty());
  };

  // Empty file & truncated header.
  expect_fail({});
  expect_fail(std::vector<uint8_t>(valid_raw.begin(),
                                   valid_raw.begin() + kPipelineManifestHeaderBytes - 1u));

  // Corrupt magic (with recomputed CRC).
  {
    std::vector<uint8_t> bad = valid_raw;
    bad[3] = 'X';
    PatchManifestCrc(bad);
    expect_fail(bad);
  }

  // Bad format version (0 and 2, with recomputed CRC).
  {
    std::vector<uint8_t> bad = valid_raw;
    WriteLeU32(bad, 4u, 0u);
    PatchManifestCrc(bad);
    expect_fail(bad);
  }
  {
    std::vector<uint8_t> bad = valid_raw;
    WriteLeU32(bad, 4u, kPipelineManifestFormatVersion + 1u);
    PatchManifestCrc(bad);
    expect_fail(bad);
  }

  // Bad translator version (with recomputed CRC).
  {
    std::vector<uint8_t> bad = valid_raw;
    WriteLeU32(bad, 8u, kTranslatorVersion + 1u);
    PatchManifestCrc(bad);
    expect_fail(bad);
  }

  // Bad record_bytes in header (with recomputed CRC).
  {
    std::vector<uint8_t> bad = valid_raw;
    WriteLeU32(bad, 16u, kPipelineManifestRecordBytes + 4u);
    PatchManifestCrc(bad);
    expect_fail(bad);
  }

  // CRC mismatch (single bit flip in payload).
  {
    std::vector<uint8_t> bad = valid_raw;
    bad.back() ^= 0x01u;
    expect_fail(bad);
  }

  // Truncated record (without and with recomputed CRC).
  {
    std::vector<uint8_t> bad(valid_raw.begin(), valid_raw.end() - 1);
    expect_fail(bad);
    PatchManifestCrc(bad);
    expect_fail(bad);
  }

  // Trailing garbage byte (without and with recomputed CRC).
  {
    std::vector<uint8_t> bad = valid_raw;
    bad.push_back(0x00u);
    expect_fail(bad);
    PatchManifestCrc(bad);
    expect_fail(bad);
  }

  // Count mismatch (claims 2 entries with only 1 record of payload).
  {
    std::vector<uint8_t> bad = valid_raw;
    WriteLeU32(bad, 12u, 2u);
    PatchManifestCrc(bad);
    expect_fail(bad);
  }

  // Count > kMaxPipelineManifestEntries.
  {
    std::vector<uint8_t> bad(kPipelineManifestHeaderBytes +
                                 (kMaxPipelineManifestEntries + 1u) * kPipelineManifestRecordBytes,
                             0u);
    std::memcpy(bad.data(), valid_raw.data(), kPipelineManifestHeaderBytes);
    WriteLeU32(bad, 12u, static_cast<uint32_t>(kMaxPipelineManifestEntries + 1u));
    PatchManifestCrc(bad);
    expect_fail(bad);
  }

  // Oversized file (> kMaxPipelineManifestFileBytes).
  {
    std::vector<uint8_t> huge(static_cast<size_t>(kMaxPipelineManifestFileBytes) + 16u, 0u);
    std::memcpy(huge.data(), valid_raw.data(), kPipelineManifestHeaderBytes);
    expect_fail(huge);
  }

  const size_t rec = kPipelineManifestHeaderBytes;

  // Invalid vs_source == kDummyDepth (1) and unknown (99).
  {
    std::vector<uint8_t> bad = valid_raw;
    bad[rec + 0u] = static_cast<uint8_t>(PipelineShaderSource::kDummyDepth);
    PatchManifestCrc(bad);
    expect_fail(bad);
  }
  {
    std::vector<uint8_t> bad = valid_raw;
    bad[rec + 0u] = 99u;
    PatchManifestCrc(bad);
    expect_fail(bad);
  }

  // Invalid ps_source == 99.
  {
    std::vector<uint8_t> bad = valid_raw;
    bad[rec + 1u] = 99u;
    PatchManifestCrc(bad);
    expect_fail(bad);
  }

  // Unknown flags2 bits & reserved tail bytes.
  {
    std::vector<uint8_t> bad = valid_raw;
    bad[rec + 3u] |= 0x80u;
    PatchManifestCrc(bad);
    expect_fail(bad);
  }
  {
    std::vector<uint8_t> bad = valid_raw;
    bad[rec + 106u] = 1u;
    PatchManifestCrc(bad);
    expect_fail(bad);
  }

  // Invalid topology (3 and 99).
  {
    std::vector<uint8_t> bad = valid_raw;
    bad[rec + 103u] = 3u;
    PatchManifestCrc(bad);
    expect_fail(bad);
  }
  {
    std::vector<uint8_t> bad = valid_raw;
    bad[rec + 103u] = 99u;
    PatchManifestCrc(bad);
    expect_fail(bad);
  }

  // Invalid slope_bias_scale (0 and 9).
  {
    std::vector<uint8_t> bad = valid_raw;
    bad[rec + 104u] = 0u;
    PatchManifestCrc(bad);
    expect_fail(bad);
  }
  {
    std::vector<uint8_t> bad = valid_raw;
    bad[rec + 104u] = 9u;
    PatchManifestCrc(bad);
    expect_fail(bad);
  }

  // Invalid main_depth_kind (2 and 3; NativeDepthFormatKind only defines 0 and 1).
  {
    std::vector<uint8_t> bad = valid_raw;
    bad[rec + 105u] = 2u;
    PatchManifestCrc(bad);
    expect_fail(bad);
  }
  {
    std::vector<uint8_t> bad = valid_raw;
    bad[rec + 105u] = 3u;
    PatchManifestCrc(bad);
    expect_fail(bad);
  }

  // Load-time deduplication + zero-normalization of a raw valid 2-entry D4PM file.
  {
    std::vector<uint8_t> dup = valid_raw;
    dup.insert(dup.end(), valid_raw.begin() + static_cast<std::ptrdiff_t>(rec), valid_raw.end());
    WriteLeU32(dup, 12u, 2u);
    // Clear has_color (bit 0) and has_depth (bit 1) on both records, set ps_source = kDummyDepth,
    // and leave dirty color_fmt / depth_fmt / ps_key on record 1 only; both must normalize equal.
    const size_t r0 = rec;
    const size_t r1 = rec + kPipelineManifestRecordBytes;
    dup[r0 + 1u] = static_cast<uint8_t>(PipelineShaderSource::kDummyDepth);
    dup[r1 + 1u] = static_cast<uint8_t>(PipelineShaderSource::kDummyDepth);
    dup[r0 + 2u] &= static_cast<uint8_t>(~0x03u);
    dup[r1 + 2u] &= static_cast<uint8_t>(~0x03u);
    dup[r1 + 36u] ^= 0xFFu;  // dirty ps_key byte on record 1
    WriteLeU32(dup, r1 + 68u, 777u);  // dirty color_fmt on record 1
    WriteLeU32(dup, r1 + 72u, 888u);  // dirty depth_fmt on record 1
    PatchManifestCrc(dup);
    CHECK(WriteRawFile(bad_path, dup));

    std::vector<Tier2PipelineContentKey> out;
    CHECK(LoadPipelineManifest(bad_path, out));
    CHECK(out.size() == 1u);
    if (out.size() == 1u) {
      CHECK(!out[0].has_color);
      CHECK(out[0].color_fmt == 0);
      CHECK(out[0].blend_key == NativeBlendKey{});
      CHECK(!out[0].has_depth);
      CHECK(out[0].depth_fmt == 0);
      CHECK(out[0].ds_key == Tier2DepthStencilKey{});
      CHECK(out[0].ps_source == PipelineShaderSource::kDummyDepth);
      CHECK(out[0].ps_key == Sha256Digest{});
    }
  }

  std::filesystem::remove_all(tmp_root, ec);
}

void TestCanonicalizeAndValidateContentKey() {
  const Tier2PipelineContentKeyHash hasher{};

  // Active rich key is already canonical and valid.
  const Tier2PipelineContentKey rich = MakeRichKey(101u);
  CHECK(IsValidTier2PipelineContentKey(rich));
  CHECK(CanonicalizeTier2PipelineContentKey(rich) == rich);
  CHECK(hasher(CanonicalizeTier2PipelineContentKey(rich)) == hasher(rich));

  // !has_color clears color_fmt and blend_key; kDummyDepth clears ps_key;
  // !enable_depth_bias clears bias bits and resets slope_bias_scale to 1.
  Tier2PipelineContentKey dirty_depth_only = MakeRichKey(102u);
  dirty_depth_only.ps_source = PipelineShaderSource::kDummyDepth;
  dirty_depth_only.ps_key = MakeDigest(900u);
  dirty_depth_only.has_color = false;
  dirty_depth_only.color_fmt = 77;
  dirty_depth_only.blend_key.enable_blend = true;
  dirty_depth_only.blend_key.color_src = 9u;
  dirty_depth_only.blend_key.write_mask = 0x05u;
  dirty_depth_only.rast_key.enable_depth_bias = false;
  dirty_depth_only.rast_key.depth_bias_constant_bits = 0x3F800000u;
  dirty_depth_only.rast_key.slope_scale_depth_bias_bits = 0x40000000u;
  dirty_depth_only.slope_bias_scale = 8u;

  const Tier2PipelineContentKey canon_depth_only =
      CanonicalizeTier2PipelineContentKey(dirty_depth_only);
  CHECK(canon_depth_only.ps_key == Sha256Digest{});
  CHECK(!canon_depth_only.has_color);
  CHECK(canon_depth_only.color_fmt == 0);
  CHECK(canon_depth_only.blend_key == NativeBlendKey{});
  CHECK(canon_depth_only.rast_key.depth_bias_constant_bits == 0u);
  CHECK(canon_depth_only.rast_key.slope_scale_depth_bias_bits == 0u);
  CHECK(canon_depth_only.slope_bias_scale == 1u);
  CHECK(CanonicalizeTier2PipelineContentKey(canon_depth_only) == canon_depth_only);

  // !has_depth clears depth_fmt, ds_key, and slope_bias_scale; enable_depth_bias normalizes -0.0f.
  Tier2PipelineContentKey dirty_color_only = MakeRichKey(103u);
  dirty_color_only.vs_source = PipelineShaderSource::kTier1Override;
  dirty_color_only.ps_source = PipelineShaderSource::kTier1Override;
  dirty_color_only.has_depth = false;
  dirty_color_only.depth_fmt = 46;
  dirty_color_only.ds_key.enable_depth_test = true;
  dirty_color_only.ds_key.enable_stencil_test = true;
  dirty_color_only.ds_key.depth_func = 2u;
  dirty_color_only.rast_key.enable_depth_bias = true;
  dirty_color_only.rast_key.depth_bias_constant_bits = 0x80000000u;
  dirty_color_only.rast_key.slope_scale_depth_bias_bits = 0x80000000u;
  dirty_color_only.slope_bias_scale = 6u;

  const Tier2PipelineContentKey canon_color_only =
      CanonicalizeTier2PipelineContentKey(dirty_color_only);
  CHECK(!canon_color_only.has_depth);
  CHECK(canon_color_only.depth_fmt == 0);
  CHECK(canon_color_only.ds_key == Tier2DepthStencilKey{});
  CHECK(canon_color_only.rast_key.depth_bias_constant_bits == 0u);
  CHECK(canon_color_only.rast_key.slope_scale_depth_bias_bits == 0u);
  CHECK(canon_color_only.slope_bias_scale == 1u);
  CHECK(CanonicalizeTier2PipelineContentKey(canon_color_only) == canon_color_only);

  // Active depth + depth bias normalizes -0.0f to 0u, preserves non-zero bias and clamps scale.
  Tier2PipelineContentKey neg_zero_bias = MakeRichKey(104u);
  neg_zero_bias.rast_key.enable_depth_bias = true;
  neg_zero_bias.rast_key.depth_bias_constant_bits = 0x80000000u;
  neg_zero_bias.rast_key.slope_scale_depth_bias_bits = std::bit_cast<uint32_t>(2.0f);
  neg_zero_bias.slope_bias_scale = 3u;
  const Tier2PipelineContentKey canon_neg_zero =
      CanonicalizeTier2PipelineContentKey(neg_zero_bias);
  CHECK(canon_neg_zero.rast_key.depth_bias_constant_bits == 0u);
  CHECK(canon_neg_zero.rast_key.slope_scale_depth_bias_bits == std::bit_cast<uint32_t>(2.0f));
  CHECK(canon_neg_zero.slope_bias_scale == 3u);

  {
    Tier2PipelineContentKey out_of_range = MakeRichKey(105u);
    out_of_range.slope_bias_scale = 0u;
    CHECK(!IsValidTier2PipelineContentKey(out_of_range));
    CHECK(CanonicalizeTier2PipelineContentKey(out_of_range).slope_bias_scale == 1u);
    out_of_range.slope_bias_scale = 9u;
    CHECK(!IsValidTier2PipelineContentKey(out_of_range));
    CHECK(CanonicalizeTier2PipelineContentKey(out_of_range).slope_bias_scale == 8u);
  }

  // Validation rejects invalid enum/range values.
  {
    Tier2PipelineContentKey bad = rich;
    bad.vs_source = PipelineShaderSource::kDummyDepth;
    CHECK(!IsValidTier2PipelineContentKey(bad));
  }
  {
    Tier2PipelineContentKey bad = rich;
    bad.vs_source = static_cast<PipelineShaderSource>(99u);
    CHECK(!IsValidTier2PipelineContentKey(bad));
  }
  {
    Tier2PipelineContentKey bad = rich;
    bad.ps_source = static_cast<PipelineShaderSource>(99u);
    CHECK(!IsValidTier2PipelineContentKey(bad));
  }
  {
    Tier2PipelineContentKey bad = rich;
    bad.topology = static_cast<NativePrimTopology>(3u);
    CHECK(!IsValidTier2PipelineContentKey(bad));
  }
  {
    Tier2PipelineContentKey bad = rich;
    bad.main_depth_kind = 2u;
    CHECK(!IsValidTier2PipelineContentKey(bad));
  }

  // Confirm 100% parity between CanonicalizeTier2PipelineContentKey and Save/LoadPipelineManifest.
  const std::filesystem::path tmp_root = MakeUniqueTempDir();
  std::error_code ec;
  std::filesystem::remove_all(tmp_root, ec);
  const std::filesystem::path path = tmp_root / "canon_parity.bin";

  const std::vector<Tier2PipelineContentKey> raw_inputs = {
      rich, dirty_depth_only, dirty_color_only, neg_zero_bias,
  };
  CHECK(SavePipelineManifest(path, raw_inputs));
  std::vector<Tier2PipelineContentKey> loaded;
  CHECK(LoadPipelineManifest(path, loaded));
  CHECK(loaded.size() == raw_inputs.size());
  if (loaded.size() == raw_inputs.size()) {
    for (size_t i = 0u; i < raw_inputs.size(); ++i) {
      const Tier2PipelineContentKey expected = CanonicalizeTier2PipelineContentKey(raw_inputs[i]);
      CHECK(loaded[i] == expected);
      CHECK(hasher(loaded[i]) == hasher(expected));
    }
  }
  std::filesystem::remove_all(tmp_root, ec);
}

void TestBuildTier2PipelineStateAndTargetTracker() {
  // 1) CanonicalDepthBiasFloatBits: +0.0f and -0.0f both map to 0u; non-zero floats preserve bits.
  CHECK(CanonicalDepthBiasFloatBits(0.0f) == 0u);
  CHECK(CanonicalDepthBiasFloatBits(-0.0f) == 0u);
  CHECK(CanonicalDepthBiasFloatBits(1.5f) == std::bit_cast<uint32_t>(1.5f));
  CHECK(CanonicalDepthBiasFloatBits(-0.00025f) == std::bit_cast<uint32_t>(-0.00025f));

  // 2) ComputeDepthBiasSlopeScale across disabled, 1x, 2x, 3x, asymmetric, clamp, and zero-guest.
  CHECK(ComputeDepthBiasSlopeScale(false, true, 3840u, 2160u, 1280u, 720u) == 1u);
  CHECK(ComputeDepthBiasSlopeScale(true, false, 3840u, 2160u, 1280u, 720u) == 1u);
  CHECK(ComputeDepthBiasSlopeScale(true, true, 1280u, 720u, 1280u, 720u) == 1u);
  CHECK(ComputeDepthBiasSlopeScale(true, true, 640u, 360u, 1280u, 720u) == 1u);
  CHECK(ComputeDepthBiasSlopeScale(true, true, 1920u, 1080u, 1280u, 720u) == 1u);
  CHECK(ComputeDepthBiasSlopeScale(true, true, 2560u, 1440u, 1280u, 720u) == 2u);
  CHECK(ComputeDepthBiasSlopeScale(true, true, 3840u, 2160u, 1280u, 720u) == 3u);
  CHECK(ComputeDepthBiasSlopeScale(true, true, 2048u, 720u, 1024u, 720u) == 2u);
  CHECK(ComputeDepthBiasSlopeScale(true, true, 16384u, 8192u, 1280u, 720u) == 8u);
  CHECK(ComputeDepthBiasSlopeScale(true, true, 1280u, 720u, 0u, 0u) == 8u);

  // 3) BuildTier2PipelineState full color+depth+bias, depth-only, color-only, and bias-disabled.
  Draw3DCmd draw{};
  draw.blend_key.enable_blend = true;
  draw.blend_key.color_src = 6u;
  draw.blend_key.color_dst = 7u;
  draw.blend_key.color_op = 0u;
  draw.blend_key.alpha_src = 1u;
  draw.blend_key.alpha_dst = 0u;
  draw.blend_key.alpha_op = 0u;
  draw.blend_key.write_mask = 0x0Eu;
  draw.ds_key.enable_depth_test = true;
  draw.ds_key.enable_depth_write = true;
  draw.ds_key.depth_func = 1u;
  draw.ds_key.enable_stencil_test = true;
  draw.ds_key.front_stencil_func = 2u;
  draw.ds_key.front_fail_op = 1u;
  draw.ds_key.front_pass_op = 2u;
  draw.ds_key.front_depth_fail_op = 3u;
  draw.ds_key.back_stencil_func = 4u;
  draw.ds_key.back_fail_op = 5u;
  draw.ds_key.back_pass_op = 6u;
  draw.ds_key.back_depth_fail_op = 7u;
  draw.ds_key.stencil_compare_mask = 0xA5u;
  draw.ds_key.stencil_write_mask = 0x5Au;
  draw.raster_key.cull_mode = 2u;
  draw.raster_key.front_face_cw = true;
  draw.raster_key.fill_wireframe = false;
  draw.raster_key.enable_depth_bias = true;
  draw.raster_key.depth_bias_constant = -0.0f;
  draw.raster_key.slope_scale_depth_bias = 1.25f;
  draw.raster_key.enable_depth_clip = false;
  draw.topology = NativePrimTopology::kLineList;

  {
    Tier2PipelineTargetInfo target{};
    target.has_color = true;
    target.color_fmt = 12;
    target.has_depth = true;
    target.depth_fmt = 46;
    target.depth_w = 3840u;
    target.depth_h = 2160u;
    target.depth_guest_w = 1280u;
    target.depth_guest_h = 720u;

    const Tier2PipelineState st = BuildTier2PipelineState(draw, target);
    CHECK(st.has_color);
    CHECK(st.color_fmt == 12);
    CHECK(st.has_depth);
    CHECK(st.depth_fmt == 46);
    CHECK(st.blend_key == draw.blend_key);
    CHECK(st.ds_key.enable_depth_test);
    CHECK(st.ds_key.enable_depth_write);
    CHECK(st.ds_key.depth_func == 1u);
    CHECK(st.ds_key.enable_stencil_test);
    CHECK(st.ds_key.front_stencil_func == 2u);
    CHECK(st.ds_key.front_fail_op == 1u);
    CHECK(st.ds_key.front_pass_op == 2u);
    CHECK(st.ds_key.front_depth_fail_op == 3u);
    CHECK(st.ds_key.back_stencil_func == 4u);
    CHECK(st.ds_key.back_fail_op == 5u);
    CHECK(st.ds_key.back_pass_op == 6u);
    CHECK(st.ds_key.back_depth_fail_op == 7u);
    CHECK(st.ds_key.stencil_compare_mask == 0xA5u);
    CHECK(st.ds_key.stencil_write_mask == 0x5Au);
    CHECK(st.rast_key.cull_mode == 2u);
    CHECK(st.rast_key.front_face_cw);
    CHECK(!st.rast_key.fill_wireframe);
    CHECK(st.rast_key.enable_depth_bias);
    CHECK(st.rast_key.depth_bias_constant_bits == 0u);  // -0.0f normalized to 0u
    CHECK(st.rast_key.slope_scale_depth_bias_bits == std::bit_cast<uint32_t>(1.25f));
    CHECK(!st.rast_key.enable_depth_clip);
    CHECK(st.topology == NativePrimTopology::kLineList);
    CHECK(st.slope_bias_scale == 3u);
  }

  // Depth-only (!has_color): clears color_fmt and blend_key, retains depth state and slope scale.
  {
    Tier2PipelineTargetInfo target{};
    target.has_color = false;
    target.color_fmt = 99;
    target.has_depth = true;
    target.depth_fmt = 46;
    target.depth_w = 2560u;
    target.depth_h = 1440u;
    target.depth_guest_w = 1280u;
    target.depth_guest_h = 720u;

    const Tier2PipelineState st = BuildTier2PipelineState(draw, target);
    CHECK(!st.has_color);
    CHECK(st.color_fmt == 0);
    CHECK(st.blend_key == NativeBlendKey{});
    CHECK(st.has_depth);
    CHECK(st.depth_fmt == 46);
    CHECK(st.ds_key.enable_depth_test);
    CHECK(st.slope_bias_scale == 2u);
  }

  // Color-only (!has_depth): clears depth_fmt and ds_key, forces slope_bias_scale == 1u.
  {
    Tier2PipelineTargetInfo target{};
    target.has_color = true;
    target.color_fmt = 28;
    target.has_depth = false;
    target.depth_fmt = 46;
    target.depth_w = 3840u;
    target.depth_h = 2160u;
    target.depth_guest_w = 1280u;
    target.depth_guest_h = 720u;

    const Tier2PipelineState st = BuildTier2PipelineState(draw, target);
    CHECK(st.has_color);
    CHECK(st.color_fmt == 28);
    CHECK(st.blend_key == draw.blend_key);
    CHECK(!st.has_depth);
    CHECK(st.depth_fmt == 0);
    CHECK(st.ds_key == Tier2DepthStencilKey{});
    CHECK(st.slope_bias_scale == 1u);
  }

  // Disabled depth bias zeroes bias bits even when float fields are non-zero.
  {
    Draw3DCmd no_bias = draw;
    no_bias.raster_key.enable_depth_bias = false;
    no_bias.raster_key.depth_bias_constant = 0.002f;
    no_bias.raster_key.slope_scale_depth_bias = 2.5f;
    Tier2PipelineTargetInfo target{};
    target.has_color = true;
    target.color_fmt = 12;
    target.has_depth = true;
    target.depth_fmt = 46;
    target.depth_w = 3840u;
    target.depth_h = 2160u;
    target.depth_guest_w = 1280u;
    target.depth_guest_h = 720u;

    const Tier2PipelineState st = BuildTier2PipelineState(no_bias, target);
    CHECK(!st.rast_key.enable_depth_bias);
    CHECK(st.rast_key.depth_bias_constant_bits == 0u);
    CHECK(st.rast_key.slope_scale_depth_bias_bits == 0u);
    CHECK(st.slope_bias_scale == 1u);
  }

  // 4) Tier2PipelineTargetTracker parity with ExecuteFrame kSetRt / kSetDs / kDraw3D.
  {
    Tier2PipelineTargetTracker tr{};
    tr.Reset(3840u, 2160u, 12, true, 46);
    bool depth_only = true;
    Tier2PipelineTargetInfo info = tr.ResolveDrawTargetInfo(0x82001000u, depth_only);
    CHECK(!depth_only);
    CHECK(info.has_color);
    CHECK(info.color_fmt == 12);
    CHECK(info.has_depth);
    CHECK(info.depth_fmt == 46);
    CHECK(info.depth_w == 3840u && info.depth_h == 2160u);
    CHECK(info.depth_guest_w == 1280u && info.depth_guest_h == 720u);

    // ps_handle == 0 on main RT+DS -> depth-only draw with matching depth.
    info = tr.ResolveDrawTargetInfo(0u, depth_only);
    CHECK(depth_only);
    CHECK(!info.has_color);
    CHECK(info.color_fmt == 0);
    CHECK(info.has_depth);
    CHECK(info.depth_fmt == 46);

    // Offscreen 640x360 RT while main 3840x2160 DS is bound -> depth dimension mismatch!
    SetRenderTargetCmd off_rt{};
    off_rt.has_color_target = true;
    off_rt.is_main_rt = false;
    off_rt.width = 640u;
    off_rt.height = 360u;
    off_rt.format = NativeTextureFormat::kR16G16B16A16Float;
    tr.ApplySetRt(off_rt, 28);
    CHECK(!tr.DepthMatchesColor());
    info = tr.ResolveDrawTargetInfo(0x82001000u, depth_only);
    CHECK(!depth_only);
    CHECK(info.has_color);
    CHECK(info.color_fmt == 28);
    CHECK(!info.has_depth);
    CHECK(info.depth_fmt == 0);

    // With mismatched offscreen RT and ps_handle == 0 -> neither color nor depth active (skip!).
    info = tr.ResolveDrawTargetInfo(0u, depth_only);
    CHECK(depth_only);
    CHECK(!info.has_color);
    CHECK(!info.has_depth);

    // Binding matching 640x360 offscreen DS restores depth match with 1:1 guest scale.
    SetDepthStencilCmd off_ds{};
    off_ds.enabled = true;
    off_ds.is_main_ds = false;
    off_ds.width = 640u;
    off_ds.height = 360u;
    tr.ApplySetDs(off_ds);
    CHECK(tr.DepthMatchesColor());
    info = tr.ResolveDrawTargetInfo(0x82001000u, depth_only);
    CHECK(!depth_only);
    CHECK(info.has_color && info.color_fmt == 28);
    CHECK(info.has_depth && info.depth_fmt == 46);
    CHECK(info.depth_w == 640u && info.depth_guest_w == 640u);
    CHECK(BuildTier2PipelineState(draw, info).slope_bias_scale == 1u);

    // Unbinding color RT (!has_color_target) forces depth_only even with non-zero ps_handle.
    SetRenderTargetCmd no_color{};
    no_color.has_color_target = false;
    no_color.width = 640u;
    no_color.height = 360u;
    tr.ApplySetRt(no_color, 0);
    CHECK(tr.DepthMatchesColor());
    info = tr.ResolveDrawTargetInfo(0x82001000u, depth_only);
    CHECK(depth_only);
    CHECK(!info.has_color && info.color_fmt == 0);
    CHECK(info.has_depth && info.depth_fmt == 46);

    // Full-screen (>= 1280x720) offscreen RT scales to render_w x render_h and matches main DS.
    SetDepthStencilCmd main_ds{};
    main_ds.enabled = true;
    main_ds.is_main_ds = true;
    main_ds.width = 1280u;
    main_ds.height = 720u;
    tr.ApplySetDs(main_ds);
    SetRenderTargetCmd fs_off_rt{};
    fs_off_rt.has_color_target = true;
    fs_off_rt.is_main_rt = false;
    fs_off_rt.width = 1280u;
    fs_off_rt.height = 720u;
    tr.ApplySetRt(fs_off_rt, 31);
    CHECK(tr.DepthMatchesColor());
    info = tr.ResolveDrawTargetInfo(0x82001000u, depth_only);
    CHECK(info.has_color && info.color_fmt == 31);
    CHECK(info.has_depth && info.depth_fmt == 46);
    CHECK(BuildTier2PipelineState(draw, info).slope_bias_scale == 3u);

    // Disabling DS clears depth match.
    SetDepthStencilCmd disable_ds{};
    disable_ds.enabled = false;
    tr.ApplySetDs(disable_ds);
    CHECK(!tr.DepthMatchesColor());

    // Zero-dim offscreen RT and DS both clamp to 1x1 and match each other.
    SetRenderTargetCmd zero_rt{};
    zero_rt.has_color_target = true;
    zero_rt.is_main_rt = false;
    zero_rt.width = 0u;
    zero_rt.height = 0u;
    tr.ApplySetRt(zero_rt, 12);
    SetDepthStencilCmd zero_ds{};
    zero_ds.enabled = true;
    zero_ds.is_main_ds = false;
    zero_ds.width = 0u;
    zero_ds.height = 0u;
    tr.ApplySetDs(zero_ds);
    CHECK(tr.DepthMatchesColor());
    info = tr.ResolveDrawTargetInfo(0x82001000u, depth_only);
    CHECK(info.has_color && info.has_depth);
    CHECK(info.depth_w == 1u && info.depth_h == 1u);
    CHECK(info.depth_guest_w == 1u && info.depth_guest_h == 1u);

    // When has_main_depth == false, main DS stays disabled, while offscreen DS still enables.
    tr.Reset(1280u, 720u, 12, false, 46);
    CHECK(!tr.DepthMatchesColor());
    tr.ApplySetDs(main_ds);
    CHECK(!tr.DepthMatchesColor());
    tr.ApplySetRt(off_rt, 28);
    tr.ApplySetDs(off_ds);
    CHECK(tr.DepthMatchesColor());
  }
}

}  // namespace

int main() {
  TestFilenameAndParallelPolicy();
  TestContentKeyHashAndEquality();
  TestRoundTripNormalizationDedupAndCap();
  TestCorruptionAndValidationRejections();
  TestCanonicalizeAndValidateContentKey();
  TestBuildTier2PipelineStateAndTargetTracker();
  if (g_failures != 0) {
    std::printf("FAILED: %d checks, %d failures\n", g_checks, g_failures);
    return 1;
  }
  std::printf("PASSED: %d checks, 0 failures\n", g_checks);
  return 0;
}
