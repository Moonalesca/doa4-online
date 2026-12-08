"""Tests for DOA3 parallel conversion driver, reuse store, and worker AST shims.

Every test here is offline and synthetic; zero game bytes are read or embedded.

Run: py -3 -I -B tests/tools/test_doa3_convert.py -v
"""
import hashlib
import json
import os
import shutil
import struct
import sys
import tempfile
import textwrap
import unittest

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


def _make_fake_worker_script(path, *, mode="ok"):
    """Write an isolated synthetic worker script recording calls and emitting valid stubs."""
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

        attempt_name = os.path.basename(os.path.normpath(out_dir))
        attempt_n = int(attempt_name.split("_")[-1]) if attempt_name.startswith("attempt_") else 1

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

        body = b"DIFFERS_BYTES_" + asset.encode("ascii") if mode == "always_differs" else (b"STUB_" + asset.encode("ascii") + (b"_PIV" if args.pivot else b"_ED"))
        with open(os.path.join(rt, asset + ".tpr"), "wb") as fh:
            fh.write(body + b"_TPR")
        with open(os.path.join(rt, asset + ".cat"), "wb") as fh:
            fh.write(body + b"_CAT")
        with open(os.path.join(rt, "doa2u-surface.bin"), "wb") as fh:
            fh.write(body + b"_SURF")
        with open(os.path.join(rt, "package.json"), "w", encoding="utf-8") as fh:
            fh.write(json.dumps({{
                "source_asset": recipe["source"]["asset"],
                "target_asset": asset,
                "upper_arm_frame": recipe.get("upper_arm_frame", "whole_arm"),
                "pivot": bool(args.pivot),
            }}))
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

    def test_slot_count_caps_at_eight_and_respects_ram_and_cores(self):
        from tools.doa3_importer import convert
        from tools.doa3_importer.doa3_native import PIVOT_CHARACTERS

        gib = 1024 * 1024 * 1024
        self.assertEqual(convert.MAX_SLOTS, 8)
        self.assertEqual(convert.slot_count(16, 64 * gib), 8)
        self.assertEqual(convert.slot_count(4, 64 * gib), 2)
        self.assertEqual(convert.slot_count(2, 64 * gib), 1)
        self.assertEqual(convert.slot_count(1, 64 * gib), 1)
        # RAM-limited: 50% of 2 GiB = 1 GiB / 660 MiB -> floor(1.55) == 1
        self.assertEqual(convert.slot_count(16, 2 * gib), 1)
        # RAM-limited: 50% of 4 GiB = 2 GiB / 660 MiB -> floor(3.10) == 3
        self.assertEqual(convert.slot_count(16, 4 * gib), 3)

        self.assertEqual(PIVOT_CHARACTERS, (0, 2, 3, 4, 5, 6, 8, 9, 11, 12, 19, 20, 24))
        for cid in (5, 11, 19, 20):
            self.assertEqual(convert.route_for(cid), "pivot")
        self.assertEqual(convert.route_for(21), "editor")
        self.assertEqual(convert.route_for(21, "pivot"), "pivot")
        self.assertEqual(convert.route_for(5, "editor"), "editor")

    def test_worker_environment_strips_pythonpath_and_sets_single_thread_blas(self):
        from tools.doa3_importer import convert

        fake_os_env = {
            "PYTHONPATH": "C:\\bad\\path",
            "PYTHONHOME": "C:\\bad\\home",
            "PYTHONSTARTUP": "C:\\bad\\startup.py",
            "PYTHONCASEOK": "1",
            "PYTHONUSERBASE": "C:\\bad\\userbase",
            "OMP_NUM_THREADS": "16",
            "PATH": "C:\\Windows\\System32",
        }
        old_env = os.environ.copy()
        try:
            os.environ.clear()
            os.environ.update(fake_os_env)
            built = convert.worker_environment({"TEST_CUSTOM": "yes", "PYTHONPATH": "C:\\still_bad"})
        finally:
            os.environ.clear()
            os.environ.update(old_env)

        for key in ("PYTHONPATH", "PYTHONHOME", "PYTHONSTARTUP", "PYTHONCASEOK", "PYTHONUSERBASE"):
            self.assertNotIn(key, built)
        self.assertEqual(built["PYTHONNOUSERSITE"], "1")
        self.assertEqual(built["PYTHONDONTWRITEBYTECODE"], "1")
        self.assertEqual(built["PYTHONUTF8"], "1")
        for key in convert.SINGLE_THREAD_ENV:
            self.assertEqual(built[key], "1")
        self.assertEqual(built["TEST_CUSTOM"], "yes")

    def test_reuse_store_hit_avoids_reconverting_and_miss_on_script_change(self):
        from tools.doa3_importer import convert, reuse

        pins = reuse.input_pins(self.xbe_path, self.game_dir, self.doa3_dir, max_workers=2)
        self.assertEqual(
            set(pins),
            {"xbe", "default.xex", "chrone.afs", "chrtwo.afs", "chrthree.afs", "loadfile.afs"},
        )

        # command_hash ignores trailing --pivot on doa3_worker.py and mixes in doa3_native.py / doa3_formats.py.
        h_ed = reuse.command_hash([sys.executable, reuse.SCRIPT])
        h_piv = reuse.command_hash([sys.executable, reuse.SCRIPT, "--pivot"])
        self.assertEqual(h_ed, h_piv)

        worker_py = _make_fake_worker_script(os.path.join(self.tmp, "fake_worker.py"), mode="ok")
        store_dir = os.path.join(self.tmp, "reuse_store")
        store = reuse.Store(store_dir)
        call_dir = os.path.join(self.tmp, "calls")
        cache1 = os.path.join(self.tmp, "cache1")
        recipe = _recipe("kas00", 5, "kas00")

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
            reuse=store,
        )
        self.assertEqual(rep1["ok"], 1)
        self.assertEqual(rep1["from_reuse"], 0)
        self.assertEqual(len(_read_call_records(call_dir)), 1)

        # Second run in a fresh cache directory hits the reuse store and avoids running worker subprocess.
        cache2 = os.path.join(self.tmp, "cache2")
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
            reuse=store,
        )
        self.assertEqual(rep2["ok"], 1)
        self.assertEqual(rep2["from_reuse"], 1)
        self.assertEqual(len(_read_call_records(call_dir)), 1)
        self.assertTrue(os.path.isfile(os.path.join(cache2, "kas00", "runtime", "kas00.tpr")))
        self.assertTrue(os.path.isfile(os.path.join(cache2, "kas00", "recipe.json")))

        # Changing fake worker script content forces cache miss and re-conversion.
        with open(worker_py, "a", encoding="utf-8") as fh:
            fh.write("\n# v2 script bump\n")
        cache3 = os.path.join(self.tmp, "cache3")
        rep3 = convert.convert(
            [recipe],
            engine_dir=self.engine_dir,
            cache_dir=cache3,
            game_dir=self.game_dir,
            doa3_dir=self.doa3_dir,
            source_executable=self.xbe_path,
            worker_command=[sys.executable, worker_py],
            pivot_command=[sys.executable, worker_py, "--pivot"],
            doa4_pins=self.doa4_pins,
            env={"TEST_WORKER_CALL_DIR": call_dir},
            reuse=store,
        )
        self.assertEqual(rep3["ok"], 1)
        self.assertEqual(rep3["from_reuse"], 0)
        self.assertEqual(len(_read_call_records(call_dir)), 2)

        # Mutating DOA3 loadfile.afs also forces cache miss.
        self._write(self.afs_path, _build_minimal_afs() + b"\x00" * 64)
        cache4 = os.path.join(self.tmp, "cache4")
        rep4 = convert.convert(
            [recipe],
            engine_dir=self.engine_dir,
            cache_dir=cache4,
            game_dir=self.game_dir,
            doa3_dir=self.doa3_dir,
            source_executable=self.xbe_path,
            worker_command=[sys.executable, worker_py],
            pivot_command=[sys.executable, worker_py, "--pivot"],
            doa4_pins=self.doa4_pins,
            env={"TEST_WORKER_CALL_DIR": call_dir},
            reuse=store,
        )
        self.assertEqual(rep4["from_reuse"], 0)
        self.assertEqual(len(_read_call_records(call_dir)), 3)

    def test_convert_routes_dispatches_editor_and_pivot_using_fake_worker(self):
        from tools.doa3_importer import convert, doa3_worker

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
        self.assertEqual(reports["editor"]["ok"], 1)
        self.assertEqual(reports["pivot"]["ok"], 4)
        self.assertTrue(os.path.isfile(os.path.join(cache_root, "editor", "conversion-report.json")))
        self.assertTrue(os.path.isfile(os.path.join(cache_root, "pivot", "conversion-report.json")))

        records = _read_call_records(call_dir)
        by_asset = {r["asset"]: r for r in records}
        self.assertFalse(by_asset["kor00"]["pivot"])
        for p_asset in ("kas00", "gok00", "sui00", "nin00"):
            self.assertTrue(by_asset[p_asset]["pivot"], msg=f"Expected --pivot for {p_asset}")
        self.assertIsNone(by_asset["kas00"]["pythonpath"])
        self.assertEqual(by_asset["kas00"]["omp"], "1")

        # Verify retry-once semantics on transient worker failure + expected check.
        retry_worker = _make_fake_worker_script(os.path.join(self.tmp, "retry_worker.py"), mode="fail_first")
        retry_dir = os.path.join(self.tmp, "retry_calls")
        retry_cache = os.path.join(self.tmp, "retry_cache")
        rep_retry = convert.convert(
            [_recipe("kas00", 5, "kas00")],
            engine_dir=self.engine_dir,
            cache_dir=retry_cache,
            game_dir=self.game_dir,
            doa3_dir=self.doa3_dir,
            source_executable=self.xbe_path,
            worker_command=[sys.executable, retry_worker],
            pivot_command=[sys.executable, retry_worker, "--pivot"],
            doa4_pins=self.doa4_pins,
            env={"TEST_WORKER_CALL_DIR": retry_dir},
        )
        self.assertEqual(rep_retry["ok"], 1)
        self.assertEqual(rep_retry["failed"], 0)
        self.assertEqual(len(_read_call_records(retry_dir)), 2)

        # Verify persistent failure returns failed == 1 cleanly without crashing driver.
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
        self.assertEqual(rep_fail["ok"], 0)
        self.assertEqual(rep_fail["failed"], 1)
        self.assertEqual(rep_fail["results"][0]["status"], "failed")

        # Verify doa3_worker.patch_source AST removes eye shift while preserving fit_metrics.
        sample_src = textwrap.dedent("""
            if bone in (17, 21):
                pivot = np.array(struct.unpack('<3f', machine.u.mem_read(dim + bone * 16, 12)))
                delta = pivot - np.array(dims[bone])
                verts[:, :3] += delta
                fit_metrics = dict(eye_local_translation=delta.tolist(), eye_tracking_unverified=True)
        """)
        patched = doa3_worker.patch_source(sample_src)
        self.assertNotIn("verts[:, :3] += delta", patched)
        self.assertIn("fit_metrics", patched)
        with self.assertRaises(RuntimeError):
            doa3_worker.patch_source("x = 1\n")

    def test_doa3_worker_bone_bases_are_proper_rotations_and_tag_filters_defined(self):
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


if __name__ == "__main__":
    unittest.main()
