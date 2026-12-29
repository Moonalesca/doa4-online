// Alpha-152's Dead or Alive Dimensions balance for a player's Alpha-152 (Extras tab, cvar doa4_alpha152_balance).
//
// Dimensions' Alpha-152 is DOA4's with other numbers: the values below are the differences found by comparing her two
// fighter packs move by move (moves paired by type, animation and timing; a move without a sure partner is left as it
// is). Two of her commands go as well (kCommands). Her animations, move scripts and AI are not touched
// here; her Dimensions attacks are doa4_alpha_attacks.h's.
//
// Every load slot (0-3) holds its own copy of its fighter's pack, so one Alpha-152 can have the balance while another
// keeps DOA4's bytes. StepSide() runs before each step of the two fighters (sub_82510EF8) and brings the pack of each
// Alpha-152 in the fight to what Wanted() says. It keeps no state of its own: the bytes in guest memory say which of
// the two a pack holds, so a reloaded pack is simply seen as DOA4's again.
//
// A pack is only written when its header is Alpha-152's and every value is DOA4's, or every value is this table's. In
// any other case it is left alone.
//
// Teleports (kTeleports) are the poses she lands in after some of her attacks and throws. In DOA4 they are hold moves
// (type 5) on hold row 10, which catches every kind of attack and lets her teleport away. In Dimensions they are
// special moves (type 13, row 0) without the first four timing values. They are neither the teleport of a caught hold
// nor the one on P+K (kCommands). The game steps both types with the same function
// (sub_82513118), which reads only the total (value 6) and the next move; those stay. Move 472 keeps two of
// those timing values in Dimensions, but no type-13 move of DOA4 has any, so they are cleared like the others.
//
// Commands (kCommands): DOA4 lets her teleport on back + P+K (moves 311-313) and forward + P+K (moves 308-310). In
// Dimensions no command starts those moves. Both are the first entries of command list 25, a list of program addresses
// that ends with a 0, so the list becomes its third entry, plain P+K. Her teleport after a caught hold is not changed.
//
// Left out on purpose: values of moves whose animation has another length in Dimensions (with 491-493's guard value,
// which goes with their slower start), and moves 500, 597 and 770, whose timing goes with other changes.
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

// Alpha-152's pack (anm.afs entry 17, alpha.bin): header fields 0-21 as offsets in the file.
inline constexpr uint32_t kMoves = 0x88, kMoveSize = 10, kMoveTypeOffset = 4;
inline constexpr uint32_t kTiming = 0xDC40, kTimingSize = 16;
inline constexpr std::array<uint32_t, 22> kHeader = {
    0x88,   0x8098, 0x2170, 0x53B0, 0x5750, 0x57F0, 0x58F8, 0x5D90, 0x5EE0, 0xCD00, 0xCD00,
    0xCD00, 0xCD00, 0xD878, 0xD8F8, 0xD980, 0xD9C0, 0xDA00, 0xDA28, 0xDA78, 0xDC40, 0x11110,
};

struct Value {
  uint32_t offset;  // from the pack's start
  uint16_t doa4;
  uint16_t dimensions;
  uint8_t size;  // 1, or 2 (big-endian)
};

inline constexpr std::array<Value, 79> kValues = {{
    // Attack rows (0x2170, 0x40 bytes a row): +0x27 guard advantage, +0x28 hit advantage, +0x2B damage.
    {0x0225B, 0x1B, 0x14, 1}, {0x02357, 0x09, 0x0D, 1}, {0x0271B, 0x3C, 0x32, 1}, {0x02B57, 0x0C, 0x10, 1},
    {0x02B58, 0x00, 0x0E, 1}, {0x02BDB, 0x1A, 0x14, 1}, {0x02C17, 0x06, 0x0D, 1}, {0x02C5B, 0x0F, 0x0C, 1},
    {0x0345B, 0x0F, 0x0C, 1}, {0x03617, 0x0C, 0x10, 1}, {0x0365B, 0x32, 0x23, 1}, {0x040DB, 0x3C, 0x32, 1},
    {0x04157, 0x09, 0x14, 1}, {0x04158, 0x09, 0x12, 1}, {0x0415B, 0x14, 0x0F, 1}, {0x0419B, 0x1C, 0x19, 1},
    {0x041D7, 0x0D, 0x10, 1}, {0x04457, 0x0A, 0x10, 1}, {0x04497, 0x06, 0x0D, 1}, {0x044D7, 0x06, 0x0D, 1},
    {0x04817, 0x06, 0x0D, 1}, {0x0481B, 0x1E, 0x14, 1}, {0x0485B, 0x1E, 0x14, 1}, {0x0489B, 0x1E, 0x14, 1},
    {0x048DB, 0x1E, 0x14, 1}, {0x04A17, 0xF5, 0xEB, 1}, {0x04A1B, 0x32, 0x20, 1}, {0x04B17, 0x0B, 0xF2, 1},
    {0x04B1B, 0x32, 0x1C, 1}, {0x04B57, 0x0B, 0xF2, 1}, {0x04B5B, 0x32, 0x1C, 1}, {0x04BD7, 0x04, 0x09, 1},
    {0x04BD8, 0x04, 0x08, 1}, {0x04BDB, 0x12, 0x0C, 1}, {0x04C17, 0x04, 0x09, 1}, {0x04C1B, 0x19, 0x0F, 1},
    {0x04D5B, 0x14, 0x0C, 1}, {0x050DB, 0x28, 0x14, 1}, {0x0525B, 0x3C, 0x14, 1}, {0x05317, 0xF5, 0xEB, 1},
    {0x0531B, 0x32, 0x20, 1}, {0x05357, 0xF5, 0xEB, 1}, {0x0535B, 0x32, 0x20, 1},
    // Timing of the ordinary holds, moves 150-157 (0xDC40, 16 bytes a move): +2 active, +4 recovery.
    {0x0E5A2, 0x0016, 0x0014, 2}, {0x0E5A4, 0x0008, 0x000A, 2}, {0x0E5B2, 0x0016, 0x0014, 2}, {0x0E5B4, 0x0008, 0x000A, 2},
    {0x0E5C2, 0x0016, 0x0014, 2}, {0x0E5C4, 0x0008, 0x000A, 2}, {0x0E5D2, 0x0016, 0x0014, 2}, {0x0E5D4, 0x0008, 0x000A, 2},
    {0x0E5E2, 0x0016, 0x0014, 2}, {0x0E5E4, 0x0008, 0x000A, 2}, {0x0E5F2, 0x0016, 0x0014, 2}, {0x0E5F4, 0x0008, 0x000A, 2},
    {0x0E602, 0x0016, 0x0014, 2}, {0x0E604, 0x0005, 0x0007, 2}, {0x0E612, 0x0016, 0x0014, 2}, {0x0E614, 0x0005, 0x0007, 2},
    // Throw hit lists: one damage byte a hit.
    {0x05828, 0x32, 0x3C, 1}, {0x05830, 0x46, 0x44, 1}, {0x05850, 0x14, 0x12, 1}, {0x05854, 0x3C, 0x3A, 1},
    {0x0587C, 0x46, 0x64, 1}, {0x05881, 0x28, 0x46, 1}, {0x05890, 0x40, 0x64, 1}, {0x05894, 0x46, 0x64, 1},
    {0x0589D, 0x28, 0x46, 1}, {0x058A2, 0x1E, 0x3C, 1}, {0x058A5, 0x37, 0x55, 1}, {0x058A9, 0x32, 0x50, 1},
    {0x058AC, 0x3C, 0x37, 1}, {0x058B4, 0x1E, 0x3C, 1}, {0x058BC, 0x1E, 0x3C, 1}, {0x058DB, 0x14, 0x23, 1},
    {0x058E1, 0x0A, 0x0F, 1}, {0x058E2, 0x4B, 0x46, 1}, {0x058E9, 0x14, 0x19, 1}, {0x058F1, 0x14, 0x19, 1},
}};

// One of those poses: its move id and the first four timing values DOA4 gives it.
struct Teleport {
  uint16_t move;
  std::array<uint16_t, 4> timing;
};
inline constexpr uint16_t kHoldRow10 = 0x050A;   // type 5, hold row 10
inline constexpr uint16_t kSpecialMove = 0x0D00;  // type 13, row 0

inline constexpr std::array<Teleport, 44> kTeleports = {{
    {418, {0, 84, 4, 16}}, {428, {0, 81, 1, 4}}, {456, {29, 0, 0, 4}}, {457, {0, 21, 7, 33}},
    {459, {20, 0, 0, 4}}, {460, {0, 21, 7, 24}}, {466, {0, 89, 1, 103}}, {472, {0, 3, 13, 0}},
    {478, {29, 0, 0, 4}}, {479, {0, 73, 1, 33}}, {481, {29, 0, 0, 4}}, {482, {0, 73, 1, 33}},
    {488, {0, 85, 1, 64}}, {494, {30, 0, 0, 4}}, {495, {0, 48, 7, 34}}, {497, {30, 0, 0, 4}},
    {498, {0, 48, 7, 34}}, {503, {0, 74, 1, 59}}, {508, {0, 74, 1, 59}}, {516, {0, 43, 7, 21}},
    {518, {34, 0, 0, 4}}, {519, {0, 89, 1, 38}}, {524, {0, 43, 7, 21}}, {529, {0, 43, 7, 21}},
    {533, {0, 33, 7, 22}}, {538, {0, 68, 1, 53}}, {540, {0, 73, 7, 44}}, {545, {0, 57, 1, 43}},
    {551, {0, 62, 1, 43}}, {554, {0, 63, 1, 29}}, {561, {0, 84, 4, 16}}, {566, {0, 87, 1, 16}},
    {584, {0, 81, 1, 4}}, {586, {49, 0, 0, 28}}, {591, {0, 93, 0, 21}}, {594, {0, 68, 7, 29}},
    {598, {0, 19, 7, 60}}, {638, {0, 24, 7, 106}}, {642, {0, 29, 1, 79}}, {660, {0, 28, 1, 128}},
    {676, {0, 29, 1, 84}}, {684, {0, 34, 7, 83}}, {696, {0, 43, 7, 234}}, {710, {0, 43, 7, 234}},
}};

// An entry of a command list: be32 guest addresses once the pack is loaded (sub_823FB900 adds the pack's start to the
// file's offsets). A program is given as its offset from the pack's start, 0 = the end of the list.
struct Command {
  uint32_t offset;  // from the pack's start
  uint32_t doa4;
  uint32_t dimensions;
};
inline constexpr std::array<Command, 2> kCommands = {{
    {0x7E00, 0x6728, 0x63B1},  // back + P+K -> plain P+K (a copy of the third entry)
    {0x7E04, 0x671C, 0},       // forward + P+K -> the end
}};

constexpr uint32_t CommandAddress(uint32_t pack, uint32_t program) { return program == 0 ? 0 : pack + program; }

// Calls fn(value) for every value the balance changes; stops and returns false when fn does.
template <class Fn>
constexpr bool ForEachValue(Fn&& fn) {
  for (const Value& v : kValues) {
    if (!fn(v)) return false;
  }
  for (const Teleport& t : kTeleports) {
    if (!fn(Value{kMoves + t.move * kMoveSize + kMoveTypeOffset, kHoldRow10, kSpecialMove, 2})) return false;
    for (uint32_t i = 0; i < t.timing.size(); ++i) {
      if (t.timing[i] == 0) continue;
      if (!fn(Value{kTiming + t.move * kTimingSize + 2 * i, t.timing[i], 0, 2})) return false;
    }
  }
  return true;
}

enum class Pack : uint8_t { kNotAlpha, kDoa4, kDimensions, kUnknown };

// The CPU's Alpha-152 in the modes that have her as an opponent is the boss: she keeps DOA4's moveset.
constexpr bool Wanted(bool on, bool human, uint8_t mode) {
  const bool boss_mode = mode == 3 || mode == 4 || mode == 5;
  return on && (human || !boss_mode);
}

inline bool IsAlphaPack(const GuestBytes& g, uint32_t slot) {
  if (slot >= kSlots) return false;
  const uint32_t pack = g.ReadBe32(kPackBuffers + slot * kPackBuffersStride);
  if (pack == 0) return false;
  for (uint32_t i = 0; i < kHeader.size(); ++i) {
    if (g.ReadBe32(kPackPointers + slot * kPackPointersStride + 4 * i) != pack + kHeader[i]) return false;
  }
  return true;
}

inline uint16_t ReadValue(const GuestBytes& g, uint32_t pack, const Value& v) {
  const uint32_t a = pack + v.offset;
  return v.size == 1 ? g.Read(a) : uint16_t((g.Read(a) << 8) | g.Read(a + 1));
}

inline bool CommandsAre(const GuestBytes& g, uint32_t pack, bool dimensions) {
  for (const Command& c : kCommands) {
    if (g.ReadBe32(pack + c.offset) != CommandAddress(pack, dimensions ? c.dimensions : c.doa4)) return false;
  }
  return true;
}

// What the pack of `slot` holds now.
inline Pack Classify(const GuestBytes& g, uint32_t slot) {
  if (!IsAlphaPack(g, slot)) return Pack::kNotAlpha;
  const uint32_t pack = g.ReadBe32(kPackBuffers + slot * kPackBuffersStride);
  if (CommandsAre(g, pack, false) &&
      ForEachValue([&](const Value& v) { return ReadValue(g, pack, v) == v.doa4; })) {
    return Pack::kDoa4;
  }
  if (CommandsAre(g, pack, true) &&
      ForEachValue([&](const Value& v) { return ReadValue(g, pack, v) == v.dimensions; })) {
    return Pack::kDimensions;
  }
  return Pack::kUnknown;
}

inline void Write(const GuestBytes& g, uint32_t slot, bool dimensions) {
  const uint32_t pack = g.ReadBe32(kPackBuffers + slot * kPackBuffersStride);
  ForEachValue([&](const Value& v) {
    const uint16_t value = dimensions ? v.dimensions : v.doa4;
    const uint32_t a = pack + v.offset;
    if (v.size == 2) g.Write(a, uint8_t(value >> 8));
    g.Write(a + v.size - 1, uint8_t(value));
    return true;
  });
  for (const Command& c : kCommands) {
    const uint32_t address = CommandAddress(pack, dimensions ? c.dimensions : c.doa4);
    for (uint32_t i = 0; i < 4; ++i) g.Write(pack + c.offset + i, uint8_t(address >> (24 - 8 * i)));
  }
}

enum class Result : uint8_t { kNothing, kToDimensions, kToDoa4, kUnknownPack };

// Brings the pack of fighter `side` (0 or 1) to what Wanted() says.
inline Result StepSide(const GuestBytes& g, uint32_t side, bool on) {
  const uint32_t fighter = kFighters + side * kFighterStride;
  if (g.Read(fighter + kFighterActiveOffset) == 0) return Result::kNothing;
  const uint32_t slot = g.Read(fighter + kFighterSlotOffset);
  const Pack pack = Classify(g, slot);
  if (pack == Pack::kNotAlpha) return Result::kNothing;
  if (pack == Pack::kUnknown) return Result::kUnknownPack;
  const bool want = Wanted(on, g.Read(fighter + kFighterHumanOffset) == 1, g.Read(kGameModeAddr));
  if (want == (pack == Pack::kDimensions)) return Result::kNothing;
  Write(g, slot, want);
  return want ? Result::kToDimensions : Result::kToDoa4;
}

}  // namespace doa4::alpha_balance
