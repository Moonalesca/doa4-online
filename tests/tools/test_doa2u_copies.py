"""Drift and wiring test for the DOA2U runtime's game hooks (DOA2U phase 2 plan, Task 1b).

src/doa4_doa2u_copies.cpp holds CopyOf_ copies of the seven guest functions the DOA2U import patch edited inside their
bodies. Each copy is the generated body (generated/default, looked up by name) verbatim, plus the patch's
lines (its eb07566 edits to generated/) at the same places; those lines, and only those, end with the marker `// doa2u`.
This test aligns each copy with its generated body (difflib, no junk heuristic) and requires: every line that differs
(changed or added) ends with the marker; no generated line is dropped; the one changed generated line is pinned; every
marked line is pinned by its index in the body and its exact text. 13 marked lines
in all.

src/doa4_doa2u_hooks.cpp holds the 14 REX_HOOK_RAW wrappers (7 entry/exit wrappers around the generated body, 7 that
call the copies). Each one's statements are pinned; the first is the inert guard (no package loaded: the generated body
runs and nothing else). sub_82338668's is the exception: it holds fix 2b's per-model swap lock around the copy AND around the
generated body (the game's own swap needs it too, 0.4.1), so its statements are pinned whole (LOCKED_HOOK below). Each
target is hooked once in src/. The same file also holds Task 7's three select-screen hooks (sub_82525200, sub_82525848,
sub_82526B78), Task 8's two reset hooks (sub_825249A0, sub_82524D78), Task 9's eye writer exit (sub_8241D7F0), fix
2b's swap lock wrapper of sub_823391D0 and DOA2U fix 4's draw window (sub_82354DB0, sub_824F4878) (DOA4 Online's own);
not the patch's, not pinned here: tests/host/doa2u_select_host_test.cpp tests the select decisions,
tests/host/doa2u_runtime_host_test.cpp drives the eye, swap lock and draw window wrappers.

The start-up call (ruling Q6.4a, DOA2U Task 6; it replaced Q1.6): doa2u::InstallPackages is called in one place in src,
doa2u::InstallAtStartUp in doa2u_runtime.cpp (which sets the capture folder first); that is called once in src, as a
top-level statement of the app's InstallLobbyCostumes (not nested in a condition), and InstallLobbyCostumes is called once,
inside the lobby-process block of InstallSuitsAndColours (the gate of the costume library's Apply), never in a match
process (an online session, a record run, a replay) except a DOA4_DOA2U_TEST_NP record/replay process (test builds
only). Task 6b (6a review M1) tightened it with four rules: the call's
statement is one of two allowed shapes (a declaration initialised by the call, or the call alone); InstallLobbyCostumes
has no return of its own before the call (a lambda's return does not count); InstallPackages is matched by identifier
(any qualification, comments cut), one call outside its definition and declaration; and the call sits after the
WriteSplitsAndCheck call and before the ApplyExcept call, each named once in InstallLobbyCostumes' body.
Not seen by the InstallPackages count (calls by name only): a call through a taken address (`auto* f =
&d2::InstallPackages; f(...)`), and a call after a string literal holding `//` on its line (code() cuts there).

Run: py -3 -I tests/tools/test_doa2u_copies.py   (binds nothing, writes nothing)
"""
import difflib
import os
import re
import sys
import unittest

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
SRC = os.path.join(ROOT, "src")
sys.dont_write_bytecode = True  # the release suite allows no tools/__pycache__
sys.path.insert(0, os.path.join(ROOT, "tools"))
from generated_bodies import generated_function  # noqa: E402

COPIES = os.path.join(SRC, "doa4_doa2u_copies.cpp")
HOOKS = os.path.join(SRC, "doa4_doa2u_hooks.cpp")
APP = os.path.join(SRC, "dead_or_alive_4_app.h")
MARKER = "  // doa2u"
MARKERS = 13

# name -> ([(index in the copied body, marked line)], [generated lines the copy changes])
# The index counts the body's lines from 0, registers folded back in ctx. The places were eb07566's (the import patch); they
# moved with the generator's own lines when the code was generated anew, checked against the lines around them.
COPIED = {
    "sub_82337CB0": ([
        (150, "\tif(REX_LOAD_U8(ctx.r30.u32)==12 && doa4::source_effect_hook)" + MARKER),
        (151, "\t\tdoa4::source_effect_hook(ctx,base,ctx.r30.u32,12);" + MARKER),
    ], []),
    "sub_82338668": ([
        (503, "\tif (doa4::source_chain_hook && doa4::source_chain_hook(ctx, base, ctx.r31.u32, true)) goto loc_82338B2C;"
              + MARKER),
    ], []),
    "sub_82338C30": ([
        (587, "\tif (doa4::source_chain_hook && doa4::source_chain_hook(ctx, base, ctx.r31.u32, false)) goto loc_823391B8;"
              + MARKER),
    ], []),
    "sub_8233B8B8": ([
        (1, "\tdoa4::SourceGridScope doa2u_grid(ctx,base,ctx.r3.u32,ctx.r4.u32);" + MARKER),
        (347, "\tea = (doa2u_grid.ticket ? ctx.r11.u32-16 : ctx.r10.u32) & ~0xF;" + MARKER),
        (1133, "\tdoa2u_grid.completed=true;" + MARKER),
    ], ["\tea = (ctx.r10.u32) & ~0xF;"]),
    "sub_82342408": ([
        (255, "\tif(doa4::source_accessory_draw_hook) doa4::source_accessory_draw_hook(ctx,base,ctx.r30.u32-4,8,0);" + MARKER),
        (284, "\tif(doa4::source_accessory_draw_hook) doa4::source_accessory_draw_hook(ctx,base,ctx.r30.u32-4,8,1);" + MARKER),
        (336, "\tif(doa4::source_accessory_draw_hook) doa4::source_accessory_draw_hook(ctx,base,ctx.r30.u32-4,8,2);" + MARKER),
    ], []),
    "sub_82350598": ([
        (53, "\tif (doa4::surface_draw_hook)" + MARKER),
        (54, "\t\tdoa4::surface_draw_hook(ctx, base, ctx.r30.u32, ctx.r3.u32);" + MARKER),
    ], []),
    "sub_82783700": ([
        (249, "\tif (doa4::surface_submit_hook) doa4::surface_submit_hook(ctx, base, ctx.r23.u32, ctx.r3.u32);" + MARKER),
    ], []),
}


def guard(name):
    return f"if (!doa4::doa2u::Active()) return __imp__{name}(ctx, base);"


# The entry/exit wrappers' statements (the patch put a scope or a call at the generated body's entry; a wrapper does the
# same around __imp__, the generated body: a scope's destructor runs after it returns, as it ran after the body).
WRAPPED = {
    "sub_8233F708": ["doa4::SourceAccessoryScope doa2u_accessory{ctx, base, ctx.r3.u32, 0, 1};"],
    "sub_8233F8C8": ["doa4::SourceAccessoryScope doa2u_accessory{ctx, base, ctx.r5.u32, 0};"],
    "sub_823415D8": ["doa4::SourceAccessoryScope source_wing_frames{ctx, base, ctx.r4.u32, 7};"],
    "sub_82342668": ["if (doa4::source_effect_hook && doa4::source_effect_hook(ctx, base, ctx.r4.u32, 9)) return;"],
    "sub_8277E158": ["doa4::SurfaceBindingScope surface_binding(ctx, base, ctx.r3.u32, ctx.r4.u32);"],
    "sub_8277E408": ["if (doa4::surface_destroy_hook) doa4::surface_destroy_hook(ctx.r3.u32);"],
    "sub_82783218": ["doa4::SourceMaterialScope doa2u_material{ctx, base, ctx.r3.u32};"],
}


# fix 2b flicker (progress.md R12, R13): sub_82338668's wrapper reads the chain's owner (+104) and holds its stripe of
# the per-model swap lock (src/doa4_doa2u_swap_lock.h) for the copy, or for the game's own body when no package is loaded
# (0.4.1), unless DOA4_D2U_SWAPLOCK=off; after it, it reads the guard's flags, releases the stripe and then counts the
# call with RecordReset. A chain address below 0x10000 is no object: nothing is read from it and nothing is locked.
LOCKED_HOOK = {
    "sub_82338668": [
        "if (ctx.r3.u32 < 0x10000u) {",
        "return doa4::doa2u::Active() ? doa4::doa2u_copy::CopyOf_sub_82338668(ctx, base) : __imp__sub_82338668(ctx, base);",
        "}",
        "const uint32_t owner = REX_LOAD_U32(ctx.r3.u32 + 104);",
        "const bool enabled = swap_lock::Enabled();",
        "std::optional<swap_lock::Guard> guard;",
        "if (enabled) guard.emplace(swap_lock::StripeMask{uint16_t(1u << swap_lock::StripeOf(owner))}, swap_lock::kTimeout);",
        "if (doa4::doa2u::Active()) {",
        "doa4::doa2u::TuneSwingChainDescriptor(base, ctx.r3.u32);",
        "doa4::doa2u_copy::CopyOf_sub_82338668(ctx, base);",
        "} else {",
        "__imp__sub_82338668(ctx, base);",
        "}",
        "const bool contended = enabled && guard->contended();",
        "const bool timed_out = enabled && !guard->locked();",
        "guard.reset();",
        "swap_lock::RecordReset(contended, timed_out);",
    ],
    "sub_82338C30": [
        "if (!doa4::doa2u::Active()) return __imp__sub_82338C30(ctx, base);",
        "doa4::doa2u::TuneSwingChainDescriptor(base, ctx.r3.u32);",
        "doa4::doa2u_copy::CopyOf_sub_82338C30(ctx, base);",
    ],
}


def hook_statements(name):
    if name in WRAPPED:
        return [guard(name)] + WRAPPED[name] + [f"__imp__{name}(ctx, base);"]
    if name in LOCKED_HOOK:
        return LOCKED_HOOK[name]
    return [guard(name), f"doa4::doa2u_copy::CopyOf_{name}(ctx, base);"]


TARGETS = sorted(list(COPIED) + list(WRAPPED))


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


def copy_header(name):
    return f"void CopyOf_{name}(PPCContext& __restrict ctx, uint8_t* base) {{"


def copy_problems(name, gen, ours):
    """Every difference between a copy and its generated body that the marker rule does not allow."""
    want_marked, want_replaced = COPIED[name]
    problems = []
    replaced = []
    for tag, g0, g1, o0, o1 in difflib.SequenceMatcher(None, gen, ours, autojunk=False).get_opcodes():
        if tag == "equal":
            continue
        unmarked = [line for line in ours[o0:o1] if not line.endswith(MARKER)]
        if unmarked:
            problems.append(f"{name}: changed or added lines without the marker: {unmarked!r}")
        if tag in ("replace", "delete"):
            replaced.extend(gen[g0:g1])
        if tag == "delete":
            problems.append(f"{name}: generated lines dropped with nothing marked in their place: {gen[g0:g1]!r}")
    if replaced != want_replaced:
        problems.append(f"{name}: the generated lines changed are {replaced!r}, expected {want_replaced!r}")
    marked = [(i, line) for i, line in enumerate(ours) if line.endswith(MARKER)]
    if marked != want_marked:
        problems.append(f"{name}: marked lines {marked!r}, expected {want_marked!r}")
    if len(ours) != len(gen) + len(want_marked) - len(want_replaced):
        problems.append(f"{name}: {len(ours)} lines, expected {len(gen) + len(want_marked) - len(want_replaced)}")
    return problems


def code(line):
    """A line without its trailing // comment, whitespace stripped."""
    return line.split("//", 1)[0].strip()


def statements(lines):
    """A body's statements: comment-only and blank lines dropped, trailing comments cut, whitespace stripped."""
    out = []
    for line in lines:
        s = line.split("//", 1)[0].strip()
        if s:
            out.append(s)
    return out


def hook_problems(hook_lines, src_texts):
    """What is wrong with the hooks file (hook_lines) and the hooking of the 14 targets across src (path -> text)."""
    problems = []
    for name in TARGETS:
        header = f"REX_HOOK_RAW({name}) {{"
        total = sum(text.count(f"REX_HOOK_RAW({name})") for text in src_texts.values())
        if total != 1:
            problems.append(f"{name}: hooked {total} times in src (expected 1, in doa4_doa2u_hooks.cpp)")
        try:
            got = statements(body(hook_lines, header))
        except LookupError as e:
            problems.append(f"{name}: {e}")
            continue
        if got != hook_statements(name):
            problems.append(f"{name}: statements {got!r}, expected {hook_statements(name)!r}")
    return problems


def block(lines, open_index):
    """The lines of the brace block whose opening line is lines[open_index] (ending with '{'), up to its closing line."""
    depth = 0
    for i in range(open_index, len(lines)):
        code = lines[i].split("//", 1)[0]
        depth += code.count("{") - code.count("}")
        if depth == 0:
            return list(range(open_index + 1, i))
    raise LookupError("unclosed block")


LOBBY_IF = ("if (doa4::colour_costumes::LobbyCostumeRoute(kind_, session, np_mode_, kDoa2uTestNp,",  # its two lines
            "doa4::rp::Get().mode == doa4::rp::Mode::kOnline)) {")
RUNTIME = os.path.join(SRC, "doa2u_runtime.cpp")
RUNTIME_H = os.path.join(SRC, "doa2u_runtime.h")
INSTALL_ID = re.compile(r"\bInstallPackages\s*\(")  # by identifier: InstallPackages(, doa2u::.., d2::.. alike
INSTALL_DEF = "InstallResult InstallPackages("  # its definition (doa2u_runtime.cpp) and declaration (doa2u_runtime.h)
CALL_SHAPES = (r"^(const\s+)?[\w:]+\s+\w+\s*=\s*doa4::doa2u::InstallAtStartUp\(.*\);$",
               r"^doa4::doa2u::InstallAtStartUp\(.*\);$")
SPLITS_CALL = "WriteSplitsAndCheck("
APPLY_CALL = "ApplyExcept("
START_DEF = "InstallResult InstallAtStartUp("  # its definition in doa2u_runtime.cpp
START_CALL = "doa4::doa2u::InstallAtStartUp("
LIBRARY_DEF = "void InstallLobbyCostumes("
LIBRARY_CALL = "InstallLobbyCostumes("


def lobby_ifs(lines):
    """The index of the first line of every LOBBY_IF; its block opens on the line after."""
    return [i for i in range(len(lines) - 1) if (code(lines[i]), code(lines[i + 1])) == LOBBY_IF]


def body_of(lines, first):
    """The body lines of the function whose definition starts at lines[first] (its '{' may close a later line)."""
    for i in range(first, len(lines)):
        if code(lines[i]).endswith("{"):
            return block(lines, i)
    raise LookupError("no opening brace")


def install_package_sites(src_texts):
    """(calls, definitions): every `InstallPackages(` by identifier in the code of src's lines (any qualification: plain,
    doa2u::, the runtime's d2:: alias), as (path, 1-based line) once per occurrence; lines whose code starts with the
    definition's or declaration's text are the second list."""
    calls, defs = [], []
    for path in sorted(src_texts):
        for n, line in enumerate(src_texts[path].split("\n"), 1):
            c = code(line)
            hits = len(INSTALL_ID.findall(c))
            if hits:
                (defs if c.startswith(INSTALL_DEF) else calls).extend([(path, n)] * hits)
    return calls, defs


def lambda_brace(before):
    """Whether a `{` opens a lambda body, from the code before it on its line: after stripping a trailing `-> T`,
    `mutable`, `noexcept` or `constexpr`, that code ends with `]` (`[&] {`) or with the `)` that closes a `(` directly
    after `]` (`[&](int x) {`). An `if (f([](..) {..})) {` or `if (checks[0](x)) {` brace is not one (Task 6b fix 1,
    review Minor 1; it replaced s5 finding 8's "`](` anywhere earlier on the line"). A lambda whose `{` opens on a line of
    its own is not recognised: its returns count as the function's own (fail-closed)."""
    s = re.sub(r"\s*->\s*[\w:<>,*&\s]+$", "", before.rstrip())
    while True:
        m = re.search(r"\s*\b(mutable|noexcept|constexpr)$", s)
        if not m:
            break
        s = s[: m.start()]
    if s.endswith("]]"):
        return False  # an attribute (`if (c) [[unlikely]] {`, `} else [[likely]] {`), never a capture (Task 6b fix 2)
    if s.endswith("]"):
        return True
    if not s.endswith(")"):
        return False
    depth = 0
    for j in range(len(s) - 1, -1, -1):
        if s[j] == ")":
            depth += 1
        elif s[j] == "(":
            depth -= 1
            if depth == 0:
                return s[:j].rstrip().endswith("]")
    return False


def early_returns(app_lines, library_body, call):
    """(returns, in_lambdas): the 0-based lines of InstallLobbyCostumes' own `return` statements before the call, and the
    lines of the returns there that sit inside a lambda: a brace block whose `{` lambda_brace() accepts (a one-line
    `[..](..) { return ..; }` included). Any other brace block (an if, a loop, a bare block) counts as the function's
    own."""
    stack, returns, in_lambdas = [], [], []
    for i in library_body:
        if i >= call:
            break
        c = code(app_lines[i])
        for m in re.finditer(r"[{}]|\breturn\b", c):
            if m.group() == "{":
                stack.append(lambda_brace(c[: m.start()]))
            elif m.group() == "}":
                if stack:
                    stack.pop()
            else:
                (in_lambdas if any(stack) else returns).append(i)
    return returns, in_lambdas


def startup_problems(app_lines, src_texts, info=None):
    """What is wrong with the start-up call's placement (ruling Q6.4a, which replaced Q1.6; Task 6b's four rules: the call's
    statement shape, no early return before it, InstallPackages by identifier, and its place between the split check
    and Apply). `info` (a dict), when given, receives what the rules matched."""
    problems = []
    info = {} if info is None else info
    calls, defs = install_package_sites(src_texts)
    info["install_calls"], info["install_defs"] = calls, defs
    if sorted(p for p, _ in defs) != sorted([RUNTIME, RUNTIME_H]):
        problems.append(f"InstallPackages definition and declaration lines: {defs!r}, expected one each in "
                        "doa2u_runtime.cpp and doa2u_runtime.h")
    if [p for p, _ in calls] != [RUNTIME]:
        problems.append(f"doa2u::InstallPackages call sites in src (by identifier): {calls!r}, expected one in "
                        "doa2u_runtime.cpp")
    runtime_lines = src_texts.get(RUNTIME, "").split("\n")
    defs = [i for i, line in enumerate(runtime_lines) if code(line).startswith(START_DEF) and code(line).endswith("{")]
    if len(defs) != 1:
        return problems + [f"{START_DEF} defined {len(defs)} times in doa2u_runtime.cpp (expected 1)"]
    if not any(INSTALL_ID.search(code(runtime_lines[i])) for i in body_of(runtime_lines, defs[0])):
        problems.append(f"{START_DEF} does not call InstallPackages")
    call_sites = [(p, t.count(START_CALL)) for p, t in src_texts.items() if START_CALL in t]
    if call_sites != [(APP, 1)]:
        return problems + [f"{START_CALL} call sites in src: {call_sites!r}, expected one in the app"]
    call = next(i for i, line in enumerate(app_lines) if START_CALL in line)
    library_defs = [i for i, line in enumerate(app_lines) if code(line).startswith(LIBRARY_DEF)]
    if len(library_defs) != 1:
        return problems + [f"{LIBRARY_DEF} defined {len(library_defs)} times (expected 1)"]
    library_body = body_of(app_lines, library_defs[0])
    if call not in library_body:
        return problems + ["the start-up call is not inside InstallLobbyCostumes"]
    indent = len(app_lines[call]) - len(app_lines[call].lstrip())
    want = len(app_lines[library_body[0]]) - len(app_lines[library_body[0]].lstrip())
    if indent != want:
        problems.append(f"the start-up call is nested in InstallLobbyCostumes (indent {indent}, its statements {want})")
    prev = [i for i in library_body if i < call and code(app_lines[i])]
    if prev and not code(app_lines[prev[-1]]).endswith((";", "}")):
        problems.append(f"the start-up call follows a line that does not end a statement: {app_lines[prev[-1]].strip()!r}")
    # (1) Statement shape, an allow-list: a declaration initialised by the call, or the call alone.
    if not any(re.match(shape, code(app_lines[call])) for shape in CALL_SHAPES):
        problems.append(f"the start-up call's statement shape is not allowed: {code(app_lines[call])!r}")
    # (2) No return of InstallLobbyCostumes itself before the call (a lambda's return does not count).
    returns, in_lambdas = early_returns(app_lines, library_body, call)
    info["returns_in_lambdas"] = [i + 1 for i in in_lambdas]
    if returns:
        problems.append(f"InstallLobbyCostumes returns before the start-up call (lines {[i + 1 for i in returns]})")
    # (4) Placement: after the split check, before Apply, each named once in the body.
    splits = [i for i in library_body for _ in range(code(app_lines[i]).count(SPLITS_CALL))]
    applies = [i for i in library_body for _ in range(code(app_lines[i]).count(APPLY_CALL))]
    info["placement"] = ([i + 1 for i in splits], call + 1, [i + 1 for i in applies])
    if len(splits) != 1 or len(applies) != 1 or not splits[0] < call < applies[0]:
        problems.append(f"the start-up call's placement: {SPLITS_CALL} at {[i + 1 for i in splits]}, the call at {call + 1}, "
                        f"{APPLY_CALL} at {[i + 1 for i in applies]} in InstallLobbyCostumes (expected each once, the call "
                        "between them)")
    named = sum(t.count(LIBRARY_CALL) for t in src_texts.values())
    if named != 2:  # its definition and its one call
        problems.append(f"InstallLobbyCostumes is named {named} times in src (expected its definition and one call)")
    lobby_calls = [i for i, line in enumerate(app_lines) if code(line).startswith(LIBRARY_CALL)]
    if len(lobby_calls) != 1 or not any(lobby_calls[0] in block(app_lines, i + 1) for i in lobby_ifs(app_lines)):
        problems.append("InstallLobbyCostumes is not called exactly once, inside the lobby-process block")
    return problems


def src_texts():
    out = {}
    for folder, _, files in os.walk(SRC):
        for f in files:
            if f.endswith((".cpp", ".h", ".inc")):
                path = os.path.join(folder, f)
                with open(path, encoding="utf-8", errors="replace") as fh:
                    out[path] = fh.read()
    return out


class CopiesMatchGenerated(unittest.TestCase):
    def setUp(self):
        self.assertTrue(os.path.isfile(COPIES), f"missing {COPIES}")
        self.our_lines = read_lines(COPIES)

    def pair(self, name):
        return generated_function(name), body(self.our_lines, copy_header(name))

    def test_each_copy_differs_only_by_marked_lines(self):
        for name in COPIED:
            with self.subTest(name=name):
                gen, ours = self.pair(name)
                problems = copy_problems(name, gen, ours)
                self.assertEqual(problems, [], "\n".join(problems))
                print(f"{name}: {len(ours)} lines, generated {len(gen)}, "
                      f"{sum(1 for l in ours if l.endswith(MARKER))} marker lines, the rest equal")

    def test_marker_lines_in_the_file(self):
        lines = [line for line in self.our_lines if "// doa2u" in line]
        self.assertEqual(len(lines), MARKERS, "\n".join(lines))
        self.assertEqual(sum(len(m) for m, _ in COPIED.values()), MARKERS)

    def test_each_replaced_line_is_in_the_generated_body(self):
        for name, (_, replaced) in COPIED.items():
            gen = generated_function(name)
            for line in replaced:
                self.assertIn(line, gen, name)

    # Controls on the real bodies: the rule is shown to fail on each kind of drift.
    def mutated(self, name, edit):
        gen, ours = self.pair(name)
        changed = list(ours)
        edit(changed)
        self.assertNotEqual(changed, ours)
        return copy_problems(name, gen, changed)

    def test_control_clean_copy_passes(self):
        for name in COPIED:
            gen, ours = self.pair(name)
            self.assertEqual(copy_problems(name, gen, list(ours)), [])

    def test_control_one_extra_changed_line_fails(self):
        def edit(ours):
            i = next(i for i, line in enumerate(ours) if line == "\tctx.r1.u32 = ea;")
            ours[i] = "\tctx.r1.u32 = ea + 0;"
        for name in COPIED:
            problems = self.mutated(name, edit)
            self.assertTrue(any("without the marker" in p for p in problems), (name, problems))

    def test_control_marker_line_removed_fails(self):
        def edit(ours):
            del ours[next(i for i, line in enumerate(ours) if line.endswith(MARKER))]
        for name in COPIED:
            self.assertNotEqual(self.mutated(name, edit), [], name)

    def test_control_marker_comment_dropped_fails(self):
        def edit(ours):
            i = next(i for i, line in enumerate(ours) if line.endswith(MARKER))
            ours[i] = ours[i][: -len(MARKER)]
        for name in COPIED:
            self.assertNotEqual(self.mutated(name, edit), [], name)

    def test_control_marked_line_moved_fails(self):
        def edit(ours):
            i = next(i for i, line in enumerate(ours) if line.endswith(MARKER))
            line = ours.pop(i)
            ours.insert(i + 2, line)
        for name in COPIED:
            self.assertNotEqual(self.mutated(name, edit), [], name)

    def test_control_generated_line_dropped_fails(self):
        def edit(ours):
            del ours[next(i for i, line in enumerate(ours) if line == "\tctx.r1.u32 = ea;")]
        for name in COPIED:
            problems = self.mutated(name, edit)
            self.assertTrue(any("dropped" in p for p in problems), (name, problems))


class HooksPinned(unittest.TestCase):
    def setUp(self):
        self.assertTrue(os.path.isfile(HOOKS), f"missing {HOOKS}")
        self.hook_lines = read_lines(HOOKS)
        self.src = src_texts()

    def test_fourteen_hooks_with_the_inert_guard_first(self):
        self.assertEqual(len(TARGETS), 14)
        problems = hook_problems(self.hook_lines, self.src)
        self.assertEqual(problems, [], "\n".join(problems))

    def edited(self, old, new):
        hits = [i for i, line in enumerate(self.hook_lines) if line.strip() == old]
        self.assertEqual(len(hits), 1, old)
        lines = list(self.hook_lines)
        if new is None:
            del lines[hits[0]]
        else:
            lines[hits[0]] = lines[hits[0]].replace(old, new)
        return hook_problems(lines, self.src)

    def test_control_guard_removed_fails(self):
        problems = self.edited(guard("sub_8233F708"), None)
        self.assertEqual(len(problems), 1, problems)
        self.assertTrue(problems[0].startswith("sub_8233F708:"), problems)

    def test_control_guard_after_the_scope_fails(self):
        problems = self.edited(WRAPPED["sub_8277E158"][0],
                               guard("sub_8277E158") + " " + WRAPPED["sub_8277E158"][0])
        self.assertNotEqual(problems, [])

    def test_control_copy_hook_calling_the_original_fails(self):
        problems = self.edited("doa4::doa2u_copy::CopyOf_sub_82783700(ctx, base);", "__imp__sub_82783700(ctx, base);")
        self.assertEqual(len(problems), 1, problems)

    def test_control_second_hook_elsewhere_fails(self):
        src = dict(self.src)
        src["elsewhere.cpp"] = "REX_HOOK_RAW(sub_82350598) {\n}\n"
        problems = hook_problems(self.hook_lines, src)
        self.assertEqual(len(problems), 1, problems)
        self.assertIn("hooked 2 times", problems[0])


class StartupCallInTheLobbyGate(unittest.TestCase):
    def setUp(self):
        self.app_lines = read_lines(APP)
        self.src = src_texts()

    def test_one_call_in_the_lobby_block(self):
        info = {}
        problems = startup_problems(self.app_lines, self.src, info)
        rel = lambda sites: [(os.path.relpath(p, ROOT).replace(os.sep, "/"), n) for p, n in sites]
        print(f"InstallPackages calls by identifier: {rel(info.get('install_calls', []))}; "
              f"definition/declaration lines: {rel(info.get('install_defs', []))}")
        print(f"returns before the call inside lambdas (excluded): {len(info.get('returns_in_lambdas', []))} at "
              f"{info.get('returns_in_lambdas')}; placement (splits, call, apply): {info.get('placement')}")
        self.assertEqual(problems, [], "\n".join(problems))

    def moved(self, edit):
        lines = list(self.app_lines)
        edit(lines)
        self.assertNotEqual(lines, self.app_lines)
        src = dict(self.src)
        src[APP] = "\n".join(lines)  # the counts over src see the edited app too
        return startup_problems(lines, src)

    def call_index(self, lines):
        hits = [i for i, line in enumerate(lines) if START_CALL in line]
        self.assertEqual(len(hits), 1)
        return hits[0]

    def test_control_second_call_fails(self):
        def edit(lines):
            i = self.call_index(lines)
            lines.insert(i, lines[i])
        problems = self.moved(edit)
        self.assertTrue(any("call sites" in p for p in problems), problems)

    def test_control_call_under_a_braceless_condition_fails(self):
        def edit(lines):
            i = self.call_index(lines)
            indent = lines[i][: len(lines[i]) - len(lines[i].lstrip())]
            lines.insert(i, indent + "if (session_.has_value())")
        problems = self.moved(edit)
        self.assertTrue(any("does not end a statement" in p for p in problems), problems)

    def test_control_call_nested_in_an_if_block_fails(self):
        def edit(lines):
            i = self.call_index(lines)
            indent = lines[i][: len(lines[i]) - len(lines[i].lstrip())]
            lines[i] = "  " + lines[i]
            lines.insert(i + 1, indent + "}")
            lines.insert(i, indent + "if (library_installed) {")
        problems = self.moved(edit)
        self.assertTrue(any("nested in InstallLobbyCostumes" in p for p in problems), problems)

    def test_control_call_outside_install_lobby_costumes_fails(self):
        def edit(lines):
            line = lines.pop(self.call_index(lines))
            gate = lobby_ifs(lines)[0]
            lines.insert(gate, line)
        problems = self.moved(edit)
        self.assertTrue(any("not inside InstallLobbyCostumes" in p for p in problems), problems)

    def test_control_install_lobby_costumes_outside_the_lobby_block_fails(self):
        def edit(lines):
            i = next(i for i, l in enumerate(lines) if code(l).startswith(LIBRARY_CALL))
            line = lines.pop(i)
            gate = lobby_ifs(lines)[0]
            lines.insert(gate, line)
        problems = self.moved(edit)
        self.assertTrue(any("inside the lobby-process block" in p for p in problems), problems)

    def test_control_install_called_elsewhere_fails(self):
        src = dict(self.src)
        src["elsewhere.cpp"] = "void f() { doa4::doa2u::InstallPackages({}); }\n"
        problems = startup_problems(self.app_lines, src)
        self.assertTrue(any("doa2u::InstallPackages call sites" in p for p in problems), problems)

    # Task 6b (6a review M1): the four rules' controls. Each fails by its own problem text.
    def call_replaced(self, text):
        def edit(lines):
            i = self.call_index(lines)
            lines[i] = lines[i][: len(lines[i]) - len(lines[i].lstrip())] + text
        return self.moved(edit)

    def test_control_call_in_a_ternary_fails(self):
        problems = self.call_replaced("const doa4::doa2u::InstallResult doa2u_result = vanilla ? doa4::doa2u::InstallResult{} : "
                                      "doa4::doa2u::InstallAtStartUp(UserData() / \"logs\", packages.files);")
        self.assertTrue(any("statement shape" in p for p in problems), problems)

    def test_control_call_under_a_same_line_if_fails(self):
        problems = self.call_replaced("if (!vanilla) doa4::doa2u::InstallAtStartUp(UserData() / \"logs\", packages.files);")
        self.assertTrue(any("statement shape" in p for p in problems), problems)

    def test_control_call_in_a_lambda_wrapper_fails(self):
        problems = self.call_replaced("const auto install = [&] { return doa4::doa2u::InstallAtStartUp(UserData() / \"logs\", "
                                      "packages.files); };")
        self.assertTrue(any("statement shape" in p for p in problems), problems)

    def early_return(self, added):
        def edit(lines):
            i = self.call_index(lines)
            indent = lines[i][: len(lines[i]) - len(lines[i].lstrip())]
            for k, line in enumerate(added):
                lines.insert(i - 3 + k, indent + line)
        return self.moved(edit)

    def test_control_early_return_three_lines_above_fails(self):
        problems = self.early_return(["if (vanilla) return;"])
        self.assertTrue(any("returns before the start-up call" in p for p in problems), problems)

    def test_control_early_return_in_an_if_block_fails(self):
        problems = self.early_return(["if (vanilla) {", "  return;", "}"])
        self.assertTrue(any("returns before the start-up call" in p for p in problems), problems)

    # Task 6b fix 1 (review Minor 1): an if whose condition holds a lambda, or a call through a subscript, is still the
    # function's own block.
    def test_control_early_return_in_an_if_with_a_lambda_condition_fails(self):
        problems = self.early_return(["if (std::none_of(extras.begin(), extras.end(), [](const auto& e) { return e.character < 30; })) {",
                                      "  return;", "}"])
        self.assertTrue(any("returns before the start-up call" in p for p in problems), problems)

    # Task 6b fix 2 (re-review F1): an attribute's `]]` before the brace is not a lambda capture.
    def test_control_early_return_in_an_if_with_an_attribute_fails(self):
        problems = self.early_return(["if (vanilla) [[unlikely]] {", "  return;", "}"])
        self.assertTrue(any("returns before the start-up call" in p for p in problems), problems)

    def test_control_early_return_in_an_else_with_an_attribute_fails(self):
        problems = self.early_return(["if (!vanilla) {", "} else [[likely]] {", "  return;", "}"])
        self.assertTrue(any("returns before the start-up call" in p for p in problems), problems)

    def test_control_early_return_in_an_if_with_an_indexed_call_fails(self):
        problems = self.early_return(["if (checks[0](extras)) {", "  return;", "}"])
        self.assertTrue(any("returns before the start-up call" in p for p in problems), problems)

    def runtime_call_added(self, statement):
        lines = self.src[RUNTIME].split("\n")
        i = next(i for i, line in enumerate(lines) if code(line) == "return doa4::doa2u::InstallPackages(packages);")
        lines.insert(i, "  " + statement)
        src = dict(self.src)
        src[RUNTIME] = "\n".join(lines)
        return startup_problems(self.app_lines, src)

    def test_control_unqualified_second_install_call_fails(self):
        problems = self.runtime_call_added("InstallPackages(packages);")
        self.assertTrue(any("InstallPackages call sites in src (by identifier)" in p for p in problems), problems)

    def test_control_third_definition_shaped_line_fails(self):
        # Task 6b fix 1 (review Minor 2): the definition/declaration lines are taken out of the call count; only this
        # check says there are exactly two of them.
        src = dict(self.src)
        src["elsewhere.cpp"] = "InstallResult InstallPackages(const std::vector<PackageFiles>& packages);\n"
        problems = startup_problems(self.app_lines, src)
        self.assertTrue(any("definition and declaration lines" in p for p in problems), problems)

    def test_control_alias_qualified_install_call_fails(self):
        problems = self.runtime_call_added("d2::InstallPackages(packages);")
        self.assertTrue(any("InstallPackages call sites in src (by identifier)" in p for p in problems), problems)

    def test_control_call_after_the_apply_block_fails(self):
        def edit(lines):
            line = lines.pop(self.call_index(lines))
            apply = next(i for i, l in enumerate(lines) if "ApplyExcept(" in code(l))
            opener = max(i for i in range(apply) if code(lines[i]) == "if (!extras.empty()) {")
            inside = block(lines, opener)
            self.assertIn(apply, inside)
            lines.insert(inside[-1] + 2, line)  # after the block's closing line
        problems = self.moved(edit)
        self.assertTrue(any("placement" in p for p in problems), problems)


if __name__ == "__main__":
    unittest.main(verbosity=2)
