// Pure Free Camera pause, single-frame step, time-speed, HUD, and scene
// eligibility state machine (no SDK, no ImGui); host-tested by
// tests/host/freecam_state_host_test.cpp.
#pragma once

#include <cstddef>
#include <cstdint>

namespace doa4::freecam {

inline constexpr size_t kFiberTaskSlotCount = 24u;
inline constexpr uint32_t kFiberFlagActive = 0x1u;
inline constexpr uint32_t kFiberFlagHeld = 0x2u;
inline constexpr uint8_t kFiberHoldPrioNone = 0xFFu;
inline constexpr size_t kBgmSourceSlotCount = 3u;

// Bitmask of fiber task table slots (0x83100F28) to transiently hold while Free Camera is paused.
// Always matches DOA4's native pause list (0x82C65CA0: {2,3,5,6,7,8,9,10} = fight state machine,
// cutscene script VM, round judgement, AI/stage, fighter step, airborne/fall physics, animation/root
// motion, hit spheres), plus slot 1 (flow_StepStateMachine) in attract/demo mode (scene_state == 1).
// Never holds slot 0 (game_SessionMainTask) or slot 11 (cam_UpdateAllViews / Free Camera).
uint32_t PauseHoldSlotMask(uint8_t scene_state);

// Sets kFiberFlagHeld on active, currently unheld slots in target_mask; returns bitmask of slots held.
uint32_t ApplyTransientFiberHold(uint32_t flags[kFiberTaskSlotCount], uint32_t target_mask);

// Clears kFiberFlagHeld on slots in held_mask unless the guest newly held the slot during the pass
// (post_hold_prio[slot] != kFiberHoldPrioNone && post_hold_prio[slot] != pre_hold_prio[slot]) or
// deactivated the slot. Comparing against pre_hold_prio avoids mistaking a stale non-0xFF priority
// left on an inactive slot by an earlier fiber_HoldTasks call for a new guest hold.
void RestoreTransientFiberHold(uint32_t flags[kFiberTaskSlotCount],
                               const uint8_t pre_hold_prio[kFiberTaskSlotCount],
                               const uint8_t post_hold_prio[kFiberTaskSlotCount],
                               uint32_t held_mask);

// Returns true when an unguarded per-frame emitter spawner (such as Stage 0x1A's
// scene 24 frame 2211 Hayate teleport spawn in sub_825AB130, which omits the
// DAT_83101f3b == 0 check present in sibling scenes 27/28) must be suppressed
// because fx_UpdateEffectNodeLists is paused and new nodes would accumulate in
// liveNodes until g_gfx_FrameArena overflows (std::bad_alloc 0xE06D7363).
bool ShouldSuppressPausedFxSpawn(bool freeze_timers, uint8_t stage_pause_byte);

// Tracks paused PPC timebase ticks per BGM stream source slot (0..2) so cutscene wait-on-audio
// synchronization (snd_GetElapsedTimeOfActiveSource, 0x82778868) does not jump ahead after unpausing.
class StreamClockCompensator {
 public:
  void Reset();
  void OnPauseBegin(uint64_t now_tb);
  void OnStepOneFrame(uint64_t frame_ticks);
  void OnPauseEnd(uint64_t now_tb, const uint64_t active_start_times[kBgmSourceSlotCount],
                  const bool active_mask[kBgmSourceSlotCount]);
  uint64_t AdjustElapsed(size_t slot, uint64_t start_time, uint64_t raw_elapsed, uint64_t now_tb);
  bool paused() const { return paused_; }

 private:
  struct Slot {
    bool valid = false;
    uint64_t start_time = 0;
    uint64_t accumulated = 0;
  };
  Slot slots_[kBgmSourceSlotCount]{};
  bool paused_ = false;
  uint64_t pause_start_tb_ = 0;
};

enum class SpeedTier : uint8_t {
  kQuarter = 0,  // 0.25x (via 0x830B8CBC)
  kHalf = 1,     // 0.50x (via 0x830B8CBC)
  kNormal = 2,   // 1x
  kDouble = 3,   // 2x (via double fiber-scheduler step)
};

float SpeedScale(SpeedTier t);
const char* SpeedLabel(SpeedTier t);

enum class InputDevice : uint8_t {
  kController = 0,
  kKeyboard = 1,
};

struct SceneSnapshot {
  uint8_t scene_state = 0;    // 0x830AD1B2 (4 = fight/training/victory, 1 = replay)
  uint8_t replay_flag = 0;    // 0x83036A30
  uint32_t retail_online = 0; // 0x8310B784
  bool np_active = false;     // doa4::np::Active()
  bool session_locked = false;
  bool any_view_active = false;
};

// Eligible offline 3D scene with an active camera view and no online session.
bool SceneAllowsFreeCam(const SceneSnapshot& s);

struct FrameActions {
  bool active = false;
  bool write_pause = false;
  uint8_t pause_value = 0;
  bool freeze_timers = false;
  bool audio_paused = false;
  bool step_frame_now = false;
  bool write_time_scale = false;
  float time_scale = 1.0f;
  bool double_step = false;
  bool hide_game_hud = false;
  bool exited_now = false;
};

class SessionState {
 public:
  bool TryEnter(const SceneSnapshot& s, bool feature_enabled, int pad_slot, InputDevice dev,
                bool pause_on_enter = false);
  void RequestExit();
  void TogglePause();
  void RequestStepFrame();
  void StepSpeed(int delta);
  void ToggleHud();
  void ToggleGameHud();
  void SetMenuSuspended(bool suspended);
  void NoteDevice(InputDevice dev);

  FrameActions StepFrame(const SceneSnapshot& s, bool feature_enabled,
                         uint8_t guest_pause_now, float guest_time_scale_now);

  bool active() const { return active_; }
  bool paused() const { return paused_; }
  SpeedTier speed() const { return speed_; }
  bool hud_visible() const { return hud_visible_; }
  bool game_hud_hidden() const { return game_hud_hidden_; }
  bool menu_suspended() const { return menu_suspended_; }
  int pad_slot() const { return pad_slot_; }
  InputDevice last_device() const { return last_device_; }

 private:
  bool active_ = false;
  bool was_active_ = false;
  bool exit_requested_ = false;
  bool paused_ = false;
  bool step_pending_ = false;
  bool pause_written_ = false;
  uint8_t saved_guest_pause_ = 0u;
  bool time_scale_modified_ = false;
  SpeedTier speed_ = SpeedTier::kNormal;
  bool hud_visible_ = true;
  bool game_hud_hidden_ = false;
  bool menu_suspended_ = false;
  int pad_slot_ = 0;
  InputDevice last_device_ = InputDevice::kController;
};

}  // namespace doa4::freecam
