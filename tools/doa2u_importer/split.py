"""Body cuts, head parts, underwear bodies, Leon's glasses and eyes files (DOA2U phase 2 plan, Task 12b). Standard
library only; our code (MIT).

A converted runtime .cat is cut as phase 1 cut it (np_runs/d2u/t7/split_cats.py; heads.py for the walk): the model op
stream keeps some binds, the physics directory keeps some rows, a part also drops the twist setting (0x300); the size
never changes and no byte outside those spans moves. The .tpr is never copied or edited: a body or part points at the
conversion's runtime/<target>.tpr, the copy the package binds by SHA-256 + size (ledger Q12.4).

Morph records (split fix, ledger Q15.12; notes/plans/2026-11-26-doa4-doa2u-phase2/2026-11-28-split-morph-records-
design.md): a cat's morph container (header +0xC, b"MPV\0", count at +32, offset table at +36) holds records 0, 1 =
hands, 2, 3 = face, 4 = bust. The game's part rebind re-attaches every non-zero record a part carries and puts 0, 1, 4
onto the BODY model with the donor's object numbers (the 0x2A20 crash, Leon COS. 5's exploded vertices). Retail head
parts carry 2, 3 only and bodies that take a part 0, 1 and maybe 4. So a part keeps FACE_RECORDS (2, 3) and a SHARED
body BODY_RECORDS (0, 1, 4); a dropped record's offset word becomes 0 and nothing else in the container moves. Leon's
bodies and every whole body keep their container untouched. A part source without face records is kept and reported.

plan_character() turns the shipped head table (data/head_sets.json, format 2) and the converted recipes of one
character into the plan Task 13 writes the library manifest from (ledger Q12b.3-Q12b.9, s5_check B1, S4, S6):
  - SHARED outfit: one body per underwear group, in the order of each group's lowest menu slot; each body = the group's
    body recipe with its head set (HEAD SET + OWN HEAD classes) dropped; rows h0..h3 from the hairstyle table, each the
    base part unless a fitted variant lists the outfit (then that variant, same row position).
  - MISMATCH outfit: its v0 recipe's own head (union of HEAD SET and OWN HEAD) is a part with role 'original', shown as
    the first row, then the shared rows; other slots' own heads that differ from v0's are not offered (reported).
  - Leon (no `outfits` in the table): one outfit per recipe (COS order), U = 1; one glasses part per knock-off group in
    group order, cut from the group's lowest-COS recipe's EDITOR-route conversion; rows: none, then the glasses.
  - Fallbacks (heads.py's text, design 8): (i) a slot recipe that apply() answers 'own-head' -> the outfit is one
    costume: U = 1, parts none, body = v0 whole; (ii) a part source answering 'own-head', or whose cut fails -> its
    row leaves every outfit (a base row takes its fitted variants with it; a failed fitted variant takes row h from
    the outfits it lists only); (iii) an underwear body whose cut fails, or whose cut .cat and .tpr equal body 0's ->
    'default'; (iv) an outfit in data/no_hair_choice.json -> parts none, every body whole. A character with no
    surviving part: every outfit is (i). Each fallback is a `report` line.
  - Eyes (Q12b.7, Q12.5): for a character in PIVOT_CHARACTERS, every body package gets the D2EYE1 file made from the
    player's xbe rows; parts never do. If the rows are refused, the bodies use the editor-route conversions instead.
  - Neck (fix 4): for a character in NECK_CHARACTERS given its xbe row 1, every body package gets the D2NECK1 file
    (role `neck`), a package a part shares with a body included. No row or a refused one: no neck file.
"""
import hashlib
import json
import math
import os
import re
import struct

try:
    from . import heads
except ImportError:  # loaded by path (census.py run as a script): use the sibling heads.py
    import importlib.util
    import sys
    heads = sys.modules.get("heads")
    if heads is None:
        _spec = importlib.util.spec_from_file_location(
            "heads", os.path.join(os.path.dirname(os.path.abspath(__file__)), "heads.py"))
        heads = importlib.util.module_from_spec(_spec)
        _spec.loader.exec_module(heads)

# Characters whose eyes the editor moves (plan :46, ledger Q12b.14 / s5_check S2): the pivot route converts them
# without the shift and their bodies carry an eyes file. 13 (0.9 mm) is counted zero, as plan :46 rules.
PIVOT_CHARACTERS = (0, 2, 3, 4, 6, 8, 9, 10, 11, 14, 15, 16, 18, 19, 20, 22, 24)
ROUTES = ("editor", "pivot")
EYES_MAGIC = b"D2EYE1"
EYES_LIMIT = 0.5          # game ParseFile (src/doa4_doa2u_eyes.cpp:17-33): |v| > 0.5 refused
PIVOT_TABLE = 0x6978e0    # engine doa2u_body_writer.py:107 (pointer per character), :125 (rows at dim + bone * 16)
EYE_BONES = (17, 21)
# fix 4 (necks): characters whose DOA2U head row (row 1 of the pivot table) differs from DOA4's by more than 0.001 m,
# measured by Task 0 (LEDGER LK56): Zack, Jann Lee, Ein, Ryu, Gen Fu, Leon, Bass, Bayman. Every body package of such a
# character gets role `neck`, the D2NECK1 file made from the player's xbe row. Readers use split.NECK_CHARACTERS.
NECK_CHARACTERS = (0, 2, 3, 4, 6, 8, 9, 24)
NECK_MAGIC = b"D2NECK1"
NECK_LIMIT = 0.5          # the game's reader refuses |v| > 0.5 (fix 4 P1)
DATA_DIR = os.path.join(os.path.dirname(os.path.abspath(__file__)), "data")
FACE_RECORDS = (2, 3)       # morph records a part keeps (the face); ledger Q15.12
BODY_RECORDS = (0, 1, 4)    # morph records a SHARED body keeps (hands 0, 1 and bust 4)
_ROLE = re.compile(r"runtime/doa2u-([a-z0-9-]+)\.bin\Z")


def morph_pattern(cat):
    """None when the cat has no morph container (header +0xC is 0); else one character per record of its count: 'X'
    the record's offset is non-zero, '.' zero (an absent or dropped record). It does no validation: call it only on a
    cat the cut accepted."""
    m = struct.unpack_from(">I", cat, 0xC)[0]
    if not m:
        return None
    count = struct.unpack_from(">I", cat, m + 32)[0]
    return "".join("X" if struct.unpack_from(">I", cat, m + 36 + 4 * i)[0] else "." for i in range(count))


def _keep_records(src, d, keep_records):
    """Zero the offset word of every morph record not in keep_records (into d); returns the offset table's span, or
    None when the cat has no container. Every refusal is a ValueError starting "morph container"."""
    n = len(src)
    m = struct.unpack_from(">I", src, 0xC)[0]
    if not m:
        return None
    if m + 36 > n:      # before the count is read: a container past the end is not "cut ran off the data"
        raise ValueError("morph container at %#x: its header runs past the end (%d bytes)" % (m, n))
    if bytes(src[m:m + 4]) != b"MPV\0":
        raise ValueError("morph container at %#x: magic %r, not b'MPV\\x00'" % (m, bytes(src[m:m + 4])))
    count = struct.unpack_from(">I", src, m + 32)[0]
    if m + 36 + 4 * count > n:
        raise ValueError("morph container at %#x: the offset table of %d records runs past the end (%d bytes)"
                         % (m, count, n))
    for i in range(count):
        o = struct.unpack_from(">I", src, m + 36 + 4 * i)[0]
        if o and (m + o + 16 > n or bytes(src[m + o:m + o + 4]) != b"MPP\0"):
            raise ValueError("morph container at %#x: record %d at +%#x is not an MPP record inside the data"
                             % (m, i, o))
    for i in range(count):
        if i not in keep_records:
            struct.pack_into(">I", d, m + 36 + 4 * i, 0)
    return (m + 36, m + 36 + 4 * count)


def cut(src, keep_bind, keep_row, drop_twist, keep_records=None):
    """phase 1's cut (split_cats.rewrite) keyed by object number and row index; same size, changes only in the stream,
    the directory, (parts) the setup list and (keep_records given) the morph container's offset table: each record not
    in keep_records gets offset 0; None leaves the container's bytes untouched. Returns (bytes, kept binds, kept row
    indices)."""
    cat = heads.read_cat(src)
    d = bytearray(src)
    p, s0 = struct.unpack_from(">I", d, 4)[0], None
    while struct.unpack_from(">I", d, p)[0]:
        if struct.unpack_from(">I", d, p)[0] & 0xFFFF == 0x200:
            s0 = struct.unpack_from(">I", d, p + 4)[0]
        p += 4 * ((d[p] & 3) + 1)
    ops, q = [], s0
    while d[q]:
        n = (d[q] >> 6) + 1
        ops.append(bytes(d[q:q + n]))
        q += n
    s1 = q + 1
    new_ops = [op for op in ops if op[0] != 0x90 or keep_bind(op[2])]
    # a section op left with no bind after it is kept as phase 1 kept it
    blob = b"".join(new_ops) + b"\0"
    d[s0:s1] = blob + bytes(s1 - s0 - len(blob))
    ph = cat["directory"]
    rows = [bytes(src[ph + 8 * r["index"]:ph + 8 * r["index"] + 8]) for r in cat["rows"]]
    kept = [r["index"] for r in cat["rows"] if keep_row(r["index"])]
    dirb = b"".join(rows[i] for i in kept) + bytes([255]) + bytes(7)
    p1 = ph + 8 * (len(rows) + 1)
    d[ph:p1] = dirb + bytes(p1 - ph - len(dirb))
    spans = [(s0, s1), (ph, p1)]
    if drop_twist:
        t0 = struct.unpack_from(">I", d, 4)[0]
        p, items = t0, []
        while struct.unpack_from(">I", d, p)[0]:
            n = (d[p] & 3) + 1
            items.append(bytes(d[p:p + 4 * n]))
            p += 4 * n
        items2 = [it for it in items if struct.unpack_from(">I", it)[0] & 0xFFFF != 0x300]
        sb = b"".join(items2) + bytes(4)
        d[t0:p + 4] = sb + bytes(p + 4 - t0 - len(sb))
        spans.append((t0, p + 4))
    if keep_records is not None:
        span = _keep_records(src, d, keep_records)
        if span is not None:
            spans.append(span)
    d = bytes(d)
    if len(d) != len(src):
        raise ValueError("cut changed the size")
    for i in range(len(d)):
        if d[i] != src[i] and not any(a <= i < b for a, b in spans):
            raise ValueError("byte %#x changed outside the named spans" % i)
    return d, [op[2] for op in new_ops if op[0] == 0x90], kept


def _cut(cat, objects, rows, keep, drop_twist, keep_records):
    objs, rws = set(objects), set(rows)
    try:
        return cut(bytes(cat), lambda o: (o in objs) == keep, lambda i: (i in rws) == keep, drop_twist,
                   keep_records)[0]
    except (struct.error, IndexError) as e:   # a walk that runs off the data is a failed cut, named
        raise ValueError("cut ran off the data (%s)" % e)


def _check_layer_rows(cat, drop_rows):
    """Every listed hair layer row is a tag-3 row on bone 1 of this cat's directory (fix 2 P4/R14); else ValueError
    starting "hair layer row"."""
    if not drop_rows:
        return
    try:
        rows = heads.read_cat(cat)["rows"]
    except (struct.error, IndexError) as e:
        raise ValueError("cut ran off the data (%s)" % e)
    for i in drop_rows:
        if not 0 <= i < len(rows):
            raise ValueError("hair layer row %d is outside the directory (%d rows)" % (i, len(rows)))
        r = rows[i]
        if r["tag"] != 3 or r["bone"] != 1:
            raise ValueError("hair layer row %d is a tag-%d row on bone %s, not a tag-3 row on bone 1"
                             % (i, r["tag"], r["bone"]))


def body_cat(cat, head_objects, head_rows, keep_records=None, drop_rows=()):
    """The body: every bind and row except the head set's; the twist setting stays. keep_records: the morph records
    kept (None = the container untouched; the planner passes BODY_RECORDS for SHARED bodies). drop_rows: hair layer
    rows (data/layer_cuts.json) dropped too; each must be a tag-3 row on bone 1 (else ValueError)."""
    _check_layer_rows(cat, drop_rows)
    return _cut(cat, head_objects, sorted(set(head_rows) | set(drop_rows)), False, False, keep_records)


def part_cat(cat, objects, rows, keep_records=FACE_RECORDS, drop_rows=()):
    """A part: only these objects' binds and these rows; the twist setting is dropped (census's part cut); only the
    face morph records are kept. drop_rows: hair layer rows left out of the kept rows (checked as body_cat's)."""
    _check_layer_rows(cat, drop_rows)
    drop = set(drop_rows)
    return _cut(cat, objects, [r for r in rows if r not in drop], True, True, keep_records)


def whole_cat(cat, drop_rows):
    """A whole body with the listed hair layer rows cut (fix 2 P3/P4): every bind and every other row kept, no twist
    drop, the morph container untouched. No rows: the cat as it is. A listed row that is not a tag-3 row on bone 1 of
    the directory: ValueError."""
    if not drop_rows:
        return bytes(cat)
    _check_layer_rows(cat, drop_rows)
    drop = set(drop_rows)
    try:
        return cut(bytes(cat), lambda o: True, lambda i: i not in drop, False)[0]
    except (struct.error, IndexError) as e:
        raise ValueError("cut ran off the data (%s)" % e)


# ------------------------------------------------------------------------------------------------------------- eyes
def eyes_file(character, pivots17, pivots21):
    """The 31-byte D2EYE1 file (Task 9 report :197-205): magic, u8 character (0-24), eye 17 x y z then eye 21 x y z as
    float32 little-endian, absolute DOA2U pivots in metres. Refuses what the game's reader refuses (ValueError)."""
    if isinstance(character, bool) or not isinstance(character, int) or not 0 <= character <= 24:
        raise ValueError("eyes: character %r is outside 0-24" % (character,))
    values = []
    for bone, row in zip(EYE_BONES, (pivots17, pivots21)):
        row = tuple(row)
        if len(row) != 3:
            raise ValueError("eyes: bone %d pivot needs three values, got %d" % (bone, len(row)))
        for axis, v in zip("xyz", row):
            f = float(v)
            if not math.isfinite(f):
                raise ValueError("eyes: bone %d %s = %r is not finite" % (bone, axis, v))
            if abs(f) <= EYES_LIMIT:   # checked before packing: a value past float32's range would raise OverflowError
                f = struct.unpack("<f", struct.pack("<f", f))[0]
            if abs(f) > EYES_LIMIT:
                raise ValueError("eyes: bone %d %s = %r is outside +-%g" % (bone, axis, f, EYES_LIMIT))
            values.append(f)
    return EYES_MAGIC + bytes([character]) + struct.pack("<6f", *values)


def xbe_pivots(raw, character):
    """((x, y, z) of bone 17, (x, y, z) of bone 21) as float32 from the player's DOA2U xbe, read where the editor reads
    them in its emulated copy: u32 at PIVOT_TABLE + character * 4, rows at that + bone * 16 (virtual addresses mapped
    through the section headers: base u32 at 0x104, count / headers address at 0x11C / 0x120, 56-byte headers of
    flags, va, vsize, raw offset, raw size)."""
    return _xbe_rows(raw, character, EYE_BONES)


def neck_file(character, row):
    """The 20-byte D2NECK1 file (fix 4 P1): magic, u8 character (0-24), row 1 x y z as float32 little-endian, absolute
    DOA2U pivot in metres. Refuses what the game's reader refuses (ValueError, the text starts "neck:")."""
    if isinstance(character, bool) or not isinstance(character, int) or not 0 <= character <= 24:
        raise ValueError("neck: character %r is outside 0..24" % (character,))
    row = tuple(row)
    if len(row) != 3:
        raise ValueError("neck: the row needs three values, got %d" % len(row))
    values = []
    for axis, v in zip("xyz", row):
        f = float(v)
        if not math.isfinite(f):
            raise ValueError("neck: %s = %r is not finite" % (axis, f))
        if abs(f) <= NECK_LIMIT:   # checked before packing: a value past float32's range would raise OverflowError
            f = struct.unpack("<f", struct.pack("<f", f))[0]
        if abs(f) > NECK_LIMIT:
            raise ValueError("neck: %s = %r is outside -0.5..0.5" % (axis, f))
        values.append(f)
    return NECK_MAGIC + bytes([character]) + struct.pack("<3f", *values)


def xbe_neck(raw, character):
    """(x, y, z) of row 1 (the head row) as float32 from the player's DOA2U xbe: xbe_pivots' address mapping, the row
    at dim + 16."""
    return _xbe_rows(raw, character, (1,))[0]


def _xbe_rows(raw, character, bones):
    raw = bytes(raw)
    base = struct.unpack_from("<I", raw, 0x104)[0]
    count, table = struct.unpack_from("<II", raw, 0x11C)
    secs = [struct.unpack_from("<5I", raw, table - base + 56 * i)[1:] for i in range(count)]

    def read(address, n):
        for va, vsize, off, size in secs:
            if va <= address < va + vsize:
                if address - va + n > size:
                    raise ValueError("xbe: %#x is not stored in the file" % address)
                return raw[off + address - va:off + address - va + n]
        raise ValueError("xbe: no section holds %#x" % address)

    dim = struct.unpack("<I", read(PIVOT_TABLE + character * 4, 4))[0]
    return tuple(struct.unpack("<3f", read(dim + bone * 16, 12)) for bone in bones)


# ------------------------------------------------------------------------------------------------------------- data
def load_data(name):
    with open(os.path.join(DATA_DIR, name), encoding="utf-8") as f:
        return json.load(f)


def load_table():
    return heads.check_table(load_data("head_sets.json"))


def load_marks():
    """data/no_hair_choice.json: {character: [COS numbers]} of outfits offered with their own head only."""
    return load_data("no_hair_choice.json")


# data/layer_cuts.json (fix 2, layer_census.py builds it): {"format": 1, "entries": {asset: {route: {"cat_sha256",
# "rows", "objects"}}}, "kept": [{"asset", "route", "row", "object", "reason"}]}; other top-level keys (note) allowed.
LAYER_CUTS_FORMAT = 1
EMPTY_LAYER_CUTS = {"format": 1, "entries": {}, "kept": []}
_SHA256 = re.compile(r"[0-9a-f]{64}\Z")


def _uint(v):
    return isinstance(v, int) and not isinstance(v, bool) and v >= 0


def check_layer_cuts(table):
    """The table itself, or ValueError naming the first malformed field."""
    if not isinstance(table, dict):
        raise ValueError("layer table is not an object")
    fmt = table.get("format")
    if isinstance(fmt, bool) or fmt != LAYER_CUTS_FORMAT:
        raise ValueError("layer table format %r: this importer reads format %d" % (fmt, LAYER_CUTS_FORMAT))
    if not isinstance(table.get("entries"), dict):
        raise ValueError("layer table: entries is not an object")
    if not isinstance(table.get("kept"), list):
        raise ValueError("layer table: kept is not a list")
    for asset, routes in table["entries"].items():
        if not isinstance(routes, dict):
            raise ValueError("layer table entry %s: not an object of routes" % asset)
        for route, e in routes.items():
            if route not in ROUTES:
                raise ValueError("layer table entry %s: route %r is not editor or pivot" % (asset, route))
            name = "layer table entry %s (%s): " % (asset, route)
            if not isinstance(e, dict):
                raise ValueError(name + "not an object")
            sha = e.get("cat_sha256")
            if not isinstance(sha, str) or not _SHA256.match(sha):
                raise ValueError(name + "cat_sha256 %r is not 64 lower-case hex digits" % (sha,))
            rows, objects = e.get("rows"), e.get("objects")
            for what, v in (("rows", rows), ("objects", objects)):
                if not isinstance(v, list) or not all(_uint(x) for x in v):
                    raise ValueError(name + "%s %r: not a list of non-negative ints" % (what, v))
            if any(a >= b for a, b in zip(rows, rows[1:])):
                raise ValueError(name + "rows %r: not ascending and unique" % (rows,))
            if len(rows) != len(objects):
                raise ValueError(name + "%d rows but %d objects" % (len(rows), len(objects)))
    for n, k in enumerate(table["kept"]):
        if not isinstance(k, dict):
            raise ValueError("layer table kept item %d: not an object" % n)
        for field in ("asset", "route", "reason"):
            if not isinstance(k.get(field), str):
                raise ValueError("layer table kept item %d: %s %r is not a string" % (n, field, k.get(field)))
        for field in ("row", "object"):
            if not _uint(k.get(field)):
                raise ValueError("layer table kept item %d: %s %r is not a non-negative int" % (n, field, k.get(field)))
    return table


def load_layer_cuts():
    """data/layer_cuts.json, checked (OSError, ValueError: the caller decides; Importer.plans runs on without it)."""
    return check_layer_cuts(load_data("layer_cuts.json"))


# ------------------------------------------------------------------------------------------------------------- plan
def _sha1(data):
    return hashlib.sha1(data).hexdigest()


def _head_set(entry):
    """Union of the HEAD SET and OWN HEAD classes (s5_check B1: MISMATCH recipes carry OWN HEAD only)."""
    objs, rows = set(), set()
    for name in ("HEAD SET", "OWN HEAD"):
        c = (entry or {}).get("classes", {}).get(name) or {}
        objs.update(c.get("objects", []))
        rows.update(c.get("rows", []))
    return sorted(objs), sorted(rows)


class _Planner:
    def __init__(self, table, character, recipes, marks, pivots, out_dir, layer_cuts=None, neck_row=None):
        heads.check_table(table)
        self.t, self.c, self.recipes = table, character, recipes
        self.layer_cuts = EMPTY_LAYER_CUTS if layer_cuts is None else layer_cuts
        self.layers = {}   # (asset, route) -> frozenset of hair layer rows to cut (layer_drop's memo)
        self.out = os.path.abspath(out_dir)
        self.marked = set(int(x) for x in (marks or {}).get(str(character), []))
        self.plan = {"format": 1, "character": character, "folder": self.out, "parts": [], "outfits": [],
                     "packages": [], "report": []}
        self.blobs, self.status, self.tpr_info = {}, {}, {}
        self.body_route = "editor"
        self.eyes = None
        if character in PIVOT_CHARACTERS:
            try:
                if pivots is None:
                    raise ValueError("eyes: no pivot rows read from the player's xbe")
                data = eyes_file(character, *pivots)
                self.eyes = self.path("eyes-%d.bin" % character)
                self.blobs[self.eyes] = data
                self.body_route = "pivot"
            except ValueError as e:
                self.eyes = None
                self.note(None, None, "eyes", "%s; bodies use the editor-route conversions, no eyes file" % e)
        # fix 4: the neck file of a NECK_CHARACTERS character given its xbe row. No row: no file and no note (the
        # importer reports the refused read); a row neck_file refuses: one note, no file; the plan goes on either way.
        self.neck = None
        if character in NECK_CHARACTERS and neck_row is not None:
            try:
                data = neck_file(character, neck_row)
                self.neck = self.path("neck-%d.bin" % character)
                self.blobs[self.neck] = data
            except ValueError as e:
                self.note(None, None, "neck", "%s; no neck file: its head is drawn at DOA4's height" % e)

    def path(self, name):
        """Every file the plan names is an absolute path (review M2): the written files live in the plan's folder."""
        return os.path.join(self.out, name)

    def note(self, outfit, recipe, grain, reason):
        self.plan["report"].append({"outfit": outfit, "recipe": recipe, "grain": grain, "reason": reason})

    def recipe(self, asset, route):
        r = self.recipes.get((asset, route))
        if r is None:
            raise ValueError("%s: no %s-route conversion" % (asset, route))
        return r

    def apply(self, asset, route):
        """None when the table entry holds for this conversion, else the reason (heads.apply 'own-head')."""
        key = (asset, route)
        if key not in self.status:
            try:
                r = heads.apply(self.t, asset, self.recipe(asset, route)["cat"])
                self.status[key] = None if r["status"] == "table" else r["reason"]
            except ValueError as e:
                self.status[key] = str(e)
        return self.status[key]

    def layer_drop(self, asset, route):
        """The hair layer rows data/layer_cuts.json lists for this recipe's conversion (fix 2 P5), memoized per (asset,
        route): no entry -> none; an entry made from another .cat (SHA-256) -> none and ONE report line."""
        key = (asset, route)
        if key not in self.layers:
            e = self.layer_cuts.get("entries", {}).get(asset, {}).get(route)
            if e is None:
                self.layers[key] = frozenset()
            elif hashlib.sha256(bytes(self.recipe(asset, route)["cat"])).hexdigest() != e["cat_sha256"]:
                self.layers[key] = frozenset()
                self.note(None, asset, "layer", "%s (%s route): the converted .cat is not the one data/layer_cuts.json "
                          "was made from: hair layer rows %s left in" % (asset, route, list(e["rows"])))
            else:
                self.layers[key] = frozenset(e["rows"])
        return self.layers[key]

    def layer_cut(self, asset, route, make):
        """make(drop_rows) -> cut .cat, called with this recipe's hair layer rows. A layer cut that fails where the cut
        without them succeeds never costs a costume or a row (P5): one report line, the layer rows left in from then on
        for this (asset, route) (every cat of it holds the same rows), the cut without them returned. Returns (cat,
        the rows dropped)."""
        drop = self.layer_drop(asset, route)
        if not drop:
            return make(()), frozenset()
        rows = sorted(drop)
        try:
            return make(rows), drop
        except ValueError as e:
            cat = make(())   # a failure here is the cut's own: the caller's fallback, as today
            self.layers[(asset, route)] = frozenset()
            self.note(None, asset, "layer", "%s (%s route): hair layer cut failed (%s): hair layer rows %s left in"
                      % (asset, route, e, rows))
            return cat, frozenset()

    def tpr(self, path):
        if path not in self.tpr_info:
            with open(path, "rb") as f:
                data = f.read()
            self.tpr_info[path] = (_sha1(data), len(data))
        return self.tpr_info[path]

    def entry(self, asset, route, name, cat):
        """Common fields of a body or part: the runtime tpr it points at and the cut .cat written under `name`."""
        r = self.recipe(asset, route)
        name = self.path(name)
        self.blobs[name] = cat
        sha, size = self.tpr(r["tpr"])
        return {"tpr": r["tpr"], "tpr_sha1": sha, "tpr_size": size, "route": route, "cat": name,
                "cat_sha1": _sha1(cat), "cat_size": len(cat)}

    def package(self, asset, route, eyes, neck=None):
        """neck: given by the body calls only (fix 4 P2); a package a part shares with a body carries it too."""
        r = self.recipe(asset, route)
        pkg = next((p for p in self.plan["packages"] if p["tpr"] == r["tpr"]), None)
        if pkg is None:
            roles = {}
            for rel, path in sorted(r.get("files", {}).items()):
                m = _ROLE.match(rel)
                if m:
                    roles[m.group(1)] = path
            pkg = {"tpr": r["tpr"], "route": route, "roles": roles}
            self.plan["packages"].append(pkg)
        if eyes:
            pkg["roles"]["eyes"] = eyes
        if neck:
            pkg["roles"]["neck"] = neck
        return pkg

    # ---- parts
    def add_part(self, pid, h, variant, role, source, route, objects, rows):
        """The part dict, or None (reason reported) when its source fails apply() or its cut fails."""
        why = self.apply(source, route)
        if why is None:
            src = self.recipe(source, route)["cat"]
            try:
                cat, dropped = self.layer_cut(source, route, lambda d: part_cat(src, objects, rows, drop_rows=d))
            except ValueError as e:
                why = "%s: part cut failed (%s)" % (source, e)
        if why is not None:
            return None, why
        pattern = morph_pattern(src)   # the container was validated by part_cat
        if pattern is None or len(pattern) < 4 or "." in pattern[2:4]:
            self.note(None, source, "row", "%s: part has no face morph records (2, 3)" % source)
        part = dict(id=pid, h=h, variant=variant, role=role, source=source, objects=list(objects),
                    rows=[r for r in rows if r not in dropped])   # the rows the part keeps (hair layer rows cut)
        part.update(self.entry(source, route, "%s.part-%s.cat" % (source, pid), cat))
        self.plan["parts"].append(part)
        self.package(source, route, None)
        return part, None

    # ---- bodies
    def whole(self, asset):
        r = self.recipe(asset, self.body_route)
        cat = self.layer_cut(asset, self.body_route, lambda d: whole_cat(r["cat"], d))[0]   # no rows: as it is
        body = dict(recipe=asset, cut="whole", eyes=self.eyes)
        body.update(self.entry(asset, self.body_route, "%s.whole.cat" % asset, cat))
        self.package(asset, self.body_route, self.eyes, self.neck)
        return body

    def cut_body(self, asset, objects, rows, keep_records=None):
        src = self.recipe(asset, self.body_route)["cat"]
        cat = self.layer_cut(asset, self.body_route,
                             lambda d: body_cat(src, objects, rows, keep_records, drop_rows=d))[0]
        body = dict(recipe=asset, cut="body", eyes=self.eyes)
        body.update(self.entry(asset, self.body_route, "%s.body.cat" % asset, cat))
        self.package(asset, self.body_route, self.eyes, self.neck)
        return body

    def one_costume(self, cos, v0, reason, recipe=None):
        """Fallback (i): one costume, its v0 recipe's whole model."""
        self.note(cos, recipe, "outfit", "one costume (v0 %s whole): %s" % (v0, reason))
        try:
            bodies = [self.whole(v0)]
        except ValueError as e:
            self.note(cos, v0, "outfit", "outfit left out: %s" % e)
            return
        self.plan["outfits"].append({"cos": cos, "U": 1, "parts": ["none"], "bodies": bodies, "fallback": "one costume"})

    # ---- the character
    def run(self):
        if self.t.get("outfits", {}).get(str(self.c)) is None:
            self.leon()
        else:
            self.shared()
        return self.plan, self.blobs

    def shared(self):
        c = str(self.c)
        rows_by_h, fitted, failed_base = {}, [], set()
        for e in sorted(self.t["hairstyles"].get(c, []), key=lambda e: (e["h"], e["variant"] is not None,
                                                                          e["variant"] or 0)):
            pid = "h%d" % e["h"] if e["variant"] is None else "h%dv%d" % (e["h"], e["variant"])
            if e["variant"] is not None and e["h"] in failed_base:
                self.note(None, e["source"], "row", "fitted variant %s left out with its base row h%d"
                          % (pid, e["h"]))
                continue
            part, why = self.add_part(pid, e["h"], e["variant"], "hair", e["source"], "editor", e["objects"], e["rows"])
            if part is None:
                if e["variant"] is None:
                    failed_base.add(e["h"])
                    self.note(None, e["source"], "row", "row h%d left out of every outfit: %s" % (e["h"], why))
                else:
                    self.note(None, e["source"], "row", "row h%d left out of outfits %s (no base fallback): %s"
                              % (e["h"], e["outfits"], why))
                    fitted.append((e, None))
                continue
            if e["variant"] is None:
                rows_by_h[e["h"]] = part["id"]
            else:
                fitted.append((e, part["id"]))
        survivors = bool(self.plan["parts"])
        if not survivors:
            self.note(None, None, "character", "no hairstyle part survived: every outfit is one costume")
        for cos in sorted(int(o) for o in self.t["outfits"][c]):
            info = self.t["outfits"][c][str(cos)]
            slots = {int(s): a for s, a in info["slots"].items()}
            v0 = slots[min(slots)]
            bad = [(a, self.apply(a, self.body_route)) for a in sorted(set(slots.values()))]
            bad = [(a, why) for a, why in bad if why is not None]
            if bad:
                self.one_costume(cos, v0, "; ".join(why for _, why in bad), recipe=bad[0][0])
                continue
            if not survivors:
                self.one_costume(cos, v0, "no hairstyle part survived")
                continue
            groups = sorted(info["underwear"], key=lambda g: min(s for s, a in slots.items() if a in g["recipes"]))
            if len(groups) > 4:
                raise ValueError("outfit %d has %d underwear groups (the format allows 1-4)" % (cos, len(groups)))
            if cos in self.marked:   # (iv)
                self.note(cos, None, "outfit", "no hairstyle choice (data/no_hair_choice.json): own head, bodies whole")
                try:
                    bodies = [self.whole(g["body"]) for g in groups]
                except ValueError as e:
                    self.one_costume(cos, v0, str(e))
                    continue
                self.plan["outfits"].append({"cos": cos, "U": len(bodies), "parts": ["none"], "bodies": bodies,
                                             "fallback": "no hairstyle choice"})
                continue
            parts = []
            if info["verdict"] == "MISMATCH":
                objs, rws = _head_set(self.t["recipes"].get(v0))
                why = "%s: no HEAD SET or OWN HEAD objects" % v0 if not objs else None
                own = None
                if why is None:
                    own, why = self.add_part("own%d" % cos, None, None, "original", v0, self.body_route, objs, rws)
                if own is None:
                    self.one_costume(cos, v0, "own head cannot be cut: %s" % why, recipe=v0)
                    continue
                parts.append(own["id"])
                fitted_for_cos = {e["source"] for e, pid in fitted if pid is not None and cos in e["outfits"]}
                for a in sorted(set(slots.values()) - {v0}):
                    if a not in fitted_for_cos and _head_set(self.t["recipes"].get(a)) != (objs, rws):
                        self.note(cos, a, "row", "own head not offered: v0 only (%s's differs from %s's)" % (a, v0))
            for h in sorted(rows_by_h):
                fit = [pid for e, pid in fitted if e["h"] == h and cos in e["outfits"]]
                if fit:
                    if fit[0] is not None:
                        parts.append(fit[0])
                else:
                    parts.append(rows_by_h[h])
            bodies = []
            for u, g in enumerate(groups):
                objs, rws = _head_set(self.t["recipes"].get(g["body"]))
                try:
                    body = self.cut_body(g["body"], objs, rws, keep_records=BODY_RECORDS)
                except ValueError as e:
                    if u == 0:
                        bodies = None
                        self.one_costume(cos, v0, "body 0 %s: cut failed (%s)" % (g["body"], e), recipe=g["body"])
                        break
                    self.note(cos, g["body"], "body", "underwear %d: cut failed (%s): body default" % (u, e))
                    bodies.append(dict(recipe=g["body"], cut="default", tpr=None, cat=None, eyes=None))
                    continue
                if u and (body["cat_sha1"], body["tpr_sha1"]) == (bodies[0]["cat_sha1"], bodies[0]["tpr_sha1"]):
                    self.note(cos, g["body"], "body", "underwear %d: equal to body 0: body default" % u)
                    body = dict(recipe=g["body"], cut="default", tpr=None, cat=None, eyes=None)
                bodies.append(body)
            if bodies is None:
                continue
            self.plan["outfits"].append({"cos": cos, "U": len(bodies), "parts": parts, "bodies": bodies,
                                         "fallback": None})

    def whole_outfits(self):
        """plan_whole's outfits (added for Task 13b; the methods above are unchanged)."""
        def cos_of(asset):
            r = self.recipes.get((asset, self.body_route))
            if r is None:   # converted only for the other route: that conversion's cos (for the order and the report)
                r = next(v for (a, _), v in sorted(self.recipes.items(), key=lambda kv: kv[0]) if a == asset)
            return r.get("cos")
        assets = sorted({a for a, _ in self.recipes})
        for asset in sorted(assets, key=lambda a: (cos_of(a) is None, cos_of(a) or 0, a)):
            cos = cos_of(asset)
            try:
                body = self.whole(asset)
            except ValueError as e:
                self.note(cos, asset, "outfit", "outfit left out: %s" % e)
                continue
            self.plan["outfits"].append({"cos": cos, "U": 1, "parts": ["none"], "bodies": [body], "fallback": None})
        return self.plan, self.blobs

    def leon(self):
        mine = sorted((a for a, e in self.t.get("recipes", {}).items() if e.get("character") == self.c),
                      key=lambda a: (self.t["recipes"][a]["cos"], a))
        groups = {}
        for a in mine:
            for k in self.t["recipes"][a].get("knock_off") or []:
                groups.setdefault(k["group"], []).append((a, k))
        parts = []
        for g in sorted(groups):
            a, k = groups[g][0]   # the group's lowest-COS recipe; its EDITOR-route conversion (Q12.5)
            part, why = self.add_part("g%d" % g, None, None, "glasses", a, "editor", [k["object"]], [k["row"]])
            if part is None:
                self.note(None, a, "row", "glasses group %d left out of every outfit: %s" % (g, why))
            else:
                parts.append(part["id"])
        if not parts:
            self.note(None, None, "character", "no glasses part survived: every outfit is one costume")
        for a in mine:
            cos = self.t["recipes"][a]["cos"]
            why = self.apply(a, self.body_route)
            if why is None and cos in self.marked:   # (iv) for Leon too (review I2): own glasses kept, body whole
                self.note(cos, None, "outfit", "no hairstyle choice (data/no_hair_choice.json): own head, body whole")
                try:
                    bodies = [self.whole(a)]
                except ValueError as e:
                    self.one_costume(cos, a, str(e))
                    continue
                self.plan["outfits"].append({"cos": cos, "U": 1, "parts": ["none"], "bodies": bodies,
                                             "fallback": "no hairstyle choice"})
                continue
            if why is not None or not parts:
                self.one_costume(cos, a, why or "no glasses part survived", recipe=a if why else None)
                continue
            knock = self.t["recipes"][a].get("knock_off") or []
            try:
                body = self.cut_body(a, [k["object"] for k in knock], [k["row"] for k in knock])
            except ValueError as e:
                self.one_costume(cos, a, "body cut failed (%s)" % e, recipe=a)
                continue
            self.plan["outfits"].append({"cos": cos, "U": 1, "parts": ["none"] + parts, "bodies": [body],
                                         "fallback": None})


def plan_character(table, character, recipes, marks, pivots=None, *, out_dir, layer_cuts=None, neck_row=None):
    """(plan, blobs): the JSON-able plan of one character (ledger Q12b.6 + s5_check S4) and the bytes of every file it
    names (cut .cat files, the eyes and neck files) keyed by their absolute path in out_dir (plan['folder']); every path
    in the plan is absolute (review M2). recipes: {(asset, route): {'tpr': runtime .tpr path, 'cat': runtime .cat bytes,
    'files': convert.output_files()}}; marks: data/no_hair_choice.json; pivots: xbe_pivots() of this character
    (pivot characters only); layer_cuts: load_layer_cuts()'s table (None = EMPTY_LAYER_CUTS: nothing cut); neck_row:
    xbe_neck() of this character (NECK_CHARACTERS only; None: no neck file)."""
    return _Planner(table, character, recipes, marks, pivots, out_dir, layer_cuts, neck_row).run()


def editor_sources(table):
    """The source assets the planner cuts parts from with route "editor" whatever the character's body route (Task 13c,
    s5_check N3), by the planner's own selection: a character with an `outfits` entry takes its hairstyle sources
    (_Planner.shared, :336); a character of the table's recipes without one takes each knock-off group's lowest
    (cos, asset) recipe (_Planner.leon, :439-453: Leon's glasses). The import run converts them in its editor call
    beside every recipe of an editor-route character (each asset once: convert refuses a repeat)."""
    out = set()
    recipes = table.get("recipes", {})
    characters = {int(c) for c in table.get("outfits", {})} | {e.get("character") for e in recipes.values()}
    for c in sorted(x for x in characters if x is not None):
        if table.get("outfits", {}).get(str(c)) is not None:
            out.update(e["source"] for e in table.get("hairstyles", {}).get(str(c), []))
            continue
        mine = sorted((a for a, e in recipes.items() if e.get("character") == c), key=lambda a: (recipes[a]["cos"], a))
        groups = {}
        for a in mine:
            for k in recipes[a].get("knock_off") or []:
                groups.setdefault(k["group"], []).append(a)
        out.update(members[0] for members in groups.values())
    return out


def plan_whole(character, recipes, pivots=None, *, out_dir, layer_cuts=None, neck_row=None):
    """(plan, blobs) for a character without a split (Task 13b Q13b.8, ledger Q13.3; design 5.2 "one model as today
    (head included)"): one outfit per asset that has a conversion for the body route, ordered by (cos None last, cos,
    asset), each {"cos", "U": 1, "parts": ["none"], "bodies": [the whole model], "fallback": None}; eyes, routes,
    packages and the report as plan_character makes them (_Planner). recipes as plan_character's, each value with one
    more key `cos` (the recipe's menu_costume; None for an Archive recipe). An asset converted only for the other route
    is left out with a report line. A character of data/head_sets.json is refused: plan_character plans it.
    layer_cuts: as plan_character's (each whole body loses its recipe's listed hair layer rows); neck_row: as
    plan_character's."""
    table = load_table()
    if str(character) in table.get("outfits", {}) or any(
            e.get("character") == character for e in table.get("recipes", {}).values()):
        raise ValueError("character %d is in data/head_sets.json: plan it with plan_character" % character)
    return _Planner(table, character, recipes, {}, pivots, out_dir, layer_cuts, neck_row).whole_outfits()


def write_plan(plan, blobs, out_dir):
    """Write every blob (each must lie in out_dir) and plan.json into out_dir (temporary name, then rename)."""
    out_dir = os.path.abspath(out_dir)
    if os.path.normcase(plan.get("folder", "")) != os.path.normcase(out_dir):
        raise ValueError("the plan's folder %r is not %r" % (plan.get("folder"), out_dir))
    os.makedirs(out_dir, exist_ok=True)
    for path, data in sorted(blobs.items()):
        if os.path.normcase(os.path.dirname(path)) != os.path.normcase(out_dir):
            raise ValueError("%s is not in %s" % (path, out_dir))
        with open(path + ".tmp", "wb") as f:
            f.write(data)
        os.replace(path + ".tmp", path)
    path = os.path.join(out_dir, "plan.json")
    with open(path + ".tmp", "w", encoding="utf-8") as f:
        json.dump(plan, f, indent=1)
    os.replace(path + ".tmp", path)
    return path
