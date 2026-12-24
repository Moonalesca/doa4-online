# Offline Easy Mode Design (`doa4-recomp`)

**Date:** 2026-12-10  
**Scope:** Small self-contained feature module + runtime hooks + host unit tests

## Intent & Why
Dead or Alive 4's retail release only exposes *Normal*, *Hard*, and *Very Hard*, and *Normal* is notoriously punishing for fighting-game newcomers (fast reaction timers, relentless counter-holds, full-length follow-up strings, and steep late-Story spikes). Adding a genuinely beginner-friendly **Easy** difficulty selectable directly inside the game's offline settings menus lets new players enjoy Story, Time Attack, Survival, Team Battle, and Versus—and progress naturally through Story/Time Attack unlocks—without altering Normal, Hard, Very Hard, or online play.

## Goals
- Expose DOA4's dormant difficulty slot `0` (**Easy**) in all five offline *Options → Game Settings* screens (Story, Time Attack, Survival, Team Battle, Versus), using the game's existing localized strings across all 8 languages.
- Replace Easy's aliased AI behavior table pointer (`0x82E406BC[0]`, which currently points to Normal's `0x82E40AD0`) with a dedicated, much gentler 10-row × 33-byte beginner AI behavior table in a persistent guest buffer.
- Soften Easy's per-mode AI level progression (`g_fight_AiDifficulty`, range `0..7`) across Story, Time Attack, Survival, Team Battle, and Versus so late fights ramp mildly (`0 → 2`) instead of jumping to mid-Normal levels.
- Allow Story and Time Attack character unlocks, costume unlocks, and clear flags (`storyClearedNormal`, `timeAttackClearedNormal`) when cleared on offline Easy.

## Non-Goals & Anti-Goals
- **Non-goal:** Do not add Easy to online lobbies or touch online stats/matchmaking.
- **Non-goal:** Do not change Normal (`1`), Hard (`2`), or Very Hard (`3`) behavior, tables, or unlock rules.
- **Anti-goal:** Do not turn Easy into a frozen training dummy; the CPU should still move, attack, and play like DOA4, just with forgiving pauses, rare/imperfect holds, shorter combos, and slower adaptation.
- **Anti-goal:** Do not introduce fiber-yield hazards or corrupt profile saves (`ups.dat` validation at `sub_82305CA0` already accepts `0..3` for all five difficulty fields).

## Constraints
- All patched static tables (`0x82C34BC0`, `0x82E406BC`, `0x82C64E48`, `0x82C64EA8`, `0x82C65038`) live in guest `.data` (`0x82C00000..0x835AFFFF`), which is writable, and must be applied at `OnPostLoadXexImage` before guest code runs.
- Unlock hook spoofing must never span `sub_82407FB8`'s fiber-yield loop (`xapi_SwitchToFiberContext_thunk`).
- Existing save files and vanilla difficulty presets (`1, 2, 3`) must remain 100% compatible.

## Approaches Considered
1. **Approach A — Built-in always-on `doa4_easy_mode` module (Chosen):** Mirrors `doa4_jannlee_taunt`: installs menu/table patches + a persistent guest buffer for the custom Easy AI table at startup, plus lightweight hooks in `doa4_app_hooks.cpp` for unlocks and Team Battle level clamping. Cleanest user experience, directly matches native difficulty selection, and avoids toggle/save-state edge cases.
2. **Approach B — Esc-menu *Extras* toggle:** Gates Easy behind a cvar in `doa4_tweaks.cpp`. Rejected because it adds toggle plumbing and creates a stuck-setting edge case if a player saves a profile on Easy and later disables the toggle.
3. **Pure static data patch (dropped):** Cannot enable Story/Time Attack unlocks on Easy (compiled logic checks in `sub_82407FB8` / `sub_82408198` / `sub_824083F0` / `sub_824086D0`) and cannot give Easy its own AI table without a guest buffer because `0x82E406BC[0]` aliases Normal's `0x82E40AD0`.

## Design

### 1. Menu Unlock & Save Compatibility
- Write `0x82C34BC0[0] = 0x01` (changing `{0, 1, 1, 1}` to `{1, 1, 1, 1}`).
- All five offline *Options → Game Settings* step functions (`sub_8251D8F0`, `sub_8251DA10`, `sub_8251DCA8`, `sub_8251DED0`, `sub_8251E018`) pass `count = 4, enabled = 0x82C34BC0` to `ui_StepMenuCursorSkipDisabled`.
- Localized `"Easy"` strings at `0x821ED200` (JP/EN/FR/DE/IT/ES/ZH/KO) and save validator `sub_82305CA0` (`< 4` on all five difficulty fields) require no changes.

### 2. Custom Beginner AI Behavior Table (`0x82E406BC[0]`)
- Allocate a persistent guest buffer (`0x200` bytes via `memory->SystemHeapAlloc`) at `OnPostLoadXexImage`, write a 10-row × 33-byte (`0x21`) table (`330` bytes), and store its guest address (big-endian `u32`) at `0x82E406BC`.
- Because modes index rows `0..9` (Story/Time Attack/Team Battle use rows `2..9`, Tag Time Attack `5..9`, Survival `0..9`), **all 10 rows stay beginner-friendly** with only a mild ramp from row 0 to row 9:
  - **Action & recovery breathing room (`+0x00..+0x05`):** Neutral decision timer `12..6` frames base + `12..8` jitter (vs Normal `0 + 3..2`); post-hit wait `16..10` + `8..6` jitter (vs Normal `8..5 + 4..3`); chain follow-up delay `26..16` + `12..8` jitter (vs Normal `20..2 + 10..3`).
  - **Rare, imperfect Holds/Counters (`+0x12..+0x16`):** Guess-counter arm chance `0x0C..0x24` (~5–14%, vs Normal `0x45..0xD9`); seen-counter arm chance `0x08..0x1E` (~3–12%, vs Normal `0x1F..0xFF`); exact-type match chance `0x48..0x78` (~28–47%, vs Normal `0xFF` = 100%) so the CPU frequently guesses the wrong hold level.
  - **Shorter strings & gentler defense (`+0x06..+0x11`, `+0x17..+0x1D`):** Chain follow-up chance `+0x0D` lowered to `0x58..0x88` (vs `0xFF`); jittered follow-up `+0x0E` lowered to `0x40..0x68` (vs `0xD0..0xFF`); reaction/guard chance `+0x0B` lowered to `0x18..0x30` (vs `0x40..0x80`); pattern-learning `+0x09/+0x0A` lowered (`0x30..0x48` / `0x08..0x10`); approach/range/wakeup-tech/stagger-escape rates scaled down so beginners can land hits and combos reliably.
  - **Signed weight deltas (`+0x1E..+0x20`):** Kept matching retail signed deltas (`0xF6, 0xF6, 0xFE`).

### 3. Per-Mode AI Level Curves (`diff == 0` only)
- **Story & Time Attack (`0x82C64E48[0..10]`):** Replace `[0,0,0,0,1,1,4,4,4,4,4]` with `[0,0,0,0,0,1,1,1,2,2,2]` so late bouts (including Alpha-152) stay below level 3 (avoiding higher-level AI gates and keeping AI defence-reaction tables `0x821FB1F4/1FC/204` gentle).
- **Survival (`0x82C64EA8[0..99]`):** Cap Easy's 100-bout table to `0..2` (gentle repeating waves `0..1` early, `0..2` mid/late, instead of reaching `3`).
- **Versus (`0x82C65038[1..2]`):** Replace `{level=2, row_idx=1}` with `{level=0, row_idx=0}` so VS CPU on Easy starts at the gentlest level and behavior row.
- **Team Battle (`sub_823F6678` hook):** After `__imp__sub_823F6678` runs, if `g_net_OnlineFlag == 0` and `g_fight_MatchRuleOpponentAiSet == 0`, clamp `g_fight_AiDifficulty` (`0x83035CC3`) to `min(round / 2, 2)` (this also shields Easy Team Battle from any table-offset quirk in `sub_823F6678`).

### 4. Story & Time Attack Unlocks on Offline Easy
- **`sub_82407FB8` (`ach_QueueFightResultAchievements`) hook:** Before calling `__imp__sub_82407FB8`, when `param_1 == 1` (cleared), `g_net_OnlineFlag == 0`, and `g_fight_MatchRuleOpponentAiSet == 0`, record `storyClearedNormal[profileIdx] = 1` (mode 3) or `timeAttackClearedNormal[profileIdx] = 1` (mode 4) directly into the active profile (`*0x83035CC8`) using `0x82C59FF8[DAT_830ACFCD]`. Never mutates live difficulty across the function's fiber-yield loop.
- **`sub_82408198` (`ach_CheckFightModeCostumeUnlock`) hook:** Synchronous, no fiber yields. When `g_net_OnlineFlag == 0` and `g_fight_MatchRuleOpponentAiSet == 0`, temporarily raise `g_fight_MatchRuleOpponentAiSet` (`0 → 1`) and the corresponding profile difficulty byte (`storyDifficulty` or `timeAttackDifficulty`, `0 → 1`) for the duration of `__imp__sub_82408198`, then restore both immediately. All other rule checks (time limit, life gauge, rounds) stay intact.
- **`sub_824083F0` (`unlock_CheckClearUnlocksAfterFight`) hook:** Synchronous, no fiber yields. When `g_net_OnlineFlag == 0` and `g_fight_MatchRuleOpponentAiSet == 0`, temporarily raise `g_fight_MatchRuleOpponentAiSet` (`0 → 1`) across `__imp__sub_824083F0` (covering all 4 `unlock_CharacterIfStoryClearedWith` calls and the Tengu check), then restore it immediately.

### 5. Files & Testing
- New module: `src/doa4_easy_mode.h`, `src/doa4_easy_mode.cpp` (pure guest-memory helpers testable without the Xbox runtime, matching `doa4_jannlee_taunt`).
- Integration: `src/dead_or_alive_4_app.h` (`SetUpEasyMode()` in `OnPostLoadXexImage`), `src/doa4_app_hooks.cpp` (the 4 `REX_HOOK_RAW` hooks), `CMakeLists.txt`.
- Host unit test: `tests/host/easy_mode_host_test.cpp` + `tests/host/run_easy_mode_test.bat` verifying menu-enable patch, Easy AI table contents/bounds & pointer redirection, Normal/Hard/Very Hard untouched, per-mode level curves, Team Battle clamp helper, and Story/Time Attack unlock helpers (including online guard & fiber-safe restoration).
- Left to the builder: compiling both the host unit test and the full `doa4-recomp` binary and verifying clean builds.
