"""Persistent in-process DOA3 conversion batch worker (brings all 0.4.1 speedups + persistent probe to DOA3).

Standard library only at import time; our code (MIT). Loaded with
`python -X utf8 -E -s -B batch_worker.py --serve`.

Hooks (`fast_textures`, `fast_fit`, `fast_runtime` with persistent `ProbeClient` and
`skip_binding_probe=True`, plus DOA3 shims from `doa3_worker.py`) are installed ONCE
per worker process, and both `editor` and `pivot` `doa2u_body_writer` variants (with
DOA3's Section 2 reflection patch) are precompiled once.
"""
import argparse
import ast
import contextlib
import importlib
import importlib.util
import json
import os
from pathlib import Path
import sys
import traceback
import types

sys.dont_write_bytecode = True

STEP = "doa2u_body_writer"
_IN_PROCESS_STEPS = frozenset({
    "prepare_doa2u_conversion",
    "prepare_doa2u_arm_skeleton",
    "fit_doa2u_conversion",
})
_HERE = os.path.dirname(os.path.abspath(__file__))
_IMPORTER_ROOT = os.path.dirname(_HERE)
_DOA2U_DIR = os.path.join(_IMPORTER_ROOT, "doa2u_importer")
_MISSING = object()
_LOG_TAIL_LINES = 15
REFUSED_EXIT = 3


def _load_module_file(path, module_name):
    spec = importlib.util.spec_from_file_location(module_name, path)
    if spec is None or spec.loader is None:
        raise ImportError(f"cannot load module {path}")
    module = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(module)
    return module


def _exec_variant(code, filename, *, spec=None):
    mod = importlib.util.module_from_spec(spec) if spec is not None else types.ModuleType(STEP)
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


def build_doa3_body_writer_variants(source_text, filename=STEP + ".py", *, doa3_worker_mod, spec=None):
    """Compile and execute DOA3 `editor` (reflection patched) and `pivot` (eye-shift + reflection patched) variants."""
    editor_tree = doa3_worker_mod._patch_reflection_tree(ast.parse(source_text, filename), filename)
    pivot_tree = doa3_worker_mod._patch_reflection_tree(
        doa3_worker_mod._patch_tree(source_text, filename), filename
    )
    codes = {
        "editor": compile(editor_tree, filename, "exec", dont_inherit=True),
        "pivot": compile(pivot_tree, filename, "exec", dont_inherit=True),
    }
    return {name: _exec_variant(code, filename, spec=spec) for name, code in codes.items()}


class Doa3BatchRunner:
    """In-process persistent DOA3 job runner with per-job route/cache/env isolation."""

    def __init__(
        self,
        *,
        cli,
        compile_package,
        variants,
        doa3_worker_mod,
        tex_cache=None,
        runtime_handle=None,
        step_modules=None,
    ):
        self._cli = cli
        self._compile_package = compile_package
        self._variants = dict(variants)
        self._dw = doa3_worker_mod
        self._tex_cache = tex_cache
        self._rt = runtime_handle
        self._step_modules = dict(step_modules) if step_modules is not None else {}
        self._orig_script = getattr(cli, "script", None)
        self._route = None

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
                    if stem == "prepare_doa2u_conversion":
                        self._dw._prepare_doa3_conversion(Path(config))
                    elif stem == STEP:
                        self._invoke_body_writer()
                    else:
                        step_mod = self._step_modules.get(stem)
                        if step_mod is None:
                            step_mod = importlib.import_module(stem)
                            self._step_modules[stem] = step_mod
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
        route = self._route
        mod = self._variants[route]
        prev_mod = sys.modules.get(STEP, _MISSING)
        sys.modules[STEP] = mod
        try:
            if route == "pivot":
                print("pivot: shift removed on eyes (17, 21) via AST patch", flush=True)
            mod.main()
        finally:
            if prev_mod is _MISSING:
                sys.modules.pop(STEP, None)
            else:
                sys.modules[STEP] = prev_mod

    def run_job(self, req: dict) -> dict:
        """Execute one DOA3 conversion job request and return {"exit_code": int, "error": str | None}."""
        route = req.get("route")
        log_path = req.get("log_path")

        if route not in ("editor", "pivot"):
            return {"exit_code": REFUSED_EXIT, "error": f"unknown route {route!r}"}

        if self._tex_cache is not None:
            self._tex_cache.clear()
        clear_job_caches = getattr(self._rt, "clear_job_caches", None) if self._rt is not None else None
        if callable(clear_job_caches):
            clear_job_caches()
        if self._rt is not None:
            self._rt.set_skel_cache(req.get("skel_cache"))

        prev_xbe = os.environ.get("DOA2U_SOURCE_XBE")
        prev_cache = os.environ.get("DOA4_EDITOR_CACHE")
        prev_script = getattr(self._cli, "script", None)
        self._route = route
        self._cli.script = self._run_script
        try:
            lp = Path(log_path)
            lp.parent.mkdir(parents=True, exist_ok=True)
            with (
                lp.open("w", encoding="utf-8") as job_log,
                contextlib.redirect_stdout(job_log),
                contextlib.redirect_stderr(job_log),
            ):
                try:
                    recipe_path = Path(req["recipe_path"])
                    build_dir = Path(req["build_dir"])
                    if req.get("cache_dir"):
                        os.environ["DOA4_EDITOR_CACHE"] = str(Path(req["cache_dir"]).resolve())
                    else:
                        os.environ["DOA4_EDITOR_CACHE"] = str(build_dir.resolve().parent.parent)
                    spec_raw = json.loads(recipe_path.read_text(encoding="utf-8"))
                    if spec_raw.get("source_executable"):
                        os.environ["DOA2U_SOURCE_XBE"] = str(Path(spec_raw["source_executable"]).resolve())

                    spec = self._cli.recipe(recipe_path)
                    build_dir.mkdir(parents=True, exist_ok=False)
                    self._cli.save(build_dir / "recipe.json", spec)
                    self._cli.build(spec, build_dir, validation="basic")
                    self._compile_package(build_dir, spec)
                    return {"exit_code": 0, "error": None}
                except self._dw.PivotRefused as e:
                    msg = f"pivot: refused: {e}"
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
            if prev_cache is None:
                os.environ.pop("DOA4_EDITOR_CACHE", None)
            else:
                os.environ["DOA4_EDITOR_CACHE"] = prev_cache
            self._cli.script = prev_script
            self._route = None
            if callable(clear_job_caches):
                clear_job_caches()


def create_runner() -> Doa3BatchRunner:
    """Bootstrap engine.zip, install 0.4.1 fast hooks + DOA3 shims, and precompile variants."""
    dw = _load_module_file(os.path.join(_HERE, "doa3_worker.py"), "_doa3_batch_worker")
    fast_textures = _load_module_file(os.path.join(_DOA2U_DIR, "fast_textures.py"), "_doa3_fast_textures")
    fast_fit = _load_module_file(os.path.join(_DOA2U_DIR, "fast_fit.py"), "_doa3_fast_fit")
    fast_runtime = _load_module_file(os.path.join(_DOA2U_DIR, "fast_runtime.py"), "_doa3_fast_runtime")
    probe_client = _load_module_file(os.path.join(_DOA2U_DIR, "probe_client.py"), "_doa3_probe_client")

    internal_dir = dw._bootstrap()

    # Install DOA3 shims FIRST so every step module imported subsequently binds DOA3's Xpr/Cat/Morph/Materials/Machine.
    cli = dw._install_shims(pivot=False)

    # Install 0.4.1 fast hooks + persistent ProbeClient + SkeletonCache + skip_binding_probe,
    # keeping DOA3's own Machine/Xpr/Cat/Morph shims intact.
    tex_cache = fast_textures.TextureCache()
    fast_textures.install(tex_cache)
    fast_fit.install()
    probe_exe = probe_client.resolve_probe_exe(engine_dir=Path(internal_dir).parent)
    rt = fast_runtime.install_runtime_hooks(
        None,
        probe_exe=probe_exe,
        skip_binding_probe=True,
        skip_doa2u_source_hooks=True,
    )

    import_pkg = importlib.import_module("doa2u_import_package")

    spec = importlib.util.find_spec(STEP)
    if spec is None or not spec.origin or spec.loader is None:
        raise dw.PivotRefused(f"{STEP} not found in engine.zip")
    source_text = fast_runtime.strip_postbuild_verify(spec.loader.get_source(STEP))
    variants = build_doa3_body_writer_variants(source_text, spec.origin, doa3_worker_mod=dw, spec=spec)

    return Doa3BatchRunner(
        cli=cli,
        compile_package=import_pkg.compile_package,
        variants=variants,
        doa3_worker_mod=dw,
        tex_cache=tex_cache,
        runtime_handle=rt,
    )


def serve(runner, in_stream, out_stream) -> int:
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
    sys.stdout = sys.stderr
    try:
        runner = create_runner()
    except Exception as e:
        print(f"doa3 batch_worker startup failed: {e}", file=sys.stderr, flush=True)
        traceback.print_exc(file=sys.stderr)
        return REFUSED_EXIT if type(e).__name__ == "PivotRefused" else 1
    try:
        return serve(runner, proto_in, proto_out)
    finally:
        if getattr(runner, "_rt", None) is not None:
            runner._rt.close_probes()


if __name__ == "__main__":
    sys.exit(main())
