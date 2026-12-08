"""Parallel DOA3-to-DOA4 conversion driver and route dispatcher."""
from concurrent.futures import ThreadPoolExecutor, as_completed
import ctypes
import hashlib
import json
import math
import os
import subprocess
import sys

from . import doa3_native, reuse, sources

WORKER = os.path.abspath(os.path.join(os.path.dirname(__file__), "doa3_worker.py"))
PYTHON_FLAGS = ("-X", "utf8", "-E", "-s", "-B")
WORKER_PEAK = 660 * 1024 * 1024
MAX_SLOTS = 8
MAX_PARALLEL = 2
ROUTES = ("editor", "pivot")
STRIP_ENV = (
    "PYTHONPATH",
    "PYTHONHOME",
    "PYTHONSTARTUP",
    "PYTHONCASEOK",
    "PYTHONNOUSERSITE",
    "PYTHONUSERBASE",
)
SINGLE_THREAD_ENV = {
    "OMP_NUM_THREADS": "1",
    "OPENBLAS_NUM_THREADS": "1",
    "MKL_NUM_THREADS": "1",
    "NUMEXPR_NUM_THREADS": "1",
    "VECLIB_MAXIMUM_THREADS": "1",
    "BLIS_NUM_THREADS": "1",
}
_BUF = 1 << 20


def slot_count(cores, free_ram, worker_peak=WORKER_PEAK):
    """Compute safe parallel worker slot count from CPU cores and available RAM."""
    cpu_bound = max(1, int(cores) - 2)
    ram_bound = max(1, math.floor(float(free_ram) * 0.5 / float(worker_peak)))
    return max(1, min(cpu_bound, ram_bound, MAX_SLOTS))


def free_ram():
    """Return available physical system RAM in bytes on Windows (or safe fallback)."""
    class _MemStatus(ctypes.Structure):
        _fields_ = [
            ("dwLength", ctypes.c_uint32),
            ("dwMemoryLoad", ctypes.c_uint32),
            ("ullTotalPhys", ctypes.c_uint64),
            ("ullAvailPhys", ctypes.c_uint64),
            ("ullTotalPageFile", ctypes.c_uint64),
            ("ullAvailPageFile", ctypes.c_uint64),
            ("ullTotalVirtual", ctypes.c_uint64),
            ("ullAvailVirtual", ctypes.c_uint64),
            ("sullAvailExtendedVirtual", ctypes.c_uint64),
        ]

    status = _MemStatus()
    status.dwLength = ctypes.sizeof(_MemStatus)
    if ctypes.windll.kernel32.GlobalMemoryStatusEx(ctypes.byref(status)):
        return int(status.ullAvailPhys)
    return 4 * 1024 * 1024 * 1024


def machine():
    """Return `(cores, available_ram_bytes)` for the current host."""
    return (os.cpu_count() or 1, free_ram())


def route_for(character, route=None):
    """Resolve conversion route (`editor` or `pivot`) for a DOA4 character index."""
    if route is not None:
        if route not in ROUTES:
            raise ValueError(f"Unsupported conversion route {route!r}")
        return route
    return "pivot" if character in doa3_native.PIVOT_CHARACTERS else "editor"


def default_worker_command(python_exe, worker_py=WORKER):
    """Return isolated command list for editor-route DOA3 conversion."""
    return [os.path.abspath(python_exe), *PYTHON_FLAGS, os.path.abspath(worker_py)]


def default_pivot_command(python_exe, worker_py=WORKER):
    """Return isolated command list for pivot-route (eye-shift removed) DOA3 conversion."""
    return [os.path.abspath(python_exe), *PYTHON_FLAGS, os.path.abspath(worker_py), "--pivot"]


def worker_environment(extra=None):
    """Build sanitized isolated environment with single-thread BLAS caps."""
    env = {k: v for k, v in os.environ.items() if k not in STRIP_ENV}
    if extra:
        for k, v in extra.items():
            if k not in STRIP_ENV:
                env[k] = str(v)
    env["PYTHONNOUSERSITE"] = "1"
    env["PYTHONDONTWRITEBYTECODE"] = "1"
    env["PYTHONUTF8"] = "1"
    env.update(SINGLE_THREAD_ENV)
    return env


def recipe_input(recipe, *, game_dir, doa3_dir, source_executable):
    """Inject resolved read-only game and executable paths into a recipe copy."""
    out = json.loads(json.dumps(recipe))
    out["game_directory"] = os.path.abspath(game_dir)
    out["source_directory"] = os.path.abspath(doa3_dir)
    out["source_executable"] = os.path.abspath(source_executable)
    return out


def load_expected(path):
    """Load an optional expected SHA-256 manifest from JSON."""
    if not path or not os.path.isfile(path):
        return {}
    with open(path, "r", encoding="utf-8") as fh:
        return json.loads(fh.read())


def write_expected(path, expected):
    """Write an expected SHA-256 manifest cleanly to JSON."""
    os.makedirs(os.path.dirname(os.path.abspath(path)), exist_ok=True)
    with open(path, "w", encoding="utf-8") as fh:
        json.dump(expected, fh, indent=2, sort_keys=True)
        fh.write("\n")


def _file_sha256(path):
    h = hashlib.sha256()
    with open(path, "rb") as stream:
        while True:
            chunk = stream.read(_BUF)
            if not chunk:
                break
            h.update(chunk)
    return h.hexdigest()


def output_files(attempt_dir, target_asset):
    """Inspect `<attempt_dir>/runtime` outputs and return `{filename: {path, sha256, size}}`."""
    rt_dir = os.path.join(attempt_dir, "runtime")
    required = [f"{target_asset}.tpr", f"{target_asset}.cat", "doa2u-surface.bin", "package.json"]
    if not os.path.isdir(rt_dir):
        raise FileNotFoundError(f"Missing runtime output directory: {rt_dir}")
    files = {}
    for name in sorted(set(required) | set(os.listdir(rt_dir))):
        full = os.path.join(rt_dir, name)
        if name in required and (reuse.is_link_or_junction(full) or not os.path.isfile(full) or os.path.getsize(full) <= 0):
            raise FileNotFoundError(f"Missing or invalid runtime artifact: {full}")
        if os.path.isfile(full) and not reuse.is_link_or_junction(full):
            files[name] = {
                "path": full,
                "sha256": _file_sha256(full),
                "size": os.path.getsize(full),
            }
    return files


def compare(outputs, expected_entry):
    """Compare generated `outputs` against an expected entry (`ok`, `ok-differs`, `missing`)."""
    if not expected_entry:
        return "missing"
    for name, want_hash in expected_entry.items():
        got = outputs.get(name)
        if got is None or got["sha256"] != want_hash:
            return "ok-differs"
    return "ok"


def _run_subprocess(cmd, recipe_path, out_dir, env, timeout):
    reuse.clean_attempt(out_dir)
    proc_env = worker_environment(env)
    flags = getattr(subprocess, "CREATE_NO_WINDOW", 0) if os.name == "nt" else 0
    proc = subprocess.run(
        [*cmd, "--build", recipe_path, "--output", out_dir],
        env=proc_env,
        capture_output=True,
        text=True,
        encoding="utf-8",
        errors="replace",
        timeout=timeout,
        creationflags=flags,
    )
    if proc.returncode != 0:
        tail = (proc.stderr or proc.stdout or "").strip().splitlines()[-12:]
        raise RuntimeError(f"worker exited {proc.returncode}: " + " | ".join(tail))


def _resolve_command(engine_dir, chosen_route, worker_command, pivot_command):
    python_exe = os.path.join(os.path.abspath(engine_dir), "_internal", "python", "python.exe")
    if chosen_route == "pivot":
        return list(pivot_command) if pivot_command is not None else default_pivot_command(python_exe)
    return list(worker_command) if worker_command is not None else default_worker_command(python_exe)


def _convert_one(
    idx,
    raw_recipe,
    *,
    engine_dir,
    cache_dir,
    game_dir,
    doa3_dir,
    source_executable,
    worker_command,
    pivot_command,
    expected_map,
    timeout,
    env,
    route,
    reuse_store,
    engine_pins,
    input_pin_map,
):
    asset = raw_recipe["source"]["asset"]
    target_asset = raw_recipe["target"]["asset"]
    character = raw_recipe["source"]["character"]
    chosen_route = route_for(character, route)
    cmd = _resolve_command(engine_dir, chosen_route, worker_command, pivot_command)
    full_recipe = recipe_input(
        raw_recipe,
        game_dir=game_dir,
        doa3_dir=doa3_dir,
        source_executable=source_executable,
    )

    asset_root = os.path.join(cache_dir, asset)
    os.makedirs(asset_root, exist_ok=True)
    recipe_path = os.path.join(asset_root, "recipe.json")
    with open(recipe_path, "w", encoding="utf-8") as fh:
        json.dump(full_recipe, fh, indent=2)
        fh.write("\n")

    final_dir = os.path.join(asset_root, "runtime")
    reuse_key = None
    if reuse_store is not None:
        cmd_h = reuse.command_hash(cmd)
        reuse_key = reuse.key(
            full_recipe,
            route=chosen_route,
            engine_pins=engine_pins,
            game_pins=input_pin_map,
            cmd_hash=cmd_h,
        )
        hit = reuse_store.get(reuse_key, target_asset, asset_root)
        if hit is not None:
            try:
                outputs = output_files(asset_root, target_asset)
                exp_entry = expected_map.get(asset) if expected_map else None
                cmp_status = compare(outputs, exp_entry) if exp_entry else "ok"
                return {
                    "index": idx,
                    "asset": asset,
                    "target": target_asset,
                    "character": character,
                    "route": chosen_route,
                    "status": cmp_status,
                    "ok": True,
                    "out_dir": asset_root,
                    "runtime_dir": final_dir,
                    "outputs": outputs,
                    "attempts": 0,
                    "from_reuse": True,
                    "error": None,
                    "recipe": full_recipe,
                }
            except Exception:
                pass

    attempts = 0
    last_err = None
    exp_entry = expected_map.get(asset) if expected_map else None
    max_runs = 2

    while attempts < max_runs:
        attempts += 1
        attempt_dir = os.path.join(asset_root, f"attempt_{attempts}")
        try:
            _run_subprocess(cmd, recipe_path, attempt_dir, env, timeout)
            outputs = output_files(attempt_dir, target_asset)
        except Exception as exc:
            last_err = str(exc)
            if attempts < max_runs:
                continue
            return {
                "index": idx,
                "asset": asset,
                "target": target_asset,
                "character": character,
                "route": chosen_route,
                "status": "failed",
                "ok": False,
                "out_dir": attempt_dir,
                "runtime_dir": None,
                "outputs": {},
                "attempts": attempts,
                "from_reuse": False,
                "error": last_err,
                "recipe": full_recipe,
            }

        cmp_status = compare(outputs, exp_entry) if exp_entry else "ok"
        if cmp_status == "ok-differs" and attempts < max_runs:
            last_err = "output differs from expected manifest; reconverting once"
            continue

        # Publish verified attempt runtime (and logs if present) cleanly under asset_root.
        for sub in ("runtime", "logs"):
            src_sub = os.path.join(attempt_dir, sub)
            dst_sub = os.path.join(asset_root, sub)
            reuse.clean_attempt(dst_sub)
            if os.path.isdir(src_sub):
                os.replace(src_sub, dst_sub)
        for extra_file in ("package.json", "inspection.json", "build.json"):
            ef = os.path.join(attempt_dir, extra_file)
            if os.path.isfile(ef):
                os.replace(ef, os.path.join(asset_root, extra_file))
        outputs = output_files(asset_root, target_asset)
        if reuse_store is not None and reuse_key is not None and cmp_status == "ok":
            reuse_store.put(
                reuse_key,
                asset_root,
                target_asset,
                metadata={"asset": asset, "character": character, "route": chosen_route},
            )
        reuse.clean_attempt(attempt_dir)
        return {
            "index": idx,
            "asset": asset,
            "target": target_asset,
            "character": character,
            "route": chosen_route,
            "status": cmp_status,
            "ok": True,
            "out_dir": asset_root,
            "runtime_dir": final_dir,
            "outputs": outputs,
            "attempts": attempts,
            "from_reuse": False,
            "error": None,
            "recipe": full_recipe,
        }

    return {
        "index": idx,
        "asset": asset,
        "target": target_asset,
        "character": character,
        "route": chosen_route,
        "status": "failed",
        "ok": False,
        "out_dir": asset_root,
        "runtime_dir": None,
        "outputs": {},
        "attempts": attempts,
        "from_reuse": False,
        "error": last_err or "conversion failed",
        "recipe": full_recipe,
    }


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
    """Validate sources and run parallel isolated DOA3 conversions into `cache_dir`."""
    _ = use_pool  # DOA3 executes isolated per-recipe worker processes directly.
    sources.check_doa4(game_dir, pins=doa4_pins)
    doa3_root = sources.resolve_doa3_folder(doa3_dir)
    xbe_path = os.path.abspath(source_executable)
    if not os.path.isfile(xbe_path):
        raise FileNotFoundError(f"DOA3 executable not found: {xbe_path}")

    cache_abs = os.path.abspath(cache_dir)
    os.makedirs(cache_abs, exist_ok=True)
    recipe_list = list(recipes)
    cores, ram = machine()
    workers = max(1, min(slot_count(cores, ram), int(max_parallel), int(slot_cap), max(1, len(recipe_list))))

    engine_pins = None
    input_pin_map = None
    if reuse is not None:
        engine_pins = globals()["reuse"].engine_fingerprint(engine_dir)
        input_pin_map = globals()["reuse"].input_pins(xbe_path, game_dir, doa3_root)

    results = [None] * len(recipe_list)
    if workers <= 1 or len(recipe_list) <= 1:
        for idx, rec in enumerate(recipe_list):
            res = _convert_one(
                idx,
                rec,
                engine_dir=engine_dir,
                cache_dir=cache_abs,
                game_dir=game_dir,
                doa3_dir=doa3_root,
                source_executable=xbe_path,
                worker_command=worker_command,
                pivot_command=pivot_command,
                expected_map=expected,
                timeout=timeout,
                env=env,
                route=route,
                reuse_store=reuse,
                engine_pins=engine_pins,
                input_pin_map=input_pin_map,
            )
            results[idx] = res
            if progress is not None:
                progress(res)
    else:
        with ThreadPoolExecutor(max_workers=workers) as pool:
            futs = {
                pool.submit(
                    _convert_one,
                    idx,
                    rec,
                    engine_dir=engine_dir,
                    cache_dir=cache_abs,
                    game_dir=game_dir,
                    doa3_dir=doa3_root,
                    source_executable=xbe_path,
                    worker_command=worker_command,
                    pivot_command=pivot_command,
                    expected_map=expected,
                    timeout=timeout,
                    env=env,
                    route=route,
                    reuse_store=reuse,
                    engine_pins=engine_pins,
                    input_pin_map=input_pin_map,
                ): idx
                for idx, rec in enumerate(recipe_list)
            }
            for fut in as_completed(futs):
                res = fut.result()
                results[res["index"]] = res
                if progress is not None:
                    progress(res)

    ok_count = sum(1 for r in results if r and r["ok"])
    failed_count = sum(1 for r in results if not r or not r["ok"])
    reused_count = sum(1 for r in results if r and r.get("from_reuse"))
    report = {
        "ok": ok_count,
        "failed": failed_count,
        "from_reuse": reused_count,
        "workers": workers,
        "left_out": list(left_out) if left_out else [],
        "results": results,
    }
    report_path = os.path.join(cache_abs, "conversion-report.json")
    with open(report_path, "w", encoding="utf-8") as fh:
        json.dump(report, fh, indent=2)
        fh.write("\n")
    return report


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
    """Run conversions split by route (`editor`, `pivot`) under `<cache_root>/<route>`."""
    root_abs = os.path.abspath(cache_root)
    os.makedirs(root_abs, exist_ok=True)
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
            use_pool=use_pool,
        )
    return reports
