"""DOA2U materials drawn solid (DOA2U looks fix 3; design G1, D1, D2; plan P1, P2). Our code (MIT); it runs under the
DOA4 Character Editor's embedded Python and changes nothing in the editor's files.

DOA2U's character draw (0x288AA0, jump table 0x288BE4) draws material routes 0, 2, 6 and 7 directly with blending off;
only routes 1, 3 and 4 (deferred queues) blend. The editor's body writer also blends every material whose diffuse
alpha is below 1 (engine doa2u_body_writer.py:155, inside `def main`, in nested `for` blocks):
    route=m.flags&7;blend=route in (1,3,4) or opacity<1
This wrapper rewrites the second statement, in that child process only, to exactly
    blend=route in (1,3,4) or (opacity<1 and route not in (0,2,6,7))
so a route 0/2/6/7 material is drawn solid whatever its opacity, and its per-draw flag follows (:172, 2 not 8).
Routes 1, 3, 4, 5 keep the editor's rule; the effects override (:159-161) still sets blend 1 afterwards; the texture
bake is unchanged. `solid(route, opacity)` names the materials the rewrite turns solid (the census and the checks use
it; the patch never does).

It composes with alt_worker.py (fix 2b), loaded by file path from this folder (a fresh module per call, never edited),
whose main runs in both modes (it does the pivot load, the argv parse and its own refusals):
  top mode `python -B solid_worker.py --alt-base editor <editor worker args>`: alt's step_command is replaced in this
    process so the step doa2u_body_writer runs as `<python> -B solid_worker.py --solid-step --alt-step --alt-base
    <base> --step doa2u_body_writer [mode] --config <cfg>`; every other step runs as alt_worker runs it.
  step mode (--solid-step present): alt's install is wrapped so that it first reads doa2u_body_writer.py's source
    from its spec (engine.zip, as pivot_worker.step_mode does), rewrites the statement, installs the module as
    sys.modules['doa2u_body_writer'] (the editor worker imports it from there), prints MARK (it lands in
    build/logs/doa2u_body_writer.log) and then installs alt's writer; alt's main then runs with --solid-step removed.
  base pivot is refused before alt's main runs: pivot_worker.step_mode re-patches the module from source and would
    drop the rule (no listed asset converts on the pivot route).
A refusal (no statement, two statements, no `def main`, base pivot, alt_worker.py unloadable) prints
`solid: refused: <reason>` to stderr and exits 3 before the editor main runs; alt's own refusals (exit 3) pass through.
Engine modules are reached through importlib only (the importer package stays standard-library only).
"""
import ast
import importlib
import importlib.util
import os
import sys

STEP = "doa2u_body_writer"
FUNCTION = "main"
STEP_FLAG = "--solid-step"
BASE_FLAG = "--alt-base"           # alt_worker.BASE_FLAG (read before alt_worker is loaded)
REFUSED_EXIT = 3
SOLID_ROUTES = (0, 2, 6, 7)
TARGET = "blend"
RULE = "route in (1, 3, 4) or opacity < 1"                                    # the editor's rule, as ast.unparse writes it
SOLID_RULE = "route in (1,3,4) or (opacity<1 and route not in (0,2,6,7))"     # P1's text
MARK = "solid: rule installed in doa2u_body_writer (pid %d)"
ALT_WORKER = os.path.join(os.path.dirname(os.path.abspath(__file__)), "alt_worker.py")


class SolidRefused(Exception):
    pass


def solid(route, opacity):
    """True for a material the rewrite turns solid: a direct route (0, 2, 6, 7) with diffuse alpha below 1."""
    return route in SOLID_ROUTES and opacity < 1


def _is_rule(node):
    return (isinstance(node, ast.Assign) and len(node.targets) == 1 and isinstance(node.targets[0], ast.Name)
            and node.targets[0].id == TARGET and ast.unparse(node.value) == RULE)


def patch_tree(source, filename=STEP + ".py"):
    """The module's tree with its one rule statement inside the top-level `def main` rewritten to P1's text;
    SolidRefused unless `def main` exists once and holds exactly one such statement (one outside main is no match)."""
    tree = ast.parse(source, filename)
    mains = [n for n in tree.body if isinstance(n, ast.FunctionDef) and n.name == FUNCTION]
    if len(mains) != 1:
        raise SolidRefused("%s: found %d top-level 'def %s', expected 1" % (filename, len(mains), FUNCTION))
    found = []
    for parent in ast.walk(mains[0]):
        for field in ("body", "orelse", "finalbody"):
            block = getattr(parent, field, None)
            if isinstance(block, list):
                found.extend((block, i) for i, node in enumerate(block) if _is_rule(node))
    if len(found) != 1:
        raise SolidRefused("%s: found %d statements '%s = %s' in def %s, expected exactly 1"
                           % (filename, len(found), TARGET, RULE, FUNCTION))
    block, i = found[0]
    block[i] = ast.copy_location(ast.parse(TARGET + "=" + SOLID_RULE).body[0], block[i])
    return ast.fix_missing_locations(tree)


def patch_source(source, filename=STEP + ".py"):
    """patch_tree compiled with `filename` (the zip member's path in step mode)."""
    return compile(patch_tree(source, filename), filename, "exec", dont_inherit=True)


def install_rule():
    """The body writer read from its spec, rewritten, executed and installed as sys.modules[STEP]
    (pivot_worker.step_mode's method). SolidRefused when it cannot be found."""
    try:
        spec = importlib.util.find_spec(STEP)
    except (ImportError, ValueError):
        spec = None
    if spec is None or not spec.origin or spec.loader is None:
        raise SolidRefused("%s not found or without a source loader (found %s)" % (STEP, spec and spec.origin))
    code = patch_source(spec.loader.get_source(STEP), spec.origin)
    module = importlib.util.module_from_spec(spec)
    sys.modules[STEP] = module
    try:
        exec(code, module.__dict__)
    except BaseException:
        sys.modules.pop(STEP, None)
        raise
    return module


def _alt():
    """alt_worker.py from this folder, by file path, a fresh module per call; SolidRefused when it cannot be loaded."""
    try:
        spec = importlib.util.spec_from_file_location("doa2u_alt_worker", ALT_WORKER)
        module = importlib.util.module_from_spec(spec)
        spec.loader.exec_module(module)
    except (OSError, ImportError, SyntaxError) as e:
        raise SolidRefused("cannot load %s (%s: %s)" % (ALT_WORKER, type(e).__name__, e))
    return module


def top_mode(alt, argv):
    me = os.path.abspath(__file__)

    def step_command(python, _alt_path, base, mode, config):
        command = [python, "-X", "utf8", "-E", "-s", "-B", me, STEP_FLAG, alt.STEP_FLAG, alt.BASE_FLAG, base,
                   "--step", STEP]
        if mode:
            command.append(mode)
        return [*command, "--config", config]

    alt.step_command = step_command
    return alt.main(argv)


def step_mode(alt, argv):
    original = alt.install

    def install(engine, base=None):
        install_rule()
        print(MARK % os.getpid(), flush=True)
        return original(engine, base)

    alt.install = install
    return alt.main([a for a in argv if a != STEP_FLAG])


def main(argv=None):
    argv = list(sys.argv[1:] if argv is None else argv)
    try:
        if BASE_FLAG in argv and argv[argv.index(BASE_FLAG) + 1:argv.index(BASE_FLAG) + 2] == ["pivot"]:
            raise SolidRefused("base pivot: pivot_worker's step mode re-patches %s from source and would drop the "
                               "solid rule" % STEP)
        alt = _alt()
        return (step_mode if STEP_FLAG in argv else top_mode)(alt, argv)
    except SolidRefused as e:
        print("solid: refused: %s" % e, file=sys.stderr, flush=True)
        return REFUSED_EXIT


if __name__ == "__main__":
    sys.exit(main())
