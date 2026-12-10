# Linux In-Game Updater & Check for Updates Implementation Plan

> **For agentic workers:** REQUIRED SUB-SKILL: Use superpowers:subagent-driven-development (recommended) or superpowers:executing-plans to implement this plan task-by-task. Steps use checkbox (`- [ ]`) syntax for tracking.

**Goal:** Make the in-game **Check for Updates** button, self-updater, start-up update notice, and post-update **Restart game** flow fully functional on Linux x86-64.

**Architecture:** Port and harden Linux HTTPS (`curl` via `fork`/`execvp` with per-hop `HostAllowed` redirect enforcement and `poll`-based cancellation) and archive extraction (`tar` via `fork`/`execvp` with stderr capture) into `src/doa4_updater.{h,cpp}`, add streaming SHA-256 in `src/doa4_sha256.{h,cpp}`, swap Linux binaries and `.so` SONAME symlinks atomically with full rollback in `VerifyAndSwap`, and resolve `/proc/self/exe` past `.old`/`.dev`/` (deleted)` suffixes in `src/net/np_restart.{h,cpp}` so **Restart game** launches the newly installed binary.

**Tech Stack:** C++23 (`clang-cl` on Windows, `clang++-23` in WSL Ubuntu-24.04), POSIX process/pipe/poll APIs (`curl`, `tar`), Python 3 (`tools/run_host_tests_posix.py`, `tests/tools/test_release_tools.py`).

**Spec:** [2026-12-08-linux-updater-design.md](../specs/2026-12-08-linux-updater-design.md)

## Global Constraints

- Zero new linked `.so` runtime dependencies; use system `curl` and `tar` via `fork`/`execvp` with no shell invocation.
- Match Linux release assets staged by `tools/release_stage_linux.py`: `SHA256SUMS-linux.txt`, `DOA4-<tag>-Linux-x64.tar.gz`, inner `SHA256SUMS.txt`, and `LIB_PREFIXES = ("librex", "libSDL3", "libTracyClient", "libc++", "libunwind")`.
- Leave `updater::kFiles` in `src/doa4_updater.h` unchanged (asserted by `tests/tools/test_release_tools.py`).
- Preserve Windows updater behavior and RecompLauncher refusal (`RECOMPLAUNCHER=1` refused before everything else).
- Keep all POSIX host test sources free of Windows headers and unapproved Microsoft-spelled calls (`tools/run_host_tests_posix.py` + `tests/tools/test_release_tools.py`).
- Verify every changed host test on both Windows (`clang-cl`) and Linux (`clang++-23` in WSL Ubuntu-24.04).

## Review Focus

1. **Linux post-update relaunch path:** When `/proc/self/exe` resolves to `dead_or_alive_4.old`, `dead_or_alive_4.dev`, or `dead_or_alive_4.old (deleted)`, `ResolveRelaunchExe` returns the updated sibling `dead_or_alive_4` when it exists as a regular file, and falls back safely otherwise (pinned in Task 1).
2. **Redirect host enforcement & proxy header blocks:** `ParseHttpsHost` rejects non-HTTPS schemes, userinfo (`@`), and non-GitHub hosts; `ParseHttpResponseHead` skips `1xx` and proxy `200 Connection established` blocks, extracts `3xx` `Location` headers, reports non-200 status codes, and parses `Content-Length` (pinned in Task 3).
3. **Symlink safety & rollback on Linux:** `VerifyAndSwap` rejects a manifest entry that is a symlink, ignores escaping or dangling symlinks, and rolls back both regular files and `.so` symlinks cleanly if a later swap step fails (pinned in Task 4).
4. **Cross-platform defaults in `updater_refusal_host_test.cpp`:** Windows-fixture tests explicitly pin `Platform::kWindows` while `TestValues`/`TestLauncherWiring` assert `may_install == true` on both platforms so the suite passes identically on Windows and Linux (pinned in Task 3).
5. **Real Linux `tar` + executable bit + `.old` symlink cleanup:** Real `tar` extraction produces an executable `dead_or_alive_4` (`0755`), swaps `.so` SONAME symlinks, and `CleanUpAtStart` removes `.old` files and `.old` symlinks without deleting `.dev` backups or following symlinks (pinned in Task 4).

---

### Task 1: Post-Update Relaunch Path Resolution (`np_restart`)

**Files:**
- Modify: `src/net/np_restart.h:75-82`
- Modify: `src/net/np_restart.cpp:320-347`
- Test: `tests/host/np_restart_host_test.cpp`

**Interfaces:**
- Consumes: standard `<filesystem>`
- Produces: `std::filesystem::path doa4::np::restart::ResolveRelaunchExe(const std::filesystem::path& exe);`

- [ ] **Step 1: Write the failing test in `tests/host/np_restart_host_test.cpp`**

Add `TestResolveRelaunchExe()` (and call it from `main()`) covering:
- Normal path `<dir>/dead_or_alive_4` returns `<dir>/dead_or_alive_4`.
- `<dir>/dead_or_alive_4.old` returns `<dir>/dead_or_alive_4` when `<dir>/dead_or_alive_4` exists as a regular file.
- `<dir>/dead_or_alive_4.dev` returns `<dir>/dead_or_alive_4` when `<dir>/dead_or_alive_4` exists as a regular file.
- `<dir>/dead_or_alive_4.old (deleted)` and `<dir>/dead_or_alive_4 (deleted)` return `<dir>/dead_or_alive_4` when the sibling regular file exists.
- `<dir>/dead_or_alive_4.old` returns `<dir>/dead_or_alive_4.old` unchanged when no unsuffixed sibling exists (or when the unsuffixed sibling is a directory).
- Empty path returns empty path.

- [ ] **Step 2: Run `np_restart` test on Windows and WSL to verify it fails**

Run (Windows): `cmd /c tests\host\run_np_restart_test.bat`
Expected: FAIL to compile (`ResolveRelaunchExe` undeclared).

- [ ] **Step 3: Implement `ResolveRelaunchExe` and wire it in Linux `Relaunch`**

Declare `std::filesystem::path ResolveRelaunchExe(const std::filesystem::path& exe);` in `src/net/np_restart.h`.
Implement it in `src/net/np_restart.cpp`:
- Strip trailing `" (deleted)"` from the filename if present.
- Strip trailing `".old"` or `".dev"` from the filename if present and non-empty base remains.
- If the filename changed and `fs::is_regular_file(exe.parent_path() / stripped, ec)` is true, return `exe.parent_path() / stripped`; otherwise return `exe`.
In Linux `Relaunch` (`src/net/np_restart.cpp:322`), compute `const std::string exe = ResolveRelaunchExe(fs::read_symlink("/proc/self/exe", ec)).string();`.

- [ ] **Step 4: Run `np_restart` test on Windows and WSL Linux**

Run (Windows): `cmd /c tests\host\run_np_restart_test.bat`
Run (WSL): `wsl -d Ubuntu-24.04 -- bash -lc "cd /mnt/c/Users/fsop1/doa4/wt-linux-updater && python3 -I tools/run_host_tests_posix.py --cxx clang++-23 --only np_restart"`
Expected: Both print `PASSED` with 0 failures.

- [ ] **Step 5: Commit**

```bash
git add src/net/np_restart.h src/net/np_restart.cpp tests/host/np_restart_host_test.cpp
git commit -m "fix(linux): resolve renamed .old/.dev executable in np::restart::Relaunch"
```

---

### Task 2: Streaming SHA-256 Hasher (`doa4_sha256`)

**Files:**
- Modify: `src/doa4_sha256.h:1-13`
- Modify: `src/doa4_sha256.cpp:1-82`
- Modify: `src/doa4_updater.cpp` (`Sha256File` POSIX branch)
- Test: `tests/host/updater_refusal_host_test.cpp`

**Interfaces:**
- Consumes: existing FIPS 180-4 `Block()` in `src/doa4_sha256.cpp`
- Produces:
  ```cpp
  class Sha256Hasher {
   public:
    void Update(std::span<const uint8_t> data);
    std::array<uint8_t, 32> Finish();
  };
  ```

- [ ] **Step 1: Write the failing test in `tests/host/updater_refusal_host_test.cpp`**

Add `TestSha256Streaming()` checking `Sha256Hasher` against FIPS 180-4 vectors (`""`, `"abc"`, 448-bit `"abcdbcde...nopq"`, and a 200,003-byte pattern fed in irregular chunk sizes like 1, 17, 64, 131 bytes) matching `doa4::Sha256` and `up::Sha256File`.

- [ ] **Step 2: Run `updater_refusal` test to verify it fails**

Run (Windows): `cmd /c tests\host\run_updater_refusal_test.bat`
Expected: FAIL to compile (`Sha256Hasher` undeclared).

- [ ] **Step 3: Implement `doa4::Sha256Hasher` and update POSIX `Sha256File`**

In `src/doa4_sha256.h` and `src/doa4_sha256.cpp`, implement `Sha256Hasher` with a 64-byte partial-block buffer and 64-bit byte counter, and rewrite `Sha256(std::span<const uint8_t>)` to call `Sha256Hasher`.
In `src/doa4_updater.cpp` (`#if !defined(_WIN32)` branch of `Sha256File`), stream 64 KB chunks directly into `doa4::Sha256Hasher` instead of buffering the whole file into a `std::vector<uint8_t>`.

- [ ] **Step 4: Run `updater_refusal` and `updater` tests on Windows and WSL Linux**

Run (Windows): `cmd /c tests\host\run_updater_refusal_test.bat` and `cmd /c tests\host\run_updater_test.bat`
Run (WSL): `wsl -d Ubuntu-24.04 -- bash -lc "cd /mnt/c/Users/fsop1/doa4/wt-linux-updater && python3 -I tools/run_host_tests_posix.py --cxx clang++-23 --only updater_refusal"`
Expected: All pass with 0 failures.

- [ ] **Step 5: Commit**

```bash
git add src/doa4_sha256.h src/doa4_sha256.cpp src/doa4_updater.cpp tests/host/updater_refusal_host_test.cpp
git commit -m "refactor(sha256): add streaming Sha256Hasher for POSIX file hashing"
```

---

### Task 3: Linux HTTPS Transport (`LinuxHttpGet`), URL/Header Parsers, & Platform Selection

**Files:**
- Modify: `src/doa4_updater.h`
- Modify: `src/doa4_updater.cpp`
- Modify: `tools/run_host_tests_posix.py:85-91`
- Test: `tests/host/updater_refusal_host_test.cpp`

**Interfaces:**
- Consumes: `HostAllowed`, `g_cancel`, `np::rules::PickRelease`, `np::rules::CompareVersions`
- Produces:
  - `enum class Platform { kWindows, kLinux };`
  - `inline constexpr const char* kLinuxSumsName = "SHA256SUMS-linux.txt";`
  - `struct Env` fields: `extract_tar`, `platform = kIsWindows ? Platform::kWindows : Platform::kLinux`, `may_install = true`
  - `Choice Choose(std::string_view json, std::string_view channel, std::string_view current, Platform platform = kIsWindows ? Platform::kWindows : Platform::kLinux);`
  - `bool ValidLinuxUpdateFileName(std::string_view name);`
  - `std::string ParseHttpsHost(std::string_view url);`
  - `struct HttpHead { int status = 0; bool proxy_connect = false; std::string location; bool has_content_length = false; uint64_t content_length = 0; };`
  - `bool ParseHttpResponseHead(std::string_view head, HttpHead* out);`
  - `CleanUpAtStart(const std::filesystem::path& dir, bool may_install = true);`

- [ ] **Step 1: Write failing tests in `tests/host/updater_refusal_host_test.cpp`**

Update `MakeEnv` to set `e.platform = up::Platform::kWindows;` (so existing Windows-fixture tests stay valid on Linux), update `TestValues`/`TestLauncherWiring`/`TestCleanUp` for `may_install == true` on both platforms, and add:
- `TestHttpParsing()`:
  - `ParseHttpsHost`: accepts `https://api.github.com/repos/o/r`, `https://objects.githubusercontent.com/path?x=1`, `https://github.com:443/a`; rejects `http://github.com/a`, `https://user@github.com/a`, `https://`, `https://github.com.evil.com/a` (via `!HostAllowed`).
  - `ParseHttpResponseHead`: parses `HTTP/2 200` with `content-length: 1234`, `HTTP/1.1 302 Found` with `Location: https://objects.githubusercontent.com/x`, `HTTP/1.1 200 Connection established` (`proxy_connect == true`), `HTTP/1.1 100 Continue` (`status == 100`), `HTTP/1.1 404 Not Found` (`status == 404`), and rejects malformed status lines or invalid `Content-Length`.
- `TestLinuxChooseAndNames()`:
  - `ValidLinuxUpdateFileName` accepts `dead_or_alive_4`, `librexapp.so`, `libSDL3.so.0.2.0`, `libTracyClient.so`, `libc++.so.1`, `libc++abi.so.1`, `libunwind.so.1`; rejects `""`, `../dead_or_alive_4`, `sub/librexapp.so`, `dead_or_alive_4.exe`, `default.xex`, `libother.so`, `.hidden.so`.
  - `Choose(..., Platform::kLinux)` skips a newer Windows-only release (`alpha-v0.4.24` without `SHA256SUMS-linux.txt`) and picks the newest release that has both `SHA256SUMS-linux.txt` and `DOA4-<tag>-Linux-x64.tar.gz`.
  - `Choose(..., Platform::kLinux)` returns `update == false` with empty `tag` when `SHA256SUMS-linux.txt` exists without the matching `DOA4-<tag>-Linux-x64.tar.gz`.

- [ ] **Step 2: Run `updater_refusal` test to verify it fails**

Run (Windows): `cmd /c tests\host\run_updater_refusal_test.bat`
Expected: FAIL to compile (`Platform`, `ParseHttpsHost`, `ParseHttpResponseHead`, `ValidLinuxUpdateFileName` undeclared).

- [ ] **Step 3: Implement platform types, parsers, `Choose(..., Platform)`, and `LinuxHttpGet`**

- Add declarations in `src/doa4_updater.h` (keeping `kFiles` untouched).
- Implement `ParseHttpsHost`, `ParseHttpResponseHead`, `ValidLinuxUpdateFileName`, and `Choose(..., Platform)` in `src/doa4_updater.cpp`.
- Implement `LinuxHttpGet` (`#if !defined(_WIN32)`):
  - Redirect loop up to 5 hops (`for (int hop = 0; hop <= 5; ++hop)`).
  - Before each hop, check `g_cancel.load()`, parse host with `ParseHttpsHost(current_url)`, and enforce `HostAllowed(host)`.
  - `fork` + `execvp("curl", ...)` with `--silent`, `--show-error`, `--include`, `--proto`, `=https`, `--max-redirs`, `0`, `--connect-timeout`, `15`, `--max-time`, `180`, `--user-agent`, `DOA4-netplay-updater`, plus `-H "Accept: application/vnd.github+json"` when `api && hop == 0`, `--`, `current_url`.
  - Use `poll()` with 200ms timeout on `out_pipe[0]` so `g_cancel.load()` kills `curl` with `SIGTERM` promptly.
  - Accumulate response header blocks (64 KB cap per block); skip `proxy_connect` and `1xx` blocks via `ParseHttpResponseHead`.
  - On `301/302/303/307/308`: terminate `curl`, verify `Location` is non-empty HTTPS and `HostAllowed`, update `current_url`, continue loop (error if hops exceeded).
  - On status `!= 200`: terminate `curl`, set `*error = "HTTP " + std::to_string(head.status)`, return `false`.
  - On status `200`: stream remaining bytes after header separator + remaining `out_pipe[0]` reads into `sink`, reap child, report `"curl is not installed"` on exit 127 or captured stderr on non-zero exit, and verify `got == head.content_length` when `head.has_content_length`.
- Add `"_exit"` to `PORTABLE_CALLS` in `tools/run_host_tests_posix.py`.

- [ ] **Step 4: Run tests on Windows and WSL Linux**

Run (Windows):
- `cmd /c tests\host\run_updater_refusal_test.bat`
- `cmd /c tests\host\run_updater_test.bat`
Run (WSL):
- `wsl -d Ubuntu-24.04 -- bash -lc "cd /mnt/c/Users/fsop1/doa4/wt-linux-updater && python3 -I tools/run_host_tests_posix.py --cxx clang++-23 --only updater_refusal"`
Expected: All pass with 0 failures.

- [ ] **Step 5: Commit**

```bash
git add src/doa4_updater.h src/doa4_updater.cpp tools/run_host_tests_posix.py tests/host/updater_refusal_host_test.cpp
git commit -m "feat(linux): implement curl HTTPS client with redirect host verification and Linux release selection"
```

---

### Task 4: Linux Tarball Extraction, Rollback-Safe Swap (Files + Symlinks), & Cleanup

**Files:**
- Modify: `src/doa4_updater.h` (`VerifyAndSwap` signature with `Platform platform = Platform::kWindows`)
- Modify: `src/doa4_updater.cpp` (`LinuxExtractTar`, `ValidateManifest`, `VerifyAndSwap`, `DeleteOldFiles`, `CheckAndUpdate`, `GameEnv`)
- Test: `tests/host/updater_refusal_host_test.cpp`

**Interfaces:**
- Consumes: `ValidLinuxUpdateFileName`, `LinuxHttpGet`, `Sha256File`, `Env::extract_tar`, `Env::platform`
- Produces:
  - `std::string VerifyAndSwap(const std::filesystem::path& dir, const std::filesystem::path& staging, std::string_view sha256sums, int fail_at = -1, std::string_view backup = ".old", Platform platform = Platform::kWindows);`
  - Complete Linux `CheckAndUpdate` pipeline: download `SHA256SUMS-linux.txt` -> download `DOA4-<tag>-Linux-x64.tar.gz` -> verify archive SHA-256 -> `env.extract_tar` -> validate inner `SHA256SUMS.txt` -> `VerifyAndSwap` (files + `.so` symlinks with unified rollback) -> `RefreshFolderSums`.

- [ ] **Step 1: Write failing tests in `tests/host/updater_refusal_host_test.cpp`**

Add:
- `TestLinuxUpdateFlow()`:
  - Corrupted tarball SHA-256 is refused BEFORE `extract_tar` is invoked; existing `dead_or_alive_4` and `librexapp.so` stay untouched.
  - Valid tarball installs and atomically swaps `dead_or_alive_4`, `librexapp.so`, and `.old` backups, refreshes existing `SHA256SUMS.txt`, removes `update_new/`, sets `RestartPending()`.
  - Self-built Linux build (`current = "dev"`) requires second press with `request.confirm = true` and keeps backups as `.dev`.
- `TestLinuxSymlinkSwapAndRollback()` (`#if !defined(_WIN32)` plus cross-platform manifest rejection checks):
  - Rejects a manifest entry in `staging` that is a symlink rather than a regular file.
  - Swaps regular files AND valid intra-dir `.so` symlinks (`libSDL3.so.0 -> libSDL3.so.0.2.0`), ignoring out-of-dir/dangling symlinks.
  - Simulated failure (`fail_at`) during symlink swap rolls back BOTH the symlinks AND all previously swapped regular files cleanly, restoring the original directory state.
  - `CleanUpAtStart` removes Linux `.old` files AND `.old` symlinks when their replacement exists, while leaving `.dev` backups untouched.
- `TestLinuxRealTarAndCurl()` (`#if !defined(_WIN32)`):
  - Creates a real `.tar.gz` archive using system `tar`, runs `CheckAndUpdate` with `GameEnv().extract_tar` (real `LinuxExtractTar`), verifies `dead_or_alive_4` ends up with owner execute bit (`0755`), `.so` symlink resolves to the new library, and `.old` backups exist.
  - Calls `GameEnv().get` with a disallowed host (`https://example.com/x`) and non-HTTPS URL (`http://github.com/x`) and verifies immediate local refusal without network access.

- [ ] **Step 2: Run `updater_refusal` test to verify it fails**

Run (Windows): `cmd /c tests\host\run_updater_refusal_test.bat`
Expected: FAIL to compile (`VerifyAndSwap` 6th argument / Linux update path not yet implemented).

- [ ] **Step 3: Implement `LinuxExtractTar`, unified `VerifyAndSwap` (files + symlinks), `DeleteOldFiles`, and Linux `CheckAndUpdate`**

In `src/doa4_updater.cpp`:
- Implement `LinuxExtractTar` (`#if !defined(_WIN32)`): `fork` + `execvp("tar", {"tar", "-xzf", arch, "-C", dest, "--no-same-owner", nullptr})`, capture `stderr` via pipe (up to 512 bytes) and redirect `stdout` to `/dev/null`; report `"tar is not installed"` on exit 127 or captured stderr on error. Wire `e.extract_tar = LinuxExtractTar;` in `GameEnv()`.
- Update `ValidateManifest(sums, out_files, platform)` to require `{"dead_or_alive_4", "librexapp.so"}` and validate names with `ValidLinuxUpdateFileName` on `Platform::kLinux`.
- Update `VerifyAndSwap(..., Platform platform)`:
  - On `Platform::kLinux`: reject any manifest entry whose `fs::symlink_status(staging / f)` is a symlink or not a regular file.
  - On POSIX `Platform::kLinux`: set `chmod((staging / "dead_or_alive_4").c_str(), 0755)` before swapping.
  - Collect valid intra-dir `.so` symlinks in `staging` (`is_symlink`, `ValidLinuxUpdateFileName(name)`, `name != "dead_or_alive_4"`, not in `files`, target is plain basename passing `ValidLinuxUpdateFileName`, target exists in `staging`).
  - Combine `files` + validated symlinks into `entries` and execute the existing `2 * entries.size()` `RenameNoReplace` swap + reverse rollback loop.
- Update `DeleteOldFiles(dir)` to use `fs::symlink_status` (never following symlinks) and accept `ValidUpdateFileName(base) || ValidLinuxUpdateFileName(base)`.
- Update `CheckAndUpdate` for `env.platform == Platform::kLinux`: download `SHA256SUMS-linux.txt` -> verify `DOA4-<tag>-Linux-x64.tar.gz` line -> download tarball -> verify tarball SHA-256 -> extract into `staging / "unpacked"` via `env.extract_tar` -> read and validate inner `SHA256SUMS.txt` -> `VerifyAndSwap(dir, swap_src, sums, -1, suffix, Platform::kLinux)` -> `RefreshFolderSums`.

- [ ] **Step 4: Run all updater tests on Windows and WSL Linux**

Run (Windows):
- `cmd /c tests\host\run_updater_refusal_test.bat`
- `cmd /c tests\host\run_updater_test.bat`
Run (WSL):
- `wsl -d Ubuntu-24.04 -- bash -lc "cd /mnt/c/Users/fsop1/doa4/wt-linux-updater && python3 -I tools/run_host_tests_posix.py --cxx clang++-23 --only updater_refusal"`
Expected: All pass with 0 failures on both Windows and Linux.

- [ ] **Step 5: Commit**

```bash
git add src/doa4_updater.h src/doa4_updater.cpp tests/host/updater_refusal_host_test.cpp
git commit -m "feat(linux): enable tar extraction, rollback-safe file/symlink swap, and .old cleanup"
```

---

### Task 5: Documentation & Full Verification Gate

**Files:**
- Modify: `README.md` (Linux updating section & Updating section)

**Interfaces:**
- Consumes: completed Tasks 1–4
- Produces: accurate Linux updater documentation in `README.md` and full cross-platform verification evidence.

- [ ] **Step 1: Update `README.md`**

Update the **Updating** and **Linux** sections in `README.md` to document that in-game **Check for Updates** (Esc menu -> Online tab) and the start-up update notice work on both Windows and Linux (requiring `curl` and `tar`, preinstalled on Ubuntu/Debian/SteamOS/Fedora/Arch), while manual `.zip` / `.tar.gz` extraction remains supported.

- [ ] **Step 2: Run full verification suites (Windows + WSL Linux + Release Tool Tests)**

Run:
1. Windows updater & restart host tests:
   - `cmd /c tests\host\run_updater_test.bat`
   - `cmd /c tests\host\run_updater_refusal_test.bat`
   - `cmd /c tests\host\run_np_restart_test.bat`
   - `cmd /c tests\host\run_update_notice_test.bat`
   - `cmd /c tests\host\run_online_view_test.bat`
2. Release tool tests (checks `posix_manifest.txt`, `PORTABLE_CALLS` / `msvc_calls`, `updater::kFiles`, `release_stage_linux.py`):
   - `python -I tests/tools/test_release_tools.py`
3. WSL Linux POSIX host tests (including `updater_refusal`, `np_restart`, `update_notice`, `online_view`):
   - `wsl -d Ubuntu-24.04 -- bash -lc "cd /mnt/c/Users/fsop1/doa4/wt-linux-updater && python3 -I tools/run_host_tests_posix.py --check-names && python3 -I tools/run_host_tests_posix.py --cxx clang++-23 --only updater_refusal np_restart update_notice online_view"`

Expected: Zero failures across all three verification suites.

- [ ] **Step 3: Commit**

```bash
git add README.md
git commit -m "docs(readme): document Linux in-game Check for Updates and self-updater"
```
