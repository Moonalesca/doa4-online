# 0.4.26 Track A Design: ESC Menu Polish, Music Mute, Age Sync, and GitHub Star

**Branch:** `0.4.26` (off `0.4.25`)  
**Scope:** Track A of `0.4.26` (Track B covers Ultrawide 21:9/32:9 + Skippable Story Endings; Ray Tracing is deferred).

## Intent & Goals

Make the ESC overlay easier to navigate on dense tabs, add a one-click music-only mute toggle next to the Volume control, keep the ESC Extras Age slider aligned with DOA4's in-game Options Age setting, and add a subtle button to star `dwreckgg/doa4-online` on GitHub.

### Non-Goals
- Ultrawide rendering and skippable story endings (Track B).
- Ray tracing / screen-space GI (deferred).
- PowerShell launcher UI changes.

## Global Constraints
- Host-only cvars must never be carried into netplay handoffs and must be classified in `tests/host/np_handoff_host_test.cpp`.
- Online sessions and replays must keep `SessionBust` locked and must never write local profile/config choices (`doa4::language::SavesChoices`).
- DOA4's in-game profile Age byte (`*(u32*)0x83035CC8 + 0x1F`) must stay within `13..99`; values `< 13` fail `save_ValidateOptionBlockBytes` (`sub_82305CA0`) and index negatively in `ui_OptionPage13Draw` (`sub_823A3200`).
- Every new host test runner `tests/host/run_<name>_test.bat` must use the pinned LLVM toolchain, print `PASSED: N checks, 0 failures`, and be registered in `tests/host/posix_manifest.txt`.
- External URLs passed to `photo::OpenUrl` must pass the `owner/name` `[A-Za-z0-9._-]` character guard (same as `online_view::ReleasesPageUrl`).

## Approaches Considered & Chosen

### 1. Two-Way Age Sync
- **Option 1 (Chosen):** Keep the ESC Extras slider at `1..99` with its `Age:` checkbox so `1..12` reduced bust physics still work, while clamping writes to DOA4's in-game profile byte (`profile + 0x1F`) into `13..99`.
- **Option 2 (Rejected):** Restrict ESC to `13..99` (and remove the checkbox). Rejected because it removes existing `1..12` reduced-physics functionality.
- **Behavior (offline only; online/replay stays locked to `SessionBust`):**
  - **ESC → Game:** Dragging/saving the ESC slider or toggling `Age:` on queues `clamp(age, 13, 99)` to `profile + 0x1F` on the game thread (`Age:` off queues `18`).
  - **Game → ESC:** Hook `sub_8251E1C8` (Options page 13 handler). When `profile + 0x1F` changes from the baseline offline, queue a UI-thread save that sets `doa4_bust_age_on = true`, `doa4_bust_age = value`, and persists both via `SaveTomlKeys`.
  - **Profile Load (offline):** When the active profile pointer (`*(u32*)0x83035CC8`) transitions to a valid profile:
    - If `doa4_bust_age_on` is true → write `clamp(doa4_bust_age, 13, 99)` to `profile + 0x1F`.
    - Else if `doa4_bust_age < 1` (never saved in ESC) and `profile[0x1F]` is in `13..99` and `!= 17` (retail default) → adopt `profile[0x1F]` (set ESC `on = true`, `age = profile[0x1F]`, queue save).
    - Else → align `profile + 0x1F` to `18` in memory so Options matches ESC's default `18`.

### 2. Music-Only Mute Toggle
- **Chosen:** Hook DOA4's three per-tick sound-engine volume appliers (`sub_82771650`, `sub_827723A0`, `sub_82776988`) to temporarily zero `*(u32*)0x831A7AD8 + 0` (BGM category float) for the duration of each call using an atomic CAS restore when `doa4_mute_music` is true.
- **Rejected:** Zeroing `profile + 0x21` directly. Rejected because it overwrites the player's saved in-game BGM volume slider and can be persisted to the save file.
- **UI & Persistence:** Host-only bool cvar `doa4_mute_music` (default `false`). Rendered as a `Mute music` checkbox on the same line right next to the Volume slider's `Reset` button in the Game tab's Audio section. Saved via `SetPresentationSetting` (live online & offline; memory-only near an online session).

### 3. Collapsible Sections in the ESC Menu
- **Chosen:** Group dense sections under `ImGui::CollapsingHeader(..., ImGuiTreeNodeFlags_DefaultOpen)` matching the existing Free Camera binding headers:
  - **Game tab:** `Video`, `Audio`, `General` (Language, Start-up, Discord, Player name), `Files & Saves`
  - **Controls tab:** `Controller` (+ button guide), `Keyboard`, `Free Camera`, `Hotkeys`
  - **Extras tab:** `Vanilla DoA4 content only` stays visible at top, followed by `Unlocks`, `Game tweaks & Extra costumes`, `Physics`, `Imported costumes` (DOAX2 + DOA2U)
- **Rejected:** Splitting into more top-level tabs (harder to scan and breaks pad LB/RB tab muscle memory) or defaulting sections collapsed (hides primary controls on first open).
- **Details:** ImGui's window state storage remembers open/closed state in-process across ESC re-opens. `WidestRow()` continues measuring all rows so collapsing never jitters window width. Collapsing a Controls section cancels any active key/pad binding listen owned by that section.

### 4. Non-Intrusive GitHub Star Button
- **Chosen:** Add `online_view::RepoPageUrl(repo)` returning `https://github.com/<owner>/<repo>` with the same validation guard as `ReleasesPageUrl`. Render a subtle `Star on GitHub` button right-aligned in the ESC menu's bottom footer bar opposite `Close (Esc)` (visible on every tab with zero extra vertical height). Clicking defers `close_menu()` + `photo::OpenUrl(url)`.
- **Rejected:** A top banner or per-tab link (visually intrusive or hidden on one tab).
