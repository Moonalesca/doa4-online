"""Tests for the DOA2U conversion reuse store and the per-attempt cleanup (one-pick Task 2; spec 4.7b, 4.7c and 11.2;
plan-check B1, S11, S12; controller rulings R1-R3).

tools/doa2u_importer/reuse.py: key() over the build_recipes record, the route, conversion_version, the editor's
package.json and engine.zip hashes, the input pins and the route's command hash; Store(root), at
<ud>/costumes_work/doa2u-reuse/ in a run (put copies through a temp folder and a rename and records each output's
SHA-256 and size; get verifies them); clean_attempt(). convert.convert(reuse=...) serves a verified entry without
starting the worker, stores each converted recipe and cleans its attempt folder; importer passes reuse under
--from-game only and removes the stored attempts once the library is written.

Every fixture is synthetic. The convert-level and import-level tests run the real driver over the suite's fake worker
(tests/tools/fake_doa2u_worker.py writes one record per worker start into FAKE_D2U_RECORD).

Run: py -3 -I tests/tools/test_doa2u_reuse.py   (writes only under per-test temporary folders)
"""
import copy
import datetime
import functools
import hashlib
import importlib.util
import inspect
import io
import json
import os
import sys
import tempfile
import shutil
import unittest
from unittest import mock

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
if ROOT not in sys.path:
    sys.path.insert(0, ROOT)

from tools.doa2u_importer import ImportRefused, convert, importer, library, reuse  # noqa: E402


def _load(name):
    """A sibling test module loaded by path, no bytecode written (as test_doa2u_import_run.py loads its own)."""
    path = os.path.join(ROOT, "tests", "tools", name + ".py")
    spec = importlib.util.spec_from_file_location(name + "_fixtures_t2", path)
    module = importlib.util.module_from_spec(spec)
    keep, sys.dont_write_bytecode = sys.dont_write_bytecode, True
    try:
        spec.loader.exec_module(module)
    finally:
        sys.dont_write_bytecode = keep
    return module


ir = _load("test_doa2u_import_run")   # FromGameCase, pivot_xbe, tree, T1, T2
ti = ir.ti                            # test_doa2u_importer: TempCase, recipe(), FAKE_WORKER, fake, LEON_PIVOTS
put, blob, read, tree = ir.put, ir.blob, ir.read, ir.tree
GIB = 1024 ** 3
T3 = datetime.datetime(2026, 11, 27, 18, 10, 3)
PIN_NAMES = ("xbe", "default.xex", "chrone.afs", "chrtwo.afs", "chrthree.afs", "datadvd.afs", "datahdd.afs",
             "datahdd2.afs")    # fix round 1 (I1): chrone.afs and chrthree.afs joined the pins
ENGINE = {"_internal": "a" * 64}    # fix round 1 (I1): one fingerprint over every file under _internal
PINS = {name: {"size": 10 + i, "sha256": "0123456789abcdef"[i] * 64} for i, name in enumerate(PIN_NAMES)}
KEY_PARAMS = ["recipe", "route", "conversion_version", "engine_hashes", "input_pins", "command_hash"]


def sha256(data):
    return hashlib.sha256(data).hexdigest()


def key_args():
    return dict(recipe=ti.recipe("tin01", 1, "tin00"), route="editor", conversion_version=1,
                engine_hashes=dict(ENGINE), input_pins=copy.deepcopy(PINS), command_hash="c" * 64)


def listing(folder):
    """Every folder (with a trailing /) and file under `folder`, relative, sorted."""
    out = []
    for d, dirs, files in os.walk(folder):
        rel = os.path.relpath(d, folder).replace(os.sep, "/")
        if rel != ".":
            out.append(rel + "/")
        out += [(n if rel == "." else rel + "/" + n) for n in files]
    return sorted(out)


def flip_one_byte(path):
    data = bytearray(read(path))
    data[len(data) // 2] ^= 0x01
    with open(path, "wb") as f:
        f.write(bytes(data))


def nc(path):
    return os.path.normcase(os.path.abspath(path))


KEEP_KAS01 = ["build/", "build/runtime/", "build/runtime/doa2u-chains.bin", "build/runtime/doa2u-surface.bin",
              "build/runtime/kas01.cat", "build/runtime/kas01.tpr"]
WORKER_LEFT_KAS01 = ["build/", "build/logs/", "build/logs/source.log", "build/recipe.json", "build/runtime/",
                     "build/runtime/doa2u-chains.bin", "build/runtime/doa2u-surface.bin", "build/runtime/kas01.cat",
                     "build/runtime/kas01.tpr", "build/runtime/package.json", "import.log", "recipe-input.json"]


# ------------------------------------------------------------------------------------------------------------ the key
class KeyTests(unittest.TestCase):
    def test_key_changes_with_each_input(self):
        """R1 / B1: each field of the key moves it; the serialisation is canonical (insertion order does not)."""
        base = key_args()
        k0 = reuse.key(**base)
        self.assertRegex(k0, r"\A[0-9a-f]{64}\Z")
        shuffled = {n: copy.deepcopy(base[n]) for n in reversed(KEY_PARAMS)}
        shuffled["recipe"] = dict(reversed(list(base["recipe"].items())))
        shuffled["input_pins"] = {k: dict(reversed(list(v.items()))) for k, v in reversed(list(PINS.items()))}
        shuffled["engine_hashes"] = dict(reversed(list(ENGINE.items())))
        self.assertEqual(reuse.key(**shuffled), k0)
        variants = {}

        def vary(name, change):
            args = copy.deepcopy(base)
            change(args)
            variants[name] = reuse.key(**args)
        vary("recipe field", lambda a: a["recipe"].update(diffuse_scale=0.75))
        vary("recipe source field", lambda a: a["recipe"]["source"].update(menu_costume=2))
        vary("route", lambda a: a.update(route="pivot"))
        vary("conversion_version", lambda a: a.update(conversion_version=2))
        for name in ENGINE:
            vary("engine " + name, lambda a, n=name: a["engine_hashes"].update({n: "d" * 64}))
        for name in PIN_NAMES:
            vary("pin sha256 " + name, lambda a, n=name: a["input_pins"][n].update(sha256="e" * 64))
            vary("pin size " + name, lambda a, n=name: a["input_pins"][n].update(size=999))
        vary("command_hash (pivot_worker.py)",
             lambda a: a.update(command_hash=reuse.command_hash([sys.executable, "-B", convert.PIVOT_WORKER])))
        for name, k in variants.items():
            with self.subTest(name):
                self.assertNotEqual(k, k0)
        self.assertEqual(len(set(variants.values())), len(variants))     # no two changes give one key
        # command_hash is the SHA-256 of the script the command prefix runs (its last element)
        with tempfile.TemporaryDirectory(prefix="t2_") as tmp:
            script = put(os.path.join(tmp, "worker.py"), b"print('one')\n")
            self.assertEqual(reuse.command_hash([sys.executable, "-B", script]), sha256(b"print('one')\n"))
            with open(convert.PIVOT_WORKER, "rb") as f:
                self.assertEqual(reuse.command_hash([sys.executable, "-B", convert.PIVOT_WORKER]), sha256(f.read()))

    def test_alternate_hash_covers_both(self):
        """Fix 2b P6: alternate_command_hash(base_hash) = SHA-256 of "alternate/1:<SHA-256 of alt_worker.py>:<base_hash>"
        (the expected value is computed here from that formula, not by the function); changing the alt_worker.py bytes
        (a temp copy passed in) or the base hash changes it; a byte-equal copy elsewhere does not (bytes, not path)."""
        base = "c" * 64
        with open(convert.ALT_WORKER, "rb") as f:
            alt_bytes = f.read()
        want = sha256(("alternate/1:%s:%s" % (sha256(alt_bytes), base)).encode("ascii"))
        self.assertEqual(convert.ALT_WORKER, os.path.join(ROOT, "tools", "doa2u_importer", "alt_worker.py"))
        self.assertEqual(reuse.alternate_command_hash(base), want)      # the default: the shipped alt_worker.py
        self.assertEqual(reuse.alternate_command_hash(base, convert.ALT_WORKER), want)
        self.assertNotEqual(reuse.alternate_command_hash("d" * 64), want)
        with tempfile.TemporaryDirectory(prefix="t2b_") as tmp:
            same = put(os.path.join(tmp, "same", "alt_worker.py"), alt_bytes)
            changed = put(os.path.join(tmp, "changed", "alt_worker.py"), alt_bytes + b"\n# one changed line\n")
            self.assertEqual(reuse.alternate_command_hash(base, same), want)
            self.assertNotEqual(reuse.alternate_command_hash(base, changed), want)
            self.assertEqual(reuse.alternate_command_hash(base, changed),
                             sha256(("alternate/1:%s:%s" % (sha256(read(changed)), base)).encode("ascii")))

    def test_solid_hash_covers_both(self):
        """Fix 3 P4: solid_command_hash(base_hash) = SHA-256 hex of
        "solid/1:<SHA-256 solid_worker.py>:<SHA-256 alt_worker.py>:<base_hash>" (computed here from that formula); a
        one-byte change to either script (a temp copy passed in) or another base hash changes it; byte-equal copies
        elsewhere do not (bytes, not paths); the two scripts are not interchangeable (order in the text)."""
        base = "c" * 64
        solid_bytes, alt_bytes = read(convert.SOLID_WORKER), read(convert.ALT_WORKER)
        self.assertEqual(convert.SOLID_WORKER, os.path.join(ROOT, "tools", "doa2u_importer", "solid_worker.py"))

        def formula(s, a, b=base):
            return sha256(("solid/1:%s:%s:%s" % (sha256(s), sha256(a), b)).encode("ascii"))
        want = formula(solid_bytes, alt_bytes)
        self.assertEqual(reuse.solid_command_hash(base), want)                  # the defaults: the shipped scripts
        self.assertEqual(reuse.solid_command_hash(base, convert.SOLID_WORKER, convert.ALT_WORKER), want)
        self.assertNotEqual(reuse.solid_command_hash("d" * 64), want)
        self.assertNotEqual(want, reuse.alternate_command_hash(base))
        with tempfile.TemporaryDirectory(prefix="t3s_") as tmp:
            s_same = put(os.path.join(tmp, "s", "solid_worker.py"), solid_bytes)
            a_same = put(os.path.join(tmp, "a", "alt_worker.py"), alt_bytes)
            self.assertEqual(reuse.solid_command_hash(base, s_same, a_same), want)
            for name, data in (("solid", solid_bytes), ("alt", alt_bytes)):
                one = bytearray(data)
                one[len(one) // 2] ^= 0x01                                      # one byte changed
                changed = put(os.path.join(tmp, name + "-changed", name + ".py"), bytes(one))
                with self.subTest(changed=name):
                    args = (changed, a_same) if name == "solid" else (s_same, changed)
                    got = reuse.solid_command_hash(base, *args)
                    self.assertNotEqual(got, want)
                    self.assertEqual(got, formula(read(args[0]), read(args[1])))
            self.assertNotEqual(reuse.solid_command_hash(base, a_same, s_same), want)   # swapped: not the same text


class FingerprintTests(ti.TempCase):
    def test_engine_fingerprint_covers_internal(self):
        """Fix round 1 (I1 ruling): the SHA-256 of the sorted list [relative path with /, size, SHA-256] of every file
        under _internal, __pycache__ folders and *.pyc left out. A changed data, native or python file changes it; a
        changed __pycache__ file does not; a file outside _internal is not in it."""
        files = {"package.json": b'{"format": 1}', "engine.zip": b"zip", "worker.py": b"bootstrap",
                 "data/calibration.json": b"{}", "data/inventory.json": b"[]", "native/doa4_costume_probe.exe": b"probe",
                 "native/rexruntime.dll": b"dll", "python/Lib/site-packages/numpy/core.py": b"numpy"}
        caches = {"python/Lib/__pycache__/x.cpython-312.pyc": b"pyc", "data/__pycache__/y.txt": b"in a cache folder",
                  "stray.pyc": b"pyc too"}
        for rel, data in list(files.items()) + list(caches.items()):
            self.write("editor/_internal/" + rel, data)
        self.write("editor/DOA4CharacterEditor.exe", b"outside _internal")
        engine = os.path.join(self.tmp, "editor")
        fp = reuse.engine_fingerprint(engine)
        rows = sorted([rel, len(data), sha256(data)] for rel, data in files.items())
        self.assertEqual(fp, sha256(json.dumps(rows, separators=(",", ":")).encode("ascii")))

        def path(rel):
            return os.path.join(engine, "_internal", *rel.split("/"))
        for rel in ("data/calibration.json", "native/doa4_costume_probe.exe", "python/Lib/site-packages/numpy/core.py",
                    "package.json"):
            old = read(path(rel))
            try:
                with self.subTest(changed=rel):
                    put(path(rel), old[:-1] + bytes([old[-1] ^ 1]))       # same size, one byte changed
                    self.assertNotEqual(reuse.engine_fingerprint(engine), fp)
            finally:
                put(path(rel), old)
        for rel in list(caches) + ["../DOA4CharacterEditor.exe"]:
            with self.subTest(unchanged=rel):
                put(path(rel), read(path(rel)) + b"!")
                self.assertEqual(reuse.engine_fingerprint(engine), fp)
        self.write("editor/_internal/data/added.json", b"{}")
        self.assertNotEqual(reuse.engine_fingerprint(engine), fp)
        os.remove(path("data/added.json"))
        self.assertEqual(reuse.engine_fingerprint(engine), fp)
        # OP-SDD39 (final review B m4): a killed templates phase leaves <template>.tmp<pid> in data/; *.tmp* files are
        # not in the fingerprint, so such a leftover does not make every reuse store entry miss. A name holding "tmp"
        # without ".tmp" still counts.
        for rel in ("data/model-template.tpr.tmp4242", "data/native-82c2b2b0.bin.tmp7", "native/x.tmp"):
            self.write("editor/_internal/" + rel, b"a killed run's temp file")
            try:
                with self.subTest(temp=rel):
                    self.assertEqual(reuse.engine_fingerprint(engine), fp)
            finally:
                os.remove(path(rel))
        for rel in ("data/tmpl.json", "data/model-template.tpr.bak", "data/atmp.json"):
            self.write("editor/_internal/" + rel, b"{}")
            try:
                with self.subTest(counted=rel):
                    self.assertNotEqual(reuse.engine_fingerprint(engine), fp)
            finally:
                os.remove(path(rel))
        self.assertEqual(reuse.engine_fingerprint(engine), fp)
        os.remove(path("engine.zip"))      # an engine without package.json or engine.zip is not hashed at all
        with self.assertRaises(FileNotFoundError) as cm:
            reuse.engine_fingerprint(engine)
        self.assertEqual(cm.exception.filename, path("engine.zip"))


# ---------------------------------------------------------------------------------------------------------- the store
class StoreTests(ti.TempCase):
    def setUp(self):
        super().setUp()
        self.root = os.path.join(self.tmp, "ud", "costumes_work", "doa2u-reuse")
        self.store = reuse.Store(self.root)
        self.src = {"runtime/tin00.tpr": self.write("att/build/runtime/tin00.tpr", blob("tpr one")),
                    "runtime/tin00.cat": self.write("att/build/runtime/tin00.cat", blob("cat one", 48)),
                    "runtime/doa2u-surface.bin": self.write("att/build/runtime/doa2u-surface.bin", blob("surface"))}
        self.key = reuse.key(**key_args())
        self.comparison = dict(result=convert.SAME, differing=[], ignored=[])

    def test_put_then_get(self):
        self.assertIsNone(self.store.get(self.key))                       # nothing stored yet
        got = self.store.put(self.key, self.src, status="ok", comparison=self.comparison, listed=None, note=None)
        folder = os.path.join(self.root, self.key)
        self.assertEqual(got["outputs"], {rel: os.path.join(folder, *rel.split("/")) for rel in self.src})
        for rel, path in got["outputs"].items():
            self.assertEqual(read(path), read(self.src[rel]))
        with open(os.path.join(folder, "entry.json"), encoding="utf-8") as f:
            entry = json.load(f)
        self.assertEqual(entry["outputs"], {rel: {"sha256": sha256(read(p)), "size": len(read(p))}
                                            for rel, p in self.src.items()})
        self.assertEqual((got["status"], got["comparison"]), ("ok", self.comparison))
        self.assertEqual(self.store.get(self.key), got)
        self.assertEqual(os.listdir(self.root), [self.key])               # no temp folder left

    def test_put_is_temp_then_rename(self):
        """S12: the entry appears whole or not at all: while put copies, neither the key folder nor a get sees it; a
        put that fails part-way leaves no entry and no temp folder."""
        real, seen = reuse._copy, []

        def spy(src, dst):
            seen.append((os.path.exists(os.path.join(self.root, self.key)), self.store.get(self.key)))
            return real(src, dst)
        with mock.patch.object(reuse, "_copy", spy):
            self.store.put(self.key, self.src, status="ok", comparison=self.comparison, listed=None, note=None)
        self.assertEqual(seen, [(False, None)] * 3)
        self.assertIsNotNone(self.store.get(self.key))
        other = reuse.key(**dict(key_args(), route="pivot"))
        calls = []

        def fail_second(src, dst):
            calls.append(src)
            if len(calls) == 2:
                raise OSError(28, "No space left on device")
            return real(src, dst)
        with mock.patch.object(reuse, "_copy", fail_second), self.assertRaises(OSError):
            self.store.put(other, self.src, status="ok", comparison=self.comparison, listed=None, note=None)
        self.assertEqual(len(calls), 2)
        self.assertEqual(os.listdir(self.root), [self.key])
        self.assertIsNone(self.store.get(other))

    def test_put_retries_transient_denial(self):
        """The folder rename into place is retried on a PermissionError on Windows (a scanner holding a file just
        written: seen in this suite's own runs, WinError 5 on 2 of about 100 puts; the importer's _rename retries the
        same way); a denial that stays refuses after RENAME_TRIES tries and leaves no entry and no temp folder."""
        real, tries = os.rename, []

        def denied(times):
            def rename(src, dst):
                tries.append(dst)
                if len(tries) <= times:
                    raise PermissionError(13, "Access is denied", src)
                return real(src, dst)
            return rename
        with mock.patch.object(reuse, "RENAME_WAIT", 0.0), mock.patch.object(reuse.os, "rename", denied(2)):
            got = self.store.put(self.key, self.src, status="ok", comparison=self.comparison, listed=None, note=None)
        self.assertEqual(tries, [os.path.join(self.root, self.key)] * 3)
        self.assertEqual(self.store.get(self.key), got)
        tries.clear()
        other = reuse.key(**dict(key_args(), route="pivot"))
        with mock.patch.object(reuse, "RENAME_WAIT", 0.0), mock.patch.object(reuse.os, "rename", denied(10 ** 6)), \
                self.assertRaises(PermissionError):
            self.store.put(other, self.src, status="ok", comparison=self.comparison, listed=None, note=None)
        self.assertEqual(len(tries), reuse.RENAME_TRIES if os.name == "nt" else 1)
        self.assertEqual(os.listdir(self.root), [self.key])

    @unittest.skipUnless(os.name == "nt", "the brief-hold retry is Windows only")
    def test_put_replaces_damaged_entry_through_a_brief_hold(self):
        """Fix round 1 (Minor 3): the removal of a damaged entry under the same key gets the rename's retry: two
        denials, then it goes, and the new entry is in place."""
        self.store.put(self.key, self.src, status="ok", comparison=self.comparison, listed=None, note=None)
        flip_one_byte(os.path.join(self.root, self.key, "runtime", "tin00.tpr"))
        self.assertIsNone(self.store.get(self.key))
        real, denied = shutil.rmtree, []
        dest = os.path.join(self.root, self.key)

        def rmtree(path, *a, **k):
            if nc(path) == nc(dest) and len(denied) < 2:
                denied.append(path)
                raise PermissionError(13, "Access is denied", path)
            return real(path, *a, **k)
        with mock.patch.object(reuse, "RENAME_WAIT", 0.0), mock.patch.object(reuse.shutil, "rmtree", rmtree):
            got = self.store.put(self.key, self.src, status="ok", comparison=self.comparison, listed=None, note=None)
        self.assertEqual(len(denied), 2)
        self.assertEqual(self.store.get(self.key), got)
        self.assertEqual(sorted(os.listdir(self.root)), [self.key])


# -------------------------------------------------------------------------------------------------------- the cleanup
class CleanAttemptTests(ti.TempCase):
    def test_clean_attempt_task0_layout(self):
        """Task 0's list (np_runs/d2u2op/t0/RESULTS.md, "Disk"): KEEP build/runtime/<target>.tpr, .cat and
        doa2u-*.bin; DELETE package.json, import.log, recipe-input.json and everything else under build/. The
        fixture holds a second target's .tpr and a doa2u-*.txt beside the kept files, which a "keep runtime/" or a
        "keep doa2u-*" rule would keep."""
        keep = ["build/runtime/aya01.tpr", "build/runtime/aya01.cat", "build/runtime/doa2u-surface.bin",
                "build/runtime/doa2u-arm-roll.bin", "build/runtime/doa2u-chains.bin"]
        delete = ["recipe-input.json", "import.log", "build/runtime/package.json", "build/runtime/kas01.tpr",
                  "build/runtime/doa2u-notes.txt", "build/source/aya00.xpr", "build/source/aya00.resolved.xpr",
                  "build/skeleton/skeleton.json", "build/fit/fit.json", "build/body/binding/original.tpr",
                  "build/native-state/state.bin", "build/logs/source.log", "build/settings.json",
                  "build/inspection.json", "build/textures.png"]
        att = os.path.join(self.tmp, "cache", "aya00-1-abcd1234")
        for rel in keep + delete:
            self.write("cache/aya00-1-abcd1234/" + rel, blob(rel[-30:]))
        outputs = convert.output_files(os.path.join(att, "build"), "aya01")
        self.assertEqual(sorted(outputs), sorted(k[len("build/"):] for k in keep))   # the KEEP list is output_files
        removed = reuse.clean_attempt(att, outputs)
        self.assertEqual(listing(att), sorted(["build/", "build/runtime/"] + keep))
        self.assertEqual(removed, len(delete))


# ---------------------------------------------------------------------------------------------- convert + the store
class ConvertReuseTests(ti.TempCase):
    """convert(reuse=...) over the fake worker (FromGameConvertTests' fixture, rebuilt here)."""

    def setUp(self):
        super().setUp()
        t = self.tmp
        self.engine = os.path.join(t, "editor")
        for rel in ("editor/DOA4CharacterEditor.exe", "editor/_internal/python/python.exe", "editor/_internal/worker.py"):
            self.write(rel, b"stand-in")
        self.game = os.path.join(t, "game")
        self.write("game/default.xex", b"synthetic default.xex")
        self.write("game/chrtwo.afs", b"afs")
        self.pins = {sha256(b"synthetic default.xex"): dict(key="retail", label="DOA4 original",
                                                             templates_verified=False)}
        self.doa2u = os.path.join(t, "doa2u")
        for name in ("datadvd.afs", "datahdd.afs", "datahdd2.afs"):
            self.write("doa2u/DOA2/" + name, b"afs")
        self.xbe = self.write("xbe/DOA2.xbe", b"restored xbe")
        self.records = os.path.join(t, "records")
        os.makedirs(self.records)
        self.plan_path = self.write("plan.json", b"{}")
        self.env = dict(os.environ, FAKE_D2U_RECORD=self.records, FAKE_D2U_PLAN=self.plan_path)
        self.store_root = os.path.join(t, "ud", "costumes_work", "doa2u-reuse")

    def ctx(self, **over):
        out = dict(store=reuse.Store(self.store_root), conversion_version=1, engine_hashes=dict(ENGINE),
                   input_pins=copy.deepcopy(PINS))
        out.update(over)
        return out

    def plan(self, value):
        with open(self.plan_path, "w", encoding="utf-8") as f:
            json.dump(value, f)

    def run_convert(self, recipes, cache, **kw):
        args = dict(engine_dir=self.engine, cache_dir=os.path.join(self.tmp, cache), game_dir=self.game,
                    doa2u_dir=self.doa2u, source_executable=self.xbe,
                    worker_command=lambda python, worker_py: [sys.executable, "-B", ti.FAKE_WORKER], env=self.env,
                    doa4_pins=self.pins, timeout=60, reuse=self.ctx())
        args.update(kw)
        return convert.convert(recipes, **args)

    def calls(self, asset):
        """Worker starts for `asset` (the fake's records are <asset>-<attempt>-<pid>.json)."""
        return len([n for n in os.listdir(self.records) if n.endswith(".json") and n.rsplit("-", 2)[0] == asset])

    def entry(self, report, asset):
        found = [e for e in report["recipes"] if e["asset"] == asset]
        self.assertEqual(len(found), 1, asset)
        return found[0]

    def expected(self, assets, target):
        listed = {a: {"editor": {"runtime/" + n: sha256(ti.fake.content(a, n)) for n in ti.fake.runtime_names(target)}}
                  for a in assets}
        return put(os.path.join(self.tmp, "expected.json"), json.dumps({"format": 2, "outputs": listed}).encode())

    def test_cleanup_keeps_only_read_files(self):
        """R3 / S11: right after a conversion is stored, its attempt folder holds only Task 0's KEEP files (the entry's
        outputs, still at their paths); a failed attempt is kept whole. Control: without reuse the same worker leaves
        its full listing (so the cleanup is what removed the rest)."""
        recs = [ti.recipe("kas00", 5, "kas01"), ti.recipe("kas02", 5, "kas01"), ti.recipe("kas03", 5, "kas01")]
        self.plan({"kas02": ["nosurface", "nosurface"], "kas03": ["nosurface", "ok"]})
        rep = self.run_convert(recs, "c1")
        ok, bad, retried = self.entry(rep, "kas00"), self.entry(rep, "kas02"), self.entry(rep, "kas03")
        self.assertEqual((ok["status"], bad["status"], retried["status"]), ("ok", "failed", "ok"))
        folder = ok["runs"][0]["folder"]
        self.assertEqual(listing(folder), KEEP_KAS01)
        for rel, path in ok["outputs"].items():
            self.assertEqual(read(path), ti.fake.content("kas00", rel.split("/")[-1]))
        failed_left = [n for n in WORKER_LEFT_KAS01 if "surface" not in n]
        self.assertEqual(len(bad["runs"]), 2)
        for run in bad["runs"]:
            self.assertEqual(listing(run["folder"]), failed_left)
        # a stored recipe's failed first attempt is kept whole too (the cleanup visits only its converted attempts)
        self.assertEqual((retried["stored"], [r["reason"] is None for r in retried["runs"]]), (True, [False, True]))
        self.assertEqual(listing(retried["runs"][0]["folder"]), failed_left)
        self.assertEqual(listing(retried["runs"][1]["folder"]), KEEP_KAS01)
        control = self.run_convert(recs[:1], "c0", reuse=None)
        self.assertEqual(listing(self.entry(control, "kas00")["runs"][0]["folder"]), WORKER_LEFT_KAS01)

    def test_store_failure_keeps_the_conversion(self):
        """A put that fails (a full disk) never fails the recipe: it stays ok, says why it was not stored, and its
        attempt folder is not cleaned (nothing holds a copy of its outputs)."""
        recs = [ti.recipe("kas00", 5, "kas01")]
        with mock.patch.object(reuse.Store, "put", side_effect=OSError(28, "No space left on device")):
            rep = self.run_convert(recs, "c1")
        e = self.entry(rep, "kas00")
        self.assertEqual((e["status"], e["stored"], e["reused"]), ("ok", False, False))
        self.assertEqual(e["reuse_note"], "not stored (OSError: [Errno 28] No space left on device)")
        self.assertEqual(listing(e["runs"][0]["folder"]), WORKER_LEFT_KAS01)
        self.assertFalse(os.path.exists(self.store_root))

    def test_reused_entry_keeps_status_and_comparison(self):
        """R2: a second call serves both recipes from the store (0 worker starts) with the first call's status and
        comparison, ok-differs included; the report counts them under totals.reused."""
        recs = [ti.recipe("kas00", 5, "kas01"), ti.recipe("kas02", 5, "kas01")]
        exp = self.expected(["kas00", "kas02"], "kas01")
        self.plan({"kas02": ["differ", "differ"]})
        r1 = self.run_convert(recs, "c1", expected=exp)
        e1 = {a: self.entry(r1, a) for a in ("kas00", "kas02")}
        self.assertEqual([(e["status"], e["comparison"]["result"], e["reused"]) for e in e1.values()],
                         [("ok", convert.SAME, False), ("ok-differs", convert.DIFFERS, False)])
        self.assertEqual((self.calls("kas00"), self.calls("kas02")), (1, 2))
        self.assertEqual(r1["totals"]["reused"], 0)
        r2 = self.run_convert(recs, "c2", expected=exp)
        self.assertEqual((self.calls("kas00"), self.calls("kas02")), (1, 2))       # 0 worker starts
        for asset, first in e1.items():
            e2 = self.entry(r2, asset)
            self.assertEqual((e2["status"], e2["comparison"], e2["reused"], e2["attempts"], e2["runs"]),
                             (first["status"], first["comparison"], True, 0, []))
            self.assertEqual(sorted(e2["outputs"]), sorted(first["outputs"]))
            for rel, path in e2["outputs"].items():
                self.assertTrue(nc(path).startswith(nc(self.store_root) + os.sep), path)
                self.assertEqual(read(path), read(first["outputs"][rel]))         # run 1's KEEP files stay
        self.assertEqual(r2["totals"]["reused"], 2)
        self.assertEqual(r2["totals"]["ok_differs"], 1)

    def test_changed_recipe_reconverts_only_itself(self):
        recs = [ti.recipe("kas00", 5, "kas01"), ti.recipe("kas02", 5, "kas01"), ti.recipe("kas03", 5, "kas01")]
        self.run_convert(recs, "c1")
        self.assertEqual([self.calls(a) for a in ("kas00", "kas02", "kas03")], [1, 1, 1])
        changed = copy.deepcopy(recs)
        changed[1]["diffuse_scale"] = 0.75
        r2 = self.run_convert(changed, "c2")
        self.assertEqual([self.calls(a) for a in ("kas00", "kas02", "kas03")], [1, 2, 1])
        self.assertEqual([self.entry(r2, a)["reused"] for a in ("kas00", "kas02", "kas03")], [True, False, True])
        self.assertEqual(r2["totals"]["reused"], 2)
        r3 = self.run_convert(recs, "c3")                    # the earlier record's entry is still there
        self.assertEqual([self.calls(a) for a in ("kas00", "kas02", "kas03")], [1, 2, 1])
        self.assertEqual(r3["totals"]["reused"], 3)

    def test_routes_never_share_an_entry(self):
        """B1: one asset converted on both routes makes two worker starts and two entries. Both routes run the same
        script here, so the command hash is equal and only the route field keeps the entries apart."""
        rec = [ti.recipe("jan01", 2, "jan00")]

        def command(python, worker_py):
            return [sys.executable, "-B", ti.FAKE_WORKER]
        for cache, route in (("ce", "editor"), ("cp", "pivot")):
            r = self.run_convert(rec, cache, pivot_command=command, route=route)
            self.assertEqual((self.entry(r, "jan01")["route"], self.entry(r, "jan01")["reused"]), (route, False))
        self.assertEqual(self.calls("jan01"), 2)
        self.assertEqual(len(os.listdir(self.store_root)), 2)
        for cache, route in (("ce2", "editor"), ("cp2", "pivot")):
            r = self.run_convert(rec, cache, pivot_command=command, route=route)
            self.assertEqual((self.entry(r, "jan01")["route"], self.entry(r, "jan01")["reused"]), (route, True))
        self.assertEqual(self.calls("jan01"), 2)

    def test_command_script_change_reconverts(self):
        """Fix round 1 (I2): the command hash reaches the key. The pivot route run through a byte-changed copy of the
        fake worker converts again; that copy's own entry then serves it."""
        rec = [ti.recipe("jan01", 2, "jan00")]
        changed = put(os.path.join(self.tmp, "worker-copy", "fake_doa2u_worker.py"),
                      read(ti.FAKE_WORKER) + b"\n# one changed line\n")

        def command(script):
            return lambda python, worker_py: [sys.executable, "-B", script]
        r1 = self.run_convert(rec, "c1", pivot_command=command(ti.FAKE_WORKER), route="pivot")
        r2 = self.run_convert(rec, "c2", pivot_command=command(changed), route="pivot")
        self.assertEqual((self.calls("jan01"), self.entry(r1, "jan01")["reused"], self.entry(r2, "jan01")["reused"]),
                         (2, False, False))
        r3 = self.run_convert(rec, "c3", pivot_command=command(changed), route="pivot")
        self.assertEqual((self.calls("jan01"), self.entry(r3, "jan01")["reused"]), (2, True))

    def test_damaged_entry_reconverts(self):
        """Review Focus 4: one byte changed in a stored output (same size) gives get None, and that recipe converts
        again (the entry is replaced); the other recipe is still served. A missing file or a garbled entry.json also
        gives None."""
        recs = [ti.recipe("kas00", 5, "kas01"), ti.recipe("kas02", 5, "kas01")]
        r1 = self.run_convert(recs, "c1")
        store = reuse.Store(self.store_root)
        k0, k2 = self.entry(r1, "kas00")["key"], self.entry(r1, "kas02")["key"]
        got = store.get(k0)
        self.assertIsNotNone(got)                                         # control: intact, it is served
        victim = got["outputs"]["runtime/kas01.tpr"]
        good, size = read(victim), os.path.getsize(victim)
        flip_one_byte(victim)
        self.assertEqual(os.path.getsize(victim), size)
        self.assertIsNone(store.get(k0))
        r2 = self.run_convert(recs, "c2")
        self.assertEqual((self.calls("kas00"), self.calls("kas02")), (2, 1))
        self.assertEqual([(self.entry(r2, a)["status"], self.entry(r2, a)["reused"]) for a in ("kas00", "kas02")],
                         [("ok", False), ("ok", True)])
        self.assertEqual(read(store.get(k0)["outputs"]["runtime/kas01.tpr"]), good)   # replaced
        os.remove(store.get(k2)["outputs"]["runtime/doa2u-chains.bin"])
        self.assertIsNone(store.get(k2))
        with open(os.path.join(self.store_root, k0, "entry.json"), "w", encoding="utf-8") as f:
            f.write("{not json")
        self.assertIsNone(store.get(k0))

    # Fix 2b Task 2: reuse.key for recipe ti.recipe("tin01", 1, "tin00"), route "editor", conversion_version 1, ENGINE,
    # PINS and the fake worker's command hash, computed at e50ede9 on the export np_runs/d2u2lk/fix2b/base/tree by
    # np_runs/d2u2lk/fix2b/t2/literal_key.py and literal_key2.py (reuse.key direct and that tree's convert(reuse=...)
    # agreed). A literal, so the formula-vs-formula checks are not the only pin (they share the code's reading). The
    # command hash is the SHA-256 of the fake's WORKING-TREE bytes, which follow the checkout's line ends (review
    # Minor 1): {fake worker SHA-256: key} for the CRLF form (core.autocrlf=true) and the LF form (git's blob).
    TIN01_EDITOR_KEYS_E50EDE9 = {
        "32eb190844d709ef9405e9f3a87620ad2ad3bbd00b9ba6a201e1263a987e0fd0":     # CRLF
            "d683dd74cc8e0080ec9f0df753899fc4da69a46050a1f2cbcd1c6da3e026bb0a",
        "1c96616c77b3aef2bdceb451738b5facb8b7c8bb2bb6a78d6b60b59122fca43c":     # LF
            "11a9723e862ce900706de3a7b22effb51294c7461c0ae60c5bc33e9b74d3a18a"}

    def tin01_literal(self):
        fake_sha = sha256(read(ti.FAKE_WORKER))
        self.assertIn(fake_sha, self.TIN01_EDITOR_KEYS_E50EDE9,
                      "the fake worker's bytes are neither the CRLF nor the LF form of e50ede9's: re-derive the literal")
        return self.TIN01_EDITOR_KEYS_E50EDE9[fake_sha]

    def test_listed_key_changes_unlisted_same(self):
        """Fix 2b P6 / G4 (Review Focus 4): an unlisted job's key is today's (today's formula, and the literal computed
        at e50ede9); a listed job's key is reuse.key(..., alternate_command_hash(<its route's command hash>)) and is not
        today's. A caller's worker command has no alternate mode, so the listed job still runs it (P6). Re-import scope:
        after a run without the list, a run with it serves the unlisted recipe and converts the listed one again."""
        recs = [ti.recipe("tin01", 1, "tin00"), ti.recipe("kas00", 5, "kas01")]
        base = reuse.command_hash([sys.executable, "-B", ti.FAKE_WORKER])

        def today(spec, route="editor", command_hash=base):
            return reuse.key(spec, route, 1, dict(ENGINE), copy.deepcopy(PINS), command_hash)
        r0 = self.run_convert(recs, "c0")                                   # today: no list (the default)
        self.assertEqual([self.entry(r0, a)["key"] for a in ("tin01", "kas00")], [today(recs[0]), today(recs[1])])
        self.assertEqual(self.entry(r0, "tin01")["key"], self.tin01_literal())
        r1 = self.run_convert(recs, "c1", alternate_assets=frozenset({"kas00"}))
        tin, kas = self.entry(r1, "tin01"), self.entry(r1, "kas00")
        self.assertEqual([(e["route"], e["status"]) for e in (tin, kas)], [("editor", "ok"), ("editor", "ok")])
        self.assertEqual(tin["key"], self.tin01_literal())
        self.assertEqual(tin["key"], today(recs[0]))
        want = reuse.key(recs[1], "editor", 1, dict(ENGINE), copy.deepcopy(PINS), reuse.alternate_command_hash(base))
        self.assertEqual(kas["key"], want)
        self.assertNotEqual(kas["key"], today(recs[1]))
        self.assertEqual((tin["reused"], kas["reused"]), (True, False))
        self.assertEqual((self.calls("tin01"), self.calls("kas00")), (1, 2))   # only the listed recipe ran again
        self.assertEqual([r["argv"][1:2] for r in self.records_of("kas00")], [["--build"], ["--build"]])
        r2 = self.run_convert(recs, "c2", alternate_assets=frozenset({"kas00"}))
        self.assertEqual([self.entry(r2, a)["reused"] for a in ("tin01", "kas00")], [True, True])
        # the pivot route: the listed key covers the PIVOT command's script (a byte-changed copy here), not the editor's
        changed = put(os.path.join(self.tmp, "pivot-copy", "fake_doa2u_worker.py"),
                      read(ti.FAKE_WORKER) + b"\n# the pivot route's script\n")
        pivot_hash = reuse.command_hash([sys.executable, "-B", changed])
        self.assertNotEqual(pivot_hash, base)
        rp = self.run_convert(recs[1:], "cp", pivot_command=lambda python, worker_py: [sys.executable, "-B", changed],
                              route="pivot", alternate_assets=frozenset({"kas00"}))
        kp = self.entry(rp, "kas00")
        self.assertEqual((kp["route"], kp["status"]), ("pivot", "ok"))
        self.assertEqual(kp["key"], today(recs[1], "pivot", reuse.alternate_command_hash(pivot_hash)))
        self.assertNotEqual(kp["key"], today(recs[1], "pivot", reuse.alternate_command_hash(base)))
        # P6: command_hash is never taken of the alternate prefix (its last word is the base name in production): an
        # alternate_command ending in another script still keys on the route's script, so r1's entry serves it
        ra = self.run_convert(recs[1:], "ca", alternate_assets=frozenset({"kas00"}),
                              alternate_command=lambda python, worker_py, b: [sys.executable, "-B", changed])
        self.assertEqual((self.entry(ra, "kas00")["key"], self.entry(ra, "kas00")["reused"]), (want, True))

    def test_solid_key_changes_others_same(self):
        """Fix 3 P4 / D3 (ruling F3-R3): in ONE call on the editor route, a solid job (kas04, also on the alternate
        list), a solid-only job (hit00), an alternate-only job (kas00) and a plain job (tin01), in both list orders:
        the two unlisted-for-solid jobs keep their e195114 keys (computed here with the e195114 formula: command_hash
        of the route's prefix, alternate_command_hash of it for the alternate job; tin01 also against the e50ede9
        literal); each solid job's key is reuse.key(..., solid_command_hash(<route hash>)) and differs from BOTH the
        plain and the alternate key it would have had. The command-hash cache must tell solid from not solid at an
        equal alternate flag (in one order the solid job comes first, in the other the unlisted one)."""
        recs = [ti.recipe("tin01", 1, "tin00"), ti.recipe("kas00", 5, "kas01"), ti.recipe("kas04", 5, "kas01"),
                ti.recipe("hit00", 13, "hit00")]
        alternates, solids = frozenset({"kas00", "kas04"}), frozenset({"kas04", "hit00"})
        base = reuse.command_hash([sys.executable, "-B", ti.FAKE_WORKER])

        def key(spec, command_hash):
            return reuse.key(spec, "editor", 1, dict(ENGINE), copy.deepcopy(PINS), command_hash)
        plain = {s["source"]["asset"]: key(s, base) for s in recs}
        alt = {s["source"]["asset"]: key(s, reuse.alternate_command_hash(base)) for s in recs}
        solid = {s["source"]["asset"]: key(s, reuse.solid_command_hash(base)) for s in recs}
        want = dict(tin01=plain["tin01"], kas00=alt["kas00"], kas04=solid["kas04"], hit00=solid["hit00"])
        self.assertEqual(want["tin01"], self.tin01_literal())
        for a in ("kas04", "hit00"):
            self.assertNotIn(want[a], (plain[a], alt[a]))
        for i, order in enumerate((recs, recs[::-1])):
            with self.subTest(order=[s["source"]["asset"] for s in order]):
                rep = self.run_convert(order, "o%d" % i, alternate_assets=alternates, solid_assets=solids)
                got = {e["asset"]: e["key"] for e in rep["recipes"]}
                self.assertEqual(got, want)
                self.assertEqual({e["asset"]: (e["route"], e["status"]) for e in rep["recipes"]},
                                 dict.fromkeys(want, ("editor", "ok")))
        # the key is never command_hash of the solid prefix (its last word is "editor" in production): a solid_command
        # ending in another script still keys on the route's script
        changed = put(os.path.join(self.tmp, "solid-copy", "fake_doa2u_worker.py"),
                      read(ti.FAKE_WORKER) + b"\n# the solid command's script\n")
        rs = self.run_convert(recs[2:3], "os", alternate_assets=alternates, solid_assets=solids,
                              solid_command=lambda python, worker_py, b: [sys.executable, "-B", changed])
        self.assertEqual(self.entry(rs, "kas04")["key"], want["kas04"])

    def test_key_uses_each_jobs_route_hash(self):
        """Review Minor 2: one call with route=None holds editor- and pivot-route jobs (Kasumi 5, Leon 8), the pivot
        command running a script whose bytes differ from the editor's. Each job's key uses its OWN route's command hash,
        listed (alternate_command_hash of it) or not, so job_key's cache is keyed on the route as well as on whether the
        job is listed."""
        changed = put(os.path.join(self.tmp, "pivot-route", "fake_doa2u_worker.py"),
                      read(ti.FAKE_WORKER) + b"\n# the pivot route's script\n")
        hashes = {"editor": reuse.command_hash([sys.executable, "-B", ti.FAKE_WORKER]),
                  "pivot": reuse.command_hash([sys.executable, "-B", changed])}
        self.assertNotEqual(hashes["editor"], hashes["pivot"])
        recs = [ti.recipe("kas00", 5, "kas01"), ti.recipe("leo03", 8, "leo00"), ti.recipe("kas02", 5, "kas01"),
                ti.recipe("leo04", 8, "leo00")]
        listed = frozenset({"kas02", "leo04"})
        rep = self.run_convert(recs, "c1", pivot_command=lambda python, worker_py: [sys.executable, "-B", changed],
                               alternate_assets=listed)
        for spec in recs:
            asset = spec["source"]["asset"]
            route = "pivot" if spec["source"]["character"] == 8 else "editor"
            h = reuse.alternate_command_hash(hashes[route]) if asset in listed else hashes[route]
            e = self.entry(rep, asset)
            self.assertEqual((e["route"], e["status"], e["key"]),
                             (route, "ok", reuse.key(spec, route, 1, dict(ENGINE), copy.deepcopy(PINS), h)), asset)

    def records_of(self, asset):
        out = []
        for name in sorted(os.listdir(self.records)):
            if name.endswith(".json") and name.rsplit("-", 2)[0] == asset:
                with open(os.path.join(self.records, name), encoding="utf-8") as f:
                    out.append(json.load(f))
        return out

    def test_known_copy_change_reconverts(self):
        """R2 keeps the comparison: an entry made against another known-copy list is not served."""
        recs = [ti.recipe("kas00", 5, "kas01")]
        r1 = self.run_convert(recs, "c1", expected=None)
        self.assertEqual(self.entry(r1, "kas00")["comparison"]["result"], convert.NO_KNOWN_COPY)
        exp = self.expected(["kas00"], "kas01")
        r2 = self.run_convert(recs, "c2", expected=exp)
        self.assertEqual((self.calls("kas00"), self.entry(r2, "kas00")["reused"]), (2, False))
        self.assertEqual(self.entry(r2, "kas00")["comparison"]["result"], convert.SAME)
        r3 = self.run_convert(recs, "c3", expected=exp)
        self.assertEqual((self.calls("kas00"), self.entry(r3, "kas00")["reused"]), (2, True))


# ------------------------------------------------------------------------------------------- the import (--from-game)
class ImportReuseTests(ir.FromGameCase):
    """run_import(from_game=True) with the real convert over the fake worker; the store is <ud>/costumes_work/
    doa2u-reuse; every key input exists, so reuse is on."""

    def setUp(self):
        super().setUp()
        for rel in ("DOA4CharacterEditor.exe", "_internal/python/python.exe", "_internal/worker.py"):
            put(os.path.join(self.engine, *rel.split("/")), b"stand-in")
        self.package = put(os.path.join(self.engine, "_internal", "package.json"), b'{"format": "stand-in"}')
        self.engine_zip = put(os.path.join(self.engine, "_internal", "engine.zip"), b"stand-in zip")
        self.afs = [put(os.path.join(self.doa2u, n), b"afs " + n.encode()) for n in ("datadvd.afs", "datahdd.afs",
                                                                                    "datahdd2.afs")]
        self.xex = put(os.path.join(self.game, "default.xex"), b"synthetic default.xex")
        self.chrtwo = put(os.path.join(self.game, "chrtwo.afs"), b"synthetic chrtwo")
        self.chrone = put(os.path.join(self.game, "chrone.afs"), b"synthetic chrone")       # fix round 1 (I1)
        self.chrthree = put(os.path.join(self.game, "chrthree.afs"), b"synthetic chrthree")
        self.calibration = put(os.path.join(self.engine, "_internal", "data", "calibration.json"), b"{}")
        self.cache = self.p("costumes_work", "doa2u-cache")     # fix round 1 (I3): the default cache, which is swept
        self.recipes = [ti.recipe("tin01", 1, "tin00"), ti.recipe("jan01", 2, "jan00")]
        put(self.xbe, ir.pivot_xbe({2: ti.LEON_PIVOTS}))
        self.records = os.path.join(self.tmp, "records")
        os.makedirs(self.records)
        self.plan_path = put(os.path.join(self.tmp, "fake-plan.json"), b"{}")
        self.env = dict(os.environ, FAKE_D2U_RECORD=self.records, FAKE_D2U_PLAN=self.plan_path)
        self.store_root = self.p("costumes_work", "doa2u-reuse")

    def fn(self):
        def command(python, worker_py):
            return [sys.executable, "-B", ti.FAKE_WORKER]
        return functools.partial(convert.convert, worker_command=command, pivot_command=command, doa4_pins={},
                                 env=self.env, timeout=60)

    def calls(self):
        return len([n for n in os.listdir(self.records) if n.endswith(".json")])

    def conversions(self, report):
        return sum(report["conversions"][r]["totals"]["attempted"] for r in report["conversions"])

    def test_reuse_skips_worker(self):
        r1 = self.run_fg(self.fn())
        n1 = self.calls()
        self.assertEqual(n1, self.conversions(r1))
        self.assertEqual(sorted(r1["conversions"]), ["editor", "pivot"])
        self.assertTrue(all(r1["conversions"][r]["totals"]["ok"] >= 1 for r in ("editor", "pivot")))
        self.assertEqual((r1["reuse"], r1["reused"]), (self.store_root, 0))
        manifest1 = read(os.path.join(self.N, "manifest.txt"))
        self.lines.clear()
        r2 = self.run_fg(self.fn(), clock=ir.T2)
        self.assertEqual(self.calls(), n1)                                         # 0 worker calls
        self.assertEqual(r2["reused"], n1)
        self.assertEqual(read(os.path.join(self.N, "manifest.txt")), manifest1)
        self.assertEqual(tree(self.N), tree(self.p("costumes_old", "doa2u.new-" + ir.S2)))   # run 1's N, superseded
        self.assertIn("@progress %d %d" % (n1, n1), self.lines)
        with open(r2["report_path"], encoding="utf-8") as f:
            self.assertEqual(json.load(f)["reused"], n1)

    def test_key_ignores_library_version(self):
        self.assertEqual(list(inspect.signature(reuse.key).parameters), KEY_PARAMS)
        real = importer.load_data

        def versions(numbers):
            def load(name):
                return dict(numbers) if name == "version.json" else real(name)
            return mock.patch.object(importer, "load_data", load)
        self.run_fg(self.fn())
        n1 = self.calls()
        with versions({"conversion_version": 1, "library_version": 2}):
            r2 = self.run_fg(self.fn(), clock=ir.T2)
        self.assertEqual((self.calls(), r2["reused"]), (n1, n1))
        self.assertEqual(r2["versions"], {"conversion_version": 1, "library_version": 2})
        with versions({"conversion_version": 2, "library_version": 2}):          # control: this one is in the key
            r3 = self.run_fg(self.fn(), clock=T3)
        self.assertEqual((self.calls(), r3["reused"]), (2 * n1, 0))

    def test_input_pins_hash_once_per_run(self):
        # fix 2b ruling R5: the list is fixed here (tin01 listed, jan01 not), not read from the shipped file
        listed = mock.patch.object(convert, "load_alternate_assets", return_value=frozenset({"tin01"}))
        listed.start()
        self.addCleanup(listed.stop)
        real, seen = reuse._sha256, []

        def counting(path):
            seen.append(nc(path))
            return real(path)
        with mock.patch.object(reuse, "_sha256", counting):
            r1 = self.run_fg(self.fn())
        self.assertEqual(sorted(r1["conversions"]), ["editor", "pivot"])           # two convert calls in the run
        engine_files = [os.path.join(d, n) for d, _, names in os.walk(os.path.join(self.engine, "_internal"))
                        for n in names]       # fix round 1 (I1): the fingerprint hashes every file under _internal
        self.assertEqual(len(engine_files), 5)
        pins = [nc(p) for p in [self.xbe, self.xex, self.chrone, self.chrtwo, self.chrthree] + self.afs + engine_files]
        for p in pins:
            with self.subTest(p):
                self.assertEqual(seen.count(p), 1)
        others = {p for p in seen if p not in pins and not p.startswith(nc(self.store_root) + os.sep)}
        # the command hash, per call; fix 2b ruling R5: a listed recipe's command hash also covers alt_worker.py (P6),
        # hashed once in the run (one listed recipe, tin01, on one route; job_key caches per (route, alternate))
        self.assertEqual(others, {nc(ti.FAKE_WORKER), nc(convert.ALT_WORKER)})
        self.assertEqual(seen.count(nc(convert.ALT_WORKER)), 1)
        # the pins reach the key: a changed chrtwo.afs reconverts everything
        n1 = self.calls()
        put(self.chrtwo, b"another chrtwo")
        r2 = self.run_fg(self.fn(), clock=ir.T2)
        self.assertEqual((self.calls(), r2["reused"]), (2 * n1, 0))

    def test_import_removes_stored_attempts(self):
        """R3 / spec 4.7c, as amended by fix round 1's I3 ruling: during library.build the stored attempts hold only
        their KEEP files and the failed attempts are whole; after a ready run every attempt is gone (failed ones too),
        each route keeps its conversion-report.json, and the import report keeps each failure's reason."""
        with open(self.plan_path, "w", encoding="utf-8") as f:   # tin01 fails twice; jan01 fails once, then converts
            json.dump({"tin01": ["nosurface", "nosurface"], "jan01": ["nosurface", "ok"]}, f)
        real, at_build = library.build, {}

        def build(plans, out_dir):
            for route in ("editor", "pivot"):
                at_build[route] = {n: listing(os.path.join(self.cache, route, n))
                                   for n in os.listdir(os.path.join(self.cache, route))
                                   if os.path.isdir(os.path.join(self.cache, route, n))}
            return real(plans, out_dir)
        with mock.patch.object(library, "build", build):
            r = self.run_fg(self.fn())
        self.assertEqual(r["result"], "ready")
        jan = sorted(at_build["pivot"])
        self.assertEqual([n.split("-")[:2] for n in jan], [["jan01", "1"], ["jan01", "2"]])
        self.assertIn("import.log", at_build["pivot"][jan[0]])                     # attempt 1 failed: whole
        self.assertEqual(at_build["pivot"][jan[1]],
                         ["build/", "build/runtime/", "build/runtime/doa2u-chains.bin", "build/runtime/doa2u-surface.bin",
                          "build/runtime/jan00.cat", "build/runtime/jan00.tpr"])
        failed = sorted(n for n in at_build["editor"] if n.startswith("tin01-"))
        self.assertEqual(len(failed), 2)
        for n in failed:
            self.assertIn("import.log", at_build["editor"][n])                       # whole during the build
        self.assertEqual(listing(self.cache), ["editor/", "editor/conversion-report.json", "pivot/",
                                               "pivot/conversion-report.json"])
        reasons = {(e["asset"], e["route"]): e["reason"] for e in r["failed"]}
        self.assertEqual(sorted(reasons), [("tin01", "editor")])
        self.assertRegex(reasons[("tin01", "editor")], r"\Afailed twice: attempt 1: exit code 0 but .*doa2u-surface\.bin "
                                                      r"is missing; attempt 2: exit code 0 but .*doa2u-surface\.bin is "
                                                      r"missing\Z")
        with open(os.path.join(self.cache, "editor", "conversion-report.json"), encoding="utf-8") as f:
            kept = {e["asset"]: e for e in json.load(f)["recipes"]}
        self.assertEqual([run["reason"] is None for run in kept["tin01"]["runs"]], [False, False])

    def test_reuse_off_when_an_input_cannot_be_read(self):
        """A key input that cannot be read turns reuse off for the run (one plain line; never a refusal): nothing is
        stored and the run is still ready."""
        os.remove(self.engine_zip)
        r = self.run_fg(self.fn())
        self.assertEqual(r["result"], "ready")
        self.assertTrue(r["reuse"].startswith("off: "), r["reuse"])
        self.assertIn(self.engine_zip, r["reuse"])
        self.assertEqual(r["reused"], 0)
        self.assertFalse(os.path.exists(self.store_root))
        self.assertEqual(self.out.getvalue().count("conversion reuse: off for this run"), 1)

    def test_no_reuse_without_flag(self):
        """Spec 4.3: without --from-game convert gets no reuse keyword; two runs convert twice, no store is made."""
        self.run_import(self.fn())
        n1 = self.calls()
        r2 = self.run_import(self.fn(), clock=ir.T2)
        self.assertEqual(self.calls(), 2 * n1)
        self.assertNotIn("reused", r2)
        self.assertFalse(os.path.exists(self.store_root))

    def test_engine_file_change_reconverts(self):
        """Fix round 1 (I2): the engine fingerprint reaches every key: one changed byte in a data file under _internal
        (one the worker reads, calibration.json) between two runs gives 0 reused."""
        self.run_fg(self.fn())
        n1 = self.calls()
        put(self.calibration, b"{ }")
        r2 = self.run_fg(self.fn(), clock=ir.T2)
        self.assertEqual((self.calls(), r2["reused"]), (2 * n1, 0))
        r3 = self.run_fg(self.fn(), clock=T3)                                     # control: unchanged since run 2
        self.assertEqual((self.calls(), r3["reused"]), (2 * n1, n1))

    STALE = "f" * 64
    LEFTOVERS = ["costumes_work/doa2u-cache/editor/aya00-1-deadbeef/import.log",
                 "costumes_work/doa2u-cache/editor/aya00-1-deadbeef/build/runtime/package.json",
                 "costumes_work/doa2u-cache/pivot/jan09-2-cafebabe/recipe-input.json",
                 "costumes_work/doa2u-cache/plans/20261101-000000/2/plan.json",
                 "costumes_work/doa2u-cache/stray.txt",
                 "costumes_work/doa2u-reuse/.tmp-0123456789abcdef-01234567/runtime/x.tpr",
                 "costumes_work/doa2u-reuse/%s/entry.json" % STALE,
                 "costumes_work/doa2u-reuse/%s/runtime/x.tpr" % STALE]

    def plant_leftovers(self):
        """What earlier runs leave: old attempts on both routes, an old plans folder, a stray file, a store temp folder
        and a stale store entry."""
        for rel in self.LEFTOVERS:
            put(self.p(*rel.split("/")), b"left by an earlier run")

    def present(self):
        return [rel for rel in self.LEFTOVERS if os.path.lexists(self.p(*rel.split("/")))]

    def test_ready_run_sweeps_leftovers(self):
        """Fix round 1 (I3 ruling): after a ready run the cache holds only each route's conversion-report.json, the
        store holds only the keys this run used or created, and no .tmp-* folder; the next run reuses them all."""
        self.plant_leftovers()
        self.assertEqual(self.present(), self.LEFTOVERS)
        r = self.run_fg(self.fn())
        self.assertEqual(r["result"], "ready")
        self.assertEqual(self.present(), [])
        self.assertEqual(listing(self.cache), ["editor/", "editor/conversion-report.json", "pivot/",
                                               "pivot/conversion-report.json"])
        keys, attempts = set(), 0
        for route in ("editor", "pivot"):
            with open(os.path.join(self.cache, route, "conversion-report.json"), encoding="utf-8") as f:
                entries = json.load(f)["recipes"]
            keys |= {e["key"] for e in entries}
            attempts += sum(len(e["runs"]) for e in entries)
        self.assertEqual(sorted(os.listdir(self.store_root)), sorted(keys))
        self.assertGreaterEqual(attempts, 2)
        # the cache's 4 top-level leftovers (2 old attempts, plans/, stray.txt), the store's 2, and this run's attempts
        self.assertEqual(r["swept"], {"removed": 4 + 2 + attempts, "failed": 0})
        n1 = self.calls()
        r2 = self.run_fg(self.fn(), clock=ir.T2)
        self.assertEqual((self.calls(), r2["reused"]), (n1, n1))
        # fix round 2 (Open 2): a fully reused ready run keeps every entry it used, and the next run reuses them all
        self.assertEqual(sorted(os.listdir(self.store_root)), sorted(keys))
        r3 = self.run_fg(self.fn(), clock=T3)
        self.assertEqual((self.calls(), r3["reused"]), (n1, n1))
        self.assertEqual(sorted(os.listdir(self.store_root)), sorted(keys))

    def ud_state(self):
        """N, M, the store and a sentinel folder beside them, as (path, listing or bytes)."""
        out = {}
        for rel in ("costumes_work/doa2u.new", "costumes_work/doa2u-reuse", "costumes_work/other-tool"):
            out[rel] = listing(self.p(*rel.split("/")))
        out["costumes_work/doa2u.ready"] = read(self.M)
        return out

    def test_cache_beside_the_default_not_swept(self):
        """Fix round 2 (Open 1 ruling): the sweep's only root is <ud>/costumes_work/doa2u-cache. A --cache of
        costumes_work itself, or of another folder inside it, is not swept (one plain line): N, M, the store and a
        sentinel folder beside them stay (the store exactly as it was: every entry was used). The default cache is
        still swept on the same run (the root is always the default)."""
        for name, rel in (("costumes_work itself", "costumes_work"), ("another folder", "costumes_work/elsewhere")):
            with self.subTest(name):
                shutil.rmtree(self.ud)                     # each row starts from its own ground (#1023)
                os.makedirs(self.ud)
                self.out = io.StringIO()
                cache = self.p(*rel.split("/"))
                self.run_fg(self.fn())                     # a ready run first: N, M and the store exist
                put(self.p("costumes_work", "other-tool", "keep.txt"), b"another tool's file")
                for x in self.LEFTOVERS:
                    if "doa2u-cache" in x:
                        put(self.p(*x.split("/")), b"left by an earlier run")
                before = self.ud_state()
                self.out = io.StringIO()
                r = self.run_fg(self.fn(), clock=ir.T2, cache=cache)
                self.assertEqual((r["result"], r["reused"]), ("ready", self.conversions(r)))
                after = self.ud_state()
                self.assertEqual(after["costumes_work/other-tool"], ["keep.txt"])
                self.assertTrue(os.path.isfile(os.path.join(self.N, "manifest.txt")))
                self.assertTrue(os.path.isfile(self.M))
                self.assertEqual(after["costumes_work/doa2u-reuse"], before["costumes_work/doa2u-reuse"])
                self.assertEqual(self.out.getvalue().count("the conversion cache %s is not swept" % cache), 1)
                self.assertEqual([x for x in self.present() if "doa2u-cache" in x], [])     # the default: swept

    def test_sweep_listdir_error_is_a_warning(self):
        """Fix round 2 (Minor 3): a listing that fails (the store here) is one warning line; the run ends ready and the
        cache is still swept."""
        self.plant_leftovers()
        real, store = os.listdir, nc(self.store_root)

        def listdir(path="."):
            if nc(path) == store:
                raise PermissionError(13, "Access is denied", path)
            return real(path)
        with mock.patch.object(importer.os, "listdir", listdir):
            r = self.run_fg(self.fn())
        self.assertEqual(r["result"], "ready")
        self.assertEqual(self.out.getvalue().count("warning: %s could not be listed" % self.store_root), 1)
        self.assertEqual([x for x in self.present() if "doa2u-cache" in x], [])
        self.assertTrue(os.path.isdir(self.p("costumes_work", "doa2u-reuse", self.STALE)))

    @unittest.skipUnless(os.name == "nt", "directory junctions are Windows only")
    def test_sweep_never_follows_a_junction(self):
        """Fix round 2 (Minor 6 ruling): a junction as the cache root is not entered or emptied; a junction as a child
        of a route folder is left in place; their targets' sentinel files survive; one plain line each."""
        import _winapi
        target = os.path.join(self.tmp, "elsewhere")
        sentinel = put(os.path.join(target, "editor", "old-1-0badf00d", "sentinel.txt"), b"another tree")
        os.makedirs(self.p("costumes_work"))
        _winapi.CreateJunction(target, self.cache)                  # the default cache is a junction
        r = self.run_fg(self.fn())
        self.assertEqual(r["result"], "ready")
        self.assertTrue(os.path.isfile(sentinel))
        self.assertEqual(self.out.getvalue().count("the conversion cache %s is a junction or link" % self.cache), 1)
        os.rmdir(self.cache)                                       # removes the junction only
        self.assertTrue(os.path.isfile(sentinel))
        self.out = io.StringIO()
        self.plant_leftovers()
        child = self.p("costumes_work", "doa2u-cache", "editor", "linked-1-abcdef01")
        _winapi.CreateJunction(target, child)
        r = self.run_fg(self.fn(), clock=ir.T2)
        self.assertEqual(r["result"], "ready")
        self.assertTrue(os.path.isfile(sentinel))
        self.assertTrue(os.path.lexists(child))
        self.assertEqual(self.out.getvalue().count("left in place: %s is a junction or link" % child), 1)
        self.assertEqual([x for x in self.present() if "doa2u-cache" in x], [])

    def test_non_ready_run_sweeps_nothing(self):
        """Fix round 1 (I3 ruling): a run that does not end ready (refused before converting, no outfit survived, the
        ready marker not written) leaves every earlier leftover where it was."""
        real = importer._rename

        def deny_m(src, dst):
            if dst == self.M:
                raise PermissionError(13, "denied", dst)
            return real(src, dst)
        rows = [("refused before converting", {}, None, ImportRefused("x.xex", "boom")),
                ("no outfit survived", {"tin01": ["nosurface"] * 2, "jan01": ["nosurface"] * 2}, None, None),
                ("ready marker not written", {}, deny_m, None)]
        for name, plan, rename, derive_error in rows:
            with self.subTest(name):
                shutil.rmtree(self.ud)                     # each row starts from its own ground (#1023)
                os.makedirs(self.ud)
                with open(self.plan_path, "w", encoding="utf-8") as f:
                    json.dump(plan, f)
                self.derive_error = derive_error
                self.plant_leftovers()
                with mock.patch.object(importer, "_rename", rename or real):
                    e = self.refused_fg(self.fn())
                self.assertEqual(self.present(), self.LEFTOVERS, str(e))
        self.derive_error = None

    def test_reuse_off_run_removes_store_temps_only(self):
        """With reuse off for the run (an unreadable input), a ready run still removes the store's .tmp-* folders, but
        judges no entry stale: the stale-looking entry stays for the next run that can read its inputs."""
        self.plant_leftovers()
        os.remove(self.engine_zip)
        r = self.run_fg(self.fn())
        self.assertEqual((r["result"], r["reuse"][:5]), ("ready", "off: "))
        left = self.present()
        self.assertEqual(left, [rel for rel in self.LEFTOVERS if self.STALE in rel])

    def test_cache_outside_costumes_work_not_swept(self):
        """A --cache outside costumes_work is not swept (one plain line); the default cache under costumes_work still
        is."""
        self.plant_leftovers()
        outside = os.path.join(self.tmp, "outside-cache")
        old = put(os.path.join(outside, "editor", "old-1-0badf00d", "import.log"), b"not ours alone")
        r = self.run_fg(self.fn(), cache=outside)
        self.assertEqual(r["result"], "ready")
        self.assertTrue(os.path.isfile(old))
        self.assertTrue(any(n.startswith("tin01-") for n in os.listdir(os.path.join(outside, "editor"))))
        self.assertEqual(self.out.getvalue().count("the conversion cache %s is not swept" % outside), 1)
        self.assertEqual([rel for rel in self.present() if "doa2u-cache" in rel], [])

    def test_sweep_tolerates_a_held_file(self):
        """Fix round 1 (I3 ruling): a leftover held briefly (two denials) is removed on a retry; one that stays held is
        one plain warning line, and the run still ends ready with everything else swept."""
        self.plant_leftovers()
        brief = self.p("costumes_work", "doa2u-cache", "editor", "aya00-1-deadbeef")
        held = self.p("costumes_work", "doa2u-cache", "pivot", "jan09-2-cafebabe")
        real, denied = shutil.rmtree, []

        def rmtree(path, *a, **k):
            if nc(path) == nc(held) or (nc(path) == nc(brief) and denied.count(brief) < 2):
                denied.append(brief if nc(path) == nc(brief) else held)
                raise PermissionError(13, "Access is denied", path)
            return real(path, *a, **k)
        with mock.patch.object(reuse, "RENAME_WAIT", 0.0), mock.patch.object(reuse.shutil, "rmtree", rmtree):
            r = self.run_fg(self.fn())
        self.assertEqual(r["result"], "ready")
        self.assertEqual(denied.count(brief), 2 if os.name == "nt" else 1)
        if os.name == "nt":
            self.assertFalse(os.path.exists(brief))
        self.assertTrue(os.path.isdir(held))
        self.assertEqual(self.present(), [rel for rel in self.LEFTOVERS if "jan09-2-cafebabe" in rel])
        self.assertEqual(self.out.getvalue().count("warning: %s could not be removed" % held), 1)
        self.assertEqual(r["swept"]["failed"], 1)


if __name__ == "__main__":
    unittest.main()
