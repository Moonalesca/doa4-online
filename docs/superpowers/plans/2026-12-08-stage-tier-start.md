# Alternate Stage Tier Starting Points Implementation Plan

> **For agentic workers:** REQUIRED SUB-SKILL: Use superpowers:subagent-driven-development (recommended) or superpowers:executing-plans to implement this plan task-by-task. Steps use checkbox (`- [ ]`) syntax for tracking.

**Goal:** Let players press Up/Down on Stage Select to start directly on the lower-tier arenas of Seaside Market (`0x0E` → `0x16`), Ninja Hideout (`0x0F` → `0x1D`), and Temple on the Mountain (`0x10` → `0x1E`) with live 3D previews, native DOA4 tier badges, preserved Fight Again / Sparring Reset behavior, untouched Random Stage, and full DOA ONLINE Shared Select + Spectator sync.

**Architecture:** Put the native lower-tier stage IDs (`0x16`, `0x1D`, `0x1E`) directly into Stage Select's active stage (`DAT_8310b710`) while leaving DOA4's 17-entry stage table (`0x82C32AF8`) untouched. A pure standard-library C++ core (`src/doa4_stage_tiers.h/.cpp`) owns all stage-pair mappings, toggle/normalization rules, Shared Select viewer-role classification, badge labels/layout, Sparring Reset preservation predicates, and optional spawn/camera override tables; a focused hook file (`src/doa4_stage_tiers_hooks.cpp`, plus a one-line normalization call in `src/doa4_suits_hooks.cpp`'s existing `sub_82537458` hook) wires those pure rules into DOA4's Stage Select, random-stage pass-through, and Sparring Reset paths, with zero `d4ro` Go server or `rpo_wire` changes.

**Tech Stack:** C++23 (`clang-cl` / Ninja / CMake), REXGlue PPC hooks (`REX_HOOK_RAW`), Windows & Linux POSIX host tests (`tests/host/posix_manifest.txt`), Python (`tests/tools/test_release_tools.py`, `tests/tools/test_np_tools.py`, `tools/rp_pair.py`).

**Spec:** [2026-12-08-stage-tier-start-design.md](file:///C:/Users/fsop1/doa4/wt-ta-tag-all/docs/superpowers/specs/2026-12-08-stage-tier-start-design.md)

## Global Constraints

- Target base branch: `0.4.25` (`wt-ta-tag-all`, execute in an isolated feature worktree branched off `0.4.25`).
- Exactly 3 stage tier pairs: Seaside Market (`0x0E` ↔ `0x16`), Ninja Hideout (`0x0F` ↔ `0x1D`), Temple on the Mountain (`0x10` ↔ `0x1E`).
- Zero changes to `0x82C32AF8` (17-entry Stage Select table), Random Stage (`0xFF` in `sub_825382A8`), `d4ro` Go server, or `rpo_wire`.
- Every guest hook is gated on `!doa4::np::Online()` (leaves legacy `0.3.8` direct-netplay untouched while enabling offline, DOA ONLINE, and `DOA4_NP=record` scripts).
- Dev/test `kBuildId` bumps unconditionally from `"m1-dev4"` to `"m1-dev5"` (`src/retail/rpo_config.h` + test/tool pins).
- Pure core (`src/doa4_stage_tiers.h/.cpp`) must include zero `rex/` or Windows headers and pass both Windows `clang-cl` and POSIX manifest checks (`tests/tools/test_release_tools.py`).
- No game bytes copied into the repository; never touch `userdata/`; `xex/DOA4` is read-only.
- Live test runs: muted, minimized, no focus, hidden helper consoles; check for any running DOA4 process before starting pairs (UDP 7200); long builds/suites go to log files.
- Commits use author Dwreck `<91009554+dwreckgg@users.noreply.github.com>`, no attribution lines, never push unless explicitly asked.

## Review Focus

1. **Out-of-range / sentinel stage IDs (`0xFF` Random, `0xFFFFFFFF` unset, `0x00`, `0x33..0xFE`):** Must never toggle, never remap to a parent, never produce a badge, and pass through `NormalizeForStageList` unchanged so Random Stage and default-cursor init remain untouched. (Pinned in Task 1 `TestStageMappingExhaustive`.)
2. **Hidden/locked parent stage in Stage Select table (e.g., offline Tag without `doa4_tag_all_stages`):** `StageTableHasEnabledParent` must reject a lower-tier stage when its parent entry in `DAT_8310b728` has status `0` (hidden) or `1` (locked) or is absent, accepting only status `3`. (Pinned in Task 1 `TestStageTableParentGate`.)
3. **Retail upper-tier → in-match drop → Sparring Reset:** `ShouldKeepLowerTierOnSparringReset(match_start, active)` must return `false` when `match_start` is an upper tier (`0x0E`/`0x0F`/`0x10`) even if `active` is its lower tier (`0x16`/`0x1D`/`0x1E`), preserving retail Reset-to-upper behavior. (Pinned in Task 1 `TestSparringResetPolicy`.)
4. **Simultaneous diagonal / confirm / cancel inputs on Stage Select:** `ShouldProcessTierToggle` must return `false` whenever the carousel cursor moved (`cursor != prev_cursor`), exit reason changed (`exit_reason != prev_exit`), `scene_state` is outside `{0, 1}`, or `select_locked != 0`, preventing accidental toggles during fast Left/Right scrolling or confirm/cancel frames. (Pinned in Task 1 `TestToggleInputGuard`.)
5. **Online Shared Select non-picker XUID & invalid roster indices:** `ResolveViewerRole` must return `kSharedOpponent` (never `kPicker`) whenever `in_online && !is_mode3` and either `local_xuid != picker_xuid`, `picker_xuid == 0`, or `local_xuid == 0`, so non-picking opponents never receive an interactive `UP/DOWN` prompt. (Pinned in Task 1 `TestViewerRoleAndBadges`.)

---

## File Structure

- **Create:** `src/doa4_stage_tiers.h` — Pure data tables, enums, layout constants, and function declarations (zero `rex/` or OS headers).
- **Create:** `src/doa4_stage_tiers.cpp` — Pure core implementation.
- **Create:** `tests/host/stage_tiers_host_test.cpp` — Host unit test suite for the pure core.
- **Create:** `tests/host/run_stage_tiers_test.bat` — Windows `clang-cl` standalone test runner (matching `run_ta_tag_all_test.bat`).
- **Modify:** `tests/host/posix_manifest.txt` — Register `stage_tiers` in alphabetical order between `setup_flow` and `suitconv_fixes_posix`.
- **Modify:** `src/retail/rpo_config.h`, `src/retail/rpo_delay.h`, `tools/rpo_probe.py`, `tools/rp_pair.py`, `tests/host/rpo_client_host_test.cpp`, `tests/host/rp_switch_host_test.cpp`, `tests/tools/test_np_tools.py` — Dev `kBuildId` bump `"m1-dev4"` → `"m1-dev5"` and matching test pins.
- **Create:** `src/doa4_stage_tiers_hooks.cpp` — Guest hooks (`sub_825379D0`, `sub_82538A88`, `sub_82538438`, `sub_825382A8`, `sub_8272FC68`, plus conditional `sub_823E20E0` / `sub_8231F140`).
- **Modify:** `src/doa4_suits_hooks.cpp` — Add 1-line `NormalizeForStageList` call at the top of existing `REX_HOOK_RAW(sub_82537458)`.
- **Modify:** `CMakeLists.txt` — Add `src/doa4_stage_tiers.cpp` and `src/doa4_stage_tiers_hooks.cpp` to `DEADORALIVE4_HOST_SOURCES`.

---

### Task 1: Pure Core Module (`doa4_stage_tiers`) & Host Tests

**Files:**
- Create: `src/doa4_stage_tiers.h`
- Create: `src/doa4_stage_tiers.cpp`
- Test: `tests/host/stage_tiers_host_test.cpp`
- Create: `tests/host/run_stage_tiers_test.bat`
- Modify: `tests/host/posix_manifest.txt` (between `setup_flow` at line 117 and `suitconv_fixes_posix` at line 118)

**Interfaces:**
- Consumes: Standard library only (`<array>`, `<cstdint>`, `<optional>`, `<span>`).
- Produces (namespace `doa4::stage_tiers`):
  - `struct StageTierPair { uint8_t upper_id; uint8_t lower_id; const char16_t* picker_upper; const char16_t* picker_lower; const char16_t* opponent_lower; const char16_t* spectator_lower; };`
  - `inline constexpr std::array<StageTierPair, 3> kStageTierPairs` (`0x0E↔0x16`, `0x0F↔0x1D`, `0x10↔0x1E`)
  - `enum class SelectViewerRole : uint8_t { kPicker = 0, kSharedOpponent = 1, kSpectator = 2 };`
  - `struct TierBadge { const char16_t* text; bool highlighted; };`
  - `struct TierBadgeLayout { int16_t cx; int16_t cy; int16_t w; int16_t h; float text_scale; };`
  - `inline constexpr TierBadgeLayout kTierBadgeLayout{640, 432, 340, 44, 0.64f};`
  - `struct StageSpawn { float x; float z; float yaw; float dist; };`
  - `inline constexpr uint32_t kUpDownEdgeMask = 0x00030003u;` (`0x1 | 0x2 | 0x10000 | 0x20000`)
  - `std::optional<uint8_t> ToggleStageTier(uint8_t stage_id);`
  - `std::optional<uint8_t> ParentUpperStage(uint8_t stage_id);`
  - `uint32_t NormalizeForStageList(uint32_t stage_id);`
  - `bool IsLowerTierStage(uint8_t stage_id);`
  - `bool HasAlternateTier(uint8_t stage_id);`
  - `SelectViewerRole ResolveViewerRole(bool select_locked, bool in_online, bool is_mode3, uint64_t local_xuid, uint64_t picker_xuid);`
  - `std::optional<TierBadge> BadgeForStage(uint8_t stage_id, SelectViewerRole role);`
  - `bool ShouldProcessTierToggle(bool select_locked, uint32_t scene_state, uint32_t prev_cursor, uint32_t cur_cursor, uint32_t prev_exit, uint32_t cur_exit);`
  - `bool StageTableHasEnabledParent(std::span<const uint8_t> table_bytes, uint8_t lower_stage_id);` (16-byte big-endian entries: byte `+0` = stage ID, `u32 BE +0x0C` == `3`)
  - `bool ShouldKeepLowerTierOnSparringReset(uint8_t match_start_stage, uint8_t active_stage);`
  - `std::optional<StageSpawn> CustomLowerTierSpawn(uint8_t stage_id);`
  - `std::optional<int16_t> CustomLowerTierPreviewCamera(uint8_t stage_id);`

- [ ] **Step 1: Write the failing host test and `.bat` runner**

Create `tests/host/stage_tiers_host_test.cpp` (printing `PASSED: N checks, 0 failures` / `FAILED: N checks, M failures`, matching `tests/host/ta_tag_all_host_test.cpp`) with these tests:
1. `TestStageMappingExhaustive`: loops `s = 0..255` verifying `ToggleStageTier`, `ParentUpperStage`, `IsLowerTierStage`, `HasAlternateTier`, and `NormalizeForStageList`:
   - `0x0E↔0x16`, `0x0F↔0x1D`, `0x10↔0x1E` toggle bidirectionally; all other 250 values (including `0xFF`, `0x00`, `0x14`, `0x15`, `0x1A`, `0x1F`, `0x13`, `0x18`) return `std::nullopt`.
   - `ParentUpperStage` returns `0x0E`/`0x0F`/`0x10` only for `0x16`/`0x1D`/`0x1E`.
   - `NormalizeForStageList` maps `0x16→0x0E`, `0x1D→0x0F`, `0x1E→0x10`, and leaves `0xFFFFFFFFu`, `0xFFu`, `0x00u`, `0x0Eu`, `0x14u`, and `0x100u` unchanged.
2. `TestViewerRoleAndBadges`:
   - `ResolveViewerRole`: `select_locked == true` → `kSpectator`; offline (`in_online == false`) → `kPicker`; online Mode 3 (`is_mode3 == true`, `select_locked == false`) → `kPicker`; online Shared Select (`in_online == true`, `is_mode3 == false`, `select_locked == false`) → `kPicker` iff `local_xuid != 0 && local_xuid == picker_xuid`, else `kSharedOpponent` (including `local_xuid == 0` or `picker_xuid == 0`).
   - `BadgeForStage`: for all 256 byte values × 3 roles:
     - `kPicker`: returns non-null with `highlighted == false` on `{0x0E, 0x0F, 0x10}` and `highlighted == true` on `{0x16, 0x1D, 0x1E}` (text non-empty, contains `u"UP/DOWN"`); returns `std::nullopt` on all other 250 values.
     - `kSharedOpponent`: returns non-null with `highlighted == true` ONLY on `{0x16, 0x1D, 0x1E}` (text does NOT contain `u"UP/DOWN"`); `std::nullopt` on `{0x0E, 0x0F, 0x10}` and all others.
     - `kSpectator`: returns non-null with `highlighted == true` ONLY on `{0x16, 0x1D, 0x1E}` (text does NOT contain `u"UP/DOWN"` and differs from `opponent_lower` by including stage name); `std::nullopt` on `{0x0E, 0x0F, 0x10}` and all others.
3. `TestStageTableParentGate`: builds a synthetic `17 * 16`-byte big-endian table mirroring `0x82C32AF8` (`0x0E`, `0x0F`, `0x10`, `0x14`, `0xFF` with varying statuses `3`, `0`, `1`):
   - Returns `true` for `0x16`/`0x1D`/`0x1E` iff the matching parent entry has big-endian status `== 3`.
   - Returns `false` when parent has status `0` (hidden in Tag), status `1` (locked), parent missing, table truncated (`< 16` bytes), or input is not a lower-tier stage (`0x0E`, `0xFF`, `0x14`).
4. `TestToggleInputGuard`:
   - `ShouldProcessTierToggle(false, 0, 5, 5, 0, 0) == true` and `ShouldProcessTierToggle(false, 1, 5, 5, 0, 0) == true`.
   - Returns `false` when `select_locked == true`, `scene_state == 2` or `3`, `prev_cursor != cur_cursor`, or `prev_exit != cur_exit`.
   - Verifies `kUpDownEdgeMask == (0x1u | 0x2u | 0x10000u | 0x20000u)`.
5. `TestSparringResetPolicy`:
   - Returns `true` for `(0x16, 0x16)`, `(0x1D, 0x1D)`, `(0x1E, 0x1E)`.
   - Returns `false` for retail upper→drop cases `(0x0E, 0x16)`, `(0x0F, 0x1D)`, `(0x10, 0x1E)`, mismatched lower pairs `(0x16, 0x1D)`, upper-only `(0x0E, 0x0E)`, and normal stages `(0x14, 0x14)`.
6. `TestBadgeLayoutGeometry`:
   - Using `kBorder = 12.0f` and `kGlyphBaseH = 32.0f`: verifies badge fits cleanly within 1280×720, text height (`kGlyphBaseH * text_scale`) clears the 12 px top/bottom 9-slice border (`cy - h/2 + 12` to `cy + h/2 - 12`), and badge bottom (`cy + h/2`) stays clear of the native Stage Select banner at `y = 472` (`cy + h/2 <= 462`).
7. `TestDefaultOverrideTables`: confirms `CustomLowerTierSpawn` and `CustomLowerTierPreviewCamera` return `std::nullopt` for non-lower stages (`0x0E`, `0x14`, `0xFF`) and stay well-formed for `{0x16, 0x1D, 0x1E}`.

Create `tests/host/run_stage_tiers_test.bat` mirroring `tests/host/run_ta_tag_all_test.bat` (compiling `stage_tiers_host_test.cpp` and `..\..\src\doa4_stage_tiers.cpp` with `clang-cl /nologo /std:c++latest /EHsc /O2 /D_MSVC_STL_HARDENING=1`).

- [ ] **Step 2: Run the test to verify it fails**

Run: `cmd /c tests\host\run_stage_tiers_test.bat`
Expected: `BUILD FAILED` (`doa4_stage_tiers.h` not found).

- [ ] **Step 3: Implement `src/doa4_stage_tiers.h` and `src/doa4_stage_tiers.cpp` and register in `tests/host/posix_manifest.txt`**

- Implement the exact declarations and behaviors from the Interfaces block in `src/doa4_stage_tiers.h` and `src/doa4_stage_tiers.cpp` with zero `rex/` or Windows headers.
- Insert `stage_tiers | tests/host/stage_tiers_host_test.cpp src/doa4_stage_tiers.cpp | -D_GLIBCXX_ASSERTIONS` in `tests/host/posix_manifest.txt` in exact alphabetical order (between `setup_flow` and `suitconv_fixes_posix`).

- [ ] **Step 4: Run host test and POSIX manifest validation**

Run:
```powershell
cmd /c tests\host\run_stage_tiers_test.bat
py -3 -m unittest tests.tools.test_release_tools
```
Expected: `PASSED: <N> checks, 0 failures`, and `test_release_tools` prints `OK`.

- [ ] **Step 5: Commit Task 1**

```powershell
git add src/doa4_stage_tiers.h src/doa4_stage_tiers.cpp tests/host/stage_tiers_host_test.cpp tests/host/run_stage_tiers_test.bat tests/host/posix_manifest.txt
git commit --author="Dwreck <91009554+dwreckgg@users.noreply.github.com>" -m "feat(stage-tiers): add pure lower-tier stage select core module and host tests"
```

---

### Task 2: Dev `kBuildId` Bump (`"m1-dev4"` → `"m1-dev5"`) & Test Pins

**Files:**
- Modify: `src/retail/rpo_config.h:10-11,63`
- Modify: `src/retail/rpo_delay.h:82` (comment only)
- Modify: `tools/rpo_probe.py:35`
- Modify: `tools/rp_pair.py:68-69,259,2134`
- Modify: `tests/host/rpo_client_host_test.cpp:160`
- Modify: `tests/host/rp_switch_host_test.cpp:154,160`
- Modify: `tests/tools/test_np_tools.py:7574-7591,8183-8280,8780-8805,9016-9046`

**Interfaces:**
- Consumes: None.
- Produces: `doa4::rpo::kBuildId == "m1-dev5"` (in default and `DOA4_RPO_TEST_BUILD` builds; `DOA4_RPO_RELEASE` continues to use `DOA4_RPO_BUILD_ID`).

- [ ] **Step 1: Update test pins first and verify they fail against `"m1-dev4"`**

Update `"m1-dev4"` → `"m1-dev5"` in `tests/host/rpo_client_host_test.cpp:160`, `tests/host/rp_switch_host_test.cpp:154,160`, and the build-id assertions in `tests/tools/test_np_tools.py`.
Run:
```powershell
cmd /c tests\host\run_rpo_client_test.bat
cmd /c tests\host\run_rp_switch_test.bat
```
Expected: FAIL on the `kBuildId == "m1-dev5"` assertion.

- [ ] **Step 2: Bump `kBuildId` in `src/retail/rpo_config.h`, `tools/rpo_probe.py`, and `tools/rp_pair.py`**

Update `"m1-dev4"` → `"m1-dev5"` in `src/retail/rpo_config.h:63` (and its header comment on lines 10–11 noting lower-tier Stage Select lockstep), `src/retail/rpo_delay.h:82`, `tools/rpo_probe.py:35`, and `tools/rp_pair.py:68-69,259,2134`.

- [ ] **Step 3: Run host & tool test suites to verify all `"m1-dev5"` pins pass**

Run (writing long suite output to a log file):
```powershell
cmd /c tests\host\run_rpo_client_test.bat
cmd /c tests\host\run_rp_switch_test.bat
py -3 -m unittest tests.tools.test_release_tools
py -3 -m unittest tests.tools.test_np_tools > out\stage_tiers_np_tools.log 2>&1
```
Expected: both host tests print `PASSED: <N> checks, 0 failures`, `test_release_tools` prints `OK`, and `out\stage_tiers_np_tools.log` ends with `OK` (exit code 0).

- [ ] **Step 4: Commit Task 2**

```powershell
git add src/retail/rpo_config.h src/retail/rpo_delay.h tools/rpo_probe.py tools/rp_pair.py tests/host/rpo_client_host_test.cpp tests/host/rp_switch_host_test.cpp tests/tools/test_np_tools.py
git commit --author="Dwreck <91009554+dwreckgg@users.noreply.github.com>" -m "chore(rpo): bump dev build id m1-dev4 to m1-dev5 for stage tier lockstep"
```

---

### Task 3: Guest Hooks, CMake Wiring & Game Build

**Files:**
- Create: `src/doa4_stage_tiers_hooks.cpp`
- Modify: `src/doa4_suits_hooks.cpp:949-954` (add `#include "doa4_stage_tiers.h"` and 1-line normalization at top of `REX_HOOK_RAW(sub_82537458)`)
- Modify: `CMakeLists.txt:31-35` (add `src/doa4_stage_tiers.cpp` and `src/doa4_stage_tiers_hooks.cpp` to `DEADORALIVE4_HOST_SOURCES`)

**Interfaces:**
- Consumes: All functions/constants from `src/doa4_stage_tiers.h` (Task 1), `doa4::np::Online()` (`src/net/np_session.h`), `doa4::sdk::GuestSpace()` (`src/doa4_sdk.h`), and guest PPC symbols (`sub_825379D0`, `sub_82538A88`, `sub_82538438`, `sub_825382A8`, `sub_8272FC68`, `sub_82538E88`, `sub_8253E3C8`, `sub_8253EB40`, `sub_82543010`, `sub_823BF868`, `sub_823DF010`, `sub_823BB568`, `sub_823E20E0`, `sub_8231F140`).
- Produces: Linked guest hooks in `dead_or_alive_4.exe`.

- [ ] **Step 1: Add Stage Select table-init normalization to `src/doa4_suits_hooks.cpp`**

Include `"doa4_stage_tiers.h"` in `src/doa4_suits_hooks.cpp`, and at the very top of `REX_HOOK_RAW(sub_82537458)` (before `FixedIf`), normalize `ctx.r3`:
```cpp
if (!doa4::np::Online()) {
  ctx.r3.u64 = doa4::stage_tiers::NormalizeForStageList(ctx.r3.u32);
}
```

- [ ] **Step 2: Implement `src/doa4_stage_tiers_hooks.cpp`**

Follow the exact `SavedContext` (full `PPCContext` + SSE MXCSR save/restore), `Mapped(...)` range check, `Be32`/`StoreBe32`/`LoadFloat`/`StoreFloat`, `DrawBox`, and `DrawText16` pattern from `src/doa4_ta_tag_all_hooks.cpp`. Gate every hook on `!doa4::np::Online()`. Implement:
1. `REX_HOOK_RAW(sub_825379D0)` (Stage Select entry): before calling `__imp__sub_825379D0`, read `cur = Be32(base, 0x8310B710)` and if `NormalizeForStageList(cur) != cur`, write the normalized parent ID back to `0x8310B710`.
2. `REX_HOOK_RAW(sub_82538A88)` (Stage Select input, runs in lockstep on both Shared Select fighters when `DAT_8310b720 == 0`):
   - Snapshot `scene_obj = ctx.r3.u32`, `prev_cursor = Be32(base, 0x8310B718)`, `prev_exit = Be32(base, 0x8310B63C)`.
   - Call `__imp__sub_82538A88(ctx, base)`.
   - Read `scene_state` (mapped check on `scene_obj + 0x28`, else skip). Check `ShouldProcessTierToggle(Be32(base, 0x8310B720) != 0, scene_state, prev_cursor, Be32(base, 0x8310B718), prev_exit, Be32(base, 0x8310B63C))`.
   - Check `cur_stage = Be32(base, 0x8310B710) < 0x100u` and `next = ToggleStageTier(uint8_t(cur_stage))`.
   - Poll rising-edge Up/Down (`(Be32(base, 0x830366E8 + slot * 0x2C) & kUpDownEdgeMask) != 0u`) on active pad `pad_idx = Be32(base, 0x8310B714)` (if `0xFFFFFFFFu`, iterate connected pads `0..3` where `base[0x830B8C84 + p] == 1`; else check only `pad_idx < 4 && base[0x830B8C84 + pad_idx] == 1`; slot `= base[0x82E76354 + p * 8] < 4`).
   - On edge: `StoreBe32(base, 0x8310B710, *next)`, play cue `9` via `sub_82543010` (`f1 = 1.0`), call `sub_82538E88` (`r3 = 0x8310B710`) inside `SavedContext`, and log `[doa4][STAGE-TIERS] toggled stage {:#04x} -> {:#04x}`.
3. `REX_HOOK_RAW(sub_82538438)` (Stage Select draw):
   - Read `raw_stage = Be32(base, 0x8310B710)`. If `norm = NormalizeForStageList(raw_stage); norm != raw_stage`, temporarily store `norm` into `0x8310B710` across `__imp__sub_82538438(ctx, base)` and restore `raw_stage` right after.
   - Compute `SelectViewerRole`:
     - `select_locked = Be32(base, 0x8310B720) != 0`; `in_online = Be32(base, 0x8310B784) != 0`.
     - If `!select_locked && in_online`, call `sub_8253E3C8()` inside `SavedContext` to get `is_mode3 = (r3 == 3)`.
     - If `!is_mode3`, compute `local_xuid` from `*(u32 BE*)(0x82E6EC10) + 0x10F0` (mapped check) and `picker_xuid` by calling `sub_8253EB40(Be32(base, 0x8310B714))` inside `SavedContext`, bounds-checking against `Be32(base, 0x833FBFA2)`, and reading `Be64(base, 0x833FBFA6 + idx * 0xC)` (mapped check).
     - Call `ResolveViewerRole(...)` and `BadgeForStage(uint8_t(raw_stage), role)`.
   - When a badge is returned, switch to `1280×720` (`sub_823BF868`), set `kUiScaleX/Y = 1.0f`, draw the native 9-slice pill (`sub_823DF010`: `0x905882B8u` when highlighted, `0x7828282Eu` when subtle) and text (`sub_823BB568`: `0xFFFFFFFFu` when highlighted, `0xFFE0ECF8u` when subtle) at `kTierBadgeLayout`, and restore `kUiScaleX/Y` + screen width/height.
4. `REX_HOOK_RAW(sub_825382A8)` (`stage_PickRandomStage`):
   - When `raw_stage = Be32(base, 0x8310B710)` is `< 0x100u` and `IsLowerTierStage(uint8_t(raw_stage))`:
     - If `Be32(base, 0x8310B784) != 0`, call `sub_8253E3C8()` inside `SavedContext`; if `== 2`, fall through to `__imp__sub_825382A8`.
     - Read `table_ptr = Be32(base, 0x8310B728)` and `table_cnt = Be32(base, 0x8310B72C)`. If `table_ptr != 0 && table_cnt > 0 && table_cnt <= 32` and `Mapped(table_ptr, table_cnt * 16u, kReadOnly)`:
       - If `StageTableHasEnabledParent(span(base + table_ptr, table_cnt * 16u), uint8_t(raw_stage))`, set `ctx.r3.u64 = raw_stage` and return.
   - Otherwise call `__imp__sub_825382A8(ctx, base)` untouched.
5. `REX_HOOK_RAW(sub_8272FC68)` (Sparring Reset):
   - Read `slot = base[0x82FCC967]`. If `slot < 2u` and `ShouldKeepLowerTierOnSparringReset(base[0x82FCC96E], base[0x83035CC4 + slot])`:
     - Temporarily write `0xFFu` to `base[0x830ADCDF + (slot ^ 1u) * 0xCu]` across `__imp__sub_8272FC68(ctx, base)` and restore the saved byte afterward.
   - Otherwise call `__imp__sub_8272FC68(ctx, base)` untouched.
6. `REX_HOOK_RAW(sub_823E20E0)` (optional spawn override) and `REX_HOOK_RAW(sub_8231F140)` (optional preview camera override):
   - In `sub_823E20E0`: read `slot = base[0x82FCC967]`; if `slot < 2u`, query `CustomLowerTierSpawn(base[0x83035CC4 + slot])`; if present, write the 4 big-endian floats into a 16-byte persistent `SystemHeapAlloc(16)` buffer and pass its guest address in `ctx.r3` before calling `__imp__sub_823E20E0`.
   - In `sub_8231F140`: if `ctx.r3.u32 < 0x100u`, query `CustomLowerTierPreviewCamera(uint8_t(ctx.r3.u32))`; if present, return `ctx.r3.u64 = uint16_t(*cam)` directly; else call `__imp__sub_8231F140`.

- [ ] **Step 3: Wire into `CMakeLists.txt` and build `dead_or_alive_4.exe`**

Add `src/doa4_stage_tiers.cpp` and `src/doa4_stage_tiers_hooks.cpp` to `DEADORALIVE4_HOST_SOURCES` in `CMakeLists.txt` right below `src/doa4_ta_tag_all_hooks.cpp`.

Build via `tools\np_build.bat` (check whether `out\build\win-amd64-release` is already configured; if not, configure with `DOA4_PGO=off` first) and redirect full build output to a log file:
```powershell
cmd /c "set DOA4_PGO=off && tools\np_build.bat build" > out\stage_tiers_build.log 2>&1
```
Expected: Exit code 0, `dead_or_alive_4.exe` links cleanly with zero errors or duplicate hook symbols.

- [ ] **Step 4: Re-run relevant host & tool tests after wiring**

Run:
```powershell
cmd /c tests\host\run_stage_tiers_test.bat
cmd /c tests\host\run_ta_tag_all_test.bat
cmd /c tests\host\run_suits_test.bat
py -3 -m unittest tests.tools.test_release_tools
```
Expected: all PASS with 0 failures.

- [ ] **Step 5: Commit Task 3**

```powershell
git add CMakeLists.txt src/doa4_suits_hooks.cpp src/doa4_stage_tiers_hooks.cpp
git commit --author="Dwreck <91009554+dwreckgg@users.noreply.github.com>" -m "feat(stage-tiers): hook stage select Up/Down toggle, badge, random guard, and sparring reset"
```

---

### Task 4: Live In-Game Verification (Offline + Online Pair) & Camera/Spawn Polish

**Files:**
- Possibly Modify (only if live inspection reveals a bad fallback preview camera `303` or bad fallback spawn `(0, 0)` on `0x16`/`0x1D`/`0x1E`):
  - `src/doa4_stage_tiers.cpp` (`CustomLowerTierSpawn` / `CustomLowerTierPreviewCamera`)
  - `tests/host/stage_tiers_host_test.cpp` (pin any verified override values)

**Interfaces:**
- Consumes: Built `out\build\win-amd64-release\dead_or_alive_4.exe` from Task 3.
- Produces: Verified offline + online evidence (logs + screenshots) and any needed verified spawn/camera entries committed and host-tested.

- [ ] **Step 1: Verify no DOA4 process is running, then run muted/minimized offline verification**

Verify no `dead_or_alive_4.exe` is running (`Get-Process dead_or_alive_4 -ErrorAction SilentlyContinue`).
Run offline verification (muted, minimized, unfocused, hidden helpers, scratch userdata) exercising:
1. **Stage Select UI & Live 3D Previews:** Navigate to Seaside Market (`0x0E`), Ninja Hideout (`0x0F`), and Temple on the Mountain (`0x10`); toggle Up/Down on each; capture screenshots to inspect:
   - Live 3D lower-tier preview (`0x16`, `0x1D`, `0x1E`) framing on fallback cam `303`.
   - Native stage title banner still reads Seaside Market / Ninja Hideout / Temple on the Mountain (never Tritower).
   - Native tier pill sits cleanly above the banner with no clipping/overlap.
   - Moving Left/Right resets to Upper; Random Stage (`0xFF`) shows no tier pill and rolls only retail stages.
2. **Offline Versus (Single & Tag with `doa4_tag_all_stages`), Fight Again, and Change Stage / B-backout:**
   - Start matches on `0x16`, `0x1D`, and `0x1E`; capture round-start screenshots and logs verifying fighter ground contact, arena bounds, camera, and audio.
   - Verify **Fight Again** stays on the chosen lower tier.
   - Verify **Change Stage** / **B-backout** restores the carousel cursor to the parent stage on Upper.
3. **Sparring Reset:**
   - Start Sparring on `0x16`, `0x1D`, and `0x1E`; trigger Reset (`sub_8272FC68`); verify fighters stay on the same lower tier.
   - Start Sparring on `0x0E` (upper), knock opponent down to `0x16`, trigger Reset; verify Reset still returns to `0x0E` (retail behavior preserved).

- [ ] **Step 2: Apply verified spawn or preview-camera overrides (if Step 1 found any issue)**

- If `(0.0, 0.0)` on `0x16` or `0x1E` spawns fighters off-arena/clipped, or if fallback camera `303` poorly frames `0x16`, `0x1D`, or `0x1E`:
  - Populate the verified values in `CustomLowerTierSpawn` / `CustomLowerTierPreviewCamera` in `src/doa4_stage_tiers.cpp`.
  - Add matching unit test assertions in `tests/host/stage_tiers_host_test.cpp`.
  - Rebuild (`tools\np_build.bat build > out\stage_tiers_build2.log 2>&1`), re-run `run_stage_tiers_test.bat`, re-verify screenshots in-game, and commit the polish.
- If all 3 fallback cameras and spawns look clean and playable in-game, skip code edits and record the verified evidence.

- [ ] **Step 3: Run 2-client DOA ONLINE verification (`tools/rp_pair.py`)**

Verify no other `dead_or_alive_4.exe` is running.
Run a muted, minimized, unfocused 2-client local `d4ro` room pair (`--rp online`, using `"m1-dev5"`) exercising:
1. Shared Select: picker navigates to Seaside Market / Ninja Hideout / Temple on the Mountain and presses Up/Down.
2. Verify both clients log `[doa4][STAGE-TIERS] toggled stage` on the same lockstep frame, watching opponent shows the read-only `LOWER: ...` badge (no `UP/DOWN` prompt) and live lower-tier 3D preview.
3. Start matches on `0x16`, `0x1D`, and `0x1E` — verify both clients load cleanly with zero desync (`rp_hash` clean) and return cleanly to the parent stage on Stage Select afterward.

- [ ] **Step 4: Run final regression suites before handoff**

Run (logging long outputs):
```powershell
cmd /c tests\host\run_stage_tiers_test.bat
cmd /c tests\host\run_ta_tag_all_test.bat
cmd /c tests\host\run_rpo_client_test.bat
cmd /c tests\host\run_rp_switch_test.bat
py -3 -m unittest tests.tools.test_release_tools
py -3 -m unittest tests.tools.test_np_tools > out\stage_tiers_final_np_tools.log 2>&1
```
Expected: 0 failures across every suite.
