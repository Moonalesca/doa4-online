// Holds the DOA2U stages' own sounds while the game is paused. No game or SDK types, so the host test
// (tests/host/doa2u_sfx_pause_host_test.cpp) runs the same code as the game.
//
// DOA4 pauses its voice, stage and fight sounds when the pause menu opens and lets them play on from the same spot when
// it closes (snd_EnterPauseSilence 0x82544460, snd_ResetPauseCategoryVolumes 0x82544500). Leaving the match from the
// menu stops them instead (fight_ExitPauseRestoreScene 0x82407D38). The stages' own sounds go through a mixer the game
// knows nothing about, so they follow the same rule here.
//
// The game thread says each frame whether the game is paused; the mixer thread asks before every pass what to do. The
// caller locks.
#pragma once

#include <cstdint>

namespace doa4::doa2u_stages {

class SfxPause {
 public:
  enum class Act : uint8_t {
    kPlay,
    kHold,  // silent, every sound keeps its place
    kDrop,  // forget the sounds that were held, then play
  };

  // A held mixer whose stage is no longer drawn (another screen took over) must not keep old sounds for later.
  static constexpr int64_t kStaleMs = 350;

  // Every frame a stage is drawn.
  void Set(bool paused, int64_t now_ms) {
    held_ = paused;
    if (paused) last_ms_ = now_ms;
  }

  // The match or the stage is being left. Sounds that play unheld end by themselves, as before.
  void Leave() {
    if (held_) drop_ = true;
    held_ = false;
  }

  // The mixer, once before every pass.
  Act Next(int64_t now_ms) {
    if (held_ && now_ms - last_ms_ > kStaleMs) Leave();
    if (drop_) {
      drop_ = false;
      return Act::kDrop;
    }
    return held_ ? Act::kHold : Act::kPlay;
  }

 private:
  bool held_ = false;
  bool drop_ = false;
  int64_t last_ms_ = 0;
};

}  // namespace doa4::doa2u_stages
