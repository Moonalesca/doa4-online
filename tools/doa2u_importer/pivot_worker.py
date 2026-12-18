"""The eye "pivot" conversion route (DOA2U phase 2, Task 12b; ledger Q12.4, Q12b.8 as replaced by s5_check B2). Our
code (MIT); it runs under the DOA4 Character Editor's embedded Python and changes nothing in the editor's files.

The editor moves the eye meshes of a character whose DOA2U eye pivot differs from DOA4's (engine doa2u_body_writer.py
:124-126, `verts[:,:3]+=delta`). The pivot route keeps them where DOA2U has them; the game turns them about the DOA2U
pivot from the body's eyes file (Task 9). The writer runs in a CHILD process: convert.py -> the editor bootstrap
(_internal/worker.py) -> cli.build -> cli.script (engine tools/doa2u_resources/cli.py:31-34) -> `subprocess.run(
[sys.executable, '-B', BUNDLE/'worker.py', '--step', 'doa2u_body_writer', '--config', cfg])` -> worker.py:182
`importlib.import_module('doa2u_body_writer').main()`. So this file has two modes:

  top mode (what convert.py starts for a pivot recipe, with the Task 11 arguments `--build <recipe> --output <dir>`):
    the bootstrap's lines, then cli.script wrapped so that the step `doa2u_body_writer` only runs as
    `<python> -B pivot_worker.py --step-mode --step doa2u_body_writer --config <cfg>`; every other step unchanged.
  step mode: the bootstrap, then doa2u_body_writer.py read from engine.zip and parsed with ast; exactly one statement
    `verts[:, :3] += delta` must exist, inside `def main` (else exit 3 with the reason, before anything runs); it
    becomes `pass`; the module is compiled with the zip member's file name, installed as
    sys.modules['doa2u_body_writer'], one line `pivot: shift removed in doa2u_body_writer (pid N)` is printed (it lands
    in build/logs/doa2u_body_writer.log), and the editor worker's own main runs with the step arguments.

Engine modules are reached through importlib only (the importer package stays standard-library only).
"""
import ast
import importlib
import importlib.util
import os
import sys
from pathlib import Path

STEP = "doa2u_body_writer"
FUNCTION = "main"
TARGET, VALUE = "verts[:, :3]", "delta"
STEP_MODE = "--step-mode"
MARK = "pivot: shift removed in doa2u_body_writer (pid %d)"
REFUSED_EXIT = 3
PYTHON_FLAGS = ("-X", "utf8", "-E", "-s", "-B")


class PivotRefused(Exception):
    pass


def _is_shift(node):
    return (isinstance(node, ast.AugAssign) and isinstance(node.op, ast.Add)
            and ast.unparse(node.target) == TARGET and ast.unparse(node.value) == VALUE)


def patch_source(source, filename=STEP + ".py"):
    """The module's code with its one eye shift replaced by `pass`; PivotRefused unless the source holds exactly one
    such statement and it lies inside the top-level `def main` (a match in a string or a comment is no statement)."""
    tree = ast.parse(source, filename)
    shifts = [n for n in ast.walk(tree) if _is_shift(n)]
    if len(shifts) != 1:
        raise PivotRefused("%s: found %d statements '%s += %s', expected exactly 1"
                           % (filename, len(shifts), TARGET, VALUE))
    mains = [n for n in tree.body if isinstance(n, ast.FunctionDef) and n.name == FUNCTION]
    if len(mains) != 1:
        raise PivotRefused("%s: found %d top-level 'def %s', expected 1" % (filename, len(mains), FUNCTION))
    shift = shifts[0]
    replaced = 0
    for parent in ast.walk(mains[0]):
        for field in ("body", "orelse", "finalbody"):
            block = getattr(parent, field, None)
            if isinstance(block, list):
                for i, node in enumerate(block):
                    if node is shift:
                        block[i] = ast.copy_location(ast.Pass(), shift)
                        replaced += 1
    if replaced != 1:
        raise PivotRefused("%s: the statement '%s += %s' (line %d) lies outside def %s"
                           % (filename, TARGET, VALUE, shift.lineno, FUNCTION))
    return compile(ast.fix_missing_locations(tree), filename, "exec", dont_inherit=True)


def _bootstrap():
    """The editor bootstrap's lines (_internal/worker.py): DOA4_EDITOR_BUNDLE = _internal, no bytecode, engine.zip first
    on sys.path. _internal is found from the interpreter (<_internal>/python/python.exe on Windows, or
    <_internal>/python/bin/python3 on Linux/POSIX)."""
    exe_path = Path(sys.executable).resolve()
    candidates = [exe_path.parent.parent]
    if len(exe_path.parents) >= 3:
        candidates.append(exe_path.parents[2])
    internal = candidates[0]
    engine = internal / "engine.zip"
    for cand in candidates:
        if (cand / "engine.zip").is_file() and (cand / "worker.py").is_file():
            internal = cand
            engine = cand / "engine.zip"
            break
    if not engine.is_file() or not (internal / "worker.py").is_file():
        raise PivotRefused("%s is not the editor's embedded Python (no engine.zip / worker.py in %s)"
                           % (sys.executable, internal))
    os.environ["DOA4_EDITOR_BUNDLE"] = str(internal)
    sys.dont_write_bytecode = True
    here = os.path.normcase(os.path.dirname(os.path.abspath(__file__)))
    sys.path[:] = [p for p in sys.path if os.path.normcase(os.path.abspath(p or os.curdir)) != here]
    sys.path.insert(0, str(engine))
    return internal, engine


def isolate_cli(cli):
    """Wrap cli.execute so every grandchild Python step spawned by engine.zip's cli.script runs with PYTHON_FLAGS
    (-X utf8 -E -s -B), preventing Windows Registry PythonPath / PYTHON* leakage into step subprocesses (issue #30)."""
    original = cli.execute
    exe = os.path.normcase(os.path.abspath(sys.executable))

    def execute(command, log):
        cmd = list(command)
        if cmd and os.path.normcase(os.path.abspath(str(cmd[0]))) == exe and "-E" not in cmd[1:6]:
            rest = cmd[2:] if len(cmd) >= 2 and str(cmd[1]) == "-B" else cmd[1:]
            cmd = [cmd[0], *PYTHON_FLAGS, *rest]
        return original(cmd, log)

    cli.execute = execute


def top_mode():
    _bootstrap()
    cli = importlib.import_module("tools.doa2u_resources.cli")
    isolate_cli(cli)
    original, me = cli.script, os.path.abspath(__file__)

    def script(name, config, log, mode=None):
        if Path(name).stem != STEP:
            return original(name, config, log, mode)
        command = [sys.executable, *PYTHON_FLAGS, me, STEP_MODE, "--step", STEP]
        if mode:
            command.append(mode)
        return cli.execute([*command, "--config", config], log)

    cli.script = script
    importlib.import_module("tools.character_editor_app.worker").main()


def step_mode(argv):
    _, engine = _bootstrap()
    spec = importlib.util.find_spec(STEP)
    if spec is None or not spec.origin or not os.path.normcase(spec.origin).startswith(os.path.normcase(str(engine))):
        raise PivotRefused("%s not found in %s (found %s)" % (STEP, engine, spec and spec.origin))
    code = patch_source(spec.loader.get_source(STEP), spec.origin)
    module = importlib.util.module_from_spec(spec)
    sys.modules[STEP] = module
    try:
        exec(code, module.__dict__)
    except BaseException:
        sys.modules.pop(STEP, None)
        raise
    print(MARK % os.getpid(), flush=True)
    sys.argv = [sys.argv[0]] + [a for a in argv if a != STEP_MODE]
    importlib.import_module("tools.character_editor_app.worker").main()


def main(argv=None):
    argv = list(sys.argv[1:] if argv is None else argv)
    try:
        if STEP_MODE in argv:
            step_mode(argv)
        else:
            top_mode()
    except PivotRefused as e:
        print("pivot: refused: %s" % e, file=sys.stderr, flush=True)
        return REFUSED_EXIT
    return 0


if __name__ == "__main__":
    sys.exit(main())
