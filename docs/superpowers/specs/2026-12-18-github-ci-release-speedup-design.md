# GitHub Release CI 5× Speedup Design

**Date:** 2026-12-18
**Branch / Worktree:** `perf/0.4.39-speedups` (`C:/Users/fsop1/doa4/wt-0439-speedups`, parallel to `0.4.39` commit `8c763e3c`)

## Intent & Why

Today (`Netplay release` run `50133924710`), publishing a new release takes **30m 02s** wall-clock because four parallel jobs all run completely uncached and under-parallelized:
- `build` (Windows, `windows-2025-vs2026`): **27m 46s** (SDK clone 1m51s, LLVM unpack 1m11s, CMake config 2m13s, SDK build 6m15s, `rollback_patch.py` 48s, 168 recomp TUs `-j 2` 4m00s, 266 host TUs `-j 2` 6m21s, uncached ThinLTO link 3m03s).
- `host-tests` (Windows): **25m 57s** (195 `.bat` scripts on 1 runner at `--jobs 3`, MSVC `link.exe`, ~1,000 redundant `/O2` compilations).
- `build-linux` (Linux, `ubuntu-22.04`): **24m 51s** (SDK clone 1m31s, apt 1m17s, SDK build 4m47s, `rollback_patch.py` 47s, recomp `-j 2` 4m00s, host `-j 2` 6m02s, uncached ThinLTO link 4m27s).
- `netplay-tool-tests` (Windows, 3 shards): **8m 42s** (248 tests run serially inside each shard).

Target: **5× faster GitHub releases (~30m → ≤6m)** — fast out-of-the-box on free GitHub-hosted runners AND clearing 5×–10× even on fresh-PGO releases when opting into a self-hosted runner on the user's Ryzen 7 9800X3D PC.

## Goals, Non-Goals, Anti-Goals

- **Goals:**
  - Cut `host-tests` from ~26m to **~2.5–4m** via sharding (`--shard K/6`), cached LLVM + SDK, and faster linking (`lld-link`) / `sccache`.
  - Cut `netplay-tool-tests` from ~8m42s to **~2m** via process-isolated sub-sharding (`NP_TOOLS_JOBS=2`) + 4 shards.
  - Cut `build` and `build-linux` on free GitHub runners via:
    - `actions/cache@v4` for LLVM 23.1.4, `rexglue-sdk` checkout + submodules, `ccache`, and ThinLTO cache (`lto_cache`).
    - Scoping `DOA4_RELEASE_TAG` / `DOA4_RELEASE_PORT_COMMIT` / `DOA4_RELEASE_SDK_COMMIT` / `DOA4_RELEASE_REPO` / `DOA4_RELEASE_CHANNEL` to only the 5 TUs that read them (keeping ~260 host TUs cache-stable across commits).
    - Building `dead_or_alive_4_common` at `-j 4` (full runner cores) before building `dead_or_alive_4` (recomp TUs + link) at `-j 2`.
    - Parallelizing `tools/rollback_patch.py` across CPU cores (~48s → ~10–15s).
  - Add an opt-in repository variable switch (`vars.USE_SELF_HOSTED_BUILD == 'true'`, default `false`) that routes `build` and `build-linux` to self-hosted runners (`[self-hosted, windows, x64, doa4]` and `[self-hosted, linux, x64, doa4]`) using all available cores and persistent local caches, plus concise setup docs (`docs/SELF_HOSTED_RUNNER.md`, noting Ubuntu 22.04 container for Linux GLIBC ≤ 2.35 floor).
- **Non-Goals:**
  - Dropping PGO, ThinLTO, ABI floor checks, or any host/tool test.
  - Changing `.github/workflows/netplay-release.yml`'s strict `PUBLISH RULE` (no `workflow_dispatch`, draft release with importer pin).
  - Requiring a self-hosted runner (free GitHub-hosted runners remain the default).
- **Anti-Goals:**
  - Breaking Ubuntu 22.04 ABI floor (`GLIBC <= 2.35`, `GLIBCXX <= 3.4.30`) on self-hosted Linux builds.
  - Weakening compiler/PGO optimization flags or altering output binary behavior.
  - Introducing flaky timing failures in parallelized `test_np_tools.py` or sharded `run_host_tests.py` (`SERIAL_ONLY = ("rp_meet",)` stays isolated).

## Constraints

- `tests/tools/test_release_tools.py` strictly checks `netplay-release.yml` (PGO wiring, `cmd.exe` replay of `Configure and build`, `LLVM 23.1.4` step name, `build-linux` ABI checks, `PUBLISH RULE`, `Importer pin` + `--draft`), `CMakeLists.txt` (`# ---- rpo release build ----` guards), and `run_host_tests.py`. All existing invariants stay intact; tests explicitly checking `runs-on: ubuntu-22.04` are updated to verify `ubuntu-22.04` remains the cloud default.
- `test_pgo_wiring_cmd` executes `Configure and build` up to `cmake --preset`: adding `-DCMAKE_C_COMPILER_LAUNCHER` / `-DCMAKE_CXX_COMPILER_LAUNCHER` works cleanly without changing `CMAKE_C_FLAGS` / `CMAKE_CXX_FLAGS`.
- Self-hosted runners only execute on `push: branches: [main]` and `tags: ['netplay-publish-*']` (never untrusted PRs).

## Approaches Considered

1. **Approach A — Full cloud CI optimization + opt-in `USE_SELF_HOSTED_BUILD` switch (Selected)**
   - Delivers **~4–6 min (5–7×)** on free GitHub runners (warm PGO), **~8–10 min (~3.3×)** on free GitHub runners (fresh PGO), and **~3–5 min (6–10×)** on the user's 9800X3D PC even with fresh PGO, with instant cloud fallback.
2. **Approach B — Cloud CI optimization only**
   - Slightly simpler YAML, but capped at ~8–10 min on fresh-PGO releases by GitHub's 4-vCPU limit.
3. **Approach C — Self-hosted runners only**
   - Fastest, but releases stall when the PC is off and loses cloud fallback.

## Design

### 1. Faster Host-TU Cache Stability & Parallel `rollback_patch.py`
- **`CMakeLists.txt`:** Keep `DOA4_RELEASE_TAG`, `DOA4_RELEASE_REPO`, `DOA4_RELEASE_CHANNEL`, `DOA4_RELEASE_PORT_COMMIT`, `DOA4_RELEASE_SDK_COMMIT` on `dead_or_alive_4` (`src/main.cpp`) and apply them via `set_source_files_properties(...)` ONLY to the 4 `dead_or_alive_4_common` TUs that read them (`src/doa4_doa2u_importer_game.cpp`, `src/doa4_menu.cpp`, `src/doa4_updater.cpp`, `src/net/np_session.cpp`), instead of all 266 host TUs. (`DOA4_RPO_RELEASE` and `DOA4_RPO_BUILD_ID` remain untouched inside `# ---- rpo release build ----`.)
- **`tools/rollback_patch.py`:** Parallelize `patch_recomp()` across `ProcessPoolExecutor` (`max_workers=min(8, os.cpu_count())`, disabled via `ROLLBACK_PATCH_JOBS=1` or when `< 8` files), preserving exact deterministic sorted aggregation of counts, outputs, and errors.

### 2. Sharded `host-tests` (`--shard K/N`) + `lld-link` Option
- **`tools/run_host_tests.py`:**
  - Add `--shard K/N` (1 <= K <= N, validated cleanly; also honored via `HOST_TESTS_SHARD` env var): partitions `_schedule_order(names)` round-robin so every shard gets an even spread of `SLOW_FIRST` heavy tests; `SERIAL_ONLY` (`rp_meet`) still runs serially on its assigned shard after parallel tests finish.
  - Add `--lld` flag (or `DOA4_HOST_TESTS_LLD=1`): writes a small `clang-cl.cmd` shim into a temporary shim dir prepended via `DOA4_LLVM_BIN`? Careful: `run_*_test.bat` runs `clang-cl` from `DOA4_LLVM_BIN`! Even cleaner: `clang-cl` natively honors the `CL` environment variable? No, `clang-cl` honors `_CL_` (MSVC-compatible env var appended to `clang-cl` args!) — we will verify `_CL_=-fuse-ld=lld` works with `clang-cl` 23.1.4 (including `suitconv_fp_scan.py`!). If `_CL_` works, zero `.bat` files need editing; otherwise `sccache` + sharding alone already cuts `host-tests` from 26m to ~3.5m!
- **`tests/host/run_afs_overlay_test.bat`:** Fix the one hardcoded `VsDevCmd.bat` line to respect `DOA4_VSDEVCMD` (like the other 194 `.bat` scripts) so `_prepare_vsdev_noop` skips redundant `VsDevCmd.bat` startup.

### 3. Sub-Sharded Parallel `tests/tools/test_np_tools.py`
- **`tests/tools/test_np_tools.py`:** Add `NP_TOOLS_JOBS=<N>` (default `1` for backwards compatibility): when `N > 1` (and not already a child worker), partitions the shard's resolved `tests` list round-robin into `N` disjoint sub-slices and launches `N` child `python -I tests/tools/test_np_tools.py` processes in parallel (each with its own isolated `TEMP`/`TMP` directory and `NP_TOOLS_SUBSHARD=k/N`), streaming failures cleanly and summing exact `checks` / `failures` totals.

### 4. Cached, Parallelized `.github/workflows/netplay-release.yml` + Self-Hosted Switch
- **`build` (Windows) & `build-linux` (Linux):**
  - `runs-on:` defaults to `windows-2025-vs2026` / `ubuntu-22.04`, switching to `["self-hosted","windows","x64","doa4"]` / `["self-hosted","linux","x64","doa4"]` when `vars.USE_SELF_HOSTED_BUILD == 'true'`.
  - Cache **LLVM 23.1.4** (`C:\LLVM` on Windows, keyed on `llvm-23.1.4-win-x64`; skipped if already installed on self-hosted) and **apt packages** (`/var/cache/apt/archives` on Linux; skipped if `clang-23` already present).
  - Cache **`rexglue-sdk` checkout + submodules** keyed on `hashFiles('doa4-recomp/netplay_sdk.txt')`.
  - Install/enable **`ccache`** (Windows + Linux) and cache `ccache` dir + `lto_cache` (`actions/cache@v4`, keyed on OS + SDK hash + PGO source hash with fallback restore-keys).
  - Build **`dead_or_alive_4_common`** at `-j <all_cores>` (4 on cloud, `nproc` on self-hosted) BEFORE `dead_or_alive_4` (at `-j 2` on 4-vCPU cloud runners, `-j <half_cores>` on self-hosted runners with >=32 GB RAM).
  - On self-hosted runners (`vars.USE_SELF_HOSTED_BUILD == 'true'`), skip `actions/cache` round-trips and use persistent local `ccache` + `lto_cache` dirs.
- **`host-tests`:** Matrix `shard: [1, 2, 3, 4, 5, 6]`, cached LLVM 23.1.4 + cached `rexglue-sdk`, runs `python -I tools/run_host_tests.py --jobs 4 --shard ${{ matrix.shard }}/6` (with `--lld` if verified).
- **`netplay-tool-tests`:** Matrix `shard: [1, 2, 3, 4]` with `NP_TOOLS_JOBS=2`.
- **`docs/SELF_HOSTED_RUNNER.md`:** Concise guide to register Windows + Ubuntu 22.04 (Docker/WSL2) runners on the user's 9800X3D PC and flip `USE_SELF_HOSTED_BUILD=true`.

### 5. Verification Plan
- Unit & workflow tests: `python -I tests/tools/test_release_tools.py` (including new tests for `run_host_tests.py --shard`, `test_np_tools.py` `NP_TOOLS_JOBS`, `rollback_patch.py` byte-exact parallel output, CMake scoped release defines, and `netplay-release.yml` caching + self-hosted toggle).
- Real local benchmarks:
  - `tools/rollback_patch.py` serial vs parallel timing + byte-exact SHA-256 diff across all 342 files.
  - `tests/tools/test_np_tools.py` serial vs `NP_TOOLS_JOBS=4` timing on shard `1/4`.
  - `tools/run_host_tests.py --shard 1/6 --jobs 4` timing + `_CL_=-fuse-ld=lld` verification.
  - Incremental `dead_or_alive_4` build verifying changing `DOA4_RELEASE_PORT_COMMIT` only recompiles 5 TUs (not 266!).
