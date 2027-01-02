# Planar Water Reflection Cosmetic Fix Implementation Plan

> **For agentic workers:** Implemented and verified in `wt-0448-online-fixes` (branch `0.4.49`).

**Goal:** Eliminate the Experimental Playground lower-left water warping/zig-zagging, border edge smearing, and low-res tree-reflection aliasing strobe across all 5 planar-reflection water stages while keeping netplay/rollback state safe and storing zero retail shader bytes.

**Architecture:**
- Pure, host-testable C++20 module `src/doa4_water_reflection_edge.h`:
  - Xenos ALU bitfield encoders and in-place VS/PS projective-UV patchers gated by exact retail SHA-256 digests (`doa4_sha256.h`).
  - `SuppressRecordingGuard` + `ApplyReflectionMirrorOverride` for sampler `0xb` `CLAMP -> MIRROR`.
  - `ComputeEdramTileCount32bpp`, `ComputeHiResReflectionEdramLayout`, `CanUseHiResReflectionAtEdramBase`, `ShouldRedirectWaterResolveTarget`, `ShouldRedirectWaterBindTexture`, `EngageHiResReflectionPassFields`, `RestoreHiResReflectionPassFields`, and `HiResReflectionPassGuard` for the `512×512` auto-scaling planar reflection pass.
- Pass scope bridge `src/doa4_water_reflection_pass_scope.h` shared with `src/doa4_kyoto_reflection_hooks.cpp` (`sub_82616768`, `sub_82629398`, `sub_825E2F18`, `sub_826C2B78`).
- Guest hooks in `src/doa4_water_reflection_edge_hooks.cpp`:
  - `REX_HOOK_RAW(sub_827160F8)`: clears stale stage reflection pointer, performs one-time atomic swap of `DAT_831a7914` / `DAT_831a791c` to runtime-derived projective-UV water VS/PS via `sub_82751AF0` / `sub_827517E8`, and performs one-time `512×512` reflection RT/texture allocation (`__imp__sub_8274E6B0` / `__imp__sub_8274E590`) pinned at EDRAM base `>= 1472`.
  - `REX_HOOK_RAW(sub_826C64B0)` / `REX_HOOK_RAW(sub_826C6960)`: `ScopedHiResWaterReflectionPass` for Stage `0x19`.
  - `REX_HOOK_RAW(sub_82474658)`: redirects `0x82E6EE10` resolve destination to the dedicated `512×512` texture while `t_hires_resolve_active`.
  - `REX_HOOK_RAW(sub_827179D0)`: redirects the matched stage reflection texture to the `512×512` texture and applies post-bind sampler `0xb` `AddressU/V = MIRROR` with recording suppressed.
- Host test suite in `tests/host/water_reflection_edge_host_test.cpp`, `tests/host/run_water_reflection_edge_test.bat`, and `tests/host/posix_manifest.txt`.

## Verification Checklist
- [x] Offline bit-exact verification against dumped retail water VS (`0x8215EEF8`) and PS (`0x8215F1D8`)
- [x] Host test suite (`run_water_reflection_edge_test.bat`, `run_rb_d3d_shader_state_test.bat`, `run_rb_owner_table_test.bat`, `run_host_tests_posix.py --check-names`)
- [x] Live headless visual & quantitative proof on Experimental Playground (`hires_3x_exact` at 4K `3×` + `16× AF` + `FXAA Extreme` -> `1536×1536` refl, `hires_1x` -> `512×512` refl) and Kyoto (`frame 1450`)
- [x] Clean warning-free rebuild
- [x] Fresh adversarial code review on complete diff (including Part 3 `512×512` reflection pass; all 5 Important + Minor items resolved)
- [x] Clean standalone playtest folder updated for user hand-check
