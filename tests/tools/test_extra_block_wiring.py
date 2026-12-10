"""Source-text pin of the extra swimsuits' block wiring in the match process (X040 Task 10d).

The app header (src/dead_or_alive_4_app.h) is compiled by no host runner, so a deleted call there is seen by no compiled
test. This file pins the wiring as TEXT (it is a pin of the source, not a test of behaviour; the game runs of Task 10d are
the behaviour's evidence): in InstallSuitsAndColours, after SessionFiles and the lobby's return and before attempt X,
`extra_block` is set once from doa4::suits::extra::BlockOn, at the function body's top level; one `if (extra_block) {`
holds the second table (extra::SecondTable, once), the ptinfo move (archive_grow::Grow of "chrone.afs" for 73 + 48
entries, once) and the install (file_rows::Install, once), and the failure's return; the three BuildOverlays calls of
InstallSuitsAndColours (attempt X, the block, the retry) pass `extra_block` last (the retry with `{}` before it); the
block's condition and the retry's "nothing else" test name it; the lobby's one call (InstallLobbyCostumes) does not pass
it; SetUpSuits' chain starts with the match-only extra_block_error branch, then MustRefuse; the one "extra block: files"
log line sits inside `if (extra_block && !installed.empty()) {`.

Structure is read from the code with comments and the contents of string and character literals removed (braces inside a
format string do not count); literal texts (the archive name, the log line) are read from the raw lines. Every anchor that
is read is first counted (exactly one match), so a second line of the same shape cannot silently become the one read.
The mutants below edit the real header's text in memory (each anchor counted once before the edit) and each must give a
problem: the pin is shown able to fail on every call it names.

Run: py -3 -I tests/tools/test_extra_block_wiring.py [APP_HEADER]   (reads only; with a path, checks that file instead,
e.g. the header of an older commit for the RED run; the mutants run only on the tree's header)
test_release_tools.py runs the same checks (test_extra_block_wiring).
"""
import os
import re
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
APP = os.path.join(ROOT, "src", "dead_or_alive_4_app.h")


def strip_code(text):
    """The text with // and /* */ comments removed and the contents of "..." and '...' literals emptied (the quotes stay).
    Newlines are kept, so line i of the result is line i of the text."""
    out = []
    i, n = 0, len(text)
    while i < n:
        c = text[i]
        if c == "/" and i + 1 < n and text[i + 1] == "/":
            while i < n and text[i] != "\n":
                i += 1
        elif c == "/" and i + 1 < n and text[i + 1] == "*":
            j = text.find("*/", i + 2)
            j = n if j < 0 else j + 2
            out.append("".join(ch for ch in text[i:j] if ch == "\n"))
            i = j
        elif c in "\"'":
            out.append(c)
            i += 1
            while i < n and text[i] != c and text[i] != "\n":
                i += 2 if text[i] == chr(92) else 1
            if i < n and text[i] == c:
                out.append(c)
                i += 1
        else:
            out.append(c)
            i += 1
    return "".join(out)


class Wiring:
    def __init__(self, text):
        self.raw = text.split("\n")
        self.code = strip_code(text).split("\n")
        self.problems = []

    def fail(self, what):
        self.problems.append(what)

    def lines_matching(self, pattern, lo=0, hi=None, raw=False):
        src = self.raw if raw else self.code
        hi = len(src) if hi is None else hi
        rx = re.compile(pattern)
        return [i for i in range(lo, hi) if rx.search(src[i])]

    def one(self, pattern, what, lo=0, hi=None, raw=False):
        found = self.lines_matching(pattern, lo, hi, raw)
        if len(found) != 1:
            self.fail(f"{what}: {len(found)} matches of {pattern!r}, expected exactly 1")
            return None
        return found[0]

    def block(self, opener):
        """(first, last) line indexes of the braces opened by the first '{' on line `opener`, or None if unbalanced."""
        depth = 0
        started = False
        for i in range(opener, len(self.code)):
            line = self.code[i]
            start = line.index("{") if (i == opener and "{" in line) else 0
            for ch in line[start:]:
                if ch == "{":
                    depth += 1
                    started = True
                elif ch == "}":
                    depth -= 1
                    if started and depth == 0:
                        return opener, i
        return None

    def depth_in(self, first, at):
        """Brace depth at the start of line `at`, counted from the start of line `first`."""
        depth = 0
        for i in range(first, at):
            depth += self.code[i].count("{") - self.code[i].count("}")
        return depth

    def statement(self, at, raw=False):
        """The statement that starts on line `at`, joined up to its ';' (code lines decide where it ends)."""
        parts = []
        for i in range(at, min(at + 12, len(self.code))):
            parts.append((self.raw if raw else self.code)[i].strip())
            if ";" in self.code[i]:
                break
        return " ".join(parts)


def problems(text):
    w = Wiring(text)
    isc = w.one(r"^\s*void InstallSuitsAndColours\(rex::kernel::TitleRuntime& title, ColourSetup\* colour\) \{",
                "InstallSuitsAndColours definition")
    sus = w.one(r"^\s*void SetUpSuits\(rex::kernel::TitleRuntime& title\) \{", "SetUpSuits definition")
    lob = w.one(r"^\s*void InstallLobbyCostumes\(", "InstallLobbyCostumes definition")
    if isc is None or sus is None or lob is None:
        return w.problems
    isc_block, sus_block, lob_block = w.block(isc), w.block(sus), w.block(lob)
    if not isc_block or not sus_block or not lob_block:
        return w.problems + ["a function body's braces do not balance"]
    lo, hi = isc_block[0], isc_block[1] + 1

    # Once in the whole header, and inside InstallSuitsAndColours.
    for pattern, what in ((r"extra::BlockOn\(", "extra::BlockOn call"), (r"extra::SecondTable\(\)", "extra::SecondTable call")):
        whole = w.lines_matching(pattern)
        if len(whole) != 1 or not lo <= whole[0] < hi:
            w.fail(f"{what}: lines {[i + 1 for i in whole]}, expected one inside InstallSuitsAndColours")
    block_on = w.one(r"^\s*const bool extra_block = doa4::suits::extra::BlockOn\(", "extra_block's definition", lo, hi)
    if block_on is not None and w.depth_in(isc, block_on) != 1:
        w.fail("extra_block is not set at InstallSuitsAndColours' top level (it sits in a nested block)")
    # Fix round 1 (review M2): BlockOn's whole argument list.
    if block_on is not None:
        got = re.sub(r"\s+", " ", w.statement(block_on)).replace("( ", "(")
        want = ("const bool extra_block = doa4::suits::extra::BlockOn(kind_ == doa4::colour_costumes::ProcessKind::kMatch, "
                "session, suit_state != SuitSession::kNone, doa4::suits::AnyExtraSuit(suits_status_));")
        if got != want:
            w.fail(f"BlockOn's arguments: {got!r}, expected {want!r}")
    # Fix round 1 (review M1): the installed overlay's 121-entry compare records its failure for the refusal.
    c121 = w.one(r"^\s*if \(entries != doa4::suits::extra::kRetailEntries \+ doa4::suits::extra::kFiles\) \{$",
                 "the 121-entry compare", lo, hi)
    if c121 is not None and not w.code[c121 + 1].strip().startswith("colour->extra_block_error ="):
        w.fail(f"the 121-entry compare does not assign colour->extra_block_error: {w.code[c121 + 1].strip()!r}")

    # Order: SessionFiles, the lobby's return, BlockOn, then attempt X (the first BuildOverlays of the function).
    session_files = w.one(r"doa4::suits::SessionFiles\(", "SessionFiles call", lo, hi)
    lobby_call = w.one(r"^\s*InstallLobbyCostumes\(", "InstallLobbyCostumes call", lo, hi)
    builds = w.lines_matching(r"BuildOverlays\(", lo, hi)
    if None not in (session_files, lobby_call, block_on) and builds:
        if not session_files < lobby_call < block_on < builds[0]:
            w.fail(f"order: SessionFiles {session_files + 1}, lobby call {lobby_call + 1}, BlockOn {block_on + 1}, first "
                   f"BuildOverlays {builds[0] + 1}: expected increasing")

    # The guard: one `if (extra_block) {` at the top level, holding the table, the move, the install and the failure's return.
    guard = w.one(r"^\s*if \(extra_block\) \{$", "the block's guard", lo, hi)
    if guard is not None:
        if w.depth_in(isc, guard) != 1:
            w.fail("the block's guard is not at InstallSuitsAndColours' top level")
        g_first, g_last = w.block(guard) or (guard, guard)
        inside = lambda i: i is not None and g_first < i < g_last
        for pattern, what in ((r"extra::SecondTable\(\)", "SecondTable"), (r"block_alloc = \[memory\]", "the table's allocator"),
                              (r"archive_grow::Grow\(", "archive_grow::Grow"), (r"file_rows::Install\(", "file_rows::Install")):
            at = w.one(pattern, what + " in InstallSuitsAndColours", lo, hi)
            if at is not None and not inside(at):
                w.fail(f"{what} (line {at + 1}) is not inside `if (extra_block) {{` (lines {g_first + 1}-{g_last + 1})")
        grow = w.one(r"archive_grow::Grow\(", "archive_grow::Grow", lo, hi)
        if grow is not None:
            s = w.statement(grow, raw=True)
            if '"chrone.afs"' not in s or "doa4::suits::extra::kRetailEntries + doa4::suits::extra::kFiles" not in s:
                w.fail(f"Grow does not move chrone.afs's ptinfo for kRetailEntries + kFiles entries: {s!r}")
        install = w.one(r"file_rows::Install\(", "file_rows::Install", lo, hi)
        if install is not None and "Second{table, doa4::suits::extra::kFiles}" not in w.statement(install):
            w.fail(f"the install is not Second{{table, kFiles}}: {w.statement(install)!r}")
        # Statement binding (#0910): each call is the statement on its line, not under a brace-less control line.
        for at, start in ((install, "doa4::file_rows::Install("),
                          (grow, "const std::string grow_error = doa4::archive_grow::Grow("),
                          (w.one(r"extra::SecondTable\(\)", "SecondTable", lo, hi),
                           "const std::vector<uint8_t> rows = doa4::suits::extra::SecondTable();")):
            if at is not None and not w.code[at].strip().startswith(start):
                w.fail(f"line {at + 1} does not start with {start!r}: {w.code[at].strip()!r}")
            prev = w.code[at - 1].strip() if at is not None else ""
            if re.search(r"^(\}\s*)?(if|else|for|while)\b", prev) and not prev.endswith((";", "{")):
                w.fail(f"line {at + 1} sits under a brace-less control line: {w.code[at - 1].strip()!r}")
        # Fix round 1 (review M1): every failure arm in the guard records its reason in colour->extra_block_error (the field
        # the refusal reads), and the 73-entry compare comes before the table's allocation.
        arms = [(r"^\s*if \(!toc\) \{$", "the ReadToc failure"),
                (r"^\s*\} else if \(toc->count != doa4::suits::extra::kRetailEntries\) \{$", "the 73-entry compare"),
                (r"^\s*if \(!table\) \{$", "the allocation failure"),
                (r"^\s*if \(!grow_error\.empty\(\)\) \{$", "the Grow failure")]
        for pattern, what in arms:
            at = w.one(pattern, what + " in the block's guard", g_first, g_last)
            if at is not None and not w.code[at + 1].strip().startswith("colour->extra_block_error ="):
                w.fail(f"{what} (line {at + 1}) does not assign colour->extra_block_error: {w.code[at + 1].strip()!r}")
        count_at = w.lines_matching(arms[1][0], g_first, g_last)
        alloc_at = w.lines_matching(r"block_alloc = \[memory\]", g_first, g_last)
        if count_at and alloc_at and not count_at[0] < alloc_at[0]:
            w.fail("the 73-entry compare does not come before the table's allocation")
        # Final fix wave (final review C M1, ledger 228): no allocation CALL anywhere in InstallSuitsAndColours before the
        # 73-entry compare (the check above sees only where the allocator lambda is defined).
        if count_at:
            early = [i for i in w.lines_matching(r"SystemHeapAlloc\(|block_alloc\(|SystemHeapRealloc\(", lo, count_at[0])]
            if early:
                w.fail(f"an allocation call before the 73-entry compare: lines {[i + 1 for i in early]}")
        # Final fix wave (final review C M1): the allocation, the table write and the Grow call are pinned as EXACT
        # statements (whitespace runs folded to one space), and the write and the Grow sit in the allocation's success arm,
        # the install in the Grow's success arm. An exact-statement pin also fails on an edit that changes nothing (a
        # reworded but equal expression, operands reordered, a line split differently inside a token): such an edit
        # updates the pin with it.
        exact = lambda at, raw=False: re.sub(r"\s+", " ", w.statement(at, raw)).replace("( ", "(")
        alloc = w.one(r"block_alloc\(uint32_t\(", "the table's allocation call", g_first, g_last)
        want_alloc = "const uint32_t table = block_alloc(uint32_t(rows.size()));"
        if alloc is not None and exact(alloc) != want_alloc:
            w.fail(f"the table's allocation: {exact(alloc)!r}, expected {want_alloc!r}")
        loop = w.one(r"guest_\.Write\(table \+ ", "the table write loop", g_first, g_last)
        want_loop = "for (size_t i = 0; i < rows.size(); ++i) guest_.Write(table + uint32_t(i), rows[i]);"
        if loop is not None and exact(loop) != want_loop:
            w.fail(f"the table write loop: {exact(loop)!r}, expected {want_loop!r}")
        if grow is not None:
            want_grow = ('const std::string grow_error = doa4::archive_grow::Grow(guest_, block_alloc, "chrone.afs", '
                         "doa4::suits::extra::kRetailEntries + doa4::suits::extra::kFiles, &block_moved);")
            if exact(grow, raw=True) != want_grow:
                w.fail(f"the Grow call: {exact(grow, raw=True)!r}, expected {want_grow!r}")

        def else_arm(if_pattern, what):
            """(first, last) of the `} else {` arm that closes the block opened by the one line matching if_pattern."""
            at = w.one(if_pattern, what, g_first, g_last)
            blk = w.block(at) if at is not None else None
            if not blk or w.code[blk[1]].strip() != "} else {":
                w.fail(f"{what}: no `}} else {{` arm after it")
                return None
            return w.block(blk[1])

        ok_table = else_arm(r"^\s*if \(!table\) \{$", "the allocation failure's test")
        ok_grow = else_arm(r"^\s*if \(!grow_error\.empty\(\)\) \{$", "the Grow failure's test")
        for at, arm, what in ((loop, ok_table, "the table write loop"), (grow, ok_table, "the Grow call"),
                              (install, ok_grow, "file_rows::Install")):
            if at is not None and arm is not None and not arm[0] < at < arm[1]:
                w.fail(f"{what} (line {at + 1}) is not in its success arm (lines {arm[0] + 1}-{arm[1] + 1})")
        for at, start in ((alloc, "const uint32_t table = block_alloc("), (loop, "for (size_t i = 0; i < rows.size();")):
            if at is not None and not w.code[at].strip().startswith(start):
                w.fail(f"line {at + 1} does not start with {start!r}: {w.code[at].strip()!r}")
            prev = w.code[at - 1].strip() if at is not None else ""
            if re.search(r"^(\}\s*)?(if|else|for|while)\b", prev) and not prev.endswith((";", "{")):
                w.fail(f"line {at + 1} sits under a brace-less control line: {w.code[at - 1].strip()!r}")
        err = w.one(r"^\s*if \(!colour->extra_block_error\.empty\(\)\) \{$", "the block's failure test", g_first, g_last)
        if err is not None:
            e_first, e_last = w.block(err) or (err, err)
            if not any(w.code[i].strip() == "return;" for i in range(e_first + 1, e_last)):
                w.fail("a block that could not be set up does not return")

    # The three BuildOverlays calls of InstallSuitsAndColours pass extra_block last; the retry passes {} before it.
    if len(builds) != 3:
        w.fail(f"BuildOverlays calls in InstallSuitsAndColours: {len(builds)}, expected 3 (attempt X, block, retry)")
    for at in builds:
        s = w.statement(at)
        if not s.endswith(", extra_block);"):
            w.fail(f"BuildOverlays at line {at + 1} does not pass extra_block last: {s!r}")
    retry = w.lines_matching(r"&retry_error, \{\}, extra_block\);", lo, hi)
    if len(retry) != 1:
        w.fail(f"the retry's BuildOverlays with {{}} and extra_block: {len(retry)} matches, expected 1")
    w.one(r"^\s*if \(!suits_status_\.suits\.empty\(\) \|\| colours\.usable \|\| extra_block\) \{$", "the block's condition", lo, hi)
    w.one(r"^\s*if \(suits_status_\.suits\.empty\(\) && !extra_block\) \{$", "the retry's nothing-else test", lo, hi)

    # The lobby's one call keeps the default (no extra block in a lobby).
    lob_builds = w.lines_matching(r"BuildOverlays\(", lob_block[0], lob_block[1] + 1)
    if len(lob_builds) != 1 or not w.statement(lob_builds[0]).endswith("error, entries);"):
        w.fail(f"the lobby's BuildOverlays: {[w.statement(i) for i in lob_builds]!r}, expected one ending 'error, entries);'")

    # SetUpSuits: after the test_unequal return, the chain's first branch is the match-only block refusal, then MustRefuse.
    s_lo, s_hi = sus_block[0], sus_block[1] + 1
    ret = w.one(r"^\s*if \(colour\.test_unequal\) return;$", "the test_unequal return", s_lo, s_hi)
    if ret is not None:
        ifs = [i for i in range(ret + 1, s_hi) if re.search(r"^\s*(\} else )?if \(", w.code[i])]
        want = [r"^\s*if \(match_process && !colour\.extra_block_error\.empty\(\)\) \{$",
                r"^\s*\} else if \(doa4::colour_costumes::MustRefuse\("]
        for k, pattern in enumerate(want):
            if len(ifs) <= k or not re.search(pattern, w.code[ifs[k]]):
                w.fail(f"SetUpSuits' chain, branch {k + 1}: {w.code[ifs[k]].strip() if len(ifs) > k else None!r}, "
                       f"expected {pattern!r}")
        if ifs and "extra swimsuits' files could not be set up: " not in w.statement(ifs[0] + 1, raw=True):
            w.fail("the block refusal's text is not \"the extra swimsuits' files could not be set up: <why>\"")
        # Fix round 1 (review I1): the branch refuses the run; a statement that only logs the text is not a refusal.
        if ifs and not w.code[ifs[0] + 1].strip().startswith("doa4::np::RefuseRun("):
            w.fail(f"the block refusal's statement is not doa4::np::RefuseRun(: {w.code[ifs[0] + 1].strip()!r}")

    # The one log line, inside `if (extra_block && !installed.empty()) {`.
    log = w.lines_matching(r'"\[doa4\]\[SUITS\] extra block: files ', raw=True)
    check = w.one(r"^\s*if \(extra_block && !installed\.empty\(\)\) \{$", "the block line's guard", lo, hi)
    if len(log) != 1:
        w.fail(f"the 'extra block: files' log line: {len(log)} in the header, expected 1")
    elif check is not None:
        c_first, c_last = w.block(check) or (check, check)
        if not c_first < log[0] < c_last:
            w.fail("the 'extra block: files' line is not inside `if (extra_block && !installed.empty()) {`")
    return w.problems


# (name, anchor, replacement): each anchor occurs exactly once in the header; each edit must give a problem.
MUTANTS = [
    ("BlockOn renamed (the call deleted)", "doa4::suits::extra::BlockOn(kind_", "doa4::suits::extra::Other(kind_"),
    ("BlockOn in a nested block", "    const bool extra_block = doa4::suits::extra::BlockOn(",
     "    if (session) {} {const bool extra_block = doa4::suits::extra::BlockOn("),
    ("guard made unconditional", "    if (extra_block) {\n", "    if (true) {\n"),
    ("SecondTable deleted", "doa4::suits::extra::SecondTable();", "std::vector<uint8_t>(192);"),
    ("Grow deleted", "doa4::archive_grow::Grow(\n", "std::string(); (void)(\n"),
    ("Install deleted", "doa4::file_rows::Install(doa4::file_rows::Second{table, doa4::suits::extra::kFiles});",
     "(void)table;"),
    ("Install under a condition", "            doa4::file_rows::Install(doa4::file_rows::Second{table,",
     "            if (session) doa4::file_rows::Install(doa4::file_rows::Second{table,"),
    ("Install under a brace-less line", "            doa4::file_rows::Install(doa4::file_rows::Second{table,",
     "            if (session)\n            doa4::file_rows::Install(doa4::file_rows::Second{table,"),
    ("no return after a block failure", "        return;  // refused on SetUpSuits' exit", "        ;  // refused on SetUpSuits' exit"),
    ("attempt X without extra_block", "&x_error, x_entries, extra_block);", "&x_error, x_entries);"),
    ("block without extra_block", "&error, colour_entries, extra_block);", "&error, colour_entries);"),
    ("retry passes false", "&retry_error, {}, extra_block);", "&retry_error, {}, false);"),
    ("retry without the block", "&retry_error, {}, extra_block);", "&retry_error);"),
    ("block condition without extra_block", "|| colours.usable || extra_block) {", "|| colours.usable) {"),
    ("retry's nothing-else without extra_block", "if (suits_status_.suits.empty() && !extra_block) {",
     "if (suits_status_.suits.empty()) {"),
    ("lobby passes the block", "guest_, error, entries);", "guest_, error, entries, true);"),
    ("refusal not match-only", "if (match_process && !colour.extra_block_error.empty()) {",
     "if (!colour.extra_block_error.empty()) {"),
    ("refusal after the colour one", "    if (match_process && !colour.extra_block_error.empty()) {\n",
     "    if (false) {\n    } else if (match_process && !colour.extra_block_error.empty()) {\n"),
    # Fix round 1 (review I1, M1, M2).
    ("refusal logged, not refused", "doa4::np::RefuseRun(\"the extra swimsuits' files could not be set up: \"",
     "REXLOG_ERROR(\"the extra swimsuits' files could not be set up: \""),
    ("step 0 count check deleted", "} else if (toc->count != doa4::suits::extra::kRetailEntries) {", "} else if (false) {"),
    ("121 check deleted", "if (entries != doa4::suits::extra::kRetailEntries + doa4::suits::extra::kFiles) {",
     "if (false) {"),
    ("Grow failure ignored", "colour->extra_block_error = \"the ptinfo move: \" + grow_error;", "(void)grow_error;"),
    ("ReadToc failure ignored", "colour->extra_block_error =\n            \"chrone.afs: \"", "(void)\n            \"chrone.afs: \""),
    ("allocation failure ignored", "colour->extra_block_error = fmt::format(\"the second file table:",
     "(void)fmt::format(\"the second file table:"),
    ("BlockOn offline input forced true", "doa4::suits::AnyExtraSuit(suits_status_));", "true);"),
    ("BlockOn session input forced true", "suit_state != SuitSession::kNone,\n", "true,\n"),
    ("log line deleted", '"[doa4][SUITS] extra block: files ', '"[doa4][SUITS] block: files '),
    ("log line outside its guard", "    if (extra_block && !installed.empty()) {\n", "    if (extra_block) {} {\n"),
    # Final fix wave (final review C M1: its five survivors; ledger 228: an allocation call before the 73 compare).
    ("table write loop deleted",
     "          for (size_t i = 0; i < rows.size(); ++i) guest_.Write(table + uint32_t(i), rows[i]);\n", ""),
    ("table write loop writes half the rows",
     "for (size_t i = 0; i < rows.size(); ++i) guest_.Write(", "for (size_t i = 0; i < rows.size() / 2; ++i) guest_.Write("),
    ("table allocation size halved", "block_alloc(uint32_t(rows.size()));", "block_alloc(uint32_t(rows.size() / 2));"),
    ("Install moved out of the Grow success arm",
     "          } else {\n            doa4::file_rows::Install(doa4::file_rows::Second{table, doa4::suits::extra::kFiles});\n"
     "          }\n",
     "          }\n          {\n            doa4::file_rows::Install(doa4::file_rows::Second{table, doa4::suits::extra::kFiles});\n"
     "          }\n"),
    ("Grow told a different entry count",
     "\"chrone.afs\", doa4::suits::extra::kRetailEntries + doa4::suits::extra::kFiles,",
     "\"chrone.afs\", doa4::suits::extra::kRetailEntries + doa4::suits::extra::kFiles - 1 + 1 * 0 + 0,"),
    ("allocation call before the 73 compare (in the guard)",
     "    if (extra_block) {\n      std::string why;\n",
     "    if (extra_block) {\n      std::string why;\n      (void)memory->SystemHeapAlloc(16);\n"),
    ("allocation call before the 73 compare (before the guard)", "    doa4::archive_grow::Grown block_moved;\n",
     "    doa4::archive_grow::Grown block_moved;\n    (void)memory->SystemHeapAlloc(16);\n"),
]


def mutant_results(text):
    """[(name, landed, problems)] for each mutant on `text`; landed = the anchor occurred once and the text changed."""
    out = []
    for name, anchor, replacement in MUTANTS:
        landed = text.count(anchor) == 1
        mutated = text.replace(anchor, replacement, 1) if landed else text
        landed = landed and mutated != text
        out.append((name, landed, problems(mutated) if landed else []))
    return out


def main(argv):
    path = argv[1] if len(argv) > 1 else APP
    with open(path, encoding="utf-8") as f:
        text = f.read()
    checks = failures = 0
    found = problems(text)
    checks += 1
    for p in found:
        print("FAIL", p)
    failures += 1 if found else 0
    if len(argv) == 1:
        for name, landed, mutant_problems in mutant_results(text):
            checks += 1
            if not landed:
                failures += 1
                print(f"FAIL mutant {name!r}: its anchor did not land once")
            elif not mutant_problems:
                failures += 1
                print(f"FAIL mutant {name!r} survived")
            else:
                print(f"  mutant {name!r} caught: {mutant_problems[0]}")
    print(f"{checks} checks, {failures} failures ({path})")
    return 1 if failures else 0


if __name__ == "__main__":
    sys.exit(main(sys.argv))
