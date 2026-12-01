"""Head-set census over converted DOA2U costumes (DOA2U phase 2 plan, Task 12a). A DEV TOOL, never called by an import.

It reads the controller's conversion cache (build/runtime/<target>.tpr and .cat per recipe), decides which head
candidates (heads.candidates) form each character's shared hairstyles, and writes data/head_sets.json: per recipe its
runtime .cat SHA-256, its candidate objects and rows, the object numbers and directory-row indices of each class, and
its hairstyle. Object numbers and row indices only, no game bytes. heads.apply() uses that table at import.

Content, never object numbers (ledger Q12a.11): two items are equal when their tag (bind bone + section, or row kind),
their exact part (vertex count, attribute layout, index values, submesh rows, texture content keys) and their float
count match and every float is within EPS. A texture's content key is the SHA-256 of its format, size and raw
base-level blocks. Keys are class ids per character, assigned against representatives.

Classes (ledger Q12a.2 as replaced by s5_check B2, with Q12a.13 and Q12a.14), per character over its recipes:
  - a key found in at least CORE_OUTFITS outfits is a core key; a recipe's head-set key = the multiset of its core keys;
    recipes with equal head-set keys form a cluster; a cluster carried by at least 2 outfits is a shared hairstyle,
    numbered by the lowest (outfit, internal) that carries it; its recipes' core items are HEAD SET(h);
  - a key in exactly 2 outfits is OUTFIT ("shared with COS x"); a key in 1 outfit and in every recipe of it is OUTFIT;
    a key in 1 outfit and in some of its recipes is VARIANT ITEM when the recipe's cluster is shared;
  - a recipe whose cluster is not shared is MISMATCH: its core and variant items are OWN HEAD;
  - rule 5: an outfit with a recipe that has no bone-1 object other than OUTFIT ones is MISMATCH, its bone-1 objects
    OWN HEAD (an unshared head the OUTFIT rule would otherwise leave in the body);
  - an item that follows another (a copy row's destination object, a copy row, a rigid or knock-off row) takes the
    class of the item it follows and stays out of the head-set key.

Run (embedded Python of the editor, which carries the engine): python.exe -I -B census.py run ... ; then report.
"""
import argparse
import collections
import hashlib
import importlib
import json
import math
import os
import re
import struct
import sys
import time

try:
    from . import heads, split
except ImportError:  # run as a script: load the sibling heads.py by its path (no package on sys.path)
    import importlib.util
    _spec = importlib.util.spec_from_file_location(
        "heads", os.path.join(os.path.dirname(os.path.abspath(__file__)), "heads.py"))
    heads = importlib.util.module_from_spec(_spec)
    _spec.loader.exec_module(heads)
    sys.modules["heads"] = heads  # split.py, loaded by path below, reuses this heads
    _spec = importlib.util.spec_from_file_location(
        "split", os.path.join(os.path.dirname(os.path.abspath(__file__)), "split.py"))
    split = importlib.util.module_from_spec(_spec)
    _spec.loader.exec_module(split)

EPS = 3e-5
CORE_OUTFITS = 3
NEAR = (1e-5, 1e-4)
HEAD_CLASSES = ("HEAD SET", "OWN HEAD", "VARIANT ITEM")


# ------------------------------------------------------------------------------------------ equality within a tolerance
def _dist(fa, fb, limit=math.inf):
    """Largest absolute difference (L-infinity), returning early once it passes limit. NaN counts as infinite."""
    if fa == fb:
        return 0.0
    m = 0.0
    for x, y in zip(fa, fb):
        d = x - y
        if d < 0:
            d = -d
        if d > m:
            m = d
            if m > limit:
                return m
        elif d != d:
            return math.inf
    return m


def _group(it):
    return (it["tag"], it["shape"], len(it["floats"]))


def distance(a, b, limit=math.inf):
    if _group(a) != _group(b):
        return math.inf
    return _dist(a["floats"], b["floats"], limit)


def equal(a, b, eps=EPS):
    return distance(a, b, eps) <= eps


def assign_keys(items, eps=EPS, prefix="K"):
    """Give every item a 'key': the class id of the first representative within eps (same group), else a new one.
    Returns the margins over all pairs: largest within-class distance, smallest between-class distance (same group;
    different groups are infinitely apart), and every pair whose distance lies in NEAR."""
    reps = collections.defaultdict(list)
    members = collections.defaultdict(list)
    n = 0
    for it in items:
        g = _group(it)
        for rep in reps[g]:
            if _dist(it["floats"], rep["floats"], eps) <= eps:
                it["key"] = rep["key"]
                break
        else:
            n += 1
            it["key"] = "%s%d" % (prefix, n)
            reps[g].append(it)
        members[it["key"]].append(it)
    max_within, near = 0.0, []
    for key, ms in members.items():
        if len(ms) < 2 or all(m["floats"] == ms[0]["floats"] for m in ms):
            continue
        spread = max((max(col) - min(col) for col in zip(*(m["floats"] for m in ms))), default=0.0)
        max_within = max(max_within, spread)
        if spread >= NEAR[0]:
            for i in range(len(ms)):
                for j in range(i + 1, len(ms)):
                    d = _dist(ms[i]["floats"], ms[j]["floats"])
                    if NEAR[0] <= d <= NEAR[1]:
                        near.append(("within", key, d))
    min_between, closest = math.inf, None
    for g, rs in reps.items():
        keys = [r["key"] for r in rs]
        for i in range(len(keys)):
            for j in range(i + 1, len(keys)):
                best = math.inf
                for a in members[keys[i]]:
                    for b in members[keys[j]]:
                        best = min(best, _dist(a["floats"], b["floats"], best))
                if NEAR[0] <= best <= NEAR[1]:
                    near.append(("between", keys[i] + "/" + keys[j], best))
                if best < min_between:
                    min_between, closest = best, (keys[i], keys[j])
    return {"max_within": max_within, "min_between": min_between, "closest": closest, "near": near,
            "classes": n, "chained": min_between <= eps}


# ------------------------------------------------------------------------------------------------------ classification
def _bone1(it):
    return it["id"][0] == "obj" and (it["tag"].startswith("b1s") or it["tag"] in ("rigid1", "knock1"))


def _eye(it):
    return it["id"][0] == "obj" and it["tag"].startswith(("b17s", "b21s"))


# Accessories ruled OUTFIT and out of the head-set key by name (ledger Q12a.16 (4)), reviewed in task-12a-review.md
# 4(a): a bone-1 object whose geometry recurs in other outfits with other textures. {(asset, object): (vertices,
# reason)}. Object numbers read from the census itself (np_runs/d2u2/t12/a/acc_lookup.log); run() refuses an entry
# whose recipe lacks that object, or whose object is not a candidate of that vertex count.
_K45 = (160, "review K45: 160 v bone-1 accessory of Kasumi COS 9, 17, 19, 20 (COS 7's object with other textures)")
_K55 = (130, "review K55: 130 v bone-1 accessory of Lei Fang COS 15, 18, 19, 20")
ACCESSORIES = {
    ("kas08", 15): _K45, ("kas28", 17): _K45, ("kas48", 17): _K45, ("kas68", 17): _K45,
    ("kas17", 20): _K45, ("kas37", 20): _K45, ("kas57", 20): _K45, ("kas77", 20): _K45,
    ("kas18", 16): _K45, ("kas38", 16): _K45,
    ("kas19", 14): _K45, ("kas39", 15): _K45, ("kas59", 15): _K45, ("kas79", 15): _K45,
    ("lei09", 14): _K55, ("lei29", 13): _K55, ("lei16", 14): _K55, ("lei36", 14): _K55,
    ("lei13", 14): _K55, ("lei33", 14): _K55, ("lei15", 14): _K55, ("lei35", 13): _K55,
}


def classify(recipes, eps=EPS, core=CORE_OUTFITS, accessories=None):
    """recipes: [{asset, outfit, internal, slots, items: [{id, tag, shape, floats, follows, drives, normals}]}] of ONE
    character. accessories: {(asset, object number): reason} forced OUTFIT and out of the key (default ACCESSORIES)."""
    accessories = ACCESSORIES if accessories is None else accessories
    by_outfit = collections.defaultdict(list)
    for r in recipes:
        by_outfit[r["outfit"]].append(r)
    keyed = [it for r in recipes for it in r["items"] if it.get("follows") is None]
    stats = assign_keys(keyed, eps)
    outfits_of = collections.defaultdict(set)
    keys_of = {}
    for r in recipes:
        keys_of[r["asset"]] = collections.Counter(it["key"] for it in r["items"] if it.get("follows") is None)
        for k in keys_of[r["asset"]]:
            outfits_of[k].add(r["outfit"])
    histogram = dict(sorted(collections.Counter(len(v) for v in outfits_of.values()).items()))
    controller = []
    tent = {}
    for r in recipes:
        for it in r["items"]:
            if it.get("follows") is not None:
                continue
            k, outs = it["key"], outfits_of[it["key"]]
            note = ""
            if it["id"][0] == "obj" and (r["asset"], it["id"][1]) in accessories:
                acc = accessories[(r["asset"], it["id"][1])]
                tent[(r["asset"], it["id"])] = ("OUTFIT", "accessory, " + (acc[1] if isinstance(acc, tuple) else acc))
                continue
            if len(outs) >= core:
                t = "CORE"
            elif len(outs) == 1:
                t = "OUTFIT" if all(k in keys_of[o["asset"]] for o in by_outfit[r["outfit"]]) else "VARIANT?"
            else:
                t = "OUTFIT"
                note = "shared with COS %s" % ", ".join(str(o) for o in sorted(outs - {r["outfit"]}))
            if t == "OUTFIT" and _eye(it):  # Q12a.16 (6): an eye is never OUTFIT
                t, note = "VARIANT?", "eye (never OUTFIT)" + ("; " + note if note else "")
            tent[(r["asset"], it["id"])] = (t, note)
        dup = [k for k, c in keys_of[r["asset"]].items() if c > 1]
        if dup:
            controller.append("STOP: %s carries two candidates of equal key %s (the multiset cannot pair them)"
                              % (r["asset"], dup))
        if not any(it["tag"].startswith(("b17", "b21")) for it in r["items"]):
            controller.append("STOP: %s has no candidate on bone 17 or 21 (no eyes found)" % r["asset"])
    rule5 = set()
    for o, rs in by_outfit.items():
        for r in rs:
            if not any(_bone1(it) and it.get("follows") is None and tent[(r["asset"], it["id"])][0] != "OUTFIT"
                       for it in r["items"]):
                rule5.add(o)
    for o in sorted(rule5):
        controller.append("rule 5: COS %s has a recipe with no bone-1 candidate other than OUTFIT ones (%s): its "
                          "bone-1 candidates are OWN HEAD, the outfit is MISMATCH"
                          % (o, ", ".join(r["asset"] for r in by_outfit[o])))
    hs_key = {}
    for r in recipes:
        if r["outfit"] in rule5:
            continue
        hs_key[r["asset"]] = tuple(sorted(it["key"] for it in r["items"] if it.get("follows") is None
                                          and tent[(r["asset"], it["id"])][0] == "CORE"))
    groups = collections.defaultdict(list)
    for r in recipes:
        if r["asset"] in hs_key:
            groups[hs_key[r["asset"]]].append(r)
    clusters = []
    for key, rs in groups.items():
        outs = sorted({r["outfit"] for r in rs})
        clusters.append({"key": list(key), "recipes": [r["asset"] for r in rs], "outfits": outs,
                         "shared": bool(key) and len(outs) >= 2, "h": None,
                         "first": min((r["outfit"], r["internal"]) for r in rs)})
    # Q12a.16 (5): a cluster whose key differs from a larger shared cluster's only in chain keys is a FITTED VARIANT of
    # it (its own part, the same row name).
    chain_keys = {it["key"] for r in recipes for it in r["items"] if it.get("follows") is None
                  and it["tag"].startswith("chain")}

    def nonchain(c):
        return collections.Counter(k for k in c["key"] if k not in chain_keys)
    for c in clusters:
        c["fitted_of"] = None
        if not c["key"]:
            continue
        bases = [b for b in clusters if b is not c and b["shared"] and nonchain(b) == nonchain(c)
                 and (len(b["outfits"]), [-x for x in b["first"]]) > (len(c["outfits"]), [-x for x in c["first"]])]
        if bases:
            c["fitted_of"] = max(bases, key=lambda b: (len(b["outfits"]), [-x for x in b["first"]]))
    shared = sorted((c for c in clusters if c["shared"] and c["fitted_of"] is None), key=lambda c: c["first"])
    for h, c in enumerate(shared):
        c["h"] = h
    for c in clusters:  # a variant of a variant takes its base's base
        while c["fitted_of"] is not None and c["fitted_of"]["fitted_of"] is not None:
            c["fitted_of"] = c["fitted_of"]["fitted_of"]
    nvar = collections.Counter()
    for c in sorted((c for c in clusters if c["fitted_of"] is not None), key=lambda c: c["first"]):
        c["h"] = c["fitted_of"]["h"]
        nvar[c["h"]] += 1
        c["variant"] = nvar[c["h"]]
    for c in clusters:
        c.setdefault("variant", None)
    clusters.sort(key=lambda c: (c["h"] is None, c["h"] if c["h"] is not None else 0, c["variant"] or 0, c["first"]))
    cluster_of = {a: c for c in clusters for a in c["recipes"]}
    out = {}
    for r in recipes:
        c = cluster_of.get(r["asset"])
        ok = c is not None and (c["shared"] or c["fitted_of"] is not None)
        classes = {}
        for it in r["items"]:
            if it.get("follows") is not None:
                continue
            t, note = tent[(r["asset"], it["id"])]
            if ok:
                cl = {"CORE": "HEAD SET", "VARIANT?": "VARIANT ITEM", "OUTFIT": "OUTFIT"}[t]
            elif t == "OUTFIT" and not (r["outfit"] in rule5 and _bone1(it)):
                cl = "OUTFIT"
            else:
                cl = "OWN HEAD"
            classes[it["id"]] = {"class": cl, "h": c["h"] if ok and cl == "HEAD SET" else None, "key": it["key"],
                                 "note": note}
        for it in r["items"]:
            f = it.get("follows")
            if f is None:
                continue
            seen = set()
            while f is not None and f not in classes:
                nxt = next((x for x in r["items"] if x["id"] == f), None)
                if nxt is None or f in seen:
                    raise ValueError("%s: %s follows %s, which the recipe does not hold" % (r["asset"], it["id"], f))
                seen.add(f)
                f = nxt.get("follows")
            src = classes[f]
            classes[it["id"]] = {"class": src["class"], "h": src["h"], "key": None, "note": "follows %s %d" % f}
        for it in r["items"]:  # Q12a.16 (1): a chain row takes the class of the object it moves; it keeps its key
            if "drives" not in it or it.get("follows") is not None:
                continue
            d = it["drives"]
            if d is None:
                classes[it["id"]].update({"class": "OUTFIT", "h": None, "note": "moves a body object"})
                continue
            if d not in classes:
                raise ValueError("%s: %s moves %s, which the recipe does not hold" % (r["asset"], it["id"], d))
            classes[it["id"]].update({"class": classes[d]["class"], "h": classes[d]["h"], "note": "moves %s %d" % d})
        if not ok:
            for it in r["items"]:
                if classes[it["id"]]["class"] == "OUTFIT" and (_bone1(it) or _eye(it)) and it.get("follows") is None:
                    controller.append("%s (MISMATCH) keeps head-bone OUTFIT object %s (%s) in its body"
                                      % (r["asset"], it["id"][1], classes[it["id"]]["note"] or it["tag"]))
        fitted = ok and c["fitted_of"] is not None
        out[r["asset"]] = {"verdict": "FITTED VARIANT" if fitted else "SHARED" if ok else "MISMATCH",
                           "cluster": c["h"] if ok else None, "variant": c["variant"] if ok else None,
                           "classes": classes}
    outfits = {}
    for o, rs in sorted(by_outfit.items()):
        outfits[o] = {"verdict": "MISMATCH" if any(out[r["asset"]]["verdict"] == "MISMATCH" for r in rs) else "SHARED",
                      "recipes": [r["asset"] for r in rs]}
    for k, outs in sorted(outfits_of.items(), key=lambda kv: int(kv[0][1:])):
        if 3 <= len(outs) <= 5 and len(outs) >= core:
            if not any(c["shared"] and len(c["outfits"]) >= 6 and k in c["key"] for c in clusters):
                controller.append("key %s in %d outfits (COS %s) outside a cluster of at least 6 outfits"
                                  % (k, len(outs), ", ".join(map(str, sorted(outs)))))
    if stats["chained"]:
        controller.append("classes %s/%s are %.3g apart, within eps: the greedy classes chain" %
                          (stats["closest"][0], stats["closest"][1], stats["min_between"]))
    for r in recipes:
        if out[r["asset"]]["verdict"] == "MISMATCH" and r["outfit"] not in rule5 and shared:
            mine = collections.Counter(hs_key.get(r["asset"], ()))
            near = min(shared, key=lambda c: sum(((collections.Counter(c["key"]) - mine)
                                                  + (mine - collections.Counter(c["key"]))).values()))
            theirs = collections.Counter(near["key"])
            controller.append("%s (COS %s) MISMATCH: nearest shared hairstyle %d; keys only here %s, only there %s"
                              % (r["asset"], r["outfit"], near["h"], sorted((mine - theirs).elements()),
                                 sorted((theirs - mine).elements())))
    # Q12a.16 (2): per cluster, the largest normal difference between items of one key (normals are not in the key)
    for c in clusters:
        first, worst = {}, 0.0
        for a in c["recipes"]:
            for it in next(r for r in recipes if r["asset"] == a)["items"]:
                if it.get("follows") is not None or not it.get("normals"):
                    continue
                ref = first.setdefault(it["key"], it["normals"])
                if len(ref) == len(it["normals"]):
                    worst = max(worst, _dist(ref, it["normals"]))
        c["normal_max"] = worst
    for c in clusters:
        c["fitted_of"] = None if c["fitted_of"] is None else c["fitted_of"]["h"]
    key_info = {}
    for it in keyed:
        key_info.setdefault(it["key"], "%s %s" % (it["tag"], it["shape"][0] if it["shape"] and isinstance(
            it["shape"][0], int) else ""))
    return {"recipes": out, "outfits": outfits, "clusters": clusters, "controller": controller,
            "histogram": histogram, "stats": stats, "outfits_of_key": {k: sorted(v) for k, v in outfits_of.items()},
            "key_info": key_info}


# ----------------------------------------------------------------------------------------- record and stream content
ALT_WORD = 0x60 // 4   # chain record word 24: the alternate binding's block offset (fix 2b, alt_worker.SLOT)


def _word_content(w, floats):
    """One content word: exponent 0 or 255 (integers, flags, zero) exact, the rest a float (compared within EPS)."""
    if ((w >> 23) & 0xFF) in (0, 255):
        return w
    floats.append(struct.unpack(">f", struct.pack(">I", w))[0])
    return "f"


def alternate_content(d, ph, w, floats):
    """Fix 2b (ruling R25): the content of the alternate binding a chain record's word 24 (+0x60) points at, made
    relative, so equal bindings written at different offsets of two cats compare equal. Layout (alt_worker.py
    write_binding :83-97 and add_alternates :125-127; engine append = 16-aligned, directory-relative offsets): w = a
    five-word block (pattern p, offsets o, mapping m, 0, normal program n or 0), appended after the four regions it
    names, which were appended in that order: pattern [p, o) = '>hH' (tag, converted object) + padding (:85); offsets
    [o, m) = '>4f' rows, 999 sentinels (:86-88); mapping [m, n or w) = '>I' destinations (:89-95); normal program
    [n, w) (engine doa2u_normal_writer.normal_program: a '>2H5I' header whose five words point at its later parts,
    then those parts). Key: the header relative to p; the pattern's tag, its object masked (as the moved-object word,
    Q12a.16 (1)); offsets and normal-program words by _word_content (floats within EPS); mapping words exact; the
    normal header's pointers relative to p. A block that cannot be read raises ValueError (census run stops there,
    as Decoded's own refusal at :525 does)."""
    def fail(why):
        raise ValueError("alternate block at %#x (+0x60): %s" % (w, why))
    if w % 4 or ph + w + 20 > len(d):
        fail("past the end or unaligned")
    p, o, m, z, n = struct.unpack_from(">5I", d, ph + w)
    end_map = n if n else w
    if z or any(x % 4 for x in (p, o, m, n)) or not (p + 4 <= o <= m <= end_map <= w) or (n and not n < w):
        fail("header (%#x, %#x, %#x, %#x, %#x) out of order" % (p, o, m, z, n))

    def words(a, b):
        return struct.unpack_from(">%dI" % ((b - a) // 4), d, ph + a)
    tag = struct.unpack_from(">h", d, ph + p)[0]
    shape = [("alt", o - p, m - p, (n - p) if n else 0, w - p), ("tag", tag), tuple(words(p + 4, o)),
             tuple(_word_content(x, floats) for x in words(o, m)), tuple(words(m, end_map))]
    if n:
        if n + 24 > w:
            fail("normal program header past the block")
        normal = words(n, w)
        head = [normal[0]]
        for x in normal[1:6]:
            if x and not n <= x < w:
                fail("normal program pointer %#x outside [%#x, %#x)" % (x, n, w))
            head.append(("p", x - p) if x else 0)
        shape.append((tuple(head), tuple(_word_content(x, floats) for x in normal[6:])))
    return tuple(shape)


def chain_content(cat_bytes, ph, row):
    """A chain row's content (shape, floats): its record bytes as big-endian words; pointers into its own span made
    relative; the word naming the moved object (at the row's 'ref') masked to its kind, never the object number
    (ledger Q12a.16 (1)); other words with exponent 0 or 255 (integers, flags, zero) exact; the rest floats. Word 24
    (+0x60), when not 0, is the alternate binding's block offset (fix 2b): keyed on the block's content
    (alternate_content), never on the offset; 0 keeps the rule above (so a cat without alternates keys as before)."""
    d = cat_bytes
    rec = d[ph + row["offset"]:ph + row["end"]]
    words = struct.unpack(">%dI" % (len(rec) // 4), rec[:len(rec) // 4 * 4])
    masked = (row["ref"] - row["offset"]) // 4 if row.get("ref") and row["offset"] <= row["ref"] < row["end"] else None
    shape, floats = [len(rec)], []
    for i, w in enumerate(words):
        if i == masked:
            shape.append(("moves", row.get("moves")))
        elif i == ALT_WORD and w:
            shape.append(alternate_content(d, ph, w, floats))
        elif row["offset"] <= w < row["end"]:
            shape.append(("p", w - row["offset"]))
        elif ((w >> 23) & 0xFF) in (0, 255):
            shape.append(("x", w))
        else:
            shape.append("f")
            floats.append(struct.unpack(">f", struct.pack(">I", w))[0])
    return tuple(shape), tuple(floats)


def stream_floats(words, stride_words, normal_columns):
    """Split one vertex stream's float words into (content floats, normals): the normal attribute's columns
    (ledger Q12a.16 (2)) are left out of the content and returned apart."""
    keep, normals = [], []
    for i, w in enumerate(words):
        (normals if i % stride_words in normal_columns else keep).append(w)
    return keep, normals


def follows_of(cat, cand, vertices):
    """Which candidate follows which (by id): copy destinations and copy rows follow the copy source (R2); rigid and
    knock-off rows follow their object; a bone-1 bind in the hidden section that is no copy destination follows the
    recipe's largest bone-1 object of section 0 (the hair, Q12a.16 (3)). Chain rows are keyed and only 'drive' their
    object: {'follows': {id: id}, 'drives': {row id: object id or None}}."""
    rows = {r["index"]: r for r in cat["rows"]}
    follows, drives = {}, {}
    for i in cand["rows"]:
        r = rows[i]
        if r["kind"] == "copy":
            follows[("obj", r["destination"])] = ("obj", r["source"])
            follows[("row", i)] = ("obj", r["source"])
        elif r["kind"] in ("rigid", "knock"):
            follows[("row", i)] = ("obj", r["object"])
        elif r["kind"] == "chain":
            drives[("row", i)] = ("obj", r["object"]) if r["object"] in cand["objects"] else None
    main = [(vertices.get(o, 0), -o) for b, o, s in cat["binds"] if b == 1 and s == 0]
    hair = -max(main)[1] if main else None
    for b, o, s in cat["binds"]:
        if b == 1 and s == 4 and ("obj", o) not in follows and hair is not None:
            follows[("obj", o)] = ("obj", hair)
    return {"follows": follows, "drives": drives}


def straddling(cat_rows, klass):
    """Directory rows whose named objects (a chain's moved object, a rigid / knock-off object, a copy's source and
    destination) and the row itself do not share one class. cat_rows: [index, kind, bone, object, source,
    destination]; klass: {(kind, number): class}; anything absent is BODY."""
    out = []
    for idx, kind, bone, obj, src, dst in cat_rows:
        named = [x for x in (obj, src, dst) if x is not None]
        if not named:
            continue
        cs = {klass.get(("obj", x), "BODY") for x in named} | {klass.get(("row", idx), "BODY")}
        if len(cs) > 1:
            out.append({"row": idx, "kind": kind, "named": named, "classes": sorted(cs)})
    return out


# ------------------------------------------------------------------------------------------------ bodies and glasses
def body_object(obj, bone, section, vertices, shape, floats, textures):
    return {"object": obj, "bone": bone, "section": section, "vertices": vertices,
            "tag": "b%ds%d" % (bone, section), "shape": (vertices, shape), "floats": tuple(floats),
            "textures": tuple(textures)}


def body_compare(a, b, eps=EPS):
    """Pair two recipes' body objects by (bind bone, section, order among that bone's binds), never by number."""
    def ordered(objs):
        count, out = collections.Counter(), {}
        for o in objs:
            k = (o["bone"], o["section"])
            out[(k, count[k])] = o
            count[k] += 1
        return out
    oa, ob = ordered(a), ordered(b)
    rows = []
    for k in sorted(set(oa) | set(ob)):
        x, y = oa.get(k), ob.get(k)
        row = {"bone": k[0][0], "section": k[0][1], "order": k[1], "a": x and x["object"], "b": y and y["object"],
               "distance": None}
        if x is None or y is None:
            row["verdict"] = "unpaired"
        elif x["vertices"] != y["vertices"]:
            row["verdict"] = "count-mismatch"
        else:
            d = distance(x, y)
            row["distance"] = d
            geo, tex = d <= eps, x["textures"] == y["textures"]
            row["verdict"] = {(True, True): "equal", (True, False): "texture", (False, True): "geometry",
                              (False, False): "both"}[(geo, tex)]
        rows.append(row)
    return {"summary": "merge" if rows and all(r["verdict"] == "equal" for r in rows) else "differs", "rows": rows}


def leon_glasses(rows, colour_of=None):
    """Knock-off rows on bone 1 grouped by texture content key (one future part per group); others listed."""
    groups, other = [], []
    for r in rows:
        if r["bone"] != 1:
            other.append(r)
            continue
        g = next((g for g in groups if g["texture"] == r["texture"]), None)
        if g is None:
            g = {"group": len(groups) + 1, "texture": r["texture"],
                 "colour": colour_of(r["texture"]) if colour_of else None, "members": []}
            groups.append(g)
        g["members"].append(r)
    return {"groups": groups, "other": other}


cut = split.cut  # moved to split.py (Task 12b); census.run's re-parse uses the same cut


# ------------------------------------------------------------------------------------------- reading the cache (dev)
SPLITS = {5: {"tpr": 0x00A00000, "cat": 0x00200000, "part_tpr": 0x1400000 - 0x00A00000, "part_cat": 0x400000 - 0x200000},
          12: {"tpr": 0x00C00000, "cat": 0x00200000, "part_tpr": 0x1400000 - 0x00C00000, "part_cat": 0x400000 - 0x200000},
          8: {"tpr": 0x1000000, "cat": 0x200000, "part_tpr": 0x1400000 - 0x1000000, "part_cat": 0x400000 - 0x200000}}
NAMES = {5: "Kasumi", 12: "Lei Fang", 8: "Leon"}
UNDERWEAR = {5: (5, 6, 11, 14), 12: (15, 20)}


def load_engine(engine):
    """The editor engine's readers (engine.zip of the character editor, read only), for this dev tool only."""
    if engine not in sys.path:
        sys.path.insert(1, engine)
    return {m: importlib.import_module("tools.doa4_resources." + m) for m in ("formats", "textures", "character")}


def load_menu(path):
    """{asset: {character, cos, slots, internal, target}} from np_runs/d2u2/r3/tables.txt."""
    menu, char = {}, None
    head = re.compile(r"^==== .*\(DOA2U/recipe character (\d+)\) ====")
    line_re = re.compile(r"^\s*(\d+)\s+(\d+)\s+(\d+)\s+(\w+)\s+\d+\s+\d+\s+[0-9a-f]{12}\s+[0-9a-f]{12}\s+(\w+)")
    with open(path, encoding="utf-8") as f:
        for line in f:
            m = head.match(line)
            if m:
                char = int(m.group(1))
                continue
            m = line_re.match(line)
            if m and char is not None:
                cos, slot, internal, asset, target = int(m.group(1)), int(m.group(2)), int(m.group(3)), m.group(4), m.group(5)
                e = menu.setdefault(asset, {"character": char, "cos": cos, "slots": [], "internal": internal,
                                            "target": target})
                if slot not in e["slots"]:
                    e["slots"].append(slot)
    return menu


class Decoded:
    """One recipe's runtime pair, decoded: cat walk, candidates, every object's content."""

    def __init__(self, eng, folder):
        rt = os.path.join(folder, "build", "runtime")
        cats = [n for n in os.listdir(rt) if n.endswith(".cat")]
        if len(cats) != 1:
            raise ValueError("%s: %d runtime cats" % (rt, len(cats)))
        self.cat_path = os.path.join(rt, cats[0])
        self.tpr_path = self.cat_path[:-4] + ".tpr"
        with open(self.cat_path, "rb") as f:
            self.cat_bytes = f.read()
        with open(self.tpr_path, "rb") as f:
            self.tpr_bytes = f.read()
        self.cat = heads.read_cat(self.cat_bytes)
        self.cand = heads.candidates(self.cat)
        self.cat_sha = hashlib.sha256(self.cat_bytes).hexdigest()
        F, T = eng["formats"], eng["textures"]
        self.T = T
        self.native = F.Xpr(self.tpr_bytes)
        r = F.Reader(self.native.data)
        self._tex = {}
        mdl = next(e.offset for e in self.native.tagged("USER") if self.native.data[e.offset:e.offset + 6] == b"MdlGeo")
        objs = r.children(mdl)
        mats = T.material_records(self.native)
        by_obj = collections.defaultdict(list)
        for m in self.native.meshes:
            by_obj[m.object_index].append(m)
        self.kinds = collections.Counter()
        self.objects = {}
        d = self.native.data
        for oi, obj in enumerate(objs):
            ms = by_obj.get(oi, [])
            layout, idx, floats, normals = [], [], [], []
            for m in ms:
                attrs = tuple((a.stream, a.offset, a.kind, a.usage, a.usage_index) for a in m.attributes)
                self.kinds.update(a.kind for a in m.attributes)
                layout.append((m.vertex_count, tuple(s for _, s in m.streams), attrs, len(m.indices)))
                idx.append(hashlib.sha256(struct.pack(">%dH" % len(m.indices), *m.indices)).hexdigest())
                for si, (off, stride) in enumerate(m.streams):
                    ncols = {a.offset // 4 + j for a in m.attributes if a.stream == si and a.usage == 3
                             for j in range(F.FLOAT_FORMATS[a.kind][1])}
                    keep, nrm = stream_floats(struct.unpack_from(">%df" % (stride * m.vertex_count // 4), d, off),
                                              stride // 4, ncols)
                    floats.extend(keep)
                    normals.extend(nrm)
            subs = r.children(obj)
            texs, subrows, texidx = [], [], []
            for si, sub in enumerate(subs):
                subrows.append((r.u32(sub + 8), r.u32(sub + 16), r.u32(sub + 20)))
                rec = mats.get((oi, si))
                texs.append(tuple(self.texture_key(row[2]) for row in (rec["textures"] if rec else [])))
                texidx.append(tuple(row[2] for row in (rec["textures"] if rec else [])))
            self.objects[oi] = {"vertices": sum(m.vertex_count for m in ms),
                                "triangles": sum(len(m.faces) for m in ms),
                                "geom": (tuple(layout), tuple(idx), tuple(subrows)), "floats": tuple(floats),
                                "normals": tuple(normals), "textures": tuple(texs), "texture_indices": tuple(texidx)}

    def texture_key(self, index):
        if index == 0xFFFFFFFF:
            return "none"
        if index not in self._tex:
            T, native = self.T, self.native
            e = native.tagged("TX2D")[index]
            w = struct.unpack_from(">10I", native.data, e.offset)
            fmt, endian = w[5] & 63, (w[5] >> 6) & 3
            width, height = (w[6] & 8191) + 1, ((w[6] >> 13) & 8191) + 1
            h = hashlib.sha256(struct.pack(">4I", fmt, endian, width, height))
            if fmt in T.FORMATS:
                block, bpp = T.FORMATS[fmt]
                bw, bh = (width + block - 1) // block, (height + block - 1) // block
                pitch = ((w[4] >> 22) & 511) * 32 // block
                tiled = bool(w[4] >> 31)
                ox = oy = 0
                if w[9] & (1 << 11) and min(width, height) <= 16:
                    if (width - 1).bit_length() > (height - 1).bit_length():
                        oy = 16 // block
                    else:
                        ox = 16 // block
                address = native.payload + (w[5] & 0xFFFFF000)
                for by in range(bh):
                    for bx in range(bw):
                        off = T.tiled_offset(bx + ox, by + oy, pitch, bpp) if tiled else ((by + oy) * pitch + bx + ox) * bpp
                        h.update(native.data[address + off:address + off + bpp])
            else:
                h.update(b"unsupported format")
            self._tex[index] = h.hexdigest()
        return self._tex[index]

    def colour(self, index):
        """Dominant RGB of a texture: the most common colour at 16 levels per channel among opaque texels, as the
        mean of the texels in that bucket."""
        w, h, rgba = self.T.decode(self.native, index)
        buckets = collections.defaultdict(list)
        for i in range(0, len(rgba), 4):
            if rgba[i + 3] == 0:
                continue
            buckets[(rgba[i] >> 4, rgba[i + 1] >> 4, rgba[i + 2] >> 4)].append(rgba[i:i + 3])
        if not buckets:
            return None
        top = max(buckets.values(), key=len)
        return tuple(round(sum(p[c] for p in top) / len(top)) for c in range(3)), len(top), w * h

    def chain_item(self, row, drives):
        """A chain row's census item: chain_content (moved-object word masked); it drives its moved object."""
        shape, floats = chain_content(self.cat_bytes, self.cat["directory"], row)
        return {"id": ("row", row["index"]), "tag": "chain%d" % row["bone"], "shape": shape, "floats": floats,
                "follows": None, "drives": drives}

    def bind_of(self):
        out = {}
        for bone, obj, section in self.cat["binds"]:
            out.setdefault(obj, (bone, section))
        return out

    def items(self):
        """The census items of this recipe's head candidates."""
        binds = self.bind_of()
        rows = {r["index"]: r for r in self.cat["rows"]}
        f = follows_of(self.cat, self.cand, {o: v["vertices"] for o, v in self.objects.items()})
        follows, drives = f["follows"], f["drives"]
        out = []
        for oi in sorted(self.cand["objects"]):
            o = self.objects[oi]
            if oi in binds:
                tag = "b%ds%d" % binds[oi]
            else:
                r = next(r for r in self.cat["rows"] if r["object"] == oi and r["kind"] in ("rigid", "knock"))
                tag = "%s%d" % (r["kind"], r["bone"])
            out.append({"id": ("obj", oi), "tag": tag, "shape": (o["vertices"], o["geom"], o["textures"]),
                        "floats": o["floats"], "normals": o["normals"], "follows": follows.get(("obj", oi))})
        for i in self.cand["rows"]:
            r = rows[i]
            if r["kind"] == "chain":
                out.append(self.chain_item(r, drives[("row", i)]))
            else:
                out.append({"id": ("row", i), "tag": r["kind"], "shape": (), "floats": (), "follows": follows[("row", i)]})
        return out

    def body(self, head_objects):
        binds = self.cat["binds"]
        return [body_object(oi, bone, section, self.objects[oi]["vertices"], self.objects[oi]["geom"],
                            self.objects[oi]["floats"], self.objects[oi]["textures"])
                for bone, oi, section in binds if oi not in head_objects]


def _reparse(eng, src, keep_objs, keep_rows, drop_twist):
    data, binds, kept = cut(src, lambda o: o in keep_objs, lambda i: i in keep_rows, drop_twist)
    c = eng["character"].Cat(data)
    bind, _vis = c.attachments(0)
    if sorted(bind) != sorted(binds):
        raise ValueError("engine binds %s != cut binds %s" % (sorted(bind), sorted(binds)))
    return data, binds, kept, sorted("%#x" % k for k in c.settings)


def run(args):
    t0 = time.time()
    eng = load_engine(args.engine)
    menu = load_menu(args.menu)
    with open(os.path.join(args.cache, "conversion-report.json"), encoding="utf-8") as f:
        report = json.load(f)
    ok = {r["asset"]: r for r in report["recipes"] if r["status"] == "ok"}
    failed = [r["asset"] for r in report["recipes"] if r["status"] != "ok"]
    for ch in args.characters:
        t1 = time.time()
        assets = sorted((a for a, e in menu.items() if e["character"] == ch and a in ok),
                        key=lambda a: (menu[a]["cos"], menu[a]["internal"]))
        dec = {a: Decoded(eng, os.path.dirname(ok[a]["build"]) if ok[a]["build"].endswith("build") else ok[a]["build"])
               for a in assets}
        kinds = collections.Counter()
        for a in assets:
            kinds.update(dec[a].kinds)
        part = {"character": ch, "name": NAMES[ch], "assets": assets, "failed": failed, "attribute_kinds":
                {"%#x" % k: n for k, n in kinds.items()}, "recipes": {}, "lines": []}
        reparse = []
        if ch == 8:
            rows = []
            for a in assets:
                dd = dec[a]
                for r in dd.cat["rows"]:
                    if r["kind"] == "knock":
                        o = dd.objects[r["object"]]
                        rows.append({"asset": a, "row": r["index"], "object": r["object"], "bone": r["bone"],
                                     "vertices": o["vertices"],
                                     "texture": hashlib.sha256(repr(o["textures"]).encode()).hexdigest(),
                                     "texture_list": sorted({(k, i) for ks, idx in zip(o["textures"], o["texture_indices"])
                                                             for k, i in zip(ks, idx)})})
            # A group's colour: the dominant RGB of each texture only that group's object draws with.
            cols = {}
            for r in rows:
                if r["texture"] in cols:
                    continue
                others = {k for x in rows if x["texture"] != r["texture"] for k, _ in x["texture_list"]}
                own = [(k, i) for k, i in r["texture_list"] if k not in others and k != "none"]
                found = []
                for k, i in own:
                    try:
                        found.append({"texture": k[:12], "dominant": dec[r["asset"]].colour(i)})
                    except Exception as e:  # noqa: BLE001 - reported as unread
                        found.append({"texture": k[:12], "dominant": "colour UNREAD (%s)" % e})
                cols[r["texture"]] = found or "no texture of its own (the groups differ elsewhere)"
            leon = leon_glasses(rows, cols.get)
            part["leon"] = leon
            for a in assets:
                dd = dec[a]
                knock = [r["index"] for r in dd.cat["rows"] if r["kind"] == "knock"]
                eyes = [(b, o, dd.objects[o]["vertices"]) for b, o, s in dd.cat["binds"] if b in (17, 21)]
                grp = {m["row"]: g["group"] for g in leon["groups"] for m in g["members"] if m["asset"] == a}
                part["recipes"][a] = {"menu": menu[a], "folder": os.path.dirname(dd.cat_path), "cat_sha256": dd.cat_sha,
                                      "cat_size": len(dd.cat_bytes), "tpr_size": len(dd.tpr_bytes),
                                      "candidates": {"objects": sorted(dd.cand["objects"]), "rows": dd.cand["rows"]},
                                      "verdict": "LEON", "hairstyle": None, "eyes": eyes,
                                      "knock_off": [{"row": i, "object": dd.cat["rows"][i]["object"],
                                                     "group": grp.get(i)} for i in knock]}
                sp = SPLITS[8]
                allb = {o for b, o, s in dd.cat["binds"]}
                for name, objs, rws, tw, lim in (("body", allb, [r["index"] for r in dd.cat["rows"] if r["kind"] != "knock"], False, (sp["tpr"], sp["cat"])),
                                                 ("glasses", set(), knock, True, (sp["part_tpr"], sp["part_cat"]))):
                    if name == "glasses" and not knock:
                        continue
                    reparse.append(_reparse_line(eng, a, name, dd, objs, rws, tw, lim))
        else:
            recs = []
            for a in assets:
                e = menu[a]
                recs.append({"asset": a, "outfit": e["cos"], "internal": e["internal"], "slots": e["slots"],
                             "items": dec[a].items()})
            for (a, obj), (verts, reason) in ACCESSORIES.items():
                if a in dec and not (obj in dec[a].cand["objects"] and dec[a].objects[obj]["vertices"] == verts):
                    raise ValueError("ACCESSORIES entry %s object %d is not a %d-vertex candidate there" % (a, obj, verts))
            res = classify(recs)
            part["classify"] = {"clusters": res["clusters"], "controller": res["controller"],
                                "histogram": res["histogram"], "stats": {k: v for k, v in res["stats"].items()},
                                "outfits": {str(k): v for k, v in res["outfits"].items()},
                                "outfits_of_key": res["outfits_of_key"], "key_info": res["key_info"]}
            sp = SPLITS[ch]
            bodies = {}
            for r in recs:
                a, dd, rr = r["asset"], dec[r["asset"]], res["recipes"][r["asset"]]
                byclass = {}
                for iid, c in rr["classes"].items():
                    b = byclass.setdefault(c["class"], {"objects": [], "rows": []})
                    b["objects" if iid[0] == "obj" else "rows"].append(iid[1])
                for b in byclass.values():
                    b["objects"].sort()
                    b["rows"].sort()
                binds = dd.bind_of()
                cat_rows = [[x["index"], x["kind"], x["bone"], x["object"], x["source"], x["destination"]]
                            for x in dd.cat["rows"]]
                part["recipes"][a] = {
                    "cat_rows": cat_rows, "variant": rr["variant"],
                    "straddling": straddling(cat_rows, {iid: c["class"] for iid, c in rr["classes"].items()}),
                    "rigid_flags": [x["index"] for x in dd.cat["rows"] if x["kind"] == "rigid" and x["bone"] >= 128],
                    "menu": menu[a], "folder": os.path.dirname(dd.cat_path), "cat_sha256": dd.cat_sha,
                    "cat_size": len(dd.cat_bytes), "tpr_size": len(dd.tpr_bytes),
                    "candidates": {"objects": sorted(dd.cand["objects"]), "rows": dd.cand["rows"]},
                    "verdict": rr["verdict"], "hairstyle": rr["cluster"], "classes": byclass,
                    "items": [{"id": list(it["id"]), "tag": it["tag"], "bind": list(binds.get(it["id"][1], ()))
                               if it["id"][0] == "obj" else None,
                               "rows_naming": [x["index"] for x in dd.cat["rows"] if it["id"][0] == "obj" and it["id"][1]
                                               in (x["object"], x["source"], x["destination"])],
                               "vertices": dd.objects[it["id"][1]]["vertices"] if it["id"][0] == "obj" else None,
                               "geometry": hashlib.sha256(repr(dd.objects[it["id"][1]]["geom"]).encode()).hexdigest()[:16]
                               if it["id"][0] == "obj" else None,
                               "textures": [list(t) for t in dd.objects[it["id"][1]]["textures"]] if it["id"][0] == "obj" else None,
                               "class": rr["classes"][it["id"]]["class"], "h": rr["classes"][it["id"]]["h"],
                               "key": rr["classes"][it["id"]]["key"], "note": rr["classes"][it["id"]]["note"]}
                              for it in r["items"]]}
                head = set()
                hrows = set()
                for cl in HEAD_CLASSES:
                    head.update(byclass.get(cl, {}).get("objects", []))
                    hrows.update(byclass.get(cl, {}).get("rows", []))
                bodies[a] = dd.body(head)
                allb = {o for b, o, s in dd.cat["binds"]}
                allr = {x["index"] for x in dd.cat["rows"]}
                reparse.append(_reparse_line(eng, a, "body", dd, allb - head, allr - hrows, False, (sp["tpr"], sp["cat"])))
                reparse.append(_reparse_line(eng, a, "head", dd, head, hrows, True, (sp["part_tpr"], sp["part_cat"])))
            under = {}
            for o, info in sorted(res["outfits"].items()):
                rs = sorted(info["recipes"], key=lambda a: menu[a]["internal"])
                base = rs[0]
                under[str(o)] = {"base": base, "listed": o in UNDERWEAR.get(ch, ()), "pairs": [], "groups": []}
                for a in rs:  # underwear groups: recipes whose bodies merge share the group's first body
                    g = next((g for g in under[str(o)]["groups"]
                              if body_compare(bodies[g["body"]], bodies[a])["summary"] == "merge"), None)
                    if g is None:
                        under[str(o)]["groups"].append({"body": a, "recipes": [a]})
                    else:
                        g["recipes"].append(a)
                for a in rs[1:]:
                    cmp_ = body_compare(bodies[base], bodies[a])
                    under[str(o)]["pairs"].append({"a": base, "b": a, "summary": cmp_["summary"],
                                                   "rows": [x for x in cmp_["rows"] if x["verdict"] != "equal"],
                                                   "equal_rows": sum(1 for x in cmp_["rows"] if x["verdict"] == "equal")})
            part["underwear"] = under
        part["reparse"] = reparse
        part["seconds"] = round(time.time() - t1, 1)
        out = os.path.join(args.out, "census_%d.json" % ch)
        tmp = out + ".tmp"
        with open(tmp, "w", encoding="utf-8") as f:
            json.dump(part, f, indent=1, default=_json_default)
        os.replace(tmp, out)
        print("character %d (%s): %d recipes, %.1f s, reparse ok %d / failed %d"
              % (ch, NAMES[ch], len(assets), time.time() - t1, sum(1 for x in reparse if x["ok"]),
                 sum(1 for x in reparse if not x["ok"])))
    print("total %.1f s" % (time.time() - t0))


def _reparse_line(eng, asset, name, dd, objs, rws, twist, limits):
    try:
        data, binds, kept, settings = _reparse(eng, dd.cat_bytes, set(objs), set(rws), twist)
        ok, err = len(data) == len(dd.cat_bytes), None
    except Exception as e:  # noqa: BLE001 - every failure is counted and named
        binds, kept, settings, ok, err = [], [], [], False, "%s: %s" % (type(e).__name__, e)
    tpr_lim, cat_lim = limits
    fits_tpr = len(dd.tpr_bytes) < tpr_lim if name == "body" else len(dd.tpr_bytes) <= tpr_lim
    fits_cat = len(dd.cat_bytes) <= cat_lim
    return {"asset": asset, "cut": name, "ok": ok, "error": err, "size": len(dd.cat_bytes), "binds": len(binds),
            "rows": kept, "settings": settings, "tpr_size": len(dd.tpr_bytes), "tpr_limit": tpr_lim,
            "cat_limit": cat_lim, "fits": fits_tpr and fits_cat}


def _json_default(o):
    if isinstance(o, float) and math.isinf(o):
        return "inf"
    if isinstance(o, (set, tuple)):
        return list(o)
    raise TypeError(type(o))


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    sub = ap.add_subparsers(dest="cmd", required=True)
    r = sub.add_parser("run")
    r.add_argument("--cache", required=True)
    r.add_argument("--menu", required=True)
    r.add_argument("--engine", required=True, help="the character editor's engine.zip")
    r.add_argument("--out", required=True)
    r.add_argument("--characters", default="5,12,8")
    p = sub.add_parser("report")
    p.add_argument("--out", required=True)
    p.add_argument("--table", required=True)
    args = ap.parse_args(argv)
    if args.cmd == "run":
        args.characters = [int(c) for c in args.characters.split(",")]
        run(args)
    else:
        report(args)
    return 0


# ------------------------------------------------------------------------------------------------------------ report
def _fmt(x):
    return "inf" if x in ("inf", math.inf) else "%.3g" % x


def _objs(c):
    return "%s%s" % (c["objects"], (" rows %s" % c["rows"]) if c["rows"] else "")


def report(args):
    """Merge census_<character>.json into census.json, census.md, census_reparse.log and the shipped table."""
    parts = {}
    for ch in (5, 12, 8):
        p = os.path.join(args.out, "census_%d.json" % ch)
        with open(p, encoding="utf-8") as f:
            parts[ch] = json.load(f)
    table = {"format": heads.TABLE_FORMAT, "eps": EPS, "core_outfits": CORE_OUTFITS,
             "note": "Task 12a census over the 131 converted runtime copies; object numbers and directory-row "
                     "indices per recipe; heads.apply() checks a player's .cat against cat_sha256 or candidates. "
                     "outfits: slot -> recipe and the underwear body groups; hairstyles: each row (variant = fitted "
                     "variant of row h) with its part source recipe, objects, rows and sizes. Fallbacks: heads.py.",
             "recipes": {}, "outfits": {}, "hairstyles": {}}
    md, log, surprises = [], [], []
    md.append("# Task 12a census (DOA2U phase 2): head sets, Leon's knock-off items, underwear bodies\n")
    md.append("eps %g (ledger Q12a.11), core keys = keys in at least %d outfits (Q12a.14), copies and rows follow "
              "their source (Q12a.13). Generated by `tools/doa2u_importer/census.py report`; every recipe and every "
              "candidate is in census.json.\n" % (EPS, CORE_OUTFITS))
    for ch in (5, 12, 8):
        part = parts[ch]
        md.append("\n## %s (character %d): %d recipes, %.1f s\n" % (part["name"], ch, len(part["assets"]), part["seconds"]))
        md.append("Failed recipes excluded by name: %s. Vertex attribute kinds seen: %s.\n"
                  % (part["failed"] or "none", part["attribute_kinds"]))
        for a, e in part["recipes"].items():
            m = e["menu"]
            row = {"character": ch, "cos": m["cos"], "slots": m["slots"], "internal": m["internal"],
                   "target": m["target"], "cat_sha256": e["cat_sha256"], "candidates": e["candidates"],
                   "verdict": e["verdict"], "hairstyle": e["hairstyle"]}
            if ch == 8:
                row["knock_off"] = e["knock_off"]
            else:
                row["classes"] = e["classes"]
                row["variant"] = e["variant"]
            table["recipes"][a] = row
        if ch != 8:  # Q12a.17: per outfit its slots and underwear bodies; per hairstyle row its part source
            outs = {}
            for o, info in part["classify"]["outfits"].items():
                slots = {}
                for a in info["recipes"]:
                    for s in part["recipes"][a]["menu"]["slots"]:
                        slots[str(s)] = a
                outs[o] = {"verdict": info["verdict"], "slots": dict(sorted(slots.items())), "underwear": [
                    {"body": g["body"], "recipes": g["recipes"], "tpr_size": part["recipes"][g["body"]]["tpr_size"],
                     "cat_size": part["recipes"][g["body"]]["cat_size"]} for g in part["underwear"][o]["groups"]]}
            table["outfits"][str(ch)] = outs
            hs = []
            for cl in part["classify"]["clusters"]:
                if cl["h"] is None:
                    continue
                src = min(cl["recipes"], key=lambda a: (part["recipes"][a]["menu"]["cos"],
                                                        part["recipes"][a]["menu"]["internal"]))
                e = part["recipes"][src]
                hs.append({"h": cl["h"], "variant": cl["variant"], "source": src, "outfits": cl["outfits"],
                           "recipes": cl["recipes"], "objects": e["classes"]["HEAD SET"]["objects"],
                           "rows": e["classes"]["HEAD SET"]["rows"], "tpr_size": e["tpr_size"],
                           "cat_size": e["cat_size"]})
            table["hairstyles"][str(ch)] = hs
        for x in part["reparse"]:
            log.append("%-6s %-7s %s size %d binds %d rows %s settings %s | cat %d %s %#x, tpr %d %s %#x: %s%s" % (
                x["asset"], x["cut"], "ok    " if x["ok"] else "FAILED", x["size"], x["binds"], x["rows"],
                x["settings"], x["size"], "<=", x["cat_limit"], x["tpr_size"], "<" if x["cut"] == "body" else "<=",
                x["tpr_limit"], "fits" if x["fits"] else "DOES NOT FIT", (" | " + x["error"]) if x["error"] else ""))
            if not x["fits"]:
                surprises.append("%s %s cut does not fit the split (cat %d, tpr %d)" % (x["asset"], x["cut"], x["size"], x["tpr_size"]))
        nok = sum(1 for x in part["reparse"] if x["ok"])
        md.append("Re-parse of every cut 12b would make (built in memory, engine Cat, size kept): %d ok, %d failed; "
                  "%d do not fit the split.\n" % (nok, len(part["reparse"]) - nok,
                                                  sum(1 for x in part["reparse"] if not x["fits"])))
        if ch == 8:
            md.append("### Leon: knock-off rows (tag 0), grouped by texture content\n")
            md.append("| recipe | row | object | bone | vertices | texture key | group | eyes (bone, object, vertices) |")
            md.append("|---|---|---|---|---|---|---|---|")
            grp = {(m["asset"], m["row"]): g for g in part["leon"]["groups"] for m in g["members"]}
            for a, e in part["recipes"].items():
                ks = e["knock_off"] or [None]
                for k in ks:
                    if k is None:
                        md.append("| %s | - | - | - | - | - | - | %s |" % (a, e["eyes"]))
                        continue
                    g = grp.get((a, k["row"]))
                    mem = next((m for gg in part["leon"]["groups"] for m in gg["members"]
                                if m["asset"] == a and m["row"] == k["row"]), None) or \
                        next(m for m in part["leon"]["other"] if m["asset"] == a and m["row"] == k["row"])
                    md.append("| %s | %d | %d | %d | %d | %s | %s | %s |" % (a, k["row"], k["object"], mem["bone"],
                              mem["vertices"], mem["texture"][:12], g["group"] if g else "other", e["eyes"]))
            md.append("\nGroups (one future glasses part each; texture bytes from runtime/leo00.tpr, raw base-level "
                      "blocks; colour = dominant RGB of the first texture, the most common 16-level bucket among "
                      "opaque texels):\n")
            for g in part["leon"]["groups"]:
                md.append("- group %d: texture %s, colour %s, outfits %s" % (
                    g["group"], g["texture"][:12], g["colour"],
                    ["%s (COS %d)" % (m["asset"], part["recipes"][m["asset"]]["menu"]["cos"]) for m in g["members"]]))
            if part["leon"]["other"]:
                md.append("- not grouped (not on bone 1): %s" % [(m["asset"], m["row"], m["object"]) for m in part["leon"]["other"]])
            continue
        c = part["classify"]
        st = c["stats"]
        md.append("### Margins\n")
        near = collections.OrderedDict()
        for kind, key, dist in st["near"]:
            e = near.setdefault((kind, key), [0, dist, dist])
            e[0] += 1
            e[1], e[2] = min(e[1], dist), max(e[2], dist)
        md.append("Largest within-class distance %s; smallest between-class distance %s (classes %s); %d classes; eps "
                  "%g. Pairs in [1e-5, 1e-4], per class or class pair (pairs, smallest, largest): %s.\n" % (
                      _fmt(st["max_within"]), _fmt(st["min_between"]), st["closest"], st["classes"], EPS,
                      "; ".join("%s %s: %d, %.4g, %.4g" % (k[0], k[1], *v) for k, v in near.items()) or "none"))
        if st["near"]:
            surprises.append("%s: %d pairs lie in [1e-5, 1e-4]: %s" % (part["name"], len(st["near"]), "; ".join(
                "%s %s [%s] (%d pairs, up to %.4g)" % (k[0], k[1], c["key_info"].get(k[1].split("/")[0], "?"), v[0], v[2])
                for k, v in near.items())))
        md.append("Outfits per key (histogram, outfits: keys): %s\n" % c["histogram"])
        md.append("### Clusters (by head-set key; h = shared hairstyle)\n")
        md.append("| h | fitted variant | shared | outfits | largest normal difference | recipes (asset COS/internal, "
                  "internal//20, slots) |")
        md.append("|---|---|---|---|---|---|")
        nshared = nfitted = 0
        for cl in c["clusters"]:
            nshared += 1 if cl["h"] is not None and cl["variant"] is None else 0
            nfitted += 1 if cl["variant"] is not None else 0
            mem = []
            for a in cl["recipes"]:
                m = part["recipes"][a]["menu"]
                mem.append("%s %d/%d, %d, v%s" % (a, m["cos"], m["internal"], m["internal"] // 20,
                                                   ",".join(map(str, m["slots"]))))
            md.append("| %s | %s | %s | %s | %.3g | %s |" % (
                "-" if cl["h"] is None else cl["h"], "-" if cl["variant"] is None else "of h%d, #%d" % (cl["h"], cl["variant"]),
                "yes" if cl["shared"] else "no", cl["outfits"], cl["normal_max"], "; ".join(mem)))
            if cl["shared"] and cl["variant"] is None:
                d20 = collections.Counter(part["recipes"][a]["menu"]["internal"] // 20 for a in cl["recipes"])
                major = d20.most_common(1)[0][0]
                odd = [a for a in cl["recipes"] if part["recipes"][a]["menu"]["internal"] // 20 != major]
                if odd:
                    surprises.append("%s hairstyle %d (mostly internal//20 = %d): %s disagree with internal//20"
                                     % (part["name"], cl["h"], major, ", ".join(
                                         "%s (internal %d)" % (a, part["recipes"][a]["menu"]["internal"]) for a in odd)))
        mism = sorted(int(o) for o, info in c["outfits"].items() if info["verdict"] == "MISMATCH")
        md.append("\n%s has %d shared hairstyles and %d fitted variants by these rules; MISMATCH outfits: %s.\n"
                  % (part["name"], nshared, nfitted, mism or "none"))
        surprises.append("%s: %d hairstyles + %d fitted variants; MISMATCH outfits %s" % (part["name"], nshared, nfitted,
                                                                                         mism or "none"))
        md.append("### Hairstyle rows: the part's source recipe (fitted variants included)\n")
        for cl in c["clusters"]:
            if cl["h"] is None:
                continue
            src = min(cl["recipes"], key=lambda a: (part["recipes"][a]["menu"]["cos"], part["recipes"][a]["menu"]["internal"]))
            e = part["recipes"][src]
            md.append("- h%d%s: %s (COS %d, internal %d), outfits %s: HEAD SET %s" % (
                cl["h"], "" if cl["variant"] is None else " fitted #%d" % cl["variant"], src, e["menu"]["cos"],
                e["menu"]["internal"], cl["outfits"], _objs(e["classes"]["HEAD SET"])))
        md.append("\n### Outfits: slot -> recipe -> cluster, verdict, the body 12b would cut\n")
        md.append("| COS | verdict | slots | body recipe(s) | underwear |")
        md.append("|---|---|---|---|---|")
        und = part["underwear"]
        for o, info in sorted(c["outfits"].items(), key=lambda kv: int(kv[0])):
            slots = []
            dup = False
            for a in sorted(info["recipes"], key=lambda a: part["recipes"][a]["menu"]["internal"]):
                m = part["recipes"][a]["menu"]
                dup = dup or len(m["slots"]) > 1
                h = part["recipes"][a]["hairstyle"]
                slots.append("v%s -> %s -> %s" % (",".join(map(str, m["slots"])), a, "h%d" % h if h is not None else "own"))
            u = und[o]
            differ = [p["b"] for p in u["pairs"] if p["summary"] != "merge"]
            body = u["base"] + ((" + " + ", ".join(differ)) if differ else "")
            md.append("| %s | %s%s | %s | %s | %s |" % (o, info["verdict"], " (slots duplicated)" if dup else "",
                                                       "; ".join(slots), body,
                                                       ("listed; " if u["listed"] else "") + ("bodies differ: %s" % differ if differ else "bodies equal (merge)")))
            if differ and not u["listed"]:
                surprises.append("%s COS %s is not on the underwear list but its variants' bodies differ: %s vs %s"
                                 % (part["name"], o, u["base"], differ))
            if u["listed"] and not differ:
                surprises.append("%s COS %s is on the underwear list but its variants' bodies are equal (merge)" % (part["name"], o))
        md.append("\n### Underwear: body objects outside the head classes, paired by (bone, section, order)\n")
        for o, u in sorted(und.items(), key=lambda kv: int(kv[0])):
            for p in u["pairs"]:
                if p["summary"] == "merge":
                    continue
                md.append("- COS %s%s %s vs %s: %d equal; %s" % (o, " (listed)" if u["listed"] else "", p["a"], p["b"],
                          p["equal_rows"], "; ".join("bone %d s%d #%d obj %s/%s %s" % (r["bone"], r["section"], r["order"],
                                                     r["a"], r["b"], r["verdict"]) for r in p["rows"])))
        md.append("\n### Every recipe's classes (the shipped table's rows)\n")
        md.append("| recipe | COS | internal | verdict | h | HEAD SET | OUTFIT | VARIANT ITEM | OWN HEAD |")
        md.append("|---|---|---|---|---|---|---|---|---|")
        for a, e in part["recipes"].items():
            cl = e["classes"]
            md.append("| %s | %d | %d | %s | %s | %s | %s | %s | %s |" % (
                a, e["menu"]["cos"], e["menu"]["internal"], e["verdict"], "-" if e["hairstyle"] is None else e["hairstyle"],
                *[(_objs(cl[k]) if k in cl else "") for k in ("HEAD SET", "OUTFIT", "VARIANT ITEM", "OWN HEAD")]))
        strad = ["%s row %d (%s) names %s: %s" % (a, s["row"], s["kind"], s["named"], s["classes"])
                 for a, e in part["recipes"].items() for s in e["straddling"]]
        md.append("\n### Straddling rows (a row whose named objects, a chain's moved object included, fall in two "
                  "classes)\n")
        md.append("\n".join("- " + s for s in strad) if strad else "None: every directory row's named objects (chains' "
                                                                    "moved objects included) and the row share one class.")
        if strad:
            surprises.append("%s: %d straddling rows (see census.md)" % (part["name"], len(strad)))
        flags = ["%s rows %s" % (a, e["rigid_flags"]) for a, e in part["recipes"].items() if e["rigid_flags"]]
        if flags:
            surprises.append("%s: rigid rows with a bone selector >= 128: %s" % (part["name"], "; ".join(flags)))
        for s in c["controller"]:
            surprises.append("%s: %s" % (part["name"], s))
        if ch == 5:
            for cos in (13, 19):
                info = c["outfits"][str(cos)]
                surprises.append("Kasumi COS %d: %s by the data; recipes %s; DOA2U duplicates slots %s" % (
                    cos, info["verdict"], info["recipes"],
                    {a: part["recipes"][a]["menu"]["slots"] for a in info["recipes"]}))
            k11 = part["recipes"].get("kas11")
            if k11:
                surprises.append("Kasumi COS 11 v0 = kas11 (target %s): verdict %s, hairstyle %s" % (
                    k11["menu"]["target"], k11["verdict"], k11["hairstyle"]))
    md.append("\n## For the controller\n")
    md.append("\n".join("- " + s for s in surprises) if surprises else "- nothing")
    full = {"eps": EPS, "core_outfits": CORE_OUTFITS, "characters": {str(k): v for k, v in parts.items()}}
    for path, text in ((os.path.join(args.out, "census.json"), json.dumps(full, indent=1)),
                       (os.path.join(args.out, "census.md"), "\n".join(md) + "\n"),
                       (os.path.join(args.out, "census_reparse.log"), "\n".join(log) + "\nok %d failed %d\n" % (
                           sum(1 for p in parts.values() for x in p["reparse"] if x["ok"]),
                           sum(1 for p in parts.values() for x in p["reparse"] if not x["ok"]))),
                       (args.table, json.dumps(table, indent=1, sort_keys=True) + "\n")):
        tmp = path + ".tmp"
        with open(tmp, "w", encoding="utf-8", newline="\n") as f:
            f.write(text)
        os.replace(tmp, path)
    with open(args.table, encoding="utf-8") as f:
        back = json.load(f)
    assert back["recipes"].keys() == table["recipes"].keys()
    print("report: %d recipes in the table, %d surprises" % (len(table["recipes"]), len(surprises)))


if __name__ == "__main__":
    sys.exit(main())
