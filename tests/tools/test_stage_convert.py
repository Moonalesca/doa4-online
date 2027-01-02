"""Tests for the stage converter: tools/doa2u_importer/stages/ convert.py, sounds.py and pack.py.

  py -3 -B tests/tools/test_stage_convert.py -v        needs numpy and Pillow, so not -I with per-user packages

Most tests use small made-up game files that are built here. The rest needs the games and stage files made from them; a test whose
folder is not given in the environment says "skipped" with the variable's name:
  DOA2U_TEST_FOLDER        the folder that holds DOA2U's datahdd.afs, or the one above it
  DOA4_TEST_FOLDER         the folder that holds DOA4's stg.afs
  DOA2U_STAGES_REFERENCE   what THIS converter gave (class SameAsBefore): <stage>/original/ and <stage>/upscaled/ with stage.tp and
                           stage_dat.bin, <stage>/sounds/ with the sound files, <stage>/pictures/ with the finished pictures as
                           <name>.png. It holds since the upscaled set has the original set's meshes, materials, colours and soft edges.
                           A change that alters the output on purpose needs a new one, made in a folder that has only the pictures:
                             <the importer's python> tests/tools/test_stage_convert.py --make-reference <folder>
                           The upscaled files hold only for the numpy and Pillow they were made with.
  DOA2U_STAGES_OLD_OUTPUT  what the OLD converter gave, before it moved into the importer (class SameAsTheOldConverter): <stage>/
                           original/ with stage.tp and stage_dat.bin. It cannot be made with this code.
  DOA2U_STAGES_OLD_TREE    the tree that still has the old converter
A failed check names files and lengths, never a value.
"""
import ast
import contextlib
import hashlib
import importlib.util
import io
import math
import os
import random
import re
import struct
import sys
import tempfile
import unittest
import zlib
from unittest import mock

HERE = os.path.dirname(os.path.abspath(__file__))
TOOLS = os.path.normpath(os.path.join(HERE, "..", "..", "tools"))
sys.path.insert(0, TOOLS)

HAS_NUMPY = all(importlib.util.find_spec(name) is not None for name in ("numpy", "PIL"))
if HAS_NUMPY:
    import numpy as np
    from PIL import Image
    from doa2u_importer import sources as folders
    from doa2u_importer.stages import StageError, convert, doa2u_stage, doa4_stage, floor, hd_bc, hd_gl, pack, sounds
    from doa2u_importer.stages import tables as game_tables
    PEAKS, ISLAND, AQUARIUM = convert.STAGES

needs_numpy = unittest.skipUnless(HAS_NUMPY, "numpy or Pillow is not installed for this Python")


# ---- made-up game files --------------------------------------------------------------------------------------------


def archive(entries):
    """An AFS archive of {name: bytes}."""
    at, table, body = 8 + 8 * len(entries) + 8, b"", b""
    for data in entries.values():
        table += struct.pack("<II", at + len(body), len(data))
        body += data
    names = b"".join(name.encode("ascii").ljust(48, b"\0") for name in entries)
    table += struct.pack("<II", at + len(body), len(names))
    return struct.pack("<4sI", b"AFS\0", len(entries)) + table + body + names


def level_bytes(kind, w, h):
    if kind in (0x06, 0x07):
        return 4 * w * h
    return -(-w // 4) * -(-h // 4) * (8 if kind == 0x0C else 16)


def picture(number, kind=0x0C, side=16, levels=1):
    """(format, side, [bytes of a level]) of a square picture that no other number gives; its first block of DXT1 has a hole."""
    noise = random.Random(number * 7 + kind)
    data = [bytearray(noise.randbytes(level_bytes(kind, side >> k, side >> k))) if side >> k else b"" for k in range(levels)]
    if kind == 0x0C:
        data[0][:8] = struct.pack("<HHI", number, 0xFFFF, 0xFFFFFFFF)
    return kind, side, [bytes(level) for level in data]


def model(parts, pictures):
    """A stage model. parts: [(points of (x, y, z), [picture numbers])]; every part has its points in both buffers and is drawn as
    one strip per picture, from the first buffer and, for the first picture, from the second as well."""
    head = 0x14 + 0x14 + 4 * len(parts)
    blobs, at = [], 0x14 + 4 * len(parts) + 0x14
    pointers = []
    for points, numbers in parts:
        pointers.append(at)
        draws = [(0, n) for n in numbers] + [(1, n) for n in numbers[:1]]
        at += 0x90 + 0x90 * len(draws) + 0x14
        blobs.append((points, draws))
    size = at
    first_picture = 0x14 + size
    head = (first_picture + 20 * len(pictures) + 4 + 0x7FF) & ~0x7FF
    data, places = bytearray(), []
    for _, _, levels in pictures:
        places.append(len(data))
        data += b"".join(levels)
    out = bytearray(size)
    struct.pack_into("<4s4I", out, 0, b"MDL\0", len(parts), len(pictures), 0, len(parts))
    struct.pack_into("<%dI" % len(parts), out, 0x14, *pointers)
    for pointer, (points, draws) in zip(pointers, blobs):
        count = len(points)
        big = head + len(data)
        for i, (x, y, z) in enumerate(points):
            data += struct.pack("<8f", x, y, z, 0.0, 1.0, 0.0, (i % 4) / 4, (i // 4) / 4)
        small = head + len(data)
        for i, (x, y, z) in enumerate(points):
            data += struct.pack("<3fI2f", x, y, z, 0xFF808080, (i % 4) / 4, (i // 4) / 4)
        order = head + len(data)
        data += struct.pack("<%dH" % count, *range(count))
        struct.pack_into("<8I", out, pointer + 0x0C, count, big, count, order, count, small, count, order)
        for k, (buffer, number) in enumerate(draws):
            at = pointer + 0x90 + 0x90 * k
            struct.pack_into("<I4xI", out, at, 0x90, 0)
            struct.pack_into("<4f", out, at + 0x20, 1.0, 1.0, 1.0, 1.0)
            struct.pack_into("<I8xI", out, at + 0x60, 1, number)
            out[at + 0x79] = 4                                      # LOD bias in steps of -0.5
            struct.pack_into("<5I", out, at + 0x90 - 0x14, buffer << 16, 0, count - 2, 1, 0)
        struct.pack_into("<I", out, pointer + 0x90 + 0x90 * len(draws), 0x12345678)
    table = b"".join(struct.pack("<5I", 4 << 16 | 1, place, 0, kind << 8 | len(levels) << 16 | side.bit_length() - 1 << 20
                                 | side.bit_length() - 1 << 24, 0) for place, (kind, side, levels) in zip(places, pictures))
    raw = struct.pack("<4s4I", b"XPR0", head + len(data), head, 0, size) + bytes(out) + table + b"\xff" * 4
    return raw.ljust(head, b"\0") + bytes(data)


def patch_of(part, count=8):
    """A bumpy strip of points at a place of its own, near the middle of the stage."""
    x, z = part % 13 * 1.5 - 9, part % 11 * 1.5 - 7
    return [(x + i % 2 * 1.25, 0.01 * (i % 3) + part / 1000, z + i // 2 * 0.75) for i in range(count)]


SKY = [(math.cos(i) * 700, 80.0 * (i % 3), math.sin(i) * 700) for i in range(12)]


def stage_picture(number):
    """Every kind of picture with 1 to 5 levels, down to 1 x 1."""
    return picture(number, (0x0C, 0x0C, 0x0F, 0x06, 0x0E)[number % 5], levels=1 + number // 5 % 5)


def stage_model(parts, pictures, drawn_with, sky, many=()):
    """drawn_with: {part: [picture numbers]} where the converter looks for certain pictures; the others go around."""
    return model([(SKY if part == sky else patch_of(part, 100 if part in many else 8), drawn_with.get(part, [part % pictures]))
                  for part in range(parts)], [stage_picture(i) for i in range(pictures)])


def sections(*parts):
    """A s*_dat.bin: the places of its sections, then these."""
    at, table = 4 * len(parts), b""
    for part in parts:
        table += struct.pack("<I", at)
        at += len(part)
    return table + b"".join(parts)


FLOOR_SIDE = 48


def height_map(level):
    rows = b"".join(struct.pack("<H", level + (i + k) % 7) for i in range(FLOOR_SIDE) for k in range(FLOOR_SIDE))
    return struct.pack("<3I", 12, 12 + len(rows), 0) + rows


def walls():
    corners = [(-9.0, 0.0, -8.0), (9.0, 0.0, -8.0), (9.0, 0.0, 9.0), (-9.0, 0.0, 9.0)]
    edges = [(0, 1, 0, 0x12), (1, 2, 0x4000, 0x1F), (2, 3, 0x8000, 0x21), (3, 0, 0xC000, 0x16)]
    points = b"".join(struct.pack("<3f", *c) for c in corners)
    lines = b"".join(struct.pack("<4H", *e) for e in edges)
    return struct.pack("<6I", 0x18, 0x18, 0x18 + len(points), 0x18 + len(points) + len(lines), 0, 0) + points + lines


def shields(count):
    """A PVX section: shapes that fade, one triangle each."""
    one = struct.pack("<2I", 0, 0) + struct.pack("<2I4f", 0x20, 0x20 + 4 + 36, 1.0, 2.0, 3.0, 4.0)
    one += struct.pack("<I9f", 3, *range(9)) + struct.pack("<4I", 1, 0, 1, 2)
    start = 0x14 + 4 * count
    return b"PVX\0" + bytes(12) + struct.pack("<I", count) + b"".join(
        struct.pack("<I", start + len(one) * i) for i in range(count)) + one * count


def palms_and_boats():
    head = [0] * 16
    head[0], head[5], head[8], head[11] = 3, 69, 69, 2
    rows = b"".join(struct.pack("<9f", i * 0.5 - 17, 0.0, 12.0, 0.0, i * 5.0, 0.0, 1.0, 1.0, 1.0).ljust(0x40, b"\0") for i in range(140))
    return struct.pack("<16I", *head) + rows


RABBIT_KEY = 0x1234


def rabbit_model(pictures=3, side=16):
    """The rabbit's model before it is scrambled: 29 parts."""
    parts = [([(x / 10, y / 10, z / 10) for x, y, z in patch_of(i)], [i % pictures]) for i in range(29)]
    return model(parts, [picture(500 + i, side=side) for i in range(pictures)])


def rabbit_shape(raw):
    shape = game_tables.unscramble(raw, 0x0C, len(raw) - 0x0C, RABBIT_KEY)
    return struct.pack("<I", 0x30525058 ^ RABBIT_KEY) + shape[4:]


def rabbit():
    """The two scrambled files of the rabbit: its model and 24 joints."""
    key = RABBIT_KEY
    joints = bytearray(0x13C + 24 * 16)
    struct.pack_into("<I", joints, 0x10, len(joints) - 0x14)
    for i in range(24):
        struct.pack_into("<3f", joints, 0x13C + 16 * i, 0.01 * i, 0.02, -0.01 * i)
    return rabbit_shape(rabbit_model()), game_tables.unscramble(bytes(joints), 0x14, len(joints) - 0x14, key)


def bits(value):
    return struct.unpack("<I", struct.pack("<f", value))[0]


def made_up_tables():
    """The tables the converter asks for, in the shapes of tables.py, with numbers of our own."""
    floor = [bits(0.5), bits(1024.0), bits(-0.25), bits(-11.0), bits(-10.0), FLOOR_SIDE, FLOOR_SIDE]
    made_up = {
        "ShorePalmKinds": np.arange(69, dtype="<i4") % 5,
        "HeroPalms": np.array([[244 + i % 2, i * 3 - 8, 0.5, i - 3, 0.1, 0.2, 0.0] for i in range(6)], "<f8"),
        "HeroFrondRing": np.array([[0.1, 0.2, i / 2, 1.0] for i in range(12)], "<f8"),
        "HeroCrownPos": np.array([[0.1, 5.0, 0.2], [0.2, 6.0, 0.1]], "<f8"),
        "Gl1FadeParts": np.array([[75, 1, 0], [76, 2, 3]], "<i4"), "Gl2FadeParts": np.array([[203, 1, 0], [204, 2, 3]], "<i4"),
        "SeaFadeParts": np.array([[82, 1, 0]], "<i4"), "SeaCutoutTextures": np.array([36, 45], "<i4"),
        "FloorHmaps": np.array([floor] * 4, "<u4"), "Gl1SlopeEdge": np.array([[2, 6], [1, 7], [0, 8]], "<f4"),
        "CrystalBoxes": np.array([[i, i - 2, 2.5] for i in range(5)], "<f8"),
        "RabbitBones": np.array([[b, b - 1] for b in range(15)], "<i4"),
        "RabbitSleevePairs": np.array([[15 + b, b, b + 1] for b in range(14)], "<i4"),
        "RabbitPartBones": np.array([[b, b] for b in range(15)] + [[15 + b, b + 1] for b in range(14)], "<i4"),
        "KelpSpots": np.array([[i, 3 - i] for i in range(5)], "<f8"),
        "CausticSeq1": np.arange(32, dtype="<i2"), "CausticSeq2": np.arange(124, 155, dtype="<i2") % 154,
        "SeaFishKinds": np.array([[28 + i, 2, i % 2] for i in range(18)], "<i4"),
    }
    return made_up


def wave_file(*waves):
    """A .wva file of (channels, rate, blocks of ADPCM)."""
    at, table, body = 4 + 4 * len(waves), b"", b""
    for ch, rate, data in waves:
        table += struct.pack("<I", at + len(body))
        body += struct.pack("<IHHIIHH", len(data), 0x69, ch, rate, 0, 36 * ch, 4).ljust(0x20, b"\0") + data
    return struct.pack("<I", len(waves)) + table + body


def noise_waves(count):
    waves = []
    for i in range(count):
        ch, noise = 1 + i % 2, random.Random(i)
        blocks = b"".join(b"".join(struct.pack("<hBx", noise.randrange(-9000, 9000), noise.randrange(89)) for _ in range(ch))
                          + noise.randbytes(32 * ch) for _ in range(40))
        waves.append((ch, 16000 + i, blocks))
    return wave_file(*waves)


GAME_FILES = {}


def game_files():
    """{archive: {name: bytes}}, made once."""
    if not GAME_FILES:
        peaks = {**dict.fromkeys(range(87, 152), [142]), 86: [141], 152: [100, 142], 165: [129], 157: [130, 158]}
        cave = {**dict.fromkeys(range(82, 93), [129]), 118: [137], 119: [130], **dict.fromkeys(range(122, 127), [129, 99, 127])}
        island = {**{part: [29 + part % 2] for part in range(236, 244)}, **{part: [7 + part % 3] for part in range(285, 329)},
                  0: [126, 127, 128], 216: [156], 266: [153, 150], 62: [141, 143], 244: [157], 245: [157], 25: [137],
                  **dict.fromkeys((165, 176, 184), [21])}
        water = {40: [46, 47, 48], 88: [62], 93: [77, 80], 94: [81], 95: [122], 96: [121]}
        shape, joints = rabbit()
        made_up_files = {
            "datahdd.afs": {
                "stage_BC.xpr": stage_model(332, 165, island, 77, (165, 176, 184)),
                "sBC_dat.bin": sections(palms_and_boats(), height_map(0x100), walls()),
                "stage_SEA.xpr": stage_model(138, 154, water, 14), "sSEA_dat.bin": sections(height_map(0x100), shields(17), walls()),
                "stage_GL1.xpr": stage_model(261, 163, peaks, 248), "sGL1_dat.bin": sections(height_map(0x100), bytes(16), shields(10), walls()),
                "env_GL.wva": noise_waves(14), "env_BC.wva": noise_waves(15), "env_SEA.wva": noise_waves(3)},
            "datadvd.afs": {
                "stage_GL2.xpr": stage_model(215, 167, cave, 169), "sGL2_dat.bin": sections(height_map(0x100), shields(12), walls()),
                "pdg01.xpr": shape, "pdg01.cat": joints},
            "stg.afs": {"stage_AQU.tp": struct.pack(">4s3I", b"XPR2", 0, 0, 4) + bytes(48) + struct.pack(">4s3I", b"USER", 0x80, 0x20, 0)
                        + bytes(0x8C - 0x50) + bytes(range(0x20)), "sBRI_dat.bin": b"rabbit"}}
        GAME_FILES.update(made_up_files)
    return GAME_FILES


class Files:
    """A folder with the made-up archives, with some entries exchanged ({name: bytes}; None leaves one out)."""

    def __init__(self, **changed):
        self.folder = tempfile.TemporaryDirectory()
        changed = {name.replace("__", "."): data for name, data in changed.items()}
        for file, entries in game_files().items():
            kept = {name: changed.get(name, data) for name, data in entries.items()}
            self.write(file, archive({name: data for name, data in kept.items() if data is not None}))
        self.write("DOA2.xbe", b"program")

    def path(self, name):
        return os.path.join(self.folder.name, name)

    def write(self, name, data):
        with open(self.path(name), "wb") as f:
            f.write(data)

    def sources(self):
        return convert.StageSources(*map(self.path, ("datahdd.afs", "datadvd.afs", "stg.afs", "DOA2.xbe")))

    def __enter__(self):
        return self

    def __exit__(self, *_):
        self.folder.cleanup()


def changed(data, at, form, *values):
    """The data with other values at one place."""
    data = bytearray(data)
    struct.pack_into(form, data, at, *values)
    return bytes(data)


def with_made_up_tables(test):
    return mock.patch.object(convert, "read_tables", lambda **_: made_up_tables())(test) if HAS_NUMPY else test


def stage_file(data):
    """[(kind, head)] of a stage.tp's resources."""
    mark, _, size = struct.unpack_from(">4sII", data, 0)
    count = struct.unpack_from(">I", data, 12)[0]
    rows = [struct.unpack_from(">4sIII", data, 16 + 16 * i) for i in range(count)]
    return mark, size, [(kind, data[12 + at:12 + at + length]) for kind, at, length, _ in rows]


def rounded(value, step):
    return -(-value // step) * step


def tiled_place(x, y, pitch, log2_size):
    """Where the 360's GPU looks for a block of a picture (ReXGlue's GetTiledOffset2D)."""
    outer = ((x >> 5) + (y >> 5) * (pitch >> 5)) << (log2_size + 7)
    inner = ((x & 7) + ((y & 0xE) << 2)) << log2_size
    place = outer + ((inner & ~0xF) << 1) + (inner & 0xF) + ((y & 1) << 4)
    return (((place & ~0x1FF) << 3) + ((y & 16) << 7) + ((place & 0x1C0) << 2) + ((((y & 8) >> 2) + (x >> 3) & 3) << 6) + (place & 0x3F))


def levels_as_drawn(stage):
    """[[bytes of a level, rows from the top]] of a stage.tp's pictures, read by the rules the GPU code has for a picture without
    packed levels (ReXGlue's GetGuestTextureLayout): each level in whole tiles of 32 x 32 blocks and whole pages of 4096."""
    mark, _, resources = stage_file(stage)
    pool, found = 12 + struct.unpack_from(">I", stage, 4)[0], []
    for kind, head in resources:
        if kind != b"TX2D":
            continue
        _, base, size, _, count, small = struct.unpack_from(">6I", head, 0x10)
        assert not small & 0x800, "packed levels"
        across, log2_size, swap = {0x52: (4, 3, 2), 0x53: (4, 4, 2), 0x54: (4, 4, 2), 0x86: (1, 2, 4)}[base & 0xFF]
        w, h, last = (size & 0x1FFF) + 1, (size >> 13 & 0x1FFF) + 1, count >> 6 & 15
        assert last or not small >> 12, "a place for small levels that are not there"
        at, levels = pool + (base & 0xFFFFF000), []
        for k in range(last + 1):
            if k == 1:
                at = pool + (small & 0xFFFFF000)
            wide, high = rounded(max(1, w >> k), across) // across, rounded(max(1, h >> k), across) // across
            pitch, one = rounded(wide, 32), 1 << log2_size
            rows = bytearray()
            for y in range(high):
                for x in range(wide):
                    place = at + tiled_place(x, y, pitch, log2_size)
                    rows += stage[place:place + one]
            for part in range(swap // 2):                       # the 360 is big-endian: pairs or fours of bytes stand turned round
                a, b = rows[part::swap], rows[swap - 1 - part::swap]
                rows[part::swap], rows[swap - 1 - part::swap] = b, a
            levels.append(bytes(rows))
            at += rounded(pitch * rounded(high, 32) * one, 4096)
        found.append(levels)
    return found


def formats_and_sizes(stage):
    """[(format, width, height)] of a stage.tp's pictures"""
    words = [struct.unpack_from(">2I", head, 0x14) for kind, head in stage_file(stage)[2] if kind == b"TX2D"]
    return [(base & 0xFF, (size & 0x1FFF) + 1, (size >> 13 & 0x1FFF) + 1) for base, size in words]


def in_rows(kind, w, h, data):
    """A level of DOA2U's file with its rows from the top: the Xbox keeps uncompressed points in Z order."""
    if kind not in (0x06, 0x07):
        return data
    rows = bytearray(len(data))
    for y in range(h):
        for x in range(w):
            place = bit = 0
            for k in range(16):
                for value, side in ((x, w), (y, h)):
                    if side >> k > 1:
                        place |= (value >> k & 1) << bit
                        bit += 1
            rows[4 * (y * w + x):4 * (y * w + x) + 4] = data[4 * place:4 * place + 4]
    return bytes(rows)


def lod_biases(stage):
    """{(mark, picture): [LOD bias]} of the first layer of a stage.tp's materials; the hidden third part is left out."""
    geometry, found = stage_file(stage)[2][1][1], {}
    word = lambda at: struct.unpack_from(">I", geometry, at)[0]
    for part in range(2):
        part = word(word(0x20) + 4 * part)
        for k in range(word(part + 0x14)):
            at = part + word(part + word(part + 0x20) + 4 * k)
            layer = at + word(at + 0x1C)
            found.setdefault((word(at + 4), word(layer + 8)), []).append(struct.unpack_from(">f", geometry, layer + 0x24)[0])
    return found


# ---- the converter -------------------------------------------------------------------------------------------------


class Refusals(unittest.TestCase):
    @contextlib.contextmanager
    def refused(self, code, text):
        with self.assertRaises(StageError) as e:
            yield
        self.assertEqual(e.exception.code, code, e.exception)
        self.assertIn(text, e.exception.text)


@needs_numpy
@mock.patch("sys.stdout", new_callable=io.StringIO)
class MadeUpStages(Refusals):
    @with_made_up_tables
    def test_every_stage_is_built_and_says_what_it_did_only_to_log(self, out):
        with Files() as files:
            for name in convert.STAGES:
                with self.subTest(name):
                    lines = []
                    stage, floor = convert.build_stage(name, files.sources(), log=lines.append)
                    mark, size, resources = stage_file(stage)
                    self.assertEqual(mark, b"XPR2")
                    self.assertEqual(resources[3][1], bytes(range(0x20)))           # DOA4's own part is taken over
                    kinds = [kind for kind, _ in resources]
                    self.assertEqual(kinds.count(b"VBUF"), kinds.count(b"IBUF"))
                    # both levels of Frozen Peaks have the same first 163 pictures here: each is stored once
                    self.assertEqual(kinds.count(b"TX2D"), {PEAKS: 167 + 9, ISLAND: 165 + 3, AQUARIUM: 154 + 1}[name])
                    self.assertEqual((floor[4:8], struct.unpack_from(">I", floor, 0x38)[0]),
                                     (b"D2UC", {PEAKS: 1, ISLAND: 2, AQUARIUM: 3}[name]))
                    self.assertEqual(struct.unpack_from(">I", floor, struct.unpack_from(">I", floor, 0x30)[0] + 4)[0],
                                     {PEAKS: 10, ISLAND: 6, AQUARIUM: 17}[name])        # groups that fade
                    self.assertTrue(lines and all(isinstance(line, str) for line in lines))
        self.assertEqual(out.getvalue(), "")

    @with_made_up_tables
    def test_frozen_peaks_has_its_lower_level_behind_the_upper(self, _):
        with Files() as files:
            _, floor = convert.build_stage(PEAKS, files.sources())
        lower = struct.unpack_from(">I", floor, 0x34)[0]
        self.assertEqual((lower % 16, floor[lower + 4:lower + 8]), (0, b"D2UC"))
        self.assertEqual(struct.unpack_from(">I", floor, lower + struct.unpack_from(">I", floor, lower + 0x30)[0] + 4)[0], 18)

    @with_made_up_tables
    def test_a_second_run_and_another_order_give_the_same(self, _):
        with Files() as files:
            shared, first = files.sources(), {}
            for name in convert.STAGES:
                first[name] = convert.build_stage(name, shared)
            for name in reversed(convert.STAGES):
                self.assertTrue(convert.build_stage(name, shared) == first[name], name)
                self.assertTrue(convert.build_stage(name, files.sources()) == first[name], name)

    @with_made_up_tables
    def test_the_games_tables_reach_the_stage(self, _):
        """Each table, changed, changes the output."""
        changes = {PEAKS: ("Gl1FadeParts", "Gl2FadeParts", "FloorHmaps", "CrystalBoxes", "Gl1SlopeEdge", "RabbitPartBones"),
                   ISLAND: ("ShorePalmKinds", "HeroPalms", "HeroFrondRing", "HeroCrownPos"),
                   AQUARIUM: ("SeaFadeParts", "KelpSpots", "CausticSeq1", "CausticSeq2", "SeaFishKinds")}
        with Files() as files:
            for name, tables in changes.items():
                plain = convert.build_stage(name, files.sources())
                for table in tables:
                    with self.subTest(table):
                        other = made_up_tables()
                        if table == "FloorHmaps":
                            other[table][:, 2] = bits(-0.5)
                        elif table == "ShorePalmKinds":
                            other[table][:] = 0
                        elif table == "RabbitPartBones":
                            other[table][:, 1] = other[table][::-1, 1].copy()
                        elif table == "HeroPalms":
                            other[table][-1, 1:] += 1                       # column 0 is the part
                        else:
                            other[table][-1] += 1
                        with mock.patch.object(convert, "read_tables", lambda **_: other):
                            self.assertFalse(convert.build_stage(name, files.sources()) == plain)

    @with_made_up_tables
    def test_upscaled_pictures(self, _):
        with Files() as files:
            for name in convert.STAGES:
                with self.subTest(name):
                    sent = convert.pictures_to_upscale(name, files.sources())
                    self.assertTrue(all(re.fullmatch(r"tex_\d{3}_(rgb|a)", key) for key in sent))
                    self.assertTrue(any(key.endswith("_a") for key in sent))
                    for key in sent:
                        self.assertIn(key[:8] + "rgb", sent)
                    done = {key: p.resize((p.width * 4, p.height * 4)) for key, p in sent.items()}
                    plain, floor = convert.build_stage(name, files.sources())
                    stage, new_floor = convert.build_stage(name, files.sources(), done)
                    before, after = formats_and_sizes(plain), formats_and_sizes(stage)
                    for number in {int(key[4:7]) for key in sent}:
                        self.assertTrue(all(new >= 4 * old for new, old in zip(after[number][1:], before[number][1:])), number)
                    self.assertTrue(new_floor == floor)
                    # one answer less: that picture stays, and it is all that got smaller
                    key = next(key for key in sent if key.endswith("_a"))
                    less = {k: p for k, p in done.items() if k != key}
                    without_one = convert.build_stage(name, files.sources(), less)[0]
                    self.assertLess(len(without_one), len(stage))
                    # none at all is allowed too; this is still not the set with DOA2U's own pictures
                    without_any = convert.build_stage(name, files.sources(), {})[0]
                    self.assertLess(len(without_any), len(without_one))
                    self.assertFalse(without_any == plain)
                    # another colour is seen
                    done[key[:8] + "rgb"] = Image.new("RGB", done[key].size, (1, 2, 3))
                    self.assertFalse(convert.build_stage(name, files.sources(), done)[0] == stage)

    @with_made_up_tables
    def test_an_upscaled_picture_of_the_wrong_size_is_refused(self, _):
        with Files() as files:
            for name in convert.STAGES:
                sent = convert.pictures_to_upscale(name, files.sources())
                done = {key: p.resize((p.width * 4, p.height * 4)) for key, p in sent.items()}
                last = sorted(done)[-1]
                done[last] = done[last].crop((0, 0, done[last].width, done[last].height - 1))
                with self.subTest(name), self.refused("failed", last):
                    convert.build_stage(name, files.sources(), done)

    @with_made_up_tables
    def test_a_stage_the_game_cannot_load_is_refused(self, _):
        self.assertEqual(convert.LARGEST_STAGE, 44564480)
        with Files() as files:
            size = len(convert.build_stage(AQUARIUM, files.sources())[0])
            with mock.patch.object(convert, "LARGEST_STAGE", size):
                convert.build_stage(AQUARIUM, files.sources())
            with mock.patch.object(convert, "LARGEST_STAGE", size - 1), self.refused("failed", str(size)):
                convert.build_stage(AQUARIUM, files.sources())

    @with_made_up_tables
    def test_damaged_models_are_named_errors(self, _):
        good = game_files()["datahdd.afs"]["stage_SEA.xpr"]
        size = struct.unpack_from("<I", good, 0x10)[0]
        last = 0x14 + size + 20 * 153
        head = struct.unpack_from("<I", good, 8)[0]
        end_of_pictures = head + struct.unpack_from("<I", good, last + 4)[0] + sum(map(len, stage_picture(153)[2]))

        def put(at, data):
            return good[:at] + data + good[at + len(data):]
        cases = {"empty": b"", "another mark": put(0, b"XPR2"), "no list of parts": put(0x14, b"XXXX"),
                 "half": good[:len(good) // 2], "cut in the last picture": good[:end_of_pictures - 1],
                 "a picture of an unknown format": put(last + 13, b"\x33"), "a picture less": put(last, b"\xff" * 4),
                 "too many parts": put(0x18, b"\xff\xff\xff\x7f"), "a part outside": put(0x28, b"\xff\xff\xff\x7f")}
        for what, data in cases.items():
            with self.subTest(what), Files(stage_SEA__xpr=data) as files:
                for call in (convert.build_stage, convert.pictures_to_upscale):
                    with self.assertRaises(StageError) as e:
                        call(AQUARIUM, files.sources())
                    self.assertEqual((e.exception.code, e.exception.text), ("game-files", AQUARIUM))
                    if what == "cut in the last picture":
                        self.assertIn("cut off", str(e.exception.__cause__))

    def refused_because(self, name, reason, **files):
        """The stage is refused as damaged, and for this reason, not by accident further on."""
        with Files(**files) as made_up, self.assertRaises(StageError) as e:
            convert.build_stage(name, made_up.sources())
        self.assertEqual((e.exception.code, e.exception.text), ("game-files", name))
        self.assertIn(reason, str(e.exception.__cause__))

    @with_made_up_tables
    def test_walls_that_no_stage_has_are_refused(self, _):
        """The floor's cells grow until they fit between the walls."""
        good = game_files()["datahdd.afs"]["sBC_dat.bin"]
        corner = struct.unpack_from("<I", good, 8)[0] + 0x18
        for value in (1e30, -1e30, 1e5, math.nan, math.inf):
            for axis in (0, 2):
                with self.subTest(value=value, axis=axis):
                    self.refused_because(ISLAND, "walls", sBC_dat__bin=changed(good, corner + 4 * axis, "<f", value))
        with Files() as files:                                          # the made-up walls are 18 wide
            with mock.patch.object(floor, "LARGEST_SPAN", 18.0):
                convert.build_stage(ISLAND, files.sources())
            with mock.patch.object(floor, "LARGEST_SPAN", 17.9), self.refused("game-files", ISLAND):
                convert.build_stage(ISLAND, files.sources())

    @with_made_up_tables
    def test_a_damaged_picture_of_the_rabbit_is_refused(self, _):
        good = rabbit_model()
        entry = 0x14 + struct.unpack_from("<I", good, 0x10)[0]
        first_piece = 0x14 + struct.unpack_from("<I", good, 0x28)[0] + 0x90
        rabbit_damage = (
            ("larger than the file", "cut off", changed(good, entry + 12, "<I", 0x0C << 8 | 8 << 20 | 8 << 24)),
            ("outside the file", "cut off", changed(good, entry + 4, "<I", len(good))),
            ("no list", "pictures", changed(good, entry, "<I", 0xFFFFFFFF)),
            ("one less", "pictures", changed(good, entry + 40, "<I", 0xFFFFFFFF)),
            ("not DXT1", "DXT1", changed(good, entry + 12, "<I", 0x0E << 8 | 2 << 20 | 2 << 24)),
            ("a part with a picture that is not there", "7", changed(good, first_piece + 0x6C, "<I", 7)),
            ("wider than all together may be", "512", changed(good, entry + 12, "<I", 0x0C << 8 | 10 << 20 | 2 << 24)),
            ("more than fit into one", "512", rabbit_model(5, 256)))
        for what, reason, data in rabbit_damage:
            with self.subTest(what):
                self.refused_because(PEAKS, reason, pdg01__xpr=rabbit_shape(data))
        with Files(pdg01__xpr=rabbit_shape(rabbit_model(4, 256))) as files:
            convert.build_stage(PEAKS, files.sources())                 # these just fit

    @with_made_up_tables
    def test_a_list_of_pictures_that_ends_early_is_refused(self, _):
        for name, file in ((PEAKS, "stage_GL1.xpr"), (PEAKS, "stage_GL2.xpr"), (AQUARIUM, "stage_SEA.xpr")):
            good = {**game_files()["datahdd.afs"], **game_files()["datadvd.afs"]}[file]
            count = struct.unpack_from("<I", good, 0x1C)[0]
            last = 0x14 + struct.unpack_from("<I", good, 0x10)[0] + 20 * (count - 1)
            with self.subTest(file):
                self.refused_because(name, "%d of %d pictures" % (count - 1, count), **{file.replace(".", "__"): changed(good, last, "<I", 0xFFFFFFFF)})

    @with_made_up_tables
    def test_an_unknown_list_of_palms_is_refused(self, _):
        good = game_files()["datahdd.afs"]["sBC_dat.bin"]
        head = struct.unpack_from("<I", good, 0)[0]
        for word in (0, 5, 8, 11):
            with self.subTest(word):
                self.refused_because(ISLAND, "palms", sBC_dat__bin=changed(good, head + 4 * word, "<I", 4))

    @with_made_up_tables
    def test_the_part_from_doa4s_own_stage_is_whole(self, _):
        good = game_files()["stg.afs"]["stage_AQU.tp"]
        for what, data in (("another mark", b"XPR0" + good[4:]), ("cut", good[:-1]), ("empty", changed(good, 0x48, ">I", 0)),
                           ("another kind", changed(good, 0x40, "4s", b"TX2D"))):
            with self.subTest(what):
                self.refused_because(AQUARIUM, "stage_AQU.tp", stage_AQU__tp=data)

    @with_made_up_tables
    def test_a_broken_upscaled_picture_is_refused_by_its_name(self, _):
        """It is the upscaler's fault, not a damaged game file."""
        with Files() as files:
            for name in convert.STAGES:
                sent = convert.pictures_to_upscale(name, files.sources())
                done = {key: p.resize((p.width * 4, p.height * 4)) for key, p in sent.items()}
                alpha = next(key for key in sorted(done) if key.endswith("_a"))
                for key in (alpha, alpha[:8] + "rgb"):
                    file = io.BytesIO()
                    done[key].save(file, "PNG")
                    whole = file.getvalue()
                    middle = len(whole) // 2
                    for what, data in (("cut off", whole[:middle]), ("damaged", whole[:middle] + b"\xff" * 64 + whole[middle + 64:])):
                        lines = []
                        with self.subTest(name, key=key, what=what):
                            with self.refused("failed", key):
                                convert.build_stage(name, files.sources(), {**done, key: Image.open(io.BytesIO(data))}, lines.append)
                            self.assertTrue([line for line in lines if re.search(key + r".*(Error|Exception): .", line)], lines)
                    as_file = {**done, key: Image.open(io.BytesIO(whole))}
                    self.assertTrue(convert.build_stage(name, files.sources(), as_file) == convert.build_stage(name, files.sources(), done))

    @with_made_up_tables
    def test_a_strip_of_length_0_does_not_run_forever(self, _):
        """In a sky below the ground, whose strips the converter looks through first."""
        below = [(x, y - 160, z) for x, y, z in SKY]
        with mock.patch.object(sys.modules[__name__], "patch_of", lambda part, count=8, plain=patch_of: below if part == 3 else plain(part, count)):
            data = bytearray(stage_model(138, 154, {}, 14))
        struct.pack_into("<I", data, 0x14 + struct.unpack_from("<I", data, 0x28 + 4 * 3)[0] + 0x90, 0)
        with Files(stage_SEA__xpr=bytes(data)) as files:
            try:
                convert.build_stage(AQUARIUM, files.sources())
            except StageError as e:
                self.assertEqual(e.code, "game-files")

    @with_made_up_tables
    def test_damaged_other_files_are_named_errors(self, _):
        for name, file in ((AQUARIUM, "sSEA_dat__bin"), (ISLAND, "sBC_dat__bin"), (PEAKS, "sGL1_dat__bin"), (PEAKS, "sGL2_dat__bin"),
                           (PEAKS, "pdg01__xpr"), (PEAKS, "pdg01__cat"), (AQUARIUM, "stage_AQU__tp")):
            for data in (b"", b"\xff" * 64):
                with self.subTest(file), Files(**{file: data}) as files, self.refused("game-files", name):
                    convert.build_stage(name, files.sources())

    def test_whatever_damage_does_to_the_code_gets_a_name(self, _):
        for error in (struct.error, KeyError, IndexError, ValueError, TypeError, ZeroDivisionError, OverflowError):
            def broken(*_):
                raise error("inside")
            for call in (convert.build_stage, convert.pictures_to_upscale):
                lines = []
                with self.subTest(error.__name__), mock.patch.dict(convert._ASSEMBLE, {PEAKS: broken}):
                    with self.refused("game-files", PEAKS):
                        call(PEAKS, None, log=lines.append)
                    self.assertEqual(len(lines), 1)                     # so that a fault of ours can be told from damage
                    self.assertIn(error.__name__, lines[0])
                    self.assertIn("inside", lines[0])

    def test_an_unknown_stage_is_the_callers_fault(self, _):
        for call in (convert.build_stage, convert.pictures_to_upscale, sounds.build_sounds):
            with self.assertRaises(ValueError):
                call("04_elsewhere", None)


@needs_numpy
@mock.patch("sys.stdout", new_callable=io.StringIO)
class DrawnFarAway(unittest.TestCase):
    """The set with DOA2U's own pictures shows them from afar as DOA2U does."""

    FILES = {"02_new_zack_island_bc": ("stage_BC.xpr", 165), "03_aquarium_sea": ("stage_SEA.xpr", 154)}

    def built(self, name, upscaled=False, **changed_files):
        lines = []
        with Files(**changed_files) as files:
            stage = convert.build_stage(name, files.sources(), {} if upscaled else None, lines.append)[0]
        return stage, lines

    @with_made_up_tables
    def test_doa2us_small_levels_are_taken_over(self, _):
        for name, count in ((PEAKS, 167), (ISLAND, 165), (AQUARIUM, 154)):
            stage, _ = self.built(name)
            drawn = levels_as_drawn(stage)
            for number in range(count):
                kind, side, levels = stage_picture(number)
                with self.subTest(name, picture=number):
                    self.assertTrue(drawn[number] == [in_rows(kind, side >> k, side >> k, level) for k, level in enumerate(levels)])
            self.assertTrue(all(len(levels) == 1 for levels in drawn[count:]))          # none is made up

    @with_made_up_tables
    def test_a_picture_that_only_the_upper_level_of_frozen_peaks_has(self, _):
        """It comes after the 163 of the lower level in the stage, so its number is not the one it has in the file."""
        raw, number = game_files()["datadvd.afs"]["stage_GL2.xpr"], 22                          # DXT5 with 5 levels
        head, size = struct.unpack_from("<I", raw, 8)[0], struct.unpack_from("<I", raw, 0x10)[0]
        place = head + struct.unpack_from("<I", raw, 0x14 + size + 20 * number + 4)[0]
        levels = stage_picture(number)[2]
        other = changed(raw, place, "B", levels[0][0] ^ 255)
        drawn = levels_as_drawn(self.built(PEAKS, stage_GL2__xpr=other)[0])
        self.assertTrue(drawn[number] == levels)
        self.assertTrue(drawn[163] == [bytes([levels[0][0] ^ 255]) + levels[0][1:], *levels[1:]])

    def test_every_size_down_to_one_point(self, _):
        """Also where a level is wider than one tile, and where one side is at 1 before the other."""
        noise, textures, small, want = random.Random(5), [], {}, []
        for kind in (0x06, 0x07, 0x0C, 0x0E, 0x0F):
            for w, h in ((256, 256), (128, 16), (16, 256), (4, 64), (32, 32)):
                sides = [(max(1, w >> k), max(1, h >> k)) for k in range(max(w, h).bit_length())]
                levels = [noise.randbytes(level_bytes(kind, *side)) for side in sides]
                small[len(textures)] = levels[1:]
                textures.append((kind, w, h, levels[0]))
                want.append([in_rows(kind, *side, level) for side, level in zip(sides, levels)])
        made = convert.Made(textures, [], (), {}, None, small)
        convert._far_as_in_doa2u(made)
        stage, _ = doa4_stage.build_doa4_stage_tp(game_files()["stg.afs"]["stage_AQU.tp"], made.textures, [])
        self.assertTrue(levels_as_drawn(stage) == want)

    @with_made_up_tables
    def test_a_picture_whose_small_levels_cannot_be_right_gets_one(self, _):
        number = 23                                                 # 16 x 16 with 5 levels, DXT5's sizes
        for name, (file, _) in self.FILES.items():
            raw = game_files()["datahdd.afs"][file]
            head, size = struct.unpack_from("<I", raw, 8)[0], struct.unpack_from("<I", raw, 0x10)[0]
            entry = 0x14 + size + 20 * number
            kind, side, levels = stage_picture(number)
            self.assertEqual(len(levels), 5)
            word = struct.unpack_from("<I", raw, entry + 12)[0] & ~0xF0000
            end, whole, first = len(raw) - head, sum(map(len, levels)), len(levels[0])
            for what, damaged, kept in (("no level at all", changed(raw, entry + 12, "<I", word), 1),
                                        ("one level more than there can be", changed(raw, entry + 12, "<I", word | 6 << 16), 1),
                                        ("15 levels", changed(raw, entry + 12, "<I", word | 15 << 16), 1),
                                        ("the last level cut off", changed(raw, entry + 4, "<I", end - whole + 1), 1),
                                        ("all small levels cut off", changed(raw, entry + 4, "<I", end - first), 1),
                                        ("they end with the file", changed(raw, entry + 4, "<I", end - whole), 5)):
                with self.subTest(name, what=what):
                    stage, lines = self.built(name, **{file.replace(".", "__"): damaged})
                    drawn = levels_as_drawn(stage)
                    self.assertEqual(len(drawn[number]), kept)
                    self.assertEqual([len(p) for p in drawn[:number]], [1 + i // 5 % 5 for i in range(number)])
                    self.assertEqual(len([line for line in lines if "picture %d:" % number in line]), 1 if kept == 1 else 0)
                    self.assertFalse([line for line in self.built(name, True, **{file.replace(".", "__"): damaged})[1] if "level" in line])

    @with_made_up_tables
    def test_small_levels_never_reach_into_the_next_picture(self, _):
        number = 23
        for name, (file, _) in self.FILES.items():
            raw = game_files()["datahdd.afs"][file]
            entry = 0x14 + struct.unpack_from("<I", raw, 0x10)[0] + 20 * number
            following = struct.unpack_from("<I", raw, entry + 20 + 4)[0]                # it starts right behind the last level
            for by, kept in ((0, 5), (1, 1)):
                damaged = changed(raw, entry + 20 + 4, "<I", following - by)
                with self.subTest(name, by=by):
                    stage, lines = self.built(name, **{file.replace(".", "__"): damaged})
                    self.assertEqual(len(levels_as_drawn(stage)[number]), kept)
                    self.assertEqual(len([line for line in lines if "picture %d:" % number in line]), 1 if kept == 1 else 0)
            # the next picture of the list need not be the next one in the file
            one, two = (struct.unpack_from("<I", raw, entry + 20 * k + 4)[0] for k in (1, 2))
            swapped = changed(changed(raw, entry + 20 + 4, "<I", two), entry + 40 + 4, "<I", one - 1)
            with self.subTest(name, by="the one after the next"):
                self.assertEqual(len(levels_as_drawn(self.built(name, **{file.replace(".", "__"): swapped})[0])[number]), 1)

    @with_made_up_tables
    def test_the_log_names_the_file_of_a_picture(self, _):
        """Frozen Peaks is made of two, and both count their pictures from 0."""
        for archive_name, file in (("datahdd.afs", "stage_GL1.xpr"), ("datadvd.afs", "stage_GL2.xpr")):
            raw = game_files()[archive_name][file]
            entry = 0x14 + struct.unpack_from("<I", raw, 0x10)[0] + 20 * 7
            lines = self.built(PEAKS, **{file.replace(".", "__"): changed(raw, entry + 14, "B", 0)})[1]
            lines = [line for line in lines if "picture 7:" in line]
            self.assertEqual((len(lines), [file in line for line in lines]), (1, [True]), file)

    @with_made_up_tables
    def test_a_lod_bias_the_game_cannot_hold_is_damage(self, _):
        """DOA4 keeps 32 times the bias in ten bits with a sign: -16 fits, more does not."""
        sea, island = game_files()["datahdd.afs"]["stage_SEA.xpr"], game_files()["datahdd.afs"]["stage_BC.xpr"]
        for steps, bias in ((32, -16.0), (33, -2.0), (255, -2.0)):
            for name, file, raw, part, mark in ((AQUARIUM, "stage_SEA.xpr", sea, 3, 0xD2F9003B), (AQUARIUM, "stage_SEA.xpr", sea, 12, 0xD2F90025),
                                                (ISLAND, "stage_BC.xpr", island, 279, 0xD2F90003)):
                with self.subTest(file, part=part, steps=steps):
                    place = 0x14 + struct.unpack_from("<I", raw, 0x28 + 4 * part)[0] + 0x90
                    damaged = changed(raw, place + 0x79, "B", steps)            # the first of the part's two materials
                    stage, lines = self.built(name, **{file.replace(".", "__"): damaged})
                    picture_of = struct.unpack_from("<I", raw, place + 0x6C)[0]
                    self.assertIn(bias, lod_biases(stage)[mark, picture_of])
                    self.assertEqual({b for biases in lod_biases(stage).values() for b in biases}, {bias, -2.0})
                    lines = [line for line in lines if "LOD bias" in line]
                    self.assertEqual([file in line and "part %d:" % part in line for line in lines], [True] * (steps > 32))
                    self.assertFalse([line for line in self.built(name, True, **{file.replace(".", "__"): damaged})[1] if "LOD bias" in line])

        # a palm that stands in several places is still one damaged place
        place = 0x14 + struct.unpack_from("<I", island, 0x28 + 4 * 244)[0] + 0x90
        lines = self.built(ISLAND, stage_BC__xpr=changed(island, place + 0x79, "B", 33))[1]
        self.assertEqual(len([line for line in lines if "part 244:" in line]), 1)

    @with_made_up_tables
    def test_the_lod_bias_is_doa2us(self, _):
        def with_bias(raw, **parts):
            for part, steps in parts.items():
                at = 0x14 + struct.unpack_from("<I", raw, 0x14 + 0x14 + 4 * int(part[1:]))[0] + 0x90
                for draw in (0, 1):
                    raw = changed(raw, at + 0x90 * draw + 0x79, "B", steps)
            return raw

        for name in convert.STAGES:
            self.assertEqual({bias for biases in lod_biases(self.built(name)[0]).values() for bias in biases}, {-2.0}, name)
            self.assertEqual({bias for biases in lod_biases(self.built(name, True)[0]).values() for bias in biases}, {-1.5}, name)

        file, _ = self.FILES[AQUARIUM]
        raw = with_bias(game_files()["datahdd.afs"][file], p3=1, p13=3)
        got = lod_biases(self.built(AQUARIUM, stage_SEA__xpr=raw)[0])
        self.assertEqual((got.pop((0xD2F9003B, 3)), got.pop((0xD2F9003B, 13))), ([-0.5], [-1.5]))
        self.assertEqual({bias for biases in got.values() for bias in biases}, {-2.0})
        water = with_bias(game_files()["datahdd.afs"][file], p12=5)
        got = lod_biases(self.built(AQUARIUM, stage_SEA__xpr=water)[0])
        self.assertEqual([biases for (mark, _), biases in got.items() if mark == 0xD2F90025], [[-2.5]])
        self.assertTrue(self.built(AQUARIUM, True, stage_SEA__xpr=water)[0] == self.built(AQUARIUM, True)[0])
        # two parts with one picture stay apart, and in the order of before
        both = with_bias(changed(raw, 0x14 + struct.unpack_from("<I", raw, 0x28 + 4 * 13)[0] + 0x90 + 0x6C, "<I", 3), p3=1, p13=3)
        self.assertEqual(lod_biases(self.built(AQUARIUM, stage_SEA__xpr=both)[0])[0xD2F9003B, 3], [-0.5, -1.5])

        file, _ = self.FILES[ISLAND]
        raw = with_bias(game_files()["datahdd.afs"][file], p279=8)
        got = lod_biases(self.built(ISLAND, stage_BC__xpr=raw)[0])
        self.assertEqual(got.pop((0xD2F90003, 279 % 165)), [-4.0])
        self.assertEqual({bias for biases in got.values() for bias in biases}, {-2.0})
        # the upscaled set never looks at it
        self.assertTrue(self.built(ISLAND, True, stage_BC__xpr=raw)[0] == self.built(ISLAND, True)[0])
        self.assertTrue(self.built(AQUARIUM, True, stage_SEA__xpr=both)[0]
                        == self.built(AQUARIUM, True, stage_SEA__xpr=with_bias(both, p3=4, p13=4))[0])


@needs_numpy
class SmallLevels(unittest.TestCase):
    """The small levels that are made for an upscaled picture."""

    @staticmethod
    def levels(rgba, kind):
        """[picture] of all levels that encode_rgba_mips makes of an uncompressed or DXT5 one."""
        kind, w, h, made = hd_bc.encode_rgba_mips(rgba, kind)
        as_it_is = lambda data, *_: data                        # the made levels are in rows already
        return [hd_bc.decode_doa2u_tex(kind, w >> k, h >> k, data, as_it_is) for k, data in enumerate(made)]

    @staticmethod
    def soft_dot(side=128):
        """One colour in a dot with a soft edge; black where nothing is seen."""
        y, x = np.mgrid[0:side, 0:side] - (side - 1) / 2
        alpha = np.clip((side * 0.3 - np.hypot(x, y)) / (side * 0.15), 0, 1) * 255
        dot = np.zeros((side, side, 4), np.uint8)
        dot[:, :, 3] = alpha.round()
        dot[dot[:, :, 3] > 0, :3] = 200, 120, 60
        return dot

    def test_a_soft_edge_keeps_its_alpha_and_its_colour(self):
        dot = self.soft_dot()
        for kind in (0x06, 0x0F):
            levels = self.levels(dot, kind)
            self.assertEqual([p.shape[:2] for p in levels], [(128, 128), (64, 64), (32, 32), (16, 16)])
            for k, p in enumerate(levels):
                with self.subTest(hex(kind), level=k):
                    self.assertAlmostEqual(p[:, :, 3].mean(), dot[:, :, 3].mean(), delta=2.0)
                    self.assertEqual(p[0, 0, 3], 0)                              # a corner stays empty
                    seen = p[p[:, :, 3] > 4][:, :3].astype(int)
                    self.assertLessEqual(abs(seen - (200, 120, 60)).max(), 12)   # DXT5 keeps 5 or 6 bits of a colour

    def test_an_opaque_picture_stays_opaque(self):
        rows = np.random.default_rng(3).integers(0, 256, (64, 64, 4), np.uint8)
        rows[:, :, 3] = 255
        for kind in (0x06, 0x07, 0x0F):
            levels = self.levels(rows, kind)
            self.assertEqual(len(levels), 3)
            self.assertTrue(all((p[:, :, 3] == 255).all() for p in levels), hex(kind))

    def test_a_pc_short_of_memory_is_not_a_broken_picture(self):
        sent = {"tex_007_rgb": Image.new("RGB", (4, 4))}
        done = {"tex_007_rgb": Image.new("RGB", (16, 16))}
        with mock.patch.object(Image.Image, "convert", side_effect=MemoryError), self.assertRaises(MemoryError):
            hd_bc.finished_picture(done, sent, 7, self.fail)


def level_0(texture):
    """The points of a picture as the converter hands it over: with its small levels, rows from the top."""
    kind, w, h, levels = texture
    return hd_bc.decode_doa2u_tex(kind, w, h, levels[0], lambda data, *_: data)


def in_points(rgba, side=4):
    """The mean of each `side` x `side` points."""
    h, w = rgba.shape[:2]
    return rgba.astype(float).reshape(h // side, side, w // side, side, -1).mean((1, 3))


def ball(columns=8, rows=5, middle=(3.0, 2.0, -1.0)):
    """(points, strip) of a ball as DOA2U has it: 20 bytes a point, with corners. Across the picture 0 to 0.5, down 0.6 to 0.9."""
    points, strip = b"", []
    for i in range(rows + 1):
        for j in range(columns + 1):
            down, around = math.pi * i / rows, 2 * math.pi * (j % columns) / columns
            out = (math.sin(down) * math.cos(around), math.cos(down), math.sin(down) * math.sin(around)) if 0 < i < rows else (0, math.cos(down), 0)
            points += struct.pack(">3fI2e", *(m + x for m, x in zip(middle, out)), doa4_stage._pack_hend3n_vec(*out),
                                  0.5 * j / columns, 0.6 + 0.3 * i / rows)
    for i in range(rows):
        row = [(i + k) * (columns + 1) + j for j in range(columns + 1) for k in (1, 0)]
        strip += ([strip[-1], row[0]] if strip else []) + row
    return points, strip


def middles_of_edges(mesh, middle=(3.0, 2.0, -1.0)):
    """The middles of the ball's edges, from its middle; without the strip's jumps from row to row."""
    places = unpacked(mesh)[0] - np.array(middle)
    return [(places[a] + places[b]) / 2 for a, b in zip(mesh[2], mesh[2][1:]) if 1e-6 < np.linalg.norm(places[a] - places[b]) < 1.1]


def unpacked(mesh):
    """(places, normals, places in the picture) of a mesh whose points have normals."""
    points = np.array(doa4_stage._unpack_sh20_verts(mesh[0], mesh[1]))
    return points[:, :3], points[:, 3:6], points[:, 6:]


def wrong_in_a_rounded_part(new, old):
    """What is wrong inside `new`, the rounder shape of `old`; "" if nothing."""
    (at, normals, uv), (old_at, old_normals, old_uv) = unpacked(new), unpacked(old)
    if (uv.min(0) < old_uv.min(0) - 0.002).any() or (uv.max(0) > old_uv.max(0) + 0.002).any():
        return "places outside the original's part of the picture"
    if old[3]["shader"] != 0x20:                    # colours in place of the normals, from convert.py
        return ""
    if abs(uv[:len(old_uv)] - old_uv).max() > 0.002:                        # the old points come first
        return "other places in the picture"
    # points in one place get one normal, so thin shapes and sharp edges may differ much; most points must not
    if np.median((normals[:len(old_at)] * old_normals).sum(1)) < 0.6:
        return "normals that point another way"
    return ""


@needs_numpy
class UpscaledMeshes(unittest.TestCase):
    """The upscaled set is the original set with other pictures: meshes, materials and light are the same."""

    # the marks of the parts that are rounder: snowman; coconuts, body, eyes and beak of the ducks (the eyes only follow the body's colours)
    ROUNDER = {PEAKS: [0xD2F80001], ISLAND: [0xD2F90009, 0xD2F9000D, 0xD2F9000F], AQUARIUM: []} if HAS_NUMPY else {}
    EYES = 0xD2F9000E

    def made(self, name, sources, upscaled):
        """(pictures, meshes, stage.tp) of a stage as it is written."""
        with mock.patch.object(convert, "build_doa4_stage_tp", side_effect=doa4_stage.build_doa4_stage_tp) as build:
            pictures = None
            if upscaled:
                pictures = {key: p.resize((p.width * 4, p.height * 4)) for key, p in convert.pictures_to_upscale(name, sources).items()}
            stage = convert.build_stage(name, sources, pictures)[0]
        _, textures, meshes = build.call_args.args
        return textures, meshes, stage

    @staticmethod
    def material(mesh):
        """Without the LOD bias, which belongs to the pictures."""
        return {key: value for key, value in mesh[3].items() if key != "lod_bias"}

    @with_made_up_tables
    def test_meshes_and_materials_are_the_original_sets(self):
        with Files() as files:
            for name in convert.STAGES:
                with self.subTest(name):
                    old_pictures, old, _ = self.made(name, files.sources(), False)
                    pictures, new, _ = self.made(name, files.sources(), True)
                    self.assertEqual(len(pictures), len(old_pictures), "a picture that the original set does not have")
                    self.assertEqual([self.material(m) for m in new], [self.material(m) for m in old])
                    # the made-up snowman has one part with normals and two with colours in their place; only the first gets rounder
                    other = [m[3].get("custom_tag") for m, o in zip(new, old) if m[:3] != o[:3]]
                    self.assertEqual([mark for mark in other if mark != self.EYES], self.ROUNDER[name])
                    for m, o in zip(new, old):
                        mark = m[3].get("custom_tag")
                        if mark in self.ROUNDER[name] and m[:3] != o[:3]:
                            self.assertGreater(m[1], o[1], hex(mark))
                            self.assertEqual(m[3]["shader"], 0x20 if name == PEAKS else 0x04, hex(mark))
                        elif mark == self.EYES:
                            self.assertEqual(m[1:3], o[1:3])

    def test_only_the_snowmans_parts_with_normals_are_rounder(self):
        points, strip = ball()
        many, long_strip = ball(50, 29)
        snowman = {"tex0": 0, "shader": 0x20, "custom_tag": 0xD2F80001}
        other = {"colours in place of the normals": (points, len(points) // 20, strip, {**snowman, "shader": 0x04}),
                 "a part that the game moves": (points, len(points) // 20, strip, {**snowman, "dedicated_vb": True}),
                 "not the snowman": (points, len(points) // 20, strip, {**snowman, "custom_tag": 0xD2F90019}),
                 "round already": (many, len(many) // 20, long_strip, snowman)}
        self.assertGreaterEqual(len(many) // 20, 1500)
        body = (points, len(points) // 20, strip, snowman)
        white = (0x0C, 16, 16, struct.pack("<2HI", 0xFFFF, 0xFFFF, 0) * 16)
        made = convert.Made([white] * 170, [body, *other.values()], (list(range(170)),) * 2, {}, None, {})
        hd_gl.remaster(made, {}, lambda _: None)
        for (what, mesh), got in zip(other.items(), made.meshes[1:]):
            with self.subTest(what):
                self.assertTrue(got == mesh)
        got = made.meshes[0]
        self.assertEqual(got[3], snowman)
        self.assertEqual(wrong_in_a_rounded_part(got, body), "")
        # rounder: the points between the old ones come out of the flat sides, the old corners go in
        places, normals, _ = unpacked(got)
        out = places - np.array((3.0, 2.0, -1.0))
        far = np.linalg.norm(out, axis=1)
        self.assertGreater((out * normals).sum(1).min(), 0.6)
        flat = [np.linalg.norm(corner) for corner in middles_of_edges(body)]
        self.assertLess(np.ptp(far), 0.75 * (1 - min(flat)))

    @with_made_up_tables
    def test_only_materials_and_points_that_the_original_set_has(self):
        """In the finished file: the game's stage code writes points of 20 bytes, and only shader 0x20 takes the fighters' shadows."""
        def kinds(stage):
            resources = stage_file(stage)[2]
            geometry = resources[1][1]
            word = lambda at: struct.unpack_from(">I", geometry, at)[0]
            shaders, sizes = [], set()
            for part in range(3):
                shaders.append("object")
                part = word(word(0x20) + 4 * part)
                for k in range(word(part + 0x14)):
                    shaders.append(word(part + word(part + word(part + 0x20) + 4 * k) + 0x30))
                shapes = part + word(part + 0x28)
                for k in range(word(shapes + 0x14)):
                    shape = shapes + word(shapes + word(shapes + 0x20) + 4 * k)
                    sizes.add(word(shape + word(shape) + 4))
            return shaders, sizes

        with Files() as files:
            for name in convert.STAGES:
                with self.subTest(name):
                    shaders, sizes = kinds(self.made(name, files.sources(), True)[2])
                    self.assertEqual(sizes, {20})
                    self.assertEqual((shaders, sizes), kinds(self.made(name, files.sources(), False)[2]))
                    second, third = (at for at, shader in enumerate(shaders) if shader == "object" and at)
                    self.assertNotIn(0x20, shaders[:second])
                    self.assertEqual(set(shaders[second + 1:third]), {0x20})        # what takes shadows is the second object


@needs_numpy
class UpscaledPictures(unittest.TestCase):
    """What is made of the upscaler's answers. The stages here have one made-up picture under each number that is used."""

    # how many numbers, and one that repeats in each stage; 12, 14, 16 to 19 and 22 to 24 are upscaled in all three and do not repeat
    COUNT, REPEATS = 170, {"hd_gl": 140, "hd_bc": 20, "hd_sea": 40}

    def finish(self, module, pictures, answers):
        """{number: finished points}. pictures: {number: (points or a picture of the stage, [alpha modes of its materials])};
        answers: {number: points}."""
        white = (0x0C, 16, 16, struct.pack("<2HI", 0xFFFF, 0xFFFF, 0) * 16)
        textures = [white] * self.COUNT
        point = struct.pack(">3fI2e", 0.0, 0.0, 0.0, 0xFFFFFFFF, 0.0, 0.0)
        meshes = []
        for number, (points, modes) in pictures.items():
            if isinstance(points, tuple):
                textures[number] = points
            else:
                h, w = points.shape[:2]
                textures[number] = (0x0F, w, h, hd_bc.encode_dxt5_blocks(points))
            meshes += [(point * 3, 3, [0, 1, 2], {"tex0": number, "alpha_mode": mode, "shader": 0x04}) for mode in modes]
        nothing = np.zeros(0, int)
        made = convert.Made(textures, meshes, (list(range(self.COUNT)),) * 2, {"CausticSeq1": nothing, "CausticSeq2": nothing}, None, {})
        same = list(meshes)
        module = getattr(convert, module)
        done = {}
        for key, sent in module.plan(made).sent.items():
            number, part = int(key[4:7]), key[8:]
            done[key] = sent.resize((sent.width * 4, sent.height * 4), Image.Resampling.BICUBIC)
            if number in answers:
                points = answers[number][:, :, :3] if part == "rgb" else answers[number][:, :, 3]
                rim_x, rim_y = (sent.width * 4 - points.shape[1]) // 2, (sent.height * 4 - points.shape[0]) // 2
                done[key] = Image.fromarray(np.pad(points, ((rim_y,) * 2, (rim_x,) * 2, (0, 0))[:points.ndim], mode="wrap"))
        module.remaster(made, done, lambda _: None)
        self.assertEqual((len(made.textures), made.meshes), (self.COUNT, same))
        return {number: level_0(made.textures[number]) for number in pictures}

    @staticmethod
    def with_alpha(alpha, colour=(90, 140, 200)):
        points = np.empty((*alpha.shape, 4), np.uint8)
        points[:, :, :3] = colour
        points[:, :, 3] = alpha
        return points

    MODULES = ("hd_gl", "hd_bc", "hd_sea")

    def test_a_darker_answer_gets_the_originals_colour(self):
        across = np.linspace(60, 180, 64)[None, :, None]
        original = self.with_alpha(np.full((64, 64), 255), np.broadcast_to(across, (64, 64, 3)) + (0, 20, 40))
        answer = np.asarray(Image.fromarray(original).resize((256, 256), Image.Resampling.BICUBIC)).copy()
        answer[:, :, :3] -= np.array((25, 20, 10), np.uint8)
        for module in self.MODULES:
            with self.subTest(module):
                got = self.finish(module, {12: (original, [0])}, {12: answer})[12]
                self.assertEqual(got.shape, (256, 256, 4))
                self.assertLess(abs(in_points(got, 16) - in_points(original))[:, :, :3].max(), 5)       # DXT keeps 5 or 6 bits, twice
                self.assertGreater(abs(in_points(answer, 16) - in_points(original))[:, :, :3].min(), 8)

    def test_what_lies_under_clear_points_does_not_count(self):
        """DOA2U's pictures have any colour there; the upscaler gets the colour of the rim instead."""
        seen = np.tile(np.arange(64) < 32, (64, 1))
        original = self.with_alpha(np.where(seen, 255, 0), np.where(seen[:, :, None], (90, 140, 200), (255, 0, 0)))
        for module in self.MODULES:
            with self.subTest(module):
                got = self.finish(module, {12: (original, [1])}, {})[12].astype(int)
                self.assertLess(abs(got[:, :124, :3] - (90, 140, 200)).max(), 10)

    def test_grain_that_the_upscaler_lost_comes_back(self):
        grain = np.random.default_rng(3).normal(0, 9, (64, 64, 1))
        original = self.with_alpha(np.full((64, 64), 255), (120 + grain).round().astype(int))
        flat = np.full((256, 256, 4), (120, 120, 120, 255), np.uint8)
        for module, number in self.REPEATS.items():
            with self.subTest(module):
                got = self.finish(module, {number: (original, [0]), 12: (original, [0])}, {number: flat, 12: flat})
                for points in got.values():
                    kept = in_points(points)[:, :, 1]
                    self.assertGreater(np.corrcoef(kept.ravel(), original[:, :, 1].ravel())[0, 1], 0.9)       # DXT twice
                    self.assertGreater(kept.std(), 0.85 * original[:, :, 1].std())

    def test_only_what_is_seen_says_how_much_grain_was_lost(self):
        """Colours far under clear points stay as DOA2U has them, with hard steps that the upscaler keeps."""
        seen = np.arange(64) < 32
        grain = np.random.default_rng(4).normal(0, 9, (64, 64, 1))
        steps = np.where(np.arange(64) // 4 % 2, 255, 0)[:, None, None]
        got = {}
        for what, under in (("steps", steps), ("one colour", 120)):
            colour = np.where(seen[None, :, None], 120 + grain, np.broadcast_to(under, (64, 64, 1)))
            original = self.with_alpha(np.where(seen, 255, 0) * np.ones((64, 1)), np.clip(colour, 0, 255).round().astype(int))
            answer = np.where(seen[None, :, None], 120, hd_bc._inpaint_alpha_rgb(original)).repeat(4, 0).repeat(4, 1)      # of what was sent
            answer = self.with_alpha(original[:, :, 3].repeat(4, 0).repeat(4, 1), answer)
            for module in self.MODULES:
                with self.subTest(module, under=what):
                    got[module, what] = self.finish(module, {12: (original, [2])}, {12: answer})[12][:, :124, :3].astype(int)
                    kept, wanted = in_points(got[module, what])[:, 2:28, 1], original[:, 2:28, 1].astype(float)
                    self.assertGreater(kept.std(), 0.85 * wanted.std())
                    self.assertGreater(np.corrcoef(kept.ravel(), wanted.ravel())[0, 1], 0.9)
        for module in self.MODULES:
            self.assertLessEqual(abs(got[module, "steps"] - got[module, "one colour"])[:, :112].max(), 8, module)      # a step of DXT

    def test_faint_points_are_seen_and_clear_ones_are_not(self):
        grain = np.random.default_rng(4).normal(0, 9, (64, 64, 1))
        for alpha, comes_back in ((60, True), (8, True), (7, False), (4, False), (0, False)):
            original = self.with_alpha(np.full((64, 64), alpha), (120 + grain).round().astype(int))
            answer = np.full((256, 256, 4), (110, 110, 110, alpha), np.uint8)
            for module in self.MODULES:
                with self.subTest(module, alpha=alpha), np.errstate(all="raise"):
                    kept = in_points(self.finish(module, {12: (original, [2])}, {12: answer})[12])[:, :, 1]
                    self.assertLess(abs(kept.mean() - 120), 2)                              # the smooth part is always put right
                    (self.assertGreater if comes_back else self.assertLess)(kept.std(), 0.85 * 9 if comes_back else 2)

    def test_a_picture_has_the_size_that_the_stage_allows(self):
        original = self.with_alpha(np.full((64, 512), 255))
        original[:, 256:, 0] = 200
        for module, size in (("hd_gl", (256, 512)), ("hd_bc", (256, 1024)), ("hd_sea", (256, 512))):
            with self.subTest(module):
                got = self.finish(module, {12: (original, [0])}, {})[12].astype(int)
                self.assertEqual(got.shape[:2], size)
                self.assertLess(abs(got[:, :size[1] // 2 - 16, 0] - 90).max(), 8)
                self.assertLess(abs(got[:, size[1] // 2 + 16:, 0] - 200).max(), 8)

    def test_the_aquariums_cut_outs_stay_cut_out(self):
        """Coral and fish are DXT1 with clear points."""
        clear, grey = struct.pack("<2HI", 0, 0xFFFF, 0xFFFFFFFF), struct.pack("<2HI", 0, 0xFFFF, 0xAAAAAAAA)
        got = self.finish("hd_sea", {12: ((0x0C, 64, 64, (clear * 8 + grey * 8) * 16), [1])}, {})[12]
        self.assertLess(got[:, :120, 3].max(), 8)
        self.assertGreater(got[:, 136:, 3].min(), 247)

    def test_the_eyes_of_the_gull_and_the_duck_are_painted(self):
        y, x = np.mgrid[0:64, 0:64] - 31.5
        eye = np.where((np.hypot(x, y) < 20)[:, :, None], 20, (240, 186, 44))
        got = self.finish("hd_bc", {21: (self.with_alpha(np.full((128, 128), 255), 250), [0]), 127: (self.with_alpha(np.full((64, 64), 255), eye), [0])}, {})
        self.assertLess(got[21][466:474, 50:58, :3].max(), 90)
        self.assertGreater(got[21][:400].min(), 240)
        self.assertEqual({tuple(point) for point in got[127][::255, ::255, :3].reshape(-1, 3).tolist()}, {(255, 198, 32)})     # the body's colour
        self.assertLess(got[127][128, 128, :3].max(), 40)

    def test_a_picture_that_repeats_is_put_right_over_its_rim(self):
        """It is sent with a rim of itself around it, which goes away again; what is wrong at one side counts at the other."""
        turn = np.arange(64) / 64 * 2 * np.pi
        colour = np.dstack([np.tile(120 + 60 * np.sin(turn), (64, 1)), np.tile(120 + 60 * np.sin(turn), (64, 1)).T, np.full((64, 64), 120)])
        original = self.with_alpha(np.full((64, 64), 255), colour)
        answer = original.repeat(4, 0).repeat(4, 1)
        answer[:, :48, :3] -= 40
        for module, number in self.REPEATS.items():
            with self.subTest(module):
                got = self.finish(module, {number: (original, [0])}, {number: answer})[number].astype(int)
                self.assertLess(abs(in_points(got, 16) - in_points(original)).max(), 30)
                self.assertGreater((got[:, -8:, 2] - answer[:, -8:, 2]).mean(), 8)

    RAMP = tuple(min(max((x - 20) * 10, 0), 255) for x in range(64))      # a row of a soft course

    def check_alphas(self, pictures, stay):
        """`pictures`: {number: (row of the original's alpha, alpha modes of its materials)}, `stay`: the ones that keep that alpha.
        The answer has a hard edge everywhere."""
        hard = np.where(np.arange(256) < 130, 0, 255) * np.ones((256, 1))
        for module in self.MODULES:
            got = self.finish(module, {n: (self.with_alpha(np.tile(row, (64, 1))), modes) for n, (row, modes) in pictures.items()},
                              dict.fromkeys(pictures, self.with_alpha(hard)))
            for number, (row, modes) in pictures.items():
                with self.subTest(module, number=number, modes=modes):
                    now = got[number][:, :, 3].astype(int)
                    if number in stay:
                        self.assertLess(abs(in_points(now[:, :, None])[:, :, 0] - row).max(), 6)
                        self.assertLess(np.diff(now, axis=1).max(), 8)
                    else:
                        self.assertLess(abs(now - hard).max(), 2)

    def test_a_soft_course_stays_and_a_cut_out_stays_sharp(self):
        edge = np.where(np.arange(64) < 32, 0, 255)
        self.check_alphas({12: (self.RAMP, [2]), 14: (self.RAMP, [3]), 16: (self.RAMP, [1]), 17: (self.RAMP, [0]), 18: (edge, [2])}, (12, 14))

    def test_every_material_of_a_picture_counts(self):
        """One that cuts a shape out keeps the sharp alpha for all; one that does not look at the alpha changes nothing."""
        self.check_alphas({19: (self.RAMP, [0, 2]), 22: (self.RAMP, [2, 1]), 23: (self.RAMP, [2, 0]), 24: (self.RAMP, [1, 2])}, (19, 23))

    def test_a_soft_course_goes_on_over_the_rim_of_a_picture_that_repeats(self):
        saw = np.tile(np.linspace(0, 255, 64), (64, 1))
        for module, number in self.REPEATS.items():
            with self.subTest(module):
                hard = self.with_alpha(np.where(np.arange(256) < 128, 0, 255) * np.ones((256, 1)))
                got = self.finish(module, {number: (self.with_alpha(saw), [2]), 12: (self.with_alpha(saw), [2])},
                                  {number: hard, 12: hard})
                self.assertGreater(got[number][:, 0, 3].min(), 80)      # half way from the other side
                self.assertLess(got[12][:, 0, 3].max(), 10)

    def test_which_alpha_is_soft(self):
        y, x = np.mgrid[0:64, 0:64] - 31.5
        away = np.hypot(x, y)
        patch = np.full((64, 64), 255.0)
        patch[20:30, 20:30] = 72
        cases = (("ramp", np.clip(128 + x * 12, 0, 255), True), ("faint cloud", np.clip(60 - away * 2, 0, 60), True),
                 ("outline", np.where(away < 20, 255, 0), False), ("outline, one point soft", np.clip((20 - away) * 255, 0, 255), False),
                 ("a patch that lets some through", patch, False), ("ramp down one side", np.clip(128 + y * 12, 0, 255), True),
                 ("edge across", np.where(y < 0, 0, 255), False), ("edge down", np.where(x < 0, 0, 255), False),
                 ("faint edge", np.where(y < 0, 100, 140), True),
                 ("all the same", np.full((64, 64), 200), True), ("one point", np.full((1, 1), 7), True))
        for what, alpha, soft in cases:
            with self.subTest(what):
                self.assertIs(hd_bc.is_soft(alpha.round().astype(np.uint8)), soft)

    def test_the_limit_between_an_outline_and_a_soft_course(self):
        """A whole step over three and over four points: 2.8 and 3.8 as is_soft counts, like the softest outline and the hardest soft
        course of the three stages."""
        for soft, row in ((False, (0, 100, 200, 255)), (True, (0, 80, 150, 210, 255))):
            with self.subTest(row):
                self.assertIs(hd_bc.is_soft(np.tile(np.pad(np.array(row, np.uint8), 30, mode="edge"), (64, 1))), soft)


@needs_numpy
class Colour(unittest.TestCase):
    """hd_bc.in_the_originals_colour"""

    @staticmethod
    def points(values, shape=(64, 64)):
        return np.broadcast_to(np.asarray(values, float), (*shape, 3)).round().astype(np.uint8).copy()

    def test_an_edge_stays_sharp_and_gets_no_halo(self):
        for what, wrong in (("darker", (-20, -20, -20)), ("another colour", (15, 0, -15)), ("right", (0, 0, 0))):
            with self.subTest(what):
                original = self.points(np.where(np.arange(64) < 30, 60, 190)[:, None])
                answer = original.repeat(4, 0).repeat(4, 1)
                got = hd_bc.in_the_originals_colour((answer + np.array(wrong)).astype(np.uint8), original, False)
                self.assertEqual(got.dtype, np.uint8)
                self.assertLessEqual(abs(got.astype(int) - answer).max(), 1)

    def test_a_change_from_place_to_place_is_followed(self):
        original = self.points(120)
        course = np.sin(np.arange(256) / 256 * 2 * np.pi)[:, None] * (20, 10, -20)
        got = hd_bc.in_the_originals_colour(self.points(120 + course, (256, 256)), original, True)
        self.assertLessEqual(abs(got.astype(int) - 120).max(), 3)

    @staticmethod
    def grain(seed, side=128):
        """From point to point and from block to block, as DXT1 leaves it."""
        noise = np.random.default_rng(seed)
        return noise.normal(0, 8, (side, side, 1)) + noise.normal(0, 8, (side // 4, side // 4, 1)).repeat(4, 0).repeat(4, 1)

    @staticmethod
    def detail(points):
        """Without the mean of the 9 x 9 points around; for a picture that repeats."""
        points = points.astype(float)
        return points - sum(np.roll(points, (i, j), (0, 1)) for i in range(-4, 5) for j in range(-4, 5)) / 81

    def share(self, got, original):
        """How much of the original's detail there is, at the original's size."""
        return abs(self.detail(in_points(got))).mean() / abs(self.detail(original)).mean()

    def test_an_answer_with_detail_of_its_own_does_not_get_the_originals(self):
        original = self.points(120 + self.grain(5), (128, 128))
        answer = self.points(100 + self.grain(6), (128, 128)).repeat(4, 0).repeat(4, 1)
        change = hd_bc.in_the_originals_colour(answer, original, True).astype(float) - answer
        self.assertLess(abs(change.mean() - (original.mean() - answer.mean())), 0.1)
        self.assertLess(change.std(), 0.3 * original.std())
        self.assertLess(abs(np.diff(change, axis=1)).max(), 1.5)

    def test_detail_that_the_answer_lost_comes_back(self):
        original = self.points(120 + self.grain(5), (128, 128))
        got = hd_bc.in_the_originals_colour(self.points(100, (512, 512)), original, True)
        self.assertLess(abs(got.mean() - original.mean()), 0.5)
        self.assertGreater(self.share(got, original), 0.9)
        self.assertLessEqual(self.share(got, original), 1)
        self.assertGreater(np.corrcoef(self.detail(in_points(got)).ravel(), self.detail(original).ravel())[0, 1], 0.97)
        steps = [abs(np.diff(points.astype(float), axis=1)).max() for points in (got, original)]
        self.assertLess(steps[0], 0.6 * steps[1])                                   # enlarged smoothly, no squares

    def test_how_much_comes_back_grows_with_what_is_missing(self):
        """Two pictures that lie beside each other and lost about the same look about the same."""
        original = self.points(120 + self.grain(5), (128, 128))
        after = {}
        for left in (130, 100, 95, 92, 89, 86, 83, 80, 77, 72, 50, 20):
            answer = self.points(120 + self.grain(5) * left / 100, (128, 128)).repeat(4, 0).repeat(4, 1)
            got = hd_bc.in_the_originals_colour(answer, original, True)
            after[left] = self.share(got, original)
            if left > 90:
                self.assertAlmostEqual(after[left], self.share(answer, original), delta=0.01, msg=left)
            else:
                self.assertGreater(after[left], 0.87, left)
                self.assertLessEqual(after[left], 1, left)
        self.assertLess(after[89], 0.92)
        self.assertGreater(min(after[72], after[50], after[20]), 0.93)

    def test_a_seen_corner_is_measured_by_itself(self):
        """It lost a fifth of its grain, so a part comes back, as much as where the whole picture is like that. What lies under the clear
        points, more detail or none, changes nothing."""
        seen = np.zeros((128, 128), bool)
        seen[:48, :48] = True
        grain, steps = self.grain(5), np.where(np.arange(128) // 4 % 2, 140, 100)[:, None, None]
        answer = self.points(120 + 0.8 * grain, (128, 128))
        whole = hd_bc.in_the_originals_colour(answer.repeat(4, 0).repeat(4, 1), self.points(120 + grain, (128, 128)), False)
        inside = np.s_[:160, :160]
        self.assertGreater(abs(whole[inside].astype(int) - answer.repeat(4, 0).repeat(4, 1)[inside]).max(), 3, "a part came back")
        for what, under in (("steps", steps), ("one colour", 120)):
            with self.subTest(what):
                original = self.points(np.where(seen[:, :, None], 120 + grain, under), (128, 128))
                points = np.where(seen[:, :, None], answer, original).repeat(4, 0).repeat(4, 1)
                got = hd_bc.in_the_originals_colour(points, original, False, seen)
                self.assertLessEqual(abs(got[inside].astype(int) - whole[inside]).max(), 1)

    def test_bright_sand_does_not_get_darker_with_its_grain(self):
        """What the grain would lift beyond white is lost; the picture as a whole must not change by that."""
        original = self.points(np.clip(250 + self.grain(5), 0, 255), (128, 128))
        got = hd_bc.in_the_originals_colour(self.points(250, (512, 512)), original, True)
        self.assertGreater(self.share(got, original), 0.85)
        self.assertLess(abs(got.mean((0, 1)) - original.mean((0, 1))).max(), 0.15)

    def test_every_colour_counts(self):
        """Grain in one of the three colours alone."""
        for colour in range(3):
            with self.subTest(colour):
                original = self.points(120 + self.grain(5) * np.eye(3)[colour], (128, 128))
                got = hd_bc.in_the_originals_colour(self.points(120, (512, 512)), original, True)
                self.assertGreater(self.share(got, original), 0.9)

    def test_what_comes_back_goes_on_over_the_rim(self):
        original, flat = self.points(120 + self.grain(5, 32), (32, 32)), self.points(120, (128, 128))
        got = hd_bc.in_the_originals_colour(flat, original, True)
        moved = hd_bc.in_the_originals_colour(flat, np.roll(original, 16, axis=(0, 1)), True)
        self.assertLessEqual(abs(np.roll(got, 64, axis=(0, 1)).astype(int) - moved).max(), 1)

    def test_an_original_without_detail(self):
        with np.errstate(all="raise"):
            for answer in (self.points(100, (512, 512)), self.points(100 + self.grain(6), (128, 128)).repeat(4, 0).repeat(4, 1)):
                got = hd_bc.in_the_originals_colour(answer, self.points(120, (128, 128)), True)
                self.assertLess((got.astype(float) - answer).std(), 3)

    def test_every_size(self):
        for h, w in ((1, 1), (2, 3), (4, 4), (10, 7), (16, 64), (5, 130)):
            for repeats in (False, True):
                with self.subTest(h=h, w=w, repeats=repeats):
                    original = self.points((200, 150, 30), (h, w))
                    got = hd_bc.in_the_originals_colour(self.points((180, 160, 35), (4 * h, 4 * w)), original, repeats)
                    self.assertEqual(got.shape, (4 * h, 4 * w, 3))
                    self.assertTrue((got == (200, 150, 30)).all())

    def test_a_picture_that_repeats_keeps_doing_so(self):
        original = self.points(100)
        answer = self.points(100, (256, 256))
        answer[:, :48] = 80                                             # only the left rim is wrong
        middle = np.roll(answer, 128, axis=1)
        self.assertTrue((np.roll(hd_bc.in_the_originals_colour(answer, original, True), 128, axis=1)
                         == hd_bc.in_the_originals_colour(middle, original, True)).all())
        self.assertGreater(hd_bc.in_the_originals_colour(answer, original, True)[:, -1].min(), 103)
        self.assertTrue((hd_bc.in_the_originals_colour(answer, original, False)[:, -48:] == 100).all())

    def test_black_and_white_do_not_turn_over(self):
        original = self.points(np.where(np.arange(64) < 32, 0, 255)[:, None, None])
        answer = self.points(np.where(np.arange(256) < 128, 30, 225)[:, None, None], (256, 256))
        got = hd_bc.in_the_originals_colour(answer, original, False).astype(int)
        self.assertLess(got[:100].max(), 6)
        self.assertGreater(got[-100:].min(), 249)

    def test_details_darker_than_black_stay_black(self):
        """An answer that is too light as a whole, with details that are black already; and the other way round."""
        stripes = np.where(np.arange(256) // 4 % 2, 60, 0)[:, None]
        for original, answer, expected in ((10, stripes, (0, 40)), (245, 255 - stripes, (215, 255))):
            got = hd_bc.in_the_originals_colour(self.points(answer, (256, 256)), self.points(original), True)
            self.assertLessEqual(abs(np.sort(np.unique(got)).astype(int)[[0, -1]] - expected).max(), 2)


@needs_numpy
class Sources(Refusals):
    def test_entries_come_from_the_right_archive(self):
        with Files() as files:
            sources = files.sources()
            self.assertEqual(sources.doa2u("env_SEA.wva"), game_files()["datahdd.afs"]["env_SEA.wva"])
            self.assertEqual(sources.doa2u("pdg01.cat"), game_files()["datadvd.afs"]["pdg01.cat"])
            self.assertEqual(sources.doa4("sBRI_dat.bin"), b"rabbit")
            with self.refused("missing-file", "sBRI_dat.bin"):
                sources.doa2u("sBRI_dat.bin")
            files.write("datadvd.afs", archive({"env_SEA.wva": b"other", "new": b""}))
            self.assertEqual(files.sources().doa2u("env_SEA.wva"), game_files()["datahdd.afs"]["env_SEA.wva"])
            self.assertEqual(files.sources().doa2u("new"), b"")
            twice = archive({"a": b"first", "b": b"second"})
            files.write("datahdd.afs", twice[:-48] + b"a".ljust(48, b"\0"))
            self.assertEqual(files.sources().doa2u("a"), b"first")

    def test_the_tables_are_read_once_from_these_files(self):
        calls = []
        with Files() as files, mock.patch.object(convert, "read_tables", lambda **given: calls.append(given) or {"A": 1}):
            sources = files.sources()
            self.assertIs(sources.tables(), sources.tables())
        hdd, dvd = game_files()["datahdd.afs"], game_files()["datadvd.afs"]
        self.assertEqual(calls, [{
            "xbe": b"program", "bri_dat": b"rabbit", "sea_xpr": hdd["stage_SEA.xpr"], "sea_dat": hdd["sSEA_dat.bin"],
            "gl1_xpr": hdd["stage_GL1.xpr"], "gl1_dat": hdd["sGL1_dat.bin"], "gl2_xpr": dvd["stage_GL2.xpr"],
            "pdg_cat": dvd["pdg01.cat"], "pdg_xpr": dvd["pdg01.xpr"]}])

    def test_another_version_of_the_game_is_named(self):
        with Files() as files, self.refused("other-version", ""):
            convert.build_stage(PEAKS, files.sources())

    def test_missing_and_locked_files(self):
        with Files() as files:
            for name in ("datahdd.afs", "datadvd.afs", "stg.afs", "DOA2.xbe"):
                paths = [files.path(n if n != name else "no " + n) for n in ("datahdd.afs", "datadvd.afs", "stg.afs", "DOA2.xbe")]
                for call in (convert.build_stage, convert.pictures_to_upscale):
                    with self.subTest(name), self.refused("missing-file", "no " + name):
                        call(PEAKS, convert.StageSources(*paths))
            for error, code in ((PermissionError(13, "denied"), "locked"), (OSError(5, "bad disk"), "failed")):
                with mock.patch("builtins.open", side_effect=error), self.refused(code, "datahdd.afs"):
                    files.sources().doa2u("env_SEA.wva")

    def test_an_entry_is_read_once(self):
        """The kept DOA2U files are asked for after the stages are made, and must be the ones they were made from."""
        with Files() as files:
            sources, right = files.sources(), {name: data for file in ("datahdd.afs", "datadvd.afs") for name, data in game_files()[file].items()}
            for again in (False, True):
                self.assertEqual({name: sources.doa2u(name) for name in right}, right)
                self.assertEqual(sources.xbe(), b"program")
                for name in ("datahdd.afs", "datadvd.afs", "DOA2.xbe"):
                    files.write(name, b"another")
            with self.refused("game-files", "datahdd.afs"):
                files.sources().doa2u("env_SEA.wva")

    def test_a_missing_entry_is_named(self):
        for name, file in ((PEAKS, "pdg01.cat"), (AQUARIUM, "sSEA_dat.bin"), (ISLAND, "stage_BC.xpr"), (AQUARIUM, "stage_AQU.tp")):
            with self.subTest(file), Files(**{file.replace(".", "__"): None}) as files, self.refused("missing-file", file), \
                    mock.patch.object(convert.StageSources, "tables", lambda _: made_up_tables()):
                convert.build_stage(name, files.sources())

    def test_damaged_archives_are_named(self):
        good = archive({"env_SEA.wva": noise_waves(3), "b": b"2"})
        names_at = struct.unpack_from("<I", good, 8 + 16)[0]
        cases = {"empty": b"", "no archive": b"FOR\0" + good[4:], "cut in its table": good[:20], "cut in its names": good[:-1],
                 "a huge count": good[:4] + b"\xff\xff\xff\xff" + good[8:], "names outside": good[:24] + b"\xff\xff\xff\x7f" + good[28:],
                 "the entry runs out": good[:12] + struct.pack("<I", len(good)) + good[16:]}
        self.assertGreater(names_at, 32)
        with Files() as files:
            for what, data in cases.items():
                files.write("datahdd.afs", data)
                with self.subTest(what), self.refused("game-files", "datahdd.afs"):
                    sounds.build_sounds(AQUARIUM, files.sources())

    def test_only_the_sources_open_files(self):
        """No fixed path, no output of its own: convert.py opens the player's files, run.py (the command), kept.py (the kept DOA2U
        files) and upscale.py (the pictures) those of the user data folder, nothing else opens any. Only upscale.py starts a program."""
        folder = os.path.join(TOOLS, "doa2u_importer", "stages")
        found = set()
        for name in sorted(os.listdir(folder)):
            if name.endswith(".py"):
                with open(os.path.join(folder, name), encoding="utf-8") as f:
                    tree = ast.parse(f.read())
                for node in ast.walk(tree):
                    if isinstance(node, ast.Call):
                        called = getattr(node.func, "id", getattr(node.func, "attr", ""))
                        if called in ("open", "print", "exit", "save", "input", "exec", "eval"):
                            found.add((name, called))
                    for module in ([a.name for a in node.names] if isinstance(node, ast.Import) else
                                   [node.module] if isinstance(node, ast.ImportFrom) else []):
                        if module in ("sys", "pickle", "subprocess", "tempfile", "shutil", "pathlib"):
                            found.add((name, module))
        self.assertEqual(found, {("convert.py", "open"), ("run.py", "open"), ("kept.py", "open"), ("upscale.py", "open"),
                                 ("upscale.py", "save"), ("upscale.py", "shutil"), ("upscale.py", "subprocess"),
                                 ("upscale.py", "tempfile")})


@needs_numpy
class Sounds(Refusals):
    def test_a_block_by_hand(self):
        # first sample 100, step number 0 (size 7): code 7 adds 0 + 1 + 3 + 7 and moves the number by 8 (size 16), code 15 takes
        # 2 + 4 + 8 + 16 away and moves it to 16 (size 34), code 0 adds 34 >> 3 and moves it to 15
        block = struct.pack("<hBx", 100, 0) + bytes([0xF7, 0x00]) + bytes(30)
        got = sounds.decode_xbox_adpcm(block, 1, 36)
        self.assertEqual((len(got), got[:4]), (65, [100, 111, 81, 85]))
        self.assertEqual(sounds.decode_xbox_adpcm(block + block[:35], 1, 36), got)          # half a block is no block
        stereo = block[:4] + struct.pack("<hBx", -5, 88) + block[4:8] + b"\x08\0\0\0" + bytes(56)
        both = sounds.decode_xbox_adpcm(stereo, 2, 72)
        self.assertEqual((len(both), both[0::2][:4], both[1::2][:2]), (130, got[:4], [-5, -5 - (32767 >> 3)]))
        loud = sounds.decode_xbox_adpcm(struct.pack("<hBx", 32000, 200) + b"\x77" * 32, 1, 36)
        self.assertEqual(loud[1:3], [32767, 32767])

    def test_every_sound_is_a_wav_file(self):
        with Files() as files:
            for name, (file, wanted) in sounds.SOUNDS.items():
                got = sounds.build_sounds(name, files.sources())
                self.assertEqual(sorted(got), sorted(wanted))
                for out, data in got.items():
                    with self.subTest(out):
                        mark, size, _, _, kind, ch, rate, _, _, width, tag, length = struct.unpack_from("<4sI8sIHHIIHH4sI", data)
                        self.assertEqual((mark, size, kind, width, tag, length), (b"RIFF", len(data) - 8, 1, 16, b"data", len(data) - 44))
                        number, _, fade = wanted[out]
                        self.assertEqual(rate, 16000 + number)
                        self.assertEqual(ch, 2 if out in sounds.LOOPS and number % 2 else 1)
                        frames = 40 * 65
                        self.assertEqual(length, 2 * ch * (frames - (min(frames // 8, rate * fade // 1000) if fade else 0)))
        self.assertEqual(sum(len(wanted) for _, wanted in sounds.SOUNDS.values()), 21)
        self.assertEqual(sorted(sounds.SOUNDS), sorted(convert.STAGES))

    def test_two_channels_become_their_mean(self):
        with Files() as files:
            data = sounds.build_sounds(AQUARIUM, files.sources())["sfx_sea_chain_hit.wav"]
            samples, ch, _ = sounds.read_wave(files.sources().doa2u("env_SEA.wva"), 1)
        self.assertEqual(ch, 2)
        self.assertEqual(data[44:], np.floor((np.array(samples[::2]) + np.array(samples[1::2])) / 2).astype("<i2").tobytes())

    def test_louder_and_the_fade_of_a_loop(self):
        self.assertEqual(sounds.louder([100, -100, 30000, -32768], 1, 1000, 1.5, 0), [150, -150, 32767, -32767])
        level = [0] * 500 + [1000] * 500
        got = sounds.louder(level, 1, 1000, 1.0, 100)
        self.assertEqual((len(got), got[0], got[50], got[99], got[100], got[-1]), (900, 1000, 500, 10, 0, 1000))
        self.assertEqual(sounds.louder([5] * 256, 1, 1000, 1.0, 100), [5] * 256)            # too short to fade

    def test_damaged_waves_are_named_errors(self):
        good = noise_waves(3)
        at = struct.unpack_from("<I", good, 8)[0]
        cases = {"empty": b"", "two waves": struct.pack("<I", 2) + good[4:], "cut": good[:-1],
                 "a wave outside": good[:8] + b"\xff\xff\xff\x7f" + good[12:], "PCM": good[:at + 4] + b"\x01" + good[at + 5:],
                 "rate 0": changed(good, at + 8, "<I", 0), "a huge rate": changed(good, at + 8, "<I", 0xFFFFFFFF),
                 "three channels": good[:at + 6] + b"\x03" + good[at + 7:], "no block size": good[:at + 16] + b"\0\0" + good[at + 18:]}
        for what, data in cases.items():
            with self.subTest(what), Files(env_SEA__wva=data) as files, self.refused("game-files", "env_SEA.wva"):
                sounds.build_sounds(AQUARIUM, files.sources())
        with Files(env_SEA__wva=None) as files, self.refused("missing-file", "env_SEA.wva"):
            sounds.build_sounds(AQUARIUM, files.sources())


# ---- the packed form -----------------------------------------------------------------------------------------------


def packed_by_hand(blocks, size, block, version=1, count=None, mark=b"D2SP", tail=b""):
    """A packed file with right check sums, whatever else is wrong with it: blocks are (stored bytes, original, layout)."""
    table = b"".join(struct.pack("<III", len(z), zlib.crc32(b), layout) for z, b, layout in blocks)
    head = struct.pack("<4sIIIQ", mark, version, block, len(blocks) if count is None else count, size)
    return head + struct.pack("<I", zlib.crc32(head + bytes(4) + table)) + table + b"".join(z for z, _, _ in blocks) + tail


@needs_numpy
class Pack(unittest.TestCase):
    def small_blocks(self):
        patch = mock.patch.object(pack, "BLOCK", 256)
        patch.start()
        self.addCleanup(patch.stop)

    def test_nothing_is_refused(self):
        with self.assertRaises(ValueError):
            pack.pack(b"")

    def test_data_comes_back(self):
        noise = random.Random(4)
        for size in (1, 2, 19, pack.BLOCK - 1, pack.BLOCK, pack.BLOCK + 1, 3 * pack.BLOCK + 5):
            for what, data in (("noise", noise.randbytes(size)), ("zeros", bytes(size))):
                with self.subTest(what, size=size):
                    packed = pack.pack(data)
                    self.assertTrue(pack.unpack(packed) == data)
                    self.assertLessEqual(len(packed), 0x1C + 12 * (size // pack.BLOCK + 1) + size)

    def test_every_layout_is_undone(self):
        data = bytes(b % 16 for b in random.Random(9).randbytes(16 * 99)) + b"end"
        for number, widths in enumerate(pack.LAYOUTS):
            if widths:
                self.assertEqual(pack.undo(pack.columns(data, widths), widths), data)
                self.assertNotEqual(pack.columns(data, widths), data)
                blocks = [(zlib.compress(pack.columns(data, widths)), data, number)]
                self.assertEqual(pack.unpack(packed_by_hand(blocks, len(data), 4096)), data)
        rows = b"".join(struct.pack("<ff", 1000 + i / 7, i) for i in range(2000))
        self.assertGreater(pack.pack_block(rows)[1], 0)         # and one is chosen where it helps

    def test_a_changed_byte_never_gives_other_data(self):
        self.small_blocks()
        data = b"stage" * 100 + random.Random(1).randbytes(60)
        packed, harmless = pack.pack(data), 0
        for at in range(len(packed)):
            for bit in (1, 0x80):
                damaged = bytearray(packed)
                damaged[at] ^= bit
                try:
                    got = pack.unpack(bytes(damaged))
                except ValueError:
                    continue
                # deflate has several codes for the same data; the head and the table have no such freedom
                self.assertTrue(at >= 0x1C + 12 * 3 and got == data, "byte %d" % at)
                harmless += 1
        self.assertLess(harmless, 10)

    def test_a_cut_or_longer_file_is_refused(self):
        self.small_blocks()
        packed = pack.pack(b"stage" * 100)
        for n in range(len(packed)):
            with self.assertRaises(ValueError, msg="%d bytes" % n):
                pack.unpack(packed[:n])
        with self.assertRaises(ValueError):
            pack.unpack(packed + b"\0")

    def test_wrong_heads_with_right_check_sums(self):
        data = b"stage" * 20
        block = (zlib.compress(data), data, 0)
        self.assertEqual(pack.unpack(packed_by_hand([block], 100, 100)), data)
        bomb = (zlib.compress(bytes(1 << 24)), data, 0)
        broken = (zlib.compress(data)[:-1], data, 0)
        two = (zlib.compress(data) + b"x", data, 0)
        wrong = (("another mark", packed_by_hand([block], 100, 100, mark=b"D2MO")), ("version 2", packed_by_hand([block], 100, 100, 2)),
                 ("size 0", packed_by_hand([], 0, 100)), ("blocks of 0", packed_by_hand([block], 100, 0)),
                 ("blocks over 4 MiB", packed_by_hand([block], 100, (4 << 20) + 1)),
                 ("too few blocks", packed_by_hand([block], 101, 100)), ("a huge size", packed_by_hand([block], 1 << 63, 100)),
                 ("a huge count", packed_by_hand([block], 100, 100, count=0xFFFFFFFF)),
                 ("an empty block", packed_by_hand([(b"", data, 0)], 100, 100)),
                 ("a block longer than its data", packed_by_hand([(data + b"x", data, 0)], 100, 100)),
                 ("layout 5", packed_by_hand([(block[0], data, 5)], 100, 100)), ("a bomb", packed_by_hand([bomb], 100000, 100000)),
                 ("a stream without its end", packed_by_hand([broken], 100, 100)), ("bytes behind a stream", packed_by_hand([two], 100, 100)),
                 ("another block's sum", packed_by_hand([(block[0], b"other", 0)], 100, 100)),
                 ("bytes behind the last block", packed_by_hand([block], 100, 100, tail=b"\0")))
        for what, packed in wrong:
            with self.subTest(what), self.assertRaises(ValueError):
                pack.unpack(packed)

    def test_a_result_that_does_not_give_the_original_back_is_refused(self):
        with mock.patch.object(pack, "unpack", lambda _: b"other"), self.assertRaises(ValueError):
            pack.pack(b"stage")


# ---- the proof, with the games' files ------------------------------------------------------------------------------


def folder_of(variable):
    path = os.environ.get(variable)
    if not path:
        raise unittest.SkipTest("%s is not set" % variable)
    return path


def digest(data):
    return len(data), hashlib.sha256(data).hexdigest()


def digest_of(*path):
    with open(os.path.join(*path), "rb") as f:
        return digest(f.read())


MAKE_REFERENCE = "--make-reference"


class WithTheGames(unittest.TestCase):
    def setUp(self):
        doa2u, doa4 = folder_of("DOA2U_TEST_FOLDER"), folder_of("DOA4_TEST_FOLDER")
        afs = folders.resolve_doa2u_folder(doa2u)
        self.sources = convert.StageSources(os.path.join(afs, "datahdd.afs"), os.path.join(afs, "datadvd.afs"),
                                            os.path.join(doa4, "stg.afs"), folders.find_xbe(afs))

    def inside(self, variable, *parts):
        """A file or folder in the folder that a variable names"""
        path = os.path.join(folder_of(variable), *parts)
        if not os.path.exists(path):
            self.fail("%s names a folder without %s; the head of this file says what belongs there" % (variable, "/".join(parts)))
        return path

    def stage_files(self, variable, name, kind):
        found = []
        for file in ("stage.tp", "stage_dat.bin"):
            with open(self.inside(variable, name, kind, file), "rb") as f:
                found.append(f.read())
        return found


@needs_numpy
class SameAsBefore(WithTheGames):
    """The converter gives the bytes it gave when the reference was made: in every run, in any order of the stages, and until a change
    alters them. The reference comes from this same code, so it does not show that those bytes are right. That is for others: small
    levels and LOD bias for DrawnFarAway and SmallLevels, with made-up files; level 0 and the floor for SameAsTheOldConverter; the upscaled
    set for UpscaledMeshes, UpscaledPictures and Colour. The original set's meshes and the sounds were compared with the old converter
    when it moved here (93e01173) and are only held still by this."""

    def same(self, name, kind, got):
        for file, data, want in zip(("stage.tp", "stage_dat.bin"), got, self.stage_files("DOA2U_STAGES_REFERENCE", name, kind)):
            self.assertTrue(digest(data) == digest(want), "%s, %s %s is not what the reference has. After a change that is meant to "
                            "alter it, make a new one (%s); an older reference fails here too" % (name, kind, file, MAKE_REFERENCE))

    def finished(self, name):
        folder = self.inside("DOA2U_STAGES_REFERENCE", name, "pictures")
        return {file[:-4]: Image.open(os.path.join(folder, file)) for file in os.listdir(folder)}

    def test_original_pictures_in_any_order(self):
        folder_of("DOA2U_STAGES_REFERENCE")
        for name in convert.STAGES + convert.STAGES[::-1]:
            self.same(name, "original", convert.build_stage(name, self.sources))

    def test_upscaled_pictures(self):
        folder_of("DOA2U_STAGES_REFERENCE")
        for name in convert.STAGES[::-1]:
            done = self.finished(name)
            sent = convert.pictures_to_upscale(name, self.sources)
            self.assertEqual({key: (4 * p.width, 4 * p.height) for key, p in sent.items()}, {key: p.size for key, p in done.items()}, name)
            self.same(name, "upscaled", convert.build_stage(name, self.sources, done))

    def test_sounds(self):
        for name in convert.STAGES:
            folder = self.inside("DOA2U_STAGES_REFERENCE", name, "sounds")
            got = {file: digest(data) for file, data in sounds.build_sounds(name, self.sources).items()}
            self.assertEqual(sorted(got), sorted(os.listdir(folder)))
            self.assertEqual([file for file in got if got[file] != digest_of(folder, file)], [])


@needs_numpy
class UpscaledMeshesOfTheGames(WithTheGames):
    @staticmethod
    def joined(meshes):
        """[(material, its points in order of size)]. Neighbours that differ in the LOD bias alone are one here: the original set keeps
        them apart, since it takes DOA2U's bias over."""
        found = []
        for mesh in meshes:
            material, points = UpscaledMeshes.material(mesh), [mesh[0][i:i + 20] for i in range(0, len(mesh[0]), 20)]
            if found and found[-1][0] == material and "dedicated_vb" not in material:
                found[-1][1].extend(points)
            else:
                found.append((material, points))
        return [(material, sorted(points)) for material, points in found]

    def test_only_the_named_parts_are_other_ones(self):
        for name in convert.STAGES:
            with self.subTest(name):
                old = self.joined(convert._ASSEMBLE[name](self.sources, False, lambda _: None).meshes)
                made = convert._ASSEMBLE[name](self.sources, True, lambda _: None)
                convert._UPSCALED[name].remaster(made, {}, lambda _: None)
                new = self.joined(made.meshes)
                self.assertTrue([m for m, _ in new] == [m for m, _ in old], "the materials differ")
                other = dict.fromkeys(m.get("custom_tag") for (m, points), (_, before) in zip(new, old) if points != before)
                self.assertEqual([mark for mark in other if mark != UpscaledMeshes.EYES], UpscaledMeshes.ROUNDER[name])

    def test_inside_the_rounder_parts(self):
        for name in convert.STAGES[:2]:
            old = convert._ASSEMBLE[name](self.sources, False, lambda _: None).meshes
            made = convert._ASSEMBLE[name](self.sources, True, lambda _: None)
            convert._UPSCALED[name].remaster(made, {}, lambda _: None)
            marks = UpscaledMeshes.ROUNDER[name]
            old, new = ([m for m in meshes if m[3].get("custom_tag") in marks] for meshes in (old, made.meshes))
            self.assertEqual(len(old), len(new))
            for m, o in zip(new, old):
                with self.subTest(name, mark=hex(m[3]["custom_tag"]), picture=m[3]["tex0"]):
                    if name == ISLAND or o[3]["shader"] == 0x20:
                        self.assertGreater(m[1], o[1])
                        self.assertEqual(wrong_in_a_rounded_part(m, o), "")
                    else:
                        self.assertTrue(m[:3] == o[:3])


@needs_numpy
class SameAsTheOldConverter(WithTheGames):
    """What the old converter gave, for the set with DOA2U's own pictures: every picture's format, size and level 0, and all of
    stage_dat.bin. It had no small levels, and one LOD bias for everything, so it says nothing about those. The meshes are not compared
    here."""

    def test_level_0_of_every_picture_and_the_floor(self):
        folder_of("DOA2U_STAGES_OLD_OUTPUT")
        for name in convert.STAGES:
            with self.subTest(name):
                stage, floor_file = self.stage_files("DOA2U_STAGES_OLD_OUTPUT", name, "original")
                old = levels_as_drawn(stage)
                self.assertTrue(all(len(levels) == 1 for levels in old),
                                "DOA2U_STAGES_OLD_OUTPUT names newer files: the old converter gave every picture one level")
                new_stage, new_floor = convert.build_stage(name, self.sources)
                new = levels_as_drawn(new_stage)
                self.assertEqual(len(new), len(old))
                self.assertEqual(formats_and_sizes(new_stage), formats_and_sizes(stage))
                self.assertEqual([i for i, levels in enumerate(old) if new[i][0] != levels[0]], [], "pictures with another level 0")
                self.assertTrue(new_floor == floor_file, "stage_dat.bin")

    def test_the_snowmans_place_is_the_old_one(self):
        with open(os.path.join(folder_of("DOA2U_STAGES_OLD_TREE"), "tools", "doa2u_stage_to_doa4.py"), encoding="utf-8") as f:
            old = re.search(r"_xform_raw_xz\((\d\.\d+), (\d\.\d+)\)", f.read())
        self.assertTrue(convert._snowman(self.sources.doa2u("stage_GL1.xpr")) == [float(v) for v in old.groups()])


def make_reference(folder):
    """What SameAsBefore compares with, out of the games and folder/<stage>/pictures/. Files that are there are never written over."""
    games = WithTheGames()
    games.setUp()
    for name in convert.STAGES:
        there = os.listdir(os.path.join(folder, name))
        if there != ["pictures"]:
            sys.exit("%s has %s; it may have only pictures" % (os.path.join(folder, name), sorted(there)))
    for name in convert.STAGES:
        pictures = os.path.join(folder, name, "pictures")
        done = {file[:-4]: Image.open(os.path.join(pictures, file)) for file in os.listdir(pictures)}
        files = {("sounds", file): data for file, data in sounds.build_sounds(name, games.sources).items()}
        for kind, given in (("original", None), ("upscaled", done)):
            files[kind, "stage.tp"], files[kind, "stage_dat.bin"] = convert.build_stage(name, games.sources, given)
        for (kind, file), data in files.items():
            os.makedirs(os.path.join(folder, name, kind), exist_ok=True)
            with open(os.path.join(folder, name, kind, file), "xb") as f:
                f.write(data)


if __name__ == "__main__":
    if sys.argv[1:2] == [MAKE_REFERENCE] and len(sys.argv) == 3:
        make_reference(sys.argv[2])
    else:
        unittest.main()
