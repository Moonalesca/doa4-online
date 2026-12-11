"""Tests for tools/rb_rung2_compare.py (rollback rung 2's compare tool, plan T18 Step 2, task T18a; G4-R9, G4-R2,
G4-F B4, M2, M4, M5; ledger R404, R411).

  py -3 -I -B tests/tools/test_rb_rung2_compare.py

Each test writes its run folders and logs under a temporary root and runs the tool as a subprocess. The row files are
built in the layouts np_compare.py reads (test_builders_match_np_compare checks that), the log lines are literal
constants: the frame line in its two generations as they stand in np_runs/rbk/gate/runs/t17ref_single_rec/game.log
(:456 without the kind3 suffix, :458 with it), the list stop line as :2331 there, the rung 2 lines in the forms the
C++ prints (test_pins_* render each C++ format string and the host test's pinned lines through the tool's parser).
RB_RUNG2_COMPARE_ONLY=<text> runs only the tests whose name holds it. RB_RUNG2_COMPARE_TOOL=<path> runs another copy
of the tool (the mutant rounds). RB_RUNG2_PIN_CONTROL=1 adds the pin helper's positive control: an absent anchor, one
failing check by design (not part of the normal run).
"""
import importlib.util
import os
import re
import shutil
import struct
import subprocess
import sys
import tempfile
import traceback

sys.dont_write_bytecode = True  # the imports of the tools must not leave tools/__pycache__ in the tree

HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.dirname(os.path.dirname(HERE))
TOOL = os.environ.get("RB_RUNG2_COMPARE_TOOL") or os.path.join(REPO, "tools", "rb_rung2_compare.py")
NP_COMPARE = os.path.join(REPO, "tools", "np_compare.py")
HOST_TEST = os.path.join(REPO, "tests", "host", "rb_rung2_host_test.cpp")
SRC = os.path.join(REPO, "src")
PREFIX = "[2026-11-29 20:57:08.652] [info] [core] [t31848] "
checks = 0
failures = 0

# ---- literal log lines ----------------------------------------------------------------------------------------------
# The two generations of the frame line (observation 1062: each a literal, never derived from a pin by replacement).
FRAME_PLAIN = ("[rb] frame n=1 np=2851 sealed=0 pages=0 overflow=0 kind3_miss=0 not_loadable=0 park=0 park_us=0 "
               "boundary_us=321 nv_us=16 det=0 det_sites=0/0/0/0/0/0/0 bytes=110300 (ctx=2688 stacks=21200 "
               "records=42240 nv=44172)")
FRAME_K3 = ("[rb] frame n=2 np=2852 sealed=1 pages=691 overflow=0 kind3_miss=1 not_loadable=0 park=0 park_us=0 "
            "boundary_us=49 nv_us=8 det=0 det_sites=0/0/0/0/0/0/0 bytes=110300 (ctx=2688 stacks=21200 records=42240 "
            "nv=44172) kind3_page=8357A kind3_thread=gpu_commands")
FRAME_TMPL = ("[rb] frame n={n} np={np} sealed={sealed} pages={pages} overflow={overflow} kind3_miss={k3} "
              "not_loadable={nl} park=0 park_us=0 boundary_us={bus} nv_us={nvus} det={det} det_sites=0/0/0/0/0/0/0 "
              "bytes=110300 (ctx=2688 stacks=21200 records=42240 nv=44172)")
K3_SUFFIX = " kind3_page=8357A kind3_thread=gpu_commands"
LIST_STOP_REAL = (
    "[rb] list stop: fight frames=1828 sealed=1827 misses=1492001 kept frames 1819-1828 (10): pages sum=8783 max=896 "
    "overflow sum=0 max=0 unwatch_skipped=0 table_skipped=0 drain_timeouts=0 seq0=0 fib_new=0 fib_new_max=0 fib_del=0 "
    "fib_del_max=0 last=1828 not_loadable 1=0 2=0 3=0 4=0 5=0 6=4 park parked=1828 timeout=0 unlisted=0 park_us "
    "sum=6639 max=1819 waited=18 boundary_us sum=54880 max=329 det=920 det_sites=0/0/0/0/0/0/64 kind3_miss=9 "
    "sealed_pages sum=1491922 max=1789 bytes_max=110300 cuts_refused=0 stop_deferred=0 loads ok=0 not_loadable=0 "
    "sites_differ=0 gpu_busy=0 fiber_running=0 no_memory=0 not_at_cut=0 protect=0 gpu_none=0 records_skipped=0 "
    "list_changed=4 load_refused_changed=0 det_keys=AB299,AB29A,AB29B,AB29C,AB29D,AB29E,AB29F,AB2A0,AB2A1,AB2A2,"
    "AB2A3,AB2A4,AB2A5,AB2A6,AB2A7,AB2A8")
LIST_STOP_TMPL = (
    "[rb] list stop: fight frames=1828 sealed=1827 misses=1492001 kept frames 1819-1828 (10): pages sum=8783 max=896 "
    "overflow sum=0 max=0 unwatch_skipped=0 table_skipped=0 drain_timeouts=0 seq0=0 fib_new=0 fib_new_max=0 fib_del=0 "
    "fib_del_max=0 last=1828 not_loadable 1=0 2=0 3=0 4=0 5=0 6={six} park parked=1828 timeout=0 unlisted=0 park_us "
    "sum=6639 max=1819 waited=18 boundary_us sum=54880 max=329 det=920 det_sites=0/0/0/0/0/0/64 kind3_miss=9 "
    "sealed_pages sum=1491922 max=1789 bytes_max=110300 cuts_refused=0 stop_deferred=0 loads ok=0 not_loadable=0 "
    "sites_differ=0 gpu_busy=0 fiber_running=0 no_memory=0 not_at_cut=0 protect=0 gpu_none=0 records_skipped=0 "
    "list_changed=4 load_refused_changed=0 det_keys=AB299,AB29A,AB29B,AB29C,AB29D,AB29E,AB29F,AB2A0,AB2A1,AB2A2,"
    "AB2A3,AB2A4,AB2A5,AB2A6,AB2A7,AB2A8")
HEAPSEG_F1 = "[rb] heapseg + base=401F0000 size=10000 fight=1"  # t17ref_single_rec/game.log:1372
HEAPSEG_F0 = "[rb] heapseg - base=401F0000 size=10000 fight=0 early=1"
EVICT = "[rb] heapseg evict base=401F0000 size=10000 by=process fight=1"
HEAPSEG_P = "[rb] heapseg-p + base=40000000 size=10000 fight=0"  # t17ref_single_rec/game.log, its first heapseg-p
ROUND = "[rb] round crossed with the Stop deferred: frame 25 marked not loadable (5), frame 26's cut not parked"
JUDGE_STOPPED = "[rb] judge stopped: closing"
CLOSE_IN_CUT = "[rb] close: driver still in its cut"
REPORT = "[rb] rung2 report np=21 pages_differ=0 stacks_differ=0 block_differ=0 keys=-"


def events(k):
    return f"[rb] events closed_np={k} va=+0/-0 pa=+0/-0 thr=+0/-0 seg=+1/-0 fib=+0/-0 susp=0 det=0"


def frame(n, np, det=0, nl=0, overflow=0, k3=0, sealed=None, pages=700, bus=30, nvus=7):
    """A frame line in the form of the literals above (test_frame_builder_is_the_real_line ties them)."""
    line = FRAME_TMPL.format(n=n, np=np, sealed=n - 1 if sealed is None else sealed, pages=pages, overflow=overflow,
                             k3=k3, nl=nl, bus=bus, nvus=nvus, det=det)
    return line + (K3_SUFFIX if k3 else "")


# rung 2 lines in the forms rb_rung2.cpp / rb_rung2_glue.cpp / np_session.cpp print (test_pins_* check the forms)
ON = "[rb] rung2 on: at np=20 pad=none control=none"
LOAD_OK = "[rb] rung2 load np=20 at np=28 n=15 -> kOk"
RESTORE_OK = "[rb] rung2 restore ok"
CONTROL_K = "[rb] rung2 control k: counters not restored"
TOTALS = "[rb] rung2 totals: loaded=1 refused=none rerun_boundaries=8 report_pages_differ_max=0"
TOTALS_F_NOT_SEEN = "[rb] rung2 totals: loaded=0 refused=F not seen rerun_boundaries=0 report_pages_differ_max=0"
# T19 Step 6a (ledger R429, R430 (2), A13): the re-run hold's line (np_det_middleware.cpp MiddlewareFrame, at the
# re-run's F+8 boundary) and the snapshot's D3D counters line (rb_rung2_glue.cpp); test_pins_source_formats ties both.
HOLD = "[rb] rung2 hold: boundaries=8 cri=8 audio=8 limiter=0"
D3D = "[rb] rung2 d3d np=20 present=00000D8E ring1=0000000000000D8E ring2=0000000000000D8E"


def check(cond, what):
    global checks, failures
    checks += 1
    if not cond:
        failures += 1
        print("FAIL", what, flush=True)


def read_text(path):
    with open(path, "rb") as f:
        return f.read().decode("utf-8").replace("\r\n", "\n")


def load_module(path, name):
    spec = importlib.util.spec_from_file_location(name, path)
    mod = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(mod)
    return mod


def write_log(path, lines, ends="lf"):
    """Each line with the logger's prefix; ends lf, crlf or mixed (two CRLF then one LF, repeating)."""
    parts = []
    for i, line in enumerate(lines):
        crlf = ends == "crlf" or (ends == "mixed" and i % 3 != 2)
        parts.append(PREFIX + line + ("\r\n" if crlf else "\n"))
    with open(path, "w", encoding="utf-8", newline="") as f:
        f.write("".join(parts))


# ---- row files in np_core's layouts (A Q6) --------------------------------------------------------------------------
REGIONS = [("game_obj", 0x82A00000, 0x800), ("pad_entries", 0x82A10000, 0x60), ("frame_ctr", 0x82A20000, 0x4)]
SWEEP_GEO = (0x82B70000, 0x835B0000, 0x10000, 4)
NAMES = ["fb_x", "fb_audio_late", "pr_cri_passes", "pr_notify"]
FILES = ("digest", "sweep", "counters")


def write_digest(path, regions, rows, magic=b"D4NPDIG1"):
    b = magic + struct.pack("<II", 1, len(regions))
    for name, addr, length in regions:
        b += struct.pack("<II", addr, length) + name.encode().ljust(24, b"\0")
    for f, second, vals in rows:
        b += struct.pack("<II", f, second) + struct.pack(f"<{len(vals)}Q", *vals)
    with open(path, "wb") as fh:
        fh.write(b)


def write_sweep(path, geo, rows, magic=b"D4NPSWP1"):
    b = magic + struct.pack("<IIIII", 1, *geo) + struct.pack("<I", 0)
    for f, first, vals in rows:
        b += struct.pack("<II", f, first) + struct.pack(f"<{len(vals)}Q", *vals)
    with open(path, "wb") as fh:
        fh.write(b)


def write_counters(path, names, rows, magic=b"D4NPCNT1"):
    b = magic + struct.pack("<II", 1, len(names))
    for name in names:
        b += name.encode().ljust(24, b"\0")
    for f, second, vals in rows:
        b += struct.pack("<II", f, second) + struct.pack(f"<{len(vals)}I", *vals)
    with open(path, "wb") as fh:
        fh.write(b)


def row(file, f):
    if file == "digest":
        return [f, 0, [f * 7919 + i * 104729 + 1 for i in range(3)]]
    if file == "sweep":
        return [f, (f * 4) % 164, [f * 31 + i for i in range(4)]]
    return [f, 0, [0, 0, 3 * f, f]]


def rows_for(seq):
    return {file: [row(file, f) for f in seq] for file in FILES}


REF_SEQ = list(range(41))
TESTED_SEQ = list(range(29)) + list(range(21, 29)) + list(range(29, 41))


def at(rows, f, which):
    """The index of the which-th row (0 first, 1 second, -1 last) of frame f."""
    idx = [i for i, r in enumerate(rows) if r[0] == f]
    return idx[which]


STATUS_OK = "status ok\nexit 0\ntimeout 0\nquit quit at frame 41: end of the recording\n"
STATUS_FAILED = "status failed\nexit 71\ntimeout 0\nquit exit code 71\n"


def tested_log():
    """The tested run's lines in the order the code prints them (S5 Q4): the on line, first-pass frame lines np
    15..28, the load, restore ok, re-run frame lines 21..28, the totals, the next frame line. T19 Step 6a: the D3D
    counters line after the on line (the snapshot's; this fixture has no snapshot line, and the line goes outside the
    first pass's window so the window count stays), the hold line directly before the re-run's frame line of np 28
    (MiddlewareFrame(F+8) runs inside np::OnFrame before ListFrame's cut prints that frame line and the totals,
    np_session.cpp:2417-2422)."""
    return ([ON, D3D] + [frame(np - 5, np) for np in range(15, 29)] + [LOAD_OK, RESTORE_OK]
            + [frame(np - 5, np) for np in range(21, 28)] + [HOLD, frame(23, 28), TOTALS, frame(24, 29)])


def fidx(lines, np, which=0):
    """The index of the which-th frame line with this np."""
    idx = [i for i, l in enumerate(lines) if l.startswith("[rb] frame ") and f" np={np} " in l]
    return idx[which]


def make_run(d, rows, status=STATUS_OK, log=None, ends="lf", regions=REGIONS, geo=SWEEP_GEO, names=NAMES,
             skip=(), magic=None):
    out = os.path.join(d, "out")
    os.makedirs(out, exist_ok=True)
    magic = magic or {}
    if "digest" not in skip:
        write_digest(os.path.join(out, "digest.d4d"), regions, rows["digest"], magic.get("digest", b"D4NPDIG1"))
    if "sweep" not in skip:
        write_sweep(os.path.join(out, "sweep.d4s"), geo, rows["sweep"], magic.get("sweep", b"D4NPSWP1"))
    if "counters" not in skip:
        write_counters(os.path.join(out, "counters.d4k"), names, rows["counters"], magic.get("counters", b"D4NPCNT1"))
    with open(os.path.join(out, "run_result.txt"), "w", encoding="utf-8", newline="\n") as f:
        f.write(status)
    if log is not None:
        write_log(os.path.join(d, "game.log"), log, ends)
    return d


def pair(root, tested_rows=None, ref_rows=None, log=None, **kw):
    """(tested dir, reference dir); kw goes to the tested run except ref_status / ref_* keys."""
    ref_kw = {k[4:]: kw.pop(k) for k in list(kw) if k.startswith("ref_")}
    ref = make_run(os.path.join(root, "ref"), ref_rows or rows_for(REF_SEQ), log=[frame(1, 1)], **ref_kw)
    tested = make_run(os.path.join(root, "tested"), tested_rows or rows_for(TESTED_SEQ),
                      log=tested_log() if log is None else log, **kw)
    return tested, ref


def run_check(tested, ref, F=20, pad=None, control=None):
    args = [sys.executable, "-I", "-B", TOOL, "check", tested, ref, "--at", str(F)]
    if pad is not None:
        args += ["--pad", pad]
    if control is not None:
        args += ["--control", control]
    p = subprocess.run(args, capture_output=True, text=True, timeout=120)
    return p.returncode, p.stdout.splitlines()


def verdict(out):
    v = [l for l in out if l.startswith("check ")]
    return v[0] if v else ""


PASS_LINE = ("check PASS: rerun 21..28 equal to the first pass in digest, sweep, counters; 41 frames equal to the "
             "reference")


def expect(root, code, line, name, **kw):
    """Builds a pair from kw (tested_rows, ref_rows, log, status, ...), runs check and asserts exit and verdict."""
    run_kw = {k: kw.pop(k) for k in ("F", "pad", "control") if k in kw}
    tested, ref = pair(root, **kw)
    c, out = run_check(tested, ref, **run_kw)
    check(c == code and verdict(out) == line, f"{name}: want {code} {line!r}, got {c} {verdict(out)!r}: {out[-3:]}")
    return out


# ---- the builders against np_compare's readers (B4: fixtures built from real row layouts) --------------------------
def test_builders_match_np_compare(root):
    npc = load_module(NP_COMPARE, "np_compare_for_test")
    rows = rows_for([0, 1, 2])
    make_run(root, rows)
    out = os.path.join(root, "out")
    regions, dig = npc.read_digest(os.path.join(out, "digest.d4d"))
    check(regions == [(n, a, l) for n, a, l in REGIONS], f"np_compare reads the digest regions back: {regions}")
    check(dig == {f: tuple(row("digest", f)[2]) for f in (0, 1, 2)}, "np_compare reads the digest rows back")
    geo, swp = npc.read_sweep(os.path.join(out, "sweep.d4s"))
    check(geo == SWEEP_GEO, f"np_compare reads the sweep geometry back: {geo}")
    check(swp == {f: (row("sweep", f)[1], tuple(row("sweep", f)[2])) for f in (0, 1, 2)}, "sweep rows read back")
    names, cnt = npc.read_counters(os.path.join(out, "counters.d4k"))
    check(names == NAMES, f"np_compare reads the counter names back: {names}")
    check(cnt == {f: tuple(row("counters", f)[2]) for f in (0, 1, 2)}, "counters rows read back")
    check("pad_entries" in [r[0] for r in REGIONS] and any(n.startswith("fb_") for n in NAMES)
          and any(n.startswith("pr_") for n in NAMES), "fixture names hold pad_entries, an fb_ and a pr_ name")


def test_frame_builder_is_the_real_line(root):
    check(frame(1, 2851, sealed=0, pages=0, bus=321, nvus=16) == FRAME_PLAIN, "frame() makes the :456 line")
    check(frame(2, 2852, k3=1, sealed=1, pages=691, bus=49, nvus=8) == FRAME_K3, "frame() makes the :458 line")
    check(LIST_STOP_TMPL.format(six=4) == LIST_STOP_REAL, "the list stop template makes the :2331 line")


# ---- check: PASS and the row comparisons --------------------------------------------------------------------------
def test_check_pass(root):
    out = expect(root, 0, PASS_LINE, "PASS: 0..40, F=20, 21..28 inserted after 28, all equal")
    check(out[:1] == [f"rb_rung2_compare check: tested={os.path.join(root, 'tested')} "
                      f"reference={os.path.join(root, 'ref')} at=20 pad=none control=none"],
          f"PASS: the header line first: {out[:1]}")
    check("window: 10 lines in np 19..28" in out and "keys file: none" in out, f"PASS: window and keys lines: {out}")


def test_check_line_ends(root):
    for ends in ("crlf", "lf", "mixed"):
        expect(os.path.join(root, ends), 0, PASS_LINE, f"PASS with the log written {ends}", ends=ends)


def test_check_printing(root):
    log = tested_log()
    log.insert(fidx(log, 21, 1) + 1, REPORT)
    log += [JUDGE_STOPPED, CLOSE_IN_CUT, "[rb] judge refused: rung2 on"]
    tested, ref = pair(root, log=log)
    os.makedirs(os.path.join(tested, "out"), exist_ok=True)
    with open(os.path.join(tested, "out", "rung2_keys.txt"), "w", encoding="utf-8", newline="\n") as f:
        f.write("np=21 key=0x8357B part=heap\nnp=22 key=0x8357B part=heap\n")
    code, out = run_check(tested, ref)
    check(code == 0 and verdict(out) == PASS_LINE, f"printing: PASS: {code} {out[-2:]}")
    want = [f"log {i + 1}: {l}" for i, l in enumerate(log)
            if l.startswith(("[rb] rung2", "[rb] judge refused:", "[rb] judge stopped:",
                             "[rb] close: driver still in its cut"))]
    # 10 since T19 Step 6a: the D3D counters line and the hold line join the eight (both hold "[rb] rung2")
    check(len(want) == 10 and out[1:1 + len(want)] == want, f"printing: every rung2/judge/close line in order: {out}")
    check(f"log 2: {D3D}" in want and any(w.endswith(HOLD) for w in want), f"printing: the d3d and hold lines: {want}")
    check("keys file: 2 lines" in out, f"printing: the keys file's line count: {out}")
    vi = out.index(PASS_LINE) if PASS_LINE in out else -1
    wi = out.index("window: 10 lines in np 19..28") if "window: 10 lines in np 19..28" in out else 99
    check(0 < wi < vi, "printing: the window line comes before the verdict")


def test_check_b4_first_pass_differs(root):
    rows = rows_for(TESTED_SEQ)
    rows["digest"][at(rows["digest"], 23, 0)][2][0] += 1  # the first pass's 23 differs, its re-run row = the reference
    expect(root, 1, "check FAIL: first pass vs re-run at 23: digest game_obj", "B4 (i): a dict reader passes this",
           tested_rows=rows)


def test_check_rerun_counter_differs(root):
    rows = rows_for(TESTED_SEQ)
    rows["counters"][at(rows["counters"], 25, 1)][2][2] += 5  # control k's shape
    expect(root, 1, "check FAIL: first pass vs re-run at 25: counters pr_cri_passes", "a re-run counter of F+5",
           tested_rows=rows)


def test_check_rerun_pad_entries_differs(root):
    rows = rows_for(TESTED_SEQ)
    rows["digest"][at(rows["digest"], 25, 1)][2][1] ^= 0x40  # the pad control's shape
    expect(root, 1, "check FAIL: first pass vs re-run at 25: digest pad_entries", "a re-run pad_entries of F+5",
           tested_rows=rows)


def test_check_last_row_differs_from_reference(root):
    rows = rows_for(TESTED_SEQ)
    rows["sweep"][at(rows["sweep"], 33, -1)][2][2] += 1
    expect(root, 1, "check FAIL: tested vs reference at 33: sweep block2", "a last row after the repeat (sweep)",
           tested_rows=rows)


def test_check_fallback(root):
    rows = rows_for(TESTED_SEQ)
    for r in rows["counters"]:
        if r[0] >= 33:
            r[2][0] = r[0] - 32  # fb_x from frame 33 to the end; 8 in the last row of frame 40
    out = expect(root, 1, "check FAIL: fb_x = 8 (first at frame 33)", "step 7: fb_x non-zero from 33",
                 tested_rows=rows)
    check(len([l for l in out if l.startswith("check ")]) == 1, f"step 7: one line for the one fb counter: {out}")


# ---- check: the sequence (B4 (ii)-(iv), the vacuity guard) -------------------------------------------------------
def seq_rows(seq, only=None):
    """rows_for(seq) in the files named by only (the others keep TESTED_SEQ)."""
    good = rows_for(TESTED_SEQ)
    bad = rows_for(seq)
    return {f: (bad[f] if only is None or f in only else good[f]) for f in FILES}


def test_check_sequence(root):
    cases = [
        ("no repeat", REF_SEQ, None, "digest.d4d"),
        ("repeat of 7 (21..27)", list(range(29)) + list(range(21, 28)) + list(range(29, 41)), None, "digest.d4d"),
        ("repeat of 9 (20..28)", list(range(29)) + list(range(20, 29)) + list(range(29, 41)), None, "digest.d4d"),
        ("repeat after 29", list(range(30)) + list(range(21, 29)) + list(range(30, 41)), None, "digest.d4d"),
        ("two repeats", list(range(29)) + list(range(21, 29)) * 2 + list(range(29, 41)), None, "digest.d4d"),
        ("no repeat in sweep only", REF_SEQ, ("sweep",), "sweep.d4s"),
        ("a frame missing elsewhere", [f for f in TESTED_SEQ if f != 35], None, "digest.d4d"),
    ]
    for i, (name, seq, only, file) in enumerate(cases):
        tested, ref = pair(os.path.join(root, str(i)), tested_rows=seq_rows(seq, only))
        code, out = run_check(tested, ref)
        check(code == 2 and verdict(out).startswith(f"check NOT RUN: no re-run seen in {file}: "),
              f"sequence, {name}: exit 2 no re-run seen in {file}: {code} {verdict(out)!r}")


# ---- check: step 1 (headers, malformed input, the reference) ------------------------------------------------------
def test_check_headers(root):
    regions = [("game_obj", 0x82A00000, 0x800), ("pad_entriez", 0x82A10000, 0x60), ("frame_ctr", 0x82A20000, 0x4)]
    expect(os.path.join(root, "a"), 2, "check NOT RUN: headers differ: digest region table",
           "a digest region name differs", regions=regions)
    rows = rows_for(TESTED_SEQ)
    for r in rows["sweep"]:
        r[2].append(7)
    expect(os.path.join(root, "b"), 2, "check NOT RUN: headers differ: sweep lo/hi/block/per", "sweep per differs",
           tested_rows=rows, geo=SWEEP_GEO[:3] + (5,))
    expect(os.path.join(root, "c"), 2, "check NOT RUN: headers differ: counter names", "a counter name differs",
           names=["fb_x", "fb_audio_late", "pr_cri_passes", "pr_notifz"])


def test_check_malformed(root):
    tested, ref = pair(os.path.join(root, "a"))
    p = os.path.join(tested, "out", "digest.d4d")
    with open(p, "rb") as f:
        data = f.read()
    with open(p, "wb") as f:
        f.write(data[:-3])
    c, out = run_check(tested, ref)
    check(c == 2 and verdict(out) == f"check NOT RUN: partial row in {p}", f"a partial last row: {c} {verdict(out)!r}")
    tested, ref = pair(os.path.join(root, "b"), magic={"sweep": b"D4NPSWPX"})
    c, out = run_check(tested, ref)
    p = os.path.join(tested, "out", "sweep.d4s")
    check(c == 2 and verdict(out) == f"check NOT RUN: bad magic in {p}", f"a bad magic: {c} {verdict(out)!r}")
    tested, ref = pair(os.path.join(root, "c"), skip=("counters",))
    c, out = run_check(tested, ref)
    p = os.path.join(tested, "out", "counters.d4k")
    check(c == 2 and verdict(out) == f"check NOT RUN: missing {p}", f"a missing counters.d4k: {c} {verdict(out)!r}")
    log = tested_log()
    log[fidx(log, 22, 1)] = frame(17, 22).split(" bytes=")[0]  # a frame line cut short (never read as "no frame")
    # line 20 since T19 Step 6a (19 before): the D3D line at index 1 moves the re-run's frame of np 22 down one
    expect(os.path.join(root, "d"), 2, "check NOT RUN: tested game.log line 20 out of form (frame line)",
           "a frame line out of its form", log=log)


def test_check_reference_bad(root):
    expect(os.path.join(root, "a"), 2, "check NOT RUN: reference run status failed", "reference status not ok",
           ref_status=STATUS_FAILED)
    ref_rows = rows_for(REF_SEQ)
    ref_rows["counters"][12][2][0] = 1
    expect(os.path.join(root, "b"), 2, "check NOT RUN: reference fb_x above 0 at frame 12 (a bad reference)",
           "reference fb_x = 1",
           ref_rows=ref_rows)
    # R414 m1: np 23 missing from the reference and from the tested first pass (the re-run keeps it)
    expect(os.path.join(root, "c"), 2, "check NOT RUN: np 23 not among the reference's frames in digest.d4d",
           "a reference without np 23", ref_rows=rows_for([f for f in REF_SEQ if f != 23]),
           tested_rows=rows_for([f for f in TESTED_SEQ[:29] if f != 23] + TESTED_SEQ[29:]))


TOOL_ERROR_SCRIPT = """import importlib.util
import sys
spec = importlib.util.spec_from_file_location("rb_rung2_compare_forced", sys.argv[1])
tool = importlib.util.module_from_spec(spec)
spec.loader.exec_module(tool)


def forced(*args, **kw):
    raise RuntimeError("forced")


setattr(tool, sys.argv[2], forced)
sys.argv = ["rb_rung2_compare.py"] + sys.argv[3:]
tool.main()
"""


def run_forced(root, helper, args):
    """The tool's main() with one helper replaced by one that raises RuntimeError('forced') (R414 m1)."""
    script = os.path.join(root, "forced.py")
    with open(script, "w", encoding="utf-8", newline="\n") as f:
        f.write(TOOL_ERROR_SCRIPT)
    p = subprocess.run([sys.executable, "-I", "-B", script, TOOL, helper] + args, capture_output=True, text=True,
                       timeout=120)
    return p.returncode, p.stdout.splitlines(), p.stderr


def test_tool_error_exit_3(root):
    tested, ref = pair(os.path.join(root, "c"))
    c, out, err = run_forced(root, "run_status", ["check", tested, ref, "--at", "20"])
    check(c == 3 and verdict(out) == "check ERROR: tool error: RuntimeError: forced" and "Traceback" not in err,
          f"check: an exception inside the catch exits 3: {c} {verdict(out)!r} {err[-200:]!r}")
    logs = os.path.join(root, "p")
    os.makedirs(logs)
    lp = os.path.join(logs, "g.log")
    write_log(lp, spans_log(THREE))
    c, out, err = run_forced(root, "spans_of", ["pick", lp])
    check(c == 3 and out == ["pick ERROR: tool error: RuntimeError: forced"] and "Traceback" not in err,
          f"pick: an exception inside the catch exits 3: {c} {out} {err[-200:]!r}")


# ---- check: step 2 (the switch) -------------------------------------------------------------------------------------
def with_line(old, new, log=None):
    log = tested_log() if log is None else log
    return [new if l == old else l for l in log]


def test_check_switch(root):
    expect(os.path.join(root, "a"), 2, "check NOT RUN: on line differs: at", "on line F=21 with --at 20",
           log=with_line(ON, "[rb] rung2 on: at np=21 pad=none control=none"))
    log = with_line(ON, "[rb] rung2 on: at np=20 pad=4:0:0x1000 control=none")
    log.insert(fidx(log, 24, 1) + 1, "[rb] rung2 pad applied np=24 user=1 buttons 0000->1000")
    expect(os.path.join(root, "b"), 2, "check NOT RUN: on line differs: pad", "pad 4:0 on the line, --pad 4:1",
           log=log, pad="4:1:0x1000")
    log = with_line(ON, "[rb] rung2 on: at np=20 pad=none control=k")
    log.insert(log.index(LOAD_OK) + 1, CONTROL_K)
    expect(os.path.join(root, "c"), 2, "check NOT RUN: on line differs: control", "control k, --control none",
           log=log, control="none")
    expect(os.path.join(root, "d"), 2, "check NOT RUN: no on line", "no on line",
           log=[l for l in tested_log() if l != ON])
    expect(os.path.join(root, "e"), 2, "check NOT RUN: 2 on lines", "two on lines", log=[ON] + tested_log())
    log = [l for l in tested_log() if l != ON]
    log.insert(0, "[rb] rung2 refused: F not an integer")
    expect(os.path.join(root, "f"), 2, "check NOT RUN: rung 2 refused: F not an integer",
           "a refused line and no on line: the refusal is named (S5 m3)", log=log)


def test_check_pad_as_numbers(root):
    log = with_line(ON, "[rb] rung2 on: at np=20 pad=4:2:0x1000 control=none")
    log.insert(fidx(log, 24, 1) + 1, "[rb] rung2 pad applied np=24 user=2 buttons 0000->1000")
    expect(root, 0, PASS_LINE, "--pad 4:2:4096 against pad=4:2:0x1000 (numbers, S5 m7)", log=log, pad="4:2:4096")


# ---- check: steps 3 and 4 (status, the load) -----------------------------------------------------------------------
def test_check_load(root):
    def no_load(log):
        return [l for l in log if l not in (LOAD_OK, RESTORE_OK, TOTALS)]
    expect(os.path.join(root, "a"), 2, "check NOT RUN: load refused: kSitesDiffer", "-> kSitesDiffer",
           log=with_line(LOAD_OK, "[rb] rung2 load np=20 at np=28 n=15 -> kSitesDiffer"))
    expect(os.path.join(root, "b"), 2, "check NOT RUN: load refused: not in ring", "-> refused not in ring",
           log=with_line(LOAD_OK, "[rb] rung2 load np=20 at np=28 n=15 -> refused not in ring"))
    expect(os.path.join(root, "c"), 2, "check NOT RUN: no restore ok after the load", "kOk but no restore ok",
           log=[l for l in tested_log() if l != RESTORE_OK])
    log = with_line(ON, "[rb] rung2 on: at np=20 pad=4:1:0x1000 control=none")
    expect(os.path.join(root, "d"), 2, "check NOT RUN: no pad applied line", "--pad with no pad applied line",
           log=log, pad="4:1:0x1000")
    expect(os.path.join(root, "e"), 2, "check NOT RUN: no control k line", "--control k with no control line",
           log=with_line(ON, "[rb] rung2 on: at np=20 pad=none control=k"), control="k")
    log = no_load(tested_log())
    log.append(TOTALS_F_NOT_SEEN)
    expect(os.path.join(root, "f"), 2, "check NOT RUN: no load: F not seen", "no load line, the host test's totals",
           log=log)
    log = no_load(tested_log())
    log.insert(5, "[rb] rung2 snapshot np=20 refused: F+8 beyond the recording")
    expect(os.path.join(root, "g"), 2, "check NOT RUN: no load: F+8 beyond the recording",
           "no load line, a snapshot refused line", log=log)
    expect(os.path.join(root, "h"), 2, "check NOT RUN: no load: no totals line", "no load line and no totals line",
           log=no_load(tested_log()))


def test_check_control_k_pass(root):
    log = with_line(ON, "[rb] rung2 on: at np=20 pad=none control=k")
    log.insert(log.index(LOAD_OK) + 1, CONTROL_K)
    expect(root, 0, PASS_LINE, "--control k with its line", log=log, control="k")


def test_check_status(root):
    expect(os.path.join(root, "a"), 1, "check FAIL: run status failed (exit code 71); load: kOk",
           "status failed with a kOk load", status=STATUS_FAILED)
    expect(os.path.join(root, "b"), 1, "check FAIL: run status failed (exit code 71); load: none",
           "status failed with no load line", status=STATUS_FAILED,
           log=[l for l in tested_log() if l not in (LOAD_OK, RESTORE_OK)])
    # R414 I1: a death leaves CRT-buffered rows cut at a 4096-byte flush and a cut last log line; the death decides
    tested, ref = pair(os.path.join(root, "c"), status=STATUS_FAILED)
    p = os.path.join(tested, "out", "digest.d4d")
    with open(p, "rb") as f:
        data = f.read()
    with open(p, "wb") as f:
        f.write(data[:-5])
    c, out = run_check(tested, ref)
    check(c == 1 and verdict(out) == "check FAIL: run status failed (exit code 71); load: kOk",
          f"status failed with digest.d4d cut 5 bytes: {c} {verdict(out)!r}")
    log = tested_log()
    log[-1] = log[-1].split(" bytes=")[0]
    expect(os.path.join(root, "d"), 1, "check FAIL: run status failed (exit code 71); load: kOk",
           "status failed with the log's last frame line cut", status=STATUS_FAILED, log=log)
    # R414 m2: no status line in the tested run_result.txt is NOT RUN, never a FAIL on "unknown"
    tested, ref = pair(os.path.join(root, "e"), status=STATUS_OK.replace("status ok\n", ""))
    p = os.path.join(tested, "out", "run_result.txt")
    c, out = run_check(tested, ref)
    check(c == 2 and verdict(out) == f"check NOT RUN: no status line in {p}",
          f"the tested run_result.txt without a status line: {c} {verdict(out)!r}")


# ---- check: step 6 (the window) -------------------------------------------------------------------------------------
def test_check_window_seen(root):
    log = tested_log()
    del log[fidx(log, 25, 1)]
    expect(os.path.join(root, "a"), 2, "check NOT RUN: window not seen: np 25 (rerun)", "re-run frame line 25 missing",
           log=log)
    log = tested_log()
    del log[fidx(log, 19, 0)]
    expect(os.path.join(root, "b"), 2, "check NOT RUN: window not seen: np 19 (first)",
           "first-pass frame line 19 missing", log=log)


def test_check_window_first_pass(root):
    log = tested_log()
    log.insert(log.index(LOAD_OK), events(27))
    out = expect(os.path.join(root, "a"), 2, "check NOT RUN: window not clean: 1 lines", "events closed_np=27 first",
                 log=log)
    check(any(events(27) in l for l in out), f"the tainting line is printed: {out[-2:]}")
    log = tested_log()
    log.insert(fidx(log, 24, 0) + 1, HEAPSEG_P)
    expect(os.path.join(root, "b"), 2, "check NOT RUN: window not clean: 1 lines", "heapseg-p between 24 and 25",
           log=log)
    log = tested_log()
    log[fidx(log, 19, 0)] = frame(14, 19, det=920)
    expect(os.path.join(root, "c"), 2, "check NOT RUN: window not clean: 1 lines", "det=920 on np 19 (taints 18, 19)",
           log=log)
    log = tested_log()
    log.insert(log.index(LOAD_OK), events(29))
    log[fidx(log, 18, 0)] = frame(13, 18, det=1)
    expect(os.path.join(root, "d"), 0, PASS_LINE, "clean control: events 29 and det on np 18 (17, 18)", log=log)


def test_check_window_rerun(root):
    log = tested_log()
    log.insert(fidx(log, 24, 1) + 1, HEAPSEG_P)
    out = expect(os.path.join(root, "a"), 1, "check FAIL: re-run window not clean: 1 lines",
                 "heapseg-p between re-run 24 and 25", log=log)
    check(any(HEAPSEG_P in l for l in out), f"the re-run tainting line is printed: {out[-2:]}")
    log = tested_log()
    log.insert(log.index(RESTORE_OK) + 1, events(27))
    expect(os.path.join(root, "b"), 1, "check FAIL: re-run window not clean: 1 lines", "events 27 after the kOk line",
           log=log)
    log = tested_log()
    log.insert(log.index(TOTALS) + 1, events(28))
    expect(os.path.join(root, "c"), 0, PASS_LINE, "clean control: events 28 after the totals line", log=log)
    # R414 m3 (a): the re-run slice ends at the re-run's own frame line of F+8, not at the totals line
    log = tested_log()
    log.insert(fidx(log, 28, 1) + 1, HEAPSEG_P)
    expect(os.path.join(root, "d"), 0, PASS_LINE, "heapseg-p between the re-run's np 28 and the totals line", log=log)


def lost_log(after):
    """T18 review T's probe cases L and L2: the totals line printed at Finish after a lost line in the re-run."""
    log = tested_log()
    log.remove(TOTALS)
    log.insert(fidx(log, 22, 1) + 1, "[rb] rung2 lost: expected np=23 got np=22")
    return log + after + [TOTALS]


def test_check_hold(root):
    """T19 Step 6a, step 4c (ledger R429, R430 (2)): one hold line, after restore ok, before the totals, b = 8."""
    expect(os.path.join(root, "none"), 1, "check FAIL: hold line: 0 seen", "no hold line",
           log=[l for l in tested_log() if l != HOLD])
    log = tested_log()
    log.insert(log.index(HOLD), HOLD)
    expect(os.path.join(root, "two"), 1, "check FAIL: hold line: 2 seen", "two hold lines", log=log)
    for b in (7, 9):  # the pair kills a b < 8 (and a b > 8) mutant
        expect(os.path.join(root, f"b{b}"), 1, f"check FAIL: hold covered {b} boundaries", f"boundaries={b}",
               log=with_line(HOLD, HOLD.replace("boundaries=8", f"boundaries={b}")))
    log = tested_log()
    log.remove(HOLD)
    log.insert(log.index(TOTALS) + 1, HOLD)
    expect(os.path.join(root, "late"), 1, "check FAIL: hold line out of order", "the hold line after the totals",
           log=log)
    log = tested_log()
    log.remove(HOLD)
    log.insert(log.index(RESTORE_OK), HOLD)
    expect(os.path.join(root, "early"), 1, "check FAIL: hold line out of order", "the hold line before restore ok",
           log=log)
    log = with_line(HOLD, "[rb] rung2 hold: boundaries=8 cri=8 audio=8")  # limiter= missing
    i = log.index("[rb] rung2 hold: boundaries=8 cri=8 audio=8") + 1
    expect(os.path.join(root, "bad"), 2, f"check NOT RUN: tested game.log line {i} out of form (hold line)",
           "a malformed hold line (step 3b)", log=log)
    log = lost_log([frame(25, 30)])
    log.remove(HOLD)
    check(not any(l.startswith("[rb] rung2 hold") for l in log), "the lost fixture holds no hold line")
    expect(os.path.join(root, "lost"), 1, "check FAIL: rung 2 lost: expected np=23 got np=22",
           "lost with no hold line: still the 4b verdict", log=log)


def test_check_lost(root):
    lost = "check FAIL: rung 2 lost: expected np=23 got np=22"
    expect(os.path.join(root, "L"), 1, lost, "lost, totals at Finish, heapseg-p at np 31/32 (not 'not clean')",
           log=lost_log([frame(25, 30), frame(26, 31), HEAPSEG_P, frame(27, 32)]))
    expect(os.path.join(root, "L2"), 1, lost, "lost, totals at Finish, clean (never a PASS)",
           log=lost_log([frame(25, 30)]))
    # R417 N2 (#1118): the failure lost detects changes step 4's inputs (the pad line printed twice when the re-run
    # repeats the pad's frame, or never when it skips it; no totals line when Finish times out), so lost is judged
    # before those checks. Shapes from the review's probe P6 (rv1/probe_lostpad.py): pad j=2 user=2, F+j = 22.
    on_pad = "[rb] rung2 on: at np=20 pad=2:2:0x1000 control=none"
    pad_line = "[rb] rung2 pad applied np=22 user=2 buttons 0000->1000"

    def lost_pad_log(n_pads):
        log = lost_log([frame(25, 30)])
        log = with_line(ON, on_pad, log)
        for i in range(n_pads):
            log.insert(fidx(log, 22, 1) + 1 + i, pad_line)
        return log

    expect(os.path.join(root, "L3"), 1, lost, "lost, --pad at the lost frame, the pad line printed twice",
           log=lost_pad_log(2), pad="2:2:4096")
    expect(os.path.join(root, "L4"), 1, lost, "lost, --pad, the re-run skipped the pad's frame: no pad line",
           log=lost_pad_log(0), pad="2:2:4096")
    log = lost_log([frame(25, 30)])
    log.remove(TOTALS)
    check(not any(l.startswith("[rb] rung2 totals:") for l in log), "L5's fixture holds no totals line")
    expect(os.path.join(root, "L5"), 1, lost, "lost, Finish timed out: no totals line after the restore", log=log)


# ---- pick ---------------------------------------------------------------------------------------------------------
def spans_log(spans, after=None, over=None, six=0, k3=()):
    """Frame lines of each span (first np, count), n = 1.., a list stop line (6=six) after each span. after: {np:
    [lines placed right after that np's frame line]} (the first span holding np); over: {np: frame() keyword args};
    k3: nps whose frame line carries kind3_miss=1 and the suffix."""
    after, over, lines = after or {}, over or {}, []
    for first, count in spans:
        for n in range(1, count + 1):
            np = first + n - 1
            lines.append(frame(n, np, k3=1 if np in k3 else 0, **over.get(np, {})))
            lines += after.get(np, [])
        lines.append(LIST_STOP_TMPL.format(six=six))
    return lines


THREE = [(100, 40), (200, 40), (300, 40)]


def run_pick(root, logs, ends=("mixed",)):
    os.makedirs(root, exist_ok=True)
    paths = []
    for i, lines in enumerate(logs):
        p = os.path.join(root, f"g{i}.log")
        write_log(p, lines, ends[i % len(ends)])
        paths.append(p)
    p = subprocess.run([sys.executable, "-I", "-B", TOOL, "pick"] + paths, capture_output=True, text=True,
                       timeout=120)
    return p.returncode, p.stdout.splitlines()


DISQ0 = "disq log=1 events=0 heapseg=0 evict=0 heapseg-p=0 round_crossed=0 not_loadable=0 det=0 overflow=0"


def disq(i=1, **kw):
    f = dict(events=0, heapseg=0, evict=0, heapseg_p=0, round_crossed=0, not_loadable=0, det=0, overflow=0)
    f.update(kw)
    return (f"disq log={i} events={f['events']} heapseg={f['heapseg']} evict={f['evict']} "
            f"heapseg-p={f['heapseg_p']} round_crossed={f['round_crossed']} not_loadable={f['not_loadable']} "
            f"det={f['det']} overflow={f['overflow']}")


def test_pick_clean(root):
    # N = 120 frame lines; third i: lo = 40i, hi = 40(i+1), mid = lo + 20: j = 20, 60, 100 = the 21st line of each
    # span, n = 21, np 120, 220, 320. Eligible per span: n 2..32 (F + 8 = n 40 the span's last) = 31, x 3 = 93.
    code, out = run_pick(root, [spans_log(THREE)])
    want = ["rb_rung2_compare pick: logs=1 frame_lines=120 spans=3 eligible=93", DISQ0,
            "reason6 log=1 list_stop_6=0 heapseg_fight1=0",
            "pick third=1 F=120 index=20 window=120..128", "pick third=2 F=220 index=60 window=220..228",
            "pick third=3 F=320 index=100 window=320..328"]
    check(code == 0 and out == want, f"pick clean, 3 spans of 40: {code} {out}")
    code, out = run_pick(os.path.join(root, "crlf"), [spans_log(THREE)], ends=("crlf",))
    check(code == 0 and out == want, f"pick clean, CRLF: {code} {out}")
    code, out = run_pick(os.path.join(root, "lf"), [spans_log(THREE)], ends=("lf",))
    check(code == 0 and out == want, f"pick clean, LF: {code} {out}")


def third2(root, name, want_F, want_disq=None, **kw):
    """Runs pick on THREE with kw for spans_log; asserts third 2's line (F at index 40 + F - 200) and exit 0."""
    os.makedirs(os.path.join(root, name), exist_ok=True)
    code, out = run_pick(os.path.join(root, name), [spans_log(THREE, **kw)])
    line = f"pick third=2 F={want_F} index={40 + want_F - 200} window={want_F}..{want_F + 8}"
    check(code == 0 and line in out, f"pick, {name}: third 2 = {want_F}: {code} {out[3:]}")
    if want_disq is not None:
        check(want_disq in out, f"pick, {name}: {want_disq}: {out[1:3]}")


def test_pick_disqualifiers(root):
    # a taint at np t excludes every F with t in F-1..F+8, i.e. F in t-8..t+1; third 2's base pick is F = 220
    third2(root, "events F-1", 221, disq(events=1), after={225: [events(219)]})
    third2(root, "events F+8", 230, disq(events=1), after={225: [events(228)]})
    third2(root, "events F-2 (outside)", 220, disq(events=1), after={225: [events(218)]})
    third2(root, "heapseg", 227, disq(heapseg=1), after={224: [HEAPSEG_F1]})  # taints 224, 225
    third2(root, "evict", 227, disq(evict=1), after={224: [EVICT]})
    third2(root, "heapseg-p alone", 227, disq(heapseg_p=1), after={224: [HEAPSEG_P]})
    third2(root, "round crossed", 227, disq(round_crossed=1), after={224: [ROUND]})
    third2(root, "not_loadable", 226, disq(not_loadable=1), over={224: dict(nl=3)})  # taints 224
    third2(root, "overflow on F+9", 231, disq(overflow=1), over={229: dict(overflow=1)})  # taints 228, 229
    third2(root, "det on F", 222, disq(det=1), over={220: dict(det=920)})  # taints 219, 220
    third2(root, "det on F+9", 231, disq(det=1), over={229: dict(det=920)})  # taints 228, 229
    third2(root, "det on F+10 (outside)", 220, disq(det=1), over={230: dict(det=920)})  # taints 229, 230
    third2(root, "positional between F-2 and F-1", 221, disq(heapseg_p=1), after={218: [HEAPSEG_P]})  # 218, 219


def test_pick_kind3_not_a_disqualifier(root):
    third2(root, "kind3_miss in the window", 220, DISQ0, k3=set(range(219, 230)))
    lines = spans_log(THREE, k3={221})
    check(any(l.endswith(K3_SUFFIX) for l in lines) and any(l.endswith("nv=44172)") for l in lines),
          "both frame-line generations are in the kind3 fixture (precondition)")


def test_pick_span_crossing(root):
    # spans np 100..139, 140..179, 180..219 (the next span's np carries on). Taints 128 (F 120..129) and 137
    # (F 129..138) leave only F 139 untainted at j >= 20 in span 1, and its F + 8 = 147 lies in span 2: the span rule
    # alone excludes it. Next eligible: span 2's n = 1 (np 140) is not (n >= 2), 141 is.
    logs = [spans_log([(100, 40), (140, 40), (180, 40)], after={110: [events(128), events(137)]})]
    code, out = run_pick(root, logs)
    check(code == 1 and "pick third=1 none at or after the middle; next eligible after the third: F=141" in out,
          f"pick: a window across a span end is not eligible: {code} {out[3:]}")


def test_pick_span_first_line(root):
    # spans of 20, 40, 60: N = 120, third 1 mid j = 20 = span 2's n = 1 (np 200), third 2 mid j = 60 = span 3's n = 1
    # (np 300): both not eligible, the picks are the next lines; third 3 mid j = 100 = span 3 index 40 (np 340).
    code, out = run_pick(root, [spans_log([(100, 20), (200, 40), (300, 60)])])
    want = ["pick third=1 F=201 index=21 window=201..209", "pick third=2 F=301 index=61 window=301..309",
            "pick third=3 F=340 index=100 window=340..348"]
    check(code == 0 and out[3:] == want, f"pick: F at a span's first line (n=1) is not eligible: {code} {out[3:]}")


def test_pick_none_in_third(root):
    # taints 228 (F 220..229) and 231 (F 223..232): span 2's eligible F 201..231 at j >= 60 (np >= 220) all gone;
    # the next eligible after the third (j >= 80) is span 3's n = 2, np 301.
    code, out = run_pick(root, [spans_log(THREE, after={210: [events(228), events(231)]})])
    check(code == 1 and out[3:] == ["pick third=1 F=120 index=20 window=120..128",
                                    "pick third=2 none at or after the middle; next eligible after the third: F=301",
                                    "pick third=3 F=320 index=100 window=320..328"],
          f"pick: a third with no eligible F inside it: {code} {out[3:]}")
    code, out = run_pick(os.path.join(root, "none"), [spans_log([(100, 8)])])
    none = "none at or after the middle; next eligible after the third: F=none"
    check(code == 1 and out[0] == "rb_rung2_compare pick: logs=1 frame_lines=8 spans=1 eligible=0"
          and out[3:] == [f"pick third={t} {none}" for t in (1, 2, 3)], f"pick: no eligible F at all: {code} {out}")
    # R414 m4: the thirds' upper edge (hi exclusive): third 2 is j 60..79 (np 220..239, all tainted); j = 80 (np 240)
    # is eligible and belongs to third 3's range of the next-eligible search, never to third 2's pick
    code, out = run_pick(os.path.join(root, "edge"), [spans_log([(100, 40), (200, 60), (300, 20)],
                                                                after={210: [events(228), events(238)]})])
    check(code == 1 and "pick third=2 none at or after the middle; next eligible after the third: F=240" in out,
          f"pick: the third's upper edge is exclusive: {code} {out[3:]}")


def test_pick_three_logs(root):
    logs = [spans_log(THREE), spans_log(THREE, after={224: [HEAPSEG_P]}), spans_log(THREE)]
    code, out = run_pick(root, logs, ends=("mixed", "crlf", "lf"))
    check(code == 0 and out[0] == "rb_rung2_compare pick: logs=3 frame_lines=120 spans=3 eligible=82"
          and "pick third=2 F=227 index=67 window=227..235" in out and disq(2, heapseg_p=1) in out,
          f"pick: the second log's heapseg-p moves the pick (M2 (c)): {code} {out}")
    bad = spans_log([(100, 40), (200, 40), (301, 40)])
    code, out = run_pick(os.path.join(root, "x"), [spans_log(THREE), spans_log(THREE), bad])
    check(code == 2 and out and "malformed: log 3" in out[-1], f"pick: logs whose frame lines differ: {code} {out}")


def test_pick_reason6(root):
    lines = spans_log(THREE[:2], six=4, after={110: [HEAPSEG_F1, HEAPSEG_F1], 210: [HEAPSEG_F1, HEAPSEG_F1],
                                               215: [HEAPSEG_F0]})
    code, out = run_pick(root, [lines])
    check("reason6 log=1 list_stop_6=8 heapseg_fight1=4" in out and disq(heapseg=5) in out,
          f"pick reason6: two list stops 6=4, four fight=1 heapseg lines: {code} {out[:3]}")


def test_pick_malformed(root):
    lines = spans_log(THREE)
    lines[50] = frame(10, 210)  # span 2's n=10 holds np 209; the line before is n=9 np 208: np jumps by 2
    code, out = run_pick(root, [lines])
    check(code == 2 and out and "malformed: frame line 51 breaks its span" in out[-1], f"np jumps by 2: {code} {out}")
    code, out = run_pick(os.path.join(root, "e"), [[ON, LIST_STOP_REAL]])
    check(code == 2 and out and "malformed: no frame line" in out[-1], f"a log with no frame lines: {code} {out}")
    p = subprocess.run([sys.executable, "-I", "-B", TOOL, "pick", os.path.join(root, "absent.log")],
                       capture_output=True, text=True, timeout=120)
    check(p.returncode == 2, f"an unreadable log: exit 2: {p.returncode} {p.stdout}")


# ---- pins: the C++ literals -----------------------------------------------------------------------------------------
def cpp_literal_after(text, anchor):
    """The C++ string literal (adjacent pieces joined) that follows `anchor` in `text`, or None."""
    at_ = text.find(anchor)
    if at_ < 0:
        return None
    m = re.match(r'\s*((?:"(?:[^"\\]|\\.)*"\s*)+)', text[at_ + len(anchor):])
    return "".join(re.findall(r'"((?:[^"\\]|\\.)*)"', m.group(1))) if m else None


def pinned(rel, anchor):
    """The literal after `anchor` in REPO/rel (CRLF made LF first, S5 m4), with the anchor checked to occur once."""
    text = read_text(os.path.join(REPO, rel))
    n = text.count(anchor)
    check(n == 1, f"pin anchor occurs exactly once in {rel} ({n}): {anchor!r}")
    return cpp_literal_after(text, anchor) if n == 1 else None


KNOWN_SPECS = ("{}", "{:08X}", "{:X}", "{:04X}", "%u", "%llu", "%lld", "%zu", "%d", "%s", "%X", "%02X", "%05X",
               "%08llX", "%016llX")
HEX_WIDTHS = {"{:08X}": "08X", "{:X}": "X", "{:04X}": "04X", "%X": "X", "%02X": "02X", "%05X": "05X", "%08llX": "08X",
              "%016llX": "016X"}
SPEC_RE = re.compile(r"\{[^{}]*\}|%[-+ #0]*\d*(?:ll|l|z|h)?[a-zA-Z%]")


def render(fmt, samples, name):
    """fmt with each placeholder replaced by its sample (one sample per placeholder); an unknown spec or a count that
    differs is a failing check, never a silent pass."""
    specs = SPEC_RE.findall(fmt or "")
    unknown = [s for s in specs if s not in KNOWN_SPECS]
    check(fmt is not None and not unknown and len(specs) == len(samples),
          f"render {name}: specs known and one sample each: unknown {unknown}, {len(specs)} specs, {len(samples)}")
    if fmt is None or unknown or len(specs) != len(samples):
        return ""
    it = iter(samples)

    def one(m):
        s, v = m.group(0), next(it)
        if s in HEX_WIDTHS:
            return format(v, HEX_WIDTHS[s])
        return str(v)
    return SPEC_RE.sub(one, fmt)


def tool_module():
    return load_module(TOOL, "rb_rung2_compare_for_test")


def parsed(tool, line):
    r = tool.parse_line(line)
    return r if r is not None else (None, {})


def test_pins_host_test_lines(root):
    tool = tool_module()
    rel = os.path.relpath(HOST_TEST, REPO)
    on1 = pinned(rel, "Check(OnLine(c) == ")
    check(on1 == "[rb] rung2 on: at np=100 pad=4:2:0x1000 control=k", f"host test on line (pad, control k): {on1}")
    check(parsed(tool, on1 or "") == ("on", {"F": 100, "pad": (4, 2, 0x1000), "control": "k"}),
          f"the tool parses the host test's on line to F 100, pad 4:2:0x1000, control k: {parsed(tool, on1 or '')}")
    on2 = pinned(rel, "Check(OnLine(d) == ")
    check(parsed(tool, on2 or "") == ("on", {"F": 5, "pad": None, "control": "none"}),
          f"the tool parses the host test's on line (none, none): {parsed(tool, on2 or '')}")
    rep = pinned(rel, "Check(ReportLine(101, r, t, false, false) ==\n              ")
    check(rep == "[rb] rung2 report np=101 pages_differ=2 stacks_differ=1 block_differ=0 keys=0x8357B:heap,"
                 "0xA0001:phys" and tool.is_printed(rep), f"the host test's report line is printed by check: {rep}")
    for anchor, loaded, refused in (("Check(TotalsLine(s, 3) == ", 1, "none"),
                                    ("Check(TotalsLine(n, 0) == ", 0, "F not seen"),
                                    ("Check(TotalsLine(r, 0) == ", 0, "audio callback pending")):
        t = pinned(rel, anchor)
        check(parsed(tool, t or "") == ("totals", {"loaded": loaded, "refused": refused}),
              f"the tool parses the host test's totals line {t!r} to loaded {loaded} refused {refused}")
    check(pinned(rel, "Check(TotalsLine(n, 0) == ") == TOTALS_F_NOT_SEEN, "TOTALS_F_NOT_SEEN is the host test's line")
    check(pinned(rel, "Check(TotalsLine(s, 3) == ").replace("max=3", "max=0") == TOTALS, "TOTALS is its form")
    ok = pinned(rel, "const std::string kOkLine = ")
    check(ok is not None and ok.startswith("log:0:") and parsed(tool, ok[len("log:0:"):]) == ("restore_ok", {})
          and ok[len("log:0:"):] == RESTORE_OK, f"kOkLine without log:0: is the restore ok line: {ok}")


def test_pins_source_formats(root):
    tool = tool_module()
    rdg = "src/rollback/rb_driver_glue.cpp"
    k3 = pinned(rdg, "std::snprintf(kind3, sizeof kind3, ")
    suffix = render(k3, [0x8357A, "gpu_commands"], "kind3 suffix")
    check(suffix == K3_SUFFIX, f"the kind3 suffix renders as the real line's: {suffix!r}")
    fl = pinned(rdg, 'l.log.kind3_thread != nullptr ? l.log.kind3_thread : "none");\n  }\n  REXLOG_INFO(\n      ')
    samples = [5, 105, 4, 700, 2, 1, 3, 0, 0, 30, 7, 920, 0, 0, 0, 0, 0, 0, 64, 110300, 2688, 21200, 42240, 44172]
    line = render(fl, samples + [suffix], "frame line")
    check(parsed(tool, line) == ("frame", {"n": 5, "np": 105, "overflow": 2, "kind3_miss": 1, "not_loadable": 3,
                                           "det": 920}), f"frame line with the suffix parses: {parsed(tool, line)}")
    line = render(fl, samples[:5] + [0] + samples[6:] + [""], "frame line, no suffix")
    check(parsed(tool, line)[0] == "frame" and parsed(tool, line)[1].get("kind3_miss") == 0,
          f"frame line without the suffix parses: {line}")
    ev = pinned("src/rollback/rb_list_glue.cpp", "int64_t(doa4::np::CurrentFrame()) - 1 : -1;\n    REXLOG_INFO(")
    line = render(ev, [-1] + list(range(1, 13)), "events")
    check(parsed(tool, line) == ("events", {"closed_np": -1}), f"events line closed_np=-1: {parsed(tool, line)}")
    line = render(ev, [27] + list(range(1, 13)), "events 27")
    check(parsed(tool, line) == ("events", {"closed_np": 27}), f"events line closed_np=27: {parsed(tool, line)}")
    ls_anchor = "const ListCounts c = list->Counts();\n  REXLOG_INFO(\n      "
    ls = pinned("src/rollback/rb_list_glue.cpp", ls_anchor)
    nspec = len(SPEC_RE.findall(ls or ""))
    six_at = len(SPEC_RE.findall((ls or "").split(" 6=")[0]))
    line = render(ls, [100 + i for i in range(nspec)], "list stop")
    check(parsed(tool, line) == ("list_stop", {"six": 100 + six_at}), f"list stop 6= parses: {parsed(tool, line)}")
    heap = "src/rollback/rb_heap.cpp"
    hs = pinned(heap, "} else {\n    REXLOG_INFO(")
    line = render(hs, ["+", 0x401F0000, 0x10000, 1, " early=1"], "heapseg +")
    check(parsed(tool, line) == ("heapseg", {"fight": 1}), f"heapseg + fight=1 early=1: {parsed(tool, line)}")
    line = render(hs, ["-", 0x401F0000, 0x10000, 0, ""], "heapseg -")
    check(parsed(tool, line) == ("heapseg", {"fight": 0}), f"heapseg - fight=0: {parsed(tool, line)}")
    ex = pinned(heap, "g_evictions.fetch_add(1, std::memory_order_relaxed);\n    REXLOG_INFO(")
    line = render(ex, [0x401F0000, 0x10000, "process", 1], "evict")
    check(parsed(tool, line) == ("evict", {}), f"heapseg evict: {parsed(tool, line)}")
    hp = pinned(heap, "if (heap == 0 || heap != g_process_heap.load(std::memory_order_acquire)) return;\n"
                      "  REXLOG_INFO(")
    line = render(hp, ["-", 0x40000000, 0x10000, 0], "heapseg-p")
    check(parsed(tool, line) == ("heapseg-p", {}), f"heapseg-p: {parsed(tool, line)}")
    rc = pinned("src/rollback/rb_driver.cpp", "totals_.round_crossed.fetch_add(1, std::memory_order_relaxed);\n"
                                              "    Log(1, ")
    line = render(rc, [25, 5, 26], "round crossed")
    check(parsed(tool, line) == ("round_crossed", {}), f"round crossed: {parsed(tool, line)}")
    glue = "src/rollback/rb_rung2_glue.cpp"
    ld = pinned(glue, "Linef(r == RbLoad::kOk ? 0 : 1, ")
    for res in ("kOk", "kSitesDiffer"):
        line = render(ld, [20, 28, 15, res], "load " + res)
        check(parsed(tool, line) == ("load", {"np": 20, "at": 28, "n": 15, "result": res}),
              f"load line -> {res}: {parsed(tool, line)}")
    lr = pinned(glue, 'why = "device moved";\n  }\n  if (!why.empty()) {\n    sched_.Refused(why);\n    Linef(1, ')
    line = render(lr, [20, 28, 15, "not in ring"], "load refused")
    check(parsed(tool, line) == ("load", {"np": 20, "at": 28, "n": 15, "result": "refused not in ring"}),
          f"load refused line: {parsed(tool, line)}")
    sr = pinned(glue, 'why = "d3d counters not readable";\n  }\n  if (!why.empty()) {\n    sched_.Refused(why);\n    Linef(1, ')
    line = render(sr, [20, "F+8 beyond the recording"], "snapshot refused")
    check(parsed(tool, line) == ("snapshot_refused", {"np": 20, "why": "F+8 beyond the recording"}),
          f"snapshot refused line: {parsed(tool, line)}")
    rf = pinned(glue, "LogOp(2, (")
    check(rf == "[rb] rung2 refused: " and parsed(tool, rf + "F not an integer") == ("refused",
                                                                                     {"why": "F not an integer"}),
          f"refused line: {rf!r}")
    off = pinned(glue, "if (!driver_on) {\n    LogOp(2, ")  # R414 m5: the second refused writer
    check(parsed(tool, off or "") == ("refused", {"why": "driver off"}), f"refused line (driver off): {off!r}")
    lo = pinned(glue, "case rung2::Step::kLost:\n      Linef(1, ")  # R414 m3 (b)
    line = render(lo, [23, 22], "lost")
    check(parsed(tool, line) == ("lost", {"text": "expected np=23 got np=22"}), f"lost line: {parsed(tool, line)}")
    kok = pinned("src/rollback/rb_driver.cpp", "case RbLoad::kOk: return ")  # R414 m5: the name the load line holds
    check(kok == "kOk", f"RbLoadName's kOk: {kok!r}")
    pd = pinned("src/net/np_session.cpp", "&pad_user)) {\n        REXLOG_INFO(")
    line = render(pd, [24, 2, 0, 0x1000], "pad applied")
    check(parsed(tool, line) == ("pad", {"np": 24, "user": 2}), f"pad applied line: {parsed(tool, line)}")
    r2 = "src/rollback/rb_rung2.cpp"
    pt = pinned(r2, "if (c.has_pad) std::snprintf(pad, sizeof pad, ")
    padtext = render(pt, [4, 2, 0x1000], "on line pad text")
    on = pinned(r2, "char line[160];\n  std::snprintf(line, sizeof line, ")
    line = render(on, [100, padtext, "k"], "on line")
    check(parsed(tool, line) == ("on", {"F": 100, "pad": (4, 2, 4096), "control": "k"}),
          f"on line from the format strings: {line!r} {parsed(tool, line)}")
    ck = pinned(r2, "if (plan.control_k) {\n    ops.log(ops.ctx, 0, ")
    check(ck == CONTROL_K and parsed(tool, ck) == ("control_k", {}), f"control k line: {ck!r}")
    ro = pinned(r2, "if (plan.has_pad) ops.arm_pad(ops.ctx);\n  ops.log(ops.ctx, 0, ")
    check(ro == RESTORE_OK and parsed(tool, ro) == ("restore_ok", {}), f"restore ok line: {ro!r}")
    # T19 Step 6a: the hold line (np_det_middleware.cpp) and the D3D counters line (rb_rung2_glue.cpp, ledger A13)
    hl = pinned("src/net/np_det_middleware.cpp", "doa4::rb::rewind::TheHold().Finish();\n    REXLOG_INFO(")
    line = render(hl, [8, 8, 8, 0], "hold")
    check(line == HOLD and parsed(tool, line) == ("hold", {"b": 8}), f"hold line: {line!r} {parsed(tool, line)}")
    line = render(hl, [7, 6, 5, 4], "hold 7")
    check(parsed(tool, line) == ("hold", {"b": 7}), f"hold line boundaries=7: {parsed(tool, line)}")
    d3 = pinned(glue, "return v;\n  };\n  Linef(0, ")
    line = render(d3, [20, 0xD8E, 0xD8E, 0xD8E], "d3d")
    check(line == D3D and parsed(tool, line) == (None, {}) and tool.is_printed(line),
          f"d3d line: printed, not parsed: {line!r}")


def test_pins_fixture_lines_parse(root):
    tool = tool_module()
    for line, kind in ((FRAME_PLAIN, "frame"), (FRAME_K3, "frame"), (LIST_STOP_REAL, "list_stop"), (ON, "on"),
                       (LOAD_OK, "load"), (RESTORE_OK, "restore_ok"), (CONTROL_K, "control_k"), (TOTALS, "totals"),
                       (HEAPSEG_F1, "heapseg"), (HEAPSEG_F0, "heapseg"), (EVICT, "evict"),
                       (HEAPSEG_P, "heapseg-p"), (ROUND, "round_crossed"), (events(3), "events"), (HOLD, "hold"),
                       (D3D, None)):
        check(parsed(tool, line)[0] == kind, f"the fixture line parses as {kind}: {line[:60]}")
    check(parsed(tool, HOLD) == ("hold", {"b": 8}) and tool.is_printed(D3D) and tool.is_printed(HOLD),
          "the hold line's b=8; the hold and d3d lines are printed")
    check(parsed(tool, FRAME_K3)[1].get("kind3_miss") == 1 and parsed(tool, FRAME_PLAIN)[1].get("np") == 2851,
          "the two frame generations parse to their values")
    check(parsed(tool, LIST_STOP_REAL) == ("list_stop", {"six": 4}), "the real list stop line's 6=4")


SDK_EXPORTS = (('extern "C" bool rex_audio_lockstep_get(', "g_callback_budget.load()"),
               ('extern "C" bool rex_audio_lockstep_set(', "LockstepSetAllowed"))


LOCK_NEEDLES = (r"g_audio_mutex|\bg_mu\b|\block_\b|lock_guard|unique_lock|scoped_lock|shared_lock|\.lock\(|try_lock"
                r"|[Mm]utex")


def held_locks(body):
    """Every lock form the text holds (R417 N1): R190's three locks (g_audio_mutex, np_det_lanes' g_mu,
    XmaContext::lock_), each RAII form, a .lock() or try_lock call, and any name holding mutex/Mutex."""
    return re.findall(LOCK_NEEDLES, body)


def sdk_audio_path():
    """The SDK is REXSDK_DIR, else sdk-rbk-rx13 beside the worktree (the host runners' rule)."""
    sdk = os.environ.get("REXSDK_DIR") or os.path.join(os.path.dirname(REPO), "sdk-rbk-rx13")
    return os.path.join(sdk, "src", "kernel", "apu.cpp")


def export_body(text, anchor):
    """The export's text from its anchor through its closing brace at column 0, or "" when either is missing."""
    at_ = text.find(anchor)
    end = text.find("\n}", at_) if at_ >= 0 else -1
    return text[at_:end + 2] if at_ >= 0 and end >= 0 else ""


def test_sdk_exports_take_no_lock(root):
    """R414 C-1: the two rung 2 exports run on the cut's owner inside a held cut, where the audio worker can hold
    g_audio_mutex at its gated WaitScope leave until CutEnd (ledger R190's lock rule): neither body takes a lock. The
    SDK is REXSDK_DIR, else sdk-rbk beside the worktree (the host runners' rule); a missing file or export FAILs.
    R417 N1: held_locks matches every lock form and R190's other locks; a helper with an unrelated name still passes:
    the pin is a tripwire, not proof."""
    path = sdk_audio_path()
    check(os.path.isfile(path), f"the SDK's audio_system.cpp exists: {path}")
    text = read_text(path) if os.path.isfile(path) else ""
    for anchor, control in SDK_EXPORTS:
        n = text.count(anchor)
        check(n == 1, f"export anchor occurs exactly once ({n}): {anchor}")
        body = export_body(text, anchor)
        check(control in body, f"the extracted body holds its positive control {control!r}: {anchor}")
        held = held_locks(body)
        check(body != "" and not held, f"the export body takes no lock: {anchor} holds {held}")


def test_sdk_lock_needles(root):
    """R417 N1: held_locks finds each lock form (the review's P3 scoped_lock on a helper's mutex, shared_lock, R190's
    np_det_lanes g_mu and XmaContext::lock_, a unique_lock on g_audio_mutex), and nothing in the two real export
    bodies as the pin extracts them (whose lock_base, g_audio_lock_base, g_audio_lockstep and LockstepSetAllowed are
    the near misses)."""
    for body in ("std::scoped_lock held(rex::audio::LockstepMutex());", "std::shared_lock s(m);",
                 "std::lock_guard g(g_mu);", "xma->lock_.lock();", "std::unique_lock u(rex::audio::g_audio_mutex);"):
        check(held_locks(body) != [], f"held_locks finds the lock in: {body}")
    for word in ("g_audio_lock_base", "lock_base", "g_audio_lockstep", "LockstepSetAllowed"):
        check(held_locks(word) == [], f"held_locks does not match the near miss {word}: {held_locks(word)}")
    path = sdk_audio_path()
    text = read_text(path) if os.path.isfile(path) else ""
    for anchor, control in SDK_EXPORTS:
        body = export_body(text, anchor)
        check(control in body and "lock_base" in body and held_locks(body) == [],
              f"the real export body holds lock_base and matches no needle: {anchor} {held_locks(body)}")


def test_pins_positive_control(root):
    if os.environ.get("RB_RUNG2_PIN_CONTROL") != "1":
        return
    pinned("src/rollback/rb_rung2.cpp", "this anchor is not in the file (the pin helper's positive control)")


# ---- rows from the branch census (added after the first mutant round: branches and bounds no brief row reached) --
def test_census_check_step1(root):
    tested, ref = pair(os.path.join(root, "a"))
    p = os.path.join(tested, "game.log")
    os.remove(p)
    c, out = run_check(tested, ref)
    check(c == 2 and verdict(out) == f"check NOT RUN: missing {p}", f"a missing game.log: {c} {verdict(out)!r}")
    tested, ref = pair(os.path.join(root, "b"))
    p = os.path.join(tested, "out", "digest.d4d")
    with open(p, "wb") as f:
        f.write(b"D4NPDIG1" + struct.pack("<II", 1, 3) + bytes(20))  # 3 regions announced, 20 bytes of table
    c, out = run_check(tested, ref)
    check(c == 2 and verdict(out) == f"check NOT RUN: partial header in {p}", f"a partial header: {c} {verdict(out)!r}")
    tested, ref = pair(os.path.join(root, "c"))
    p = os.path.join(tested, "out", "run_result.txt")
    os.remove(p)
    c, out = run_check(tested, ref)
    check(c == 2 and verdict(out) == f"check NOT RUN: missing {p}", f"a missing run_result.txt: {c} {verdict(out)!r}")
    ref_rows = rows_for(REF_SEQ)
    ref_rows["sweep"][6][0] = 5  # frame 5 twice in the reference's sweep
    expect(os.path.join(root, "d"), 2, "check NOT RUN: reference frames not strictly increasing in sweep.d4s at row 6",
           "a reference frame repeated", ref_rows=ref_rows)
    expect(os.path.join(root, "e"), 2, "check NOT RUN: np 41,42,43 not among the reference's frames in digest.d4d",
           "F + 8 beyond the reference (--at 35, frames 0..40)", F=35)


def test_census_check_step4(root):
    log = tested_log()
    log.insert(log.index(LOAD_OK) + 1, LOAD_OK)
    expect(os.path.join(root, "a"), 2, "check NOT RUN: 2 kOk load lines", "two kOk lines", log=log)
    expect(os.path.join(root, "b"), 2, "check NOT RUN: load line differs: np=20 at np=27", "kOk line at np=27",
           log=with_line(LOAD_OK, "[rb] rung2 load np=20 at np=27 n=15 -> kOk"))
    expect(os.path.join(root, "c"), 2, "check NOT RUN: no totals line after the restore", "no totals line",
           log=[l for l in tested_log() if l != TOTALS])
    expect(os.path.join(root, "d"), 2, "check NOT RUN: no totals line after the restore", "a totals line loaded=0",
           log=with_line(TOTALS, TOTALS.replace("loaded=1", "loaded=0")))
    on = "[rb] rung2 on: at np=20 pad=4:2:0x1000 control=none"
    for name, pads, want in (("two", ["np=24 user=2", "np=24 user=2"], "2 pad applied lines"),
                             ("np", ["np=25 user=2"], "pad applied line differs: np"),
                             ("user", ["np=24 user=1"], "pad applied line differs: user")):
        log = with_line(ON, on)
        for i, p in enumerate(pads):
            log.insert(fidx(log, 24, 1) + 1 + i, f"[rb] rung2 pad applied {p} buttons 0000->1000")
        expect(os.path.join(root, "p" + name), 2, f"check NOT RUN: {want}", f"pad lines: {name}", log=log,
               pad="4:2:0x1000")
    log = with_line(ON, "[rb] rung2 on: at np=20 pad=none control=k")
    log.insert(log.index(LOAD_OK) + 1, CONTROL_K)
    log.insert(log.index(LOAD_OK) + 1, CONTROL_K)
    expect(os.path.join(root, "k"), 2, "check NOT RUN: 2 control k lines", "two control lines", log=log, control="k")
    expect(os.path.join(root, "x"), 2, "check NOT RUN: bad --pad 4:2", "a --pad of two fields", pad="4:2")


def test_census_check_window_edges(root):
    log = tested_log()
    log.insert(log.index(LOAD_OK), events(28))
    expect(os.path.join(root, "a"), 2, "check NOT RUN: window not clean: 1 lines", "events closed_np=28 first (F+8)",
           log=log)
    log = tested_log()
    del log[fidx(log, 28, 0)]
    expect(os.path.join(root, "b"), 2, "check NOT RUN: window not seen: np 28 (first)", "first-pass frame line 28 gone",
           log=log)
    log = tested_log()
    log.insert(log.index(RESTORE_OK) + 1, events(20))
    expect(os.path.join(root, "c"), 1, "check FAIL: re-run window not clean: 1 lines", "re-run events closed_np=20 (F)",
           log=log)
    log = tested_log()
    log.insert(log.index(RESTORE_OK) + 1, events(19))
    expect(os.path.join(root, "d"), 0, PASS_LINE, "re-run events closed_np=19 (F-1, not re-executed)", log=log)
    log = tested_log()
    log.insert(fidx(log, 28, 1), events(28))
    expect(os.path.join(root, "e"), 0, PASS_LINE, "re-run events closed_np=28 inside the slice (F+8)", log=log)
    log = tested_log()
    log[fidx(log, 26, 1)] = frame(21, 26, overflow=1)
    expect(os.path.join(root, "f"), 1, "check FAIL: re-run window not clean: 1 lines", "a re-run frame with overflow",
           log=log)


def test_census_pick(root):
    third2(root, "not_loadable on F+9 (outside)", 220, disq(not_loadable=1), over={229: dict(nl=3)})  # taints 229
    lines = spans_log(THREE)
    lines.insert(5, "[rb] events closed_np=3 va=+0/-0")
    code, out = run_pick(os.path.join(root, "ev"), [lines])
    check(code == 2 and out and "log 1: events line 6 out of form" in out[-1], f"an events line cut short: {out}")
    lines = spans_log(THREE)
    lines[40] = "[rb] list stop: fight frames=40 sealed=39"
    code, out = run_pick(os.path.join(root, "ls"), [lines])
    check(code == 2 and out and "log 1: list stop line 41 out of form" in out[-1], f"a list stop line cut: {out}")
    # a span opened by a list stop line whose first frame line has n=5 (np 200): spans 2; eligible 31 + 32
    lines = spans_log([(100, 40)]) + [frame(n, 195 + n) for n in range(5, 45)] + [LIST_STOP_TMPL.format(six=0)]
    code, out = run_pick(os.path.join(root, "sp"), [lines])
    check(out[:1] == ["rb_rung2_compare pick: logs=1 frame_lines=80 spans=2 eligible=63"],
          f"a span opened by a list stop line, n not 1: {code} {out[:1]}")


# ---- check --owner-table (T19 Step 6b; ledger A12, R430 (1)) --------------------------------------------------------
# The hash pins were computed independently of both parsers (the S5 checker's np_runs/rbk/scratch/T19/s6check/fnv.py;
# FNV-1a 64 of "a" = AF63DC4C8601EC8C) and are the same constants tests/host/rb_owner_table_host_test.cpp pins for the
# C++ parse: "830C5A30 4\n831A7AC4 4\n" -> 6193DD65D74EDD48; first length 8 -> B4C5D146B8B3EEAC; empty ->
# CBF29CE484222325.
PIN_TWO, PIN_TWO_LEN8, PIN_EMPTY = 0x6193DD65D74EDD48, 0xB4C5D146B8B3EEAC, 0xCBF29CE484222325
# rb_owner_table_host_test.cpp kTwoEntryHeader (OwnerWordsHeader of (830C5A30, 4), (831A7AC4, 8)), byte for byte.
TWO_ENTRY_HEADER = bytes([0x44, 0x34, 0x52, 0x42, 0x4F, 0x57, 0x4E, 0x31, 0x02, 0x00, 0x00, 0x00, 0x30, 0x5A, 0x0C, 0x83,
                          0x04, 0x00, 0x00, 0x00, 0xC4, 0x7A, 0x1A, 0x83, 0x08, 0x00, 0x00, 0x00])
# Two entries: 830C5A30 lies in sweep block 85 (frame 21's slot 1: sweep_first 84), 831A7AC4 in block 99 (frame 24's
# slot 3: sweep_first 96), block k at 0x82B70000 + k * 0x10000.
OWNER_TABLE = ("# rung 2's owner table (fixture)\r\n\r\n830C5A30 4 fence | sub_8275D658 | census\r\n"
               "831A7AC4 4 present | sub_82765AE0 | ledger A13 | a bar in the evidence\r\n")
OWNER_LINE = "[rb] owner table: entries=2 bytes=8 hash=6193DD65D74EDD48"
OWNER_ENTRIES = [(0x830C5A30, 4), (0x831A7AC4, 4)]


def words_of(f):
    return [0x100 + f, 0x200 + f]


def write_words(path, entries, rows, magic=b"D4RBOWN1"):
    """owner_words.d4w as np_session.cpp writes it: OwnerWordsHeader, then per row u32 frame (little-endian) and each
    entry's bytes as they lie in guest memory (big-endian words)."""
    b = magic + struct.pack("<I", len(entries))
    for a, ln in entries:
        b += struct.pack("<II", a, ln)
    for f, vals in rows:
        b += struct.pack("<I", f) + b"".join(struct.pack(">I", v) for v in vals)
    with open(path, "wb") as fh:
        fh.write(b)


def sweep_copy(rows):
    return [[r[0], r[1], list(r[2])] for r in rows["sweep"]]


def owner_pair(root, t_rows=None, t_owner=None, t_words=None, r_owner=None, r_words=None, t_log=None, r_log=None,
               table=OWNER_TABLE, skip=(), t_geo=None, t_entries=OWNER_ENTRIES, t_magic=b"D4RBOWN1", geo=SWEEP_GEO):
    """(tested, reference, table path): the PASS pair of test_check_pass, each run with sweep_owner.d4s (by default the
    raw sweep rows: nothing differs), owner_words.d4w (words_of per row) and the owner table line in its game.log.
    geo: both runs' sweep geometry (sweep.d4s and sweep_owner.d4s); t_geo the tested sweep_owner.d4s's alone."""
    t_base, r_base = rows_for(TESTED_SEQ), rows_for(REF_SEQ)
    t_rows = t_rows or t_base
    ref = make_run(os.path.join(root, "ref"), r_base, log=[OWNER_LINE, frame(1, 1)] if r_log is None else r_log,
                   geo=geo)
    tested = make_run(os.path.join(root, "tested"), t_rows, log=[OWNER_LINE] + tested_log() if t_log is None else t_log,
                      geo=geo)
    for who, d, base, own, words, geo, entries, magic in (
            ("tested", tested, t_base, t_owner, t_words, t_geo or geo, t_entries, t_magic),
            ("ref", ref, r_base, r_owner, r_words, geo, OWNER_ENTRIES, b"D4RBOWN1")):
        out = os.path.join(d, "out")
        if f"{who}:sweep_owner" not in skip:
            write_sweep(os.path.join(out, "sweep_owner.d4s"), geo, own if own is not None else sweep_copy(base))
        if f"{who}:owner_words" not in skip:
            write_words(os.path.join(out, "owner_words.d4w"), entries,
                        words if words is not None else [(r[0], words_of(r[0])) for r in base["sweep"]], magic)
    path = os.path.join(root, "table.txt")
    if table is not None:
        with open(path, "w", encoding="utf-8", newline="") as f:
            f.write(table)
    if "ref:game.log" in skip:
        os.remove(os.path.join(ref, "game.log"))
    return tested, ref, path


def run_owner(tested, ref, table, F=20):
    args = [sys.executable, "-I", "-B", TOOL, "check", tested, ref, "--at", str(F), "--owner-table", table]
    p = subprocess.run(args, capture_output=True, text=True, timeout=120)
    return p.returncode, p.stdout.splitlines()


def owner_expect(root, code, line, name, **kw):
    sub = tempfile.mkdtemp(prefix="own_", dir=root)
    tested, ref, table = owner_pair(sub, **kw)
    c, out = run_owner(tested, ref, table)
    check(c == code and verdict(out) == line, f"{name}: want {code} {line!r}, got {c} {verdict(out)!r}: {out[-6:]}")
    return out, (tested, ref, table)


def raw_bump(rows, f, which, slot, by=1000):
    r = rows["sweep"][at(rows["sweep"], f, which)]
    r[2][slot] += by


def words_rows(rows, change=None):
    """[(frame, words)] per sweep row; change(index, frame, words) edits a row's words in place."""
    out = []
    for i, r in enumerate(rows["sweep"]):
        w = words_of(r[0])
        if change:
            change(i, r[0], w)
        out.append((r[0], w))
    return out


def step9_case(word_delta=48, owner_too=False, ref_word=None, tested_word=None):
    """Frame 24's raw slot 3 (block 99: 831A7AC4) differs from the reference in both tested rows (step 8 stays equal);
    the table word differs by word_delta (or ref_word / tested_word), the owner rows as given."""
    t_rows = rows_for(TESTED_SEQ)
    t_owner = sweep_copy(t_rows)
    raw_bump(t_rows, 24, 0, 3)
    raw_bump(t_rows, 24, 1, 3)
    if owner_too:
        t_owner = sweep_copy(t_rows)

    def tw(i, f, w):
        if f == 24 and word_delta is not None:
            w[1] = (w[1] + word_delta) & 0xFFFFFFFF if tested_word is None else tested_word
    kw = {"t_rows": t_rows, "t_owner": t_owner, "t_words": words_rows(t_rows, tw)}
    if ref_word is not None:
        kw["r_words"] = words_rows(rows_for(REF_SEQ), lambda i, f, w: w.__setitem__(1, ref_word) if f == 24 else None)
    return kw


def test_owner_pass_step9(root):
    out, _ = owner_expect(root, 0, PASS_LINE + " (owner table: 1 words masked)", "owner: step 9 masked by a table word",
                          **step9_case())
    want = ["owner masked 831A7AC4 present: step8=0 step9=1 deltas=+48x1", "owner masked: 1 words in 1 row pairs"]
    tab = [l for l in out if l.startswith("owner table: ")]
    check(len(tab) == 1 and tab[0].endswith(" entries=2 hash=6193DD65D74EDD48"), f"owner: the table line: {tab}")
    got = [l for l in out if l.startswith("owner masked")]
    check(got == want, f"owner: the masked lines: {got}")
    check(out.index(tab[0]) < out.index(want[0]) < out.index(verdict(out)), "owner: the owner lines before the verdict")


def test_owner_delta_wraps(root):
    out, _ = owner_expect(root, 0, PASS_LINE + " (owner table: 1 words masked)", "owner: a wrapping delta",
                          **step9_case(ref_word=0xFFFFFFFE, tested_word=0x00000002))
    check("owner masked 831A7AC4 present: step8=0 step9=1 deltas=+4x1" in out,
          f"owner: 0x00000002 - 0xFFFFFFFE = +4: {[l for l in out if l.startswith('owner masked')]}")


def test_owner_negative_delta(root):
    out, _ = owner_expect(root, 0, PASS_LINE + " (owner table: 1 words masked)", "owner: a negative delta",
                          **step9_case(word_delta=-3))
    check("owner masked 831A7AC4 present: step8=0 step9=1 deltas=-3x1" in out,
          f"owner: delta -3: {[l for l in out if l.startswith('owner masked')]}")


def test_owner_outside_the_entry(root):
    # the difference one word outside the entry: the owner hash differs as the raw one does, the words do not
    owner_expect(root, 1, "check FAIL: tested vs reference at 24: sweep block3", "owner: a difference outside the table",
                 **step9_case(word_delta=None, owner_too=True))


def test_owner_files_disagree(root):
    owner_expect(root, 2, "check NOT RUN: owner files disagree: raw block 831A0000 differs at frame 24 with no table "
                          "word differing", "owner: raw differs, owner equal, no word differs",
                 **step9_case(word_delta=None))
    # T19-6 review M1 (probe P1): the same, with entry 1's word (830C5A30, block 85: not a slot of frame 24) +48 at
    # frame 24. Only the words inside the differing slot's block count, so still no table word differs.
    kw = step9_case(word_delta=None)

    def tw(i, f, w):
        if f == 24:
            w[0] += 48
    kw["t_words"] = words_rows(kw["t_rows"], tw)
    owner_expect(root, 2, "check NOT RUN: owner files disagree: raw block 831A0000 differs at frame 24 with no table "
                          "word differing", "owner: a table word differs outside the differing block", **kw)
    t_owner = sweep_copy(rows_for(TESTED_SEQ))
    t_owner[at(t_owner, 24, 0)][2][3] += 1000
    t_owner[at(t_owner, 24, 1)][2][3] += 1000
    owner_expect(root, 2, "check NOT RUN: owner files disagree: owner block 831A0000 differs at frame 24 with the raw "
                          "block equal", "owner: owner differs, raw equal", t_owner=t_owner)


def test_owner_step8(root):
    t_rows = rows_for(TESTED_SEQ)
    t_owner = sweep_copy(t_rows)
    raw_bump(t_rows, 21, 1, 1)  # the re-run row of 21, slot 1: block 85 (830C5A30)
    rerun_i = at(t_rows["sweep"], 21, 1)

    def tw(i, f, w):
        if i == rerun_i:
            w[0] += 48
    out, _ = owner_expect(root, 0, PASS_LINE + " (owner table: 1 words masked)", "owner: step 8 masked",
                          t_rows=t_rows, t_owner=t_owner, t_words=words_rows(t_rows, tw))
    got = [l for l in out if l.startswith("owner masked")]
    check(got == ["owner masked 830C5A30 fence: step8=1 step9=1 deltas=+48x2", "owner masked: 1 words in 2 row pairs"],
          f"owner: step 8 and step 9 counted: {got}")


def test_owner_option_absent(root):
    sub = tempfile.mkdtemp(prefix="abs_", dir=root)
    tested, ref, _ = owner_pair(sub, **step9_case())
    c, out = run_check(tested, ref)
    check(c == 1 and verdict(out) == "check FAIL: tested vs reference at 24: sweep block3"
          and not any(l.startswith("owner ") for l in out), f"owner absent: today's FAIL: {c} {verdict(out)}")
    sub = tempfile.mkdtemp(prefix="abs_", dir=root)
    tested, ref, _ = owner_pair(sub)
    c, out = run_check(tested, ref)
    check(c == 0 and verdict(out) == PASS_LINE, f"owner absent: today's PASS: {c} {verdict(out)}")
    sub = tempfile.mkdtemp(prefix="abs_", dir=root)
    tested, ref, _ = owner_pair(sub, geo=(0x82B80000,) + SWEEP_GEO[1:])  # M3's range check is the option's alone
    c, out = run_check(tested, ref)
    check(c == 0 and verdict(out) == PASS_LINE, f"owner absent: a sweep range other than the table's PASSes: {c} "
          f"{verdict(out)}")
    out, _ = owner_expect(root, 0, PASS_LINE + " (owner table: 0 words masked)", "owner given, nothing differs")
    check("owner masked: 0 words in 0 row pairs" in out, f"owner: the zero summary: {out[-3:]}")


def test_owner_not_run(root):
    nr = "check NOT RUN: "
    rows = [
        ("no line in the tested run", nr + "no owner table line in the tested run", {"t_log": tested_log()}),
        ("no line in the reference", nr + "no owner table line in the reference run", {"r_log": [frame(1, 1)]}),
        ("two lines in the tested run", nr + "2 owner table lines in the tested run",
         {"t_log": [OWNER_LINE, OWNER_LINE] + tested_log()}),  # T19-6 review M2 (probe P2)
        ("a sweep range other than the table's", nr + "owner table: sweep range 82B80000..835B0000 differs from the "
                                                      "table's range 82B70000..835B0000",
         {"geo": (0x82B80000,) + SWEEP_GEO[1:]}),  # T19-6 review M3: a smaller range, every row otherwise equal
        ("a refused line", nr + "owner table refused in the tested run: line 3: malformed",
         {"t_log": ["[rb] owner table refused: line 3: malformed"] + tested_log()}),
        ("lines differ", nr + "owner table lines differ between the runs",
         {"r_log": ["[rb] owner table: entries=2 bytes=12 hash=6193DD65D74EDD48", frame(1, 1)]}),
        ("hash differs from the file", nr + "owner table hash 0000000000000001 differs from the file's "
                                            "6193DD65D74EDD48",
         {"t_log": ["[rb] owner table: entries=2 bytes=8 hash=0000000000000001"] + tested_log(),
          "r_log": ["[rb] owner table: entries=2 bytes=8 hash=0000000000000001", frame(1, 1)]}),
        ("an owner line out of form", nr + "owner table line out of form in the tested run",
         {"t_log": ["[rb] owner table: entries=2 bytes=8 hash=6193dd65d74edd48"] + tested_log()}),
        ("tested sweep_owner missing", nr + "missing " + os.path.join("{t}", "out", "sweep_owner.d4s"),
         {"skip": ("tested:sweep_owner",)}),
        ("reference owner_words missing", nr + "missing " + os.path.join("{r}", "out", "owner_words.d4w"),
         {"skip": ("ref:owner_words",)}),
        ("owner words malformed", nr + "bad magic in " + os.path.join("{t}", "out", "owner_words.d4w"),
         {"t_magic": b"D4RBOWN2"}),
        ("owner words header differs from the file", nr + "owner_words.d4w header differs from the table file in the "
                                                          "tested run",
         {"t_entries": [(0x830C5A30, 8), (0x831A7AC4, 4)],
          "t_words": [(r[0], words_of(r[0]) + [0]) for r in rows_for(TESTED_SEQ)["sweep"]]}),
        ("sweep_owner header differs from sweep.d4s", nr + "sweep_owner.d4s header differs from sweep.d4s in the "
                                                           "tested run",
         {"t_geo": (0x82B70000, 0x835B0000, 0x10000, 4)[:3] + (5,),
          "t_owner": [[r[0], r[1], r[2] + [0]] for r in sweep_copy(rows_for(TESTED_SEQ))]}),
        ("owner frames differ from sweep.d4s", nr + "owner_words.d4w frames differ from sweep.d4s in the tested run",
         {"t_words": [(r[0], words_of(r[0])) for r in rows_for(TESTED_SEQ)["sweep"]][:-1]}),
        ("sweep_owner frames differ from sweep.d4s", nr + "sweep_owner.d4s frames differ from sweep.d4s in the "
                                                          "reference run",
         {"r_owner": sweep_copy(rows_for(REF_SEQ))[1:]}),
        ("the reference game.log missing", nr + "missing " + os.path.join("{r}", "game.log"),
         {"skip": ("ref:game.log",)}),
        ("a table refusal", nr + "owner table: line 2: overlaps line 1",
         {"table": "830C5A30 8 a | w | e\n830C5A34 4 b | w | e\n"}),
        ("a table file missing", nr + "owner table: cannot read {table}", {"table": None}),
    ]
    for name, line, kw in rows:
        sub = tempfile.mkdtemp(prefix="nr_", dir=root)
        tested, ref, table = owner_pair(sub, **kw)
        want = line.format(t=tested, r=ref, table=table)
        c, out = run_owner(tested, ref, table)
        check(c == 2 and verdict(out) == want, f"owner NOT RUN, {name}: want {want!r}, got {c} {verdict(out)!r}")


def test_owner_twin_parse(root):
    tool = tool_module()
    two = "# c\r\n\r\n830C5A30 4 fence | w | e\r\n  # indented\r\n831A7AC4 4 present |  | \r\n"
    entries, h = tool.parse_owner_table(two.encode())
    check(entries == [(0x830C5A30, 4, "fence"), (0x831A7AC4, 4, "present")] and h == PIN_TWO,
          f"twin: two entries, CRLF, comments: {entries} {h:016X}")
    _, h = tool.parse_owner_table(b"830c5a30 4 x | other | other\n831a7ac4 4 y | w | e")
    check(h == PIN_TWO, f"twin: texts and owners not hashed: {h:016X}")
    _, h = tool.parse_owner_table(b"830C5A30 8 fence | w | e\n831A7AC4 4 present | w | e\n")
    check(h == PIN_TWO_LEN8, f"twin: the first length 8: {h:016X}")
    entries, h = tool.parse_owner_table(b"")
    check(entries == [] and h == PIN_EMPTY, f"twin: the empty table: {h:016X}")
    lo, hi = 0x82B70000, 0x835B0000

    def ln(a, n):
        return f"{a:08X} {n:X} o | w | e\n"

    def why(text):
        try:
            tool.parse_owner_table(text.encode())
        except ValueError as e:
            return str(e)
        return "accepted"
    for name, text, want in (
            ("malformed after a comment", "# c\n\nzz\n", "line 3: malformed"),
            ("one ' | ' only", "830C5A30 4 o | w\n", "line 1: malformed"),
            ("a tab", "830C5A30\t4 o | w | e\n", "line 1: malformed"),
            ("not 4-aligned", ln(0x830C5A32, 4), "line 1: address not 4-aligned"),
            ("length 6", ln(0x830C5A30, 6), "line 1: length not a multiple of 4"),
            ("length 4", ln(0x830C5A30, 4), "accepted"), ("length 0", ln(0x830C5A30, 0), "line 1: length out of range"),
            ("length 0x1000", ln(0x830C5000, 0x1000), "accepted"),
            ("length 0x1004", ln(0x830C5000, 0x1004), "line 1: length out of range"),
            ("address = lo", ln(lo, 4), "accepted"), ("lo - 4", ln(lo - 4, 4), "line 1: outside the swept range"),
            ("end = hi", ln(hi - 4, 4), "accepted"), ("end = hi + 4", ln(hi, 4), "line 1: outside the swept range"),
            ("near 0xFFFFF000", ln(0xFFFFF000, 0x1000), "line 1: outside the swept range"),
            ("adjacent", ln(0x830C5A30, 8) + ln(0x830C5A38, 4), "accepted"),
            ("4-byte overlap", ln(0x830C5A30, 8) + ln(0x830C5A34, 8), "line 2: overlaps line 1"),
            ("the lowest earlier line", ln(0x830C5A38, 8) + ln(0x830C5A30, 8) + "# c\n" + ln(0x830C5A34, 8),
             "line 4: overlaps line 1"),
            ("64 entries", "".join(ln(lo + 8 * i, 4) for i in range(64)), "accepted"),
            ("65 entries", "".join(ln(lo + 8 * i, 4) for i in range(65)), "more than 64 entries")):
        check(why(text) == want, f"twin {name}: want {want!r}, got {why(text)!r}")


def test_owner_words_header_literal(root):
    tool = tool_module()
    path = os.path.join(root, "owner_words.d4w")
    with open(path, "wb") as f:
        f.write(TWO_ENTRY_HEADER + struct.pack("<I", 7) + bytes(range(12)))
    w = tool.read_owner_words(path)
    check(w["header"] == ((0x830C5A30, 4), (0x831A7AC4, 8)) and w["rows"] == [(7, struct.pack("<I", 7) + bytes(range(12)))],
          f"the C++ test's header literal decodes: {w}")


def test_pins_owner_lines(root):
    tool = tool_module()
    sess = "src/net/np_session.cpp"
    on = pinned(sess, "for (const doa4::rb::owner::Entry& e : t.entries) bytes += e.length;\n  char line[128];\n"
                      "  std::snprintf(line, sizeof(line), ")
    line = render(on, [2, 8, PIN_TWO], "owner table line")
    check(line == OWNER_LINE and tool.OWNER_ON_RE.match(line) is not None, f"owner table line: {line!r}")
    rf = pinned(sess, "if (!t.ok) {\n    Log(")
    check(rf == tool.OWNER_REFUSED_MARK, f"owner refused line: {rf!r}")


def main():
    tests = [(n, f) for n, f in sorted(globals().items()) if n.startswith("test_") and callable(f)]
    only = os.environ.get("RB_RUNG2_COMPARE_ONLY")
    if only:
        tests = [(n, f) for n, f in tests if only in n]
        print(f"RB_RUNG2_COMPARE_ONLY={only}: {len(tests)} tests")
    for name, fn in tests:
        root = tempfile.mkdtemp(prefix="rbr2_")
        try:
            fn(root)
        except Exception:
            global failures
            failures += 1
            print("FAIL", name, "raised:", flush=True)
            traceback.print_exc()
        finally:
            shutil.rmtree(root, ignore_errors=True)
    print(f"{checks} checks, {failures} failures")
    sys.exit(1 if failures else 0)


if __name__ == "__main__":
    main()
