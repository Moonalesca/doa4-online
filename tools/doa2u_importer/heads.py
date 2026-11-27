"""Head sets of converted DOA2U costumes (DOA2U phase 2 plan, Task 12a). Standard library only; used at import.

A converted runtime .cat (the copy the game loads, build/runtime/<target>.cat) is walked as the phase 1 cut walked it
(np_runs/d2u/t7/split_cats.py): the setup list at u32(+4) (items of (first byte & 3) + 1 words; key = word & 0xFFFF;
0x200 holds the model op stream's offset), the op stream ((op >> 6) + 1 bytes per op, a 0 byte ends it; ops 1-4 open a
section, 0x04 the hidden copies; 0x90 = bind [0x90, bone, object]), and the physics directory at u32(+8) (8-byte rows:
tag, 3 bytes, u32 record offset relative to the directory; tag 255 ends). Records read: chain (tag 1) bone at +1;
rigid (tag 3) u16 object at +0, bone at +3; knock-off (tag 0) bone at +1, u16 object at +50; copy (tag 250) >4HI =
(0xFFFF, source, destination, 0, pointer).

The head set's candidates are the objects bound to bones 1, 17 or 21, the objects drawn by a rigid or knock-off row on
bone 1, and the destinations of copy rows whose source is a candidate; rows: bone-1 chains, rigid / knock-off rows
naming a candidate object, copy rows from a candidate source. Which candidates form a shared hairstyle is decided
offline by census.py (the dev tool) and shipped in data/head_sets.json; apply() checks a player's converted .cat
against that table and falls back to the costume's own head when they disagree.
"""
import hashlib
import struct

HEAD_BONES = (1, 17, 21)
TAG_KIND = {0: "knock", 1: "chain", 3: "rigid", 250: "copy"}


def _u32(d, o):
    if o < 0 or o + 4 > len(d):
        raise ValueError("read past the end at %#x" % o)
    return struct.unpack_from(">I", d, o)[0]


def read_cat(data):
    """binds [(bone, object, section)], directory rows [{index, tag, kind, offset, end, bone, object, source,
    destination}], setup keys. Raises ValueError on a cat the walk cannot follow."""
    d = bytes(data)
    if len(d) < 0x14:
        raise ValueError("shorter than a cat header")
    p, stream, keys = _u32(d, 4), None, []
    for _ in range(4096):
        word = _u32(d, p)
        if not word:
            break
        keys.append(word & 0xFFFF)
        if word & 0xFFFF == 0x200:
            stream = _u32(d, p + 4)
        p += 4 * ((d[p] & 3) + 1)
    else:
        raise ValueError("setup list not terminated")
    if stream is None:
        raise ValueError("no model stream (setting 0x200)")
    binds, q, section = [], stream, 0
    for _ in range(65536):
        if q >= len(d):
            raise ValueError("model stream runs past the end")
        op = d[q]
        if op == 0:
            break
        n = (op >> 6) + 1
        if q + n > len(d):
            raise ValueError("model stream runs past the end")
        if op in (1, 2, 3, 4):
            section = op
        elif op == 0x90:
            binds.append((d[q + 1], d[q + 2], section))
        q += n
    else:
        raise ValueError("model stream not terminated")
    ph = _u32(d, 8)
    raw = []
    for k in range(512):
        if ph + k * 8 + 8 > len(d):
            raise ValueError("directory runs past the end")
        tag = d[ph + k * 8]
        if tag == 255:
            break
        raw.append((k, tag, _u32(d, ph + k * 8 + 4)))
    else:
        raise ValueError("directory not terminated")
    starts = sorted({off for _, _, off in raw})
    rows = []
    for k, tag, off in raw:
        at = ph + off
        later = [s for s in starts if s > off]
        row = {"index": k, "tag": tag, "kind": TAG_KIND.get(tag, "tag%d" % tag), "offset": off,
               "end": later[0] if later else len(d) - ph, "bone": None, "object": None, "source": None,
               "destination": None}
        if at + 52 > len(d) and tag in (0,):
            raise ValueError("knock-off record past the end")
        if tag == 1:
            row["bone"] = d[at + 1]
        elif tag == 3:
            row["object"], row["bone"] = struct.unpack_from(">H", d, at)[0], d[at + 3]
        elif tag == 0:
            row["bone"], row["object"] = d[at + 1], struct.unpack_from(">H", d, at + 50)[0]
        elif tag == 250:
            row["source"], row["destination"] = struct.unpack_from(">4HI", d, at)[1:3]
        rows.append(row)
    return {"settings": keys, "binds": binds, "rows": rows, "directory": ph}


def candidates(cat):
    """{'objects': {object: how}, 'rows': [directory row indices]} of the head set's candidates (see the module text)."""
    objects = {}
    for bone, obj, section in cat["binds"]:
        if bone in HEAD_BONES:
            objects.setdefault(obj, "bone%d" % bone)
    rows = []
    for row in cat["rows"]:
        kind = row["kind"]
        if kind == "chain" and row["bone"] == 1:
            rows.append(row["index"])
        elif kind in ("rigid", "knock") and (row["object"] in objects or row["bone"] == 1):
            objects.setdefault(row["object"], kind)
            rows.append(row["index"])
    for row in cat["rows"]:
        if row["kind"] == "copy" and row["source"] in objects:
            objects.setdefault(row["destination"], "copy")
            rows.append(row["index"])
    return {"objects": objects, "rows": sorted(rows)}


def _own_head(reason):
    return {"status": "own-head", "how": None, "reason": reason, "entry": None}


def apply(table, asset, cat_bytes):
    """The shipped table's entry for this costume when the player's converted .cat is the one the census read (same
    SHA-256) or has the same candidate objects and rows; otherwise the costume falls back to ONE head row, its own,
    with the reason named."""
    entry = (table or {}).get("recipes", {}).get(asset)
    if entry is None:
        return _own_head("no table entry for %s" % asset)
    if hashlib.sha256(bytes(cat_bytes)).hexdigest() == entry["cat_sha256"]:
        return {"status": "table", "how": "sha256", "reason": None, "entry": entry}
    try:
        found = candidates(read_cat(cat_bytes))
    except (ValueError, IndexError, struct.error) as e:
        return _own_head("%s: unreadable cat (%s)" % (asset, e))
    want = entry["candidates"]
    if sorted(found["objects"]) != list(want["objects"]):
        return _own_head("%s: candidate objects %s differ from the table's %s"
                         % (asset, sorted(found["objects"]), list(want["objects"])))
    if found["rows"] != list(want["rows"]):
        return _own_head("%s: candidate rows %s differ from the table's %s" % (asset, found["rows"], list(want["rows"])))
    return {"status": "table", "how": "candidates", "reason": None, "entry": entry}
