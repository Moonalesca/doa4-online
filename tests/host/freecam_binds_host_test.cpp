#include <cmath>
#include <cstdio>
#include <cstring>
#include <string>

#include "../../src/doa4_freecam_binds.h"

namespace {

int g_checks = 0;
int g_failures = 0;

void Check(bool cond, const char* expr, int line) {
  ++g_checks;
  if (!cond) {
    ++g_failures;
    std::fprintf(stderr, "FAIL line %d: %s\n", line, expr);
  }
}

bool Near(float a, float b, float eps = 1e-4f) {
  return std::fabs(a - b) <= eps;
}

#define CHECK(x) Check((x), #x, __LINE__)

using namespace doa4::freecam;

void TestDefaultTablesMatchSpec() {
  const PadBindTable pad = DefaultPadBinds();
  CHECK(pad.bind[size_t(PadAction::kToggleFreeCam)] == PadToken::kL3R3Chord);
  CHECK(pad.bind[size_t(PadAction::kMoveDown)] == PadToken::kLB);
  CHECK(pad.bind[size_t(PadAction::kMoveUp)] == PadToken::kRB);
  CHECK(pad.bind[size_t(PadAction::kRollLeft)] == PadToken::kLT);
  CHECK(pad.bind[size_t(PadAction::kRollRight)] == PadToken::kRT);
  CHECK(pad.bind[size_t(PadAction::kZoomIn)] == PadToken::kDpadUp);
  CHECK(pad.bind[size_t(PadAction::kZoomOut)] == PadToken::kDpadDown);
  CHECK(pad.bind[size_t(PadAction::kBoost)] == PadToken::kA);
  CHECK(pad.bind[size_t(PadAction::kPhoto)] == PadToken::kX);
  CHECK(pad.bind[size_t(PadAction::kPause)] == PadToken::kStart);
  CHECK(pad.bind[size_t(PadAction::kStepFrame)] == PadToken::kY);
  CHECK(pad.bind[size_t(PadAction::kSpeedDown)] == PadToken::kDpadLeft);
  CHECK(pad.bind[size_t(PadAction::kSpeedUp)] == PadToken::kDpadRight);
  CHECK(pad.bind[size_t(PadAction::kToggleHud)] == PadToken::kB);
  CHECK(pad.bind[size_t(PadAction::kToggleGameHud)] == PadToken::kL3);
  CHECK(pad.bind[size_t(PadAction::kResetCam)] == PadToken::kR3);
  CHECK(pad.bind[size_t(PadAction::kPinCam)] == PadToken::kBack);
  CHECK(SerializePadBinds(pad).empty());

  const KeyBindTable keys = DefaultKeyBinds();
  CHECK(keys.bind[size_t(KeyAction::kMoveForward)] == "W");
  CHECK(keys.bind[size_t(KeyAction::kMoveBack)] == "S");
  CHECK(keys.bind[size_t(KeyAction::kMoveLeft)] == "A");
  CHECK(keys.bind[size_t(KeyAction::kMoveRight)] == "D");
  CHECK(keys.bind[size_t(KeyAction::kMoveDown)] == "Q");
  CHECK(keys.bind[size_t(KeyAction::kMoveUp)] == "E");
  CHECK(keys.bind[size_t(KeyAction::kLookUp)] == "Up");
  CHECK(keys.bind[size_t(KeyAction::kLookDown)] == "Down");
  CHECK(keys.bind[size_t(KeyAction::kLookLeft)] == "Left");
  CHECK(keys.bind[size_t(KeyAction::kLookRight)] == "Right");
  CHECK(keys.bind[size_t(KeyAction::kRollLeft)] == "LBracket");
  CHECK(keys.bind[size_t(KeyAction::kRollRight)] == "RBracket");
  CHECK(keys.bind[size_t(KeyAction::kZoomIn)] == "Z");
  CHECK(keys.bind[size_t(KeyAction::kZoomOut)] == "X");
  CHECK(keys.bind[size_t(KeyAction::kBoost)] == "Shift");
  CHECK(keys.bind[size_t(KeyAction::kPause)] == "P");
  CHECK(keys.bind[size_t(KeyAction::kStepFrame)] == "Period");
  CHECK(keys.bind[size_t(KeyAction::kSpeedDown)] == "Minus");
  CHECK(keys.bind[size_t(KeyAction::kSpeedUp)] == "Plus");
  CHECK(keys.bind[size_t(KeyAction::kToggleHud)] == "H");
  CHECK(keys.bind[size_t(KeyAction::kToggleGameHud)] == "U");
  CHECK(keys.bind[size_t(KeyAction::kResetCam)] == "R");
  CHECK(keys.bind[size_t(KeyAction::kPinCam)] == "L");
  CHECK(SerializeKeyBinds(keys).empty());
}

void TestSerializeParseRoundTrip() {
  PadBindTable pad = DefaultPadBinds();
  AssignPadBind(&pad, PadAction::kBoost, PadToken::kBack);
  AssignPadBind(&pad, PadAction::kToggleGameHud, PadToken::kNone);
  const std::string sp = SerializePadBinds(pad);
  CHECK(!sp.empty());
  const PadBindTable pad2 = ParsePadBinds(sp);
  CHECK(pad2.bind == pad.bind);

  KeyBindTable keys = DefaultKeyBinds();
  CHECK(AssignKeyBind(&keys, KeyAction::kPause, "Space"));
  CHECK(AssignKeyBind(&keys, KeyAction::kToggleGameHud, ""));
  const std::string sk = SerializeKeyBinds(keys);
  CHECK(!sk.empty());
  const KeyBindTable keys2 = ParseKeyBinds(sk);
  CHECK(keys2.bind == keys.bind);
}

void TestParseMalformedAndSwapUniqueness() {
  // Malformed entries ignored; valid overrides and clears kept.
  const PadBindTable parsed = ParsePadBinds("bogus=123,photo=Y,badpair,pause=NOPE,boost=none");
  CHECK(parsed.bind[size_t(PadAction::kPhoto)] == PadToken::kY);
  CHECK(parsed.bind[size_t(PadAction::kBoost)] == PadToken::kNone);
  CHECK(parsed.bind[size_t(PadAction::kPause)] == PadToken::kStart);  // default preserved

  // Swap uniqueness on pad binds.
  PadBindTable pad = DefaultPadBinds();
  AssignPadBind(&pad, PadAction::kPhoto, PadToken::kY);  // Y was kStepFrame, X was kPhoto
  CHECK(pad.bind[size_t(PadAction::kPhoto)] == PadToken::kY);
  CHECK(pad.bind[size_t(PadAction::kStepFrame)] == PadToken::kX);

  // Key binds: refuse mouse buttons, allow keys overlapping kKeyRows ("W"), swap within table.
  KeyBindTable keys = DefaultKeyBinds();
  CHECK(!AssignKeyBind(&keys, KeyAction::kPause, "LMB"));
  CHECK(!AssignKeyBind(&keys, KeyAction::kPause, "RMB"));
  CHECK(!AssignKeyBind(&keys, KeyAction::kPause, "MMB"));
  CHECK(keys.bind[size_t(KeyAction::kPause)] == "P");

  CHECK(AssignKeyBind(&keys, KeyAction::kPause, "W"));
  CHECK(keys.bind[size_t(KeyAction::kPause)] == "W");
  CHECK(keys.bind[size_t(KeyAction::kMoveForward)] == "P");

  // Malformed key string keeps valid keys, ignores bad entries.
  const KeyBindTable kparsed = ParseKeyBinds("unknown=F5,pause=Space,step=,badentry,hud=LMB");
  CHECK(kparsed.bind[size_t(KeyAction::kPause)] == "Space");
  CHECK(kparsed.bind[size_t(KeyAction::kStepFrame)].empty());
  CHECK(kparsed.bind[size_t(KeyAction::kToggleHud)] == "H");  // LMB refused -> stays default

  // Hand-edited duplicate pad binds deduplicate (clearing conflicting default/earlier action).
  CHECK(parsed.bind[size_t(PadAction::kStepFrame)] == PadToken::kNone);
  const PadBindTable pad_dup = ParsePadBinds("photo=Y,pause=Y");
  CHECK(pad_dup.bind[size_t(PadAction::kPause)] == PadToken::kY);
  CHECK(pad_dup.bind[size_t(PadAction::kPhoto)] == PadToken::kNone);
  CHECK(pad_dup.bind[size_t(PadAction::kStepFrame)] == PadToken::kNone);

  // Hand-edited duplicate key binds deduplicate and normalize legacy aliases (Equal -> Plus, LShift/RShift -> Shift).
  const KeyBindTable key_dup = ParseKeyBinds("pause=W");
  CHECK(key_dup.bind[size_t(KeyAction::kPause)] == "W");
  CHECK(key_dup.bind[size_t(KeyAction::kMoveForward)].empty());

  const KeyBindTable key_alias = ParseKeyBinds("speed_up=Equal,boost=LShift");
  CHECK(key_alias.bind[size_t(KeyAction::kSpeedUp)] == "Plus");
  CHECK(key_alias.bind[size_t(KeyAction::kBoost)] == "Shift");
  CHECK(SerializeKeyBinds(key_alias).empty());

  const KeyBindTable key_alias_dup = ParseKeyBinds("pause=Equal");
  CHECK(key_alias_dup.bind[size_t(KeyAction::kPause)] == "Plus");
  CHECK(key_alias_dup.bind[size_t(KeyAction::kSpeedUp)].empty());
}

void TestEvalPadTokenDigitalAndAnalog() {
  CHECK(Near(EvalPadTokenAnalog(PadToken::kNone, 0xFFFF, 255, 255), 0.0f));
  CHECK(!EvalPadTokenDigital(PadToken::kNone, 0xFFFF, 255, 255));

  CHECK(Near(EvalPadTokenAnalog(PadToken::kLT, 0, 255, 0), 1.0f));
  CHECK(Near(EvalPadTokenAnalog(PadToken::kLT, 0, 0, 255), 0.0f));
  CHECK(EvalPadTokenDigital(PadToken::kLT, 0, 128, 0));
  CHECK(!EvalPadTokenDigital(PadToken::kLT, 0, 10, 0));

  CHECK(Near(EvalPadTokenAnalog(PadToken::kRT, 0, 0, 255), 1.0f));
  CHECK(EvalPadTokenDigital(PadToken::kRT, 0, 0, 200));

  // L3+R3 chord requires BOTH 0x0040 and 0x0080.
  CHECK(!EvalPadTokenDigital(PadToken::kL3R3Chord, 0x0040, 0, 0));
  CHECK(!EvalPadTokenDigital(PadToken::kL3R3Chord, 0x0080, 0, 0));
  CHECK(EvalPadTokenDigital(PadToken::kL3R3Chord, 0x0040 | 0x0080, 0, 0));
  CHECK(Near(EvalPadTokenAnalog(PadToken::kL3R3Chord, 0x0040 | 0x0080, 0, 0), 1.0f));

  // Single button check (X = 0x4000, A = 0x1000).
  CHECK(EvalPadTokenDigital(PadToken::kX, 0x4000, 0, 0));
  CHECK(!EvalPadTokenDigital(PadToken::kX, 0x1000, 0, 0));
}

void TestBuildHudViewReflectsCustomBindsAndStatus() {
  const PadBindTable pad = DefaultPadBinds();
  const KeyBindTable keys = DefaultKeyBinds();

  const HudView pad_hud = BuildHudView(InputDevice::kController, pad, keys, "F1", "F12",
                                       /*paused=*/true, SpeedTier::kHalf, 45.0f, -12.0f,
                                       /*game_hud_hidden=*/true);
  CHECK(pad_hud.status_line.find("FREE CAM") != std::string::npos);
  CHECK(pad_hud.status_line.find("PAUSED") != std::string::npos);
  CHECK(pad_hud.status_line.find("0.50x") != std::string::npos);
  CHECK(pad_hud.status_line.find("CLEAN") != std::string::npos);
  bool found_photo = false, found_hide_hud = false;
  for (const HudRow& r : pad_hud.rows) {
    if (r.action.find("Photo") != std::string::npos && r.control == "X") found_photo = true;
    if (r.action.find("Controls HUD") != std::string::npos && r.control == "B") found_hide_hud = true;
  }
  CHECK(found_photo);
  CHECK(found_hide_hud);

  const HudView key_hud = BuildHudView(InputDevice::kKeyboard, pad, keys, "F2", "F9",
                                       /*paused=*/false, SpeedTier::kDouble, 60.0f, 0.0f,
                                       /*game_hud_hidden=*/false);
  CHECK(key_hud.status_line.find("PAUSED") == std::string::npos);
  CHECK(key_hud.status_line.find("2x") != std::string::npos);
  bool found_custom_photo = false, found_custom_toggle = false, found_speed = false;
  for (const HudRow& r : key_hud.rows) {
    if (r.action.find("Photo") != std::string::npos && r.control == "F9") found_custom_photo = true;
    if (r.action.find("Exit") != std::string::npos && r.control == "F2") found_custom_toggle = true;
    if (r.action.find("Speed") != std::string::npos && r.control == "- / =") found_speed = true;
  }
  CHECK(found_custom_photo);
  CHECK(found_custom_toggle);
  CHECK(found_speed);
}

void TestPinCamLegacyConflictAndHud() {
  CHECK(std::strcmp(PadActionLabel(PadAction::kPinCam), "Set Camera & Play") == 0);
  CHECK(std::strcmp(KeyActionLabel(KeyAction::kPinCam), "Set Camera & Play") == 0);

  // Remapping kPinCam swaps cleanly and round-trips through pin_cam=...
  PadBindTable pad = DefaultPadBinds();
  AssignPadBind(&pad, PadAction::kPinCam, PadToken::kStart);
  CHECK(pad.bind[size_t(PadAction::kPinCam)] == PadToken::kStart);
  CHECK(pad.bind[size_t(PadAction::kPause)] == PadToken::kBack);
  const std::string sp = SerializePadBinds(pad);
  CHECK(sp.find("pin_cam=Start") != std::string::npos);
  CHECK(ParsePadBinds(sp).bind == pad.bind);

  KeyBindTable keys = DefaultKeyBinds();
  CHECK(AssignKeyBind(&keys, KeyAction::kPinCam, "K"));
  CHECK(keys.bind[size_t(KeyAction::kPinCam)] == "K");
  const std::string sk = SerializeKeyBinds(keys);
  CHECK(sk.find("pin_cam=K") != std::string::npos);
  CHECK(ParseKeyBinds(sk).bind == keys.bind);

  // Legacy dead_or_alive_4.toml that previously bound another action to Back or L deduplicates cleanly.
  const PadBindTable legacy_pad = ParsePadBinds("boost=Back");
  CHECK(legacy_pad.bind[size_t(PadAction::kBoost)] == PadToken::kBack);
  CHECK(legacy_pad.bind[size_t(PadAction::kPinCam)] == PadToken::kNone);

  const KeyBindTable legacy_keys = ParseKeyBinds("pause=L");
  CHECK(legacy_keys.bind[size_t(KeyAction::kPause)] == "L");
  CHECK(legacy_keys.bind[size_t(KeyAction::kPinCam)].empty());

  // Controls HUD displays "Set Camera & Play" with active controller/keyboard bindings.
  const HudView pad_hud = BuildHudView(InputDevice::kController, DefaultPadBinds(), DefaultKeyBinds(),
                                       "F1", "F12", false, SpeedTier::kNormal, 50.0f, 0.0f, false);
  bool found_pad_pin = false;
  for (const HudRow& r : pad_hud.rows) {
    if (r.action == "Set Camera & Play" && r.control == "Back") found_pad_pin = true;
  }
  CHECK(found_pad_pin);

  const HudView key_hud = BuildHudView(InputDevice::kKeyboard, DefaultPadBinds(), DefaultKeyBinds(),
                                       "F1", "F12", false, SpeedTier::kNormal, 50.0f, 0.0f, false);
  bool found_key_pin = false;
  for (const HudRow& r : key_hud.rows) {
    if (r.action == "Set Camera & Play" && r.control == "L") found_key_pin = true;
  }
  CHECK(found_key_pin);
}

void TestBuildHudViewSpectatorCameraOnly() {
  const PadBindTable pad = DefaultPadBinds();
  const KeyBindTable keys = DefaultKeyBinds();

  // Controller spectator HUD: camera-only status line, no Pause/Step/Speed rows, "Set Camera & Watch".
  const HudView pad_hud = BuildHudView(InputDevice::kController, pad, keys, "F1", "F12",
                                       /*paused=*/true, SpeedTier::kHalf, 45.0f, -12.0f,
                                       /*game_hud_hidden=*/true, /*time_controls_allowed=*/false);
  CHECK(pad_hud.status_line.find("FREE CAM (SPECTATOR)") != std::string::npos);
  CHECK(pad_hud.status_line.find("PAUSED") == std::string::npos);
  CHECK(pad_hud.status_line.find("0.50x") == std::string::npos);
  CHECK(pad_hud.status_line.find("1x") == std::string::npos);
  CHECK(pad_hud.status_line.find("CLEAN") != std::string::npos);
  bool found_pad_watch = false, found_pad_photo = false, found_pad_ghud = false, found_pad_exit = false;
  for (const HudRow& r : pad_hud.rows) {
    CHECK(r.action.find("Pause") == std::string::npos);
    CHECK(r.action.find("Step") == std::string::npos);
    CHECK(r.action.find("Speed") == std::string::npos);
    if (r.control == "Back" && r.action == "Set Camera & Watch") found_pad_watch = true;
    if (r.control == "X" && r.action == "Take Photo") found_pad_photo = true;
    if (r.control == "L3" && r.action == "Hide / Show Game HUD") found_pad_ghud = true;
    if (r.control == "L3+R3" && r.action == "Exit Free Cam") found_pad_exit = true;
  }
  CHECK(found_pad_watch && found_pad_photo && found_pad_ghud && found_pad_exit);

  // Keyboard spectator HUD: camera-only status line without CLEAN, no time rows, "Set Camera & Watch".
  const HudView key_hud = BuildHudView(InputDevice::kKeyboard, pad, keys, "F1", "F12",
                                       /*paused=*/false, SpeedTier::kDouble, 60.0f, 0.0f,
                                       /*game_hud_hidden=*/false, /*time_controls_allowed=*/false);
  CHECK(key_hud.status_line.find("FREE CAM (SPECTATOR)") != std::string::npos);
  CHECK(key_hud.status_line.find("2x") == std::string::npos);
  CHECK(key_hud.status_line.find("CLEAN") == std::string::npos);
  bool found_key_watch = false, found_key_exit = false;
  for (const HudRow& r : key_hud.rows) {
    CHECK(r.action.find("Pause") == std::string::npos);
    CHECK(r.action.find("Step") == std::string::npos);
    CHECK(r.action.find("Speed") == std::string::npos);
    if (r.control == "L" && r.action == "Set Camera & Watch") found_key_watch = true;
    if (r.control == "F1" && r.action == "Exit Free Cam") found_key_exit = true;
  }
  CHECK(found_key_watch && found_key_exit);
}

}  // namespace

int main() {
  TestDefaultTablesMatchSpec();
  TestSerializeParseRoundTrip();
  TestParseMalformedAndSwapUniqueness();
  TestEvalPadTokenDigitalAndAnalog();
  TestBuildHudViewReflectsCustomBindsAndStatus();
  TestPinCamLegacyConflictAndHud();
  TestBuildHudViewSpectatorCameraOnly();
  if (g_failures != 0) {
    std::fprintf(stderr, "FAILED: %d checks, %d failures\n", g_checks, g_failures);
    return 1;
  }
  std::printf("PASSED: %d checks, 0 failures\n", g_checks);
  return 0;
}
