# Portable-by-Default 0.4.25 & Legacy Folder Merge Implementation Plan

> **For agentic workers:** REQUIRED SUB-SKILL: Use superpowers:subagent-driven-development (recommended) or superpowers:executing-plans to implement this plan task-by-task. Steps use checkbox (`- [ ]`) syntax for tracking.

**Goal:** Make DOA4 Online `0.4.25` store `user/` and `game/` portably inside `<exe_dir>` by default on Windows and Linux (keeping Photos in OS `Pictures/DOA4`), while offering upgrading players a safe pre-launch move-into-portable-folder dialog and an Esc menu -> Game tab trigger.

**Architecture:** Introduce a pure, SDK-free C++23 module (`src/doa4_portable.{h,cpp}`) covering path resolution, writability/same-volume probes, `ResolveUserData`, `PlanMerge`, verified `MoveFolder` (atomic same-drive rename or `.migrating` staged copy-verify-rename-remove), and stale `.migrating` cleanup. Extend `doa4_gamefiles` and `doa4_setup_flow` for portable `<exe_dir>/game` auto-detection and default ISO extraction. Add a dedicated pre-launch ImGui modal (`src/doa4_portable_dialog.{h,cpp}`) wired into `DeadOrAlive4App` before `LaunchTitle()`, plus `Open folder` and `Move files into game folder...` in the Esc menu's Game tab.

**Tech Stack:** C++23 (`std::filesystem`, `std::thread`, `std::atomic`), ImGui, ReXGlue SDK v0.13 (`REX_PATHS`, `rex::cvar`), host test runners (`clang-cl` on Windows, `clang++-23` via `tools/run_host_tests_posix.py` on WSL Linux), Python release-tool test suite (`tests/tools/test_release_tools.py`).

**Spec:** `docs/superpowers/specs/2026-12-08-portable-default-and-merge-design.md`

## Global Constraints

- **Photos stay in OS default `Pictures/DOA4`:** Do not change `DefaultPhotoDir()` or move photos during merge.
- **`kInitOnly` SDK roots:** `app.user_root` and `app.cache_root` freeze at the end of `OnConfigure`. Upgrading players with legacy user data keep their legacy `user_root` for that boot so nothing is orphaned; moving `user/` in `PortableDialog` updates `dead_or_alive_4.toml` and relaunches cleanly via `np::restart::Relaunch` + `rex::app::RequestShutdown(0)`.
- **No live moves while title is running:** All moves happen in `PortableDialog` before `LaunchTitle()`. Esc menu -> Game tab saves `doa4_portable_merge_pending = true` and restarts into `PortableDialog`.
- **Host-only cvar census:** `doa4_portable_prompt_done` and `doa4_portable_merge_pending` must be listed in `kPortNotCarried[]` in `tests/host/np_handoff_host_test.cpp`.
- **POSIX portability & manifest parity:** `src/doa4_portable.{h,cpp}` and `tests/host/portable_host_test.cpp` must guard any Windows-only headers/APIs inside `#ifdef _WIN32` and avoid unguarded Microsoft-spelled calls (`_<lower>(` or `*_s(`). `tests/host/run_portable_test.bat` must have an exact matching line in `tests/host/posix_manifest.txt` verified by `tools/run_host_tests_posix.py --check-names` and `tests/tools/test_release_tools.py`.
- **Suppressed contexts:** Never prompt during netplay relaunches (`DOA4_NP_HANDOFF`, `DOA4_NP_AFTER_SESSION`), RecompLauncher (`RECOMPLAUNCHER=1`), headless runs, `DOA4_NP` / `DOA4_SETUP_TEST` runs, CLI `--user_data_root` / `--game_data_root` overrides, or when `<exe_dir>` is read-only.

## Review Focus

1. **Path normalization & sibling-prefix traps (`C:\Games\DOA4` vs `C:\Games\DOA4_old` or mixed case/slashes on Windows):** `IsInsideOrEqual` must compare normalized path components (case-insensitively on Windows), so `DOA4_old` is never treated as inside `DOA4` and `c:/games/doa4/user/` IS recognized as inside `C:\Games\DOA4`. Pinned in Task 1.
2. **Exe folder sitting inside the old user or game folder (`src` is an ancestor of `dst`):** `PlanMerge` and `MoveFolder` must refuse ancestor/descendant collisions so a folder is never moved into itself. Pinned in Task 2.
3. **Interrupted cross-drive move (cancel or crash mid-copy):** Cancelling or failing during staged copy must remove `<dst>.migrating` and leave `src` completely untouched; `CleanUpMigratingAtStart` must delete abandoned `user.migrating` / `game.migrating` on next boot without touching `user/` or `game/`. Pinned in Task 2.
4. **Symlinks inside legacy folders during cross-drive copy:** Cross-drive copy must not follow symlinks outside `src` (avoiding copying arbitrary host files or directory cycles); it must fail safely before touching `src` or skip symlinks deterministically while verifying regular file counts and byte sizes before swap. Pinned in Task 2.
5. **Relative `doa4_game_files = "game"` portability and Game tab equality:** Saving `<exe_dir>/game` writes `"game"`, `ResolveSavedPath(exe_dir, "game")` resolves back to `<exe_dir>/game` even after moving `<exe_dir>` to a new location, and `DescribeGameTab` compares against the resolved saved path so it never spuriously displays `"Next start: game"`. Pinned in Task 1 and Task 3.

---

### Task 1: Pure Portable Path Helpers & `ResolveUserData`

**Files:**
- Create: `src/doa4_portable.h`
- Create: `src/doa4_portable.cpp`
- Create: `tests/host/portable_host_test.cpp`
- Create: `tests/host/run_portable_test.bat`
- Modify: `tests/host/posix_manifest.txt`
- Modify: `CMakeLists.txt`

**Interfaces:**
- Consumes: `src/doa4_gamefiles.h` (`UserDataSource`), `src/doa4_utf8.h` (`Utf8`, `Utf8Generic`, `PathFromUtf8`).
- Produces (in `namespace doa4::portable`):
  - `bool IsDirWritable(const std::filesystem::path& dir);`
  - `bool DirHasContent(const std::filesystem::path& dir);`
  - `bool IsInsideOrEqual(const std::filesystem::path& candidate, const std::filesystem::path& root);`
  - `bool IsSameVolume(const std::filesystem::path& a, const std::filesystem::path& b);`
  - `std::filesystem::path ResolveSavedPath(const std::filesystem::path& exe_dir, const std::filesystem::path& saved);`
  - `std::string FormatSavedPath(const std::filesystem::path& exe_dir, const std::filesystem::path& target);`
  - `struct UserDataInputs { std::filesystem::path exe_dir; std::filesystem::path legacy_dir; std::filesystem::path cli_dir; std::filesystem::path saved_dir; bool exe_writable = false; bool portable_has_content = false; bool legacy_has_content = false; };`
  - `struct UserDataDecision { std::filesystem::path path; gamefiles::UserDataSource source = gamefiles::UserDataSource::kDefault; bool used_legacy_fallback = false; };`
  - `UserDataDecision ResolveUserData(const UserDataInputs& in);`

- [ ] **Step 1: Write failing host test for path helpers and `ResolveUserData`**

Create `tests/host/portable_host_test.cpp` (standard C++23, no unguarded Windows headers) and `tests/host/run_portable_test.bat`:
- Test `IsInsideOrEqual`:
  - equal paths (`base/DOA4` vs `base/DOA4/`), child path (`base/DOA4/user` inside `base/DOA4`), nested `..` (`base/DOA4/a/../user` inside `base/DOA4`),
  - sibling prefix trap (`base/DOA4_old` NOT inside `base/DOA4`), parent NOT inside child (`base` NOT inside `base/DOA4`),
  - `#ifdef _WIN32`: case-insensitive match (`c:/Games/DOA4/user` inside `C:\Games\DOA4`, `C:\Games\DOA4_old` NOT inside `C:\Games\DOA4`).
- Test `ResolveSavedPath` & `FormatSavedPath`:
  - relative `"game"` resolves to `(exe_dir / "game").lexically_normal()`; empty stays empty; absolute outside `exe_dir` stays normalized absolute.
  - `FormatSavedPath(exe_dir, exe_dir / "game")` returns `"game"`; `FormatSavedPath(exe_dir, exe_dir / "sub" / "game")` returns `"sub/game"`; `FormatSavedPath(exe_dir, outside_dir)` returns forward-slash absolute UTF-8 string.
- Test `IsDirWritable`, `DirHasContent`, `IsSameVolume` on a real temp directory tree (`std::filesystem::temp_directory_path() / "doa4_portable_host_test_..."` cleaned up on exit):
  - empty dir -> `DirHasContent == false`; empty subdir or file -> `DirHasContent == true`; non-existent dir -> `DirHasContent == false`.
  - writable temp dir -> `IsDirWritable == true` and leaves no probe file behind; non-existent dir -> `IsDirWritable == false`.
  - two paths under temp dir -> `IsSameVolume == true`.
- Test all 6 `ResolveUserData` branches:
  1. CLI `--user_data_root` set -> wins (`kCommandLine`, `used_legacy_fallback == false`).
  2. Saved `doa4_user_data` relative `"user"` -> resolves to `exe_dir / "user"` (`kSaved`, `used_legacy_fallback == false`).
  3. Saved `doa4_user_data` absolute legacy path -> returns that path (`kSaved`, `used_legacy_fallback == false`).
  4. Fresh install (`exe_writable == true`, `portable_has_content == false`, `legacy_has_content == false`) -> `exe_dir / "user"`, `kDefault`, `used_legacy_fallback == false`.
  5. Upgrading player (`exe_writable == true`, `portable_has_content == false`, `legacy_has_content == true`) -> `legacy_dir`, `kDefault`, `used_legacy_fallback == true`.
  6. Already portable (`portable_has_content == true`, `legacy_has_content == true`) -> `exe_dir / "user"`, `kDefault`, `used_legacy_fallback == false`.
  7. Read-only exe dir (`exe_writable == false`, `portable_has_content == false`, `legacy_has_content == false`) -> `legacy_dir`, `kDefault`, `used_legacy_fallback == false`.

Add `tests/host/run_portable_test.bat`:
- Single `clang-cl /nologo /std:c++latest /EHsc /O2 /D_MSVC_STL_HARDENING=1 "%~dp0portable_host_test.cpp" "%~dp0..\..\src\doa4_portable.cpp" "%~dp0..\..\src\doa4_gamefiles.cpp" "%~dp0..\..\src\doa4_xdvdfs.cpp" /Fo"%OUT%\\" /Fe"%OUT%\portable_host_test.exe"` line.

- [ ] **Step 2: Run test to verify it fails**

Run: `cmd /c tests\host\run_portable_test.bat`
Expected: FAIL (`doa4_portable.h` / `doa4_portable.cpp` not found).

- [ ] **Step 3: Implement `src/doa4_portable.h` and `src/doa4_portable.cpp` (Part 1), register in `CMakeLists.txt` and `tests/host/posix_manifest.txt`**

- Implement the declarations and functions listed in **Interfaces**.
- `IsDirWritable`: probe by creating & removing a unique temporary file `<dir>/.doa4_write_probe_<pid>_<counter>` via `std::ofstream` (using `std::filesystem::remove` afterward); never leave probe files behind. On Windows guard `_getpid` inside `#ifdef _WIN32` (or use `std::chrono::steady_clock::now().time_since_epoch().count()` + atomic counter to avoid platform PID functions completely!).
- `IsInsideOrEqual`: normalize both paths via `lexically_normal()` (dropping trailing empty/`.` elements); compare root name / root directory / path components element-by-element (ASCII/Unicode case-folded on `#ifdef _WIN32`, exact on POSIX).
- `IsSameVolume`: walk up each path to its nearest existing ancestor; on `#ifdef _WIN32` compare `GetVolumePathNameW` (case-insensitive) via `<windows.h>` inside `#ifdef _WIN32`; on POSIX compare `stat(p).st_dev` via `<sys/stat.h>` inside `#else`.
- Add `src/doa4_portable.cpp` to `DEADORALIVE4_HOST_SOURCES` in `CMakeLists.txt`.
- Add `portable | tests/host/portable_host_test.cpp src/doa4_portable.cpp src/doa4_gamefiles.cpp src/doa4_xdvdfs.cpp | -D_GLIBCXX_ASSERTIONS` in alphabetical position in `tests/host/posix_manifest.txt`.

- [ ] **Step 4: Run Windows & WSL Linux tests**

Run:
- `cmd /c tests\host\run_portable_test.bat` -> Expected: PASS
- `wsl -d Ubuntu-24.04 -- bash -lc "cd /mnt/c/Users/fsop1/doa4/wt-portable-0425 && python3 -I tools/run_host_tests_posix.py --check-names && python3 -I tools/run_host_tests_posix.py --cxx clang++-23 --only portable"` -> Expected: PASS

- [ ] **Step 5: Commit**

```bash
git add src/doa4_portable.h src/doa4_portable.cpp tests/host/portable_host_test.cpp tests/host/run_portable_test.bat tests/host/posix_manifest.txt CMakeLists.txt
git commit -m "feat(portable): add pure portable path helpers and ResolveUserData"
```

---

### Task 2: `PlanMerge`, Verified `MoveFolder`, and Stale `.migrating` Cleanup

**Files:**
- Modify: `src/doa4_portable.h`
- Modify: `src/doa4_portable.cpp`
- Modify: `tests/host/portable_host_test.cpp`

**Interfaces:**
- Consumes: Task 1 helpers in `doa4::portable`, `doa4::gamefiles::CheckFolder`, `doa4::gamefiles::Verdict`, `doa4::setup::kSpaceSlack` (or local `inline constexpr uint64_t kSpaceSlack = 64ull << 20;`).
- Produces (in `namespace doa4::portable`):
  - `struct MergeItem { std::string label; std::filesystem::path source; std::filesystem::path target; uint64_t bytes = 0; size_t files = 0; bool same_volume = false; bool is_user_data = false; bool is_game_files = false; };`
  - `struct MergePlanInputs { std::filesystem::path exe_dir; bool exe_writable = false; std::filesystem::path user_data; bool user_data_from_cli = false; std::filesystem::path game_files; bool game_files_from_cli = false; bool prompt_done = false; bool merge_pending = false; bool suppressed = false; std::optional<uint64_t> free_bytes; };`
  - `struct MergePlan { std::vector<MergeItem> items; uint64_t extra_bytes_needed = 0; std::optional<uint64_t> free_bytes; bool has_enough_space = true; bool should_prompt_at_startup = false; };`
  - `MergePlan PlanMerge(const MergePlanInputs& in);`
  - `struct MoveProgress { uint64_t bytes_done = 0; uint64_t bytes_total = 0; size_t files_done = 0; size_t files_total = 0; std::string current_file; };`
  - `enum class MoveOutcome { kDone, kCancelled, kFailed };`
  - `struct MoveResult { MoveOutcome outcome = MoveOutcome::kFailed; std::string error; std::string cleanup_warning; };`
  - `struct MoveOptions { std::string_view verify_xex_sha1; bool force_copy_for_test = false; };`
  - `MoveResult MoveFolder(const std::filesystem::path& src, const std::filesystem::path& dst, const MoveOptions& opts, const std::atomic<bool>& cancel, const std::function<void(const MoveProgress&)>& progress);`
  - `std::vector<std::string> CleanUpMigratingAtStart(const std::filesystem::path& exe_dir);`

- [ ] **Step 1: Add failing tests to `tests/host/portable_host_test.cpp`**

Add tests covering:
1. `PlanMerge`:
   - Both external `user_data` (with files) and external `game_files` (with files) -> 2 items targeting `exe_dir/user` and `exe_dir/game`, `should_prompt_at_startup == true`.
   - Items already inside `exe_dir` -> excluded.
   - Ancestor/descendant trap (`exe_dir` inside `user_data`, e.g. `exe_dir = legacy_dir / "app"`) -> excluded (never offers moving parent into child).
   - Non-empty destination (`exe_dir/user` already has content) -> excluded (never overwrites existing portable folder).
   - Suppressed (`suppressed == true`), CLI override (`user_data_from_cli` / `game_files_from_cli`), read-only (`exe_writable == false`), or `prompt_done == true && !merge_pending` -> `should_prompt_at_startup == false`.
   - `merge_pending == true` overrides `prompt_done == true` (for Esc menu restart trigger) -> `should_prompt_at_startup == true` when items exist.
   - Space calculation: same-volume items need `0` extra bytes (`has_enough_space == true`); when `free_bytes` is small (`1024`), same-volume still has `has_enough_space == true`.
2. `MoveFolder`:
   - Fast path (`force_copy_for_test == false`, same volume): moves nested directory tree atomically, `src` removed, `dst` has exact contents.
   - Cross-volume staged path (`force_copy_for_test == true`): copies nested tree in chunks, reports monotonically increasing progress (`bytes_done == bytes_total`, `files_done == files_total`), verifies regular file count and byte sizes, renames `<dst>.migrating` -> `dst`, removes `src`, no `.migrating` left behind.
   - `verify_xex_sha1`: valid synthetic `default.xex` matching its computed `gamefiles::Sha1Hex` succeeds; wrong expected SHA-1 fails with `kFailed`, removes `<dst>.migrating`, leaves `src` completely intact.
   - Cancel mid-copy: set `cancel = true` inside progress callback on first chunk -> returns `kCancelled`, `<dst>` does not exist, `<dst>.migrating` removed, `src` completely intact.
   - Refusals: non-existent `src`, non-empty `dst`, `IsInsideOrEqual(dst, src)` (moving into descendant), `IsInsideOrEqual(src, dst)` -> all return `kFailed` without modifying `src` or `dst`.
   - Symlink safety (on POSIX, or when symlink creation succeeds): symlink inside `src` pointing outside `src` does NOT copy external target bytes and does NOT delete external target; fails safely leaving `src` intact (or skips external symlink cleanly — pick fail-safe refusal on symlinks during cross-drive copy so user data is never silently lost or escaped, and pin that exact behavior in the test).
3. `CleanUpMigratingAtStart`:
   - Creates `exe_dir/user.migrating/foo` and `exe_dir/game.migrating/bar` plus real `exe_dir/user/save.dat` -> removes both `.migrating` dirs, returns 2 log notes, leaves `exe_dir/user/save.dat` untouched.

- [ ] **Step 2: Run test to verify it fails**

Run: `cmd /c tests\host\run_portable_test.bat`
Expected: FAIL (missing `PlanMerge`, `MoveFolder`, `CleanUpMigratingAtStart`).

- [ ] **Step 3: Implement `PlanMerge`, `MoveFolder`, and `CleanUpMigratingAtStart` in `src/doa4_portable.{h,cpp}`**

- `PlanMerge`:
  - Candidate checks for `user_data` -> `exe_dir / "user"` and `game_files` -> `exe_dir / "game"`:
    - Skip if empty, from CLI, already `IsInsideOrEqual(src, exe_dir)`, ancestor/descendant collision (`IsInsideOrEqual(dst, src)` or `IsInsideOrEqual(src, dst)`), `!DirHasContent(src)`, or `DirHasContent(dst)`.
    - Measure `files` and `bytes` via `recursive_directory_iterator(src, directory_options::none)` (do NOT follow directory symlinks).
    - Compute `same_volume = IsSameVolume(src, exe_dir)`.
  - `extra_bytes_needed`: sum of `item.bytes` for `!item.same_volume` items; if non-zero, add `kSpaceSlack` (64 MiB).
  - `has_enough_space`: `extra_bytes_needed == 0 || (in.free_bytes && *in.free_bytes >= extra_bytes_needed)`.
  - `should_prompt_at_startup`: `!in.suppressed && in.exe_writable && !items.empty() && (!in.prompt_done || in.merge_pending)`.
- `MoveFolder`:
  - Validate `src` exists and is directory, `!IsInsideOrEqual(dst, src)`, `!IsInsideOrEqual(src, dst)`, and `dst` does not exist or is an empty directory.
  - Same-volume fast path (when `!opts.force_copy_for_test && IsSameVolume(src, dst.parent_path())`):
    - If `dst` exists and is empty, remove empty `dst`.
    - `std::filesystem::rename(src, dst, ec)`. If `!ec`: if `!opts.verify_xex_sha1.empty()` verify `CheckFolder(dst, opts.verify_xex_sha1) == Verdict::kOk` (if not, rename back and fail), else return `{kDone}`.
    - If rename fails with cross-device error (or any rename error), fall through to staged copy path.
  - Staged cross-volume path:
    - `staging = dst; staging += ".migrating";`
    - Remove any pre-existing `staging`, create `staging`.
    - Enumerate `src` without following symlinks (`directory_options::none`); refuse with clear error if any symlink is encountered (never follow external symlinks or silently drop links).
    - Copy each regular file in 4 MiB chunks checking `cancel.load(std::memory_order_acquire)` between chunks and invoking `progress` callback.
    - On cancel or I/O error: remove `staging` cleanly and return `kCancelled` / `kFailed` (source completely untouched).
    - Verify: re-scan `staging` to confirm exact file count and per-file byte size match the source manifest. If `!opts.verify_xex_sha1.empty()`, require `gamefiles::CheckFolder(staging, opts.verify_xex_sha1) == gamefiles::Verdict::kOk`. On mismatch, remove `staging` and return `kFailed`.
    - Remove empty `dst` if present, then `std::filesystem::rename(staging, dst, ec)`. On failure, remove `staging` and return `kFailed`.
    - Remove `src` with `std::filesystem::remove_all(src, ec)`. If `ec`, still return `MoveOutcome::kDone` with `cleanup_warning` naming `src` and `ec.message()`.
- `CleanUpMigratingAtStart`:
  - Check `exe_dir / "user.migrating"` and `exe_dir / "game.migrating"`; remove each if present and return human-readable log note(s).

- [ ] **Step 4: Run Windows & WSL Linux tests**

Run:
- `cmd /c tests\host\run_portable_test.bat` -> Expected: PASS
- `wsl -d Ubuntu-24.04 -- bash -lc "cd /mnt/c/Users/fsop1/doa4/wt-portable-0425 && python3 -I tools/run_host_tests_posix.py --cxx clang++-23 --only portable"` -> Expected: PASS

- [ ] **Step 5: Commit**

```bash
git add src/doa4_portable.h src/doa4_portable.cpp tests/host/portable_host_test.cpp
git commit -m "feat(portable): add PlanMerge, verified MoveFolder, and migrating cleanup"
```

---

### Task 3: Portable Game-Files Auto-Detection & Default ISO Extraction Target

**Files:**
- Modify: `src/doa4_gamefiles.h`
- Modify: `src/doa4_gamefiles.cpp`
- Modify: `src/doa4_setup_flow.h`
- Modify: `src/doa4_setup_flow.cpp`
- Modify: `src/doa4_setup_dialog.h`
- Modify: `src/doa4_setup_dialog.cpp`
- Modify: `tests/host/gamefiles_host_test.cpp`
- Modify: `tests/host/setup_flow_host_test.cpp`

**Interfaces:**
- Consumes: `doa4::portable::IsDirWritable` (from `SetupDialog` / `DeadOrAlive4App`).
- Produces:
  - `StartChoice ChooseStartPath(const std::filesystem::path& command_line, const std::filesystem::path& saved, const std::function<bool(const std::filesystem::path&)>& has_xex, const std::filesystem::path& portable_default = {});`
  - `setup::Effects::default_extract_dir` (`std::filesystem::path`, optional — when non-empty, `Flow::OnImageChecked` uses it as `target_` instead of `iso.parent_path() / "DOA4"`).
  - `SetupHost::default_extract_dir` (`std::filesystem::path`, passed into `setup::Effects::default_extract_dir`).

- [ ] **Step 1: Add failing tests to `tests/host/gamefiles_host_test.cpp` and `tests/host/setup_flow_host_test.cpp`**

- In `tests/host/gamefiles_host_test.cpp`:
  - `ChooseStartPath({}, {}, has_xex, portable_dir)` returns `portable_dir` when `has_xex(portable_dir)` is true (`from_command_line == false`, `reason == ""`).
  - `ChooseStartPath({}, {}, has_xex, portable_dir)` returns empty path and empty reason (silent first-run setup) when `has_xex(portable_dir)` is false.
  - Saved `doa4_game_files` beats `portable_default`; invalid saved path still reports its refusal reason rather than silently falling back to `portable_default`.
  - CLI `--game_data_root` beats both `saved` and `portable_default`.
- In `tests/host/setup_flow_host_test.cpp`:
  - When `fx.default_extract_dir = "C:/Games/DOA4/game"`, checking a valid ISO lands in `Stage::kTarget` with `flow.target() == "C:/Games/DOA4/game"`.
  - When `fx.default_extract_dir` is empty (e.g. read-only exe dir), checking a valid ISO falls back to `iso.parent_path() / "DOA4"` (preserving existing behavior).

- [ ] **Step 2: Run tests to verify they fail**

Run:
- `cmd /c tests\host\run_gamefiles_test.bat` -> Expected: FAIL (compile error: 4th arg to `ChooseStartPath`)
- `cmd /c tests\host\run_setup_flow_test.bat` -> Expected: FAIL (compile error: `default_extract_dir` not a member)

- [ ] **Step 3: Implement changes in `doa4_gamefiles.{h,cpp}`, `doa4_setup_flow.{h,cpp}`, `doa4_setup_dialog.{h,cpp}`**

- `ChooseStartPath`: add 4th parameter `const std::filesystem::path& portable_default = {}`. When `command_line.empty()` and `saved.empty()` and `!portable_default.empty()` and `has_xex(portable_default)`, set `choice.path = portable_default`.
- `setup::Effects`: add `std::filesystem::path default_extract_dir;`.
- `Flow::OnImageChecked`: `target_ = fx_.default_extract_dir.empty() ? (iso.parent_path() / "DOA4") : fx_.default_extract_dir;`.
- `SetupHost`: add `std::filesystem::path default_extract_dir;`, forwarded in `SetupDialog::MakeEffects()` to `fx.default_extract_dir`.

- [ ] **Step 4: Run Windows & WSL Linux tests**

Run:
- `cmd /c tests\host\run_gamefiles_test.bat` -> Expected: PASS
- `cmd /c tests\host\run_setup_flow_test.bat` -> Expected: PASS
- `wsl -d Ubuntu-24.04 -- bash -lc "cd /mnt/c/Users/fsop1/doa4/wt-portable-0425 && python3 -I tools/run_host_tests_posix.py --cxx clang++-23 --only setup_flow"` -> Expected: PASS

- [ ] **Step 5: Commit**

```bash
git add src/doa4_gamefiles.h src/doa4_gamefiles.cpp src/doa4_setup_flow.h src/doa4_setup_flow.cpp src/doa4_setup_dialog.h src/doa4_setup_dialog.cpp tests/host/gamefiles_host_test.cpp tests/host/setup_flow_host_test.cpp
git commit -m "feat(portable): auto-detect exe_dir/game and default ISO extraction target"
```

---

### Task 4: Pre-Launch Portable Merge ImGui Dialog (`src/doa4_portable_dialog.{h,cpp}`)

**Files:**
- Create: `src/doa4_portable_dialog.h`
- Create: `src/doa4_portable_dialog.cpp`
- Modify: `CMakeLists.txt`

**Interfaces:**
- Consumes: `doa4::portable::{MergePlan, MergeItem, MoveOptions, MoveProgress, MoveOutcome, MoveResult, MoveFolder}`, `doa4::setup::FormatGB`, `doa4::gamefiles::kSupportedXexSha1`, `doa4::ui::ImGuiDialog`, `doa4::Utf8`.
- Produces (in `namespace doa4`):
  - `struct PortableResult { bool user_moved = false; bool game_moved = false; bool kept_current = false; bool quit_requested = false; std::vector<std::string> cleanup_warnings; };`
  - `struct PortableHost { std::filesystem::path exe_dir; portable::MergePlan plan; std::function<void(std::function<void()>)> defer; std::function<void(std::function<void()>)> post; std::function<void(const PortableResult&)> finish; std::function<void(const std::string&)> log; };`
  - `class PortableDialog : public doa4::ui::ImGuiDialog { public: PortableDialog(rex::ui::IUISystem* ui, PortableHost host); ~PortableDialog() override; bool WantsExclusiveInput() const override { return true; } protected: void OnDraw(ImGuiIO& io) override; };`

- [ ] **Step 1: Implement `src/doa4_portable_dialog.h` and `src/doa4_portable_dialog.cpp`**

Follow `SetupDialog`'s exact safety & visual conventions:
- `alive_` / `alive_weak_` guard for worker-to-UI `post` calls; destructor sets `cancel_ = true`, drops `alive_`, joins `worker_`.
- Modal centered ImGui window (`"Dead or Alive 4 - portable folder##doa4_portable"`, width `min(io.DisplaySize.x - 32.0f, 760.0f)`, `NoCollapse | NoResize | NoMove | NoSavedSettings | AlwaysAutoResize`).
- States:
  - `kChoose`:
    - Intro copy explaining that 0.4.25 keeps game data in one portable folder (`<exe_dir>`), and that Photos stay in `Pictures/DOA4`.
    - One checkbox per `MergeItem` (all checked by default), showing label (`"Saves, costumes & settings"` / `"Xbox 360 game files"`), source -> relative target (`user/` or `game/`), item size (`FormatGB`), and `"instant move (same drive)"` vs `"copies across drives, verifies, then removes old folder"`.
    - Dynamically recompute `extra_bytes_needed` from currently checked items: show free space and disable **Move into this folder** if none checked or free space is insufficient.
    - Error text in red if a previous attempt failed or was cancelled.
    - Buttons: **Move into this folder**, **Keep current folders**, **Quit**.
  - `kMoving`:
    - Progress bar + current file + `FormatGB(bytes_done) / FormatGB(bytes_total)` + `"Moving <label>..."` + **Cancel** button.
  - `kNotice` (only entered if a move succeeded with a `cleanup_warning` or if a post-move relaunch error needs display):
    - Shows the amber warning text (e.g. which old source folder still has leftover files the user can delete manually) and **Continue** / **Restart now** button that invokes `finish`.
- Worker execution:
  - Iterates selected items in order (`user` first, then `game`). For `is_game_files`, passes `MoveOptions{gamefiles::kSupportedXexSha1, false}`; for `is_user_data`, passes `MoveOptions{{}, false}`.
  - Updates `PortableResult` flags as each item completes (`user_moved`, `game_moved`, `cleanup_warnings`).
  - If an item fails/cancels AFTER `user_moved` already succeeded: stop remaining items and still report `user_moved = true` (so the app updates `doa4_user_data = ""` and relaunches cleanly rather than booting with a moved `user_root`!) while showing the error for the second item in `kNotice` before restarting!
  - If an item fails/cancels before anything moved: return to `kChoose` displaying the error/cancellation message so the user can retry or click **Keep current folders**.

- [ ] **Step 2: Register `src/doa4_portable_dialog.cpp` in `CMakeLists.txt`**

Add `src/doa4_portable_dialog.cpp` right after `src/doa4_setup_dialog.cpp` in `DEADORALIVE4_HOST_SOURCES`.

- [ ] **Step 3: Syntax/compile-check `doa4_portable_dialog.cpp` if local SDK build tree is present, and verify CMake list**

Check whether a configured build directory exists; if so, compile `doa4_portable_dialog.cpp` directly. Otherwise verify headers/types against `doa4_setup_dialog.cpp` and `doa4_portable.h`.

- [ ] **Step 4: Commit**

```bash
git add src/doa4_portable_dialog.h src/doa4_portable_dialog.cpp CMakeLists.txt
git commit -m "feat(portable): add pre-launch PortableDialog ImGui modal"
```

---

### Task 5: Cvars, App Lifecycle Wiring & Esc Menu Game Tab Integration

**Files:**
- Modify: `src/doa4_cvars.cpp`
- Modify: `tests/host/np_handoff_host_test.cpp`
- Modify: `src/dead_or_alive_4_app.h`
- Modify: `src/doa4_menu.h`
- Modify: `src/doa4_menu.cpp`

**Interfaces:**
- Consumes: Task 1–4 (`doa4_portable.h`, `doa4_portable_dialog.h`, `doa4_gamefiles.h`, `doa4_setup_dialog.h`, `doa4::SaveTomlKeys`, `doa4::np::restart::Relaunch`, `doa4::photo::OpenInExplorer`, `doa4::online_view::RefuseRelaunch`).
- Produces:
  - Cvars `doa4_portable_prompt_done` (bool, default `false`) and `doa4_portable_merge_pending` (bool, default `false`) in `src/doa4_cvars.cpp`, registered in `kPortNotCarried[]` in `tests/host/np_handoff_host_test.cpp`.
  - `MenuHost::exe_dir`, `MenuHost::can_move_portable`, `MenuHost::move_portable` in `src/doa4_menu.h`.

- [ ] **Step 1: Add host-only cvars and update `np_handoff_host_test.cpp` census**

- In `src/doa4_cvars.cpp`:
  - Update `doa4_user_data` description to note portable default (`<exe_dir>/user`).
  - Add:
    ```cpp
    REXCVAR_DEFINE_BOOL(doa4_portable_prompt_done, false, "DOA4",
                        "Whether the startup prompt to move legacy folders into the portable game folder has been handled");
    REXCVAR_DEFINE_BOOL(doa4_portable_merge_pending, false, "DOA4",
                        "One-shot flag set by the Esc menu to open the portable folder merge screen on next start");
    ```
- In `tests/host/np_handoff_host_test.cpp`:
  - Add `"doa4_portable_prompt_done", "doa4_portable_merge_pending"` to `kPortNotCarried[]` with a comment.
- Run `cmd /c tests\host\run_np_handoff_test.bat` -> Expected: PASS (verifies cvar census exact match!).

- [ ] **Step 2: Wire `DeadOrAlive4App` in `src/dead_or_alive_4_app.h`**

Include `"doa4_portable.h"` and `"doa4_portable_dialog.h"`.
Add members:
- `ManagedDialog<doa4::PortableDialog> portable_dialog_;`
- `bool used_legacy_fallback_ = false;`
- `bool portable_user_relaunch_ = false;` (optional guard)

Update lifecycle methods:
1. **`OnConfigure`:**
   - Call `for (const std::string& note : doa4::portable::CleanUpMigratingAtStart(ExeFolder())) { ... }` (store notes in `portable_cleanup_notes_` and log in `OnInit` once logger is active, or log via `REXLOG_INFO` after `TitleApp::OnInit()`).
   - Replace the `default_ud` / `ChooseUserData` block with `doa4::portable::ResolveUserData`:
     - `in.exe_dir = ExeFolder();`
     - `in.legacy_dir = rex::platform::GetUserFolder() / std::string(GetName());`
     - `in.cli_dir = cli_ud_set ? doa4::PathFromUtf8(*cli_ud) : std::filesystem::path{};`
     - `in.saved_dir = doa4::PathFromUtf8(rex::cvar::Query<std::string>("doa4_user_data"));`
     - `in.exe_writable = doa4::portable::IsDirWritable(in.exe_dir);`
     - `in.portable_has_content = doa4::portable::DirHasContent(in.exe_dir / "user");`
     - `in.legacy_has_content = doa4::portable::DirHasContent(in.legacy_dir);`
     - Set `user_data_ = ud.path; user_data_source_ = ud.source; used_legacy_fallback_ = ud.used_legacy_fallback;`
     - Set `REX_PATHS().user_root`:
       - If `ud.source == UserDataSource::kSaved`: `Set(rex::SettingLayer::kFile, ud.path)`.
       - Else if `ud.source == UserDataSource::kDefault`: `Set(rex::SettingLayer::kTitle, ud.path)`.
2. **`SaveGameFiles`:**
   - Format via `doa4::portable::FormatSavedPath(ExeFolder(), folder)` so folders inside `<exe_dir>` save as relative forward-slash paths (`"game"`).
3. **`OpenSetup`:**
   - Set `host.default_extract_dir = doa4::portable::IsDirWritable(ExeFolder()) ? (ExeFolder() / "game") : std::filesystem::path{};`.
4. **`FinalizeStartPaths` & `ContinueAfterPortable`:**
   - Resolve `saved = doa4::portable::ResolveSavedPath(ExeFolder(), doa4::PathFromUtf8(rex::cvar::Query<std::string>("doa4_game_files")))`.
   - Call `ChooseStartPath(cli_game, saved, doa4::gamefiles::HasXex, ExeFolder() / "game")` + `VerifyStartChoice`.
   - Compute `portable::MergePlan plan = doa4::portable::PlanMerge(inputs)` where:
     - `inputs.exe_dir = ExeFolder()`, `inputs.exe_writable = doa4::portable::IsDirWritable(ExeFolder())`,
     - `inputs.user_data = user_data_`, `inputs.user_data_from_cli = (user_data_source_ == UserDataSource::kCommandLine)`,
     - `inputs.game_files = choice.path`, `inputs.game_files_from_cli = choice.from_command_line`,
     - `inputs.prompt_done = rex::cvar::Query<bool>("doa4_portable_prompt_done")`,
     - `inputs.merge_pending = rex::cvar::Query<bool>("doa4_portable_merge_pending")`,
     - `inputs.suppressed = (!HasUIWindow() || session_.has_value() || had_handoff_ || AfterSession() || doa4::launcher::Detected(std::getenv("RECOMPLAUNCHER")) || std::getenv("DOA4_NP") != nullptr || std::getenv("DOA4_SETUP_TEST") != nullptr)`,
     - `inputs.free_bytes = doa4::setup::FreeBytes(ExeFolder())`.
   - If `inputs.merge_pending && !plan.should_prompt_at_startup`: clear `doa4_portable_merge_pending = false` in TOML and cvar.
   - If `plan.should_prompt_at_startup`:
     - Set `needs_setup_ = true; setup_open_.store(true, std::memory_order_release);`
     - Attach `portable_dialog_` with finish callback:
       - Always update TOML via `doa4::SaveTomlKeys(ConfigPath(), kvs)` and sync cvars in memory:
         - On `quit_requested`: clear `doa4_portable_merge_pending = false` (if set), close dialog, `needs_setup_ = false`, `rex::app::RequestShutdown(0)`.
         - On `user_moved`: save `doa4_user_data = ""`, `doa4_portable_prompt_done = true`, `doa4_portable_merge_pending = false` (and `doa4_game_files = "game"` if `game_moved`). Log warnings if any. Call `RelaunchGame(nullptr, false, &err)`. Close dialog, `needs_setup_ = false`, `rex::app::RequestShutdown(0)`.
         - On `game_moved && !user_moved`: save `doa4_game_files = "game"`, `doa4_portable_prompt_done = true`, `doa4_portable_merge_pending = false`. Close dialog and call `ContinueAfterPortable(ExeFolder() / "game", false, "")`.
         - On `kept_current`: save `doa4_portable_prompt_done = true`, `doa4_portable_merge_pending = false`, plus `doa4_user_data = TomlString(Utf8Generic(user_data_))` if `used_legacy_fallback_`. Close dialog and call `ContinueAfterPortable(choice.path, choice.from_command_line, choice.reason)`.
     - Return (wait in `main.cpp` loop until dialog finishes).
   - Otherwise call `ContinueAfterPortable(choice.path, choice.from_command_line, choice.reason)` (which runs the existing `game_files_` assignment, suits/DOA2U offers, or `OpenSetup(kFirstRun, ...)` logic unchanged).
5. **`OnStop`:**
   - Reset `portable_dialog_.Reset()` alongside `setup_`.
6. **`OpenMenu`:**
   - Populate `host.exe_dir = ExeFolder()`.
   - Compute `host.can_move_portable` using a lightweight check: `portable::IsDirWritable(ExeFolder())` AND at least one of (`user_data_source_ != kCommandLine && !portable::IsInsideOrEqual(UserData(), ExeFolder()) && !portable::IsInsideOrEqual(ExeFolder(), UserData())`) OR (`!game_files_from_command_line_ && !game_files_.empty() && !portable::IsInsideOrEqual(game_files_, ExeFolder()) && !portable::IsInsideOrEqual(ExeFolder(), game_files_)`).
   - Populate `host.move_portable`: saves `doa4_portable_merge_pending = true` via `SaveTomlKey` + `SetFlagByName`, then relaunches via `RelaunchGame(nullptr, false, &err)` and requests shutdown (`rex::app::RequestShutdown(0)`), returning any error string.

- [ ] **Step 3: Update Esc menu Game tab in `src/doa4_menu.{h,cpp}`**

- Add to `MenuHost`:
  - `std::filesystem::path exe_dir;`
  - `bool can_move_portable = false;`
  - `std::function<std::string()> move_portable;`
- In `MenuDialog::DrawGameTab()`:
  - Resolve saved `doa4_game_files` against `host_.exe_dir` via `portable::ResolveSavedPath(host_.exe_dir, PathFromUtf8(rex::cvar::Query<std::string>("doa4_game_files")))` before passing to `gamefiles::DescribeGameTab` (and compare normalized `host_.game_files.lexically_normal()`).
  - Under `ImGui::SeparatorText("Saves")`:
    - Show `Utf8(host_.user_data)`.
    - Add `Open folder##saves` button calling `photo::OpenInExplorer(host_.user_data)` (deferred after closing menu, matching Game files' `Open folder`).
    - When `host_.can_move_portable && host_.move_portable`:
      - Check disable condition: `SessionLocked()`, `host_.doa2u_import && host_.doa2u_import->busy()`, or `host_.suits_import && host_.suits_import->busy()`.
      - Draw `"Move files into game folder..."` button; on click, check `online_view::Refuse` / `online_view::RefuseRelaunch`, then call `host_.move_portable()` (displaying any error in `status_`).
      - Show wrapped note explaining it restarts into the move screen so no files are in use, plus `UnsavedUnlocksWarning(*host_.extras)` if applicable.
- In `MenuDialog::WidestRow()`:
  - Account for `button("Move files into game folder...")` so the menu width fits cleanly without clipping.

- [ ] **Step 4: Run affected host tests**

Run:
- `cmd /c tests\host\run_np_handoff_test.bat` -> Expected: PASS
- `cmd /c tests\host\run_online_view_test.bat` -> Expected: PASS
- `cmd /c tests\host\run_portable_test.bat` -> Expected: PASS
- `cmd /c tests\host\run_gamefiles_test.bat` -> Expected: PASS
- `cmd /c tests\host\run_setup_flow_test.bat` -> Expected: PASS

- [ ] **Step 5: Commit**

```bash
git add src/doa4_cvars.cpp tests/host/np_handoff_host_test.cpp src/dead_or_alive_4_app.h src/doa4_menu.h src/doa4_menu.cpp
git commit -m "feat(portable): wire startup merge prompt, relative saves, and Esc menu trigger"
```

---

### Task 6: Documentation (`README.md`) & Full Verification Gate

**Files:**
- Modify: `README.md`

**Interfaces:**
- Consumes: Tasks 1–5.
- Produces: Updated player documentation and verified Windows + WSL Linux test passes.

- [ ] **Step 1: Update `README.md`**

Update **Saves, settings, photos and logs** (and mention portable layout in **Easy setup** / **Linux**):
- Explain that starting with `0.4.25`, DOA4 Online is portable by default: saves, shader cache, costume imports, and DOA ONLINE identity live in `user/` beside the game executable, and newly extracted Xbox 360 game files default to `game/` beside the executable (saved as a relative path so you can move the whole folder anywhere).
- Note that **Photos** still default to your OS `Pictures/DOA4` folder (configurable in Esc menu -> Photo tab).
- Explain that players upgrading from earlier versions (with saves in `Documents\dead_or_alive_4` / `~/.local/share/dead_or_alive_4` or game files elsewhere) are offered a one-click option at startup to move those folders into the game folder, and can also run it later from **Esc menu -> Game tab -> Move files into game folder...**.

- [ ] **Step 2: Run full verification suite (Windows + WSL Linux + Release Tools)**

Run:
1. Windows host tests:
   - `cmd /c tests\host\run_portable_test.bat`
   - `cmd /c tests\host\run_gamefiles_test.bat`
   - `cmd /c tests\host\run_setup_flow_test.bat`
   - `cmd /c tests\host\run_np_handoff_test.bat`
   - `cmd /c tests\host\run_online_view_test.bat`
   - `cmd /c tests\host\run_np_restart_test.bat`
   - `cmd /c tests\host\run_updater_refusal_test.bat`
2. WSL Linux POSIX manifest & host tests:
   - `wsl -d Ubuntu-24.04 -- bash -lc "cd /mnt/c/Users/fsop1/doa4/wt-portable-0425 && python3 -I tools/run_host_tests_posix.py --check-names && python3 -I tools/run_host_tests_posix.py --cxx clang++-23 --only portable setup_flow online_view np_restart updater_refusal"`
3. Full release-tools suite:
   - `python -I tests/tools/test_release_tools.py`
4. Full build compile check (if `REXSDK_DIR` / preset build is available locally, compile `dead_or_alive_4_common` to verify `dead_or_alive_4_app.h`, `doa4_portable_dialog.cpp`, `doa4_menu.cpp`, and `doa4_setup_dialog.cpp` compile with zero errors/warnings).

Expected: Every test suite and check passes with exit code 0.

- [ ] **Step 3: Commit**

```bash
git add README.md
git commit -m "docs: document portable default folders and legacy folder merge"
```
