# 5× Faster Cold Costume Import (DOA2U & DOA3, Windows + Linux) — Implementation Plan

**Spec:** [2026-12-18-costume-import-speedup-design.md](../specs/2026-12-18-costume-import-speedup-design.md)  
**Branch / Worktree:** `perf/0.4.39-speedups` (`C:\Users\fsop1\doa4\wt-0439-speedups`)

---

## Task 1: In-Game Persistent Headless Probe (`dead_or_alive_4 --costume-probe-server`)
- **Files:** `src/doa4_costume_probe.h` (new), `src/doa4_costume_probe.cpp` (new), `src/main.cpp`, `CMakeLists.txt`
- **Details:**
  - Dissect exact PPC calling convention & guest memory addresses of `sub_8241AEA8` (skeleton solver) and DOA4's palette midpoint slerp function in `generated/default/dead_or_alive_4_recomp.2.cpp` + `doa4_costume_probe_rev1.exe`.
  - Implement `doa4::costume_probe::RunServer(const rex::CLIArgList& args)` wired at the top of `DeadOrAlive4Main()` in `src/main.cpp` before `app.Init(args)` (no SDL, Vulkan, audio, or window).
  - Protocol over binary stdin/stdout: 4-byte LE opcode (`0`=quit, `1`=skeleton_batch, `2`=palette_batch) + 4-byte LE payload length + payload → 4-byte LE status (`0`=ok) + 4-byte LE response length + response bytes.
  - Initialize guest memory once from `default.xex` (supporting both `rev1` XEX image load and `retail` XEX via relocated data tables if needed).
- **Verification:**
  - Build `dead_or_alive_4` on Windows and WSL2 Linux.
  - Compare `dead_or_alive_4 --costume-probe-server` output **byte-for-byte** against `doa4_costume_probe_rev1.exe` on real `skeleton-cases.bin` and `palette-batch.bin` fixtures (0 differing bytes).

## Task 2: Persistent Probe Client & In-Memory Batch Pipeline (`tools/doa2u_importer/`)
- **Files:** `tools/doa2u_importer/probe_client.py` (new), `tools/doa2u_importer/fast_runtime.py`, `tools/doa2u_importer/batch_worker.py`, `tools/doa2u_importer/convert.py`, `tools/doa2u_importer/importer.py`, `tools/doa2u_importer/cli.py`, `tests/tools/test_doa2u_fast.py`
- **Details:**
  - Add `ProbeClient` speaking the Task 1 binary protocol to a single persistent `dead_or_alive_4 --costume-probe-server` child per worker (auto-restart on unexpected EOF, clean shutdown on close, transparent fallback to legacy `doa4_costume_probe[_rev1].exe` when `--probe-exe` is unset).
  - Emit static `palette-policy-native.json` directly in Python.
  - Hook `cli.execute` in `fast_runtime.py` / `batch_worker.py`: route `--skeleton-batch` & `--palette-batch` through `ProbeClient`, and skip `doa4_resource_binding_probe` + `binding/original.tpr` write + redundant `verify(out)` intermediate log SHA-256 re-hashing during pooled batch builds.
  - Pass fit report arrays in-memory between `fit_doa2u_conversion` and `doa2u_body_writer` inside `BatchRunner` (skipping giant JSON float dumps/parses) and pass compiled `.tpr` bytes in memory between `compile_package` and `compile_whole_arm`.
  - Pass `--probe-exe` through `cli.py` → `importer.py` → `convert.py` → `batch_worker.py`.
- **Verification:** Unit tests in `tests/tools/test_doa2u_fast.py` + full `tests/tools/test_doa2u*.py` + spot-check DOA2U conversion matches `expected_outputs.json` exact SHA-256.

## Task 3: Port All `0.4.1` Speedups + Persistent Probe to DOA3 (`tools/doa3_importer/`)
- **Files:** `tools/doa3_importer/batch_worker.py` (new), `tools/doa3_importer/convert.py`, `tools/doa3_importer/importer.py`, `tools/doa3_importer/cli.py`, `tools/doa3_importer/doa3_worker.py`, `tests/tools/test_doa3_convert.py`, `tests/tools/test_doa3_importer.py`
- **Details:**
  - Build `tools/doa3_importer/batch_worker.py` reusing `doa2u_importer`'s `WorkerPool`, `fast_textures`, `fast_fit`, `fast_runtime`, `MachineCache`, `SkeletonCache`, and `ProbeClient`.
  - Precompile `editor` and `pivot` AST-patched `doa2u_body_writer` variants (including DOA3 reflection patch) once per worker; run all 4 steps in-process while preserving 100% of DOA3 shims (`_MemoryProxy`, LNK morphs, hair colliders, specular/chrome, bone basis).
  - Unify `editor` + `pivot` jobs in `tools/doa3_importer/convert.py` into one shared `WorkerPool` queue (`use_pool=True` default).
- **Verification:** `tests/tools/test_doa3_*.py` + real full DOA3 conversion (all 91 assets) matching `tools/doa3_importer/data/expected_outputs.json` **91/91 exact SHA-256**.

## Task 4: Cold-Run Reuse Pinning, Single-Pass `library.py`, Worker Scaling & Cross-Platform Python
- **Files:** `tools/doa2u_importer/reuse.py`, `tools/doa3_importer/reuse.py`, `tools/doa2u_importer/library.py`, `tools/doa3_importer/library.py`, `tools/doa2u_importer/convert.py`, `tools/doa3_importer/convert.py`, `tools/doa2u_importer/worker_pool.py`, `tools/doa2u_importer/sources.py`, `tools/doa3_importer/sources.py`, `tests/tools/test_doa2u_reuse.py`, `tests/tools/test_doa2u_library.py`, `tests/tools/test_doa3_sources.py`
- **Details:**
  - Async background `input_pins` when reuse store is empty (zero cold-start blocking stall) + stat-cached `(size, mtime_ns) -> sha256` on warm runs.
  - Fast `engine_fingerprint()` using verified `doa2u/importer.json` `content_id` + 9 derived template hashes when present.
  - Single-pass streaming copy+SHA-1 in `library.py` (both DOA2U & DOA3), preserving `_after_manifest` integrity seam.
  - Raise `MAX_SLOTS` from `8` → `16` (`WORKER_PEAK = 320 MiB`), implement Linux `/proc/meminfo` in `free_ram()`, POSIX `start_new_session=True` + `os.killpg` in `_end_tree`, and case-insensitive Xbox filename resolution on Linux filesystems.
- **Verification:** All `tests/tools/test_doa2u*.py` and `tests/tools/test_doa3*.py` suites pass.

## Task 5: Selective ISO / XDVDFS Extraction
- **Files:** `src/doa4_doa2u_import_disc.h`, `src/doa4_doa2u_import_disc.cpp`, `src/doa4_doa3_import_disc.h`, `src/doa4_doa3_import_disc.cpp`, `tools/doa2u_importer/sources.py`, `tools/doa2u_importer/fast_runtime.py`, `tools/doa3_importer/sources.py`, `tests/host/test_doa2u_import_disc.cpp`, `tests/host/test_doa3_import_disc.cpp`
- **Details:**
  - Parse AFS entry tables directly inside XDVDFS image streams and extract only the XBE + costume `.xpr`/`.cat` entries (`entries/` + `afs-index.json` + archive header metadata for pinning), reducing disk writes from 4.18 GB → ~150 MB (DOA2U) and 2+ GB → ~90 MB (DOA3).
  - Support pre-extracted entry directories seamlessly in `extract_afs_entries()`, `sources.py`, and `reuse.py` while retaining 100% compatibility with user-picked full-AFS folders.
- **Verification:** C++ disc-extract host tests + Python tests + real DOA3 XISO selective extract benchmark.

## Task 6: Native Linux Import Support & Download/Unpack Speedups
- **Files:** `src/doa4_doa2u_import_runner.cpp`, `src/doa4_doa2u_importer_get.cpp`, `src/doa4_doa2u_importer_unpack.cpp`, `src/doa4_doa2u_import_flow.cpp`, `src/doa4_doa3_import_flow.cpp`, `src/doa4_doa2u_importer_game.cpp`
- **Details:**
  - Implement POSIX `ChildJob::Start` (`fork`/`execv`, `setpgid(0, 0)`, `waitpid(..., WNOHANG)`, `kill(-pid_, SIGKILL)`), and switch Windows priority from `BELOW_NORMAL_PRIORITY_CLASS` to `NORMAL_PRIORITY_CLASS`.
  - Implement POSIX `FolderLock` (`flock(LOCK_EX | LOCK_NB)`), inline streaming SHA-256 during download, and cached parent-directory creation during zip unpack.
  - Enable Linux in `doa4_doa2u_import_flow.cpp` & `doa4_doa3_import_flow.cpp`: remove `!fx_.windows` `kUnsupported` early return, resolve Linux Python (`engine/_internal/python/bin/python3` + `DOA4_IMPORTER_PYTHON` override), pass `--probe-exe <current dead_or_alive_4>`, and select platform pin.
- **Verification:** C++ host tests (`doa2u_import_runner`, `doa2u_importer_get`, `doa2u_import_flow`, `doa3_import_flow`) compiled & passing on Windows and WSL2 Linux.

## Task 7: Lean Cross-Platform Importer Staging & Asset Gate
- **Files:** `tools/doa2u_stage.py`, `tools/doa2u_asset.py`, `tools/doa2u_third_party.json`, `THIRD_PARTY_NOTICES.md`, `tests/tools/test_release_tools.py`
- **Details:**
  - Drop unused `DOA4CharacterEditor.exe` (71.6 MB), `unicorn.lib` (47.6 MB), and `engine/_internal/native/` (206 MB) from staged trees; add `--platform windows|linux` support to `doa2u_stage.py` and `doa2u_asset.py` (`DOA2U-importer-linux-<id>.zip` + `doa2u_importer_pin_linux.txt`).
  - Update `tools/doa2u_third_party.json`, `THIRD_PARTY_NOTICES.md`, and `tests/tools/test_release_tools.py`.
- **Verification:** `tests/tools/test_release_tools.py` + `tools/game_bytes_check.py` + `tools/doa2u_asset.py` gate pass on lean staged trees.

## Task 8: Full Cold Benchmarks (Windows & WSL2 Linux), 100% SHA-256 Verification & Code Review
- Run full cold DOA2U (252 costumes) and DOA3 (91 costumes) imports on **both Windows and WSL2 Linux**; confirm **252/252** and **91/91** exact SHA-256 matches and ≥5× speedup.
- Run full Python test suites and C++ host tests.
- Dispatch one fresh `pro` whole-branch reviewer across `4310c580..HEAD`, fix all Critical/Important findings with TDD, re-verify, and report final results.
