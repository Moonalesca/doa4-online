# Portable-by-Default 0.4.25 & Legacy Folder Merge Design

**Date:** 2026-12-08  
**Branch:** `portable-0425` (branched from `0.4.25` at `defdd3e5`)

## Intent & Why

Make release `0.4.25` a **portable build by default** on Windows and Linux so a player's entire Dead or Alive 4 Online install lives inside `<exe_dir>` (movable across drives/PCs without reconfiguring), while offering upgrading players from earlier releases a safe, one-click option to **move** their spread-out folders (`Documents/dead_or_alive_4` or `~/.local/share/dead_or_alive_4`, and external extracted Xbox 360 game files) into `<exe_dir>` without risking saves, costumes, or DOA ONLINE accounts.

## Goals, Non-Goals & Anti-Goals

- **Goals:**
  - Fresh `0.4.25` installs default to portable folders inside `<exe_dir>`:
    - `<exe_dir>/user/` for `app.user_root` (saves, shader `cache/`, `costumes/`, `swimsuits/`, `colour_costumes/`, DOA ONLINE `rpo/`, `netplay/`, local Time Attack PBs, `update_notice.txt`)
    - `<exe_dir>/game/` as the default ISO extraction target in first-run setup, auto-detected if `<exe_dir>/game/default.xex` exists, and saved as a relative path (`"game"`) when inside `<exe_dir>` so moving the install folder never breaks `doa4_game_files`.
  - Keep **Photos** in the OS default `Pictures/DOA4` folder (unchanged).
  - Upgrading players who already have user data in the legacy OS folder (`Documents/dead_or_alive_4` on Windows, `~/.local/share/dead_or_alive_4` on Linux) or custom `doa4_user_data` / `doa4_game_files` outside `<exe_dir>` are shown a pre-launch **Move into portable folder** prompt before `LaunchTitle()` opens any files.
  - The merge **moves** selected folders (atomic same-drive rename, or staged `<dst>.migrating` verified copy-then-remove across drives with progress bar, cancel, and `default.xex` SHA-1 check for `game/`).
  - Players who choose **Keep current folders** have their legacy `doa4_user_data` path preserved (never orphaned on an empty `user/`), aren't prompted again at startup, and can trigger the merge anytime later via **Esc menu -> Game tab -> Move files into game folder...** (which sets a one-shot flag and restarts into the pre-launch merge screen so no game files are locked).
  - Automatic fallback to the OS legacy folder when `<exe_dir>` is read-only.
- **Non-Goals:**
  - Moving or changing the default **Photos** folder (`Pictures/DOA4` stays default).
  - Moving `game/` or `user/` live while the Xbox 360 title is running (Windows holds open handles on `.afs` archives, costume library files, saves, and shader cache).
  - Merging or prompting under RecompLauncher (`RECOMPLAUNCHER=1`), CLI `--user_data_root`/`--game_data_root`, headless runs, or netplay session relaunches (`DOA4_NP_HANDOFF` / `DOA4_NP_AFTER_SESSION`).
- **Anti-Goals:**
  - Silently booting an existing player onto an empty `<exe_dir>/user` and making them think saves or their DOA ONLINE identity disappeared.
  - Deleting source files before the destination is fully copied, verified, and renamed into place.
  - Allowing a folder to be moved into itself or its own descendant (e.g. when `<exe_dir>` sits inside the old game/user folder).

## Constraints

- `app.user_root` and `app.cache_root` are `kInitOnly` in ReXGlue v0.13 (freeze after `OnConfigure`), so moving `user/` requires one clean relaunch via `np::restart::Relaunch` to rebind the SDK.
- All new host-only cvars (`doa4_portable_prompt_done`, `doa4_portable_merge_pending`) must be registered in `kPortNotCarried[]` in `tests/host/np_handoff_host_test.cpp`.
- New host test `portable` (`tests/host/portable_host_test.cpp` + `tests/host/run_portable_test.bat`) must be pure C++23 (no Windows headers outside `_WIN32` blocks) and registered in `tests/host/posix_manifest.txt` so both Windows CI and Linux CI run it and `tests/tools/test_release_tools.py` passes.
- Existing `gamefiles_host_test`, `setup_flow_host_test`, `np_handoff_host_test`, and `online_view_host_test` must remain passing with zero regressions.

## Approaches Considered

1. **Pre-launch portable detection & merge dialog + Esc menu restart trigger (Selected)**  
   Detects legacy/spread-out folders in `OnConfigure` (keeping the legacy folder active for that boot so nothing is orphaned), shows a dedicated ImGui merge dialog before `LaunchTitle()` opens any saves/AFS/shader-cache handles, moves selected folders atomically or via verified cross-drive staging, updates `dead_or_alive_4.toml`, and relaunches once if `user/` moved. Esc menu -> Game tab offers **Move files into game folder...** which sets `doa4_portable_merge_pending = true` and restarts cleanly into the pre-launch dialog.
2. **In-game live move from Esc menu (Rejected)**  
   Open file handles on Windows (`.afs` archives, costume library `CreateFileW` without write sharing, shader cache, save data) cause `ERROR_SHARING_VIOLATION` when moving `game/` or `user/` while the game is running.
3. **External migration script/tool (Rejected)**  
   Adds friction for players and duplicates Windows/Linux UI, path resolution, and TOML editing logic outside the app.

## Decisions & Architecture

- **Pure module (`src/doa4_portable.{h,cpp}`):**
  - Path/probe helpers: `IsDirWritable`, `DirHasContent`, `IsInsideOrEqual`, `IsSameVolume`, `ResolveSavedPath`, `FormatSavedPath`.
  - Startup decision: `ResolveUserData(UserDataInputs)` decides between CLI, saved `doa4_user_data`, portable `<exe_dir>/user`, or legacy OS folder fallback (protecting upgrading players from empty `<exe_dir>/user`).
  - Merge planner: `PlanMerge(...)` inspects `user_data` and `game_files`, excludes paths already inside `<exe_dir>` or ancestor/descendant collisions, measures file count & total bytes, checks `IsSameVolume` (0 extra space needed on same drive; `bytes + 64 MB` slack across drives), and decides `should_prompt_at_startup`.
  - Verified mover: `MoveFolder(src, dst, verify_xex_sha1, cancel, progress)`:
    - Fast path: `fs::rename(src, dst)` when on the same filesystem.
    - Cross-drive path: copy into `<dst>.migrating` in 4 MB chunks (supporting cancel + progress, preserving regular files and ignoring/safely recreating intra-tree symlinks without following external links), verify file count & per-file byte sizes (plus `default.xex` SHA-1 when `verify_xex_sha1` is set), rename `<dst>.migrating` -> `<dst>`, and only then remove `src` (recording a non-fatal `cleanup_warning` if any leftover file in `src` cannot be removed).
    - Also cleans up any abandoned `<exe_dir>/user.migrating` or `<exe_dir>/game.migrating` at startup.
- **Game files & first-run setup (`src/doa4_gamefiles.{h,cpp}`, `src/doa4_setup_flow.{h,cpp}`, `src/doa4_setup_dialog.cpp`):**
  - `ChooseStartPath` accepts an optional 4th parameter `portable_default` (`<exe_dir>/game`): when CLI and saved `doa4_game_files` are both empty and `<exe_dir>/game/default.xex` exists, auto-selects it.
  - `setup::Effects::default_extract_dir`: when set (writable `<exe_dir>/game`), `Flow::OnImageChecked` uses it as the default ISO extraction target instead of `<iso_dir>/DOA4`.
  - `SaveGameFiles` stores paths inside `<exe_dir>` as relative forward-slash paths (`"game"`).
- **Pre-launch Merge Dialog (`src/doa4_portable_dialog.{h,cpp}`):**
  - ImGui modal matching `SetupDialog`'s layout: displays destination `<exe_dir>`, checkboxes + source/target paths + sizes for `user/` and `game/`, free space check, progress bar + Cancel during move, error/warning display, and **Move into this folder** / **Keep current folders** buttons.
- **App & Menu Integration (`src/doa4_cvars.cpp`, `src/dead_or_alive_4_app.h`, `src/doa4_menu.{h,cpp}`):**
  - Adds `doa4_portable_prompt_done` and `doa4_portable_merge_pending` cvars (classified host-only in `np_handoff_host_test.cpp`).
  - Wires `ResolveUserData`, `PlanMerge`, `PortableDialog`, post-move TOML updates + relaunch (when `user/` moved), and Esc menu -> Game tab **Open folder** (for Saves & user data) + **Move files into game folder...** button (disabled during online sessions or active costume imports).
