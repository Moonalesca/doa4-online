# Live Frame Data HUD (Tekken 8-Style) Implementation Plan

> **For agentic workers:** REQUIRED SUB-SKILL: Use superpowers:subagent-driven-development (recommended) or superpowers:executing-plans to implement this plan task-by-task. Steps use checkbox (`- [ ]`) syntax for tracking.

**Goal:** Add a local-only, read-only Tekken 8-style **Off / Simple / Detailed** Live Frame Data HUD to DOA4 Online (`0.4.42`) in worktree `C:\Users\fsop1\doa4\wt-frame-data` (`feat/frame-data-hud`), working in every mode including online lockstep/rollback play.

**Architecture:** A pure, host-tested module (`doa4_frame_data`) decodes DOA4's big-endian fighter records, side blocks, and `MovePackTables` via read-only `GuestBytes` and runs a hybrid advantage state machine (instant table-backed block/hit previews + exact 60 Hz sim-tick actionability counting + 32-frame rollback checkpoint ring). A lightweight thread-safe runtime bridge (`doa4_frame_data_runtime`) taps the existing `sub_824F4878` 60 Hz frame hook read-only and publishes `HudSnapshot`s to `FrameDataOverlayDialog` (`doa4_frame_data_overlay`), wired to the `doa4_frame_data` cvar, the Game tab dropdown, and the rebindable **F2** cycle hotkey.

**Tech Stack:** C++23, Dear ImGui (via `doa4::ui::ImGuiDialog`), ReXGlue SDK (`REXCVAR`, `REX_HOOK_RAW`), clang-cl host unit tests, CMake + Ninja (`win-amd64-release`).

**Spec:** [docs/superpowers/specs/2026-12-21-frame-data-hud-design.md](../specs/2026-12-21-frame-data-hud-design.md)

## Global Constraints

- **Zero guest writes / zero sim impact:** All guest RAM reads go strictly through `const GuestBytes` (`write == nullptr`). Never mutate guest memory, `PPCContext`, RNG, or netplay digests.
- **Local-only setting:** `doa4_frame_data` is never carried to remote peers in `np_session` or `rpo`, and remains unlocked during online sessions (in-memory only while in a session via `SetPresentationSetting`).
- **Single hook on `sub_824F4878`:** Reuse `src/doa4_doa2u_hooks.cpp`'s `REX_HOOK_RAW(sub_824F4878)` — invoke `doa4::frame_data::runtime::OnSimFrame(base)` unconditionally after `__imp__sub_824F4878(ctx, base)` (even when `doa2u::Active()` is false), gated internally by a single relaxed atomic mode check.
- **DOA4 punish color thresholds:** Blue for `+1` and up, warm amber/red for `-1..-4`, bright alert red for `<= -5` (throw-punishable) and `<= -9` (jab-punishable), neutral white for `0` / `--`.
- **Cross-platform C++23:** No Win32-only headers in `src/doa4_frame_data*`.

## Review Focus

- **Null / out-of-range guest pointers in `g_move_PackTables` or `moveId >= 0x4000`:** Reader must bounds-check every pointer and fall back to observed startup counting without out-of-bounds reads (pinned in Task 1).
- **Rollback crossing a 1-frame hit/block transition (`hitCommitted` / `state == 7` / `gotHit`):** Tracker checkpoint ring must rewind and re-step resim frames so a predicted `HIT` rolled back to `BLOCK` shows `BLOCK` and exact guard advantage (pinned in Task 1 & Task 2).
- **Chained strings & early follow-ups out of stun:** Pressing a follow-up 2 frames into a `+28` stun must not overwrite the prior advantage with `+2`; whiffs must show `--`, never `-total_frames` (pinned in Task 1).
- **Pause freeze & round/sparring reset:** Pausing freezes counters without clearing last data; leaving `fight_phase` `{2, 3}` clears latched advantage/outcome cleanly before the next round (pinned in Task 1).
- **Malformed `doa4_frame_data` cvar & `F2` hotkey table invariants:** Unrecognized cvar strings parse to `kOff`, and adding `F2` to `kHotkeys` preserves all swap/reset rules in `hotkeys_host_test` (pinned in Task 1 & Task 3).

---

### Task 1: Pure Frame Data Core & Hybrid Advantage Tracker (TDD)

**Files:**
- Create: `src/doa4_frame_data.h`
- Create: `src/doa4_frame_data.cpp`
- Create: `tests/host/frame_data_host_test.cpp`
- Create: `tests/host/run_frame_data_test.bat`

**Interfaces:**
- Consumes: `doa4::GuestBytes` (`src/doa4_guest.h`).
- Produces (namespace `doa4::frame_data`):
  - `enum class DisplayMode : uint8_t { kOff = 0, kSimple = 1, kDetailed = 2 };`
  - `DisplayMode ParseDisplayMode(std::string_view text);`
  - `const char* DisplayModeName(DisplayMode mode);` (`"off"`, `"simple"`, `"detailed"`)
  - `const char* DisplayModeLabel(DisplayMode mode);` (`"Off"`, `"Simple"`, `"Detailed"`)
  - `DisplayMode NextDisplayMode(DisplayMode mode);` (`kOff -> kSimple -> kDetailed -> kOff`)
  - `enum class HitLevel : uint8_t { kNone, kHigh, kMid, kLow, kThrow, kHold, kDown };`
  - `enum class Outcome : uint8_t { kNone, kWhiff, kHit, kCounterHit, kHiCounterHit, kStun, kBlock, kGuard, kThrow, kHold };`
  - `enum class FighterActionState : uint8_t { kNeutral, kMoving, kStartup, kActive, kRecovery, kBlockstun, kHitstun, kCriticalStun, kLaunched, kDown, kThrow, kHold, kThrown, kHeld };`
  - `enum class Posture : uint8_t { kStand, kCrouch, kAir, kDown };`
  - `enum class AdvTier : uint8_t { kNeutral, kPlus, kMinusSafe, kMinusThrowPunish, kMinusJabPunish };`
  - `struct RawFighter`, `struct RawTick`, `struct FighterHud`, `struct HudSnapshot` (`active`, `in_sparring`, `aspect`, `distance`, `FighterHud fighters[2]`).
  - `RawTick ReadRawTick(const GuestBytes& guest);`
  - `AdvTier ClassifyAdvantage(bool has_advantage, int advantage);`
  - `const char* HitLevelText(HitLevel level);`
  - `const char* OutcomeText(Outcome outcome, bool compact);`
  - `const char* ActionStateText(FighterActionState state);`
  - `const char* PostureText(Posture posture);`
  - `class Tracker { public: void Reset(); void Step(const RawTick& tick, int64_t rollback_frame_key = -1); const HudSnapshot& Snapshot() const; };`

- [ ] **Step 1: Write the failing host test suite `tests/host/frame_data_host_test.cpp` and runner `tests/host/run_frame_data_test.bat`**

Create `tests/host/run_frame_data_test.bat` modeled on `tests/host/run_hitboxes_test.bat` (compiling `tests/host/frame_data_host_test.cpp` + `src/doa4_frame_data.cpp` with `clang-cl /nologo /std:c++latest /EHsc /O2 /D_MSVC_STL_HARDENING=1`).

Write `tests/host/frame_data_host_test.cpp` with synthetic big-endian guest memory fixtures testing all required behaviors and Review Focus cases:
  - `ModeParsingAndCycling`: `ParseDisplayMode("off"/"simple"/"detailed"/"SIMPLE"/"garbage"/"")`, `DisplayModeName`, `NextDisplayMode` full cycle.
  - `ClassifyAdvantageThresholds`: `has_advantage==false` -> `kNeutral`; `0` -> `kNeutral`; `+1/+5` -> `kPlus`; `-1..-4` -> `kMinusSafe`; `-5..-8` -> `kMinusThrowPunish`; `-9..-20` -> `kMinusJabPunish`.
  - `ReadRawTickAndTableBounds`: verifies big-endian reads of `FighterRecord`, `FighterSideBlock`, `MovePackTables` (`timingRows` startup/active/recovery, `attackRows` `+0x27`/`+0x28`/`+0x2B`), `attackLevel` (`0/1=High`, `2=Mid`, `3=Low`), horizontal `distance`, `in_sparring` (`g_fight_GameMode_2 == 9/10`), and safe zero fallback when `timingRows`/`attackRows` pointers are null, out-of-range, or `moveId >= 0x4000`.
  - `WhiffShowsStartupAndDashAdvantage`: P1 executes 12f startup / 2f active / 18f recovery strike without contact -> `startup == 12`, `outcome == kWhiff`, `has_advantage == false` (never `-32`).
  - `ObservedStartupFallback`: common move (`moveId >= 0x4000`, no `timingRows`) spends 9 ticks in `attackPhase == 0` then enters `attackPhase == 1` -> `startup == 10` (or exact 1-based startup frame count).
  - `BlockInstantPreviewAndObservedConfirmation`: P1 attacks (12/2/18, `guard_adv_byte == +5`), P2 enters `state == 7` on active frame 1 (`k=0`) -> immediate preview P1 `-5` (`kBlock`) / P2 `+5` (`kGuard`); P2 becomes actionable 5 frames before P1 -> finalized P1 `-5` / P2 `+5`; also test active frame 2 contact (`k=1`) -> `-4` / `+4`.
  - `HitAndCounterHitPreview`: P1 connects into P2 `state == 9` (`moveId < 0x41A8`, `hit_adv_byte == -2`): normal hit (`hitStateClass == 0`) -> `+2` (`kHit`); counter hit (`hitStateClass == 2`) -> `+5` (`kCounterHit`, `+3` CH bonus); trade (`hitFromBackup == 1`) -> `-1` adjustment.
  - `CriticalStunLiveCountAndEarlyFollowup`: P1 lands a critical stun (`state == 8`, `stunState == 1`), recovers while P2 stays stunned for 15 ticks (live advantage climbs `+1..+15`); verify that when P1 starts a follow-up attack after 3 frames of `+N` counting while P2 is still stunned, the prior hit's latched/preview advantage is preserved rather than overwritten with `+3`, and updates cleanly once the follow-up resolves.
  - `ThrowAndHoldTracking`: throw (`state 4 / 0xA`) and hold (`state 6 / 0xB`, `throwStateClass == 1` -> `kHiCounterHit` or `kHold`) track outcomes and post-move advantage.
  - `PauseFreezeAndRoundReset`: `paused == true` freezes running counters and hides `active`; `in_fight == false` clears latched advantage/outcomes cleanly so the next round starts blank.
  - `RollbackRewindAndResim`: step frames `100..104` where frame `102` predicts a `HIT` (`+6`), then rewind by passing `rollback_frame_key = 102` with P2 actually blocking (`state == 7`, `-5`) and re-step `102..104` -> snapshot shows `kBlock` and `-5` with zero double-counting.

- [ ] **Step 2: Run `tests/host/run_frame_data_test.bat` to verify it fails**

Run: `cmd /c C:\Users\fsop1\doa4\wt-frame-data\tests\host\run_frame_data_test.bat`
Expected: BUILD FAILED (missing `src/doa4_frame_data.h` / `src/doa4_frame_data.cpp`).

- [ ] **Step 3: Implement `src/doa4_frame_data.h` and `src/doa4_frame_data.cpp`**

Implement all constants (exact guest addresses and offsets from Spec Section 3), mode/formatting helpers, bounds-checked `ReadRawTick`, and `Tracker` with 32-entry rollback checkpoint ring (`struct Checkpoint { int64_t key = -1; TrackerState state; };`). Ensure `ReadRawTick` validates guest pointers against `[0x82000000, 0x84000000)` and heap range safely using `GuestBytes::read` (note: DOA4 move packs may live in guest RAM below `0x82000000` or in `0x82000000..0x84000000` — validate non-zero, 4-byte aligned where applicable, and `< 0x90000000` with `guest.read` safe bounds). Check `doa4_move_guard.h` for the exact valid guest pointer range of `g_move_PackTables` entries before writing the validator!

- [ ] **Step 4: Run `tests/host/run_frame_data_test.bat` to verify all tests pass**

Run: `cmd /c C:\Users\fsop1\doa4\wt-frame-data\tests\host\run_frame_data_test.bat`
Expected: Exit code 0, all checks PASS, 0 failures.

- [ ] **Step 5: Commit Task 1**

```bash
git -C C:\Users\fsop1\doa4\wt-frame-data add src/doa4_frame_data.h src/doa4_frame_data.cpp tests/host/frame_data_host_test.cpp tests/host/run_frame_data_test.bat
git -C C:\Users\fsop1\doa4\wt-frame-data commit -m "feat(frame-data): add pure guest reader, hybrid advantage tracker, and host tests"
```

---

### Task 2: Thread-Safe Runtime Bridge, Rollback Getters, and 60 Hz Sim Tap

**Files:**
- Create: `src/doa4_frame_data_runtime.h`
- Create: `src/doa4_frame_data_runtime.cpp`
- Modify: `src/net/np_session.h:205-220`
- Modify: `src/net/np_session.cpp:435-445, 2115-2190, 3605-3615`
- Modify: `src/doa4_doa2u_hooks.cpp:190-200`

**Interfaces:**
- Consumes: `doa4::frame_data::{DisplayMode, HudSnapshot, ReadRawTick, Tracker}`, `doa4::rpo::rollback::{Active, ResimActive, CurrentCutKey}`.
- Produces:
  - In `doa4::np` (`src/net/np_session.h/.cpp`):
    - `bool RollbackResimActive();` (true while draining `s.rb_queue` rollback resimulation frames; always `false` in `!defined(DOA4_ROLLBACK)` or offline/lockstep).
    - `int64_t CurrentRollbackFrame();` (current rollback frame number when `np` rollback is active, else `-1`).
  - In `doa4::frame_data::runtime` (`src/doa4_frame_data_runtime.h/.cpp`):
    - `void SetMode(DisplayMode mode);`
    - `DisplayMode GetMode();`
    - `void Reset();`
    - `void OnSimFrame(uint8_t* base);` (called from `REX_HOOK_RAW(sub_824F4878)`; strictly read-only on `base`, fast-path atomic return when `kOff`, coordinates rollback frame key & resim suppression across `rpo` and `np`, publishes `HudSnapshot` under mutex).
    - `HudSnapshot ReadSnapshot();`

- [ ] **Step 1: Add read-only rollback getters to `src/net/np_session.h` and `src/net/np_session.cpp`**

Add `std::atomic<bool> g_rb_resim_active{false};` and `std::atomic<bool> g_rb_online_active{false};` in `np_session.cpp`, updated on path [A] (`g_rb_resim_active = true` while draining `s.rb_queue`, cleared on normal live frame / reset / shutdown), and expose `RollbackResimActive()` and `CurrentRollbackFrame()` (returning `-1` when `!g_rb_online_active`). Keep `#if !defined(DOA4_ROLLBACK)` stubs returning `false` / `-1`.

- [ ] **Step 2: Implement `src/doa4_frame_data_runtime.h` and `src/doa4_frame_data_runtime.cpp`**

Construct a read-only `GuestBytes` over `base` (`read = [](const void* ctx, uint32_t addr, void* dst, size_t n)` bounds-checked against `0xA0000000u` or matching `DeadOrAlive4App`'s `GuestBytes` reader; `write = nullptr`). In `OnSimFrame(uint8_t* base)`:
  1. `if (g_mode.load(std::memory_order_relaxed) == DisplayMode::kOff) return;`
  2. Determine `frame_key` (`rpo::rollback::Active() ? rpo::rollback::CurrentCutKey() : np::CurrentRollbackFrame()`) and `is_resim` (`rpo::rollback::ResimActive() || np::RollbackResimActive()`).
  3. Read `RawTick` and call `g_tracker.Step(tick, frame_key)`.
  4. If `!is_resim`, publish `g_tracker.Snapshot()` under `g_snap_mutex`.

- [ ] **Step 3: Wire read-only post-frame tap into `src/doa4_doa2u_hooks.cpp`**

Update `REX_HOOK_RAW(sub_824F4878)` so `__imp__sub_824F4878(ctx, base)` runs once, then if `doa4::doa2u::Active() && doa4::source_neck_restore_hook` call `source_neck_restore_hook(ctx, base)`, and unconditionally call `doa4::frame_data::runtime::OnSimFrame(base)`.

- [ ] **Step 4: Commit Task 2**

```bash
git -C C:\Users\fsop1\doa4\wt-frame-data add src/doa4_frame_data_runtime.h src/doa4_frame_data_runtime.cpp src/net/np_session.h src/net/np_session.cpp src/doa4_doa2u_hooks.cpp
git -C C:\Users\fsop1\doa4\wt-frame-data commit -m "feat(frame-data): add 60 Hz sim-tick tap and rollback-aware runtime bridge"
```

---

### Task 3: CVar, Hotkey (`F2`), Game Tab UI, and App Lifecycle Wiring

**Files:**
- Modify: `src/doa4_cvars.cpp:39-44`
- Modify: `src/doa4_hotkeys.h:25-28`
- Modify: `src/doa4_hotkeys.cpp:10-25`
- Modify: `tests/host/hotkeys_host_test.cpp` (update `kHotkeys` size `13 -> 14`, add `kFrameData` check, and update any fixture that assumed `"F2"` was an unbound key to use `"F13"` or another free key)
- Modify: `src/doa4_menu.h:174-176`
- Modify: `src/doa4_menu.cpp:1213-1225` (plus key label helper matching `ShowFpsLabel()`)
- Modify: `src/dead_or_alive_4_app.h` (include overlay/runtime, `frame_data_overlay_`, `SetFrameDataMode`, `CycleFrameDataMode`, `bind_doa4_frame_data` / `kF2`, startup attach, `host.set_frame_data`, shutdown reset)

**Interfaces:**
- Consumes: `doa4::frame_data::{DisplayMode, ParseDisplayMode, DisplayModeName, DisplayModeLabel, NextDisplayMode}`, `doa4::frame_data::runtime::SetMode`, `doa4::FrameDataOverlayDialog` (created in Task 4 — declare forward/header cleanly or implement header in Task 3/4).
- Produces:
  - CVar `doa4_frame_data` (`std::string`, default `"off"`).
  - Hotkey `doa4::hotkeys::kFrameData = 13`, cvar `"bind_doa4_frame_data"`, label `"Cycle frame data overlay"`, default `"F2"`.
  - `MenuHost::set_frame_data` (`std::function<void(frame_data::DisplayMode)>`).

- [ ] **Step 1: Update `tests/host/hotkeys_host_test.cpp` first (TDD RED for hotkey table)**

Update `kHotkeys` expected table in `tests/host/hotkeys_host_test.cpp` to 14 rows including `{"bind_doa4_frame_data", "Cycle frame data overlay", "F2"}` and `CHECK(std::strcmp(kHotkeys[kFrameData].cvar, "bind_doa4_frame_data") == 0);`. Update any existing test cases that used `"F2"` as an unbound key (e.g., lines 162–163, 250, 264) to use `"F13"` (free key) or verify the swap with `kFrameData` explicitly.

- [ ] **Step 2: Run `tests/host/run_hotkeys_test.bat` to verify RED**

Run: `cmd /c C:\Users\fsop1\doa4\wt-frame-data\tests\host\run_hotkeys_test.bat`
Expected: FAIL (compile error on `kFrameData` / size 13 vs 14).

- [ ] **Step 3: Update `src/doa4_hotkeys.h` and `src/doa4_hotkeys.cpp` and verify GREEN**

Add `kFrameData = 13` and `{"bind_doa4_frame_data", "Cycle frame data overlay", "F2"}` to `kHotkeys` (`std::array<Hotkey, 14>`).
Run: `cmd /c C:\Users\fsop1\doa4\wt-frame-data\tests\host\run_hotkeys_test.bat`
Expected: PASS, 0 failures.

- [ ] **Step 4: Add `doa4_frame_data` cvar and Game tab dropdown in `src/doa4_cvars.cpp`, `src/doa4_menu.h`, `src/doa4_menu.cpp`**

In `src/doa4_cvars.cpp`, define `REXCVAR_DEFINE_STRING(doa4_frame_data, "off", "DOA4", "Live frame data overlay: off, simple, or detailed (local only)")`.
In `src/doa4_menu.h`, add `std::function<void(frame_data::DisplayMode)> set_frame_data;`.
In `src/doa4_menu.cpp` (`DrawVideoSettings()` right below `Show hitboxes / hurtboxes`), add a compact dropdown `Frame data display` (`Off` / `Simple` / `Detailed`) with dynamic hotkey suffix via `hotkeys::WithKey`, saving through `SetPresentationSetting("doa4_frame_data", frame_data::DisplayModeName(next), true)` and invoking `host_.set_frame_data(next)` via `host_.defer`, plus helper text: `"Tekken 8-style live startup & +/- frame advantage. Local only (works in all modes, including online)."`

- [ ] **Step 5: Commit Task 3 (cvar, hotkeys, menu UI)**

```bash
git -C C:\Users\fsop1\doa4\wt-frame-data add src/doa4_cvars.cpp src/doa4_hotkeys.h src/doa4_hotkeys.cpp tests/host/hotkeys_host_test.cpp src/doa4_menu.h src/doa4_menu.cpp
git -C C:\Users\fsop1\doa4\wt-frame-data commit -m "feat(frame-data): add doa4_frame_data cvar, F2 cycle hotkey, and Game tab selector"
```

---

### Task 4: Tekken 8-Style ImGui Overlay, App Wiring, CMake, and Full Build Verification

**Files:**
- Create: `src/doa4_frame_data_overlay.h`
- Create: `src/doa4_frame_data_overlay.cpp`
- Modify: `src/dead_or_alive_4_app.h`
- Modify: `CMakeLists.txt:50-65`

**Interfaces:**
- Consumes: `doa4::frame_data::runtime::{GetMode, ReadSnapshot, SetMode}`, `doa4::frame_data::{DisplayMode, HudSnapshot, FighterHud, ClassifyAdvantage, HitLevelText, OutcomeText, ActionStateText, PostureText}`, `doa4::hitboxes::ComputeLetterboxedViewport`, `doa4::hitboxes::ComputePresentViewport`.
- Produces:
  - `class doa4::FrameDataOverlayDialog : public doa4::ui::ImGuiDialog` (`explicit FrameDataOverlayDialog(rex::ui::IUISystem* ui);`).

- [ ] **Step 1: Implement `src/doa4_frame_data_overlay.h` and `src/doa4_frame_data_overlay.cpp`**

Render directly onto `ImGui::GetBackgroundDrawList()` clipped to the centered 16:9 / 4:3 HUD rect (`ComputeLetterboxedViewport` so 21:9/32:9 ultrawide stays aligned with DOA4's HUD, respecting `present_letterbox`). Scale typography/padding by `std::clamp(rect.height / 720.0f, 0.70f, 2.25f)`.
  - Bottom margin: `rect.height * (snap.in_sparring ? 0.11f : 0.025f)`.
  - **Simple Mode:** Clean single-row translucent dark-slate pill at bottom-left (P1) and bottom-right (P2) with thin top color accent strip, `P1`/`P2` label, startup (`i12` / `--`), colored +/- advantage pill (blue `+`, warm red `-1..-4`, bright Tekken red `<= -5` / `<= -9`, neutral slate `0`/`--`), and compact outcome tag (`HIT`, `CH`, `HI-CH`, `STUN`, `BLOCK`, `GUARD`, `THROW`, `HOLD`, `WHIFF`).
  - **Detailed Mode:** Tekken 8-style 3-row P1 (left) and P2 (right) dark-slate smoked panels flanking a centered compact `DIST` box (`1.4m`):
    - Row 1: `P1`/`P2`, `START 12f`, `(12 / 2 / 18)` breakdown, and color-coded Hit Level pill (`HIGH` / `MID` / `LOW` / `THROW` / `HOLD` / `DOWN`).
    - Row 2: Prominent color-coded advantage badge (`+5`, `-7`, `0`, `--`), Outcome label, and Damage (`DMG 18` / combo hit counter when `combo_hits > 1`).
    - Row 3: Live Action State (`Neutral`, `Startup`, `Active`, `Recovery`, `Blockstun`, `Hitstun`, `Critical Stun`, `Launched`, `Down`, `Throw`, `Hold`) + Posture badge (`STAND`, `CROUCH`, `AIR`, `DOWN`).

- [ ] **Step 2: Wire `FrameDataOverlayDialog` into `src/dead_or_alive_4_app.h` and `CMakeLists.txt`**

In `src/dead_or_alive_4_app.h`:
  - `#include "doa4_frame_data_overlay.h"` and `#include "doa4_frame_data_runtime.h"`.
  - Add `ManagedDialog<doa4::FrameDataOverlayDialog> frame_data_overlay_;`.
  - Reset `frame_data_overlay_` and call `doa4::frame_data::runtime::SetMode(kOff)` on shutdown (next to `hitbox_overlay_.Reset()`).
  - Add `SetFrameDataMode(doa4::frame_data::DisplayMode mode)` (updates `runtime::SetMode(mode)` and attaches/detaches `frame_data_overlay_`) and `CycleFrameDataMode()` (F2: cycles `Off -> Simple -> Detailed -> Off` in memory via `doa4_frame_data` cvar + `SetFrameDataMode`).
  - Register `PortBind("bind_doa4_frame_data", [this] { CycleFrameDataMode(); })` and `{"doa4_frame_data", {rex::VirtualKey::kF2}, ...}` in `kDoa4Overlays`.
  - Attach on startup / `guest_ready_` if `ParseDisplayMode(rex::cvar::Query<std::string>("doa4_frame_data")) != kOff`.
  - Wire `host.set_frame_data = [this](doa4::frame_data::DisplayMode m) { SetFrameDataMode(m); };`.
In `CMakeLists.txt`, add `src/doa4_frame_data.cpp`, `src/doa4_frame_data_runtime.cpp`, and `src/doa4_frame_data_overlay.cpp` to `DEADORALIVE4_HOST_SOURCES`.

- [ ] **Step 3: Run all host tests and build the full Windows release binary**

Run host tests:
```powershell
cmd /c C:\Users\fsop1\doa4\wt-frame-data\tests\host\run_frame_data_test.bat
cmd /c C:\Users\fsop1\doa4\wt-frame-data\tests\host\run_hotkeys_test.bat
cmd /c C:\Users\fsop1\doa4\wt-frame-data\tests\host\run_hitboxes_test.bat
```
Expected: All three exit 0 with 0 failures.

Configure & build full executable (with `REXSDK_DIR=C:/Users/fsop1/doa4/rexglue-sdk` or existing preset):
```powershell
cmake --preset win-amd64-release -S C:\Users\fsop1\doa4\wt-frame-data -DREXSDK_DIR=C:/Users/fsop1/doa4/rexglue-sdk -DREXGLUE_SKIP_CODEGEN=ON
cmake --build --preset win-amd64-release --target dead_or_alive_4
```
Expected: Clean build, exit code 0, zero new compiler warnings/errors.

- [ ] **Step 4: Commit Task 4**

```bash
git -C C:\Users\fsop1\doa4\wt-frame-data add src/doa4_frame_data_overlay.h src/doa4_frame_data_overlay.cpp src/dead_or_alive_4_app.h CMakeLists.txt
git -C C:\Users\fsop1\doa4\wt-frame-data commit -m "feat(frame-data): add Tekken 8-style Simple/Detailed HUD overlay and wire app/build"
```
