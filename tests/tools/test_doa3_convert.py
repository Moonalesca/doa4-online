"""Tests for DOA3 parallel conversion driver, reuse store, and worker AST/bridge shims.

Every unit test here is offline and synthetic; zero game bytes are committed or required
(with an optional engine.zip AST sanity check skipped automatically if engine.zip is absent).

Run: py -3 -I -B -Werror::ResourceWarning tests/tools/test_doa3_convert.py -v
"""
import hashlib
import json
import os
import shutil
import struct
import sys
import tempfile
import textwrap
import types
from types import SimpleNamespace
import unittest
import zipfile

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
if ROOT not in sys.path:
    sys.path.insert(0, ROOT)


def _sha256_bytes(data):
    return hashlib.sha256(data).hexdigest()


def _build_minimal_afs(count=1174):
    """Build a valid empty synthetic AFS archive header with `count` entries."""
    head = 8 + 8 * count
    if count == 0:
        return b"AFS\0" + struct.pack("<I", 0)
    pos = (head + 0x7FF) & ~0x7FF
    out = bytearray(b"AFS\0" + struct.pack("<I", count))
    for _ in range(count):
        out += struct.pack("<II", pos, 0)
    out.extend(bytes(pos - len(out)))
    return bytes(out)


def _build_synthetic_dim_xbe():
    """Build a minimal synthetic XBEH binary covering `jp31` `dim_table_va` for all 17 DOA4 fighters."""
    from tools.doa3_importer import doa3_native

    profile = doa3_native.BUILD_PROFILES["jp31"]
    base = profile["image_base"]
    sec_va = profile["dim_table_va"]
    char_slots = profile["char_slots"]
    rows_per_char = 17
    hdr_end = 0x200
    ptr_tbl_size = char_slots * 4
    # Lay out 17*16-byte row blocks right after the pointer table inside the same section.
    sec_raw = bytearray(ptr_tbl_size + char_slots * rows_per_char * 16)
    expected_rows = {}
    for doa3_char, doa4_char in doa3_native.DOA3_TO_DOA4_CHAR.items():
        blk_rel = ptr_tbl_size + doa3_char * rows_per_char * 16
        struct.pack_into("<I", sec_raw, doa3_char * 4, sec_va + blk_rel)
        rows = []
        for row_idx in range(rows_per_char):
            vec = (
                float(doa4_char * 100 + row_idx + 1),
                float(doa3_char * 10 + 0.25),
                float(-(row_idx + 0.5)),
                1.0,
            )
            struct.pack_into("<4f", sec_raw, blk_rel + row_idx * 16, *vec)
            rows.append(vec)
        expected_rows[doa4_char] = rows

    xbe = bytearray(hdr_end + len(sec_raw))
    xbe[0:4] = b"XBEH"
    struct.pack_into("<I", xbe, 0x104, base)
    struct.pack_into("<2I", xbe, 0x11C, 1, base + 0x180)
    # 1 section header at offset 0x180 (flags, vaddr, vsize, raddr, rsize)
    struct.pack_into("<5I", xbe, 0x180, 0x7, sec_va, len(sec_raw), hdr_end, len(sec_raw))
    xbe[hdr_end:] = sec_raw
    return bytes(xbe), expected_rows


def _make_fake_worker_script(path, *, mode="ok"):
    """Write an isolated synthetic worker script recording calls and emitting valid DOA2U-shape stubs."""
    code = textwrap.dedent(f"""
        import argparse, json, os, sys, uuid

        p = argparse.ArgumentParser()
        p.add_argument("--build", required=True)
        p.add_argument("--output", required=True)
        p.add_argument("--pivot", action="store_true")
        args = p.parse_args()

        with open(args.build, "r", encoding="utf-8") as rf:
            recipe = json.loads(rf.read())
        asset = recipe["target"]["asset"]
        out_dir = args.output
        os.makedirs(out_dir, exist_ok=True)
        rt = os.path.join(out_dir, "runtime")
        os.makedirs(rt, exist_ok=True)
        logs = os.path.join(out_dir, "logs")
        os.makedirs(logs, exist_ok=True)

        attempt_name = os.path.basename(os.path.dirname(os.path.normpath(out_dir)))
        attempt_n = 1
        parts = attempt_name.split("-")
        if len(parts) >= 2 and parts[-2].isdigit():
            attempt_n = int(parts[-2])

        call_dir = os.environ.get("TEST_WORKER_CALL_DIR")
        if call_dir:
            os.makedirs(call_dir, exist_ok=True)
            rec = {{
                "asset": recipe["source"]["asset"],
                "target": asset,
                "character": recipe["source"]["character"],
                "pivot": bool(args.pivot),
                "attempt": attempt_n,
                "output": out_dir,
                "pythonpath": os.environ.get("PYTHONPATH"),
                "omp": os.environ.get("OMP_NUM_THREADS"),
            }}
            fname = f"{{recipe['source']['asset']}}_{{attempt_n}}_{{uuid.uuid4().hex}}.json"
            with open(os.path.join(call_dir, fname), "w", encoding="utf-8") as cf:
                cf.write(json.dumps(rec))

        mode = {mode!r}
        if mode == "fail_first" and attempt_n == 1:
            sys.stderr.write("synthetic transient failure\\n")
            sys.exit(2)
        if mode == "always_fail":
            sys.stderr.write("synthetic permanent failure\\n")
            sys.exit(3)

        body = b"DIFFERS_BYTES_" + asset.encode("ascii") if mode == "always_differs" else (
            b"STUB_" + asset.encode("ascii") + (b"_PIV" if args.pivot else b"_ED")
        )
        with open(os.path.join(rt, asset + ".tpr"), "wb") as fh:
            fh.write(body + b"_TPR")
        with open(os.path.join(rt, asset + ".cat"), "wb") as fh:
            fh.write(body + b"_CAT")
        with open(os.path.join(rt, "doa2u-surface.bin"), "wb") as fh:
            fh.write(body + b"_SURF")
        frame = "legacy" if mode == "bad_frame" else recipe.get("upper_arm_frame", "whole_arm")
        pkg = {{
            "source_asset": recipe["source"]["asset"],
            "target_asset": asset,
            "pivot": bool(args.pivot),
        }}
        if mode != "missing_frame":
            pkg["upper_arm_frame"] = frame
        with open(os.path.join(rt, "package.json"), "w", encoding="utf-8") as fh:
            fh.write(json.dumps(pkg))
        for log_name in ("skeleton-native.log", "fit-native.log", "resource-native.log"):
            with open(os.path.join(logs, log_name), "w", encoding="utf-8") as fh:
                fh.write("RESULT failures=0\\n")
        if args.pivot:
            with open(os.path.join(logs, "doa2u_body_writer.log"), "w", encoding="utf-8") as fh:
                fh.write("pivot: shift removed char=5\\n")
    """)
    with open(path, "w", encoding="utf-8") as fh:
        fh.write(code)
    return path


def _read_call_records(call_dir):
    if not os.path.isdir(call_dir):
        return []
    records = []
    for name in sorted(os.listdir(call_dir)):
        if name.endswith(".json"):
            with open(os.path.join(call_dir, name), "r", encoding="utf-8") as fh:
                records.append(json.loads(fh.read()))
    return records


def _recipe(asset, character, target_asset, costume=0):
    return {
        "source": {"character": character, "internal_index": 0, "asset": asset},
        "target": {"character": character, "costume": costume, "asset": target_asset},
        "visual_description": f"Synthetic {asset}",
        "target_twist_bytes": [4, 6],
        "upper_arm_frame": "whole_arm",
    }


class TestDoa3ConvertAndReuse(unittest.TestCase):
    def setUp(self):
        self.tmp = tempfile.mkdtemp(prefix="doa3_convert_test_")
        self.engine_dir = os.path.join(self.tmp, "engine")
        internal = os.path.join(self.engine_dir, "_internal")
        os.makedirs(internal, exist_ok=True)
        self._write(os.path.join(internal, "package.json"), b'{"version":"0.0-test"}')
        self._write(os.path.join(internal, "engine.zip"), b"PK\x05\x06" + bytes(18))

        self.game_dir = os.path.join(self.tmp, "doa4")
        os.makedirs(self.game_dir, exist_ok=True)
        xex = b"SYNTHETIC_DOA4_DEFAULT_XEX"
        self.xex_path = self._write(os.path.join(self.game_dir, "default.xex"), xex)
        for name in ("chrone.afs", "chrtwo.afs", "chrthree.afs"):
            self._write(os.path.join(self.game_dir, name), b"AFS\0" + name.encode("ascii"))
        self.doa4_pins = {
            _sha256_bytes(xex): {"key": "rev1", "label": "DOA4 Rev 1 Synthetic", "templates_verified": True}
        }

        self.doa3_dir = os.path.join(self.tmp, "doa3")
        os.makedirs(self.doa3_dir, exist_ok=True)
        self.xbe_path = self._write(os.path.join(self.doa3_dir, "Default.xbe"), b"XBEH" + b"DOA3_XBE_STUB")
        self.afs_path = self._write(os.path.join(self.doa3_dir, "loadfile.afs"), _build_minimal_afs())

    def tearDown(self):
        shutil.rmtree(self.tmp, ignore_errors=True)

    def _write(self, path, data):
        os.makedirs(os.path.dirname(path), exist_ok=True)
        with open(path, "wb") as fh:
            fh.write(data)
        return path

    def _reuse_cfg(self, store):
        from tools.doa3_importer import load_data, reuse

        return {
            "store": store,
            "conversion_version": load_data("version.json")["conversion_version"],
            "engine_hashes": reuse.engine_fingerprint(self.engine_dir),
            "input_pins": reuse.input_pins(self.xbe_path, self.game_dir, self.doa3_dir, max_workers=2),
        }

    def test_slot_count_caps_at_eight_and_respects_ram_and_cores(self):
        from tools.doa3_importer import convert
        from tools.doa3_importer.doa3_native import PIVOT_CHARACTERS

        gib = 1024 * 1024 * 1024
        self.assertEqual(convert.MAX_SLOTS, 16)
        self.assertEqual(convert.slot_count(20, 64 * gib), 16)
        self.assertEqual(convert.slot_count(16, 64 * gib), 15)
        self.assertEqual(convert.slot_count(4, 64 * gib), 3)
        self.assertEqual(convert.slot_count(2, 64 * gib), 1)
        self.assertEqual(convert.slot_count(1, 64 * gib), 1)
        # RAM-limited: 60% of 2 GiB = 1.2 GiB / 320 MiB -> floor(3.84) == 3
        self.assertEqual(convert.slot_count(16, 2 * gib), 3)
        # RAM-limited: 60% of 4 GiB = 2.4 GiB / 320 MiB -> floor(7.68) == 7
        self.assertEqual(convert.slot_count(16, 4 * gib), 7)

        self.assertEqual(PIVOT_CHARACTERS, (0, 2, 3, 4, 5, 6, 8, 9, 11, 12, 19, 20, 24))
        for cid in (5, 11, 19, 20):
            self.assertEqual(convert.route_for(cid), "pivot")
        self.assertEqual(convert.route_for(21), "editor")
        self.assertEqual(convert.route_for(21, "pivot"), "pivot")
        self.assertEqual(convert.route_for(5, "editor"), "editor")

        self.assertGreater(convert.free_ram(), 0)

    def test_worker_environment_strips_pythonpath_and_sets_single_thread_blas(self):
        from tools.doa3_importer import convert

        fake_os_env = {
            "PYTHONPATH": "C:\\bad\\path",
            "PYTHONHOME": "C:\\bad\\home",
            "PYTHONSTARTUP": "C:\\bad\\startup.py",
            "PYTHONCASEOK": "1",
            "PYTHONUSERBASE": "C:\\bad\\userbase",
            "DOA4_EDITOR_AFS_OWNER": "999",
            "OMP_NUM_THREADS": "16",
            "PATH": "C:\\Windows\\System32",
        }
        old_env = os.environ.copy()
        try:
            os.environ.clear()
            os.environ.update(fake_os_env)
            built = convert.worker_environment(
                {"TEST_CUSTOM": "yes", "PYTHONPATH": "C:\\still_bad"},
                cache_dir="C:\\cache",
            )
        finally:
            os.environ.clear()
            os.environ.update(old_env)

        for key in (
            "PYTHONPATH",
            "PYTHONHOME",
            "PYTHONSTARTUP",
            "PYTHONCASEOK",
            "PYTHONUSERBASE",
            "DOA4_EDITOR_AFS_OWNER",
        ):
            self.assertNotIn(key, built)
        self.assertEqual(built["PYTHONNOUSERSITE"], "1")
        self.assertEqual(built["PYTHONDONTWRITEBYTECODE"], "1")
        self.assertEqual(built["PYTHONUTF8"], "1")
        self.assertEqual(built["DOA4_EDITOR_CACHE"], "C:\\cache")
        for key in convert.SINGLE_THREAD_ENV:
            self.assertEqual(built[key], "1")
        self.assertEqual(built["TEST_CUSTOM"], "yes")

    def test_reuse_store_integrity_corruption_miss_and_key_invalidation(self):
        from tools.doa3_importer import convert, reuse

        self.assertIn("sources.py", reuse._HELPER_DEPS)
        pins = reuse.input_pins(self.xbe_path, self.game_dir, self.doa3_dir, max_workers=2)
        self.assertEqual(
            set(pins),
            {"xbe", "default.xex", "chrone.afs", "chrtwo.afs", "chrthree.afs", "loadfile.afs"},
        )
        for v in pins.values():
            self.assertEqual(set(v), {"size", "sha256"})

        # command_hash ignores trailing --pivot on doa3_worker.py and folds helper deps including sources.py.
        h_ed = reuse.command_hash([sys.executable, reuse.SCRIPT])
        h_piv = reuse.command_hash([sys.executable, reuse.SCRIPT, "--pivot"])
        self.assertEqual(h_ed, h_piv)

        # Changing sources.py digest changes command_hash.
        orig_sha = reuse._sha256
        try:
            reuse._sha256 = lambda p: ("0" * 64) if os.path.basename(p) == "sources.py" else orig_sha(p)
            self.assertNotEqual(reuse.command_hash([sys.executable, reuse.SCRIPT]), h_ed)
        finally:
            reuse._sha256 = orig_sha

        worker_py = _make_fake_worker_script(os.path.join(self.tmp, "fake_worker.py"), mode="ok")
        store_dir = os.path.join(self.tmp, "reuse_store")
        store = reuse.Store(store_dir)
        call_dir = os.path.join(self.tmp, "calls")
        cache1 = os.path.join(self.tmp, "cache1")
        caller_recipe = self._write(os.path.join(cache1, "recipe.json"), b'{"caller":true}\n')
        recipe = _recipe("kas00", 5, "kas00")
        reuse_cfg = self._reuse_cfg(store)

        rep1 = convert.convert(
            [recipe],
            engine_dir=self.engine_dir,
            cache_dir=cache1,
            game_dir=self.game_dir,
            doa3_dir=self.doa3_dir,
            source_executable=self.xbe_path,
            worker_command=[sys.executable, worker_py],
            pivot_command=[sys.executable, worker_py, "--pivot"],
            doa4_pins=self.doa4_pins,
            env={"TEST_WORKER_CALL_DIR": call_dir},
            reuse=reuse_cfg,
        )
        self.assertEqual(rep1["format"], 1)
        self.assertEqual(rep1["totals"]["ok"], 1)
        self.assertEqual(rep1["totals"]["reused"], 0)
        self.assertEqual(len(_read_call_records(call_dir)), 1)
        entry = rep1["recipes"][0]
        self.assertTrue(entry["stored"])
        self.assertFalse(entry["reused"])
        self.assertEqual(set(entry["outputs"]), {"runtime/kas00.tpr", "runtime/kas00.cat", "runtime/doa2u-surface.bin"})
        self.assertNotIn("runtime/package.json", entry["outputs"])
        # Caller recipe.json is untouched.
        self.assertTrue(os.path.isfile(caller_recipe))

        # Second run in a fresh cache directory hits Store directly and skips worker execution.
        cache2 = os.path.join(self.tmp, "cache2")
        caller_recipe_2 = self._write(os.path.join(cache2, "recipe.json"), b'{"caller":2}\n')
        rep2 = convert.convert(
            [recipe],
            engine_dir=self.engine_dir,
            cache_dir=cache2,
            game_dir=self.game_dir,
            doa3_dir=self.doa3_dir,
            source_executable=self.xbe_path,
            worker_command=[sys.executable, worker_py],
            pivot_command=[sys.executable, worker_py, "--pivot"],
            doa4_pins=self.doa4_pins,
            env={"TEST_WORKER_CALL_DIR": call_dir},
            reuse=reuse_cfg,
        )
        self.assertEqual(rep2["totals"]["ok"], 1)
        self.assertEqual(rep2["totals"]["reused"], 1)
        self.assertTrue(rep2["recipes"][0]["reused"])
        self.assertEqual(len(_read_call_records(call_dir)), 1)
        self.assertTrue(os.path.isfile(caller_recipe_2))
        with open(caller_recipe_2, "rb") as fh:
            self.assertEqual(fh.read(), b'{"caller":2}\n')

        # Corrupting a file inside Store returns None from Store.get(), forces reconversion,
        # and still leaves caller files in cache2 untouched.
        stored_tpr = rep2["recipes"][0]["outputs"]["runtime/kas00.tpr"]
        with open(stored_tpr, "ab") as fh:
            fh.write(b"CORRUPTED")
        self.assertIsNone(store.get(entry["key"]))
        rep2_reconv = convert.convert(
            [recipe],
            engine_dir=self.engine_dir,
            cache_dir=os.path.join(self.tmp, "cache2b"),
            game_dir=self.game_dir,
            doa3_dir=self.doa3_dir,
            source_executable=self.xbe_path,
            worker_command=[sys.executable, worker_py],
            pivot_command=[sys.executable, worker_py, "--pivot"],
            doa4_pins=self.doa4_pins,
            env={"TEST_WORKER_CALL_DIR": call_dir},
            reuse=reuse_cfg,
        )
        self.assertEqual(rep2_reconv["totals"]["reused"], 0)
        self.assertEqual(len(_read_call_records(call_dir)), 2)
        self.assertIsNotNone(store.get(entry["key"]))
        self.assertTrue(os.path.isfile(caller_recipe_2))

        # Changing fake worker script forces cache miss and re-conversion.
        with open(worker_py, "a", encoding="utf-8") as fh:
            fh.write("\n# v2 script bump\n")
        rep3 = convert.convert(
            [recipe],
            engine_dir=self.engine_dir,
            cache_dir=os.path.join(self.tmp, "cache3"),
            game_dir=self.game_dir,
            doa3_dir=self.doa3_dir,
            source_executable=self.xbe_path,
            worker_command=[sys.executable, worker_py],
            pivot_command=[sys.executable, worker_py, "--pivot"],
            doa4_pins=self.doa4_pins,
            env={"TEST_WORKER_CALL_DIR": call_dir},
            reuse=reuse_cfg,
        )
        self.assertEqual(rep3["totals"]["ok"], 1)
        self.assertEqual(rep3["totals"]["reused"], 0)
        self.assertEqual(len(_read_call_records(call_dir)), 3)

        # Mutating DOA3 loadfile.afs updates input_pins and invalidates key.
        self._write(self.afs_path, _build_minimal_afs() + b"\x00" * 64)
        rep4 = convert.convert(
            [recipe],
            engine_dir=self.engine_dir,
            cache_dir=os.path.join(self.tmp, "cache4"),
            game_dir=self.game_dir,
            doa3_dir=self.doa3_dir,
            source_executable=self.xbe_path,
            worker_command=[sys.executable, worker_py],
            pivot_command=[sys.executable, worker_py, "--pivot"],
            doa4_pins=self.doa4_pins,
            env={"TEST_WORKER_CALL_DIR": call_dir},
            reuse=self._reuse_cfg(store),
        )
        self.assertEqual(rep4["totals"]["reused"], 0)
        self.assertEqual(len(_read_call_records(call_dir)), 4)

    def test_expected_format2_load_write_compare_and_ok_differs_reconvert_once(self):
        from tools.doa3_importer import ImportRefused, convert, reuse

        ok_worker = _make_fake_worker_script(os.path.join(self.tmp, "exp_ok_worker.py"), mode="ok")
        diff_worker = _make_fake_worker_script(os.path.join(self.tmp, "exp_diff_worker.py"), mode="always_differs")
        call_dir = os.path.join(self.tmp, "exp_calls")
        cache_ok = os.path.join(self.tmp, "exp_ok_cache")
        recipe = _recipe("kor00", 21, "kor00")

        rep_ok = convert.convert(
            [recipe],
            engine_dir=self.engine_dir,
            cache_dir=cache_ok,
            game_dir=self.game_dir,
            doa3_dir=self.doa3_dir,
            source_executable=self.xbe_path,
            worker_command=[sys.executable, ok_worker],
            pivot_command=[sys.executable, ok_worker, "--pivot"],
            doa4_pins=self.doa4_pins,
        )
        self.assertEqual(rep_ok["totals"]["ok"], 1)
        exp_path = os.path.join(self.tmp, "expected_outputs.json")
        written = convert.write_expected([rep_ok], exp_path)
        self.assertEqual(written["written"], [("kor00", "editor")])
        self.assertEqual(written["not_written"], [])

        with open(exp_path, encoding="utf-8") as fh:
            raw_exp = json.loads(fh.read())
        self.assertEqual(raw_exp["format"], 2)
        self.assertIn("kor00", raw_exp["outputs"])
        self.assertEqual(
            set(raw_exp["outputs"]["kor00"]["editor"]),
            {"runtime/kor00.tpr", "runtime/kor00.cat", "runtime/doa2u-surface.bin"},
        )
        loaded = convert.load_expected(exp_path)
        self.assertEqual(set(loaded), {("kor00", "editor")})

        # Format/route/hash validation refusals in load_expected.
        bad_fmt = os.path.join(self.tmp, "bad_fmt.json")
        self._write(bad_fmt, json.dumps({"format": 1, "outputs": {}}).encode("utf-8"))
        with self.assertRaises(ImportRefused):
            convert.load_expected(bad_fmt)
        bad_route = os.path.join(self.tmp, "bad_route.json")
        self._write(
            bad_route,
            json.dumps({"format": 2, "outputs": {"kor00": {"bogus": {"runtime/kor00.tpr": "a" * 64}}}}).encode("utf-8"),
        )
        with self.assertRaises(ImportRefused):
            convert.load_expected(bad_route)

        # compare() verifies exact bidirectional whitelisted outputs and NO_KNOWN_COPY.
        ok_build = rep_ok["recipes"][0]["build"]
        self.assertEqual(convert.compare(ok_build, "kor00", None)["result"], convert.NO_KNOWN_COPY)
        self.assertEqual(convert.compare(ok_build, "kor00", loaded[("kor00", "editor")])["result"], convert.SAME)
        extra_bin = os.path.join(ok_build, "runtime", "doa2u-materials.bin")
        self._write(extra_bin, b"MAT")
        cmp_extra = convert.compare(ok_build, "kor00", loaded[("kor00", "editor")])
        self.assertEqual(cmp_extra["result"], convert.DIFFERS)
        self.assertEqual(cmp_extra["differing"], ["runtime/doa2u-materials.bin"])
        os.remove(extra_bin)

        # Running with `always_differs` + reuse triggers reconvert-once (attempts == 2, status == ok-differs),
        # stores ok-differs, cleans BOTH converted attempt dirs, and then a changed listed entry forces cache miss.
        store = reuse.Store(os.path.join(self.tmp, "diff_store"))
        cache_diff = os.path.join(self.tmp, "exp_diff_cache")
        rep_diff = convert.convert(
            [recipe],
            engine_dir=self.engine_dir,
            cache_dir=cache_diff,
            game_dir=self.game_dir,
            doa3_dir=self.doa3_dir,
            source_executable=self.xbe_path,
            worker_command=[sys.executable, diff_worker],
            pivot_command=[sys.executable, diff_worker, "--pivot"],
            doa4_pins=self.doa4_pins,
            expected=exp_path,
            env={"TEST_WORKER_CALL_DIR": call_dir},
            reuse=self._reuse_cfg(store),
        )
        self.assertEqual(rep_diff["totals"]["ok"], 0)
        self.assertEqual(rep_diff["totals"]["ok_differs"], 1)
        diff_entry = rep_diff["recipes"][0]
        self.assertEqual(diff_entry["status"], "ok-differs")
        self.assertEqual(diff_entry["attempts"], 2)
        self.assertEqual(diff_entry["comparison"]["result"], convert.DIFFERS)
        self.assertEqual(len(_read_call_records(call_dir)), 2)
        for run in diff_entry["runs"]:
            self.assertFalse(os.path.isfile(os.path.join(run["folder"], "recipe-input.json")))

        # Same expected file -> reuse hit serves ok-differs without worker call.
        rep_hit = convert.convert(
            [recipe],
            engine_dir=self.engine_dir,
            cache_dir=os.path.join(self.tmp, "exp_diff_cache2"),
            game_dir=self.game_dir,
            doa3_dir=self.doa3_dir,
            source_executable=self.xbe_path,
            worker_command=[sys.executable, diff_worker],
            pivot_command=[sys.executable, diff_worker, "--pivot"],
            doa4_pins=self.doa4_pins,
            expected=exp_path,
            env={"TEST_WORKER_CALL_DIR": call_dir},
            reuse=self._reuse_cfg(store),
        )
        self.assertEqual(rep_hit["totals"]["reused"], 1)
        self.assertEqual(rep_hit["recipes"][0]["status"], "ok-differs")
        self.assertEqual(len(_read_call_records(call_dir)), 2)

        # Updating expected_outputs.json changes job["listed"] so hit["listed"] != job["listed"] reconverts.
        raw_exp["outputs"]["kor00"]["editor"]["runtime/kor00.tpr"] = "0" * 64
        self._write(exp_path, json.dumps(raw_exp).encode("utf-8"))
        rep_miss = convert.convert(
            [recipe],
            engine_dir=self.engine_dir,
            cache_dir=os.path.join(self.tmp, "exp_diff_cache3"),
            game_dir=self.game_dir,
            doa3_dir=self.doa3_dir,
            source_executable=self.xbe_path,
            worker_command=[sys.executable, diff_worker],
            pivot_command=[sys.executable, diff_worker, "--pivot"],
            doa4_pins=self.doa4_pins,
            expected=exp_path,
            env={"TEST_WORKER_CALL_DIR": call_dir},
            reuse=self._reuse_cfg(store),
        )
        self.assertEqual(rep_miss["totals"]["reused"], 0)
        self.assertEqual(len(_read_call_records(call_dir)), 4)

    def test_upper_arm_frame_invalid_or_missing_causes_failure(self):
        from tools.doa3_importer import convert

        for mode in ("bad_frame", "missing_frame"):
            wpy = _make_fake_worker_script(os.path.join(self.tmp, f"{mode}_worker.py"), mode=mode)
            rep = convert.convert(
                [_recipe("kas00", 5, "kas00")],
                engine_dir=self.engine_dir,
                cache_dir=os.path.join(self.tmp, f"{mode}_cache"),
                game_dir=self.game_dir,
                doa3_dir=self.doa3_dir,
                source_executable=self.xbe_path,
                worker_command=[sys.executable, wpy],
                pivot_command=[sys.executable, wpy, "--pivot"],
                doa4_pins=self.doa4_pins,
            )
            self.assertEqual(rep["totals"]["ok"], 0)
            self.assertEqual(rep["totals"]["failed"], 1)
            entry = rep["recipes"][0]
            self.assertEqual(entry["status"], "failed")
            self.assertEqual(entry["attempts"], 2)
            self.assertIn("upper_arm_frame", entry["reason"])

    def test_convert_routes_dispatches_editor_and_pivot_and_handles_retry_and_failure(self):
        from tools.doa3_importer import convert

        worker_py = _make_fake_worker_script(os.path.join(self.tmp, "fake_routes_worker.py"), mode="ok")
        call_dir = os.path.join(self.tmp, "routes_calls")
        cache_root = os.path.join(self.tmp, "routes_cache")

        by_route = {
            "editor": [_recipe("kor00", 21, "kor00")],
            "pivot": [
                _recipe("kas00", 5, "kas00"),
                _recipe("gok00", 20, "cri00"),
                _recipe("sui00", 19, "bra01", costume=1),
                _recipe("nin00", 11, "hyt00"),
            ],
        }
        reports = convert.convert_routes(
            by_route,
            engine_dir=self.engine_dir,
            cache_root=cache_root,
            game_dir=self.game_dir,
            doa3_dir=self.doa3_dir,
            source_executable=self.xbe_path,
            worker_command=[sys.executable, worker_py],
            pivot_command=[sys.executable, worker_py, "--pivot"],
            doa4_pins=self.doa4_pins,
            env={"TEST_WORKER_CALL_DIR": call_dir},
            max_parallel=2,
        )
        self.assertEqual(reports["editor"]["totals"]["ok"], 1)
        self.assertEqual(reports["pivot"]["totals"]["ok"], 4)
        self.assertEqual(reports["pivot"]["totals"]["costumes_per_character"], {"5": 1, "20": 1, "19": 1, "11": 1})
        self.assertTrue(os.path.isfile(os.path.join(cache_root, "editor", "conversion-report.json")))
        self.assertTrue(os.path.isfile(os.path.join(cache_root, "pivot", "conversion-report.json")))

        records = _read_call_records(call_dir)
        by_asset = {r["asset"]: r for r in records}
        self.assertFalse(by_asset["kor00"]["pivot"])
        for p_asset in ("kas00", "gok00", "sui00", "nin00"):
            self.assertTrue(by_asset[p_asset]["pivot"], msg=f"Expected --pivot for {p_asset}")
        self.assertIsNone(by_asset["kas00"]["pythonpath"])
        self.assertEqual(by_asset["kas00"]["omp"], "1")

        retry_worker = _make_fake_worker_script(os.path.join(self.tmp, "retry_worker.py"), mode="fail_first")
        retry_dir = os.path.join(self.tmp, "retry_calls")
        rep_retry = convert.convert(
            [_recipe("kas00", 5, "kas00")],
            engine_dir=self.engine_dir,
            cache_dir=os.path.join(self.tmp, "retry_cache"),
            game_dir=self.game_dir,
            doa3_dir=self.doa3_dir,
            source_executable=self.xbe_path,
            worker_command=[sys.executable, retry_worker],
            pivot_command=[sys.executable, retry_worker, "--pivot"],
            doa4_pins=self.doa4_pins,
            env={"TEST_WORKER_CALL_DIR": retry_dir},
        )
        self.assertEqual(rep_retry["totals"]["ok"], 1)
        self.assertEqual(rep_retry["totals"]["failed"], 0)
        self.assertEqual(len(_read_call_records(retry_dir)), 2)

        fail_worker = _make_fake_worker_script(os.path.join(self.tmp, "fail_worker.py"), mode="always_fail")
        rep_fail = convert.convert(
            [_recipe("kas00", 5, "kas00")],
            engine_dir=self.engine_dir,
            cache_dir=os.path.join(self.tmp, "fail_cache"),
            game_dir=self.game_dir,
            doa3_dir=self.doa3_dir,
            source_executable=self.xbe_path,
            worker_command=[sys.executable, fail_worker],
            pivot_command=[sys.executable, fail_worker, "--pivot"],
            doa4_pins=self.doa4_pins,
        )
        self.assertEqual(rep_fail["totals"]["ok"], 0)
        self.assertEqual(rep_fail["totals"]["failed"], 1)
        self.assertEqual(rep_fail["recipes"][0]["status"], "failed")
        self.assertEqual(len(rep_fail["failures"]), 1)

    def test_memory_proxy_dim_table_bridge_all_17_fighters(self):
        from tools.doa3_importer import doa3_native, doa3_worker

        xbe_bytes, expected_rows = _build_synthetic_dim_xbe()
        ptrs, blocks = doa3_worker._build_dim_table(xbe_bytes)
        self.assertEqual(set(ptrs), set(doa3_native.DOA4_TO_DOA3_CHAR))
        self.assertEqual(set(blocks), set(doa3_native.DOA4_TO_DOA3_CHAR))

        fallback_log = []

        class _FakeU:
            def mem_read(self, address, size):
                fallback_log.append((address, size))
                return b"\xaa" * size

        proxy = doa3_worker._MemoryProxy(_FakeU(), ptrs, blocks)

        # Verify pointer reads at 0x6978E0 + doa4_char*4 and row reads across Hitomi 21->14, Leon 8->8, Bayman 24->24, etc.
        for doa4_char in sorted(doa3_native.DOA4_TO_DOA3_CHAR):
            ptr = struct.unpack("<I", proxy.mem_read(doa3_worker.DIM_TABLE_VA + doa4_char * 4, 4))[0]
            self.assertEqual(ptr, doa3_worker.DIM_SYNTH_BASE + doa4_char * doa3_worker.DIM_STRIDE)
            for doa4_bone, row_idx in doa3_worker._EYE_SHIFT_BONE_DIM.items():
                got = struct.unpack("<3f", proxy.mem_read(ptr + doa4_bone * 16, 12))
                self.assertEqual(got, expected_rows[doa4_char][row_idx][:3])

        # Unmapped reads delegate to underlying memory.
        self.assertEqual(proxy.mem_read(0x00400000, 8), b"\xaa" * 8)
        self.assertEqual(fallback_log, [(0x00400000, 8)])

    def test_cat_adapter_filters_unsupported_tags_disabled_chains_tag3_high_bits_and_lod_copies(self):
        from tools.doa3_importer import doa3_worker

        # Build synthetic CAT binary buffer holding:
        # - off 0x20: Tag 0 (kept)
        # - off 0x30: Tag 1 active (data[o+3] == 1, kept)
        # - off 0x40: Tag 1 disabled (data[o+3] == 0, filtered)
        # - off 0x50: Tag 3 valid object 5 (kept)
        # - off 0x60: Tag 3 external prop 0x1000 (filtered)
        # - off 0x70: Tag 4 DOA3-only (filtered)
        # - off 0x80: Tag 11 DOA3-only (filtered)
        # - off 0x90: Tag 250 copy targeting primary object 1 (kept)
        # - off 0xA0: Tag 250 copy targeting LOD-only object 9 (filtered)
        buf = bytearray(0xC0)
        buf[0x33] = 1
        buf[0x43] = 0
        struct.pack_into("<H", buf, 0x50, 5)
        struct.pack_into("<H", buf, 0x60, 0x1000)
        struct.pack_into("<3H", buf, 0x90, 0xFFFF, 1, 1)
        struct.pack_into("<3H", buf, 0xA0, 0xFFFF, 1, 9)

        fake_cat = SimpleNamespace(
            data=bytes(buf),
            physics=0x20,
            setup_flags=0x40,
            morph=0,
            apv=0,
            joint=0,
            has_lnk=False,
            op1_buffers={1: [1], 7: [5, 9]},
            banks=[],
            commands=[],
            joints=[],
            directory=[
                {"tag": 0, "offset": 0x20},
                {"tag": 1, "offset": 0x30},
                {"tag": 1, "offset": 0x40},
                {"tag": 3, "offset": 0x50},
                {"tag": 3, "offset": 0x60},
                {"tag": 4, "offset": 0x70},
                {"tag": 11, "offset": 0x80},
                {"tag": 250, "offset": 0x90},
                {"tag": 250, "offset": 0xA0},
            ],
        )
        adapted = doa3_worker._CatAdapter(fake_cat)
        kept = [(e["tag"], e["offset"]) for e in adapted.directory]
        self.assertEqual(kept, [(0, 0x20), (1, 0x30), (3, 0x50), (250, 0x90)])

    def test_patch_source_ast_positive_negative_and_optional_engine_zip(self):
        from tools.doa3_importer import doa3_worker

        valid_src = textwrap.dedent("""
            def helper():
                return 0

            def main():
                if bone in (17, 21):
                    verts[:, :3] += delta
                    fit_metrics = {"ok": True}
                return verts, fit_metrics
        """)
        code = doa3_worker.patch_source(valid_src, "test_body_writer.py")
        self.assertIsInstance(code, types.CodeType)
        ns = {}
        exec(code, ns)

        class _FakeVerts:
            def __init__(self):
                self.added = False

            def __getitem__(self, _idx):
                return self

            def __setitem__(self, _idx, _val):
                self.added = True

            def __iadd__(self, _val):
                self.added = True
                return self

        verts = _FakeVerts()
        ns["bone"] = 17
        ns["verts"] = verts
        ns["delta"] = 1.0
        _, metrics = ns["main"]()
        self.assertFalse(verts.added)
        self.assertEqual(metrics, {"ok": True})

        with self.assertRaises(doa3_worker.PivotRefused):
            doa3_worker.patch_source("def main():\n    x = 1\n")
        with self.assertRaises(doa3_worker.PivotRefused):
            doa3_worker.patch_source("def other():\n    verts[:, :3] += delta\ndef main():\n    pass\n")
        with self.assertRaises(doa3_worker.PivotRefused):
            doa3_worker.patch_source("def main():\n    verts[:, :3] += delta\n    verts[:, :3] += delta\n")

        real_zip = os.path.abspath(os.path.join(ROOT, "..", "0.4.23", "doa2u", "engine", "_internal", "engine.zip"))
        if os.path.isfile(real_zip):
            with zipfile.ZipFile(real_zip, "r") as zf:
                body_src = zf.read("doa2u_body_writer.py").decode("utf-8")
            self.assertIsInstance(doa3_worker.patch_source(body_src, "doa2u_body_writer.py"), types.CodeType)

    def test_doa3_worker_bone_bases_and_shape7_collider_transform(self):
        from tools.doa3_importer import doa3_worker

        bases = doa3_worker._BONE_BASIS_ROWS
        self.assertEqual(sorted(bases), [4, 6, 7, 8, 10, 12, 13, 14, 24, 25])
        for bone, rows in bases.items():
            self.assertEqual(len(rows), 3)
            for row in rows:
                self.assertEqual(len(row), 3)
                self.assertEqual(sum(abs(x) for x in row), 1.0, msg=f"bone {bone} row not unit axis")
            for col_idx in range(3):
                self.assertEqual(sum(abs(rows[r][col_idx]) for r in range(3)), 1.0, msg=f"bone {bone} col not unit axis")
            det = (
                rows[0][0] * (rows[1][1] * rows[2][2] - rows[1][2] * rows[2][1])
                - rows[0][1] * (rows[1][0] * rows[2][2] - rows[1][2] * rows[2][0])
                + rows[0][2] * (rows[1][0] * rows[2][1] - rows[1][1] * rows[2][0])
            )
            self.assertEqual(det, 1.0, msg=f"bone {bone} det != +1")
        self.assertEqual(doa3_worker.DOA3_UNSUPPORTED_PHYS_TAGS, (4, 11))

        # Verify rotated Shape 7 (tapered Z capsule) transforms cleanly into uniform Shape 2 on rotated bone 7.
        try:
            import numpy as np
        except ImportError:
            return
        rot7 = np.array(bases[7], dtype=np.float32)
        new_shape, nv = doa3_worker._transform_collider_values(7, (0.02, -0.01, 0.04, 0.08, -0.3, -0.05), rot7)
        self.assertEqual(new_shape, 2)
        self.assertEqual(nv[0], 1.0)
        self.assertAlmostEqual(nv[1], 0.01, places=6)
        self.assertAlmostEqual(nv[2], -0.02, places=6)
        self.assertAlmostEqual(nv[3], 0.06, places=6)
        self.assertAlmostEqual(nv[4], -0.3, places=6)
        self.assertAlmostEqual(nv[5], -0.05, places=6)

    def test_install_shims_wraps_layout_before_arm_roll_compile_whole_arm(self):
        import importlib
        import subprocess
        from pathlib import Path
        from tools.doa3_importer import doa3_worker

        shim_dir = os.path.join(self.tmp, "shim_mods")
        os.makedirs(shim_dir, exist_ok=True)
        # Real doa2u_layout.py on disk so find_spec("doa2u_layout").loader.get_source() works.
        with open(os.path.join(shim_dir, "doa2u_layout.py"), "w", encoding="utf-8") as fh:
            fh.write(
                textwrap.dedent(
                    """
                    from types import SimpleNamespace
                    from doa2u_chain_bindings import rigid_objects

                    def layout(source, cat):
                        kind = getattr(cat, "test_kind", 0)
                        if kind < -10:
                            return None
                        elif kind >= 0:
                            return ("ok", kind, rigid_objects(cat, SimpleNamespace(count=1, mode=4), (0,)))
                        raise ValueError(f"Unsupported chain binding {kind}")
                    """
                ).lstrip()
            )
        with open(os.path.join(shim_dir, "doa2u_chain_bindings.py"), "w", encoding="utf-8") as fh:
            fh.write("def rigid_objects(cat, chain, binding):\n    return [], []\n")

        def _mod(name, **attrs):
            m = types.ModuleType(name)
            for k, v in attrs.items():
                setattr(m, k, v)
            return m

        class _SentinelStop(RuntimeError):
            pass

        class _ArmUnsupported(Exception):
            pass

        seen_plans = []

        class _FakeCat:
            def __init__(self, _b):
                self.joints = []
                self.test_kind = -3
                self.data = b"\xfd\xff\x05\x00"

        class _FakeXpr:
            def __init__(self, _b):
                self.objects = []

        def _fake_compile_package(_build, _spec):
            raise _SentinelStop("reached after layout")

        def _noop(*_a, **_kw):
            return None

        saved_sys_path = list(sys.path)
        saved_modules = dict(sys.modules)
        fake_mod_names = [
            "numpy",
            "doa2u_layout",
            "doa2u_chain_bindings",
            "doa2u_arm_roll_package",
            "doa2u_normal_writer",
            "doa3_soft_writer",
            "doa2u_grid_writer",
            "doa2u_chain_writer",
            "doa3_chain_writer",
            "doa3_resource_writer",
            "doa2u_accessory_writer",
            "doa2u_import_package",
            "doa2u_native",
            "tools.doa2u_resources",
            "tools.doa2u_resources.formats",
            "tools.doa2u_resources.deformation",
            "tools.doa2u_resources.morph",
            "tools.doa2u_resources.materials",
            "tools.doa2u_resources.cli",
            "tools.doa2u_resources.surface_package",
            "tools.doa4_resources",
            "tools.doa4_resources.formats",
            "tools.doa4_resources.character",
        ]
        try:
            for name in fake_mod_names:
                sys.modules.pop(name, None)
            sys.path.insert(0, shim_dir)
            if os.path.join(ROOT, "tools") not in sys.path:
                sys.path.insert(1, os.path.join(ROOT, "tools"))
            if "numpy" not in saved_modules:
                sys.modules["numpy"] = _mod("numpy")
            sys.modules["doa2u_arm_roll_package"] = _mod(
                "doa2u_arm_roll_package",
                ArmRollUnsupported=_ArmUnsupported,
                derive_rules=_noop,
                compile_whole_arm=_noop,
            )
            sys.modules["doa2u_normal_writer"] = _mod("doa2u_normal_writer", normal_program=_noop, standalone=_noop)
            sys.modules["doa3_soft_writer"] = _mod("doa3_soft_writer", append_soft=_noop, SoftPoints=object)
            sys.modules["doa2u_grid_writer"] = _mod("doa2u_grid_writer", append_grid=_noop, Grid=object)
            sys.modules["doa2u_chain_writer"] = _mod("doa2u_chain_writer", costume_physics=_noop)
            sys.modules["doa3_chain_writer"] = _mod(
                "doa3_chain_writer",
                Chain=object,
                bindings=_noop,
                collider_values=_noop,
                collision_records=_noop,
                mapped_destinations=_noop,
            )
            sys.modules["doa3_resource_writer"] = _mod("doa3_resource_writer", append=_noop, rebuild=_noop, put=_noop)
            sys.modules["doa2u_accessory_writer"] = _mod("doa2u_accessory_writer", objects=_noop)
            sys.modules["doa2u_import_package"] = _mod("doa2u_import_package", compile_package=_fake_compile_package)
            sys.modules["doa2u_native"] = _mod("doa2u_native", Machine=object)
            sys.modules["tools.doa2u_resources"] = _mod("tools.doa2u_resources")
            sys.modules["tools.doa2u_resources.formats"] = _mod("tools.doa2u_resources.formats")
            sys.modules["tools.doa2u_resources.deformation"] = _mod("tools.doa2u_resources.deformation", joint_groups=_noop)
            sys.modules["tools.doa2u_resources.morph"] = _mod("tools.doa2u_resources.morph")
            sys.modules["tools.doa2u_resources.materials"] = _mod("tools.doa2u_resources.materials")
            sys.modules["tools.doa2u_resources.cli"] = _mod("tools.doa2u_resources.cli", recipe=_noop, script=_noop, digest=_noop, save=_noop)
            sys.modules["tools.doa2u_resources.surface_package"] = _mod("tools.doa2u_resources.surface_package", package=_noop)
            sys.modules["tools.doa4_resources"] = _mod("tools.doa4_resources")
            sys.modules["tools.doa4_resources.formats"] = _mod("tools.doa4_resources.formats", Xpr=_FakeXpr, Reader=object)
            sys.modules["tools.doa4_resources.character"] = _mod("tools.doa4_resources.character", Cat=_FakeCat)

            doa3_worker._install_shims(pivot=False)

            # Verify patched doa2u_layout supports kind == -3 AND compile_whole_arm sees the patched layout.
            layout_mod = importlib.import_module("doa2u_layout")
            self.assertTrue(getattr(layout_mod, "_doa3_wrapped", False))
            self.assertEqual(
                layout_mod.layout(None, SimpleNamespace(test_kind=-3, data=b"\xfd\xff\x05\x00")),
                ("ok", -3, ([0xFFFD, 5], [5])),
            )

            arm_mod = importlib.import_module("doa2u_arm_roll_package")
            self.assertNotIn("layout", arm_mod.compile_whole_arm.__code__.co_freevars)
            formats_mod = importlib.import_module("tools.doa2u_resources.formats")
            formats_mod.Xpr = _FakeXpr
            formats_mod.Cat = _FakeCat

            orig_layout = layout_mod.layout

            def _recording_layout(src, cat):
                res = orig_layout(src, cat)
                seen_plans.append(res)
                return {"ids": {}, "ordinary": {}, "fitted": {}, "dynamic": {}, "layout_res": res}

            layout_mod.layout = _recording_layout
            build_dir = Path(self.tmp) / "fake_build"
            (build_dir / "source").mkdir(parents=True, exist_ok=True)
            (build_dir / "source" / "ryu00-resolved.xpr").write_bytes(b"XPR")
            (build_dir / "source" / "ryu00.cat").write_bytes(b"CAT")
            with self.assertRaises(_ArmUnsupported):
                arm_mod.compile_whole_arm(
                    build_dir,
                    {"source": {"asset": "ryu00", "character": 4}, "target": {"asset": "ryu00", "character": 4}},
                )
            self.assertEqual(seen_plans, [("ok", -3, ([0xFFFD, 5], [5]))])
        finally:
            sys.path[:] = saved_sys_path
            for name in fake_mod_names:
                if name in saved_modules:
                    sys.modules[name] = saved_modules[name]
                else:
                    sys.modules.pop(name, None)
            for name in list(sys.modules):
                if name == "doa3_importer" or name.startswith("doa3_importer."):
                    if name in saved_modules:
                        sys.modules[name] = saved_modules[name]
                    else:
                        sys.modules.pop(name, None)

        # If engine.zip + _internal python exist locally, also verify real _install_shims() binding order.
        internal_py = os.path.abspath(os.path.join(ROOT, "..", "0.4.23", "doa2u", "engine", "_internal", "python", "python.exe"))
        real_zip = os.path.abspath(os.path.join(ROOT, "..", "0.4.23", "doa2u", "engine", "_internal", "engine.zip"))
        if os.path.isfile(internal_py) and os.path.isfile(real_zip):
            probe = textwrap.dedent(
                f"""
                import inspect, os, sys
                os.environ["DOA4_EDITOR_BUNDLE"] = os.path.dirname({real_zip!r})
                sys.path.insert(0, os.path.join({ROOT!r}, "tools"))
                sys.path.insert(0, {real_zip!r})
                import doa3_importer.doa3_worker as dw
                dw._install_shims(pivot=True)
                import doa2u_arm_roll_package as arm
                import doa2u_layout as dl
                assert getattr(dl, "_doa3_wrapped", False), "doa2u_layout was not wrapped"
                assert -3 in dl.layout.__code__.co_consts, "doa2u_layout.layout missing -3 constant"
                assert "layout" not in arm.compile_whole_arm.__code__.co_freevars
                print("ENGINE_ZIP_SHIM_ORDER_OK")
                """
            )
            env = {k: v for k, v in os.environ.items() if k not in ("PYTHONPATH", "PYTHONHOME")}
            res = subprocess.run([internal_py, "-X", "utf8", "-E", "-s", "-B", "-c", probe], env=env, capture_output=True, text=True)
            self.assertEqual(res.returncode, 0, msg=res.stdout + res.stderr)
            self.assertIn("ENGINE_ZIP_SHIM_ORDER_OK", res.stdout)


def _pack_lnk_block(n_s, base_i16=(100, 200, 300), delta_step=(10, -20, 5)):
    """Pack one minimal 1-group DOA3 LNK morph block."""
    # Header: n_s, map_rel, base_rel, delta_rel[0..n_s-1]
    hdr_sz = 12 + 4 * n_s
    map_rel = hdr_sz
    run_map = struct.pack("<3H", 1, 0, 0)  # 1 group containing vertex 0, terminated by 0
    base_rel = map_rel + len(run_map)
    base_bytes = struct.pack("<3h", *base_i16)
    out = bytearray(hdr_sz)
    out.extend(run_map)
    out.extend(base_bytes)
    delta_rels = []
    for si in range(n_s):
        delta_rels.append(len(out))
        out.extend(struct.pack("<3h", delta_step[0] * (si + 1), delta_step[1] * (si + 1), delta_step[2] * (si + 1)))
    struct.pack_into("<3I", out, 0, n_s, map_rel, base_rel)
    for si, rel in enumerate(delta_rels):
        struct.pack_into("<I", out, 12 + si * 4, rel)
    return bytes(out)


def _pack_p14_face(n_s, active_pairs):
    vals = [-1] * 24
    for req_id, v in active_pairs:
        vals[req_id] = v
    return struct.pack("<2i24i", n_s, 24, *vals)


def _pack_p14_hand(n_s, active_seqs, n_req=28):
    # Header: n_s, n_req, followed by n_req * (len, rel_from_off), then sequences
    out = bytearray(8 + n_req * 8)
    struct.pack_into("<2I", out, 0, n_s, n_req)
    seq_by_req = dict(active_seqs)
    for r in range(n_req):
        seq = seq_by_req.get(r)
        if not seq:
            continue
        rel = len(out)
        out.extend(struct.pack(f"<{len(seq)}i", *seq))
        struct.pack_into("<2I", out, 8 + r * 8, len(seq), rel)
    return bytes(out)


def _build_synthetic_lnk_cat_and_model(
    *,
    ns_slots,
    p14_eyes,
    p14_mouth,
    p14_hand2,
    p14_hand3,
):
    """Build a synthetic DOA3 cat & model with a complete LNK\\0 + p14[0..3] layout."""
    # Prefix before LNK so morph != 0 and p14 != off (catches wrong base offset bugs!).
    prefix = b"\x00" * 0x40
    lnk_off = len(prefix)
    buf = bytearray(prefix)
    buf.extend(b"\x00" * 0x20)  # LNK header
    lnk_base = len(buf)
    buf.extend(b"\x00" * 40)  # 10 i32 slot pointers

    slot_ptrs = [0] * 10
    for slot, n_s in ns_slots.items():
        if n_s is None:
            continue
        while len(buf) % 4:
            buf.append(0)
        slot_ptrs[slot] = len(buf) - lnk_base
        buf.extend(_pack_lnk_block(n_s))
    struct.pack_into("<10i", buf, lnk_base, *slot_ptrs)

    while len(buf) % 4:
        buf.append(0)
    p14_off = len(buf)
    p14_chunks = [
        _pack_p14_face(*p14_eyes),
        _pack_p14_face(*p14_mouth),
        _pack_p14_hand(*p14_hand2),
        _pack_p14_hand(*p14_hand3),
    ]
    p14_hdr_sz = 4 + 4 * len(p14_chunks)
    p14_body = bytearray(p14_hdr_sz)
    struct.pack_into("<I", p14_body, 0, len(p14_chunks))
    for i, chunk in enumerate(p14_chunks):
        while len(p14_body) % 4:
            p14_body.append(0)
        struct.pack_into("<I", p14_body, 4 + i * 4, len(p14_body))
        p14_body.extend(chunk)
    buf.extend(p14_body)

    # LNK header: magic, version, ..., hdr[5] = p14_off - lnk_off
    buf[lnk_off:lnk_off + 8] = b"LNK\0" + b"0100"
    struct.pack_into("<I", buf, lnk_off + 20, p14_off - lnk_off)

    # op1[1]: map bones 0 (chest), 1 (face), 5 (L hand), 11 (R hand) -> objects 0..3
    op1_map = [-1] * 12
    op1_map[0] = 0
    op1_map[1] = 1
    op1_map[5] = 2
    op1_map[11] = 3
    cat = SimpleNamespace(
        data=bytes(buf),
        morph=lnk_off,
        has_lnk=True,
        op1_buffers={1: op1_map},
    )
    objs = [
        SimpleNamespace(streams=[SimpleNamespace(slot=0, count=2, vertex_offset=0)])
        for _ in range(4)
    ]
    model = SimpleNamespace(objects=objs)
    return cat, model


class Doa3MorphAndApaTests(unittest.TestCase):
    def setUp(self) -> None:
        from tools.doa3_importer import doa3_worker

        self.doa3_worker = doa3_worker

    def test_channels_prepend_neutral_base_pose_for_all_channels(self) -> None:
        doa3_worker = self.doa3_worker
        cat, model = _build_synthetic_lnk_cat_and_model(
            ns_slots={1: 3, 3: 5, 4: 2, 6: 4, 7: 4, 8: 4, 9: 4},
            p14_eyes=(3, [(0, 3), (1, 0), (8, 1), (9, 2)]),
            p14_mouth=(5, [(0, 5), (2, 0), (3, 0), (4, 3), (5, 1), (6, 2), (7, 4)]),
            p14_hand2=(4, [(1, (0, 1, 2)), (10, (3,))]),
            p14_hand3=(4, [(1, (0, 1, 2)), (10, (3,))]),
        )
        chs = {c.index: c for c in doa3_worker._channels(cat, model)}
        self.assertEqual(sorted(chs), [0, 1, 2, 3, 4])
        # DOA4 MPV ch 0 = left hand (bone 11, LNK slot 7); ch 1 = right hand (bone 5, LNK slot 6).
        self.assertEqual(chs[0]._spec["pos_slot"], 7)
        self.assertEqual(chs[1]._spec["pos_slot"], 6)
        self.assertEqual(chs[0].object_index, cat.op1_buffers[1][11])
        self.assertEqual(chs[1].object_index, cat.op1_buffers[1][5])
        # Every channel must put neutral `base` (None) at pose 0!
        self.assertEqual(chs[0]._spec["sample_keys"], [None, 0, 1, 2, 3])
        self.assertEqual(chs[1]._spec["sample_keys"], [None, 0, 1, 2, 3])
        self.assertEqual(chs[2]._spec["sample_keys"], [None, 0, 1, 2])
        self.assertEqual(chs[3]._spec["sample_keys"], [None, 0, 1, 2, 3, 4])
        self.assertEqual(chs[4]._spec["sample_keys"], [None, 0, 1])

        # Verify _scatter(pose 0) writes exact neutral base (not base + delta[0]).
        initial = bytes(64)
        scale = doa3_worker._MORPH_SCALE
        for ci in (0, 1, 2, 3):
            out0 = doa3_worker._scatter(initial, chs[ci], 0)
            p0 = struct.unpack_from("<3f", out0, 0)
            self.assertAlmostEqual(p0[0], 100 * scale, places=6)
            self.assertAlmostEqual(p0[1], 200 * scale, places=6)
            self.assertAlmostEqual(p0[2], 300 * scale, places=6)

            out1 = doa3_worker._scatter(initial, chs[ci], 1)
            p1 = struct.unpack_from("<3f", out1, 0)
            self.assertAlmostEqual(p1[0], 110 * scale, places=6)
            self.assertAlmostEqual(p1[1], 180 * scale, places=6)
            self.assertAlmostEqual(p1[2], 305 * scale, places=6)

    def test_requests_emit_three_apa_tables_hands_eyes_mouth(self) -> None:
        doa3_worker = self.doa3_worker
        cat, _ = _build_synthetic_lnk_cat_and_model(
            ns_slots={1: 3, 3: 5, 4: 2, 6: 13, 7: 13},
            p14_eyes=(3, [(0, 3), (1, 0), (8, 1), (9, 2)]),
            p14_mouth=(5, [(0, 5), (2, 0), (3, 0), (4, 3), (5, 1), (6, 2), (7, 4)]),
            p14_hand2=(13, [(1, (0, 1, 2)), (3, (3, 4, 5)), (4, (6, 7, 8)), (6, (6, 7, 8)), (8, (0, 9)), (10, (10,))]),
            p14_hand3=(13, [(1, (0, 1, 2)), (3, (3, 4, 5)), (4, (6, 7, 8)), (6, (6, 7, 8)), (8, (0, 9)), (10, (10,))]),
        )
        apas = doa3_worker._requests(cat)
        self.assertEqual(len(apas), 3)

        # apa[0]: hands — req 0 -> pose 0, target = seq[-1] + 1, rules op=1/2 with intermediates + 1
        hands = apas[0]
        self.assertEqual(
            hands["mapping"],
            [(0, 0), (1, 3), (3, 6), (4, 9), (6, 9), (8, 10), (10, 11)],
        )
        expected_rows = [
            (3, 2, 1, 2),
            (6, 2, 4, 5),
            (9, 2, 7, 8),
            (10, 1, 1, 0),
        ]
        self.assertEqual(hands["rules"], [(0, expected_rows), (11, expected_rows)])

        # apa[1]: eyes — req 0 -> 0 (open), req 1 & 2 -> 1 (blink/closed), 101 -> 3 (req 9), 102 -> 2 (req 8)
        eyes = apas[1]
        self.assertEqual(eyes["rules"], [])
        self.assertEqual(eyes["mapping"], [(0, 0), (1, 1), (2, 1), (101, 3), (102, 2)])

        # apa[2]: mouth — req 0 & 1 -> 0 (closed), reqs 2..7 shifted +1
        mouth = apas[2]
        self.assertEqual(mouth["rules"], [])
        self.assertEqual(
            mouth["mapping"],
            [(0, 0), (1, 0), (2, 1), (3, 1), (4, 4), (5, 2), (6, 3), (7, 5)],
        )

    def test_kas00_13_vs_14_hand_alignment_and_kas10_p14_3_fallback(self) -> None:
        doa3_worker = self.doa3_worker
        # kas00..05 pattern: slot 6 has 13 deltas (p14[3]), slot 7 has 14 deltas (p14[2])
        p2 = (14, [(1, (0, 1, 2)), (3, (3, 4, 5)), (4, (6, 7, 8)), (8, (0, 9)), (10, (10,)), (13, (11, 12, 13))])
        p3 = (13, [(1, (0, 1, 2)), (3, (3, 4, 5)), (4, (6, 7, 8)), (8, (0, 1, 2)), (10, (9,)), (13, (10, 11, 12))])
        cat_k00, model_k00 = _build_synthetic_lnk_cat_and_model(
            ns_slots={1: 3, 3: 5, 4: 2, 6: 13, 7: 14},
            p14_eyes=(3, [(0, 3), (1, 0)]),
            p14_mouth=(5, [(0, 5), (2, 0)]),
            p14_hand2=p2,
            p14_hand3=p3,
        )
        chs = {c.index: c for c in doa3_worker._channels(cat_k00, model_k00)}
        # ch 0 (left hand, bone 11, slot 7) has 14 deltas; ch 1 (right hand, bone 5, slot 6) padded to 15 poses aligned to p14[2]
        self.assertEqual(chs[0]._spec["sample_keys"], [None, 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13])
        self.assertEqual(chs[1]._spec["sample_keys"], [None, 0, 1, 2, 3, 4, 5, 6, 7, 8, 2, 9, 10, 11, 12])
        hands_k00 = doa3_worker._requests(cat_k00)[0]
        self.assertIn((13, 14), hands_k00["mapping"])
        self.assertIn((8, 10), hands_k00["mapping"])

        # kas10 pattern: slot 6 and slot 7 BOTH have 13 deltas while p14[2].ns == 14 -> must use p14[3]
        cat_k10, model_k10 = _build_synthetic_lnk_cat_and_model(
            ns_slots={1: 3, 3: 5, 4: 2, 6: 13, 7: 13},
            p14_eyes=(3, [(0, 3), (1, 0)]),
            p14_mouth=(5, [(0, 5), (2, 0)]),
            p14_hand2=(14, [(1, (0, 1, 2)), (8, (0, 9)), (10, (10,))]),
            p14_hand3=p3,
        )
        chs10 = {c.index: c for c in doa3_worker._channels(cat_k10, model_k10)}
        self.assertEqual(len(chs10[0]._spec["sample_keys"]), 14)
        self.assertEqual(len(chs10[1]._spec["sample_keys"]), 14)
        hands_k10 = doa3_worker._requests(cat_k10)[0]
        self.assertIn((10, 10), hands_k10["mapping"])
        self.assertIn((13, 13), hands_k10["mapping"])
        for _, pose in hands_k10["mapping"]:
            self.assertLess(pose, 14)

    def test_eye_and_mouth_p14_skips_out_of_bounds_deltas(self) -> None:
        doa3_worker = self.doa3_worker
        # kor02..04 pattern: p14[0].ns == 3, but pos_slot=1 only has 2 deltas (poses 0..2).
        cat, _ = _build_synthetic_lnk_cat_and_model(
            ns_slots={1: 2, 3: 2, 4: 2, 6: 4, 7: 4},
            p14_eyes=(3, [(0, 3), (1, 0), (8, 1), (9, 2)]),
            p14_mouth=(5, [(0, 5), (2, 0), (4, 3)]),
            p14_hand2=(4, [(1, (0, 1, 2))]),
            p14_hand3=(4, [(1, (0, 1, 2))]),
        )
        apas = doa3_worker._requests(cat)
        # req 9 (delta 2) must be omitted because ns1 == 2 -> max valid pose is 2
        self.assertEqual(apas[1]["mapping"], [(0, 0), (1, 1), (2, 1), (102, 2)])
        # req 4 (delta 3) must be omitted because ns3 == 2 -> max valid pose is 2
        self.assertEqual(apas[2]["mapping"], [(0, 0), (1, 0), (2, 1)])

    def test_xpr_adapter_hair_blend_zwrite_and_zero_specular_power(self) -> None:
        doa3_worker = self.doa3_worker
        mat_hair_inner = SimpleNamespace(
            selectors=[1],
            textures=[5],
            flags=0x80000000,
            hide_flag=1,
            cull_flag=0,
            state=0,
            shader_mode=0,
            colors=(1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 0.3, 0.3, 0.3, 0.0, 0.0, 0.0, 0.0, 0.0, 20.0),
        )
        mat_hair_outer = SimpleNamespace(
            selectors=[1],
            textures=[6],
            flags=0x80000000,
            hide_flag=1,
            cull_flag=2,
            state=1,
            shader_mode=0,
            colors=(1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 0.3, 0.3, 0.3, 0.0, 0.0, 0.0, 0.0, 0.0, 20.0),
        )
        mat_zero_pow = SimpleNamespace(
            selectors=[0],
            textures=[7],
            flags=0x80000000,
            hide_flag=0,
            cull_flag=0,
            state=0,
            shader_mode=4,
            colors=(1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 0.8, 0.7, 0.6, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0),
        )
        mat_eye_glossy = SimpleNamespace(
            selectors=[0],
            textures=[8],
            flags=0x80000000,
            hide_flag=0,
            cull_flag=0,
            state=0,
            shader_mode=0,
            colors=(1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 0.0, 0.0, 0.0, 0.0, 0.0, 50.0),
        )
        fake_xpr = SimpleNamespace(
            data=b"",
            payload=0,
            header_size=0,
            vertex_headers=[],
            texture_headers=[],
            textures=[],
            objects=[SimpleNamespace(index=0, materials=[mat_hair_inner, mat_hair_outer, mat_zero_pow, mat_eye_glossy])],
        )
        adapted = doa3_worker._XprAdapter(fake_xpr)
        m0, m1, m2, m3 = adapted.objects[0].materials
        # hide_flag == 1 -> route 1 (alpha blend ON)
        self.assertEqual(m0.flags & 7, 1)
        self.assertEqual(m0.state & 8, 0)
        # hide_flag == 1 + cull_flag == 2 + state == 1 -> blend ON, zwrite OFF (bit 8), cull bit 1 preserved
        self.assertEqual(m1.flags & 7, 1)
        self.assertEqual(m1.state & 8, 8)
        self.assertEqual(m1.state & 3, 1)
        # pow == 0.0 on non-eye material -> specular zeroed, pow = 1.0 (no pow(x, 0) == 1 flood)
        self.assertEqual(m2.colors[8:12], (0.0, 0.0, 0.0, 0.0))
        self.assertEqual(m2.colors[16], 1.0)
        # positive pow preserved cleanly
        self.assertEqual(m3.colors[8:11], (1.0, 1.0, 1.0))
        self.assertEqual(m3.colors[16], 50.0)

    def test_normalize_eye_specular_power_sets_50_only_on_eye_objects(self) -> None:
        doa3_worker = self.doa3_worker
        xb = bytearray(0x100)
        eye_mat = SimpleNamespace(
            offset=0x00,
            colors=(1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 0.9, 0.9, 0.9, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0),
        )
        body_mat = SimpleNamespace(
            offset=0x80,
            colors=(1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 0.5, 0.4, 0.3, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0),
        )
        struct.pack_into("<17f", xb, eye_mat.offset + 0x24, *eye_mat.colors)
        struct.pack_into("<17f", xb, body_mat.offset + 0x24, *body_mat.colors)
        fake_xpr = SimpleNamespace(
            objects=[
                SimpleNamespace(index=0, materials=[body_mat]),
                SimpleNamespace(index=6, materials=[eye_mat]),
            ]
        )
        fake_cat = SimpleNamespace(op1_buffers={2: [6]})
        doa3_worker._normalize_eye_specular_power(xb, fake_xpr, fake_cat)
        # Eye object gets pow=50.0 at mat+0x64; body object stays 0.0 (zeroed later by _XprAdapter)
        self.assertAlmostEqual(struct.unpack_from("<f", xb, eye_mat.offset + 0x64)[0], 50.0, places=5)
        self.assertAlmostEqual(struct.unpack_from("<f", xb, body_mat.offset + 0x64)[0], 0.0, places=5)

    def test_xpr_adapter_reversed_winding_cull_and_near_one_opacity(self) -> None:
        doa3_worker = self.doa3_worker
        mat_ccw_hair = SimpleNamespace(
            selectors=[1],
            textures=[3],
            flags=0x80000000,
            hide_flag=1,
            cull_flag=0,
            state=1,
            shader_mode=0,
            draws=[(0, 0, 5, 0x901)],
            colors=(1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 0.2, 0.2, 0.2, 0.0, 0.0, 0.0, 0.0, 0.0, 20.0),
        )
        mat_cw_cloth = SimpleNamespace(
            selectors=[0],
            textures=[4],
            flags=0x80000000,
            hide_flag=0,
            cull_flag=2,
            state=1,
            shader_mode=0,
            draws=[(0, 0, 5, 0x900)],
            colors=(1.0, 1.0, 1.0, 0.9999993, 1.0, 1.0, 1.0, 1.0, 0.2, 0.2, 0.2, 0.0, 0.0, 0.0, 0.0, 0.0, 20.0),
        )
        mat_translucent = SimpleNamespace(
            selectors=[1],
            textures=[5],
            flags=0x80000000,
            hide_flag=1,
            cull_flag=0,
            state=0,
            shader_mode=0,
            draws=[(0, 0, 5, 0)],
            colors=(1.0, 1.0, 1.0, 0.97, 1.0, 1.0, 1.0, 1.0, 0.2, 0.2, 0.2, 0.0, 0.0, 0.0, 0.0, 0.0, 20.0),
        )
        fake_xpr = SimpleNamespace(
            data=b"",
            payload=0,
            header_size=0,
            vertex_headers=[],
            texture_headers=[],
            textures=[],
            objects=[SimpleNamespace(index=0, materials=[mat_ccw_hair, mat_cw_cloth, mat_translucent])],
        )
        adapted = doa3_worker._XprAdapter(fake_xpr)
        m_ccw, m_cw, m_trans = adapted.objects[0].materials
        # 0x901 (GL_CCW) -> DOA2U state 2 (DOA4 cull=1) instead of culling front faces
        self.assertEqual(m_ccw.state & 3, 2)
        self.assertEqual(m_ccw.flags & 7, 1)
        # 0x900 (GL_CW) -> stays state 1 (DOA4 cull=2) with zwrite bit 8 preserved; near-1.0 alpha snapped to 1.0
        self.assertEqual(m_cw.state & 3, 1)
        self.assertEqual(m_cw.state & 8, 8)
        self.assertEqual(m_cw.colors[3], 1.0)
        # Genuine translucency preserved
        self.assertAlmostEqual(m_trans.colors[3], 0.97, places=5)

    def test_normalize_material_colors_scales_non_eye_specular_and_clamps_ambient(self) -> None:
        doa3_worker = self.doa3_worker
        xb = bytearray(0x180)
        face_mat = SimpleNamespace(
            offset=0x00,
            colors=(1.1, 1.1, 1.1, 0.9999993, 1.3, 1.15, 1.1, 1.0, 0.8, 0.6, 0.4, 0.0, 0.0, 0.0, 0.0, 0.0, 10.0),
        )
        eye_mat = SimpleNamespace(
            offset=0x80,
            colors=(1.0, 1.0, 1.0, 1.0, 1.2, 1.0, 1.0, 1.0, 0.8, 0.8, 1.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0),
        )
        struct.pack_into("<17f", xb, face_mat.offset + 0x24, *face_mat.colors)
        struct.pack_into("<17f", xb, eye_mat.offset + 0x24, *eye_mat.colors)
        fake_xpr = SimpleNamespace(
            objects=[
                SimpleNamespace(index=1, materials=[face_mat]),
                SimpleNamespace(index=6, materials=[eye_mat]),
            ]
        )
        fake_cat = SimpleNamespace(op1_buffers={2: [6]})
        doa3_worker._normalize_doa3_material_colors(xb, fake_xpr, fake_cat)
        f_cols = struct.unpack_from("<17f", xb, face_mat.offset + 0x24)
        e_cols = struct.unpack_from("<17f", xb, eye_mat.offset + 0x24)
        # Non-eye: alpha snapped to 1.0, ambient clamped <= 1.0, specular scaled by 0.5, pow preserved
        self.assertEqual(f_cols[3], 1.0)
        self.assertEqual(tuple(round(c, 4) for c in f_cols[4:7]), (1.0, 1.0, 1.0))
        self.assertEqual(tuple(round(c, 4) for c in f_cols[8:11]), (0.4, 0.3, 0.2))
        self.assertAlmostEqual(f_cols[16], 10.0, places=5)
        # Eye: ambient clamped <= 1.0, specular NOT halved (keeps catchlight), pow 0.0 -> 50.0
        self.assertEqual(tuple(round(c, 4) for c in e_cols[4:7]), (1.0, 1.0, 1.0))
        self.assertEqual(tuple(round(c, 4) for c in e_cols[8:11]), (0.8, 0.8, 1.0))
        self.assertAlmostEqual(e_cols[16], 50.0, places=5)

    def test_normalize_tag1_extra_frame_bone_remaps_255_to_128(self) -> None:
        doa3_worker = self.doa3_worker
        cb = bytearray(0x40)
        cb[0x00:0x04] = bytes((2, 255, 0, 1))
        cb[0x10:0x14] = bytes((9, 1, 0, 1))
        cb[0x20:0x24] = bytes((3, 2, 7, 1))
        fake_cat = SimpleNamespace(
            directory=[
                {"tag": 1, "offset": 0x00},
                {"tag": 1, "offset": 0x10},
                {"tag": 1, "offset": 0x20},
            ]
        )
        doa3_worker._normalize_tag1_extra_frame_bone(cb, fake_cat)
        self.assertEqual(cb[0x01], 128)
        self.assertEqual(cb[0x11], 1)
        self.assertEqual(cb[0x21], 2)

    def test_apply_asset_head_offset_shifts_bas01_head_only(self) -> None:
        doa3_worker = self.doa3_worker
        xb = bytearray(96)
        # Vertex 0 (head, obj=2): pos=(0.0, 0.1645, 0.1617), nrm=(0, 0, 1), uv=(0.5, 0.5)
        struct.pack_into("<8f", xb, 0, 0.0, 0.1645, 0.1617, 0.0, 0.0, 1.0, 0.5, 0.5)
        # Vertex 1 (body, obj=0): pos=(0.0, 0.2, 0.0), nrm=(0, 1, 0), uv=(0.0, 0.0)
        struct.pack_into("<8f", xb, 32, 0.0, 0.2, 0.0, 0.0, 1.0, 0.0, 0.0, 0.0)
        # Vertex 2 (eye, obj=8): pos=(0.01, 0.0, 0.014), nrm=(0, 0, 1), uv=(0.5, 0.5)
        struct.pack_into("<8f", xb, 64, 0.01, 0.0, 0.014, 0.0, 0.0, 1.0, 0.5, 0.5)
        fake_xpr = SimpleNamespace(
            objects=[
                SimpleNamespace(index=0, streams=[SimpleNamespace(count=1, vertex_offset=32, stride=32)]),
                SimpleNamespace(index=2, streams=[SimpleNamespace(count=1, vertex_offset=0, stride=32)]),
                SimpleNamespace(index=8, streams=[SimpleNamespace(count=1, vertex_offset=64, stride=32)]),
            ]
        )
        fake_cat = SimpleNamespace(op1_buffers={1: [0, 2], 2: [8]}, has_lnk=False, morph=0)
        xb_other = bytearray(xb)
        doa3_worker._apply_asset_head_offset(xb_other, None, fake_xpr, fake_cat, "bas00")
        self.assertEqual(xb_other, xb)

        doa3_worker._apply_asset_head_offset(xb, None, fake_xpr, fake_cat, "bas01")
        v_head = struct.unpack_from("<8f", xb, 0)
        v_body = struct.unpack_from("<8f", xb, 32)
        v_eye = struct.unpack_from("<8f", xb, 64)
        self.assertAlmostEqual(v_head[0], 0.0, places=5)
        self.assertAlmostEqual(v_head[1], 0.1860, places=5)
        self.assertAlmostEqual(v_head[2], 0.1617, places=5)
        self.assertEqual(v_head[3:], (0.0, 0.0, 1.0, 0.5, 0.5))
        self.assertAlmostEqual(v_body[1], 0.2, places=5)
        self.assertAlmostEqual(v_eye[1], 0.0, places=5)

    def test_batch_worker_variants_and_cli_probe_exe(self) -> None:
        from tools.doa3_importer import batch_worker, cli

        sample_src = (
            "def main():\n"
            "    verts = [[0.0, 0.0, 0.0]]\n"
            "    delta = 0.0\n"
            "    verts[:, :3] += delta\n"
            "    commands = []\n"
            "    shadows = []\n"
            "    if shadows:\n"
            "        commands.append(4)\n"
            "        for s in shadows:\n"
            "            commands.append(s)\n"
            "    return commands\n"
        )
        variants = batch_worker.build_doa3_body_writer_variants(
            sample_src, "doa2u_body_writer.py", doa3_worker_mod=self.doa3_worker
        )
        self.assertEqual(set(variants.keys()), {"editor", "pivot"})
        self.assertTrue(callable(variants["editor"].main))
        self.assertTrue(callable(variants["pivot"].main))

        with self.assertRaises(self.doa3_worker.PivotRefused):
            batch_worker.build_doa3_body_writer_variants(
                "def main():\n    pass\n", "doa2u_body_writer.py", doa3_worker_mod=self.doa3_worker
            )

        args = cli.parser().parse_args(
            [
                "import",
                "--user-data", "ud",
                "--engine", "eng",
                "--game", "game",
                "--doa3", "doa3",
                "--probe-exe", "/tmp/dead_or_alive_4",
            ]
        )
        self.assertEqual(args.probe_exe, "/tmp/dead_or_alive_4")

    def test_convert_routes_pooled_unified_pool(self) -> None:
        from tools.doa3_importer import convert
        tmp = tempfile.mkdtemp(prefix="doa3_pool_test_")
        try:
            fake_batch = os.path.join(tmp, "fake_batch.py")
            with open(fake_batch, "w", encoding="utf-8") as fh:
                fh.write(
                    "import json, os, sys\n"
                    "for line in sys.stdin:\n"
                    "    line = line.strip()\n"
                    "    if not line:\n"
                    "        continue\n"
                    "    req = json.loads(line)\n"
                    "    with open(req['recipe_path'], encoding='utf-8') as rf:\n"
                    "        spec = json.load(rf)\n"
                    "    tgt = spec['target']['asset']\n"
                    "    rt = os.path.join(req['build_dir'], 'runtime')\n"
                    "    os.makedirs(rt, exist_ok=True)\n"
                    "    with open(os.path.join(rt, 'package.json'), 'w', encoding='utf-8') as pf:\n"
                    "        json.dump({'upper_arm_frame': 'whole_arm'}, pf)\n"
                    "    for name in (tgt + '.tpr', tgt + '.cat', 'doa2u-surface.bin'):\n"
                    "        with open(os.path.join(rt, name), 'wb') as of:\n"
                    "            of.write((req['route'] + ':' + str(os.getpid())).encode())\n"
                    "    with open(req['log_path'], 'w', encoding='utf-8') as lf:\n"
                    "        lf.write('ok\\n')\n"
                    "    sys.stdout.write(json.dumps({'exit_code': 0, 'error': None}) + '\\n')\n"
                    "    sys.stdout.flush()\n"
                )
            eng = os.path.join(tmp, "engine")
            internal = os.path.join(eng, "_internal")
            py_dir = os.path.join(internal, "python")
            os.makedirs(py_dir, exist_ok=True)
            with open(os.path.join(eng, "DOA4CharacterEditor.exe"), "wb") as fh:
                fh.write(b"MZ")
            with open(os.path.join(internal, "package.json"), "w", encoding="utf-8") as fh:
                json.dump({"name": "test"}, fh)
            with open(os.path.join(internal, "engine.zip"), "wb") as fh:
                fh.write(b"PK\x05\x06" + b"\x00" * 18)
            with open(os.path.join(py_dir, "python.exe"), "wb") as fh:
                fh.write(b"MZ")
            game_dir = os.path.join(tmp, "game")
            os.makedirs(game_dir, exist_ok=True)
            xex_bytes = b"SYNTHETIC_DOA4_DEFAULT_XEX"
            with open(os.path.join(game_dir, "default.xex"), "wb") as fh:
                fh.write(xex_bytes)
            for afs_name in ("chrone.afs", "chrtwo.afs", "chrthree.afs"):
                with open(os.path.join(game_dir, afs_name), "wb") as fh:
                    fh.write(b"AFS\0" + afs_name.encode("ascii"))
            doa3_dir = os.path.join(tmp, "doa3")
            os.makedirs(doa3_dir, exist_ok=True)
            xbe = os.path.join(doa3_dir, "Default.xbe")
            with open(xbe, "wb") as fh:
                fh.write(b"XBEH")
            with open(os.path.join(doa3_dir, "loadfile.afs"), "wb") as fh:
                fh.write(_build_minimal_afs())
            pins = {
                _sha256_bytes(xex_bytes): {"key": "rev1", "label": "DOA4 Rev 1 Synthetic", "templates_verified": True}
            }
            r_ed = _recipe("tin00", 2, "tin00")
            r_piv = _recipe("kas00", 5, "kas00")

            orig_batch_cmd = convert.default_batch_command
            try:
                convert.default_batch_command = lambda _py: [sys.executable, fake_batch]
                reports = convert.convert_routes(
                    {"editor": [r_ed], "pivot": [r_piv]},
                    engine_dir=eng,
                    cache_root=os.path.join(tmp, "cache"),
                    game_dir=game_dir,
                    doa3_dir=doa3_dir,
                    source_executable=xbe,
                    doa4_pins=pins,
                    max_parallel=1,
                    slot_cap=1,
                    use_pool=True,
                )
            finally:
                convert.default_batch_command = orig_batch_cmd

            self.assertEqual(reports["editor"]["totals"]["ok"], 1)
            self.assertEqual(reports["pivot"]["totals"]["ok"], 1)
            with open(reports["editor"]["recipes"][0]["outputs"]["runtime/doa2u-surface.bin"], "rb") as fh:
                ed_surf = fh.read()
            with open(reports["pivot"]["recipes"][0]["outputs"]["runtime/doa2u-surface.bin"], "rb") as fh:
                piv_surf = fh.read()
            # Both routes served by the SAME persistent worker PID in max_parallel=1 mode!
            self.assertTrue(ed_surf.startswith(b"editor:"))
            self.assertTrue(piv_surf.startswith(b"pivot:"))
            self.assertEqual(ed_surf.split(b":", 1)[1], piv_surf.split(b":", 1)[1])
        finally:
            shutil.rmtree(tmp, ignore_errors=True)

    def test_apply_ayane_neck_seam_blend_feathers_top_and_preserves_chest_seam(self) -> None:
        try:
            import numpy as np
        except ImportError:
            self.skipTest("numpy not installed")
        doa3_worker = self.doa3_worker

        w_n, h_n = 16, 64
        w_h, h_h = 4, 4
        neck_init = np.zeros((h_n, w_n, 4), dtype=np.uint8)
        neck_init[:, :, :3] = (252, 201, 167)
        neck_init[:, :, 3] = 255
        head_init = np.zeros((h_h, w_h, 4), dtype=np.uint8)
        head_init[:, :, :3] = (244, 193, 162)
        head_init[:, :, 3] = 255

        neck_dxt1 = doa3_worker._encode_dxt1_level(neck_init)
        head_dxt1 = doa3_worker._encode_dxt1_level(head_init)
        xb = bytearray(neck_dxt1 + head_dxt1)
        orig_neck_dxt1 = bytes(neck_dxt1)

        tex_neck = SimpleNamespace(format=0x0C, width=w_n, height=h_n, mipmaps=1, data_offset=0)
        tex_head = SimpleNamespace(format=0x0C, width=w_h, height=h_h, mipmaps=1, data_offset=len(neck_dxt1))

        # Four seam vertices shared between head and neck at v=0.25, plus four lower chest-seam verts at v=0.80.
        seam_pts = [
            ((0.0, 0.03, -0.03), (0.0, 0.0, -1.0), (0.0, 0.25)),
            ((-0.04, 0.03, 0.0), (-1.0, 0.0, 0.0), (0.25, 0.25)),
            ((0.0, 0.03, 0.05), (0.0, 0.0, 1.0), (0.50, 0.25)),
            ((0.04, 0.03, 0.0), (1.0, 0.0, 0.0), (0.75, 0.25)),
        ]
        chest_pts = [
            ((0.0, -0.01, -0.03), (0.0, 0.0, -1.0), (0.0, 0.80)),
            ((-0.04, -0.01, 0.0), (-1.0, 0.0, 0.0), (0.25, 0.80)),
            ((0.0, -0.01, 0.05), (0.0, 0.0, 1.0), (0.50, 0.80)),
            ((0.04, -0.01, 0.0), (1.0, 0.0, 0.0), (0.75, 0.80)),
        ]
        head_stream = SimpleNamespace(tag="head")
        neck_stream = SimpleNamespace(tag="neck")
        fake_xpr = SimpleNamespace(
            textures=[tex_neck, tex_head],
            objects=[
                SimpleNamespace(
                    index=0,
                    materials=[SimpleNamespace(textures=[0]), SimpleNamespace(textures=[1])],
                    streams=[head_stream],
                ),
                SimpleNamespace(
                    index=1,
                    materials=[SimpleNamespace(textures=[0])],
                    streams=[neck_stream],
                ),
            ],
            vertices=lambda s: seam_pts if s.tag == "head" else (seam_pts + chest_pts),
        )
        fake_cat = SimpleNamespace(
            joints=[{"object": 1, "bone1": 1, "bone2": 0}],
            banks=[{"pairs": [{"selector": 1, "object": 0}]}],
        )

        doa3_worker._apply_ayane_neck_seam_blend(xb, fake_xpr, fake_cat)

        out_rgba = doa3_worker._decode_dxt1_rgba(bytes(xb[:len(neck_dxt1)]), w_n, h_n)
        head_rgba = doa3_worker._decode_dxt1_rgba(head_dxt1, w_h, h_h)
        target_rgb = head_rgba[0, 0, :3].astype(int)
        # Seam row (y = 16 -> v = 0.25) matches head mat[1] RGB cleanly.
        seam_rgb = out_rgba[16, 8, :3].astype(int)
        self.assertLessEqual(int(np.max(np.abs(seam_rgb - target_rgb))), 1)
        # Mid-neck transition row (y = 34 -> v = 0.54, dv = 0.29) sits strictly between head and body skin tones.
        mid_rgb = out_rgba[34, 8, :3].astype(int)
        self.assertGreater(mid_rgb[0], target_rgb[0])
        self.assertLess(mid_rgb[0], 252)
        # Lower chest-seam DXT1 rows (y >= 48 -> v >= 0.75) remain bit-identical to original DXT1 blocks.
        row_bytes = (w_n // 4) * 8
        self.assertEqual(bytes(xb[12 * row_bytes:len(neck_dxt1)]), orig_neck_dxt1[12 * row_bytes:])

    def test_apply_ayane_neck_spline_polish_remaps_weights_preserves_rest_pose_and_prevents_fold(self) -> None:
        try:
            import numpy as np
        except ImportError:
            self.skipTest("numpy not installed")
        doa3_worker = self.doa3_worker

        # Build a synthetic J(1,0) neck joint matching aya02's topology:
        # v0: w=0 chin seam, v1: w=16 chest seam, v2: w=8 front-side, v3: w=13 front-throat.
        t_rest = np.array([0.0, -0.2875, 0.03], dtype=np.float64)
        rel_rest = np.eye(4, dtype=np.float64)
        rel_rest[:3, 3] = t_rest
        raw = [
            np.array([1.0, 0.0, 0.0]), np.array([1.0, 0.0, 0.0]),
            np.array([0.0, 1.0, 0.0]), np.array([0.0, 1.0, 0.0]),
            np.array([0.0, 0.0, 1.0]), np.array([0.0, 0.0, 1.0]),
            np.array([0.0, 0.0262, 0.01652]),
            np.array([0.0, 0.28914, -0.01406]),
            np.array([0.0, 0.28914, -0.01406]),
            np.array([0.0, 0.0262, 0.01652]),
        ]
        rest_verts = [
            (np.array([0.0, 0.0116, 0.0519]), np.array([0.0, -0.393, 0.920])),   # v0: w=0 chin
            (np.array([0.0, -0.0120, 0.0514]), np.array([0.0, 0.294, 0.956])),   # v1: w=16 chest
            (np.array([0.0296, 0.0131, 0.0340]), np.array([0.672, 0.171, 0.720])),  # v2: w=8 front-side
            (np.array([0.0079, 0.0043, 0.0496]), np.array([0.270, -0.132, 0.954])),  # v3: w=13 throat
        ]
        xb = bytearray(4 * 32)
        for vi, (rp, rn) in enumerate(rest_verts):
            rn_u = rn / np.linalg.norm(rn)
            struct.pack_into("<8f", xb, vi * 32, *rp.tolist(), *rn_u.tolist(), 0.5, 0.5)

        # Build CAT joint vertex table (10 controls * 16B + 3 records * 32B) and pattern table.
        verts_off = 0x40
        pat_off = 0x160
        cb = bytearray(0x200)
        for ci, c in enumerate(raw):
            struct.pack_into("<3f", cb, verts_off + ci * 16, *c.tolist())

        # Encode records in their original spline frames (w=16 for v1, w=8 for v2, w=13 for v3).
        orig_specs = [(16, 1), (8, 2), (13, 3)]
        p_cur = pat_off
        v_cur = verts_off + 160
        w_offsets = []
        rec_offsets = []
        for gw, vi in orig_specs:
            w_offsets.append(p_cur)
            struct.pack_into("<4I", cb, p_cur, gw, vi * 32, 0xFFFFFFFF, 0xFFFFFFFF)
            p_cur += 16
            f_rest = doa3_worker._eval_spline_frame(raw, rel_rest, gw)
            f_inv = np.linalg.inv(f_rest)
            rp, rn = rest_verts[vi]
            rn_u = rn / np.linalg.norm(rn)
            p0 = f_inv[:3, :3] @ rp + f_inv[:3, 3]
            n0 = f_inv[:3, :3] @ rn_u
            rec_offsets.append(v_cur)
            struct.pack_into("<3f", cb, v_cur, *p0.tolist())
            struct.pack_into("<3f", cb, v_cur + 16, *n0.tolist())
            v_cur += 32
        struct.pack_into("<I", cb, p_cur, 0)

        fake_xpr = SimpleNamespace(
            objects=[SimpleNamespace(index=0, streams=[SimpleNamespace(slot=0, stride=32, count=4, vertex_offset=0)])]
        )
        fake_cat = SimpleNamespace(
            joints=[{"object": 0, "bone1": 1, "bone2": 0, "vertices": verts_off, "pattern": pat_off}]
        )

        # Non-Ayane assets must be left untouched.
        xb_noop, cb_noop = bytearray(xb), bytearray(cb)
        doa3_worker._apply_ayane_neck_spline_polish(xb_noop, cb_noop, fake_xpr, fake_cat, "kas00")
        self.assertEqual(xb_noop, xb)
        self.assertEqual(cb_noop, cb)

        doa3_worker._apply_ayane_neck_spline_polish(xb, cb, fake_xpr, fake_cat, "aya02")

        # Weights remapped: 16 unchanged, 8 -> 5, 13 -> 6.
        new_weights = [struct.unpack_from("<I", cb, off)[0] for off in w_offsets]
        self.assertEqual(new_weights, [16, 5, 6])

        # Rest-pose positions remain exact (< 1e-5 m) after re-expressing records in the new frames.
        for gw, vi, roff in zip(new_weights, [1, 2, 3], rec_offsets):
            f_new = doa3_worker._eval_spline_frame(raw, rel_rest, gw)
            p0 = np.array(struct.unpack_from("<3f", cb, roff), dtype=np.float64)
            n0 = np.array(struct.unpack_from("<3f", cb, roff + 16), dtype=np.float64)
            ep = f_new[:3, :3] @ p0 + f_new[:3, 3]
            self.assertLess(float(np.linalg.norm(ep - rest_verts[vi][0])), 1e-5)
            # Rest-pose vertex normal in xb stays synced with the damped spline record normal.
            xb_n = np.array(struct.unpack_from("<3f", xb, vi * 32 + 12), dtype=np.float64)
            en = f_new[:3, :3] @ n0
            self.assertGreater(float(np.dot(xb_n, en)), 0.99999)

        # w=0 chin seam and w=16 chest seam normals in xb are untouched; w=8->5 front-side ny damped to ~+0.02.
        v0_n = struct.unpack_from("<3f", xb, 0 * 32 + 12)
        v1_n = struct.unpack_from("<3f", xb, 1 * 32 + 12)
        v2_n = struct.unpack_from("<3f", xb, 2 * 32 + 12)
        self.assertAlmostEqual(v0_n[1], -0.393 / float(np.linalg.norm(rest_verts[0][1])), places=5)
        self.assertAlmostEqual(v1_n[1], 0.294 / float(np.linalg.norm(rest_verts[1][1])), places=5)
        self.assertAlmostEqual(v2_n[1], 0.021, delta=0.01)

        # Under 20 deg chin-down pitch, remapped throat vertex v3 stays below w=0 chin seam v0
        # (no inversion fold; original w=13 inverted by -7.6mm at 20 deg and -3.2mm at 14 deg).
        import math
        rad = math.radians(20.0)
        rx = np.array([[1, 0, 0], [0, math.cos(rad), -math.sin(rad)], [0, math.sin(rad), math.cos(rad)]])
        m1 = np.eye(4); m1[:3, :3] = rx; m1[:3, 3] = -t_rest
        rel_pose = np.linalg.inv(m1)
        f_pose_v3 = doa3_worker._eval_spline_frame(raw, rel_pose, 6)
        p0_v3 = np.array(struct.unpack_from("<3f", cb, rec_offsets[2]), dtype=np.float64)
        v0_world = (rx @ rest_verts[0][0]) - t_rest
        v3_world = (rx @ (f_pose_v3[:3, :3] @ p0_v3 + f_pose_v3[:3, 3])) - t_rest
        self.assertLess(v3_world[1], v0_world[1])

    def test_normalize_paired_hair_culling_preserves_zwrite(self):
        from tools.doa3_importer import doa3_worker

        # Build synthetic XPR buffer with 3 objects:
        # obj 0: head/inner hair (opaque mat0 hide=0 state=1; hair mat1 hide=1 state=0x11; hair mat2 hide=1 state=0), center (0, 0.1, 0)
        # obj 1: coplanar outer hair shell (mat3 hide=1 cull=2), center (0, 0.1 + 6.7e-8, 0)
        # obj 2: separate ribbon 10cm away (mat4 hide=1 cull=2), center (0, -0.1, 0)
        xb = bytearray(512)
        verts_by_obj = [
            [(0.0, 0.0, 0.0), (0.0, 0.2, 0.0)],
            [(0.0, 6.7e-8, 0.0), (0.0, 0.2 + 6.7e-8, 0.0)],
            [(0.0, -0.2, 0.0), (0.0, 0.0, 0.0)],
        ]
        for oi, pts in enumerate(verts_by_obj):
            for vi, p in enumerate(pts):
                struct.pack_into("<3f", xb, oi * 64 + vi * 32, *p)
        # Material headers at offsets 256, 288, 320, 352, 384 (hide_flag at +8, cull_flag at +10, state at +12)
        mat_specs = [
            (256, 0, 0, 0x01),  # obj 0 opaque face with culling (must stay untouched)
            (288, 1, 0, 0x11),  # obj 0 alpha hair with one-sided cull (cull bits cleared -> 0x10, cull_flag stays 0!)
            (320, 1, 0, 0x00),  # obj 0 alpha hair already double-sided (must stay cull_flag=0, state=0)
            (352, 1, 2, 0x00),  # obj 1 outer hair shell
            (384, 1, 2, 0x00),  # obj 2 distant ribbon
        ]
        for off, hf, cf, st in mat_specs:
            struct.pack_into("<2HI", xb, off + 8, hf, cf, st)

        fake_xpr = SimpleNamespace(
            objects=[
                SimpleNamespace(
                    index=0,
                    streams=[SimpleNamespace(slot=0, stride=32, count=2, vertex_offset=0)],
                    materials=[
                        SimpleNamespace(offset=256, hide_flag=0, cull_flag=0, state=0x01),
                        SimpleNamespace(offset=288, hide_flag=1, cull_flag=0, state=0x11),
                        SimpleNamespace(offset=320, hide_flag=1, cull_flag=0, state=0x00),
                    ],
                ),
                SimpleNamespace(
                    index=1,
                    streams=[SimpleNamespace(slot=0, stride=32, count=2, vertex_offset=64)],
                    materials=[SimpleNamespace(offset=352, hide_flag=1, cull_flag=2, state=0x00)],
                ),
                SimpleNamespace(
                    index=2,
                    streams=[SimpleNamespace(slot=0, stride=32, count=2, vertex_offset=128)],
                    materials=[SimpleNamespace(offset=384, hide_flag=1, cull_flag=2, state=0x00)],
                ),
            ]
        )

        # Synthetic CAT with 2 Tag-1 chains: chain 0 pairs (0 -> 1, coplanar), chain 1 pairs (0 -> 2, 20cm apart)
        cb = bytearray(128)
        cb[3] = 1   # chain 0 active
        cb[35] = 1  # chain 1 active
        struct.pack_into("<hH", cb, 64, -2, 0)
        struct.pack_into("<hH", cb, 68, -2, 1)
        struct.pack_into("<hH", cb, 72, -2, 0)
        struct.pack_into("<hH", cb, 76, -2, 2)

        class _FakeChain:
            @staticmethod
            def read(_cat, off):
                return SimpleNamespace(mode=1, source_offset=off)

        def _fake_bindings(_cat, ch):
            if ch.source_offset == 0:
                return [(64, 0, 0, 0, 0), (68, 0, 0, 0, 0)]
            return [(72, 0, 0, 0, 0), (76, 0, 0, 0, 0)]

        # First test ONLY the distant pair (0 -> 2): must NOT patch obj 0!
        cat_distant = SimpleNamespace(data=bytes(cb), directory=[{"tag": 1, "offset": 32}])
        xb_dist = bytearray(xb)
        paired_dist = doa3_worker._normalize_paired_hair_culling(
            xb_dist, fake_xpr, cat_distant, chain_cls=_FakeChain, bindings_fn=_fake_bindings
        )
        self.assertEqual(paired_dist, set())
        self.assertEqual(struct.unpack_from("<H", xb_dist, 288 + 10)[0], 0)
        self.assertEqual(struct.unpack_from("<I", xb_dist, 288 + 12)[0], 0x11)

        # Now test with the coplanar pair (0 -> 1):
        # - opaque mat0 (256): untouched (cull_flag=0, state=0x01)
        # - hair mat1 (288): cull_flag MUST stay 0 (zwrite=1 preserved!), cull bits cleared (0x11 -> 0x10)
        # - hair mat2 (320): cull_flag stays 0, state stays 0
        cat_both = SimpleNamespace(
            data=bytes(cb),
            directory=[{"tag": 1, "offset": 0}, {"tag": 1, "offset": 32}],
        )
        paired = doa3_worker._normalize_paired_hair_culling(
            xb, fake_xpr, cat_both, chain_cls=_FakeChain, bindings_fn=_fake_bindings
        )
        self.assertEqual(paired, {(0, 1)})
        self.assertEqual(struct.unpack_from("<HI", xb, 256 + 10), (0, 0x01))
        self.assertEqual(struct.unpack_from("<HI", xb, 288 + 10), (0, 0x10))
        self.assertEqual(struct.unpack_from("<HI", xb, 320 + 10), (0, 0x00))

    def test_sync_coplanar_pass8_sort_centers(self):
        from tools.doa3_importer import doa3_worker

        def make_info(pass_mask, center):
            b = bytearray(144)
            struct.pack_into(">I", b, 0x4C, pass_mask)
            struct.pack_into(">3f", b, 96, *center)
            struct.pack_into(">3f", b, 112, *center)
            return bytes(b)

        c_main = (-0.003802206, 0.105363679, -0.009807553)
        c_alt_skewed = (-0.003802206, 0.105363612, -0.009807553)  # 67.1 nm Y delta (kte00)
        c_far = (-0.00448, 0.09839367, -0.00983)                  # 7 mm away (separate Pass-8 obj)
        c_opaque = (-0.003802206, 0.105363620, -0.009807553)      # Pass-2 only (must stay untouched)

        repl = {
            1: (b"g1", make_info(0xA, c_main)),
            2: (b"g2", make_info(0x2, c_opaque)),
            33: (b"g33", make_info(0x8, c_alt_skewed)),
            37: (b"g37", make_info(0xA, c_far)),
        }
        out = doa3_worker._sync_coplanar_pass8_sort_centers(repl)
        # OBJ 33 center at +0x60 and +0x70 now bit-for-bit matches OBJ 1
        self.assertEqual(out[33][1][96:108], out[1][1][96:108])
        self.assertEqual(out[33][1][112:124], out[1][1][96:108])
        # Pass-2 OBJ 2 and distant Pass-8 OBJ 37 remain unchanged
        self.assertEqual(out[2][1][96:108], repl[2][1][96:108])
        self.assertEqual(out[37][1][96:108], repl[37][1][96:108])

    def test_normalize_leifang_braid_tip_zwrite(self):
        from tools.doa3_importer import doa3_worker

        # Synthetic head object with 2 hide_flag=1 materials:
        # mat0: bangs at Y=[+0.12, +0.20] (must keep cull_flag=0 / zwrite=1 and state=0)
        # mat1: hanging braid tip at Y=[-0.045, +0.012] with 2 sub-strips (even strip + odd strip
        # whose stitched parity yields inward winding until reordered to outward winding):
        # must become cull_flag=2 (zwrite=0), state & 3 == 1 (cull=2), and all triangles +dot(fn, vn).
        xb = bytearray(1024)
        # Vertices (stride 32: pos <3f at +0, normal <3f at +12):
        # Strip A (len 4, even): outward (+Z normal) when started at parity 1 (inward at parity 0)
        #   v0=(0, -0.04, 0), v1=(0, 0.01, 0), v2=(0.02, -0.04, 0), v3=(0.02, 0.01, 0), n=(0,0,1)
        #   tri0 (v0,v1,v2): (0,0.05,0)x(0.02,0,0) = (0,0,-0.001) -> negative at parity 0, positive at parity 1!
        # Strip B (len 3, odd): v4=(0.04, -0.04, 0), v5=(0.06, -0.04, 0), v6=(0.04, 0.01, 0), n=(0,0,1)
        #   tri0 (v4,v5,v6): (0.02,0,0)x(0,0.05,0) = (0,0,+0.001) -> positive at parity 0!
        # Bangs verts: v7=(0, 0.12, 0.08), v8=(0, 0.20, 0.08)
        verts = [
            ((0.00, -0.04, 0.0), (0.0, 0.0, 1.0)),
            ((0.00,  0.01, 0.0), (0.0, 0.0, 1.0)),
            ((0.02, -0.04, 0.0), (0.0, 0.0, 1.0)),
            ((0.02,  0.01, 0.0), (0.0, 0.0, 1.0)),
            ((0.04, -0.04, 0.0), (0.0, 0.0, 1.0)),
            ((0.06, -0.04, 0.0), (0.0, 0.0, 1.0)),
            ((0.04,  0.01, 0.0), (0.0, 0.0, 1.0)),
            ((0.00,  0.12, 0.08), (0.0, 0.0, 1.0)),
            ((0.00,  0.20, 0.08), (0.0, 0.0, 1.0)),
        ]
        for vi, (p, n) in enumerate(verts):
            struct.pack_into("<3f", xb, vi * 32, *p)
            struct.pack_into("<3f", xb, vi * 32 + 12, *n)
        idx_off = 320
        # Indices: [7, 8] for bangs, then Strip A [0,1,2,3] + stitch [3,4] + Strip B [4,5,6] (9 indices)
        orig_idxs = [7, 8, 0, 1, 2, 3, 3, 4, 4, 5, 6]
        struct.pack_into(f"<{len(orig_idxs)}H", xb, idx_off, *orig_idxs)
        struct.pack_into("<2HI", xb, 512 + 8, 1, 0, 0x00)  # mat0 bangs
        struct.pack_into("<2HI", xb, 576 + 8, 1, 0, 0x10)  # mat1 braid tip (state=0x10, cull=0)

        head_obj = SimpleNamespace(
            index=1,
            streams=[
                SimpleNamespace(
                    slot=0,
                    stride=32,
                    count=len(verts),
                    vertex_offset=0,
                    index_offset=idx_off,
                    index_count=len(orig_idxs),
                )
            ],
            materials=[
                SimpleNamespace(offset=512, hide_flag=1, cull_flag=0, draws=[(0, 0, 2, 0)]),
                SimpleNamespace(offset=576, hide_flag=1, cull_flag=0, draws=[(0, 2, 4, 0), (0, 8, 3, 0)]),
            ],
        )
        fake_xpr = SimpleNamespace(objects=[SimpleNamespace(index=0, streams=[], materials=[]), head_obj])
        fake_cat = SimpleNamespace(op1_buffers={1: [0, 1]})

        # Non-braid-loop asset (e.g. lei05, kas00): untouched
        xb_other = bytearray(xb)
        self.assertEqual(doa3_worker._normalize_leifang_braid_tip_zwrite(xb_other, fake_xpr, fake_cat, "lei05"), 0)
        self.assertEqual(struct.unpack_from("<HI", xb_other, 576 + 10), (0, 0x10))

        # lei00: patches ONLY the hanging braid tip (mat1 -> cull_flag=2, state=0x11, outward-wound strip),
        # leaves bangs (mat0) untouched.
        self.assertEqual(doa3_worker._normalize_leifang_braid_tip_zwrite(xb, fake_xpr, fake_cat, "lei00"), 1)
        self.assertEqual(struct.unpack_from("<HI", xb, 512 + 10), (0, 0x00))
        self.assertEqual(struct.unpack_from("<HI", xb, 576 + 10), (2, 0x11))
        # Reordered strip puts odd Strip B [4,5,6] first (parity 0 -> +Z), then stitch [6,0], then Strip A [0,1,2,3] (parity 5 -> +Z)
        new_seg = list(struct.unpack_from("<9H", xb, idx_off + 2 * 2))
        self.assertEqual(new_seg, [4, 5, 6, 6, 0, 0, 1, 2, 3])

        # _make_back_then_front_strip emits inward-wound back faces strictly before outward-wound front faces
        doubled = doa3_worker._make_back_then_front_strip(new_seg)
        self.assertEqual(len(doubled), 9 + 1 + 2 + 9)
        tris = []
        for k in range(len(doubled) - 2):
            a, b, c = doubled[k], doubled[k + 1], doubled[k + 2]
            if a == b or b == c or a == c:
                continue
            if k & 1:
                b, c = c, b
            tris.append((a, b, c))
        # First 3 triangles are exact reversed winding of the last 3 triangles (all outward)
        self.assertEqual(len(tris), 6)
        self.assertEqual(tris[:3], [(a, c, b) for (a, b, c) in tris[3:]])


if __name__ == "__main__":
    unittest.main()
