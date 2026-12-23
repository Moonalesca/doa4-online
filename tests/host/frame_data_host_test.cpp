// Host tests for src/doa4_frame_data.cpp (pure guest reader, hybrid frame-advantage tracker,
// rollback checkpointing, and formatting helpers). Built and run by run_frame_data_test.bat.

#include "../../src/doa4_frame_data.h"

#include <bit>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <unordered_map>

using namespace doa4::frame_data;

namespace {

int g_checks = 0;
int g_failures = 0;
const char* g_group = "";

#define CHECK(cond)                                                               \
  do {                                                                            \
    ++g_checks;                                                                   \
    if (!(cond)) {                                                                \
      std::printf("FAIL [%s] %s:%d: %s\n", g_group, __FILE__, __LINE__, #cond);   \
      std::fflush(stdout);                                                        \
      ++g_failures;                                                               \
    }                                                                             \
  } while (0)

void Group(const char* name) { g_group = name; }

struct FakeGuest {
  std::unordered_map<uint32_t, uint8_t> mem;

  void Write8(uint32_t addr, uint8_t v) { mem[addr] = v; }
  void WriteBe16(uint32_t addr, uint16_t v) {
    mem[addr] = uint8_t((v >> 8) & 0xFFu);
    mem[addr + 1] = uint8_t(v & 0xFFu);
  }
  void WriteBe32(uint32_t addr, uint32_t v) {
    mem[addr] = uint8_t((v >> 24) & 0xFFu);
    mem[addr + 1] = uint8_t((v >> 16) & 0xFFu);
    mem[addr + 2] = uint8_t((v >> 8) & 0xFFu);
    mem[addr + 3] = uint8_t(v & 0xFFu);
  }
  void WriteBeFloat(uint32_t addr, float v) { WriteBe32(addr, std::bit_cast<uint32_t>(v)); }

  doa4::GuestBytes View() const {
    doa4::GuestBytes g;
    g.read = [this](uint32_t addr) -> uint8_t {
      auto it = mem.find(addr);
      return it == mem.end() ? 0u : it->second;
    };
    return g;
  }
};

RawTick MakeBaseFightTick() {
  RawTick t{};
  t.in_fight = true;
  t.paused = false;
  t.in_sparring = false;
  t.aspect = 16.0f / 9.0f;
  t.distance = 1.5f;
  for (int i = 0; i < 2; ++i) {
    t.fighters[i].active = true;
    t.fighters[i].state = kStateNeutral;
    t.fighters[i].can_act = true;
  }
  return t;
}

void TestModeParsingAndCycling() {
  Group("ModeParsingAndCycling");
  CHECK(ParseDisplayMode("off") == DisplayMode::kOff);
  CHECK(ParseDisplayMode("simple") == DisplayMode::kSimple);
  CHECK(ParseDisplayMode("detailed") == DisplayMode::kDetailed);
  CHECK(ParseDisplayMode("SIMPLE") == DisplayMode::kSimple);
  CHECK(ParseDisplayMode("Detailed") == DisplayMode::kDetailed);
  CHECK(ParseDisplayMode("garbage") == DisplayMode::kOff);
  CHECK(ParseDisplayMode("") == DisplayMode::kOff);

  CHECK(std::strcmp(DisplayModeName(DisplayMode::kOff), "off") == 0);
  CHECK(std::strcmp(DisplayModeName(DisplayMode::kSimple), "simple") == 0);
  CHECK(std::strcmp(DisplayModeName(DisplayMode::kDetailed), "detailed") == 0);

  CHECK(std::strcmp(DisplayModeLabel(DisplayMode::kOff), "Off") == 0);
  CHECK(std::strcmp(DisplayModeLabel(DisplayMode::kSimple), "Simple") == 0);
  CHECK(std::strcmp(DisplayModeLabel(DisplayMode::kDetailed), "Detailed") == 0);

  CHECK(NextDisplayMode(DisplayMode::kOff) == DisplayMode::kSimple);
  CHECK(NextDisplayMode(DisplayMode::kSimple) == DisplayMode::kDetailed);
  CHECK(NextDisplayMode(DisplayMode::kDetailed) == DisplayMode::kOff);
}

void TestClassifyAdvantageThresholds() {
  Group("ClassifyAdvantageThresholds");
  CHECK(ClassifyAdvantage(false, -15) == AdvTier::kNeutral);
  CHECK(ClassifyAdvantage(false, +10) == AdvTier::kNeutral);
  CHECK(ClassifyAdvantage(true, 0) == AdvTier::kNeutral);
  CHECK(ClassifyAdvantage(true, 1) == AdvTier::kPlus);
  CHECK(ClassifyAdvantage(true, 12) == AdvTier::kPlus);
  CHECK(ClassifyAdvantage(true, -1) == AdvTier::kMinusSafe);
  CHECK(ClassifyAdvantage(true, -4) == AdvTier::kMinusSafe);
  CHECK(ClassifyAdvantage(true, -5) == AdvTier::kMinusThrowPunish);
  CHECK(ClassifyAdvantage(true, -8) == AdvTier::kMinusThrowPunish);
  CHECK(ClassifyAdvantage(true, -9) == AdvTier::kMinusJabPunish);
  CHECK(ClassifyAdvantage(true, -25) == AdvTier::kMinusJabPunish);
}

void TestReadRawTickAndTableBounds() {
  Group("ReadRawTickAndTableBounds");
  FakeGuest g;
  g.Write8(kSceneStateAddr, kSceneFight);
  g.Write8(kFightStateAddr, kFightStateRound);
  g.Write8(kFightPhaseAddr, 2u);
  g.Write8(kPauseHoldAddr, 0u);
  g.Write8(kPauseMenuStateAddr, 0u);
  g.WriteBe32(kWidescreenFlagAddr, 1u);
  g.Write8(kGameModeAddr, 9u);  // Sparring

  // Set up slot 0 move pack in guest heap (0x40000000+).
  constexpr uint32_t kMovesPtr = 0x40100000u;
  constexpr uint32_t kAttackRowsPtr = 0x40100000u + 100u * 10u;  // 100 moves
  constexpr uint32_t kTimingRowsPtr = 0x40200000u;
  const uint32_t slot0 = kMovePackTableBase;
  g.WriteBe32(slot0 + kPackMovesOffset, kMovesPtr);
  g.WriteBe32(slot0 + kPackAttackRowsOffset, kAttackRowsPtr);
  g.WriteBe32(slot0 + kPackTimingRowsOffset, kTimingRowsPtr);

  // Move 10 -> attack row 3, timing 12 / 2 / 18, guard_adv_byte = +5, hit_adv_byte = -2, damage = 14.
  constexpr uint16_t kMoveId = 10u;
  constexpr uint8_t kAttackRow = 3u;
  g.Write8(kMovesPtr + kMoveId * 10u + 4u, kStateStrike);
  g.Write8(kMovesPtr + kMoveId * 10u + 5u, kAttackRow);
  g.WriteBe16(kTimingRowsPtr + kMoveId * 16u + 0u, 12u);
  g.WriteBe16(kTimingRowsPtr + kMoveId * 16u + 2u, 2u);
  g.WriteBe16(kTimingRowsPtr + kMoveId * 16u + 4u, 18u);
  g.Write8(kAttackRowsPtr + kAttackRow * 0x40u + kAttackRowDirLevelOffset, uint8_t((1u << 2) | 2u));  // Tracking Mid
  g.Write8(kAttackRowsPtr + kAttackRow * 0x40u + kAttackRowGuardAdvOffset, uint8_t(int8_t(5)));
  g.Write8(kAttackRowsPtr + kAttackRow * 0x40u + kAttackRowHitAdvOffset, uint8_t(int8_t(-2)));
  g.Write8(kAttackRowsPtr + kAttackRow * 0x40u + kAttackRowDamageOffset, 14u);

  // P1 fighter record (side 0)
  const uint32_t f0 = kFighterRecordBase;
  g.WriteBeFloat(f0 + kFighterPosXOffset, 1.0f);
  g.WriteBeFloat(f0 + kFighterPosZOffset, 2.0f);
  g.Write8(f0 + kFighterActiveOffset, 1u);
  g.Write8(f0 + kFighterModelSlotOffset, 0u);
  g.WriteBe16(f0 + kFighterMoveIdOffset, kMoveId);
  g.Write8(f0 + kFighterStateOffset, kStateStrike);
  g.Write8(f0 + kFighterAttackPhaseOffset, 1u);
  g.WriteBe16(f0 + kFighterAttackLevelOffset, 2u);  // Mid
  g.Write8(f0 + kFighterReactionSlotCodeOffset, 2u);
  g.Write8(f0 + kFighterTableSlotOffset, 0u);

  // P2 fighter record (side 1) at distance 5.0 (dx=3, dz=4)
  const uint32_t f1 = kFighterRecordBase + kFighterRecordStride;
  g.WriteBeFloat(f1 + kFighterPosXOffset, 4.0f);
  g.WriteBeFloat(f1 + kFighterPosZOffset, 6.0f);
  g.Write8(f1 + kFighterActiveOffset, 1u);
  g.Write8(f1 + kFighterModelSlotOffset, 1u);
  g.WriteBe16(f1 + kFighterMoveIdOffset, 0x4100u);  // Common move -> out of table
  g.Write8(f1 + kFighterStateOffset, kStateGuard);
  g.Write8(f1 + kFighterTableSlotOffset, 1u);  // Slot 1 has null pointers -> safe fallback

  // Side block 1 hit reaction info pointing at P1's slot 0 / move 10 / reaction row 3
  const uint32_t sb1 = kFighterSideBlockBase + kFighterSideBlockStride;
  g.Write8(sb1 + kSideHitCommittedOffset, 1u);
  g.WriteBe16(sb1 + kSideHitAttackerMoveIdOffset, kMoveId);
  g.Write8(sb1 + kSideHitReactionIdOffset, kAttackRow);
  g.Write8(sb1 + kSideHitAttackerSlotOffset, 0u);

  const RawTick tick = ReadRawTick(g.View());
  CHECK(tick.in_fight);
  CHECK(!tick.paused);
  CHECK(tick.in_sparring);
  CHECK(std::fabs(tick.aspect - 16.0f / 9.0f) < 0.001f);
  CHECK(std::fabs(tick.distance - 5.0f) < 0.001f);

  CHECK(tick.fighters[0].has_table_timing);
  CHECK(tick.fighters[0].table_startup == 12u);
  CHECK(tick.fighters[0].table_active == 2u);
  CHECK(tick.fighters[0].table_recovery == 18u);
  CHECK(tick.fighters[0].has_table_guard_adv);
  CHECK(tick.fighters[0].table_guard_adv == 5);
  CHECK(tick.fighters[0].has_table_hit_adv);
  CHECK(tick.fighters[0].table_hit_adv == -2);
  CHECK(tick.fighters[0].table_base_damage == 14u);
  CHECK(tick.fighters[0].table_is_tracking);
  CHECK(tick.fighters[0].attack_level == 2u);

  // Defender's attacker-hit-row lookup (slot 0, row 3)
  CHECK(tick.fighters[1].has_received_guard_adv);
  CHECK(tick.fighters[1].received_guard_adv == 5);
  CHECK(tick.fighters[1].has_received_hit_adv);
  CHECK(tick.fighters[1].received_hit_adv == -2);

  // P2's own move (0x4100, null slot 1) safely reports no table timing
  CHECK(!tick.fighters[1].has_table_timing);
  CHECK(tick.fighters[1].table_startup == 0u);

  // Low-memory invalid pointer (< 0x10000000) must also be rejected safely
  g.WriteBe32(slot0 + kPackMovesOffset, 0x00001000u);
  g.WriteBe32(slot0 + kPackAttackRowsOffset, 0x00002000u);
  g.WriteBe32(slot0 + kPackTimingRowsOffset, 0x00003000u);
  const RawTick bad_ptr_tick = ReadRawTick(g.View());
  CHECK(!bad_ptr_tick.fighters[0].has_table_timing);
  CHECK(!bad_ptr_tick.fighters[1].has_received_guard_adv);

  // Off-by-one boundary check (Finding #4): move_id == move_count (100) is past the 0..99 entries!
  g.WriteBe32(slot0 + kPackMovesOffset, kMovesPtr);
  g.WriteBe32(slot0 + kPackAttackRowsOffset, kAttackRowsPtr);
  g.WriteBe32(slot0 + kPackTimingRowsOffset, kTimingRowsPtr);
  g.WriteBe16(f0 + kFighterMoveIdOffset, 100u);  // move_count == 100 -> out of range!
  const RawTick oob_move_tick = ReadRawTick(g.View());
  CHECK(!oob_move_tick.fighters[0].has_table_timing);
  CHECK(!oob_move_tick.fighters[0].has_table_guard_adv);

  // Never show in character select (scene_state == 3) or menus even if fight_phase/fight_state are stale.
  g.Write8(kSceneStateAddr, 3u);
  CHECK(!ReadRawTick(g.View()).in_fight);
  g.Write8(kSceneStateAddr, 2u);
  CHECK(!ReadRawTick(g.View()).in_fight);
  // Never show on victory/match result screens (fight_state != 2).
  g.Write8(kSceneStateAddr, kSceneFight);
  g.Write8(kFightStateAddr, 5u);
  CHECK(!ReadRawTick(g.View()).in_fight);
}

void TestWhiffShowsStartupAndDashAdvantage() {
  Group("WhiffShowsStartupAndDashAdvantage");
  Tracker tr;
  // 12 startup, 2 active, 18 recovery; P2 stays idle neutral the whole time.
  for (int f = 0; f < 32; ++f) {
    RawTick t = MakeBaseFightTick();
    auto& p1 = t.fighters[0];
    p1.move_id = 10;
    p1.state = kStateStrike;
    p1.can_act = false;
    p1.move_started = (f == 0);
    p1.move_ticks = uint16_t(f + 1);
    p1.attack_level = 0;  // High
    p1.has_table_timing = true;
    p1.table_startup = 12;
    p1.table_active = 2;
    p1.table_recovery = 18;
    p1.attack_phase = (f < 11) ? 0u : (f < 13 ? 1u : 2u);
    tr.Step(t);
  }
  // Return to neutral
  tr.Step(MakeBaseFightTick());

  const HudSnapshot& s = tr.Snapshot();
  CHECK(s.active);
  CHECK(s.fighters[0].startup == 12u);
  CHECK(s.fighters[0].active_frames == 2u);
  CHECK(s.fighters[0].recovery == 18u);
  CHECK(s.fighters[0].hit_level == HitLevel::kHigh);
  CHECK(s.fighters[0].outcome == Outcome::kWhiff);
  CHECK(!s.fighters[0].has_advantage);
  CHECK(!s.fighters[1].has_advantage);

  // After a completed contact exchange returns to neutral, a fresh whiff must clear stale advantage.
  RawTick hit = MakeBaseFightTick();
  hit.fighters[0].move_id = 11;
  hit.fighters[0].state = kStateStrike;
  hit.fighters[0].can_act = false;
  hit.fighters[0].move_started = true;
  hit.fighters[0].attack_phase = 1;
  hit.fighters[1].state = kStateGuard;
  hit.fighters[1].can_act = false;
  hit.fighters[1].hit_committed = true;
  hit.fighters[1].has_received_guard_adv = true;
  hit.fighters[1].received_guard_adv = 4;  // -4 on block
  tr.Step(hit);
  CHECK(tr.Snapshot().fighters[0].has_advantage);
  CHECK(tr.Snapshot().fighters[0].advantage == -4);
  tr.Step(MakeBaseFightTick());  // Both return to neutral; exchange finishes
  RawTick fresh_whiff = MakeBaseFightTick();
  fresh_whiff.fighters[0].move_id = 12;
  fresh_whiff.fighters[0].state = kStateStrike;
  fresh_whiff.fighters[0].can_act = false;
  fresh_whiff.fighters[0].move_started = true;
  fresh_whiff.fighters[0].attack_phase = 0;
  tr.Step(fresh_whiff);
  CHECK(tr.Snapshot().fighters[0].outcome == Outcome::kWhiff);
  CHECK(!tr.Snapshot().fighters[0].has_advantage);
}

void TestObservedStartupFallback() {
  Group("ObservedStartupFallback");
  Tracker tr;
  // Common move with no table timing: 9 frames in attack_phase==0, then frame 10 enters attack_phase==1.
  for (int f = 0; f < 12; ++f) {
    RawTick t = MakeBaseFightTick();
    auto& p1 = t.fighters[0];
    p1.move_id = 0x4120;
    p1.state = kStateStrike;
    p1.can_act = false;
    p1.move_started = (f == 0);
    p1.move_ticks = uint16_t(f + 1);
    p1.has_table_timing = false;
    p1.attack_phase = (f < 9) ? 0u : (f < 11 ? 1u : 2u);
    tr.Step(t);
  }
  CHECK(tr.Snapshot().fighters[0].startup == 10u);
}

void TestBlockInstantPreviewAndObservedConfirmation() {
  Group("BlockInstantPreviewAndObservedConfirmation");
  Tracker tr;
  // Move: 10 startup, 2 active, 15 recovery, guard_adv_byte = +5 (meaning -5 on active frame 1).
  // Contact on active frame 1 (f=9, k=0). P2 stays in guard (state 7) until f=20, P1 recovers at f=25 -> P1 is -5.
  for (int f = 0; f < 26; ++f) {
    RawTick t = MakeBaseFightTick();
    auto& p1 = t.fighters[0];
    auto& p2 = t.fighters[1];
    if (f < 25) {
      p1.move_id = 12;
      p1.state = kStateStrike;
      p1.can_act = false;
      p1.move_started = (f == 0);
      p1.move_ticks = uint16_t(f + 1);
      p1.attack_level = 2;  // Mid
      p1.has_table_timing = true;
      p1.table_startup = 10;
      p1.table_active = 2;
      p1.table_recovery = 15;
      p1.attack_phase = (f < 9) ? 0u : (f < 11 ? 1u : 2u);
      p1.attack_landed = (f >= 9);
    }
    if (f >= 9 && f < 20) {
      p2.state = kStateGuard;
      p2.can_act = false;
      p2.hit_committed = (f == 9);
      p2.move_started = (f == 9);
      p2.has_received_guard_adv = true;
      p2.received_guard_adv = 5;
    }
    tr.Step(t);
    if (f == 9) {
      // Instant block preview on the very frame of contact!
      CHECK(tr.Snapshot().fighters[0].outcome == Outcome::kBlock);
      CHECK(tr.Snapshot().fighters[1].outcome == Outcome::kGuard);
      CHECK(tr.Snapshot().fighters[0].has_advantage);
      CHECK(tr.Snapshot().fighters[0].advantage == -5);
      CHECK(tr.Snapshot().fighters[1].has_advantage);
      CHECK(tr.Snapshot().fighters[1].advantage == +5);
    }
  }
  // After both return to neutral at f=25, observed count confirms -5 / +5.
  CHECK(tr.Snapshot().fighters[0].has_advantage);
  CHECK(tr.Snapshot().fighters[0].advantage == -5);
  CHECK(tr.Snapshot().fighters[1].advantage == +5);

  // Now test late active-frame contact (active frame 2, k=1): guard_adv_byte=+5 -> -4 / +4!
  tr.Reset();
  for (int f = 0; f < 12; ++f) {
    RawTick t = MakeBaseFightTick();
    auto& p1 = t.fighters[0];
    auto& p2 = t.fighters[1];
    p1.move_id = 12;
    p1.state = kStateStrike;
    p1.can_act = false;
    p1.move_started = (f == 0);
    p1.move_ticks = uint16_t(f + 1);
    p1.has_table_timing = true;
    p1.table_startup = 10;
    p1.table_active = 2;
    p1.table_recovery = 15;
    p1.attack_phase = (f < 9) ? 0u : (f < 11 ? 1u : 2u);
    if (f == 10) {
      p1.attack_landed = true;
      p2.state = kStateGuard;
      p2.can_act = false;
      p2.hit_committed = true;
      p2.move_started = true;
      p2.has_received_guard_adv = true;
      p2.received_guard_adv = 5;
    }
    tr.Step(t);
    if (f == 10) {
      CHECK(tr.Snapshot().fighters[0].has_advantage);
      CHECK(tr.Snapshot().fighters[0].advantage == -4);
      CHECK(tr.Snapshot().fighters[1].advantage == +4);
    }
  }
}

void TestHitAndCounterHitPreview() {
  Group("HitAndCounterHitPreview");
  // Normal hit: hit_adv_byte = -2 -> +2.
  {
    Tracker tr;
    RawTick t = MakeBaseFightTick();
    t.fighters[0].move_id = 20;
    t.fighters[0].state = kStateStrike;
    t.fighters[0].can_act = false;
    t.fighters[0].move_started = true;
    t.fighters[0].attack_phase = 1;
    t.fighters[0].has_table_timing = true;
    t.fighters[0].table_startup = 11;
    t.fighters[0].table_active = 2;
    t.fighters[0].table_recovery = 16;

    t.fighters[1].move_id = 0x4100;  // < 0x41A8 (scaled normal hitstun)
    t.fighters[1].state = kStateKnockdownOrHit;
    t.fighters[1].can_act = false;
    t.fighters[1].got_hit = true;
    t.fighters[1].hit_committed = true;
    t.fighters[1].hit_state_class = 0;  // Normal
    t.fighters[1].has_received_hit_adv = true;
    t.fighters[1].received_hit_adv = -2;
    t.fighters[0].last_hit_damage = 18;
    tr.Step(t);

    CHECK(tr.Snapshot().fighters[0].outcome == Outcome::kHit);
    CHECK(tr.Snapshot().fighters[0].has_advantage);
    CHECK(tr.Snapshot().fighters[0].advantage == +2);
    CHECK(tr.Snapshot().fighters[1].advantage == -2);
    CHECK(tr.Snapshot().fighters[0].last_damage == 18u);
  }
  // Counter Hit (hit_state_class == 2 -> +3 CH bonus) + trade (hit_from_backup == 1 -> -1): -(-2) + 3 - 1 = +4.
  {
    Tracker tr;
    RawTick t = MakeBaseFightTick();
    t.fighters[0].move_id = 20;
    t.fighters[0].state = kStateStrike;
    t.fighters[0].can_act = false;
    t.fighters[0].move_started = true;
    t.fighters[0].attack_phase = 1;
    t.fighters[0].has_table_timing = true;
    t.fighters[0].table_startup = 11;
    t.fighters[0].table_active = 2;
    t.fighters[0].table_recovery = 16;

    t.fighters[1].move_id = 0x4100;
    t.fighters[1].state = kStateKnockdownOrHit;
    t.fighters[1].can_act = false;
    t.fighters[1].got_hit = true;
    t.fighters[1].hit_committed = true;
    t.fighters[1].hit_state_class = 2;  // Counter Hit
    t.fighters[1].hit_from_backup = true;
    t.fighters[1].has_received_hit_adv = true;
    t.fighters[1].received_hit_adv = -2;
    tr.Step(t);

    CHECK(tr.Snapshot().fighters[0].outcome == Outcome::kCounterHit);
    CHECK(tr.Snapshot().fighters[0].has_advantage);
    CHECK(tr.Snapshot().fighters[0].advantage == +4);
  }
  // Finding #5: hit_state_class == 3 (crouching/guarding victim) with stun_state == 0 and state == 9
  // must report kHit (NOT kStun), while still keeping the +3 bonus from 825127C0.c.
  {
    Tracker tr;
    RawTick t = MakeBaseFightTick();
    t.fighters[0].move_id = 20;
    t.fighters[0].state = kStateStrike;
    t.fighters[0].can_act = false;
    t.fighters[0].move_started = true;
    t.fighters[0].attack_phase = 1;
    t.fighters[1].move_id = 0x4100;
    t.fighters[1].state = kStateKnockdownOrHit;
    t.fighters[1].can_act = false;
    t.fighters[1].got_hit = true;
    t.fighters[1].hit_committed = true;
    t.fighters[1].hit_state_class = 3;  // Crouching/guarding victim, NOT stun
    t.fighters[1].stun_state = 0;
    t.fighters[1].has_received_hit_adv = true;
    t.fighters[1].received_hit_adv = -2;
    tr.Step(t);

    CHECK(tr.Snapshot().fighters[0].outcome == Outcome::kHit);
    CHECK(tr.Snapshot().fighters[0].advantage == +5);
  }
}

void TestCriticalStunLiveCountAndEarlyFollowup() {
  Group("CriticalStunLiveCountAndEarlyFollowup");
  Tracker tr;
  // P1 lands a critical stun at f=0; P1 recovers at f=5; P2 stays stunned through f=20 -> +15!
  for (int f = 0; f < 21; ++f) {
    RawTick t = MakeBaseFightTick();
    if (f < 5) {
      t.fighters[0].move_id = 30;
      t.fighters[0].state = kStateStrike;
      t.fighters[0].can_act = false;
      t.fighters[0].move_started = (f == 0);
      t.fighters[0].attack_phase = (f == 0) ? 1u : 2u;
      t.fighters[0].has_table_timing = true;
      t.fighters[0].table_startup = 14;
      t.fighters[0].table_active = 2;
      t.fighters[0].table_recovery = 20;
    }
    if (f < 20) {
      t.fighters[1].state = kStateHitstun;
      t.fighters[1].stun_state = 1;
      t.fighters[1].can_act = false;
      t.fighters[1].got_hit = (f == 0);
      t.fighters[1].hit_committed = (f == 0);
    }
    tr.Step(t);
    if (f == 10) {
      // 6 ticks after P1 recovered (f=5..10): live advantage climbs to +6!
      CHECK(tr.Snapshot().fighters[0].outcome == Outcome::kStun);
      CHECK(tr.Snapshot().fighters[0].has_advantage);
      CHECK(tr.Snapshot().fighters[0].advantage == +6);
    }
  }
  CHECK(tr.Snapshot().fighters[0].advantage == +15);
  CHECK(tr.Snapshot().fighters[1].advantage == -15);

  // Early follow-up protection: P1 lands a +10 preview hit, becomes actionable, waits 2 ticks,
  // then immediately starts a new move while P2 is still stunned. Prior +10 must NOT be overwritten with +2!
  tr.Reset();
  for (int f = 0; f < 9; ++f) {
    RawTick t = MakeBaseFightTick();
    if (f < 4) {
      t.fighters[0].move_id = 31;
      t.fighters[0].state = kStateStrike;
      t.fighters[0].can_act = false;
      t.fighters[0].move_started = (f == 0);
      t.fighters[0].attack_phase = (f == 0) ? 1u : 2u;
      t.fighters[0].has_table_timing = true;
      t.fighters[0].table_startup = 13;
      t.fighters[0].table_active = 2;
      t.fighters[0].table_recovery = 16;
    } else if (f >= 6) {
      // P1 starts follow-up move 32 after only 2 neutral frames (f=4,5) while P2 is still stunned!
      t.fighters[0].move_id = 32;
      t.fighters[0].state = kStateStrike;
      t.fighters[0].can_act = false;
      t.fighters[0].move_started = (f == 6);
      t.fighters[0].attack_phase = 0;
      t.fighters[0].has_table_timing = true;
      t.fighters[0].table_startup = 15;
      t.fighters[0].table_active = 2;
      t.fighters[0].table_recovery = 20;
    }
    t.fighters[1].move_id = 0x4100;
    t.fighters[1].state = kStateKnockdownOrHit;
    t.fighters[1].can_act = false;
    t.fighters[1].got_hit = (f == 0);
    t.fighters[1].hit_committed = (f == 0);
    t.fighters[1].has_received_hit_adv = true;
    t.fighters[1].received_hit_adv = -10;  // +10 on hit
    tr.Step(t);
  }
  CHECK(tr.Snapshot().fighters[0].startup == 15u);
  CHECK(tr.Snapshot().fighters[0].has_advantage);
  CHECK(tr.Snapshot().fighters[0].advantage == +10);
  CHECK(!tr.Snapshot().fighters[0].advantage_at_least);

  // Finding #7: No-preview critical stun canceled after 2 ticks of live counting must mark
  // advantage_at_least == true (rendered "+2+" instead of a misleading bare "+2").
  tr.Reset();
  for (int f = 0; f < 9; ++f) {
    RawTick t = MakeBaseFightTick();
    if (f < 4) {
      t.fighters[0].move_id = 33;
      t.fighters[0].state = kStateStrike;
      t.fighters[0].can_act = false;
      t.fighters[0].move_started = (f == 0);
      t.fighters[0].attack_phase = (f == 0) ? 1u : 2u;
    } else if (f >= 6) {
      t.fighters[0].move_id = 34;
      t.fighters[0].state = kStateStrike;
      t.fighters[0].can_act = false;
      t.fighters[0].move_started = (f == 6);
      t.fighters[0].attack_phase = 0;
    }
    t.fighters[1].state = kStateHitstun;
    t.fighters[1].stun_state = 1;
    t.fighters[1].can_act = false;
    t.fighters[1].got_hit = (f == 0);
    t.fighters[1].hit_committed = (f == 0);
    tr.Step(t);
  }
  CHECK(tr.Snapshot().fighters[0].has_advantage);
  CHECK(tr.Snapshot().fighters[0].advantage == +2);
  CHECK(tr.Snapshot().fighters[0].advantage_at_least);
  CHECK(tr.Snapshot().fighters[1].advantage == -2);
  CHECK(tr.Snapshot().fighters[1].advantage_at_least);

  // Tekken-style state suffixes: 'a' (airborne/launch), 'd' (down/knockdown), 'c' (forced crouch).
  CHECK(std::strcmp(AdvantageSuffixText(AdvStateSuffix::kNone), "") == 0);
  CHECK(std::strcmp(AdvantageSuffixText(AdvStateSuffix::kAirborne), "a") == 0);
  CHECK(std::strcmp(AdvantageSuffixText(AdvStateSuffix::kDown), "d") == 0);
  CHECK(std::strcmp(AdvantageSuffixText(AdvStateSuffix::kCrouch), "c") == 0);

  // Launcher lifts P2 airborne on tick 1 and lands on ground on tick 5 -> stays 'a' (never downgrades to 'd').
  tr.Reset();
  for (int f = 0; f < 10; ++f) {
    RawTick t = MakeBaseFightTick();
    if (f < 3) {
      t.fighters[0].move_id = 70;
      t.fighters[0].state = kStateStrike;
      t.fighters[0].can_act = false;
      t.fighters[0].move_started = (f == 0);
      t.fighters[0].attack_phase = (f == 0) ? 1u : 2u;
    }
    if (f < 9) {
      t.fighters[1].state = (f < 5) ? kStateKnockdownOrHit : kStateDownOrWakeup;
      t.fighters[1].can_act = false;
      t.fighters[1].got_hit = (f == 0);
      t.fighters[1].hit_committed = (f == 0);
      t.fighters[1].airborne = (f >= 1 && f < 5);
      t.fighters[1].lying_down = (f >= 5);
    }
    tr.Step(t);
  }
  CHECK(tr.Snapshot().fighters[0].advantage == +6);
  CHECK(tr.Snapshot().fighters[0].advantage_suffix == AdvStateSuffix::kAirborne);
  CHECK(tr.Snapshot().fighters[1].advantage_suffix == AdvStateSuffix::kNone);

  // Pure knockdown (never airborne) -> 'd'.
  tr.Reset();
  for (int f = 0; f < 8; ++f) {
    RawTick t = MakeBaseFightTick();
    if (f < 2) {
      t.fighters[0].move_id = 71;
      t.fighters[0].state = kStateStrike;
      t.fighters[0].can_act = false;
      t.fighters[0].move_started = (f == 0);
      t.fighters[0].attack_phase = (f == 0) ? 1u : 2u;
    }
    if (f < 7) {
      t.fighters[1].state = (f < 2) ? kStateKnockdownOrHit : kStateDownOrWakeup;
      t.fighters[1].lying_down = (f >= 1);
      t.fighters[1].can_act = false;
      t.fighters[1].got_hit = (f == 0);
      t.fighters[1].hit_committed = (f == 0);
    }
    tr.Step(t);
  }
  CHECK(tr.Snapshot().fighters[0].advantage == +5);
  CHECK(tr.Snapshot().fighters[0].advantage_suffix == AdvStateSuffix::kDown);

  // Forced crouch on hit/block -> 'c'.
  tr.Reset();
  RawTick fc = MakeBaseFightTick();
  fc.fighters[0].move_id = 72;
  fc.fighters[0].state = kStateStrike;
  fc.fighters[0].can_act = false;
  fc.fighters[0].move_started = true;
  fc.fighters[0].attack_phase = 1;
  fc.fighters[1].state = kStateGuard;
  fc.fighters[1].crouching = true;
  fc.fighters[1].can_act = false;
  fc.fighters[1].hit_committed = true;
  fc.fighters[1].has_received_guard_adv = true;
  fc.fighters[1].received_guard_adv = -2;  // +2c
  tr.Step(fc);
  CHECK(tr.Snapshot().fighters[0].advantage == +2);
  CHECK(tr.Snapshot().fighters[0].advantage_suffix == AdvStateSuffix::kCrouch);

  // PUNISH callout + Move properties (TRK, GB, TC, TJ) + Total duration + Meaty + 3D Character Tint!
  tr.Reset();
  // Tick 0: P2 is in unactionable recovery (attack_phase == 2) of a whiffed strike.
  {
    RawTick t = MakeBaseFightTick();
    t.fighters[1].move_id = 80;
    t.fighters[1].state = kStateStrike;
    t.fighters[1].can_act = false;
    t.fighters[1].attack_phase = 2;
    tr.Step(t);
    // P1 is actionable while P2 is recovering -> P1 glows Blue, P2 glows Red!
    CHECK(tr.Snapshot().fighters[0].char_tint == CharacterTint::kBlue);
    CHECK(tr.Snapshot().fighters[1].char_tint == CharacterTint::kRed);
  }
  // Tick 1: P1 starts a tracking, guard-break, crouching (high-crush) strike (12/3/15 -> 30T).
  // Tick 2: P1 enters active frame 1. Tick 3: connects on active frame 2 (meaty +1) punishing P2's recovery!
  for (int f = 0; f < 3; ++f) {
    RawTick t = MakeBaseFightTick();
    t.fighters[0].move_id = 81;
    t.fighters[0].state = kStateStrike;
    t.fighters[0].can_act = false;
    t.fighters[0].move_started = (f == 0);
    t.fighters[0].attack_phase = (f == 0) ? 0u : 1u;
    t.fighters[0].crouching = true;  // High Crush (TC)
    t.fighters[0].attack_direction = 1;  // Tracking (TRK)
    t.fighters[0].has_table_timing = true;
    t.fighters[0].table_startup = 12;
    t.fighters[0].table_active = 3;
    t.fighters[0].table_recovery = 15;
    t.fighters[0].has_table_guard_adv = true;
    t.fighters[0].table_guard_adv = -3;  // +3 on block -> Guard Break (GB)

    if (f < 2) {
      t.fighters[1].move_id = 80;
      t.fighters[1].state = kStateStrike;
      t.fighters[1].can_act = false;
      t.fighters[1].attack_phase = 2;
    } else {
      t.fighters[1].move_id = 0x4100;
      t.fighters[1].state = kStateKnockdownOrHit;
      t.fighters[1].can_act = false;
      t.fighters[1].got_hit = true;
      t.fighters[1].hit_committed = true;
      t.fighters[1].has_received_hit_adv = true;
      t.fighters[1].received_hit_adv = -4;  // +4 base + 1 meaty = +5
    }
    tr.Step(t);
  }
  CHECK(tr.Snapshot().fighters[0].outcome == Outcome::kPunish);
  CHECK(std::strcmp(OutcomeText(Outcome::kPunish, false), "PUNISH") == 0);
  CHECK(tr.Snapshot().fighters[0].total_frames == 30u);
  CHECK(tr.Snapshot().fighters[0].hit_active_frame == 2u);
  CHECK(tr.Snapshot().fighters[0].advantage == +5);
  CHECK((tr.Snapshot().fighters[0].move_props & kMovePropTracking) != 0u);
  CHECK((tr.Snapshot().fighters[0].move_props & kMovePropGuardBreak) != 0u);
  CHECK((tr.Snapshot().fighters[0].move_props & kMovePropHighCrush) != 0u);
  CHECK((tr.Snapshot().fighters[0].move_props & kMovePropLowCrush) == 0u);

  // Neutral resets both character tints to kNone.
  tr.Step(MakeBaseFightTick());
  CHECK(tr.Snapshot().fighters[0].char_tint == CharacterTint::kNone);
  CHECK(tr.Snapshot().fighters[1].char_tint == CharacterTint::kNone);
}

void TestThrowAndHoldTracking() {
  Group("ThrowAndHoldTracking");
  Tracker tr;
  // Throw connect: P1 state 4 (Thrower), P2 state 0xA (Thrown), P1 recovers 8f before P2.
  for (int f = 0; f < 14; ++f) {
    RawTick t = MakeBaseFightTick();
    if (f < 5) {
      t.fighters[0].move_id = 40;
      t.fighters[0].state = kStateThrower;
      t.fighters[0].can_act = false;
      t.fighters[0].move_started = (f == 0);
      t.fighters[0].has_table_timing = true;
      t.fighters[0].table_startup = 7;
    }
    if (f < 13) {
      t.fighters[1].state = kStateThrown;
      t.fighters[1].can_act = false;
      t.fighters[1].throw_state_class = 1;  // Hi-Counter Throw
    }
    tr.Step(t);
  }
  // Finding #6: throw_state_class == 1 -> kHiCounterThrow; == 2 -> kCounterThrow (same for holds).
  CHECK(tr.Snapshot().fighters[0].outcome == Outcome::kHiCounterThrow);
  CHECK(tr.Snapshot().fighters[0].hit_level == HitLevel::kThrow);
  CHECK(tr.Snapshot().fighters[0].has_advantage);
  CHECK(tr.Snapshot().fighters[0].advantage == +8);

  // Hold connect: P2 state 6 (Holder), P1 state 0xB (Held), throw_state_class == 2 -> kCounterHold.
  tr.Reset();
  for (int f = 0; f < 10; ++f) {
    RawTick t = MakeBaseFightTick();
    if (f < 4) {
      t.fighters[1].move_id = 50;
      t.fighters[1].state = kStateHolder;
      t.fighters[1].can_act = false;
      t.fighters[1].move_started = (f == 0);
    }
    if (f < 9) {
      t.fighters[0].state = kStateHeld;
      t.fighters[0].can_act = false;
      t.fighters[0].throw_state_class = 2;  // Counter Hold
    }
    tr.Step(t);
  }
  CHECK(tr.Snapshot().fighters[1].outcome == Outcome::kCounterHold);
  CHECK(tr.Snapshot().fighters[1].has_advantage);
  CHECK(tr.Snapshot().fighters[1].advantage == +5);

  // Finding #8: kStateSpecialMove (0x0D) with can_act == false is NOT actionable!
  tr.Reset();
  for (int f = 0; f < 6; ++f) {
    RawTick t = MakeBaseFightTick();
    // P1 is in state 0x0D (uncancelable dash/special) with can_act == false while P2 is in guard.
    t.fighters[0].move_id = 60;
    t.fighters[0].state = (f == 0) ? kStateStrike : kStateSpecialMove;
    t.fighters[0].can_act = false;
    t.fighters[0].move_started = (f == 0);
    t.fighters[0].attack_phase = (f == 0) ? 1u : 2u;
    t.fighters[1].state = kStateGuard;
    t.fighters[1].can_act = false;
    t.fighters[1].hit_committed = (f == 0);
    tr.Step(t);
  }
  // Neither side became actionable during f=0..5 -> advantage must NOT have counted up to +5!
  CHECK(!tr.Snapshot().fighters[0].has_advantage);
}

void TestPauseFreezeAndRoundReset() {
  Group("PauseFreezeAndRoundReset");
  Tracker tr;
  // Land a block (-5)
  RawTick block = MakeBaseFightTick();
  block.fighters[0].move_id = 12;
  block.fighters[0].state = kStateStrike;
  block.fighters[0].can_act = false;
  block.fighters[0].move_started = true;
  block.fighters[0].attack_phase = 1;
  block.fighters[0].has_table_timing = true;
  block.fighters[0].table_startup = 10;
  block.fighters[1].state = kStateGuard;
  block.fighters[1].can_act = false;
  block.fighters[1].hit_committed = true;
  block.fighters[1].has_received_guard_adv = true;
  block.fighters[1].received_guard_adv = 5;
  tr.Step(block);
  CHECK(tr.Snapshot().active);
  CHECK(tr.Snapshot().fighters[0].advantage == -5);

  // Pause hides HUD without losing tracked data
  RawTick paused = block;
  paused.paused = true;
  tr.Step(paused);
  CHECK(!tr.Snapshot().active);
  CHECK(tr.Snapshot().fighters[0].advantage == -5);

  // Unpause restores HUD with same data
  tr.Step(MakeBaseFightTick());
  CHECK(tr.Snapshot().active);
  CHECK(tr.Snapshot().fighters[0].advantage == -5);

  // Leave fight (round reset / menus) clears everything cleanly
  RawTick out{};
  out.in_fight = false;
  tr.Step(out);
  CHECK(!tr.Snapshot().active);

  tr.Step(MakeBaseFightTick());
  CHECK(tr.Snapshot().active);
  CHECK(!tr.Snapshot().fighters[0].has_advantage);
  CHECK(tr.Snapshot().fighters[0].outcome == Outcome::kNone);
  CHECK(tr.Snapshot().fighters[0].startup == 0u);
}

void TestRollbackRewindAndResim() {
  Group("RollbackRewindAndResim");
  Tracker tr;
  // Frames 100..101: startup of P1 strike
  for (int64_t fk = 100; fk <= 101; ++fk) {
    RawTick t = MakeBaseFightTick();
    t.fighters[0].move_id = 12;
    t.fighters[0].state = kStateStrike;
    t.fighters[0].can_act = false;
    t.fighters[0].move_started = (fk == 100);
    t.fighters[0].attack_phase = 0;
    t.fighters[0].has_table_timing = true;
    t.fighters[0].table_startup = 10;
    tr.Step(t, fk);
  }
  // Predicted frames 102..104: P2 gets HIT (+6)
  for (int64_t fk = 102; fk <= 104; ++fk) {
    RawTick t = MakeBaseFightTick();
    t.fighters[0].move_id = 12;
    t.fighters[0].state = kStateStrike;
    t.fighters[0].can_act = false;
    t.fighters[0].attack_phase = (fk == 102) ? 1u : 2u;
    t.fighters[0].has_table_timing = true;
    t.fighters[0].table_startup = 10;
    t.fighters[1].move_id = 0x4100;
    t.fighters[1].state = kStateKnockdownOrHit;
    t.fighters[1].can_act = false;
    t.fighters[1].got_hit = (fk == 102);
    t.fighters[1].hit_committed = (fk == 102);
    t.fighters[1].has_received_hit_adv = true;
    t.fighters[1].received_hit_adv = -6;
    tr.Step(t, fk);
  }
  CHECK(tr.Snapshot().fighters[0].outcome == Outcome::kHit);
  CHECK(tr.Snapshot().fighters[0].advantage == +6);

  // Rollback! Re-step frames 102..104 where P2 actually BLOCKED (-5).
  for (int64_t fk = 102; fk <= 104; ++fk) {
    RawTick t = MakeBaseFightTick();
    t.fighters[0].move_id = 12;
    t.fighters[0].state = kStateStrike;
    t.fighters[0].can_act = false;
    t.fighters[0].attack_phase = (fk == 102) ? 1u : 2u;
    t.fighters[0].has_table_timing = true;
    t.fighters[0].table_startup = 10;
    t.fighters[1].state = kStateGuard;
    t.fighters[1].can_act = false;
    t.fighters[1].hit_committed = (fk == 102);
    t.fighters[1].move_started = (fk == 102);
    t.fighters[1].has_received_guard_adv = true;
    t.fighters[1].received_guard_adv = 5;
    tr.Step(t, fk);
  }
  CHECK(tr.Snapshot().fighters[0].outcome == Outcome::kBlock);
  CHECK(tr.Snapshot().fighters[1].outcome == Outcome::kGuard);
  CHECK(tr.Snapshot().fighters[0].has_advantage);
  CHECK(tr.Snapshot().fighters[0].advantage == -5);
  CHECK(tr.Snapshot().fighters[1].advantage == +5);
}

void TestSimplePanelLayoutOnlineCenteredVsOfflineCorners() {
  // 1280x720 (scale 1.0): offline stays in bottom corners (x=32 and x=990).
  const SimplePanelLayout offline = ComputeSimplePanelLayout(0.0f, 0.0f, 1280.0f, 720.0f, 1.0f, false, false);
  CHECK(std::fabs(offline.panel_w - 258.0f) < 0.01f);
  CHECK(std::fabs(offline.panel_h - 32.0f) < 0.01f);
  CHECK(std::fabs(offline.p1_x - 32.0f) < 0.01f);
  CHECK(std::fabs(offline.p2_x - 990.0f) < 0.01f);

  // Online Simple mode moves both panels symmetrically inward toward screen center (640 +/- 14).
  const SimplePanelLayout online = ComputeSimplePanelLayout(0.0f, 0.0f, 1280.0f, 720.0f, 1.0f, false, true);
  CHECK(online.p1_x > offline.p1_x + 300.0f);
  CHECK(online.p2_x < offline.p2_x - 300.0f);
  CHECK(std::fabs((online.p1_x + online.panel_w) - 626.0f) < 0.01f);
  CHECK(std::fabs(online.p2_x - 654.0f) < 0.01f);
  CHECK(online.y < offline.y);  // lifted slightly from extreme bottom edge

  // Sparring stays in corners lifted above the native command bar even if online flag were set.
  const SimplePanelLayout sparring = ComputeSimplePanelLayout(0.0f, 0.0f, 1280.0f, 720.0f, 1.0f, true, true);
  CHECK(std::fabs(sparring.p1_x - 32.0f) < 0.01f);
  CHECK(std::fabs(sparring.p2_x - 990.0f) < 0.01f);
  CHECK(sparring.y < online.y);
}

}  // namespace

int main() {
  TestModeParsingAndCycling();
  TestClassifyAdvantageThresholds();
  TestReadRawTickAndTableBounds();
  TestWhiffShowsStartupAndDashAdvantage();
  TestObservedStartupFallback();
  TestBlockInstantPreviewAndObservedConfirmation();
  TestHitAndCounterHitPreview();
  TestCriticalStunLiveCountAndEarlyFollowup();
  TestThrowAndHoldTracking();
  TestPauseFreezeAndRoundReset();
  TestRollbackRewindAndResim();
  TestSimplePanelLayoutOnlineCenteredVsOfflineCorners();

  std::printf("%s: %d checks, %d failures\n", g_failures ? "FAILED" : "PASSED", g_checks, g_failures);
  return g_failures == 0 ? 0 : 1;
}
