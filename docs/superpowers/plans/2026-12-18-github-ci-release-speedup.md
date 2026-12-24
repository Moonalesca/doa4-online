# GitHub Release CI 5× Speedup Implementation Plan

> **For agentic workers:** REQUIRED SUB-SKILL: Use superpowers:subagent-driven-development (recommended) or superpowers:executing-plans to implement this plan task-by-task. Steps use checkbox (`- [ ]`) syntax for tracking.

**Goal:** Cut GitHub release wall-clock time (`netplay-release.yml`) by 5× (~30m → ≤6m on warm-PGO cloud / 3–5m on self-hosted 9800X3D) without weakening PGO, ThinLTO, ABI checks, or test coverage.

**Architecture:** Eliminate uncached redundant work across every critical-path job (`build`, `build-linux`, `host-tests`, `netplay-tool-tests`): scope commit-varying release defines to the 5 TUs that read them, parallelize `rollback_patch.py`, build `dead_or_alive_4_common` at full runner cores before `dead_or_alive_4`, add `--shard K/N` + `_CL_=-fuse-ld=lld -Qunused-arguments` to `run_host_tests.py`, add process-isolated `NP_TOOLS_JOBS` sub-sharding to `test_np_tools.py`, wire `actions/cache@v4` (LLVM, SDK, `ccache`, `lto_cache`) into `netplay-release.yml`, and add an opt-in `vars.USE_SELF_HOSTED_BUILD == 'true'` switch with setup docs.

**Tech Stack:** GitHub Actions YAML, CMake/Ninja, `ccache`, `lld-link`, Python 3 (`concurrent.futures`, `subprocess`), Windows Batch.

**Spec:** `docs/superpowers/specs/2026-12-18-github-ci-release-speedup-design.md`

## Global Constraints

- `.github/workflows/netplay-release.yml` preserves its strict `PUBLISH RULE` (no `workflow_dispatch`, draft release with `Importer pin`, exact `LLVM 23.1.4` step name, `pgo_source_id.py` wiring verified by `test_pgo_wiring_cmd` under real `cmd.exe`, and `build-linux` GLIBC ≤ 2.35 / GLIBCXX ≤ 3.4.30 checks).
- Free GitHub-hosted runners (`windows-2025-vs2026` and `ubuntu-22.04`) remain the default when `vars.USE_SELF_HOSTED_BUILD` is unset or not `'true'`.
- `tools/rollback_patch.py` parallel execution must produce 100% byte-identical output and identical counts/errors to serial execution.
- `SERIAL_ONLY = ("rp_meet",)` in `tools/run_host_tests.py` continues to run alone after parallel tests on its assigned shard.
- All `tests/tools/test_release_tools.py` checks pass with 0 failures.

## Review Focus

- `rollback_patch.py` parallel worker failure or `ROLLBACK_PATCH_JOBS=1` fallback: worker exceptions or count mismatches must still fail cleanly with exact diagnostic counts, and Windows `spawn` pickling must work under `python -I` (pinned in Task 1).
- `run_host_tests.py --shard K/N` edge cases: invalid shard strings (`0/6`, `7/6`, `abc`, `1/0`), `--shard` combined with `--only`, and verifying union of shards `1/N..N/N` equals exact full runner set with zero duplicates or omissions (pinned in Task 2).
- `test_np_tools.py` with `NP_TOOLS_JOBS > 1`: child failures, non-zero exit codes, and summing `checks`/`failures` accurately across sub-shards without infinite recursion (pinned in Task 3).
- `netplay-release.yml` `test_pgo_wiring_cmd` replay under real `cmd.exe`: adding `-DCMAKE_C_COMPILER_LAUNCHER=ccache` / `CCACHE_DIR` must NOT alter `CMAKE_C_FLAGS` / `CMAKE_CXX_FLAGS` or break `test_pgo_workflow_wiring` / `test_rpo_release_workflow_option` (pinned in Task 4).
- Self-hosted Linux runner ABI floor: `docs/SELF_HOSTED_RUNNER.md` must instruct running the Linux self-hosted runner inside an Ubuntu 22.04 container so GLIBC ≤ 2.35 never regresses on an Ubuntu 24.04 WSL2 host (pinned in Task 4).

---

### Task 1: Scope Release Macros in `CMakeLists.txt` & Parallelize `tools/rollback_patch.py`

**Files:**
- Modify: `CMakeLists.txt:442-456`
- Modify: `tools/rollback_patch.py:614-815, 1088-1135`
- Test: `tests/tools/test_release_tools.py`

**Interfaces:**
- Produces:
  - In `CMakeLists.txt`: `DOA4_RELEASE_TAG`, `DOA4_RELEASE_REPO`, `DOA4_RELEASE_CHANNEL`, `DOA4_RELEASE_PORT_COMMIT`, `DOA4_RELEASE_SDK_COMMIT` applied ONLY to target `dead_or_alive_4` (`src/main.cpp`) and via `set_source_files_properties` to `src/doa4_doa2u_importer_game.cpp`, `src/doa4_menu.cpp`, `src/doa4_updater.cpp`, `src/net/np_session.cpp` (leaving ~260 other `dead_or_alive_4_common` TUs invariant to commit SHA changes).
  - In `tools/rollback_patch.py`: `patch_recomp(names, data, expect, hooked_subs=None, jobs=None)` uses `ProcessPoolExecutor` when `jobs > 1` (default `min(8, os.cpu_count() or 1)`, overridden by `ROLLBACK_PATCH_JOBS` env var, serial when `< 8` files or `jobs == 1`), returning the exact same `(new, changed, counts)` structure.

- [ ] **Step 1: Write failing tests in `tests/tools/test_release_tools.py`**

Add `test_ci_scoped_release_defines_and_parallel_rollback_patch(root)` checking:
- `CMakeLists.txt` does NOT attach `DOA4_RELEASE_PORT_COMMIT` to all of `dead_or_alive_4_common` via `target_compile_definitions`, and DOES attach `DOA4_RELEASE_TAG` / `DOA4_RELEASE_PORT_COMMIT` / `DOA4_RELEASE_SDK_COMMIT` to `dead_or_alive_4` and the exact 4 host files via `set_source_files_properties`.
- `tools/rollback_patch.py` `patch_recomp` accepts `jobs=` parameter (`inspect.signature`), and running `patch_recomp` with `jobs=1` vs `jobs=2` on synthetic recomp files produces byte-identical outputs and counts.

- [ ] **Step 2: Run targeted test to verify RED**

Run: `$env:RELEASE_TOOLS_ONLY='test_ci_scoped'; python -I tests/tools/test_release_tools.py`
Expected: FAIL.

- [ ] **Step 3: Implement scoped release defines in `CMakeLists.txt` and parallel `patch_recomp` in `tools/rollback_patch.py`**

- In `CMakeLists.txt:450-455`: apply `DOA4_RELEASE_*` defines to `dead_or_alive_4` via `target_compile_definitions`, and to `src/doa4_doa2u_importer_game.cpp`, `src/doa4_menu.cpp`, `src/doa4_updater.cpp`, `src/net/np_session.cpp` via `set_source_files_properties(... APPEND PROPERTY COMPILE_DEFINITIONS ...)`.
- In `tools/rollback_patch.py`: extract top-level picklable `_patch_one_recomp(args)` helper for a single `(name, text, hooked_subs)` item and dispatch across `ProcessPoolExecutor(max_workers=njobs)` inside `patch_recomp()` (defaulting `jobs` from `ROLLBACK_PATCH_JOBS` env or `min(8, os.cpu_count() or 1)`, falling back to serial when `jobs <= 1` or `len(names) < 8`), merging results in `names` order.

- [ ] **Step 4: Run targeted tests to verify GREEN**

Run: `$env:RELEASE_TOOLS_ONLY='test_ci_scoped,test_rpo_'; python -I tests/tools/test_release_tools.py`
Expected: PASS (0 failures).

- [ ] **Step 5: Commit Task 1**

```bash
git add CMakeLists.txt tools/rollback_patch.py tests/tools/test_release_tools.py
git commit -m "perf(build): scope release commit defines to 5 TUs and parallelize rollback_patch.py"
```

---

### Task 2: Sharded & `lld-link` `tools/run_host_tests.py` and `run_afs_overlay_test.bat` Fix

**Files:**
- Modify: `tools/run_host_tests.py`
- Modify: `tests/host/run_afs_overlay_test.bat`
- Test: `tests/tools/test_release_tools.py`

**Interfaces:**
- Produces:
  - `tools/run_host_tests.py`:
    - Pure helper `select_shard(names, shard_spec)` parsing `"K/N"` (`1 <= K <= N`, raising `ValueError` on invalid specs) and returning round-robin slice of `_schedule_order(names)` so every shard receives balanced `SLOW_FIRST` tests.
    - CLI options `--shard K/N` (also reads `HOST_TESTS_SHARD` env var when `--shard` omitted) and `--lld` (also reads `DOA4_HOST_TESTS_LLD=1`; appends `-fuse-ld=lld -Qunused-arguments` to `_CL_` in child env on Windows).
  - `tests/host/run_afs_overlay_test.bat`: respects `DOA4_VSDEVCMD` like all other 194 runners.

- [ ] **Step 1: Write failing tests in `tests/tools/test_release_tools.py`**

Add `test_host_tests_shard_and_lld(root)` checking:
- `run_host_tests.select_shard(names, "K/6")` for K=1..6 partitions `names` cleanly with zero overlap, exact full union, and distributes `SLOW_FIRST` runners across shards.
- Invalid shard specs (`"0/6"`, `"7/6"`, `"1/0"`, `"bad"`) raise `ValueError` and CLI returns exit 1.
- `run_host_tests.py --shard 1/2 --dir <tmp>` runs only shard 1's runners and exits 0; `--lld` sets `-fuse-ld=lld` and `-Qunused-arguments` in child `_CL_` env.
- `tests/host/run_afs_overlay_test.bat` checks `if not defined DOA4_VSDEVCMD` and calls `"%DOA4_VSDEVCMD%"`.

- [ ] **Step 2: Run targeted test to verify RED**

Run: `$env:RELEASE_TOOLS_ONLY='test_host_tests_shard'; python -I tests/tools/test_release_tools.py`
Expected: FAIL.

- [ ] **Step 3: Implement `select_shard`, `--shard`, `--lld` in `tools/run_host_tests.py` and fix `run_afs_overlay_test.bat`**

- Add `select_shard(names, shard_spec)` and `_lld_env(env)` in `tools/run_host_tests.py`.
- Wire `--shard` (or `HOST_TESTS_SHARD`) after `--only` filtering, keeping `SERIAL_ONLY` runners executed serially after parallel runners on their assigned shard.
- Wire `--lld` (or `DOA4_HOST_TESTS_LLD=1`) on Windows to append `-fuse-ld=lld -Qunused-arguments` to `_CL_`.
- Update `tests/host/run_afs_overlay_test.bat:4` to `if not defined DOA4_VSDEVCMD set "DOA4_VSDEVCMD=..."` + `call "%DOA4_VSDEVCMD%" -arch=amd64 -host_arch=amd64 >nul 2>&1`.

- [ ] **Step 4: Run targeted tests to verify GREEN**

Run: `$env:RELEASE_TOOLS_ONLY='test_host_tests_shard,test_runner_,test_runners_,test_table_'; python -I tests/tools/test_release_tools.py`
Expected: PASS (0 failures).

- [ ] **Step 5: Commit Task 2**

```bash
git add tools/run_host_tests.py tests/host/run_afs_overlay_test.bat tests/tools/test_release_tools.py
git commit -m "perf(ci): add --shard and --lld to run_host_tests.py and fix run_afs_overlay_test.bat VsDevCmd"
```

---

### Task 3: Process-Isolated `NP_TOOLS_JOBS` Sub-Sharding in `tests/tools/test_np_tools.py`

**Files:**
- Modify: `tests/tools/test_np_tools.py:11474-11518`
- Test: `tests/tools/test_release_tools.py`

**Interfaces:**
- Produces:
  - In `tests/tools/test_np_tools.py`:
    - `NP_TOOLS_JOBS=<N>` env var (int >= 1, default 1): when `N > 1` and `NP_TOOLS_SUBSHARD` is unset, spawns `min(N, len(tests))` parallel child `python -I tests/tools/test_np_tools.py` processes, each with its own fresh `TEMP`/`TMP` directory, `NP_TOOLS_SUBSHARD=k/M`, and `NP_TOOLS_JOBS=1` (preventing recursion).
    - Parses each child's final `"{checks} checks, {failures} failures"` line, prints failing child output, sums totals, prints combined `"{total_checks} checks, {total_failures} failures"`, and exits 1 if any child failed or returned non-zero or ran 0 checks.

- [ ] **Step 1: Write failing test in `tests/tools/test_release_tools.py`**

Add `test_np_tools_parallel_jobs(root)` running `tests/tools/test_np_tools.py` with `NP_TOOLS_ONLY=test_rpo_vectors` (or a fast subset of 4 pure tests) under `NP_TOOLS_JOBS=1` vs `NP_TOOLS_JOBS=2`, asserting:
- Both exit 0 and report the exact same total `checks` count and `0 failures`.
- Invalid `NP_TOOLS_JOBS=0` or `NP_TOOLS_JOBS=abc` exits 1 with `"FAIL invalid NP_TOOLS_JOBS"`.

- [ ] **Step 2: Run targeted test to verify RED**

Run: `$env:RELEASE_TOOLS_ONLY='test_np_tools_parallel'; python -I tests/tools/test_release_tools.py`
Expected: FAIL.

- [ ] **Step 3: Implement `NP_TOOLS_JOBS` + `NP_TOOLS_SUBSHARD` in `tests/tools/test_np_tools.py`**

- Parse and validate `NP_TOOLS_SUBSHARD` (`k/M`, round-robin slicing after `NP_TOOLS_SHARD`) and `NP_TOOLS_JOBS` (`>= 1`).
- When `jobs > 1` and `not subshard` and `len(tests) > 1`: run `min(jobs, len(tests))` children concurrently via `ThreadPoolExecutor`, each with its own `tempfile.mkdtemp(prefix="np_tools_w_")` as `TEMP`/`TMP`, `NP_TOOLS_JOBS=1`, `NP_TOOLS_SUBSHARD=f"{k}/{workers}"`, summing `checks` and `failures` and propagating any non-zero exit code.

- [ ] **Step 4: Run targeted test to verify GREEN**

Run: `$env:RELEASE_TOOLS_ONLY='test_np_tools_parallel'; python -I tests/tools/test_release_tools.py`
Expected: PASS (0 failures).

- [ ] **Step 5: Commit Task 3**

```bash
git add tests/tools/test_np_tools.py tests/tools/test_release_tools.py
git commit -m "perf(ci): add process-isolated NP_TOOLS_JOBS parallel sub-sharding to test_np_tools.py"
```

---

### Task 4: Cached & Self-Hosted-Ready `.github/workflows/netplay-release.yml` + `docs/SELF_HOSTED_RUNNER.md`

**Files:**
- Modify: `.github/workflows/netplay-release.yml`
- Create: `docs/SELF_HOSTED_RUNNER.md`
- Modify: `tests/tools/test_release_tools.py` (update `test_netplay_release_linux_job` for the `ubuntu-22.04` default expression + add `test_netplay_release_ci_speedups`)

**Interfaces:**
- Consumes:
  - Task 1: Scoped `DOA4_RELEASE_*` defines, parallel `rollback_patch.py`.
  - Task 2: `tools/run_host_tests.py --shard K/6 --lld`.
  - Task 3: `tests/tools/test_np_tools.py` with `NP_TOOLS_JOBS=2`.
  - Project 1: ThinLTO cache (`/lldltocache:` / `--thinlto-cache-dir`).
- Produces:
  - `.github/workflows/netplay-release.yml`:
    - `build` and `build-linux`: opt-in `vars.USE_SELF_HOSTED_BUILD == 'true'` runner switch (defaulting to `windows-2025-vs2026` / `ubuntu-22.04`), `actions/cache@v4` for LLVM 23.1.4, `rexglue-sdk` checkout + submodules, `ccache`, and `lto_cache` (skipped on self-hosted runners which use persistent local caches), `dead_or_alive_4_common` built at full runner cores before `dead_or_alive_4`, and `-DCMAKE_C_COMPILER_LAUNCHER=ccache -DCMAKE_CXX_COMPILER_LAUNCHER=ccache` (without changing `CMAKE_C_FLAGS` / `CMAKE_CXX_FLAGS` so `test_pgo_wiring_cmd` passes!).
    - `host-tests`: `matrix.shard: [1, 2, 3, 4, 5, 6]`, cached LLVM 23.1.4 + cached `rexglue-sdk`, runs `python -I tools/run_host_tests.py --jobs 4 --lld --shard ${{ matrix.shard }}/6`.
    - `netplay-tool-tests`: `matrix.shard: [1, 2, 3, 4]` with `NP_TOOLS_JOBS=2`.
  - `docs/SELF_HOSTED_RUNNER.md`: setup instructions for Windows + Ubuntu 22.04 Docker container (preserving GLIBC ≤ 2.35 floor) + enabling `USE_SELF_HOSTED_BUILD=true`.

- [ ] **Step 1: Write failing tests in `tests/tools/test_release_tools.py`**

Add `test_netplay_release_ci_speedups(root)` checking:
- `netplay-release.yml` caches LLVM 23.1.4, `rexglue-sdk`, `ccache`, and `lto_cache` via `actions/cache@v4`.
- `build` and `build-linux` build `dead_or_alive_4_common` before `dead_or_alive_4` and support `vars.USE_SELF_HOSTED_BUILD == 'true'` defaulting to `windows-2025-vs2026` / `ubuntu-22.04`.
- `host-tests` shards across 6 runners (`--shard ${{ matrix.shard }}/6`, `--lld`) with cached LLVM + SDK.
- `netplay-tool-tests` sets `NP_TOOLS_JOBS=2` across 4 shards.
- `docs/SELF_HOSTED_RUNNER.md` exists and documents `USE_SELF_HOSTED_BUILD` and Ubuntu 22.04 (`GLIBC <= 2.35`).

- [ ] **Step 2: Run targeted test to verify RED**

Run: `$env:RELEASE_TOOLS_ONLY='test_netplay_release_ci_speedups'; python -I tests/tools/test_release_tools.py`
Expected: FAIL.

- [ ] **Step 3: Update `.github/workflows/netplay-release.yml`, create `docs/SELF_HOSTED_RUNNER.md`, and update `test_netplay_release_linux_job`**

- Edit `.github/workflows/netplay-release.yml` keeping every PGO / `Importer pin` / `--draft` / ABI-floor / `LLVM 23.1.4` invariant intact:
  - Note for `test_pgo_wiring_cmd`: keep `Configure and build` lines up to `cmake --preset win-amd64-release ...` exact with `CMAKE_C_FLAGS` / `CMAKE_CXX_FLAGS` unchanged; pass `-DCMAKE_C_COMPILER_LAUNCHER=%DOA4_CCACHE% -DCMAKE_CXX_COMPILER_LAUNCHER=%DOA4_CCACHE%` (when `ccache` is installed) and `CCACHE_SLOPPINESS=pch_defines,time_macros,include_file_mtime,include_file_ctime` via job/step `env:`!
  - Note for `test_pgo_llvm_version_agrees`: keep exactly 1 step named `- name: LLVM 23.1.4` and all `llvmorg-23.1.4` URLs matching.
- Create `docs/SELF_HOSTED_RUNNER.md`.
- Update `test_netplay_release_linux_job` line 5884 to assert `'ubuntu-22.04'` is the default cloud runner in `build-linux`'s `runs-on:`.

- [ ] **Step 4: Run full `test_release_tools.py` suite to verify GREEN**

Run: `python -I tests/tools/test_release_tools.py`
Expected: PASS (0 failures across all ~2,670+ checks, including `test_pgo_wiring_cmd` under real `cmd.exe`!).

- [ ] **Step 5: Commit Task 4**

```bash
git add .github/workflows/netplay-release.yml docs/SELF_HOSTED_RUNNER.md tests/tools/test_release_tools.py
git commit -m "perf(ci): cache LLVM/SDK/ccache/LTO, shard host-tests, parallelize tool tests, add self-hosted switch"
```

---

### Task 5: Local Benchmarks, Incremental Commit Rebuild Proof & Whole-Branch Review

- [ ] **Step 1: Benchmark `tools/rollback_patch.py` serial vs parallel + byte-exact verification**
  - Run `rollback_patch.py` with `ROLLBACK_PATCH_JOBS=1` vs default parallel into two temp dirs, verify 100% identical SHA-256 across all 342 files, and record speedup.
- [ ] **Step 2: Benchmark `tools/run_host_tests.py --shard 1/6 --jobs 4 --lld`**
  - Run shard `1/6` locally against `sdk-0438-fixes` (plus explicit `--only afs_overlay suitconv_job rp_meet --lld`), confirm 100% pass and record wall time.
- [ ] **Step 3: Benchmark `tests/tools/test_np_tools.py` (`NP_TOOLS_SHARD=1/4` serial vs `NP_TOOLS_JOBS=2` / `4`)**
  - Confirm identical check counts, 0 failures, and record speedup.
- [ ] **Step 4: Verify 5-TU incremental rebuild on commit SHA change**
  - Configure `win-amd64-pgo-gen` with `-DDOA4_RELEASE_PORT_COMMIT=aaaa...`, build, then reconfigure with `-DDOA4_RELEASE_PORT_COMMIT=bbbb...`, dry-run Ninja (`ninja -n`), and verify ONLY the 5 expected TUs + link re-run (not 266 host TUs!).
- [ ] **Step 5: Final full `test_release_tools.py` run & fresh whole-branch code review**
  - Dispatch fresh `pro` reviewer over the Project 2 commit range, fix any Critical/Important findings via TDD in one pass, re-run full `test_release_tools.py`, and report results before moving to Project 3 (DOA2U & DOA3 cold costume import).
