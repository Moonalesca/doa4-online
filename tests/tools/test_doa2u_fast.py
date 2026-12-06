"""Tests for DOA2U importer speedup work (Task 1: BLAS thread pins & parallel reuse/library I/O).

Every fixture is synthetic (in-memory/temp-dir bytes only).

Run: py -3 -I tests/tools/test_doa2u_fast.py
"""
import concurrent.futures
import importlib.util
import os
import shutil
import sys
import tempfile
import time
import unittest
from unittest import mock

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
if ROOT not in sys.path:
    sys.path.insert(0, ROOT)

from tools.doa2u_importer import ImportRefused, convert, library, reuse  # noqa: E402


def _load(name):
    path = os.path.join(ROOT, "tests", "tools", name + ".py")
    spec = importlib.util.spec_from_file_location(name + "_fixtures_fast", path)
    module = importlib.util.module_from_spec(spec)
    keep, sys.dont_write_bytecode = sys.dont_write_bytecode, True
    try:
        spec.loader.exec_module(module)
    finally:
        sys.dont_write_bytecode = keep
    return module


def _put(path, data):
    os.makedirs(os.path.dirname(path), exist_ok=True)
    with open(path, "wb") as f:
        f.write(data)
    return path


class Task1EnvAndParallelIOTests(unittest.TestCase):
    def setUp(self):
        self.tmp = tempfile.mkdtemp(prefix="t_d2u_fast_")
        self.addCleanup(shutil.rmtree, self.tmp, True)

    def test_worker_environment_pins_blas_threads(self):
        base = {
            "openblas_num_threads": "16",
            "OMP_NUM_THREADS": "8",
            "mkl_num_threads": "4",
            "NumExpr_Num_Threads": "2",
            "PATH": "x",
        }
        env = convert.worker_environment(base, editor_exe="C:/editor/DOA4CharacterEditor.exe", cache_dir="C:/cache")
        for var in ("OPENBLAS_NUM_THREADS", "OMP_NUM_THREADS", "MKL_NUM_THREADS", "NUMEXPR_NUM_THREADS"):
            self.assertEqual(env[var], "1")
            matches = [k for k in env if k.upper() == var]
            self.assertEqual(matches, [var])
        self.assertEqual(env["PATH"], "x")
        self.assertEqual(env["DOA4_EDITOR_EXE"], "C:/editor/DOA4CharacterEditor.exe")
        self.assertEqual(env["DOA4_EDITOR_CACHE"], "C:/cache")
        self.assertEqual(env["PYTHONNOUSERSITE"], "1")
        self.assertEqual(env["PYTHONUTF8"], "1")

    def test_parallel_engine_fingerprint_and_input_pins_match_serial(self):
        self.assertEqual(reuse.HASH_WORKERS, min(8, os.cpu_count() or 1))
        engine = os.path.join(self.tmp, "editor")
        internal = os.path.join(engine, "_internal")
        _put(os.path.join(internal, "package.json"), b'{"format": 1}')
        _put(os.path.join(internal, "engine.zip"), b"engine-zip-bytes")
        for i in range(38):
            sub = ("data", "native", "python")[i % 3]
            _put(os.path.join(internal, sub, "file_%02d.bin" % i), ("payload-%02d" % i).encode("ascii") * (i + 1))
        # Ignored files must remain ignored under parallel walk
        _put(os.path.join(internal, "stray.pyc"), b"pyc")
        _put(os.path.join(internal, "data", "leftover.tmp123"), b"tmp")
        _put(os.path.join(internal, "__pycache__", "a.py"), b"pycache")

        # max_workers=1 must run serially without constructing a ThreadPoolExecutor
        with mock.patch.object(concurrent.futures, "ThreadPoolExecutor", side_effect=AssertionError("spawned pool")):
            serial_fp = reuse.engine_fingerprint(engine, max_workers=1)

        pool_calls = []
        real_pool = concurrent.futures.ThreadPoolExecutor

        def spy_pool(*a, **kw):
            pool_calls.append(kw.get("max_workers", a[0] if a else None))
            return real_pool(*a, **kw)

        with mock.patch.object(concurrent.futures, "ThreadPoolExecutor", side_effect=spy_pool):
            parallel_fp = reuse.engine_fingerprint(engine, max_workers=4)
        self.assertEqual(parallel_fp, serial_fp)
        self.assertEqual(reuse.engine_fingerprint(engine), serial_fp)
        self.assertEqual(len(pool_calls), 1)

        # Synthetic 8 input pin files
        xbe = _put(os.path.join(self.tmp, "doa2u", "DOA2.xbe"), b"xbe-bytes")
        game_dir = os.path.join(self.tmp, "doa4")
        for name in reuse.GAME_FILES:
            _put(os.path.join(game_dir, name), ("game-" + name).encode("ascii"))
        afs_dir = os.path.join(self.tmp, "doa2u")
        for name in reuse.AFS_FILES:
            _put(os.path.join(afs_dir, name), ("afs-" + name).encode("ascii"))

        with mock.patch.object(concurrent.futures, "ThreadPoolExecutor", side_effect=AssertionError("spawned pool")):
            serial_pins = reuse.input_pins(xbe, game_dir, afs_dir, max_workers=1)
        pool_calls.clear()
        with mock.patch.object(concurrent.futures, "ThreadPoolExecutor", side_effect=spy_pool):
            parallel_pins = reuse.input_pins(xbe, game_dir, afs_dir, max_workers=4)
        self.assertEqual(parallel_pins, serial_pins)
        self.assertEqual(list(parallel_pins.keys()), list(serial_pins.keys()))
        self.assertEqual(len(pool_calls), 1)

        # Deterministic first error in sorted/key order even if a later file fails faster
        # Both file_00.bin and file_30.bin sit in data/, so data/file_00.bin sorts before data/file_30.bin.
        real_sha = reuse._sha256

        def failing_sha(path):
            base = os.path.basename(path)
            if base == "file_00.bin":
                time.sleep(0.03)
                raise PermissionError(13, "denied", path)
            if base == "file_30.bin":
                raise PermissionError(13, "denied", path)
            return real_sha(path)

        with mock.patch.object(reuse, "_sha256", side_effect=failing_sha):
            with self.assertRaises(OSError) as cm:
                reuse.engine_fingerprint(engine, max_workers=4)
        self.assertEqual(os.path.basename(cm.exception.filename), "file_00.bin")

        # Missing pin file propagates FileNotFoundError for the earliest key in order
        os.remove(os.path.join(game_dir, "default.xex"))
        os.remove(os.path.join(afs_dir, "datahdd2.afs"))
        with self.assertRaises(FileNotFoundError) as cm:
            reuse.input_pins(xbe, game_dir, afs_dir, max_workers=4)
        self.assertEqual(os.path.basename(cm.exception.filename), "default.xex")

        # Missing engine.zip propagates FileNotFoundError
        os.remove(os.path.join(internal, "engine.zip"))
        with self.assertRaises(FileNotFoundError) as cm:
            reuse.engine_fingerprint(engine, max_workers=4)
        self.assertEqual(os.path.basename(cm.exception.filename), "engine.zip")

    def test_parallel_library_build_preserves_seams_and_deterministic_errors(self):
        self.assertEqual(library.IO_WORKERS, min(8, os.cpu_count() or 1))
        tl = _load("test_doa2u_library")

        def make_plan(name):
            b = tl.Builder(self.tmp, 5, name)
            b.part("h0", "kas50", h=0)
            b.part("h1", "kas51", h=1)
            b.outfit(1, [b.body("kas01")], ["none", "h0"])
            b.outfit(2, [b.body("kas02")], ["none", "h1"])
            return b.save()

        plan_p = make_plan("par")
        out_p = os.path.join(self.tmp, "out_parallel")
        pool_calls = []
        real_pool = concurrent.futures.ThreadPoolExecutor

        def spy_pool(*a, **kw):
            pool_calls.append(kw.get("max_workers", a[0] if a else None))
            return real_pool(*a, **kw)

        with mock.patch.object(concurrent.futures, "ThreadPoolExecutor", side_effect=spy_pool):
            rep_p = library.build([plan_p], out_p)
        self.assertEqual(rep_p["check"]["result"], "ok")
        # Expect pool usage in _hash_sources, copy loop, and _check stage (c)
        self.assertEqual(len(pool_calls), 3)

        # Identical manifest.txt and check result compared against serial IO_WORKERS=1
        out_s = os.path.join(self.tmp, "out_serial")
        with mock.patch.object(library, "IO_WORKERS", 1):
            rep_s = library.build([plan_p], out_s)
        self.assertEqual(rep_p["check"], rep_s["check"])
        self.assertEqual(tl.read(os.path.join(out_p, "manifest.txt")), tl.read(os.path.join(out_s, "manifest.txt")))

        # Corrupted _write_copy seam on two files: lexicographically first bad file wins even if second fails faster
        plan_wc = make_plan("wc")
        out_wc = os.path.join(self.tmp, "out_wc")
        real_write_copy = library._write_copy

        def flip_two_copies(path, data):
            base = os.path.basename(path)
            if base == "kas01-ed.tpr":
                time.sleep(0.03)
                data = bytes([data[0] ^ 1]) + data[1:]
            elif base == "kas02-ed.tpr":
                data = bytes([data[0] ^ 1]) + data[1:]
            real_write_copy(path, data)

        with mock.patch.object(library, "_write_copy", flip_two_copies):
            with self.assertRaises(ImportRefused) as cm:
                library.build([plan_wc], out_wc)
        self.assertEqual(os.path.basename(cm.exception.path), "kas01-ed.tpr")
        self.assertIn("reads back other bytes", cm.exception.reason)

        # Corrupted files via _after_manifest seam on two files: check (c) re-read names lexicographically first bad file
        plan_c = make_plan("chk")
        out_c = os.path.join(self.tmp, "out_c")
        real_read = library._read

        def flip_after(out_dir):
            for fname in ("kas02-ed.tpr", "kas01-ed.tpr"):
                p = os.path.join(out_dir, fname)
                buf = bytearray(tl.read(p))
                buf[0] ^= 1
                _put(p, bytes(buf))

        def delayed_read(path):
            if os.path.basename(path) == "kas01-ed.tpr" and os.path.dirname(path) == out_c:
                time.sleep(0.03)
            return real_read(path)

        with mock.patch.object(library, "_after_manifest", flip_after), mock.patch.object(library, "_read", delayed_read):
            with self.assertRaises(ImportRefused) as cm:
                library.build([plan_c], out_c)
        self.assertEqual(cm.exception.path, out_c)
        self.assertTrue(cm.exception.reason.startswith("check (c) re-read: kas01-ed.tpr is "), cm.exception.reason)

        # Missing sources during _hash_sources: lexicographically first missing file wins
        plan_hs = make_plan("hs")
        out_hs = os.path.join(self.tmp, "out_hs")
        os.remove(plan_hs["outfits"][0]["bodies"][0]["tpr"])   # kas01-ed.tpr
        os.remove(plan_hs["outfits"][1]["bodies"][0]["tpr"])   # kas02-ed.tpr
        with self.assertRaises(ImportRefused) as cm:
            library.build([plan_hs], out_hs)
        self.assertEqual(cm.exception.path, plan_hs["outfits"][0]["bodies"][0]["tpr"])
        self.assertTrue(cm.exception.reason.startswith("missing (named by "), cm.exception.reason)


if __name__ == "__main__":
    unittest.main(verbosity=2)
