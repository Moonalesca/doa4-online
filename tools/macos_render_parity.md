# Local Metal renderer exact-output gate (not a performance benchmark)

This gate compares **one NP recording, its baseline replay, and its candidate
replay**, at the *same zero-based Metal swap IDs*. It never treats a wall-clock
screenshot or a nearest-looking screenshot as the same frame.

Requirements: a diagnostic-enabled Mac build that implements both
`XE_METAL_GUEST_HASH_SWAPS` and `XE_METAL_GUEST_DUMP_DIR`, the local game's
already-extracted assets, and a local save with Alpha-152 unlocked. Nothing
needs to be uploaded; the capture outputs remain local. No real save,
configuration, online identity, credentials, backup or game binaries are edited.
The capture tool clones the chosen runtime/config, uses the existing launcher
with an isolated build directory and offline retail mode (`DOA4_RP=off`), and
copies the pristine save (excluding online, backup and cache folders). Its NP
runner plays only the local fixed record/replay input script.

## Capture and compare

For a new experiment, use the **same diagnostic-enabled implementation** and
explicitly switch all redesign flags off for A/A, on for B. This keeps the
renderer executable, launcher and fixed inputs identical. The preserved
`out/redesign-baseline/830c7263` runtime is useful for a separate performance
cross-check, but predates the new raw dump diagnostic; it cannot serve as an
exact mailbox baseline unless rebuilt with the identical diagnostic-only change.

Choose the actual **physical swap IDs** from a calibration run and record them
before comparing B. The fixture `tools/np_scripts/parity_alpha_tag.txt` follows
the one-pad CPU Tag path previously verified manually, but its frame timing is
untested under NP on this Mac. Its character select dwell and combat input
sequence intentionally allow several sample points. NP guest frame numbers and
Metal swap IDs are not interchangeable. Include multiple swaps of the character
select (Alpha model and costume preview), first active Alpha mirror in Tag,
and later active combat/effects; verify labels by previewing A. Do not accept
menu-only or intro-only samples as combat. At 4K, choose at most 7 full 3840x2160
images per run (roughly 232 MB); raw output budget is 256 MiB / 12 attempted
frames, whichever is reached first.

Example, where `SELECT_SWAPS_AND_TAG_SWAPS` is the predeclared comma-separated
list of the real swap IDs, and the two renderer flags shown are illustrative
(replace with the exact flags governing the candidate):

```bash
BIN="$PWD/out/build/mac-arm64-metal/dead_or_alive_4"
SEED_DIR="$PWD/out/macos-user-data"
DEST="$PWD/out/redesign-parity"
# e.g. export SWAPS=<verified character-select IDs>,<verified Alpha Tag IDs>
: "${SWAPS:?Set verified swap IDs before running}"
# A: baseline, record once. Use current diagnostic-enabled build with
# redesign disabled. Specify every redesign toggle being tested.
python3 tools/macos_render_parity.py capture --out "$DEST/A" --exe "$BIN" \
  --source-save "$SEED_DIR" --swaps "$SWAPS" --scale 3 --msaa \
  --renderer-env XE_METAL_PASS_ATTACHMENTS=0

# A': independently replay the same recording with the exact A configuration.
# No swap, script, scale, game-data or save overrides allowed on replays.
python3 tools/macos_render_parity.py capture --out "$DEST/A-repeat" --exe "$BIN" \
  --baseline "$DEST/A"

# B: candidate replay of the same recording; change only selected renderer flag.
python3 tools/macos_render_parity.py capture --out "$DEST/B" --exe "$BIN" \
  --baseline "$DEST/A" --renderer-env XE_METAL_PASS_ATTACHMENTS=1

# No game/Metal access is needed to compare artifacts.
python3 tools/macos_render_parity.py compare --baseline "$DEST/A" \
  --repeat "$DEST/A-repeat" --candidate "$DEST/B"

# Visually confirm a selected swap corresponds to its intended fixture scene.
# This PPM converts only RGB for human inspection; the actual comparison
# still uses all four stored bytes and retains exact source pixel format.
python3 tools/macos_render_parity.py preview --capture "$DEST/A" \
  --swap "$ONE_SELECTED_SWAP" --out "$DEST/A-$ONE_SELECTED_SWAP.ppm"
```

If A and B are physically different builds, use a new diagnostic-enabled
baseline build plus a diagnostic-enabled candidate build; B needs
`--allow-build-mismatch`. The tool refuses any bypass reason other than different
valid build IDs, and still mandates the full strict `np_compare.py` state test.
The same-build flag-toggle procedure above does not need this exception.

## Interpretation

* Each capture must complete the existing NP runner's own health checks and
  emit unique successful hash + dump lines for **every** requested ID.
* Strict NP digest, sweep and determinism counters must match. A/A also
  requires exactly the same runtime binaries and renderer flags. The tool
  compares every requested swap's complete ordered `REX_TRACE` guest draw
  signatures (primitive, indices, target formats/masks, depth, constant CRC,
  blend and scissor), not aggregate draw counts or a nearest-swap match. These
  signatures and state digests are strong cross-checks but not a complete PM4
  command/memory trace.
* Dimensions and Metal pixel format must match. The exact mailbox pixels (all
  RGBA/BGRA bytes, including alpha) are compared byte-for-byte after gamma
  and post-AA and before host scaling/presentation/overlays. No tolerance,
  cropping, alpha discard, pHash or SSIM can silently pass. The diagnostic FNV
  hash is an additional check, not the sole oracle.
* **A/A mismatch or missing/failed draw/image/state evidence:** inconclusive,
  not a renderer regression. **A/B bytes differ with A/A and input checks
  passed:** candidate failed this exact selected-frame parity gate. **A/B pass:**
  exact output for these captured frames only; still require additional stage
  fixtures and ordinary visual/performance checks. Never use instrumented FPS.
* Earlier NP record/replay attempts on this Mac hung. If it still cannot
  complete, this tool deliberately fails closed rather than pretending a
  wall-clock live benchmark is deterministic. The imported SDK has
  TraceWriter declarations but no complete .xtr writer/player implementation;
  direct PM4 + memory trace/replay remains future work. An ordinary Mac CPU Tag
  benchmark with screenshots is useful visual smoke coverage, but cannot
  substitute for exact same-input evidence.

The raw dump diagnostic never writes without an explicit absolute existing
directory, refuses existing files, and caps both attempted frame count and byte
budget. Its blit and completion wait share the existing selected hash readback,
and the regular path is unchanged when the diagnostics are unset.

Host-only tool tests: `python3 -B tests/tools/test_macos_render_parity.py`.
