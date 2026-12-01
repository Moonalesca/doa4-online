"""Tests for the DOA2U importer's library writer (DOA2U phase 2 plan, Task 13b).

tools/doa2u_importer/library.py turns Task 12's plans (split.plan_character / split.plan_whole, written by
split.write_plan) into one checked folder: manifest.txt (format 2) and the files it names. The oracles are the 13a
reader (manifest2.parse, the port of the game's parser), the plans' recorded sizes and SHA-1s and the source bytes;
never the writer's own lines. Expected refusal texts are copied from the C++ literals they cite.

Every fixture here is synthetic (small made-up bytes, no game file is read). Every refusal test asserts the reason text.

Run: py -3 -I tests/tools/test_doa2u_library.py   (writes only under per-test temporary folders)
"""
import hashlib
import importlib.util
import json
import os
import shutil
import sys
import tempfile
import unittest
from unittest import mock

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
if ROOT not in sys.path:
    sys.path.insert(0, ROOT)

from tools.doa2u_importer import ImportRefused, census, library, manifest2, split  # noqa: E402


def _load_planner_fixtures():
    """PlanWorld (split.plan_character on synthetic caches) from the Task 12b tests, loaded by path, no bytecode."""
    path = os.path.join(ROOT, "tests", "tools", "test_doa2u_importer.py")
    spec = importlib.util.spec_from_file_location("test_doa2u_importer_fixtures", path)
    module = importlib.util.module_from_spec(spec)
    keep, sys.dont_write_bytecode = sys.dont_write_bytecode, True
    try:
        spec.loader.exec_module(module)
    finally:
        sys.dont_write_bytecode = keep
    return module


ti = _load_planner_fixtures()

# Synthetic pivot rows (binary fractions, exact in float32; no character's xbe row: the Task 12b tests' LEON_PIVOTS).
EYES_PIVOTS = ((0.0625, 0.125, 0.09375), (-0.0625, 0.125, 0.09375))
NECK_ROW = (-0.03125, 0.25, 0.0625)   # synthetic row 1 (fix 4): no character's xbe row
SMALL = {"whole_tpr": 400, "whole_cat": 200, "entry": 100000}   # test budgets (Q13b.4 `limits=`)
SMALL_SPLITS = {5: {"tpr": 100, "cat": 50}}


def sha1(data):
    return hashlib.sha1(data).hexdigest()


def blob(tag, n=40):
    """Made-up bytes: the tag, padded with '.' to n bytes (every model and role file here is >= 16 bytes)."""
    data = tag.encode("ascii")
    assert len(data) <= n, tag
    return data + b"." * (n - len(data))


def put(path, data):
    os.makedirs(os.path.dirname(path), exist_ok=True)
    with open(path, "wb") as f:
        f.write(data)
    return path


def read(path):
    with open(path, "rb") as f:
        return f.read()


class Builder:
    """A hand-built plan in plan.json's exact schema (split.py _Planner keys). Each (asset, route) is one conversion
    folder under <tmp>/cache holding its runtime tpr and doa2u-<role>.bin files; cut .cat files and the eyes file go
    in the plan's folder, as write_plan puts them."""

    def __init__(self, tmp, character, name=None):
        self.tmp, self.c, self.name = tmp, character, name or str(character)
        self.folder = os.path.join(tmp, "plans", self.name)
        os.makedirs(self.folder, exist_ok=True)
        self.plan = {"format": 1, "character": character, "folder": self.folder, "parts": [], "outfits": [],
                     "packages": [], "report": []}
        self.convs = {}

    def conversion(self, asset, route, tpr=None, roles=None):
        if (asset, route) not in self.convs:
            run = os.path.join(self.tmp, "cache", "%s-%s-%s" % (asset, route, self.name), "build", "runtime")
            path = put(os.path.join(run, "x00.tpr"), tpr if tpr is not None else blob("tpr %s %s" % (asset, route)))
            files = roles if roles is not None else {"surface": blob("surface %s %s" % (asset, route))}
            paths = {r: put(os.path.join(run, "doa2u-%s.bin" % r), d) for r, d in sorted(files.items())}
            self.plan["packages"].append({"tpr": path, "route": route, "roles": paths})
            self.convs[(asset, route)] = path
        return self.convs[(asset, route)]

    def entry(self, asset, route, cat_name, cat, tpr, roles):
        path = self.conversion(asset, route, tpr, roles)
        data = read(path)
        cat_path = put(os.path.join(self.folder, cat_name), cat)
        return dict(tpr=path, tpr_sha1=sha1(data), tpr_size=len(data), route=route, cat=cat_path, cat_sha1=sha1(cat),
                    cat_size=len(cat))

    def part(self, pid, source, role="hair", h=None, variant=None, route="editor", cat=None, tpr=None, roles=None,
             eyes=None, neck=None):
        p = dict(id=pid, h=h, variant=variant, role=role, source=source, objects=[60], rows=[0])
        p.update(self.entry(source, route, "%s.part-%s.cat" % (source, pid),
                            cat if cat is not None else blob("part %s %s" % (source, pid)), tpr, roles))
        if eyes:   # never made by split.py (review M4 of Task 12b): the plan defect's fixture
            next(q for q in self.plan["packages"] if q["tpr"] == p["tpr"])["roles"]["eyes"] = eyes
        if neck:   # split.py puts neck on body packages only; a part gets it when it shares its body's tpr (fix 4 P2)
            next(q for q in self.plan["packages"] if q["tpr"] == p["tpr"])["roles"]["neck"] = neck
        self.plan["parts"].append(p)
        return pid

    def body(self, recipe, route="editor", cut="body", cat=None, tpr=None, roles=None, eyes=None, neck=None):
        b = dict(recipe=recipe, cut=cut, eyes=eyes)   # no `neck` key: neck lives only in the package's roles (R11)
        b.update(self.entry(recipe, route, "%s.%s.cat" % (recipe, cut),
                            cat if cat is not None else blob("%s %s %s" % (cut, recipe, route)), tpr, roles))
        if eyes:
            next(p for p in self.plan["packages"] if p["tpr"] == b["tpr"])["roles"]["eyes"] = eyes
        if neck:
            next(p for p in self.plan["packages"] if p["tpr"] == b["tpr"])["roles"]["neck"] = neck
        return b

    @staticmethod
    def default(recipe):
        return dict(recipe=recipe, cut="default", tpr=None, cat=None, eyes=None)

    def eyes(self, data=None):
        return put(os.path.join(self.folder, "eyes-%d.bin" % self.c),
                   data if data is not None else split.eyes_file(self.c, *EYES_PIVOTS))

    def neck(self, data=None):
        return put(os.path.join(self.folder, "neck-%d.bin" % self.c),
                   data if data is not None else split.neck_file(self.c, NECK_ROW))

    def outfit(self, cos, bodies, parts=("none",)):
        self.plan["outfits"].append({"cos": cos, "U": len(bodies), "parts": list(parts), "bodies": list(bodies),
                                     "fallback": None})

    def path(self):
        return os.path.join(self.folder, "plan.json")

    def save(self):
        """The plan as plan.json holds it (written, then read back)."""
        with open(self.path(), "w", encoding="utf-8") as f:
            json.dump(self.plan, f, indent=1)
        with open(self.path(), encoding="utf-8") as f:
            return json.load(f)


def whole_recipes(tmp, specs, route):
    """plan_whole's recipes: {(asset, route): {tpr, cat, files, cos}} for [(asset, cos)], one made-up conversion each."""
    out = {}
    for asset, cos in specs:
        run = os.path.join(tmp, "conv", "%s-%s" % (asset, route), "build", "runtime")
        tpr = put(os.path.join(run, "x00.tpr"), blob("tpr %s %s" % (asset, route)))
        files = {"runtime/x00.tpr": tpr}
        for role in ("surface", "arm-roll"):
            files["runtime/doa2u-%s.bin" % role] = put(os.path.join(run, "doa2u-%s.bin" % role),
                                                        blob("%s %s %s" % (role, asset, route)))
        out[(asset, route)] = {"tpr": tpr, "cat": blob("whole cat %s %s" % (asset, route), 48), "files": files,
                               "cos": cos}
    return out


def fatten(world):
    """PlanWorld writes 7-byte surface files; the library refuses role files under 16 bytes (our stricter rule), so the
    round-trip worlds give each its own 40 bytes."""
    for (asset, route), r in world.recipes.items():
        for rel, path in r["files"].items():
            put(path, blob("%s %s %s" % (rel[-24:], asset, route)))


def kasumi_world(tmp):
    """Character 5 through the real split.plan_character: hairstyles h0 = kas00 (also COS 1's body: one tpr, one
    package), h1 = kas20, h2 = kas40, h3 = kas60 with fitted variant h3v1 = kas62 for COS 2; COS 2 has two underwear
    groups whose second body's cut and tpr equal the first's (-> `body default`); COS 13 is a MISMATCH outfit (own head
    part `own13`, role original)."""
    w = ti.PlanWorld(os.path.join(tmp, "w5"), 5)
    for asset, hair in (("kas00", 60), ("kas20", 61), ("kas40", 62), ("kas60", 66), ("kas62", 67)):
        w.add(asset, hair, tpr=blob("tpr %s" % asset))
    w.add("kas21", 61, tpr=blob("tpr kas21"))
    cat = w.add("kas05", 60, cos=2, tpr=blob("tpr kas05"))
    w.add("kas06", 60, cos=2, cat=cat, tpr=blob("tpr kas05"))
    w.outfit(1, {0: "kas00", 1: "kas21"}, [("kas00", ["kas00", "kas21"])])
    w.outfit(2, {0: "kas05", 1: "kas06"}, [("kas05", ["kas05"]), ("kas06", ["kas06"])])
    w.add("kas13", 64, cos=13, verdict="MISMATCH", tpr=blob("tpr kas13"),
          classes={"OWN HEAD": {"objects": [0, 1, 2, 64], "rows": [0]}, "OUTFIT": {"objects": [w.n + 1], "rows": [1]}})
    w.outfit(13, {0: "kas13"}, [("kas13", ["kas13"])], verdict="MISMATCH")
    w.hair(0, "kas00", [1, 2, 13], 60)
    w.hair(1, "kas20", [1, 2, 13], 61)
    w.hair(2, "kas40", [1, 2, 13], 62)
    w.hair(3, "kas60", [1, 2, 13], 66)
    w.hair(3, "kas62", [2], 67, variant=1)
    fatten(w)
    return w


def leon_world(tmp):
    """Character 8 through plan_character: leo00 (COS 1, no glasses), leo01 (COS 2, glasses group 2), leo02 / leo03
    (COS 3 / 4, group 1); bodies pivot route with the eyes file, glasses parts from the editor route."""
    w = ti.PlanWorld(os.path.join(tmp, "w8"), 8)
    w.table.pop("outfits")
    w.table.pop("hairstyles")
    for i, group in enumerate((None, 2, 1, 1)):
        asset = "leo%02d" % i
        knock = [] if group is None else [{"group": group, "object": 34, "row": 2}]
        data = w.add(asset, 60, cos=i + 1, route="pivot", knock=knock, verdict="LEON",
                     glasses=None if group is None else "row", tpr=blob("tpr %s pivot" % asset))
        if group is not None:
            w.add(asset, 60, cos=i + 1, route="editor", cat=data, knock=knock, verdict="LEON",
                  tpr=blob("tpr %s editor" % asset))
    fatten(w)
    return w


def saved(plan, blobs, folder):
    split.write_plan(plan, blobs, folder)
    with open(os.path.join(folder, "plan.json"), encoding="utf-8") as f:
        return json.load(f)


def real_plans(tmp):
    """Four plans as Task 13c will hand them over: 5 and 8 from plan_character, 6 (pivot, eyes) and 7 (editor, an
    Archive recipe with cos None) from plan_whole."""
    k = kasumi_world(tmp)
    p5 = saved(*k.plan(), os.path.join(tmp, "w5", "out"))
    lw = leon_world(tmp)
    p8 = saved(*lw.plan(pivots=EYES_PIVOTS), os.path.join(tmp, "w8", "out"))
    f6 = os.path.join(tmp, "w6")
    p6 = saved(*split.plan_whole(6, whole_recipes(tmp, [("gen04", 5), ("gen00", 1)], "pivot"), EYES_PIVOTS,
                                 out_dir=f6), f6)
    f7 = os.path.join(tmp, "w7")
    p7 = saved(*split.plan_whole(7, whole_recipes(tmp, [("hel09", None), ("hel01", 1)], "editor"), out_dir=f7), f7)
    return [p8, p6, p5, p7]   # not in character order: build sorts them


class LibCase(unittest.TestCase):
    def setUp(self):
        self.tmp = tempfile.mkdtemp(prefix="t13b_")
        self.addCleanup(shutil.rmtree, self.tmp, True)
        self.out = os.path.join(self.tmp, "lib")

    def build(self, plans, **kw):
        return library.build(plans, self.out, **kw)

    def manifest(self):
        return read(os.path.join(self.out, "manifest.txt"))

    def parsed(self):
        r = manifest2.parse(self.manifest())
        self.assertTrue(r.ok, r.error)
        return r

    def refused(self, plans, **kw):
        with self.assertRaises(ImportRefused) as cm:
            library.build(plans, self.out, **kw)
        return cm.exception.path, cm.exception.reason

    def left(self, report):
        return {o["label"]: o["reason"] for o in report["left_out"]}

    def labels(self):
        return [o.label for o in self.parsed().outfits]


class LibraryTests(LibCase):
    def test_limits_default_cxx_literals(self):
        """S1: the default budgets are the C++ literals: kWholeTpr 0x1400000 / kWholeCat 0x400000
        (src/doa4_costumes.h:46-47), kEntryLimit 65535 * 2048 + 1 (src/doa4_afs_overlay.h:44); the default splits are
        census.SPLITS (checked against kLeonSplit and the game table in Step 0)."""
        self.assertEqual(library.LIMITS, {"whole_tpr": 0x1400000, "whole_cat": 0x400000, "entry": 65535 * 2048 + 1})
        self.assertEqual({c: (s["tpr"], s["cat"]) for c, s in census.SPLITS.items()},
                         {5: (0xA00000, 0x200000), 12: (0xC00000, 0x200000), 8: (0x1000000, 0x200000)})

    def test_names_unique(self):
        """Q13b.3 / Q13.5 names, one of each kind; each passes manifest2's file-name rule (its private _safe_file_name,
        called here) and the set is unique after case folding; S7's collision refusals."""
        b5 = Builder(self.tmp, 5)
        b5.part("h0", "kas00", h=0, roles={"surface": blob("s kas00"), "arm-roll": blob("a kas00")})
        b5.outfit(1, [b5.body("kas00")], ["none", "h0"])
        b5.outfit(2, [b5.body("KAS07", cut="whole")])
        b8 = Builder(self.tmp, 8)
        b8.part("g1", "leo03", role="glasses")
        b8.outfit(4, [b8.body("leo03", route="pivot", eyes=b8.eyes())], ["none", "g1"])
        report = self.build([b5.save(), b8.save()])
        names = sorted(os.listdir(self.out))
        want = ["kas00-body.cat", "kas00-ed-arm-roll.bin", "kas00-ed-surface.bin", "kas00-ed.tpr", "kas00-part-h0.cat",
                "kas07-ed-surface.bin", "kas07-ed.tpr", "kas07-whole.cat", "leo-eyes.bin", "leo03-body.cat",
                "leo03-ed-surface.bin", "leo03-ed.tpr", "leo03-part-g1.cat", "leo03-pv-surface.bin", "leo03-pv.tpr",
                "manifest.txt"]
        self.assertEqual(names, want)
        files = [n for n in names if n != "manifest.txt"]
        self.assertEqual(sorted(report["names"]), files)
        self.assertTrue(all(manifest2._safe_file_name(n) for n in files))
        self.assertEqual(len({n.casefold() for n in files}), len(files))
        self.assertEqual(report["names"]["leo-eyes.bin"], b8.plan["packages"][1]["roles"]["eyes"])  # never leo03-pv-eyes
        r = self.parsed()
        self.assertEqual(manifest2.render(r)[1], "files=15")
        # S7: a library name two different sources would get (two characters with the asset kas04; then by case only)
        for second in ("kas04", "KAS04"):
            shutil.rmtree(self.out, True)
            shutil.rmtree(os.path.join(self.tmp, "plans"), True)
            c5, c12 = Builder(self.tmp, 5), Builder(self.tmp, 12)
            c5.outfit(1, [c5.body("kas04")])
            c12.outfit(1, [c12.body(second)])
            path, reason = self.refused([c12.save(), c5.save()])
            self.assertEqual((path, reason), (c12.path(), "library name kas04-ed.tpr would hold two files: %s and %s"
                                              % (c5.convs[("kas04", "editor")], c12.convs[(second, "editor")])))
        # S7: two plans of one character, named by their plan paths
        a, b = Builder(self.tmp, 5, "a"), Builder(self.tmp, 5, "b")
        a.outfit(1, [a.body("kas01")])
        b.outfit(2, [b.body("kas02")])
        self.assertEqual(self.refused([a.save(), b.save()]),
                         (b.path(), "a second plan of character 5 (the first: %s)" % a.path()))
        # S7: a row name from row_names.json that fails the row-name rule
        c = Builder(self.tmp, 5, "c")
        c.part("h0", "kas00", h=0)
        c.outfit(1, [c.body("kas01")], ["none", "h0"])
        self.assertEqual(self.refused([c.save()], row_names={"5": {"h0": "Hair down"}}),
                         (c.path(), "part h0: row name 'Hair down' is not 1-24 of A-Z 0-9 _"))
        self.assertFalse(os.path.exists(self.out))

    def test_library_round_trip(self):
        """A split character with a MISMATCH own part and a U 2 outfit with `body default`, a Leon-like character with
        none + glasses and a pivot eyes file, a whole pivot character, a whole editor character with an Archive outfit
        (cos None): build accepts, the 13a reader accepts, the counts equal the plans'."""
        plans = real_plans(self.tmp)
        report = self.build(plans)
        r = self.parsed()
        by_c = {p["character"]: p for p in plans}
        self.assertEqual(sorted(by_c), [5, 6, 7, 8])
        self.assertEqual(report["left_out"], [])
        self.assertEqual(len(r.outfits), sum(len(p["outfits"]) for p in plans))
        self.assertEqual(len(r.parts), sum(len(p["parts"]) for p in plans))
        self.assertEqual(report["outfits"], len(r.outfits))
        self.assertEqual(report["parts"], len(r.parts))
        self.assertEqual(manifest2.render(r)[1], "files=%d" % report["files"])
        self.assertEqual(report["check"], {"result": "ok", "files": report["files"], "parts": len(r.parts),
                                           "outfits": len(r.outfits)})
        self.assertEqual(report["manifest_bytes"], len(self.manifest()))
        self.assertEqual([o.character for o in r.outfits], sorted(o.character for o in r.outfits))  # character order
        self.assertEqual({c: n["outfits"] for c, n in report["per_character"].items()},
                         {c: len(p["outfits"]) for c, p in by_c.items()})
        # the shapes the fixture was built for
        k2 = next(o for o in r.outfits if o.label == "kas05")
        self.assertEqual((k2.underwear, k2.bodies[1]), (2, k2.bodies[0]))
        self.assertIn(b"\nbody default\n", self.manifest())
        k13 = next(o for o in r.outfits if o.label == "kas13")
        self.assertEqual([(p.kind, p.id, p.row_name) for p in k13.parts][:2],
                         [("part", "own13", "ORIGINAL"), ("part", "h0", "HAIR_DOWN")])
        leo = next(o for o in r.outfits if o.label == "leo01")
        self.assertEqual([(p.kind, p.row_name) for p in leo.parts], [("none", "NO_GLASSES"), ("part", "GLASSES_1"),
                                                                    ("part", "GLASSES_2")])
        self.assertEqual(dict(leo.packages[0].roles)["eyes"].name, "leo-eyes.bin")
        self.assertNotIn("eyes", dict(leo.packages[1].roles))
        self.assertEqual([o.label for o in r.outfits if o.character == 6], ["gen00", "gen04"])
        self.assertEqual(dict(r.outfits[[o.label for o in r.outfits].index("gen04")].packages[0].roles)["eyes"].name,
                         "gen-eyes.bin")
        self.assertEqual([o.label for o in r.outfits if o.character == 7], ["hel01", "hel09"])   # cos None last
        hel09 = next(o for o in r.outfits if o.label == "hel09")
        self.assertEqual((hel09.bodies[0].cat.name, [p.kind for p in hel09.parts]), ("hel09-whole.cat", ["none"]))
        # every file in the folder is one the manifest names (nothing exclusive to nothing is copied), and the identities
        # of the written outfits are all different (the game would list them all)
        named = {line.split("=", 1)[1].split(" ")[0] for line in manifest2.render(r) if line.startswith("file.")}
        self.assertEqual(sorted(named | {"manifest.txt"}), sorted(os.listdir(self.out)))
        self.assertEqual(len({manifest2.identity(o) for o in r.outfits}), len(r.outfits))

    def test_part_and_body_share_tpr_one_file_and_package(self):
        """Kasumi's h0 and COS 1's body come from one conversion (kas00, editor): one file line for the tpr, one
        package line, and both the part and the outfit's body carry that package."""
        k = kasumi_world(self.tmp)
        plan = saved(*k.plan(), os.path.join(self.tmp, "w5", "out"))
        h0 = next(p for p in plan["parts"] if p["id"] == "h0")
        body = next(o for o in plan["outfits"] if o["cos"] == 1)["bodies"][0]
        self.assertEqual(h0["tpr"], body["tpr"])          # the fixture's precondition: one tpr path
        self.build([plan])
        text = self.manifest().decode("ascii")
        self.assertEqual([ln for ln in text.split("\n") if ln.startswith("file kas00-ed.tpr ")],
                         ["file kas00-ed.tpr %d %s" % (h0["tpr_size"], h0["tpr_sha1"])])
        self.assertEqual(len([ln for ln in text.split("\n") if ln.startswith("package kas00-ed.tpr ")]), 1)
        r = self.parsed()
        part = next(p for p in r.parts if p.id == "h0")
        o = next(o for o in r.outfits if o.label == "kas00")
        self.assertEqual((part.files.tpr.name, o.bodies[0].tpr.name), ("kas00-ed.tpr", "kas00-ed.tpr"))
        self.assertEqual(part.package, o.packages[0])
        self.assertEqual(o.bodies[0].cat.name, "kas00-body.cat")
        self.assertEqual(part.files.cat.name, "kas00-part-h0.cat")

    def test_neck_on_shared_body_part_package(self):
        """fix 4 P2 (R9): a part and a body on one tpr both carry neck: the build is NOT refused (the role moves bone 1
        whoever holds it; eyes on a part stays refused, M4) and the role file is named <prefix>-neck.bin once."""
        self.assertIn("neck", manifest2.ROLES)
        d = Builder(self.tmp, 5, "neck_shared")
        neck = d.neck()
        d.part("h0", "kas00", h=0, neck=neck)
        d.outfit(1, [d.body("kas00", neck=neck)], ["none", "h0"])
        plan = d.save()
        self.assertEqual(plan["parts"][0]["tpr"], plan["outfits"][0]["bodies"][0]["tpr"])   # precondition: one tpr
        self.assertEqual(len(plan["packages"]), 1)
        self.build([plan])
        self.assertEqual(read(os.path.join(self.out, "kas-neck.bin")), split.neck_file(5, NECK_ROW))
        self.assertEqual([n for n in sorted(os.listdir(self.out)) if "neck" in n], ["kas-neck.bin"])
        text = self.manifest().decode("ascii")
        self.assertEqual(len([ln for ln in text.split("\n") if ln.startswith("file kas-neck.bin ")]), 1)
        r = self.parsed()
        part = next(p for p in r.parts if p.id == "h0")
        o = next(o for o in r.outfits if o.label == "kas00")
        self.assertEqual(part.package, o.packages[0])
        self.assertEqual(dict(part.package.roles)["neck"].name, "kas-neck.bin")
        # control: the same fixture with eyes on the part is still refused
        shutil.rmtree(self.out, True)
        e = Builder(self.tmp, 5, "eyes_shared")
        e.part("h0", "kas00", h=0, eyes=e.eyes())
        e.outfit(1, [e.body("kas00")], ["none", "h0"])
        self.assertEqual(self.refused([e.save()]),
                         (e.path(), "part h0: its package carries an eyes role (deferred M4 of Task 12b)"))
        self.assertFalse(os.path.exists(self.out))
        # the real planner with the tuple patched to Kasumi (5): her h0 part shares COS 1's body package
        k = kasumi_world(self.tmp)
        with mock.patch.object(split, "NECK_CHARACTERS", (5,)):
            plan = saved(*k.plan(neck_row=NECK_ROW), os.path.join(self.tmp, "w5", "out"))
        h0 = next(p for p in plan["parts"] if p["id"] == "h0")
        self.assertEqual(h0["tpr"], next(o for o in plan["outfits"] if o["cos"] == 1)["bodies"][0]["tpr"])
        self.build([plan])
        r = self.parsed()
        self.assertEqual(dict(next(p for p in r.parts if p.id == "h0").package.roles)["neck"].name, "kas-neck.bin")
        self.assertTrue(r.outfits)
        for o in r.outfits:   # Outfit.packages: each body's, then each part row's (manifest2.Outfit)
            bodies = o.packages[:len(o.bodies)]
            self.assertEqual([getattr(dict(p.roles).get("neck"), "name", None) for p in bodies], ["kas-neck.bin"] * len(bodies), o.label)
        self.assertEqual(read(os.path.join(self.out, "kas-neck.bin")), split.neck_file(5, NECK_ROW))

    def test_row_names_from_data(self):
        """Q13.6 / Q13b.3: data/row_names.json as the brief gives it; a fitted variant (h3v1) takes its base row's name;
        role original is ORIGINAL; glasses by id; a part with no name in the file is refused by name."""
        with open(os.path.join(ROOT, "tools", "doa2u_importer", "data", "row_names.json"), encoding="utf-8") as f:
            self.assertEqual(json.load(f), {
                "5": {"h0": "HAIR_DOWN", "h1": "HIGH_PONYTAIL", "h2": "LOW_PONYTAIL", "h3": "BRAIDED_PONYTAIL"},
                "12": {"h0": "STYLE_1", "h1": "STYLE_2", "h2": "STYLE_3", "h3": "STYLE_4"},
                "8": {"g1": "GLASSES_1", "g2": "GLASSES_2", "g3": "GLASSES_3"}})
        b5 = Builder(self.tmp, 5)
        for pid, h, v in (("h0", 0, None), ("h3", 3, None), ("h3v1", 3, 1)):
            b5.part(pid, "kas%d%d" % (h, 0 if v is None else v), h=h, variant=v)
        b5.part("own13", "kas13", role="original")
        b5.outfit(1, [b5.body("kas01")], ["none", "h0", "h3"])
        b5.outfit(2, [b5.body("kas02")], ["none", "h0", "h3v1", "own13"])
        b12 = Builder(self.tmp, 12)
        b12.part("h1", "lei20", h=1)
        b12.outfit(1, [b12.body("lei01")], ["none", "h1"])
        b8 = Builder(self.tmp, 8)
        b8.part("g2", "leo04", role="glasses")
        b8.outfit(1, [b8.body("leo00")], ["none", "g2"])
        self.build([b5.save(), b12.save(), b8.save()])   # row_names omitted: the shipped file, as production calls it
        r = self.parsed()
        self.assertEqual([(p.character, p.id, p.row_name) for p in r.parts],
                         [(5, "h0", "HAIR_DOWN"), (5, "h3", "BRAIDED_PONYTAIL"), (5, "h3v1", "BRAIDED_PONYTAIL"),
                          (5, "own13", "ORIGINAL"), (8, "g2", "GLASSES_2"), (12, "h1", "STYLE_2")])
        self.assertEqual([p.row_name for p in r.outfits[0].parts], ["ORIGINAL", "HAIR_DOWN", "BRAIDED_PONYTAIL"])
        shutil.rmtree(self.out)
        b5.part("h4", "kas40", h=4)
        b5.outfit(3, [b5.body("kas03")], ["none", "h4"])
        self.assertEqual(self.refused([b5.save()]), (b5.path(), "part h4 has no row name for character 5 in %s"
                                                     % os.path.join(library.DATA_DIR, "row_names.json")))
        self.assertEqual(self.refused([b5.save()], row_names={"5": {"h0": "A", "h3": "B"}}),
                         (b5.path(), "part h4 has no row name for character 5 in the row_names argument"))

    def test_labels_are_body0_asset(self):
        """Q13.4: the label is the outfit's body 0 recipe (not the cos, not another body's recipe)."""
        b5 = Builder(self.tmp, 5)
        b5.outfit(4, [b5.body("kas09"), b5.body("kas04")])
        b5.outfit(1, [b5.body("kas11"), b5.default("kas12")])
        b7 = Builder(self.tmp, 7)
        b7.outfit(None, [b7.body("hel09", cut="whole")])
        self.build([b7.save(), b5.save()])
        self.assertEqual(self.labels(), ["kas09", "kas11", "hel09"])

    def test_size_limits_mirror_splitwhy(self):
        """Q13b.4 / S1: SplitWhy's one record per outfit, its order and texts (src/doa4_costumes.cpp:526-552, Hex
        "0x%llX" :34-38), and kEntryLimit's `>=` (src/doa4_library.cpp:695), on small budgets: a size equal to a limit
        is kept, one byte over leaves the WHOLE outfit with the C++ text."""
        b = Builder(self.tmp, 5)
        b.part("h0", "kas50", h=0, tpr=blob("p", 300), cat=blob("c", 150))   # exactly the room left (tpr, cat): kept
        b.part("h1", "kas51", h=1, tpr=blob("p", 301))     # one over the room left, below the whole budget (9b)
        b.part("h2", "kas52", h=2, cat=blob("c", 151))     # cat one over 200 - 50
        b.outfit(1, [b.body("kas01", tpr=blob("t", 100), cat=blob("c", 50))], ["none", "h0"])   # at the split: kept
        b.outfit(2, [b.body("kas02", tpr=blob("t", 101))], ["none", "h0"])   # above the split, below whole (9)
        b.outfit(3, [b.body("kas03", cat=blob("c", 51))], ["h0"])
        b.outfit(4, [b.body("kas04")], ["none", "h1"])
        b.outfit(5, [b.body("kas05")], ["h2"])
        b.outfit(6, [b.body("kas06", tpr=blob("t", 400), cat=blob("c", 200))])   # none only: whole budget, at it
        b.outfit(7, [b.body("kas07", tpr=blob("t", 401))])
        b.outfit(8, [b.body("kas08", cat=blob("c", 201))])
        b.outfit(9, [b.body("kas09", tpr=blob("t", 101))])          # none only: the split does not apply
        b.outfit(10, [b.body("kas10"), b.body("kas11", tpr=blob("t", 101))], ["h0", "none"])  # body 1 checked too
        b12 = Builder(self.tmp, 12)
        b12.part("h0", "lei50", h=0)
        b12.outfit(1, [b12.body("lei01")], ["none", "h0"])          # a part on a character with no split
        b12.outfit(2, [b12.body("lei02")])
        report = self.build([b.save(), b12.save()], splits=SMALL_SPLITS, limits=SMALL)
        self.assertEqual(self.left(report), {
            "kas02": "body tpr kas02-ed.tpr is 0x65 bytes, over the split 0x64 (a head part takes the rest)",
            "kas03": "body cat kas03-body.cat is 0x33 bytes, over the split 0x32 (a head part takes the rest)",
            "kas04": "head part tpr kas51-ed.tpr is 0x12D bytes, over the room left 0x12C",
            "kas05": "head part cat kas52-part-h2.cat is 0x97 bytes, over the room left 0x96",
            "kas07": "body tpr kas07-ed.tpr is 0x191 bytes, over the whole budget 0x190",
            "kas08": "body cat kas08-body.cat is 0xC9 bytes, over the whole budget 0xC8",
            "kas10": "body tpr kas11-ed.tpr is 0x65 bytes, over the split 0x64 (a head part takes the rest)",
            "lei01": "character 12 has no room for a head part"})
        self.assertEqual([o["character"] for o in report["left_out"]], [5] * 7 + [12])
        self.assertEqual(self.labels(), ["kas01", "kas06", "kas09", "lei02"])
        # kEntryLimit, `>=`: a model file of exactly `entry` bytes leaves the outfit, one byte less is kept
        shutil.rmtree(self.out)
        e = Builder(self.tmp, 5, "entry")
        e.outfit(1, [e.body("kas21", tpr=blob("t", 999))])
        e.outfit(2, [e.body("kas22", tpr=blob("t", 1000))])
        e.outfit(3, [e.body("kas23", cat=blob("c", 1000))])
        report = self.build([e.save()], limits={"whole_tpr": 5000, "whole_cat": 5000, "entry": 1000})
        self.assertEqual(self.left(report), {"kas22": "kas22-ed.tpr is above 999 bytes",
                                             "kas23": "kas23-body.cat is above 999 bytes"})
        self.assertEqual(self.labels(), ["kas21"])
        # a split at or above the whole budget leaves the part no room (rest 0, doa4_costumes.cpp:538-539), NOT whole -
        # split (negative)
        shutil.rmtree(self.out)
        r = Builder(self.tmp, 5, "rest")
        r.part("h0", "kas50", h=0)
        r.outfit(1, [r.body("kas31")], ["none", "h0"])
        report = self.build([r.save()], splits={5: {"tpr": 500, "cat": 50}}, limits=SMALL)
        self.assertEqual(self.left(report), {"kas31": "head part tpr kas50-ed.tpr is 0x28 bytes, over the room left 0x0"})

    def test_default_splits_are_census_splits(self):
        """T2.12: splits omitted (as production calls build): Kasumi's split 0xA00000 applies to a body with a part."""
        b = Builder(self.tmp, 5)
        b.part("h0", "kas50", h=0)
        b.outfit(1, [b.body("kas01", tpr=blob("t", 0xA00000))], ["none", "h0"])
        b.outfit(2, [b.body("kas02", tpr=blob("t", 0xA00001))], ["none", "h0"])
        report = self.build([b.save()])
        self.assertEqual(self.left(report), {
            "kas02": "body tpr kas02-ed.tpr is 0xA00001 bytes, over the split 0xA00000 (a head part takes the rest)"})

    def test_changed_source_after_plan_refused(self):
        """Q13b.2: a tpr or cat whose bytes no longer match the plan's recorded SHA-1 / size is refused by name before
        anything is written."""
        for what in ("tpr", "body cat", "part cat"):
            b = Builder(self.tmp, 5, what.replace(" ", "_"))
            b.part("h0", "kas50", h=0)
            body = b.body("kas01")
            b.outfit(1, [body], ["none", "h0"])
            plan = b.save()
            path = {"tpr": body["tpr"], "body cat": body["cat"], "part cat": plan["parts"][0]["cat"]}[what]
            data = bytearray(read(path))
            data[3] ^= 1                                  # same size, one byte: only the SHA-1 tells
            put(path, bytes(data))
            got = self.refused([plan])
            self.assertEqual(got, (path, "its sha1 %s or size %d is not the plan's (%s, %d): the cache or plan folder "
                                         "changed after planning" % (sha1(bytes(data)), len(data),
                                                                      sha1(bytes(data[:3]) + bytes([data[3] ^ 1]) +
                                                                           bytes(data[4:])), len(data))), what)
            self.assertFalse(os.path.exists(self.out), what)
        put(path, bytes(data) + b"x")                     # a size change on the last one
        self.assertEqual(self.refused([plan])[1].split(" is not ")[0],
                         "its sha1 %s or size %d" % (sha1(bytes(data) + b"x"), len(data) + 1))

    def test_checks_after_parse(self):
        """Q13b.5 (B3): outfit refusals in the game's order with the C++ texts (the outfit leaves, the build goes on);
        plan defects refused by name before out_dir exists."""
        b = Builder(self.tmp, 5)
        b.part("h0", "kas50", h=0, tpr=blob("p", 15))                 # a part file under 16 bytes
        same = dict(tpr=blob("tpr same"), cat=blob("cat same"), roles={"surface": blob("surface same")})
        b.outfit(1, [b.body("kas01", **same)])
        b.outfit(2, [b.body("kas02", **same)])                        # equal in every byte the identity hashes
        b.outfit(3, [b.body("kas03", tpr=same["tpr"], cat=same["cat"], roles={"surface": blob("surface other")})])
        b.outfit(4, [b.body("kas04", tpr=blob("t", 15))])
        b.outfit(5, [b.body("kas05", cat=bytes([0x77]) * 16)])
        b.outfit(6, [b.body("kas06", cat=bytes([0x77]) * 15 + b"x")])   # 16 bytes, not all 0x77: kept
        b.outfit(7, [b.body("kas07")], ["none", "h0"])                # uses the short part: leaves
        b.outfit(8, [b.body("kas08", tpr=blob("t", 15), cat=bytes([0x77]) * 16)])   # the first failure names it
        b22, b23 = Builder(self.tmp, 22), Builder(self.tmp, 23)
        b22.outfit(1, [b22.body("tra01", cat=bytes([0x77]) * 16)])
        b23.outfit(1, [b23.body("tra02")])
        report = self.build([b.save(), b22.save(), b23.save()])
        self.assertEqual(self.left(report), {
            "kas02": "the same costume as kas01",
            "kas04": "kas04-ed.tpr is shorter than 16 bytes",
            "kas05": "kas05-body.cat is an empty slot's bytes",
            "kas07": "kas50-ed.tpr is shorter than 16 bytes",
            "kas08": "kas08-ed.tpr is shorter than 16 bytes",
            "tra01": "character 22 takes no costumes",
            "tra02": "character 23 takes no costumes"})
        self.assertEqual(self.labels(), ["kas01", "kas03", "kas06"])
        self.assertEqual([p.id for p in self.parsed().parts], ["h0"])   # the part line stays (the plans' parts)
        # plan defects: each refused by name, nothing written
        cases = []
        d = Builder(self.tmp, 8, "eyes_on_part")
        d.part("g1", "leo03", role="glasses", eyes=d.eyes())
        d.outfit(1, [d.body("leo00")], ["none", "g1"])
        cases.append((d, "part g1: its package carries an eyes role (deferred M4 of Task 12b)"))
        d = Builder(self.tmp, 5, "chains")
        d.outfit(1, [d.body("kas01", roles={"surface": blob("s"), "chains": blob("c"), "head-chains": blob("h")})])
        cases.append((d, "package %s has both chains and head-chains (they are exclusive, doa2u_runtime.h)"
                      % d.convs[("kas01", "editor")]))
        d = Builder(self.tmp, 5, "role")
        d.outfit(1, [d.body("kas01", roles={"surface": blob("s"), "wings": blob("w")})])
        cases.append((d, "package %s role 'wings' is not one of %s" % (d.convs[("kas01", "editor")],
                                                                       ", ".join(manifest2.ROLES))))
        d = Builder(self.tmp, 5, "nosurface")
        d.outfit(1, [d.body("kas01", roles={"grids": blob("g")})])
        cases.append((d, "package %s has no surface file" % d.convs[("kas01", "editor")]))
        d = Builder(self.tmp, 5, "shortrole")
        d.outfit(1, [d.body("kas01", roles={"surface": b"surface"})])
        cases.append((d, "kas01-ed-surface.bin is shorter than 16 bytes (role file)"))
        d = Builder(self.tmp, 6, "shorteyes")
        d.outfit(1, [d.body("gen01", eyes=d.eyes(b"D2EYE1"))])
        cases.append((d, "gen-eyes.bin is shorter than 16 bytes (role file)"))
        d = Builder(self.tmp, 5, "prefix")
        d.outfit(1, [d.body("kas01")])
        d.outfit(2, [d.body("ayn01")])
        cases.append((d, "character 5's assets have more than one prefix: ayn, kas"))
        for d, why in cases:
            shutil.rmtree(self.out, True)
            self.assertEqual(self.refused([d.save()]), (d.path(), why))
            self.assertFalse(os.path.exists(self.out), why)
        d = Builder(self.tmp, 5, "badref")
        d.outfit(1, [d.body("kas01")], ["none", "h7"])
        self.assertEqual(self.refused([d.save()]), (d.path(), "outfit kas01 names part 'h7', which the plan does not hold"))
        d = Builder(self.tmp, 5, "twonames")   # one source path given to two assets
        b1 = d.body("kas01")
        b2 = dict(d.body("kas02"), tpr=b1["tpr"], tpr_sha1=b1["tpr_sha1"], tpr_size=b1["tpr_size"])
        d.outfit(1, [b1])
        d.outfit(2, [b2])
        self.assertEqual(self.refused([d.save()]), (d.path(), "%s would get two library names: kas01-ed.tpr and "
                                                              "kas02-ed.tpr" % b1["tpr"]))
        d = Builder(self.tmp, 5, "unsafe")
        d.outfit(1, [d.body(".kas01")])
        self.assertEqual(self.refused([d.save()]), (d.path(), "library name '.kas01-ed.tpr' is not a safe file name"))
        # a package whose tpr no body or part names (plan_character's `body default` fallback leaves one): not written,
        # named in the report (Format2::Finish would refuse it, src/doa4_library.cpp:205-213)
        d = Builder(self.tmp, 5, "orphan")
        d.outfit(1, [d.body("kas01")])
        d.conversion("kas99", "editor")
        report = self.build([d.save()])
        self.assertEqual(report["packages_not_written"], [d.convs[("kas99", "editor")]])
        self.assertNotIn(b"kas99", self.manifest())
        self.assertEqual(report["packages"], 1)
        shutil.rmtree(self.out)
        d = Builder(self.tmp, 5, "missing")
        d.outfit(1, [d.body("kas01")])
        plan = d.save()
        os.remove(plan["outfits"][0]["bodies"][0]["cat"])
        self.assertEqual(self.refused([plan]), (plan["outfits"][0]["bodies"][0]["cat"],
                                                "missing (named by %s)" % d.path()))
        self.assertFalse(os.path.exists(self.out))

    def test_manifest_cap_refuses_the_whole_build(self):
        """Q13b.5: the written manifest's size goes through manifest2.check_cap; a refusal fails the whole build (a
        spy on the real function's input; 13a pins its 1 MiB edge)."""
        b = Builder(self.tmp, 5)
        b.outfit(1, [b.body("kas01")])
        plan = b.save()
        seen = []

        def cap(size):
            seen.append(size)
            return "manifest.txt is over 1 MiB"
        with mock.patch.object(library.manifest2, "check_cap", cap):
            self.assertEqual(self.refused([plan]), (self.out, "manifest.txt is over 1 MiB"))
        self.assertFalse(os.path.exists(os.path.join(self.out, "manifest.txt")))
        shutil.rmtree(self.out)
        self.build([plan])
        self.assertEqual(seen, [len(self.manifest())])

    def test_check_fails_on_broken_writer(self):
        """Q13b.6 (B2): each control goes through a named seam and is caught at its own stage; out_dir stays."""
        def fixture():
            b = Builder(self.tmp, 5, "w")
            b.part("h0", "kas50", h=0)
            b.part("h1", "kas51", h=1)      # a part no outfit uses (its line, files and package are still written)
            b.outfit(1, [b.body("kas01")], ["none", "h0"])
            b.outfit(2, [b.body("kas02")], ["none", "h0"])
            return b.save()
        plan = fixture()
        report = self.build([plan])                                # positive control: the unbroken build passes
        self.assertEqual(report["check"]["result"], "ok")
        real = library._lines

        def run(stage, **patches):
            shutil.rmtree(self.out, True)
            with mock.patch.multiple(library, **patches):
                with self.assertRaises(ImportRefused) as cm:
                    library.build([plan], self.out)
            self.assertEqual(cm.exception.path, self.out)
            self.assertTrue(cm.exception.reason.startswith(stage), cm.exception.reason)
            self.assertTrue(os.path.isfile(os.path.join(self.out, "manifest.txt")), stage)  # left as it is
            return cm.exception.reason

        def drop_file(*a, **k):
            return [ln for ln in real(*a, **k) if not ln.startswith("file kas01-ed.tpr ")]
        self.assertRegex(run("check (a) parse: ", _lines=drop_file),
                         r"\Acheck \(a\) parse: line \d+: file 'kas01-ed\.tpr' has no file line\Z")

        def other_cat(*a, **k):
            return [ln.replace("body kas01-ed.tpr kas01-body.cat", "body kas01-ed.tpr kas02-body.cat")
                    for ln in real(*a, **k)]
        self.assertTrue(run("check (b) plan: ", _lines=other_cat).startswith("check (b) plan: outfit kas01"))

        def omit(plans, layout, reread, left_out):
            return real(plans, layout, reread, set(left_out) | {(5, "kas02")})
        self.assertEqual(run("check (b) plan: ", _lines=omit), "check (b) plan: 1 outfits written, the plans keep 2")

        def other_row(*a, **k):   # (v) a part line with another row name (the parse accepts)
            return [ln.replace(" HAIR_DOWN", " LOW_PONYTAIL") if ln.startswith("part ") else ln for ln in real(*a, **k)]
        self.assertEqual(run("check (b) plan: ", _lines=other_row), "check (b) plan: part 5 h0 is not the plan's")

        def extra_file(*a, **k):  # (vi) one more file line that nothing uses (the parse accepts it, render counts none)
            lines = real(*a, **k)
            return lines[:1] + ["file kas01-ed-surface.bin.bak %d %s" % (40, "0" * 40)] + lines[1:]
        self.assertEqual(run("check (b) plan: ", _lines=extra_file),
                         "check (b) plan: the parse uses 12 files, 13 file lines were written")

        def drop_part(*a, **k):   # (vii) the unused part's line, package and files left out (the parse accepts)
            return [ln for ln in real(*a, **k) if "kas51" not in ln]
        self.assertEqual(run("check (b) plan: ", _lines=drop_part), "check (b) plan: 1 parts written, the plans hold 2")

        def flip_after(out_dir):
            path = os.path.join(out_dir, "kas02-ed.tpr")
            data = bytearray(read(path))
            data[0] ^= 1
            put(path, bytes(data))
        self.assertTrue(run("check (c) re-read: ", _after_manifest=flip_after).startswith(
            "check (c) re-read: kas02-ed.tpr is "))
        # the Q13b.2 control: one byte flipped between the copy and its re-read
        write = library._write_copy

        def flip_copy(path, data):
            if os.path.basename(path) == "kas01-body.cat":
                data = bytes([data[0] ^ 1]) + data[1:]
            write(path, data)
        shutil.rmtree(self.out, True)
        with mock.patch.object(library, "_write_copy", flip_copy):
            with self.assertRaises(ImportRefused) as cm:
                library.build([plan], self.out)
        dest = os.path.join(self.out, "kas01-body.cat")
        self.assertEqual((cm.exception.path, cm.exception.reason),
                         (dest, "the copy of %s reads back other bytes" % plan["outfits"][0]["bodies"][0]["cat"]))
        self.assertFalse(os.path.exists(os.path.join(self.out, "manifest.txt")))

    def test_left_out_outfit_takes_its_exclusive_files(self):
        """B2: an outfit left out takes every package and file no kept body, part or outfit uses (Finish refuses an
        orphan package); a file a kept outfit still uses stays."""
        b = Builder(self.tmp, 5)
        b.part("h0", "kas50", h=0)
        b.outfit(1, [b.body("kas01")], ["none", "h0"])
        b.outfit(2, [b.body("kas02", tpr=blob("t", 101))], ["none", "h0"])   # left out by the split
        report = self.build([b.save()], splits=SMALL_SPLITS, limits=SMALL)
        self.assertEqual(list(self.left(report)), ["kas02"])
        self.assertEqual(sorted(os.listdir(self.out)),
                         ["kas01-body.cat", "kas01-ed-surface.bin", "kas01-ed.tpr", "kas50-ed-surface.bin",
                          "kas50-ed.tpr", "kas50-part-h0.cat", "manifest.txt"])
        self.assertNotIn(b"kas02", self.manifest())
        self.assertEqual(report["packages"], 2)

    def test_existing_out_dir_refused(self):
        """Q13b.1 / N4: out_dir must not exist; a folder already there is refused by name and left untouched."""
        b = Builder(self.tmp, 5)
        b.outfit(1, [b.body("kas01")])
        sentinel = put(os.path.join(self.out, "keep.txt"), b"theirs")
        self.assertEqual(self.refused([b.save()]), (self.out, "already exists (build makes it)"))
        self.assertEqual(os.listdir(self.out), ["keep.txt"])
        self.assertEqual(read(sentinel), b"theirs")


if __name__ == "__main__":
    unittest.main(verbosity=2)
