#!/usr/bin/env python3
"""Shard CMake/Ninja C/C++ compilation across parallel CI jobs and merge before linking.

Usage:
  python -I tools/ci_shard_ninja.py plan  --build-dir <dir> --targets <t...> [--shards <s...>]
  python -I tools/ci_shard_ninja.py build --build-dir <dir> --shard <spec> --jobs <N> --out <tar> --targets <t...>
  python -I tools/ci_shard_ninja.py merge --build-dir <dir> --shards-dir <dir> --targets <t...>

Shard specs have the form `<group>` (equivalent to `<group>-1of1`) or `<group>-<k>of<n>`,
where `<group>` is one of:
  sdk-tp   - third-party C/C++ libraries (rexglue-sdk/thirdparty + app third-party targets)
  sdk-rex  - rexglue-sdk/src runtime libraries (bin-packed by CMake target so PCHs are never split)
  host     - dead_or_alive_4_common + dead_or_alive_4 host TUs (round-robin across shards)
  recomp   - dead_or_alive_4_recompiled TUs (round-robin across shards)

Every compile shard and the final link job MUST run the identical `cmake --preset ...`
configure command at the same workspace path so Ninja command hashes match verbatim.
During `merge`, all needed CUSTOM_COMMAND outputs (e.g. rollback_gen, glslang build_info.h)
are generated fresh first, then precompiled outputs from all shard tars are unpacked with
ordered timestamps (PCH/auxiliary < .obj/.o < wall clock), merged into `.ninja_log`, and
registered in a synthesized `.ninja_deps` v4 log so Ninja proceeds straight to linking with
zero recompilations.
"""
from __future__ import annotations

import argparse
import collections
import io
import json
import os
import re
import shutil
import struct
import subprocess
import sys
import tarfile
import time


MANIFEST_NAME = "__ci_shard_manifest__.json"
NINJA_WINDOWS_EPOCH_DELTA = 126227704000000000  # Ninja src/disk_interface.cc (FILETIME 100ns ticks)
WIN_UNIX_EPOCH_TICKS = 116444736000000000       # 1601-01-01 -> 1970-01-01 in 100ns ticks
VALID_GROUPS = ("sdk-tp", "sdk-rex", "host", "recomp")
BUILD_LINE_RE = re.compile(r"^build\s+((?:[^$:\n]|\$.)+):\s*([^\s]+)\s*(.*)$")
TARGET_DIR_RE = re.compile(r"^(.*?)CMakeFiles/([^/]+)\.dir/")


def norm_path(p: str) -> str:
    p = p.replace("${cmake_ninja_workdir}", "")
    p = p.replace("$:", ":").replace("$ ", " ")
    p = p.replace("\\", "/")
    while p.startswith("./"):
        p = p[2:]
    return p


def find_ninja(build_dir: str, explicit: str | None = None) -> str:
    if explicit:
        return explicit
    cache_path = os.path.join(build_dir, "CMakeCache.txt")
    if os.path.isfile(cache_path):
        with open(cache_path, "r", encoding="utf-8", errors="replace") as f:
            for line in f:
                if line.startswith("CMAKE_MAKE_PROGRAM:"):
                    val = line.split("=", 1)[1].strip()
                    if val and os.path.isfile(val):
                        return val
    found = shutil.which("ninja")
    if found:
        return found
    raise RuntimeError("ninja executable not found (pass --ninja or ensure ninja is on PATH)")


def parse_shard_spec(spec: str) -> tuple[str, int, int]:
    m = re.fullmatch(r"([a-z0-9-]+?)(?:-(\d+)of(\d+))?", spec)
    if not m:
        raise ValueError(f"invalid shard spec {spec!r}")
    group = m.group(1)
    if group not in VALID_GROUPS:
        raise ValueError(f"unknown shard group {group!r} (valid: {', '.join(VALID_GROUPS)})")
    idx = int(m.group(2)) if m.group(2) else 1
    total = int(m.group(3)) if m.group(3) else 1
    if total < 1 or idx < 1 or idx > total:
        raise ValueError(f"invalid shard index in {spec!r}")
    return group, idx, total


def is_pch_path(path: str) -> bool:
    low = path.lower()
    return low.endswith(".pch") or ".pch." in low or low.endswith(".gch")


def is_obj_path(path: str) -> bool:
    low = path.lower()
    return low.endswith((".obj", ".o", ".res"))


def parse_build_ninja(build_dir: str) -> tuple[list[tuple[list[str], str]], list[tuple[list[str], str]]]:
    """Return (compile_edges, custom_command_edges) as lists of (outputs, rule)."""
    ninja_file = os.path.join(build_dir, "build.ninja")
    compile_edges: list[tuple[list[str], str]] = []
    custom_edges: list[tuple[list[str], str]] = []
    with open(ninja_file, "r", encoding="utf-8", errors="replace") as f:
        lines = f.read().splitlines()
    # Join Ninja line continuations ('$' at end of line)
    joined: list[str] = []
    buf = ""
    for line in lines:
        if buf:
            buf += line.lstrip()
        else:
            buf = line
        if buf.endswith("$"):
            buf = buf[:-1]
            continue
        joined.append(buf)
        buf = ""
    if buf:
        joined.append(buf)

    for line in joined:
        if not line.startswith("build "):
            continue
        m = BUILD_LINE_RE.match(line)
        if not m:
            continue
        outs_raw, rule = m.group(1), m.group(2)
        outs = [norm_path(tok) for tok in outs_raw.split() if tok != "|"]
        outs = [o for o in outs if o]
        if not outs:
            continue
        if "COMPILER__" in rule:
            compile_edges.append((outs, rule))
        elif rule == "CUSTOM_COMMAND":
            custom_edges.append((outs, rule))
    return compile_edges, custom_edges


def query_needed_inputs(ninja: str, build_dir: str, targets: list[str]) -> set[str]:
    if not targets:
        return set()
    out = subprocess.check_output(
        [ninja, "-C", build_dir, "-t", "inputs"] + targets,
        text=True,
        errors="replace",
    )
    return {norm_path(line.strip()) for line in out.splitlines() if line.strip()}


def classify_output(out_path: str) -> str:
    if "CMakeFiles/dead_or_alive_4_recompiled.dir/" in out_path:
        return "recomp"
    if ("CMakeFiles/dead_or_alive_4_common.dir/" in out_path
            or "CMakeFiles/dead_or_alive_4.dir/" in out_path
            or "CMakeFiles/doa4_fpu_dispatch.dir/" in out_path):
        return "host"
    if out_path.startswith("rexglue-sdk/src/"):
        return "sdk-rex"
    return "sdk-tp"


def target_key(out_path: str) -> str:
    m = TARGET_DIR_RE.match(out_path)
    if m:
        return m.group(1) + m.group(2)
    return os.path.dirname(out_path)


def collect_group_objects(
    ninja: str, build_dir: str, targets: list[str]
) -> dict[str, list[str]]:
    """Collect exact needed non-PCH compile outputs partitioned into the 4 top-level groups."""
    compile_edges, _ = parse_build_ninja(build_dir)
    needed = query_needed_inputs(ninja, build_dir, targets) if targets else None
    groups: dict[str, list[str]] = {g: [] for g in VALID_GROUPS}
    seen: set[str] = set()
    for outs, _rule in compile_edges:
        # Pick primary output (first output in build statement)
        primary = outs[0]
        if is_pch_path(primary) or any(is_pch_path(o) for o in outs):
            continue
        if needed is not None and not any(o in needed for o in outs):
            continue
        if primary in seen:
            continue
        seen.add(primary)
        groups[classify_output(primary)].append(primary)
    for g in VALID_GROUPS:
        groups[g].sort()
    return groups


def select_shard_objects(groups: dict[str, list[str]], spec: str) -> list[str]:
    group, idx, total = parse_shard_spec(spec)
    objs = groups[group]
    if total == 1:
        return list(objs)
    if group == "sdk-rex":
        # Greedy LPT bin-packing by CMake target so no PCH target is split across shards.
        by_target: dict[str, list[str]] = collections.defaultdict(list)
        for o in objs:
            by_target[target_key(o)].append(o)
        buckets: list[list[str]] = [[] for _ in range(total)]
        sizes = [0] * total
        for tname, tobjs in sorted(by_target.items(), key=lambda kv: (-len(kv[1]), kv[0])):
            b = min(range(total), key=lambda i: (sizes[i], i))
            buckets[b].extend(tobjs)
            sizes[b] += len(tobjs)
        return sorted(buckets[idx - 1])
    return [o for i, o in enumerate(objs) if i % total == idx - 1]


def collect_custom_outputs(ninja: str, build_dir: str, targets: list[str]) -> tuple[set[str], list[str]]:
    """Return (all_custom_outputs_set, needed_primary_custom_targets)."""
    _, custom_edges = parse_build_ninja(build_dir)
    all_custom: set[str] = set()
    needed = query_needed_inputs(ninja, build_dir, targets) if targets else None
    needed_primary: list[str] = []
    seen_primary: set[str] = set()
    for outs, _rule in custom_edges:
        for o in outs:
            all_custom.add(o)
        if needed is None or any(o in needed for o in outs):
            primary = outs[0]
            if primary not in seen_primary:
                seen_primary.add(primary)
                needed_primary.append(primary)
    return all_custom, needed_primary


def ninja_mtime(st: os.stat_result) -> int:
    if os.name == "nt":
        ft = (st.st_mtime_ns // 100) + WIN_UNIX_EPOCH_TICKS
        return ft - NINJA_WINDOWS_EPOCH_DELTA
    return st.st_mtime_ns


def read_ninja_log(build_dir: str) -> tuple[str, dict[str, tuple[str, str, str, str]]]:
    """Read .ninja_log -> (header_line, {out_path: (start_ms, end_ms, mtime_str, cmd_hash)})."""
    log_path = os.path.join(build_dir, ".ninja_log")
    if not os.path.isfile(log_path):
        return "# ninja log v5", {}
    header = "# ninja log v5"
    entries: dict[str, tuple[str, str, str, str]] = {}
    with open(log_path, "r", encoding="utf-8", errors="replace") as f:
        for i, raw in enumerate(f):
            line = raw.rstrip("\r\n")
            if i == 0 and line.startswith("# ninja log"):
                header = line
                continue
            if not line or line.startswith("#"):
                continue
            parts = line.split("\t")
            if len(parts) < 5:
                continue
            start_ms, end_ms, mtime_str, out_path, cmd_hash = parts[:5]
            entries[out_path] = (start_ms, end_ms, mtime_str, cmd_hash)
    return header, entries


def write_ninja_log(
    build_dir: str,
    header: str,
    entries: dict[str, tuple[str, str, str, str]],
) -> None:
    log_path = os.path.join(build_dir, ".ninja_log")
    with open(log_path, "w", encoding="utf-8", newline="\n") as f:
        f.write(header + "\n")
        for out_path in sorted(entries):
            start_ms, end_ms, mtime_str, cmd_hash = entries[out_path]
            f.write(f"{start_ms}\t{end_ms}\t{mtime_str}\t{out_path}\t{cmd_hash}\n")


def write_ninja_deps_v4(build_dir: str, out_mtimes: list[tuple[str, int]]) -> None:
    """Write a valid Ninja .ninja_deps v4 log with 0-dep records for all restored outputs."""
    deps_path = os.path.join(build_dir, ".ninja_deps")
    buf = bytearray(b"# ninjadeps\n")
    buf += struct.pack("<I", 4)
    for idx, (out_path, ts) in enumerate(out_mtimes):
        pb = out_path.encode("utf-8")
        pad = (-len(pb)) & 3
        rec_body = pb + (b"\x00" * pad) + struct.pack("<I", (~idx) & 0xFFFFFFFF)
        buf += struct.pack("<I", len(rec_body))
        buf += rec_body
        dep_body = struct.pack("<IQ", idx, ts)
        buf += struct.pack("<I", len(dep_body) | 0x80000000)
        buf += dep_body
    with open(deps_path, "wb") as f:
        f.write(buf)


def run_ninja_batched(ninja: str, build_dir: str, jobs: int, targets: list[str], batch_size: int = 120) -> None:
    """Run ninja in safe command-line batches (avoids Windows 32 KB CreateProcess limit)."""
    if not targets:
        return
    for start in range(0, len(targets), batch_size):
        chunk = targets[start:start + batch_size]
        cmd = [ninja, "-C", build_dir, "-j", str(jobs)] + chunk
        rc = subprocess.call(cmd)
        if rc != 0:
            raise SystemExit(rc)


def cmd_plan(args: argparse.Namespace) -> int:
    ninja = find_ninja(args.build_dir, args.ninja)
    groups = collect_group_objects(ninja, args.build_dir, args.targets)
    total_objs = sum(len(v) for v in groups.values())
    print(f"ci_shard_ninja plan: {total_objs} needed compile objects across {len(groups)} groups:")
    for g in VALID_GROUPS:
        print(f"  {g:8s}: {len(groups[g]):4d}")
    if args.shards:
        seen: dict[str, str] = {}
        dups = 0
        for spec in args.shards:
            sel = select_shard_objects(groups, spec)
            print(f"  shard {spec:14s}: {len(sel):4d} objects")
            for o in sel:
                if o in seen:
                    dups += 1
                seen[o] = spec
        missing = total_objs - len(seen)
        print(f"coverage: {len(seen)}/{total_objs} covered, {dups} overlaps, {missing} missing")
        if dups != 0 or missing != 0:
            return 1
    return 0


def cmd_build(args: argparse.Namespace) -> int:
    t0 = time.monotonic()
    ninja = find_ninja(args.build_dir, args.ninja)
    groups = collect_group_objects(ninja, args.build_dir, args.targets)
    shard_objs = select_shard_objects(groups, args.shard)
    all_custom, _ = collect_custom_outputs(ninja, args.build_dir, args.targets)
    print(f"ci_shard_ninja build: shard={args.shard} objects={len(shard_objs)} jobs={args.jobs}", flush=True)
    run_ninja_batched(ninja, args.build_dir, args.jobs, shard_objs)

    header, log_entries = read_ninja_log(args.build_dir)
    os.makedirs(os.path.dirname(os.path.abspath(args.out)), exist_ok=True)
    packed_entries: list[list[str]] = []
    total_bytes = 0
    with tarfile.open(args.out, "w") as tf:
        for out_path in sorted(log_entries):
            norm = norm_path(out_path)
            if out_path in all_custom or norm in all_custom or norm.startswith("rollback_gen/"):
                continue
            if os.path.isabs(out_path):
                continue
            full_path = os.path.join(args.build_dir, *norm.split("/"))
            if not os.path.isfile(full_path):
                continue
            start_ms, end_ms, _mtime_str, cmd_hash = log_entries[out_path]
            tf.add(full_path, arcname=norm, recursive=False)
            total_bytes += os.path.getsize(full_path)
            packed_entries.append([start_ms, end_ms, out_path, cmd_hash])
        manifest = {
            "version": 1,
            "shard": args.shard,
            "ninja_log_header": header,
            "entries": packed_entries,
        }
        mbytes = json.dumps(manifest, separators=(",", ":")).encode("utf-8")
        ti = tarfile.TarInfo(name=MANIFEST_NAME)
        ti.size = len(mbytes)
        tf.addfile(ti, io.BytesIO(mbytes))

    dt = time.monotonic() - t0
    print(
        f"ci_shard_ninja build: shard={args.shard} packed {len(packed_entries)} files "
        f"({total_bytes / (1024 * 1024):.1f} MiB) into {args.out} in {dt:.1f}s",
        flush=True,
    )
    return 0


def _safe_extract_path(build_dir: str, rel_posix: str) -> str:
    if not rel_posix or rel_posix.startswith("/") or rel_posix.startswith("\\"):
        raise ValueError(f"unsafe tar member path: {rel_posix!r}")
    parts = rel_posix.split("/")
    if any(p in ("", ".", "..") or ":" in p for p in parts):
        raise ValueError(f"unsafe tar member path: {rel_posix!r}")
    dst = os.path.abspath(os.path.join(build_dir, *parts))
    root = os.path.abspath(build_dir)
    if os.path.commonpath([root, dst]) != root:
        raise ValueError(f"tar member escapes build_dir: {rel_posix!r}")
    return dst


def _max_existing_mtime(build_dir: str) -> float:
    max_m = 0.0
    for root, _dirs, files in os.walk(build_dir):
        for fn in files:
            p = os.path.join(root, fn)
            try:
                m = os.path.getmtime(p)
                if m > max_m:
                    max_m = m
            except OSError:
                pass
    return max_m


def cmd_merge(args: argparse.Namespace) -> int:
    t0 = time.monotonic()
    ninja = find_ninja(args.build_dir, args.ninja)

    # 1. Generate all needed CUSTOM_COMMAND outputs fresh in the link workspace first
    #    so every generated source/header exists with mtime strictly older than restored objects.
    _all_custom, needed_custom = collect_custom_outputs(ninja, args.build_dir, args.targets)
    if needed_custom:
        print(f"ci_shard_ninja merge: generating {len(needed_custom)} custom-command outputs", flush=True)
        run_ninja_batched(ninja, args.build_dir, args.jobs, needed_custom)

    base_header, log_entries = read_ninja_log(args.build_dir)
    t_existing = _max_existing_mtime(args.build_dir)

    # 2. Discover shard tars recursively under --shards-dir
    tar_paths: list[str] = []
    for root, _dirs, files in os.walk(args.shards_dir):
        for fn in sorted(files):
            if fn.endswith(".tar"):
                tar_paths.append(os.path.join(root, fn))
    tar_paths.sort()
    if not tar_paths:
        raise RuntimeError(f"no .tar shard archives found under {args.shards_dir}")

    # 3. Extract all shard files and collect merged .ninja_log entries
    restored: dict[str, tuple[str, str, str]] = {}  # out_path -> (start_ms, end_ms, cmd_hash)
    shard_header: str | None = None
    for tp in tar_paths:
        with tarfile.open(tp, "r") as tf:
            manifest_member = tf.getmember(MANIFEST_NAME)
            manifest = json.loads(tf.extractfile(manifest_member).read().decode("utf-8"))
            if shard_header is None and manifest.get("ninja_log_header"):
                shard_header = manifest["ninja_log_header"]
            for member in tf.getmembers():
                if member.name == MANIFEST_NAME or not member.isfile():
                    continue
                rel = norm_path(member.name)
                dst = _safe_extract_path(args.build_dir, rel)
                os.makedirs(os.path.dirname(dst), exist_ok=True)
                src_f = tf.extractfile(member)
                assert src_f is not None
                with open(dst, "wb") as out_f:
                    shutil.copyfileobj(src_f, out_f, length=1024 * 1024)
            for start_ms, end_ms, out_path, cmd_hash in manifest["entries"]:
                rel = norm_path(out_path)
                dst = _safe_extract_path(args.build_dir, rel)
                if os.path.isfile(dst):
                    restored[out_path] = (str(start_ms), str(end_ms), str(cmd_hash))

    # 4. Enforce monotonic mtimes:
    #    existing generated files (<= t_existing) < non-obj/PCH (t_pch) < .obj/.o (t_obj) < wall clock
    t_pch = max(time.time(), t_existing) + 0.05
    t_obj = t_pch + 0.10
    deps_records: list[tuple[str, int]] = []
    for out_path in sorted(restored):
        rel = norm_path(out_path)
        dst = os.path.join(args.build_dir, *rel.split("/"))
        ts_sec = t_obj if is_obj_path(rel) else t_pch
        os.utime(dst, (ts_sec, ts_sec))
        st = os.stat(dst)
        n_ts = ninja_mtime(st)
        start_ms, end_ms, cmd_hash = restored[out_path]
        log_entries[out_path] = (start_ms, end_ms, str(n_ts), cmd_hash)
        deps_records.append((out_path, n_ts))

    # Wait briefly (~0.2s) so all subsequent link outputs have wall-clock mtime > t_obj
    wait_until = t_obj + 0.10
    rem = wait_until - time.time()
    if rem > 0:
        time.sleep(min(rem, 2.0))

    header = shard_header or base_header
    write_ninja_log(args.build_dir, header, log_entries)
    write_ninja_deps_v4(args.build_dir, deps_records)

    dt = time.monotonic() - t0
    print(
        f"ci_shard_ninja merge: restored {len(restored)} files from {len(tar_paths)} shards in {dt:.1f}s",
        flush=True,
    )

    # 5. Dry-run verification: report how many remaining edges are compiles vs links/archives
    if args.targets:
        dry = subprocess.check_output(
            [ninja, "-C", args.build_dir, "-n"] + args.targets,
            text=True,
            errors="replace",
        )
        edge_lines = [l for l in dry.splitlines() if l.startswith("[")]
        comp_lines = [l for l in edge_lines if "Building C " in l or "Building CXX " in l]
        print(
            f"ci_shard_ninja merge: dry-run has {len(edge_lines)} remaining actions "
            f"({len(comp_lines)} compiles, {len(edge_lines) - len(comp_lines)} links/other)",
            flush=True,
        )
        if comp_lines:
            print("ci_shard_ninja merge: sample remaining compiles:", flush=True)
            for l in comp_lines[:10]:
                print("  " + l, flush=True)
            if args.fail_on_recompile:
                return 2
    return 0


def main(argv: list[str] | None = None) -> int:
    ap = argparse.ArgumentParser(description="Shard Ninja C/C++ builds across CI workers and merge before linking.")
    sub = ap.add_subparsers(dest="cmd", required=True)

    p_plan = sub.add_parser("plan", help="Show shard object distribution and verify disjoint coverage.")
    p_plan.add_argument("--build-dir", required=True)
    p_plan.add_argument("--ninja", default=None)
    p_plan.add_argument("--targets", nargs="+", required=True)
    p_plan.add_argument("--shards", nargs="*", default=None)

    p_build = sub.add_parser("build", help="Compile one shard and pack outputs into a tar archive.")
    p_build.add_argument("--build-dir", required=True)
    p_build.add_argument("--ninja", default=None)
    p_build.add_argument("--shard", required=True)
    p_build.add_argument("--jobs", type=int, default=4)
    p_build.add_argument("--out", required=True)
    p_build.add_argument("--targets", nargs="+", required=True)

    p_merge = sub.add_parser("merge", help="Generate custom commands, unpack shard tars, and write Ninja logs.")
    p_merge.add_argument("--build-dir", required=True)
    p_merge.add_argument("--ninja", default=None)
    p_merge.add_argument("--shards-dir", required=True)
    p_merge.add_argument("--jobs", type=int, default=4)
    p_merge.add_argument("--targets", nargs="*", default=[])
    p_merge.add_argument("--fail-on-recompile", action="store_true")

    args = ap.parse_args(argv)
    if args.cmd == "plan":
        return cmd_plan(args)
    if args.cmd == "build":
        return cmd_build(args)
    if args.cmd == "merge":
        return cmd_merge(args)
    return 2


if __name__ == "__main__":
    raise SystemExit(main())
