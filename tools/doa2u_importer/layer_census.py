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
  row's object anywhere else (a 0x90 bind, a copy row's source or destination, a chain's moved object or rigid draw
  list, a knock-off row, another tag-3 row) -> kept, "referenced by ...".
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
import hashlib
import json
import os
import struct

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


def _chain_objects(d, ph, row):
    """(how, [objects]) a converted chain row names through its +0x4c record: ("moved object", [object]) for a direct
    or anchored pair '>hH'; ("rigid list", [objects]) for a rigid draw list ('>H' words (0x8000 = more follow) | object,
    one run per node, node count at record +0; engine doa2u_chain_writer.py:88-92, doa2u_chain_bindings.rigid_objects);
    (None, []) when the pointer is 0."""
    at = ph + row["offset"]
    ref = struct.unpack_from(">I", d, at + 0x4c)[0]
    if not ref:
        return None, []
    q = ph + ref
    if q + 4 > len(d):
        raise ValueError("chain row %d: its binding record at +%#x runs past the end" % (row["index"], ref))
    kind, obj = struct.unpack_from(">hH", d, q)
    if kind in DRIVING_KINDS:
        return "moved object", [obj]
    objects = []
    for _ in range(d[at]):
        for _ in range(4096):
            if q + 2 > len(d):
                raise ValueError("chain row %d: its rigid draw list runs past the end" % row["index"])
            word = struct.unpack_from(">H", d, q)[0]
            q += 2
            objects.append(word & 0x7FFF)
            if not word & 0x8000:
                break
        else:
            raise ValueError("chain row %d: its rigid draw list is not terminated" % row["index"])
    return "rigid list", objects


def _references(d, cat, row):
    """What else in the converted cat names this tag-3 row's object (design D4's "nothing else draws it")."""
    obj, found = row["object"], []
    for bone, o, _section in cat["binds"]:
        if o == obj:
            found.append("a 0x90 bind on bone %d" % bone)
    for r in cat["rows"]:
        if r["index"] == row["index"]:
            continue
        if r["kind"] == "copy":
            if r["source"] == obj:
                found.append("copy row %d (source)" % r["index"])
            if r["destination"] == obj:
                found.append("copy row %d (destination)" % r["index"])
        elif r["kind"] == "chain":
            how, objects = _chain_objects(d, cat["directory"], r)
            if obj in objects:
                found.append("chain row %d (%s)" % (r["index"], how))
        elif r["kind"] == "knock" and r["object"] == obj:
            found.append("knock-off row %d" % r["index"])
        elif r["kind"] == "rigid" and r["object"] == obj:
            found.append("tag-3 row %d" % r["index"])
    return found


def classify(cat, facts, conv_vertices):
    """{"cut": [(row, object, source object)], "kept": [(row, object, source object, reason)]}, each sorted by row (see
    the module text). Raises ValueError starting "unmapped" when a bone-1 row cannot be paired with certainty."""
    d = bytes(cat)
    c = heads.read_cat(d)
    ph = c["directory"]
    conv_groups, src_groups = {}, {}
    for r in c["rows"]:
        if r["tag"] == 3:                                                   # C1
            conv_groups.setdefault((r["bone"], d[ph + r["offset"] + 2]), []).append(r)
    for t in facts["tag3"]:
        src_groups.setdefault((t[3], t[2]), []).append(t)
    vertices = facts.get("vertices") or {}
    cut, kept = [], []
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
            refs = _references(d, c, r)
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


def build_table(expected, conversions, facts, note):
    """The format 1 table (module text) of conversions {(asset, route): {"cat": bytes, "vertices": {object: count or
    None}}} against expected (data/expected_outputs.json as loaded: format 2, {"outputs": {asset: {route: {rel:
    sha256}}}}, the one rel ending ".cat" is the cat's) and facts {asset: facts}. Refuses (ValueError "<asset> <route>:
    ...") a cat whose SHA-256 is not the expected one, an asset without facts, an unmapped row (classify) and a failed
    cut-check."""
    entries, kept = {}, []
    for asset, route in sorted(conversions):
        conv = conversions[(asset, route)]
        cat = bytes(conv["cat"])
        name = "%s %s: " % (asset, route)
        listed = expected.get("outputs", {}).get(asset, {}).get(route, {})
        shas = [v for k, v in sorted(listed.items()) if k.endswith(".cat")]
        if len(shas) != 1:
            raise ValueError(name + "the expected outputs hold no single .cat sha256 (%d found)" % len(shas))
        sha = hashlib.sha256(cat).hexdigest()
        if sha != shas[0]:
            raise ValueError(name + "cat_sha256 %s differs from the expected %s" % (sha, shas[0]))
        f = facts.get(asset)
        if f is None or "error" in f:
            raise ValueError(name + "no source facts" + (" (%s)" % f["error"] if f is not None else ""))
        try:
            result = classify(cat, f, conv["vertices"])
        except ValueError as e:
            raise ValueError(name + str(e)) from None
        for row, obj, _src, reason in result["kept"]:
            kept.append({"asset": asset, "route": route, "row": row, "object": obj, "reason": reason})
        if not result["cut"]:
            continue
        rows = [row for row, _obj, _src in result["cut"]]
        why = _cut_check(cat, rows)
        if why is not None:
            raise ValueError(name + "cut-check failed: " + why)
        entries.setdefault(asset, {})[route] = {"cat_sha256": sha, "rows": rows,
                                                "objects": [obj for _row, obj, _src in result["cut"]]}
    kept.sort(key=lambda k: (k["asset"], k["route"], k["row"]))
    return {"format": TABLE_FORMAT, "note": note, "entries": entries, "kept": kept}


def write_table(table, path):
    """Write the table as JSON (indent 1, sorted keys, a newline at the end) through a temporary file and a rename."""
    temp = path + ".tmp%d" % os.getpid()
    try:
        with open(temp, "w", encoding="utf-8") as f:
            json.dump(table, f, indent=1, sort_keys=True)
            f.write("\n")
        os.replace(temp, path)
    finally:
        if os.path.exists(temp):
            os.remove(temp)
