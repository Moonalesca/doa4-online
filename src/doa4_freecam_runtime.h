// Runtime Free Camera controller and guest hook bridge.
//
// Connects the pure camera math (doa4_freecam.h), pause/speed/scene state
// machine (doa4_freecam_state.h), and remappable bindings (doa4_freecam_binds.h)
// to DOA4's guest hooks (sub_8231A4D8, sub_823886D8, sub_824F4498, sub_824F31E8)
// and DeadOrAlive4App's UI/input thread.
#pragma once

#include <cstdint>
#include <functional>
#include <string_view>

#include "doa4_freecam_binds.h"
#include "doa4_freecam_state.h"

struct PPCContext;

namespace doa4::freecam::runtime {

struct LiveHudSnapshot {
  bool active = false;
  bool hud_visible = false;
  bool time_controls_allowed = true;
  bool paused = false;
  bool game_hud_hidden = false;
  SpeedTier speed = SpeedTier::kNormal;
  float fov_deg = 0.0f;
  float roll_deg = 0.0f;
  InputDevice last_device = InputDevice::kController;
};

void SetPhotoCallback(std::function<void()> cb);
void SetSessionLocked(bool locked);
void SetWindowFocused(bool focused);
void SetMenuSuspended(bool suspended);
void SetChatSuspended(bool suspended);
void ReloadSettingsFromCvars();

bool FeatureEnabled();
bool ToggleFromHotkey();

void FeedPadSample(int slot, uint16_t buttons, uint8_t lt, uint8_t rt,
                   int16_t lx, int16_t ly, int16_t rx, int16_t ry, bool has_focus);
void ClearPadSample(int slot, bool disconnected);
// Called from sub_82792040 (src/net/np_session.cpp) on guest pad reads.
// Evaluates Free Camera pad toggle synchronously (with L3+R3 chord grace window) so
// Sparring's R3 position reset / L3 toggle never leaks into DOA4 before Free Camera opens.
void FilterGuestPadInput(uint32_t user, uint8_t* gamepad_be12, uint32_t frame);
bool HandleKeyEvent(std::string_view key_name, bool down, bool repeat);
bool HandleMouseDrag(float dx, float dy, bool rmb_down);

bool Active();
bool Pinned();
bool CameraOverride();
// Consumes a 1-frame unlocked-FPS discontinuity armed when a pinned camera clears outside Flying
// mode (e.g. disabling Free Camera in the Esc menu) so GPU extrapolation never blends across a snap.
bool TakeCameraDiscontinuity();
int DrivingPadSlot();
LiveHudSnapshot GetHudSnapshot();
PadBindTable GetPadBinds();
KeyBindTable GetKeyBinds();

// Called from sub_824F4498 (src/net/np_session.cpp) once per rendered frame.
void OnFrameHead(PPCContext& ctx, uint8_t* base);

// Snapshot of transient fiber holds applied around __imp__sub_824F31E8.
struct FiberPassState {
  uint32_t held_mask = 0u;
  uint8_t pre_hold_prio[kFiberTaskSlotCount]{};
};

// Called around __imp__sub_824F31E8 (src/retail/rpo_match_hooks.cpp) to transiently hold
// fight/cutscene fiber slots while paused without mutating DOA4's hold-priority table.
FiberPassState BeginFiberSchedulerPass(uint8_t* base);
void EndFiberSchedulerPass(uint8_t* base, const FiberPassState& pass);

// Called from sub_824F31E8 (src/retail/rpo_match_hooks.cpp) for 2x speed cadence.
bool ShouldDoubleStep();

// Called from sub_8251B2D8 / sub_823E8378 while Free Camera is paused to freeze
// the round countdown timer and round-end/transition wait loops.
bool ShouldFreezeTimers();

void Shutdown();

}  // namespace doa4::freecam::runtime
