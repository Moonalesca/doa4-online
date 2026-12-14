#include "doa4_freecam_state.h"

#include <algorithm>
#include <cmath>

namespace doa4::freecam {

namespace {

constexpr uint8_t kSceneReplay = 1u;
constexpr uint8_t kSceneFight = 4u;

bool FloatDiffers(float a, float b) {
  return !std::isfinite(a) || std::fabs(a - b) > 1e-4f;
}

}  // namespace

float SpeedScale(SpeedTier t) {
  switch (t) {
    case SpeedTier::kQuarter: return 0.25f;
    case SpeedTier::kHalf:    return 0.50f;
    case SpeedTier::kNormal:  return 1.0f;
    case SpeedTier::kDouble:  return 2.0f;
  }
  return 1.0f;
}

const char* SpeedLabel(SpeedTier t) {
  switch (t) {
    case SpeedTier::kQuarter: return "0.25x";
    case SpeedTier::kHalf:    return "0.50x";
    case SpeedTier::kNormal:  return "1x";
    case SpeedTier::kDouble:  return "2x";
  }
  return "1x";
}

bool SceneAllowsFreeCam(const SceneSnapshot& s) {
  if (s.np_active || s.session_locked || s.retail_online != 0u) return false;
  if (!s.any_view_active) return false;
  return s.scene_state == kSceneFight || s.scene_state == kSceneReplay || s.replay_flag != 0u;
}

bool SessionState::TryEnter(const SceneSnapshot& s, bool feature_enabled, int pad_slot, InputDevice dev,
                            bool pause_on_enter) {
  if (!feature_enabled || !SceneAllowsFreeCam(s)) return false;
  active_ = true;
  exit_requested_ = false;
  paused_ = pause_on_enter;
  step_pending_ = false;
  speed_ = SpeedTier::kNormal;
  hud_visible_ = true;
  game_hud_hidden_ = false;
  pad_slot_ = std::clamp(pad_slot, 0, 3);
  last_device_ = dev;
  return true;
}

void SessionState::RequestExit() {
  if (active_) exit_requested_ = true;
}

void SessionState::TogglePause() {
  if (!active_) return;
  paused_ = !paused_;
  if (!paused_) step_pending_ = false;
}

void SessionState::RequestStepFrame() {
  if (!active_ || !paused_) return;
  step_pending_ = true;
}

void SessionState::StepSpeed(int delta) {
  if (!active_ || delta == 0) return;
  const int next = std::clamp(int(speed_) + delta, int(SpeedTier::kQuarter), int(SpeedTier::kDouble));
  speed_ = static_cast<SpeedTier>(next);
}

void SessionState::ToggleHud() {
  if (!active_) return;
  hud_visible_ = !hud_visible_;
}

void SessionState::ToggleGameHud() {
  if (!active_) return;
  game_hud_hidden_ = !game_hud_hidden_;
}

void SessionState::SetMenuSuspended(bool suspended) {
  menu_suspended_ = suspended;
}

void SessionState::NoteDevice(InputDevice dev) {
  last_device_ = dev;
}

FrameActions SessionState::StepFrame(const SceneSnapshot& s, bool feature_enabled,
                                     uint8_t guest_pause_now, float guest_time_scale_now) {
  FrameActions out{};

  const bool must_exit = active_ && (exit_requested_ || !feature_enabled || !SceneAllowsFreeCam(s));
  if (must_exit) {
    active_ = false;
    exit_requested_ = false;
    paused_ = false;
    step_pending_ = false;
    speed_ = SpeedTier::kNormal;
    game_hud_hidden_ = false;
    hud_visible_ = true;
  }

  if (!active_) {
    if (was_active_ || must_exit) {
      out.exited_now = true;
      if (pause_written_ || guest_pause_now != 0u) {
        out.write_pause = true;
        out.pause_value = 0u;
      }
      if (time_scale_modified_ || FloatDiffers(guest_time_scale_now, 1.0f)) {
        out.write_time_scale = true;
        out.time_scale = 1.0f;
      }
      out.hide_game_hud = false;
      out.double_step = false;
      out.freeze_timers = false;
      pause_written_ = false;
      time_scale_modified_ = false;
      was_active_ = false;
    }
    return out;
  }

  was_active_ = true;
  out.active = true;
  out.hide_game_hud = game_hud_hidden_;

  // Pause and 1-frame step.
  bool want_paused_this_tick = paused_;
  if (paused_ && step_pending_) {
    want_paused_this_tick = false;
    step_pending_ = false;
  }
  out.freeze_timers = want_paused_this_tick;

  if (want_paused_this_tick) {
    if (guest_pause_now == 0u || !pause_written_) {
      out.write_pause = true;
      out.pause_value = 1u;
    }
    pause_written_ = true;
  } else if (pause_written_ || guest_pause_now != 0u) {
    out.write_pause = true;
    out.pause_value = 0u;
    if (!paused_) pause_written_ = false;
  }

  // Time scale (0.25x / 0.50x via 0x830B8CBC; 2x keeps 1.0f and enables double_step).
  const float desired_scale =
      (speed_ == SpeedTier::kQuarter || speed_ == SpeedTier::kHalf) ? SpeedScale(speed_) : 1.0f;
  if (speed_ == SpeedTier::kQuarter || speed_ == SpeedTier::kHalf) {
    if (FloatDiffers(guest_time_scale_now, desired_scale)) {
      out.write_time_scale = true;
      out.time_scale = desired_scale;
    }
    time_scale_modified_ = true;
  } else if (time_scale_modified_) {
    if (FloatDiffers(guest_time_scale_now, 1.0f)) {
      out.write_time_scale = true;
      out.time_scale = 1.0f;
    }
    time_scale_modified_ = false;
  }

  out.double_step = (speed_ == SpeedTier::kDouble) && !paused_;
  return out;
}

}  // namespace doa4::freecam
