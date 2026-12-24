# Time Attack (Tag) — All Stages Mode & Leaderboard Implementation Plan

> **For agentic workers:** REQUIRED SUB-SKILL: Use superpowers:subagent-driven-development (recommended) or superpowers:executing-plans to implement this plan task-by-task. Steps use checkbox (`- [ ]`) syntax for tracking.

**Goal:** Add an **All Stages** variant of **Time Attack (Tag)** prompted via a native DOA4 selectable 2-row panel right after picking Tag Battle in the Time Attack menu, drawing 5 distinct stages from all 16 playable stages, protecting retail local save PBs, and uploading/viewing dedicated per-difficulty online leaderboards (`0x30`–`0x33`) both post-run and via a `Y` toggle in **DOA Online -> World Ranking**.

**Architecture:** A pure standard-library C++ core (`src/doa4_ta_tag_all.h/.cpp`) owns the 16-stage pool, `{0x20, 0x02, 0x21, 0x22} <-> {0x30..0x33}` view-ID map, prompt state machine, mode/World Ranking lifecycle flags, label formatting, and `X_USER_STATS_VIEW` restoration. Custom views `0x30`–`0x33` register in a companion `kCustomTitleColumns` table in `rp_stats` and in `rpo_board_hold::kBoardViews` / `rpo_live::kPrefetchViews` (zero Go server changes), `rp_live.cpp` remaps at the Xbox Live boundary, and `src/doa4_ta_tag_all_hooks.cpp` hooks the Time Attack menu, stage pool, local-PB write, and World Ranking / Screen S UI.

**Tech Stack:** C++23 (`clang-cl` / CMake / ReXGlue SDK `REX_HOOK_RAW`), Windows `.bat` host tests + `tests/host/posix_manifest.txt`, existing `d4ro` Go server (unchanged).

**Spec:** [docs/superpowers/specs/2026-12-08-time-attack-tag-all-stages-design.md](../specs/2026-12-08-time-attack-tag-all-stages-design.md)

## Global Constraints

- Implement in a dedicated git worktree branched off `0.4.24` (do not touch uncommitted freecam edits in `wt-041-rel`).
- Zero changes to `server/` (`d4ro`) or `rpo_wire` protocol.
- Keep `rp_stats.h`'s generated 555-entry `kTitleColumns` (and its FNV hash pin in `rp_stats_host_test.cpp`) untouched; register custom views `0x30..0x33` in a separate `kCustomTitleColumns` array.
- Pure logic modules (`src/doa4_ta_tag_all.h/.cpp`) must include zero `rex/` or Windows headers so they build cleanly in Windows and Linux POSIX host tests (`tests/host/posix_manifest.txt`, validated by `tests/tools/test_release_tools.py`).
- All guest hooks must be no-ops when `doa4::np::Active()` is true, preserve guest registers (`r3..r10`, `f1..f2`, `lr`, `fpscr`) around nested guest calls, and check mapped ranges before dereferencing guest pointers.
- Never overwrite retail local save-profile Time Attack (Tag) records (`sub_823DB5F0`) or retail online views (`0x20`, `0x02`, `0x21`, `0x22`) during an All Stages run.

## Review Focus

- **Same-frame confirm leak on prompt open:** Pressing `A` on Tag Battle opens the prompt; if the opening frame is also stepped for confirm input, it silently confirms Retail Stages. Pinned in Task 1 (`PromptState` ignores confirm until open and Task 4 opens prompt via `sub_82536E38` intercept without stepping the prompt until the next frame).
- **Async board hold completion after user toggles `Y` or exits World Ranking:** `BoardStep` must restore the hold's captured `guest_view_ids` (not re-query live `ShouldRemapStatsEnum()`), so an in-flight completion never writes a mismatched `dwViewId`. Pinned in Task 1 (`RestoreGuestViewIds`), Task 2 (`Hold::guest_view_ids`), and Task 3 (`BoardStep`).
- **Back-out vs Retry lifecycle:** Backing out from Character Select to Page 1 (`sub_8252E4B8`), committing Single Battle (`sub_8252E690`), entering Main Menu (`sub_8252DAB8`), or entering DOA Online (`sub_824A6BC8`) must clear `all_stages_run`, while in-mode Retry / Play Again keeps `all_stages_run == true`. Pinned in Task 1 (`ModeState` tests) and Task 4 hooks.
- **Empty (0-row) board & Friends/Personal ranking `Y` toggle:** Pressing `Y` on `cat == 4` must run before `sub_824A92A8`'s 0-row fast path and in `sub_824A9868`, and `ShouldRemapStatsRead()` must match `ShouldRemapStatsEnum()` in World Ranking so Friends/Personal ranking shows All Stages records when toggled. Pinned in Task 1 (`ModeState` tests) and Task 4 hooks.
- **Strict view-ID allowlist on remap:** Remapping must only ever alter `{0x20, 0x02, 0x21, 0x22}` — unrelated views (`0x01`, `0x0D`, `0x0F`, `0x08`, etc.) must always pass through untouched even while `all_stages_run` or `world_ranking_all_stages` is active. Pinned in Task 1 (`MaybeRemapView` test).

---

### Task 1: Pure Core Module (`doa4_ta_tag_all`) & Host Tests

**Files:**
- Create: `src/doa4_ta_tag_all.h`
- Create: `src/doa4_ta_tag_all.cpp`
- Create: `tests/host/ta_tag_all_host_test.cpp`
- Create: `tests/host/run_ta_tag_all_test.bat`
- Modify: `tests/host/posix_manifest.txt` (add `ta_tag_all` run line in alphabetical order)

**Interfaces:**
- Consumes: C++23 standard library only (`<array>`, `<atomic>`, `<cstdint>`, `<optional>`, `<span>`).
- Produces (namespace `doa4::ta_tag_all`):
  - `inline constexpr uint32_t kViewEasy = 0x00000030u, kViewNormal = 0x00000031u, kViewHard = 0x00000032u, kViewVeryHard = 0x00000033u;`
  - `inline constexpr std::array<uint8_t, 17> kAllStagesPool = {0x25, 0x15, 0x1F, 0x13, 0x17, 0x0E, 0x0F, 0x14, 0x24, 0x18, 0x0D, 0x10, 0x0C, 0x1A, 0x11, 0x0A, 0xFF};`
  - `std::optional<uint32_t> RetailToAllStagesView(uint32_t retail_view);`
  - `std::optional<uint32_t> AllStagesToRetailView(uint32_t all_view);`
  - `uint32_t MaybeRemapView(uint32_t view, bool active);`
  - `enum class PromptAction : uint8_t { kNone, kMoved, kConfirmRetail, kConfirmAllStages, kCancel };`
  - `struct PromptState`: `bool open = false; uint8_t cursor = 0; void Open(); void Close(); PromptAction Step(bool up_edge, bool down_edge, bool confirm_edge, bool cancel_edge);`
  - `struct ModeState`: pure testable state machine with `OnPromptConfirmed(bool all_stages)`, `OnMainMenuEnter()`, `OnSubMenuEnter()`, `OnSubMenuCommit(bool is_tag)`, `OnOnlineEntry()`, `OnWorldRankingEnter(uint32_t cat)`, `OnWorldRankingExit()`, `ToggleWorldRankingAllStages()` (returns `bool` toggled), `ShouldRemapStatsWrite()`, `ShouldRemapStatsRead()`, `ShouldRemapStatsEnum()`, `ShouldShowAllStagesLabel()`, `AllStagesRunActive()`, `InWorldRanking()`, `WorldRankingCat()`, `WorldRankingAllStages()`.
  - Global thread-safe wrappers in `doa4::ta_tag_all` backed by one mutex-guarded/atomic `ModeState` instance: same method names plus `ResetGlobalForTest()`.
  - `bool RestoreGuestViewIds(std::span<uint8_t> reply_bytes, std::span<const uint32_t> guest_view_ids);`
  - `const char16_t* AllStagesDifficultyLabel(uint32_t subtab);` (`0..3` -> `u"Normal (All)"`, `u"Hard (All)"`, `u"Very Hard (All)"`, `u"Easy (All)"`, else `nullptr`)
  - `const char16_t* WorldRankingToggleHint(bool all_stages);` (`false` -> `u"@Y  All Stages"`, `true` -> `u"@Y  Retail Stages"`)

- [ ] **Step 1: Write the failing host test `tests/host/ta_tag_all_host_test.cpp` and runner `tests/host/run_ta_tag_all_test.bat`**

Test cases to assert in `tests/host/ta_tag_all_host_test.cpp`:
1. `TestStagePool`: `kAllStagesPool.size() == 17`, `kAllStagesPool[16] == 0xFF`, first 16 entries are all unique, none is `0xFF`, contains all 3 retail Tag stages (`0x14, 0x24, 0x25`), all 12 TA Single stages (`0x0A, 0x0D, 0x0E, 0x0F, 0x10, 0x11, 0x14, 0x15, 0x18, 0x1A, 0x24, 0x25`), and all 4 extra Versus stages (`0x0C, 0x13, 0x17, 0x1F`).
2. `TestViewMapping`: bidirectional checks `0x20 <-> 0x30`, `0x02 <-> 0x31`, `0x21 <-> 0x32`, `0x22 <-> 0x33`; `MaybeRemapView(v, false) == v`; non-TA-Tag views (`0x01, 0x03, 0x07, 0x08, 0x0C, 0x0D, 0x0F, 0x12, 0x1B, 0x23, 0x30`) return unchanged when `active == true`.
3. `TestPromptState`: closed ignores all inputs (`kNone`); `Open()` sets `open == true, cursor == 0`; `up_edge` / `down_edge` flips `cursor` `0 <-> 1` returning `kMoved`; simultaneous `up_edge && down_edge` returns `kNone` without moving; `cancel_edge` closes and returns `kCancel` (taking precedence over `confirm_edge` if both set); `confirm_edge` at `cursor == 0` closes and returns `kConfirmRetail`; at `cursor == 1` closes and returns `kConfirmAllStages`; subsequent `Step` after close returns `kNone`.
4. `TestModeStateLifecycle`:
   - Confirming All Stages sets `ShouldRemapStatsWrite() && ShouldRemapStatsRead() && ShouldRemapStatsEnum() && ShouldShowAllStagesLabel()`; stays active across repeated reads/writes (Retry / Play Again).
   - `OnSubMenuEnter()` clears `all_stages_run`.
   - `OnPromptConfirmed(true)` followed by `OnSubMenuCommit(true)` keeps `all_stages_run`; `OnSubMenuCommit(false)` clears it.
   - `OnMainMenuEnter()` and `OnOnlineEntry()` clear `all_stages_run`, `in_world_ranking`, `world_ranking_all_stages`.
   - `OnWorldRankingEnter(4)` clears `all_stages_run`, starts with `world_ranking_all_stages == false`, `ToggleWorldRankingAllStages()` returns `true` and flips `ShouldRemapStatsEnum()`, `ShouldRemapStatsRead()`, and `ShouldShowAllStagesLabel()` to `true` while `ShouldRemapStatsWrite()` stays `false`!
   - `OnWorldRankingEnter(3)` (TA Single) or `OnWorldRankingEnter(0)`: `ToggleWorldRankingAllStages()` returns `false` and all remap predicates stay `false`.
   - `OnWorldRankingExit()` clears `in_world_ranking` and `world_ranking_all_stages`.
5. `TestRestoreGuestViewIds`: builds synthetic 1-view and 2-view `X_USER_STATS_READ_RESULTS` big-endian buffers with wire view IDs `0x31` / `0x32` and non-zero `total_view_rows`/`num_rows`/`rows_ptr` payload bytes; `RestoreGuestViewIds` returns `true`, overwrites only `dwViewId` at `8 + 16*v` with `{0x02, 0x21}`, leaves every other byte intact; rejects truncated buffers (`< 8` bytes, `< 8 + 16*num_views`) and mismatched `num_views > guest_view_ids.size()` returning `false` without mutating bytes.
6. `TestLabels`: checks exact `u"Normal (All)"`, `u"Hard (All)"`, `u"Very Hard (All)"`, `u"Easy (All)"`, `nullptr` for `subtab >= 4`, and `WorldRankingToggleHint(false/true)`.

Create `tests/host/run_ta_tag_all_test.bat` modeled on `tests/host/run_random_costume_slot_test.bat` compiling `ta_tag_all_host_test.cpp` and `src/doa4_ta_tag_all.cpp` with `clang-cl /nologo /std:c++latest /EHsc /O2 /D_MSVC_STL_HARDENING=1`.

- [ ] **Step 2: Run test to verify it fails**

Run: `cmd /c tests\host\run_ta_tag_all_test.bat`
Expected: `BUILD FAILED` (`doa4_ta_tag_all.h` not found).

- [ ] **Step 3: Implement `src/doa4_ta_tag_all.h` and `src/doa4_ta_tag_all.cpp`, and add `ta_tag_all` to `tests/host/posix_manifest.txt`**

Add `ta_tag_all | tests/host/ta_tag_all_host_test.cpp src/doa4_ta_tag_all.cpp | -D_GLIBCXX_ASSERTIONS` in exact alphabetical position in `tests/host/posix_manifest.txt` (between `suits_manifest` and `teleport_light` or matching `test_release_tools.py` sort order). Use a single `std::mutex` guarding the process-wide `ModeState` inside `src/doa4_ta_tag_all.cpp` so cross-thread reads from `rp_live.cpp` are data-race free.

- [ ] **Step 4: Run tests to verify they pass**

Run: `cmd /c tests\host\run_ta_tag_all_test.bat`
Expected: `PASSED: <N> checks, 0 failures`
Run: `python -m unittest tests.tools.test_release_tools` (from repo root)
Expected: `OK` (validates `posix_manifest.txt` matches `run_ta_tag_all_test.bat`).

- [ ] **Step 5: Commit**

```powershell
git add src/doa4_ta_tag_all.h src/doa4_ta_tag_all.cpp tests/host/ta_tag_all_host_test.cpp tests/host/run_ta_tag_all_test.bat tests/host/posix_manifest.txt
git commit -m "feat(ta-tag-all): add pure stage pool, view remap, prompt, and mode state module"
```

---

### Task 2: Register Custom Leaderboard Views (`0x30`–`0x33`) in `rp_stats`, `rpo_board_hold`, and `rpo_live`

**Files:**
- Modify: `src/retail/rp_stats.h:425-432`
- Modify: `src/retail/rp_stats.cpp:254-305`
- Modify: `src/retail/rpo_board_hold.h:64-82`
- Modify: `src/retail/rpo_live.h:663-666`
- Test: `tests/host/rp_stats_host_test.cpp`
- Test: `tests/host/rpo_stats_host_test.cpp`
- Test: `tests/host/rpo_board_hold_host_test.cpp`
- Test: `tests/host/rpo_live_stats_host_test.cpp`

**Interfaces:**
- Consumes: view IDs `0x30`, `0x31`, `0x32`, `0x33` (matching Task 1's `kViewEasy..kViewVeryHard`).
- Produces:
  - `doa4::rp::stats::kCustomTitleColumns` (`std::array<TitleColumn, 20>`): 5 entries per view `0x30..0x33`: `{v, 1, 0x10000005, false}`, `{v, 2, 0x00000005, false}`, `{v, 3, 0x00000006, false}`, `{v, 4, 0x00000007, false}`, `{v, 65534, 0x20000006, false}`.
  - `doa4::rp::stats::InTitleTable`, `FindTitleColumn`, `FindTitleProperty`, `RowFromRecord` recognize both `kTitleColumns` (555 entries, untouched) and `kCustomTitleColumns` (20 entries).
  - `doa4::rpo::board_hold::kBoardViews` (`std::array<uint32_t, 25>`): existing 21 views + `{0x30, 0x31, 0x32, 0x33}`.
  - `doa4::rpo::board_hold::Hold::guest_view_ids` (`std::vector<uint32_t>`).
  - `doa4::rpo::live::kPrefetchViews` (`std::array<uint32_t, 25> = board_hold::kBoardViews`).

- [ ] **Step 1: Add failing assertions to the 4 existing host tests**

1. `tests/host/rp_stats_host_test.cpp`: keep the existing `kTitleColumns.size() == 555` and FNV pin untouched; add assertions that for every `v` in `{0x30u, 0x31u, 0x32u, 0x33u}`: `InTitleTable(v)` is true, `FindTitleColumn(v, 1)->property == 0x10000005`, `FindTitleColumn(v, 2)->property == 0x00000005`, `FindTitleColumn(v, 3)->property == 0x00000006`, `FindTitleColumn(v, 4)->property == 0x00000007`, `FindTitleColumn(v, 65534)->property == 0x20000006` (all `sum == false`), `FindTitleProperty(v, 0x20000006)->column == 65534`, and `RowFromRecord(v, {{"p10000005", "0000afc8"}, {"p20000006", "000fffffffff5038"}}, {1, 2, 3, 4})` returns a row with `rating == 0x000FFFFFFFFF5038ll` and 4 columns.
2. `tests/host/rpo_stats_host_test.cpp`: assert `RatingPropOf(0x30..0x33) == 0x2006u`, `AskFor(0, xuid, 10, {{0x31, {1, 2, 3, 4}}})` produces a valid `BoardKey` with `view == 0x31`, and `ToWireProp(0x31, 0x20000006, "000fffffffff5038")` has `op == 0, type == 2, prop_id == 0x2006`.
3. `tests/host/rpo_board_hold_host_test.cpp`: update expected `kBoardViews` array from 21 to 25 (appending `0x30, 0x31, 0x32, 0x33`) and assert `InAllowList` accepts `0x30..0x33`.
4. `tests/host/rpo_live_stats_host_test.cpp`: update `kBoardViewsLiteral` from 21 to 25 (`0x30..0x33`), update the prefetch count assertions (`21 -> 25`, `22 -> 26`, etc.) so sign-in prefetch verifies all 25 views are fetched.

- [ ] **Step 2: Run the 4 host tests to verify they fail**

Run:
```powershell
cmd /c tests\host\run_rp_stats_test.bat
cmd /c tests\host\run_rpo_stats_test.bat
cmd /c tests\host\run_rpo_board_hold_test.bat
cmd /c tests\host\run_rpo_live_stats_test.bat
```
Expected: FAIL on the new `0x30..0x33` assertions / size mismatches.

- [ ] **Step 3: Implement `kCustomTitleColumns`, `rp_stats.cpp` dual-table lookup, `kBoardViews` (25), `Hold::guest_view_ids`, and `kPrefetchViews` (25)**

In `src/retail/rp_stats.h`, define `kCustomTitleColumns` right after `// END GENERATED TITLE TABLE` (do not modify anything between `BEGIN` and `END GENERATED TITLE TABLE`). In `src/retail/rp_stats.cpp`, search `kTitleColumns` then `kCustomTitleColumns` in `InTitleTable`, `FindTitleColumn`, `FindTitleProperty`, and the `std::any_of` check inside `RowFromRecord`. Update `rpo_board_hold.h` and `rpo_live.h`.

- [ ] **Step 4: Run all 4 host tests to verify they pass**

Run the 4 `.bat` commands from Step 2.
Expected: all 4 print `PASSED: <N> checks, 0 failures`.

- [ ] **Step 5: Commit**

```powershell
git add src/retail/rp_stats.h src/retail/rp_stats.cpp src/retail/rpo_board_hold.h src/retail/rpo_live.h tests/host/rp_stats_host_test.cpp tests/host/rpo_stats_host_test.cpp tests/host/rpo_board_hold_host_test.cpp tests/host/rpo_live_stats_host_test.cpp
git commit -m "feat(retail): register Time Attack Tag All Stages leaderboard views 0x30-0x33"
```

---

### Task 3: Live-Boundary View-ID Remapping (`rp_live.cpp` & `rpo_promo_hooks.cpp`)

**Files:**
- Modify: `src/retail/rp_live.cpp` (`StatsEnum`, `StatsRead`, `StatsWrite`, `BoardStep`)
- Modify: `src/retail/rpo_promo_hooks.cpp:186-206` (`sub_824A6BC8` entry clears All Stages run & World Ranking flags)

**Interfaces:**
- Consumes: `doa4::ta_tag_all::ShouldRemapStatsRead()`, `ShouldRemapStatsWrite()`, `ShouldRemapStatsEnum()`, `MaybeRemapView()`, `RestoreGuestViewIds()`, `OnOnlineEntry()` (Task 1); `rpo::board_hold::Hold::guest_view_ids` (Task 2).
- Produces: transparent wire-level remapping for `{0x20, 0x02, 0x21, 0x22} <-> {0x30, 0x31, 0x32, 0x33}` on `XUserReadStats`, `XSessionWriteStats`, `XamUserCreateStatsEnumerator`, and async `BoardStep` completions without altering guest-visible `X_USER_STATS_VIEW.dwViewId`.

- [ ] **Step 1: Wire `StatsRead` remapping in `src/retail/rp_live.cpp`**

Right after `views = stats::DecodeSpecs(...)`:
- Record `guest_view_ids` from `views`.
- If `doa4::ta_tag_all::ShouldRemapStatsRead()`, build `wire_views` by replacing each `v.id` via `doa4::ta_tag_all::MaybeRemapView(v.id, true)`.
- Pass `wire_views` into `stats::BuildReply` and `stats::Describe`.
- If `code == stats::kSuccess` and any view was remapped, call `doa4::ta_tag_all::RestoreGuestViewIds(reply.bytes, guest_view_ids)` before `std::memcpy(Host(r.results_ptr), ...)`.

- [ ] **Step 2: Wire `StatsWrite` remapping in `src/retail/rp_live.cpp`**

In `StatsWrite`:
- Read `const bool remap = doa4::ta_tag_all::ShouldRemapStatsWrite();` once before the view loop.
- For each `stats::WriteView v` in `views`: compute `const uint32_t wire_id = doa4::ta_tag_all::MaybeRemapView(v.id, remap);` and pass `wire_id` to `online_views.emplace_back(wire_id, ...)` and offline `store->WriteStats(r.xuid, wire_id, ..., stats::SumCombine(wire_id, &sums))`, and record `wire_id` in `ViewLine` so `live_calls.log` logs the actual written wire view (`0x00000030`..`0x00000033`).

- [ ] **Step 3: Wire `StatsEnum` and `BoardStep` remapping in `src/retail/rp_live.cpp`**

In `StatsEnum`:
- Right after `rep.views = stats::DecodeSpecs(...)`, save `std::vector<uint32_t> guest_view_ids` from `*rep.views`.
- If `doa4::ta_tag_all::ShouldRemapStatsEnum()`, remap each `v.id` inside `*rep.views` via `MaybeRemapView(v.id, true)` (so `BoardFor`, `AskFor`, `InAllowList`, `hold->views`, `hold->key`, `BuildPageResults`, `BuildResults`, and log lines all consistently operate on wire views `0x30..0x33`).
- On `hold`, store `hold->guest_view_ids = guest_view_ids;`!
- On the sync reply path (`reply.code == stats_enum::kSuccess`), call `doa4::ta_tag_all::RestoreGuestViewIds(reply.bytes, guest_view_ids)` before copying into `item_bytes` and `Host(block)`.

In `BoardStep`:
- In Phase A (`v.built = stats_enum::BuildPageResults(...)`), copy `h.guest_view_ids` onto `Seen` and immediately call `doa4::ta_tag_all::RestoreGuestViewIds(v.built->bytes, v.guest_view_ids)` when `v.built->code == stats_enum::kSuccess` (before Phase B copies `v.built->bytes` into guest `h->buffer`).

- [ ] **Step 4: Clear run/World Ranking flags on DOA Online entry in `src/retail/rpo_promo_hooks.cpp`**

At the very top of `REX_HOOK_RAW(sub_824A6BC8)`, call `doa4::ta_tag_all::OnOnlineEntry();` so entering DOA Online always clears any stale `all_stages_run` or `in_world_ranking` flag (runs regardless of `Online()` or phase).

- [ ] **Step 5: Run host tests to ensure no regressions**

Run:
```powershell
cmd /c tests\host\run_ta_tag_all_test.bat
cmd /c tests\host\run_rp_enum_test.bat
cmd /c tests\host\run_rp_board_ui_test.bat
cmd /c tests\host\run_rpo_promos_test.bat
```
Expected: all pass (`0 failures`).

- [ ] **Step 6: Commit**

```powershell
git add src/retail/rp_live.cpp src/retail/rpo_promo_hooks.cpp
git commit -m "feat(retail): remap Time Attack Tag All Stages views at Live stats boundary"
```

---

### Task 4: Guest Hooks & Native DOA4 UI (`doa4_ta_tag_all_hooks.cpp`), CMake Wiring & Full Build Verification

**Files:**
- Create: `src/doa4_ta_tag_all_hooks.cpp`
- Modify: `CMakeLists.txt` (add `src/doa4_ta_tag_all.cpp` and `src/doa4_ta_tag_all_hooks.cpp` to `DEADORALIVE4_HOST_SOURCES`)

**Interfaces:**
- Consumes: all functions from `src/doa4_ta_tag_all.h` (Task 1), `doa4::np::Active()` (`src/net/np_session.h`), `doa4::sdk::GuestSpace()` (`src/doa4_sdk.h`), and DOA4 guest functions:
  - Menu hooks: `sub_8252DAB8`, `sub_8252E4B8`, `sub_8252E560`, `sub_8252E690`, `sub_8252F9B0`, `sub_82536E38`
  - Stage & local PB hooks: `sub_823F5D50`, `sub_823E4F68`, `sub_823DAE10`
  - World Ranking & Screen S hooks: `sub_824A88D8`, `sub_824A87E0`, `sub_824A92A8`, `sub_824A9868`, `sub_823C52F8`, `sub_823C2EA8`
  - Guest callees: `sub_823BF868` (set virtual screen size), `sub_823DF010` (draw translucent DOA4 box), `sub_823BB568` (draw UTF-16BE text with `@A`/`@B`/`@Y` Xbox glyphs), `sub_82543010` (play audio cue: move=`9`, confirm=`0x3C`, cancel=`5`), `sub_8252CA10` (step cursor ring), `sub_824A4628` (Up), `sub_824A4670` (Down), `sub_824A6388` (button check; `Y`=`0x821B7450`), `sub_824A9EE8` (reload board), `sub_824A6218` (trigger World Ranking transition).

- [ ] **Step 1: Implement `src/doa4_ta_tag_all_hooks.cpp`**

Implement all four hook groups cleanly with a `SavedContext` RAII guard saving `r3..r10`, `f1..f2`, `lr`, and `fpscr` around every nested guest call and mapped-range checks (`Mapped`) before reading guest pointers:

1. **Menu Lifecycle & Prompt Interception:**
   - `sub_8252DAB8`: `g_prompt.Close(); ta::OnMainMenuEnter();` then call original.
   - `sub_8252E4B8`: `g_prompt.Close(); ta::OnSubMenuEnter();` then call original.
   - `sub_8252E690`: call `ta::OnSubMenuCommit(Be32(base, 0x831037A8) != 0);` then call original.
   - `sub_8252E560`:
     - If `doa4::np::Active()`, call original directly.
     - If `g_prompt.open`:
       - Call `sub_8252CA10(0x83103818)` to keep Page 1's animation settled.
       - Poll all 4 pads `pad = 0..3`: when `base[0x830B8C84 + pad] == 1`, read `slot = base[0x82E76354 + pad * 8]` (`< 4`):
         - `up |= CallBool(sub_824A4628, slot)`, `down |= CallBool(sub_824A4670, slot)`
         - `edge = Be32(base, 0x830366E8 + slot * 0x2C)`: `confirm |= (edge & 0x110u) != 0`, `cancel |= (edge & 0x220u) != 0`.
       - Switch on `g_prompt.Step(up, down, confirm, cancel)`:
         - `kMoved`: `PlaySfx(ctx, base, 9)`.
         - `kCancel`: `PlaySfx(ctx, base, 5)`.
         - `kConfirmRetail` / `kConfirmAllStages`: `ta::OnPromptConfirmed(action == kConfirmAllStages); PlaySfx(ctx, base, 0x3C);` call `__imp__sub_82536E38` with `r3 = 4`.
       - Set `ctx.r3.u64 = 1;` and return (do not call `__imp__sub_8252E560`).
     - Otherwise (prompt closed): arm `thread_local bool t_intercept_ta_tag = (Be32(base, 0x831037AC) == 1u && Be32(base, 0x831037A8) == 1u);`, call `__imp__sub_8252E560(ctx, base)`, and clear `t_intercept_ta_tag = false`.
   - `sub_82536E38`:
     - If `t_intercept_ta_tag && ctx.r3.u32 == 4u`: clear `t_intercept_ta_tag = false`, call `g_prompt.Open()`, and return (suppresses transition to Character Select; `sub_8239FFE8` already played confirm SFX `0x3C`, and prompt won't be stepped until the next frame so the opening `A` press cannot confirm).
     - Else call `__imp__sub_82536E38(ctx, base)`.

2. **Native DOA4 Approach A Panel (`sub_8252F9B0`):**
   - Call `__imp__sub_8252F9B0(ctx, base)` first.
   - If `!g_prompt.open || doa4::np::Active()` return.
   - Save context (`SavedContext`), carve a 16-byte-aligned 512 B scratch frame off `ctx.r1.u32` (matching `rpo_economy_hooks.cpp:ShowNativeModal` and `doa4_select_drawer.cpp:DrawRandomText`), set virtual screen to `1280×720` via `sub_823BF868(0x500, 0x2D0)`:
     - Draw centered dark dialog box via `sub_823DF010(f1=1.0, f2=1.0, r3=640, r4=360, r5=760, r6=270, r7=0, r8=0xC8222226, r9=0xFFFFFFFF)` (or `0x80333333` matching `sub_823B2EF0` — use `0xB028282C` / `0x80333333` outer box with crisp border contrast matching DOA4 modals).
     - Draw subtle row highlight plate behind active row (`y = g_prompt.cursor == 0 ? 332 : 394`) via `sub_823DF010(f1=1.0, f2=1.0, r3=640, r4=row_y, r5=680, r6=52, r7=0, r8=0x705888C0, r9=0xFFFFFFFF)`.
     - Draw UTF-16BE strings via `sub_823BB568` (36-byte descriptor: `+0=36, +2=264, +4=str_ptr, +8=x, +12=y, +16=ARGB, +20=0x50 (h+v center), +21=layer 0, +22=0x21, +23=0x10, +24=max_w, +28/+32=scale`):
       - Title (`y = 266`): `u"TIME ATTACK (TAG) — STAGE MODE"` (`0xFFD0DCE8`, scale `0.95`)
       - Row 0 title (`y = 322`): `u"RETAIL STAGES"` (active `0xFFFFFFFF` / inactive `0x90B0B8C0`, scale `0.95`) + Row 0 subtitle (`y = 346`): `u"3 Retail Tag Stages  ·  Retail Leaderboard"` (active `0xFFD8E4F0` / inactive `0x709098A0`, scale `0.68`)
       - Row 1 title (`y = 384`): `u"ALL STAGES"` (active `0xFFFFFFFF` / inactive `0x90B0B8C0`, scale `0.95`) + Row 1 subtitle (`y = 408`): `u"All 16 Playable Stages  ·  All Stages Leaderboard"` (active `0xFFD8E4F0` / inactive `0x709098A0`, scale `0.68`)
       - Footer (`y = 462`): `u"@A  Confirm      @B  Cancel"` (`0xFFE8EEF5`, scale `0.78`)
     - Restore virtual screen via `sub_823BF868(Be32(base, 0x8357D0D0), Be32(base, 0x8357D0D4))`.

3. **16-Stage Pool Swap & Local Save PB Isolation:**
   - `sub_823F5D50`: if `!doa4::np::Active() && ta::AllStagesRunActive() && base[0x83035CC0] == 4 && base[0x8303683A] != 0`, set `thread_local bool t_in_ta_tag_stage_pick = true` around `__imp__sub_823F5D50(ctx, base)`.
   - `sub_823E4F68`: if `t_in_ta_tag_stage_pick && ctx.r3.u32 == 0x82C650DCu`: lazily allocate persistent 32-byte block via `GuestSpace()->SystemHeapAlloc(32)` filled with `ta::kAllStagesPool` (17 bytes), set `ctx.r3.u64 = pool_addr` (if allocation succeeded), then call `__imp__sub_823E4F68(ctx, base)`.
   - `sub_823DAE10`: if `!doa4::np::Active() && ta::AllStagesRunActive() && base[0x83035CC0] == 4 && base[0x8303683A] != 0`:
     - Verify `Mapped(ctx.r3.u32, 24, kReadWrite)` and `Mapped(ctx.r4.u32, 4, kReadWrite)`.
     - Write `0x000000FFu` (BE32) to `ctx.r3.u32 + 4 * i` for `i = 0..5`, write `2u` (BE32) to `ctx.r4.u32`, set `ctx.r3.u64 = 0`, and return without calling original.

4. **World Ranking `Y` Toggle & Screen S/W Labels:**
   - `sub_824A88D8`: read `cat = Be32(base, ctx.r3.u32 + 0x24)` (if mapped); call `ta::OnWorldRankingEnter(cat);` then call original.
   - `sub_824A87E0` (category ring enter — reached on any exit back to the World Ranking category list, including after a wait-screen error): call `ta::OnWorldRankingExit();` then call original. *(Do NOT hook `sub_824AAAA8`, which runs on normal tab-switch / `Y`-toggle wait completions returning to Screen W!)*
   - Helper `HandleWorldRankingY(ctx, base)`:
     - `this_ptr = ctx.r3.u32`; verify `Mapped(this_ptr + 0x7F0, 4, kReadOnly)` and `Be32(base, this_ptr + 0x7F0) == 4u`.
     - Read `mgr = Be32(base, 0x82E6EC10)`; if `!mgr || !Mapped(mgr + 0x111C, 4, kReadOnly)` return `false`.
     - Read `pad_idx = Be32(base, mgr + 0x111C)`; call `sub_824A6388(0x821B7450 /*Y*/, pad_idx)`.
     - If nonzero: call `ta::ToggleWorldRankingAllStages()`, `PlaySfx(ctx, base, 9)`, `sub_824A9EE8(this_ptr)`, `sub_824A6218(this_ptr)`, and return `true`.
   - `sub_824A92A8` & `sub_824A9868`:
     - If `!doa4::np::Active() && HandleWorldRankingY(ctx, base)` return immediately (runs BEFORE original so it works on 0-row boards too!).
     - Call original (`__imp__sub_824A92A8` / `__imp__sub_824A9868`).
     - After original: if `Mapped(this_ptr + 0x14, 4, kReadOnly) && Be32(base, this_ptr + 0x14) == 0x82E74794u`, call `ta::OnWorldRankingExit()`.
   - `sub_823C52F8`:
     - If `!doa4::np::Active() && Be32(base, 0x830AA6E8) == 2u && Be32(base, 0x830AA6F4) == 4u && ta::ShouldShowAllStagesLabel()`:
       - Read `subtab = Be32(base, 0x830AA910)`. If `subtab < 4u`, lazily allocate persistent UTF-16BE guest string for `ta::AllStagesDifficultyLabel(subtab)` via `SystemHeapAlloc`, set `ctx.r3.u64 = str_addr`, and call `__imp__sub_823C52F8(ctx, base)` (DOA4's `sub_823C52F8` passes `max_width = 0xA0` to `sub_823A7A40`, which auto-fits the label cleanly inside the native `200×34` pill).
     - Else call `__imp__sub_823C52F8(ctx, base)`.
   - `sub_823C2EA8`:
     - Call `__imp__sub_823C2EA8(ctx, base)` first.
     - If `!doa4::np::Active() && ta::InWorldRanking() && Be32(base, 0x830AA6E8) == 2u && Be32(base, 0x830AA6F4) == 4u`:
       - Draw `ta::WorldRankingToggleHint(ta::WorldRankingAllStages())` (`@Y  All Stages` / `@Y  Retail Stages`) using `sub_823BF868(0x500, 0x2D0)` + `sub_823DF010` small pill + `sub_823BB568` cleanly beside the difficulty pill (non-overlapping with header `0xB0001` and column headers), then restore virtual screen size.

- [ ] **Step 2: Register `src/doa4_ta_tag_all.cpp` and `src/doa4_ta_tag_all_hooks.cpp` in `CMakeLists.txt`**

Add both files to `DEADORALIVE4_HOST_SOURCES` in `CMakeLists.txt` right beside `src/doa4_start_rules_hooks.cpp` / `src/doa4_random_costume_slot.cpp`.

- [ ] **Step 3: Run full host test suite & Python manifest validation**

Run:
```powershell
cmd /c tests\host\run_ta_tag_all_test.bat
cmd /c tests\host\run_rp_stats_test.bat
cmd /c tests\host\run_rpo_stats_test.bat
cmd /c tests\host\run_rpo_board_hold_test.bat
cmd /c tests\host\run_rpo_live_stats_test.bat
cmd /c tests\host\run_rp_enum_test.bat
cmd /c tests\host\run_rp_board_ui_test.bat
cmd /c tests\host\run_rpo_promos_test.bat
python -m unittest tests.tools.test_release_tools
```
Expected: every host test prints `PASSED: <N> checks, 0 failures`, and `test_release_tools` prints `OK`.

- [ ] **Step 4: Build `dead_or_alive_4` via CMake to verify compilation & hook linking**

Configure/build the worktree with the existing CMake preset/build dir (using `-DREXGLUE_SKIP_CODEGEN=ON` and the existing `REXSDK_DIR` / `out/` conventions from `docs/BUILDING.md`) and verify `dead_or_alive_4.exe` links cleanly with zero errors or duplicate symbol warnings.

- [ ] **Step 5: Commit**

```powershell
git add src/doa4_ta_tag_all_hooks.cpp CMakeLists.txt
git commit -m "feat(ta-tag-all): add native DOA4 stage prompt, 16-stage pool, local PB skip, and World Ranking Y toggle"
```
