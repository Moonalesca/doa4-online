// Pure Free Camera pause, single-frame step, time-speed, HUD, and scene
// eligibility state machine (no SDK, no ImGui); host-tested by
// tests/host/freecam_state_host_test.cpp.
#pragma once

#include <cstdint>

namespace doa4::freecam {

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
  bool time_scale_modified_ = false;
  SpeedTier speed_ = SpeedTier::kNormal;
  bool hud_visible_ = true;
  bool game_hud_hidden_ = false;
  bool menu_suspended_ = false;
  int pad_slot_ = 0;
  InputDevice last_device_ = InputDevice::kController;
};

}  // namespace doa4::freecam
