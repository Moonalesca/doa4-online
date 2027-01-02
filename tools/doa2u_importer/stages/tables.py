"""The number tables of the three stages, read from the player's own DOA2U and DOA4 files.

They are game content, so this file holds only where they stand, how they are read, and the SHA-256 of what must come out.
read_tables() gives all of them: those of motion.bin (motion.STAGE_TABLES; float32 and int16) and those the converter
uses (float64 where it calculates with them, int32 for part, picture and group numbers).

Numbers are rounded to the digits below because the stages were tuned and play-tested with the rounded ones. Where our
stage differs from the game on purpose, the difference stands here by name as an adjustment of ours.

DOA2U files: xbe = DOA2.xbe; datahdd.afs: stage_SEA.xpr, sSEA_dat.bin, stage_GL1.xpr, sGL1_dat.bin; datadvd.afs: stage_GL2.xpr,
pdg01.cat, pdg01.xpr (the white rabbit). DOA4 file: stg.afs: sBRI_dat.bin (the waterfall stage's rabbit, whose moves ours has).
"""
import hashlib
import math
import struct

import numpy as np

from . import OTHER_VERSION, StagesRefused

# Digits after the point.
PATH_DIGITS = 4             # fish, swimmer and waypoint paths
SCHOOL_DIGITS = (3, 6, 4, 3, 3, 3, 3)       # start, speed, step, side spread, height spread, least and most size
SWIMMER_DIGITS = 4          # wave, size, fade; the speed has SWIMMER_SPEED_DIGITS
SWIMMER_SPEED_DIGITS = 6
PALM_PLACE_DIGITS, PALM_TURN_DIGITS = 3, 4
FROND_DIGITS = 2
RIM_DIGITS = 2
CRYSTAL_PLACE_DIGITS, CRYSTAL_TOP_DIGITS = 2, 1
SUN_DIGITS = 3
SKYLIGHT_DIGITS = 3
# Shapes and keys are summed far more exactly than their last digit. None of them ends on a tie, so any rounding rule gives the
# same there. The lengths of the fronds are another matter, see FROND_LENGTH_MOVES.
SHAPE_UNITS = 1000.0        # animal shapes in millimetres
KEY_PLACE_UNITS, KEY_TURN_UNITS = 10000.0, 1000.0

# ---- adjustments of ours ----
# The snow slope below the cliff rim ends on the right in a line that we take from its rim corner and at these two z.
SLOPE_LOOKS = (9.5, 12.5)
# The crown of a hero palm: the middle of the places of its 12 fronds, moved by hand (x, y, z), for parts 244 and 245.
CROWN_MOVES = ((0.0, -0.017, 0.001), (-0.001, -0.022, 0.002))
# One ring of fronds serves both kinds of hero palm: that of part 244. Its heights count from this far below the middle.
FROND_BASE_DROP = 0.0185
# 8 of its 48 numbers were changed by hand: the height of one frond, the pitch of three (frond: what is added), and the
# length of the last four. Those four lengths are exact ties before they are rounded, so they come out right only when a tie
# goes to the even digit, as Python's round does it.
FROND_HEIGHT_MOVES = {0: 0.09}
FROND_PITCH_MOVES = {0: -0.12, 2: -0.06, 9: -0.03}
FROND_LENGTH_MOVES = dict.fromkeys(range(8, 12), 0.03)
# The rabbit's 15 bones in the order of DOA4's rabbit, as nodes of DOA2U's: pelvis, torso, head, then thigh, shin, foot
# left and right, then upper arm, forearm, paw left and right.
RABBIT_NODES = (2, 0, 1, 12, 13, 9, 6, 7, 3, 14, 10, 11, 8, 4, 5)
# Nodes that only twist a front leg, and the bone each stands for.
RABBIT_TWISTS = {24: 4, 25: 10, 28: 8, 29: 14}
# DOA4's rabbit: the section with the keys of each clip; the one of which every second key is taken; the sections with
# the speed of the clips that hop, by key section.
RABBIT_CLIPS = (5, 6, 7, 8, 9, 10, 12)
RABBIT_HALVED = 12
RABBIT_SPEEDS = {7: 17, 8: 18, 9: 19, 10: 20}
RABBIT_KEYS_A_SECOND = 60


# The shape files of the animals and of the light on their backs: section of sSEA_dat.bin, part of the model.
SHAPES = {"MorphShark0Body": (8, 34), "MorphShark1Body": (12, 36), "MorphShark2Body": (16, 38), "MorphWhaleBody": (4, 47),
          "MorphSpecialBody": (18, 50)}
SHAPES.update({"MorphShark0Caust": (9, 113), "MorphShark1Caust": (13, 115), "MorphShark2Caust": (17, 117),
               "MorphWhaleCaust": (5, 119)})


# ---- file formats ----------------------------------------------------------------------------------------------------


class Xbe:
    """An Xbox program, read at the addresses its code uses."""

    def __init__(self, data):
        self.data = data
        base, (count, heads) = struct.unpack_from("<I", data, 0x104)[0], struct.unpack_from("<II", data, 0x11C)
        # address, offset in the file, size in the file
        self.sections = [struct.unpack_from("<I4xII", data, heads - base + 56 * i + 4) for i in range(count)]

    def offset(self, address):
        for start, raw, size in self.sections:
            if start <= address < start + size:
                return raw + address - start
        raise LookupError("no section holds 0x%X" % address)

    def read(self, fmt, address):
        return struct.unpack_from("<" + fmt, self.data, self.offset(address))

    def rows(self, fmt, address, count, step):
        return [self.read(fmt, address + step * i) for i in range(count)]


# The game's matrix helpers: start, place, turn about z, y and x, scale, store.
MATRIX_NEW, MATRIX_PLACE, MATRIX_SCALE, MATRIX_STORE = 0x283E50, 0x283FC0, 0x283D30, 0x283ED0
MATRIX_TURNS = {0x285570: "rz", 0x285450: "ry", 0x285330: "rx"}


def matrices(xbe, address):
    """The matrices one set-up function builds, in its order: {"pos", "rx", "ry", "rz", "scale", "dest", "flag"}.

    Such a function runs straight through: it pushes constants, calls the matrix helpers and stores a word (`flag`) behind
    each matrix. Only the instructions that occur in it are known here; any other one is an error."""
    data, at = xbe.data, xbe.offset(address)
    start, registers, stack, stored, made, now = at, [None] * 8, [], {}, [], {}

    def word(place):
        return struct.unpack_from("<I", data, place)[0]

    def take(count):
        return [struct.unpack("<f", struct.pack("<I", stack.pop() & 0xFFFFFFFF))[0] for _ in range(count)]

    while True:
        op, second = data[at], data[at + 1]
        if 0x50 <= op <= 0x57:                                          # push register
            stack.append(registers[op - 0x50])
            at += 1
        elif op == 0x68:                                                # push constant
            stack.append(word(at + 1))
            at += 5
        elif op == 0x6A:                                                # push small constant
            stack.append(struct.unpack_from("<b", data, at + 1)[0])
            at += 2
        elif 0xB8 <= op <= 0xBF:                                        # load constant
            registers[op - 0xB8] = word(at + 1)
            at += 5
        elif op in (0x31, 0x33) and second >> 6 == 3 and second >> 3 & 7 == second & 7:     # clear register
            registers[second & 7] = 0
            at += 2
        elif op == 0x83 and second == 0xC4:                             # drop from the stack
            at += 3
        elif op in (0x58, 0x59, 0x5B, 0x5E, 0x5F):                      # pop (only saved registers)
            at += 1
        elif op == 0xF3 and second == 0xAB:                             # fill
            at += 2
        elif op == 0xA3:                                                # store
            stored[word(at + 1)] = registers[0]
            at += 5
        elif op == 0x89 and second & 0xC7 == 0x05:
            stored[word(at + 2)] = registers[second >> 3 & 7]
            at += 6
        elif op == 0xC7 and second == 0x05:
            stored[word(at + 2)] = word(at + 6)
            at += 10
        elif op == 0xE8:                                                # call
            helper = (address + at - start + 5 + word(at + 1)) & 0xFFFFFFFF
            if helper == MATRIX_NEW:
                now = {}
            elif helper == MATRIX_PLACE:
                now["pos"] = take(3)
            elif helper in MATRIX_TURNS:
                now[MATRIX_TURNS[helper]] = take(1)[0]
            elif helper == MATRIX_SCALE:
                now["scale"] = take(3)
            elif helper == MATRIX_STORE:
                now["dest"] = registers[1]
                made.append(now)
            else:
                raise ValueError("unknown call at 0x%X" % (address + at - start))
            at += 5
        elif op == 0xC3:                                                # return
            break
        else:
            raise ValueError("unknown instruction at 0x%X" % (address + at - start))
    for matrix in made:
        matrix["flag"] = stored.get(matrix["dest"] + 0x40)
    return made


FLOOR_FIELDS = (0xE0D690, 0xE0D694, 0xE0D698, 0xE0D69C, 0xE0D6A0, 0xE0D6AC, 0xE0D6B0)


def floor_settings(xbe, address):
    """The seven words (cell, scale, three bases, two sizes) that a floor set-up function stores, as they stand."""
    data, at = xbe.data, xbe.offset(address)
    end, xmm, eax, stored = at + 0xE0, None, None, {}

    def word(place):
        return struct.unpack_from("<I", data, place)[0]

    while at < end and not all(field in stored for field in FLOOR_FIELDS):     # another function follows
        if data[at:at + 4] == b"\xf3\x0f\x10\x05":                      # load a float
            xmm = xbe.read("I", word(at + 4))[0]
            at += 8
        elif data[at:at + 4] == b"\xf3\x0f\x11\x05":                    # store it
            stored[word(at + 4)] = xmm
            at += 8
        elif data[at:at + 3] == b"\x0f\x57\xc0":                        # 0.0
            xmm = 0
            at += 3
        elif data[at] == 0xB8:
            eax = word(at + 1)
            at += 5
        elif data[at] == 0xA3:
            stored[word(at + 1)] = eax
            at += 5
        elif data[at:at + 2] == b"\xc7\x05":
            stored[word(at + 2)] = word(at + 6)
            at += 10
        else:
            at += 1
    return [stored[field] for field in FLOOR_FIELDS]


class Xpr:
    """A stage model file: parts with up to two point buffers (32 and 24 bytes a point), and pictures."""
    POINT_SIZES = (32, 24)

    def __init__(self, data):
        self.data = data
        self.head = struct.unpack_from("<I", data, 8)[0]
        size = struct.unpack_from("<I", data, 0x10)[0]
        self.model = data[0x14:0x14 + size]
        self.parts = struct.unpack_from("<%dI" % struct.unpack_from("<I", self.model, 4)[0], self.model, 0x14)
        self.pictures_at = 0x14 + size

    def buffers(self, part):
        """((points, place, indices, their place) of the 32-byte buffer, the same of the 24-byte buffer)"""
        return [struct.unpack_from("<4I", self.model, self.parts[part] + 0x0C + 16 * i) for i in range(2)]

    def points(self, part):
        """All points of a part, as they stand."""
        found = []
        for size, (count, place, _, _) in zip(self.POINT_SIZES, self.buffers(part)):
            if count:
                found.append(np.frombuffer(self.data, "<f4", count * size // 4, place).reshape(-1, size // 4)[:, :3])
        return np.concatenate(found).astype(np.float64)

    def pieces(self, part):
        """(place in the model, first index, indices) of each strip of triangles a part is drawn with"""
        end = self.parts[part + 1] - 0x14 if part + 1 < len(self.parts) else len(self.model)
        at = self.parts[part] + 0x90
        while at + 4 <= end:
            size = struct.unpack_from("<I", self.model, at)[0]
            if size in (0, 0x12345678) or at + size > end:
                break
            first, count = struct.unpack_from("<2I", self.model, at + size - 0x10)
            yield at, first, count + 2
            at += size

    def rightmost(self, part, z):
        """The largest x of the part's surface at this z, a part with 32-byte points."""
        count, place, _, indices = self.buffers(part)[0]
        points = np.frombuffer(self.data, "<f4", count * 8, place).reshape(-1, 8)[:, [0, 2]].astype(np.float64)
        found = []
        for _, first, length in self.pieces(part):
            strip = np.frombuffer(self.data, "<u2", length, indices + 2 * first)
            corners = np.stack([strip[:-2], strip[1:-1], strip[2:]], 1)
            corners = corners[(corners[:, 0] != corners[:, 1]) & (corners[:, 1] != corners[:, 2]) & (corners[:, 2] != corners[:, 0])]
            a, b = points[corners], points[np.roll(corners, 1, 1)]
            cross = (np.minimum(a[..., 1], b[..., 1]) <= z) & (np.maximum(a[..., 1], b[..., 1]) >= z) & (a[..., 1] != b[..., 1])
            a, b = a[cross], b[cross]
            found.append(a[:, 0] + (b[:, 0] - a[:, 0]) * (z - a[:, 1]) / (b[:, 1] - a[:, 1]))
        return np.concatenate(found).max()

    def drawn_points(self, part):
        """(the point numbers that the pieces with the part's first picture draw, ascending; point size; buffer's place)"""
        buffers = self.buffers(part)
        which = 0 if buffers[0][0] else 1
        _, place, total, indices = buffers[which]
        picture, used = None, set()
        for at, first, count in self.pieces(part):
            pictures, own = struct.unpack_from("<I8xI", self.model, at + 0x60)
            if not pictures or count == 2 or first + count > total or own != (own if picture is None else picture):
                continue
            picture = own
            used.update(struct.unpack_from("<%dH" % count, self.data, indices + 2 * first))
        return sorted(used), self.POINT_SIZES[which], place

    def pictures(self):
        """[(format, width, height, place)]"""
        found, at = [], self.pictures_at
        while at + 20 <= self.head:
            kind = struct.unpack_from("<I", self.data, at)[0]
            if kind in (0xFFFFFFFF, 0xADADADAD) or kind >> 16 & 7 not in (0, 4):
                break
            if kind >> 16 & 7 == 0:
                at += 12
                continue
            place, form = struct.unpack_from("<4xI4xI", self.data, at)
            found.append((form >> 8 & 0xFF, 1 << (form >> 20 & 15), 1 << (form >> 24 & 15), self.head + place))
            at += 20
        return found

    def has_holes(self, picture):
        """Whether a DXT1 picture (format 0x0C) has see-through points: colour 3 in a block of three colours."""
        form, width, height, place = picture
        if form != 0x0C:
            return False
        blocks = np.frombuffer(self.data, "<u2", max(1, width // 4) * max(1, height // 4) * 4, place).reshape(-1, 4)
        points = blocks[blocks[:, 0] <= blocks[:, 1]][:, 2:]
        return bool((points & points >> 1 & 0x5555).any())


def unscramble(data, start, length, key):
    """The character files' stream cipher (a Mersenne twister, its words plus a constant), both ways."""
    state = [key & 0xFFFFFFFF]
    for i in range(1, 624):
        state.append((state[-1] ^ state[-1] >> 30) * 0x6C078965 + i & 0xFFFFFFFF)
    count = min(len(data) - start, length) // 4
    words = []
    while len(words) < count:
        for k in range(624):
            y = state[k] & 0x80000000 | state[(k + 1) % 624] & 0x7FFFFFFF
            state[k] = state[(k + 397) % 624] ^ y >> 1 ^ (0x9908B0DF if y & 1 else 0)
        for y in state:
            y ^= y >> 11
            y ^= y << 7 & 0x9D2C5680
            y ^= y << 15 & 0xEFC60000
            words.append((y ^ y >> 18) + 0x31415926 & 0xFFFFFFFF)
    if count <= 0:
        return data
    plain = np.frombuffer(data, "<u4", count, start) ^ np.array(words[:count], "<u4")
    return data[:start] + plain.tobytes() + data[start + 4 * count:]


# ---- helpers ---------------------------------------------------------------------------------------------------------


def rounded(values, digits):
    """The numbers rounded to so many digits, as Python rounds the exact value; never a negative zero."""
    values = np.asarray(values, np.float64)
    return np.array([round(float(v), digits) + 0.0 for v in values.ravel()]).reshape(values.shape)


def shorts(values):
    """The whole numbers nearest to `values` as int16; an error when one does not fit."""
    whole = np.rint(np.asarray(values, np.float64))
    if not ((whole >= -32768) & (whole <= 32767)).all():
        raise ValueError("a number does not fit into 16 bits")
    return whole.astype("<i2")


def mixed(whole, numbers):
    """A float32 table of records: the columns `whole` first; an error when one of their numbers would not be exact."""
    whole = np.asarray(whole, np.int64)
    if not (whole.astype("<f4").astype(np.int64) == whole).all():
        raise ValueError("a whole number is not exact as a float")
    return np.column_stack([whole.astype("<f4"), np.asarray(numbers, "<f4")])


def path(xbe, address):
    """A path's points: 16 bytes each (x, y, z, flags), the last one has flag 2. No path of the game is near 128 points."""
    points = []
    for x, y, z, flags in (xbe.read("3fI", address + 16 * i) for i in range(128)):
        points.append((x, y, z))
        if flags & 2:
            return points
    raise ValueError("a path without an end")


def turn_matrix(rx, ry, rz):
    """Turns about z, then x, then y."""
    (cx, sx), (cy, sy), (cz, sz) = ((math.cos(a), math.sin(a)) for a in (rx, ry, rz))
    return ((cy * cz + sy * (sx * sz), cy * -sz + sy * (sx * cz), sy * cx),
            (cx * sz, cx * cz, -sx),
            (-sy * cz + cy * (sx * sz), -sy * -sz + cy * (sx * cz), cy * cx))


# ---- the tables ------------------------------------------------------------------------------------------------------


class Reader:
    """One import's input files. A method with a table's name makes that table; what several of them need is kept."""

    def __init__(self, files):
        self.files = files
        self.kept = {}

    def keep(self, name, make):
        if name not in self.kept:
            self.kept[name] = make()
        return self.kept[name]

    def xbe(self):
        return self.keep("xbe", lambda: Xbe(self.files["xbe"]))

    def xpr(self, name):
        return self.keep(name, lambda: Xpr(self.files[name]))

    # New Zack Island

    def ShorePalmKinds(self):
        return np.array(self.xbe().read("69B", 0x6EDCC8), "<i4")

    def HeroPalms(self):
        """Part (244 or 245), place, turns about x, y, z."""
        palms = matrices(self.xbe(), 0x342330)
        return np.column_stack([[244 + p["flag"] for p in palms], rounded([p["pos"] for p in palms], PALM_PLACE_DIGITS),
                                rounded([[p["rx"], p["ry"], p["rz"]] for p in palms], PALM_TURN_DIGITS)])

    def fronds(self, kind):
        return self.keep("fronds%d" % kind, lambda: matrices(self.xbe(), (0x3414A0, 0x341970)[kind]))

    def crown_middle(self, kind):
        return np.median(np.array([f["pos"] for f in self.fronds(kind)]), 0)

    def HeroCrownPos(self):
        """Of part 244 and of 245, on its trunk."""
        middles = rounded([self.crown_middle(kind) for kind in (0, 1)], PALM_PLACE_DIGITS)
        return rounded(middles + CROWN_MOVES, PALM_PLACE_DIGITS)

    def HeroFrondRing(self):
        """12 x height, pitch, yaw, length."""
        base = self.crown_middle(0)[1] - FROND_BASE_DROP
        ring = rounded([[f["pos"][1] - base, f["rx"], f["ry"] + (2 * math.pi if f["ry"] < -2 * math.pi else 0),
                         f["scale"][2]] for f in self.fronds(0)], FROND_DIGITS)
        for column, moves in ((0, FROND_HEIGHT_MOVES), (1, FROND_PITCH_MOVES), (3, FROND_LENGTH_MOVES)):
            for frond, move in moves.items():
                ring[frond, column] += move
        return rounded(ring, FROND_DIGITS)

    def BcHeroTrunks(self):
        return self.HeroPalms()[:, 1:4].astype("<f4")

    def BcHeroCrowns(self):
        crowns = []
        for part, x, y, z, *turns in self.HeroPalms().tolist():
            crown = self.HeroCrownPos()[int(part) - 244].tolist()
            crowns.append([place + (row[0] * crown[0] + row[1] * crown[1] + row[2] * crown[2])
                           for place, row in zip((x, y, z), turn_matrix(*turns))])
        return rounded(crowns, PALM_PLACE_DIGITS).astype("<f4")

    def BcSun(self):
        return rounded(self.xbe().rows("3f", 0x6ED710, 1, 12), SUN_DIGITS).astype("<f4")

    # Frozen Peaks

    def GlSuns(self):
        """Of the upper and of the lower stage."""
        return rounded([self.xbe().read("3f", address) for address in (0x6FED88, 0x7007D8)], SUN_DIGITS).astype("<f4")

    def Gl2SparkColors(self):
        """red, green, blue of the ice dust's eight colours"""
        return shorts([(c >> 16 & 255, c >> 8 & 255, c & 255) for c in self.xbe().read("8I", 0x7009A0)])

    def Gl2Skylight(self):
        """x and z of the opening in the ceiling of the lower stage."""
        return rounded([self.xbe().read("f4xf", 0x700990)], SKYLIGHT_DIGITS).astype("<f4")

    def Gl2SparkDrag(self):
        """The part of its speed that a splinter's spark has after a frame."""
        return np.array([self.xbe().read("f", 0x7014D0)], "<f4")

    def cliff_rim(self):
        return self.keep("rim", self.read_cliff_rim)

    def read_cliff_rim(self):
        """x and z along the rim: the one open chain of the outline's cliff edges, from its lower x on; and each edge's kind
        (0x21 above the snow slope, 0x16 above the sheer drop)."""
        data = self.files["gl1_dat"]
        section = struct.unpack_from("<I", data, 0)[0]
        points_at, edges_at = struct.unpack_from("<2I", data, section + 4)
        count = self.xbe().read("I", 0x13EF9B + 6)[0]       # the set-up code stores how many edges there are
        points = np.frombuffer(data, "<f4", (edges_at - points_at) // 12 * 3, section + points_at).reshape(-1, 3)
        beside, kinds = {}, {}
        for a, b, _, kind in np.frombuffer(data, "<u2", count * 4, section + edges_at).reshape(-1, 4).tolist():
            if kind in (0x16, 0x21):
                beside.setdefault(a, []).append(b)
                beside.setdefault(b, []).append(a)
                kinds[a, b] = kinds[b, a] = kind
        rim = [min((p for p in beside if len(beside[p]) == 1), key=lambda p: points[p, 0])]
        while len(rim) < len(beside):
            rim.append(next(p for p in beside[rim[-1]] if p not in rim[-2:]))
        return rounded(points[rim][:, [0, 2]], RIM_DIGITS), [kinds[pair] for pair in zip(rim, rim[1:])]

    def Gl1CliffRimPts(self):
        return self.cliff_rim()[0].astype("<f4")

    def Gl1SlopeEdge(self):
        """x and z where the snow slope (part 165) ends on the right: the rim's corner between slope and drop, then the
        slope's rightmost x at each of SLOPE_LOOKS."""
        rim, kinds = self.cliff_rim()
        corner = kinds.index(0x16)
        if kinds != [0x21] * corner + [0x16] * (len(kinds) - corner):
            raise ValueError("slope and drop take turns along the rim")
        slope = [(self.xpr("gl1_xpr").rightmost(165, z), z) for z in SLOPE_LOOKS]
        return rounded([rim[corner], *slope], RIM_DIGITS).astype("<f4")

    def CrystalBoxes(self):
        """x, z and top of the five ice crystals, parts 122 to 126: the middle and the top of all their points."""
        boxes = []
        for part in range(122, 127):
            points = self.xpr("gl2_xpr").points(part)
            low, high = points.min(0), points.max(0)
            boxes.append([round(float(low[0] + high[0]) / 2, CRYSTAL_PLACE_DIGITS),
                          round(float(low[2] + high[2]) / 2, CRYSTAL_PLACE_DIGITS), round(float(high[1]), CRYSTAL_TOP_DIGITS)])
        return np.array(boxes)

    def Gl2Crystals(self):
        return self.CrystalBoxes()[:, :2].astype("<f4")

    def fade_parts(self, single, singles, double, doubles):
        """part, group, second group (0: none); groups count from 1. The game's part of the converter's list."""
        rows = [(part, group + 1, 0) for part, group in self.xbe().rows("2h", single, singles, 4)]
        rows += [(part, a + 1, b + 1) for part, a, b in self.xbe().rows("3h", double, doubles, 6)]
        return np.array(rows, "<i4")

    def Gl1FadeParts(self):
        return self.fade_parts(0x6FF580, 30, 0x6FF5F8, 3)

    def Gl2FadeParts(self):
        return self.fade_parts(0x7013D4, 17, 0x701418, 10)

    def rabbit(self):
        return self.keep("rabbit", self.read_rabbit)

    def read_rabbit(self):
        """[(part, child node, parent node)] and {node: part} of the white rabbit's file."""
        data = self.files["pdg_cat"]
        joints_at, key = struct.unpack_from("<I", data, 0x10)[0], struct.unpack_from("<I", self.files["pdg_xpr"], 0)[0]
        data = unscramble(data, 0x14, joints_at, key ^ 0x30525058)
        parts, at = {}, struct.unpack_from("<I", data, 0x1C)[0] + 0x14
        while data[at] == 1:
            parts[data[at + 1]] = data[at + 2]
            at += 3
        joints = []
        for place in struct.unpack_from("<16I", data, joints_at):
            part, child, parent = struct.unpack_from("<3B", data, joints_at + place + 8)
            if parent in RABBIT_TWISTS and child not in parts:
                parts[child] = part         # no sleeve between two bones, but the bone's own part behind its twist
            else:
                joints.append((part, child, RABBIT_TWISTS.get(parent, parent)))
        return joints, parts

    def RabbitSleevePairs(self):
        """part of the joint, parent bone, child bone; by part."""
        bone = RABBIT_NODES.index
        return np.array(sorted((part, bone(parent), bone(child)) for part, child, parent in self.rabbit()[0]), "<i4")

    def RabbitBones(self):
        """part, parent bone (-1: none); by bone."""
        parents = {child: parent for _, parent, child in self.RabbitSleevePairs().tolist()}
        return np.array([(self.rabbit()[1][node], parents.get(bone, -1)) for bone, node in enumerate(RABBIT_NODES)], "<i4")

    def RabbitParents(self):
        """The bone each bone hangs on; the first one on itself."""
        return shorts(np.maximum(self.RabbitBones()[:, 1], 0))

    def RabbitJoints(self):
        """The place of each bone on the bone it hangs on; the game has them by node."""
        nodes = self.xbe().rows("3f", 0x697460, len(RABBIT_NODES), 16)
        return np.array([nodes[node] for node in RABBIT_NODES], "<f4")

    def RabbitPartBones(self):
        """part, the bone it moves with; by part."""
        own = [(part, bone) for bone, (part, _) in enumerate(self.RabbitBones().tolist())]
        return np.array(sorted(own + [(part, child) for part, _, child in self.RabbitSleevePairs().tolist()]), "<i4")

    def rabbit_sections(self):
        """The clips' keys as they stand: one array (keys, 54) a clip."""
        data, clips = self.files["bri_dat"], []
        for section in RABBIT_CLIPS:
            at = struct.unpack_from(">I", data, 4 * section)[0]
            count, size = struct.unpack_from(">2I", data, at)
            clips.append(np.frombuffer(data, ">f4", count * size // 4, at + 8).reshape(count, 54).astype(np.float64))
            if section == RABBIT_HALVED:
                clips[-1] = clips[-1][::2]
        return clips

    def BunnyClips(self):
        """first key, keys, keys a second."""
        counts = [len(keys) for keys in self.rabbit_sections()]
        return mixed([(sum(counts[:i]), count, RABBIT_KEYS_A_SECOND // (2 if section == RABBIT_HALVED else 1))
                      for i, (section, count) in enumerate(zip(RABBIT_CLIPS, counts))], np.zeros((len(counts), 0)))

    def BunnyKeys(self):
        """height and step forward in 0.1 mm, then 17 x 3 turns in thousandths."""
        rows = []
        for section, keys in zip(RABBIT_CLIPS, self.rabbit_sections()):
            steps = np.zeros(len(keys))
            if section in RABBIT_SPEEDS:    # one factor, then a value for each key
                at = struct.unpack_from(">I", self.files["bri_dat"], 4 * RABBIT_SPEEDS[section])[0]
                factor, *values = struct.unpack_from(">%df" % (1 + len(keys)), self.files["bri_dat"], at)
                steps = factor * np.array(values)
            rows.append(np.column_stack([keys[:, 1] * KEY_PLACE_UNITS, steps * KEY_PLACE_UNITS, keys[:, 3:] * KEY_TURN_UNITS]))
        return shorts(np.concatenate(rows))

    # Aquarium

    def CausticSeq1(self):
        return shorts(self.xbe().read("32H", 0x77ECC0))

    def CausticSeq2(self):
        return shorts(self.xbe().read("31H", 0x77ED00))

    def schools(self):
        """[(path's address, start, part, fish, settings)] of the game's fullest list."""
        found, (table, count) = [], self.xbe().read("2I", 0x780378)
        for line, start, part, settings in self.xbe().rows("IfII", table, count, 16):
            values = self.xbe().read("15f2I2f", settings or 0x77EEC8)
            found.append((line, start, part, (values[15] + values[16]) // 2, values))
        return found

    def fish(self):
        """{part: how many fish}, by part."""
        counts = {}
        for _, _, part, count, _ in self.schools():
            counts[part] = counts.get(part, 0) + count
        return dict(sorted(counts.items()))

    def FishSpeciesObjIds(self):
        return shorts(list(self.fish()))

    def FishSpeciesCounts(self):
        return shorts(list(self.fish().values()))

    def SeaFishKinds(self):
        """part, how many, 1 for a flat picture (a part without 32-byte points)."""
        return np.array([(part, count, not self.xpr("sea_xpr").buffers(part)[0][0]) for part, count in self.fish().items()],
                        "<i4")

    def school_paths(self):
        """{address: (first point, points)} in the order of first use"""
        paths, first = {}, 0
        for line, *_ in self.schools():
            if line not in paths:
                paths[line] = first, path(self.xbe(), line)
                first += len(paths[line][1])
        return paths

    def FishSchools(self):
        """kind, fish, first path point, path points, fish of its kind before it; then start, speed, step, side spread,
        height spread, least and most size."""
        paths, kinds, before = self.school_paths(), list(self.fish()), {}
        whole, numbers = [], []
        for line, start, part, count, s in self.schools():
            whole.append((kinds.index(part), count, paths[line][0], len(paths[line][1]), before.get(part, 0)))
            before[part] = before.get(part, 0) + count
            numbers.append([round(v, d) for v, d in zip((start, s[0], s[11], s[14], s[13], s[17], s[18]), SCHOOL_DIGITS)])
        return mixed(whole, numbers)

    def SeaFishMotion(self):
        """How the schools move, in open water and under the glass: the first 13 numbers of their settings
        (sea_fish::MotionParams). Four of the game's six blocks have the first row's, the other two the second row's."""
        return np.array([self.xbe().read("13f", address) for address in (0x77EEC8, 0x77EF68)], "<f4")

    def SeaFishWag(self):
        """How far a fish turns from side to side, and how much of a beat a frame is; 65536ths of a turn."""
        return np.array([self.xbe().read("2f", 0x444764)], "<f4")

    def SeaTunnel(self):
        """y and z of the rings that the chains hang on, z where the tunnel begins, x of its left end."""
        xbe = self.xbe()
        return np.array([xbe.read("2f", 0x7804E4) + xbe.read("f", 0x4426A4) + xbe.read("f", 0x442C90)], "<f4")

    def ChainMotion(self):
        """What an end of a chain keeps of its speed, its pull back, the other end's pull, the speed from a hit."""
        return np.array([self.xbe().read("4f", 0x780560)], "<f4")

    def SpecialMotion(self):
        """The special swimmer: three parts of its speed that it keeps, two pushes, the least and the most speed."""
        return np.array([self.xbe().read("7f", 0x780634)], "<f4")

    def SeaGodrayDrift(self):
        """What the picture of each of the eight curtains of light moves sideways in a frame."""
        return np.array(self.xbe().rows("4xf", 0x77ED48, 8, 20), "<f4")[:, 0]

    def FishSchoolPts(self):
        return rounded(sum((points for _, points in self.school_paths().values()), []), PATH_DIGITS).astype("<f4")

    def swimmers(self):
        """4 x (path's address, speed, wave count, wave, size, fade, axis, may roll)"""
        return self.xbe().rows("Ififff2B", 0x780390 + 0x10, 4, 0x2C)

    def BigSwimmers(self):
        """first path point, path points, speed, wave count, wave, size, fade, axis, may roll."""
        rows, first = [], 0
        for line, speed, waves, *sizes, axis, roll in self.swimmers():
            count = len(path(self.xbe(), line))
            whole = mixed([(first, count, waves, axis, roll)], np.zeros((1, 0)))[0]
            rows.append([*whole[:2], round(speed, SWIMMER_SPEED_DIGITS), whole[2], *(round(v, SWIMMER_DIGITS) for v in sizes),
                         *whole[3:]])
            first += count
        return np.array(rows, "<f4")

    def BigSwimmerPts(self):
        return rounded(sum((path(self.xbe(), line) for line, *_ in self.swimmers()), []), PATH_DIGITS).astype("<f4")

    def SpecialWaypoints(self):
        return rounded(self.xbe().rows("3f", 0x780570, 11, 16), PATH_DIGITS).astype("<f4")

    def JellyPos(self):
        return np.array(self.xbe().rows("3f", 0x780440, 10, 16), "<f4")

    def ChainAnchors(self):
        """x of the two ends of each of the four chains."""
        return np.array(self.xbe().rows("f", 0x7804E0, 8, 16), "<f4").reshape(4, 2)

    def shape(self, section, part):
        """An animal's poses in millimetres, (poses, points, 3), for the points the converter keeps of its part. The file
        (`apv`) has the points in an order of its own and lists the byte place of each in the part's point buffer."""
        data, xpr = self.files["sea_dat"], self.xpr("sea_xpr")
        at = struct.unpack_from("<I", data, 4 * section)[0]
        mark, _, size, poses, _, count, _, poses_at, map_at = struct.unpack_from("<4s8I", data, at)
        if mark != b"apv\0" or size != 12:
            raise ValueError("no shape file")
        used, point_size, buffer = xpr.drawn_points(part)
        order = {place // point_size: i for i, place in enumerate(struct.unpack_from("<%dI" % count, data, at + map_at))}
        shape = []
        for pose in range(poses):
            pose_at = at + struct.unpack_from("<I", data, at + poses_at + 8 * pose)[0]
            shape.append([struct.unpack_from("<3f", data, pose_at + 12 * order[p]) if p in order else
                          struct.unpack_from("<3f", xpr.data, buffer + point_size * p) for p in used])
        return shorts(np.array(shape) * SHAPE_UNITS)

    def KelpSpots(self):
        """x and z; the converter's list has them with six digits."""
        spots = self.xbe().rows("f4xf", 0x77EDF0, 5, 24)
        return np.array([[float("%.6g" % v) for v in spot] for spot in spots])

    def SeaCutoutTextures(self):
        """The numbers of the pictures with holes."""
        xpr = self.xpr("sea_xpr")
        return np.array([i for i, picture in enumerate(xpr.pictures()) if xpr.has_holes(picture)], "<i4")

    def SeaFadeParts(self):
        """part, group, 0; as the other two stages'."""
        return np.array([(part, group + 1, 0) for part, group in self.xbe().rows("hB", 0x77E190, 65, 0x2C)
                         if part >= 0 and group != 0xFF], "<i4")

    # all four stages' floors

    def FloorHmaps(self):
        """The words of New Zack Island, Frozen Peaks upper and lower, Aquarium: cell, scale, three bases (floats), sizes."""
        return np.array([floor_settings(self.xbe(), code) for code in (0x141960, 0x13EEF0, 0x13F0B0, 0x1438B0)], "<u4")


# The SHA-256 of each table's bytes (little-endian, row by row), in the order the tables are read.
SHA256 = {
    "ShorePalmKinds": "84050c366d2a419a0b86963230182f133155128f4c3615783aee6dced4fc194a",
    "HeroPalms": "ae17983a9fc9013dc1c4239c860eb2354be7ce4f28f9be2f6e225192100d20ed",
    "HeroCrownPos": "ff65f4fc7074009db39675f55927e866608d59754b23444d557da77f096328b6",
    "HeroFrondRing": "413aac0120a2433fc814dd476039de1e588215fa2d4cb2d13f3cc5fb41a03674",
    "BcHeroTrunks": "778df16ded934c4e8f87ab8de9d1ff9c3a1b823d4992b1a2e0701d03aa0c42e5",
    "BcHeroCrowns": "0967698b499cf36af78c62fa8c1cd35973fdd9e9b7415f1338e338b8f9e12327",
    "BcSun": "18d69214d26f80975dea43f562d6d4f782b5eb366060cf3e7c39cdcd6fcc9b25",
    "Gl1CliffRimPts": "a9bb33ee9b08f8dc86d6f81db184ad79894187b36f4fa02ae73cfa25c6867da8",
    "Gl1SlopeEdge": "708981d3a9c657877d0ac98330f7de5b8a20fc526befd985371a6308be3067dd",
    "CrystalBoxes": "4089d1cc2eec75ec958acf501aa5f354b8c23fcc1017e8c89fc7f91c2a313c03",
    "Gl2Crystals": "811e7ca27e7557146ec23353c664cfb40fe20f285957f679ae904f8c61796f10",
    "Gl2SparkColors": "49926e1005782e676801887c37d1c292755cdf93dc8e69caf1968bb7d677b591",
    "Gl2Skylight": "f5c461c753fbc70b0fb7f0d736c327a91d777c6fc8de3a27fc18c8f54ddc1462",
    "Gl2SparkDrag": "93fcb1dc96468ce1443c3096a780db2a2d00361cc1feaeaae5688dd90d65d14a",
    "GlSuns": "26fb48cff95e8af2c62825e3cb290e4e72d9ebc717ea61e90521792c55c33acb",
    "Gl1FadeParts": "498e171f781b049001544f2a9f7b882a488d05d5eb932de6909262d7bfc96724",
    "Gl2FadeParts": "ff8dd894d674edcd8019a23178c9c91ef0d687737c01a813aa25e3651fe09c28",
    "RabbitBones": "01cabd4a1e2f0a3a11144206992f3d3fcb991b1cf6262a021ea1a31f4d74afb9",
    "RabbitParents": "a8a0679a585f0db4ecb29b8d5b71a8c4bd49efc056680517593eb5e9b903c1db",
    "RabbitJoints": "3f2536578f2abf051d6c623657b4d4d2c2141a311af9262d7b57fbbd4dcc48ca",
    "RabbitSleevePairs": "35610f3700db950d14f4b967be1b2ba5a5c2d0ba0edb57cca26e6de9ac1408cb",
    "RabbitPartBones": "216ca976209a282aca4644a13601515eea1c8d7a09209d98310cb5b141ba21d6",
    "BunnyClips": "245871061d55eaf8298e0b97af7dca4e3b59f6077c82f9bacf3e99a0753fb0ef",
    "BunnyKeys": "92d9b46ee1b5d68bcd398dea162ba917db67d98b4c17a1d6f09d1be6ae14f86a",
    "CausticSeq1": "c60f84ee430a6bac24ac567747a74c9126fc53eb3ad67f14284cf62e8d24a665",
    "CausticSeq2": "a98f728b5b5d987c3cdf3b9b9758be1806ce7dd3ee334fff7f7aa0f37dc2a76b",
    "FishSpeciesObjIds": "0cd3b62da1dc7f9cf7acd30ede4e6c60e50cd3459324a271e56ff38c593864a4",
    "FishSpeciesCounts": "c66a955ed6356a0c4ac4011d9580207c019a57afe14cb0ace3d2d22521c6f23d",
    "SeaFishKinds": "8e11dc567c43cc2fb736f17aa98c03d26b00a64cb7c8b1d6c12105440138631b",
    "FishSchools": "d7bb94b970aa8bcbf189f6d0eba50289f8df32c1dacd0230759b4998dae839b0",
    "FishSchoolPts": "39fb35ba392e79603cb8e40efcaf6b2e8915ac5b6cdc1c0631eb6b23b7e9ecb2",
    "SeaFishMotion": "a00c84e95c938dfee672f53c8fbbbc17ea35c2e502c6ba8e977dd13f7beb9457",
    "BigSwimmers": "3bc7f0873063f87bb93a43f54dfa0286b80df88495e9c5f9f78cb7920d18c3e5",
    "BigSwimmerPts": "cb045d2080fe84792966fab14d70d5f3953f9898708ea19e44e6d1fb8f487bea",
    "SpecialWaypoints": "3850065b9e293e0302de18d23af7a0310b4c6b181f83716bc0ae6b3fbe567bb0",
    "MorphShark0Body": "c3bfe165b250b157fac7f05c747856450a857492c178d4534a936fc907c4327c",
    "MorphShark0Caust": "4f9b0f2c0ce698d6c50cb2331dda3ec67bb3b66c9474751ae50a2afcc3afb59e",
    "MorphShark1Body": "55a96dbded2212f4e98b0711fab3c19a40a86b515722f3ce0d1a6026054a1629",
    "MorphShark1Caust": "4f9b0f2c0ce698d6c50cb2331dda3ec67bb3b66c9474751ae50a2afcc3afb59e",
    "MorphShark2Body": "55a96dbded2212f4e98b0711fab3c19a40a86b515722f3ce0d1a6026054a1629",
    "MorphShark2Caust": "4f9b0f2c0ce698d6c50cb2331dda3ec67bb3b66c9474751ae50a2afcc3afb59e",
    "MorphWhaleBody": "2c7d630ac10ad48a6a946d8704d3fe738a4d0b0dbbeedd896acb8cc8ffd6e166",
    "MorphWhaleCaust": "74faf46c272075c2e849b86e19c12edebb0ff542e96a4f715e8676995752bcd8",
    "MorphSpecialBody": "c24f2ee6d17b457b9fb14138f31f67799289afc41891e7156a87caefa8923c3d",
    "JellyPos": "62df8f8be194c9f10f7d9dd7d7de367931a19eab0d046a6976a6d019dc77ccb6",
    "ChainAnchors": "32ac089f3a51a9fbe68939a085b9db0938b49b31f1d55ce6c374441ee8f9fb85",
    "ChainMotion": "f3376e30b5ab31749a714f3fc8ee52ed889b248249ea773a3b95eadaa4c0d613",
    "SeaTunnel": "e99b60e98d9ab84802754de2a602499a90875d751962e74e096c7bb05fb30cb5",
    "SeaFishWag": "68409c1391c6784e0ce081434223b229c035945d63b1c8974e1a844eb1f1d2a0",
    "SpecialMotion": "d86352a3b624a7a9eeac4cc3a35b38c99fd8c83f8e6f226e59aa4b7bcbbdf250",
    "SeaGodrayDrift": "396003b34ccce5965f04c6584bc1f3abed6ab96def0bd268f001c6a228d22bb3",
    "KelpSpots": "804f426c6a4e9dd9e79c1cf78ddc5ba655a194c2ff3ad82ad1a41eb09f9de49e",
    "SeaCutoutTextures": "0f1c5c0b5c56f3ab7c743328ce94623a9ad903a32f7e7c37bc281b6311e6054b",
    "SeaFadeParts": "f11a3caeaef18493347ed93d2b9e6d47382b8a8165af0bdf5d9acac5be072c47",
    "FloorHmaps": "e5a804ab6aba7f535d17db5efef7a38cfd4907adb7de49256716e899be156f22",
}


def read_tables(*, xbe, sea_xpr, sea_dat, bri_dat, gl1_dat, gl1_xpr, gl2_xpr, pdg_cat, pdg_xpr):
    """{name: array} of every table, from the bytes of the files named above. StagesRefused(OTHER_VERSION, <table's name>)
    for the first table that cannot be read or is not the known one."""
    reader = Reader({"xbe": xbe, "sea_xpr": sea_xpr, "sea_dat": sea_dat, "bri_dat": bri_dat, "gl1_dat": gl1_dat,
                     "gl1_xpr": gl1_xpr, "gl2_xpr": gl2_xpr, "pdg_cat": pdg_cat, "pdg_xpr": pdg_xpr})
    found = {}
    for name, wanted in SHA256.items():
        try:
            with np.errstate(all="ignore"):
                table = reader.shape(*SHAPES[name]) if name in SHAPES else getattr(reader, name)()
        except (struct.error, LookupError, ValueError, TypeError, ArithmeticError, StopIteration) as e:
            raise StagesRefused(OTHER_VERSION, name) from e
        if hashlib.sha256(table.tobytes()).hexdigest() != wanted:
            raise StagesRefused(OTHER_VERSION, name)
        found[name] = table
    return found
