# Free Camera for Online Spectating (Camera-Only) — Design

Date: 2026-12-29
Base branch: `0.4.50` (`e2f80659`) -> worktree `wt-freecam-spectator`, branch `feat/0.4.50-freecam-spectator`
Status: Draft (awaiting user approval)

## Intent & Why

Allow players spectating fullscreen DOA ONLINE matches to use Free Camera (including setting/pinning a custom broadcast camera angle) while strictly preventing any pause, single-frame step, slow-motion, or fast-forward manipulation online and keeping fighters completely locked out.

## Goals, Non-Goals & Anti-Goals

- **Goals:**
  - Enable Free Camera during fullscreen DOA ONLINE spectating (`retail_online != 0`, `scene_state == 4`, `fight_state == 6`, `spectator_stream_state == 5`, `room_GetLocalLeaderState() == -1`, `any_view_active`, `!np_active`, `!session_locked`, `!rpo_rollback_active`).
  - Strictly camera-only online: ignore `doa4_freecam_pause_on_enter`, `TogglePause`, `RequestStepFrame`, and `StepSpeed` — never touch `0x82FCCC3F`, `0x830B8CBC`, transient fiber holds, timer freezes, XACT audio pause, subtitle freeze, `stream_clock`, or `double_step`.
  - Allow full 3D flight, look, roll, zoom, boost, take photo, hide/show Game HUD, Reset Camera, Toggle Controls HUD, and **Set Camera & Watch** (pinning via `Back` / `L`, returning controls for online chat / quit menu and resuming unlocked 120/240 FPS while holding the locked angle).
  - Hide Pause / Step / Speed rows in the Controls HUD during online spectating and display a spectator status header (`FREE CAM (SPECTATOR)`).
  - Auto-exit immediately (restoring DOA4's camera roll and 2D Game HUD) the moment the match ends, the spectator returns to the 3D lobby (`scene_state != 4` or `spectator_stream_state != 5`), or the local player becomes a fighter (`leader_state != -1` / `fight_state != 6` / `rpo_rollback_active`).
  - Suspend Free Camera flight and release RMB mouse lock while online chat typing (`T`) is open, and never hide DOA4's 2D HUD while the native pause/quit menu (`0x83033A7B != 0`) is open so `CLEAN` HUD never hides the leave-match dialog.
  - Update Esc -> Controls -> Free Camera checkbox copy to reflect offline + online spectating support (zero new cvars).
- **Non-Goals:**
  - Allowing Free Camera for active online fighters (in DOA ONLINE or PC netplay) or on the 3D avatar lobby PIP TV (`scene_state == 2`).
  - Any pause, single-frame step, slow-motion, or `2x` speed control while online.
  - Adding separate enable cvars or online-only keybind tables.
- **Anti-Goals:**
  - Never mutate simulation/timing state (`0x82FCCC3F`, `0x830B8CBC`, fiber task flags, timers, XACT, or rollback state) during online spectating.
  - Never leak Free Camera or a pinned camera into a player's own online match when their turn starts.
  - Never call guest functions (`sub_8243C3B0`) while holding `g_rt.mu`.

## Constraints

- Worktree `C:\Users\fsop1\doa4\wt-freecam-spectator`, branch `feat/0.4.50-freecam-spectator` off `0.4.50` (`e2f80659`).
- Cross-platform C++ (Windows, Linux, macOS), compiling with and without `DOA4_ROLLBACK`; no `rexglue-sdk` changes; no new cvars.
- Pure state/binding logic (`doa4_freecam_state.*`, `doa4_freecam_binds.*`) stays free of SDK/ImGui headers and covered by host tests.

## Approaches Considered

1. **Policy-driven `SessionState` (`kBlocked` / `kOfflineFull` / `kOnlineSpectator`) *(Selected)***
   - `SceneFreeCamPolicy(const SceneSnapshot&)` returns the exact eligibility policy; `SessionState` stores `time_controls_allowed_` (`true` only for `kOfflineFull`) and structurally blocks all pause/step/speed/audio/fiber outputs in `kOnlineSpectator`.
   - Trade-off: puts every online safety invariant in the pure host-tested state machine and HUD formatter (`BuildHudView`).
2. **Input-only filtering in `doa4_freecam_runtime.cpp` *(Rejected)***
   - Keeps `SessionState` unaware of online spectating and drops pause/step/speed inputs in runtime handlers.
   - Why rejected: leaves the no-pause/no-speed safety guarantee scattered across runtime input code instead of structurally enforced and unit-tested in `SessionState::StepFrame`.

## Decisions

- **Pinning while spectating (user approved):** Enabled (`Set Camera & Watch` via existing `Back` / `L` bind) so spectators can lock a custom angle, drop the Free Cam HUD, regain unlocked FPS + online chat / quit menu, and auto-clear at match end.
- **Fullscreen spectate only (user approved):** Allowed only when `scene_state == 4` (never 3D lobby PIP TV `scene_state == 2`).
- **Online chat & pause/quit menu safety (user approved):** Opening online chat (`T`) suspends Free Camera flight/RMB while typing; `OnRenderHudFrame` suppresses Game HUD hiding whenever `base[0x83033A7B] != 0`.
- **Esc menu copy (user approved):** Reuse `doa4_freecam_enabled`, updating labels to `"Enable Free Camera (offline & online spectating)"` and `"Pause match on Free Camera activation (offline only)"` (and matching layout-width probes in `doa4_menu.cpp`).

## Left to the Builder

- Exact enum/field names (`ScenePolicy`, `SceneSnapshot` spectator fields, `SetChatSuspended` / `input_suspended()`, `LiveHudSnapshot::time_controls_allowed`).
- Calling `sub_8243C3B0` (`room_GetLocalLeaderState`) outside `g_rt.mu` in `OnFrameHead` only when `retail_online != 0 && scene_state == 4 && fight_state == 6 && spectator_stream_state == 5`.
- Exact HUD status/row formatting when `time_controls_allowed == false` and host test coverage in `freecam_state_host_test.cpp` and `freecam_binds_host_test.cpp`.
