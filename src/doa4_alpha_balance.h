// Alpha-152's Dead or Alive Dimensions moveset: guest layout, pack identification, and mode rules.
//
// Every load slot (0-3) holds its own copy of its fighter's pack and animation table, so a player's Alpha-152 can
// use her wholesale Dimensions moveset (doa4_alpha_attacks.h, loaded from alpha152_dimensions.bin) while a CPU
// Alpha-152 in Story Mode or Time Attack keeps her untouched vanilla DOA4 boss moveset.
//
// Header-only and free of the SDK, for tests/host/alpha_balance_host_test.cpp.
#pragma once

#include <array>
#include <cstdint>

#include "doa4_guest.h"

namespace doa4::alpha_balance {

inline constexpr uint32_t kGameModeAddr = 0x83035CC0;     // u8: 3 Story, 4 Time Attack, 5 Survival
inline constexpr uint32_t kFighters = 0x83033B40;         // the two fighters in the fight
inline constexpr uint32_t kFighterStride = 156;
inline constexpr uint32_t kFighterHumanOffset = 0;        // u8: 1 = a player's side, 0 = the CPU's (sub_824043D0)
inline constexpr uint32_t kFighterActiveOffset = 0x20;    // u8
inline constexpr uint32_t kFighterSlotOffset = 0x98;      // u8: the load slot of its pack
inline constexpr uint32_t kPackPointers = 0x830AD870;     // per slot, the pack's 33 header fields as pointers
inline constexpr uint32_t kPackPointersStride = 132;
inline constexpr uint32_t kPackBuffers = 0x83035D5C;      // per slot, be32: where its pack is loaded
inline constexpr uint32_t kPackBuffersStride = 56;
inline constexpr uint32_t kSlots = 4;
inline constexpr uint32_t kSides = 2;

// Alpha-152's vanilla DOA4 pack (anm.afs entry 17, alpha.bin): header fields 0-21 as offsets in the file.
// sub_823FB900 turns these into pack + offset in place when alpha.bin is loaded; we never mutate the vanilla pack,
// so checking pack + 4 * i == pack + kHeader[i] identifies Alpha-152's slot whether Vanilla or Dimensions is active.
inline constexpr uint32_t kMoves = 0x88, kMoveSize = 10, kMoveTypeOffset = 4;
inline constexpr uint32_t kTiming = 0xDC40, kTimingSize = 16;
inline constexpr std::array<uint32_t, 22> kHeader = {
    0x88,   0x8098, 0x2170, 0x53B0, 0x5750, 0x57F0, 0x58F8, 0x5D90, 0x5EE0, 0xCD00, 0xCD00,
    0xCD00, 0xCD00, 0xD878, 0xD8F8, 0xD980, 0xD9C0, 0xDA00, 0xDA28, 0xDA78, 0xDC40, 0x11110,
};

// The CPU's Alpha-152 in Story Mode (3) and Time Attack (4) keeps her vanilla DOA4 boss moveset.
constexpr bool Wanted(bool on, bool human, uint8_t mode) {
  const bool boss_mode = mode == 3 || mode == 4;
  return on && (human || !boss_mode);
}

// True when `slot` holds Alpha-152's loaded vanilla DOA4 pack (whether currently switched to Dimensions or not).
inline bool IsAlphaPack(const GuestBytes& g, uint32_t slot) {
  if (slot >= kSlots) return false;
  const uint32_t pack = g.ReadBe32(kPackBuffers + slot * kPackBuffersStride);
  if (pack == 0) return false;
  for (uint32_t i = 0; i < kHeader.size(); ++i) {
    if (g.ReadBe32(pack + 4 * i) != pack + kHeader[i]) return false;
  }
  return true;
}

}  // namespace doa4::alpha_balance
