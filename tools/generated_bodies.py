"""Reads function bodies of generated/default the way the hand copies in src are written.

The manifest keeps CTR, CR, XER and the reservation in locals (ctr_as_local, cr_as_local, xer_as_local,
reserved_as_local). The CopyOf_ functions in src keep them in ctx: lines added to a copy, such as
`ctx.cr6.eq = false;` before a branch, must reach the register the copied branch reads.
"""
import re

_DECLARATION = re.compile(r"\t(?:PPCCRRegister cr[0-7]|PPCRegister ctr|PPCXERRegister xer|PPCRegister reserved)\{\};")
_USE = re.compile(r"(?<![\w.])(cr[0-7]|ctr|xer|reserved)\b(?=[.,)])")


def fold_register_locals(lines):
    """The lines with those four register locals back in ctx: their declarations dropped, every use prefixed with ctx."""
    return [line if line.startswith("\t//") else _USE.sub(r"ctx.\1", line)
            for line in lines if not _DECLARATION.fullmatch(line)]
