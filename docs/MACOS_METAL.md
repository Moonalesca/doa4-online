# Experimental macOS ARM64 native Metal build

This is a development build of DOA4 Online 0.4.48, not an upstream supported release.
It uses the fork from `netplay_sdk.txt` (cb548b425295c05136df35b371e8cf78413f97fe)
with a native Metal driver adapted from ReXGlue pull request #634
(`f5a34069d3f0daeb2c7fa5a075a1e0a361ede149`), itself derived from macXenos.
The driver and shader/header source notices remain intact. The Windows and Linux
presets retain their existing backends and defaults. The native Mac preset
builds Metal without the optional Vulkan/MoltenVK renderer. It does not install
upstream platform updates.

## Launch the game

Double-click `Play DOA4 macOS.command` in Finder or run the following from
the project root.

```sh
./tools/run_macos.sh
```

The tested Metal pass redesign and its exact depth-repeat optimization are
enabled by default in the Mac launcher and packaged release launcher.
Render resolution, MSAA, and game settings are unchanged. To compare the
previous renderer, use `DOA4_MAC_REDESIGN_PERF=0 ./tools/run_macos.sh`.
The exact Beach water correction is independent and remains enabled.
Unproven diagnostic and rejected experiment flags still default to off.

The game attempts public sign-in at startup. Choose a local mode for
single-player or couch play, **DOA ONLINE** for public rooms, or the
**Online** tab for private sessions. To skip public sign-in, run
`./tools/run_macos.sh --offline`. The older `--online` command still works.

All modes use the same executable and settings file under
`out/build/mac-arm64-metal`. Upgrading from the two builds keeps the
original offline settings. If you customized the former online build,
reapply any preferences you want from its separate TOML file. Both modes
use `out/macos-user-data` for saves and online identity.

## Online testing

The preset uses the project's version for the server handshake and keeps
the local executable and runtime library checks for peer compatibility.
Use the same Mac build on both ends for the first private test. No official
release identity is supplied. Public lobby access has been tested. Cross-play, spectating and
rollback during live matches still need verification. Keep the identity
file and logs under `out/macos-user-data/online` private.

Run `bash tests/macos/run_online.sh` to check ARM64 stack switching,
restore, page permissions, event delivery, rollback, handoff and UDP loopback.
This requires the SDK checkout and local UDP sockets. It does not contact the
public server. For a live test, check sign-in, hosting and joining, a full
match with rollback enabled, a rematch and returning to the lobby on both
machines. Check `out/build/mac-arm64-metal/logs` for rollback
refusals and desync reports.

## Graphics and game data

The Mac launcher uses bilinear scaling directly to the display to reduce
fullscreen GPU time on Retina screens. The picture may look softer. To compare
with MetalFX spatial scaling, run `XE_METAL_PRESENT_METALFX=1 ./tools/run_macos.sh`.
Both modes keep the same internal game resolution and aspect ratio.

The launcher explicitly selects `--gpu.driver=metal`. It uses the already
extracted local game files at `out/game-data/DOA4` when available, and an isolated
save/cache directory at `out/macos-user-data`. Set `DOA4_GAME_DATA` to your own
extracted game directory or let the normal setup screen select your game files.
It does not obtain game files from the internet. The matching Rev 1 XEX SHA-1
is `af8011945037b37c98fb8a78d5a4e844dd56c33f`.

Initial build verification: Apple Clang 21 generated an ARM64 Mach-O executable
and Metal module; both the DXIL conversion and Metal IR dynamic libraries
are staged beside it. The headless build environment loaded the Metal module,
but lacked an SDL display/audio device, so interactive rendering and gameplay
require validation in a normal macOS login session.

## Automated Mac releases

`.github/workflows/macos-build.yml` is a reusable, read-only Apple Silicon
build job. It fetches the pinned generated-code checkout using the same
`GENERATED_READ_KEY` Actions secret as upstream, checks out the pinned
SDK, applies the native Metal patch, builds the shader converter
dependencies and the `mac-arm64-metal` preset, then uploads
`release-staging-macos`. The archive contains the normal command launcher,
executable, native Metal runtime libraries (no Vulkan/MoltenVK),
license notices and a checksum. It never includes game data, generated
sources, personal settings, saves or logs.

For the CubicRt fork, `.github/workflows/macos-release.yml` calls that job
and publishes a separate Mac prerelease. Increment
`macos_release_revision.txt` to publish another build of the same netplay
version, or raise `DOA4_NETPLAY_VERSION` for a new game version. A manual
Actions run checks the same version and never overwrites an existing release.
GitHub-hosted ARM64 runners require an authorized read-only deploy key for
the private `dwreckgg/doa4-generated` repository. Add that key as
`GENERATED_READ_KEY` in the fork's Actions secrets; do not commit it or
upload regenerated game sources. No self-hosted runner on a personal Mac
is required.

### Integrating with the upstream release

The original developer can use their existing secret and tag instead of
the fork-specific release wrapper. Copy the reusable workflow, build
script, and staging script along with the Mac port and its dependency
patch. Add the following job to `.github/workflows/netplay-release.yml`:

```yaml
  build-macos:
    needs: preflight
    uses: ./.github/workflows/macos-build.yml
    with:
      tag: ${{ needs.preflight.outputs.tag }}
    secrets:
      GENERATED_READ_KEY: ${{ secrets.GENERATED_READ_KEY }}
```

Add `build-macos` to the existing publish job's `needs` list. Before
publishing, download its staged archive and checksum:

```yaml
      - name: Download staged macOS release
        uses: actions/download-artifact@v4
        with:
          name: release-staging-macos
          path: staging-macos
```

Append the Mac files to the existing PowerShell `$assets` list:

```powershell
$assets += @(Get-ChildItem staging-macos | ForEach-Object { $_.FullName })
```

This keeps Windows and Linux build jobs unchanged, and uses the existing
publisher to include the Mac archive in the same release. Add an
experimental Apple Silicon download note to the release description.
The Mac build intentionally does not claim upstream cross-play
compatibility until that has been tested. The package is not notarized.
The local archive and its dynamic-library dependencies can be verified
without access to the private generated-source repository; the actual
hosted build needs that secret and has not yet been verified.

## Rebuild the existing checkout

The Metal-only preset requires no LunarG Vulkan SDK or MoltenVK. With the
native shader-converter dependencies already built, run:

```sh
cmake --preset mac-arm64-metal -U DOA4_NETPLAY_VERSION
cmake --build --preset mac-arm64-metal --target dead_or_alive_4 -j 4
```

The `-U DOA4_NETPLAY_VERSION` option clears the cached version so CMake picks up
the current release after a branch update.

The preset expects the SDK and shader converter dependencies under
`out/sdk-source`. It uses the local native build of DXIL conversion. The
game's executable and library modules are under `out/build/mac-arm64-metal`.
After changing from an older dual-backend build, reconfigure with the preset.
The release staging tool ignores any stale Vulkan module/runtime in the old
build directory. A developer who needs Vulkan diagnostics can use a separate
configuration with `-DREXGLUE_GPU_VULKAN=ON` and the LunarG SDK; that is not
the native Metal-only release.

## Recover generated sources after an upstream pull

Since 0.4.48, upstream no longer tracks `generated/` in the public
repository. Generate it from your own extracted game (see
`docs/BUILDING.md`, section 8). The manifest expects the game under
`../xex/DOA4`; if you already extracted it to `out/game-data/DOA4`,
a symlink at the expected location is sufficient.

The rollback patch tool checks the number of generated translation units
and instruction counts. Existing checkouts can reuse the previous
partition map from local history if it was removed by the pull. For
example, find the last pre-removal revision with
`git log --all -- generated/default/codegen.partition.json`, then
restore only that partition map locally and regenerate. Do not commit
or publish the regenerated files.

```sh
out/sdk-source/rexglue-sdk/out/mac-arm64/rexglue codegen dead_or_alive_4_manifest.toml --ignore-stamp --threads 4
cmake --preset mac-arm64-metal -U DOA4_NETPLAY_VERSION
cmake --build --preset mac-arm64-metal -j 4
```

## Source recovery if the SDK build folder is removed

Clone the pinned SDK into `out/sdk-source/rexglue-sdk` and check out the
commit from `netplay_sdk.txt`; initialize all its submodules recursively.
Apply `patches/rexglue-b4fd1327-macos-metal.patch` from that SDK checkout,
exactly once. The filename identifies the original SDK base. The patch also
applies cleanly to `cb548b42` and includes
the recovered BSD-licensed Metal reference driver and local adaptations,
so downloading the removed fork again is not necessary.

The shader dependencies used in this build:
- `xenios-jp/DirectXShaderCompiler`, branch `dxilconv-ios-support-xe`,
  commit `664855f893862e9b01ec25891ce1eed3eca1cde5`.
- `xenios-jp/metal-shader-converter`, branch `ios-support-3.1.1`,
  commit `2bbd3665b0143c1f18043ddd9a20de77ba65e834`.
  Apple's converter has its own license and is used only for shader
  conversion. Retain the license and acknowledgements in its include
  directory.

Install DirectX headers with `brew install directx-headers`. Build
the DXIL converter in its checkout with the ARM64 settings in its
`build_dxilconv_macos.sh`, plus `-DXE_DXILCONV_NO_SPIRV=ON` when configuring.
Only the `dxilconv` target is required. Use the build directory
`build_dxilconv_macos` (the preset points at its library). This avoids
building or fetching the optional SPIR-V compiler submodules.

### Vertex fetch byte order

The launcher sets `XE_METAL_DOA4_VERTEX_SELECT=1` to replace the two byte-order
switches in Metal vertex fetches with conditional selects. Vertex libraries
are cached separately for each setting. The first launch may need to compile
them. Use `XE_METAL_DOA4_VERTEX_SELECT=0 ./tools/run_macos.sh` to compare
the original path. Keep the stage, characters and render scale the same.
Compare warmed-up `MetalFrameStats` and `MetalSwapIntervals` samples.
Enable `XE_METAL_PASS_TIMING=1` on both runs for vertex timing.
Run `python3 tests/macos/check_vertex_select.py` to check the integer operations.

### Material bindings and vertex indices

At 3× with `XE_METAL_DOA4_MATERIALS=1`, the renderer resolves texture
bindings and residency on every draw. It shares an upload only if all
descriptor indices match byte for byte in the current open submission.
With `XE_METAL_DOA4_TABLE_PAIRS=1`, each shader stage has 256 buckets
with two entries each. Larger tables above 16 words upload normally.
Compare `MetalTables` uploads per draw with the previous 64 single entries
using `XE_METAL_DOA4_TABLE_PAIRS=0 ./tools/run_macos.sh`. This replaces the material history that failed a binding
verification. `XE_METAL_DOA4_MATERIALS=0` selects the original single-draw
binding memo. Verification mode `XE_METAL_BIND_MEMO=2` tests that original
memo and bypasses the new reuse paths.

The independent sampler lookup compares all six fetch words and four
filter overrides. Water draws bypass it. The first match in every 256
is resolved again and a mismatch disables sampler reuse for the session.
Check `MetalTables` for descriptor reuse, uploads, sampler matches, checks
and disable status. With `XE_METAL_DOA4_BATCH_CONSTANTS=1`, draws with
renamed vertex addresses patch their fetch block in CPU memory before
upload. No read from the write-combined arena is needed for that patch.

`XE_METAL_DOA4_INDEX_SELECT=1` uses integer selects for Apple vertex index
byte order. Line loop closure, base and bounds processing stay in order.
The vertex library cache distinguishes all four combinations of the index
and vertex fetch switches. The first run can need fresh shader compilation.

For a comparison with both optimizations disabled, use the same stage and scale with
`XE_METAL_DOA4_MATERIALS=0 XE_METAL_DOA4_INDEX_SELECT=0 XE_METAL_PASS_TIMING=1 ./tools/run_macos.sh`.
CPU tests are in `tests/macos/check_materials.py` and
`tests/macos/check_vertex_select.py`.

### Whole scene clears at 3×

The launcher sets `XE_METAL_DOA4_4K_CLEAR=1`. A 32-bit single-sample clear
can overwrite contiguous emulated memory directly when it covers all tiles
of a 640×720 or 1280×720 rectangle, begins at the surface origin and fits
without wrapping. This skips packing previous pixels and writes four
identical words per thread. Partial, padded, offset, multisampled and
64-bit clears keep the original path. Both paths update the same tile
ownership and clear records after encoding.

Check `MetalSceneClear` for cumulative depth and color counts. These count
eligible fills, not the number of dirty surfaces saved. Compare the same
stage with `XE_METAL_DOA4_4K_CLEAR=0 XE_METAL_PASS_TIMING=1 ./tools/run_macos.sh`.
Run `python3 tests/macos/check_whole_clear.py` for CPU address and boundary tests.

### Direct scene depth at 3×

With the depth bridge off, the launcher skips the unused R32F conversion for
aligned 640×720 D24S8 scene columns at 3×. The snapshot stays registered
for alias tracking. When all tiles (360 at 1× or 720 at 2×) belong to one matching
depth attachment, the raw resolve reads the center of each 3×3 block and
packs depth and stencil straight into the existing guest writeback path.
At 2× MSAA the game selects guest sample zero, which is Metal sample one.
Mixed ownership, bit-plane stencil extraction or an unavailable stencil
view retains canonical packing. Check `MetalSceneDepth` for direct and
fallback counts. To disable just the 2× depth optimization, run
`XE_METAL_DOA4_4K_MSAA_DEPTH=0 ./tools/run_macos.sh`.
The optimization leaves clear operations and framebuffer pairing unchanged.

Compare the same stage with `XE_METAL_PASS_TIMING=1 ./tools/run_macos.sh`
and with `XE_METAL_DOA4_4K_DIRECT_DEPTH=0` added to that command. Check
the cumulative direct and canonical counts in *MetalSceneDepth* alongside
*MetalGpuBusy* and *MetalFrameStats*. The CPU test
`python3 tests/macos/check_scene_depth.py` checks tile ownership and packed
samples. It does not execute the GPU shaders.

### Read-only vertex fetches at 3×

With `XE_METAL_DOA4_VERTEX_SRV=1`, Metal can generate a single read
path for vertex shaders with known bindings and no memory exports.
The shader key records that decision. Draws using writable memory,
tessellation emulation, and older keys retain dynamic buffer selection.

Look for `MetalVertex: 4K read-only vertex fetch active` in the log.
Compare on the same stage after warmup with
`XE_METAL_DOA4_VERTEX_SRV=0 XE_METAL_PASS_TIMING=1 ./tools/run_macos.sh`.
Run `python3 tests/macos/check_vertex_srv.py` to check the CPU guards.

### Vertex byte orders at 3×

The launcher enables `XE_METAL_DOA4_VERTEX_ORDERS=1` with the 4K settings.
For shaders with one to eight vertex bindings, each binding's byte order
is part of the shader cache key. Each vertex fetch emits only the swaps
required for its binding. Missing bindings, larger layouts and tessellation
emulation retain dynamic selection. Index buffers are unchanged.

Check for `MetalVertex: specialized 4K vertex byte orders active`.
Compare with `XE_METAL_DOA4_VERTEX_ORDERS=0 XE_METAL_PASS_TIMING=1 ./tools/run_macos.sh`
on the same stage with the same characters after shader compilation.
Run `python3 tests/macos/check_vertex_orders.py` for the CPU checks.

### Pixel texture decoding

The launcher sets `XE_METAL_DOA4_PLAIN_FETCH=1` at all scales. For pixel
textures with known signed or unsigned channels, the translator embeds
their sign byte and omits the bias and gamma switches. Integer scaling
and exponent adjustment are specialized independently when
`XE_METAL_DOA4_FETCH_SCALE=1` (default). The translator omits integer
scaling only if all four scale fields are zero. It omits exponent
adjustment only for a zero exponent. The mip flags are unchanged.
Use `XE_METAL_DOA4_FETCH_SCALE=0 ./tools/run_macos.sh` to compare with
sign specialization alone. Unknown, biased and gamma fetches
keep dynamic decoding. The water projection shader stays separate.

Look for `MetalFetch: plain texture decode specialization active` in the
log. The first launch may compile new shader variants. For a comparison
on the same stage, use `XE_METAL_DOA4_PLAIN_FETCH=0 ./tools/run_macos.sh`.
This switch is independent of the 4K settings. Run
`python3 tests/macos/check_plain_fetch.py` to check channel signs and
worker reuse on the CPU.

### Texture gradients at 3×

The launcher enables `XE_METAL_DOA4_ZERO_LOD_BIAS=1`. When both texture
and instruction bias are zero, a plain 2D sample with implicit gradients
can use the coarse derivatives directly. Explicit levels, register
gradients, base maps and nonzero biases retain their original paths.
The shader cache distinguishes zero bias from dynamic bias. The first
run may rebuild pipelines. Look for `MetalFetch: zero-bias 2D gradients emitted`.
Compare with `XE_METAL_DOA4_ZERO_LOD_BIAS=0 XE_METAL_PASS_TIMING=1 ./tools/run_macos.sh`.

### High render scales

The launcher enables `XE_METAL_DOA4_4K_FUSE_SCENE=1` at 3× with
`XE_METAL_SCENE_STRIPS=1`. Only ordinary scene destinations matching both
the expected tiled address and the actual assembly offset can use the
combined write. Look for `MetalScene: fused 4K columns`. Each complete pair
avoids two blits and 31.64 MiB of logical texture reads. The high framebuffer
keeps its separate copy because earlier experiments showed flicker.
Use `XE_METAL_DOA4_4K_FUSE_SCENE=0 ./tools/run_macos.sh` for comparison.
The broader `XE_METAL_DOA4_DUAL_SCENE` override remains off by default.

For eligible 640×720 single-sample RGBA8
halves, the compute shader writes each converted pixel to the strip and
its position in the full scene in one dispatch. At 2× this saves two
blits and 14.06 MiB of logical texture reads per complete pair. Actual
memory traffic and speed depend on the GPU. The combined texture still
requires both halves in one swap with matching byte order.

`MetalScene: dual output ready` indicates pipeline creation. Unsupported
resolves retain the strip copy or generic resolve path. Test dual output with
`XE_METAL_DOA4_DUAL_SCENE=1 ./tools/run_macos.sh` at the same scale.
`python3 tests/macos/check_dual_scene.py` checks coordinates and values
on the CPU. Verify the center seam and reflections in gameplay.

`XE_METAL_RGBA8_STRIP=1` also enables the direct red/blue exchange for
eligible single-sample scaled RGBA8 copies. For a comparison at the same
render scale, run the following from the project root.

```sh
XE_METAL_SCENE_STRIPS=0 XE_METAL_RGBA8_STRIP=0 ./tools/run_macos.sh
```

Set render scale to 2× in Graphics and restart for 2560×1440. Fresh Mac
installations default to native 2× MSAA. To reduce GPU load, check
“Disable 2x MSAA” in Game → Video → Anti-aliasing and restart. Saved
choices take precedence over this default.

At 3× with 2× MSAA enabled, the Mac launcher sets
`XE_METAL_DOA4_4K_MSAA_RESOLVE=1`. Eligible 640×720 RGBA8 columns use both
samples with the same Xenos averaging as the generic path. For known scene
buffers the same dispatch writes both the column and its part of the full
scene. Look for `direct RGBA8 strip path active (2x MSAA)` and
`fused 4K columns` in the log. Compare with
`XE_METAL_DOA4_4K_MSAA_RESOLVE=0 ./tools/run_macos.sh` to use the generic
2× resolve without changing antialiasing or resolution.

For 3× rendering with 2× MSAA, the scene shader expands each normalized
byte to ten bits and averages the two samples using 16-bit integers.
The `MetalPairPack` log confirms the specialized tiled writeback is active
for swapped RGBA8 scene columns. It retains the original guest addresses,
extent checks and optional texture forwarding. To isolate the writeback
change, run `XE_METAL_DOA4_4K_PAIR_PACK=0 ./tools/run_macos.sh`.

The Mac launcher enables two further 3× MSAA optimizations. Set
`XE_METAL_DOA4_4K_HALF_PAIR=0` to restore float texture reads and writes.
The default half path retains integer averaging. The optional float
averaging mode always uses float reads and writes.
With `XE_METAL_DOA4_4K_REUSE_STRIP=1`, eligible guest writes read the
center pixel of each 3×3 block from the strip just resolved in the same
operation. Look for `MetalPairPack: reusing resolved 4K strip`. Forwarded
writes and incompatible formats retain the original source. Set the flag
to zero to compare against reading both MSAA samples again.

At 3× (3840×2160), the launcher sets `XE_METAL_DOA4_4K=1`. With
`XE_METAL_DOA4_4K_BOUNDARY=1`, pending effect maps can submit just before
a 640-wide scene starts, provided no render pass or visibility query is
open. If the maps already submitted, the scene stays together. Check for
`4K maps submitted before scene pass` in the log. To compare with the
previous mid-strip split after 192 draws, launch with
`XE_METAL_DOA4_4K_BOUNDARY=0 ./tools/run_macos.sh`.

With `XE_METAL_DOA4_4K_OVERLAP=1`, frames following at least 1,152 draws
can submit part of the first scene strip once. Every 16 draws from 192
through 288 (or at the extended target described below) the renderer checks that the maps have completed and no
visibility query is open. Any intervening commit cancels the opportunity.

The launcher enables `XE_METAL_DOA4_4K_SCENE_LEAD=1` to start a busy
640-wide scene even without a map kickoff. After two late intervals in
eight and at least 896 draws in the previous frame, the renderer can submit
one batch of at least 128 draws within the first 240 draws. This requires
an idle queue, an open pass and no open visibility query. Compare the same
stage using `XE_METAL_DOA4_4K_SCENE_LEAD=0 ./tools/run_macos.sh`.
Check heavy strip counts, GPU frame gaps and p95 swap intervals together.

With `XE_METAL_DOA4_4K_QUEUE_SCENE=1`, a 3× scene following effect maps
can submit its first 192–288 draws (up to 384 with extended feedback) while one previous submission is still
outstanding on the same Metal queue. This requires an open render pass,
no open visibility query, at least 896 previous draws and two late intervals
in eight. Queued batches always require at least 192 draws.
Look for `MetalSceneQueue` in the log. To compare the previous behavior,
run `XE_METAL_DOA4_4K_QUEUE_SCENE=0 ./tools/run_macos.sh`.

When a heavy 3× scene reaches 288 draws with both map submissions
still pending, the optional late strip experiment allows a later split at 304–448
draws in steps of 16. It checks completion without blocking and requires
the lead map to have finished, an open 640-wide pass, no open visibility
query, sustained lag and at least 1,440 previous draws. A normal submission
cancels this opportunity. Compare `late starts` in `MetalGpuGaps` with
`XE_METAL_DOA4_4K_LATE_STRIP=1 ./tools/run_macos.sh`. The Mac limiter
logs changes in guest vblank requests under `[doa4][PACING]`.

The optional experiment `XE_METAL_DOA4_4K_MAP_PAIR=1` allows
one strip of 224–288 draws behind two outstanding submissions when
the first is this frame's lead effect map and the second immediately
precedes the strip. This requires at least 1,440 draws in the previous
frame, a 640-wide open pass, and no active visibility query. Compare
`paired starts` and `scene/post` in `MetalGpuGaps` with
`XE_METAL_DOA4_4K_MAP_PAIR=0 ./tools/run_macos.sh`.

With `XE_METAL_DOA4_4K_ADAPTIVE=1`, six of the last eight swap intervals
above 17.5 ms lower the thresholds to 896 previous draws and 128
current draws. Two or fewer late intervals restore the original thresholds.
An interval of 50 ms or longer resets the history. The `adaptive` counter
reports the subset of strip submissions that used the lower thresholds.
For a same-stage comparison with the original thresholds, run
`XE_METAL_DOA4_4K_ADAPTIVE=0 XE_METAL_PASS_TIMING=1 ./tools/run_macos.sh`.

For 3× with 2× MSAA the launcher also tests an early submission at 192
draws when the previous frame had 800–895 draws. This requires six late
intervals in the last eight, an open 640-wide scene pass after batched maps,
no active visibility query and at most one outstanding submission.
`MetalStripTrial` reports this group as `compact`. It starts joined and
uses the same paired comparison as other strips, independently of their
timing history. Disable with `XE_METAL_DOA4_4K_COMPACT_STRIP=0`.

At 3× the launcher batches effect maps by default. Set
`XE_METAL_DOA4_4K_MAP_LEAD=1` to try early submission. During sustained
lag after at least 896 draws in the preceding frame, one batch of 16 to 64
draws may submit at a closed effect map boundary if an earlier map is
pending and all previous submissions have completed. The renderer keeps
its visibility query and render pass boundaries. Compare the same stage
with `XE_METAL_DOA4_4K_MAP_LEAD=1 XE_METAL_PASS_TIMING=1 ./tools/run_macos.sh`.

With map lead enabled, set `XE_METAL_DOA4_4K_TUNE_MAPS=1` to compare it with batching during
sustained slowdowns. `MetalMapTrial` reports swap intervals for 32 adjacent
frame pairs with at least 1,440 draws and a difference of at most 48 draws.
The renderer alternates which option goes first. It changes the choice only
if the average gain exceeds 0.2 ms and at least eight more pairs favor
that option by over 0.15 ms. It holds the choice for 600 eligible frames
before measuring again. Reversing an established winner requires two
consecutive wins, with a shorter wait of 96 eligible frames between them. Set
`XE_METAL_DOA4_4K_TUNE_MAPS=0` to keep the existing map lead setting.

At 3× the launcher keeps the early first submission when eligible.
Set `XE_METAL_DOA4_4K_TUNE_STRIP=1` to benchmark it again. With map
leads disabled, Metal can compare submitting the first scene strip early
with keeping the render pass open. When map tuning is active, a batching
win must settle for 64 eligible frames first. The padding comparison takes
priority. `MetalStripTrial` tracks regular (1,180–1,439 draws) and heavy
(1,440 or more) frames separately. Each comparison needs 32 matched pairs.
After 192 unsuccessful attempts the current policy stays in place for
600 eligible frames. Second-strip tuning can proceed during a hold if
the first strip still splits. Required synchronization and draw order
are unchanged. Set `XE_METAL_DOA4_4K_TUNE_STRIP=0` for the original policy.

At 3× the launcher also enables `XE_METAL_DOA4_4K_SECOND_STRIP=1`.
After an early first split and a left 640×720 resolve into a 1280-wide
image, the next 640-wide pass can submit at 288 draws for regular
workloads or 320 for heavy workloads. This requires sustained lag, at
least 1,180 prior draws, an open pass, no open visibility query and at
most one outstanding submission. `MetalSecondTrial` measures each workload
separately using the same 32-pair comparison and attempt limit. Regular
frames start joined and heavy frames start split. Inconclusive results
keep the current choice. Disable this experiment with
`XE_METAL_DOA4_4K_SECOND_STRIP=0 ./tools/run_macos.sh`.

`MetalGpuGaps` groups gaps between completed Metal command buffers by
the next submission. The buckets cover a change in swap index, further
work before the scene, and scene or post work. Pauses of 50 ms or longer
are excluded. The counts cover this queue only and can include pacing.
The map lead count covers the same 128-swap reporting window.

With `XE_METAL_DOA4_4K_BALANCE=1`, late frames can adjust the 128-draw
threshold using completed GPU timestamps. Eight valid pairs of gaps before
and after the early strip produce one decision. A net four votes beyond
a 0.15 ms difference moves the threshold by 16 draws. The launcher enables
`XE_METAL_DOA4_4K_WIDE_BALANCE=1` to allow 64–288 draws and use timing
from both queued and idle submissions. With the default
`XE_METAL_DOA4_4K_LONG_STRIP=1`, frames following at least 1,440 draws can
extend the target up to 384. Above 288 only the exact target is eligible.
Set it to zero to restore the 288 cap. If the GPU waits longer after the
split, the first batch grows. If it waits longer before the split, it shrinks.
Compare with `XE_METAL_DOA4_4K_WIDE_BALANCE=0 ./tools/run_macos.sh`
to restore the 64–192 range and use only idle submissions for feedback.
Gaps of 5 ms or more and pairs crossing swaps are ignored. The normal
192-draw threshold, idle queue requirement and visibility query checks
remain unchanged. Check `MetalStripTiming` for measured gaps and actual
submission sizes. Use `XE_METAL_DOA4_4K_BALANCE=0` for the fixed thresholds.

A normal size or draw-limit submission of a 256×256 RGBA8 map can
also qualify if the very next draw begins a 640-wide scene with no
pass or query open. The log counts these as `regular map starts`.
This trades an extra tile store and reload for earlier GPU work. Compare
the heavy strip submission count in `MetalSceneBatch`, frame intervals
and GPU busy time against the previous behavior with
`XE_METAL_DOA4_4K_OVERLAP=0 XE_METAL_PASS_TIMING=1 ./tools/run_macos.sh`.

The 4K path also combines A0A
conversion and gamma on both ordinary and high RGBA8 array buffers.
Check for `4K direct gamma active` on both buffer types and check
`MetalSceneBatch` for early commits. Light statistics or the light guard
disable this combined pass. Other scales keep their existing behavior.

At 3×, `XE_METAL_DOA4_4K_STRIPS=1` lets Metal use lossless compression
for the single-sample RGBA8 scene at tile zero. `MetalScene: compressible
4K strip` confirms the allocation mode.

With `XE_METAL_DOA4_4K_STRIP_LOAD=1`, a full 1920×2160 scene clear on
the 1920×2208 attachment can use a native Metal clear if all padding
tiles have independent backing (eight at 1× or sixteen at 2× MSAA).
At 2×, if the current attachment owns a single contiguous run in tiles
720–735, the renderer first copies that run to canonical EDRAM and
rechecks ownership. Unknown or fragmented padding keeps the scissored
clear. Use `XE_METAL_DOA4_4K_SAVE_PADDING=0 ./tools/run_macos.sh` to
disable this copy and compare `MetalStripLoad` counts and GPU time.
The launcher compares native and scissored clears once per renderer during
sustained lag. Sampling starts after four consecutive eligible frames with
equal scene column counts, 10 to under 30 ms per swap and at most 48 draws of
change between neighbors. This keeps alternating startup workloads from
using up the comparison budget. Count columns before checking whether a
previous clear already saved the padding. Each pair needs equal column counts and at
least 1,180 draws per frame. After 192 attempts without enough matching
pairs, the renderer keeps scissored clears and resumes second-strip tuning. `MetalPaddingTrial` reports 32 adjacent pairs
within 48 draws. Saving padding requires a mean gain above 0.2 ms and a net
eight wins by more than 0.15 ms. Otherwise the renderer keeps scissored
clears. Set `XE_METAL_DOA4_4K_TUNE_PADDING=0` to always save eligible padding
when `XE_METAL_DOA4_4K_SAVE_PADDING=1`.

After a native clear, the renderer invalidates clean copies of padding
held by this attachment. The guest clear still covers
exactly 360 tiles at 1× or 720 at 2× MSAA. For a complete 2× column,
both samples are overwritten, so the renderer can also fill the contiguous
EDRAM range without first packing the old attachment. Partial, wrapped
and 4× MSAA clears keep the general path. Compare with
`XE_METAL_DOA4_4K_MSAA_CLEAR=0 ./tools/run_macos.sh`. Check
`MetalSceneClear` for whole fills and `MetalStripLoad` for color clears.
Check `MetalStripLoad` for native and scissored counts. Compare the same
stage with `XE_METAL_DOA4_4K_STRIP_LOAD=0 XE_METAL_PASS_TIMING=1 ./tools/run_macos.sh`.
Run `python3 tests/macos/check_strip_load.py` for CPU ownership tests.

Actual compression and speed depend on the GPU. To compare the previous
allocation on the same stage, run
`XE_METAL_DOA4_4K_STRIPS=0 XE_METAL_PASS_TIMING=1 ./tools/run_macos.sh`.
Compare the scene fragment time, GPU busy time and swap intervals together.

Run `XE_METAL_DOA4_4K=0 ./tools/run_macos.sh` for a same-scale baseline
if brightness flickers or frame pacing worsens. Keep dual output and
`XE_METAL_FUSE_PRESENT` disabled. To isolate the older direct gamma
experiment, add `XE_METAL_DOA4_DIRECT_GAMMA=1` to that baseline.
The experimental pass combines channel selection and gamma on scaled RGBA8
A0A frames at 08E62000, 0920C000 and 08688000. The high buffer 1F90F000
keeps the separate conversion path in both runs.

The launcher uses `XE_METAL_DOA4_FAST_A0A=1` for the fixed BGR1 mapping on
RGBA8 array snapshots. Set it to 0 to compare the generic shader. Both
paths retain the separate gamma pass. Every 128 swaps, `MetalSwapIntervals`
reports the median, 95th percentile, maximum and count above 17 ms.
These are intervals between guest swaps, not display timestamps.

Brightness readback is off by default. For diagnostics, `XE_METAL_LIGHT_STATS=1` samples three
strips for the first 10800 swaps. When a scene assembly is available,
`raw` measures the composite before correction. Compare it with `scene`,
`before` (after conversion, before gamma) and `after` (after gamma).
MetalLight includes the
framebuffer address, draw count and skipped draws. A scene value of −1
means no matching assembly was available. Counts of −1 mean no consecutive
sample was available for comparison.

On Apple Silicon the high tiled scene ends at 1FCA7000, sharing a 16 KiB
page with another allocation. With `XE_METAL_DOA4_SCENE_TAIL=1` (default),
a CPU watch starting on the final page preserves the scaled color snapshots
and assembly while a pending GPU span covers the tail. After publication,
the watch at `1FCA4000+5C000` also preserves the completed 1280×720 scene
and full-size color snapshot until the next swap. The log counts these
as `MetalSceneTail published`. This assumes the CPU
wrote the neighboring allocation, since the watch reports whole pages.
Queued notifications drain before registering the next scene resolve.
If a watch expands to `1FC94000+6C000` while the right strip is being
registered, protection requires pending GPU coverage of the entire overlap.
GPU invalidations and RAM upload eviction remain active. Check
`MetalSceneTail drop` for current-frame assembly evictions and compare
the swap numbers with RAM fallbacks. Look for
`MetalSceneTail kept` and `MetalSceneTail RAM fallback` in the log.
Set the flag to 0 for comparison.

The launcher disables the experimental correction for flashes on alternating
2× and higher A0A frames at guest address `1F90F000`. It requires separate
conversion and two matching scene assemblies. A GPU reduction measures
lighting at 2048 positions. The additive detector handles broad increases.
If it does not trigger, a second detector counts brightening and dimming
before the additive filter excludes negative values. It requires at least
128 stable samples and a change in at least a quarter of those samples.
The local adjustment follows luminance differences, fading out at moving
edges and high contrast overlays. Legitimate lighting changes may still
be attenuated.

`MetalLightGuard ready for scaled scene (signed v4)` confirms pipeline
creation. A gain below 1 indicates additive correction. `local=true`
indicates a signed adjustment even when the gain is 1. Run
`python3 tests/macos/check_light_guard.py` for CPU checks. To compare
with the correction use `XE_METAL_DOA4_LIGHT_GUARD=1 ./tools/run_macos.sh`.

Metal uses the draw scale for all attachment sizes, so the macOS title
sets the native pitch threshold to zero. `XE_METAL_GUEST_REDUCTIONS=1`
uses canonical guest writebacks for eligible 320×720 and 320×184 maps
instead of creating extra scaled snapshots. The full scene, depth and
square reflection maps retain their separate paths. To compare with the
previous behavior, run
`XE_METAL_GUEST_REDUCTIONS=0 ./tools/run_macos.sh --gpu.xenos.draw_resolution_scale_threshold=320`.

## Diagnostics

`MetalPowerState` reports macOS system thermal pressure (nominal, fair,
serious or critical) and Low Power Mode alongside every 128-swap stats
window. It is read-only; it does not change frequencies, resolution,
MSAA, or frame scheduling. To correlate a sustained FPS drop with GPU
frequency and power, run the following in a separate Terminal during
a match, then stop it with Control-C:

```bash
sudo powermetrics --samplers gpu_power,cpu_power,thermal -i 1000 > ~/Desktop/doa4-gpu-power.txt
```

Compare timestamps with `MetalPowerState`, `MetalGpuBusy`, and
`MetalFrameStats`. A downclock without a thermal-state change still
requires investigation; do not assume it is a graphics regression or
override the system's protective power controls.

The launcher sets `XE_METAL_PRESENT_TIMING=1`. Compare `MetalCadence`
(display intervals over 25 ms and dropped drawables) with `MetalFrameStats`
(guest FPS). Intervals longer than a second reset the sample window.
Set the variable to 0 to disable the presentation callbacks.

Logs are in `out/build/mac-arm64-metal/logs`; build and launch probes
are in `out/macos-check`. Check for the loaded
`rexgpu-xenos-metal` module and a Metal provider/command processor
initialization line, then test an offline match. Do not infer 60 FPS
or visual correctness from a successful link alone.


### CPU/GPU overlap and deferred publication

The local macXenos 1.4 log reported on-demand RAM publication via read
watches. This SDK only supports physical write watches. Its memory manager
asserts that data providers are disabled. The Mac launcher instead enables
`XE_METAL_DOA4_OVERLAP_PUBLICATION=1` to copy completed results into guest
RAM while the GPU finishes later submissions. Publication still completes
before the guest signal or presentation.

Only a chronological prefix of completed GPU writes in unified memory can
move earlier. Every pending writer must be a tagged GPU-current resolve.
The first unfinished result or conflict with a later writer on a 64 KiB
tracking page stops the prefix. Mixed writes, ranged reads and detailed
seam timing retain the original path. The final GPU wait is preserved,
including on early copy failure. Run `bash tests/macos/run_overlap_publication.sh`
for boundary and randomized coverage.

`MetalOverlap` reports eligible boundaries, early copies and pre-wait
publication time per frame. That time is included in `MetalSync` publication
and does not directly measure savings. Compare the same matchup and stage
with `XE_METAL_DOA4_OVERLAP_PUBLICATION=0 ./tools/run_macos.sh` to measure
the effect. Zero early resolves means no overlap was possible.

During sustained 3× slowdowns, an optional test enables one intermediate
wakeup during eligible waits. The renderer can copy a completed batch of
at least 512 KiB while later GPU submissions finish. It checks for shared
64 KiB pages before choosing the split and rechecks completion before
copying. The final wait remains in place. Compare the same match with
`XE_METAL_DOA4_STAGED_PUBLICATION=1 ./tools/run_macos.sh`. Watch the
staged batch count in `MetalOverlap`, swap intervals and GPU gaps.
`MetalEmptySwaps` counts swaps with no rendered draws and reports the
time spent inside the swap handler for those swaps.

The macOS launcher now defaults to a 256 KiB resolve split and a 128-draw
split at existing resolve boundaries to start GPU work earlier. These are
the Metal renderer's existing asynchronous submission controls, not a
change to graphics quality or guest memory visibility. Override
`XE_METAL_RESOLVE_COMMIT_MIN_BYTES=16777216` and
`XE_METAL_RESOLVE_COMMIT_MIN_DRAWS=0` for the previous submission baseline.
Use `XE_METAL_SEAM_TIMING=1` only for attribution, not a normal gameplay
benchmark: it emits one detailed timing line per frame. True read-watch
driven publication remains a separate OS-memory integration task.

The launcher enables `XE_METAL_DOA4_BATCH_CONSTANTS=1` to reserve system,
vertex, optional pixel, bool/loop and fetch constants in one operation.
This preserves the individual 256-byte alignments. At a ring wrap or under
memory pressure the renderer uses the original allocation and reclaim path.
Run `python3 tests/macos/check_draw_constants.py` to compare layouts.
Use `XE_METAL_DOA4_BATCH_CONSTANTS=0 ./tools/run_macos.sh` for comparison.

### macOS frame pacing

The launcher enables `XE_METAL_DOA4_VBLANK_SLEEP=1`. With guest VSync on,
the Mac VSync worker divides waits of at least 1 ms into at most three sleeps
against one deadline. This limits timer coalescing without spinning, at the
cost of up to two extra wakeups per interval. The guest refresh rate and
GPU synchronization rules stay unchanged. For comparison run
`XE_METAL_DOA4_VBLANK_SLEEP=0 ./tools/run_macos.sh`. Compare displayed
intervals in `MetalCadence` separately from guest `MetalSwapIntervals`.
Run `python3 tests/macos/check_vblank_sleep.py` on macOS to measure timer
overshoot independently of the renderer.

The launcher enables `XE_METAL_DOA4_BATCH_MAPS=1`. In asynchronous scaled
rendering it defers optional size splits for full-pitch 256×256 RGBA8
maps with at most 64 draws accumulated. Outside the 4K boundary mode, if that submission reaches 192
draws, the next 640-wide draw outside a visibility query starts a fresh
submission. An intervening commit cancels this early split. The extra
scene pass may cost tile bandwidth. Compare `MetalSceneBatch`, commits,
GPU busy time and swap intervals with `XE_METAL_DOA4_BATCH_MAPS=0` on the
same stage. Run `python3 tests/macos/check_scene_batch.py` for CPU checks.

The launcher enables `XE_METAL_DOA4_BATCH_POST=1`. At 2× and higher,
full-pitch RGBA8 resolves of 320×720 or 1280×720 with at most 16 draws
in the open submission can stay in that submission. Draw limits, dependency
flushes, square maps, 640-wide scene columns and depth resolves keep their
existing rules. `MetalPostBatch` counts deferred size splits. A later hazard
can still force a submission. Compare `MetalFrameStats` at similar draw counts
against `XE_METAL_DOA4_BATCH_POST=0 ./tools/run_macos.sh`.

The launcher sets `XE_METAL_GPU_BUSY=1` to report GPU work every 128 frames.
`MetalSync` shows time waiting for GPU dependencies and time spent publishing
pending writes to guest memory. The wait overlaps GPU execution, so avoid
adding it to GPU busy time. Compare matching stages and draw counts.
For the previous DOA4 submission settings use `XE_METAL_RESOLVE_COMMIT_MIN_BYTES=1048576`
and `XE_METAL_RESOLVE_COMMIT_MIN_DRAWS=256`. Set `XE_METAL_BULK_PUBLISH=0`
to compare the original per-row writeback. Run `bash tests/macos/run_tiled_publish.sh`
to compare tile coverage with the SDK addressing function. Each aligned
32×8 RGBA8 region occupies 1024 consecutive bytes within its tile. The
copy loop combines whole rows of tiles when pitch equals width, and
handles tails in 8-row groups without touching the surrounding bytes. The diagnostic
luminance readback is now opt-in via `XE_METAL_FLICKER_LOG=1`.

During sustained 3× combat slowdowns, the launcher tests serial and
four-worker copies for each 640×720 half and the full 1280×720 guest
image. Each worker copies disjoint tile rows and finishes before the
renderer retires the write. No worker copies padding. After 32 samples
of each method, `MetalCopyTrial` selects workers only if the mean drops
by more than 8%, the median improves and the 95th percentile does not
increase. If four workers fail any check, two workers are tested against
a fresh serial baseline under the same rules. The final decision lasts for the renderer thread's lifetime.
Use `XE_METAL_DOA4_4K_TUNE_COPY=0 ./tools/run_macos.sh` to keep serial
bulk copies. The internal render target remains 3840×2160.

### Waterfall Valley

The Mac launcher enables an experimental projection correction for water
pixel shader `5D73D049C8A3DCAA`. It interpolates the vertex shader's
projected U linearly across the full frame. Each 640-pixel render strip
has its own horizontal pixel origin, so only V uses the pixel position
(1 − y / scaled height). Slot 10 decodes unsigned RG8 with byte 64 mapped to 0.5.
The workaround bypasses integer and exponent scaling for that fetch
and limits displacement to four texels per axis after the shader's
0.75 gain. This experimental limit may soften larger ripples.
Run `XE_METAL_WATER_PROJECTION=0 ./tools/run_macos.sh` to compare with
the unmodified shader. Each variant has a separate pipeline cache key.

The Mac launcher enables an experimental sampling override for pixel shader
`5D73D049C8A3DCAA` when slots 10 and 11 contain RG8 and RGBA8 respectively.
It uses the full fetch decoder, repeats the ripple map and clamps the
projected reflection to its edges. Both use linear filtering at the base
level. To compare, run `XE_METAL_WATER_SAMPLING=0 ./tools/run_macos.sh`.

Both map and water tracing default to off. `XE_METAL_WATER_TRACE=1` samples up to
four frames at 300-swap intervals when the shader is active. MetalWater lines
report constants and per-band color statistics for the resolved image.
The launcher writes the latest sampled reflection with red and blue
exchanged for the guest view to `out/build/mac-arm64-metal/water-reflection.ppm`.
This is a snapshot at swap time, before any water shader distortion
or blending. Set `XE_METAL_WATER_PREVIEW=` to skip writing the image.
Set `XE_METAL_WATER_TRACE=0` to disable these checks.

The Mac launcher keeps GPU snapshots for square RGBA8 maps from 128 to
1024 pixels at 1×. Normal writeback and fetch compatibility checks remain
active. Set `XE_METAL_KEEP_SQUARE_MAPS=0` for the previous behavior.
With `XE_METAL_MAP_TRACE=1` the launcher records fighter passes once per
fighter and pass in stage 0x1A, and samples GPU bindings every 300 swaps.
Compare `[doa4][Waterfall]` passes 2 and 3 with `MetalMap` input addresses
and the matching IssueCopy destinations. The path field is the SDK's
ResolvedFetchService classification, not confirmation of pixel contents.
Set `XE_METAL_MAP_TRACE=0` to turn tracing off.

The launcher tries packed guest depth through the regular texture decoder.
Set `XE_METAL_DEPTH_BRIDGE=1` to compare with the floating-point snapshot.
Check for `MetalDepthFetch` and compare the same camera angle in training mode.

### Presentation and audio

When the swap's fetch constant 0 is unrelated to the canonical frontbuffer,
the renderer now derives the red/blue decode from the matching snapshot
generation's recorded resolve layout. This avoids alternating RGB/BGR
presentation without forcing the slower CPU frontbuffer path.

The launcher defaults `DOA4_MAC_SPEAKERS` to `stereo` to request the SDK's
existing six-channel-to-stereo mix on macOS. SDL can report six built-in
output channels even when surround routing is unsuitable. Set
`DOA4_MAC_SPEAKERS=auto` or `DOA4_MAC_SPEAKERS=surround` for a suitable
external audio device. Confirm effects and voices in a match; this is an
audio-routing hypothesis rather than a verified sound fix.

### Offline native-4K regression tests

The optional local controller driver uses a temporary copy of the configured
offline save (Alpha-152 must already be unlocked). It does not change the
normal save, enter an online session, or persist test display settings. It
checks the actual selected stage, captures the starting and ending image,
and, for Kyoto, reads the two fighters' height and active-round state. Nassau also verifies
the active-round state. The strict Kyoto result excludes the first aggregate after entering combat
and aborts a lower-tier fall, a replay/KO, or a stage change. A short upper
run is not a sustained 60 FPS pass.

```sh
cmake --build --preset mac-arm64-metal
python3 tools/macos_offline_benchmark.py --stage kyoto-day --scale 3 \
  --fullscreen --exclusive-resolution 3840x2160 --seconds 75
```

Omit `--exclusive-resolution` to use the normal display mode. Add `--msaa`
to separately measure enabled MSAA, and `--pass-timing` for Metal pass-stage
timestamps. `--stage heliport` is the original Alpha mirror regression;
`--stage nassau` selects Nassau Station. Ordinary CPU combat is the default;
add `--teleports` explicitly for the original teleport stress fixture, and
`--long-match` for the disposable save's maximum life/no-limit settings.
The test prints the isolated
output directory. Repeat runs may use `--warm-cache-from <completed-test>/user/cache`
to reuse only generated shader caches.

The following exact optimizations are enabled in the Mac launcher, with
environment overrides for regressions:

- `XE_METAL_CACHED_TILED_PUBLISH`: cache and coalesce byte-exact tiled
  GPU-current guest publication spans; keep the existing mirror-backed
  memory and all padding.
- `XE_METAL_DOA4_CPU_INDEX`: use the existing CPU-normalized index
  upload where it avoids repeating the GPU byte swap.
- `XE_METAL_DOA4_VERTEX_RANGE`: specialize only the index range
  operations proven to be no-ops in the current draw.
- `XE_METAL_DOA4_POT_FETCH_OFFSETS`: specialize exact power-of-two
  texture-coordinate offsets.
- `XE_METAL_DOA4_565_DIRECT_LOAD`: direct native single-level B5G6R5
  loads (all 65,536 packed values verified on the GPU).
- `XE_METAL_DOA4_NATIVE_DEPTH_MATERIALIZE`: exact hardware materialization
  of proven uniform native-depth prefixes.
- `XE_METAL_DOA4_1X_SAVE_PADDING`: preserve independent padding in
  native RGBA8 saves.

On the tested Mac, a 75-second native 4K, no-MSAA Tritower Heliport
Alpha-152 mirror run with those three optimizations and
`XE_METAL_ENCODER_STATUS=0` measured 55.8 FPS median, 54.0 FPS minimum
across heavy combat windows, and no windows below 30 FPS. This is a
verified improvement against the previous persistent collapse, **not**
a claim that native 4K is locked to 60 FPS. The strict Kyoto upper-area
target remains unfinished. The dual-controller fixture verified 60.1 seconds
on the upper bridge (both Alpha-152, no time limit, predominantly guarding):
48.8 FPS median, 46.7 FPS minimum, 22 complete windows and none below 30.
The later structured-control-flow/direct-565 build completed 58.9 seconds
of active upper combat with 56.3 FPS median and 54.0 minimum, followed by a
KO. The revised fixture completed 75.3 seconds of active upper combat
with 56.0 FPS median, 53.0 minimum, and no windows below 30 FPS. The
60-FPS target remains pending. An ordinary 6.4-second stage-selection
dwell naturally produced an upper-area end spawn in one run: 30.1 seconds
of valid active combat, 56.9 FPS median, 53.7 minimum (heavier view around
1,950 draws/frame). Spawn varies, so repeat and inspect the initial XYZ
and screenshot rather than assuming a dwell guarantees one location.
Use `--dual-pad --dual-motion endpoint --endpoint-radius 3.0` to measure
only an upper bridge end, excluding the walking setup, or
`--spawn-wait` to vary ordinary stage-confirm timing. Location summaries
report each swap window's observed fighter coordinates and displacement.

Nassau Station (the Halo stage) was tested against the CPU at the same
native 3840x2160, MSAA-off, MetalFX-off settings. The regular-attack
test with the established 4K profile verified 23.9 seconds of active
combat before the KO, nine complete windows, 57.8 FPS median and 56.6
FPS minimum, with no windows below 30 FPS. The optional half-snapshot
comparison reached 56.8 FPS median, 54.9 minimum over 19.4 seconds;
it is not enabled in the established profile. Neither result is a
strict 60 FPS pass. MSAA-on remains a separate unverified stress case.

For local performance development, prefix the normal launcher or the
benchmark with `DOA4_MAC_4K_PERF=1` to enable the exact, proof-gated
experimental renderer profile evaluated in these runs. The profile does
not set a resolution or alter MSAA or visual settings. Leave it unset for
the existing default renderer while the remaining regression tests run.

#### Crash Club CPU Tag Battle (native 4K, real 2x MSAA)

Use the dedicated Tag fixture to confirm the four character/costume
commitments, human/CPU ownership, stage 0x24 (The Crash Club), and the
initial Alpha-152 mirror. The test accepts legitimate tag-ins only from
the verified two-character rosters, stops on KO/replay/menu, and never
counts menu frames as combat. It does not edit the normal save.

```sh
DOA4_MAC_4K_PERF=1 DOA4_MAC_TAG_PERF=1 XE_METAL_ENCODER_STATUS=0 \
  python3 tools/macos_tag_benchmark.py --msaa --scale 3 --fullscreen \
  --exclusive-resolution 3840x2160 --seconds 60 --long-match
```

The additional Tag profile is opt-in and does not change the selected
render scale, anti-aliasing, or display settings. It adds proven full-key
RGBA8 superset forwards, format-specific exact 565 address coverage,
uniform 2x depth materialization and deferred depth clear, guarded
fixed alpha/no-mask specialization, ordered vector dot products, and
the descriptor-route predicate short circuit, and static unscaled texture
coordinates. Keep unproven scheduling
and classification memo experiments disabled by default. Each option
can be overridden separately. Real gameplay is still a necessary
visual regression check.

With the existing 4K profile the initial instrumented active run
measured 56.4 FPS median and 50.9 minimum (24 measured windows).
With the new optimizations, a 34-second initial Alpha mirror run
measured 57.3 FPS median and 51.8 minimum. A later CPU Tag run with
the shorter 96-draw early submission and threaded-encoder pacing
experiment measured 57.5 FPS median and 55.1 minimum over 13 complete
active windows, with legitimate tag-ins during the run. The tests
did not reproduce the earlier severe sustained collapse, but do not
establish a locked 60 FPS result. The 565 correction eliminated
10 redundant 565 loads per heavy combat frame. The 2x depth test
compared every sample in its cleared and untouched rows for six
depth/stencil cases with zero mismatches. The complete focused CPU
suite passed all 39 checks. The optional descriptor-table memo had
zero lease hits in live combat and was removed. A bounded native
MSAA load clear was rejected because it changed padding samples.

The additional guarded lazy right-column color clear and static-unscaled
normalized 2D fetch specialization were tested together with the 96-draw
lead and threaded-encoder pacing experiment (set
`XE_METAL_DOA4_DEFER_SCENE_COLOR_CLEAR=1`,
`XE_METAL_DOA4_4K_UNMAPPED_LEAD_DRAWS=96`,
`XE_METAL_ENCODE_SPINS=16384` and `XE_METAL_ENCODE_PUBLISH_BYTES=1024`
in addition to the Tag profile). The best 44.7-second active
Tag run measured 59.7 FPS median and 55.0 minimum, and sustained about
60 FPS after the first legitimate tag. A repeat with both Alphas active
throughout measured 57.4 FPS median, 54.1 minimum over 26.8 seconds.
These are not strict 60-FPS passes. The isolated GPU depth alias and
lazy-color sample/padding parity checks and source-derived CPU tests
passed; the new paths remain separately opt-in pending wider validation.

To measure the four-character costume selection screen before the last
confirmation, use the same Tag benchmark with `--tag-select-seconds 25`.
It verifies the fourth costume cursor, captures screenshots and reports
only complete windows after all four characters are rendered. The
instrumented baseline was 53.0 FPS median, 51.7 minimum, 1,494 draws/frame
and 31 command-buffer submissions/frame. Bounded RGB565 submission
batching reduced those submissions to about 20 but measured 51.6 FPS
median and 50.9 minimum, so it remains disabled.
The exact mixed uniform-prefix/depth-stencil suffix fusion passed six
GPU parity cases including the actual two observed address intervals.
It engaged once per menu frame, but a combined test with static boolean
shader specialization measured 52.5 FPS median, 51.5 minimum. The
dimension-independent two-variant boolean specialization increased
admission of the current uniform values but produced 51.7 median
and 50.9 minimum in isolation. Neither is promoted to the Tag
profile. The menu remains GPU-bound; the four-character scene's
instrumented heavy frame had about 16–18 ms of actual GPU work plus
additional command/presentation gaps. A more substantial pass/attachment
architecture change would be required to make further progress without
lowering the actual render scale or disabling MSAA.

The additional fused color/depth aliases, specialized tile packing, and
dead-load and neutral-output experiments are opt-in until both timing and
rendering correctness are established. The alias and tile pack GPU conformance
tests check bit-exact outputs and unchanged padding; they do not prove
a frame-rate win. In particular, the standalone tile pack and fused
aliases did not materially improve Kyoto in the first comparisons.
The optional `XE_METAL_DOA4_HALF_RGBA8_SNAPSHOT=1` path passed a
76,228,480-byte GPU comparison (no mismatches), but did not improve
Nassau in its first run and remains disabled by default.
Do not enable zero-copy shared memory as a performance workaround:
the in-flight CPU write observer detected real write hazards.

CPU-only focused tests include `tests/macos/check_strip_load.py`,
`check_uniform_depth_prefix.py`, `check_vertex_index_range.py`, and
`check_deferred_depth_clear.py`. Metal hardware conformance sources
`tests/macos/uniform_depth_gpu.mm` and
`tests/macos/fast_tile_pack_gpu.mm` can be compiled with Clang,
Foundation and Metal; the latter also needs the SDK include directory.
