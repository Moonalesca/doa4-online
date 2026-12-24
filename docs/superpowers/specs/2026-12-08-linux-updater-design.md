# Linux In-Game Updater & Check for Updates Design

**Date:** 2026-12-08  
**Branch:** `linux-updater` (branched from `fork/main` at `f28ad2bc`, `0.4.24`)

## Intent & Why

Enable the in-game **Check for Updates** button, self-updater, and start-up update notice in native Linux x86-64 builds, matching Windows UX. Linux releases already publish `DOA4-<tag>-Linux-x64.tar.gz` (containing `dead_or_alive_4`, bundled `.so` files and intra-dir SONAME symlinks, and an inner `SHA256SUMS.txt`) plus `SHA256SUMS-linux.txt` alongside Windows assets on GitHub Releases, but `main` still stubs out `LinuxHttpGet` and disables `may_install` on Linux.

## Goals, Non-Goals & Anti-Goals

- **Goals:**
  - Start-up update notice (`CheckOnly` / `StartCheckOnly`) queries GitHub Releases over HTTPS on Linux and reports when a newer Linux release is available.
  - Pressing **Check for Updates** in Esc menu -> Online tab downloads `SHA256SUMS-linux.txt` and `DOA4-<tag>-Linux-x64.tar.gz`, verifies the archive SHA-256 before extraction, extracts into `update_new/unpacked`, verifies every manifest file against the inner `SHA256SUMS.txt`, and atomically swaps binaries, libraries, and `.so` SONAME symlinks with full rollback on failure.
  - Self-built Linux games (`dev`) use the same two-press confirm flow and `.dev` backup suffix as Windows.
  - Clicking **Restart game** after a Linux update launches the newly installed `dead_or_alive_4` rather than the renamed `dead_or_alive_4.old` / `.dev` that `/proc/self/exe` resolves to.
  - Next start cleans up Linux `.old` files and stale `update_new/` via `CleanUpAtStart`.
  - `GameEnv().get` also provides working HTTPS on Linux for the DOA2U importer downloader.
- **Non-Goals:**
  - Silent unattended auto-install at startup (user explicitly clicks **Check for Updates** to download/install, matching Windows).
  - Changing the GitHub Release archive layout or adding new `.so` runtime dependencies.
  - RecompLauncher behavior change (when `RECOMPLAUNCHER=1`, updates stay refused first).
- **Anti-Goals:**
  - Breaking the Ubuntu 22.04 ABI floor (`GLIBC <= 2.35`, `GLIBCXX <= 3.4.30`) or introducing distro TLS/OpenSSL `.so` mismatches.
  - Following redirects to non-GitHub hosts or invoking a shell (`system()` / `popen()`).
  - Leaving a half-swapped install or non-executable `dead_or_alive_4` if extraction or symlink swap fails.

## Constraints

- Zero extra linked shared libraries: use system `curl` and `tar` via `fork` + `execvp` (no shell).
- Match existing Linux release assets staged by `tools/release_stage_linux.py`: `SHA256SUMS-linux.txt` and `DOA4-<tag>-Linux-x64.tar.gz` with inner `SHA256SUMS.txt` and `LIB_PREFIXES = ("librex", "libSDL3", "libTracyClient", "libc++", "libunwind")`.
- Preserve `updater::kFiles` in `src/doa4_updater.h` unchanged (pinned by `tests/tools/test_release_tools.py`).
- All POSIX host test sources must pass `tools/run_host_tests_posix.py` (`msvc_calls` allowlist for `_exit`, no Windows headers outside `_WIN32` blocks) and `tests/tools/test_release_tools.py`.
- Both Windows (`clang-cl`) and Linux (`clang++-23` in WSL Ubuntu-24.04) host tests must compile and pass.

## Approaches Considered

1. **`curl` + `tar` via `fork`/`execvp` against existing `.tar.gz` + `SHA256SUMS-linux.txt` (Selected)**  
   Builds on unmerged `linux-release` commit `c1db0296`, hardened for redirect host enforcement, cancellation responsiveness, streaming SHA-256, rollback-safe symlink swapping, `tar` stderr capture, and post-update `np::restart::Relaunch` path resolution. Zero new `.so` ABI dependencies, works immediately against already-published `alpha-v0.4.24` releases. Requires `curl` and `tar` on PATH (preinstalled on Ubuntu/Debian/SteamOS/Fedora/Arch; clear error message if missing).
2. **Link `libcurl` + `OpenSSL` + `libarchive` into `dead_or_alive_4` (Rejected)**  
   Eliminates external CLI dependency, but violates the portable Ubuntu 22.04 ABI floor and introduces OpenSSL/libcurl soname clashes across SteamOS/Fedora/Arch/Debian.
3. **Publish loose Linux `.so` files on GitHub Releases like Windows DLLs (Rejected)**  
   Duplicates ~20 assets per release, loses `.so` SONAME symlinks and executable permissions on GitHub Releases, and breaks compatibility with already-published releases.

## Decisions & Architecture

- **Streaming SHA-256 (`src/doa4_sha256.h`, `src/doa4_sha256.cpp`):** Add `doa4::Sha256Hasher` (`Update`, `Finish`) so `Sha256File` on Linux hashes in 64 KB chunks instead of loading the entire `.tar.gz` / ELF into memory.
- **Linux HTTPS (`src/doa4_updater.cpp`):** `LinuxHttpGet` validates `https://` + `HostAllowed(host)` before every hop using pure helpers `ParseHttpsHost` and `ParseHttpResponseHead`, runs `curl` with `--max-redirs 0 --include --proto =https` in a manual redirect loop (up to 5 hops), skips `1xx` and proxy `Connection established` header blocks, rejects non-200 status and `Content-Length` mismatches, streams body chunks to `sink`, and uses `poll()` so `g_cancel` terminates `curl` promptly during `Shutdown`.
- **Linux Archive & Swap (`src/doa4_updater.h`, `src/doa4_updater.cpp`):**
  - `Platform { kWindows, kLinux }`, `kLinuxSumsName = "SHA256SUMS-linux.txt"`, `ValidLinuxUpdateFileName`, `Env::platform`, `Env::extract_tar`, `Env::may_install = true`, `CleanUpAtStart(..., may_install = true)`.
  - `LinuxExtractTar` runs `tar -xzf <archive> -C <dest> --no-same-owner`, captures `stderr` into `*error`, and reports `"tar is not installed"` on exit 127.
  - `VerifyAndSwap` on `Platform::kLinux` verifies every manifest entry is a regular file matching inner `SHA256SUMS.txt`, ensures `dead_or_alive_4` has `0755` permissions on POSIX, discovers valid intra-dir `.so` symlinks in `staging` whose targets are valid bundled libs in `staging`, and swaps all regular files + symlinks in one `RenameNoReplace` sequence with full reverse rollback on any failure.
  - `DeleteOldFiles` cleans up both Windows and Linux `.old` entries (checking `symlink_status` so symlinks are never followed).
- **Post-Update Restart (`src/net/np_restart.h`, `src/net/np_restart.cpp`):** Add pure `ResolveRelaunchExe(const fs::path& exe)` that strips trailing `" (deleted)"` and `.old`/`.dev` suffixes when the unsuffixed regular file sibling exists, and use it in Linux `Relaunch()`.
- **Tooling, Tests & Docs:** Register `_exit` in `PORTABLE_CALLS` in `tools/run_host_tests_posix.py`; expand `tests/host/updater_refusal_host_test.cpp` (fixing platform defaults on existing Windows fixtures and adding full Linux updater, redirect/header parser, symlink swap/rollback, and real POSIX `tar`/`curl` refusal tests) and `tests/host/np_restart_host_test.cpp`; update Linux updating notes in `README.md`.
