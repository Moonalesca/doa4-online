# Time Attack (Tag) — All Stages Mode & Leaderboard — Design Spec

**Date:** 2026-12-08
**Target Base Branch:** `0.4.24` (`wt-041-rel`, to be implemented in a dedicated feature worktree branched off `0.4.24`)
**Status:** Ready for Approval (Builder Check Complete)

---

## 1. Intent & Why

Retail Dead or Alive 4 restricts **Time Attack (Tag)** to a hardcoded 3-stage pool (`0x82C650DC`: D.W.A. Coliseum, Crash Club, Tritower Heliport), even when the Extras tweak `doa4_tag_all_stages` is enabled (that tweak only patches Versus Stage Select at `0x82C32AF8`). Players who want to run Time Attack (Tag) across all 16 playable stages currently have no way to do so, and mixing 16-stage runs onto the retail Time Attack (Tag) online leaderboards would invalidate retail rankings because stage transitions, hazards, and ring sizes directly affect clear times.

This feature lets a player pick **Retail Stages** or **All Stages** right after selecting **Tag Battle** in the Time Attack menu via a native DOA4-styled prompt, plays a 5-fight run drawn without replacement across all 16 playable stages, protects retail local-save PBs, and uploads/displays results on dedicated **Time Attack (Tag — All Stages)** online leaderboards viewable both post-run and inside **DOA Online -> World Ranking**.

---

## 2. Goals, Non-Goals, and Anti-Goals

### Goals
- **Native DOA4 stage-mode prompt:** Immediately after confirming **Tag Battle** in the Time Attack Single/Tag sub-menu (Page 1), present a native DOA4 selectable 2-row panel (**Approach A**) letting the player choose:
  - **RETAIL STAGES** — 3 retail Tag stages, uploads to retail Time Attack (Tag) leaderboard.
  - **ALL STAGES** — 5 unique fights drawn from all 16 playable stages, uploads to the dedicated All Stages leaderboard.
  - Supports Up/Down cursor navigation, `A` confirm, `B` cancel back to Single/Tag, and DOA4 menu SFX.
- **Full 16-stage pool, 5 fights:** All Stages Time Attack (Tag) keeps retail Tag's 5-fight run length (`0x830ACF8E = 5`) and draws 5 distinct stages without replacement from all 16 playable stages in `0x82C32AF8` (the 12 Time Attack Single stages plus Biolab Core, Nassau Station, Tatami, and Kyoto in Bloom Night — excluding only the `0xFF` Random sentinel), regardless of save-file stage unlocks so all leaderboard runs compete on equal footing.
- **Dedicated per-difficulty online leaderboards (4 views):** Mirror retail Time Attack (Tag)'s 4 difficulty boards (`0x20` Easy, `0x02` Normal, `0x21` Hard, `0x22` Very Hard) with 4 isolated wire view IDs (`0x30` Easy, `0x31` Normal, `0x32` Hard, `0x33` Very Hard), using the exact same columns (`Lap`, `Flag`, `Char1`, `Char2`, `Rating = 2^52 - ticks`) and the same Time Attack eligibility rules (`sub_823E7728`: default time limit and default tag life).
- **Viewable in both leaderboard screens:**
  - **Post-run ranking screen (Screen S):** Automatically fetches and displays the matching All Stages board (`0x30..0x33`) with an `(All)` difficulty pill (`Easy (All)`, `Normal (All)`, `Hard (All)`, `Very Hard (All)`).
  - **DOA Online -> World Ranking (Screen W):** Inside **Time Attack (Tag)** (`cat 4`), pressing **`Y`** toggles between Retail (`Normal` / `Hard` / `Very Hard`) and All Stages (`Normal (All)` / `Hard (All)` / `Very Hard (All)`), even when a board currently has 0 entries, with a native `@Y All Stages` / `@Y Retail` hint rendered on screen.
- **Local retail PB isolation:** Completing a Time Attack (Tag — All Stages) run must never overwrite the player's local save-profile retail Time Attack (Tag) records (`sub_823DB5F0`).
- **Retry / Play Again continuity:** Retrying or continuing a Time Attack (Tag — All Stages) run stays in All Stages mode until the player backs out to Page 1 (Single/Tag), Main Menu, or DOA Online.
- **Zero Go server changes:** Reuse the existing view-ID-agnostic `d4ro` stats/board protocol and storage with no server code or wire protocol changes.

### Non-Goals
- Adding an All Stages prompt to **Survival (Tag)**, **Time Attack (Single)**, or offline **Records** viewer.
- Changing how `doa4_tag_all_stages` works in Versus Stage Select or DOA ONLINE rooms.
- Adding a separate 10th category sprite to World Ranking's baked-sprite category ring (`0x82C68BE8`).
- Exposing Easy difficulty (`0x20` / `0x30`) in World Ranking (retail World Ranking shows Normal / Hard / Very Hard; Easy stays viewable on post-run Screen S, matching retail).
- Changing P2P legacy lockstep netplay (`doa4::np::Active()`).

### Anti-Goals (Failure Conditions)
- An All Stages run ever writing to retail view IDs (`0x20`, `0x02`, `0x21`, `0x22`) or mutating retail local save Time Attack Tag records (`*(0x83035CC8) + 0x7C`).
- A retail Time Attack (Tag) run ever leaking into All Stages views (`0x30..0x33`) or picking non-Tag stages because `all_stages_run` was not cleared when backing out.
- Getting stuck on an empty All Stages board in World Ranking because `Y` input is skipped when row count is 0 (`sub_824A92A8` empty-board fast path).
- Breaking `rp_stats_host_test.cpp`'s 555-entry FNV pin over retail `kTitleColumns` or colliding with its `0x23`/`0x24` unknown-view test sentinels.
- Softlocking on multi-tier non-Tag stages during Tag entry (already mitigated by `ClearStaleStageTransitionForTagEntry` in `doa4_move_guard_hooks.cpp`, which must remain active).
- Crashing on `0xFF` (Random) ever appearing in the 16-stage Time Attack Tag pool.

---

## 3. Approaches Considered

### 3.1 Time Attack Tag Prompt UI
- **Approach A (Selected) — Native DOA4 Selectable 2-Row Panel (`sub_823DF010` + `sub_823BB568`):**
  Render a centered translucent dark DOA4 dialog panel (`0x80333333`) directly in Page 1's native draw pass (`sub_8252F9B0`) using DOA4's own `1280×720` virtual coordinate system (`sub_823BF868`), box primitive (`sub_823DF010`), native font renderer (`sub_823BB568`), and Xbox 360 `@A`/`@B` glyphs. Two selectable rows (`RETAIL STAGES` / `ALL STAGES`) with a subtle highlight bar behind the active row, short subtitles explaining stage pool & leaderboard, Up/Down navigation, `A` confirm, `B` cancel.
  - *Why chosen:* Matches DOA4's menu ergonomics (Up/Down + A/B) and exact visual language (plate color, font, Xbox glyphs, SFX) with zero ImGui mismatch.
- **Approach B (Rejected) — Stock DOA4 Modal (`sub_823B2578`) with Hotkey Buttons (`@A Retail / @X All Stages / @B Cancel`):**
  Uses `sub_823B2578` unmodified. Simpler layout, but DOA4's stock modal has no cursor widget, forcing button-hotkey selection (`A` vs `X`) instead of a menu cursor.
- **ImGui Overlay (Rejected):** Cannot match DOA4's native font, button glyphs, or panel aesthetic.

### 3.2 World Ranking Viewing
- **`Y` Toggle on Category 4 (`Time Attack (Tag)`) (Selected):**
  Category 4 never uses `Y` (`0x821B7450`; `this+0x7F5` is forced `0` for `cat != 0` in `sub_824A8978`). Toggling `Y` flips between Retail and All Stages while keeping `subtab` in `0..2` (Normal / Hard / Very Hard), avoiding any out-of-bounds access in `sub_823C26B0`'s 3-slot column table, and updates the already-dynamic UTF-16 difficulty pill (`sub_823C52F8`) plus a native `@Y` hint.
- **Extra Sub-Tabs `0..5` on Category 4 (Rejected):** Requires patching `0x821B7508[4]`, `0x82F5EE48[4]`, `sub_823C26B0` (to avoid `local_60[param_3*4]` OOB), and `sub_823C2EA8` (`DAT_830AA910 < 4` guard), and mixes Retail and All Stages into one 6-tab cycle.
- **10th Category in World Ranking Ring (Rejected):** Category list uses baked sprites (`0x82C68BE8`), slot 9 is occupied by a hidden `DOATEC_01` debug entry, and requires touching 9 separate functions/tables.

### 3.3 Leaderboard View-ID Routing
- **Live-Boundary View-ID Remap (`{0x20, 0x02, 0x21, 0x22} <-> {0x30..0x33}`) (Selected):**
  Keep retail view IDs inside DOA4's internal guest tables (`0x82C4E0F8` spec table, `sub_823DF508` write template, `sub_824BEE48` Screen S switch, `sub_824BBEE0` enum builder, `sub_823C26B0` row decoder), and remap at the Xbox Live boundary (`rp_live.cpp`: `StatsRead`, `StatsWrite`, `StatsEnum`, `BoardStep`) whenever All Stages is active for that operation. On reads/enums, write the guest's original `dwViewId` back into `X_USER_STATS_VIEW` in the reply buffer while storing/caching/sending wire views `0x30..0x33` in `rpo::stats::Views`, `rpo::stats::Boards`, `unsent_stats.bin`, and `d4ro`.
  - *Why chosen:* Touches zero internal XEX lookup tables, guarantees complete cache/storage isolation on client and server, and keeps server changes at zero.
- **Expanding Internal XEX `0x82C4E0F8` Spec Table & Callers (Rejected):** Fragile; requires reallocating/patching multiple fixed-stride binary tables and switch statements (`sub_824444E0`, `sub_824BBEE0`, `sub_824BEE48`, `sub_823E6DD8`).

---

## 4. Constraints

- **Go Server (`d4ro`) & Wire Protocol:** Zero changes required. `server/internal/stats/stats.go` and `server/internal/store/store.go` are view-ID agnostic (`MaxViews = 255`, `MaxPlayerProps = 5350`, descending rating sort). Time Attack already encodes rating as `0x0010000000000000ULL - ticks`, so shorter times naturally rank higher.
- **Client Board Cache & Prefetch Limits:** Growing `kBoardViews` / `kPrefetchViews` from 21 to 25 fits cleanly inside `kMaxBoardWants = 32` and `kMaxBoardPages = 64` (`src/retail/rpo_stats.h:150-151`).
- **Retail SPA Table Integrity:** `rp_stats.h`'s generated 555-entry `kTitleColumns` (pinned by size and FNV hash in `tests/host/rp_stats_host_test.cpp`) stays untouched; custom views `0x30..0x33` live in a companion `kCustomTitleColumns` array searched by `InTitleTable`, `FindTitleColumn`, `FindTitleProperty`, and `RowFromRecord`. View IDs `0x30..0x33` avoid `0x23`/`0x24` which `rp_stats_host_test.cpp` uses as "unknown view" assertions.
- **Host-Tested Pure Core:** All stage-pool constants, view-ID remapping, prompt state transitions, run/World Ranking flag lifecycle, pill label formatting, and `X_USER_STATS_VIEW` view-ID restoration live in pure standard-library C++ (no `rex/` headers) covered by Windows and POSIX host tests.
- **Existing Hook Safety:** Hooks must be no-ops when `doa4::np::Active()` is true, preserve guest `r3..r10`/`f1..f2`/`lr`/`fpscr` around any guest calls (`Kept` / full context save pattern from `rpo_economy_hooks.cpp` and `rp_board_ui_hooks.cpp`), and never perform guest memory reads/writes without mapped-range checks where pointers come from guest state.

---

## 5. Detailed Design

### 5.1 Pure Logic & State Module (`src/doa4_ta_tag_all.h`, `src/doa4_ta_tag_all.cpp`)

No `rex/` includes; compiled by both game and host test targets.

1. **16-Stage Pool Constant (`kAllStagesPool`):**
   `0xFF`-terminated 17-byte array containing the 16 actual playable stages from `0x82C32AF8` (excluding entry 12 `0xFF` Random):
   ```cpp
   inline constexpr std::array<uint8_t, 17> kAllStagesPool = {
       0x25, // Tritower Heliport
       0x15, // Kyoto in Bloom (Day)
       0x1F, // Kyoto in Bloom (Night)
       0x13, // Nassau Station
       0x17, // Tatami
       0x0E, // Seaside Market
       0x0F, // Ninja Hideout
       0x14, // The D.W.A. Coliseum
       0x24, // The Crash Club
       0x18, // Savannah Safari
       0x0D, // DOATEC Great Hall
       0x10, // Temple on the Mountain
       0x0C, // Biolab Core
       0x1A, // Waterfall Valley
       0x11, // Gambler's Paradise
       0x0A, // Experimental Playground
       0xFF, // sentinel
   };
   ```

2. **View-ID Mapping:**
   - Constants:
     - `kViewEasy = 0x30` (retail `0x20`)
     - `kViewNormal = 0x31` (retail `0x02`)
     - `kViewHard = 0x32` (retail `0x21`)
     - `kViewVeryHard = 0x33` (retail `0x22`)
   - `std::optional<uint32_t> RetailToAllStagesView(uint32_t retail_view)`: maps `0x20 -> 0x30`, `0x02 -> 0x31`, `0x21 -> 0x32`, `0x22 -> 0x33`, else `std::nullopt`.
   - `std::optional<uint32_t> AllStagesToRetailView(uint32_t all_view)`: inverse map.
   - `uint32_t MaybeRemapView(uint32_t view, bool active)`: returns `*RetailToAllStagesView(view)` when `active` and `view` is a retail Time Attack Tag view, else `view`.

3. **Prompt State Machine (`PromptState`):**
   - Fields: `bool open = false`, `uint8_t cursor = 0` (`0` = Retail Stages, `1` = All Stages).
   - `enum class PromptAction : uint8_t { kNone, kMoved, kConfirmRetail, kConfirmAllStages, kCancel };`
   - `void Open()`: sets `open = true`, `cursor = 0` (defaults to Retail Stages so muscle-memory double-A stays retail).
   - `PromptAction Step(bool up_edge, bool down_edge, bool confirm_edge, bool cancel_edge)`:
     - If `!open`: returns `kNone`.
     - If `cancel_edge`: `open = false`, returns `kCancel`.
     - If `confirm_edge`: `open = false`, returns `cursor == 1 ? kConfirmAllStages : kConfirmRetail`.
     - If `up_edge != down_edge`: flips `cursor ^= 1`, returns `kMoved`.
     - Otherwise `kNone`.
   - Note: `Open()` is called on the frame Page 1 confirms Tag Battle; the prompt skips confirm/cancel on that same opening frame (or waits for a fresh edge) so the `A` press that chose Tag Battle cannot immediately confirm Retail Stages!

4. **Mode & Screen Lifecycle (`ModeState`):**
   - Atomics / mutex-free small state (updated on main UI thread, read by `rp_live.cpp` during XGI/XAM calls):
     - `bool all_stages_run = false` — true from confirming `ALL STAGES` in the Time Attack Tag prompt until cleared.
     - `bool in_world_ranking = false` — true while Screen W is active.
     - `uint32_t world_ranking_cat = 0` — current Screen W category (`this + 0x7F0`).
     - `bool world_ranking_all_stages = false` — true while toggled on in Screen W (`cat == 4`).
   - Exact transitions:
     - `OnPromptConfirmed(bool all_stages)` -> `all_stages_run = all_stages`.
     - `OnMainMenuEnter()` (`sub_8252DAB8`) -> `all_stages_run = false`, `in_world_ranking = false`, `world_ranking_all_stages = false`.
     - `OnSubMenuEnter()` (`sub_8252E4B8`) -> `all_stages_run = false` (backing out of Character Select to Page 1 resets cleanly).
     - `OnSubMenuCommit(bool is_tag)` (`sub_8252E690`) -> if `!is_tag`, `all_stages_run = false`.
     - `OnWorldRankingEnter(uint32_t cat)` (`sub_824A88D8`) -> `all_stages_run = false`, `in_world_ranking = true`, `world_ranking_cat = cat`, `world_ranking_all_stages = false`.
     - `OnWorldRankingExit()` (when Screen W sets `this + 0x14 = &PTR_PTR_82e74794` on B, or enters the World Ranking category ring `sub_824A87E0` — which also handles wait-screen error exits — or enters DOA Online `sub_824A6BC8` / Main Menu `sub_8252DAB8`) -> `in_world_ranking = false`, `world_ranking_all_stages = false`.
     - `ToggleWorldRankingAllStages()` -> only when `in_world_ranking && world_ranking_cat == 4`, flips `world_ranking_all_stages`.
   - Remap predicates (pure):
     - `ShouldRemapStatsWrite()` -> `all_stages_run`
     - `ShouldRemapStatsRead()` -> `in_world_ranking ? (world_ranking_cat == 4 && world_ranking_all_stages) : all_stages_run` *(unified with `ShouldRemapStatsEnum` so Friends/Personal ranking `sub_824A9868` — which reloads via `lbread_StartAroundUser` -> `XUserReadStats` — also switches cleanly to `0x30..0x33` when `Y` is toggled; only Time Attack Tag views `{0x20, 0x02, 0x21, 0x22}` are ever remapped)*
     - `ShouldRemapStatsEnum()` -> `in_world_ranking ? (world_ranking_cat == 4 && world_ranking_all_stages) : all_stages_run`
     - `ShouldShowAllStagesLabel()` -> `ShouldRemapStatsEnum()` (covers both Screen S and Screen W identically!)

5. **Reply Buffer View-ID Restoration (`RestoreGuestViewIds`):**
   - Pure helper taking `std::span<uint8_t> reply_bytes` (an `X_USER_STATS_READ_RESULTS` buffer written by `rp::stats::BuildReply` / `rp::stats_enum::BuildPageResults` / `BuildResults`) and `std::span<const uint32_t> guest_view_ids`:
     - Reads big-endian `num_views` at offset `0` (`<= guest_view_ids.size()`) and checks buffer size `>= 8 + num_views * 16`.
     - For each `v`, overwrites the big-endian `dwViewId` at offset `8 + v * 16` with `guest_view_ids[v]`.
     - Never alters row counts, offsets, ratings, gamertags, or columns.

6. **Label Helpers:**
   - `const char16_t* AllStagesDifficultyLabel(uint32_t subtab)`:
     - `0` -> `u"Normal (All)"`
     - `1` -> `u"Hard (All)"`
     - `2` -> `u"Very Hard (All)"`
     - `3` -> `u"Easy (All)"`
   - `const char16_t* WorldRankingToggleHint(bool all_stages)`:
     - `false` -> `u"@Y  All Stages"`
     - `true` -> `u"@Y  Retail Stages"`

---

### 5.2 Time Attack Tag Prompt & Native DOA4 Panel (`src/doa4_ta_tag_all_hooks.cpp`)

**Hooks:**
- `sub_8252DAB8` (Main Menu enter): calls `OnMainMenuEnter()`, ensures prompt is closed, calls original.
- `sub_8252E4B8` (Page 1 Single/Tag enter): calls `OnSubMenuEnter()`, ensures prompt is closed, calls original.
- `sub_8252E690` (Page 1 commit): calls `OnSubMenuCommit(base[0x831037A8] != 0)`, calls original.
- `sub_8252E560` (Page 1 step):
  - If `doa4::np::Active()`: pass straight through to original.
  - **When prompt is CLOSED:**
    - Check before calling original whether we are on Time Attack (`Be32(base, 0x831037AC) == 1`) with cursor on Tag Battle (`Be32(base, 0x831037A8) == 1`).
    - Wait: `sub_8252E560` calls `sub_8239FF50` internally and immediately calls `sub_82536E38(4)` if `sub_8239FF50` returns `2`. To intercept cleanly without duplicating `sub_8252E560`'s guard checks (`sub_8252C7A8`, cursor ring step), hook **`sub_82536E38`** (or arm a thread-local intercept flag inside `sub_8252E560` when `0x831037AC == 1 && 0x831037A8 == 1`):
      - When `sub_82536E38(4)` is called from `sub_8252E560` while armed and not yet confirmed by our prompt: suppress the transition, call `prompt.Open()`, play confirm SFX (`sub_82543010`), and return!
      - *Builder check note:* Verify exact `sub_82536E38` signature (`r3 = target_page = 4`) and ensure `DAT_8310B638` isn't left dirty on cancel.
  - **When prompt is OPEN:**
    - Do **NOT** call `__imp__sub_8252E560` (so Page 1's Single/Tag cursor does not move or fire behind the modal); only call `sub_8252CA10(0x83103818)` if needed so Page 1's animation stays settled, and return `ctx.r3.u64 = 1`.
    - Poll edge-triggered Up, Down, A, B across connected pads (using DOA4's own edge-triggered pad words at `0x831011E0` + `0x831011E8` or `sub_824A6388` / `sub_824A4628` / `sub_824A4670` — *builder to verify exact offline menu pad-state table used by `sub_8239FF50` so all 4 controllers / keyboard mappings work identically to Page 1!*).
    - Step `prompt.Step(up, down, confirm, cancel)`:
      - `kMoved`: play DOA4 cursor move SFX (`sub_82543010(1.0, 9)`).
      - `kCancel`: play DOA4 cancel SFX, stay on Page 1.
      - `kConfirmRetail` / `kConfirmAllStages`: call `OnPromptConfirmed(action == kConfirmAllStages)`, play DOA4 confirm SFX, and invoke `sub_82536E38(4)` (entering Character Select, which triggers `sub_8252E690` commit cleanly).
- `sub_8252F9B0` (Page 1 draw):
  - Always calls `__imp__sub_8252F9B0(ctx, base)` first so the DOA4 Time Attack Single/Tag background stays visible behind the dialog.
  - When `prompt.open` is true:
    1. Save `PPCContext` + `fpscr` (or `Kept`), carve a 16-byte-aligned scratch frame on `ctx.r1.u32` (same pattern as `rpo_economy_hooks.cpp:ShowNativeModal` and `doa4_select_drawer.cpp:DrawRandomText`).
    2. Set virtual coordinate space to `1280×720` via `sub_823BF868(0x500, 0x2D0)` (exact coordinate space of `sub_823B2EF0`).
    3. Draw centered translucent dark dialog box via `sub_823DF010` (`cx = 640, cy = 360`, color `0x80333333`, matching `sub_823B2EF0`).
    4. Draw a subtle lighter highlight bar behind the active row (`cursor == 0` vs `cursor == 1`) via `sub_823DF010` (e.g., translucent steel-blue/white highlight matching DOA4 pause menu highlight).
    5. Draw UTF-16BE strings via `sub_823BB568`:
       - Header: `TIME ATTACK (TAG) — STAGE MODE`
       - Row 0: `RETAIL STAGES` + subtitle `3 Tag stages · Retail Leaderboard` (bright white when `cursor == 0`, muted gray when inactive)
       - Row 1: `ALL STAGES` + subtitle `All 16 stages · All Stages Leaderboard` (bright white when `cursor == 1`, muted gray when inactive)
       - Footer: `@A  Confirm      @B  Cancel` (renders native Xbox 360 A/B button icons via DOA4's `@A`/`@B` glyph syntax)
    6. Restore virtual coordinate space via `sub_823BF868(Be32(base, 0x8357D0D0), Be32(base, 0x8357D0D4))`.

---

### 5.3 16-Stage Pool Swap & Local Save PB Isolation (`src/doa4_ta_tag_all_hooks.cpp`)

1. **16-Stage Pool Swap (`sub_823F5D50` + `sub_823E4F68`):**
   - Maintain a `thread_local bool t_in_ta_tag_stage_pick = false`.
   - Hook `sub_823F5D50`: if `!doa4::np::Active() && AllStagesRunActive() && base[0x83035CC0] == 4 && base[0x8303683A] != 0`, set `t_in_ta_tag_stage_pick = true` around `__imp__sub_823F5D50(ctx, base)` (cleared on exit).
   - Hook `sub_823E4F68`: if `t_in_ta_tag_stage_pick && ctx.r3.u32 == 0x82C650DCu`:
     - Allocate (once, lazily via `SystemHeapAlloc(32)`) and populate a guest buffer holding `kAllStagesPool` (17 bytes, `0xFF`-terminated).
     - Replace `ctx.r3.u64 = pool_guest_addr` before calling `__imp__sub_823E4F68(ctx, base)`.
   - Result: `sub_823F5D50` runs its exact native 5-iteration loop (`sub_823E5050` without replacement -> `sub_823E5178` -> `0x830AD1B4[0..4]`), producing 5 unique random stages out of all 16 stages. Verified against the recompiled binary that `DAT_831A5F88` (checked by `sub_823E5178` / `sub_823E5110`) is zeroed BSS with zero writers, so `sub_823E5178` is an identity passthrough and cannot map Kyoto Day (`0x15`) / Kyoto Night (`0x1F`) into duplicate IDs; both Kyoto Day and Kyoto Night are treated as distinct 1/16 stages, matching Versus Stage Select's 16 non-Random entries. Because `0x830AD07C` stores the pool pointer passed to `sub_823E4F68`, it also stays valid for the entire run.

2. **Local Save PB Isolation (`sub_823DAE10`):**
   - Hook `sub_823DAE10`: if `!doa4::np::Active() && AllStagesRunActive() && base[0x83035CC0] == 4 && base[0x8303683A] != 0`:
     - Do **not** call `__imp__sub_823DAE10` (so `sub_823DB5F0` is never invoked and `*(0x83035CC8) + 0x7C` is never touched).
     - Write the non-record sentinel into `r3[0..5]` (exact element width verified from `823DAE10.c` during implementation) and write `2` (normal non-record Tag status) to `*r4` (`0x830ACF9C`), set `ctx.r3.u64 = 0`, and return.
   - `sub_823E70E0` then proceeds normally to `sub_823E7728` (rules check) -> `sub_823E6DD8` (online PB check + `XSessionWriteStats` upload) -> `sub_824BEE48` (Screen S post-run ranking).

---

### 5.4 Custom Leaderboard Views & Live Boundary Remapping

1. **Client Title Table (`src/retail/rp_stats.h`, `src/retail/rp_stats.cpp`):**
   - Keep `kTitleColumns` (555 entries) untouched.
   - Add `kCustomTitleColumns` (20 entries: views `0x30`, `0x31`, `0x32`, `0x33`, each with the exact 5 columns of retail Time Attack Tag `0x20`/`0x02`/`0x21`/`0x22`: `1: 0x10000005`, `2: 0x00000005`, `3: 0x00000006`, `4: 0x00000007`, `65534: 0x20000006`, all `sum = false`).
   - Update `InTitleTable`, `FindTitleColumn`, `FindTitleProperty`, and `RowFromRecord` in `rp_stats.cpp` to inspect both `kTitleColumns` and `kCustomTitleColumns`.
   - `RatingPropOf(0x30..0x33)`, `ToWireProp`, `AskFor`, and `GuestRows` automatically support `0x30..0x33` through these lookups.

2. **Board Hold Allow-List & Sign-In Prefetch (`src/retail/rpo_board_hold.h`, `src/retail/rpo_live.h`):**
   - Append `0x30, 0x31, 0x32, 0x33` to `kBoardViews` (size `21 -> 25`). `kPrefetchViews` aliases `kBoardViews` (`rpo_live.h:664`) — update its array size to `25`.
   - Add `std::vector<uint32_t> guest_view_ids;` to `rpo::board_hold::Hold` so async `BoardStep` completions always restore the exact guest view IDs requested when the hold was created.

3. **Live Boundary Remap (`src/retail/rp_live.cpp`):**
   - **`StatsRead` (`XUserReadStats`):**
     - If `ShouldRemapStatsRead()` is true, build `wire_views` via `MaybeRemapView(v.id, true)` while keeping `guest_view_ids` from `views`.
     - Run `BuildReply` with `wire_views`, then call `RestoreGuestViewIds(reply.bytes, guest_view_ids)` before copying to guest `r.results_ptr`.
   - **`StatsWrite` (`XSessionWriteStats`):**
     - If `ShouldRemapStatsWrite()` is true, remap each `v.id` via `MaybeRemapView(v.id, true)` before queuing into `online_views` (and before offline proof `store->WriteStats`).
     - Log lines clearly show the remapped wire view (`0x00000030`..`0x00000033`) so diagnostics immediately verify zero writes hit retail `0x20/0x02/0x21/0x22`.
   - **`StatsEnum` (`XamUserCreateStatsEnumerator`) & `BoardStep`:**
     - If `ShouldRemapStatsEnum()` is true, build `wire_views` via `MaybeRemapView(v.id, true)` while saving `guest_view_ids` from `*rep.views`.
     - Pass `wire_views` to `BoardFor`, `AskFor`, `InAllowList`, `hold->views`, `BuildPageResults`, and `BuildResults` (and save `hold->guest_view_ids = guest_view_ids`).
     - Call `RestoreGuestViewIds(reply.bytes, guest_view_ids)` before copying into guest `block` (sync path) AND in `BoardStep` right after `BuildPageResults` before writing into `h->buffer` (async hold path).

---

### 5.5 World Ranking (`Y` Toggle) & Post-Run Screen S Labels (`src/doa4_ta_tag_all_hooks.cpp`)

1. **World Ranking Lifecycle Hooks:**
   - `sub_824A88D8` (enter World Ranking category): read `cat = Be32(base, ctx.r3.u32 + 0x24)`; call `OnWorldRankingEnter(cat)` before calling original.
   - `sub_824A87E0` (enter World Ranking category ring, including after a wait-screen error): call `OnWorldRankingExit()` so non-`B` exits from World Ranking can never leave `in_world_ranking` set.
   - `sub_824A92A8` and `sub_824A9868` (World Ranking global and local/friends list input):
     - Before original: check `cat = Be32(base, this_ptr + 0x7F0)`. Update `world_ranking_cat` if needed. If `cat == 4`, read `pad_idx = Be32(base, Be32(base, 0x82E6EC10) + 0x111C)` and call `sub_824A6388(0x821B7450 /*Y*/, pad_idx)`:
       - If nonzero: flip `world_ranking_all_stages`, play SFX `sub_82543010(1.0, 9)`, call `sub_824A9EE8(this_ptr)` + `sub_824A6218(this_ptr)`, and return (skips original so it works identically whether the board has rows or 0 rows!).
     - After original: if `Be32(base, this_ptr + 0x14) == 0x82E74794u` (player pressed B to exit back to the category ring), call `OnWorldRankingExit()`.

2. **Difficulty Pill Text & `@Y` Hint Hooks:**
   - Hook **`sub_823C52F8`** (difficulty pill box + text, called by `sub_823C2EA8` `case 2` for both Screen S and Screen W):
     - If `Be32(base, 0x830AA6E8) == 2 && Be32(base, 0x830AA6F4) == 4 && ShouldShowAllStagesLabel()`:
       - Read `subtab = Be32(base, 0x830AA910)`. If `subtab < 4`, replace `ctx.r3.u64` with a persistent SystemHeapAlloc UTF-16BE string for `AllStagesDifficultyLabel(subtab)` (`"Normal (All)"`, `"Hard (All)"`, `"Very Hard (All)"`, `"Easy (All)"`).
       - *(Builder call: if `"Very Hard (All)"` clips inside `sub_823C52F8`'s stock `200px` pill width `0xC8`, widen or draw the pill slightly wider for the `(All)` variant so it never truncates.)*
   - Hook **`sub_823C2EA8`** (shared ranking screen draw):
     - Call original first.
     - When `in_world_ranking && Be32(base, 0x830AA6E8) == 2 && Be32(base, 0x830AA6F4) == 4`:
       - Draw `WorldRankingToggleHint(world_ranking_all_stages)` (`@Y  All Stages` / `@Y  Retail Stages`) via `sub_823BB568` in DOA4's native HUD font positioned cleanly near the difficulty pill (non-overlapping with header `0xB0001`, column headers, and bottom legend bar).

---

## 6. Verification Plan

1. **Host Unit Tests (`tests/host/ta_tag_all_host_test.cpp` + updated `rp_stats_host_test.cpp`, `rpo_board_hold_host_test.cpp`, `rpo_live_stats_host_test.cpp`):**
   - `kAllStagesPool`: 16 unique non-`0xFF` stage IDs, terminated by `0xFF`, contains all 3 retail Tag stages + 12 TA Single stages + 4 extra stages (`0x0C, 0x13, 0x17, 0x1F`).
   - View-ID bidirectional mapping (`0x20..0x22 <-> 0x30..0x33`), passthrough of non-TA-Tag views (`0x01`, `0x0F`, `0x08`, etc.).
   - `PromptState` transitions: opens on `cursor = 0` (Retail), Up/Down toggles, `B` cancels, `A` confirms current row, ignores inputs when closed.
   - `ModeState` lifecycle: Retail vs All Stages isolation across Page 1 enter/back, Main Menu enter, Single Battle commit, Play Again continuity, World Ranking enter/Y-toggle/exit.
   - `RestoreGuestViewIds`: restores `dwViewId` cleanly for single- and multi-view `X_USER_STATS_READ_RESULTS` buffers without touching rows/columns; rejects short/malformed buffers safely.
   - `rp_stats`: retail 555-entry `kTitleColumns` FNV pin unchanged; `0x30..0x33` pass `InTitleTable`, `FindTitleColumn`, `FindTitleProperty`, `RatingPropOf`, `RowFromRecord`, `ToWireProp`, `AskFor`.
   - `rpo_board_hold` & `rpo_live_stats`: 25 board views (`0x30..0x33` included in `kBoardViews` and sign-in prefetch).
2. **In-Game Verification (Manual / Playtest):**
   - Time Attack -> Single Battle: zero prompt, goes straight to Character Select, retail Single unaffected.
   - Time Attack -> Tag Battle: native DOA4 2-row panel appears, Up/Down/B/A + SFX work cleanly, no double-confirm on entry.
   - Retail Stages selection: plays only the 3 retail Tag stages, uploads to retail `0x02/0x20/0x21/0x22`, updates local save PB as before.
   - All Stages selection: plays 5 distinct stages drawn from all 16, does not overwrite local save PB, uploads to `0x30..0x33`, post-run Screen S displays `(All)` pill and All Stages rankings.
   - DOA Online -> World Ranking -> Time Attack (Tag): pressing `Y` toggles Retail <-> All Stages (including on an empty All Stages board), updates pill to `(All)` and hint `@Y Retail Stages`, switching Left/Right across Normal/Hard/Very Hard keeps All Stages active, exiting and re-entering resets to Retail.

---

## 7. What Is Left to the Builder

- Verify exact offline menu pad-state addresses / edge-trigger helpers used by `sub_8239FF50` (and confirm/cancel SFX IDs for `sub_82543010`) so all 4 controllers and keyboard bindings work identically to Page 1.
- Verify exact element width and sentinel value written to `r3[0..5]` in `re/decomp/fight3/823DAE10.c` before implementing the `sub_823DAE10` local-PB skip hook.
- Calibrate exact virtual `1280×720` pixel coordinates, box dimensions, row highlight bar color, font scales, and `@Y` hint placement for the Approach A panel and World Ranking pill (`200px` vs widened pill if `"Very Hard (All)"` clips).
- Verify whether `sub_823DF010` / `sub_823BB568` / `sub_8252E560` / `sub_8252F9B0` / `sub_82536E38` / `sub_823E4F68` / `sub_823F5D50` / `sub_823DAE10` / `sub_824A88D8` / `sub_824A92A8` / `sub_824A9868` / `sub_823C52F8` / `sub_823C2EA8` have any existing `REX_HOOK_RAW` conflicts in `wt-041-rel/src/` (chain cleanly if any already have hooks).
- Register new source and host test files in `CMakeLists.txt` (and POSIX test manifest if applicable).
