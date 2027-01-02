"""The DOA2U files that the command `stages` keeps, so that stages can be made again without the disc.

  <ud>/stages_work/sources/<name>         ENTRIES, each a file of its own, and DOA2.xbe, restored to the original
  <ud>/stages_work/sources/sources.txt    a line `file <name> <size> <sha1>` for each, sorted

run.py puts them there; this file knows their form. Every file is checked before one is used.
"""
import hashlib
import os
import re

from .. import load_data
from . import LOCKED, MISSING_FILE, StagesRefused

# What the stages are made from. src/doa4_doa2u_import_disc.cpp keeps the same entries when it copies a disc.
ENTRIES = ("env_BC.wva", "env_GL.wva", "env_SEA.wva", "sBC_dat.bin", "sGL1_dat.bin", "sSEA_dat.bin", "stage_BC.xpr", "stage_GL1.xpr",
           "stage_SEA.xpr",                                                 # datahdd.afs
           "pdg01.cat", "pdg01.xpr", "sGL2_dat.bin", "stage_GL2.xpr")       # datadvd.afs
XBE = "DOA2.xbe"
LIST = "sources.txt"
LINE = re.compile(rb"file ([A-Za-z0-9_]+\.[a-z]+) ([0-9]{1,10}) ([0-9a-f]{40})")


def read_file(path):
    """Every file of the user data folder that the command reads (a test makes it fail)."""
    with open(path, "rb") as f:
        return f.read()


def _get(folder, name):
    path = os.path.join(folder, name)
    try:
        return read_file(path)
    except OSError as e:
        in_use = isinstance(e, PermissionError) and os.path.isfile(path)
        raise StagesRefused(LOCKED if in_use else MISSING_FILE, name) from e


def write_list(files):
    """The bytes of sources.txt. files: {name: bytes}."""
    return "".join("file %s %d %s\n" % (name, len(files[name]), hashlib.sha1(files[name]).hexdigest()) for name in sorted(files)).encode("ascii")


def read(folder):
    """{name: bytes} of the kept files. `missing-file` with the name of one that is missing or not as it was; `locked` with the name
    of one that is in use, which says nothing about whether they are whole."""
    if not os.path.isdir(folder):
        raise StagesRefused(MISSING_FILE, "no DOA2U files were kept")
    lines = _get(folder, LIST).split(b"\n")
    rows = [LINE.fullmatch(line) for line in lines[:-1]]
    if lines[-1] or None in rows or sorted(row[1].decode("ascii") for row in rows) != sorted((*ENTRIES, XBE)):
        raise StagesRefused(MISSING_FILE, LIST)
    files = {}
    for row in rows:
        name = row[1].decode("ascii")
        files[name] = _get(folder, name)
        if (len(files[name]), hashlib.sha1(files[name]).hexdigest()) != (int(row[2]), row[3].decode("ascii")):
            raise StagesRefused(MISSING_FILE, name)
    if hashlib.sha256(files[XBE]).hexdigest() != load_data("pins.json")["doa2u_xbe"]["sha256"]:
        raise StagesRefused(MISSING_FILE, XBE)
    return files
