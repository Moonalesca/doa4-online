// Pure Free Camera controller/keyboard binding model, TOML string
// serialization, pad token evaluation, and HUD view formatter (no SDK, no
// ImGui); host-tested by tests/host/freecam_binds_host_test.cpp.
#pragma once

#include <array>
#include <cstddef>
#include <cstdint>
#include <string>
#include <string_view>
#include <vector>

#include "doa4_freecam_state.h"

namespace doa4::freecam {

enum class PadAction : uint8_t {
  kToggleFreeCam = 0,
  kMoveDown,
  kMoveUp,
  kRollLeft,
  kRollRight,
  kZoomIn,
  kZoomOut,
  kBoost,
  kPhoto,
  kPause,
  kStepFrame,
  kSpeedDown,
  kSpeedUp,
  kToggleHud,
  kToggleGameHud,
  kResetCam,
  kPinCam,
  kCount
};

enum class KeyAction : uint8_t {
  kMoveForward = 0,
  kMoveBack,
  kMoveLeft,
  kMoveRight,
  kMoveDown,
  kMoveUp,
  kLookUp,
  kLookDown,
  kLookLeft,
  kLookRight,
  kRollLeft,
  kRollRight,
  kZoomIn,
  kZoomOut,
  kBoost,
  kPause,
  kStepFrame,
  kSpeedDown,
  kSpeedUp,
  kToggleHud,
  kToggleGameHud,
  kResetCam,
  kPinCam,
  kCount
};

enum class PadToken : uint8_t {
  kNone = 0,
  kA,
  kB,
  kX,
  kY,
  kLB,
  kRB,
  kLT,
  kRT,
  kBack,
  kStart,
  kL3,
  kR3,
  kDpadUp,
  kDpadDown,
  kDpadLeft,
  kDpadRight,
  kL3R3Chord,
};

struct PadBindTable {
  std::array<PadToken, size_t(PadAction::kCount)> bind{};
};

struct KeyBindTable {
  std::array<std::string, size_t(KeyAction::kCount)> bind{};
};

PadBindTable DefaultPadBinds();
KeyBindTable DefaultKeyBinds();

const char* PadActionLabel(PadAction a);
const char* KeyActionLabel(KeyAction a);
const char* PadTokenLabel(PadToken t);

std::string SerializePadBinds(const PadBindTable& t);
PadBindTable ParsePadBinds(std::string_view text);
void AssignPadBind(PadBindTable* t, PadAction action, PadToken token);

std::string SerializeKeyBinds(const KeyBindTable& t);
KeyBindTable ParseKeyBinds(std::string_view text);
bool AssignKeyBind(KeyBindTable* t, KeyAction action, std::string_view key);

float EvalPadTokenAnalog(PadToken t, uint16_t buttons, uint8_t lt, uint8_t rt);
bool EvalPadTokenDigital(PadToken t, uint16_t buttons, uint8_t lt, uint8_t rt);

struct HudRow {
  std::string control;
  std::string action;
};

struct HudView {
  std::string status_line;
  std::vector<HudRow> rows;
};

HudView BuildHudView(InputDevice dev, const PadBindTable& pad, const KeyBindTable& keys,
                     std::string_view global_toggle_key, std::string_view global_photo_key,
                     bool paused, SpeedTier speed, float fov_deg, float roll_deg,
                     bool game_hud_hidden, bool time_controls_allowed = true);

}  // namespace doa4::freecam
