"""Tests for the DOA2U importer's library manifest format 2 reader (DOA2U phase 2 plan, Task 13a).

tools/doa2u_importer/manifest2.py ports the game's parser (src/doa4_library.cpp, ParseLibraryManifest and class
Format2) and the host test's verdict form (tests/host/library_host_test.cpp, Render). The agreement test reads the SAME
case folder as the C++ host test (tests/data/library_manifest_cases/) and requires every verdict line for line. The
other tests cover rules no case reaches; their expected texts are copied from the C++ literals they cite.

Every fixture here is synthetic or one of the shared cases (made-up names and hashes): no game file is read.

Run: py -3 -I tests/tools/test_doa2u_manifest2.py   (writes only under per-test temporary folders)
"""
import hashlib
import os
import re
import shutil
import sys
import tempfile
import unittest

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
if ROOT not in sys.path:
    sys.path.insert(0, ROOT)

from tools.doa2u_importer import manifest2  # noqa: E402

CASES = os.path.join(ROOT, "tests", "data", "library_manifest_cases")

# library_host_test.cpp:791-796 (kRequiredCases): each must be in the folder.
REQUIRED_CASES = [
    "v2_minimal_outfit", "v2_shared_part", "v2_fold_order", "v2_undeclared_file_skips", "v2_declared_twice_skips",
    "v2_body_count_mismatch_skips_short", "v2_body_count_mismatch_skips_long", "v2_part_other_character_refused",
    "v2_package_unknown_model_refused", "v2_identity_differs_by_part_order", "v2_body_default_repeats_body0",
    "v2_none_row_names", "v2_package_twice_skips", "v2_forms", "v2_header_only", "v2_parts_16", "v2_parts_17",
    "v2_outfit_label_twice_skips", "v2_parts_entry_twice_skips", "v2_package_neck_twice"]
MINIMUM_CASES = 61  # the folder at DOA2U fix 4 Task 3 (60 + v2_package_neck_twice); later tasks may add, never remove

SHA_A = "a1" * 20
SHA_B = "b2" * 20
SHA_S = "39" * 20


def read_bytes(path):
    with open(path, "rb") as f:
        return f.read()


def first_difference(name, got, want):
    """CheckVerdict's report (library_host_test.cpp:777-788): the first differing line (1-based) and both counts."""
    k = 0
    while k < len(got) and k < len(want) and got[k] == want[k]:
        k += 1
    return "case %s: line %d: got '%s' want '%s' (%d lines, %d wanted)" % (
        name, k + 1, got[k] if k < len(got) else "<end>", want[k] if k < len(want) else "<end>", len(got), len(want))


def check_case_folder(folder):
    """(problems, compared) under TestManifestCases' rules (library_host_test.cpp:798-845) for the case folder `folder`:
    every name is <case>.manifest.txt, <case>.verdict.txt, README.md or .gitattributes; every case has both files; every
    kRequiredCases name is present; render(parse(manifest)) equals the verdict lines (whole-list equality); and at least
    MINIMUM_CASES cases were compared. `compared` counts the comparisons made, as ++run does (:842)."""
    problems = []
    cases = {}
    for name in sorted(os.listdir(folder)):
        if len(name) > 13 and name.endswith(".manifest.txt"):
            cases.setdefault(name[:-13], [False, False])[0] = True
        elif len(name) > 12 and name.endswith(".verdict.txt"):
            cases.setdefault(name[:-12], [False, False])[1] = True
        elif name not in ("README.md", ".gitattributes"):
            problems.append("unknown file in the case folder: %s" % name)
    for name in REQUIRED_CASES:
        if name not in cases:
            problems.append("required case missing: %s" % name)
    compared = 0
    for name in sorted(cases):
        have_manifest, have_verdict = cases[name]
        if not (have_manifest and have_verdict):
            problems.append("case %s: %s" % (name, "a verdict is missing" if have_manifest else "a manifest is missing"))
            continue
        got = manifest2.render(manifest2.parse(read_bytes(os.path.join(folder, name + ".manifest.txt"))))
        want = manifest2.verdict_lines(read_bytes(os.path.join(folder, name + ".verdict.txt")))
        if got != want:
            problems.append(first_difference(name, got, want))
        compared += 1
    if compared < MINIMUM_CASES:
        problems.append("compared %d cases, at least %d wanted" % (compared, MINIMUM_CASES))
    return problems, compared


def case_verdict(name):
    return manifest2.verdict_lines(read_bytes(os.path.join(CASES, name + ".verdict.txt")))


def render_text(text):
    """render(parse()) of a synthetic manifest given as str (one char per byte, latin-1)."""
    return manifest2.render(manifest2.parse(text.encode("latin-1")))


def skipped(line, error):
    return ["result=skipped", "skip_line=%d" % line, "error=" + error]


# The start of a synthetic manifest: header (line 1), k1-body.tpr (line 2), k1-body.cat (line 3).
HEAD = "doa4-costumes 2\nfile k1-body.tpr 4096 %s\nfile k1-body.cat 2048 %s\n" % (SHA_A, SHA_B)


class SharedCases(unittest.TestCase):
    def test_manifest_checks_match_shared_cases(self):
        problems, compared = check_case_folder(CASES)
        pairs = sum(1 for n in os.listdir(CASES) if n.endswith(".manifest.txt")
                    and os.path.exists(os.path.join(CASES, n[:-13] + ".verdict.txt")))
        print("library manifest cases: %d compared from %s" % (compared, CASES))
        self.assertEqual(problems, [])
        self.assertGreaterEqual(compared, MINIMUM_CASES)
        self.assertEqual(compared, pairs)


class FolderControls(unittest.TestCase):
    """T7 controls: the comparison above fails on each difference it guards, run through check_case_folder."""

    def copy(self):
        base = tempfile.mkdtemp(prefix="d2u2m2-")
        self.addCleanup(shutil.rmtree, base, True)
        folder = os.path.join(base, "cases")
        shutil.copytree(CASES, folder)
        return folder

    def rewrite(self, path, old, new):
        data = read_bytes(path)
        self.assertEqual(data.count(old), 1, path)
        with open(path, "wb") as f:
            f.write(data.replace(old, new))

    def test_control_changed_verdict_value_named(self):  # (i)
        folder = self.copy()
        self.rewrite(os.path.join(folder, "v2_fold_order.verdict.txt"),
                     b"outfit.0.record.1=body 1 row 0\n", b"outfit.0.record.1=body 0 row 1\n")
        problems, compared = check_case_folder(folder)
        self.assertEqual(len(problems), 1, problems)
        self.assertTrue(problems[0].startswith("case v2_fold_order: line "), problems)
        self.assertIn("got 'outfit.0.record.1=body 1 row 0' want 'outfit.0.record.1=body 0 row 1'", problems[0])

    def test_control_deleted_last_verdict_line(self):  # (i-b): a length-only difference
        folder = self.copy()
        path = os.path.join(folder, "v2_minimal_outfit.verdict.txt")
        lines = read_bytes(path).split(b"\n")
        self.assertTrue(lines[-2].startswith(b"outfit.0.identity="), lines[-2:])
        with open(path, "wb") as f:
            f.write(b"\n".join(lines[:-2] + [b""]))
        problems, compared = check_case_folder(folder)
        self.assertEqual(len(problems), 1, problems)
        self.assertTrue(problems[0].startswith("case v2_minimal_outfit: line 12: got 'outfit.0.identity="), problems)
        self.assertTrue(problems[0].endswith("want '<end>' (12 lines, 11 wanted)"), problems)

    def test_control_changed_manifest_byte(self):  # (ii)
        folder = self.copy()
        self.rewrite(os.path.join(folder, "v2_minimal_outfit.manifest.txt"),
                     b"file k1-body.tpr 4096 a1a1", b"file k1-body.tpr 4096 b1a1")
        problems, compared = check_case_folder(folder)
        self.assertEqual(len(problems), 1, problems)
        self.assertTrue(problems[0].startswith("case v2_minimal_outfit: line 4: got 'file.1=k1-body.tpr 4096 b1a1"),
                        problems)
        self.assertIn("want 'file.1=k1-body.tpr 4096 a1a1", problems[0])

    def test_control_stray_file(self):  # (iii)
        folder = self.copy()
        with open(os.path.join(folder, "stray.txt"), "wb") as f:
            f.write(b"x\n")
        problems, compared = check_case_folder(folder)
        self.assertEqual(problems, ["unknown file in the case folder: stray.txt"])

    def test_control_missing_verdict(self):  # (iv)
        folder = self.copy()
        os.remove(os.path.join(folder, "v2_minimal_outfit.verdict.txt"))
        problems, compared = check_case_folder(folder)
        self.assertEqual(compared, 60)
        self.assertEqual(problems, ["case v2_minimal_outfit: a verdict is missing",
                                    "compared 60 cases, at least 61 wanted"])

    def test_control_empty_folder_count(self):  # (v)
        base = tempfile.mkdtemp(prefix="d2u2m2-")
        self.addCleanup(shutil.rmtree, base, True)
        for name in ("README.md", ".gitattributes"):
            shutil.copyfile(os.path.join(CASES, name), os.path.join(base, name))
        problems, compared = check_case_folder(base)
        self.assertEqual(compared, 0)
        self.assertEqual(problems[-1], "compared 0 cases, at least 61 wanted")
        self.assertEqual(problems[:-1], ["required case missing: %s" % n for n in REQUIRED_CASES])


KROLES_INITIALIZER = re.compile(r"kRoles\[\]\s*=\s*\{(.*?)\};", re.DOTALL)


def cpp_kroles(source):
    """The string literals of the one `kRoles[] = { ... };` initializer in `source`, in order, and the match count."""
    bodies = KROLES_INITIALIZER.findall(source)
    names = tuple(re.findall(r'"([^"]*)"', bodies[0])) if len(bodies) == 1 else ()
    return names, len(bodies)


class RolesAgreeWithCpp(unittest.TestCase):
    # DOA2U fix 4 Task 3 (plan review M6): manifest2 is the port of doa4_library.cpp's parser, so its ROLES must be the
    # C++ kRoles list, order included (the C++ parser checks names only; the order is the role list both sides name).
    def test_roles_equal_cpp_kroles(self):
        with open(os.path.join(ROOT, "src", "doa4_library.cpp"), encoding="utf-8") as f:
            names, matches = cpp_kroles(f.read())
        self.assertEqual(matches, 1, "kRoles[] = { ... }; initializers in doa4_library.cpp")
        # Vacuity control: an extraction that found nothing or the wrong initializer fails here on its own.
        self.assertGreaterEqual(len(names), 8, names)
        self.assertIn("surface", names)
        self.assertEqual(names, manifest2.ROLES)


class Module(unittest.TestCase):
    def test_format1_header_not_checked(self):
        # Our own text (Q13a.1): format 1 is the host test's, never claimed equal to the C++ result.
        r = manifest2.parse(b"# c\ndoa4-costumes 1\ncostume 3 0 k1 a.tpr 1 " + SHA_A.encode() + b" a.cat 1 "
                            + SHA_B.encode() + b"\n")
        self.assertEqual(manifest2.render(r), skipped(0, "format 1 is not checked here"))

    def test_cap_text_matches_load(self):
        # doa4_library.cpp:596-597: size > suits::kManifestLimit (doa4_suits.h:39, 1 << 20) -> this text.
        self.assertIsNone(manifest2.check_cap(1048576))
        self.assertEqual(manifest2.check_cap(1048577), "manifest.txt is over 1 MiB")
        self.assertIsNone(manifest2.check_cap(0))

    def test_identity_hex_form(self):
        # doa4_library.h:124-134 written out by hand; roles given out of order to show the sort.
        m = manifest2
        tpr, cat = m.File("b.tpr", 10, "11" * 20), m.File("b.cat", 20, "22" * 20)
        ptpr, pcat = m.File("p.tpr", 30, "33" * 20), m.File("p.cat", 40, "44" * 20)
        surf, chains = m.File("s.bin", 1, "55" * 20), m.File("c.bin", 2, "66" * 20)
        o = m.Outfit(character=7, label="x", underwear=2,
                     parts=[m.PartRef(kind=m.KIND_RETAIL, retail=12),
                            m.PartRef(kind=m.KIND_PART, id="h", files=m.FilePair(ptpr, pcat), row_name="H"),
                            m.PartRef(kind=m.KIND_NONE, row_name="ORIGINAL")],
                     bodies=[m.FilePair(tpr, cat), m.FilePair(tpr, cat)],
                     packages=[m.PackageRef(tpr, [("surface", surf), ("chains", chains)]), m.PackageRef(tpr, []),
                               m.PackageRef(ptpr, [])])
        text = ("doa4-outfit-2\n"
                "character 7\n"
                "underwear 2\n"
                "rows 3\n"
                "body " + "11" * 20 + " " + "22" * 20 + "\n"
                "body " + "11" * 20 + " " + "22" * 20 + "\n"
                "row retail:12\n"
                "row " + "33" * 20 + " " + "44" * 20 + "\n"
                "row none\n"
                "package chains=" + "66" * 20 + " surface=" + "55" * 20 + "\n"
                "package -\n"
                "package -\n")
        want = hashlib.sha1(text.encode("ascii")).hexdigest()
        got = m.identity(o)
        self.assertRegex(got, r"^[0-9a-f]{40}$")
        self.assertEqual(got, want)

    def test_crlf_and_bom_like_cpp(self):
        # ParseLibraryManifest drops one leading UTF-8 BOM (doa4_library.cpp:425-427) and one CR before each LF (:442).
        lf = read_bytes(os.path.join(CASES, "v2_fold_order.manifest.txt"))
        self.assertNotIn(b"\r", lf)
        crlf = b"\xef\xbb\xbf" + lf.replace(b"\n", b"\r\n")
        want = case_verdict("v2_fold_order")
        self.assertEqual(want[0], "result=ok")
        self.assertEqual(manifest2.render(manifest2.parse(lf)), want)
        self.assertEqual(manifest2.render(manifest2.parse(crlf)), want)

    def test_unused_file_line_not_listed(self):
        # Render (library_host_test.cpp:716-736) lists only the files the result names, never every `file` line.
        data = read_bytes(os.path.join(CASES, "v2_minimal_outfit.manifest.txt"))
        anchor = b"outfit 3 k1 1 none\n"
        self.assertEqual(data.count(anchor), 1)
        data = data.replace(anchor, b"file extra.bin 1 " + b"c3" * 20 + b"\n" + anchor)
        got = manifest2.render(manifest2.parse(data))
        self.assertIn("files=2", got)
        self.assertNotIn("files=3", got)
        self.assertEqual([g for g in got if "extra.bin" in g], [])
        self.assertEqual(got, case_verdict("v2_minimal_outfit"))

    def test_render_two_sizes_of_one_name(self):
        # README :40-41: one name resolved to two (size, sha1) pairs shows as two lines (Render dedupes the tuple).
        m = manifest2
        one, two = m.File("x.tpr", 1, SHA_A), m.File("x.tpr", 2, SHA_A)
        o = m.Outfit(character=3, label="k1", underwear=1, parts=[m.PartRef(kind=m.KIND_NONE, row_name="ORIGINAL")],
                     bodies=[m.FilePair(one, two)], packages=[m.PackageRef(one, [])])
        got = m.render(m.Result(parts=[], outfits=[o]))
        self.assertEqual(got[:4], ["result=ok", "files=2", "file.0=x.tpr 1 " + SHA_A, "file.1=x.tpr 2 " + SHA_A])

    def test_verdict_lines_rules(self):
        # VerdictLines (library_host_test.cpp:675-688): split on LF, one CR dropped, empty and '#' lines dropped.
        self.assertEqual(manifest2.verdict_lines(b"# c\r\nresult=ok\r\n\n   \n#x\nk=a=b\r\r\nlast"),
                         ["result=ok", "   ", "k=a=b\r", "last"])


class RulesNoCaseReaches(unittest.TestCase):
    """Error texts and rule branches of doa4_library.cpp that no shared case reaches (s5_check S5, Q13a.6)."""

    def test_empty_manifest(self):  # :497
        self.assertEqual(render_text(""), skipped(0, "empty manifest"))
        self.assertEqual(render_text("# only a comment\n\n \t\n"), skipped(0, "empty manifest"))

    def test_not_a_header(self):  # :449
        self.assertEqual(render_text("doa4-costumes 3\n"), skipped(1, "line 1: not a doa4-costumes 1 manifest"))
        self.assertEqual(render_text("\n# x\ndoa4-costumes 2 x\n"), skipped(3, "line 3: not a doa4-costumes 1 manifest"))

    def test_words_split_space_and_tab_only(self):  # (a) Words :48-58
        word = "file" + chr(11) + "k1-body.tpr"
        got = render_text("doa4-costumes 2\n" + word + " 4096 " + SHA_A + "\n")
        self.assertEqual(got, skipped(2, "line 2: unknown line '" + word + "'"))
        self.assertEqual(render_text("doa4-costumes\t2\t\n")[0], "result=ok")

    def test_one_cr_dropped(self):  # (b) :442
        self.assertEqual(render_text("doa4-costumes 2" + chr(13) + chr(13) + "\n"),
                         skipped(1, "line 1: not a doa4-costumes 1 manifest"))
        self.assertEqual(render_text("doa4-costumes 2" + chr(13) + "\n")[0], "result=ok")

    def test_number_rules(self):  # (c) Number :60-71: ASCII digits, 1-20 characters, value at most max
        tail = "body k1-body.tpr k1-body.cat\n"
        self.assertEqual(render_text(HEAD + "outfit +3 k1 1 none\n" + tail), skipped(4, "line 4: bad character '+3'"))
        self.assertEqual(render_text(HEAD + "outfit " + chr(0xB2) + " k1 1 none\n" + tail),
                         skipped(4, "line 4: bad character '" + chr(0xB2) + "'"))
        got = render_text(HEAD + "outfit 03 k1 1 none\n" + tail)
        self.assertIn("outfit.0=3 k1 1 1", got)
        big = "18446744073709551616"  # 2**64
        self.assertEqual(render_text("doa4-costumes 2\nfile a.tpr %s %s\n" % (big, SHA_A)),
                         skipped(2, "line 2: bad size '%s'" % big))
        long_small = "000000000000000000003"  # 21 characters, value 3
        self.assertEqual(render_text("doa4-costumes 2\nfile a.tpr %s %s\n" % (long_small, SHA_A)),
                         skipped(2, "line 2: bad size '%s'" % long_small))
        top = "18446744073709551615"  # 2**64 - 1, 20 characters: accepted
        got = render_text("doa4-costumes 2\nfile k1-body.tpr %s %s\nfile k1-body.cat 2048 %s\n" % (top, SHA_A, SHA_B)
                          + "outfit 3 k1 1 none\n" + tail)
        self.assertIn("file.1=k1-body.tpr %s %s" % (top, SHA_A), got)

    def test_package_before_outfit_accepted(self):  # (d) the model is checked at Finish (:205-214)
        got = render_text(HEAD + "file k1-surface.bin 100 %s\n" % SHA_S + "package k1-body.tpr surface=k1-surface.bin\n"
                          + "outfit 3 k1 1 none\nbody k1-body.tpr k1-body.cat\n")
        self.assertEqual(got[0], "result=ok")
        self.assertIn("outfit.0.package.0=k1-body.tpr surface=k1-surface.bin", got)

    def test_finish_names_earliest_package_line(self):  # (e) :207-213 sorts by line, not by name
        text = (HEAD + "file z-model.tpr 1 %s\nfile a-model.tpr 1 %s\nfile k1-surface.bin 100 %s\n" % (SHA_A, SHA_B, SHA_S)
                + "package z-model.tpr surface=k1-surface.bin\npackage a-model.tpr surface=k1-surface.bin\n"
                + "outfit 3 k1 1 none\nbody k1-body.tpr k1-body.cat\n")
        self.assertEqual(render_text(text),
                         skipped(7, "line 7: package model 'z-model.tpr' is not the tpr of a body or part line"))

    def test_parts_entries_compare_by_value(self):  # (f) :330, :344-346
        self.assertEqual(render_text(HEAD + "outfit 3 k1 1 retail:1,retail:01\nbody k1-body.tpr k1-body.cat\n"),
                         skipped(4, "line 4: parts list entry 'retail:01' is named twice"))

    def test_only_one_bom_dropped(self):  # (g) :425-427
        bom = chr(0xEF) + chr(0xBB) + chr(0xBF)
        self.assertEqual(render_text(bom + bom + "doa4-costumes 2\n"),
                         skipped(1, "line 1: not a doa4-costumes 1 manifest"))
        self.assertEqual(render_text(bom + "doa4-costumes 2\n")[0], "result=ok")

    def test_skip_line_is_the_error_line(self):  # Render :712 reads the number from the error text
        # The short outfit is named at its outfit line (4), not at the line that interrupted it (6).
        got = render_text(HEAD + "outfit 3 k1 2 none\nbody k1-body.tpr k1-body.cat\nfile x.bin 1 %s\n" % SHA_S)
        self.assertEqual(got, skipped(4, "line 4: outfit 'k1' needs 2 body lines, it has 1"))
        self.assertTrue(re.match(r"^skip_line=4$", got[1]))

    def test_name_and_number_edges(self):  # accept-side edges beside the first refused value (review I1)
        tail = "body k1-body.tpr k1-body.cat\n"
        # LabelText, doa4_library.cpp:82-83: 1-32 characters; the refusal text is OutfitLine's :302 "bad label ".
        label32, label33 = "k" * 32, "k" * 33
        self.assertIn("outfit.0=3 %s 1 1" % label32, render_text(HEAD + "outfit 3 %s 1 none\n" % label32 + tail))
        self.assertEqual(render_text(HEAD + "outfit 3 %s 1 none\n" % label33 + tail),
                         skipped(4, "line 4: bad label '%s'" % label33))
        # SafeFileName, doa4_suits_manifest.cpp:72-73: 1-64 characters, not starting with '.'; FileLine's text :260.
        name64, name65 = "a" * 60 + ".tpr", "a" * 61 + ".tpr"
        got = render_text("doa4-costumes 2\nfile %s 4096 %s\nfile k1-body.cat 2048 %s\n" % (name64, SHA_A, SHA_B)
                          + "outfit 3 k1 1 none\nbody %s k1-body.cat\n" % name64)
        self.assertIn("file.0=%s 4096 %s" % (name64, SHA_A), got)  # 'a...' sorts before 'k1-body.cat'
        self.assertEqual(render_text("doa4-costumes 2\nfile %s 4096 %s\n" % (name65, SHA_A)),
                         skipped(2, "line 2: bad file name '%s'" % name65))
        self.assertEqual(render_text("doa4-costumes 2\nfile .x 4096 %s\n" % SHA_A),
                         skipped(2, "line 2: bad file name '.x'"))
        # kCharacters = 25 (doa4_library.cpp:46): Number(w[1], kCharacters - 1) at :275 (part) and :300 (outfit).
        got = render_text(HEAD + "part 24 h k1-body.tpr k1-body.cat HAIR\noutfit 24 k1 1 h\n" + tail)
        self.assertIn("part.0=24 h k1-body.tpr k1-body.cat HAIR", got)
        self.assertIn("outfit.0=24 k1 1 1", got)
        self.assertIn("outfit.0.row.0=part h k1-body.tpr k1-body.cat HAIR", got)
        self.assertIn("outfit.0=24 k1 1 1", render_text(HEAD + "outfit 24 k1 1 none\n" + tail))


if __name__ == "__main__":
    unittest.main(verbosity=2)
