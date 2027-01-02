#!/usr/bin/env python3
"""Fail-closed renderer A/B parity on fixed NP record/replay inputs.

Capture baseline RECORD, baseline REPLAY and candidate REPLAY of the SAME
recording, pristine save and launcher/config. Compare NP state digests, actual
guest draw CSV rows and exact unpadded post-gamma/FXAA mailbox bytes at explicit
zero-based Metal swap IDs. Capture is intentionally NOT an FPS benchmark.
No game is started by compare/preview; see tools/macos_render_parity.md.
"""
from __future__ import annotations

import argparse
import csv
from dataclasses import dataclass
import hashlib
import json
import os
from pathlib import Path
import re
import shutil
import subprocess
import sys

ROOT = Path(__file__).resolve().parents[1]
HASH_RE = re.compile(r"MetalGuestHash swap=(\d+) size=(\d+)x(\d+) fmt=(\d+) hash=([0-9A-Fa-f]{16})\s*$")
DUMP_RE = re.compile(r"MetalGuestDump swap=(\d+) bytes=(\d+)\s*$")
DRAW_FIELDS = ("draw", "primitive", "index_count", "fmt0", "fmt1", "mask0",
               "mask1", "depth_en", "depth_wr", "depth_cmp", "const_crc",
               "swap", "blend0", "scissor_tl", "scissor_br")
HEX_FIELDS = frozenset(("const_crc", "blend0", "scissor_tl", "scissor_br"))
# MTL RGBA8/BGRA8, linear or sRGB (4 stored bytes, existing guest hash formats).
RGBA_FORMATS = {70, 71}
BGRA_FORMATS = {80, 81}
MAX_RAW_BYTES = 256 * 1024 * 1024
MAX_CAPTURES = 12
CHUNK = 1024 * 1024


class InvalidCapture(ValueError):
    pass


@dataclass(frozen=True)
class Mailbox:
    width: int
    height: int
    format: int
    fnv: str

    @property
    def size(self):
        return self.width * self.height * 4


def parse_swaps(value):
    if not re.fullmatch(r"\d+(,\d+)*", value):
        raise argparse.ArgumentTypeError("use comma-separated decimal swap IDs")
    swaps = tuple(map(int, value.split(",")))
    if len(set(swaps)) != len(swaps) or not 1 <= len(swaps) <= MAX_CAPTURES or any(x > 0xFFFFFFFF for x in swaps):
        raise argparse.ArgumentTypeError("use 1–12 unique uint32 swap IDs")
    return tuple(sorted(swaps))


def file_sha(path):
    h = hashlib.sha256()
    with path.open("rb") as stream:
        for block in iter(lambda: stream.read(CHUNK), b""):
            h.update(block)
    return h.hexdigest()


def tree_sha(path):
    # Canonical relative names and content hashes; never follow a mutable
    # symlink in a snapshot and never rely on timestamps.
    h = hashlib.sha256()
    for p in sorted(path.rglob("*")):
        if p.is_symlink():
            raise InvalidCapture(f"Unexpected symlink in snapshot {p}")
        if p.is_file():
            name = p.relative_to(path).as_posix().encode()
            h.update(len(name).to_bytes(4, "big"))
            h.update(name)
            h.update(bytes.fromhex(file_sha(p)))
    return h.hexdigest()


def read_mailboxes(log, swaps):
    found, written = {}, {}
    required = set(swaps)
    with log.open(encoding="utf-8", errors="replace") as stream:
        for line in stream:
            # Any explicit selected readback/dump failure invalidates that
            # capture even if a later line falsely appears successful.
            failure = re.search(r"MetalGuest(?:Hash|Dump) swap=(\d+): FAILED", line)
            if failure and int(failure[1]) in required:
                raise InvalidCapture(line.strip())
            if m := HASH_RE.search(line):
                swap, width, height, fmt = map(int, m.groups()[:4])
                if swap in required:
                    if swap in found:
                        raise InvalidCapture(f"Duplicate hash for swap {swap}")
                    if width <= 0 or height <= 0 or fmt not in RGBA_FORMATS | BGRA_FORMATS:
                        raise InvalidCapture(f"Unexpected mailbox format or extent at swap {swap}")
                    found[swap] = Mailbox(width, height, fmt, m[5].upper())
            if m := DUMP_RE.search(line):
                swap, size = map(int, m.groups())
                if swap in required:
                    if swap in written:
                        raise InvalidCapture(f"Duplicate dump for swap {swap}")
                    written[swap] = size
    if set(found) != required or set(written) != required:
        raise InvalidCapture(f"Missing selected output: hashes={sorted(required-set(found))}, dumps={sorted(required-set(written))}")
    if sum(m.size for m in found.values()) > MAX_RAW_BYTES:
        raise InvalidCapture("Capture exceeds bounded raw byte budget")
    for swap, mailbox in found.items():
        if written[swap] != mailbox.size:
            raise InvalidCapture(f"Incorrect recorded raw byte count at swap {swap}")
    return found


def read_draws(path, swaps):
    """Per-swap ordered guest draw signatures, ignoring only global draw ID."""
    result = {swap: [] for swap in swaps}
    previous_swap = -1
    last_draw = -1
    with path.open(newline="", encoding="ascii") as stream:
        reader = csv.reader(stream)
        if tuple(next(reader, [])) != DRAW_FIELDS:
            raise InvalidCapture(f"Draw CSV columns differ: {path}")
        for line, row in enumerate(reader, 2):
            if len(row) != len(DRAW_FIELDS):
                raise InvalidCapture(f"Malformed/truncated draw CSV at line {line}: {path}")
            try:
                values = tuple(int(v, 16 if k in HEX_FIELDS else 10) for k, v in zip(DRAW_FIELDS, row))
            except ValueError as error:
                raise InvalidCapture(f"Bad draw value at line {line}: {path}") from error
            draw, swap = values[0], values[11]
            if any(v < 0 for v in values) or draw != last_draw + 1 or swap < previous_swap:
                raise InvalidCapture(f"Non-contiguous draws or non-monotonic swaps at line {line}: {path}")
            last_draw, previous_swap = draw, swap
            if swap in result:
                result[swap].append(values[1:11] + values[12:])
            # Successful mailbox capture proves the selected frame's draw
            # rows were flushed. Do not scan later millions of irrelevant rows.
            elif swap > max(swaps):
                break
    if any(not rows for rows in result.values()):
        raise InvalidCapture(f"Missing/empty selected draw groups: {[k for k,v in result.items() if not v]}")
    return result


def snapshot_files(folder, swaps):
    """Validate actual raw lengths/log and return exact content identities."""
    boxes = read_mailboxes(folder / "run/game.log", swaps)
    identities = {}
    for swap, box in boxes.items():
        p = folder / "raw" / f"swap-{swap}.raw"
        if not p.is_file() or p.stat().st_size != box.size:
            raise InvalidCapture(f"Missing/truncated raw frame {p}")
        identities[str(swap)] = file_sha(p)
    draws = read_draws(folder / "draw.metal.entries", swaps)
    return boxes, draws, identities


def load_capture(folder):
    meta = json.loads((folder / "manifest.json").read_text())
    if meta.get("version") != 1 or not meta.get("complete"):
        raise InvalidCapture(f"Capture did not complete: {folder}")
    if tuple(meta.get("swaps", ())) != parse_swaps(",".join(map(str, meta.get("swaps", ())))):
        raise InvalidCapture(f"Invalid selected swap manifest: {folder}")
    if "status ok\n" not in (folder / "run/out/run_result.txt").read_text():
        raise InvalidCapture(f"NP runner did not finish successfully: {folder}")
    # Reject every metadata bypass other than a different application/SDK
    # build ID; the strict digest comparison is still mandatory.
    for line in (folder / "run/out/np_log.txt").read_text().splitlines():
        if "replaying anyway (DOA4_NP_ALLOW_MISMATCH=1):" in line:
            why = line.split("replaying anyway (DOA4_NP_ALLOW_MISMATCH=1):", 1)[1].strip()
            if not meta.get("allow_build_mismatch") or not re.fullmatch(r"build [0-9a-fA-F]{16} vs [0-9a-fA-F]{16}", why):
                raise InvalidCapture(f"Unpermitted replay mismatch: {why}")
    boxes, draws, identities = snapshot_files(folder, meta["swaps"])
    if identities != meta["raw_sha256"]:
        raise InvalidCapture(f"Raw image changed since capture: {folder}")
    return meta, boxes, draws


def validate_pairing(a, b, *, repeat):
    for key in ("swaps", "save_sha256", "config_sha256", "launcher_sha256", "game_data", "xex_sha256",
                "recording_sha256", "settings", "script_sha256"):
        if a[key] != b[key]:
            raise InvalidCapture(f"Input provenance differs: {key}")
    if a["mode"] != "record" or b["mode"] != "replay":
        raise InvalidCapture("Expected a baseline recording and two replays of it")
    if repeat and (a["binary_sha256"] != b["binary_sha256"] or a["renderer_env"] != b["renderer_env"] or
                   b.get("allow_build_mismatch")):
        raise InvalidCapture("Baseline repeat must use identical build and renderer settings")


def compare_bytes(a, b):
    # Actual byte comparison, not a perceptual tolerance or merely a hash.
    mismatch_count, max_delta, first = 0, 0, None
    offset = 0
    with a.open("rb") as left, b.open("rb") as right:
        while True:
            x, y = left.read(CHUNK), right.read(CHUNK)
            if len(x) != len(y):
                raise InvalidCapture("Raw byte lengths differ")
            if not x:
                break
            if x != y:
                for i, (u, v) in enumerate(zip(x, y)):
                    if u != v:
                        mismatch_count += 1
                        max_delta = max(max_delta, abs(u - v))
                        if first is None:
                            first = offset + i
            offset += len(x)
    return mismatch_count, max_delta, first


def compare_frames(a_folder, b_folder, a, b, *, repeat):
    ma, boxes_a, draws_a = a
    mb, boxes_b, draws_b = b
    validate_pairing(ma, mb, repeat=repeat)
    # Use the project's full strict validator (all compared digest regions,
    # sweeps and determinism counters; no --allow-unchecked shortcuts).
    judged = subprocess.run([sys.executable, str(ROOT / "tools/np_compare.py"),
                             str(a_folder / "run"), str(b_folder / "run")],
                            check=False).returncode
    if judged != 0:
        raise InvalidCapture(f"NP guest state diverged (np_compare exit {judged}); this is not matched-input image parity")
    mismatches = 0
    for swap in ma["swaps"]:
        u, v = draws_a[swap], draws_b[swap]
        if u != v:
            first = next((i for i, (x,y) in enumerate(zip(u,v)) if x != y), min(len(u), len(v)))
            raise InvalidCapture(f"Swap {swap}: guest draw signature differs at local draw {first} ({len(u)} vs {len(v)}); input divergence")
        m, n = boxes_a[swap], boxes_b[swap]
        if (m.width, m.height, m.format) != (n.width, n.height, n.format):
            raise InvalidCapture(f"Swap {swap}: mailbox dimensions/format differ ({m} vs {n})")
        p = a_folder / "raw" / f"swap-{swap}.raw"
        q = b_folder / "raw" / f"swap-{swap}.raw"
        count, delta, first = compare_bytes(p, q)
        if count:
            pixel, channel = divmod(first, 4)
            print(f"Swap {swap}: {len(u)} matching guest draws; {count} differing bytes, max channel delta={delta}; "
                  f"first pixel=({pixel % m.width},{pixel // m.width}) stored channel={channel}", flush=True)
            mismatches += 1
        elif m.fnv != n.fnv:
            raise InvalidCapture(f"Swap {swap}: byte-equal dumps but inconsistent hash diagnostics")
        else:
            print(f"Swap {swap}: {len(u)} ordered guest draws; {m.width}x{m.height} fmt={m.format}; "
                  f"all {m.size} mailbox bytes identical ({m.fnv})", flush=True)
    return mismatches


def write_json(path, value):
    path.write_text(json.dumps(value, indent=2, sort_keys=True) + "\n")


def renderer_env(values):
    result = {}
    for value in values:
        key, sep, val = value.partition("=")
        if (not sep or not re.fullmatch(r"(XE_METAL_[A-Z0-9_]+|DOA4_MAC_(?:4K|TAG)_PERF)", key) or
                key in {"XE_METAL_GUEST_HASH_SWAPS", "XE_METAL_GUEST_DUMP_DIR", "XE_METAL_WATER_PREVIEW",
                        "XE_METAL_PRESENT_METALFX"} or
                val not in ("0", "1")):
            raise InvalidCapture(f"Renderer override must be an explicit XE_METAL_*/profile 0 or 1 flag: {key}")
        result[key] = val
    return result


def snapshot_save(source, dest):
    # No online identity/logs, backup copies, or shader caches. Symlinks
    # rejected before clone so no outside path can get into the fixture.
    ignore_names = {"online", "doa4_save_backups", "cache", ".DS_Store"}
    def ignore(path, names):
        for name in names:
            if name not in ignore_names and (Path(path) / name).is_symlink():
                raise InvalidCapture(f"Symlink in save fixture: {Path(path) / name}")
        return set(names) & ignore_names
    shutil.copytree(source, dest, ignore=ignore)


def capture(args):
    out = args.out.resolve()
    binary = args.exe.resolve()
    if not binary.is_file() or binary.name != "dead_or_alive_4":
        raise InvalidCapture("--exe must name the desired Mac build's dead_or_alive_4")
    overrides = renderer_env(args.renderer_env)
    baseline = args.baseline.resolve() if args.baseline else None
    if baseline:
        meta0, _, _ = load_capture(baseline)
        if meta0["mode"] != "record":
            raise InvalidCapture("--baseline must point to the completed original recording")
        if (args.swaps or args.script or args.source_save or args.game or args.scale is not None or
                args.msaa is not None or args.seed is not None):
            raise InvalidCapture("Replay adopts the recorded swaps, script, save and game data; do not override")
        swaps = tuple(meta0["swaps"])
        game = Path(meta0["game_data"])
        script = baseline / "fixture.txt"
        config = baseline / "config.toml"
        launcher = baseline / "run_macos.sh"
        rec = baseline / "run/out/rec.d4r"
        if file_sha(rec) != meta0["recording_sha256"]:
            raise InvalidCapture("Baseline recording changed")
        settings = meta0["settings"]
        base_env = dict(meta0["renderer_env"])
        base_env.update(overrides)
        overrides = base_env
    else:
        if args.allow_build_mismatch:
            raise InvalidCapture("--allow-build-mismatch only applies to candidate replay")
        if not args.swaps:
            raise InvalidCapture("Specify the exact swaps to capture in record mode")
        swaps = args.swaps
        game = (args.game or ROOT / "out/game-data/DOA4").resolve()
        script = (args.script or ROOT / "tools/np_scripts/parity_alpha_tag.txt").resolve()
        config = binary.parent / "dead_or_alive_4.toml"
        launcher = ROOT / "tools/run_macos.sh"
        settings = {"scale": args.scale or 3, "msaa": True if args.msaa is None else args.msaa,
                    "seed": 123 if args.seed is None else args.seed, "sweep": 4}
        rec = None
    source_save = ((baseline / "pristine") if baseline else
                   (args.source_save or ROOT / "out/macos-user-data").resolve())
    if not source_save.is_dir() or out == source_save or source_save in out.parents:
        raise InvalidCapture("Output must not be within the source save")
    if not game.is_dir() or game in out.parents or out == game:
        raise InvalidCapture("Output must not be within game data")
    if binary.parent in out.parents or out == binary.parent:
        raise InvalidCapture("Output must not be within the input runtime")
    # All capture output, copied runtime, config, and save remain underneath
    # this new directory. Existing artifact directories are never overwritten.
    out.mkdir(parents=True, exist_ok=False)
    raw = out / "raw"
    raw.mkdir()
    runtime = out / "runtime"
    runtime.mkdir()
    for p in [binary, *sorted(binary.parent.glob("*.dylib"))]:
        shutil.copy2(p, runtime / p.name, follow_symlinks=True)
    shutil.copy2(config, runtime / "dead_or_alive_4.toml")
    shutil.copy2(config, out / "config.toml")
    shutil.copy2(launcher, out / "run_macos.sh")
    shutil.copy2(script, out / "fixture.txt")
    snapshot_save(source_save, out / "pristine")
    meta = {
        "version": 1, "complete": False, "mode": "replay" if baseline else "record", "swaps": list(swaps),
        "game_data": str(game), "xex_sha256": file_sha(game / "default.xex"),
        "script_sha256": file_sha(out / "fixture.txt"), "save_sha256": tree_sha(out / "pristine"),
        "binary_sha256": {p.name: file_sha(p) for p in runtime.iterdir() if p.name != "dead_or_alive_4.toml"},
        "config_sha256": file_sha(out / "config.toml"), "launcher_sha256": file_sha(out / "run_macos.sh"),
        "settings": settings, "renderer_env": overrides, "allow_build_mismatch": args.allow_build_mismatch,
    }
    if baseline:
        meta["recording_sha256"] = file_sha(rec)
        validate_pairing(meta0, meta, repeat=False)
        if meta["binary_sha256"] != meta0["binary_sha256"] and not args.allow_build_mismatch:
            raise InvalidCapture("Different executable/SDK; candidate replay requires --allow-build-mismatch")
    write_json(out / "manifest.json", meta)
    env = {k: v for k, v in os.environ.items() if not k.startswith(("DOA4_", "XE_METAL_", "DYLD_")) and k != "REX_TRACE"}
    env["SDL_GAMECONTROLLER_IGNORE_DEVICES_EXCEPT"] = "0x0000/0x0000"
    run_env = dict(overrides,
        DOA4_RP="off", DOA4_MAC_BUILD_DIR=str(runtime), DOA4_GAME_DATA=str(game),
        DOA4_USER_DATA=str(out / "run/ud"), REX_TRACE=str(out / "draw"),
        XE_METAL_GUEST_HASH_SWAPS=",".join(map(str, swaps)), XE_METAL_GUEST_DUMP_DIR=str(raw),
        XE_METAL_PRESENT_METALFX="0")
    if args.allow_build_mismatch:
        run_env["DOA4_NP_ALLOW_MISMATCH"] = "1"
    cmd = [sys.executable, str(ROOT / "tools/np_run.py"), meta["mode"], "run",
           "--exe", str(out / "run_macos.sh"), "--game", str(game),
           "--userdata", str(out / "pristine"), "--runs", str(out),
           "--sweep", str(settings["sweep"]), "--timeout", str(args.timeout),
           "--arg=--kernel.headless=true", "--arg=--apu.mute=true", "--arg=--doa4_update_notice=false",
           "--arg=--ui.fullscreen=false", "--arg=--ui.window_width=1280", "--arg=--ui.window_height=720",
           f"--arg=--gpu.resolution_scale_x={settings['scale']}",
           f"--arg=--gpu.resolution_scale_y={settings['scale']}",
           f"--arg=--gpu.xenos.force_1x_msaa={'false' if settings['msaa'] else 'true'}"]
    if baseline:
        cmd += ["--rec", str(rec)]
    else:
        cmd += ["--script", str(out / "fixture.txt"), "--seed", str(settings["seed"])]
    for k,v in sorted(run_env.items()):
        cmd += ["--env", f"{k}={v}"]
    print(f"Isolated {meta['mode']} capture: {out} (raw swaps {swaps}, not an FPS sample)", flush=True)
    if subprocess.run(cmd, env=env, check=False).returncode != 0:
        raise InvalidCapture("NP run failed/timed out: no deterministic parity claim; inspect run logs")
    if not baseline:
        meta["recording_sha256"] = file_sha(out / "run/out/rec.d4r")
    _, _, meta["raw_sha256"] = snapshot_files(out, swaps)
    meta["complete"] = True
    write_json(out / "manifest.json", meta)
    try:
        load_capture(out)
    except (OSError, InvalidCapture, ValueError):
        meta["complete"] = False
        write_json(out / "manifest.json", meta)
        raise
    print(f"Complete capture: {out}", flush=True)


def preview(args):
    folder = args.capture.resolve()
    _, boxes, _ = load_capture(folder)
    box = boxes[args.swap]
    source = folder / "raw" / f"swap-{args.swap}.raw"
    # Lossless RGB preview; compare still uses all stored bytes including alpha.
    with source.open("rb") as stream, args.out.open("xb") as out:
        out.write(f"P6\n{box.width} {box.height}\n255\n".encode())
        for _ in range(box.height):
            row = stream.read(box.width * 4)
            rgb = bytearray(box.width * 3)
            if box.format in RGBA_FORMATS:
                rgb[0::3], rgb[1::3], rgb[2::3] = row[0::4], row[1::4], row[2::4]
            else:
                rgb[0::3], rgb[1::3], rgb[2::3] = row[2::4], row[1::4], row[0::4]
            out.write(rgb)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    sub = parser.add_subparsers(dest="action", required=True)
    p = sub.add_parser("capture", help="record or replay to a NEW isolated capture directory")
    p.add_argument("--out", required=True, type=Path)
    p.add_argument("--exe", required=True, type=Path)
    p.add_argument("--baseline", type=Path, help="replay the completed baseline recording")
    p.add_argument("--swaps", type=parse_swaps, help="exact swap IDs (required for original record only)")
    p.add_argument("--script", type=Path)
    p.add_argument("--source-save", type=Path)
    p.add_argument("--game", type=Path)
    p.add_argument("--scale", type=int, choices=(1, 2, 3), default=None)
    p.add_argument("--msaa", action=argparse.BooleanOptionalAction, default=None)
    p.add_argument("--seed", type=int)
    p.add_argument("--renderer-env", action="append", default=[])
    p.add_argument("--allow-build-mismatch", action="store_true")
    p.add_argument("--timeout", type=int, default=900)
    p = sub.add_parser("compare", help="require reproducible baseline before comparing candidate")
    p.add_argument("--baseline", required=True, type=Path)
    p.add_argument("--repeat", required=True, type=Path)
    p.add_argument("--candidate", required=True, type=Path)
    p = sub.add_parser("preview", help="write a new PPM preview without starting a game")
    p.add_argument("--capture", required=True, type=Path)
    p.add_argument("--swap", required=True, type=int)
    p.add_argument("--out", required=True, type=Path)
    args = parser.parse_args()
    try:
        if args.action == "capture":
            capture(args)
        elif args.action == "preview":
            preview(args)
        else:
            folders = tuple(p.resolve() for p in (args.baseline, args.repeat, args.candidate))
            if len(set(folders)) != 3:
                raise InvalidCapture("Three independent capture folders are required")
            a,b,c = [load_capture(p) for p in folders]
            if compare_frames(folders[0], folders[1], a,b, repeat=True):
                raise InvalidCapture("BASELINE NOT REPRODUCIBLE: candidate cannot be judged")
            print("Baseline repeat matched exactly; comparing candidate", flush=True)
            if compare_frames(folders[0], folders[2], a,c, repeat=False):
                print("FAIL: candidate image bytes differ at matched selected swaps", flush=True)
                return 1
            print("PASS: matched NP digest, ordered guest draw signatures and exact mailbox bytes at every selected swap")
    except (OSError, ValueError, KeyError, argparse.ArgumentTypeError) as e:
        print(f"INCONCLUSIVE/INVALID: {e}", file=sys.stderr)
        return 2
    return 0


if __name__ == "__main__":
    sys.exit(main())
