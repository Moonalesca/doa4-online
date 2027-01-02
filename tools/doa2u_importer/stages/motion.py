"""motion.bin: the number tables one stage needs while it runs, in one file beside the stage.

The game reads it with src/doa4_doa2u_stage_motion.cpp, whose header describes the format; tests/host and tests/tools hold
the SHA-256 of one made-up file, so both sides keep to it. The same tables always give the same bytes, because the stage's
fingerprint covers them: entries in ascending order of their names, and every unused byte is 0.

A change of what the game reads (another table here, another layout of stage_dat.bin) goes with a new expected_stages.json,
whose stages_version is then one higher. The import page offers the stages again to whoever has a set with a lower one; until
then the game leaves out the old set's stages, with a line in its log for each. The list is made with `--write-expected`
over the old one: that is what raises the version. A list written to a new place starts at 1 again.
"""
import re
import struct

import numpy as np

MARK, VERSION = b"D2MO", 1
HEAD = struct.Struct("<4sII")            # mark, version, how many tables
ENTRY = struct.Struct("<24sB3III")       # name, type, sizes, place, length
TYPES = {1: np.dtype("<f4"), 2: np.dtype("<i2")}
NAME = re.compile(rb"[A-Za-z0-9_]{1,24}")
ALIGN = 16
MOST_COLUMNS = 4096      # and layers; the widest real table, an animal's points, has 424

# What the game's stage code reads, by stage; the names are those of tables.read_tables().
STAGE_TABLES = {
    "frozen_peaks": ("BunnyClips", "BunnyKeys", "Gl1CliffRimPts", "Gl1SlopeEdge", "Gl2Crystals", "Gl2Skylight", "Gl2SparkColors",
                     "Gl2SparkDrag", "GlSuns", "RabbitJoints", "RabbitParents"),
    "new_zack_island": ("BcHeroCrowns", "BcHeroTrunks", "BcSun"),
    "aquarium": ("BigSwimmerPts", "BigSwimmers", "ChainAnchors", "ChainMotion", "FishSchoolPts", "FishSchools", "FishSpeciesCounts", "JellyPos",
                 "MorphShark0Body", "MorphShark0Caust", "MorphShark1Body", "MorphShark1Caust", "MorphShark2Body",
                 "MorphShark2Caust", "MorphSpecialBody", "MorphWhaleBody", "MorphWhaleCaust", "SeaFishMotion", "SeaFishWag",
                 "SeaGodrayDrift", "SeaTunnel", "SpecialMotion", "SpecialWaypoints"),
}


def write_motion(stage, tables):
    """The stage's motion.bin out of read_tables()'s tables; the others are left out. KeyError when one is missing."""
    return pack({name: tables[name] for name in STAGE_TABLES[stage]})


def pack(tables):
    """The file of {name: array}: float32 or int16, one to three sizes; only the first may be 0 or over MOST_COLUMNS."""
    head, body = HEAD.pack(MARK, VERSION, len(tables)), b""
    start = HEAD.size + ENTRY.size * len(tables)
    for name in sorted(tables):
        table, raw_name = tables[name], name.encode("ascii", "replace")
        kind = next((k for k, dtype in TYPES.items() if table.dtype == dtype), None)
        if (kind is None or not 1 <= table.ndim <= 3 or not all(0 < n <= MOST_COLUMNS for n in table.shape[1:])
                or not NAME.fullmatch(raw_name)):
            raise ValueError("table %r (%s %s) does not fit into a motion file" % (name, table.dtype, table.shape))
        data = table.astype(TYPES[kind]).tobytes()
        body += bytes(-(start + len(body)) % ALIGN)
        head += ENTRY.pack(raw_name, kind, *(table.shape + (0, 0))[:3], start + len(body), len(data))
        body += data
    return head + body


def read_motion(data):
    """{name: read-only array}, in the file's order. ValueError with the same text as the game's reader for a damaged file."""
    if len(data) < HEAD.size:
        raise ValueError("the file ends inside its header")
    mark, version, count = HEAD.unpack_from(data)
    if mark != MARK:
        raise ValueError("not a motion file")
    if version != VERSION:
        raise ValueError("motion file version %d, not %d" % (version, VERSION))
    end = HEAD.size + ENTRY.size * count     # of what was read so far
    if end > len(data):
        raise ValueError("the file ends inside its list of tables")
    tables, before = {}, b""
    for i in range(count):
        field, kind, rows, columns, layers, place, length = ENTRY.unpack_from(data, HEAD.size + ENTRY.size * i)
        raw_name = field.rstrip(b"\0")
        if not NAME.fullmatch(raw_name):
            raise ValueError("table %d has a bad name" % i)
        name = raw_name.decode("ascii")
        if raw_name == before:
            raise ValueError("table %s is in the file twice" % name)
        if raw_name < before:
            raise ValueError("table %s is out of order" % name)
        if kind not in TYPES:
            raise ValueError("table %s has the unknown type %d" % (name, kind))
        if (layers and not columns) or rows * (columns or 1) * (layers or 1) * TYPES[kind].itemsize != length:
            raise ValueError("the sizes of table %s do not match its length" % name)
        if columns > MOST_COLUMNS or layers > MOST_COLUMNS:
            raise ValueError("table %s has more than %d columns or layers" % (name, MOST_COLUMNS))
        if place % ALIGN or place < end:
            raise ValueError("table %s starts at a bad place" % name)
        end = place + length
        if end > len(data):
            raise ValueError("table %s runs past the end of the file" % name)
        shape = (rows, columns, layers)[:3 if layers else 2 if columns else 1]
        tables[name] = np.frombuffer(data, TYPES[kind], length // TYPES[kind].itemsize, place).reshape(shape)
        before = raw_name
    return tables
