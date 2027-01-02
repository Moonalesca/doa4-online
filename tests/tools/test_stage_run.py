"""Tests for the command `stages` (tools/doa2u_importer/stages/run.py and its part of cli.py).

  <the importer's python> -B tests/tools/test_stage_run.py -v        needs numpy and Pillow

Most tests use the small made-up game files of test_stage_convert.py. Class WithTheGames needs the games and says "skipped" with the
variable's name when a folder is not given: DOA2U_TEST_FOLDER, DOA4_TEST_FOLDER and DOA2U_STAGES_REFERENCE, as described there.
User data folders are made here, in the temporary folder; no other one is touched.
"""
import contextlib
import datetime
import errno
import hashlib
import importlib.util
import io
import json
import os
import re
import shutil
import subprocess
import sys
import tempfile
import unittest
from unittest import mock

HERE = os.path.dirname(os.path.abspath(__file__))


def _load(name):
    spec = importlib.util.spec_from_file_location(name, os.path.join(HERE, name + ".py"))
    module = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(module)
    return module


made_up = _load("test_stage_convert")
TOOLS, needs_numpy = made_up.TOOLS, made_up.needs_numpy
if made_up.HAS_NUMPY:
    import numpy as np
    from doa2u_importer import ImportRefused, cli, importer, sources
    from doa2u_importer.stages import convert, kept, motion, pack, run, sounds

STAGES = {"frozen_peaks": "01_frozen_peaks", "new_zack_island": "02_new_zack_island_bc", "aquarium": "03_aquarium_sea"}
ENTRIES = ("stage_GL1.xpr", "sGL1_dat.bin", "stage_BC.xpr", "sBC_dat.bin", "stage_SEA.xpr", "sSEA_dat.bin", "env_GL.wva", "env_BC.wva",
           "env_SEA.wva", "stage_GL2.xpr", "sGL2_dat.bin", "pdg01.xpr", "pdg01.cat")       # the design's table, section 4
WHEN = datetime.datetime(2026, 12, 26, 20, 30, 1)
NEWER = "the finished stages that wait are of a newer version"
REPORT = "stages_work/doa2u-stages-20261226-203001.json"
UPSCALED = ".stage_hd.tp.pak"
VERSION = 7                 # of the made-up list; the older sets here have 3
LOCK_HOLDER = """import sys
sys.path.insert(0, sys.argv[1])
from doa2u_importer import importer
with importer._Lock(sys.argv[2]):
    print("held", flush=True)
    sys.stdin.read()
"""


def sha1(data):
    return hashlib.sha1(data).hexdigest()


def sha256(data):
    return hashlib.sha256(data).hexdigest()


def read(*path):
    with open(os.path.join(*path), "rb") as f:
        return f.read()


def write(data, *path):
    os.makedirs(os.path.dirname(os.path.join(*path)), exist_ok=True)
    with open(os.path.join(*path), "wb") as f:
        f.write(data)


def tree(root):
    """{path: SHA-1, or "folder"} of everything in a folder. The lock file cannot be read while it is held."""
    found = {}
    for folder, folders, files in os.walk(root):
        for name in folders:
            found[os.path.relpath(os.path.join(folder, name), root).replace(os.sep, "/")] = "folder"
        for name in files:
            path = os.path.relpath(os.path.join(folder, name), root).replace(os.sep, "/")
            found[path] = "lock" if name == "doa2u.lock" else sha1(read(folder, name))
    return found


def all_tables():
    """What read_tables gives, made up: test_stage_convert's tables and those of motion.bin."""
    found = made_up.made_up_tables()
    for i, name in enumerate(sorted({name for names in motion.STAGE_TABLES.values() for name in names})):
        found.setdefault(name, np.arange(3 + i, dtype="<f4").reshape(-1, 1))
    return found


BUILT, RIGHT, DONE = {}, {}, {}


def once(work):
    """The same function, which works out each answer once. For parts of the converter that depend on nothing but their arguments."""
    def answer(*arguments):
        key = work, arguments
        if key not in DONE:
            DONE[key] = work(*arguments)
        return DONE[key]
    return answer


def built(name, files=None, log=None):
    """convert.build_stage of the unchanged made-up files, made once: it takes seconds and has its own tests."""
    if name not in BUILT:
        with made_up.Files() as own:
            BUILT[name] = REAL_BUILD(name, own.sources())
    if log:
        log("built %s" % name)
    return BUILT[name]


def unpacked(stage, files):
    """{file: bytes} of a stage as the converter's parts give it, without the command; made once from the unchanged made-up files."""
    tp, dat = built(STAGES[stage])
    if stage not in RIGHT:
        RIGHT[stage] = {"stage.tp": tp, "stage_dat.bin": dat, "motion.bin": motion.write_motion(stage, all_tables()),
                        **sounds.build_sounds(STAGES[stage], files)}
    return RIGHT[stage]


@needs_numpy
class Command(unittest.TestCase):
    """The command with made-up games in one folder that has a space and letters outside ASCII."""

    def setUp(self):
        folder = tempfile.TemporaryDirectory()
        self.addCleanup(folder.cleanup)
        self.root = os.path.join(folder.name, "Spiel \u00e9 \u30b2\u30fc\u30e0")
        self.ud = os.path.join(self.root, "user data")
        self.doa2u, self.game = os.path.join(self.root, "DOA2U"), os.path.join(self.root, "DOA4")
        os.makedirs(self.ud)
        self.put_games()
        # The real program is pinned by its SHA-256; test_other_version runs without this stand-in, which gives what
        # check_doa2u gives for the pinned one: its path.
        self.patch(sources, "check_doa2u", lambda folder, work_dir: os.path.join(self.doa2u, "DOA2.xbe"))
        self.patch(convert, "read_tables", lambda **_: all_tables())
        self.patch(convert, "build_stage", built)
        self.patch(sounds, "decode_xbox_adpcm", once(sounds.decode_xbox_adpcm))
        self.patch(pack, "pack", once(pack.pack))
        source = convert.StageSources(*(os.path.join(self.doa2u, name) for name in ("datahdd.afs", "datadvd.afs")),
                                      os.path.join(self.game, "stg.afs"), os.path.join(self.doa2u, "DOA2.xbe"))
        self.right = {stage: unpacked(stage, source) for stage in STAGES}
        self.expected = {"stages_version": VERSION, "doa4": {"stage_AQU.tp": self.size_and_hash(source.doa4("stage_AQU.tp"))},
                         "stages": {stage: {file: self.size_and_hash(data) for file, data in files.items()}
                                    for stage, files in self.right.items()}}
        self.patch(run, "load_data", lambda name: self.expected)
        self.patch(kept, "load_data", lambda name: {"doa2u_xbe": {"sha256": sha256(b"program")}})

    @staticmethod
    def size_and_hash(data):
        return [len(data), sha256(data)]

    def patch(self, where, name, what):
        patched = mock.patch.object(where, name, what)
        patched.start()
        self.addCleanup(patched.stop)

    def put_games(self, **changed):
        with made_up.Files(**changed) as files:
            for name in ("datahdd.afs", "datadvd.afs", "DOA2.xbe"):
                write(read(files.path(name)), self.doa2u, name)
            write(read(files.path("stg.afs")), self.game, "stg.afs")
        write(made_up.archive({}), self.doa2u, "datahdd2.afs")      # the stages do not use it, the folder check wants it

    def arguments(self, *more):
        return ["stages", "--user-data", self.ud, "--game", self.game, "--doa2u", self.doa2u, "--progress", *more]

    def command(self, *arguments):
        """(exit code, lines) of the command line"""
        out = io.TextIOWrapper(io.BytesIO(), encoding="ascii")      # as on a PC with another code page: the lines are UTF-8 anyway
        self.errors = io.StringIO()
        with mock.patch.object(sys, "stdout", out), contextlib.redirect_stderr(self.errors), \
                mock.patch.object(run.datetime, "datetime", mock.Mock(now=lambda: WHEN)):
            code = cli.main(list(arguments or self.arguments()))
        return code, out.buffer.getvalue().decode("utf-8").splitlines()

    def report(self):
        return json.loads(read(self.ud, REPORT))

    def refused(self, code, text, *arguments, report=True):
        """The command refuses with exactly these lines at its end; nothing but the report is new or changed."""
        before = tree(self.ud)
        exit_code, lines = self.command(*arguments)
        self.assertEqual(lines[-2:], ["@refused %s %s" % (code, text), "@result failed -"])
        self.assertEqual(exit_code, 1)
        self.assertEqual(self.errors.getvalue(), "stages refused: %s: %s\n" % (code, text))
        after = tree(self.ud)
        for own in ("stages_work", "stages_work/doa2u.lock", REPORT):
            if own not in before:
                self.assertEqual(own in after, report, own)
                after.pop(own, None)
        self.assertEqual(after, before)
        if report:
            got = self.report()
            self.assertEqual((got["result"], got["refusal"]["code"], got["refusal"]["text"]), ("refused", code, text))
            self.assertTrue(got["refusal"]["cause"] and got["refusal"]["traceback"])

    def installed(self, stages=tuple(STAGES), upscaled=(), version=3, folder="stages/doa2u", marker=None):
        """Puts an older set in place, with bytes that no other version has; {file: bytes}."""
        files, lines = {}, ["version 1", "stages_version %d" % version]
        for stage in stages:
            lines.append("stage %s %d %s" % (stage, version, sha256(stage.encode())))
            names = ["stage.tp.pak", "stage_dat.bin.pak", "motion.bin", "sfx_old_one.wav"]
            for name in names + ["stage_hd.tp.pak"] * (stage in upscaled):
                files["%s.%s" % (stage, name)] = ("older %d %s %s" % (version, stage, name)).encode()
        lines += ["file %s %d %s" % (name, len(data), sha1(data)) for name, data in files.items()]
        manifest = ("\n".join(lines) + "\n").encode()
        for name, data in {**files, "manifest.txt": manifest}.items():
            write(data, self.ud, folder, name)
        if marker:
            write(sha1(manifest).encode() + b"\n", self.ud, marker)
        return files

    def waits(self, version=5, set_aside=False, **more):
        """A finished set that the game has not put in place yet; set_aside: where the game moves it before it starts an import
        (SetFinishedAside in src/doa4_doa2u_import_swap.h)."""
        name = "stages_work/doa2u." + ("finished" if set_aside else "new")
        return self.installed(version=version, folder=name, marker=name + ".ready" if set_aside else "stages_work/doa2u.ready", **more)

    def put_set(self, folder="stages/doa2u", marker=None, stages=tuple(STAGES), upscaled=(), changed=(), version=VERSION, sounds=b"",
                packed=None):
        """Puts a set of this importer's stages in place; {file: bytes}. upscaled: the stages with upscaled textures. changed: the files, as
        in "aquarium.stage.tp", that are not this importer's. sounds: added to each of them, so that sets differ. packed: another way to pack."""
        files, listed = {}, {}
        for stage in stages:
            own = {file: data + b"changed" * ("%s.%s" % (stage, file) in changed) + sounds * file.startswith("sfx_")
                   for file, data in self.right[stage].items()}
            listed[stage] = version, sha256(own["stage_dat.bin"] + own["motion.bin"])
            for file, data in own.items():
                pak = file.startswith("stage")
                files["%s.%s%s" % (stage, file, ".pak" * pak)] = (packed or pack.pack)(data) if pak else data
            if stage in upscaled:
                files[stage + UPSCALED] = b"upscaled " + stage.encode() + sounds
        manifest = run.write_manifest(listed, files)
        shutil.rmtree(os.path.join(self.ud, *folder.split("/")), ignore_errors=True)
        for name, data in {**files, "manifest.txt": manifest}.items():
            write(data, self.ud, folder, name)
        if marker:
            write(sha1(manifest).encode() + b"\n", self.ud, marker)
        return files

    def put_waiting(self, set_aside=False, **more):
        name = "stages_work/doa2u." + ("finished" if set_aside else "new")
        return self.put_set(name, name + ".ready" if set_aside else "stages_work/doa2u.ready", **more)

    def next_start(self):
        """{file: bytes} of the set that the game's next start puts in place, by the table in src/doa4_doa2u_import_swap.h: the new
        one with its marker, else the one set aside with its marker. None: nothing to put in place. A model of the markers only: the
        game also checks the files, which is tested with the real code (tests/host)."""
        work, found = os.path.join(self.ud, "stages_work"), None
        for folder, marker in (("doa2u.finished", "doa2u.finished.ready"), ("doa2u.new", "doa2u.ready")):
            manifest = os.path.join(work, folder, "manifest.txt")
            if os.path.isdir(os.path.join(work, folder)) and os.path.isfile(os.path.join(work, marker)):
                self.assertEqual(read(work, marker), sha1(read(manifest)).encode() + b"\n", "a marker beside a set it does not match")
                found = {name: read(work, folder, name) for name in os.listdir(os.path.join(work, folder)) if name != "manifest.txt"}
        return found

    def no_report(self):
        with contextlib.suppress(FileNotFoundError):
            os.remove(os.path.join(self.ud, *REPORT.split("/")))

    def new_set(self):
        """({stage: (version, fingerprint)}, {file: bytes}) of the finished set, after a look at everything the game will check."""
        folder = os.path.join(self.ud, "stages_work", "doa2u.new")
        manifest = read(folder, "manifest.txt")
        self.assertEqual(read(self.ud, "stages_work/doa2u.ready"), sha1(manifest).encode() + b"\n")
        lines = manifest.decode("ascii").split("\n")
        self.assertEqual((lines[0], lines[-1]), ("version 1", ""))
        rows = [line.split(" ") for line in lines[1:-1]]
        stages = {row[1]: (int(row[2]), row[3]) for row in rows if row[0] == "stage"}
        self.assertEqual(rows[0], ["stages_version", str(min(version for version, _ in stages.values()))])
        self.assertEqual([row[0] for row in rows], ["stages_version"] + ["stage"] * len(stages) + ["file"] * (len(rows) - 1 - len(stages)))
        files = {name: read(folder, name) for name in os.listdir(folder) if name != "manifest.txt"}
        self.assertEqual({row[1]: (int(row[2]), row[3]) for row in rows if row[0] == "file"},
                         {name: (len(data), sha1(data)) for name, data in files.items()})
        return stages, files

    def is_new(self, stage, stages, files):
        """The stage of the set is the one of the converter, by the names the design gives it."""
        right = self.right[stage]
        got = {name.split(".", 1)[1]: data for name, data in files.items() if name.startswith(stage + ".")}
        self.assertEqual(sorted(got), sorted(file + ".pak" * file.startswith("stage") for file in right))
        for file, data in right.items():
            self.assertTrue((pack.unpack(got[file + ".pak"]) if file.startswith("stage") else got[file]) == data, file)
        self.assertEqual(stages[stage], (VERSION, sha256(right["stage_dat.bin"] + right["motion.bin"])))

    def fails_for(self, stage, error):
        def build(name, files, log=None):
            if name == STAGES.get(stage):
                raise error
            return built(name, files, log)
        return mock.patch.object(convert, "build_stage", build)


class Finished(Command):
    def test_three_stages(self):
        games = tree(self.doa2u), tree(self.game)
        code, lines = self.command()
        self.assertEqual((code, self.errors.getvalue()), (0, ""))
        stages, files = self.new_set()
        self.assertEqual(sorted(stages), sorted(STAGES))
        for stage in STAGES:
            self.is_new(stage, stages, files)
        self.assertEqual(lines[-1], "@result ok " + os.path.join(self.ud, *REPORT.split("/")))
        self.assertEqual({name for name in tree(self.ud) if name.count("/") < 2},
                         {"stages_work", "stages_work/doa2u.lock", "stages_work/doa2u.new", "stages_work/doa2u.ready", REPORT,
                          "stages_work/sources"})
        self.assertEqual((tree(self.doa2u), tree(self.game)), games)            # only read
        self.assertEqual((self.report()["result"], self.report()["failed"]), ("ok", []))

    def test_progress_rises_to_its_total(self):
        lines = self.command()[1]
        self.assertEqual(lines[0], "@phase stages")
        rows = [tuple(map(int, line.split(" ")[1:])) for line in lines if line.startswith("@progress ")]
        self.assertEqual(len({total for _, total in rows}), 1)
        counts = [n for n, _ in rows]
        self.assertTrue(all(a < b for a, b in zip(counts, counts[1:])), counts)
        self.assertEqual((counts[0], counts[-1]), (0, rows[0][1]))
        self.assertGreater(len(counts), 3 * 3)
        self.assertLess(lines.index("@progress %d %d" % rows[-1]), len(lines) - 1)

    def test_progress_also_when_a_stage_fails(self):
        with self.fails_for("frozen_peaks", convert.StageError("game-files", "stage_GL1.xpr")):
            counts = [int(line.split(" ")[1]) for line in self.command()[1] if line.startswith("@progress ")]
        self.assertEqual(counts, sorted(set(counts)))
        self.assertEqual(counts[-1], 310)

    def test_without_the_switch_there_are_no_marked_lines(self):
        arguments = self.arguments()
        arguments.remove("--progress")
        code, lines = self.command(*arguments)
        self.assertEqual(code, 0)
        self.assertTrue(lines)
        self.assertEqual([line for line in lines if line.startswith("@")], [])

    def test_started_by_the_game_it_does_the_same(self):
        self.assertEqual(self.command()[0], 0)
        by_hand = self.new_set()
        shutil.rmtree(os.path.join(self.ud, "stages_work"))
        self.assertEqual(self.command(*self.arguments("--from-game"))[0], 0)
        self.assertEqual(self.new_set(), by_hand)

    def test_folders_in_other_letters_and_the_dvds_own_folder(self):
        """Linux players have the names as the disc or a copy tool wrote them."""
        os.rename(self.doa2u, self.doa2u + "x")
        os.makedirs(self.doa2u)
        os.rename(self.doa2u + "x", os.path.join(self.doa2u, "DOA2"))
        os.rename(os.path.join(self.doa2u, "DOA2", "DOA2.xbe"), os.path.join(self.doa2u, "DOA2.xbe"))
        for folder, name in ((os.path.join(self.doa2u, "DOA2"), "datahdd.afs"), (self.game, "stg.afs")):
            os.rename(os.path.join(folder, name), os.path.join(folder, name.upper()))
        self.assertEqual(self.command()[0], 0)
        self.assertEqual(self.command("stages", "--user-data", self.ud, "--game", self.game, "--from-kept")[0], 0)

    def test_an_unfinished_set_is_removed(self):
        old = os.path.join(self.ud, "stages_work", "doa2u.new")
        for marker in (None, b"0" * 40 + b"\n"):
            with self.subTest(marker):
                shutil.rmtree(os.path.join(self.ud, "stages_work"), ignore_errors=True)
                write(b"half", old, "aquarium.stage.tp.pak")
                write(b"version 1\n", old, "manifest.txt")
                write(b"half", self.ud, "stages_work/doa2u.ready.tmp123")
                write(b"mine", self.ud, "stages_work/doa2u.notes")
                if marker:
                    write(marker, self.ud, "stages_work/doa2u.ready")
                self.assertEqual(self.command()[0], 0)
                self.new_set()
                self.assertEqual({name for name in tree(self.ud) if name.count("/") < 2}, {
                    "stages_work", "stages_work/doa2u.lock", "stages_work/doa2u.new", "stages_work/doa2u.ready", REPORT,
                    "stages_work/doa2u.notes", "stages_work/sources"})

    def test_an_unfinished_set_goes_even_if_the_new_run_is_refused(self):
        write(b"half", self.ud, "stages_work/doa2u.new/aquarium.stage.tp.pak")
        os.remove(os.path.join(self.game, "stg.afs"))
        self.assertEqual(self.command()[0], 1)
        self.assertFalse(os.path.exists(os.path.join(self.ud, "stages_work", "doa2u.new")))

    def test_a_marker_alone_goes(self):
        write(b"0" * 40 + b"\n", self.ud, "stages_work/doa2u.ready")
        os.remove(os.path.join(self.game, "stg.afs"))
        self.assertEqual(self.command()[0], 1)
        self.assertFalse(os.path.exists(os.path.join(self.ud, "stages_work", "doa2u.ready")))

    def test_a_finished_set_that_waits_is_kept_until_the_new_one_is_made(self):
        self.assertEqual(self.command()[0], 0)
        os.remove(os.path.join(self.ud, *REPORT.split("/")))
        waiting = self.new_set()
        os.rename(os.path.join(self.game, "stg.afs"), os.path.join(self.game, "away"))
        self.refused("missing-file", "stg.afs")
        os.rename(os.path.join(self.game, "away"), os.path.join(self.game, "stg.afs"))
        os.remove(os.path.join(self.ud, *REPORT.split("/")))
        self.assertEqual(self.command()[0], 0)
        self.assertEqual(self.new_set(), waiting)

    def names(self):
        return {name for name in tree(self.ud) if name.count("/") < 2} - {
            "stages_work", "stages_work/doa2u.lock", "stages_work/sources", REPORT}

    def test_the_replaced_set_is_where_the_game_looks_for_it(self):
        """The game takes the new one, or the replaced one when the new one is damaged; then it goes to stages_old. One that was there
        already goes to stages_old now."""
        first, second = self.waits(4, set_aside=True), self.waits(5)
        self.assertEqual(self.command()[0], 0)
        new = self.new_set()[1]
        self.assertEqual(self.next_start(), new)
        self.assertEqual(self.names(), {"stages_work/doa2u.new", "stages_work/doa2u.ready", "stages_work/doa2u.finished",
                                        "stages_work/doa2u.finished.ready", "stages_old", "stages_old/doa2u.new-20261226-203001"})
        for files, folder in ((first, "stages_old/doa2u.new-20261226-203001"), (second, "stages_work/doa2u.finished")):
            self.assertEqual({name: read(self.ud, folder, name) for name in files}, files)
        shutil.rmtree(os.path.join(self.ud, "stages_work", "doa2u.new"))
        self.assertEqual(self.next_start(), second)

    def test_a_set_the_game_has_set_aside_is_left_there(self):
        """The game removes the marker of a run that it cancels at the last moment, and then puts this one in place."""
        waiting = self.waits(set_aside=True)
        self.assertEqual(self.command()[0], 0)
        self.assertEqual(self.next_start(), self.new_set()[1])
        os.remove(os.path.join(self.ud, "stages_work", "doa2u.ready"))
        self.assertEqual(self.next_start(), waiting)

    def test_temporary_files_of_a_killed_run_go(self):
        ours = ["doa2u.ready.tmp7", "doa2u.part.ready", "doa2u.part.ready.tmp7", "doa2u.finished.ready", "doa2u.finished.ready.tmp7",
                "doa2u.ready.before", "doa2u.finished.ready.before", "doa2u-stages-20260101-000000.json.tmp7", "doa2u-xbe/DOA2.xbe",
                "doa2u-xbe/DOA2.xbe.tmp999", "doa2u-xbe.ours", "doa2u-xbe-1/DOA2.xbe", "doa2u-xbe-1.ours", "sources.new/env_GL.wva"]
        others = ["doa2u.ready.tmp", "doa2u.ready.tmp7x", "xdoa2u.ready.tmp7", "doa2u.other.before", "doa2u-stages-20260101-000000.json",
                  "doa2u-xbe/DOA2.xbe.tmp", "doa2u-xbe/DOA2.xbe.tmp7x", "doa2u-xbe/DOA2.xbe.tmp7.txt",
                  "doa2u-xbe/xDOA2.xbe.tmp7", "doa2u-xbe-2/DOA2.xbe", "xdoa2u-xbe-2.ours"]
        for name in ours + others:
            write(name.encode(), self.ud, "stages_work", name)
        write(b"half", self.ud, "stages_work/doa2u.part/aquarium.stage.tp.pak")
        os.remove(os.path.join(self.game, "stg.afs"))
        self.assertEqual(self.command()[0], 1)
        self.assertEqual({name[len("stages_work/"):] for name in tree(self.ud) if name.startswith("stages_work/")},
                         {*others, "doa2u-xbe", "doa2u-xbe-2", "doa2u.lock", REPORT[len("stages_work/"):]})

    def test_a_file_where_the_set_belongs(self):
        write(b"something", self.ud, "stages_work/doa2u.new")
        path = os.path.join(self.ud, "stages_work", "doa2u.new")
        self.refused("failed", "%s is not a folder; move it away and run again" % path)


class OneStageWrong(Command):
    def test_the_older_one_stays(self):
        older = self.installed(upscaled=("aquarium",))
        self.expected["stages"]["aquarium"]["stage.tp"][1] = "0" * 64
        before = tree(os.path.join(self.ud, "stages"))
        code, lines = self.command()
        self.assertEqual(code, 0)
        self.assertEqual(lines[-1], "@result partial " + os.path.join(self.ud, *REPORT.split("/")))
        stages, files = self.new_set()
        for stage in ("frozen_peaks", "new_zack_island"):
            self.is_new(stage, stages, files)
        self.assertEqual(stages["aquarium"], (3, sha256(b"aquarium")))
        self.assertEqual({name: data for name, data in files.items() if name.startswith("aquarium.")},
                         {name: data for name, data in older.items() if name.startswith("aquarium.")})
        self.assertEqual(len([name for name in files if name.startswith("aquarium.")]), 5)
        self.assertEqual(tree(os.path.join(self.ud, "stages")), before)
        failed, = self.report()["failed"]
        self.assertEqual((failed["stage"], failed["code"], failed["kept_version"]), ("aquarium", "failed", 3))
        self.assertEqual(failed["reason"], "aquarium came out different: stage.tp")

    def test_every_file_counts(self):
        for change in ("another hash", "another size", "one more", "one less"):
            with self.subTest(change):
                expected = json.loads(json.dumps(self.expected))
                files = expected["stages"]["frozen_peaks"]
                if change == "another hash":
                    files["sfx_gl_snow_step1.wav"][1] = "0" * 64
                elif change == "another size":
                    files["sfx_gl_snow_step1.wav"][0] += 1
                elif change == "one more":
                    del files["sfx_gl_snow_step1.wav"]
                else:
                    files["sfx_gl_snow_step9.wav"] = files["sfx_gl_snow_step1.wav"]
                with mock.patch.object(run, "load_data", lambda name: expected):
                    self.assertIn("@result partial", self.command()[1][-1])
                self.assertEqual(sorted(self.new_set()[0]), ["aquarium", "new_zack_island"])
                shutil.rmtree(os.path.join(self.ud, "stages_work"))

    def left_out(self, stage="aquarium"):
        with self.fails_for(stage, convert.StageError("game-files", "stage_SEA.xpr")):
            code, lines = self.command()
        self.assertEqual(code, 0)
        self.assertIn("@result partial ", lines[-1])
        stages, files = self.new_set()
        self.assertEqual(sorted(stages), sorted(set(STAGES) - {stage}))
        self.assertEqual({name.split(".")[0] for name in files}, set(STAGES) - {stage})
        self.assertEqual({version for version, _ in stages.values()}, {VERSION})
        failed, = self.report()["failed"]
        self.assertEqual((failed["stage"], failed["code"], failed["reason"], failed["kept_version"]),
                         (stage, "game-files", "stage_SEA.xpr", None))

    def test_no_older_set(self):
        self.left_out()

    def test_an_older_set_without_that_stage(self):
        self.installed(("frozen_peaks", "new_zack_island"))
        self.left_out()

    def test_a_damaged_older_one_is_not_taken(self):
        older = self.installed()
        manifest = read(self.ud, "stages/doa2u/manifest.txt")
        motion_line = [line for line in manifest.split(b"\n") if line.startswith(b"file aquarium.motion.bin")][0]
        for what, name, data in (
                ("one letter", "aquarium.sfx_old_one.wav", b"Older 3 aquarium sfx_old_one.wav"), ("a file is gone", "aquarium.motion.bin", None),
                ("the list is gone", "manifest.txt", None), ("no list", "manifest.txt", b"version 2\n"),
                ("no text", "manifest.txt", b"\xff\xfe"), ("another folder", "manifest.txt", manifest.replace(b"aquarium.motion", b"aquarium./../motion")),
                ("not in the list", "manifest.txt", manifest.replace(motion_line + b"\n", b""))):
            with self.subTest(what):
                path = os.path.join(self.ud, "stages", "doa2u", name)
                if data is None:
                    os.remove(path)
                else:
                    self.assertNotEqual(data, read(path))
                    write(data, path)
                self.left_out()
                write(older.get(name, manifest), path)
                shutil.rmtree(os.path.join(self.ud, "stages_work"))

    def test_a_damaged_upscaled_file_is_left_out_alone(self):
        self.installed(upscaled=("aquarium",))
        for data in (b"other", None):
            with self.subTest(data):
                path = os.path.join(self.ud, "stages", "doa2u", "aquarium.stage_hd.tp.pak")
                write(data, path) if data else os.remove(path)
                with self.fails_for("aquarium", ValueError("wrong")):
                    self.assertEqual(self.command()[0], 0)
                stages, files = self.new_set()
                self.assertEqual(stages["aquarium"][0], 3)
                self.assertEqual(len([name for name in files if name.startswith("aquarium.")]), 4)
                shutil.rmtree(os.path.join(self.ud, "stages_work"))

    def test_an_older_file_in_use_is_not_lost(self):
        self.installed()
        real = kept.read_file

        def in_use(path):
            if path.endswith("aquarium.motion.bin"):
                raise PermissionError(errno.EACCES, "in use", path)
            return real(path)
        with self.fails_for("aquarium", ValueError("wrong")), mock.patch.object(kept, "read_file", in_use):
            self.refused("locked", "aquarium.motion.bin")

    def test_an_older_file_that_cannot_be_read_costs_that_stage(self):
        self.installed(upscaled=("aquarium",))
        real, folder = kept.read_file, os.path.join(self.ud, "stages", "doa2u")

        def broken(path):
            if path.endswith("aquarium.motion.bin"):
                raise OSError(errno.EIO, "broken disk", path)
            return real(path)
        with mock.patch.object(kept, "read_file", broken):
            self.left_out()
        shutil.rmtree(os.path.join(self.ud, "stages_work"))
        for file, count in (("aquarium.stage_hd.tp.pak", 4), ("aquarium.motion.bin", 0), ("manifest.txt", 0)):
            with self.subTest(file):
                os.remove(os.path.join(folder, file))
                os.mkdir(os.path.join(folder, file))            # opening a folder is a PermissionError on Windows
                with self.fails_for("aquarium", ValueError("wrong")):
                    self.assertEqual(self.command()[0], 0)
                self.assertEqual(len([name for name in self.new_set()[1] if name.startswith("aquarium.")]), count)
                shutil.rmtree(os.path.join(self.ud, "stages_work"))

    def test_the_set_that_waits_comes_before_the_installed_one(self):
        for set_aside in (False, True):
            for what, name, version in (("whole", None, 5), ("damaged", "aquarium.sfx_old_one.wav", 3), ("no marker", None, 3)):
                with self.subTest(what, set_aside=set_aside):
                    older = {3: self.installed(), 5: self.waits(set_aside=set_aside)}
                    if name:
                        write(b"other", self.ud, "stages_work", "doa2u.finished" if set_aside else "doa2u.new", name)
                    if what == "no marker":
                        os.remove(os.path.join(self.ud, "stages_work", "doa2u.finished.ready" if set_aside else "doa2u.ready"))
                    with self.fails_for("aquarium", ValueError("wrong")):
                        self.assertIn("@result partial ", self.command()[1][-1])
                    stages, files = self.new_set()
                    self.assertEqual((sorted(stages), stages["aquarium"]), (sorted(STAGES), (version, sha256(b"aquarium"))))
                    self.assertEqual({file: data for file, data in files.items() if file.startswith("aquarium.")},
                                     {file: data for file, data in older[version].items() if file.startswith("aquarium.")})
                    self.assertEqual(self.report()["failed"][0]["kept_version"], version)
                    shutil.rmtree(os.path.join(self.ud, "stages_work"))

    def test_a_set_with_fewer_stages_does_not_replace_the_one_that_waits(self):
        """A whole stage that this importer does not know is never given up, however many the new set has."""
        error, newer = convert.StageError("game-files", "stage_SEA.xpr"), (*STAGES, "harbour")
        for set_aside in (False, True):
            folder = os.path.join(self.ud, "stages_work", "doa2u.finished" if set_aside else "doa2u.new")
            for what, stages, fails, damaged in (
                    ("no stage fails", newer, None, None), ("one is taken over", newer, error, None),
                    ("one fails and is damaged there", newer, error, "aquarium.motion.bin"), ("it has fewer", ("aquarium", "harbour"), None, None),
                    ("it has that one alone", ("harbour",), None, None)):
                shutil.rmtree(os.path.join(self.ud, "stages_work"), ignore_errors=True)
                with self.subTest(what, set_aside=set_aside), self.fails_for("aquarium" if fails else "none", fails):
                    self.waits(stages=stages, set_aside=set_aside)
                    if damaged:
                        write(b"other", folder, damaged)
                    self.refused("other-version", NEWER)
                    self.assertEqual([failed["stage"] for failed in self.report()["failed"]], ["aquarium"] * bool(fails))

    def test_a_waiting_stage_that_could_not_be_read_once(self):
        """The stage is not taken over then; the set that has it is not replaced by one with fewer."""
        self.waits()
        real, failed = kept.read_file, []

        def hiccup(path):
            if path.endswith("aquarium.motion.bin") and not failed:
                failed.append(path)
                raise OSError(errno.EIO, "bad disk", path)
            return real(path)
        with self.fails_for("aquarium", convert.StageError("game-files", "stage_SEA.xpr")), mock.patch.object(kept, "read_file", hiccup):
            self.refused("game-files", "stage_SEA.xpr")
        self.assertEqual(len(failed), 1)

    def test_only_whole_stages_of_the_set_that_waits_count(self):
        """The game would not list a damaged one, so it is no loss."""
        for name, data in (("harbour.motion.bin", b"other"), ("harbour.stage.tp.pak", None)):
            with self.subTest(name):
                self.waits(stages=(*STAGES, "harbour"))
                path = os.path.join(self.ud, "stages_work", "doa2u.new", name)
                write(data, path) if data else os.remove(path)
                self.assertIn("@result ok ", self.command()[1][-1])
                self.assertEqual(sorted(self.new_set()[0]), sorted(STAGES))
                shutil.rmtree(os.path.join(self.ud, "stages_work"))
        self.waits()
        write(b"other", self.ud, "stages_work/doa2u.new/aquarium.motion.bin")
        self.left_out()
        shutil.rmtree(os.path.join(self.ud, "stages_work"))
        self.waits(stages=("frozen_peaks", "new_zack_island"))      # as many: the newer ones are taken
        self.left_out()

    def test_a_pc_short_of_memory(self):
        """It says nothing about the stage, so the run ends."""
        self.waits()
        with self.fails_for("aquarium", MemoryError()):
            self.refused("failed", "not enough memory")
        self.no_report()

        def build(name, files, log=None):
            try:
                raise MemoryError()
            except MemoryError as e:
                raise convert.StageError("failed", "a picture") from e
        with mock.patch.object(convert, "build_stage", build):
            self.refused("failed", "not enough memory")

    def test_a_fault_of_ours_costs_one_stage_and_is_in_the_report(self):
        with self.fails_for("new_zack_island", AttributeError("no such thing")):
            self.assertEqual(self.command()[0], 0)
        failed, = self.report()["failed"]
        self.assertEqual((failed["code"], failed["cause"]), ("failed", ["AttributeError: no such thing"]))
        self.assertIn("in build", failed["traceback"])
        self.assertIn("built 03_aquarium_sea", self.report()["log"])        # what the converter says is there too


class UpscaledBefore(Command):
    """The older set has upscaled textures, which the new import keeps where they still belong to its stages."""

    def upscaled(self):
        """{stage: bytes} of the upscaled files of the new set, after a run with that set"""
        self.no_report()
        shutil.rmtree(os.path.join(self.ud, "stages_work", "doa2u.part"), ignore_errors=True)
        code, self.lines = self.command()
        self.assertEqual((code, self.lines[-1]), (0, "@result ok " + os.path.join(self.ud, *REPORT.split("/"))))
        stages, files = self.new_set()
        found = {stage: files.pop(stage + UPSCALED) for stage in STAGES if stage + UPSCALED in files}
        for stage in STAGES:
            self.is_new(stage, stages, files)
        return found

    @staticmethod
    def those_of(older):
        return {stage: older[stage + UPSCALED] for stage in STAGES if stage + UPSCALED in older}

    def test_they_are_taken_over(self):
        for upscaled in (tuple(STAGES), ("aquarium",)):
            for what, put in (("installed", self.put_set), ("waits", self.put_waiting),
                              ("set aside by the game", lambda **more: self.put_waiting(set_aside=True, **more))):
                with self.subTest(what, upscaled=upscaled):
                    shutil.rmtree(os.path.join(self.ud, "stages_work"), ignore_errors=True)
                    shutil.rmtree(os.path.join(self.ud, "stages"), ignore_errors=True)
                    older = put(upscaled=upscaled)
                    self.assertEqual(self.upscaled(), self.those_of(older))
                    self.assertEqual(len(self.those_of(older)), len(upscaled))
                    self.assertEqual(len([line for line in self.lines if "are taken over from" in line]), len(upscaled))

    def test_the_set_that_waits_comes_first(self):
        installed = self.put_set(upscaled=("aquarium", "frozen_peaks"), sounds=b"1")
        waiting = self.put_waiting(upscaled=("aquarium",), sounds=b"2")
        self.assertEqual(self.upscaled(), {"aquarium": waiting["aquarium" + UPSCALED], "frozen_peaks": installed["frozen_peaks" + UPSCALED]})

    def test_another_way_to_pack_the_same_originals(self):
        def packed(data):
            with mock.patch.object(pack.zlib, "compress", lambda block, level: REAL_COMPRESS(block, 1)):
                return REAL_PACK(data)
        older = self.put_set(upscaled=STAGES, packed=packed)
        self.assertNotEqual(older["aquarium.stage.tp.pak"], pack.pack(self.right["aquarium"]["stage.tp"]))
        self.assertEqual(self.upscaled(), self.those_of(older))

    def test_they_are_not_those_of_another_stage(self):
        """Each time the two others are taken over, so nothing else keeps this one out."""
        for what, more in (("other textures", {"changed": ("aquarium.stage.tp",)}), ("another floor", {"changed": ("aquarium.stage_dat.bin",)}),
                           ("other tables", {"changed": ("aquarium.motion.bin",)})):
            with self.subTest(what):
                older = self.those_of(self.put_set(upscaled=STAGES, **more))
                del older["aquarium"]
                self.assertEqual(self.upscaled(), older)
                self.assertEqual(self.left_out(), ["the upscaled textures of aquarium are not taken over from %s: they belong to %s"
                                 % (os.path.join(self.ud, "stages", "doa2u"),
                                    "another stage.tp" if what == "other textures" else "another version of the stage")])
                shutil.rmtree(os.path.join(self.ud, "stages_work"))
        self.put_set(upscaled=STAGES, version=VERSION - 1)
        self.assertEqual(self.upscaled(), {})
        self.assertEqual([line.split(": ")[1] for line in self.left_out()], ["they belong to another version of the stage"] * 3)
        for name in ("stages", "stages_work"):
            shutil.rmtree(os.path.join(self.ud, name))
        self.put_set(version=VERSION - 1)
        self.assertEqual((self.upscaled(), [line for line in self.lines if "upscaled" in line]), ({}, []), "there was nothing to leave out")

    def left_out(self):
        return [line for line in self.lines if "are not taken over from" in line]

    def test_a_set_that_does_not_list_the_original(self):
        files = self.put_set(upscaled=("aquarium",))
        path = os.path.join(self.ud, "stages", "doa2u", "manifest.txt")
        lines = read(path).splitlines(True)
        self.assertIn("aquarium.stage.tp.pak", files)
        write(b"".join(line for line in lines if b" aquarium.stage.tp.pak " not in line), path)
        self.assertEqual(self.upscaled(), {})
        line, = self.left_out()
        self.assertTrue(line.endswith(": that set does not list aquarium.stage.tp.pak"), line)

    def test_what_is_damaged_or_in_use_is_left_out(self):
        path = os.path.join(self.ud, "stages", "doa2u", "aquarium")
        for what, file, data in (("one letter", UPSCALED, b"Upscaled aquarium"), ("shorter", UPSCALED, b"upscaled"), ("gone", UPSCALED, None),
                                 ("the original beside it", ".stage.tp.pak", b"other")):
            with self.subTest(what):
                older = self.those_of(self.put_set(upscaled=STAGES))
                del older["aquarium"]
                write(data, path + file) if data else os.remove(path + file)
                self.assertEqual(self.upscaled(), older)
                self.assertTrue([line for line in self.lines if line.startswith("the upscaled textures of aquarium are not taken over from ")])
                shutil.rmtree(os.path.join(self.ud, "stages_work"))
        older = self.those_of(self.put_set(upscaled=STAGES))
        del older["aquarium"]
        with Kept.in_use("aquarium" + UPSCALED):            # the import does not fail for that
            self.assertEqual(self.upscaled(), older)

    def test_a_damaged_one_in_the_set_that_waits(self):
        installed = self.put_set(upscaled=STAGES)
        self.put_waiting(upscaled=STAGES, sounds=b"2")
        write(b"other", self.ud, "stages_work/doa2u.new/aquarium" + UPSCALED)
        self.assertEqual(self.upscaled()["aquarium"], installed["aquarium" + UPSCALED])

    def test_a_damaged_sound_or_floor_does_not_cost_them(self):
        """That is why a player imports again."""
        older = self.put_set(upscaled=STAGES)
        for name in ("aquarium.sfx_sea_arch_hit.wav", "aquarium.stage_dat.bin.pak"):
            self.assertIn(name, older)
            write(b"other", self.ud, "stages/doa2u", name)
        self.assertEqual(self.upscaled(), self.those_of(older))

    def test_what_upscaling_left_behind(self):
        """The pictures go when no stage needs them any more. What `upscale` knew about the stages before goes with each new set."""
        key = "0" * 32 + ".png"
        for upscaled, stay in ((tuple(STAGES), False), (("aquarium", "frozen_peaks"), True)):
            with self.subTest(upscaled):
                shutil.rmtree(os.path.join(self.ud, "stages_work"), ignore_errors=True)
                self.put_set(upscaled=upscaled)
                for name in ("pictures/" + key, "upscale/in/" + key, "built/" + "0" * 32, "doa2u-upscale-failed.json"):
                    write(b"x", self.ud, "stages_work", name)
                self.upscaled()
                left = tree(os.path.join(self.ud, "stages_work"))
                self.assertEqual(["pictures/" + key in left, "pictures" in left, "upscale/in/" + key in left, "built/" + "0" * 32 in left,
                                  "built" in left], [stay] * 5)
                self.assertNotIn("doa2u-upscale-failed.json", left)

    def test_an_import_that_is_refused_leaves_them(self):
        self.put_set(upscaled=STAGES)
        write(b"x", self.ud, "stages_work/pictures", "0" * 32 + ".png")
        write(b"x", self.ud, "stages_work/doa2u-upscale-failed.json")
        os.remove(os.path.join(self.game, "stg.afs"))
        self.refused("missing-file", "stg.afs")

    def test_an_import_whose_set_cannot_be_written_leaves_the_pictures(self):
        self.put_set(upscaled=STAGES)
        write(b"x", self.ud, "stages_work/pictures", "0" * 32 + ".png")
        with mock.patch.object(run, "_write_file", side_effect=OSError(errno.ENOSPC, "full")):
            code, lines = self.command()
        self.assertEqual((code, lines[-1]), (1, "@result failed -"))
        self.assertIn("pictures/" + "0" * 32 + ".png", tree(os.path.join(self.ud, "stages_work")))


class Refused(Command):
    def held_by_another_process(self, path):
        holder = subprocess.Popen([sys.executable, "-B", "-c", LOCK_HOLDER, TOOLS, path], stdin=subprocess.PIPE, stdout=subprocess.PIPE,
                                  creationflags=getattr(subprocess, "CREATE_NO_WINDOW", 0))
        self.addCleanup(holder.stdout.close)
        self.addCleanup(holder.wait, 30)
        self.addCleanup(holder.stdin.close)
        self.assertEqual(holder.stdout.readline().strip(), b"held")

    def test_locked_by_another_process(self):
        self.installed()
        write(b"half", self.ud, "stages_work/doa2u.new/aquarium.stage.tp.pak")      # the other process is at work on it
        write(b"half", self.ud, "stages_work/doa2u.ready.tmp5")
        self.held_by_another_process(os.path.join(self.ud, "stages_work", "doa2u.lock"))
        self.refused("locked", "another DOA2U import is running for this user data", report=False)

    def test_a_drive_without_locks(self):
        self.installed()
        write(b"", self.ud, "stages_work/doa2u.lock")
        with mock.patch("msvcrt.locking" if os.name == "nt" else "fcntl.flock", side_effect=OSError(errno.ENOLCK, "No locks available")):
            self.refused("no-lock", "this file cannot be locked (No locks available), so a second import could not be kept out", report=False)

    def test_the_costume_import_does_not_lock_the_stages(self):
        self.held_by_another_process(os.path.join(self.ud, "costumes_work", "doa2u.lock"))
        self.assertEqual(self.command()[0], 0)

    def test_a_missing_entry_is_named(self):
        self.patch(convert, "build_stage", REAL_BUILD)
        self.installed()
        for name in ("stage_BC.xpr", "env_SEA.wva"):        # one is met in the second stage, one in the third
            with self.subTest(name):
                self.put_games(**{name.replace(".", "__"): None})
                self.refused("missing-file", name)
                os.remove(os.path.join(self.ud, *REPORT.split("/")))

    def test_missing_files_are_named(self):
        for folder, name in ((self.doa2u, "datadvd.afs"), (self.doa2u, "datahdd.afs"), (self.doa2u, "DOA2.xbe"), (self.game, "stg.afs")):
            with self.subTest(name):
                os.rename(os.path.join(folder, name), os.path.join(folder, "away"))
                self.refused("missing-file", name)
                os.rename(os.path.join(folder, "away"), os.path.join(folder, name))
                os.remove(os.path.join(self.ud, *REPORT.split("/")))

    def test_nothing_was_kept(self):
        arguments = ["stages", "--user-data", self.ud, "--game", self.game, "--from-kept", "--progress"]
        self.refused("missing-file", "no DOA2U files were kept", *arguments)

    def test_other_version(self):
        mock.patch.stopall()
        self.addCleanup(mock.patch.stopall)
        self.patch(run.sources, "check_doa2u", REAL_CHECK)
        self.refused("other-version", "DOA2.xbe")

    def test_another_doa4(self):
        """stage_AQU.tp has a part of the stage file in it. Another one gives other stages, which is all the converter can see."""
        def build(name, files, log=None):
            return built(name)[0] + b"other", built(name)[1]
        self.patch(convert, "build_stage", build)
        self.refused("failed", ", ".join("%s came out different: stage.tp" % name for name in STAGES))
        os.remove(os.path.join(self.ud, *REPORT.split("/")))
        aqu = made_up.game_files()["stg.afs"]["stage_AQU.tp"]
        self.put_games(stage_AQU__tp=aqu[:-1] + b"\0")
        self.refused("other-version", "stage_AQU.tp")

    def test_another_doa4_that_gives_the_same_stages(self):
        aqu = made_up.game_files()["stg.afs"]["stage_AQU.tp"]
        self.put_games(stage_AQU__tp=aqu + b"\0")
        self.assertIn("@result ok", self.command()[1][-1])

    def test_no_stage_at_all_leaves_the_installed_ones(self):
        self.installed()
        self.patch(convert, "build_stage", mock.Mock(side_effect=convert.StageError("game-files", "datahdd.afs")))
        self.refused("game-files", "datahdd.afs")
        self.assertEqual([failed["stage"] for failed in self.report()["failed"]], list(STAGES))

    def test_different_faults(self):
        self.patch(convert, "build_stage", mock.Mock(side_effect=[convert.StageError("game-files", "stage_GL1.xpr"), KeyError(5), KeyError(5)]))
        self.refused("failed", "stage_GL1.xpr, KeyError: 5")

    def test_a_stage_larger_than_the_game_takes(self):
        self.patch(convert, "build_stage", REAL_BUILD)
        self.patch(convert, "LARGEST_STAGE", len(built(STAGES["aquarium"])[0]) - 1)
        sizes = {stage: len(self.right[stage]["stage.tp"]) for stage in STAGES}
        self.assertEqual([stage for stage in STAGES if sizes[stage] < convert.LARGEST_STAGE], [])
        self.refused("failed", ", ".join("stage.tp of %s has %d bytes, the game takes %d at most"
                                         % (STAGES[stage], sizes[stage], convert.LARGEST_STAGE) for stage in STAGES))

    def test_a_file_of_the_games_in_use(self):
        self.patch(convert, "build_stage", mock.Mock(side_effect=convert.StageError("locked", "stg.afs")))
        self.refused("locked", "stg.afs")
        os.remove(os.path.join(self.ud, *REPORT.split("/")))
        path = os.path.join(self.doa2u, "datahdd2.afs")

        def in_use(folder, work_dir):
            try:
                raise PermissionError(errno.EACCES, "in use", path)
            except OSError as e:
                raise ImportRefused(path, "could not be read (%s)" % e, code="read-error")
        self.patch(sources, "check_doa2u", in_use)
        self.refused("locked", "datahdd2.afs")

    def test_a_folder_of_ours_in_use(self):
        """A viewer or another program has a file of the set open: Windows refuses to move or remove its folder."""
        def refuses(where, name, at, which):
            real = getattr(where, name)

            def act(*arguments):
                if arguments[which] == at:
                    raise PermissionError(errno.EACCES, "Access is denied", at)
                return real(*arguments)
            return mock.patch.object(where, name, act)
        self.waits()
        folder = os.path.join(self.ud, "stages_work", "doa2u.new")
        with refuses(importer, "_rename", folder, 0):
            code, lines = self.command()
        self.assertEqual((code, lines[-2:]), (1, ["@refused locked %s is in use" % folder, "@result failed -"]))
        self.no_report()
        for name in ("doa2u.new", "doa2u.part"):
            with self.subTest(name):
                shutil.rmtree(os.path.join(self.ud, "stages_work"))
                write(b"half", self.ud, "stages_work", name, "aquarium.stage.tp.pak")
                folder = os.path.join(self.ud, "stages_work", name)
                with refuses(run.reuse, "remove_path", folder, 0):
                    self.refused("locked", "%s is in use" % folder)

    def test_a_finished_set_in_use(self):
        """Its marker or manifest cannot be read now: that says nothing about the set, so the player is to try again."""
        real = kept.read_file
        for set_aside, marker in ((False, "doa2u.ready"), (True, "doa2u.finished.ready")):
            for name in (marker, "doa2u.%s/manifest.txt" % ("finished" if set_aside else "new")):
                with self.subTest(name):
                    shutil.rmtree(os.path.join(self.ud, "stages_work"), ignore_errors=True)
                    self.waits(set_aside=set_aside)
                    path = os.path.join(self.ud, "stages_work", *name.split("/"))

                    def in_use(at):
                        if at == path:
                            raise PermissionError(errno.EACCES, "Permission denied", at)
                        return real(at)
                    with mock.patch.object(kept, "read_file", in_use):
                        self.refused("locked", "%s is in use" % path)

    def test_no_user_data_folder(self):
        gone = os.path.join(self.root, "gone")
        arguments = self.arguments()
        arguments[2] = gone
        self.refused("failed", "there is no user data folder %s" % gone, *arguments, report=False)
        self.assertFalse(os.path.exists(gone))

    def test_wrong_arguments(self):
        both = self.arguments("--from-kept")
        neither = ["stages", "--user-data", self.ud, "--game", self.game]
        for arguments in (both, neither, self.arguments()[:1]):
            self.assertEqual(self.command(*arguments), (2, []))
        self.assertEqual(tree(self.ud), {})


class WritingFails(Command):
    """Everything that is written goes through run._write_file or, for the marker, importer._write_new."""

    def writes(self):
        """The files of one good run in the order they are written, without the kept DOA2U files."""
        order = []
        real_file, real_new = run._write_file, importer._write_new
        with mock.patch.object(run, "_write_file", lambda path, data: (order.append(os.path.basename(path)), real_file(path, data))), \
                mock.patch.object(importer, "_write_new", lambda path, data: (order.append(os.path.basename(path)), real_new(path, data))):
            self.assertEqual(self.command()[0], 0)
        shutil.rmtree(os.path.join(self.ud, "stages_work"))
        kept_files = [*ENTRIES, "DOA2.xbe", "sources.txt"]
        self.assertEqual(sorted(order[-1 - len(kept_files):-1]), sorted(kept_files))      # after the marker, before the report
        return [name for name in order if name not in kept_files]

    def test_the_marker_is_the_last_file_of_the_set(self):
        order = self.writes()
        self.assertEqual(order[-3:], ["manifest.txt", "doa2u.part.ready", os.path.basename(REPORT)])
        self.assertEqual(len(order), 3 * 3 + 10 + 8 + 3 + 3)

    def test_a_failure_at_any_step_leaves_no_marker(self):
        count = len(self.writes()) - 2          # without the marker itself and the report
        real = run._write_file
        for at in range(count):
            done = []

            def fails(path, data):
                done.append(path)
                if len(done) > at:
                    with open(path, "wb") as f:
                        f.write(data[:5])
                    raise OSError(errno.EIO, "broken disk")
                real(path, data)
            with mock.patch.object(run, "_write_file", fails):
                code, lines = self.command()
            self.assertEqual((code, len(done)), (1, at + 1))
            self.assertEqual(lines[-2:], ["@refused failed OSError: [Errno %d] broken disk" % errno.EIO, "@result failed -"])
            self.assertFalse(os.path.exists(os.path.join(self.ud, "stages_work", "doa2u.ready")))
            self.assertEqual(self.report()["step"], "writing the set")
            os.remove(os.path.join(self.ud, *REPORT.split("/")))
        self.assertEqual(self.command()[0], 0)          # the next run clears it all up
        self.new_set()

    def test_a_failure_before_the_set_leaves_no_marker(self):
        for where, name in ((convert, "build_stage"), (sounds, "build_sounds"), (motion, "write_motion"), (pack, "pack"), (run, "write_manifest")):
            with self.subTest(name), mock.patch.object(where, name, mock.Mock(side_effect=OSError(errno.EIO, "broken"))):
                self.assertEqual(self.command()[0], 1)
                self.assertFalse(os.path.exists(os.path.join(self.ud, "stages_work", "doa2u.ready")))
                os.remove(os.path.join(self.ud, *REPORT.split("/")))

    def test_a_full_disk(self):
        self.installed()
        before = tree(os.path.join(self.ud, "stages"))
        real = run._write_file

        def full(path, data):
            if path.endswith("new_zack_island.motion.bin"):
                with open(path, "wb") as f:
                    f.write(data[:5])
                raise OSError(errno.ENOSPC, "No space left on device")       # a write gives no file name
            real(path, data)
        with mock.patch.object(run, "_write_file", full):
            code, lines = self.command()
        self.assertEqual((code, lines[-2:]), (1, ["@refused no-space the disk is full", "@result failed -"]))
        self.assertFalse(os.path.exists(os.path.join(self.ud, "stages_work", "doa2u.new")))
        self.assertFalse(os.path.exists(os.path.join(self.ud, "stages_work", "doa2u.ready")))
        self.assertEqual(tree(os.path.join(self.ud, "stages")), before)
        os.remove(os.path.join(self.ud, *REPORT.split("/")))
        self.assertEqual(self.command()[0], 0)
        for stage in STAGES:
            self.is_new(stage, *self.new_set())

    def test_a_full_disk_at_the_other_writes(self):
        full = OSError(errno.ENOSPC, "No space left on device")

        def xbe_copy(folder, work_dir):
            try:
                raise full
            except OSError as e:
                raise ImportRefused("DOA2.xbe", "could not write the restored copy (%s)" % e, code="no-write")
        with mock.patch.object(sources, "check_doa2u", xbe_copy):
            self.refused("no-space", "the disk is full")
        os.remove(os.path.join(self.ud, *REPORT.split("/")))
        with self.fails_for("aquarium", full):                  # it is about all stages, not this one
            self.refused("no-space", "the disk is full")
        os.remove(os.path.join(self.ud, *REPORT.split("/")))
        real = importer._rename

        def marker(source, target):
            if target.endswith("doa2u.ready"):
                raise full
            real(source, target)
        with mock.patch.object(importer, "_rename", marker):
            self.assertEqual(self.command()[1][-2:], ["@refused no-space the disk is full", "@result failed -"])
        self.assertFalse(os.path.exists(os.path.join(self.ud, "stages_work", "doa2u.ready")))

    def test_a_report_that_cannot_be_written(self):
        real = importer._rename

        def no_report(source, target):
            if target.endswith(".json"):
                raise PermissionError(errno.EACCES, "no")
            real(source, target)
        with mock.patch.object(importer, "_rename", no_report):
            code, lines = self.command()
        self.assertEqual((code, lines[-1]), (0, "@result ok -"))
        self.assertTrue(lines[-2].startswith("warning: "))
        self.new_set()


class Killed(BaseException):
    """The program ends here: nothing in it catches this."""


class OneWaits(Command):
    """A finished set waits for the game's next start while a new run fails or is killed at each of its steps: each file written, each
    rename and each removal."""

    PLACES = {"new": [False], "set aside by the game": [True], "both": [True, False]}

    def put(self, place):
        """Two sets have different bytes; the last one is what the next start would take. The tree of the folder."""
        shutil.rmtree(os.path.join(self.ud, "stages_work"), ignore_errors=True)
        shutil.rmtree(os.path.join(self.ud, "stages_old"), ignore_errors=True)
        self.installed()
        for version, set_aside in enumerate(self.PLACES[place], 5):
            waiting = self.waits(version, set_aside)
        self.assertEqual(self.next_start(), waiting)
        return waiting

    def without_ours(self):
        return {name: data for name, data in tree(self.ud).items()
                if name not in ("stages_work/doa2u.lock", REPORT) and not name.startswith("stages_work/doa2u.part")}

    def steps(self, act):
        """Every step of a run calls act(number, path) first. The report and the kept DOA2U files are no steps: a run goes on without
        them (class Kept)."""
        self.done = []

        def step(real, which):
            def one(*arguments):
                path = arguments[which]
                if ".json" not in path and not os.path.relpath(path, self.ud).startswith(os.path.join("stages_work", "sources")):
                    self.done.append(path)
                    act(len(self.done) - 1, path, *arguments)
                return real(*arguments)
            return one
        patches = contextlib.ExitStack()
        for where, name, which in ((run, "_write_file", 0), (importer, "_rename", 1), (run.reuse, "remove_path", 0)):
            patches.enter_context(mock.patch.object(where, name, step(getattr(where, name), which)))
        return patches

    def each_step(self, place, failure, after):
        """Runs with a failure at step 0, 1, ... until a run ends before its step comes; after(what waited, exit code or None)."""
        at, ended = 0, False
        while not ended:
            waiting = self.put(place)
            before = self.without_ours()

            def act(number, path, *arguments):
                failure(number - at, path, *arguments)
            code = None
            with self.subTest(place, at=at), self.steps(act):
                with contextlib.suppress(Killed):
                    code, self.lines = self.command()
                ended = len(self.done) <= at        # set before the checks: a failed one must not make the loop endless
                if ended:
                    self.assertEqual(code, 0)
                    self.assertGreater(at, 3 * 3 + 21 + 1 + 3)          # files, manifest, marker and the moves
                else:
                    after(waiting, before, code)
            at += 1

    @staticmethod
    def broken(path, *arguments):
        if len(arguments) == 2 and isinstance(arguments[1], bytes):
            with open(path, "wb") as f:
                f.write(arguments[1][:5])
            raise OSError(errno.ENOSPC, "No space left on device")
        raise PermissionError(errno.EACCES, "in use", path)

    def test_a_failure_at_any_step_changes_nothing(self):
        def failure(number, path, *arguments):
            if number == 0:
                self.broken(path, *arguments)

        def after(waiting, before, code):
            if code == 0:       # the new set was in place already
                self.assertEqual(self.next_start(), self.new_set()[1])
            else:
                self.assertEqual(self.without_ours(), before)
        for place in self.PLACES:
            self.each_step(place, failure, after)

    def test_if_the_way_back_fails_too_the_next_start_still_finds_it(self):
        """Also when only its first step fails: going on from there could take the marker of the old set. The first failure is the
        one that is told."""
        for last in (1, 1000):
            def failure(number, path, *arguments):
                if number == 0:
                    self.first = path, arguments[0]     # of a rename: where to, and what was to be moved
                if 0 <= number <= last:
                    self.broken(path, *arguments)

            def after(waiting, before, code):
                self.assertEqual(self.next_start(), self.new_set()[1] if code == 0 else waiting)
                if code != 0 and self.lines[-2] != "@refused no-space the disk is full":
                    self.assertTrue(any(name in self.lines[-2] for name in self.first), self.lines[-2])
            for place in self.PLACES:
                with self.subTest(last=last):
                    self.each_step(place, failure, after)

    def test_killed_at_any_step(self):
        def failure(number, path, *arguments):
            if number == 0:
                try:
                    self.broken(path, *arguments)               # a file is half written
                except OSError:
                    raise Killed()

        def after(waiting, before, code):
            self.assertIsNone(code)
            found = self.next_start()
            if found != waiting:                                # killed after the last move
                self.assertEqual(found, self.new_set()[1])
            stg = os.path.join(self.game, "stg.afs")            # the next run is refused, and has put right what was left
            os.rename(stg, stg + "x")
            try:
                self.no_report()
                self.assertEqual(self.command()[1][-2:], ["@refused missing-file stg.afs", "@result failed -"])
            finally:
                os.rename(stg + "x", stg)
            self.assertEqual(self.next_start(), found)
            names = {name for name in os.listdir(os.path.join(self.ud, "stages_work")) if not name.endswith(".json")}
            self.assertLessEqual(names, {"doa2u.lock", "doa2u.new", "doa2u.ready", "doa2u.finished", "doa2u.finished.ready", "sources"})
            self.assertEqual("doa2u.new" in names, "doa2u.ready" in names)
            self.assertEqual("doa2u.finished" in names, "doa2u.finished.ready" in names)
        for place in self.PLACES:
            self.each_step(place, failure, after)

    def test_the_whole_new_set_is_written_before_anything_moves(self):
        self.put("new")
        with self.steps(lambda *_: None):
            self.assertEqual(self.command()[0], 0)
        moves = [os.path.basename(path) for path in self.done[self.done.index(os.path.join(self.ud, "stages_work", "doa2u.part.ready")) + 1:]]
        self.assertEqual(moves[:5], ["doa2u.finished.ready", "doa2u.finished", "doa2u.ready.before", "doa2u.new", "doa2u.ready"])
        self.assertEqual(sum("doa2u.part" in path for path in self.done), 3 * 3 + 21 + 2)

    def test_the_marker_of_the_replaced_set_is_on_the_disk_before_the_set_moves(self):
        """A power cut could leave it empty otherwise, and a set without its marker does not count."""
        self.put("new")
        work, flushed, real = os.path.join(self.ud, "stages_work"), {}, run._flush

        def flush(path):
            real(path)
            flushed[os.path.basename(path)] = (read(path), os.path.isdir(os.path.join(work, "doa2u.finished")))
        with mock.patch.object(run, "_flush", flush):
            self.assertEqual(self.command()[0], 0)
        self.assertEqual(flushed.get("doa2u.finished.ready"), (read(work, "doa2u.finished.ready"), False))


class Kept(Command):
    """The DOA2U files that a run keeps in stages_work/sources, and the run that uses them instead of the disc."""

    def setUp(self):
        super().setUp()
        self.disc = {name: data for archive in ("datahdd.afs", "datadvd.afs") for name, data in made_up.game_files()[archive].items()}
        self.disc["DOA2.xbe"] = b"program"
        self.sources = os.path.join(self.ud, "stages_work", "sources")

    def from_kept(self, *more):
        return ["stages", "--user-data", self.ud, "--game", self.game, "--from-kept", "--progress", *more]

    def keep(self):
        """A run with the disc; after it only the kept files are there, no set and no report."""
        self.assertIn("@result ok ", self.command()[1][-1])
        self.assertEqual(self.report()["sources"], "kept")
        for name in os.listdir(os.path.join(self.ud, "stages_work")):
            path = os.path.join(self.ud, "stages_work", name)
            if name != "sources":
                shutil.rmtree(path) if os.path.isdir(path) else os.remove(path)

    def no_set(self):
        shutil.rmtree(os.path.join(self.ud, "stages_work", "doa2u.new"))
        os.remove(os.path.join(self.ud, "stages_work", "doa2u.ready"))

    def on_disk(self):
        return {name: read(self.sources, name) for name in os.listdir(self.sources)}

    @staticmethod
    def listing(files):
        """sources.txt as the task words it: `file <name> <size> <sha1>`, sorted."""
        return "".join(sorted("file %s %d %s\n" % (name, len(data), sha1(data)) for name, data in files.items())).encode()

    def test_the_thirteen_entries_and_the_program_are_kept(self):
        self.assertEqual(sorted(self.disc), sorted(ENTRIES + ("DOA2.xbe",)))
        self.keep()
        self.assertEqual(self.on_disk(), {**self.disc, "sources.txt": self.listing(self.disc)})

    def test_the_same_stages_without_the_disc(self):
        """Made from the kept files alone, byte for byte; and the entries that the converter asks for are the ones that are kept."""
        asked, given = set(), []
        for where in (convert.StageSources, convert.KeptSources):
            real = where.doa2u
            self.patch(where, "doa2u", lambda files, name, real=real: (asked.add(name), real(files, name))[1])
        self.patch(convert, "build_stage", REAL_BUILD)
        self.patch(convert, "read_tables", lambda **files: (given.append(files), all_tables())[1])
        self.assertIn("@result ok ", self.command()[1][-1])
        from_disc = self.new_set()
        self.assertEqual(asked, set(ENTRIES))
        kept = tree(self.sources)
        shutil.rmtree(self.doa2u)
        self.no_set()
        self.no_report()
        asked.clear()
        self.assertIn("@result ok ", self.command(*self.from_kept())[1][-1])
        self.assertTrue(self.new_set() == from_disc)
        self.assertEqual((asked, len(given)), (set(ENTRIES), 2))
        self.assertNotIn("sources", self.report())
        self.assertEqual(given[0], given[1])
        self.assertEqual(given[1]["xbe"], b"program")
        self.assertEqual(tree(self.sources), kept)

    def spoiled(self, name, text=None, code="missing-file"):
        """The stages are refused because of this kept file; the installed ones and the kept files stay as they are."""
        self.refused(code, text or name, *self.from_kept())
        self.no_report()

    def test_each_kept_file_must_be_whole(self):
        self.installed()
        self.keep()
        for name in [*self.disc, "sources.txt"]:
            path, good = os.path.join(self.sources, name), read(self.sources, name)
            for what, data in (("short", good[:-1]), ("empty", b""), ("longer", good + b"\0"), ("another byte", bytes([good[0] ^ 1]) + good[1:]),
                               ("missing", None)):
                with self.subTest(name, what=what):
                    os.remove(path)
                    if data is not None:
                        write(data, path)
                    self.spoiled(name)
            os.mkdir(path)                      # opening a folder is a PermissionError on Windows
            self.spoiled(name)
            os.rmdir(path)
            write(good, path)
        self.assertEqual(self.command(*self.from_kept())[0], 0)

    def test_the_list_of_kept_files(self):
        self.keep()
        good = read(self.sources, "sources.txt")
        line = [line for line in good.splitlines(True) if line.startswith(b"file pdg01.cat ")][0]
        for what, data, name in (
                ("a line less", good.replace(line, b""), "sources.txt"), ("more on a line", good.replace(line, line[:-1] + b" x\n"), "sources.txt"),
                ("a line of another kind", good + b"stage x\n", "sources.txt"),
                ("a path", good.replace(b"file pdg01.cat", b"file ../pdg01.cat"), "sources.txt"), ("no text", b"\xff" + good, "sources.txt"),
                ("no size", good.replace(line, b"file pdg01.cat x " + line.split(b" ")[3]), "sources.txt")):
            with self.subTest(what):
                self.assertNotEqual(data, good)
                write(data, self.sources, "sources.txt")
                self.spoiled(name)

    def test_the_program_is_the_pinned_one(self):
        """Its list may agree with it; the number tables stand at fixed places in the one version."""
        self.keep()
        write(b"another", self.sources, "DOA2.xbe")
        write(self.listing({**self.disc, "DOA2.xbe": b"another"}), self.sources, "sources.txt")
        self.spoiled("DOA2.xbe")

    def test_a_kept_file_in_use(self):
        self.keep()
        with self.in_use("sBC_dat.bin"):
            self.spoiled("sBC_dat.bin", code="locked")

    @staticmethod
    def in_use(name):
        real = kept.read_file

        def refuses(path):
            if path.endswith(name):
                raise PermissionError(errno.EACCES, "in use", path)
            return real(path)
        return mock.patch.object(kept, "read_file", refuses)

    def test_kept_files_in_use_are_not_replaced(self):
        """Whether they are whole cannot be told then, whatever the new run made."""
        self.keep()
        first = self.on_disk()
        self.another_disc()
        for fails, result in (("frozen_peaks", "partial"), ("none", "ok")):
            with self.subTest(result):
                with self.in_use("sBC_dat.bin"), self.fails_for(fails, convert.StageError("game-files", "stage_GL1.xpr")):
                    code, lines = self.command()
                self.assertIn("@result %s " % result, lines[-1])
                self.assertEqual(self.on_disk(), first)
                self.assertEqual(self.report()["sources"], "the ones of an earlier run stay: sBC_dat.bin is in use")
                self.assertFalse([line for line in lines if "disc" in line])
                self.no_set()
                self.no_report()

    def test_the_bytes_that_made_the_stages_are_kept(self):
        """The player's folder is another one by the time they are written."""
        self.patch(convert, "build_stage", REAL_BUILD)
        real = run.write_manifest

        def another_game_now(*arguments):
            self.put_games(**{name.replace(".", "__"): data[:-1] + bytes([data[-1] ^ 1]) for name, data in self.disc.items() if name in ENTRIES})
            write(b"Program", self.doa2u, "DOA2.xbe")
            return real(*arguments)
        self.patch(run, "write_manifest", another_game_now)
        self.assertIn("@result ok ", self.command()[1][-1])
        self.assertEqual(self.on_disk(), {**self.disc, "sources.txt": self.listing(self.disc)})

    def test_doa4s_file_still_comes_from_the_game(self):
        self.keep()
        os.remove(os.path.join(self.game, "stg.afs"))
        self.spoiled("stg.afs")

    def test_equal_files_are_kept_as_they_are(self):
        self.keep()
        write(b"mine", self.sources, "note.txt")
        self.assertEqual(self.command()[0], 0)
        self.assertEqual(self.on_disk()["note.txt"], b"mine")
        self.assertEqual(self.report()["sources"], "kept")

    def test_damaged_ones_are_replaced(self):
        self.keep()
        write(b"other", self.sources, "env_GL.wva")
        self.assertEqual(self.command()[0], 0)
        self.assertEqual(self.on_disk(), {**self.disc, "sources.txt": self.listing(self.disc)})
        self.assertEqual([name for name in os.listdir(os.path.join(self.ud, "stages_work")) if "sources" in name], ["sources"])

    def another_disc(self):
        self.disc["env_GL.wva"] += b"\0"
        self.put_games(env_GL__wva=self.disc["env_GL.wva"])

    def test_another_disc(self):
        self.keep()
        self.another_disc()
        self.assertEqual(self.command()[0], 0)
        self.assertEqual(self.on_disk(), {**self.disc, "sources.txt": self.listing(self.disc)})

    def test_a_run_with_a_stage_missing(self):
        """Its files are kept if there are none, but they do not replace whole ones: those may give the stage that failed."""
        error = convert.StageError("game-files", "stage_GL1.xpr")
        with self.fails_for("frozen_peaks", error):
            self.assertIn("@result partial ", self.command()[1][-1])
        first = self.on_disk()
        self.assertEqual(first, {**self.disc, "sources.txt": self.listing(self.disc)})
        self.another_disc()
        self.no_set()
        self.no_report()
        with self.fails_for("frozen_peaks", error):
            code, lines = self.command()
        self.assertIn("@result partial ", lines[-1])
        self.assertEqual(self.on_disk(), first)
        self.assertEqual(self.report()["sources"], "the ones of an earlier run stay")

    def test_the_restored_program_does_not_stay_twice(self):
        """check_doa2u writes a restored copy to stages_work/doa2u-xbe; it goes when the run ends, however it ends."""
        copy, folders = os.path.join(self.ud, "stages_work", "doa2u-xbe"), []

        def restored(folder, work_dir):
            folders.append(work_dir)
            self.assertFalse(os.path.exists(work_dir))
            self.assertTrue(os.path.isfile(work_dir + ".ours"))         # so a killed run's folder is known
            write(b"restored", work_dir, "DOA2.xbe")
            return os.path.join(work_dir, "DOA2.xbe")
        self.patch(sources, "check_doa2u", restored)
        self.assertIn("@result ok ", self.command()[1][-1])
        self.assertEqual(self.on_disk()["DOA2.xbe"], b"restored")
        self.assertFalse(os.path.exists(copy))
        write(b"mine", copy, "note.txt")
        with self.fails_for("aquarium", MemoryError()):
            self.assertEqual(self.command()[0], 1)
        self.assertEqual(os.listdir(copy), ["note.txt"])
        self.assertEqual(folders, [copy, copy + "-1"])
        self.assertEqual([name for name in os.listdir(os.path.dirname(copy)) if name.startswith("doa2u-xbe")], ["doa2u-xbe"])

    def test_the_players_own_program_there(self):
        """A DOA2.xbe in stages_work/doa2u-xbe that no run of ours wrote stays as it is, whatever is picked."""
        self.keep()
        copy = os.path.join(self.ud, "stages_work", "doa2u-xbe")

        def restored(folder, work_dir):
            write(b"restored", work_dir, "DOA2.xbe")
            return os.path.join(work_dir, "DOA2.xbe")
        self.patch(sources, "check_doa2u", restored)
        elsewhere = self.arguments()
        nowhere = [*elsewhere[:elsewhere.index("--doa2u") + 1], os.path.join(self.root, "gone"), "--progress"]
        picks = [("the kept files", self.from_kept(), 0), ("another folder", elsewhere, 0), ("nothing there", nowhere, 1)]
        if os.name == "nt":
            here = [*nowhere]
            here[here.index("--doa2u") + 1] = chr(92) * 2 + "?" + chr(92) + copy
            picks.append(("the folder itself in its long form", here, 0))
            for name in ("datadvd.afs", "datahdd.afs", "datahdd2.afs"):
                write(read(self.doa2u, name), copy, name)
        write(b"the player's own", copy, "DOA2.xbe")
        before = tree(copy)
        for what, arguments, code in picks:
            with self.subTest(what):
                self.no_report()
                self.assertEqual(self.command(*arguments)[0], code)
                self.assertEqual(tree(copy), before)

    def broken_at(self, act):
        """Every write, rename and removal of a run that has to do with the kept files calls act(number, path) first."""
        self.seen = []

        def step(real, which):
            def one(*arguments):
                path = arguments[which]
                if os.path.basename(path).startswith("sources") or "sources.new" in path:
                    self.seen.append(path)
                    act(len(self.seen) - 1, path, *arguments)
                return real(*arguments)
            return one
        patches = contextlib.ExitStack()
        for where, name, which in ((run, "_write_file", 0), (importer, "_rename", 1), (run.reuse, "remove_path", 0)):
            patches.enter_context(mock.patch.object(where, name, step(getattr(where, name), which)))
        return patches

    def each_step(self, older, act, after):
        """Runs with act at the first, the second, ... of those steps until there are no more; the number of steps."""
        at, ended = 0, False
        while not ended:
            shutil.rmtree(os.path.join(self.ud, "stages_work"), ignore_errors=True)
            if older:
                for name, data in {**older, "sources.txt": self.listing(older)}.items():
                    write(data, self.sources, name)
            code = lines = None
            with self.subTest(older=bool(older), at=at), self.broken_at(lambda number, *more: act(*more) if number == at else None):
                with contextlib.suppress(Killed):
                    code, lines = self.command()
                ended = len(self.seen) <= at
            with self.subTest(older=bool(older), at=at):
                if not ended:
                    after(code, lines)
            at += 1
        return at - 1

    def test_a_failure_to_keep_them_does_not_cost_the_stages(self):
        older = {**self.disc, "env_GL.wva": b"of another disc"}

        def full(path, *arguments):
            OneWaits.broken(path, *arguments)

        def after(code, lines):
            self.assertEqual((code, lines[-1]), (0, "@result ok " + os.path.join(self.ud, *REPORT.split("/"))))
            for stage in STAGES:
                self.is_new(stage, *self.new_set())
            names = {name for name in os.listdir(os.path.join(self.ud, "stages_work")) if name.startswith("sources")}
            if self.on_disk_or_none() == {**self.disc, "sources.txt": self.listing(self.disc)}:
                self.assertEqual(self.report()["sources"], "kept")          # only the older ones could not be removed
                return
            self.assertTrue(self.report()["sources"].startswith("not kept: "), self.report()["sources"])
            line, = [line for line in lines if line.startswith("the DOA2U files could not be kept")]
            self.assertIn(line, self.report()["log"])
            self.assertTrue(line.endswith("; those of an earlier run stay" if self.older else "; making the stages again will need the disc"), line)
            self.assertEqual(names, {"sources"} if self.older else set())
            self.no_report()
            self.no_set()
            if self.older:
                self.assertEqual(self.on_disk(), {**self.older, "sources.txt": self.listing(self.older)})
                self.assertEqual(self.command(*self.from_kept())[0], 0)
            else:
                self.spoiled("", "no DOA2U files were kept")
        self.older = None
        self.assertEqual(self.each_step(None, full, after), 14 + 1 + 1)         # the files, their list, the rename
        self.older = older
        self.assertEqual(self.each_step(older, full, after), 14 + 1 + 2 + 1)    # the older ones move away first and go at the end

    def test_what_is_told_when_they_cannot_be_kept(self):
        """The disc is needed again only if no whole files of an earlier run are there."""
        need, stay = "; making the stages again will need the disc", "; those of an earlier run stay"
        real = run._write_file

        def full(path, data):
            if "sources.new" in path:
                raise OSError(errno.ENOSPC, "No space left on device")
            real(path, data)
        for what, spoil, end in (("whole", None, stay), ("damaged", "env_BC.wva", need), ("no list", "sources.txt", need)):
            shutil.rmtree(os.path.join(self.ud, "stages_work"), ignore_errors=True)
            with self.subTest(what):
                self.keep()
                self.another_disc()
                if spoil:
                    write(b"other", self.sources, spoil)
                before = self.on_disk()
                with mock.patch.object(run, "_write_file", full):
                    lines = self.command()[1]
                self.assertIn("the DOA2U files could not be kept (the disk is full)" + end, lines)
                self.assertEqual(self.on_disk(), before)

    def test_the_players_program_where_the_restored_one_goes(self):
        """The picked folder, or the program that was found, is in stages_work/doa2u-xbe: nothing is removed there."""
        copy, away = os.path.join(self.ud, "stages_work", "doa2u-xbe"), os.path.join(self.root, "away")
        archives = ("datadvd.afs", "datahdd.afs", "datahdd2.afs")
        self.patch(sources, "check_doa2u", REAL_CHECK)

        def link(path, to):
            if os.name == "nt":
                import _winapi
                _winapi.CreateJunction(to, path)
            else:
                os.symlink(to, path)
        picks = [("the folder itself", "", copy), ("a folder in it", "disc", os.path.join(copy, "disc")),
                 ("without archives", None, copy), ("through a link", "", os.path.join(away, "link")),
                 ("only the program is in it", "", os.path.join(away, "pick"))]
        if os.name == "nt":
            picks.append(("in other letters", "", copy.upper()))
        def clear():
            for path in (os.path.join(away, "link"), os.path.join(away, "pick", "DOA2")):
                if os.path.lexists(path):
                    os.rmdir(path) if os.name == "nt" else os.remove(path)      # the link, not what it leads to
            for folder in (away, os.path.join(self.ud, "stages_work")):
                shutil.rmtree(folder, ignore_errors=True)
        for what, place, pick in picks:
            clear()
            with self.subTest(what):
                write(b"the player's own", copy, "DOA2.xbe")
                write(b"", copy + ".ours")          # a killed run made the folder
                for name in archives if place is not None else ():
                    write(read(self.doa2u, name), copy, place, name)
                os.makedirs(away)
                if what == "through a link":
                    link(pick, copy)
                elif what == "only the program is in it":
                    os.mkdir(pick)
                    link(os.path.join(pick, "DOA2"), copy)
                before = tree(copy)
                arguments = self.arguments()
                arguments[arguments.index("--doa2u") + 1] = pick
                self.assertEqual(self.command(*arguments)[0], 1)
                self.assertEqual(tree(copy), before)
        clear()
        # A folder beside it whose name starts the same is another folder.
        pick = copy + "2"
        for name in (*archives, "DOA2.xbe"):
            write(read(self.doa2u, name), pick, name)
        write(b"restored", copy, "DOA2.xbe")
        write(b"", copy + ".ours")
        arguments[arguments.index("--doa2u") + 1] = pick
        self.command(*arguments)
        self.assertEqual((os.path.exists(copy), os.path.exists(os.path.join(pick, "DOA2.xbe"))), (False, True))

    def on_disk_or_none(self):
        return self.on_disk() if os.path.isdir(self.sources) else None

    def test_killed_while_they_are_kept(self):
        """The next run finds the older ones or the new ones whole, and nothing half written stays."""
        older = {**self.disc, "env_GL.wva": b"of another disc"}

        def killed(path, *arguments):
            with contextlib.suppress(OSError):
                OneWaits.broken(path, *arguments)
            raise Killed()

        def after(code, lines):
            self.assertIsNone(code)
            self.new_set()
            stg = os.path.join(self.game, "stg.afs")
            os.rename(stg, stg + "x")
            try:
                self.no_report()
                self.assertEqual(self.command()[1][-2:], ["@refused missing-file stg.afs", "@result failed -"])
            finally:
                os.rename(stg + "x", stg)
            names = {name for name in os.listdir(os.path.join(self.ud, "stages_work")) if name.startswith("sources")}
            self.assertEqual(names, {"sources"} if self.older else set())
            if self.older:
                self.assertIn(self.on_disk(), [{**files, "sources.txt": self.listing(files)} for files in (self.disc, self.older)])
        for self.older, steps in ((None, 16), (older, 18)):
            self.assertEqual(self.each_step(self.older, killed, after), steps)


class ExpectedFiles(Command):
    def test_the_list(self):
        target = os.path.join(self.root, "list.json")
        self.patch(run, "load_data", mock.Mock(side_effect=AssertionError("the list is not read to make it")))
        self.assertEqual(self.command(*self.arguments("--write-expected", target))[0], 0)
        first = read(target)
        self.assertEqual(json.loads(first), {**self.expected, "stages_version": 1})
        self.assertFalse(os.path.exists(os.path.join(self.ud, "stages_work", "doa2u.new")))
        self.assertEqual(self.command(*self.arguments("--write-expected", target))[0], 0)
        self.assertEqual(read(target), first)
        # Another file means another version, so that players are offered the new stages.
        write(first.replace(sha256(self.right["aquarium"]["motion.bin"]).encode(), b"0" * 64), target)
        self.assertNotEqual(read(target), first)
        self.assertEqual(self.command(*self.arguments("--write-expected", target))[0], 0)
        self.assertEqual(json.loads(read(target)), {**self.expected, "stages_version": 2})

    def test_not_from_the_game_and_not_from_a_failed_stage(self):
        target = os.path.join(self.root, "list.json")
        self.refused("failed", "the list of expected files is not made by the game", *self.arguments("--write-expected", target, "--from-game"))
        os.remove(os.path.join(self.ud, *REPORT.split("/")))
        with self.fails_for("aquarium", convert.StageError("game-files", "stage_SEA.xpr")):
            self.refused("game-files", "stage_SEA.xpr", *self.arguments("--write-expected", target))
        self.assertFalse(os.path.exists(target))

    def test_the_list_in_the_package(self):
        """Sizes and hashes, and nothing else, for the files the converter makes."""
        got = json.loads(read(TOOLS, "doa2u_importer", "data", "expected_stages.json"))
        self.assertGreaterEqual(got.pop("stages_version"), 1)
        self.assertEqual({stage: sorted(files) for stage, files in got["stages"].items()},
                         {stage: sorted(files) for stage, files in self.right.items()})
        self.assertEqual((sorted(got), list(got["doa4"])), (["doa4", "stages"], ["stage_AQU.tp"]))
        for files in (got["doa4"], *got["stages"].values()):
            for size, digest in files.values():
                self.assertTrue(isinstance(size, int) and re.fullmatch("[0-9a-f]{64}", digest))


@needs_numpy
class AsTheGameStartsIt(unittest.TestCase):
    def test_a_process_of_its_own(self):
        """Nothing here is patched: the arguments, the exit code and UTF-8 on the other end of a pipe."""
        with tempfile.TemporaryDirectory() as folder:
            ud = os.path.join(folder, "\u00e9 \u30b2\u30fc\u30e0 data")
            os.makedirs(ud)
            got = subprocess.run([sys.executable, "-E", "-s", "-B", "-m", "doa2u_importer", "stages", "--user-data", ud, "--game", folder,
                                  "--doa2u", folder, "--from-game", "--progress"], cwd=TOOLS, capture_output=True, timeout=100,
                                 creationflags=getattr(subprocess, "CREATE_NO_WINDOW", 0))
            lines = got.stdout.decode("utf-8").splitlines()
            report, = [name for name in os.listdir(os.path.join(ud, "stages_work")) if name.endswith(".json")]
            self.assertEqual(lines, ["@phase stages", "@progress 0 310", "report: " + os.path.join(ud, "stages_work", report),
                                     "@refused missing-file datadvd.afs", "@result failed -"])
            self.assertEqual((got.returncode, got.stderr.split()), (1, b"stages refused: missing-file: datadvd.afs".split()))

    def test_without_numpy_or_pillow(self):
        code = ("import sys; sys.path.insert(0, sys.argv[1]); sys.modules[sys.argv[2]] = None; from doa2u_importer import cli; "
                "sys.exit(cli.main(sys.argv[3:]))")
        with tempfile.TemporaryDirectory() as folder:
            for module in ("numpy", "PIL"):
                for progress in (["--progress"], []):
                    got = subprocess.run([sys.executable, "-B", "-c", code, TOOLS, module, "stages", "--user-data", folder, "--game", folder,
                                          "--doa2u", folder, *progress], capture_output=True, timeout=100)
                    lines = got.stdout.decode("utf-8").splitlines()
                    self.assertEqual((got.returncode, len(lines)), (1, 2 * len(progress)), got.stderr)
                    self.assertTrue(got.stderr.startswith(b"stages refused: failed: ") and module.encode() in got.stderr, got.stderr)
                    if progress:
                        self.assertTrue(lines[0].startswith("@refused failed ") and module in lines[0], lines)
                        self.assertEqual(lines[1], "@result failed -")
            self.assertEqual(os.listdir(folder), [])

    def test_the_costume_import_does_not_load_numpy(self):
        code = "import sys; sys.path.insert(0, sys.argv[1]); from doa2u_importer import cli; cli.parser(); print('numpy' in sys.modules)"
        got = subprocess.run([sys.executable, "-B", "-c", code, TOOLS], capture_output=True, timeout=100)
        self.assertEqual(got.stdout.split(), [b"False"])


@needs_numpy
class WithTheGames(unittest.TestCase):
    def setUp(self):
        folder = tempfile.TemporaryDirectory()
        self.addCleanup(folder.cleanup)
        self.ud = folder.name
        self.games = made_up.folder_of("DOA2U_TEST_FOLDER"), made_up.folder_of("DOA4_TEST_FOLDER")

    def run_stages(self, **changed):
        lines = []
        with contextlib.redirect_stdout(io.StringIO()):
            try:
                run.run_stages(self.ud, **{"game_dir": self.games[1], "doa2u_dir": self.games[0], "from_game": True,
                                           "progress": lines.append, **changed})
            except run.StagesRefused:
                pass
        return lines

    def test_the_set_is_the_converters(self):
        reference = made_up.folder_of("DOA2U_STAGES_REFERENCE")
        self.assertTrue(self.run_stages()[-1].startswith("@result ok "))
        new = os.path.join(self.ud, "stages_work", "doa2u.new")
        want = {"manifest.txt"}
        for stage, folder in STAGES.items():
            for file in ("stage.tp", "stage_dat.bin"):
                want.add("%s.%s.pak" % (stage, file))
                right = read(reference, folder, "original", file)
                got = read(new, "%s.%s.pak" % (stage, file))
                self.assertTrue(got == pack.pack(right), "%s of %s" % (file, stage))
                self.assertTrue(pack.unpack(got) == right)
            for file in os.listdir(os.path.join(reference, folder, "sounds")):
                want.add("%s.%s" % (stage, file))
                self.assertTrue(read(new, "%s.%s" % (stage, file)) == read(reference, folder, "sounds", file), file)
            want.add(stage + ".motion.bin")
            motion.read_motion(read(new, stage + ".motion.bin"))
        self.assertEqual(set(os.listdir(new)), want)

    def test_the_same_from_the_kept_files(self):
        self.assertTrue(self.run_stages()[-1].startswith("@result ok "))
        work = os.path.join(self.ud, "stages_work")
        self.assertEqual(set(os.listdir(os.path.join(work, "sources"))), {*ENTRIES, "DOA2.xbe", "sources.txt"})
        from_disc, kept_files = tree(os.path.join(work, "doa2u.new")), tree(os.path.join(work, "sources"))
        shutil.rmtree(os.path.join(work, "doa2u.new"))
        os.remove(os.path.join(work, "doa2u.ready"))
        self.assertTrue(self.run_stages(doa2u_dir=None, from_kept=True)[-1].startswith("@result ok "))
        self.assertEqual(tree(os.path.join(work, "doa2u.new")), from_disc)
        self.assertEqual(tree(os.path.join(work, "sources")), kept_files)
        self.assertFalse(os.path.exists(os.path.join(work, "doa2u-xbe")))

    def test_a_stage_over_the_games_room_is_refused(self):
        self.assertEqual(convert.LARGEST_STAGE, 44564480)
        real = convert.build_doa4_stage_tp

        def too_large(*arguments):
            stage, stats = real(*arguments)
            return stage.ljust(44564481, b"\0"), stats
        with mock.patch.object(convert, "build_doa4_stage_tp", too_large):
            lines = self.run_stages()
        self.assertEqual(lines[-1], "@result failed -")
        self.assertRegex(lines[-2], r"^@refused failed stage\.tp of 01_frozen_peaks has 44564481 bytes, the game takes 44564480 at most, ")
        self.assertFalse(os.path.exists(os.path.join(self.ud, "stages_work", "doa2u.new")))


if made_up.HAS_NUMPY:
    REAL_BUILD, REAL_CHECK = convert.build_stage, sources.check_doa2u
    REAL_PACK, REAL_COMPRESS = pack.pack, pack.zlib.compress

if __name__ == "__main__":
    unittest.main()
