"""Tests for tools/rb_judge_report.py (rollback load judge, plan T16, task T16b; ledger R281-R283).

  py -3 -I -B tests/tools/test_rb_judge_report.py

Each test writes its log under a temporary root and runs the tool as a subprocess. The point and judge totals lines
are the exact strings tests/host/rb_judge_host_test.cpp pins for rb_judge.cpp's PointLine and TotalsLine (checked
here against that file's text), the other point lines are made in the same form, and the driver's totals line is the
real one of run s4c_rbC (rb_judge_report_s4c_rbC_totals.txt beside this file: that one line, copied from
np_runs/rbk/gate/runs/s4c_rbC/game.log:4158). RB_JUDGE_REPORT_ONLY=<text> runs only the tests whose name holds it.
"""
import importlib.util
import os
import re
import shutil
import subprocess
import sys
import tempfile
import traceback

sys.dont_write_bytecode = True  # the import of the tool must not leave tools/__pycache__ in the tree

HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.dirname(os.path.dirname(HERE))
TOOL = os.path.join(REPO, "tools", "rb_judge_report.py")
HOST_TEST = os.path.join(REPO, "tests", "host", "rb_judge_host_test.cpp")
JUDGE_CPP = os.path.join(REPO, "src", "rollback", "rb_judge.cpp")
REAL_TOTALS = os.path.join(HERE, "rb_judge_report_s4c_rbC_totals.txt")
PREFIX = "[2026-11-27 16:45:15.523] [info] [core] [t13420] "
checks = 0
failures = 0

# rb_judge_host_test.cpp's pinned strings (test_pins_match_the_host_test checks they are that file's text)
PINNED_POINT = ("[rb] judge point i=5 n_F=1234 b_F=96 np_F=777 k=6 skip=none reasons=0x0 present_differ=12 "
                "still_differ=0 stacks_bad=0 block_bad=0 outside_changed=0 putback_bad=0 commit_changed=0 "
                "listed_uncommitted=3 free_running=1 vblank_record=0 host_stack=0 host_pcr=0 outside_fault=0 det=4 "
                "us=81234")
# T17b (ledger R330-R333): the host test's PointLine pin with the two counts kept apart, and an older line (before
# T17b) without them, which must still parse (as 0 and 0).
PINNED_T17B_POINT = ("[rb] judge point i=7 n_F=4321 b_F=112 np_F=888 k=7 skip=none reasons=0x0 present_differ=9 "
                     "still_differ=0 stacks_bad=0 block_bad=0 outside_changed=0 putback_bad=0 commit_changed=0 "
                     "listed_uncommitted=0 free_running=2 vblank_record=1 host_stack=3 host_pcr=0 outside_fault=0 "
                     "det=1 us=201234")
OLD_POINT = ("[rb] judge point i=5 n_F=1234 b_F=96 np_F=777 k=6 skip=none reasons=0x0 present_differ=12 "
             "still_differ=0 stacks_bad=0 block_bad=0 outside_changed=0 putback_bad=0 commit_changed=0 "
             "listed_uncommitted=3 free_running=1 outside_fault=0 det=4 us=81234")
# T17c (ledger R347): the host test's PointLine pin with host_pcr set (right after host_stack=), and a T17b-form line
# (vblank_record and host_stack, no host_pcr) kept as a LITERAL (never derived from a re-pinned string: observation
# #1062), which must still parse with host_pcr 0.
PINNED_T17C_POINT = ("[rb] judge point i=9 n_F=5555 b_F=144 np_F=999 k=2 skip=none reasons=0x0 present_differ=11 "
                     "still_differ=0 stacks_bad=0 block_bad=0 outside_changed=0 putback_bad=0 commit_changed=0 "
                     "listed_uncommitted=0 free_running=1 vblank_record=2 host_stack=3 host_pcr=4 outside_fault=0 "
                     "det=0 us=301234")
T17C_ANCHOR = "test_rb_judge_report.py's fixtures (T17c)\n  Check(la == "
T17B_FORM_POINT = ("[rb] judge point i=7 n_F=4321 b_F=112 np_F=888 k=7 skip=none reasons=0x0 present_differ=9 "
                   "still_differ=0 stacks_bad=0 block_bad=0 outside_changed=0 putback_bad=0 commit_changed=0 "
                   "listed_uncommitted=0 free_running=2 vblank_record=1 host_stack=3 outside_fault=0 det=1 us=201234")
T17B_ANCHOR = "test_rb_judge_report.py's fixtures (T17b)\n  Check(la == "
PINNED_FAIL_TOTALS = ("[rb] judge totals: points=5 executed=3 skipped_round_ended=1 skipped_sites_differ=1 "
                      "per_k=1,0,1,0,0,0,0,1 slow=2 verdict=FAIL why=executed_below_90+k1_below_20+k2_below_20+"
                      "k3_below_20+k4_below_20+k5_below_20+k6_below_20+k7_below_20+k8_below_20+sites_differ "
                      "control=- acted=0")
PINNED_PASS_TOTALS = ("[rb] judge totals: points=200 executed=200 per_k=25,25,25,25,25,25,25,25 slow=0 verdict=PASS "
                      "why=- control=- acted=0")
PASS_TOTALS_TEXT = PINNED_PASS_TOTALS
# An older log's PASS totals line (before T16 fix 1 W2): no control= and acted= fields; read as control=-.
OLD_PASS_TOTALS = PINNED_PASS_TOTALS.replace(" control=- acted=0", "")
STOP = "[rb] judge stopped: "


def why_of(totals):
    """The why token of a totals line, by its name (W2 puts fields after it)."""
    return re.search(r" why=(\S+)", totals).group(1)


def check(cond, what):
    global checks, failures
    checks += 1
    if not cond:
        failures += 1
        print("FAIL", what, flush=True)


def read_text(path):
    with open(path, "rb") as f:
        return f.read().decode("utf-8").replace("\r\n", "\n")


def real_totals():
    lines = read_text(REAL_TOTALS).splitlines()
    return lines[0] if len(lines) == 1 else None


def point(i, k, skip="none", reasons=0, present_differ=3, **counts):
    """A point line in PointLine's form (rb_judge.cpp)."""
    f = dict(present_differ=present_differ, still_differ=0, stacks_bad=0, block_bad=0, outside_changed=0,
             putback_bad=0, commit_changed=0, listed_uncommitted=0, free_running=0, vblank_record=0, host_stack=0,
             host_pcr=0, outside_fault=0, det=0, us=1000)
    f.update(counts)
    return (f"[rb] judge point i={i} n_F={100 + i} b_F={16 * (i + 1)} np_F={50 + i} k={k} skip={skip} reasons=0x{reasons:x} "
            + " ".join(f"{n}={v}" for n, v in f.items()))


def pass_points():
    """200 executed points, k = 1 + (i mod 8); point 5 is the host test's pinned line."""
    return [PINNED_POINT if i == 5 else point(i, 1 + i % 8) for i in range(200)]


def fail_points():
    """The host test's TotalsLine FAIL fixture: k 1 2 3 1 8, skips none round_ended none sites_differ none."""
    ks = (1, 2, 3, 1, 8)
    skips = ("none", "round_ended", "none", "sites_differ", "none")
    return [point(i, ks[i], skips[i]) for i in range(5)]


def run(root, lines, name="game.log"):
    """(exit code, stdout lines, report text or None)."""
    log = os.path.join(root, name)
    out = os.path.join(root, name + ".report.txt")
    with open(log, "w", encoding="utf-8", newline="\n") as f:
        f.write("".join(PREFIX + l + "\n" for l in ["[rb] judge on: every 16 kmax 8 control none"] + lines))
    p = subprocess.run([sys.executable, "-I", "-B", TOOL, log, "--out", out], capture_output=True, text=True)
    rep = read_text(out) if os.path.isfile(out) else None
    return p.returncode, p.stdout.splitlines(), rep


def last(lines):
    return lines[-1] if lines else ""


# ---- the agreement with the C++ side ----------------------------------------------------------------------------
def cpp_literal_after(text, anchor):
    """The C++ string literal (adjacent pieces joined) that follows `anchor` in `text`, or None."""
    at = text.find(anchor)
    if at < 0:
        return None
    m = re.match(r'\s*((?:"(?:[^"\\]|\\.)*"\s*)+)', text[at + len(anchor):])
    return "".join(re.findall(r'"((?:[^"\\]|\\.)*)"', m.group(1))) if m else None


def test_pins_match_the_host_test(root):
    text = read_text(HOST_TEST)
    # T17b: anchored on the comment line before it (the T17b pin's comment ends "fixtures (T17b)")
    check(cpp_literal_after(text, "test_rb_judge_report.py's fixtures\n  Check(la == ") == PINNED_POINT,
          "the pinned point line is the host test's PointLine pin")
    check(cpp_literal_after(text, "Check(lt == ") == PINNED_FAIL_TOTALS, "the FAIL totals line is the host test's pin")
    check(cpp_literal_after(text, "Check(lp == ") == PINNED_PASS_TOTALS, "the PASS totals line is the host test's pin")
    check(point(5, 6, present_differ=12, listed_uncommitted=3, free_running=1, det=4, us=81234)
          .replace("n_F=105 b_F=96 np_F=55", "n_F=1234 b_F=96 np_F=777") == PINNED_POINT,
          "this file's point() makes the pinned line's form")
    check(cpp_literal_after(text, T17B_ANCHOR) == PINNED_T17B_POINT,
          "T17b: the pinned point line with vblank_record and host_stack is the host test's T17b PointLine pin")
    check(OLD_POINT != PINNED_POINT and "vblank_record" not in OLD_POINT and "host_pcr" not in OLD_POINT,
          "T17b: the older line lacks the fields")
    check(cpp_literal_after(text, T17C_ANCHOR) == PINNED_T17C_POINT,
          "T17c: the pinned point line with host_pcr is the host test's T17c PointLine pin")


# ---- T17b (ledger R330-R333): the counts kept apart and the no-record stop ---------------------------------------
def test_t17b_counts_parsed(root):
    pts = pass_points()
    pts[7] = PINNED_T17B_POINT  # i=7 k=7 (k 7 holds 26, k 8 holds 24: both >= 20)
    code, out, rep = run(root, pts + [PINNED_PASS_TOTALS.replace(" control=", " host_stack_skipped=2 control="),
                                      real_totals()])
    check(code == 0 and last(out) == "rb_judge_report: PASS",
          f"T17b: vblank_record and host_stack > 0 alone: PASS: {code} {out}")
    check("counted apart (pages, never a failure): free_running=3 vblank_record=1 host_stack=3 host_pcr=0 "
          "host_stack_skipped=2"
          in (rep or ""), f"T17b: the counts summed over the points in the report: {rep}")


def test_t17b_older_line_parses(root):
    pts = [OLD_POINT if l == PINNED_POINT else l.replace(" vblank_record=0 host_stack=0 host_pcr=0", "")
           for l in pass_points()]
    check(all("vblank_record" not in l for l in pts), "T17b older log: no line holds the new fields (precondition)")
    code, out, rep = run(root, pts + [PINNED_PASS_TOTALS, real_totals()])
    check(code == 0 and last(out) == "rb_judge_report: PASS", f"T17b: an older log (no new fields) parses: {code} {out}")
    check("counted apart (pages, never a failure): free_running=1 vblank_record=0 host_stack=0 host_pcr=0 "
          "host_stack_skipped=-"
          in (rep or ""), f"T17b older log: 0 and 0, no skipped field: {rep}")


def test_t17b_one_field_only_malformed(root):
    # the T17b one-field forms (host_pcr dropped with them): vblank_record alone, host_stack alone
    for drop in (" host_stack=0 host_pcr=0", " vblank_record=0 host_stack=0 host_pcr=0"):
        pts = pass_points()
        pts[9] = pts[9].replace(drop, "" if "vblank" not in drop else " host_stack=0")
        code, out, _ = run(root, pts + [PINNED_PASS_TOTALS, real_totals()], f"one{len(drop)}.log")
        check(code == 2 and "MALFORMED" in last(out) and "line " in last(out),
              f"T17b: a point line with {drop.strip()} dropped (only one of the two) is out of form: {code} {out}")
    pts = pass_points()
    pts[9] = pts[9].replace(" vblank_record=0 host_stack=0 host_pcr=0", " host_stack=0 vblank_record=0")
    code, out, _ = run(root, pts + [PINNED_PASS_TOTALS, real_totals()], "swapped.log")
    check(code == 2 and "MALFORMED" in last(out), f"T17b: the two fields in the other order: out of form: {code} {out}")


# ---- T17c (ledger R347): host_pcr, a nested optional right after host_stack= (S5 check B1) -------------------------
def test_t17c_point_line_parsed(root):
    pts = pass_points()
    pts[9] = PINNED_T17C_POINT  # i=9 k=2 (k 2 keeps 25; k 2 holds 26 points before, 25 after: >= 20)
    code, out, rep = run(root, pts + [PINNED_PASS_TOTALS, real_totals()])
    check(code == 0 and last(out) == "rb_judge_report: PASS", f"T17c: host_pcr > 0 alone: PASS: {code} {out}")
    check("counted apart (pages, never a failure): free_running=2 vblank_record=2 host_stack=3 host_pcr=4 "
          "host_stack_skipped=-" in (rep or ""), f"T17c: host_pcr summed into the counted-apart line: {rep}")


def test_t17c_three_generations_parse(root):
    check("host_pcr" not in T17B_FORM_POINT and " host_stack=3 outside_fault=" in T17B_FORM_POINT,
          "T17c: the T17b-form literal has the pair and no host_pcr (precondition)")
    for name, line, want in (("pre-T17b", OLD_POINT, "free_running=1 vblank_record=0 host_stack=0 host_pcr=0"),
                             ("T17b", T17B_FORM_POINT, "free_running=2 vblank_record=1 host_stack=3 host_pcr=0"),
                             ("T17c", PINNED_T17C_POINT, "free_running=1 vblank_record=2 host_stack=3 host_pcr=4")):
        pts = [point(i, 1 + i % 8, free_running=0) for i in range(200)]
        pts = [l.replace(" vblank_record=0 host_stack=0 host_pcr=0", "") for l in pts]  # the rest in the old form
        pts[5] = line
        code, out, rep = run(root, pts + [PINNED_PASS_TOTALS, real_totals()], f"gen_{name}.log")
        check(code == 0 and last(out) == "rb_judge_report: PASS", f"T17c: a {name} line parses: {code} {out}")
        check(f"counted apart (pages, never a failure): {want} " in (rep or ""),
              f"T17c: the {name} line's counts: {rep}")


def test_t17c_host_pcr_out_of_form(root):
    for name, a, b in (("without the T17b pair", " vblank_record=0 host_stack=0 host_pcr=0", " host_pcr=0"),
                       ("before host_stack=", " vblank_record=0 host_stack=0 host_pcr=0",
                        " vblank_record=0 host_pcr=0 host_stack=0")):
        pts = pass_points()
        pts[9] = pts[9].replace(a, b)
        check(pts[9] != pass_points()[9], f"T17c {name}: the line changed (precondition)")
        code, out, _ = run(root, pts + [PINNED_PASS_TOTALS, real_totals()], "pcr_bad.log")
        check(code == 2 and "MALFORMED" in last(out) and "line " in last(out),
              f"T17c: host_pcr= {name} is out of form: {code} {out}")


def test_t17b_no_vblank_record(root):
    code, out, rep = run(root, pass_points() + [STOP + "no vblank record",
                                                PINNED_PASS_TOTALS.replace("PASS why=-", "FAIL why=no_vblank_record+stopped"),
                                                real_totals()])
    check(code == 1 and last(out) == "rb_judge_report: FAIL why=no_vblank_record+stopped",
          f"T17b: the no-record stop: FAIL why=no_vblank_record+stopped: {code} {out}")
    code, out, _ = run(root, pass_points() + [STOP + "no vblank record",
                                              PINNED_PASS_TOTALS.replace("PASS why=-", "FAIL why=stopped"), real_totals()],
                       "b.log")
    check(code == 2 and last(out).endswith("re-computed FAIL why=no_vblank_record+stopped"),
          f"T17b: a run line without the token: VERDICT MISMATCH: {code} {out}")
    fail_why = why_of(PINNED_FAIL_TOTALS)
    code, out, _ = run(root, fail_points() + [STOP + "no vblank record",
                                              PINNED_FAIL_TOTALS.replace(fail_why, fail_why + "+no_vblank_record+stopped"),
                                              real_totals()], "c.log")
    check(code == 1 and last(out) == f"rb_judge_report: FAIL why={fail_why}+no_vblank_record+stopped",
          f"T17b: after every other token, before stopped: {code} {out}")
    code, out, _ = run(root, pass_points() + [STOP + "no memory",
                                              PINNED_PASS_TOTALS.replace("PASS why=-", "FAIL why=stopped"), real_totals()],
                       "d.log")
    check(code == 1 and last(out) == "rb_judge_report: FAIL why=stopped",
          f"T17b: another stop reason: no no_vblank_record (GUARD): {code} {out}")


def test_skip_table_matches_the_cpp(root):
    spec = importlib.util.spec_from_file_location("rb_judge_report", TOOL)
    mod = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(mod)
    text = read_text(JUDGE_CPP)
    m = re.search(r"kSkipNames\[kSkipCount\] = \{(.*?)\};", text, re.S)
    names = tuple(re.findall(r'"([a-z_]+)"', m.group(1))) if m else ()
    check(len(names) == 11 and mod.SKIPS == names, f"the tool's skip names are rb_judge.cpp's, in order: {names}")
    check(mod.FAILING_SKIPS == names[5:], "the tool's failing skips are the enum's from not_loadable on")


# ---- verdicts ---------------------------------------------------------------------------------------------------
def test_pass_log(root):
    code, out, rep = run(root, pass_points() + [PINNED_PASS_TOTALS, real_totals()])
    check(code == 0 and last(out) == "rb_judge_report: PASS", f"PASS log: exit 0, PASS: {code} {out}")
    rep = rep or ""
    for want in ("points=200 executed=200", "skipped none", "per_k=25,25,25,25,25,25,25,25",
                 "driver not_loadable 1=0 2=0 3=0 4=0 5=0 6=8 (not_loadable_other=0)", "failing points:\n  none",
                 "tested nothing (executed, present_differ 0): none", "run verdict: PASS why=-",
                 "re-computed: PASS why=-", "result: PASS"):
        check(want in rep, f"PASS log: the report holds {want!r}")


def test_fail_log(root):
    code, out, rep = run(root, fail_points() + [PINNED_FAIL_TOTALS, real_totals()])
    why = why_of(PINNED_FAIL_TOTALS)
    check(code == 1 and last(out) == f"rb_judge_report: FAIL why={why}", f"FAIL log: exit 1 with the why: {code} {out}")
    rep = rep or ""
    for want in ("points=5 executed=3", "skipped round_ended=1 sites_differ=1", "per_k=1,0,1,0,0,0,0,1",
                 "  i=3 n_F=103 b_F=64 k=1 skip=sites_differ reasons=0x0", f"re-computed: FAIL why={why}"):
        check(want in rep, f"FAIL log: the report holds {want!r}")
    check("i=1 " not in rep.split("failing points:")[1].split("tested nothing")[0],
          "FAIL log: the round-ended point is not listed as failing")


def test_failing_counts_listed(root):
    pts = pass_points()
    pts[7] = point(7, 8, still_differ=2, outside_fault=1)
    code, out, rep = run(root, pts + [PASS_TOTALS_TEXT.replace("verdict=PASS why=-",
                                                               "verdict=FAIL why=still_differ+outside_fault"),
                                      real_totals()])
    check(code == 1 and "still_differ=2 outside_fault=1" in (rep or ""), f"a failing point's counts listed: {code} {out}")


def test_tested_nothing_listed(root):
    pts = pass_points()
    for i in range(11):
        pts[i * 3] = point(i * 3, 1 + (i * 3) % 8, present_differ=0)
    code, out, rep = run(root, pts + [PASS_TOTALS_TEXT.replace("why=-", "why=tested_nothing").replace("PASS", "FAIL"),
                                      real_totals()])
    check(code == 1 and "tested nothing (executed, present_differ 0): 0 3 6 9 12 15 18 21 24 27 30" in (rep or ""),
          f"11 of 200 tested nothing: FAIL and listed: {code} {out}")
    pts[30] = point(30, 7)
    code, out, rep = run(root, pts + [PASS_TOTALS_TEXT, real_totals()], "ten.log")
    check(code == 0, f"10 of 200 tested nothing (5 %): PASS: {code} {out}")


def totals_for(points_n, executed, per_k, verdict_why):
    ok = verdict_why == "-"
    return (f"[rb] judge totals: points={points_n} executed={executed} per_k={per_k} slow=0 "
            f"verdict={'PASS' if ok else 'FAIL'} why={verdict_why}")


def test_executed_90_boundary(root):
    # 1000 points, 125 a k; 100 allowed skips: 10 * 900 == 9 * 1000 passes; 101 fails (integers, no rounding)
    pts = [point(i, 1 + i % 8, ("fiber_event", "round_ended", "window_changed", "gpu_busy")[i % 4] if i < 100 else "none")
           for i in range(1000)]
    code, out, _ = run(root, pts + [totals_for(1000, 900, "112,113,112,113,112,113,112,113", "-"), real_totals()])
    check(code == 0, f"900 of 1000 executed (exactly 90 %): PASS: {code} {out}")
    pts[100] = point(100, 5, "gpu_busy")
    code, out, _ = run(root, pts + [totals_for(1000, 899, "112,113,112,113,111,113,112,113", "executed_below_90"),
                                    real_totals()], "b.log")
    check(code == 1 and last(out) == "rb_judge_report: FAIL why=executed_below_90",
          f"899 of 1000 executed (10.1 % skipped): FAIL executed_below_90: {code} {out}")


def test_per_k_over_executed_points(root):
    # k 3 has 25 points; 6 of them skipped (allowed) leaves 19 executed: fails although its total is 25
    pts = pass_points()
    for i in (2, 10, 18, 26, 34, 42):
        pts[i] = point(i, 3, "window_changed")
    code, out, _ = run(root, pts + [totals_for(200, 194, "25,25,19,25,25,25,25,25", "k3_below_20"), real_totals()])
    check(code == 1 and last(out) == "rb_judge_report: FAIL why=k3_below_20",
          f"k 3 with 19 executed of 25: FAIL k3_below_20: {code} {out}")
    pts[42] = point(42, 3)
    code, out, _ = run(root, pts + [totals_for(200, 195, "25,25,20,25,25,25,25,25", "-"), real_totals()], "b.log")
    check(code == 0, f"k 3 with 20 executed of 25: PASS: {code} {out}")


def test_lying_verdict_line(root):
    code, out, _ = run(root, fail_points() + [PINNED_FAIL_TOTALS.split(" verdict=")[0] + " verdict=PASS why=-",
                                              real_totals()])
    check(code == 2 and last(out).startswith("rb_judge_report: VERDICT MISMATCH: the run says PASS why=-"),
          f"a FAIL log whose own line says PASS: exit 2, VERDICT MISMATCH: {code} {out}")
    code, out, _ = run(root, pass_points() + [PINNED_PASS_TOTALS.replace("PASS why=-", "FAIL why=still_differ"),
                                              real_totals()], "b.log")
    check(code == 2 and "VERDICT MISMATCH" in last(out), f"a PASS log whose own line says FAIL: exit 2: {code} {out}")
    code, out, _ = run(root, fail_points() + [PINNED_FAIL_TOTALS.replace("+sites_differ", ""), real_totals()], "c.log")
    check(code == 2 and "VERDICT MISMATCH" in last(out), f"FAIL on both sides, why differs: exit 2: {code} {out}")


# ---- T18-0 (ledger R397-R399): a close after a kOk load -----------------------------------------------------------
def test_t18_0_closing_after_load(root):
    code, out, rep = run(root, pass_points() + [STOP + "closing after load", PINNED_PASS_TOTALS, real_totals()])
    check(code == 0 and last(out) == "rb_judge_report: PASS",
          f"T18-0: the only stop is closing after load: PASS, equal to the run's line: {code} {out}")
    check(STOP + "closing after load" in (rep or ""), "T18-0: the report prints the closing after load stop line")
    code, out, _ = run(root, pass_points() + [STOP + "put-back bad after close",
                                              PINNED_PASS_TOTALS.replace("PASS why=-", "FAIL why=stopped"),
                                              real_totals()], "b.log")
    check(code == 1 and last(out) == "rb_judge_report: FAIL why=stopped",
          f"T18-0: put-back bad after close is not closing: FAIL why=stopped: {code} {out}")


# ---- T16 fix 1 (ledger R302, R303): W1 a stop fails, W2 a control that never acted, W5 the left poked line ------
def test_w1_stop_lines(root):
    code, out, _ = run(root, pass_points() + [STOP + "fiber event inside a load",
                                              PINNED_PASS_TOTALS.replace("PASS why=-", "FAIL why=stopped"), real_totals()])
    check(code == 1 and last(out) == "rb_judge_report: FAIL why=stopped",
          f"W1: a step-11 stop after clean points: FAIL why=stopped: {code} {out}")
    code, out, _ = run(root, pass_points() + [STOP + "dead", PINNED_PASS_TOTALS.replace("PASS why=-", "FAIL why=stopped"),
                                              real_totals()], "b.log")
    check(code == 1 and last(out) == "rb_judge_report: FAIL why=stopped", f"W1: dead is not closing: FAIL: {code} {out}")
    code, out, rep = run(root, pass_points() + [STOP + "closing", PINNED_PASS_TOTALS, real_totals()], "c.log")
    check(code == 0 and last(out) == "rb_judge_report: PASS", f"W1: a closing stop: PASS: {code} {out}")
    check(STOP + "closing" in (rep or ""), "W1: the report still prints the stop line")
    code, out, _ = run(root, pass_points() + [STOP + "retire refused", PINNED_PASS_TOTALS, real_totals()], "d.log")
    check(code == 2 and "VERDICT MISMATCH" in last(out) and last(out).endswith("re-computed FAIL why=stopped"),
          f"W1 (m1): a non-closing stop beside the run's why=- (an older log): VERDICT MISMATCH: {code} {out}")
    fail_why = why_of(PINNED_FAIL_TOTALS)
    code, out, _ = run(root, fail_points() + [STOP + "no memory",
                                              PINNED_FAIL_TOTALS.replace(fail_why, fail_why + "+stopped"), real_totals()],
                       "e.log")
    check(code == 1 and last(out) == f"rb_judge_report: FAIL why={fail_why}+stopped",
          f"W1 (m1): a FAIL log plus a stop: why ends +stopped: {code} {out}")


def test_w2_control_acted(root):
    code, out, _ = run(root, pass_points() + [PINNED_PASS_TOTALS.replace("control=- acted=0", "control=b acted=0"),
                                              real_totals()])
    check(code == 2 and last(out) == "rb_judge_report: CONTROL NOT ACTED",
          f"W2: control b, acted=0, clean points: exit 2 CONTROL NOT ACTED: {code} {out}")
    code, out, rep = run(root, pass_points() + [PINNED_PASS_TOTALS.replace("control=- acted=0", "control=b acted=1"),
                                                real_totals()], "b.log")
    check(code == 0 and last(out) == "rb_judge_report: PASS", f"W2: control b acted=1: the verdict: {code} {out}")
    check("control=b acted=1" in (rep or ""), "W2: the report gives the control and acted")
    code, out, _ = run(root, pass_points() + [OLD_PASS_TOTALS, real_totals()], "c.log")
    check(code == 0 and last(out) == "rb_judge_report: PASS",
          f"W2 (B1): an older totals line without control= and acted=: read as control=-, PASS: {code} {out}")
    code, out, _ = run(root, pass_points() + [OLD_PASS_TOTALS + " control=b", real_totals()], "d.log")
    check(code == 2 and "MALFORMED" in last(out), f"W2 (m2): control= without acted=: MALFORMED: {code} {out}")
    code, out, _ = run(root, pass_points() + [OLD_PASS_TOTALS + " acted=1", real_totals()], "e.log")
    check(code == 2 and "MALFORMED" in last(out), f"W2: acted= without control=: MALFORMED: {code} {out}")
    code, out, _ = run(root, pass_points() + [PINNED_PASS_TOTALS.replace("control=- acted=0", "control=b acted=2"),
                                              real_totals()], "f.log")
    check(code == 2 and "MALFORMED" in last(out), f"W2: acted=2: MALFORMED: {code} {out}")
    code, out, _ = run(root, pass_points() + [PINNED_PASS_TOTALS.replace("PASS why=- control=- acted=0",
                                                                         "FAIL why=still_differ control=b acted=0"),
                                              real_totals()], "g.log")
    check(code == 2 and "VERDICT MISMATCH" in last(out),
          f"W2 (m2): VERDICT MISMATCH before CONTROL NOT ACTED: {code} {out}")
    pts = pass_points()
    pts[7] = point(7, 8, still_differ=1)
    code, out, _ = run(root, pts + [PINNED_PASS_TOTALS.replace("PASS why=- control=- acted=0",
                                                               "FAIL why=still_differ control=b acted=0"),
                                    real_totals()], "h.log")
    check(code == 2 and last(out) == "rb_judge_report: CONTROL NOT ACTED",
          f"W2 (m2): CONTROL NOT ACTED before a FAIL verdict: {code} {out}")


def test_w5_left_poked_printed(root):
    left = ("[rb] judge control b: left poked key=0x40010 addr=0x40010000 old=0x70 new=0x8F point=1")
    code, out, rep = run(root, pass_points() + [left, PINNED_PASS_TOTALS.replace("control=- acted=0",
                                                                                "control=b acted=1"), real_totals()])
    check(code == 0, f"W5: a left poked line changes no verdict: {code} {out}")
    check(left in (rep or ""), "W5: the report prints the left poked line")


# ---- malformed --------------------------------------------------------------------------------------------------
def test_malformed_point_line(root):
    pts = pass_points()
    pts[9] = point(9, 2).replace(" det=0", "")
    code, out, rep = run(root, pts + [PINNED_PASS_TOTALS, real_totals()])
    check(code == 2 and last(out).startswith("rb_judge_report: MALFORMED: line 11: a judge point line out of form"),
          f"a point line without det=: exit 2, MALFORMED at its line: {code} {out}")
    check(rep is not None and "MALFORMED" in rep, "malformed: the report says so")
    pts = pass_points()
    pts[9] = point(9, 2, skip="kNone")
    code, out, _ = run(root, pts + [PINNED_PASS_TOTALS, real_totals()], "b.log")
    check(code == 2 and "MALFORMED" in last(out), f"a point line with skip=kNone (no such name): exit 2: {code} {out}")
    pts[9] = point(9, 2, skip="fiber_events")
    code, out, _ = run(root, pts + [PINNED_PASS_TOTALS, real_totals()], "b2.log")
    check(code == 2 and "unknown skip name 'fiber_events'" in last(out),
          f"a point line with skip=fiber_events (in form, no such name): exit 2: {code} {out}")
    pts = pass_points()
    pts[9] = point(9, 2) + " site6_keys=0xA0001"
    code, out, _ = run(root, pts + [PINNED_PASS_TOTALS, real_totals()], "c.log")
    check(code == 0, f"a point line with a field after us= still parses: {code} {out}")


def test_missing_or_doubled_totals(root):
    code, out, _ = run(root, pass_points() + [real_totals()])
    check(code == 2 and last(out) == "rb_judge_report: MALFORMED: 0 judge totals lines, not 1",
          f"no judge totals line: exit 2: {code} {out}")
    code, out, _ = run(root, pass_points() + [PINNED_PASS_TOTALS], "b.log")
    check(code == 2 and last(out) == "rb_judge_report: MALFORMED: 0 driver totals lines, not 1",
          f"no driver totals line: exit 2: {code} {out}")
    code, out, _ = run(root, pass_points() + [PINNED_PASS_TOTALS, PINNED_PASS_TOTALS, real_totals()], "c.log")
    check(code == 2 and "2 judge totals lines" in last(out), f"two judge totals lines: exit 2: {code} {out}")
    code, out, _ = run(root, pass_points() + [PINNED_PASS_TOTALS.replace(" verdict=PASS", ""), real_totals()], "d.log")
    check(code == 2 and "MALFORMED" in last(out), f"a judge totals line without verdict=: exit 2: {code} {out}")


def test_judge_totals_unknown_trailing_field(root):
    code, out, _ = run(root, pass_points() + [PINNED_PASS_TOTALS + " later_field=7", real_totals()])
    check(code == 0, f"the judge totals line with an unknown field at its end still parses: {code} {out}")


# ---- the driver's totals line (BLK-2) ---------------------------------------------------------------------------
def test_driver_totals_real_line(root):
    real = real_totals()
    check(real is not None and " not_loadable 1=0 2=0 3=0 4=0 5=0 6=8 " in real and "loads ok=3 not_loadable=0 " in real,
          "fixture: the real s4c_rbC line is one line, 6=8, the rest 0")
    code, out, _ = run(root, pass_points() + [PINNED_PASS_TOTALS, real])
    check(code == 0, f"the real line (6=8, reasons 1-5 at 0): PASS: {code} {out}")


def test_driver_totals_reason_3(root):
    real = real_totals()
    check(real.count(" 3=0 ") == 1, "fixture: ' 3=0 ' occurs once in the real line")
    line = real.replace(" 3=0 ", " 3=2 ")
    code, out, rep = run(root, pass_points() + [PINNED_PASS_TOTALS.replace("PASS why=-", "FAIL why=not_loadable_other"),
                                                line])
    check(code == 1 and last(out) == "rb_judge_report: FAIL why=not_loadable_other",
          f"3=2 beside loads ... not_loadable=0: FAIL not_loadable_other: {code} {out}")
    check("(not_loadable_other=2)" in (rep or ""), "3=2: the report gives not_loadable_other=2")


def test_driver_totals_load_refusals_ignored(root):
    real = real_totals()
    check(real.count("loads ok=3 not_loadable=0 ") == 1, "fixture: the loads group occurs once")
    line = real.replace("loads ok=3 not_loadable=0 ", "loads ok=3 not_loadable=4 ")
    code, out, _ = run(root, pass_points() + [PINNED_PASS_TOTALS, line])
    check(code == 0, f"reasons 1-5 at 0 beside loads ... not_loadable=4: PASS: {code} {out}")


def test_driver_totals_retired_by_test_tail(root):
    code, out, _ = run(root, pass_points() + [PINNED_PASS_TOTALS, real_totals() + " retired_by_test=12"])
    check(code == 0, f"the real line with retired_by_test=12 appended: PASS: {code} {out}")


def test_driver_totals_group_out_of_form(root):
    real = real_totals()
    code, out, _ = run(root, pass_points() + [PINNED_PASS_TOTALS, real.replace(" 6=8 ", " ")])
    check(code == 2 and "not_loadable group is out of form" in last(out), f"a group of five counts: exit 2: {code} {out}")
    code, out, _ = run(root, pass_points() + [PINNED_PASS_TOTALS, real.replace(" not_loadable 1=0", " 1=0")], "b.log")
    check(code == 2 and "0 'not_loadable' groups" in last(out), f"no not_loadable group: exit 2: {code} {out}")


def test_usage(root):
    p = subprocess.run([sys.executable, "-I", "-B", TOOL, os.path.join(root, "x.log")], capture_output=True, text=True)
    check(p.returncode == 2, f"no --out: exit 2: {p.returncode}")
    p = subprocess.run([sys.executable, "-I", "-B", TOOL, os.path.join(root, "none.log"), "--out",
                        os.path.join(root, "r.txt")], capture_output=True, text=True)
    check(p.returncode == 2 and "MALFORMED: no log" in p.stdout, f"a missing log: exit 2: {p.returncode} {p.stdout}")


def main():
    tests = [(n, f) for n, f in sorted(globals().items()) if n.startswith("test_") and callable(f)]
    only = os.environ.get("RB_JUDGE_REPORT_ONLY")
    if only:
        tests = [(n, f) for n, f in tests if only in n]
        print(f"RB_JUDGE_REPORT_ONLY={only}: {len(tests)} tests")
    for name, fn in tests:
        root = tempfile.mkdtemp(prefix="rbjudge_")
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
