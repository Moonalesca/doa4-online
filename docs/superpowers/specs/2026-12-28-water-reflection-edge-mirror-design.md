# Planar Water Reflection Cosmetic Fix Design

**Date:** 2026-12-28
**Status:** Implemented and verified on `0.4.49`
**Scope:** Cosmetic rendering fix for all 5 wavy planar-reflection water stages (`Experimental Playground`, `Kyoto in Bloom` Day/Night, `Savannah Safari` ×2)

## Problem

During Hitomi's Story Mode Round 6 pre-fight cutscene (`STAGE 07`, Experimental Playground `0x0A`, `scene == 0x34`), the camera pans across the pond for ~4 seconds at only `0.67 m` above the flat water plane (`Y = -0.4419`). Across the entire pan, reflected palm trunks and foliage on the lower-left portion of the pond warp, zig-zag, fold back along the bottom/left edges, and strobe sharply where reflected palm fronds meet the blue sky.

Live ablations (including exact 4K `3×` + `16× AF` + `FXAA Extreme` A/B captures) and exact wireframe projection (`stg.afs[5]`, `Obj[93]`) proved three compounding retail DOA4 bugs:

1. **Vertex-stage perspective divide in Water VS (`0x8215EEF8`):**
   Retail VS pre-divides reflection screen UVs per vertex (`o1.xy = (clip.xy / clip.w + 1) * 0.5`). Experimental Playground's water mesh is ~14× coarser than Kyoto/Safari (`p95 = 18.6 m`, `max = 120.9 m`). At `0.67 m` camera height, 105 water triangles cross the near plane (`near = 0.30`) and 80 foreground triangles exhibit `> 5 px` `o1.xy` perspective-interpolation error — up to **82.0 px horizontally and 13.0 px vertically** across triangle diagonals, even pushing bottom-left UVs past `[0, 1]` with zero wave/ripple perturbation.
2. **`CLAMP` border smearing on sampler `0xb` (`sub_827179D0`):**
   Retail DOA4 binds the planar reflection texture on sampler 11 (`0xb`) with `AddressU = CLAMP (2)` and `AddressV = CLAMP (2)`. When wave normal perturbation (`c30.yz = 0.04`) or fighter ripples (`c29.x = 0.35`) push screen-edge UVs slightly past `[0, 1]`, `CLAMP` smears texel column/row 0 across the border.
3. **Unscaled `256×256` planar reflection RT aliasing (`0x82E6EE10`):**
   Retail DOA4 renders planar reflections into a `256×256` `A8R8G8B8`/`D24S8` target pair (`0x82E6EE10`, initialized in `sub_824F0C70`). Because `256 < draw_resolution_scale_threshold (320)` (which protects DOA4's `320×180` bloom pass from grid artifacts), ReXGlue leaves the reflection RT unscaled at `256×256` even at 4K (`3×`), so each texel spans `15×8.4` screen pixels. As the camera pans across thin alpha-tested palm leaves against bright blue sky, every leaf edge flips entire `15 px`-wide reflection blocks between dark foliage and bright sky on alternating frames.

## Design

### 1. Projective Reflection UV Fix (`sub_827160F8` + `doa4_water_reflection_edge.h`)

Derive a matched replacement VS (`0x2E0` B) and PS (`0x3A0` B) at runtime from the player's loaded guest image (`0x8215EEF8` and `0x8215F1D8`) — storing **zero retail shader bytes** in the repository — verified by exact SHA-256 digest before patching:

- **Water VS (`0x8215EEF8`, 21 bytes changed, exact retail size `0x2E0`):**
  - Slot 22: preserve retail scalar `addsc0 r0.x, c107.z, r0.y`; write `max r4.___w, r2.wwww, r2.wwww` (`clip.w`).
  - Slot 25: expand `max o3.xyz0, r4.xyzz, r4.xyzz` -> `max o3.xyzw, r4.xyzw, r4.xyzw` (exports `clip.w` in previously unused `o3.w`).
  - Slot 27: replace `rcp r0.x, r2.w` with default NOP `max r0._, r0, r0`.
  - Slot 28: replace `mad r0.xy__, r2.yzzz, r0.xxxx, c255.yyyy` with `add r0.xy__, r2.yzzz, r2.wwww`.
  - Slot 29 (`mul o1.xy__, r0.xyyy, c255.zzzz`): unchanged; exports homogeneous `0.5 * (clip.xy + clip.w)`.
- **Water PS (`0x8215F1D8`, 21 bytes changed, exact retail size `0x3A0`):**
  - Header `+0x48` (`c255.y`, unused in retail PS): set to `2.0f` (`0x40000000`).
  - Slot 6: preserve retail vector `add r5, r0.yyzz, c254.xyyx`; add scalar `rcp r3.___w, r3.w` (`1 / clip.w`).
  - Slot 7: fold retail slots 7+8 (`r1.zw = 2*r1.zw - 1`) into `mad r1.__zw, r1.zzzw, c255.yyyy, c254.xxxx`.
  - Slot 8: projective divide `mul r1.xy__, r1.xyyy, r3.wwww` -> exact `0.5 * (clip.xy / clip.w) + 0.5`.
  - Slot 9 onward: unchanged.

Hook `sub_827160F8` (`fx_InitFlatWaterRippleRecord`): after `__imp__sub_827160F8` populates `DAT_831a7914` and `DAT_831a791c`, create both patched shaders via `sub_82751AF0` / `sub_827517E8` (passing through `np_session.cpp`'s rollback canonicalization hook), atomically swap both slots with `DOA4_RB_ANNOUNCE`, and release the unused retail shader objects via `sub_827516E0` / `sub_82751628` with an isolated stack frame. If SHA-256 verification or allocation fails, keep the retail pair intact.

### 2. Sampler `0xb` `CLAMP -> MIRROR` Border Fix (`sub_827179D0`)

After `__imp__sub_827179D0` runs, suppress `g_gfx_WrapperRenderStateCache->recording` (`0x83579C68`) with `SuppressRecordingGuard` (announcing via `DOA4_RB_ANNOUNCE`) and set sampler `0xb` `AddressU` / `AddressV` to `D3DTADDRESS_MIRROR (1)` via `__imp__sub_827662C0`.

### 3. `512×512` Auto-Scaling Planar Water Reflection Pass (`0x82E6EE10`, `sub_82474658`, `sub_827179D0`)

Keep `draw_resolution_scale_threshold = 320` unchanged (protecting DOA4's `320×180` bloom pass, `256×256` `R32F` water ripple physics, and non-water mirror stages) and upgrade ONLY the 5 wavy water stages' planar reflection pass from `256×256` to `512×512`:

- **One-time allocation (`EnsureHiResWaterReflectionTargets` in `sub_827160F8`):** verify `max(DAT_83579c48, 1472) + 448 <= 2048` (`ComputeHiResReflectionEdramLayout`, pinning at `>= 1472` so a later 1×->2× MSAA switch `1440 -> 1472` never overlaps; `color = 1472`, `depth = 1696`, end `1920 <= 2048`), allocate `512×512` `A8R8G8B8` color + `D24S8` depth render targets via `__imp__sub_8274E6B0` (avoiding stage-order-dependent `g_rb_d3d_map` entries for transient surfaces) and a dedicated `512×512` `A8R8G8B8` `D3DTexture` via `__imp__sub_8274E590` (avoiding overflowing the `256×256` reflection texture slot inside each stage `.xpr`). On failure, release partials via `__imp__sub_8274C998` and keep retail `256×256`.
- **Transient pass swap (`ScopedHiResWaterReflectionPass` in all 5 wavy water reflection passes: `sub_825E2F18`, `sub_82616768`, `sub_82629398`, `sub_826C2B78`, `sub_826C64B0`/`sub_826C6960`):** acquire-load `g_hires_refl_tex`, verify live `DAT_83579c48 <= g_hires_color_base`, and temporarily swap the 16-byte `(w, h, depth_rt, color_rt)` block at `0x82E6EE10 + 0x10..+0x1F` via `EngageHiResReflectionPassFields` / `RestoreHiResReflectionPassFields` (with `DOA4_RB_ANNOUNCE`), restoring exact retail bytes before returning.
- **Resolve & bind redirect (`sub_82474658` & `sub_827179D0`):** `sub_827160F8` clears `g_last_replaced_xpr_tex` on stage init so a reloaded stage never inherits a prior stage's reflection pointer; when `t_hires_resolve_active && r3 == 0x82E6EE10 && r4 != 0`, `sub_82474658` records `g_last_replaced_xpr_tex = r4` and redirects `r4 = g_hires_refl_tex`. In `sub_827179D0`, when `r5 == g_last_replaced_xpr_tex`, redirect `r5 = g_hires_refl_tex`.
- **Scaling result:** `512×512` at `1×` (4× retail pixels), `1024×1024` at `2×` (16×), and `1536×1536` at `3×` (36×). On 4K (`3×` + `16× AF` + `FXAA Extreme`), Experimental Playground lower-left tree-reflection block flicker drops from `block8 d2 = 8.82`, `rev>15 = 1.84%`, `rev>25 = 0.29%` to `block8 d2 = 2.44`, `rev>15 = 0.00%`, `rev>25 = 0.00%`.

## Netplay / Rollback Safety

- Zero retail shader bytes in the repository; SHA-256 verification guards against image mismatch.
- `sub_827160F8` runs on water-stage loads and round/scene resets, while its inner shader-creation block runs once on the first water-stage load before any fight frame; both shader handles are created via `sub_82751AF0` / `sub_827517E8` (canonicalized by `Xxh3` content hash in `np_session.cpp`), stored into statically tracked `.data` slots `0x831A7914` / `0x831A791C` (registered in `StaticRbD3dSurfaceSlots()`) with `DOA4_RB_ANNOUNCE`, and unused retail shaders are only released when freshly created in that same call.
- `EnsureHiResWaterReflectionTargets` allocates process-lifetime `512×512` resources once before any fight frame (`sub_8274E6B0` notifies `NoteRbD3dSurface` cleanly); `0x82E6EE10 + 0x10..+0x1F` is restored to its exact retail 16 bytes before each reflection pass returns, leaving guest `.data` bit-identical at every frame boundary / rollback snapshot.
- `sub_827179D0`'s sampler override leaves `g_gfx_WrapperRenderStateCache`'s deferred queue bit-identical to retail.
- Pure C++ helpers in `src/doa4_water_reflection_edge.h` are covered by host tests (`tests/host/water_reflection_edge_host_test.cpp`) on Windows and Linux POSIX CI.
