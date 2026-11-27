"""The DOA2U import run (DOA2U phase 2 plan, Task 13; ledger Q13.7-Q13.12, Q13c.1-Q13c.9, s5_check B1-N10). Standard
library only; our code (MIT).

run_import() ties the conversion driver (convert.py), the plans (split.py) and the library writer (library.py) together
for one player, in this order; every refusal is an ImportRefused and nothing is swapped (plan :528-537):
  1. inputs: user data is an existing folder; sources.check_doa4(game); sources.check_doa2u(doa2u, work_dir=<ud>/
     costumes_work/doa2u-xbe) gives the xbe (the restored copy lands in that folder when one is needed);
  2. refuse when DOA4 runs (checked once, at the start: tasklist on Windows, ps elsewhere; a check that cannot run
     refuses);
  2b. take the import lock <ud>/costumes_work/doa2u.lock without waiting (msvcrt / fcntl; the OS drops it when the run
     ends or crashes; the file is never deleted): a second run for the same user data is refused;
  3. leftover states of an earlier run (N = costumes_work/doa2u.new, M = costumes_work/doa2u.ready holding the SHA-1 of
     N/manifest.txt, C = costumes/doa2u), by the Q13c.2 table: M without N is removed; N without a matching M, or with
     C beside it, goes to costumes_old/doa2u.new-<stamp>[-n]; N + matching M with no C is renamed to C (an interrupted
     swap is completed, then the run imports afresh). Our own doa2u.ready.tmp* files are removed; a non-folder N or C
     or a folder M refuses by name and moves nothing; costumes/ and costumes_old/ are created when absent;
  4. when C exists, the rename round trip C -> costumes_old/doa2u.rename-check-<stamp>[-n] -> C: a failure refuses
     "close DOA4 first"; when the way back fails the text says where C now is and nothing else moves. The round trip
     is a guard on Windows only, and only while some process holds a file inside C: there any open handle inside C
     makes a folder rename fail with PermissionError 13 / winerror 5, whatever its share mode (measured on this PC by
     the Task 13c S5 checker, np_runs/d2u2/t13/c/s5/held_rename_probe.py). On POSIX a held file never blocks a
     rename, so there the process check of step 2 is the only guard (the report's `guards` field says so);
  5. pivots first: for each PIVOT_CHARACTERS character with a recipe, split.xbe_pivots(xbe, c) then split.eyes_file;
     ValueError, struct.error or IndexError marks the character "no eyes" (its default route becomes editor, exactly
     as split._Planner decides);
  6. recipes = convert.build_recipes(<engine>/_internal/data); editor call = every recipe of a character whose default
     route is editor, plus split.editor_sources(table) (each asset once), into <cache>/editor; pivot call = every
     recipe of the other pivot characters into <cache>/pivot; `expected` passed to both; the cache defaults to
     <ud>/costumes_work/doa2u-cache and nothing in it is deleted;
  7. per character the converted recipes {(asset, route): {tpr, cat bytes, files, cos}} from the ok / ok-differs
     entries;
  8. plans: characters of data/head_sets.json through split.plan_character, every other character with an ok
     conversion through split.plan_whole; split.write_plan into <cache>/plans/<stamp>[-n]/<c>/;
  9. library.build(plans, N); 0 outfits written is a failure (N is left for the next run's step 3);
  10. the swap: M (SHA-1 hex of N/manifest.txt + LF, temp + rename); C (if any) -> costumes_old/doa2u-<stamp>[-n];
     N -> C; M removed. A failure part-way leaves a state step 3 completes (N, N + M + C, N + M, or C + M);
  11. the report <ud>/costumes_work/doa2u-import-<stamp>[-n].json and a stdout summary.
Failed or skipped conversions and left-out outfits never stop the run; they are listed by name. costumes_old/ and
costumes_work/ lie beside costumes/, outside the game's library walk (doa4_library.cpp:767-801); nothing under
costumes_old/ is ever deleted.
"""
import datetime
import hashlib
import json
import os
import struct
import subprocess
import time

from . import DATA_DIR, ImportRefused, convert, library, sources, split

GAME_IMAGE = "dead_or_alive_4.exe"          # release_stage.py:34; tasklist's image name
POSIX_NAME = "dead_or_alive_4"              # CMakeLists.txt:133-135 (native Linux); Wine's comm cuts the .exe too
CHECK_TIMEOUT = 30
NO_WINDOW = getattr(subprocess, "CREATE_NO_WINDOW", 0)
DEFAULT_EXPECTED = os.path.join(DATA_DIR, "expected_outputs.json")
CANNOT_TELL = "cannot tell whether DOA4 is running"
CLOSE_FIRST = "close DOA4 first"
HELD = "DOA4 or another program has a file in it open"
XBE_ERRORS = (ValueError, struct.error, IndexError)
GUARDS = {"nt": "the DOA4 process check (tasklist) and the rename round trip of costumes/doa2u (any open handle "
                "inside it blocks a folder rename on Windows)",
          "posix": "the DOA4 process check (ps) only: a held file never blocks a rename on POSIX"}


# --------------------------------------------------------------------------------------------- the process check
def default_game_running(system=None) -> bool:
    """True when DOA4 runs: Windows `tasklist /FI "IMAGENAME eq dead_or_alive_4.exe" /NH` without a window, a
    lower-cased substring test (tools/pgo_recipe.py:222-225); elsewhere `ps -A -o comm=`, any line containing
    dead_or_alive_4. OSError, a 30 s timeout or a non-zero exit refuses "cannot tell whether DOA4 is running"."""
    system = os.name if system is None else system
    if system == "nt":
        argv, needle, extra = ["tasklist", "/FI", "IMAGENAME eq %s" % GAME_IMAGE, "/NH"], GAME_IMAGE, \
            {"creationflags": NO_WINDOW}
    else:
        argv, needle, extra = ["ps", "-A", "-o", "comm="], POSIX_NAME, {}
    try:
        p = subprocess.run(argv, capture_output=True, text=True, timeout=CHECK_TIMEOUT, stdin=subprocess.DEVNULL,
                           **extra)
    except (OSError, subprocess.TimeoutExpired) as e:
        raise ImportRefused(CANNOT_TELL, str(e))
    if p.returncode != 0:
        raise ImportRefused(CANNOT_TELL, "exit %d" % p.returncode)
    return any(needle in line for line in (p.stdout or "").lower().splitlines())


# --------------------------------------------------------------------------------------------- file system seams
RENAME_TRIES, RENAME_WAIT = 20, 0.25


def _rename(src, dst):
    """Every move of the run (a test seam: faults are injected here). Never replaces: the destination must not exist.
    On Windows a PermissionError is tried again for about 5 s (RENAME_TRIES x RENAME_WAIT): a scanner or indexer that
    opens a file just written holds it briefly (seen on this PC in the Task 13c mutant round: the N -> C rename right
    after library.build refused once with WinError 5); a handle that stays (DOA4, a viewer) still refuses after that."""
    if os.path.lexists(dst):
        raise FileExistsError(17, "already exists", dst)
    for attempt in range(RENAME_TRIES):
        try:
            os.rename(src, dst)
            return
        except PermissionError:
            if os.name != "nt" or attempt == RENAME_TRIES - 1:
                raise
            time.sleep(RENAME_WAIT)


def _remove(path):
    """Every file removal of the run (a test seam). Only our own marker and temp files are ever removed."""
    os.remove(path)


def free_name(folder, base, ext=""):
    """<folder>/<base><ext>, or the first of <base>-1<ext>, <base>-2<ext>, ... that does not exist (Q13c.6)."""
    path, n = os.path.join(folder, base + ext), 0
    while os.path.lexists(path):
        n += 1
        path = os.path.join(folder, "%s-%d%s" % (base, n, ext))
    return path


def _sha1_file(path):
    with open(path, "rb") as f:
        return hashlib.sha1(f.read()).hexdigest()


class _Lock:
    """The import lock (s5_check S5): one byte of <ud>/costumes_work/doa2u.lock locked without waiting."""

    def __init__(self, path):
        self.path, self.fd = path, None

    def __enter__(self):
        os.makedirs(os.path.dirname(self.path), exist_ok=True)
        fd = os.open(self.path, os.O_RDWR | os.O_CREAT)
        try:
            if os.name == "nt":
                import msvcrt
                os.lseek(fd, 0, 0)
                msvcrt.locking(fd, msvcrt.LK_NBLCK, 1)
            else:
                import fcntl
                fcntl.flock(fd, fcntl.LOCK_EX | fcntl.LOCK_NB)
        except OSError:
            os.close(fd)
            raise ImportRefused(self.path, "another DOA2U import is running for this user data")
        self.fd = fd
        return self

    def __exit__(self, *exc):
        try:
            if os.name == "nt":
                import msvcrt
                os.lseek(self.fd, 0, 0)
                msvcrt.locking(self.fd, msvcrt.LK_UNLCK, 1)
        except OSError:
            pass   # closing the descriptor releases it as well
        os.close(self.fd)
        return False


# ----------------------------------------------------------------------------------------------------- the run
class _Run:
    def __init__(self, user_data, engine_dir, game_dir, doa2u_dir, cache, expected, clock, game_running, convert_fn):
        self.ud = os.path.abspath(user_data)
        self.engine, self.game, self.doa2u = engine_dir, game_dir, doa2u_dir
        self.work = os.path.join(self.ud, "costumes_work")
        self.old = os.path.join(self.ud, "costumes_old")
        self.costumes = os.path.join(self.ud, "costumes")
        self.N = os.path.join(self.work, "doa2u.new")
        self.M = os.path.join(self.work, "doa2u.ready")
        self.C = os.path.join(self.costumes, "doa2u")
        self.cache = os.path.abspath(cache) if cache else os.path.join(self.work, "doa2u-cache")
        self.expected = DEFAULT_EXPECTED if expected is None else expected
        self.stamp = (clock or datetime.datetime.now)().strftime("%Y%m%d-%H%M%S")
        self.game_running = game_running or default_game_running
        self.convert_fn = convert_fn or convert.convert
        self.actions = []
        self.started = time.monotonic()

    def say(self, text):
        print(text, flush=True)

    def act(self, text):
        self.actions.append(text)
        self.say(text)

    # 1
    def inputs(self):
        if not os.path.lexists(self.ud):
            raise ImportRefused(self.ud, "not found (choose the DOA4 user data folder)")
        if not os.path.isdir(self.ud):
            raise ImportRefused(self.ud, "is not a folder (choose the DOA4 user data folder)")
        sources.check_doa4(self.game)
        self.xbe = sources.check_doa2u(self.doa2u, os.path.join(self.work, "doa2u-xbe"))

    # 2
    def process_check(self):
        if self.game_running():
            raise ImportRefused(CLOSE_FIRST, "%s is running" % GAME_IMAGE)

    # 3
    def leftovers(self):
        for path, want in ((self.N, "folder"), (self.C, "folder"), (self.M, "file")):
            if not os.path.lexists(path):
                continue
            if want == "folder" and not os.path.isdir(path):
                raise ImportRefused(path, "is not a folder; move it away and run again")
            if want == "file" and os.path.isdir(path):
                raise ImportRefused(path, "is a folder, not the marker file; move it away and run again")
        for d in (self.costumes, self.old):
            os.makedirs(d, exist_ok=True)
        for name in sorted(os.listdir(self.work)):
            if name.startswith("doa2u.ready.tmp") and os.path.isfile(os.path.join(self.work, name)):
                _remove(os.path.join(self.work, name))
                self.act("%s removed (a temporary file of an earlier run)" % os.path.join(self.work, name))
        n, m, c = os.path.isdir(self.N), os.path.isfile(self.M), os.path.isdir(self.C)
        if not n:
            if m:
                _remove(self.M)
                self.act("%s removed (no unfinished import beside it)" % self.M)
            return
        matches = False
        if m:
            manifest = os.path.join(self.N, "manifest.txt")
            with open(self.M, "rb") as f:
                first = f.read(200).split(b"\n")[0].decode("ascii", "replace")
            matches = os.path.isfile(manifest) and first == _sha1_file(manifest)
        if m and matches and not c:
            _rename(self.N, self.C)
            self.act("%s renamed to %s (completing the swap of an interrupted import)" % (self.N, self.C))
            _remove(self.M)
            self.act("%s removed" % self.M)
            return
        dest = free_name(self.old, "doa2u.new-" + self.stamp)
        _rename(self.N, dest)
        if m and matches:
            self.act("%s moved to %s (the swap had not started: %s was kept)" % (self.N, dest, self.C))
            _remove(self.M)
            self.act("%s removed" % self.M)
        else:
            self.act("%s moved to %s (an unfinished import)" % (self.N, dest))
            if m:
                _remove(self.M)
                self.act("%s removed (it does not match %s)" % (self.M, self.N))

    # 4
    def round_trip(self):
        if not os.path.isdir(self.C):
            return
        probe = free_name(self.old, "doa2u.rename-check-" + self.stamp)
        try:
            _rename(self.C, probe)
        except OSError as e:
            raise ImportRefused(CLOSE_FIRST, "costumes/doa2u cannot be renamed (%s); %s" % (e, HELD))
        try:
            _rename(probe, self.C)
        except OSError as e:
            raise ImportRefused(self.C, "was moved to %s by the rename check and could not be moved back (%s); move "
                                        "it back by hand; nothing else was moved" % (probe, e))

    # 5
    def pivots(self, recipes):
        with open(self.xbe, "rb") as f:
            raw = f.read()
        self.pivot_rows, self.no_eyes = {}, {}
        for c in sorted({s["source"]["character"] for s in recipes} & set(split.PIVOT_CHARACTERS)):
            try:
                rows = split.xbe_pivots(raw, c)
                split.eyes_file(c, *rows)
            except XBE_ERRORS as e:
                self.no_eyes[c] = "%s: %s" % (type(e).__name__, e)
                self.say("character %d: no eyes file (%s): its bodies use the editor-route conversions"
                         % (c, self.no_eyes[c]))
                continue
            self.pivot_rows[c] = rows

    # 6
    def conversions(self, recipes, left_out, table):
        def route_of(c):
            return "pivot" if c in self.pivot_rows else "editor"
        wanted = split.editor_sources(table)
        editor, pivot, listed = [], [], set()
        for s in recipes:
            asset, c = s["source"]["asset"], s["source"]["character"]
            if (route_of(c) == "editor" or asset in wanted) and asset not in listed:
                editor.append(s)
                listed.add(asset)
            if route_of(c) == "pivot":
                pivot.append(s)
        self.sources_missing = sorted(wanted - {s["source"]["asset"] for s in recipes})
        for a in self.sources_missing:
            self.say("editor source %s: no recipe (its part is left out by the planner)" % a)
        self.reports = {}
        for route, chosen in (("editor", editor), ("pivot", pivot)):
            self.say("converting %d recipes (%s route) into %s" % (len(chosen), route, os.path.join(self.cache, route)))
            self.reports[route] = self.convert_fn(
                chosen, engine_dir=self.engine, cache_dir=os.path.join(self.cache, route), game_dir=self.game,
                doa2u_dir=self.doa2u, source_executable=self.xbe, expected=self.expected, left_out=left_out,
                route=route)

    # 7
    def converted(self, recipes):
        cos = {s["source"]["asset"]: s["source"].get("menu_costume") for s in recipes}
        out, self.failed, self.skipped = {}, [], []
        for route in ("editor", "pivot"):
            for e in self.reports[route]["recipes"]:
                if e["status"] in ("ok", "ok-differs"):
                    files = e["outputs"]
                    with open(files["runtime/%s.cat" % e["target"]], "rb") as f:
                        cat = f.read()
                    out.setdefault(e["character"], {})[(e["asset"], e["route"])] = {
                        "tpr": files["runtime/%s.tpr" % e["target"]], "cat": cat, "files": files,
                        "cos": cos.get(e["asset"])}
                elif e["status"] in ("failed", "skipped"):
                    item = {"asset": e["asset"], "route": e["route"], "reason": e["reason"]}
                    (self.failed if e["status"] == "failed" else self.skipped).append(item)
                    self.say("%s: %s (%s): %s" % (e["status"], e["asset"], e["route"], e["reason"]))
        return out

    # 8
    def plans(self, recipes, by_character, table):
        marks = split.load_marks()
        in_table = {int(c) for c in table.get("outfits", {})} | {e.get("character")
                                                                 for e in table.get("recipes", {}).values()}
        with_recipes = {s["source"]["character"] for s in recipes}
        folder = free_name(os.path.join(self.cache, "plans"), self.stamp)
        plans, self.plan_reports, self.plan_failures = [], {}, []
        for c in sorted((in_table & with_recipes) | set(by_character)):
            out = os.path.join(folder, str(c))
            try:
                if c in in_table:
                    plan, blobs = split.plan_character(table, c, by_character.get(c, {}), marks,
                                                       self.pivot_rows.get(c), out_dir=out)
                else:
                    plan, blobs = split.plan_whole(c, by_character[c], self.pivot_rows.get(c), out_dir=out)
            except ValueError as e:
                self.plan_failures.append({"character": c, "reason": str(e)})
                self.say("character %d: not planned (%s)" % (c, e))
                continue
            path = split.write_plan(plan, blobs, out)
            with open(path, encoding="utf-8") as f:
                plans.append(json.load(f))
            self.plan_reports[c] = {"plan": path, "report": plan["report"]}
        self.plans_folder = folder
        return plans

    # 10
    def swap(self):
        """M, C out, N in, M removed; a failure leaves a state step 3 completes (s5_check S3)."""
        step = "writing %s" % self.M
        temp = self.M + ".tmp%d" % os.getpid()
        try:
            with open(temp, "wb") as f:
                f.write((_sha1_file(os.path.join(self.N, "manifest.txt")) + "\n").encode("ascii"))
            try:
                _rename(temp, self.M)
            finally:
                if os.path.lexists(temp):
                    _remove(temp)
            self.archived = None
            if os.path.isdir(self.C):
                dest = free_name(self.old, "doa2u-" + self.stamp)
                step = "moving %s to %s" % (self.C, dest)
                _rename(self.C, dest)
                self.archived = dest
                self.act("%s moved to %s (the previous library)" % (self.C, dest))
            step = "renaming %s to %s" % (self.N, self.C)
            _rename(self.N, self.C)
            self.act("%s renamed to %s" % (self.N, self.C))
            step = "removing %s" % self.M
            _remove(self.M)
        except OSError as e:
            raise ImportRefused(self.ud, "the swap stopped while %s (%s); the next run completes it" % (step, e))

    def cache_bytes(self):
        total = 0
        for folder, _, files in os.walk(self.cache):
            for name in files:
                try:
                    total += os.path.getsize(os.path.join(folder, name))
                except OSError:
                    pass
        return total

    def run(self):
        self.inputs()
        self.process_check()
        with _Lock(os.path.join(self.work, "doa2u.lock")):
            self.leftovers()
            self.round_trip()
            recipes, left_out = convert.build_recipes(os.path.join(self.engine, "_internal", "data"))
            table = split.load_table()
            self.pivots(recipes)
            self.conversions(recipes, left_out, table)
            by_character = self.converted(recipes)
            plans = self.plans(recipes, by_character, table)
            lib = library.build(plans, self.N)
            if lib["outfits"] == 0:
                raise ImportRefused(self.N, "no outfit survived: the old costumes/doa2u is kept")
            self.swap()
            return self.finish(recipes, left_out, lib)

    def finish(self, recipes, left_out, lib):
        report = {
            "format": 1, "stamp": self.stamp,
            "inputs": {"user_data": self.ud, "engine": os.path.abspath(self.engine),
                       "game": os.path.abspath(self.game), "doa2u": os.path.abspath(self.doa2u), "xbe": self.xbe,
                       "cache": self.cache, "expected": self.expected},
            "guards": GUARDS["nt" if os.name == "nt" else "posix"],
            "state_actions": [a for a in self.actions if not a.startswith(self.C + " moved to")
                              and a != "%s renamed to %s" % (self.N, self.C)],
            "swap_actions": [a for a in self.actions if a.startswith(self.C + " moved to")
                             or a == "%s renamed to %s" % (self.N, self.C)],
            "recipes": len(recipes), "left_out_recipes": list(left_out),
            "no_eyes": self.no_eyes, "editor_sources_missing": self.sources_missing,
            "conversions": {route: {"report": os.path.join(self.cache, route, "conversion-report.json"),
                                    "totals": self.reports[route]["totals"]} for route in ("editor", "pivot")},
            "failed": self.failed, "skipped": self.skipped,
            "plans_folder": self.plans_folder, "plans": self.plan_reports, "plan_failures": self.plan_failures,
            "library": lib, "folder": self.C, "archived_previous": self.archived,
            "cache_bytes": self.cache_bytes(), "seconds": round(time.monotonic() - self.started, 1)}
        path = free_name(self.work, "doa2u-import-" + self.stamp, ".json")
        report["report_path"] = path
        temp = path + ".tmp%d" % os.getpid()
        with open(temp, "w", encoding="utf-8") as f:
            json.dump(report, f, indent=1, sort_keys=True, default=str)
            f.write("\n")
        os.replace(temp, path)
        self.summary(report)
        return report

    def summary(self, report):
        lib = report["library"]
        self.say("outfits per character: " + ", ".join("%s: %d" % (c, v["outfits"])
                                                       for c, v in sorted(lib["per_character"].items())))
        self.say("outfits written: %d, parts %d, files %d" % (lib["outfits"], lib["parts"], lib["files"]))
        for o in lib["left_out"]:
            self.say("left out: %s/%s: %s" % (o["character"], o["label"], o["reason"]))
        for e in report["failed"] + report["skipped"]:
            self.say("not converted: %s (%s): %s" % (e["asset"], e["route"], e["reason"]))
        if report["archived_previous"]:
            self.say("previous library: %s" % report["archived_previous"])
        self.say("cache: %s (%d bytes)" % (self.cache, report["cache_bytes"]))
        self.say("costumes/doa2u: %s" % self.C)
        self.say("report: %s" % report["report_path"])


def run_import(user_data, *, engine_dir, game_dir, doa2u_dir, cache=None, expected=None, clock=None,
               game_running=None, convert_fn=None) -> dict:
    """Import every DOA2U costume into <user_data>/costumes/doa2u (the steps in the module docstring) and return the
    report (also written to <ud>/costumes_work/doa2u-import-<stamp>.json). cache: default <ud>/costumes_work/
    doa2u-cache; expected: the expected-hash list (default the package's data/expected_outputs.json; absent = no
    known copy). Test seams: clock() -> datetime (default local time), game_running() -> bool (default the tasklist /
    ps check), convert_fn (default convert.convert). Raises ImportRefused on every refusal or failure."""
    return _Run(user_data, engine_dir, game_dir, doa2u_dir, cache, expected, clock, game_running, convert_fn).run()
