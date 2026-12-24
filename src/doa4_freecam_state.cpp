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

uint32_t PauseHoldSlotMask(uint8_t scene_state) {
  // DOA4 native pause hold list (0x82C65CA0): slots {2, 3, 5, 6, 7, 8, 9, 10}.
  uint32_t mask = (1u << 2) | (1u << 3) | (1u << 5) | (1u << 6) |
                  (1u << 7) | (1u << 8) | (1u << 9) | (1u << 10);
  if (scene_state == kSceneReplay) {
    mask |= (1u << 1);  // flow_StepStateMachine in attract/demo mode
  }
  return mask;
}

uint32_t ApplyTransientFiberHold(uint32_t flags[kFiberTaskSlotCount], uint32_t target_mask) {
  uint32_t held_mask = 0u;
  for (size_t s = 0; s < kFiberTaskSlotCount; ++s) {
    const uint32_t bit = 1u << s;
    if ((target_mask & bit) == 0u) continue;
    if ((flags[s] & kFiberFlagActive) != 0u && (flags[s] & kFiberFlagHeld) == 0u) {
      flags[s] |= kFiberFlagHeld;
      held_mask |= bit;
    }
  }
  return held_mask;
}

void RestoreTransientFiberHold(uint32_t flags[kFiberTaskSlotCount],
                               const uint8_t pre_hold_prio[kFiberTaskSlotCount],
                               const uint8_t post_hold_prio[kFiberTaskSlotCount],
                               uint32_t held_mask) {
  if (held_mask == 0u) return;
  for (size_t s = 0; s < kFiberTaskSlotCount; ++s) {
    const uint32_t bit = 1u << s;
    if ((held_mask & bit) == 0u) continue;
    const bool new_guest_hold =
        post_hold_prio[s] != kFiberHoldPrioNone && post_hold_prio[s] != pre_hold_prio[s];
    if (!new_guest_hold && (flags[s] & kFiberFlagActive) != 0u) {
      flags[s] &= ~kFiberFlagHeld;
    }
  }
}

bool ShouldSuppressPausedFxSpawn(bool freeze_timers, uint8_t stage_pause_byte) {
  return freeze_timers || stage_pause_byte != 0u;
}

void StreamClockCompensator::Reset() {
  for (Slot& s : slots_) s = Slot{};
  paused_ = false;
  pause_start_tb_ = 0u;
}

void StreamClockCompensator::OnPauseBegin(uint64_t now_tb) {
  if (!paused_) {
    paused_ = true;
    pause_start_tb_ = now_tb;
  }
}

void StreamClockCompensator::OnStepOneFrame(uint64_t frame_ticks) {
  if (paused_) {
    pause_start_tb_ += frame_ticks;
  }
}

void StreamClockCompensator::OnPauseEnd(uint64_t now_tb,
                                        const uint64_t active_start_times[kBgmSourceSlotCount],
                                        const bool active_mask[kBgmSourceSlotCount]) {
  if (!paused_) return;
  for (size_t i = 0; i < kBgmSourceSlotCount; ++i) {
    if (!active_mask[i]) continue;
    const uint64_t st = active_start_times[i];
    if (!slots_[i].valid || slots_[i].start_time != st) {
      slots_[i] = Slot{true, st, 0u};
    }
    const uint64_t eff_begin = std::max(pause_start_tb_, st);
    if (now_tb > eff_begin) {
      slots_[i].accumulated += (now_tb - eff_begin);
    }
  }
  paused_ = false;
  pause_start_tb_ = 0u;
}

uint64_t StreamClockCompensator::AdjustElapsed(size_t slot, uint64_t start_time,
                                               uint64_t raw_elapsed, uint64_t now_tb) {
  if (slot >= kBgmSourceSlotCount) return raw_elapsed;
  Slot& s = slots_[slot];
  if (!s.valid || s.start_time != start_time) {
    s = Slot{true, start_time, 0u};
  }
  uint64_t sub = s.accumulated;
  if (paused_) {
    const uint64_t eff_begin = std::max(pause_start_tb_, start_time);
    if (now_tb > eff_begin) {
      sub += (now_tb - eff_begin);
    }
  }
  return raw_elapsed > sub ? (raw_elapsed - sub) : 0u;
}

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
      if (pause_written_ && saved_guest_pause_ == 0u && guest_pause_now != 0u) {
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
      out.audio_paused = false;
      out.step_frame_now = false;
      pause_written_ = false;
      saved_guest_pause_ = 0u;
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
  bool step_now = false;
  if (paused_ && step_pending_) {
    want_paused_this_tick = false;
    step_pending_ = false;
    step_now = true;
  }
  out.freeze_timers = want_paused_this_tick;
  out.audio_paused = paused_;
  out.step_frame_now = step_now;

  if (want_paused_this_tick) {
    if (!pause_written_) {
      saved_guest_pause_ = guest_pause_now;
      pause_written_ = true;
    } else if (guest_pause_now == 0u) {
      // Guest cleared its own pause (1 -> 0) while Free Cam remained paused; take ownership
      // so unpausing/exiting clears pause back to 0 instead of leaving a stale 1 behind.
      saved_guest_pause_ = 0u;
    }
    if (guest_pause_now == 0u) {
      out.write_pause = true;
      out.pause_value = 1u;
    }
  } else if (pause_written_) {
    if (step_now) {
      if (saved_guest_pause_ == 0u && guest_pause_now != 0u) {
        out.write_pause = true;
        out.pause_value = 0u;
      }
    } else {
      if (saved_guest_pause_ == 0u && guest_pause_now != 0u) {
        out.write_pause = true;
        out.pause_value = 0u;
      }
      pause_written_ = false;
      saved_guest_pause_ = 0u;
    }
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
