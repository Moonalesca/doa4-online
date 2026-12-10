# Alternate Stage Tier Starting Points (Lower-Tier Stage Select) — Design Spec

**Date:** 2026-12-08
**Target Base Branch:** `0.4.25` (`wt-ta-tag-all`, to be implemented in a dedicated feature worktree branched off `0.4.25`)
**Status:** Ready for Approval (Builder Check Complete)

---

## 1. Intent & Why

In retail Dead or Alive 4, three multi-tier stages have separate lower-tier stage arenas that players normally only see after knocking an opponent through a stage transition—often taking two or more rounds of combat to reach:

- **Seaside Market** (`0x0E`) → **Beach** (`0x16`)
- **Ninja Hideout** (`0x0F`) → **Lower Level** (`0x1D`)
- **Temple on the Mountain** (`0x10`) → **Basement** (`0x1E`)

Players want to jump straight into these rarely-seen lower arenas whenever they choose—in offline matches, Sparring, or online sets—by pressing **Up/Down** on Stage Select, while keeping **Random Stage** completely unchanged.

---

## 2. Goals, Non-Goals, and Anti-Goals

### Goals
- **Up/Down toggle on Stage Select for the 3 multi-tier stages:** When the Stage Select carousel highlights Seaside Market (`0x0E`), Ninja Hideout (`0x0F`), or Temple on the Mountain (`0x10`), pressing **Up** or **Down** (D-pad or left stick, rising-edge) toggles between the normal upper tier and its lower tier (`0x16`, `0x1D`, `0x1E`), playing DOA4's standard menu move SFX (`cue 9`).
- **Live 3D background preview + native DOA4 tier label:**
  - Toggling Up/Down immediately switches Stage Select's live 3D background preview (`sub_8252C2A8`) to the lower-tier arena (`0x16` / `0x1D` / `0x1E`) and switches back when toggled again.
  - Stage Select draws a compact native DOA4-styled tier indicator/hint above the stage banner (`sub_82538438`) so the picker sees both that Up/Down is available on those 3 stages and which tier is active.
  - In DOA ONLINE rooms, non-picking opponents (in Shared Select) and spectators / Mode-3 Hosts watching Stage Select also see the live 3D lower-tier preview and a read-only tier badge (without an interactive `UP/DOWN` prompt).
- **Works everywhere Stage Select appears:** Offline Versus (Single & Tag), Sparring/Training, Watch, and DOA ONLINE rooms (Single & Tag, including all stages opened in Tag rooms).
- **Random Stage untouched:** DOA4's 17-entry Stage Select table (`0x82C32AF8`) stays unmodified, so **Random Stage** (`0xFF` in `sub_825382A8`) keeps its exact retail pool and odds and never rolls `0x16`, `0x1D`, or `0x1E`.
- **Natural reset & rematch behavior:**
  - Moving **Left/Right** on Stage Select to another stage resets back to normal upper tiers.
  - Re-entering Stage Select after playing a lower tier—both online (`sub_82537458`) and offline ("Change Stage", "Character Select", or backing out with B and re-entering via `sub_825379D0`)—places the carousel cursor on the parent stage (`0x0E`/`0x0F`/`0x10`) on its default upper tier (instead of falling back to D.W.A. Coliseum `0x14` or staying stuck on the lower tier).
  - **Fight Again** in Versus and **Reset** in Sparring (`sub_8272FC68`) keep the chosen lower tier until the player returns to Stage Select (while preserving retail's upper-tier → drop → Reset-back-to-upper behavior when the match started on an upper tier).
- **Full online compatibility with zero server/wire changes:** Works across DOA ONLINE Shared Select fighters (lockstep `sub_82538A88`), non-host Mode-3 pickers (`DAT_833fdb32`), and spectators (`sub_8243DAD0` → `DAT_830bd964` → `sub_825389F0`, plus match relay `sub_823EB618` / `sub_823EB758`) with zero `d4ro` Go server or `rpo_wire` changes.
- **Verified camera & spawns:** Verify all three lower-tier 3D previews (`0x16`, `0x1D`, `0x1E`, which fall back to camera `303` in `0x82E38718`) and match spawns (`0x1D` has `(2.5, -25.0)` in `0x82C65A90`; `0x16` and `0x1E` fall back to `(0.0, 0.0)`) in-game, adding deterministic overrides wherever a fallback camera or spawn is unusable or poorly framed.

### Non-Goals
- Adding alternate starts for same-stage-ID multi-elevation maps (Waterfall Valley, Kyoto in Bloom Day/Night, Nassau Station, Savannah Safari, or Temple on the Mountain's mid-level).
- Adding `0x16`, `0x1D`, or `0x1E` as separate cards in the Stage Select carousel or into the Random Stage lottery.
- Allowing players to climb back up from a lower tier to an upper tier during a match (matches retail DOA4 one-way drops).
- Modifying Arcade, Story, Survival, or Time Attack stage pools.
- Changing legacy `0.3.8` direct-netplay match processes (`doa4::np::Online()`).
- Changing the `d4ro` Go server or `rpo_wire` protocol.

### Anti-Goals (Failure Conditions)
- Random Stage (`0xFF`) ever rolling `0x16`, `0x1D`, or `0x1E`, or changing its retail stage weights.
- Stage Select displaying **Tritower Heliport** as the stage name banner when `DAT_8310b710` is `0x16`, `0x1D`, or `0x1E` (because `sub_82538438` falls back to entry 0 of `0x82C32AF8` on a missed lookup).
- Returning to Stage Select after a lower-tier match resetting the cursor to **D.W.A. Coliseum** (`0x14`) online or leaving `DAT_8310b710` stuck on a lower tier offline.
- Pressing Reset in Sparring on a lower-tier start teleporting players back up to the upper tier (because the upper tier stayed resident in the alternate stage slot from Stage Select preview).
- Showing an interactive `UP/DOWN` prompt to the watching opponent in DOA ONLINE Shared Select.
- Fighters spawning outside arena bounds, inside walls, or falling endlessly at round start on `0x16`, `0x1D`, or `0x1E` (or spawning at different coordinates between online peers).
- Missing stage audio/SFX on `0x16`, `0x1D`, or `0x1E`.
- Online desync in Shared Select lockstep, spectator wrong-tier flip (`sub_823EB758`), or diagonal stick flick on Stage Select accidentally toggling a stage's tier while scrolling Left/Right.

---

## 3. Approaches Considered

### Approach A (Selected): Native Lower-Tier Stage IDs Directly in `DAT_8310b710`
Keep `0x82C32AF8` untouched. When the Stage Select cursor highlights `0x0E`, `0x0F`, or `0x10`, pressing Up/Down in `sub_82538A88` toggles `DAT_8310b710` directly between the upper ID and its lower-tier ID (`0x16` / `0x1D` / `0x1E`) and calls `sub_82538E88`.
- **Why chosen:** Reuses DOA4's entire existing preview loader (`sub_8252C2A8`), lockstep Shared Select (`sub_82538A88`), live online Stage Select broadcast to spectators/Mode-3 Hosts (`sub_8243DAD0` → `DAT_830bd964` → `sub_825389F0`), room match stage byte (`DAT_833fc06e` / `DAT_833fdb32`), spectator sync (`sub_823EB618` / `sub_823EB758`), sound bank table (`0x82C5D8F0`, where `0x16`/`0x1D`/`0x1E` already share their parent stage's exact sound banks), and Fight Again (`DAT_830acfe7`) with zero server or wire changes and live visual sync for everyone in an online room.
- **Trade-off:** Needs small, well-scoped hooks on `sub_82538438` (parent-stage banner lookup + role-aware tier pill), `sub_825382A8` (explicit lower-tier pass-through), `sub_82537458` + `sub_825379D0` (normalize saved lower-tier cursor back to parent upper tier on online & offline re-entry), and `sub_8272FC68` (keep Sparring Reset on the chosen lower tier), plus any verified spawn/camera overrides and a dev `kBuildId` bump so pre-feature dev clients cannot share a lockstep room.

### Approach B (Rejected): Sideband `lower_tier` Flag (Keep `DAT_8310b710` on Upper ID)
Leave `DAT_8310b710` on `0x0E`/`0x0F`/`0x10` during Stage Select, drive `sub_8252C2A8(lower_id)` locally, and swap to `0x16`/`0x1D`/`0x1E` only when leaving Stage Select.
- **Why rejected:** Breaks live online Stage Select visibility—opponents and spectators in an online room never see the picker toggle Up/Down or preview the lower arena until the match loads, unless a custom sideband wire message is added. Still requires the exact same preview-camera, spawn, and Sparring Reset handling.

---

## 4. Constraints & Calls Made

- **Server & Wire Protocol:** Zero changes to `d4ro` Go server or `rpo_wire`. All 3 lower-tier IDs (`0x16`, `0x1D`, `0x1E`) are native `< 0x33` stage IDs that fit in the low 7 bits of `DAT_833fc06e` / `DAT_833fdb32` (and none of the 3 stages use bit 7 `DAT_831a4f02` Hazard Off, since `0x82C32AF8` byte `+2` is `0` for `0x0E`, `0x0F`, `0x10`).
- **Dev `kBuildId` Bump (our call):** Bump dev/test `kBuildId` in `src/retail/rpo_config.h` unconditionally from `"m1-dev4"` to `"m1-dev5"` (and update host/tool test pins referencing `"m1-dev4"`). Because DOA ONLINE Shared Select runs `sub_82538A88` in lockstep across both fighters and `sub_82537458` normalizes lower-tier cursors on re-entry, mixing a new dev build with an unpatched `"m1-dev4"` build in the same room would desync Stage Select even without spawn overrides. Release builds already isolate by `DOA4_NETPLAY_VERSION`.
- **Legacy Netplay Gating (our call):** Gate all hooks on `!doa4::np::Online()` (matching Random Costume Slot in `src/doa4_suits_hooks.cpp:332`). This leaves legacy `0.3.8` direct-netplay match processes untouched while allowing offline play, DOA ONLINE rooms (`doa4::np::Online() == false`), and `DOA4_NP=record` / `tools/np_run.py` automated offline test scripts.
- **Offline B-Backout Behavior (our call):** Normalizing `DAT_8310b710` in `sub_825379D0` resets to the parent upper tier both after a match ("Change Stage" / "Character Select") and when backing out with B to Character Select and re-entering Stage Select—consistent with how moving Left/Right resets to upper tier.
- **Existing Hook Integration:** `sub_82537458` is already hooked in `src/doa4_suits_hooks.cpp` (for DOA ONLINE Tag-all-stages opening). Rather than adding a duplicate `REX_HOOK_RAW(sub_82537458)`, normalize `ctx.r3` at the top of the existing hook via `doa4::stage_tiers::NormalizeForStageList`. All other target functions (`sub_825379D0`, `sub_82538A88`, `sub_82538438`, `sub_825382A8`, `sub_8272FC68`, and optionally `sub_8231F140` / `sub_823E20E0`) have zero existing hooks.
- **Sound Banks Already Verified (`0x82C5D8F0`):**
  - `0x0E` and `0x16` both map to `(774, 775)`
  - `0x0F` and `0x1D` both map to `(776, 777)`
  - `0x10` and `0x1E` both map to `(778, 779)`
  So `sub_82401268` loads the exact stage audio bank directly when starting on `0x16`, `0x1D`, or `0x1E`.
- **Spectator Relay Already Compatible (`sub_823EB618` / `sub_823EB758`):**
  - `0x82C59D9C[stage]` is `-2` (`0xFE`) for `0x16`, `0x1D`, and `0x1E`.
  - Host `sub_823EB618` sets bit 0 = `1`; spectator `sub_823EB758` sees bit 0 = `1` and `bVar10 == 0xFE`, keeping `bVar9 == bVar4` (no spurious slot flip).
  - `sub_823E8AF8` sets `DAT_830ad0bd = lower_id` and `DAT_830ad0be = -1` (since `0x82C59D9C[lower_id] < 0`), so only the lower-tier stage loads into the active slot.
- **Determinism:** Any spawn-coordinate override for `0x16` or `0x1E` must be purely deterministic from the stage ID and preserve the exact RNG draw count of `sub_823E2188` (hook `sub_823E20E0`, after `sub_823E2188` has already drawn from `rng_FightGenrand`).
- **Host-Tested Pure Core:** All stage-pair mapping, toggle logic, parent lookup, role-based badge selection, layout geometry, and optional spawn/camera table lookups live in pure standard-library C++ (`src/doa4_stage_tiers.h/.cpp`, no `rex/` headers), covered by Windows (`tests/host/run_stage_tiers_test.bat`) and POSIX (`tests/host/posix_manifest.txt`) host tests.
- **Repository Hygiene:** No game bytes copied into the repository.

---

## 5. Detailed Design

### 5.1 Pure Core Module (`src/doa4_stage_tiers.h`, `src/doa4_stage_tiers.cpp`)

Pure standard-library C++ (no `rex/` or platform headers), compiled into both the game and host test targets:

1. **Tier Pair Registry (`kStageTierPairs`):**
   ```cpp
   struct StageTierPair {
     uint8_t upper_id;
     uint8_t lower_id;
     const char16_t* picker_upper;     // shown to local picker when on upper tier
     const char16_t* picker_lower;     // shown to local picker when on lower tier
     const char16_t* opponent_lower;   // shown to Shared Select watching opponent (banner visible below)
     const char16_t* spectator_lower;  // shown to spectators / Mode-3 Host (no stage banner visible)
   };

   inline constexpr std::array<StageTierPair, 3> kStageTierPairs = {{
       {0x0Eu, 0x16u, u"UP/DOWN  UPPER: MARKET",  u"UP/DOWN  LOWER: BEACH",     u"LOWER: BEACH",     u"SEASIDE MARKET - BEACH"},
       {0x0Fu, 0x1Du, u"UP/DOWN  UPPER: HIDEOUT", u"UP/DOWN  LOWER: COURTYARD", u"LOWER: COURTYARD", u"NINJA HIDEOUT - LOWER"},
       {0x10u, 0x1Eu, u"UP/DOWN  UPPER: TEMPLE",  u"UP/DOWN  LOWER: BASEMENT",  u"LOWER: BASEMENT",  u"TEMPLE - BASEMENT"},
   }};
   ```
   *(Exact wording is a minor builder call; keep labels concise so they fit cleanly in the compact native pill without clipping.)*

2. **Viewer Role & Pure Lookup Helpers:**
   ```cpp
   enum class SelectViewerRole : uint8_t {
     kPicker = 0,         // offline picker, online Shared Select active picker, or online Mode-3 picker
     kSharedOpponent = 1, // online Shared Select non-picking fighter (DAT_8310b720 == 0, XUID != picker)
     kSpectator = 2,      // online spectator or Mode-3 Host (DAT_8310b720 != 0, no stage banner)
   };

   struct TierBadge {
     const char16_t* text;
     bool highlighted;  // true on lower tier, false (subtle) on upper tier picker hint
   };
   ```
   - `std::optional<uint8_t> ToggleStageTier(uint8_t stage_id)`: maps `0x0E↔0x16`, `0x0F↔0x1D`, `0x10↔0x1E`; returns `std::nullopt` for all other IDs (including `0xFF` Random).
   - `std::optional<uint8_t> ParentUpperStage(uint8_t stage_id)`: returns `0x0E`/`0x0F`/`0x10` for `0x16`/`0x1D`/`0x1E`; `std::nullopt` otherwise.
   - `uint32_t NormalizeForStageList(uint32_t stage_id)`: if `stage_id < 0x100u` and `ParentUpperStage(uint8_t(stage_id))` has a value, returns that parent upper ID; otherwise returns `stage_id` unchanged (preserving `0xFFFFFFFF` and `0xFF` untouched). Used by `sub_82537458` (online/initial cursor restore), `sub_825379D0` (offline Stage Select re-entry), and `sub_82538438` (stage banner lookup).
   - `bool IsLowerTierStage(uint8_t stage_id)`: true iff `stage_id` is in `{0x16, 0x1D, 0x1E}`.
   - `bool HasAlternateTier(uint8_t stage_id)`: true iff `stage_id` is in `{0x0E, 0x16, 0x0F, 0x1D, 0x10, 0x1E}`.
   - `std::optional<TierBadge> BadgeForStage(uint8_t stage_id, SelectViewerRole role)`:
     - `kPicker` + `HasAlternateTier(stage_id)`: returns `{picker_upper, false}` on upper tier, `{picker_lower, true}` on lower tier.
     - `kSharedOpponent` + `IsLowerTierStage(stage_id)`: returns `{opponent_lower, true}` (compact pill above the visible native stage banner, no misleading `UP/DOWN` prompt).
     - `kSpectator` + `IsLowerTierStage(stage_id)`: returns `{spectator_lower, true}` (includes stage name since spectators don't see the banner).
     - Otherwise `std::nullopt`.
   - `bool ShouldKeepLowerTierOnSparringReset(uint8_t match_start_stage, uint8_t active_stage)`: returns `IsLowerTierStage(match_start_stage) && active_stage == match_start_stage` (keeps Reset on lower tier for lower-tier starts, while leaving retail upper-tier → drop → Reset-to-upper behavior completely intact).

3. **Pure Layout Spec (`TierBadgeLayout`) & Geometry Invariants:**
   - In 1280×720 virtual UI space (`sub_823BF868(1280, 720)`):
     - Native Stage Select stage-name banner sprite (`0x82C78258`, via `0x82C78EB8`) is drawn at `(x=443, y=472)` and carousel arrows (`0x82C77E40`/`0x82C77E64`) at `y=528`.
     - Place the compact native DOA4 pill centered horizontally above the stage banner:
       - `cx = 640`, `cy = 432`, `w = 340`, `h = 44`, `text_scale = 0.64f` (verified in-game with screenshots; host test checks `sub_823DF010`'s 12 px 9-slice border clearance and non-overlap with `y >= 472`).

4. **Pure Spawn & Preview-Camera Tables (Populated After In-Game Verification):**
   - `struct StageSpawn { float x, z, yaw, dist; };`
   - `std::optional<StageSpawn> CustomLowerTierSpawn(uint8_t stage_id)`: starts empty (`std::nullopt`) unless in-game verification finds `(0, 0)` on `0x16` or `0x1E` is off-arena, clipped, or poorly oriented.
   - `std::optional<int16_t> CustomLowerTierPreviewCamera(uint8_t stage_id)`: starts empty (`std::nullopt`) unless in-game verification finds DOA4's fallback preview camera `303` clips or poorly frames `0x16`, `0x1D`, or `0x1E`.

---

### 5.2 Guest Hooks (`src/doa4_stage_tiers_hooks.cpp` + 1-line call in `src/doa4_suits_hooks.cpp`)

Every hook checks `!doa4::np::Online()` before taking effect.

Verified guest addresses (from `re/decomp` and `doa4.bin`):
- `0x8310B710` (`u32 BE`): active selected stage ID on Stage Select (`0xFF` = Random).
- `0x8310B714` (`s32 BE`): picking pad/side index (`0..3`, or `-1` = any connected pad).
- `0x8310B718` (`s32 BE`): current carousel cursor index.
- `0x8310B720` (`u32 BE`): `0` = Stage Select active (local picker offline, BOTH fighters in online Shared Select, or Mode-3 picker), `!= 0` = spectator or Mode-3 Host.
- `0x8310B728` (`u32 BE` ptr) / `0x8310B72C` (`s32 BE` count = `17`): Stage Select table (`0x82C32AF8`, stride `0x10`, byte `+0` = stage ID, `u32 BE +0x0C` = status `3` enabled / `0` hidden).
- `0x8310B784` (`u32 BE`): `!= 0` when in online select.
- `0x8310B63C` (`u32 BE`): Stage Select exit reason (`0x10` back, `0x20` confirmed).
- `0x830B8C84` (`u8[4]`): pad connected flags (`1` = connected).
- `0x82E76354` (stride `8`, byte `+0`): pad index → input slot (`0..3`).
- `0x830366E8` (stride `0x2C`, `u32 BE`): per-slot rising-edge button word (D-pad Up `0x1`, D-pad Down `0x2`, Left-Stick Up `0x10000`, Left-Stick Down `0x20000`).
- `0x82E6EC10` (`u32 BE` ptr): online manager pointer; `*(u64 BE*)(mgr + 0x10F0)` = local player XUID.
- `0x833FBFA2` (`u32 BE`, split as two `u16` in Ghidra) / `0x833FBFA6` (stride `0xC`, `u64 BE`): room roster count and member XUIDs (indexed by `sub_8253EB40(DAT_8310b714)`).
- `0x82FCC96E` (`u8`): chosen match stage ID (written at match setup before any in-match tier drop).
- `0x83035CC4` (`u8[2]`): stage IDs loaded in stage slots 0 and 1.
- `0x82FCC967` (`u8`): active stage slot index (`0` or `1`).
- `0x830ADCDF` (stride `0xC`, `s8`): loaded stage resource state per slot (`-1` = unloaded).

Hooks:

1. **Stage Select Table Init Normalization (1-line call inside existing `REX_HOOK_RAW(sub_82537458)` in `src/doa4_suits_hooks.cpp`):**
   - At the very top of `sub_82537458` (guarded by `!doa4::np::Online()`, before any early return):
     ```cpp
     if (!doa4::np::Online()) {
       ctx.r3.u64 = doa4::stage_tiers::NormalizeForStageList(ctx.r3.u32);
     }
     ```
   - Ensures online/initial Stage Select entry with a saved lower-tier ID (`0x16`/`0x1D`/`0x1E`) lands on its parent stage (`0x0E`/`0x0F`/`0x10`) instead of resetting to `0x14`.

2. **Stage Select Screen Entry Normalization (`REX_HOOK_RAW(sub_825379D0)`):**
   - Before calling `__imp__sub_825379D0(ctx, base)` (guarded by `!doa4::np::Online()`):
     - Read `cur = Be32(base, 0x8310B710)`.
     - If `NormalizeForStageList(cur) != cur`, write `StoreBe32(base, 0x8310B710, NormalizeForStageList(cur))`.
   - Handles offline returns ("Change Stage", "Character Select", or B-backout and re-entry) where DOA4 skips `sub_82537458` and enters `sub_825379D0` directly.

3. **Up/Down Toggle Input (`REX_HOOK_RAW(sub_82538A88)`):**
   - **Important lockstep note:** In DOA ONLINE Shared Select (`DAT_8310b784 != 0 && sub_8253E3C8() != 3`), **both** fighters have `DAT_8310b720 == 0` and execute `sub_82538A88` in lockstep using `DAT_8310b714`'s lockstep pad slot (`0x830366E8 + slot * 0x2C`). Therefore this hook MUST NOT filter by local XUID—running on both peers guarantees both toggle `DAT_8310b710` on the exact same lockstep frame, while `sub_82538E88` broadcasts the change to spectators (`DAT_8310b720 == 1`)!
   - Snapshot `scene_obj = ctx.r3.u32`, `prev_cursor = Be32(base, 0x8310B718)`, and `prev_exit = Be32(base, 0x8310B63C)` before calling `__imp__sub_82538A88(ctx, base)`.
   - After `__imp__sub_82538A88` returns, if `!doa4::np::Online()`, only proceed if ALL of:
     - `Be32(base, 0x8310B720) == 0`
     - `scene_obj` mapped and `Be32(base, scene_obj + 0x28)` is `0` or `1` (active stage select, not exiting)
     - `Be32(base, 0x8310B718) == prev_cursor` (did not scroll Left/Right on this frame)
     - `Be32(base, 0x8310B63C) == prev_exit` (did not confirm or cancel on this frame)
     - `cur_stage = Be32(base, 0x8310B710)` is `< 0x100` and `ToggleStageTier(uint8_t(cur_stage))` has a value `next_stage`.
   - Poll rising-edge Up/Down (`0x1u | 0x2u | 0x10000u | 0x20000u` in `0x830366E8 + slot * 0x2C`) on the active pad(s):
     - If `Be32(base, 0x8310B714) == 0xFFFFFFFFu`: check connected pads `0..3`.
     - Else if `pad < 4` and `base[0x830B8C84 + pad] == 1`: check only `pad`.
   - On rising-edge Up or Down:
     - `StoreBe32(base, 0x8310B710, *next_stage)`
     - Play move SFX (`sub_82543010`, `f1 = 1.0`, `r3 = 9`) inside `SavedContext`
     - Call `sub_82538E88` (`r3 = 0x8310B710`) inside `SavedContext` — loads the live 3D background preview (`sub_8252C2A8`) and, when online (`DAT_8310b784 != 0`), broadcasts `DAT_8310b710` live to spectators / Mode-3 Hosts via `sub_8243DAD0` + `sub_8243DBC0`.

4. **Stage Select Banner Fix + Role-Aware Native Tier Badge (`REX_HOOK_RAW(sub_82538438)`):**
   - If `doa4::np::Online()`, call `__imp__sub_82538438` directly.
   - Read `raw_stage = Be32(base, 0x8310B710)`.
   - If `NormalizeForStageList(raw_stage) != raw_stage`, temporarily write `NormalizeForStageList(raw_stage)` into `0x8310B710` around `__imp__sub_82538438(ctx, base)` and immediately restore `raw_stage` afterward so the native stage-name banner sprite matches Seaside Market / Ninja Hideout / Temple on the Mountain instead of falling back to Tritower Heliport.
   - Determine `SelectViewerRole`:
     - If `Be32(base, 0x8310B720) != 0`: `kSpectator`.
     - Else if `Be32(base, 0x8310B784) != 0` and `sub_8253E3C8() != 3` (online Shared Select): compare picker roster XUID (`sub_8253EB40(DAT_8310b714)` into `0x833FBFA6 + idx * 0xC`, bounds-checked against roster count `0x833FBFA2`) against local XUID `*(u64 BE*)(*(u32 BE*)(0x82E6EC10) + 0x10F0)` (exact check from `82537E28.c:44-56`) → `kPicker` if equal, else `kSharedOpponent`.
     - Else: `kPicker`.
   - Query `BadgeForStage(uint8_t(raw_stage), role)`. If present, draw the native DOA4 pill (`sub_823DF010` + `sub_823BB568` in 1280×720 virtual space via `sub_823BF868`, saving/restoring `kUiScaleX/Y` and `kScreenWidth/Height` inside `SavedContext`).

5. **Explicit Pass-Through Guard in `stage_PickRandomStage` (`REX_HOOK_RAW(sub_825382A8)`):**
   - If `!doa4::np::Online()`, and `DAT_8310b710` is a lower-tier stage (`0x16`/`0x1D`/`0x1E`), and not the online Mode 2 early-return (`DAT_8310b784 != 0 && sub_8253E3C8() == 2`):
     - Verify `DAT_8310b728` (`DAT_8310b72c` entries) contains `ParentUpperStage(raw_stage)` with status `*(u32 BE*)(entry + 0x0C) == 3`.
     - If enabled, return `ctx.r3.u64 = raw_stage` directly without running the random loop or depending on entry 0's status.
   - When `DAT_8310b710 == 0xFF` (Random) or any normal stage, call `__imp__sub_825382A8` untouched — Random Stage is 100% unchanged.

6. **Sparring Reset Lower-Tier Preservation (`REX_HOOK_RAW(sub_8272FC68)`):**
   - In retail DOA4 (`8272FC68.c:40-43`), Sparring Reset flips `DAT_82fcc967 ^= 1` whenever `0x82C59D9C[active] == -2` AND the alternate stage slot is still loaded (`base[0x830ADCDF + (slot ^ 1) * 0xC] != -1`). Because Stage Select preview left the upper tier resident in the alternate slot, Reset would otherwise teleport the player back up to the upper tier.
   - If `!doa4::np::Online()` and `slot = base[0x82FCC967]` (`< 2`) and `ShouldKeepLowerTierOnSparringReset(base[0x82FCC96E], base[0x83035CC4 + slot])`:
     - Save `saved = base[0x830ADCDF + (slot ^ 1) * 0xC]`, write `0xFF` (`-1`), call `__imp__sub_8272FC68(ctx, base)`, and restore `saved`.
   - Leaves retail upper-tier → drop → Reset-to-upper behavior 100% intact (because `base[0x82FCC96E]` is the upper ID in that case).

7. **Spawn Override Hook (Conditional on In-Game Verification of `0x16` and `0x1E`):**
   - `sub_823E20E0` (`fight_PlaceFightersAtStart(float* pos)`): receives a pointer to 4 floats `{center_x, center_z, yaw_unused, spacing}`.
   - If in-game testing shows `(0.0, 0.0, 0.0, 2.0)` on `0x16` or `0x1E` places fighters off-arena, inside geometry, or awkwardly positioned: hook `sub_823E20E0` (after `sub_823E2188` has already done its normal RNG draw, preserving RNG parity!), check active stage `base[0x83035CC4 + base[0x82FCC967]]`, and when `CustomLowerTierSpawn(stage)` is present, pass a persistent guest-heap 16-byte `{x, z, yaw, dist}` struct in `ctx.r3`.

8. **Preview Camera Override Hook (Conditional on In-Game Verification of `0x16`, `0x1D`, `0x1E`):**
   - During Stage Select preview, `sub_8252C428` calls `sub_8231F140(stage_id, 0)` which returns a camera ID (`303` fallback when `0x82E38718[stage_id].cnt == 0`).
   - If in-game testing shows default camera `303` poorly frames any of `0x16`, `0x1D`, or `0x1E`, hook `sub_8231F140` (or `sub_8252C428` camera setup) to supply a verified preview camera for that lower-tier stage.

---

## 6. What's Left to the Builder

- Exact pill text wording, colors, and fine-tuned pixel coordinates within the clear region above the Stage Select banner (`y < 472`), verified visually via in-game screenshots.
- In-game verification of all 3 lower-tier previews (`0x16`, `0x1D`, `0x1E`) and round-start spawns (`0x16`, `0x1D`, `0x1E`) in Single, Tag (with `doa4_tag_all_stages`), Sparring (including Reset on both lower-tier starts and retail upper-tier→drop resets), Versus (including Fight Again and Change Stage / B-backout re-entry), and a 2-client DOA ONLINE room test (Shared Select lockstep toggle + watching-opponent read-only badge + spectator preview/badge + match start + zero desync/audio loss), plus deciding whether spawn or preview-camera overrides are needed based on what actually renders in-game.
- Wiring `src/doa4_stage_tiers.cpp` and `src/doa4_stage_tiers_hooks.cpp` into `CMakeLists.txt`, adding `tests/host/stage_tiers_host_test.cpp` + `run_stage_tiers_test.bat` + `tests/host/posix_manifest.txt`, and updating `"m1-dev4"` → `"m1-dev5"` in `src/retail/rpo_config.h` and its test pins.

---

## 7. Verification Plan (High-Level)

1. **Host unit tests (`stage_tiers_host_test.cpp`, Windows + POSIX):**
   - Exhaustive check over all 256 byte values (`0x00..0xFF`) for `ToggleStageTier`, `ParentUpperStage`, `NormalizeForStageList`, `IsLowerTierStage`, `HasAlternateTier`, `BadgeForStage` (all 3 `SelectViewerRole` values), and `ShouldKeepLowerTierOnSparringReset`.
   - Confirm `0xFF` (Random) and all non-tier stages return `std::nullopt` / unchanged.
   - Confirm `0xFFFFFFFF` sentinel passes through `NormalizeForStageList` unchanged.
   - Pill geometry clearance assertions (`12 px` 9-slice border clearance and non-overlap with Stage Select banner at `y = 472`).
   - Existing `ta_tag_all`, `suits`, `rpo_client`, `rp_switch`, and `test_np_tools.py` suites stay green (including `"m1-dev5"` pins).
2. **In-game offline verification (screenshots + logs):**
   - Versus Single: Up/Down toggles on Seaside Market, Ninja Hideout, and Temple on the Mountain; live 3D background updates; stage banner stays on the right stage name; tier pill renders cleanly; moving Left/Right resets to Upper; Random Stage never rolls lower tiers; Fight Again stays on lower tier; Change Stage / B-backout re-entry restores parent stage on Upper.
   - Versus Tag (with `doa4_tag_all_stages` on): same check + Tag-in works cleanly with no softlock or audio loss.
   - Sparring: start on each lower tier, verify spawns/ground/camera/audio, press Reset and verify it stays on the same lower tier; also verify starting on an upper tier, dropping to lower, and pressing Reset still returns to the upper tier as in retail.
3. **In-game online verification (local `d4ro` 2-client pair):**
   - Shared Select: picker toggles Up/Down → verify both clients stay in lockstep, opponent sees live 3D lower-tier preview + read-only `LOWER: ...` badge (no `UP/DOWN` prompt), and match loads cleanly on `0x16`, `0x1D`, and `0x1E` with identical spawns, zero desync, and working audio.
   - Returning to Stage Select after a lower-tier online match restores the parent stage cleanly on both clients.
