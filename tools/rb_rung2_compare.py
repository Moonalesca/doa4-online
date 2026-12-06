"""Rung 2's compare tool (plan T18 Step 2, task T18a): `pick` chooses a script's three start frames from its reference
logs, `check` judges one tested rung 2 run against its reference run. Standard library only.

  py -3 -I -B tools/rb_rung2_compare.py pick <game.log> [<game.log> ...]
  py -3 -I -B tools/rb_rung2_compare.py check <tested run> <reference run> --at F [--pad j:user:mask|none]
                                              [--control k|none] [--owner-table <file>]

Rulings implemented, by id: G4-R2 (start frames) as G4-F M2 (a)-(e) and ledger R404 (2), (8) reshape it; G4-R9 (the
tool) as G4-F B4, M4, M5 and R401 carries (4), (5) reshape it; the T18a S5 check's B1-B3 and m1-m15 (ledger R411).

Log reading (both commands): a line is matched by its "[rb] ..." text wherever it sits in the line (game.log carries
a "[date] [info] [core] [tNNNN] " prefix); files are read as bytes, decoded UTF-8 with errors="replace", split on LF
only (never str.splitlines: it also splits on VT, FF, FS-RS, NEL and the Unicode separators, which would shift line
numbers), and one trailing CR is stripped from each line: CRLF, LF and both mixed in one file read the same (R404
(8)). Line numbers printed are 1-based file lines. A frame, events, game heapseg or list stop line that is not in
its form is malformed (exit 2), never skipped.

pick: the first log is the reference RECORD run's, the others (its rep1, rep2) must hold the same (n, np) frame-line
sequence (M2 (c)), else exit 2. Spans: a span starts at a frame line with n=1, at the first frame line after a
"[rb] list stop:" line, or at a log's first frame line; inside a span each next frame line has n + 1 and np + 1,
else exit 2 (K2: a span is one round). Taint, from every log: an "[rb] events closed_np=k" line taints k (k = -1:
nothing); a frame line at np a with not_loadable not 0 taints a; with det above 0 taints a - 1 and a; with overflow
above 0 taints a - 1 and a (S5 m11, the sealed frame's); a positional line ("[rb] heapseg +/-", "[rb] heapseg evict",
"[rb] heapseg-p", "[rb] round crossed": S5 m10) taints the np of the nearest frame line before it and of the nearest
after it in the same log (reason-6 marks print nowhere and come from the same takes: this is how they are inferred).
kind3_miss is not a disqualifier (M2 (b)). Eligible F: F's frame line has n >= 2, F + 8's frame line is in the same
span, and no log taints any np in F - 1 .. F + 8. DEVIATION (flagged): G4-R2 reads "no boundary F..F+8 has an events
line"; an events line printed at boundary b carries closed_np = b - 1, so boundaries F..F+8 are closed_np F-1..F+7;
the one range F - 1 .. F + 8 covers that and every other class, at most one extra frame per side. Thirds over the
first log's N frame lines in file order, i = 0, 1, 2: lo = i*N//3, hi = (i+1)*N//3, mid = lo + (hi - lo)//2; the pick
is the first eligible F whose frame-line index j has mid <= j < hi. Output (one line each, in this order: the header,
every log's disq line, every log's reason6 line, the three picks):
  rb_rung2_compare pick: logs=<k> frame_lines=<N> spans=<s> eligible=<e>
  disq log=<i> events=<a> heapseg=<b> evict=<c> heapseg-p=<d> round_crossed=<r> not_loadable=<e> det=<f> overflow=<o>
  reason6 log=<i> list_stop_6=<x> heapseg_fight1=<y>
  pick third=<t> F=<F> index=<j> window=<F>..<F+8>
  pick third=<t> none at or after the middle; next eligible after the third: F=<F>|none
disq counts lines in the whole log per class (M2 (d)); reason6 sums the 6= values of every list stop line's
"not_loadable 1=.. 6=.." group and counts the game heapseg lines with fight=1 (printed only; the controller compares
them with g4-recon-b Q4's shape). eligible counts eligible F over the first log. index is j (0-based among the first
log's frame lines). A malformed input prints "rb_rung2_compare pick: malformed: <why>".
Exit: 0 every third has a pick inside it; 1 a third has none inside it (the controller rules: G4-R2's "cost if
wrong"); 2 malformed (no frame line, a broken span, logs that disagree, an unreadable file, a line out of form); 3 a
tool error: any other exception prints "pick ERROR: tool error: <type>: <text>" (ledger R414).

check: the arguments are RUN folders (game.log, out/digest.d4d, out/sweep.d4s, out/counters.d4k, out/run_result.txt),
not the out folders G4-R9's text names (DEVIATION, flagged: the tool needs game.log for M4 and M5). Rows are read raw,
in file order, as (frame, row bytes), never into a dict keyed by frame (np_compare keeps a frame's LAST row, so it
cannot see the first pass: G4-R9). Steps, in this order; the first that fires decides (ledger R414 I1: a run that
died is judged at step 3 before its own files, which the death can leave cut, are read at step 3b):
  1. NOT RUN (exit 2) on unusable input: no tested game.log (missing or unreadable); the reference's row files (a
     missing or unreadable file, a bad magic, a partial header or row), the reference's frames not strictly
     increasing in a file, the reference's run_result.txt not "status ok", a reference fb_* counter above 0 (a bad
     reference), any of F+1..F+8 not among the reference's frames in a file ("np <list> not among the reference's
     frames in <file>", R414 m1); either run's run_result.txt missing, or holding no status line ("no status line in
     <path>", R414 m2).
  2. NOT RUN, the switch: any "[rb] rung2 refused: <why>" line (before the on-line count, S5 m3); else exactly one
     "[rb] rung2 on: at np=F pad=.. control=.." line whose F, pad and control equal --at, --pad, --control (the pad
     as numbers j, user, mask: 4:2:4096 equals 4:2:0x1000, S5 m7).
  3. FAIL (exit 1): the tested run_result.txt not "status ok": "run status <s> (<quit line>); load: kOk|<reason>|none"
     (S5 m14: a run that reached the load and died, e.g. exit 71, is a failure, never "not run").
  3b. NOT RUN, the tested run's form: a tested game.log line out of form (a frame, events, game heapseg or list stop
     line, or since T19 Step 6a a line starting "[rb] rung2 hold: " that is not "[rb] rung2 hold: boundaries=<b>
     cri=<c> audio=<a> limiter=<l>"); the tested row files (missing, unreadable, a bad magic, a partial header or
     row); the three headers differing between the runs (digest region table, sweep lo/hi/block/per, counter names:
     M4).
  4. NOT RUN, the load: exactly one "[rb] rung2 load np=F at np=F+8 n=<n> -> kOk" line, a "[rb] rung2 restore ok"
     line after it, a "[rb] rung2 totals: loaded=1 ..." line after that. A refusal (":351 -> <RbLoadName>" or ":400
     -> refused <why>", S5 m1) reads "load refused: <why>"; no load line (S5 m2) reads "no load: <why>" from the
     "[rb] rung2 snapshot np=F refused: <why>" line, else the totals line's refused= value, else "no totals line".
     With --pad j:user:mask exactly one "[rb] rung2 pad applied np=F+j user=<user> ..." line (M5); with --control k
     exactly one "[rb] rung2 control k: counters not restored" line (M5).
  4c. FAIL, the re-run hold (T19 Step 6a; ledger R429, R430 (2)): exactly one "[rb] rung2 hold: boundaries=<b> cri=<c>
     audio=<a> limiter=<l>" line in the log, else "hold line: <n> seen"; it lies after the restore ok line and before
     the totals line, else "hold line out of order"; b is 8, else "hold covered <b> boundaries" (the hold ends at the
     re-run's F+8 boundary, which np::OnFrame runs before ListFrame's cut prints that frame line and the totals).
     Judged after 4b and step 4's NOT RUN checks, so they keep their verdicts (S5 check B2). The cri, audio and
     limiter counts are printed (the line holds "[rb] rung2"), not judged; nor is the "[rb] rung2 d3d np=<F>
     present=.. ring1=.. ring2=.." line (ledger A13), printed the same way.
  4b. FAIL, lost (R414 m3 (b), R417 N2): a "[rb] rung2 lost: <text>" line after the kOk line reads "rung 2 lost:
     <text>": the re-run's np sequence left the replay, a run that ran and differs, whatever its rows show. Judged
     after the kOk and restore ok lines, before the totals, pad and control k checks (a lost re-run repeats or skips
     the pad's frame, or Finish times out with no totals line, which step 4 would read as NOT RUN).
  5. NOT RUN, the vacuity guard (G4-R9, B4): in each file the tested frame sequence is the reference's with exactly
     one inserted block F+1..F+8 directly after the first F+8 row, else "no re-run seen in <file>: <detail>".
  6. The window (M2 (c); S5 B2, B3). The log splits at the kOk line into the first pass (before it) and the re-run
     (after it, through the re-run's own frame line of F+8; with no such line, up to the totals line: R414 m3 (a),
     the totals line has a second writer at close). (a) NOT RUN "window not seen" unless frame lines for np F-1..F+8 are
     in the first pass and for F+1..F+8 in the re-run. (b) NOT RUN "window not clean" when pick's taint, taken over
     the first pass alone, reaches any np in F-1..F+8 (the run is not evidence: a spare). (c) FAIL "re-run window not
     clean" for, inside the re-run, an events line with closed_np in F..F+7 (F+8's own events print after the
     totals line), any positional line, or a frame line with not_loadable not 0, det or overflow above 0 (design 6.12
     class (c) evidence, for T19 Step 5 to sort). The tainting lines are printed after the verdict.
  7. FAIL, fallbacks (S5 B1: before the row comparisons; np_compare's judge_counters adds fallbacks() to its problems
     and main fails the pair): every fb_* counter non-zero in any tested counters row, one line each,
     "<name> = <value in the last row of the largest frame> (first at frame <f>)".
  8. FAIL, first pass vs re-run: for k = F+1..F+8, digest, sweep, counters, the first row of k against its re-run row
     (whole row bytes); the first difference names every differing region, block<i> (the row's sweep slot i, or
     sweep_first) or counter at that k in that file.
  9. FAIL, against the reference: for every reference frame in order, each file in the same order, the tested LAST
     row of the frame against the reference's row.
  10. PASS.
Printed before the verdict, always (R401 carries (4), (5)): "rb_rung2_compare check: tested=<dir> reference=<dir>
at=<F> pad=<..> control=<..>"; every tested game.log line holding "[rb] rung2", "[rb] judge refused:", "[rb] judge
stopped:" or "[rb] close: driver still in its cut", as "log <lineno>: <text from [rb] on>"; "window: <k> lines in np
<F-1>..<F+8>" (k = the file lines from the first pass's frame line of F-1 through its frame line of F+8, 0 when
either is missing); "keys file: <lines> lines" or "keys file: none" (out/rung2_keys.txt, report only). Verdict lines:
  check PASS: rerun <F+1>..<F+8> equal to the first pass in digest, sweep, counters; <m> frames equal to the reference
  check FAIL: <why>
  check NOT RUN: <why>
  check ERROR: tool error: <type>: <text>
Exit: 0 PASS, 1 FAIL, 2 NOT RUN or a usage error, 3 a tool error (any exception in check after its header line other
than a verdict: a defect of this tool, never a spare; R414 m1). Died runs that still give NOT RUN, as intended
(rung 2 never started or the runner failed; S5 Q3): no game.log, a missing run_result.txt, a run_result.txt with no
status line, a reference defect (step 1), and a run that died before the on line or printed a "[rb] rung2 refused:"
line (step 2). A run that died after the on line is a FAIL at step 3.

check --owner-table <file> (T19 Step 6b; ledger A12 (3), (4), R430 (1)): rung 2's owner table (tools/
rb_rung2_owner_table.txt's form) masks the library-owned guest words it lists, only where the runs differ inside them.
Without the option every step above is unchanged. With it:
  - The file is parsed first (step 1) by the Python twin of rb_owner_table.cpp ParseOwnerTable (parse_owner_table:
    the same line form, refusals, swept range 0x82B70000..0x835B0000 and FNV-1a 64 hash over "%08X %X" plus LF per
    entry); an unreadable file is NOT RUN "owner table: cannot read <file>", a refusal NOT RUN "owner table: <why>".
    Step 1 also reads the reference's game.log: missing or unreadable is NOT RUN.
  - NOT RUN after step 3b's form checks, in this order: the runs' sweep.d4s lo/hi differ from the table's swept range
    ("owner table: sweep range <lo>..<hi> differs from the table's range 82B70000..835B0000"; T19-6 review M3);
    either run's log holds an "[rb] owner table refused: <why>"
    line ("owner table refused in the <run> run: <why>"), no "[rb] owner table: entries=" line, several, or one not
    "[rb] owner table: entries=<n> bytes=<b> hash=<16 upper-case hex>"; the two runs' lines differ; their hash differs
    from the file's; either run's out/sweep_owner.d4s or out/owner_words.d4w missing or malformed (a bad magic, a
    partial header or row); a run's sweep_owner.d4s header differs from its own sweep.d4s header; a run's
    owner_words.d4w header (count, then address and length per entry) differs from the file's entries (so also
    between the runs); a run's owner file frame sequence differs from its own sweep.d4s.
  - Steps 8 and 9 read the sweep through sweep_owner.d4s (digest and counters as before). Pairs: step 8 the tested
    run's first and re-run rows of k (file order) in both owner files, the delta re-run minus first pass; step 9 the
    tested LAST row of frame f against the reference's, the delta tested minus reference. For every pair and sweep
    slot i (its block from the row's sweep_first): raw (sweep.d4s) differs and owner equal -> the table words inside
    that block whose 4 bytes differ between the pair's owner_words rows are masked and each word's delta recorded
    (big-endian u32, mod 2^32, printed signed); no table word differing is NOT RUN "owner files disagree: raw block
    <addr> differs at frame <f> with no table word differing" (an instrument fault, or a hash collision); owner
    differs and raw equal is NOT RUN "owner files disagree: owner block <addr> differs at frame <f> with the raw block
    equal"; owner differs (raw too) is the difference outside the table: the FAIL names the block as without the
    option. When step 8 or 9 stops, the masked lines cover the pairs walked before it.
  - Printed before the verdict, once the file parsed: "owner table: <file> entries=<n> hash=<16 hex>"; per table word
    masked at least once, in address order, "owner masked <ADDR8> <owner>: step8=<rows> step9=<frames>
    deltas=<+d>x<count>,..." (at most 8 distinct deltas in first-seen order, then ",+<k> more"); then "owner masked:
    <w> words in <r> row pairs". The PASS line ends " (owner table: <w> words masked)".
"""
import argparse
import os
import re
import struct
import sys

FRAME_MARK = "[rb] frame n="
FRAME_RE = re.compile(
    r"\[rb\] frame n=(?P<n>\d+) np=(?P<np>\d+) sealed=\d+ pages=\d+ overflow=(?P<overflow>\d+) "
    r"kind3_miss=(?P<kind3_miss>\d+) not_loadable=(?P<not_loadable>\d+) park=\d+ park_us=\d+ boundary_us=\d+ "
    r"nv_us=\d+ det=(?P<det>\d+) det_sites=\d+(?:/\d+){6} bytes=\d+ \(ctx=\d+ stacks=\d+ records=\d+ nv=\d+\)"
    r"(?: kind3_page=[0-9A-F]+ kind3_thread=\S+)?$")
FRAME_FIELDS = ("n", "np", "overflow", "kind3_miss", "not_loadable", "det")
EVENTS_MARK = "[rb] events "
EVENTS_RE = re.compile(r"\[rb\] events closed_np=(?P<k>-?\d+) va=\+\d+/-\d+ pa=\+\d+/-\d+ thr=\+\d+/-\d+ "
                       r"seg=\+\d+/-\d+ fib=\+\d+/-\d+ susp=\d+ det=\d+$")
EVICT_MARK = "[rb] heapseg evict "
HEAPSEG_MARK = "[rb] heapseg "
HEAPSEG_RE = re.compile(r"\[rb\] heapseg [+-] base=[0-9A-F]+ size=[0-9A-F]+ fight=(?P<fight>\d+)(?: early=1)?$")
HEAPSEG_P_MARK = "[rb] heapseg-p "
ROUND_MARK = "[rb] round crossed "
LIST_STOP_MARK = "[rb] list stop: "
SIX_RE = re.compile(r" not_loadable 1=\d+ 2=\d+ 3=\d+ 4=\d+ 5=\d+ 6=(?P<six>\d+) ")
ON_RE = re.compile(r"\[rb\] rung2 on: at np=(?P<F>\d+) pad=(?P<pad>\S+) control=(?P<control>\S+)$")
REFUSED_MARK = "[rb] rung2 refused: "
LOST_MARK = "[rb] rung2 lost: "
LOAD_RE = re.compile(r"\[rb\] rung2 load np=(?P<np>\d+) at np=(?P<at>-?\d+) n=(?P<n>\d+) -> (?P<result>.+)$")
RESTORE_OK = "[rb] rung2 restore ok"
CONTROL_K = "[rb] rung2 control k: counters not restored"
PAD_RE = re.compile(r"\[rb\] rung2 pad applied np=(?P<np>\d+) user=(?P<user>\d+) buttons [0-9A-F]+->[0-9A-F]+$")
TOTALS_RE = re.compile(r"\[rb\] rung2 totals: loaded=(?P<loaded>\d+) refused=(?P<refused>.*) rerun_boundaries=\d+ "
                       r"report_pages_differ_max=\d+$")
SNAP_REFUSED_RE = re.compile(r"\[rb\] rung2 snapshot np=(?P<np>\d+) refused: (?P<why>.*)$")
HOLD_MARK = "[rb] rung2 hold: "
HOLD_RE = re.compile(r"\[rb\] rung2 hold: boundaries=(?P<b>\d+) cri=\d+ audio=\d+ limiter=\d+$")
PRINT_MARKS = ("[rb] rung2", "[rb] judge refused:", "[rb] judge stopped:", "[rb] close: driver still in its cut")
POSITIONAL = ("heapseg", "evict", "heapseg-p", "round_crossed")
FILES = ("digest", "sweep", "counters")
FILE_NAMES = {"digest": "digest.d4d", "sweep": "sweep.d4s", "counters": "counters.d4k"}
MAGIC = {"digest": b"D4NPDIG1", "sweep": b"D4NPSWP1", "counters": b"D4NPCNT1"}
# check --owner-table (T19 Step 6b; ledger A12, R430 (1)): the session's lines (np_session.cpp OpenOwnerTable), the
# table's line form (rb_owner_table.h ParseOwnerTable), its limits and the swept range (np_session.cpp kDataLo, kDataHi).
OWNER_ON_MARK = "[rb] owner table: entries="
OWNER_ON_RE = re.compile(r"\[rb\] owner table: entries=(\d+) bytes=(\d+) hash=([0-9A-F]{16})$")
OWNER_REFUSED_MARK = "[rb] owner table refused: "
OWNER_TABLE_RE = re.compile(rb"^([0-9A-Fa-f]{8}) ([0-9A-Fa-f]{1,8}) (\S+) \| (.*) \| (.*)$")
OWNER_SPACE = b" \t\n\r\x0b\x0c"  # the regular expression's bytes \s, rb_owner_table.cpp IsSpace
OWNER_MAX_ENTRIES, OWNER_MIN_LENGTH, OWNER_MAX_LENGTH = 64, 4, 0x1000
DATA_LO, DATA_HI = 0x82B70000, 0x835B0000
OWNER_WORDS_MAGIC = b"D4RBOWN1"
OWNER_FILES = {"sweep_owner": "sweep_owner.d4s", "owner_words": "owner_words.d4w"}


class Stop(Exception):
    """A verdict reached: code (1 FAIL, 2 NOT RUN or malformed), the verdict text, lines printed after it."""

    def __init__(self, code, why, details=()):
        super().__init__(why)
        self.code, self.why, self.details = code, why, list(details)


def pad_value(text):
    """None for "none", else (j, user, mask) as numbers (decimal or 0x hex); ValueError otherwise."""
    if text == "none":
        return None
    parts = text.split(":")
    if len(parts) != 3:
        raise ValueError(text)
    return tuple(int(p, 0) for p in parts)


def parse_line(text):
    """(kind, fields) for a line's "[rb] ..." text, or None for a line this tool does not read. Kinds: frame,
    events, heapseg, evict, heapseg-p, round_crossed, list_stop, on, refused, lost, load, restore_ok, control_k, pad,
    totals, snapshot_refused, hold, and bad (a frame, events, game heapseg, list stop or hold line out of its form)."""
    if text.startswith(FRAME_MARK):
        m = FRAME_RE.match(text)
        return ("frame", {k: int(m.group(k)) for k in FRAME_FIELDS}) if m else ("bad", {"what": "frame"})
    if text.startswith(EVENTS_MARK):
        m = EVENTS_RE.match(text)
        return ("events", {"closed_np": int(m.group("k"))}) if m else ("bad", {"what": "events"})
    if text.startswith(EVICT_MARK):
        return ("evict", {})
    if text.startswith(HEAPSEG_MARK):
        m = HEAPSEG_RE.match(text)
        return ("heapseg", {"fight": int(m.group("fight"))}) if m else ("bad", {"what": "heapseg"})
    if text.startswith(HEAPSEG_P_MARK):
        return ("heapseg-p", {})
    if text.startswith(ROUND_MARK):
        return ("round_crossed", {})
    if text.startswith(LIST_STOP_MARK):
        m = SIX_RE.search(text)
        return ("list_stop", {"six": int(m.group("six"))}) if m else ("bad", {"what": "list stop"})
    if text.startswith(REFUSED_MARK):
        return ("refused", {"why": text[len(REFUSED_MARK):]})
    if text.startswith(LOST_MARK):
        return ("lost", {"text": text[len(LOST_MARK):]})
    if text.startswith(HOLD_MARK):
        m = HOLD_RE.match(text)
        return ("hold", {"b": int(m.group("b"))}) if m else ("bad", {"what": "hold"})
    if text == RESTORE_OK:
        return ("restore_ok", {})
    if text == CONTROL_K:
        return ("control_k", {})
    m = ON_RE.match(text)
    if m:
        try:
            pad = pad_value(m.group("pad"))
        except ValueError:
            pad = "?" + m.group("pad")
        return ("on", {"F": int(m.group("F")), "pad": pad, "control": m.group("control")})
    m = LOAD_RE.match(text)
    if m:
        return ("load", {"np": int(m.group("np")), "at": int(m.group("at")), "n": int(m.group("n")),
                         "result": m.group("result")})
    m = PAD_RE.match(text)
    if m:
        return ("pad", {"np": int(m.group("np")), "user": int(m.group("user"))})
    m = TOTALS_RE.match(text)
    if m:
        return ("totals", {"loaded": int(m.group("loaded")), "refused": m.group("refused")})
    m = SNAP_REFUSED_RE.match(text)
    if m:
        return ("snapshot_refused", {"np": int(m.group("np")), "why": m.group("why")})
    return None


def is_printed(text):
    return text.startswith(PRINT_MARKS)


def read_log(path):
    """Every "[rb]" line of the file as (lineno, text, kind, fields), in file order. OSError if unreadable."""
    with open(path, "rb") as f:
        data = f.read()
    items = []
    for lineno, line in enumerate(data.decode("utf-8", errors="replace").split("\n"), 1):
        if line.endswith("\r"):
            line = line[:-1]
        at = line.find("[rb] ")
        if at < 0:
            continue
        text = line[at:]
        kind, fields = parse_line(text) or (None, {})
        items.append((lineno, text, kind, fields))
    return items


def first_bad(items):
    return next((it for it in items if it[2] == "bad"), None)


def taints(items):
    """[(np, lineno, text)]: each np frame a disqualifier line in items taints (pick's rule; S5 m10, m11). Positional
    lines take their neighbours among the frame lines of items only."""
    out = []
    frame_at = [i for i, it in enumerate(items) if it[2] == "frame"]
    for i, (lineno, text, kind, f) in enumerate(items):
        if kind == "events":
            if f["closed_np"] >= 0:
                out.append((f["closed_np"], lineno, text))
        elif kind == "frame":
            a = f["np"]
            if f["not_loadable"] != 0:
                out.append((a, lineno, text))
            if f["det"] > 0:
                out += [(a - 1, lineno, text), (a, lineno, text)]
            if f["overflow"] > 0:
                out += [(a - 1, lineno, text), (a, lineno, text)]
        elif kind in POSITIONAL:
            before = [j for j in frame_at if j < i]
            after = [j for j in frame_at if j > i]
            if before:
                out.append((items[before[-1]][3]["np"], lineno, text))
            if after:
                out.append((items[after[0]][3]["np"], lineno, text))
    return out


# ---- pick ---------------------------------------------------------------------------------------------------------
def spans_of(items, label):
    """(frame items, span index per frame item); Stop(2) on a broken span."""
    frames, span_ids, span, prev, stopped = [], [], -1, None, False
    for it in items:
        if it[2] == "list_stop":
            stopped = True
            continue
        if it[2] != "frame":
            continue
        f = it[3]
        if prev is None or f["n"] == 1 or stopped:
            span += 1
        elif f["n"] != prev["n"] + 1 or f["np"] != prev["np"] + 1:
            raise Stop(2, f"frame line {it[0]} breaks its span ({label})")
        frames.append(it)
        span_ids.append(span)
        prev, stopped = f, False
    return frames, span_ids


def pick(paths):
    logs = []
    for i, path in enumerate(paths, 1):
        try:
            items = read_log(path)
        except OSError as e:
            raise Stop(2, f"log {i}: cannot read {path}: {e.strerror or e}")
        bad = first_bad(items)
        if bad:
            raise Stop(2, f"log {i}: {bad[3]['what']} line {bad[0]} out of form")
        frames, span_ids = spans_of(items, f"log {i}")
        if not frames:
            raise Stop(2, f"no frame line in log {i}")
        logs.append((items, frames, span_ids))
    items1, frames1, spans1 = logs[0]
    seq1 = [(it[3]["n"], it[3]["np"]) for it in frames1]
    for i, (_, frames, _) in enumerate(logs[1:], 2):
        seq = [(it[3]["n"], it[3]["np"]) for it in frames]
        if seq != seq1:
            k = next((k for k in range(min(len(seq), len(seq1))) if seq[k] != seq1[k]), min(len(seq), len(seq1)))
            where = (f"frame line {frames[k][0]} n={seq[k][0]} np={seq[k][1]}" if k < len(seq) else "its end")
            theirs = f"n={seq1[k][0]} np={seq1[k][1]}" if k < len(seq1) else "its end"
            raise Stop(2, f"log {i} differs from log 1 at {where} (log 1: {theirs})")
    tainted = set()
    for items, _, _ in logs:
        tainted.update(np for np, _, _ in taints(items))
    n_lines = len(frames1)
    eligible = []
    for j, it in enumerate(frames1):
        F = it[3]["np"]
        ok = (it[3]["n"] >= 2 and j + 8 < n_lines and spans1[j + 8] == spans1[j]
              and not any(np in tainted for np in range(F - 1, F + 9)))
        eligible.append(ok)
    out = [f"rb_rung2_compare pick: logs={len(logs)} frame_lines={n_lines} spans={len(set(spans1))} "
           f"eligible={sum(eligible)}"]
    for i, (items, _, _) in enumerate(logs, 1):
        kinds = [it[2] for it in items]
        frames = [it[3] for it in items if it[2] == "frame"]
        out.append(f"disq log={i} events={kinds.count('events')} heapseg={kinds.count('heapseg')} "
                   f"evict={kinds.count('evict')} heapseg-p={kinds.count('heapseg-p')} "
                   f"round_crossed={kinds.count('round_crossed')} "
                   f"not_loadable={sum(1 for f in frames if f['not_loadable'] != 0)} "
                   f"det={sum(1 for f in frames if f['det'] > 0)} "
                   f"overflow={sum(1 for f in frames if f['overflow'] > 0)}")
    for i, (items, _, _) in enumerate(logs, 1):
        six = sum(it[3]["six"] for it in items if it[2] == "list_stop")
        f1 = sum(1 for it in items if it[2] == "heapseg" and it[3]["fight"] == 1)
        out.append(f"reason6 log={i} list_stop_6={six} heapseg_fight1={f1}")
    code = 0
    for t in range(3):
        lo, hi = t * n_lines // 3, (t + 1) * n_lines // 3
        mid = lo + (hi - lo) // 2
        j = next((j for j in range(mid, hi) if eligible[j]), None)
        if j is not None:
            F = frames1[j][3]["np"]
            out.append(f"pick third={t + 1} F={F} index={j} window={F}..{F + 8}")
            continue
        code = 1
        k = next((k for k in range(hi, n_lines) if eligible[k]), None)
        nxt = "none" if k is None else str(frames1[k][3]["np"])
        out.append(f"pick third={t + 1} none at or after the middle; next eligible after the third: F={nxt}")
    return code, out


# ---- check: the row files -------------------------------------------------------------------------------------------
def read_rows(path, kind):
    """{"header", "labels" [(name, start, end)], "rows" [(frame, bytes)] in file order}; Stop(2) when malformed."""
    if not os.path.isfile(path):
        raise Stop(2, f"missing {path}")
    try:
        with open(path, "rb") as f:
            d = f.read()
    except OSError as e:
        raise Stop(2, f"cannot read {path}: {e.strerror or e}")
    if d[:8] != MAGIC[kind]:
        raise Stop(2, f"bad magic in {path}")
    try:
        if kind == "digest":
            _, n = struct.unpack_from("<II", d, 8)
            regions = []
            for i in range(n):
                addr, length = struct.unpack_from("<II", d, 16 + 32 * i)
                regions.append((d[24 + 32 * i:48 + 32 * i].split(b"\0")[0].decode("utf-8", "replace"), addr, length))
            hsize, rsize, header = 16 + 32 * n, 8 + 8 * n, tuple(regions)
            labels = [("frame header", 4, 8)] + [(r[0], 8 + 8 * i, 16 + 8 * i) for i, r in enumerate(regions)]
        elif kind == "sweep":
            _, lo, hi, block, per = struct.unpack_from("<IIIII", d, 8)
            hsize, rsize, header = 32, 8 + 8 * per, (lo, hi, block, per)
            labels = [("sweep_first", 4, 8)] + [(f"block{i}", 8 + 8 * i, 16 + 8 * i) for i in range(per)]
        else:
            _, n = struct.unpack_from("<II", d, 8)
            names = [d[16 + 24 * i:40 + 24 * i].split(b"\0")[0].decode("utf-8", "replace") for i in range(n)]
            hsize, rsize, header = 16 + 24 * n, 8 + 4 * n, tuple(names)
            labels = [("frame header", 4, 8)] + [(nm, 8 + 4 * i, 12 + 4 * i) for i, nm in enumerate(names)]
    except struct.error:
        raise Stop(2, f"partial header in {path}")
    if len(d) < hsize:
        raise Stop(2, f"partial header in {path}")
    if (len(d) - hsize) % rsize:
        raise Stop(2, f"partial row in {path}")
    rows = [(struct.unpack_from("<I", d, off)[0], d[off:off + rsize]) for off in range(hsize, len(d), rsize)]
    return {"header": header, "labels": labels, "rows": rows}


def differing(labels, a, b):
    return [name for name, s, e in labels if a[s:e] != b[s:e]]


def run_status(path):
    """(status, quit text) from run_result.txt."""
    status, quit_ = "unknown", "no quit line"
    with open(path, "rb") as f:
        for line in f.read().decode("utf-8", errors="replace").split("\n"):
            line = line.rstrip("\r")
            if line.startswith("status ") and status == "unknown":
                status = line.split(None, 1)[1].strip()
            elif line.startswith("quit ") and quit_ == "no quit line":
                quit_ = line[len("quit "):].strip()
    return status, quit_


def counter_value(rows, i, labels):
    _, s, e = labels[i + 1]
    return [(f, struct.unpack("<I", b[s:e])[0]) for f, b in rows]


# ---- check --owner-table (T19 Step 6b; ledger A12, R430 (1)) --------------------------------------------------------
def owner_hash(entries):
    """FNV-1a 64 over the bytes of "%08X %X\\n" (address, length) per entry in file order (rb_owner_table.cpp
    TableHash); the owner and texts are not hashed."""
    h = 0xCBF29CE484222325
    for e in entries:
        for c in f"{e[0]:08X} {e[1]:X}\n".encode("ascii"):
            h = ((h ^ c) * 0x100000001B3) & 0xFFFFFFFFFFFFFFFF
    return h


def parse_owner_table(data, lo=DATA_LO, hi=DATA_HI):
    """The Python twin of rb_owner_table.cpp ParseOwnerTable over the file's bytes: ([(address, length, owner)], hash),
    or ValueError(<why>), the first refusal in file order, worded as the C++ words it."""
    entries, lines = [], []
    for n, line in enumerate(data.split(b"\n"), 1):
        if line.endswith(b"\r"):
            line = line[:-1]
        rest = line.lstrip(OWNER_SPACE)
        if not rest or rest[:1] == b"#":
            continue
        m = OWNER_TABLE_RE.match(line)
        if not m:
            raise ValueError(f"line {n}: malformed")
        a, ln = int(m.group(1), 16), int(m.group(2), 16)
        if a % 4:
            raise ValueError(f"line {n}: address not 4-aligned")
        if ln % 4:
            raise ValueError(f"line {n}: length not a multiple of 4")
        if not OWNER_MIN_LENGTH <= ln <= OWNER_MAX_LENGTH:
            raise ValueError(f"line {n}: length out of range")
        if a < lo or a + ln > hi:
            raise ValueError(f"line {n}: outside the swept range")
        for (b, bl, _), at_line in zip(entries, lines):
            if a < b + bl and b < a + ln:
                raise ValueError(f"line {n}: overlaps line {at_line}")
        if len(entries) >= OWNER_MAX_ENTRIES:
            raise ValueError(f"more than {OWNER_MAX_ENTRIES} entries")
        entries.append((a, ln, m.group(3).decode("utf-8", "replace")))
        lines.append(n)
    return entries, owner_hash(entries)


def read_owner_words(path):
    """owner_words.d4w: {"header" ((address, length), ...), "rows" [(frame, bytes)] in file order}; Stop(2) when
    malformed. A row: u32 frame (little-endian), then each entry's bytes as they lie in guest memory."""
    if not os.path.isfile(path):
        raise Stop(2, f"missing {path}")
    try:
        with open(path, "rb") as f:
            d = f.read()
    except OSError as e:
        raise Stop(2, f"cannot read {path}: {e.strerror or e}")
    if d[:8] != OWNER_WORDS_MAGIC:
        raise Stop(2, f"bad magic in {path}")
    if len(d) < 12 or len(d) < 12 + 8 * struct.unpack_from("<I", d, 8)[0]:
        raise Stop(2, f"partial header in {path}")
    n = struct.unpack_from("<I", d, 8)[0]
    header = tuple(struct.unpack_from("<II", d, 12 + 8 * i) for i in range(n))
    hsize, rsize = 12 + 8 * n, 4 + sum(ln for _, ln in header)
    if (len(d) - hsize) % rsize:
        raise Stop(2, f"partial row in {path}")
    return {"header": header,
            "rows": [(struct.unpack_from("<I", d, off)[0], d[off:off + rsize]) for off in range(hsize, len(d), rsize)]}


def owner_line(items, who):
    """The run's one "[rb] owner table: entries=.." line; Stop(2) for a refused line, none, several or one out of form."""
    refused = [it[1] for it in items if it[1].startswith(OWNER_REFUSED_MARK)]
    if refused:
        raise Stop(2, f"owner table refused in the {who} run: {refused[0][len(OWNER_REFUSED_MARK):]}")
    lines = [it[1] for it in items if it[1].startswith(OWNER_ON_MARK)]
    if not lines:
        raise Stop(2, f"no owner table line in the {who} run")
    if len(lines) > 1:
        raise Stop(2, f"{len(lines)} owner table lines in the {who} run")
    m = OWNER_ON_RE.match(lines[0])
    if not m:
        raise Stop(2, f"owner table line out of form in the {who} run")
    return lines[0], m


def owner_inputs(owner, items, t_dir, r_dir, t, r):
    """The --owner-table NOT RUN checks (after step 3b): the sweep's range against the table's, both runs' table lines,
    then their owner files."""
    lo, hi = t["sweep"]["header"][:2]  # the runs' headers are equal here (step 3b's "headers differ" check)
    if (lo, hi) != (DATA_LO, DATA_HI):  # the table was parsed against DATA_LO..DATA_HI, the blocks map by the header
        raise Stop(2, f"owner table: sweep range {lo:08X}..{hi:08X} differs from the table's range "
                      f"{DATA_LO:08X}..{DATA_HI:08X}")
    t_line, t_m = owner_line(items, "tested")
    r_line, _ = owner_line(owner["r_items"], "reference")
    if t_line != r_line:
        raise Stop(2, "owner table lines differ between the runs")
    if int(t_m.group(3), 16) != owner["hash"]:
        raise Stop(2, f"owner table hash {t_m.group(3)} differs from the file's {owner['hash']:016X}")
    want = tuple((a, ln) for a, ln, _ in owner["entries"])
    for who, d, run in (("tested", t_dir, t), ("reference", r_dir, r)):
        out = os.path.join(d, "out")
        run["sweep_owner"] = read_rows(os.path.join(out, OWNER_FILES["sweep_owner"]), "sweep")
        run["owner_words"] = read_owner_words(os.path.join(out, OWNER_FILES["owner_words"]))
    for who, run in (("tested", t), ("reference", r)):
        if run["sweep_owner"]["header"] != run["sweep"]["header"]:
            raise Stop(2, f"sweep_owner.d4s header differs from sweep.d4s in the {who} run")
        if run["owner_words"]["header"] != want:
            raise Stop(2, f"owner_words.d4w header differs from the table file in the {who} run")
        frames = [f for f, _ in run["sweep"]["rows"]]
        for key in ("sweep_owner", "owner_words"):
            if [f for f, _ in run[key]["rows"]] != frames:
                raise Stop(2, f"{OWNER_FILES[key]} frames differ from sweep.d4s in the {who} run")


def owner_pair(owner, step, f, raw_new, raw_old, own_new, own_old, w_new, w_old, geo):
    """One row pair of the sweep (step 8: re-run, first pass; step 9: tested, reference). Per slot: raw differs and
    owner equal -> every table word in that slot's block whose bytes differ between the words rows is recorded with
    its delta (big-endian u32, new minus old, mod 2^32, signed), and none differing is Stop(2); owner differs and raw
    equal is Stop(2); owner differs is left to the caller's row comparison (it names the block)."""
    lo, hi, block, per = geo
    nblocks = (hi - lo) // block
    first = struct.unpack_from("<I", own_new, 4)[0]
    masked = False
    for i in range(per):
        s, e = 8 + 8 * i, 16 + 8 * i
        raw_d, own_d = raw_new[s:e] != raw_old[s:e], own_new[s:e] != own_old[s:e]
        b_lo = lo + ((first + i) % nblocks) * block
        if own_d and not raw_d:
            raise Stop(2, f"owner files disagree: owner block {b_lo:08X} differs at frame {f} with the raw block equal")
        if not raw_d or own_d:
            continue
        words, off = [], 4
        for a, ln, name in owner["entries"]:
            for w in range(max(a, b_lo), min(a + ln, b_lo + block), 4):
                at_ = off + w - a
                vn, vo = struct.unpack_from(">I", w_new, at_)[0], struct.unpack_from(">I", w_old, at_)[0]
                if vn != vo:
                    d = (vn - vo) & 0xFFFFFFFF
                    words.append((w, name, d - (1 << 32) if d >= 1 << 31 else d))
            off += ln
        if not words:
            raise Stop(2, f"owner files disagree: raw block {b_lo:08X} differs at frame {f} with no table word "
                          f"differing")
        for w, name, d in words:
            rec = owner["masked"].setdefault(w, {"owner": name, "step8": 0, "step9": 0, "deltas": {}})
            rec[step] += 1
            rec["deltas"][d] = rec["deltas"].get(d, 0) + 1
        masked = True
    if masked:
        owner["pairs"] += 1


def owner_report(owner):
    """The lines printed before the verdict (the table parsed)."""
    out = [f"owner table: {owner['path']} entries={len(owner['entries'])} hash={owner['hash']:016X}"]
    for w in sorted(owner["masked"]):
        rec = owner["masked"][w]
        ds = [f"{d:+d}x{c}" for d, c in rec["deltas"].items()]
        text = ",".join(ds[:8]) + (f",+{len(ds) - 8} more" if len(ds) > 8 else "")
        out.append(f"owner masked {w:08X} {rec['owner']}: step8={rec['step8']} step9={rec['step9']} deltas={text}")
    out.append(f"owner masked: {len(owner['masked'])} words in {owner['pairs']} row pairs")
    return out


# ---- check: the steps -----------------------------------------------------------------------------------------------
def first_pass_window_lines(items, F):
    """k for the window line: file lines from the first pass's frame line of F-1 through its frame line of F+8."""
    ok_at = next((i for i, it in enumerate(items) if it[2] == "load" and it[3]["result"] == "kOk"), len(items))
    first = items[:ok_at]
    lo = next((it[0] for it in first if it[2] == "frame" and it[3]["np"] == F - 1), None)
    hi = next((it[0] for it in first if it[2] == "frame" and it[3]["np"] == F + 8), None)
    return hi - lo + 1 if lo is not None and hi is not None and hi >= lo else 0


def check_steps(t_dir, r_dir, F, pad_arg, control_arg, items, owner=None):
    # 1. unusable input: the tested log missing, the reference's row files, both runs' run_result.txt (R414 I1: the
    # tested run's own files are read at step 3b, after its death is judged at step 3)
    if owner is not None:  # --owner-table: the file is parsed first (T19 Step 6b)
        try:
            with open(owner["path"], "rb") as fh:
                data = fh.read()
        except OSError:
            raise Stop(2, f"owner table: cannot read {owner['path']}")
        try:
            owner["entries"], owner["hash"] = parse_owner_table(data)
        except ValueError as e:
            raise Stop(2, f"owner table: {e}")
    log_path = os.path.join(t_dir, "game.log")
    if items is None:
        raise Stop(2, f"missing {log_path}" if not os.path.isfile(log_path) else f"cannot read {log_path}")
    runs = {}
    for label, d in (("tested", t_dir), ("reference", r_dir)):
        out = os.path.join(d, "out")
        runs[label] = {}
        if label == "reference":
            runs[label].update({k: read_rows(os.path.join(out, FILE_NAMES[k]), k) for k in FILES})
        rr = os.path.join(out, "run_result.txt")
        if not os.path.isfile(rr):
            raise Stop(2, f"missing {rr}")
        runs[label]["status"] = run_status(rr)
        if runs[label]["status"][0] == "unknown":
            raise Stop(2, f"no status line in {rr}")
    t, r = runs["tested"], runs["reference"]
    for k in FILES:
        frames = [f for f, _ in r[k]["rows"]]
        bad_at = next((i for i in range(1, len(frames)) if frames[i] <= frames[i - 1]), None)
        if bad_at is not None:
            raise Stop(2, f"reference frames not strictly increasing in {FILE_NAMES[k]} at row {bad_at}")
    if r["status"][0] != "ok":
        raise Stop(2, f"reference run status {r['status'][0]}")
    names = list(r["counters"]["header"])
    for f, b in r["counters"]["rows"]:
        for i, name in enumerate(names):
            if name.startswith("fb_") and struct.unpack_from("<I", b, 8 + 4 * i)[0] != 0:
                raise Stop(2, f"reference {name} above 0 at frame {f} (a bad reference)")
    for k in FILES:
        have = {f for f, _ in r[k]["rows"]}
        missing = [f for f in range(F + 1, F + 9) if f not in have]
        if missing:
            raise Stop(2, f"np {','.join(map(str, missing))} not among the reference's frames in {FILE_NAMES[k]}")
    if owner is not None:  # --owner-table: the reference's game.log is read too
        r_log = os.path.join(r_dir, "game.log")
        if not os.path.isfile(r_log):
            raise Stop(2, f"missing {r_log}")
        try:
            owner["r_items"] = read_log(r_log)
        except OSError:
            raise Stop(2, f"cannot read {r_log}")

    # 2. the switch
    refused = [it for it in items if it[2] == "refused"]
    if refused:
        raise Stop(2, f"rung 2 refused: {refused[0][3]['why']}")
    ons = [it for it in items if it[2] == "on"]
    if not ons:
        raise Stop(2, "no on line")
    if len(ons) > 1:
        raise Stop(2, f"{len(ons)} on lines")
    on = ons[0][3]
    for field, line_v, arg_v in (("at", on["F"], F), ("pad", on["pad"], pad_arg), ("control", on["control"],
                                                                                    control_arg)):
        if line_v != arg_v:
            raise Stop(2, f"on line differs: {field}")

    # 3. the tested status
    loads = [it for it in items if it[2] == "load"]
    oks = [it for it in loads if it[3]["result"] == "kOk"]
    if t["status"][0] != "ok":
        load = "kOk" if oks else (refusal(loads[0]) if loads else "none")
        raise Stop(1, f"run status {t['status'][0]} ({t['status'][1]}); load: {load}")

    # 3b. the tested run's form (after step 3: a death can leave a cut row or a cut last log line, R414 I1)
    bad = first_bad(items)
    if bad:
        raise Stop(2, f"tested game.log line {bad[0]} out of form ({bad[3]['what']} line)")
    t.update({k: read_rows(os.path.join(t_dir, "out", FILE_NAMES[k]), k) for k in FILES})
    for k, what in (("digest", "digest region table"), ("sweep", "sweep lo/hi/block/per"),
                    ("counters", "counter names")):
        if t[k]["header"] != r[k]["header"]:
            raise Stop(2, f"headers differ: {what}")
    if owner is not None:  # --owner-table's NOT RUN checks (T19 Step 6b)
        owner_inputs(owner, items, t_dir, r_dir, t, r)

    # 4. the load
    if not oks:
        if loads:
            raise Stop(2, f"load refused: {refusal(loads[0])}")
        snap = next((it[3]["why"] for it in items if it[2] == "snapshot_refused"), None)
        tot = next((it[3]["refused"] for it in items if it[2] == "totals"), None)
        raise Stop(2, f"no load: {snap or tot or 'no totals line'}")
    if len(oks) > 1:
        raise Stop(2, f"{len(oks)} kOk load lines")
    ok = oks[0]
    if ok[3]["np"] != F or ok[3]["at"] != F + 8:
        raise Stop(2, f"load line differs: np={ok[3]['np']} at np={ok[3]['at']}")
    ok_i = items.index(ok)
    rest_i = next((i for i in range(ok_i + 1, len(items)) if items[i][2] == "restore_ok"), None)
    if rest_i is None:
        raise Stop(2, "no restore ok after the load")

    # 4b. lost (R414 m3 (b)): the re-run's np sequence left the replay: a run that ran and differs. Judged after the
    # kOk and restore ok lines, before the totals, pad and control k checks (R417 N2): a lost re-run repeats or skips
    # the pad's frame, or Finish times out with no totals line, and step 4 would read that as NOT RUN, a spare.
    lost = next((it for it in items[ok_i + 1:] if it[2] == "lost"), None)
    if lost is not None:
        raise Stop(1, f"rung 2 lost: {lost[3]['text']}")

    tot_i = next((i for i in range(rest_i + 1, len(items)) if items[i][2] == "totals"
                  and items[i][3]["loaded"] == 1), None)
    if tot_i is None:
        raise Stop(2, "no totals line after the restore")
    if pad_arg is not None:
        pads = [it for it in items if it[2] == "pad"]
        if not pads:
            raise Stop(2, "no pad applied line")
        if len(pads) > 1:
            raise Stop(2, f"{len(pads)} pad applied lines")
        if pads[0][3]["np"] != F + pad_arg[0]:
            raise Stop(2, "pad applied line differs: np")
        if pads[0][3]["user"] != pad_arg[1]:
            raise Stop(2, "pad applied line differs: user")
    if control_arg == "k":
        n_ctl = sum(1 for it in items if it[2] == "control_k")
        if n_ctl != 1:
            raise Stop(2, "no control k line" if n_ctl == 0 else f"{n_ctl} control k lines")

    # 4c. the re-run hold (T19 Step 6a): one line, after restore ok and before the totals, covering 8 boundaries
    holds = [i for i, it in enumerate(items) if it[2] == "hold"]
    if len(holds) != 1:
        raise Stop(1, f"hold line: {len(holds)} seen")
    if not rest_i < holds[0] < tot_i:
        raise Stop(1, "hold line out of order")
    if items[holds[0]][3]["b"] != 8:
        raise Stop(1, f"hold covered {items[holds[0]][3]['b']} boundaries")

    # 5. the sequence (the vacuity guard)
    block = list(range(F + 1, F + 9))
    for k in FILES:
        ref = [f for f, _ in r[k]["rows"]]
        got = [f for f, _ in t[k]["rows"]]
        at8 = ref.index(F + 8)
        want = ref[:at8 + 1] + block + ref[at8 + 1:]
        if got != want:
            i = next((i for i in range(min(len(got), len(want))) if got[i] != want[i]), min(len(got), len(want)))
            g = got[i] if i < len(got) else "none"
            w = want[i] if i < len(want) else "none"
            raise Stop(2, f"no re-run seen in {FILE_NAMES[k]}: {len(got)} rows for the reference's {len(ref)} + 8; "
                          f"first difference at row {i}: frame {g}, expected {w}")

    # 6. the window; the re-run ends at its own frame line of F+8 (R414 m3 (a): the totals line also prints at close)
    end = next((i for i in range(ok_i + 1, tot_i) if items[i][2] == "frame" and items[i][3]["np"] == F + 8),
               tot_i - 1)
    first, rerun = items[:ok_i], items[ok_i + 1:end + 1]
    seen_first = {it[3]["np"] for it in first if it[2] == "frame"}
    seen_rerun = {it[3]["np"] for it in rerun if it[2] == "frame"}
    for name, seen, want in (("first", seen_first, range(F - 1, F + 9)), ("rerun", seen_rerun, block)):
        missing = [np for np in want if np not in seen]
        if missing:
            raise Stop(2, f"window not seen: np {','.join(map(str, missing))} ({name})")
    dirty = sorted({(ln, text) for np, ln, text in taints(first) if F - 1 <= np <= F + 8})
    if dirty:
        raise Stop(2, f"window not clean: {len(dirty)} lines", [f"  log {ln}: {text}" for ln, text in dirty])
    dirty = []
    for ln, text, kind, f in rerun:
        if ((kind == "events" and F <= f["closed_np"] <= F + 7) or kind in POSITIONAL
                or (kind == "frame" and (f["not_loadable"] != 0 or f["det"] > 0 or f["overflow"] > 0))):
            dirty.append((ln, text))
    if dirty:
        raise Stop(1, f"re-run window not clean: {len(dirty)} lines", [f"  log {ln}: {text}" for ln, text in dirty])

    # 7. fallbacks (np_compare's rule: judge_counters adds fallbacks() to its problems; main fails the pair)
    rows = t["counters"]["rows"]
    labels = t["counters"]["labels"]
    fails = []
    if rows:
        top = max(f for f, _ in rows)
        for i, name in enumerate(names):
            if not name.startswith("fb_"):
                continue
            vals = counter_value(rows, i, labels)
            first_f = next((f for f, v in vals if v != 0), None)
            if first_f is not None:
                last_v = [v for f, v in vals if f == top][-1]
                fails.append(f"{name} = {last_v} (first at frame {first_f})")
    if fails:
        raise Stop(1, fails[0], [f"check FAIL: {x}" for x in fails[1:]])

    # 8. first pass vs re-run (--owner-table: the sweep through sweep_owner.d4s, each pair's raw rows read for the
    # masked words)
    def view(run, k):
        return run["sweep_owner"] if owner is not None and k == "sweep" else run[k]
    for k_frame in block:
        for k in FILES:
            pair_rows = [b for f, b in view(t, k)["rows"] if f == k_frame]
            if owner is not None and k == "sweep":
                raw = [b for f, b in t["sweep"]["rows"] if f == k_frame]
                ws = [b for f, b in t["owner_words"]["rows"] if f == k_frame]
                owner_pair(owner, "step8", k_frame, raw[1], raw[0], pair_rows[1], pair_rows[0], ws[1], ws[0],
                           t["sweep"]["header"])
            diff = differing(view(t, k)["labels"], pair_rows[0], pair_rows[1])
            if diff:
                raise Stop(1, f"first pass vs re-run at {k_frame}: {k} {','.join(diff)}")

    # 9. against the reference
    last = {k: dict(view(t, k)["rows"]) for k in FILES}  # a dict keeps the LAST row of each frame: wanted here
    refs = {k: dict(view(r, k)["rows"]) for k in FILES}
    if owner is not None:
        t_raw, r_raw = dict(t["sweep"]["rows"]), dict(r["sweep"]["rows"])
        t_w, r_w = dict(t["owner_words"]["rows"]), dict(r["owner_words"]["rows"])
    ref_frames = [f for f, _ in r["digest"]["rows"]]
    for f in ref_frames:
        for k in FILES:
            if f in refs[k] and f in last[k]:
                if owner is not None and k == "sweep":
                    owner_pair(owner, "step9", f, t_raw[f], r_raw[f], last[k][f], refs[k][f], t_w[f], r_w[f],
                               t["sweep"]["header"])
                diff = differing(view(t, k)["labels"], last[k][f], refs[k][f])
                if diff:
                    raise Stop(1, f"tested vs reference at {f}: {k} {','.join(diff)}")
    text = (f"rerun {F + 1}..{F + 8} equal to the first pass in digest, sweep, counters; {len(ref_frames)} frames "
            f"equal to the reference")
    return text if owner is None else text + f" (owner table: {len(owner['masked'])} words masked)"


def refusal(load_item):
    res = load_item[3]["result"]
    return res[len("refused "):] if res.startswith("refused ") else res


def check(args):
    t_dir, r_dir, F = args.tested, args.reference, args.at
    print(f"rb_rung2_compare check: tested={t_dir} reference={r_dir} at={F} pad={args.pad} control={args.control}")
    try:
        return check_body(args)
    except Exception as e:  # a tool error (R414 m1): exit 3, never a verdict's code
        print(f"check ERROR: tool error: {type(e).__name__}: {e}")
        return 3


def check_body(args):
    """check after its header line: the printed lines, then the steps; returns the exit code of a verdict."""
    t_dir, r_dir, F = args.tested, args.reference, args.at
    try:
        items = read_log(os.path.join(t_dir, "game.log"))
    except OSError:
        items = None
    for ln, text, _, _ in items or []:
        if is_printed(text):
            print(f"log {ln}: {text}")
    print(f"window: {first_pass_window_lines(items or [], F)} lines in np {F - 1}..{F + 8}")
    keys = os.path.join(t_dir, "out", "rung2_keys.txt")
    if os.path.isfile(keys):
        with open(keys, "rb") as f:
            print(f"keys file: {len(f.read().splitlines())} lines")
    else:
        print("keys file: none")
    owner = None if args.owner_table is None else {"path": args.owner_table, "masked": {}, "pairs": 0}
    try:
        try:
            pad_arg = pad_value(args.pad)
        except ValueError:
            raise Stop(2, f"bad --pad {args.pad}")
        if args.control not in ("k", "none"):
            raise Stop(2, f"bad --control {args.control}")
        text = check_steps(t_dir, r_dir, F, pad_arg, args.control, items, owner)
    except Stop as s:
        if owner is not None and "hash" in owner:
            for line in owner_report(owner):
                print(line)
        print(f"check {'FAIL' if s.code == 1 else 'NOT RUN'}: {s.why}")
        for line in s.details:
            print(line)
        return s.code
    if owner is not None:
        for line in owner_report(owner):
            print(line)
    print(f"check PASS: {text}")
    return 0


def main():
    ap = argparse.ArgumentParser(description="rung 2's compare tool: pick and check (see the module docstring)")
    sub = ap.add_subparsers(dest="cmd", required=True)
    pk = sub.add_parser("pick")
    pk.add_argument("logs", nargs="+")
    ck = sub.add_parser("check")
    ck.add_argument("tested")
    ck.add_argument("reference")
    ck.add_argument("--at", type=int, required=True)
    ck.add_argument("--pad", default="none")
    ck.add_argument("--control", default="none")
    ck.add_argument("--owner-table", default=None)
    args = ap.parse_args()
    if args.cmd == "pick":
        try:
            code, out = pick(args.logs)
        except Stop as s:
            print(f"rb_rung2_compare pick: malformed: {s.why}")
            sys.exit(2)
        except Exception as e:  # a tool error (R414 m1): exit 3
            print(f"pick ERROR: tool error: {type(e).__name__}: {e}")
            sys.exit(3)
        for line in out:
            print(line)
        sys.exit(code)
    sys.exit(check(args))


if __name__ == "__main__":
    main()
