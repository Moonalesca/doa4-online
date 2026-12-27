"""Reads function bodies of generated/default the way the hand copies in src are written.

The manifest keeps CTR, CR, XER and the reservation in locals (ctr_as_local, cr_as_local, xer_as_local,
reserved_as_local). The CopyOf_ functions in src keep them in ctx: lines added to a copy, such as
`ctx.cr6.eq = false;` before a branch, must reach the register the copied branch reads.

The generator does not keep a function in a fixed file: a new codegen run spreads them anew. Look a function up by name
(generated_function), never by file number.
"""
import functools
import glob
import os
import re

GENERATED = os.path.join(os.path.dirname(os.path.dirname(os.path.abspath(__file__))), "generated", "default")

_DECLARATION = re.compile(r"\t(?:PPCCRRegister cr[0-7]|PPCRegister ctr|PPCXERRegister xer|PPCRegister reserved)\{\};")
_USE = re.compile(r"(?<![\w.])(cr[0-7]|ctr|xer|reserved)\b(?=[.,)])")


def fold_register_locals(lines):
    """The lines with those four register locals back in ctx: their declarations dropped, every use prefixed with ctx."""
    return [line if line.startswith("\t//") else _USE.sub(r"ctx.\1", line)
            for line in lines if not _DECLARATION.fullmatch(line)]


@functools.lru_cache(maxsize=None)
def _functions():
    """name -> its body lines as generated, for every DEFINE_REX_FUNC of generated/default (line ends normalised)."""
    out = {}
    files = sorted(glob.glob(os.path.join(GENERATED, "dead_or_alive_4_recomp.*.cpp")))
    if not files:
        raise LookupError(f"no generated code in {GENERATED}")
    for path in files:
        name, start = None, 0
        with open(path, encoding="utf-8", newline=None) as f:
            lines = f.read().split("\n")
        for i, line in enumerate(lines):
            if name is None:
                if line.startswith("DEFINE_REX_FUNC(") and line.endswith(") {"):
                    name, start = line[len("DEFINE_REX_FUNC("):-len(") {")], i + 1
            elif line == "}":
                if name in out:
                    raise LookupError(f"{name} is defined twice in generated/default")
                out[name] = lines[start:i]
                name = None
        if name is not None:
            raise LookupError(f"{name}: no closing line")
    return out


def generated_names():
    """Every generated function's name."""
    return list(_functions())


def generated_function(name):
    """The body lines of `name` (between its opening and closing line) from whichever file holds it, registers back in ctx."""
    if name not in _functions():
        raise LookupError(f"{name} is not in generated/default")
    return fold_register_locals(_functions()[name])
