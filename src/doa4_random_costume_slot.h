// Pure per-character RANDOM costume slot & variant policy module (no SDK / rex headers).
//
// Governs:
// - Mapping between real costume counts (capped at kMaxRealCostumes = 254) and select-list counts (+1 for RANDOM).
// - Confirm-button underwear decode (A/X/Y/Start + Lei Fang's Y+held confirm sites).
// - DOA2U format 2 outfit parts policy: hairstyles roll uniformly; Leon (charId 8) accessories never roll randomly and
//   keep original retail DOA2U glasses on leo03 (g1) / leo04 (g2) / leo06 (g3) and none elsewhere.
// - Retail DOA4 hairstyle variant table (verified against retail default.xex costume tables): only genuine hairstyle
//   variants (Kasumi cos 0..6, Lei Fang cos 0..6 incl. Y+held) are rolled; masks/glasses/body swaps (Lisa, Hitomi cos 8)
//   stay at variant 0.
// - Unified RollRandomCostumeAndVariant used by main select (sub_82523120 / Mode 3) and the in-room quick picker.

#pragma once

#include <array>
#include <cstdint>
#include <functional>
#include <optional>
#include <span>
#include <utility>
#include <vector>

#include "doa4_library.h"

namespace doa4::random_costume_slot {

// Real costumes are bounded to 0..253 (at most 254), reserving index actual_count (<= 254) for the live RANDOM cursor,
// 0xFE (254) for the committed sentinel in 0x831030BC, and 0xFF (255) untouched as DOA4's empty/OOB marker.
inline constexpr uint32_t kMaxRealCostumes = 254;
inline constexpr uint8_t kRandomCostumeSentinel = 0xFE;

// Appends the RANDOM row when a character has at least one real costume (0 -> 0, else min(actual, 254) + 1 <= 255).
uint32_t ListCountWithRandom(uint32_t actual_count);

// Strips the appended RANDOM row back to the real costume count (0 -> 0, 1 -> 1, >= 2 -> list_count - 1).
uint32_t ActualCountFromList(uint32_t list_count);

// True when `costume` points at the appended RANDOM row (`list_count >= 2 && costume == list_count - 1`).
bool IsRandomCursor(uint32_t costume, uint32_t list_count);

// Underwear button index (0=A, 1=X, 2=Y, 3=Start) from a sub_82525848 confirm call's (lr, r5).
// Lei Fang's Y+held confirm sites pass r5 in 4..9 and map to Y (2); out-of-range values fall back to 0.
uint8_t UnderwearButtonFromConfirm(uint32_t lr, int r5);

enum class PartsKind : uint8_t { kNone = 0, kHairstyle = 1, kAccessory = 2, kColor = 3 };

struct PartsPolicy {
  PartsKind kind = PartsKind::kNone;
  uint8_t rows = 1;
  uint8_t underwear = 1;
  uint8_t default_row = 0;
  bool operator==(const PartsPolicy&) const = default;
};

// Derives a format 2 outfit's parts policy from its parsed manifest record.
PartsPolicy PolicyFromOutfit(const library::Outfit& outfit);

// Derives a remote peer's format 2 outfit policy from its client catalog entry.
// `is_color_rows` is true for colour-grouped swimsuit rows (Category::kDoax2), which always roll colour variants
// regardless of the random-accessories/hairstyles option.
PartsPolicy PolicyFromRemoteCatalogEntry(uint8_t character, uint8_t underwear, uint8_t rows, uint8_t default_row,
                                         bool is_color_rows = false);

// Startup registry of local format 2 outfit policies keyed by (character, first_model).
// Threading contract: written once on the startup thread before any guest code runs (InstallLobbyCostumes) and
// read-only afterwards from any guest thread.
void SetLocalPolicies(int character, std::vector<std::pair<int, PartsPolicy>> by_first_model);
void ClearLocalPolicies();
std::optional<PartsPolicy> LocalPolicyOf(int character, int first_model);

// Startup registry of unmodified retail XEX costume maxima (costume_lists::kMax, 25 bytes), captured unconditionally
// in OnPostLoadXexImage before SetUpExtras / SetUpSuits so both offline play and DOA ONLINE rooms know exact
// retail_max[c]. Threading contract: single-thread startup-write, read-only afterwards.
void SetRetailMax(std::span<const uint8_t> kmax_bytes);
uint8_t RetailMaxOf(uint8_t character);

struct RetailHairstyles {
  std::array<uint8_t, 12> variants{};
  uint8_t count = 0;
};

// Verified retail DOA4 hairstyle variant indices for (character, costume) bounded by `< var_count`.
// Returns { {0}, 1 } for single-variant costumes and for retail accessory/mask/glasses/body-swap variants.
RetailHairstyles RetailHairstyleVariants(uint8_t character, uint8_t costume, uint8_t var_count);

// Verified retail DOA4 hairstyle AND accessory/mask/glasses variant indices for (character, costume) bounded by
// `< var_count` (used when `random_accessories_and_hair` is enabled and no live guest-memory deduplication is supplied).
RetailHairstyles RetailRandomVariants(uint8_t character, uint8_t costume, uint8_t var_count);

struct RollInput {
  uint8_t character = 0;
  uint32_t actual_count = 0;
  uint8_t retail_max = 0;
  uint8_t underwear_button = 0;
  std::optional<uint8_t> avoid_costume;
  // Optional subset of real costume indices (used when a Costume Set Filter category other than ALL is active).
  // Empty = roll uniformly from [0, min(actual_count, kMaxRealCostumes)).
  std::vector<uint8_t> allowed_costumes;
  // When true, random select may roll alternate hairstyles and accessories (retail DOA4 hairstyles/masks/glasses,
  // DOA2U/DOA3 hairstyles and Leon glasses). When false, only default variants/retail-default accessories are used
  // (colour-grouped swimsuit rows still roll their colourway).
  bool random_accessories_and_hair = false;
  // Optional classifier returning true when a real costume index belongs to the DOAX2 set; used to cap DOAX2
  // swimwear odds on Christie, Kokoro, and Lisa to match the other DOAX2 girls when rolling mixed pools.
  std::function<bool(uint8_t)> is_doax2;
};

struct CostumeMeta {
  std::optional<PartsPolicy> doa2u;
  uint8_t retail_var_count = 1;
  // Optional runtime-deduplicated retail variant indices read from guest kListTable/kVarTable.
  std::optional<RetailHairstyles> distinct_retail_variants;
};

struct RollResult {
  uint8_t costume = 0;
  uint8_t variant = 0;
  bool operator==(const RollResult&) const = default;
};

// Uniformly rolls a real costume in [0, min(actual_count, kMaxRealCostumes)) and its variant according to the DOA2U
// parts policy or retail variant table. Avoids `avoid_costume` deterministically (+1 mod pool) when pool > 1.
RollResult RollRandomCostumeAndVariant(const RollInput& in, const std::function<CostumeMeta(uint8_t)>& lookup_meta,
                                       const std::function<uint32_t()>& draw31);

// Rolls a variant for Random Character (?) picks:
// - DOA2U/DOA3/DOAX2 format 2 outfits: colour-grouped rows (`kColor`) always roll uniformly; `kHairstyle` and
//   `kAccessory` roll uniformly iff `random_accessories_and_hair` is true, else stay on `default_row * max(underwear, 1)`.
// - Retail DOA4 costumes (`costume < retail_max`): roll uniformly from `distinct_retail_variants` (or
//   `RetailRandomVariants`) iff `random_accessories_and_hair` is true, else 0.
uint8_t RollRandomCharacterVariant(uint8_t character, uint8_t costume, uint8_t retail_max, const CostumeMeta& meta,
                                   bool random_accessories_and_hair, const std::function<uint32_t()>& draw31);

// Policy-only convenience overload for format 2 outfits (colour rows always roll; hairstyles/accessories roll iff
// `random_accessories_and_hair` is true, else `default_row * max(underwear, 1)`).
uint8_t RollRandomCharacterVariant(const std::optional<PartsPolicy>& policy, const std::function<uint32_t()>& draw31,
                                   bool random_accessories_and_hair = false);

// True exclusively for sub_82523120's Pass 2 Random Character (?) lookup call site (0x82523604); false for fixed /
// pre-resolved 0xFE slots (0x825231DC) and all other callers.
bool IsRandomCharacterLookupSite(uint32_t lr);

struct CommittedSlot {
  uint8_t team = 0;
  uint8_t idx = 0;
  uint8_t character = 0;
  uint8_t costume = 0;
  uint8_t variant = 0;
};

struct ResolvedRandomSlot {
  uint8_t team = 0;
  uint8_t idx = 0;
  uint8_t saved_button = 0;
  uint8_t rolled_costume = 0;
  uint8_t rolled_variant = 0;
};

struct SlotOwnerInfo {
  uint32_t actual_count = 0;
  uint8_t retail_max = 0;
  std::function<CostumeMeta(uint8_t)> lookup_meta;
  std::vector<uint8_t> allowed_costumes;
  bool random_accessories_and_hair = false;
  std::function<bool(uint8_t)> is_doax2;
};

// Pure committed-slot resolver for sub_82523120 (initial match start + offline Versus Fight Again rematches +
// DOA ONLINE Host shared select). First pass records all fixed non-0xFE committed (character, costume) pairs;
// second pass resolves every 0xFE slot (with character < 25) in order with mirror-match avoidance (preferring an
// opposing team's slot, else any prior slot of the same character) and returns the replacements + saved confirm
// buttons so the hook can transiently write rolled picks and restore 0xFE afterward.
std::vector<ResolvedRandomSlot> ResolveCommittedRandomSlots(
    std::span<const CommittedSlot> slots, const std::function<SlotOwnerInfo(const CommittedSlot&)>& owner_for,
    const std::function<uint32_t()>& draw31);

}  // namespace doa4::random_costume_slot
