"""The DOA2U hair-layer census (fix 2 of the DOA2U look fixes, Task 1): which tag-3 rows of a converted costume .cat are
a stiff hair layer to cut. Standard library only; our code (MIT). Pure: reads bytes and facts it is handed, never a
.tpr, never the editor's engine; Task 2 feeds it real data and ships the table, Task 3 makes the split apply it.

Why such rows exist: in DOA2U a tag-1 chain may carry a second mesh binding (the "alternate") that drives a second
object; the editor's converter writes only the first binding (engine doa2u_chain_writer.py:66), so the alternate's
object keeps only its tag-3 row and is drawn stiff on its bone in bind pose.

classify(cat, facts, conv_vertices): a converted directory row is CUT when
  (C1) it is a tag-3 row, (C3) on bone 1 (record +3), (C2) the DOA2U source object it maps to is the target of at
  least one chain's alternate binding (second binding, kind -2 or -1), and (D3, overlay) every chain whose alternate
  targets that object has a first binding of kind -2 or -1 on a DIFFERENT object that is in the source's draw bank.
  C1-C3 true and D3 false -> kept, the reason naming the chain rows. C1-C3 and D3 true but the converted cat names the
  row's object anywhere else -> kept, "referenced by ...": a 0x90 bind, or any object field the converter writes into a
  directory row (tags 0, 1 (moved object, rigid draw list, vertex-anchor object), 2, 3, 5, 7, 8, 9, 12, 14, 250, 251;
  _named cites the writer line of each). Fail closed: a row of any other tag ("an unread tag-N row") or a field that
  cannot be read ("an unreadable ...": past the end, a list without its end) counts as a reference. One exception
  (Task 2 ruling 3, lei24): another tag-3 row on the object that is itself a candidate (C1-C3 and D3 true) is not a
  reference, so a layer drawn by two rows is cut twice; a tag-3 row on it that is not a candidate still keeps.
  (P7, fix 2b) A row with C1-C3 and D3 true is a candidate only if SOME chain whose alternate targets it has, in the
  converted cat, record +0x60 = 0 or a block whose pattern object is not the row's converted object (alt_worker wrote
  no binding that moves this layer); when every such chain's block names the row's object the row is simply clean (not
  cut, not kept). D3-false rows stay kept "not an overlay" (D3 decides first). Chain pairing: the k-th source chain row
  of facts["chains"] = the k-th tag-1 row of the converted directory, corroborated by count, bone and mode; a
  disagreement, a missing k-th row or an unreadable block is UNMAPPED (_moves_layer).
Mapping (B2 census.py:178-188): converted and source tag-3 rows are paired in order within the same (bone, mode),
bone = record +3, mode = record +2. Only the converted cat's groups are paired: a source group with no converted row
has nothing to classify (the kas12 shape: a source mode-4 row the conversion does not carry). A converted group on
bone 1 whose source group holds another count is UNMAPPED: ValueError starting "unmapped", naming the group. Each
paired bone-1 row (the rows C1 + C3 let through, the only ones that can be cut) also compares the source object's
vertex count (facts["vertices"]["<object>"]) with the converted object's (conv_vertices[object]): a missing count, None
or a difference is UNMAPPED, naming the row. Rows off bone 1 are never read further.

facts (one asset, B2 src_facts.py's shape plus R1's counts): {"tag3": [[index, object, mode, bone]...], "chains":
[[index, bone, mode, count, main, alt, nbind]...] (main / alt = [kind, object] or None), "bank_objects": [...],
"vertices": {"<source object>": count}}.

build_table() makes data/layer_cuts.json (format 1, P1): {"format": 1, "note", "entries": {asset: {route: {"cat_sha256",
"rows" ascending, "objects" (objects[k] the object of rows[k])}}}, "kept": [{asset, route, row, object, reason}] sorted
by (asset, route, row)}. Row indices are the converted cat's directory indices before any split; only (asset, route)
pairs with a cut row have an entry. Each entry is cut once here with split.cut (every bind kept, every other row kept,
no twist drop, the morph container untouched): it must succeed with the listed rows gone and the size unchanged (P4).
"""
import argparse
import collections
import hashlib
import importlib
import json
import os
import re
import struct
import sys

try:
    from . import heads, split
except ImportError:  # loaded by path (a dev tool run as a script): use the sibling modules
    import importlib.util
    import sys

    def _sibling(name):
        module = sys.modules.get(name)
        if module is None:
            spec = importlib.util.spec_from_file_location(
                name, os.path.join(os.path.dirname(os.path.abspath(__file__)), name + ".py"))
            module = importlib.util.module_from_spec(spec)
            sys.modules[name] = module
            spec.loader.exec_module(module)
        return module
    heads = _sibling("heads")
    split = _sibling("split")

TABLE_FORMAT = 1
LAYER_BONE = 1
DRIVING_KINDS = (-2, -1)   # a direct (-2) or anchored (-1) mesh binding


class _Unreadable(Exception):
    """A field the reference census must read lies past the data (or a list never ends): fail closed."""


def _field(d, at, fmt, what):
    if at < 0 or at + struct.calcsize(fmt) > len(d):
        raise _Unreadable(what + " past the end")
    return struct.unpack_from(fmt, d, at)


def _pointed(d, ph, at, what, count):
    """`count` '>H' objects at the directory-relative u32 pointer at `at` (the writer's put(block, at, append(...)),
    doa3_resource_writer.py:23-26); [] when the pointer is 0."""
    ref = _field(d, at, ">I", what)[0]
    return list(_field(d, ph + ref, ">%dH" % count, what)) if ref else []


def _chain_named(d, ph, row, at, i):
    """[(how, [objects])] of a converted chain row (engine doa2u_chain_writer.py:64-92)."""
    out = []
    # the vertex-anchor object: the converter writes record[2] = ids[mesh] only when the source's anchor offset (u32 at
    # +0x44, physics.py:47-50) is set (doa2u_chain_writer.py:69-71); words 4..0x64 are kept byte-swapped (:68) and only
    # +0x48 on is cleared (:72), so a non-zero u32 at +0x44 marks the anchor
    if _field(d, at + 0x44, ">I", "chain row %d (+0x44)" % i)[0]:
        out.append(("chain row %d (anchor object)" % i, [d[at + 2]]))
    ref = _field(d, at + 0x4c, ">I", "chain row %d (+0x4c)" % i)[0]
    if not ref:
        return out
    q = ph + ref
    kind, obj = _field(d, q, ">hH", "chain row %d (binding record)" % i)
    if kind in DRIVING_KINDS:   # a direct or anchored pair '>hH' (doa2u_chain_writer.py:76)
        return out + [("chain row %d (moved object)" % i, [obj])]
    # a rigid draw list (doa2u_chain_writer.py:89-92, doa2u_chain_bindings.rigid_objects): per node (count at record
    # +0) '>H' words (0x8000 = more follow) | object
    objects = []
    for _ in range(d[at]):
        for _ in range(4096):
            word = _field(d, q, ">H", "chain row %d (rigid draw list)" % i)[0]
            q += 2
            objects.append(word & 0x7FFF)
            if not word & 0x8000:
                break
        else:
            raise _Unreadable("chain row %d (rigid draw list) not terminated" % i)
    return out + [("chain row %d (rigid list)" % i, objects)]


def _named(d, ph, r):
    """[(how, [objects])] every object field the editor's converter writes into a directory row of this tag (the
    writers inside the character editor's engine.zip, e.g. doa2u_accessory_writer.py:72); None for a tag this census
    does not read. Raises _Unreadable."""
    at, tag, i = ph + r["offset"], r["tag"], r["index"]
    if tag == 0:     # knock-off: '>H' at +50 (doa2u_accessory_writer.py:72)
        return [("knock-off row %d" % i, [r["object"]])]
    if tag == 1:
        return _chain_named(d, ph, r, at, i)
    if tag == 2:     # grid: '>H' at +4 (doa2u_grid_writer.py:33)
        return [("grid row %d" % i, list(_field(d, at + 4, ">H", "grid row %d (+4)" % i)))]
    if tag == 3:     # rigid: '>H' at +0 (doa2u_accessory_writer.py:37)
        return [("tag-3 row %d" % i, [r["object"]])]
    if tag == 5:     # soft points: '>BBH6f' bone, 0, object at +2 (doa3_soft_writer.py:12)
        return [("soft row %d" % i, list(_field(d, at + 2, ">H", "soft row %d (+2)" % i)))]
    if tag == 7:     # wing: pointer at +20 to six '>H', the first three objects twice (doa2u_accessory_writer.py:45-50)
        return [("tag-7 row %d (+20 list)" % i, _pointed(d, ph, at + 20, "tag-7 row %d (+20 list)" % i, 6))]
    if tag == 8:     # three objects, '>H' at +2, +26, +50 (doa2u_accessory_writer.py:77)
        return [("tag-8 row %d (+%d)" % (i, p), list(_field(d, at + p, ">H", "tag-8 row %d (+%d)" % (i, p))))
                for p in (2, 26, 50)]
    if tag == 9:     # '>2I' (object, 0): u32 at +0 (doa2u_accessory_writer.py:52)
        return [("tag-9 row %d" % i, list(_field(d, at, ">I", "tag-9 row %d (+0)" % i)))]
    if tag == 12:    # particle frames: life = byte +2 (doa2u_accessory_writer.py:15; bytes 0-3 copied as they are,
        # :54-55), pointer at +64 to `life` '>H' objects (:57-59)
        life = _field(d, at + 2, ">B", "tag-12 row %d (+2)" % i)[0]
        return [("tag-12 row %d (+64 frame list)" % i, _pointed(d, ph, at + 64, "tag-12 row %d (+64 frame list)" % i,
                                                               life))]
    if tag == 14:    # aim: u32 at +4 (doa2u_accessory_writer.py:63)
        return [("tag-14 row %d" % i, list(_field(d, at + 4, ">I", "tag-14 row %d (+4)" % i)))]
    if tag == 250:   # copy: '>4HI' (0xFFFF, source, destination, 0, pointer) (doa2u_chain_writer.py:51)
        return [("copy row %d (source)" % i, [r["source"]]), ("copy row %d (destination)" % i, [r["destination"]])]
    if tag == 251:   # normal program: '>2HI' (object, 0, pointer): '>H' at +0 (doa2u_chain_writer.py:57)
        return [("tag-251 row %d" % i, list(_field(d, at, ">H", "tag-251 row %d (+0)" % i)))]
    return None


def _references(d, cat, row, candidates=()):
    """What else in the converted cat names this tag-3 row's object (design D4's "nothing else draws it"): every object
    field the converter writes. Fail closed: a row of a tag this census does not read, or a field it cannot read, counts
    as a reference. A tag-3 row whose index is in `candidates` (itself cut with this one) is not a reference."""
    obj, found = row["object"], []
    for bone, o, _section in cat["binds"]:
        if o == obj:
            found.append("a 0x90 bind on bone %d" % bone)
    for r in cat["rows"]:
        if r["index"] == row["index"] or (r["tag"] == 3 and r["index"] in candidates):
            continue
        try:
            named = _named(d, cat["directory"], r)
        except _Unreadable as e:
            found.append("an unreadable %s" % e)
            continue
        if named is None:
            found.append("an unread tag-%d row (directory row %d)" % (r["tag"], r["index"]))
            continue
        found.extend(how for how, objects in named if obj in objects)
    return found


ALT_SLOT = 0x60   # converted chain record: the alternate binding's block offset (alt_worker.SLOT)


def _moves_layer(d, ph, conv_chains, facts, chain, row):
    """P7: True when the converted record paired with source chain row `chain` has its alternate written with the
    layer row's converted object as the pattern object; False when +0x60 is 0 or the pattern object is another one.
    Pairing: the k-th source chain row of facts["chains"] (tag-1 rows only, in directory order: a tag-254 row has none,
    as costume_physics drops it, engine doa2u_chain_writer.py:29) is the k-th tag-1 row of the converted directory,
    corroborated by count (+0), bone (+1) and mode (+3) equal (engine doa2u_import_package.py:119). Raises ValueError
    "unmapped: ..." when the pairing fails or the block cannot be read. The block (alt_worker.add_alternates): +0x60
    = the directory-relative offset of five '>I' words (pattern, offsets, mapping, 0, normal program); the pattern
    word = the directory-relative offset of a '>hH' (tag, converted object) pair."""
    k = next(i for i, ch in enumerate(facts["chains"]) if ch is chain)
    name = "unmapped: source chain row %d (tag-1 ordinal %d, the alternate of row %d object %d)" % (
        chain[0], k, row["index"], row["object"])
    if k >= len(conv_chains):
        raise ValueError("%s has no converted tag-1 row (%d in the converted cat)" % (name, len(conv_chains)))
    r = conv_chains[k]
    at = ph + r["offset"]
    try:
        count, bone, _anchor, mode = _field(d, at, ">4B", "chain record")
        source = (chain[3], chain[1], chain[2])
        if (count, bone, mode) != source:
            raise ValueError("%s pairs with converted chain row %d: count, bone, mode %d, %d, %d (source), %d, %d, %d "
                             "(converted)" % ((name, r["index"]) + source + (count, bone, mode)))
        block = _field(d, at + ALT_SLOT, ">I", "alternate slot (+0x60)")[0]
        if not block:
            return False
        pattern = _field(d, ph + block, ">5I", "alternate block (+0x60)")[0]
        _tag, obj = _field(d, ph + pattern, ">hH", "alternate pattern")
    except _Unreadable as e:
        raise ValueError("%s: converted chain row %d's %s" % (name, r["index"], e))
    return obj == row["object"]


def classify(cat, facts, conv_vertices):
    """{"cut": [(row, object, source object)], "kept": [(row, object, source object, reason)]}, each sorted by row (see
    the module text). Raises ValueError starting "unmapped" when a bone-1 row cannot be paired with certainty."""
    d = bytes(cat)
    c = heads.read_cat(d)
    ph = c["directory"]
    conv_chains = [r for r in c["rows"] if r["tag"] == 1]
    conv_groups, src_groups = {}, {}
    for r in c["rows"]:
        if r["tag"] == 3:                                                   # C1
            conv_groups.setdefault((r["bone"], d[ph + r["offset"] + 2]), []).append(r)
    for t in facts["tag3"]:
        src_groups.setdefault((t[3], t[2]), []).append(t)
    vertices = facts.get("vertices") or {}
    cut, kept, candidates = [], [], []
    for (bone, mode), rows in sorted(conv_groups.items()):
        if bone != LAYER_BONE:                                              # C3
            continue
        sources = src_groups.get((bone, mode), [])
        if len(sources) != len(rows):
            raise ValueError("unmapped: group (bone %d, mode %d) has %d converted and %d source rows"
                             % (bone, mode, len(rows), len(sources)))
        for r, s in zip(rows, sources):
            src = s[1]
            have, want = conv_vertices.get(r["object"]), vertices.get(str(src))
            if have is None or want is None or have != want:
                raise ValueError("unmapped: row %d object %d (source object %d): vertex counts %s (source), %s "
                                 "(converted)" % (r["index"], r["object"], src, want, have))
            alternates = [ch for ch in facts["chains"]
                          if ch[5] is not None and ch[5][0] in DRIVING_KINDS and ch[5][1] == src]
            if not alternates:                                              # C2
                continue
            not_overlay = [ch for ch in alternates
                           if not (ch[4] is not None and ch[4][0] in DRIVING_KINDS and ch[4][1] != src
                                   and ch[4][1] in facts["bank_objects"])]
            item = (r["index"], r["object"], src)
            if not_overlay:                                                 # D3
                kept.append(item + ("not an overlay: " + "; ".join(
                    "chain row %d (first binding %s)" % (ch[0], ch[4]) for ch in not_overlay),))
                continue
            # P7 (fix 2b): cut only if SOME chain whose alternate targets the layer leaves it unmoved in the converted
            # cat (+0x60 = 0, or a block on another object); every such chain moving it -> clean (not cut, not kept,
            # and not a candidate, so it is a reference for another tag-3 row on its object)
            if all([_moves_layer(d, ph, conv_chains, facts, ch, r) for ch in alternates]):
                continue
            candidates.append((r, item))
    # Task 2 ruling 3 (lei24): another tag-3 row that is itself a candidate (C1-C3 and D3 true) is not a reference; the
    # layer drawn twice is cut twice. Every other reference keeps, a non-candidate tag-3 row on the object included.
    together = {r["index"] for r, _item in candidates}
    for r, item in candidates:
        refs = _references(d, c, r, together)
        if refs:
            kept.append(item + ("referenced by " + ", ".join(refs),))
            continue
        cut.append(item)
    return {"cut": sorted(cut), "kept": sorted(kept)}


def _cut_check(cat, rows):
    """P4: split.cut with every bind kept, every row not listed kept, no twist drop, the container untouched; returns
    None or the reason it fails."""
    before = heads.read_cat(cat)["rows"]
    want = [r["index"] for r in before if r["index"] not in rows]
    try:
        out, _binds, kept = split.cut(cat, lambda o: True, lambda i: i not in rows, False)
    except (ValueError, struct.error, IndexError) as e:
        return str(e)
    if list(kept) != want:
        return "kept rows %s, want %s" % (list(kept), want)
    if len(out) != len(cat):
        return "size %d -> %d" % (len(cat), len(out))
    after = [(r["tag"], r["offset"]) for r in heads.read_cat(out)["rows"]]
    if after != [(r["tag"], r["offset"]) for r in before if r["index"] not in rows]:
        return "the cut cat's directory is not the listed rows removed"
    return None


def collect_table(expected, conversions, facts, note, unmapped_to_kept=False):
    """(table, refusals): build_table's work over EVERY (asset, route) (Task 2, R8). A refused pair adds one (kind,
    "<asset> <route>: <message>") to refusals and nothing to the table; kinds: "conversion" (the conversion carries
    {"error": ...}: not found in the store, or its counts unreadable), "sha" (no single expected .cat sha256, or a
    different one), "no facts", "cat" (heads.read_cat cannot walk it), "unmapped" (classify), "cut-check". With unmapped_to_kept an unmapped pair is not a
    refusal: each of its converted tag-3 rows on bone 1 (C1 + C3) goes to kept with classify's message (which starts
    "unmapped: ") as the reason, and nothing of it is cut."""
    entries, kept, refusals = {}, [], []
    for asset, route in sorted(conversions):
        conv = conversions[(asset, route)]
        name = "%s %s: " % (asset, route)
        if "error" in conv:
            refusals.append(("conversion", name + conv["error"]))
            continue
        cat = bytes(conv["cat"])
        listed = expected.get("outputs", {}).get(asset, {}).get(route, {})
        shas = [v for k, v in sorted(listed.items()) if k.endswith(".cat")]
        if len(shas) != 1:
            refusals.append(("sha", name + "the expected outputs hold no single .cat sha256 (%d found)" % len(shas)))
            continue
        sha = hashlib.sha256(cat).hexdigest()
        if sha != shas[0]:
            refusals.append(("sha", name + "cat_sha256 %s differs from the expected %s" % (sha, shas[0])))
            continue
        f = facts.get(asset)
        if f is None or "error" in f:
            refusals.append(("no facts", name + "no source facts" + (" (%s)" % f["error"] if f is not None else "")))
            continue
        try:
            result = classify(cat, f, conv["vertices"])
        except ValueError as e:
            if not str(e).startswith("unmapped"):     # heads.read_cat could not walk the cat
                refusals.append(("cat", name + str(e)))
                continue
            if not unmapped_to_kept:
                refusals.append(("unmapped", name + str(e)))
                continue
            for r in heads.read_cat(cat)["rows"]:
                if r["tag"] == 3 and r["bone"] == LAYER_BONE:
                    kept.append({"asset": asset, "route": route, "row": r["index"], "object": r["object"],
                                 "reason": str(e)})
            continue
        for row, obj, _src, reason in result["kept"]:
            kept.append({"asset": asset, "route": route, "row": row, "object": obj, "reason": reason})
        if not result["cut"]:
            continue
        rows = [row for row, _obj, _src in result["cut"]]
        why = _cut_check(cat, rows)
        if why is not None:
            refusals.append(("cut-check", name + "cut-check failed: " + why))
            continue
        entries.setdefault(asset, {})[route] = {"cat_sha256": sha, "rows": rows,
                                                "objects": [obj for _row, obj, _src in result["cut"]]}
    kept.sort(key=lambda k: (k["asset"], k["route"], k["row"]))
    return {"format": TABLE_FORMAT, "note": note, "entries": entries, "kept": kept}, refusals


def build_table(expected, conversions, facts, note):
    """The format 1 table (module text) of conversions {(asset, route): {"cat": bytes, "vertices": {object: count or
    None}}} against expected (data/expected_outputs.json as loaded: format 2, {"outputs": {asset: {route: {rel:
    sha256}}}}, the one rel ending ".cat" is the cat's) and facts {asset: facts}. Refuses (ValueError "<asset> <route>:
    ...", the first refusal of collect_table in (asset, route) order) a cat whose SHA-256 is not the expected one, an
    asset without facts, an unmapped row (classify) and a failed cut-check."""
    table, refusals = collect_table(expected, conversions, facts, note)
    if refusals:
        raise ValueError(refusals[0][1])
    return table


def write_table(table, path):
    """Write the table as JSON (indent 1, sorted keys, a newline at the end) through a temporary file and a rename; LF
    line ends on every system (R9, like data/head_sets.json)."""
    temp = path + ".tmp%d" % os.getpid()
    try:
        with open(temp, "w", encoding="utf-8", newline="\n") as f:
            json.dump(table, f, indent=1, sort_keys=True)
            f.write("\n")
        os.replace(temp, path)
    finally:
        if os.path.exists(temp):
            os.remove(temp)


# ---------------------------------------------------------------------------------------------------------------------
# Task 2: the facts step (run with the character editor's engine Python; the engine is third-party, imported, never
# copied) and the report step (any Python 3, standard library only). Dev tool: the importer never calls either.
FACTS_FORMAT = 1
_ENGINE_MODULES = {"native": "doa2u_native", "source": "tools.doa2u_resources.formats", "physics": "physics",
                   "chain_mesh": "chain_mesh", "target": "tools.doa4_resources.formats"}


def _engine(engine_dir, xbe):
    """The editor engine's modules: DOA2U_SOURCE_XBE is set and <engine>/_internal/engine.zip put first on sys.path (as
    the engine's own _internal/worker.py:9 does) BEFORE any engine module is imported."""
    zip_path = os.path.join(engine_dir, "_internal", "engine.zip")
    if not os.path.isfile(zip_path):
        raise ValueError("no engine.zip at %s" % zip_path)
    os.environ["DOA2U_SOURCE_XBE"] = xbe
    if zip_path not in sys.path:
        sys.path.insert(0, zip_path)
    return {k: importlib.import_module(v) for k, v in _ENGINE_MODULES.items()}


def _source_entry(inventory, afs_dir, name):
    """(raw bytes, how checked) of the DOA2U archive entry called `name` (the inventory's `archive` basename in
    afs_dir). Every non-null inventory row of that name is read and checked as the converter checks its input
    (prepare_doa2u_conversion.py:78: size, and sha256 where the inventory has one); all that pass must hold the same
    bytes. Raises ValueError naming what failed."""
    good, bad = {}, []
    for row in inventory:
        if row["name"] != name or row["is_null"]:
            continue
        where = "%s#%d" % (os.path.basename(row["archive"]), row["index"])
        with open(os.path.join(afs_dir, os.path.basename(row["archive"])), "rb") as f:
            f.seek(8 + 8 * row["index"])
            off, size = struct.unpack("<II", f.read(8))
            f.seek(off)
            raw = f.read(size)
        sha = hashlib.sha256(raw).hexdigest()
        if len(raw) != row["size"] or (row.get("sha256") and sha != row["sha256"]):
            bad.append(where)
            continue
        good.setdefault(sha, (raw, []))[1].append((where, "sha256" if row.get("sha256") else "size"))
    if not good:
        raise ValueError("%s: no inventory entry passes its check (%s)" % (name, ", ".join(bad) or "none listed"))
    if len(good) > 1:
        raise ValueError("%s: entries hold different bytes (%s)" % (
            name, "; ".join(",".join(w for w, _ in rows) for _raw, rows in good.values())))
    (raw, rows), = good.values()
    return raw, rows


def _one_source(eng, machine, inventory, afs_dir, asset):
    """One asset's facts (module text; B2 src_facts.py's reading, plus R6's source vertex counts)."""
    out = {}
    for ext in ("cat", "xpr"):
        raw, rows = _source_entry(inventory, afs_dir, asset + "." + ext)
        out[ext] = (machine.decode(raw, ext), rows)
    c = eng["source"].Cat(out["cat"][0])
    c.offsets = [0, c.physics]
    f = {"tag3": [], "chains": [], "bank_objects": sorted({p["object"] for b in c.banks for p in b["pairs"]}),
         "inputs": {ext: [w + " (" + how + ")" for w, how in out[ext][1]] for ext in out}}
    for i, e in enumerate(c.directory):
        t, o = e["tag"], e["offset"]
        if t == 3:
            obj = struct.unpack_from("<H", c.data, o)[0]
            mode, bone = c.data[o + 2:o + 4]
            f["tag3"].append([i, obj, mode, bone])
        elif t == 1:
            ch = eng["physics"].Chain.read(c, o)
            bs = eng["chain_mesh"].bindings(c, ch)
            tb = [list(struct.unpack_from("<hH", c.data, b[0])) if b[0] is not None else None for b in bs[:2]]
            f["chains"].append([i, ch.bone, ch.mode, ch.count, tb[0], tb[1] if len(tb) > 1 else None, len(bs)])
    # R6: each source object's vertex count = the sum of its streams' vertex counts (the converter writes one stream
    # per object, doa2u_body_writer.py:110); keys are decimal strings (R11)
    x = eng["source"].Xpr(out["xpr"][0])
    f["vertices"] = {str(obj.index): sum(s.count for s in obj.streams) for obj in x.objects}
    return f


def source_facts(engine_dir, afs_dir, xbe, assets):
    """{asset: facts} read from the user's DOA2U archives with the editor engine's own decoder and readers (engine
    Python only). An asset that cannot be read gets {"error": "<stage>: <reason>"} (build_table refuses it: no
    facts). Each archive entry is checked by the converter's own rule (size, and sha256 only where the inventory holds
    one): most inventory rows have no sha256 (870 of 1081), so most assets are checked by size only; accepted (Task 2
    ruling 2), as the converter and B2 do, and corroborated by the vertex counts R1 compares on every cut row. `xbe` is
    the importer's restored copy (<work>/doa2u-xbe/DOA2.xbe, sha256 = data/pins.json doa2u_xbe), not the player's own
    DOA2.xbe, which differs in the certificate's media and region fields (sources.check_doa2u)."""
    eng = _engine(engine_dir, xbe)
    with open(os.path.join(engine_dir, "_internal", "data", "source-inventory.json"), encoding="utf-8") as f:
        inventory = json.load(f)
    machine = eng["native"].Machine()
    out = {}
    for asset in assets:
        try:
            out[asset] = _one_source(eng, machine, inventory, afs_dir, asset)
        except Exception as e:  # noqa: BLE001 - recorded per asset, refused later by name
            out[asset] = {"error": "%s: %r" % (type(e).__name__, e)}
    return out


def _expected_pairs(expected):
    """[(asset, route, cat rel, cat sha, tpr rel, tpr sha)] of expected_outputs.json (format 2)."""
    out = []
    for asset in sorted(expected["outputs"]):
        for route in sorted(expected["outputs"][asset]):
            listed = expected["outputs"][asset][route]
            cats = [(k, v) for k, v in sorted(listed.items()) if k.endswith(".cat")]
            tprs = [(k, v) for k, v in sorted(listed.items()) if k.endswith(".tpr")]
            out.append((asset, route) + (cats[0] if len(cats) == 1 else (None, None))
                       + (tprs[0] if len(tprs) == 1 else (None, None)))
    return out


def _store_cats(store):
    """{cat sha256: [paths relative to the store]} of every <key>/runtime/*.cat in the reuse store (two conversions can
    write the same cat with different .tprs, e.g. lei19 and lei01)."""
    out = {}
    for key in sorted(os.listdir(store)):
        rt = os.path.join(store, key, "runtime")
        if not os.path.isdir(rt):
            continue
        for n in sorted(os.listdir(rt)):
            if n.endswith(".cat"):
                with open(os.path.join(rt, n), "rb") as f:
                    out.setdefault(hashlib.sha256(f.read()).hexdigest(), []).append(key + "/runtime/" + n)
    return out


def _sha256_file(path):
    with open(path, "rb") as f:
        return hashlib.sha256(f.read()).hexdigest()


def converted_vertices(engine_dir, store, expected):
    """{"<asset>|<route>": {"store_cat": path in the store, "vertices": {"<object>": count}} or {"error": ...}}: each
    expected conversion's cat found in the reuse store by its sha256, the .tpr beside it checked against the expected
    sha256 and read with the engine's DOA4 Xpr as census.py's Decoded does (vertices = the sum of m.vertex_count per
    m.object_index over the MdlGeo objects)."""
    F = importlib.import_module(_ENGINE_MODULES["target"])
    cats = _store_cats(store)
    out = {}
    for asset, route, cat_rel, cat_sha, tpr_rel, tpr_sha in _expected_pairs(expected):
        key = "%s|%s" % (asset, route)
        if cat_sha is None or tpr_sha is None:
            out[key] = {"error": "the expected outputs hold no single .cat and .tpr"}
            continue
        if cat_sha not in cats:
            out[key] = {"error": "no conversion in the store with cat sha256 %s" % cat_sha}
            continue
        rels = [rel for rel in cats[cat_sha] if _sha256_file(os.path.join(store, rel[:-4] + ".tpr")) == tpr_sha]
        if not rels:
            out[key] = {"error": "no conversion in the store with cat sha256 %s holds the expected tpr sha256 %s "
                                 "beside it (%s)" % (cat_sha, tpr_sha, ", ".join(cats[cat_sha]))}
            continue
        rel = rels[0]
        try:
            with open(os.path.join(store, rel[:-4] + ".tpr"), "rb") as f:
                tpr = f.read()
            native = F.Xpr(tpr)
            r = F.Reader(native.data)
            mdl = next(e.offset for e in native.tagged("USER") if native.data[e.offset:e.offset + 6] == b"MdlGeo")
            counts = {oi: 0 for oi in range(len(r.children(mdl)))}
            for m in native.meshes:
                counts[m.object_index] = counts.get(m.object_index, 0) + m.vertex_count
            out[key] = {"store_cat": rel, "vertices": {str(k): v for k, v in sorted(counts.items())}}
        except Exception as e:  # noqa: BLE001 - recorded per conversion, refused later by name
            out[key] = {"error": "converted counts unreadable (%s): %s: %r" % (rel, type(e).__name__, e)}
    return out


def _bind_ops(d):
    """[(op, bone, object)] of every 0x90 and 0x91 (weighted, engine doa2u_body_writer.py:173) op in a converted cat's
    model op stream, walked as heads.read_cat walks it (R10: heads records 0x90 only)."""
    p, stream = struct.unpack_from(">I", d, 4)[0], None
    for _ in range(4096):
        word = struct.unpack_from(">I", d, p)[0]
        if not word:
            break
        if word & 0xFFFF == 0x200:
            stream = struct.unpack_from(">I", d, p + 4)[0]
        p += 4 * ((d[p] & 3) + 1)
    out, q = [], stream
    for _ in range(65536):
        op = d[q]
        if op == 0:
            break
        if op in (0x90, 0x91):
            out.append((op, d[q + 1], d[q + 2]))
        q += (op >> 6) + 1
    return out


def report(facts_doc, store, expected, note, unmapped_to_kept=False):
    """(table, refusals, text) from a facts file's content (main's `facts`), the reuse store's cats and expected
    outputs. Standard library only."""
    conversions = {}
    for key, conv in sorted(facts_doc["converted"].items()):
        asset, route = key.split("|")
        if "error" in conv:
            conversions[(asset, route)] = {"error": conv["error"]}
            continue
        with open(os.path.join(store, conv["store_cat"]), "rb") as f:
            cat = f.read()
        conversions[(asset, route)] = {"cat": cat, "vertices": {int(k): v for k, v in conv["vertices"].items()}}
    table, refusals = collect_table(expected, conversions, facts_doc["sources"], note, unmapped_to_kept)
    return table, refusals, _report_text(table, refusals, conversions)


ALTERNATES_FORMAT = 1
ALTERNATES_NOTE = ("DOA2U source assets with at least one chain that has an alternate (second) mesh binding (fix 2b, "
                   "design D3): convert.py runs only these through alt_worker.py, with their own reuse key. Made by "
                   "layer_census.py alternates --facts %s --out data/alternate_assets.json, from the source facts of "
                   "layer_census.py facts (engine Python). Asset names only.")


def alternate_assets(sources):
    """Fix 2b P5: the sorted names of the source assets (a facts file's "sources") with at least one chain row whose
    alt (row[5]) is not None. A source whose facts hold an error cannot be judged: ValueError naming it."""
    out = []
    for asset, src in sorted(sources.items()):
        if "error" in src:
            raise ValueError("%s: the source facts hold an error (%s); no list made" % (asset, src["error"]))
        if any(row[5] is not None for row in src["chains"]):
            out.append(asset)
    return out


def _report_text(table, refusals, conversions):
    lines = ["layer census report: %d conversions, %d assets with an entry, %d rows cut, %d rows kept, %d refusals"
             % (len(conversions), len(table["entries"]),
                sum(len(e["rows"]) for routes in table["entries"].values() for e in routes.values()),
                len(table["kept"]), len(refusals))]
    kinds = collections.Counter(k for k, _ in refusals)
    lines.append("refusals by kind: " + (", ".join("%s %d" % kv for kv in sorted(kinds.items())) or "none"))
    # R10: CUT rows whose object any bind op (0x90 or 0x91) of the cat names
    bound = []
    for asset, routes in sorted(table["entries"].items()):
        for route, e in sorted(routes.items()):
            ops = _bind_ops(bytes(conversions[(asset, route)]["cat"]))
            for row, obj in zip(e["rows"], e["objects"]):
                hits = ["%#x bone %d" % (op, bone) for op, bone, o in ops if o == obj]
                if hits:
                    bound.append("  %s %s row %d object %d: %s" % (asset, route, row, obj, ", ".join(hits)))
    lines.append("R10 cut rows with a bind op (0x90/0x91) on their object: %d" % len(bound))
    lines.extend(bound)
    # R11: kept rows per unread tag
    unread = collections.Counter()
    for k in table["kept"]:
        for tag in set(re.findall(r"an unread tag-(\d+) row", k["reason"])):
            unread[int(tag)] += 1
    lines.append("R11 kept rows referenced by an unread tag-N row, per tag: "
                 + (", ".join("tag %d: %d" % kv for kv in sorted(unread.items())) or "none"))
    chars = sorted({a[:3] for a, _ in conversions})
    for ch in chars:
        ents = {a: r for a, r in table["entries"].items() if a[:3] == ch}
        cut = [(a, rt, row, obj) for a, routes in sorted(ents.items()) for rt, e in sorted(routes.items())
               for row, obj in zip(e["rows"], e["objects"])]
        kept = [k for k in table["kept"] if k["asset"][:3] == ch]
        refs = [m for _k, m in refusals if m[:3] == ch]
        lines.append("")
        lines.append("== %s: %d conversions, %d assets with an entry, %d rows cut, %d kept, %d refusals" % (
            ch, sum(1 for a, _ in conversions if a[:3] == ch), len(ents), len(cut), len(kept), len(refs)))
        lines.extend("  CUT     %s %s row %d object %d" % c for c in cut)
        lines.extend("  KEPT    %s %s row %d object %d: %s" % (k["asset"], k["route"], k["row"], k["object"],
                                                                k["reason"]) for k in kept)
        lines.extend("  REFUSED " + m for m in refs)
    return "\n".join(lines) + "\n"


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    sub = ap.add_subparsers(dest="cmd", required=True)
    f = sub.add_parser("facts", help="engine Python: source facts and converted counts -> one JSON")
    f.add_argument("--engine", required=True, help="the editor's engine folder (holds _internal/engine.zip)")
    f.add_argument("--afs", required=True, help="the DOA2U folder holding the .afs archives")
    f.add_argument("--xbe", required=True,
                   help="the importer's restored DOA2.xbe copy (<work>/doa2u-xbe/DOA2.xbe, sha256 = data/pins.json "
                        "doa2u_xbe); the player's own DOA2.xbe differs in media/region and the engine refuses it")
    f.add_argument("--store", required=True, help="the reuse store (<key>/runtime/<target>.cat + .tpr)")
    f.add_argument("--expected", required=True, help="data/expected_outputs.json")
    f.add_argument("--assets", help="comma-separated assets (default: every asset in --expected)")
    f.add_argument("--out", required=True)
    r = sub.add_parser("report", help="standard library: the table and the text report")
    r.add_argument("--facts", required=True)
    r.add_argument("--store", required=True)
    r.add_argument("--expected", required=True)
    r.add_argument("--out", required=True, help="data/layer_cuts.json (not written when anything is refused)")
    r.add_argument("--text", required=True)
    r.add_argument("--note", default="DOA2U hair-layer cuts (fix 2): made by layer_census.py report from facts read "
                                     "with the editor engine and the importer's restored DOA2.xbe copy "
                                     "(<work>/doa2u-xbe/DOA2.xbe, sha256 = data/pins.json doa2u_xbe)")
    r.add_argument("--unmapped-to-kept", action="store_true",
                   help="an unmapped conversion keeps its bone-1 tag-3 rows (reason 'unmapped: ...') instead of "
                        "refusing")
    al = sub.add_parser("alternates", help="standard library: data/alternate_assets.json from a facts file (fix 2b)")
    al.add_argument("--facts", required=True, help="the facts file `facts` wrote")
    al.add_argument("--out", required=True, help="data/alternate_assets.json")
    a = ap.parse_args(argv)
    if a.cmd == "alternates":
        with open(a.facts, encoding="utf-8") as fh:
            sources = json.load(fh)["sources"]
        assets = alternate_assets(sources)
        write_table({"format": ALTERNATES_FORMAT, "note": ALTERNATES_NOTE % a.facts.replace(os.sep, "/"),
                     "assets": assets}, a.out)
        print("alternates: %d of %d source assets have a chain with an alternate binding -> %s"
              % (len(assets), len(sources), a.out))
        return 0
    with open(a.expected, encoding="utf-8") as fh:
        expected = json.load(fh)
    if a.cmd == "facts":
        assets = a.assets.split(",") if a.assets else sorted(expected["outputs"])
        doc = {"format": FACTS_FORMAT, "sources": source_facts(a.engine, a.afs, a.xbe, assets)}
        only = {"format": 2, "outputs": {k: v for k, v in expected["outputs"].items() if k in assets}}
        doc["converted"] = converted_vertices(a.engine, a.store, only)
        temp = a.out + ".tmp%d" % os.getpid()
        with open(temp, "w", encoding="utf-8", newline="\n") as fh:
            json.dump(doc, fh, indent=1, sort_keys=True)
            fh.write("\n")
        os.replace(temp, a.out)
        errors = sorted(k for k, v in list(doc["sources"].items()) + list(doc["converted"].items()) if "error" in v)
        print("facts: %d sources, %d conversions, %d errors %s" % (len(doc["sources"]), len(doc["converted"]),
                                                                   len(errors), errors))
        return 0
    with open(a.facts, encoding="utf-8") as fh:
        doc = json.load(fh)
    table, refusals, text = report(doc, a.store, expected, a.note, a.unmapped_to_kept)
    if refusals:
        text += "\nREFUSED: %d (layer_cuts.json not written)\n" % len(refusals) + "".join(
            "  [%s] %s\n" % kv for kv in refusals)
    with open(a.text, "w", encoding="utf-8", newline="\n") as fh:
        fh.write(text)
    print(text.split("\n")[0])
    if refusals:
        print("refused: %d (table not written; see %s)" % (len(refusals), a.text))
        return 2
    write_table(table, a.out)
    return 0


if __name__ == "__main__":
    sys.exit(main())
