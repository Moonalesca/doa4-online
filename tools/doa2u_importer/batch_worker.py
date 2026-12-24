"""Persistent in-process DOA2U conversion batch worker (Task 5).

Standard library only at import time; our code (MIT). Loaded with
`python -X utf8 -E -s -B batch_worker.py --serve`.

After `pivot_worker._bootstrap()` prepends `engine.zip` to `sys.path[0]`, `engine.zip`
shadows `tools/`, so sibling modules (`pivot_worker.py`, `alt_worker.py`,
`solid_worker.py`, `fast_textures.py`, `fast_fit.py`, `fast_runtime.py`) are loaded by
file path via `importlib.util.spec_from_file_location`.

Hooks (`isolate_cli`, `fast_textures`, `fast_fit`, `fast_runtime`) are installed BEFORE
importing `doa2u_import_package` or compiling `doa2u_body_writer` variants so
`from ... import` bindings pick up the hooked functions (Rulings P1, P2, P3).
"""
import contextlib
import importlib
import importlib.util
import json
import os
from pathlib import Path
import sys
import traceback
import types

STEP = "doa2u_body_writer"
_IN_PROCESS_STEPS = frozenset({
    "prepare_doa2u_conversion",
    "prepare_doa2u_arm_skeleton",
    "fit_doa2u_conversion",
})
_HERE = os.path.dirname(os.path.abspath(__file__))
_MISSING = object()
_LOG_TAIL_LINES = 15
REFUSED_EXIT = 3


def _load_sibling(filename, module_name):
    """Load a sibling module from this folder by file path so engine.zip never shadows it."""
    path = os.path.join(_HERE, filename)
    spec = importlib.util.spec_from_file_location(module_name, path)
    if spec is None or spec.loader is None:
        raise ImportError(f"cannot load sibling module {path}")
    module = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(module)
    return module


def _exec_variant(code, filename, *, spec=None):
    """Compile/execute one doa2u_body_writer variant without leaving it in sys.modules."""
    if spec is not None:
        mod = importlib.util.module_from_spec(spec)
    else:
        mod = types.ModuleType(STEP)
    mod.__name__ = STEP
    mod.__file__ = filename
    prev = sys.modules.get(STEP, _MISSING)
    sys.modules[STEP] = mod
    try:
        exec(code, mod.__dict__)
    finally:
        if prev is _MISSING:
            sys.modules.pop(STEP, None)
        else:
            sys.modules[STEP] = prev
    return mod


def build_body_writer_variants(source, filename=STEP + ".py", *, pivot_mod, solid_mod, spec=None):
    """Compile and execute the editor, pivot, and solid doa2u_body_writer variants."""
    codes = {
        "editor": compile(source, filename, "exec", dont_inherit=True),
        "pivot": pivot_mod.patch_source(source, filename),
        "solid": solid_mod.patch_source(source, filename),
    }
    return {name: _exec_variant(code, filename, spec=spec) for name, code in codes.items()}


class BatchRunner:
    """In-process persistent job runner with strict per-job route/hook/cache/env isolation."""

    def __init__(
        self,
        *,
        cli,
        compile_package,
        variants,
        alt_engine,
        alt_mod=None,
        pivot_mod=None,
        solid_mod=None,
        tex_cache=None,
        runtime_handle=None,
        step_modules=None,
    ):
        self._cli = cli
        self._compile_package = compile_package
        self._variants = dict(variants)
        self._alt_engine = alt_engine
        self._alt = alt_mod if alt_mod is not None else _load_sibling("alt_worker.py", "_doa2u_batch_alt")
        self._pivot = pivot_mod if pivot_mod is not None else _load_sibling("pivot_worker.py", "_doa2u_batch_pivot")
        self._solid = solid_mod if solid_mod is not None else _load_sibling("solid_worker.py", "_doa2u_batch_solid")
        self._tex_cache = tex_cache
        self._rt = runtime_handle
        self._step_modules = dict(step_modules) if step_modules is not None else {}
        self._orig_script = getattr(cli, "script", None)
        self._job_ctx = None

    def _run_script(self, name, config, log, mode=None):
        stem = Path(name).stem
        if stem != STEP and stem not in _IN_PROCESS_STEPS:
            if callable(self._orig_script):
                return self._orig_script(name, config, log, mode)
            raise ValueError(f"Unknown converter step {stem!r}")

        log_path = Path(log)
        log_path.parent.mkdir(parents=True, exist_ok=True)
        prev_argv = sys.argv[:]
        new_argv = [stem]
        if mode:
            new_argv.append(mode)
        new_argv.extend(["--config", str(config)])

        failed = False
        try:
            sys.argv = new_argv
            with (
                log_path.open("w", encoding="utf-8") as step_log,
                contextlib.redirect_stdout(step_log),
                contextlib.redirect_stderr(step_log),
            ):
                try:
                    if stem == STEP:
                        self._invoke_body_writer()
                    else:
                        step_mod = self._step_modules.get(stem)
                        if step_mod is None:
                            step_mod = importlib.import_module(stem)
                        step_mod.main()
                except SystemExit as exc:
                    if exc.code not in (None, 0):
                        failed = True
                        print(f"SystemExit: {exc.code}", file=step_log, flush=True)
                except Exception:
                    failed = True
                    traceback.print_exc(file=step_log)
        finally:
            sys.argv = prev_argv

        if failed:
            tail = log_path.read_text(encoding="utf-8", errors="replace").splitlines()[-_LOG_TAIL_LINES:]
            if tail:
                print("\n".join(tail), file=sys.stderr, flush=True)
            raise RuntimeError(f"Step failed; see {log_path}")

    def _invoke_body_writer(self):
        route, alternate, solid = self._job_ctx
        variant_key = "solid" if solid else ("pivot" if route == "pivot" else "editor")
        mod = self._variants[variant_key]
        cw = self._alt_engine.chain_writer
        lm = self._alt_engine.layout
        orig_physics = cw.costume_physics
        orig_layout = lm.layout
        prev_mod = sys.modules.get(STEP, _MISSING)
        sys.modules[STEP] = mod
        try:
            if solid:
                print(self._solid.MARK % os.getpid(), flush=True)
            if alternate or solid:
                self._alt.install(self._alt_engine, route)
            if route == "pivot":
                print(self._pivot.MARK % os.getpid(), flush=True)
            mod.main()
        finally:
            cw.costume_physics = orig_physics
            lm.layout = orig_layout
            if prev_mod is _MISSING:
                sys.modules.pop(STEP, None)
            else:
                sys.modules[STEP] = prev_mod

    def run_job(self, req: dict) -> dict:
        """Execute one conversion job request and return {"exit_code": int, "error": str | None}."""
        route = req.get("route")
        alternate = bool(req.get("alternate", False))
        solid = bool(req.get("solid", False))
        log_path = req.get("log_path")

        if route not in ("editor", "pivot"):
            return {"exit_code": REFUSED_EXIT, "error": f"unknown route {route!r}"}

        if solid and route == "pivot":
            msg = (
                f"solid: refused: base pivot: pivot_worker's step mode re-patches {STEP} "
                "from source and would drop the solid rule"
            )
            if log_path:
                try:
                    lp = Path(log_path)
                    lp.parent.mkdir(parents=True, exist_ok=True)
                    lp.write_text(msg + "\n", encoding="utf-8")
                except OSError:
                    pass
            return {"exit_code": REFUSED_EXIT, "error": msg}

        if self._tex_cache is not None:
            self._tex_cache.clear()
        clear_job_caches = getattr(self._rt, "clear_job_caches", None) if self._rt is not None else None
        if callable(clear_job_caches):
            clear_job_caches()
        if self._rt is not None:
            self._rt.set_skel_cache(req.get("skel_cache"))

        prev_xbe = os.environ.get("DOA2U_SOURCE_XBE")
        prev_script = getattr(self._cli, "script", None)
        self._job_ctx = (route, alternate, solid)
        self._cli.script = self._run_script
        refused_types = (self._solid.SolidRefused, self._alt.AltRefused, self._pivot.PivotRefused)
        prefixes = {
            self._solid.SolidRefused: "solid",
            self._alt.AltRefused: "alternate",
            self._pivot.PivotRefused: "pivot",
        }
        try:
            lp = Path(log_path)
            lp.parent.mkdir(parents=True, exist_ok=True)
            with (
                lp.open("w", encoding="utf-8") as job_log,
                contextlib.redirect_stdout(job_log),
                contextlib.redirect_stderr(job_log),
            ):
                try:
                    spec = self._cli.recipe(Path(req["recipe_path"]))
                    out = Path(req["build_dir"])
                    out.mkdir(parents=True, exist_ok=False)
                    self._cli.save(out / "recipe.json", spec)
                    self._cli.build(spec, out, validation="basic")
                    self._compile_package(out, spec)
                    return {"exit_code": 0, "error": None}
                except refused_types as e:
                    tag = prefixes.get(type(e), "worker")
                    msg = f"{tag}: refused: {e}"
                    print(msg, file=job_log, flush=True)
                    return {"exit_code": REFUSED_EXIT, "error": msg}
                except SystemExit as e:
                    code = 0 if e.code is None else (e.code if isinstance(e.code, int) and not isinstance(e.code, bool) else 1)
                    if code != 0 and not isinstance(e.code, int):
                        print(str(e.code), file=job_log, flush=True)
                    return {"exit_code": code, "error": None if code == 0 else f"worker exit code {code}"}
                except Exception as e:
                    traceback.print_exc(file=job_log)
                    return {"exit_code": 1, "error": f"{type(e).__name__}: {e}"}
        except OSError as e:
            return {"exit_code": 1, "error": f"could not write log {log_path}: {e}"}
        finally:
            if prev_xbe is None:
                os.environ.pop("DOA2U_SOURCE_XBE", None)
            else:
                os.environ["DOA2U_SOURCE_XBE"] = prev_xbe
            self._cli.script = prev_script
            self._job_ctx = None
            if callable(clear_job_caches):
                clear_job_caches()


def _bootstrap_internal(pivot_mod):
    """Find <_internal> and engine.zip from sys.executable on both Windows (<_internal>/python/python.exe)
    and Linux/POSIX (<_internal>/python/bin/python3), without modifying pivot_worker.py's reuse-keyed bytes."""
    candidates = []
    if os.environ.get("DOA4_EDITOR_BUNDLE"):
        candidates.append(Path(os.environ["DOA4_EDITOR_BUNDLE"]).resolve())
    for exe_path in (Path(os.path.abspath(sys.executable)), Path(sys.executable).resolve()):
        if len(exe_path.parents) >= 2:
            candidates.append(exe_path.parents[1])
        if len(exe_path.parents) >= 3:
            candidates.append(exe_path.parents[2])
    for cand in candidates:
        engine = cand / "engine.zip"
        if engine.is_file() and (cand / "worker.py").is_file():
            os.environ["DOA4_EDITOR_BUNDLE"] = str(cand)
            sys.dont_write_bytecode = True
            here = os.path.normcase(os.path.dirname(os.path.abspath(__file__)))
            sys.path[:] = [p for p in sys.path if os.path.normcase(os.path.abspath(p or os.curdir)) != here]
            sys.path.insert(0, str(engine))
            return cand, engine
    return pivot_mod._bootstrap()


def create_runner() -> BatchRunner:
    """Bootstrap engine.zip, install fast hooks in Rulings P1-P3 order, and precompile variants."""
    pivot = _load_sibling("pivot_worker.py", "_doa2u_batch_pivot")
    alt = _load_sibling("alt_worker.py", "_doa2u_batch_alt")
    solid = _load_sibling("solid_worker.py", "_doa2u_batch_solid")
    fast_textures = _load_sibling("fast_textures.py", "_doa2u_batch_fast_textures")
    fast_fit = _load_sibling("fast_fit.py", "_doa2u_batch_fast_fit")
    fast_runtime = _load_sibling("fast_runtime.py", "_doa2u_batch_fast_runtime")
    probe_client = _load_sibling("probe_client.py", "_doa2u_batch_probe_client")

    internal_dir, engine_zip = _bootstrap_internal(pivot)
    cli = importlib.import_module("tools.doa2u_resources.cli")
    pivot.isolate_cli(cli)

    # Rulings P1-P3: install all hooks BEFORE importing doa2u_import_package or compiling doa2u_body_writer.
    tex_cache = fast_textures.TextureCache()
    fast_textures.install(tex_cache)
    fast_fit.install()
    probe_exe = probe_client.resolve_probe_exe(engine_dir=Path(internal_dir).parent)
    rt = fast_runtime.install_runtime_hooks(None, probe_exe=probe_exe, skip_binding_probe=True)

    import_pkg = importlib.import_module("doa2u_import_package")
    importlib.import_module("fit_doa2u_conversion")
    alt_engine = alt.load_engine()

    spec = importlib.util.find_spec(STEP)
    if spec is None or not spec.origin or spec.loader is None or not os.path.normcase(spec.origin).startswith(
        os.path.normcase(str(engine_zip))
    ):
        raise pivot.PivotRefused("%s not found in %s (found %s)" % (STEP, engine_zip, spec and spec.origin))
    source = fast_runtime.strip_postbuild_verify(spec.loader.get_source(STEP))
    variants = build_body_writer_variants(source, spec.origin, pivot_mod=pivot, solid_mod=solid, spec=spec)

    return BatchRunner(
        cli=cli,
        compile_package=import_pkg.compile_package,
        variants=variants,
        alt_engine=alt_engine,
        alt_mod=alt,
        pivot_mod=pivot,
        solid_mod=solid,
        tex_cache=tex_cache,
        runtime_handle=rt,
    )


def serve(runner, in_stream, out_stream) -> int:
    """Read newline-delimited JSON requests from in_stream and write responses to out_stream."""
    for raw in in_stream:
        line = raw.strip()
        if not line:
            continue
        try:
            req = json.loads(line)
        except ValueError as e:
            resp = {"exit_code": 1, "error": f"invalid request JSON: {e}"}
        else:
            if not isinstance(req, dict):
                resp = {"exit_code": 1, "error": "request must be a JSON object"}
            else:
                resp = runner.run_job(req)
        out_stream.write(json.dumps(resp) + "\n")
        out_stream.flush()
    return 0


def main(argv=None) -> int:
    argv = list(sys.argv[1:] if argv is None else argv)
    if "--serve" not in argv:
        print("usage: batch_worker.py --serve", file=sys.stderr, flush=True)
        return 2
    proto_in = sys.stdin
    proto_out = sys.stdout
    # Keep proto_out strictly for JSON protocol lines; stray startup prints land on stderr.
    sys.stdout = sys.stderr
    try:
        runner = create_runner()
    except Exception as e:
        print(f"batch_worker startup failed: {e}", file=sys.stderr, flush=True)
        traceback.print_exc(file=sys.stderr)
        return REFUSED_EXIT if type(e).__name__ in ("PivotRefused", "AltRefused", "SolidRefused") else 1
    try:
        return serve(runner, proto_in, proto_out)
    finally:
        if getattr(runner, "_rt", None) is not None:
            runner._rt.close_probes()


if __name__ == "__main__":
    sys.exit(main())
