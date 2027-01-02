#include "doa4_freecam_binds.h"

#include <algorithm>
#include <cmath>
#include <cstdio>

namespace doa4::freecam {

namespace {

constexpr uint16_t kXInputDpadUp = 0x0001u;
constexpr uint16_t kXInputDpadDown = 0x0002u;
constexpr uint16_t kXInputDpadLeft = 0x0004u;
constexpr uint16_t kXInputDpadRight = 0x0008u;
constexpr uint16_t kXInputStart = 0x0010u;
constexpr uint16_t kXInputBack = 0x0020u;
constexpr uint16_t kXInputL3 = 0x0040u;
constexpr uint16_t kXInputR3 = 0x0080u;
constexpr uint16_t kXInputLB = 0x0100u;
constexpr uint16_t kXInputRB = 0x0200u;
constexpr uint16_t kXInputA = 0x1000u;
constexpr uint16_t kXInputB = 0x2000u;
constexpr uint16_t kXInputX = 0x4000u;
constexpr uint16_t kXInputY = 0x8000u;
constexpr uint8_t kTriggerDigitalThreshold = 30u;

struct PadActionMeta {
  const char* id;
  const char* label;
  PadToken def;
};

constexpr std::array<PadActionMeta, size_t(PadAction::kCount)> kPadActions = {{
    {"toggle",     "Toggle Free Camera",     PadToken::kL3R3Chord},
    {"down",       "Move Down",              PadToken::kLB},
    {"up",         "Move Up",                PadToken::kRB},
    {"roll_l",     "Roll Left",              PadToken::kLT},
    {"roll_r",     "Roll Right",             PadToken::kRT},
    {"zoom_in",    "Zoom In (FOV)",          PadToken::kDpadUp},
    {"zoom_out",   "Zoom Out (FOV)",         PadToken::kDpadDown},
    {"boost",      "Move Faster (hold)",     PadToken::kA},
    {"photo",      "Take Photo",             PadToken::kX},
    {"pause",      "Pause / Resume Game",    PadToken::kStart},
    {"step",       "Step +1 Frame",          PadToken::kY},
    {"speed_down", "Slower Speed",           PadToken::kDpadLeft},
    {"speed_up",   "Faster Speed",           PadToken::kDpadRight},
    {"hud",        "Toggle Controls HUD",    PadToken::kB},
    {"game_hud",   "Hide / Show Game HUD",   PadToken::kL3},
    {"reset",      "Reset Camera View",      PadToken::kR3},
    {"pin_cam",    "Set Camera & Play",      PadToken::kBack},
}};

struct KeyActionMeta {
  const char* id;
  const char* label;
  const char* def;
};

constexpr std::array<KeyActionMeta, size_t(KeyAction::kCount)> kKeyActions = {{
    {"forward",    "Move Forward",           "W"},
    {"back",       "Move Back",              "S"},
    {"left",       "Move Left",              "A"},
    {"right",      "Move Right",             "D"},
    {"down",       "Move Down",              "Q"},
    {"up",         "Move Up",                "E"},
    {"look_up",    "Look Up",                "Up"},
    {"look_down",  "Look Down",              "Down"},
    {"look_left",  "Look Left",              "Left"},
    {"look_right", "Look Right",             "Right"},
    {"roll_l",     "Roll Left",              "LBracket"},
    {"roll_r",     "Roll Right",             "RBracket"},
    {"zoom_in",    "Zoom In (FOV)",          "Z"},
    {"zoom_out",   "Zoom Out (FOV)",         "X"},
    {"boost",      "Move Faster (hold)",     "Shift"},
    {"pause",      "Pause / Resume Game",    "P"},
    {"step",       "Step +1 Frame",          "Period"},
    {"speed_down", "Slower Speed",           "Minus"},
    {"speed_up",   "Faster Speed",           "Plus"},
    {"hud",        "Toggle Controls HUD",    "H"},
    {"game_hud",   "Hide / Show Game HUD",   "U"},
    {"reset",      "Reset Camera View",      "R"},
    {"pin_cam",    "Set Camera & Play",      "L"},
}};

struct PadTokenMeta {
  PadToken tok;
  const char* id;
  const char* label;
};

constexpr std::array<PadTokenMeta, 18> kPadTokens = {{
    {PadToken::kNone,      "none",       "(none)"},
    {PadToken::kA,         "A",          "A"},
    {PadToken::kB,         "B",          "B"},
    {PadToken::kX,         "X",          "X"},
    {PadToken::kY,         "Y",          "Y"},
    {PadToken::kLB,        "LB",         "LB"},
    {PadToken::kRB,        "RB",         "RB"},
    {PadToken::kLT,        "LT",         "LT"},
    {PadToken::kRT,        "RT",         "RT"},
    {PadToken::kBack,      "Back",       "Back"},
    {PadToken::kStart,     "Start",      "Start"},
    {PadToken::kL3,        "L3",         "L3"},
    {PadToken::kR3,        "R3",         "R3"},
    {PadToken::kDpadUp,    "DpadUp",     "D-Up"},
    {PadToken::kDpadDown,  "DpadDown",   "D-Down"},
    {PadToken::kDpadLeft,  "DpadLeft",   "D-Left"},
    {PadToken::kDpadRight, "DpadRight",  "D-Right"},
    {PadToken::kL3R3Chord, "L3+R3",      "L3+R3"},
}};

bool IsMouseName(std::string_view key) {
  return key == "LMB" || key == "RMB" || key == "MMB";
}

bool ValidKeyChars(std::string_view key) {
  for (char c : key) {
    if (c == ',' || c == '=' || c == '\r' || c == '\n' || c == ' ') return false;
  }
  return true;
}

const char* PadTokenId(PadToken t) {
  for (const auto& m : kPadTokens) {
    if (m.tok == t) return m.id;
  }
  return "none";
}

bool ParsePadTokenId(std::string_view id, PadToken* out) {
  if (id.empty()) {
    *out = PadToken::kNone;
    return true;
  }
  for (const auto& m : kPadTokens) {
    if (id == m.id) {
      *out = m.tok;
      return true;
    }
  }
  return false;
}

std::string_view CanonicalizeKeyName(std::string_view key) {
  if (key == "Equal") return "Plus";
  if (key == "LShift" || key == "RShift") return "Shift";
  return key;
}

std::string KeyLabel(std::string_view key) {
  if (key.empty()) return "(none)";
  if (key == "LBracket") return "[";
  if (key == "RBracket") return "]";
  if (key == "Period") return ".";
  if (key == "Minus") return "-";
  if (key == "Plus" || key == "Equal") return "=";
  if (key == "Shift" || key == "LShift" || key == "RShift") return "Shift";
  if (key == "Escape") return "Esc";
  return std::string(key);
}

std::string PairLabel(std::string_view a, std::string_view b) {
  return std::string(a) + " / " + std::string(b);
}

}  // namespace

PadBindTable DefaultPadBinds() {
  PadBindTable t{};
  for (size_t i = 0; i < kPadActions.size(); ++i) t.bind[i] = kPadActions[i].def;
  return t;
}

KeyBindTable DefaultKeyBinds() {
  KeyBindTable t{};
  for (size_t i = 0; i < kKeyActions.size(); ++i) t.bind[i] = kKeyActions[i].def;
  return t;
}

const char* PadActionLabel(PadAction a) {
  const size_t idx = size_t(a);
  return idx < kPadActions.size() ? kPadActions[idx].label : "";
}

const char* KeyActionLabel(KeyAction a) {
  const size_t idx = size_t(a);
  return idx < kKeyActions.size() ? kKeyActions[idx].label : "";
}

const char* PadTokenLabel(PadToken t) {
  for (const auto& m : kPadTokens) {
    if (m.tok == t) return m.label;
  }
  return "(none)";
}

std::string SerializePadBinds(const PadBindTable& t) {
  const PadBindTable def = DefaultPadBinds();
  std::string out;
  for (size_t i = 0; i < kPadActions.size(); ++i) {
    if (t.bind[i] == def.bind[i]) continue;
    if (!out.empty()) out.push_back(',');
    out += kPadActions[i].id;
    out.push_back('=');
    out += PadTokenId(t.bind[i]);
  }
  return out;
}

PadBindTable ParsePadBinds(std::string_view text) {
  PadBindTable t = DefaultPadBinds();
  size_t pos = 0;
  while (pos < text.size()) {
    size_t comma = text.find(',', pos);
    if (comma == std::string_view::npos) comma = text.size();
    const std::string_view item = text.substr(pos, comma - pos);
    pos = comma + 1;
    const size_t eq = item.find('=');
    if (eq == std::string_view::npos || eq == 0) continue;
    const std::string_view id = item.substr(0, eq);
    const std::string_view val = item.substr(eq + 1);
    PadToken tok = PadToken::kNone;
    if (!ParsePadTokenId(val, &tok)) continue;
    for (size_t i = 0; i < kPadActions.size(); ++i) {
      if (id == kPadActions[i].id) {
        if (tok != PadToken::kNone) {
          for (size_t j = 0; j < kPadActions.size(); ++j) {
            if (j != i && t.bind[j] == tok) t.bind[j] = PadToken::kNone;
          }
        }
        t.bind[i] = tok;
        break;
      }
    }
  }
  return t;
}

void AssignPadBind(PadBindTable* t, PadAction action, PadToken token) {
  if (!t) return;
  const size_t idx = size_t(action);
  if (idx >= kPadActions.size()) return;
  const PadToken prev = t->bind[idx];
  if (prev == token) return;
  if (token != PadToken::kNone) {
    for (size_t i = 0; i < kPadActions.size(); ++i) {
      if (i != idx && t->bind[i] == token) {
        t->bind[i] = prev;
      }
    }
  }
  t->bind[idx] = token;
}

std::string SerializeKeyBinds(const KeyBindTable& t) {
  const KeyBindTable def = DefaultKeyBinds();
  std::string out;
  for (size_t i = 0; i < kKeyActions.size(); ++i) {
    if (t.bind[i] == def.bind[i]) continue;
    if (!out.empty()) out.push_back(',');
    out += kKeyActions[i].id;
    out.push_back('=');
    out += t.bind[i];
  }
  return out;
}

KeyBindTable ParseKeyBinds(std::string_view text) {
  KeyBindTable t = DefaultKeyBinds();
  size_t pos = 0;
  while (pos < text.size()) {
    size_t comma = text.find(',', pos);
    if (comma == std::string_view::npos) comma = text.size();
    const std::string_view item = text.substr(pos, comma - pos);
    pos = comma + 1;
    const size_t eq = item.find('=');
    if (eq == std::string_view::npos || eq == 0) continue;
    const std::string_view id = item.substr(0, eq);
    const std::string_view val = item.substr(eq + 1);
    if (IsMouseName(val) || !ValidKeyChars(val)) continue;
    const std::string_view canon = CanonicalizeKeyName(val);
    for (size_t i = 0; i < kKeyActions.size(); ++i) {
      if (id == kKeyActions[i].id) {
        if (!canon.empty()) {
          for (size_t j = 0; j < kKeyActions.size(); ++j) {
            if (j != i && t.bind[j] == canon) t.bind[j].clear();
          }
        }
        t.bind[i] = std::string(canon);
        break;
      }
    }
  }
  return t;
}

bool AssignKeyBind(KeyBindTable* t, KeyAction action, std::string_view key) {
  if (!t) return false;
  const size_t idx = size_t(action);
  if (idx >= kKeyActions.size()) return false;
  if (IsMouseName(key) || !ValidKeyChars(key)) return false;
  const std::string_view canon = CanonicalizeKeyName(key);
  const std::string prev = t->bind[idx];
  if (prev == canon) return true;
  if (!canon.empty()) {
    for (size_t i = 0; i < kKeyActions.size(); ++i) {
      if (i != idx && t->bind[i] == canon) {
        t->bind[i] = prev;
      }
    }
  }
  t->bind[idx] = std::string(canon);
  return true;
}

float EvalPadTokenAnalog(PadToken t, uint16_t buttons, uint8_t lt, uint8_t rt) {
  if (t == PadToken::kLT) {
    const float v = float(lt) / 255.0f;
    return v <= 0.05f ? 0.0f : std::clamp((v - 0.05f) / 0.95f, 0.0f, 1.0f);
  }
  if (t == PadToken::kRT) {
    const float v = float(rt) / 255.0f;
    return v <= 0.05f ? 0.0f : std::clamp((v - 0.05f) / 0.95f, 0.0f, 1.0f);
  }
  return EvalPadTokenDigital(t, buttons, lt, rt) ? 1.0f : 0.0f;
}

bool EvalPadTokenDigital(PadToken t, uint16_t buttons, uint8_t lt, uint8_t rt) {
  switch (t) {
    case PadToken::kNone:      return false;
    case PadToken::kA:         return (buttons & kXInputA) != 0;
    case PadToken::kB:         return (buttons & kXInputB) != 0;
    case PadToken::kX:         return (buttons & kXInputX) != 0;
    case PadToken::kY:         return (buttons & kXInputY) != 0;
    case PadToken::kLB:        return (buttons & kXInputLB) != 0;
    case PadToken::kRB:        return (buttons & kXInputRB) != 0;
    case PadToken::kLT:        return lt > kTriggerDigitalThreshold;
    case PadToken::kRT:        return rt > kTriggerDigitalThreshold;
    case PadToken::kBack:      return (buttons & kXInputBack) != 0;
    case PadToken::kStart:     return (buttons & kXInputStart) != 0;
    case PadToken::kL3:        return (buttons & kXInputL3) != 0;
    case PadToken::kR3:        return (buttons & kXInputR3) != 0;
    case PadToken::kDpadUp:    return (buttons & kXInputDpadUp) != 0;
    case PadToken::kDpadDown:  return (buttons & kXInputDpadDown) != 0;
    case PadToken::kDpadLeft:  return (buttons & kXInputDpadLeft) != 0;
    case PadToken::kDpadRight: return (buttons & kXInputDpadRight) != 0;
    case PadToken::kL3R3Chord: return (buttons & (kXInputL3 | kXInputR3)) == (kXInputL3 | kXInputR3);
  }
  return false;
}

HudView BuildHudView(InputDevice dev, const PadBindTable& pad, const KeyBindTable& keys,
                     std::string_view global_toggle_key, std::string_view global_photo_key,
                     bool paused, SpeedTier speed, float fov_deg, float roll_deg,
                     bool game_hud_hidden, bool time_controls_allowed) {
  HudView v{};
  char buf[160];
  const int fov_i = int(std::lround(std::isfinite(fov_deg) ? fov_deg : 0.0f));
  const int roll_i = int(std::lround(std::isfinite(roll_deg) ? roll_deg : 0.0f));
  if (time_controls_allowed) {
    std::snprintf(buf, sizeof(buf), "FREE CAM%s | %s | FOV %d deg | ROLL %+d deg%s",
                  paused ? " | PAUSED" : "", SpeedLabel(speed), fov_i, roll_i,
                  game_hud_hidden ? " | CLEAN" : "");
  } else {
    std::snprintf(buf, sizeof(buf), "FREE CAM (SPECTATOR) | FOV %d deg | ROLL %+d deg%s",
                  fov_i, roll_i, game_hud_hidden ? " | CLEAN" : "");
  }
  v.status_line = buf;

  const char* pin_label = time_controls_allowed ? "Set Camera & Play" : "Set Camera & Watch";
  if (dev == InputDevice::kController) {
    auto P = [&](PadAction a) -> std::string { return PadTokenLabel(pad.bind[size_t(a)]); };
    v.rows.push_back({"L-Stick", "Move"});
    v.rows.push_back({"R-Stick", "Look"});
    v.rows.push_back({PairLabel(P(PadAction::kMoveDown), P(PadAction::kMoveUp)), "Down / Up"});
    v.rows.push_back({PairLabel(P(PadAction::kRollLeft), P(PadAction::kRollRight)), "Roll"});
    v.rows.push_back({PairLabel(P(PadAction::kZoomIn), P(PadAction::kZoomOut)), "Zoom (FOV)"});
    v.rows.push_back({P(PadAction::kBoost), "Fast Move (hold)"});
    v.rows.push_back({P(PadAction::kPhoto), "Take Photo"});
    if (time_controls_allowed) {
      v.rows.push_back({P(PadAction::kPause), "Pause / Resume"});
      v.rows.push_back({P(PadAction::kStepFrame), "Step +1 Frame"});
      v.rows.push_back({PairLabel(P(PadAction::kSpeedDown), P(PadAction::kSpeedUp)), "Speed (0.25x-2x)"});
    }
    v.rows.push_back({P(PadAction::kToggleGameHud), "Hide / Show Game HUD"});
    v.rows.push_back({P(PadAction::kResetCam), "Reset Camera"});
    v.rows.push_back({P(PadAction::kToggleHud), "Hide / Show Controls HUD"});
    v.rows.push_back({P(PadAction::kPinCam), pin_label});
    v.rows.push_back({P(PadAction::kToggleFreeCam), "Exit Free Cam"});
  } else {
    auto K = [&](KeyAction a) -> std::string { return KeyLabel(keys.bind[size_t(a)]); };
    v.rows.push_back({K(KeyAction::kMoveForward) + " " + K(KeyAction::kMoveLeft) + " " +
                          K(KeyAction::kMoveBack) + " " + K(KeyAction::kMoveRight),
                      "Move"});
    v.rows.push_back({"Arrows / RMB Drag", "Look"});
    v.rows.push_back({PairLabel(K(KeyAction::kMoveDown), K(KeyAction::kMoveUp)), "Down / Up"});
    v.rows.push_back({PairLabel(K(KeyAction::kRollLeft), K(KeyAction::kRollRight)), "Roll"});
    v.rows.push_back({PairLabel(K(KeyAction::kZoomIn), K(KeyAction::kZoomOut)), "Zoom (FOV)"});
    v.rows.push_back({K(KeyAction::kBoost), "Fast Move (hold)"});
    v.rows.push_back({KeyLabel(global_photo_key), "Take Photo"});
    if (time_controls_allowed) {
      v.rows.push_back({K(KeyAction::kPause), "Pause / Resume"});
      v.rows.push_back({K(KeyAction::kStepFrame), "Step +1 Frame"});
      v.rows.push_back({PairLabel(K(KeyAction::kSpeedDown), K(KeyAction::kSpeedUp)), "Speed (0.25x-2x)"});
    }
    v.rows.push_back({K(KeyAction::kToggleGameHud), "Hide / Show Game HUD"});
    v.rows.push_back({K(KeyAction::kResetCam), "Reset Camera"});
    v.rows.push_back({K(KeyAction::kToggleHud), "Hide / Show Controls HUD"});
    v.rows.push_back({K(KeyAction::kPinCam), pin_label});
    v.rows.push_back({KeyLabel(global_toggle_key), "Exit Free Cam"});
  }
  return v;
}

}  // namespace doa4::freecam
