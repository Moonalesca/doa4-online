"""The command `stages`: makes the three stages with DOA2U's own pictures from the player's files.

    python -m doa2u_importer stages --user-data D --game G (--doa2u F | --from-kept) [--from-game] [--progress]

--from-kept: without the disc, from the DOA2U files that an earlier run kept. DOA4's stg.afs is read from --game either way.

It leaves a finished set for the game's next start, by the names and rules of src/doa4_doa2u_import_swap.h:
  <ud>/stages_work/doa2u.new/       the set: manifest.txt and the files it names
  <ud>/stages_work/doa2u.ready      its marker, the SHA-1 of that manifest and a line feed. A set without it does not count
  <ud>/stages_work/doa2u.finished/, doa2u.finished.ready   an earlier finished set, moved there by the game or by this command.
                                    The next start takes it when there is no doa2u.new to take
  <ud>/stages_work/doa2u.part/, doa2u.part.ready   the new set while it is written
  <ud>/stages/doa2u/                the installed set; only read
  <ud>/stages_old/                  a set that was in doa2u.finished when a newer one needed its place
  <ud>/stages_work/sources/         the DOA2U files the stages were made from (kept.py); sources.new/ while they are written,
                                    sources.old/ the earlier ones while the new ones take their place
  <ud>/stages_work/doa2u.lock, doa2u-stages-<stamp>.json (the report); doa2u-xbe[-n]/ (a restored DOA2.xbe, until the run ends)
                                    and doa2u-xbe[-n].ours, which says that a run of this command made that folder
The DOA2U and DOA4 folders are only read.

A run that is refused or killed leaves the player with what they had, installed or waiting. The new set is written whole beside the
others; then only renames follow (put_in_line), and at each moment between them the next start finds the old set or the new one.
When one fails, those before it are undone. What a killed run left is removed at the start of the next one (clear_leftovers).
One case is weaker: two sets wait, the newer one is damaged behind a good marker, and the run is killed between the first rename and
the new marker. Then the older one is in stages_old, and the next start finds only the damaged one.

The DOA2U files are kept last. If that fails, the stages stay, and --from-kept has the files of the run before or none.

manifest.txt:
  version 1
  stages_version <n>                          the lowest of its stages
  stage <name> <stages_version> <fingerprint> the fingerprint: SHA-256 of stage_dat.bin and motion.bin, one after the other
  file <name> <size> <sha1>                   <stage>.stage.tp.pak, .stage_dat.bin.pak, .motion.bin, .sfx_*.wav

A stage counts only when every file has the size and SHA-256 of data/expected_stages.json. That list is about the files before
they are packed: another zlib may pack them differently. A stage that fails is taken over from the set that waits or else from the
installed one, or left out, and the result is `partial`. The run is refused when no stage can be made, when the set that waits has
more stages or one that this importer does not know, and when a file is missing, in use or of another version, or the disk or the
memory is full.

The stages are made with DOA2U's own textures. The upscaled ones that the command `upscale` added to the set that waits or else to the
installed one (<stage>.stage_hd.tp.pak) are taken over where they belong to exactly this stage: the same version and fingerprint, and
the same stage.tp. A stage without them is upscaled again by the game's own rule. When all three have them, what `upscale` left in
stages_work goes: pictures/, built/ and upscale/. Its list of stages that it cannot upscale (NOT_UPSCALED) goes with each new set.

Lines with --progress: `@phase stages`, `@progress <n> <total>`, then `@result ok|partial <report>` with exit 0, or
`@refused <code> <text>` and `@result failed -` with exit 1. The codes are those of stages/__init__.py.

--from-game: the game starts this command. For costumes it means "stop when the set is finished, the next start puts it in place";
that is all this command ever does, so it changes nothing here.
--write-expected F: for us, writes the list of expected files to F and makes no set. Only with the importer's own Python, since
another numpy or Pillow may give other pictures.
"""
import contextlib
import datetime
import hashlib
import json
import os
import re
import time
import traceback

from .. import LOCKED as LOCKED_IMPORT
from .. import NO_LOCK as NO_LOCK_IMPORT
from .. import READ_ERROR, WRONG_DOA2U, ImportRefused, importer, load_data, reuse, sources
from . import FAILED, GAME_FILES, LOCKED, MISSING_FILE, NO_LOCK, NO_SPACE, OTHER_VERSION, StagesRefused, convert, kept, motion, pack, sounds

NAMES = {"01_frozen_peaks": "frozen_peaks", "02_new_zack_island_bc": "new_zack_island", "03_aquarium_sea": "aquarium"}
EXPECTED = "expected_stages.json"
MANIFEST = "manifest.txt"
NEEDED = (".stage.tp.pak", ".stage_dat.bin.pak", ".motion.bin")     # what no stage can do without
UPSCALED = ".stage_hd.tp.pak"
NO_MEMORY = "not enough memory"
ONE_STAGE = (GAME_FILES, FAILED)        # a stage can fail with these alone; any other code is about all of them
BUILT, HEARD, PACKED, WRITTEN = 60, 70, 100, 10      # progress: within a stage, and for writing the set; about its share of the time
STAGE_LINE = re.compile(r"stage ([a-z_]+) ([1-9][0-9]{0,8}) ([0-9a-f]{64})")
TEMPORARY = re.compile(r"doa2u(\.part|\.finished)?\.ready(\.tmp\d+|\.before)|doa2u\.part\.ready|doa2u-(stages|upscale)-.*\.json\.tmp\d+")
PICTURE_FILE = re.compile(r"([0-9a-f]{32})\.png")     # of upscale.py, in stages_work/pictures
BUILT_FILE = re.compile(r"[0-9a-f]{32}(\.tmp\d+)?")     # of upscale.py, in stages_work/built
NOT_UPSCALED = "doa2u-upscale-failed.json"              # of upscale.py, in stages_work
RESTORED_MARK = re.compile(r"(doa2u-xbe(-\d+)?)\.ours")
RESTORED_XBE = re.compile(r"DOA2\.xbe(\.tmp\d+)?")
FILE_LINE = re.compile(r"file (([a-z_]+)\.[A-Za-z0-9_][A-Za-z0-9_.]*) ([0-9]{1,12}) ([0-9a-f]{40})")


def _digest(data):
    return [len(data), hashlib.sha256(data).hexdigest()]


def _flush(path):
    """Has the system write a file to the disk now."""
    with open(path, "rb+") as f:
        os.fsync(f.fileno())


def _write_file(path, data):
    """Every file of the set but the marker, and every kept file (a test makes it fail). It is on the disk then: a PC that loses its power
    keeps what was renamed or removed after it, but not what the system still had to write."""
    with open(path, "xb") as f:
        f.write(data)
        f.flush()
        os.fsync(f.fileno())


def _is_ready(folder, marker):
    """Whether the marker belongs to the set in the folder, as the game sees it."""
    manifest = os.path.join(folder, MANIFEST)
    if not (os.path.isfile(marker) and os.path.isfile(manifest)):
        return False
    with _using(marker):
        found = kept.read_file(marker)
    with _using(manifest):
        return found == _marker(kept.read_file(manifest))


def _marker(manifest):
    return (hashlib.sha1(manifest).hexdigest() + "\n").encode("ascii")


@contextlib.contextmanager
def _using(path):
    """Around a move, a removal or a read of something of our own: Windows refuses it while another program has it open."""
    try:
        yield
    except PermissionError as e:
        raise StagesRefused(LOCKED, "%s is in use" % path) from e


def _lies_in(path, folder):
    """Whether the path is the folder or in it, with links followed and letter case as the system has it."""
    path, folder = (os.path.normcase(os.path.realpath(p)) for p in (path, folder))
    return path == folder or path.startswith(os.path.join(folder, ""))


def _chain(e):
    """The exception and what caused it."""
    found = []
    while e is not None and e not in found:
        found.append(e)
        e = e.__cause__ or e.__context__
    return found


def _cause(e):
    """For the report, so that a fault of ours can be told from a damaged file."""
    return {"cause": ["%s: %s" % (type(x).__name__, x) for x in _chain(e)], "traceback": "".join(traceback.format_exception(e))}


def _as_refusal(e):
    """The StagesRefused that an exception ends the run with."""
    chain = _chain(e)
    if any(importer._disk_full(x) for x in chain):
        return StagesRefused(NO_SPACE, "the disk is full")
    if any(isinstance(x, MemoryError) for x in chain):
        return StagesRefused(FAILED, NO_MEMORY)
    if isinstance(e, StagesRefused):
        return e
    if isinstance(e, ImportRefused):
        if e.code == LOCKED_IMPORT:
            return StagesRefused(LOCKED, e.reason)
        if e.code == NO_LOCK_IMPORT:
            return StagesRefused(NO_LOCK, e.reason)
        if e.code == WRONG_DOA2U:
            return StagesRefused(OTHER_VERSION, os.path.basename(e.path))
        if e.code == READ_ERROR and any(isinstance(x, PermissionError) for x in chain):
            return StagesRefused(LOCKED, os.path.basename(e.path))
        return StagesRefused(FAILED, str(e))
    return StagesRefused(FAILED, "%s: %s" % (type(e).__name__, e))


def write_manifest(stages, files):
    """The bytes of manifest.txt. stages: {name: (stages_version, fingerprint)}, files: {name: bytes}."""
    lines = ["version 1", "stages_version %d" % min(version for version, _ in stages.values())]
    lines += ["stage %s %d %s" % (name, *stages[name]) for name in sorted(stages)]
    lines += ["file %s %d %s" % (name, len(files[name]), hashlib.sha1(files[name]).hexdigest()) for name in sorted(files)]
    return "".join(line + "\n" for line in lines).encode("ascii")


def read_manifest(data):
    """({stage: (stages_version, fingerprint)}, {stage: {file name: (size, SHA-1)}}). ValueError for anything unknown."""
    lines = data.decode("ascii").split("\n")
    if lines[0] != "version 1":
        raise ValueError("not a manifest of version 1")
    stages, files = {}, {}
    for line in lines[2:]:
        stage, file = STAGE_LINE.fullmatch(line), FILE_LINE.fullmatch(line)
        if stage:
            stages[stage[1]] = int(stage[2]), stage[3]
        elif file:
            files.setdefault(file[2], {})[file[1]] = int(file[3]), file[4]
        elif line:
            raise ValueError("the manifest has a line that is not known")
    return stages, files


class _Run:
    REPORT = "doa2u-stages-"

    def __init__(self, user_data, game, doa2u, from_kept, from_game, write_expected, progress, clock):
        self.ud, self.game, self.doa2u, self.from_kept = os.path.abspath(user_data), game, doa2u, from_kept
        self.from_game, self.write_expected, self.progress = from_game, write_expected, progress
        self.work, self.old = os.path.join(self.ud, "stages_work"), os.path.join(self.ud, "stages_old")
        self.installed = os.path.join(self.ud, "stages", "doa2u")
        self.new, self.ready = os.path.join(self.work, "doa2u.new"), os.path.join(self.work, "doa2u.ready")
        self.part, self.part_ready = os.path.join(self.work, "doa2u.part"), os.path.join(self.work, "doa2u.part.ready")
        self.finished, self.finished_ready = os.path.join(self.work, "doa2u.finished"), os.path.join(self.work, "doa2u.finished.ready")
        self.kept, self.built = os.path.join(self.work, "sources"), os.path.join(self.work, "built")
        self.program = None         # the DOA2U program that was found in the player's folder
        self.waiting = None         # the folder of the set that the next start would put in place now
        self.stamp = (clock or datetime.datetime.now)().strftime("%Y%m%d-%H%M%S")
        self.started, self.total = time.monotonic(), len(NAMES) * PACKED + WRITTEN
        self.report = {"format": 1, "stamp": self.stamp, "failed": [], "stages": {}, "log": [],
                       "inputs": {"user_data": self.ud, "game": game, "doa2u": doa2u, "from_kept": from_kept, "from_game": from_game}}

    def at(self, kind, *fields):
        if self.progress is not None:
            self.progress("@%s %s" % (kind, " ".join(importer._one_line(f) for f in fields)))

    def note(self, text):
        self.report["log"].append(text)

    def say(self, text):
        self.note(text)
        importer.emit(importer._one_line(text))

    def run(self):
        report = None
        try:
            if not os.path.isdir(self.ud):
                raise StagesRefused(FAILED, "there is no user data folder %s" % self.ud)
            with importer._Lock(os.path.join(self.work, "doa2u.lock")):
                try:
                    self.steps()
                except Exception as e:
                    refusal = _as_refusal(e)
                    self.report.update(result="refused", refusal={"code": refusal.code, "text": refusal.text, **_cause(e)})
                    raise
                finally:
                    self.clear_restored()
                    report = self.write_report()
        except Exception as e:
            refusal = _as_refusal(e)
            self.at("refused", refusal.code, refusal.text)
            self.at("result", "failed", "-")
            if refusal is e:
                raise
            raise refusal from e
        self.at("result", self.report["result"], report or "-")
        return self.report

    def steps(self):
        self.at("phase", "stages")
        self.at("progress", 0, self.total)
        if self.write_expected and self.from_game:
            raise StagesRefused(FAILED, "the list of expected files is not made by the game")
        self.clear_leftovers()
        files = self.open_sources()
        if self.write_expected:
            return self.write_list(files)
        expected = load_data(EXPECTED)
        made, failed = {}, {}
        for number, (stage, name) in enumerate(NAMES.items()):
            try:
                made[name] = self.make(stage, files, number * PACKED, expected["stages"][name])
            except Exception as e:
                failed[name] = _as_refusal(e)
                if failed[name].code not in ONE_STAGE or failed[name].text == NO_MEMORY:
                    raise
                if failed[name] is not e:
                    failed[name].__cause__ = e
                self.report["failed"].append({"stage": name, "code": failed[name].code, "reason": failed[name].text, **_cause(e)})
                self.say("%s could not be made: %s" % (name, failed[name].text))
            self.at("progress", (number + 1) * PACKED, self.total)
        if not made:
            self.refuse_all(files, expected, failed)
        stages = {name: (expected["stages_version"], fingerprint) for name, (fingerprint, _) in made.items()}
        found = {file: data for _, one in made.values() for file, data in one.items()}
        for entry in self.report["failed"]:
            entry["kept_version"] = self.take_over(entry["stage"], stages, found)
        for name in made:
            found.update(self.older_upscaled(name, stages[name], expected["stages"][name]["stage.tp"]))
        self.check_waiting(stages, failed)
        self.forget_failures()
        self.write_set(stages, found)
        self.clear_pictures(found)
        if not self.from_kept:
            self.keep_sources(files, bool(failed))
        self.report.update(result="partial" if failed else "ok", folder=self.new, stages={
            name: {"version": version, "fingerprint": fingerprint, "made": name in made}
            for name, (version, fingerprint) in stages.items()})
        self.at("progress", self.total, self.total)

    # ---- before ----

    def clear_leftovers(self):
        """Unfinished sets, markers without their set and our temporary files go. Finds the set that waits, which stays where it is:
        the game knows both places, and removes a doa2u.ready that appears during a run that is refused."""
        for path, is_kind, kind in ((self.new, os.path.isdir, "folder"), (self.ready, os.path.isfile, "file"),
                                    (self.finished, os.path.isdir, "folder"), (self.finished_ready, os.path.isfile, "file")):
            if os.path.lexists(path) and not is_kind(path):
                raise StagesRefused(FAILED, "%s is not a %s; move it away and run again" % (path, kind))
        for name in filter(TEMPORARY.fullmatch, os.listdir(self.work)):
            with _using(os.path.join(self.work, name)):
                reuse.remove_path(os.path.join(self.work, name))
        self.clear_kept()
        unfinished = [self.part]
        if _is_ready(self.new, self.ready):
            self.waiting = self.new
        else:
            with _using(self.ready):
                reuse.remove_path(self.ready)
            unfinished.append(self.new)
        for folder in filter(os.path.lexists, unfinished):
            with _using(folder):
                reuse.remove_path(folder)
            self.say("an unfinished set of stages was removed")
        if not os.path.isdir(self.finished):
            with _using(self.finished_ready):
                reuse.remove_path(self.finished_ready)
        elif not self.waiting and _is_ready(self.finished, self.finished_ready):
            self.waiting = self.finished

    def clear_restored(self):
        """The DOA2.xbe that this run or a killed one restored goes, with its folder when that leaves it empty. Only a folder with
        our mark beside it was made by us (restore_folder). What else is in it is not ours, and nothing is when the picked files
        are there."""
        try:
            for mark in filter(RESTORED_MARK.fullmatch, os.listdir(self.work)):
                folder = os.path.join(self.work, RESTORED_MARK.fullmatch(mark)[1])
                if any(_lies_in(path, folder) for path in (self.doa2u, self.program) if path):
                    continue
                if os.path.isdir(folder):
                    for name in filter(RESTORED_XBE.fullmatch, os.listdir(folder)):
                        reuse.remove_path(os.path.join(folder, name))
                    if not os.listdir(folder):
                        os.rmdir(folder)
                os.remove(os.path.join(self.work, mark))
        except OSError as e:            # the next run removes it
            self.note("the restored DOA2.xbe could not be cleared (%s)" % e)

    def restore_folder(self):
        """A folder for the restored DOA2.xbe that is not there yet, so that nothing of the player's is in it; first its mark."""
        self.clear_restored()
        folder = importer.free_name(self.work, "doa2u-xbe")
        with open(folder + ".ours", "wb"):
            pass
        return folder

    def clear_kept(self):
        """What keep_sources left, also in a run that was killed. The stages do not depend on it, so a failure ends nothing."""
        try:
            if os.path.isdir(self.kept + ".old") and not os.path.lexists(self.kept):
                importer._rename(self.kept + ".old", self.kept)
            for path in filter(os.path.lexists, (self.kept + ".new", self.kept + ".old")):
                reuse.remove_path(path)
        except OSError as e:
            self.note("unfinished DOA2U files could not be cleared (%s)" % e)

    def stg(self):
        path = sources._find_entry_ci(self.game, "stg.afs", preferred=("stg.afs",))
        if path is None:
            raise StagesRefused(MISSING_FILE, "stg.afs")
        return path

    def open_sources(self):
        if self.from_kept:
            return convert.KeptSources(kept.read(self.kept), self.stg())
        try:
            folder = sources.resolve_doa2u_folder(self.doa2u)
        except ImportRefused as e:
            raise StagesRefused(MISSING_FILE, os.path.basename(e.path)) from e
        try:
            self.program = sources.find_xbe(folder)
        except ImportRefused as e:
            raise StagesRefused(MISSING_FILE, "DOA2.xbe") from e
        xbe = sources.check_doa2u(self.doa2u, self.restore_folder())
        datahdd, datadvd = (sources._find_entry_ci(folder, name, preferred=(name,)) for name in ("datahdd.afs", "datadvd.afs"))
        return convert.StageSources(datahdd, datadvd, self.stg(), xbe)

    # ---- the stages ----

    def build(self, stage, files, before):
        """{file: bytes} of a stage, before anything is packed."""
        self.report["step"] = "making %s" % NAMES[stage]
        stage_tp, stage_dat = convert.build_stage(stage, files, log=self.note)
        self.at("progress", before + BUILT, self.total)
        found = {"stage.tp": stage_tp, "stage_dat.bin": stage_dat, "motion.bin": motion.write_motion(NAMES[stage], files.tables()),
                 **sounds.build_sounds(stage, files)}
        self.at("progress", before + HEARD, self.total)
        return found

    def make(self, stage, files, before, expected):
        """(fingerprint, {file name in the set: bytes}) of a stage that came out as it should."""
        found = self.build(stage, files, before)
        wrong = sorted(file for file in {**found, **expected} if file not in found or _digest(found[file]) != expected.get(file))
        if wrong:
            raise StagesRefused(FAILED, "%s came out different: %s" % (NAMES[stage], ", ".join(wrong)))
        fingerprint = hashlib.sha256(found["stage_dat.bin"] + found["motion.bin"]).hexdigest()
        for file in ("stage.tp", "stage_dat.bin"):
            found[file + ".pak"] = pack.pack(found.pop(file))
        return fingerprint, {"%s.%s" % (NAMES[stage], file): data for file, data in found.items()}

    def refuse_all(self, files, expected, failed):
        """No stage could be made. A changed stg.afs is the one cause that gives no error of its own."""
        if _digest(files.doa4("stage_AQU.tp")) != expected["doa4"]["stage_AQU.tp"]:
            raise StagesRefused(OTHER_VERSION, "stage_AQU.tp")
        codes = {e.code for e in failed.values()}
        raise StagesRefused(codes.pop() if len(codes) == 1 else FAILED, ", ".join(dict.fromkeys(e.text for e in failed.values())))

    @staticmethod
    def read_older(folder, file):
        """A file of an older set. ValueError when it cannot be read, but `locked` when it is only in use: it may be whole."""
        path = os.path.join(folder, file)
        try:
            return kept.read_file(path)
        except OSError as e:
            if isinstance(e, PermissionError) and os.path.isfile(path):
                raise StagesRefused(LOCKED, file) from e
            raise ValueError("%s: %s" % (file, e.strerror)) from e

    def check_waiting(self, stages, failed):
        """Refuses when the set that waits has a whole stage that this importer does not know, or more whole stages than the new set. A
        damaged one is no loss: the game would not list it."""
        names, whole = (), []
        with contextlib.suppress(ValueError):
            names = read_manifest(self.read_older(self.waiting, MANIFEST))[0] if self.waiting else ()
        for name in names if set(names) - set(stages) else ():
            with contextlib.suppress(ValueError):
                self.older_stage(self.waiting, name)
                whole.append(name)
        if set(whole) - set(NAMES.values()):
            raise StagesRefused(OTHER_VERSION, "the finished stages that wait are of a newer version")
        if len(whole) > len(stages):        # one was not taken over because it could not be read at that moment
            raise next(e for name, e in failed.items() if name not in stages)

    def take_over(self, name, stages, found):
        """Puts a stage of the set that waits, or else of the installed one, into `stages` and `found`. Its version, or None when
        neither has it whole."""
        for folder in filter(None, (self.waiting, self.installed)):
            try:
                version, whole = self.older_stage(folder, name)
            except ValueError as e:
                self.say("%s is not taken over from %s: %s" % (name, folder, e))
                continue
            stages[name] = version
            found.update(whole)
            self.say("%s is taken over from %s, version %d" % (name, folder, version[0]))
            return version[0]
        return None

    def read_listed(self, folder, file, size_and_sha1):
        """A file of an older set as its manifest lists it. ValueError when it is not whole."""
        data = self.read_older(folder, file)
        if (len(data), hashlib.sha1(data).hexdigest()) != size_and_sha1:
            raise ValueError("%s is damaged" % file)
        return data

    def older_upscaled(self, name, version_and_fingerprint, stage_tp):
        """{file name: bytes}: the upscaled textures that the set that waits, or else the installed one, has for exactly this stage.
        Nothing when neither has them whole; that ends no run. stage_tp: size and SHA-256 of its stage.tp, which another zlib may have
        packed differently."""
        original, upscaled = name + ".stage.tp.pak", name + UPSCALED
        for folder in filter(None, (self.waiting, self.installed)):
            try:
                versions, listed = read_manifest(self.read_older(folder, MANIFEST))
                files = listed.get(name, {})
                if upscaled not in files:
                    continue
                if versions.get(name) != version_and_fingerprint:
                    raise ValueError("they belong to another version of the stage")
                if original not in files:
                    raise ValueError("that set does not list %s" % original)
                if _digest(pack.unpack(self.read_listed(folder, original, files[original]))) != stage_tp:
                    raise ValueError("they belong to another stage.tp")
                data = self.read_listed(folder, upscaled, files[upscaled])
            except (ValueError, StagesRefused) as e:
                self.say("the upscaled textures of %s are not taken over from %s: %s" % (name, folder, e))
                continue
            self.say("the upscaled textures of %s are taken over from %s" % (name, folder))
            return {upscaled: data}
        return {}

    def older_stage(self, folder, name):
        """((stages_version, fingerprint), {file name: bytes}) of a stage of an older set. ValueError when it is not whole."""
        versions, listed = read_manifest(self.read_older(folder, MANIFEST))
        if name not in versions:
            raise ValueError("it is not in that set")
        if any(name + end not in listed.get(name, {}) for end in NEEDED):
            raise ValueError("that set does not list all its files")
        whole = {}
        for file, size_and_sha1 in listed[name].items():
            try:
                whole[file] = self.read_listed(folder, file, size_and_sha1)
            except ValueError as e:
                if file != name + UPSCALED:         # the stage works without that one
                    raise
                self.say("left out: %s" % e)
        return versions[name], whole

    # ---- after ----

    def write_set(self, stages, found):
        self.report["step"] = "writing the set"
        os.mkdir(self.part)
        for name in sorted(found):
            _write_file(os.path.join(self.part, name), found[name])
        manifest = write_manifest(stages, found)
        _write_file(os.path.join(self.part, MANIFEST), manifest)
        importer._write_new(self.part_ready, _marker(manifest))
        _flush(self.part_ready)
        self.report["step"] = "putting the set in line for the next start"
        self.put_in_line()
        self.say("%d stages, %d files, %d bytes: ready for the game's next start"
                 % (len(stages), len(found), sum(map(len, found.values()))))

    def put_in_line(self):
        """doa2u.part becomes doa2u.new; a set that waits there becomes doa2u.finished first. Its marker is written there before it
        moves, and the old marker is moved out of the way before the new set comes. All or nothing, unless the program is killed."""
        undo = []

        def move(path, to):
            with _using(path):
                importer._rename(path, to)
            undo.append(lambda: importer._rename(to, path))
        try:
            if self.waiting == self.new:
                if os.path.isdir(self.finished):            # older still
                    if not os.path.isdir(self.old):
                        os.mkdir(self.old)
                        undo.append(lambda: os.rmdir(self.old))
                    move(self.finished, importer.free_name(self.old, "doa2u.new-" + self.stamp))
                    if os.path.isfile(self.finished_ready):
                        move(self.finished_ready, self.finished_ready + ".before")
                importer._write_new(self.finished_ready, kept.read_file(self.ready))
                undo.append(lambda: reuse.remove_path(self.finished_ready))
                _flush(self.finished_ready)
                move(self.new, self.finished)
                move(self.ready, self.ready + ".before")
            move(self.part, self.new)
            move(self.part_ready, self.ready)
        except Exception:
            try:
                while undo:
                    undo.pop()()
            except OSError as e:        # the next start finds the old set all the same, as after a kill
                self.say("the steps before that could not all be undone (%s)" % e)
            raise
        for path in (self.ready + ".before", self.finished_ready + ".before"):
            try:
                reuse.remove_path(path)
            except OSError as e:        # the next run removes it
                self.say("%s could not be removed (%s)" % (path, e))

    def forget_failures(self):
        """`upscale` tries every stage of a new set. Before the set is in line: a run that is killed in between costs one try more."""
        try:
            reuse.remove_path(os.path.join(self.work, NOT_UPSCALED))
        except OSError as e:
            self.note("%s could not be removed (%s)" % (NOT_UPSCALED, e))

    def clear_pictures(self, files):
        """What `upscale` left goes when every stage has its upscaled textures among the files of the set. It never raises: the set is in
        line. What is not ours stays."""
        if any(name + UPSCALED not in files for name in NAMES.values()):
            return
        try:
            reuse.remove_path(os.path.join(self.work, "upscale"))
        except OSError as e:
            self.say("the folder upscale could not be removed (%s)" % e)
        self.clear_folder(os.path.join(self.work, "pictures"), PICTURE_FILE)
        self.clear_built()

    def clear_built(self, keep=()):
        """The upscaled stages that `upscale` built and kept for its next run go, all but these."""
        self.clear_folder(self.built, BUILT_FILE, keep)

    def clear_folder(self, folder, ours, keep=()):
        """Our files in a folder of stages_work go, and the folder when that leaves it empty. It never raises: the next run removes them."""
        try:
            if os.path.isdir(folder):
                for name in filter(ours.fullmatch, os.listdir(folder)):
                    if name not in keep and os.path.isfile(os.path.join(folder, name)):
                        os.remove(os.path.join(folder, name))
                if not os.listdir(folder):
                    os.rmdir(folder)
        except OSError as e:
            self.say("%s could not be cleared (%s)" % (folder, e))

    def keep_sources(self, files, partial):
        """Puts the DOA2U files in stages_work/sources. It never raises: the stages are finished."""
        self.report["step"] = "keeping the DOA2U files"
        new, before, end = self.kept + ".new", None, "those of an earlier run stay"
        try:
            try:
                before = kept.read(self.kept)
            except StagesRefused as e:
                if e.code == LOCKED:            # they may be whole
                    self.report["sources"] = "the ones of an earlier run stay: %s is in use" % e.text
                    return
                end = "making the stages again will need the disc"
            found = {name: files.doa2u(name) for name in kept.ENTRIES}
            found[kept.XBE] = files.xbe()
            if before == found:
                self.report["sources"] = "kept"
                return
            if before and partial:          # they may give the stage that failed now
                self.report["sources"] = "the ones of an earlier run stay"
                return
            os.mkdir(new)
            for name in sorted(found):
                _write_file(os.path.join(new, name), found[name])
            _write_file(os.path.join(new, kept.LIST), kept.write_list(found))
            if os.path.lexists(self.kept):
                importer._rename(self.kept, self.kept + ".old")         # clear_kept removes it, or puts it back after a failure
            importer._rename(new, self.kept)
            self.report["sources"] = "kept"
        except Exception as e:
            self.report["sources"] = "not kept: %s" % _as_refusal(e)
            self.say("the DOA2U files could not be kept (%s); %s" % (_as_refusal(e).text, end))
        self.clear_kept()

    def write_list(self, files):
        """The list of expected files. Its stages_version rises when a file changed, so that players are offered the new stages. It also has
        to rise, by hand, when a later release makes the upscaled files in another way or with another look: an import takes those of the
        older set over and compares only this version and the original files (older_upscaled)."""
        found = {"doa4": {"stage_AQU.tp": _digest(files.doa4("stage_AQU.tp"))}, "stages": {
            name: {file: _digest(data) for file, data in sorted(self.build(stage, files, number * PACKED).items())}
            for number, (stage, name) in enumerate(NAMES.items())}}
        version = 1
        if os.path.exists(self.write_expected):
            old = json.loads(kept.read_file(self.write_expected))
            version = old.pop("stages_version")
            version += old != found
        text = json.dumps({"stages_version": version, **found}, indent=1) + "\n"
        temp = self.write_expected + ".tmp"
        with open(temp, "wb") as f:
            f.write(text.encode("ascii"))
        os.replace(temp, self.write_expected)
        self.report.update(result="ok")
        self.say("stages_version %d written to %s" % (version, self.write_expected))
        self.at("progress", self.total, self.total)

    def write_report(self):
        """The path of the report, or None."""
        self.report["seconds"] = round(time.monotonic() - self.started, 1)
        path = importer.free_name(self.work, self.REPORT + self.stamp, ".json")
        try:
            importer._write_new(path, (json.dumps(self.report, indent=1) + "\n").encode("ascii"))
        except ImportRefused as e:
            importer.emit("warning: %s" % importer._one_line(e))
            return None
        importer.emit("report: %s" % path)
        return path


def run_stages(user_data, *, game_dir, doa2u_dir=None, from_kept=False, from_game=False, write_expected=None, progress=None,
               clock=None):
    """Runs the command and gives its report (also written to <ud>/stages_work/). StagesRefused for every refusal. progress: a
    callable that takes one `@` line; clock: gives the time for the report's name."""
    return _Run(user_data, game_dir, doa2u_dir, from_kept, from_game, write_expected, progress, clock).run()
