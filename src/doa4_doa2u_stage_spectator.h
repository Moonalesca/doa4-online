// Pure host/guest helper logic for DOA2U online spectator stage/tier/camera sync,
// stage-select preview detection, White Storm slope reset-storm suppression,
// camera snap across tier switches, Avatar Lobby TV retention, and KO replay tier tags.
// SDK-free so tests/host/doa2u_stage_spectator_host_test.cpp exercises the exact same code.
#pragma once

#include <algorithm>
#include <array>
#include <cstdint>
#include <cstring>

#include "rollback/rb_announce.h"

namespace doa4::doa2u_stages {

// 7-byte DOA2U spectator sync trailer packed into bytes 92..98 (0x5C..0x62) of the 99-byte
// g_match_StateRecord (0x830AD358). Verified unused and zero-initialized across Singles,
// Tag (kTagStageMagicTier uses 88..91 on Tatami 0x17), Survival/Kumite (76..87), and Phase 4 KO replays (0..8).
inline constexpr uint32_t kSpectatorSyncOffset = 92u;
inline constexpr uint32_t kSpectatorSyncBytes = 7u;
inline constexpr uint8_t kSpectatorSyncMagic = 0xD2u;
inline constexpr uint8_t kSpectatorSyncVersion = 0u;  // 2-bit version in b[1] bits 6..7

// Camera view slot layout (0x8320D110, 5 slots, stride 0x10F0) — binary-verified against doa4.bin.
inline constexpr uint32_t kCamViewCount = 5u;
inline constexpr uint32_t kCamViewStride = 0x10F0u;
inline constexpr uint32_t kCamViewActiveOffset = 0xEFCu;
inline constexpr uint32_t kCamViewSnapToWantedOffset = 0xF06u;
inline constexpr uint32_t kCamViewLastSlotIdOffset = 0xF13u;
inline constexpr uint32_t kCamViewPadOrbitLatchedOffset = 0xB14u;
inline constexpr uint32_t kCamViewPadDollyLatchedOffset = 0xB2Cu;
inline constexpr uint32_t kCamViewPadHeightLatchedOffset = 0xB44u;
inline constexpr uint32_t kCamViewPadCaptureFrozenOffset = 0xBE8u;

struct SpectatorSyncState {
  uint8_t stage_kind = 0u;                // 0..3 (1 = Frozen Peaks, 2 = New Zack Island, 3 = Aquarium)
  uint8_t active_tier = 0u;               // 0 = GL1 Upper, 1 = GL2 Lower
  uint8_t selected_start_tier = 0u;       // 0 or 1
  bool gl1_clear_weather = false;
  bool on_cliff_slope = false;
  bool pair_slope_throw = false;
  uint8_t cliff_victim_side = 0u;         // 0 or 1
  bool slope_cam_side_pos = true;         // true => +1.0f, false => -1.0f
  bool slope_mode_byte = false;           // host g_stage_ModeByte != 0
  uint8_t gl2_landing_cam_frames = 0u;    // 0..255
  bool snowman_present = false;
  bool snowman_broken = false;
  std::array<bool, 5> crystal_broken{};
  uint8_t round_gen = 0u;                 // monotonic per-round counter (wraps mod 256)
};

inline constexpr uint8_t ComputeSpectatorSyncChecksum(const uint8_t b[6]) noexcept {
  return static_cast<uint8_t>((b[0] ^ b[1] ^ b[2] ^ b[3] ^ b[4] ^ b[5]) + 0x5Au);
}

inline void PackSpectatorSyncTrailer(uint8_t dst[kSpectatorSyncBytes], const SpectatorSyncState& s) noexcept {
  uint8_t b[kSpectatorSyncBytes] = {};
  b[0] = kSpectatorSyncMagic;
  b[1] = static_cast<uint8_t>((s.stage_kind & 0x07u) |
                              ((s.active_tier & 0x01u) << 3) |
                              ((s.selected_start_tier & 0x01u) << 4) |
                              ((s.gl1_clear_weather ? 1u : 0u) << 5) |
                              ((kSpectatorSyncVersion & 0x03u) << 6));
  b[2] = static_cast<uint8_t>((s.on_cliff_slope ? 1u : 0u) |
                              ((s.pair_slope_throw ? 1u : 0u) << 1) |
                              ((s.cliff_victim_side & 0x01u) << 2) |
                              ((s.slope_cam_side_pos ? 1u : 0u) << 3) |
                              ((s.slope_mode_byte ? 1u : 0u) << 4));
  b[3] = s.gl2_landing_cam_frames;
  uint8_t prop_mask = 0u;
  if (s.snowman_present) prop_mask |= 0x01u;
  if (s.snowman_broken) prop_mask |= 0x02u;
  for (size_t i = 0; i < 5u; ++i) {
    if (s.crystal_broken[i]) prop_mask |= static_cast<uint8_t>(1u << (2u + i));
  }
  b[4] = prop_mask;
  b[5] = s.round_gen;
  b[6] = ComputeSpectatorSyncChecksum(b);
  std::memcpy(dst, b, kSpectatorSyncBytes);
}

inline bool UnpackSpectatorSyncTrailer(const uint8_t src[kSpectatorSyncBytes], SpectatorSyncState* out) noexcept {
  if (src == nullptr || out == nullptr) return false;
  if (src[0] != kSpectatorSyncMagic) return false;
  if (((src[1] >> 6) & 0x03u) != kSpectatorSyncVersion) return false;
  if (src[6] != ComputeSpectatorSyncChecksum(src)) return false;

  SpectatorSyncState s{};
  s.stage_kind = static_cast<uint8_t>(src[1] & 0x07u);
  s.active_tier = static_cast<uint8_t>((src[1] >> 3) & 0x01u);
  s.selected_start_tier = static_cast<uint8_t>((src[1] >> 4) & 0x01u);
  s.gl1_clear_weather = ((src[1] >> 5) & 0x01u) != 0u;
  s.on_cliff_slope = (src[2] & 0x01u) != 0u;
  s.pair_slope_throw = ((src[2] >> 1) & 0x01u) != 0u;
  s.cliff_victim_side = static_cast<uint8_t>((src[2] >> 2) & 0x01u);
  s.slope_cam_side_pos = ((src[2] >> 3) & 0x01u) != 0u;
  s.slope_mode_byte = ((src[2] >> 4) & 0x01u) != 0u;
  s.gl2_landing_cam_frames = src[3];
  s.snowman_present = (src[4] & 0x01u) != 0u;
  s.snowman_broken = ((src[4] >> 1) & 0x01u) != 0u;
  for (size_t i = 0; i < 5u; ++i) {
    s.crystal_broken[i] = ((src[4] >> (2u + i)) & 0x01u) != 0u;
  }
  s.round_gen = src[5];
  *out = s;
  return true;
}

// Effective fight phase: retail swaps g_fight_Phase (0x82FCC952) == 6 -> g_net_ReceivedPhase (0x82FCC8E6)
// only while inside cam_UpdateAllViews. Outside that task, phase 6 must be translated explicitly.
inline constexpr uint8_t EffectiveFightPhase(uint8_t raw_phase, uint8_t received_phase) noexcept {
  return (raw_phase == 6u) ? received_phase : raw_phase;
}

// True when this client is an online spectator (both outside cam_UpdateAllViews where raw_phase == 6,
// and inside cam_UpdateAllViews where g_cam_RawFightPhase == 6 and g_net_RecordReceiveState.receiving != 0).
inline constexpr bool IsOnlineSpectatorState(uint8_t raw_phase, uint8_t cam_raw_phase,
                                             uint8_t record_receiving) noexcept {
  return (raw_phase == 6u) || (cam_raw_phase == 6u && record_receiving != 0u);
}

// True only while actually in Stage Select preview — never stuck true during a live fight
// (scene == 4) or Avatar Lobby TV spectate (scene == 2) when effective fight phase is 1..5.
inline constexpr bool IsStagePreviewActive(uint8_t raw_phase, uint8_t received_phase, uint8_t scene_state,
                                           bool in_stage_select_flag) noexcept {
  const uint8_t eff = EffectiveFightPhase(raw_phase, received_phase);
  if (eff == 0u) return true;
  return in_stage_select_flag && scene_state == 3u;
}

// Active fight camera view slot (0..4). In Avatar Lobby TV (scene == 2 && lobby_watch_on),
// view 2 is the Avatar Lobby room camera and view 0 is always the TV fight camera.
inline constexpr uint8_t ResolveFightCameraViewIndex(uint8_t active_view, uint8_t scene_state,
                                                     bool lobby_watch_on) noexcept {
  if (scene_state == 2u && lobby_watch_on) return 0u;
  return (active_view < kCamViewCount) ? active_view : 0u;
}

// Keep g_stage_ModeByte intact instead of calling g_swap.SlopeOff during STAGE_NO_COLL / ActivateCustomTier
// whenever White Storm GL1 is handling a slope mode toggle on a fighter, spectator, or KO replay.
inline constexpr bool ShouldPreserveSlopeModeOnReset(bool is_spectator, uint8_t stage_kind, uint8_t target_tier,
                                                     bool in_ko_replay, bool entering_slope_displacement,
                                                     bool slope_mode_nonzero) noexcept {
  if (stage_kind != 1u || target_tier != 0u) return false;
  if (entering_slope_displacement) return true;
  if (in_ko_replay) return true;
  return is_spectator && slope_mode_nonzero;
}

// Suppress redundant particle/VBUF wipes in sub_8255AB40 when a spectator or KO replay receives a
// slope-mode toggle on the exact same already-loaded White Storm D2UC tier.
inline constexpr bool ShouldKeepParticlesAndVbufsOnStageReset(bool is_spectator, bool in_ko_replay,
                                                              bool same_dat_ptr, uint8_t stage_kind,
                                                              uint8_t active_tier, uint8_t target_tier) noexcept {
  return (is_spectator || in_ko_replay) && same_dat_ptr && stage_kind == 1u && active_tier == target_tier;
}

// Keep a DOA2U stage loaded in Tatami's slot while sitting in the Avatar Lobby (scene == 2)
// actively watching a DOA2U match on the Lobby TV; restore Tatami everywhere else (including Title scene 1).
inline constexpr bool ShouldKeepCustomStageInLobby(uint8_t scene, bool in_online_room, bool room_stage_is_doa2u,
                                                   bool lobby_watch_on, bool record_receiving,
                                                   uint32_t stream_state) noexcept {
  if (scene != 2u || !in_online_room || !room_stage_is_doa2u) return false;
  return lobby_watch_on || record_receiving || (stream_state != 0u);
}

// Stateful edge detector for spectator sync packets (handles mid-match join, round resets, tier switches,
// slope transitions, weather changes, and destructible shatter edges cleanly).
struct SpectatorSyncDecision {
  bool reset_round = false;
  bool switch_tier = false;
  uint8_t target_tier = 0u;
  bool snap_camera = false;
  bool update_weather = false;
  bool clear_weather = false;
  bool entered_slope = false;
  bool exited_slope = false;
  bool newly_broken_snowman = false;
  uint8_t newly_broken_crystals_mask = 0u;
};

class SpectatorSyncTracker {
 public:
  void Reset() noexcept {
    has_seen_ = false;
    last_round_gen_ = 0u;
    last_on_slope_ = false;
  }

  bool Active() const noexcept { return has_seen_; }

  SpectatorSyncDecision Step(const SpectatorSyncState& pkt, uint8_t cur_tier, bool cur_clear_weather,
                             bool cur_snowman_broken, const std::array<bool, 5>& cur_crystals) noexcept {
    SpectatorSyncDecision d{};
    const bool first = !has_seen_;
    if (first) {
      has_seen_ = true;
      last_round_gen_ = pkt.round_gen;
      last_on_slope_ = pkt.on_cliff_slope;
    } else {
      if (pkt.round_gen != last_round_gen_) {
        d.reset_round = true;
        last_round_gen_ = pkt.round_gen;
      }
      if (!last_on_slope_ && pkt.on_cliff_slope) d.entered_slope = true;
      if (last_on_slope_ && !pkt.on_cliff_slope) d.exited_slope = true;
      last_on_slope_ = pkt.on_cliff_slope;
    }

    if (pkt.active_tier != cur_tier) {
      d.switch_tier = true;
      d.target_tier = pkt.active_tier;
      d.snap_camera = true;
    }
    if (pkt.gl1_clear_weather != cur_clear_weather) {
      d.update_weather = true;
      d.clear_weather = pkt.gl1_clear_weather;
    }
    if (!first && !d.reset_round) {
      if (!cur_snowman_broken && pkt.snowman_broken) d.newly_broken_snowman = true;
      for (size_t i = 0; i < 5u; ++i) {
        if (!cur_crystals[i] && pkt.crystal_broken[i]) {
          d.newly_broken_crystals_mask |= static_cast<uint8_t>(1u << i);
        }
      }
    }
    return d;
  }

 private:
  bool has_seen_ = false;
  uint8_t last_round_gen_ = 0u;
  bool last_on_slope_ = false;
};

// Force every active retail camera view (0..4) to snap immediately on a GL1 <-> GL2 tier change,
// and unlatch any frozen spectator pad-camera pose so the camera never drags across walls or stays stuck in GL1.
inline void SnapCamerasForTierSwitch(uint8_t* base, uint32_t cam_base = 0x8320D110u) noexcept {
  if (base == nullptr) return;
  for (uint32_t v = 0u; v < kCamViewCount; ++v) {
    const uint32_t view = cam_base + v * kCamViewStride;
    if (base[view + kCamViewActiveOffset] == 0u) continue;
    DOA4_RB_ANNOUNCE(base + view + kCamViewLastSlotIdOffset, 1u);
    base[view + kCamViewLastSlotIdOffset] = 0xFFu;
    DOA4_RB_ANNOUNCE(base + view + kCamViewSnapToWantedOffset, 1u);
    base[view + kCamViewSnapToWantedOffset] = 1u;
    DOA4_RB_ANNOUNCE(base + view + kCamViewPadOrbitLatchedOffset, 4u);
    std::memset(base + view + kCamViewPadOrbitLatchedOffset, 0, 4u);
    DOA4_RB_ANNOUNCE(base + view + kCamViewPadDollyLatchedOffset, 4u);
    std::memset(base + view + kCamViewPadDollyLatchedOffset, 0, 4u);
    DOA4_RB_ANNOUNCE(base + view + kCamViewPadHeightLatchedOffset, 4u);
    std::memset(base + view + kCamViewPadHeightLatchedOffset, 0, 4u);
    DOA4_RB_ANNOUNCE(base + view + kCamViewPadCaptureFrozenOffset, 1u);
    base[view + kCamViewPadCaptureFrozenOffset] = 0u;
  }
}

// KO Replay header0 (MatchReplayEntry +0x00) unused upper 4 bits (bits 12..15):
//   bit 15 (0x8000): DOA2U tag valid
//   bit 14 (0x4000): gl1_clear_weather
//   bit 13 (0x2000): on_cliff_slope
//   bit 12 (0x1000): active_tier (0 = GL1, 1 = GL2)
struct ReplayHeader0Doa2u {
  uint8_t tier = 0u;
  bool on_slope = false;
  bool clear_weather = false;
};

inline constexpr uint16_t EncodeReplayHeader0Doa2u(uint16_t retail_h0, uint8_t tier, bool on_slope,
                                                   bool clear_weather) noexcept {
  const uint16_t low = static_cast<uint16_t>(retail_h0 & 0x0FFFu);
  const uint16_t tag = static_cast<uint16_t>(0x8000u |
                                             ((tier & 0x01u) << 12) |
                                             ((on_slope ? 1u : 0u) << 13) |
                                             ((clear_weather ? 1u : 0u) << 14));
  return static_cast<uint16_t>(low | tag);
}

inline constexpr bool DecodeReplayHeader0Doa2u(uint16_t h0, ReplayHeader0Doa2u* out) noexcept {
  if (out == nullptr || (h0 & 0x8000u) == 0u) return false;
  out->tier = static_cast<uint8_t>((h0 >> 12) & 0x01u);
  out->on_slope = ((h0 >> 13) & 0x01u) != 0u;
  out->clear_weather = ((h0 >> 14) & 0x01u) != 0u;
  return true;
}

}  // namespace doa4::doa2u_stages
