"""Tests for the command `upscale` (tools/doa2u_importer/stages/upscale.py and its part of cli.py).

  <the importer's python> -B tests/tools/test_stage_upscale.py -v        needs numpy and Pillow

The upscaler is fake_upscaler.py, started as a program of its own; pictures and game files are made up. Class WithTheGames needs the games
and says "skipped" with the variable's name without them: DOA2U_TEST_FOLDER, DOA4_TEST_FOLDER.
"""
import collections
import contextlib
import errno
import gc
import importlib.util
import io
import itertools
import json
import os
import shutil
import signal
import subprocess
import sys
import tempfile
import time
import unittest
import weakref
from unittest import mock

HERE = os.path.dirname(os.path.abspath(__file__))


def _load(name):
    spec = importlib.util.spec_from_file_location(name, os.path.join(HERE, name + ".py"))
    module = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(module)
    return module


stage_run = _load("test_stage_run")
made_up, needs_numpy = stage_run.made_up, stage_run.needs_numpy
read, write, tree, sha1, sha256 = stage_run.read, stage_run.write, stage_run.tree, stage_run.sha1, stage_run.sha256
if made_up.HAS_NUMPY:
    import numpy as np
    from PIL import Image
    from doa2u_importer import cli, importer, reuse
    from doa2u_importer.stages import StagesRefused, convert, kept, pack, upscale

FAKE = os.path.join(HERE, "fake_upscaler.py")
REPORT = "stages_work/doa2u-upscale-20261226-203001.json"
NEVER = 10 ** 15            # free bytes, or tries
if os.name == "nt":
    import _winapi

# Runs upscale_pictures in a program of its own, which a test can kill: the folder with the pictures, the work folder, the fake
KILLED = """import os, sys
sys.path.insert(0, sys.argv[1])
from PIL import Image
from doa2u_importer.stages import upscale
upscale.program = lambda tool: [sys.executable, "-I", "-B", tool]
pictures = {name: Image.open(os.path.join(sys.argv[2], name)) for name in sorted(os.listdir(sys.argv[2]))}
upscale.upscale_pictures(pictures, sys.argv[4], sys.argv[3])
"""


def picture(number, w=16, h=16, mode="RGB"):
    """A picture of its own for each number, with coarse shapes and a good contrast."""
    values = np.random.default_rng(number).integers(0, 256, (h // 4, w // 4, 3), dtype=np.uint8).repeat(4, 0).repeat(4, 1)
    return Image.fromarray(values, "RGB") if mode == "RGB" else Image.fromarray(values[:, :, 0], "L")


def some(count, **more):
    return {"p%03d" % n: picture(n, **more) for n in range(count)}


def points(image):
    return image.convert("RGB").tobytes()


def four_times(image):
    return image.convert("RGB").resize((image.width * 4, image.height * 4), Image.NEAREST)


def as_png(image):
    data = io.BytesIO()
    image.save(data, "PNG")
    return data.getvalue()


@needs_numpy
class WithTheFake(unittest.TestCase):
    def setUp(self):
        folder = tempfile.TemporaryDirectory()
        self.addCleanup(folder.cleanup)
        self.use_fake(os.path.join(folder.name, "fake"))
        self.work = os.path.join(folder.name, "Spiel \u00e9 \u30b2\u30fc\u30e0", "stages_work")
        os.makedirs(self.work)
        self.store = os.path.join(self.work, "pictures")

    def use_fake(self, home):
        self.home = home
        os.makedirs(home)
        self.orders()
        for patched in (mock.patch.dict(os.environ, {"FAKE_UPSCALER": home}),
                        mock.patch.object(upscale, "program", lambda tool: [sys.executable, "-I", "-B", tool])):
            patched.start()
            self.addCleanup(patched.stop)

    def orders(self, pictures=None, **more):
        """pictures: {picture: [answers]}"""
        more["pictures"] = {sha256(points(one)): answers for one, answers in pictures or ()}
        write(json.dumps(more).encode(), self.home, "orders.json")

    def starts(self):
        """What the upscaler was given at each start since the last call"""
        path = os.path.join(self.home, "starts.jsonl")
        if not os.path.exists(path):
            return []
        found = [json.loads(line) for line in read(path).decode("utf-8").splitlines()]
        os.remove(path)
        return found

    def upscale(self, pictures, **more):
        self.counts, self.lines = [], []
        return upscale.upscale_pictures(pictures, FAKE, self.work, progress=lambda *n: self.counts.append(n), log=self.lines.append, **more)

    @contextlib.contextmanager
    def refused(self, code, *texts):
        with self.assertRaises(StagesRefused) as e:
            yield
        self.assertEqual(e.exception.code, code, e.exception)
        for text in texts:
            self.assertIn(text, e.exception.text)

    def stored(self):
        return tree(self.store) if os.path.isdir(self.store) else {}

    def name(self, one):
        return upscale.key_of(one) + ".png"

    @contextlib.contextmanager
    def no_waiting(self):
        with mock.patch("doa2u_importer.reuse.RENAME_WAIT", 0):
            yield

    @contextlib.contextmanager
    def held(self, part, times):
        """The files whose path has the part cannot be read so many times, as when a scanner has them open."""
        real, left = kept.read_file, collections.Counter()

        def read_file(path):
            if part in path:
                left[path] += 1
                if left[path] <= times:
                    raise PermissionError(13, "held", path)
            return real(path)
        with self.no_waiting(), mock.patch.object(kept, "read_file", read_file):
            yield left

    def right(self, report, pictures):
        """Every picture has its own answer"""
        self.assertEqual(sorted(report.done), sorted(pictures))
        for name, one in pictures.items():
            self.assertEqual(report.done[name].size, (one.width * 4, one.height * 4), name)
            self.assertTrue(points(report.done[name]) == points(four_times(one)), name)


class Made(WithTheFake):
    def test_each_answer_goes_to_its_own_name(self):
        pictures = {**some(18), "wide": picture(50, 64, 16), "high": picture(51, 16, 64), "grey": picture(52, mode="L")}
        for order in ("forwards", "backwards"):
            with self.subTest(order):
                shutil.rmtree(self.store, ignore_errors=True)
                self.orders(order=order)
                report = self.upscale(pictures)
                self.right(report, pictures)
                self.assertEqual((report.kept_original, report.made, report.from_store), ([], 21, 0))

    def test_the_same_picture_under_two_names_is_made_once(self):
        pictures = {"a": picture(1), "b": picture(2), "c": picture(1), "grey": picture(3, mode="L"),
                    "grey too": picture(3, mode="L").convert("RGB")}
        self.right(self.upscale(pictures), pictures)
        self.assertEqual([len(one["files"]) for one in self.starts()], [3])
        self.assertEqual(self.counts, [(0, 5), (5, 5)])

    def test_the_same_points_in_another_size_are_another_picture(self):
        wide = picture(1, 64, 16)
        pictures = {"wide": wide, "high": Image.frombytes("RGB", (16, 64), wide.tobytes())}
        self.right(self.upscale(pictures), pictures)

    def test_how_the_upscaler_is_started(self):
        if os.name == "nt":             # this process may have been started with the setting already
            self.addCleanup(upscale.error_mode, upscale.error_mode(0))
        self.upscale(some(3))
        one, = self.starts()
        self.assertEqual(one["argv"], ["-i", "in", "-o", "out", "-n", "realesrgan-x4plus", "-s", "4", "-t", "200"])
        self.assertTrue(os.path.realpath(one["cwd"]).startswith(os.path.realpath(self.work) + os.sep), one["cwd"])
        self.assertTrue(all(name.isascii() and " " not in name for name in one["files"]), one["files"])
        if os.name == "nt":
            self.assertEqual(one["error_mode"] & 3, 3, "a missing library would show a message box")
            self.assertEqual((one["priority"], one["window"]), (0x4000, 0))       # below normal
            self.assertEqual(upscale.error_mode(), 0, "the importer's own setting is as before")
        else:
            self.assertEqual(one["priority"], min(19, os.getpriority(os.PRIO_PROCESS, 0) + 10))

    def test_the_program_itself_is_started_by_its_whole_path(self):
        """The upscaler runs in another folder, where a relative path leads nowhere."""
        mock.patch.stopall()
        found = upscale.program(os.path.join("up scaler", "x.exe"))
        self.assertEqual(found, [os.path.join(os.getcwd(), "up scaler", "x.exe")])

    def batches(self, *sizes):
        """How many pictures of these sizes each start of the upscaler gets."""
        shutil.rmtree(self.store, ignore_errors=True)
        self.upscale({"p%d" % n: picture(n, *size) for n, size in enumerate(sizes)})
        return [len(one["files"]) for one in self.starts()]

    def test_batches_end_at_8_pictures_or_350000_points(self):
        self.assertEqual((upscale.BATCH, upscale.BATCH_POINTS), (8, 350000))
        self.assertEqual(self.batches(*[(16, 16)] * 17), [8, 8, 1])
        self.assertEqual(self.batches((512, 512), (256, 256), (512, 16), (512, 512), (512, 512)), [3, 1, 1])    # 335872; 262144 twice
        self.assertEqual(self.batches((700, 500), (16, 16)), [1, 1])                    # 350000 is full
        self.assertEqual(self.batches((400, 500), (300, 500), (16, 16)), [2, 1])        # so it is with two
        self.assertEqual(self.batches((16, 16), (1024, 512), (16, 16)), [1, 1, 1])      # one larger picture

    def test_progress_after_each_batch(self):
        self.upscale(some(18))
        self.assertEqual(self.counts, [(0, 18), (8, 18), (16, 18), (18, 18)])

    def test_the_log_names_every_chip_and_says_that_the_choice_is_not_known(self):
        report = self.upscale(some(9))
        self.assertEqual(report.gpu, "Fake Chip 5070, Fake(TM) Graphics")
        lines = [line for line in self.lines if "Fake" in line]
        self.assertEqual(lines, ["graphics chips: Fake Chip 5070, Fake(TM) Graphics. The upscaler does not say which one it uses"])

    def test_no_pictures(self):
        report = self.upscale({})
        self.assertEqual((report.done, report.kept_original, self.starts(), self.counts), ({}, [], [], [(0, 0)]))

    def test_nothing_but_the_finished_pictures_stays(self):
        self.upscale(some(3))
        self.assertEqual(os.listdir(self.work), ["pictures"])
        self.assertEqual(len(self.stored()), 3)
        for name in self.stored():
            self.assertRegex(name, r"^[0-9a-f]{32}\.png$")

    def test_finished_pictures_hold_no_file_open(self):
        pictures = some(3)
        for _ in ("made", "from the store"):
            report = self.upscale(pictures)
            os.rename(self.store, self.store + "x")
            shutil.rmtree(self.store + "x")
            self.right(report, pictures)
            self.upscale(pictures)


@unittest.skipUnless(os.name == "nt", "only the program for Windows has this fault")
class ForeignLetters(WithTheFake):
    """The program dies when the path of its output has letters that the PC's ANSI code page does not have."""

    def setUp(self):
        super().setUp()
        with contextlib.suppress(UnicodeEncodeError):
            self.work.encode("mbcs", "strict")
            self.skipTest("every letter fits this PC's code page")
        self.room, self.root = os.path.join(self.work, "upscale"), os.path.dirname(self.home)
        self.temp = os.path.join(self.root, "temp")
        os.makedirs(self.temp)
        self.patch(tempfile, "gettempdir", lambda: self.temp)

    def patch(self, *what):
        patched = mock.patch.object(*what)
        patched.start()
        self.addCleanup(patched.stop)

    def no_short_names(self):
        self.patch(upscale, "_short_name", lambda path: path)

    def test_a_folder_that_fits_keeps_its_name(self):
        self.work = os.path.join(self.root, "Spiel \u00e9")
        os.makedirs(self.work)
        self.right(self.upscale(some(3)), some(3))
        self.assertEqual([one["cwd"] for one in self.starts()], [os.path.join(self.work, "upscale")])

    def test_the_short_name(self):
        if not upscale._plain(upscale._short_name(self.work)):
            self.skipTest("this drive has no short names")
        self.right(self.upscale(some(3)), some(3))
        one, = self.starts()
        self.assertEqual(os.path.dirname(one["cwd"]), upscale._short_name(self.work))
        self.assertEqual(os.listdir(self.temp), [])

    def test_a_junction_where_there_are_no_short_names(self):
        self.no_short_names()
        self.right(self.upscale(some(10)), some(10))
        folders = [one["cwd"] for one in self.starts()]
        self.assertEqual([os.path.dirname(one) for one in folders], [self.temp] * 2)
        self.assertEqual((os.listdir(self.temp), len(self.stored()), os.listdir(self.work)), ([], 10, ["pictures"]))
        self.orders(starts=["no driver"])
        with self.refused("no-gpu"):
            self.upscale(some(12))
        self.assertEqual((os.listdir(self.temp), len(self.stored())), ([], 10))

    def test_the_removal_leaves_what_the_junction_leads_to(self):
        folder, link = os.path.join(self.root, "folder"), os.path.join(self.temp, "link")
        write(b"x", folder, "deep/file")
        _winapi.CreateJunction(folder, link)
        self.assertEqual(read(link, "deep/file"), b"x")
        with mock.patch.object(shutil, "rmtree", side_effect=AssertionError), mock.patch.object(os, "remove", side_effect=AssertionError):
            upscale._remove_junction(link)
        self.assertFalse(os.path.lexists(link))
        self.assertEqual(read(folder, "deep/file"), b"x")

    def test_only_a_junction_is_removed(self):
        os.makedirs(os.path.join(self.temp, "empty"))
        write(b"x", self.temp, "file")
        for name in ("empty", "file", "nothing"):
            upscale._remove_junction(os.path.join(self.temp, name))
        self.assertEqual(sorted(os.listdir(self.temp)), ["empty", "file"])

    def test_a_junction_that_a_killed_run_left(self):
        """Only one that leads to this work folder: another copy of the game may be at work with its own."""
        other = os.path.join(self.root, "other")
        write(b"x", other, "upscale/out/file")
        write(b"x", self.room, "out/file")
        names = [upscale.LINK + letter * 16 for letter in "abcd"]
        _winapi.CreateJunction(self.room, os.path.join(self.temp, names[0]))
        _winapi.CreateJunction(os.path.join(other, "upscale"), os.path.join(self.temp, names[1]))
        os.makedirs(os.path.join(self.temp, names[2]))
        _winapi.CreateJunction(self.room, os.path.join(self.temp, "somebody's"))
        self.no_short_names()
        self.right(self.upscale(some(3)), some(3))
        self.assertEqual(sorted(os.listdir(self.temp)), sorted([names[1], names[2], "somebody's"]))
        self.assertEqual(read(other, "upscale/out/file"), b"x")

    def test_a_temporary_folder_with_such_letters_too(self):
        self.temp = os.path.join(self.root, "temp \u30b2")
        os.makedirs(self.temp)
        real = upscale._short_name
        if not upscale._plain(real(self.temp)):
            self.skipTest("this drive has no short names")
        self.patch(upscale, "_short_name", lambda path: real(path) if path == self.temp else path)
        self.right(self.upscale(some(3)), some(3))
        self.assertEqual((len(self.starts()), os.listdir(self.temp)), (1, []))

    def test_no_way_is_left(self):
        self.no_short_names()
        def without_a_target(folder, path):
            os.mkdir(path)              # as Windows does it on a drive that has no junctions
            raise OSError(1, "no")
        with mock.patch.object(_winapi, "CreateJunction", without_a_target), self.refused("upscaler-failed", "letters", self.room):
            self.upscale(some(3))
        self.assertEqual(os.listdir(self.temp), [])
        self.temp = os.path.join(self.root, "temp \u30b2")
        os.makedirs(self.temp)
        with self.refused("upscaler-failed", "letters", self.room):
            self.upscale(some(3))
        self.assertEqual((self.starts(), os.listdir(self.work), os.listdir(self.temp)), ([], ["pictures"], []))


class Store(WithTheFake):
    def test_a_second_run_makes_none(self):
        pictures = some(10)
        self.upscale(pictures)
        before = self.stored()
        self.starts()
        report = self.upscale(pictures)
        self.right(report, pictures)
        self.assertEqual((self.starts(), self.counts, self.stored()), ([], [(10, 10)], before))
        self.assertEqual((report.made, report.from_store), (0, 10))

    def test_only_what_is_new_is_made(self):
        self.upscale(some(10))
        self.starts()
        pictures = some(12)
        report = self.upscale(pictures)
        self.right(report, pictures)
        self.assertEqual([len(one["files"]) for one in self.starts()], [2])
        self.assertEqual((self.counts, report.made, report.from_store), ([(10, 12), (12, 12)], 2, 10))

    def test_a_picture_in_the_store_that_is_not_right_is_made_again(self):
        pictures = some(7)
        self.upscale(pictures)
        whole = self.stored()
        names = [self.name(one) for one in pictures.values()]
        good, other = read(self.store, names[0]), read(self.store, names[5])
        for name, data in zip(names, (good[:len(good) // 2], b"", as_png(Image.new("RGB", (64, 64))),
                                      as_png(four_times(picture(1)).resize((32, 32))),
                                      b"something else", other[:-14] + bytes(14))):
            write(data, self.store, name)
        self.starts()
        report = self.upscale(pictures)
        self.right(report, pictures)
        self.assertEqual([len(one["files"]) for one in self.starts()], [6])
        self.assertEqual(self.stored(), whole)

    def test_a_folder_in_the_place_of_a_picture_stays(self):
        """It is not ours, so nothing of it is removed."""
        path = os.path.join(self.store, self.name(picture(0)))
        write(b"x", path, "mine.txt")
        with self.no_waiting(), self.refused("failed", "is not a file", path):
            self.upscale(some(2))
        self.assertEqual((read(path, "mine.txt"), self.starts()), (b"x", []))

    @unittest.skipUnless(os.name == "nt", "only Windows refuses to open a file that another program has open")
    def test_a_picture_that_another_program_holds(self):
        """It is never removed for that, and made again only when it could be read and is not right."""
        pictures = some(3)
        self.upscale(pictures)
        before = self.stored()
        self.starts()
        with self.held(self.name(pictures["p001"]), 3):
            self.right(self.upscale(pictures), pictures)
        with self.held(self.name(pictures["p001"]), NEVER) as tries, self.refused("locked", self.name(pictures["p001"])):
            self.upscale(pictures)
        self.assertGreater(sum(tries.values()), 10, "that is some seconds")
        self.assertEqual((self.starts(), self.stored()), ([], before))

    def test_a_picture_is_on_the_disk_before_it_gets_its_name(self):
        done, sync, rename = [], os.fsync, importer._rename
        with mock.patch.object(os, "fsync", lambda file: (done.append("sync"), sync(file))), \
                mock.patch.object(importer, "_rename", lambda a, b: (done.append("rename"), rename(a, b))):
            self.upscale(some(3))
        self.assertEqual(done, ["sync", "rename"] * 3)

    @unittest.skipUnless(os.name == "nt", "a limit of Windows")
    def test_the_longest_path(self):
        """259 letters are the most that a program for Windows can open."""
        root = os.path.dirname(self.home)
        for letters, fits in ((259, True), (260, False)):
            tail = os.path.join("upscale", "out", "0" * 32 + ".png")
            self.work = os.path.join(root, "x" * (letters - len(root) - len(tail) - 2))
            self.store = os.path.join(self.work, "pictures")
            os.makedirs(self.work)
            self.assertEqual(len(os.path.join(self.work, tail)), letters)
            with self.subTest(letters):
                if fits:
                    self.right(self.upscale(some(2)), some(2))
                else:
                    self.starts()
                    with self.refused("failed", "shorter", self.work):
                        self.upscale(some(2))
                    self.assertEqual((self.starts(), os.listdir(self.work)), ([], []))

    def test_a_damaged_picture_goes_even_when_no_better_one_comes(self):
        pictures = some(12)
        self.upscale(pictures)
        name = upscale.key_of(pictures["p000"]) + ".png"
        write(b"", self.store, name)
        self.orders([(pictures["p000"], ["black"])])
        self.assertEqual(self.upscale(pictures).kept_original, ["p000"])
        self.assertNotIn(name, self.stored())

    def test_another_tile_model_or_version_makes_no_old_picture_count(self):
        pictures = some(3)
        self.upscale(pictures)
        for what in (dict(tile=100), "MODEL", "VERSION"):
            with self.subTest(what):
                self.starts()
                with contextlib.nullcontext() if isinstance(what, dict) else mock.patch.object(upscale, what, "another"):
                    self.assertEqual(self.upscale(pictures, **(what if isinstance(what, dict) else {})).made, 3)
                argv, = [one["argv"] for one in self.starts()]
                self.assertEqual(argv[argv.index("-t") + 1], "100" if what == dict(tile=100) else "200")
        self.assertEqual(self.upscale(pictures).made, 0)

    def test_the_version_is_the_one_of_the_package(self):
        with open(os.path.join(made_up.TOOLS, "doa2u_upscaler_asset.py"), encoding="utf-8") as f:
            text = f.read()
        release, date = upscale.VERSION.split("-")
        self.assertEqual(text.count("releases/download/%s/" % release), 1)
        self.assertEqual(text.count("ncnn-vulkan-%s-" % date), 2)               # the archives of both systems

    def test_only_unused_pictures_are_removed(self):
        pictures = some(5)
        report = self.upscale(pictures)
        used = self.stored()
        old, others = "0123456789abcdef" * 2 + ".png", ["notes.txt", "A" * 32 + ".png", "a" * 31 + ".png", "a" * 32 + ".png.bak"]
        for name in [old, *others]:
            write(b"x", self.store, name)
        os.makedirs(os.path.join(self.store, "b" * 32 + ".png"))
        upscale.remove_unused(self.work, report.keys, self.lines.append)
        self.assertEqual(sorted(self.stored()), sorted([*used, *others, "b" * 32 + ".png"]))
        self.assertEqual([line for line in self.lines if "removed" in line], [])


class Check(WithTheFake):
    """The picture check. The limits are those of ruling R56."""

    def fault(self, original, answer):
        return upscale.fault(original, answer if isinstance(answer, bytes) else as_png(answer))

    @staticmethod
    def squares(low, high, w=32, h=32):
        """Squares of 4 x 4 points in two greys: their contrast is half the difference."""
        y, x = np.mgrid[:h, :w] // 4
        return Image.fromarray(np.where((x + y) % 2, high, low).astype(np.uint8), "L").convert("RGB")

    def test_right_answers(self):
        for original in (picture(1), picture(2, 64, 16), self.squares(100, 180), Image.new("RGB", (16, 16), (9, 9, 9)),
                         Image.new("RGB", (2, 3), (200, 9, 9))):
            self.assertIsNone(self.fault(original, four_times(original)))

    def test_wrong_answers(self):
        one = picture(1, 64, 64)
        big = four_times(one)
        upper_half = Image.linear_gradient("L").point(lambda v: 255 * (v < 128))
        for what, answer in (("black", Image.new("RGB", big.size)), ("one colour", big.resize((1, 1), Image.BOX).resize(big.size)),
                             ("noise", Image.fromarray(np.random.default_rng(1).integers(0, 256, (256, 256, 3), dtype=np.uint8), "RGB")),
                             ("another picture", four_times(picture(2, 64, 64))),
                             ("half black", Image.composite(big, Image.new("RGB", big.size), upper_half))):
            with self.subTest(what):
                self.assertIn("does not look like", self.fault(one, answer) or "")

    def test_wrong_size_and_broken_files(self):
        one = picture(1)
        data = as_png(four_times(one))
        for size in ((64, 63), (63, 64), (32, 32), (128, 128), (16, 16)):
            self.assertIn("is %d x %d, not 64 x 64" % size, self.fault(one, four_times(one).resize(size)))
        for broken in (b"", data[:20], data[:len(data) // 2], b"GIF89a" + data, data[:60] + bytes([data[60] ^ 255]) + data[61:]):
            self.assertIn("cannot be read", self.fault(one, broken) or "")

    def test_a_file_that_is_not_whole(self):
        """A PC that lost its power leaves zeros where the last bytes should be. Most of the points can still be read then."""
        coarse = self.squares(80, 160, 128, 128)
        big = np.asarray(four_times(coarse)).astype(int) + np.random.default_rng(5).integers(-20, 21, (512, 512, 3))
        data = as_png(Image.fromarray(big.astype(np.uint8)))
        n = len(data)
        self.assertGreater(n, 10 ** 5)
        self.assertIsNone(self.fault(coarse, data))
        damaged = {"zeros for the last %d" % lost: data[:-lost] + bytes(lost) for lost in (1, 4, 12, 16, 500, 4096, 10000, n // 2)}
        damaged.update({"zeros in a block, %d from the end" % at: data[:-at] + bytes(4096) + data[4096 - at:] for at in (4200, 8192, 60000)})
        damaged.update({"one byte at %d" % at: data[:at] + bytes([data[at] ^ 1]) + data[at + 1:] for at in (n // 2, n // 3, n - 5000, n - 15)})
        damaged.update({"no last chunk": data[:-12], "one byte short": data[:-1], "one byte more": data + b"x",
                        "zeros after it": data + bytes(512), "twice": data + data})
        for what, bad in damaged.items():
            with self.subTest(what):
                self.assertNotEqual(bad, data)
                self.assertIsNotNone(self.fault(coarse, bad))

    def test_grain_may_be_lost_or_made(self):
        """The upscaler does both, and it says nothing against the picture."""
        coarse = np.asarray(self.squares(80, 160)).astype(int)
        y, x = np.mgrid[:128, :128]
        grain = ((x + y) % 2 * 2 - 1)[:, :, None] * 60
        self.assertIsNone(self.fault(Image.fromarray((coarse + grain[:32, :32]).astype(np.uint8)), four_times(self.squares(80, 160))))
        big = np.asarray(four_times(self.squares(80, 160))).astype(int)
        self.assertIsNone(self.fault(self.squares(80, 160), Image.fromarray((big + grain).astype(np.uint8))))

    def test_an_original_smaller_than_a_block(self):
        self.assertIsNotNone(self.fault(Image.new("RGB", (2, 3), (200, 9, 9)), Image.new("RGB", (8, 12))))

    def test_the_limit_of_the_likeness(self):
        """An answer with less contrast: the difference is (1 - f) x 40 levels, divided by 40 + 10."""
        original = self.squares(80, 160)
        self.assertIsNone(self.fault(original, four_times(self.squares(120 - 23, 120 + 23))))       # 17 / 50 = 0.34
        self.assertIsNotNone(self.fault(original, four_times(self.squares(120 - 22, 120 + 22))))    # 18 / 50 = 0.36

    def test_the_limit_of_the_colour(self):
        original = self.squares(80, 160)
        for by, right in ((35, True), (-35, True), (36, False), (-36, False)):
            self.assertEqual(self.fault(original, four_times(self.squares(80 + by, 160 + by))) is None, right, by)
        blue = np.array(four_times(original))
        blue[:, :, 2] += 36
        self.assertIsNotNone(self.fault(original, Image.fromarray(blue)), "one of the three colours is enough")

    def test_originals_of_nearly_one_colour(self):
        """The likeness says nothing about them; the colour still tells black from right."""
        white = Image.new("RGB", (16, 16), (255, 255, 255))
        self.assertIsNotNone(self.fault(white, Image.new("RGB", (64, 64))))
        self.assertIsNone(self.fault(white, Image.new("RGB", (64, 64), (247, 247, 250))))
        faint = self.squares(200, 206)                       # contrast 3
        self.assertIsNone(self.fault(faint, Image.new("RGB", (128, 128), (203, 203, 203))))
        self.assertIsNotNone(self.fault(faint, Image.new("RGB", (128, 128))))

    def test_full_memory_is_not_a_broken_picture(self):
        with mock.patch.object(upscale.Image, "open", side_effect=MemoryError), self.assertRaises(MemoryError):
            self.fault(picture(1), picture(2))


class WrongAnswers(WithTheFake):
    def test_tried_once_more_and_taken(self):
        for what in ("black", "one colour", "small", "cut", "empty", "damaged", "none"):
            with self.subTest(what):
                shutil.rmtree(self.store, ignore_errors=True)
                pictures = some(9)
                self.orders([(pictures["p002"], [what, "good"])])
                report = self.upscale(pictures)
                self.right(report, pictures)
                self.assertEqual(report.kept_original, [])
                self.assertEqual([len(one["files"]) for one in self.starts()], [8, 2])
                self.assertEqual(self.counts, [(0, 9), (7, 9), (9, 9)])
                self.assertTrue([line for line in self.lines if "p002" in line])

    @unittest.skipUnless(os.name == "nt", "only Windows refuses to open a file that another program has open")
    def test_an_answer_that_another_program_holds(self):
        """That is no wrong answer. When it lasts, the next run still finds it."""
        pictures = some(8)
        with self.held(os.path.join("upscale", "out"), 3):
            self.right(self.upscale(pictures), pictures)
        self.assertEqual([len(one["files"]) for one in self.starts()], [8])
        shutil.rmtree(self.store)
        refused, real = iter([True, True]), stage_run.run._flush         # held after it was read

        def flush(path):
            if next(refused, False):
                raise PermissionError(13, "held", path)
            real(path)
        with self.no_waiting(), mock.patch.object(stage_run.run, "_flush", flush):
            self.right(self.upscale(pictures), pictures)
        self.assertEqual([len(one["files"]) for one in self.starts()], [8])
        shutil.rmtree(self.store)
        with self.held(os.path.join("out", self.name(pictures["p004"])), NEVER), self.refused("locked", self.name(pictures["p004"])):
            self.upscale(pictures)
        self.starts()
        report = self.upscale(pictures)
        self.right(report, pictures)
        self.assertEqual((self.starts(), report.made, report.from_store), ([], 0, 8))

    def test_wrong_twice_the_original_stays(self):
        pictures = some(20)
        self.orders([(pictures["p002"], ["black"]), (pictures["p011"], ["none", "cut"])])
        report = self.upscale(pictures)
        self.assertEqual(report.kept_original, ["p002", "p011"])
        self.assertEqual(sorted(report.done), sorted(set(pictures) - {"p002", "p011"}))
        given = [key for one in self.starts() for key in one["pictures"]]
        self.assertEqual({given.count(key) for key in given}, {1, 2})
        self.assertEqual([given.count(sha256(points(pictures[name]))) for name in ("p002", "p011")], [2, 2])
        self.assertEqual(self.counts[-1], (20, 20))
        self.assertEqual(len(self.stored()), 18)

    def test_more_than_a_tenth_is_too_many(self):
        pictures = some(221)
        wrong = list(pictures)[::9][:23]
        self.orders([(pictures[name], ["black"]) for name in wrong[:22]])
        report = self.upscale(pictures)
        self.assertEqual((report.kept_original, len(report.done)), (wrong[:22], 199))
        self.orders([(pictures[name], ["black"]) for name in wrong])
        os.remove(os.path.join(self.store, upscale.key_of(pictures[wrong[22]]) + ".png"))       # the others count too, from the store
        with self.refused("too-many-bad", "23 of 221"):
            self.upscale(pictures)
        self.assertEqual(len(self.stored()), 198)

    def test_two_names_of_a_wrong_picture_are_two(self):
        pictures = {**some(19), "again": picture(0)}
        self.orders([(picture(0), ["black"])])
        self.assertEqual(self.upscale(pictures).kept_original, ["p000", "again"])
        pictures["and again"] = picture(0)
        with self.refused("too-many-bad", "3 of 21"):
            self.upscale(pictures)

    def test_a_chip_that_only_gives_black_is_not_tried_with_every_picture(self):
        self.orders(every=["black"])
        with self.refused("too-many-bad", "24 of 221"):
            self.upscale(some(221))
        self.assertEqual(len(self.starts()), 6)
        self.assertEqual(self.stored(), {})


class Starts(WithTheFake):
    def test_no_graphics_chip(self):
        for start in ("no driver", "no such chip", "missing library"):
            with self.subTest(start):
                self.orders(starts=[start])
                with self.refused("no-gpu", "Vulkan"):
                    self.upscale(some(20))
                self.assertEqual(len(self.starts()), 1)
                self.assertEqual(os.listdir(self.work), ["pictures"])

    @unittest.skipIf(os.name == "nt", "the package for Windows brings its other library itself")
    def test_another_library_is_missing(self):
        """Not the graphics chip's fault, and no other picture helps. The text names the library, since the player can install it."""
        self.orders(starts=["no libgomp"])
        with self.refused("upscaler-failed", "libgomp.so.1"):
            self.upscale(some(20))
        self.assertEqual(len(self.starts()), 1)

    @unittest.skipIf(os.name == "nt", "Windows gives a code and no text")
    def test_a_library_that_cannot_be_loaded_just_now(self):
        """It is there, and the system had no memory or file number for it, or it was being replaced. The next start may find it."""
        number = 1000
        for library in ("libvulkan.so.1", "libgomp.so.1"):
            for why in ("failed to map segment from shared object", "cannot open shared object file: Error 24",
                        "cannot open shared object file: Too many open files", "cannot open shared object file: Permission denied", "file too short",
                        "cannot read file data: Input/output error", "cannot allocate memory in static TLS block"):
                order = "library %s: %s" % (library, why)
                with self.subTest(order):
                    self.orders(starts=[order, "good"])
                    number += 3
                    pictures = {"p%d" % n: picture(n) for n in range(number, number + 3)}
                    self.right(self.upscale(pictures), pictures)
                    self.assertGreater(len(self.starts()), 1)
        self.orders(starts=["library libvulkan.so.1: file too short"])
        with self.refused("upscaler-failed", "code 127"):      # it stays so: the usual three starts
            self.upscale(some(20))
        self.assertEqual(len(self.starts()), 3)

    def test_nothing_works_at_all(self):
        """Three starts say so, each with other pictures, the last with a small one alone."""
        pictures = {**some(20, w=32, h=32), "small": picture(99)}
        for start, last in (("no models", "unknown model dir type"), ("cut model", "layer load_model 272 Conv_319 failed"),
                            ("crash after 0", "Fake(TM) Graphics")):
            with self.subTest(start):
                self.orders(starts=[start])
                with self.refused("upscaler-failed"):
                    self.upscale(pictures)
                given = [one["pictures"] for one in self.starts()]
                self.assertEqual([len(one) for one in given], [8, 8, 1])
                self.assertEqual(len(set().union(*given)), 17)
                self.assertEqual(given[2], [sha256(points(picture(99)))])
                self.assertTrue([line for line in self.lines if last in line], self.lines)
                self.assertEqual(self.stored(), {})

    def test_the_small_picture_that_tells_is_made_once(self):
        pictures = {**some(20, w=32, h=32), "small": picture(99)}
        ends = iter([1, 1])
        given, report = self.simulated(pictures, lambda batch: (1, [], []) if next(ends, 0) else (0, batch, []))
        self.right(report, pictures)
        self.assertEqual((given[2], sum("small" in batch for batch in given)), (["small"], 1))

    def test_a_program_that_makes_its_pictures_and_then_fails(self):
        """Good answers count, also those of the picture that tells whether it works."""
        pictures, ends = some(40), iter([1, 1])
        given, report = self.simulated(pictures, lambda batch: (1, [] if next(ends, 0) else batch, []))
        self.right(report, pictures)
        self.assertLess(len(given), 25)

    def test_the_picture_that_tells_comes_out_wrong(self):
        """The program ran to its end, so it works; the picture that was made before stays and is not made again."""
        pictures = some(20)
        self.upscale(some(1))
        before = self.stored()
        for later in ("good", "wrong"):
            with self.subTest(later):
                ends = iter([1, 1])

                def does(batch):
                    if next(ends, 0):
                        return 1, [], []
                    return (0, [], batch) if batch == ["p000"] or later == "wrong" else (0, batch, [])
                given, end = self.simulated(pictures, does)
                self.assertEqual(sum("p000" in batch for batch in given), 1)
                if later == "good":
                    self.right(end, pictures)
                    shutil.rmtree(self.store)
                    self.upscale(some(1))
                else:
                    self.assertEqual((end.code, self.stored()), ("too-many-bad", before))

    def test_nothing_works_any_more(self):
        """The last start has a picture that the program made before, so it is not the picture."""
        self.orders(starts=["good", "cut model"])
        with self.refused("upscaler-failed"):
            self.upscale(some(40))
        given = [set(one["pictures"]) for one in self.starts()]
        self.assertEqual([len(one) for one in given], [8, 8, 8, 1])
        self.assertLess(given[3], given[0])
        self.assertEqual(len(self.stored()), 8)

    def nothing_works_for_the_last(self, left, finished):
        """How many pictures each start gets when the upscaler no longer works and so many are finished."""
        shutil.rmtree(self.store, ignore_errors=True)
        self.orders()
        self.upscale(some(finished))
        self.starts()
        self.orders(starts=["cut model"])
        with self.refused("upscaler-failed"):
            self.upscale(some(finished + left))
        self.assertEqual(len(self.stored()), finished)
        return [len(one["files"]) for one in self.starts()]

    def test_nothing_works_and_only_a_few_are_left(self):
        """They do not stay original for that, however few they are."""
        self.assertEqual(self.nothing_works_for_the_last(2, finished=18), [2, 1, 1])
        self.assertEqual(self.nothing_works_for_the_last(1, finished=19), [1, 1, 1])
        self.assertEqual(self.nothing_works_for_the_last(2, finished=0), [2, 1, 1])
        self.assertEqual(self.nothing_works_for_the_last(1, finished=0), [1, 1])

    def test_failed_starts_now_and_then(self):
        pictures = some(40)
        kept_original = 0
        for seed in range(20):                  # one start in ten dies at once
            shutil.rmtree(self.store, ignore_errors=True)
            random = np.random.default_rng(seed)
            given, report = self.simulated(pictures, lambda batch: (1, [], []) if random.random() < 0.1 else (0, batch, []))
            self.assertEqual(len(report.done) + len(report.kept_original), 40)
            kept_original += len(report.kept_original)
        self.assertLessEqual(kept_original, 2)
        shutil.rmtree(self.store)
        self.orders(starts=["crash after 0", "good", "crash after 1", "good"])
        self.right(self.upscale(pictures), pictures)

    def first_ones(self, pictures, *batches):
        """The names of the pictures that the upscaler comes to first in these batches: nothing is finished before them."""
        names = list(pictures)
        return [min(names[8 * n:8 * n + 8], key=lambda name: self.name(pictures[name])) for n in batches]

    def test_a_picture_at_which_the_program_always_dies(self):
        pictures = some(40)
        for fatal in (self.first_ones(pictures, 0), self.first_ones(pictures, 0, 1)):
            with self.subTest(fatal):
                shutil.rmtree(self.store, ignore_errors=True)
                self.orders([(pictures[name], ["fatal"]) for name in fatal])
                report = self.upscale(pictures)
                self.assertEqual((report.kept_original, len(report.done), len(self.stored())), (sorted(fatal), 40 - len(fatal), 40 - len(fatal)))
                self.right(report, {name: one for name, one in pictures.items() if name not in fatal})
                self.assertEqual(self.counts[-1], (40, 40))
                given = collections.Counter(key for one in self.starts() for key in one["pictures"])
                self.assertEqual({given[sha256(points(pictures[name]))] for name in fatal}, {3}, "with the others, and twice alone")

    def test_fatal_pictures_anywhere(self):
        pictures = some(40)
        for fatal in (self.first_ones(pictures, 4), ["p013"], self.first_ones(pictures, 1, 4), ["p000", "p001"], ["p010", "p039"],
                      ["p032", "p033", "p034", "p039"]):
            with self.subTest(fatal):
                shutil.rmtree(self.store, ignore_errors=True)
                given, report = self.simulated(pictures, self.dies_at(fatal))
                self.assertEqual((report.kept_original, len(report.done), len(self.stored())), (sorted(fatal), 40 - len(fatal), 40 - len(fatal)))
                self.assertLess(len(given), 5 + 4 * (8 + 3))

    def test_the_pictures_after_a_fatal_one_come_first(self):
        """A run that is stopped again and again gets further each time."""
        pictures = some(24)
        fatal, = self.first_ones(pictures, 0)
        self.orders([(pictures[fatal], ["fatal"])])
        self.upscale(pictures)
        self.assertEqual([len(one["files"]) for one in self.starts()][:4], [8, 8, 8, 1])

    def test_fatal_pictures_and_a_store_that_has_the_others(self):
        pictures = some(40)
        for fatal in (["p000"], ["p000", "p009"], ["p000", "p009", "p017", "p039"]):
            with self.subTest(fatal):
                shutil.rmtree(self.store, ignore_errors=True)
                self.simulated({name: one for name, one in pictures.items() if name not in fatal}, self.dies_at(()))
                before = self.stored()
                given, report = self.simulated(pictures, self.dies_at(fatal))
                self.assertEqual((report.kept_original, report.made, report.from_store), (fatal, 0, 40 - len(fatal)))
                self.assertEqual(self.stored(), before)

    def test_every_picture_is_fatal(self):
        self.orders(every=["fatal"])
        with self.refused("upscaler-failed"):
            self.upscale(some(221))
        self.assertEqual(len(self.starts()), 3)

    def test_more_than_a_tenth_are_fatal(self):
        pictures = some(40)
        given, refusal = self.simulated(pictures, self.dies_at(["p%03d" % n for n in (3, 11, 19, 27, 35)]))
        self.assertEqual((refusal.code, refusal.text), ("too-many-bad", "5 of 40 pictures came out wrong"))
        self.assertGreater(len(self.stored()), 30)

    def dies_at(self, fatal):
        """For simulated: the program dies at these pictures, and what it had made before stays."""
        def does(batch):
            made = list(itertools.takewhile(lambda name: name not in fatal, batch))
            return int(made != batch), made, []
        return does

    def simulated(self, pictures, does):
        """A run without the program: does(names, alone) gives the exit code, and the names whose answers are good and wrong."""
        names = {self.name(one): name for name, one in pictures.items()}
        given = []

        def start(command, folder):
            batch = [names[file] for file in sorted(os.listdir(os.path.join(folder, "in")))]
            given.append(batch)
            self.assertLess(len(given), 700, "it does not end")
            code, good, wrong = does(batch)
            for name in good + wrong:
                size = pictures[name].width * 4, pictures[name].height * 4
                write(as_png(four_times(pictures[name]) if name in good else Image.new("RGB", size)), folder, "out", self.name(pictures[name]))
            return code, ""
        with mock.patch.object(upscale, "_start", start):
            try:
                return given, self.upscale(pictures)
            except StagesRefused as e:
                return given, e

    def test_the_run_ends_whatever_the_program_does(self):
        pictures = some(12)
        ends = collections.Counter()
        for seed in range(150):
            shutil.rmtree(self.store, ignore_errors=True)
            random = np.random.default_rng(seed)
            likely = random.random(3) * (1, 0.6, 0.4)

            def does(batch):
                kinds = random.random(len(batch))
                good = [name for name, kind in zip(batch, kinds) if kind >= likely[1]]
                wrong = [name for name, kind in zip(batch, kinds) if kind < likely[1] * likely[2]]
                return int(random.random() < likely[0] or len(good) + len(wrong) < len(batch) and random.random() < 0.5), good, wrong
            given, end = self.simulated(pictures, does)
            self.assertLessEqual(len(given), 3 * len(pictures) * 3 // 2 + 1)
            if isinstance(end, StagesRefused):
                ends[end.code] += 1
                self.assertIn(end.code, ("too-many-bad", "upscaler-failed"))
            else:
                ends[len(end.kept_original)] += 1
                self.assertEqual(sorted([*end.done, *end.kept_original]), sorted(pictures))
                self.assertEqual(len(self.stored()), len(end.done))
        self.assertEqual(set(ends), {0, 1, "too-many-bad", "upscaler-failed"})

    def test_the_largest_number_of_starts(self):
        """Every batch dies at once, every picture alone at its first try, and as many as may stay original at their second one too. Only a
        picture from the store still works. The real pictures make 40 batches, so 40 + 220 + 220 + (40 + 220 + 22) / 2 = 621 starts."""
        pictures = some(221)
        self.upscale({"p220": pictures["p220"]})
        tried, fatal = set(), {"p%03d" % n for n in range(22)}

        def does(batch):
            if batch == ["p220"] or len(batch) == 1 and batch[0] in tried - fatal:
                return 0, batch, []
            tried.update(batch if len(batch) == 1 else ())
            return 1, [], []
        given, end = self.simulated(pictures, does)
        self.assertEqual((len(end.done), end.kept_original), (221 - 22, sorted(fatal)))
        batches = sum(len(one) > 1 for one in given)
        self.assertEqual((batches, len(given)), (28, 28 + 2 * 220 + (28 + 220 + 22) // 2))
        self.assertEqual(len(given), 603)

    def test_a_failed_start_is_no_try_of_all_its_pictures(self):
        pictures = some(8)
        self.orders([(pictures["p003"], ["good", "black", "good"])], starts=["cut model", "good"])
        self.right(self.upscale(pictures), pictures)

    def test_what_was_finished_before_a_crash_is_taken(self):
        pictures = some(16)
        self.orders(starts=["crash after 3", "crash after 2", "crash after 1", "good"])
        self.right(self.upscale(pictures), pictures)            # the pictures it did not come to have not used up a try
        self.assertEqual(self.counts, [(0, 16), (3, 16), *((n, 16) for n in range(5, 17))])
        self.assertEqual([len(one["files"]) for one in self.starts()], [8, 8, *[1] * 11])

    def test_a_wrong_answer_before_a_crash_is_no_try(self):
        """The start failed, so what it made says little; the picture has its two tries alone."""
        pictures = some(20)
        self.orders([(pictures["p001"], ["black"])], starts=["crash after 3", "good"])
        self.assertEqual(self.upscale(pictures).kept_original, ["p001"])
        self.assertEqual(sum(sha256(points(pictures["p001"])) in one["pictures"] for one in self.starts()), 3)

    def test_what_was_finished_stays_after_a_refusal(self):
        self.orders(starts=["good", "crash after 3", "cut model"])
        with self.refused("upscaler-failed"):
            self.upscale(some(30))
        self.assertEqual((len(self.starts()), len(self.stored())), (5, 11))

    def test_the_program_ends_well_but_gives_nothing(self):
        """That is not a failed start: each picture has its two tries."""
        self.orders(every=["none"])
        with self.refused("too-many-bad"):
            self.upscale(some(20))
        self.assertEqual(len(self.starts()), 2)

    def test_the_program_is_not_there(self):
        with mock.patch.object(upscale, "program", lambda tool: [os.path.join(self.home, "nothing.exe")]), self.refused("upscaler-failed"):
            self.upscale(some(20))

    def test_a_start_without_an_end(self):
        self.orders(starts=["wait after 2"])
        with mock.patch.object(upscale, "LONGEST_START", 3):
            started = time.monotonic()
            self.orders(starts=["wait after 2", "good"])
            pictures = some(4)
            self.right(self.upscale(pictures), pictures)
        self.assertLess(time.monotonic() - started, 60)
        self.assertTrue([line for line in self.lines if "3 seconds" in line], self.lines)


class Space(WithTheFake):
    def free(self, *free):
        """free bytes at each look; the last one stays"""
        free = list(free)
        return mock.patch.object(upscale.shutil, "disk_usage", lambda path: mock.Mock(free=free.pop(0) if len(free) > 1 else free[0]))

    def test_looked_for_before_the_start(self):
        pictures = {"p%d" % n: picture(n, 512, 512) for n in range(4)}
        needed = 4 * 512 * 512 * 37 + 40 * 350000        # each picture, and one batch of pictures and answers
        with self.free(needed - 1), self.refused("no-space", "%d MB" % -(-needed // 10 ** 6), "%d MB" % ((needed - 1) // 10 ** 6)):
            self.upscale(pictures)
        self.assertEqual(self.starts(), [])
        with self.free(needed):
            self.upscale(pictures)

    def test_a_small_run_needs_no_more_room_for_its_batch_than_it_has(self):
        with self.free(16 * 16 * (37 + 40)):
            self.upscale(some(1))

    def test_leftovers_go_before_the_look(self):
        write(b"half", self.work, "upscale/out/00.png")
        with self.free(0), self.refused("no-space"):
            self.upscale(some(1))
        self.assertEqual(os.listdir(self.work), ["pictures"])

    def test_finished_pictures_need_none(self):
        pictures = some(5)
        self.upscale(pictures)
        with self.free(0):
            self.right(self.upscale(pictures), pictures)

    def test_a_disk_that_fills_up_is_not_the_chips_fault(self):
        self.orders(every=["cut"])
        with self.free(NEVER, 1000), self.refused("no-space"):
            self.upscale(some(20))
        self.assertEqual(len(self.starts()), 1)


    def test_those_that_are_tried_alone_need_room_too(self):
        self.orders(starts=["crash after 0", "good"])
        with self.free(NEVER, 1000), self.refused("no-space"):
            self.upscale(some(8))
        self.assertEqual(len(self.starts()), 1)

    def test_what_lies_in_the_work_folder_is_not_counted_twice(self):
        """The free space after a bad batch is looked at when its files are gone."""
        pictures = some(9)
        self.orders([(pictures["p002"], ["black", "good"])])
        room = os.path.join(self.work, "upscale")
        with mock.patch.object(upscale.shutil, "disk_usage", lambda path: mock.Mock(free=1000 if os.path.exists(room) else NEVER)):
            self.right(self.upscale(pictures), pictures)
        self.assertEqual(len(self.starts()), 2)


class Killed(WithTheFake):
    def test_only_what_was_not_finished_is_made_again(self):
        pictures = some(40)
        folder = os.path.join(self.home, "pictures")
        os.makedirs(folder)
        for name, one in pictures.items():
            one.save(os.path.join(folder, name), "PNG")
        self.orders(starts=["good", "good", "wait after 5"])
        run = subprocess.Popen([sys.executable, "-B", "-c", KILLED, made_up.TOOLS, folder, self.work, FAKE], stdin=subprocess.DEVNULL,
                               stdout=subprocess.PIPE, stderr=subprocess.STDOUT)
        with run:
            waiting = os.path.join(self.home, "waiting")
            until = time.monotonic() + 60
            while not (os.path.exists(waiting) and read(waiting)) and time.monotonic() < until and run.poll() is None:
                time.sleep(0.05)
            run.kill()                      # the game kills both, by its job object
            os.kill(int(read(waiting)), signal.SIGTERM if os.name == "nt" else signal.SIGKILL)
        first, before = [set(one["pictures"]) for one in self.starts()], self.stored()
        self.assertEqual(([len(one) for one in first], len(before)), ([8, 8, 8], 16))
        self.assertIn("upscale", os.listdir(self.work))
        self.orders()
        report = self.upscale(pictures)
        self.right(report, pictures)
        again = set().union(*(one["pictures"] for one in self.starts()))
        self.assertEqual(len(again & set().union(*first)), 3, "five of the eight answers were finished")
        self.assertLess(again & set().union(*first), first[2])
        self.assertEqual((report.made, report.from_store, self.counts[0]), (19, 21, (21, 40)))
        self.assertEqual({name: data for name, data in self.stored().items() if name in before}, before)
        self.assertEqual(os.listdir(self.work), ["pictures"])

    def test_only_right_answers_are_taken_from_the_work_folder(self):
        pictures = some(6)
        good = [as_png(four_times(one)) for one in pictures.values()]
        for one, data in zip(pictures.values(), (good[0], good[1][:-14] + bytes(14), good[3], b"", good[4][:-30])):
            write(data, self.work, "upscale", "out", self.name(one))
        write(good[5], self.work, "upscale", "in", self.name(pictures["p005"]))
        write(good[5], self.work, "upscale", "out", "000.png")
        write(good[5], self.work, "upscale", "out", self.name(picture(99)))
        report = self.upscale(pictures)
        self.right(report, pictures)
        self.assertEqual((report.made, report.from_store), (5, 1))
        self.assertEqual([len(one["files"]) for one in self.starts()], [5])
        self.assertEqual(sorted(self.stored()), sorted(map(self.name, pictures.values())))

    def test_a_finished_picture_is_not_replaced_from_the_work_folder(self):
        pictures = some(2)
        self.upscale(pictures)
        before = self.stored()
        write(as_png(four_times(picture(0)).point(lambda v: v ^ 1)), self.work, "upscale", "out", self.name(picture(0)))
        self.right(self.upscale(pictures), pictures)
        self.assertEqual(self.stored(), before)

    def test_the_last_clearing_changes_no_result(self):
        real, pictures = reuse.remove_path, some(3)

        def remove_path(path):
            if os.path.basename(path) == "upscale" and os.path.exists(os.path.join(self.home, "starts.jsonl")):
                raise error(5, "no", path)
            real(path)
        for error in (OSError, PermissionError):
            shutil.rmtree(self.store, ignore_errors=True)
            with mock.patch.object(reuse, "remove_path", remove_path):
                self.right(self.upscale(pictures), pictures)
            self.starts()
        self.orders(starts=["no driver"])
        with mock.patch.object(reuse, "remove_path", remove_path), self.refused("no-gpu"):
            self.upscale(some(5))

    def test_leftovers_go_also_when_nothing_is_to_be_made(self):
        self.upscale(some(3))
        write(b"half", self.work, "upscale/out/00.png")
        self.upscale(some(3))
        self.assertEqual(os.listdir(self.work), ["pictures"])

    @unittest.skipUnless(os.name == "nt", "only Windows refuses to remove an open file")
    def test_leftovers_that_are_in_use(self):
        write(b"half", self.work, "upscale/out/00.png")
        with open(os.path.join(self.work, "upscale", "out", "00.png"), "rb"), mock.patch("doa2u_importer.reuse.RENAME_WAIT", 0), \
                self.refused("locked", os.path.join(self.work, "upscale"), "try again in a few minutes"):
            self.upscale(some(3))


@needs_numpy
class Command(stage_run.Command):
    """The command line, with the made-up games of test_stage_run.py, the DOA2U files kept by an earlier run and its set in place."""
    use_fake, orders, starts = WithTheFake.use_fake, WithTheFake.orders, WithTheFake.starts

    def setUp(self):
        super().setUp()
        self.use_fake(os.path.join(self.root, "fake"))
        self.kept = {name: self.source().doa2u(name) for name in kept.ENTRIES}
        self.kept[kept.XBE] = self.source().xbe()
        for name, data in {**self.kept, kept.LIST: kept.write_list(self.kept)}.items():
            write(data, self.ud, "stages_work/sources", name)
        self.sent = {stage: {"tex_%03d_rgb" % n: picture(100 * i + n) for n in range(5)} for i, stage in enumerate(convert.STAGES)}
        self.sent[convert.STAGES[0]]["tex_000_a"] = picture(77, mode="L")
        self.asked = []             # the stages whose pictures were read
        self.patch(convert, "pictures_to_upscale", lambda stage, files, log=None: self.answer(stage))
        self.built, self.building = [], {}      # the stages that were built, and what comes instead: an exception or (stage.tp, stage_dat.bin)
        self.patch(convert, "build_stage", self.build)
        self.older = self.put_set()
        self.finished = None
        real = upscale._Run.use_pictures

        def use_pictures(run, files, finished, keys):
            self.files, self.finished = files, {stage: dict(one) for stage, one in finished.items()}
            return real(run, files, finished, keys)
        self.patch(upscale._Run, "use_pictures", use_pictures)

    def source(self):
        return convert.StageSources(*(os.path.join(self.doa2u, name) for name in ("datahdd.afs", "datadvd.afs")),
                                    os.path.join(self.game, "stg.afs"), os.path.join(self.doa2u, "DOA2.xbe"))

    def answer(self, stage):
        self.asked.append(stage)
        if isinstance(self.sent[stage], Exception):
            raise self.sent[stage]
        return self.sent[stage]

    def build(self, stage, files, pictures=None, log=None):
        self.built.append(stage)
        instead = self.building.get(stage)
        if isinstance(instead, BaseException):
            raise instead
        return instead or (self.with_pictures(stage, pictures), stage_run.built(stage)[1])

    @staticmethod
    def with_pictures(stage, pictures):
        """A stage.tp that is another one for each picture that is another one."""
        return stage_run.built(stage)[0] + "".join("%s %s\n" % (name, sha256(points(one))) for name, one in sorted(pictures.items())).encode()

    def arguments(self, *more):
        return ["upscale", "--user-data", self.ud, "--game", self.game, "--tool", FAKE, "--progress", *more]

    def report(self):
        return json.loads(read(self.ud, REPORT))

    def result(self, code, text, *arguments):
        """The command is refused with these lines at its end, and with a text that starts so."""
        exit_code, lines = self.command(*arguments)
        self.assertEqual((exit_code, lines[-1]), (1, "@result failed -"))
        self.assertTrue(lines[-2].startswith("@refused %s %s" % (code, text)), lines[-2])
        self.assertTrue(self.errors.getvalue().startswith("upscaling refused: %s: %s" % (code, text)), self.errors.getvalue())
        self.assertIsNone(self.finished)

    def no_report(self):
        with contextlib.suppress(FileNotFoundError):
            os.remove(os.path.join(self.ud, *REPORT.split("/")))

    def ends(self, word):
        """The command ends so with exit code 0; its lines."""
        self.no_report()
        self.starts()
        self.asked, self.built, self.finished = [], [], None
        code, lines = self.command()
        self.assertEqual((code, lines[-1], self.errors.getvalue()), (0, "@result %s %s" % (word, os.path.join(self.ud, *REPORT.split("/"))), ""))
        self.assertEqual(self.report()["result"], word)
        return lines

    def refuses(self, code, text):
        """The command is refused so; its lines."""
        self.no_report()
        self.starts()
        self.asked, self.built, self.finished = [], [], None
        exit_code, lines = self.command()
        self.assertEqual((exit_code, lines[-2:]), (1, ["@refused %s %s" % (code, text), "@result failed -"]))
        return lines

    def nothing_was_done(self):
        """No picture was read or made, no stage was built."""
        self.assertEqual((self.asked, self.starts(), self.built), ([], [], []))

    def upscaled(self, name):
        """The packed file with all pictures of this stage"""
        stage = stage_run.STAGES[name]
        return pack.pack(self.with_pictures(stage, {key: four_times(one) for key, one in self.sent[stage].items()}))

    def in_line(self, older, *names):
        """The set that waits is this older one and the upscaled textures of these stages, and nothing else."""
        stages, files = self.new_set()
        right = {**older, **{name + stage_run.UPSCALED: self.upscaled(name) for name in names}}
        self.assertEqual(sorted(files), sorted(right))
        self.assertEqual([file for file in right if files[file] != right[file]], [])
        return stages

    def left(self):
        """What is in stages_work, without what always is."""
        return set(os.listdir(os.path.join(self.ud, "stages_work"))) - {"sources", "doa2u.lock", *(REPORT.split("/")[1:])}

    def stored(self):
        return {name for name in tree(self.ud) if name.startswith("stages_work/pictures/")}

    def fill_store(self):
        """All pictures are there from an earlier run."""
        for one in self.sent.values():
            for sent in one.values():
                write(as_png(four_times(sent)), self.ud, "stages_work/pictures", upscale.key_of(sent) + ".png")


ALL = tuple(stage_run.STAGES)
IN_LINE = {"doa2u.new", "doa2u.ready"}


class Commands(Command):
    def test_from_nothing_and_again(self):
        installed = tree(os.path.join(self.ud, "stages"))
        lines = self.ends("ready")
        marked = [line for line in lines if line.startswith("@")]
        self.assertEqual(marked[:5], ["@phase pictures", "@progress 0 16", "@progress 8 16", "@progress 16 16", "@phase set"])
        self.assertEqual(sorted(self.finished), sorted(convert.STAGES))
        for stage, sent in self.sent.items():
            self.assertEqual({name: points(one) for name, one in self.finished[stage].items()},
                             {name: points(four_times(one)) for name, one in sent.items()})
        stages = self.in_line(self.older, *ALL)
        self.assertEqual({version for version, _ in stages.values()}, {stage_run.VERSION})
        report = self.report()
        self.assertEqual(report["pictures"], {"all": 16, "made": 16, "from_store": 0, "kept_original": []})
        self.assertEqual((report["graphics_chips"], report["failed"]), ("Fake Chip 5070, Fake(TM) Graphics", []))
        self.assertEqual((self.left(), tree(os.path.join(self.ud, "stages"))), (IN_LINE, installed))
        before = {name: data for name, data in tree(self.ud).items() if name != REPORT}
        with mock.patch.object(kept, "read", mock.Mock(side_effect=AssertionError("the DOA2U files are not needed"))):
            lines = self.ends("current")
        self.nothing_was_done()
        self.assertEqual([line for line in lines if line.startswith("@")], ["@phase pictures", lines[-1]])
        self.assertEqual({name: data for name, data in tree(self.ud).items() if name != REPORT}, before)
        self.assertEqual(self.report()["pictures"], {"all": 0, "made": 0, "from_store": 0, "kept_original": []})

    def test_progress_while_the_set_is_made(self):
        for failing in ({}, {convert.STAGES[1]: StagesRefused("game-files", "x")}):
            with self.subTest(failing):
                self.building = failing
                lines = self.ends("ready")
                at = lines.index("@phase set")
                counts = [tuple(map(int, line.split(" ")[1:])) for line in lines if line.startswith("@progress ")]
                self.assertEqual(counts, sorted(counts))
                rows = [tuple(map(int, line.split(" ")[1:])) for line in lines[at:] if line.startswith("@progress ")]
                self.assertEqual((len({total for _, total in rows}), rows[-1][0]), (1, rows[-1][1]))
                self.assertGreater(len(rows), 3)
                self.assertGreater(rows[0][0], 16)
                self.assertEqual(len(rows), len(set(rows)))
                shutil.rmtree(os.path.join(self.ud, "stages_work", "doa2u.new"))

    def test_pictures_from_the_store(self):
        self.fill_store()
        lines = self.ends("ready")
        self.assertEqual(self.starts(), [])
        self.assertIn("@progress 16 16", lines)
        self.in_line(self.older, *ALL)
        self.assertEqual(self.report()["pictures"], {"all": 16, "made": 0, "from_store": 16, "kept_original": []})

    def test_the_report_names_the_pictures_that_stay_original(self):
        self.orders([(self.sent["03_aquarium_sea"]["tex_004_rgb"], ["black"])])
        self.ends("ready")
        self.assertEqual(self.report()["pictures"], {"all": 16, "made": 15, "from_store": 0, "kept_original": ["aquarium/tex_004_rgb"]})
        self.assertNotIn("tex_004_rgb", self.finished["03_aquarium_sea"])
        self.assertIn("tex_004_rgb", self.finished["01_frozen_peaks"])
        del self.sent["03_aquarium_sea"]["tex_004_rgb"]         # the stage was built without it
        self.in_line(self.older, *ALL)
        self.ends("current")                                    # and that is that
        self.nothing_was_done()

    def test_what_a_killed_run_of_stages_left_goes(self):
        """The same as `stages` clears. A restored DOA2.xbe is left to that command."""
        waiting = self.put_waiting(set_aside=True, sounds=b"waits")
        write(b"half", self.ud, "stages_work/doa2u.new/manifest.txt")
        for name in ("doa2u.part/x", "doa2u.part.ready", "doa2u.ready.before", "sources.new/env_GL.wva", "doa2u-xbe/DOA2.xbe", "doa2u-xbe.ours"):
            write(b"x", self.ud, "stages_work", name)
        installed = tree(os.path.join(self.ud, "stages"))
        self.ends("ready")
        self.in_line(waiting, *ALL)
        self.assertEqual(self.left(), {*IN_LINE, "doa2u.finished", "doa2u.finished.ready", "doa2u-xbe", "doa2u-xbe.ours"})
        self.assertEqual(tree(os.path.join(self.ud, "stages")), installed)

    def test_refusals_of_the_upscaler(self):
        before = tree(self.ud)
        for code, orders in (("no-gpu", dict(starts=["no driver"])), ("upscaler-failed", dict(starts=["cut model"])),
                             ("too-many-bad", dict(every=["black"]))):
            with self.subTest(code):
                self.orders(**orders)
                self.result(code, "")
                report = self.report()
                self.assertEqual((report["result"], report["refusal"]["code"]), ("refused", code))
                self.assertTrue(report["refusal"]["traceback"])
                self.no_report()
                self.assertEqual({name: tree(self.ud).get(name) for name in before}, before)
                self.assertEqual((self.left(), self.built), ({"pictures"}, []))

    def test_files_that_are_missing(self):
        os.rename(os.path.join(self.game, "stg.afs"), os.path.join(self.game, "away"))
        self.result("missing-file", "stg.afs")
        os.rename(os.path.join(self.game, "away"), os.path.join(self.game, "stg.afs"))
        os.remove(os.path.join(self.ud, "stages_work", "sources", "env_GL.wva"))
        self.result("missing-file", "env_GL.wva")
        shutil.rmtree(os.path.join(self.ud, "stages_work", "sources"))
        self.result("missing-file", "no DOA2U files were kept")
        self.assertEqual(self.starts(), [])
        self.result("failed", "there is no user data folder", "upscale", "--user-data", self.ud + "x", "--game", self.game, "--tool", FAKE,
                    "--progress")

    def test_the_lock_is_the_one_of_the_command_stages(self):
        with importer._Lock(os.path.join(self.ud, "stages_work", "doa2u.lock")):
            self.result("locked", "another DOA2U import is running")
        self.assertEqual((self.starts(), os.path.exists(os.path.join(self.ud, *REPORT.split("/")))), ([], False))

    def test_a_drive_without_locks(self):
        """Another word than `locked`: the game would wait for ever, and start the command every five minutes."""
        with mock.patch("msvcrt.locking" if os.name == "nt" else "fcntl.flock", side_effect=OSError(errno.ENOLCK, "No locks available")):
            self.result("no-lock", "this file cannot be locked (No locks available)")
        self.assertEqual((self.starts(), os.path.exists(os.path.join(self.ud, *REPORT.split("/")))), ([], False))

    def test_a_fault_that_is_about_all_stages_ends_the_run(self):
        """It is not remembered as one of the stage."""
        for error, code, text in ((StagesRefused("locked", "stg.afs"), "locked", "stg.afs"), (MemoryError(), "failed", "not enough memory")):
            for where in (self.sent, self.building):
                with self.subTest(code, building=where is self.building):
                    before, where["01_frozen_peaks"] = where.get("01_frozen_peaks"), error
                    self.refuses(code, text)
                    where["01_frozen_peaks"] = before
                    self.assertLessEqual(self.left(), {"pictures"})
        self.ends("ready")
        self.in_line(self.older, *ALL)

    def test_without_the_switch_there_are_no_marked_lines_and_the_game_changes_nothing(self):
        arguments = self.arguments("--from-game")
        arguments.remove("--progress")
        code, lines = self.command(*arguments)
        self.assertEqual((code, [line for line in lines if line.startswith("@")]), (0, []))
        self.assertTrue(lines)
        self.in_line(self.older, *ALL)

    def test_the_arguments(self):
        for missing in ("--user-data", "--game", "--tool"):
            arguments = self.arguments()
            at = arguments.index(missing)
            with contextlib.redirect_stderr(io.StringIO()):
                self.assertEqual(cli.main(arguments[:at] + arguments[at + 2:]), 2, missing)

    def test_an_importer_that_is_not_whole(self):
        with mock.patch.dict(sys.modules, {"doa2u_importer.stages.upscale": None}):
            with mock.patch.object(sys.modules["doa2u_importer.stages"], "upscale", None):
                del sys.modules["doa2u_importer.stages"].upscale
                self.result("failed", "the importer is not whole")

    def test_an_unfinished_report_is_cleared_by_the_command_stages(self):
        self.assertTrue(stage_run.run.TEMPORARY.fullmatch("doa2u-upscale-20260101-000000.json.tmp7"))
        self.assertTrue(stage_run.run.TEMPORARY.fullmatch("doa2u-upscale-failed.json.tmp7"))
        self.assertFalse(stage_run.run.TEMPORARY.fullmatch("doa2u-upscale-20260101-000000.json"))


class WhichSet(Command):
    """The new set is the newest whole one with the upscaled textures."""

    def test_only_the_one_that_waits(self):
        for set_aside in (False, True):
            with self.subTest(set_aside=set_aside):
                shutil.rmtree(os.path.join(self.ud, "stages"), ignore_errors=True)
                waiting = self.put_waiting(set_aside=set_aside, sounds=b"waits")
                self.ends("ready")
                self.in_line(waiting, *ALL)
                self.assertEqual(self.next_start(), self.new_set()[1])
                self.assertEqual({name: read(self.ud, "stages_work", "doa2u.finished", name) for name in waiting}, waiting)   # stays behind it
                self.assertFalse(os.path.exists(os.path.join(self.ud, "stages")))
                shutil.rmtree(os.path.join(self.ud, "stages_work", "doa2u.finished"))
                shutil.rmtree(os.path.join(self.ud, "stages_work", "doa2u.new"))

    def test_the_one_that_waits_before_the_installed_one(self):
        installed = tree(os.path.join(self.ud, "stages"))
        waiting = self.put_waiting(sounds=b"waits")
        self.assertNotEqual(waiting, self.older)
        self.ends("ready")
        self.in_line(waiting, *ALL)
        self.assertEqual(tree(os.path.join(self.ud, "stages")), installed)

    def test_the_installed_one_when_the_waiting_one_is_not_finished(self):
        self.put_waiting(sounds=b"waits")
        os.remove(os.path.join(self.ud, "stages_work", "doa2u.ready"))
        self.ends("ready")
        self.in_line(self.older, *ALL)

    def test_a_damaged_one_that_waits(self):
        """The game would not put it in place while there is another one."""
        for name, data in (("aquarium.sfx_sea_arch_hit.wav", b"other"), ("frozen_peaks.stage.tp.pak", None)):
            with self.subTest(name):
                shutil.rmtree(os.path.join(self.ud, "stages_work", "doa2u.finished"), ignore_errors=True)
                self.assertIn(name, self.put_waiting(sounds=b"waits"))
                path = os.path.join(self.ud, "stages_work", "doa2u.new", name)
                write(data, path) if data else os.remove(path)
                self.ends("ready")
                self.in_line(self.older, *ALL)
        self.put_waiting(sounds=b"waits")
        write(b"other", self.ud, "stages_work/doa2u.new/aquarium.motion.bin")
        aside = self.put_waiting(sounds=b"aside", set_aside=True)           # the game takes this one then
        self.ends("ready")
        self.in_line(aside, *ALL)

    def test_a_damaged_set_when_there_is_no_other(self):
        """The game still uses what is whole of it, so no set with less may take its place. It needs another import."""
        for what, put, folder in (("waits", self.put_waiting, "stages_work/doa2u.new"), ("installed", self.put_set, "stages/doa2u")):
            for file, data, why in (("motion.bin", b"other", "aquarium.motion.bin is damaged"),
                                    ("sfx_sea_arch_hit.wav", b"other", "aquarium.sfx_sea_arch_hit.wav is damaged"),
                                    ("sfx_sea_arch_hit.wav", None, "aquarium.sfx_sea_arch_hit.wav: No such file or directory"),
                                    ("stage.tp.pak", b"other", "aquarium.stage.tp.pak is damaged")):
                for upscaled in ((), ("aquarium",), ALL):       # a whole upscaled file beside a damaged original too
                    with self.subTest(what, file=file, data=data, upscaled=upscaled):
                        for one in ("stages", "stages_work/doa2u.new"):
                            shutil.rmtree(os.path.join(self.ud, *one.split("/")), ignore_errors=True)
                        self.assertIn("aquarium." + file, put(upscaled=upscaled))
                        path = os.path.join(self.ud, *folder.split("/"), "aquarium." + file)
                        write(data, path) if data else os.remove(path)
                        before = tree(os.path.join(self.ud, *folder.split("/")))
                        self.refuses("game-files", "aquarium: " + why)
                        self.nothing_was_done()
                        self.assertEqual(tree(os.path.join(self.ud, *folder.split("/"))), before)
                        self.assertLessEqual(self.left(), IN_LINE)

    def test_two_damaged_sets(self):
        """The newer one is named."""
        self.put_set()
        write(b"other", self.ud, "stages/doa2u/frozen_peaks.motion.bin")
        self.put_waiting()
        for name in ("aquarium.motion.bin", "new_zack_island.motion.bin"):
            write(b"other", self.ud, "stages_work/doa2u.new", name)
        self.refuses("game-files", "aquarium: aquarium.motion.bin is damaged, new_zack_island: new_zack_island.motion.bin is damaged")
        self.nothing_was_done()

    def test_there_is_none(self):
        shutil.rmtree(os.path.join(self.ud, "stages"))
        self.refuses("missing-file", "there is no finished set of stages")
        self.nothing_was_done()
        for manifest in (b"version 2\n", b"version 1\n"):
            write(manifest, self.ud, "stages/doa2u/manifest.txt")
            self.refuses("missing-file", "there is no finished set of stages")
            self.nothing_was_done()

    def test_a_set_in_use(self):
        with stage_run.Kept.in_use("aquarium.motion.bin"):
            self.refuses("locked", "aquarium.motion.bin")
        self.nothing_was_done()

    def test_a_stage_of_another_version(self):
        """It stays as it is. Told by its files: the number stands for all three."""
        for file in ("stage.tp", "stage_dat.bin", "motion.bin"):
            with self.subTest(file):
                shutil.rmtree(os.path.join(self.ud, "stages_work", "doa2u.new"), ignore_errors=True)
                older = self.put_set(changed=("aquarium." + file,))
                self.ends("ready")
                self.assertEqual(self.asked, ["01_frozen_peaks", "02_new_zack_island_bc"])
                self.in_line(older, "frozen_peaks", "new_zack_island")
                failed, = self.report()["failed"]
                self.assertEqual((failed["stage"], failed["reason"]), ("aquarium", "aquarium is of another version"))
                self.assertIn("pictures", self.left())
                self.refuses("game-files", "aquarium is of another version")       # at the next start of the game
                self.nothing_was_done()

    def test_a_manifest_that_names_another_fingerprint(self):
        manifest = read(self.ud, "stages/doa2u/manifest.txt")
        right = self.right["aquarium"]
        fingerprint = sha256(right["stage_dat.bin"] + right["motion.bin"]).encode()
        self.assertEqual(manifest.count(fingerprint), 1)
        write(manifest.replace(fingerprint, b"0" * 64), self.ud, "stages/doa2u/manifest.txt")
        self.ends("ready")
        self.assertNotIn("03_aquarium_sea", self.asked)

    def test_a_stage_that_this_importer_does_not_know(self):
        files = self.put_set()
        more = {"harbour.stage.tp.pak": b"a", "harbour.stage_dat.bin.pak": b"b", "harbour.motion.bin": b"c"}
        listed = {name: (stage_run.VERSION, sha256(one["stage_dat.bin"] + one["motion.bin"])) for name, one in self.right.items()}
        manifest = stage_run.run.write_manifest({**listed, "harbour": (9, "1" * 64)}, {**files, **more})
        for name, data in {**more, "manifest.txt": manifest}.items():
            write(data, self.ud, "stages/doa2u", name)
        self.ends("ready")
        self.assertEqual(self.in_line({**files, **more}, *ALL)["harbour"], (9, "1" * 64))
        self.refuses("game-files", "harbour is of another version")
        self.nothing_was_done()

    def test_no_stage_can_get_them(self):
        self.put_set(changed=[name + ".stage.tp" for name in ALL])
        with mock.patch.object(kept, "read", mock.Mock(side_effect=AssertionError)):
            self.refuses("game-files", ", ".join("%s is of another version" % name for name in sorted(ALL)))
        self.nothing_was_done()
        self.assertEqual(self.left(), set())

    def test_only_those_that_lack_them_are_made(self):
        older = self.put_set(upscaled=("frozen_peaks",))
        self.ends("ready")
        self.assertEqual((self.asked, self.built), ([stage_run.STAGES[name] for name in ("new_zack_island", "aquarium")],) * 2)
        self.in_line(older, "new_zack_island", "aquarium")
        self.assertEqual(self.report()["pictures"]["all"], 10)
        self.assertEqual(self.left(), IN_LINE)

    def test_a_damaged_upscaled_file_is_made_anew(self):
        older = self.put_set(upscaled=ALL)
        for data in (b"other", None):
            with self.subTest(data):
                path = os.path.join(self.ud, "stages", "doa2u", "aquarium" + stage_run.UPSCALED)
                write(data, path) if data else os.remove(path)
                self.ends("ready")
                self.assertEqual(self.built, ["03_aquarium_sea"])
                self.in_line(older, "aquarium")
                shutil.rmtree(os.path.join(self.ud, "stages_work", "doa2u.new"))

    def test_a_set_that_changes_meanwhile(self):
        """The job tries again by itself."""
        def another():
            self.put_set(sounds=b"new")

        def damaged():
            write(b"version 1\n", self.ud, "stages/doa2u/manifest.txt")

        def gone():
            shutil.rmtree(os.path.join(self.ud, "stages"))

        def newer():
            self.put_waiting(sounds=b"new")
        self.fill_store()
        for change in (another, damaged, gone, newer):
            with self.subTest(change.__name__):
                self.older = self.put_set()
                shutil.rmtree(os.path.join(self.ud, "stages_work", "doa2u.new"), ignore_errors=True)
                real = stage_run.run._write_file

                def last_file(path, data):
                    real(path, data)
                    if path.endswith("manifest.txt"):
                        change()
                with mock.patch.object(stage_run.run, "_write_file", last_file):
                    self.refuses("locked", "the stages were changed by another program")
                self.assertEqual(self.built, [] if change != another else list(convert.STAGES), "they are kept from the first time")
                after = self.next_start()
                self.assertEqual(after is None, change != newer)
                self.assertEqual(len(self.stored()), 16)
        self.put_waiting(sounds=b"new")
        self.ends("ready")
        self.assertEqual(self.built, [])
        self.in_line(self.put_set(sounds=b"new"), *ALL)

    def test_a_marker_that_goes_meanwhile(self):
        """The game has just put that set in place."""
        self.put_waiting(sounds=b"waits")

        def build(stage, files, pictures=None, log=None):
            with contextlib.suppress(FileNotFoundError):
                os.remove(os.path.join(self.ud, "stages_work", "doa2u.ready"))
            return self.build(stage, files, pictures, log)
        with mock.patch.object(convert, "build_stage", build):
            self.refuses("locked", "the stages were changed by another program")


class StagesThatFail(Command):
    """One stage cannot get its upscaled textures: the others do, and no later run works on it for nothing."""

    def fails(self, stage, reason, *others):
        name = {one: name for name, one in stage_run.STAGES.items()}[stage]
        self.ends("ready")
        self.in_line(self.older, *others)
        failed, = self.report()["failed"]
        self.assertEqual((failed["stage"], failed["reason"]), (name, reason))
        self.assertTrue(failed["cause"] and failed["traceback"])
        self.assertIn("pictures", self.left())

    def test_its_pictures_cannot_be_read(self):
        good, self.sent["01_frozen_peaks"] = self.sent["01_frozen_peaks"], StagesRefused("game-files", "stage_GL1.xpr")
        self.fails("01_frozen_peaks", "stage_GL1.xpr", "new_zack_island", "aquarium")
        self.assertEqual(sorted(self.finished), ["02_new_zack_island_bc", "03_aquarium_sea"])
        self.not_again("stage_GL1.xpr")
        self.sent["01_frozen_peaks"] = good

    def not_again(self, reason):
        """The next runs find it out at once; one that was killed meanwhile changes nothing about that."""
        for _ in range(2):
            self.refuses("game-files", reason)
            self.nothing_was_done()

    def test_it_cannot_be_built(self):
        self.building["02_new_zack_island_bc"] = StagesRefused("failed", "stage.tp has too many bytes")
        self.fails("02_new_zack_island_bc", "stage.tp has too many bytes", "frozen_peaks", "aquarium")
        self.not_again("stage.tp has too many bytes")

    def test_it_is_built_with_another_floor(self):
        """stage_dat.bin and motion.bin must give the fingerprint that the set names."""
        tp, dat = stage_run.built("03_aquarium_sea")
        self.building["03_aquarium_sea"] = tp, dat + b"\0"
        self.fails("03_aquarium_sea", "aquarium came out different from the one of the set", "frozen_peaks", "new_zack_island")
        self.not_again("aquarium came out different from the one of the set")

    def test_it_is_built_with_other_tables(self):
        real = upscale.motion.write_motion
        with mock.patch.object(upscale.motion, "write_motion", lambda name, tables: real(name, tables) + b"\0" * (name == "aquarium")):
            self.fails("03_aquarium_sea", "aquarium came out different from the one of the set", "frozen_peaks", "new_zack_island")

    def test_all_of_them(self):
        for where in (self.sent, self.building):
            with self.subTest(building=where is self.building):
                before = dict(where)
                where.update({stage: StagesRefused("game-files", stage) for stage in convert.STAGES})
                self.refuses("game-files", ", ".join(convert.STAGES))
                self.assertIsNone(self.next_start())
                self.not_again(", ".join(stage_run.STAGES[name] for name in sorted(ALL)))
                where.clear()
                where.update(before)
                self.forget()

    def forget(self):
        os.remove(os.path.join(self.ud, "stages_work", "doa2u-upscale-failed.json"))

    def test_one_after_the_other(self):
        """The first one is not forgotten over the second."""
        self.building["01_frozen_peaks"] = StagesRefused("game-files", "one")
        self.older = self.put_set(stages=("frozen_peaks", "aquarium"))
        self.ends("ready")
        self.building["02_new_zack_island_bc"] = StagesRefused("game-files", "two")
        shutil.rmtree(os.path.join(self.ud, "stages_work", "doa2u.new"))
        self.put_set(upscaled=("aquarium",))
        self.refuses("game-files", "one, two")
        self.assertEqual(self.built, ["02_new_zack_island_bc"])
        self.not_again("one, two")

    def tried_again(self):
        self.building = {}
        self.ends("ready")
        self.assertIn("03_aquarium_sea", self.built)

    def test_a_new_import_makes_it_due_again(self):
        """Also one that gives the very same stages: it brings other DOA2U files."""
        self.building["03_aquarium_sea"] = StagesRefused("game-files", "x")
        self.ends("ready")
        self.no_report()
        with mock.patch.object(convert, "build_stage", stage_run.built):
            code, lines = self.command("stages", "--user-data", self.ud, "--game", self.game, "--from-kept", "--progress")
        self.assertTrue(lines[-1].startswith("@result ok "), lines[-1])
        self.assertIn("frozen_peaks" + stage_run.UPSCALED, self.new_set()[1])
        self.tried_again()
        self.assertEqual(self.built, ["03_aquarium_sea"])

    def test_another_importer_makes_it_due_again(self):
        self.building["03_aquarium_sea"] = StagesRefused("game-files", "x")
        self.ends("ready")
        with mock.patch.object(upscale, "importer_id", lambda: "another"):
            self.tried_again()

    def test_another_stage_in_the_set_makes_it_due_again(self):
        self.building["03_aquarium_sea"] = StagesRefused("game-files", "x")
        self.ends("ready")
        path = os.path.join(self.ud, "stages_work", "doa2u-upscale-failed.json")
        known = json.loads(read(path))
        self.assertEqual(sorted(known["stages"]), ["aquarium"])
        known["stages"]["aquarium"][0] = "0" * 64
        write(json.dumps(known).encode(), path)
        self.tried_again()

    def test_a_damaged_list_of_them_is_none(self):
        self.building["03_aquarium_sea"] = StagesRefused("game-files", "x")
        self.ends("ready")
        path = os.path.join(self.ud, "stages_work", "doa2u-upscale-failed.json")
        whole = json.loads(read(path))
        for data in (b"", b"[]", b"{}", b"\xff", json.dumps({**whole, "stages": []}).encode(), json.dumps({**whole, "stages": {"aquarium": 1}}).encode()):
            with self.subTest(data):
                write(data, path)
                self.refuses("game-files", "x")
                self.assertEqual(self.built, ["03_aquarium_sea"])

    def test_a_list_that_cannot_be_written(self):
        self.building["03_aquarium_sea"] = StagesRefused("game-files", "x")
        real = importer._write_new

        def refuses(path, data):
            if path.endswith("doa2u-upscale-failed.json"):
                raise stage_run.ImportRefused(path, "no", code="no-write")
            real(path, data)
        with mock.patch.object(importer, "_write_new", refuses):
            self.ends("ready")
        self.in_line(self.older, "frozen_peaks", "new_zack_island")

    def test_a_bad_disk_is_not_the_stages_fault(self):
        for where in (self.sent, self.building):
            with self.subTest(building=where is self.building):
                error = StagesRefused("failed", "stg.afs: broken")
                error.__cause__ = OSError(5, "broken")
                before, where["03_aquarium_sea"] = where.get("03_aquarium_sea"), error
                self.ends("ready")
                where["03_aquarium_sea"] = before
                self.ends("ready")
                self.assertEqual(self.built, ["03_aquarium_sea"])
                for name in ("doa2u.new", "doa2u.finished"):
                    shutil.rmtree(os.path.join(self.ud, "stages_work", name))

    def test_a_bad_disk_for_all_stages(self):
        """Another import from the disc would not help."""
        def error():
            found = StagesRefused("failed", "stg.afs: broken")
            found.__cause__ = OSError(5, "broken")
            return found
        for where in (self.sent, self.building):
            with self.subTest(building=where is self.building):
                before = dict(where)
                where.update({stage: error() for stage in convert.STAGES})
                self.refuses("failed", "stg.afs: broken")
                self.assertNotIn("doa2u-upscale-failed.json", self.left())
                where[convert.STAGES[1]] = StagesRefused("game-files", "x")         # an import may help that one
                self.refuses("game-files", "stg.afs: broken, x")
                where.clear()
                where.update(before)
                self.forget()

    def test_the_pictures_that_no_stage_uses_any_more(self):
        self.building["02_new_zack_island_bc"] = StagesRefused("game-files", "x")
        old = "stages_work/pictures/%s.png" % upscale.key_of(picture(999))
        write(b"old", self.ud, old)
        self.ends("ready")
        self.assertEqual((old in self.stored(), len(self.stored())), (False, 16))
        self.forget()
        write(b"old", self.ud, old)
        self.refuses("game-files", "x")
        self.assertEqual((old in self.stored(), len(self.stored())), (True, 17), "only a run with all pictures knows")

    def test_the_importers_own_files_make_its_name(self):
        folder = os.path.join(os.path.dirname(self.root), "stages")
        shutil.copytree(os.path.dirname(upscale.__file__), folder)
        first = upscale.importer_id()
        self.assertEqual((first, upscale.importer_id()), (upscale.importer_id(folder), first))
        with open(os.path.join(folder, "hd_sea.py"), "ab") as f:
            f.write(b"# changed\n")
        self.assertNotEqual(upscale.importer_id(folder), first)
        write(read(upscale.DATA_DIR, stage_run.run.EXPECTED) + b"\n", self.root, stage_run.run.EXPECTED)
        with mock.patch.object(upscale, "DATA_DIR", self.root):
            self.assertNotEqual(upscale.importer_id(), first)


class BuiltBefore(Command):
    """The upscaled stages that a run built are kept until the set is in line, so that a run that was killed costs the stage it was at."""

    def in_built(self):
        folder = os.path.join(self.ud, "stages_work", "built")
        return {name: read(folder, name) for name in os.listdir(folder)} if os.path.isdir(folder) else {}

    def killed_at(self, number):
        """A run that is killed while this stage is built; the files it kept."""
        self.no_report()
        self.building, self.built = {convert.STAGES[number]: stage_run.Killed()}, []
        with contextlib.suppress(stage_run.Killed):
            self.command()
            self.fail("it was not killed")
        self.building = {}
        return self.in_built()

    def finishes(self, *built):
        """The next run builds only these and gives the right set."""
        self.ends("ready")
        self.assertEqual(self.built, [convert.STAGES[number] for number in built])
        self.in_line(self.older, *ALL)
        self.assertEqual(self.left(), IN_LINE)
        shutil.rmtree(os.path.join(self.ud, "stages_work", "doa2u.new"))

    def test_a_kill_between_the_stages(self):
        for done in (1, 2):
            with self.subTest(done):
                self.assertEqual(len(self.killed_at(done)), done)
                self.assertIsNone(self.next_start(), "no set before all are built")
                self.assertEqual(len(self.killed_at(2)), 2)
                self.finishes(2)

    def test_the_pictures_of_a_kept_stage_are_not_opened(self):
        self.killed_at(2)
        self.patch(upscale._Run, "use_pictures", REAL_USE_PICTURES)
        real, opened = upscale.Finished.__getitem__, []
        self.patch(upscale.Finished, "__getitem__", lambda pictures, name: (opened.append(name), real(pictures, name))[1])
        self.finishes(2)
        self.assertEqual(sorted(opened), sorted(self.sent[convert.STAGES[2]]))

    def test_a_damaged_one_is_built_again(self):
        def swapped(kept):
            (a, one), (b, other) = kept.items()
            return {a: other, b: one}
        for what, change in (("one letter", lambda kept: {name: data[:-1] + bytes([data[-1] ^ 1]) for name, data in kept.items()}),
                             ("its head", lambda kept: {name: bytes([data[0] ^ 1]) + data[1:] for name, data in kept.items()}),
                             ("shorter", lambda kept: {name: data[:-1] for name, data in kept.items()}),
                             ("empty", lambda kept: dict.fromkeys(kept, b"")), ("those of another stage", swapped)):
            with self.subTest(what):
                for name, data in change(self.killed_at(2)).items():
                    write(data, self.ud, "stages_work/built", name)
                self.assertEqual(len(self.killed_at(0)), 1, "the damaged one goes at once")
                self.finishes(0, 1, 2)

    def test_one_of_another_importer(self):
        before = self.killed_at(2)
        with mock.patch.object(upscale, "importer_id", lambda: "another"):
            after = self.killed_at(1)
            self.assertEqual((len(after), set(after) & set(before)), (1, set()), "those of the other one belong to nothing")
        self.finishes(0, 1, 2)

    def test_one_with_another_list_of_originals(self):
        """A picture that stayed original may come out well the next time."""
        self.orders([(self.sent[convert.STAGES[0]]["tex_000_rgb"], ["black", "black"])])
        self.assertEqual(len(self.killed_at(2)), 2)
        self.assertEqual(len(self.stored()), 15)
        self.assertEqual(len(self.killed_at(2)), 2)
        self.assertEqual(self.built, [convert.STAGES[2]], "it stayed original again")
        self.orders([])
        self.finishes(0, 2)

    def test_its_name_is_made_of_all_it_depends_on(self):
        def name(stage="aquarium", fingerprint="1" * 64, sent=None, done=("a", "b"), importer_is="x"):
            with mock.patch.object(upscale, "importer_id", lambda: importer_is):
                return upscale.built_key(stage, fingerprint, sent or {"a": picture(1), "b": picture(2)}, done)
        self.assertEqual(name(), name(sent={"b": picture(2), "a": picture(1)}, done={"b", "a"}))
        others = [name(), name("frozen_peaks"), name(fingerprint="2" * 64), name(importer_is="y"), name(done=("a",)), name(done=("b",)), name(done=()),
                  name(sent={"a": picture(2), "b": picture(1)}), name(sent={"a": picture(1), "b": picture(3)}), name(sent={"a": picture(1)}, done=("a",))]
        self.assertEqual(len(set(others)), len(others))
        self.assertTrue(all(stage_run.run.BUILT_FILE.fullmatch(one) for one in others))

    def test_what_belongs_to_nothing_goes(self):
        old = ("0" * 32, "0" * 32 + ".tmp5", "1" * 32 + ".tmp77")
        for name in (*old, "mine.txt"):
            write(b"x", self.ud, "stages_work/built", name)
        self.assertEqual(len(self.killed_at(1)), 2)
        self.assertIn("mine.txt", self.in_built())
        for name in old:
            write(b"x", self.ud, "stages_work/built", name)
        self.ends("ready")
        self.assertEqual(sorted(self.in_built()), ["mine.txt"])
        for name in old:
            write(b"x", self.ud, "stages_work/built", name)
        self.ends("current")                    # a run was killed before it came to that
        self.assertEqual(sorted(self.in_built()), ["mine.txt"])

    def test_they_go_when_a_smaller_set_has_all(self):
        """The pictures stay for the stage that is missing, a built stage serves nobody."""
        self.put_set(stages=("frozen_peaks", "aquarium"), upscaled=("frozen_peaks", "aquarium"))
        write(b"x", self.ud, "stages_work/built", "0" * 32)
        self.ends("current")
        self.assertEqual(self.in_built(), {})

    def test_they_go_when_a_stage_stays_without(self):
        self.building = {convert.STAGES[2]: StagesRefused("game-files", "x")}
        self.ends("ready")
        self.assertEqual(self.left(), {*IN_LINE, "pictures", "doa2u-upscale-failed.json"})

    def test_not_enough_memory(self):
        self.building = {convert.STAGES[2]: MemoryError()}
        self.refuses("failed", "not enough memory")
        self.building = {}
        self.finishes(2)

    def test_one_that_cannot_be_kept(self):
        """It costs only the time of another run."""
        real = stage_run.run._write_file

        def fails(path, data):
            if os.path.basename(os.path.dirname(path)) == "built":
                self.assertEqual(self.in_built(), {}, "the half of the one before is gone")
                write(b"half", path)
                raise PermissionError(13, "no", path)
            real(path, data)
        with mock.patch.object(stage_run.run, "_write_file", fails):
            self.finishes(0, 1, 2)
        self.assertEqual(len([line for line in self.report()["log"] if "could not be kept" in line]), 3)

    def test_one_that_cannot_be_read(self):
        self.killed_at(2)
        real = kept.read_file

        def held(path):
            if os.path.basename(os.path.dirname(path)) == "built":
                raise PermissionError(13, "in use", path)
            return real(path)
        with mock.patch.object(kept, "read_file", held):
            self.finishes(0, 1, 2)


class PowerCut(Command):
    """What the system has not written to the disk is lost then, so nothing goes before what takes its place is there."""

    def setUp(self):
        super().setUp()
        self.flushed = set()
        real = os.fsync

        def fsync(number):
            real(number)
            self.flushed.add(os.fstat(number).st_ino)
        self.patch(os, "fsync", fsync)

    def missing(self, *folder):
        """The files of a folder that may not be on the disk yet"""
        folder = os.path.join(self.ud, "stages_work", *folder)
        return [name for name in os.listdir(folder) if os.stat(os.path.join(folder, name)).st_ino not in self.flushed]

    def test_the_set_is_on_the_disk_before_the_pictures_go(self):
        seen = []

        def clear(run, files):
            self.assertEqual((self.missing("doa2u.new"), len(self.stored())), ([], 16))
            self.assertIn(os.stat(os.path.join(self.ud, "stages_work", "doa2u.ready")).st_ino, self.flushed)
            seen.append(1)
        with mock.patch.object(upscale._Run, "clear_pictures", clear):
            self.ends("ready")
        self.assertEqual(seen, [1])

    def test_a_kept_stage_is_on_the_disk_before_it_gets_its_name(self):
        real, seen = importer._rename, []

        def rename(path, to):
            if os.path.basename(os.path.dirname(to)) == "built":
                self.assertIn(os.stat(path).st_ino, self.flushed)
                self.assertTrue(stage_run.run.BUILT_FILE.fullmatch(os.path.basename(to)) and ".tmp" in path)
                seen.append(to)
            real(path, to)
        with mock.patch.object(importer, "_rename", rename):
            self.ends("ready")
        self.assertEqual(len(seen), 3)


class Clearing(Command):
    def test_the_pictures_stay_while_a_stage_is_missing(self):
        self.older = self.put_set(stages=("frozen_peaks", "aquarium"))
        self.ends("ready")
        self.assertEqual((self.left(), len(self.stored())), ({*IN_LINE, "pictures"}, 11))
        self.ends("current")
        self.nothing_was_done()
        self.assertEqual(len(self.stored()), 11)

    def test_a_failure_to_remove_them_ends_nothing(self):
        real = os.remove

        def held(path, *more, **others):
            if os.path.join("stages_work", "pictures") in path:
                raise PermissionError(13, "in use", path)
            real(path, *more, **others)
        with mock.patch.object(os, "remove", held):
            self.ends("ready")
        self.in_line(self.older, *ALL)
        self.assertEqual(len(self.stored()), 16)
        self.ends("current")
        self.nothing_was_done()
        self.assertEqual(self.left(), IN_LINE)

    def test_what_is_not_ours_stays(self):
        for name in ("mine.txt", "0" * 32 + ".png/x", "0" * 31 + ".png"):
            write(b"x", self.ud, "stages_work/pictures", name)
        self.ends("ready")
        self.assertEqual(self.stored(), {"stages_work/pictures/" + name for name in
                                         ("mine.txt", "0" * 32 + ".png", "0" * 32 + ".png/x", "0" * 31 + ".png")})

    def test_the_newest_five_reports_stay(self):
        others = ["doa2u-stages-20260101-000000.json", "doa2u-upscale-20260101-000000.log", "doa2u-upscale-x.json", "xdoa2u-upscale-20260101-000000.json"]
        ours = ["doa2u-upscale-202601%02d-000000%s.json" % (n, "-1" * (n % 2)) for n in range(1, 9)]
        for n, name in enumerate([*others, *reversed(ours)]):          # by their time, not their name
            write(b"x", self.ud, "stages_work", name)
            os.utime(os.path.join(self.ud, "stages_work", name), (10 ** 9 + n,) * 2)
        self.ends("ready")
        self.assertEqual(self.left() - IN_LINE, {*others, *ours[:4]})
        self.assertTrue(self.report())
        os.utime(os.path.join(self.ud, *REPORT.split("/")), (10 ** 9,) * 2)
        with mock.patch.object(self, "no_report", lambda: None):       # a refused run too; its own report is there whatever the clock says
            shutil.rmtree(os.path.join(self.ud, "stages"))
            shutil.rmtree(os.path.join(self.ud, "stages_work", "doa2u.new"))
            self.refuses("missing-file", "there is no finished set of stages")
        self.assertEqual(self.left() - {"doa2u.ready"}, {*others, *ours[:4], REPORT.split("/")[1][:-5] + "-1.json"})
        self.assertFalse(os.path.exists(os.path.join(self.ud, *REPORT.split("/"))))

    def test_a_report_in_use(self):
        for n in range(1, 9):
            write(b"x", self.ud, "stages_work", "doa2u-upscale-2026010%d-000000.json" % n)
        real = os.remove

        def held(path, *more, **others):
            if path.endswith("-000000.json"):
                raise PermissionError(13, "in use", path)
            real(path, *more, **others)
        with mock.patch.object(os, "remove", held):
            self.ends("ready")


class SpaceForTheSet(Command):
    def free(self, megabytes):
        return mock.patch.object(upscale.shutil, "disk_usage", lambda path: mock.Mock(free=int(megabytes * 10 ** 6)))

    def test_it_is_looked_for_before_anything_is_done(self):
        """Also with all pictures there; else each start of the game would build the stages again for nothing."""
        self.fill_store()
        for upscaled, stages, built in ((), 3, 0), ((), 3, 1), ((), 3, 5), (("aquarium",), 2, 0):
            older = self.put_set(upscaled=upscaled)
            shutil.rmtree(os.path.join(self.ud, "stages_work", "built"), ignore_errors=True)
            for name in ("mine", "0" * 32 + ".tmp5", *(str(n) * 32 for n in range(built))):         # those need no room twice
                write(b"x", self.ud, "stages_work/built", name)
            files = stages + max(0, stages - built)             # each new one is kept, and then written into the set
            needed = -(-(sum(map(len, older.values())) + files * convert.LARGEST_STAGE) // 10 ** 6)
            with self.subTest(stages, built=built), self.free(needed - 1):
                self.refuses("no-space", "the upscaled stages need %d MB, %d MB are free" % (needed, needed - 1))
                self.nothing_was_done()
        with self.free(needed):
            self.ends("ready")

    def test_it_must_hold_the_pictures_and_the_set(self):
        """Else the pictures are made, for minutes, and the set then has no room."""
        areas = [one.width * one.height for sent in self.sent.values() for one in sent.values()]
        needed = sum(map(len, self.older.values())) + 6 * convert.LARGEST_STAGE
        needed += sum(areas) * upscale.FINISHED_BYTES + min(sum(areas), upscale.BATCH_POINTS) * upscale.WORK_BYTES
        needed = -(-needed // 10 ** 6)
        with self.free(needed - 1):
            self.refuses("no-space", "the upscaled pictures and stages need %d MB, %d MB are free" % (needed, needed - 1))
            self.assertEqual((self.starts(), self.built), ([], []))
        with self.free(needed):
            self.ends("ready")

    def test_a_disk_that_is_full_while_the_set_is_written(self):
        """What was in place stays, the pictures too."""
        for put in (lambda: None, lambda: self.put_waiting(sounds=b"waits")):
            put()
            before, real = self.next_start(), stage_run.run._write_file

            def full(path, data):
                if path.endswith("frozen_peaks" + stage_run.UPSCALED):
                    raise OSError(28, "No space left on device")
                real(path, data)
            with mock.patch.object(stage_run.run, "_write_file", full):
                self.refuses("no-space", "the disk is full")
            self.assertEqual((self.next_start(), len(self.stored())), (before, 16))
            self.assertNotIn("doa2u-upscale-failed.json", self.left())
        self.ends("ready")
        self.assertEqual(self.built, [], "they are kept")
        self.assertEqual(self.left(), {*IN_LINE, "doa2u.finished", "doa2u.finished.ready"})


class LittleMemory(Command):
    def test_pictures_are_let_go_as_soon_as_they_were_used(self):
        """All of them opened would be some 500 MB, those of the largest stage some 400."""
        mock.patch.stopall()                    # use_pictures of the class above holds them
        super().setUp()
        self.patch(upscale._Run, "use_pictures", REAL_USE_PICTURES)
        stages = []

        def build(stage, files, pictures=None, log=None):
            gc.collect()
            self.assertEqual([one() for one in stages if one() is not None], [])
            stages.append(weakref.ref(pictures))
            for name in pictures:
                one = pictures[name]
                one.load()
                one = weakref.ref(one)
                gc.collect()
                self.assertIsNone(one())
            return self.build(stage, files, pictures, log)
        self.patch(convert, "build_stage", build)
        self.ends("ready")
        self.assertEqual(len(stages), 3)

    def test_nothing_else_holds_the_pictures(self):
        """Neither those that were sent nor the finished ones, while the stages are built."""
        mock.patch.stopall()
        super().setUp()
        self.patch(upscale._Run, "use_pictures", REAL_USE_PICTURES)
        held, real = [], upscale.upscale_pictures

        def pictures(stage, files, log=None):
            sent = {name: one.copy() for name, one in self.sent[stage].items()}
            held.extend(map(weakref.ref, sent.values()))
            return sent

        def upscaled(*arguments, **more):
            made = real(*arguments, **more)
            held.append(weakref.ref(made.done))
            return made

        def build(*arguments, **more):
            gc.collect()
            self.assertEqual((len(held), [one() for one in held if one() is not None]), (17, []))
            return self.build(*arguments, **more)
        self.patch(convert, "pictures_to_upscale", pictures)
        self.patch(upscale, "upscale_pictures", upscaled)
        self.patch(convert, "build_stage", build)
        self.ends("ready")

    def test_numpy_gets_no_threads(self):
        """Its buffers for them are some 500 MB on a PC with 16. numpy looks at that when it is loaded."""
        code = ("import os, sys\n"
                "class Look:\n"
                "    def find_spec(self, name, *more):\n"
                "        if name == 'numpy':\n"
                "            print('threads', os.environ.get('OPENBLAS_NUM_THREADS'))\n"
                "sys.meta_path.insert(0, Look())\n"
                "from doa2u_importer import cli\n"
                "sys.exit(cli.main(sys.argv[1:]))\n")
        nowhere = os.path.join(self.root, "nowhere")
        for before in ({}, {"OPENBLAS_NUM_THREADS": "8"}):
            environment = {name: value for name, value in os.environ.items() if name != "OPENBLAS_NUM_THREADS"}
            run = subprocess.run([sys.executable, "-B", "-c", code, "upscale", "--user-data", nowhere, "--game", nowhere, "--tool", FAKE],
                                 cwd=stage_run.TOOLS, env={**environment, **before}, stdout=subprocess.PIPE, stderr=subprocess.PIPE,
                                 creationflags=getattr(subprocess, "CREATE_NO_WINDOW", 0))
            self.assertEqual((run.returncode, run.stdout.split()), (1, [b"threads", b"1"]), run.stderr)

    def test_packing_takes_one_thread(self):
        threads = []
        real = pack.ThreadPoolExecutor
        with mock.patch.object(pack, "ThreadPoolExecutor", lambda n: (threads.append(n), real(n))[1]):
            self.sent["01_frozen_peaks"]["tex_000_rgb"] = picture(5555)     # nothing that was packed before
            self.sent["02_new_zack_island_bc"]["tex_000_rgb"] = picture(5556)
            self.ends("ready")
        self.assertEqual(set(threads), {1})


class EachStep(Command):
    """A run that fails or is killed at each file it writes, each rename and each removal, with all pictures in the store."""
    steps, each_step, broken = stage_run.OneWaits.steps, stage_run.OneWaits.each_step, staticmethod(stage_run.OneWaits.broken)
    PLACES = {"installed": (), "waits": ("new",), "set aside by the game": ("finished",), "both": ("finished", "new")}

    def without_ours(self):
        return None

    def put(self, place):
        for folder in ("stages_old", "stages_work/doa2u.new", "stages_work/doa2u.finished", "stages_work/doa2u.part"):
            shutil.rmtree(os.path.join(self.ud, *folder.split("/")), ignore_errors=True)
        for name in self.left() - {"pictures"}:
            path = os.path.join(self.ud, "stages_work", name)
            shutil.rmtree(path) if os.path.isdir(path) else os.remove(path)
        self.no_report()
        self.fill_store()
        self.newest = self.older
        for one in self.PLACES[place]:
            self.newest = self.put_waiting(set_aside=one == "finished", sounds=one.encode())
        waiting = self.next_start()
        self.assertEqual(waiting, self.newest if self.PLACES[place] else None)
        self.installed_before = tree(os.path.join(self.ud, "stages"))
        return waiting

    def whole(self, waiting):
        """The next start takes the set of before or the new one, and the next run finishes what is left."""
        found = self.next_start()
        if found != waiting:
            self.in_line(self.newest, *ALL)
            self.assertEqual(found, self.new_set()[1])
        self.assertEqual(tree(os.path.join(self.ud, "stages")), self.installed_before)
        self.ends("current" if found != waiting else "ready")
        self.assertEqual(self.starts(), [])
        self.in_line(self.newest, *ALL)
        self.assertLessEqual(self.left(), {*IN_LINE, "doa2u.finished", "doa2u.finished.ready"})
        self.assertEqual(tree(os.path.join(self.ud, "stages")), self.installed_before)

    def test_killed_at_any_step(self):
        def failure(number, path, *arguments):
            if number == 0:
                with contextlib.suppress(OSError):
                    self.broken(path, *arguments)               # a file is half written
                raise stage_run.Killed()

        def after(waiting, before, code):
            self.assertIsNone(code)
            self.whole(waiting)
        for place in self.PLACES:
            self.each_step(place, failure, after)

    def test_a_failure_at_any_step(self):
        def failure(number, path, *arguments):
            if number == 0:
                self.broken(path, *arguments)

        def after(waiting, before, code):
            if code:
                self.assertEqual(self.next_start(), waiting)
            self.whole(waiting)
        for place in ("installed", "both"):
            self.each_step(place, failure, after)


class WholeStages(Command):
    """The made-up stages themselves, with all their pictures."""

    def test_one_run_from_an_empty_store_gives_the_stages(self):
        """The old converter needed two for Frozen Peaks."""
        self.patch(convert, "build_stage", stage_run.REAL_BUILD)
        self.sent = {stage: REAL_PICTURES(stage, self.source()) for stage in convert.STAGES}
        self.ends("ready")
        files = self.new_set()[1]
        for name, stage in stage_run.STAGES.items():
            self.assertEqual(sorted(self.finished[stage]), sorted(self.sent[stage]))
            pictures = {key: four_times(one) for key, one in self.sent[stage].items()}
            right = stage_run.REAL_BUILD(stage, self.source(), pictures)[0]
            self.assertTrue(pack.unpack(files[name + stage_run.UPSCALED]) == right, stage)
            self.assertFalse(right == self.right[name]["stage.tp"], stage)


if made_up.HAS_NUMPY:
    REAL_PICTURES, REAL_USE_PICTURES = convert.pictures_to_upscale, upscale._Run.use_pictures


@needs_numpy
class WithTheGames(made_up.WithTheGames):
    def test_pictures_that_we_drew_for_new_zack_island_are_not_sent(self):
        made = convert._new_zack_island(self.sources, True, lambda _: None)
        ours = range(len(made.textures) - 3, len(made.textures))
        sent = convert.pictures_to_upscale(convert.STAGES[1], self.sources)
        self.assertEqual([name for name in sent if int(name.split("_")[1]) in ours], [])
        self.assertTrue({mesh[3]["tex0"] for mesh in made.meshes} & set(ours), "they are in use, so this says something")

    @staticmethod
    def files(*folder):
        return {name: read(*folder, name) for name in os.listdir(os.path.join(*folder))}

    def test_the_finished_pictures_give_the_set(self):
        """With the finished pictures of DOA2U_STAGES_REFERENCE no upscaler is started. A few minutes."""
        reference = made_up.folder_of("DOA2U_STAGES_REFERENCE")
        with tempfile.TemporaryDirectory(suffix=" " + "".join(map(chr, (0x30B2, 0x30FC, 0x30E0)))) as ud:
            work, lines = os.path.join(ud, "stages_work"), []
            with contextlib.redirect_stdout(io.StringIO()), contextlib.redirect_stderr(io.StringIO()):
                stage_run.run.run_stages(ud, game_dir=os.environ["DOA4_TEST_FOLDER"], doa2u_dir=os.environ["DOA2U_TEST_FOLDER"])
                before = self.files(work, "doa2u.new")
                for stage in convert.STAGES:
                    for name, sent in convert.pictures_to_upscale(stage, self.sources).items():
                        write(read(reference, stage, "pictures", name + ".png"), work, "pictures", upscale.key_of(sent) + ".png")
                upscale.run_upscale(ud, game_dir=os.environ["DOA4_TEST_FOLDER"], tool="no upscaler", progress=lines.append)
            self.assertTrue(lines[-1].startswith("@result ready "), lines[-1])
            after = self.files(work, "doa2u.new")
            for name, stage in stage_run.STAGES.items():
                got = pack.unpack(after.pop(name + stage_run.UPSCALED))
                self.assertTrue(got == read(reference, stage, "upscaled", "stage.tp"), stage)
            listed = after.pop("manifest.txt").splitlines()
            self.assertEqual([line for line in before.pop("manifest.txt").splitlines() if line not in listed], [])
            self.assertEqual(sorted(after), sorted(before))
            self.assertEqual([name for name in after if after[name] != before[name]], [])
            self.assertFalse(os.path.exists(os.path.join(work, "pictures")))


if __name__ == "__main__":
    unittest.main()
