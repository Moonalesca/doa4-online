"""Parallel DOA3-to-DOA4 conversion driver and route dispatcher. Standard library only."""
import concurrent.futures
import copy
import ctypes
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

from . import ImportRefused, doa3_native, sources
from . import reuse as _reuse
try:
    from ..doa2u_importer.worker_pool import WorkerPool
except ImportError:
    from doa2u_importer.worker_pool import WorkerPool

WORKER = os.path.abspath(os.path.join(os.path.dirname(__file__), "doa3_worker.py"))
BATCH_WORKER = os.path.abspath(os.path.join(os.path.dirname(__file__), "batch_worker.py"))
PYTHON_FLAGS = ("-X", "utf8", "-E", "-s", "-B")
MAX_PARALLEL = 2
MAX_SLOTS = 16
WORKER_PEAK = 320 * 1024 * 1024
CORE_RESERVE = 1
RAM_SHARE = 0.6
ROUTES = ("editor", "pivot")
SAME = "same as the known copy"
DIFFERS = "differs from the known copy"
NO_KNOWN_COPY = "no known copy: comparison not made"
LOG_TAIL = 15
NO_WINDOW = getattr(subprocess, "CREATE_NO_WINDOW", 0)
_BIN = re.compile(r"runtime/doa2u-[^/]+\.bin\Z")
_HEX64 = re.compile(r"[0-9a-fA-F]{64}\Z")
DROP_ENV = (
    "PYTHONPATH",
    "PYTHONHOME",
    "PYTHONSTARTUP",
    "PYTHONCASEOK",
    "PYTHONNOUSERSITE",
    "PYTHONUSERBASE",
    "DOA4_EDITOR_AFS_OWNER",
)
SINGLE_THREAD_ENV = {
    "OMP_NUM_THREADS": "1",
    "OPENBLAS_NUM_THREADS": "1",
    "MKL_NUM_THREADS": "1",
    "NUMEXPR_NUM_THREADS": "1",
    "VECLIB_MAXIMUM_THREADS": "1",
    "BLIS_NUM_THREADS": "1",
}
EXPECTED_SHAPE = 'the expected-hash list is not {"format": 2, "outputs": {asset: {route: {path: sha256}}}}'


def slot_count(cores, free_ram, worker_peak=WORKER_PEAK):
    """Compute safe parallel worker slot count from CPU cores and available physical RAM."""
    return max(1, min(int(cores) - CORE_RESERVE, math.floor(float(free_ram) * RAM_SHARE / float(worker_peak)), MAX_SLOTS))


def _free_ram_linux(meminfo_path="/proc/meminfo"):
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


def free_ram():
    """Return available physical RAM in bytes (GlobalMemoryStatusEx on Windows, /proc/meminfo on Linux)."""
    if os.name != "nt":
        return _free_ram_linux()
    if not hasattr(ctypes, "windll"):
        raise OSError("GlobalMemoryStatusEx requires Windows ctypes.windll")

    class _MemoryStatusEx(ctypes.Structure):
        _fields_ = [
            ("dwLength", ctypes.c_uint32),
            ("dwMemoryLoad", ctypes.c_uint32),
        ] + [
            (name, ctypes.c_uint64)
            for name in (
                "ullTotalPhys",
                "ullAvailPhys",
                "ullTotalPageFile",
                "ullAvailPageFile",
                "ullTotalVirtual",
                "ullAvailVirtual",
                "ullAvailExtendedVirtual",
            )
        ]

    status = _MemoryStatusEx()
    status.dwLength = ctypes.sizeof(_MemoryStatusEx)
    if not ctypes.windll.kernel32.GlobalMemoryStatusEx(ctypes.byref(status)):
        raise OSError("GlobalMemoryStatusEx failed")
    return int(status.ullAvailPhys)


def _find_engine_python(internal):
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
    """Return `(cpu_count, free_ram_bytes)` for the current host, falling back safely if RAM probe fails."""
    cores = os.cpu_count() or 1
    try:
        return (cores, free_ram())
    except (OSError, RuntimeError):
        return (cores, 0)


def route_for(character, route=None):
    """Resolve conversion route (`editor` or `pivot`) for a DOA4 character index."""
    if route is not None:
        if route not in ROUTES:
            raise ImportRefused("route=%r" % (route,), "is not 'editor' or 'pivot'")
        return route
    return "pivot" if character in doa3_native.PIVOT_CHARACTERS else "editor"


def default_worker_command(python_exe, worker_py=WORKER):
    """Return isolated command prefix for editor-route DOA3 conversion."""
    return [os.path.abspath(python_exe), *PYTHON_FLAGS, os.path.abspath(worker_py)]


def default_pivot_command(python_exe, worker_py=WORKER):
    """Return isolated command prefix for pivot-route (eye-shift removed) DOA3 conversion."""
    return [os.path.abspath(python_exe), *PYTHON_FLAGS, os.path.abspath(worker_py), "--pivot"]


def default_batch_command(python_exe, worker_py=None):
    """Persistent DOA3 batch worker command prefix: runs batch_worker.py --serve with isolated Python flags."""
    return [os.path.abspath(python_exe), *PYTHON_FLAGS, BATCH_WORKER, "--serve"]


def worker_environment(extra=None, *, base=None, editor_exe=None, cache_dir=None):
    """Build sanitized isolated environment with single-thread BLAS caps and optional editor keys."""
    src = os.environ if base is None else base
    drop = {k.upper() for k in DROP_ENV}
    env = {k: v for k, v in src.items() if k.upper() not in drop}
    if extra:
        for k, v in extra.items():
            if k.upper() not in drop:
                env[k] = str(v)
    env["PYTHONNOUSERSITE"] = "1"
    env["PYTHONDONTWRITEBYTECODE"] = "1"
    env["PYTHONUTF8"] = "1"
    if editor_exe is not None:
        env["DOA4_EDITOR_EXE"] = str(editor_exe)
    if cache_dir is not None:
        env["DOA4_EDITOR_CACHE"] = str(cache_dir)
    env.update(SINGLE_THREAD_ENV)
    return env


def recipe_input(recipe, *, game_dir, doa3_dir, source_executable):
    """Inject resolved DOA4/DOA3 paths and `upper_arm_frame` into a recipe copy."""
    out = copy.deepcopy(recipe)
    out["source_directory"] = os.path.abspath(doa3_dir)
    out["upper_arm_frame"] = "whole_arm"
    out["game_directory"] = os.path.abspath(game_dir)
    out["source_executable"] = os.path.abspath(source_executable)
    return out


def _attempt_dir(cache, asset, n):
    return os.path.join(cache, "%s-%d-%s" % (asset, n, uuid.uuid4().hex[:8]))


def check_attempt_dir(folder, cache):
    """Refuse unless `folder` resolves strictly inside `cache` and does not already exist."""
    real = os.path.normcase(os.path.realpath(folder))
    root = os.path.normcase(os.path.realpath(cache))
    if real == root:
        raise ImportRefused(folder, "is the cache folder itself")
    try:
        inside = os.path.commonpath([real, root]) == root
    except ValueError:
        inside = False
    if not inside:
        raise ImportRefused(folder, "is not inside the cache folder " + cache)
    if os.path.lexists(folder):
        raise ImportRefused(folder, "already exists (each attempt needs a fresh folder)")


def _end_tree(proc):
    """Terminate a timed-out worker process and any native-probe grandchildren (`taskkill /T /F` on Windows, killpg on POSIX)."""
    if os.name == "nt":
        try:
            subprocess.run(
                ["taskkill", "/T", "/F", "/PID", str(proc.pid)],
                stdin=subprocess.DEVNULL,
                stdout=subprocess.DEVNULL,
                stderr=subprocess.DEVNULL,
                creationflags=NO_WINDOW,
            )
        except OSError:
            pass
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


def _sha256(path):
    h = hashlib.sha256()
    with open(path, "rb") as f:
        for chunk in iter(lambda: f.read(1 << 20), b""):
            h.update(chunk)
    return h.hexdigest()


def _check_outputs(build, target):
    """Verify `runtime/package.json` (`upper_arm_frame == 'whole_arm'`), `.tpr`, `.cat`, and `doa2u-surface.bin`."""
    runtime = os.path.join(build, "runtime")
    package = os.path.join(runtime, "package.json")
    if _reuse.is_link_or_junction(package) or not os.path.isfile(package):
        return "exit code 0 but %s is missing" % package
    try:
        with open(package, encoding="utf-8") as f:
            frame = json.load(f).get("upper_arm_frame")
    except (OSError, ValueError, AttributeError) as e:
        return "%s does not parse (%s)" % (package, e)
    if frame != "whole_arm":
        return "package.json upper_arm_frame is %r, not 'whole_arm'" % (frame,)
    for name in (target + ".tpr", target + ".cat", "doa2u-surface.bin"):
        p = os.path.join(runtime, name)
        if _reuse.is_link_or_junction(p) or not os.path.isfile(p) or os.path.getsize(p) <= 0:
            return "exit code 0 but %s is missing" % p
    return None


def output_files(build, target):
    """Return `{rel: abs_path}` for `runtime/<target>.tpr`, `.cat`, and `runtime/doa2u-*.bin` (never package.json)."""
    runtime = os.path.join(build, "runtime")
    names = [
        n
        for n in (target + ".tpr", target + ".cat")
        if os.path.isfile(os.path.join(runtime, n)) and not _reuse.is_link_or_junction(os.path.join(runtime, n))
    ]
    if os.path.isdir(runtime) and not _reuse.is_link_or_junction(runtime):
        names += sorted(
            n
            for n in os.listdir(runtime)
            if _BIN.match("runtime/" + n)
            and os.path.isfile(os.path.join(runtime, n))
            and not _reuse.is_link_or_junction(os.path.join(runtime, n))
        )
    return {"runtime/" + n: os.path.join(runtime, n) for n in names}


def load_expected(expected):
    """Load Format-2 expected hashes `{(asset, route): {rel: sha256}}` or `{}` when `expected` is None/absent."""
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
        for routes in outputs.values()
    ):
        raise ImportRefused(expected, EXPECTED_SHAPE)
    out = {}
    for asset in sorted(outputs):
        for route in sorted(outputs[asset]):
            if route not in ROUTES:
                raise ImportRefused(expected, "%s: route '%s' is not 'editor' or 'pivot'" % (asset, route))
            listed = out[(asset, route)] = {}
            for rel in sorted(outputs[asset][route]):
                digest = outputs[asset][route][rel]
                if not isinstance(digest, str) or not _HEX64.match(digest):
                    raise ImportRefused(
                        expected, "%s %s %s: not a SHA-256 (64 hex digits) in the expected-hash list" % (asset, route, rel)
                    )
                listed[rel] = digest.lower()
    return out


def write_expected(reports, path):
    """Atomically write Format-2 expected-hash JSON from `convert()` reports for all `status == 'ok'` entries."""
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
            outputs.setdefault(e["asset"], {})[e["route"]] = {
                rel: _sha256(p) for rel, p in sorted(e["outputs"].items())
            }
            written.append(key)
    os.makedirs(os.path.dirname(os.path.abspath(path)), exist_ok=True)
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


def compare(build, target, listed):
    """Compare actual whitelisted outputs under `build/runtime` against `listed` (`{rel: sha256}` or None)."""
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


def _run_attempt(job, folder):
    started = time.monotonic()
    run = dict(folder=folder, exit_code=None, seconds=0.0, reason=None, comparison=None, outputs={})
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

    build = os.path.join(folder, "build")
    log = os.path.join(folder, "import.log")
    pool = job.get("pool")
    if pool is not None:
        req = {
            "recipe_path": recipe_path,
            "build_dir": build,
            "log_path": log,
            "route": job["route"],
            "cache_dir": job["cache"],
            "skel_cache": job.get("skel_cache"),
        }
        exit_code, err = pool.run(req, job["timeout"])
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
    else:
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
                    proc = subprocess.Popen(
                        argv,
                        cwd=job["cwd"],
                        env=job["env"],
                        stdin=subprocess.DEVNULL,
                        stdout=out,
                        stderr=subprocess.STDOUT,
                        **extra,
                    )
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
                run["exit_code"],
                log,
                _log_tail(log),
                os.path.join(build, "logs"),
            )
        else:
            run["reason"] = _check_outputs(build, job["target"])
    run["seconds"] = time.monotonic() - started
    return run


def _reused_entry(job):
    hit = job["store"].get(job["key"])
    if hit is None or hit["status"] not in ("ok", "ok-differs") or hit["listed"] != job["listed"]:
        return None
    return dict(
        asset=job["asset"],
        character=job["character"],
        target=job["target"],
        route=job["route"],
        status=hit["status"],
        attempts=0,
        seconds=0.0,
        build=job["store"].folder(job["key"]),
        outputs=hit["outputs"],
        comparison=hit["comparison"],
        reason=None,
        note=hit["note"],
        runs=[],
        key=job["key"],
        reused=True,
        stored=True,
        reuse_note=None,
    )


def _store_and_clean(job, entry, runs):
    try:
        key = job.get("key")
        if key is None and job.get("key_fn") is not None:
            key = job["key_fn"]()
            job["key"] = key
            entry["key"] = key
        job["store"].put(
            key,
            entry["outputs"],
            status=entry["status"],
            comparison=entry["comparison"],
            listed=job["listed"],
            note=entry["note"],
        )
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
    failures_allowed, reconversions_allowed = 2, 1
    runs, failed, reconverted, chosen = [], 0, 0, None
    while True:
        folder = _attempt_dir(job["cache"], job["asset"], len(runs) + 1)
        try:
            run = _run_attempt(job, folder)
        except Exception as e:
            run = dict(
                folder=folder,
                exit_code=None,
                seconds=0.0,
                reason="driver error (%s: %s)" % (type(e).__name__, e),
                comparison=None,
                outputs={},
            )
        runs.append(run)
        if run["reason"] is None:
            build = os.path.join(run["folder"], "build")
            try:
                run["comparison"] = compare(build, job["target"], job["listed"])
                run["outputs"] = output_files(build, job["target"])
            except Exception as e:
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

    entry = dict(
        asset=job["asset"],
        character=job["character"],
        target=job["target"],
        route=job["route"],
        status=None,
        attempts=len(runs),
        seconds=sum(r["seconds"] for r in runs),
        build=None,
        outputs={},
        comparison=None,
        reason=None,
        note=None,
        runs=runs,
    )
    if job.get("store") is not None:
        entry.update(key=job["key"], reused=False, stored=False, reuse_note=None)
    if chosen is None:
        entry.update(
            status="failed",
            reason="failed twice: " + "; ".join("attempt %d: %s" % (i, r["reason"]) for i, r in enumerate(runs, 1)),
        )
        return entry
    build = os.path.join(chosen["folder"], "build")
    entry.update(
        status="ok-differs" if chosen["comparison"]["result"] == DIFFERS else "ok",
        build=build,
        outputs=chosen["outputs"],
        comparison=chosen["comparison"],
    )
    if job.get("store") is not None:
        _store_and_clean(job, entry, runs)
    return entry


def _resolve_cmd(cmd_arg, default_fn, python_exe):
    if cmd_arg is None:
        return list(default_fn(python_exe, WORKER))
    if callable(cmd_arg):
        return list(cmd_arg(python_exe, WORKER))
    return [str(x) for x in cmd_arg]


def _validate_conversion_inputs(
    *, engine_dir, game_dir, doa3_dir, source_executable, expected, max_parallel, slot_cap, doa4_pins, needs_python
):
    if not 1 <= slot_cap <= MAX_SLOTS:
        raise ImportRefused("slot_cap=%r" % (slot_cap,), "is not 1 to %d (MAX_SLOTS)" % MAX_SLOTS)
    if not 1 <= max_parallel <= slot_cap:
        raise ImportRefused("max_parallel=%r" % (max_parallel,), "exceeds slot_cap=%d" % slot_cap)
    engine = os.path.abspath(engine_dir)
    internal = os.path.join(engine, "_internal")
    for fname in _reuse.ENGINE_FILES:
        path = os.path.join(internal, fname)
        if not os.path.isfile(path):
            raise ImportRefused(path, "not found in the editor engine folder")
    python = _find_engine_python(internal)
    if needs_python and not os.path.isfile(python):
        raise ImportRefused(python, "not found in the editor engine folder")
    editor_exe = os.path.join(engine, "DOA4CharacterEditor.exe")
    sources.check_doa4(game_dir, pins=doa4_pins)
    source_directory = sources.resolve_doa3_folder(doa3_dir)
    xbe_abs = os.path.abspath(source_executable)
    if not os.path.isfile(xbe_abs):
        raise ImportRefused(xbe_abs, "not found (pass the restored/verified Default.xbe path)")
    known = load_expected(expected)
    return internal, editor_exe, python, source_directory, xbe_abs, known


def _make_job_key_fn(reuse_cfg, commands):
    cmd_hashes = {}
    hash_lock = threading.Lock()

    def job_key(spec, r):
        with hash_lock:
            cmd_h = cmd_hashes.get(r)
            if cmd_h is None:
                cmd_h = _reuse.command_hash(commands[r])
                cmd_hashes[r] = cmd_h
        pins = (
            reuse_cfg["input_pins"]
            if reuse_cfg.get("input_pins") is not None
            else reuse_cfg["input_pins_future"].result()
        )
        return _reuse.key(
            spec,
            r,
            reuse_cfg["conversion_version"],
            reuse_cfg["engine_hashes"],
            pins,
            cmd_h,
        )

    return job_key


def _build_and_write_report(cache, entries, *, game_dir, source_directory, source_executable, left_out, reuse):
    statuses = [e["status"] for e in entries]
    per_character = {}
    for e in entries:
        if e["status"] in ("ok", "ok-differs"):
            k = str(e["character"])
            per_character[k] = per_character.get(k, 0) + 1
    totals = dict(
        attempted=len(entries),
        ok=statuses.count("ok"),
        ok_differs=statuses.count("ok-differs"),
        failed=statuses.count("failed"),
        skipped=statuses.count("skipped"),
        costumes=statuses.count("ok") + statuses.count("ok-differs"),
        costumes_per_character=per_character,
    )
    if reuse is not None:
        totals["reused"] = sum(1 for e in entries if e["reused"])
    report = dict(
        format=1,
        cache=cache,
        game_directory=os.path.abspath(game_dir),
        source_directory=source_directory,
        source_executable=os.path.abspath(source_executable),
        recipes=entries,
        left_out=list(left_out or []),
        skips=[dict(asset=e["asset"], reason=e["reason"]) for e in entries if e["status"] == "skipped"],
        failures=[dict(asset=e["asset"], reason=e["reason"]) for e in entries if e["status"] == "failed"],
        totals=totals,
        report_write_error=None,
    )
    path = os.path.join(cache, "conversion-report.json")
    temp = path + ".tmp%d" % os.getpid()
    try:
        with open(temp, "w", encoding="utf-8") as f:
            json.dump(report, f, indent=2)
        os.replace(temp, path)
    except OSError as e:
        try:
            if os.path.exists(temp):
                os.remove(temp)
        except OSError:
            pass
        report["report_write_error"] = "could not write %s (%s)" % (path, e)
    return report


def _resolve_pooled(use_pool, worker_command, pivot_command):
    custom = worker_command is not None or pivot_command is not None
    if use_pool is None:
        return not custom
    return bool(use_pool) and not custom


def _execute_jobs(items, *, job_of, run_item, pooled, python, internal, run_env, skel_cache, workers):
    if pooled and items:
        with WorkerPool(default_batch_command(python), cwd=internal, env=run_env, max_workers=workers) as batch_pool:
            for item in items:
                job = job_of(item)
                job["pool"] = batch_pool
                job["skel_cache"] = skel_cache
            if workers <= 1 or len(items) <= 1:
                return [run_item(it) for it in items]
            with concurrent.futures.ThreadPoolExecutor(max_workers=workers) as executor:
                return list(executor.map(run_item, items))
    if workers <= 1 or len(items) <= 1:
        return [run_item(it) for it in items]
    with concurrent.futures.ThreadPoolExecutor(max_workers=workers) as executor:
        return list(executor.map(run_item, items))


def convert(
    recipes,
    *,
    engine_dir,
    cache_dir,
    game_dir,
    doa3_dir,
    source_executable,
    worker_command=None,
    expected=None,
    max_parallel=MAX_PARALLEL,
    timeout=900,
    env=None,
    doa4_pins=None,
    left_out=None,
    pivot_command=None,
    route=None,
    slot_cap=MAX_PARALLEL,
    progress=None,
    reuse=None,
    use_pool=None,
):
    """Validate sources and run isolated per-recipe DOA3 conversions into `cache_dir`."""
    if reuse is not None:
        if not isinstance(reuse, dict) or not {"store", "conversion_version", "engine_hashes", "input_pins"} <= set(reuse):
            raise ImportRefused(
                "reuse", "must be dict(store, conversion_version, engine_hashes, input_pins)"
            )
    needs_python = worker_command is None or (pivot_command is None and worker_command is None)
    internal, editor_exe, python, source_directory, xbe_abs, known = _validate_conversion_inputs(
        engine_dir=engine_dir,
        game_dir=game_dir,
        doa3_dir=doa3_dir,
        source_executable=source_executable,
        expected=expected,
        max_parallel=max_parallel,
        slot_cap=slot_cap,
        doa4_pins=doa4_pins,
        needs_python=needs_python,
    )
    cache = os.path.abspath(cache_dir)
    run_env = worker_environment(env, editor_exe=editor_exe, cache_dir=cache)

    editor_cmd = _resolve_cmd(worker_command, default_worker_command, python)
    if pivot_command is not None:
        commands = {"editor": editor_cmd, "pivot": _resolve_cmd(pivot_command, default_pivot_command, python)}
    elif worker_command is not None:
        commands = {"editor": editor_cmd}
    else:
        commands = {"editor": editor_cmd, "pivot": _resolve_cmd(None, default_pivot_command, python)}

    if route is not None:
        route_for(None, route)
        if route not in commands:
            raise ImportRefused("route='pivot'", "needs pivot_command when worker_command is given")

    def job_route(character):
        r = route_for(character, route)
        return r if r in commands else "editor"

    job_key = (reuse["store"], _make_job_key_fn(reuse, commands)) if reuse is not None else None
    store_empty = bool(reuse.get("store_empty")) if reuse is not None else False
    recipe_list = list(recipes)
    seen = set()
    jobs = []
    for spec in recipe_list:
        asset = spec["source"]["asset"]
        if asset in seen:
            raise ImportRefused(asset, "appears twice in the recipe list")
        seen.add(asset)
        check_attempt_dir(_attempt_dir(cache, asset, 1), cache)
        r = job_route(spec["source"]["character"])
        job = dict(
            asset=asset,
            character=spec["source"]["character"],
            target=spec["target"]["asset"],
            spec=recipe_input(spec, game_dir=game_dir, doa3_dir=source_directory, source_executable=xbe_abs),
            listed=known.get((asset, r)),
            cache=cache,
            cwd=internal,
            env=run_env,
            route=r,
            command=commands[r],
            timeout=timeout,
        )
        if job_key is not None:
            if store_empty:
                job.update(
                    store=job_key[0],
                    store_empty=True,
                    key=None,
                    key_fn=(lambda s=spec, rt=r: job_key[1](s, rt)),
                )
            else:
                job.update(store=job_key[0], key=job_key[1](spec, r))
        jobs.append(job)

    os.makedirs(cache, exist_ok=True)
    cores, ram = machine()
    workers = max(1, min(slot_count(cores, ram), int(max_parallel), int(slot_cap), max(1, len(jobs))))
    pooled = _resolve_pooled(use_pool, worker_command, pivot_command)
    skel_cache = os.path.join(cache, "_skel_cache") if pooled else None

    def run_job(job):
        entry = _convert_one(job)
        if progress is not None:
            progress(entry)
        return entry

    entries = _execute_jobs(
        jobs,
        job_of=lambda j: j,
        run_item=run_job,
        pooled=pooled,
        python=python,
        internal=internal,
        run_env=run_env,
        skel_cache=skel_cache,
        workers=workers,
    )

    return _build_and_write_report(
        cache,
        entries,
        game_dir=game_dir,
        source_directory=source_directory,
        source_executable=xbe_abs,
        left_out=left_out,
        reuse=reuse,
    )


def convert_routes(
    route_recipes,
    *,
    engine_dir,
    cache_root,
    game_dir,
    doa3_dir,
    source_executable,
    worker_command=None,
    pivot_command=None,
    expected=None,
    max_parallel=MAX_PARALLEL,
    timeout=900,
    env=None,
    doa4_pins=None,
    left_out=None,
    slot_cap=MAX_PARALLEL,
    progress=None,
    reuse=None,
    use_pool=None,
):
    """Run conversions split by route (`editor`, `pivot`) under `<cache_root>/<route>`.

    When pooled (default without custom worker commands), both routes share one unified
    WorkerPool and SkeletonCache so slow tails in one route never starve CPU cores.
    """
    root_abs = os.path.abspath(cache_root)
    os.makedirs(root_abs, exist_ok=True)
    for r in route_recipes:
        route_for(None, r)

    pooled = _resolve_pooled(use_pool, worker_command, pivot_command)
    if not pooled:
        reports = {}
        for chosen_route in ROUTES:
            batch = list(route_recipes.get(chosen_route) or ())
            reports[chosen_route] = convert(
                batch,
                engine_dir=engine_dir,
                cache_dir=os.path.join(root_abs, chosen_route),
                game_dir=game_dir,
                doa3_dir=doa3_dir,
                source_executable=source_executable,
                worker_command=worker_command,
                pivot_command=pivot_command,
                expected=expected,
                max_parallel=max_parallel,
                timeout=timeout,
                env=env,
                doa4_pins=doa4_pins,
                left_out=left_out,
                route=chosen_route,
                slot_cap=slot_cap,
                progress=progress,
                reuse=reuse,
                use_pool=False,
            )
        return reports

    if reuse is not None:
        if not isinstance(reuse, dict) or not {"store", "conversion_version", "engine_hashes", "input_pins"} <= set(reuse):
            raise ImportRefused(
                "reuse", "must be dict(store, conversion_version, engine_hashes, input_pins)"
            )
    internal, editor_exe, python, source_directory, xbe_abs, known = _validate_conversion_inputs(
        engine_dir=engine_dir,
        game_dir=game_dir,
        doa3_dir=doa3_dir,
        source_executable=source_executable,
        expected=expected,
        max_parallel=max_parallel,
        slot_cap=slot_cap,
        doa4_pins=doa4_pins,
        needs_python=True,
    )
    run_env = worker_environment(env, editor_exe=editor_exe, cache_dir=root_abs)
    commands = {
        "editor": _resolve_cmd(None, default_worker_command, python),
        "pivot": _resolve_cmd(None, default_pivot_command, python),
    }
    job_key = (reuse["store"], _make_job_key_fn(reuse, commands)) if reuse is not None else None
    store_empty = bool(reuse.get("store_empty")) if reuse is not None else False

    route_caches = {r: os.path.join(root_abs, r) for r in ROUTES}
    for r in ROUTES:
        os.makedirs(route_caches[r], exist_ok=True)

    scheduled = []
    for chosen_route in ROUTES:
        batch = list(route_recipes.get(chosen_route) or ())
        seen = set()
        rcache = route_caches[chosen_route]
        for spec in batch:
            asset = spec["source"]["asset"]
            if asset in seen:
                raise ImportRefused(asset, "appears twice in the recipe list")
            seen.add(asset)
            check_attempt_dir(_attempt_dir(rcache, asset, 1), rcache)
            job = dict(
                asset=asset,
                character=spec["source"]["character"],
                target=spec["target"]["asset"],
                spec=recipe_input(spec, game_dir=game_dir, doa3_dir=source_directory, source_executable=xbe_abs),
                listed=known.get((asset, chosen_route)),
                cache=rcache,
                cwd=internal,
                env=run_env,
                route=chosen_route,
                command=commands[chosen_route],
                timeout=timeout,
            )
            if job_key is not None:
                if store_empty:
                    job.update(
                        store=job_key[0],
                        store_empty=True,
                        key=None,
                        key_fn=(lambda s=spec, rt=chosen_route: job_key[1](s, rt)),
                    )
                else:
                    job.update(store=job_key[0], key=job_key[1](spec, chosen_route))
            scheduled.append((chosen_route, job))

    cores, ram = machine()
    workers = max(1, min(slot_count(cores, ram), int(max_parallel), int(slot_cap), max(1, len(scheduled))))
    skel_cache = os.path.join(root_abs, "_skel_cache")

    def run_item(item):
        r, job = item
        entry = _convert_one(job)
        if progress is not None:
            progress(entry)
        return r, entry

    results = _execute_jobs(
        scheduled,
        job_of=lambda it: it[1],
        run_item=run_item,
        pooled=True,
        python=python,
        internal=internal,
        run_env=run_env,
        skel_cache=skel_cache,
        workers=workers,
    )
    by_route = {r: [] for r in ROUTES}
    for r, entry in results:
        by_route[r].append(entry)

    reports = {}
    for chosen_route in ROUTES:
        reports[chosen_route] = _build_and_write_report(
            route_caches[chosen_route],
            by_route[chosen_route],
            game_dir=game_dir,
            source_directory=source_directory,
            source_executable=xbe_abs,
            left_out=left_out,
            reuse=reuse,
        )
    return reports


def build_recipes(data_dir=None):
    """Return `(recipes, left_out)` loaded from `<data_dir>/doa3-recipes.json` (all 91 DOA3 costume models)."""
    import copy

    if data_dir is None:
        from . import DATA_DIR
        data_dir = DATA_DIR
    path = os.path.join(os.path.abspath(data_dir), "doa3-recipes.json")
    try:
        with open(path, encoding="utf-8") as fh:
            raw = json.load(fh)
    except (OSError, ValueError) as exc:
        raise ImportRefused(path, f"could not read recipes JSON ({exc})") from exc
    if isinstance(raw, dict):
        recipes = raw.get("recipes")
        left_out = raw.get("left_out", [])
    elif isinstance(raw, list):
        recipes = raw
        left_out = []
    else:
        raise ImportRefused(path, "doa3-recipes.json must hold a dict or list")
    if not isinstance(recipes, list) or not isinstance(left_out, list):
        raise ImportRefused(path, "doa3-recipes.json recipes and left_out must be lists")
    return copy.deepcopy(recipes), copy.deepcopy(left_out)

