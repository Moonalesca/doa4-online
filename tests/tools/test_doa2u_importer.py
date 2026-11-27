"""Tests for the DOA2U importer's source checks and template derivation (DOA2U phase 2 plan, Part D, Task 10).

tools/doa2u_importer/ (stdlib only) checks the player's DOA2U folder (the three .afs archives and DOA2.xbe, accepted by
its SHA-256 pin or, when its section digests match and the only header difference is the certificate's media/region,
through a restored copy) and the player's DOA4 folder (default.xex with a pinned SHA-256, chrtwo.afs), and derives the
nine template files the editor engine reads (model-template.tpr = chrtwo.afs entry 116; eight native-*.bin read from the
encrypted XEX2 image and rebased), refusing the whole set unless all nine SHA-256 values match.

Every fixture here is synthetic: no game file is read. Every refusal test asserts the reason text.

Run: py -3 -I tests/tools/test_doa2u_importer.py   (writes only under per-test temporary folders)
"""
import ast
import hashlib
import os
import random
import shutil
import struct
import sys
import tempfile
import unittest
from unittest import mock

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
if ROOT not in sys.path:
    sys.path.insert(0, ROOT)

from tools.doa2u_importer import ImportRefused, aes128, afs, sources, templates, xex  # noqa: E402

PACKAGE_DIR = os.path.join(ROOT, "tools", "doa2u_importer")
SESSION = bytes(range(0x10, 0x20))
BASE = 0x82000000


def sha256(data):
    return hashlib.sha256(data).hexdigest()


def rng_bytes(seed, n):
    return random.Random(seed).randbytes(n)


# ----------------------------------------------------------------------------------------------------------- XEX side
def cbc_encrypt(key, data):
    """One CBC stream, zero IV (the test's encrypt side; the code under test only decrypts)."""
    cipher = aes128.AES128(key)
    prev = bytes(16)
    out = bytearray()
    for i in range(0, len(data), 16):
        prev = cipher.encrypt_block(bytes(a ^ b for a, b in zip(data[i:i + 16], prev)))
        out += prev
    return bytes(out)


def build_xex(parts, enc=1, comp=1, magic=b"XEX2", with_ffi=True, session=SESSION, base=BASE, sec_off=0x200):
    """parts: [(data bytes, zero_size)]. The data parts are concatenated and encrypted as ONE CBC stream.
    A sec_off whose +0x150..+0x160 runs past pe_off leaves the wrapped session key out (a short key)."""
    pe_off, ffi = 0x1000, 0x40
    hdr = bytearray(pe_off)
    hdr[0:4] = magic
    opts = [(0x10201, base)]
    if with_ffi:
        opts.append((0x3FF, ffi))
    struct.pack_into(">IIIII", hdr, 4, 0, pe_off, 0, sec_off, len(opts))
    for i, (k, v) in enumerate(opts):
        struct.pack_into(">II", hdr, 0x18 + 8 * i, k, v)
    struct.pack_into(">IHH", hdr, ffi, 8 + 8 * len(parts), enc, comp)
    for i, (d, z) in enumerate(parts):
        struct.pack_into(">II", hdr, ffi + 8 + 8 * i, len(d), z)
    struct.pack_into(">I", hdr, sec_off + 0x110, base)
    if sec_off + 0x160 <= pe_off:
        hdr[sec_off + 0x150:sec_off + 0x160] = aes128.AES128(xex.RETAIL_KEY).encrypt_block(session)
    body = b"".join(d for d, _ in parts)
    body += bytes(-len(body) % 16)
    if enc == 1:
        body = cbc_encrypt(session, body)
    return bytes(hdr) + body


def expand(parts):
    return b"".join(d + bytes(z) for d, z in parts)


# Basic block 1 is AES-aligned (0x40), block 2 is not (0x35), so block 3's data starts mid-AES-block in the body.
PARTS = [(rng_bytes(1, 0x40), 0x20), (rng_bytes(2, 0x35), 0x13), (rng_bytes(3, 0x50), 0x30)]
IMAGE = expand(PARTS)  # 0x128 bytes: B1 0x00-0x40, zero 0x40-0x60, B2 0x60-0x95, zero 0x95-0xA8, B3 0xA8-0xF8, zero -0x128
RANGES = [
    (BASE + 0x30, 0x40),   # crosses basic block 1's end, its zero run and block 2's start
    (BASE + 0x98, 0x08),   # inside a zero run
    (BASE + 0x07, 0x1A),   # starts mid-AES-block
    (BASE + 0x60, 0x10),   # first AES block of basic block 2: its C_(i-1) is block 1's last ciphertext block
    (BASE + 0x90, 0x30),   # crosses block 2 -> zero run -> block 3 (block 3 starts mid-AES-block in the body)
    (BASE + 0x100, 0x28),  # ends exactly at the image end
    (BASE, len(IMAGE)),    # the whole image
]


# ----------------------------------------------------------------------------------------------------------- AFS side
def build_afs(entries, order):
    """entries: list of bytes; order: the order their data is laid out in the file (offsets not in index order)."""
    head = 8 + 8 * len(entries)
    pos = (head + 0x7FF) & ~0x7FF
    offsets = [0] * len(entries)
    blob = bytearray()
    for idx in order:
        offsets[idx] = pos + len(blob)
        blob += entries[idx] + bytes(-len(entries[idx]) % 0x800)
    out = bytearray(b"AFS\0" + struct.pack("<I", len(entries)))
    for i, e in enumerate(entries):
        out += struct.pack("<II", offsets[i], len(e))
    out += bytes(pos - len(out))
    return bytes(out + blob)


# ----------------------------------------------------------------------------------------------------- templates side
NAMES = ["model-template.tpr", "native-8216f2a4.bin", "native-822a9fbc.bin", "native-822aab6c.bin",
         "native-82c2b2b0.bin", "native-82c434b0.bin", "native-82c44a30.bin", "native-82c47650.bin",
         "native-82c4d000.bin"]
# (image offset, size) of each native file in the synthetic image; relocations (offset in file, delta)
NATIVE_AT = {
    "native-8216f2a4.bin": (0x010, 8), "native-822a9fbc.bin": (0x021, 8), "native-822aab6c.bin": (0x033, 4),
    "native-82c2b2b0.bin": (0x100, 0x40), "native-82c434b0.bin": (0x150, 0x10), "native-82c44a30.bin": (0x170, 0x20),
    "native-82c47650.bin": (0x1A0, 0x10), "native-82c4d000.bin": (0x1C0, 0x30),
}
RELOCS = {
    "native-82c2b2b0.bin": [(0x08, 0x2C), (0x10, -0x30)],
    "native-82c47650.bin": [(0x04, -0xFFC0)],
    "native-82c4d000.bin": [(0x00, 0x8), (0x0C, -0x128B8), (0x2C, -0xFFC0)],
}
PLANTED = {  # (file, offset) -> image word; the 0x82C2B2B0 +0x20 word is a pointer NOT in the relocation list
    ("native-82c2b2b0.bin", 0x08): 0x82001000, ("native-82c2b2b0.bin", 0x10): 0x82001234,
    ("native-82c2b2b0.bin", 0x20): 0x82005678, ("native-82c47650.bin", 0x04): 0x82C54A00,
    ("native-82c4d000.bin", 0x00): 0x82000010, ("native-82c4d000.bin", 0x0C): 0x82020000,
    ("native-82c4d000.bin", 0x2C): 0x82C60000,
}
TPR = rng_bytes(50, 0x123)
TPR_ENTRY = 2


def template_image():
    img = bytearray(rng_bytes(40, 0x260))
    for (name, off), word in PLANTED.items():
        struct.pack_into(">I", img, NATIVE_AT[name][0] + off, word)
    return bytes(img)


def expected_templates(image):
    out = {"model-template.tpr": TPR}
    for name, (off, size) in NATIVE_AT.items():
        data = bytearray(image[off:off + size])
        for roff, delta in RELOCS.get(name, []):
            word = struct.unpack_from(">I", data, roff)[0]
            struct.pack_into(">I", data, roff, (word + delta) & 0xFFFFFFFF)
        out[name] = bytes(data)
    return out


def template_map(expected, wrong=()):
    files = []
    for name in NAMES:
        sha = sha256(expected[name])
        if name in wrong:
            sha = sha256(expected[name] + b"x")
        entry = {"name": name, "size": len(expected[name]), "sha256": sha}
        if name == "model-template.tpr":
            entry["afs"] = {"archive": "chrtwo.afs", "entry": TPR_ENTRY}
        else:
            off, size = NATIVE_AT[name]
            entry["profiles"] = {
                "rev1": {"address": BASE + off, "relocations": [list(r) for r in RELOCS.get(name, [])]},
                "retail": {"address": BASE + off, "relocations": []},
            }
        files.append(entry)
    return {"files": files}


# ---------------------------------------------------------------------------------------------------------- XBE side
XBE_BASE = 0x10000
CERT_OFF = 0x184
CERT_SIZE = 0x1EC
SEC_NAMES = [b".text", b".data", b"DOLBY"]
SEC_DATA = [rng_bytes(70 + i, n) for i, n in enumerate((0x300, 0x200, 0x100))]
SEC_OFF = [0x1000, 0x1400, 0x1800]


def build_xbe(media=0x202, region=3, version=1, corrupt_section=None, cert_addr=None, section2_flags=0,
              gap_flip=False):
    """cert_addr overrides the certificate address field; section2_flags changes a section header field outside its
    digest; gap_flip changes one byte between section 0's and section 1's raw data (outside every span and digest)."""
    raw = bytearray(rng_bytes(60, 0x2000))
    sec_tab = CERT_OFF + CERT_SIZE
    names_off = sec_tab + 56 * len(SEC_NAMES)
    hdr_size = names_off + 16 * len(SEC_NAMES)
    raw[0:4] = b"XBEH"
    struct.pack_into("<IIII", raw, 0x104, XBE_BASE, hdr_size, 0x2000, 0x184)
    struct.pack_into("<III", raw, 0x118, XBE_BASE + CERT_OFF, len(SEC_NAMES), XBE_BASE + sec_tab)
    struct.pack_into("<I", raw, CERT_OFF, CERT_SIZE)
    struct.pack_into("<I", raw, CERT_OFF + 0x9C, media)
    struct.pack_into("<I", raw, CERT_OFF + 0xA0, region)
    struct.pack_into("<I", raw, CERT_OFF + 0xAC, version)
    for i, (nm, data, off) in enumerate(zip(SEC_NAMES, SEC_DATA, SEC_OFF)):
        h = sec_tab + 56 * i
        name_at = names_off + 16 * i
        raw[name_at:name_at + 16] = nm + bytes(16 - len(nm))
        struct.pack_into("<9I", raw, h, 0, XBE_BASE + off, len(data), off, len(data), XBE_BASE + name_at, 0, 0, 0)
        raw[h + 36:h + 56] = hashlib.sha1(struct.pack("<I", len(data)) + data).digest()
        raw[off:off + len(data)] = data
        if i == 2:
            struct.pack_into("<I", raw, h, section2_flags)
    if corrupt_section is not None:
        raw[SEC_OFF[corrupt_section] + 5] ^= 0xFF
    if gap_flip:
        raw[0x1350] ^= 0xFF
    if cert_addr is not None:
        struct.pack_into("<I", raw, 0x118, cert_addr)
    return bytes(raw)


PINNED_XBE = build_xbe()
XBE_PIN = sha256(PINNED_XBE)
USER_MEDIA, USER_REGION = 0x400001FF, 7


class TempCase(unittest.TestCase):
    def setUp(self):
        self.tmp = tempfile.mkdtemp(prefix="t10_")
        self.addCleanup(shutil.rmtree, self.tmp, True)

    def write(self, rel, data):
        path = os.path.join(self.tmp, *rel.split("/"))
        os.makedirs(os.path.dirname(path), exist_ok=True)
        with open(path, "wb") as f:
            f.write(data)
        return path

    def snapshot(self, folder):
        out = {}
        if not os.path.isdir(folder):
            return None
        for name in sorted(os.listdir(folder)):
            with open(os.path.join(folder, name), "rb") as f:
                out[name] = f.read()
        return out


# ------------------------------------------------------------------------------------------------------------- tests
class AesTests(unittest.TestCase):
    def test_aes_fips197_vector(self):
        key = bytes(range(16))
        plain = bytes.fromhex("00112233445566778899aabbccddeeff")
        cipher = bytes.fromhex("69c4e0d86a7b0430d8cdb78070b4c55a")
        self.assertEqual(aes128.AES128(key).encrypt_block(plain), cipher)
        self.assertEqual(aes128.AES128(key).decrypt_block(cipher), plain)
        self.assertEqual(aes128.decrypt_block(key, cipher), plain)
        self.assertEqual(aes128.encrypt_block(key, plain), cipher)


class XexTests(TempCase):
    def test_xex_ranges_equal_full_decrypt(self):
        path = self.write("a/default.xex", build_xex(PARTS))
        got = xex.read_ranges(path, RANGES)
        self.assertEqual(len(got), len(RANGES))
        for (addr, size), data in zip(RANGES, got):
            off = addr - BASE
            self.assertEqual(data, IMAGE[off:off + size], "range 0x%X+0x%X" % (addr, size))

    def test_xex_plain_body_ranges(self):
        path = self.write("a/default.xex", build_xex(PARTS, enc=0))
        got = xex.read_ranges(path, RANGES)
        for (addr, size), data in zip(RANGES, got):
            off = addr - BASE
            self.assertEqual(data, IMAGE[off:off + size], "range 0x%X+0x%X" % (addr, size))

    def refused(self, data, reason, ranges=((BASE, 4),)):
        path = self.write("r/default.xex", data)
        with self.assertRaises(ImportRefused) as cm:
            xex.read_ranges(path, list(ranges))
        self.assertIn(reason, cm.exception.reason)
        self.assertIn("default.xex", str(cm.exception))

    def test_xex_compression_2_refused(self):
        self.refused(build_xex(PARTS, comp=2), "compression 2 (LZX) is not supported")

    def test_xex_refusals(self):
        self.refused(build_xex(PARTS, magic=b"XEX1"), "not an XEX2 file")
        self.refused(build_xex(PARTS, with_ffi=False), "no file format info header (0x3FF)")
        self.refused(build_xex(PARTS, enc=2), "encryption 2 is not supported")
        self.refused(build_xex(PARTS, comp=0), "compression 0 is not supported")
        self.refused(build_xex(PARTS), "outside the image", [(BASE + 0x100, 0x29)])
        self.refused(build_xex(PARTS), "outside the image", [(BASE - 1, 2)])
        path = self.write("ok/default.xex", build_xex(PARTS))
        self.assertEqual(xex.read_ranges(path, [(BASE + 0x100, 0x28)]), [IMAGE[0x100:0x128]])

    def test_xex_malformed_headers_refused(self):
        # fix round 1 (m2, m3): each malformed header raises ImportRefused with its own reason, never a raw error
        self.refused(b"XEX2" + bytes(8), "too short for an XEX2 header")                     # a 12-byte file
        self.refused(build_xex(PARTS)[:0x100], "XEX2 header truncated (PE offset 0x1000")  # pe_off past the end
        self.refused(build_xex(PARTS, sec_off=0x1000 - 0x148), "session key truncated")    # +0x150 past pe_off
        self.refused(build_xex(PARTS)[:-0x30], "body truncated", [(BASE + 0xA8, 0x50)])    # block 3 past the body

    def test_xex_option_table_past_header_refused(self):
        # fix round 2 (m2): nopt walks the optional-header table past pe_off inside the file; the struct.error catch
        # answers, by its exact text (the PE-offset refusal shares the prefix)
        data = bytearray(build_xex(PARTS))
        struct.pack_into(">I", data, 0x14, 0x200)  # 0x18 + 8 * 0x200 = 0x1018 > pe_off 0x1000
        path = self.write("r/default.xex", bytes(data))
        with self.assertRaises(ImportRefused) as cm:
            xex.read_ranges(path, [(BASE, 4)])
        self.assertEqual(cm.exception.reason, "XEX2 header truncated")


class AfsTests(TempCase):
    def test_afs_entry_read(self):
        entries = [rng_bytes(80 + i, n) for i, n in enumerate((0x10, 0x900, 0x31, 0x1801, 0x7))]
        path = self.write("chrtwo.afs", build_afs(entries, order=[3, 0, 4, 2, 1]))
        for i in (1, 2, 3):
            self.assertEqual(afs.read_entry(path, i), entries[i])
        with self.assertRaises(ImportRefused) as cm:
            afs.read_entry(path, 5)
        self.assertIn("entry 5", cm.exception.reason)
        bad = self.write("bad.afs", b"AFX" + build_afs(entries, order=[0, 1, 2, 3, 4])[3:])
        with self.assertRaises(ImportRefused) as cm:
            afs.read_entry(bad, 1)
        self.assertIn("not an AFS archive", cm.exception.reason)

    def test_afs_entry_bounds_refused(self):
        # fix round 1 (m2, m5): an entry past the end of the file, and a size other than the caller's, are refused
        # before the entry is read
        entries = [rng_bytes(80 + i, n) for i, n in enumerate((0x10, 0x900, 0x31))]
        whole = build_afs(entries, order=[0, 1, 2])
        short = self.write("short.afs", whole[:-0x800 + 0x10])  # entry 2 (last in the file) loses its tail
        with self.assertRaises(ImportRefused) as cm:
            afs.read_entry(short, 2)
        self.assertIn("entry 2 truncated", cm.exception.reason)
        path = self.write("ok.afs", whole)
        self.assertEqual(afs.read_entry(path, 1, max_size=0x900), entries[1])
        with self.assertRaises(ImportRefused) as cm:
            afs.read_entry(path, 1, max_size=0x8FF)
        self.assertIn("entry 1 is 0x900 bytes, expected 0x8FF", cm.exception.reason)

    def test_afs_entry_table_truncated_refused(self):  # fix round 2 (d3): count larger than the table
        path = self.write("table.afs", b"AFS\0" + struct.pack("<I", 5) + struct.pack("<II", 0x10, 4))
        with self.assertRaises(ImportRefused) as cm:
            afs.read_entry(path, 3)
        self.assertIn("entry table truncated at entry 3", cm.exception.reason)


class TemplateTests(TempCase):
    def make_game(self, pinned=True, with_afs=True, with_xex=True):
        image = template_image()
        xex_bytes = build_xex([(image[:0x1F0], 0x20), (image[0x210:], 0x0)])
        # image above: bytes 0x1F0-0x210 become zeros in the expanded image
        img = image[:0x1F0] + bytes(0x20) + image[0x210:]
        game = os.path.join(self.tmp, "game")
        os.makedirs(game, exist_ok=True)
        if with_xex:
            self.write("game/default.xex", xex_bytes)
        if with_afs:
            self.write("game/chrtwo.afs", build_afs([b"a" * 0x10, b"b" * 0x20, TPR, b"c" * 3], order=[2, 0, 3, 1]))
        pins = {sha256(xex_bytes) if pinned else "0" * 64: {"key": "rev1", "label": "test Rev 1",
                                                            "templates_verified": True}}
        return game, pins, expected_templates(img), sha256(xex_bytes)

    def test_templates_rebase_pointer_words(self):
        game, pins, expected, _ = self.make_game()
        data = os.path.join(self.tmp, "data")
        names = templates.derive_templates(game, data, pins=pins, template_map=template_map(expected))
        self.assertEqual(sorted(names), sorted(NAMES))
        for name in NAMES:
            with open(os.path.join(data, name), "rb") as f:
                self.assertEqual(f.read(), expected[name], name)
        with open(os.path.join(data, "native-82c2b2b0.bin"), "rb") as f:
            got = f.read()
        self.assertEqual(struct.unpack_from(">I", got, 0x08)[0], 0x8200102C)
        self.assertEqual(struct.unpack_from(">I", got, 0x10)[0], 0x82001204)
        self.assertEqual(struct.unpack_from(">I", got, 0x20)[0], 0x82005678)  # not in the list: must not move
        with open(os.path.join(data, "native-82c4d000.bin"), "rb") as f:
            got = f.read()
        self.assertEqual(struct.unpack_from(">I", got, 0x0C)[0], 0x8200D748)
        self.assertEqual(sorted(os.listdir(data)), sorted(NAMES))

    def test_template_hash_mismatch_refuses(self):
        game, pins, expected, _ = self.make_game()
        data = os.path.join(self.tmp, "data")
        with self.assertRaises(ImportRefused) as cm:
            templates.derive_templates(game, data, pins=pins,
                                       template_map=template_map(expected, wrong=("native-82c434b0.bin",)))
        self.assertIn("native-82c434b0.bin", cm.exception.reason)
        self.assertIn("rev1", cm.exception.reason)
        self.assertNotIn("native-82c44a30.bin", cm.exception.reason)
        self.assertFalse(os.path.exists(data))

    def test_templates_unverified_profile_named(self):
        game, pins, expected, sha = self.make_game()
        pins = {sha: {"key": "retail", "label": "DOA4 original", "templates_verified": False}}
        tmap = template_map(expected)
        with self.assertRaises(ImportRefused) as cm:  # retail entries carry no relocations: three files differ
            templates.derive_templates(game, os.path.join(self.tmp, "data"), pins=pins, template_map=tmap)
        self.assertIn("unverified", cm.exception.reason)
        self.assertIn("native-82c2b2b0.bin", cm.exception.reason)

    def test_templates_all_or_nothing(self):
        for case, wrong in (("A", (NAMES[-1],)), ("B", (NAMES[0], NAMES[-1]))):
            with self.subTest(case=case):
                game, pins, expected, _ = self.make_game()
                data = os.path.join(self.tmp, "data" + case)
                os.makedirs(data)
                # bytes the writer would never produce for these names
                self.write("data%s/native-8216f2a4.bin" % case, b"old bytes, not a template")
                self.write("data%s/keep.txt" % case, b"pre-existing")
                before = self.snapshot(data)
                with self.assertRaises(ImportRefused) as cm:
                    templates.derive_templates(game, data, pins=pins, template_map=template_map(expected, wrong))
                for name in wrong:
                    self.assertIn(name, cm.exception.reason)
                self.assertIn("rev1", cm.exception.reason)
                self.assertEqual(self.snapshot(data), before)
                shutil.rmtree(game)

    def test_templates_rename_failure_names_replaced(self):
        # fix round 1 (m1, N8): a directory squatting on the fifth name stops the renames; the refusal names the four
        # files already replaced and no temp file is left
        game, pins, expected, _ = self.make_game()
        data = os.path.join(self.tmp, "data")
        self.write("data/native-82c2b2b0.bin/squat.txt", b"a folder in the way")
        with self.assertRaises(ImportRefused) as cm:
            templates.derive_templates(game, data, pins=pins, template_map=template_map(expected))
        self.assertIn("native-82c2b2b0.bin", str(cm.exception))
        self.assertIn("already replaced: model-template.tpr, native-8216f2a4.bin, native-822a9fbc.bin, "
                      "native-822aab6c.bin (", cm.exception.reason)
        self.assertEqual([n for n in os.listdir(data) if ".tmp" in n], [])

    def test_templates_entry_size_checked_before_read(self):
        # fix round 1 (m5): the tpr's size comes from the map, so a table size other than the map's is refused
        game, pins, expected, _ = self.make_game()
        tmap = template_map(expected)
        tmap["files"][0]["size"] = len(TPR) - 1
        with self.assertRaises(ImportRefused) as cm:
            templates.derive_templates(game, os.path.join(self.tmp, "data"), pins=pins, template_map=tmap)
        self.assertIn("entry 2 is 0x123 bytes, expected 0x122", cm.exception.reason)
        self.assertFalse(os.path.exists(os.path.join(self.tmp, "data")))

    def test_xex_not_pinned_refused(self):
        game, pins, expected, sha = self.make_game(pinned=False)
        with self.assertRaises(ImportRefused) as cm:
            templates.derive_templates(game, os.path.join(self.tmp, "data"), pins=pins,
                                       template_map=template_map(expected))
        self.assertIn(sha, cm.exception.reason)
        self.assertIn("default.xex", str(cm.exception))

    def test_doa4_missing_file_refused(self):
        game, pins, expected, _ = self.make_game(with_xex=False)
        with self.assertRaises(ImportRefused) as cm:
            sources.check_doa4(game, pins=pins)
        self.assertIn("default.xex", str(cm.exception))
        self.assertIn("not found", cm.exception.reason)
        shutil.rmtree(game)
        game, pins, expected, _ = self.make_game(with_afs=False)
        with self.assertRaises(ImportRefused) as cm:
            sources.check_doa4(game, pins=pins)
        self.assertIn("chrtwo.afs", str(cm.exception))
        self.assertIn("not found", cm.exception.reason)


class Doa2uTests(TempCase):
    AFS = ("datadvd.afs", "datahdd.afs", "datahdd2.afs")

    def disc(self, rel, missing=()):
        for name in self.AFS:
            if name not in missing:
                self.write(rel + "/" + name, b"afs")
        return os.path.join(self.tmp, *rel.split("/"))

    def check(self, folder, work):
        return sources.check_doa2u(folder, work, xbe_sha256=XBE_PIN, span_table=sources.make_span_table(PINNED_XBE))

    def same(self, a, b):
        self.assertEqual(os.path.normcase(os.path.abspath(a)), os.path.normcase(os.path.abspath(b)))

    def read(self, path):
        with open(path, "rb") as f:
            return f.read()

    def test_xbe_pin_accepted(self):
        folder = self.disc("g")
        xbe = self.write("g/DOA2.xbe", PINNED_XBE)
        work = os.path.join(self.tmp, "work")
        self.same(self.check(folder, work), xbe)
        self.assertFalse(os.path.exists(work))

    def test_xbe_cert_region_restored(self):
        folder = self.disc("g")
        original = build_xbe(USER_MEDIA, USER_REGION)
        xbe = self.write("g/DOA2.xbe", original)
        work = os.path.join(self.tmp, "work")
        got = self.check(folder, work)
        self.same(got, os.path.join(work, "DOA2.xbe"))
        self.assertEqual(sha256(self.read(got)), XBE_PIN)
        self.assertEqual(self.read(xbe), original)
        self.assertEqual(os.listdir(work), ["DOA2.xbe"])

    def test_xbe_other_media_region_values_accepted(self):
        folder = self.disc("g")
        self.write("g/DOA2.xbe", build_xbe(0x12345678, 0x55))
        work = os.path.join(self.tmp, "work")
        os.makedirs(work)
        self.write("work/DOA2.xbe", b"an older copy")
        got = self.check(folder, work)
        self.same(got, os.path.join(work, "DOA2.xbe"))
        self.assertEqual(sha256(self.read(got)), XBE_PIN)

    def test_xbe_other_field_refused(self):
        folder = self.disc("g")
        self.write("g/DOA2.xbe", build_xbe(USER_MEDIA, USER_REGION, version=2))
        work = os.path.join(self.tmp, "work")
        with self.assertRaises(ImportRefused) as cm:
            self.check(folder, work)
        self.assertIn("version", cm.exception.reason)
        self.assertNotIn("media", cm.exception.reason)
        self.assertNotIn("region", cm.exception.reason)
        self.assertFalse(os.path.exists(work))  # S5: the work_dir this call created is gone too

    # ---- fix round 1 (m1-m4, m6)
    def refused_xbe(self, xbe_bytes, reason, work=None):
        folder = self.disc("f")
        src = self.write("f/DOA2.xbe", xbe_bytes)
        work = work or os.path.join(self.tmp, "work")
        with self.assertRaises(ImportRefused) as cm:
            self.check(folder, work)
        self.assertIn(reason, cm.exception.reason)
        self.assertEqual(self.read(src), xbe_bytes)
        return cm.exception, folder, work

    def test_xbe_refusal_keeps_older_copy(self):  # N5
        work = os.path.join(self.tmp, "work")
        self.write("work/DOA2.xbe", b"an older copy")
        before = self.snapshot(work)
        self.refused_xbe(build_xbe(USER_MEDIA, USER_REGION, version=2), "certificate version", work)
        self.assertEqual(self.snapshot(work), before)

    def test_xbe_outside_named_fields_refused(self):  # S4's text
        _, _, work = self.refused_xbe(build_xbe(gap_flip=True), "differs from the supported DOA2U build outside the "
                                                                 "named fields")
        self.assertFalse(os.path.exists(work))

    def test_xbe_section_header_named_from_player_file(self):  # Q10.9: the table holds 'section <i>' only
        e, _, _ = self.refused_xbe(build_xbe(USER_MEDIA, USER_REGION, section2_flags=1), "in section 2 DOLBY")
        self.assertTrue(e.reason.endswith("section 2 DOLBY"))

    def test_xbe_unreadable_refused(self):
        _, _, work = self.refused_xbe(PINNED_XBE[:0x200], "not a readable XBE")
        self.assertFalse(os.path.exists(work))

    def test_xbe_cert_outside_file_refused(self):
        _, _, work = self.refused_xbe(build_xbe(USER_MEDIA, USER_REGION, cert_addr=XBE_BASE + 0x3000),
                                      "certificate at 0x3000 lies outside the file")
        self.assertFalse(os.path.exists(work))

    def test_xbe_work_dir_is_search_folder_refused(self):  # m4 (Q10.8)
        folder = self.disc("root/g")
        user = build_xbe(USER_MEDIA, USER_REGION)
        src = self.write("root/g/DOA2.xbe", user)
        for work in (folder, os.path.join(folder, "."), os.path.join(self.tmp, "root"), self.tmp, folder.upper()):
            with self.subTest(work=work):
                with self.assertRaises(ImportRefused) as cm:
                    self.check(folder, work)
                self.assertIn("is a folder the DOA2U executable is searched in", cm.exception.reason)
                self.assertEqual(self.read(src), user)
                self.assertEqual(sorted(os.listdir(folder)), ["DOA2.xbe", "datadvd.afs", "datahdd.afs",
                                                              "datahdd2.afs"])

    @unittest.skipUnless(os.name == "nt", "a Windows directory junction")
    def test_xbe_work_dir_junction_to_search_folder_refused(self):  # m4: the guard resolves links (realpath)
        import _winapi
        folder = self.disc("root/g")
        user = build_xbe(USER_MEDIA, USER_REGION)
        src = self.write("root/g/DOA2.xbe", user)
        link = os.path.join(self.tmp, "link")
        _winapi.CreateJunction(folder, link)
        self.addCleanup(os.rmdir, link)  # removes the junction only (runs before the folder's rmtree)
        with self.assertRaises(ImportRefused) as cm:
            self.check(folder, link)
        self.assertIn("is a folder the DOA2U executable is searched in", cm.exception.reason)
        self.assertEqual(self.read(src), user)

    def test_xbe_write_failure_after_work_dir_created(self):  # fix round 2 (d1): injected rename failure
        work = os.path.join(self.tmp, "work")
        with mock.patch("os.replace", side_effect=OSError("injected replace failure")):
            e, _, _ = self.refused_xbe(build_xbe(USER_MEDIA, USER_REGION), "could not write the restored copy", work)
        self.assertIn("injected replace failure", e.reason)
        self.assertIn("DOA2.xbe", e.path)
        self.assertFalse(os.path.exists(work))

    def test_xbe_double_fault_still_refused(self):  # fix round 2 (d2): the write fails AND the temp cannot be removed
        work = os.path.join(self.tmp, "work")
        with mock.patch("os.replace", side_effect=OSError("injected replace failure")), \
                mock.patch("os.remove", side_effect=PermissionError("injected remove failure")):
            e, _, _ = self.refused_xbe(build_xbe(USER_MEDIA, USER_REGION), "could not write the restored copy", work)
        self.assertIn("injected replace failure", e.reason)
        self.assertIn("injected remove failure", e.reason)

    def test_xbe_copy_write_failure_refused(self):  # m3: OSError around the copy write
        work = os.path.join(self.tmp, "work")
        self.write("work/DOA2.xbe/squat.txt", b"a folder in the way")
        self.refused_xbe(build_xbe(USER_MEDIA, USER_REGION), "could not write the restored copy", work)
        self.assertEqual(os.listdir(work), ["DOA2.xbe"])
        self.assertEqual(os.listdir(os.path.join(work, "DOA2.xbe")), ["squat.txt"])

    def test_xbe_section_digest_bad_refused(self):
        folder = self.disc("g")
        self.write("g/DOA2.xbe", build_xbe(USER_MEDIA, USER_REGION, corrupt_section=1))
        work = os.path.join(self.tmp, "work")
        os.makedirs(work)
        self.write("work/DOA2.xbe", b"an older copy")
        before = self.snapshot(work)
        with self.assertRaises(ImportRefused) as cm:
            self.check(folder, work)
        self.assertIn("section 1 .data", cm.exception.reason)
        self.assertEqual(self.snapshot(work), before)

    def test_xbe_found_in_parent_doa2_first(self):
        folder = self.disc("root/sub")
        xbe = self.write("root/DOA2.xbe", PINNED_XBE)
        self.write("root/default.xbe", build_xbe(USER_MEDIA, USER_REGION, version=9))
        self.same(self.check(folder, os.path.join(self.tmp, "work")), xbe)

    def test_xbe_folder_before_parent(self):
        folder = self.disc("root/sub")
        xbe = self.write("root/sub/default.xbe", PINNED_XBE)
        self.write("root/DOA2.xbe", build_xbe(USER_MEDIA, USER_REGION, version=9))
        self.same(self.check(folder, os.path.join(self.tmp, "work")), xbe)

    def test_xbe_none_found_refused(self):
        folder = self.disc("a/b/c")
        with self.assertRaises(ImportRefused) as cm:
            self.check(folder, os.path.join(self.tmp, "work"))
        self.assertIn("DOA2.xbe (or default.xbe)", cm.exception.reason)

    def test_doa2u_disc_root_accepted(self):
        self.disc("root/DOA2")
        xbe = self.write("root/DOA2.xbe", PINNED_XBE)
        self.same(self.check(os.path.join(self.tmp, "root"), os.path.join(self.tmp, "work")), xbe)

    def test_doa2u_missing_afs_refused(self):
        for i, name in enumerate(self.AFS):
            with self.subTest(name=name):
                folder = self.disc("m%d" % i, missing=(name,))
                self.write("m%d/DOA2.xbe" % i, PINNED_XBE)
                with self.assertRaises(ImportRefused) as cm:
                    self.check(folder, os.path.join(self.tmp, "work"))
                self.assertIn(name, str(cm.exception))
                self.assertIn("not found", cm.exception.reason)


class StdlibOnlyTest(unittest.TestCase):
    def test_importer_stdlib_only(self):
        files = sorted(f for f in os.listdir(PACKAGE_DIR) if f.endswith(".py"))
        self.assertIn("__init__.py", files)
        self.assertGreaterEqual(len(files), 6)
        for name in files:
            with open(os.path.join(PACKAGE_DIR, name), encoding="utf-8") as f:
                tree = ast.parse(f.read(), name)
            for node in ast.walk(tree):
                if isinstance(node, ast.Import):
                    mods = [a.name.split(".")[0] for a in node.names]
                elif isinstance(node, ast.ImportFrom):
                    if node.level:
                        continue  # the package itself
                    mods = [node.module.split(".")[0]]
                else:
                    continue
                for mod in mods:
                    self.assertIn(mod, sys.stdlib_module_names, "%s imports %s" % (name, mod))


if __name__ == "__main__":
    unittest.main(verbosity=2)
