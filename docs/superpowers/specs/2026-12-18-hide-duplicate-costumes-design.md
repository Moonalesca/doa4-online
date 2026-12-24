# Hide Duplicate Imported Costumes — Design Spec

**Date:** 2026-12-18  
**Branch / Worktree:** `fix/0.4.38-rollback-and-flicker` (`0.4.39`, `C:\Users\fsop1\doa4\wt-0438-fixes`)  
**Size:** Small change (short design)

---

## 1. Intent & Why

Players who import both DOA2U (`168` outfits) and DOA3 (`81` outfits) into DOA4 end up seeing duplicate copies of classic outfits that were already remade into retail DOA4 (e.g., Kasumi C1/C2/C3/C5/C6) or shared between DOA2U and DOA3 (e.g., Helena's classic slit dresses, Hitomi's DOA3 outfits ported to DOA2U). This option lets players declutter their costume lists by hiding duplicate imported outfits while keeping the highest-priority version playable and remaining seamlessly compatible online.

---

## 2. Goals, Non-Goals, and Anti-Goals

### Goals
- Add an **Extras** checkbox directly underneath **Vanilla DoA4 content only**: **`Hide duplicate imported costumes`** (saved cvar `doa4_hide_duplicate_costumes`, default `false`).
- Enforce priority **DOA4 retail > DOA2U > DOA3** across all 18 characters with DOA2U/DOA3 imports (**68** verified duplicate entries: **34** DOA2U + **34** DOA3).
- Keep recolors distinct (never hidden) and honor every user decision on the 17 borderline variants.
- Only hide a DOA2U-owned DOA3 duplicate (`14` entries) when the corresponding DOA2U outfit is actually loaded on disk, so DOA3-only players keep those costumes.
- Ensure online opponents who select a hidden duplicate render with a clean retail fill-in (**COS. 1**) locally.

### Non-Goals
- DOAX2 swimsuits are **not** included in this deduplication list.
- Live hot-toggling without a restart (uses the same startup-latch + *"Applies after a restart"* / **Restart now** pattern as **Vanilla DoA4 content only**).
- Wire protocol or `d4ro` server changes.

### Anti-Goals
- Hiding a DOA3 costume whose DOA2U counterpart is not installed on the player's PC.
- Breaking DOA ONLINE costume identity matching, causing desyncs, or leaking hidden outfits into `chrone.afs`, RANDOM, CPU random, or Costume Set Filter.
- Breaking `np_handoff_host_test` (missing `kPortNotCarried` entry) or leaking this setting into legacy `np_session` match processes.

---

## 3. Constraints

1. **Startup-only archive/table build:** `InstallLobbyCostumes` builds `chrone.afs`, the second file table, `doa2u::InstallAtStartUp`, Costume Set Filter, and the DOA ONLINE `rpo::catalog::Catalog` once at startup.
2. **DOA ONLINE asymmetric fill-in:** `rpo::catalog::ResolveEntry()` (`src/retail/rpo_catalog.cpp`) automatically resolves any remote peer's custom outfit whose 20-byte SHA-1 identity is absent from the local player's `LocalIndex` to `local.facts.retail_first_model[character]` (**COS. 1**).
3. **Strict cvar classification:** Every new port cvar in `src/doa4_cvars.cpp` must be classified in `tests/host/np_handoff_host_test.cpp` (`kPortNotCarried`, matching `doa4_vanilla_only`).

---

## 4. Approaches Considered

### Approach A (Chosen): Startup-latched filter before `lib::Order()`
- Add `doa4_hide_duplicate_costumes` (default `false`, `kPortNotCarried`), latched once at startup in `SetUpExtras` for lobby processes (`kLobby`, covering offline and DOA ONLINE rooms; ignored in legacy `kMatch` processes).
- Pure module `src/doa4_duplicate_costumes.{h,cpp}` containing the 68-entry table and `FilterOutfits(std::vector<library::CheckedOutfit>&)` called in `InstallLobbyCostumes` between `lib::Load()` and `lib::Order()`.
- **Trade-offs:** Requires a restart when toggled (matching *Vanilla DoA4 content only* right above it), in exchange for zero wasted `chrone.afs` space/RAM, automatic removal across every UI/random/filter subsystem, and zero-risk COS. 1 online fill-in via existing `rpo_catalog.cpp`.

### Approach B (Not Chosen): Live UI-layer hiding without restart
- Keep loading all outfits into `chrone.afs` and guest tables, then hide duplicates dynamically across main select, quick picker, Tag shared select, Costume Set Filter, RANDOM, CPU random, and online catalog re-uploads.
- **Trade-offs:** Avoids a restart, but touches 6+ sensitive UI/netplay paths, keeps hidden outfits consuming `chrone.afs` space, and carries high risk of cursor/Tag desync bugs.

---

## 5. Decided Design Details (Approach A)

### 5.1 Cvar, Latch, and Extras UI
- **Cvar (`src/doa4_cvars.cpp`):** `REXCVAR_DEFINE_BOOL(doa4_hide_duplicate_costumes, false, "DOA4", "Hide duplicate imported costumes (DOA4 > DOA2U > DOA3; applies at the next start)")`. Added to `kPortNotCarried` in `tests/host/np_handoff_host_test.cpp`.
- **Latch (`src/doa4_duplicate_costumes.h`):** Mirrors `doa4::vanilla`: `LatchValue(ProcessKind kind, bool saved)`, `Latch(bool)`, `Running()`, `ResetForTest()`. Latched in `SetUpExtras` right beside `doa4::vanilla::Latch(...)`.
- **Menu (`src/doa4_menu.cpp`):** Directly under the `Vanilla DoA4 content only` block in `MenuDialog::DrawExtrasTab()`:
  - Checkbox: `"Hide duplicate imported costumes"` (added to `MenuDialog::WidestRow`).
  - Grey wrapped note beside it: `"(Hides imported DOA2U/DOA3 duplicates already in DOA4, keeping DOA4 > DOA2U > DOA3)"`.
  - Disabled when `extras_locked || vanilla_running` (since Vanilla mode already disables all imported costumes; saved value is never mutated by Vanilla mode).
  - When `saved != running` (and `!vanilla_running`), shows `"Applies after a restart"` + `"Restart now##hide_dups"` button + `UnsavedUnlocksWarning` (same pattern as `Vanilla DoA4 content only`).

### 5.2 Filtering Logic (`src/doa4_duplicate_costumes.{h,cpp}`)
- Pure, SDK-free module (compiled directly in host tests on Windows and Linux).
- Each rule specifies:
  - `source`: `"doa2u"` or `"doa3"`
  - `character`: DOA4 character ID (`0..24`)
  - `label`: manifest outfit label (e.g., `"kas00"`, `"hik01"`, `"nin01"`)
  - `owner_doa2u_label`: `""` when duplicated by retail **DOA4** (always hidden when toggle is on), or the owning DOA2U outfit label (e.g., `"hel01"`) when duplicated by **DOA2U** (hidden only if `("doa2u", character, owner_doa2u_label)` is present in `loaded.outfits`).
- `FilterOutfits(std::vector<library::CheckedOutfit>& outfits)` removes matching entries in place (preserving relative order of kept outfits) and returns the list of removed `"<source>/<label>"` strings for startup logging (`[doa4][DUPES] hidden N duplicate imported outfits (...)`).
- Called in `InstallLobbyCostumes` (`src/dead_or_alive_4_app.h`) right after `loaded = lib::Load(UserData(), heads)` when `doa4::duplicate_costumes::Running()` is true.

### 5.3 Complete 68-Entry Duplicate Table (34 DOA2U + 34 DOA3)

| Char ID | Character | Hidden DOA2U (`source="doa2u"`, all owned by DOA4) | Hidden DOA3 (`source="doa3"`) — Owner |
|---:|---|---|---|
| 0 | Zack | `zac02` | `zac02` (DOA4) |
| 1 | Tina | `tin02`, `tin13` | `tin00` (`doa2u/tin00`) |
| 3 | Ein | `ein02`, `ein03`, `ein04` | `kte01` (DOA4), `kte02` (DOA4) |
| 4 | Ryu Hayabusa | `ryu06`, `ryu00`, `ryu02`, `ryu08` | *(none; `ryu00` kept)* |
| 5 | Kasumi | `kas00`, `kas01`, `kas04`, `kas05`, `kas16` | `kas00` (DOA4), `kas01` (DOA4), `kas11` (DOA4), `kas14` (DOA4) |
| 6 | Gen Fu | `gen00`, `gen02`, `gen05` | `gen00` (DOA4) |
| 7 | Helena | `hel05`, `hel07` *(keep `hel09`)* | `hik01` (DOA4), `hik00` (`doa2u/hel01`), `hik02` (`doa2u/hel03`) |
| 8 | Leon | `leo00`, `leo05` | `bay04` (DOA4), `bay02` (`doa2u/leo03`) *(keep `bay01`)* |
| 9 | Bass | `bas00` | `bas04` (DOA4) |
| 11 | Hayate | *(not in DOA2U)* | `nin01` (DOA4), `nin02` (DOA4) |
| 12 | Leifang | `lei00`, `lei01`, `lei17`, `lei18` | `lei00` (DOA4), `lei01` (DOA4), `lei02` (DOA4), `lei03` (DOA4), `lei04` (`doa2u/lei03`), `lei06` (`doa2u/lei07`) |
| 13 | Ayane | `aya02`, `aya03`, `aya18` | `aya00` (`doa2u/aya00`), `aya01` (`doa2u/aya01`), `aya03` (`doa2u/aya04`) |
| 17 | Tengu | `tng00` | *(not in DOA3)* |
| 20 | Christie | *(not in DOA2U)* | `gok00` (DOA4) |
| 21 | Hitomi | `kor00` | `kor05` (DOA4), `kor02` (`doa2u/kor02`), `kor04` (`doa2u/kor01`), `kor09` (`doa2u/kor03`), `kor10` (`doa2u/kor04`), `kor11` (`doa2u/kor05`) |
| 24 | Bayman | `bay00`, `bay05` | `sam00` (DOA4) |

*(Jann Lee and Brad Wong have 0 duplicates.)*

### 5.4 Verification & Left to Builder
- New standalone C++ host test (`tests/host/duplicate_costumes_host_test.cpp` + `.bat` runner + `posix_manifest.txt` entry) verifying:
  - Exact rule count (`68`: `34` DOA2U + `34` DOA3), no duplicate rules, valid character IDs & sources.
  - Full DOA2U+DOA3 manifest filtering: all 68 hidden, kept outfits preserved in order (including explicitly kept borderline items `doa3/ryu00`, `doa2u/hel09`, `doa3/bay01`).
  - DOA3-only filtering (no DOA2U installed): 20 DOA4-owned DOA3 duplicates hidden, all 14 DOA2U-owned DOA3 outfits kept.
  - Latch semantics (`kLobby` vs `kMatch`, first-call-wins).
  - Online fill-in verification with `rpo::catalog::ResolveRemoteModel` / `ResolveRemoteCostume`: when a remote peer includes a hidden duplicate outfit and the local player filtered it out, local resolution returns `retail_first_model[character]` (**COS. 1**).
- Update `tests/host/np_handoff_host_test.cpp` (`kPortNotCarried` + cvar check) and `CMakeLists.txt`.
- Rebuild `dead_or_alive_4.exe` and run host tests (`duplicate_costumes`, `np_handoff`, `rpo_catalog`, `library`, `costume_filter`).
