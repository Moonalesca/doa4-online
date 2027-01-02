// Pure DOA2U virtual stage registry (0x40..0x7E), fingerprint parsing, and room stage intersection.
// Header-only and SDK-free so host tests, rpo_live, and live Stage Select hooks share one source of truth.
#pragma once

#include <algorithm>
#include <array>
#include <cstdint>
#include <functional>
#include <optional>
#include <span>
#include <string>
#include <string_view>
#include <vector>

#include "doa4_doa2u_stage_names.h"

namespace doa4::doa2u_stages {

inline constexpr uint8_t kVirtualStageMin = 0x40u;
inline constexpr uint8_t kVirtualStageMax = 0x7Eu;
inline constexpr uint8_t kVirtualStageDoa2uRandom = 0x7Eu;

inline constexpr uint8_t kVirtualFrozenPeaksUpper = 0x40u;
inline constexpr uint8_t kVirtualFrozenPeaksClear = 0x41u;
inline constexpr uint8_t kVirtualFrozenPeaksLower = 0x42u;
inline constexpr uint8_t kVirtualNewZackIsland = 0x43u;
inline constexpr uint8_t kVirtualAquarium = 0x44u;

struct StageDigest {
  std::string name;
  uint32_t stages_version = 0u;
  std::array<uint8_t, 32> fingerprint{};
  bool operator==(const StageDigest&) const = default;
};

struct Doa2uStageSpec {
  uint8_t id = 0u;
  std::string_view canonical_name;
  const char16_t* title_text = nullptr;       // native Stage Select title (replaces TATAMI, no box UI)
  const char16_t* picker_label = nullptr;     // optional tier pill above title (nullptr = no box UI)
  const char16_t* spectator_label = nullptr;  // spectator/Mode-3 Host pill when main banner is hidden
  uint8_t base_id = 0u;
  uint8_t variant_index = 0u;
  bool has_variants = false;
};

inline constexpr std::array<Doa2uStageSpec, 5> kDoa2uStageRegistry = {{
    {kVirtualFrozenPeaksUpper, "frozen_peaks", u"THE WHITE STORM", u"UPPER: BLIZZARD", u"THE WHITE STORM - BLIZZARD",
     kVirtualFrozenPeaksUpper, 0u, true},
    {kVirtualFrozenPeaksClear, "frozen_peaks", u"THE WHITE STORM", u"UPPER: CLEAR", u"THE WHITE STORM - CLEAR",
     kVirtualFrozenPeaksUpper, 1u, true},
    {kVirtualFrozenPeaksLower, "frozen_peaks", u"THE WHITE STORM", u"LOWER: BLUE CAVE", u"THE WHITE STORM - LOWER",
     kVirtualFrozenPeaksUpper, 2u, true},
    {kVirtualNewZackIsland, "new_zack_island", u"THE ISLAND", nullptr, u"THE ISLAND",
     kVirtualNewZackIsland, 0u, false},
    {kVirtualAquarium, "aquarium", u"THE AQUARIUM", nullptr, u"THE AQUARIUM",
     kVirtualAquarium, 0u, false},
}};

constexpr bool IsDoa2uVirtualStageId(uint8_t id) {
  return id >= kVirtualStageMin && id <= kVirtualStageMax;
}

constexpr bool IsDoa2uMatchStageId(uint8_t id) {
  return id >= kVirtualStageMin && id < kVirtualStageDoa2uRandom;
}

constexpr bool IsDoa2uRandomStageId(uint8_t id) {
  return id == kVirtualStageDoa2uRandom;
}

constexpr std::optional<Doa2uStageSpec> LookupVirtualStage(uint8_t id) {
  for (const auto& spec : kDoa2uStageRegistry) {
    if (spec.id == id) return spec;
  }
  return std::nullopt;
}

constexpr std::optional<uint8_t> BaseIdForCanonicalName(std::string_view name) {
  for (const auto& spec : kDoa2uStageRegistry) {
    if (spec.canonical_name == name) return spec.base_id;
  }
  return std::nullopt;
}

// Maps legacy offline dev folder names under custom_stages/slots/ to canonical virtual base IDs.
// Unknown dev folders receive sequential offline-only IDs 0x45..0x7D inside Install.
inline std::optional<uint8_t> BaseIdForSlotName(std::string_view slot_name) {
  std::string lower;
  lower.reserve(slot_name.size());
  for (char c : slot_name) {
    lower.push_back((c >= 'A' && c <= 'Z') ? static_cast<char>(c - 'A' + 'a') : c);
  }
  if (lower.find("frozen_peaks") != std::string::npos) return kVirtualFrozenPeaksUpper;
  if (lower.find("zack") != std::string::npos || lower.find("_bc") != std::string::npos) return kVirtualNewZackIsland;
  if (lower.find("aquarium") != std::string::npos || lower.find("_sea") != std::string::npos) return kVirtualAquarium;
  return std::nullopt;
}

// Cycles Frozen Peaks modes: 0x40 (Blizzard) <-> 0x41 (Clear) <-> 0x42 (Lower).
constexpr std::optional<uint8_t> CycleDoa2uStageVariant(uint8_t id, int dir) {
  if (dir == 0) return std::nullopt;
  if (id < kVirtualFrozenPeaksUpper || id > kVirtualFrozenPeaksLower) return std::nullopt;
  const uint8_t offset = static_cast<uint8_t>(id - kVirtualFrozenPeaksUpper);
  const uint8_t next = static_cast<uint8_t>((offset + (dir > 0 ? 1u : 2u)) % 3u);
  return static_cast<uint8_t>(kVirtualFrozenPeaksUpper + next);
}

constexpr uint8_t BaseDoa2uStageId(uint8_t id) {
  if (const auto spec = LookupVirtualStage(id)) return spec->base_id;
  return id;
}

inline std::optional<std::array<uint8_t, 32>> ParseFingerprintHex(std::string_view hex64) {
  if (hex64.size() != 64u) return std::nullopt;
  auto nibble = [](char c) -> int {
    if (c >= '0' && c <= '9') return c - '0';
    if (c >= 'a' && c <= 'f') return 10 + (c - 'a');
    if (c >= 'A' && c <= 'F') return 10 + (c - 'A');
    return -1;
  };
  std::array<uint8_t, 32> out{};
  for (size_t i = 0; i < 32u; ++i) {
    const int hi = nibble(hex64[i * 2u]);
    const int lo = nibble(hex64[i * 2u + 1u]);
    if (hi < 0 || lo < 0) return std::nullopt;
    out[i] = static_cast<uint8_t>((hi << 4) | lo);
  }
  return out;
}

// Order-independent subset check on (name, fingerprint); ignores stages_version and allows extra player stages.
inline bool HasMatchingStages(std::span<const StageDigest> player_stages,
                              std::span<const StageDigest> required_stages) {
  for (const auto& req : required_stages) {
    const bool found = std::any_of(player_stages.begin(), player_stages.end(), [&](const StageDigest& p) {
      return p.name == req.name && p.fingerprint == req.fingerprint;
    });
    if (!found) return false;
  }
  return true;
}

// Canonical stage names (kStageNames order first, then alphabetical for future stages) shared with identical
// (name, fingerprint) across local AND every member in other_members.
inline std::vector<std::string> ComputeRoomSharedStages(
    std::span<const StageDigest> local_stages, std::span<const uint32_t> other_members,
    const std::function<std::optional<std::vector<StageDigest>>(uint32_t)>& member_stages_of) {
  if (local_stages.empty()) return {};
  std::vector<std::vector<StageDigest>> peers;
  peers.reserve(other_members.size());
  if (!other_members.empty() && !member_stages_of) return {};
  for (uint32_t member : other_members) {
    auto stages = member_stages_of(member);
    if (!stages || stages->empty()) return {};
    peers.push_back(std::move(*stages));
  }

  std::vector<std::string> shared;
  for (const auto& cand : local_stages) {
    if (std::find(shared.begin(), shared.end(), cand.name) != shared.end()) continue;
    const bool all_have = std::all_of(peers.begin(), peers.end(), [&](const std::vector<StageDigest>& peer) {
      return std::any_of(peer.begin(), peer.end(), [&](const StageDigest& p) {
        return p.name == cand.name && p.fingerprint == cand.fingerprint;
      });
    });
    if (all_have) shared.push_back(cand.name);
  }
  if (shared.empty()) return {};

  auto rank = [](std::string_view name) -> size_t {
    const auto it = std::find(kStageNames.begin(), kStageNames.end(), name);
    return (it != kStageNames.end()) ? static_cast<size_t>(it - kStageNames.begin()) : kStageNames.size();
  };
  std::sort(shared.begin(), shared.end(), [&](const std::string& a, const std::string& b) {
    const size_t ra = rank(a), rb = rank(b);
    if (ra != rb) return ra < rb;
    return a < b;
  });
  return shared;
}

}  // namespace doa4::doa2u_stages
