# Hide Duplicate Imported Costumes Implementation Plan

> **For agentic workers:** REQUIRED SUB-SKILL: Use superpowers:subagent-driven-development (recommended) or superpowers:executing-plans to implement this plan task-by-task. Steps use checkbox (`- [ ]`) syntax for tracking.

**Goal:** Add an Extras checkbox directly beneath **Vanilla DoA4 content only** (`doa4_hide_duplicate_costumes`) that hides 68 verified duplicate DOA2U/DOA3 imported outfits at startup (priority DOA4 > DOA2U > DOA3) while automatically filling in COS. 1 online when a remote opponent selects a hidden outfit.

**Architecture:** A pure, SDK-free module `src/doa4_duplicate_costumes.{h,cpp}` mirrors `src/doa4_vanilla.h` for startup latching (`kLobby` only) and holds the 68-entry duplicate table (`34` DOA2U + `34` DOA3). In `InstallLobbyCostumes`, right between `lib::Load()` and `lib::Order()`, `FilterOutfits()` removes matching entries from `loaded.outfits` (hiding DOA2U-owned DOA3 duplicates only when the owning DOA2U outfit is present), which automatically omits them from `chrone.afs`, select/filter/RANDOM/CPU lists, and the DOA ONLINE `rpo::catalog::Catalog` so `rpo::catalog::ResolveEntry()` substitutes COS. 1 for remote picks.

**Tech Stack:** C++23 (`clang-cl` on Windows, `clang++`/`g++` on Linux), Dear ImGui (`src/doa4_menu.cpp`), ReXGlue cvars (`src/doa4_cvars.cpp`), CMake + Ninja, standalone C++ host tests (`tools/run_host_tests.py`, `tests/host/posix_manifest.txt`).

**Spec:** [docs/superpowers/specs/2026-12-18-hide-duplicate-costumes-design.md](../../specs/2026-12-18-hide-duplicate-costumes-design.md)

## Global Constraints

- Priority order is strictly **DOA4 retail > DOA2U > DOA3**; DOAX2 swimsuits are out of scope.
- Recolors are distinct costumes; borderline decisions locked in the spec's 68-entry table (`34` DOA2U + `34` DOA3) must be implemented verbatim (keeping `doa3/ryu00`, `doa2u/hel09`, `doa3/bay01`).
- Startup-latched in `kLobby` processes only (matching `doa4_vanilla_only`); ignored in legacy `kMatch` processes and never carried over `np_handoff` (`kPortNotCarried`).
- Zero `d4ro` server or wire protocol changes.
- `tests/host/posix_manifest.txt` must stay in exact alphabetical order and match `run_duplicate_costumes_test.bat` sources and flags so `tests/tools/test_release_tools.py` passes with 0 failures.

## Review Focus

1. **DOA3-only player (no DOA2U installed):** When `loaded.outfits` has DOA3 outfits but zero DOA2U outfits, the 14 DOA2U-owned DOA3 entries (e.g., `doa3/tin00`, `doa3/hik00`, `doa3/kor02`) must NOT be hidden; only the 20 DOA4-owned DOA3 entries are hidden. Pinned in Task 1 (`TestDoa3OnlyKeepsDoa2uOwned`).
2. **Partial DOA2U install (e.g., one DOA2U outfit missing/refused):** A DOA2U-owned DOA3 entry is hidden only when the specific `(character, owner_doa2u_label)` outfit is present in `loaded.outfits`, not merely because *any* `"doa2u"` outfit exists. Pinned in Task 1 (`TestPartialDoa2uOwnership`).
3. **Unknown/third-party costume sources & wrong character IDs:** Custom format-2 packs with other `source` names (e.g., `"custom"`) or matching labels on a different character ID are never hidden. Pinned in Task 1 (`TestOtherSourcesAndCharMismatchUntouched`).
4. **Vanilla mode interaction in Extras UI & startup:** While `vanilla::Running()` is true, the checkbox is disabled (read-only), the `"Applies after a restart"` prompt for `doa4_hide_duplicate_costumes` is suppressed, and toggling Vanilla mode never mutates `doa4_hide_duplicate_costumes`. Pinned in Task 2.
5. **DOA ONLINE remote pick of a hidden duplicate:** When a peer's `rpo::catalog::Catalog` advertises a duplicate outfit that the local player filtered out before `lib::Order()`, `ResolveRemoteModel` and `ResolveRemoteCostume` return `retail_first_model[character]` (COS. 1) with `is_non_retail == true, fell_back == true`. Pinned in Task 1 (`TestOnlineCatalogFillIn`).

---

### Task 1: Pure `doa4_duplicate_costumes` module and standalone host test

**Files:**
- Create: `src/doa4_duplicate_costumes.h`
- Create: `src/doa4_duplicate_costumes.cpp`
- Create: `tests/host/duplicate_costumes_host_test.cpp`
- Create: `tests/host/run_duplicate_costumes_test.bat`
- Modify: `tests/host/posix_manifest.txt`

**Interfaces:**
- Consumes: `doa4::colour_costumes::ProcessKind` (`src/doa4_colour_make.h`), `doa4::library::CheckedOutfit` (`src/doa4_library.h`), `doa4::rpo::catalog` (`src/retail/rpo_catalog.h`, test only).
- Produces (in `namespace doa4::duplicate_costumes`):
  - `struct Rule { const char* source; int character; const char* label; const char* owner_doa2u_label; };`
  - `std::span<const Rule> Rules();`
  - `bool LatchValue(colour_costumes::ProcessKind kind, bool saved);`
  - `void Latch(bool on);`
  - `bool Running();`
  - `void ResetForTest();`
  - `std::vector<std::string> FilterOutfits(std::vector<library::CheckedOutfit>& outfits);`

- [ ] **Step 1: Write the failing host test (`tests/host/duplicate_costumes_host_test.cpp`) and runner (`tests/host/run_duplicate_costumes_test.bat`)**

Create `tests/host/duplicate_costumes_host_test.cpp` testing:
1. `TestTableIntegrity`: `Rules().size() == 68`, `34` with `source == "doa2u"` (all with empty `owner_doa2u_label`), `34` with `source == "doa3"` (`20` with empty `owner_doa2u_label` + `14` with non-empty `owner_doa2u_label`), no duplicate `(source, character, label)` keys, every `character` in `[0, 24]`, and none of the kept borderline outfits (`doa3/ryu00`, `doa2u/hel09`, `doa3/bay01`) present in `Rules()`.
2. `TestLatchSemantics`: `LatchValue(kLobby, true) == true`, `LatchValue(kLobby, false) == false`, `LatchValue(kMatch, true) == false`; `Latch(true)` sticks across subsequent `Latch(false)`; `ResetForTest()` restores `Running() == false`.
3. `TestFilterFullDoa2uAndDoa3`: Build synthetic `std::vector<library::CheckedOutfit>` containing all 68 duplicate outfits, all 14 owning DOA2U outfits, plus kept outfits (`doa3/ryu00`, `doa2u/hel09`, `doa3/bay01`, `doa2u/kas02`, `doa3/kas06`, `doa2u/zac00`, `doa3/zac00`). Assert `FilterOutfits()` removes all 68, preserves relative order of kept outfits, and returns 68 `"<source>/<label>"` strings.
4. `TestDoa3OnlyKeepsDoa2uOwned`: Build `outfits` with only the 34 DOA3 rule outfits (no DOA2U loaded). Assert `FilterOutfits()` removes exactly 20 (the DOA4-owned ones) and keeps all 14 DOA2U-owned DOA3 outfits (`tin00`, `hik00`, `hik02`, `bay02`, `lei04`, `lei06`, `aya00`, `aya01`, `aya03`, `kor02`, `kor04`, `kor09`, `kor10`, `kor11`).
5. `TestPartialDoa2uOwnership`: Load `doa2u/hel01` (but NOT `doa2u/hel03`) alongside `doa3/hik00` and `doa3/hik02`. Assert `doa3/hik00` is removed while `doa3/hik02` is kept.
6. `TestOtherSourcesAndCharMismatchUntouched`: Load `custom/kas00` (char 5) and `doa2u/kas00` on wrong char 13; assert neither is removed.
7. `TestOnlineCatalogFillIn`: Build a remote `rpo::catalog::Catalog` containing `doa2u/kas00` (char 5, custom appended, identity `id_kas00`) and a local `rpo::catalog::LocalIndex` whose catalog omits `id_kas00` (filtered out at startup) with `retail_first_model[5] == 0`. Assert both `ResolveRemoteModel` and `ResolveRemoteCostume` return `{model = 0, is_non_retail = true, fell_back = true}`.

Create `tests/host/run_duplicate_costumes_test.bat` compiling `tests/host/duplicate_costumes_host_test.cpp`, `src/doa4_duplicate_costumes.cpp`, and `src/retail/rpo_catalog.cpp` with `/D_MSVC_STL_HARDENING=1`.

- [ ] **Step 2: Run the test to verify it fails before implementation**

Run: `tests\host\run_duplicate_costumes_test.bat`
Expected: `BUILD FAILED` (missing `doa4_duplicate_costumes.h`/`.cpp`).

- [ ] **Step 3: Implement `src/doa4_duplicate_costumes.h` and `src/doa4_duplicate_costumes.cpp`**

Implement the exact latch helpers (matching `src/doa4_vanilla.h`), the `constexpr` 68-entry table from Spec §5.3, and `FilterOutfits()` (first building the set of present `(character, label)` pairs whose `source == "doa2u"`, then erasing outfits matching any `Rule` whose `owner_doa2u_label` is empty or present in that set, returning `"<source>/<label>"` for each removed outfit).

- [ ] **Step 4: Register in `tests/host/posix_manifest.txt` and run the host test**

Add alphabetically after `doa3_import_swap`:
`duplicate_costumes | tests/host/duplicate_costumes_host_test.cpp src/doa4_duplicate_costumes.cpp src/retail/rpo_catalog.cpp | -D_GLIBCXX_ASSERTIONS`

Run: `python tools/run_host_tests.py --lld --only duplicate_costumes`
Expected: `duplicate_costumes: passed <N>` and `1 passed, 0 failed`.

- [ ] **Step 5: Commit Task 1**

```bash
git add src/doa4_duplicate_costumes.h src/doa4_duplicate_costumes.cpp tests/host/duplicate_costumes_host_test.cpp tests/host/run_duplicate_costumes_test.bat tests/host/posix_manifest.txt
git commit -m "feat(costumes): add pure doa4_duplicate_costumes filter with 68-entry DOA4>DOA2U>DOA3 table"
```

---

### Task 2: Wire cvar, startup latch, `InstallLobbyCostumes`, Extras menu UI, CMake, and `np_handoff`

**Files:**
- Modify: `src/doa4_cvars.cpp`
- Modify: `src/dead_or_alive_4_app.h`
- Modify: `src/doa4_menu.cpp`
- Modify: `CMakeLists.txt`
- Modify: `tests/host/np_handoff_host_test.cpp`

**Interfaces:**
- Consumes: `doa4::duplicate_costumes::{LatchValue, Latch, Running, FilterOutfits}` from Task 1.
- Produces: Cvar `doa4_hide_duplicate_costumes` (default `false`), Extras UI checkbox directly beneath **Vanilla DoA4 content only**, startup filter hook in `InstallLobbyCostumes`.

- [ ] **Step 1: Add `doa4_hide_duplicate_costumes` to `src/doa4_cvars.cpp` and `tests/host/np_handoff_host_test.cpp`**

In `src/doa4_cvars.cpp` directly beneath `doa4_vanilla_only`:
```cpp
REXCVAR_DEFINE_BOOL(doa4_hide_duplicate_costumes, false, "DOA4",
                    "Hide duplicate imported costumes (DOA4 > DOA2U > DOA3; applies at the next start)");
```
In `tests/host/np_handoff_host_test.cpp`, add `"doa4_hide_duplicate_costumes"` to `kPortNotCarried` right beside `"doa4_vanilla_only"`, and add a check confirming it is not carried and not in `tweaks::AllTweaks()`.

- [ ] **Step 2: Wire startup latch and `InstallLobbyCostumes` filter in `src/dead_or_alive_4_app.h` and `CMakeLists.txt`**

- Add `src/doa4_duplicate_costumes.cpp` to `CMakeLists.txt` right beside `src/doa4_costume_filter.cpp`.
- Include `"doa4_duplicate_costumes.h"` in `src/dead_or_alive_4_app.h` right beside `"doa4_vanilla.h"`.
- In `SetUpExtras` (`src/dead_or_alive_4_app.h`, beside `doa4::vanilla::Latch`), call:
  `doa4::duplicate_costumes::Latch(doa4::duplicate_costumes::LatchValue(kind_, rex::cvar::Query<bool>("doa4_hide_duplicate_costumes")));`
- In `InstallLobbyCostumes` (`src/dead_or_alive_4_app.h`, right after `loaded = lib::Load(UserData(), heads)`), when `doa4::duplicate_costumes::Running()` is true, call `const std::vector<std::string> hidden = doa4::duplicate_costumes::FilterOutfits(loaded.outfits);` and log `[doa4][DUPES] hidden {} duplicate imported outfits` (with count).

- [ ] **Step 3: Add the Extras tab checkbox directly beneath **Vanilla DoA4 content only** in `src/doa4_menu.cpp`**

- Include `"doa4_duplicate_costumes.h"`.
- Define constants:
  - `kHideDuplicateCostumesLabel = "Hide duplicate imported costumes"`
  - `kHideDuplicateCostumesNote = "(Hides imported DOA2U/DOA3 duplicates already in DOA4, keeping DOA4 > DOA2U > DOA3)"`
- Add `w.push_back(toggle(kHideDuplicateCostumesLabel));` to `MenuDialog::WidestRow` right after `"Vanilla DoA4 content only"`.
- In `MenuDialog::DrawExtrasTab()`, directly after the `Vanilla DoA4 content only` block (before `ImGui::CollapsingHeader("Unlocks", ...)`):
  - Read `const bool hide_dups_running = duplicate_costumes::Running();` and `bool saved = rex::cvar::Query<bool>("doa4_hide_duplicate_costumes");`.
  - Disable with `ImGui::BeginDisabled(extras_locked || vanilla_running)`.
  - On checkbox toggle, call `SetPresentationSetting("doa4_hide_duplicate_costumes", saved ? "true" : "false", false)` and log.
  - Render `kHideDuplicateCostumesNote` wrapped on `ImGui::SameLine()` in disabled text color (same style as `kVanillaNote`).
  - When `!vanilla_running && rex::cvar::Query<bool>("doa4_hide_duplicate_costumes") != hide_dups_running`, show `"Applies after a restart"`, `"Restart now##hide_dups"` button calling `Restart(online_view::Control::kExtras)` (disabled when `extras_locked`), and `UnsavedUnlocksWarning(*host_.extras)`.

- [ ] **Step 4: Run `np_handoff` and `duplicate_costumes` host tests**

Run: `python tools/run_host_tests.py --lld -j 2 --only duplicate_costumes np_handoff`
Expected: `2 passed, 0 failed`.

- [ ] **Step 5: Commit Task 2**

```bash
git add CMakeLists.txt src/doa4_cvars.cpp src/dead_or_alive_4_app.h src/doa4_menu.cpp tests/host/np_handoff_host_test.cpp
git commit -m "feat(extras): add Hide duplicate imported costumes toggle under Vanilla content"
```

---

### Task 3: Full Build & Cross-Platform Verification

**Files:** (verification only)

- [ ] **Step 1: Verify `tests/tools/test_release_tools.py` passes (validating `posix_manifest.txt` + `run_duplicate_costumes_test.bat`)**

Run: `python -B tests/tools/test_release_tools.py`
Expected: `0 failures`.

- [ ] **Step 2: Run related Windows C++ host tests**

Run: `python tools/run_host_tests.py --lld -j 4 --only duplicate_costumes np_handoff rpo_catalog library library_layout costume_filter`
Expected: `6 passed, 0 failed`.

- [ ] **Step 3: Compile and run `duplicate_costumes` on Linux (WSL2)**

Run: `wsl -- bash -lc 'cd /mnt/c/Users/fsop1/doa4/wt-0438-fixes && clang++ -std=c++23 -O2 -D_GLIBCXX_ASSERTIONS tests/host/duplicate_costumes_host_test.cpp src/doa4_duplicate_costumes.cpp src/retail/rpo_catalog.cpp -o /tmp/dup_test && /tmp/dup_test && rm -f /tmp/dup_test'`
Expected: `PASSED: <N> checks, 0 failures`.

- [ ] **Step 4: Rebuild `dead_or_alive_4.exe` (Windows) cleanly**

Run: CMake build of `dead_or_alive_4` target in `wt-0438-fixes` (or verify clean compile & link).
Expected: `exit 0`, zero warnings/errors in touched files.
