# DOA4 Online Free-Roam Camera Mode — Design

Date: 2026-12-08
Base branch: `0.4.24` (`wt-041-rel`)
Status: Draft (pending builder check & user approval)

## 1. Intent & Why

Give Dead or Alive 4 Online (`0.4.24`) players a free-roam camera mode — inspired by [`NoRain211/doa2u-re`'s free camera](https://github.com/NoRain211/doa2u-re/blob/HEAD/docs/free-camera.md) — primarily for **exploring stages and taking high-quality photos**.

DOA4 players already have muscle memory from the retail game's brief post-match victory camera (`cam_StepFightCameraPadInput` @ `0x8231FA18`), where the analog sticks control movement/aim, **LT / RT** roll the camera, and **D-Pad Up / Down** zoom. The free-roam camera preserves that feel while giving full 3D flight across the entire stage, a speed boost for traversing large arenas, one-button full-quality photo capture (using DOA4 Online's existing **F12** pipeline), pause + single-frame step, time-speed controls (`0.25x`, `0.50x`, `1x`, `2x`), a toggleable on-screen controls HUD, and customizable bindings in the Esc menu's **Controls** tab.

## 2. Goals, Non-Goals, and Anti-Goals

### Goals
- **True 3D free-roam flight (full noclip)** that takes over DOA4's active camera view *after* `cam_PostProcessViewPosition` (`0x82319CC0`) and right before view/projection/frustum-plane construction (`cam_BuildViewProjectionForSlot` @ `0x8231A4D8`), so frustum culling, lighting, shadows, and reflections follow the free camera while bypassing all wall, floor, and ceiling collision clamps — players can fly freely through walls/floors to explore multi-tier stages (e.g., down to the bottom level of the Temple stage) and across stage transitions.
- **Smooth takeover & restore:** starts at the game camera's current eye, target, vertical FOV, and roll; base movement speed scales with initial eye-to-target distance and steps by real elapsed frame time (frame-rate independent); exiting restores the game's camera cleanly.
- **Retail-familiar default controls** with **LT / RT** preserved for camera roll, **D-Pad Up / Down** for FOV zoom, **Left/Right Stick** for horizontal flight and look, **LB / RB** for down/up, a hold-to-boost speed modifier, and all photography/time controls mapped onto the retail victory camera's unused buttons.
- **Full-quality photo button** wired directly to DOA4 Online's existing `TakePhoto()` (**F12**) path (`CaptureGuestOutput`), so saved photos are clean full-resolution renders with no ImGui controls HUD baked in.
- **Pause & 1-frame step** while keeping camera flight smooth at full frame rate.
- **Time-speed controls** supporting `0.25x`, `0.50x`, `1x`, and `2x` speed.
- **On-screen Controls HUD** that appears automatically when free roam is enabled, dynamically shows the active bindings + status (paused, speed, FOV, roll), and toggles visibility via **B** (controller) / **H** (keyboard).
- **In-game 2D HUD hide (clean view)** option so players can take uncluttered photos without life bars or timers.
- **Esc menu Controls tab integration** allowing players to toggle Free Camera (and its bindings) on/off, remap controller buttons and keyboard keys, and reset to defaults, persisted to `dead_or_alive_4.toml`.
- **Guest input isolation:** while free roam is active, the game sees a neutral controller and no leaked keyboard presses so camera buttons never trigger moves or the game's pause menu.
- **Online safety:** automatically disabled and impossible to activate during live online netplay matches (`doa4::np::Active()`, `SessionLocked()`, or retail online `0x8310B784 != 0`).

### Non-Goals
- Enabling free camera during live online matches (strictly out of scope to prevent peer desyncs).
- Injecting a "PHOTO MODE" entry into DOA4's native Xbox 360 pause menu (DOA4 Online already uses its own Esc menu and hotkeys).
- Keyframe camera paths, spline playback, or custom post-processing/DoF shader overrides.
- Modifying `rexglue-sdk` unless strictly necessary for `2x` cadence (prefer keeping all changes inside `doa4-recomp`).

### Anti-Goals
- **Online desyncs or hand-off breakage:** free-camera cvars must never be carried into online sessions; every new cvar/bind must be classified as host-only in `src/net/np_handoff.cpp`.
- **Leaking overlays into photos:** the controls HUD must never appear in saved photos.
- **Stuck game state on exit:** exiting free roam, disabling Free Camera in the Controls tab, leaving an eligible scene (returning to menus/loading), or entering an online session must never leave the game paused (`0x82FCCC3F`), stuck at non-`1.0` time scale (`0x830B8CBC`), with the 2D HUD hidden, or with controller slots stuck in neutral hold. While the Esc menu is open, the framed scene state (pause / slow-mo / 2D-HUD) stays intact behind the menu so tweaking settings does not ruin a lined-up shot, while free-cam flight input is suspended and the Esc menu's own pad navigation works normally *(agent call)*.
- **Idle performance cost:** when free roam is off, no ImGui dialog may remain attached (attaching an ImGui dialog routes presentation through the UI thread; use `ManagedDialog` with `NeedsContinuousPaint() == false` only while active, matching `NetOverlay` and `HitboxOverlayDialog`).

## 3. Codebase & Technical Constraints

- **Base branch & git policy:** base off `0.4.24` (`wt-041-rel`) in an isolated branch/worktree. Never commit or push without explicit user instruction or an approved plan step.
- **Cross-platform:** `0.4.24` builds on both Windows and Linux. Core free-camera logic, input mapping, HUD, and menu code must avoid Win32-only APIs and use `rex::ui`, `rex::hid`, `rex::netplay::IHidTitleControl`, and `<chrono>`.
- **Verified DOA4 guest memory & functions (from `re/`):**
  - Top-level scene state: `0x830AD1B2` (copied to `0x830318FB` each frame by `scene_FrameUpdateWithOnlineGuard` `0x82403200`): `1` = replay playback, `2` = retail online, `3` = selection/menus, `4` = fight scene (covers offline fights, training, attract demo fights, round transitions, KO, and victory poses via fight phase `0x82FCC952`).
  - Camera view array: `0x8320D110`, 5 slots, stride `0x10F0`. Per-slot fields:
    - `+0xA8`: eye `float[3]` (BE)
    - `+0xB8`: target `float[3]` (BE)
    - `+0xD8`: vertical FOV in radians `float` (BE)
    - `+0xDC`: roll in radians `float` (BE)
    - `+0xEF4` / `+0xEF8`: near / far clip `float` (BE)
    - `+0xEFC` (`0x8320E00C + n*0x10F0`): view active `uint8_t`
  - Active view index: `0x8321AF6D` (`uint8_t`).
  - Camera projection/view/frustum builder: `cam_BuildViewProjectionForSlot` (`sub_8231A4D8`, `r3 = view_ptr`), called once per active view per frame from `cam_UpdateAllViews` (`sub_82312980`, fiber task `0xB`). Currently **unhooked**.
  - Pause / freeze byte: `0x82FCCC3F` (`uint8_t`, `0` = running, non-zero = paused). Checked across fight, effect, timer, and fighter tasks; `cam_UpdateAllViews` (`sub_82312980`) and rendering continue running while paused.
  - Global time scale: `0x830B8CBC` (`float` BE, `1.0f` normal; `0.1f..1.0f` used natively by KO slow-motion `0x823F3880`). Per-frame `sub_82402FC8` detects changes against `0x830B8CDC` and updates frame delta `0x83033A10 = 0x830B8CB4 * 0x830B8CBC`.
  - In-game 2D HUD renderer: `ui_RenderHudFrame` (`sub_823886D8`, gated by `0x8303B574 != 0`). Currently **unhooked**.
  - Existing hooks that must be composed cleanly (not duplicated):
    - `sub_824F4498` (main-loop head) — hooked in `src/net/np_session.cpp`.
    - `sub_824F4878` (`game_UpdateFrame`) — hooked in `src/doa4_doa2u_hooks.cpp`.
    - `sub_8275AEE0` (`VdSwap` wrapper) — hooked in `src/doa4_photo_hook.cpp`.
- **Input & blocking in `0.4.24`:**
  - `rex::netplay::IHidTitleControl::GetRawPadState(slot)` reads raw physical controller state without blocking the UI thread.
  - `rex::netplay::IHidTitleControl::SetUserNeutralHold(slot, bool)` feeds a neutral controller to the guest without affecting `GetRawPadState`.
  - `DeadOrAlive4App::OnInputEvent(rex::InputEvent&)` receives keyboard and mouse events on the UI thread and can consume events (`e.handled = true`) so they don't reach the guest.
- **Unlocked FPS interaction (`src/doa4_unlocked_fps.h`):**
  - `SceneAllowsUnlocked` already gates on `pause_flag == 0` and `time_scale >= 0.99f`, and must also stand down whenever free roam is active so frame-prediction never fights camera takeover or speed changes.
- **Testing & census:**
  - Pure logic headers/sources (camera math, binding model, speed/pause/step controller, HUD formatter) must compile without SDK or ImGui headers and have host unit tests in `tests/host/`.
  - All new cvars (`doa4_cvars.cpp`) and hotkeys (`doa4_hotkeys.cpp`) must be classified in `src/net/np_handoff.cpp` so `np_handoff_host_test` and `hotkeys_host_test` stay green.

## 4. Approaches Considered

### Approach 1: Native Game Pause (`0x82FCCC3F`) & Time Scale (`0x830B8CBC`) + Host `2x` Cadence *(Selected)*
- **Camera:** Hook `cam_BuildViewProjectionForSlot` (`sub_8231A4D8`) to overwrite eye/target/FOV/roll right before view/projection/frustum-plane generation, restoring the game's saved roll on release.
- **Pause & 1-frame step:** Drive DOA4's own pause flag (`0x82FCCC3F`). Fighters, timers, and effects freeze cleanly while `cam_UpdateAllViews` and the renderer keep running at full frame rate for smooth camera flight. Stepping +1 frame clears `0x82FCCC3F` for one game tick and re-asserts it on the next frame head.
- **Slow motion (`0.25x`, `0.50x`):** Drive DOA4's built-in global time scale (`0x830B8CBC`), giving silky-smooth 60 fps interpolated slow-motion on fighters, hair, cloth, and particles.
- **Fast forward (`2x`):** Run at 2x simulation/frame cadence on the host side so every integer game tick executes cleanly without risking skipped move triggers or broken hitboxes from pushing the float time scale past `1.0`.
- **Trade-offs:** Safest with DOA4's 5-worker render pipeline, best visual quality for slow-motion photography, and smallest maintenance surface. Minor caveat: a few ambient stage animations or non-fight sequences may ignore `0x82FCCC3F` and keep moving gently while paused (acceptable; similar to swaying leaves in `doa2u-re`, and selective targeted supplements can be added later if needed).

### Approach 2: Fiber-Level Scene Freeze & Frame Cadence *(Rejected)*
- Intercept `DoFiberSwap` / `frame_RunFiberTaskTable` to skip simulation fibers on frozen/sub-rate frames (`0.25x` = 1 tick / 4 frames, `0.50x` = 1 tick / 2 frames, `2x` = 2 ticks / frame).
- **Why rejected:** Makes `0.25x` and `0.50x` animate at choppy 15/30 fps instead of smooth 60 fps slow-mo, and selectively skipping fibers around DOA4's 5-worker rendering pipeline risks stale pointers or hangs until every task slot is whitelisted.

### Approach 3: Unlock DOA4's Built-In Debug Camera (`+0xF0B` / `0x8231C468`) *(Rejected)*
- Enable the leftover Team Ninja debug camera in `cam_UpdateAllViews`.
- **Why rejected:** Hard-coded to legacy dev-kit raw-pad button combos; cannot cleanly support remapping, keyboard/mouse look, guest input blocking, speed boost, or Controls-tab integration.

## 5. User-Decided Design Details

### Entry, Scene Eligibility & Lifecycle
- **Stays live on entry:** activating free roam takes over the camera immediately while the game continues running; the player pauses/resumes manually (**Start** / **P**) whenever they want to line up a shot.
- **Controls HUD:** opens automatically when free roam is turned on; **B** (controller) / **H** (keyboard) toggles showing/hiding the controls HUD.
- **Online lock:** automatically disabled (and force-exited with full state restoration) during any live online session (`doa4::np::Active()`, `SessionLocked()`, or retail online `0x8310B784 != 0`).
- **Offline scene eligibility *(agent call)*:** allowed in offline 3D fight scenes (`0x830AD1B2 == 4`, covering fights, training, attract demo, KO, and post-match victory poses) and saved-replay playback (`0x830AD1B2 == 1` or `0x83036A30 != 0`) whenever an active camera view slot exists (`0x8320E00C + n*0x10F0 != 0`). Blocked on 2D menus, loading screens, character select portrait grids, and Photo Album so `SetUserNeutralHold` / `0x82FCCC3F` never traps UI or stalls loading.
- **Scene transitions *(agent call)*:** Free Roam **persists** across round-to-round transitions, **stage-tier transitions** (knockdowns/fall-throughs to lower levels), and `KO -> Victory` within a match (keeping the free camera's position and orientation without snapping back, and re-asserting the user's chosen speed if a round reset restores `0x830B8CBC = 1.0f`). Leaving an eligible scene (`0x830AD1B2` transitions out of fight/replay back to menus/select, or a replay exits) **auto-exits** Free Roam and restores `0x82FCCC3F`, `0x830B8CBC`, 2D HUD visibility, camera roll, and neutral-hold state.
- **Esc menu while in Free Roam *(agent call)*:** opening the Esc menu suspends Free Camera flight/action input so menu navigation works cleanly (keyboard and pad) while preserving the paused/slow-mo/2D-HUD state behind the menu so a lined-up shot isn't ruined. Closing the menu returns to Free Roam — unless the user disabled Free Camera in the Controls tab, which cleanly exits Free Roam and restores all game state.

### Default Controls (Remappable)

| Action | Default Controller | Default Keyboard |
|---|---|---|
| Move (horizontal) | **Left Stick** | **W A S D** |
| Look (turn / pitch) | **Right Stick** | **Arrow keys** / **Right-mouse drag** |
| Move Down / Up | **LB** / **RB** | **Q** / **E** |
| Roll Left / Right | **LT** / **RT** | **[** / **]** |
| Zoom (FOV) In / Out | **D-Pad Up / Down** | **Z** / **X** |
| Move Faster (hold) | **A** | **Shift** |
| Take Photo (`TakePhoto` / F12) | **X** | *(uses global Photo hotkey, default **F12**)* |
| Pause / Resume Game | **Start** | **P** |
| Step +1 Frame (while paused) | **Y** | **.** (period) |
| Speed Slower / Faster (`0.25x / 0.5x / 1x / 2x`) | **D-Pad Left / Right** | **-** / **=** |
| Toggle Controls HUD | **B** | **H** |
| Reset Camera to Game View | **R3** (Right Stick click) | **R** |

### Esc Menu — Controls Tab & Conflict Rules
- Add a **Free Camera** section in the Esc menu's **Controls** tab (`doa4_menu.cpp`):
  - Checkbox to enable/disable Free Camera keybinds (so players who don't use it never trigger it accidentally).
  - Remappable controller button and keyboard key rows for Free Camera actions (including the toggle-free-roam binding), plus a **Reset Free Camera controls** button.
  - All settings and bindings saved to `dead_or_alive_4.toml` and reloaded on startup.
- **Take Photo (`F12`) ownership & key-conflict rules *(agent call)*:**
  - Keyboard photo capture uses the existing global `bind_doa4_photo` hotkey (default **F12**) rather than duplicating a second keyboard "Take Photo" row; the Free Camera HUD reads and displays that current key dynamically, while the Free Camera section binds the **controller** photo button (default **X**).
  - **Toggle Free Camera** (keyboard, default **F1**) lives in `hotkeys::kHotkeys` and participates in normal `CurrentTables()` uniqueness checks against `kKeyRows` and `kHotkeys`.
  - **In-mode** Free Camera keyboard bindings (`W A S D`, `Arrows`, `Q/E`, `Z/X`, `Shift`, etc.) only act while Free Roam is active and guest input is isolated, so they may overlap `kKeyRows` (keyboard-as-controller) and are validated for uniqueness only within the Free Camera table itself.
  - While Free Roam is active, global system hotkeys (`Esc` menu, `bind_doa4_photo`, `bind_doa4_freecam`, `F11` fullscreen, etc.) take precedence over in-mode bindings so the player can never trap themselves.

## 6. Left to the Builder

The builder may decide the following technical details without coming back to the user, documenting each choice in the implementation plan:

1. **Toggle Free Roam default binding:** choose a conflict-free default toggle for both keyboard (e.g., **F1** in `doa4_hotkeys.cpp`) and controller (e.g., **Back** or **L3 + R3** chord — note **Back** is used by Training mode reset and **R3** is camera reset while flying, so a chord like **L3 + R3** or a dedicated remappable controller toggle is clean; mark as a builder call and make it remappable in the Controls tab).
2. **Clean-view (hide game 2D HUD) binding & behavior:** decide whether to expose a dedicated toggle action (e.g. **L3** on controller / **U** or paired with **H** cycle: HUD+GameUI -> GameUI only -> Clean view) and hook `sub_823886D8` (`ui_RenderHudFrame`) cleanly without breaking menu screens or fade transitions.
3. **Exact `2x` cadence mechanism:** verify in `0.4.24` the cleanest way to run `2x` speed without audio crackle, worker deadlock, or SDK modification (e.g., running an extra simulation step per frame vs. pacing override in the frame loop); document findings and ensure `1x` / `0.5x` / `0.25x` / `2x` all restore `0x830B8CBC = 1.0f` cleanly on exit and on round/scene resets (note the game itself resets `0x830B8CBC` to `1.0f` on round transitions, so re-assert the chosen slow-mo speed each frame while active).
4. **Camera math constants:** deadzones (e.g. `0.15` sticks, `0.05` triggers), pitch clamp (just under `±π/2`), FOV range (`0.05`–`2.6` rad), roll wrap (`[-π, π]`), boost multiplier (`4x`), mouse drag radians/pixel, and speed scaling factor relative to initial eye-to-target distance (starting from `doa2u-re`'s `free_camera.c` values, tuned for DOA4's world scale).
5. **View-slot selection:** follow active view `0x8321AF6D` (falling back to the first active slot `0..4` built in the frame), handling slot switches across scenes/replays cleanly.
6. **Multi-controller slot handling:** allow whichever connected controller toggled free roam (or Player 1 when toggled via keyboard) to drive the camera while holding all 4 pad slots neutral for the guest.
7. **Controls HUD visual layout:** compact, readable semi-transparent ImGui strip/panel scaled with `display::MenuPx`, showing active status (`FREE CAM | PAUSED / 0.5x / 2x | FOV | ROLL`) and the current controller or keyboard hints (auto-switching based on last input device used, like `doa2u-re`).
8. **Persistence format & cvar naming:** choose clean `doa4_freecam_*` cvar names (host-only in `np_handoff.cpp`), keybind serialization format in `dead_or_alive_4.toml`, and `doa4_hotkeys.cpp` integration (ensure `hotkeys_host_test` and `np_handoff_host_test` are updated).
