# Offline Easy Mode Implementation Plan

> **For agentic workers:** REQUIRED SUB-SKILL: Use superpowers:subagent-driven-development (recommended) or superpowers:executing-plans to implement this plan task-by-task. Steps use checkbox (`- [ ]`) syntax for tracking.

**Goal:** Expose DOA4's dormant offline Easy difficulty in all five offline *Options → Game Settings* screens with a dedicated beginner-friendly AI behavior table, softened per-mode AI level curves, and Story/Time Attack unlocks enabled.

**Architecture:** A self-contained `doa4::easy_mode` module (`src/doa4_easy_mode.h/.cpp`) performs startup guest-memory installation (menu enable byte, 10×33-byte custom AI behavior table in a persistent `SystemHeapAlloc` buffer, and Easy-only AI level rows) plus pure guest-memory runtime helpers invoked by four thin `REX_HOOK_RAW` hooks in `src/doa4_app_hooks.cpp` (Team Battle level clamp and offline Easy unlock handling).

**Tech Stack:** C++23, ReXGlue (`REX_HOOK_RAW` / `REX_EXTERN`), clang / clang-cl + Ninja (`win-amd64-release`), standalone host unit test harness (`FakeGuest` + `doa4::GuestBytes`).

**Spec:** [docs/superpowers/specs/2026-12-10-offline-easy-mode-design.md](../specs/2026-12-10-offline-easy-mode-design.md)

## Global Constraints

- Offline play only: never modify online lobbies, and every runtime hook helper must be a no-op when `g_net_OnlineFlag` (`0x8310B784`, be32) is non-zero.
- Normal (`1`), Hard (`2`), and Very Hard (`3`) behavior, AI tables (`0x82E40AD0`, `0x82E40C20`, `0x82E40D70`), level rows, and unlock rules must remain byte-for-byte untouched.
- All static table writes (`0x82C34BC0`, `0x82E406BC`, `0x82C64E48`, `0x82C64EA8`, `0x82C65038`) are in writable `.data` (`0x82C00000..0x835AFFFF`) and run during `OnPostLoadXexImage` before guest code executes.
- Unlock bypass spoofing must never span `sub_82407FB8`'s fiber-yield loop (`xapi_SwitchToFiberContext_thunk`): clear-flag writes happen before `__imp__sub_82407FB8`, and RAII spoofing lives strictly inside synchronous hooks `sub_82408198` and `sub_824083F0`.
- Leave existing uncommitted `doa4_jannlee_taunt` work in the repository untouched.

## Review Focus

- **Online match active (`*0x8310B784 != 0`):** Team Battle clamp, clear-flag recording, and RAII unlock bypass must all do nothing even if difficulty is `0`.
- **Null profile or out-of-range character/profile index (`*0x83035CC8 == 0`, `charId >= 25`, `profileIdx >= 23`):** `RecordEasyClearFlag` and `ScopedUnlockBypass` must return safely without writing memory.
- **Non-Easy difficulty (`1`, `2`, `3`) isolation:** `Install` must not alter Normal/Hard/Very Hard table entries or pointers, and all runtime helpers must be no-ops when `g_fight_MatchRuleOpponentAiSet != 0`.
- **RAII restoration on non-clear / unexpected mode / already-non-zero profile byte:** `ScopedUnlockBypass` must restore every byte it touched (and never zero a profile byte that was non-zero before entry).
- **Invalid buffer or unexpected XEX sentinel:** `Install` with `buf_addr == 0` or mismatched stock bytes at `0x82C34BC0` / `0x82E406BC[0]` must fail cleanly with a non-empty error string and write zero bytes.

---

### Task 1: `doa4_easy_mode` module and host unit tests

**Files:**
- Create: `doa4-recomp/src/doa4_easy_mode.h`
- Create: `doa4-recomp/src/doa4_easy_mode.cpp`
- Create: `doa4-recomp/tests/host/easy_mode_host_test.cpp`
- Create: `doa4-recomp/tests/host/run_easy_mode_test.bat`

**Interfaces:**
- Consumes: `doa4::GuestBytes` (`src/doa4_guest.h`)
- Produces (`namespace doa4::easy_mode`):
  - `inline constexpr uint32_t kGuestBufferSize = 0x200;`
  - Guest address constants: `kDiffMenuEnableAddr = 0x82C34BC0`, `kAiTablePtrsAddr = 0x82E406BC`, `kOrigNormalAiTableAddr = 0x82E40AD0`, `kStoryTimeAttackLevelsAddr = 0x82C64E48`, `kSurvivalLevelsAddr = 0x82C64EA8`, `kVersusLevelsAddr = 0x82C65038`, `kOnlineFlagAddr = 0x8310B784`, `kGameModeAddr = 0x83035CC0`, `kAiDifficultyAddr = 0x83035CC3`, `kProfilePtrAddr = 0x83035CC8`, `kMatchRuleDiffAddr = 0x82FCC8EE`, `kRoundIndexAddr = 0x82FCCC43`, `kPlayedCharIdAddr = 0x830ACFCD`, `kCharToProfileAddr = 0x82C59FF8`, `kProfileStoryDiffOff = 0x00`, `kProfileTimeAttackDiffOff = 0x04`, `kProfileStoryClearedOff = 0x4007`, `kProfileTimeAttackClearedOff = 0x401E`, `kModeStory = 3`, `kModeTimeAttack = 4`.
  - `inline constexpr size_t kAiTableRows = 10; inline constexpr size_t kAiRowBytes = 0x21;`
  - `const std::array<std::array<uint8_t, kAiRowBytes>, kAiTableRows>& EasyAiTable();`
  - `std::string Install(const GuestBytes& guest, uint32_t buf_addr);`
  - `void ClampTeamBattleEasyDifficulty(const GuestBytes& guest);`
  - `void RecordEasyClearFlag(const GuestBytes& guest, uint8_t cleared);`
  - `class ScopedUnlockBypass { public: ScopedUnlockBypass(const GuestBytes& guest, bool include_profile_difficulty); ~ScopedUnlockBypass(); ... };`

- [ ] **Step 1: Write the failing host unit test (`tests/host/easy_mode_host_test.cpp` and `tests/host/run_easy_mode_test.bat`)**

Test cases to include (using the same `FakeGuest` + `CHECK(...)` pattern as `tests/host/jannlee_taunt_host_test.cpp`):
1. `TestInstallAppliesMenuTableAndLevels`: seeds retail bytes (`0x82C34BC0 = {0,1,1,1}`, `0x82E406BC = {0x82E40AD0, 0x82E40AD0, 0x82E40C20, 0x82E40D70}`, Story/TA/Survival/Versus level rows for `diff 0..3`), calls `Install(guest, 0x40001000)`. Asserts empty error; `0x82C34BC0 == {1,1,1,1}`; `0x82E406BC[0] == 0x40001000` while `[1..3]` remain unchanged; all `10 * 33` bytes at `0x40001000` equal `EasyAiTable()`; Story/TA `diff 0` equals `{0,0,0,0,0,1,1,1,2,2,2}` and `diff 1..3` unchanged; Survival `diff 0` (100 bytes) are all `<= 2` and `diff 1..3` unchanged; Versus `diff 0` `{level, row_idx}` equals `{0, 0}` and `diff 1..3` unchanged.
2. `TestEasyAiTableGentlerThanNormal`: asserts every row `0..9` of `EasyAiTable()` has strictly greater neutral delay (`+0x00 >= 6`, `+0x01 >= 8`), post-hit wait (`+0x02 >= 10`), chain delay (`+0x04 >= 16`), lower guess-counter (`+0x12 <= 0x24`), lower seen-counter (`+0x15 <= 0x1E`), imperfect exact-hold match (`+0x16 <= 0x78`), lower chain/combo follow-up (`+0x0D <= 0x88`, `+0x0E <= 0x68`), lower reaction/guard (`+0x0B <= 0x30`), and preserves signed weight deltas (`+0x1E == 0xF6`, `+0x1F == 0xF6`, `+0x20 == 0xFE`).
3. `TestInstallValidationFailureWritesNothing`: asserts `Install(guest, 0)` and `Install` with wrong `0x82C34BC0` or wrong `0x82E406BC[0]` return non-empty error strings and leave seeded bytes unmodified.
4. `TestTeamBattleClamp`: asserts offline Easy clamps `g_fight_AiDifficulty` (`0x83035CC3`) to `0` (rounds `0..1`), `1` (rounds `2..3`), `2` (rounds `4..9`); asserts Normal (`diff=1`) and Online (`*0x8310B784 = 1`) leave `0x83035CC3` unchanged.
5. `TestRecordEasyClearFlag`: asserts offline Easy + `cleared=1` sets `storyClearedNormal[idx]` (mode 3) and `timeAttackClearedNormal[idx]` (mode 4); asserts `cleared=0`, `diff=1`, `online=1`, `profile=0`, `charId=25`, `profileIdx=23`, and mode 6 (Survival) write nothing.
6. `TestScopedUnlockBypass`: asserts offline Easy raises `0x82FCC8EE` to `1` (and `storyDifficulty`/`timeAttackDifficulty` to `1` when `include_profile_difficulty=true` and currently `0`) inside scope and restores exact original bytes on destruction; asserts non-Easy, online, null profile, non-Story/TA mode, and pre-existing non-zero profile difficulty are left untouched.

- [ ] **Step 2: Run the host test to verify it fails before implementation**

Run: `cmd /c C:\Users\fsop1\doa4\doa4-recomp\tests\host\run_easy_mode_test.bat`
Expected: FAIL (`doa4_easy_mode.h` not found).

- [ ] **Step 3: Implement `src/doa4_easy_mode.h` and `src/doa4_easy_mode.cpp`**

Implement all declared constants, `EasyAiTable()` (10-row × 33-byte table matching the spec's parameter ranges and gentle progression from row 0 to row 9), `Install`, `ClampTeamBattleEasyDifficulty`, `RecordEasyClearFlag`, and `ScopedUnlockBypass`.

- [ ] **Step 4: Run the host test to verify it passes**

Run: `cmd /c C:\Users\fsop1\doa4\doa4-recomp\tests\host\run_easy_mode_test.bat`
Expected: PASS (exit code 0, all test cases printed OK).

---

### Task 2: Integrate `doa4_easy_mode` into startup, hooks, and CMake build

**Files:**
- Modify: `doa4-recomp/CMakeLists.txt:14-42`
- Modify: `doa4-recomp/src/dead_or_alive_4_app.h:45-62`, `253-263`, `662-688`
- Modify: `doa4-recomp/src/doa4_app_hooks.cpp:15-35`, `665-675`

**Interfaces:**
- Consumes: `doa4::easy_mode::{kGuestBufferSize, Install, ClampTeamBattleEasyDifficulty, RecordEasyClearFlag, ScopedUnlockBypass}` from Task 1.
- Produces: startup call `SetUpEasyMode()` in `DeadOrAlive4App::OnPostLoadXexImage()`, plus four `REX_HOOK_RAW` hooks (`sub_823F6678`, `sub_82407FB8`, `sub_82408198`, `sub_824083F0`) in `src/doa4_app_hooks.cpp`.

- [ ] **Step 1: Add `src/doa4_easy_mode.cpp` to `DEADORALIVE4_SOURCES` in `CMakeLists.txt`**

Add `src/doa4_easy_mode.cpp` right alongside `src/doa4_jannlee_taunt.cpp`.

- [ ] **Step 2: Wire `SetUpEasyMode()` in `src/dead_or_alive_4_app.h`**

Include `"doa4_easy_mode.h"`, call `SetUpEasyMode()` from `OnPostLoadXexImage()` right after `SetUpJannLeeTaunt()`, and implement `SetUpEasyMode()` mirroring `SetUpJannLeeTaunt()` (`SystemHeapAlloc(doa4::easy_mode::kGuestBufferSize)`, `doa4::easy_mode::Install(guest_, buf)`, log info/error with `[doa4][EASY]`).

- [ ] **Step 3: Add the four runtime hooks in `src/doa4_app_hooks.cpp`**

Include `"doa4_easy_mode.h"`, declare `REX_EXTERN` for `__imp__sub_823F6678`, `__imp__sub_82407FB8`, `__imp__sub_82408198`, `__imp__sub_824083F0`, and define:
- `REX_HOOK_RAW(sub_823F6678)`: calls `__imp__sub_823F6678(ctx, base)` then `ClampTeamBattleEasyDifficulty(guest)`.
- `REX_HOOK_RAW(sub_82407FB8)`: calls `RecordEasyClearFlag(guest, ctx.r3.u8)` BEFORE `__imp__sub_82407FB8(ctx, base)`.
- `REX_HOOK_RAW(sub_82408198)`: creates `ScopedUnlockBypass bypass(guest, true);` then calls `__imp__sub_82408198(ctx, base)`.
- `REX_HOOK_RAW(sub_824083F0)`: creates `ScopedUnlockBypass bypass(guest, false);` then calls `__imp__sub_824083F0(ctx, base)`.

- [ ] **Step 4: Run all host tests and build `dead_or_alive_4.exe`**

Run:
1. `cmd /c C:\Users\fsop1\doa4\doa4-recomp\tests\host\run_easy_mode_test.bat`
2. `cmd /c C:\Users\fsop1\doa4\doa4-recomp\tests\host\run_jannlee_taunt_test.bat`
3. `cmake --build C:\Users\fsop1\doa4\doa4-recomp\out\build\win-amd64-release --target dead_or_alive_4`

Expected: both host test binaries exit 0 and `dead_or_alive_4.exe` compiles and links cleanly with zero errors.
