"""DOA ONLINE Lobby Rollback A/B Test & Verification Harness (Harness > Graph > Loop).

Wraps tools/rp_pair.py + tools/rp_compare.py to execute repeatable 2P and 3P lobby scenarios
comparing Lockstep (DOA4_RPO_ROLLBACK=0) vs Rollback (DOA4_RPO_ROLLBACK=1) across network
simulation profiles, enforces hard correctness gates, and writes structured JSON + Markdown tables.

Example:
  python tools/rpo_ab_harness.py ^
    --exe out/build/win-amd64-release/dead_or_alive_4_rb.exe ^
    --out-dir C:/Users/fsop1/doa4/np_runs/rpo_rb_ab ^
    --userdata-host C:/Users/fsop1/doa4/np_runs/live_verify_0434/with_lobby ^
    --userdata-guest C:/Users/fsop1/doa4/np_runs/portrait_eyes/ud_slim ^
    --server-exe C:/Users/fsop1/doa4/np_runs/live_verify_0434/shared_srv/d4ro-server.exe ^
    --runs smoke_rb_0,smoke_rb_60
"""
import argparse
import json
import os
import re
import shutil
import subprocess
import sys
import time

HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.dirname(HERE)
RP_PAIR = os.path.join(HERE, "rp_pair.py")
RP_COMPARE = os.path.join(HERE, "rp_compare.py")
SCN_DIR = os.path.join(HERE, "np_scripts", "rp")

RE_F1_START = re.compile(r"\[doa4\]\[F1\] start: role=(\w+) delay=(\d+)")
RE_MATCH_METER = re.compile(
    r"\[doa4\]\[RPO\] match-meter scope=(\w+) delay=(\d+) ticks=(\d+) frames=(\d+) stalls=(\d+) "
    r"waits=(\d+) wait_us=(\d+) wait_max_us=(\d+) capped=(\d+) late=(\d+)"
)
RE_RB_SUMMARY = re.compile(
    r"\[doa4\]\[RPO\] rb-summary match=([0-9a-f]+) ticks=(\d+) rollbacks=(\d+) max_depth=(\d+) "
    r"resim_frames=(\d+) pred_hits=(\d+) pred_misses=(\d+) window_stalls=(\d+) load_refused=(\d+) "
    r"load_avg_us=([0-9.]+) load_max_us=([0-9.]+) resim_avg_ms=([0-9.]+) resim_max_ms=([0-9.]+)"
)
RE_RB_TOTALS = re.compile(r"\[rb\] totals: .*?not_loadable 1=(\d+) 2=(\d+).*?overflow=(\d+).*?kind3_miss=(\d+)")
RE_DROPPED = re.compile(r"^match-end \d+ .*?dropped=(\d+)", re.MULTILINE)
RE_REFUSED = re.compile(r"\[doa4\]\[RPO\] rb load refused")


def read_all_game_logs(copy_dir):
    files = []
    for name in sorted(os.listdir(copy_dir)):
        if name == "game.log" or re.fullmatch(r"game\.\d+\.log", name):
            files.append(os.path.join(copy_dir, name))
    chunks = []
    for path in files:
        with open(path, "r", encoding="utf-8", errors="replace") as f:
            chunks.append(f.read())
    return "\n".join(chunks)


def parse_copy_metrics(copy_dir):
    m = {
        "fight_delay": None,
        "fight_seconds": 0,
        "fight_ticks": 0,
        "fight_frames": 0,
        "fight_stalls": 0,
        "fight_late": 0,
        "fight_wait_us": 0,
        "fight_wait_max_us": 0,
        "rb_rollbacks": 0,
        "rb_max_depth": 0,
        "rb_resim_frames": 0,
        "rb_pred_hits": 0,
        "rb_pred_misses": 0,
        "rb_window_stalls": 0,
        "rb_load_refused": 0,
        "rb_load_avg_us": 0.0,
        "rb_load_max_us": 0.0,
        "rb_resim_avg_ms": 0.0,
        "rb_resim_max_ms": 0.0,
        "rb_overflow": 0,
        "rb_kind3_miss": 0,
        "rb_park_timeout": 0,
        "rb_park_unlisted": 0,
        "hash_dropped": 0,
        "hash_lines": 0,
    }
    if not os.path.isdir(copy_dir):
        return m
    log = read_all_game_logs(copy_dir)
    f1 = RE_F1_START.findall(log)
    if f1:
        m["fight_delay"] = int(f1[-1][1])
    for hit in RE_MATCH_METER.finditer(log):
        scope = hit.group(1)
        if scope != "fight":
            continue
        m["fight_seconds"] += 1
        m["fight_ticks"] += int(hit.group(3))
        m["fight_frames"] += int(hit.group(4))
        m["fight_stalls"] += int(hit.group(5))
        m["fight_wait_us"] += int(hit.group(7))
        m["fight_wait_max_us"] = max(m["fight_wait_max_us"], int(hit.group(8)))
        m["fight_late"] += int(hit.group(10))
    for hit in RE_RB_SUMMARY.finditer(log):
        m["rb_rollbacks"] += int(hit.group(3))
        m["rb_max_depth"] = max(m["rb_max_depth"], int(hit.group(4)))
        m["rb_resim_frames"] += int(hit.group(5))
        m["rb_pred_hits"] += int(hit.group(6))
        m["rb_pred_misses"] += int(hit.group(7))
        m["rb_window_stalls"] += int(hit.group(8))
        m["rb_load_refused"] += int(hit.group(9))
        m["rb_load_avg_us"] = max(m["rb_load_avg_us"], float(hit.group(10)))
        m["rb_load_max_us"] = max(m["rb_load_max_us"], float(hit.group(11)))
        m["rb_resim_avg_ms"] = max(m["rb_resim_avg_ms"], float(hit.group(12)))
        m["rb_resim_max_ms"] = max(m["rb_resim_max_ms"], float(hit.group(13)))
    m["rb_load_refused"] = max(m["rb_load_refused"], len(RE_REFUSED.findall(log)))
    for hit in RE_RB_TOTALS.finditer(log):
        m["rb_park_timeout"] += int(hit.group(1))
        m["rb_park_unlisted"] += int(hit.group(2))
        m["rb_overflow"] += int(hit.group(3))
        m["rb_kind3_miss"] += int(hit.group(4))

    hash_path = os.path.join(copy_dir, "out", "rp_fight_hash.txt")
    if os.path.isfile(hash_path):
        with open(hash_path, "r", encoding="utf-8", errors="replace") as f:
            htext = f.read()
        m["hash_lines"] = sum(1 for ln in htext.splitlines() if ln.startswith("h "))
        for d in RE_DROPPED.findall(htext):
            m["hash_dropped"] += int(d)
    return m


def prepare_clean_userdata(src_dir, dst_dir):
    if os.path.exists(dst_dir):
        shutil.rmtree(dst_dir)
    shutil.copytree(src_dir, dst_dir, ignore=shutil.ignore_patterns("rpo.log", "cache"))
    return dst_dir


def run_case(args, spec, host_ud, guest_ud):
    name = spec["name"]
    run_dir = os.path.join(args.out_dir, name)
    srv_dir = os.path.join(args.out_dir, "srv_" + name)
    if os.path.exists(run_dir):
        shutil.rmtree(run_dir)
    if os.path.exists(srv_dir):
        shutil.rmtree(srv_dir)
    os.makedirs(run_dir, exist_ok=True)
    os.makedirs(srv_dir, exist_ok=True)
    if args.server_seed_dir and os.path.isdir(args.server_seed_dir):
        for fn in ("server.key", "server.pub"):
            sp = os.path.join(args.server_seed_dir, fn)
            if os.path.isfile(sp):
                shutil.copy2(sp, os.path.join(srv_dir, fn))
        src_data = os.path.join(args.server_seed_dir, "data")
        if os.path.isdir(src_data):
            shutil.copytree(src_data, os.path.join(srv_dir, "data"))
    if args.server_exe and os.path.isfile(args.server_exe):
        shutil.copy2(args.server_exe, os.path.join(srv_dir, "d4ro-server.exe"))

    copies = spec.get("copies", 2)
    scn = os.path.join(SCN_DIR, spec["scenario"])
    cmd = [
        sys.executable, "-I", RP_PAIR,
        name,
        "--exe", args.exe,
        "--scenario", scn,
        "--runs", run_dir,
        "--rp", "online",
        "--server-run-dir", srv_dir,
        "--copies", str(copies),
        "--server-room-cap", str(4 if copies >= 3 else 2),
        "--userdata-1", host_ud,
        "--userdata-2", guest_ud,
        "--mask-1", "0x0003" if copies >= 3 else "0x0005",
        "--mask-2", "0x000c" if copies >= 3 else "0xffff",
        "--rpo-rollback", "1" if spec["rollback"] else "0",
        "--rpo-rollback-window", str(spec.get("window", 8)),
        "--sim-seed", str(spec.get("seed", 42)),
        "--timeout", str(args.timeout),
    ]
    if args.server_exe and os.path.isfile(args.server_exe):
        cmd += ["--server-exe", args.server_exe]
    if args.cache and os.path.isdir(args.cache):
        cmd += ["--cache", args.cache]
    if copies >= 3:
        cmd += ["--userdata-3", guest_ud, "--mask-3", "0x0030"]
    if spec.get("sim"):
        cmd += ["--sim-1", spec["sim"], "--sim-2", spec["sim"]]
        if copies >= 3:
            cmd += ["--sim-3", spec["sim"]]
    if spec.get("delay"):
        cmd += ["--delay-1", str(spec["delay"]), "--delay-2", str(spec["delay"])]

    t0 = time.monotonic()
    proc = subprocess.run(cmd, capture_output=True, text=True)
    wall_s = round(time.monotonic() - t0, 1)
    if proc.returncode != 0:
        if proc.stdout.strip():
            print("  [rp_pair stdout]", proc.stdout.strip()[-400:], flush=True)
        if proc.stderr.strip():
            print("  [rp_pair stderr]", proc.stderr.strip()[-400:], flush=True)

    c1_dir = os.path.join(run_dir, f"{name}_1")
    c2_dir = os.path.join(run_dir, f"{name}_2")
    h1 = os.path.join(c1_dir, "out", "rp_fight_hash.txt")
    h2 = os.path.join(c2_dir, "out", "rp_fight_hash.txt")
    cmp_rc, cmp_out = -1, "missing hash file"
    if os.path.isfile(h1) and os.path.isfile(h2):
        cp = subprocess.run([sys.executable, "-I", RP_COMPARE, h1, h2], capture_output=True, text=True)
        cmp_rc = cp.returncode
        cmp_out = (cp.stdout or cp.stderr).strip().splitlines()[0] if (cp.stdout or cp.stderr).strip() else ""

    m1 = parse_copy_metrics(c1_dir)
    m2 = parse_copy_metrics(c2_dir)
    m3 = parse_copy_metrics(os.path.join(run_dir, f"{name}_3")) if copies >= 3 else None

    pair_verdict = ""
    pair_txt = os.path.join(run_dir, f"{name}_pair.txt")
    if os.path.isfile(pair_txt):
        with open(pair_txt, "r", encoding="utf-8", errors="replace") as f:
            pair_verdict = f.readline().strip()

    hard_ok = (
        proc.returncode == 0
        and cmp_rc == 0
        and m1["rb_load_refused"] == 0
        and m2["rb_load_refused"] == 0
        and m1["rb_overflow"] == 0
        and m2["rb_overflow"] == 0
        and m1["rb_park_unlisted"] == 0
        and m2["rb_park_unlisted"] == 0
    )

    return {
        "name": name,
        "spec": spec,
        "wall_s": wall_s,
        "pair_rc": proc.returncode,
        "pair_verdict": pair_verdict,
        "compare_rc": cmp_rc,
        "compare_verdict": cmp_out,
        "hard_gate_pass": hard_ok,
        "c1": m1,
        "c2": m2,
        "c3": m3,
    }


PRESETS = {
    "a_2p_0": {"name": "a_2p_0", "scenario": "room_2p_rollback.scn", "copies": 2, "rollback": False, "window": 0, "sim": None},
    "b_2p_0": {"name": "b_2p_0", "scenario": "room_2p_rollback.scn", "copies": 2, "rollback": True, "window": 8, "sim": None},
    "a_2p_60": {"name": "a_2p_60", "scenario": "room_2p_rollback.scn", "copies": 2, "rollback": False, "window": 0, "sim": "30,10,2"},
    "b_2p_60": {"name": "b_2p_60", "scenario": "room_2p_rollback.scn", "copies": 2, "rollback": True, "window": 8, "sim": "30,10,2"},
    "a_2p_120": {"name": "a_2p_120", "scenario": "room_2p_rollback.scn", "copies": 2, "rollback": False, "window": 0, "sim": "60,20,5"},
    "b_2p_120": {"name": "b_2p_120", "scenario": "room_2p_rollback.scn", "copies": 2, "rollback": True, "window": 8, "sim": "60,20,5"},
    "b_2p_ko_60": {"name": "b_2p_ko_60", "scenario": "room_2p_ko_rollback.scn", "copies": 2, "rollback": True, "window": 8, "sim": "30,10,2"},
    "a_3p_60": {"name": "a_3p_60", "scenario": "room_3p_rollback.scn", "copies": 3, "rollback": False, "window": 0, "sim": "30,10,2"},
    "b_3p_60": {"name": "b_3p_60", "scenario": "room_3p_rollback.scn", "copies": 3, "rollback": True, "window": 8, "sim": "30,10,2"},
}


def print_table(results):
    print("\n| Run | Mode | Sim (1-way) | Delay | Sync | Stalls (c1/c2) | Late (c1/c2) | RBs (c1/c2) | MaxD | Hit% | LoadMax us | ResimMax ms | Gate |")
    print("|---|---|---|---:|---|---:|---:|---:|---:|---:|---:|---:|---|")
    for r in results:
        c1, c2 = r["c1"], r["c2"]
        hits = c1["rb_pred_hits"] + c2["rb_pred_hits"]
        miss = c1["rb_pred_misses"] + c2["rb_pred_misses"]
        hit_pct = f"{(100.0 * hits / (hits + miss)):.1f}%" if (hits + miss) > 0 else "-"
        mode = f"RB(w={r['spec']['window']})" if r["spec"]["rollback"] else "Lockstep"
        sim = r["spec"].get("sim") or "0,0,0"
        d = c1["fight_delay"] if c1["fight_delay"] is not None else "-"
        sync = "OK" if r["compare_rc"] == 0 else f"ERR({r['compare_rc']})"
        gate = "PASS" if r["hard_gate_pass"] else "FAIL"
        print(
            f"| {r['name']} | {mode} | {sim} | {d} | {sync} | "
            f"{c1['fight_stalls']}/{c2['fight_stalls']} | {c1['fight_late']}/{c2['fight_late']} | "
            f"{c1['rb_rollbacks']}/{c2['rb_rollbacks']} | {max(c1['rb_max_depth'], c2['rb_max_depth'])} | "
            f"{hit_pct} | {max(c1['rb_load_max_us'], c2['rb_load_max_us']):.0f} | "
            f"{max(c1['rb_resim_max_ms'], c2['rb_resim_max_ms']):.2f} | {gate} |"
        )


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--exe", required=True)
    ap.add_argument("--out-dir", required=True)
    ap.add_argument("--userdata-host", required=True)
    ap.add_argument("--userdata-guest", required=True)
    ap.add_argument("--server-exe", default="")
    ap.add_argument("--server-seed-dir", default="")
    ap.add_argument("--cache", default="C:/Users/fsop1/doa4/np_runs/cache_shared")
    ap.add_argument("--runs", default="b_2p_0,b_2p_60")
    ap.add_argument("--timeout", type=int, default=1800)
    args = ap.parse_args()

    os.makedirs(args.out_dir, exist_ok=True)
    host_ud = prepare_clean_userdata(args.userdata_host, os.path.join(args.out_dir, "_ud_host_clean"))
    guest_ud = prepare_clean_userdata(args.userdata_guest, os.path.join(args.out_dir, "_ud_guest_clean"))
    names = [x.strip() for x in args.runs.split(",") if x.strip()]
    results = []
    for n in names:
        if n not in PRESETS:
            print(f"Unknown preset: {n}. Available: {', '.join(PRESETS)}", file=sys.stderr)
            return 2
        print(f"=== Running {n} ===", flush=True)
        res = run_case(args, PRESETS[n], host_ud, guest_ud)
        results.append(res)
        print(
            f"  -> wall={res['wall_s']}s pair_rc={res['pair_rc']} cmp={res['compare_verdict']} "
            f"gate={'PASS' if res['hard_gate_pass'] else 'FAIL'}",
            flush=True,
        )

    out_json = os.path.join(args.out_dir, "ab_results.json")
    with open(out_json, "w", encoding="utf-8") as f:
        json.dump(results, f, indent=2)
    print_table(results)
    return 0 if all(r["hard_gate_pass"] for r in results) else 1


if __name__ == "__main__":
    sys.exit(main())
