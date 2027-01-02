// DOA ONLINE custom costumes: pure binary v2 Costume Catalog codec and remote-pick resolution engine
// (docs/superpowers/specs/2026-12-04-rpo-custom-costumes-design.md §5.2–5.3).
//
// Portable: standard library only, no OS/SDK headers. Every client encodes its installed non-retail costumes
// (Extras retail additions, colour costumes, DOAX2 swimsuits, DOA2U outfits, and replacing extras) into a compact
// deterministic binary blob (capped at kMaxCatalogBytes) relayed opaquely by d4ro. Remote picks are resolved by
// (character, 20-byte SHA-1 identity, variant) onto this PC's local model index, falling back to COS 1's retail model
// (retail_first_model[c]) whenever an entry is unowned locally, out of variant bounds, or requires unbuilt Extras
// startup copies (Helena Opera / Kokoro Kimonos).
#pragma once

#include <array>
#include <cstddef>
#include <cstdint>
#include <map>
#include <optional>
#include <span>
#include <vector>

namespace doa4::rpo::catalog {

inline constexpr uint8_t kCatalogVersion = 3;
inline constexpr uint8_t kFlagRandomSelectAccessories = 0x01u;
inline constexpr size_t kMaxCatalogBytes = 32768;
inline constexpr uint8_t kCharCount = 25;
inline constexpr size_t kMaxRetailCostumes = 32;

inline constexpr uint8_t kHelenaChar = 7;
inline constexpr uint8_t kKokoroChar = 10;
inline constexpr uint8_t kChristieChar = 20;
inline constexpr uint8_t kAlpha152Char = 16;

enum class EntryKind : uint8_t {
  kRetailAddition = 0,
  kCustomAppended = 1,
  kCustomReplaced = 2,
};

// Source game set for custom entries (packed into bits 2..3 of packed_kind in v3; kRetailAddition always uses 0 = DOA4).
enum class EntryCategory : uint8_t {
  kDoa2u = 0,
  kDoa3 = 1,
  kDoax2 = 2,
  kCustom = 3,
};

struct CatalogEntry {
  uint8_t character = 0;
  EntryKind kind = EntryKind::kCustomAppended;
  uint8_t costume_index = 0;
  uint8_t first_model = 0;
  uint8_t underwear = 1;
  uint8_t rows = 1;
  std::array<uint8_t, 20> identity{};
  uint8_t retail_model = 0;
  uint8_t default_row = 0;
  EntryCategory category = EntryCategory::kDoa2u;

  bool operator==(const CatalogEntry&) const = default;
};

struct Catalog {
  std::vector<CatalogEntry> entries;
  bool random_select_accessories = false;

  bool operator==(const Catalog&) const = default;
};

// Encodes `cat` into binary v3 format (3-byte header: version=3, flags, char_count; charId groups sorted ascending;
// intra-character entry order preserved; `category` packed into bits 2..3 and `default_row` into bits 4..7 of
// packed_kind). Returns an empty vector if any entry violates format invariants or size exceeds kMaxCatalogBytes.
std::vector<uint8_t> Encode(const Catalog& cat);

// Decodes and strictly validates a binary v3 catalog payload. Returns std::nullopt on any malformed, truncated,
// stale v1/v2, unknown flag bit, out-of-range, non-zero retail category bits, unsorted, overlapping, oversized, or
// trailing-byte input.
std::optional<Catalog> Decode(std::span<const uint8_t> bytes);

struct LocalStartupFacts {
  bool helena_opera_copies = false;
  bool kokoro_kimonos_copies = false;
  std::array<uint8_t, 25> retail_max{};
  std::array<uint8_t, 25> retail_first_model{};
  std::array<uint32_t, 25> image_records{};
  // Unmodified image retail model (variant 0) per (character, retail costume slot < retail_max[c]), captured before
  // Apply/ApplyExcept overwrites any kCustomReplaced slot. 255 = uncaptured/invalid.
  std::array<std::array<uint8_t, kMaxRetailCostumes>, 25> retail_models = [] {
    std::array<std::array<uint8_t, kMaxRetailCostumes>, 25> a{};
    for (auto& row : a) row.fill(255u);
    return a;
  }();
};

struct LocalCustomTarget {
  uint8_t first_model = 0;
  uint8_t underwear = 1;
  uint8_t rows = 1;
  uint8_t default_row = 0;

  bool operator==(const LocalCustomTarget&) const = default;
};

struct LocalIndex {
  Catalog catalog;
  LocalStartupFacts facts;
  std::array<std::map<std::array<uint8_t, 20>, LocalCustomTarget>, 25> by_identity;
};

LocalIndex BuildLocalIndex(const Catalog& local_cat, const LocalStartupFacts& facts);

struct PeerLookup {
  const CatalogEntry* entry = nullptr;
  uint8_t variant = 0;
};

PeerLookup FindByModel(const Catalog& peer_cat, uint8_t character, uint8_t sender_model);
const CatalogEntry* FindByCostume(const Catalog& peer_cat, uint8_t character, uint8_t sender_costume);

struct ResolvedPick {
  uint8_t model = 0;
  bool is_non_retail = false;
  bool used_fill_in = false;

  bool operator==(const ResolvedPick&) const = default;
};

// Resolves a remote peer's (character, sender_model) onto this PC's local model index (Mode 3 room-roster path).
ResolvedPick ResolveRemoteModel(const LocalIndex& local, const Catalog* peer_cat, uint8_t character,
                                uint8_t sender_model);

// Resolves a remote peer's (character, sender_costume, variant) onto this PC's local model index (shared-select path).
// Returns std::nullopt for pure retail costumes (sender_costume < retail_max[character] and not replaced in peer_cat or
// locally via kCustomReplaced) or out-of-range/none inputs so callers never confuse model 0 with retail pass-through.
// Returns ResolvedPick{unmodified_retail_model, false, false} when a vanilla remote pick hits a retail slot overwritten
// locally by kCustomReplaced, or ResolvedPick{..., true, ...} for any non-retail costume.
std::optional<ResolvedPick> ResolveRemoteCostume(const LocalIndex& local, const Catalog* peer_cat, uint8_t character,
                                                 uint8_t sender_costume, uint8_t variant);

// Returns total selectable costume count for `character` given `retail_max` plus appended/retail-addition catalog
// entries (excluding kCustomReplaced, which overwrite existing retail slots), capped at 255.
uint8_t TotalCountFor(const Catalog* cat, uint8_t character, uint8_t retail_max);

// Returns true iff any entry in `cat` has DOA2U multi-variant dimensions (rows > 1 || underwear > 1).
bool HasAnyOutfits(const Catalog& cat);

// Returns true iff any character has at least two distinct source categories (DOA4 / DOA2U / DOA3 / DOAX2 / CUSTOM).
bool HasAnyMultiCategory(const Catalog& cat, std::span<const uint8_t> retail_max);

// Returns true iff any active fighter in the match wears a non-retail costume (independent of spectators).
bool MatchNeedsCustomSync(std::span<const ResolvedPick> active_fighters);

}  // namespace doa4::rpo::catalog
