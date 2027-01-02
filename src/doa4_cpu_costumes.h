// Random CPU costume & variant selection for offline Time Attack (Single & Tag), Survival (Single & Tag),
// and Story Mode (gated behind Extras -> doa4_story_random_cpu_costumes).
//
// Reads the live guest costume tables (kMaxTable, kLenTable, kListTable, kVarTable in doa4_costumes.h), which
// already contain every installed costume at runtime: retail, enabled Extras, Spartan-458 & Alpha-152 custom
// colours, and imported DOAX2 / DOA2U / DOA3 costumes. Empty placeholder slots (GuardState::empty_slot) and
// out-of-range model records are skipped.
//
// Two-stage uniform pick: first picks a valid costume uniformly, then picks one of that costume's valid
// variants uniformly, so multi-variant DOA2U outfits do not crowd out 1-variant retail/DOA3/DOAX2/colour
// costumes. Mirror-match avoidance matches retail behavior by excluding the player's current costume whenever
// another costume exists (falling back to excluding just the player's model when only 1 costume exists).
//
// Header-only (host-tested without the SDK in tests/host/cpu_costumes_host_test.cpp).
// Guest hooks live in src/doa4_cpu_costumes_hooks.cpp (and src/doa4_ta_tag_all_hooks.cpp for sub_823F5D50).

#pragma once

#include <algorithm>
#include <array>
#include <cstdint>
#include <optional>
#include <span>
#include <utility>
#include <vector>

#include "doa4_costumes.h"
#include "doa4_guest.h"
#include "doa4_random_costume.h"

namespace doa4::cpu_costumes {

// Verified guest addresses (generated/default/dead_or_alive_4_recomp.{21,33,34,78,106,122,129,134,142}.cpp).
inline constexpr uint32_t kGameModeAddr = 0x83035CC0;         // 3 = Story, 4 = Time Attack, 5 = Survival
inline constexpr uint32_t kTagFlagAddr = 0x8303683A;          // 0 = Single, 1 = Tag
inline constexpr uint32_t kPlayersAddr = 0x83033B40;          // 156 bytes/player; [0]==1 -> P1 side 0, else side 1
inline constexpr uint32_t kPlayerStride = 156;                // +1 charId, +2 model
inline constexpr uint32_t kTagPlayerCharsAddr = 0x83033B0C;   // side * 15 + {0, 1}
inline constexpr uint32_t kTagPlayerModelsAddr = 0x830366BC;  // side * 15 + {0, 1}
inline constexpr uint32_t kTagTeamStride = 15;
inline constexpr uint32_t kSinglePlayerRecAddr = 0x830ACFCC;  // +1 charId, +2 model (Survival Single & Story)
inline constexpr uint32_t kNumBoutsAddr = 0x830ACF8E;         // bout count in Story & Story-table Time Attack
inline constexpr uint32_t kOppCharsAddr = 0x830AD0F0;         // Time Attack Single [0..7] & Story mirror [0..N-1]
inline constexpr uint32_t kOppModelsAddr = 0x830AD034;        // Time Attack Single [0..7] & Story/cutscene mirror [0..N-1]
inline constexpr uint32_t kTeamTableAddr = 0x830AD108;        // side * 77 + fighter * 5: +0 charId, +1 model, +3 loadSlot
inline constexpr uint32_t kTeamSideStride = 77;
inline constexpr uint32_t kTeamStandbyOffset = 5;             // standby fighter slot 1 (preloaded by sub_823F4B08)
inline constexpr uint32_t kLoadSlotsAddr = 0x830ADBEC;        // 4 model load slots, stride 44 (sub_823FE9D0)
inline constexpr uint32_t kLoadSlotStride = 44;               // +0 status (0xFF=idle), +3/+4 pending, +5/+6 loaded
inline constexpr uint32_t kLoadSlotCount = 4;
inline constexpr uint32_t kSurvivalSingleReloadCallerLr = 0x823F407Cu;  // sub_823F3E80 KO call to sub_823F4688
inline constexpr uint32_t kTaSingleBoutCount = 8;
inline constexpr uint32_t kTaTagPairsAddr = 0x830AD1A8;       // 5 opponent pairs x 2 = 10 fighter charIds
inline constexpr uint32_t kTaTagFighterCount = 10;
inline constexpr uint32_t kTaTagModelsAddr = 0x830ACFD0;      // indexed by char_to_slot[charId]
inline constexpr uint32_t kCharToSlotAddr = 0x82C59FF8;       // u8[25] character -> TA Tag model slot
inline constexpr uint32_t kStoryBoutsAddr = 0x830AD460;       // 20-byte bout records
inline constexpr uint32_t kStoryBoutStride = 20;
inline constexpr uint32_t kStoryBoutOpp1CharOffset = 9;
inline constexpr uint32_t kStoryBoutOpp1ModelOffset = 10;
inline constexpr uint32_t kStoryBoutOpp2CharOffset = 11;      // 0xFE = no partner
inline constexpr uint32_t kStoryBoutOpp2ModelOffset = 12;
inline constexpr uint32_t kMaxStoryBouts = 32;
inline constexpr uint8_t kNoPartner = 0xFE;

enum class Mode : uint8_t { kOther, kStory, kTimeAttack, kSurvival };

constexpr Mode ModeFromByte(uint8_t game_mode_byte) {
  switch (game_mode_byte) {
    case 3:
      return Mode::kStory;
    case 4:
      return Mode::kTimeAttack;
    case 5:
      return Mode::kSurvival;
    default:
      return Mode::kOther;
  }
}

// Time Attack and Survival are always enabled offline when not in Vanilla Only mode.
// Story Mode is opt-in via Extras -> doa4_story_random_cpu_costumes.
// Online sessions (np_active) and Vanilla Only never mutate CPU costumes.
constexpr bool ShouldRandomize(Mode mode, bool np_active, bool vanilla_running, bool story_toggle_on) {
  if (np_active || vanilla_running) return false;
  switch (mode) {
    case Mode::kTimeAttack:
    case Mode::kSurvival:
      return true;
    case Mode::kStory:
      return story_toggle_on;
    case Mode::kOther:
      return false;
  }
  return false;
}

struct CostumeEntry {
  uint8_t costume = 0;
  std::vector<uint8_t> models;
};

struct AvoidFighter {
  uint8_t character = 0xFF;
  uint8_t model = 0xFF;
};

inline bool IsModelSelectable(uint32_t character, uint8_t model, const costumes::GuardState* guard) {
  if (character >= costumes::kCharCount || model == 0xFF) return false;
  if (guard) {
    if (guard->empty_slot[character].contains(model)) return false;
    if (guard->records[character] != 0 && model >= guard->records[character]) return false;
  }
  return true;
}

// Enumerates all selectable costumes (each with its list of selectable variant models) from live guest tables.
inline std::vector<CostumeEntry> EnumerateCostumes(const GuestBytes& g, uint32_t character,
                                                   const costumes::GuardState* guard) {
  std::vector<CostumeEntry> out;
  if (character >= costumes::kCharCount) return out;
  const uint32_t max_costumes = g.Read(costumes::kMaxTable + character);
  const uint32_t list_len = g.Read(costumes::kLenTable + character);
  const uint32_t list_ptr = g.ReadBe32(costumes::kListTable + 4u * character);
  const uint32_t var_ptr = g.ReadBe32(costumes::kVarTable + 4u * character);
  if (max_costumes == 0 || list_len == 0 || list_ptr == 0 || var_ptr == 0) return out;

  uint32_t offset = 0;
  for (uint32_t c = 0; c < max_costumes && offset < list_len; ++c) {
    const uint32_t vcount = g.Read(var_ptr + c);
    if (vcount == 0) continue;
    CostumeEntry entry;
    entry.costume = static_cast<uint8_t>(c);
    for (uint32_t v = 0; v < vcount && (offset + v) < list_len; ++v) {
      const uint8_t model = g.Read(list_ptr + offset + v);
      if (IsModelSelectable(character, model, guard)) {
        entry.models.push_back(model);
      }
    }
    if (!entry.models.empty()) {
      out.push_back(std::move(entry));
    }
    offset += vcount;
  }
  return out;
}

// Inverse of sub_82526B78: maps a character's model index back to its costume index in live guest tables.
inline std::optional<uint8_t> CostumeOfModel(const GuestBytes& g, uint32_t character, uint8_t model) {
  if (character >= costumes::kCharCount || model == 0xFF) return std::nullopt;
  const uint32_t max_costumes = g.Read(costumes::kMaxTable + character);
  const uint32_t list_len = g.Read(costumes::kLenTable + character);
  const uint32_t list_ptr = g.ReadBe32(costumes::kListTable + 4u * character);
  const uint32_t var_ptr = g.ReadBe32(costumes::kVarTable + 4u * character);
  if (max_costumes == 0 || list_len == 0 || list_ptr == 0 || var_ptr == 0) return std::nullopt;

  uint32_t offset = 0;
  for (uint32_t c = 0; c < max_costumes && offset < list_len; ++c) {
    const uint32_t vcount = g.Read(var_ptr + c);
    for (uint32_t v = 0; v < vcount && (offset + v) < list_len; ++v) {
      if (g.Read(list_ptr + offset + v) == model) {
        return static_cast<uint8_t>(c);
      }
    }
    offset += vcount;
  }
  return std::nullopt;
}

// Two-stage pick: costume first (applying the Christie/Kokoro/Lisa DOAX2 swimwear cap when `is_doax2` is
// provided), then variant within that costume uniformly.
// Avoids matching any avoided fighter's costume when another costume exists, falling back to avoiding
// only the avoided model(s) when only 1 costume exists, and finally to any valid model if only 1 exists.
using IsDoax2Fn = bool (*)(uint8_t character, uint8_t costume);

template <typename Draw31>
std::optional<uint8_t> PickModel(const GuestBytes& g, uint32_t character, std::span<const AvoidFighter> avoid,
                                 const costumes::GuardState* guard, Draw31&& draw31,
                                 IsDoax2Fn is_doax2 = nullptr) {
  const std::vector<CostumeEntry> all = EnumerateCostumes(g, character, guard);
  if (all.empty()) return std::nullopt;

  std::vector<uint8_t> avoid_models;
  std::vector<uint8_t> avoid_costumes;
  for (const AvoidFighter& a : avoid) {
    if (a.character != character || a.model == 0xFF) continue;
    avoid_models.push_back(a.model);
    if (const auto c = CostumeOfModel(g, character, a.model)) {
      avoid_costumes.push_back(*c);
    }
  }

  auto pick_from = [&](const std::vector<CostumeEntry>& pool) -> uint8_t {
    const uint32_t ci = random_costume::PickWeightedIndex(
        static_cast<uint8_t>(character), static_cast<uint32_t>(pool.size()),
        [&](uint32_t i) {
          return is_doax2 != nullptr && is_doax2(static_cast<uint8_t>(character), pool[i].costume);
        },
        draw31);
    const auto& models = pool[ci].models;
    const uint32_t vi = random_costume::UniformBelow(static_cast<uint32_t>(models.size()), draw31);
    return models[vi];
  };

  // Stage 1: exclude costumes worn by avoided fighter(s) of the same character.
  if (!avoid_costumes.empty()) {
    std::vector<CostumeEntry> pool;
    pool.reserve(all.size());
    for (const CostumeEntry& e : all) {
      if (std::find(avoid_costumes.begin(), avoid_costumes.end(), e.costume) == avoid_costumes.end()) {
        pool.push_back(e);
      }
    }
    if (!pool.empty()) return pick_from(pool);
  }

  // Stage 2: exclude exact model(s) worn by avoided fighter(s) (e.g., 1-costume char with multiple variants).
  if (!avoid_models.empty()) {
    std::vector<CostumeEntry> pool;
    pool.reserve(all.size());
    for (const CostumeEntry& e : all) {
      CostumeEntry filtered;
      filtered.costume = e.costume;
      for (uint8_t m : e.models) {
        if (std::find(avoid_models.begin(), avoid_models.end(), m) == avoid_models.end()) {
          filtered.models.push_back(m);
        }
      }
      if (!filtered.models.empty()) pool.push_back(std::move(filtered));
    }
    if (!pool.empty()) return pick_from(pool);
  }

  // Stage 3: only 1 selectable model exists for this character (or no avoid constraint).
  return pick_from(all);
}

inline uint32_t PlayerSide(const GuestBytes& g) { return g.Read(kPlayersAddr) == 1 ? 0u : 1u; }

inline AvoidFighter ReadSinglePlayer(const GuestBytes& g, uint32_t rec_addr) {
  return AvoidFighter{g.Read(rec_addr + 1), g.Read(rec_addr + 2)};
}

inline std::array<AvoidFighter, 2> ReadTagPlayers(const GuestBytes& g) {
  const uint32_t off = PlayerSide(g) * kTagTeamStride;
  return {AvoidFighter{g.Read(kTagPlayerCharsAddr + off + 0), g.Read(kTagPlayerModelsAddr + off + 0)},
          AvoidFighter{g.Read(kTagPlayerCharsAddr + off + 1), g.Read(kTagPlayerModelsAddr + off + 1)}};
}

// Exact match predicate of retail sub_823FE9D0 (dead_or_alive_4_recomp.142.cpp):
// returns true iff load slot `slot` is currently loading or holds `(character, model)`.
inline bool IsModelInLoadSlot(const GuestBytes& g, uint32_t slot, uint8_t character, uint8_t model) {
  if (slot >= kLoadSlotCount || character >= costumes::kCharCount || model == 0xFF) return false;
  const uint32_t addr = kLoadSlotsAddr + slot * kLoadSlotStride;
  if (g.Read(addr + 0) != 0xFF) {
    return g.Read(addr + 3) == character && g.Read(addr + 4) == model;
  }
  return g.Read(addr + 5) == character && g.Read(addr + 6) == model;
}

// Survival Single preloads the next challenger via sub_823F4B08 -> sub_823F4688 into team[opp_side][1]
// and an unused load slot, then calls sub_823F4688 a second time on KO in sub_823F3E80 (lr=0x823F407C).
// Retail sub_823F4688 is deterministic so sub_823E4748 hits the preloaded slot without touching the
// KO'd opponent's live slot; re-rolling a different model here misses the cache, evicts load slot 1
// (the KO'd fighter on screen), and stalls in sub_823E4B90's blocking reload loop.
inline std::optional<uint8_t> PreloadedSurvivalSingleModel(const GuestBytes& g, uint8_t cpu_char,
                                                           const costumes::GuardState* guard) {
  if (cpu_char >= costumes::kCharCount || g.Read(kTagFlagAddr) != 0) return std::nullopt;
  const uint32_t opp_side = PlayerSide(g) ^ 1u;
  const uint32_t entry = kTeamTableAddr + opp_side * kTeamSideStride + kTeamStandbyOffset;
  if (g.Read(entry + 0) != cpu_char) return std::nullopt;
  const uint8_t model = g.Read(entry + 1);
  const uint8_t load_slot = g.Read(entry + 3);
  if (!IsModelSelectable(cpu_char, model, guard)) return std::nullopt;
  if (!IsModelInLoadSlot(g, load_slot, cpu_char, model)) return std::nullopt;
  return model;
}

// Survival (Single & Tag): post-pass for sub_823F4688(cpu_char) -> model.
template <typename Draw31>
uint8_t RandomizeSurvivalPick(const GuestBytes& g, uint8_t cpu_char, uint8_t fallback_model,
                              const costumes::GuardState* guard, Draw31&& draw31,
                              IsDoax2Fn is_doax2 = nullptr, bool reuse_preloaded = false) {
  if (cpu_char >= costumes::kCharCount) return fallback_model;
  if (reuse_preloaded) {
    if (const auto preloaded = PreloadedSurvivalSingleModel(g, cpu_char, guard)) return *preloaded;
  }
  if (g.Read(kTagFlagAddr) != 0) {
    const auto avoid = ReadTagPlayers(g);
    if (const auto m = PickModel(g, cpu_char, avoid, guard, draw31, is_doax2)) return *m;
    return fallback_model;
  }
  const std::array<AvoidFighter, 1> avoid{ReadSinglePlayer(g, kSinglePlayerRecAddr)};
  if (const auto m = PickModel(g, cpu_char, avoid, guard, draw31, is_doax2)) return *m;
  return fallback_model;
}

// Time Attack Single: post-pass for sub_823F5648(). Re-rolls all 8 opponent models at kOppModelsAddr[0..7].
template <typename Draw31>
uint32_t RandomizeTimeAttackSingle(const GuestBytes& g, const costumes::GuardState* guard, Draw31&& draw31,
                                   IsDoax2Fn is_doax2 = nullptr) {
  const uint32_t player_rec = kPlayersAddr + PlayerSide(g) * kPlayerStride;
  const std::array<AvoidFighter, 1> avoid{ReadSinglePlayer(g, player_rec)};
  uint32_t updated = 0;
  for (uint32_t i = 0; i < kTaSingleBoutCount; ++i) {
    const uint8_t c = g.Read(kOppCharsAddr + i);
    if (c >= costumes::kCharCount) continue;
    if (const auto m = PickModel(g, c, avoid, guard, draw31, is_doax2)) {
      g.Write(kOppModelsAddr + i, *m);
      ++updated;
    }
  }
  return updated;
}

// Time Attack Tag: post-pass for sub_823F5D50(). Re-rolls all 10 tag-opponent models in kTaTagModelsAddr[slot].
template <typename Draw31>
uint32_t RandomizeTimeAttackTag(const GuestBytes& g, const costumes::GuardState* guard, Draw31&& draw31,
                                IsDoax2Fn is_doax2 = nullptr) {
  const auto avoid = ReadTagPlayers(g);
  uint32_t updated = 0;
  for (uint32_t i = 0; i < kTaTagFighterCount; ++i) {
    const uint8_t c = g.Read(kTaTagPairsAddr + i);
    if (c >= costumes::kCharCount) continue;
    const uint8_t slot = g.Read(kCharToSlotAddr + c);
    if (slot >= costumes::kCharCount) continue;
    if (const auto m = PickModel(g, c, avoid, guard, draw31, is_doax2)) {
      g.Write(kTaTagModelsAddr + slot, *m);
      ++updated;
    }
  }
  return updated;
}

// Story Mode (Mode::kStory) & Story-table Time Attack (Mode::kTimeAttack): post-pass for sub_823F22A0().
// Updates bout entry+10 and cutscene/fighter mirror kOppModelsAddr[i]; in Story Mode also updates
// tag partner entry+12 when entry+11 is a valid character (< kCharCount, i.e., not 0xFE).
template <typename Draw31>
uint32_t RandomizeStoryOrStoryTa(const GuestBytes& g, Mode mode, const costumes::GuardState* guard, Draw31&& draw31,
                                 IsDoax2Fn is_doax2 = nullptr) {
  const uint32_t num_bouts = std::min<uint32_t>(g.Read(kNumBoutsAddr), kMaxStoryBouts);
  const AvoidFighter player = ReadSinglePlayer(g, kSinglePlayerRecAddr);
  uint32_t updated = 0;
  for (uint32_t i = 0; i < num_bouts; ++i) {
    const uint32_t entry = kStoryBoutsAddr + i * kStoryBoutStride;
    uint8_t opp1_char = g.Read(entry + kStoryBoutOpp1CharOffset);
    if (opp1_char >= costumes::kCharCount) {
      opp1_char = g.Read(kOppCharsAddr + i);
    }
    uint8_t opp1_model = g.Read(entry + kStoryBoutOpp1ModelOffset);
    if (opp1_char < costumes::kCharCount) {
      const std::array<AvoidFighter, 1> avoid1{player};
      if (const auto m1 = PickModel(g, opp1_char, avoid1, guard, draw31, is_doax2)) {
        opp1_model = *m1;
        g.Write(entry + kStoryBoutOpp1ModelOffset, opp1_model);
        g.Write(kOppModelsAddr + i, opp1_model);
        ++updated;
      }
    }
    if (mode == Mode::kStory) {
      const uint8_t opp2_char = g.Read(entry + kStoryBoutOpp2CharOffset);
      if (opp2_char < costumes::kCharCount) {
        const std::array<AvoidFighter, 2> avoid2{player, AvoidFighter{opp1_char, opp1_model}};
        if (const auto m2 = PickModel(g, opp2_char, avoid2, guard, draw31, is_doax2)) {
          g.Write(entry + kStoryBoutOpp2ModelOffset, *m2);
          ++updated;
        }
      }
    }
  }
  return updated;
}

}  // namespace doa4::cpu_costumes
