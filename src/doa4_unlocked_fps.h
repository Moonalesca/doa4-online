// Unlocked frame rate (60 / 120 / 240 / unlocked): game-side scene gate and F7 FPS readout.
// Pure, header-only, no SDK headers; host-tested by tests/host/graphics_host_test.cpp.
//
// Guest RAM addresses verified against Ghidra decompiles (re/HANDOVER.md, re/notes/fight_state_map.md):
//   0x830AD1B2 (u8)  current scene state (4 = active fight / fullscreen spectate scene 82403CE8; 2 = lobby room)
//   0x830ACF85 (u8)  fight state byte (2 = active fight round, 6 = online spectator playback 823EA4E8)
//   0x82FCC952 (u8)  fight phase (1 = intro, 2/3 = active fight, 4/5 = KO/win/outro, 6 = online spectator)
//   0x82FCC8E6 (u8)  online spectator received fight phase (rec->phaseBits & 7, written by 823EB380)
//   0x82FCCC3F (u8)  pause / freeze byte (0 = running, non-zero = paused/held or online netcode/spectator stall)
//   0x83033A7B (u8)  in-fight pause menu overlay byte (0 = closed, non-zero = pause/quit menu open)
//   0x83036A30 (u8)  watch-replay flag (0 = live fight, non-zero = watching saved replay)
//   0x8310B784 (u32) retail DOA ONLINE flag (0 = offline, non-zero = DOA ONLINE room/match)
//   0x830B8CBC (f32) global time scale (1.0 normal; 0.1..1.0 during KO slow motion 823F3880)
#pragma once

#include <cmath>
#include <cstdint>
#include <cstdlib>
#include <string>

namespace doa4::unlocked_fps {

inline constexpr uint32_t kSceneStateAddr = 0x830AD1B2u;
inline constexpr uint8_t kSceneFight = 4u;

inline constexpr uint32_t kFightStateAddr = 0x830ACF85u;
inline constexpr uint8_t kFightStateRound = 2u;
inline constexpr uint8_t kFightStateSpectate = 6u;

inline constexpr uint32_t kFightPhaseAddr = 0x82FCC952u;
inline constexpr uint8_t kFightPhaseActiveA = 2u;
inline constexpr uint8_t kFightPhaseActiveB = 3u;
inline constexpr uint8_t kFightPhaseSpectate = 6u;

inline constexpr uint32_t kReceivedPhaseAddr = 0x82FCC8E6u;

inline constexpr uint32_t kPauseFlagAddr = 0x82FCCC3Fu;
inline constexpr uint32_t kPauseMenuStateAddr = 0x83033A7Bu;
inline constexpr uint32_t kReplayFlagAddr = 0x83036A30u;
inline constexpr uint32_t kRetailOnlineFlagAddr = 0x8310B784u;
inline constexpr uint32_t kTimeScaleAddr = 0x830B8CBCu;

struct SceneSample {
  uint8_t scene_state = 0;
  uint8_t fight_state = 0;
  uint8_t fight_phase = 0;
  uint8_t received_phase = 0;
  uint8_t pause_flag = 0;
  uint8_t pause_menu = 0;
  uint8_t replay_flag = 0;
  uint32_t retail_online = 0;
  float time_scale = 1.0f;
  bool np_online = false;
  bool freecam_active = false;
};

// True during an unpaused, full-speed live fight (offline, DOA4 Online PC netplay, or DOA ONLINE fighters and
// fullscreen spectators; stands down in menus, 3D lobby PIP TV, loading, round intros/outros, KO slow-motion,
// pause/stalls, online pause overlay, saved replays, and free camera).
constexpr bool SceneAllowsUnlocked(const SceneSample& s) {
  if (s.freecam_active) return false;
  if (s.scene_state != kSceneFight) return false;
  const bool fighter_active =
      s.fight_state == kFightStateRound &&
      (s.fight_phase == kFightPhaseActiveA || s.fight_phase == kFightPhaseActiveB);
  const bool spectator_active =
      s.retail_online != 0u &&
      s.fight_state == kFightStateSpectate &&
      (s.fight_phase == kFightPhaseSpectate || s.fight_phase == kFightPhaseActiveA ||
       s.fight_phase == kFightPhaseActiveB) &&
      (s.received_phase == kFightPhaseActiveA || s.received_phase == kFightPhaseActiveB);
  if (!fighter_active && !spectator_active) return false;
  if (s.pause_flag != 0u) return false;
  if (s.pause_menu != 0u) return false;
  if (s.replay_flag != 0u) return false;
  if (!(s.time_scale >= 0.99f)) return false;
  return true;
}

// Tracks predicted frames presented per second over the same ~0.5 s cadence as FpsMeter.
class PresentedRateMeter {
 public:
  void Sample(uint64_t presented, double now_seconds) {
    if (!started_) {
      started_ = true;
      base_presented_ = presented;
      base_seconds_ = now_seconds;
      rate_ = 0.0;
      return;
    }
    const double dt = now_seconds - base_seconds_;
    if (dt >= 0.5) {
      const uint64_t delta = presented >= base_presented_ ? (presented - base_presented_) : 0u;
      rate_ = double(delta) / dt;
      base_presented_ = presented;
      base_seconds_ = now_seconds;
    }
  }

  double Rate() const { return rate_; }

 private:
  bool started_ = false;
  uint64_t base_presented_ = 0;
  double base_seconds_ = 0.0;
  double rate_ = 0.0;
};

// Formats the F7 FPS readout:
// - When unlocked_active is false (60 fps): returns game_text byte-for-byte unchanged (G4).
// - When unlocked_active is true: if game_text ends in a number (e.g. "FPS 60"), appends " (<rounded total>)",
//   such as "FPS 60 (120)" or "FPS 60 (240)" during fights, and "FPS 60 (60)" when stood down in menus.
inline std::string FpsText(const std::string& game_text, double shown_per_second, bool unlocked_active) {
  if (!unlocked_active) return game_text;
  const size_t pos = game_text.find_first_of("0123456789");
  if (pos == std::string::npos) return game_text;
  char* end = nullptr;
  const double base_fps = std::strtod(game_text.c_str() + pos, &end);
  if (end == game_text.c_str() + pos || !std::isfinite(base_fps)) return game_text;
  const double extra = (std::isfinite(shown_per_second) && shown_per_second > 0.0) ? shown_per_second : 0.0;
  const long long total = std::llround(base_fps + extra);
  return game_text + " (" + std::to_string(total) + ")";
}

}  // namespace doa4::unlocked_fps
