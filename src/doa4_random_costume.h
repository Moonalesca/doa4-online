// The character select's RANDOM costume: every costume of the pool equally likely (the user, 2026-11-11).
//
// The game (research ou_runs/rnd/REPORT.md): sub_82523120 fills each RANDOM slot; for the costume it reads
// count = the select screen's count copy u8[0x83103000 + 25 * row + character] (row = the player's struct + 8), draws
// from a 20-card shuffle bag (sub_825211D0 on the bag 0x82E7628C, refilled by sub_8252D9E8 with only 5 random swaps)
// and takes costume = card % count; if the other player already has that character in that costume it takes
// (costume + 1) % count. So COS 1 came out far more often than the rest (a barely shuffled bag, and 20 cards that do
// not divide by most counts).
//
// The change (doa4_suits_hooks.cpp, the hook on sub_825211D0 at its costume call site, return address kDrawReturn): the bag
// still deals its card (the game's state moves as before), then the card is replaced by a costume drawn evenly from the
// pool with the game's own gameplay generator (sub_824061A0, the Mersenne Twister at 0x833F7600, 31 bits a draw). In
// DOA4 Online's own netplay (and a recording and its replay) both PCs make the same draws on the same frame. In a DOA
// ONLINE room (the retail online mode, rpo::gate::RetailOnly) that is not so: only the resolving PC runs the resolver
// and the pick reaches the other PC, so there the 31-bit draws come from the host generator (rpo::gate::HostDraw31)
// instead (B2, DealAction::kCostumeHostDraws). The pool is the count the game read (r31), the
// player's unlocked costumes, plus the swimsuits when this PC has them imported (the offline count copy raise,
// doa4_suits_hooks.cpp; in a session the table maximum). In a MIXED session (one player imported swimsuits, doa4_suits.h)
// both players draw only from the costumes before the swimsuits (SuitsOff below); the count (r31) is lowered to the pool
// too, so the game's "+1" step stays in it.
//
// B2, the RANDOM fighter in a DOA ONLINE room: the same resolver deals the fighter from the 24-card character deck
// (sub_825211D0 on kCharacterBag, return kCharacterDrawReturn) and takes card % (the count of pickable roster rows), which
// is uneven. Under RetailOnly the hook replaces that card with FairCharacterIndex(pickable, host draws): an even draw in
// [0, pickable). The deck still deals. Outside a room the game's deal is kept (offline, our own netplay, record, replay).
#pragma once

#include <algorithm>
#include <cstdint>
#include <utility>

namespace doa4::random_costume {

inline constexpr uint32_t kDrawReturn = 0x8252352C;  // sub_82523120's costume draw: bl sub_825211D0 (recomp.19.cpp)
inline constexpr uint32_t kCostumeBag = 0x82E7628C;
inline constexpr uint32_t kRowCount = 2;              // the count copy rows sub_82523120 fills: player 0 and 1
inline constexpr uint32_t kMaxTries = 64;             // rejection draws before the plain remainder (never reached in practice)

// True when `row`'s player draws without the swimsuits: in a MIXED session, both players (the user, 2026-11-11). A suit
// that RANDOM picks is first loaded during the fight's load, where the PC without it loads COS 1 instead; the loads end on
// different frames and the session desyncs (ou_runs/rnd/pairs mixA_s1 and mixA_s1b, both at frame 3577; a hand-picked
// suit, loaded on the select screen, stays in step: ctrlC1_s1). Offline and in a same-import session the pool keeps them.
constexpr bool SuitsOff(bool mixed_session, uint32_t row) { return mixed_session && row < kRowCount; }

// The pool one RANDOM costume draws from: the count the game read; with the swimsuits off (SuitsOff), at most her
// costumes before the swimsuits (table maximum less her swimsuits). Never 0.
constexpr uint32_t Pool(uint32_t count, uint8_t table_max, uint8_t suits, bool suits_off) {
  const uint32_t c = std::max<uint32_t>(count, 1);
  if (!suits_off || suits == 0) return c;
  const uint32_t before_suits = table_max > suits ? uint32_t(table_max - suits) : 1u;
  return std::min(c, before_suits);
}

// A value in [0, n), every value equally likely, from 31-bit draws: draws at or past the largest multiple of n below 2^31
// are drawn again (at most kMaxTries, then the remainder of the last).
template <typename Draw31>
uint32_t UniformBelow(uint32_t n, Draw31&& draw31) {
  if (n <= 1) return 0;
  const uint32_t range = 0x80000000u;
  const uint32_t limit = range - range % n;
  uint32_t v = 0;
  for (uint32_t i = 0; i < kMaxTries; ++i) {
    v = uint32_t(draw31()) & 0x7FFFFFFFu;
    if (v < limit) return v % n;
  }
  return v % n;
}

// Kokoro (10), Lisa (15), and Christie (20) have far fewer non-DOAX2 costumes than the 6 DOA2U/DOA3 veteran girls
// (Tina, Helena, Hitomi, Ayane, Kasumi, Leifang), so unweighted slot rolls put DOAX2 swimwear at 57-72% instead of
// the other girls' ~26-33% any-DOAX2 (~20-26% pure swimsuit). Capping their combined DOAX2 probability at 3/10 (30%
// any-DOAX2, ~22.5-23.1% pure swimwear) brings them directly in line with the other girls while keeping selection
// uniform within DOAX2 and uniform within non-DOAX2 (and never inflating DOAX2 when raw share is already <= 30% or
// when rolling inside a DOAX2-only filtered list).
inline constexpr uint32_t kDoax2CapNum = 3u;
inline constexpr uint32_t kDoax2CapDen = 10u;

constexpr bool IsDoax2CappedCharacter(uint8_t character) {
  return character == 10u || character == 15u || character == 20u;  // Kokoro, Lisa, Christie
}

// Picks an index in [0, count) using draw31.
// For Kokoro / Lisa / Christie, when both DOAX2 and non-DOAX2 candidates exist (excluding `avoid_idx` if valid) and
// raw DOAX2 share exceeds kDoax2CapNum / kDoax2CapDen (30%), caps total DOAX2 probability at exactly 30% via exact
// integer weights: w_other = 7 * n_doax2, w_doax2 = 3 * n_other, total = 10 * n_other * n_doax2.
// Otherwise falls back to unweighted UniformBelow(count, draw31) with `(pick + 1) % count` mirror avoidance.
template <typename IsDoax2, typename Draw31>
uint32_t PickWeightedIndex(uint8_t character, uint32_t count, IsDoax2&& is_doax2, Draw31&& draw31,
                           uint32_t avoid_idx = ~uint32_t(0)) {
  if (count <= 1u) return 0u;
  const bool has_avoid = avoid_idx < count;
  if (IsDoax2CappedCharacter(character)) {
    uint32_t n_doax2 = 0u;
    uint32_t n_other = 0u;
    for (uint32_t i = 0u; i < count; ++i) {
      if (has_avoid && i == avoid_idx) continue;
      if (is_doax2(i)) {
        ++n_doax2;
      } else {
        ++n_other;
      }
    }
    constexpr uint32_t kOtherNum = kDoax2CapDen - kDoax2CapNum;  // 7
    if (n_doax2 > 0u && n_other > 0u && kOtherNum * n_doax2 > kDoax2CapNum * n_other) {
      const uint32_t w_other = kOtherNum * n_doax2;
      const uint32_t w_doax2 = kDoax2CapNum * n_other;
      const uint32_t total_weight = kDoax2CapDen * n_other * n_doax2;
      uint32_t r = UniformBelow(total_weight, draw31);
      for (uint32_t i = 0u; i < count; ++i) {
        if (has_avoid && i == avoid_idx) continue;
        const uint32_t w = is_doax2(i) ? w_doax2 : w_other;
        if (r < w) return i;
        r -= w;
      }
      return (has_avoid && avoid_idx == 0u) ? 1u : 0u;
    }
  }
  uint32_t pick = UniformBelow(count, draw31);
  if (has_avoid && pick == avoid_idx) {
    pick = (pick + 1u) % count;
  }
  return pick;
}

// B2: the two deals of sub_825211D0 the hook acts on. Each is named by its return address AND its bag; one alone is no
// site.
inline constexpr uint32_t kCharacterDrawReturn = 0x82523468;  // sub_82523120's character deal: bl sub_825211D0
inline constexpr uint32_t kCharacterBag = 0x82E76278;         // the 24-card character deck

enum class DealSite { kNone, kCharacter, kCostume };

constexpr DealSite SiteOf(uint32_t return_address, uint32_t bag) {
  if (return_address == kCharacterDrawReturn && bag == kCharacterBag) return DealSite::kCharacter;
  if (return_address == kDrawReturn && bag == kCostumeBag) return DealSite::kCostume;
  return DealSite::kNone;
}

// What the hook does at a site: kKeep leaves the game's card; kFairCharacter replaces the fighter card (DOA ONLINE room
// only); the costume draw always draws its costume, from the host generator in a room and the game's gameplay generator
// elsewhere.
enum class DealAction { kKeep, kFairCharacter, kCostumeHostDraws, kCostumeGameDraws };

constexpr DealAction ActionFor(DealSite site, bool retail_only) {
  switch (site) {
    case DealSite::kCharacter:
      return retail_only ? DealAction::kFairCharacter : DealAction::kKeep;
    case DealSite::kCostume:
      return retail_only ? DealAction::kCostumeHostDraws : DealAction::kCostumeGameDraws;
    case DealSite::kNone:
      break;
  }
  return DealAction::kKeep;
}

// The fair fighter: an index in [0, pickable), every index equally likely (UniformBelow); 0 for pickable 0 or 1, with
// nothing drawn.
template <typename Draw31>
uint32_t FairCharacterIndex(uint32_t pickable, Draw31&& draw31) {
  return UniformBelow(pickable, std::forward<Draw31>(draw31));
}

}  // namespace doa4::random_costume
