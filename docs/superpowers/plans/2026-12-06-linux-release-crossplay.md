# Linux Release Builds & Windows↔Linux Cross-Play Implementation Plan

> **For agentic workers:** REQUIRED SUB-SKILL: Use superpowers:subagent-driven-development (recommended) or superpowers:executing-plans to implement this plan task-by-task. Steps use checkbox (`- [ ]`) syntax for tracking.

**Goal:** Produce a ready-to-download `DOA4-<tag>-Linux-x64.tar.gz` (plus `SHA256SUMS-linux.txt`) alongside the Windows zip on every future `netplay-release.yml` run, with Windows↔Linux cross-play in both DOA ONLINE and Direct Netplay.

**Architecture:** Fix the broken Linux compile (`picosha2` → `doa4_sha256.h`), add a deterministic release-identity build ID for CI release builds so Windows and Linux match in Direct Netplay without wire changes, add a Linux release staging script with full safety refusals, and add an `ubuntu-22.04` `build-linux` job to `.github/workflows/netplay-release.yml` that feeds the single `publish` job.

**Tech Stack:** C++23, CMake / Ninja, Clang 23, Python 3, GitHub Actions (`ubuntu-22.04` & `windows-2025-vs2026`), XXH3, SHA-256 (`doa4_sha256.h`).

**Spec:** `docs/superpowers/specs/2026-12-06-linux-release-crossplay-design.md`

## Global Constraints

- Both Windows and Linux release builds compile with `-march=x86-64-v2`, `-ffp-contract=off`, `-fno-math-errno`, and `-DDOA4_RPO_RELEASE=ON`.
- Zero wire-protocol changes to `np_wire` (`uint64_t build` stays 64-bit).
- Local `dev` builds keep the per-file binary XXH3 `ComputeBuildId()` check.
- Linux release builds target `ubuntu-22.04` (`GLIBC <= 2.35`, `GLIBCXX <= 3.4.30`) with `$ORIGIN` RPATH and bundled `librex*.so*`, `libSDL3.so*`, `libTracyClient.so*` (never system Vulkan/Mesa/glibc).
- Release staging never includes game data (`*.xex`, `*.afs`, `*.sfd`, `*.dat`), refuses `TEST_BUILD_MARKER`, requires `RELEASE_MARKER`, and never collides with Windows' loose `SHA256SUMS.txt` or `THIRD_PARTY_NOTICES.md`.
- `.github/workflows/netplay-release.yml` keeps its strict `PUBLISH RULE` (no `workflow_dispatch` trigger added).
- `.github/workflows/linux-build.yml` keeps its existing `test_linux_workflow` invariants intact.
- All tests in `tests/tools/test_release_tools.py` and affected host tests must pass.

## Review Focus

1. **Stale `pgo/` fails Windows CI release build:** Modifying `src/` and `CMakeLists.txt` invalidates `pgo/source.txt` for `0.4.2`, causing `pgo_source_id.py check` to exit 1. Expected: remove stale `0.4.2` `pgo/` files so CI runs a clean plain Windows build until a fresh profile is recorded. (Pinned in Task 4.)
2. **Broken or escaping `.so` symlinks in Linux tarballs:** A symlink in the build directory pointing outside the build tree or dangling would silently break `$ORIGIN` loading on user machines. Expected: `release_stage_linux.py` refuses broken symlinks and symlinks escaping the build dir, while preserving valid intra-dir SONAME symlinks (e.g. `libSDL3.so.0 -> libSDL3.so.0.x.y`). (Pinned in Task 3.)
3. **Partial or dev commit defines accidentally activating cross-platform build ID:** If `DOA4_RELEASE_TAG` is `"dev"` or either commit define is empty/non-hex, a developer build could accidentally share a build ID with another local build. Expected: `ReleaseBuildIdentityKey()` returns empty unless `tag != "dev"` and both commits are 7–40 lowercase hex digits, falling back to per-file binary hashing. (Pinned in Task 2.)
4. **Asset name collision between Windows and Linux staging in `publish`:** Uploading both `release-staging` and `release-staging-linux` to `gh release create` would fail if both contain `SHA256SUMS.txt` or `THIRD_PARTY_NOTICES.md`. Expected: `release-staging-linux` contains ONLY `DOA4-<tag>-Linux-x64.tar.gz` and `SHA256SUMS-linux.txt`. (Pinned in Task 3 & Task 4.)
5. **Hidden `GLIBCXX` / `GLIBC` version creep on Ubuntu 22.04:** Installing a newer GCC toolchain on `ubuntu-22.04` can silently pull in `GLIBCXX_3.4.31+` symbols that fail to load on stock Ubuntu 22.04 / Debian 12. Expected: `build-linux` checks `readelf --version-info` on `dead_or_alive_4` and all bundled `.so` files and fails CI if any `GLIBC > 2.35` or `GLIBCXX > 3.4.30` symbol is required. (Pinned in Task 4.)

---

### Task 1: Fix Linux compile break in `doa4_updater.cpp` (`picosha2` → `doa4_sha256.h`)

**Files:**
- Modify: `src/doa4_updater.cpp:1-20, 416-435`
- Modify: `tests/host/run_updater_refusal_test.bat:19`
- Modify: `tests/host/run_updater_test.bat:17`
- Modify: `tests/host/posix_manifest.txt:35-36, 115`
- Modify: `tests/tools/test_release_tools.py:4520-4521, 4674, 4688, 4709, 4972-4977`

**Interfaces:**
- Consumes: `doa4::Sha256(std::span<const uint8_t> data) -> std::array<uint8_t, 32>` from `src/doa4_sha256.h`
- Produces: `src/doa4_updater.cpp` compiles on POSIX with zero SDK thirdparty includes; `updater_refusal` host test needs no `-I {SDK}/thirdparty`.

- [ ] **Step 1: Update `tests/tools/test_release_tools.py` to expect zero unresolved POSIX includes and no `{SDK}/thirdparty` flag on `updater_refusal`**

Update `UPDATER_REFUSAL_FLAGS` to `["-D_GLIBCXX_ASSERTIONS", "-D_CRT_SECURE_NO_WARNINGS", "-DDOA4_UPDATER_HOST_TEST", "-pthread"]`, remove `PICOSHA2` special-case allowlist from `test_release_tools.py:4708-4709`, and change line `4976` to assert `unresolved == set()`.

- [ ] **Step 2: Run `test_release_tools.py` to confirm it fails before the source fix**

Run: `python -I tests/tools/test_release_tools.py`
Expected: FAIL mentioning `picosha2/picosha2.h` and `updater_refusal` flags.

- [ ] **Step 3: Replace `picosha2/picosha2.h` with `doa4_sha256.h` in `src/doa4_updater.cpp`**

In `src/doa4_updater.cpp`:
- Replace `#include "picosha2/picosha2.h"` (line 16) with `#include "doa4_sha256.h"` (and `#include <span>`).
- In `Sha256File(const fs::path& file, std::string* error)` (`#if !defined(_WIN32)` branch, lines 421-432): read all bytes of `file` into `std::vector<uint8_t>` (returning `fail("cannot open it ...")` / `fail("cannot read it")` on error), compute `const auto digest = doa4::Sha256(bytes);`, and format `digest` into a 64-character lowercase hex string.

- [ ] **Step 4: Add `src/doa4_sha256.cpp` to the updater host tests and update `posix_manifest.txt`**

- Add `"%~dp0..\..\src\doa4_sha256.cpp"` to the `clang-cl` line in `tests/host/run_updater_refusal_test.bat` and `tests/host/run_updater_test.bat`.
- In `tests/host/posix_manifest.txt`: update line 115 (`updater_refusal`) to include `src/doa4_sha256.cpp` and drop `-I {SDK}/thirdparty`, and update the note on lines 35-36.

- [ ] **Step 5: Run tests to verify they pass**

Run:
- `tests\host\run_updater_refusal_test.bat`
- `tests\host\run_updater_test.bat`
- `python -I tests/tools/test_release_tools.py`
Expected: All pass with 0 failures.

- [ ] **Step 6: Commit**

```bash
git add src/doa4_updater.cpp tests/host/run_updater_refusal_test.bat tests/host/run_updater_test.bat tests/host/posix_manifest.txt tests/tools/test_release_tools.py
git commit -m "fix(linux): use doa4_sha256.h in doa4_updater.cpp instead of removed picosha2"
```

---

### Task 2: Cross-platform release build ID for Direct Netplay

**Files:**
- Modify: `CMakeLists.txt:219-229`
- Modify: `src/net/np_rules.h`
- Modify: `src/net/np_rules.cpp:780-795`
- Modify: `src/net/np_session.cpp:418-466`
- Modify: `tests/host/np_rules_host_test.cpp`

**Interfaces:**
- Consumes: `DOA4_RELEASE_TAG`, `DOA4_RELEASE_PORT_COMMIT`, `DOA4_RELEASE_SDK_COMMIT`, `DOA4_RPO_RELEASE` compile definitions from `CMakeLists.txt`.
- Produces:
  - `std::string doa4::np::rules::ReleaseBuildIdentityKey(std::string_view tag, std::string_view port_commit, std::string_view sdk_commit);`
  - Returns `"release\n<tag>\n<port_commit>\n<sdk_commit>\n"` when `tag` is non-empty and not `"dev"`, and both commits match 7–40 lowercase hex digits (`[0-9a-f]{7,40}`); otherwise returns `""`.
  - `ComputeBuildId()` in `src/net/np_session.cpp` hashes `ReleaseBuildIdentityKey(...)` via `Xxh3` (mapping `0` → `1`) when `DOA4_RPO_RELEASE` is defined and the key is non-empty; otherwise keeps the existing per-file binary XXH3 hash.

- [ ] **Step 1: Write failing unit tests in `tests/host/np_rules_host_test.cpp`**

Add tests for `ReleaseBuildIdentityKey`:
- Valid release (`"alpha-v0.4.3"`, 40-char port hex, 40-char sdk hex) returns `"release\nalpha-v0.4.3\n<port>\n<sdk>\n"`.
- Same inputs produce identical keys; differing tag, port commit, or sdk commit produce distinct keys.
- `"dev"` tag, empty tag, empty commit, uppercase/non-hex commit, or commit shorter than 7 / longer than 40 chars all return `""`.
- `MismatchAdvice("alpha-v0.4.3", "alpha-v0.4.3")` no longer contains `"unless one is native Linux"`.

- [ ] **Step 2: Run `run_np_rules_test.bat` to verify it fails**

Run: `tests\host\run_np_rules_test.bat`
Expected: FAIL (`ReleaseBuildIdentityKey` not declared).

- [ ] **Step 3: Implement `ReleaseBuildIdentityKey` and update `MismatchAdvice` in `src/net/np_rules.h` & `src/net/np_rules.cpp`**

- Declare and implement `ReleaseBuildIdentityKey(std::string_view tag, std::string_view port_commit, std::string_view sdk_commit)` in `doa4::np::rules`.
- Update `MismatchAdvice` line 789 to: `"Both games say the same version (" + (cross ? m + ", " + t : m) + ") but the builds differ: download it again from the Releases page."`

- [ ] **Step 4: Wire `DOA4_RELEASE_PORT_COMMIT` / `DOA4_RELEASE_SDK_COMMIT` in `CMakeLists.txt` and `ComputeBuildId()` in `src/net/np_session.cpp`**

- In `CMakeLists.txt` (lines 221-228): add cache strings `DOA4_RELEASE_PORT_COMMIT` (`""`) and `DOA4_RELEASE_SDK_COMMIT` (`""`), and pass them in `target_compile_definitions` for `dead_or_alive_4` and `dead_or_alive_4_common`.
- In `src/net/np_session.cpp` (`ComputeBuildId`): under `#if defined(DOA4_RPO_RELEASE) && defined(DOA4_RELEASE_TAG) && defined(DOA4_RELEASE_PORT_COMMIT) && defined(DOA4_RELEASE_SDK_COMMIT)`, call `rules::ReleaseBuildIdentityKey(DOA4_RELEASE_TAG, DOA4_RELEASE_PORT_COMMIT, DOA4_RELEASE_SDK_COMMIT)`; if non-empty, hash it with `Xxh3`, log `"build id: <hex> (release identity <tag>)"`, and return `h == 0 ? 1 : h`. Otherwise fall through to the existing per-file binary hash.

- [ ] **Step 5: Run host tests to verify they pass**

Run:
- `tests\host\run_np_rules_test.bat`
- `tests\host\run_np_online_test.bat`
- `python -I tests/tools/test_release_tools.py`
Expected: All pass.

- [ ] **Step 6: Commit**

```bash
git add CMakeLists.txt src/net/np_rules.h src/net/np_rules.cpp src/net/np_session.cpp tests/host/np_rules_host_test.cpp
git commit -m "feat(netplay): use deterministic release-identity build ID for cross-OS Direct Netplay"
```

---

### Task 3: Linux release staging tool (`tools/release_stage_linux.py`) & tests

**Files:**
- Create: `tools/release_stage_linux.py`
- Modify: `tests/tools/test_release_tools.py`
- Modify: `.gitattributes` (if LF rule needed — check `test_release_tools.py` LF check)

**Interfaces:**
- Consumes: `changelog_section`, `release_stage.TEST_BUILD_MARKER`, `release_stage.RELEASE_MARKER`, `release_stage.holds_marker`, `release_stage.sha256`, `release_stage.TAG`, `release_stage.COMMIT`, `release_stage.GAME_DATA`.
- Produces: CLI `python3 -I tools/release_stage_linux.py --build <dir> --out <staging> --tag <alpha-vX.Y.Z> --port-commit <sha> --sdk-commit <sha> [--changelog <path>] [--extra <name>]`
  - Outputs **exactly two files** in `--out`:
    1. `DOA4-<tag>-Linux-x64.tar.gz` (containing `dead_or_alive_4` mode `0755`, all `librex*.so*`, `libSDL3.so*`, `libTracyClient.so*` from `--build` preserving valid intra-dir symlinks, `SHA256SUMS.txt` hashing `dead_or_alive_4` and each regular `.so` file, `THIRD_PARTY_NOTICES.md`, `README-netplay.txt` with Linux instructions + CHANGELOG section).
    2. `SHA256SUMS-linux.txt` containing `"<sha256>  DOA4-<tag>-Linux-x64.tar.gz\n"`.

- [ ] **Step 1: Write failing tests in `tests/tools/test_release_tools.py` for `tools/release_stage_linux.py`**

Add tests covering:
- Exact staged set (`DOA4-alpha-v0.3.0-Linux-x64.tar.gz`, `SHA256SUMS-linux.txt` — no `SHA256SUMS.txt` or `THIRD_PARTY_NOTICES.md` loose in `--out`).
- Tarball contents: `dead_or_alive_4` has `0755` mode, all `librex*.so*` / `libSDL3.so*` / `libTracyClient.so*` present, valid intra-dir SONAME symlink (e.g. `libSDL3.so.0 -> libSDL3.so.0.2.0`) preserved as symlink, `SHA256SUMS.txt` inside tarball matches binary + regular `.so` files, `THIRD_PARTY_NOTICES.md` and `README-netplay.txt` (with changelog section and Linux instructions) present.
- Loose `SHA256SUMS-linux.txt` matches SHA-256 of `DOA4-alpha-v0.3.0-Linux-x64.tar.gz`.
- Refusals: missing `dead_or_alive_4`, missing `librexapp.so`, game data (`*.xex`, `*.afs`, `*.sfd`, `*.dat`), `TEST_BUILD_MARKER` present, `RELEASE_MARKER` absent, non-empty `--out`, bad `--tag` / `--port-commit` / `--sdk-commit`, missing CHANGELOG section, broken symlink or symlink escaping `--build`.

- [ ] **Step 2: Run `test_release_tools.py` to confirm new tests fail**

Run: `python -I tests/tools/test_release_tools.py`
Expected: FAIL (`release_stage_linux.py` not found).

- [ ] **Step 3: Implement `tools/release_stage_linux.py`**

Implement `check_args(a)`, `discover_runtime_libs(build_dir)`, `readme_text(...)`, `stage(a)`, and `main(argv=None)` reusing `release_stage` helpers (`holds_marker`, `sha256`, `TAG`, `COMMIT`, `GAME_DATA`, `TEST_BUILD_MARKER`, `RELEASE_MARKER`) and `tarfile.open(..., "w:gz")` with deterministic sorted member order and explicit permissions (`0755` for `dead_or_alive_4` and regular `.so` files, `0644` for text files). Refuse any symlink whose resolved target does not exist or lies outside `os.path.realpath(build_dir)`.

- [ ] **Step 4: Run `test_release_tools.py` to verify all tests pass**

Run: `python -I tests/tools/test_release_tools.py`
Expected: PASS (0 failures).

- [ ] **Step 5: Commit**

```bash
git add tools/release_stage_linux.py tests/tools/test_release_tools.py
git commit -m "feat(release): add tools/release_stage_linux.py and unit tests"
```

---

### Task 4: Wire `build-linux` (`ubuntu-22.04`) and cross-play defines into `.github/workflows/netplay-release.yml`, drop stale `0.4.2` PGO profile

**Files:**
- Modify: `.github/workflows/netplay-release.yml`
- Modify: `tests/tools/test_release_tools.py`
- Remove: `pgo/doa4.profdata`, `pgo/source.txt`

**Interfaces:**
- Consumes: `tools/release_stage_linux.py` (Task 3), `DOA4_RELEASE_PORT_COMMIT` & `DOA4_RELEASE_SDK_COMMIT` CMake options (Task 2).
- Produces: `.github/workflows/netplay-release.yml` with parallel `build` (Windows) and `build-linux` (`ubuntu-22.04`), both passing release commit defines and `-DDOA4_RPO_RELEASE=ON`, feeding `publish` with both `release-staging` and `release-staging-linux`.

- [ ] **Step 1: Add workflow wiring assertions to `tests/tools/test_release_tools.py`**

Add `test_netplay_release_linux_job(root)` checking `.github/workflows/netplay-release.yml`:
- Both Windows `build` and Linux `build-linux` pass `-DDOA4_RELEASE_PORT_COMMIT=` and `-DDOA4_RELEASE_SDK_COMMIT=` and `-DDOA4_RPO_RELEASE=ON` and `-march=x86-64-v2`.
- `build-linux` runs on `ubuntu-22.04`, calls `tools/release_stage_linux.py`, checks `ldd` and `readelf --version-info` (`GLIBC <= 2.35`, `GLIBCXX <= 3.4.30`), and uploads `release-staging-linux`.
- `publish` lists `build-linux` in `needs:`, downloads both `release-staging` and `release-staging-linux`, and passes both to `gh release create`.
- `netplay-release.yml` still has no `workflow_dispatch` trigger.

- [ ] **Step 2: Run `test_release_tools.py` to verify new assertions fail**

Run: `python -I tests/tools/test_release_tools.py`
Expected: FAIL on `test_netplay_release_linux_job`.

- [ ] **Step 3: Update `.github/workflows/netplay-release.yml`**

1. In Windows `build` job `Configure and build`: read `SDK_COMMIT` from `netplay_sdk.txt` and pass `-DDOA4_RELEASE_PORT_COMMIT=%GITHUB_SHA% -DDOA4_RELEASE_SDK_COMMIT=%SDK_COMMIT%` to `cmake --preset win-amd64-release`.
2. Add `build-linux` job (`needs: preflight`, `runs-on: ubuntu-22.04`, `timeout-minutes: 180`):
   - Checkout `doa4-recomp` (`persist-credentials: false`).
   - Clone pinned `rexglue-sdk` from `netplay_sdk.txt` with submodules.
   - Install Clang 23 (`apt.llvm.org/llvm.sh 23`), CMake >= 3.25 (Kitware apt repo for `jammy`), Ninja, `libstdc++-12-dev` (preferred for Ubuntu 22.04 `GLIBCXX_3.4.30` compatibility), and SDL3/X11/Wayland/Vulkan/audio/GTK3 dev packages.
   - Step `Configure and build (Linux)`: configure `linux-amd64-release` with `clang-23`/`clang++-23`, `-march=x86-64-v2`, `-DREXGLUE_SKIP_CODEGEN=ON`, `-DDOA4_RELEASE_TAG=${{ needs.preflight.outputs.tag }}`, `-DDOA4_RELEASE_REPO=${{ github.repository }}`, `-DDOA4_RELEASE_CHANNEL=alpha`, `-DDOA4_RPO_RELEASE=ON`, `-DDOA4_RELEASE_PORT_COMMIT=${{ github.sha }}`, `-DDOA4_RELEASE_SDK_COMMIT=$commit`. Build modular Linux SDK targets (`rexbase rexppc rexkernel rexapp rexfilesystem rexapu rexhid rexui rexgpu rexxam rexxbdm rexgpu-xenos-null rexgpu-xenos-vulkan rexapu-sdl3 rexhid-sdl3 rexui-sdl3`) at `-j 4`, then `dead_or_alive_4` at `-j 2`.
   - Step `Verify runtime libraries and ABI floor`: verify `ldd` has zero `not found`, `librexapp.so` exists beside `dead_or_alive_4`, and `readelf --version-info` across `dead_or_alive_4` and bundled `.so` files requires no `GLIBC > 2.35` and no `GLIBCXX > 3.4.30`.
   - Step `Stage (Linux)`: run `python3 -I doa4-recomp/tools/release_stage_linux.py --build doa4-recomp/out/build/linux-amd64-release --out staging-linux --tag ${{ needs.preflight.outputs.tag }} --port-commit $GITHUB_SHA --sdk-commit $commit`.
   - Upload `staging-linux` as artifact `release-staging-linux` (`retention-days: 1`).
3. In `publish` job:
   - Add `build-linux` to `needs:`.
   - Download `release-staging-linux` into `staging-linux`.
   - Pass `@(Get-ChildItem staging) + @(Get-ChildItem staging-linux)` to `gh release create`.
   - Update release notes to mention both `DOA4-<tag>-Windows-x64.zip` and `DOA4-<tag>-Linux-x64.tar.gz`.

- [ ] **Step 4: Remove stale `0.4.2` PGO profile files (`pgo/doa4.profdata`, `pgo/source.txt`)**

Run: `git rm pgo/doa4.profdata pgo/source.txt`
Verify `python -I tools/pgo_source_id.py check --sdk-from pin` exits 0 with plain-build output (`pgo: none`).

- [ ] **Step 5: Run `test_release_tools.py` to verify all tests pass**

Run: `python -I tests/tools/test_release_tools.py`
Expected: PASS (0 failures).

- [ ] **Step 6: Commit**

```bash
git add .github/workflows/netplay-release.yml tests/tools/test_release_tools.py pgo/
git commit -m "ci(release): add Ubuntu 22.04 Linux release build and cross-play commit defines"
```

---

### Task 5: End-to-end verification & Windows↔Linux cross-play smoke-test checklist

**Files:**
- Create: `docs/LINUX_CROSSPLAY_SMOKE.md`

**Interfaces:**
- Consumes: All changes from Tasks 1–4.
- Produces: Passing local verification suite + concise cross-play smoke test guide for Linux testers.

- [ ] **Step 1: Write `docs/LINUX_CROSSPLAY_SMOKE.md`**

Document the exact manual verification steps once CI produces `DOA4-<tag>-Linux-x64.tar.gz`:
1. Verify checksum (`sha256sum -c SHA256SUMS-linux.txt`), extract tarball, verify `ldd ./dead_or_alive_4` has no missing libs.
2. Launch `./dead_or_alive_4`, point to extracted DOA4 game files, confirm Vulkan renders and audio/gamepad work.
3. **DOA ONLINE cross-play:** Join the same DOA ONLINE room from Linux and Windows; play a full 2-round match; confirm 0 desyncs.
4. **Direct Netplay cross-play:** Host on Windows, Join from Linux (and vice versa); confirm handshake succeeds without `kBuild` refusal and 0 desyncs over a full match.

- [ ] **Step 2: Run full local verification suite**

Run:
- `python -I tests/tools/test_release_tools.py`
- `python -I tools/run_host_tests_posix.py --check-names`
- `python -I tools/pgo_source_id.py check --sdk-from pin`
- `tests\host\run_updater_refusal_test.bat`
- `tests\host\run_updater_test.bat`
- `tests\host\run_np_rules_test.bat`
- `tests\host\run_np_online_test.bat`
Expected: Every single command exits 0 with all checks passed.

- [ ] **Step 3: Commit**

```bash
git add docs/LINUX_CROSSPLAY_SMOKE.md
git commit -m "docs: add Windows-Linux cross-play smoke test checklist"
```
