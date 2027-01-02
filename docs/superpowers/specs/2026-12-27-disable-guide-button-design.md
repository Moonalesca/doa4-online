# Disable Guide Button / PlayStation Touchpad Toggle — Design Spec

**Date:** 2026-12-27  
**Branch / Worktree:** `feat/0.4.49-disable-guide-button` (based off `0.4.49` `afa08b5b`, `C:\Users\fsop1\doa4\wt-0449-disable-guide`)  
**Size:** Small change (short design)

---

## 1. Intent & Why

Players using PlayStation 4 / PlayStation 5 controllers frequently bump the touchpad by accident during matches, which immediately pops open the DOA4 overlay menu. Adding a live toggle lets players disable the controller Guide / PlayStation touchpad menu trigger while keeping keyboard menu access (`Esc` / configured Menu hotkey).

---

## 2. Goals, Non-Goals, and Anti-Goals

### Goals
- Add a global, live-applied checkbox at the top of **Controls → Controller**: **`Disable Guide button / PlayStation touchpad`** (cvar `doa4_disable_guide_button`, default `false`).
- Suppress controller `kGuide` (`0x0400`) menu toggles across all 4 controller slots while enabled.
- Persist the toggle to `dead_or_alive_4.toml` offline and in DOA ONLINE rooms, and apply it in memory without mutating config during legacy P2P netplay sessions (`SetPresentationSetting`).
- Keep `GuideWatch` disarmed while disabled so re-enabling while a button is held never triggers a spurious menu toggle until released and pressed fresh.

### Non-Goals
- Separating PlayStation Touchpad from Guide/PS or Misc1/Share inside `rexglue-sdk` (no SDK change or `netplay_sdk.txt` bump).
- Disabling the keyboard Menu hotkey (`Esc` / `bind_doa4_menu`) or keyboard-as-controller `keybind_guide`.
- Per-player-slot toggles (this is a single global controller toggle).

### Anti-Goals
- Spurious menu toggles when unchecking the setting while Guide/Touchpad is held.
- Carrying this setting over `np_handoff` or failing `np_handoff_host_test`'s port cvar census.
- Clipping or causing horizontal scrolling in `MenuDialog` (`WidestRow()` must account for the new row).

---

## 3. Constraints

- Pinned SDK (`cb548b42`, `src/hid/sdl3/sdl3_input_driver.cpp`) collapses `SDL_GAMEPAD_BUTTON_GUIDE`, `SDL_GAMEPAD_BUTTON_MISC1` (Share/Create), and `SDL_GAMEPAD_BUTTON_TOUCHPAD` into `kPadGuide` (`0x0400`), and `IHidTitleControl::GetRawPadState()` preserves `kPadGuide` regardless of `hid.guide_button`.
- `src/doa4_pad_menu.{h,cpp}` must remain pure C++ (no SDK or ImGui includes) so `tests/host/run_pad_menu_test.bat` and Linux POSIX host tests compile it standalone.
- Every new cvar in `src/doa4_cvars.cpp` must be classified in `tests/host/np_handoff_host_test.cpp` (`kPortNotCarried`).

---

## 4. Approaches Considered

- **Option A (Chosen — `doa4-recomp` only):** Gate the `kGuide` menu trigger inside `doa4-recomp` across all 4 pad slots via a single global toggle (`doa4_disable_guide_button`). Disables Guide, Share/Misc1, and PlayStation Touchpad together without touching `rexglue-sdk` or bumping `netplay_sdk.txt`.
- **Option B (Not chosen — `rexglue-sdk` + `doa4-recomp`):** Split `SDL_GAMEPAD_BUTTON_TOUCHPAD` from `kPadGuide` in `rexglue-sdk` so only Touchpad could be disabled while keeping PS/Guide working. Rejected to avoid an SDK change and pin bump when disabling the controller menu trigger completely solves the player pain point.

---

## 5. Decided Design Details

- **Cvar (`src/doa4_cvars.cpp`):** `REXCVAR_DEFINE_BOOL(doa4_disable_guide_button, false, "DOA4", "Disable controller Guide button / PlayStation touchpad from opening the DOA4 menu")` — host-only, added to `kPortNotCarried` in `tests/host/np_handoff_host_test.cpp`.
- **Edge watcher (`src/doa4_pad_menu.{h,cpp}`):** Extend `GuideWatch::Step(bool guide_down, bool has_focus, bool enabled = true)`. When `!enabled`, disarm (`armed_ = false`) and return `false`. Existing 2-argument callers keep default `enabled = true`.
- **App wiring (`src/dead_or_alive_4_app.h`):** In `PadTick()`, query `!rex::cvar::Query<bool>("doa4_disable_guide_button")` once per tick and pass it as `enabled` to `guide_watch_[slot].Step(guide, focus, guide_enabled)`.
- **Menu UI (`src/doa4_menu.cpp`):** At the top of `DrawPadSection()` (above the `Player 1..4` radio buttons, followed by `ImGui::Spacing()`):
  - Checkbox label: `"Disable Guide button / PlayStation touchpad"`
  - Disabled note: `"Stops controller Guide, Share, and PS touchpad from opening this menu (Esc still works)."`
  - Saved via `SetPresentationSetting("doa4_disable_guide_button", disabled ? "true" : "false", false)`.
  - Both label and note measured in `MenuDialog::WidestRow()`.
