# Linux Release Builds & Windows↔Linux Cross-Play Design

## Intent & Why

Linux players currently have to clone the repository, install a full Clang 23 + CMake + Ninja + SDL3/Vulkan toolchain, and compile `dead_or_alive_4` from source for every release. Meanwhile, Windows players download a ready-to-play `DOA4-<tag>-Windows-x64.zip` from GitHub Releases.

The goal is to ship a ready-to-download Linux x86-64 archive (`DOA4-<tag>-Linux-x64.tar.gz`) alongside the Windows zip on **every future release**, and ensure **Windows and Linux players can play together** in both DOA ONLINE and Direct Netplay.

## Goals

1. **Ready-to-play Linux download on every release:** Every `netplay-release.yml` run produces both `DOA4-<tag>-Windows-x64.zip` and `DOA4-<tag>-Linux-x64.tar.gz` (plus `SHA256SUMS-linux.txt`) in the same GitHub draft release.
2. **Broad Linux distro compatibility:** Built on `ubuntu-22.04` (glibc 2.35) with `$ORIGIN` RPATH and bundled ReXGlue / SDL3 / Tracy shared libraries so it extracts and runs on Ubuntu 22.04+, Debian 12+, SteamOS / Steam Deck, Fedora, and Arch without compiling.
3. **Full Windows↔Linux cross-play:**
   - **DOA ONLINE (`rpo`):** Linux release builds compile with `-DDOA4_RPO_RELEASE=ON` and `-DDOA4_RELEASE_TAG=<tag>`, matching Windows' `kBuildId` (`DOA4_NETPLAY_VERSION`).
   - **Direct Netplay (Host/Join):** Official CI release builds on Windows and Linux compute the same deterministic 64-bit handshake `build` ID so Windows and Linux players on the same release can connect directly without wire-protocol changes.
4. **Fix the currently broken Linux build:** Replace the removed `picosha2/picosha2.h` include in `src/doa4_updater.cpp` with the repo's portable `src/doa4_sha256.h` so Linux compiles cleanly again on `0.4.1`/`0.4.2+`.
5. **Preserve all release safety rails:** No game data (`*.xex`, `*.afs`, `*.sfd`, `*.dat`), refuse `DOA4_RPO_TEST_BUILD`, require `DOA4_RPO_RELEASE`, require matching `CHANGELOG.md` section, and keep existing `tests/tools/test_release_tools.py` invariants intact.

## Non-Goals (Deferred)

- **Linux in-game "Check for Updates" (`LinuxHttpGet` in `src/doa4_updater.cpp`):** Stays a clean stub for now; Linux players download the new `.tar.gz` from Releases.
- **Linux DOA2U importer auto-download (`src/doa4_doa2u_importer_get.cpp`):** Deferred to a follow-up.
- **Linux PGO profile generation:** Windows keeps its PGO profile; Linux builds as a standard `-O3 -march=x86-64-v2` release build for now.
- **AppImage / Flatpak / ARM64 Linux:** Out of scope for this pass.

## Anti-Goals

- Never ship a Linux archive that silently links against Ubuntu 24.04-only glibc 2.39 symbols and crashes on Ubuntu 22.04 / Debian 12.
- Never break Windows↔Windows Direct Netplay or DOA ONLINE compatibility, or weaken local `dev` build mismatch detection.
- Never bundle system GPU/Vulkan/Mesa/glibc libraries (which break host Vulkan drivers).
- Never publish a release with only Windows or only Linux; both must succeed for the draft release to be created.

## Constraints

- **CPU & FP determinism:** Both Windows and Linux release builds must compile with `-march=x86-64-v2`, `-ffp-contract=off`, and `-fno-math-errno` (already enforced in `CMakeLists.txt`). Recompiled PPC code uses IEEE-754 hardware `sqrt` and `std::fma` (correctly rounded on both MSVC UCRT and glibc `libm`).
- **No wire-protocol break:** `np_wire` `Hello` / `Welcome` `uint64_t build` field format stays unchanged.
- **Release asset naming & non-collision:** Windows stages loose `.exe`/`.dll` files and `SHA256SUMS.txt` at the top level of the GitHub release for the Windows in-game updater. Linux must NOT overwrite `SHA256SUMS.txt` or `THIRD_PARTY_NOTICES.md` in the combined release upload; Linux top-level release assets are `DOA4-<tag>-Linux-x64.tar.gz` and `SHA256SUMS-linux.txt` (with `SHA256SUMS.txt`, `THIRD_PARTY_NOTICES.md`, and `README-netplay.txt` inside the `.tar.gz`).
- **RPATH:** `rexglue-sdk` already sets `INSTALL_RPATH = "$ORIGIN"` and `BUILD_WITH_INSTALL_RPATH = ON` on Linux targets. All bundled `.so` files (and their SONAME symlinks) must sit beside `dead_or_alive_4` inside the `.tar.gz`.
- **`libstdc++` compatibility:** Ubuntu 22.04 ships `libstdc++-12-dev` (`GLIBCXX_3.4.30`). If `rexglue-sdk` + `doa4-recomp` require `libstdc++-13` or `14`, the builder must ensure the packaged binary does not fail at launch on Ubuntu 22.04 / Debian 12 (preferring `libstdc++-12-dev` if it compiles cleanly, and verifying max `GLIBC` / `GLIBCXX` symbol versions in CI).

## Approaches Considered

### 1. CI Release Pipeline
- **Option A — Parallel `build-linux` job inside `.github/workflows/netplay-release.yml` (Chosen):** Runs `build-linux` (`ubuntu-22.04`, Clang 23, `-DDOA4_RPO_RELEASE=ON`) in parallel with Windows `build` and test jobs. `publish` downloads both staging artifacts and creates one draft release with both Windows and Linux assets.
  - *Why chosen:* Guarantees every release ships Windows + Linux together in lockstep, with a single version/tag/changelog check.
- **Option B — Separate `linux-release.yml` workflow uploading to the draft release later (Rejected):** Risks publishing a release before Linux finishes or having version drift between workflows.

### 2. Direct Netplay Cross-Play Build Check
- **Option 1 — Deterministic release-identity build ID for CI releases (Chosen):** Pass `DOA4_RELEASE_PORT_COMMIT` and `DOA4_RELEASE_SDK_COMMIT` from `netplay-release.yml` into both Windows and Linux CMake configures. When `DOA4_RPO_RELEASE` is defined, `DOA4_RELEASE_TAG` is not `"dev"`, and both commit defines are non-empty, `ComputeBuildId()` hashes `"release\n<tag>\n<port_commit>\n<sdk_commit>\n"` via XXH3 instead of raw OS executable/DLL/SO bytes. Local `dev` builds keep the existing per-file binary hash.
  - *Why chosen:* Zero wire-protocol changes; Windows and Linux release binaries built from the exact same commits automatically produce the same 64-bit `build` ID and cross-play in Direct Netplay, while mismatched versions or local dev builds are still rejected.
- **Option 2 — DOA ONLINE cross-play only (Rejected):** Leaves Direct Netplay broken between Windows and Linux.

## Detailed Design

### Component 1: Linux Compile Fix (`src/doa4_updater.cpp`)
- Remove `#include "picosha2/picosha2.h"` (removed in SDK v0.13.0).
- Use `doa4::Sha256` from `src/doa4_sha256.h` in `Sha256File()` on non-Windows platforms (streaming/reading the file and formatting the 32-byte digest as 64 lowercase hex characters).

### Component 2: Cross-Platform Release Build ID (`CMakeLists.txt`, `src/net/np_session.cpp`, `src/net/np_rules.cpp`)
- In `CMakeLists.txt`: add cache strings `DOA4_RELEASE_PORT_COMMIT` and `DOA4_RELEASE_SDK_COMMIT` (default `""`), forwarded as compile definitions to `dead_or_alive_4` and `dead_or_alive_4_common`.
- In `src/net/np_session.cpp`:
  - In `ComputeBuildId()`: if `DOA4_RPO_RELEASE` is defined, `DOA4_RELEASE_TAG` is not `"dev"`, and both `DOA4_RELEASE_PORT_COMMIT` and `DOA4_RELEASE_SDK_COMMIT` are non-empty, compute `XXH3("release\n" + tag + "\n" + port_commit + "\n" + sdk_commit + "\n")` (mapping `0` to `1`) and log the release-identity build ID.
  - Otherwise, keep the existing per-file binary XXH3 computation unchanged.
- In `src/net/np_rules.cpp`: update `MismatchAdvice()` so the same-version mismatch string no longer says "unless one is native Linux" as a permanent limitation.
- Add host-test coverage verifying that release-identity build IDs match across platforms and differ when tag, port commit, or SDK commit changes, while `dev` builds still hash local binaries.

### Component 3: Linux Release Staging (`tools/release_stage.py` or `tools/release_stage_linux.py`)
- Stages from `out/build/linux-amd64-release` into an empty output directory:
  - `DOA4-<tag>-Linux-x64.tar.gz` containing:
    - `dead_or_alive_4` (executable bit `0755`)
    - All runtime `.so` files and their SONAME symlinks beside `dead_or_alive_4` (`librex*.so*`, `libSDL3.so*`, `libTracyClient.so*`)
    - `SHA256SUMS.txt` (SHA-256 of `dead_or_alive_4` and each regular `.so` file in the archive)
    - `THIRD_PARTY_NOTICES.md`
    - `README-netplay.txt` (Linux-specific run instructions + CHANGELOG section)
  - `SHA256SUMS-linux.txt` (loose file uploaded alongside the `.tar.gz` on the GitHub release, containing the SHA-256 of `DOA4-<tag>-Linux-x64.tar.gz` so `sha256sum -c SHA256SUMS-linux.txt` verifies the downloaded archive; *builder call*).
- Applies the same safety refusals as Windows staging: missing binary/libs, game data pattern refusal, `TEST_BUILD_MARKER` refusal, `RELEASE_MARKER` requirement, valid tag/commit/CHANGELOG checks.
- Add synthetic unit tests in `tests/tools/test_release_tools.py`.

### Component 4: CI Workflows (`.github/workflows/netplay-release.yml` & `.github/workflows/linux-build.yml`)
- In `netplay-release.yml`:
  - Pass `-DDOA4_RELEASE_PORT_COMMIT=${{ github.sha }}` and `-DDOA4_RELEASE_SDK_COMMIT=$pin.commit` to **both** Windows `build` and Linux `build-linux`.
  - Add `build-linux` job on `ubuntu-22.04` (`needs: preflight`, `timeout-minutes: 180`):
    - Checkout `doa4-recomp` and pinned `rexglue-sdk` with submodules.
    - Install Clang 23, CMake >= 3.25, Ninja, and required X11/Wayland/Vulkan/ALSA/Pulse/PipeWire/GTK3 dev packages.
    - Configure `linux-amd64-release` with `-march=x86-64-v2`, `-DREXGLUE_SKIP_CODEGEN=ON`, `-DDOA4_RELEASE_TAG`, `-DDOA4_RELEASE_REPO`, `-DDOA4_RELEASE_CHANNEL=alpha`, `-DDOA4_RPO_RELEASE=ON`, `-DDOA4_RELEASE_PORT_COMMIT`, `-DDOA4_RELEASE_SDK_COMMIT`.
    - Build modular SDK shared library targets (`-j 4`), then `dead_or_alive_4` (`-j 2`).
    - Verify `ldd` resolves all `DT_NEEDED` libraries with zero `not found`, and verify max required `GLIBC` / `GLIBCXX` versions are compatible with Ubuntu 22.04.
    - Stage via the Linux staging script and upload `release-staging-linux` artifact.
  - Update `publish` job (`needs: [preflight, build, build-linux, host-tests, release-tool-tests, netplay-tool-tests]`): download both `release-staging` and `release-staging-linux`, pass both directories' files to `gh release create`, and mention both Windows and Linux downloads in release notes.
- In `linux-build.yml`: keep it as the fast continuous Linux compile + POSIX host/SDK/thread test check on `main`, aligned with the compile fix.

### Component 5: Cross-Play & CI Verification
- Verify locally (unit tests + `test_release_tools.py`).
- Verify the Linux Ubuntu 22.04 build, `ldd`/symbol checks, and staging script in CI via `linux-build.yml`'s existing `workflow_dispatch` trigger on a feature branch — preserving `netplay-release.yml`'s strict `PUBLISH RULE` (no extra `workflow_dispatch` trigger added to `netplay-release.yml`; *builder call*).
- **PGO profile note (*builder call*):** Because Components 1 and 2 modify `src/` and `CMakeLists.txt`, the checked-in `0.4.2` `pgo/doa4.profdata` + `pgo/source.txt` will fail `pgo_source_id.py check` in `netplay-release.yml`. On the feature branch for the next release, drop the stale `0.4.2` `pgo/` files so `netplay-release.yml` runs a clean plain Windows build + Linux build; a fresh PGO profile can be generated as usual right before cutting the next release.
- Document a quick Windows↔Linux smoke test checklist (extract `.tar.gz` on Linux, launch, connect to Windows in both DOA ONLINE and Direct Netplay, verify 0 desyncs over a full round).

## Left to the Builder

- Whether Linux staging lives as `--platform linux` inside `tools/release_stage.py` or as a sibling `tools/release_stage_linux.py` (whichever keeps `test_release_tools.py` cleanest).
- Exact CMake >= 3.25 installation method on `ubuntu-22.04` (e.g., Kitware apt repo or `pip install cmake`).
- Exact `libstdc++` selection on `ubuntu-22.04` (`libstdc++-12-dev` first; if `rexglue-sdk` requires `libstdc++` 13+, handle compatibility explicitly and verify via `readelf --version-info` in CI).
- Exact list of Linux SDK modular targets to build in the `-j 4` pre-build step (excluding Windows-only `rexgpu-xenos-d3d12` and `rexhid-xinput`).
- Whether `DOA4-<tag>-Linux-x64.tar.gz` extracts with a top-level folder or flat files (matching Windows zip's convention or standard `.tar.gz` convention).
