// The move-record lookup guard (issue #9: the crash when a throw is the final hit).
//
// The game's sub_82504418(player) finds the record of the move a fighter is in: it takes the fighter's move id (half-word
// +50 of the fighter record 0x83033B40 + player * 156), reads the sub-index byte of that move's 10-byte entry in the move
// table of the fighter's load slot (table 0x830AD870, 132 bytes a slot: +0 the move table, +24 / +28 the record arrays of
// move types 10 and the rest), and returns record sub-index of the array. It checks nothing. When the id is 0xFFFF ("no
// move") while the move type is still 10, the entry is 655 KB past the table: the sub-index is whatever byte lies there (in
// the report, a byte of the costume's model file), the record is past the end of its array, and sub_82504500, the damage
// function, follows that record's +8 word as a pointer to a hit list. On the console the word points into mapped pool
// memory and the read is silent garbage; here the low-memory reservation (doa4_lowmem.h) makes it an access violation.
// The study with every address: notes/research/issue9_story_end_crash_study.md.
//
// The guard (doa4_move_guard_hooks.cpp): when the id is not in the slot's move table, sub_82504418 returns an empty record
// (24 zero bytes whose hit list is only its 0xFF terminator), so every caller reads "nothing set" (the bytes +4, +5, +12,
// +13 and the word +20 they read are 0; sub_824FBAD8 also reads the float +16, but only past a byte +13 that is not 0),
// and sub_82504500 returns 0 damage at once for the two types that walk the list.
// An id in the table is never touched, whatever its sub-index: those reads stay inside the fighter's file and are what
// the console does. Id 0 is left alone too (its entry byte is inside the file's header, before the table).
//
// The table's length is measured, not documented: the span from header field 0 to header field 2, the region that
// follows the table in all 24 fighter files (anm.afs entries 1-24, ou_runs/i9/scratch/census.py), in whole 10-byte
// entries (0 to 6 spare bytes of alignment follow the last entry, which is an end mark). Within that span every type-10
// and type-11 move's sub-index is inside its record array, in every file. Header field 1 is NOT the table's end: it lies
// 9 to 11 regions further on, the two record arrays among them (read as the end, the table looked four times as long).
// When a slot shows no such table (no pointer, or field 2 not above it) the guard stands down and the original code runs.
#pragma once

#include <cstdint>

namespace doa4::move_guard {

inline constexpr uint32_t kFighters = 0x83033B40;  // one record per player (sub_82504418: 0x83033B40 + r3 * 156)
inline constexpr uint32_t kFighterSize = 156;
inline constexpr uint32_t kPlayers = 4;  // a Tag match's four fighters; an index past them is not judged
inline constexpr uint32_t kIdOffset = 50;    // be16: the move id; 0xFFFF = no move
inline constexpr uint32_t kTypeOffset = 55;   // u8: the move type (copied from byte +4 of the move's entry)
inline constexpr uint32_t kSlotOffset = 152;  // u8: the fighter's load slot
inline constexpr uint32_t kSlots = 0x830AD870;  // per load slot, the fighter file's 33 header pointers
inline constexpr uint32_t kSlotSize = 132;
inline constexpr uint32_t kMovesField = 0;     // be32: the move table
inline constexpr uint32_t kMovesEndField = 8;  // be32: header field 2, the region right after the move table
inline constexpr uint32_t kSlotCount = 4;
inline constexpr uint32_t kMoveEntrySize = 10;
inline constexpr uint16_t kCommonIds = 0x4000;  // ids from here on name common moves, not entries of the fighter's table
inline constexpr uint16_t kNoMoveId = 0xFFFF;
inline constexpr uint32_t kEmptyBlockSize = 32;  // the empty record (24) and its list (1), rounded up

enum class Id : uint8_t {
  kInTable,    // 1..count: a move of this fighter
  kZero,       // 0: left to the game
  kPastTable,  // count+1..0x3FFF
  kCommon,     // 0x4000..0xFFFE
  kNone,       // 0xFFFF
  kNoTable,    // the slot shows no move table: the guard stands down
};

struct Lookup {
  uint8_t type = 0, slot = 0;
  uint16_t id = 0;
  uint32_t moves = 0;  // the slot's move table (guest address), 0 without one
  uint32_t count = 0;  // its whole entries
  Id kind = Id::kNoTable;
};

namespace detail {
template <class Mem>
uint32_t Be16(const Mem& mem, uint32_t a) {
  return (uint32_t(mem(a)) << 8) | uint32_t(mem(a + 1));
}
template <class Mem>
uint32_t Be32(const Mem& mem, uint32_t a) {
  return (Be16(mem, a) << 16) | Be16(mem, a + 2);
}
}  // namespace detail

inline Id Classify(uint16_t id, uint32_t count) {
  if (id == 0) return Id::kZero;
  if (id == kNoMoveId) return Id::kNone;
  if (id >= kCommonIds) return Id::kCommon;
  return id <= count ? Id::kInTable : Id::kPastTable;
}

// What sub_82504418(player) is about to look up. mem(address) reads one guest byte.
template <class Mem>
Lookup Read(const Mem& mem, uint32_t player) {
  Lookup l;
  if (player >= kPlayers) return l;
  const uint32_t rec = kFighters + player * kFighterSize;
  l.type = mem(rec + kTypeOffset);
  l.slot = mem(rec + kSlotOffset);
  l.id = uint16_t(detail::Be16(mem, rec + kIdOffset));
  if (l.slot >= kSlotCount) return l;
  const uint32_t slot = kSlots + uint32_t(l.slot) * kSlotSize;
  const uint32_t moves = detail::Be32(mem, slot + kMovesField), next = detail::Be32(mem, slot + kMovesEndField);
  if (moves == 0 || next <= moves || next - moves < kMoveEntrySize) return l;
  l.moves = moves;
  l.count = (next - moves) / kMoveEntrySize;
  l.kind = Classify(l.id, l.count);
  return l;
}

// The lookup returns the empty record instead of reading past the table.
inline bool Guarded(Id kind) { return kind == Id::kPastTable || kind == Id::kCommon || kind == Id::kNone; }

// The damage function (sub_82504500) walks the record's hit list only for the move types 10 and 11: there it is answered
// with 0 without running, which is its own "nothing to add" exit (no event posted).
inline bool AnswersDamage(const Lookup& l) { return (l.type == 10 || l.type == 11) && Guarded(l.kind); }

// Extra guest-bug guards for sub_82504500 (fighter_GetReactionStunFrames) and sub_82322120 (cam_StepViewCycleOnPadButton).
inline constexpr uint32_t kHitInfoBase = 0x8310195Cu;
inline constexpr uint32_t kHitInfoStride = 0x250u;
inline constexpr uint32_t kHitIdxOffset = 0u;      // 0x8310195C: u8 hit index (1-based; 0 underflows to -1 -> pcVar2[-1])
inline constexpr uint32_t kHitKindOffset = 4u;     // 0x83101960: u8 hit kind (0x0E = slot hit-table path)
inline constexpr uint32_t kHitSubOffset = 6u;      // 0x83101962: u8 sub-record index (*0x20 + 4)
inline constexpr uint32_t kHitSlotOffset = 0x11u;  // 0x8310196D: u8 fighter load slot (0..3)
inline constexpr uint32_t kHitSlotsTable = 0x830AD880u;  // 0x830AD870 + 0x10 (per-slot hit table pointer, stride 0x84)

// Returns true when sub_82504500 would perform a signed underflow read (pcVar2[-1] when hit_idx == 0)
// or dereference an out-of-bounds/null 0x830AD880[slot] hit-list pointer in move types 7/8/9/15 (hit_kind == 0x0E).
template <class Mem>
bool AnswersDamageExtra(const Mem& mem, uint32_t player, uint8_t move_type) {
  if (player >= kPlayers) return false;
  const uint32_t hit = kHitInfoBase + player * kHitInfoStride;
  const uint8_t hit_idx = mem(hit + kHitIdxOffset);
  if (move_type == 10 || move_type == 11) {
    return hit_idx == 0;
  }
  if (move_type == 7 || move_type == 8 || move_type == 9 || move_type == 15) {
    if (mem(hit + kHitKindOffset) != 0x0Eu) return false;
    const uint8_t slot = mem(hit + kHitSlotOffset);
    if (slot >= kSlotCount) return true;
    const uint32_t table = detail::Be32(mem, kHitSlotsTable + uint32_t(slot) * kSlotSize);
    if (table == 0) return true;
    const uint32_t list = detail::Be32(mem, table + uint32_t(mem(hit + kHitSubOffset)) * 0x20u + 4u);
    if (list == 0) return true;
    return hit_idx == 0;
  }
  return false;
}

// sub_82322120 (cam_StepViewCycleOnPadButton): in Watch / AI-vs-AI modes (0x0F, 0x10), if all four human-controller
// bytes at 0x830B8C84..87 are 0, loc_823221FC loads an uninitialized stack word 80(r1) and indexes 0x830366E8 + r7*44.
inline constexpr uint32_t kGameModeAddr = 0x82FCC93Bu;
inline constexpr uint32_t kHumanFlagsAddr = 0x830B8C84u;

inline bool CamCycleHasNoHumanPad(uint8_t mode, const uint8_t human_flags[4]) {
  if (mode != 0x0Fu && mode != 0x10u) return false;
  return human_flags[0] == 0 && human_flags[1] == 0 && human_flags[2] == 0 && human_flags[3] == 0;
}

// sub_82508A08 (fight_AreFightersSettled) & sub_8250A7B0 (fighter_PlaceAfterReaction):
// On multi-tier non-Tag stages unlocked by doa4_tag_all_stages (e.g. DOATEC Great Hall, Seaside Market), a Tag-KO
// during a stair/cliff stage transition sets DAT_830acfbc != 0 and polls fight_AreFightersSettled (sub_82508A08) in
// fight phase 3 (where fight_StepStageTransitionPhase 0x824F74C0 runs every frame). Because official Tag stages never
// have stage transitions, sub_82508A08 returns 1 immediately when a KO'd fighter hits downed state 0xC or when its
// 0x78-frame settle counter (0x83101664) hits 0 — even while DAT_83035cd7 == 1 and the surviving opponent has not yet
// jumped down to the lower tier (sub_824F6FB0). Entering Tag-KO phase 1 then stops sub_824F74C0 mid-transition.
//
// Layer 1 (sub_82508A08): when sub_82508A08 returns 1 while a stage transition is still active and at least one fighter
// is alive (double Tag-KO forbids jumping down in sub_824F6FB0), keep returning 0 up to a deterministic guest-memory
// safety cap on 0x83101664 (-240 frames past 0) so the stair roll, opponent jump-down, fighter_ResetEdgeStateIfSettled
// (0x824FD968), and camera exit from mode 0x1B (0x82314278) all finish naturally before Tag-KO entry runs.
//
// Layer 2 (sub_8250A7B0 fallback): if Tag entry ever runs while stage-transition state is still active (e.g. double
// Tag-KO, manual tag-in, or safety cap), clear the ENTIRE stage-transition state machine (exact set reset by
// fighter_ResetEdgeStateIfSettled 0x824FD968 + fight_ResetFightRuntimeFlags 0x82510710). Clearing only one side left
// DAT_83035cd7 permanently wedged at 1 (blocking fighter_ResetEdgeStateIfSettled forever), which disabled stair
// rolling/collision (0x824FA580 / 0x824F6D18 / 0x824F7AF0), returned stale cached ground heights in
// stage_QueryGroundHeight (0x82427B88), and left the camera stuck in mode 0x1B (0x82314278).
// Official Tag stages leave all of these fields at their idle values, so both layers are deterministic no-ops there.
inline constexpr uint32_t kLifeOffset = 0x24u;                 // 0x83033B64 + side * 0x9C (be16: fighter life)
inline constexpr uint32_t kStageFallOffset = 0x54u;            // 0x83033B94 + side * 0x9C (u8: edgeState, idle 0)
inline constexpr uint32_t kStageEdgeAddr = 0x831019ECu;        // + side * 0x250 (u8: edgeFlag, idle 0)
inline constexpr uint32_t kWallReactionAddr = 0x831019F0u;     // + side * 0x250 (u8: wallReactionStarted, idle 0)
inline constexpr uint32_t kGroundBypassAddr = 0x831019F1u;     // + side * 0x250 (u8: groundCacheValid, idle 0)
inline constexpr uint32_t kStageTransActiveAddr = 0x83035CD7u; // u8: DAT_83035cd7 stage-transition active (idle 0)
inline constexpr uint32_t kStageTransSideAddr = 0x83101660u;   // be32: g_stage_TransitionPhase (idle 0xFFFFFFFF)
inline constexpr uint32_t kSettledCounterAddr = 0x83101664u;   // be32 signed: g_fight_FightersSettledCounter
inline constexpr uint32_t kStageTransHoldPhaseAddr = 0x830CA7BFu;   // u8: g_stage_TransitionHoldPhase (idle 0)
inline constexpr uint32_t kStageTransHoldFramesAddr = 0x831017C4u;  // be32: g_stage_TransitionHoldFrameCounter (idle 0)
inline constexpr uint32_t kStageTransTriggerSideAddr = 0x830CA6B2u; // u8: DAT_830ca6b2 (idle 0xFF)
inline constexpr uint32_t kStageAnchorOwnerAddr = 0x83101914u;      // be32: g_stage_AnchorOwnerSide (idle 0xFFFFFFFF)
inline constexpr int32_t kStageTransSettleMinCounter = -240;        // 4s safety cap past 0 (6s total max wait)

template <class Mem>
bool HasActiveStageTransition(const Mem& mem) {
  if (mem(kStageTransActiveAddr) != 0) return true;
  if (detail::Be32(mem, kStageTransSideAddr) != 0xFFFFFFFFu) return true;
  if (mem(kStageTransHoldPhaseAddr) != 0) return true;
  for (uint32_t s = 0; s < 2u; ++s) {
    if (mem(kFighters + s * kFighterSize + kStageFallOffset) != 0) return true;
    if (mem(kStageEdgeAddr + s * kHitInfoStride) != 0) return true;
  }
  return false;
}

template <class Mem, class Put>
bool ShouldDelayTagKoSettleForStageTransition(const Mem& mem, Put put) {
  if (!HasActiveStageTransition(mem)) return false;
  const uint32_t life0 = detail::Be16(mem, kFighters + 0u * kFighterSize + kLifeOffset);
  const uint32_t life1 = detail::Be16(mem, kFighters + 1u * kFighterSize + kLifeOffset);
  if (life0 == 0u && life1 == 0u) return false;  // double Tag-KO: sub_824F6FB0 will not jump either dead fighter down
  const int32_t counter = int32_t(detail::Be32(mem, kSettledCounterAddr));
  if (counter <= kStageTransSettleMinCounter) return false;
  if (counter <= 0) {
    const uint32_t next = uint32_t(counter - 1);
    put(kSettledCounterAddr + 0, uint8_t(next >> 24));
    put(kSettledCounterAddr + 1, uint8_t(next >> 16));
    put(kSettledCounterAddr + 2, uint8_t(next >> 8));
    put(kSettledCounterAddr + 3, uint8_t(next));
  }
  return true;
}

template <class Mem, class Put>
bool ClearStaleStageTransitionForTagEntry(const Mem& mem, Put put, uint32_t side) {
  if (side >= 2u) return false;
  bool cleared = false;
  auto set_u8 = [&](uint32_t addr, uint8_t val) {
    if (mem(addr) != val) {
      put(addr, val);
      cleared = true;
    }
  };
  auto set_be32 = [&](uint32_t addr, uint32_t val) {
    if (detail::Be32(mem, addr) != val) {
      put(addr + 0, uint8_t(val >> 24));
      put(addr + 1, uint8_t(val >> 16));
      put(addr + 2, uint8_t(val >> 8));
      put(addr + 3, uint8_t(val));
      cleared = true;
    }
  };
  for (uint32_t s = 0; s < 2u; ++s) {
    set_u8(kFighters + s * kFighterSize + kStageFallOffset, 0u);
    set_u8(kStageEdgeAddr + s * kHitInfoStride, 0u);
    set_u8(kWallReactionAddr + s * kHitInfoStride, 0u);
    set_u8(kGroundBypassAddr + s * kHitInfoStride, 0u);
  }
  set_u8(kStageTransActiveAddr, 0u);
  set_be32(kStageTransSideAddr, 0xFFFFFFFFu);
  set_u8(kStageTransHoldPhaseAddr, 0u);
  set_be32(kStageTransHoldFramesAddr, 0u);
  set_u8(kStageTransTriggerSideAddr, 0xFFu);
  set_be32(kStageAnchorOwnerAddr, 0xFFFFFFFFu);
  return cleared;
}

// sub_822F0098 (pad-to-action translator) / sub_82305728 (2P-team Tag partner change check):
// When spectating a 3p/4p online Tag Battle, sub_824B13F0 sees sub_8243C3B0() == -1 (spectator), still sets
// 0x830318F0[side] = 1 (2 human players on team) and fighter[0..1].type = 1, but only populates slot 0 in
// 0x830B8C84/0x830B8C88 ({1,0,0,0} / {0,0xFF,0xFF,0xFF}). Every frame sub_824060A8 mirrors slot 0's local pad into
// slot 2 (0x830366E0 + 2*44) because 0x830B8C84[2] == 0. When the spectator presses a button, sub_82305728(0) passes
// that mirrored button word and pad_id = 0x830B8C88[2] = 0xFF into sub_822F0098; sub_822F3178(0xFF) returns NULL
// (valid IDs are local 0..3 and online remote 5..9), and sub_822F0098 dereferences 0x00000000.
inline constexpr uint32_t kPadConfigIdsAddr = 0x830B8C88u;  // u8[4]: 0..3 local, 5..9 online, 0xFF unassigned
inline constexpr uint32_t kFighterSlotOffset = 33u;         // +33 in fighter record (0x83033B40 + player * 156)
inline constexpr uint32_t kSlotRosterBase = 0x830AD108u;    // 0x830B0000 - 12024 (read by sub_823E61A0)
inline constexpr uint32_t kSlotRosterTeamStride = 77u;
inline constexpr uint32_t kSlotRosterMemberStride = 5u;
inline constexpr uint32_t kSlotRosterIdOffset = 3u;

inline bool PadConfigIdValid(uint8_t pad_id) {
  return pad_id < 4u || (pad_id >= 5u && pad_id <= 9u);
}

// Replicates sub_823E61A0(fighter[player].slot) ^ 2: returns the tag partner's controller slot (0..3).
template <class Mem>
uint32_t PartnerSlotForFighter(const Mem& mem, uint32_t player) {
  const uint8_t target = mem(kFighters + player * kFighterSize + kFighterSlotOffset);
  uint32_t slot = 0u;
  for (uint32_t i = 0u; i < 4u; ++i) {
    const uint32_t team = i & 1u;
    const uint32_t member = i >> 1u;
    const uint32_t addr =
        kSlotRosterBase + team * kSlotRosterTeamStride + member * kSlotRosterMemberStride + kSlotRosterIdOffset;
    if (mem(addr) == target) {
      slot = i;
      break;
    }
  }
  return slot ^ 2u;
}

template <class Mem>
bool ShouldSkipPartnerTagCheck(const Mem& mem, uint32_t player) {
  if (player >= kPlayers) return false;
  const uint32_t partner_slot = PartnerSlotForFighter(mem, player);
  return mem(kHumanFlagsAddr + partner_slot) == 0u || !PadConfigIdValid(mem(kPadConfigIdsAddr + partner_slot));
}

// The empty record in a block of kEmptyBlockSize guest bytes: put(address, byte) writes one guest byte.
template <class Put>
void FillEmptyRecord(uint32_t block, Put put) {
  for (uint32_t i = 0; i < kEmptyBlockSize; ++i) put(block + i, uint8_t(0));
  const uint32_t list = block + 24;
  put(block + 8, uint8_t(list >> 24));
  put(block + 9, uint8_t(list >> 16));
  put(block + 10, uint8_t(list >> 8));
  put(block + 11, uint8_t(list));
  put(list, uint8_t(0xFF));
}

// The app, once the game image is loaded: the guest address of a filled empty record, or 0 (the lookup guard then stands
// down; the damage answer needs no record). Defined in doa4_move_guard_hooks.cpp.
void Install(uint32_t empty_record);

}  // namespace doa4::move_guard
