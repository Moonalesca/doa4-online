// Pure, read-only live frame data reader and Tekken 8-style advantage tracker for DOA4.
//
// Zero SDK or ImGui dependencies and zero guest RAM writes: host-tested by
// tests/host/frame_data_host_test.cpp and safe for all modes including online lockstep
// and rollback netplay.
//
// Guest addresses verified from Ghidra decompiles (re/types/zz_r29_structs.json,
// fighter_StepState7 0x825125A0, fighter_StepStates8_9 0x825127C0,
// fighter_GetMoveReactionSlotCode 0x82506F70, doa4_hitboxes.h, doa4_move_guard.h).

#pragma once

#include <array>
#include <cstdint>
#include <string_view>

#include "doa4_guest.h"

namespace doa4::frame_data {

// Global fight / UI state addresses (Xbox 360 big-endian).
inline constexpr uint32_t kSceneStateAddr = 0x830AD1B2u;      // u8: 4 = active fight/sparring scene (3 = character select)
inline constexpr uint8_t kSceneFight = 4u;
inline constexpr uint32_t kFightStateAddr = 0x830ACF85u;      // u8: 2 = active fight round (0/1 intro, 3+ KO/win/result)
inline constexpr uint8_t kFightStateRound = 2u;
inline constexpr uint32_t kFightPhaseAddr = 0x82FCC952u;      // u8: 0 outside fight, 1 intro, 2/3 active fight, 4..6 end
inline constexpr uint32_t kPauseHoldAddr = 0x82FCCC3Fu;       // u8: non-zero when paused/held
inline constexpr uint32_t kPauseMenuStateAddr = 0x83033A7Bu;  // u8: non-zero when in-fight pause menu is open
inline constexpr uint32_t kWidescreenFlagAddr = 0x8357A0F4u;  // u32: 0 = 4:3, non-zero = 16:9
inline constexpr uint32_t kGameModeAddr = 0x83035CC0u;        // u8: 9 = Sparring, 10 = Command Training

// FighterRecord[2] at 0x83033B40 (stride 0x9C).
inline constexpr uint32_t kFighterRecordBase = 0x83033B40u;
inline constexpr uint32_t kFighterRecordStride = 0x9Cu;
inline constexpr uint32_t kFighterPosXOffset = 0x04u;
inline constexpr uint32_t kFighterPosYOffset = 0x08u;
inline constexpr uint32_t kFighterPosZOffset = 0x0Cu;
inline constexpr uint32_t kFighterActiveOffset = 0x20u;
inline constexpr uint32_t kFighterModelSlotOffset = 0x21u;
inline constexpr uint32_t kFighterMoveFrameOffset = 0x30u;
inline constexpr uint32_t kFighterMoveIdOffset = 0x32u;
inline constexpr uint32_t kFighterStateOffset = 0x37u;
inline constexpr uint32_t kFighterCrouchingOffset = 0x38u;
inline constexpr uint32_t kFighterAttackDirectionOffset = 0x3Cu;  // u8: 0 linear, 1/2 circular (tracking)
inline constexpr uint32_t kFighterAttackPhaseOffset = 0x3Du;  // 0 startup, 1 active, 2 recovery
inline constexpr uint32_t kFighterMoveStartedOffset = 0x40u;
inline constexpr uint32_t kFighterAttackLandedOffset = 0x41u;
inline constexpr uint32_t kFighterHitConnectedOffset = 0x42u;
inline constexpr uint32_t kFighterLaunchStateOffset = 0x4Au;
inline constexpr uint32_t kFighterCanActOffset = 0x4Cu;
inline constexpr uint32_t kFighterLyingDownOffset = 0x4Eu;
inline constexpr uint32_t kFighterBodyPostureOffset = 0x4Fu;  // 0 stand, 1 ground, 2 falling, 3 air
inline constexpr uint32_t kFighterAttackLevelOffset = 0x50u;  // u16: 0/1 High, 2 Mid, 3 Low
inline constexpr uint32_t kFighterReactionSlotCodeOffset = 0x5Bu;
inline constexpr uint32_t kFighterGotHitOffset = 0x5Du;
inline constexpr uint32_t kFighterComboActiveOffset = 0x60u;
inline constexpr uint32_t kFighterComboHitCountOffset = 0x61u;
inline constexpr uint32_t kFighterTableSlotOffset = 0x98u;

// FighterSideBlock[2] at 0x83101918 (stride 0x250).
inline constexpr uint32_t kFighterSideBlockBase = 0x83101918u;
inline constexpr uint32_t kFighterSideBlockStride = 0x250u;
inline constexpr uint32_t kSideHitCommittedOffset = 0x10u;
inline constexpr uint32_t kSideMoveTicksOffset = 0x1Cu;
inline constexpr uint32_t kSideMoveElapsedOffset = 0x1Eu;
inline constexpr uint32_t kSideAirborneOffset = 0x2Fu;
inline constexpr uint32_t kSideAttackLandedOffset = 0x37u;
inline constexpr uint32_t kSideLastHitDamageOffset = 0x40u;
inline constexpr uint32_t kSideComboDamageOffset = 0x42u;
inline constexpr uint32_t kSideHitAttackerMoveIdOffset = 0x46u;
inline constexpr uint32_t kSideHitReactionIdOffset = 0x4Au;
inline constexpr uint32_t kSideHitAttackerSlotOffset = 0x55u;
inline constexpr uint32_t kSideHitFromBackupOffset = 0x5Bu;
inline constexpr uint32_t kSideHitStateClassOffset = 0x61u;    // 0 normal, 1 Hi-CH, 2 CH, 3 crouching/guarding
inline constexpr uint32_t kSideThrowStateClassOffset = 0x62u;  // 0 normal, 1 Hi-CH, 2 CH
inline constexpr uint32_t kSideStunStateOffset = 0x70u;        // 0 none, 1/2 stun

// MovePackTables[4] at 0x830AD870 (stride 0x84).
inline constexpr uint32_t kMovePackTableBase = 0x830AD870u;
inline constexpr uint32_t kMovePackTableStride = 0x84u;
inline constexpr uint32_t kMovePackSlotCount = 4u;
inline constexpr uint32_t kPackMovesOffset = 0x00u;       // MoveEntry* (stride 10)
inline constexpr uint32_t kPackAttackRowsOffset = 0x08u;  // MoveAttackRow* (stride 0x40); also end of moves table
inline constexpr uint32_t kPackTimingRowsOffset = 0x50u;  // uint16_t* (8 halfwords = 16 bytes per moveId)
inline constexpr uint32_t kMoveEntrySize = 10u;
inline constexpr uint32_t kMoveEntryRowOffset = 5u;
inline constexpr uint32_t kAttackRowStride = 0x40u;
inline constexpr uint32_t kAttackRowDirLevelOffset = 0x22u;  // u8: bits 2..7 attack direction (tracking), bits 0..1 level
inline constexpr uint32_t kAttackRowGuardAdvOffset = 0x27u;  // int8_t: guard stun subtract (fighter_StepState7)
inline constexpr uint32_t kAttackRowHitAdvOffset = 0x28u;    // int8_t: hit stun subtract (fighter_StepStates8_9)
inline constexpr uint32_t kAttackRowDamageOffset = 0x2Bu;    // u8: base damage
inline constexpr uint16_t kCommonMoveIdThreshold = 0x4000u;
inline constexpr uint16_t kScaledHitMoveIdLimit = 0x41A8u;

// FighterRecord.state (+0x37) constants.
inline constexpr uint8_t kStateNeutral = 0x00u;
inline constexpr uint8_t kStateMoveOrJump = 0x01u;
inline constexpr uint8_t kStateAirAttack = 0x02u;
inline constexpr uint8_t kStateStrike = 0x03u;
inline constexpr uint8_t kStateThrower = 0x04u;
inline constexpr uint8_t kStateHoldStance = 0x05u;
inline constexpr uint8_t kStateHolder = 0x06u;
inline constexpr uint8_t kStateGuard = 0x07u;
inline constexpr uint8_t kStateHitstun = 0x08u;
inline constexpr uint8_t kStateKnockdownOrHit = 0x09u;
inline constexpr uint8_t kStateThrown = 0x0Au;
inline constexpr uint8_t kStateHeld = 0x0Bu;
inline constexpr uint8_t kStateDownOrWakeup = 0x0Cu;
inline constexpr uint8_t kStateSpecialMove = 0x0Du;
inline constexpr uint8_t kStateDownAttack = 0x0Eu;
inline constexpr uint8_t kStateDownHit = 0x0Fu;
inline constexpr uint8_t kStateThrowAttempt = 0x10u;

// Per-frame scene light pool used by fighter main-pass draw (sub_8234F9A8 -> sub_8276E008 -> sub_82354160).
inline constexpr uint32_t kLightPoolHeaderAddr = 0x8357BFB0u;  // +0x00 ptr, +0x08 count, +0x0C cap (32)
inline constexpr uint32_t kLightPoolEntrySize = 384u;          // 0x180 bytes per light slot

enum class DisplayMode : uint8_t {
  kOff = 0,
  kSimple = 1,
  kDetailed = 2,
};

enum class HitLevel : uint8_t {
  kNone = 0,
  kHigh,
  kMid,
  kLow,
  kThrow,
  kHold,
  kDown,
};

enum class Outcome : uint8_t {
  kNone = 0,
  kWhiff,
  kHit,
  kPunish,
  kCounterHit,
  kHiCounterHit,
  kStun,
  kBlock,
  kGuard,
  kThrow,
  kCounterThrow,
  kHiCounterThrow,
  kHold,
  kCounterHold,
  kHiCounterHold,
};

enum class CharacterTint : uint8_t {
  kNone = 0,
  kBlue = 1,  // Actionable first / plus frames (Tekken Blue)
  kRed = 2,   // Recovering / minus frames / locked (Tekken Red)
};

// Bitmask of detected DOA4 move properties shown in Detailed mode.
inline constexpr uint8_t kMovePropTracking = 1u << 0;    // TRK: circular / tracking strike (attackDirection != 0)
inline constexpr uint8_t kMovePropGuardBreak = 1u << 1;  // GB: guard break / plus on block
inline constexpr uint8_t kMovePropHighCrush = 1u << 2;   // TC: tech crouch (evades highs during move)
inline constexpr uint8_t kMovePropLowCrush = 1u << 3;    // TJ: tech jump (evades lows during move)

enum class FighterActionState : uint8_t {
  kNeutral = 0,
  kMoving,
  kStartup,
  kActive,
  kRecovery,
  kBlockstun,
  kHitstun,
  kCriticalStun,
  kLaunched,
  kDown,
  kThrow,
  kHold,
  kThrown,
  kHeld,
};

enum class Posture : uint8_t {
  kStand = 0,
  kCrouch,
  kAir,
  kDown,
};

enum class AdvTier : uint8_t {
  kNeutral = 0,
  kPlus,
  kMinusSafe,
  kMinusThrowPunish,  // <= -5 in DOA4
  kMinusJabPunish,    // <= -9 in DOA4
};

enum class AdvStateSuffix : uint8_t {
  kNone = 0,
  kAirborne,  // 'a' — opponent launched / airborne
  kDown,      // 'd' — opponent knocked down / grounded
  kCrouch,    // 'c' — opponent forced crouching
};

struct RawFighter {
  bool active = false;
  uint16_t move_id = 0;
  uint16_t move_frame = 0;
  uint16_t move_ticks = 0;
  uint16_t move_elapsed = 0;
  uint8_t state = 0;
  uint8_t attack_phase = 0;
  bool crouching = false;
  bool lying_down = false;
  bool airborne = false;
  uint8_t body_posture = 0;
  uint8_t launch_state = 0;
  bool can_act = true;
  bool move_started = false;
  bool attack_landed = false;
  bool hit_connected = false;
  bool got_hit = false;
  bool hit_committed = false;
  bool hit_from_backup = false;
  uint16_t attack_level = 0;
  uint8_t attack_direction = 0;
  uint8_t reaction_slot_code = 0xFFu;
  uint8_t hit_state_class = 0;
  uint8_t throw_state_class = 0;
  uint8_t stun_state = 0;
  bool combo_active = false;
  uint8_t combo_hits = 0;
  uint16_t last_hit_damage = 0;
  uint16_t combo_damage = 0;

  // Static move timing decoded from this fighter's active move pack.
  bool has_table_timing = false;
  uint16_t table_startup = 0;
  uint16_t table_active = 0;
  uint16_t table_recovery = 0;
  bool has_table_guard_adv = false;
  int8_t table_guard_adv = 0;
  bool has_table_hit_adv = false;
  int8_t table_hit_adv = 0;
  uint8_t table_base_damage = 0;
  bool table_is_tracking = false;

  // Attacker's hit row decoded via this defender's FighterSideBlock (for instant contact preview).
  bool has_received_guard_adv = false;
  int8_t received_guard_adv = 0;
  bool has_received_hit_adv = false;
  int8_t received_hit_adv = 0;
};

struct RawTick {
  bool in_fight = false;
  bool paused = false;
  bool in_sparring = false;
  float aspect = 16.0f / 9.0f;
  float distance = 0.0f;
  RawFighter fighters[2]{};
};

struct FighterHud {
  uint16_t startup = 0;
  uint16_t active_frames = 0;
  uint16_t recovery = 0;
  uint16_t total_frames = 0;
  bool has_breakdown = false;  // true when startup/active/recovery all come from table
  bool has_advantage = false;
  bool advantage_at_least = false;  // true when a no-preview stun/throw/hold was canceled early into a follow-up
  AdvStateSuffix advantage_suffix = AdvStateSuffix::kNone;
  int advantage = 0;
  uint8_t hit_active_frame = 0;  // 1-based active frame on contact (>1 = meaty / late-active hit)
  uint8_t move_props = 0;        // kMoveProp* bitmask
  CharacterTint char_tint = CharacterTint::kNone;
  HitLevel hit_level = HitLevel::kNone;
  Outcome outcome = Outcome::kNone;
  FighterActionState action_state = FighterActionState::kNeutral;
  Posture posture = Posture::kStand;
  uint16_t last_damage = 0;
  uint16_t combo_damage = 0;
  uint8_t combo_hits = 0;
  uint32_t frames_since_update = 0;
};

struct HudSnapshot {
  bool active = false;
  bool in_sparring = false;
  float aspect = 16.0f / 9.0f;
  float distance = 0.0f;
  FighterHud fighters[2]{};
};

DisplayMode ParseDisplayMode(std::string_view text);
const char* DisplayModeName(DisplayMode mode);
const char* DisplayModeLabel(DisplayMode mode);
DisplayMode NextDisplayMode(DisplayMode mode);

AdvTier ClassifyAdvantage(bool has_advantage, int advantage);
const char* AdvantageSuffixText(AdvStateSuffix suffix);
const char* HitLevelText(HitLevel level);
const char* OutcomeText(Outcome outcome, bool compact);
const char* ActionStateText(FighterActionState state);
const char* PostureText(Posture posture);

struct SimplePanelLayout {
  float p1_x = 0.0f;
  float p2_x = 0.0f;
  float y = 0.0f;
  float panel_w = 0.0f;
  float panel_h = 0.0f;
};

// Computes Simple-mode P1/P2 HUD strip geometry inside the active game viewport.
// Online fights place both strips symmetrically closer to the bottom-center of the screen;
// offline & Sparring keep the classic bottom-corner placement (lifted in Sparring above the command bar).
SimplePanelLayout ComputeSimplePanelLayout(float rect_x, float rect_y, float rect_w, float rect_h,
                                           float scale, bool in_sparring, bool online);

RawTick ReadRawTick(const GuestBytes& guest);

class Tracker {
 public:
  static constexpr size_t kRollbackRingSize = 32;

  void Reset();
  void Step(const RawTick& tick, int64_t rollback_frame_key = -1);
  const HudSnapshot& Snapshot() const { return state_.snap; }

 private:
  struct SideTrack {
    uint8_t prev_state = kStateNeutral;
    uint16_t prev_move_id = 0;
    uint8_t prev_attack_phase = 0;
    bool prev_actionable = true;
    bool prev_in_recovery = false;
    uint16_t observed_startup_ticks = 0;
    bool observed_startup_locked = false;
    int active_frame_offset = 0;
  };

  struct State {
    HudSnapshot snap{};
    SideTrack sides[2]{};
    bool exchange_has_contact = false;
    bool exchange_counting = false;
    bool exchange_has_preview = false;
    bool exchange_early_followup = false;
    uint8_t exchange_free_side = 0;
    uint8_t exchange_attacker = 0;
    int exchange_preview_abs = 0;
    int exchange_running_adv = 0;
  };

  struct Checkpoint {
    int64_t key = -1;
    State state{};
  };

  void StepCore(const RawTick& tick);

  State state_{};
  std::array<Checkpoint, kRollbackRingSize> ring_{};
  int64_t last_frame_key_ = -1;
};

}  // namespace doa4::frame_data
