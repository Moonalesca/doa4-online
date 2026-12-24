// Pure, read-only live frame data reader and Tekken 8-style advantage tracker for DOA4.

#include "doa4_frame_data.h"

#include <algorithm>
#include <bit>
#include <cctype>
#include <cmath>
#include <cstdlib>

namespace doa4::frame_data {

namespace {

// Xbox 360 guest heap and static XEX image occupy >= 0x10000000 (0x00010000..0x0FFFFFFF is reserved
// unmapped by doa4_lowmem.h). Rejecting null, misaligned, and out-of-range pointers keeps table reads
// strictly fault-free during loads, tag switches, and common-move transitions.
constexpr uint32_t kGuestPtrMin = 0x10000000u;
constexpr uint32_t kGuestPtrMax = 0xE0000000u;
constexpr uint32_t kMaxMoveCountPerPack = 0x4000u;

uint16_t ReadBe16(const GuestBytes& guest, uint32_t addr) {
  return uint16_t((uint16_t(guest.Read(addr)) << 8) | uint16_t(guest.Read(addr + 1u)));
}

float ReadBeFloat(const GuestBytes& guest, uint32_t addr) {
  return std::bit_cast<float>(guest.ReadBe32(addr));
}

bool IsValidGuestPtr(uint32_t ptr, uint32_t align = 4u) {
  if (ptr < kGuestPtrMin || ptr >= kGuestPtrMax) return false;
  if (align > 1u && (ptr % align) != 0u) return false;
  return true;
}

bool EqualsIgnoreCase(std::string_view a, std::string_view b) {
  if (a.size() != b.size()) return false;
  for (size_t i = 0; i < a.size(); ++i) {
    if (std::tolower(static_cast<unsigned char>(a[i])) !=
        std::tolower(static_cast<unsigned char>(b[i]))) {
      return false;
    }
  }
  return true;
}

bool IsOffensiveState(uint8_t st) {
  return st == kStateAirAttack || st == kStateStrike || st == kStateThrower ||
         st == kStateHoldStance || st == kStateHolder || st == kStateDownAttack ||
         st == kStateThrowAttempt;
}

bool IsActionable(const RawFighter& f) {
  if (f.state == kStateNeutral || f.state == kStateMoveOrJump) {
    return true;
  }
  return f.can_act;
}

HitLevel ClassifyHitLevel(const RawFighter& f) {
  if (f.state == kStateThrower || f.state == kStateThrowAttempt) return HitLevel::kThrow;
  if (f.state == kStateHoldStance || f.state == kStateHolder) return HitLevel::kHold;
  if (f.state == kStateDownAttack) return HitLevel::kDown;
  if (f.state == kStateStrike || f.state == kStateAirAttack) {
    // Verified from fighter_GetMoveReactionSlotCode (0x82506F70) and fighter_IsHitContactAllowed (0x82515738):
    // attackLevel 0/1 = High, 2 = Mid, 3 = Low.
    switch (f.attack_level) {
      case 0u:
      case 1u:
        return HitLevel::kHigh;
      case 2u:
        return HitLevel::kMid;
      case 3u:
        return HitLevel::kLow;
      default:
        break;
    }
    if (f.reaction_slot_code <= 1u) return HitLevel::kHigh;
    if (f.reaction_slot_code <= 3u) return HitLevel::kMid;
    if (f.reaction_slot_code <= 5u) return HitLevel::kLow;
  }
  return HitLevel::kNone;
}

Posture ClassifyPosture(const RawFighter& f) {
  if (f.lying_down || f.body_posture == 1u || f.state == kStateDownOrWakeup || f.state == kStateDownHit) {
    return Posture::kDown;
  }
  if (f.airborne || f.body_posture == 2u || f.body_posture == 3u ||
      f.launch_state == 2u || f.launch_state == 3u) {
    return Posture::kAir;
  }
  if (f.crouching) return Posture::kCrouch;
  return Posture::kStand;
}

AdvStateSuffix ClassifyDefenderSuffix(const RawFighter& df) {
  if (df.airborne || df.launch_state == 2u || df.launch_state == 3u ||
      df.body_posture == 2u || df.body_posture == 3u) {
    return AdvStateSuffix::kAirborne;
  }
  if (df.lying_down || df.body_posture == 1u || df.state == kStateDownOrWakeup ||
      df.state == kStateDownHit) {
    return AdvStateSuffix::kDown;
  }
  if (df.crouching) {
    return AdvStateSuffix::kCrouch;
  }
  return AdvStateSuffix::kNone;
}

// Promote suffix priority: kAirborne ('a') > kDown ('d') > kCrouch ('c') > kNone.
// Prevents a launcher ('a') from downgrading to 'd' when the victim lands on the ground.
AdvStateSuffix PromoteSuffix(AdvStateSuffix current, AdvStateSuffix observed) {
  if (current == AdvStateSuffix::kAirborne || observed == AdvStateSuffix::kAirborne) {
    return AdvStateSuffix::kAirborne;
  }
  if (current == AdvStateSuffix::kDown || observed == AdvStateSuffix::kDown) {
    return AdvStateSuffix::kDown;
  }
  if (current == AdvStateSuffix::kCrouch || observed == AdvStateSuffix::kCrouch) {
    return AdvStateSuffix::kCrouch;
  }
  return AdvStateSuffix::kNone;
}

FighterActionState ClassifyActionState(const RawFighter& f) {
  switch (f.state) {
    case kStateNeutral:
      return FighterActionState::kNeutral;
    case kStateMoveOrJump:
    case kStateSpecialMove:
      return FighterActionState::kMoving;
    case kStateStrike:
    case kStateAirAttack:
    case kStateDownAttack:
      if (f.attack_phase == 0u) return FighterActionState::kStartup;
      if (f.attack_phase == 1u) return FighterActionState::kActive;
      return FighterActionState::kRecovery;
    case kStateThrower:
    case kStateThrowAttempt:
      return FighterActionState::kThrow;
    case kStateHoldStance:
    case kStateHolder:
      return FighterActionState::kHold;
    case kStateGuard:
      return f.can_act ? FighterActionState::kNeutral : FighterActionState::kBlockstun;
    case kStateHitstun:
      if (f.can_act) return FighterActionState::kNeutral;
      return (f.stun_state != 0u) ? FighterActionState::kCriticalStun : FighterActionState::kHitstun;
    case kStateKnockdownOrHit:
      if (f.can_act) return FighterActionState::kNeutral;
      if (f.airborne || f.launch_state == 2u || f.launch_state == 3u || f.body_posture == 2u ||
          f.body_posture == 3u) {
        return FighterActionState::kLaunched;
      }
      if (f.lying_down || f.body_posture == 1u) return FighterActionState::kDown;
      return FighterActionState::kHitstun;
    case kStateThrown:
      return FighterActionState::kThrown;
    case kStateHeld:
      return FighterActionState::kHeld;
    case kStateDownOrWakeup:
    case kStateDownHit:
      return f.can_act ? FighterActionState::kNeutral : FighterActionState::kDown;
    default:
      return FighterActionState::kNeutral;
  }
}

bool ReadAttackRowOffsets(const GuestBytes& guest, uint8_t slot, uint8_t row, int8_t* out_guard_adv,
                          int8_t* out_hit_adv, uint8_t* out_damage, bool* out_is_tracking = nullptr) {
  if (slot >= kMovePackSlotCount || row == 0xFFu) return false;
  const uint32_t pack_base = kMovePackTableBase + uint32_t(slot) * kMovePackTableStride;
  const uint32_t attack_rows_ptr = guest.ReadBe32(pack_base + kPackAttackRowsOffset);
  if (!IsValidGuestPtr(attack_rows_ptr, 4u)) return false;

  const uint32_t row_addr = attack_rows_ptr + uint32_t(row) * kAttackRowStride;
  if (row_addr < attack_rows_ptr || row_addr + kAttackRowStride > kGuestPtrMax) return false;

  if (out_guard_adv) *out_guard_adv = static_cast<int8_t>(guest.Read(row_addr + kAttackRowGuardAdvOffset));
  if (out_hit_adv) *out_hit_adv = static_cast<int8_t>(guest.Read(row_addr + kAttackRowHitAdvOffset));
  if (out_damage) *out_damage = guest.Read(row_addr + kAttackRowDamageOffset);
  if (out_is_tracking) *out_is_tracking = (guest.Read(row_addr + kAttackRowDirLevelOffset) >> 2) != 0u;
  return true;
}

void PopulateMovePackFields(const GuestBytes& guest, uint8_t table_slot, uint16_t move_id,
                            RawFighter* out) {
  if (table_slot >= kMovePackSlotCount || move_id == 0u || move_id >= kCommonMoveIdThreshold) return;

  const uint32_t pack_base = kMovePackTableBase + uint32_t(table_slot) * kMovePackTableStride;
  const uint32_t moves_ptr = guest.ReadBe32(pack_base + kPackMovesOffset);
  const uint32_t attack_rows_ptr = guest.ReadBe32(pack_base + kPackAttackRowsOffset);
  const uint32_t timing_rows_ptr = guest.ReadBe32(pack_base + kPackTimingRowsOffset);

  if (!IsValidGuestPtr(moves_ptr, 2u) || !IsValidGuestPtr(attack_rows_ptr, 4u)) return;
  if (attack_rows_ptr <= moves_ptr) return;

  const uint32_t move_count =
      std::min<uint32_t>((attack_rows_ptr - moves_ptr) / kMoveEntrySize, kMaxMoveCountPerPack);
  if (uint32_t(move_id) >= move_count) return;

  if (IsValidGuestPtr(timing_rows_ptr, 2u)) {
    const uint32_t t_addr = timing_rows_ptr + uint32_t(move_id) * 16u;
    if (t_addr >= timing_rows_ptr && t_addr + 16u <= kGuestPtrMax) {
      out->table_startup = ReadBe16(guest, t_addr + 0u);
      out->table_active = ReadBe16(guest, t_addr + 2u);
      out->table_recovery = ReadBe16(guest, t_addr + 4u);
      out->has_table_timing =
          (out->table_startup > 0u || out->table_active > 0u || out->table_recovery > 0u);
    }
  }

  const uint32_t entry_addr = moves_ptr + uint32_t(move_id) * kMoveEntrySize;
  const uint8_t row = guest.Read(entry_addr + kMoveEntryRowOffset);
  int8_t guard_adv = 0;
  int8_t hit_adv = 0;
  uint8_t dmg = 0;
  bool is_tracking = false;
  if (ReadAttackRowOffsets(guest, table_slot, row, &guard_adv, &hit_adv, &dmg, &is_tracking)) {
    out->has_table_guard_adv = true;
    out->table_guard_adv = guard_adv;
    out->has_table_hit_adv = true;
    out->table_hit_adv = hit_adv;
    out->table_base_damage = dmg;
    out->table_is_tracking = is_tracking;
  }
}

}  // namespace

DisplayMode ParseDisplayMode(std::string_view text) {
  if (EqualsIgnoreCase(text, "simple") || text == "1") return DisplayMode::kSimple;
  if (EqualsIgnoreCase(text, "detailed") || text == "2") return DisplayMode::kDetailed;
  return DisplayMode::kOff;
}

const char* DisplayModeName(DisplayMode mode) {
  switch (mode) {
    case DisplayMode::kSimple:
      return "simple";
    case DisplayMode::kDetailed:
      return "detailed";
    case DisplayMode::kOff:
    default:
      return "off";
  }
}

const char* DisplayModeLabel(DisplayMode mode) {
  switch (mode) {
    case DisplayMode::kSimple:
      return "Simple";
    case DisplayMode::kDetailed:
      return "Detailed";
    case DisplayMode::kOff:
    default:
      return "Off";
  }
}

DisplayMode NextDisplayMode(DisplayMode mode) {
  switch (mode) {
    case DisplayMode::kOff:
      return DisplayMode::kSimple;
    case DisplayMode::kSimple:
      return DisplayMode::kDetailed;
    case DisplayMode::kDetailed:
    default:
      return DisplayMode::kOff;
  }
}

AdvTier ClassifyAdvantage(bool has_advantage, int advantage) {
  if (!has_advantage || advantage == 0) return AdvTier::kNeutral;
  if (advantage > 0) return AdvTier::kPlus;
  if (advantage <= -9) return AdvTier::kMinusJabPunish;
  if (advantage <= -5) return AdvTier::kMinusThrowPunish;
  return AdvTier::kMinusSafe;
}

const char* AdvantageSuffixText(AdvStateSuffix suffix) {
  switch (suffix) {
    case AdvStateSuffix::kAirborne:
      return "a";
    case AdvStateSuffix::kDown:
      return "d";
    case AdvStateSuffix::kCrouch:
      return "c";
    case AdvStateSuffix::kNone:
    default:
      return "";
  }
}

const char* HitLevelText(HitLevel level) {
  switch (level) {
    case HitLevel::kHigh:
      return "HIGH";
    case HitLevel::kMid:
      return "MID";
    case HitLevel::kLow:
      return "LOW";
    case HitLevel::kThrow:
      return "THROW";
    case HitLevel::kHold:
      return "HOLD";
    case HitLevel::kDown:
      return "DOWN";
    case HitLevel::kNone:
    default:
      return "--";
  }
}

const char* OutcomeText(Outcome outcome, bool compact) {
  switch (outcome) {
    case Outcome::kWhiff:
      return "WHIFF";
    case Outcome::kHit:
      return "HIT";
    case Outcome::kPunish:
      return "PUNISH";
    case Outcome::kCounterHit:
      return compact ? "CH" : "COUNTER";
    case Outcome::kHiCounterHit:
      return compact ? "HI-CH" : "HI-COUNTER";
    case Outcome::kStun:
      return "STUN";
    case Outcome::kBlock:
      return "BLOCK";
    case Outcome::kGuard:
      return "GUARD";
    case Outcome::kThrow:
      return "THROW";
    case Outcome::kCounterThrow:
      return compact ? "C-THROW" : "COUNTER THROW";
    case Outcome::kHiCounterThrow:
      return compact ? "HI-THROW" : "HI-COUNTER THROW";
    case Outcome::kHold:
      return "HOLD";
    case Outcome::kCounterHold:
      return compact ? "C-HOLD" : "COUNTER HOLD";
    case Outcome::kHiCounterHold:
      return compact ? "HI-HOLD" : "HI-COUNTER HOLD";
    case Outcome::kNone:
    default:
      return "";
  }
}

const char* ActionStateText(FighterActionState state) {
  switch (state) {
    case FighterActionState::kNeutral:
      return "Neutral";
    case FighterActionState::kMoving:
      return "Moving";
    case FighterActionState::kStartup:
      return "Startup";
    case FighterActionState::kActive:
      return "Active";
    case FighterActionState::kRecovery:
      return "Recovery";
    case FighterActionState::kBlockstun:
      return "Blockstun";
    case FighterActionState::kHitstun:
      return "Hitstun";
    case FighterActionState::kCriticalStun:
      return "Critical Stun";
    case FighterActionState::kLaunched:
      return "Launched";
    case FighterActionState::kDown:
      return "Down";
    case FighterActionState::kThrow:
      return "Throw";
    case FighterActionState::kHold:
      return "Hold";
    case FighterActionState::kThrown:
      return "Thrown";
    case FighterActionState::kHeld:
      return "Held";
    default:
      return "Neutral";
  }
}

const char* PostureText(Posture posture) {
  switch (posture) {
    case Posture::kCrouch:
      return "CROUCH";
    case Posture::kAir:
      return "AIR";
    case Posture::kDown:
      return "DOWN";
    case Posture::kStand:
    default:
      return "STAND";
  }
}

RawTick ReadRawTick(const GuestBytes& guest) {
  RawTick tick{};
  if (!guest.read) return tick;

  // Strictly gate to an active fight/sparring round: never show in menus, character select
  // (scene_state == 3), round intros (fight_state == 1), victory poses, or result screens.
  if (guest.Read(kSceneStateAddr) != kSceneFight) return tick;
  if (guest.Read(kFightStateAddr) != kFightStateRound) return tick;

  const uint8_t fight_phase = guest.Read(kFightPhaseAddr);
  // Active fight phases: 2 (live fight) and 3 (KO/round finish transition).
  if (fight_phase != 2u && fight_phase != 3u) return tick;

  tick.in_fight = true;
  tick.paused = (guest.Read(kPauseHoldAddr) != 0u) || (guest.Read(kPauseMenuStateAddr) != 0u);
  const uint8_t game_mode = guest.Read(kGameModeAddr);
  tick.in_sparring = (game_mode == 9u || game_mode == 10u);
  tick.aspect = (guest.ReadBe32(kWidescreenFlagAddr) != 0u) ? (16.0f / 9.0f) : (4.0f / 3.0f);

  float pos_x[2]{};
  float pos_z[2]{};

  for (uint32_t side = 0; side < 2u; ++side) {
    const uint32_t rec = kFighterRecordBase + side * kFighterRecordStride;
    const uint32_t sb = kFighterSideBlockBase + side * kFighterSideBlockStride;
    RawFighter& f = tick.fighters[side];

    f.active = guest.Read(rec + kFighterActiveOffset) != 0u;
    pos_x[side] = ReadBeFloat(guest, rec + kFighterPosXOffset);
    pos_z[side] = ReadBeFloat(guest, rec + kFighterPosZOffset);
    f.move_frame = ReadBe16(guest, rec + kFighterMoveFrameOffset);
    f.move_id = ReadBe16(guest, rec + kFighterMoveIdOffset);
    f.state = guest.Read(rec + kFighterStateOffset);
    f.crouching = guest.Read(rec + kFighterCrouchingOffset) != 0u;
    f.attack_direction = guest.Read(rec + kFighterAttackDirectionOffset);
    f.attack_phase = guest.Read(rec + kFighterAttackPhaseOffset);
    f.move_started = guest.Read(rec + kFighterMoveStartedOffset) != 0u;
    f.attack_landed = (guest.Read(rec + kFighterAttackLandedOffset) != 0u) ||
                      (guest.Read(sb + kSideAttackLandedOffset) != 0u);
    f.hit_connected = guest.Read(rec + kFighterHitConnectedOffset) != 0u;
    f.launch_state = guest.Read(rec + kFighterLaunchStateOffset);
    f.can_act = guest.Read(rec + kFighterCanActOffset) != 0u;
    f.lying_down = guest.Read(rec + kFighterLyingDownOffset) != 0u;
    f.body_posture = guest.Read(rec + kFighterBodyPostureOffset);
    f.attack_level = ReadBe16(guest, rec + kFighterAttackLevelOffset);
    f.reaction_slot_code = guest.Read(rec + kFighterReactionSlotCodeOffset);
    f.got_hit = guest.Read(rec + kFighterGotHitOffset) != 0u;
    f.combo_active = guest.Read(rec + kFighterComboActiveOffset) != 0u;
    f.combo_hits = guest.Read(rec + kFighterComboHitCountOffset);

    f.hit_committed = guest.Read(sb + kSideHitCommittedOffset) != 0u;
    f.move_ticks = ReadBe16(guest, sb + kSideMoveTicksOffset);
    f.move_elapsed = ReadBe16(guest, sb + kSideMoveElapsedOffset);
    f.airborne = guest.Read(sb + kSideAirborneOffset) != 0u;
    f.last_hit_damage = ReadBe16(guest, sb + kSideLastHitDamageOffset);
    f.combo_damage = ReadBe16(guest, sb + kSideComboDamageOffset);
    f.hit_from_backup = guest.Read(sb + kSideHitFromBackupOffset) != 0u;
    f.hit_state_class = guest.Read(sb + kSideHitStateClassOffset);
    f.throw_state_class = guest.Read(sb + kSideThrowStateClassOffset);
    f.stun_state = guest.Read(sb + kSideStunStateOffset);

    const uint8_t table_slot = guest.Read(rec + kFighterTableSlotOffset);
    PopulateMovePackFields(guest, table_slot, f.move_id, &f);

    // Defender's received attack row (from attacker's move pack via FighterSideBlock).
    const uint8_t atk_slot = guest.Read(sb + kSideHitAttackerSlotOffset);
    const uint8_t reaction_row = guest.Read(sb + kSideHitReactionIdOffset);
    int8_t rx_guard = 0;
    int8_t rx_hit = 0;
    if (ReadAttackRowOffsets(guest, atk_slot, reaction_row, &rx_guard, &rx_hit, nullptr)) {
      f.has_received_guard_adv = true;
      f.received_guard_adv = rx_guard;
      f.has_received_hit_adv = true;
      f.received_hit_adv = rx_hit;
    }
  }

  if (!tick.fighters[0].active || !tick.fighters[1].active) {
    tick.in_fight = false;
    return tick;
  }

  const float dx = pos_x[0] - pos_x[1];
  const float dz = pos_z[0] - pos_z[1];
  const float dist = std::hypot(dx, dz);
  tick.distance = (std::isfinite(dist) && dist < 500.0f) ? dist : 0.0f;
  return tick;
}

void Tracker::Reset() {
  state_ = State{};
  for (Checkpoint& cp : ring_) cp = Checkpoint{};
  last_frame_key_ = -1;
}

void Tracker::Step(const RawTick& tick, int64_t rollback_frame_key) {
  if (rollback_frame_key >= 0) {
    if (last_frame_key_ >= 0 && rollback_frame_key <= last_frame_key_) {
      // Rollback rewind: restore the checkpoint saved immediately before `rollback_frame_key`.
      int64_t best_key = -1;
      const Checkpoint* best = nullptr;
      for (const Checkpoint& cp : ring_) {
        if (cp.key >= 0 && cp.key < rollback_frame_key && cp.key > best_key) {
          best_key = cp.key;
          best = &cp;
        }
      }
      if (best) {
        state_ = best->state;
      } else {
        state_ = State{};
      }
    }
    StepCore(tick);
    const size_t slot = static_cast<size_t>(rollback_frame_key) % kRollbackRingSize;
    ring_[slot].key = rollback_frame_key;
    ring_[slot].state = state_;
    last_frame_key_ = rollback_frame_key;
    return;
  }

  // Non-rollback frame: clear rollback key tracking if we transitioned out of rollback.
  if (last_frame_key_ >= 0) {
    for (Checkpoint& cp : ring_) cp.key = -1;
    last_frame_key_ = -1;
  }
  StepCore(tick);
}

void Tracker::StepCore(const RawTick& tick) {
  if (!tick.in_fight) {
    state_ = State{};
    return;
  }
  if (tick.paused) {
    state_.snap.active = false;
    return;
  }

  state_.snap.active = true;
  state_.snap.in_sparring = tick.in_sparring;
  state_.snap.aspect = tick.aspect;
  state_.snap.distance = tick.distance;

  bool actionable[2]{};
  bool new_offense[2]{};

  for (uint32_t s = 0; s < 2u; ++s) {
    const RawFighter& f = tick.fighters[s];
    FighterHud& hud = state_.snap.fighters[s];
    SideTrack& st = state_.sides[s];

    actionable[s] = IsActionable(f);
    hud.action_state = ClassifyActionState(f);
    hud.posture = ClassifyPosture(f);
    if (f.last_hit_damage > 0u) hud.last_damage = f.last_hit_damage;
    hud.combo_damage = f.combo_damage;
    hud.combo_hits = f.combo_active ? f.combo_hits : 0u;
    if (hud.frames_since_update < 0xFFFFFFFEu) ++hud.frames_since_update;

    const bool offensive_now = IsOffensiveState(f.state);
    const bool offensive_prev = IsOffensiveState(st.prev_state);
    const bool move_changed =
        offensive_now && (f.move_started || !offensive_prev || f.move_id != st.prev_move_id);

    if (move_changed) {
      new_offense[s] = true;
      st.observed_startup_ticks = 0u;
      st.observed_startup_locked = false;
      st.active_frame_offset = 0;

      if (f.has_table_timing && f.table_startup > 0u) {
        hud.startup = f.table_startup;
        hud.active_frames = f.table_active;
        hud.recovery = f.table_recovery;
        hud.total_frames = uint16_t(f.table_startup + f.table_active + f.table_recovery);
        hud.has_breakdown = true;
      } else {
        hud.startup = 0u;
        hud.active_frames = 0u;
        hud.recovery = 0u;
        hud.total_frames = 0u;
        hud.has_breakdown = false;
      }
      hud.hit_active_frame = 0u;
      hud.move_props = 0u;
      if (f.attack_direction != 0u || f.table_is_tracking) {
        hud.move_props |= kMovePropTracking;
      }
      if (f.has_table_guard_adv && f.table_guard_adv < 0) {
        hud.move_props |= kMovePropGuardBreak;
      }

      const HitLevel lvl = ClassifyHitLevel(f);
      if (lvl != HitLevel::kNone) hud.hit_level = lvl;

      // Tentative WHIFF until contact; clear stale advantage from prior completed exchanges,
      // but preserve locked advantage during an ongoing stun/hit follow-up.
      if (f.state == kStateStrike || f.state == kStateAirAttack || f.state == kStateDownAttack ||
          f.state == kStateThrowAttempt || f.state == kStateHoldStance) {
        hud.outcome = Outcome::kWhiff;
        if (!state_.exchange_has_contact) {
          hud.has_advantage = false;
          hud.advantage_at_least = false;
          hud.advantage_suffix = AdvStateSuffix::kNone;
        }
      }
      hud.frames_since_update = 0u;
    }

    // Track observed startup fallback (for common moves >= 0x4000 or missing timing rows),
    // active frame index, and dynamic crush/tracking properties.
    if (offensive_now) {
      if (f.attack_phase <= 1u) {
        if (f.attack_direction != 0u) hud.move_props |= kMovePropTracking;
        if (f.crouching && (f.state == kStateStrike || f.state == kStateThrowAttempt)) {
          hud.move_props |= kMovePropHighCrush;
        }
        if (f.airborne || f.state == kStateAirAttack) {
          hud.move_props |= kMovePropLowCrush;
        }
      }
      if (f.attack_phase == 0u) {
        if (!st.observed_startup_locked && st.observed_startup_ticks < 0xFFFEu) {
          ++st.observed_startup_ticks;
        }
        st.active_frame_offset = 0;
      } else if (f.attack_phase == 1u) {
        if (!st.observed_startup_locked) {
          st.observed_startup_locked = true;
          if (!hud.has_breakdown) {
            hud.startup = uint16_t(st.observed_startup_ticks + 1u);
          }
          st.active_frame_offset = 0;
        } else if (st.prev_attack_phase == 1u) {
          ++st.active_frame_offset;
        }
      }
    }
  }

  // Early follow-up protection: if the currently-free side starts a brand-new attack while the opponent
  // is still locked from the previous hit, freeze live counting so we do not overwrite a big stun
  // advantage with a tiny 2-frame cancel gap. If no static preview was available, mark the partial
  // observed count as a lower bound (`+N+` / `-N-`).
  for (uint32_t s = 0; s < 2u; ++s) {
    const uint32_t opp = s ^ 1u;
    if (new_offense[s] && state_.exchange_has_contact && !actionable[opp] &&
        (state_.exchange_counting || state_.exchange_has_preview)) {
      state_.exchange_early_followup = true;
      if (!state_.exchange_has_preview && state_.exchange_counting) {
        state_.snap.fighters[0].advantage_at_least = true;
        state_.snap.fighters[1].advantage_at_least = true;
      }
      state_.exchange_counting = false;
    }
  }

  // Detect new contact events (block, hit, stun, throw, hold).
  for (uint32_t def = 0; def < 2u; ++def) {
    const uint32_t atk = def ^ 1u;
    const RawFighter& df = tick.fighters[def];
    const RawFighter& af = tick.fighters[atk];
    const SideTrack& dst = state_.sides[def];
    const SideTrack& ast = state_.sides[atk];
    FighterHud& dhud = state_.snap.fighters[def];
    FighterHud& ahud = state_.snap.fighters[atk];

    // 1. Block (Guard state 7)
    const bool entered_guard =
        (df.state == kStateGuard) &&
        (df.hit_committed || df.move_started || dst.prev_state != kStateGuard);
    if (entered_guard) {
      state_.exchange_has_contact = true;
      state_.exchange_attacker = uint8_t(atk);
      state_.exchange_counting = false;
      state_.exchange_early_followup = false;
      state_.exchange_running_adv = 0;
      state_.exchange_has_preview = false;

      ahud.outcome = Outcome::kBlock;
      dhud.outcome = Outcome::kGuard;
      ahud.hit_active_frame = uint8_t(std::min<int>(ast.active_frame_offset + 1, 255));
      ahud.advantage_at_least = false;
      dhud.advantage_at_least = false;
      ahud.advantage_suffix = ClassifyDefenderSuffix(df);
      dhud.advantage_suffix = AdvStateSuffix::kNone;
      ahud.frames_since_update = 0u;
      dhud.frames_since_update = 0u;

      if (df.has_received_guard_adv) {
        // Verified from fighter_StepState7 (0x825125A0): guard duration subtracts (int8_t)field_0x27.
        // Active frame offset k >= 0 (0 on first active frame) adds +k to attacker's advantage.
        const int preview = -int(df.received_guard_adv) + ast.active_frame_offset;
        if (preview > 0) ahud.move_props |= kMovePropGuardBreak;
        ahud.has_advantage = true;
        ahud.advantage = preview;
        dhud.has_advantage = true;
        dhud.advantage = -preview;
        state_.exchange_has_preview = true;
        state_.exchange_preview_abs = std::abs(preview);
      }
      continue;
    }

    // 2. Strike Hit / Stun / Knockdown (states 8, 9, 0xF)
    const bool hit_state = (df.state == kStateHitstun || df.state == kStateKnockdownOrHit ||
                            df.state == kStateDownHit);
    const bool entered_hit =
        hit_state && (df.got_hit || df.hit_committed ||
                      (dst.prev_state != kStateHitstun && dst.prev_state != kStateKnockdownOrHit &&
                       dst.prev_state != kStateDownHit));
    if (entered_hit) {
      state_.exchange_has_contact = true;
      state_.exchange_attacker = uint8_t(atk);
      state_.exchange_counting = false;
      state_.exchange_early_followup = false;
      state_.exchange_running_adv = 0;
      state_.exchange_has_preview = false;

      Outcome atk_out = Outcome::kHit;
      if (df.hit_state_class == 1u) {
        atk_out = Outcome::kHiCounterHit;
      } else if (df.hit_state_class == 2u) {
        atk_out = Outcome::kCounterHit;
      } else if (dst.prev_in_recovery) {
        atk_out = Outcome::kPunish;
      } else if (df.stun_state != 0u || df.state == kStateHitstun) {
        atk_out = Outcome::kStun;
      }
      ahud.outcome = atk_out;
      dhud.outcome = Outcome::kNone;
      ahud.hit_active_frame = uint8_t(std::min<int>(ast.active_frame_offset + 1, 255));
      ahud.advantage_at_least = false;
      dhud.advantage_at_least = false;
      ahud.advantage_suffix = ClassifyDefenderSuffix(df);
      dhud.advantage_suffix = AdvStateSuffix::kNone;
      ahud.frames_since_update = 0u;
      dhud.frames_since_update = 0u;

      // Verified from fighter_StepStates8_9 (0x825127C0): scaled normal hitstun applies when
      // state == 9 && move_id < 0x41A8, adding +3 for non-zero hitStateClass and -1 for backup trade.
      if (df.state == kStateKnockdownOrHit && df.move_id < kScaledHitMoveIdLimit &&
          df.has_received_hit_adv) {
        const int ch_bonus = (df.hit_state_class != 0u) ? 3 : 0;
        const int trade_adj = df.hit_from_backup ? -1 : 0;
        const int preview =
            -int(df.received_hit_adv) + ch_bonus + trade_adj + ast.active_frame_offset;
        ahud.has_advantage = true;
        ahud.advantage = preview;
        dhud.has_advantage = true;
        dhud.advantage = -preview;
        state_.exchange_has_preview = true;
        state_.exchange_preview_abs = std::abs(preview);
      }
      continue;
    }

    // 3. Throw connect (attacker state 4 / victim state 0xA)
    const bool entered_throw =
        (df.state == kStateThrown || af.state == kStateThrower) &&
        (dst.prev_state != kStateThrown && ast.prev_state != kStateThrower);
    if (entered_throw) {
      state_.exchange_has_contact = true;
      state_.exchange_attacker = uint8_t(atk);
      state_.exchange_counting = false;
      state_.exchange_early_followup = false;
      state_.exchange_running_adv = 0;
      state_.exchange_has_preview = false;

      ahud.hit_level = HitLevel::kThrow;
      if (df.throw_state_class == 1u) {
        ahud.outcome = Outcome::kHiCounterThrow;
      } else if (df.throw_state_class == 2u) {
        ahud.outcome = Outcome::kCounterThrow;
      } else {
        ahud.outcome = Outcome::kThrow;
      }
      dhud.outcome = Outcome::kNone;
      ahud.advantage_at_least = false;
      dhud.advantage_at_least = false;
      ahud.advantage_suffix = ClassifyDefenderSuffix(df);
      dhud.advantage_suffix = AdvStateSuffix::kNone;
      ahud.frames_since_update = 0u;
      dhud.frames_since_update = 0u;
      continue;
    }

    // 4. Hold connect (holder state 6 / victim state 0xB)
    const bool entered_hold =
        (df.state == kStateHeld || af.state == kStateHolder) &&
        (dst.prev_state != kStateHeld && ast.prev_state != kStateHolder);
    if (entered_hold) {
      state_.exchange_has_contact = true;
      state_.exchange_attacker = uint8_t(atk);
      state_.exchange_counting = false;
      state_.exchange_early_followup = false;
      state_.exchange_running_adv = 0;
      state_.exchange_has_preview = false;

      ahud.hit_level = HitLevel::kHold;
      if (df.throw_state_class == 1u) {
        ahud.outcome = Outcome::kHiCounterHold;
      } else if (df.throw_state_class == 2u) {
        ahud.outcome = Outcome::kCounterHold;
      } else {
        ahud.outcome = Outcome::kHold;
      }
      dhud.outcome = Outcome::kNone;
      ahud.advantage_at_least = false;
      dhud.advantage_at_least = false;
      ahud.advantage_suffix = ClassifyDefenderSuffix(df);
      dhud.advantage_suffix = AdvStateSuffix::kNone;
      ahud.frames_since_update = 0u;
      dhud.frames_since_update = 0u;
      continue;
    }
  }

  // Exact 60 Hz live actionability differential (only for contact exchanges; whiffs stay `--`).
  if (state_.exchange_has_contact) {
    // Promote Tekken-style defender state suffix ('a' airborne > 'd' down > 'c' crouch) while
    // the defender is still reacting to this contact (e.g., launcher lifting off the ground a tick later).
    const uint8_t atk = state_.exchange_attacker;
    const uint8_t def = atk ^ 1u;
    if (!actionable[def]) {
      state_.snap.fighters[atk].advantage_suffix =
          PromoteSuffix(state_.snap.fighters[atk].advantage_suffix,
                        ClassifyDefenderSuffix(tick.fighters[def]));
    }

    if (actionable[0] != actionable[1]) {
      if (!state_.exchange_early_followup) {
        const uint8_t free_side = actionable[0] ? 0u : 1u;
        const uint8_t locked_side = free_side ^ 1u;
        if (!state_.exchange_counting) {
          state_.exchange_counting = true;
          state_.exchange_free_side = free_side;
          state_.exchange_running_adv = 1;
        } else if (free_side == state_.exchange_free_side) {
          ++state_.exchange_running_adv;
        }

        // Publish live climb immediately when there is no static preview (stuns, launches, throws, holds),
        // or once the observed count reaches/exceeds the static preview.
        if (!state_.exchange_has_preview ||
            state_.exchange_running_adv >= state_.exchange_preview_abs) {
          state_.snap.fighters[free_side].has_advantage = true;
          state_.snap.fighters[free_side].advantage_at_least = false;
          state_.snap.fighters[free_side].advantage = state_.exchange_running_adv;
          state_.snap.fighters[locked_side].has_advantage = true;
          state_.snap.fighters[locked_side].advantage_at_least = false;
          state_.snap.fighters[locked_side].advantage = -state_.exchange_running_adv;
          state_.snap.fighters[free_side].frames_since_update = 0u;
          state_.snap.fighters[locked_side].frames_since_update = 0u;
        }
      }
    } else if (actionable[0] && actionable[1]) {
      if (state_.exchange_counting && !state_.exchange_early_followup) {
        const uint8_t free_side = state_.exchange_free_side;
        const uint8_t locked_side = free_side ^ 1u;
        state_.snap.fighters[free_side].has_advantage = true;
        state_.snap.fighters[free_side].advantage_at_least = false;
        state_.snap.fighters[free_side].advantage = state_.exchange_running_adv;
        state_.snap.fighters[locked_side].has_advantage = true;
        state_.snap.fighters[locked_side].advantage_at_least = false;
        state_.snap.fighters[locked_side].advantage = -state_.exchange_running_adv;
        state_.snap.fighters[free_side].frames_since_update = 0u;
        state_.snap.fighters[locked_side].frames_since_update = 0u;
      } else if (!state_.exchange_counting && !state_.exchange_has_preview &&
                 !state_.exchange_early_followup) {
        // Both sides returned to neutral on the exact same tick (0 advantage).
        state_.snap.fighters[0].has_advantage = true;
        state_.snap.fighters[0].advantage_at_least = false;
        state_.snap.fighters[0].advantage = 0;
        state_.snap.fighters[1].has_advantage = true;
        state_.snap.fighters[1].advantage_at_least = false;
        state_.snap.fighters[1].advantage = 0;
      }
      state_.exchange_has_contact = false;
      state_.exchange_counting = false;
      state_.exchange_has_preview = false;
      state_.exchange_early_followup = false;
      state_.exchange_running_adv = 0;
    }
  }

  // 3D character frame advantage tint (Tekken 8 Simple Display style):
  // Blue = actionable first while opponent is still locked; Red = recovering / stunned / locked.
  for (uint32_t s = 0; s < 2u; ++s) {
    const uint32_t opp = s ^ 1u;
    FighterHud& hud = state_.snap.fighters[s];
    if (actionable[s] != actionable[opp]) {
      hud.char_tint = actionable[s] ? CharacterTint::kBlue : CharacterTint::kRed;
    } else if (!actionable[s]) {
      const FighterActionState as = hud.action_state;
      const bool recovering_or_hit =
          as == FighterActionState::kRecovery || as == FighterActionState::kBlockstun ||
          as == FighterActionState::kHitstun || as == FighterActionState::kCriticalStun ||
          as == FighterActionState::kLaunched || as == FighterActionState::kDown ||
          as == FighterActionState::kThrown || as == FighterActionState::kHeld;
      hud.char_tint = recovering_or_hit ? CharacterTint::kRed : CharacterTint::kNone;
    } else {
      hud.char_tint = CharacterTint::kNone;
    }
  }

  for (uint32_t s = 0; s < 2u; ++s) {
    const RawFighter& f = tick.fighters[s];
    state_.sides[s].prev_state = f.state;
    state_.sides[s].prev_move_id = f.move_id;
    state_.sides[s].prev_attack_phase = f.attack_phase;
    state_.sides[s].prev_actionable = actionable[s];
    const bool in_strike_rec =
        (f.state == kStateStrike || f.state == kStateAirAttack || f.state == kStateDownAttack) &&
        f.attack_phase == 2u;
    const bool in_whiff_rec = (f.state == kStateThrowAttempt || f.state == kStateHoldStance);
    state_.sides[s].prev_in_recovery = !actionable[s] && (in_strike_rec || in_whiff_rec);
  }
}

SimplePanelLayout ComputeSimplePanelLayout(float rect_x, float rect_y, float rect_w, float rect_h,
                                           float scale, bool in_sparring, bool online) {
  const float margin_x = rect_w * 0.025f;
  const float panel_w = std::min(258.0f * scale, rect_w * 0.36f);
  const float panel_h = std::round(32.0f * scale);
  const float bottom_frac = in_sparring ? 0.135f : (online ? 0.045f : 0.025f);
  const float bottom_y = rect_y + rect_h - rect_h * bottom_frac;
  const float y = bottom_y - panel_h;

  float p1_x = rect_x + margin_x;
  float p2_x = rect_x + rect_w - margin_x - panel_w;
  if (online && !in_sparring) {
    const float cx = rect_x + rect_w * 0.5f;
    const float center_gap = 28.0f * scale;
    p1_x = std::max(rect_x + margin_x, cx - center_gap * 0.5f - panel_w);
    p2_x = std::min(rect_x + rect_w - margin_x - panel_w, cx + center_gap * 0.5f);
  }
  return SimplePanelLayout{p1_x, p2_x, y, panel_w, panel_h};
}

}  // namespace doa4::frame_data
