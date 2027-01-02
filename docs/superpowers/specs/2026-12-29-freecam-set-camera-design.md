# Free Camera "Set Camera & Play" (Offline) — Design

Date: 2026-12-29
Issue: `dwreckgg/doa4-online#59` (fixed camera angle part only)
Base branch: `0.4.50` (`2480cd9e`) -> worktree `wt-freecam-set`, branch `feat/0.4.50-freecam-set`
Status: Draft (awaiting user approval)

## Intent & Why

Allow players in offline modes (Versus, Story Mode, Survival, Time Attack, Sparring, Watch/Replay, etc.) to enter Free Camera, frame an angle (optionally while paused), **set (pin) the camera**, and immediately return control to the game to keep fighting from that fixed viewpoint.

## Goals, Non-Goals & Anti-Goals

- **Goals:**
  - Dedicated remappable **Set Camera & Play** action inside Free Camera (default **`Back`** on controller, **`L`** on keyboard).
  - Pressing it exits Free Camera flight controls, unpauses the game (resuming fibers, timers, XACT audio/subtitles, and stream clock), resets time speed to `1x`, hides/detaches the Free Camera ImGui overlay, hands controller and keyboard input back to DOA4, and keeps `sub_8231A4D8` (`cam_BuildViewProjectionForSlot`) rendering from the locked pose.
  - Re-entering Free Camera (`L3+R3` / `F1`) while pinned picks up right at the locked pose so the player can adjust it, re-set it, reset to DOA4's view (`R3` / `R`), or press normal Exit (`L3+R3` / `F1`) to return to DOA4's normal camera.
  - Automatically clear the pinned camera and restore DOA4's camera (`saved_game_roll`) and 2D Game HUD whenever leaving an eligible scene (menus, character select, Story Mode stage/cutscene loads), entering any online session, or disabling Free Camera in the Esc menu.
- **Non-Goals:**
  - **No gameplay speed control:** speed (`0.25x` / `0.50x` / `2x`) is strictly scoped to active Free Camera flight and is always reset to `1x` on Set Camera & Play.
  - **Offline only:** online spectator Free Camera is a separate follow-up task and out of scope here.
- **Anti-Goals:**
  - Never leak the `Back` (or custom) button press into DOA4 (e.g. Sparring reset) on the frame Free Camera transitions to gameplay.
  - Never keep any ImGui overlay attached while fighting with a pinned camera (zero UI-thread presentation overhead).
  - Never add new cvars or break `np_handoff` / `hotkeys` census rules.

## Constraints

- Worktree `C:\Users\fsop1\doa4\wt-freecam-set`, branch `feat/0.4.50-freecam-set` off `0.4.50`.
- Cross-platform C++ (Windows, Linux, macOS); no `rexglue-sdk` changes.
- Pure state/binding logic (`doa4_freecam_state.*`, `doa4_freecam_binds.*`) remains free of SDK/ImGui headers and fully covered by host tests (`freecam_state_host_test`, `freecam_binds_host_test`).
- Existing `doa4_freecam_pad_binds` and `doa4_freecam_key_binds` serialization/deduplication handles the new action with backward compatibility for existing `dead_or_alive_4.toml` files.

## Approaches Considered

1. **Extend `SessionState` to a 3-state machine (`Off` / `Flying` / `Pinned`) *(Selected)***
   - `SessionState` owns the full lifecycle: `active()` remains true only in `Flying` (input capture, pause/step/speed, Free Cam overlay, unlocked-FPS stand-down), while `camera_override()` is true in `Flying` and `Pinned`, and `pinned()` is true in `Pinned`.
   - Trade-off: touches `doa4_freecam_state.*`, `doa4_freecam_runtime.*`, `doa4_freecam_binds.*`, `dead_or_alive_4_app.h`, and `np_session.cpp`, keeping every transition and restoration rule unit-tested in `freecam_state_host_test`.
2. **Separate pinned-camera latch in `doa4_freecam_runtime.cpp` *(Rejected)***
   - Leaves `SessionState` binary and tracks pinned state separately in `RuntimeState`.
   - Why rejected: duplicates scene-exit, online-lock, feature-disable, HUD, and `saved_game_roll` restoration logic inside mutex-guarded guest hooks outside the pure host-tested state machine.

## Decisions

- **Trigger & defaults (user approved):** Dedicated **Set Camera & Play** bind inside Free Camera (`Back` on controller, `L` on keyboard, remappable in Esc -> Controls -> Free Camera and shown in the Free Camera Controls HUD). Normal Exit (`L3+R3` / `F1`) keeps its existing behavior (returns to DOA4's camera).
- **Game HUD (`L3` / `U`) (user approved):** Preserve the player's chosen Game HUD visibility while pinned (visible by default unless explicitly hidden in Free Camera), and always restore it when the pinned camera clears.
- **Unlocked FPS (user approved):** Allowed during `Pinned` live fighting (since `runtime::Active()` is false and speed is `1x`); emit a 1-frame unlocked-FPS discontinuity if a pinned camera is cleared outside `Flying` (e.g. unchecking Free Camera in the Esc menu) so GPU extrapolation never blends across a sudden camera snap.
- **Match persistence (user approved):** Pinned camera persists across rounds, KO/victory poses, stage-tier transitions, and Sparring resets within a fight, and clears automatically on leaving the scene (menus, Story stage/cutscene loads), entering online, or disabling Free Camera.

## Left to the Builder

- Exact enum/method/field names in `SessionState`, `FrameActions`, `PadAction`/`KeyAction` (binding token IDs such as `pin_cam` in TOML serialization), and `doa4_freecam_runtime`.
- Exact synchronous pad-release filtering in `FilterGuestPadInput` (guest thread) paired with `freecam_exit_hold_` (UI thread) so pressing `Back` (or any remapped Set Camera button) never leaks even a single frame into DOA4.
- Exact Controls HUD row ordering/wording and host test cases in `tests/host/freecam_state_host_test.cpp` and `tests/host/freecam_binds_host_test.cpp`.
