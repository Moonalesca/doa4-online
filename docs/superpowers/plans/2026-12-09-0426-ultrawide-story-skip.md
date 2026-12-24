# 0.4.26 Track B Implementation Plan: Ultrawide (21:9 / 32:9) & Skippable Story Endings

**Spec:** `docs/superpowers/specs/2026-12-09-0426-ultrawide-story-skip-design.md`
**Execution Mode:** Native inline TDD (`executing-plans`), pinned SDK `C:\Users\fsop1\doa4\sdk-041` (`REXSDK_DIR` / `DOA4_SDK`, `DOA4_PGO=off`).

## Tasks

### Task 1: Ultrawide state module, cvars, host test, and handoff census
- Create `src/doa4_ultrawide.h` and `src/doa4_ultrawide.cpp` (using `"doa4_sdk.h"` for `REXCVAR_DECLARE` / `REXCVAR_GET`).
- Add `doa4_aspect_ratio` and `doa4_skippable_endings` to `src/doa4_cvars.cpp`.
- Add `"doa4_aspect_ratio"` and `"doa4_skippable_endings"` to `kPortNotCarried[]` in `tests/host/np_handoff_host_test.cpp`.
- Create `tests/host/ultrawide_host_test.cpp` and `tests/host/run_ultrawide_test.bat` (using pinned LLVM, testing `AspectFromText`, `AspectText`, `LatchValue`, `Constants` bit patterns, `Latch` idempotency, `FallBackTo16x9`, `Active`, `Values`), and register `run_ultrawide_test.bat` in `tests/host/posix_manifest.txt`.
- Verify RED→GREEN via `run_ultrawide_test.bat`, `np_handoff`, and `test_release_tools.py` manifest checks.
- Commit.

### Task 2: Copy generator, drift test, hook wiring, and startup patch
- Create `tools/make_ultrawide_copies.py` adapted for `sdk-041` (`<rex/ppc/hook.h>`, `kVectorMaskL`) and `tests/tools/test_ultrawide_copies.py`.
- Run `py -3 -I tools/make_ultrawide_copies.py` to generate `src/doa4_ultrawide_copies.cpp` from `wt-0426/generated/default`.
- Run `py -3 -I tests/tools/test_ultrawide_copies.py -v` and confirm all 3 tests pass.
- Wire `src/doa4_suits_hooks.cpp` (`Call_sub_823C1280`, `Call_sub_823C15E8`), `src/dead_or_alive_4_app.h` (`#include "doa4_ultrawide.h"`, `SetUpUltrawide()`, `uw::Latch(...)` in `SetUpExtras`), and `CMakeLists.txt` (`src/doa4_ultrawide.cpp`, `src/doa4_ultrawide_copies.cpp`).
- Commit.

### Task 3: ESC menu controls & hitbox overlay ultrawide viewport fix
- TDD RED→GREEN in `tests/host/hitboxes_host_test.cpp`: add tests for `ComputePresentViewport` (`letterbox=true` vs `letterbox=false`, invalid/zero dimensions).
- Implement `ComputePresentViewport` in `src/doa4_hitboxes.h` and `src/doa4_hitboxes.cpp`.
- Update `src/doa4_hitbox_overlay.cpp` to read `present_letterbox` (cached with `RegisterChangeCallback`, matching `doa4_net_overlay.cpp`) and call `ComputePresentViewport`.
- Wire `DrawAspectSettings()` under `DrawVideoSettings()` and `kSkippableEndingsLabel` under `DrawIntroSettings()` in `src/doa4_menu.h` and `src/doa4_menu.cpp`, updating `WidestRow()` and guarding `host_.extras`.
- Run `hitboxes`, `ultrawide`, `display`, `online_view`, and `np_handoff` host tests.
- Commit.

### Task 4: Full verification, Windows build, and fresh whole-branch code review
- Run `py -3 -I tests/tools/test_ultrawide_copies.py -v`.
- Run host test suite for all touched/adjacent modules (`ultrawide`, `hitboxes`, `music_mute`, `age_sync`, `online_view`, `suits_bust`, `display`, `language`, `np_handoff`) with `REXSDK_DIR=C:\Users\fsop1\doa4\sdk-041`.
- Run `test_release_tools.py` manifest/table/pinned-LLVM checks.
- Run incremental Windows build (`DOA4_SDK=C:\Users\fsop1\doa4\sdk-041`, `DOA4_PGO=off`, `tools\np_build.bat build`) and reset `generated/default/codegen.build.stamp`.
- Dispatch one fresh read-only code reviewer subagent over Track B's diff (`e2e5e339..HEAD`), address any Critical/Important findings in one TDD pass, re-verify tests + build, clean up scratch files, and report results.
