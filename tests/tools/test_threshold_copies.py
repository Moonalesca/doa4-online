"""Drift test for src/doa4_threshold_readers.cpp (costume library Task 9, ruling C61).

The file holds copies of the game's two threshold-table readers, sub_8249A710 (generated .15.cpp) and sub_824C5BD0
(generated .16.cpp). Each copy is the generated body verbatim plus ONE added line, right after the line that forms the
table offset, ending with the marker `// threshold_clamp`. This test fails when a copy differs from its generated body in
any other way, when the marker line is missing, moved or doubled, and when a reader is hooked anywhere else.

Run: py -3 -I tests/tools/test_threshold_copies.py -v (from the repository root).
"""

import glob
import os
import unittest

ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), "..", ".."))
GENERATED = os.path.join(ROOT, "generated", "default")
COPIES = os.path.join(ROOT, "src", "doa4_threshold_readers.cpp")
MARKER = "// threshold_clamp"

# name, generated file, the offset line the marker line follows, the marker line (stripped)
READERS = (
    ("sub_8249A710", "dead_or_alive_4_recomp.15.cpp",
     "ctx.r5.u64 = __builtin_rotateleft64(ctx.r6.u32 | (ctx.r6.u64 << 32), 2) & 0xFFFFFFFC;",
     "ctx.r5.u64 = uint32_t(doa4::unlocks::ThresholdRead(ctx.r30.u32, 2)) << 2;  " + MARKER),
    ("sub_824C5BD0", "dead_or_alive_4_recomp.16.cpp",
     "ctx.r6.u64 = __builtin_rotateleft64(ctx.r7.u32 | (ctx.r7.u64 << 32), 2) & 0xFFFFFFFC;",
     "ctx.r6.u64 = uint32_t(doa4::unlocks::ThresholdRead(ctx.r11.u32, 2)) << 2;  " + MARKER),
)


def read_lines(path):
    with open(path, encoding="utf-8", newline="") as f:
        return f.read().replace("\r\n", "\n").split("\n")


def body(lines, header):
    starts = [i for i, line in enumerate(lines) if line == header]
    if len(starts) != 1:
        raise AssertionError(f"{header!r}: {len(starts)} definitions")
    out = []
    i = starts[0] + 1
    while lines[i] != "}":
        out.append(lines[i])
        i += 1
    return out


def generated_body(name, gen_file):
    return body(read_lines(os.path.join(GENERATED, gen_file)), f"DEFINE_REX_FUNC({name}) {{")


def copy_body(lines, name):
    return body(lines, f"static void CopyOf_{name}(PPCContext& __restrict ctx, uint8_t* base) {{")


def drift_problems(gen, ours, name, anchor, marker_line):
    """Every difference between our copy and the generated body that the one-added-line rule does not allow."""
    problems = []
    marks = [i for i, line in enumerate(ours) if MARKER in line]
    if len(marks) != 1:
        return [f"{name}: {len(marks)} marker lines, expected 1"]
    m = marks[0]
    if ours[m].strip() != marker_line:
        problems.append(f"{name}: marker line is {ours[m].strip()!r}")
    if m == 0 or ours[m - 1].strip() != anchor:
        problems.append(f"{name}: marker line does not follow the offset line")
    rest = ours[:m] + ours[m + 1:]
    if rest != gen:
        first = next((i for i, (a, b) in enumerate(zip(rest, gen)) if a != b), min(len(rest), len(gen)))
        problems.append(f"{name}: differs from the generated body at body line {first} ({len(rest)} vs {len(gen)} lines)")
    return problems


class ThresholdCopies(unittest.TestCase):
    def setUp(self):
        self.assertTrue(os.path.isfile(COPIES), f"missing {COPIES}")
        self.ours = read_lines(COPIES)

    def test_each_copy_differs_only_by_the_marker_line(self):
        for name, gen_file, anchor, marker_line in READERS:
            with self.subTest(name=name):
                gen = generated_body(name, gen_file)
                self.assertEqual(sum(1 for line in gen if line.strip() == anchor), 1, "offset line not unique")
                self.assertEqual(drift_problems(gen, copy_body(self.ours, name), name, anchor, marker_line), [])

    def test_marker_lines_in_the_file(self):
        self.assertEqual(sum(1 for line in self.ours if MARKER in line), len(READERS))

    def test_each_reader_hooked_once_and_calls_its_copy(self):
        for name, _, _, _ in READERS:
            with self.subTest(name=name):
                hooks = []
                for path in glob.glob(os.path.join(ROOT, "src", "**", "*.cpp"), recursive=True):
                    hooks += [path for line in read_lines(path) if line.startswith(f"REX_HOOK_RAW({name})")]
                self.assertEqual([os.path.basename(p) for p in hooks], ["doa4_threshold_readers.cpp"])
                line = next(line for line in self.ours if line.startswith(f"REX_HOOK_RAW({name})"))
                self.assertIn(f"CopyOf_{name}(ctx, base);", line)

    # Controls: the checker goes red on the drift it exists for.
    def mutated(self, edit):
        name, gen_file, anchor, marker_line = READERS[0]
        gen = generated_body(name, gen_file)
        ours = list(copy_body(self.ours, name))
        edit(ours)
        return drift_problems(gen, ours, name, anchor, marker_line)

    def test_control_clean_copy_passes(self):
        self.assertEqual(self.mutated(lambda ours: None), [])

    def test_control_one_extra_changed_line_fails(self):
        def edit(ours):
            i = next(i for i, line in enumerate(ours) if "addi r6,r30,-2" in line) + 1
            ours[i] = ours[i].replace("-2", "-3")
        self.assertNotEqual(self.mutated(edit), [])

    def test_control_marker_line_removed_fails(self):
        self.assertNotEqual(self.mutated(lambda ours: ours.__delitem__(next(i for i, l in enumerate(ours) if MARKER in l))), [])

    def test_control_marker_line_moved_fails(self):
        def edit(ours):
            i = next(i for i, line in enumerate(ours) if MARKER in line)
            ours.insert(i + 2, ours.pop(i))
        self.assertNotEqual(self.mutated(edit), [])


if __name__ == "__main__":
    unittest.main()
