"""Re-computes the rollback load judge's verdict from a game log, independently of the run's own verdict line (plan
T16, T16 rulings Z17 and Z19, the S5 check's BLK-2, b2, b6 and b7; ledger R281-R283).

  py -3 -I -B tools/rb_judge_report.py <game.log> --out <report.txt>

Reads from the log (each line may carry the logger's prefix before "[rb]"):
  - every "[rb] judge point i= n_F= b_F= np_F= k= skip= reasons=0x present_differ= still_differ= stacks_bad=
    block_bad= outside_changed= putback_bad= commit_changed= listed_uncommitted= free_running= vblank_record=
    host_stack= host_pcr= outside_fault= det= us=" line (src/rollback/rb_judge.cpp's PointLine; that field order, more
    fields after the last are allowed). vblank_record= and host_stack= (T17b, ledger R330-R333: the D3D vblank
    record's and the host-only threads' guest stacks' pages, each counted apart, never a failure) come both or
    neither: an older line without them reads as 0 and 0, a line with only one is out of form. host_pcr= (T17c,
    ledger R347: the host-only threads' PCR pages, counted apart, never a failure) is optional INSIDE that pair's
    group, right after host_stack= (the S5 check's B1): three forms parse, pre-T17b (none: 0 0 0), T17b (the pair:
    host_pcr 0) and T17c (all three); host_pcr= without the pair, or before host_stack=, is out of form;
  - the one "[rb] judge totals: ... verdict=<PASS|FAIL> why=<tokens> control=<a..f|-> acted=<0|1>" line (the run's
    own verdict; control and acted are its last two fields since T16 fix 1 W2, ledger R302-R303: both or neither, an
    older line without them reads as control=-; any other fields are read for the report only, unknown ones are
    allowed);
  - every "[rb] judge stopped: <reason>" line (W1: any reason but "closing" or "closing after load" fails the run, why
    token "stopped"; T18-0: "closing after load", a close after a kOk load whose put-back finished clean, reads as
    "closing", its printed line the label; the reason "no vblank record" adds the token no_vblank_record right before
    stopped, T17b) and
    every "[rb] judge control b: left poked ..." line (W5: printed in the report, no verdict change);
  - the one driver "[rb] totals: ..." line, from which it takes only the group "not_loadable 1=<n> 2=<n> 3=<n> 4=<n>
    5=<n> 6=<n>" (the bare word, then six r=n tokens), never the "loads ... not_loadable=<n>" field (load refusals).
    not_loadable_other = the counts for reasons 1-5 summed (reason 6 is allowed, DV-1). Other fields are ignored.
The verdict (Z17, integers only) fails on, with these why tokens in this order joined by '+' ("-" on a pass):
  executed_below_90 (10 * executed < 9 * points), k<n>_below_20 (k = 1..8, executed points), each failing skip name
  held by any point (not_loadable, sites_differ, fiber_running, no_memory, protect, list_unannounced), still_differ,
  stacks_bad, block_bad, outside_changed, putback_bad, commit_changed, outside_fault (any point > 0),
  not_loadable_other (> 0), tested_nothing (20 * executed points with present_differ 0 > executed),
  no_vblank_record (a stop line whose reason is "no vblank record"), stopped (a "[rb] judge stopped:" line whose
  reason is neither "closing" nor "closing after load"; "dead" and "put-back bad after close" fail too).
Writes <report.txt> (points, executed, skips by name, per k, the not-loadable group, the counts kept apart
(free_running, vblank_record, host_stack, host_pcr summed over the points; the totals line's host_stack_skipped
when it has one), the failing points, the points that tested nothing, the stop and left poked lines, the control,
both verdicts) and prints
"rb_judge_report: <result>" last.
Exit 0 PASS, 1 FAIL, 2 malformed (a point line out of form, a totals line missing, doubled or out of form, a control=
without acted= or the reverse, a usage error), VERDICT MISMATCH (the run's PASS/FAIL or why differs from the
re-computed one) or CONTROL NOT ACTED (control is not - and acted=0: a control run whose control never reached its
red is no evidence either way). Precedence: MALFORMED, then VERDICT MISMATCH, then CONTROL NOT ACTED, then the
verdict. An older log (before W1) holding a non-closing stop line now gives VERDICT MISMATCH (its own why has no
stopped). Whether a control run that printed PASS is a defect is read by hand (T17 Step 4), not here.
"""
import argparse
import os
import re
import sys

KMAX = 8
# rb_judge.h's Skip enum, in order (tests/tools/test_rb_judge_report.py compares it with rb_judge.cpp's table)
SKIPS = ("none", "fiber_event", "round_ended", "window_changed", "gpu_busy",
         "not_loadable", "sites_differ", "fiber_running", "no_memory", "protect", "list_unannounced")
FAILING_SKIPS = SKIPS[5:]
COUNT_FIELDS = ("present_differ", "still_differ", "stacks_bad", "block_bad", "outside_changed", "putback_bad",
                "commit_changed", "listed_uncommitted", "free_running", "outside_fault", "det", "us")
FAILING_COUNTS = ("still_differ", "stacks_bad", "block_bad", "outside_changed", "putback_bad", "commit_changed",
                  "outside_fault")
POINT_MARK = "[rb] judge point "
JUDGE_TOTALS_MARK = "[rb] judge totals: "
DRIVER_TOTALS_MARK = "[rb] totals: "
# T17b: printed right after free_running=, both or neither (an older log has neither: 0 and 0)
APART_FIELDS = ("vblank_record", "host_stack")
# T17c (R347, the S5 check's B1): host_pcr= right after host_stack=, a nested optional INSIDE the T17b group (never a
# member of APART_FIELDS' all-or-none group: that would make every T17b-era line out of form); absent reads as 0.
PCR_FIELD = "host_pcr"
POINT_RE = re.compile(
    r"\[rb\] judge point i=(?P<i>\d+) n_F=(?P<n_F>\d+) b_F=(?P<b_F>\d+) np_F=(?P<np_F>\d+) k=(?P<k>\d+)"
    r" skip=(?P<skip>[a-z_]+) reasons=0x(?P<reasons>[0-9a-f]+)"
    + "".join(rf" {f}=(?P<{f}>\d+)"
              + ("(?:" + "".join(rf" {a}=(?P<{a}>\d+)" for a in APART_FIELDS)
                 + rf"(?: {PCR_FIELD}=(?P<{PCR_FIELD}>\d+))?" + ")?" if f == "free_running" else "")
              for f in COUNT_FIELDS)
    + r"(?: .*)?")
NO_RECORD_STOP = "no vblank record"  # rb_judge.h kNoVblankRecordStop
CLOSING_AFTER_LOAD_STOP = "closing after load"  # rb_judge.h kClosingAfterLoadStop


class Malformed(Exception):
    pass


def parse_point(text, lineno):
    m = POINT_RE.fullmatch(text)
    if not m:
        raise Malformed(f"line {lineno}: a judge point line out of form: {text!r}")
    if m.group("skip") not in SKIPS:
        raise Malformed(f"line {lineno}: unknown skip name {m.group('skip')!r}")
    p = {k: int(v) if v is not None else 0 for k, v in m.groupdict().items() if k not in ("skip", "reasons")}
    p["skip"] = m.group("skip")
    p["reasons"] = int(m.group("reasons"), 16)
    p["line"] = lineno
    return p


def parse_judge_totals(text, lineno):
    fields = {}
    for tok in text[len(JUDGE_TOTALS_MARK):].split():
        if "=" in tok:
            key, _, value = tok.partition("=")
            fields.setdefault(key, value)
    if fields.get("verdict") not in ("PASS", "FAIL") or not fields.get("why"):
        raise Malformed(f"line {lineno}: the judge totals line has no verdict=PASS|FAIL and why=: {text!r}")
    # W2: control= and acted= both or neither (an older line: control -)
    if ("control" in fields) != ("acted" in fields):
        raise Malformed(f"line {lineno}: the judge totals line has control= without acted= or the reverse: {text!r}")
    fields.setdefault("control", "-")
    if not re.fullmatch(r"[a-f-]", fields["control"]) or fields.get("acted", "0") not in ("0", "1"):
        raise Malformed(f"line {lineno}: the judge totals line's control= or acted= is out of form: {text!r}")
    return fields


def parse_driver_totals(text, lineno):
    """The not_loadable group's six counts {1: n, ..., 6: n}."""
    toks = text[len(DRIVER_TOTALS_MARK):].split()
    at = [i for i, t in enumerate(toks) if t == "not_loadable"]
    if len(at) != 1:
        raise Malformed(f"line {lineno}: the driver totals line holds {len(at)} 'not_loadable' groups, not 1")
    group = toks[at[0] + 1:at[0] + 7]
    counts = {}
    for r, tok in enumerate(group, 1):
        m = re.fullmatch(rf"{r}=(\d+)", tok)
        if not m:
            raise Malformed(f"line {lineno}: the driver's not_loadable group is out of form: {' '.join(group)!r}")
        counts[r] = int(m.group(1))
    if len(counts) != 6:
        raise Malformed(f"line {lineno}: the driver's not_loadable group has {len(counts)} counts, not 6")
    return counts


STOP_MARK = "[rb] judge stopped:"
LEFT_POKED_MARK = "[rb] judge control b: left poked "


def read_log(path):
    points, judge_totals, driver_totals, stopped, left = [], [], [], [], []
    with open(path, "rb") as f:
        raw = f.read()
    for lineno, line in enumerate(raw.decode("utf-8", "replace").splitlines(), 1):
        line = line.rstrip()
        for mark, sink in ((POINT_MARK, "point"), (JUDGE_TOTALS_MARK, "judge"), (DRIVER_TOTALS_MARK, "driver")):
            at = line.find(mark)
            if at < 0:
                continue
            text = line[at:]
            if sink == "point":
                points.append(parse_point(text, lineno))
            elif sink == "judge":
                judge_totals.append(parse_judge_totals(text, lineno))
            else:
                driver_totals.append(parse_driver_totals(text, lineno))
            break
        else:
            at = line.find(STOP_MARK)
            if at >= 0:
                stopped.append(line[at:])
            at = line.find(LEFT_POKED_MARK)
            if at >= 0:
                left.append(line[at:])
    for what, found in (("judge totals", judge_totals), ("driver totals", driver_totals)):
        if len(found) != 1:
            raise Malformed(f"{len(found)} {what} lines, not 1")
    return points, judge_totals[0], driver_totals[0], stopped, left


def verdict(points, not_loadable_other, stopped=()):
    """(pass, why) by Z17, as rb_judge.cpp's Judge; stopped = the "[rb] judge stopped:" lines (W1)."""
    executed = [p for p in points if p["skip"] == "none"]
    why = []
    if 10 * len(executed) < 9 * len(points):
        why.append("executed_below_90")
    for k in range(1, KMAX + 1):
        if sum(1 for p in executed if p["k"] == k) < 20:
            why.append(f"k{k}_below_20")
    for s in FAILING_SKIPS:
        if any(p["skip"] == s for p in points):
            why.append(s)
    for f in FAILING_COUNTS:
        if any(p[f] > 0 for p in points):
            why.append(f)
    if not_loadable_other > 0:
        why.append("not_loadable_other")
    if 20 * sum(1 for p in executed if p["present_differ"] == 0) > len(executed):
        why.append("tested_nothing")
    if any(s[len(STOP_MARK):].strip() == NO_RECORD_STOP for s in stopped):
        why.append("no_vblank_record")  # T17b: right before stopped
    if any(s[len(STOP_MARK):].strip() not in ("closing", CLOSING_AFTER_LOAD_STOP) for s in stopped):
        why.append("stopped")  # T18-0: a closing stop after a kOk load reads as closing
    return (not why), ("+".join(why) if why else "-")


def report(log, out):
    """(exit code, result text); writes the report."""
    lines = [f"rb_judge_report: {log}"]
    try:
        points, run, driver, stopped, left = read_log(log)
    except Malformed as e:
        result, code = f"MALFORMED: {e}", 2
        lines.append(result)
    else:
        nlo = sum(driver[r] for r in range(1, 6))
        ok, why = verdict(points, nlo, stopped)
        executed = [p for p in points if p["skip"] == "none"]
        lines.append(f"points={len(points)} executed={len(executed)}")
        skipped = [f"{s}={sum(1 for p in points if p['skip'] == s)}" for s in SKIPS[1:]
                   if any(p["skip"] == s for p in points)]
        lines.append("skipped " + (" ".join(skipped) if skipped else "none"))
        lines.append("per_k=" + ",".join(str(sum(1 for p in executed if p["k"] == k)) for k in range(1, KMAX + 1)))
        lines.append("driver not_loadable " + " ".join(f"{r}={driver[r]}" for r in range(1, 7))
                     + f" (not_loadable_other={nlo})")
        lines.append("counted apart (pages, never a failure): "
                     + " ".join(f"{f}={sum(p[f] for p in points)}"
                                for f in ("free_running",) + APART_FIELDS + (PCR_FIELD,))
                     + f" host_stack_skipped={run.get('host_stack_skipped', '-')}")
        lines.append("failing points:")
        bad = [p for p in points if p["skip"] in FAILING_SKIPS or any(p[f] > 0 for f in FAILING_COUNTS)]
        for p in bad:
            counts = " ".join(f"{f}={p[f]}" for f in FAILING_COUNTS if p[f] > 0)
            lines.append(f"  i={p['i']} n_F={p['n_F']} b_F={p['b_F']} k={p['k']} skip={p['skip']} "
                         f"reasons=0x{p['reasons']:x}" + (" " + counts if counts else "") + f" (log line {p['line']})")
        if not bad:
            lines.append("  none")
        zero = [str(p["i"]) for p in executed if p["present_differ"] == 0]
        lines.append("tested nothing (executed, present_differ 0): " + (" ".join(zero) if zero else "none"))
        for s in stopped + left:
            lines.append(s)
        acted = run.get("acted", "-")
        lines.append(f"control={run['control']} acted={acted}")
        lines.append(f"run verdict: {run['verdict']} why={run['why']}")
        lines.append(f"re-computed: {'PASS' if ok else 'FAIL'} why={why}")
        if run["verdict"] != ("PASS" if ok else "FAIL") or run["why"] != why:
            result, code = (f"VERDICT MISMATCH: the run says {run['verdict']} why={run['why']}, re-computed "
                            f"{'PASS' if ok else 'FAIL'} why={why}"), 2
        elif run["control"] != "-" and acted == "0":
            result, code = "CONTROL NOT ACTED", 2
        else:
            result, code = ("PASS" if ok else f"FAIL why={why}"), (0 if ok else 1)
        lines.append("result: " + result)
    with open(out, "w", encoding="utf-8", newline="\n") as f:
        f.write("\n".join(lines) + "\n")
    return code, result


def main(argv=None):
    ap = argparse.ArgumentParser(description="Re-computes the rollback load judge's verdict from a game log.")
    ap.add_argument("log")
    ap.add_argument("--out", required=True)
    a = ap.parse_args(argv)  # a usage error exits 2
    if not os.path.isfile(a.log):
        print(f"rb_judge_report: MALFORMED: no log {a.log}")
        return 2
    code, result = report(a.log, a.out)
    print(f"rb_judge_report: {result}")
    return code


if __name__ == "__main__":
    sys.exit(main())
