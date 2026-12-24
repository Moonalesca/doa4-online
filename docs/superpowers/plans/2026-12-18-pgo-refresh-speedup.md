# PGO Refresh 5× Speedup Implementation Plan

> **For agentic workers:** REQUIRED SUB-SKILL: Use superpowers:subagent-driven-development (recommended) or superpowers:executing-plans to implement this plan task-by-task. Steps use checkbox (`- [ ]`) syntax for tracking.

**Goal:** Cut PGO profile refresh time by ≥5× (from 12m 34s to ~45–90s incremental / ~2.5m cold) on both Windows and Linux without reducing training frame counts or profile coverage.

**Architecture:** Isolate PGO instrumentation into dedicated persistent CMake presets (`win-amd64-pgo-gen` and `linux-amd64-pgo-gen`) with ThinLTO caching and path-free `-fprofile-generate`, so changing `--out` never invalidates compiled objects or clobbers the normal release build directory. Run all 4 headless training fights (`tag`, `single`, `single_c`, `single_savanna`) concurrently with per-script `LLVM_PROFILE_FILE` directories and `--vsync=false` (1 ms headless vblank), and add Linux `dl_iterate_phdr` profile dumping plus POSIX support in `np_run.py` and `pgo_recipe.py`.

**Tech Stack:** CMake Presets, Ninja, Clang 23 / `lld-link` / `ld.lld` (ThinLTO cache + IR PGO), Python 3, Windows Batch (`tools/np_build.bat`), C++23 (`src/net/np_session.cpp`).

**Spec:** `docs/superpowers/specs/2026-12-18-pgo-refresh-speedup-design.md`

## Global Constraints

- `tests/tools/test_release_tools.py` invariants for `CMakePresets.json`, `tools/np_build.bat`, `tools/pgo_recipe.py`, and `docs/PGO.md` (< 75 lines + required needles) must all pass.
- No other preset may share `win-amd64-release`'s `binaryDir` (`${sourceDir}/out/build/win-amd64-release`).
- PGO portable naming flags (`-mllvm -static-func-full-module-prefix=false`, `-fmacro-prefix-map=<game>=/doa4`, `-fmacro-prefix-map=<sdk>=/rexglue-sdk`) and `pgo/source.txt` / `pgo/source-linux.txt` format (`names=portable`) stay unchanged.
- `DOA4_PGO=gen:<dir>` in `tools/np_build.bat` remains backwards-compatible alongside the new `configure-pgo-gen` / `build-pgo-gen` verbs (`DOA4_PGO=gen`).
- Every training run must execute all 7,600 frames and pass all `np_run.py` + `pgo_recipe.py` judge checks (`status ok`, zero `WARN`, `pgo dump: exe 0, dlls N/N`, exact `.profraw` count) with comparable `llvm-profdata show --covered` counts.

## Review Focus

- Missing or dirty per-script `prof/<script>/` directory on parallel launch: `reused_out()` and per-script pre-check must refuse before starting any training run (pinned in Task 3).
- Timeout or failure in one parallel training fight leaving sibling `dead_or_alive_4` processes alive: `train()` must cancel/kill all sibling processes and snapshot games on timeout/failure (pinned in Task 3).
- `--vsync=false` causing `np_det` warnings or lower PGO coverage: `--vsync` flag provides 60 Hz fallback and Task 4 benchmarks both judge status and `llvm-profdata show --covered` against the 0.4.38 baseline (pinned in Tasks 3 & 4).
- Linux `dl_iterate_phdr` double-dumping the main executable (`dlpi_name[0] == '\0'`) or missing `__llvm_profile_dump` exports in `.so`s: skip empty `dlpi_name` and export `__llvm_profile_dump` in Linux `pgo-gen` shared linker flags (pinned in Tasks 2 & 3).
- `test_pgo_np_build_wiring` / `test_pgo_wiring_cmd` breaking when `np_build.bat` adds `configure-pgo-gen` / `build-pgo-gen`: verify all existing wiring checks plus new `pgo-gen` preset/verb checks under real `cmd.exe` (pinned in Task 1).

---

### Task 1: Dedicated `pgo-gen` Presets, ThinLTO Cache, and `np_build.bat` Verbs

**Files:**
- Modify: `CMakePresets.json`
- Modify: `CMakeLists.txt:681-690`
- Modify: `tools/np_build.bat`
- Test: `tests/tools/test_release_tools.py`

**Interfaces:**
- Produces:
  - CMake configure/build presets `win-amd64-pgo-gen` (`binaryDir: ${sourceDir}/out/build/win-amd64-pgo-gen`) and `linux-amd64-pgo-gen` (`binaryDir: ${sourceDir}/out/build/linux-amd64-pgo-gen`).
  - ThinLTO link cache flags in `CMakeLists.txt`: `-Wl,/opt:lldltocache=${CMAKE_BINARY_DIR}/lto_cache` (Windows) and `-Wl,--thinlto-cache-dir=${CMAKE_BINARY_DIR}/lto_cache` (Linux).
  - `tools/np_build.bat` verbs `configure-pgo-gen` and `build-pgo-gen [snapshot-tag]` targeting `win-amd64-pgo-gen` with path-free `-fprofile-generate` (no `=<dir>`), exporting `__llvm_profile_dump`, and preserving `DOA4_PGO=gen:<dir>`.

- [ ] **Step 1: Write failing tests in `tests/tools/test_release_tools.py`**

Add `test_pgo_gen_preset(root)` checking:
- `CMakePresets.json` defines configure + build presets `win-amd64-pgo-gen` (`binaryDir == "${sourceDir}/out/build/win-amd64-pgo-gen"`, `inherits == "win-amd64-release"`) and `linux-amd64-pgo-gen` (`binaryDir == "${sourceDir}/out/build/linux-amd64-pgo-gen"`, `inherits == "linux-amd64-release"`).
- `CMakeLists.txt` configures `/opt:lldltocache=${CMAKE_BINARY_DIR}/lto_cache` (Windows) and `--thinlto-cache-dir=${CMAKE_BINARY_DIR}/lto_cache` (Linux).
- Running `np_build.bat configure-pgo-gen` under stub `cmake.cmd` passes `--preset win-amd64-pgo-gen`, `-DCMAKE_C_FLAGS=-march=x86-64-v2 -fprofile-generate -DDOA4_PGO_DUMP -mllvm -static-func-full-module-prefix=false -fmacro-prefix-map=...`, matching `CMAKE_CXX_FLAGS`, and `CMAKE_SHARED_LINKER_FLAGS=-Wl,/force:unresolved -Wl,/export:__llvm_profile_dump`.
- Running `np_build.bat configure` with `DOA4_PGO=gen:<dir>` still works as before.

- [ ] **Step 2: Run targeted tests to verify they fail**

Run: `$env:RELEASE_TOOLS_ONLY='test_pgo_gen_preset,test_pgo_np_build_wiring,test_pgo_wiring_cmd'; python -I tests/tools/test_release_tools.py`
Expected: FAIL on `test_pgo_gen_preset` (missing presets, cache flags, and `configure-pgo-gen` verb).

- [ ] **Step 3: Implement presets, ThinLTO cache, and `np_build.bat` `configure-pgo-gen` / `build-pgo-gen`**

- In `CMakePresets.json`: add `win-amd64-pgo-gen` and `linux-amd64-pgo-gen` configure presets (each with its own `binaryDir`) and matching `buildPresets` entries.
- In `CMakeLists.txt:685-689`: append `-Wl,/opt:lldltocache=${CMAKE_BINARY_DIR}/lto_cache` (Windows) and `-Wl,--thinlto-cache-dir=${CMAKE_BINARY_DIR}/lto_cache` (Linux) inside the existing `$<$<NOT:$<CONFIG:Debug>>:...>` `target_link_options` calls.
- In `tools/np_build.bat`:
  - Map `configure-pgo-gen` -> `NP_PRESET=win-amd64-pgo-gen`, `NP_VERB=configure`, `PGO_GEN_MODE=env` (and `NP_RPO_OFF= -DDOA4_RPO_TEST_BUILD=OFF -DDOA4_RPO_RELEASE=OFF`, never `--fresh` so incremental builds stay warm!).
  - Map `build-pgo-gen` -> `NP_PRESET=win-amd64-pgo-gen`, `NP_VERB=build`.
  - Allow `DOA4_PGO=gen` (path-free) as well as `DOA4_PGO=gen:<dir>` (legacy): build `PGO_GEN_FLAG=-fprofile-generate` when no dir is given, or `-fprofile-generate=%PGO_GEN_DIR%` when a dir is given, sharing the single `:pgo_gen` line with `-DDOA4_PGO_DUMP` + `NAMES` + `MAPS_BAT`.
  - Update `test_pgo_np_build_wiring` only if its string needle checks `-fprofile-generate=` specifically (check `-fprofile-generate` + verify both `gen` and `gen:<dir>` in `test_pgo_wiring_cmd`).

- [ ] **Step 4: Run targeted tests to verify they pass**

Run: `$env:RELEASE_TOOLS_ONLY='test_pgo,test_rpo_'; python -I tests/tools/test_release_tools.py`
Expected: PASS (0 failures).

- [ ] **Step 5: Commit Task 1**

```bash
git add CMakePresets.json CMakeLists.txt tools/np_build.bat tests/tools/test_release_tools.py
git commit -m "perf(pgo): add persistent pgo-gen presets, ThinLTO cache, and path-free np_build verbs"
```

---

### Task 2: Linux `__llvm_profile_dump` and POSIX Support in `tools/np_run.py`

**Files:**
- Modify: `src/net/np_session.cpp:1103-1128` (and `#elif defined(__linux__)` includes `<dlfcn.h>`, `<link.h>`)
- Modify: `tools/np_run.py:72-95,304-330`
- Test: `tests/tools/test_release_tools.py`

**Interfaces:**
- Produces:
  - In `src/net/np_session.cpp` under `#ifdef DOA4_PGO_DUMP` + `#elif defined(__linux__)`: iterates loaded shared objects via `dl_iterate_phdr`, skips `info->dlpi_name[0] == '\0'` (main executable already dumped via `exe_rc`), opens each with `dlopen(info->dlpi_name, RTLD_LAZY | RTLD_NOLOAD)`, looks up `dlsym(h, "__llvm_profile_dump")`, invokes it, `dlclose(h)`, and logs `pgo dump: exe <rc>, dlls <ok>/<total>`.
  - In `tools/np_run.py`: `launch_startupinfo(a)` returns `None` on non-Windows; `subprocess.Popen` omits `creationflags` and sets `start_new_session=True` on POSIX; timeout kills the process group (`os.killpg(p.pid, signal.SIGKILL)`) on POSIX.

- [ ] **Step 1: Write failing tests in `tests/tools/test_release_tools.py`**

Add `test_np_run_posix_and_linux_pgo_dump(root)` checking:
- `src/net/np_session.cpp` has a `#elif defined(__linux__)` block inside `#ifdef DOA4_PGO_DUMP` using `dl_iterate_phdr`, skipping empty `dlpi_name`, and calling `dlsym` for `"__llvm_profile_dump"`.
- `tools/np_run.py`'s `launch_startupinfo` returns `None` when `sys.platform` is mocked to `"linux"`, and `np_run.py` guards `subprocess.STARTUPINFO` / `CREATE_SUSPENDED` for Windows-only execution.

- [ ] **Step 2: Run targeted test to verify it fails**

Run: `$env:RELEASE_TOOLS_ONLY='test_np_run_posix'; python -I tests/tools/test_release_tools.py`
Expected: FAIL.

- [ ] **Step 3: Implement Linux `dl_iterate_phdr` dump in `src/net/np_session.cpp` and POSIX guards in `tools/np_run.py`**

- In `src/net/np_session.cpp`: include `<dlfcn.h>` and `<link.h>` under `#if defined(__linux__) && defined(DOA4_PGO_DUMP)`, and add the `#elif defined(__linux__)` branch inside the `DOA4_PGO_DUMP` block.
- In `tools/np_run.py`: guard `hidden_startupinfo` / `launch_startupinfo` when `sys.platform != "win32"`, avoid `creationflags` on POSIX, pass `start_new_session=True` on POSIX, and use `os.killpg(p.pid, signal.SIGKILL)` on timeout on POSIX.

- [ ] **Step 4: Run targeted tests to verify they pass**

Run: `$env:RELEASE_TOOLS_ONLY='test_np_run_posix'; python -I tests/tools/test_release_tools.py`
Expected: PASS.

- [ ] **Step 5: Commit Task 2**

```bash
git add src/net/np_session.cpp tools/np_run.py tests/tools/test_release_tools.py
git commit -m "feat(pgo): add Linux dl_iterate_phdr profile dump and POSIX np_run support"
```

---

### Task 3: Parallel Uncapped `tools/pgo_recipe.py` (Windows + Linux) and `docs/PGO.md`

**Files:**
- Modify: `tools/pgo_recipe.py`
- Modify: `docs/PGO.md`
- Test: `tests/tools/test_release_tools.py`

**Interfaces:**
- Consumes:
  - Task 1: `np_build.bat configure-pgo-gen` / `build-pgo-gen`, presets `win-amd64-pgo-gen` / `linux-amd64-pgo-gen`.
  - Task 2: POSIX-capable `tools/np_run.py` and Linux `pgo dump: exe 0, dlls N/N` log output.
- Produces:
  - `tools/pgo_recipe.py` CLI flags:
    - Existing: `--worktree`, `--sdk`, `--out`, `--tag-prefix`, `--toml`, `--userdata`, `--cache`, `--timeout`, `--llvm-bin`.
    - New: `--jobs` (int, default `4`, min `1`), `--vsync` (store_true, default `False` -> passes `--arg=--vsync=false` unless set), `--platform` (`windows` | `linux`, default auto-detected from `sys.platform`), `--clang` (default `clang-23` on Linux), `--clangxx` (default `clang++-23` on Linux).
  - Pure helper functions: `source_text(compute_output)` accepting `llvm=\d+(?:\.\d+)*`, `profile_env(prof_dir, script)` returning `LLVM_PROFILE_FILE` pattern `<prof_dir>/<script>/%p_%m.profraw` (forward slashes), `train_args(script, exe, userdata, runs, prof_dir, timeout, cache, vsync)` building the exact `np_run.py` argv list.
  - Thread-safe `Recipe.log()`, parallel `Recipe.train(exe)` via `ThreadPoolExecutor(max_workers=self.a.jobs)` with sibling process termination if any fight fails or times out, and Linux build/staging/source-write path (`pgo/doa4-linux.profdata` + `pgo/source-linux.txt`).

- [ ] **Step 1: Write failing tests in `tests/tools/test_release_tools.py`**

Extend/add tests:
- `test_pgo_recipe_run_judge`: also verify `source_text` accepts Linux `llvm=23\n` while still rejecting malformed lines.
- `test_pgo_recipe_parallel_and_vsync(root)`:
  - Verify `profile_env(prof, "tag")` returns `<prof>/tag/%p_%m.profraw` with forward slashes.
  - Verify `train_args(..., vsync=False)` includes `--arg=--headless=true`, `--arg=--vsync=false`, and `--env=LLVM_PROFILE_FILE=.../tag/%p_%m.profraw`, whereas `train_args(..., vsync=True)` omits `--arg=--vsync=false`.
  - Verify parallel `train()` with stub `np_run.py` runs all 4 scripts concurrently (wall time < sum of individual sleeps), moves/counts per-script `.profraw` files cleanly with zero cross-contamination, and stops + kills siblings cleanly when one script fails or times out.
  - Verify Linux `--platform linux` computes `pgo_source_id.py compute --platform linux` and writes `pgo/doa4-linux.profdata` + `pgo/source-linux.txt`.

- [ ] **Step 2: Run targeted tests to verify they fail**

Run: `$env:RELEASE_TOOLS_ONLY='test_pgo_recipe'; python -I tests/tools/test_release_tools.py`
Expected: FAIL (`profile_env`, `train_args`, `--jobs`, `--vsync`, `--platform` not yet defined).

- [ ] **Step 3: Implement `tools/pgo_recipe.py` and update `docs/PGO.md`**

- In `tools/pgo_recipe.py`:
  - Update `SOURCE_RE` to `r"game=[0-9a-f]{64}\nsdk=[0-9a-f]{40}\nllvm=\d+(?:\.\d+)*\nnames=portable\n"`.
  - Add thread lock (`self._log_lock = threading.Lock()`) around `Recipe.log()`.
  - Add `profile_env()` and `train_args()`.
  - In `Recipe.build()`:
    - On Windows: run `np_build.bat configure-pgo-gen` then `np_build.bat build-pgo-gen <tag>` (snapshot lives under `out/build/win-amd64-pgo-gen/np_bin/<tag>/`); do NOT set `self.instrumented = True` because `win-amd64-release` is never touched (keeping `configure_off()` intact for `self.instrumented = True` callers/tests).
    - On Linux: configure `linux-amd64-pgo-gen` with `clang-23` / `clang++-23`, `-stdlib=libc++`, `-march=x86-64-v2 -fprofile-generate -DDOA4_PGO_DUMP -mllvm -static-func-full-module-prefix=false -fmacro-prefix-map=...`, `-Wl,--export-dynamic-symbol=__llvm_profile_dump`, `-DREXGLUE_ENABLE_TRACY=OFF`, build SDK targets at `-j <nproc>` and `dead_or_alive_4`, copy binary + `.so`s + `libc++.so.1` / `libc++abi.so.1` + toml into `out/build/linux-amd64-pgo-gen/np_bin/<tag>/`.
  - In `Recipe.train(exe)`:
    - Pre-create `prof/<script>/` for each script and verify no `.profraw` exists anywhere under `prof/`.
    - Launch up to `self.a.jobs` scripts concurrently via `ThreadPoolExecutor`, passing `--env LLVM_PROFILE_FILE=<prof>/<script>/%p_%m.profraw` and `--arg=--vsync=false` (unless `--vsync`).
    - Track active subprocesses in a lock-protected set so on first timeout/failure, remaining active runs and snapshot games are killed cleanly.
    - Judge every script (`judge_run`) against the `.profraw` count directly inside `prof/<script>/`.
  - In `Recipe.run()`:
    - Pass `--platform <self.platform>` to `pgo_source_id.py compute`.
    - Write `pgo/doa4.profdata` + `pgo/source.txt` (Windows) or `pgo/doa4-linux.profdata` + `pgo/source-linux.txt` (Linux).
  - Add POSIX implementations of `game_running()` (`pgrep -x dead_or_alive_4` / `/proc` scan), `kill_snapshot_games()` (`/proc/<pid>/exe` prefix match), and `to_log()` timeout (`os.killpg`).
- In `docs/PGO.md`: document the dedicated `pgo-gen` build folder, parallel uncapped training (`--jobs`, `--vsync`), and `--platform linux`, keeping the file **under 75 lines** and preserving every required needle in `test_pgo_docs`.

- [ ] **Step 4: Run targeted and full `test_release_tools.py` suite**

Run: `python -I tests/tools/test_release_tools.py`
Expected: PASS (0 failures across all tests).

- [ ] **Step 5: Commit Task 3**

```bash
git add tools/pgo_recipe.py docs/PGO.md tests/tools/test_release_tools.py
git commit -m "perf(pgo): parallelize uncapped training runs with LLVM_PROFILE_FILE and Linux support"
```

---

### Task 4: End-to-End Benchmark & Profile Quality Verification (Windows + WSL2 Linux)

**Files:**
- None committed (benchmark outputs go to temporary `--out` folders outside the repo; do not commit temporary `pgo/*.profdata` unless requested).

- [ ] **Step 1: Verify local Windows SDK checkout at pinned commit `2a59a8c9`**

Check `netplay_sdk.txt` in `wt-0439-speedups` and verify a clean SDK worktree exists at that commit (or check `C:\Users\fsop1\doa4\sdk-041` / `rexglue-sdk`).

- [ ] **Step 2: Run Windows PGO refresh (cold build + warm incremental build) via `tools/pgo_recipe.py`**

Record exact wall-clock timings from `recipe.log`:
- Cold `pgo-gen` build + parallel `--vsync=false` 4-fight train + merge.
- Warm incremental `pgo-gen` build + parallel `--vsync=false` 4-fight train + merge.
- Confirm: zero `WARN` lines in all 4 `np_log.txt`, `status ok` on all 4 fights, `pgo dump: exe 0, dlls N/N`, and `llvm-profdata show --covered` function count matches the 0.4.38 baseline (~17,800 functions).

- [ ] **Step 3: Run Linux PGO refresh in WSL2 `Ubuntu-24.04` via `tools/pgo_recipe.py --platform linux`**

Record exact wall-clock timings (cold + warm incremental), confirm `status ok`, `pgo dump: exe 0, dlls N/N`, and compare `llvm-profdata show --covered` against `pgo/doa4-linux.profdata`.

- [ ] **Step 4: Restore working tree cleanliness & verify full `test_release_tools.py`**

Revert any temporary `pgo/*` writes from the benchmark runs (`git checkout -- pgo/`), run `python -I tests/tools/test_release_tools.py`, and report exact before/after numbers to the user before moving to Project 2 (GitHub release CI).
