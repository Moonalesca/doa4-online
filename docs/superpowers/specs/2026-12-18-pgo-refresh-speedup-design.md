# PGO Refresh 5× Speedup Design

**Date:** 2026-12-18
**Branch / Worktree:** `perf/0.4.39-speedups` (`C:/Users/fsop1/doa4/wt-0439-speedups`, parallel to `0.4.39` commit `8c763e3c`)

## Intent & Why

Refreshing PGO profiles (`pgo/doa4.profdata` and `pgo/doa4-linux.profdata`) happens on nearly every release because `tools/pgo_source_id.py` binds the profile to the exact game tree and SDK commit. Today (`pgo_run_0438/recipe.log`), a Windows PGO refresh takes **12m 34s** on a Ryzen 7 9800X3D:
- **4m 00s** rebuilding the instrumented binary from scratch (the recipe overwrites `out/build/win-amd64-release` with a new hardcoded `-fprofile-generate=<out>/prof` path, then runs `DOA4_PGO=off` at the end, throwing away every instrumented `.obj`).
- **8m 27s** running the 4 headless training fights (`tag`, `single`, `single_c`, `single_savanna`) one at a time at 60.00 fps (`16.67 ms/frame`) even though CPU work is ~2 ms/frame.

Target: **≥5× faster PGO refresh** (from ~12m 34s down to ~45–90s on incremental refreshes and ~2.5m on cold SDK bumps), on **both Windows and Linux (including WSL2)**, with zero loss in profile quality or safety checks.

## Goals, Non-Goals, Anti-Goals

- **Goals:**
  - Incremental instrumented rebuilds in a dedicated persistent build folder (`win-amd64-pgo-gen` / `linux-amd64-pgo-gen`) with ThinLTO cache.
  - Path-free `-fprofile-generate` flags + runtime `LLVM_PROFILE_FILE` per script so changing `--out` never invalidates compiled objects and all 4 fights run concurrently without `.profraw` collisions.
  - Uncapped headless training (`--vsync=false`, SDK's built-in 1 ms vblank tick) by default, executing all 7,600 frames per script with full determinism/judge verification (plus `--vsync` opt-out fallback).
  - First-class Linux support in `tools/pgo_recipe.py`, `tools/np_run.py`, and `src/net/np_session.cpp` (`dl_iterate_phdr` + `dlsym` `__llvm_profile_dump`) so Windows and Linux PGO refreshes use the same automated fast path.
- **Non-Goals:**
  - Shortening the 4 training scripts or dropping profile coverage.
  - Changing the CI `-fprofile-use` flags or `pgo/source.txt` / `pgo/source-linux.txt` format (`names=portable`).
- **Anti-Goals:**
  - Stale or cross-contaminated `.profraw` files between runs or scripts.
  - Clobbering `out/build/win-amd64-release` or `out/build/linux-amd64-release`.
  - Breaking existing `test_release_tools.py` PGO wiring/recipe safety invariants.

## Constraints

- `tests/tools/test_release_tools.py` strictly checks `tools/np_build.bat` (`test_pgo_np_build_wiring`, `test_pgo_wiring_cmd`), `tools/pgo_recipe.py` (`test_pgo_recipe_*`), `CMakePresets.json` (`win-amd64-release` binaryDir uniqueness), and `docs/PGO.md` (under 75 lines + required needles).
- `DOA4_PGO=gen:<dir>` in `np_build.bat` remains supported for backwards compatibility; the new fast path adds dedicated `configure-pgo-gen` / `build-pgo-gen` verbs using `win-amd64-pgo-gen` and path-free `-fprofile-generate` (`DOA4_PGO=gen`).
- Training runs must pass every existing `np_run.py` + `pgo_recipe.py` judge check (`status ok`, zero `WARN`, zero lazy-pool/loader warnings, `dot products: canonical NaN on`, `pgo dump: exe 0, dlls N/N`, exact `.profraw` count) and match baseline `llvm-profdata show --covered` function counts.

## Approaches Considered

1. **Approach A — Persistent `pgo-gen` build dir + `LLVM_PROFILE_FILE` + parallel 4 fights + `--vsync=false` (Selected)**
   - Dedicated `win-amd64-pgo-gen` / `linux-amd64-pgo-gen` preset with ThinLTO cache, path-free `-fprofile-generate`, 4-way parallel headless fights with per-script `LLVM_PROFILE_FILE`, and `--vsync=false` (1 ms headless vblank). Full 7,600 frames/script; ~45–90s incremental (~8–16×), ~2.5m cold (~5×).
2. **Approach B — Same persistent `pgo-gen` dir + parallel 4 fights, keeping 60 Hz `vsync=true`**
   - Drops to ~2m 35s incremental (~4.8×), but ~4.5m (~2.8×) after an SDK bump — misses 5× on cold rebuilds.
3. **Approach C — Shorten the 4 training scripts + parallel runs**
   - Reduces profile sample depth unnecessarily when Approach A executes all frames in full.

## Design

### 1. Dedicated Persistent `pgo-gen` Presets & ThinLTO Cache
- **`CMakePresets.json`:** Add `win-amd64-pgo-gen` (inherits `win-amd64-release`, `binaryDir: "${sourceDir}/out/build/win-amd64-pgo-gen"`) and `linux-amd64-pgo-gen` (inherits `linux-amd64-release`, `binaryDir: "${sourceDir}/out/build/linux-amd64-pgo-gen"`), plus matching `buildPresets`.
- **`CMakeLists.txt`:** Enable ThinLTO cache on non-Debug Clang builds:
  - Windows: `-Wl,/opt:lldltocache=${CMAKE_BINARY_DIR}/lto_cache`
  - Linux: `-Wl,--thinlto-cache-dir=${CMAKE_BINARY_DIR}/lto_cache`
  (Safe for both `pgo-gen` incremental links and CI release builds.)
- **`tools/np_build.bat`:** Add `configure-pgo-gen` and `build-pgo-gen [snapshot-tag]` verbs targeting `win-amd64-pgo-gen`. In `configure-pgo-gen` (or `DOA4_PGO=gen`), pass `-fprofile-generate` (no hardcoded directory) alongside `-DDOA4_PGO_DUMP`, `-mllvm -static-func-full-module-prefix=false`, and the two `-fmacro-prefix-map` flags. Existing `DOA4_PGO=gen:<dir>` continues to work unchanged.

### 2. Runtime `LLVM_PROFILE_FILE`, Parallel 4-Fight Training, and `--vsync=false`
- **`tools/pgo_recipe.py`:**
  - Defaults to dedicated `pgo-gen` preset (`win-amd64-pgo-gen` on Windows via `np_build.bat configure-pgo-gen` / `build-pgo-gen`; `linux-amd64-pgo-gen` on Linux via `cmake --preset linux-amd64-pgo-gen` with Clang 23 + `libc++`, matching `netplay-release.yml`). Because `win-amd64-release` is untouched, no `configure_off` wipe is needed for the dedicated preset (preserving `configure_off()` when `self.instrumented` is set for legacy/test compatibility).
  - Runs the 4 training scripts (`tag`, `single`, `single_c`, `single_savanna`) concurrently via `ThreadPoolExecutor(max_workers=args.jobs)` (default `--jobs 4`).
  - Sets `LLVM_PROFILE_FILE=<out>/prof/<script>/%p_%m.profraw` on each child via `np_run.py --env` (creating `<out>/prof/<script>/` beforehand and verifying it starts empty).
  - Passes `--arg=--vsync=false` by default (opt-out via `--vsync` flag) so headless training runs uncapped at 1 ms vblank instead of 16.67 ms.
  - Passes `--timeout` and preserves strict process-tree kill on timeout (Windows `taskkill /T /F` + snapshot-scoped process kill; POSIX `os.killpg` on process group).
  - Supports `--platform windows|linux` (auto-detected from `sys.platform`): writes `pgo/doa4.profdata` + `pgo/source.txt` on Windows, `pgo/doa4-linux.profdata` + `pgo/source-linux.txt` on Linux (using `pgo_source_id.py compute --platform <platform>`).
  - Removes the obsolete "UDP 7200" wording from the running-game guard (keeps the guard preventing pre-existing `dead_or_alive_4` from competing for CPU during training).

### 3. POSIX Support in `np_run.py` and `np_session.cpp`
- **`src/net/np_session.cpp` (`DOA4_PGO_DUMP`):** Add `#elif defined(__linux__)` branch using `dl_iterate_phdr` + `dlopen(info->dlpi_name, RTLD_LAZY | RTLD_NOLOAD)` + `dlsym(h, "__llvm_profile_dump")` to dump all loaded `librex*.so` / `libSDL3.so` shared objects and emit the exact same `pgo dump: exe 0, dlls N/N` log line on Linux.
- **`tools/np_run.py`:** Guard Windows-only `STARTUPINFO` / `CREATE_SUSPENDED` / `limit_cpus` so `np_run.py record` runs cleanly on Linux (and starts child processes in their own process group on POSIX for clean timeout cleanup).

### 4. Verification Plan
- Unit & wiring tests: `python -I tests/tools/test_release_tools.py` (updating/extending PGO wiring & recipe tests for `configure-pgo-gen`, parallel training, `LLVM_PROFILE_FILE`, `--vsync=false`, and Linux mode).
- Real end-to-end benchmark on this PC (Windows + WSL2 Ubuntu-24.04):
  1. Time cold and warm incremental Windows PGO refresh vs `pgo_run_0438` baseline (12m 34s).
  2. Verify zero `np_run` warnings and compare `llvm-profdata show --covered` function counts against `pgo/doa4.profdata` (17,800 covered functions in `pgo_run_0438`).
  3. Time Linux PGO refresh in WSL2 and compare `show --covered` against `pgo/doa4-linux.profdata`.
