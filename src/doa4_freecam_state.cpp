#include "doa4_freecam_state.h"

#include <algorithm>
#include <cmath>

namespace doa4::freecam {

namespace {

constexpr uint8_t kSceneReplay = 1u;
constexpr uint8_t kSceneFight = 4u;
constexpr uint8_t kFightStateSpectate = 6u;
constexpr uint32_t kSpectatorStreamActive = 5u;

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

void PadExitReleaseGuard::ArmAll() {
  for (Slot& s : slots_) {
    s = Slot{};
    s.armed = true;
  }
}

void PadExitReleaseGuard::ClearSlot(uint32_t user) {
  if (user < kPadSlotCount) slots_[user] = Slot{};
}

void PadExitReleaseGuard::ClearAll() {
  slots_.fill(Slot{});
}

bool PadExitReleaseGuard::ShouldZeroPad(uint32_t user, uint16_t buttons, uint8_t lt, uint8_t rt,
                                        uint32_t frame) {
  if (user >= kPadSlotCount) return false;
  Slot& s = slots_[user];
  if (!s.armed) return false;
  if (s.has_frame && s.last_frame == frame) {
    return s.last_zeroed;
  }

  const bool held = buttons != 0u || lt > kExitReleaseTriggerThreshold ||
                    rt > kExitReleaseTriggerThreshold;
  s.has_frame = true;
  s.last_frame = frame;
  if (!held || s.frames_held >= kExitReleaseMaxFrames) {
    s.armed = false;
    s.last_zeroed = false;
    return false;
  }
  ++s.frames_held;
  s.last_zeroed = true;
  return true;
}

FreeCamHoldTransition FreeCamHoldSync::OnHotkeyToggle(bool active_now) {
  FreeCamHoldTransition out{};
  out.publish_hold = true;
  if (was_active_ && !active_now) {
    out.exited_flying = true;
    out.hold_keys_down = true;
    out.release_mouse_lock = true;
  } else if (!active_now) {
    out.release_mouse_lock = true;
  }
  was_active_ = active_now;
  return out;
}

FreeCamHoldTransition FreeCamHoldSync::OnPadTick(bool active_now, bool exit_hold_changed) {
  FreeCamHoldTransition out{};
  if (active_now != was_active_) {
    if (was_active_ && !active_now) {
      out.exited_flying = true;
      out.hold_keys_down = true;
      out.release_mouse_lock = true;
    }
    was_active_ = active_now;
    out.publish_hold = true;
  } else if (exit_hold_changed) {
    out.publish_hold = true;
  }
  return out;
}

void PadToggleChordFilter::ClearSlot(uint32_t user) {
  if (user < kPadSlotCount) slots_[user] = Slot{};
}

void PadToggleChordFilter::ClearAll() {
  slots_.fill(Slot{});
}

PadChordFilterResult PadToggleChordFilter::Filter(uint32_t user, uint16_t buttons, uint32_t frame,
                                                  bool eligible, bool toggle_armed) {
  if (user >= kPadSlotCount) {
    return PadChordFilterResult{buttons, false, false};
  }
  Slot& s = slots_[user];
  if (s.has_frame && s.last_frame == frame) {
    return PadChordFilterResult{s.last_result.buttons, false, s.last_result.zero_pad};
  }

  auto Finish = [&](PadChordFilterResult res) {
    s.has_frame = true;
    s.last_frame = frame;
    s.prev_raw = buttons;
    s.last_result = res;
    return res;
  };

  if (!eligible) {
    s.pending_bit = 0u;
    s.pending_frames = 0u;
    s.swallow_until_release = false;
    return Finish(PadChordFilterResult{buttons, false, false});
  }

  const uint16_t chord_bits = uint16_t(buttons & kPadL3R3Mask);

  if (s.swallow_until_release) {
    if (chord_bits == 0u) {
      s.swallow_until_release = false;
    } else {
      return Finish(PadChordFilterResult{uint16_t(buttons & ~kPadL3R3Mask), false, false});
    }
  }

  if (chord_bits == kPadL3R3Mask) {
    s.pending_bit = 0u;
    s.pending_frames = 0u;
    if (toggle_armed) {
      s.swallow_until_release = true;
      return Finish(PadChordFilterResult{0u, true, true});
    }
    return Finish(PadChordFilterResult{uint16_t(buttons & ~kPadL3R3Mask), false, false});
  }

  if (s.pending_bit != 0u) {
    if ((buttons & s.pending_bit) != 0u) {
      ++s.pending_frames;
      if (s.pending_frames <= kL3R3ChordGraceFrames) {
        return Finish(PadChordFilterResult{uint16_t(buttons & ~s.pending_bit), false, false});
      }
      s.pending_bit = 0u;
      s.pending_frames = 0u;
      return Finish(PadChordFilterResult{buttons, false, false});
    }
    const uint16_t flush_bit = s.pending_bit;
    s.pending_bit = 0u;
    s.pending_frames = 0u;
    const uint16_t other_bit = uint16_t(kPadL3R3Mask ^ flush_bit);
    if (toggle_armed && (buttons & other_bit) != 0u && (s.prev_raw & other_bit) == 0u) {
      s.pending_bit = other_bit;
      s.pending_frames = 1u;
    }
    const uint16_t out = uint16_t((buttons & ~s.pending_bit) | flush_bit);
    return Finish(PadChordFilterResult{out, false, false});
  }

  const uint16_t newly_pressed = uint16_t(chord_bits & ~(s.prev_raw & kPadL3R3Mask));
  if (toggle_armed && newly_pressed != 0u) {
    s.pending_bit = newly_pressed;
    s.pending_frames = 1u;
    return Finish(PadChordFilterResult{uint16_t(buttons & ~s.pending_bit), false, false});
  }

  return Finish(PadChordFilterResult{buttons, false, false});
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

ScenePolicy SceneFreeCamPolicy(const SceneSnapshot& s) {
  if (s.np_active || s.session_locked || !s.any_view_active) return ScenePolicy::kBlocked;
  if (s.retail_online == 0u) {
    if (s.scene_state == kSceneFight || s.scene_state == kSceneReplay || s.replay_flag != 0u) {
      return ScenePolicy::kOfflineFull;
    }
    return ScenePolicy::kBlocked;
  }
  if (!s.rpo_rollback_active && s.scene_state == kSceneFight &&
      s.fight_state == kFightStateSpectate && s.spectator_stream_state == kSpectatorStreamActive &&
      s.leader_state == -1) {
    return ScenePolicy::kOnlineSpectator;
  }
  return ScenePolicy::kBlocked;
}

bool SceneAllowsFreeCam(const SceneSnapshot& s) {
  return SceneFreeCamPolicy(s) != ScenePolicy::kBlocked;
}

bool ShouldHideGameHudNow(bool hide_game_hud, uint8_t pause_menu_active) {
  return hide_game_hud && pause_menu_active == 0u;
}

bool ShouldQueryOnlineLeaderState(uint8_t scene_state, uint8_t fight_state,
                                  uint32_t retail_online, uint32_t spectator_stream_state,
                                  bool np_active, bool rpo_rollback_active,
                                  uint32_t online_mgr_ptr) {
  if (np_active || rpo_rollback_active) return false;
  if (online_mgr_ptr < 0x00010000u || online_mgr_ptr >= 0xFFFFF000u) return false;
  return scene_state == kSceneFight && fight_state == kFightStateSpectate &&
         retail_online != 0u && spectator_stream_state == kSpectatorStreamActive;
}

bool ShouldShowFreeCamHudOverlay(bool active, bool hud_visible, bool menu_open, bool chat_typing) {
  return active && hud_visible && !menu_open && !chat_typing;
}

bool SessionState::TryEnter(const SceneSnapshot& s, bool feature_enabled, int pad_slot, InputDevice dev,
                            bool pause_on_enter) {
  const ScenePolicy policy = SceneFreeCamPolicy(s);
  if (!feature_enabled || policy == ScenePolicy::kBlocked) return false;
  const bool allow_time = (policy == ScenePolicy::kOfflineFull);
  const bool from_pinned = (mode_ == SessionMode::kPinned) && (time_controls_allowed_ == allow_time);
  mode_ = SessionMode::kFlying;
  time_controls_allowed_ = allow_time;
  exit_requested_ = false;
  pin_requested_ = false;
  paused_ = allow_time ? pause_on_enter : false;
  step_pending_ = false;
  pause_settle_frames_ = 0u;
  speed_ = SpeedTier::kNormal;
  hud_visible_ = true;
  if (!from_pinned) game_hud_hidden_ = false;
  pad_slot_ = std::clamp(pad_slot, 0, 3);
  last_device_ = dev;
  return true;
}

void SessionState::RequestPinAndPlay() {
  if (mode_ == SessionMode::kFlying && !exit_requested_) {
    pin_requested_ = true;
  }
}

void SessionState::RequestExit() {
  if (mode_ != SessionMode::kOff) {
    exit_requested_ = true;
    pin_requested_ = false;
  }
}

void SessionState::TogglePause() {
  if (mode_ != SessionMode::kFlying || !time_controls_allowed_) return;
  paused_ = !paused_;
  pause_settle_frames_ = 0u;
  if (!paused_) step_pending_ = false;
}

void SessionState::RequestStepFrame() {
  if (mode_ != SessionMode::kFlying || !time_controls_allowed_ || !paused_) return;
  step_pending_ = true;
}

void SessionState::StepSpeed(int delta) {
  if (mode_ != SessionMode::kFlying || !time_controls_allowed_ || delta == 0) return;
  const int next = std::clamp(int(speed_) + delta, int(SpeedTier::kQuarter), int(SpeedTier::kDouble));
  speed_ = static_cast<SpeedTier>(next);
}

void SessionState::ToggleHud() {
  if (mode_ != SessionMode::kFlying) return;
  hud_visible_ = !hud_visible_;
}

void SessionState::ToggleGameHud() {
  if (mode_ != SessionMode::kFlying) return;
  game_hud_hidden_ = !game_hud_hidden_;
}

void SessionState::SetMenuSuspended(bool suspended) {
  menu_suspended_ = suspended;
}

void SessionState::SetChatSuspended(bool suspended) {
  chat_suspended_ = suspended;
}

void SessionState::NoteDevice(InputDevice dev) {
  last_device_ = dev;
}

FrameActions SessionState::StepFrame(const SceneSnapshot& s, bool feature_enabled,
                                     uint8_t guest_pause_now, float guest_time_scale_now,
                                     bool fighter_moved_now) {
  FrameActions out{};

  auto RestorePauseAndSpeed = [&]() {
    if (pause_written_ && saved_guest_pause_ == 0u && guest_pause_now != 0u) {
      out.write_pause = true;
      out.pause_value = 0u;
    }
    if (time_scale_modified_ && FloatDiffers(guest_time_scale_now, 1.0f)) {
      out.write_time_scale = true;
      out.time_scale = 1.0f;
    }
    out.double_step = false;
    out.freeze_timers = false;
    out.audio_paused = false;
    out.step_frame_now = false;
    pause_written_ = false;
    saved_guest_pause_ = 0u;
    pause_settle_frames_ = 0u;
    time_scale_modified_ = false;
  };

  const ScenePolicy policy = SceneFreeCamPolicy(s);
  const bool was_pinned = (mode_ == SessionMode::kPinned);
  const bool was_time_allowed = time_controls_allowed_;
  const bool policy_mismatch = (policy == ScenePolicy::kOfflineFull) != time_controls_allowed_;
  const bool must_exit = mode_ != SessionMode::kOff &&
                         (exit_requested_ || !feature_enabled || policy == ScenePolicy::kBlocked ||
                          policy_mismatch);
  if (must_exit) {
    mode_ = SessionMode::kOff;
    exit_requested_ = false;
    pin_requested_ = false;
    time_controls_allowed_ = true;
    paused_ = false;
    step_pending_ = false;
    pause_settle_frames_ = 0u;
    speed_ = SpeedTier::kNormal;
    game_hud_hidden_ = false;
    hud_visible_ = true;
  }

  if (mode_ == SessionMode::kOff) {
    if (was_override_ || must_exit) {
      out.exited_now = true;
      out.exited_from_pinned = was_pinned;
      if (!was_pinned && was_time_allowed) {
        RestorePauseAndSpeed();
      } else {
        pause_written_ = false;
        saved_guest_pause_ = 0u;
        pause_settle_frames_ = 0u;
        time_scale_modified_ = false;
      }
      out.hide_game_hud = false;
      was_override_ = false;
    }
    return out;
  }

  if (mode_ == SessionMode::kFlying && pin_requested_) {
    mode_ = SessionMode::kPinned;
    pin_requested_ = false;
    paused_ = false;
    step_pending_ = false;
    pause_settle_frames_ = 0u;
    speed_ = SpeedTier::kNormal;
    hud_visible_ = true;
    was_override_ = true;
    if (time_controls_allowed_) {
      RestorePauseAndSpeed();
    } else {
      pause_written_ = false;
      saved_guest_pause_ = 0u;
      pause_settle_frames_ = 0u;
      time_scale_modified_ = false;
    }
    out.active = false;
    out.camera_override = true;
    out.pinned = true;
    out.pinned_now = true;
    out.hide_game_hud = game_hud_hidden_;
    return out;
  }

  if (mode_ == SessionMode::kPinned) {
    was_override_ = true;
    out.active = false;
    out.camera_override = true;
    out.pinned = true;
    out.hide_game_hud = game_hud_hidden_;
    return out;
  }

  was_override_ = true;
  out.active = true;
  out.camera_override = true;
  out.hide_game_hud = game_hud_hidden_;

  if (!time_controls_allowed_) {
    return out;
  }

  // Pause, 1-frame step, and fighter-teleport settle frame.
  // DOA4 only clears g_fight_FighterRecords[0..1].movedFlag (0x83033B63 / 0x83033BFF) in
  // scene_PerFrameSyncSettingsPadsAndSaveManager (0x82402FC8) when 0x82FCCC3F == 0. Freezing
  // immediately while movedFlag is 1 traps model_UpdateFighterModelsEffectsAndCloth (0x8234F030)
  // re-setting |= 0x7B every paused frame, leaving SpringPoints double buffers out of sync
  // (vibrating gi/clothes) and re-running phys_ResetSwingChainPart every frame.
  bool want_paused_this_tick = paused_;
  bool step_now = false;
  bool settle_now = false;
  if (paused_ && step_pending_) {
    want_paused_this_tick = false;
    step_pending_ = false;
    step_now = true;
    pause_settle_frames_ = 0u;
  } else if (want_paused_this_tick && fighter_moved_now) {
    const bool freecam_owns_pause =
        (!pause_written_ && guest_pause_now == 0u) || (pause_written_ && saved_guest_pause_ == 0u);
    if (freecam_owns_pause && pause_settle_frames_ < kMaxPauseSettleFrames) {
      want_paused_this_tick = false;
      settle_now = true;
      ++pause_settle_frames_;
    }
  } else if (!fighter_moved_now || !paused_) {
    pause_settle_frames_ = 0u;
  }
  out.freeze_timers = want_paused_this_tick;
  out.audio_paused = paused_ && (!settle_now || pause_written_);
  out.step_frame_now = step_now || (settle_now && pause_written_);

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
    if (step_now || settle_now) {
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

void ClothWriteCoordinator::Reset() {
  for (auto& c : paused_cache_) c = PausedCache{};
  deferred_entry_count_ = 0u;
  for (auto& p : pending_steps_) p.store(0, std::memory_order_relaxed);
}

PausedClothWriteAction ClothWriteCoordinator::PlanPausedSlot(size_t slot, bool paused,
                                                             const ClothSlotSnapshot& snap) {
  if (slot >= kClothSlotCount) return PausedClothWriteAction::kDeferToGame;
  PausedCache& c = paused_cache_[slot];
  if (!paused || snap.multi_cloth == 0u || snap.cloth_count <= 0 ||
      snap.do_reset != 0u || snap.do_step != 0u) {
    c = PausedCache{};
    return PausedClothWriteAction::kDeferToGame;
  }
  if (snap.do_write_vb == 0u) {
    return PausedClothWriteAction::kDeferToGame;
  }
  const uint8_t bit = static_cast<uint8_t>(1u << (snap.parity & 1u));
  if (c.valid && c.multi_cloth == snap.multi_cloth && c.model_object == snap.model_object &&
      c.cloth_count == snap.cloth_count && c.input_hash == snap.input_hash) {
    if ((c.clean_parity_mask & bit) != 0u) {
      return PausedClothWriteAction::kSkipClean;
    }
    c.clean_parity_mask |= bit;
    return PausedClothWriteAction::kWriteSyncNow;
  }
  c.valid = true;
  c.clean_parity_mask = bit;
  c.multi_cloth = snap.multi_cloth;
  c.model_object = snap.model_object;
  c.cloth_count = snap.cloth_count;
  c.input_hash = snap.input_hash;
  return PausedClothWriteAction::kWriteSyncNow;
}

uint32_t ClothWriteCoordinator::BeginLiveFrame(const QueuedClothJobRef* jobs, size_t count) {
  deferred_entry_count_ = 0u;
  for (auto& p : pending_steps_) p.store(0, std::memory_order_relaxed);
  if (!jobs || count == 0u) return 0u;

  const size_t n = std::min(count, kClothJobQueueCapacity);
  std::array<int, kClothSlotCount> step_counts{};
  std::array<int, kClothSlotCount> step_write_counts{};
  for (size_t i = 0; i < n; ++i) {
    const int32_t s = jobs[i].slot;
    if (s < 0 || s >= static_cast<int32_t>(kClothSlotCount)) continue;
    if (jobs[i].has_step) {
      ++step_counts[static_cast<size_t>(s)];
      if (jobs[i].has_write_vb) ++step_write_counts[static_cast<size_t>(s)];
    }
  }

  uint32_t defer_mask = 0u;
  for (size_t s = 0; s < kClothSlotCount; ++s) {
    if (step_write_counts[s] >= 2 && step_counts[s] == step_write_counts[s]) {
      defer_mask |= (1u << s);
      pending_steps_[s].store(step_counts[s], std::memory_order_release);
    }
  }
  if (defer_mask == 0u) return 0u;

  for (size_t i = 0; i < n; ++i) {
    const int32_t s = jobs[i].slot;
    if (s < 0 || s >= static_cast<int32_t>(kClothSlotCount)) continue;
    if ((defer_mask & (1u << s)) == 0u) continue;
    if (jobs[i].has_step && jobs[i].cloth_ptr != 0u &&
        deferred_entry_count_ < kClothJobQueueCapacity) {
      deferred_entries_[deferred_entry_count_++] = DeferredEntry{jobs[i].cloth_ptr, s};
    }
  }
  return defer_mask;
}

int ClothWriteCoordinator::OnWorkerClothStepped(uint32_t cloth_ptr) {
  if (cloth_ptr == 0u || deferred_entry_count_ == 0u) return -1;
  for (size_t i = 0; i < deferred_entry_count_; ++i) {
    if (deferred_entries_[i].cloth_ptr != cloth_ptr) continue;
    const int32_t s = deferred_entries_[i].slot;
    if (s < 0 || s >= static_cast<int32_t>(kClothSlotCount)) return -1;
    const int prev = pending_steps_[static_cast<size_t>(s)].fetch_sub(1, std::memory_order_acq_rel);
    if (prev == 1) return s;
    if (prev <= 0) {
      pending_steps_[static_cast<size_t>(s)].fetch_add(1, std::memory_order_relaxed);
    }
    return -1;
  }
  return -1;
}

}  // namespace doa4::freecam
