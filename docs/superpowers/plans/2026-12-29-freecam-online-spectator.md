# Free Camera for Online Spectating (Camera-Only) Implementation Plan

> **For agentic workers:** REQUIRED SUB-SKILL: Use superpowers:subagent-driven-development (recommended) or superpowers:executing-plans to implement this plan task-by-task. Steps use checkbox (`- [ ]`) syntax for tracking.

**Goal:** Enable Free Camera (including Set Camera / Pin) during fullscreen DOA ONLINE spectating while structurally blocking all pause, step-frame, slow-motion, and `2x` speed controls online and keeping active fighters and 3D lobby PIP TV strictly locked out.

**Architecture:** Introduce `ScenePolicy` (`kBlocked`, `kOfflineFull`, `kOnlineSpectator`) and `SceneFreeCamPolicy(const SceneSnapshot&)` in `doa4_freecam_state` driven by DOA4's canonical fullscreen spectator state (`retail_online != 0`, `scene_state == 4`, `fight_state == 6`, `spectator_stream_state == 5`, `leader_state == -1`, `any_view_active`, `!np_active`, `!session_locked`, `!rpo_rollback_active`). Store `time_controls_allowed_` inside `SessionState` so `kOnlineSpectator` structurally ignores `pause_on_enter`, `TogglePause`, `RequestStepFrame`, and `StepSpeed` and never writes pause/time-scale/audio/fiber/double-step actions, add `SetChatSuspended` + `ShouldHideGameHudNow`, update `BuildHudView` to hide time rows in spectator mode, and wire `doa4_freecam_runtime` (calling `sub_8243C3B0` outside `g_rt.mu`), `doa4_freecam_overlay`, `dead_or_alive_4_app.h`, and `doa4_menu.cpp`.

**Tech Stack:** C++20/23, ReXGlue SDK hooks (`REX_HOOK_RAW`), ImGui Controls HUD/Menu, standalone host unit test executables (`tests/host/run_freecam*_test.bat`).

**Spec:** [docs/superpowers/specs/2026-12-29-freecam-online-spectator-design.md](../specs/2026-12-29-freecam-online-spectator-design.md)

## Global Constraints

- Work exclusively in worktree `C:\Users\fsop1\doa4\wt-freecam-spectator` on branch `feat/0.4.50-freecam-spectator` (based off `0.4.50`).
- Strictly camera-only online: NEVER write `0x82FCCC3F`, `0x830B8CBC`, transient fiber holds, timer freezes, XACT audio pause, subtitle freeze, `stream_clock`, or `double_step` in `kOnlineSpectator`.
- Active online fighters (DOA ONLINE and PC netplay) and 3D avatar lobby PIP TV (`scene_state == 2`) remain strictly blocked.
- No `rexglue-sdk` changes, no new cvars; must compile cleanly with and without `DOA4_ROLLBACK`.
- Never call guest functions (`sub_8243C3B0`) while holding `g_rt.mu`.
- `doa4_freecam_state.*` and `doa4_freecam_binds.*` remain free of SDK/ImGui headers.
- Do not push; commit locally per task only when executing the approved plan.

## Review Focus

1. **Fighter / lobby PIP TV / match-end lockout:** Every single condition of `kOnlineSpectator` must be required — a DOA ONLINE fighter (`fight_state == 2` or `leader_state == 0/1` or `rpo_rollback_active == true`), 3D lobby PIP TV (`scene_state == 2`), match-end stream close (`spectator_stream_state == 0`), or PC netplay (`np_active` / `session_locked`) must return `kBlocked` and immediately force-exit any active/pinned spectator Free Camera back to `kOff`. (Pinned in Task 1 `TestOnlineSpectatorEligibilityAndLockout`.)
2. **Zero pause/speed mutation under spectator stalls or KO slow-motion:** Even when `doa4_freecam_pause_on_enter == true` and guest RAM holds `guest_pause_now == 1` (online spectator stall / native pause menu) or `guest_time_scale_now == 0.25f` (KO slow-mo), entering, toggling pause/step/speed, pinning, and exiting in `kOnlineSpectator` must never emit `write_pause`, `write_time_scale`, `freeze_timers`, `audio_paused`, `step_frame_now`, or `double_step`. (Pinned in Task 1 `TestOnlineSpectatorTimeControlsBlockedAndPin`.)
3. **Chat typing submit path (`Enter`) must un-suspend Free Camera:** Opening online chat (`OpenOnlineChatTyping`) suspends Free Camera flight/RMB via `SetChatSuspended(true)`; BOTH `CloseOnlineChatTyping()` AND the `EnsureChatOverlayAttached()` Enter-to-send callback (`dead_or_alive_4_app.h:4238`) must call `SetChatSuspended(false)` so sending a chat message never permanently freezes Free Camera flight. (Pinned in Task 1 `TestChatAndMenuSuspendIndependent` and wired in Task 3.)
4. **Native online pause/quit menu visible under `CLEAN` HUD:** When a spectator (or offline player) hides the Game HUD (`L3` / `U`) and opens DOA4's native pause/quit menu (`0x83033A7B != 0`), `ShouldHideGameHudNow` must return `false` so the leave-match/pause menu is never hidden behind `CLEAN` view. (Pinned in Task 1 `TestShouldHideGameHudNowRespectsPauseMenu` and wired in Task 3 `OnRenderHudFrame`.)
5. **Spectator Controls HUD hides dead time rows and relabels pin action:** When `time_controls_allowed == false`, `BuildHudView` must show `FREE CAM (SPECTATOR)` without `PAUSED` or speed tier, omit `Pause / Resume`, `Step +1 Frame`, and `Speed (0.25x-2x)` rows for both controller and keyboard, and label the pin row `"Set Camera & Watch"`. (Pinned in Task 2 `TestBuildHudViewSpectatorCameraOnly`.)

---

### Task 1: `ScenePolicy`, Spectator Time-Control Lockout, `SetChatSuspended`, and `ShouldHideGameHudNow`

**Files:**
- Modify: `src/doa4_freecam_state.h`
- Modify: `src/doa4_freecam_state.cpp`
- Test: `tests/host/freecam_state_host_test.cpp`

**Interfaces:**
- Consumes: existing `SceneSnapshot`, `SessionState`, `FrameActions`, `SessionMode` in `src/doa4_freecam_state.h`.
- Produces:
  - New `SceneSnapshot` fields (with offline-compatible zero defaults): `uint8_t fight_state = 0;`, `uint32_t spectator_stream_state = 0;`, `int32_t leader_state = 0;`, `bool rpo_rollback_active = false;`
  - `enum class ScenePolicy : uint8_t { kBlocked = 0, kOfflineFull = 1, kOnlineSpectator = 2 };`
  - `ScenePolicy SceneFreeCamPolicy(const SceneSnapshot& s);`
  - `bool ShouldHideGameHudNow(bool hide_game_hud, uint8_t pause_menu_active);`
  - New `SessionState` methods: `void SetChatSuspended(bool suspended);`, `bool chat_suspended() const;`, `bool input_suspended() const;`, `bool time_controls_allowed() const;`

- [ ] **Step 1: Write failing tests in `tests/host/freecam_state_host_test.cpp`**

Add helper `OnlineSpectator()` returning `SceneSnapshot{scene_state=4, retail_online=1, fight_state=6, spectator_stream_state=5, leader_state=-1, any_view_active=true}` and four test functions invoked from `main()`:

1. `TestOnlineSpectatorEligibilityAndLockout()`:
   - `SceneFreeCamPolicy(OfflineFight()) == ScenePolicy::kOfflineFull` and `SceneAllowsFreeCam(...) == true`.
   - `SceneFreeCamPolicy(OnlineSpectator()) == ScenePolicy::kOnlineSpectator` and `SceneAllowsFreeCam(...) == true`.
   - Mutating ANY single spectator requirement returns `ScenePolicy::kBlocked` and `!SceneAllowsFreeCam(...)`:
     - `scene_state = 2` (3D lobby PIP TV)
     - `scene_state = 3` (menu/select)
     - `fight_state = 2` (fighter round)
     - `spectator_stream_state = 0` (stream closed / match ended)
     - `leader_state = 0` (fighter) and `leader_state = 1` (leader fighter)
     - `rpo_rollback_active = true`
     - `np_active = true`
     - `session_locked = true`
     - `any_view_active = false`

2. `TestOnlineSpectatorTimeControlsBlockedAndPin()`:
   - Enter with `OnlineSpectator()`, `pause_on_enter = true` -> succeeds, `st.active()`, `!st.time_controls_allowed()`, `!st.paused()`, `st.speed() == SpeedTier::kNormal`.
   - Call `st.TogglePause()`, `st.RequestStepFrame()`, `st.StepSpeed(-1)`, `st.StepSpeed(+1)` -> assert `!st.paused()` and `st.speed() == SpeedTier::kNormal`.
   - Call `st.StepFrame(spec, true, /*guest_pause_now=*/1u, /*guest_time_scale_now=*/0.25f)` -> assert `a.active`, `a.camera_override`, `!a.write_pause`, `!a.write_time_scale`, `!a.freeze_timers`, `!a.audio_paused`, `!a.step_frame_now`, `!a.double_step`.
   - Toggle Game HUD (`st.ToggleGameHud()`), then `st.RequestPinAndPlay()`, then `st.StepFrame(spec, true, 1u, 0.25f)` -> assert `!a.active`, `a.camera_override`, `a.pinned`, `a.pinned_now`, `a.hide_game_hud`, `!a.write_pause`, `!a.write_time_scale`, `!a.freeze_timers`, `!a.audio_paused`, `!a.double_step`.
   - Re-enter from `kPinned` with `pause_on_enter = true` -> assert `st.active()`, `!st.paused()`, `!st.time_controls_allowed()`, `st.game_hud_hidden()` preserved.
   - Match ends (`spec_end.spectator_stream_state = 0u`) while `kPinned` (and in a second sub-case, player becomes a fighter `leader_state = 0, fight_state = 2`) -> assert `a.exited_now`, `a.exited_from_pinned`, `!a.camera_override`, `!a.hide_game_hud`, `!a.write_pause`, `!a.write_time_scale`, `st.mode() == SessionMode::kOff`.
   - Policy mismatch (`kOfflineFull -> kOnlineSpectator` directly without intermediate `kBlocked` tick) forces clean exit (`a.exited_now && !a.camera_override`).

3. `TestChatAndMenuSuspendIndependent()`:
   - Verify `input_suspended() == (menu_suspended() || chat_suspended())` across all 4 combinations (`(false,false)`, `(true,false)`, `(true,true)`, `(false,true)`), proving closing chat does not clear menu suspend and vice versa.

4. `TestShouldHideGameHudNowRespectsPauseMenu()`:
   - Assert `ShouldHideGameHudNow(false, 0) == false`, `ShouldHideGameHudNow(true, 0) == true`, `ShouldHideGameHudNow(true, 1) == false`, `ShouldHideGameHudNow(true, 2) == false`.

- [ ] **Step 2: Run host test to verify it fails**

Run: `cmd /c "cd /d C:\Users\fsop1\doa4\wt-freecam-spectator && tests\host\run_freecam_state_test.bat"`
Expected: FAIL to compile (`ScenePolicy`, `SceneFreeCamPolicy`, `SetChatSuspended`, `ShouldHideGameHudNow` undefined).

- [ ] **Step 3: Implement `ScenePolicy`, spectator gating, `SetChatSuspended`, and `ShouldHideGameHudNow` in `src/doa4_freecam_state.h` and `src/doa4_freecam_state.cpp`**

- Add the 4 fields to `SceneSnapshot`, define `ScenePolicy`, `SceneFreeCamPolicy`, `ShouldHideGameHudNow`, `SetChatSuspended`, `chat_suspended()`, `input_suspended()`, `time_controls_allowed()`.
- In `SessionState::TryEnter`: check `SceneFreeCamPolicy(s)`, set `time_controls_allowed_ = (policy == ScenePolicy::kOfflineFull)`, force `paused_ = false` when `!time_controls_allowed_`.
- In `TogglePause`, `RequestStepFrame`, `StepSpeed`: return early when `!time_controls_allowed_`.
- In `StepFrame`: trigger `must_exit` on `policy == ScenePolicy::kBlocked` OR `(policy == ScenePolicy::kOfflineFull) != time_controls_allowed_`. When `!time_controls_allowed_`, never call `RestorePauseAndSpeed()` and never set `write_pause`, `write_time_scale`, `freeze_timers`, `audio_paused`, `step_frame_now`, or `double_step`.

- [ ] **Step 4: Run `freecam_state_host_test` to verify it passes**

Run: `cmd /c "cd /d C:\Users\fsop1\doa4\wt-freecam-spectator && tests\host\run_freecam_state_test.bat"`
Expected: `PASSED: <N> checks, 0 failures`.

- [ ] **Step 5: Commit Task 1**

```powershell
git -C C:\Users\fsop1\doa4\wt-freecam-spectator add src/doa4_freecam_state.h src/doa4_freecam_state.cpp tests/host/freecam_state_host_test.cpp
@'
feat(freecam): add ScenePolicy online spectator eligibility, camera-only lockout, and chat suspend
'@ | git -C C:\Users\fsop1\doa4\wt-freecam-spectator commit -F -
```

---

### Task 2: Spectator Controls HUD Formatting in `doa4_freecam_binds`

**Files:**
- Modify: `src/doa4_freecam_binds.h`
- Modify: `src/doa4_freecam_binds.cpp`
- Test: `tests/host/freecam_binds_host_test.cpp`

**Interfaces:**
- Consumes: `BuildHudView` in `src/doa4_freecam_binds.h`.
- Produces:
  - `HudView BuildHudView(InputDevice dev, const PadBindTable& pad, const KeyBindTable& keys, std::string_view global_toggle_key, std::string_view global_photo_key, bool paused, SpeedTier speed, float fov_deg, float roll_deg, bool game_hud_hidden, bool time_controls_allowed = true);`

- [ ] **Step 1: Write failing test `TestBuildHudViewSpectatorCameraOnly()` in `tests/host/freecam_binds_host_test.cpp`**

Add `TestBuildHudViewSpectatorCameraOnly()` and invoke it from `main()`:
- Call `BuildHudView` with `time_controls_allowed = false` for both `InputDevice::kController` (`paused=true, speed=kHalf, game_hud_hidden=true`) and `InputDevice::kKeyboard` (`paused=false, speed=kDouble, game_hud_hidden=false`):
  - Assert `status_line` contains `"FREE CAM (SPECTATOR)"`, does NOT contain `"PAUSED"`, does NOT contain `"0.50x"` / `"1x"` / `"2x"`, and includes `"CLEAN"` iff `game_hud_hidden`.
  - Assert NO row's `action` contains `"Pause"`, `"Step"`, or `"Speed"`.
  - Assert controller rows contain `{control == "Back", action == "Set Camera & Watch"}`, `{control == "X", action == "Take Photo"}`, `{control == "L3", action == "Hide / Show Game HUD"}`, and `{control == "L3+R3", action == "Exit Free Cam"}`.
  - Assert keyboard rows contain `{control == "L", action == "Set Camera & Watch"}` and `{control == "F1", action == "Exit Free Cam"}`.

- [ ] **Step 2: Run host test to verify it fails**

Run: `cmd /c "cd /d C:\Users\fsop1\doa4\wt-freecam-spectator && tests\host\run_freecam_binds_test.bat"`
Expected: FAIL to compile (`BuildHudView` takes 10 arguments, 11 given).

- [ ] **Step 3: Update `BuildHudView` in `src/doa4_freecam_binds.h` and `src/doa4_freecam_binds.cpp`**

- Add `bool time_controls_allowed = true` parameter to `BuildHudView`.
- When `!time_controls_allowed`, format `status_line` as `"FREE CAM (SPECTATOR) | FOV %d deg | ROLL %+d deg%s"`, skip pushing the Pause, Step +1 Frame, and Speed rows, and push `"Set Camera & Watch"` for `kPinCam` (keeping `"Set Camera & Play"` when `time_controls_allowed == true`).

- [ ] **Step 4: Run `freecam_binds_host_test` to verify it passes**

Run: `cmd /c "cd /d C:\Users\fsop1\doa4\wt-freecam-spectator && tests\host\run_freecam_binds_test.bat"`
Expected: `PASSED: <N> checks, 0 failures`.

- [ ] **Step 5: Commit Task 2**

```powershell
git -C C:\Users\fsop1\doa4\wt-freecam-spectator add src/doa4_freecam_binds.h src/doa4_freecam_binds.cpp tests/host/freecam_binds_host_test.cpp
@'
feat(freecam): hide pause/step/speed rows in spectator Controls HUD
'@ | git -C C:\Users\fsop1\doa4\wt-freecam-spectator commit -F -
```

---

### Task 3: Runtime Spectator Detection, Chat/Pause-Menu Wiring, Overlay & Esc Menu Copy, and Verification

**Files:**
- Modify: `src/doa4_freecam_runtime.h`
- Modify: `src/doa4_freecam_runtime.cpp`
- Modify: `src/doa4_freecam_overlay.cpp`
- Modify: `src/dead_or_alive_4_app.h`
- Modify: `src/doa4_menu.cpp`

**Interfaces:**
- Consumes: Task 1 (`SceneSnapshot` spectator fields, `SceneFreeCamPolicy`, `ShouldHideGameHudNow`, `SessionState::{SetChatSuspended, input_suspended, time_controls_allowed}`) and Task 2 (`BuildHudView(..., time_controls_allowed)`).
- Produces:
  - `LiveHudSnapshot::time_controls_allowed` (default `true`)
  - `void doa4::freecam::runtime::SetChatSuspended(bool suspended);`

- [ ] **Step 1: Update `src/doa4_freecam_runtime.h` and `src/doa4_freecam_overlay.cpp`**

- Add `bool time_controls_allowed = true;` to `LiveHudSnapshot` and declare `void SetChatSuspended(bool suspended);` in `src/doa4_freecam_runtime.h`.
- Pass `snap.time_controls_allowed` to `freecam::BuildHudView(...)` in `src/doa4_freecam_overlay.cpp`.

- [ ] **Step 2: Wire spectator snapshot, `sub_8243C3B0` leader-state read, `SetChatSuspended`, and pause-menu HUD guard in `src/doa4_freecam_runtime.cpp`**

- Declare `REX_EXTERN(sub_8243C3B0);` and include `"retail/rpo_rollback_runtime.h"` under `#if defined(DOA4_ROLLBACK)`.
- Add `kFightStateAddr = 0x830ACF85u` and `kSpectatorStreamStateAddr = 0x833F9F00u`.
- Add `CallLocalLeaderState(PPCContext& ctx, uint8_t* base)` saving/restoring `PPCContext` + `fpscr.GetCSR()/SetCSR()` around `sub_8243C3B0(ctx, base)` (matching `rpo_ready_hooks.cpp:107-115`).
- In `OnFrameHead(PPCContext& ctx, uint8_t* base)`: BEFORE acquiring `g_rt.mu`, compute `int32_t leader_state = 0;` — only call `CallLocalLeaderState(ctx, base)` when `base[kSceneStateAddr] == 4u && base[kFightStateAddr] == 6u && LoadBeU32(base, kRetailOnlineAddr) != 0u && LoadBeU32(base, kSpectatorStreamStateAddr) == 5u`. Read `rpo_rb_active` (`doa4::rpo::rollback::Active()` under `#if defined(DOA4_ROLLBACK)`, else `false`). Pass both into `ReadSceneSnapshotLocked(...)` so `SceneSnapshot` has all 10 fields populated.
- Implement `SetChatSuspended(bool suspended)` (sets `g_rt.session.SetChatSuspended(suspended)`, clears `chord_filter` and held inputs when `suspended`).
- Switch `g_rt.session.menu_suspended()` to `g_rt.session.input_suspended()` in `BuildCombinedInputLocked`, `FilterGuestPadInput`, `FeedPadSample`, `HandleKeyEvent`, and `HandleMouseDrag`.
- Populate `s.time_controls_allowed = g_rt.session.time_controls_allowed();` in `GetHudSnapshot()`.
- In `OnRenderHudFrame(PPCContext& ctx, uint8_t* base)`: replace `g_hide_game_hud.load(std::memory_order_acquire)` with `ShouldHideGameHudNow(g_hide_game_hud.load(std::memory_order_acquire), base[kPauseMenuActiveAddr])`.

- [ ] **Step 3: Wire chat suspend in `src/dead_or_alive_4_app.h` and update Free Camera menu copy in `src/doa4_menu.cpp`**

- In `src/dead_or_alive_4_app.h`:
  - In `OpenOnlineChatTyping`: call `SetFreeCamMouseLock(false);` and `doa4::freecam::runtime::SetChatSuspended(true);`.
  - In `CloseOnlineChatTyping`: call `doa4::freecam::runtime::SetChatSuspended(false);`.
  - In `EnsureChatOverlayAttached` Enter-to-send callback (`if (chat_typing_.exchange(false, ...))`): call `doa4::freecam::runtime::SetChatSuspended(false);`.
  - In `ToggleFreeCam()`: add `|| chat_typing_.load(std::memory_order_acquire)` to the early-return guard.
- In `src/doa4_menu.cpp`:
  - Update `"Enable Free Camera (offline only)"` -> `"Enable Free Camera (offline & online spectating)"` at both the layout-width probe (line 1360) and `DrawFreeCameraSection()` (line 2226).
  - Update `"Pause match on Free Camera activation"` -> `"Pause match on Free Camera activation (offline only)"` at `DrawFreeCameraSection()` (line 2240) and add a width probe `w.push_back(toggle("Pause match on Free Camera activation (offline only)"));` beside line 1360.

- [ ] **Step 4: Run all host tests and compile all affected translation units with Clang 23**

1. Run host test suites:
   `cmd /c "cd /d C:\Users\fsop1\doa4\wt-freecam-spectator && tests\host\run_freecam_test.bat && tests\host\run_freecam_state_test.bat && tests\host\run_freecam_binds_test.bat && tests\host\run_hotkeys_test.bat && tests\host\run_graphics_test.bat"`
   Expected: every test suite prints `PASSED` / `all checks passed` with `0 failures`.
2. Compile all affected/dependent TUs (`doa4_freecam_state.cpp`, `doa4_freecam_binds.cpp`, `doa4_freecam_runtime.cpp` [with and without `DOA4_ROLLBACK`], `doa4_freecam_overlay.cpp`, `doa4_menu.cpp`, `doa4_teleport_light_hooks.cpp`, `rpo_match_hooks.cpp`, `net/np_session.cpp`, `main.cpp`) with Clang 23 `-Wall -Wextra` using `wt-0448-online-fixes`'s `win-amd64-release` flags.
   Expected: `COMPILE_RC=0`, zero errors and zero warnings in all modified Free Camera files.

- [ ] **Step 5: Commit Task 3**

```powershell
git -C C:\Users\fsop1\doa4\wt-freecam-spectator add src/doa4_freecam_runtime.h src/doa4_freecam_runtime.cpp src/doa4_freecam_overlay.cpp src/dead_or_alive_4_app.h src/doa4_menu.cpp
@'
feat(freecam): enable camera-only Free Camera during DOA ONLINE spectating
'@ | git -C C:\Users\fsop1\doa4\wt-freecam-spectator commit -F -
```
