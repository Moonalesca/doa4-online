"""Tests for the number tables of the DOA2U stages: tools/doa2u_importer/stages/tables.py and motion.py.

  py -3 -B tests/tools/test_stage_tables.py -v        needs numpy, so not -I with a per-user numpy

The motion.bin tests use made-up numbers. The table tests need the games and the old stage tree; a test whose folder is not
given in the environment says "skipped" with the variable's name:
  DOA2U_TEST_FOLDER      the folder that holds DOA2U's datahdd.afs, or the one above it
  DOA4_TEST_FOLDER       the folder that holds DOA4's stg.afs
  DOA2U_STAGES_OLD_TREE  the tree whose stage code still held the tables
A failed check names tables and counts, never a value.
"""
import ast
import hashlib
import importlib.util
import os
import re
import struct
import sys
import unittest
from unittest import mock

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.normpath(os.path.join(HERE, "..", "..", "tools")))

HAS_NUMPY = importlib.util.find_spec("numpy") is not None
if HAS_NUMPY:
    import numpy as np
    from doa2u_importer import sources
    from doa2u_importer.stages import StagesRefused, motion, tables


# ---- motion.bin, made-up numbers -----------------------------------------------------------------------------------

def entry(name, kind, dims, offset, length):
    return struct.pack("<24sB3III", name, kind, *dims, offset, length)


def build(entries, mark=b"D2MO", version=1, count=None, tail=b""):
    """A motion file made by hand: entries are (name, type, dims, data) or ready entry bytes with data b""."""
    at = 12 + 45 * len(entries)
    head, body = struct.pack("<4sII", mark, version, len(entries) if count is None else count), b""
    for name, kind, dims, data in entries:
        pad = -(at + len(body)) % 16
        body += bytes(pad)
        head += entry(name, kind, dims, at + len(body), len(data))
        body += data
    return head + body + tail


FLOATS = struct.pack("<6f", *(i * 0.5 - 1 for i in range(6)))
SHORTS = struct.pack("<8h", *(i * 1000 - 4000 for i in range(8)))
# The same file is built in tests/host/doa2u_stage_motion_host_test.cpp, which holds the same SHA-256.
SAMPLE = [(b"Empty", 1, (0, 0, 0), b""), (b"EmptyRows", 2, (0, 3, 0), b""), (b"Flat", 2, (8, 0, 0), SHORTS),
          (b"Solid", 2, (2, 2, 2), SHORTS), (b"Table", 1, (2, 3, 0), FLOATS)]
SAMPLE_SHA256 = "a401ebb9641a3b42b94718a1546b9996192c06394cb2ff39e6da89cfa7977273"


def sample_tables():
    floats, whole = np.arange(6, dtype="<f4") * 0.5 - 1, np.arange(8, dtype="<i2") * 1000 - 4000
    return {"Table": floats.reshape(2, 3), "Flat": whole, "Solid": whole.reshape(2, 2, 2),
            "Empty": np.zeros(0, "<f4"), "EmptyRows": np.zeros((0, 3), "<i2")}


# (what is wrong, the file, the text of the refusal); the C++ test has the same cases with the same texts.
BAD_FILES = [
    ("wrong mark", build(SAMPLE, mark=b"D2MX"), "not a motion file"),
    ("version 2", build(SAMPLE, version=2), "motion file version 2, not 1"),
    ("shorter than its header", build(SAMPLE)[:11], "the file ends inside its header"),
    ("more tables than bytes", build(SAMPLE, count=0xFFFFFFFF), "the file ends inside its list of tables"),
    ("name of no letters", build([(b"", 1, (1, 0, 0), bytes(4))]), "table 0 has a bad name"),
    ("name with bytes after its end", build([(b"A\0B", 1, (1, 0, 0), bytes(4))]), "table 0 has a bad name"),
    ("two tables with one name", build([(b"A", 1, (1, 0, 0), bytes(4)), (b"A", 1, (1, 0, 0), bytes(4))]),
     "table A is in the file twice"),
    ("tables out of order", build([(b"B", 1, (1, 0, 0), bytes(4)), (b"A", 1, (1, 0, 0), bytes(4))]),
     "table A is out of order"),
    ("type 3", build([(b"A", 3, (1, 0, 0), bytes(4))]), "table A has the unknown type 3"),
    ("a third size without a second", build([(b"A", 1, (0, 0, 4), b"")]), "the sizes of table A do not match its length"),
    ("sizes over the length", build([(b"A", 1, (2, 0, 0), bytes(4))]), "the sizes of table A do not match its length"),
    ("sizes that wrap around 64 bits", build([(b"A", 1, (0x80000000, 0x80000000, 8), b"")]),
     "the sizes of table A do not match its length"),
    ("more columns than a table may have", build([(b"A", 1, (0, 4097, 0), b"")]), "table A has more than 4096 columns or layers"),
    ("more layers than a table may have", build([(b"A", 2, (0, 1, 4097), b"")]), "table A has more than 4096 columns or layers"),
    ("offset between two numbers", struct.pack("<4sII", b"D2MO", 1, 1) + entry(b"A", 1, (1, 0, 0), 66, 4) + bytes(20),
     "table A starts at a bad place"),
    ("offset inside the list", struct.pack("<4sII", b"D2MO", 1, 1) + entry(b"A", 1, (1, 0, 0), 48, 4) + bytes(20),
     "table A starts at a bad place"),
    ("offset inside the table before", struct.pack("<4sII", b"D2MO", 1, 2) + entry(b"A", 1, (8, 0, 0), 112, 32)
     + entry(b"B", 1, (1, 0, 0), 128, 4) + bytes(64), "table B starts at a bad place"),
    ("a table past the end", build([(b"A", 1, (2, 0, 0), bytes(8))])[:-1], "table A runs past the end of the file"),
    ("an end that wraps around 32 bits", struct.pack("<4sII", b"D2MO", 1, 1)
     + entry(b"A", 1, (0x20, 0, 0), 0xFFFFFFF0, 0x80) + bytes(64), "table A runs past the end of the file"),
]


@unittest.skipUnless(HAS_NUMPY, "numpy is not installed for this Python")
class MotionFile(unittest.TestCase):
    def same(self, got, want):
        self.assertEqual(list(got), sorted(want))
        for name, table in want.items():
            self.assertEqual((got[name].dtype.str, got[name].shape), (table.dtype.str, table.shape), name)
            self.assertTrue(np.array_equal(got[name], table), name)

    def test_the_written_file_is_the_one_made_by_hand(self):
        data = motion.pack(sample_tables())
        self.assertEqual(data, build(SAMPLE))
        self.assertEqual(hashlib.sha256(data).hexdigest(), SAMPLE_SHA256)

    def test_every_type_and_empty_tables_come_back(self):
        self.same(motion.read_motion(build(SAMPLE)), sample_tables())
        self.same(motion.read_motion(motion.pack({})), {})
        widest = {"A": np.zeros((0, 4096, 4096), "<i2")}
        self.same(motion.read_motion(motion.pack(widest)), widest)

    def test_bytes_after_the_last_table_are_no_matter(self):
        self.same(motion.read_motion(build(SAMPLE, tail=b"later")), sample_tables())

    def test_damage_is_refused_with_its_own_text(self):
        for what, data, text in BAD_FILES:
            with self.subTest(what), self.assertRaises(ValueError) as e:
                motion.read_motion(data)
            self.assertEqual(str(e.exception), text, what)

    def test_a_file_cut_anywhere_is_refused(self):
        data = build(SAMPLE)
        for n in range(len(data)):
            with self.subTest(n), self.assertRaises(ValueError):
                motion.read_motion(data[:n])

    def test_the_writer_refuses_what_the_file_cannot_hold(self):
        f4 = np.zeros(1, "<f4")
        for what, table in (("float64", {"A": np.zeros(1)}), ("4 sizes", {"A": np.zeros((1, 1, 1, 1), "<f4")}),
                            ("no size", {"A": np.float32(1)}), ("no columns", {"A": np.zeros((2, 0), "<f4")}),
                            ("4097 columns", {"A": np.zeros((0, 4097), "<f4")}),
                            ("4097 layers", {"A": np.zeros((0, 1, 4097), "<f4")}),
                            ("25 letters", {"A" * 25: f4}), ("a space", {"A B": f4}), ("no name", {"": f4})):
            with self.subTest(what), self.assertRaises(ValueError):
                motion.pack(table)
        self.assertEqual(list(motion.read_motion(motion.pack({"A" * 24: f4}))), ["A" * 24])

    def test_a_stage_gets_its_own_tables_and_no_others(self):
        self.assertEqual(sorted(motion.STAGE_TABLES), ["aquarium", "frozen_peaks", "new_zack_island"])
        every = [name for names in motion.STAGE_TABLES.values() for name in names]
        self.assertEqual(len(every), len(set(every)))
        made_up = {name: np.full(3, i, "<i2") for i, name in enumerate(every)}
        made_up["ForTheConverter"] = np.zeros(3)
        for stage, names in motion.STAGE_TABLES.items():
            self.same(motion.read_motion(motion.write_motion(stage, made_up)), {n: made_up[n] for n in names})
        del made_up["BunnyKeys"]
        with self.assertRaises(KeyError):
            motion.write_motion("frozen_peaks", made_up)
        with self.assertRaises(KeyError):
            motion.write_motion("elsewhere", made_up)


# ---- the tables, from the player's files ---------------------------------------------------------------------------

def folder_of(variable):
    path = os.environ.get(variable)
    if not path:
        raise unittest.SkipTest("%s is not set" % variable)
    return path


def read_file(path):
    with open(path, "rb") as f:
        return f.read()


def afs_entry(path, wanted):
    """An archive's entry by its name (the list of names stands behind the last entry)."""
    with open(path, "rb") as f:
        mark, count = struct.unpack("<4sI", f.read(8))
        places = [struct.unpack("<II", f.read(8)) for _ in range(count + 1)]
        f.seek(places[count][0])
        names = f.read(places[count][1])
        index = [names[48 * i:48 * i + 32].split(b"\0")[0].decode("latin-1") for i in range(count)].index(wanted)
        f.seek(places[index][0])
        return f.read(places[index][1])


_inputs = {}


def game_files():
    """read_tables()'s inputs from the two test folders, read once."""
    doa2u, doa4 = folder_of("DOA2U_TEST_FOLDER"), folder_of("DOA4_TEST_FOLDER")
    if not _inputs:
        afs = sources.resolve_doa2u_folder(doa2u)
        hdd, dvd = os.path.join(afs, "datahdd.afs"), os.path.join(afs, "datadvd.afs")
        _inputs.update(xbe=read_file(sources.find_xbe(afs)), sea_xpr=afs_entry(hdd, "stage_SEA.xpr"),
                       sea_dat=afs_entry(hdd, "sSEA_dat.bin"), gl1_dat=afs_entry(hdd, "sGL1_dat.bin"),
                       gl1_xpr=afs_entry(hdd, "stage_GL1.xpr"),
                       gl2_xpr=afs_entry(dvd, "stage_GL2.xpr"), pdg_cat=afs_entry(dvd, "pdg01.cat"),
                       pdg_xpr=afs_entry(dvd, "pdg01.xpr"),
                       bri_dat=afs_entry(os.path.join(doa4, "stg.afs"), "sBRI_dat.bin"))
    return dict(_inputs)


def u32(data, at, order="<"):
    return struct.unpack_from(order + "I", data, at)[0]


class OldTree:
    """The tables as the old tree holds them, parsed from its sources; nothing of it is imported."""

    def __init__(self, root):
        def text(*parts):
            with open(os.path.join(root, *parts), encoding="utf-8") as f:
                return f.read()
        self.sea, self.bunny = text("src", "doa4_sea_data.h"), text("src", "doa4_bri_bunny_anim.h")
        self.fish = text("src", "doa4_sea_fish_motion.h")
        self.cpp = text("src", "doa4_doa2u_stages.cpp")
        self.converter = ast.parse(text("tools", "doa2u_stage_to_doa4.py"))

    @staticmethod
    def c(source, start, columns):
        """The numbers of the C array whose declaration starts so, in rows of `columns`."""
        at = source.index("{", source.index("=", source.index(start)))
        body = re.sub(r"//[^\n]*", "", source[at:source.index("};", at)])
        return np.array([float(x) for x in re.findall(r"-?\d+(?:\.\d*)?(?:e-?\d+)?", body)]).reshape(-1, columns)

    def numbers(self, start, end):
        """The numbers with a point in the stage code from one text to another, comments left out."""
        at = self.cpp.index(start)
        body = re.sub(r"//[^\n]*", "", self.cpp[at:self.cpp.index(end, at)])
        return [float(x) for x in re.findall(r"(?<![\w.])-?\d+\.\d+", body)]

    def slope(self):
        """x and z of the corners of the snow slope's right-hand edge."""
        at = self.cpp.index("float Gl1SlopeMaxX(float z)")
        steps = re.findall(r"if \(z <= [^;]*;", self.cpp[at:self.cpp.index("\n}", at)])
        first, second, third = ([float(x) for x in re.findall(r"(?<![\w.])-?\d+\.\d+", step)] for step in steps)
        corners = [[first[1], first[0]], [second[2], second[0]], [third[2], third[0]]]
        (ax, az), (bx, bz), (cx, cz) = corners
        if second != [bz, ax, bx, ax, az, bz, az] or third != [cz, bx, cx, bx, bz, cz, bz]:
            raise ValueError("the old slope function reads another way")
        return corners

    def suns(self):
        """of Frozen Peaks, upper and lower"""
        numbers = self.numbers("const float sun_x = show_gl1_sun", "float sdx = sun_x")
        return [numbers[0::2], numbers[1::2]]

    def island_sun(self):
        """The one other sun of the stage code: its direction is taken a second time, after Frozen Peaks'."""
        first, second = [m.start() for m in re.finditer(r"float sdx = \S+ - eye\[0\]", self.cpp)]
        return self.numbers(self.cpp[second:second + 200], "const float slen")

    def rabbit_joints(self):
        """The place of each of the rabbit's 15 bones on the bone it hangs on; the first one hangs on none."""
        number, rows = r"([-+]?\d+\.\d+)f", {0: [0.0] * 3}
        for *place, bone in re.findall(r"child_pos\(\d+, bm\[\d+\], %s, %s, %s, (\d+)\);" % ((number,) * 3), self.cpp):
            rows[int(bone)] = [float(x) for x in place]
        return [rows[bone] for bone in range(15)]

    def skylight(self):
        """x and z of the middle that the ice motes fall round, written four times over."""
        found = {(float(x), float(z)) for x, z in re.findall(
            r"m\.x = (\d+\.\d+)f \+ std::cos\(ang\) \* rad;\n[^\n]*\n *m\.z = (\d+\.\d+)f", self.cpp)}
        (middle,) = found
        return [middle]

    def few(self, *patterns):
        """[the numbers that the patterns find in the stage code]; each pattern has the same ones wherever it fits."""
        row = []
        for pattern in patterns:
            (found,) = {m if isinstance(m, tuple) else (m,) for m in re.findall(pattern.replace("NUM", r"(-?\d+\.\d+)f"), self.cpp)}
            row += [float(x) for x in found]
        return [row]

    def assigned(self, name, which=0):
        nodes = [n for n in ast.walk(self.converter) if isinstance(n, ast.Assign)
                 and any(getattr(t, "id", "") == name for t in n.targets)]
        return sorted(nodes, key=lambda n: n.lineno)[which].value

    def value(self, node):
        return eval(compile(ast.Expression(node), "old", "eval"), {"range": range})

    def fades(self):
        """{stage: {part: (group, group)}}"""
        calls = [n for n in ast.walk(self.converter) if isinstance(n, ast.Call) and isinstance(n.func, ast.Attribute)
                 and n.func.attr == "update" and getattr(n.func.value, "id", "") == "obj_fade_map"]
        return dict(zip(("GL2", "GL1", "SEA"), (self.value(n.args[0]) for n in sorted(calls, key=lambda n: n.lineno))))

    def crystals(self):
        loops = [n for n in ast.walk(self.converter) if isinstance(n, ast.For) and isinstance(n.target, ast.Tuple)
                 and [getattr(t, "id", "") for t in n.target.elts] == ["rx", "rz", "rad", "htop"]]
        return np.array(self.value(loops[0].iter))

    def rabbit(self):
        """(bone: part, parent) and (part: bone)"""
        meta, parts = self.assigned("rigid_bone_meta"), self.assigned("bone_xf")
        return ({self.value(k): (self.value(v.elts[0]), self.value(v.elts[1])) for k, v in zip(meta.keys, meta.values)},
                {self.value(k): self.value(v.elts[1]) for k, v in zip(parts.keys, parts.values)})


@unittest.skipUnless(HAS_NUMPY, "numpy is not installed for this Python")
class RealTables(unittest.TestCase):
    def equal(self, name, got, want, dtype):
        """Number by number, and exactly: the old number as this table's type is the number read."""
        want = np.asarray(want)
        self.assertEqual((got[name].dtype.str, got[name].shape), (dtype, want.shape), name)
        wrong = int((got[name] != want.astype(dtype)).sum())
        self.assertEqual(wrong, 0, "%s: %d of %d numbers differ" % (name, wrong, want.size))
        self.assertTrue(got[name].tobytes() == want.astype(dtype).tobytes(), "%s: the sign of a zero" % name)
        self.compared.add(name)

    def test_every_table_equals_the_old_code(self):
        files, old = game_files(), OldTree(folder_of("DOA2U_STAGES_OLD_TREE"))
        got, self.compared = tables.read_tables(**files), set()
        # the two headers
        for name, columns in (("CausticSeq1", 0), ("CausticSeq2", 0), ("FishSpeciesObjIds", 0), ("FishSpeciesCounts", 0),
                              ("FishSchools", 12), ("FishSchoolPts", 3), ("BigSwimmers", 9), ("BigSwimmerPts", 3),
                              ("SpecialWaypoints", 3)):
            want = old.c(old.sea, " k%s[" % name, columns or 1)
            self.equal(name, got, want if columns else want[:, 0], "<f4" if columns else "<i2")
        morphs = re.findall(r"int16_t k(Morph\w+)\[(\d+)\]\[(\d+)\]\[3\]", old.sea)
        self.assertEqual(len(morphs), 9)
        for name, poses, points in morphs:
            self.equal(name, got, old.c(old.sea, " k%s[" % name, 3).reshape(int(poses), int(points), 3), "<i2")
        self.equal("BunnyKeys", got, old.c(old.bunny, " kKeys[", 53), "<i2")
        self.equal("BunnyClips", got, old.c(old.bunny, " kClips[", 3), "<f4")
        # the stage code
        for name, start, columns in (("BcHeroTrunks", " kBcHeroTrunks[6", 3), ("BcHeroCrowns", " kBcHeroCrowns[6", 3),
                                     ("Gl1CliffRimPts", " Pt kPts[", 2), ("JellyPos", " kJellyPos[10", 3),
                                     ("ChainAnchors", " kChainAnchors[4", 2)):
            self.equal(name, got, old.c(old.cpp, start, columns), "<f4")
        self.equal("Gl2Crystals", got, old.c(old.cpp, " kGl2Crystals[5", 3)[:, :2], "<f4")
        self.equal("Gl1SlopeEdge", got, old.slope(), "<f4")
        self.equal("GlSuns", got, old.suns(), "<f4")
        self.equal("Gl2Skylight", got, old.skylight(), "<f4")
        self.equal("RabbitJoints", got, old.rabbit_joints(), "<f4")
        self.equal("BcSun", got, [old.island_sun()], "<f4")
        colours = re.findall(r"0x00([0-9A-F]{6})u", old.cpp[old.cpp.index("kGl2IceColorPal[8]"):].split("};")[0])
        self.equal("Gl2SparkColors", got, [list(bytes.fromhex(c)) for c in colours], "<i2")
        parents = old.cpp[old.cpp.index("kParentBone[15] = {"):].split("{")[1].split("}")[0]
        self.equal("RabbitParents", got, [int(p) for p in parents.split(",")], "<i2")
        self.equal("SeaGodrayDrift", got, old.c(old.cpp, " kGodrayDu[8", 1)[:, 0], "<f4")
        self.equal("SeaFishMotion", got, [old.c(old.fish, "MotionParams kOpenWater", 13)[0],
                                          old.c(old.fish, "MotionParams kUnderGlass", 13)[0]], "<f4")
        self.equal("Gl2SparkDrag", got, old.few(r"const float drag = std::pow\(NUM, dt \* 60"), "<f4")
        self.equal("SeaFishWag", got, old.few(r"wag = \(NUM / 65536", r"swim \* 60\.0f \* \(NUM / 65536"), "<f4")
        self.equal("SeaTunnel", got, old.few(r"yAnchor = NUM \+", r"zAnchor = NUM;", r"if \(pz >= NUM\)", r"if \(px >= NUM && px <="),
                   "<f4")
        self.equal("ChainMotion", got, old.few(r"\+ ch\.v\d \* NUM", r"ch\.a\d \* (-\d\.\d+)f", r"- ch\.a\d\) \* NUM \+",
                                               r"imp\d = NUM \* \(0"), "<f4")
        self.equal("SpecialMotion", got, old.few(
            r"\[c\] \*= std::pow\(NUM, df\);\n        }", r"t_state = std::min\(1\.0f, [^\n]*\n            for[^\n]*pow\(NUM, df\);\n"
            r"            sp\.morph", r"sp\.pitch[^\n]*\n            for[^\n]*pow\(NUM, df\);\n            if", r"fwd_x \* NUM \* df",
            r"\? \(NUM \* df\)", r"vlen < NUM\)", r"NUM / vlen"), "<f4")
        # the converter
        self.equal("ShorePalmKinds", got, old.value(old.assigned("_BC_PALM69_VARIANTS")), "<i4")
        self.equal("HeroPalms", got, [[part, *place, *turns] for part, place, turns in
                                      old.value(old.assigned("_BC_HERO_PALMS"))], "<f8")
        self.equal("HeroFrondRing", got, old.value(old.assigned("_BC_HERO_FROND_RING")), "<f8")
        crowns = old.value(old.assigned("_BC_HERO_CROWN_POS"))
        self.equal("HeroCrownPos", got, [crowns[244], crowns[245]], "<f8")
        self.equal("CrystalBoxes", got, old.crystals()[:, [0, 1, 3]], "<f8")
        self.equal("KelpSpots", got, np.array(old.value(old.assigned("kelp_spots")))[:, [0, 2]], "<f8")
        specs = old.value(old.assigned("DOA2U_FLOOR_HMAP_SPECS"))
        self.equal("FloorHmaps", got, np.array([specs[s][:7] for s in ("BC", "GL1", "GL2", "SEA")], np.int64), "<u4")
        self.equal("SeaFishKinds", got, np.array(old.value(old.assigned("sea_species_specs")), int), "<i4")
        self.equal("SeaCutoutTextures", got, sorted(old.value(old.assigned("cutout_texs", 1))), "<i4")
        fades = old.fades()
        for stage, name, ours in (("GL1", "Gl1FadeParts", 7), ("GL2", "Gl2FadeParts", 41), ("SEA", "SeaFadeParts", 0)):
            rows = got[name].tolist()
            self.assertEqual(len(fades[stage]) - len(rows), ours, name)
            self.equal(name, got, [[part, *fades[stage][part]] for part, _, _ in rows], "<i4")
        bones, part_bones = old.rabbit()
        self.equal("RabbitBones", got, [[bones[b][0], -1 if bones[b][1] is None else bones[b][1]] for b in range(15)], "<i4")
        self.equal("RabbitPartBones", got, sorted(part_bones.items()), "<i4")
        self.equal("RabbitSleevePairs", got, sorted((p, *b) for p, b in old.value(old.assigned("sleeve_pair")).items()), "<i4")
        self.assertEqual(self.compared, set(got))
        self.assertEqual(set(got), set(tables.SHA256))

    def test_the_stage_files_hold_the_tables_the_game_needs(self):
        got, count = tables.read_tables(**game_files()), 0
        for stage, names in motion.STAGE_TABLES.items():
            back = motion.read_motion(motion.write_motion(stage, got))
            self.assertEqual(sorted(back), sorted(names))
            for name in names:
                self.assertEqual(hashlib.sha256(back[name].tobytes()).hexdigest(), tables.SHA256[name], name)
                count += 1
        self.assertEqual(count, 37)

    def test_whole_numbers_in_the_mixed_tables_are_exact(self):
        got = tables.read_tables(**game_files())
        for name, columns in (("FishSchools", 5), ("BunnyClips", 3)):
            whole = got[name][:, :columns]
            self.assertTrue((whole == np.rint(whole)).all(), name)
        swimmers = got["BigSwimmers"][:, [0, 1, 3, 7, 8]]
        self.assertTrue((swimmers == np.rint(swimmers)).all())
        self.assertEqual(int(got["FishSchools"][:, 1].sum()), int(got["FishSpeciesCounts"].sum()))

    def test_each_table_is_held_to_its_own_hash(self):
        files = game_files()
        self.assertEqual(len(tables.SHA256), 55)
        for name in tables.SHA256:
            with self.subTest(name), mock.patch.dict(tables.SHA256, {name: "0" * 64}):
                with self.assertRaises(StagesRefused) as e:
                    tables.read_tables(**files)
                self.assertEqual((e.exception.code, e.exception.text), ("other-version", name))

    def test_one_changed_byte_is_another_version(self):
        files = game_files()
        xbe, sea, gl1, gl2, bri, cat = (files[k] for k in ("xbe", "sea_dat", "gl1_dat", "gl2_xpr", "bri_dat", "pdg_cat"))
        base, count = u32(xbe, 0x104), u32(xbe, 0x11C)
        heads = [struct.unpack_from("<5I", xbe, u32(xbe, 0x120) - base + 56 * i) for i in range(count)]

        def va(address):
            return next(raw + address - at for _, at, _, raw, size in heads if at <= address < at + size)

        def pushed(code, helper, nth=0):
            """The top byte of the last number pushed before the nth call of `helper` in the code from `code` on."""
            at, start = va(code), va(code)
            while True:
                if xbe[at] == 0xE8 and (code + at - start + 5 + u32(xbe, at + 1)) & 0xFFFFFFFF == helper:
                    if not nth:
                        return max(p for p in range(at - 24, at - 4) if xbe[p] == 0x68) + 4
                    nth -= 1
                at += 1

        rim = next(p for p in range(gl1_edges(gl1), len(gl1), 8) if struct.unpack_from("<H", gl1, p + 6)[0] == 0x21)
        crystal = u32(gl2, 0x14 + u32(gl2, 0x14 + 0x14 + 4 * 122) + 0x0C + 4)
        cell = xbe.index(struct.pack("<2I", 0x05110FF3, 0xE0D690), va(0x1438B0))
        cell = xbe.rindex(struct.pack("<I", 0x05100FF3), 0, cell)       # the load before the floor cell is stored
        joints = u32(cat, 0x10)
        fading = next(a for a in range(0x77E190, 0x77ECC0, 0x2C) if xbe[va(a) + 1] < 0x80 and xbe[va(a) + 2] != 0xFF)
        first_path = u32(xbe, va(0x77FF28))
        places = [
            ("xbe", va(0x6EDCC8), 1, "ShorePalmKinds"),
            ("xbe", pushed(0x342330, 0x283FC0), 0x80, "HeroPalms"),
            ("xbe", pushed(0x3414A0, 0x285330, 1), 0x80, "HeroFrondRing"),
            ("xbe", va(0x6FF580), 1, "Gl1FadeParts"), ("xbe", va(0x7013D4), 1, "Gl2FadeParts"),
            ("xbe", va(fading), 1, "SeaFadeParts"), ("xbe", va(0x77EDF0) + 3, 0x80, "KelpSpots"),
            ("xbe", va(0x442598), 1, "FloorHmaps"), ("xbe", cell + 2, 1, "FloorHmaps"),
            ("xbe", va(0x77FF28) + 8, 1, "FishSpeciesObjIds"),
            ("xbe", va(0x77EEC8) + 3, 0x80, "FishSchools"), ("xbe", va(first_path) + 3, 0x80, "FishSchoolPts"),
            ("xbe", va(0x780390) + 0x17, 0x80, "BigSwimmers"), ("xbe", va(0x77F9F8) + 3, 0x80, "BigSwimmerPts"),
            ("xbe", va(0x780570) + 3, 0x80, "SpecialWaypoints"), ("xbe", va(0x77ECC0), 1, "CausticSeq1"),
            ("xbe", va(0x77ED00), 1, "CausticSeq2"), ("xbe", va(0x780440) + 3, 0x80, "JellyPos"),
            ("xbe", va(0x7804E0) + 3, 0x80, "ChainAnchors"),
            ("xbe", va(0x77EEC8) + 7, 0x80, "SeaFishMotion"), ("xbe", va(0x77EF68) + 7, 0x80, "SeaFishMotion"),
            ("xbe", va(0x77ED48) + 7, 0x80, "SeaGodrayDrift"), ("xbe", va(0x6ED710) + 3, 0x80, "BcSun"),
            ("xbe", va(0x6FED88) + 3, 0x80, "GlSuns"), ("xbe", va(0x7007D8) + 3, 0x80, "GlSuns"),
            ("xbe", va(0x7009A0), 1, "Gl2SparkColors"),
            ("gl1_xpr", left_of_the_slope(files["gl1_xpr"]) + 3, 0x80, "Gl1SlopeEdge"),
            ("gl1_dat", rim + 6, 0x40, "Gl1CliffRimPts"), ("gl2_xpr", crystal + 3, 0x40, "CrystalBoxes"),
            ("sea_xpr", first_dxt1_format(files["sea_xpr"]), 1, "SeaCutoutTextures"),
            ("pdg_cat", joints + u32(cat, joints + 4 * 6) + 8, 0x40, "RabbitSleevePairs"),
            ("pdg_xpr", 0, 1, "RabbitBones"),
            ("bri_dat", u32(bri, 4 * 5, ">") + 3, 1, "BunnyClips"), ("bri_dat", u32(bri, 4 * 5, ">") + 12, 0x80, "BunnyKeys"),
            ("bri_dat", u32(bri, 4 * 18, ">"), 0x80, "BunnyKeys")]
        for section, name in ((8, "MorphShark0Body"), (9, "MorphShark0Caust"), (12, "MorphShark1Body"),
                              (13, "MorphShark1Caust"), (16, "MorphShark2Body"), (17, "MorphShark2Caust"),
                              (4, "MorphWhaleBody"), (5, "MorphWhaleCaust"), (18, "MorphSpecialBody")):
            at = u32(sea, 4 * section)
            places.append(("sea_dat", at + u32(sea, at + u32(sea, at + 0x1C) + 8) + 3, 0x80, name))
        for key, at, bit, name in places:
            changed = bytearray(files[key])
            changed[at] ^= bit
            with self.subTest(name):
                with self.assertRaises(StagesRefused) as e:
                    tables.read_tables(**dict(files, **{key: bytes(changed)}))
                self.assertEqual((e.exception.code, e.exception.text), ("other-version", name))

    def test_a_cut_or_empty_file_is_another_version(self):
        files = game_files()
        for key, data in files.items():
            for part in (data[:n] for n in (0, 3, 0x40, 0x1000)):
                if key == "pdg_xpr" and len(part) > 3:
                    continue            # only its first word is read
                with self.subTest("%s, %d bytes" % (key, len(part))):
                    with self.assertRaises(StagesRefused) as e:
                        tables.read_tables(**dict(files, **{key: part}))
                    self.assertEqual(e.exception.code, "other-version")


def gl1_edges(gl1):
    section = u32(gl1, 0)
    return section + u32(gl1, section + 8)


def left_of_the_slope(xpr):
    """Where the x of a point far to the left on the slope stands (part 165, near z 9.5): with its sign changed, the
    slope ends elsewhere on the right."""
    count, place = struct.unpack_from("<2I", xpr, 0x14 + u32(xpr, 0x14 + 0x14 + 4 * 165) + 0x0C)
    points = [struct.unpack_from("<3f", xpr, place + 32 * i) for i in range(count)]
    best = min((i for i in range(count) if abs(points[i][2] - 9.5) < 0.1), key=lambda i: points[i][0])
    return place + 32 * best


def first_dxt1_format(xpr):
    """The format byte of the first DXT1 picture that has see-through points in SEA's list (picture 36)."""
    at, pictures = 0x14 + u32(xpr, 0x10), 0
    while True:
        if u32(xpr, at) >> 16 & 7 == 0:
            at += 12
            continue
        if pictures == 36:
            return at + 13
        at, pictures = at + 20, pictures + 1


@unittest.skipUnless(HAS_NUMPY, "numpy is not installed for this Python")
class MadeUpFiles(unittest.TestCase):
    def test_files_that_are_no_game_files_are_another_version(self):
        for fill in (b"", bytes(4096), b"\xff" * 4096, bytes(range(256)) * 16):
            with self.subTest(fill[:4]), self.assertRaises(StagesRefused) as e:
                tables.read_tables(xbe=fill, sea_xpr=fill, sea_dat=fill, bri_dat=fill, gl1_dat=fill, gl1_xpr=fill, gl2_xpr=fill,
                                   pdg_cat=fill, pdg_xpr=fill)
            self.assertEqual(e.exception.code, "other-version")

    def test_numbers_that_would_not_be_exact_are_an_error(self):
        self.assertEqual(tables.mixed([[1 << 24, 3]], [[0.5]]).tolist(), [[1 << 24, 3, 0.5]])
        with self.assertRaises(ValueError):
            tables.mixed([[(1 << 24) + 1, 3]], [[0.5]])
        self.assertEqual(tables.shorts([-32767.4, 32767.4]).tolist(), [-32767, 32767])
        self.assertEqual(tables.shorts([-32768, -32768.4]).tolist(), [-32768, -32768])
        for value in (32767.6, -32768.6, float("nan"), float("inf")):
            with self.subTest(value), self.assertRaises(ValueError):
                tables.shorts([value])

    def test_refusal_codes_are_the_known_ones(self):
        with self.assertRaises(ValueError):
            StagesRefused("another", "text")


if __name__ == "__main__":
    unittest.main(verbosity=2)
