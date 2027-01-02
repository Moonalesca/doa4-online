# Native 4K Metal renderer redesign experiments

**Merge note:** The tested combined redesign profile is now the default on the Mac launcher, with `DOA4_MAC_REDESIGN_PERF=0` retaining the previous profile for comparison. The records below describe the original opt-in experiments and their historical baseline; rejected routes remain disabled. No resolution or MSAA settings are changed.

Experimental branch only; pushed baseline `830c7263` remains unchanged. All measurements use the actual native 3840×2160 renderer (scale 3), 2× guest MSAA, no MetalFX, offline CPU Tag on The Crash Club, Alpha-152 on both teams and Christie as partners. The benchmark isolates save/cache files, verifies character roster and stage, and reports windows from active combat only. Live fights are not deterministic and legitimate CPU tag transitions reduce load; comparisons of different fights are not exact A/B proof.

## Verified and rejected candidates

| Candidate | Correctness evidence | Performance decision |
| --- | --- | --- |
| Direct color attachment authority transfer | Nine GPU cases, zero byte mismatches; CPU authority model | Zero actual accepted transfers with lazy color enabled; leave off |
| Direct depth/stencil attachment authority transfer | Five actual layout GPU cases, ~33M direct words, no raw/native/guard mismatches | Engaged repeatedly during four-character select but no sustained combat improvement; existing lazy depth path already handles combat; leave off |
| In-pass RGB565 fragment resolve | C0/DC0/DSC0, blended draws, all endian variants, exact output + WAR guard | Accepted ~1/6 candidates; compute ~0.206ms vs fragment ~0.344ms and color-mask-none ~0.343ms. Reject |
| Apple imageblock tile resolve | Same exact GPU parity | Compute ~0.20ms vs tile ~0.35ms. Reject |
| Immutable 512² texture lease | Wide/cropped buffer alias parity passes, explicit swizzle composition required; padding preserved | Census: every resolve followed by Load, no clear. Only ~4/24 heavy-menu first draws are strict replacement, full COW/lease complexity unjustified. Reject |
| Bounded 1× map pass | Exact all samples/padding/reopen | ~0.002ms/pass or less. Reject |
| Bounded 2× scene Load | Actual 1920×2208 backing, 1920×2160 render area, exact parity/reopen | Full overwrite microtest ~0.14ms faster. **Discard or Clear is invalid**: Metal touches rows through 2176, corrupting 61,440 padding samples. Load only may be viable |
| Early gamma queue-before-publication | CPU admission model, preserves same queue and mailbox visibility, current snapshot identity revalidated | Actual route active; gamma-on 58.9 median /55.0 min with tags, gamma-off 58.9/50.4 with both Alphas, different fights. No conclusive improvement |
| Independent guest publication components | CPU exact chronological partition, 1024 randomized layouts | In heavy combat 14,400 KiB of independent resolve records completed ~6.2–6.5ms before final tag; worth testing staged publication without changing visibility |

The old executable recorded 52.5 median FPS for a held four-character menu earlier, but subsequent matched old-executable run measured 47.2 median /47.1 min (1494 draws/frame); machine/run variance is substantial despite reported nominal thermal state. The latest unchanged-route combat control had 58.9 median /50.4 min (17/17 active checkpoints both Alphas); heavy windows 58.3 median. No claim of locked 60 FPS until repeated heavy windows pass. Previous baseline was preserved byte-for-byte.

## Reproduction

`DOA4_MAC_4K_PERF=1 DOA4_MAC_TAG_PERF=1 XE_METAL_ENCODER_STATUS=0 XE_METAL_DOA4_DEFER_SCENE_COLOR_CLEAR=1 XE_METAL_DOA4_4K_UNMAPPED_LEAD_DRAWS=96 XE_METAL_ENCODE_SPINS=16384 XE_METAL_ENCODE_PUBLISH_BYTES=1024 python3 -B tools/macos_tag_benchmark.py --msaa --scale 3 --fullscreen --exclusive-resolution 3840x2160 --seconds 60 --long-match`

Use `--tag-select-seconds 25` for the fixed four-model selection screen and `--warm-cache-from` with the cache directory from a prior benchmark. Use `DOA4_MAC_BUILD_DIR` for the preserved runtime; verify its loaded SDK module path. All redesign flags default off. See `tools/macos_render_parity.md` for strict A/A and A/B exact output gate; standalone GPU parity is not a substitute for deterministic end-to-end replay.

## Follow-up results

- Safe component publication: the production route staged four 14,400 KiB records roughly six milliseconds before final acquisition in heavy combat, completing 128/128 batches per window and moving ~0.22–0.25 ms/frame of CPU publication off the final wait. Physical shared-buffer writes are deferred until all previously committed GPU submissions have completed. CPU ordering/partial-page/timeout tests pass; integrated game had zero GPU faults. No conclusive isolated FPS improvement.
- Bounded 2× **Load** route engaged in menus but was not seen in heavy combat with the current clear paths. No conclusive combat benefit.
- Exact 565 census: at heavy selection 24 candidate 512² resolves/frame, 20 forwarded and unused; in heavy Alpha combat 12/frame, 10 forwarded and unused. In the full original census, 38,346 native GPU writes and 31,952 forwarded-unused retired generations. No actual texture service, fit, assembly, presentation or host readback observed. Refined accepted-parent census: 7,652 retired native generations, all unused, no accepted parent (1,512 conservative candidate queries). The standalone exact GPU pack+forward comparison passes all four endian combinations and saves ~0.077–0.081 ms per removed snapshot. Narrow integrated omission eliminates five out of six, wider opt-in also eliminates genuine forward misses after exact packed scatter; neither has been promoted as a default. Tests: `tests/macos/check_native565_snapshot_omit.py`, `tests/macos/skip_565_snapshot_gpu.mm`.
- Automated Watch Tag (Title → Start → Left×7 → A → Right → A) is verified with menu/active guest mode `(12,12)`, timer 255, stage ID 0x24, both Alpha/Christie rosters. It sends no gameplay inputs after setup. `python3 -B tools/macos_offline_benchmark.py --watch-tag --stage crash-club --msaa --scale 3 --fullscreen --exclusive-resolution 3840x2160 --seconds 90` is the sustained CPU-vs-CPU fixture. A 25-second verified Watch Tag run combining narrow omission and safe component publication had both Alphas in all 16 checks, 58.8 median /56.5 min, no faults. It did not pass strict 60.

## Combined renderer tests and multi-stage validation

The later exact shader route specializes only guarded single-level native 565
map sampling and the guarded post-process sampling cases. GPU tests compared
hundreds of millions of output pixels with no differences. The exact RGBA8
256x256 forwarding gate additionally admits a complete native resolve only
when the address, format, coverage and write-watch proof all match. It reduced
four remaining texture loads per heavy Heliport frame in the recorded run.
The wider 565 omission still executes the original guest packed scatter and
only suppresses redundant unreachable native snapshots after the retirement
proof. Batch cap four, staged publication, and the post-left pair experiment
are optional; all retain the original fallback.

These are complete active fight benchmark windows, each approximately 128
frames, not instantaneous frame rates. Each test used native 3840x2160, true
2x MSAA, MetalFX disabled, offline Watch mode with both Alpha-152 fighters.

| Stage / mode | Active duration | Median FPS | Minimum window FPS | Strict pass (all windows >=59 FPS) |
| --- | ---: | ---: | ---: | --- |
| Crash Club Watch Tag, combined route | 60 s | 60.0 | 58.5 | No |
| Tritower Heliport Watch Single | 40.5 s | 59.0 | 56.9 | No |
| Nassau Station (Halo) Watch Single, early gamma | 40.5 s | 60.0 | 59.1 | Yes |
| Kyoto in Bloom upper area Watch Single, early gamma | 35.2 s | 58.8 | 57.1 | No |

Kyoto began near one bridge end (midpoint x,z roughly 0,20), stayed on the
upper area, and traversed ~15 guest units. Heliport's slowest window had
14.0ms GPU busy, 1.20ms inter-frame idle and 2.36ms scene/post idle; this
points to lost submission overlap rather than GPU saturation alone. Zero
GPU faults in these runs. Native scene, anti-aliasing, camera, and texture
quality were not deliberately reduced. Stage-local shader load times and
different fight paths can affect comparisons; the strict pass for Nassau
does not establish every-stage or instantaneous frame-time stability.

Use the opt-in combined experimental profile `DOA4_MAC_REDESIGN_PERF=1`
with the existing launcher or benchmark. It does not change graphics
settings. `XE_METAL_DOA4_EARLY_GAMMA=1` and
`XE_METAL_DOA4_DIRECT_COLOR_AUTHORITY_HANDOFF=1` are separately selectable
experimental options used in the indicated stage checks. The ordinary
launcher defaults and pushed baseline are unchanged.

A repeat of Watch Tag using the combined launcher plus early gamma and
direct color completed 60.3 seconds; 59.9 median /58.9 minimum with 33/40
both-Alpha checkpoints (one CPU tag transition). The strict threshold was
missed by 0.1 FPS; no severe windows. This is not evidence of a speedup in
all-Alphas combat because the final tag transition changed workload.

Mapped scene post-left replacement is tested but **rejected**:
`XE_METAL_DOA4_POST_LEFT_PAIR_MAPPED=1` armed the exact left-chain gate
and retired the older optional right-intent flag. The old intent was not
necessarily going to produce a real commit, however. Heliport fell to
57.3 median /52.3 minimum over 40.1 seconds. In similarly heavy windows
(2210 vs 2226 draws) commits rose 10.22 to 11.23 per frame, including
31 hazard flushes in the new window, and GPU busy rose 14.00 to 15.37ms.
Leave the mapped switch off. The original unmapped experiment and all
normal launcher paths remain unchanged.

Final Heliport repeat with mapped switch off and early gamma on:
40.5 seconds active, 58.7 median /56.4 minimum, no cliff or GPU faults.
The earlier gamma-off Heliport result (59.0/56.9) remains the better run.
These tests do not demonstrate a globally locked 60 FPS, so keep early
gamma, direct color, and mapped scheduling as separate experiments rather
than promote them into the combined profile. Screenshot spot checks for
Nassau and Kyoto showed the expected stage and both translucent Alpha
models, but this is not a deterministic full-game visual comparison.

## Follow-up: Kyoto in Bloom night and Seaside Market Beach

The night variant (stage 0x1F) is materially heavier at the far bridge end
than the earlier day-stage CPU Watch sweep. The new fixture verifies both
fighters are continuously on the same longitudinal side and on the upper
area. A CPU-controlled fight wandering through the middle is not a valid
end test. Native stage spawn at the far end, normal pads, no guest position
writes. The measured coordinates below are midpoint radii, not merely
distance traveled from initial spawn.

| Native 4K, 2x MSAA, Kyoto Night | Active | Median / minimum window FPS | Actual midpoint radius |
| --- | ---: | --- | --- |
| Combined redesign plus depth census, no dedup | 30.0s | 52.6 / 50.7 | 17.67–18.05 |
| Exact direct-depth duplicate dispatch elision | 30.0s | 54.5 / 52.1 | 17.60–18.00 |

Both natural end-spawn Alpha mirror runs used the verified two-pad drill and
had 56 continuous position checkpoints. All measured windows had observed
coordinates; no GPU faults. This is a matched-location benchmark, not
deterministic frame-identical input or a strict 60 FPS pass. The depth
repeat census found four redundant packed D24S8 scatter dispatches per
frame (eight sampled frames: 32 strict candidates of 48 direct resolves).
The opt-in `XE_METAL_DOA4_DEPTH_REPEAT_DEDUP=1` suppresses only redundant
GPU dispatches under exact consecutive geometry/shape/source/command-buffer/
pending-record/upload/clear/forward guards, preserving every logical
writeback, ownership registration and clear. CPU guard and real-kernel anchor
chain tests pass. The feature is not enabled by default.

The lower Seaside Market Beach (stage 0x16, select parent stage 0x0E and
press UP) was reproduced in Sparring with the isolated Alpha mirror fixture
`tools/macos_beach_sparring.py`. Black horizontal ocean bands are present
both on the preserved 830c7263 executable and the redesign, so they are not
a regression from the redesign. Exact Beach material PS D4DE015921A6DBA5 /
VS D966FD4407D6E14B samples animated signed RG8 at slot10 and a scaled
256x256 guest reflection at slot11. The already-projected varying
non-perspective correction was admitted but did not cure the bands.
The diagnostic map showed the 768x768 actual reflected sky has a transparent
black bottom region. The signed ripple RAM samples had X=64 and Y about
37–89, centered around 63.5. Disabling just the UV displacement gains in a
narrow exact-pair diagnostic eliminated the dark bands; specular and normal
wave calculations remain active, but UV ripple displacement is lost. This
is evidence, not a final visual fix.

### Beach root cause and verified correction

The producer used six-bit texture-scale lane metadata plus the normalized
flag, whereas the active DXBC translator still interpreted five-bit lane
fields. For the exact Beach normalized signed RG8 fetch, the published
0x010005D7 was interpreted as multipliers 127 and 32767 even though the
texture was already SNORM. The exact-pair UV probe before correction had
red and blue channels saturated to 254; raw ripple bytes were sensible.
The targeted dynamic-uniform fix clears the erroneous scale for that
one proven normalized fetch only. The corrected probe has varying red
92–147 and blue 69–132 at the same sample positions. No change to
guest ripple gains, normal calculation, texture sampling, lighting,
or general translator ABI. This exact Beach fix is enabled by default
and can be disabled for comparison with
`XE_METAL_DOA4_BEACH_SNORM=0`. All diagnostic/coverage/projection variants
remain off by default.

A 30-second SNORM-only Beach run at native 4K, 2x MSAA measured 60.0 FPS
median and 59.1 minimum; screenshots at the start and end show clean blue
water with sparkling ripple detail. 4097/4097 logged attempts were
corrected, no fault. This resolves the reported black bands without
disabling ripple distortion. The broader Metal-specific six-bit vs
legacy five-bit publication mismatch deserves a separate audited change;
the Vulkan/D3D12 shared publisher still uses the legacy ABI. Do not
globally alter the shared DXBC consumer based on this stage test alone.

### Rejected depth loader and color elimination candidates

The opt-in `XE_METAL_DOA4_DEPTH22_DIRECT_LOAD=1` implements an exact 1280x720
tiled depth texture load. Actual embedded family-loader versus direct MSL
and independent CPU oracle had zero mismatches across all four DWORD
endians and exhaustive 2^24 values. However, a natural far-night spawn
at radius 20.03–21.00 (30s) measured 53.2 median /52.0 minimum vs a prior
depth-dedup-only natural radius20.03–20.62 run (15.5s) at 54.8 /53.8.
Leave direct loader disabled pending a better reproducible speedup.

The read-only color census at the actual far night end showed 8/8 sampled
full scene pairs have intervening real draws, despite identical address and
memoized authority; strict repeat count 0. The 256x256 maps also had no
strict duplicates. Never eliminate those transfers based only on address
equality. Keep only the proven depth-repeat optimization in the combined
opt-in redesign profile (`XE_METAL_DOA4_DEPTH_REPEAT_DEDUP=0` overrides it).

## Second redesign: tile authority experimental checkpoint (December 27)

All new routes remain individually opt-in, with the prior merged Mac branch
and runtime preserved. Native 3840x2160, actual 2x MSAA, no MetalFX. Two
Alpha-152 fighters, continuous real Kyoto Night upper-area endpoint checks.

| Route | Real location | Active duration | Median/minimum FPS |
| --- | --- | --- | --- |
| Unmodified control, pass/PS census | +20.03–20.96 | 30.4s | 53.2/52.3 |
| 1x RGB8 resolve fusion, native clear, post LOD and multi-wave publication | +20.02–20.94 | 30.5s | 55.8/54.7 |
| Above plus 565 pair packing and native depth-prefix fusion | +17.64–18.01 | 30.3s | 57.5/56.7 |
| Above plus true 2x scene fusion and bounded proven second-strip lock | Opposite end 19.92–21.30 | 45.4s | 58.0/55.9 |

The earlier strict +18 endpoint checkpoint was 54.5/52.1 FPS. Different
instrumentation and fighter motion mean these are location-matched, not
frame-identical comparisons. The +20 diagnostic control includes expensive
pass and shader census instrumentation; do not attribute the entire 2.6 FPS
difference to code. The second-strip lock was admitted only following a
strong paired trial, sustained 59.3–60.0 FPS windows, then released upon
leaving its initial +/-192 draw band. Full run is not a strict 60 FPS pass.
Zero GPU faults during measured gameplay; the last run completed the match
measurement but recorded a nonstandard guest-thread exception after the
shutdown watchdog and the 2s thread-stop timeout. This teardown is not yet
verified regression-free. Screenshots retained original stage and fighters.

Experimental flags: `XE_METAL_DOA4_FUSED_RGBA8_FORWARD=1`,
`XE_METAL_DOA4_FUSE_NATIVE_SCENE_CLEAR_LOAD=1`,
`XE_METAL_DOA4_POST_LOD0_MIX_BIAS48=1`,
`XE_METAL_DOA4_MULTI_WAVE_PUBLICATION=1`,
`XE_METAL_DOA4_FAST_PACKED_565=1`,
`XE_METAL_DOA4_FUSE_NATIVE_SCENE_DEPTH_PREFIX=1`,
`XE_METAL_DOA4_FUSED_MSAA_SCENE=1`,
`XE_METAL_DOA4_4K_LOCK_PROVEN_SECOND=1`. Depth-prefix fusion activated in
menus but not in the recorded heavy fight, so no combat gain attributed.
The GPU parity tests check the actual fused forward, packed 565 and true
MSAA kernels, with all producer outputs, guest padding, and endian variants.
The color clear test compares 99.5M packed pixels; depth prefix compares
50.9M exact samples including padded rows. Multi-wave publication and
scheduling lock have independent CPU tests. The rejected static-gradient
optimization is not present. A read-only full-scene dirty-region census
showed full scissor and viewport; no unsafe partial updates are made.

### Further exact candidates and latest endpoint checks

Added small-map EDRAM cross-layout transfer (direct authority or fused canonical
fallback), exact 8-bit gamma LUT, and guarded cached vertex shader boolean
specialization. The latter was compiled against 32 real cached VS/mod/value
pairs: 440 exact literal branch substitutions, identical other DXBC instruction
tokens and signatures. It remains opt-in pending broader visual and timing
validation. The actual GPU LUT test checked 262144 pixels with no differences;
small-map transfer tested both routes, directions, and padded guard words. The
previous 2x scene fusion parity test is against the actual production kernel.

| Fully integrated opt-in route | Location | Active duration | Median/minimum FPS | Shutdown |
| --- | --- | --- | --- | --- |
| Additional map/gamma/vertex candidates, widened proof lock | +20.04–21.32 | 45.3s | 57.9/55.8 | Clean |
| Above, corrected seed gate (previous full 11 maps, current pre-right prefix 0) | +17.64–18.30 | 45.1s | 60.0/58.3 | Clean |

Latest z18 run measured 19/20 windows at exactly 60 FPS, with one 58.3 window
around a proof-release/retraining transition. Still fails the pre-existing
strict threshold (all windows >=59). No quality settings changed; zero GPU
faults. The harder +20 side remains below target early in the fight.

Additional flags: `XE_METAL_DOA4_SMALL_MAP_HANDOFF=1`,
`XE_METAL_DOA4_SMALL_MAP_FUSED=1`, `XE_METAL_DOA4_GAMMA_LUT8=1`,
`XE_METAL_DOA4_VERTEX_BOOL=1`, `XE_METAL_DOA4_4K_SEED_HEAVY_SECOND=1`.
All remain off unless explicitly enabled. Production shader test
`tests/macos/check_vertex_bool_actual.py` takes a local completed benchmark's
shader and pipeline cache paths; do not distribute those caches.

The next lock version uses bounded 32-frame regression windows to avoid
false release on momentary pacing, permits the 11-map seed to learn across
a bounded heavy-scene entry ramp, and retains all hard correctness guards.
A separate ready-translation fast path avoids disturbing the ordinary vertex
shader MRU or locking a shader already published translated. Early gamma is
also included in the current experiment. `DOA4_MAC_TILE_AUTHORITY_PERF=1`
enables the tested group with individual overrides, but does not change the
normal launcher defaults, resolution or MSAA.

At the opposite Kyoto night end, radius 19.91–21.23, 45.4s with 83 continuous
checkpoints and a clean shutdown, median 60.0 FPS, minimum 58.6 FPS. 20/21
windows reached 60. The sole dip occurred when the existing game low-latency
sync blindly retried its 1-slot mode after 3600 swaps, then stood down again
within 270ms. Seed stayed engaged with 11.00 commits/frame. Still not a strict
60 pass. GPU busy ~14.9ms in the dip, no GPU faults. The 25-second lower Beach
Sparring visual regression test held median 60.0 / minimum 59.4 FPS; ocean
animation and sparkling ripples appear correct, no black bands or faults.

### Strict far-end 60 FPS pass, final timing fix

Metal now publishes coherent, measured GPU command-buffer busy intervals
through the existing GPU timing stats interface. The pre-existing game's
adaptive one-slot low-latency sync can then promote a fallback frame-overrun
standdown to measured GPU load; only two valid cool windows re-arm. Missing,
misordered, faulted, or implausible GPU intervals cannot be treated as cool;
no-timing fallback remains intact. No global forced low-latency disable, no
quality or resolution change. The live menu log verified a 13.53ms GPU-driven
standdown, a 6.72ms cool rearm, and another hot standdown before the fight.
No blind 60s cooldown retry occurred during the fight.

Final profile `DOA4_MAC_TILE_AUTHORITY_PERF=1` with usual Mac renderer
default, native 3840x2160 and actual 2x MSAA: **Kyoto in Bloom Night positive
far end, 45.5 seconds active, 84 continuous location checkpoints, radius
20.02–21.35, 21 complete windows, median 60.0 FPS, minimum 59.9 FPS, strict
pass true.** Both Alpha-152s verified, zero GPU faults, clean shutdown.
Native GPU busy was about 14.6–14.9ms through the heaviest combat; no skipped
or middle-bridge or lower-tier windows counted. This is a strict measured
window pass, not a proof that every individual frame in every mode is 60.

Same final executable/profile, offline Watch mode CPU vs CPU regression:

| Stage / roster | Active duration | Median/minimum FPS | Strict pass |
| --- | --- | --- | --- |
| Nassau Station (Halo), Alpha mirror | 30.1s | 60.0/59.9 | Yes |
| The Crash Club Watch Tag, Alpha/Christie mirror | 30.1s | 60.0/59.9 | Yes |

Crash Club had both Alphas active at all 20 checked points. Both runs shut
down cleanly, no GPU faults. This samples multiple high-load stages, not
exhaustive game/mode validation. The production patch is still on
`experimental/metal-tile-authority`, with the original Mac branch unchanged.
To reproduce the combined profile after rebuilding on this branch:

```sh
cmake --build --preset mac-arm64-metal
DOA4_MAC_TILE_AUTHORITY_PERF=1 ./tools/run_macos.sh --offline
```

Keep the existing game settings at scale 3 and MSAA enabled to match the
benchmark. Normal launch still uses the previously merged renderer defaults.

### Merge note: default Mac profile

The tested tile-authority profile is enabled by default on `macos-arm64-metal`
with the ordinary launcher. `DOA4_MAC_TILE_AUTHORITY_PERF=0` disables the new
profile for comparison with the previous redesign; `DOA4_MAC_REDESIGN_PERF=0`
also suppresses the new profile unless it is explicitly enabled. Individual
flags remain overridable. The measured native timing and low-latency guard
fixes remain active independently; the prior branch/commit is available
for exact pre-redesign comparisons. No resolution or MSAA settings changed.

After fast-forwarding to the Mac branch and rebuilding, the normal launcher
(no profile environment variables) activated fused RGB8/MSAA/RGB565 and gamma
routes automatically during a 30.1s Tritower Heliport Watch Single Alpha
mirror. Median 59.6 FPS, minimum 57.9 FPS, no severe collapse, no GPU faults,
clean shutdown. This is an improvement over the earlier 59.0/56.9 Heliport
checkpoint but not a strict locked-60 result. The strict Kyoto night, Nassau
and Crash Club results above are not claims for all stages.

### Heavy tag stability (third iteration)

With native 3840×2160 internal rendering, 2× MSAA, and full 5120×2880
display presentation (no MetalFX), the original tile-authority profile
measured 54.2 FPS median / 50.4 minimum over a 75-second Tritower Heliport
Watch Tag Alpha mirror. Timing traced the slowdown primarily to late GPU
submissions rather than shader compilation or thermal throttling.

The new profile admits a first-map lead only after measured blocked
heavy frames and proven safe pass/query/queue state. A companion continuous
right-strip split preserves the existing resolve order. It reserves bounded
exact late vertex boolean variants, memoizes only proven no-op GPU-ordered
texture dependencies (periodically recomputing and disabling on mismatch),
and keeps an already-proven regular 11-map second-strip schedule across
modest draw-count changes. All quality and resource authority checks remain
intact.

| Stage (CPU Watch Tag, Alpha/Christie mirror) | Active duration | Median/minimum FPS | Both Alpha active checkpoints | Strict pass |
| --- | ---: | ---: | ---: | --- |
| Tritower Heliport (measurement instrumentation on) | 75.1s | 60.0/57.0 | 23/50 | No |
| Tritower Heliport (default launcher) | 75.1s | 60.0/59.9 | 50/50 | Yes |
| D.W.A. Coliseum | 60.3s | 60.0/59.6 | 39/40 | Yes |
| The Crash Club (default launcher) | 60.0s | 60.0/59.6 | 40/40 | Yes |

All four runs used full display output and completed cleanly, with no GPU
faults. The final ordinary-launcher Heliport run passed all 34 complete
windows. The instrumented Heliport run had one window below 59 FPS, so
this is not an unconditional locked-60 claim for any scene or every frame. The ordered memo's live checks found
zero mismatches (mode 2 additionally recomputed over 1.22 million candidate
hits). The gate, scheduling and memo have portable CPU regression tests
in `tests/macos/check_tag_stability.py`; the late-variant translation has
an actual-shader verification test.

The launcher enables the profile automatically when the tile-authority
profile is enabled. Set `DOA4_MAC_TAG_STABILITY_PERF=0` to compare the
previous behavior, or override the individual `XE_METAL_DOA4_*` flags.
No game graphics settings are changed.
