"""The costume library manifest, format 2: a reader that gives the game's verdicts (DOA2U phase 2 plan, Task 13a).
Standard library only; our code (MIT).

A port of src/doa4_library.cpp: ParseLibraryManifest (BOM, line ends, words, comments, header), class Format2 (Line,
FileLine, PartLine, OutfitLine, BodyLine, PackageLine, Finish, Short, Find, PackageOf), the word rules Words, Number,
Sha1Text, LabelText and RowNameText, suits::SafeFileName (src/doa4_suits_manifest.cpp), LookOf and Identity(Outfit);
and of tests/host/library_host_test.cpp: Render (with RolesText, RowText, Hex) and VerdictLines. render(parse(data)) is
the verdict form of tests/data/library_manifest_cases/README.md, line for line; tests/tools/test_doa2u_manifest2.py
checks it against every shared case.

The reader works on bytes. Text is decoded as latin-1 (one character per byte), so every str here encodes back to the
game's bytes with .encode("latin-1"); every character class is written out in ASCII (never str.isdigit, split() with no
argument, strip() or a regex class, which accept more than the C++ code does).

parse() is ParseLibraryManifest only. Load's per-outfit checks (CheckOutfit, doa4_library.cpp:677-725: characters 22 and
23, retail rows against her heads, sizes against kEntryLimit, the files' bytes) and the list's refusal of a duplicate
identity are not here; nor is Load's 1 MiB cap, which check_cap() gives separately. A `doa4-costumes 1` header is
format 1, which this module does not read: parse() answers it with its own text "format 1 is not checked here".
"""
import hashlib
from dataclasses import dataclass, field

# doa4_library.h:30, :71-73; doa4_library.cpp:46; doa4_suits.h:39.
OWN_HEAD = 255
MAX_UNDERWEAR = 4
MAX_ROWS = 16
LEON = 8
CHARACTERS = 25
MANIFEST_LIMIT = 1 << 20
UINT64_MAX = (1 << 64) - 1

ROLES = ("surface", "arm-roll", "chains", "head-chains", "grids", "accessories", "materials", "eyes",
         "neck")  # kRoles :187-188; neck: DOA2U fix 4 (the C++ kRoles gains it in fix 4 Task 3)

KIND_PART, KIND_NONE, KIND_RETAIL = "part", "none", "retail"
FORMAT1_TEXT = "format 1 is not checked here"

_DIGITS = frozenset("0123456789")
_UPPER = frozenset("ABCDEFGHIJKLMNOPQRSTUVWXYZ")
_LOWER = frozenset("abcdefghijklmnopqrstuvwxyz")
_LOWER_HEX = frozenset("0123456789abcdef")
_LABEL = _UPPER | _LOWER | _DIGITS | frozenset("._-")
_FILE_NAME = _LABEL
_ROW_NAME = _UPPER | _DIGITS | frozenset("_")
_BOM = "\xef\xbb\xbf"


@dataclass(frozen=True)
class File:
    name: str
    size: int
    sha1: str


@dataclass(frozen=True)
class FilePair:
    tpr: File
    cat: File


@dataclass
class PackageRef:
    """One model's package: roles as (role, File) sorted by role name; empty when no package line names the model."""
    model: File
    roles: list = field(default_factory=list)


@dataclass
class Part:
    """A `part` line."""
    character: int
    id: str
    files: FilePair
    row_name: str
    package: PackageRef = None


@dataclass
class PartRef:
    """One parts-list entry of an outfit (one row)."""
    kind: str = KIND_NONE
    id: str = ""          # KIND_PART: the part's id
    retail: int = 0       # KIND_RETAIL: n of retail:<n>
    files: FilePair = None  # KIND_PART: the part's files
    row_name: str = ""    # KIND_PART: the part's; KIND_NONE: NO_GLASSES for Leon, else ORIGINAL; KIND_RETAIL: empty


@dataclass
class Outfit:
    character: int = 0
    label: str = ""
    underwear: int = 0
    parts: list = field(default_factory=list)     # PartRef, row order
    bodies: list = field(default_factory=list)    # FilePair, U of them (`body default` repeats body 0)
    packages: list = field(default_factory=list)  # PackageRef: each body in body order, then each part row in row order


@dataclass
class Result:
    """ParseResult: error "" when accepted. line is the number Render reads from the error (0 when it names none)."""
    error: str = ""
    line: int = 0
    parts: list = field(default_factory=list)
    outfits: list = field(default_factory=list)

    @property
    def ok(self):
        return not self.error


def _words(line):
    """Words :48-58: split on space and tab only."""
    out = []
    i, n = 0, len(line)
    while i < n:
        while i < n and line[i] in (" ", "\t"):
            i += 1
        start = i
        while i < n and line[i] not in (" ", "\t"):
            i += 1
        if i > start:
            out.append(line[start:i])
    return out


def _number(text, maximum):
    """Number :60-71: 1-20 ASCII digits, a value that fits 64 bits and is at most `maximum`; else None."""
    if not text or len(text) > 20:
        return None
    if any(c not in _DIGITS for c in text):
        return None
    value = int(text)
    if value > UINT64_MAX or value > maximum:
        return None
    return value


def _sha1_text(text):  # Sha1Text :73-79
    return len(text) == 40 and all(c in _LOWER_HEX for c in text)


def _label_text(text):  # LabelText :81-90
    return 1 <= len(text) <= 32 and all(c in _LABEL for c in text)


def _row_name_text(text):  # RowNameText :178-185
    return 1 <= len(text) <= 24 and all(c in _ROW_NAME for c in text)


def _safe_file_name(name):  # suits::SafeFileName, doa4_suits_manifest.cpp:72-80
    return 1 <= len(name) <= 64 and name[0] != "." and all(c in _FILE_NAME for c in name)


def _at(line, what):  # At :92
    return "line %d: %s" % (line, what)


def _quoted(word):  # Quoted :94
    return "'" + word + "'"


def _line_of(error):
    """Render :712: atoi of the text after a leading "line ", else 0."""
    if not error.startswith("line "):
        return 0
    k = 5
    while k < len(error) and error[k] in _DIGITS:
        k += 1
    return int(error[5:k]) if k > 5 else 0


def _failed(error):
    return Result(error=error, line=_line_of(error))


class _Format2:
    """class Format2 :191-420: one line() call per line after the header, then finish(). Each returns "" or the error."""

    def __init__(self):
        self.parts = []
        self.outfits = []
        self.files = {}         # name -> (File, line)
        self.part_lines = {}    # (character, id) -> (line, index into parts)
        self.packages = {}      # model tpr name -> (PackageRef, line)
        self.model_tprs = set()  # the tprs of every body and part line
        self.open = False       # the last outfit still takes body lines
        self.outfit_line = 0
        self.outfit_labels = {}  # label -> its outfit line

    def line(self, n, w):
        if self.open and w[0] != "body":
            return self._short()
        handler = {"file": self._file_line, "part": self._part_line, "outfit": self._outfit_line,
                   "body": self._body_line, "package": self._package_line}.get(w[0])
        if handler is None:
            return _at(n, "unknown line " + _quoted(w[0]))
        return handler(n, w)

    def finish(self):
        if self.open:
            return self._short()
        for ref, line in sorted(self.packages.values(), key=lambda p: p[1]):
            if ref.model.name not in self.model_tprs:
                return _at(line, "package model " + _quoted(ref.model.name) + " is not the tpr of a body or part line")
        for part in self.parts:
            part.package = self._package_of(part.files.tpr)
        for o in self.outfits:
            for b in o.bodies:
                o.packages.append(self._package_of(b.tpr))
            for p in o.parts:
                if p.kind == KIND_PART:
                    o.packages.append(self._package_of(p.files.tpr))
        return ""

    def _find(self, n, name):
        """(File, "") or (None, the error)."""
        got = self.files.get(name)
        if got is None:
            return None, _at(n, "file " + _quoted(name) + " has no file line")
        return got[0], ""

    def _short(self):
        o = self.outfits[-1]
        return _at(self.outfit_line, "outfit %s needs %d body lines, it has %d" % (_quoted(o.label), o.underwear,
                                                                                   len(o.bodies)))

    def _package_of(self, model):
        got = self.packages.get(model.name)
        if got is None:
            return PackageRef(model, [])
        return PackageRef(got[0].model, list(got[0].roles))

    def _file_line(self, n, w):
        if len(w) != 4:
            return _at(n, "a file line has 4 words, this one has %d" % len(w))
        if not _safe_file_name(w[1]):
            return _at(n, "bad file name " + _quoted(w[1]))
        size = _number(w[2], UINT64_MAX)
        if size is None:
            return _at(n, "bad size " + _quoted(w[2]))
        if not _sha1_text(w[3]):
            return _at(n, "bad sha1 " + _quoted(w[3]))
        if w[1] in self.files:
            return _at(n, "file %s is declared twice (first on line %d)" % (_quoted(w[1]), self.files[w[1]][1]))
        self.files[w[1]] = (File(w[1], size, w[3]), n)
        return ""

    def _part_line(self, n, w):
        if len(w) != 6:
            return _at(n, "a part line has 6 words, this one has %d" % len(w))
        v = _number(w[1], CHARACTERS - 1)
        if v is None:
            return _at(n, "bad character " + _quoted(w[1]))
        if not _label_text(w[2]):
            return _at(n, "bad part id " + _quoted(w[2]))
        if w[2] == "none":
            return _at(n, "part id 'none' is reserved")
        tpr, why = self._find(n, w[3])
        if tpr is None:
            return why
        cat, why = self._find(n, w[4])
        if cat is None:
            return why
        if not _row_name_text(w[5]):
            return _at(n, "bad row name " + _quoted(w[5]))
        key = (v, w[2])
        if key in self.part_lines:
            return _at(n, "part %s of character %d is declared twice (first on line %d)" % (
                _quoted(w[2]), v, self.part_lines[key][0]))
        self.part_lines[key] = (n, len(self.parts))
        self.model_tprs.add(tpr.name)
        self.parts.append(Part(v, w[2], FilePair(tpr, cat), w[5], None))
        return ""

    def _outfit_line(self, n, w):
        if len(w) != 5:
            return _at(n, "an outfit line has 5 words, this one has %d" % len(w))
        o = Outfit()
        v = _number(w[1], CHARACTERS - 1)
        if v is None:
            return _at(n, "bad character " + _quoted(w[1]))
        o.character = v
        if not _label_text(w[2]):
            return _at(n, "bad label " + _quoted(w[2]))
        o.label = w[2]
        if o.label in self.outfit_labels:
            return _at(n, "outfit %s is declared twice (first on line %d)" % (_quoted(w[2]), self.outfit_labels[o.label]))
        self.outfit_labels[o.label] = n
        u = _number(w[3], MAX_UNDERWEAR)
        if u is None or u == 0:
            return _at(n, "bad underwear count " + _quoted(w[3]))
        o.underwear = u
        entries = w[4].split(",")
        if any(e == "" for e in entries):
            return _at(n, "bad parts list " + _quoted(w[4]))
        if len(entries) > MAX_ROWS:
            return _at(n, "a parts list has 1 to %d entries, this one has %d" % (MAX_ROWS, len(entries)))
        for e in entries:
            if e == "none":
                ref = PartRef(kind=KIND_NONE, row_name="NO_GLASSES" if o.character == LEON else "ORIGINAL")
            elif e[:7] == "retail:":
                r = _number(e[7:], OWN_HEAD - 1)
                if r is None:
                    return _at(n, "bad retail head " + _quoted(e))
                ref = PartRef(kind=KIND_RETAIL, retail=r)
            else:
                got = self.part_lines.get((o.character, e))
                if got is None:
                    return _at(n, "%s is not a part of character %d in this source" % (_quoted(e), o.character))
                part = self.parts[got[1]]
                ref = PartRef(kind=KIND_PART, id=part.id, files=part.files, row_name=part.row_name)
            for had in o.parts:
                if had.kind == ref.kind and had.id == ref.id and had.retail == ref.retail:
                    return _at(n, "parts list entry " + _quoted(e) + " is named twice")
            o.parts.append(ref)
        self.outfits.append(o)
        self.open = True
        self.outfit_line = n
        return ""

    def _body_line(self, n, w):
        if not self.open:
            return _at(n, "a body line that no outfit asked for")
        o = self.outfits[-1]
        if len(w) == 2 and w[1] == "default":
            if not o.bodies:
                return _at(n, "body default cannot be the first body")
            o.bodies.append(o.bodies[0])
        elif len(w) == 3:
            tpr, why = self._find(n, w[1])
            if tpr is None:
                return why
            cat, why = self._find(n, w[2])
            if cat is None:
                return why
            self.model_tprs.add(tpr.name)
            o.bodies.append(FilePair(tpr, cat))
        else:
            return _at(n, "a body line has 3 words, or 2 for body default; this one has %d" % len(w))
        self.open = len(o.bodies) < o.underwear
        return ""

    def _package_line(self, n, w):
        if len(w) < 3:
            return _at(n, "a package line has at least 3 words, this one has %d" % len(w))
        model, why = self._find(n, w[1])
        if model is None:
            return why
        if model.name in self.packages:
            return _at(n, "file %s already has a package (line %d)" % (_quoted(model.name),
                                                                        self.packages[model.name][1]))
        roles = []
        for entry in w[2:]:
            eq = entry.find("=")
            if eq <= 0 or eq + 1 == len(entry):
                return _at(n, "bad package entry " + _quoted(entry))
            role = entry[:eq]
            if role not in ROLES:
                return _at(n, "unknown package role " + _quoted(role))
            if any(have == role for have, _ in roles):
                return _at(n, "package role " + _quoted(role) + " named twice")
            f, why = self._find(n, entry[eq + 1:])
            if f is None:
                return why
            roles.append((role, f))
        roles.sort(key=lambda r: r[0])
        if not any(role == "surface" for role, _ in roles):
            return _at(n, "a package needs a surface file")
        self.packages[model.name] = (PackageRef(model, roles), n)
        return ""


def parse(data: bytes) -> Result:
    """ParseLibraryManifest :424-503 for format 2. `data` is the manifest's bytes. Returns a Result: skipped (error set,
    nothing else) or accepted (parts and outfits, packages filled)."""
    text = bytes(data).decode("latin-1")
    if text.startswith(_BOM):  # :425-427, one BOM only
        text = text[3:]
    header = False
    v2 = None
    line_no = 0
    pos, end = 0, len(text)
    while pos < end:
        nl = text.find("\n", pos)
        if nl < 0:
            line, pos = text[pos:], end
        else:
            line, pos = text[pos:nl], nl + 1
        line_no += 1
        if line.endswith("\r"):  # :442, one CR only
            line = line[:-1]
        w = _words(line)
        if not w or w[0][0] == "#":
            continue
        if not header:
            if w == ["doa4-costumes", "2"]:
                v2 = _Format2()
            elif w == ["doa4-costumes", "1"]:
                return _failed(FORMAT1_TEXT)
            else:
                return _failed(_at(line_no, "not a doa4-costumes 1 manifest"))
            header = True
            continue
        why = v2.line(line_no, w)
        if why:
            return _failed(why)
    if not header:
        return _failed("empty manifest")
    why = v2.finish()
    if why:
        return _failed(why)
    return Result(parts=v2.parts, outfits=v2.outfits)


def look_of(outfit: Outfit, v: int) -> tuple[int, int]:
    """LookOf :117-120: record v of the outfit as (body, row); v = row * U + body."""
    if outfit.underwear <= 0:
        return 0, 0
    return v % outfit.underwear, v // outfit.underwear


def identity(outfit: Outfit) -> str:
    """Identity(Outfit) :122-158 (doa4_library.h:124-134) as 40 lower-case hex digits; all zeros when a sha1 is not 40
    lower-case hex digits (outside the parser's contract)."""
    good = True

    def sha(f):
        nonlocal good
        good = good and _sha1_text(f.sha1)
        return f.sha1

    text = "doa4-outfit-2\ncharacter %d\nunderwear %d\nrows %d\n" % (outfit.character, outfit.underwear,
                                                                     len(outfit.parts))
    for b in outfit.bodies:
        text += "body " + sha(b.tpr) + " " + sha(b.cat) + "\n"
    for p in outfit.parts:
        if p.kind == KIND_PART:
            text += "row " + sha(p.files.tpr) + " " + sha(p.files.cat) + "\n"
        elif p.kind == KIND_NONE:
            text += "row none\n"
        else:
            text += "row retail:%d\n" % p.retail
    for p in outfit.packages:
        roles = sorted(p.roles, key=lambda r: r[0])
        text += "package"
        if not roles:
            text += " -"
        for role, f in roles:
            text += " " + role + "=" + sha(f)
        text += "\n"
    if not good:
        return "0" * 40
    return hashlib.sha1(text.encode("latin-1")).hexdigest()


def _roles_text(p):  # RolesText, library_host_test.cpp:690-695
    if not p.roles:
        return "-"
    return " ".join(role + "=" + f.name for role, f in p.roles)


def _row_text(r):  # RowText :697-707
    if r.kind == KIND_PART:
        return "part %s %s %s %s" % (r.id, r.files.tpr.name, r.files.cat.name, r.row_name)
    if r.kind == KIND_NONE:
        return "none " + r.row_name
    return "retail %d" % r.retail + ("" if not r.row_name else " " + r.row_name)


def render(result: Result) -> list[str]:
    """Render, library_host_test.cpp:710-774: the verdict lines of the case folder's README for a Result."""
    if result.error:
        return ["result=skipped", "skip_line=%d" % result.line, "error=" + result.error]
    out = ["result=ok"]
    files = []

    def add(f):
        key = (f.name, f.size, f.sha1)
        if key not in files:
            files.append(key)

    for p in result.parts:
        add(p.files.tpr)
        add(p.files.cat)
        for _role, f in p.package.roles:
            add(f)
    for o in result.outfits:
        for b in o.bodies:
            add(b.tpr)
            add(b.cat)
        for p in o.parts:
            if p.kind == KIND_PART:
                add(p.files.tpr)
                add(p.files.cat)
        for p in o.packages:
            add(p.model)
            for _role, f in p.roles:
                add(f)
    files.sort()
    out.append("files=%d" % len(files))
    for k, (name, size, sha1) in enumerate(files):
        out.append("file.%d=%s %d %s" % (k, name, size, sha1))
    out.append("parts=%d" % len(result.parts))
    for i, p in enumerate(result.parts):
        out.append("part.%d=%d %s %s %s %s" % (i, p.character, p.id, p.files.tpr.name, p.files.cat.name, p.row_name))
        out.append("part.%d.package=%s" % (i, _roles_text(p.package)))
    out.append("outfits=%d" % len(result.outfits))
    for i, o in enumerate(result.outfits):
        at = "outfit.%d" % i
        rows = len(o.parts)
        out.append("%s=%d %s %d %d" % (at, o.character, o.label, o.underwear, rows))
        for u, b in enumerate(o.bodies):
            out.append("%s.body.%d=%s %s" % (at, u, b.tpr.name, b.cat.name))
        for k, r in enumerate(o.parts):
            out.append("%s.row.%d=%s" % (at, k, _row_text(r)))
        for v in range(o.underwear * rows):
            body, row = look_of(o, v)
            out.append("%s.record.%d=body %d row %d" % (at, v, body, row))
        for m, p in enumerate(o.packages):
            out.append("%s.package.%d=%s %s" % (at, m, p.model.name, _roles_text(p)))
        out.append("%s.identity=%s" % (at, identity(o)))
    return out


def verdict_lines(data: bytes) -> list[str]:
    """VerdictLines, library_host_test.cpp:675-688: a verdict file's bytes split on LF, one CR before the LF dropped,
    empty lines and lines whose first character is '#' dropped (a line of spaces is kept)."""
    out = []
    for line in bytes(data).decode("latin-1").split("\n"):
        if line.endswith("\r"):
            line = line[:-1]
        if not line or line[0] == "#":
            continue
        out.append(line)
    return out


def check_cap(size: int) -> str | None:
    """Load's cap (doa4_library.cpp:595-598, suits::kManifestLimit = 1 << 20): its text for a manifest of `size` bytes
    over the cap, else None."""
    if size > MANIFEST_LIMIT:
        return "manifest.txt is over 1 MiB"
    return None
