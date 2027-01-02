// Persistent Tier 2 graphics pipeline recipe manifest ('D4PM') implementation.
// Zero SDL / zero SDK dependencies; POSIX-testable.
// No C++14 digit separators are used in this file.

#include "render/doa4_native_pso_manifest.h"

#include <algorithm>
#include <atomic>
#include <cstdio>
#include <cstring>
#include <fstream>
#include <functional>
#include <string>
#include <thread>
#include <unordered_set>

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

constexpr size_t Fnv1aInit() noexcept {
  if constexpr (sizeof(size_t) >= 8u) {
    return static_cast<size_t>(0xCBF29CE484222325ULL);
  } else {
    return static_cast<size_t>(0x811C9DC5u);
  }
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

constexpr size_t HashU32(size_t hash, uint32_t value) noexcept {
  hash = Fnv1aByte(hash, static_cast<uint8_t>(value & 0xFFu));
  hash = Fnv1aByte(hash, static_cast<uint8_t>((value >> 8u) & 0xFFu));
  hash = Fnv1aByte(hash, static_cast<uint8_t>((value >> 16u) & 0xFFu));
  hash = Fnv1aByte(hash, static_cast<uint8_t>((value >> 24u) & 0xFFu));
  return hash;
}

constexpr size_t HashBytes(size_t hash, const uint8_t* data, size_t len) noexcept {
  for (size_t i = 0u; i < len; ++i) {
    hash = Fnv1aByte(hash, data[i]);
  }
  return hash;
}

uint32_t ReadLeU32(const uint8_t* p) noexcept {
  return static_cast<uint32_t>(p[0]) | (static_cast<uint32_t>(p[1]) << 8u) |
         (static_cast<uint32_t>(p[2]) << 16u) | (static_cast<uint32_t>(p[3]) << 24u);
}

void AppendU8(std::vector<uint8_t>& out, uint8_t v) {
  out.push_back(v);
}

void AppendU32Le(std::vector<uint8_t>& out, uint32_t v) {
  out.push_back(static_cast<uint8_t>(v & 0xFFu));
  out.push_back(static_cast<uint8_t>((v >> 8u) & 0xFFu));
  out.push_back(static_cast<uint8_t>((v >> 16u) & 0xFFu));
  out.push_back(static_cast<uint8_t>((v >> 24u) & 0xFFu));
}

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

bool CanonicalizeContentKey(const Tier2PipelineContentKey& in,
                            Tier2PipelineContentKey& out) noexcept {
  if (!IsValidTier2PipelineContentKey(in)) {
    return false;
  }
  out = CanonicalizeTier2PipelineContentKey(in);
  return true;
}

void SerializeRecord(std::vector<uint8_t>& out, const Tier2PipelineContentKey& k) {
  AppendU8(out, static_cast<uint8_t>(k.vs_source));
  AppendU8(out, static_cast<uint8_t>(k.ps_source));

  const uint8_t flags = static_cast<uint8_t>(
      (k.has_color ? 0x01u : 0u) |
      (k.has_depth ? 0x02u : 0u) |
      (k.blend_key.enable_blend ? 0x04u : 0u) |
      (k.ds_key.enable_depth_test ? 0x08u : 0u) |
      (k.ds_key.enable_depth_write ? 0x10u : 0u) |
      (k.ds_key.enable_stencil_test ? 0x20u : 0u) |
      (k.rast_key.front_face_cw ? 0x40u : 0u) |
      (k.rast_key.fill_wireframe ? 0x80u : 0u));
  const uint8_t flags2 = static_cast<uint8_t>(
      (k.rast_key.enable_depth_bias ? 0x01u : 0u) |
      (k.rast_key.enable_depth_clip ? 0x02u : 0u));
  AppendU8(out, flags);
  AppendU8(out, flags2);

  out.insert(out.end(), k.vs_key.bytes, k.vs_key.bytes + 32u);
  out.insert(out.end(), k.ps_key.bytes, k.ps_key.bytes + 32u);

  AppendU32Le(out, static_cast<uint32_t>(k.color_fmt));
  AppendU32Le(out, static_cast<uint32_t>(k.depth_fmt));

  AppendU8(out, k.blend_key.color_src);
  AppendU8(out, k.blend_key.color_dst);
  AppendU8(out, k.blend_key.color_op);
  AppendU8(out, k.blend_key.alpha_src);
  AppendU8(out, k.blend_key.alpha_dst);
  AppendU8(out, k.blend_key.alpha_op);
  AppendU8(out, k.blend_key.write_mask);

  AppendU8(out, k.ds_key.depth_func);
  AppendU8(out, k.ds_key.front_stencil_func);
  AppendU8(out, k.ds_key.front_fail_op);
  AppendU8(out, k.ds_key.front_pass_op);
  AppendU8(out, k.ds_key.front_depth_fail_op);
  AppendU8(out, k.ds_key.back_stencil_func);
  AppendU8(out, k.ds_key.back_fail_op);
  AppendU8(out, k.ds_key.back_pass_op);
  AppendU8(out, k.ds_key.back_depth_fail_op);
  AppendU8(out, k.ds_key.stencil_compare_mask);
  AppendU8(out, k.ds_key.stencil_write_mask);

  AppendU8(out, k.rast_key.cull_mode);
  AppendU32Le(out, k.rast_key.depth_bias_constant_bits);
  AppendU32Le(out, k.rast_key.slope_scale_depth_bias_bits);

  AppendU8(out, static_cast<uint8_t>(k.topology));
  AppendU8(out, k.slope_bias_scale);
  AppendU8(out, k.main_depth_kind);
  AppendU8(out, 0u);
  AppendU8(out, 0u);
}

bool DeserializeRecord(const uint8_t* p, Tier2PipelineContentKey& out) noexcept {
  const uint8_t vs_raw = p[0];
  const uint8_t ps_raw = p[1];
  const uint8_t flags = p[2];
  const uint8_t flags2 = p[3];
  if ((flags2 & ~0x03u) != 0u) {
    return false;
  }
  if (p[106] != 0u || p[107] != 0u) {
    return false;
  }

  Tier2PipelineContentKey raw{};
  raw.vs_source = static_cast<PipelineShaderSource>(vs_raw);
  raw.ps_source = static_cast<PipelineShaderSource>(ps_raw);
  raw.has_color = (flags & 0x01u) != 0u;
  raw.has_depth = (flags & 0x02u) != 0u;
  raw.blend_key.enable_blend = (flags & 0x04u) != 0u;
  raw.ds_key.enable_depth_test = (flags & 0x08u) != 0u;
  raw.ds_key.enable_depth_write = (flags & 0x10u) != 0u;
  raw.ds_key.enable_stencil_test = (flags & 0x20u) != 0u;
  raw.rast_key.front_face_cw = (flags & 0x40u) != 0u;
  raw.rast_key.fill_wireframe = (flags & 0x80u) != 0u;
  raw.rast_key.enable_depth_bias = (flags2 & 0x01u) != 0u;
  raw.rast_key.enable_depth_clip = (flags2 & 0x02u) != 0u;

  std::memcpy(raw.vs_key.bytes, p + 4u, 32u);
  std::memcpy(raw.ps_key.bytes, p + 36u, 32u);

  raw.color_fmt = static_cast<int32_t>(ReadLeU32(p + 68u));
  raw.depth_fmt = static_cast<int32_t>(ReadLeU32(p + 72u));

  raw.blend_key.color_src = p[76];
  raw.blend_key.color_dst = p[77];
  raw.blend_key.color_op = p[78];
  raw.blend_key.alpha_src = p[79];
  raw.blend_key.alpha_dst = p[80];
  raw.blend_key.alpha_op = p[81];
  raw.blend_key.write_mask = p[82];

  raw.ds_key.depth_func = p[83];
  raw.ds_key.front_stencil_func = p[84];
  raw.ds_key.front_fail_op = p[85];
  raw.ds_key.front_pass_op = p[86];
  raw.ds_key.front_depth_fail_op = p[87];
  raw.ds_key.back_stencil_func = p[88];
  raw.ds_key.back_fail_op = p[89];
  raw.ds_key.back_pass_op = p[90];
  raw.ds_key.back_depth_fail_op = p[91];
  raw.ds_key.stencil_compare_mask = p[92];
  raw.ds_key.stencil_write_mask = p[93];

  raw.rast_key.cull_mode = p[94];
  raw.rast_key.depth_bias_constant_bits = ReadLeU32(p + 95u);
  raw.rast_key.slope_scale_depth_bias_bits = ReadLeU32(p + 99u);

  raw.topology = static_cast<NativePrimTopology>(p[103]);
  raw.slope_bias_scale = p[104];
  raw.main_depth_kind = p[105];

  return CanonicalizeContentKey(raw, out);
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
#ifdef _WIN32
  if (ec) {
    if (MoveFileExW(tmp_path.c_str(), final_path.c_str(),
                    MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH) != 0) {
      ec.clear();
    }
  }
#endif
  if (ec) {
    std::error_code rm_ec;
    std::filesystem::remove(tmp_path, rm_ec);
    return false;
  }
  return true;
}

}  // namespace

bool IsValidTier2PipelineContentKey(const Tier2PipelineContentKey& in) noexcept {
  const uint8_t vs_raw = static_cast<uint8_t>(in.vs_source);
  const uint8_t ps_raw = static_cast<uint8_t>(in.ps_source);
  const uint8_t topo_raw = static_cast<uint8_t>(in.topology);
  return (vs_raw == static_cast<uint8_t>(PipelineShaderSource::kDiskCache) ||
          vs_raw == static_cast<uint8_t>(PipelineShaderSource::kTier1Override)) &&
         (ps_raw <= static_cast<uint8_t>(PipelineShaderSource::kTier1Override)) &&
         (topo_raw <= static_cast<uint8_t>(NativePrimTopology::kPointList)) &&
         (in.slope_bias_scale >= 1u && in.slope_bias_scale <= 8u) &&
         (in.main_depth_kind <= static_cast<uint8_t>(NativeDepthFormatKind::kD32FloatS8));
}

Tier2PipelineContentKey CanonicalizeTier2PipelineContentKey(
    const Tier2PipelineContentKey& in) noexcept {
  Tier2PipelineContentKey norm = in;
  if (norm.ps_source == PipelineShaderSource::kDummyDepth) {
    norm.ps_key = Sha256Digest{};
  }
  if (!norm.has_color) {
    norm.color_fmt = 0;
    norm.blend_key = NativeBlendKey{};
  }
  if (!norm.has_depth) {
    norm.depth_fmt = 0;
    norm.ds_key = Tier2DepthStencilKey{};
  }
  if (!norm.rast_key.enable_depth_bias) {
    norm.rast_key.depth_bias_constant_bits = 0u;
    norm.rast_key.slope_scale_depth_bias_bits = 0u;
  } else {
    if (norm.rast_key.depth_bias_constant_bits == 0x80000000u) {
      norm.rast_key.depth_bias_constant_bits = 0u;
    }
    if (norm.rast_key.slope_scale_depth_bias_bits == 0x80000000u) {
      norm.rast_key.slope_scale_depth_bias_bits = 0u;
    }
  }
  if (!norm.has_depth || !norm.rast_key.enable_depth_bias) {
    norm.slope_bias_scale = 1u;
  } else {
    norm.slope_bias_scale = std::clamp<uint8_t>(norm.slope_bias_scale, 1u, 8u);
  }
  return norm;
}

size_t Tier2PipelineContentKeyHash::operator()(
    const Tier2PipelineContentKey& k) const noexcept {
  size_t hash = Fnv1aInit();
  hash = Fnv1aByte(hash, static_cast<uint8_t>(k.vs_source));
  hash = HashBytes(hash, k.vs_key.bytes, sizeof(k.vs_key.bytes));
  hash = Fnv1aByte(hash, static_cast<uint8_t>(k.ps_source));
  hash = HashBytes(hash, k.ps_key.bytes, sizeof(k.ps_key.bytes));
  hash = HashU32(hash, static_cast<uint32_t>(k.color_fmt));
  hash = Fnv1aByte(hash, static_cast<uint8_t>(k.has_color ? 1u : 0u));
  hash = HashU32(hash, static_cast<uint32_t>(k.depth_fmt));
  hash = Fnv1aByte(hash, static_cast<uint8_t>(k.has_depth ? 1u : 0u));
  hash = Fnv1aByte(hash, static_cast<uint8_t>(k.blend_key.enable_blend ? 1u : 0u));
  hash = Fnv1aByte(hash, k.blend_key.color_src);
  hash = Fnv1aByte(hash, k.blend_key.color_dst);
  hash = Fnv1aByte(hash, k.blend_key.color_op);
  hash = Fnv1aByte(hash, k.blend_key.alpha_src);
  hash = Fnv1aByte(hash, k.blend_key.alpha_dst);
  hash = Fnv1aByte(hash, k.blend_key.alpha_op);
  hash = Fnv1aByte(hash, k.blend_key.write_mask);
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
  hash = Fnv1aByte(hash, k.main_depth_kind);
  return hash;
}

bool LoadPipelineManifest(const std::filesystem::path& path,
                          std::vector<Tier2PipelineContentKey>& out_entries) {
  out_entries.clear();
  if (path.empty()) {
    return false;
  }

  std::error_code ec;
  const uint64_t fsize = std::filesystem::file_size(path, ec);
  if (ec || fsize < kPipelineManifestHeaderBytes || fsize > kMaxPipelineManifestFileBytes) {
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
  const uint32_t record_bytes = ReadLeU32(raw.data() + 16u);
  const uint32_t stored_crc = ReadLeU32(raw.data() + 20u);

  if (magic != kPipelineManifestMagic || format_version != kPipelineManifestFormatVersion ||
      translator_version != kTranslatorVersion || record_bytes != kPipelineManifestRecordBytes ||
      entry_count > kMaxPipelineManifestEntries) {
    return false;
  }
  const uint64_t expected_size =
      static_cast<uint64_t>(kPipelineManifestHeaderBytes) +
      static_cast<uint64_t>(entry_count) * static_cast<uint64_t>(kPipelineManifestRecordBytes);
  if (expected_size != fsize) {
    return false;
  }

  const size_t payload_bytes = static_cast<size_t>(fsize - kPipelineManifestHeaderBytes);
  uint32_t crc_state = ComputeCrc32(raw.data(), 20u);
  crc_state = ComputeCrc32(raw.data() + kPipelineManifestHeaderBytes, payload_bytes, crc_state);
  if (FinalizeCrc32(crc_state) != stored_crc) {
    return false;
  }

  std::vector<Tier2PipelineContentKey> loaded;
  loaded.reserve(entry_count);
  std::unordered_set<Tier2PipelineContentKey, Tier2PipelineContentKeyHash> seen;
  seen.reserve(entry_count);

  const uint8_t* p = raw.data() + kPipelineManifestHeaderBytes;
  for (uint32_t i = 0u; i < entry_count; ++i) {
    Tier2PipelineContentKey entry{};
    if (!DeserializeRecord(p + static_cast<size_t>(i) * kPipelineManifestRecordBytes, entry)) {
      return false;
    }
    if (seen.insert(entry).second) {
      loaded.push_back(entry);
    }
  }

  out_entries = std::move(loaded);
  return true;
}

bool SavePipelineManifest(const std::filesystem::path& path,
                          const std::vector<Tier2PipelineContentKey>& entries) {
  if (path.empty() || !path.has_filename()) {
    return false;
  }

  const size_t reserve_count = std::min<size_t>(entries.size(), kMaxPipelineManifestEntries);
  std::vector<Tier2PipelineContentKey> unique_entries;
  unique_entries.reserve(reserve_count);
  std::unordered_set<Tier2PipelineContentKey, Tier2PipelineContentKeyHash> seen;
  seen.reserve(reserve_count);

  for (const Tier2PipelineContentKey& raw_entry : entries) {
    Tier2PipelineContentKey norm{};
    if (!CanonicalizeContentKey(raw_entry, norm)) {
      return false;
    }
    if (unique_entries.size() >= kMaxPipelineManifestEntries) {
      continue;
    }
    if (seen.insert(norm).second) {
      unique_entries.push_back(norm);
    }
  }

  const uint64_t total_bytes =
      static_cast<uint64_t>(kPipelineManifestHeaderBytes) +
      static_cast<uint64_t>(unique_entries.size()) *
          static_cast<uint64_t>(kPipelineManifestRecordBytes);
  if (total_bytes > kMaxPipelineManifestFileBytes) {
    return false;
  }

  std::vector<uint8_t> payload;
  payload.reserve(unique_entries.size() * kPipelineManifestRecordBytes);
  for (const Tier2PipelineContentKey& entry : unique_entries) {
    SerializeRecord(payload, entry);
  }

  std::vector<uint8_t> file_bytes;
  file_bytes.reserve(static_cast<size_t>(total_bytes));
  AppendU32Le(file_bytes, kPipelineManifestMagic);
  AppendU32Le(file_bytes, kPipelineManifestFormatVersion);
  AppendU32Le(file_bytes, kTranslatorVersion);
  AppendU32Le(file_bytes, static_cast<uint32_t>(unique_entries.size()));
  AppendU32Le(file_bytes, kPipelineManifestRecordBytes);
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

}  // namespace doa4::native_render
