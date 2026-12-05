"""The alternate chain binding (DOA2U looks fix 2b; design D1, D1b, D2; plan P1-P4). Our code (MIT), except the
packing lines in write_binding, which are copied from the DOA4 Character Editor v5 engine (see there). It runs under
the editor's embedded Python and changes nothing in the editor's files.

A DOA2U hair chain can carry a second (alternate) mesh binding at source record +0x60 that moves the see-through hair
layer (chain_mesh.py:16-22 `bindings`). The editor's chain writer writes only the main binding and zeroes the converted
record's +0x60 (doa2u_chain_writer.py:66-72); its layout makes only main-binding targets writable (doa2u_layout.py:49-53).
This wrapper runs the editor's step `doa2u_body_writer` with two engine functions replaced in that child process only:
  doa2u_chain_writer.costume_physics: after the editor's own writer, each chain's alternate is appended as a five-word
    block (pattern, offsets, mapping, 0, normal program) written exactly as the main binding's, and the record's +0x60
    points at it (add_alternates);
  doa2u_layout.layout: with full physics, each alternate target joins the writable set `dynamic` (alternate_targets).
Both use one predicate, `alternate`, so "block written" and "target writable" cannot disagree.

The body writer imports both names inside functions at call time (doa2u_body_writer.py:37 inside make_cat, :81 inside
main), so setting the module attributes before the step's main runs is enough. Two modes, as pivot_worker.py:
  top mode `python -B alt_worker.py --alt-base editor|pivot <editor worker args>`: pivot_worker's bootstrap, then
    cli.script wrapped so that the step doa2u_body_writer runs as `<python> -B alt_worker.py --alt-step --alt-base
    <base> --step doa2u_body_writer [mode] --config <cfg>`; every other step unchanged; the editor worker's main runs
    with --alt-base removed.
  step mode: pivot_worker's bootstrap, the process checks (exit 3 `alternate: refused: <reason>` before anything runs),
    install(); base editor -> the editor worker's main; base pivot -> pivot_worker.step_mode (its body writer patch
    and MARK line), the alt flags removed in both. Each chain with an alternate prints one line (they land in
    build/logs/doa2u_body_writer.log).
pivot_worker.py is loaded by file path from this folder and never edited. Engine modules are reached through importlib
only (the importer package stays standard-library only).
"""
import importlib
import importlib.util
import os
import struct
import sys
import types
from pathlib import Path

STEP = "doa2u_body_writer"
STEP_FLAG = "--alt-step"
BASE_FLAG = "--alt-base"
BASES = ("editor", "pivot")
REFUSED_EXIT = 3
SLOT = 0x60                      # converted chain record: the alternate binding's block offset
NO_ALTERNATE = "no alternate"
INSTALLED = "alternate: writer installed (pid %d, base %s)"


class AltRefused(Exception):
    pass


def _pattern(cat, binding):
    """(tag, object) of a binding's pattern word, as the engine reads it (doa2u_chain_writer.py:66)."""
    return struct.unpack_from("<hH", cat.data, binding[0])


def alternate(cat, chain, ids, engine):
    """P1: the chain's second binding and its object when the alternate can be written, else the reason it cannot."""
    found = engine.bindings(cat, chain)
    if len(found) < 2:
        return NO_ALTERNATE
    if len(found) > 2:
        return "more than one alternate"
    binding = found[1]
    if binding[0] is None:              # a zero pattern pointer (bindings() maps 0 to None, chain_mesh.py:21)
        return "alternate has no pattern"
    tag, obj = _pattern(cat, binding)
    if tag not in (-2, -1):
        return "alternate tag %d is not a direct/anchored binding" % tag
    if chain.mode != 1:
        return "chain mode %d" % chain.mode
    if obj not in ids:
        return "object %d has no mapped id" % obj
    return binding, obj


def write_binding(block, cat, chain, binding, ids, engine):
    """P2: append one direct/anchored binding to `block` exactly as costume_physics appends a main binding, and return
    its five words (pattern, offsets, mapping, 0, normal program or 0), block-relative.

    The packing lines below are copied from the DOA4 Character Editor v5 engine, doa2u_chain_writer.py:75-85
    (costume_physics, the tag -2/-1 branch), by cambion0685 (Discord), used with the author's permission
    (THIRD_PARTY_NOTICES.md, "DOA4 Character Editor v5"). Only the destination of each offset differs: returned here
    instead of put at record +0x4c..+0x5c."""
    tag, oi = _pattern(cat, binding)
    groups, destinations, _ = engine.mapped_destinations(cat, chain, binding)
    pattern_at = engine.append(block, struct.pack('>hH', tag, ids[oi]))
    offsets = b''.join(b''.join(struct.pack('>4f', *v, 0.) for v in group) + struct.pack('>4f', 999., 0., 0., 0.)
                       for group in groups)
    offsets_at = engine.append(block, offsets)
    mapping = []
    for run in destinations:
        if not run:
            mapping.append(0xffffffff)
        else:
            mapping.extend(v | int(i < len(run) - 1) for i, v in enumerate(run))
    mapping_at = engine.append(block, struct.pack('>' + str(len(mapping)) + 'I', *mapping))
    normal_at = engine.normal_program(block, cat, binding[4], engine.eye3) if binding[4] else 0
    return pattern_at, offsets_at, mapping_at, 0, normal_at


def add_alternates(block, rows, cat, ids, engine):
    """P3: the physics block with each chain row's alternate appended and its record's +0x60 pointing at the five-word
    block, plus one report dict per chain row that has an alternate. Bytes before the old end change only at the
    written +0x60 slots; a refused alternate leaves its record untouched. ValueError if a slot to write is not zero."""
    out = bytearray(block)
    report = []
    for row in rows:
        if row.get("kind") != 1:
            continue
        chain = engine.Chain.read(cat, row["source_offset"])
        found = engine.bindings(cat, chain)
        if len(found) < 2:
            continue
        entry = dict(source_offset=row["source_offset"], record_offset=row["record_offset"],
                     object=_pattern(cat, found[1])[1] if found[1][0] is not None else None, status="refused",
                     reason=None, block_at=None)
        result = alternate(cat, chain, ids, engine)
        if isinstance(result, str):
            entry["reason"] = result
        else:
            slot = row["record_offset"] + SLOT
            held = struct.unpack_from(">I", out, slot)[0]
            if held:
                raise ValueError("chain record at %#x: +0x60 already holds %#x (never overwritten)"
                                 % (row["record_offset"], held))
            words = write_binding(out, cat, chain, result[0], ids, engine)
            entry["block_at"] = engine.append(out, struct.pack(">5I", *words))
            engine.put(out, slot, entry["block_at"])
            entry["status"] = "written"
        report.append(entry)
    return bytes(out), report


def alternate_targets(cat, ids, engine):
    """P1 over every tag-1 row of cat.directory: the objects whose alternate add_alternates writes."""
    targets = set()
    for entry in cat.directory:
        if entry["tag"] != 1:
            continue
        result = alternate(cat, engine.Chain.read(cat, entry["offset"]), ids, engine)
        if not isinstance(result, str):
            targets.add(result[1])
    return targets


def install(engine, base=None):
    """P4: replace engine.chain_writer.costume_physics and engine.layout.layout with the wrapped versions."""
    chain_writer, layout_module = engine.chain_writer, engine.layout
    original_physics, original_layout = chain_writer.costume_physics, layout_module.layout

    def costume_physics(cat, ids, *args, **kwargs):
        block, rows = original_physics(cat, ids, *args, **kwargs)
        block, report = add_alternates(block, rows, cat, ids, engine)
        for entry in report:
            head = "alternate: %#x object %s" % (entry["source_offset"], entry["object"])
            if entry["status"] == "written":
                print("%s written at %#x" % (head, entry["block_at"]), flush=True)
            else:
                print("%s refused: %s" % (head, entry["reason"]), flush=True)
        return block, rows

    def layout(source, cat, full_physics=True):
        plan = original_layout(source, cat, full_physics)
        if not full_physics:
            return plan                      # costume_physics does not run then (doa2u_body_writer.py:36-38)
        ids = plan["ids"]
        targets = alternate_targets(cat, ids, engine)
        return dict(plan, dynamic=sorted(set(plan["dynamic"]) | (targets & set(ids))))

    chain_writer.costume_physics = costume_physics
    layout_module.layout = layout
    print(INSTALLED % (os.getpid(), base), flush=True)


def _import(name):
    try:
        return importlib.import_module(name)
    except ImportError as e:
        raise AltRefused("cannot import %s: %s" % (name, e))


def load_engine():
    """The engine namespace the functions above read: the names costume_physics itself resolves (its module's globals),
    normal_program and numpy's eye(3) (doa2u_chain_writer.py:84-85). AltRefused when a wrapped attribute is missing."""
    chain_writer, layout_module = _import("doa2u_chain_writer"), _import("doa2u_layout")
    for module, name in ((chain_writer, "costume_physics"), (layout_module, "layout")):
        if not callable(getattr(module, name, None)):
            raise AltRefused("%s has no %s" % (module.__name__, name))
    names = {}
    for name in ("bindings", "Chain", "mapped_destinations", "append", "put"):
        if not hasattr(chain_writer, name):
            raise AltRefused("%s has no %s" % (chain_writer.__name__, name))
        names[name] = getattr(chain_writer, name)
    normal_writer = _import("doa2u_normal_writer")
    if not hasattr(normal_writer, "normal_program"):
        raise AltRefused("doa2u_normal_writer has no normal_program")
    return types.SimpleNamespace(normal_program=normal_writer.normal_program, eye3=_import("numpy").eye(3),
                                 chain_writer=chain_writer, layout=layout_module, **names)


PIVOT_WORKER = os.path.join(os.path.dirname(os.path.abspath(__file__)), "pivot_worker.py")


def _pivot():
    """pivot_worker.py from this folder, by file path (it is a script beside this one, never edited); AltRefused when
    it cannot be loaded."""
    try:
        spec = importlib.util.spec_from_file_location("doa2u_pivot_worker", PIVOT_WORKER)
        module = importlib.util.module_from_spec(spec)
        spec.loader.exec_module(module)
    except (OSError, ImportError, SyntaxError) as e:
        raise AltRefused("cannot load %s (%s: %s)" % (PIVOT_WORKER, type(e).__name__, e))
    return module


def _check_step(engine_zip):
    try:
        spec = importlib.util.find_spec(STEP)
    except (ImportError, ValueError):
        spec = None
    origin = spec.origin if spec is not None else None
    if not origin or not os.path.normcase(origin).startswith(os.path.normcase(str(engine_zip))):
        raise AltRefused("%s not found in %s (found %s)" % (STEP, engine_zip, origin))


def parse(argv):
    """(base, argv without --alt-step and --alt-base <base>); AltRefused for a missing or unknown base."""
    if BASE_FLAG not in argv:
        raise AltRefused("no %s given (editor or pivot)" % BASE_FLAG)
    at = argv.index(BASE_FLAG)
    base = argv[at + 1] if at + 1 < len(argv) else None
    if base not in BASES:
        raise AltRefused("unknown %s %r (editor or pivot)" % (BASE_FLAG, base))
    rest = argv[:at] + argv[at + 2:]
    return base, [a for a in rest if a != STEP_FLAG]


def step_command(python, me, base, mode, config):
    command = [python, "-X", "utf8", "-E", "-s", "-B", me, STEP_FLAG, BASE_FLAG, base, "--step", STEP]
    if mode:
        command.append(mode)
    return [*command, "--config", config]


def _editor_main(rest):
    sys.argv = [sys.argv[0]] + rest
    importlib.import_module("tools.character_editor_app.worker").main()


def top_mode(pivot, base, rest):
    pivot._bootstrap()
    cli = importlib.import_module("tools.doa2u_resources.cli")
    if hasattr(pivot, "isolate_cli"):
        pivot.isolate_cli(cli)
    original, me = cli.script, os.path.abspath(__file__)

    def script(name, config, log, mode=None):
        if Path(name).stem != STEP:
            return original(name, config, log, mode)
        return cli.execute(step_command(sys.executable, me, base, mode, config), log)

    cli.script = script
    _editor_main(rest)


def step_mode(pivot, base, rest):
    _, engine_zip = pivot._bootstrap()
    _check_step(engine_zip)
    install(load_engine(), base)
    if base == "pivot":
        pivot.step_mode(rest)
    else:
        _editor_main(rest)


def main(argv=None):
    argv = list(sys.argv[1:] if argv is None else argv)
    refused = (AltRefused,)            # read when an exception is handled: pivot's class joins once pivot is loaded
    try:
        pivot = _pivot()
        refused = (AltRefused, pivot.PivotRefused)
        base, rest = parse(argv)
        (step_mode if STEP_FLAG in argv else top_mode)(pivot, base, rest)
    except refused as e:
        print("alternate: refused: %s" % e, file=sys.stderr, flush=True)
        return REFUSED_EXIT
    return 0


if __name__ == "__main__":
    sys.exit(main())
