# Start-Up Outdated Import Notice Design

**Date:** 2027-01-01
**Branch:** `feat/import-update-notice` (worktree off `native-renderer`)

## Intent & Why

Players who update the game build often keep older imported costumes or stages on disk without realizing newer converter/importer fixes are available until they open `Esc -> Extras`. Showing a local startup notice on the title screen—mirroring the existing `"Update available: <a.b.c>"` notice—surfaces outdated imports immediately while keeping gameplay and online sessions untouched.

## Goals, Non-Goals & Anti-Goals

- **Goals:**
  - Detect already-imported costumes and stages that are older than the running build's converter/importer versions.
  - Display a concise notice on the title screen while `PRESS START` is drawn, sharing the title notice band cleanly with `"Update available: <a.b.c>"` when both are active.
  - Give players an independent startup toggle (`doa4_import_update_notice`, default `true`) that remains available under RecompLauncher.
- **Non-goals:**
  - No network calls, no background downloads, no automatic re-importing.
  - No nagging for content the player has never imported (e.g., DOA2U costumes without stages, or DOAX2 swimsuits without accessories).
- **Anti-goals:**
  - Clipping into `PRESS START` or the copyright line at any resolution/DPI when both notices appear together.
  - Disagreeing with the `Esc -> Extras` re-import checks or nagging after a finished import is already waiting for restart.
  - Triggering during session relaunches, match/replay processes, or vanilla mode.

## Approaches Considered

- **Approach A (Selected): Shared title-screen notice band (`PRESS START` to copyright).** When only one notice is active, it renders at the exact existing single-line size. When both a game update and outdated imports are active, both lines render centered in the same box and shrink together only if needed to fit the band.
- **Approach B (Rejected): Separate banner elsewhere on the title screen.** Adds extra visual clutter when both notices are up.
- **Approach C (Rejected): Single-line priority hiding import notices behind game updates.** Hides actionable local re-import info whenever a player defers an app update or runs under RecompLauncher.

## Design

### Copy & Layout
- Single-line format (no `(Esc -> Extras)` suffix):
  - Prefix: `"Re-import available: "`
  - Items in order, joined by `", "`:
    1. DOAX2: `"DOAX2 swimsuits"` if swimsuits are outdated (covers accessories too); else `"DOAX2 accessories"` only if swimsuits are not outdated and an existing `doax2_accessories/manifest.txt` has an older converter word.
    2. DOA2U: `"DOA2U costumes & stages"` if both are outdated; else `"DOA2U costumes"` or `"DOA2U stages"`.
    3. DOA3: `"DOA3 costumes"` if outdated.
  - Examples:
    - `"Re-import available: DOAX2 swimsuits, DOA2U stages"`
    - `"Re-import available: DOAX2 swimsuits, DOA2U costumes & stages, DOA3 costumes"`
- When both `Update available: <x.y.z>` and `Re-import available: ...` are shown, both render centered in `##doa4_update_notice`. `display::NoticeLayoutFor` gains line-count and line-spacing parameters (defaulting to 1 line for exact backwards compatibility) and scales font, padding, and inter-line gap together if needed to stay inside `[kNoticeBandTop + kNoticeMargin, kNoticeBandBottom - kNoticeMargin]`, plus horizontal width fitting on narrow windows.

### Detection Rules (Local, Matching Extras)
- **DOAX2 swimsuits:** `suits_status_.converter` is non-empty and `!= suitconv::kConverterWord`, and no finished DOAX2 import is waiting (`suits_swap_problem_` empty and `!suits_flow_->restart_needed()`).
- **DOAX2 accessories:** `<user_data>/doax2_accessories/manifest.txt` exists, parses `doax2-accessories 1` + `converter <word>`, and `<word> != suitconv::kConverterWord` (and `!suits_waiting`).
- **DOA2U costumes (Windows/Linux only):** `doa2u_import::ReadSection` reports non-empty `reimport_note` (already skips when a finished costume import waits).
- **DOA2U stages (Windows/Linux only):** `doa2u_import::ReadSection` reports `Section::Stages::kOlder` or `Section::Stages::kIncomplete` with `!section.stages_wait` (ignores `kNone`, `kFine`, and custom stages).
- **DOA3 costumes (Windows/Linux only):** `doa3_import::ReimportNote` is non-empty and no finished DOA3 import waits (`!FindInUse(doa3_import::kSwapGame, user_data).waits` and not `kReady` in this run).

### Lifecycle, Gating & Settings
- Shares `update_notice::TitleWatch` (visible while `PRESS START` is drawn, hidden in attract, latched off after Start/A confirmation).
- Active on all platforms (Windows, Linux, macOS—macOS checks DOAX2 only), including under RecompLauncher and dev builds.
- Suppressed when `doa4_import_update_notice` is false, on session relaunches (`SessionRelaunch`), outside interactive lobby processes (`kind_ != kLobby` or `session_.has_value()`), or in vanilla mode (`doa4_vanilla_only`).
- Setting: cvar `doa4_import_update_notice` (bool, default `true`), checkbox `"Tell me about outdated costumes/stages at start-up"` under `Esc -> Game -> General -> Start-up`.
- Refreshed on the UI thread if the player completes an import in `Esc -> Extras` while still on the title screen.
- Test seam: `DOA4_TEST_IMPORT_NOTICE` env var (`doax2`, `doax2_acc`, `doa2u_costumes`, `doa2u_stages`, `doa3`, `all`, `none`), inert unless set.

## Left to the Builder
- Exact helper factoring between `doa4_import_notice.h/.cpp` and `dead_or_alive_4_app.h`.
- Host test cases and POSIX manifest registration (`tests/host/posix_manifest.txt`).
