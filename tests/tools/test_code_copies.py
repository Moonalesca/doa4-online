"""Drift test for our hand copies of generated guest functions (costume library plan, Task 3).

src/doa4_file_readers.cpp holds copies of the game's four file-table readers (sub_82402600, sub_824026E8, sub_82402910,
sub_824029F0). Each copy is the generated body (generated/default, looked up by name) with one kind of
change: every load that reads a row of the retail file table (base 0x82C3B2E8, formed by `+ -19736` after
`lis -32060`; the row's u8 archive at +0 and its be16 entry at +2) reads at Row(call, file) instead, where file is the
offset register >> 2 (the original indexes by 4 * file). Each changed line ends with the marker `// file_rows`.

This test takes both bodies and requires, line for line and byte for byte (only the line ending is normalised): every
line of ours equals the generated line at the same place, except at the generated table reads, where ours is exactly
the marker line built from that read (same destination register, same width, same offset register, `+ 2` for the
entry). A table read is found from the generated text itself: the register set on the `+ -19736` line, a register set
from it by `+ 2`, until either is overwritten. The census (notes/research/2026-11-24-c250-census.md Q1) counts seven
read sites, 2/2/1/2 over the four functions, made of 11 load instructions; both counts are pinned.

Run: py -3 -I tests/tools/test_code_copies.py   (binds nothing, writes nothing)
"""
import os
import re
import sys
import unittest

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
sys.dont_write_bytecode = True  # the release suite allows no tools/__pycache__
sys.path.insert(0, os.path.join(ROOT, "tools"))
from generated_bodies import generated_function, generated_names  # noqa: E402

COPIES = os.path.join(ROOT, "src", "doa4_file_readers.cpp")
MARKER = "// file_rows"

# Per reader: (read sites, load lines). Sites from the census Q1/Q2 (2/2/1/2 = 7); loads counted in the generated bodies
# (a site in sub_82402600 / sub_824029F0 is a pair: lbzx archive + lhzx entry).
EXPECTED = {
    "sub_82402600": (2, 4),
    "sub_824026E8": (2, 2),
    "sub_82402910": (1, 1),
    "sub_824029F0": (2, 4),
}

BASE_RE = re.compile(r"^\s*ctx\.r(\d+)\.s64 = ctx\.r\d+\.s64 \+ -19736;$")
PLUS2_RE = re.compile(r"^\s*ctx\.r(\d+)\.s64 = ctx\.r(\d+)\.s64 \+ 2;$")
LOAD_RE = re.compile(r"^(\s*)ctx\.r(\d+)\.u64 = REX_LOAD_U(8|16)\(ctx\.r(\d+)\.u32 \+ ctx\.r(\d+)\.u32\);$")
ASSIGN_RE = re.compile(r"^\s*ctx\.r(\d+)\.[us]64 = ")


def read_lines(path):
    with open(path, encoding="utf-8", newline=None) as f:  # universal newlines: CRLF and LF read alike
        return f.read().split("\n")


def body(lines, header):
    """The lines strictly between `header` (a whole line) and the first following line that is exactly '}'."""
    starts = [i for i, line in enumerate(lines) if line == header]
    if len(starts) != 1:
        raise LookupError(f"{header!r} found {len(starts)} times")
    out = []
    for line in lines[starts[0] + 1:]:
        if line == "}":
            return out
        out.append(line)
    raise LookupError(f"{header!r}: no closing line")


def copy_body(lines, name):
    return body(lines, f"static void CopyOf_{name}(PPCContext& __restrict ctx, uint8_t* base, Call& call) {{")


def table_reads(gen):
    """{line index: the marker line that must replace it} for every table read in a generated body.

    Raises ValueError when the body does not form the table base exactly once or a read has an unexpected shape."""
    bases = {}  # register -> byte offset from the table base (0 or 2)
    formations = 0
    reads = {}
    for i, line in enumerate(gen):
        m = BASE_RE.match(line)
        if m:
            formations += 1
            bases[m.group(1)] = 0
            continue
        m = PLUS2_RE.match(line)
        if m and m.group(2) in bases and bases[m.group(2)] == 0:
            bases[m.group(1)] = 2
            continue
        m = LOAD_RE.match(line)
        if m:
            indent, dest, width, a, b = m.groups()
            if (a in bases) == (b in bases):
                if a in bases:
                    raise ValueError(f"line {i}: both operands are table bases: {line.strip()}")
            else:
                offset_reg, base_reg = (b, a) if a in bases else (a, b)
                extra = bases[base_reg]
                if (width, extra) not in (("8", 0), ("16", 2)):
                    raise ValueError(f"line {i}: table read of width {width} at +{extra}: {line.strip()}")
                plus = " + 2" if extra else ""
                reads[i] = f"{indent}ctx.r{dest}.u64 = REX_LOAD_U{width}(Row(call, ctx.r{offset_reg}.u32 >> 2){plus});  {MARKER}"
        m = ASSIGN_RE.match(line)
        if m and m.group(1) in bases:
            del bases[m.group(1)]  # overwritten: no longer the table base
    if formations != 1:
        raise ValueError(f"the table base is formed {formations} times (expected 1)")
    return reads


def sites(indices, lines):
    """Read sites: runs of read lines with only PowerPC comment lines between them (a pair lbzx/lhzx is one site)."""
    count, last = 0, None
    for i in sorted(indices):
        if last is None or any(not lines[j].strip().startswith("//") for j in range(last + 1, i)):
            count += 1
        last = i
    return count


def drift_problems(gen, ours, name):
    """Every difference between our copy and the generated body that the marker rule does not allow."""
    problems = []
    try:
        reads = table_reads(gen)
    except ValueError as e:
        return [f"{name}: generated body: {e}"]
    want_sites, want_loads = EXPECTED[name]
    if sites(reads, gen) != want_sites or len(reads) != want_loads:
        problems.append(f"{name}: generated body has {sites(reads, gen)} read sites / {len(reads)} loads, "
                        f"expected {want_sites} / {want_loads}")
    if len(ours) != len(gen):
        problems.append(f"{name}: our copy has {len(ours)} lines, the generated body {len(gen)}")
    for i in range(min(len(gen), len(ours))):
        if i in reads:
            if ours[i] != reads[i]:
                problems.append(f"{name} line {i}: expected {reads[i].strip()!r} for generated {gen[i].strip()!r}, "
                                f"got {ours[i].strip()!r}")
        elif ours[i] != gen[i]:
            problems.append(f"{name} line {i}: {ours[i].strip()!r} differs from generated {gen[i].strip()!r}")
    markers = sum(1 for line in ours if MARKER in line)
    if markers != want_loads:
        problems.append(f"{name}: {markers} marker lines, expected {want_loads}")
    return problems


class GeneratedCensus(unittest.TestCase):
    """The generated side alone (passes without our copies): the census's counts hold in the bodies we copy."""

    def test_reads_per_reader(self):
        found = {}
        for name in EXPECTED:
            body_lines = generated_function(name)
            reads = table_reads(body_lines)
            found[name] = (sites(reads, body_lines), len(reads))
        print("generated read sites / loads:", found)
        self.assertEqual(found, EXPECTED)
        self.assertEqual(sum(s for s, _ in found.values()), 7)  # census Q1: seven read sites
        self.assertEqual(sum(n for _, n in found.values()), 11)  # census Q1: 11 indexed loads

    def test_only_the_readers_form_the_table_base(self):
        # census Q1: the 4 readers' formations (`lis -32060` then `+ -19736`) are the only ones in the whole program
        found = {}
        for name in generated_names():
            lines = generated_function(name)
            if not any("ctx.r" in line and line.endswith(" + -19736;") for line in lines):
                continue
            formed = sum(1 for line in lines if BASE_RE.match(line))
            if formed and any(line.endswith(".s64 = -2101084160;") for line in lines):
                found[name] = formed
        self.assertEqual(found, {name: 1 for name in EXPECTED})


class CopiesMatchGenerated(unittest.TestCase):
    def setUp(self):
        self.assertTrue(os.path.isfile(COPIES), f"missing {COPIES}")
        self.our_lines = read_lines(COPIES)

    def pair(self, name):
        return generated_function(name), copy_body(self.our_lines, name)

    def test_each_copy_differs_only_by_the_marker_rule(self):
        for name in EXPECTED:
            with self.subTest(name=name):
                gen, ours = self.pair(name)
                problems = drift_problems(gen, ours, name)
                self.assertEqual(problems, [], "\n".join(problems))
                print(f"{name}: {len(ours)} lines, {sum(1 for l in ours if MARKER in l)} marker lines, equal")

    def test_marker_lines_in_the_file(self):
        # 11 in the copies, none anywhere else in the file
        lines = [line for line in self.our_lines if MARKER in line]
        self.assertEqual(len(lines), sum(n for _, n in EXPECTED.values()), "\n".join(lines))

    def test_each_reader_hooked_once_and_calls_its_copy(self):
        text = "\n".join(self.our_lines)
        for name in EXPECTED:
            with self.subTest(name=name):
                self.assertEqual(text.count(f"REX_HOOK_RAW({name}) {{"), 1)
                hook = body(self.our_lines, f"REX_HOOK_RAW({name}) {{")
                calls = [line for line in hook if f"CopyOf_{name}(ctx, base, call);" in line]
                self.assertEqual(len(calls), 1, "\n".join(hook))
                self.assertFalse(any(f"__imp__{name}" in line for line in hook), "the hook must not call the original")

    # Controls: the check is shown to fail on each kind of drift, on the real bodies.
    def mutated(self, name, edit):
        gen, ours = self.pair(name)
        ours = list(ours)
        edit(gen, ours)
        return drift_problems(gen, ours, name)

    def first_marker(self, ours):
        return next(i for i, line in enumerate(ours) if MARKER in line)

    def test_control_clean_copy_passes(self):
        for name in EXPECTED:
            self.assertEqual(self.mutated(name, lambda gen, ours: None), [])

    def test_control_one_extra_changed_line_fails(self):
        def edit(gen, ours):
            i = next(i for i, line in enumerate(ours) if "ctx.r1.u32 = ea;" in line)
            ours[i] = ours[i].replace("ea;", "ea + 0;")
        for name in EXPECTED:
            self.assertNotEqual(self.mutated(name, edit), [], name)

    def test_control_marker_line_removed_fails(self):
        def edit(gen, ours):
            del ours[self.first_marker(ours)]
        for name in EXPECTED:
            self.assertNotEqual(self.mutated(name, edit), [], name)

    def test_control_table_read_left_as_generated_fails(self):
        def edit(gen, ours):
            i = self.first_marker(ours)
            ours[i] = gen[i]
        for name in EXPECTED:
            self.assertNotEqual(self.mutated(name, edit), [], name)

    def test_control_marker_comment_dropped_fails(self):
        def edit(gen, ours):
            i = self.first_marker(ours)
            ours[i] = ours[i].replace("  " + MARKER, "")
        for name in EXPECTED:
            self.assertNotEqual(self.mutated(name, edit), [], name)

    def test_control_wrong_file_register_fails(self):
        def edit(gen, ours):
            i = self.first_marker(ours)
            ours[i] = re.sub(r"Row\(call, ctx\.r(\d+)", lambda m: f"Row(call, ctx.r{int(m.group(1)) ^ 1}", ours[i])
        for name in EXPECTED:
            self.assertNotEqual(self.mutated(name, edit), [], name)

    def test_control_entry_offset_dropped_fails(self):
        def edit(gen, ours):
            i = next(i for i, line in enumerate(ours) if MARKER in line and "+ 2)" in line)
            ours[i] = ours[i].replace(" + 2)", ")")
        for name in ("sub_82402600", "sub_824029F0"):  # the two readers that read the entry
            self.assertNotEqual(self.mutated(name, edit), [], name)

    def test_control_extra_marker_line_fails(self):
        def edit(gen, ours):
            ours.insert(1, "\t" + MARKER)
        for name in EXPECTED:
            self.assertNotEqual(self.mutated(name, edit), [], name)


# Task 3 follow-up (ruling C28): two lines outside the copied bodies that the marker rule cannot see.
# (a) Row() is where every marked read gets its address: it must return the installed table's row, not the retail one.
# (b) The poll hook's first statement is the trace call that the generated sub_824026E8 made before Task 3 moved it here.
ROW_HEADER = "uint32_t Row(Call& call, uint32_t file) {"
ROW_RETURN = "  return fr::RowAddress(fr::Installed(), file);"
POLL_HOOK = "REX_HOOK_RAW(sub_824026E8) {"
POLL_TRACE = "doa4::np::det::TraceRead(doa4::np::det::kRdCall0, uint32_t(ctx.lr));"


def pin_problems(lines):
    """What is wrong with the two pinned lines in the copies file (an empty list when both hold)."""
    problems = []
    try:
        row = body(lines, ROW_HEADER)
    except LookupError as e:
        problems.append(f"Row(): {e}")
    else:
        returns = [line for line in row if line.strip().startswith("return")]
        if returns != [ROW_RETURN]:
            problems.append(f"Row(): return lines {returns!r}, expected [{ROW_RETURN!r}]")
    try:
        hook = body(lines, POLL_HOOK)
    except LookupError as e:
        problems.append(f"poll hook: {e}")
    else:
        statements = [line.split("//", 1)[0].strip() for line in hook]
        statements = [s for s in statements if s]
        if not statements or statements[0] != POLL_TRACE:
            problems.append(f"poll hook: first statement {statements[:1]!r}, expected {POLL_TRACE!r}")
    return problems


class PinnedLines(unittest.TestCase):
    def setUp(self):
        self.our_lines = read_lines(COPIES)

    def test_row_and_poll_trace_hold(self):
        self.assertEqual(pin_problems(self.our_lines), [])

    def edited(self, old, new):
        hits = [i for i, line in enumerate(self.our_lines) if line == old]
        self.assertEqual(len(hits), 1, old)  # the control's edit lands exactly once
        lines = list(self.our_lines)
        if new is None:
            del lines[hits[0]]
        else:
            lines[hits[0]] = new
        self.assertNotEqual(lines, self.our_lines)
        return pin_problems(lines)

    def test_control_row_returning_the_retail_row_fails(self):
        problems = self.edited(ROW_RETURN, "  return fr::kRetailTable + 4 * file;")
        self.assertEqual(len(problems), 1, problems)
        self.assertTrue(problems[0].startswith("Row():"), problems)

    def test_control_trace_line_deleted_fails(self):
        trace = [line for line in self.our_lines if POLL_TRACE in line]
        self.assertEqual(len(trace), 1, trace)
        problems = self.edited(trace[0], None)
        self.assertEqual(len(problems), 1, problems)
        self.assertTrue(problems[0].startswith("poll hook:"), problems)


# ---- The fifth copy (costume limit plan Task 13): the costume list drawer sub_82528190 in src/doa4_select_drawer.cpp.
# A different rule from the readers': every line of the copy that differs from the generated body (changed or added)
# ends with the marker `// window`; every other line equals the generated line it stands for; no generated line is
# dropped without a marked line in its place. The lines aligned by difflib (no junk heuristic), the marker count and
# the generated lines the marked ones replace are pinned.
WINDOW_COPY = os.path.join(ROOT, "src", "doa4_select_drawer.cpp")
WINDOW_NAME = "sub_82528190"
WINDOW_HEADER = "static void CopyOf_sub_82528190(PPCContext& __restrict ctx, uint8_t* base, Window& window) {"
WINDOW_MARKER = "  // window"
WINDOW_MARKERS = 3
# The generated lines the copy changes: the loop's start (i = 0), its draw call, its end test.
WINDOW_REPLACED = [
    "\tctx.r31.u64 = ctx.r10.u64;",
    "\tsub_823BB470(ctx, base);",
    "\tctx.cr6.Compare<i32>(ctx.r31.s32, ctx.r25.s32, ctx.xer);",
]


def window_problems(gen, ours):
    """Every difference between the drawer copy and the generated body that the window rule does not allow."""
    import difflib

    problems = []
    replaced = []
    matcher = difflib.SequenceMatcher(None, gen, ours, autojunk=False)
    for tag, g0, g1, o0, o1 in matcher.get_opcodes():
        if tag == "equal":
            continue
        unmarked = [line for line in ours[o0:o1] if not line.endswith(WINDOW_MARKER)]
        if unmarked:
            problems.append(f"{WINDOW_NAME}: changed or added lines without the marker: {unmarked!r}")
        if tag in ("replace", "delete"):
            replaced.extend(gen[g0:g1])
        if tag == "delete":
            problems.append(f"{WINDOW_NAME}: generated lines dropped with nothing marked in their place: {gen[g0:g1]!r}")
    if replaced != WINDOW_REPLACED:
        problems.append(f"{WINDOW_NAME}: the generated lines changed are {replaced!r}, expected {WINDOW_REPLACED!r}")
    markers = sum(1 for line in ours if line.endswith(WINDOW_MARKER))
    if markers != WINDOW_MARKERS:
        problems.append(f"{WINDOW_NAME}: {markers} marker lines, expected {WINDOW_MARKERS}")
    return problems


class WindowCopyMatchesGenerated(unittest.TestCase):
    def setUp(self):
        self.assertTrue(os.path.isfile(WINDOW_COPY), f"missing {WINDOW_COPY}")
        self.gen = generated_function(WINDOW_NAME)
        self.our_lines = read_lines(WINDOW_COPY)
        self.ours = body(self.our_lines, WINDOW_HEADER)

    def test_copy_differs_only_by_marked_lines(self):
        problems = window_problems(self.gen, self.ours)
        self.assertEqual(problems, [], "\n".join(problems))
        print(f"{WINDOW_NAME}: {len(self.ours)} lines, generated {len(self.gen)}, "
              f"{sum(1 for l in self.ours if l.endswith(WINDOW_MARKER))} marker lines, the rest equal")

    def test_marker_lines_in_the_file(self):
        lines = [line for line in self.our_lines if "// window" in line]
        self.assertEqual(len(lines), WINDOW_MARKERS, "\n".join(lines))

    def test_each_replaced_line_is_in_the_generated_body_once(self):
        for line in WINDOW_REPLACED:
            self.assertEqual(self.gen.count(line), 1, line)

    # Controls on the real bodies: the rule is shown to fail on each kind of drift.
    def mutated(self, edit):
        ours = list(self.ours)
        edit(ours)
        self.assertNotEqual(ours, self.ours)
        return window_problems(self.gen, ours)

    def test_control_clean_copy_passes(self):
        self.assertEqual(window_problems(self.gen, list(self.ours)), [])

    def test_control_one_extra_changed_line_fails(self):
        def edit(ours):
            i = next(i for i, line in enumerate(ours) if line == "\tctx.r26.s64 = 131;")
            ours[i] = "\tctx.r26.s64 = 156;"
        problems = self.mutated(edit)
        self.assertNotEqual(problems, [])
        self.assertTrue(any("without the marker" in p for p in problems), problems)

    def test_control_marker_line_removed_fails(self):
        def edit(ours):
            del ours[next(i for i, line in enumerate(ours) if line.endswith(WINDOW_MARKER))]
        problems = self.mutated(edit)
        self.assertNotEqual(problems, [])
        self.assertTrue(any("dropped" in p for p in problems), problems)

    def test_control_extra_marked_line_fails(self):
        def edit(ours):
            ours.insert(1, "\tBegin(ctx, base, window);" + WINDOW_MARKER)
        self.assertNotEqual(self.mutated(edit), [])

    def test_control_generated_line_dropped_fails(self):
        def edit(ours):
            del ours[next(i for i, line in enumerate(ours) if line == "\tctx.r26.s64 = ctx.r26.s64 + 25;")]
        self.assertNotEqual(self.mutated(edit), [])


if __name__ == "__main__":
    unittest.main(verbosity=2)
