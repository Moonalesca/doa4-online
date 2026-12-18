"""The conversion driver (DOA2U phase 2, Part D, Task 11): runs the DOA4 Character Editor's own conversion
(`_internal/worker.py --build`, third-party code, read-only here) once per DOA2U recipe and reports.

Rules (plan Task 11, ledger Q11.1-Q11.6, s5_check B1-N5):
- one `--build` per recipe, never a shared group run, at most 2 at once (catalog.py MAX_CONVERSIONS);
- the command is build_import's (assets.py:115): `<engine>/_internal/python/python.exe -B <engine>/_internal/worker.py
  --build <attempt>/recipe-input.json --output <attempt>/build`, with no -I; isolation comes from the environment as
  runtime_environment() makes it (assets.py:15-26), plus DOA4_EDITOR_EXE and DOA4_EDITOR_CACHE; cwd = `_internal`,
  no console window, stdout and stderr into `<attempt>/import.log` (assets.py:34-38);
- recipe-input.json = the recipe record plus the four keys build_import adds (assets.py:108-111), with
  source_executable = the path check_doa2u returned (ruled; build_import would pass the unrestored xbe);
- every attempt gets a new folder `<cache>/<asset>-<n>-<uuid8>/`, refused unless it lies strictly under the cache and
  does not exist yet (editor_paths.py:37-39; the worker makes `build` itself, worker.py:186);
- ok = exit 0 AND build/runtime/package.json with upper_arm_frame "whole_arm" AND <target>.tpr, .cat and
  doa2u-surface.bin (assets.py:119-121, catalog.py:172);
- a failure is retried once in a fresh folder (P2.4 b, P3.3 c); a mismatch with the known copy is re-converted once and
  then reported "differs from the known copy" and still written (design G8); at most 3 runs per recipe;
- ein05 runs once: a failure is the named skip "ein05: skipped (known editor failure)" (Q11.3);
- a timeout ends the whole process tree (taskkill /T /F) and counts as a failure.
A worker crash is a recipe failure, never an exception out of the driver; refusals of the inputs are ImportRefused.
"""
import collections
import concurrent.futures
import copy
import hashlib
import json
import math
import os
import re
import signal
import subprocess
import threading
import time
import uuid

from . import DATA_DIR, ImportRefused, sources
from . import reuse as _reuse
from .split import PIVOT_CHARACTERS, ROUTES
from .worker_pool import WorkerPool

MAX_PARALLEL = 2      # the default and the cap without --from-game (the editor's MAX_CONVERSIONS; plan-check B3)
# The --from-game slot rule (one-pick spec 4.7a, plan-check S14, Task 0's measurement, ruling R1): slots =
# max(1, min(cores - CORE_RESERVE, floor(free RAM x RAM_SHARE / WORKER_PEAK), MAX_SLOTS)); free RAM in bytes.
MAX_SLOTS = 16
WORKER_PEAK = 320 * 1024 * 1024
CORE_RESERVE = 1
RAM_SHARE = 0.6
EIN05 = "ein05"
EIN05_SKIP = "ein05: skipped (known editor failure)"
EIN05_PASSED = "ein05: converted (the known editor failure did not occur)"
ARCHIVE_COSTUMES = ("hel09", "tin11")  # P2.4 c: real costumes outside the menu
LEFT_OUT = "left out (not a costume, P2.4 c)"
ARCHIVES = ("datadvd", "datahdd", "datahdd2")
SAME = "same as the known copy"
DIFFERS = "differs from the known copy"
NO_KNOWN_COPY = "no known copy: comparison not made"
LOG_TAIL = 15  # cli.py:28 prints the last 15 lines of a failing step's log
DROP_ENV = ("PYTHONPATH", "PYTHONHOME", "DOA4_EDITOR_AFS_OWNER")
BLAS_THREAD_ENV = ("OPENBLAS_NUM_THREADS", "OMP_NUM_THREADS", "MKL_NUM_THREADS", "NUMEXPR_NUM_THREADS")
NO_WINDOW = getattr(subprocess, "CREATE_NO_WINDOW", 0)
_BIN = re.compile(r"runtime/doa2u-[^/]+\.bin\Z")
PYTHON_FLAGS = ("-X", "utf8", "-E", "-s", "-B")  # issue #30: match parent isolation (-E ignores Windows PythonPath)
EDITOR_WORKER = os.path.join(os.path.dirname(os.path.abspath(__file__)), "editor_worker.py")
PIVOT_WORKER = os.path.join(os.path.dirname(os.path.abspath(__file__)), "pivot_worker.py")
BATCH_WORKER = os.path.join(os.path.dirname(os.path.abspath(__file__)), "batch_worker.py")
ALT_WORKER = os.path.join(os.path.dirname(os.path.abspath(__file__)), "alt_worker.py")   # fix 2b P4
ALTERNATE_ASSETS = os.path.join(DATA_DIR, "alternate_assets.json")                       # fix 2b P5
SOLID_WORKER = os.path.join(os.path.dirname(os.path.abspath(__file__)), "solid_worker.py")   # fix 3 P2
SOLID_ASSETS = os.path.join(DATA_DIR, "solid_assets.json")                                # fix 3 P3
_HEX64 = re.compile(r"[0-9a-fA-F]{64}\Z")


# ------------------------------------------------------------------------------------------------------------ slots
def slot_count(cores: int, free_ram: int, worker_peak: int) -> int:
    """The number of conversions run at once under --from-game (module constants above)."""
    return max(1, min(cores - CORE_RESERVE, math.floor(free_ram * RAM_SHARE / worker_peak), MAX_SLOTS))


def _free_ram_linux(meminfo_path="/proc/meminfo") -> int:
    """Parse Linux /proc/meminfo for available physical RAM in bytes."""
    values = {}
    with open(meminfo_path, encoding="ascii", errors="replace") as f:
        for line in f:
            parts = line.split()
            if len(parts) >= 2 and parts[0].endswith(":"):
                try:
                    values[parts[0][:-1]] = int(parts[1]) * 1024
                except ValueError:
                    pass
    if "MemAvailable" in values:
        return values["MemAvailable"]
    if "MemFree" in values:
        return values["MemFree"] + values.get("Cached", 0) + values.get("Buffers", 0)
    raise OSError("MemAvailable/MemFree not found in " + meminfo_path)


def free_ram() -> int:
    """Available physical RAM in bytes (GlobalMemoryStatusEx on Windows, /proc/meminfo on Linux)."""
    if os.name != "nt":
        return _free_ram_linux()
    import ctypes

    class MemoryStatusEx(ctypes.Structure):   # MEMORYSTATUSEX (sysinfoapi.h): two DWORDs, seven DWORDLONGs
        _fields_ = [("dwLength", ctypes.c_uint32), ("dwMemoryLoad", ctypes.c_uint32)] + [
            (name, ctypes.c_uint64) for name in ("ullTotalPhys", "ullAvailPhys", "ullTotalPageFile", "ullAvailPageFile",
                                                 "ullTotalVirtual", "ullAvailVirtual", "ullAvailExtendedVirtual")]
    status = MemoryStatusEx()
    status.dwLength = ctypes.sizeof(MemoryStatusEx)
    if not ctypes.windll.kernel32.GlobalMemoryStatusEx(ctypes.byref(status)):
        raise OSError("GlobalMemoryStatusEx failed")
    return int(status.ullAvailPhys)


def _find_engine_python(internal: str) -> str:
    """Locate the bundled Python interpreter under `<engine>/_internal/python` (Windows or POSIX)."""
    override = os.environ.get("DOA4_IMPORTER_PYTHON")
    if override and os.path.isfile(override):
        return os.path.abspath(override)
    py_root = os.path.join(internal, "python")
    if os.name == "nt":
        candidates = (os.path.join(py_root, "python.exe"),)
    else:
        candidates = (
            os.path.join(py_root, "bin", "python3"),
            os.path.join(py_root, "bin", "python"),
            os.path.join(py_root, "python3"),
            os.path.join(py_root, "python"),
            os.path.join(py_root, "python.exe"),
        )
    for cand in candidates:
        if os.path.isfile(cand):
            return cand
    return candidates[0]


def machine():
    """(os.cpu_count(), free_ram()): the slot rule's two readings; falls back safely if free_ram() fails."""
    cores = os.cpu_count() or 1
    try:
        return cores, free_ram()
    except (OSError, RuntimeError):
        return cores, 0


# ---------------------------------------------------------------------------------------------------------- recipes
def build_recipes(data_dir):
    """(recipes, left_out): the 251 records of doa2u-recipes.json in file order, then the Archive recipes for hel09 and
    tin11 built as catalog.source_models builds Archive groups (catalog.py:103-128); every other Archive pair is
    listed in left_out."""
    with open(os.path.join(data_dir, "doa2u-recipes.json"), encoding="utf-8") as f:
        specs = json.load(f)
    inventory_path = os.path.join(data_dir, "source-inventory.json")
    with open(inventory_path, encoding="utf-8") as f:
        inventory = json.load(f)
    recipes = [copy.deepcopy(s) for s in specs]
    left_out = []
    built = set()
    for character in sorted({s["source"]["character"] for s in specs}):
        rows = sorted((s for s in specs if s["source"]["character"] == character),
                      key=lambda s: (s["source"]["menu_costume"], s["source"].get("menu_variant", 1)))
        prefixes = {s["source"]["asset"][:3] for s in rows}
        used = {s["source"]["asset"] for s in rows}
        pairs = {}
        for item in inventory:
            stem, _, suffix = item.get("name", "").rpartition(".")
            if stem[:3] not in prefixes or suffix not in ("xpr", "cat") or stem in used:
                continue
            pairs.setdefault((item["archive"], stem), {})[suffix] = item
        for (archive, asset), pair in sorted(pairs.items()):
            if set(pair) != {"xpr", "cat"}:
                continue
            archive_name = os.path.splitext(os.path.basename(archive))[0]
            if archive_name not in ARCHIVES:
                continue
            if asset not in ARCHIVE_COSTUMES:
                left_out.append(dict(asset=asset, character=character, archive=archive_name, reason=LEFT_OUT))
                continue
            spec = copy.deepcopy(rows[0])
            spec["source"] = dict(asset=asset, character=character, internal_index=None,
                                  archive_entries=[dict(archive=ARCHIVES.index(archive_name),
                                                        entry=pair[suffix]["index"]) for suffix in ("xpr", "cat")])
            spec["visual_description"] = "%s from %s; not in the enabled costume menu." % (asset, archive_name)
            recipes.append(spec)
            built.add(asset)
    missing = [a for a in ARCHIVE_COSTUMES if a not in built]
    if missing:
        raise ImportRefused(inventory_path, "has no archive pair for " + ", ".join(missing))
    return recipes, left_out


def recipe_input(spec, *, source_directory, game_dir, source_executable):
    """The recipe record plus exactly the four keys build_import adds (assets.py:108-111), in its order."""
    out = dict(copy.deepcopy(spec), source_directory=source_directory, upper_arm_frame="whole_arm")
    out["game_directory"] = os.path.abspath(game_dir)
    out["source_executable"] = os.path.abspath(source_executable)
    return out


# ---------------------------------------------------------------------------------------------------------- process
def default_worker_command(python, worker_py):
    """Isolated editor-route command prefix (issue #30): runs editor_worker.py with -X utf8 -E -s -B so both the
    worker and every grandchild step spawned by engine.zip's cli.script ignore Windows Registry PythonPath / PYTHON*;
    worker_py is unused (editor_worker finds _internal from the interpreter, as pivot_worker does)."""
    return [python, *PYTHON_FLAGS, EDITOR_WORKER]


def default_pivot_command(python, worker_py):
    """The eye pivot route's prefix (Task 12b Q12b.8): our wrapper in place of the editor's bootstrap, same python and
    arguments; worker_py is unused (the wrapper finds _internal from the interpreter)."""
    return [python, *PYTHON_FLAGS, PIVOT_WORKER]


def default_alternate_command(python, worker_py, base):
    """Fix 2b P6: the prefix of a job whose asset is on the alternate-binding list: alt_worker.py in top mode over the
    job's route `base` ('editor' | 'pivot'; P4), same python; worker_py is unused (the wrapper finds _internal from the
    interpreter, as pivot_worker.py does)."""
    return [python, *PYTHON_FLAGS, ALT_WORKER, "--alt-base", base]


def default_solid_command(python, worker_py, base):
    """Fix 3 P4: the prefix of a job whose asset is on the solid-material list: solid_worker.py in top mode over the
    job's route `base` (always 'editor': convert refuses a solid job on the pivot route, and solid_worker.py refuses
    base pivot itself), same python; worker_py is unused, as for default_alternate_command."""
    return [python, *PYTHON_FLAGS, SOLID_WORKER, "--alt-base", base]


def default_batch_command(python, worker_py=None):
    """Persistent batch worker command prefix: runs batch_worker.py --serve with isolated Python flags."""
    return [python, *PYTHON_FLAGS, BATCH_WORKER, "--serve"]


_DEFAULT_WORKER_COMMAND = default_worker_command
_DEFAULT_PIVOT_COMMAND = default_pivot_command
_DEFAULT_ALTERNATE_COMMAND = default_alternate_command
_DEFAULT_SOLID_COMMAND = default_solid_command


ALT_LIST = "the alternate-binding list"
SOLID_LIST = "the solid-material list"


def _load_asset_names(path, what):
    """The asset names of a {"format": 1, "note": ..., "assets": [sorted asset names]} list file as a frozenset; every
    refusal is ImportRefused(path, <what> ...) (load_alternate_assets' rules, fix 2b P5; fix 3 P3 / ruling F3-R8)."""
    try:
        with open(path, "rb") as f:
            data = f.read()
    except OSError as e:
        raise ImportRefused(path, "%s cannot be read (%s)" % (what, e))
    try:
        value = json.loads(data.decode("utf-8"))
    except ValueError as e:   # UnicodeDecodeError included
        raise ImportRefused(path, "%s does not parse (%s)" % (what, e))
    if not isinstance(value, dict):
        raise ImportRefused(path, '%s is not {"format": 1, "note": ..., "assets": [sorted asset names]}' % what)
    if type(value.get("format")) is not int or value["format"] != 1:
        raise ImportRefused(path, "%s is format %s, not 1" % (what, json.dumps(value.get("format"))))
    assets = value.get("assets")
    if not isinstance(assets, list) or not all(isinstance(a, str) for a in assets):
        raise ImportRefused(path, '%s: "assets" is not a list of asset names' % what)
    if assets != sorted(set(assets)):
        raise ImportRefused(path, '%s: "assets" is not sorted without repeats' % what)
    if not assets:   # review Minor 3: an empty list would silently read as "no listed asset"
        raise ImportRefused(path, "%s lists no assets" % what)
    return frozenset(assets)


def load_alternate_assets(path=None):
    """Fix 2b P5: the asset names of data/alternate_assets.json (`path`, default ALTERNATE_ASSETS) as a frozenset:
    the assets with an alternate chain binding, which convert() runs through alt_worker.py. The file is {"format": 1,
    "note": ..., "assets": [sorted asset names]}. A missing or unreadable file, one that does not parse, another shape
    or format, assets that are not a sorted list of names without repeats, and an empty list are ImportRefused naming
    the file: a broken list must never read as empty (that would silently leave every hair layer stiff)."""
    return _load_asset_names(ALTERNATE_ASSETS if path is None else path, ALT_LIST)


def load_solid_assets(path=None):
    """Fix 3 P3: the asset names of data/solid_assets.json (`path`, default SOLID_ASSETS) as a frozenset: the assets
    with a direct-route material that DOA2U draws solid, which convert() runs through solid_worker.py. Same shape and
    refusals as load_alternate_assets (ruling F3-R8), each naming the solid-material list: a broken list must never
    read as empty (that would silently convert those assets the old way)."""
    return _load_asset_names(SOLID_ASSETS if path is None else path, SOLID_LIST)


def route_for(character, route=None):
    """'pivot' for a character the editor moves the eyes of (split.PIVOT_CHARACTERS, plan :46), else 'editor' (the
    Task 11 command, unchanged); `route` forces one route for a whole call (controls, sibling caches)."""
    if route is None:
        return "pivot" if character in PIVOT_CHARACTERS else "editor"
    if route not in ROUTES:
        raise ImportRefused("route=%r" % (route,), "is not 'editor' or 'pivot'")
    return route


def worker_environment(base, *, editor_exe, cache_dir):
    """runtime_environment() (assets.py:15-26) plus the editor's two keys and single-thread BLAS pins. Names are
    matched case-insensitively, as Windows reads them."""
    overrides = ("DOA4_EDITOR_EXE", "DOA4_EDITOR_CACHE", "PYTHONNOUSERSITE", "PYTHONUTF8") + BLAS_THREAD_ENV
    env = {k: v for k, v in base.items() if k.upper() not in DROP_ENV + overrides}
    env.update(DOA4_EDITOR_EXE=editor_exe, DOA4_EDITOR_CACHE=cache_dir, PYTHONNOUSERSITE="1", PYTHONUTF8="1")
    for name in BLAS_THREAD_ENV:
        env[name] = "1"
    return env


def _attempt_dir(cache, asset, n):
    return os.path.join(cache, "%s-%d-%s" % (asset, n, uuid.uuid4().hex[:8]))


def check_attempt_dir(folder, cache):
    """Refuse unless `folder` resolves strictly under `cache` and does not exist yet (editor_paths.py:37-39)."""
    real, root = os.path.normcase(os.path.realpath(folder)), os.path.normcase(os.path.realpath(cache))
    if real == root:
        raise ImportRefused(folder, "is the cache folder itself")
    try:
        inside = os.path.commonpath([real, root]) == root
    except ValueError:  # another drive
        inside = False
    if not inside:
        raise ImportRefused(folder, "is not inside the cache folder " + cache)
    if os.path.lexists(folder):
        raise ImportRefused(folder, "already exists (each attempt needs a fresh folder)")


def _end_tree(proc):
    """End the worker and its native-probe grandchildren (killing python alone leaves them running)."""
    if os.name == "nt":
        try:
            subprocess.run(["taskkill", "/T", "/F", "/PID", str(proc.pid)], stdin=subprocess.DEVNULL,
                           stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL, creationflags=NO_WINDOW)
        except OSError:
            pass  # the kill below still ends the worker itself
    elif hasattr(os, "killpg"):
        try:
            os.killpg(proc.pid, signal.SIGKILL)
        except OSError:
            pass
    if proc.poll() is None:
        proc.kill()
    try:
        proc.wait(30)
    except subprocess.TimeoutExpired:
        pass


def _log_tail(log):
    try:
        with open(log, "rb") as f:
            text = f.read().decode("utf-8", "replace")
    except OSError as e:
        return "(import.log unreadable: %s)" % e
    return "\n".join(text.splitlines()[-LOG_TAIL:])


def _check_outputs(build, target):
    runtime = os.path.join(build, "runtime")
    package = os.path.join(runtime, "package.json")
    if not os.path.isfile(package):
        return "exit code 0 but %s is missing" % package
    try:
        with open(package, encoding="utf-8") as f:
            frame = json.load(f).get("upper_arm_frame")
    except (OSError, ValueError, AttributeError) as e:
        return "%s does not parse (%s)" % (package, e)
    if frame != "whole_arm":
        return "package.json upper_arm_frame is %r, not 'whole_arm'" % (frame,)
    for name in (target + ".tpr", target + ".cat", "doa2u-surface.bin"):
        if not os.path.isfile(os.path.join(runtime, name)):
            return "exit code 0 but %s is missing" % os.path.join(runtime, name)
    return None


def _run_attempt(job, folder):
    """One run in a fresh attempt folder: dict(folder, exit_code, seconds, reason) (reason None when ok)."""
    started = time.monotonic()
    run = dict(folder=folder, exit_code=None, seconds=0.0, reason=None, comparison=None)
    try:
        check_attempt_dir(folder, job["cache"])
        os.makedirs(folder)
        recipe_path = os.path.join(folder, "recipe-input.json")
        with open(recipe_path, "w", encoding="utf-8") as f:
            f.write(json.dumps(job["spec"], indent=2))
    except (ImportRefused, OSError) as e:
        run["reason"] = "could not prepare the attempt folder (%s)" % e
        run["seconds"] = time.monotonic() - started
        return run
    build, log = os.path.join(folder, "build"), os.path.join(folder, "import.log")
    if "pool" in job:
        req = {
            "recipe_path": recipe_path,
            "build_dir": build,
            "log_path": log,
            "route": job["route"],
            "alternate": bool(job.get("alternate", False)),
            "solid": bool(job.get("solid", False)),
            "skel_cache": job.get("skel_cache"),
        }
        exit_code, err = job["pool"].run(req, job["timeout"])
        run["exit_code"] = exit_code
        if exit_code is None:
            run["reason"] = err or "worker failed"
        elif exit_code != 0:
            has_log = os.path.isfile(log)
            tail = _log_tail(log) if has_log else ""
            logs_dir = os.path.join(build, "logs")
            if tail:
                if err and err not in tail:
                    run["reason"] = "worker exit code %d (%s); last lines of %s:\n%s\n(step logs: %s)" % (
                        exit_code, err, log, tail, logs_dir)
                else:
                    run["reason"] = "worker exit code %d; last lines of %s:\n%s\n(step logs: %s)" % (
                        exit_code, log, tail, logs_dir)
            elif err:
                run["reason"] = "worker exit code %d (%s)" % (exit_code, err)
            elif has_log:
                run["reason"] = "worker exit code %d; last lines of %s:\n%s\n(step logs: %s)" % (
                    exit_code, log, tail, logs_dir)
            else:
                run["reason"] = "worker exit code %d; %s missing (step logs: %s)" % (
                    exit_code, log, logs_dir)
        elif err is not None:
            run["reason"] = err
        else:
            run["reason"] = _check_outputs(build, job["target"])
        run["seconds"] = time.monotonic() - started
        return run

    argv = [*job["command"], "--build", recipe_path, "--output", build]
    try:
        with open(log, "wb") as out:
            try:
                if os.name == "nt":
                    extra = {"creationflags": NO_WINDOW}
                elif os.environ.get("DOA4_CHILD_JOB") == "1":
                    extra = {}
                else:
                    extra = {"start_new_session": True}
                proc = subprocess.Popen(argv, cwd=job["cwd"], env=job["env"], stdin=subprocess.DEVNULL, stdout=out,
                                        stderr=subprocess.STDOUT, **extra)
            except OSError as e:
                run["reason"] = "could not start the worker (%s)" % e
            else:
                try:
                    run["exit_code"] = proc.wait(job["timeout"])
                except subprocess.TimeoutExpired:
                    _end_tree(proc)
                    run["reason"] = "timeout after %g s" % job["timeout"]
    except OSError as e:
        run["reason"] = "could not write %s (%s)" % (log, e)
    if run["reason"] is None:
        if run["exit_code"] != 0:
            run["reason"] = "worker exit code %d; last lines of %s:\n%s\n(step logs: %s)" % (
                run["exit_code"], log, _log_tail(log), os.path.join(build, "logs"))
        else:
            run["reason"] = _check_outputs(build, job["target"])
    run["seconds"] = time.monotonic() - started
    return run


# ------------------------------------------------------------------------------------------------------- comparison
EXPECTED_SHAPE = 'the expected-hash list is not {"format": 2, "outputs": {asset: {route: {path: sha256}}}}'


def load_expected(expected):
    """{(asset, route): {relative path: sha256}} from a format 2 list `{"format": 2, "outputs": {asset: {route: {rel:
    sha256}}}}` (Task 13b Q13b.7, ledger Q13.10), or {} when `expected` is None or absent (Q0.5). No format, format 1
    or any other value, a route other than editor / pivot and a value that is not 64 hex digits are refused by name."""
    if expected is None or not os.path.isfile(expected):
        return {}
    try:
        with open(expected, encoding="utf-8") as f:
            value = json.load(f)
    except (OSError, ValueError) as e:
        raise ImportRefused(expected, "the expected-hash list does not parse (%s)" % e)
    if not isinstance(value, dict):
        raise ImportRefused(expected, EXPECTED_SHAPE)
    if "format" not in value:
        raise ImportRefused(expected, 'the expected-hash list has no "format": 2')
    if type(value["format"]) is not int or value["format"] != 2:
        raise ImportRefused(expected, "the expected-hash list is format %s, not 2" % json.dumps(value["format"]))
    outputs = value.get("outputs")
    if not isinstance(outputs, dict) or not all(
            isinstance(routes, dict) and all(isinstance(listed, dict) for listed in routes.values())
            for routes in outputs.values()):
        raise ImportRefused(expected, EXPECTED_SHAPE)
    out = {}
    for asset in sorted(outputs):  # fix round 1 (M4): 64 hex digits, compared lower-case
        for route in sorted(outputs[asset]):
            if route not in ROUTES:
                raise ImportRefused(expected, "%s: route '%s' is not 'editor' or 'pivot'" % (asset, route))
            listed = out[(asset, route)] = {}
            for rel in sorted(outputs[asset][route]):
                digest = outputs[asset][route][rel]
                if not isinstance(digest, str) or not _HEX64.match(digest):
                    raise ImportRefused(expected, "%s %s %s: not a SHA-256 (64 hex digits) in the expected-hash list"
                                        % (asset, route, rel))
                listed[rel] = digest.lower()
    return out


def write_expected(reports, path):
    """Write the format 2 expected-hash list at `path` (temporary name, then rename; sorted keys) from convert()
    reports: every entry with status `ok`, keyed (asset, entry route), the SHA-256 of each output file read now, rel
    paths as output_files names them (the entry's `outputs`). An ok-differs, failed or skipped entry is not written
    and is returned named; an (asset, route) in the reports twice is refused by name. Returns {"written": [(asset,
    route)], "not_written": [{asset, route, status}]} (Q13b.7, s5_check B4)."""
    outputs, seen, written, not_written = {}, set(), [], []
    for report in reports:
        for e in report["recipes"]:
            key = (e["asset"], e["route"])
            if key in seen:
                raise ImportRefused(path, "%s %s is in the reports twice" % key)
            seen.add(key)
            if e["status"] != "ok":
                not_written.append({"asset": e["asset"], "route": e["route"], "status": e["status"]})
                continue
            outputs.setdefault(e["asset"], {})[e["route"]] = {rel: _sha256(p) for rel, p in sorted(e["outputs"].items())}
            written.append(key)
    temp = path + ".tmp%d" % os.getpid()
    try:
        with open(temp, "w", encoding="utf-8") as f:
            json.dump({"format": 2, "outputs": outputs}, f, indent=1, sort_keys=True)
            f.write("\n")
        os.replace(temp, path)
    finally:
        if os.path.exists(temp):
            os.remove(temp)
    return {"written": sorted(written), "not_written": not_written}


def _sha256(path):
    h = hashlib.sha256()
    with open(path, "rb") as f:
        for chunk in iter(lambda: f.read(1 << 20), b""):
            h.update(chunk)
    return h.hexdigest()


def output_files(build, target):
    """{relative path: absolute path} of the files the library output uses: runtime/<target>.tpr, .cat and
    runtime/doa2u-*.bin (Q11.4 as amended by S4). package.json and everything outside runtime/ are never in it."""
    runtime = os.path.join(build, "runtime")
    names = [n for n in (target + ".tpr", target + ".cat") if os.path.isfile(os.path.join(runtime, n))]
    if os.path.isdir(runtime):
        names += sorted(n for n in os.listdir(runtime)
                        if _BIN.match("runtime/" + n) and os.path.isfile(os.path.join(runtime, n)))
    return {"runtime/" + n: os.path.join(runtime, n) for n in names}


def compare(build, target, listed):
    """dict(result, differing, ignored) against one asset's list (None: no known copy)."""
    if listed is None:
        return dict(result=NO_KNOWN_COPY, differing=[], ignored=[])
    keep = {"runtime/%s.tpr" % target, "runtime/%s.cat" % target}

    def whitelisted(rel):
        return rel in keep or bool(_BIN.match(rel))

    actual = {rel: _sha256(path) for rel, path in output_files(build, target).items()}
    ignored = sorted(rel for rel in listed if not whitelisted(rel))
    paths = set(actual) | {rel for rel in listed if whitelisted(rel)}
    differing = sorted(rel for rel in paths if actual.get(rel) != listed.get(rel))
    return dict(result=DIFFERS if differing else SAME, differing=differing, ignored=ignored)


# ----------------------------------------------------------------------------------------------------------- driver
def _reused_entry(job):
    """The entry served from the store (one-pick Task 2, R2), or None: the store's entry for the job's key must verify,
    hold an ok or ok-differs conversion and have been compared against the same known-copy list as this job's (so its
    comparison still holds). No attempt folder is made and no worker starts."""
    hit = job["store"].get(job["key"])
    if hit is None or hit["status"] not in ("ok", "ok-differs") or hit["listed"] != job["listed"]:
        return None
    return dict(asset=job["asset"], character=job["character"], target=job["target"], route=job["route"],
                status=hit["status"], attempts=0, seconds=0.0, build=job["store"].folder(job["key"]),
                outputs=hit["outputs"], comparison=hit["comparison"], reason=None, note=hit["note"], runs=[],
                key=job["key"], reused=True, stored=True, reuse_note=None)


def _store_and_clean(job, entry, runs):
    """R2 + R3 (S11, S12): put the chosen conversion's outputs into the store, then clean every converted attempt of the
    job down to its outputs (Task 0's KEEP files stay until library.build ends; the importer removes them after). A
    store failure never fails the recipe: the entry says so and its attempt folders stay whole. Failed attempts are
    never cleaned."""
    try:
        key = job.get("key")
        if key is None and job.get("key_fn") is not None:
            key = job["key_fn"]()
            job["key"] = key
            entry["key"] = key
        job["store"].put(key, entry["outputs"], status=entry["status"], comparison=entry["comparison"],
                         listed=job["listed"], note=entry["note"])
    except (OSError, ValueError, ImportRefused) as e:
        entry["reuse_note"] = "not stored (%s: %s)" % (type(e).__name__, e)
        return
    entry["stored"] = True
    for run in runs:
        if run["reason"] is None:
            try:
                _reuse.clean_attempt(run["folder"], run["outputs"])
            except OSError as e:
                entry["reuse_note"] = "stored; %s not cleaned (%s)" % (run["folder"], e)


def _convert_one(job):
    if job.get("store") is not None and not job.get("store_empty"):
        served = _reused_entry(job)
        if served is not None:
            return served
    ein05 = job["asset"] == EIN05
    failures_allowed, reconversions_allowed = (1, 0) if ein05 else (2, 1)
    runs, failed, reconverted, chosen = [], 0, 0, None
    while True:
        folder = _attempt_dir(job["cache"], job["asset"], len(runs) + 1)
        try:
            run = _run_attempt(job, folder)
        except Exception as e:  # fix round 1 (I1): a driver-side error is this recipe's failure, never the run's
            run = dict(folder=folder, exit_code=None, seconds=0.0, reason="driver error (%s: %s)" % (type(e).__name__, e),
                       comparison=None)
        runs.append(run)
        if run["reason"] is None:
            build = os.path.join(run["folder"], "build")
            try:
                run["comparison"] = compare(build, job["target"], job["listed"])
                run["outputs"] = output_files(build, job["target"])
            except Exception as e:  # I1: reading what the worker left (a sharing violation, a vanished file)
                run["reason"] = "could not read the outputs (%s: %s)" % (type(e).__name__, e)
                run["comparison"] = None
        if run["reason"] is not None:
            failed += 1
            if failed < failures_allowed:
                continue
            break
        chosen = run
        if run["comparison"]["result"] == DIFFERS and reconverted < reconversions_allowed:
            reconverted += 1
            continue
        break
    entry = dict(asset=job["asset"], character=job["character"], target=job["target"], route=job["route"], status=None,
                 attempts=len(runs), seconds=sum(r["seconds"] for r in runs), build=None, outputs={},
                 comparison=None, reason=None, note=None, runs=runs)
    if job.get("store") is not None:
        entry.update(key=job["key"], reused=False, stored=False, reuse_note=None)
    if chosen is None:
        if ein05:
            entry.update(status="skipped", reason=EIN05_SKIP)
        else:
            entry.update(status="failed", reason="failed twice: " + "; ".join(
                "attempt %d: %s" % (i, r["reason"]) for i, r in enumerate(runs, 1)))
        return entry
    build = os.path.join(chosen["folder"], "build")
    entry.update(status="ok-differs" if chosen["comparison"]["result"] == DIFFERS else "ok", build=build,
                 outputs=chosen["outputs"], comparison=chosen["comparison"],
                 note=EIN05_PASSED if ein05 else None)
    if job.get("store") is not None:
        _store_and_clean(job, entry, runs)
    return entry


def _validate_conversion_inputs(*, engine_dir, game_dir, doa2u_dir, source_executable, expected,
                                max_parallel, slot_cap, doa4_pins):
    """Validate slot bounds, engine files, game/source inputs, and expected-hash list."""
    if not 1 <= slot_cap <= MAX_SLOTS:
        raise ImportRefused("slot_cap=%r" % (slot_cap,), "is not 1 to %d (MAX_SLOTS)" % MAX_SLOTS)
    if not 1 <= max_parallel <= slot_cap:
        raise ImportRefused("max_parallel=%r" % (max_parallel,),
                            "at most 2 conversions at once (the editor's MAX_CONVERSIONS)" if slot_cap == MAX_PARALLEL
                            else "at most %d conversions at once (the slot cap)" % slot_cap)
    engine = os.path.abspath(engine_dir)
    internal = os.path.join(engine, "_internal")
    editor_exe = os.path.join(engine, "DOA4CharacterEditor.exe")
    python = _find_engine_python(internal)
    worker_py = os.path.join(internal, "worker.py")
    for path in (python, worker_py):
        if not os.path.isfile(path):
            raise ImportRefused(path, "not found in the editor engine folder")
    sources.check_doa4(game_dir, doa4_pins)  # build_import identifies the game first (assets.py:106)
    source_directory = sources.resolve_doa2u_folder(doa2u_dir)
    if not os.path.isfile(source_executable):
        raise ImportRefused(source_executable, "not found (pass the path check_doa2u returned)")
    known = load_expected(expected)
    return internal, editor_exe, python, worker_py, source_directory, known


def _make_job_key_fn(reuse, commands):
    """Build cached reuse-key computation preserving route/alternate/solid command hashes."""
    command_hashes = {}
    hash_lock = threading.Lock()

    def job_key(spec, r, alternate, solid):
        cache_key = (r, alternate, solid)
        with hash_lock:
            cmd_h = command_hashes.get(cache_key)
            if cmd_h is None:   # once per (route, alternate, solid) per call
                base = _reuse.command_hash(commands[r])        # the route's script in every case, never a list prefix's
                if solid:
                    cmd_h = _reuse.solid_command_hash(base)
                else:
                    cmd_h = _reuse.alternate_command_hash(base) if alternate else base
                command_hashes[cache_key] = cmd_h
        return _reuse.key(spec, r, reuse["conversion_version"], reuse["engine_hashes"],
                          reuse["input_pins"] if reuse.get("input_pins") is not None else reuse["input_pins_future"].result(),
                          cmd_h)

    return job_key


def _build_route_jobs(recipes, *, route_fn, cache, internal, run_env, source_directory, game_dir,
                      source_executable, known, alternate_assets, solid_assets, commands,
                      alternates, solids, timeout, job_key, store_empty=False):
    """Validate per-route recipes upfront and construct conversion job dicts."""
    jobs, seen = [], set()
    for spec in recipes:
        asset = spec["source"]["asset"]
        if asset in seen:
            raise ImportRefused(asset, "appears twice in the recipe list")
        seen.add(asset)
        check_attempt_dir(_attempt_dir(cache, asset, 1), cache)
        r = route_fn(spec["source"]["character"])
        alternate = asset in alternate_assets
        solid = asset in solid_assets
        if solid and r != "editor":
            raise ImportRefused(asset, "is on %s, but its route is %s (solid_worker.py converts on the editor route "
                                       "only)" % (SOLID_LIST, r))
        if solid and r in solids:
            job_command = solids[r]
        elif alternate and r in alternates:
            job_command = alternates[r]
        else:
            job_command = commands[r]
        job = dict(
            asset=asset,
            character=spec["source"]["character"],
            target=spec["target"]["asset"],
            spec=recipe_input(spec, source_directory=source_directory, game_dir=game_dir,
                              source_executable=source_executable),
            listed=known.get((asset, r)),
            cache=cache,
            cwd=internal,
            env=run_env,
            route=r,
            alternate=alternate,
            solid=solid,
            command=job_command,
            timeout=timeout,
        )
        if job_key is not None:
            if store_empty:
                job.update(
                    store=job_key[0],
                    store_empty=True,
                    key=None,
                    key_fn=(lambda s=spec, rt=r, alt=alternate, sol=solid: job_key[1](s, rt, alt, sol)),
                )
            else:
                job.update(store=job_key[0], key=job_key[1](spec, r, alternate, solid))
        jobs.append(job)
    return jobs


def _execute_jobs(items, *, job_of, run_item, pooled, python, internal, run_env, skel_cache, max_parallel):
    """Execute scheduled items in a ThreadPoolExecutor, optionally backed by one shared WorkerPool."""
    if pooled:
        with WorkerPool(default_batch_command(python), cwd=internal, env=run_env, max_workers=max_parallel) as batch_pool:
            for item in items:
                job = job_of(item)
                job["pool"] = batch_pool
                job["skel_cache"] = skel_cache
            with concurrent.futures.ThreadPoolExecutor(max_workers=max_parallel) as executor:
                return list(executor.map(run_item, items))
    with concurrent.futures.ThreadPoolExecutor(max_workers=max_parallel) as executor:
        return list(executor.map(run_item, items))


def _build_and_write_report(cache, entries, *, game_dir, source_directory, source_executable, left_out, reuse):
    """Assemble a format-1 conversion report and atomically write <cache>/conversion-report.json."""
    statuses = [e["status"] for e in entries]
    per_character = {}
    for e in entries:
        if e["status"] in ("ok", "ok-differs"):
            key = str(e["character"])
            per_character[key] = per_character.get(key, 0) + 1
    totals = dict(attempted=len(entries), ok=statuses.count("ok"), ok_differs=statuses.count("ok-differs"),
                  failed=statuses.count("failed"), skipped=statuses.count("skipped"),
                  costumes=statuses.count("ok") + statuses.count("ok-differs"), costumes_per_character=per_character,
                  parts=None, underwear_bodies=None, knock_off_items=None, classified_by="Task 12")
    if reuse is not None:
        totals["reused"] = sum(1 for e in entries if e["reused"])
    report = dict(format=1, cache=cache, game_directory=os.path.abspath(game_dir), source_directory=source_directory,
                  source_executable=os.path.abspath(source_executable), recipes=entries,
                  left_out=list(left_out or []),
                  skips=[dict(asset=e["asset"], reason=e["reason"]) for e in entries if e["status"] == "skipped"],
                  failures=[dict(asset=e["asset"], reason=e["reason"]) for e in entries if e["status"] == "failed"],
                  totals=totals, report_write_error=None)
    path = os.path.join(cache, "conversion-report.json")
    temp = path + ".tmp%d" % os.getpid()
    try:
        with open(temp, "w", encoding="utf-8") as f:
            json.dump(report, f, indent=2)
        os.replace(temp, path)
    except OSError as e:  # fix round 1 (M1): no temp left behind, and the caller still gets every result
        try:
            if os.path.exists(temp):
                os.remove(temp)
        except OSError:
            pass
        report["report_write_error"] = "could not write %s (%s)" % (path, e)
    return report


def convert(recipes, *, engine_dir, cache_dir, game_dir, doa2u_dir, source_executable, worker_command=None,
            expected=None, max_parallel=MAX_PARALLEL, timeout=900, env=None, doa4_pins=None, left_out=None,
            pivot_command=None, route=None, slot_cap=MAX_PARALLEL, progress=None, reuse=None,
            alternate_assets=frozenset(), alternate_command=None, solid_assets=frozenset(), solid_command=None,
            use_pool=None):
    """Convert each recipe on its own; return the report (also written to <cache>/conversion-report.json).

    source_executable is check_doa2u's return value. worker_command(python, worker_py) -> argv prefix (tests put the
    fake in); without pivot_command(python, worker_py) it is the only command, every job's route is "editor" and
    route="pivot" is refused (fix round 1, review I1). Without either, a recipe
    of a character in split.PIVOT_CHARACTERS runs default_pivot_command, every other the Task 11 command; route
    ('editor' | 'pivot') forces one route for the whole call (Task 12b Q12b.8; a full import that needs both routes
    for one asset makes two calls into sibling caches). expected: a path or None. env: the base environment (default os.environ). doa4_pins: check_doa4's pins
    (default data/pins.json). left_out: build_recipes' second value, copied into the report. slot_cap: the highest
    max_parallel allowed (MAX_PARALLEL; --from-game passes MAX_SLOTS, plan-check B3). progress(entry): called on the
    worker thread after each job with its finished entry (one-pick S5). reuse (one-pick Task 2; the importer passes it
    under --from-game only): None (every recipe converts, and the report is as before), or dict(store=reuse.Store,
    conversion_version, engine_hashes, input_pins): each job's key is reuse.key over its build_recipes record, its
    route and the SHA-256 of its route's command script; a verified entry is served without starting the worker
    (entry reused=True, attempts 0), every other ok conversion is stored and its attempt folder cleaned; entries then
    carry key, reused, stored and reuse_note, and totals carry reused.
    alternate_assets (fix 2b P6; the importer passes load_alternate_assets()): a job whose asset is in it runs
    alternate_command(python, worker_py, <its route>) (default default_alternate_command; a caller that passes
    worker_command or pivot_command and no alternate_command keeps its own command there, as a fake has no alternate
    mode); its route field stays 'editor' / 'pivot', and its key's command hash is reuse.alternate_command_hash(<the
    route's command hash>). An unlisted job's command and key are as before.
    solid_assets (fix 3 P4; the importer passes load_solid_assets()): a job whose asset is in it runs
    solid_command(python, worker_py, <its route>) (default default_solid_command, under the same rule as the
    alternate default; every solid-listed asset is also on the alternate list, asserted by
    SolidWorkerTests.test_list_shape, and solid_worker always composes with alt_worker); its key's command hash is
    reuse.solid_command_hash(<the route's command hash>). A solid job on the pivot route is ImportRefused before any job
    starts. A job not in solid_assets keeps the command and key it had without it.
    use_pool: None auto-enables WorkerPool when no custom command seams are passed or patched; False forces legacy
    per-recipe subprocesses."""
    internal, editor_exe, python, worker_py, source_directory, known = _validate_conversion_inputs(
        engine_dir=engine_dir, game_dir=game_dir, doa2u_dir=doa2u_dir, source_executable=source_executable,
        expected=expected, max_parallel=max_parallel, slot_cap=slot_cap, doa4_pins=doa4_pins)
    cache = os.path.abspath(cache_dir)
    run_env = worker_environment(os.environ if env is None else env, editor_exe=editor_exe, cache_dir=cache)
    custom_command = (
        worker_command is not None
        or pivot_command is not None
        or alternate_command is not None
        or solid_command is not None
        or default_worker_command is not _DEFAULT_WORKER_COMMAND
        or default_pivot_command is not _DEFAULT_PIVOT_COMMAND
        or default_alternate_command is not _DEFAULT_ALTERNATE_COMMAND
        or default_solid_command is not _DEFAULT_SOLID_COMMAND
    )
    pooled = (not custom_command) if use_pool is None else bool(use_pool)

    command = list((worker_command or default_worker_command)(python, worker_py))
    # Fix round 1 (review I1): a job's route is the route of the command that runs it. A caller's worker_command
    # without a pivot_command is an editor-route command, so a pivot character run through it is recorded "editor"
    # (its body keeps the editor's eye shift and must never get an eyes file); forcing route "pivot" there is refused.
    if pivot_command is not None:
        commands = {"editor": command, "pivot": list(pivot_command(python, worker_py))}
    elif worker_command is not None:
        commands = {"editor": command}
    else:
        commands = {"editor": command, "pivot": list(default_pivot_command(python, worker_py))}
    if route is not None:
        route_for(None, route)   # refuses an unknown route before any job starts
        if route not in commands:
            raise ImportRefused("route='pivot'", "needs pivot_command when worker_command is given")

    # Fix 2b P6: the command of an alternate job (asset in alternate_assets): alt_worker.py over its route; None keeps
    # the route's command (job["listed"] is the known-copy entry, unrelated)
    if alternate_command is not None:
        alternate_for = alternate_command
    elif worker_command is None and pivot_command is None:
        alternate_for = default_alternate_command
    else:
        alternate_for = None
    alternates = {r: list(alternate_for(python, worker_py, r)) for r in commands} if alternate_for is not None else {}
    # Fix 3 P4: the command of a solid job (asset in solid_assets, also when it is in alternate_assets):
    # solid_worker.py over the editor route (a solid job on the pivot route is refused below); None keeps the
    # route's command, as for the alternate list
    if solid_command is not None:
        solid_for = solid_command
    elif worker_command is None and pivot_command is None:
        solid_for = default_solid_command
    else:
        solid_for = None
    solids = {"editor": list(solid_for(python, worker_py, "editor"))} if solid_for is not None else {}

    def job_route(character):
        r = route_for(character, route)
        return r if r in commands else "editor"

    job_key = (reuse["store"], _make_job_key_fn(reuse, commands)) if reuse is not None else None
    store_empty = bool(reuse.get("store_empty")) if reuse is not None else False
    jobs = _build_route_jobs(
        recipes, route_fn=job_route, cache=cache, internal=internal, run_env=run_env,
        source_directory=source_directory, game_dir=game_dir, source_executable=source_executable,
        known=known, alternate_assets=alternate_assets, solid_assets=solid_assets,
        commands=commands, alternates=alternates, solids=solids, timeout=timeout, job_key=job_key,
        store_empty=store_empty)
    os.makedirs(cache, exist_ok=True)

    def run_job(job):
        entry = _convert_one(job)
        if progress is not None:
            progress(entry)
        return entry

    entries = _execute_jobs(
        jobs, job_of=lambda j: j, run_item=run_job, pooled=pooled, python=python, internal=internal,
        run_env=run_env, skel_cache=os.path.join(cache, "_skeleton_cache"), max_parallel=max_parallel)

    return _build_and_write_report(cache, entries, game_dir=game_dir, source_directory=source_directory,
                                   source_executable=source_executable, left_out=left_out, reuse=reuse)


def convert_routes(route_recipes, *, engine_dir, cache_root, game_dir, doa2u_dir, source_executable, expected=None,
                   max_parallel=MAX_PARALLEL, timeout=900, env=None, doa4_pins=None, left_out=None,
                   slot_cap=MAX_PARALLEL, progress=None, reuse=None, alternate_assets=frozenset(),
                   solid_assets=frozenset(), use_pool=True) -> dict[str, dict]:
    """Convert both editor and pivot route recipe lists in one shared WorkerPool and ThreadPoolExecutor, writing
    <cache_root>/<route>/conversion-report.json for each route and preserving input recipe order."""
    internal, editor_exe, python, worker_py, source_directory, known = _validate_conversion_inputs(
        engine_dir=engine_dir, game_dir=game_dir, doa2u_dir=doa2u_dir, source_executable=source_executable,
        expected=expected, max_parallel=max_parallel, slot_cap=slot_cap, doa4_pins=doa4_pins)
    for r in route_recipes:
        route_for(None, r)

    cache_root_abs = os.path.abspath(cache_root)
    run_env = worker_environment(os.environ if env is None else env, editor_exe=editor_exe, cache_dir=cache_root_abs)
    commands = {
        "editor": list(default_worker_command(python, worker_py)),
        "pivot": list(default_pivot_command(python, worker_py)),
    }
    alternates = {r: list(default_alternate_command(python, worker_py, r)) for r in commands}
    solids = {"editor": list(default_solid_command(python, worker_py, "editor"))}
    job_key = (reuse["store"], _make_job_key_fn(reuse, commands)) if reuse is not None else None
    store_empty = bool(reuse.get("store_empty")) if reuse is not None else False

    route_caches = {}
    scheduled = []
    route_counts = {}
    for route_idx, (r, recipes) in enumerate(route_recipes.items()):
        route_cache = os.path.join(cache_root_abs, r)
        route_caches[r] = route_cache
        recipes_list = list(recipes)
        route_counts[r] = len(recipes_list)
        route_jobs = _build_route_jobs(
            recipes_list, route_fn=lambda _c, fixed=r: fixed, cache=route_cache, internal=internal,
            run_env=run_env, source_directory=source_directory, game_dir=game_dir,
            source_executable=source_executable, known=known, alternate_assets=alternate_assets,
            solid_assets=solid_assets, commands=commands, alternates=alternates, solids=solids,
            timeout=timeout, job_key=job_key, store_empty=store_empty)
        for idx, job in enumerate(route_jobs):
            scheduled.append((route_idx, r, idx, job))

    for route_cache in route_caches.values():
        os.makedirs(route_cache, exist_ok=True)

    char_counts = collections.Counter(item[3]["character"] for item in scheduled)
    ordered = sorted(
        scheduled,
        key=lambda item: (-char_counts[item[3]["character"]], item[3]["character"], item[0], item[2]),
    )
    entries_by_route = {r: [None] * count for r, count in route_counts.items()}

    def run_item(item):
        _, r, idx, job = item
        entry = _convert_one(job)
        if progress is not None:
            progress(entry)
        return r, idx, entry

    for r, idx, entry in _execute_jobs(
        ordered, job_of=lambda item: item[3], run_item=run_item, pooled=bool(use_pool), python=python,
        internal=internal, run_env=run_env, skel_cache=os.path.join(cache_root_abs, "_skeleton_cache"),
        max_parallel=max_parallel):
        entries_by_route[r][idx] = entry

    return {
        r: _build_and_write_report(
            route_caches[r],
            entries_by_route[r],
            game_dir=game_dir,
            source_directory=source_directory,
            source_executable=source_executable,
            left_out=left_out,
            reuse=reuse,
        )
        for r in route_recipes
    }
