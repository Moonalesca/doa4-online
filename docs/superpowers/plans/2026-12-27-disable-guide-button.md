# Disable Guide Button / PlayStation Touchpad Implementation Plan

> **For agentic workers:** REQUIRED SUB-SKILL: Use superpowers:subagent-driven-development (recommended) or superpowers:executing-plans to implement this plan task-by-task. Steps use checkbox (`- [ ]`) syntax for tracking.

**Goal:** Add a live global toggle in **Controls → Controller** (`doa4_disable_guide_button`) that disables controller Guide / Share / PlayStation touchpad presses from opening or closing the DOA4 overlay menu.

**Architecture:** Extend the pure, SDK-free `doa4::pad_menu::GuideWatch::Step` helper with an `enabled` gate (default `true`) that disarms the watcher whenever disabled, then define the host-only `doa4_disable_guide_button` cvar, pass `!doa4_disable_guide_button` from `DeadOrAlive4App::PadTick()`, expose the checkbox and note at the top of `MenuDialog::DrawPadSection()` (measured in `WidestRow()`), and classify the cvar in `np_handoff_host_test.cpp`.

**Tech Stack:** C++23 (`clang-cl` / `clang++`), Dear ImGui (`src/doa4_menu.cpp`), ReXGlue cvars (`src/doa4_cvars.cpp`), CMake + Ninja, standalone C++ host tests (`tools/run_host_tests.py`).

**Spec:** [docs/superpowers/specs/2026-12-27-disable-guide-button-design.md](../../specs/2026-12-27-disable-guide-button-design.md)

## Global Constraints

- `doa4-recomp` only: zero changes to `rexglue-sdk` or `netplay_sdk.txt`.
- Cvar name is `doa4_disable_guide_button`, type `bool`, default `false`, host-only (`kPortNotCarried`, never carried in `np_handoff`, never in `IsSessionLocalKey`).
- `src/doa4_pad_menu.{h,cpp}` remains pure C++ with no SDK or ImGui includes.
- Exact UI copy:
  - Checkbox: `"Disable Guide button / PlayStation touchpad"`
  - Note: `"Stops controller Guide, Share, and PS touchpad from opening this menu (Esc still works)."`
- Placement: top of **Controls → Controller**, above the per-player `Player 1..4` radio buttons, saved live via `SetPresentationSetting`.
- Keyboard Menu hotkey (`Esc` / `bind_doa4_menu`) and keyboard-mode `keybind_guide` remain unchanged.

## Review Focus

1. **Re-enabling while Guide/Touchpad is currently held:** Unchecking the toggle while the button is held down must NOT open/close the menu until the button is released and pressed fresh. Pinned in Task 1 (`guide_reenable_while_held_does_not_toggle_until_released`).
2. **Presses while disabled are ignored across focus changes:** Pressing, holding, and releasing while disabled (focused or unfocused) must never trigger and never leave stale armed state behind. Pinned in Task 1 (`guide_disabled_ignores_presses_and_rearms_after_reenable`).
3. **Re-enabling while button is released works on next press:** After toggling disabled→enabled with the button up, the very first idle poll re-arms `GuideWatch` so the next press toggles immediately. Pinned in Task 1 (`guide_disabled_ignores_presses_and_rearms_after_reenable`).
4. **Menu width calculation (`WidestRow`) prevents clipping/horizontal scroll:** Both `toggle(kDisableGuideLabel)` and `text(kDisableGuideNote)` are measured in `MenuDialog::WidestRow()` so the dialog widens if needed on any font scale. Verified in Task 2.
5. **Netplay cvar census & session safety:** `doa4_disable_guide_button` is listed in `kPortNotCarried` (not carried, not session-local) and written via `SetPresentationSetting` so legacy P2P sessions update memory without dirtying `dead_or_alive_4.toml`. Pinned in Task 2 (`np_handoff` host test).

---

### Task 1: Add `enabled` gate to `doa4::pad_menu::GuideWatch` with TDD host tests

**Files:**
- Modify: `src/doa4_pad_menu.h:28-39`
- Modify: `src/doa4_pad_menu.cpp:6-15`
- Test: `tests/host/pad_menu_host_test.cpp:138-146,1029-1040`

**Interfaces:**
- Consumes: existing `doa4::pad_menu::GuideWatch` class.
- Produces: `bool doa4::pad_menu::GuideWatch::Step(bool guide_down, bool has_focus, bool enabled = true);`

- [ ] **Step 1: Write the failing host tests in `tests/host/pad_menu_host_test.cpp`**

Add two test functions directly after `guide_held_at_creation_never_toggles_until_released()` and register both in `main()`:

```cpp
static void guide_disabled_ignores_presses_and_rearms_after_reenable() {
  GuideWatch g;
  CHECK(!g.Step(false, true, true));   // armed
  CHECK(!g.Step(true, true, false));   // press while disabled: ignored, disarmed
  CHECK(!g.Step(false, true, false));  // release while disabled: stays disarmed
  CHECK(!g.Step(true, true, false));   // second press while disabled: ignored
  CHECK(!g.Step(false, false, false)); // unfocused release while disabled: stays disarmed
  CHECK(!g.Step(false, true, true));   // re-enabled while up: re-arms on first idle tick
  CHECK(g.Step(true, true, true));     // fresh press now toggles
}

static void guide_reenable_while_held_does_not_toggle_until_released() {
  GuideWatch g;
  CHECK(!g.Step(false, true, true));   // armed
  CHECK(!g.Step(false, true, false));  // disabled while up: disarmed
  CHECK(!g.Step(true, true, false));   // pressed while disabled
  CHECK(!g.Step(true, true, true));    // re-enabled while still held: must not toggle
  CHECK(!g.Step(true, true, true));    // still held: must not toggle
  CHECK(!g.Step(false, true, true));   // released: re-arms
  CHECK(g.Step(true, true, true));     // fresh press toggles
}
```

- [ ] **Step 2: Run `pad_menu` host test to verify it fails to compile**

Run:
```powershell
py -3 -I tools/run_host_tests.py --only pad_menu
```
Expected: FAIL (no matching `GuideWatch::Step` overload taking 3 arguments).

- [ ] **Step 3: Implement the `enabled` parameter in `src/doa4_pad_menu.h` and `src/doa4_pad_menu.cpp`**

In `src/doa4_pad_menu.h`, update `GuideWatch::Step` signature and doc comment:
```cpp
bool Step(bool guide_down, bool has_focus, bool enabled = true);
```
In `src/doa4_pad_menu.cpp`, handle `!enabled` at the top of `GuideWatch::Step`: set `armed_ = false` and return `false` before the existing release/edge logic.

- [ ] **Step 4: Run `pad_menu` host test to verify it passes**

Run:
```powershell
py -3 -I tools/run_host_tests.py --only pad_menu
```
Expected: `pad_menu: passed 450` (436 existing + 14 new checks), `1 passed, 0 failed`.

- [ ] **Step 5: Commit Task 1**

```powershell
git add src/doa4_pad_menu.h src/doa4_pad_menu.cpp tests/host/pad_menu_host_test.cpp
git commit -m "feat(input): add enabled gate to GuideWatch with safe disarm on disable"
```

---

### Task 2: Wire `doa4_disable_guide_button` cvar, `PadTick`, Controls UI, and `np_handoff` census

**Files:**
- Modify: `src/doa4_cvars.cpp` (append cvar definition)
- Modify: `src/dead_or_alive_4_app.h:3171-3232`
- Modify: `src/doa4_menu.cpp:350-356,1290-1295,1803-1829`
- Modify: `tests/host/np_handoff_host_test.cpp:388-393`

**Interfaces:**
- Consumes: `GuideWatch::Step(bool guide_down, bool has_focus, bool enabled = true)` from Task 1; existing `MenuDialog::SetPresentationSetting`, `MenuDialog::WidestRow`, and `rex::cvar::Query<bool>`.
- Produces: cvar `doa4_disable_guide_button` (default `false`), Controls → Controller UI checkbox & note, and `PadTick()` gating across slots 0–3.

- [ ] **Step 1: Define `doa4_disable_guide_button` in `src/doa4_cvars.cpp` and verify `np_handoff` census catches the unclassified cvar (TDD red)**

Append to `src/doa4_cvars.cpp`:
```cpp
// Controls tab, Controller: disable the controller Guide / Share / PlayStation touchpad menu trigger across all pads.
// Host-only, live (applies on the next pad poll), never carried into a session.
REXCVAR_DEFINE_BOOL(doa4_disable_guide_button, false, "DOA4",
                    "Disable controller Guide button / PlayStation touchpad from opening the DOA4 menu");
```
Run:
```powershell
$env:REXSDK_DIR = 'C:\Users\fsop1\doa4\sdk-0447'; py -3 -I tools/run_host_tests.py --only np_handoff
```
Expected: FAIL (`np_handoff` census reports `doa4_disable_guide_button` is not classified).

- [ ] **Step 2: Classify `doa4_disable_guide_button` in `tests/host/np_handoff_host_test.cpp` and verify `np_handoff` passes**

Add `"doa4_disable_guide_button"` to `kPortNotCarried` in `tests/host/np_handoff_host_test.cpp` with a brief comment explaining it is the host-only Controls toggle.

Run:
```powershell
$env:REXSDK_DIR = 'C:\Users\fsop1\doa4\sdk-0447'; py -3 -I tools/run_host_tests.py --only np_handoff
```
Expected: `np_handoff: passed <N>` with `0 failed`.

- [ ] **Step 3: Wire `doa4_disable_guide_button` in `src/dead_or_alive_4_app.h` (`PadTick`)**

In `DeadOrAlive4App::PadTick()` (`src/dead_or_alive_4_app.h`), query the flag once before the 4-slot loop:
```cpp
const bool guide_enabled = !rex::cvar::Query<bool>("doa4_disable_guide_button");
```
And update line ~3222 to pass `guide_enabled`:
```cpp
if (guide_watch_[slot].Step(guide, focus, guide_enabled)) GuideToggle(slot);
```

- [ ] **Step 4: Add the global checkbox and note to `src/doa4_menu.cpp` (`DrawPadSection` and `WidestRow`)**

1. Near `kNoControllerNote` (`src/doa4_menu.cpp`), define:
   ```cpp
   constexpr const char* kDisableGuideLabel = "Disable Guide button / PlayStation touchpad";
   constexpr const char* kDisableGuideNote =
       "Stops controller Guide, Share, and PS touchpad from opening this menu (Esc still works).";
   ```
2. In `MenuDialog::WidestRow()` under `// Controls`, measure both:
   ```cpp
   w.push_back(toggle(kDisableGuideLabel));
   w.push_back(text(kDisableGuideNote));
   ```
3. At the top of `MenuDialog::DrawPadSection()` (above the `Player 1..4` radio loop), draw:
   ```cpp
   {
     bool disable_guide = rex::cvar::Query<bool>("doa4_disable_guide_button");
     if (ImGui::Checkbox(kDisableGuideLabel, &disable_guide)) {
       SetPresentationSetting("doa4_disable_guide_button", disable_guide ? "true" : "false", false);
     }
     ImGui::TextDisabled("%s", kDisableGuideNote);
     ImGui::Spacing();
   }
   ```

- [ ] **Step 5: Verify host tests and compile the full Windows Release binary**

Run host tests:
```powershell
$env:REXSDK_DIR = 'C:\Users\fsop1\doa4\sdk-0447'; py -3 -I tools/run_host_tests.py --only pad_menu np_handoff hotkeys
```
Expected: `3 passed, 0 failed`.

Configure & build `dead_or_alive_4` in this worktree (junction `generated\default` to `C:\Users\fsop1\doa4\doa4-generated\default` first if absent, matching `wt-0448-online-fixes`, then use `win-amd64-release` + pinned SDK `sdk-0447` + `REXGLUE_SKIP_CODEGEN=ON`):
```powershell
if (-not (Test-Path generated\default)) { New-Item -ItemType Directory -Force generated | Out-Null; cmd /c mklink /J generated\default C:\Users\fsop1\doa4\doa4-generated\default }
cmake --preset win-amd64-release -DREXSDK_DIR=C:/Users/fsop1/doa4/sdk-0447 -DREXGLUE_SKIP_CODEGEN=ON
cmake --build --preset win-amd64-release --target dead_or_alive_4
```
Expected: builds cleanly with exit code 0 and zero compiler errors/warnings in touched files.

- [ ] **Step 6: Commit Task 2**

```powershell
git add src/doa4_cvars.cpp src/dead_or_alive_4_app.h src/doa4_menu.cpp tests/host/np_handoff_host_test.cpp
git commit -m "feat(controls): add toggle to disable controller Guide / PlayStation touchpad menu trigger"
```
