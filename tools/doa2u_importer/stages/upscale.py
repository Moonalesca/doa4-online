"""The command `upscale`: has the pictures of the three stages made four times as wide and high, checks them, and adds the stages'
upscaled textures to the finished set.

    python -m doa2u_importer upscale --user-data D --game G --tool <realesrgan-ncnn-vulkan> [--from-game] [--progress]

The pictures come from the DOA2U files that the command `stages` kept (kept.py) and from DOA4's stg.afs in --game. --tool is the program
of the upscaler package; its model lies beside it in models/.

  <ud>/stages_work/pictures/<key>.png   the finished pictures. The key is made from the picture that was sent, the model, the program's
                                        version and the tile size (key_of), so a picture of something else never counts
  <ud>/stages_work/built/<key>          the packed upscaled textures of a stage that is built, until they are in the set (built_key, sealed)
  <ud>/stages_work/upscale/             the work folder of one start of the upscaler: in/ and out/, with the keys as names. The next run
                                        takes the right answers that a killed one left there; then it goes, and at the end again
  <ud>/stages_work/doa2u.lock           the lock of the command `stages`
  <ud>/stages_work/doa2u-upscale-<stamp>.json   the report; the newest five stay. (The game removes its own .log files beside them)
  <ud>/stages_work/doa2u-upscale-failed.json    the stages that this importer could not make, so that no later run works on them for
                                        nothing: {"importer": importer_id(), "stages": {name: [fingerprint in the set, reason]}}. It
                                        holds until the next `stages`, for another importer or for another stage in the set

The set. The newest whole one is taken, by the names and rules of run.py: the one that waits for the game's next start, else the
installed one. When only damaged ones are there the run is refused: the game uses what is whole of such a set, and a new one without the
damaged stage would take the rest of that away. The new set is the one that was read, the same bytes in every file, and
<stage>.stage_hd.tp.pak for each stage that has none yet, or a damaged one. It is written and put in line once, with all stages, as
`stages` does it, so a run that is killed leaves what was there. A stage gets the file only when it is the one that this importer makes:
its three files are those of data/expected_stages.json, and what is built from the pictures has the fingerprint that the set names. The
others stay as they are, and the report says why (`failed`). When the sets have changed by the time the new one is written, the run is refused (`locked`).
When all three stages have the file, pictures/ and upscale/ go: the next `stages` takes the files over (run.py). built/ goes with each set.

The run can be killed at any moment. An answer is checked in the work folder and then renamed into pictures/, so only the picture that the
upscaler was at is made again. Pictures from there are checked like new ones, since a PC that loses its power can leave broken files.
The game ends the run at each fight, and building the three stages takes more than a minute: each one that is built is kept in built/.

A picture whose answer is missing or wrong twice stays original. When the upscaler fails, the pictures of that start that are not
finished are tried one by one, after all others: a failure at one picture alone counts as a wrong answer of it. The run is refused
(codes in __init__.py) when more than a tenth of all stay original, when there is no graphics chip for the upscaler (no-gpu), when three
starts in a row fail without one good picture, the last of them with one picture that was made before or is a small one
(upscaler-failed), and when the disk is too full. What was finished stays for the next run. It is also refused when there is no set at
all (missing-file), when there is no whole one and when no stage can get its file (game-files): these need another import. When it is only
the disk that keeps every stage from it, the code is `failed`.

Lines with --progress: `@phase pictures`, `@progress <finished pictures> <all>` after each start of the upscaler, `@phase set` and
further `@progress` lines that go on from there, with more in all, then with exit 0 `@result ready <report>`, or at once
`@result current <report>` when every stage has the file already; or `@refused <code> <text>` and `@result failed -` with exit 1.
--from-game changes nothing, as for `stages`.
"""
import collections.abc
import contextlib
import hashlib
import io
import json
import os
import re
import shutil
import stat
import subprocess
import tempfile
import time
from typing import NamedTuple

import numpy as np
from PIL import Image

from .. import DATA_DIR, ImportRefused, importer, reuse
from . import (FAILED, GAME_FILES, LOCKED, MISSING_FILE, NO_GPU, NO_SPACE, TOO_MANY_BAD, UPSCALER_FAILED, StagesRefused, convert, kept,
               motion, pack, run)

MODEL, SCALE = "realesrgan-x4plus", 4
VERSION = "v0.2.5.0-20220424"           # the release that tools/doa2u_upscaler_asset.py packs
TILE = 200                              # the same on every chip, so that the results differ as little as possible

# One start of the upscaler ends at so many pictures, or points of the originals, whichever comes first.
BATCH, BATCH_POINTS = 8, 350000
LONGEST_START = 1800                    # seconds; a program that hangs is stopped then

# The limits of the picture check (fault). They were measured on all pictures of the three stages as an RTX 5070 made them, and lie about
# a third above the worst right answer; no other chip was measured. Every black answer is over one of them, and a one-coloured one when
# the original has a contrast over 5.4 levels. A shifted, mirrored or recoloured answer is found for many pictures, not for all: the
# check is there for what a chip or a driver does wrong.
LIKENESS, COLOUR = 0.35, 35
NOT_MADE = "was not made"
BLOCK = 4                               # points of the original that are compared as one, in each direction: fine grain may differ
STEADY = 10                             # levels added to the contrast, so that a faint picture is not measured by its grain

# Bytes for a point of the original: the largest finished picture of the three stages, and one with its copy in the work folder.
FINISHED_BYTES, WORK_BYTES = 37, 40

NO_WINDOW = getattr(subprocess, "CREATE_NO_WINDOW", 0)
BELOW_NORMAL = getattr(subprocess, "BELOW_NORMAL_PRIORITY_CLASS", 0)
NO_MESSAGE_BOXES = 1 | 2                # SEM_FAILCRITICALERRORS, SEM_NOGPFAULTERRORBOX
LIBRARY_MISSING = 0xC0000135            # Windows found no vulkan-1.dll; the upscaler brings its other library itself
# Linux; the upscaler ends with 127 then. Only this text means that the library is not there: with any other the next start may work.
NO_LIBRARY = re.compile(r"error while loading shared libraries: ([^\s:]+): cannot open shared object file: No such file or directory")
LONGEST_PATH = 259                      # letters: what a program for Windows can open
LINK = "doa2u-upscaler-"                # the junctions in the temporary folder (_plain_name)
LAST_CHUNK = bytes(4) + b"IEND" + bytes([0xAE, 0x42, 0x60, 0x82])       # the end of every PNG file
CHIP = re.compile(r"^\[\d+ (.*)\]  queueC=", re.M)
REPORT_FILE = re.compile(r"doa2u-upscale-\d{8}-\d{6}(-\d+)?\.json")
KEPT_REPORTS = 5


class Finished(collections.abc.Mapping):
    """{name: Image} of finished pictures, which are held as the bytes of their files: each look opens the picture anew, so that a
    whole stage's are never unpacked at once. files: {name: bytes}."""

    def __init__(self, files):
        self.files = files

    def __getitem__(self, name):
        return Image.open(io.BytesIO(self.files[name]))

    def __contains__(self, name):           # the one of Mapping opens the picture
        return name in self.files

    def __iter__(self):
        return iter(self.files)

    def __len__(self):
        return len(self.files)


class UpscaleReport(NamedTuple):
    """What upscale_pictures gives. done: the pictures by their names, no file is open. kept_original: the names that stay original. gpu:
    the graphics chips that the upscaler listed, "" when it was not started. keys: of all the pictures, for remove_unused."""
    done: Finished
    kept_original: list
    gpu: str
    made: int
    from_store: int
    keys: set


# ---- one picture ----


def key_of(picture, tile=TILE):
    """The name of the finished picture in the store. 32 letters, because Windows limits the length of a whole path."""
    head = "%d %d\n%s\n%s\n%d\n" % (*picture.size, MODEL, VERSION, tile)
    return hashlib.sha256(head.encode("ascii") + picture.convert("RGB").tobytes()).hexdigest()[:32]


def _blocks(picture):
    points = np.asarray(picture, dtype=np.float32)
    h, w = points.shape[:2]
    n = min(BLOCK, h, w)
    return points[:h // n * n, :w // n * n].reshape(h // n, n, w // n, n, 3).mean((1, 3))


def fault(picture, data):
    """What is wrong with a finished picture, or None. data: the bytes of its file.

    The file must be whole: Pillow gives the points of a file with a damaged end without a word, so its checksums are looked at first.
    Shrunk back it must look like the original. The upscaler makes some pictures lighter or darker as a whole and takes grain away,
    so two things are measured on blocks of points: how far the three mean colours are off, and how far the rest is off against the
    original's contrast. An original of nearly one colour has only the first."""
    try:
        with Image.open(io.BytesIO(data), formats=("PNG",)) as answer:
            answer.verify()             # not the last chunk, nor what follows it
        if data.find(LAST_CHUNK) != len(data) - len(LAST_CHUNK):
            return "is not whole"
        with Image.open(io.BytesIO(data), formats=("PNG",)) as answer:
            size = picture.width * SCALE, picture.height * SCALE
            if answer.size != size:
                return "is %d x %d, not %d x %d" % (*answer.size, *size)
            small = answer.convert("RGB").resize(picture.size, Image.Resampling.BOX)
    except MemoryError:
        raise
    except Exception as e:              # Pillow's readers raise several kinds; all of them mean a broken file here
        return "cannot be read (%s)" % importer._one_line(e)
    before, after = _blocks(picture.convert("RGB")), _blocks(small)
    colour = (after - before).mean((0, 1))
    difference = float(np.sqrt(((after - before - colour) ** 2).mean()))
    contrast = float(np.sqrt(((before - before.mean((0, 1))) ** 2).mean()))
    likeness, colour = difference / (contrast + STEADY), float(np.abs(colour).max())
    if likeness > LIKENESS or colour > COLOUR:
        return "does not look like the original (%.2f of %.2f, colour %.0f of %d)" % (likeness, LIKENESS, colour, COLOUR)
    return None


def _patiently(action, path):
    """action(path) for one of our files. Another program can hold it for a moment, for example a virus scanner; when that lasts, the run
    is refused. That says nothing about the picture, so nobody may take the file for a wrong one."""
    for attempt in range(reuse.RENAME_TRIES):
        try:
            return action(path)
        except PermissionError as e:
            if not os.path.isfile(path):        # Windows gives this error for a folder too
                raise
            if os.name != "nt" or attempt == reuse.RENAME_TRIES - 1:
                raise StagesRefused(LOCKED, "%s is in use" % path) from e
            time.sleep(reuse.RENAME_WAIT)


# ---- the program ----


def program(tool):
    """The start of the command line (a test puts another program there). The upscaler runs in the work folder: its own must stay free,
    since Windows cannot replace a folder that a program runs in."""
    return [os.path.abspath(tool)]


def error_mode(new=None):
    """Windows' setting for message boxes of this process, which the programs it starts take over; sets it when `new` is given."""
    import ctypes
    kernel = ctypes.WinDLL("kernel32")
    return kernel.GetErrorMode() if new is None else kernel.SetErrorMode(new)


@contextlib.contextmanager
def _no_message_boxes():
    """A program that lacks a library ends with a code then. Without this Windows shows a box and waits for a click."""
    if os.name != "nt":
        yield
        return
    before = error_mode()
    error_mode(before | NO_MESSAGE_BOXES)
    try:
        yield
    finally:
        error_mode(before)


def _short_name(path):
    """The path in Windows' old 8.3 form, or as it is when the drive has no such names."""
    import ctypes
    found = ctypes.create_unicode_buffer(1024)
    return found.value if 0 < ctypes.WinDLL("kernel32").GetShortPathNameW(ctypes.c_wchar_p(path), found, 1024) < 1024 else path


def _plain(path):
    """Whether every letter of the path is in the PC's ANSI code page."""
    try:
        path.encode("mbcs", "strict")
        return True
    except UnicodeEncodeError:
        return False


def _is_junction(path):
    try:
        return os.lstat(path).st_reparse_tag == stat.IO_REPARSE_TAG_MOUNT_POINT
    except OSError:
        return False


def _remove_junction(path):
    """Removes a junction and nothing of what it leads to. Anything else at this path stays."""
    if _is_junction(path):
        with contextlib.suppress(OSError):      # the next run removes it
            os.rmdir(path)


def _remove_old_junctions(folder):
    """Those that killed runs left. Only the ones that lead to this folder: another copy of the game may be using its own."""
    def real(path):
        return os.path.normcase(os.path.realpath(path))
    temporary = tempfile.gettempdir()
    for name in os.listdir(temporary):
        path = os.path.join(temporary, name)
        if name.startswith(LINK) and _is_junction(path) and real(path) == real(folder):
            _remove_junction(path)


def _make_junction(folder):
    """A junction to the folder with a name of its own in the temporary folder, or None."""
    import _winapi
    for parent in (tempfile.gettempdir(), _short_name(tempfile.gettempdir())):
        if _plain(parent):
            path = os.path.join(parent, LINK + os.urandom(8).hex())
            with contextlib.suppress(OSError):
                _winapi.CreateJunction(folder, path)
            if os.path.isdir(os.path.join(path, "out")):
                return path
            with contextlib.suppress(OSError):      # the junction, or the empty folder that Windows leaves where it can make none
                os.rmdir(path)
    return None


@contextlib.contextmanager
def _plain_name(folder):
    """The folder by a name that the upscaler can work with. On Windows it dies when it writes a picture and the whole path of the output
    has a letter outside the PC's ANSI code page, for example a Japanese user data folder on an English Windows. Then it gets the short
    name, and on a drive without short names a junction in the temporary folder, which is removed after the start."""
    if os.name != "nt" or _plain(folder):
        yield folder
        return
    short = _short_name(folder)
    if _plain(short):
        yield short
        return
    junction = _make_junction(folder)
    if junction is None:
        raise StagesRefused(UPSCALER_FAILED, "the upscaler cannot work in a folder with these letters: %s" % folder)
    try:
        yield junction
    finally:
        _remove_junction(junction)


def _start(command, folder):
    """(exit code, what it said) of a program that runs to its end in the folder. The code is None when it cannot be started or hangs.
    It gets no session or job of its own: the game ends the importer with all that it started."""
    try:
        with _no_message_boxes():
            process = subprocess.Popen(command, cwd=folder, stdin=subprocess.DEVNULL, stdout=subprocess.PIPE, stderr=subprocess.STDOUT,
                                       creationflags=NO_WINDOW | BELOW_NORMAL)
    except OSError as e:
        return None, "it could not be started: %s" % e
    with process:
        try:
            if os.name != "nt":
                with contextlib.suppress(OSError):
                    os.setpriority(os.PRIO_PROCESS, process.pid, os.getpriority(os.PRIO_PROCESS, 0) + 10)
            said = process.communicate(timeout=LONGEST_START)[0]
        except subprocess.TimeoutExpired:
            process.kill()
            return None, "it was stopped after %d seconds" % LONGEST_START
        except BaseException:
            process.kill()
            raise
    return process.returncode, said.decode("utf-8", "replace")


# ---- all pictures ----


class _Upscaling:
    def __init__(self, pictures, tool, work, tile, batch, progress, log, reserve):
        self.reserve = reserve
        self.tool, self.work, self.tile, self.batch = tool, work, tile, batch
        self.progress, self.log = progress or (lambda done, total: None), log or (lambda line: None)
        self.store, self.room = os.path.join(work, "pictures"), os.path.join(work, "upscale")
        self.names, self.sent = {}, {}          # by key: the names of a picture, and the picture
        for name, picture in pictures.items():
            key = key_of(picture, tile)
            self.names.setdefault(key, []).append(name)
            self.sent[key] = picture.convert("RGB")
        self.order, self.total = list(pictures), len(pictures)
        self.finished = {}                      # by key: the bytes of the file
        self.waiting = collections.deque()      # the keys still to be made
        self.alone = collections.deque()        # those that are tried one by one, after the others, since the upscaler failed at a batch
        self.wrong = collections.Counter()      # by key: wrong or missing answers
        self.original, self.gpu = [], ""
        self.failed_starts, self.failure = 0, ""                # in a row, without a good picture; the last one

    def path(self, key):
        return os.path.join(self.store, key + ".png")

    def count(self, keys):
        return sum(len(self.names[key]) for key in keys)

    def area(self, key):
        return self.sent[key].width * self.sent[key].height

    def run(self):
        self.check_path()
        os.makedirs(self.store, exist_ok=True)
        for key in self.names:
            if not self.from_store(key) and not self.from_room(key):
                self.waiting.append(key)
        self.clear_room()
        if os.name == "nt":
            with contextlib.suppress(OSError):              # they are in nobody's way
                _remove_old_junctions(self.room)
        from_store = self.count(self.finished)
        self.progress(from_store, self.total)
        self.check_space()
        keep_room = False
        try:
            while self.waiting or self.alone or self.failed_starts == 2:
                self.one_start()
                self.progress(self.count(self.finished) + self.count(self.original), self.total)
        except StagesRefused as e:
            keep_room = e.code == LOCKED                    # good answers may lie there that could not be read
            raise
        finally:
            if not keep_room:
                with contextlib.suppress(StagesRefused, OSError):       # the next run clears it
                    self.clear_room()
        original = {name for key in self.original for name in self.names[key]}
        done = {name: data for key, data in self.finished.items() for name in self.names[key]}
        return UpscaleReport(Finished({name: done[name] for name in self.order if name in done}), [name for name in self.order if name in original],
                             self.gpu, self.count(self.finished) - from_store, from_store, set(self.names))

    def check_path(self):
        """The longest path of a run is that of an answer in the work folder. The upscaler and most programs cannot open a longer one."""
        longest = os.path.join(self.room, "out", "0" * 32 + ".png")
        if os.name == "nt" and len(longest) > LONGEST_PATH:
            raise StagesRefused(FAILED, "the path of this folder is %d letters too long for Windows; move the game to a folder with a "
                                        "shorter path: %s" % (len(longest) - LONGEST_PATH, self.work))

    def clear_room(self):
        try:
            reuse.remove_path(self.room)
        except PermissionError as e:
            raise StagesRefused(LOCKED, "%s is in use, perhaps by the upscaler of a run that was ended; try again in a few minutes"
                                % self.room) from e

    def from_store(self, key):
        """Takes a finished picture from the store. One that could be read and is not right goes."""
        path = self.path(key)
        if not os.path.lexists(path):
            return False
        if not os.path.isfile(path):
            raise StagesRefused(FAILED, "%s is not a file; move it away and run again" % path)
        data = _patiently(kept.read_file, path)
        what = fault(self.sent[key], data)
        if what is None:
            self.finished[key] = data
            return True
        self.log("%s from an earlier run %s" % (self.names[key][0], what))
        with run._using(path):
            reuse.remove_path(path)
        return False

    def from_room(self, key):
        """Takes an answer that a killed run did not come to."""
        what = self.take(key)
        if what not in (None, NOT_MADE):
            self.log("%s from a run that was ended %s" % (self.names[key][0], what))
        return what is None

    def check_space(self):
        """Refuses when the disk has no room for the finished pictures of those that are left, for one batch and for the reserve."""
        points = [self.area(key) for key in (*self.waiting, *self.alone)]
        if not points:
            return
        needed = sum(points) * FINISHED_BYTES + min(sum(points), max(BATCH_POINTS, *points)) * WORK_BYTES + self.reserve
        free = shutil.disk_usage(self.work).free
        if free < needed:
            raise StagesRefused(NO_SPACE, "the upscaled pictures %sneed %d MB, %d MB are free"
                                % ("and stages " * bool(self.reserve), -(-needed // 10 ** 6), free // 10 ** 6))

    def next_batch(self):
        """The keys of the next start."""
        if self.failed_starts == 2:
            return [self.one_that_should_work()]
        if not self.waiting:
            return [self.alone.popleft()]
        found, points = [], 0
        while self.waiting and len(found) < self.batch:
            points += self.area(self.waiting[0])
            if found and points > BATCH_POINTS:
                break
            found.append(self.waiting.popleft())
        return found

    def one_that_should_work(self):
        """Two starts failed: is it the pictures or the upscaler? A picture that was made before tells, or else a small one that had no
        start alone yet."""
        if self.finished:
            return min(self.finished, key=self.area)
        left = self.waiting or self.alone
        if not left:
            raise StagesRefused(UPSCALER_FAILED, self.failure)
        key = min(left, key=self.area)
        left.remove(key)
        return key

    def one_start(self):
        """One start of the upscaler. Pictures with a wrong answer come back to the front, so that a chip that makes only wrong pictures is
        found after a few starts. When the upscaler fails, the rest of its pictures is tried one by one at the end.

        That ends: a picture is in one batch that fails at most, and then has its two tries alone; one start more for two that failed."""
        batch = self.next_batch()
        self.clear_room()
        os.makedirs(os.path.join(self.room, "in"))
        os.mkdir(os.path.join(self.room, "out"))
        for key in batch:
            self.sent[key].save(os.path.join(self.room, "in", key + ".png"))
        with _plain_name(self.room) as folder:
            code, said = _start([*program(self.tool), "-i", "in", "-o", "out", "-n", MODEL, "-s", str(SCALE), "-t", str(self.tile)], folder)
        self.name_chips(said)
        faults = {key: self.take(key) for key in batch}
        any_good = None in faults.values()
        if code != 0:
            self.look_at_failure(code, said, any_good)
        if code == 0 or any_good:
            self.failed_starts = 0
        left = [key for key in batch if faults[key] and key not in self.finished]
        for key in left:
            if code == 0 or len(batch) == 1:            # what a failed start says of several pictures is worth little
                self.wrong[key] += 1
                self.log("%s %s%s" % (self.names[key][0], faults[key], "; it stays original" if self.wrong[key] == 2 else ""))
        self.original += [key for key in left if self.wrong[key] == 2]
        again = [key for key in left if self.wrong[key] < 2]
        if code == 0:
            self.waiting.extendleft(reversed(again))
        else:
            self.alone.extend(again)
        if left:
            self.clear_room()
            self.check_space()                  # a full disk gives wrong pictures too
        if self.failed_starts < 2 and self.count(self.original) * 10 > self.total:          # else the upscaler may be what is wrong
            raise StagesRefused(TOO_MANY_BAD, "%d of %d pictures came out wrong" % (self.count(self.original), self.total))

    def take(self, key):
        """Puts an answer from the work folder into the store, or says what is wrong with it."""
        path = os.path.join(self.room, "out", key + ".png")
        try:
            data = _patiently(kept.read_file, path)
        except OSError:
            return NOT_MADE
        what = fault(self.sent[key], data)
        if what is None and key not in self.finished:
            _patiently(run._flush, path)
            with run._using(path):
                importer._rename(path, self.path(key))
            self.finished[key] = data
        return what

    def name_chips(self, said):
        chips = ", ".join(dict.fromkeys(CHIP.findall(said)))
        if chips and chips != self.gpu:
            self.gpu = chips
            self.log("graphics chips: %s. The upscaler does not say which one it uses" % chips)

    def look_at_failure(self, code, said, any_good):
        last = [line for line in said.splitlines() if line.strip()][-3:]
        self.failure = "the upscaler did not run to its end"
        if code is not None:
            self.failure = "the upscaler ended with the code %d (0x%08x)" % (code, code & 0xFFFFFFFF)
        self.log("%s: %s" % (self.failure, " / ".join(last) or "it said nothing"))
        if any_good:
            return
        library = NO_LIBRARY.search(said)
        if "invalid gpu device" in said or code == LIBRARY_MISSING or (library and library[1].startswith("libvulkan.")):
            raise StagesRefused(NO_GPU, "the upscaler found no graphics chip with Vulkan")
        if library:
            raise StagesRefused(UPSCALER_FAILED, "the upscaler needs %s, and this system has none that fits" % library[1])
        self.failed_starts += 1
        if self.failed_starts == 3:
            raise StagesRefused(UPSCALER_FAILED, self.failure)


def upscale_pictures(pictures, tool, work, *, tile=TILE, batch=BATCH, progress=None, log=None, reserve=0):
    """Has the upscaler make the pictures that the store in the folder `work` (stages_work) does not have yet. pictures: {name: Image}. The
    caller holds the lock. progress(finished, all) after each start; log(line). reserve: the bytes that the caller needs on the disk
    afterwards. StagesRefused as the head of this file says."""
    return _Upscaling(pictures, tool, work, tile, batch, progress, log, reserve).run()


def remove_unused(work, keys, log):
    """Removes the finished pictures of other keys from the store. For the end of a run that knew all pictures."""
    store = os.path.join(work, "pictures")
    for name in os.listdir(store):
        found, path = run.PICTURE_FILE.fullmatch(name), os.path.join(store, name)
        if found and found[1] not in keys and os.path.isfile(path):
            try:
                os.remove(path)
            except OSError as e:        # the next run removes it
                log("%s could not be removed (%s)" % (name, e))


# ---- the command ----


def importer_id(folder=os.path.dirname(os.path.abspath(__file__))):
    """Another text for another importer: the SHA-256 of what makes the stages."""
    found = hashlib.sha256()
    for path in (*(os.path.join(folder, name) for name in sorted(os.listdir(folder)) if name.endswith(".py")),
                 os.path.join(DATA_DIR, run.EXPECTED)):
        found.update(hashlib.sha256(kept.read_file(path)).digest())
    return found.hexdigest()


def built_key(stage, fingerprint, sent, done):
    """The name in built/ of a stage's upscaled textures: another one for each thing they depend on. 32 letters, as in key_of. fingerprint:
    of the stage in the set; sent: {name: Image}, the pictures; done: the names of those that do not stay original."""
    pictures = [[name, key_of(sent[name]), name in done] for name in sorted(sent)]
    return hashlib.sha256(json.dumps([importer_id(), stage, fingerprint, pictures]).encode("ascii")).hexdigest()[:32]


def _seal(key, data):
    """Stands before the data in a file of built/."""
    return hashlib.sha256(key.encode("ascii") + data).digest()


class _Run(run._Run):
    REPORT = "doa2u-upscale-"

    def __init__(self, user_data, game, tool, from_game, progress, clock):
        super().__init__(user_data, game, None, True, from_game, None, progress, clock)
        self.tool = tool
        self.stages, self.found = {}, {}        # of the new set: {name: (stages_version, fingerprint)}, {file name: bytes}
        self.before = None                      # what sets_now gave before anything was read
        self.failures = {}                      # {name: [fingerprint, reason]}, as in NOT_UPSCALED
        self.disk_faults = set()                # the stages that a fault of the disk stopped
        self.report["inputs"] = {"user_data": self.ud, "game": game, "tool": tool, "from_game": from_game}

    def clear_restored(self):
        """Only `stages` makes such a folder, and clears it."""

    def steps(self):
        self.at("phase", "pictures")
        self.report["step"] = "looking at the set"
        self.clear_leftovers()
        self.before = self.sets_now()
        self.read_set()
        without = [name for name in self.stages if name + run.UPSCALED not in self.found]
        if not without:
            self.clear_pictures(self.found)
            self.clear_built()
            self.report.update(result="current", pictures={"all": 0, "made": 0, "from_store": 0, "kept_original": []})
            return
        stages = self.stages_to_make(without)
        reserve = self.check_space(len(stages))
        self.report["step"] = "reading the pictures"
        files = self.open_sources()
        sent = {}
        for stage in stages:
            try:
                sent[stage] = convert.pictures_to_upscale(stage, files, log=self.note)
            except Exception as e:
                self.give_up(run.NAMES[stage], e)
        if not sent:
            self.refuse_all()
        self.report["step"] = "upscaling"
        names = {(stage, name): "%s/%s" % (run.NAMES[stage], name) for stage, one in sent.items() for name in one}
        made = upscale_pictures({both: sent[stage][name] for (stage, name), both in names.items()}, self.tool, self.work,
                                progress=lambda done, total: self.at("progress", done, total), log=self.say, reserve=reserve)
        self.report.update(graphics_chips=made.gpu, pictures={"all": len(made.done) + len(made.kept_original), "made": made.made,
                                                              "from_store": made.from_store, "kept_original": made.kept_original})
        self.say("%d pictures made, %d there already, %d stay original" % (made.made, made.from_store, len(made.kept_original)))
        if len(sent) == len(run.NAMES):
            remove_unused(self.work, made.keys, self.note)
        finished = {stage: Finished({name: made.done.files[names[stage, name]] for name in one if names[stage, name] in made.done})
                    for stage, one in sent.items()}
        keys = {stage: built_key(run.NAMES[stage], self.stages[run.NAMES[stage]][1], one, set(finished[stage])) for stage, one in sent.items()}
        del made, sent                          # so that use_pictures has the only ones
        self.clear_built(set(keys.values()))
        self.use_pictures(files, finished, keys)

    # ---- the set ----

    def sets_now(self):
        """The manifests and markers of all sets, to see whether another program changed one."""
        found = []
        for path in (os.path.join(self.new, run.MANIFEST), self.ready, os.path.join(self.finished, run.MANIFEST), self.finished_ready,
                     os.path.join(self.installed, run.MANIFEST)):
            with run._using(path):
                found.append(kept.read_file(path) if os.path.isfile(path) else None)
        return found

    def read_set(self):
        """Reads the newest set with every stage whole, as the game does at its start. Refuses when there is none."""
        aside = self.finished if self.waiting != self.finished and run._is_ready(self.finished, self.finished_ready) else None
        refusal = None
        for folder in filter(None, (self.waiting, aside, self.installed)):
            try:
                names = run.read_manifest(self.read_older(folder, run.MANIFEST))[0]
            except ValueError:
                continue
            stages, damaged = {}, []
            for name in names:
                try:
                    stages[name] = self.older_stage(folder, name)
                except ValueError as e:
                    damaged.append("%s: %s" % (name, e))
            if stages and not damaged:
                break
            if damaged:
                refusal = refusal or StagesRefused(GAME_FILES, ", ".join(damaged))
        else:
            raise refusal or StagesRefused(MISSING_FILE, "there is no finished set of stages")
        self.say("the set in %s is used" % folder)
        for name, (version_and_fingerprint, files) in stages.items():
            self.stages[name] = version_and_fingerprint
            self.found.update(files)

    def stages_to_make(self, names):
        """Which of these can get their upscaled textures, by the converter's names. Refuses when none can."""
        self.failures = self.known_failures()
        for name in names:
            if not self.is_ours(name):
                self.leave(name, GAME_FILES, "%s is of another version" % name)
            elif name in self.failures:
                self.leave(name, GAME_FILES, self.failures[name][1])
        failed = [one["stage"] for one in self.report["failed"]]
        stages = [stage for stage, name in run.NAMES.items() if name in names and name not in failed]
        if not stages:
            self.refuse_all()
        return stages

    def is_ours(self, name):
        """Whether the stage of the set is the one that this importer makes."""
        expected = run.load_data(run.EXPECTED)["stages"].get(name)
        if expected is None:
            return False
        try:
            found = {file: pack.unpack(self.found["%s.%s.pak" % (name, file)]) for file in ("stage.tp", "stage_dat.bin")}
        except ValueError:                      # another program packed it
            return False
        found["motion.bin"] = self.found[name + ".motion.bin"]
        return (all(run._digest(data) == expected[file] for file, data in found.items())
                and self.fingerprint(found["stage_dat.bin"], found["motion.bin"]) == self.stages[name][1])

    @staticmethod
    def fingerprint(stage_dat, tables):
        return hashlib.sha256(stage_dat + tables).hexdigest()

    def check_space(self, count):
        """Refuses when the disk has no room for the new set and for the built stages that are kept until it is there, before anything is
        worked out for them; the bytes they need. Each new file may be as large as the game takes a stage: how large it is, is known only
        when it is there. A stage that an earlier run kept needs that room only once more."""
        names = os.listdir(self.built) if os.path.isdir(self.built) else ()
        before = min(count, sum(run.BUILT_FILE.fullmatch(name) is not None and "." not in name for name in names))
        needed = sum(map(len, self.found.values())) + (2 * count - before) * convert.LARGEST_STAGE
        free = shutil.disk_usage(self.work).free
        if free < needed:
            raise StagesRefused(NO_SPACE, "the upscaled stages need %d MB, %d MB are free" % (-(-needed // 10 ** 6), free // 10 ** 6))
        return needed

    def use_pictures(self, files, finished, keys):
        """Builds the stages with the finished pictures, writes the new set and puts it in line. files: the convert.StageSources;
        finished: {stage: Finished}, by the names that convert.build_stage takes, without the pictures that stay original. Each stage's go
        when it is built. keys: {stage: built_key}; a stage that an earlier run built is taken from there."""
        self.at("phase", "set")
        done, new = self.report["pictures"]["all"], []
        total = done + 2 * len(finished) + 1
        for stage in list(finished):
            name, pictures = run.NAMES[stage], finished.pop(stage)
            self.report["step"] = "making %s" % name
            try:
                data = self.built_before(keys[stage])
                if data is None:
                    data = self.build_upscaled(stage, files, pictures, done + 1, total)
                    self.keep_built(keys[stage], data)
                else:
                    self.say("the upscaled textures of %s are there from an earlier run" % name)
                self.found[name + run.UPSCALED] = data
                new.append(name)
            except Exception as e:
                self.give_up(name, e)
            done += 2
            self.at("progress", done, total)
        if not new:
            self.refuse_all()
        self.write_set(self.stages, self.found)
        self.clear_pictures(self.found)
        self.clear_built()
        self.report.update(result="ready", folder=self.new, stages={
            name: {"version": version, "fingerprint": fingerprint, "upscaled": name + run.UPSCALED in self.found, "made": name in new}
            for name, (version, fingerprint) in self.stages.items()})
        self.at("progress", total, total)

    def built_before(self, key):
        """The packed upscaled textures that an earlier run kept by this name, or None. A file that is not right goes."""
        path = os.path.join(self.built, key)
        if not os.path.lexists(path):
            return None
        try:
            found = kept.read_file(path)
            seal, data = found[:hashlib.sha256().digest_size], found[hashlib.sha256().digest_size:]
            if seal == _seal(key, data):
                return data
            self.say("a stage that an earlier run built is damaged; it is built again")
            os.remove(path)
        except OSError as e:
            self.note("%s could not be read or removed (%s)" % (path, e))
        return None

    def keep_built(self, key, data):
        """Keeps them for a run that comes after a killed one. A failure costs only that."""
        path = os.path.join(self.built, key)
        temp = path + ".tmp%d" % os.getpid()
        try:
            os.makedirs(self.built, exist_ok=True)
            run._write_file(temp, _seal(key, data) + data)
            importer._rename(temp, path)
        except OSError as e:
            self.note("a built stage could not be kept (%s)" % e)
            with contextlib.suppress(OSError):
                reuse.remove_path(temp)

    def build_upscaled(self, stage, files, pictures, done, total):
        """The packed stage.tp with these pictures. It may only stand beside the files of the set when it was built with the same floor and
        tables."""
        name = run.NAMES[stage]
        stage_tp, stage_dat = convert.build_stage(stage, files, pictures, log=self.note)
        self.at("progress", done, total)
        if self.fingerprint(stage_dat, motion.write_motion(name, files.tables())) != self.stages[name][1]:
            raise StagesRefused(FAILED, "%s came out different from the one of the set" % name)
        return pack.pack(stage_tp, 1)           # one thread: the player is in the menus of the game

    def put_in_line(self):
        if self.sets_now() != self.before:
            raise StagesRefused(LOCKED, "the stages were changed by another program")
        super().put_in_line()

    # ---- stages that stay without ----

    def leave(self, name, code, reason, **more):
        self.report["failed"].append({"stage": name, "code": code, "reason": reason, **more})
        self.say("%s gets no upscaled textures: %s" % (name, reason))

    def refuse_all(self):
        """No stage can get them. Another import may help, which is what the game says of `game-files`; not when it is the disk alone."""
        only_the_disk = self.disk_faults.issuperset(one["stage"] for one in self.report["failed"])
        raise StagesRefused(FAILED if only_the_disk else GAME_FILES, ", ".join(dict.fromkeys(one["reason"] for one in self.report["failed"])))

    def give_up(self, name, e):
        """For an `except`: raises what is about all stages. What is about this one is remembered, as it would come out the same at each
        start of the game; only a fault of the disk may be gone by then."""
        refusal = run._as_refusal(e)
        if refusal.code not in run.ONE_STAGE or refusal.text == run.NO_MEMORY:
            raise
        self.leave(name, refusal.code, refusal.text, **run._cause(e))
        if any(isinstance(x, OSError) for x in run._chain(e)):
            self.disk_faults.add(name)
            return
        self.failures[name] = [self.stages[name][1], refusal.text]
        path = os.path.join(self.work, run.NOT_UPSCALED)
        try:
            reuse.remove_path(path)
            importer._write_new(path, json.dumps({"importer": importer_id(), "stages": self.failures}).encode("ascii"))
        except (OSError, ImportRefused) as e:
            self.note("%s could not be written (%s)" % (run.NOT_UPSCALED, e))

    def known_failures(self):
        """Those of an earlier run that still hold."""
        try:
            data = json.loads(kept.read_file(os.path.join(self.work, run.NOT_UPSCALED)))
            if data["importer"] == importer_id():
                return {name: [fingerprint, reason] for name, (fingerprint, reason) in data["stages"].items()
                        if name in self.stages and self.stages[name][1] == fingerprint}
        except (OSError, ValueError, LookupError, TypeError, AttributeError):       # none, or a damaged one
            pass
        return {}

    # ---- after ----

    def write_report(self):
        path = super().write_report()
        try:
            others = [os.path.join(self.work, name) for name in os.listdir(self.work) if REPORT_FILE.fullmatch(name)]
            others = sorted((one for one in others if one != path), key=os.path.getmtime, reverse=True)
            for one in others[KEPT_REPORTS - 1:]:
                os.remove(one)
        except OSError as e:                    # the next run removes them
            importer.emit("old reports could not be removed: %s" % importer._one_line(e))
        return path


def run_upscale(user_data, *, game_dir, tool, from_game=False, progress=None, clock=None):
    """Runs the command and gives its report (also written to <ud>/stages_work/). StagesRefused for every refusal. progress and clock as in
    run.run_stages."""
    return _Run(user_data, game_dir, tool, from_game, progress, clock).run()
