// Host test for DOA2U online spectator stage/tier/camera sync, preview-state detection,
// slope reset-storm suppression, camera tier-snap, Lobby TV retention, and KO replay header encoding
// (src/doa4_doa2u_stage_spectator.h).
#include "../../src/doa4_doa2u_stage_spectator.h"

#include <array>
#include <cstdio>
#include <cstring>
#include <vector>

using namespace doa4::doa2u_stages;

static int checks = 0, failures = 0;
#define CHECK(c)                                          \
  do {                                                    \
    ++checks;                                             \
    if (!(c)) {                                           \
      ++failures;                                         \
      std::printf("FAILED line %d: %s\n", __LINE__, #c);  \
    }                                                     \
  } while (0)

namespace {

void PackUnpackRoundTrip() {
  SpectatorSyncState in{};
  in.stage_kind = 1u;
  in.active_tier = 1u;
  in.selected_start_tier = 0u;
  in.gl1_clear_weather = true;
  in.on_cliff_slope = true;
  in.pair_slope_throw = true;
  in.cliff_victim_side = 1u;
  in.slope_cam_side_pos = false;
  in.slope_mode_byte = true;
  in.gl2_landing_cam_frames = 43u;
  in.snowman_present = true;
  in.snowman_broken = true;
  in.crystal_broken = {true, false, true, false, true};
  in.round_gen = 19u;

  std::array<uint8_t, 99> record{};
  record.fill(0x00u);
  // Simulate Singles / Tag payload in bytes 0..91 so we verify trailer uses ONLY bytes 92..98.
  for (size_t i = 0; i < kSpectatorSyncOffset; ++i) record[i] = static_cast<uint8_t>(i + 1u);

  PackSpectatorSyncTrailer(record.data() + kSpectatorSyncOffset, in);
  for (size_t i = 0; i < kSpectatorSyncOffset; ++i) {
    CHECK(record[i] == static_cast<uint8_t>(i + 1u));
  }

  SpectatorSyncState out{};
  CHECK(UnpackSpectatorSyncTrailer(record.data() + kSpectatorSyncOffset, &out));
  CHECK(out.stage_kind == 1u);
  CHECK(out.active_tier == 1u);
  CHECK(out.selected_start_tier == 0u);
  CHECK(out.gl1_clear_weather == true);
  CHECK(out.on_cliff_slope == true);
  CHECK(out.pair_slope_throw == true);
  CHECK(out.cliff_victim_side == 1u);
  CHECK(out.slope_cam_side_pos == false);
  CHECK(out.slope_mode_byte == true);
  CHECK(out.gl2_landing_cam_frames == 43u);
  CHECK(out.snowman_present == true);
  CHECK(out.snowman_broken == true);
  CHECK(out.crystal_broken[0] == true);
  CHECK(out.crystal_broken[1] == false);
  CHECK(out.crystal_broken[2] == true);
  CHECK(out.crystal_broken[3] == false);
  CHECK(out.crystal_broken[4] == true);
  CHECK(out.round_gen == 19u);

  // Backwards compatibility: zeroed trailer from older host must be rejected cleanly.
  std::array<uint8_t, kSpectatorSyncBytes> zero{};
  SpectatorSyncState out_zero{};
  CHECK(!UnpackSpectatorSyncTrailer(zero.data(), &out_zero));

  // Corrupted checksum or wrong magic must be rejected cleanly.
  std::array<uint8_t, kSpectatorSyncBytes> bad{};
  PackSpectatorSyncTrailer(bad.data(), in);
  bad[6] ^= 0x01u;
  CHECK(!UnpackSpectatorSyncTrailer(bad.data(), &out_zero));
  PackSpectatorSyncTrailer(bad.data(), in);
  bad[0] ^= 0xFFu;
  CHECK(!UnpackSpectatorSyncTrailer(bad.data(), &out_zero));
  // Wrong version bits in b[1] bits 6..7 must be rejected.
  PackSpectatorSyncTrailer(bad.data(), in);
  bad[1] |= 0x40u;
  bad[6] = ComputeSpectatorSyncChecksum(bad.data());
  CHECK(!UnpackSpectatorSyncTrailer(bad.data(), &out_zero));
}

void PreviewAndSpectatorPhaseRules() {
  // Offline Stage Select
  CHECK(IsStagePreviewActive(0u, 0u, 3u, false));
  CHECK(IsStagePreviewActive(0u, 0u, 3u, true));

  // Online Stage Select (even if fight_phase == 6 and received_phase == 0 or stale with scene == 3)
  CHECK(IsStagePreviewActive(6u, 0u, 3u, true));
  CHECK(IsStagePreviewActive(6u, 0u, 3u, false));
  CHECK(IsStagePreviewActive(6u, 5u, 3u, true));

  // Online full-screen spectator in live fight: MUST NOT be stuck in preview even if g_in_stage_select was left true!
  CHECK(!IsStagePreviewActive(6u, 1u, 4u, true));
  CHECK(!IsStagePreviewActive(6u, 2u, 4u, true));
  CHECK(!IsStagePreviewActive(6u, 3u, 4u, true));
  CHECK(!IsStagePreviewActive(6u, 4u, 4u, true));
  CHECK(!IsStagePreviewActive(6u, 5u, 4u, true));

  // Online Avatar Lobby TV watching live fight: scene == 2, raw_phase == 6, received_phase == 2
  CHECK(!IsStagePreviewActive(6u, 2u, 2u, true));
  CHECK(IsStagePreviewActive(6u, 0u, 2u, false));

  // Effective fight phase translates phase 6 -> received_phase
  CHECK(EffectiveFightPhase(2u, 0u) == 2u);
  CHECK(EffectiveFightPhase(6u, 2u) == 2u);
  CHECK(EffectiveFightPhase(6u, 4u) == 4u);
  CHECK(EffectiveFightPhase(6u, 0u) == 0u);

  // Spectator detection inside and outside cam_UpdateAllViews (which temporarily swaps phase 6 -> received_phase)
  CHECK(IsOnlineSpectatorState(6u, 6u, 1u));
  CHECK(IsOnlineSpectatorState(2u, 6u, 1u));
  CHECK(!IsOnlineSpectatorState(2u, 2u, 0u));
  CHECK(!IsOnlineSpectatorState(4u, 4u, 0u));
}

void FightCameraViewIndexRules() {
  // Normal fight views 0..4 are all valid (including view slot 4!)
  for (uint8_t v = 0u; v < 5u; ++v) {
    CHECK(ResolveFightCameraViewIndex(v, 4u, false) == v);
  }
  // Out-of-range / -1 (0xFF) falls back to view 0
  CHECK(ResolveFightCameraViewIndex(5u, 4u, false) == 0u);
  CHECK(ResolveFightCameraViewIndex(0xFFu, 4u, false) == 0u);

  // In Avatar Lobby TV (scene == 2, lobby_watch_on == true), view 2 is the Avatar Lobby room camera:
  // DOA2U fight stage camera / occluder / particles MUST always use view 0!
  CHECK(ResolveFightCameraViewIndex(2u, 2u, true) == 0u);
  CHECK(ResolveFightCameraViewIndex(0u, 2u, true) == 0u);
}

void SlopeResetStormAndTierPreserveRules() {
  // Spectator on White Storm GL1 when retail toggles g_stage_ModeByte 0->1: must preserve slope mode
  // and must NOT wipe particles/VBUFs when same D2UC tier is already loaded!
  CHECK(ShouldPreserveSlopeModeOnReset(true, 1u, 0u, false, false, true));
  CHECK(ShouldPreserveSlopeModeOnReset(false, 1u, 0u, true, false, false));   // KO replay
  CHECK(ShouldPreserveSlopeModeOnReset(false, 1u, 0u, false, true, false));   // host entering slope
  CHECK(!ShouldPreserveSlopeModeOnReset(false, 1u, 0u, false, false, false)); // normal host load/reset
  CHECK(!ShouldPreserveSlopeModeOnReset(true, 1u, 1u, false, false, true));   // already GL2 (tier 1)
  CHECK(!ShouldPreserveSlopeModeOnReset(true, 2u, 0u, false, false, true));   // New Zack Island

  CHECK(ShouldKeepParticlesAndVbufsOnStageReset(true, false, true, 1u, 0u, 0u));
  CHECK(ShouldKeepParticlesAndVbufsOnStageReset(false, true, true, 1u, 0u, 0u));
  CHECK(!ShouldKeepParticlesAndVbufsOnStageReset(true, false, true, 1u, 0u, 1u));  // tier changed!
  CHECK(!ShouldKeepParticlesAndVbufsOnStageReset(true, false, false, 1u, 0u, 0u)); // different dat_ptr!
  CHECK(!ShouldKeepParticlesAndVbufsOnStageReset(false, false, true, 1u, 0u, 0u)); // normal fighter reset!
}

void SpectatorTransitionDecisions() {
  // 1. Mid-match join into GL2 Blue Cave with 2 crystals already shattered:
  //    must switch to tier 1, snap camera, and NOT trigger shatter SFX/debris bursts on first packet!
  SpectatorSyncTracker tracker{};
  SpectatorSyncState s{};
  s.stage_kind = 1u;
  s.active_tier = 1u;
  s.selected_start_tier = 0u;
  s.gl1_clear_weather = true;
  s.crystal_broken = {true, false, false, true, false};
  s.round_gen = 3u;

  auto d = tracker.Step(s, /*cur_tier=*/0u, /*cur_clear_weather=*/false, /*cur_snowman_broken=*/false,
                        /*cur_crystals=*/{false, false, false, false, false});
  CHECK(!d.reset_round);
  CHECK(d.switch_tier);
  CHECK(d.target_tier == 1u);
  CHECK(d.snap_camera);
  CHECK(d.update_weather);
  CHECK(d.clear_weather == true);
  CHECK(d.newly_broken_crystals_mask == 0u);  // mid-match join: silent sync, no phantom explosions
  CHECK(!d.newly_broken_snowman);

  // 2. Live play in GL2: crystal #2 shatters -> must report newly_broken_crystals_mask bit 2!
  s.crystal_broken[2] = true;
  d = tracker.Step(s, /*cur_tier=*/1u, /*cur_clear_weather=*/true, /*cur_snowman_broken=*/false,
                   /*cur_crystals=*/{true, false, false, true, false});
  CHECK(!d.reset_round);
  CHECK(!d.switch_tier);
  CHECK(!d.snap_camera);
  CHECK(d.newly_broken_crystals_mask == (1u << 2));

  // 3. New round starts on host (round_gen 3 -> 4, active_tier back to 0 GL1, crystals intact):
  //    must reset round, switch back to tier 0, and snap camera!
  s.round_gen = 4u;
  s.active_tier = 0u;
  s.crystal_broken = {false, false, false, false, false};
  d = tracker.Step(s, /*cur_tier=*/1u, /*cur_clear_weather=*/true, /*cur_snowman_broken=*/false,
                   /*cur_crystals=*/{true, false, true, true, false});
  CHECK(d.reset_round);
  CHECK(d.switch_tier);
  CHECK(d.target_tier == 0u);
  CHECK(d.snap_camera);

  // 4. GL1 cliff drop: host enters slope (tier 0, on_cliff_slope=true), then drops to GL2 (tier 1, landing_cam=56):
  s.on_cliff_slope = true;
  s.cliff_victim_side = 1u;
  d = tracker.Step(s, /*cur_tier=*/0u, /*cur_clear_weather=*/true, /*cur_snowman_broken=*/false,
                   /*cur_crystals=*/{false, false, false, false, false});
  CHECK(!d.reset_round);
  CHECK(!d.switch_tier);
  CHECK(d.entered_slope);
  CHECK(!d.exited_slope);

  s.on_cliff_slope = false;
  s.active_tier = 1u;
  s.gl2_landing_cam_frames = 56u;
  d = tracker.Step(s, /*cur_tier=*/0u, /*cur_clear_weather=*/true, /*cur_snowman_broken=*/false,
                   /*cur_crystals=*/{false, false, false, false, false});
  CHECK(!d.reset_round);
  CHECK(d.exited_slope);
  CHECK(d.switch_tier);
  CHECK(d.target_tier == 1u);
  CHECK(d.snap_camera);
}

void LobbyTvRetentionRules() {
  // Returning to Avatar Lobby (scene == 2) while watching a DOA2U match on Lobby TV: KEEP stage!
  CHECK(ShouldKeepCustomStageInLobby(/*scene=*/2u, /*in_online_room=*/true, /*room_stage_is_doa2u=*/true,
                                     /*lobby_watch_on=*/true, /*record_receiving=*/false, /*stream_state=*/0u));
  CHECK(ShouldKeepCustomStageInLobby(/*scene=*/2u, /*in_online_room=*/true, /*room_stage_is_doa2u=*/true,
                                     /*lobby_watch_on=*/false, /*record_receiving=*/true, /*stream_state=*/5u));
  // Returning to Lobby after match ended (not watching anymore): RESTORE Tatami!
  CHECK(!ShouldKeepCustomStageInLobby(/*scene=*/2u, /*in_online_room=*/true, /*room_stage_is_doa2u=*/true,
                                      /*lobby_watch_on=*/false, /*record_receiving=*/false, /*stream_state=*/0u));
  // Watching a retail stage on Lobby TV: RESTORE Tatami!
  CHECK(!ShouldKeepCustomStageInLobby(/*scene=*/2u, /*in_online_room=*/true, /*room_stage_is_doa2u=*/false,
                                      /*lobby_watch_on=*/true, /*record_receiving=*/true, /*stream_state=*/5u));
  // Title screen (scene == 1): NEVER keep DOA2U stage!
  CHECK(!ShouldKeepCustomStageInLobby(/*scene=*/1u, /*in_online_room=*/true, /*room_stage_is_doa2u=*/true,
                                      /*lobby_watch_on=*/true, /*record_receiving=*/true, /*stream_state=*/5u));
}

void CameraSnapForTierSwitchWritesAllActiveViews() {
  constexpr uint32_t kMemSize = 0x10000u;
  std::vector<uint8_t> mem(kMemSize, 0u);
  constexpr uint32_t kCamBase = 0x1000u;
  // Activate views 0, 2, and 4 with latched frozen pad control and lastSlotId = 0x17
  for (uint32_t v : {0u, 2u, 4u}) {
    const uint32_t ptr = kCamBase + v * kCamViewStride;
    mem[ptr + kCamViewActiveOffset] = 1u;
    mem[ptr + kCamViewLastSlotIdOffset] = 0x17u;
    mem[ptr + kCamViewSnapToWantedOffset] = 0u;
    mem[ptr + kCamViewPadOrbitLatchedOffset + 3u] = 1u;
    mem[ptr + kCamViewPadDollyLatchedOffset + 3u] = 1u;
    mem[ptr + kCamViewPadHeightLatchedOffset + 3u] = 1u;
    mem[ptr + kCamViewPadCaptureFrozenOffset] = 1u;
  }
  // View 1 is inactive: must remain untouched
  mem[kCamBase + 1u * kCamViewStride + kCamViewLastSlotIdOffset] = 0x17u;

  SnapCamerasForTierSwitch(mem.data(), kCamBase);

  for (uint32_t v : {0u, 2u, 4u}) {
    const uint32_t ptr = kCamBase + v * kCamViewStride;
    CHECK(mem[ptr + kCamViewLastSlotIdOffset] == 0xFFu);
    CHECK(mem[ptr + kCamViewSnapToWantedOffset] == 1u);
    CHECK(mem[ptr + kCamViewPadOrbitLatchedOffset + 3u] == 0u);
    CHECK(mem[ptr + kCamViewPadDollyLatchedOffset + 3u] == 0u);
    CHECK(mem[ptr + kCamViewPadHeightLatchedOffset + 3u] == 0u);
    CHECK(mem[ptr + kCamViewPadCaptureFrozenOffset] == 0u);
  }
  // Inactive view 1 untouched
  CHECK(mem[kCamBase + 1u * kCamViewStride + kCamViewLastSlotIdOffset] == 0x17u);
  CHECK(mem[kCamBase + 1u * kCamViewStride + kCamViewSnapToWantedOffset] == 0u);
}

void KoReplayHeader0Encoding() {
  // Preserve retail lower 12 bits (slot, sectionMove, modeByte, prevModeByte, phase bits) untouched
  const uint16_t retail_h0 = 0x0806u;  // phase=3 (0x800), modeByte=1, sectionMove=1
  const uint16_t encoded = EncodeReplayHeader0Doa2u(retail_h0, /*tier=*/1u, /*on_slope=*/false, /*clear_weather=*/true);
  CHECK((encoded & 0x0FFFu) == retail_h0);
  ReplayHeader0Doa2u dec{};
  CHECK(DecodeReplayHeader0Doa2u(encoded, &dec));
  CHECK(dec.tier == 1u);
  CHECK(dec.on_slope == false);
  CHECK(dec.clear_weather == true);

  const uint16_t encoded_slope = EncodeReplayHeader0Doa2u(0x0404u, /*tier=*/0u, /*on_slope=*/true, /*clear_weather=*/false);
  CHECK((encoded_slope & 0x0FFFu) == 0x0404u);
  CHECK(DecodeReplayHeader0Doa2u(encoded_slope, &dec));
  CHECK(dec.tier == 0u);
  CHECK(dec.on_slope == true);
  CHECK(dec.clear_weather == false);

  // Retail entry without tag bit 0x8000 must decode false
  CHECK(!DecodeReplayHeader0Doa2u(retail_h0, &dec));
}

}  // namespace

int main() {
  PackUnpackRoundTrip();
  PreviewAndSpectatorPhaseRules();
  FightCameraViewIndexRules();
  SlopeResetStormAndTierPreserveRules();
  SpectatorTransitionDecisions();
  LobbyTvRetentionRules();
  CameraSnapForTierSwitchWritesAllActiveViews();
  KoReplayHeader0Encoding();
  std::printf("%s: %d checks, %d failures\n", failures ? "FAILED" : "PASSED", checks, failures);
  return failures ? 1 : 0;
}
