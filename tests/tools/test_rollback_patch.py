"""Tests for tools/rollback_patch.py (rollback savestate core, Stage 3, T10a) on small synthetic trees.

  py -3 -I tests/tools/test_rollback_patch.py

Every test builds its own generated folder under a temporary root and runs the tool as a subprocess with an
expect override (ROLLBACK_PATCH_EXPECT), since the real counts are fixed in the tool. The real 90 files are never
used here; two read-only inputs are: the two header anchors are taken from this checkout's
generated/default/dead_or_alive_4_init.h by the test's own text rule (not the tool's), and the miss declaration
is read from the SDK's include/rex/savestate.h (REXSDK_DIR; it must be set, no folder is guessed).
ROLLBACK_PATCH_ONLY=<text> runs only the tests whose name holds the text.
"""
import hashlib
import importlib.util
import json
import os
import re
import shutil
import stat
import subprocess
import sys
import tempfile
import time
import traceback

sys.dont_write_bytecode = True  # the import of the tool must not leave tools/__pycache__ in the tree

HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.dirname(os.path.dirname(HERE))
TOOL = os.path.join(REPO, "tools", "rollback_patch.py")
REAL_HEADER = os.path.join(REPO, "generated", "default", "dead_or_alive_4_pch.h")
SDK = os.environ.get("REXSDK_DIR") or ""
SAVESTATE_H = os.path.join(SDK, "include", "rex", "savestate.h")
CRLF = "\r\n"
STAMP = "rollback_patch.stamp"
checks = 0
failures = 0


def check(cond, what):
    global checks, failures
    checks += 1
    if not cond:
        failures += 1
        print("FAIL", what, flush=True)


# The v0.13 store/load forms: class, line text after the TAB in a fixture, inserted check text (None for loads).
STORES = [
    ("store stvx", "simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(ctx.v1.u8, VECTOR_MASK_BE));",
     "REX_STORE_CHECK_ALIGNED(ea, 16); "),
    ("store dcbz", "memset((void*)REX_RAW_ADDR(ea), 0, 32);",
     "REX_STORE_CHECK_ALIGNED(ea, 32); "),
    ("store dcbzl", "memset((void*)REX_RAW_ADDR(ea), 0, 128);",
     "REX_STORE_CHECK_ALIGNED(ea, 128); "),
    ("store stwcx", "cr0.eq = reinterpret_cast<std::atomic<u32>*>(REX_RAW_ADDR(ea))->compare_exchange_strong(reserved.u32, __builtin_bswap32(ctx.r3.u32));",
     "REX_STORE_CHECK_ALIGNED(ea, 4); "),
    ("store stdcx", "cr0.eq = reinterpret_cast<std::atomic<u64>*>(REX_RAW_ADDR(ea))->compare_exchange_strong(reserved.u64, __builtin_bswap64(ctx.r3.u64));",
     "REX_STORE_CHECK_ALIGNED(ea, 8); "),
    ("store stvlx", "rex::ppc::simd::StoreVectorLeft(REX_RAW_ADDR(ea), ea, simde_mm_load_si128((simde__m128i*)ctx.v13.u8));",
     "REX_STORE_CHECK_ALIGNED(ea, 16); "),
    ("store stvrx", "rex::ppc::simd::StoreVectorRight(REX_RAW_ADDR(ea & ~0xF), ea, simde_mm_load_si128((simde__m128i*)ctx.v0.u8));",
     "REX_STORE_CHECK_ALIGNED(ea & ~0xF, 16); "),
    ("store stvp", "rex::ppc::simd::StoreVectorPair(REX_RAW_ADDR(ea), ea, REX_RAW_ADDR(temp.u32 & ~0xF), temp.u32, simde_mm_load_si128((simde__m128i*)ctx.v0.u8));",
     "REX_STORE_CHECK_ALIGNED(ea, 16); REX_STORE_CHECK_ALIGNED(temp.u32 & ~0xF, 16); "),
]
LOADS = [
    ("load vector", "simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), VECTOR_MASK_BE));"),
    ("load reserved u32", "reserved.u32 = *(u32*)REX_RAW_ADDR(ea);"),
    ("load reserved u64", "reserved.u64 = *(u64*)REX_RAW_ADDR(ea);"),
]
FORM = {k: (t, c) for k, t, c in STORES}
FORM.update({k: (t, None) for k, t in LOADS})
# Distinct counts per class, so a swapped class cannot keep every count right.
DIST = {"store stvx": 5, "store dcbz": 1, "store dcbzl": 2, "store stwcx": 3, "store stdcx": 4,
        "store stvlx": 2, "store stvrx": 1, "store stvp": 2,
        "load vector": 6, "load reserved u32": 1, "load reserved u64": 3}
SCALAR = {"REX_STORE_U8(": 2, "REX_STORE_U16(": 3, "REX_STORE_U32(": 5, "REX_STORE_U64(": 1,
          "REX_STACK_STORE_U8(": 1, "REX_STACK_STORE_U16(": 2, "REX_STACK_STORE_U32(": 4, "REX_STACK_STORE_U64(": 1,
          "REX_MM_STORE_U8(": 1, "REX_MM_STORE_U16(": 0, "REX_MM_STORE_U32(": 2, "REX_MM_STORE_U64(": 0}


def ins(n):
    return f"REX_STORE_CHECK_ALIGNED(ea, {n}); "


def recomp_name(i):
    return f"dead_or_alive_4_recomp.{i}.cpp"


def base_expect(nfiles):
    e = {"recomp files": nfiles}
    e.update(SCALAR)
    e["REX_STORE_CHECK_ALIGNED("] = 0
    e["REX_STORE_STACK_U"] = 0
    e["REX_RAW_ADDR( lines"] = sum(DIST.values())
    e.update(DIST)
    return e


def recomp_pair(classes, extra_in=(), extra_out=None):
    """(input text, expected copy text) of one recomp file holding the given classes, all CRLF."""
    a = ["#include \"dead_or_alive_4_init.h\"", "", "DEFINE_REX_FUNC(sub_82000000) {", "\tREX_FUNC_PROLOGUE();",
         "\tuint32_t ea{};"]
    b = list(a)
    for k in classes:
        text, chk = FORM[k]
        a += ["\t// some op", "\tea = ctx.r11.u32;", "\t" + text]
        b += ["\t// some op", "\tea = ctx.r11.u32;", "\t" + (chk if chk else "") + text]
    a += list(extra_in)
    b += list(extra_in if extra_out is None else extra_out)
    a += ["\treturn;", "}", ""]
    b += ["\treturn;", "}", ""]
    return CRLF.join(a), CRLF.join(b)


def scalar_lines():
    out = []
    for key, n in SCALAR.items():
        for _ in range(n):
            out.append("\t" + key + "ea, ctx.r3.u32);")
    out.append("\tMY_REX_STORE_U32(ea, 1);")  # preceded by an identifier character: no row counts it
    return out


def real_anchor_lines():
    """The three anchors, cut from the checkout's real header by this test's own rule (text, not line numbers)."""
    with open(REAL_HEADER, "rb") as f:
        lines = f.read().decode("latin-1").replace("\r\n", "\n").split("\n")
    i = next(n for n, x in enumerate(lines) if x.startswith("#define REX_STORE_U8(x, y)"))
    scalar = lines[i:i + 8]
    st = next(n for n, x in enumerate(lines) if x.startswith("#define REX_STACK_STORE_U8(x, y)"))
    stack = lines[st:st + 4]
    j = next(n for n, x in enumerate(lines) if x.startswith("#define REX_MM_STORE_U8(addr, val)"))
    k = next(n for n, x in enumerate(lines) if x.startswith("#define REX_MM_STORE_U64(addr, val)"))
    while "while (0)" not in lines[k]:
        k += 1
    return scalar, stack, lines[j:k + 1]


def header_text(eol="\r\n", mode="ok"):
    scalar, stack, mmio = real_anchor_lines()
    top = ["// Generated by rexglue", "#pragma once", "", "#define REX_RAW_ADDR(x) (base + static_cast<u32>(x))", ""]
    mid1 = ["", "#define REX_STACK_ADDR(x) (base + static_cast<u32>(x))", ""]
    mid2 = ["", "#define REX_GPU_LOAD32(addr) 0", ""]
    end = ["", "#define REX_MM_LOAD_U8(addr) 0", "// a 'quoted' line comment", ""]
    if mode == "scalar missing":
        scalar = []
    if mode == "stack missing":
        stack = []
    if mode == "mmio missing":
        mmio = []
    if mode == "scalar doubled":
        mid1 = mid1 + scalar + [""]
    if mode == "stack doubled":
        mid2 = mid2 + stack + [""]
    if mode == "mmio doubled":
        end = end + mmio + [""]
    if mode == "scalar in comment":
        scalar = ["/*"] + scalar + ["*/"]
    if mode == "stack in comment":
        stack = ["/*"] + stack + ["*/"]
    if mode == "mmio in comment":
        mmio = ["/*"] + mmio + ["*/"]
    if mode == "order swapped":  # each anchor once, outside any comment, but MMIO first
        return eol.join(top + mmio + mid1 + stack + mid2 + scalar + end)
    return eol.join(top + scalar + mid1 + stack + mid2 + mmio + end)


def build(root, files, header=None, others=None):
    """Writes a generated folder: files = {name: text} for recomp files; returns its path."""
    gen = os.path.join(root, "gen")
    os.makedirs(gen)
    for name, text in files.items():
        with open(os.path.join(gen, name), "wb") as f:
            f.write(text.encode("latin-1"))
    with open(os.path.join(gen, "dead_or_alive_4_pch.h"), "wb") as f:
        f.write((header if header is not None else header_text()).encode("latin-1"))
    for name, data in (others or other_files()).items():
        with open(os.path.join(gen, name), "wb") as f:
            f.write(data)
    return gen


def other_files():
    # Bytes a text-mode or canonicalising copy would change: lone LF, lone CR, CRLF, a non-ASCII byte, no final break.
    return {"dead_or_alive_4_init.h": b"#pragma once\r\n#include \"dead_or_alive_4_pch.h\"\r\n",
            "dead_or_alive_4_init.cpp": b"// init\nint a;\r\nint b;\rint c; // \xe9\n",
            "dead_or_alive_4_register.cpp": b"\xef\xbb\xbf// register\r\n\r\nvoid r() {}",
            "sources.cmake": b"set(GENERATED_SOURCES\n    ${CMAKE_CURRENT_LIST_DIR}/dead_or_alive_4_init.cpp\n)\n"}


def standard(root, extra_in=(), extra_out=None):
    """Two recomp files splitting the classes, plus scalar stores; returns (gen, expected copies)."""
    c0 = [k for k in DIST for _ in range(DIST[k])]
    first, second = c0[: len(c0) // 2], c0[len(c0) // 2:]
    i0, o0 = recomp_pair(first, scalar_lines())
    i1, o1 = recomp_pair(second, extra_in, extra_out)
    gen = build(root, {recomp_name(0): i0, recomp_name(1): i1})
    return gen, {recomp_name(0): o0.encode("latin-1"), recomp_name(1): o1.encode("latin-1")}


def write_expect(root, expect, name="expect.json"):
    p = os.path.join(root, name)
    with open(p, "w", encoding="ascii") as f:
        json.dump(expect, f)
    return p


def run(gen, out, expect_path=None):
    env = dict(os.environ)
    env.pop("ROLLBACK_PATCH_EXPECT", None)
    if expect_path:
        env["ROLLBACK_PATCH_EXPECT"] = expect_path
    p = subprocess.run([sys.executable, "-I", TOOL, gen, out], capture_output=True, env=env)
    text = (p.stdout + p.stderr).decode("utf-8", "replace").replace("\r\n", "\n")
    lines = [x for x in text.split("\n") if x]
    return p.returncode, lines


def last(lines):
    return lines[-1] if lines else ""


def refused(code, lines, needle, what):
    check(code == 2 and last(lines).startswith("patch REFUSED:") and needle in last(lines),
          f"{what}: expected exit 2 and 'patch REFUSED: ...{needle}...', got exit {code}, last line {last(lines)!r}")


def ok(code, lines, what):
    check(code == 0 and last(lines).startswith("patch ok: "), f"{what}: expected exit 0 and 'patch ok: ', got exit {code}, "
          f"last line {last(lines)!r}")


def snapshot(folder):
    if not os.path.isdir(folder):
        return None
    out = {}
    for name in sorted(os.listdir(folder)):
        p = os.path.join(folder, name)
        if os.path.isfile(p):
            with open(p, "rb") as f:
                out[name] = hashlib.sha256(f.read()).hexdigest()
        else:
            out[name] = "<dir>"
    return out


def read(p):
    with open(p, "rb") as f:
        return f.read()


def all_names(n):
    return [recomp_name(i) for i in range(n)] + ["dead_or_alive_4_pch.h", "dead_or_alive_4_init.h",
                                                 "dead_or_alive_4_init.cpp", "dead_or_alive_4_register.cpp",
                                                 "sources.cmake"]


# ---------------------------------------------------------------- (a) the five store forms, the three loads


def test_a_store_forms(root):
    gen, want = standard(root)
    out = os.path.join(root, "out", "generated", "default")
    exp = write_expect(root, base_expect(2))
    code, lines = run(gen, out, exp)
    ok(code, lines, "(a) standard fixture")
    check(lines[:1] == [f"expect override: {exp}"], f"(a) first line names the override, got {lines[:1]}")
    for name, data in want.items():
        got = read(os.path.join(out, name)) if os.path.isfile(os.path.join(out, name)) else b""
        check(got == data, f"(a) {name}: copy equals the independently built expected copy")
    both = b"".join(read(os.path.join(out, n)) for n in want if os.path.isfile(os.path.join(out, n)))
    for k, text, chk in STORES:
        line = ("\t" + chk + text + CRLF).encode()
        check(both.count(line) == DIST[k], f"(a) {k}: {DIST[k]} lines 'TAB + check + form + CRLF', got {both.count(line)}")
        wrong = (chk + "\t" + text).encode()  # the check before the TAB
        check(wrong not in both, f"(a) {k}: no check placed before the TAB")
    for k, text in LOADS:
        plain = ("\t" + text + CRLF).encode()
        check(both.count(plain) == DIST[k], f"(a) {k}: {DIST[k]} lines left as they were, got {both.count(plain)}")
    want_checks = sum(DIST[k] * chk.count("REX_STORE_CHECK_ALIGNED(") for k, _, chk in STORES)
    check(both.count(b"REX_STORE_CHECK_ALIGNED(") == want_checks,
          "(a) checks inserted = store lines only (loads and scalar stores get none)")
    stamp = os.path.join(out, STAMP)
    check(os.path.isfile(stamp) and read(stamp).decode().strip() == last(lines)[len("patch ok: "):].strip(),
          "(a) the stamp holds the counts line of 'patch ok'")


# ---------------------------------------------------------------- (b) one census row off by one refuses, naming it


def test_b_census_rows(root):
    gen, _ = standard(root)
    base = base_expect(2)
    for row in base:
        e = dict(base)
        e[row] += 1
        out = os.path.join(root, "out_" + hashlib.sha1(row.encode()).hexdigest()[:8])
        code, lines = run(gen, out, write_expect(root, e, "e_" + hashlib.sha1(row.encode()).hexdigest()[:8] + ".json"))
        refused(code, lines, f'census row "{row}": expected {e[row]}, found {base[row]}', f"(b) row {row} + 1")
        check(not os.path.exists(out), f"(b) row {row} + 1: out dir not created")


def test_b_already_patched_marks(root):
    marks = [("REX_STORE_CHECK_ALIGNED(", "\tREX_STORE_CHECK_ALIGNED(ea, 4); ea = 0;"),
             ("REX_STORE_STACK_U", "\tREX_STORE_STACK_U32(ea, ctx.r3.u32);")]
    for n, (row, line) in enumerate(marks):
        sub = os.path.join(root, str(n))
        gen, _ = standard(sub, extra_in=[line])
        out = os.path.join(sub, "out")
        code, lines = run(gen, out, write_expect(sub, base_expect(2)))
        refused(code, lines, f'census row "{row}": expected 0, found 1', f"(b) an input holding {row}")


def test_b_override_malformed(root):
    gen, _ = standard(root)
    e = base_expect(2)
    del e["store dcbz"]
    code, lines = run(gen, os.path.join(root, "out"), write_expect(root, e))
    refused(code, lines, "rows differ from the tool's: missing ['store dcbz'], unknown []", "(b) an override missing a row")
    check(lines[:1] and lines[0].startswith("expect override: "), "(b) the override line comes first even on a refusal")
    # An override that cannot be read: a path that does not exist, and a file that is not JSON.
    for tag, path in (("absent", os.path.join(root, "no_such_expect.json")),
                      ("not JSON", write_expect(root, {}, "bad.json"))):
        if tag == "not JSON":
            with open(path, "wb") as f:
                f.write(b"{not json")
        out = os.path.join(root, "out_" + tag.replace(" ", "_"))
        code, lines = run(gen, out, path)
        refused(code, lines, f"expect override {path}: cannot be read: ", f"(b) an override that cannot be read ({tag})")
        check(not os.path.exists(out), f"(b) unreadable override ({tag}): out dir not created")


def test_b_file_set(root):
    sub = os.path.join(root, "gap")
    gen, _ = standard(sub)
    os.rename(os.path.join(gen, recomp_name(1)), os.path.join(gen, recomp_name(2)))
    code, lines = run(gen, os.path.join(sub, "out"), write_expect(sub, base_expect(2)))
    refused(code, lines, f"missing input file(s): ['{recomp_name(1)}']", "(b) a gap in the recomp numbering names the missing file")
    sub = os.path.join(root, "extra")
    gen, _ = standard(sub)
    with open(os.path.join(gen, "notes.txt"), "wb") as f:
        f.write(b"x")
    code, lines = run(gen, os.path.join(sub, "out"), write_expect(sub, base_expect(2)))
    refused(code, lines, "unexpected file(s) in the generated dir: ['notes.txt']", "(b) an extra file in the generated dir")
    sub = os.path.join(root, "missing")
    gen, _ = standard(sub)
    os.remove(os.path.join(gen, "sources.cmake"))
    code, lines = run(gen, os.path.join(sub, "out"), write_expect(sub, base_expect(2)))
    refused(code, lines, "missing input file(s): ['sources.cmake']", "(b) a missing other file")


# ---------------------------------------------------------------- (c) comments and strings are never sites


def test_c_comments_and_strings(root):
    stvx = FORM["store stvx"][0]
    dcbz = FORM["store dcbz"][0]
    dead = [
        "/*",
        "\t" + stvx,  # TAB + a store prefix inside a /* */ block that spans lines: the case that matters
        "\tREX_STORE_U32(ea, 1);",
        "*/",
        "\tea = 0; // " + dcbz,  # after //
        "\t// note \\",  # a // comment continued onto the next line by a backslash
        "\t" + dcbz,
        "\tconst char* s = \"" + dcbz + "\";",  # inside a string literal
        "\tconst char* t = \"a\\",  # a string continued onto the next line
        "\t" + stvx + "\";",
        "\tea = 1; /* " + stvx + " */ ea = 2;",
    ]
    live = ["\t" + stvx]  # the same text on a real code line
    gen, want = standard(root, extra_in=dead + live, extra_out=dead + ["\t" + ins(16) + stvx])
    e = base_expect(2)
    e["store stvx"] += 1
    e["REX_RAW_ADDR( lines"] += 1
    out = os.path.join(root, "out")
    code, lines = run(gen, out, write_expect(root, e))
    ok(code, lines, "(c) comment fixture: only the code line counted (override counts it once)")
    got = read(os.path.join(out, recomp_name(1))) if os.path.isfile(os.path.join(out, recomp_name(1))) else b""
    check(got == want[recomp_name(1)], "(c) copy equals expected: commented and string text untouched, the code line patched")
    for d in dead:
        if "REX_RAW_ADDR" in d:
            check(("\r\n" + d + "\r\n").encode() in got, f"(c) not patched: {d[:60]!r}")
    check(("\t" + ins(16) + stvx + "\r\n").encode() in got, "(c) the same text on a code line is patched")


def test_c_unterminated_comment_refuses(root):
    gen, _ = standard(root, extra_in=["/* never closed"])
    code, lines = run(gen, os.path.join(root, "out"), write_expect(root, base_expect(2)))
    refused(code, lines, "unterminated", "(c) an unterminated block comment refuses")


def test_c_unterminated_literals_refuse(root):
    # Each line is otherwise harmless (no site, no row), so a tool that does not refuse it ends in 'patch ok'.
    rows = [("string", "\tconst char* s = \"never closed;", '"'),
            ("character", "\tchar c = 'x;", "'")]
    for n, (tag, line, q) in enumerate(rows):
        sub = os.path.join(root, str(n))
        gen, _ = standard(sub, extra_in=[line])
        lineno = read(os.path.join(gen, recomp_name(1))).decode("latin-1").split("\r\n").index(line) + 1
        out = os.path.join(sub, "out")
        code, lines = run(gen, out, write_expect(sub, base_expect(2)))
        refused(code, lines, f"{recomp_name(1)}:{lineno}: unterminated comment or literal ({q})",
                f"(c) an unterminated {tag} literal refuses, naming file, line and the quote")
        check(not os.path.exists(out), f"(c) unterminated {tag} literal: nothing written")


# ---------------------------------------------------------------- (d) line endings and line counts


def test_d_line_endings(root):
    gen, _ = standard(root)
    out = os.path.join(root, "out")
    code, lines = run(gen, out, write_expect(root, base_expect(2)))
    ok(code, lines, "(d) standard fixture")
    for i in range(2):
        a = read(os.path.join(gen, recomp_name(i)))
        b = read(os.path.join(out, recomp_name(i))) if os.path.isfile(os.path.join(out, recomp_name(i))) else b""
        check(a.count(b"\r") == b.count(b"\r") and a.count(b"\n") == b.count(b"\n"),
              f"(d) {recomp_name(i)}: CR and LF counts unchanged")
        check(len(a.split(b"\n")) == len(b.split(b"\n")), f"(d) {recomp_name(i)}: line count unchanged")
        check(a != b, f"(d) {recomp_name(i)}: the file was changed (a fixture with sites)")


def test_d_lone_lf_refuses(root):
    gen, _ = standard(root)
    p = os.path.join(gen, recomp_name(1))
    data = read(p)
    k = data.index(b"\r\n")
    with open(p, "wb") as f:
        f.write(data[:k] + data[k + 1:])  # one line now ends in a lone LF
    out = os.path.join(root, "out")
    code, lines = run(gen, out, write_expect(root, base_expect(2)))
    refused(code, lines, recomp_name(1) + ": mixed line endings", "(d) a lone-LF line in CRLF file refuses")
    check(not os.path.exists(out), "(d) mixed line endings: nothing written")


# ---------------------------------------------------------------- (e) the header


def sdk_miss_declaration():
    """savestate.h's two declaration lines, exact (indent included); only the line ending is dropped (the SDK is LF)."""
    if not os.path.isfile(SAVESTATE_H):
        raise FileNotFoundError(f"{SAVESTATE_H}: set REXSDK_DIR to the SDK checkout this tree builds with")
    with open(SAVESTATE_H, "rb") as f:
        lines = f.read().decode("latin-1").replace("\r\n", "\n").split("\n")
    k = [n for n, x in enumerate(lines)
         if x.startswith('extern "C" REX_SAVESTATE_API __attribute__((preserve_all, cold, noinline)) void rex_savestate_miss(')]
    return lines[k[0]:k[0] + 2] if len(k) == 1 else []


def header_checks(root, eol, tag):
    gen, _ = standard(root)
    hdr = header_text(eol)
    with open(os.path.join(gen, "dead_or_alive_4_pch.h"), "wb") as f:
        f.write(hdr.encode("latin-1"))
    out = os.path.join(root, "out")
    code, lines = run(gen, out, write_expect(root, base_expect(2)))
    ok(code, lines, f"(e) {tag} header")
    p = os.path.join(out, "dead_or_alive_4_pch.h")
    copy = read(p).decode("latin-1") if os.path.isfile(p) else ""
    scalar, stack, mmio = real_anchor_lines()
    s_old, st_old, m_old = eol.join(scalar) + eol, eol.join(stack) + eol, eol.join(mmio) + eol
    i, st_i, j = hdr.find(s_old), hdr.find(st_old), hdr.find(m_old)
    check(i > 0 and st_i > i and j > st_i, f"(e) {tag}: fixture holds all three anchors in order")
    check(copy.startswith(hdr[:i]) and copy.endswith(hdr[j + len(m_old):]), f"(e) {tag}: text before and after the blocks unchanged")
    check(hdr[i + len(s_old):st_i] in copy and hdr[st_i + len(st_old):j] in copy, f"(e) {tag}: text between the blocks unchanged")
    check(s_old not in copy and m_old not in copy and "REX_STACK_STORE_U8(x, y) (*reinterpret_cast<u8*>" in copy,
          f"(e) {tag}: unchecked scalar/MMIO forms are gone; stack forms kept unchecked non-volatile (Mode 2)")
    if eol == "\r\n":
        check(copy.count("\n") == copy.count("\r\n") == copy.count("\r"), f"(e) {tag}: all CRLF kept")
    else:
        check("\r" not in copy and copy.count("\n") > 0, f"(e) {tag}: LF kept, no CR added")
    lines_c = copy.split(eol)
    avx = [n for n, x in enumerate(lines_c) if x == "#if defined(__AVX__)"]
    check(len(avx) == 1, f"(e) {tag}: one '#if defined(__AVX__)', got {len(avx)}")
    if len(avx) == 1:
        n = avx[0]
        check(lines_c[n + 1].startswith("#error") and "xmm0" in lines_c[n + 1] and "xmm5" in lines_c[n + 1]
              and "-march=x86-64-v2" in lines_c[n + 1] and lines_c[n + 2] == "#endif",
              f"(e) {tag}: #error naming xmm0-xmm5 and -march=x86-64-v2 under __AVX__, then #endif")
    sdk = sdk_miss_declaration()
    k = [n for n, x in enumerate(lines_c) if x.startswith('extern "C"')]
    mine = lines_c[k[0]:k[0] + 2] if len(k) == 1 else []
    check(len(sdk) == 2 and mine == sdk,
          f"(e) {tag}: the copy's two declaration lines equal savestate.h's byte for byte (line ending aside): "
          f"{mine!r} vs {sdk!r}")
    check(copy.count('extern "C"') == 1, f"(e) {tag}: one extern declaration")
    check(copy.count("base - 0x100000") == 2, f"(e) {tag}: both tests read the map at base - 0x100000")
    check("DOA4_STORE_CHECK" not in copy and "RexStoreMiss" not in copy, f"(e) {tag}: no DOA4_STORE_CHECK, no RexStoreMiss")
    check(copy.count("rex_savestate_miss(address, size);") == 2, f"(e) {tag}: both tests call rex_savestate_miss")
    check(copy.count("#define REX_STORE_CHECK(x, n) RexStoreCheck(base, static_cast<u32>(x), (n))") == 1
          and copy.count("#define REX_STORE_CHECK_ALIGNED(x, n) RexStoreCheckAligned(base, static_cast<u32>(x), (n))") == 1,
          f"(e) {tag}: the two check macros once each")
    for w, form in (("8", "REX_STORE_CHECK_ALIGNED(_sa, 1)"), ("16", "REX_STORE_CHECK(_sa, 2)"),
                    ("32", "REX_STORE_CHECK(_sa, 4)"), ("64", "REX_STORE_CHECK(_sa, 8)")):
        d = [x for x in lines_c if x.startswith(f"#define REX_STORE_U{w}(")]
        check(len(d) == 1 and form in d[0] and d[0].index(form) < d[0].index(f"*reinterpret_cast<u{w}*"),
              f"(e) {tag}: REX_STORE_U{w} tests ({form}) before its non-volatile write")
        dl = [x for x in lines_c if x.startswith(f"#define REX_LOAD_U{w}(")]
        check(len(dl) == 1 and f"*reinterpret_cast<const u{w}*" in dl[0],
              f"(e) {tag}: REX_LOAD_U{w} is non-volatile")
        ds = [x for x in lines_c if x.startswith(f"#define REX_STACK_STORE_U{w}(")]
        check(len(ds) == 1 and "REX_STORE_CHECK" not in ds[0] and f"*reinterpret_cast<u{w}*" in ds[0],
              f"(e) {tag}: REX_STACK_STORE_U{w} is Mode 2 unchecked non-volatile (direct stack save in HostBlock)")
    for w, form in (("8", "REX_STORE_CHECK_ALIGNED(_mmio_addr, 1);"), ("16", "REX_STORE_CHECK(_mmio_addr, 2);"),
                    ("32", "REX_STORE_CHECK(_mmio_addr, 4);"), ("64", "REX_STORE_CHECK(_mmio_addr, 8);")):
        s = copy.find(f"#define REX_MM_STORE_U{w}(addr, val)")
        e = copy.find("while (0)", s)
        body = copy[s:e] if s >= 0 and e > s else ""
        el = body.find("} else {")
        check(body.count(form) == 1 and el > 0 and el < body.find(form) < body.find("*reinterpret_cast<volatile")
              and body.find("IsMMIOBlockAddress") < el,
              f"(e) {tag}: REX_MM_STORE_U{w} tests ({form}) on the non-MMIO branch, before its write")
        if w == "64":
            check(body.count("MMIOStore32(") == 2 and "_mmio_addr + 4" in body, f"(e) {tag}: U64's two-word MMIO path kept")
    for word in ("tarball/doa4-recomp", "runtime/ppc_overrides.h", "GPL-3.0", "written by tools/rollback_patch.py",
                 "never edit by hand"):
        check(word in copy, f"(e) {tag}: the block's comment names {word!r}")
    s = copy.find("#if defined(__AVX__)")
    check(0 <= copy.find("tarball/doa4-recomp") < s < copy.find('extern "C"') < copy.find("RexStoreCheck(")
          < copy.find("#define REX_STORE_CHECK(") < copy.find("#define REX_STORE_U8("), f"(e) {tag}: block order as in rule (d)")


def test_e_header_crlf(root):
    header_checks(root, "\r\n", "CRLF")


def test_e_header_lf(root):
    header_checks(root, "\n", "LF")


def test_e_anchor_refusals(root):
    rows = [("scalar missing", "REX_STORE_U8..U64", "found 0"), ("scalar doubled", "REX_STORE_U8..U64", "found 2"),
            ("scalar in comment", "REX_STORE_U8..U64", "comment"),
            ("stack missing", "REX_STACK_STORE_U8..U64", "found 0"), ("stack doubled", "REX_STACK_STORE_U8..U64", "found 2"),
            ("stack in comment", "REX_STACK_STORE_U8..U64", "comment"),
            ("mmio missing", "REX_MM_STORE_U8..U64", "found 0"),
            ("mmio doubled", "REX_MM_STORE_U8..U64", "found 2"), ("mmio in comment", "REX_MM_STORE_U8..U64", "comment")]
    for n, (mode, anchor, why) in enumerate(rows):
        sub = os.path.join(root, str(n))
        gen, _ = standard(sub)
        with open(os.path.join(gen, "dead_or_alive_4_pch.h"), "wb") as f:
            f.write(header_text("\r\n", mode).encode("latin-1"))
        out = os.path.join(sub, "out")
        code, lines = run(gen, out, write_expect(sub, base_expect(2)))
        refused(code, lines, f'anchor "{anchor}"', f"(e) {mode}")
        check(why in last(lines), f"(e) {mode}: the refusal says {why!r}: {last(lines)!r}")
        check(not os.path.exists(out), f"(e) {mode}: nothing written")
    # All anchors once and outside comments, but in the wrong order.
    sub = os.path.join(root, "order")
    gen, _ = standard(sub)
    hdr = header_text("\r\n", "order swapped")
    scalar, _, mmio = real_anchor_lines()
    check(0 <= hdr.find("\r\n".join(mmio)) < hdr.find("\r\n".join(scalar)), "(e) order swapped: fixture holds MMIO first")
    with open(os.path.join(gen, "dead_or_alive_4_pch.h"), "wb") as f:
        f.write(hdr.encode("latin-1"))
    out = os.path.join(sub, "out")
    code, lines = run(gen, out, write_expect(sub, base_expect(2)))
    refused(code, lines, "dead_or_alive_4_pch.h: anchors are out of order",
            "(e) anchors in the wrong order")
    check(not os.path.exists(out), "(e) anchors in the wrong order: nothing written")


# ---------------------------------------------------------------- (f) the other three files


def test_f_byte_copies(root):
    gen, _ = standard(root)
    out = os.path.join(root, "out")
    code, lines = run(gen, out, write_expect(root, base_expect(2)))
    ok(code, lines, "(f) standard fixture")
    for name, data in other_files().items():
        p = os.path.join(out, name)
        check(os.path.isfile(p) and read(p) == data, f"(f) {name} copied byte for byte")
    check(sorted(os.listdir(out)) == sorted(all_names(2) + [STAMP]) if os.path.isdir(out) else False,
          "(f) the out dir holds the 2 + 4 files and the stamp, nothing else")


# ---------------------------------------------------------------- (g) re-runs


def test_g_rerun_writes_only_the_stamp(root):
    gen, _ = standard(root)
    out = os.path.join(root, "out")
    exp = write_expect(root, base_expect(2))
    code, lines = run(gen, out, exp)
    ok(code, lines, "(g) first run")
    if code != 0:
        return  # nothing to re-run over (the failed first run is this test's FAIL)
    first = {n: read(os.path.join(out, n)) for n in all_names(2) if os.path.isfile(os.path.join(out, n))}
    old_ns = 1_600_000_000 * 10**9  # an old time a rewrite cannot keep
    for n in all_names(2) + [STAMP]:
        if os.path.isfile(os.path.join(out, n)):
            os.utime(os.path.join(out, n), ns=(old_ns, old_ns))
    code, lines = run(gen, out, exp)
    ok(code, lines, "(g) second run")
    for n in all_names(2):
        p = os.path.join(out, n)
        check(os.path.isfile(p) and os.stat(p).st_mtime_ns == old_ns, f"(g) second run left {n} unwritten (mtime kept)")
        check(os.path.isfile(p) and read(p) == first.get(n), f"(g) second run: {n} bytes the same")
    p = os.path.join(out, STAMP)
    check(os.path.isfile(p) and os.stat(p).st_mtime_ns != old_ns, "(g) second run rewrote the stamp")
    check(not any("rewritten" in x for x in lines), "(g) second run reports no rewrite")
    # An edited copy is rewritten and reported, the others are left alone.
    victim = os.path.join(out, recomp_name(1))
    with open(victim, "ab") as f:
        f.write(b"// edited\r\n")
    os.utime(victim, ns=(old_ns, old_ns))
    code, lines = run(gen, out, exp)
    ok(code, lines, "(g) run after an edit")
    check(read(victim) == first.get(recomp_name(1)), "(g) the edited copy is rewritten to the tool's bytes")
    check(any("rewritten" in x and recomp_name(1) in x for x in lines[:-1]), "(g) the rewrite is reported before 'patch ok'")
    for n in all_names(2):
        if n != recomp_name(1):
            check(os.stat(os.path.join(out, n)).st_mtime_ns == old_ns, f"(g) after the edit run, {n} left unwritten")


# ---------------------------------------------------------------- (h) paths and the out dir's state


def test_h_out_dir_paths(root):
    gen, _ = standard(root)
    exp = write_expect(root, base_expect(2))
    before = snapshot(gen)
    cases = [("same", gen, "out dir is the generated dir"),
             ("inside", os.path.join(gen, "sub", "out"), "out dir is inside the generated dir"),
             ("holds", root, "generated dir is inside the out dir"),
             ("same, case", gen.upper() if os.name == "nt" else gen, "out dir is the generated dir")]
    for tag, out, why in cases:
        code, lines = run(gen, out, exp)
        refused(code, lines, why, f"(h) {tag}")
        check(snapshot(gen) == before, f"(h) {tag}: the input tree's bytes and listing unchanged")
    check(not os.path.exists(os.path.join(gen, "sub")), "(h) inside: the out dir was not created")


def test_h_out_dir_extra_file(root):
    gen, _ = standard(root)
    out = os.path.join(root, "out")
    os.makedirs(out)
    with open(os.path.join(out, "old_notes.txt"), "wb") as f:
        f.write(b"x")
    code, lines = run(gen, out, write_expect(root, base_expect(2)))
    refused(code, lines, "old_notes.txt", "(h) an extra file in the out dir")
    check(os.listdir(out) == ["old_notes.txt"], "(h) extra file: nothing written")


def test_h_stale_temp_removed(root):
    gen, _ = standard(root)
    out = os.path.join(root, "out")
    os.makedirs(out)
    tmp = os.path.join(out, "dead_or_alive_4_init.h.rbp-tmp")
    with open(tmp, "wb") as f:
        f.write(b"half")
    code, lines = run(gen, out, write_expect(root, base_expect(2)))
    ok(code, lines, "(h) a stale temp file")
    check(not os.path.exists(tmp), "(h) the stale temp file is removed")
    check(any("dead_or_alive_4_init.h.rbp-tmp" in x and "removed" in x for x in lines), "(h) its removal is reported")
    # A stale temp beside a complete copy: this run writes only the stamp, so no write of the same name consumes it.
    first = snapshot(out)
    tmp = os.path.join(out, "sources.cmake.rbp-tmp")
    with open(tmp, "wb") as f:
        f.write(b"half")
    code, lines = run(gen, out, write_expect(root, base_expect(2)))
    ok(code, lines, "(h) a stale temp beside a complete copy")
    check(not os.path.exists(tmp), "(h) the stale temp beside a complete copy is removed")
    check(any("sources.cmake.rbp-tmp" in x and "removed" in x for x in lines), "(h) that removal is reported")
    after = snapshot(out)
    check(first is not None and after is not None and {k: v for k, v in after.items() if k != STAMP}
          == {k: v for k, v in first.items() if k != STAMP}, "(h) the copy is unchanged by that run")


def test_h_foreign_temp_refused(root):
    # A file with the temp suffix whose stem is none of the 90 names nor the stamp is not ours: refuse, never remove.
    gen, _ = standard(root)
    out = os.path.join(root, "out")
    os.makedirs(out)
    foreign = os.path.join(out, "foreign.rbp-tmp")
    with open(foreign, "wb") as f:
        f.write(b"someone else's")
    code, lines = run(gen, out, write_expect(root, base_expect(2)))
    refused(code, lines, "out dir holds other files (stale state): ['foreign.rbp-tmp']", "(h) a foreign .rbp-tmp file")
    check(os.path.isfile(foreign) and read(foreign) == b"someone else's", "(h) the foreign .rbp-tmp file is still there")
    check(os.listdir(out) == ["foreign.rbp-tmp"], "(h) foreign .rbp-tmp: nothing written")


def test_h_write_phase_read_and_remove_failures(root):
    """Every read and remove of the write phase refuses (exit 2) instead of a traceback, after a good run."""
    if os.name != "nt":
        print("SKIPPED test_h_write_phase_read_and_remove_failures: its fixtures (a read-only file resists os.remove, "
              "a byte-range lock fails a read) are Windows behaviour")
        return
    import msvcrt

    def good_run(sub):
        gen, _ = standard(sub)
        out = os.path.join(sub, "out")
        exp = write_expect(sub, base_expect(2))
        code, lines = run(gen, out, exp)
        ok(code, lines, f"(h) {os.path.basename(sub)}: first run")
        check(os.path.isfile(os.path.join(out, STAMP)), f"(h) {os.path.basename(sub)}: the first run left a stamp")
        return gen, out, exp

    # A stale temp file the tool cannot remove (read-only).
    gen, out, exp = good_run(os.path.join(root, "stale"))
    tmp = os.path.join(out, "dead_or_alive_4_init.h.rbp-tmp")
    with open(tmp, "wb") as f:
        f.write(b"half")
    os.chmod(tmp, stat.S_IREAD)
    try:
        code, lines = run(gen, out, exp)
    finally:
        os.chmod(tmp, stat.S_IREAD | stat.S_IWRITE)
    refused(code, lines, "cannot remove stale temp file dead_or_alive_4_init.h.rbp-tmp: ", "(h) a stale temp that resists removal")
    check(not os.path.exists(os.path.join(out, STAMP)), "(h) stale temp not removed: no stamp left")
    check(os.path.isfile(tmp) and read(tmp) == b"half", "(h) stale temp not removed: it is still there, untouched")
    # An existing target the tool cannot read (a byte-range lock held by this process).
    gen, out, exp = good_run(os.path.join(root, "locked"))
    victim = os.path.join(out, recomp_name(1))
    before = read(victim)
    with open(victim, "r+b") as f:
        msvcrt.locking(f.fileno(), msvcrt.LK_NBLCK, len(before))
        try:
            code, lines = run(gen, out, exp)
        finally:
            f.seek(0)
            msvcrt.locking(f.fileno(), msvcrt.LK_UNLCK, len(before))
    refused(code, lines, f"cannot read existing target {recomp_name(1)}: ", "(h) an existing target that cannot be read")
    check(not os.path.exists(os.path.join(out, STAMP)), "(h) unreadable target: no stamp left")
    check(read(victim) == before, "(h) unreadable target: its bytes unchanged")
    # An old stamp the tool cannot remove (read-only): refused, and nothing else is written.
    gen, out, exp = good_run(os.path.join(root, "stamp"))
    st = os.path.join(out, STAMP)
    first = snapshot(out)
    os.chmod(st, stat.S_IREAD)
    try:
        code, lines = run(gen, out, exp)
    finally:
        os.chmod(st, stat.S_IREAD | stat.S_IWRITE)
    refused(code, lines, f"cannot remove old stamp {STAMP}: ", "(h) an old stamp that resists removal")
    check(snapshot(out) == first, "(h) old stamp not removed: the out dir is unchanged")


# ---------------------------------------------------------------- (i) the whole population of REX_RAW_ADDR(


def test_i_population(root):
    rows = [("no class", "\tfoo((void*)REX_RAW_ADDR(ea));", "matches no class"),
            ("two uses", "\tmemcpy((void*)REX_RAW_ADDR(ea), (void*)REX_RAW_ADDR(ea2), 4);", "2 uses"),
            ("two TABs", "\t\t" + FORM["store dcbz"][0], "exactly one TAB"),
            ("spaces", "    " + FORM["store dcbz"][0], "exactly one TAB")]
    for n, (tag, line, why) in enumerate(rows):
        sub = os.path.join(root, str(n))
        gen, _ = standard(sub, extra_in=[line])
        e = base_expect(2)
        e["REX_RAW_ADDR( lines"] += 1
        text = read(os.path.join(gen, recomp_name(1))).decode("latin-1").split("\r\n")
        lineno = text.index(line) + 1
        out = os.path.join(sub, "out")
        code, lines = run(gen, out, write_expect(sub, e))
        refused(code, lines, f"{recomp_name(1)}:{lineno}:", f"(i) {tag}: names file and line")
        check(why in last(lines), f"(i) {tag}: the refusal says {why!r}: {last(lines)!r}")
        check(not os.path.exists(out), f"(i) {tag}: nothing written")


# ---------------------------------------------------------------- (j) a failed rename midway


def test_j_failed_rename_leaves_whole_files(root):
    gen, _ = standard(root)
    out = os.path.join(root, "out")
    exp = write_expect(root, base_expect(2))
    code, lines = run(gen, out, exp)
    ok(code, lines, "(j) first run")
    if code != 0:
        return  # no copy to break (the failed first run is this test's FAIL)
    new = {n: read(os.path.join(out, n)) for n in all_names(2) if os.path.isfile(os.path.join(out, n))}
    old = dict(new)
    for n in (recomp_name(0), recomp_name(1)):  # two copies differ, so two renames are due; the second fails
        old[n] = new.get(n, b"") + b"// edited\r\n"
        with open(os.path.join(out, n), "wb") as f:
            f.write(old[n])
    ro = os.path.join(out, recomp_name(1))
    os.chmod(ro, stat.S_IREAD)
    try:
        code, lines = run(gen, out, exp)
    finally:
        os.chmod(ro, stat.S_IREAD | stat.S_IWRITE)
    refused(code, lines, f"write failed at {recomp_name(1)}", "(j) the second rename fails")
    for n in all_names(2):
        p = os.path.join(out, n)
        got = read(p) if os.path.isfile(p) else None
        check(got is not None and len(got) > 0 and got in (old.get(n), new.get(n)), f"(j) {n}: old bytes or new bytes")
    check(read(os.path.join(out, recomp_name(0))) == new.get(recomp_name(0)), "(j) the first rename landed")
    check(read(ro) == old[recomp_name(1)], "(j) the failed target keeps its old bytes")
    left = sorted(x for x in os.listdir(out) if x not in all_names(2))
    check(left == [], f"(j) no temp file and no stamp left after the failure, found {left}")


# ---------------------------------------------------------------- (k) the remaining refusal branches, each by its reason


def test_k_other_refusals(root):
    rows = []

    def header_case(tag, text, why):
        rows.append((tag, lambda gen, out: open(os.path.join(gen, "dead_or_alive_4_pch.h"), "wb").write(text), why))

    crlf = header_text("\r\n")
    header_case("mixed header endings", (crlf + "\n// lone LF line\n").encode("latin-1"), "mixed line endings")
    header_case("DOA4_STORE_CHECK in the header", (crlf + "\r\n#define DOA4_STORE_CHECK 1\r\n").encode("latin-1"),
                "DOA4_STORE_CHECK")
    s0 = real_anchor_lines()[0][0]
    header_case("anchor not at a line start", crlf.replace(s0, "int x; " + s0, 1).encode("latin-1"), "does not start a line")

    def out_is_file(gen, out):
        with open(out, "wb") as f:
            f.write(b"x")
    rows.append(("out dir is a file", out_is_file, "out dir is not a directory"))

    def target_is_dir(gen, out):
        os.makedirs(os.path.join(out, "sources.cmake"))
    rows.append(("a target name is a directory", target_is_dir, "other files"))
    for n, (tag, prep, why) in enumerate(rows):
        sub = os.path.join(root, str(n))
        gen, _ = standard(sub)
        out = os.path.join(sub, "out")
        prep(gen, out)
        before = snapshot(out) if os.path.isdir(out) else None
        code, lines = run(gen, out, write_expect(sub, base_expect(2)))
        refused(code, lines, why, f"(k) {tag}")
        check(not os.path.isdir(out) or snapshot(out) == before, f"(k) {tag}: nothing written")
    sub = os.path.join(root, "bad_value")
    gen, _ = standard(sub)
    e = base_expect(2)
    e["store dcbz"] = "1"
    code, lines = run(gen, os.path.join(sub, "out"), write_expect(sub, e))
    refused(code, lines, 'row "store dcbz" is not a count', "(k) an override value that is not a count")
    p = subprocess.run([sys.executable, "-I", TOOL], capture_output=True)
    text = p.stdout.decode("utf-8", "replace").strip().splitlines()
    check(p.returncode == 2 and text[-1:] == ["patch REFUSED: usage: rollback_patch.py <generated dir> <out dir>"],
          f"(k) no arguments: usage refusal, got exit {p.returncode} {text[-1:]}")


# ---------------------------------------------------------------- the real table, pinned against the brief


def test_default_table(root):
    spec = importlib.util.spec_from_file_location("rollback_patch", TOOL)
    mod = importlib.util.module_from_spec(spec)
    try:
        spec.loader.exec_module(mod)
    except SystemExit:
        pass
    want = {
        "recomp files": 168,
        "REX_STORE_U8(": 14094, "REX_STORE_U16(": 7682, "REX_STORE_U32(": 115465, "REX_STORE_U64(": 9029,
        "REX_STACK_STORE_U8(": 4995, "REX_STACK_STORE_U16(": 2582, "REX_STACK_STORE_U32(": 121081, "REX_STACK_STORE_U64(": 16006,
        "REX_MM_STORE_U8(": 0, "REX_MM_STORE_U16(": 0, "REX_MM_STORE_U32(": 2, "REX_MM_STORE_U64(": 0,
        "REX_STORE_CHECK_ALIGNED(": 0, "REX_STORE_STACK_U": 0,
        "REX_RAW_ADDR( lines": 103939,
        "store stvx": 32697, "store dcbz": 0, "store dcbzl": 71, "store stwcx": 63, "store stdcx": 4,
        "store stvlx": 221, "store stvrx": 53, "store stvp": 11,
        "load vector": 70768, "load reserved u32": 49, "load reserved u64": 2,
    }
    check(getattr(mod, "EXPECT", None) == want, "the tool's built-in expectations equal the brief's tables (a) and (b)")


# ---------------------------------------------------------------- --src-file mode (0.3.9 copied recomp files)


def run_src_file(src_path, out_path, exp_raw, exp_stvx):
    p = subprocess.run([sys.executable, "-I", TOOL, "--src-file", src_path, out_path, str(exp_raw), str(exp_stvx)],
                       capture_output=True)
    text = p.stdout.decode("utf-8", "replace") + p.stderr.decode("utf-8", "replace")
    return p.returncode, [ln.rstrip("\r") for ln in text.splitlines()]


def test_src_file_patches_stvx_and_preserves_load_vector(root):
    stvx = FORM["store stvx"][0]
    lv = FORM["load vector"][0]
    src = os.path.join(root, "in.cpp")
    out = os.path.join(root, "sub", "out.cpp")
    body = ("void f() {\r\n"
            "\t" + lv + "\r\n"
            "\t" + stvx + "\r\n"
            "}\r\n").encode("ascii")
    with open(src, "wb") as f:
        f.write(body)
    code, lines = run_src_file(src, out, 2, 1)
    check(code == 0 and last(lines).startswith("patch src ok: "),
          f"--src-file valid fixture: exit {code} last={last(lines)!r}")
    got = read(out) if os.path.isfile(out) else b""
    want = ("void f() {\r\n"
            "\t" + lv + "\r\n"
            "\t" + ins(16) + stvx + "\r\n"
            "}\r\n").encode("ascii")
    check(got == want, "--src-file inserts REX_STORE_CHECK_ALIGNED(ea, 16) on stvx only and keeps load vector")
    check(read(src) == body, "--src-file leaves input file untouched")
    # Second run is idempotent: mtime stays identical
    os.utime(out, (1000000000, 1000000000))
    code2, lines2 = run_src_file(src, out, 2, 1)
    check(code2 == 0 and int(os.path.getmtime(out)) == 1000000000,
          f"--src-file idempotent second run keeps mtime: exit {code2} mtime={os.path.getmtime(out)}")


def test_src_file_refuses_unknown_raw_addr_and_count_mismatch(root):
    stvx = FORM["store stvx"][0]
    # Unknown REX_RAW_ADDR form
    bad = os.path.join(root, "bad.cpp")
    out = os.path.join(root, "bad_out.cpp")
    with open(bad, "wb") as f:
        f.write(b"void f() {\r\n\t*(uint32_t*)REX_RAW_ADDR(ea) = 1;\r\n}\r\n")
    code, lines = run_src_file(bad, out, 1, 0)
    refused(code, lines, "matches no class", "--src-file refuses unrecognized REX_RAW_ADDR form")
    check(not os.path.exists(out), "--src-file unknown form: out file not written")
    # Count mismatch
    good = os.path.join(root, "good.cpp")
    out2 = os.path.join(root, "good_out.cpp")
    with open(good, "wb") as f:
        f.write(("void f() {\r\n\t" + stvx + "\r\n}\r\n").encode("ascii"))
    code, lines = run_src_file(good, out2, 1, 2)
    refused(code, lines, "store stvx", "--src-file refuses wrong store stvx count")
    check(not os.path.exists(out2), "--src-file count mismatch: out file not written")
    # Out equals in
    code, lines = run_src_file(good, good, 1, 1)
    refused(code, lines, "same file", "--src-file refuses out == in")
    # Uniform LF (Linux checkout) succeeds and preserves LF; mixed CRLF/LF refuses
    lf_src = os.path.join(root, "lf_good.cpp")
    lf_out = os.path.join(root, "lf_out.cpp")
    with open(lf_src, "wb") as f:
        f.write(("void f() {\n\t" + stvx + "\n}\n").encode("ascii"))
    code, lines = run_src_file(lf_src, lf_out, 1, 1)
    check(code == 0 and last(lines).startswith("patch src ok: "), f"--src-file uniform LF succeeds: exit {code}")
    check(read(lf_out) == ("void f() {\n\t" + ins(16) + stvx + "\n}\n").encode("ascii"),
          "--src-file uniform LF inserts check and preserves LF")
    mix_src = os.path.join(root, "mix_bad.cpp")
    mix_out = os.path.join(root, "mix_out.cpp")
    with open(mix_src, "wb") as f:
        f.write(("void f() {\r\n\t" + stvx + "\n}\r\n").encode("ascii"))
    code, lines = run_src_file(mix_src, mix_out, 1, 1)
    refused(code, lines, "mixed line endings", "--src-file refuses mixed CRLF/LF")


def test_src_file_real_doa2u_and_rp_gap(root):
    cases = [
        ("src/doa4_doa2u_copies.cpp", 128, 38),
        ("src/retail/rp_gap.cpp", 8, 2),
    ]
    for rel, exp_raw, exp_stvx in cases:
        src = os.path.join(REPO, rel.replace("/", os.sep))
        before = read(src)
        out = os.path.join(root, rel.replace("/", os.sep))
        code, lines = run_src_file(src, out, exp_raw, exp_stvx)
        check(code == 0 and last(lines).startswith("patch src ok: "),
              f"--src-file real {rel}: exit {code} last={last(lines)!r}")
        check(read(src) == before, f"--src-file real {rel}: original file untouched")
        got = read(out) if os.path.isfile(out) else b""
        check(got.count(b"REX_STORE_CHECK_ALIGNED(ea, 16); ") == exp_stvx,
              f"--src-file real {rel}: inserted {exp_stvx} checks (got {got.count(b'REX_STORE_CHECK_ALIGNED(ea, 16); ')})")


def test_l_inline_save_rest(root):
    extra_in = [
        "\t__savegprlr_29(ctx, base);",
        "\t__savefpr_30(ctx, base);",
        "\t// __savegprlr_29(ctx, base);",
        "\t__restfpr_30(ctx, base);",
        "\t__restgprlr_29(ctx, base);",
    ]
    extra_out = [
        "\trb_inline::__savegprlr_29(ctx, base);",
        "\trb_inline::__savefpr_30(ctx, base);",
        "\t// __savegprlr_29(ctx, base);",
        "\trb_inline::__restfpr_30(ctx, base);",
        "\trb_inline::__restgprlr_29(ctx, base);",
    ]
    gen, want = standard(root, extra_in=extra_in, extra_out=extra_out)
    out = os.path.join(root, "out")
    code, lines = run(gen, out, write_expect(root, base_expect(2)))
    ok(code, lines, "(l) inline save/rest fixture")
    got = read(os.path.join(out, recomp_name(1)))
    check(got == want[recomp_name(1)], "(l) direct save/rest calls redirected to rb_inline::; comments untouched")
    hdr = read(os.path.join(out, "dead_or_alive_4_pch.h")).decode("latin-1")
    check("namespace rb_inline {" in hdr, "(l) pch defines namespace rb_inline")
    for prefix in ("__savegprlr_", "__restgprlr_", "__savefpr_", "__restfpr_"):
        for n in range(14, 32):
            check(f"inline void {prefix}{n}(" in hdr, f"(l) pch defines rb_inline::{prefix}{n}")


def test_m_flush_mode_elision(root):
    extra_in = [
        "DEFINE_REX_FUNC(sub_82000001) {",
        "\tctx.fpscr.DisableFlushMode();",
        "\ttemp.u32 = REX_LOAD_U32(ctx.r3.u32 + 0);",
        "\tctx.f0.f64 = f64(temp.f32);",
        "\tctx.f1.f64 = ctx.f0.f64;",
        "\ttemp.f32 = f32(ctx.f1.f64);",
        "\tctx.fpscr.SetFlushMode(ctx.vscr.nj);",
        "\tctx.fpscr.DisableFlushModeUnconditional();",
        "\tctx.f2.f64 = f64(temp.f32);",
        "\tctx.f3.f64 = ctx.f2.f64 + ctx.f1.f64;",
        "\treturn;",
        "}",
    ]
    extra_out = [
        "DEFINE_REX_FUNC(sub_82000001) {",
        "\t/* flush-elided */",
        "\ttemp.u32 = REX_LOAD_U32(ctx.r3.u32 + 0);",
        "\tctx.f0.f64 = rb_inline::lfs_f32_to_f64(temp.u32);",
        "\tctx.f1.f64 = ctx.f0.f64;",
        "\ttemp.f32 = rb_inline::stfs_f64_to_f32(ctx, ctx.f1.f64);",
        "\tctx.fpscr.EnableFlushMode();",
        "\tctx.fpscr.DisableFlushModeUnconditional();",
        "\tctx.f2.f64 = f64(temp.f32);",
        "\tctx.f3.f64 = ctx.f2.f64 + ctx.f1.f64;",
        "\treturn;",
        "}",
    ]
    gen, want = standard(root, extra_in=extra_in, extra_out=extra_out)
    out = os.path.join(root, "out")
    code, lines = run(gen, out, write_expect(root, base_expect(2)))
    ok(code, lines, "(m) flush mode elision fixture")
    got = read(os.path.join(out, recomp_name(1)))
    check(got == want[recomp_name(1)], "(m) safe DisableFlushMode elided, unsafe kept, SetFlushMode->EnableFlushMode")
    hdr = read(os.path.join(out, "dead_or_alive_4_pch.h")).decode("latin-1")
    check("inline double lfs_f32_to_f64(" in hdr and "inline float stfs_f64_to_f32(" in hdr,
          "(m) pch defines subnormal-safe lfs/stfs helpers")


def main():
    tests = [(n, f) for n, f in sorted(globals().items()) if n.startswith("test_") and callable(f)]
    only = os.environ.get("ROLLBACK_PATCH_ONLY")
    if only:
        tests = [(n, f) for n, f in tests if only in n]
        print(f"ROLLBACK_PATCH_ONLY={only}: {len(tests)} tests")
    for name, fn in tests:
        root = tempfile.mkdtemp(prefix="rbpatch_")
        try:
            fn(root)
        except Exception:
            global failures
            failures += 1
            print("FAIL", name, "raised:", flush=True)
            traceback.print_exc()
        finally:
            for dirpath, _, files in os.walk(root):
                for f in files:
                    try:
                        os.chmod(os.path.join(dirpath, f), stat.S_IREAD | stat.S_IWRITE)
                    except OSError:
                        pass
            shutil.rmtree(root, ignore_errors=True)
    print(f"{checks} checks, {failures} failures")
    sys.exit(1 if failures else 0)


if __name__ == "__main__":
    main()
