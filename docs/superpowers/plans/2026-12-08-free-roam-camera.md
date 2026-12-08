# DOA4 Online Free-Roam Camera Mode Implementation Plan

> **For agentic workers:** REQUIRED SUB-SKILL: Use superpowers:subagent-driven-development (recommended) or superpowers:executing-plans to implement this plan task-by-task. Steps use checkbox (`- [ ]`) syntax for tracking.

**Goal:** Add a remappable, offline-only free-roam camera mode to Dead or Alive 4 Online (`0.4.24`) with retail-familiar controls, full-quality photo capture, pause + 1-frame step, `0.25x / 0.50x / 1x / 2x` time speeds, clean-view 2D HUD hide, a toggleable ImGui controls HUD, and Controls-tab keybind customization.

**Architecture:** Pure, SDK-free C++23 modules own the 3D fly-camera math, pause/step/speed/scene state machine, and binding/HUD formatting (each host-tested with `clang-cl`). A thin runtime layer hooks `cam_BuildViewProjectionForSlot` (`0x8231A4D8`) for camera takeover, `ui_RenderHudFrame` (`0x823886D8`) for clean-view HUD hiding, composes into `sub_824F4498` (`np_session.cpp`) for pause/time-scale/scene gating, and composes into `sub_824F31E8` (`rpo_match_hooks.cpp`) for `2x` double-step cadence. `DeadOrAlive4App` handles raw pad/keyboard/mouse capture, guest neutral-hold isolation, the `ManagedDialog` controls HUD, and the Esc menu's Controls-tab Free Camera section.

**Tech Stack:** C++23, CMake / Ninja (`clang-cl` on Windows, Clang/GCC on Linux), ReXGlue v0.13 (`REX_HOOK_RAW`, `rex::ui`, `rex::hid`, `rex::netplay::IHidTitleControl`), ImGui, toml++ (for host tests), Windows PowerShell / `.bat` host test scripts.

**Spec:** `docs/superpowers/specs/2026-12-08-free-roam-camera-design.md`

## Global Constraints

- Base branch is `0.4.24` (`wt-041-rel`); implement in an isolated worktree branched from `0.4.24` (via `superpowers:using-git-worktrees`). Never push without explicit user instruction.
- Commits use author `Dwreck <91009554+dwreckgg@users.noreply.github.com>` with no AI/Claude attribution lines.
- Cross-platform: no Win32-only APIs in `doa4_freecam*`, HUD overlay, or menu code (`rex::ui`, `rex::hid`, `<chrono>` only).
- Pure logic files (`doa4_freecam.*`, `doa4_freecam_state.*`, `doa4_freecam_binds.*`) must compile standalone without SDK or ImGui headers and have host tests in `tests/host/`.
- Zero SDK modifications: all changes stay inside `doa4-recomp`.
- Online safety: Free Camera is strictly disabled whenever `doa4::np::Active()`, `SessionLocked()`, or guest retail online `0x8310B784 != 0`.
- Every new cvar in `src/doa4_cvars.cpp` and hotkey in `src/doa4_hotkeys.cpp` must be classified as host-only in `src/net/np_handoff.cpp` and `tests/host/np_handoff_host_test.cpp`.
- Zero idle ImGui overhead: `FreeCamOverlayDialog` has `NeedsContinuousPaint() == false` and is destroyed whenever Free Camera is inactive or its HUD is toggled hidden.
- Full noclip & stage-transition continuity: camera movement must apply zero wall/floor/ceiling collision clamps (hooked at `sub_8231A4D8`, after `cam_PostProcessViewPosition` `0x82319CC0`), and Free Camera must persist cleanly through stage-tier transitions (e.g. flying through walls/floors down to the Temple bottom level or staying in free roam while fighters fall to a lower tier) without resetting camera position/orientation when the game switches active view slots mid-fight.
- Photos (`TakePhoto()` / `CaptureGuestOutput`) must never contain the ImGui controls HUD.

## Review Focus

1. **Round transition resets `0x830B8CBC` to `1.0f` mid-slow-mo:** If a player is flying at `0.50x` or `0.25x` and a round ends/restarts, the game writes `1.0f` to `0x830B8CBC`; `SessionState::StepFrame` must re-assert the chosen slow-mo speed rather than silently reverting to `1x` while the HUD still claims `0.50x`. *(Pinned in Task 2 test `TestRoundResetReassertsSlowMo`.)*
2. **Degenerate or non-finite guest camera (eye == target or NaN during scene transition):** `BeginFromView` must return `false` and leave the camera untouched instead of writing NaNs into `0x8320D110` and black-screening the renderer. *(Pinned in Task 1 test `TestBeginRejectsDegenerateAndNan`.)*
3. **Leaving an eligible scene or going online while paused + clean-view + `0.25x`:** Auto-exit must emit a single atomic restore pass (`pause = 0`, `time_scale = 1.0f`, `hide_game_hud = false`) and release `SetUserNeutralHold` so the main menu/online lobby is never stuck frozen or HUD-less. *(Pinned in Task 2 test `TestSceneExitAndOnlineForceRestore`.)*
4. **Opening Esc menu mid-paused shot, then unchecking "Enable Free Camera":** While Esc is open, `menu_suspended` must preserve `pause = 1` / `time_scale` / `hide_game_hud` so the shot stays framed; if `feature_enabled` flips `false` while suspended, `StepFrame` must immediately exit and emit full restore actions. *(Pinned in Task 2 test `TestMenuSuspendPreservesShotAndDisableRestores`.)*
5. **Corrupt or hand-edited TOML bind string + key conflicts with `kKeyRows`:** `ParsePadBinds` / `ParseKeyBinds` must ignore unknown actions/tokens without crashing or dropping valid overrides, allow in-mode keys like `W`/`A`/`S`/`D` to coexist with `kKeyRows`, and prevent duplicate bindings within Free Camera's own table. *(Pinned in Task 3 test `TestParseMalformedAndSwapUniqueness`.)*

---

### Task 1: Pure 3D Free-Camera Math (`doa4_freecam`)

**Files:**
- Create: `src/doa4_freecam.h`
- Create: `src/doa4_freecam.cpp`
- Test: `tests/host/freecam_host_test.cpp`
- Test: `tests/host/run_freecam_test.bat`

**Interfaces:**
- Consumes: none (standalone C++23 `<cmath>`, `<cstdint>`, `<algorithm>`).
- Produces (in `namespace doa4::freecam`):
  - `inline constexpr float kFovMin = 0.05f; inline constexpr float kFovMax = 2.6f;`
  - `inline constexpr float kPitchLimit = 1.55f; inline constexpr float kBoostScale = 4.0f;`
  - `inline constexpr float kSpeedScale = 0.5f; inline constexpr float kMaxStepSeconds = 0.05f;`
  - `inline constexpr float kStickDeadzone = 0.15f; inline constexpr float kTriggerDeadzone = 0.05f;`
  - `inline constexpr float kMouseRadiansPerPixel = 0.004f;`
  - `struct CameraState { float position[3]{}; float heading = 0.0f; float pitch = 0.0f; float fov = 0.6f; float roll = 0.0f; float speed = 4.0f; float focus = 8.0f; };`
  - `struct CameraInput { float move[3]{}; float look[2]{}; float turn[2]{}; float zoom = 0.0f; float roll = 0.0f; bool fast = false; };`
  - `bool BeginFromView(CameraState* out, const float eye[3], const float target[3], float fov, float roll);`
  - `void StepCamera(CameraState* cam, const CameraInput& in, float dt_seconds);`
  - `void ComputeTarget(const CameraState& cam, float out_target[3]);`
  - `float NormalizeStick(int16_t raw, float deadzone = kStickDeadzone);`
  - `float NormalizeTrigger(uint8_t raw, float deadzone = kTriggerDeadzone);`

- [ ] **Step 1: Write failing host test `tests/host/freecam_host_test.cpp` and runner `tests/host/run_freecam_test.bat`**

Test cases and assertions:
- `TestBeginAndTargetRoundTrip`: `eye = {1, 2, -5}`, `target = {1, 2, 5}`, `fov = 0.5f`, `roll = 0.25f` -> `BeginFromView` returns `true`, `focus == 10.0f`, `speed == 5.0f`, `ComputeTarget` reproduces `{1, 2, 5}` within `1e-4f`.
- `TestBeginRejectsDegenerateAndNan`: `eye == target` returns `false` leaving `out` unchanged; NaN in `eye`/`target`/`fov`/`roll` returns `false`; `fov` outside `[kFovMin, kFovMax]` clamps into range.
- `TestMoveAndBoostLevelWithRoll`: starting at `{0, 1, 0}` facing `+Z` with `roll = 1.0f`: moving `move = {1, 0, 0}` (right) moves along world `-X` (right-handed Y-up: looking `+Z`, right is `-X`, up is `+Y`) without Y drift despite roll; `fast = true` moves `4x` farther than `fast = false`; `dt_seconds` above `kMaxStepSeconds` clamps to `kMaxStepSeconds`.
- `TestLookPitchClampZoomAndRollWrap`: extreme pitch input clamps to `[-kPitchLimit, kPitchLimit]`; zoom clamps FOV to `[kFovMin, kFovMax]`; roll wraps cleanly into `[-pi, pi]`; mouse `turn` turns proportionally to `fov`.
- `TestNormalizeStickAndTrigger`: deadzone returns `0.0f`, full positive/negative returns `+1.0f`/`-1.0f`, mid-range rescales smoothly from `0..1`.

Model `run_freecam_test.bat` after `tests/host/run_hotkeys_test.bat` (clang-cl `/std:c++latest /EHsc /O2 /D_MSVC_STL_HARDENING=1`, no SDK includes needed).

- [ ] **Step 2: Run test to verify it fails**

Run: `tests\host\run_freecam_test.bat`
Expected: FAIL (`doa4_freecam.h` not found).

- [ ] **Step 3: Implement `src/doa4_freecam.h` and `src/doa4_freecam.cpp`**

Follow `doa2u-re`'s right-handed Y-up convention (`forward = {sin(h)*cos(p), sin(p), cos(h)*cos(p)}`, `right = {-cos(h), 0, sin(h)}`, `up = {0, 1, 0}` so movement stays level regardless of `roll`). Clamp `dt_seconds` to `[0.0f, kMaxStepSeconds]`. Scale look rate by `fov` so turning feels consistent when zoomed in.

- [ ] **Step 4: Run test to verify it passes**

Run: `tests\host\run_freecam_test.bat`
Expected: PASS (0 failures).

- [ ] **Step 5: Commit**

```bash
git add src/doa4_freecam.h src/doa4_freecam.cpp tests/host/freecam_host_test.cpp tests/host/run_freecam_test.bat
git commit -m "freecam: add pure 3D fly-camera math and host tests"
```

---

### Task 2: Pause, Frame-Step, Time-Speed & Scene-Eligibility State Machine (`doa4_freecam_state`)

**Files:**
- Create: `src/doa4_freecam_state.h`
- Create: `src/doa4_freecam_state.cpp`
- Test: `tests/host/freecam_state_host_test.cpp`
- Test: `tests/host/run_freecam_state_test.bat`

**Interfaces:**
- Consumes: none (standalone C++23 `<cstdint>`, `<string_view>`).
- Produces (in `namespace doa4::freecam`):
  - `enum class SpeedTier : uint8_t { kQuarter = 0, kHalf = 1, kNormal = 2, kDouble = 3 };`
  - `float SpeedScale(SpeedTier t);` (`0.25f`, `0.50f`, `1.0f`, `2.0f`)
  - `const char* SpeedLabel(SpeedTier t);` (`"0.25x"`, `"0.50x"`, `"1x"`, `"2x"`)
  - `enum class InputDevice : uint8_t { kController, kKeyboard };`
  - `struct SceneSnapshot { uint8_t scene_state = 0; uint8_t replay_flag = 0; uint32_t retail_online = 0; bool np_active = false; bool session_locked = false; bool any_view_active = false; };`
  - `bool SceneAllowsFreeCam(const SceneSnapshot& s);` (false if `np_active || session_locked || retail_online != 0 || !any_view_active`; true iff `scene_state == 4 || scene_state == 1 || replay_flag != 0`)
  - `struct FrameActions { bool active = false; bool write_pause = false; uint8_t pause_value = 0; bool write_time_scale = false; float time_scale = 1.0f; bool double_step = false; bool hide_game_hud = false; bool exited_now = false; };`
  - `class SessionState`:
    - `bool TryEnter(const SceneSnapshot& s, bool feature_enabled, int pad_slot, InputDevice dev);` (enters live: `paused = false`, `speed = kNormal`, `hud_visible = true`, `game_hud_hidden = false`)
    - `void RequestExit();`
    - `void TogglePause();`
    - `void RequestStepFrame();` (only arms `step_pending` when `active && paused`)
    - `void StepSpeed(int delta);` (clamps within `kQuarter..kDouble`)
    - `void ToggleHud();`
    - `void ToggleGameHud();`
    - `void SetMenuSuspended(bool suspended);`
    - `void NoteDevice(InputDevice dev);`
    - `FrameActions StepFrame(const SceneSnapshot& s, bool feature_enabled, uint8_t guest_pause_now, float guest_time_scale_now);`
    - Accessors: `bool active() const`, `bool paused() const`, `SpeedTier speed() const`, `bool hud_visible() const`, `bool game_hud_hidden() const`, `bool menu_suspended() const`, `int pad_slot() const`, `InputDevice last_device() const`.

- [ ] **Step 1: Write failing host test `tests/host/freecam_state_host_test.cpp` and runner `tests/host/run_freecam_state_test.bat`**

Test cases and assertions:
- `TestSceneEligibility`: `scene_state == 4` + `any_view_active` -> `true`; `scene_state == 1` (replay) -> `true`; `scene_state == 3` (menus) -> `false`; `np_active`, `session_locked`, `retail_online != 0`, or `!any_view_active` -> `false`.
- `TestEnterLivePauseAndSingleFrameStep`: `TryEnter` starts unpaused (`hud_visible == true`); `TogglePause` -> `StepFrame` outputs `write_pause=true, pause_value=1`; `RequestStepFrame` -> next `StepFrame` outputs `write_pause=true, pause_value=0` (1 tick), following `StepFrame` re-freezes `write_pause=true, pause_value=1`. `RequestStepFrame` while unpaused is a no-op.
- `TestSpeedTiersAndDoubleStep`: `kQuarter` -> `time_scale=0.25f, double_step=false`; `kHalf` -> `time_scale=0.50f, double_step=false`; `kNormal` -> `time_scale=1.0f, double_step=false`; `kDouble` -> `time_scale=1.0f, double_step=true` (and `double_step=false` while paused!).
- `TestRoundResetReassertsSlowMo`: while at `kHalf` (`0.50x`), if `guest_time_scale_now` arrives as `1.0f` (round reset), `StepFrame` outputs `write_time_scale=true, time_scale=0.50f`.
- `TestSceneExitAndOnlineForceRestore`: while paused + `kQuarter` + `game_hud_hidden`, switching `scene_state` to `3` OR flipping `np_active = true` causes `StepFrame` to output `active=false, exited_now=true, write_pause=true, pause_value=0, write_time_scale=true, time_scale=1.0f, hide_game_hud=false`.
- `TestMenuSuspendPreservesShotAndDisableRestores`: while paused + `kHalf` + `game_hud_hidden`, `SetMenuSuspended(true)` keeps `pause_value=1`, `time_scale=0.50f`, `hide_game_hud=true` across frames; if `feature_enabled` then becomes `false`, `StepFrame` emits `exited_now=true` with full restore (`pause_value=0`, `time_scale=1.0f`, `hide_game_hud=false`).

- [ ] **Step 2: Run test to verify it fails**

Run: `tests\host\run_freecam_state_test.bat`
Expected: FAIL (`doa4_freecam_state.h` not found).

- [ ] **Step 3: Implement `src/doa4_freecam_state.h` and `src/doa4_freecam_state.cpp`**

Track `was_active_` so any exit path (explicit `RequestExit()`, ineligible scene, online lock, or `feature_enabled == false`) runs one shared restore path emitting `pause_value = 0`, `time_scale = 1.0f`, `hide_game_hud = false`, `exited_now = true`. When `paused` transitions from `true` to `false` (or on `kDouble`), ensure `write_time_scale` restores `1.0f` if previously modified.

- [ ] **Step 4: Run test to verify it passes**

Run: `tests\host\run_freecam_state_test.bat`
Expected: PASS (0 failures).

- [ ] **Step 5: Commit**

```bash
git add src/doa4_freecam_state.h src/doa4_freecam_state.cpp tests/host/freecam_state_host_test.cpp tests/host/run_freecam_state_test.bat
git commit -m "freecam: add pause/step/speed/scene state machine and host tests"
```

---

### Task 3: Remappable Controller & Keyboard Bindings + HUD Formatter (`doa4_freecam_binds`)

**Files:**
- Create: `src/doa4_freecam_binds.h`
- Create: `src/doa4_freecam_binds.cpp`
- Test: `tests/host/freecam_binds_host_test.cpp`
- Test: `tests/host/run_freecam_binds_test.bat`

**Interfaces:**
- Consumes: `doa4_freecam_state.h` (`SpeedTier`, `SpeedLabel`, `InputDevice`).
- Produces (in `namespace doa4::freecam`):
  - `enum class PadAction : uint8_t { kToggleFreeCam, kMoveDown, kMoveUp, kRollLeft, kRollRight, kZoomIn, kZoomOut, kBoost, kPhoto, kPause, kStepFrame, kSpeedDown, kSpeedUp, kToggleHud, kToggleGameHud, kResetCam, kCount };`
  - `enum class KeyAction : uint8_t { kMoveForward, kMoveBack, kMoveLeft, kMoveRight, kMoveDown, kMoveUp, kLookUp, kLookDown, kLookLeft, kLookRight, kRollLeft, kRollRight, kZoomIn, kZoomOut, kBoost, kPause, kStepFrame, kSpeedDown, kSpeedUp, kToggleHud, kToggleGameHud, kResetCam, kCount };`
  - `enum class PadToken : uint8_t { kNone, kA, kB, kX, kY, kLB, kRB, kLT, kRT, kBack, kStart, kL3, kR3, kDpadUp, kDpadDown, kDpadLeft, kDpadRight, kL3R3Chord };`
  - `struct PadBindTable { std::array<PadToken, size_t(PadAction::kCount)> bind; };`
  - `struct KeyBindTable { std::array<std::string, size_t(KeyAction::kCount)> bind; };`
  - `PadBindTable DefaultPadBinds();` (exact defaults from spec: `kToggleFreeCam=kL3R3Chord`, `kMoveDown=kLB`, `kMoveUp=kRB`, `kRollLeft=kLT`, `kRollRight=kRT`, `kZoomIn=kDpadUp`, `kZoomOut=kDpadDown`, `kBoost=kA`, `kPhoto=kX`, `kPause=kStart`, `kStepFrame=kY`, `kSpeedDown=kDpadLeft`, `kSpeedUp=kDpadRight`, `kToggleHud=kB`, `kToggleGameHud=kL3`, `kResetCam=kR3`)
  - `KeyBindTable DefaultKeyBinds();` (exact defaults from spec: `W/S/A/D`, `Q/E`, `Up/Down/Left/Right`, `LBracket/RBracket`, `Z/X`, `LShift`, `P`, `Period`, `Minus/Equal`, `H`, `U`, `R`)
  - `const char* PadActionLabel(PadAction a); const char* KeyActionLabel(KeyAction a);`
  - `const char* PadTokenLabel(PadToken t);` (e.g. `"L3+R3"`, `"LB"`, `"D-Up"`, `"(none)"`)
  - `std::string SerializePadBinds(const PadBindTable& t);` (empty string when all default; otherwise `"action=token,..."` for overrides only)
  - `PadBindTable ParsePadBinds(std::string_view text);`
  - `void AssignPadBind(PadBindTable* t, PadAction action, PadToken token);` (swaps if another action holds `token`, unless `token == kNone`)
  - `std::string SerializeKeyBinds(const KeyBindTable& t);`
  - `KeyBindTable ParseKeyBinds(std::string_view text);`
  - `bool AssignKeyBind(KeyBindTable* t, KeyAction action, std::string_view key);` (returns `false` for `"LMB"/"RMB"/"MMB"`; swaps within `t` on duplicate; allows `""` to clear)
  - `float EvalPadTokenAnalog(PadToken t, uint16_t buttons, uint8_t lt, uint8_t rt);` (`0..1`, supports analog triggers and digital buttons/chords)
  - `bool EvalPadTokenDigital(PadToken t, uint16_t buttons, uint8_t lt, uint8_t rt);` (triggers > 30 count as pressed; `kL3R3Chord` requires both `0x0040` and `0x0080`)
  - `struct HudRow { std::string control; std::string action; };`
  - `struct HudView { std::string status_line; std::vector<HudRow> rows; };`
  - `HudView BuildHudView(InputDevice dev, const PadBindTable& pad, const KeyBindTable& keys, std::string_view global_toggle_key, std::string_view global_photo_key, bool paused, SpeedTier speed, float fov_deg, float roll_deg, bool game_hud_hidden);`

- [ ] **Step 1: Write failing host test `tests/host/freecam_binds_host_test.cpp` and runner `tests/host/run_freecam_binds_test.bat`**

Test cases and assertions:
- `TestDefaultTablesMatchSpec`: verify every default controller and keyboard binding matches Section 5 of the spec and `SerializePadBinds(DefaultPadBinds()).empty()` and `SerializeKeyBinds(DefaultKeyBinds()).empty()`.
- `TestSerializeParseRoundTrip`: mutate several pad and key binds (including clearing one to `kNone` / `""`), serialize, parse back, assert exact equality.
- `TestParseMalformedAndSwapUniqueness`: parsing `"bogus=123,photo=Y,badpair,pause=NOPE,boost="` keeps `photo=Y` and `boost=kNone` while ignoring invalid tokens; `AssignPadBind` swaps conflicting actions so no two actions share a token; `AssignKeyBind` rejects `"LMB"`/`"RMB"`/`"MMB"`, allows `"W"` (which overlaps `kKeyRows`), and swaps conflicting Free Camera key actions.
- `TestEvalPadTokenDigitalAndAnalog`: verify `kLT`/`kRT` analog scaling, `kL3R3Chord` requires both bits `0x0040 | 0x0080`, and `kNone` is always `0` / `false`.
- `TestBuildHudViewReflectsCustomBindsAndStatus`: controller view shows `X` for Photo and `B` for Hide HUD; keyboard view shows custom `global_photo_key` (e.g. `"F9"`) and `global_toggle_key` (e.g. `"F2"`); `status_line` includes `"PAUSED"` when paused, `"0.50x"` when slowed, `"CLEAN"` when `game_hud_hidden`.

- [ ] **Step 2: Run test to verify it fails**

Run: `tests\host\run_freecam_binds_test.bat`
Expected: FAIL (`doa4_freecam_binds.h` not found).

- [ ] **Step 3: Implement `src/doa4_freecam_binds.h` and `src/doa4_freecam_binds.cpp`**

Keep token names short, stable ASCII identifiers (e.g., `toggle`, `down`, `up`, `roll_l`, `roll_r`, `zoom_in`, `zoom_out`, `boost`, `photo`, `pause`, `step`, `speed_down`, `speed_up`, `hud`, `game_hud`, `reset`).

- [ ] **Step 4: Run test to verify it passes**

Run: `tests\host\run_freecam_binds_test.bat`
Expected: PASS (0 failures).

- [ ] **Step 5: Commit**

```bash
git add src/doa4_freecam_binds.h src/doa4_freecam_binds.cpp tests/host/freecam_binds_host_test.cpp tests/host/run_freecam_binds_test.bat
git commit -m "freecam: add remappable bindings, TOML serialization, and HUD formatter"
```

---

### Task 4: Cvars, Global Hotkey (`bind_doa4_freecam`), Unlocked-FPS Gate & Netplay Handoff Census

**Files:**
- Modify: `src/doa4_cvars.cpp`
- Modify: `src/doa4_hotkeys.h`
- Modify: `src/doa4_hotkeys.cpp`
- Modify: `src/doa4_unlocked_fps.h`
- Modify: `src/net/np_handoff.cpp`
- Modify: `tests/host/hotkeys_host_test.cpp`
- Modify: `tests/host/np_handoff_host_test.cpp`

**Interfaces:**
- Consumes: existing cvar/hotkey/census conventions.
- Produces:
  - Cvars in `src/doa4_cvars.cpp`: `doa4_freecam_enabled` (`bool`, default `false`), `doa4_freecam_pad_binds` (`string`, default `""`), `doa4_freecam_key_binds` (`string`, default `""`).
  - Hotkey entry in `doa4::hotkeys::kHotkeys` (size `12`): `kFreeCam = 11`, `{"bind_doa4_freecam", "Toggle free camera", "F1"}`.
  - `doa4::unlocked_fps::SceneSample::freecam_active` (`bool = false`); `SceneAllowsUnlocked` returns `false` when `s.freecam_active` is `true`.

- [ ] **Step 1: Update `tests/host/hotkeys_host_test.cpp` and `tests/host/np_handoff_host_test.cpp` for the new hotkey and 3 host-only cvars**

Add assertions covering `kHotkeys[kFreeCam]` (`bind_doa4_freecam` / `"F1"`), add `"doa4_freecam_enabled"`, `"doa4_freecam_pad_binds"`, `"doa4_freecam_key_binds"` to `kPortNotCarried[]`, add `"bind_doa4_freecam"` to `kRunTimeBindNames[]`, and update pinned counts (`42 -> 43` in `TestSessionLocalKeys` and port census total if pinned).

- [ ] **Step 2: Run existing host tests to verify they fail before code edits**

Run: `tests\host\run_hotkeys_test.bat` and `tests\host\run_np_handoff_test.bat`
Expected: FAIL (mismatch against `kHotkeys` size / missing cvar definitions).

- [ ] **Step 3: Implement edits in `doa4_cvars.cpp`, `doa4_hotkeys.h`, `doa4_hotkeys.cpp`, `doa4_unlocked_fps.h`, and `src/net/np_handoff.cpp`**

- Add the 3 `REXCVAR_DEFINE_*` definitions to `src/doa4_cvars.cpp` (annotated host-only / never carried).
- Bump `kHotkeys` array size from `11` to `12` in `src/doa4_hotkeys.h` and `src/doa4_hotkeys.cpp`, adding `kFreeCam = 11` (`"bind_doa4_freecam"`, `"Toggle free camera"`, `"F1"`).
- Add `"bind_doa4_freecam"` to `kKeys` (`42 -> 43`) in `IsSessionLocalKey` (`src/net/np_handoff.cpp`).
- Add `bool freecam_active = false;` to `doa4::unlocked_fps::SceneSample` and return `false` in `SceneAllowsUnlocked` when `s.freecam_active` is `true`.

- [ ] **Step 4: Run host tests to verify all pass**

Run: `tests\host\run_hotkeys_test.bat` and `tests\host\run_np_handoff_test.bat` (and `tests\host\run_unlocked_fps_test.bat` if present)
Expected: PASS (0 failures).

- [ ] **Step 5: Commit**

```bash
git add src/doa4_cvars.cpp src/doa4_hotkeys.h src/doa4_hotkeys.cpp src/doa4_unlocked_fps.h src/net/np_handoff.cpp tests/host/hotkeys_host_test.cpp tests/host/np_handoff_host_test.cpp
git commit -m "freecam: register cvars, F1 hotkey, unlocked-fps gate, and handoff census"
```

---

### Task 5: Guest Runtime Controller & Hooks (`doa4_freecam_runtime`)

**Files:**
- Create: `src/doa4_freecam_runtime.h`
- Create: `src/doa4_freecam_runtime.cpp`
- Modify: `src/net/np_session.cpp:2658-2706` (`REX_HOOK_RAW(sub_824F4498)`)
- Modify: `src/retail/rpo_match_hooks.cpp:477-479` (`REX_HOOK_RAW(sub_824F31E8)`)
- Modify: `CMakeLists.txt` (add `src/doa4_freecam.cpp`, `src/doa4_freecam_state.cpp`, `src/doa4_freecam_binds.cpp`, `src/doa4_freecam_runtime.cpp`)

**Interfaces:**
- Consumes: `doa4_freecam.h`, `doa4_freecam_state.h`, `doa4_freecam_binds.h`, `doa4_unlocked_fps.h`, `doa4_sdk.h`, `net/np_session.h`.
- Produces (in `namespace doa4::freecam::runtime`):
  - `struct LiveHudSnapshot { bool active = false; bool hud_visible = false; bool paused = false; bool game_hud_hidden = false; SpeedTier speed = SpeedTier::kNormal; float fov_deg = 0.0f; float roll_deg = 0.0f; InputDevice last_device = InputDevice::kController; };`
  - `void SetPhotoCallback(std::function<void()> cb);` (invoked when controller Photo button is pressed while active)
  - `void SetSessionLocked(bool locked);`
  - `void SetMenuSuspended(bool suspended);`
  - `void ReloadSettingsFromCvars();` (reloads `doa4_freecam_enabled`, `doa4_freecam_pad_binds`, `doa4_freecam_key_binds`)
  - `bool ToggleFromHotkey();` (keyboard global toggle; uses active scene snapshot)
  - `void FeedPadSample(int slot, uint16_t buttons, uint8_t lt, uint8_t rt, int16_t lx, int16_t ly, int16_t rx, int16_t ry, bool has_focus);` (called from `PadTick()` every 16 ms; detects controller toggle edge, action press edges, and updates live continuous fly/look/zoom/roll axes)
  - `bool HandleKeyEvent(std::string_view key_name, bool down, bool repeat);` (returns `true` when consumed by Free Camera; updates held key axes and triggers press-edge actions like pause/step/speed/HUD/reset)
  - `bool HandleMouseDrag(float dx, float dy, bool rmb_down);` (accumulates mouse-look radians when active and `!menu_suspended`)
  - `bool Active();` (fast atomic read for `SetUserNeutralHold` and `SceneSample::freecam_active`)
  - `LiveHudSnapshot GetHudSnapshot();`
  - `PadBindTable GetPadBinds(); KeyBindTable GetKeyBinds();`
  - `void OnFrameHead(uint8_t* base);` (called from `sub_824F4498` in `np_session.cpp`)
  - `bool ShouldDoubleStep();` (called from `sub_824F31E8` in `rpo_match_hooks.cpp`)
  - `void Shutdown();`

- [ ] **Step 1: Write `src/doa4_freecam_runtime.h` and `src/doa4_freecam_runtime.cpp`**

Key hook details:
- **`OnFrameHead(uint8_t* base)`** (guest main thread, once per rendered frame):
  - Increment `g_render_frame` counter (so camera steps once per rendered frame even if `sub_824F31E8` double-steps).
  - Read `SceneSnapshot` from guest RAM (`0x830AD1B2`, `0x83036A30`, BE32 `0x8310B784`, `doa4::np::Active()`, `g_session_locked`, and scan 5 view active bytes `0x8320E00C + n*0x10F0`).
  - Call `SessionState::StepFrame(...)`, apply `write_pause` -> `base[0x82FCCC3F]`, `write_time_scale` -> `store_and_swap<float>(base + 0x830B8CBC, ...)`, publish `g_double_step`, `g_hide_game_hud`, `g_active`, and `LiveHudSnapshot`.
- **`REX_HOOK_RAW(sub_8231A4D8)`** (`cam_BuildViewProjectionForSlot`, `r3 = view_ptr`):
  - Runs *after* `cam_PostProcessViewPosition` (`0x82319CC0`), so overwriting eye/target here guarantees full noclip through all walls, floors, ceilings, and multi-tier stage boundaries (e.g. flying straight down to the Temple lower level).
  - If `!g_active` (fast atomic check), tail-call `__imp__sub_8231A4D8(ctx, base)` immediately.
  - Validate `view_ptr` is one of the 5 slots (`0x8320D110 + n*0x10F0`, `n < 5`). Follow active view index `base[0x8321AF6D]` (or first built slot if active index isn't built).
  - On first takeover (`!cam_initialized_`) or explicit `ResetCam` request, read BE floats eye `+0xA8`, target `+0xB8`, fov `+0xD8`, roll `+0xDC`, save `saved_game_roll_`, and call `BeginFromView`. If the active view slot changes mid-match (e.g. during a stage-tier transition or knockdown cutscene), restore `saved_game_roll_` on the old slot and save the new slot's roll, **keeping the current `CameraState` position/orientation intact** instead of snapping back to the game camera.
  - Step `CameraState` at most once per `g_render_frame` using `std::chrono::steady_clock` delta time and the latest combined pad + keyboard + mouse `CameraInput` (zeroed while `menu_suspended`), then write BE eye `+0xA8`, target `+0xB8`, fov `+0xD8`, roll `+0xDC` before calling `__imp__sub_8231A4D8(ctx, base)`.
  - On exit, restore `saved_game_roll_` to `+0xDC` of the previously flown slot and clear `cam_initialized_`.
- **`REX_HOOK_RAW(sub_823886D8)`** (`ui_RenderHudFrame`):
  - If `!g_hide_game_hud.load(relaxed)`, call `__imp__sub_823886D8(ctx, base)` untouched.
  - Otherwise save `uint8_t prev = base[0x8303B574]`, write `0`, call `__imp__sub_823886D8(ctx, base)` (so `823BB078` + `gfx_ResetUiRenderStates` run cleanly), and restore `base[0x8303B574] = prev`.
- **Single-frame step hold-to-repeat:** initial press steps 1 frame; holding Step button/key past `400 ms` steps once every `100 ms` (like `doa2u-re`).
- **Controller Photo button:** edge triggers `photo_cb_()` (which posts `TakePhoto()` to UI thread).

- [ ] **Step 2: Compose into `src/net/np_session.cpp`, `src/retail/rpo_match_hooks.cpp`, and `CMakeLists.txt`**

- In `src/net/np_session.cpp` (`REX_HOOK_RAW(sub_824F4498)`): call `doa4::freecam::runtime::OnFrameHead(base);` right before the unlocked-FPS gate, and set `ss.freecam_active = doa4::freecam::runtime::Active();`.
- In `src/retail/rpo_match_hooks.cpp` (`REX_HOOK_RAW(sub_824F31E8)`): after `__imp__sub_824F31E8(ctx, base);`, if `doa4::freecam::runtime::ShouldDoubleStep()`, save/restore `r3..r10` & `lr` and call `__imp__sub_824F31E8(ctx, base);` a second time (guarded by an in-call bool so it can never recurse).
- Add the new `.cpp` files to `DEADORALIVE4_HOST_SOURCES` in `CMakeLists.txt`.

- [ ] **Step 3: Commit**

```bash
git add src/doa4_freecam_runtime.h src/doa4_freecam_runtime.cpp src/net/np_session.cpp src/retail/rpo_match_hooks.cpp CMakeLists.txt
git commit -m "freecam: add guest camera, HUD-hide, frame-head, and 2x cadence hooks"
```

---

### Task 6: ImGui Controls HUD Overlay (`doa4_freecam_overlay`)

**Files:**
- Create: `src/doa4_freecam_overlay.h`
- Create: `src/doa4_freecam_overlay.cpp`
- Modify: `CMakeLists.txt` (add `src/doa4_freecam_overlay.cpp`)

**Interfaces:**
- Consumes: `doa4_freecam_runtime.h`, `doa4_freecam_binds.h`, `doa4_display.h`, `doa4_hotkeys.h`, `doa4_sdk.h`.
- Produces (in `namespace doa4`):
  - `class FreeCamOverlayDialog : public doa4::ui::ImGuiDialog`:
    - `explicit FreeCamOverlayDialog(rex::ui::IUISystem* ui);`
    - `bool NeedsContinuousPaint() const override { return false; }`
    - `void OnDraw(ImGuiIO& io) override;`

- [ ] **Step 1: Implement `src/doa4_freecam_overlay.h` and `src/doa4_freecam_overlay.cpp`**

- Query `freecam::runtime::GetHudSnapshot()`, `GetPadBinds()`, `GetKeyBinds()`, plus live `bind_doa4_freecam` and `bind_doa4_photo` cvars, and call `BuildHudView(...)`.
- Render two non-interactive, no-focus, no-decoration ImGui windows (`ImGuiWindowFlags_NoInputs | ImGuiWindowFlags_NoNav | ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_AlwaysAutoResize | ImGuiWindowFlags_NoSavedSettings`):
  1. Top-center compact status pill (`status_line`, semi-transparent dark background `0.65f` alpha, rounded corners).
  2. Bottom-left (or bottom-center wrapped strip) controls legend listing each `HudRow` (`control` highlighted in soft gold/cyan, `action` in crisp white), scaled with `display::MenuPx`.
- Because `CaptureGuestOutput` captures the guest backbuffer before ImGui draws, this overlay never appears in saved photos.

- [ ] **Step 2: Add `src/doa4_freecam_overlay.cpp` to `CMakeLists.txt` and commit**

```bash
git add src/doa4_freecam_overlay.h src/doa4_freecam_overlay.cpp CMakeLists.txt
git commit -m "freecam: add toggleable ImGui controls HUD overlay"
```

---

### Task 7: `DeadOrAlive4App` Wiring & Esc Menu Controls-Tab Free Camera Section

**Files:**
- Modify: `src/dead_or_alive_4_app.h`
- Modify: `src/doa4_menu.h`
- Modify: `src/doa4_menu.cpp`

**Interfaces:**
- Consumes: `doa4_freecam_runtime.h`, `doa4_freecam_overlay.h`, `doa4_freecam_binds.h`, `doa4_hotkeys.h`.
- Produces:
  - Global hotkey registration `bind_doa4_freecam` (`F1`) in `DeadOrAlive4App` (`PortBind` + `kDoa4Overlays`).
  - Raw pad feed & guest neutral-hold management (`SetUserNeutralHold(0..3, true)` while Free Camera is active; clean `CloseHold` handoff on exit so released buttons don't fire in-game).
  - Keyboard + right-mouse drag capture in `OnInputEvent` (global hotkeys take precedence; typing gate respected; events consumed while active).
  - `ManagedDialog<doa4::FreeCamOverlayDialog> freecam_overlay_` synced in `PadTick()` (attached only while `snap.active && snap.hud_visible`).
  - `MenuDialog::DrawFreeCameraSection()` inside `MenuDialog::DrawControlsTab()` (`doa4_menu.cpp`) with:
    - `"Enable Free Camera"` checkbox (`doa4_freecam_enabled`, calls `freecam::runtime::ReloadSettingsFromCvars()`).
    - Controller bindings table (click-to-listen on raw pad + `"L3+R3"` shortcut button on Toggle row + Clear + `"Reset Free Camera controller"` button, saves `doa4_freecam_pad_binds`).
    - Keyboard bindings table (click-to-listen on key press + Clear + `"Reset Free Camera keyboard"` button, saves `doa4_freecam_key_binds`; note referencing `Hotkeys` below for Toggle Free Camera and Take Photo).

- [ ] **Step 1: Wire Free Camera into `src/dead_or_alive_4_app.h`**

- In `OnInit` / overlay setup: register `PortBind("bind_doa4_freecam", [this] { ToggleFreeCam(); })`, add `{"doa4_freecam", {rex::VirtualKey::kF1}, ...}` to `kDoa4Overlays`, call `freecam::runtime::ReloadSettingsFromCvars()`, and install `SetPhotoCallback([this] { PostToUI([this] { TakePhoto(); }); })`.
- In `OnStop` / shutdown: call `freecam::runtime::Shutdown()`, release neutral hold, and reset `freecam_overlay_`.
- In `ToggleMenu` / `CloseMenu`: call `freecam::runtime::SetMenuSuspended(true/false)`.
- In `OnInputEvent(rex::InputEvent& e)`:
  - Keep existing `kFullscreen` repeat suppression and `keybind_guide` handling.
  - When `freecam::runtime::Active() && !menu_open_ && !setup_open_ && !IsTypingText()`:
    - On `kKeyDown` / `kKeyUp`: do NOT swallow global hotkeys (`Esc` menu, `bind_doa4_freecam`, `bind_doa4_photo`, `bind_doa4_fullscreen`, etc.); for all other keys pass `rex::KeyName(e.key)` to `freecam::runtime::HandleKeyEvent(...)` and set `e.handled = true` (blocks keyboard-as-controller from leaking to guest).
    - On mouse button/move (`kMouseDown` / `kMouseUp` / `kMouseMove` for RMB): pass delta to `freecam::runtime::HandleMouseDrag(...)`.
- In `PadTick()`:
  - Call `freecam::runtime::SetSessionLocked(SessionLocked())`.
  - For each connected slot `0..3`, call `freecam::runtime::FeedPadSample(...)` with raw pad state.
  - Sync `SetUserNeutralHold(slot, close_hold_.Holds(slot) || freecam_active)` (and when `freecam_active` transitions `true -> false`, arm `close_hold_` for any currently held buttons on the driving pad so exiting never fires a punch/kick/pause in-game!).
  - Sync `freecam_overlay_` attach/reset against `snap.active && snap.hud_visible && !menu_open_`.

- [ ] **Step 2: Add `DrawFreeCameraSection()` to `src/doa4_menu.h` and `src/doa4_menu.cpp`**

- Extend `MenuDialog::Listen` enum with `kFreeCamPad` and `kFreeCamKey`.
- Call `DrawFreeCameraSection()` inside `DrawControlsTab()` right before `DrawHotkeysSection()`.
- Reuse existing `PollPadListen` raw-pad edge detection for `kFreeCamPad` (mapping `rex::hid::PadControl` -> `freecam::PadToken`, plus detecting simultaneous `L3+R3` press as `kL3R3Chord`), saving via `SetPresentationSetting("doa4_freecam_pad_binds", SerializePadBinds(...), true)` and calling `freecam::runtime::ReloadSettingsFromCvars()`.
- Reuse existing key-listen event hook for `kFreeCamKey` (refusing mouse buttons, calling `AssignKeyBind`), saving via `SetPresentationSetting("doa4_freecam_key_binds", SerializeKeyBinds(...), true)` and calling `freecam::runtime::ReloadSettingsFromCvars()`.
- Disable Free Camera controls cleanly in online sessions (`Locked(online_view::Control::...)` note if online).

- [ ] **Step 3: Commit**

```bash
git add src/dead_or_alive_4_app.h src/doa4_menu.h src/doa4_menu.cpp
git commit -m "freecam: wire app input/HUD/neutral-hold and Controls-tab keybind UI"
```

---

### Task 8: Full Build, Host Test Suite & Verification

**Files:**
- Verify all modified and new files build cleanly and pass all host tests.

- [ ] **Step 1: Run all new and affected host test suites**

Run (in the feature worktree):
- `tests\host\run_freecam_test.bat`
- `tests\host\run_freecam_state_test.bat`
- `tests\host\run_freecam_binds_test.bat`
- `tests\host\run_hotkeys_test.bat`
- `tests\host\run_np_handoff_test.bat`
Expected: every suite exits 0 with 0 failures.

- [ ] **Step 2: Configure and build `dead_or_alive_4` (logged to file per `CLAUDE.md`)**

Run the repo's standard CMake/Ninja build (writing full output to a log file, never piped through `head`/`Select-Object -First`) and verify zero compiler errors, zero duplicate `REX_HOOK_RAW` linker errors, and a produced `dead_or_alive_4.exe`.

- [ ] **Step 3: Smoke-verify runtime behavior (muted, minimized/off-focus, no live DOA4 running)**

Check for any running DOA4 process first (`CLAUDE.md` rule 9). Run a short offline attract-demo smoke launch with Free Camera enabled to verify:
- Clean boot, zero crashes/asserts in `game.log`.
- `bind_doa4_freecam` registered without hotkey warnings.
- Toggling Free Camera attaches cleanly and restores state on exit (if testable via `DOA4_TEST_HOTKEY=bind_doa4_freecam@600,bind_doa4_photo@660,bind_doa4_freecam@720`).

- [ ] **Step 4: Present summary and verification evidence to the user**

Report exact test pass counts, build log outcome, and smoke-run results (no push/merge until user instructs).
