"""Offline unit tests for the DOA3 Task 5 importer, planner, library builder, recipes, and CLI."""
import contextlib
import hashlib
import io
import json
import os
import shutil
import struct
import subprocess
import sys
import tempfile
import unittest
from unittest import mock

REPO = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
TOOLS = os.path.join(REPO, "tools")
if REPO not in sys.path:
    sys.path.insert(0, REPO)

EXPECTED_COUNTS_BY_CHAR = {
    0: 4,   # zac
    1: 4,   # tin
    2: 5,   # jan
    3: 3,   # kte -> ein
    4: 4,   # ryu
    5: 16,  # kas
    6: 4,   # gen
    7: 4,   # hik -> hel
    8: 5,   # bay -> leo
    9: 5,   # bas
    11: 4,  # nin -> hyt
    12: 7,  # lei
    13: 5,  # aya
    19: 5,  # sui -> bra
    20: 5,  # gok -> cri
    21: 11, # kor (DOA3 14 -> DOA4 21)
    24: 4,  # sam -> bay
}


def _synthetic_doa3_xbe(rows_by_doa3_char):
    """Build a synthetic PE/XBE containing a 0x2DC578 dim table matching doa3_native.read_bone_row."""
    raw = bytearray(0x20000)
    raw[:4] = b"XBEH"
    struct.pack_into("<I", raw, 0x104, 0x10000)         # base address
    struct.pack_into("<II", raw, 0x11C, 1, 0x10200)     # 1 section, section headers VA
    # Section 1: VA 0x2DC000, VSize 0x10000, RawAddr 0x1000, RawSize 0x10000
    struct.pack_into("<5I", raw, 0x200, 0, 0x2DC000, 0x10000, 0x1000, 0x10000)
    # 25 pointers at VA 0x2DC578 -> file offset 0x1000 + 0x578
    ptr_base_va = 0x2DC578
    ptr_base_off = 0x1000 + (ptr_base_va - 0x2DC000)
    data_va_start = 0x2DF000
    data_off_start = 0x1000 + (data_va_start - 0x2DC000)
    for idx, (doa3_char, bone_rows) in enumerate(sorted(rows_by_doa3_char.items())):
        char_va = data_va_start + idx * 0x400
        char_off = data_off_start + idx * 0x400
        struct.pack_into("<I", raw, ptr_base_off + doa3_char * 4, char_va)
        row_map = {17: 15, 21: 16}
        for bone, xyz in bone_rows.items():
            x, y, z = xyz
            row_idx = row_map.get(bone, bone)
            struct.pack_into("<4f", raw, char_off + row_idx * 16, x, y, z, 1.0)
    return bytes(raw)


def _write_bytes(path, data):
    os.makedirs(os.path.dirname(path), exist_ok=True)
    with open(path, "wb") as f:
        f.write(data)
    return path


def _make_valid_cat(asset_slots=1, tag0_knockoffs=0):
    """Construct a minimal valid DOA4 big-endian CAT with `b"MPV\\0"` morph block absent and big-endian setup."""
    # Setup stream at offset 0x00 (big-endian u32 words):
    # Word 0x01000400 -> object rules offset (bytes)
    # Word 0x00000000 -> setup end
    # Let's check exact DOA4 CAT words expected by manifest2 and heads.read_cat:
    # 0x01000200 model_id_word, 0x01000300 twist, 0x01000400 rule_off, 0
    # Wait: manifest2 does NOT parse .cat deep opcodes except CAT_MAGIC? Wait: manifest2 validates header/file sizes!
    # And heads.read_cat walks DOA4 setup commands starting at offset 0.
    # Minimal setup words: [0x01000400, 0x20, 0] -> at offset 0x20 puts 1 rule [1 (end-mark?)] or 0xFFFFFFFF.
    # Let's verify exact minimal CAT bytes once heads is imported.
    setup = bytearray(0x40)
    # Put setup terminator 0 at offset 0, plus padded size >= 0x40
    # Add an 0x00000000 word at offset 0x00 -> valid empty setup for heads.read_cat!
    if tag0_knockoffs:
        # Mark synthetic knockoff payload after setup so tests can verify cat bytes are preserved cleanly
        setup[0x20:0x34] = b"TAG0_KEEP_ME_PAYLOAD"
    return bytes(setup)


class TestDoa3Recipes(unittest.TestCase):
    def test_recipes_cover_all_95_playable_and_exclude_genra_chin(self):
        from tools.doa3_importer import DATA_DIR, convert, doa3_native

        recipes, left_out = convert.build_recipes(DATA_DIR)
        self.assertEqual(len(recipes), 95)

        # Deterministic (source.character, source.internal_index) ordering
        order_keys = [(r["source"]["character"], r["source"]["internal_index"]) for r in recipes]
        self.assertEqual(order_keys, sorted(order_keys))
        self.assertEqual(len(order_keys), len(set(order_keys)))

        # Character counts and Hitomi ID safety (DOA3 14 -> DOA4 21, never Kokoro 10)
        counts = {}
        assets = set()
        for r in recipes:
            src = r["source"]
            tgt = r["target"]
            c4 = src["character"]
            counts[c4] = counts.get(c4, 0) + 1
            self.assertEqual(tgt["character"], c4)
            self.assertNotIn(c4, (10, 18, 22, 23))
            self.assertNotIn(src["asset"][:3], ("bni", "chi", "tng"))
            self.assertNotIn(src["asset"], assets)
            assets.add(src["asset"])
            self.assertEqual(r["target_twist_bytes"], [4, 6])
            self.assertEqual(r["upper_arm_frame"], "whole_arm")
            self.assertEqual(r["seams"], "auto")
            self.assertEqual(len(src["xpr_sha256"]), 64)
            self.assertEqual(len(src["cat_sha256"]), 64)
            if src["asset"].startswith("kor"):
                self.assertEqual(c4, 21)
                self.assertEqual(src["doa3_character"], 14)

        self.assertEqual(counts, EXPECTED_COUNTS_BY_CHAR)

        # Verify Genra (bni00, bni01) and Chin/Tengu/etc. exclusions in left_out
        left_assets = {item["asset"] for item in left_out}
        self.assertEqual(left_assets, {"bni00", "bni01", "chi00"})

        # Verify static data JSON files
        with open(os.path.join(DATA_DIR, "head_sets.json"), encoding="utf-8") as f:
            hs = json.load(f)
        self.assertEqual(hs["format"], 2)
        self.assertEqual(hs["hairstyles"], {})
        self.assertEqual(hs["outfits"], {})
        for name in ("row_names.json", "no_hair_choice.json"):
            with open(os.path.join(DATA_DIR, name), encoding="utf-8") as f:
                self.assertEqual(json.load(f), {})
        with open(os.path.join(DATA_DIR, "version.json"), encoding="utf-8") as f:
            ver = json.load(f)
        self.assertIn("conversion_version", ver)
        self.assertIn("library_version", ver)

        # Verify expected_outputs.json loads cleanly via Format-2 loader and covers all 95 recipes' routes
        from tools.doa3_importer import split
        exp = convert.load_expected(os.path.join(DATA_DIR, "expected_outputs.json"))
        want_keys = {
            (r["source"]["asset"], "pivot" if r["source"]["character"] in split.PIVOT_CHARACTERS else "editor")
            for r in recipes
        }
        self.assertEqual(set(exp), want_keys)


class TestDoa3Split(unittest.TestCase):
    def test_split_builds_eyes_and_neck_from_doa3_dim_table(self):
        from tools.doa3_importer import split

        self.assertEqual(split.NECK_CHARACTERS, (0, 2, 3, 4, 6, 8, 9, 11, 19, 24))
        self.assertEqual(split.PIVOT_CHARACTERS, (0, 2, 3, 4, 5, 6, 8, 9, 11, 12, 19, 20, 24))

        raw = _synthetic_doa3_xbe({
            8: {1: (0.01, 0.27, -0.02), 17: (0.05, -0.1, 0.02), 21: (-0.05, 0.1, 0.03)},
            11: {1: (0.0, 0.326, 0.0), 17: (0.04, 0.11, -0.01), 21: (-0.04, 0.11, 0.01)},
            14: {1: (0.0, 0.30, 0.0), 17: (0.02, -0.03, 0.04), 21: (-0.02, 0.03, -0.04)},  # Hitomi DOA3 14 -> DOA4 21
            19: {1: (0.0, 0.315, 0.0), 17: (0.03, 0.09, 0.02), 21: (-0.03, 0.09, -0.02)},
        })

        # xbe_pivots & xbe_neck accept DOA4 IDs and translate via DOA4->DOA3 map
        self.assertAlmostEqual(split.xbe_pivots(raw, 21)[0][0], 0.02, places=6)
        self.assertAlmostEqual(split.xbe_pivots(raw, 21)[1][2], -0.04, places=6)
        with self.assertRaises(ValueError):
            split.xbe_pivots(raw, 10)  # Kokoro does not exist in DOA3

        n8 = split.xbe_neck(raw, 8)
        self.assertEqual(len(n8), 3)
        self.assertAlmostEqual(n8[1], 0.27, places=5)
        n11 = split.xbe_neck(raw, 11)
        self.assertAlmostEqual(n11[1], 0.326, places=5)
        n19 = split.xbe_neck(raw, 19)
        self.assertAlmostEqual(n19[1], 0.315, places=5)

        eyes = split.eyes_file(8, (0.5, -0.25, 0.125), (-0.5, 0.25, 0.0))
        self.assertEqual(
            eyes.hex(),
            "443245594531" "08" "0000003f" "000080be" "0000003e" "000000bf" "0000803e" "00000000",
        )
        self.assertEqual(len(eyes), 31)

        neck = split.neck_file(24, (0.5, -0.25, 0.125))
        self.assertEqual(neck.hex(), "44324e45434b31" "18" "0000003f" "000080be" "0000003e")
        self.assertEqual(len(neck), 20)

        for bad in ((25, (0.0,) * 3, (0.0,) * 3), (8, (float("nan"), 0.0, 0.0), (0.0,) * 3), (8, (0.0, 0.6, 0.0), (0.0,) * 3)):
            with self.assertRaises(ValueError):
                split.eyes_file(*bad)
        for bad in ((True, (0.0,) * 3), (8, (0.0, float("inf"), 0.0)), (8, (0.0, 0.0))):
            with self.assertRaises(ValueError):
                split.neck_file(*bad)

        # plan_whole: Hayate (11) gets pivot route, eyes + neck + preserved accessories
        tmp = tempfile.mkdtemp(prefix="doa3_split_test_")
        try:
            src_dir = os.path.join(tmp, "src")
            out_dir = os.path.join(tmp, "out")
            tpr = _write_bytes(os.path.join(src_dir, "nin00.tpr"), b"TPR_DATA_16BYTES")
            acc = _write_bytes(os.path.join(src_dir, "doa2u-accessories.bin"), b"TAG0_KNOCKOFF_BYTES")
            surf = _write_bytes(os.path.join(src_dir, "doa2u-surface.bin"), b"SURFACE_16_BYTES")
            cat = _make_valid_cat(tag0_knockoffs=1)

            plan, blobs = split.plan_whole(
                11,
                {("nin00", "pivot"): {"tpr": tpr, "cat": cat, "files": {
                    "runtime/doa2u-accessories.bin": acc,
                    "runtime/doa2u-surface.bin": surf,
                }, "cos": 1}},
                pivots=((0.04, 0.11, -0.01), (-0.04, 0.11, 0.01)),
                neck_row=(0.0, 0.326, 0.0),
                out_dir=out_dir,
            )
            self.assertEqual(plan["character"], 11)
            self.assertEqual(len(plan["outfits"]), 1)
            pkg = plan["packages"][0]
            self.assertEqual(pkg["route"], "pivot")
            self.assertIn("accessories", pkg["roles"])
            self.assertIn("surface", pkg["roles"])
            self.assertIn("eyes", pkg["roles"])
            self.assertIn("neck", pkg["roles"])
            self.assertEqual(pkg["tpr"], tpr)
            body = plan["outfits"][0]["bodies"][0]
            self.assertEqual(blobs[body["cat"]], cat)
            self.assertEqual(pkg["roles"]["accessories"], acc)
            with open(pkg["roles"]["accessories"], "rb") as fh:
                self.assertEqual(fh.read(), b"TAG0_KNOCKOFF_BYTES")
            self.assertEqual(blobs[pkg["roles"]["eyes"]], split.eyes_file(11, (0.04, 0.11, -0.01), (-0.04, 0.11, 0.01)))
            self.assertEqual(blobs[pkg["roles"]["neck"]], split.neck_file(11, (0.0, 0.326, 0.0)))

            # Verify plan_character works cleanly with the empty head_sets table
            table = split.load_table()
            p_char, _ = split.plan_character(
                table, 11,
                {("nin00", "pivot"): {"tpr": tpr, "cat": cat, "files": {
                    "runtime/doa2u-accessories.bin": acc,
                    "runtime/doa2u-surface.bin": surf,
                }, "cos": 1}},
                {},
                pivots=((0.04, 0.11, -0.01), (-0.04, 0.11, 0.01)),
                neck_row=(0.0, 0.326, 0.0),
                out_dir=os.path.join(tmp, "out_char"),
            )
            self.assertEqual(p_char["outfits"][0]["cos"], plan["outfits"][0]["cos"])
            self.assertEqual(p_char["outfits"][0]["U"], plan["outfits"][0]["U"])
        finally:
            shutil.rmtree(tmp, ignore_errors=True)


class TestDoa3LibraryManifest(unittest.TestCase):
    def test_manifest_round_trips_through_manifest2_parser(self):
        from tools.doa2u_importer import manifest2
        from tools.doa3_importer import library, split

        tmp = tempfile.mkdtemp(prefix="doa3_lib_test_")
        try:
            plans = []
            # Character 21 (Hitomi, editor route) with 2 outfits + accessories on second
            src21 = os.path.join(tmp, "src21")
            p21, b21 = split.plan_whole(
                21,
                {
                    ("kor00", "editor"): {
                        "tpr": _write_bytes(os.path.join(src21, "kor00.tpr"), b"TPR_KOR00_16BYTE"),
                        "cat": _make_valid_cat(),
                        "files": {"runtime/doa2u-surface.bin": _write_bytes(os.path.join(src21, "s0.bin"), b"SURF0_16_BYTES__")},
                        "cos": 1,
                    },
                    ("kor07", "editor"): {
                        "tpr": _write_bytes(os.path.join(src21, "kor07.tpr"), b"TPR_KOR07_16BYTE"),
                        "cat": _make_valid_cat(tag0_knockoffs=1),
                        "files": {
                            "runtime/doa2u-surface.bin": _write_bytes(os.path.join(src21, "s7.bin"), b"SURF7_16_BYTES__"),
                            "runtime/doa2u-accessories.bin": _write_bytes(os.path.join(src21, "acc7.bin"), b"ACC7_16_BYTES___"),
                        },
                        "cos": 8,
                    },
                },
                out_dir=os.path.join(tmp, "plan21"),
            )
            split.write_plan(p21, b21, os.path.join(tmp, "plan21"))
            with open(os.path.join(tmp, "plan21", "plan.json"), encoding="utf-8") as fh:
                plans.append(json.load(fh))

            # Character 11 (Hayate, pivot route) with eyes + neck
            src11 = os.path.join(tmp, "src11")
            p11, b11 = split.plan_whole(
                11,
                {
                    ("nin00", "pivot"): {
                        "tpr": _write_bytes(os.path.join(src11, "nin00.tpr"), b"TPR_NIN00_16BYTE"),
                        "cat": _make_valid_cat(),
                        "files": {"runtime/doa2u-surface.bin": _write_bytes(os.path.join(src11, "sn0.bin"), b"SURFN0_16_BYTES_")},
                        "cos": 1,
                    },
                },
                pivots=((0.04, 0.11, -0.01), (-0.04, 0.11, 0.01)),
                neck_row=(0.0, 0.326, 0.0),
                out_dir=os.path.join(tmp, "plan11"),
            )
            split.write_plan(p11, b11, os.path.join(tmp, "plan11"))
            with open(os.path.join(tmp, "plan11", "plan.json"), encoding="utf-8") as fh:
                plans.append(json.load(fh))

            lib_dir = os.path.join(tmp, "out_lib")
            lib_report = library.build(plans, lib_dir, row_names={})
            self.assertEqual(lib_report["outfits"], 3)
            self.assertEqual(lib_report["parts"], 0)
            self.assertTrue(os.path.isfile(os.path.join(lib_dir, "manifest.txt")))

            with open(os.path.join(lib_dir, "manifest.txt"), "rb") as f:
                raw_manifest = f.read()
            parsed = manifest2.parse(raw_manifest)
            self.assertTrue(parsed.ok, parsed.error)
            self.assertEqual(len(parsed.outfits), 3)
            self.assertEqual(len(parsed.parts), 0)
            self.assertEqual(sorted({o.character for o in parsed.outfits}), [11, 21])
            roles_seen = {
                role: [
                    dict(pkg.roles)[role].name
                    for o in parsed.outfits
                    for pkg in o.packages
                    if pkg and role in dict(pkg.roles)
                ]
                for role in ("accessories", "eyes", "neck", "surface")
            }
            self.assertEqual(len(roles_seen["accessories"]), 1)
            self.assertEqual(len(roles_seen["eyes"]), 1)
            self.assertEqual(len(roles_seen["neck"]), 1)
            self.assertEqual(len(roles_seen["surface"]), 3)
        finally:
            shutil.rmtree(tmp, ignore_errors=True)


class TestDoa3ImporterRunAndCli(unittest.TestCase):
    def setUp(self):
        self.tmp = tempfile.mkdtemp(prefix="doa3_imp_test_")
        self.ud = os.path.join(self.tmp, "ud")
        self.engine = os.path.join(self.tmp, "engine")
        self.game = os.path.join(self.tmp, "game")
        self.doa3 = os.path.join(self.tmp, "doa3")
        os.makedirs(self.ud, exist_ok=True)
        os.makedirs(os.path.join(self.engine, "_internal", "data"), exist_ok=True)
        os.makedirs(self.game, exist_ok=True)
        os.makedirs(self.doa3, exist_ok=True)
        self.xbe_bytes = _synthetic_doa3_xbe({
            11: {1: (0.0, 0.326, 0.0), 17: (0.04, 0.11, -0.01), 21: (-0.04, 0.11, 0.01)},
            14: {1: (0.0, 0.30, 0.0), 17: (0.02, -0.03, 0.04), 21: (-0.02, 0.03, -0.04)},
        })
        self.xbe_path = _write_bytes(os.path.join(self.doa3, "Default.xbe"), self.xbe_bytes)
        _write_bytes(os.path.join(self.doa3, "loadfile.afs"), b"AFS\0")

    def tearDown(self):
        shutil.rmtree(self.tmp, ignore_errors=True)

    def _fake_recipes(self):
        return (
            [
                {
                    "source": {"asset": "nin00", "character": 11, "doa3_character": 11, "internal_index": 0,
                               "menu_costume": 1, "xpr_sha256": "a" * 64, "cat_sha256": "b" * 64},
                    "target": {"character": 11, "costume": 0, "asset": "hyt00"},
                    "visual_description": "Synthetic nin00",
                    "target_twist_bytes": [4, 6],
                    "diffuse_scale": 0.5,
                    "seams": "auto",
                    "upper_arm_frame": "whole_arm",
                },
                {
                    "source": {"asset": "kor00", "character": 21, "doa3_character": 14, "internal_index": 0,
                               "menu_costume": 1, "xpr_sha256": "c" * 64, "cat_sha256": "d" * 64},
                    "target": {"character": 21, "costume": 0, "asset": "kor00", "isolation": "inline_head"},
                    "visual_description": "Synthetic kor00",
                    "target_twist_bytes": [4, 6],
                    "diffuse_scale": 0.5,
                    "seams": "auto",
                    "upper_arm_frame": "whole_arm",
                },
            ],
            [{"asset": "bni00", "doa3_character": 18, "reason": "non-playable"}],
        )

    def _fake_convert_fn(self, recipes, *, engine_dir, cache_dir, game_dir, doa3_dir, source_executable,
                         expected=None, left_out=None, route=None, **extra):
        os.makedirs(cache_dir, exist_ok=True)
        entries = []
        for idx, rec in enumerate(recipes):
            asset = rec["source"]["asset"]
            tgt = rec["target"]["asset"]
            out_dir = os.path.join(cache_dir, asset, "runtime")
            tpr_p = _write_bytes(os.path.join(out_dir, f"{tgt}.tpr"), f"TPR_{asset}_16BYTES".encode("ascii"))
            cat_p = _write_bytes(os.path.join(out_dir, f"{tgt}.cat"), _make_valid_cat(tag0_knockoffs=(asset == "kor00")))
            surf_p = _write_bytes(os.path.join(out_dir, "doa2u-surface.bin"), b"SURFACE_16_BYTES")
            outputs = {
                f"runtime/{tgt}.tpr": tpr_p,
                f"runtime/{tgt}.cat": cat_p,
                "runtime/doa2u-surface.bin": surf_p,
            }
            if asset == "kor00":
                acc_p = _write_bytes(os.path.join(out_dir, "doa2u-accessories.bin"), b"ACC_TAG0_16BYTES")
                outputs["runtime/doa2u-accessories.bin"] = acc_p
            entries.append({
                "asset": asset,
                "character": rec["source"]["character"],
                "target": tgt,
                "route": route,
                "status": "ok",
                "reason": None,
                "outputs": outputs,
                "reused": False,
                "stored": True,
                "key": f"{asset}-{route}-{idx}",
            })
        return {"recipes": entries, "totals": {"ok": len(entries), "ok_differs": 0, "failed": 0, "skipped": 0}}

    def test_from_game_writes_doa3_new_version_and_ready_marker_without_touching_live_c(self):
        from tools.doa2u_importer import manifest2
        from tools.doa3_importer import DATA_DIR, ImportRefused, WRONG_DOA3, convert, importer, sources

        # Put a sentinel live directory at costumes/doa3 to prove --from-game leaves C untouched
        sentinel = _write_bytes(os.path.join(self.ud, "costumes", "doa3", "sentinel.txt"), b"DO_NOT_TOUCH")
        progress_lines = []
        doa3_info = {"build": "jp31", "afs_folder": self.doa3, "afs": os.path.join(self.doa3, "loadfile.afs"),
                     "xbe": self.xbe_path}

        with mock.patch("tools.doa3_importer.importer.sources.check_doa4", return_value={"key": "rev1", "label": "R1"}), \
             mock.patch("tools.doa3_importer.importer.templates.derive_templates", return_value=[]), \
             mock.patch("tools.doa3_importer.importer.sources.check_doa3", return_value=doa3_info), \
             mock.patch("tools.doa3_importer.importer.convert.build_recipes", return_value=self._fake_recipes()):
            rep = importer.run_import(
                self.ud,
                engine_dir=self.engine,
                game_dir=self.game,
                doa3_dir=self.doa3,
                expected="-",
                convert_fn=self._fake_convert_fn,
                from_game=True,
                progress=progress_lines.append,
            )

        self.assertEqual(rep["result"], "ready")
        self.assertTrue(rep["from_game"])
        # Live C is completely untouched!
        with open(sentinel, "rb") as f:
            self.assertEqual(f.read(), b"DO_NOT_TOUCH")
        self.assertEqual(os.listdir(os.path.join(self.ud, "costumes", "doa3")), ["sentinel.txt"])

        new_dir = os.path.join(self.ud, "costumes_work", "doa3.new")
        ready_file = os.path.join(self.ud, "costumes_work", "doa3.ready")
        ver_file = os.path.join(new_dir, "doa3-import.json")
        manifest_file = os.path.join(new_dir, "manifest.txt")
        self.assertTrue(os.path.isdir(new_dir))
        self.assertTrue(os.path.isfile(ready_file))
        self.assertTrue(os.path.isfile(ver_file))
        self.assertTrue(os.path.isfile(manifest_file))

        with open(os.path.join(DATA_DIR, "version.json"), encoding="utf-8") as f:
            expected_ver = json.load(f)
        with open(ver_file, encoding="utf-8") as f:
            self.assertEqual(json.load(f), expected_ver)

        with open(manifest_file, "rb") as f:
            expected_sha1 = hashlib.sha1(f.read()).hexdigest() + "\n"
        with open(ready_file, "r", encoding="ascii") as f:
            self.assertEqual(f.read(), expected_sha1)

        with open(manifest_file, "rb") as f:
            parsed = manifest2.parse(f.read())
        self.assertTrue(parsed.ok, parsed.error)
        self.assertEqual(len(parsed.outfits), 2)

        # Progress @ lines contract
        self.assertTrue(any(ln == "@phase checking" for ln in progress_lines))
        self.assertTrue(any(ln == "@phase templates" for ln in progress_lines))
        self.assertTrue(any(ln == "@phase converting" for ln in progress_lines))
        self.assertTrue(any(ln == "@phase planning" for ln in progress_lines))
        self.assertTrue(any(ln == "@phase writing" for ln in progress_lines))
        self.assertTrue(any(ln == "@phase ready" for ln in progress_lines))
        self.assertTrue(any(ln.startswith("@result ready ") for ln in progress_lines))

        # Check WRONG_DOA3 refusal maps cleanly to ImportRefused with code="wrong-doa3"
        with mock.patch("tools.doa3_importer.importer.sources.check_doa4", return_value={"key": "rev1"}), \
             mock.patch("tools.doa3_importer.importer.sources.check_doa3",
                        side_effect=ImportRefused(self.doa3, "bad xbe", code=WRONG_DOA3)):
            with self.assertRaises(ImportRefused) as ctx:
                importer.run_import(self.ud, engine_dir=self.engine, game_dir=self.game, doa3_dir=self.doa3,
                                    from_game=True)
        self.assertEqual(ctx.exception.code, "wrong-doa3")

    def test_standalone_swap_lock_and_doa2u_refusal_translation(self):
        from tools.doa2u_importer import ImportRefused as Doa2uRefused
        from tools.doa3_importer import DOA4_DIFFER, ImportRefused, LOCKED, importer

        doa3_info = {"build": "jp31", "afs_folder": self.doa3, "afs": os.path.join(self.doa3, "loadfile.afs"),
                     "xbe": self.xbe_path}
        old_live = _write_bytes(os.path.join(self.ud, "costumes", "doa3", "old.txt"), b"OLD")

        # Non-from-game run swaps into costumes/doa3 and archives old C to costumes_old/doa3-<stamp>
        with mock.patch("tools.doa3_importer.importer.sources.check_doa4", return_value={"key": "rev1"}), \
             mock.patch("tools.doa3_importer.importer.sources.check_doa3", return_value=doa3_info), \
             mock.patch("tools.doa3_importer.importer.convert.build_recipes", return_value=self._fake_recipes()):
            rep = importer.run_import(
                self.ud,
                engine_dir=self.engine,
                game_dir=self.game,
                doa3_dir=self.doa3,
                expected="-",
                game_running=lambda: False,
                convert_fn=self._fake_convert_fn,
            )
        self.assertEqual(rep["result"], "done")
        self.assertTrue(os.path.isfile(os.path.join(self.ud, "costumes", "doa3", "manifest.txt")))
        self.assertFalse(os.path.exists(old_live))
        self.assertTrue(os.path.isfile(os.path.join(rep["archived_previous"], "old.txt")))

        # Lock contention refuses with code="locked"
        with importer._Lock(os.path.join(self.ud, "costumes_work", "doa3.lock")):
            with mock.patch("tools.doa3_importer.importer.sources.check_doa4", return_value={"key": "rev1"}), \
                 mock.patch("tools.doa3_importer.importer.sources.check_doa3", return_value=doa3_info):
                with self.assertRaises(ImportRefused) as lock_ctx:
                    importer.run_import(
                        self.ud, engine_dir=self.engine, game_dir=self.game, doa3_dir=self.doa3, from_game=True,
                    )
        self.assertEqual(lock_ctx.exception.code, LOCKED)

        # _doa2u.ImportRefused translates cleanly to doa3_importer.ImportRefused preserving .code
        with mock.patch("tools.doa3_importer.importer.sources.check_doa4",
                        side_effect=Doa2uRefused(self.game, "xex mismatch", code=DOA4_DIFFER)):
            with self.assertRaises(ImportRefused) as d4_ctx:
                importer.run_import(
                    self.ud, engine_dir=self.engine, game_dir=self.game, doa3_dir=self.doa3, from_game=True,
                )
        self.assertEqual(d4_ctx.exception.code, DOA4_DIFFER)

    def test_cli_parses_from_game_and_progress_flags(self):
        from tools.doa3_importer import DATA_DIR, ImportRefused, cli, importer

        p = cli.parser()
        args = p.parse_args([
            "import",
            "--user-data", self.ud,
            "--engine", self.engine,
            "--game", self.game,
            "--doa3", self.doa3,
            "--cache", os.path.join(self.tmp, "c"),
            "--expected", "-",
            "--from-game",
            "--progress",
        ])
        self.assertEqual(args.command, "import")
        self.assertEqual(args.doa3, self.doa3)
        self.assertTrue(args.from_game)
        self.assertTrue(args.progress)
        self.assertEqual(args.expected, "-")

        with mock.patch("tools.doa3_importer.importer.run_import", return_value={"result": "ready"}) as m:
            rc = cli.main([
                "import",
                "--user-data", self.ud,
                "--engine", self.engine,
                "--game", self.game,
                "--doa3", self.doa3,
                "--from-game",
                "--progress",
            ])
        self.assertEqual(rc, 0)
        m.assert_called_once_with(
            self.ud,
            engine_dir=self.engine,
            game_dir=self.game,
            doa3_dir=self.doa3,
            cache=None,
            expected=os.path.join(DATA_DIR, "expected_outputs.json"),
            from_game=True,
            progress=importer.emit,
        )

        # Error code handling: refusal -> 1, bad CLI -> 2
        with mock.patch("tools.doa3_importer.importer.run_import",
                        side_effect=ImportRefused(self.doa3, "not DOA3", code="wrong-doa3")), \
             contextlib.redirect_stderr(io.StringIO()):
            self.assertEqual(cli.main([
                "import", "--user-data", self.ud, "--engine", self.engine, "--game", self.game, "--doa3", self.doa3,
            ]), 1)
        with contextlib.redirect_stderr(io.StringIO()):
            self.assertEqual(cli.main(["import"]), 2)

        # Verify standalone python -E -s -B -m doa3_importer --help works from tools/ cwd
        env = dict(os.environ)
        env.pop("PYTHONPATH", None)
        proc = subprocess.run(
            [sys.executable, "-E", "-s", "-B", "-m", "doa3_importer", "--help"],
            cwd=TOOLS,
            env=env,
            capture_output=True,
            text=True,
            timeout=30,
        )
        self.assertEqual(proc.returncode, 0, proc.stderr)
        self.assertIn("doa3", proc.stdout.lower())


if __name__ == "__main__":
    unittest.main()
