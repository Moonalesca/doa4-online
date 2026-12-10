# Per-Character Random Costume Slot & Fight Again Rematch Re-Roll Implementation Plan

> **For agentic workers:** REQUIRED SUB-SKILL: Use superpowers:subagent-driven-development (recommended) or superpowers:executing-plans to implement this plan task-by-task. Steps use checkbox (`- [ ]`) syntax for tracking.

**Goal:** Add a `RANDOM` costume selector row at the end of every character's costume list (offline + DOA ONLINE main select & in-room quick picker) that rolls costumes + hairstyles (DOA2U & retail), preserves original Leon DOA2U glasses (`leo03`→`g1`, `leo04`→`g2`, `leo06`→`g3`) without randomly adding accessories, respects A/X/Y/Start DOA2U underwear, and re-rolls automatically on offline Versus **Fight Again** rematches.

**Architecture:** Use Approach A — append `+1` to each character's selectable count (`kCountCopy[p][c]` and quick-picker `kCountOffset`, capping real costumes at `254` so `RANDOM` sits at `actual_count <= 254`), commit sentinel `0xFE` in `0x831030BC` with confirm button `0..3` in `0x8310321C`, and resolve `0xFE` transiently inside `sub_82523120` (restoring `0xFE` afterward so offline Fight Again re-rolls indefinitely). Pack DOA2U `default_row` (4 bits) inside the client-opaque `rpo::catalog` entry (`kCatalogVersion = 2`) with zero `d4ro` Go server or `kProto = 2` wire changes, and bump dev `kBuildId` `"m1-dev3"` → `"m1-dev4"` so dev builds never mix while `0.4.0` ships Project 1 + Project 2 together.

**Tech Stack:** C++23 (ReXGlue hooks + pure host-testable modules), Go (existing `d4ro` server verified untouched), Python unittest & `tools/rp_pair.py`, SDK `C:/Users/fsop1/doa4/sdk-r040`.

**Spec:** `docs/superpowers/specs/2026-12-05-random-costume-slot-design.md`

## Global Constraints

- Work strictly inside `C:\Users\fsop1\doa4\wt-random-costume` on branch `random-costume-slot` (forked from `release-0.4.0` @ `89d9cfc`). Never modify `wt-r040` or `C:\Users\fsop1\doa4\userdata`.
- Zero changes to `d4ro` Go server or `rpo_wire` (`kProto = 2`, `CATALOG_SET = 21`, `MEMBER_CATALOG = 53` unchanged).
- `CMakeLists.txt` `DOA4_NETPLAY_VERSION` stays `"0.4.0"`; dev `kBuildId` bumps `"m1-dev3"` → `"m1-dev4"` in Task 5.
- Real costume count capped at `kMaxRealCostumes = 254` (`0..253`), leaving `0xFE` (`254`) as the committed sentinel and `0xFF` (`255`) untouched as DOA4's empty/OOB marker.
- Legacy `0.3.8` direct-netplay match processes (`session == true`) remain completely untouched.
- Pure modules (`doa4_random_costume_slot.{h,cpp}`, `rpo_catalog.{h,cpp}`, `doa4_quick_picker.{h,cpp}`, `doa4_select_window.{h,cpp}`) must remain standard-library-only (no `rex/` headers) and stay registered in `tests/host/posix_manifest.txt`.
- `doa4_select_drawer.cpp`'s `CopyOf_sub_82528190` must keep its exact 3 marker lines (`test_code_copies.py` + `test_doa2u_copies.py` green).
- Toolchains: `REXSDK_DIR=C:\Users\fsop1\doa4\sdk-r040`, `DOA4_SDK=C:/Users/fsop1/doa4/sdk-r040`, `DOA4_PGO=off`; Go at `C:\Users\fsop1\tools\go\bin\go.exe` (`GOTOOLCHAIN=local`, `GOPROXY=off`, `GOTELEMETRY=off`).

## Review Focus

1. **Character with 254–255 real costumes overflowing `uint8_t` count to `0`:** Pinned in Task 1 unit tests (`ListCountWithRandom(254) == 255`, `ListCountWithRandom(255) == 255`, `ActualCountFromList(255) == 254`, never wraps to `0`).
2. **Backing out with B after hovering or confirming `RANDOM`, or picking a 2nd Tag partner:** Pinned in Task 3 (`sub_82525848` restores cursor to `actual_count`, clears/overwrites `0x831030BC` on re-pick, and Tag slots `idx = 0, 1` independently track `0xFE` + `saved_button`).
3. **Offline save with only 1 costume unlocked (`actual_count == 1`) or locked character (`actual_count == 0`):** Pinned in Task 1 & Task 3 (`ListCountWithRandom(0) == 0`, `ListCountWithRandom(1) == 2`, rolling `actual_count == 1` returns costume `0` safely without leaking locked costumes or dividing by zero).
4. **DOA2U outfit with `R > 1` on `RANDOM` row accidentally opening the DOA2U second list or reading OOB `var[c][actual_count]`:** Pinned in Task 3 (`DimsForPlayer` returns `nullopt` when `IsRandomCursor`, `sub_82525848` substitutes `0` before `__imp__sub_82525848`, and `sub_82526B78` at `kPreviewLookup` returns COS. 1).
5. **Non-DOA2U Host rolling `RANDOM` on Leon for a DOA2U Joiner in DOA ONLINE shared select:** Pinned in Task 2 & Task 3 & Task 5 (Joiner's `rpo::catalog::Entry::default_row` tells Host `leo03`→`g1` / `leo04`→`g2` / `leo06`→`g3`, so Packet 23 carries the glasses model for Joiner and DOA2U Spectators while Host renders COS. 1).

---

### Task 1: Pure Random Costume Slot & Variant Policy Module + Retail Hairstyle Recon

**Files:**
- Create: `src/doa4_random_costume_slot.h`
- Create: `src/doa4_random_costume_slot.cpp`
- Create: `tests/host/random_costume_slot_host_test.cpp`
- Create: `tests/host/run_random_costume_slot_test.bat`
- Modify: `CMakeLists.txt` (add `src/doa4_random_costume_slot.cpp` to `DEADORALIVE4_SOURCES`)
- Modify: `tests/host/posix_manifest.txt` (register `random_costume_slot_host_test.cpp`)

**Interfaces:**
- Consumes: `doa4::random_costume::UniformBelow` (`src/doa4_random_costume.h`), `doa4::library::Outfit` / `kLeon` (`src/doa4_library.h`).
- Produces (namespace `doa4::random_costume_slot`):
  - `inline constexpr uint32_t kMaxRealCostumes = 254;`
  - `inline constexpr uint8_t kRandomCostumeSentinel = 0xFE;`
  - `uint32_t ListCountWithRandom(uint32_t actual_count);`
  - `uint32_t ActualCountFromList(uint32_t list_count);`
  - `bool IsRandomCursor(uint32_t costume, uint32_t list_count);`
  - `uint8_t UnderwearButtonFromConfirm(uint32_t lr, int r5);` (`A=0, X=1, Y/Lei-Y-held=2, Start=3`, fallback `0`)
  - `enum class PartsKind : uint8_t { kNone = 0, kHairstyle = 1, kAccessory = 2 };`
  - `struct PartsPolicy { PartsKind kind = PartsKind::kNone; uint8_t rows = 1; uint8_t underwear = 1; uint8_t default_row = 0; };`
  - `PartsPolicy PolicyFromOutfit(const library::Outfit& outfit);`
  - `PartsPolicy PolicyFromRemoteCatalogEntry(uint8_t character, uint8_t underwear, uint8_t rows, uint8_t default_row);`
  - `void SetLocalPolicies(int character, std::vector<std::pair<int, PartsPolicy>> by_first_model);`
  - `void ClearLocalPolicies();`
  - `std::optional<PartsPolicy> LocalPolicyOf(int character, int first_model);`
  - `struct RetailHairstyles { std::array<uint8_t, 12> variants{}; uint8_t count = 0; };`
  - `RetailHairstyles RetailHairstyleVariants(uint8_t character, uint8_t costume, uint8_t var_count);`
  - `struct RollInput { uint8_t character = 0; uint32_t actual_count = 0; uint8_t retail_max = 0; uint8_t underwear_button = 0; std::optional<uint8_t> avoid_costume; };`
  - `struct CostumeMeta { std::optional<PartsPolicy> doa2u; uint8_t retail_var_count = 1; };`
  - `struct RollResult { uint8_t costume = 0; uint8_t variant = 0; };`
  - `RollResult RollRandomCostumeAndVariant(const RollInput& in, const std::function<CostumeMeta(uint8_t)>& lookup_meta, const std::function<uint32_t()>& draw31);`

- [ ] **Step 1: Recon retail DOA4 `var[c]` table, `kCountCopy` readers, and Fight Again entry points**

Inspect the real XEX costume tables (using `tests/host/doa4_test_image.h` / `xex/DOA4/default.xex`) for all 25 characters to print every `(character, costume, var_count)` where `var[c][cos] > 1`, plus the corresponding model records (`list[c]` + record head-part fields) so `RetailHairstyleVariants` separates genuine hairstyle variants (e.g., Kasumi, Lei Fang's Y+held hairstyles, Kokoro, Hitomi, etc.) from retail glasses/hat/mask/accessory variants (`var == 1` or non-hairstyle → `{0}`). Also list every read of `kCountCopy` (`0x83102B00`) in `recomp.19.cpp` and verify `sub_824043D0` (`.9.cpp:67189`) / `sub_8253E440(1)` (`.20.cpp:18164`) for Task 3.

- [ ] **Step 2: Write failing host tests in `tests/host/random_costume_slot_host_test.cpp` and `run_random_costume_slot_test.bat`**

Test cases:
1. `ListCountWithRandom` / `ActualCountFromList` / `IsRandomCursor`: `0→0`, `1→2`, `10→11`, `254→255`, `255→255` (no `u8` wrap!), `ActualCountFromList(0)==0`, `(1)==1`, `(2)==1`, `(255)==254`, `IsRandomCursor(N, N+1)==true`, `IsRandomCursor(N-1, N+1)==false`, `IsRandomCursor(0, 1)==false`.
2. `UnderwearButtonFromConfirm`: `A (r5=0)→0`, `X (r5=1)→1`, `Y (r5=2)→2`, `Start (r5=3)→3`, Lei Fang Y+held (`r5=4..9` at confirm sites)→`2`, out-of-range→`0`.
3. `PolicyFromOutfit`:
   - Kasumi (`5`) `h0,h1,h2,h3` (`U=4, R=4`) → `{kHairstyle, 4, 4, 0}`.
   - Lei Fang (`12`) `h0,h1,h2,h3` (`U=1, R=4`) → `{kHairstyle, 4, 1, 0}`.
   - Leon (`8`) `leo03` (`none,g1,g2,g3` with `g1` tpr `leo03-ed.tpr`) → `{kAccessory, 4, 1, 1}`.
   - Leon (`8`) `leo04` (`g2` tpr `leo04-ed.tpr`) → `{kAccessory, 4, 1, 2}`.
   - Leon (`8`) `leo06` (`g3` tpr `leo06-ed.tpr`) → `{kAccessory, 4, 1, 3}`.
   - Leon (`8`) `leo00`, `leo01`, `leo02`, `leo05` → `{kAccessory, 4, 1, 0}`.
   - `PolicyFromRemoteCatalogEntry`: Leon with `default_row = 2` → `{kAccessory, 4, 1, 2}`; Kasumi with `R=4` → `{kHairstyle, 4, 4, 0}`; clamps `default_row >= rows` to `0`.
4. `RetailHairstyleVariants`: verified hairstyle costumes return >1 valid indices `< var_count`; verified retail glasses/hat/accessory costumes return `{0}` (count `<= 1`); `var_count <= 1` returns `{0}`.
5. `RollRandomCostumeAndVariant`:
   - Uniform over `0..actual_count-1` across 2,000 draws; never returns `actual_count` or `0xFE`.
   - Kasumi/Lei Fang DOA2U outfits roll all `0..R-1` hairstyles and honor `underwear_button` (`0..U-1`, falling back to `0` when `button >= U`).
   - Leon DOA2U: across 1,000 draws, `leo03` ALWAYS yields row `1`, `leo04` row `2`, `leo06` row `3`, and `leo00`/`leo01`/`leo02`/`leo05` ALWAYS yield row `0` (consuming 0 extra RNG draws).
   - Retail DOA4 hairstyle costume rolls uniformly across its hairstyle variants; retail accessory costume always returns variant `0`.
   - Mirror-match `avoid_costume`: when rolled `== *avoid_costume` and `actual_count > 1`, bumps `(costume + 1) % actual_count` with zero extra RNG draws; when `actual_count == 1`, returns `0`.
   - Single-costume (`actual_count == 1`) and degenerate (`actual_count == 0`) inputs never divide by zero.

- [ ] **Step 3: Run test to verify failure**

Run: `tests\host\run_random_costume_slot_test.bat`
Expected: FAIL (headers/symbols do not exist yet).

- [ ] **Step 4: Implement `src/doa4_random_costume_slot.h` and `src/doa4_random_costume_slot.cpp`, register in `CMakeLists.txt` and `tests/host/posix_manifest.txt`**

Implement all pure interfaces above using the verified XEX retail hairstyle table from Step 1. Keep headers standard-library-only.

- [ ] **Step 5: Run tests to verify pass**

Run: `tests\host\run_random_costume_slot_test.bat` and `tests\host\run_random_costume_test.bat`
Expected: PASS (0 failures).

- [ ] **Step 6: Commit**

```powershell
git add src/doa4_random_costume_slot.* tests/host/random_costume_slot_host_test.cpp tests/host/run_random_costume_slot_test.bat tests/host/posix_manifest.txt CMakeLists.txt
git commit -m "feat(costumes): add pure random costume slot and hairstyle/Leon-glasses policy"
```

---

### Task 2: Client Catalog `default_row` Support & Startup Policy Registry

**Files:**
- Modify: `src/retail/rpo_catalog.h`, `src/retail/rpo_catalog.cpp`
- Modify: `src/dead_or_alive_4_app.h` (`InstallLobbyCostumes`, `PublishRpoLocalCatalog`, `InstallSelectWindow`)
- Modify: `tests/host/rpo_catalog_host_test.cpp`, `tests/host/rpo_costume_gate_host_test.cpp`
- Modify: `tests/host/run_rpo_catalog_test.bat` (if any new `.cpp` needed — check `rpo_catalog.cpp` dependencies)

**Interfaces:**
- Consumes: Task 1's `doa4::random_costume_slot::PolicyFromOutfit`, `SetLocalPolicies`, `ClearLocalPolicies`.
- Produces:
  - `rpo::catalog::kCatalogVersion = 2` (client-only opaque payload; `d4ro` Go server & `rpo_wire` untouched).
  - `rpo::catalog::Entry::default_row` (`uint8_t = 0`), packed into upper 4 bits of the existing `kind` byte (`uint8_t(kind) | uint8_t(default_row << 4)`), with `Decode` rejecting bits `2..3 != 0`, `kind > 2`, or `default_row >= rows`.
  - `BuildLocalCatalog` populates `entry.default_row` from `Outfit` / `PolicyFromOutfit` (optional default-row input vector or field on `AppliedOutfitInput` so `rpo_catalog.h` keeps zero extra header dependencies).
  - `dead_or_alive_4_app.h`: populates `random_costume_slot::SetLocalPolicies` alongside `doa2u_select::SetOutfits`, passes `default_row` to `BuildLocalCatalog`, and ensures `InstallSelectWindow` runs for lobby processes even when `any_applied == false` (so vanilla offline players get the `"RANDOM"` row label).

- [ ] **Step 1: Write failing tests in `tests/host/rpo_catalog_host_test.cpp`**

Add tests covering:
1. `Encode`/`Decode` round-trip preserves `Entry::default_row` (`0`, `1`, `2`, `3`, up to `rows - 1 <= 15`) with identical byte length (no extra bytes per entry).
2. `Decode` rejects `version == 1` (stale v1 payload), rejects reserved bits `2..3` non-zero in the packed `kind` byte, and rejects `default_row >= rows` (`rows = 4, default_row = 4`).
3. `BuildLocalCatalog` propagates `default_row` for Leon `leo03`/`leo04`/`leo06` and `0` for all other outfits/costumes.

- [ ] **Step 2: Run test to verify failure**

Run: `tests\host\run_rpo_catalog_test.bat`
Expected: FAIL (`default_row` missing / `kCatalogVersion == 1`).

- [ ] **Step 3: Implement `default_row` in `rpo_catalog.{h,cpp}` and wire `dead_or_alive_4_app.h`**

Update `rpo_catalog.{h,cpp}` (and update any test fixtures in `rpo_catalog_host_test.cpp`, `rpo_costume_gate_host_test.cpp`, `rpo_live_rooms_host_test.cpp` that hardcode raw catalog version byte `1`!). In `dead_or_alive_4_app.h`:
- Populate `random_costume_slot::SetLocalPolicies` right beside `doa2u_select::SetOutfits` (and clear on reset/startup).
- Pass each outfit's `default_row` into `BuildLocalCatalog`.
- Install the select window/label drawer unconditionally for lobby processes (`KindOf(...) == kLobby || rpo_online`), even with zero custom costumes installed, so offline vanilla players render `"RANDOM"` cleanly.

- [ ] **Step 4: Run tests to verify pass**

Run: `REXSDK_DIR=C:\Users\fsop1\doa4\sdk-r040` → `py -3 tools/run_host_tests.py --only rpo_catalog rpo_costume_gate rpo_live_rooms rpo_live_start random_costume_slot -j 4` and `py -3 -m unittest tests/tools/test_doa2u_copies.py tests/tools/test_code_copies.py -q`
Expected: PASS (0 failures).

- [ ] **Step 5: Commit**

```powershell
git add src/retail/rpo_catalog.* src/dead_or_alive_4_app.h tests/host/
git commit -m "feat(rpo): pack DOA2U default_row in client catalog v2 and register local policies"
```

---

### Task 3: Main Select `+1` Row, Hover/Confirm `0xFE` Sentinel, `sub_82523120` Resolution & Fight Again Re-Roll

**Files:**
- Modify: `src/doa4_suits_hooks.cpp` (`WriteCountRow`, `WriteRoomRow` / `sub_82525E80` / `sub_82523C18`, `sub_825211D0`, `CheckRowsAtDrawer`, `sub_82526B78`, `sub_82525848` helper, `sub_82523120`)
- Modify: `src/doa4_doa2u_hooks.cpp` (`sub_82525200` and `sub_82525848` hooks)
- Modify: `src/retail/rpo_costume_gate.h`, `src/retail/rpo_costume_gate.cpp` (if `WriteRoomRow` or helper needs `+1` / `ActualCountFromList` support)
- Modify: `tests/host/doa2u_select_host_test.cpp`, `tests/host/random_costume_host_test.cpp`, `tests/host/rpo_costume_gate_host_test.cpp`

**Interfaces:**
- Consumes: Task 1's `doa4::random_costume_slot::*`, Task 2's `rpo::catalog::Entry::default_row` and `LocalPolicyOf`.
- Produces:
  - Main select `kCountCopy[slot][c]` holds `ListCountWithRandom(actual_count)` for every character with `actual_count > 0` in all non-session (`!session`) lobby processes (offline + DOA ONLINE rooms).
  - Pure host-testable helper `ResolveCommittedRandomSlots(...)` (in `doa4_random_costume_slot.{h,cpp}`) that takes committed `(char, costume, variant)` slots, resolves every `0xFE` slot with mirror-match avoidance + policy lookup, and returns the resolved `(costume, variant)` array + restoration list so `sub_82523120` is a thin shell.
  - `sub_82526B78` at `kPreviewLookup` previews COS. 1 on `IsRandomCursor`.
  - `sub_82525200` treats `IsRandomCursor` as `dims = nullptr` (never opens DOA2U second list).
  - `sub_82525848` commits `0xFE` + `underwear_button` (standard/shared select, avoiding OOB `var[c]` read and keeping cursor on `RANDOM`) or rolls immediately (Mode 3 online).
  - `sub_82523120` resolves all `0xFE` slots transiently for BOTH offline (initial + Fight Again rematches) and DOA ONLINE Host shared select, restoring `0xFE` + `saved_button` immediately after `__imp__sub_82523120` returns.

- [ ] **Step 1: Write failing host tests for `ResolveCommittedRandomSlots` and `+1` count / `ActualCountFromList` invariants**

Add tests in `tests/host/random_costume_slot_host_test.cpp` (and `rpo_costume_gate_host_test.cpp`) covering:
1. Two consecutive calls to `ResolveCommittedRandomSlots` (simulating initial match + Fight Again rematch) on an intact `0xFE` slot produce freshly rolled costumes while keeping `0xFE` + `saved_button` restorable.
2. Tag Versus (4 slots across 2 teams): mixed fixed + `0xFE` slots resolve independently; mirror-match opponent avoids duplicate costume when `actual_count > 1`.
3. Non-DOA2U Host resolving a DOA2U Joiner's `0xFE` Leon slot using Joiner's `Catalog::Entry::default_row` (`leo03`→`g1`, `leo04`→`g2`, `leo06`→`g3`, `leo00`→`none`).
4. `WriteRoomRow` / `ActualCountFromList` preserves Random Character's exact `0..actual_count-1` pool (never rolling `actual_count`).

- [ ] **Step 2: Run tests to verify failure**

Run: `tests\host\run_random_costume_slot_test.bat` and `tests\host\run_rpo_costume_gate_test.bat`
Expected: FAIL.

- [ ] **Step 3: Implement `ResolveCommittedRandomSlots` and wire hooks in `doa4_suits_hooks.cpp`, `doa4_doa2u_hooks.cpp`, and `rpo_costume_gate.{h,cpp}`**

Pay special attention to:
- Checking `!IsLegacyNetplaySession()` (only skip `+1` when `session == true` for `0.3.8` direct-netplay match processes!).
- Auditing every `kCountCopy` reader found in Task 1 Step 1 so none treats index `actual_count` as a real costume.
- Verifying `sub_82525848` Mode 3 online branch (`recomp.19.cpp:36750` / `sub_82437F48`) vs standard/shared select branch (`0x831030BC` / `0x8310321C`).
- Using `HostDraw31` in `sub_82523120` (both offline and online Host — since offline Fight Again needs advancing non-repeating RNG, and online `sub_82523120` is Host-only!). Double-check whether any offline replay/determinism test (`np_session` / `DOA4_NP=record|replay`) calls `sub_82523120` with `0xFE`; when `doa4::np::Active()` is true, draw from guest `sub_82334D50(kMainMt)` instead of `HostDraw31` so record/replay stays 100% deterministic!

- [ ] **Step 4: Run host tests and TU syntax check**

Run:
- `REXSDK_DIR=C:\Users\fsop1\doa4\sdk-r040` → `py -3 tools/run_host_tests.py --only random_costume_slot random_costume rpo_costume_gate doa2u_select rpo_catalog -j 4`
- `py -3 -m unittest tests/tools/test_doa2u_copies.py tests/tools/test_code_copies.py -q`
- `clang-cl /Zs /W3` on `src/doa4_suits_hooks.cpp` and `src/doa4_doa2u_hooks.cpp` against `sdk-r040`.
Expected: PASS, zero new warnings.

- [ ] **Step 5: Commit**

```powershell
git add src/doa4_random_costume_slot.* src/doa4_suits_hooks.cpp src/doa4_doa2u_hooks.cpp src/retail/rpo_costume_gate.* tests/host/
git commit -m "feat(costumes): wire main select random costume slot, 0xFE sentinel, and Fight Again re-roll"
```

---

### Task 4: In-Room Quick Picker `< RANDOM >` & Main Select `"RANDOM"` Row Rendering

**Files:**
- Modify: `src/doa4_quick_picker.h`, `src/doa4_quick_picker.cpp`
- Modify: `src/doa4_select_window.h`, `src/doa4_select_window.cpp`
- Modify: `src/doa4_select_drawer.cpp` (only `Begin` / `DrawRow` — keep `CopyOf_sub_82528190`'s 3 marker lines untouched!)
- Modify: `src/doa4_suits_hooks.cpp` (`sub_82539538`, `sub_825399A8`, `sub_82539DF0`, `sub_8253A160`)
- Modify: `tests/host/quick_picker_host_test.cpp`, `tests/host/select_window_host_test.cpp`

**Interfaces:**
- Consumes: Task 1's `ListCountWithRandom`, `ActualCountFromList`, `IsRandomCursor`, `RollRandomCostumeAndVariant`.
- Produces:
  - Quick picker (`doa4::quick_picker`):
    - `uint32_t PickerCountWithRandom(uint32_t actual_count);` (delegates to `ListCountWithRandom`)
    - `QuickPicker::State` records `uint8_t confirm_button = 0;` captured in `sub_825399A8` before `sub_82539DF0` runs.
    - `sub_82539538` / `FinalizeEnterCostumeStep`: writes `ListCountWithRandom(actual_count)` into `picker + kCountOffset`, while `InitialCostume` keeps initial cursor strictly within `0 .. actual_count - 1`.
    - `sub_82539DF0`: when `IsRandomCursor(costume, list_count)` and `!is_random`, rolls `{rolled_costume, rolled_variant}` via `RollRandomCostumeAndVariant` (avoiding opponent duplicate via `IsQuickPickerDuplicateCostume` when `actual_count > 1`) and stores them in `picker + kCostumeOffset` / `kVariantOffset`.
    - `sub_8253A160`: draws `< RANDOM >` via `DrawQuickPickerText(ctx, base, picker, "RANDOM")` when `!open && IsRandomCursor(costume, count)`.
  - Main select drawer (`doa4::select_window` + `doa4_select_drawer.cpp`):
    - `bool IsRandomRow(bool list_open, uint32_t row, uint32_t count);` (`!list_open && count >= 2 && row == count - 1`)
    - `DrawRow`: when `IsRandomRow(window.list, costume, window.count)`, draws the blank button plate (`record 204` via `PlaceRow(..., nullptr)`) + centered `"RANDOM"` text via `sub_823BB568` scaled to the row's anchor `(x, y)`, scale (`1.0`/`0.8`), and highlight alpha (`255`/`127`) (or composed sheet-6 sprite record if Task 5's live visual check finds any z-order/alpha issue).

- [ ] **Step 1: Write failing host tests in `tests/host/quick_picker_host_test.cpp` and `tests/host/select_window_host_test.cpp`**

Test cases:
1. Quick picker: `ListCountWithRandom` gives `actual + 1`, `InitialCostume` never returns `actual` (`RANDOM`), `HandleCostumeInput` on `RANDOM` cursor never opens DOA2U second list and passes confirm through while recording confirm button (`A=0, X=1, Y=2, Start=3`).
2. Select window: `IsRandomRow(false, count - 1, count) == true` for `count >= 2`; `IsRandomRow(true, ...)` (DOA2U second list open) `== false` (so the last row of a DOA2U hairstyle list still renders as `COS. R`, NEVER `"RANDOM"`!); scrolling to `cursor = count - 1` puts `"RANDOM"` at the bottom of the 15-row window.

- [ ] **Step 2: Run tests to verify failure**

Run: `tests\host\run_quick_picker_test.bat` and `tests\host\run_select_window_test.bat`
Expected: FAIL.

- [ ] **Step 3: Implement quick picker & main select drawer changes**

Implement the interfaces above across `doa4_quick_picker.{h,cpp}`, `doa4_select_window.{h,cpp}`, `doa4_select_drawer.cpp`, and `doa4_suits_hooks.cpp`. Verify `CopyOf_sub_82528190` stays untouched outside its 3 marker lines.

- [ ] **Step 4: Run host tests, Python copy checks, and TU syntax check**

Run:
- `REXSDK_DIR=C:\Users\fsop1\doa4\sdk-r040` → `py -3 tools/run_host_tests.py --only quick_picker select_window random_costume_slot rpo_costume_gate -j 4`
- `py -3 -m unittest tests/tools/test_code_copies.py tests/tools/test_doa2u_copies.py -q`
- `clang-cl /Zs /W3` on `src/doa4_select_drawer.cpp`, `src/doa4_suits_hooks.cpp`, `src/doa4_quick_picker.cpp` against `sdk-r040`.
Expected: PASS, zero new warnings.

- [ ] **Step 5: Commit**

```powershell
git add src/doa4_quick_picker.* src/doa4_select_window.* src/doa4_select_drawer.cpp src/doa4_suits_hooks.cpp tests/host/
git commit -m "feat(costumes): add quick picker < RANDOM > and main select RANDOM row drawing"
```

---

### Task 5: Dev Build ID Bump (`m1-dev4`), Full Test Gate, Build & Live Offline/Online Verification

**Files:**
- Modify: `src/retail/rpo_config.h`, `src/retail/rpo_delay.h` (`"m1-dev3"` → `"m1-dev4"`, keep `DOA4_NETPLAY_VERSION` at `"0.4.0"`)
- Modify: `tools/rp_pair.py`, `tools/rpo_probe.py`, `tools/np_scripts/rp/README.txt`, `CHANGELOG.md` (add Random Costume slot + Fight Again bullet under `## 0.4.0`)
- Modify: any host/Python tests pinning `"m1-dev3"` (`tests/host/rp_switch_host_test.cpp`, `tests/host/rpo_client_host_test.cpp`, `tests/host/rpo_interop.cpp`, `tests/host/run_rpo_interop.bat`, `tests/tools/test_np_tools.py`, etc.)

**Interfaces:**
- Consumes: Tasks 1–4.
- Produces: Built `dead_or_alive_4.exe` verified across all 144 C++ host runners, all 12 Go packages, all 440 Python tests, and live offline + DOA ONLINE scenarios (with visual screenshot verification of `"RANDOM"` & `< RANDOM >`).

- [ ] **Step 1: Bump dev `kBuildId` `"m1-dev3"` → `"m1-dev4"` and update `CHANGELOG.md`**

Search the repo for `m1-dev3` and update all dev-build references to `m1-dev4` (leaving `CMakeLists.txt` `DOA4_NETPLAY_VERSION = "0.4.0"` and `kProto = 2` untouched). Add a concise bullet for Project 2 under `## 0.4.0` in `CHANGELOG.md`.

- [ ] **Step 2: Run full automated test suites**

Run:
- `REXSDK_DIR=C:\Users\fsop1\doa4\sdk-r040` → `py -3 tools/run_host_tests.py -j 4` (Expected: 144/144 PASS)
- `C:\Users\fsop1\tools\go\bin\go.exe -C server test -count=1 ./...` and `go -C server vet ./...` (Expected: 12/12 PASS)
- `py -3 -m unittest discover -s tests/tools -p "test_*.py" -q` (Expected: 440/440 OK)

- [ ] **Step 3: Build `dead_or_alive_4.exe` against `sdk-r040`**

Run: `DOA4_SDK=C:/Users/fsop1/doa4/sdk-r040`, `DOA4_PGO=off` → `tools\np_build.bat configure` then `tools\np_build.bat build random_costume_slot`.
Expected: Clean compile & link, zero errors.

- [ ] **Step 4: Live verification (only when no other session's `dead_or_alive_4.exe` is running; scratch outputs under `C:\Users\fsop1\doa4\np_runs\random_costume_slot\`)**

1. **Offline Versus Single & Tag (scripted record run + screenshots):**
   - Inspect main select screenshots showing `"RANDOM"` at the end of both a short costume list and a >15-costume scrolling list (fix z-order/alignment or switch to composed sheet-6 sprite if visibly off!).
   - Verify hovering `"RANDOM"` previews COS. 1 cleanly and confirming does not spoil the outfit on screen.
   - Verify Kasumi / Lei Fang roll costumes + hairstyles, Leon equips glasses ONLY on `leo03`/`leo04`/`leo06` and `none` on the rest, and choosing **Fight Again** rolls a NEW costume across consecutive rematches (both Single and Tag)!
2. **DOA ONLINE `rp_pair.py` + `rp_fight_hash.txt`:**
   - **Mixed Winner Stays (non-DOA2U Host + DOA2U Joiner):** Joiner picks `RANDOM` on Kasumi and Leon (`leo03`/`leo04`/`leo06` glasses check via `default_row` in catalog v2) → 100% matching fight hashes on every round frame + clean COS. 1 fill-in on Host.
   - **Mixed Tag:** Holder + Non-holder picking `RANDOM` → 100% matching fight hashes.
   - **In-room quick picker (`sub_8253A8D8`):** Screenshot verifies `< RANDOM >` centered between arrows, confirm rolls custom costume + hairstyle cleanly, and fight hashes match.

- [ ] **Step 5: Commit**

```powershell
git add src/ tools/ tests/ CHANGELOG.md
git commit -m "feat(costumes): bump dev build id m1-dev4 and pass random costume slot verification gate"
```
