# 5× Faster Cold Costume Import (DOA2U & DOA3, Windows + Linux) — Design Spec

**Date:** 2026-12-18  
**Branch / Worktree:** `perf/0.4.39-speedups` (`C:\Users\fsop1\doa4\wt-0439-speedups`)  
**Approach:** Approach A — Unified Fast Pipeline + In-Game Persistent Probe (`dead_or_alive_4`) + Lean Cross-Platform Importer Asset

---

## 1. Goals & Non-Negotiable Constraints

1. **≥5× faster cold costume import** for **both DOA2U (252 assets) and DOA3 (91 assets)** on **both Windows and Linux**.
2. **All `0.4.1` DOA2U speedups brought to DOA3**, plus the next-generation cold-import optimizations shared by both games.
3. **100% byte-for-byte identical costume outputs:** Every output file (`.tpr`, `.cat`, `doa2u-*.bin`) across all **252 DOA2U** and **91 DOA3** assets MUST match `tools/doa2u_importer/data/expected_outputs.json` and `tools/doa3_importer/data/expected_outputs.json` **exact SHA-256** on **both Windows and Linux**, preserving DOA ONLINE's 20-byte SHA-1 outfit identity matching between Windows and Linux players.
4. **Zero game data in shipped assets:** All existing `tools/game_bytes_check.py` and `tools/doa2u_asset.py` gates remain enforced; `tools/doa2u_third_party.json` and `THIRD_PARTY_NOTICES.md` stay synchronized.
5. **Linux ABI floor:** Shipped Linux importer runtime obeys the Ubuntu 22.04 `GLIBC <= 2.35` floor so Steam Deck, Bazzite, and Ubuntu 22.04+ players work out of the box with zero manual dependency installation.

---

## 2. Current Bottlenecks (Recon Summary)

| Bottleneck | DOA2U Today | DOA3 Today | Linux Today |
|---|---|---|---|
| **Conversion pool / runtime** | Persistent `WorkerPool` (`0.4.1`), ~1m40s (100s) | Ignores `use_pool`; spawns **637 Python processes**, pure-Python DXT, PIL `textures.png`, slow `neutral_fit`, no `MachineCache`/`SkeletonCache`, sequential `editor`→`pivot` (~5–10m) | Hard-disabled (`kUnsupported`); `free_ram()` calls `ctypes.windll` (falls back to 1 worker) |
| **External 50 MB native probe `.exe` spawns** | **510 spawns** (`doa4_costume_probe` + unused `doa4_resource_binding_probe`) + 2.5 GB `binding/` writes + 13 GB `.exe` hashing | **273 spawns** (`doa4_costume_probe` + unused `doa4_resource_binding_probe`) | Windows-only `.exe` binaries |
| **ISO / XDVDFS extraction** | Extracts full **4.18 GB** of `.afs` + XBE when only **~150 MB** of `.xpr`/`.cat` entries are used | Extracts full **~2+ GB** `loadfile.afs` + XBE when only **~90 MB** of entries are used | Blocked by `kUnsupported` |
| **Upfront cold-run SHA-256** | Hashes **~7 GB** of `.afs` (`reuse.input_pins`) + ~350 MB (`engine_fingerprint`) synchronously before worker #1 starts | Hashes **~3 GB** of `.afs` + ~350 MB synchronously before worker #1 starts | Same |
| **Worker caps & OS priority** | `MAX_SLOTS = 8`, `BELOW_NORMAL_PRIORITY_CLASS` | `MAX_SLOTS = 8`, `BELOW_NORMAL_PRIORITY_CLASS` | `ChildJob::Start` & `FolderLock` stubbed out |
| **Per-recipe & install I/O** | Double `.tpr` compile, giant JSON vertex dumps, `verify(out)` re-hashing, `library.py` triple-reads ~670 MB | Same | Same |
| **First-time importer download** | **179 MB zip / 432 MB unpacked** (includes 71.6 MB unused `DOA4CharacterEditor.exe`, 47.6 MB unused `unicorn.lib`, 206 MB of 4× 50 MB probe `.exe`s) | Shares DOA2U zip | No Linux importer zip |

---

## 3. Architecture (6 Subsystems)

### 3.1 In-Game Persistent Headless Probe (`dead_or_alive_4 --costume-probe-server`)

Empirically, Python float64 `calibration_math.py` differs from DOA4 PPC math by up to `9.59e-7` (`skeleton-native.bin`) and `2.38e-7` (`palette-batch-native.bin`), which can flip float32 vertex outputs by 1 ULP and break SHA-256 / DOA ONLINE SHA-1 parity. However, **`dead_or_alive_4` already compiles the exact DOA4 PPC functions (`sub_8241AEA8` skeleton solver + DOA4's quaternion/matrix slerp callees) natively on both Windows and Linux**, and `templates.json` confirms the DOA4 skeleton/limb tables are byte-identical between `retail` and `rev1`.

- Add `src/doa4_costume_probe.h` / `src/doa4_costume_probe.cpp`, dispatched early in `main()` when `--costume-probe-server` is passed — **before** SDL, Vulkan, audio, or window initialization.
- Loads the game's `default.xex` image read-only into guest memory (or loads relocated `native-*.bin` tables when given a `retail` XEX, falling back cleanly if needed) once at startup (~20 ms).
- Serves a simple length-prefixed binary protocol over stdin/stdout:
  - `OP_SKELETON_BATCH (1)`: takes `skeleton-cases.bin` bytes → executes `sub_8241AEA8` per case → returns exact `skeleton-native.bin` bytes (`failures=0`).
  - `OP_PALETTE_BATCH (2)`: takes `palette-batch.bin` bytes → executes DOA4's exact slerp function per `(other, base)` matrix pair → returns exact `palette-batch-native.bin` bytes (`failures=0`).
  - `OP_QUIT (0)`: exits 0 cleanly.
- `palette-policy-native.json` is a 242-byte static DOA4 table emitted directly in Python (zero IPC round-trip).
- **Zero external probe `.exe` spawns:** Each persistent Python `BatchRunner` worker keeps **one** lightweight `dead_or_alive_4 --costume-probe-server` child alive (or shares a pool via pipe) for the entire import, reducing 510 DOA2U / 273 DOA3 × 50 MB process launches to **~1 ms per costume**.
- **Eliminate `doa4_resource_binding_probe` at runtime:** Its output (`binding/original.tpr` + `resource-native.log`) is a redundant self-check never written to any final costume. Skipping it saves **~2.5 GB** of temp writes and **~13 GB** of `.exe` SHA-256 hashing per DOA2U run (binding correctness remains verified by unit tests and `expected_outputs.json` SHA-256).
- **Backward compatibility:** If `DOA4_COSTUME_PROBE_EXE` is unset and legacy `doa4_costume_probe[_rev1].exe` exists (e.g. standalone dev script), fall back transparently.

### 3.2 Port All `0.4.1` Speedups to DOA3 (`tools/doa3_importer/`)

- Add `tools/doa3_importer/batch_worker.py` reusing `tools/doa2u_importer/worker_pool.py`, `fast_textures.py`, `fast_fit.py`, and `fast_runtime.py`:
  - Persistent `BatchRunner` executes `prepare_doa2u_conversion`, `prepare_doa2u_arm_skeleton`, `fit_doa2u_conversion`, and `doa2u_body_writer` (pre-compiled `editor` + `pivot` AST-patched variants) **in-process**, eliminating all **637 Python subprocess spawns**.
  - Installs `fast_textures` (NumPy DXT + texture cache), `fast_fit` (vectorized `neutral_fit`), `MachineCache` (resettable Unicorn RAM with DOA3 `_MemoryProxy` wrapped cleanly per job), `SkeletonCache`, PIL `textures.png` skip, and in-process AFS extraction.
  - Preserves 100% of DOA3's unique shims (`_MemoryProxy`, LNK morphs, hair collider polish, specular/chrome materials, bone basis permutations, Section 2 reflection commands).
- Update `tools/doa3_importer/convert.py`:
  - Wire `WorkerPool` + `batch_worker.py --serve` by default (`use_pool=True`, matching DOA2U).
  - Unify `editor` and `pivot` jobs into a **single shared `WorkerPool` queue** so slow tails in one route never starve cores waiting for the other route to start.

### 3.3 Shared Next-Gen Cold-Import Pipeline Optimizations (DOA2U + DOA3)

1. **Eliminate cold-start hashing stall (`reuse.py`):**
   - **Async background `input_pins`:** On a cold run (when `reuse` store has no existing entries, detected in <1 ms via `os.scandir`), do **not** block worker launch for 12–20s hashing 7 GB of `.afs` files! Start workers immediately while computing `input_pins` on a background thread; `store.put()` awaits the pin future when storing completed outputs. On a warm run (reuse entries exist), check fast stat cache `(path, size, mtime_ns) -> sha256` (invalidated automatically on any size/mtime change, with optional `--strict-pins` full re-hash).
   - **Fast `engine_fingerprint`:** When `<doa2u>/importer.json` exists with a verified `content_id` (verified by the game's unpack step), derive `engine_fingerprint` from `content_id` + the 9 derived template hashes (~7 MB) + importer script hashes instead of re-hashing 800+ files (~350 MB) on every run.
2. **In-memory / compact-binary step handoff inside `BatchRunner`:**
   - Replace multi-megabyte JSON float dumps between `fit_doa2u_conversion` (`manifest.json` + `report.json`) and `doa2u_body_writer` with an in-memory object cache in `BatchRunner` (falling back to JSON when steps run standalone).
   - Skip `binding/` directory creation and `cli.verify(out)` redundant SHA-256 hashing of intermediate logs (`skeleton-native.log`, `fit-native.log`, `resource-native.log`, `inspection.json`, etc.) during pooled batch builds — final costume files are still verified against `expected_outputs.json` and `manifest2` SHA-1.
   - Eliminate unnecessary double `.tpr` disk write/read between `compile_package` and `compile_whole_arm` by passing the in-memory `bytearray`/`bytes` directly when invoked inside `BatchRunner`.
3. **Worker scaling & priority:**
   - Now that heavy 50 MB external probes are gone (worker RSS drops to ~200–280 MB), raise `MAX_SLOTS` from `8` to `16` (`min(cores - 1, floor(free_ram * 0.6 / WORKER_PEAK), 16)` with `WORKER_PEAK = 320 MiB`).
   - Use `NORMAL_PRIORITY_CLASS` (instead of `BELOW_NORMAL_PRIORITY_CLASS`) during active foreground modal import so OS background tasks don't starve conversion workers.
4. **Single-pass `library.py` install:**
   - Eliminate reading ~670 MB three separate times (`_hash_sources` → copy → post-write verification re-read). Compute `(size, sha1)` in a single streaming pass while copying into the staged library folder, and verify the written manifest metadata + file sizes/digests without a redundant full-tree re-read (preserving the test seam `_after_manifest` for integrity tests).

### 3.4 Selective ISO / XDVDFS Extraction (`src/doa4_doa2u_import_disc.cpp`, `src/doa4_doa3_import_disc.cpp`)

- Today, picking a DOA2U or DOA3 `.iso`/`.xiso` copies the entire **4.18 GB** (`datadvd.afs` + `datahdd.afs` + `datahdd2.afs` + `DOA2.xbe`) or **~2+ GB** (`loadfile.afs` + `Default.xbe`) to disk before Python even starts.
- **New selective extractor:**
  - Read only the XBE (`DOA2.xbe` / `Default.xbe`, ~4–8 MB) **plus** the AFS header/entry tables (~64 KB) directly from the XDVDFS stream.
  - Extract only the needed costume `.xpr`/`.cat` AFS entries (~150 MB for DOA2U, ~90 MB for DOA3) into `<work>/DOA2/entries/` (or `<work>/DOA3/entries/`) alongside a small manifest (`afs-index.json`) mapping `(archive, entry_index) -> extracted_file` + archive header metadata (for reuse pinning!).
  - `extract_afs_entries()` in `fast_runtime.py` and `sources.py` checks for this pre-extracted entry directory first (zero-copy / instant read!) and falls back to full `.afs` archives seamlessly when the user picks an already-extracted game folder.
  - Result: **25× less disc extraction I/O** (~1–2s instead of ~20–30s on NVMe; ~5s instead of ~90s on HDD/microSD).

### 3.5 Lean Cross-Platform Importer Asset (`tools/doa2u_stage.py`, `tools/doa2u_asset.py`, `src/doa4_doa2u_importer_get.cpp`)

- **Strip unused / superseded files from the staged importer tree:**
  - Remove `engine/DOA4CharacterEditor.exe` (**71.6 MB** — completely unused at runtime).
  - Remove `engine/_internal/python/Lib/site-packages/unicorn/lib/unicorn.lib` (**47.6 MB** — unused static link library).
  - Remove `engine/_internal/native/` (**206.4 MB** — 4× 50 MB Windows-only probe `.exe`s + `rexruntime.dll` + `rexgpu-xenos.dll`, replaced by `dead_or_alive_4 --costume-probe-server`).
  - Keep `engine/README.txt` (editor author credits), `engine/_internal/engine.zip`, `engine/_internal/data/` (minus the 9 derived templates), `engine/_internal/python/` (lean runtime), `importer/doa2u_importer/`, and `importer/doa3_importer/`.
  - **Result:** Windows importer zip shrinks from **179 MB → ~22–28 MB** (~7× smaller download, ~7× faster unpack!).
- **Faster download + unpack in `src/doa4_doa2u_importer_get.cpp`:**
  - Compute SHA-256 **inline while streaming the download** instead of reading the zip a second time from disk.
  - Increase zip write buffer size and skip unnecessary per-file `fs::create_directories` syscalls by caching created parent directories during unpack.
- **Linux standalone importer asset (`DOA2U-importer-linux-<hash>.zip`):**
  - Add `--platform windows|linux` support to `tools/doa2u_stage.py` and `tools/doa2u_asset.py` (with `doa2u_importer_pin_linux.txt` alongside `doa2u_importer_pin.txt`).
  - Linux bundle packages the exact same platform-neutral `engine.zip`, `engine/_internal/data/`, `importer/doa2u_importer/`, `importer/doa3_importer/`, plus a relocatable `python-build-standalone` (Python 3.12, glibc 2.17+ / `GLIBC <= 2.35`) with manylinux `numpy` and `unicorn` wheels (~25–30 MB zipped).
  - Also support `DOA4_IMPORTER_PYTHON` env override for local dev/testing without re-packaging the zip.
- Update `tools/doa2u_third_party.json`, `THIRD_PARTY_NOTICES.md`, and `tools/doa2u_asset.py` / `tests/tools/test_release_tools.py` to match the lean dual-platform staging rules while keeping the zero-game-bytes gate intact.

### 3.6 Native Linux Costume Import (`src/` + `tools/`)

1. **POSIX `ChildJob` (`src/doa4_doa2u_import_runner.cpp`):**
   - Implement `#ifndef _WIN32` using `fork`/`execv` (or `posix_spawn`) with `setpgid(0, 0)` so the child + all workers + probe live in one process group.
   - Redirect stdin to `/dev/null` and stdout/stderr to the import log file (`O_CREAT | O_WRONLY | O_TRUNC`).
   - `running()` uses non-blocking `waitpid(pid_, &status, WNOHANG)` (caching exit code); `Kill()` and `~ChildJob()` send `kill(-pid_, SIGKILL)` + reap so cancellation never leaves orphan Python/probe processes.
2. **POSIX `FolderLock` (`src/doa4_doa2u_importer_get.cpp`):**
   - Implement `#ifndef _WIN32` using `open("<folder>/.doa2u-importer.lock", O_CREAT | O_RDWR, 0600)` + `flock(fd, LOCK_EX | LOCK_NB)`.
3. **Enable Linux Import Flows (`src/doa4_doa2u_import_flow.cpp`, `src/doa4_doa3_import_flow.cpp`, `src/doa4_menu.cpp`):**
   - Remove the `!fx_.windows` `kUnsupported` early return on Linux.
   - Resolve `kPythonRel` per platform (`engine/_internal/python/python.exe` on Windows; `engine/_internal/python/bin/python3` on Linux) and pass `--probe-exe <current dead_or_alive_4 exe>` into the importer command.
   - Select the platform pin (`doa2u_importer_pin_linux.txt` on Linux, `doa2u_importer_pin.txt` on Windows).
   - Verify SDL3 file/folder picker in `doa4_menu.cpp` works cleanly on Linux.
4. **Cross-Platform Python Portability (`tools/doa2u_importer/` & `tools/doa3_importer/`):**
   - Implement Linux `/proc/meminfo` (`MemAvailable:`, fallback `MemFree:` + `Cached:`) in `free_ram()` for both DOA2U and DOA3 so Linux gets full multi-core parallelism instead of silently falling back to 1 slot.
   - Implement POSIX `_end_tree()` (`os.killpg` with `start_new_session=True` on spawned slots) in `convert.py` and `worker_pool.py`.
   - Handle case-insensitive Xbox filenames (`DOA2.xbe`/`doa2.xbe`, `Default.xbe`/`default.xbe`, `datadvd.afs`, `loadfile.afs`, `default.xex`) on case-sensitive Linux filesystems (ext4/btrfs) in `sources.py`, `doa3_importer/sources.py`, and `reuse.py`.

---

## 4. Verification & Performance Targets

### Correctness Gates
1. **Bit-exact probe parity test:** Compare `dead_or_alive_4 --costume-probe-server` output byte-for-byte against `doa4_costume_probe_rev1.exe` on real `skeleton-cases.bin` and `palette-batch.bin` fixtures (0 differing bytes).
2. **100% SHA-256 full-catalog verification (Windows & WSL2 Linux):**
   - Full cold DOA2U import (all **252 assets**) → **252/252 exact SHA-256 match** against `tools/doa2u_importer/data/expected_outputs.json` on Windows **and** WSL2 Linux.
   - Full cold DOA3 import (all **91 assets**) → **91/91 exact SHA-256 match** against `tools/doa3_importer/data/expected_outputs.json` on Windows **and** WSL2 Linux.
3. **Existing & new unit/host test suites:**
   - All DOA2U & DOA3 importer Python test suites (`tests/tools/test_doa2u*.py`, `tests/tools/test_doa3*.py`, `tests/tools/test_release_tools.py`).
   - Relevant C++ host tests (`doa2u_import_disc`, `doa2u_import_runner`, `doa2u_import_flow`, `doa2u_importer_get`, `doa3_import_flow`) on Windows and Linux.
   - `tools/game_bytes_check.py` + `tools/doa2u_asset.py` gate pass on lean staged Windows and Linux trees.

### Target Cold Benchmarks (Ryzen 7 9800X3D)
| Metric | Baseline (0.4.39) | Target | Expected Speedup |
|---|---|---|---|
| **DOA2U cold conversion (252 costumes, Windows)** | ~100s | **≤20s** | **≥5×** |
| **DOA2U cold end-to-end incl. ISO + pins + install** | ~150s+ | **≤28s** | **≥5×** |
| **DOA3 cold conversion (91 costumes, Windows)** | ~300s+ | **≤15s** | **≥20×** |
| **DOA3 cold end-to-end incl. ISO + pins + install** | ~350s+ | **≤20s** | **≥17×** |
| **DOA2U & DOA3 cold import (WSL2 Linux)** | Unsupported | **≤25s / ≤18s** (exact SHA-256 parity with Windows) | Native parity |
| **First-time importer zip download** | 179 MB (432 MB unpacked) | **~25 MB (~90 MB unpacked)** | **~7×** |
