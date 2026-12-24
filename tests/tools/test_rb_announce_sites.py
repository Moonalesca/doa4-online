"""Tests for src/rollback/announce_sites.txt, the site table of our hooks' guest writes (rollback savestate core,
Stage 3, T10h; plan ruling R-7).

  py -3 -I tests/tools/test_rb_announce_sites.py

The table holds one row per line of src/** matched by the population pattern P written in its header
("# P: <regex>"): <path>|<site text>|<occurrence>|<class>|<note>. Real-tree checks (on this checkout):
  (1) every line of src/** matched by the header's P has exactly one row;
  (2) every row names a line that exists with that text and occurrence, and that line is matched by P;
  (3) an `announced` row's write is preceded by a DOA4_RB_ANNOUNCE( statement: on the same line, the statement right
      before the write, else the nearest previous line holding code; a site that lies only in a comment cannot be
      `announced`, and an announce inside a comment counts for nothing. The announce is bound to its write's own
      statement (T10h fix 1, ledger R113): an announce on a line of its own is refused when the code line before it
      ends a control header with no body yet (it ends in none of ; { } : and is not a # line) [3a], and so is an
      announce that starts its write's line (fix 2, ledger R114); an announce on
      its write's line must start a statement (the code before it on the line is empty or ends in ; or {) [3b-start],
      the text between its statement and the write match holds no } and no `return` [3b-gap], and the match is a
      store: a call form (STORE_CALL) or an = that is not == later in the same statement [3b-store];
  (4) every file with an `announced` row includes "rollback/rb_announce.h";
  (5) every DOA4_RB_ANNOUNCE( in the code of src/** outside src/rollback/ is the announce of exactly one `announced`
      row, and every `announced` row has exactly one;
  (6) a `control` row (PokeAt, design 6.12) has no announce before it;
  (7) the header's P holds every alternative of the brief's P (BRIEF_P below, the minimum set);
  (8) a row whose site lies only in a comment is class `not-a-write` with a note starting "comment", and every class
      is one of CLASSES;
      Fix 3 (ledger R116): [3a] walks past # lines to the code line above them; in the own-line form the code on the
      write's line before the write match holds no ; { } and no single : (a block end, a label, a lambda or a call
      cannot sit between the announce and the write) [3c]; [3b-gap] also refuses a {;
  (9) derived pointers (T10h fix 1, ledger R113): a pointer declared and initialised on a P line (`<type>* n = ...`,
      `<type>* const n = ...`, `auto* n = ...`, `auto n = ...`, `const auto n = ...`; a const pointee, `const <type>*`
      or `const auto*`, is a read pointer and is left out: fix 3, ledger R116) has a scope from the next
      line until the brace depth counted from the declaration drops below it; a line in that scope, not itself a P
      hit, that writes through the name is a D line: `n[...]`, `*n`, `(*n)` or `n->field` followed by = or a compound
      op= (op in + - * / % & | ^ << >>), `n[...]`, `(*n)` or `n->field` followed by ++ or --, ++ or -- before
      `n[...]`, `*n` or `n->field` (the compound and increment forms: fix 2, ledger R114), or memcpy/memset/memmove
      with n or n + ... as the first argument. Every D line has exactly one row with a note [9-norow] [9-note] (check (2)
      accepts rows naming D lines); a row of class `in-range` is on a D line [9-class] and its note is
      "covered by: <site text of an announced row in the same file, after the declaration and before the D line>",
      optionally followed by a space and more words [9-cover]. A D line may also be `control` (check (6) applies).
      By eye, not checked (fix 3, ledger R116): an `in-range` write has no guest call (no park point) between its
      covering announce and itself, as an announced write has none between its announce and itself.
The same checks then run on small fixture trees under a temporary root (TEMP): each check has a fixture on which it
fails and the fixture GOOD on which all pass; each failing fixture differs from GOOD by the one input named beside it,
and names the bracketed refusal tags it must raise (no other tag may appear).
What this cannot show: that an announced pointer and length equal the bytes the write touches (read by eye; for an
`in-range` row, that the covering announce's range holds the D write is read by eye too), that an announce runs (rung
1), or that a site is not inside a disabled #if branch (the object check of T10h H5 covers that). Not in D (each a
by-eye rule): a write by a callee the pointer is passed to (np_det_lanes.cpp's `XObject::GetNativeObject(ks, p)`, whose
header write the SDK announces; the declaration row's note records it), a write on the declaration's own line, a write
through a member chain (`n->a.b = v`, `n->a->b = v`), `++(*n)`, a bare `*n++` (it moves the pointer and writes nothing
through it), a pointer declared in another form (brace or paren initialisation `T* n{...}` / `T* n(...)`, a reference
`auto& n = ...`, a second declarator `T *o = ..., *n = ...`, `static T* n`, a function parameter, a `for` header) or
copied to a second name, and a write through the name after a shadowing declaration is still counted as the outer
pointer's.
"""
import os
import re
import shutil
import sys
import tempfile

sys.dont_write_bytecode = True

HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.dirname(os.path.dirname(HERE))
TABLE_REL = "src/rollback/announce_sites.txt"
ANNOUNCE = "DOA4_RB_ANNOUNCE("
CLASSES = ("announced", "helper", "backing-user", "read", "host-buffer", "store-check", "control", "before-enable",
           "not-a-write", "in-range")
# Check (3) [3b-store]: a write match that is one of these call forms is a store; any other form (an index, `base + `)
# needs an = that is not == after it in the same statement.
STORE_CALL = re.compile(r"\bmemcpy\(|\bmemset\(|memmove|std::copy|std::fill|store_and_swap|REX_(MM_|STACK_)?STORE_|"
                        r"PadToGuest\(|WriteToRecord\(|ResyncSceneGenerator\(|vsm::Pass\(|"
                        r"WriteVertices\(|ApplyRow\(|WriteFixedGrid\(|WriteFixedRow\(|WriteFixedSnapshot\(|"
                        r"WriteRoomRow\(|WriteSharedRoomRow\(|WriteRoomSnapshot\(|"
                        r"\bPut16\(|\bPut32\(")
# Check (9): a derived-pointer declaration at a statement start: group 1 a leading const, group 2 the type, group 3
# the name. derived_decl() leaves out a const pointee (a leading const and a * in the type, fix 3, R116).
DECL = re.compile(r"(?:^\s*|[;{]\s*)(const\s+)?(auto\s*\*?|[A-Za-z_][\w:]*(?:<[^;=]*>)?\s*\*+(?:\s*const\b)?)\s*"
                  r"([A-Za-z_]\w*)\s*=(?!=)")
# A store through a name (fix 2, R114): = or a compound op= (not ==, <=, >=, !=), or ++/-- after it (POST); ++/--
# before it (PRE). SET is POST without the increments (a bare *n++ moves the pointer, it writes nothing through it).
OPS = r"(?:\+|-|\*|/|%|&|\||\^|<<|>>)?"
SET = re.compile(r"\s*" + OPS + r"=(?!=)")
POST = re.compile(r"\s*(?:" + OPS + r"=(?!=)|\+\+|--)")
PRE = re.compile(r"(?:\+\+|--)\s*$")
TAGS = ("[3a]", "[3c]", "[3b-start]", "[3b-gap]", "[3b-store]", "[9-norow]", "[9-note]", "[9-class]", "[9-cover]",
        "[bp-missing]", "[bp-unwired]")
# The brief's P (t10h-brief.md H4), alternative by alternative: the table's header P must hold each of them.
BRIEF_P = [
    r"\bbase \+ ", r"\bbase\[", r"TranslateVirtual", r"virtual_membase", r"membase\(\)", r"\bmemcpy\(", r"\bmemset\(",
    r"memmove", r"std::copy", r"std::fill", r"store_and_swap", r"REX_(MM_)?STORE_(U8|U16|U32|U64)\(", r"REX_RAW_ADDR\(",
    r"GuestBytes\{", r"\.write = ", r"write_be32 = ", r"PokeAt", r"DOA4_RB_ANNOUNCE\(",
]
ROW = re.compile(r"^([^|]+)\|(.*)\|(\d+)\|([a-z-]+)\|([^|]*)$")
checks = 0
failures = 0


def check(cond, what):
    global checks, failures
    checks += 1
    if not cond:
        failures += 1
        print("FAIL", what, flush=True)


def split_alternatives(p):
    """Top-level alternatives of a regex (a | inside parentheses or after a backslash does not split)."""
    out, cur, depth, i = [], "", 0, 0
    while i < len(p):
        c = p[i]
        if c == chr(92) and i + 1 < len(p):
            cur += p[i:i + 2]
            i += 2
            continue
        if c == "(":
            depth += 1
        elif c == ")":
            depth -= 1
        if c == "|" and depth == 0:
            out.append(cur)
            cur = ""
        else:
            cur += c
        i += 1
    out.append(cur)
    return out


def code_parts(lines):
    """Each line with its comments removed (string and char literals kept, block comments tracked across lines)."""
    out, in_block = [], False
    for line in lines:
        code, i, quote = "", 0, None
        while i < len(line):
            c = line[i]
            if in_block:
                if line.startswith("*/", i):
                    in_block = False
                    i += 2
                else:
                    i += 1
                continue
            if quote:
                code += c
                if c == chr(92) and i + 1 < len(line):
                    code += line[i + 1]
                    i += 2
                    continue
                if c == quote:
                    quote = None
                i += 1
                continue
            if line.startswith("//", i):
                break
            if line.startswith("/*", i):
                in_block = True
                i += 2
                continue
            if c in "\"'":
                quote = c
            code += c
            i += 1
        out.append(code)
    return out


def read_lines(path):
    raw = open(path, "rb").read().decode("utf-8", errors="replace")
    return [ln[:-1] if ln.endswith(chr(13)) else ln for ln in raw.split(chr(10))]


def statement_end(code, start):
    """Index just past the ';' that ends the statement starting at start (parentheses balanced), or -1."""
    depth = 0
    for i in range(start, len(code)):
        if code[i] == "(":
            depth += 1
        elif code[i] == ")":
            depth -= 1
        elif code[i] == ";" and depth == 0:
            return i + 1
    return -1


def prev_code(codes, i):
    j = i - 1
    while j >= 0 and not codes[j].strip():
        j -= 1
    return j


def next_code(codes, i):
    j = i + 1
    while j < len(codes) and not codes[j].strip():
        j += 1
    return j


def announce_refusals(codes, i, wpat):
    """Check (3) for the announced write on line i (code text, comments removed): (form, list of refusals)."""
    c = codes[i]
    if ANNOUNCE in c:
        start = c.rindex(ANNOUNCE)
        end = statement_end(c, start)
        rest = c[end:] if end > 0 else ""
        nxt = rest.split(";", 1)[0]
        m = wpat.search(nxt)
        if end < 0 or not m:
            return "same-line", ["the announce on its line is not right before a write"]
        out = []
        before = c[:start].strip()
        if before and not before.endswith((";", "{")):
            out.append(f"[3b-start] the announce does not start a statement (code before it ends {before[-12:]!r})")
        if not before:  # the announce starts its line (fix 2, R114): the line above decides, as for an own-line one
            out += header_above(codes, i)
        gap = nxt[:m.start()]
        if "}" in gap or "{" in gap or re.search(r"\breturn\b", gap):
            out.append(f"[3b-gap] between the announce and the write match {m.group(0)!r} lies {gap.strip()!r}")
        if not STORE_CALL.match(nxt, m.start()) and not re.search(r"(?<![=!<>])=(?!=)", nxt[m.end():]):
            out.append(f"[3b-store] the write match {m.group(0)!r} is not a store (no call form, no = after it)")
        return "same-line", out
    j = prev_code(codes, i)
    if j < 0 or not codes[j].strip().startswith(ANNOUNCE):
        return "own-line", ["no announce right before it"]
    out = header_above(codes, j)
    m = wpat.search(c)  # fix 3 (R116): nothing that ends, opens or closes a statement or block, or a label, before it
    pre = c[:m.start()] if m else ""
    if re.search(r"[;{}]|(?<!:):(?!:)", pre):
        out.append(f"[3c] the write's line holds {pre.strip()[-40:]!r} before the write")
    return "own-line", out


def header_above(codes, j):
    """[3a] for an announce that starts line j: refused when the code line above it (# lines walked past: fix 3,
    R116) ends a control header with no body."""
    k = prev_code(codes, j)
    while k >= 0 and codes[k].strip().startswith("#"):
        k = prev_code(codes, k)
    if k >= 0:
        t = codes[k].strip()
        if not t.endswith((";", "{", "}", ":")):
            return [f"[3a] the announce follows {t[-40:]!r}, a control header with no body yet"]
    return []


def blank_literals(code):
    """Code text with the contents of string and char literals blanked (for brace counting)."""
    out, quote, i = [], None, 0
    while i < len(code):
        c = code[i]
        if quote:
            if c == chr(92):
                out.append("  ")
                i += 2
                continue
            out.append(c if c == quote else " ")
            if c == quote:
                quote = None
            i += 1
            continue
        if c in "\"'":
            quote = c
        out.append(c)
        i += 1
    return "".join(out)


def writes_through(code, name):
    """True when code writes through the pointer name: name[...], *name, (*name) or name->field followed by = or a
    compound op= (or ++/--, not for a bare *name), or preceded by ++/--; or mem*(name...)."""
    n = re.escape(name)
    for m in re.finditer(r"(?<![\w.])(?<!->)" + n + r"\b", code):
        before, rest = code[:m.start()], code[m.end():]
        s = rest.lstrip()
        f = re.match(r"\s*->\s*\w+", rest)
        if s.startswith("["):
            depth = 0
            for q in range(len(rest) - len(s), len(rest)):
                if rest[q] == "[":
                    depth += 1
                elif rest[q] == "]":
                    depth -= 1
                    if depth == 0:
                        if POST.match(rest, q + 1) or PRE.search(before):
                            return True
                        break
        elif f:
            if POST.match(rest, f.end()) or PRE.search(before):
                return True
        elif re.search(r"\*\s*$", before) and not re.search(r"[\w)\]]\s*\*\s*$", before):
            outer = before.rstrip()[:-1]  # the text before the deref's *
            if SET.match(rest) or PRE.search(outer):
                return True
            if re.search(r"\(\s*$", outer) and re.match(r"\s*\)" + POST.pattern, rest):
                return True
    return bool(re.search(r"\b(?:memcpy|memset|memmove)\(\s*" + n + r"\s*(?:,|\+)", code))


def derived_decl(c):
    """The DECL match of a derived-pointer declaration in code text c, or None (none, or a const pointee)."""
    m = DECL.search(c)
    if not m or (m.group(1) and "*" in m.group(2)):
        return None
    return m


def derived_lines(codes, hit_idx):
    """Check (9)'s population D in one file: {line index: (declaration line index, pointer name)}."""
    out = {}
    for i in sorted(hit_idx):
        c = blank_literals(codes[i])
        m = derived_decl(c)
        if not m:
            continue
        name, depth, closed = m.group(3), 0, False
        for ch in c[m.end():]:
            depth += (ch == "{") - (ch == "}")
            if depth < 0:
                closed = True
                break
        j = i + 1
        while not closed and j < len(codes):
            cj = blank_literals(codes[j])
            cut = len(cj)
            for k, ch in enumerate(cj):
                depth += (ch == "{") - (ch == "}")
                if depth < 0:
                    cut, closed = k, True
                    break
            if j not in hit_idx and writes_through(cj[:cut], name):
                out.setdefault(j, (i, name))
            j += 1
    return out


def evaluate(root, brief_p):
    """All failures of checks (1)-(8) on the tree at root, as a list of (check number, message)."""
    fails = []
    table = os.path.join(root, TABLE_REL)
    if not os.path.isfile(table):
        return [(0, f"no table at {table}")]
    header_p, build_patched, rows = None, set(), []
    for n, line in enumerate(read_lines(table), 1):
        if not line.strip():
            continue
        if line.startswith("#"):
            if line.startswith("# P: "):
                header_p = line[len("# P: "):]
            elif line.startswith("# build-patched: "):
                build_patched.add(line[len("# build-patched: "):].strip())
            continue
        m = ROW.match(line)
        if not m:
            fails.append((2, f"table line {n} is not a row: {line[:80]!r}"))
            continue
        rows.append((m.group(1), m.group(2), int(m.group(3)), m.group(4), m.group(5), n))
    if header_p is None:
        return fails + [(7, "the table has no '# P: ' header line")]
    alts = split_alternatives(header_p)
    for a in brief_p:
        if a not in alts:
            fails.append((7, f"the header's P lost the brief's alternative {a}"))
    pat = re.compile(header_p)
    write_pat = re.compile("|".join(a for a in alts if a != r"DOA4_RB_ANNOUNCE\("))

    # (10) # build-patched: <relpath> must match an active (non-comment) CMakeLists.txt --src-file patch rule
    # and active wiring into DEADORALIVE4_RB_SOURCES.
    if build_patched:
        cmake_path = os.path.join(root, "CMakeLists.txt")
        cmake_raw = open(cmake_path, "r", encoding="utf-8", errors="replace").read() if os.path.isfile(cmake_path) else ""
        cmake_code = "\n".join(re.sub(r"#.*$", "", ln) for ln in cmake_raw.splitlines())
        for bp in sorted(build_patched):
            bp_esc = re.escape(bp)
            has_patch = bool(re.search(
                r"--src-file(?:[ \t]+|[ \t]*\n[ \t]+)[^\n;)]*(?:^|[/\\\"'\s])" + bp_esc + r"(?=$|[\s\"'])",
                cmake_code,
            ))
            if not has_patch:
                fails.append((10, f"[bp-missing] {bp}: declared # build-patched but no active --src-file rule in CMakeLists.txt"))
            has_wire = ("DEADORALIVE4_RB_SOURCES" in cmake_code and bool(
                re.search(r'STREQUAL\s+"' + bp_esc + r'"', cmake_code)
                or re.search(r"list\(\s*TRANSFORM\s+DEADORALIVE4_RB_SOURCES\s+REPLACE\b[^\n)]*" + bp_esc, cmake_code)
            ))
            if not has_wire:
                fails.append((10, f"[bp-unwired] {bp}: declared # build-patched but not wired into DEADORALIVE4_RB_SOURCES in CMakeLists.txt"))

    # The population, keyed (path, stripped text, occurrence); D, the derived-pointer writes, keyed the same way.
    files, hits, dl = {}, {}, {}
    src = os.path.join(root, "src")
    for d, _, names in os.walk(src):
        for name in sorted(names):
            full = os.path.join(d, name)
            rel = os.path.relpath(full, root).replace(chr(92), "/")
            if rel == TABLE_REL or rel in build_patched:
                continue
            lines = read_lines(full)
            codes = code_parts(lines)
            seen, keys, hit_idx = {}, [], set()
            for i, ln in enumerate(lines):
                t = ln.strip()
                seen[t] = seen.get(t, 0) + 1
                keys.append((rel, t, seen[t]))
                if pat.search(ln):
                    hits[keys[-1]] = i
                    hit_idx.add(i)
            for j, (i, nm) in derived_lines(codes, hit_idx).items():
                dl[keys[j]] = (i, j, nm)
            files[rel] = (lines, codes, keys)
    sites = dict(hits)
    sites.update({key: j for key, (i, j, nm) in dl.items()})

    by_key = {}
    for path, text, occ, cls, note, n in rows:
        by_key.setdefault((path, text, occ), []).append((cls, note, n))
    # (1)
    for key in hits:
        k = len(by_key.get(key, []))
        if k != 1:
            fails.append((1, f"{key[0]}: {k} rows for the hit {key[1]!r} (occurrence {key[2]})"))
    # (2)
    for path, text, occ, cls, note, n in rows:
        if (path, text, occ) not in sites:
            what = "a line not matched by P" if path in files and (path, text, occ) in files[path][2] else "no such line"
            fails.append((2, f"table line {n}: {path}: {text!r} occurrence {occ} names {what}"))
    # (8)
    for path, text, occ, cls, note, n in rows:
        if cls not in CLASSES:
            fails.append((8, f"table line {n}: class {cls!r} is not one of {CLASSES}"))
        key = (path, text, occ)
        if key in hits:
            lines, codes, _ = files[path]
            i = hits[key]
            if not pat.search(codes[i]) and not (cls == "not-a-write" and note.startswith("comment")):
                fails.append((8, f"table line {n}: {path}: {text!r} lies only in a comment but is {cls} / {note!r}"))

    announced = {}  # (path, line index) -> number of announces mapped to it
    for path, text, occ, cls, note, n in rows:
        key = (path, text, occ)
        if key not in sites:
            continue
        lines, codes, _ = files[path]
        i = sites[key]
        if cls == "announced":
            announced[(path, i)] = 0
            # (3)
            if key in hits and not pat.search(codes[i]):
                fails.append((3, f"{path}: {text!r} lies only in a comment and cannot be announced"))
                continue
            wpat = write_pat if key in hits else re.compile(r"(?<![\w.])(?<!->)" + re.escape(dl[key][2]) + r"\b")
            for msg in announce_refusals(codes, i, wpat)[1]:
                fails.append((3, f"{path}: {text!r}: {msg}"))
            # (4)
            if not any(re.match(r'\s*#\s*include\s+"rollback/rb_announce\.h"', cd) for cd in codes):
                fails.append((4, f"{path}: has announced rows but does not include rollback/rb_announce.h"))
        elif cls == "control":
            # (6)
            j = prev_code(codes, i)
            if ANNOUNCE in codes[i] or (j >= 0 and ANNOUNCE in codes[j]):
                fails.append((6, f"{path}: {text!r} is the control site and is announced"))
    # (5)
    for path, (lines, codes, keys) in files.items():
        if path.startswith("src/rollback/"):
            continue
        for i, c in enumerate(codes):
            if ANNOUNCE not in c:
                continue
            if c.count(ANNOUNCE) != 1:
                fails.append((5, f"{path}: {lines[i].strip()!r} holds {c.count(ANNOUNCE)} announces"))
                continue
            if c.strip().startswith(ANNOUNCE) and statement_end(c, c.index(ANNOUNCE)) >= len(c.rstrip()):
                target = next_code(codes, i)  # a statement of its own: it announces the next line holding code
            else:
                target = i  # on the line of its write
            if (path, target) in announced and (target == i or ANNOUNCE not in codes[target]):
                announced[(path, target)] += 1
            else:
                fails.append((5, f"{path}: the announce {lines[i].strip()!r} is the announce of no announced row"))
    for (path, i), k in announced.items():
        if k > 1:
            fails.append((5, f"{path}: {files[path][0][i].strip()!r} has {k} announces"))
    # (9)
    ann_rows = [(path, text, sites[(path, text, occ)]) for path, text, occ, cls, note, n in rows
                if cls == "announced" and (path, text, occ) in sites]
    for key, (i, j, nm) in dl.items():
        k = len(by_key.get(key, []))
        if k != 1:
            fails.append((9, f"[9-norow] {key[0]}: {k} rows for the write through {nm} {key[1]!r} (occurrence {key[2]})"))
    for path, text, occ, cls, note, n in rows:
        key = (path, text, occ)
        if key in dl and not note.strip():
            fails.append((9, f"[9-note] table line {n}: {path}: {text!r} has no note"))
        if cls != "in-range":
            continue
        if key not in dl:
            fails.append((9, f"[9-class] table line {n}: {path}: {text!r} is in-range but no derived-pointer write"))
            continue
        i, j, nm = dl[key]
        head = "covered by: "
        ok = note.startswith(head) and any(
            p2 == path and i < a < j and (note == head + t or note.startswith(head + t + " ")) for p2, t, a in ann_rows)
        if not ok:
            fails.append((9, f"[9-cover] table line {n}: {path}: {text!r}: {note!r} names no announced row of {nm}'s"
                             f" scope before it"))
    return fails


def run_real():
    fails = evaluate(REPO, BRIEF_P)
    for num in range(1, 11):
        mine = [m for c, m in fails if c == num]
        check(not mine, f"real tree check ({num}): {len(mine)} failures")
        for m in mine:
            print("  ", m)
    for c, m in fails:
        if c == 0:
            check(False, m)


# ---- fixtures ----
CRLF = chr(13) + chr(10)
GOOD_P = "|".join(BRIEF_P)
GOOD_SRC = [
    '#include "rollback/rb_announce.h"',
    "void F(uint8_t* base, uint32_t a, const uint8_t* src) {",
    "  DOA4_RB_ANNOUNCE(base + a, 4);",
    "  std::memset(base + a, 0, 4);",
    "  int z = 0;",
    "  // std::memset(base + a, 0, 8);",
    "  PokeAt(base, a);",
    "  auto w = [base](uint32_t x, uint8_t v) { DOA4_RB_ANNOUNCE(base + x, 1); base[x] = v; };",
    "  const auto c = base + a;",
    "  uint8_t* const k = base + a;",
    "  const uint8_t* r = base + a;",
    "  uint8_t* p = base + a;",
    "  DOA4_RB_ANNOUNCE(p, 4);",
    "  std::memset(p, 0, 4);",
    "  p[1] = 1;",
    "  p[3] = 3;",
    "}",
]
GOOD_ROWS = [
    "src/a.cpp|DOA4_RB_ANNOUNCE(base + a, 4);|1|not-a-write|announce of the next line",
    "src/a.cpp|std::memset(base + a, 0, 4);|1|announced|4 bytes",
    "src/a.cpp|// std::memset(base + a, 0, 8);|1|not-a-write|comment",
    "src/a.cpp|PokeAt(base, a);|1|control|the control site",
    "src/a.cpp|auto w = [base](uint32_t x, uint8_t v) { DOA4_RB_ANNOUNCE(base + x, 1); base[x] = v; };|1|announced|1 byte",
    "src/a.cpp|const auto c = base + a;|1|not-a-write|a derived pointer (a const pointer to writable bytes)",
    "src/a.cpp|uint8_t* const k = base + a;|1|not-a-write|a derived pointer (a const pointer to writable bytes)",
    "src/a.cpp|const uint8_t* r = base + a;|1|read|a read pointer (const pointee)",
    "src/a.cpp|uint8_t* p = base + a;|1|not-a-write|a derived pointer; its writes are the next rows",
    "src/a.cpp|DOA4_RB_ANNOUNCE(p, 4);|1|not-a-write|announce of the next line",
    "src/a.cpp|std::memset(p, 0, 4);|1|announced|4 bytes",
    "src/a.cpp|p[1] = 1;|1|in-range|covered by: std::memset(p, 0, 4);",
    "src/a.cpp|p[3] = 3;|1|control|a derived-pointer write of the control kind (check (6) applies)",
]


def make_tree(top, name, src_lines, rows, p=GOOD_P, extra_headers=None, extra_files=None, cmake_text=None):
    root = os.path.join(top, name)
    os.makedirs(os.path.join(root, "src", "rollback"))
    with open(os.path.join(root, "src", "a.cpp"), "wb") as f:
        f.write(CRLF.join(src_lines + [""]).encode("ascii"))
    for rel, lines in (extra_files or {}).items():
        full = os.path.join(root, rel.replace("/", os.sep))
        os.makedirs(os.path.dirname(full), exist_ok=True)
        with open(full, "wb") as f:
            f.write(CRLF.join(lines + [""]).encode("ascii"))
    if cmake_text is not None:
        with open(os.path.join(root, "CMakeLists.txt"), "wb") as f:
            f.write(cmake_text.encode("utf-8"))
    with open(os.path.join(root, TABLE_REL), "wb") as f:
        f.write(CRLF.join(["# fixture", "# P: " + p] + (extra_headers or []) + rows + [""]).encode("ascii"))
    return root


def replaced(lst, old, new):
    assert lst.count(old) == 1, old
    return [new if x == old else x for x in lst]


def run_fixtures(top):
    a3, w4 = GOOD_SRC[2], GOOD_SRC[3]
    lam = GOOD_SRC[7]
    lam_moved = "  auto w = [base](uint32_t x, uint8_t v) { base[x] = v; DOA4_RB_ANNOUNCE(base + x, 1); };"
    lam_row = GOOD_ROWS[4]
    lam_row_moved = lam_row.replace(lam.strip(), lam_moved.strip())
    # name -> (source lines, rows, header P, the checks predicted to fail, the one input that differs from GOOD)
    cases = {
        "GOOD": (GOOD_SRC, GOOD_ROWS, GOOD_P, set(), "-"),
        "f1 hit without a row": (GOOD_SRC[:5] + ["  std::memcpy(base + a, src, 2);"] + GOOD_SRC[5:], GOOD_ROWS, GOOD_P,
                                 {1}, "a memcpy line added with no row"),
        "f1 two rows for one hit": (GOOD_SRC, GOOD_ROWS + [GOOD_ROWS[3]], GOOD_P, {1}, "the control row given twice"),
        "f2 stale occurrence": (GOOD_SRC, GOOD_ROWS + ["src/a.cpp|std::memset(base + a, 0, 4);|2|read|stale"], GOOD_P,
                                {2}, "a row for occurrence 2 of a text that occurs once"),
        "f3 announce after its write, same line": (replaced(GOOD_SRC, lam, lam_moved),
                                                   replaced(GOOD_ROWS, lam_row, lam_row_moved), GOOD_P, {3},
                                                   "the lambda's announce moved after its write"),
        "f3 announce after its write, own line": ([GOOD_SRC[0], GOOD_SRC[1], w4, a3] + GOOD_SRC[4:], GOOD_ROWS, GOOD_P,
                                                  {3, 5}, "the announce line moved below its write (it then announces"
                                                  " 'int z', so (5) fails too)"),
        "f3 announce in a comment": (replaced(GOOD_SRC, a3, "  // " + a3.strip()),
                                     replaced(GOOD_ROWS, GOOD_ROWS[0],
                                              "src/a.cpp|// " + a3.strip() + "|1|not-a-write|comment"), GOOD_P, {3},
                                     "the announce commented out"),
        "f3 commented write announced": (GOOD_SRC, replaced(GOOD_ROWS, GOOD_ROWS[2],
                                                            "src/a.cpp|// std::memset(base + a, 0, 8);|1|announced|x"),
                                         GOOD_P, {3, 8}, "the comment row's class set to announced"),
        "f4 include missing": (GOOD_SRC[1:], GOOD_ROWS, GOOD_P, {4}, "the include line removed"),
        "f5 announce with no row": (GOOD_SRC[:4] + ["  DOA4_RB_ANNOUNCE(base, 1);"] + GOOD_SRC[4:],
                                    GOOD_ROWS + ["src/a.cpp|DOA4_RB_ANNOUNCE(base, 1);|1|not-a-write|stray"], GOOD_P,
                                    {5}, "an announce added before 'int z'"),
        "f6 control announced": (GOOD_SRC[:6] + ["  DOA4_RB_ANNOUNCE(base + a, 4);"] + GOOD_SRC[6:],
                                 GOOD_ROWS + ["src/a.cpp|DOA4_RB_ANNOUNCE(base + a, 4);|2|not-a-write|x"], GOOD_P,
                                 {5, 6}, "an announce added before PokeAt (it announces no announced row: (5) too)"),
        "f7 header P lost memcpy": (GOOD_SRC, GOOD_ROWS, "|".join(a for a in BRIEF_P if a != r"\bmemcpy\("), {7},
                                    "the header P without \\bmemcpy\\("),
        "f8 comment row with another class": (GOOD_SRC, replaced(GOOD_ROWS, GOOD_ROWS[2],
                                                                 "src/a.cpp|// std::memset(base + a, 0, 8);|1|read|x"),
                                              GOOD_P, {8}, "the comment row's class set to read"),
    }

    def lam_case(new):  # the lambda line replaced; its row follows the text
        return replaced(GOOD_SRC, lam, new), replaced(GOOD_ROWS, lam_row, lam_row.replace(lam.strip(), new.strip()))

    d_row = [r for r in GOOD_ROWS if r.startswith("src/a.cpp|p[1] = 1;|")][0]
    m_row = GOOD_ROWS[1]  # the own-line memset's announced row
    def m_case(new):  # the own-line write line replaced; its row follows the text (fix 3, [3c])
        return replaced(GOOD_SRC, w4, new), replaced(GOOD_ROWS, m_row, m_row.replace(w4.strip(), new.strip()))
    end = GOOD_SRC.index("}")
    d1 = GOOD_SRC.index("  p[1] = 1;")  # after p's declaration (d1 - 3), its announce (d1 - 2) and memset (d1 - 1)

    def d_case(line):  # one write through p added before F's closing brace, with no row
        return GOOD_SRC[:end] + ["  " + line] + GOOD_SRC[end:], GOOD_ROWS, {9}, {"[9-norow]"}, \
            f"a line '{line}' added with no row"

    hole = ["  if (a)", "    DOA4_RB_ANNOUNCE(base + a, 1); base[a] = 1;"]
    hole_rows = replaced(GOOD_ROWS, lam_row, "src/a.cpp|" + hole[1].strip() + "|1|announced|1 byte")
    # T10h fix 1 (ledger R113): name -> (the checks predicted to fail, the refusal tags predicted, differs).
    new_cases = {
        "f3 own-line announce under a brace-less if": (GOOD_SRC[:2] + ["  if (a)"] + GOOD_SRC[2:], GOOD_ROWS, {3},
                                                       {"[3a]"}, "an 'if (a)' line put above the own-line announce"),
        "f3 own-line announce after else": (GOOD_SRC[:2] + ["  if (a) z = 1; else"] + GOOD_SRC[2:], GOOD_ROWS, {3},
                                            {"[3a]"}, "a line ending in 'else' put above the own-line announce"),
        "f3 own-line announce after a closed block": (GOOD_SRC[:2] + ["  if (a) { z = 1; }"] + GOOD_SRC[2:], GOOD_ROWS,
                                                      set(), set(), "a line ending in '}' put above the own-line announce"),
        "f3 own-line announce after a label": (GOOD_SRC[:2] + ["  case 1:"] + GOOD_SRC[2:], GOOD_ROWS, set(), set(),
                                               "a line ending in ':' put above the own-line announce"),
        "f3 same-line announce under a same-line if": lam_case(
            "  auto w = [base](uint32_t x, uint8_t v) { if (x) DOA4_RB_ANNOUNCE(base + x, 1); base[x] = v; };")
        + ({3}, {"[3b-start]"}, "'if (x) ' put before the lambda's announce"),
        "f3 same-line announce, then a closing brace": lam_case(
            "  auto w = [base](uint32_t x, uint8_t v) { DOA4_RB_ANNOUNCE(base + x, 1); } base[x] = v; };")
        + ({3}, {"[3b-gap]"}, "'} ' put between the lambda's announce and its write"),
        "f3 same-line announce bound to a read": lam_case(
            "  auto w = [base](uint32_t x, uint8_t v) { DOA4_RB_ANNOUNCE(base + x, 1); v = base[x]; };")
        + ({3}, {"[3b-store]"}, "the lambda's write 'base[x] = v' turned into the read 'v = base[x]'"),
        "f3 same-line announce moved into a read lambda": lam_case(
            "  auto w = [base](uint32_t x, uint8_t v) { DOA4_RB_ANNOUNCE(base + x, 1); return base[x]; };")
        + ({3}, {"[3b-gap]", "[3b-store]"}, "the lambda's write turned into 'return base[x]' (the reviewer's mutant b)"),
        "f3 same-line announce before a call-form store": lam_case(
            "  auto w = [base](uint32_t x, uint8_t v) { DOA4_RB_ANNOUNCE(base + x, 1); std::memcpy(base + x, &v, 1); };")
        + (set(), set(), "the lambda's write made 'std::memcpy(base + x, &v, 1)' (a store with no = after it)"),
        "f9 derived write without a row": (GOOD_SRC[:end] + ["  p[2] = 2;"] + GOOD_SRC[end:], GOOD_ROWS, {9},
                                           {"[9-norow]"}, "a line 'p[2] = 2;' added with no row"),
        "f9 *p write without a row": (GOOD_SRC[:end] + ["  *p = 2;"] + GOOD_SRC[end:], GOOD_ROWS, {9}, {"[9-norow]"},
                                      "a line '*p = 2;' added with no row"),
        "f9 p->f write without a row": (GOOD_SRC[:end] + ["  p->f = 2;"] + GOOD_SRC[end:], GOOD_ROWS, {9},
                                        {"[9-norow]"}, "a line 'p->f = 2;' added with no row"),
        "f3 same-line announce starting its line under a brace-less if": (
            GOOD_SRC[:7] + hole + GOOD_SRC[8:], hole_rows, {3}, {"[3a]"},
            "the lambda line replaced by 'if (a)' and, below it, a line that starts with the announce (fix 2)"),
        "f3 same-line announce starting its line after a statement": (
            GOOD_SRC[:7] + hole[1:] + GOOD_SRC[8:], hole_rows, set(), set(),
            "the lambda line replaced by a line that starts with the announce, after 'PokeAt(base, a);'"),
        "f6 derived control write announced": (
            GOOD_SRC[:end - 1] + ["  DOA4_RB_ANNOUNCE(p + 3, 1);"] + GOOD_SRC[end - 1:],
            GOOD_ROWS + ["src/a.cpp|DOA4_RB_ANNOUNCE(p + 3, 1);|1|not-a-write|x"], {5, 6}, set(),
            "an announce added before the derived control write p[3] (it announces no announced row: (5) too)"),
        "f3 own-line announce under a brace-less if above a # line": (
            GOOD_SRC[:2] + ["  if (a)", "#if defined(X)"] + GOOD_SRC[2:], GOOD_ROWS, {3}, {"[3a]"},
            "'if (a)' and '#if defined(X)' put above the own-line announce (the # line is walked past: fix 3)"),
        "f3 own-line announce under a # line below a block start": (
            GOOD_SRC[:2] + ["#if defined(X)"] + GOOD_SRC[2:], GOOD_ROWS, set(), set(),
            "'#if defined(X)' put above the own-line announce (the line above it ends in {)"),
        "f3 own-line write after a statement on its line": m_case("  z = 1; std::memset(base + a, 0, 4);")
        + ({3}, {"[3c]"}, "'z = 1; ' put before the own-line write on its line"),
        "f3 own-line write after a label on its line": m_case("  skip: std::memset(base + a, 0, 4);")
        + ({3}, {"[3c]"}, "'skip: ' put before the own-line write on its line"),
        "f3 same-line announce, then a block opening": lam_case(
            "  auto w = [base](uint32_t x, uint8_t v) { DOA4_RB_ANNOUNCE(base + x, 1); g = [=] { base[x] = v; }; };")
        + ({3}, {"[3b-gap]"}, "the lambda's write deferred into 'g = [=] { ... }' (a { in the gap: fix 3)"),
        "f9 write through a const auto pointer without a row": d_case("c[0] = 1;"),
        "f9 write through a T* const pointer without a row": d_case("k[0] = 1;"),
        "f9 const pointee is a read pointer": (
            GOOD_SRC[:end] + ["  r[0] = 1;"] + GOOD_SRC[end:], GOOD_ROWS, set(), set(),
            "'r[0] = 1;' through the const uint8_t* r added (ill-formed C++: documents the const-pointee exclusion)"),
        "f9 compound index write without a row": d_case("p[2] += 2;"),
        "f9 compound *p write without a row": d_case("*p <<= 1;"),
        "f9 compound p->f write without a row": d_case("p->f ^= 1;"),
        "f9 pre-increment p[2] without a row": d_case("++p[2];"),
        "f9 post-decrement p[2] without a row": d_case("p[2]--;"),
        "f9 pre-decrement *p without a row": d_case("--*p;"),
        "f9 post-increment (*p) without a row": d_case("(*p)++;"),
        "f9 post-increment p->f without a row": d_case("p->f++;"),
        "f9 pre-increment p->f without a row": d_case("++p->f;"),
        "f9 reads and comparisons through p are no writes": (
            GOOD_SRC[:end] + ["  ok = p[0] <= 1 || p->f == 2 || *p != 3 || p[1] >= 4; q = *p++;"] + GOOD_SRC[end:],
            GOOD_ROWS, set(), set(), "a line of reads, comparisons and a pointer step through p added (no row)"),
        "f9 write through p after its scope": (GOOD_SRC + ["void G(uint8_t* p) { p[0] = 1; }"], GOOD_ROWS, set(),
                                               set(), "a write through another p after F's closing brace (no row)"),
        "f9 in-range row naming no announced row": (GOOD_SRC, replaced(GOOD_ROWS, d_row, d_row.replace(
            "std::memset(p, 0, 4);", "std::memset(p, 0, 8);")), {9}, {"[9-cover]"},
            "the in-range note names 'std::memset(p, 0, 8);', which no announced row has"),
        "f9 in-range row covered from before the declaration": (GOOD_SRC, replaced(GOOD_ROWS, d_row, d_row.replace(
            "std::memset(p, 0, 4);", "std::memset(base + a, 0, 4);")), {9}, {"[9-cover]"},
            "the in-range note names an announced row above p's declaration"),
        "f9 in-range row covered by an announce after the write": (
            GOOD_SRC[:d1 - 2] + [GOOD_SRC[d1]] + GOOD_SRC[d1 - 2:d1] + GOOD_SRC[d1 + 1:], GOOD_ROWS, {9},
            {"[9-cover]"}, "the p[1] line moved above the announce and memset that its row names"),
        "f9 derived write row with no note": (GOOD_SRC, replaced(GOOD_ROWS, d_row, "src/a.cpp|p[1] = 1;|1|read|"), {9},
                                              {"[9-note]"}, "the p[1] row made class read with an empty note"),
        "f9 in-range on a line that is no derived write": (GOOD_SRC, replaced(
            GOOD_ROWS, GOOD_ROWS[2], "src/a.cpp|// std::memset(base + a, 0, 8);|1|in-range|comment"), {8, 9},
            {"[9-class]"}, "the comment row's class set to in-range ((8) fails too: a comment row is not-a-write)"),
    }
    for name, (src, rows, predicted, tags, differs) in new_cases.items():
        cases[name] = (src, rows, GOOD_P, predicted, differs)
    for name, (src, rows, p, predicted, differs) in cases.items():
        root = make_tree(top, "t" + str(len(os.listdir(top))), src, rows, p)
        fails = evaluate(root, BRIEF_P)
        got = {c for c, _ in fails}
        tags = {t for t in TAGS if any(t in m for _, m in fails)}
        want = new_cases[name][3] if name in new_cases else set()
        check(got == predicted and tags == want, f"fixture {name!r} ({differs}): failing checks {sorted(got)}, predicted"
                                                 f" {sorted(predicted)}; tags {sorted(tags)}, predicted {sorted(want)}")
        print(f"fixture {name!r}: failing checks {sorted(got)} (predicted {sorted(predicted)}), tags {sorted(tags)}"
              f" (predicted {sorted(want)}); differs from GOOD by: {differs}")
    # (10) # build-patched: <relpath> exempts a copied recomp file only when CMakeLists.txt invokes --src-file for it
    # and wires its substitution into DEADORALIVE4_RB_SOURCES (non-comment lines only).
    bp_src = ["void f() {", "\tsimde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), ctx.v0);", "}"]
    bp_wire = (
        '    foreach(_rb_s IN LISTS DEADORALIVE4_SOURCES)\n'
        '        if(_rb_s STREQUAL "src/bp.cpp")\n'
        '            list(APPEND DEADORALIVE4_RB_SOURCES ${OUT})\n'
        '        endif()\n'
        '    endforeach()\n'
    )
    bp_cmake_ok = (
        "COMMAND ${Python3_EXECUTABLE} -I ${DOA4_RB_PATCH_TOOL} --src-file\n"
        "        ${CMAKE_CURRENT_SOURCE_DIR}/src/bp.cpp ${OUT} 1 1\n"
        + bp_wire
    )
    bp_cmake_commented = (
        "# COMMAND ${Python3_EXECUTABLE} -I ${DOA4_RB_PATCH_TOOL} --src-file\n"
        "#        ${CMAKE_CURRENT_SOURCE_DIR}/src/bp.cpp ${OUT} 1 1\n"
        + bp_wire
    )
    bp_cmake_unwired = (
        "COMMAND ${Python3_EXECUTABLE} -I ${DOA4_RB_PATCH_TOOL} --src-file\n"
        "        ${CMAKE_CURRENT_SOURCE_DIR}/src/bp.cpp ${OUT} 1 1\n"
    )
    bp_cmake_cross_cmd = (
        "COMMAND ${Python3_EXECUTABLE} -I ${DOA4_RB_PATCH_TOOL} --src-file\n"
        "        ${CMAKE_CURRENT_SOURCE_DIR}/src/other.cpp ${OUT_OTHER} 1 1\n"
        "set(UNRELATED_REF src/bp.cpp)\n"
        + bp_wire
    )
    for tag, cmake_txt, want_c, want_t in (
        ("bp_good", bp_cmake_ok, set(), set()),
        ("bp_missing", "# no --src-file rule here\n", {10}, {"[bp-missing]", "[bp-unwired]"}),
        ("bp_commented", bp_cmake_commented, {10}, {"[bp-missing]"}),
        ("bp_unwired", bp_cmake_unwired, {10}, {"[bp-unwired]"}),
        ("bp_cross_cmd", bp_cmake_cross_cmd, {10}, {"[bp-missing]"}),
    ):
        root = make_tree(top, tag, GOOD_SRC, GOOD_ROWS, extra_headers=["# build-patched: src/bp.cpp"],
                         extra_files={"src/bp.cpp": bp_src}, cmake_text=cmake_txt)
        fails = evaluate(root, BRIEF_P)
        got_c = {c for c, _ in fails}
        got_t = {t for t in TAGS if any(t in m for _, m in fails)}
        check(got_c == want_c and got_t == want_t,
              f"fixture {tag!r}: failing checks {sorted(got_c)} (predicted {sorted(want_c)}), "
              f"tags {sorted(got_t)} (predicted {sorted(want_t)})")


#  ---- the stamp census (T13, R163 Minor 2): every rex::savestate::Watch( and rex::savestate::Unwatch( call in
# src/rollback/rb_heap.cpp passes an order stamp (a third argument; the SDK's defaults, 0 and kUnwatchAlways, would
# give back the unstamped behaviour). The count is pinned (3 at T13: :143, :146, :169), so a new call is looked at.
STAMP_CALL = re.compile(r"\brex::savestate::(Watch|Unwatch)\(")
STAMP_FILE = "src/rollback/rb_heap.cpp"
STAMP_CALLS = 3
# A third argument that is itself the unstamped value (T13 fix 1, K8, review M8): the literal 0 (any integer suffix)
# or kUnwatchAlways under any qualification; such a call is refused like one with no third argument.
UNSTAMPED_LITERAL = re.compile(r"^(?:0[uUlL]*|(?:(?:::)?\w+::)*kUnwatchAlways)$")


def stamp_census(text):
    """(calls, unstamped): each call's top-level arguments split at commas (// comments dropped first, a call may span
    lines); unstamped lists the calls with fewer than 3 arguments, an empty third, or a third that is an unstamped
    literal (UNSTAMPED_LITERAL)."""
    code = "\n".join(line.split("//", 1)[0] for line in text.splitlines())
    calls, unstamped = 0, []
    for m in STAMP_CALL.finditer(code):
        depth, args, cur, i = 1, [], "", m.end()
        while i < len(code) and depth > 0:
            ch = code[i]
            if ch == "(":
                depth += 1
            elif ch == ")":
                depth -= 1
                if depth == 0:
                    break
            if ch == "," and depth == 1:
                args.append(cur.strip())
                cur = ""
            else:
                cur += ch
            i += 1
        args.append(cur.strip())
        calls += 1
        if len(args) < 3 or not args[2] or UNSTAMPED_LITERAL.match(re.sub(r"\s+", "", args[2])):
            unstamped.append(m.group(0) + ", ".join(args) + ")")
    return calls, unstamped


def run_stamp_census():
    with open(os.path.join(REPO, STAMP_FILE), "r", encoding="utf-8") as f:
        calls, unstamped = stamp_census(f.read())
    check(calls == STAMP_CALLS and not unstamped, f"stamp census: {STAMP_FILE} makes {calls} Watch / Unwatch calls"
                                                  f" (pinned {STAMP_CALLS}), unstamped {unstamped}")
    good = "  rex::savestate::Watch(a, b, e.seq);\n  rex::savestate::Unwatch(a,\n      b, e.seq);  // rex::savestate::Unwatch(x)\n"
    check(stamp_census(good) == (2, []), f"stamp census fixture GOOD (a call over two lines, a commented call): "
                                         f"{stamp_census(good)}")
    bad = good.replace("b, e.seq);  //", "b);  //")
    check(stamp_census(bad)[0] == 2 and len(stamp_census(bad)[1]) == 1,
          f"stamp census fixture: an Unwatch with its stamp dropped is refused: {stamp_census(bad)}")
    # T13 fix 1 (K8, review M8): a literal unstamped value passed as the third argument is refused like a missing one,
    # beside the stamped Watch(a, b, e.seq), which stays accepted (exactly one call refused in each fixture).
    for literal in ("0", "0u", "kUnwatchAlways", "rex::savestate::kUnwatchAlways"):
        lit = good.replace("b, e.seq);  //", f"b, {literal});  //")
        got = stamp_census(lit)
        check(got[0] == 2 and len(got[1]) == 1 and literal in got[1][0] and "Unwatch" in got[1][0],
              f"stamp census fixture: Unwatch(a, b, {literal}) is refused, the stamped Watch accepted: {got}")


def main():
    run_real()
    run_stamp_census()
    top = tempfile.mkdtemp(prefix="rb_announce_sites_")
    try:
        run_fixtures(top)
    finally:
        shutil.rmtree(top)
    print(f"{checks} checks, {failures} failures")
    sys.exit(1 if failures else 0)


if __name__ == "__main__":
    main()
