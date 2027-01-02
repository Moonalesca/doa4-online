#!/usr/bin/env python3
"""Run the local Alpha-152 mirror-match regression on a selected stage.

--watch-tag selects Watch/Tag Battle; --watch-single selects Watch/Single
Battle. Both let the CPUs play without gameplay inputs, verifying the initial
roster and every active checkpoint.

Uses a disposable copy of local saves. No network, real controller, or changes
to the user's game configuration. The game must previously be set up with
Alpha-152 unlocked. Check the produced stage/fight screenshots before accepting
a benchmark result; game menus can change between releases.
"""
import argparse
from collections import deque
import math
import os
from pathlib import Path
import re
import shutil
import statistics
import subprocess
import tempfile
import time

ROOT = Path(__file__).resolve().parents[1]


def tag_fight_ok(check, expected_tag, *, initial=False, watch=False, mode=None):
    """Validate immutable selected teams against read-only live Tag telemetry."""
    if not check or len(check) != 10 or not expected_tag or len(expected_tag) != 4:
        return False
    a0, a1, m0, m1 = check[:4]
    if watch:
        # Actual Watch Tag with all four COM labels on character select:
        # the live menu and active mode bytes both read 12; pad0 continues
        # to own the UI, and the watch clock is no-limit (255). Require the
        # observed fixture exactly rather than inferring AI ownership from
        # the controller flag or from a different camera-mode ID.
        if mode != (12,12) or check[4:8] != (1,0,0,0) or check[8] != 255:
            return False
    elif check[4:8] != (1,0,0,0) or check[8] != 99:
        return False
    if check[9] != 1:
        return False
    if initial:
        # Before measuring, prove that both leading Alphas and both selected
        # partners really loaded. Subsequent tag-ins must be roster members.
        return (a0, m0, a1, m1) == expected_tag and (a0, a1) == (16, 16)
    # The live inactive records can temporarily retain the incoming fighter
    # during a tag (e.g. active=20, inactive=20). The selected roster was
    # independently proved at character select AND first fight entry.
    # Stage, phase, controller ownership, time rule and active team membership
    # are still validated continuously; the inactive records are diagnostic.
    return a0 in expected_tag[:2] and a1 in expected_tag[2:]


def watch_single_ok(pair, mode):
    # Watch Single should be mode 11 (adjacent to observed Watch Tag 12).
    # Treat this as a strict fixture expectation until the first live probe;
    # never accept an unknown mode or infer CPU play solely from a UI flag.
    return pair == (16, 16, 1, 0, 255, 0) and mode == (11, 11)


def main():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("--window", default="2560x1440")
    ap.add_argument("--stage", choices=("heliport", "kyoto-day", "kyoto-night", "nassau", "crash-club", "coliseum"), default="heliport")
    ap.add_argument("--cpu-tag", action="store_true",
                    help="Enter offline Tag Battle with one human and CPU, selecting Alpha-152 as both starting fighters")
    ap.add_argument("--watch-tag", action="store_true",
                    help="Enter offline Watch Tag Battle; select both Alpha leaders and let CPU vs CPU fight uninterrupted")
    ap.add_argument("--watch-single", action="store_true",
                    help="Enter offline Watch Single Battle with both Alpha-152 fighters and no gameplay inputs")
    ap.add_argument("--seconds", type=int, default=75)
    ap.add_argument("--tag-select-seconds", type=int, default=0,
                    help="Measure the four-character CPU Tag costume screen before the final confirmation, then exit")
    ap.add_argument("--msaa", action="store_true")
    ap.add_argument("--dual-pad", action="store_true",
                    help="Use two isolated guest pads in offline Single Battle (no CPU opponent); "
                         "set No Limit and largest life gauge in disposable save only")
    ap.add_argument("--long-match", action="store_true",
                    help="Set No Limit and largest life gauge in the disposable offline save only "
                         "(also usable with the original single-pad CPU opponent)")
    ap.add_argument("--dual-motion", choices=("active", "guard", "sweep", "endpoint"), default="active",
                    help="Dual-pad drills: active, guard, alternating sweep, or endpoint-only Kyoto timing")
    ap.add_argument("--endpoint-closed-loop", action="store_true",
                    help="Opt-in far Kyoto setup: normal short paired or one-pad direction pulses, measured XYZ feedback, strict side/height safety")
    ap.add_argument("--endpoint-natural-only", action="store_true",
                    help="Require a qualifying native far-end spawn; reject center immediately without walking or measurement")
    ap.add_argument("--endpoint-setup-radius", type=float, default=None,
                    help="Closed-loop setup target only (default endpoint radius +1.5); the continuous measurement threshold stays unchanged")
    ap.add_argument("--endpoint-radius", type=float, default=3.0,
                    help="Minimum absolute Kyoto midpoint distance from bridge center (0,0) in guest units")
    ap.add_argument("--endpoint-side", choices=("left", "right"), default="right",
                    help="Which screen direction to walk from a central spawn in endpoint mode; "
                         "a natural end spawn is measured without repositioning")
    ap.add_argument("--sweep-radius", type=float, default=3.5,
                    help="Sweep target horizontal displacement from the initial fight midpoint in guest units; "
                         "increase only after verifying stage bounds")
    ap.add_argument("--spawn-wait", type=float, default=0,
                    help="Additional normal menu dwell in seconds before stage confirmation, "
                         "to sample naturally varying spawn positions without changing game rules")
    ap.add_argument("--scale", type=int, choices=(1, 2, 3), default=3)
    ap.add_argument("--metalfx", action="store_true")
    ap.add_argument("--pass-timing", action="store_true")
    ap.add_argument("--teleports", action=argparse.BooleanOptionalAction, default=False,
                    help="Alternate L2 + directional Alpha teleports with normal attacks")
    ap.add_argument("--fullscreen", action="store_true")
    ap.add_argument("--late-fullscreen", action="store_true", help="Enter fullscreen only after the title screen is visible")
    ap.add_argument("--exclusive-resolution", help="Temporary exclusive display mode, e.g. 3840x2160")
    ap.add_argument("--fullscreen-inset", type=int, default=0)
    ap.add_argument("--composited-fullscreen", action="store_true",
                    help="Use the ordinary compositor with a borderless screen-sized window")
    ap.add_argument("--native-spaces", action=argparse.BooleanOptionalAction, default=False,
                    help="Use native macOS fullscreen Spaces instead of SDL borderless fullscreen")
    ap.add_argument("--source-save", type=Path, default=ROOT / "out/macos-user-data")
    ap.add_argument("--warm-cache-from", type=Path,
                    help="Reuse only generated shader caches from a completed benchmark's user/cache")
    ap.add_argument("--stop-on-cliff", action=argparse.BooleanOptionalAction, default=True,
                    help="Stop early on two consecutive heavy combat samples below 30 FPS")
    ap.add_argument("--recover-windowed", action="store_true",
                    help="On two heavy <30 FPS windows, switch to windowed without restarting")
    ap.add_argument("--present-limit", type=int, default=0,
                    help="Limit presentation pixels, retaining the internal render resolution (0=unlimited)")
    args = ap.parse_args()
    if sum((args.cpu_tag, args.watch_tag, args.watch_single)) > 1:
        ap.error("Choose only one of --cpu-tag, --watch-tag, --watch-single")
    tag_mode = args.cpu_tag or args.watch_tag
    watch_mode = args.watch_tag or args.watch_single
    if args.tag_select_seconds and (not tag_mode or not 5 <= args.tag_select_seconds <= 90):
        ap.error("--tag-select-seconds requires CPU Tag or Watch Tag and 5–90 seconds")
    if (tag_mode or args.watch_single) and args.dual_pad:
        ap.error("Tag/Watch fixtures cannot be combined with --dual-pad")
    if watch_mode and args.long_match:
        ap.error("Watch fixtures use the game's own no-limit rules; omit --long-match")
    if args.dual_motion in ("sweep", "endpoint") and not args.dual_pad:
        ap.error("--dual-motion sweep/endpoint requires --dual-pad")
    if args.dual_motion == "endpoint" and not args.stage.startswith("kyoto"):
        ap.error("--dual-motion endpoint requires Kyoto")
    if not math.isfinite(args.endpoint_radius) or not 2.0 <= args.endpoint_radius <= 24.0:
        ap.error("--endpoint-radius must be between 2 and 24 guest units")
    if args.endpoint_closed_loop and (args.dual_motion != "endpoint" or args.endpoint_radius <= 4.0):
        ap.error("--endpoint-closed-loop requires --dual-pad --dual-motion endpoint and radius >4")
    if args.endpoint_natural_only and not args.endpoint_closed_loop:
        ap.error("--endpoint-natural-only requires --endpoint-closed-loop")
    if args.endpoint_setup_radius is not None and (not args.endpoint_closed_loop or
            not math.isfinite(args.endpoint_setup_radius) or
            not args.endpoint_radius+1.3 <= args.endpoint_setup_radius <= 24.0):
        ap.error("--endpoint-setup-radius requires closed-loop and must be at least endpoint radius +1.3, at most 24")
    if args.dual_motion == "endpoint" and args.recover_windowed:
        ap.error("Endpoint timing must use one presentation mode; omit --recover-windowed")
    if not math.isfinite(args.sweep_radius) or not 0.5 <= args.sweep_radius <= 12:
        ap.error("--sweep-radius must be between 0.5 and 12 guest units")
    if not math.isfinite(args.spawn_wait) or not 0 <= args.spawn_wait <= 30:
        ap.error("--spawn-wait must be between 0 and 30 seconds")
    width, height = map(int, args.window.split("x"))
    stage_id = {"heliport": 0x25, "kyoto-day": 0x15, "kyoto-night": 0x1f,
                "nassau": 0x13, "crash-club": 0x24, "coliseum": 0x14}[args.stage]
    work = Path(tempfile.mkdtemp(prefix="doa4-benchmark-"))
    data = work / "user"
    shutil.copytree(args.source_save, data, ignore=shutil.ignore_patterns("online", "doa4_save_backups"))
    if args.dual_pad or args.long_match:
        # Same verified profile offsets used by the project's netplay start
        # rules (src/net/np_start_rules.h), but only this disposable copy.
        record = data / "B13EBABEBABEBABE/544307D1/00000001/ups.dat/ups.dat"
        contents = bytearray(record.read_bytes())
        if len(contents) < 0x7981 or contents[0x797F] > 4 or contents[0x7980] > 5:
            raise RuntimeError("Unsupported copied profile layout; not changing match rules")
        contents[0x797F] = 4  # Largest life gauge
        contents[0x7980] = 5  # No Limit (Single Battle)
        record.write_bytes(contents)
    if args.warm_cache_from:
        for cache_name in ("metal", "shaders"):
            source_cache = args.warm_cache_from / cache_name
            if source_cache.is_dir():
                shutil.copytree(source_cache, data / "cache" / cache_name, dirs_exist_ok=True)
    control = work / "control"
    log = work / "game.log"
    env = dict(os.environ, DOA4_USER_DATA=str(data), DOA4_MAC_TEST_CONTROL=str(control),
               XE_METAL_PRESENT_MAX_PIXELS=str(args.present_limit),
               XE_METAL_PRESENT_METALFX="1" if args.metalfx else "0",
               XE_METAL_PASS_TIMING="1" if args.pass_timing else "0",
               SDL_VIDEO_MAC_FULLSCREEN_SPACES="1" if args.native_spaces else "0",
               XE_MAC_COMPOSITED_FULLSCREEN="1" if args.composited_fullscreen else "0",
               XE_MAC_COMPOSITED_FULLSCREEN_INSET=str(args.fullscreen_inset))
    # Do not inherit dual mode accidentally when running the original harness.
    env.pop("DOA4_MAC_TEST_DUAL_PAD", None)
    if args.dual_pad:
        env["DOA4_MAC_TEST_DUAL_PAD"] = "1"
    print(f"Test directory: {work} (scale={args.scale}, MetalFX={args.metalfx}, native Spaces={args.native_spaces}, cap={args.present_limit})", flush=True)
    argv = [str(ROOT / "tools/run_macos.sh"), "--offline", "--apu.mute=true",
            "--gpu.xenos.force_1x_msaa=" + ("false" if args.msaa else "true"),
            f"--gpu.resolution_scale_x={args.scale}", f"--gpu.resolution_scale_y={args.scale}",
            f"--ui.fullscreen={str(args.fullscreen and not args.late_fullscreen).lower()}",
            f"--ui.window_width={width}", f"--ui.window_height={height}"]
    if args.dual_pad or tag_mode or args.watch_single:
        # Stock local two-player entry test needs the sign-in dialog's default
        # answer; this kernel setting is independent of video/headless display.
        argv.append("--kernel.headless=true")
    if args.exclusive_resolution:
        argv.extend(["--ui.fullscreen_exclusive=true", f"--ui.resolution={args.exclusive_resolution}"])
    seq = 0
    phase_start = 0
    phase_end = None
    stop_reason = None
    valid_seconds = 0.0
    strict_upper = args.stage.startswith("kyoto")
    strict_active = strict_upper or args.dual_pad or tag_mode or args.watch_single or args.stage == "nassau"
    endpoint_mode = args.dual_pad and args.dual_motion == "endpoint"
    endpoint_axis = None
    endpoint_radii = []
    last_valid_wall = 0.0
    # Read-only telemetry. Match the same prefix as the original heights check.
    number = r"([-+\deE.]+)"
    xyz_pattern = (rf"fight position seq=(\d+) phase=(\d+) heights=\({number}, {number}\) "
                   rf"x=\({number}, {number}\) z=\({number}, {number}\)")
    def xyz_from_match(m):
        if not m:
            return None
        y0, y1, x0, x1, z0, z1 = map(float, m.groups()[2:])
        if not all(map(math.isfinite, (x0, y0, z0, x1, y1, z1))):
            return None
        return ((x0, y0, z0), (x1, y1, z1))
    def midpoint(pair):
        return ((pair[0][0] + pair[1][0]) / 2, (pair[0][2] + pair[1][2]) / 2)
    def distance(a, b):
        return math.hypot(a[0] - b[0], a[1] - b[1])
    def endpoint_radius(pair):
        return distance(midpoint(pair), (0.0, 0.0))
    def endpoint_ok(pair):
        if not pair or endpoint_axis is None:
            return False
        x, z = midpoint(pair)
        if args.endpoint_closed_loop:
            sign = 1 if endpoint_axis[1] >= 0 else -1
            return (endpoint_radius(pair) >= args.endpoint_radius and
                    all(sign*p[2] >= args.endpoint_radius*.85 for p in pair) and
                    (endpoint_started_at_spawn or max(abs(p[0]) for p in pair) <= 2.5) and
                    min(p[1] for p in pair) > -1.0)
        # Absolute (not spawn-relative) radius, and remain on the original
        # end's side of the bridge instead of counting a trip to the other end.
        return (endpoint_radius(pair) >= args.endpoint_radius and
                (args.endpoint_radius <= 4.0 or abs(z) >= args.endpoint_radius * .85) and
                x * endpoint_axis[0] + z * endpoint_axis[1] >= args.endpoint_radius * .8 and
                min(p[1] for p in pair) > -1.0)

    def command(mask=0, hold=140, delay=.65, photo=False, p2=0):
        nonlocal seq
        seq += 1
        temp = control.with_suffix(".tmp")
        suffix = f" {p2}" if args.dual_pad else ""
        temp.write_text(f"{seq} {mask} {hold} {int(photo)}{suffix}\n")
        temp.replace(control)
        time.sleep(delay)
        if photo == 1:
            screenshot = Path(f"{control}.{seq}.ppm")
            until = time.monotonic() + 8
            while not screenshot.exists() and time.monotonic() < until:
                time.sleep(.1)
            print(f"Screenshot: {screenshot} exists={screenshot.exists()}", flush=True)

    def stage_status():
        command(photo=4, delay=.18)
        until = time.monotonic() + 2
        while time.monotonic() < until:
            m = re.search(rf"stage status seq={seq} selected=(\d+) cursor=(\d+) exit=(\d+) active=(\d+)",
                          log.read_text(errors="replace"))
            if m:
                return tuple(map(int, m.groups()))
            time.sleep(.12)
        raise RuntimeError("game did not acknowledge stage-status request")

    def select_status():
        # Read all four slots in the same snapshot, without unverified RAM writes.
        stage_status()
        pattern = (rf"select status seq={seq} columns=(\d+) rows=(\d+) slot=(\d+) "
                   r"human=(\d+) pad=(\d+) state=(\d+) cell=(\d+) char=(\d+)")
        until = time.monotonic() + 2
        while time.monotonic() < until:
            matches = [tuple(map(int, m)) for m in re.findall(pattern, log.read_text(errors="replace"))]
            if len(matches) == 4:
                return matches
            time.sleep(.1)
        return []

    def select_pad(status, pad):
        # Player ENTRY may put physical pads on different fighter slots.
        matches = [s for s in status if s[3] == 1 and s[4] == pad and s[5] in (1, 2)]
        return matches[0] if len(matches) == 1 else None

    def select_alpha(pad, snapshot):
        # Discover the actual wrapping/locked-cell movement graph through input,
        # prioritizing directions approaching the verified retail Alpha cell 22.
        # This tolerates different starting cursors and skips locked cells.
        target = 22
        edges = {}
        directions = {1: (0, -1), 2: (0, 1), 4: (-1, 0), 8: (1, 0)}
        for _ in range(56):
            s = select_pad(snapshot, pad)
            if not s or s[5] != 1:
                raise RuntimeError(f"P{pad+1} is not on the character grid: {snapshot}")
            cols, rows, _, _, _, _, cell, char = s
            if char == 16 and cell == target:
                return snapshot
            if not 1 <= cols <= 16 or not 1 <= rows <= 16 or cell >= cols * rows or target >= cols * rows:
                raise RuntimeError(f"Unexpected character grid: {s}")
            def distance(c, d):
                dx, dy = abs(c % cols - d % cols), abs(c // cols - d // cols)
                return min(dx, cols - dx) + min(dy, rows - dy)
            # BFS over observed edges. Find an unexplored edge from the nearest
            # reachable cell, with an admissible target-distance preference.
            queue = deque([(cell, ())])
            visited = {cell}
            candidates = []
            while queue:
                c, path = queue.popleft()
                for button, (dx, dy) in directions.items():
                    edge = (c, button)
                    predicted = ((c // cols + dy) % rows) * cols + (c % cols + dx) % cols
                    if edge not in edges:
                        candidates.append((len(path) + distance(predicted, target), len(path),
                                           distance(predicted, target), path + (button,)))
                    else:
                        there = edges[edge]
                        if there == target:
                            candidates.append((len(path), 0, 0, path + (button,)))
                        if there not in visited:
                            visited.add(there)
                            queue.append((there, path + (button,)))
            if not candidates:
                raise RuntimeError(f"Alpha cell unreachable for P{pad+1}")
            button = min(candidates)[-1][0]
            command(button if pad == 0 else 0, p2=button if pad == 1 else 0)
            next_snapshot = select_status()
            new = select_pad(next_snapshot, pad)
            if not new or new[5] != 1:
                raise RuntimeError(f"P{pad+1} left the character grid: {next_snapshot}")
            if new[6] == cell:
                # A shader/menu hitch can swallow a short pulse. Retry once
                # before treating that direction as an actual blocked edge.
                command(button if pad == 0 else 0, p2=button if pad == 1 else 0)
                next_snapshot = select_status()
                new = select_pad(next_snapshot, pad)
                if not new or new[5] != 1:
                    raise RuntimeError(f"P{pad+1} left the character grid: {next_snapshot}")
            edges[(cell, button)] = new[6]
            snapshot = next_snapshot
        raise RuntimeError(f"Could not select Alpha-152 for P{pad+1}")

    def dual_select():
        # tools/np_scripts/single.txt: P1 enters left, P2 joins right.
        command(p2=8)
        command(p2=0x1000, delay=6)
        until = time.monotonic() + 30
        while time.monotonic() < until:
            snapshot = select_status()
            if all(select_pad(snapshot, pad) and select_pad(snapshot, pad)[5] == 1 for pad in (0, 1)):
                break
            time.sleep(.4)
        else:
            command(photo=True)
            raise RuntimeError("Both human players did not enter character select")
        snapshot = select_alpha(0, snapshot)
        snapshot = select_alpha(1, snapshot)
        print("Both human players selected Alpha-152", flush=True)
        command(0x1000, p2=0x1000, delay=1.5)
        # Choose a different costume for player 2 in the mirror match.
        snapshot = select_status()
        if not all(select_pad(snapshot, pad) and select_pad(snapshot, pad)[5] == 2 and
                   select_pad(snapshot, pad)[7] == 16 for pad in (0, 1)):
            command(photo=True)
            raise RuntimeError(f"Expected both Alpha costume lists: {snapshot}")
        command(p2=2)
        command(0x1000, p2=0x1000, delay=8)

    def tag_roster():
        pattern = (rf"select roster seq={seq} counts=\((\d+), (\d+)\) "
                   r"chars=\((\d+), (\d+), (\d+), (\d+)\) "
                   r"costumes=\((\d+), (\d+), (\d+), (\d+)\)")
        m = re.search(pattern, log.read_text(errors="replace"))
        return tuple(map(int, m.groups())) if m else None

    def tag_cursor():
        snapshot = select_status()
        extra = (rf"select status seq={seq} columns=\d+ rows=\d+ slot=(\d+) "
                 r"human=\d+ pad=\d+ state=\d+ cell=\d+ char=\d+ committed=(\d+) limit=(\d+)")
        counts = {int(slot): (int(count), int(limit)) for slot, count, limit in
                  re.findall(extra, log.read_text(errors="replace"))}
        if len(snapshot) != 4:
            return snapshot, None, None
        # During the entry fade no select struct may be ready yet. Once
        # there is a usable grid/costume state, insist on one human on left.
        if not any(s[3] == 1 and s[5] in (1, 2) for s in snapshot):
            return snapshot, None, None
        if [s[3] for s in sorted(snapshot, key=lambda s: s[2])] != [1, 0, 0, 0]:
            raise RuntimeError(f"Expected exactly one human on left in CPU Tag: {snapshot}")
        player = select_pad(snapshot, 0)
        return snapshot, player, counts.get(player[2]) if player else None

    def wait_tag_cursor(count, state, limit=4):
        until = time.monotonic() + 18
        while time.monotonic() < until:
            snapshot, player, progress = tag_cursor()
            if player and player[5] == state and progress == (count, limit):
                return snapshot, player
            time.sleep(.25)
        command(photo=True)
        raise RuntimeError(f"Expected commitment {count}/{limit} select state {state}; "
                           f"last player={player}, progress={progress}")

    def verify_tag_commit(index, expected):
        # Once a costume is locked the game increments the struct's commit
        # counter and returns to character select, unless this is the fourth
        # commitment (then stage select). Read committed character/costume
        # bytes for the exact team/member, not the current hover preview.
        if index < 3:
            wait_tag_cursor(index + 1, 1)
        until = time.monotonic() + 15
        while time.monotonic() < until:
            roster = tag_roster()
            if roster and roster[:2] == (2, 2) and roster[2 + index] == expected and roster[6 + index] != 255:
                return roster
            stage_status()
            time.sleep(.2)
        command(photo=True)
        raise RuntimeError(f"CPU Tag character/costume commitment {index} failed: {roster}")

    def cpu_tag_select():
        # One connected human chooses own two fighters, then the CPU's two.
        # sub_82525848 commits in team-major order; +32 counts costume confirms.
        chosen = []
        for index in range(4):
            snapshot, player = wait_tag_cursor(index, 1)
            if index in (0, 2):
                snapshot = select_alpha(0, snapshot)
                player = select_pad(snapshot, 0)
                if not player or player[7] != 16:
                    raise RuntimeError("Alpha cursor steering failed in Tag")
            else:
                # Accept the game's ordinary next teammate, but not a locked
                # cell, RANDOM, or another Alpha on the same team.
                for move in (4, 1, 8, 2, 4, 1, 8, 2):
                    if 0 <= player[7] < 25 and player[7] != 16:
                        break
                    command(move)
                    snapshot, player = wait_tag_cursor(index, 1)
                if not (0 <= player[7] < 25 and player[7] != 16):
                    raise RuntimeError("Could not choose a non-Alpha Tag teammate")
            character = player[7]
            command(0x1000, delay=1.1)
            _, costume_player = wait_tag_cursor(index, 2)
            if costume_player[7] != character:
                raise RuntimeError(f"CPU Tag wrong costume character: {costume_player}")
            if index == 2:
                command(2)  # CPU Alpha chooses a different costume.
            if index == 3 and args.tag_select_seconds:
                # The fourth fighter is picked but the final costume is not
                # confirmed. This keeps all four fully rendered characters
                # in the same selection scene for a controlled comparison.
                time.sleep(3)
                command(photo=True)
                wait_tag_cursor(3, 2)
                offset = log.stat().st_size
                start = time.monotonic()
                print("Four-character Tag select measurement started", flush=True)
                while time.monotonic() - start < args.tag_select_seconds:
                    time.sleep(1)
                    snapshot, player, progress = tag_cursor()
                    if not player or player[5] != 2 or progress != (3, 4):
                        raise RuntimeError(f"Four-character select state changed: {snapshot}")
                end = log.stat().st_size
                command(photo=True)
                text = log.read_bytes()[offset:end].decode(errors="replace")
                points = [(float(fps), int(draws)) for fps, draws in re.findall(
                    r"MetalFrameStats swap#\d+: ([\d.]+) fps, [\d.]+ commits/frame, (\d+) draws/frame", text)]
                points = points[1:]  # first aggregate can include setup
                print(f"Four-character select: {len(points)} windows; median "
                      f"{statistics.median(f for f, _ in points):.1f} FPS; "
                      f"minimum {min(f for f, _ in points):.1f}; "
                      f"median draws/frame {statistics.median(d for _, d in points):.0f}"
                      if points else "No valid complete selection windows", flush=True)
                return None
            command(0x1000, delay=1.5)
            roster = verify_tag_commit(index, character)
            chosen.append(character)
            print(f"CPU Tag committed team{index//2} member{index%2}: "
                  f"char={character} costume={roster[6+index]}", flush=True)
        if tuple(chosen) != (roster[2], roster[3], roster[4], roster[5]):
            raise RuntimeError(f"Unexpected final Tag roster: {roster}")
        command(photo=True)
        # Tag stage carousel ignores confirm during its longer fade in.
        time.sleep(7)
        return tuple(chosen)

    def watch_single_select():
        # Watch uses pad0 for sequential UI selection, not human combat.
        # Verify the 2-commit limit, each actual grid and costume character,
        # and the committed team-major roster (one fighter per side).
        for index in range(2):
            snapshot, player = wait_tag_cursor(index, 1, limit=2)
            snapshot = select_alpha(0, snapshot)
            player = select_pad(snapshot, 0)
            if not player or player[7] != 16:
                raise RuntimeError("Alpha cursor steering failed in Watch Single")
            command(0x1000, delay=1.1)
            _, costume_player = wait_tag_cursor(index, 2, limit=2)
            if costume_player[7] != 16:
                raise RuntimeError(f"Watch Single wrong costume character: {costume_player}")
            if index == 1:
                command(2)  # Different costume for the second Alpha.
            command(0x1000, delay=1.5)
            if index == 0:
                wait_tag_cursor(1, 1, limit=2)
            until = time.monotonic() + 15
            while time.monotonic() < until:
                roster = tag_roster()
                member = 2 + index * 2
                if (roster and roster[:2] == (1, 1) and roster[member] == 16
                        and roster[member + 4] != 255):
                    break
                stage_status()
                time.sleep(.2)
            else:
                command(photo=True)
                raise RuntimeError(f"Watch Single commitment {index} failed: {roster}")
            print(f"Watch Single committed team{index}: char=16 costume={roster[member+4]}", flush=True)
        if roster[2] != 16 or roster[4] != 16:
            raise RuntimeError(f"Wrong final Watch Single roster: {roster}")
        command(photo=True)
        time.sleep(7)

    def single_fight_status():
        m = re.search(rf"fight fighters seq={seq} chars=\((\d+), (\d+)\) "
                      r"human=\((\d+), (\d+)\) time=(\d+) tag=(\d+)",
                      log.read_text(errors="replace"))
        return tuple(map(int, m.groups())) if m else None

    def tag_fight_status():
        pattern = (rf"fight tag roster seq={seq} active=\((\d+), (\d+)\) "
                   r"mates=\((\d+), (\d+)\) human=\((\d+), (\d+), (\d+), (\d+)\) "
                   r"time=(\d+) tag=(\d+)")
        m = re.search(pattern, log.read_text(errors="replace"))
        return tuple(map(int, m.groups())) if m else None

    def watch_mode_status():
        if not watch_mode:
            return None
        m = re.search(rf"fight mode seq={seq} menu=(\d+) active=(\d+)",
                      log.read_text(errors="replace"))
        return tuple(map(int,m.groups())) if m else None

    expected_tag = None
    tag_samples = tag_alpha_samples = 0
    last_tag_pair = (16, 16)
    last_tag_mates_stale = False

    with log.open("w") as stream:
        game = subprocess.Popen(argv, cwd=ROOT, env=env, stdout=stream, stderr=subprocess.STDOUT)
        try:
            # Title screen: the existing intro-skip setting is respected.
            deadline = time.monotonic() + 45
            while time.monotonic() < deadline:
                if game.poll() is not None:
                    raise RuntimeError("game exited during startup")
                if "MetalFrameStats swap#256:" in log.read_text(errors="replace"):
                    break
                time.sleep(.5)
            else:
                raise RuntimeError("title screen did not become ready")
            time.sleep(2)
            if args.fullscreen and args.late_fullscreen:
                command(photo=3, delay=3)
            command(0x10, delay=2)
            for _ in range(7 if watch_mode else 4):
                command(4 if watch_mode else 8)
            command(0x1000, delay=1.5)
            if tag_mode:
                command(8)  # Watch/Versus list: RIGHT from Single to Tag Battle.
            command(0x1000, delay=2)
            if tag_mode:
                expected_tag = cpu_tag_select()
                if args.tag_select_seconds:
                    return
            elif args.watch_single:
                watch_single_select()
            elif args.dual_pad:
                dual_select()
            else:
                for mask in (1, 4, 4, 0x1000, 0x1000, 0x1000):
                    command(mask)
                command(0x1000, delay=10)
            # Shader compilation can delay stage-select animation and swallow
            # menu inputs. Read the existing guest stage-selection state and
            # advance the actual cursor, rather than assuming five presses.
            until = time.monotonic() + 30
            while time.monotonic() < until:
                selected, cursor, exit_reason, active = stage_status()
                if exit_reason == 0xffffffff:
                    break
                time.sleep(.5)
            else:
                raise RuntimeError("stage selection never became active")
            for _ in range(20):
                if selected == stage_id:
                    break
                command(8)
                selected, cursor, exit_reason, active = stage_status()
                if exit_reason != 0xffffffff:
                    raise RuntimeError("unexpected stage selection exit")
            else:
                raise RuntimeError(f"could not select {args.stage}")
            command(photo=True, delay=.6)
            if args.spawn_wait:
                print(f"Stage selected; holding normal menu for {args.spawn_wait:g}s before confirmation", flush=True)
                time.sleep(args.spawn_wait)
            if tag_mode:
                # Observe the initial Alpha pair before CPU can tag out.
                # Stage loading can be long; no gameplay inputs while waiting.
                command(0x1000, delay=.45)
                until = time.monotonic() + 40
                while time.monotonic() < until:
                    selected, cursor, exit_reason, active = stage_status()
                    tag = tag_fight_status()
                    actual_mode = watch_mode_status()
                    if args.watch_tag and tag and actual_mode and actual_mode != (12,12):
                        raise RuntimeError(f"Watch Tag entered unexpected live mode {actual_mode}, roster={tag}")
                    if active == stage_id and tag_fight_ok(tag, expected_tag, initial=True, watch=args.watch_tag, mode=actual_mode):
                        print(f"Verified initial {'Watch' if args.watch_tag else 'CPU'} Tag Alpha mirror, "
                              f"teams {expected_tag}, mode={watch_mode_status()}; "
                              f"stage={active:#x}, tag clock={tag[8]}s", flush=True)
                        break
                    time.sleep(.25)
                else:
                    command(photo=True)
                    raise RuntimeError(f"Did not verify {'Watch' if args.watch_tag else 'CPU'} Tag roster/stage: {tag}, mode={actual_mode}")
            elif args.watch_single:
                command(0x1000, delay=.45)
                until = time.monotonic() + 40
                while time.monotonic() < until:
                    selected, cursor, exit_reason, active = stage_status()
                    pair, actual_mode = single_fight_status(), watch_mode_status()
                    if pair and actual_mode:
                        print(f"Watch Single live telemetry: fighters={pair}, mode={actual_mode}, stage={active:#x}", flush=True)
                        if not watch_single_ok(pair, actual_mode):
                            raise RuntimeError(f"Watch Single entered unexpected fixture: {pair}, mode={actual_mode}")
                        if active == stage_id:
                            break
                    time.sleep(.25)
                else:
                    command(photo=True)
                    raise RuntimeError("Did not verify Watch Single Alpha mirror and stage")
            else:
                command(0x1000, delay=7)
            command(photo=True)
            selected, cursor, exit_reason, active = stage_status()
            if active != stage_id:
                raise RuntimeError(f"Expected {args.stage}, game reports stage {active:#x}")
            def fight_position():
                m = re.search(rf"fight position seq={seq} phase=(\d+) heights=\(([-+\deE.]+), ([-+\deE.]+)\)",
                              log.read_text(errors="replace"))
                return (int(m[1]), float(m[2]), float(m[3])) if m else None
            def fight_xyz():
                # Parse the exact acknowledged checkpoint, not an earlier scene.
                m = re.search(xyz_pattern.replace(r"(\d+)", f"({seq})", 1),
                              log.read_text(errors="replace"))
                return xyz_from_match(m) if m and int(m[2]) == 2 else None
            def dual_match():
                m = re.search(rf"fight fighters seq={seq} chars=\((\d+), (\d+)\) "
                              r"human=\((\d+), (\d+)\) time=(\d+) tag=(\d+)",
                              log.read_text(errors="replace"))
                return tuple(map(int, m.groups())) if m else None
            if args.dual_pad:
                until = time.monotonic() + 12
                while time.monotonic() < until:
                    pair = dual_match()
                    if pair == (16, 16, 1, 1, 255, 0):
                        break
                    stage_status()
                else:
                    raise RuntimeError(f"Expected human/human Alpha mirror, no time limit, Single: {pair}")
            if strict_active:
                until = time.monotonic() + 12
                while time.monotonic() < until:
                    pos = fight_position()
                    if (pos and pos[0] == 2 and (not strict_upper or min(pos[1:]) > -1.0) and
                            (not args.dual_pad or dual_match() == (16, 16, 1, 1, 255, 0)) and
                            (not tag_mode or tag_fight_ok(tag_fight_status(), expected_tag, watch=args.watch_tag, mode=watch_mode_status())) and
                            (not args.watch_single or watch_single_ok(single_fight_status(), watch_mode_status()))):
                        break
                    stage_status()
                else:
                    raise RuntimeError("Could not verify active fight" + (" on upper Kyoto" if strict_upper else ""))
            last_xyz = fight_xyz()
            if args.dual_pad and args.dual_motion in ("sweep", "endpoint"):
                if not last_xyz:
                    stage_status()
                    last_xyz = fight_xyz()
                if not last_xyz:
                    raise RuntimeError("Sweep/endpoint requires current XYZ telemetry; rebuild the game first")
            origin = midpoint(last_xyz) if last_xyz else None
            if last_xyz:
                one, two = last_xyz
                print(f"Initial active spawn XYZ: P1=({one[0]:.3f}, {one[1]:.3f}, {one[2]:.3f}), "
                      f"P2=({two[0]:.3f}, {two[1]:.3f}, {two[2]:.3f}); "
                      f"midpoint x,z=({origin[0]:.3f}, {origin[1]:.3f}); "
                      f"extra stage dwell={args.spawn_wait:g}s", flush=True)
            # For endpoint-only timing all walks from a central spawn are
            # setup, excluded from the FPS log slice and measured wall time.
            endpoint_outward = 8 if args.endpoint_side == "right" else 4
            endpoint_started_at_spawn = False
            endpoint_vertical_sign = 1
            if endpoint_mode:
                endpoint_setup_started = time.monotonic()
                def checked_endpoint_position():
                    _, _, _, active_id = stage_status()
                    pair = fight_xyz()
                    if (active_id != stage_id or dual_match() != (16, 16, 1, 1, 255, 0) or
                            not pair or min(y for _, y, _ in pair) <= -1.0):
                        raise RuntimeError("Endpoint setup left active upper Kyoto; no benchmark measured")
                    return pair
                spawn_radius = endpoint_radius(last_xyz)
                endpoint_started_at_spawn = spawn_radius >= args.endpoint_radius
                # A far-end test may use a natural spawn or normal controller
                # movement along the bridge axis. Reject a center spawn whose
                # fighter axis would instead lead sideways into the railing.
                def closed_loop_walk(pair):
                    # Native pad movement only: establish a target longitudinal
                    # sign, infer camera right from the current fighter axis,
                    # and probe perpendicular inputs while safely central.
                    # Camera-relative axes may rotate, so re-evaluate after
                    # every pulse instead of blindly holding LEFT/RIGHT.
                    goal = 1 if args.endpoint_side == "right" else -1
                    if abs(midpoint(pair)[1]) > 2.0:
                        goal = 1 if midpoint(pair)[1] > 0 else -1
                    elif abs(pair[1][2]-pair[0][2]) > 2*abs(pair[1][0]-pair[0][0]):
                        goal = (1 if pair[1][2]>pair[0][2] else -1) * goal
                    # The up/down orientation is only an estimate until a
                    # real short pulse reveals its actual world displacement.
                    vertical_sign = 1
                    tried = set()
                    stalled = 0
                    def score(q):
                        cx,cz=midpoint(q)
                        lateral=max(abs(f[0]) for f in q)
                        return goal*cz - .9*abs(cx) - .55*lateral
                    target = args.endpoint_setup_radius or args.endpoint_radius+1.5
                    def reached(q):
                        return (endpoint_radius(q) >= target and
                                all(goal*f[2]>=args.endpoint_radius*.85+1.0 for f in q) and
                                max(abs(f[0]) for f in q)<=2.25 and
                                min(f[1] for f in q)>-.45)
                    def settle(q):
                        # Let the last direction release and both fighters
                        # settle under ordinary movement/collision. Require
                        # the same buffer at *two* no-motion checkpoints
                        # before accepting setup; no timer is started yet.
                        for _ in range(2):
                            command(0,p2=0,hold=0,delay=.30)
                            q=checked_endpoint_position()
                            if max(abs(f[0]) for f in q)>2.5 or min(f[1] for f in q)<=-.45:
                                command(photo=True)
                                raise RuntimeError("Closed-loop settling crossed safety margin")
                            if not reached(q):
                                break
                        return q
                    if reached(pair):
                        pair=settle(pair)
                        if reached(pair):
                            pair=settle(pair)
                            if reached(pair):
                                return pair,goal,vertical_sign,vertical_sign
                    for i in range(220):
                        cx,cz=midpoint(pair)
                        x_max=max(abs(f[0]) for f in pair)
                        if x_max>2.5 or min(f[1] for f in pair)<=-.45:
                            command(photo=True)
                            raise RuntimeError("Closed-loop approach crossed safety margin; no endpoint benchmark")
                        dx=pair[1][0]-pair[0][0]
                        dz=pair[1][2]-pair[0][2]
                        length=math.hypot(dx,dz)
                        if length < .25:
                            command(photo=True)
                            raise RuntimeError("Closed-loop fighter axis undefined; no endpoint benchmark")
                        rx,rz=dx/length,dz/length
                        directions={8:(rx,rz),4:(-rx,-rz),
                                    1:(-rz*vertical_sign,rx*vertical_sign),
                                    2:(rz*vertical_sign,-rx*vertical_sign)}
                        # Paired movement is preferred. One-pad steering is
                        # fallback when paired vertical controls cancel or
                        # when one fighter needs correction toward center.
                        choices=[]
                        # Shorten near rail or target. No teleport, throw,
                        # diagonal, long unobserved run, or guest write.
                        pulse=100 if x_max>1.65 else 180 if abs(cz)>target-1 else 300
                        step=.12 if pulse==100 else .20 if pulse==180 else .34
                        for key,(sx,sz) in directions.items():
                            for p1,p2 in ((key,key),(key,0),(0,key)):
                                if (p1,p2) in tried:
                                    continue
                                pred=tuple((x+sx*step*(1 if mask else 0),y,z+sz*step*(1 if mask else 0))
                                           for (x,y,z),mask in zip(pair,(p1,p2)))
                                # A conservative predicted margin before
                                # entering the real observed guard. If the
                                # camera estimate is wrong, the next observed
                                # checkpoint still fails closed immediately.
                                if max(abs(f[0]) for f in pred)>2.2:
                                    continue
                                gain=score(pred)-score(pair)
                                if p1!=p2:
                                    # Rotate relative axis longitudinally
                                    # to make later paired left/right moves
                                    # viable after a transverse spawn.
                                    axis_gain=abs(dz)-abs(dx)
                                    ndx=pred[1][0]-pred[0][0]
                                    ndz=pred[1][2]-pred[0][2]
                                    gain += .35*(abs(ndz)-abs(ndx)-axis_gain)
                                choices.append((gain,int(p1==p2),-key,-p1,-p2,p1,p2))
                        if not choices:
                            command(photo=True)
                            raise RuntimeError("Closed-loop movement exhausted safe candidates; no endpoint benchmark")
                        _,_,_,_,_,p1,p2=max(choices)
                        before=pair
                        command(p1,p2=p2,hold=pulse,delay=pulse/1000+.10)
                        pair=checked_endpoint_position()
                        if max(abs(f[0]) for f in pair)>2.5 or min(f[1] for f in pair)<=-.45:
                            command(photo=True)
                            raise RuntimeError("Observed closed-loop movement reached lateral/height safety guard; no endpoint benchmark")
                        bcx,bcz=midpoint(before)
                        ncx,ncz=midpoint(pair)
                        displacement=math.hypot(ncx-bcx,ncz-bcz)
                        # Learn the actual up/down world orientation from a
                        # paired or single fighter displacement, not from
                        # assumed control semantics. No assumption is needed
                        # when the pulse was blocked or opposite pads cancel.
                        key=p1 or p2
                        if key in (1,2):
                            observed=[]
                            for old,new,mask in zip(before,pair,(p1,p2)):
                                if mask:
                                    observed.append((new[0]-old[0],new[2]-old[2]))
                            mx=sum(v[0] for v in observed)/len(observed)
                            mz=sum(v[1] for v in observed)/len(observed)
                            sx,sz=directions[key]
                            if math.hypot(mx,mz)>.035 and mx*sx+mz*sz<-.025:
                                vertical_sign=-vertical_sign
                        gain=score(pair)-score(before)
                        # Rejected/nonprogressing pulses are not repeatedly
                        # replayed against a rail. Progress allows a new
                        # local camera-axis estimate and fresh choices.
                        if gain>.025:
                            tried.clear()
                            stalled=0
                        else:
                            tried.add((p1,p2))
                            stalled+=1
                        if i%8==0:
                            print(f"Closed-loop endpoint setup pulse={i+1} pos=({ncx:.2f},{ncz:.2f}) "
                                  f"lateral={max(abs(f[0]) for f in pair):.2f} action={p1}/{p2} "
                                  f"gain={gain:.3f} displacement={displacement:.3f}",flush=True)
                        if reached(pair):
                            return pair,goal
                        if stalled>=10:
                            command(photo=True)
                            raise RuntimeError("Closed-loop approach stalled or camera rotated unpredictably; no endpoint benchmark")
                    command(photo=True)
                    raise RuntimeError("Closed-loop far endpoint setup pulse budget exhausted")
                goal_sign=None
                if args.endpoint_closed_loop:
                    # For a natural far spawn use its actual side; otherwise
                    # the measured setup finishes only at a qualifying end.
                    c=midpoint(last_xyz)
                    spawn_sign=1 if c[1]>=0 else -1
                    setup_target=args.endpoint_setup_radius or args.endpoint_radius+1.5
                    endpoint_started_at_spawn=(spawn_radius>=setup_target and
                        all(spawn_sign*f[2]>=args.endpoint_radius*.85+1.0 for f in last_xyz))
                    if endpoint_started_at_spawn:
                        goal_sign=spawn_sign
                        if args.endpoint_natural_only:
                            # Preserve the naturally sampled endpoint and
                            # prove it survives the initial release/settle.
                            for _ in range(2):
                                command(0,p2=0,hold=0,delay=.30)
                                last_xyz=checked_endpoint_position()
                                if (endpoint_radius(last_xyz)<setup_target or
                                    not all(spawn_sign*f[2]>=args.endpoint_radius*.85+1.0 for f in last_xyz)):
                                    command(photo=True)
                                    raise RuntimeError("Native endpoint failed buffer during settling; no benchmark measured")
                    else:
                        if args.endpoint_natural_only:
                            command(photo=True)
                            raise RuntimeError(f"Native endpoint not sampled: midpoint={c} radius={spawn_radius:.2f}; "
                                               f"requires {setup_target:.2f} and both fighters same-sign Z; no benchmark measured")
                        print("Opt-in closed-loop normal pad endpoint setup; excluded from timing",flush=True)
                        last_xyz,goal_sign,endpoint_vertical_sign=closed_loop_walk(last_xyz)
                if args.endpoint_radius > 4.0 and not endpoint_started_at_spawn and not args.endpoint_closed_loop:
                    dx = last_xyz[1][0] - last_xyz[0][0]
                    dz = last_xyz[1][2] - last_xyz[0][2]
                    if abs(dz) < 2 * abs(dx):
                        command(photo=True)
                        raise RuntimeError(f"Center spawn is not aligned along bridge; requested far-end radius={args.endpoint_radius:g}, no measured fight")
                    print("Aligned center spawn: normal paired walking setup, not benchmarked", flush=True)
                if not endpoint_started_at_spawn and not args.endpoint_closed_loop:
                    print(f"Central spawn radius={spawn_radius:.2f}; walking to endpoint before any timing", flush=True)
                    # Close the initial fighter gap first so paired walks
                    # translate both together instead of leaving them far apart.
                    for _ in range(4):
                        command(8, p2=4, hold=240, delay=.31)
                        last_xyz = checked_endpoint_position()
                    # Allow a small buffer before the required threshold, but
                    # do not keep walking towards a slope/edge deliberately.
                    target_radius = args.endpoint_radius + .20
                    far_end = args.endpoint_radius > 4.0
                    # The bridge slopes down to its upper-area approach; the
                    # prior .20 cutoff is intended for lateral rail drills,
                    # not a longitudinal path. Check each pulse and stay near
                    # the bridge's Z axis with both fighters above the tier.
                    for _ in range(100 if far_end else 48):
                        radius = endpoint_radius(last_xyz)
                        if radius >= target_radius or (radius >= args.endpoint_radius and
                                                       min(p[1] for p in last_xyz) < .25):
                            break
                        if (min(p[1] for p in last_xyz) < (-.45 if far_end else .20) or
                                (far_end and max(abs(p[0]) for p in last_xyz) > 2.5)):
                            command(photo=True)
                            raise RuntimeError("Endpoint approach encountered a low edge or sideways drift before qualifying")
                        pulse = 400 if far_end and radius < target_radius - 1.0 else 220
                        command(endpoint_outward, p2=endpoint_outward, hold=pulse, delay=pulse / 1000 + .09)
                        last_xyz = checked_endpoint_position()
                    if endpoint_radius(last_xyz) < args.endpoint_radius:
                        raise RuntimeError("Could not reach the requested absolute endpoint radius; no timing measured")
                center = midpoint(last_xyz)
                radius = endpoint_radius(last_xyz)
                endpoint_axis = ((0.,float(goal_sign)) if args.endpoint_closed_loop
                                 else (center[0] / radius, center[1] / radius))
                if endpoint_started_at_spawn or args.endpoint_closed_loop:
                    # Initial screen-right world direction is approximately
                    # the P1->P2 vector; estimate the outward tap for later drift.
                    dx = last_xyz[1][0] - last_xyz[0][0]
                    dz = last_xyz[1][2] - last_xyz[0][2]
                    endpoint_outward = 8 if dx * endpoint_axis[0] + dz * endpoint_axis[1] >= 0 else 4
                endpoint_radii.append(radius)
                if not endpoint_ok(last_xyz):
                    raise RuntimeError("Could not verify endpoint zone; no timing measured")
                print(f"Endpoint verified: midpoint=({center[0]:.2f}, {center[1]:.2f}) "
                      f"absolute radius={radius:.2f}, "
                      f"{'natural endpoint spawn' if endpoint_started_at_spawn else 'walked from center'}; "
                      f"setup {time.monotonic() - endpoint_setup_started:.1f}s excluded", flush=True)
            phase_start = log.stat().st_size
            print("Combat phase started" + (" (endpoint-only)" if endpoint_mode else ""), flush=True)
            start_wall = time.monotonic()
            last_valid_wall = start_wall
            last_valid_offset = log.stat().st_size
            deadline = start_wall + args.seconds
            attacks = ((0x0804, 0x4000, 0x0808, 0x8000, 0x0804, 0x1000)
                       if args.teleports else (0x4008, 0x4000, 0x8000, 0x2004, 0x4000, 0x1000))
            if args.stage.startswith("kyoto"):
                # Neutral short attacks and guard: avoid deliberately pushing
                # the opponent off the bridge with repeated directional throws.
                attacks = (0x4000, 0x4000, 0x8000, 0x2000, 0x4000, 0x1000)
            if watch_mode:
                print(f"Watch {'Tag' if args.watch_tag else 'Single'} combat: CPU vs CPU, no gameplay input", flush=True)
            elif tag_mode:
                # Tag drill: neutral holds, punch and kick only. In particular
                # never inject A (which can tag), or a tag-related chord.
                attacks = (0x4000, 0x8000, 0x4000, 0x2000, 0x8000, 0x4000)
                print("CPU Tag combat drill: guard, punch, kick; no voluntary Tag input", flush=True)
            # Retail Type A: X=Free/Hold (guard), Y=punch, B=kick, LT=P+K.
            # Keep the original guard drill byte-for-byte repeatable for A/B.
            guard, punch, kick = 0x4000, 0x8000, 0x2000
            left, right, lt = 4, 8, 0x0800
            dual_guard = ((guard, guard), (punch, guard), (guard, guard),
                          (guard, guard), (guard, punch), (guard, guard))
            # Close the initial gap with short simultaneous inward steps. No
            # repeated long walks or throws: avoid pushing a fighter off Kyoto.
            dual_approach = [(right, left, 240, .31)] * 4
            dual_exchange = [
                (punch, guard, 140, .32),
                (punch, guard, 140, .32),
                (guard, punch, 140, .36),
                (guard, punch, 140, .36),
                (kick, guard, 160, .46),
                (guard, kick, 160, .46),
                # Let a few neutral strikes connect to exercise real hit effects.
                (punch, 0, 120, .38),
                (guard, guard, 220, .35),
                (0, punch, 120, .38),
                (guard, guard, 220, .35),
                (right, left, 160, .24),
                (punch, punch, 140, .42),
                (guard, guard, 220, .35),
            ]
            if args.teleports:
                # User's Alpha trigger: L2 + left/right. Alternate directions
                # and mirror pads so neither is deliberately marched to an edge.
                dual_exchange.extend([
                    (lt | right, lt | left, 160, .60),
                    (guard, guard, 220, .35),
                    (lt | left, lt | right, 160, .60),
                    (guard, guard, 220, .35),
                ])
            dual_exchange.extend([
                (left, right, 160, .24),
                (right, left, 160, .24),
                (punch, guard, 140, .32),
                (guard, punch, 140, .32),
            ])
            if args.dual_pad:
                print(f"Dual-pad combat drill: {args.dual_motion} "
                      f"(teleports={args.teleports if args.dual_motion in ('active', 'sweep') else False})", flush=True)
            sweep_axis = None
            sweep_side = 1
            sweep_walks = 0
            sweep_fights = 0
            sweep_leg_start = None
            sweep_stage = "walk"
            sweep_floor = min(p[1] for p in last_xyz) if last_xyz else 0.0
            sweep_half_gap = distance((last_xyz[0][0], last_xyz[0][2]),
                                      (last_xyz[1][0], last_xyz[1][2])) / 2 if last_xyz else 0.0
            sweep_exchange = [(punch, guard), (guard, punch), (kick, guard), (guard, kick),
                              (punch, guard), (guard, guard), (guard, punch), (guard, guard)]
            if args.dual_pad and args.dual_motion == "sweep":
                print(f"Sweep starting midpoint x,z={origin}; target radius={args.sweep_radius:g}", flush=True)
            endpoint_exchange = [(punch, guard), (punch, guard), (guard, punch), (guard, punch),
                                 (kick, guard), (guard, kick), (guard, guard),
                                 (punch, guard), (guard, punch), (guard, guard)]
            endpoint_previous_correction = None
            attack_step = 0
            recovered = False
            next_stage_check = time.monotonic() + (1 if strict_active else 5)
            while time.monotonic() < deadline:
                if time.monotonic() >= next_stage_check:
                    selected, cursor, exit_reason, active = stage_status()
                    if active != stage_id:
                        stop_reason = f"Stage changed to {active:#x}"
                        print(stop_reason, flush=True)
                        break
                    if args.dual_pad:
                        if dual_match() != (16, 16, 1, 1, 255, 0):
                            stop_reason = "Human/human Alpha mirror or no-limit match ended"
                            print(stop_reason, flush=True)
                            break
                        pos = fight_position()
                        if not pos or pos[0] != 2:
                            stop_reason = "Active two-human fight ended (KO/replay/menu)"
                            print(stop_reason, flush=True)
                            break
                    if strict_active:
                        pos = fight_position()
                        if not pos or pos[0] != 2:
                            stop_reason = "Active fight ended (KO/replay/menu)"
                            print(stop_reason, flush=True)
                            break
                        if strict_upper and min(pos[1:]) <= -1.0:
                            stop_reason = "Fighter dropped below upper Kyoto area"
                            print(stop_reason, flush=True)
                            break
                    if args.watch_single and not watch_single_ok(single_fight_status(), watch_mode_status()):
                        stop_reason = f"Watch Single fixture became invalid: {single_fight_status()}, mode={watch_mode_status()}"
                        print(stop_reason, flush=True)
                        break
                    if tag_mode:
                        tag = tag_fight_status()
                        if not tag_fight_ok(tag, expected_tag, watch=args.watch_tag, mode=watch_mode_status()):
                            stop_reason = f"{'Watch Tag' if args.watch_tag else 'CPU Tag'} active roster/mode became invalid: {tag}, mode={watch_mode_status()}"
                            print(stop_reason, flush=True)
                            break
                        # Report genuine tag transitions or stale inactive-row
                        # changes, without equating a live bookkeeping change
                        # to an ended match. Active membership remains strict.
                        stale_mates = (sorted((tag[0], tag[2])) != sorted(expected_tag[:2]) or
                                       sorted((tag[1], tag[3])) != sorted(expected_tag[2:]))
                        if tag[:2] != last_tag_pair or stale_mates != last_tag_mates_stale:
                            print(f"CPU Tag transition: active={tag[:2]}, reported mates={tag[2:4]}, "
                                  f"inactive telemetry {'stale (using committed roster)' if stale_mates else 'consistent'}",
                                  flush=True)
                            last_tag_pair = tag[:2]
                            last_tag_mates_stale = stale_mates
                        tag_samples += 1
                        tag_alpha_samples += int(tag[:2] == (16, 16))
                    latest_xyz = fight_xyz()
                    if latest_xyz:
                        last_xyz = latest_xyz
                    elif args.dual_pad and args.dual_motion in ("sweep", "endpoint"):
                        stop_reason = "Sweep/endpoint lost current fighter XYZ telemetry"
                        print(stop_reason, flush=True)
                        break
                    if endpoint_mode:
                        if not endpoint_ok(last_xyz):
                            stop_reason = ("Endpoint left qualifying zone: "
                                           f"midpoint={midpoint(last_xyz)} radius={endpoint_radius(last_xyz):.2f}")
                            print(stop_reason, flush=True)
                            break
                        endpoint_radii.append(endpoint_radius(last_xyz))
                    last_valid_wall = time.monotonic()
                    last_valid_offset = log.stat().st_size
                    next_stage_check = time.monotonic() + (1 if strict_active else 5)
                if game.poll() is not None:
                    raise RuntimeError("game exited during combat")
                if (args.stop_on_cliff or args.recover_windowed) and not recovered and seq % 6 == 0:
                    recent = re.findall(r"MetalFrameStats swap#\d+: ([\d.]+) fps, [\d.]+ commits/frame, (\d+) draws/frame",
                                        log.read_bytes()[phase_start:].decode(errors="replace"))
                    if strict_active:
                        # The first aggregate can contain unmeasured setup or
                        # intro frames; don't let it trigger a false cliff.
                        recent = recent[1:]
                    if len(recent) >= 2 and all(float(fps) < 30 and int(draws) >= 1200 for fps, draws in recent[-2:]):
                        if args.recover_windowed:
                            print("Collapse reproduced, switching to windowed in-process", flush=True)
                            command(photo=2, delay=2)
                            recovered = True
                            deadline = max(deadline, time.monotonic() + 25)
                        else:
                            stop_reason = "FPS collapse reproduced"
                            print(stop_reason, flush=True)
                            break
                if watch_mode:
                    # Buttons remain released after the stage-confirm pulse.
                    # Periodic action4 commands read telemetry only; no
                    # camera, fight, or tag inputs perturb the two CPUs.
                    time.sleep(.32)
                elif args.dual_pad:
                    if args.dual_motion == "guard":
                        p1, p2 = dual_guard[attack_step % len(dual_guard)]
                        hold, delay = 280, .36
                    elif endpoint_mode:
                        # End-only active exchanges. No teleports (they can
                        # jump both fighters to center) or throws. Correct a
                        # small inward drift *before* it crosses the threshold;
                        # crossing the threshold invalidates the continuous run.
                        radius = endpoint_radius(last_xyz)
                        if endpoint_previous_correction is not None:
                            if radius < endpoint_previous_correction - .025:
                                endpoint_outward = 4 if endpoint_outward == 8 else 8
                            endpoint_previous_correction = None
                        if (args.endpoint_closed_loop and
                                (radius < args.endpoint_radius+1.05 or
                                 min(p[2]*endpoint_axis[1] for p in last_xyz) < args.endpoint_radius*.85+.80) and
                                min(p[1] for p in last_xyz)>-.45):
                            # Correct earlier than the continuous threshold,
                            # even on the actual flat end (Y≈0). Compute the
                            # current pad axis, not the stale setup heading.
                            # Do not risk directing either fighter into a
                            # lateral rail, or use uncalibrated vertical input
                            # from a natural spawn. Abort by the ordinary gate
                            # rather than take an unsafe corrective step.
                            dx=last_xyz[1][0]-last_xyz[0][0]
                            dz=last_xyz[1][2]-last_xyz[0][2]
                            length=math.hypot(dx,dz)
                            choices=[]
                            if length>=.25:
                                rx,rz=dx/length,dz/length
                                dirs={8:(rx,rz),4:(-rx,-rz)}
                                if not endpoint_started_at_spawn:
                                    dirs.update({1:(-rz*endpoint_vertical_sign,rx*endpoint_vertical_sign),
                                                 2:(rz*endpoint_vertical_sign,-rx*endpoint_vertical_sign)})
                                for key,(sx,sz) in dirs.items():
                                    if sz*endpoint_axis[1] <= .25:
                                        continue
                                    predicted=max(abs(f[0]+.15*sx) for f in last_xyz)
                                    if not endpoint_started_at_spawn and predicted>2.25:
                                        continue
                                    choices.append((sz*endpoint_axis[1]-.30*predicted,key))
                            if not choices:
                                p1=p2=guard
                                hold,delay=120,.23
                            else:
                                p1=p2=max(choices)[1]
                                hold,delay=100,.23
                        elif (not args.endpoint_closed_loop and radius < args.endpoint_radius + .22 and
                                min(p[1] for p in last_xyz) > .25):
                            p1 = p2 = endpoint_outward
                            hold, delay = 100, .23
                            endpoint_previous_correction = radius
                        elif (endpoint_started_at_spawn and attack_step < 4 and
                                min(p[1] for p in last_xyz) > .20):
                            # Symmetric short close-in steps at a natural spawn.
                            p1, p2, hold, delay = right, left, 180, .27
                        else:
                            p1, p2 = endpoint_exchange[attack_step % len(endpoint_exchange)]
                            hold, delay = 300, .36
                            if p1 == guard and p2 == guard:
                                hold = 240
                    elif attack_step < len(dual_approach):
                        p1, p2, hold, delay = dual_approach[attack_step]
                    elif args.dual_motion == "sweep":
                        # Same screen-direction inputs move both humans rather
                        # than repeatedly hitting one toward the railing. Learn
                        # the actual world-axis from observed midpoint motion.
                        center = midpoint(last_xyz)
                        if sweep_leg_start is None:
                            sweep_leg_start = center
                        if sweep_axis is None and sweep_walks:
                            dx, dz = center[0] - sweep_leg_start[0], center[1] - sweep_leg_start[1]
                            length = math.hypot(dx, dz)
                            if length >= 0.20:
                                sweep_axis = (sweep_side * dx / length, sweep_side * dz / length)
                        projection = ((center[0] - origin[0]) * sweep_axis[0] +
                                      (center[1] - origin[1]) * sweep_axis[1]) if sweep_axis else 0.0
                        away = max(distance((x, z), origin) for x, _, z in last_xyz)
                        near_boundary = away >= args.sweep_radius + sweep_half_gap + .55
                        # A fighter airborne or below the upper floor is not
                        # deliberately steered farther. The strict tier/KO
                        # gates above still invalidate any actual lower-area run.
                        on_floor = all(abs(y - sweep_floor) <= .25 for _, y, _ in last_xyz)
                        reached = (sweep_axis is not None and
                                   projection * sweep_side >= args.sweep_radius)
                        if sweep_stage == "walk" and (reached or sweep_walks >= 18 or
                                (near_boundary and (sweep_axis is None or projection * sweep_side >= 0))):
                            sweep_stage = "fight"
                            sweep_fights = 0
                            print(f"Sweep end side={sweep_side:+d} midpoint=({center[0]:.2f}, {center[1]:.2f}) "
                                  f"axis displacement={projection:.2f} radius={away:.2f} "
                                  f"walk pulses={sweep_walks}; local exchanges", flush=True)
                        if not on_floor:
                            # Don't push a fighter still landing or hit-stunned.
                            p1 = p2 = guard
                            hold, delay = 240, .31
                        elif sweep_stage == "walk":
                            p1 = p2 = right if sweep_side > 0 else left
                            hold, delay = 220, .29
                            sweep_walks += 1
                        else:
                            p1, p2 = sweep_exchange[sweep_fights % len(sweep_exchange)]
                            hold, delay = 300, .36
                            # Teleports exercise Alpha effects, but only away
                            # from the measured outer bound and between attacks.
                            if (args.teleports and sweep_fights in (6, 12) and
                                    distance(center, origin) < args.sweep_radius * .8 and not near_boundary):
                                p1, p2 = (lt | right, lt | left) if sweep_fights == 6 else (lt | left, lt | right)
                                hold, delay = 160, .60
                            sweep_fights += 1
                            if sweep_fights >= 13:
                                sweep_side = -sweep_side
                                sweep_stage = "walk"
                                sweep_walks = 0
                                sweep_leg_start = center
                        # Verify every sweep pulse before choosing the next:
                        # faster position checks while moving, including landings.
                        next_stage_check = time.monotonic()
                    else:
                        exchange_step = attack_step - len(dual_approach)
                        p1, p2, hold, delay = dual_exchange[exchange_step % len(dual_exchange)]
                        # Keep the deliberately active drill alive long enough
                        # to exercise sustained GPU load. Every other cycle,
                        # block the unguarded trade; retain movement, kicks,
                        # punch animations and both directional teleports.
                        if args.seconds >= 60 and (exchange_step // len(dual_exchange)) % 2:
                            if p1 in (punch,kick) and p2 in (0,punch,kick):
                                p2 = guard
                            elif p2 in (punch,kick) and p1 == 0:
                                p1 = guard
                        if (p1 == guard and p2 in (punch,kick)) or (p2 == guard and p1 in (punch,kick)):
                            hold = max(hold, int(delay * 1000))
                    command(p1, p2=p2, hold=hold, delay=delay)
                    if args.dual_motion in ("sweep", "endpoint"):
                        next_stage_check = time.monotonic()
                    attack_step += 1
                else:
                    # Don't let periodic telemetry commands perturb the Tag
                    # input cycle; its actions should be reproducible.
                    command(attacks[(attack_step if tag_mode else seq) % len(attacks)], hold=120, delay=.32)
                    if tag_mode:
                        attack_step += 1
            valid_seconds = time.monotonic() - start_wall
            if strict_active and not stop_reason:
                # Verify the final pulse before accepting a continuous active
                # sample. Nassau has the same phase/mirror gate but no Kyoto Y limit.
                _, _, _, active = stage_status()
                final_pos = fight_position()
                final_xyz = fight_xyz()
                if (active != stage_id or not final_pos or final_pos[0] != 2 or
                        (args.dual_pad and dual_match() != (16, 16, 1, 1, 255, 0)) or
                        (tag_mode and not tag_fight_ok(tag_fight_status(), expected_tag, watch=args.watch_tag, mode=watch_mode_status())) or
                        (args.watch_single and not watch_single_ok(single_fight_status(), watch_mode_status())) or
                        (strict_upper and min(final_pos[1:]) <= -1.0) or
                        (endpoint_mode and not endpoint_ok(final_xyz))):
                    stop_reason = "Final checkpoint failed stage/fight/height/endpoint validation"
                    print(stop_reason, flush=True)
                elif endpoint_mode:
                    endpoint_radii.append(endpoint_radius(final_xyz))
            if strict_active and stop_reason:
                # A failed match/position check only proves continuity up to
                # the previous successful checkpoint, not its failure's time.
                valid_seconds = max(0.0, last_valid_wall - start_wall)
            phase_end = last_valid_offset if watch_mode and stop_reason else log.stat().st_size
            command(photo=True)
        finally:
            if game.poll() is None:
                game.terminate()
                try:
                    game.wait(timeout=10)
                except subprocess.TimeoutExpired:
                    game.kill()
                    game.wait()
    complete_log = log.read_bytes()
    shutdown_log = complete_log[phase_end:].decode(errors="replace") if phase_end is not None else ""
    shutdown_fault = (game.returncode not in (0, -15) or "Metal FATAL:" in shutdown_log or "[ERROR] dead_or_alive_4 crashed" in shutdown_log)
    print(f"After measurement: process exit={game.returncode}, clean shutdown: {not shutdown_fault}", flush=True)
    combat = complete_log[phase_start:phase_end].decode(errors="replace")
    all_points = [(float(fps), int(draws)) for fps, draws in re.findall(
        r"MetalFrameStats swap#\d+: ([\d.]+) fps, [\d.]+ commits/frame, (\d+) draws/frame", combat)]
    # Associate the measured FPS windows with the actual fighter checkpoints
    # that occurred within them. These are sampled positions, not per-draw
    # coordinates, and do not invent locations for unobserved windows.
    location_windows = []
    window_positions = []
    for line in combat.splitlines():
        position = re.search(xyz_pattern, line)
        if position and int(position[2]) == 2:
            pair = xyz_from_match(position)
            if pair:
                window_positions.append(pair)
        fps_match = re.search(r"MetalFrameStats swap#(\d+): ([\d.]+) fps, [\d.]+ commits/frame, (\d+) draws/frame", line)
        if fps_match:
            location_windows.append((*map(float, fps_match.groups()), window_positions))
            window_positions = []
    if strict_active:
        location_windows = location_windows[1:-1] if stop_reason else location_windows[1:]
    location_groups = {"near": [], "mid": [], "far": []}
    for swap, fps, draws, poses in location_windows:
        if not poses:
            continue
        flat = [p for pair in poses for p in pair]
        radii = [distance(midpoint(pair), origin) for pair in poses] if origin else []
        print(f"Location window swap#{int(swap)} {fps:.1f} FPS, {int(draws)} draws; "
              f"fighter x=[{min(p[0] for p in flat):.2f},{max(p[0] for p in flat):.2f}] "
              f"z=[{min(p[2] for p in flat):.2f},{max(p[2] for p in flat):.2f}]"
              + (f" absolute midpoint radius=[{min(endpoint_radius(p) for p in poses):.2f},"
                 f"{max(endpoint_radius(p) for p in poses):.2f}]" if endpoint_mode else
                 f" midpoint travel=[{min(radii):.2f},{max(radii):.2f}]" if radii else ""), flush=True)
        if radii and not endpoint_mode:
            radius = statistics.median(radii)
            zone = "near" if radius < args.sweep_radius / 3 else "far" if radius >= args.sweep_radius * .75 else "mid"
            location_groups[zone].append(fps)
    for zone, group in location_groups.items():
        if group:
            print(f"Location {zone}: {len(group)} windows, median {statistics.median(group):.1f}, "
                  f"minimum {min(group):.1f} FPS (relative to initial midpoint)", flush=True)
    if strict_active:
        # The first aggregate may straddle the verified active/end boundary.
        # A final failing checkpoint may fall within the last aggregate.
        all_points = all_points[1:-1] if stop_reason else all_points[1:]
        label = "Endpoint-only active" if endpoint_mode else "Upper-area active" if strict_upper else "Active fight"
        print(f"{label} test: {valid_seconds:.1f}s of {args.seconds}s requested; "
              f"{stop_reason or 'completed'}", flush=True)
        if tag_mode:
            print(f"{'Watch Tag' if args.watch_tag else 'CPU Tag'} roster {expected_tag}; {tag_alpha_samples}/{tag_samples} active checkpoints "
                  "had both Alphas on field (legitimate tag transitions allowed)", flush=True)
        if endpoint_mode:
            print(f"Continuous endpoint checkpoints: {len(endpoint_radii)}, absolute midpoint radius "
                  f"{min(endpoint_radii):.2f}–{max(endpoint_radii):.2f} "
                  f"(required >= {args.endpoint_radius:g}); setup/middle windows excluded", flush=True)
        if all_points:
            whole = [fps for fps, _ in all_points]
            zone = "endpoint" if endpoint_mode else "upper" if strict_upper else "active"
            print(f"All {zone} combat windows: {len(whole)}, median {statistics.median(whole):.1f}, "
                  f"minimum {min(whole):.1f} FPS; strict 60 FPS pass: "
                  f"{not stop_reason and valid_seconds >= args.seconds and min(whole) >= 59.0}", flush=True)
        else:
            print("No wholly active combat windows; strict 60 FPS pass: False", flush=True)
    points = [point for point in all_points if point[1] >= 1200]
    if points:
        fps = [p[0] for p in points]
        print(f"Heavy combat windows: {len(fps)}, median {statistics.median(fps):.1f} FPS, "
              f"minimum {min(fps):.1f} FPS, <30 FPS: {sum(x < 30 for x in fps)}", flush=True)
    else:
        print("No heavy combat samples; check screenshots and log.", flush=True)


if __name__ == "__main__":
    main()
