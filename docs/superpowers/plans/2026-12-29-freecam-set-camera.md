# Free Camera "Set Camera & Play" (Offline) Implementation Plan

> **For agentic workers:** REQUIRED SUB-SKILL: Use superpowers:subagent-driven-development (recommended) or superpowers:executing-plans to implement this plan task-by-task. Steps use checkbox (`- [ ]`) syntax for tracking.

**Goal:** Add a remappable **Set Camera & Play** action inside offline Free Camera (`Back` on controller / `L` on keyboard) that locks the current camera pose, unpauses at `1x` speed, detaches the Free Cam HUD, and returns full control to the game so players can continue fighting from that angle.

**Architecture:** Extend `doa4::freecam::SessionState` from a binary active flag to a 3-state machine (`kOff`, `kFlying`, `kPinned`) so `active()` stays true only while flying (input capture, pause/step/speed, Free Cam overlay, unlocked-FPS stand-down) while `camera_override()` stays true in both `kFlying` and `kPinned`. Add a pure `PadExitReleaseGuard` in `doa4_freecam_state` so guest pad reads synchronously drop held exit/pin buttons until release, add `PadAction::kPinCam` / `KeyAction::kPinCam` to the existing serialized binding tables, and wire `doa4_freecam_runtime` + `np_session` to preserve the camera pose while `kPinned` and emit a 1-frame unlocked-FPS discontinuity when a pinned camera clears outside `kFlying`.

**Tech Stack:** C++20/23, ReXGlue SDK hooks (`REX_HOOK_RAW`), ImGui Controls HUD/Menu, standalone host unit test executables (`tests/host/run_freecam*_test.bat`).

**Spec:** [docs/superpowers/specs/2026-12-29-freecam-set-camera-design.md](../specs/2026-12-29-freecam-set-camera-design.md)

## Global Constraints

- Work exclusively in worktree `C:\Users\fsop1\doa4\wt-freecam-set` on branch `feat/0.4.50-freecam-set` (based off `0.4.50`).
- Offline-only; online spectator Free Camera is out of scope for this plan.
- No gameplay speed control: transitioning `kFlying -> kPinned` always unpauses (when Free Cam owns pause) and resets time scale to `1.0f` / `double_step = false`.
- No `rexglue-sdk` modifications and no new cvars (reuse `doa4_freecam_pad_binds` and `doa4_freecam_key_binds`).
- Cross-platform C++ (Windows, Linux, macOS); `doa4_freecam_state.*` and `doa4_freecam_binds.*` must remain free of SDK/ImGui headers.
- Zero ImGui overlay attached while `kPinned` (`runtime::Active()` stays `false`).
- Do not push; commit locally per task only when executing the approved plan.

## Review Focus

1. **Sparring `Back` leak on transition frame:** Pressing `Back` (or a remapped button/trigger) to Set Camera & Play must never leak a 1-frame press into DOA4 between `OnFrameHead` and `PadTick`. (Pinned in Task 1 `TestPadExitReleaseGuard` and wired in Task 3 `FilterGuestPadInput`.)
2. **Legacy `dead_or_alive_4.toml` conflict with `Back` or `L`:** An existing config that bound another action to `Back` or `L` must deduplicate cleanly on load by clearing `kPinCam` to unbound rather than leaving duplicate bindings. (Pinned in Task 2 `TestPinCamLegacyConflictAndHud`.)
3. **Guest-owned pause preserved on Set Camera & Play:** If DOA4's own pause menu held `0x82FCCC3F = 1` before Free Camera paused, pressing Set Camera & Play must NOT clobber `0x82FCCC3F` to `0`, while Free-Cam-owned pause and `0.25x`/`0.50x`/`2x` speeds must always restore to unpaused `1x`. (Pinned in Task 1 `TestPinAndPlayStateTransitions`.)
4. **Forced clear while `kPinned`:** Leaving the scene (`scene_state == 3` or `any_view_active == false`), entering online (`np_active` / `session_locked` / `retail_online != 0`), or disabling `doa4_freecam_enabled` while `kPinned` must emit `exited_now = true`, `exited_from_pinned = true`, `camera_override = false`, and `hide_game_hud = false`. (Pinned in Task 1 `TestPinnedForcedClearAndDiscontinuity`.)
5. **Re-enter from `kPinned`, normal exit, and Exit-over-Pin race:** Re-entering Free Camera from `kPinned` must preserve `game_hud_hidden_` (and runtime must keep `cam_initialized` so pose does not snap), normal Exit from `kFlying` must clear to `kOff` (`exited_from_pinned = false`), and `RequestPinAndPlay()` followed by `RequestExit()` before `StepFrame` must honor Exit over Pin. (Pinned in Task 1 `TestPinAndPlayStateTransitions`.)

---

### Task 1: 3-State `SessionState` (`Off`/`Flying`/`Pinned`) and `PadExitReleaseGuard`

**Files:**
- Modify: `src/doa4_freecam_state.h`
- Modify: `src/doa4_freecam_state.cpp`
- Test: `tests/host/freecam_state_host_test.cpp`

**Interfaces:**
- Consumes: existing `SceneSnapshot`, `SpeedTier`, `InputDevice`, `SessionState`, `FrameActions` in `src/doa4_freecam_state.h`.
- Produces:
  - `inline constexpr uint32_t kExitReleaseMaxFrames = 30u;`
  - `inline constexpr uint8_t kExitReleaseTriggerThreshold = 30u;`
  - `class PadExitReleaseGuard` with `void ArmAll();`, `void ClearSlot(uint32_t user);`, `void ClearAll();`, `bool ShouldZeroPad(uint32_t user, uint16_t buttons, uint8_t lt, uint8_t rt, uint32_t frame);`
  - `enum class SessionMode : uint8_t { kOff = 0, kFlying = 1, kPinned = 2 };`
  - New `FrameActions` fields: `bool camera_override = false;`, `bool pinned = false;`, `bool pinned_now = false;`, `bool exited_from_pinned = false;`
  - New `SessionState` methods: `void RequestPinAndPlay();`, `SessionMode mode() const;`, `bool pinned() const;`, `bool camera_override() const;`
  - Updated `SessionState::TryEnter(...)` (accepts entry from `kOff` or `kPinned`, preserving `game_hud_hidden_` when re-entering from `kPinned`) and `SessionState::RequestExit()` (acts from `kFlying` or `kPinned` and cancels any pending pin).

- [ ] **Step 1: Write failing tests in `tests/host/freecam_state_host_test.cpp`**

Add three test functions and invoke them from `main()`:

1. `TestPinAndPlayStateTransitions()`:
   - Enter `kFlying` (`pause_on_enter = true`), step speed `-1` (`0.50x`), toggle `ToggleGameHud()`, call `StepFrame(fight, true, 0, 1.0f)` -> assert `a.active`, `a.camera_override`, `!a.pinned`, `a.write_pause && a.pause_value == 1`, `a.write_time_scale && Near(a.time_scale, 0.50f)`, `a.hide_game_hud`.
   - Call `st.RequestPinAndPlay()`, then `StepFrame(fight, true, 1, 0.50f)` -> assert `!a.active`, `a.camera_override`, `a.pinned`, `a.pinned_now`, `!a.exited_now`, `!a.exited_from_pinned`, `a.write_pause && a.pause_value == 0`, `a.write_time_scale && Near(a.time_scale, 1.0f)`, `!a.freeze_timers`, `!a.audio_paused`, `!a.double_step`, `a.hide_game_hud`, `!st.active()`, `st.pinned()`, `st.camera_override()`, `st.mode() == SessionMode::kPinned`.
   - Steady-state pinned tick `StepFrame(fight, true, 0, 1.0f)` -> assert `!a.active`, `a.camera_override`, `a.pinned`, `!a.pinned_now`, `!a.exited_now`, `!a.write_pause`, `!a.write_time_scale`, `a.hide_game_hud`.
   - Native pause / KO slow-mo during `kPinned`: `StepFrame(fight, true, /*guest_pause_now=*/1, /*guest_time_scale_now=*/0.25f)` -> assert `!a.write_pause`, `!a.write_time_scale`, `a.camera_override && a.pinned`.
   - Re-enter from `kPinned` via `TryEnter(fight, true, 2, InputDevice::kKeyboard, /*pause_on_enter=*/false)` -> assert `st.active()`, `!st.pinned()`, `st.camera_override()`, `st.game_hud_hidden()` preserved, `st.hud_visible()`, `st.speed() == SpeedTier::kNormal`, `st.pad_slot() == 2`.
   - Normal `RequestExit()` from `kFlying` -> `StepFrame` returns `!a.active`, `!a.camera_override`, `!a.pinned`, `a.exited_now`, `!a.exited_from_pinned`, `!a.hide_game_hud`, `st.mode() == SessionMode::kOff`.
   - Guest-owned pause (`guest_pause_now = 1` on entry with `pause_on_enter = true`) followed by `RequestPinAndPlay()` -> `StepFrame(fight, true, 1, 1.0f)` asserts `a.pinned_now`, `!a.write_pause`, `!a.freeze_timers`, `!a.audio_paused`.
   - 2x speed while `kFlying` followed by `RequestPinAndPlay()` -> `StepFrame(fight, true, 0, 1.0f)` asserts `a.pinned_now`, `!a.double_step`, `st.speed() == SpeedTier::kNormal`.
   - `RequestPinAndPlay()` followed by `RequestExit()` before `StepFrame` -> asserts `!a.camera_override`, `!a.pinned_now`, `a.exited_now`, `!a.exited_from_pinned`.
   - `RequestPinAndPlay()` while `kOff` or `kPinned` is a no-op.

2. `TestPinnedForcedClearAndDiscontinuity()`:
   - From `kPinned` (with `game_hud_hidden = true`), test each forced-clear trigger in its own sub-block:
     - Scene exit (`menu.scene_state = 3`) -> `exited_now && exited_from_pinned && !camera_override && !pinned && !hide_game_hud`, followed by an idle tick where `!exited_now && !exited_from_pinned`.
     - No active view (`any_view_active = false`) -> same assertions.
     - Online lock (`np_active = true`, `session_locked = true`, and `retail_online = 1`) -> same assertions.
     - Feature disabled (`feature_enabled = false`) -> same assertions.
     - Explicit `RequestExit()` while `kPinned` (e.g. `Shutdown()` / disable) -> same assertions.

3. `TestPadExitReleaseGuard()`:
   - Unarmed slot returns `false` even with buttons/triggers held.
   - `ArmAll()` with slot 0 holding `kBack` (`0x0020u`) across frames 10..12 returns `true` for slot 0 and immediately returns `false` (and disarms) for idle slot 2 `(0, 0, 0)`; same-frame duplicate poll on frame 10 returns `true` without double-counting; releasing slot 0 to `(0, 0, 0)` on frame 13 returns `false` and disarms; re-pressing `kBack` on frame 14 returns `false`.
   - `ArmAll()` with slot 1 holding `lt = 128` (`> 30`) returns `true` until `lt <= 30`, then disarms.
   - Safety cap: holding a button continuously for `kExitReleaseMaxFrames` distinct frames returns `true`, and frame `kExitReleaseMaxFrames + 1` disarms and returns `false`.
   - `ClearSlot(0)` / `ClearAll()` disarms immediately; out-of-range user (`>= 4`) safely returns `false`.

- [ ] **Step 2: Run host test to verify it fails**

Run: `cmd /c "cd /d C:\Users\fsop1\doa4\wt-freecam-set && tests\host\run_freecam_state_test.bat"`
Expected: FAIL to compile (`SessionMode`, `RequestPinAndPlay`, `PadExitReleaseGuard` undefined).

- [ ] **Step 3: Implement 3-state `SessionState` and `PadExitReleaseGuard` in `src/doa4_freecam_state.h` and `src/doa4_freecam_state.cpp`**

- Add `kExitReleaseMaxFrames = 30u`, `kExitReleaseTriggerThreshold = 30u`, and `PadExitReleaseGuard` (4 slots, per-slot `armed`, `has_frame`, `last_frame`, `frames_held`, `last_zeroed`).
- Replace `bool active_` / `bool was_active_` in `SessionState` with `SessionMode mode_ = SessionMode::kOff`, `bool was_override_ = false`, `bool pin_requested_ = false` (preserving `active()` == `mode_ == SessionMode::kFlying`).
- In `StepFrame`: check `must_exit` first (covers both `kFlying` and `kPinned`), then handle `pin_requested_` from `kFlying` (restores pause if Free Cam owned it, restores time scale to `1.0f` if modified or non-`1.0f`, clears timers/audio/double-step, preserves `game_hud_hidden_`, sets `mode_ = kPinned`, `out.pinned_now = true`), then steady-state `kPinned` (only `camera_override = true`, `pinned = true`, `hide_game_hud = game_hud_hidden_`), then existing `kFlying` logic with `out.camera_override = true`.

- [ ] **Step 4: Run `freecam_state_host_test` to verify it passes**

Run: `cmd /c "cd /d C:\Users\fsop1\doa4\wt-freecam-set && tests\host\run_freecam_state_test.bat"`
Expected: `PASSED: <N> checks, 0 failures` (all existing 289 checks + new checks).

- [ ] **Step 5: Commit Task 1**

```powershell
git -C C:\Users\fsop1\doa4\wt-freecam-set add src/doa4_freecam_state.h src/doa4_freecam_state.cpp tests/host/freecam_state_host_test.cpp
@'
feat(freecam): add 3-state SessionState (Off/Flying/Pinned) and PadExitReleaseGuard
'@ | git -C C:\Users\fsop1\doa4\wt-freecam-set commit -F -
```

---

### Task 2: `Set Camera & Play` Bindings and Controls HUD Row

**Files:**
- Modify: `src/doa4_freecam_binds.h`
- Modify: `src/doa4_freecam_binds.cpp`
- Test: `tests/host/freecam_binds_host_test.cpp`

**Interfaces:**
- Consumes: `PadAction`, `KeyAction`, `PadToken`, `BuildHudView` in `src/doa4_freecam_binds.h`.
- Produces:
  - `PadAction::kPinCam` (id `"pin_cam"`, label `"Set Camera & Play"`, default `PadToken::kBack`)
  - `KeyAction::kPinCam` (id `"pin_cam"`, label `"Set Camera & Play"`, default `"L"`)
  - Controls HUD row `"Set Camera & Play"` in `BuildHudView` for both controller and keyboard, immediately above `"Exit Free Cam"`.

- [ ] **Step 1: Write failing tests in `tests/host/freecam_binds_host_test.cpp`**

- In `TestDefaultTablesMatchSpec()`: assert `pad.bind[size_t(PadAction::kPinCam)] == PadToken::kBack` and `keys.bind[size_t(KeyAction::kPinCam)] == "L"`.
- Add `TestPinCamLegacyConflictAndHud()`:
  - Verify `PadActionLabel(PadAction::kPinCam)` and `KeyActionLabel(KeyAction::kPinCam)` are `"Set Camera & Play"`.
  - Round-trip remapping `kPinCam` to `PadToken::kStart` (swapping with `kPause`) and `"K"`, verifying `Serialize*` emits `pin_cam=...` and `Parse*` restores the exact table.
  - Legacy TOML backward compatibility: `ParsePadBinds("boost=Back")` binds `kBoost == PadToken::kBack` and clears `kPinCam == PadToken::kNone` (no duplicate); `ParseKeyBinds("pause=L")` binds `kPause == "L"` and clears `kPinCam == ""`.
  - `BuildHudView` for controller includes a row with `control == "Back"` and `action == "Set Camera & Play"`, and for keyboard includes `control == "L"` and `action == "Set Camera & Play"`.
- Call `TestPinCamLegacyConflictAndHud()` from `main()`.

- [ ] **Step 2: Run host test to verify it fails**

Run: `cmd /c "cd /d C:\Users\fsop1\doa4\wt-freecam-set && tests\host\run_freecam_binds_test.bat"`
Expected: FAIL to compile (`kPinCam` not a member of `PadAction` / `KeyAction`).

- [ ] **Step 3: Implement `kPinCam` in `src/doa4_freecam_binds.h` and `src/doa4_freecam_binds.cpp`**

- Add `kPinCam` before `kCount` in `PadAction` and `KeyAction`.
- Add `{"pin_cam", "Set Camera & Play", PadToken::kBack}` to `kPadActions` and `{"pin_cam", "Set Camera & Play", "L"}` to `kKeyActions`.
- Add `v.rows.push_back({P(PadAction::kPinCam), "Set Camera & Play"});` and `v.rows.push_back({K(KeyAction::kPinCam), "Set Camera & Play"});` in `BuildHudView` directly above the `"Exit Free Cam"` row.

- [ ] **Step 4: Run `freecam_binds_host_test` to verify it passes**

Run: `cmd /c "cd /d C:\Users\fsop1\doa4\wt-freecam-set && tests\host\run_freecam_binds_test.bat"`
Expected: `PASSED: <N> checks, 0 failures`.

- [ ] **Step 5: Commit Task 2**

```powershell
git -C C:\Users\fsop1\doa4\wt-freecam-set add src/doa4_freecam_binds.h src/doa4_freecam_binds.cpp tests/host/freecam_binds_host_test.cpp
@'
feat(freecam): add remappable Set Camera & Play bindings (Back / L) and HUD row
'@ | git -C C:\Users\fsop1\doa4\wt-freecam-set commit -F -
```

---

### Task 3: Runtime Wiring, Camera Pose Persistence, Exit-Release Guard, and Full Verification

**Files:**
- Modify: `src/doa4_freecam_runtime.h`
- Modify: `src/doa4_freecam_runtime.cpp`
- Modify: `src/net/np_session.cpp:3700-3708`

**Interfaces:**
- Consumes: Task 1 (`SessionState::RequestPinAndPlay`, `SessionState::pinned`, `SessionState::camera_override`, `FrameActions::camera_override`, `FrameActions::pinned`, `FrameActions::pinned_now`, `FrameActions::exited_from_pinned`, `PadExitReleaseGuard`) and Task 2 (`PadAction::kPinCam`, `KeyAction::kPinCam`).
- Produces:
  - `bool doa4::freecam::runtime::Pinned();`
  - `bool doa4::freecam::runtime::CameraOverride();`
  - `bool doa4::freecam::runtime::TakeCameraDiscontinuity();`

- [ ] **Step 1: Add runtime API declarations in `src/doa4_freecam_runtime.h`**

Declare `bool Pinned();`, `bool CameraOverride();`, and `bool TakeCameraDiscontinuity();` alongside `bool Active();`.

- [ ] **Step 2: Wire `kPinned` lifecycle, pose persistence, and `PadExitReleaseGuard` in `src/doa4_freecam_runtime.cpp`**

Implement the exact runtime wiring:
- Add `PadExitReleaseGuard exit_guard{};` to `RuntimeState` and atomics `g_camera_override{false}`, `g_pinned{false}`, `g_cam_discontinuity{false}`.
- `TryToggleLocked(int slot, InputDevice dev)`:
  - When `g_rt.session.active()`: request exit, clear held inputs, return `false`.
  - When entering (`kOff` or `kPinned`): capture `const bool was_pinned = g_rt.session.pinned();` before `TryEnter(...)`; only reset `g_rt.cam_initialized = false;` when `!was_pinned` so re-entering from `kPinned` keeps the exact locked camera pose, `flown_view`, and `saved_game_roll`. Clear `g_rt.chord_filter.ClearAll()` and `g_rt.exit_guard.ClearAll()`. Store `g_camera_override = true`, `g_pinned = false`, `g_active = true`.
- `ReloadSettingsFromCvars()`: if `!enabled && g_rt.session.camera_override()`, call `g_rt.session.RequestExit()`.
- `ClearPadSample(slot, disconnected)`: on disconnect, also call `g_rt.exit_guard.ClearSlot(uint32_t(slot))`.
- `SetWindowFocused(focused)`: on `!focused`, also call `g_rt.exit_guard.ClearAll()`.
- `FilterGuestPadInput(user, gamepad_be12, frame)`:
  - When `g_rt.session.active()`: clear `chord_filter` for `user`, zero pad, return.
  - Read `buttons`, `lt`, `rt`; if `g_rt.exit_guard.ShouldZeroPad(user, buttons, lt, rt, frame)`, clear `chord_filter` for `user`, zero pad, and return before evaluating toggle/passing input to DOA4.
- `FeedPadSample(...)`: handle `if (Edge(PadAction::kPinCam))` -> call `g_rt.session.RequestPinAndPlay()`, `ClearHeldInputsLocked()`, and log `[doa4][FREECAM] set camera & play requested (slot={})`.
- `HandleKeyEvent(...)`: handle `if (down && !repeat && act == KeyAction::kPinCam)` -> call `g_rt.session.RequestPinAndPlay()`, `ClearHeldInputsLocked()`, and log `[doa4][FREECAM] set camera & play requested (kbd)`.
- `OnFrameHead(...)`:
  - If `act.pinned_now`: keep `cam_initialized`/`cam`/`flown_view`/`saved_game_roll`, call `g_rt.exit_guard.ArmAll()`, `ClearHeldInputsLocked()`, log `[doa4][FREECAM] camera set & play resumed (pause={} scale={:.2f} hud_hidden={})`.
  - If `act.exited_now`: restore `saved_game_roll`, clear `cam_initialized`/`flown_view`/`reset_pending`/`ClearHeldInputsLocked()`; if `!act.exited_from_pinned`, call `g_rt.exit_guard.ArmAll()`; if `act.exited_from_pinned`, set `g_cam_discontinuity.store(true, std::memory_order_release)`.
  - Publish `g_active`, `g_pinned`, `g_camera_override`, `g_double_step`, `g_freeze_timers`, `g_hide_game_hud`.
- `OnBuildViewProjection(...)`:
  - Gate early return on `!g_camera_override.load(std::memory_order_acquire)` instead of `!g_active`.
  - Gate takeover block on `g_rt.session.camera_override() && is_target_slot`.
  - Inside `if (g_rt.cam_initialized)`: run `BuildCombinedInputLocked()` + `StepCamera(...)` **only** when `g_rt.session.active()`; always write `position`, `ComputeTarget`, `fov`, and `roll` to `view_ptr`.
- `Shutdown()`: clear `exit_guard`, reset `g_camera_override`, `g_pinned`, `g_cam_discontinuity`.
- Define `Pinned()`, `CameraOverride()`, and `TakeCameraDiscontinuity()`.

- [ ] **Step 3: Hook `TakeCameraDiscontinuity()` into unlocked-FPS scene gate in `src/net/np_session.cpp`**

In `REX_HOOK_RAW(sub_824F4498)` right alongside `TakeSpectatorDiscontinuity()`:
```cpp
if (doa4::rpo::match::TakeSpectatorDiscontinuity() ||
    doa4::freecam::runtime::TakeCameraDiscontinuity()) {
  allows = false;
}
```

- [ ] **Step 4: Run all relevant host tests and verify full Windows binary build**

1. Run Free Camera, handoff, and hotkeys host tests:
   `cmd /c "cd /d C:\Users\fsop1\doa4\wt-freecam-set && tests\host\run_freecam_test.bat && tests\host\run_freecam_state_test.bat && tests\host\run_freecam_binds_test.bat && tests\host\run_np_handoff_test.bat && tests\host\run_hotkeys_test.bat"`
   Expected: every test suite prints `PASSED: ... 0 failures`.
2. Verify `dead_or_alive_4.exe` compiles and links cleanly in `wt-freecam-set` (using the repo's `win-amd64-release` CMake configuration with `REXSDK_DIR=C:/Users/fsop1/doa4/sdk-0449`, `REXGLUE_SKIP_CODEGEN=ON`, `DOA4_UNIFIED_ROLLBACK=ON`).
   Expected: exit code 0, zero compiler/linker errors in modified translation units (`doa4_freecam_state.cpp`, `doa4_freecam_binds.cpp`, `doa4_freecam_runtime.cpp`, `doa4_menu.cpp`, `np_session.cpp`, `main.cpp`).

- [ ] **Step 5: Commit Task 3 (and approved spec/plan docs if uncommitted)**

```powershell
git -C C:\Users\fsop1\doa4\wt-freecam-set add src/doa4_freecam_runtime.h src/doa4_freecam_runtime.cpp src/net/np_session.cpp
@'
feat(freecam): wire Set Camera & Play pose persistence and pad exit-release guard
'@ | git -C C:\Users\fsop1\doa4\wt-freecam-set commit -F -
```
