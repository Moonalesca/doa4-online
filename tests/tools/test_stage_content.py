"""Content guard for the DOA2U stage work: no number table, picture or sound of the games may enter a commit.

The converted stages are the player's own game content. Our code reads them from the player's files, so what looks like
their data is a mistake until somebody says otherwise in ALLOWED, with its size, a reason and the hash of its text. Three rules
look for it in the added lines of every commit of a range (a table that was added and removed again stays in the history):

  arrays   more than 16 numbers in one array, under the watched names; judged as the array stands at that commit
  calls    more than 16 numbers in the calls of one function that follow each other, under the watched names: a table can be
           written as joint(3, 0.5f, ...); joint(4, ...); up to 3 other statements between two calls do not end it
  blocks   added lines that are mostly numbers, hex or base64, however they are written, in every text file

Binary files and absolute paths of somebody's own PC are reported in every file as well.

Tests:  py -3 -I tests/tools/test_stage_content.py -v
Guard:  py -3 -I tests/tools/test_stage_content.py --range A..B [--exclude REF ...] [--repo DIR]
        exit 0 clean, 1 one line per hit (commit, file, line, name, reason), 2 the check could not be made.

This file is watched by its own guard, so the fixtures below are built at run time.
"""

import argparse
import base64
import collections
import contextlib
import fnmatch
import hashlib
import io
import os
import re
import subprocess
import sys
import tempfile
import unittest
from unittest import mock

ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), "..", ".."))

# (path in the repository, name of the hit) -> {count: (why it is ours, hashes), ...}. A hit of another count, or with another
# text, is reported again; its line ends with the hash that belongs here, once somebody has looked at it. Several hashes are of
# several commits. The name is the table's, the function's for calls, or "(numbers)" for a block, "(binary)" for a file (count:
# bytes), "(path)" (count: lines with one).
# In parts, because no list in this file may hold more than 16 numbers either.
ALLOWED_TESTS = {
    ("tests/tools/test_stage_content.py", "(path)"): {
        2: ("made-up paths in the tests of the first version, e50aa9cc",
             "e2719cc1828b"),
    },
    ("tests/tools/test_stage_tables.py", "SAMPLE"): {
        20: ("types and sizes of the made-up motion file",
             "77dee6713b7e"),
    },
    ("tests/tools/test_stage_tables.py", "BAD_FILES"): {
        98: ("types, sizes and offsets of damaged made-up motion files",
             "8e58dc37750b"),
        106: ("the same, with two files that are too wide",
             "d9cd9d3dface"),
    },
    ("tests/tools/test_stage_tables.py", "places"): {
        58: ("addresses and offsets where the test changes a byte, no values",
             "7fa21637e975"),
        80: ("the same, for seven more tables",
             "1dac35e7f3bc"),
    },
    ("tests/tools/test_stage_convert.py", "made_up"): {
        35: ("shapes and simple rules of made-up tables, no value of the game",
             "82cf16ccfed2"),
    },
    ("tests/tools/test_stage_convert.py", "made_up_files"): {
        36: ("how many parts and pictures the made-up stages have",
             "c3ed1efb92e2"),
    },
    ("tests/tools/test_stage_convert.py", "island"): {
        22: ("which picture a made-up part has, where the converter looks for certain ones",
             "0eddf2679117"),
    },
    ("tests/tools/test_stage_convert.py", "rabbit_damage"): {
        23: ("places of the damage in a made-up model, and sizes",
             "05f3e89eb050"),
    },
    ("tests/tools/test_stage_convert.py", "wrong"): {
        30: ("sizes of damaged packed files",
             "0c069d7f26b8"),
    },
}
ALLOWED_CALLS = {
    ("tests/host/doa2u_stage_motion_host_test.cpp", "push_back"): {
        20: ("types and sizes of the tables of a made-up motion file",
             "f7ef58b4243b"),
    },
    ("tests/host/doa2u_stage_motion_host_test.cpp", "PutEntry"): {
        30: ("types, sizes and offsets of damaged made-up motion files",
             "bb723db76b95"),
    },
    ("tests/host/doa2u_stage_pack_host_test.cpp", "CHECK"): {
        21: ("sizes of made-up packed files that must not open",
             "2d6ccafa9658"),
    },
    ("tests/host/doa2u_stage_tables_host_test.cpp", "AddShorts"): {
        27: ("how many poses and points the made-up animals have, no value of the game",
             "efb7726711df"),
    },
    ("tests/tools/test_stage_convert.py", "assertEqual"): {
        26: ("made-up samples of a sound, before and after",
             "80f4175e7dee"),
    },
    ("tests/tools/test_stage_convert.py", "check_alphas"): {
        26: ("numbers of made-up pictures and which rule each one needs",
             "53542f7d0799"),
    },
    ("tests/tools/test_stage_upscale.py", "assertEqual"): {
        52: ("sizes of made-up pictures, and how many go into one batch",
             "4ca59af7e851"),
        19: ("sizes of batches of made-up pictures",
             "5e22e904219a"),
    },
    ("tools/doa2u_importer/stages/convert.py", "append"): {
        34: ("which part and picture becomes which moving mesh of ours, Frozen Peaks: part numbers, our own marks, scale and light",
             "933c392a1f10"),
        56: ("the same, New Zack Island",
             "f237c1c4852b 4b388d8bbebc 9af44b36350e"),
        133: ("the same, the Aquarium",
             "fa579ef88eeb 51cbcfc5a104"),
    },
    ("tools/doa2u_importer/stages/doa2u_stage.py", "update"): {
        23: ("part numbers chosen by us: which parts fade with which wall",
             "41045cc4dfcd"),
    },
    ("tools/doa2u_importer/stages/doa4_stage.py", "extend"): {
        28: ("layout of the points of our meshes: offsets and format codes",
             "c67a349367c4"),
    },
}
ALLOWED_GAME = {
    ("src/doa4_doa2u_stage_pack.h", "kLayouts"): {
        20: ("column widths of the five layouts of our own packed file",
             "c0b34c523e39"),
    },
    ("src/doa4_doa2u_stages.cpp", "kOrbits"): {
        180: ("circles of the 20 gulls, made by us; the game has two flocks and other radii",
             "5d46695c5ebe"),
    },
    ("src/doa4_doa2u_stages.cpp", "kSeaSpecs"): {
        26: ("our own list: which buffer a moving animal has and how many copies",
             "1c06d16e31c0"),
    },
    ("src/doa4_doa2u_stages.cpp", "(numbers)"): {
        86: ("declarations of buffer addresses, all set to 0",
             "7f9ca7f42b07"),
        195: ("the function that sets those and the other buffers back to 0",
             "858cc5b5a075"),
        53: ("the same function, after a declaration in between",
             "9cf92518b815"),
        205: ("the code that finds each particle buffer, by our own tags and sizes",
             "fe1fbee9753e"),
        50: ("kSeaSpecs again, as a block",
             "08dedd271a55"),
    },
}
ALLOWED_CONVERTER = {
    ("tools/doa2u_importer/stages/sounds.py", "SOUNDS"): {
        48: ("which wave is which sound of ours, with loudness and fade chosen by us",
             "58f332842c5b"),
    },
    ("tools/doa2u_importer/stages/sounds.py", "IMA_STEP"): {
        89: ("step sizes of IMA ADPCM, a published constant of the format",
             "a18b1fd18445"),
    },
    ("tools/doa2u_importer/stages/sounds.py", "(numbers)"): {
        92: ("IMA_STEP again, as a block",
             "d556eace53a3"),
    },
    ("tools/doa2u_importer/stages/doa2u_stage.py", "bc_instanced_templates"): {
        32: ("part numbers chosen by us (which parts of the stage are left out or drawn elsewhere)",
             "e1bd54caed76"),
        35: ("the same, Frozen Peaks above",
             "5f049f19ee70 38a534ffa406"),
        30: ("the same, the Aquarium",
             "3143d7266050"),
    },
    ("tools/doa2u_importer/stages/doa2u_stage.py", "STAGE_LIT_PARAMS"): {
        40: ("light of our materials, chosen by eye",
             "f881f6efc944"),
    },
    ("tools/doa2u_importer/stages/doa4_stage.py", "bumpy"): {
        20: ("layout of the points of our normal-mapped meshes: offsets and format codes",
             "8ebcc405ca50"),
    },
    ("tools/doa2u_importer/stages/doa4_stage.py", "(numbers)"): {
        167: ("the function that writes a material, field by field",
             "3775dcc6c552"),
    },
    ("tools/doa2u_importer/stages/floor.py", "faces"): {
        36: ("corner numbers of the 12 triangles of a box",
             "1ab35950b563"),
    },
    ("tools/doa2u_importer/stages/moving.py", "(numbers)"): {
        59: ("the function that unpacks DXT1",
             "13d2d8892235"),
    },
    ("tools/doa2u_importer/data/expected_stages.json", "(whole file)"): {
        32: ("the sizes of the files we make, and the version",
             "3dad6d4295b0 42b8979a03f2"),
    },
    ("tools/doa2u_importer/data/expected_stages.json", "(numbers)"): {
        229: ("the same sizes, and SHA-256 values in hex",
             "4c03345a293d 836bd5552c87"),
    },
}
ALLOWED_UPSCALED = {
    ("tools/doa2u_importer/stages/hd_bc.py", "TILING_TIDS"): {
        25: ("picture numbers chosen by us: they repeat",
             "cfb35510107d"),
    },
    ("tools/doa2u_importer/stages/hd_bc.py", "NORMAL_MAP_SPECS"): {
        35: ("picture numbers chosen by us, with the size and strength of the normal maps we make",
             "8e2d05a52726"),
    },
    ("tools/doa2u_importer/stages/hd_bc.py", "dyn_tids"): {
        19: ("picture numbers chosen by us: they are on moving parts",
             "992dc589aca9"),
    },
    ("tools/doa2u_importer/stages/hd_bc.py", "nmat"): {
        20: ("light of our own material, chosen by eye",
             "b42359ed3152"),
        17: ("the same, for normal-mapped parts",
             "a534669a6615"),
    },
    ("tools/doa2u_importer/stages/hd_bc.py", "(numbers)"): {
        190: ("the functions that unpack and pack DXT1 to DXT5",
             "02aacc8cb0ff"),
    },
    ("tools/doa2u_importer/stages/hd_gl.py", "GL1_TILING"): {
        22: ("picture numbers chosen by us: they repeat",
             "2e8b57e2c742"),
    },
    ("tools/doa2u_importer/stages/hd_gl.py", "GL2_TILING"): {
        21: ("picture numbers chosen by us: they repeat",
             "d290eaeeae6a"),
    },
    ("tools/doa2u_importer/stages/hd_gl.py", "GL1_NORMAL_SPECS"): {
        52: ("picture numbers chosen by us, with the strength and size of the normal maps we make",
             "dcd749afdd7c"),
    },
    ("tools/doa2u_importer/stages/hd_gl.py", "GL2_NORMAL_SPECS"): {
        56: ("the same, for the lower level",
             "76ef10ff7f80"),
    },
    ("tools/doa2u_importer/stages/hd_sea.py", "SEA_TILING"): {
        21: ("picture numbers chosen by us: they repeat",
             "2618c45c3661"),
    },
}
ALLOWED = {**ALLOWED_TESTS, **ALLOWED_CALLS, **ALLOWED_GAME, **ALLOWED_CONVERTER, **ALLOWED_UPSCALED}

# Arrays are looked for here; everything else in every file.
WATCHED = ("*stage*", "*sea_*", "*bunny*", "*host_sfx*", "*upscale*", "*_hd_assets*", "*doa2u*")
MAX_NUMBERS = 16
CALLS_APART = 3  # so many other statements may stand between two calls of a table
# A block is a hit when it has more than this many values between at most that many different words. 4 characters of hex or
# base64 are one value. Measured on 300 commits of ordinary work: made-up tables need 0 to 3 words for 50 values,
# or a name of its own for each row of three; the limits stand where ordinary code gives few hits.
BLOCKS = ((50, 6), (150, 54))


class GuardError(Exception):
    """The check could not be made. Never the same as clean."""


# ---- reading a source file into tokens and bracket groups --------------------------------------------------------


class Token:
    """kind: num, id, str, op, nl (Python only) or grp. A group holds its items; `code` marks a block of statements."""

    def __init__(self, kind, text, line, end=None):
        self.kind, self.text, self.line, self.end = kind, text, line, end or line
        self.items, self.code, self.escapes, self.joined = [], False, 0, False


NUMBER = r"(?:0[xX][0-9A-Fa-f]+|(?:\d+(?:\.\d*)?|\.\d+)(?:[eE][+-]?\d+)?)"
C_TYPES = (".h", ".hpp", ".hh", ".c", ".cc", ".cpp", ".cxx", ".inl", ".inc", ".def", ".hlsl", ".hlsli", ".glsl", ".cs", ".js")
C_TOKEN = re.compile(r"""
  (?P<com>//(?:\\\r?\n|[^\n])*|/\*.*?(?:\*/|\Z))
 |(?P<raw>(?:u8|[uUL])?R"(?P<mark>[^()\\\s"]{0,16})\((?P<rawtext>.*?)\)(?P=mark)")
 |(?P<str>(?:u8|[uUL])?"(?P<text>(?:\\.|[^"\\\n])*)"?)
 |(?P<chr>(?:u8|[uUL])?'(?:\\[^\n][^'\n]*|[^'\\\n]+)')
 |(?P<num>0[xX](?:'?[0-9A-Fa-f.])+(?:[pP][+-]?\d+)?\w*|(?:\d(?:'?\d)*(?:\.(?:\d(?:'?\d)*)?)?|\.\d+)(?:[eE][+-]?\d+)?\w*)
 |(?P<id>[^\W\d]\w*)
 |(?P<op>::|->|[=!<>+\-*/%&|^]=|[^\s\w])
""", re.VERBOSE | re.DOTALL)
PY_TOKEN = re.compile(r"""
  (?P<com>\#[^\n]*)
 |(?P<str>(?P<prefix>[rRbBuUfFtT]{0,2})(?P<quote>\"{3}|'{3}|"|')(?P<text>(?:\\.|(?!(?P=quote))[^\\])*?)(?P=quote))
 |(?P<num>0[xXbBoO][0-9A-Fa-f_]+|(?:\d[\d_]*(?:\.[\d_]*)?|\.\d[\d_]*)(?:[eE][+-]?\d+)?[jJ]?)
 |(?P<id>[^\W\d]\w*)
 |(?P<cont>\\\r?\n)
 |(?P<nl>\n)
 |(?P<op>[=!<>:+\-*/%&|^@]=|[^\s\w])
""", re.VERBOSE | re.DOTALL)
TEXT_TOKEN = re.compile(r"""
  (?P<str>"(?P<text>(?:\\.|[^"\\\n])*)")
 |(?P<num>""" + NUMBER + r"""[uUlLfFzZ]{0,3}(?!\w))
 |(?P<id>\w+)
 |(?P<op>::|[^\s\w])
""", re.VERBOSE)
ESCAPE = re.compile(r"\\(x[0-9A-Fa-f]+|[0-7]{1,3}|\r?\n|.)", re.DOTALL)
CLOSER = {"(": ")", "[": "]", "{": "}"}
# words that may stand before a bracket without being the name of what is called or indexed
KEYWORDS = frozenset("return in yield else and or not if is print case co_return elif while for assert del".split())
CONSTANT = re.compile(r"_*k[A-Z]\w*|_*[A-Z][A-Z0-9_]*|true|false|null|nullptr|True|False|None")


def mode_of(path):
    ext = os.path.splitext(path.lower())[1]
    return "c" if ext in C_TYPES else "py" if ext in (".py", ".pyi") else "text"


def string_token(match, line, raw):
    """A string's text with its escapes blanked out (same length), and how many of them were bytes given as numbers."""
    text = match.group("rawtext") if match.groupdict().get("rawtext") is not None else match.group("text")
    token = Token("str", text, line, line + match.group().count("\n"))
    if not raw:
        token.escapes = sum(1 for e in ESCAPE.finditer(text) if e.group(1)[0] == "x" or e.group(1)[0].isdigit())
        token.text = ESCAPE.sub(lambda e: " " * (len(e.group()) - 1) + ("\n" if e.group()[-1] == "\n" else " "), text)
    return token


def lex(text, mode):
    """(tokens, comments); a comment is (first line, text), and comments with nothing between them are one."""
    pattern = {"c": C_TOKEN, "py": PY_TOKEN, "text": TEXT_TOKEN}[mode]
    tokens, comments = [], []
    line, last, comment_at = 1, 0, None
    for match in pattern.finditer(text):
        line += text.count("\n", last, match.start())
        last = match.start()
        kind = match.lastgroup
        kind = next(k for k in ("com", "raw", "str", "chr", "num", "id", "cont", "nl", "op")
                    if match.groupdict().get(k) is not None)
        if kind == "com":
            body = re.sub(r"(?m)^[ \t]*(?://+|/\*+|\*+/?|#+)|\*/", lambda m: " " * len(m.group()), match.group())
            if comments and comment_at == len(tokens):
                first, before = comments[-1]
                comments[-1] = (first, before + "\n" * (line - first - before.count("\n")) + body)
            else:
                comments.append((line, body))
            comment_at = len(tokens)
        elif kind in ("raw", "str"):
            raw = kind == "raw" or "r" in (match.groupdict().get("prefix") or "").lower()
            tokens.append(string_token(match, line, raw))
        elif kind == "nl":
            tokens.append(Token("nl", "", line))
            if comment_at == len(tokens) - 1:  # the end of a comment line does not part it from the next one
                comment_at = len(tokens)
        elif kind != "cont":
            tokens.append(Token("num" if kind == "chr" else kind, match.group(), line))
    return tokens, comments


def is_op(token, *texts):
    return token.kind == "op" and token.text in texts


def drop_template(items):
    """Take `<...>` off the end of items when it stands behind a name: std::array<float, 3>{ and static_cast<int>(."""
    depth = 0
    for i in range(len(items) - 1, -1, -1):
        if is_op(items[i], ">"):
            depth += 1
        elif is_op(items[i], "<"):
            depth -= 1
            if depth == 0:
                if i and items[i - 1].kind == "id":
                    del items[i:]
                return
        elif items[i].kind not in ("id", "num") and not is_op(items[i], "::", ",", "*", "&"):
            return


def is_enum(items):
    for token in reversed(items):
        if is_op(token, ";", "=") or token.kind == "grp":
            return False
        if token.kind == "id" and token.text == "enum":
            return True
    return False


def group(tokens, mode):
    """The tokens as a tree of brackets. A bracket without its partner is an ordinary token."""
    root = Token("grp", "", 1)
    stack = [root]

    def dissolve():
        lost = stack.pop()
        stack[-1].items += [Token("op", lost.text, lost.line)] + lost.items

    for token in tokens:
        items = stack[-1].items
        if is_op(token, "(", "[", "{"):
            if mode == "c" and items and is_op(items[-1], ">"):
                drop_template(items)
            opened = Token("grp", token.text, token.line)
            opened.code = mode == "c" and token.text == "{" and is_enum(items)
            stack.append(opened)
        elif is_op(token, ")", "]", "}"):
            if token.text not in [CLOSER[g.text] for g in stack[1:]]:
                continue
            while CLOSER[stack[-1].text] != token.text:
                dissolve()
            closed = stack.pop()
            closed.end = token.end
            closed.code = closed.code or (mode == "c" and any(is_op(t, ";") for t in closed.items))
            stack[-1].items.append(closed)
        elif token.kind == "nl" and len(stack) > 1:
            continue
        else:
            if token.kind == "str" and mode != "text":
                plus = len(items) > 1 and is_op(items[-1], "+") and items[-2].kind == "str"
                if plus or (items and items[-1].kind == "str"):
                    if plus:
                        items.pop()
                    before = items[-1]
                    before.text += token.text
                    before.escapes += token.escapes
                    before.end, before.joined = token.end, True
                    continue
            items.append(token)
    while len(stack) > 1:
        dissolve()
    return root


# ---- what is a table ---------------------------------------------------------------------------------------------

COMPARISONS = ("==", "!=", "<=", ">=")
REGEX_MARKS = ("|", "?", "^", "$", chr(92))

class Hit:
    def __init__(self, line, end, name, count, reason):
        self.line, self.end, self.name, self.count, self.reason = line, end, name, count, reason
        self.commit = self.path = self.digest = None


def callee_start(items, i):
    """Where the name before the bracket at i begins, or None: Vec3( np.array( doa4::Key{"""
    if items[i].text == "[" or not i or items[i - 1].kind != "id" or items[i - 1].text in KEYWORDS:
        return None
    i -= 1
    while i > 1 and is_op(items[i - 1], "::", ".", "->") and items[i - 2].kind == "id":
        i -= 2
    return i


def is_subscript(items, i, mode):
    before = items[i - 1] if i and items[i].text == "[" and mode != "text" else None
    return before is not None and (before.kind in ("grp", "str") or (before.kind == "id" and before.text not in KEYWORDS))


def is_constant(items, i):
    """kWalk, WALK, true, Mode::Loop, Mode.LOOP; the names in front of :: and . go with the last one."""
    scoped = i > 0 and is_op(items[i - 1], "::")
    while i + 2 < len(items) and is_op(items[i + 1], "::", ".") and items[i + 2].kind == "id":
        scoped = scoped or is_op(items[i + 1], "::")
        i += 2
    return bool(CONSTANT.fullmatch(items[i].text)) or (scoped and items[i].text[0].isupper())


def string_numbers(token):
    if token.escapes:
        return token.escapes
    words = re.findall(r"[^\s,;]+", token.text)
    return len(words) if all(re.fullmatch("[+-]?" + NUMBER + "f?", w) for w in words) else 0


def split(items, *marks, words=()):
    parts = [[]]
    for token in items:
        if is_op(token, *marks) or (token.kind == "id" and token.text in words):
            parts.append([])
        else:
            parts[-1].append(token)
    return parts


def part_numbers(items, mode):
    """(numbers, made of constants only) of one value. `scale * 1.5f` is a calculation, not a table entry."""
    if any(is_op(t, *(COMPARISONS + REGEX_MARKS if mode == "text" else COMPARISONS)) for t in items):
        return 0, False
    names = set()
    for i, token in enumerate(items):
        if token.kind == "grp" and callee_start(items, i) is not None:
            names.update(range(callee_start(items, i), i))
    count, constant = 0, True
    for i, token in enumerate(items):
        if token.kind == "id" and i not in names and not is_constant(items, i):
            return 0, False
        if token.kind == "num":
            count += 1
        elif token.kind == "str":
            count += string_numbers(token)
        elif token.kind == "grp" and not is_subscript(items, i, mode):
            inner, inner_constant = group_numbers(token, mode)
            constant = constant and inner_constant
            # cut(data, 4, 8) reads something; Vec3(1, 2, 3) and Fish(carp, 1, 2, 3) are three numbers
            if inner_constant or inner > 2 or callee_start(items, i) is None or token.text != "(":
                count += inner
    return count, constant


def group_numbers(token, mode):
    if token.code:
        return 0, False
    count, constant = 0, True
    for value in split(token.items, ",", ";"):
        parts = split(value, "=")[-1:]
        for part in split(parts[0], ":", "?", words=("if", "else") if mode == "py" else ()):
            inner, inner_constant = part_numbers(part, mode)
            count += inner
            constant = constant and inner_constant
    return count, constant


class Scanner:
    def __init__(self, mode, whole=None):
        self.mode, self.whole, self.hits = mode, whole, []

    def table(self, line, end, name, count):
        self.hits.append(Hit(line, end, name, count, f"holds {count} numbers (limit {MAX_NUMBERS})"))

    def name(self, items, i, outer):
        """The name the value at i is given to: `kName[3] = `, `NAME: list = `, `int kName[3]{`; else the outer one."""
        start = i
        while start and not (is_op(items[start - 1], ";", ",") or items[start - 1].kind == "nl"
                             or (items[start - 1].kind == "grp" and items[start - 1].code)):
            start -= 1
        before = items[start:i]
        marks = [k for k, t in enumerate(before) if is_op(t, "=")]
        if marks and self.mode == "py" and len(before) > 1 and is_op(before[1], ":"):
            before = before[:1]
        elif marks:
            before = before[:marks[-1]]
        while before and before[-1].kind == "grp" and before[-1].text == "[":
            before = before[:-1]
        if not before or before[-1].kind != "id":
            return outer
        # without a "=" it is a declaration behind its type, or else a function or a type that is called
        declared = self.mode == "c" and items[i].kind == "grp" and items[i].text == "{" and len(before) > 1 \
            and before[-2].kind == "id" and before[-2].text not in KEYWORDS
        return before[-1].text if marks or declared else outer

    def items(self, items, outer, runs):
        """Look at everything in a list of tokens; with runs also at numbers that stand in it without a bracket."""
        for i, token in enumerate(items):
            if token.kind == "grp":
                self.group(items, i, outer)
            elif token.kind == "str":
                self.string(token, self.name(items, i, outer))
        if runs:
            self.runs(items, outer)
            self.calls(items)

    def calls(self, items):
        """A table written as calls of one function: the numbers of the calls that follow each other, of all together."""
        open_runs = {}  # name: [first line, last line, numbers, calls, the last call's place among the statements]
        for place, statement in enumerate(self.statements(items) + [None]):
            for name in [n for n, run in open_runs.items() if statement is None or place - run[4] > CALLS_APART + 1]:
                line, end, count, calls, _ = open_runs.pop(name)
                if count > MAX_NUMBERS and calls > 1:
                    self.hits.append(Hit(line, end, name, count, f"holds {count} numbers in {calls} calls of {name} (limit {MAX_NUMBERS})"))
            if not statement or statement[-1].kind != "grp" or statement[-1].text != "(" or statement[-1].code:
                continue
            if callee_start(statement, len(statement) - 1) is None:
                continue
            count, constant = group_numbers(statement[-1], self.mode)
            # as in an array: put(table, 3, 7) sets something, joint(parent, 1, 2, 3) and point(1, 2) are rows
            if (constant or count > 2) and 0 < count <= MAX_NUMBERS:  # more are an array's
                run = open_runs.setdefault(statement[-2].text, [statement[0].line, 0, 0, 0, 0])
                run[1:] = statement[-1].end, run[2] + count, run[3] + 1, place

    def statements(self, items):
        """What stands between two ; or line ends, or behind a block of statements. Empty ones are left out."""
        parts = [[]]
        for token in items:
            if token.kind == "nl" or is_op(token, ";"):
                parts.append([])
            elif token.kind == "grp" and token.code:
                parts += [[token], []]
            else:
                parts[-1].append(token)
        return [part for part in parts if part]

    def runs(self, items, outer):
        run, count = [], 0
        for i in range(len(items) + 1):
            token = items[i] if i < len(items) else None
            more = None
            if token is None:
                pass
            elif token.kind == "num":
                more = 1
            elif is_op(token, ",", "+", "-", chr(92)) or (self.mode == "text" and is_op(token, ";")):
                more = 0
            elif token.kind == "grp" and not token.code and not is_subscript(items, i, self.mode):
                inner, constant = group_numbers(token, self.mode)
                named = callee_start(items, i) is not None
                if not named or (self.mode == "c" and (constant or inner > 2)):  # X(1, 2) X(3, 4): the rows of a macro table
                    more = inner
            elif self.mode == "c" and token.kind == "id" and i + 1 < len(items) and items[i + 1].kind == "grp" \
                    and callee_start(items, i + 1) == i:
                more = 0
            if more is not None:
                count += more
                run.append(i)
                continue
            if count > MAX_NUMBERS and not any(group_numbers(items[k], self.mode)[0] > MAX_NUMBERS
                                               for k in run if items[k].kind == "grp"):
                filled = [k for k in run if items[k].kind != "op"]
                self.table(items[filled[0]].line, items[filled[-1]].end, self.name(items, filled[0], outer), count)
            run, count = [], 0

    def group(self, items, i, outer):
        token = items[i]
        if token.code:
            self.items(token.items, None, True)
            return
        name = self.name(items, i, outer)
        if not is_subscript(items, i, self.mode):
            count, _ = group_numbers(token, self.mode)
            if count > MAX_NUMBERS:
                self.table(token.line, token.end, name or self.whole, count)
                return
        self.items(token.items, name, False)

    def string(self, token, name):
        if string_numbers(token) > MAX_NUMBERS:
            self.table(token.line, token.end, name, string_numbers(token))
            return
        self.plain(token.text, token.line, name, token.end if token.joined else None)

    def plain(self, text, line, name, end=None):
        """The text of a string or a comment. `end` is given when its lines cannot be told apart any more."""
        for hit in scan_plain(text, None):
            first, last = (line, end) if end else (line + hit.line - 1, line + hit.end - 1)
            self.hits.append(Hit(first, last, name or hit.name, hit.count, hit.reason))


def scan_plain(text, whole):
    scanner = Scanner("text", whole)
    scanner.items(group(lex(text, "text")[0], "text").items, None, True)
    return scanner.hits


def scan_text(path, text):
    """Every array of a file with too many numbers, by line."""
    mode = mode_of(path)
    if mode == "text":
        hits = scan_plain(text, "(whole file)" if path.lower().endswith(".json") else None)
    else:
        tokens, comments = lex(text, mode)
        scanner = Scanner(mode)
        scanner.items(group(tokens, mode).items, None, True)
        for line, comment in comments:
            scanner.plain(comment, line, None)
        hits = scanner.hits
    return sorted(hits, key=lambda h: (h.line, h.end))


# ---- a block that is mostly numbers ------------------------------------------------------------------------------

DIGEST_LENGTHS = (32, 40, 56, 64, 96, 128)  # md5, git and sha sums
CHUNK = re.compile(r"[\w+/=.-]+")
# dates, versions and two letters of a hex dump say nothing either way
PIECE = re.compile(r"""
  (?P<skip>(?<![A-Za-z0-9])[A-Fa-f]{2}(?![A-Za-z0-9])|\d{4}-\d\d-\d\d|\d+(?:\.\d+){2,})
 |(?P<num>(?<![^\W\d])""" + NUMBER + r"""|(?<=[A-Za-z])\d+\.\d+)
 |(?P<word>[^\W\d]+(?:\d+(?![\d.])[^\W\d]*)*)
""", re.VERBOSE)
# row[3], (v >> 3) & 7, n == 3: a place or a step of a calculation
NO_VALUE = re.compile(r"(?<=[\w\])])\[\d+\]|(?:<<|>>|&|[=!<>]=)[\s(-]*" + NUMBER + "|(?<![\\w.])" + NUMBER
                      + r"[uUlL]*(?=\s*(?:<<|>>|&))")


def looks_random(text):
    """Base64 changes between capitals, small letters and digits all the time; a name does not."""
    kinds = ["u" if c.isupper() else "l" if c.islower() else "d" for c in text]
    return len(text) >= 16 and len(set(text)) >= 10 and sum(a != b for a, b in zip(kinds, kinds[1:])) >= 0.4 * len(text)


def pieces(line):
    """(value, word, is a digest) for all that stands in a line."""
    line = re.sub(r"\\x(?=[0-9A-Fa-f]{2})", " 0x", NO_VALUE.sub(" ", line))  # "\x9c" is a number
    for text in (match.group().strip("=.-") for match in CHUNK.finditer(line)):
        if re.fullmatch(r"[0-9A-Fa-f]{2,}", text) and re.search(r"\d", text):
            yield max(1, len(text) / 4), None, len(text) in DIGEST_LENGTHS
        elif looks_random(text) or (len(text) > 200 and len(set(text)) >= 10):
            yield len(text) / 4, None, False
        else:
            for piece in PIECE.finditer(text):
                if piece.lastgroup != "skip":
                    yield (1, None, False) if piece.lastgroup == "num" else (0, piece.group(), False)


def block_items(rows):
    """[(line number, value, word)]. A digest is left out when the words before it are a name of its own."""
    found, since, names = [], [], {""}
    for number, line in rows:
        for value, word, digest in pieces(line):
            if digest:
                name, since = " ".join(since), []
                if name not in names:
                    names.add(name)
                    continue
            if word:
                since.append(word)
                word = re.sub(r"\d+", "#", word)  # x1, x2, x3 are one word
            found.append((number, value, word))
    return found


def full_windows(items, limit, most_words):
    """(first, last) of the shortest stretch before each value that holds more than `limit`, if its words are few."""
    first, total, words = 0, 0, collections.Counter()
    for last, (_, value, word) in enumerate(items):
        total += value
        if word:
            words[word] += 1
        while total - items[first][1] > limit:
            _, gone, word = items[first]
            total -= gone
            if word:
                words[word] -= 1
                if not words[word]:
                    del words[word]
            first += 1
        if value and total > limit and len(words) <= most_words:
            yield first, last


def block_hits(items, lines):
    """Hits in these lines of a file's block_items; what stands between them does not part a block."""
    items, spans = [item for item in items if item[0] in lines], []
    for first, last in sorted(w for limits in BLOCKS for w in full_windows(items, *limits)):
        if spans and first <= spans[-1][1]:
            spans[-1][1] = max(last, spans[-1][1])
        else:
            spans.append([first, last])
    hits = []
    for first, last in spans:
        count, end = int(sum(item[1] for item in items[first:last + 1])), items[last][0]
        hits.append(Hit(items[first][0], end, "(numbers)", count, f"block of {count} values, to line {end}"))
    return hits


# ---- a file ------------------------------------------------------------------------------------------------------

# A drive letter that stands alone (only a: and b: may be code), or the home of a user. In http:// the letter ends a word.
LOCAL_PATH = re.compile(r"(?<![\w%])[A-Zc-z]:[\\/]+[\w.]|[\\/]mnt[\\/][a-z][\\/]|[\\/]Users[\\/]+[\w.-]"
                        r"|[\\/]home[\\/]+[\w.-]+[\\/]|(?<![\w.$})])/root/")


def watched(path):
    return any(fnmatch.fnmatchcase(path.lower(), pattern) for pattern in WATCHED)


def scan_blob(path, data, added=None):
    """Every hit of a file in which the lines `added` are new (None: all of them)."""
    try:
        text = None if b"\0" in data else data.decode("utf-8")
    except UnicodeDecodeError:
        text = None
    if text is None:
        return [hashed(Hit(1, 1, "(binary)", len(data), f"file of {len(data)} bytes"), data)]
    rows = list(enumerate(text.split("\n"), 1))
    new = {n for n, _ in rows if added is None or n in added}
    arrays = scan_text(path, text) if watched(path) else []
    arrays = [h for h in arrays if any(n in new for n in range(h.line, h.end + 1))]
    inside = set().union(*(range(h.line, h.end + 1) for h in arrays))
    paths = [n for n, line in rows if LOCAL_PATH.search(line)]
    items = block_items(rows)
    found = arrays + block_hits(items, new - inside)
    # what the array rule could not read in an array: hex, calculations, short calls
    for first, end in sorted({(h.line, h.end) for h in arrays}):
        for block in block_hits(items, range(first, end + 1)):
            if block.count > sum(h.count for h in arrays if h.line <= block.end and block.line <= h.end):
                found.append(block)
    lines = [line.rstrip("\r") for _, line in rows]
    for hit in found:
        hashed(hit, "\n".join(lines[hit.line - 1:hit.end]).encode("utf-8"))
    with_path = "\n".join(lines[n - 1] for n in paths).encode("utf-8")
    found += [hashed(Hit(n, n, "(path)", len(paths), f"absolute local path ({len(paths)} line(s) with one)"), with_path)
              for n in paths if n in new]
    return sorted(found, key=lambda h: h.line)


def hashed(hit, text):
    hit.digest = hashlib.sha256(text).hexdigest()[:12]
    return hit


# ---- the commits of a range --------------------------------------------------------------------------------------


def git(repo, *args, data=None):
    # GIT_DIR and its like are set while a hook runs and would send every command to another repository
    env = {k: v for k, v in os.environ.items() if not k.upper().startswith("GIT_")}
    done = subprocess.run(["git", "-C", repo, *args], input=data if data is not None else b"", capture_output=True,
                          env=env, creationflags=getattr(subprocess, "CREATE_NO_WINDOW", 0))
    if done.returncode:
        said = done.stderr.decode("utf-8", "replace").strip().splitlines()
        raise GuardError(f"git {args[0]} failed ({done.returncode}): {said[0] if said else 'no message'}")
    return done.stdout


def commit_id(repo, ref):
    try:
        return git(repo, "rev-parse", "--verify", "--end-of-options", ref + "^{commit}").decode("ascii").strip()
    except GuardError as error:
        raise GuardError(f"no commit {ref!r}: {error}") from None


def changed_files(repo, old, new):
    """{path: (blob before or None, blob after)} of the files that `new` has and `old` has not, or not like this."""
    fields = git(repo, "diff-tree", "-r", "-z", "--raw", "--no-renames", "--no-abbrev", old, new).split(b"\0")
    files = {}
    for info, path in zip(fields[0::2], fields[1::2]):
        _, mode, before, after, status = info.split(b" ")
        if status[:1] == b"D" or mode == b"160000":  # gone, or another repository
            continue
        files[path.decode("utf-8", "surrogateescape")] = (
            None if status[:1] == b"A" or info.startswith(b":160000") else before.decode("ascii"), after.decode("ascii"))
    return files


def added_lines(repo, before, after, line_count):
    if before is None:
        return set(range(1, line_count + 1))
    patch = git(repo, "diff", "--no-ext-diff", "--no-textconv", "--no-color", "--text", "-U0", "--inter-hunk-context=0",
                before, after)
    lines = set()
    for start, count in re.findall(rb"(?m)^@@ -\S+ \+(\d+)(?:,(\d+))? @@", patch):
        lines.update(range(int(start), int(start) + (int(count) if count else 1)))
    return lines


def commit_hits(repo, commit, parents):
    """(hits, paths looked at). For a merge only what is in none of its parents."""
    sides = [changed_files(repo, parent, commit) for parent in parents]
    hits, paths = [], []
    for path in sorted(set(sides[0]).intersection(*sides[1:])):
        after = sides[0][path][1]
        data = git(repo, "cat-file", "blob", after)
        paths.append(path)
        if any(side[path][0] == after for side in sides):  # only the file mode changed
            continue
        lines = set.intersection(*(added_lines(repo, side[path][0], after, data.count(b"\n") + 1) for side in sides))
        for hit in scan_blob(path, data, lines):
            hit.commit, hit.path = commit, path
            hits.append(hit)
    return hits, paths


def is_listed(hit, allowed):
    why, hashes = allowed.get((hit.path, hit.name), {}).get(hit.count, ("", ""))
    return bool(hit.name) and bool(why.strip()) and hit.digest in hashes.split()


def run_guard(repo, commit_range, exclude=(), allowed=None):
    """Raises GuardError when any part of the range could not be read."""
    allowed = ALLOWED if allowed is None else allowed
    ends = commit_range.split("..")
    if len(ends) != 2 or not all(ends) or ends[1].startswith("."):
        raise GuardError(f"the range must be A..B, not {commit_range!r}")
    first, last = (commit_id(repo, end) for end in ends)
    skip = ["^" + commit_id(repo, ref) for ref in exclude]
    everything = git(repo, "rev-list", last, "^" + first).split()
    ours = git(repo, "rev-list", "--reverse", "--topo-order", "--parents", last, "^" + first, *skip).decode("ascii")
    empty = git(repo, "hash-object", "-t", "tree", "--stdin").decode("ascii").strip()
    result = argparse.Namespace(hits=[], commits=0, skipped=0, files=set())
    for line in ours.splitlines():
        commit, *parents = line.split()
        hits, paths = commit_hits(repo, commit, parents or [empty])
        result.commits += 1
        result.files.update(paths)
        result.hits += [h for h in hits if not is_listed(h, allowed)]
    result.skipped = len(everything) - result.commits
    if not result.commits:
        raise GuardError(f"nothing to check: no commit is left ({result.skipped} skipped by --exclude); an empty range, one "
                         "written backwards, or an excluded branch that has our commits already")
    return result


def describe(hit):
    return f"{hit.commit[:12]} {hit.path}:{hit.line}: {hit.name or 'a table without a name'} {hit.reason} [{hit.digest}]"


def guard_main(argv):
    parser = argparse.ArgumentParser(description="content guard over a range of commits", allow_abbrev=False)
    parser.add_argument("--range", required=True, metavar="A..B")
    parser.add_argument("--exclude", action="append", default=[], metavar="REF", help="commits of REF are not ours")
    parser.add_argument("--repo", default=ROOT, metavar="DIR")
    args = parser.parse_args(argv)
    try:
        result = run_guard(args.repo, args.range, args.exclude)
        lines = [describe(hit).encode("ascii", "backslashreplace").decode("ascii") for hit in result.hits]
    except Exception as error:  # a fault must not leave with 1, which means hits
        print(f"guard could not check {args.range}: {type(error).__name__}: {error}", file=sys.stderr)
        return 2
    count = sum(map(watched, result.files))
    looked = (f"{result.commits} commit(s), {len(result.files)} file(s), {count} watched and {len(result.files) - count} seen "
              f"by the block rule only; {result.skipped} commit(s) skipped")
    if lines:
        print("\n".join(lines))
        print(f"{len(lines)} hit(s) in {looked}", file=sys.stderr)
        return 1
    print("clean: " + looked)
    return 0


# ---- tests -------------------------------------------------------------------------------------------------------


def nums(count, start=1):
    return ", ".join(str(start + i) for i in range(count))


def c_array(name, count, start=1):
    return f"static const int {name}[{count}] = {{{nums(count, start)}}};\n"


def blob_text(length):
    """Made-up base64 text of exactly `length` characters."""
    data = bytes((i * 37 + i // 7 + 11) % 256 for i in range(length))
    return base64.b64encode(data).decode("ascii")[:length]


def hex_text(length):
    return bytes((i * 73 + 29) % 256 for i in range(length)).hex()[:length]


def scan(path, text):
    return scan_blob(path, text.encode("utf-8"))


def letters(i):
    """A made-up word of its own for every i."""
    return "w" + "".join(chr(97 + i // 26 ** k % 26) for k in range(3))


class Scan(unittest.TestCase):
    """What counts as a table, on made-up sources."""

    def names(self, path, text):
        return [hit.name for hit in scan(path, text)]

    def count_in(self, path, text):
        hits = scan(path, text)
        self.assertEqual(len(hits), 1, [h.reason for h in hits])
        return int(re.search(r"(\d+) numbers", hits[0].reason).group(1))

    def joints(self, count, between=2, call="child_pos({0}, bm[{0}], {1}.25f, +0.5f, -{0}.125f, {1});"):
        """The rows of a table as calls, with other statements between them. Made-up numbers."""
        rows = []
        for i in range(count):
            rows.append(call.format(i, i + 1))
            rows += [f"bm[{i + 1}] = mm(bm[{i}], sample_bone({i + 1}));"] * between
        return "".join("      " + row + "\n" for row in rows)

    def test_a_table_written_as_calls(self):
        head = "void Rabbit() {\n  // Torso\n"
        (hit,) = [h for h in scan("src/x_stage.cpp", head + self.joints(14) + "}\n") if h.name != "(numbers)"]
        self.assertEqual((hit.line, hit.end, hit.name, hit.count), (3, 3 + 13 * 3, "child_pos", 70))
        self.assertIn("70 numbers in 14 calls of child_pos", hit.reason)
        self.assertEqual(self.names("src/x_stage.cpp", head + self.joints(4) + "}\n"), ["child_pos"])  # 20 numbers
        self.assertEqual(self.names("src/x_stage.cpp", head + self.joints(3) + "}\n"), [])            # 15
        for between, found in ((3, ["child_pos"]), (4, [])):
            self.assertEqual(self.names("src/x_stage.cpp", head + self.joints(4, between) + "}\n"), found, between)
        # each in its own block, or in two functions
        self.assertEqual(scan("src/x_stage.cpp", head + "".join("if (a) {\n" + self.joints(1) + "}\n" for _ in range(14)) + "}\n"), [])
        self.assertEqual(scan("src/x_stage.cpp", (head + self.joints(3) + "}\n") * 3), [])
        # not a watched name
        self.assertEqual(self.names("src/plain.cpp", head + self.joints(7) + "}\n"), [])

    def test_other_forms_of_such_calls(self):
        for path, row in (("src/x_stage.cpp", "const auto p{0} = Point({0}.5f, {1}.5f, 2.5f);"), ("src/x_stage.cpp", "rows.push_back({{{0}, {1}, 3}});"),
                          ("src/x_stage.cpp", "if (all) set({0}, {1}, 0.5f);"), ("tools/x_stage.py", "rows.append(({0}, {1}, 3))"),
                          ("tools/x_stage.py", "p{0} = point({0}, {1}, 3)")):
            with self.subTest(row=row):
                for count, found in ((5, 0), (6, 1)):  # 15 and 18 numbers
                    self.assertEqual(len(scan(path, self.joints(count, 0, row).replace("      ", ""))), found)

    def test_calls_that_are_no_table(self):
        for row in ("put(base + {0}, v[{0}], v[{1}]);", "check(a[{0}] == {0}, b != {1}, c);", "scale({0}.5f * s, {1}.5f * s, t);", "step();",
                    "set(table, {0}, {1});"):
            with self.subTest(row=row):
                self.assertEqual(scan("src/x_stage.cpp", "void f() {\n" + self.joints(20, 0, row) + "}\n"), [])

    def test_array_of_17_numbers_is_reported(self):
        hits = scan("src/x_stage.h", "// ours\n\n" + c_array("kName", 17))
        self.assertEqual([(h.line, h.name) for h in hits], [(3, "kName")])
        self.assertIn("17 numbers", hits[0].reason)

    def test_array_of_16_numbers_is_not(self):
        self.assertEqual(scan("src/x_stage.h", c_array("kName", 16)), [])

    def test_python_list_and_nested_lists_are_counted(self):
        row = "(1, 2, 3), "
        self.assertEqual(self.count_in("tools/x_stage.py", "NAME = [" + row * 6 + "]\n"), 18)
        self.assertEqual(scan("tools/x_stage.py", "NAME = [" + row * 5 + "]\n"), [])

    def test_nested_braces_suffixes_and_signs(self):
        row = "    {-1.5f, 0x1Fu, 12u, .5f, 1e-3f, {-7, 1'000ull}},\n"  # seven numbers
        text = "inline constexpr Row kRows[3] = {\n" + row * 3 + "};\n"
        self.assertEqual(self.count_in("src/x_stage.h", text), 21)
        self.assertEqual(scan("src/x_stage.h", "constexpr Row kRows[2] = {\n" + row * 2 + "};\n"), [])

    def test_array_over_many_lines_covers_all_of_them(self):
        text = "int a;\nstatic const float kLong[] = {\n" + "  1.0f,\n" * 20 + "};\nint b;\n"
        hits = scan("src/x_stage.cpp", text)
        self.assertEqual([(h.line, h.end) for h in hits], [(2, 23)])

    def test_constructors_casts_and_named_fields_are_numbers_too(self):
        for row in ("Vec3(1.0f, 2.0f, 3.0f)", "{.x = 1.0f, .y = 2.0f, .z = 3.0f}", "std::array<int, 3>{1, 2, 3}",
                    "Key(kWalk, 1, 2, Mode::Loop, 3)", "{float(1), static_cast<float>(2), (float)3}"):
            with self.subTest(row=row):
                text = "const auto kRows = {" + ", ".join([row] * 6) + "};\n"
                self.assertEqual(self.count_in("src/x_stage.cpp", text), 18)

    def test_numbers_chosen_by_a_condition(self):
        rows = "".join(f"  'k{i}': (1.5, {i}, 3) if kind == 7 else (4, 5, 6),\n" for i in range(3))
        self.assertEqual(self.count_in("tools/x_stage.py", "lit = {\n" + rows + "}\n"), 18)
        rows = "".join(f"  kind == 7 ? {i} : 4,\n" for i in range(9))
        self.assertEqual(self.count_in("src/x_stage.cpp", "const int kLit[] = {\n" + rows + "};\n"), 18)

    def test_names(self):
        cases = (
            ("src/x_stage.cpp", "std::array<int, 17> kStd = {{" + nums(17) + "}};", "kStd"),
            ("src/x_stage.cpp", "void F() {\n  int n = 0;\n  const int local[] = {" + nums(17) + "};\n}", "local"),
            ("src/x_stage.cpp", "const int kBrace[17]{" + nums(17) + "};", "kBrace"),
            ("tools/x_stage.py", "TABLE: list[int] = [" + nums(17) + "]", "TABLE"),
            ("tools/x_stage.py", "PTS = np.array([" + nums(17) + "], dtype=np.float32)", "PTS"),
            ("tools/x_stage.py", "def f():\n    return [" + nums(17) + "]", None),
            ("tools/x_stage.json", '{"fish": [' + nums(17) + '], "n": "x"}', "(whole file)"),
        )
        for path, text, name in cases:
            with self.subTest(name=name, path=path):
                self.assertEqual(self.count_in(path, text), 17)
                self.assertEqual(self.names(path, text), [name])

    def test_call_and_macro_with_many_numbers(self):
        # the name of a called function says nothing about the table, so it is not one
        self.assertEqual(self.names("src/x_stage.cpp", "void F() { Fill(" + nums(17) + "); }\n"), [None])
        self.assertEqual(self.names("tools/x_stage.py", "a.update({'x': [" + nums(17) + "]})\n"), [None])
        self.assertEqual(scan("src/x_stage.cpp", "void F() { Fill(" + nums(16) + "); }\n"), [])
        rows = "#define FISH(X) \\\n" + "  X(1, 2, 3) \\\n" * 6
        self.assertEqual(len(scan("src/x_stage.h", rows)), 1)

    def test_rows_with_a_name_in_them(self):
        for path, row in (("tools/x_stage.py", "Fish(carp, 1.5, 2, 3)"), ("tools/x_stage.py", "Fish(_CARP, 1.5, 2, 3)"),
                          ("src/x_stage.cpp", "Fish(carp, 1.5f, 2, 3)"), ("src/x_stage.cpp", "Fish(_kCarp, 1.5f, 2, 3)")):
            with self.subTest(path=path, row=row):
                opened, closed = ("T = [", "]\n") if path.endswith(".py") else ("const Fish T[] = {", "};\n")
                self.assertEqual(self.count_in(path, opened + ", ".join([row] * 6) + closed), 18)
        self.assertEqual(len(scan("src/x_stage.inc", "".join(f"FISH(carp{i}, 1.5f, 2, 3)\n" for i in range(6)))), 1)
        reads = ", ".join(f"cut(data, {i * 4}, {i * 4 + 4})" for i in range(20))  # up to two numbers are a place, not data
        self.assertEqual(scan("tools/x_stage.py", "T = [" + reads + "]\n"), [])
        # one constant with a leading underscore and one number: only the constant rule can count this row
        self.assertEqual(self.count_in("tools/x_stage.py", "T = [" + ", ".join(["Key(_CARP, 7)"] * 17) + "]\n"), 17)

    def test_numbers_without_brackets(self):
        self.assertEqual(len(scan("src/x_stage.inc", nums(17) + ",\n")), 1)
        self.assertEqual(scan("src/x_stage.inc", nums(16) + ",\n"), [])
        self.assertEqual(len(scan("tools/x_stage.csv", "1;2;3\n" * 6)), 1)
        self.assertEqual(len(scan("tools/x_stage.py", "A = " + nums(17) + "\n")), 1)

    def test_long_text_is_reported(self):
        inside, over = blob_text(200), blob_text(201)
        self.assertEqual((len(inside), len(over)), (200, 201))
        wrapped = [blob_text(304)[i:i + 76] for i in range(0, 304, 76)]
        cases = (
            ("base64 C", "src/x_stage.cpp", 'const char* kB = "%s";\n', over, inside),
            ("base64 py", "tools/x_stage.py", "B = b'%s'\n", over, inside),
            ("hex", "tools/x_stage.py", "B = bytes.fromhex('%s')\n", hex_text(201), hex_text(200)),
            ("raw", "src/x_stage.cpp", 'auto k = R"x(%s)x";\n', over, inside),
            ("comment", "src/x_stage.cpp", "// %s\nint a;\n", over, inside),
            ("json", "tools/x_stage.json", '{"d": "%s"}\n', over, inside),
        )
        for label, path, shape, long_text, short_text in cases:
            with self.subTest(label=label):
                self.assertEqual(len(scan(path, shape % long_text)), 1)
                self.assertEqual(scan(path, shape % short_text), [])
        shapes = (
            ("adjacent C", "src/x_stage.cpp", "const char k[] =\n" + "\n".join(f'  "{w}"' for w in wrapped) + ";\n"),
            ("adjacent py", "tools/x_stage.py", "B = (\n" + "\n".join(f"  b'{w}'" for w in wrapped) + "\n)\n"),
            ("plus", "tools/x_stage.py", "B = (" + " +\n  ".join(f'"{w}"' for w in wrapped) + ")\n"),
            ("list", "tools/x_stage.py", "B = [" + ",\n  ".join(f'"{w}"' for w in wrapped) + "]\n"),
            ("block", "tools/x_stage.py", 'B = """\n' + "\n".join(wrapped) + '\n"""\n'),
            ("bare", "tools/x_stage.txt", "\n".join(wrapped) + "\n"),
            ("hex dump", "tools/x_stage.txt", " ".join(hex_text(240)[i:i + 2] for i in range(0, 240, 2)) + "\n"),
        )
        for label, path, text in shapes:
            with self.subTest(label=label):
                self.assertEqual(len(scan(path, text)), 1)

    def test_byte_escapes_and_numbers_as_text(self):
        back = chr(92)
        for path, shape in (("src/x_stage.cpp", 'const char k[] = "%s";\n'), ("tools/x_stage.py", 'k = b"%s"\n')):
            with self.subTest(path=path):
                self.assertEqual(self.names(path, shape % ((back + "x9c") * 17)), ["k"])
                self.assertEqual(scan(path, shape % ((back + "x9c") * 16)), [])
        self.assertEqual(self.names("src/x_stage.cpp", 'auto k = R"(' + "1.5 -2 3\n" * 6 + ')";\n'), ["k"])
        self.assertEqual(self.names("tools/x_stage.py", 'K = "' + ("1 2 3" + back + "n") * 6 + '".split()\n'), ["K"])
        self.assertEqual(scan("tools/x_stage.py", 'K = "' + ("1 2 3" + back + "n") * 5 + '".split()\n'), [])

    def test_block_of_numbers_in_any_file_however_it_is_written(self):
        rows = range(70)
        num = [f"{i * 1.37 + 0.5:.3f}" for i in rows]
        data, code = hex_text(8960), blob_text(4560)
        code = "".join(code[(i * 1301) % 4560] for i in range(4560))
        wrapped = [code[i:i + 76] for i in range(0, 4560, 76)]
        back = chr(92)
        shapes = (
            ("call rows", "py", "T = [" + ",\n".join(f"Fish(carp, {num[i]}, {i}, 3)" for i in rows) + "]\n"),
            ("macro rows", "inc", "".join(f"FISH(carp{i}, {num[i]}f, {i}, 3)\n" for i in rows)),
            ("times a scale", "h", "float t[] = {" + ", ".join(f"{n}f * s" for n in num) + "};\n"),
            ("append", "py", "".join(f"T.append(({num[i]}, {i}, 3))\n" for i in rows)),
            ("push_back", "cpp", "".join(f"  t.push_back({{{num[i]}f, {i}, 3}});\n" for i in rows)),
            ("assignments", "cpp", "".join(f"  t[{i}] = {num[i]}f;\n" for i in rows)),
            ("obj", "obj", "".join(f"v {num[i]} {i} 3.5\n" for i in rows)),
            ("csv", "csv", "".join(f"carp,{num[i]},{i},3\n" for i in rows)),
            ("csv, a name a row", "csv", "".join(f"{letters(i)},{num[i]},{i},3\n" for i in rows)),
            ("toml", "toml", "".join(f"[[fish]]\nx = {num[i]}\ny = {i}\n" for i in rows)),
            ("yaml", "yaml", "".join(f"- x: {num[i]}\n  y: {i}\n" for i in rows)),
            ("json", "json", "[" + ",\n".join(f'{{"x": {num[i]}, "y": {i}}}' for i in rows) + "]\n"),
            ("svg", "svg", '<path d="' + " ".join(f"L{num[i]} {i}" for i in rows) + '"/>\n'),
            ("svg, whole numbers", "svg", '<path d="' + " ".join(f"L{i} {i + 1}" for i in rows) + '"/>\n'),
            ("markdown", "md", "| x | y |\n|---|---|\n" + "".join(f"| {num[i]} | {i} |\n" for i in rows)),
            ("picture", "ppm", "P3 2 2 255\n" + "1 2 3\n" * 70),
            ("table", "h", c_array("kT", 70)),
            ("bytes", "cpp", 'const char k[] = "' + "".join(back + "x" + data[i:i + 2] for i in range(0, 400, 2)) + '";\n'),
            ("hex, 16 of 128", "py", "B = [" + ",\n".join(f'"{data[i:i + 128]}"' for i in range(0, 2048, 128)) + "]\n"),
            ("hex, 128 a line", "py", 'B = """\n' + "\n".join(data[i:i + 128] for i in range(0, 2048, 128)) + '\n"""\n'),
            ("hex, 200 of 8", "py", "B = [" + ",\n".join(f'"{data[i:i + 8]}"' for i in range(0, 1600, 8)) + "]\n"),
            ("hex dump", "txt", "".join(f"{i:08x}: " + " ".join(data[i * 2 + k:i * 2 + k + 2] for k in range(0, 32, 2)) + "\n"
                                        for i in range(0, 1600, 16))),
            ("base64", "txt", "\n".join(wrapped) + "\n"),
            ("base64 of quiet data", "txt", "".join(chr(65 + i) * 12 for i in range(26)) + "\n"),
            ("base64url", "py", 'B = """\n' + "\n".join(wrapped).replace("+", "-").replace("/", "_") + '\n"""\n'),
            ("base64 calls", "py", "".join(f'add("{w}")\n' for w in wrapped)),
        )
        for label, ending, text in shapes:
            with self.subTest(label=label):
                self.assertFalse(watched("assets/plain." + ending))
                hits = scan("assets/plain." + ending, text)
                self.assertEqual([h.name for h in hits], ["(numbers)"], [h.reason for h in hits])

    def test_limits_of_the_block_rule(self):
        def mixed(count, words):
            """`count` numbers with that many different words spread between them."""
            row = []
            for i in range(count):
                row.append(str(100 + i))
                row += [letters(k) for k in range(words) if k * (count - 1) // words == i]
            self.assertEqual(len(row), count + words)
            return " ".join(row) + "\n"

        rows = [(51, 6, 1), (51, 7, 0), (50, 0, 0), (50, 6, 0)]
        rows += [(151, 54, 1), (151, 55, 0), (150, 54, 0)]
        for count, words, hits in rows:
            with self.subTest(count=count, words=words):
                self.assertEqual(len(scan("docs/plain.md", mixed(count, words))), hits)
        # words long before the numbers do not hide them
        prose = " ".join(letters(i) for i in range(300)) + "\n"
        self.assertEqual([h.line for h in scan("docs/plain.md", prose + mixed(51, 6) + prose)], [2])
        # words that come back, or differ in their number only, are the form of the rows and count once
        self.assertEqual(len(scan("docs/plain.md", "".join(f"p{i} {100 + i}\n" for i in range(51)))), 1)

    def test_ordinary_text_with_many_numbers(self):
        cases = (
            ("dates", "md", "".join(f"- 2026-12-{i % 28 + 1:02d}: 0.4.{i}\n" for i in range(80))),
            ("subscripts", "cpp", "".join(f"  r[{i}] = m[{i}][0] * v[0] + m[{i}][1] * v[1];\n" for i in range(80))),
            ("bit sums", "py", "".join(f"v = ((v >> {i}) & {i + 1}) | (({i} << v) & 0x{i:X}F)\n" for i in range(80))),
            ("comparisons", "cpp", "".join(f"  if (n >= {i}u && k != {i + 1}) n = k;\n" for i in range(80))),
            ("pins", "json", "{" + ",\n".join(f'"{letters(i)}.bin": "{hex_text(300)[i:i + 64]}"' for i in range(80)) + "}\n"),
            ("pins on two lines", "json", "".join(f'"path": "{letters(i)}",\n"sha256": "{hex_text(300)[i:i + 64]}"\n'
                                                   for i in range(80))),
        )
        for label, ending, text in cases:
            with self.subTest(label=label):
                self.assertEqual([(h.line, h.reason) for h in scan("docs/plain." + ending, text)], [])
        sums = [hex_text(400)[i:i + 64] for i in range(5)]  # digests without names of their own are text like any other
        self.assertEqual(len(scan("docs/plain.txt", "\n".join(sums) + "\n")), 1)
        self.assertEqual(len(scan("docs/plain.txt", "\n".join(sums[:4]) + "\n")), 1)
        self.assertEqual(scan("docs/plain.txt", "\n".join(sums[:3]) + "\n"), [])
        dump = "".join(f"{i * 16:08x}: {hex_text(400)[i:i + 32]}\n" for i in range(12))  # an address is no name
        self.assertEqual(len(scan("docs/plain.txt", dump)), 1)
        self.assertEqual(len(scan("docs/plain.txt", "".join(f"sum {s}\n" for s in sums + [hex_text(500)[-64:]]))), 1)

    def test_no_text_takes_long_to_read(self):
        program = ("import importlib.util, sys\n"
                   "spec = importlib.util.spec_from_file_location('guard', sys.argv[1])\n"
                   "guard = importlib.util.module_from_spec(spec)\n"
                   "spec.loader.exec_module(guard)\n"
                   "texts = ['12 ' * 200 + 'end', '1' * 20000 + 'x', '1.' * 9000 + 'x', '1_' * 9000 + '!', 'a1' * 9000 + '.',\n"
                   "         '(' * 900, 'a<' * 9000, '-' * 20000, 'a::' * 6000, chr(39) * 9001, '/*' * 9000]\n"
                   "back, two, one, end = chr(92), chr(34), chr(39), chr(10)\n"
                   "rules = ('r = ' + two + (back * 2 + 'd+') * 2 + two + end) * 20\n"
                   "whole = ['x = f' + two + '{' + one + two + one + '}' + two + end + rules,\n"  # valid from Python 3.12 on
                   "         one + (back + 'd') * 30, two + (back + 'd') * 30, 'T = [' + one + 'a' + end + rules]\n"
                   "for text in whole:\n"
                   "    guard.scan_blob('tools/x_stage.py', text.encode())\n"
                   "for text in texts:\n"
                   "    for shape, ending in (('K = %s%s%s', 'py'), ('k = %s%s%s;', 'cpp'), ('%s%s%s', 'txt')):\n"
                   "        for quote in (chr(34), ''):\n"
                   "            guard.scan_blob('tools/x_stage.' + ending, (shape % (quote, text, quote)).encode())\n")
        try:
            done = subprocess.run([sys.executable, "-I", "-c", program, os.path.abspath(__file__)], capture_output=True,
                                  timeout=30, creationflags=getattr(subprocess, "CREATE_NO_WINDOW", 0))
        except subprocess.TimeoutExpired:
            self.fail("not done after 30 seconds")
        self.assertEqual(done.returncode, 0, done.stderr)

    def test_table_in_a_comment_is_reported(self):
        text = "int a;\n// {" + nums(9) + ",\n//  " + nums(9) + "}\nint b;\n"
        self.assertEqual([(h.line, h.end) for h in scan("src/x_stage.cpp", text)], [(2, 3)])
        self.assertEqual(len(scan("tools/x_stage.py", "# [" + nums(17) + "]\n")), 1)

    def test_ordinary_code_is_not(self):
        body = "".join(f"  Set(state, {i}, {i}.5f);\n  if (n == {i}) return {i};\n" for i in range(12))
        cases = (
            ("function", "src/x_stage.cpp", "int F(int n) {\n" + body + "  return 0;\n}\n"),
            ("switch", "src/x_stage.cpp", "int F(int n) { switch (n) {\n"
             + "".join(f"  case {i}: return {i * 2};\n" for i in range(20)) + "  }\n}\n"),
            ("enum", "src/x_stage.h", "enum class Kind : uint8_t {\n"
             + "".join(f"  kKind{i} = {i},\n" for i in range(20)) + "};\n"),
            ("fields", "src/x_stage.h", "struct S {\n" + "".join(f"  float a{i}[3] = {{0, 0, 0}};\n" for i in range(9))
             + "};\n"),
            ("reads", "tools/x_stage.py", "ROW = [" + ", ".join(f"u32(data, {i * 4})" for i in range(20)) + "]\n"),
            ("statements", "tools/x_stage.py", "".join(f"put(buf, {i}, {i})\nx{i} = {i}\n" for i in range(12))),
            ("subscripts", "tools/x_stage.py", "R = [" + ", ".join(f"row[{i}]" for i in range(20)) + "]\n"),
            ("constant subscripts", "src/x_stage.h", "int r[] = {" + ", ".join(f"kRow[{i}]" for i in range(20)) + "};\n"),
            ("offsets", "tools/x_stage.py", "R = [" + ", ".join(f"base + {i * 4}" for i in range(20)) + "]\n"),
            ("repeat", "tools/x_stage.py", "PAD = [0] * 256\n"),
            ("dimensions", "src/x_stage.h", "extern int kA" + "[3]" * 20 + ";\n"),
            ("comparisons", "src/x_stage.cpp", "static_assert(" + " && ".join(
                f"Size({i}, 2) == {i * 2}" for i in range(12)) + ");\n"),
            ("formula", "tools/x_stage.py", "V = (" + ", ".join(
                " + ".join(f"m[{i}][{k}] * v[{k}]" for k in range(3)) for i in range(3)) + ")\n"),
            ("regex", "tools/x_stage.py", 'R = re.compile(r"^(?:' + "|".join(f"{i}[4-9]" for i in range(12)) + ')$")\n'),
            ("comment prose", "src/x_stage.cpp", "// Room 1 has 2 doors, 3 walls (4 or 5), 6 lamps, 7 fish and 8 palms.\n"
             "// It took 9 runs, 10 tries, 11 days, 12 nights; 13 is unlucky, 14 is not, 15, 16 and 17 are.\n"),
            ("long prose", "tools/x_stage.py", 'T = ("the stage is read from the files of the player "\n'
             + '     "and nothing of it is kept in the program "\n' * 6 + ")\n"),
            ("digests", "tools/x_stage.py", "PINS = {" + ", ".join(
                f'"file{i}": "{hex_text(80)[i:i + 64]}"' for i in range(8)) + "}\n"),
            ("rule", "tools/x_stage.py", "# " + "-" * 240 + "\nLINE = '" + "=" * 240 + "'\n"),
            ("apostrophes", "docs/x_stage.md", "It isn't 1 and it isn't 2 (see 3.\n" * 12),
        )
        for label, path, text in cases:
            with self.subTest(label=label):
                self.assertEqual([(h.line, h.reason) for h in scan(path, text)], [])

    def test_table_inside_ordinary_code_is_still_seen(self):
        text = "int F(int n) {\n  if (n) {\n    Use(n, {" + nums(17) + "});\n  }\n  return n;\n}\n"
        self.assertEqual([h.line for h in scan("src/x_stage.cpp", text)], [3])
        # an #if with two opening lines leaves a brace open; the table after it still counts
        text = "#if A\nint F() {\n#else\nint G() {\n#endif\n  return 0;\n}\n" + c_array("kAfter", 17)
        self.assertEqual(self.names("src/x_stage.cpp", text), ["kAfter"])

    def test_two_tables_are_two_hits(self):
        text = c_array("kOne", 17) + c_array("kFew", 3) + c_array("kTwo", 40)
        self.assertEqual(self.names("src/x_stage.h", text), ["kOne", "kTwo"])

    def test_watched_paths(self):
        for path in ("src/doa4_stage_x.h", "src/Doa4Stages.cpp", "src/doa4_sea_data.h", "src/a_bunny_b.h",
                     "src/doa4_host_sfx.cpp", "tools/upscale_run.py", "tools/bc_hd_assets.py", "src/doa2u_grid.h", "tools/doa2u_importer/stages/tables.py",
                     "tools/doa2u_importer/stages/deep/x.bin", "tests/tools/test_stage_content.py"):
            with self.subTest(path=path):
                self.assertTrue(watched(path))
        for path in ("src/doa4_boot.cpp", "README.md"):
            with self.subTest(path=path):
                self.assertFalse(watched(path))

    def test_absolute_local_path_is_reported(self):
        back = chr(92)
        for line in ("C:/" + "Users/me/x", "c:" + back + "users" + back + "me", "C:" + back * 2 + "Users" + back * 2 + "me",
                     "D:/" + "games/x", "C:" + back + "x", "e:/" + "x", "/c/" + "Users/me", "/mnt" + "/c/x", "/Users" + "/me/x",
                     "x=/home" + "/me/x", back + "home" + back + "me" + back, "ls /root" + "/x", "file:///D:/" + "x"):
            with self.subTest(line=line):
                hits = scan("docs/plain.md", "ok\n" + line + "\nok\n")
                self.assertEqual([(h.line, h.name, h.count) for h in hits], [(2, "(path)", 1)])
        for line in ("/home/<name>/x", "GET /users/me", "home/me/x", "Users/me", "http://x.org/a", "https://x.org", "a:/b",
                     "x ? a:/b/", "printf(%d:/%s)", "std::/x", "src/root/x", "$ROOT/root/x", "C:/", "note:" + back + "n"):
            with self.subTest(line=line):
                self.assertEqual([h.reason for h in scan("docs/plain.md", line + "\n")], [])

    def test_binary_data(self):
        for path in ("src/x_stage.dat", "src/other.dat"):  # watched or not
            with self.subTest(path=path):
                self.assertEqual([(h.name, h.count) for h in scan_blob(path, b"RIFF\0\1\2")], [("(binary)", 7)])
                self.assertEqual([h.name for h in scan_blob(path, b"a" * 9000 + b"\0")], ["(binary)"])
                self.assertEqual([h.name for h in scan_blob(path, b"\x89\xfe\xff")], ["(binary)"])
                self.assertEqual(scan_blob(path, b"// caf\xc3\xa9\n"), [])
        table = c_array("kName", 17).encode("ascii")
        self.assertEqual([h.name for h in scan_blob("src/x_stage.h", table)], ["kName"])
        self.assertEqual(scan_blob("src/other.h", table), [])

    def test_this_file_is_clean(self):
        with open(os.path.abspath(__file__), "rb") as f:
            data = f.read()
        self.assertEqual([(h.line, h.reason) for h in scan_blob("tests/tools/test_stage_content.py", data)], [])


class Repo:
    """A temporary repository of made-up files."""

    def __init__(self, case):
        self.tmp = tempfile.TemporaryDirectory(prefix="stage_guard_")
        case.addCleanup(self.tmp.cleanup)
        self.dir = self.tmp.name
        self.git("init", "-q", "-b", "main")

    def git(self, *args):
        env = {k: v for k, v in os.environ.items() if not k.upper().startswith("GIT_")}
        head = ["git", "-C", self.dir, "-c", "core.autocrlf=false", "-c", "commit.gpgsign=false", "-c",
                "core.hooksPath=no-hooks", "-c", "user.name=T", "-c", "user.email=t@example.invalid"]
        done = subprocess.run(head + list(args), capture_output=True, env=env,
                              creationflags=getattr(subprocess, "CREATE_NO_WINDOW", 0))
        if done.returncode:
            raise AssertionError(f"git {args}: {done.stderr.decode('utf-8', 'replace')}")
        return done.stdout.decode("utf-8").strip()

    def write(self, files):
        for path, data in files.items():
            full = os.path.join(self.dir, path)
            if data is None:
                os.remove(full)
                continue
            os.makedirs(os.path.dirname(full), exist_ok=True)
            with open(full, "wb") as f:
                f.write(data if isinstance(data, bytes) else data.encode("utf-8"))
        self.git("add", "-A")

    def commit(self, files):
        self.write(files)
        self.git("commit", "-q", "--allow-empty", "-m", "step")
        return self.git("rev-parse", "HEAD")


class Guard(unittest.TestCase):
    """Which lines of which commits are looked at."""

    def setUp(self):
        self.repo = Repo(self)
        self.base = self.repo.commit({"src/other.h": "int a;\n"})

    def guard(self, commit_range=None, allowed=None, **options):
        """run_guard with the hash of whatever is found put beside each count, so that a test says only {count: why}."""
        commit_range = commit_range or f"{self.base}..HEAD"
        found = run_guard(self.repo.dir, commit_range, allowed={}, **options).hits
        allowed = {key: {count: (why, " ".join(h.digest for h in found if (h.path, h.name, h.count) == (*key, count)))
                         for count, why in counts.items()} for key, counts in (allowed or {}).items()}
        return run_guard(self.repo.dir, commit_range, allowed=allowed, **options).hits

    def hits(self, commit_range=None, **options):
        return [(h.commit, h.path, h.line) for h in self.guard(commit_range, **options)]

    def test_an_entry_is_for_one_text(self):
        path, key = "src/x_stage.h", ("src/x_stage.h", "kName")
        commit = self.repo.commit({path: "int a;\n" + c_array("kName", 17)})
        (hit,) = self.guard()
        self.assertRegex(hit.digest, r"^[0-9a-f]{12}$")
        self.assertIn(hit.digest, describe(hit))  # what whoever lists it has to write down
        changed = self.repo.commit({path: "int a;\n" + c_array("kName", 17, start=2)})  # as many numbers, others

        def left(entry):
            return [h.commit for h in run_guard(self.repo.dir, f"{self.base}..HEAD", allowed={key: {17: entry}}).hits]
        (_, other) = self.guard()
        self.assertEqual(left(("ours", hit.digest)), [changed])
        self.assertEqual(left(("ours", hit.digest + " " + other.digest)), [])
        for entry in (("ours", ""), ("ours", hit.digest[:-1]), ("ours", "0" * 12), (" ", hit.digest)):
            self.assertEqual(left(entry), [commit, changed], entry)
        # the same text further down in the file, or with other line ends, is the same
        before = self.repo.git("rev-parse", "HEAD")
        self.repo.commit({path: ("int a;\nint b;\n" + c_array("kName", 17)).replace("\n", "\r\n").encode()})
        self.assertEqual(run_guard(self.repo.dir, f"{before}..HEAD", allowed={key: {17: ("ours", hit.digest)}}).hits, [])

    def test_every_kind_of_hit_has_its_own_hash(self):
        bad = "// C:/" + "Users/%s\n"
        rows = "".join(f"v {i}.5 2.5 3.5\n" for i in range(40))
        for path, first, second in (("src/a.bin", b"\0\1\2", b"\0\1\3"), ("src/a.h", bad % "me", bad % "you"),
                                    ("assets/a.obj", rows, rows.replace("5 ", "25 ")),
                                    ("tools/a_stage.json", "[" + nums(17) + "]\n", "[" + nums(17, 2) + "]\n")):
            with self.subTest(path=path):
                digests = []
                for data in (first, second):
                    before = self.repo.git("rev-parse", "HEAD")
                    self.repo.commit({path: data})
                    (hit,) = self.guard(f"{before}..HEAD")
                    digests.append(hit.digest)
                self.assertEqual(len(set(digests)), 2)

    def test_the_real_list_has_a_reason_and_hashes(self):
        for key, counts in ALLOWED.items():
            for count, (why, hashes) in counts.items():
                self.assertTrue(why.strip() and re.fullmatch(r"[0-9a-f]{12}( [0-9a-f]{12})*", hashes), (key, count))

    def test_listed_array_with_reason_passes(self):
        path = "src/x_stage.h"
        commit = self.repo.commit({path: c_array("kName", 17) + c_array("kOther", 17)})
        listed = {(path, "kName"): {17: "drawn by us, 2026-12-20"}}
        self.assertEqual(self.hits(), [(commit, path, 1), (commit, path, 2)])
        self.assertEqual(self.hits(allowed=listed), [(commit, path, 2)])
        self.assertEqual(len(self.hits(allowed={(path, "kName"): {17: "  "}})), 2)
        self.assertEqual(len(self.hits(allowed={("src/y_stage.h", "kName"): {17: "drawn by us"}})), 2)
        # the entry is for the table that was looked at: one of another size is a hit again, bigger or smaller
        self.assertEqual(len(self.hits(allowed={(path, "kName"): {18: "drawn by us"}})), 2)
        grown = self.repo.commit({path: c_array("kName", 900) + c_array("kOther", 17)})
        self.assertEqual(self.hits(f"{commit}..HEAD", allowed=listed), [(grown, path, 1)])

    def test_several_counts_of_one_name(self):
        path = "assets/plain.txt"
        prose = " ".join(letters(i) for i in range(200)) + "\n"
        rows = [f"{100 + i} {i} 7\n" for i in range(30)]
        self.repo.commit({path: "".join(rows[:20])})
        self.repo.commit({path: "".join(rows[:20]) + prose + "".join(rows)})  # a second block in a later commit
        both = {60: "our first", 90: "our second"}
        self.assertEqual(len(self.hits()), 2)
        self.assertEqual(self.hits(allowed={(path, "(numbers)"): both}), [])
        self.assertEqual([h[2] for h in self.hits(allowed={(path, "(numbers)"): {60: "our first"}})], [22])
        self.assertEqual([h[2] for h in self.hits(allowed={(path, "(numbers)"): {60: " ", 90: "our second"}})], [1])

    def test_a_listed_array_does_not_hide_what_else_is_in_it(self):
        path = "tools/x_stage.py"
        listed = {(path, "T"): {17: "ours"}}
        data = hex_text(6100)
        inside = (
            ("hex", ",\n".join(f'"{data[i * 60 + i % 7:][:60]}"' for i in range(100))),
            ("times a scale", ",\n".join(f"{i}.5 * s" for i in range(100))),
            ("short calls", ",\n".join(f"Key(s, {i}, 7)" for i in range(100))),
        )
        for label, rows in inside:
            with self.subTest(label=label):
                before = self.repo.git("rev-parse", "HEAD")
                self.repo.commit({path: "T = [" + nums(17) + ",\n" + rows + "]\n"})
                hits = self.guard(f"{before}..HEAD", allowed=listed)
                self.assertEqual([h.name for h in hits], ["(numbers)"])
                self.assertGreater(hits[0].count, 50)
        # a few rows that come later hide behind a big count no better
        big = "T = [\n" + "".join(f"{i}.5,\n" for i in range(400))
        before = self.repo.commit({path: big + "]\n"})
        self.repo.commit({path: big + "".join(f'"{data[i * 60:][:60]}",\n' for i in range(4)) + "]\n"})
        hits = self.guard(f"{before}..HEAD", allowed={(path, "T"): {400: "ours"}})
        self.assertEqual([(h.name, h.count) for h in hits], [("(numbers)", 460)])
        self.assertEqual(self.hits(f"{before}..HEAD", allowed={(path, "T"): {400: "ours"}, (path, "(numbers)"): {460: "ours"}}), [])
        # what the array rule has read is not told twice, also for two arrays that share a line
        for text in (big + "]\n", "A = [" + nums(40) + "]; B = [" + nums(40) + "]\n"):
            self.assertNotIn("(numbers)", [h.name for h in scan(path, text)])
        text = "A = [" + nums(17) + "]; B = [" + nums(17) + f", '{data[:240]}']\n"
        self.assertEqual([h.name for h in scan(path, text)].count("(numbers)"), 1)
        # a big array somewhere else in the file is no excuse
        self.assertEqual([h.name for h in scan(path, text + big + "]\n")].count("(numbers)"), 1)

    def test_table_without_a_name_cannot_be_listed(self):
        path = "tools/x_stage.py"
        self.repo.commit({path: "def f():\n    return [" + nums(17) + "]\n"})
        self.assertEqual(len(self.hits(allowed={(path, None): {17: "why"}, (path, ""): {17: "why"}})), 1)

    def test_block_in_an_unwatched_file(self):
        path = "assets/plain.obj"
        rows = ["v 1.5 2.5 3.5\n"] * 40
        commit = self.repo.commit({path: "o x\n" + "".join(rows)})
        self.assertEqual(self.hits(), [(commit, path, 2)])
        self.assertEqual(self.hits(allowed={(path, "(numbers)"): {120: "our cube"}}), [])
        # rows between lines that were there before are one block
        frame = self.repo.commit({"assets/frame.txt": "{\n}\n" * 30})
        filled = self.repo.commit({"assets/frame.txt": "{\n1.5 2.5\n}\n" * 30})
        self.assertEqual(self.hits(f"{frame}..HEAD"), [(filled, "assets/frame.txt", 2)])
        # new digests whose names stand in the lines that were there before
        old, new = ("".join(f'"path": "{letters(i)}",\n"sha256": "{hex_text(300)[i + at:i + at + 64]}"\n' for i in range(20))
                    for at in (0, 90))
        pins = self.repo.commit({"assets/pins.json": old})
        self.repo.commit({"assets/pins.json": new})
        self.assertEqual(self.hits(f"{pins}..HEAD"), [])
        # only the added lines are judged: one more row in a listed block is no new block
        self.repo.commit({path: "o x\n" + "".join(rows) + "v 1 2 3\n"})
        self.assertEqual(self.hits(f"{filled}..HEAD"), [])

    def test_array_added_and_removed_inside_the_range_is_reported(self):
        first = self.repo.commit({"src/x_stage.h": "int a;\n" + c_array("kName", 17)})
        self.repo.commit({"src/x_stage.h": "int a;\n"})
        self.assertEqual(self.hits(), [(first, "src/x_stage.h", 2)])

    def test_table_spread_over_commits_is_judged_as_it_stands(self):
        path = "src/x_stage.h"
        row1, row2, row3 = ("  " + nums(10, start) + ",\n" for start in (1, 11, 21))

        def commit(*rows, after=""):
            return self.repo.commit({path: "int kRows[] = {\n" + "".join(rows) + "};\n" + after})

        commit(row1)
        self.assertEqual(self.hits(), [])
        second = commit(row1, row2)
        self.assertEqual(self.hits(), [(second, path, 1)])
        # a line elsewhere in the file does not make the old table ours again, a line inside it does
        third = commit(row1, row2, after="int more;\n")
        self.assertEqual(self.hits(f"{second}..HEAD"), [])
        fourth = commit(row1, row2, row3, after="int more;\n")
        self.assertEqual(self.hits(f"{third}..HEAD"), [(fourth, path, 1)])
        # twenty numbers are left, but taking a row out adds no line
        commit(row1, row3, after="int more;\n")
        self.assertEqual(self.hits(f"{fourth}..HEAD"), [])

    def test_only_added_lines_are_searched_for_paths_in_every_file(self):
        bad = "// C:/" + "Users/me\n"
        for path in ("src/x_stage.h", "src/plain.h"):
            with self.subTest(path=path):
                before = self.repo.git("rev-parse", "HEAD")
                first = self.repo.commit({path: "int a;\n" + bad})
                self.assertEqual(self.hits(f"{before}..HEAD"), [(first, path, 2)])
                self.assertEqual(self.hits(f"{before}..HEAD", allowed={(path, "(path)"): {1: "a made-up one"}}), [])
                self.repo.commit({path: "int a;\n" + bad + "int b;\n"})
                self.assertEqual(self.hits(f"{first}..HEAD"), [])

    def test_unwatched_file_and_rename_to_a_watched_name(self):
        text = c_array("kName", 17)
        self.repo.commit({"src/boot.h": text})
        self.assertEqual(self.hits(), [])
        moved = self.repo.commit({"src/boot.h": None, "src/boot_stage.h": text})
        self.assertEqual(self.hits(), [(moved, "src/boot_stage.h", 1)])

    def test_binary_file(self):
        for path in ("tools/doa2u_importer/stages/a.bin", "src/plain.bin"):
            with self.subTest(path=path):
                before = self.repo.git("rev-parse", "HEAD")
                commit = self.repo.commit({path: b"\0\1\2"})
                self.assertEqual(self.hits(f"{before}..HEAD"), [(commit, path, 1)])
                self.assertEqual(self.hits(f"{before}..HEAD", allowed={(path, "(binary)"): {3: "our icon"}}), [])
                changed = self.repo.commit({path: b"\0\1\3"})
                self.assertEqual(self.hits(f"{commit}..HEAD"), [(changed, path, 1)])
                self.repo.commit({path: None})
                self.assertEqual(self.hits(f"{changed}..HEAD"), [])

    def test_first_commit_of_a_history(self):
        self.repo.git("checkout", "-q", "--orphan", "fresh")
        commit = self.repo.commit({"src/x_stage.h": c_array("kName", 17)})
        self.assertEqual(self.hits(), [(commit, "src/x_stage.h", 1)])

    def test_merge_and_exclude(self):
        path = "src/x_stage.h"
        self.repo.git("checkout", "-q", "-b", "theirs")
        theirs = self.repo.commit({path: c_array("kTheirs", 17), "src/art.bin": b"\0\1"})
        self.repo.git("checkout", "-q", "main")
        self.repo.commit({"src/y_stage.h": "int y;\n"})
        self.repo.git("merge", "-q", "--no-ff", "-m", "merge", "theirs")
        self.assertEqual({h[0] for h in self.hits()}, {theirs})
        self.assertEqual(self.hits(exclude=["theirs"]), [])
        result = run_guard(self.repo.dir, f"{self.base}..HEAD", exclude=["theirs"])
        self.assertEqual((result.commits, result.skipped), (2, 1))
        # lines written in the merge itself are in neither parent
        self.repo.git("checkout", "-q", "theirs")
        self.repo.commit({"src/z.h": "int z;\n"})
        self.repo.git("checkout", "-q", "main")
        self.repo.git("merge", "-q", "--no-ff", "--no-commit", "theirs")
        own = self.repo.commit({path: c_array("kTheirs", 17) + c_array("kOwn", 17), "src/new.bin": b"\0\2"})
        self.assertEqual(len(self.repo.git("rev-list", "--parents", "-1", own).split()), 3)
        self.assertEqual(self.hits(exclude=["theirs"]), [(own, "src/new.bin", 1), (own, path, 2)])

    def test_merge_where_both_sides_changed_the_file(self):
        path = "src/x_stage.h"
        middle = "int m;\n" * 9
        start = self.repo.commit({path: "int top;\n" + middle + "int end;\n"})
        self.repo.git("checkout", "-q", "-b", "theirs")
        self.repo.commit({path: "int top;\n" + middle + c_array("kTheirs", 17)})
        self.repo.git("checkout", "-q", "main")
        self.repo.commit({path: "int ours;\n" + middle + "int end;\n"})
        self.repo.git("merge", "-q", "--no-ff", "-m", "merge", "theirs")
        self.assertEqual(self.hits(f"{start}..HEAD", exclude=["theirs"]), [])


class CommandLine(unittest.TestCase):
    """Exit codes and what is said."""

    def setUp(self):
        self.repo = Repo(self)
        self.base = self.repo.commit({"src/other.h": "int a;\n"})
        self.clean = self.repo.commit({"src/x_stage.h": "int a;\n", "src/other.h": "int b;\n"})
        self.bad = self.repo.commit({"src/x_stage.h": "int a;\n" + c_array("kName", 17)})

    def run_main(self, *args):
        out, err = io.StringIO(), io.StringIO()
        with contextlib.redirect_stdout(out), contextlib.redirect_stderr(err):
            try:
                code = guard_main(["--repo", self.repo.dir, *args])
            except SystemExit as stop:
                code = stop.code
        return code, out.getvalue(), err.getvalue()

    def test_clean_says_what_it_looked_at(self):
        code, out, _ = self.run_main("--range", f"{self.base}..{self.clean}")
        self.assertEqual((code, out), (0, "clean: 1 commit(s), 2 file(s), 1 watched and 1 seen by the block rule only; "
                                          "0 commit(s) skipped\n"))
        code, out, _ = self.run_main("--range", f"{self.base}..{self.bad}", "--exclude", self.clean)
        self.assertEqual(code, 1)

    def test_nothing_to_look_at_is_not_clean(self):
        for label, args in (("all excluded", ["--range", f"{self.base}..{self.bad}", "--exclude", self.bad]),
                            ("empty", ["--range", f"{self.bad}..{self.bad}"])):
            with self.subTest(label=label):
                code, out, err = self.run_main(*args)
                self.assertEqual((code, out), (2, ""))
                self.assertIn("nothing to check", err)

    def test_hit_line(self):
        code, out, _ = self.run_main("--range", f"{self.base}..{self.bad}")
        text = hashlib.sha256(c_array("kName", 17).strip().encode()).hexdigest()[:12]
        self.assertEqual((code, out), (1, f"{self.bad[:12]} src/x_stage.h:2: kName holds 17 numbers (limit 16) [{text}]\n"))

    def test_a_check_that_could_not_be_made_is_not_clean(self):
        good = f"{self.base}..{self.clean}"
        cases = (("no such ref", ["--range", "nothing..HEAD"]), ("no dots", ["--range", "HEAD"]),
                 ("three dots", ["--range", f"{self.base}...{self.clean}"]), ("open end", ["--range", f"{self.base}.."]),
                 ("backwards", ["--range", f"{self.clean}..{self.base}"]),
                 ("bad exclude", ["--range", good, "--exclude", "nothing"]), ("no range", []),
                 ("no repository", ["--range", good, "--repo", os.path.join(self.repo.dir, "missing")]))
        for label, args in cases:
            with self.subTest(label=label):
                code, out, err = self.run_main(*args)
                self.assertEqual((code, out), (2, ""))
                self.assertNotEqual(err.strip(), "")

    def test_missing_object_is_not_clean(self):
        blob = self.repo.git("rev-parse", f"{self.clean}:src/x_stage.h")
        full = os.path.join(self.repo.dir, ".git", "objects", blob[:2], blob[2:])
        os.chmod(full, 0o666)
        os.remove(full)
        code, out, _ = self.run_main("--range", f"{self.base}..{self.clean}")
        self.assertEqual((code, out), (2, ""))

    def test_a_fault_in_the_guard_is_not_a_hit(self):
        with mock.patch(f"{__name__}.scan_blob", side_effect=ValueError("fault")):
            code, out, err = self.run_main("--range", f"{self.base}..{self.clean}")
        self.assertEqual((code, out), (2, ""))
        self.assertIn("fault", err)

    def test_git_variables_of_a_hook_are_ignored(self):
        with mock.patch.dict(os.environ, {"GIT_DIR": os.path.join(self.repo.dir, "missing")}):
            self.assertEqual(self.run_main("--range", f"{self.base}..{self.bad}")[0], 1)

    def test_as_a_program(self):
        for last, code in ((self.clean, 0), (self.bad, 1), ("nothing", 2)):
            with self.subTest(code=code):
                done = subprocess.run([sys.executable, "-I", os.path.abspath(__file__), "--range", f"{self.base}..{last}",
                                       "--repo", self.repo.dir], capture_output=True,
                                      creationflags=getattr(subprocess, "CREATE_NO_WINDOW", 0))
                self.assertEqual(done.returncode, code, done.stderr)


if __name__ == "__main__":
    if any(arg.split("=")[0] in ("--range", "--exclude", "--repo") for arg in sys.argv[1:]):
        sys.exit(guard_main(sys.argv[1:]))
    unittest.main()
