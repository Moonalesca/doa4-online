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
import contextlib
import hashlib
import importlib.machinery
import io
import json
import os
import random
import re
import shutil
import struct
import sys
import tempfile
import time
import types
import unittest
from unittest import mock

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
if ROOT not in sys.path:
    sys.path.insert(0, ROOT)

from tools.doa2u_importer import ImportRefused, aes128, afs, census, heads, sources, templates, xex  # noqa: E402
from tools.doa2u_importer import pivot_worker, split  # noqa: E402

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

    def test_templates_stale_temp_removed(self):
        # OP-SDD39 (final review B m4): a run killed in the templates phase leaves <name>.tmp<its pid> (game-derived);
        # the next run removes every <template name>.tmp* sibling before it writes, whatever pid made it. Other files,
        # temp or not, are not its to remove.
        game, pins, expected, _ = self.make_game()
        data = os.path.join(self.tmp, "data")
        stale = ["model-template.tpr.tmp%d" % (os.getpid() + 1), "native-82c2b2b0.bin.tmp7", "native-82c4d000.bin.tmp"]
        kept = ["rig.json.tmp5", "model-template.tpr.bak", "notes.txt"]
        for name in stale + kept:
            self.write("data/" + name, b"left by an earlier run")
        names = templates.derive_templates(game, data, pins=pins, template_map=template_map(expected))
        self.assertEqual(sorted(names), sorted(NAMES))
        self.assertEqual(sorted(os.listdir(data)), sorted(NAMES + kept))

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


# ------------------------------------------------------------------------------------------- conversion driver (Task 11)
FAKE_WORKER = os.path.join(ROOT, "tests", "tools", "fake_doa2u_worker.py")
EIN05_SKIP = "ein05: skipped (known editor failure)"
SAME, DIFFERS, NO_COPY = "same as the known copy", "differs from the known copy", "no known copy: comparison not made"


def _load_fake():
    import importlib.util
    spec = importlib.util.spec_from_file_location("fake_doa2u_worker", FAKE_WORKER)
    module = importlib.util.module_from_spec(spec)
    keep, sys.dont_write_bytecode = sys.dont_write_bytecode, True  # no __pycache__ left in tests/tools
    try:
        spec.loader.exec_module(module)
    finally:
        sys.dont_write_bytecode = keep
    return module


fake = _load_fake()


def recipe(asset, character, target, menu_costume=1, menu_variant=None, internal=0, twist=(5, 4), frame=None):
    """A synthetic recipe record shaped like data/doa2u-recipes.json (keys from the Step 0 census)."""
    source = dict(asset=asset, character=character, internal_index=internal, menu_costume=menu_costume,
                  xpr_sha256="0" * 64, cat_sha256="1" * 64)
    if menu_variant is not None:
        source["menu_variant"] = menu_variant
    spec = dict(source=source, target=dict(asset=target, character=character), target_twist_bytes=list(twist),
                seams=False, visual_description="synthetic %s" % asset, diffuse_scale=0.5)
    if frame is not None:
        spec["upper_arm_frame"] = frame
    return spec


class ConvertTests(TempCase):
    """The conversion driver over the fake worker; no test starts the editor."""

    def setUp(self):
        super().setUp()
        import importlib
        self.cv = importlib.import_module("tools.doa2u_importer.convert")
        t = self.tmp
        self.engine = os.path.join(t, "editor")
        self.exe = self.write("editor/DOA4CharacterEditor.exe", b"exe")
        self.python = self.write("editor/_internal/python/python.exe", b"python")
        self.worker_py = self.write("editor/_internal/worker.py", b"worker")
        self.game = os.path.join(t, "game")
        xex_bytes = b"synthetic default.xex"
        self.write("game/default.xex", xex_bytes)
        self.write("game/chrtwo.afs", b"afs")
        self.pins = {sha256(xex_bytes): dict(key="retail", label="DOA4 original", templates_verified=False)}
        self.doa2u = os.path.join(t, "doa2u")
        for name in ("datadvd.afs", "datahdd.afs", "datahdd2.afs"):
            self.write("doa2u/DOA2/" + name, b"afs")
        self.write("doa2u/DOA2/DOA2.xbe", b"unrestored xbe")
        self.xbe = self.write("xbe/DOA2.xbe", b"restored xbe")
        self.cache = os.path.join(t, "cache")
        self.records = os.path.join(t, "records")
        os.makedirs(self.records)
        self.plan_path = os.path.join(t, "plan.json")
        self.env = dict(os.environ, FAKE_D2U_RECORD=self.records, FAKE_D2U_PLAN=self.plan_path)
        self.calls = []

    def fake_command(self, python, worker_py):
        self.calls.append((python, worker_py))
        return [sys.executable, "-B", FAKE_WORKER]

    def run_convert(self, recipes, plan=None, expected=None, **kw):
        with open(self.plan_path, "w", encoding="utf-8") as f:
            json.dump(plan or {}, f)
        args = dict(engine_dir=self.engine, cache_dir=self.cache, game_dir=self.game, doa2u_dir=self.doa2u,
                    source_executable=self.xbe, worker_command=self.fake_command, expected=expected, env=self.env,
                    doa4_pins=self.pins, timeout=60)
        args.update(kw)
        return self.cv.convert(recipes, **args)

    def recs(self, asset=None):
        out = []
        for name in sorted(os.listdir(self.records)):
            if name.endswith(".json"):
                with open(os.path.join(self.records, name), encoding="utf-8") as f:
                    r = json.load(f)
                if asset is None or r["asset"] == asset:
                    out.append(r)
        return sorted(out, key=lambda r: (r["asset"], r["attempt"]))

    def entry(self, report, asset):
        found = [e for e in report["recipes"] if e["asset"] == asset]
        self.assertEqual(len(found), 1, asset)
        return found[0]

    def expected_list(self, asset, target, wrong=(), extra=None, drop=(), route="editor"):
        """A format 2 expected-hash list (Task 13b Q13b.7) holding one (asset, route) list. Every run_convert caller
        passes only worker_command, so every job's route is "editor" (fix round 1 of Task 11b, review I1)."""
        listed = {"runtime/" + n: sha256(fake.content(asset, n)) for n in fake.runtime_names(target) if n not in drop}
        for rel in wrong:
            listed[rel] = "f" * 64
        listed.update(extra or {})
        path = os.path.join(self.tmp, "expected.json")
        with open(path, "w", encoding="utf-8") as f:
            json.dump({"format": 2, "outputs": {asset: {route: listed}}}, f)
        return path

    def fail_reason(self, run):
        folder = run["folder"]
        tail = "\n".join("fake step line %d" % i for i in range(6, 21))
        return "worker exit code 1; last lines of %s:\n%s\n(step logs: %s)" % (
            os.path.join(folder, "import.log"), tail, os.path.join(folder, "build", "logs"))

    # --- the plan's four
    def test_retry_once_then_report(self):
        rep = self.run_convert([recipe("kas04", 5, "kas01"), recipe("gen03", 6, "gen00")],
                               plan={"kas04": ["fail", "fail"]})
        e = self.entry(rep, "kas04")
        self.assertEqual((e["status"], e["attempts"]), ("failed", 2))
        self.assertEqual(len(e["runs"]), 2)
        self.assertNotEqual(e["runs"][0]["folder"], e["runs"][1]["folder"])
        want = "failed twice: attempt 1: %s; attempt 2: %s" % (self.fail_reason(e["runs"][0]),
                                                                 self.fail_reason(e["runs"][1]))
        self.assertEqual(e["reason"], want)
        self.assertEqual([r["exit_code"] for r in e["runs"]], [1, 1])
        self.assertIn(dict(asset="kas04", reason=want), rep["failures"])
        g = self.entry(rep, "gen03")
        self.assertEqual((g["status"], g["attempts"]), ("ok", 1))
        self.assertEqual(len(self.recs("kas04")), 2)

    def test_hash_mismatch_reported_not_dropped(self):
        exp = self.expected_list("kas04", "kas01", wrong=("runtime/kas01.tpr",))
        rep = self.run_convert([recipe("kas04", 5, "kas01")], expected=exp)
        e = self.entry(rep, "kas04")
        self.assertEqual((e["status"], e["attempts"]), ("ok-differs", 2))
        self.assertEqual(e["comparison"], dict(result=DIFFERS, differing=["runtime/kas01.tpr"], ignored=[]))
        last = e["runs"][1]["folder"]
        self.assertEqual(e["build"], os.path.join(last, "build"))
        names = ["runtime/" + n for n in fake.runtime_names("kas01")]
        self.assertEqual(sorted(e["outputs"]), sorted(names))
        for rel, path in e["outputs"].items():
            self.assertEqual(path, os.path.join(last, "build", *rel.split("/")))
            with open(path, "rb") as f:
                self.assertEqual(f.read(), fake.content("kas04", rel.split("/")[1]))
        self.assertEqual(rep["totals"]["costumes"], 1)
        self.assertEqual(rep["totals"]["ok_differs"], 1)

    def test_hel09_tin11_included(self):
        data = os.path.join(self.tmp, "data")
        recs = [recipe("hel05", 7, "hel03", menu_costume=3, internal=5, twist=(3, 3)),
                recipe("hel01", 7, "hel06", menu_costume=1, menu_variant=2, internal=1, twist=(4, 4)),
                recipe("hel00", 7, "hel06", menu_costume=1, internal=0, twist=(5, 4)),
                recipe("tin00", 1, "tin00", menu_costume=1, internal=0, twist=(6, 2))]
        dvd, hdd = "original/DOA2/datadvd.afs", "original/DOA2/datahdd.afs"
        inv = [dict(archive=dvd, index=176, name="hel09.xpr", size=1), dict(archive=dvd, index=177, name="hel09.cat", size=1),
               dict(archive=hdd, index=10, name="helA0.xpr", size=1), dict(archive=hdd, index=11, name="helA0.cat", size=1),
               dict(archive=dvd, index=1, name="hel00.xpr", size=1), dict(archive=dvd, index=2, name="hel00.cat", size=1),
               dict(archive=dvd, index=3, name="helB0.xpr", size=1),
               dict(archive="original/DOA2/other.afs", index=4, name="helC0.xpr", size=1),
               dict(archive="original/DOA2/other.afs", index=5, name="helC0.cat", size=1),
               dict(archive=dvd, index=174, name="tin11.xpr", size=1), dict(archive=dvd, index=175, name="tin11.cat", size=1),
               dict(archive=dvd, index=9, name="zacA0.xpr", size=1), dict(archive=dvd, index=8, name="zacA0.cat", size=1)]
        self.write("data/doa2u-recipes.json", json.dumps(recs).encode("utf-8"))
        self.write("data/source-inventory.json", json.dumps(inv).encode("utf-8"))
        got, left = self.cv.build_recipes(data)
        self.assertEqual(got[:4], recs)
        want_hel = json.loads(json.dumps(recs[2]))
        want_hel["source"] = dict(asset="hel09", character=7, internal_index=None,
                                  archive_entries=[dict(archive=0, entry=176), dict(archive=0, entry=177)])
        want_hel["visual_description"] = "hel09 from datadvd; not in the enabled costume menu."
        want_tin = json.loads(json.dumps(recs[3]))
        want_tin["source"] = dict(asset="tin11", character=1, internal_index=None,
                                  archive_entries=[dict(archive=0, entry=174), dict(archive=0, entry=175)])
        want_tin["visual_description"] = "tin11 from datadvd; not in the enabled costume menu."
        self.assertEqual(got[4:], [want_tin, want_hel])
        self.assertEqual(left, [dict(asset="helA0", character=7, archive="datahdd",
                                     reason="left out (not a costume, P2.4 c)")])
        rep = self.run_convert(got, left_out=left)
        self.assertEqual([(e["asset"], e["status"]) for e in rep["recipes"]],
                         [(a, "ok") for a in ("hel05", "hel01", "hel00", "tin00", "tin11", "hel09")])
        self.assertEqual(self.recs("hel09")[0]["recipe"]["target"], dict(asset="hel06", character=7))
        self.assertEqual(rep["left_out"], left)

    def test_ein05_skipped_named(self):
        rep = self.run_convert([recipe("ein05", 3, "ein00"), recipe("kas04", 5, "kas01")],
                               plan={"ein05": ["fail"]})
        e = self.entry(rep, "ein05")
        self.assertEqual((e["status"], e["attempts"], e["reason"]), ("skipped", 1, EIN05_SKIP))
        self.assertEqual(rep["skips"], [dict(asset="ein05", reason=EIN05_SKIP)])
        self.assertEqual(rep["failures"], [])
        shutil.rmtree(self.records)
        os.makedirs(self.records)
        rep = self.run_convert([recipe("ein05", 3, "ein00")], cache_dir=os.path.join(self.tmp, "cache_b"))
        e = self.entry(rep, "ein05")
        self.assertEqual((e["status"], e["attempts"], e["reason"]), ("ok", 1, None))
        self.assertEqual(e["note"], "ein05: converted (the known editor failure did not occur)")
        self.assertEqual(rep["skips"], [])

    # --- the brief's additions
    def test_retry_succeeds_second_attempt(self):
        rep = self.run_convert([recipe("kas04", 5, "kas01")], plan={"kas04": ["fail", "ok"]})
        e = self.entry(rep, "kas04")
        self.assertEqual((e["status"], e["attempts"], e["reason"]), ("ok", 2, None))
        self.assertEqual(e["runs"][0]["reason"], self.fail_reason(e["runs"][0]))
        self.assertIsNone(e["runs"][1]["reason"])
        self.assertEqual(e["build"], os.path.join(e["runs"][1]["folder"], "build"))

    def test_no_known_copy_said(self):
        none = dict(result=NO_COPY, differing=[], ignored=[])
        for i, exp in enumerate((None, os.path.join(self.tmp, "absent.json"),
                                 self.expected_list("gen03", "gen00"))):
            rep = self.run_convert([recipe("kas04", 5, "kas01")], expected=exp,
                                   cache_dir=os.path.join(self.tmp, "c%d" % i))
            e = self.entry(rep, "kas04")
            self.assertEqual((e["status"], e["attempts"], e["comparison"]), ("ok", 1, none), exp)

    def test_hash_compare_ignores_package_json(self):
        exp = self.expected_list("kas04", "kas01", extra={"runtime/package.json": "e" * 64, "build.json": "d" * 64})
        rep = self.run_convert([recipe("kas04", 5, "kas01")], expected=exp)
        e = self.entry(rep, "kas04")
        self.assertEqual((e["status"], e["attempts"]), ("ok", 1))
        self.assertEqual(e["comparison"], dict(result=SAME, differing=[], ignored=["build.json", "runtime/package.json"]))

    def test_hash_compare_extra_bin_differs(self):
        exp = self.expected_list("kas04", "kas01")
        rep = self.run_convert([recipe("kas04", 5, "kas01")], expected=exp, plan={"kas04": ["extra", "extra"]})
        e = self.entry(rep, "kas04")
        self.assertEqual((e["status"], e["attempts"]), ("ok-differs", 2))
        self.assertEqual(e["comparison"]["differing"], ["runtime/doa2u-extra.bin"])
        exp = self.expected_list("kas04", "kas01", extra={"runtime/doa2u-grids.bin": "c" * 64})
        rep = self.run_convert([recipe("kas04", 5, "kas01")], expected=exp, cache_dir=os.path.join(self.tmp, "c2"))
        e = self.entry(rep, "kas04")
        self.assertEqual(e["status"], "ok-differs")
        self.assertEqual(e["comparison"]["differing"], ["runtime/doa2u-grids.bin"])
        exp = self.expected_list("kas04", "kas01", drop=("doa2u-chains.bin",))
        rep = self.run_convert([recipe("kas04", 5, "kas01")], expected=exp, cache_dir=os.path.join(self.tmp, "c3"))
        self.assertEqual(self.entry(rep, "kas04")["comparison"]["differing"], ["runtime/doa2u-chains.bin"])

    def test_fail_then_differs_reconverted(self):
        exp = self.expected_list("kas04", "kas01")
        rep = self.run_convert([recipe("kas04", 5, "kas01")], expected=exp,
                               plan={"kas04": ["fail", "differ", "differ", "ok"]})
        e = self.entry(rep, "kas04")
        self.assertEqual((e["status"], e["attempts"]), ("ok-differs", 3))
        self.assertEqual(e["build"], os.path.join(e["runs"][2]["folder"], "build"))
        self.assertEqual(len(self.recs("kas04")), 3)
        with open(e["outputs"]["runtime/kas01.tpr"], "rb") as f:
            self.assertEqual(f.read(), fake.content("kas04", "kas01.tpr", "differ3"))

    def test_differs_then_matches(self):
        exp = self.expected_list("kas04", "kas01")
        rep = self.run_convert([recipe("kas04", 5, "kas01")], expected=exp, plan={"kas04": ["differ", "ok"]})
        e = self.entry(rep, "kas04")
        self.assertEqual((e["status"], e["attempts"]), ("ok", 2))
        self.assertEqual(e["comparison"]["result"], SAME)
        self.assertEqual(e["runs"][0]["comparison"]["differing"], ["runtime/kas01.tpr"])
        self.assertEqual(e["build"], os.path.join(e["runs"][1]["folder"], "build"))

    def test_env_and_command_line(self):
        self.env["PYTHONPATH"] = os.path.join(self.tmp, "nopath")
        self.env["PythonHome"] = os.path.join(self.tmp, "nohome")
        self.env["pythonutf8"] = "0"
        self.env["TEMP"] = self.env["TMP"] = os.path.join(self.tmp, "privtemp")
        rep = self.run_convert([recipe("kas04", 5, "kas01")])
        e = self.entry(rep, "kas04")
        self.assertEqual(e["status"], "ok", e.get("reason"))
        internal = os.path.join(self.engine, "_internal")
        self.assertEqual(self.calls, [(self.python, self.worker_py)])
        editor_py = os.path.join(ROOT, "tools", "doa2u_importer", "editor_worker.py")
        self.assertEqual(self.cv.default_worker_command(self.python, self.worker_py),
                         [self.python, "-X", "utf8", "-E", "-s", "-B", editor_py])
        (r,) = self.recs("kas04")
        folder = e["runs"][0]["folder"]
        self.assertEqual(r["argv"], [FAKE_WORKER, "--build", os.path.join(folder, "recipe-input.json"),
                                     "--output", os.path.join(folder, "build")])
        self.assertEqual(os.path.normcase(r["cwd"]), os.path.normcase(internal))
        self.assertEqual(r["env"], dict(DOA4_EDITOR_EXE=self.exe, DOA4_EDITOR_CACHE=os.path.abspath(self.cache),
                                        PYTHONNOUSERSITE="1", PYTHONUTF8="1", PYTHONPATH=None, PYTHONHOME=None,
                                        DOA4_EDITOR_AFS_OWNER=None, TEMP=self.env["TEMP"], TMP=self.env["TMP"]))
        self.assertEqual((r["flags"]["utf8_mode"], r["flags"]["no_user_site"], r["flags"]["isolated"]), (1, 1, 0))

    def test_recipe_input_keys(self):
        rec = recipe("kas04", 5, "kas01", frame="raw")
        before = json.loads(json.dumps(rec))
        rep = self.run_convert([rec])
        e = self.entry(rep, "kas04")
        self.assertEqual(rec, before)
        (r,) = self.recs("kas04")
        want = dict(before, source_directory=os.path.join(self.doa2u, "DOA2"), upper_arm_frame="whole_arm")
        want["game_directory"] = os.path.abspath(self.game)
        want["source_executable"] = os.path.abspath(self.xbe)
        self.assertEqual(r["recipe"], want)
        self.assertNotEqual(want["source_executable"], sources.find_xbe(os.path.join(self.doa2u, "DOA2")))
        # the bytes build_import writes: Path.write_text(json.dumps(spec, indent=2), encoding='utf-8') (assets.py:113)
        import pathlib
        ref = pathlib.Path(self.tmp, "ref-recipe-input.json")
        ref.write_text(json.dumps(want, indent=2), encoding="utf-8")
        with open(os.path.join(e["runs"][0]["folder"], "recipe-input.json"), "rb") as f:
            self.assertEqual(f.read(), ref.read_bytes())

    def test_output_under_cache(self):
        cache = os.path.abspath(self.cache)
        with self.assertRaises(ImportRefused) as cm:
            self.run_convert([recipe("kas04", 5, "kas01"), recipe("../cache2/x", 5, "kas01")])
        self.assertEqual(cm.exception.reason, "is not inside the cache folder " + cache)
        self.assertTrue(os.path.abspath(cm.exception.path).startswith(os.path.join(self.tmp, "cache2", "x-1-")))
        with self.assertRaises(ImportRefused) as cm:
            self.run_convert([recipe("../x", 5, "kas01")])
        self.assertEqual(cm.exception.reason, "is not inside the cache folder " + cache)
        with mock.patch.object(self.cv, "_attempt_dir", lambda c, a, n: c):
            with self.assertRaises(ImportRefused) as cm:
                self.run_convert([recipe("kas04", 5, "kas01")])
        self.assertEqual((cm.exception.path, cm.exception.reason), (cache, "is the cache folder itself"))
        taken = os.path.join(cache, "taken")
        os.makedirs(taken)
        with mock.patch.object(self.cv, "_attempt_dir", lambda c, a, n: taken):
            with self.assertRaises(ImportRefused) as cm:
                self.run_convert([recipe("kas04", 5, "kas01")])
        self.assertEqual((cm.exception.path, cm.exception.reason),
                         (taken, "already exists (each attempt needs a fresh folder)"))
        self.assertEqual(self.recs(), [])
        self.assertEqual(os.listdir(taken), [])

    def test_ein05_not_retried(self):
        rep = self.run_convert([recipe("ein05", 3, "ein00")], plan={"ein05": ["fail", "fail", "fail"]})
        e = self.entry(rep, "ein05")
        self.assertEqual((e["status"], e["attempts"], e["reason"]), ("skipped", 1, EIN05_SKIP))
        self.assertEqual(len(self.recs("ein05")), 1)
        exp = self.expected_list("ein05", "ein00", wrong=("runtime/ein00.cat",))
        rep = self.run_convert([recipe("ein05", 3, "ein00")], expected=exp, cache_dir=os.path.join(self.tmp, "c2"))
        e = self.entry(rep, "ein05")
        self.assertEqual((e["status"], e["attempts"]), ("ok-differs", 1))
        self.assertEqual(len(self.recs("ein05")), 2)

    def test_worker_crash_is_failure_not_exception(self):
        rep = self.run_convert([recipe("kas04", 5, "kas01")], plan={"kas04": ["crash", "crash"]})
        e = self.entry(rep, "kas04")
        self.assertEqual((e["status"], e["attempts"]), ("failed", 2))
        self.assertEqual([r["exit_code"] for r in e["runs"]], [0xC0000005, 0xC0000005])
        self.assertTrue(e["reason"].startswith("failed twice: attempt 1: worker exit code 3221225477; "), e["reason"])
        missing = os.path.join(self.tmp, "no such program.exe")
        rep = self.run_convert([recipe("gen03", 6, "gen00")], worker_command=lambda p, w: [missing],
                               cache_dir=os.path.join(self.tmp, "c2"))
        e = self.entry(rep, "gen03")
        self.assertEqual((e["status"], e["attempts"]), ("failed", 2))
        self.assertTrue(e["runs"][0]["reason"].startswith("could not start the worker ("), e["runs"][0]["reason"])
        self.assertIsNone(e["runs"][0]["exit_code"])

    def test_eye_modes(self):
        """Task 12b Q12b.8 / S2: the pivot route for the 17 characters of plan :46 only (5 Kasumi zero, 8 Leon and 6 Gen
        Fu shifted, 13 = 0.9 mm counted zero), the Task 11 command for every other; Q12b.7: no eyes file for a
        zero-delta character even when pivot rows are at hand."""
        self.assertEqual(split.PIVOT_CHARACTERS, (0, 2, 3, 4, 6, 8, 9, 10, 11, 14, 15, 16, 18, 19, 20, 22, 24))
        self.assertEqual([self.cv.route_for(c) for c in (5, 8, 6, 13, 12)],
                         ["editor", "pivot", "pivot", "editor", "editor"])
        self.assertEqual(self.cv.route_for(5, "pivot"), "pivot")    # a control forces a route for one call
        with self.assertRaisesRegex(ImportRefused, "is not 'editor' or 'pivot'"):
            self.cv.route_for(5, "still")
        editor_py = os.path.join(ROOT, "tools", "doa2u_importer", "editor_worker.py")
        self.assertEqual(self.cv.default_worker_command(self.python, self.worker_py),
                         [self.python, "-X", "utf8", "-E", "-s", "-B", editor_py])
        pivot_py = os.path.join(ROOT, "tools", "doa2u_importer", "pivot_worker.py")
        self.assertEqual(self.cv.default_pivot_command(self.python, self.worker_py),
                         [self.python, "-X", "utf8", "-E", "-s", "-B", pivot_py])

        def pivot_fake(python, worker_py):
            self.calls.append(("pivot", python, worker_py))
            return [sys.executable, "-B", "-X", "d2u_route=pivot", FAKE_WORKER]   # marker read back from orig_argv

        rep = self.run_convert([recipe("kas04", 5, "kas01"), recipe("leo03", 8, "leo00"), recipe("hit00", 13, "hit00"),
                                recipe("gen04", 6, "gen00")], pivot_command=pivot_fake)
        routes = {e["asset"]: e["route"] for e in rep["recipes"]}
        self.assertEqual(routes, {"kas04": "editor", "leo03": "pivot", "hit00": "editor", "gen04": "pivot"})
        ran = {r["asset"]: "d2u_route=pivot" in (r["orig_argv"] or []) for r in self.recs()}
        self.assertEqual(ran, {"kas04": False, "leo03": True, "hit00": False, "gen04": True})
        self.assertEqual([r["argv"][1:2] for r in self.recs("kas04")], [["--build"]])   # the Task 11 argv shape
        # route forced for a whole call (the controls: kas04 in the pivot route, gen04 in the editor route)
        rep = self.run_convert([recipe("kas04", 5, "kas01")], pivot_command=pivot_fake, route="pivot",
                               cache_dir=os.path.join(self.tmp, "c_pivot"))
        self.assertEqual(self.entry(rep, "kas04")["route"], "pivot")
        # plan side: Kasumi (zero delta) gets no eyes even with pivot rows given; Leon's bodies do
        w = PlanWorld(self.tmp, 5)
        w.standard()
        plan, blobs = w.plan(pivots=((0.03, 0.11, 0.07), (-0.03, 0.11, 0.07)))
        self.assertTrue(plan["outfits"])
        self.assertEqual([b["eyes"] for o in plan["outfits"] for b in o["bodies"]],
                         [None] * sum(len(o["bodies"]) for o in plan["outfits"]))
        self.assertFalse([p for p in plan["packages"] if "eyes" in p["roles"]])
        self.assertFalse([n for n in blobs if "eye" in os.path.basename(n)])
        lw = PlanWorld(os.path.join(self.tmp, "leon"), 8)
        lw.leon()
        plan, blobs = lw.plan(pivots=LEON_PIVOTS)
        eyes = {b["eyes"] for o in plan["outfits"] for b in o["bodies"]}
        self.assertEqual(len(eyes), 1)
        self.assertEqual(blobs[eyes.pop()], split.eyes_file(8, *LEON_PIVOTS))

    def test_default_routes_and_true_route_labels(self):
        """Fix round 1 (review I1): with neither command given, the production defaults route by character; the
        report's route is the route of the command that ran, so a worker_command alone is the editor route."""
        def marker(name):
            return lambda python, worker_py: [sys.executable, "-B", "-X", "d2u_route=" + name, FAKE_WORKER]
        recs = [recipe("kas04", 5, "kas01"), recipe("leo03", 8, "leo00"), recipe("hit00", 13, "hit00"),
                recipe("gen04", 6, "gen00")]
        with open(self.plan_path, "w", encoding="utf-8") as f:
            json.dump({}, f)
        args = dict(engine_dir=self.engine, game_dir=self.game, doa2u_dir=self.doa2u, source_executable=self.xbe,
                    env=self.env, doa4_pins=self.pins, timeout=60)
        with mock.patch.object(self.cv, "default_worker_command", marker("editor")), \
                mock.patch.object(self.cv, "default_pivot_command", marker("pivot")):
            rep = self.cv.convert(recs, cache_dir=self.cache, **args)       # neither command passed
        ran = {r["asset"]: [a for a in r["orig_argv"] if a.startswith("d2u_route=")] for r in self.recs()}
        self.assertEqual(ran, {"kas04": ["d2u_route=editor"], "leo03": ["d2u_route=pivot"],
                               "hit00": ["d2u_route=editor"], "gen04": ["d2u_route=pivot"]})
        self.assertEqual({e["asset"]: e["route"] for e in rep["recipes"]},
                         {"kas04": "editor", "leo03": "pivot", "hit00": "editor", "gen04": "pivot"})
        # a caller's worker_command alone: every job ran it, so every label is "editor" (never "pivot")
        rep = self.run_convert([recipe("leo03", 8, "leo00")], cache_dir=os.path.join(self.tmp, "c_wc"))
        self.assertEqual(self.entry(rep, "leo03")["route"], "editor")
        with self.assertRaisesRegex(ImportRefused, "needs pivot_command when worker_command is given"):
            self.run_convert([recipe("leo03", 8, "leo00")], cache_dir=os.path.join(self.tmp, "c_wc2"), route="pivot")

    def test_listed_job_command(self):
        """Fix 2b P6: with alternate_command given, a listed editor job runs alternate_command(python, worker_py,
        "editor"), a listed pivot job (..., "pivot"); both keep route editor / pivot; unlisted jobs run their route's
        command. With no command given (production), a listed job runs default_alternate_command = [python, -B,
        ALT_WORKER, --alt-base, <route>]. A caller's worker_command without alternate_command keeps its own command for a
        listed job (a fake has no alternate mode)."""
        def marker(name):
            return lambda python, worker_py: [sys.executable, "-B", "-X", "d2u_route=" + name, FAKE_WORKER]
        bases = []

        def alt(python, worker_py, base):
            bases.append((os.path.normcase(python), os.path.normcase(worker_py), base))
            return [sys.executable, "-B", "-X", "d2u_alt=" + base, FAKE_WORKER]

        def ran():
            return {r["asset"]: [a for a in r["orig_argv"] if a.startswith("d2u_")] for r in self.recs()}
        recs = [recipe("kas04", 5, "kas01"), recipe("leo03", 8, "leo00"), recipe("gen04", 6, "gen00"),
                recipe("hit00", 13, "hit00")]
        listed = frozenset({"kas04", "leo03"})
        want_routes = {"kas04": "editor", "leo03": "pivot", "gen04": "pivot", "hit00": "editor"}
        rep = self.run_convert(recs, worker_command=marker("editor"), pivot_command=marker("pivot"),
                               alternate_command=alt, alternate_assets=listed)
        self.assertEqual(ran(), {"kas04": ["d2u_alt=editor"], "leo03": ["d2u_alt=pivot"], "gen04": ["d2u_route=pivot"],
                                 "hit00": ["d2u_route=editor"]})
        self.assertEqual({e["asset"]: e["route"] for e in rep["recipes"]}, want_routes)
        self.assertEqual({e["asset"]: e["status"] for e in rep["recipes"]}, dict.fromkeys(want_routes, "ok"))
        internal = os.path.join(os.path.abspath(self.engine), "_internal")
        python, worker_py = (os.path.normcase(os.path.join(internal, *p)) for p in (("python", "python.exe"),
                                                                                    ("worker.py",)))
        self.assertEqual(sorted(set(bases)), [(python, worker_py, "editor"), (python, worker_py, "pivot")])
        # production: neither command given; the default alternate command, shape pinned here
        alt_py = os.path.join(ROOT, "tools", "doa2u_importer", "alt_worker.py")
        self.assertEqual(self.cv.ALT_WORKER, alt_py)
        for base in ("editor", "pivot"):
            self.assertEqual(self.cv.default_alternate_command(self.python, self.worker_py, base),
                             [self.python, "-X", "utf8", "-E", "-s", "-B", alt_py, "--alt-base", base])
        shutil.rmtree(self.records)
        os.makedirs(self.records)
        args = dict(engine_dir=self.engine, game_dir=self.game, doa2u_dir=self.doa2u, source_executable=self.xbe,
                    env=self.env, doa4_pins=self.pins, timeout=60)
        with mock.patch.object(self.cv, "default_worker_command", marker("editor")), \
                mock.patch.object(self.cv, "default_pivot_command", marker("pivot")), \
                mock.patch.object(self.cv, "default_alternate_command", alt):
            rep = self.cv.convert(recs, cache_dir=os.path.join(self.tmp, "c_default"), alternate_assets=listed, **args)
        self.assertEqual(ran(), {"kas04": ["d2u_alt=editor"], "leo03": ["d2u_alt=pivot"], "gen04": ["d2u_route=pivot"],
                                 "hit00": ["d2u_route=editor"]})
        self.assertEqual({e["asset"]: e["route"] for e in rep["recipes"]}, want_routes)
        # a caller's worker_command alone: the listed job runs it (no marker), route editor
        shutil.rmtree(self.records)
        os.makedirs(self.records)
        rep = self.run_convert([recipe("kas04", 5, "kas01")], cache_dir=os.path.join(self.tmp, "c_wc_alt"),
                               alternate_assets=frozenset({"kas04"}))
        self.assertEqual((ran(), self.entry(rep, "kas04")["route"]), ({"kas04": []}, "editor"))
        self.assertEqual([r["argv"][1:2] for r in self.recs("kas04")], [["--build"]])

    # ---- fix 3 P4: a job whose asset is on the solid list runs solid_command(python, worker_py, <route>)
    @staticmethod
    def marker(name):
        return lambda python, worker_py: [sys.executable, "-B", "-X", "d2u_route=" + name, FAKE_WORKER]

    def ran(self):
        """{asset: the d2u_* -X markers its worker started with} over the fake's records."""
        return {r["asset"]: [a for a in r["orig_argv"] if a.startswith("d2u_")] for r in self.recs()}

    def fresh_records(self):
        shutil.rmtree(self.records)
        os.makedirs(self.records)

    def test_solid_job_command(self):
        """Fix 3 P4: with solid_command given, a solid-listed editor job runs solid_command(python, worker_py,
        "editor"), also when the asset is on the alternate list too (the solid command wins); an alternate-only job
        runs the alternate command, a plain job its route's command; routes stay editor / pivot. A caller's
        worker_command without solid_command keeps its own command for a solid job (a fake has no solid mode), even
        with alternate_command given."""
        bases = []

        def alt(python, worker_py, base):
            return [sys.executable, "-B", "-X", "d2u_alt=" + base, FAKE_WORKER]

        def solid(python, worker_py, base):
            bases.append((os.path.normcase(python), os.path.normcase(worker_py), base))
            return [sys.executable, "-B", "-X", "d2u_solid=" + base, FAKE_WORKER]
        recs = [recipe("kas04", 5, "kas01"), recipe("hit00", 13, "hit00"), recipe("tin01", 1, "tin00"),
                recipe("gen04", 6, "gen00"), recipe("kas00", 5, "kas01")]
        alternates, solids = frozenset({"kas04", "tin01"}), frozenset({"kas04", "hit00"})
        self.assertEqual((sorted(alternates & solids), sorted(solids - alternates)), (["kas04"], ["hit00"]))
        rep = self.run_convert(recs, worker_command=self.marker("editor"), pivot_command=self.marker("pivot"),
                               alternate_command=alt, alternate_assets=alternates, solid_command=solid,
                               solid_assets=solids)
        self.assertEqual(self.ran(), {"kas04": ["d2u_solid=editor"], "hit00": ["d2u_solid=editor"],
                                      "tin01": ["d2u_alt=editor"], "gen04": ["d2u_route=pivot"],
                                      "kas00": ["d2u_route=editor"]})
        self.assertEqual({e["asset"]: (e["route"], e["status"]) for e in rep["recipes"]},
                         {"kas04": ("editor", "ok"), "hit00": ("editor", "ok"), "tin01": ("editor", "ok"),
                          "gen04": ("pivot", "ok"), "kas00": ("editor", "ok")})
        internal = os.path.join(os.path.abspath(self.engine), "_internal")
        python, worker_py = (os.path.normcase(os.path.join(internal, *p)) for p in (("python", "python.exe"),
                                                                                    ("worker.py",)))
        self.assertEqual(sorted(set(bases)), [(python, worker_py, "editor")])
        # a caller's worker_command (and alternate_command) without solid_command: the solid job keeps the caller's
        # command, never the production solid_worker (default_solid_command is patched to a marker to see it)
        for kw in (dict(), dict(alternate_command=alt, alternate_assets=frozenset({"tin01"}))):
            with self.subTest(**{k: True for k in kw}):
                self.fresh_records()
                with mock.patch.object(self.cv, "default_solid_command", solid):
                    rep = self.run_convert([recipe("kas04", 5, "kas01")], solid_assets=frozenset({"kas04"}),
                                           cache_dir=os.path.join(self.tmp, "c_wc_solid%d" % len(kw)), **kw)
                self.assertEqual((self.ran(), self.entry(rep, "kas04")["route"]), ({"kas04": []}, "editor"))
                self.assertEqual([r["argv"][1:2] for r in self.recs("kas04")], [["--build"]])

    def test_solid_default_command(self):
        """Fix 3 P4, production shape: default_solid_command = [python, -B, SOLID_WORKER, --alt-base, base]; with no
        command given, a solid job runs it with base "editor" (patched to a marker here, as test_listed_job_command
        does for the alternate default); with only pivot_command given the default is not used (the solid job runs its
        route's command), as for the alternate list."""
        solid_py = os.path.join(ROOT, "tools", "doa2u_importer", "solid_worker.py")
        self.assertEqual(self.cv.SOLID_WORKER, solid_py)
        self.assertTrue(os.path.isfile(self.cv.SOLID_WORKER))
        self.assertEqual(self.cv.default_solid_command(self.python, self.worker_py, "editor"),
                         [self.python, "-X", "utf8", "-E", "-s", "-B", solid_py, "--alt-base", "editor"])

        def solid(python, worker_py, base):
            return [sys.executable, "-B", "-X", "d2u_solid=" + base, FAKE_WORKER]

        def alt(python, worker_py, base):
            return [sys.executable, "-B", "-X", "d2u_alt=" + base, FAKE_WORKER]
        recs = [recipe("kas04", 5, "kas01"), recipe("tin01", 1, "tin00"), recipe("gen04", 6, "gen00")]
        args = dict(engine_dir=self.engine, game_dir=self.game, doa2u_dir=self.doa2u, source_executable=self.xbe,
                    env=self.env, doa4_pins=self.pins, timeout=60, alternate_assets=frozenset({"kas04", "tin01"}),
                    solid_assets=frozenset({"kas04"}))
        with open(self.plan_path, "w", encoding="utf-8") as f:
            json.dump({}, f)
        with mock.patch.object(self.cv, "default_worker_command", self.marker("editor")), \
                mock.patch.object(self.cv, "default_pivot_command", self.marker("pivot")), \
                mock.patch.object(self.cv, "default_alternate_command", alt), \
                mock.patch.object(self.cv, "default_solid_command", solid):
            rep = self.cv.convert(recs, cache_dir=os.path.join(self.tmp, "c_default"), **args)
            self.assertEqual(self.ran(), {"kas04": ["d2u_solid=editor"], "tin01": ["d2u_alt=editor"],
                                          "gen04": ["d2u_route=pivot"]})
            self.assertEqual({e["asset"]: e["route"] for e in rep["recipes"]},
                             {"kas04": "editor", "tin01": "editor", "gen04": "pivot"})
            self.fresh_records()
            self.cv.convert(recs[:1], cache_dir=os.path.join(self.tmp, "c_pivot_only"),
                            pivot_command=self.marker("pivot"), **args)
            self.assertEqual(self.ran(), {"kas04": ["d2u_route=editor"]})

    def test_solid_job_on_pivot_route_refused(self):
        """Fix 3 P4: a solid-listed job on the pivot route is refused before any worker starts (solid_worker.py runs
        the editor route only); the same asset with route="editor" forced runs the solid command (so the refusal is
        the route's, not the character's)."""
        def solid(python, worker_py, base):
            return [sys.executable, "-B", "-X", "d2u_solid=" + base, FAKE_WORKER]
        recs = [recipe("kas04", 5, "kas01"), recipe("leo03", 8, "leo00")]
        kw = dict(worker_command=self.marker("editor"), pivot_command=self.marker("pivot"), solid_command=solid,
                  solid_assets=frozenset({"leo03"}))
        with self.assertRaises(ImportRefused) as cm:
            self.run_convert(recs, **kw)
        self.assertEqual(str(cm.exception), "leo03: is on the solid-material list, but its route is pivot "
                                            "(solid_worker.py converts on the editor route only)")
        self.assertEqual(self.recs(), [])
        self.assertFalse(os.path.exists(os.path.join(self.cache, "conversion-report.json")))
        rep = self.run_convert(recs, route="editor", cache_dir=os.path.join(self.tmp, "c_forced"), **kw)
        self.assertEqual(self.ran(), {"kas04": ["d2u_route=editor"], "leo03": ["d2u_solid=editor"]})
        self.assertEqual(self.entry(rep, "leo03")["route"], "editor")

    def test_two_at_most(self):
        recs = [recipe("kas%02d" % i, 5, "kas01") for i in range(5)]
        self.assertTrue(len(recs) == 5 > 2)
        self.env["FAKE_D2U_HOLD"] = "0.5"
        rep = self.run_convert(recs)
        self.assertEqual([e["status"] for e in rep["recipes"]], ["ok"] * 5)
        runs = self.recs()
        self.assertEqual(len(runs), 5)
        overlap = max(sum(1 for o in runs if o["start"] <= r["start"] < o["end"]) for r in runs)
        self.assertEqual(overlap, 2)
        with self.assertRaises(ImportRefused) as cm:
            self.run_convert(recs, max_parallel=3, cache_dir=os.path.join(self.tmp, "c2"))
        self.assertEqual(cm.exception.reason, "at most 2 conversions at once (the editor's MAX_CONVERSIONS)")
        self.assertEqual(len(self.recs()), 5)

    def test_exit0_without_outputs_is_failure(self):
        rep = self.run_convert([recipe("kas04", 5, "kas01"), recipe("gen03", 6, "gen00")],
                               plan={"kas04": ["nosurface", "nosurface"], "gen03": ["badframe", "badframe"]})
        e = self.entry(rep, "kas04")
        self.assertEqual((e["status"], e["attempts"]), ("failed", 2))
        self.assertEqual(e["reason"], "failed twice: attempt 1: %s; attempt 2: %s" % tuple(
            "exit code 0 but %s is missing" % os.path.join(r["folder"], "build", "runtime", "doa2u-surface.bin")
            for r in e["runs"]))
        g = self.entry(rep, "gen03")
        self.assertEqual((g["status"], g["attempts"]), ("failed", 2))
        self.assertEqual(g["runs"][0]["reason"], "package.json upper_arm_frame is 'raw', not 'whole_arm'")
        rep = self.run_convert([recipe("leo03", 8, "leo00")], plan={"leo03": ["nopackage", "ok"]},
                               cache_dir=os.path.join(self.tmp, "c2"))
        e = self.entry(rep, "leo03")
        self.assertEqual((e["status"], e["attempts"]), ("ok", 2))
        self.assertEqual(e["runs"][0]["reason"], "exit code 0 but %s is missing" % os.path.join(
            e["runs"][0]["folder"], "build", "runtime", "package.json"))

    def test_input_refusals(self):
        """Each refusal comes before any run and names its own reason."""
        def refused(recs, **kw):
            with self.assertRaises(ImportRefused) as cm:
                self.run_convert(recs, **kw)
            return cm.exception.path, cm.exception.reason
        one = [recipe("kas04", 5, "kas01")]
        self.assertEqual(refused(one + [recipe("kas04", 5, "kas01")]), ("kas04", "appears twice in the recipe list"))
        absent = os.path.join(self.tmp, "absent.xbe")
        self.assertEqual(refused(one, source_executable=absent),
                         (absent, "not found (pass the path check_doa2u returned)"))
        bad = self.write("bad.json", b"{not json")
        path, reason = refused(one, expected=bad)
        self.assertEqual(path, bad)
        self.assertTrue(reason.startswith("the expected-hash list does not parse ("), reason)
        listy = self.write("listy.json", b"[1, 2]")
        self.assertEqual(refused(one, expected=listy), (listy, 'the expected-hash list is not {"format": 2, "outputs": '
                                                              '{asset: {route: {path: sha256}}}}'))
        os.remove(self.worker_py)
        self.assertEqual(refused(one), (self.worker_py, "not found in the editor engine folder"))
        self.assertEqual(self.recs(), [])
        data = os.path.join(self.tmp, "data")
        self.write("data/doa2u-recipes.json", json.dumps([recipe("hel00", 7, "hel06")]).encode("utf-8"))
        self.write("data/source-inventory.json", json.dumps(
            [dict(archive="original/DOA2/datadvd.afs", index=176, name="hel09.xpr", size=1),
             dict(archive="original/DOA2/datadvd.afs", index=177, name="hel09.cat", size=1)]).encode("utf-8"))
        with self.assertRaises(ImportRefused) as cm:
            self.cv.build_recipes(data)
        self.assertEqual((cm.exception.path, cm.exception.reason),
                         (os.path.join(data, "source-inventory.json"), "has no archive pair for tin11"))

    def test_timeout_is_failure(self):
        rep = self.run_convert([recipe("kas04", 5, "kas01")], plan={"kas04": ["sleep", "sleep"]}, timeout=2)
        e = self.entry(rep, "kas04")
        self.assertEqual((e["status"], e["attempts"]), ("failed", 2))
        self.assertEqual([r["reason"] for r in e["runs"]], ["timeout after 2 s"] * 2)
        self.assertEqual(e["reason"], "failed twice: attempt 1: timeout after 2 s; attempt 2: timeout after 2 s")
        beat = os.path.join(self.records, "heartbeat-kas04.txt")
        self.assertTrue(os.path.isfile(beat))
        with open(beat) as f:
            first = f.read()
        time.sleep(0.8)
        with open(beat) as f:
            self.assertEqual(f.read(), first, "the worker's child still runs: the tree was not ended")

    def test_report_written_and_totals(self):
        exp = self.expected_list("leo03", "leo00", wrong=("runtime/leo00.cat",))
        recs = [recipe("kas04", 5, "kas01"), recipe("gen03", 6, "gen00"), recipe("ein05", 3, "ein00"),
                recipe("leo03", 8, "leo00"), recipe("kas05", 5, "kas01")]
        rep = self.run_convert(recs, expected=exp, plan={"gen03": ["fail", "fail"], "ein05": ["fail"]},
                               left_out=[dict(asset="zacA0", character=0, archive="datadvd", reason="x")])
        with open(os.path.join(self.cache, "conversion-report.json"), encoding="utf-8") as f:
            self.assertEqual(json.load(f), rep)
        self.assertEqual(rep["totals"], dict(attempted=5, ok=2, ok_differs=1, failed=1, skipped=1, costumes=3,
                                             costumes_per_character={"5": 2, "8": 1}, parts=None,
                                             underwear_bodies=None, knock_off_items=None,
                                             classified_by="Task 12"))
        self.assertEqual([f["asset"] for f in rep["failures"]], ["gen03"])
        self.assertEqual(rep["left_out"], [dict(asset="zacA0", character=0, archive="datadvd", reason="x")])
        e = self.entry(rep, "kas04")
        self.assertEqual(e["seconds"], sum(r["seconds"] for r in e["runs"]))

    # --- fix round 1 (review I1, M1, M2, M4, M5; ruling Q11.7)
    def test_output_read_error_is_recipe_failure(self):
        """I1: an error reading one recipe's outputs after the worker returned fails that recipe (through the retry
        rule); the other recipe converts and the report is written."""
        exp = self.expected_list("kas04", "kas01")  # with a known copy, compare hashes the outputs
        real = self.cv._sha256

        def flaky(path):
            if os.sep + "kas04-" in path:
                raise PermissionError("injected read error")
            return real(path)
        with mock.patch.object(self.cv, "_sha256", flaky):
            rep = self.run_convert([recipe("kas04", 5, "kas01"), recipe("gen03", 6, "gen00")], expected=exp)
        e = self.entry(rep, "kas04")
        bad = "could not read the outputs (PermissionError: injected read error)"
        self.assertEqual((e["status"], e["attempts"]), ("failed", 2))
        self.assertEqual([r["reason"] for r in e["runs"]], [bad, bad])
        self.assertEqual(e["reason"], "failed twice: attempt 1: %s; attempt 2: %s" % (bad, bad))
        self.assertEqual(len(self.recs("kas04")), 2)
        g = self.entry(rep, "gen03")
        self.assertEqual((g["status"], g["attempts"]), ("ok", 1))
        with open(os.path.join(self.cache, "conversion-report.json"), encoding="utf-8") as f:
            self.assertEqual(json.load(f), rep)
        # an unexpected driver error inside an attempt (here in the output check) is the same kind of failure
        real_check = self.cv._check_outputs

        def broken(build, target):
            if target == "kas01":
                raise RuntimeError("injected driver error")
            return real_check(build, target)
        with mock.patch.object(self.cv, "_check_outputs", broken):
            rep = self.run_convert([recipe("kas04", 5, "kas01"), recipe("gen03", 6, "gen00")],
                                   cache_dir=os.path.join(self.tmp, "c2"))
        e = self.entry(rep, "kas04")
        self.assertEqual([r["reason"] for r in e["runs"]], ["driver error (RuntimeError: injected driver error)"] * 2)
        for r in e["runs"]:  # the attempt folder is still named, so its import.log can be read
            self.assertTrue(os.path.isfile(os.path.join(r["folder"], "import.log")), r["folder"])
        self.assertEqual((e["status"], self.entry(rep, "gen03")["status"]), ("failed", "ok"))
        self.assertTrue(os.path.isfile(os.path.join(self.tmp, "c2", "conversion-report.json")))

    def test_report_write_failure_returns_report_and_cleans_temp(self):
        """M1: a failed report write leaves no temp file, and the report is still returned, naming the failure."""
        with mock.patch.object(self.cv.os, "replace", side_effect=OSError("injected rename failure")):
            rep = self.run_convert([recipe("kas04", 5, "kas01")])
        path = os.path.join(os.path.abspath(self.cache), "conversion-report.json")
        self.assertEqual(rep["report_write_error"], "could not write %s (injected rename failure)" % path)
        self.assertEqual(self.entry(rep, "kas04")["status"], "ok")
        self.assertEqual([n for n in os.listdir(self.cache) if n.startswith("conversion-report")], [])
        rep = self.run_convert([recipe("kas04", 5, "kas01")], cache_dir=os.path.join(self.tmp, "c2"))
        self.assertIsNone(rep["report_write_error"])

    def test_missing_model_files_and_bad_package_are_failures(self):
        """M2: each success conjunct has its own row, the reason asserted by equality."""
        rep = self.run_convert([recipe("kas04", 5, "kas01"), recipe("gen03", 6, "gen00"), recipe("leo03", 8, "leo00")],
                               plan={"kas04": ["notpr", "notpr"], "gen03": ["nocat", "nocat"],
                                     "leo03": ["badpackage", "badpackage"]})
        try:
            json.loads(fake.BAD_PACKAGE)
        except ValueError as err:
            parse_error = str(err)
        for asset, name in (("kas04", "kas01.tpr"), ("gen03", "gen00.cat"), ("leo03", None)):
            e = self.entry(rep, asset)
            self.assertEqual((e["status"], e["attempts"]), ("failed", 2), asset)
            for r in e["runs"]:
                runtime = os.path.join(r["folder"], "build", "runtime")
                if name:
                    want = "exit code 0 but %s is missing" % os.path.join(runtime, name)
                else:
                    want = "%s does not parse (%s)" % (os.path.join(runtime, "package.json"), parse_error)
                self.assertEqual(r["reason"], want, asset)

    def test_expected_hash_values_checked_and_lowercased(self):
        """M4: list values are 64 hex digits, compared without regard to case; a malformed value is refused before
        any run, naming the asset and the path."""
        listed = {"runtime/" + n: sha256(fake.content("kas04", n)).upper() for n in fake.runtime_names("kas01")}
        upper = self.write("upper.json", json.dumps({"format": 2, "outputs": {"kas04": {"editor": listed}}}).encode())
        rep = self.run_convert([recipe("kas04", 5, "kas01")], expected=upper)
        e = self.entry(rep, "kas04")
        self.assertEqual((e["status"], e["attempts"], e["comparison"]["result"]), ("ok", 1, SAME))
        n_runs = len(self.recs())
        for value in ("f" * 63, "g" * 64, 5, None):
            bad = self.write("bad.json", json.dumps({"format": 2, "outputs": {
                "gen03": {"editor": {"runtime/gen00.tpr": "a" * 64}},
                "kas04": {"editor": {"runtime/kas01.cat": value}}}}).encode("utf-8"))
            with self.assertRaises(ImportRefused) as cm:
                self.run_convert([recipe("kas04", 5, "kas01")], expected=bad, cache_dir=os.path.join(self.tmp, "c2"))
            self.assertEqual((cm.exception.path, cm.exception.reason),
                             (bad, "kas04 editor runtime/kas01.cat: not a SHA-256 (64 hex digits) in the expected-hash "
                                   "list"), value)
        self.assertEqual(len(self.recs()), n_runs)

    def test_differs_then_reconversion_fails_twice(self):
        """M5: ok-but-differs, then the re-conversion fails twice: the report says ok-differs at attempts 3 and keeps
        run 1's output (design G8: a differing copy is still written)."""
        exp = self.expected_list("kas04", "kas01")
        rep = self.run_convert([recipe("kas04", 5, "kas01")], expected=exp,
                               plan={"kas04": ["differ", "fail", "fail", "ok"]})
        e = self.entry(rep, "kas04")
        self.assertEqual((e["status"], e["attempts"], e["reason"]), ("ok-differs", 3, None))
        self.assertEqual(e["build"], os.path.join(e["runs"][0]["folder"], "build"))
        self.assertEqual(e["comparison"], dict(result=DIFFERS, differing=["runtime/kas01.tpr"], ignored=[]))
        self.assertEqual([r["reason"] for r in e["runs"][1:]], [self.fail_reason(r) for r in e["runs"][1:]])
        with open(e["outputs"]["runtime/kas01.tpr"], "rb") as f:
            self.assertEqual(f.read(), fake.content("kas04", "kas01.tpr", "differ1"))
        self.assertEqual(rep["failures"], [])

    # --- Task 13b (Q13b.7, ledger Q13.10): the expected-hash list format 2, keyed by (asset, route)
    def pivot_fake(self, python, worker_py):
        return [sys.executable, "-B", FAKE_WORKER]

    def test_expected_list_format2(self):
        """leo03's editor and pivot conversions differ (the pivot run's tpr is salted by the fake's "differ" action) and
        each is compared with its own route's list; format 1, no format, another format and a bad route are refused
        by name, with the texts of the S5 check (S4)."""
        names = fake.runtime_names("leo00")
        editor = {"runtime/" + n: sha256(fake.content("leo03", n)) for n in names}
        pivot = {"runtime/" + n: sha256(fake.content("leo03", n, "differ1" if n.endswith(".tpr") else "")) for n in names}
        self.assertNotEqual(editor, pivot)   # the fixture's precondition: the two routes' lists differ
        path = self.write("expected2.json", json.dumps(
            {"format": 2, "outputs": {"leo03": {"editor": editor, "pivot": pivot}}}).encode("utf-8"))
        self.assertEqual(self.cv.load_expected(path), {("leo03", "editor"): editor, ("leo03", "pivot"): pivot})
        # the pivot call first: the fake numbers attempts per asset over the test, and salts with "differ<attempt>"
        rep = self.run_convert([recipe("leo03", 8, "leo00")], expected=path, route="pivot", plan={"leo03": ["differ"]},
                               pivot_command=self.pivot_fake, cache_dir=os.path.join(self.tmp, "c_pv"))
        e = self.entry(rep, "leo03")
        self.assertEqual((e["route"], e["status"], e["attempts"], e["comparison"]["result"]), ("pivot", "ok", 1, SAME))
        rep = self.run_convert([recipe("leo03", 8, "leo00")], expected=path, route="editor",
                               pivot_command=self.pivot_fake, cache_dir=os.path.join(self.tmp, "c_ed"))
        e = self.entry(rep, "leo03")
        self.assertEqual((e["route"], e["status"], e["attempts"], e["comparison"]["result"]), ("editor", "ok", 1, SAME))

        def refused(value):
            p = self.write("bad2.json", json.dumps(value).encode("utf-8"))
            with self.assertRaises(ImportRefused) as cm:
                self.cv.load_expected(p)
            self.assertEqual(cm.exception.path, p)
            return cm.exception.reason
        shape = 'the expected-hash list is not {"format": 2, "outputs": {asset: {route: {path: sha256}}}}'
        self.assertEqual(refused({"leo03": {"runtime/leo00.tpr": "a" * 64}}), 'the expected-hash list has no "format": 2')
        self.assertEqual(refused({"format": 1, "outputs": {}}), "the expected-hash list is format 1, not 2")
        self.assertEqual(refused({"format": "2", "outputs": {}}), 'the expected-hash list is format "2", not 2')
        self.assertEqual(refused({"format": True, "outputs": {}}), "the expected-hash list is format true, not 2")
        self.assertEqual(refused({"format": 2.0, "outputs": {}}), "the expected-hash list is format 2.0, not 2")
        self.assertEqual(refused([2]), shape)
        self.assertEqual(refused({"format": 2}), shape)
        self.assertEqual(refused({"format": 2, "outputs": {"leo03": ["editor"]}}), shape)
        self.assertEqual(refused({"format": 2, "outputs": {"leo03": {"editor": ["runtime/leo00.tpr"]}}}), shape)
        self.assertEqual(refused({"format": 2, "outputs": {"leo03": {"Pivot": {}}}}),
                         "leo03: route 'Pivot' is not 'editor' or 'pivot'")
        self.assertEqual(refused({"format": 2, "outputs": {"leo03": {"pivot": {"runtime/leo00.tpr": "g" * 64}}}}),
                         "leo03 pivot runtime/leo00.tpr: not a SHA-256 (64 hex digits) in the expected-hash list")
        self.assertEqual(self.cv.load_expected(self.write("empty2.json", b'{"format": 2, "outputs": {}}')), {})

    def test_write_expected_round_trip(self):
        """Q13b.7 + S5 check B4: write_expected writes `ok` entries only (an ok-differs or failed entry is returned,
        named), keyed (asset, route), the SHA-256 of each output file read NOW, rel paths as output_files names them,
        sorted keys, through a temporary name; load_expected reads the file back; an (asset, route) twice is refused."""
        exp = self.expected_list("kas05", "kas01")
        rep1 = self.run_convert([recipe("kas04", 5, "kas01"), recipe("kas05", 5, "kas01"), recipe("gen03", 6, "gen00")],
                                expected=exp, plan={"kas05": ["differ", "differ"], "gen03": ["fail", "fail"]})
        self.assertEqual([self.entry(rep1, a)["status"] for a in ("kas04", "kas05", "gen03")],
                         ["ok", "ok-differs", "failed"])
        rep2 = self.run_convert([recipe("leo03", 8, "leo00")], route="pivot", pivot_command=self.pivot_fake,
                                cache_dir=os.path.join(self.tmp, "c_pv"))
        e4, e3 = self.entry(rep1, "kas04"), self.entry(rep2, "leo03")
        changed = e4["outputs"]["runtime/kas01.cat"]
        with open(changed, "ab") as f:
            f.write(b" changed after the conversion")    # the list holds the bytes as they are now
        out = os.path.join(self.tmp, "written", "expected_outputs.json")
        os.makedirs(os.path.dirname(out))
        result = self.cv.write_expected([rep1, rep2], out)
        self.assertEqual(result, {"written": [("kas04", "editor"), ("leo03", "pivot")],
                                  "not_written": [{"asset": "kas05", "route": "editor", "status": "ok-differs"},
                                                  {"asset": "gen03", "route": "editor", "status": "failed"}]})

        def hashes(e):
            out = {}
            for rel, p in self.cv.output_files(e["build"], e["target"]).items():
                with open(p, "rb") as f:
                    out[rel] = sha256(f.read())
            return out
        want = {("kas04", "editor"): hashes(e4), ("leo03", "pivot"): hashes(e3)}
        self.assertEqual(sorted(want[("kas04", "editor")]), sorted(e4["outputs"]))
        with open(changed, "rb") as f:
            self.assertEqual(want[("kas04", "editor")]["runtime/kas01.cat"], sha256(f.read()))
        self.assertEqual(self.cv.load_expected(out), want)
        with open(out, encoding="utf-8") as f:
            text = f.read()
        self.assertEqual(text, json.dumps(json.loads(text), indent=1, sort_keys=True) + "\n")
        self.assertEqual(json.loads(text)["format"], 2)
        self.assertEqual(os.listdir(os.path.dirname(out)), ["expected_outputs.json"])
        dup = os.path.join(self.tmp, "written", "dup.json")
        with self.assertRaises(ImportRefused) as cm:
            self.cv.write_expected([rep1, rep1], dup)
        self.assertEqual((cm.exception.path, cm.exception.reason), (dup, "kas04 editor is in the reports twice"))
        self.assertEqual(os.listdir(os.path.dirname(out)), ["expected_outputs.json"])
        with mock.patch.object(self.cv.os, "replace", side_effect=OSError("injected rename failure")):
            with self.assertRaisesRegex(OSError, "injected rename failure"):
                self.cv.write_expected([rep2], dup)
        self.assertEqual(os.listdir(os.path.dirname(out)), ["expected_outputs.json"])   # no temporary file left

    def test_game_dir_refused(self):
        with self.assertRaises(ImportRefused) as cm:
            self.run_convert([recipe("kas04", 5, "kas01")], doa4_pins={"0" * 64: {}})
        self.assertTrue(cm.exception.reason.startswith("this default.xex is not a supported DOA4 version"))
        self.assertEqual(self.recs(), [])


# ------------------------------------------------------------------------------- Task 12a: head sets (heads, census)
def build_cat(binds, rows, twist=True, mpv=None):
    """A synthetic runtime .cat (Task 12a). binds: [(bone, object, section)] in stream order; section-4 binds follow one
    0x04 op (the hidden copies). rows: ('chain', bone) | ('rigid', object, bone) | ('knock', object, bone) |
    ('copy', source, destination) | ('grid',). Layout as heads.read_cat walks it: setup list at u32(+4) (0x200 with the
    stream offset, 0x300 twist, 0x400), op stream ((op >> 6) + 1 bytes, 0 ends), directory at u32(+8) (8-byte rows,
    record offset relative to the directory, tag 255 ends). Record bytes: chain [count, bone, 0, 0] + 0x48 pointer
    words into its own span; rigid u16 object, mode (2, or the row's 4th element), bone; knock mode 1, bone, u16 object
    at +50; copy >4HI.
    mpv: None = no morph container (header +0xC = 0), else one object per morph record (None = an absent record)."""
    setup = struct.pack(">II", 0x01000200, 0) + (struct.pack(">II", 0x01000300, 0x0404) if twist else b"") \
        + struct.pack(">I", 0x400) + bytes(4)
    ops = bytearray()
    for bone, obj, section in binds:
        if section == 0:
            ops += bytes((0x90, bone, obj))
    hidden = [(b, o) for b, o, s in binds if s == 4]
    if hidden:
        ops.append(0x04)
        for bone, obj in hidden:
            ops += bytes((0x90, bone, obj))
    ops.append(0)
    while len(ops) % 4:
        ops.append(0)
    stream_at = 0x20 + len(setup)
    setup = struct.pack(">II", 0x01000200, stream_at) + setup[8:]
    dir_at = stream_at + len(ops)
    records = bytearray()
    table = bytearray()
    rec_base = 8 * (len(rows) + 1)
    for row in rows:
        rel = rec_base + len(records)
        kind = row[0]
        if kind == "chain":
            # ('chain', bone[, moved object[, a float at +4[, count, mode[, alternate object]]]]): +0x4c points at a
            # '>hH' (-2 = direct, object) pair at +0x44 when a moved object is given, else 0 (engine
            # doa2u_chain_writer.py:76). Without count and mode: a 0x50 record, count 4, mode byte 0 (the heads tests'
            # offsets). With them (fix 2b Task 4, P7): the converted record's full 0x64 bytes, count at +0, mode at +3
            # (as doa2u_import_package.py:119 reads them), +0x60 = 0; with an alternate object too, +0x60 points at a
            # five-word block (pattern, offsets, mapping, 0, normal program; alt_worker.add_alternates) after the
            # record whose pattern word points at a '>hH' (-2, alternate object) pair; the other four words are 0.
            full = len(row) > 4
            rec = bytearray(0x64 if full else 0x50)
            rec[0], rec[1] = (row[4] if full else 4), row[1]
            if full:
                rec[3] = row[5]
            struct.pack_into(">f", rec, 4, row[3] if len(row) > 3 else 0.5)
            moved = row[2] if len(row) > 2 else None
            if moved is not None:
                struct.pack_into(">hH", rec, 0x44, -2, moved)
            struct.pack_into(">II", rec, 0x48, rel + 0x40, rel + 0x44 if moved is not None else 0)
            alt = row[6] if len(row) > 6 else None
            if alt is not None:
                struct.pack_into(">I", rec, 0x60, rel + 0x64)
                rec += struct.pack(">5I", rel + 0x78, 0, 0, 0, 0) + struct.pack(">hH", -2, alt)
            tag = 1
        elif kind == "rigid":
            # ('rigid', object, bone[, draw mode]): mode 2 unless given (fix 2 Task 1: the layer census pairs per mode)
            rec = bytearray(0x20)
            struct.pack_into(">HBB", rec, 0, row[1], row[3] if len(row) > 3 else 2, row[2])
            tag = 3
        elif kind == "knock":
            rec = bytearray(0x40)
            rec[0], rec[1] = 1, row[2]
            struct.pack_into(">H", rec, 50, row[1])
            tag = 0
        elif kind == "copy":
            rec = bytearray(struct.pack(">4HI", 0xFFFF, row[1], row[2], 0, rel + 12))
            tag = 250
        elif kind == "raw":
            # ('raw', tag, record): the record's bytes, or a function of its directory-relative offset that returns them
            # (fix 2 Task 1 round 1: the layer census's other writer fields)
            rec = bytearray(row[2](rel) if callable(row[2]) else row[2])
            tag = row[1]
        else:
            rec = bytearray(8)
            tag = 2
        table += bytes((tag, 0, 0, 0)) + struct.pack(">I", rel)
        records += rec
    table += bytes((255,)) + bytes(7)
    head = bytearray(0x20)
    struct.pack_into(">I", head, 4, 0x20)
    struct.pack_into(">I", head, 8, dir_at)
    data = head + setup + bytes(ops) + bytes(table) + bytes(records)
    if mpv is not None:
        # The morph container in the real shape (probe of kas00-body / lei00-body / leo03-part-g1): 16-aligned after
        # the records, header +0xC = its offset m; m+0 b"MPV\0", +4 = 1, +8..+31 zero (so +28 != count), +32 count,
        # +36 the offset table (offsets relative to m, 0 = absent), the first record at m + 0x40 (the table never
        # overlaps a record). A record: 0x20 bytes, b"MPP\0", +12 its object, +16.. a pattern unique to (index, object).
        assert len(mpv) <= 7, "the offset table must end before m + 0x40"
        while len(data) % 16:
            data.append(0)
        m = len(data)
        struct.pack_into(">I", data, 0xC, m)
        blk, recs = bytearray(0x40), bytearray()
        blk[0:4] = b"MPV\0"
        struct.pack_into(">II", blk, 4, 1, 0)
        struct.pack_into(">I", blk, 32, len(mpv))
        for i, obj in enumerate(mpv):
            if obj is None:
                continue
            struct.pack_into(">I", blk, 36 + 4 * i, 0x40 + len(recs))
            rec = bytearray(0x20)
            rec[0:4] = b"MPP\0"
            struct.pack_into(">I", rec, 12, obj)
            rec[16:32] = bytes((0xA0 + i, obj)) * 8
            recs += rec
        data += blk + recs
    return bytes(data)


# Detector fixture: every value carries one property (#0869). Bones 1/17/21 = the head bones; 0, 2, 16, 18, 20, 22 =
# their neighbours (an off-by-one or range test on 17..21 takes 18/20, a bone-set test without 17/21 drops 1 and 2).
# Rows: a bone-1 chain (head), a bone-0 chain (body), a rigid row on bone 1 drawing the unbound 31 (phase 1's hair
# case), a rigid row on bone 2 drawing the unbound 36 (body piece), copy 0 -> 35 (head shadow, its source on bone 1),
# copy 3 -> 34 (body shadow, source on bone 0), a grid. Object 35 is bound on bone 1 in the hidden section.
HEAD_CAT_BINDS = [(1, 0, 0), (17, 1, 0), (21, 2, 0), (0, 3, 0), (2, 5, 0), (16, 6, 0), (18, 7, 0), (20, 8, 0),
                  (22, 9, 0), (0, 34, 4), (1, 35, 4)]
HEAD_CAT_ROWS = [("chain", 1, 0), ("chain", 0, 3), ("rigid", 31, 1), ("rigid", 36, 2), ("copy", 0, 35),
                 ("copy", 3, 34), ("grid",)]   # the bone-1 chain moves the head 0, the bone-0 chain the body object 3


def citem(n, tag, content, vals=(1.0, 2.0), follows=None, kind="obj"):
    """A census item (decoded): tag = bind bone + section (or row kind), shape = the exact part of the content,
    floats = the part compared within eps. Distinct content tokens never compare equal; equal tokens differ only by
    the float jitter the fixture gives them."""
    return {"id": (kind, n), "tag": tag, "shape": (content,), "floats": tuple(vals), "follows": follows}


def crec(asset, outfit, internal, items):
    return {"asset": asset, "outfit": outfit, "internal": internal, "slots": [internal // 20], "items": items}


def head_items(base, hair, jitter=0.0):
    """Face (bone 1), hair (bone 1) and two eyes (17, 21); object numbers start at base so equal content carries
    different numbers in each recipe; jitter (below eps) makes no two copies byte-equal."""
    return [citem(base, "b1s0", "face", (1.0 + jitter, 2.0)), citem(base + 1, "b1s0", hair, (3.0, 4.0 - jitter)),
            citem(base + 2, "b17s0", "eye", (5.0 + jitter, 6.0)), citem(base + 3, "b21s0", "eye", (5.0, 6.0 + jitter))]


def cls(res, asset, item_id):
    return res["recipes"][asset]["classes"][item_id]["class"]


class HeadDetectorTests(unittest.TestCase):
    def test_detector_finds_head_set(self):
        cat = heads.read_cat(build_cat(HEAD_CAT_BINDS, HEAD_CAT_ROWS))
        found = heads.candidates(cat)
        # NOT {0, 35} (bone 1 only), NOT with 31/36 both (every rigid row), NOT with 34 (every copy row).
        self.assertEqual(sorted(found["objects"]), [0, 1, 2, 31, 35])
        self.assertEqual(found["rows"], [0, 2, 4])
        self.assertEqual(cat["binds"][-1], (1, 35, 4))
        self.assertEqual([r["kind"] for r in cat["rows"]], ["chain", "chain", "rigid", "rigid", "copy", "copy", "tag2"])

    def test_detector_ignores_other_bones(self):
        binds = [b for b in HEAD_CAT_BINDS if b[0] not in (1, 17, 21)]
        rows = [("chain", 0), ("chain", 2), ("rigid", 36, 2), ("knock", 40, 0), ("copy", 3, 34)]
        found = heads.candidates(heads.read_cat(build_cat(binds, rows)))
        self.assertEqual(found["objects"], {})
        self.assertEqual(found["rows"], [])
        self.assertEqual(len(heads.read_cat(build_cat(binds, rows))["binds"]), len(binds))  # the walk saw every bind


class HeadApplyTests(unittest.TestCase):
    def table_for(self, data):
        c = heads.candidates(heads.read_cat(data))
        return {"format": 1, "recipes": {"kas04": {
            "cat_sha256": sha256(data), "hairstyle": 0, "verdict": "SHARED",
            "candidates": {"objects": sorted(c["objects"]), "rows": c["rows"]},
            "classes": {"HEAD SET": {"objects": [0, 1, 2, 31, 35], "rows": [0, 2, 4]}}}}}

    def test_apply_table_matches_cat(self):
        cat = build_cat(HEAD_CAT_BINDS, HEAD_CAT_ROWS)
        table = self.table_for(cat)
        r = heads.apply(table, "kas04", cat)
        self.assertEqual((r["status"], r["how"]), ("table", "sha256"))
        self.assertEqual(r["entry"]["classes"]["HEAD SET"]["objects"], [0, 1, 2, 31, 35])
        # Other bytes differ (a body bind moves bone 2 -> 3), candidates equal: still the table's classes.
        other = build_cat([(3, 5, 0) if b == (2, 5, 0) else b for b in HEAD_CAT_BINDS], HEAD_CAT_ROWS)
        self.assertNotEqual(sha256(other), sha256(cat))
        r = heads.apply(table, "kas04", other)
        self.assertEqual((r["status"], r["how"], r["reason"]), ("table", "candidates", None))

    def test_apply_table_mismatch_falls_back_own_head(self):
        cat = build_cat(HEAD_CAT_BINDS, HEAD_CAT_ROWS)
        table = self.table_for(cat)
        extra_obj = build_cat(HEAD_CAT_BINDS + [(1, 40, 0)], HEAD_CAT_ROWS)        # one more bone-1 object
        extra_row = build_cat(HEAD_CAT_BINDS, HEAD_CAT_ROWS + [("chain", 1)])      # same objects, one more chain
        for data, word, other in ((extra_obj, "objects", "rows"), (extra_row, "rows", "objects")):
            r = heads.apply(table, "kas04", data)
            self.assertEqual((r["status"], r["entry"]), ("own-head", None))
            self.assertIn(word, r["reason"])
            self.assertNotIn(other, r["reason"])
        r = heads.apply(table, "kas99", cat)
        self.assertEqual(r["status"], "own-head")
        self.assertIn("no table entry", r["reason"])
        r = heads.apply(table, "kas04", b"\x00" * 8)
        self.assertEqual(r["status"], "own-head")
        self.assertIn("unreadable", r["reason"])


class CensusTests(unittest.TestCase):
    def test_tolerance_equal_within_eps_unequal_beyond(self):
        self.assertEqual(census.EPS, 3e-5)
        a = citem(0, "b1s0", "face", (1.0, 2.0))
        inside = citem(1, "b1s0", "face", (1.0 + 2.9e-5, 2.0))    # NOT equal under a 1e-5 eps or exact bytes
        beyond = citem(2, "b1s0", "face", (1.0 + 3.1e-5, 2.0))    # NOT equal under a 1e-4 eps
        other_shape = citem(3, "b1s0", "hair", (1.0, 2.0))        # equal floats, other exact part
        other_bone = citem(4, "b17s0", "face", (1.0, 2.0))
        self.assertTrue(census.equal(a, inside))
        self.assertFalse(census.equal(a, beyond))
        self.assertFalse(census.equal(a, other_shape))
        self.assertFalse(census.equal(a, other_bone))
        far = citem(5, "b1s0", "face", (1.0 + 1e-3, 2.0))         # no chain through `inside` (beyond would chain)
        stats = census.assign_keys([a, inside, far])
        self.assertEqual(a["key"], inside["key"])
        self.assertNotEqual(a["key"], far["key"])
        self.assertAlmostEqual(stats["max_within"], 2.9e-5, delta=1e-9)
        self.assertAlmostEqual(stats["min_between"], 1e-3 - 2.9e-5, delta=1e-9)   # over all pairs, not reps only

    def test_census_keys_by_content_not_object_number(self):
        recs = [crec("kas00", 1, 0, head_items(0, "hair0")), crec("kas01", 2, 1, head_items(7, "hair0", 1e-7)),
                crec("kas02", 3, 2, head_items(12, "hair0", 2e-7))]
        res = census.classify(recs)
        self.assertEqual([c["h"] for c in res["clusters"] if c["shared"]], [0])
        for r in recs:
            self.assertEqual(res["recipes"][r["asset"]]["verdict"], "SHARED")
            for it in r["items"]:
                self.assertEqual(cls(res, r["asset"], it["id"]), "HEAD SET")

    def test_census_outfit_owned_bone1_object(self):
        recs = []
        for o in (1, 2, 3):
            for v, hair in ((0, "hair0"), (20, "hair1")):
                base = 10 * o + v
                recs.append(crec("kas%02d" % (o + v), o, o + v,
                                 head_items(base, hair) + [citem(base + 5, "b1s0", "band%d" % o)]))
        res = census.classify(recs)
        shared = [c for c in res["clusters"] if c["shared"]]
        self.assertEqual([(c["h"], len(c["outfits"])) for c in shared], [(0, 3), (1, 3)])
        for r in recs:
            band = r["items"][-1]["id"]
            self.assertEqual(cls(res, r["asset"], band), "OUTFIT")       # NOT HEAD SET (object 4's case)
            self.assertEqual(cls(res, r["asset"], r["items"][0]["id"]), "HEAD SET")
            self.assertEqual(res["recipes"][r["asset"]]["cluster"], 0 if r["internal"] < 20 else 1)

    def mismatch_fixture(self):
        recs = []
        for o in (1, 2, 3, 4):
            recs.append(crec("a%d" % o, o, o, head_items(10 * o, "hair0")))
            recs.append(crec("b%d" % o, o, o + 20, head_items(10 * o + 5, "hair9" if o == 4 else "hair1")))
        return recs

    def test_census_mismatch_makes_original_row(self):
        res = census.classify(self.mismatch_fixture())
        self.assertEqual(res["recipes"]["b4"]["verdict"], "MISMATCH")
        self.assertIsNone(res["recipes"]["b4"]["cluster"])
        for n in (45, 46, 47, 48):
            self.assertEqual(cls(res, "b4", ("obj", n)), "OWN HEAD")    # the own hair too: NOT VARIANT ITEM
        self.assertEqual(res["outfits"][4]["verdict"], "MISMATCH")
        self.assertEqual(res["recipes"]["a4"]["verdict"], "SHARED")
        for o in (1, 2, 3):
            self.assertEqual(res["outfits"][o]["verdict"], "SHARED")

    def test_census_shared_set_survives_one_mismatch_outfit(self):
        res = census.classify(self.mismatch_fixture())
        shared = {c["h"]: c for c in res["clusters"] if c["shared"]}
        self.assertEqual(sorted(shared), [0, 1])
        self.assertEqual(shared[0]["outfits"], [1, 2, 3, 4])
        self.assertEqual(shared[1]["outfits"], [1, 2, 3])
        self.assertEqual(cls(res, "b1", ("obj", 15)), "HEAD SET")

    def test_census_variant_item_not_mismatch(self):
        recs = [crec("a1", 1, 1, head_items(10, "hair0")),
                crec("b1", 1, 21, head_items(20, "hair0") + [citem(29, "b1s0", "hat")]),
                crec("a2", 2, 2, head_items(30, "hair0")), crec("a3", 3, 3, head_items(40, "hair0"))]
        res = census.classify(recs)
        self.assertEqual(cls(res, "b1", ("obj", 29)), "VARIANT ITEM")    # NOT OUTFIT (not in every recipe of COS 1)
        self.assertEqual(res["recipes"]["b1"]["verdict"], "SHARED")
        self.assertEqual(res["recipes"]["b1"]["cluster"], 0)
        self.assertEqual(res["outfits"][1]["verdict"], "SHARED")

    def test_census_outfit_own_head_is_mismatch(self):
        recs = [crec("a%d" % o, o, o, [citem(10 * o, "b1s0", "face"), citem(10 * o + 1, "b17s0", "eye")])
                for o in (1, 2, 3)]
        recs += [crec("g%d" % v, 4, 4 + v, [citem(50 + v, "b1s0", "ownface"), citem(60 + v, "b17s0", "eye")])
                 for v in (0, 20)]
        res = census.classify(recs)
        for a, n in (("g0", 50), ("g20", 70)):
            self.assertEqual(cls(res, a, ("obj", n)), "OWN HEAD")          # NOT OUTFIT (rule 5)
            self.assertEqual(res["recipes"][a]["verdict"], "MISMATCH")
        self.assertEqual(res["outfits"][4]["verdict"], "MISMATCH")
        self.assertTrue(any("rule 5" in s and "COS 4" in s for s in res["controller"]))
        self.assertEqual(res["outfits"][1]["verdict"], "SHARED")

    def test_copy_destination_takes_source_class(self):
        recs = []
        for o in range(1, 7):
            items = head_items(10 * o, "hair0")
            shadow = "shadowA" if o <= 3 else "shadowB"                  # varies by outfit, each kind in 3 outfits
            items.append(citem(10 * o + 8, "b1s4", shadow, follows=("obj", 10 * o)))
            items.append(citem(4, "copy", "copyrow", follows=("obj", 10 * o), kind="row"))
            recs.append(crec("c%d" % o, o, o, items))
        res = census.classify(recs)
        shared = [c for c in res["clusters"] if c["shared"]]
        self.assertEqual([(c["h"], len(c["outfits"])) for c in shared], [(0, 6)])   # NOT two clusters of 3
        for o in range(1, 7):
            self.assertEqual(cls(res, "c%d" % o, ("obj", 10 * o + 8)), "HEAD SET")
            self.assertEqual(cls(res, "c%d" % o, ("row", 4)), "HEAD SET")
            self.assertEqual(res["recipes"]["c%d" % o]["cluster"], 0)

    def test_core_threshold_two_outfit_key_is_outfit(self):
        recs = []
        for o in range(1, 7):
            items = [citem(10 * o, "b1s0", "face"), citem(10 * o + 1, "b17s0", "eye")]
            if o in (1, 2):
                items.append(citem(10 * o + 2, "b1s0", "k2"))
            if o in (3, 4, 5):
                items.append(citem(10 * o + 3, "b1s0", "k3"))
            recs.append(crec("t%d" % o, o, o, items))
        res = census.classify(recs)
        self.assertEqual(cls(res, "t1", ("obj", 12)), "OUTFIT")             # 2 outfits: NOT core
        self.assertIn("shared with COS 2", res["recipes"]["t1"]["classes"][("obj", 12)]["note"])
        for o in (3, 4, 5):
            self.assertEqual(cls(res, "t%d" % o, ("obj", 10 * o + 3)), "HEAD SET")   # 3 outfits: core
        self.assertEqual(res["histogram"], {2: 1, 3: 1, 6: 2})
        self.assertTrue(any("3 outfits" in s and "outside a cluster of at least 6" in s for s in res["controller"]))

    def test_underwear_equal_bodies_merged(self):
        a = [census.body_object(3, 0, 0, 10, "skin", (1.0, 2.0), ("T1",)), census.body_object(5, 2, 0, 20, "top", (3.0,), ("T2",))]
        b = [census.body_object(7, 0, 0, 10, "skin", (1.0 + 1e-6, 2.0), ("T1",)), census.body_object(9, 2, 0, 20, "top", (3.0,), ("T2",))]
        res = census.body_compare(a, b)
        self.assertEqual(res["summary"], "merge")
        self.assertEqual([(r["a"], r["b"], r["verdict"]) for r in res["rows"]], [(3, 7, "equal"), (5, 9, "equal")])

    def test_underwear_texture_vs_geometry(self):
        a = [census.body_object(3, 0, 0, 10, "skin", (1.0, 2.0), ("T1",)), census.body_object(5, 2, 0, 20, "top", (3.0,), ("T2",))]
        b = [census.body_object(3, 0, 0, 10, "skin", (1.0, 2.0), ("T9",)), census.body_object(5, 2, 0, 20, "top", (3.01,), ("T2",))]
        res = census.body_compare(a, b)
        self.assertEqual(res["summary"], "differs")
        self.assertEqual([r["verdict"] for r in res["rows"]], ["texture", "geometry"])   # NOT "both"

    def test_leon_glasses_colours_by_texture(self):
        rows = [{"asset": "leo03", "row": 0, "object": 34, "bone": 1, "vertices": 632, "texture": "A"},
                {"asset": "leo04", "row": 0, "object": 31, "bone": 1, "vertices": 632, "texture": "A"},
                {"asset": "leo06", "row": 1, "object": 30, "bone": 1, "vertices": 632, "texture": "B"},
                {"asset": "leo05", "row": 0, "object": 12, "bone": 5, "vertices": 40, "texture": "C"}]
        out = census.leon_glasses(rows, {"A": (20, 20, 20), "B": (200, 30, 30)}.get)
        self.assertEqual([(g["group"], g["colour"], [m["asset"] for m in g["members"]]) for g in out["groups"]],
                         [(1, (20, 20, 20), ["leo03", "leo04"]), (2, (200, 30, 30), ["leo06"])])
        self.assertEqual([r["asset"] for r in out["other"]], ["leo05"])


class HeadFixRound1Tests(unittest.TestCase):
    """Task 12a fix round 1 (ledger Q12a.16): chains follow the object they move, the moved-object word out of the
    chain key, normals out of the key, hidden bone-1 binds follow the hair, accessories by list, fitted variants, eyes
    never OUTFIT."""

    def test_detector_chain_moving_head_object(self):
        # bone-2 chain moving the head 0 (a candidate by what it moves), bone-2 chain moving body 3 (not), bone-1 chain
        # moving body 3 (a candidate by its bone; classed by what it moves, see test_chain_follows_moved_object_class)
        data = build_cat([(1, 0, 0), (0, 3, 0)], [("chain", 2, 0), ("chain", 2, 3), ("chain", 1, 3)])
        cat = heads.read_cat(data)
        self.assertEqual([(r["object"], r.get("moves")) for r in cat["rows"]],
                         [(0, "direct"), (3, "direct"), (3, "direct")])
        self.assertEqual(heads.candidates(cat)["rows"], [0, 2])

    def test_chain_item_masks_moved_object(self):
        # equal records except the moved object (0 vs 28, kas00 vs kas11's head number) and one with another float
        data = build_cat([(1, 0, 0), (1, 28, 0)], [("chain", 1, 0), ("chain", 1, 28), ("chain", 1, 0, 0.75)])
        cat = heads.read_cat(data)
        a, b, c = (census.chain_content(data, cat["directory"], r) for r in cat["rows"])
        self.assertEqual(a, b)                                   # NOT split by the object number
        self.assertIn(("moves", "direct"), a[0])
        self.assertEqual(a[0], c[0])
        self.assertNotEqual(a[1], c[1])                          # the float still counts
        self.assertGreater(census._dist(a[1], c[1]), census.EPS)

    def test_chain_follows_moved_object_class(self):
        recs = [crec("a%d" % o, o, o, [citem(10 * o, "b1s0", "face"), citem(10 * o + 1, "b17s0", "eye")])
                for o in (1, 2, 3)]
        recs[0]["items"] += [dict(citem(5, "chain1", "c1", kind="row"), drives=("obj", 10)),     # 1 outfit: OUTFIT alone
                             dict(citem(6, "chain1", "c2", kind="row"), drives=None)]            # moves a body object
        res = census.classify(recs, accessories={})
        self.assertEqual(cls(res, "a1", ("row", 5)), "HEAD SET")
        self.assertEqual(res["recipes"]["a1"]["classes"][("row", 5)]["h"], 0)
        self.assertEqual(cls(res, "a1", ("row", 6)), "OUTFIT")

    def test_straddling_reads_chain_moved_object(self):
        rows = [[5, "chain", 1, 27, None, None], [6, "chain", 1, None, None, None], [7, "copy", None, None, 0, 35]]
        klass = {("obj", 27): "HEAD SET", ("row", 5): "OUTFIT", ("obj", 0): "HEAD SET", ("obj", 35): "HEAD SET",
                 ("row", 7): "HEAD SET"}
        self.assertEqual([(s["row"], s["classes"]) for s in census.straddling(rows, klass)], [(5, ["HEAD SET", "OUTFIT"])])
        klass[("row", 5)] = "HEAD SET"
        self.assertEqual(census.straddling(rows, klass), [])

    def test_eyes_never_outfit(self):
        recs = [crec("a%d" % o, o, o, [citem(10 * o, "b1s0", "face"), citem(10 * o + 1, "b17s0", "eye")])
                for o in (1, 2, 3)]
        recs += [crec("m%d" % v, 4, 4 + v, [citem(40 + v, "b1s0", "face"), citem(41 + v, "b17s0", "eye4")])
                 for v in (0, 20)]                               # COS 19's case: own eyes in a MISMATCH outfit
        recs.append(crec("s5", 5, 5, [citem(50, "b1s0", "face"), citem(51, "b17s0", "eye"),
                                      citem(52, "b21s0", "eyeX")]))   # a 1-outfit eye in a SHARED recipe
        res = census.classify(recs, accessories={})
        self.assertEqual(res["recipes"]["m0"]["verdict"], "MISMATCH")
        self.assertEqual(cls(res, "m0", ("obj", 41)), "OWN HEAD")    # NOT OUTFIT
        self.assertEqual(cls(res, "m20", ("obj", 61)), "OWN HEAD")
        self.assertEqual(res["recipes"]["s5"]["verdict"], "SHARED")
        self.assertEqual(cls(res, "s5", ("obj", 52)), "VARIANT ITEM")  # NOT OUTFIT

    def test_fitted_variant_differs_only_in_chains(self):
        recs = []
        for o in range(1, 9):
            items = head_items(10 * o, "hair0")
            chain = "chainA" if o <= 4 else "chainB" if o <= 7 else "chainC"   # 4 outfits, 3 outfits, 1 outfit
            items.append(dict(citem(9, "chain1", chain, kind="row"), drives=("obj", 10 * o + 1)))
            recs.append(crec("f%d" % o, o, o, items))
        res = census.classify(recs, accessories={})
        rows = [(c["h"], c.get("variant"), c["outfits"]) for c in res["clusters"] if c["h"] is not None]
        self.assertEqual(rows, [(0, None, [1, 2, 3, 4]), (0, 1, [5, 6, 7]), (0, 2, [8])])   # NOT a second hairstyle
        for o in (5, 8):
            r = res["recipes"]["f%d" % o]
            self.assertEqual((r["verdict"], r["cluster"], r.get("variant")), ("FITTED VARIANT", 0, 1 if o == 5 else 2))
            self.assertEqual(cls(res, "f%d" % o, ("row", 9)), "HEAD SET")
        self.assertEqual(res["outfits"][8]["verdict"], "SHARED")
        # a cluster differing in a non-chain key is NOT a fitted variant
        recs2 = [crec("g%d" % o, o, o, head_items(10 * o, "hair0" if o <= 4 else "hair1")) for o in range(1, 8)]
        res2 = census.classify(recs2, accessories={})
        self.assertEqual([(c["h"], c.get("variant")) for c in res2["clusters"]], [(0, None), (1, None)])

    def test_accessory_list_outfit_out_of_key(self):
        recs = []
        for o in range(1, 7):
            items = [citem(10 * o, "b1s0", "face"), citem(10 * o + 1, "b17s0", "eye")]
            if o <= 3:
                items.append(citem(10 * o + 2, "b1s0", "acc"))                    # 3 outfits: core without the list
            recs.append(crec("x%d" % o, o, o, items))
        listed = {("x%d" % o, 10 * o + 2): "test accessory" for o in (1, 2, 3)}
        res = census.classify(recs, accessories=listed)
        self.assertEqual([(c["h"], len(c["outfits"])) for c in res["clusters"]], [(0, 6)])
        self.assertEqual(cls(res, "x1", ("obj", 12)), "OUTFIT")
        self.assertIn("test accessory", res["recipes"]["x1"]["classes"][("obj", 12)]["note"])
        res = census.classify(recs, accessories={})
        self.assertEqual(len([c for c in res["clusters"] if c["h"] is not None]), 2)   # the list is what joins them
        self.assertIn(("kas08", 15), census.ACCESSORIES)
        self.assertIn(("lei29", 13), census.ACCESSORIES)

    def test_normals_out_of_key(self):
        # two vertices of (position 3, normal 3, uv 2): the normal columns 3-5 come out of the content
        words = (1.0, 2.0, 3.0, 0.0, 1.0, 0.0, 0.25, 0.5, 4.0, 5.0, 6.0, 0.0, 0.0, 1.0, 0.75, 1.0)
        keep, normals = census.stream_floats(words, 8, {3, 4, 5})
        self.assertEqual(keep, [1.0, 2.0, 3.0, 0.25, 0.5, 4.0, 5.0, 6.0, 0.75, 1.0])
        self.assertEqual(normals, [0.0, 1.0, 0.0, 0.0, 0.0, 1.0])
        recs = []
        for o in (1, 2, 3):
            face = citem(10 * o, "b1s0", "face")
            face["normals"] = (0.0, 1.0, 0.04 * (o - 1) / 2)                    # neck-seam shading differs by outfit
            recs.append(crec("n%d" % o, o, o, [face, citem(10 * o + 1, "b17s0", "eye")]))
        res = census.classify(recs, accessories={})
        cl = [c for c in res["clusters"] if c["h"] is not None]
        self.assertEqual(len(cl), 1)
        self.assertAlmostEqual(cl[0].get("normal_max", -1), 0.04, delta=1e-12)

    def test_hidden_section_bone1_follows_hair(self):
        # head-and-hair 4 is the larger bone-1 object of section 0 (2760 v) and 0 the smaller (134 v): "largest", not
        # "first"; 39 is a hidden bone-1 bind with no copy row (Lei Fang's K19); 35 a copy destination of 0.
        data = build_cat([(1, 0, 0), (1, 4, 0), (17, 1, 0), (1, 39, 4), (1, 35, 4)], [("copy", 0, 35), ("chain", 1, 4)])
        cat = heads.read_cat(data)
        f = census.follows_of(cat, heads.candidates(cat), {0: 134, 4: 2760, 1: 242, 39: 304, 35: 315})
        self.assertEqual(f["follows"].get(("obj", 39)), ("obj", 4))
        self.assertEqual(f["follows"].get(("obj", 35)), ("obj", 0))  # the copy rule wins for a copy destination
        self.assertEqual(f["follows"].get(("row", 0)), ("obj", 0))
        self.assertEqual(f["drives"].get(("row", 1)), ("obj", 4))


# ---------------------------------------------------------------- Task 12b: cuts, the plan object, eyes, the pivot route
def sha1(data):
    return hashlib.sha1(data).hexdigest()


def u32(data, at):
    return struct.unpack_from(">I", data, at)[0]


def poke(data, at, new):
    """data with len(new) bytes at `at` replaced (one in-place change; the size never changes)."""
    out = bytes(data[:at]) + bytes(new) + bytes(data[at + len(new):])
    assert len(out) == len(data)
    return out


def rcat(body, hair, glasses=None, mpv="default", layer=None):
    """A converted recipe's runtime .cat (Task 12b fixtures). Each value carries one property (#0869): face 0 on bone 1,
    eyes 1/2 on bones 17/21 (the eye bones a part keeps), the hair object `hair` (60+) on bone 1 (it names the
    hairstyle), one body object `body` (11-59, a new number per recipe so every body cut has its own bytes) on bone 0.
    Row 0 = a bone-1 chain moving the hair (a head row), row 1 = a bone-0 chain moving the body object (a body row);
    `glasses` adds row 2 = the knock-off record drawing object 34 on bone 1 (Leon's glasses); "row" = drawn only
    through that row, as the real leo03/04/06 cats do (review M5), "bound" = also a 0x90 bind of 34.
    mpv (build_cat's): default = the five morph records, each value one property: hands (0, 1) and bust (4) on the
    recipe's own body object, the face records 2 on object 0 (the face) and 3 on 1 (the eyes); with glasses record 4
    is absent ("XXXX.").
    layer (fix 2 Task 3): an object number (90+) drawn only by a tag-3 row on bone 1 (the hair layer), inserted as row
    1, BEFORE the body chain (now row 2), as the real cats hold it mid-directory: a directory truncated at the layer row
    differs from the layer row removed. None (the default) keeps today's bytes."""
    binds = [(1, 0, 0), (17, 1, 0), (21, 2, 0), (1, hair, 0), (0, body, 0)]
    rows = [("chain", 1, hair), ("chain", 0, body)]
    if layer is not None:
        rows.insert(1, ("rigid", layer, 1))
    if glasses:
        if glasses == "bound":
            binds.append((1, 34, 0))
        rows.append(("knock", 34, 1))
    if mpv == "default":
        mpv = [body, body, 0, 1, None if glasses else body]
    return build_cat(binds, rows, mpv=mpv)


# Synthetic pivot rows (review I3): binary fractions 1/16, 1/8, 3/32 (exact in float32, x negated for bone 21), chosen
# to be no character's DOA2U xbe row and no rig.json dimension (checked against the 25 rows printed in the Task 12b
# Step 0 probe, np_runs/d2u2/t12/b/step0/p0.out; no game value is written here).
LEON_PIVOTS = ((0.0625, 0.125, 0.09375), (-0.0625, 0.125, 0.09375))


class PlanWorld:
    """A format-2 head table plus converted recipes for split.plan_character, built from rcat() cats."""

    def __init__(self, tmp, character):
        self.tmp, self.c, self.n = tmp, character, 10
        os.makedirs(tmp, exist_ok=True)
        self.table = {"format": 2, "recipes": {}, "outfits": {str(character): {}}, "hairstyles": {str(character): []}}
        self.recipes = {}

    def add(self, asset, hair=60, cos=1, route=None, cat=None, tpr=None, classes=None, verdict="SHARED", knock=None,
            table_cat=None, glasses=False, layer=None):
        """One converted recipe; the table entry is made from `table_cat` (default: the cat itself), so a different
        table_cat makes heads.apply() answer 'own-head'. layer: rcat's (a hair layer row at index 1)."""
        route = route or ("pivot" if self.c in split.PIVOT_CHARACTERS else "editor")
        self.n += 1
        data = cat if cat is not None else rcat(self.n, hair, glasses, layer=layer)
        tpr_path = os.path.join(self.tmp, "%s-%s.tpr" % (asset, route))
        with open(tpr_path, "wb") as f:
            f.write(tpr if tpr is not None else ("tpr %s %s" % (asset, route)).encode())
        surface = os.path.join(self.tmp, "%s-%s-surface.bin" % (asset, route))
        with open(surface, "wb") as f:
            f.write(b"surface")
        self.recipes[(asset, route)] = {"tpr": tpr_path, "cat": data, "files": {"runtime/doa2u-surface.bin": surface}}
        ref = data if table_cat is None else table_cat
        if asset not in self.table["recipes"]:
            try:
                c = heads.candidates(heads.read_cat(ref))
                cand = {"objects": sorted(c["objects"]), "rows": c["rows"]}
            except ValueError:
                cand = {"objects": [], "rows": []}
            entry = {"character": self.c, "cos": cos, "cat_sha256": sha256(ref), "candidates": cand, "verdict": verdict}
            if knock is not None:
                entry["knock_off"] = knock
            else:
                entry["classes"] = classes or {"HEAD SET": {"objects": sorted([0, 1, 2, hair]), "rows": [0]},
                                               "OUTFIT": {"objects": [self.n], "rows": [1]}}
            self.table["recipes"][asset] = entry
        return data

    def outfit(self, cos, slots, groups, verdict="SHARED"):
        self.table["outfits"][str(self.c)][str(cos)] = {
            "verdict": verdict, "slots": {str(s): a for s, a in slots.items()},
            "underwear": [{"body": g[0], "recipes": list(g[1])} for g in groups]}

    def hair(self, h, source, outfits, hair, variant=None, rows=None):
        """rows: the part's head-set rows (default [0]; fix 2 Task 3 passes [0, 1] so the part keeps a layer row)."""
        self.table["hairstyles"][str(self.c)].append({"h": h, "variant": variant, "source": source, "outfits": outfits,
                                                      "recipes": [source], "objects": sorted([0, 1, 2, hair]),
                                                      "rows": [0] if rows is None else list(rows)})

    def standard(self, broken=()):
        """Hairstyles h0 = k00 (also outfit 1's body: one package), h1 = k20, h2 = k40, h1 fitted variant 1 = k22 for
        outfit 3 only; outfit 1 slots k00/k21, outfit 3 slots k02/k23. `broken` part sources get a cat the cut cannot
        walk while their table entry still matches it (apply 'table', cut fails)."""
        for asset, hair in (("k00", 60), ("k20", 61), ("k40", 62), ("k22", 63)):
            if asset in broken:
                junk = b"\x00" * 40
                self.add(asset, hair, cat=junk, classes={"HEAD SET": {"objects": [0, 1, 2, hair], "rows": [0]}})
            else:
                self.add(asset, hair)
        self.add("k21", 61)
        self.add("k02", 60, cos=3)
        self.add("k23", 63, cos=3)
        self.outfit(1, {0: "k00", 1: "k21"}, [("k00", ["k00", "k21"])])
        self.outfit(3, {0: "k02", 1: "k23"}, [("k02", ["k02", "k23"])])
        self.hair(0, "k00", [1, 3], 60)
        self.hair(1, "k20", [1], 61)
        self.hair(2, "k40", [1, 3], 62)
        self.hair(1, "k22", [3], 63, variant=1)

    def leon(self, bound=False):
        """Leon: L0 (COS 1, no glasses), L1 (COS 2, glasses group 2), L2 (COS 3, group 1), L3 (COS 4, group 1): group
        order differs from COS order, and group 1 has two members (one part). Bodies: pivot route; L1-L3 also have an
        editor-route conversion whose tpr bytes differ (the glasses parts' source). Glasses drawn only through their
        knock-off row (the real shape), or also bound when `bound`."""
        self.table.pop("outfits")
        self.table.pop("hairstyles")
        for i, group in enumerate((None, 2, 1, 1)):
            asset = "L%d" % i
            knock = [] if group is None else [{"group": group, "object": 34, "row": 2}]
            data = self.add(asset, 60, cos=i + 1, route="pivot", knock=knock, verdict="LEON",
                            glasses=None if group is None else ("bound" if bound else "row"))
            if group is not None:
                self.add(asset, 60, cos=i + 1, route="editor", cat=data, knock=knock, verdict="LEON")

    def plan(self, marks=None, pivots=None, layer_cuts=None, neck_row=None):
        """layer_cuts, neck_row: passed only when given, so every older call is the call it always was."""
        kw = {} if layer_cuts is None else {"layer_cuts": layer_cuts}
        if neck_row is not None:
            kw["neck_row"] = neck_row
        return split.plan_character(self.table, self.c, self.recipes, marks or {}, pivots=pivots,
                                    out_dir=os.path.join(self.tmp, "out"), **kw)


def outfit_of(plan, cos):
    found = [o for o in plan["outfits"] if o["cos"] == cos]
    assert len(found) == 1, (cos, [o["cos"] for o in plan["outfits"]])
    return found[0]


def rows_of(plan, cos):
    parts = {p["id"]: p for p in plan["parts"]}
    return [pid if pid == "none" else (parts[pid]["role"], parts[pid]["source"], parts[pid]["variant"])
            for pid in outfit_of(plan, cos)["parts"]]


def report_has(plan, outfit, recipe, text):
    return any(r["outfit"] == outfit and r["recipe"] == recipe and text in r["reason"] for r in plan["report"])


class SplitPlanTests(TempCase):
    def test_split_size_unchanged(self):
        cat = build_cat(HEAD_CAT_BINDS, HEAD_CAT_ROWS)
        head, hrows = [0, 1, 2, 31, 35], [0, 2, 4]
        body, part = split.body_cat(cat, head, hrows), split.part_cat(cat, head, hrows)
        self.assertEqual((len(body), len(part)), (len(cat), len(cat)))
        b, p = heads.read_cat(body), heads.read_cat(part)
        self.assertEqual(sorted(o for _, o, _ in b["binds"]), [3, 5, 6, 7, 8, 9, 34])   # NOT the head kept
        self.assertEqual(sorted(o for _, o, _ in p["binds"]), [0, 1, 2, 35])            # 31 is drawn by its rigid row
        self.assertEqual([r["kind"] for r in b["rows"]], ["chain", "rigid", "copy", "tag2"])
        self.assertEqual([r["kind"] for r in p["rows"]], ["chain", "rigid", "copy"])
        self.assertIn(0x300, b["settings"])        # the body keeps the twist setting, the part drops it
        self.assertNotIn(0x300, p["settings"])
        self.assertEqual(split.body_cat(cat, [], []), cat)   # nothing dropped: byte-equal to the source
        self.assertIs(census.cut, split.cut)                  # the cut moved; census uses split's
        with self.assertRaises(ValueError):
            split.part_cat(b"\x00" * 40, [0], [0])

    def test_table_format_1_refused(self):
        w = PlanWorld(self.tmp, 5)
        w.standard()
        for bad in (1, "2", None):
            w.table["format"] = bad
            with self.assertRaisesRegex(ValueError, r"head table format %s: this importer reads format 2" % re.escape(repr(bad))):
                split.plan_character(w.table, 5, w.recipes, {}, out_dir=os.path.join(self.tmp, "out"))
        w.table["format"] = 2
        heads.check_table(w.table)
        with open(os.path.join(PACKAGE_DIR, "data", "head_sets.json"), encoding="utf-8") as f:
            shipped = json.load(f)
        self.assertEqual(shipped["format"], 2)   # census.py report writes format 2 (the regenerated table)
        heads.check_table(shipped)

    def test_census_mismatch_makes_original_row(self):
        w = PlanWorld(self.tmp, 5)
        w.standard()
        # MISMATCH v0 carries OWN HEAD + OUTFIT and NO HEAD SET, as the shipped table's five MISMATCH recipes do
        # (property: the own head is found by class OWN HEAD); m2 (slot 2) has another own head (objects differ).
        m0 = w.add("m0", 64, cos=13, verdict="MISMATCH",
                   classes={"OWN HEAD": {"objects": [0, 1, 2, 64], "rows": [0]}, "OUTFIT": {"objects": [w.n + 1], "rows": [1]}})
        w.add("m2", 65, cos=13, verdict="MISMATCH",
              classes={"OWN HEAD": {"objects": [0, 1, 2, 65], "rows": [0]}, "OUTFIT": {"objects": [w.n + 1], "rows": [1]}})
        w.outfit(13, {0: "m0", 1: "m0", 2: "m2"}, [("m0", ["m0", "m2"])], verdict="MISMATCH")
        plan, blobs = w.plan()
        self.assertEqual(rows_of(plan, 13), [("original", "m0", None), ("hair", "k00", None), ("hair", "k20", None),
                                             ("hair", "k40", None)])
        own = next(p for p in plan["parts"] if p["role"] == "original")
        self.assertEqual((own["objects"], own["rows"]), ([0, 1, 2, 64], [0]))
        self.assertEqual(own["cat_sha1"], sha1(split.part_cat(m0, [0, 1, 2, 64], [0])))
        o = outfit_of(plan, 13)
        self.assertEqual((o["U"], [b["cut"] for b in o["bodies"]]), (1, ["body"]))
        self.assertEqual(o["bodies"][0]["cat_sha1"],
                         sha1(split.body_cat(m0, [0, 1, 2, 64], [0], keep_records=split.BODY_RECORDS)))
        self.assertTrue(report_has(plan, 13, "m2", "own head not offered: v0 only"), plan["report"])
        self.assertEqual(split.morph_pattern(blobs[own["cat"]]), "..XX.")              # the own head: face records
        self.assertEqual(split.morph_pattern(blobs[o["bodies"][0]["cat"]]), "XX..X")   # the body: hands + bust

    def test_shipped_kasumi_c13_santa_hat(self):
        """Kasumi DOA2U COS 13 (Santa outfit): the bone-1 Santa hat pom-pom belongs to OWN HEAD (not OUTFIT, so it
        never floats behind hatless hairstyles on kas12-body), and her two ribbon hairstyles (h2 LOW_PONYTAIL = kas52,
        h3 BRAIDED_PONYTAIL = kas72) are shipped as COS 13 fitted variants keeping the Santa hat and pom-pom."""
        with open(os.path.join(PACKAGE_DIR, "data", "head_sets.json"), encoding="utf-8") as f:
            shipped = json.load(f)
        heads.check_table(shipped)
        # 1. OUTFIT keeps only obj 15 (neck fur collar); pom-pom objects/rows are in OWN HEAD on all 3 COS 13 recipes.
        for asset, pom_objs, pom_rows in (("kas12", (31, 32), (17, 18)),
                                          ("kas52", (32, 33), (11, 12)),
                                          ("kas72", (32, 33), (10, 11))):
            cl = shipped["recipes"][asset]["classes"]
            self.assertEqual(cl["OUTFIT"], {"objects": [15], "rows": []})
            for o in pom_objs:
                self.assertIn(o, cl["OWN HEAD"]["objects"])
            for r in pom_rows:
                self.assertIn(r, cl["OWN HEAD"]["rows"])
        # 2. kas52 (h2v1) and kas72 (h3v2) are shipped fitted hairstyle variants for COS 13 and editor_sources.
        hs5 = {e["source"]: e for e in shipped["hairstyles"]["5"]}
        self.assertEqual((hs5["kas52"]["h"], hs5["kas52"]["variant"], hs5["kas52"]["outfits"]), (2, 1, [13]))
        self.assertEqual((hs5["kas72"]["h"], hs5["kas72"]["variant"], hs5["kas72"]["outfits"]), (3, 2, [13]))
        self.assertEqual(hs5["kas52"]["objects"], shipped["recipes"]["kas52"]["classes"]["OWN HEAD"]["objects"])
        self.assertEqual(hs5["kas52"]["rows"], shipped["recipes"]["kas52"]["classes"]["OWN HEAD"]["rows"])
        self.assertEqual(hs5["kas72"]["objects"], shipped["recipes"]["kas72"]["classes"]["OWN HEAD"]["objects"])
        self.assertEqual(hs5["kas72"]["rows"], shipped["recipes"]["kas72"]["classes"]["OWN HEAD"]["rows"])
        ed_srcs = split.editor_sources(shipped)
        self.assertIn("kas52", ed_srcs)
        self.assertIn("kas72", ed_srcs)
        # 3. Planning a COS 13 mismatch outfit with fitted h2v1/h3v2 emits ORIGINAL + h0 + h1 + h2v1 + h3v2,
        #    keeps only the collar (obj 15) on the body, and does not report kas52/kas72 as "own head not offered".
        w = PlanWorld(self.tmp, 5)
        w.standard()
        cat12 = w.add("kas12", 64, cos=13, verdict="MISMATCH",
                      classes={"OWN HEAD": {"objects": [0, 1, 2, 64], "rows": [0]},
                               "OUTFIT": {"objects": [w.n + 1], "rows": [1]}})
        w.add("kas52", 65, cos=13, verdict="MISMATCH",
              classes={"OWN HEAD": {"objects": [0, 1, 2, 65], "rows": [0]},
                       "OUTFIT": {"objects": [w.n + 1], "rows": [1]}})
        w.add("kas72", 66, cos=13, verdict="MISMATCH",
              classes={"OWN HEAD": {"objects": [0, 1, 2, 66], "rows": [0]},
                       "OUTFIT": {"objects": [w.n + 1], "rows": [1]}})
        w.table["hairstyles"]["5"].append({"h": 2, "variant": 1, "source": "kas52", "outfits": [13],
                                           "objects": [0, 1, 2, 65], "rows": [0]})
        w.outfit(13, {0: "kas12", 1: "kas12", 2: "kas52", 3: "kas72"}, [("kas12", ["kas12", "kas52", "kas72"])],
                 verdict="MISMATCH")
        plan, _ = w.plan()
        self.assertEqual(rows_of(plan, 13), [("original", "kas12", None), ("hair", "k00", None),
                                             ("hair", "k20", None), ("hair", "kas52", 1)])
        self.assertEqual(outfit_of(plan, 13)["bodies"][0]["cat_sha1"],
                         sha1(split.body_cat(cat12, [0, 1, 2, 64], [0], keep_records=split.BODY_RECORDS)))
        self.assertFalse(report_has(plan, 13, "kas52", "own head not offered"), plan["report"])
        self.assertTrue(report_has(plan, 13, "kas72", "own head not offered"), plan["report"])

    def underwear_world(self):
        w = PlanWorld(self.tmp, 5)
        w.standard()
        for a in ("b9", "b5", "b7", "b8"):
            w.add(a, 60, cos=5)
        # slots: b9 = 0 and 3 (one merged group), b5 = 1, b7 = 2. The table lists the groups out of slot order and the
        # body names sort another way: by lowest slot = b9, b5, b7; NOT b5, b9, b7 (list order), NOT b5, b7, b9 (names).
        w.outfit(5, {0: "b9", 1: "b5", 2: "b7", 3: "b8"}, [("b5", ["b5"]), ("b9", ["b8", "b9"]), ("b7", ["b7"])])
        return w

    def test_merged_underwear_keeps_button_order(self):
        plan, _ = self.underwear_world().plan()
        o = outfit_of(plan, 5)
        self.assertEqual((o["U"], [b["recipe"] for b in o["bodies"]]), (3, ["b9", "b5", "b7"]))
        self.assertEqual([b["cut"] for b in o["bodies"]], ["body"] * 3)

    def test_underwear_equal_bodies_merged(self):
        w = PlanWorld(self.tmp, 5)
        w.standard()
        e0 = w.add("e0", 60, cos=6, tpr=b"same tpr")
        w.add("e1", 60, cos=6, cat=e0, tpr=b"same tpr")       # cut .cat and .tpr equal body 0's -> default
        w.add("e2", 60, cos=6, cat=e0, tpr=b"other tpr")      # same .cat, other .tpr -> a body of its own
        w.outfit(6, {0: "e0", 1: "e1", 2: "e2"}, [("e0", ["e0"]), ("e1", ["e1"]), ("e2", ["e2"])])
        plan, _ = w.plan()
        o = outfit_of(plan, 6)
        self.assertEqual((o["U"], [b["cut"] for b in o["bodies"]]), (3, ["body", "default", "body"]))
        self.assertTrue(report_has(plan, 6, "e1", "equal to body 0"), plan["report"])

    def test_underwear_body_failed_button_falls_back(self):
        w = PlanWorld(self.tmp, 5)
        w.standard()
        w.add("f0", 60, cos=7)
        w.add("f1", 60, cos=7, cat=b"\x00" * 40, classes={"HEAD SET": {"objects": [0, 1, 2, 60], "rows": [0]}})
        w.outfit(7, {0: "f0", 1: "f1"}, [("f0", ["f0"]), ("f1", ["f1"])])
        plan, _ = w.plan()
        o = outfit_of(plan, 7)
        self.assertEqual((o["U"], [b["cut"] for b in o["bodies"]]), (2, ["body", "default"]))
        self.assertEqual(rows_of(plan, 7), [("hair", "k00", None), ("hair", "k20", None), ("hair", "k40", None)])
        self.assertTrue(report_has(plan, 7, "f1", "cut failed"), plan["report"])

    def test_marked_outfit_single_row(self):
        w = self.underwear_world()
        plan, blobs = w.plan(marks={"5": [5], "12": [5]})
        o = outfit_of(plan, 5)
        self.assertEqual((o["U"], o["parts"]), (3, ["none"]))               # NOT U = 1 (that is fallback (i))
        self.assertEqual([(b["recipe"], b["cut"]) for b in o["bodies"]], [("b9", "whole"), ("b5", "whole"), ("b7", "whole")])
        self.assertEqual(o["bodies"][1]["cat_sha1"], sha1(w.recipes[("b5", "editor")]["cat"]))
        self.assertEqual(blobs[o["bodies"][1]["cat"]], w.recipes[("b5", "editor")]["cat"])
        self.assertEqual(len(rows_of(plan, 1)), 3)                          # an unmarked outfit keeps its rows
        self.assertTrue(report_has(plan, 5, None, "no hairstyle choice"), plan["report"])
        # Leon too (fix round 1, review I2): a marked COS keeps its own glasses: parts none, body whole
        lw = PlanWorld(os.path.join(self.tmp, "leon"), 8)
        lw.leon()
        plan, blobs = lw.plan(marks={"8": [2], "5": [3]}, pivots=LEON_PIVOTS)
        o = outfit_of(plan, 2)
        self.assertEqual((o["U"], o["parts"], [(b["recipe"], b["cut"]) for b in o["bodies"]]),
                         (1, ["none"], [("L1", "whole")]))
        self.assertEqual(blobs[o["bodies"][0]["cat"]], lw.recipes[("L1", "pivot")]["cat"])
        self.assertEqual(outfit_of(plan, 3)["parts"], ["none", "g1", "g2"])   # "5": [3] is Kasumi's, not Leon's
        self.assertTrue(report_has(plan, 2, None, "no hairstyle choice"), plan["report"])

    def test_body0_cut_failure_one_costume(self):
        """Ruling 3 (review M1): body 0's cut fails -> the outfit is one costume, v0 whole (no default for body 0)."""
        w = PlanWorld(self.tmp, 5)
        w.standard()
        junk = b"\x00" * 40
        w.add("z0", 60, cos=8, cat=junk, classes={"HEAD SET": {"objects": [0, 1, 2, 60], "rows": [0]}})
        w.add("z1", 60, cos=8)
        w.outfit(8, {0: "z0", 1: "z1"}, [("z0", ["z0"]), ("z1", ["z1"])])
        plan, blobs = w.plan()
        o = outfit_of(plan, 8)
        self.assertEqual((o["U"], o["parts"], [(b["recipe"], b["cut"]) for b in o["bodies"]]),
                         (1, ["none"], [("z0", "whole")]))
        self.assertTrue(report_has(plan, 8, "z0", "body 0 z0: cut failed"), plan["report"])

    def test_own_head_uncuttable_one_costume(self):
        """Q12b.4 last sentence (review M1): a MISMATCH v0 with no HEAD SET / OWN HEAD objects, or whose own-head cut
        fails, makes the outfit one costume."""
        w = PlanWorld(self.tmp, 5)
        w.standard()
        w.add("n0", 64, cos=13, verdict="MISMATCH", classes={"OUTFIT": {"objects": [0, 1, 2, 64], "rows": [0]}})
        w.outfit(13, {0: "n0"}, [("n0", ["n0"])], verdict="MISMATCH")
        w.add("j0", 65, cos=19, verdict="MISMATCH", cat=b"\x00" * 40,
              classes={"OWN HEAD": {"objects": [0, 1, 2, 65], "rows": [0]}})
        w.outfit(19, {0: "j0"}, [("j0", ["j0"])], verdict="MISMATCH")
        plan, _ = w.plan()
        for cos, asset, why in ((13, "n0", "no HEAD SET or OWN HEAD objects"), (19, "j0", "part cut failed")):
            o = outfit_of(plan, cos)
            self.assertEqual((o["U"], o["parts"], [(b["recipe"], b["cut"]) for b in o["bodies"]]),
                             (1, ["none"], [(asset, "whole")]))
            self.assertTrue(report_has(plan, cos, asset, why), plan["report"])
        self.assertFalse([p for p in plan["parts"] if p["role"] == "original"])

    def test_eyes_refused_editor_route_bodies(self):
        """Ruling 7 (review M1): pivot rows refused -> bodies from the editor-route conversions, no eyes file; a body
        with no editor-route conversion (L0 here) is left out with the reason named."""
        for pivots, why in ((None, "no pivot rows"), (((0.6, 0.1, 0.1), (-0.6, 0.1, 0.1)), "outside")):
            w = PlanWorld(os.path.join(self.tmp, str(why)), 8)
            w.leon()
            plan, blobs = w.plan(pivots=pivots)
            self.assertTrue(any(r["grain"] == "eyes" and why in r["reason"] and "editor-route" in r["reason"]
                                for r in plan["report"]), plan["report"])
            self.assertEqual([o["cos"] for o in plan["outfits"]], [2, 3, 4])
            for o in plan["outfits"]:
                b = o["bodies"][0]
                self.assertEqual((b["route"], b["eyes"], b["tpr"]),
                                 ("editor", None, w.recipes[(b["recipe"], "editor")]["tpr"]))
            self.assertFalse([p for p in plan["packages"] if "eyes" in p["roles"]])
            self.assertFalse([n for n in blobs if "eye" in os.path.basename(n)])
            self.assertTrue(report_has(plan, 1, "L0", "no editor-route conversion"), plan["report"])

    def test_plan_paths_absolute(self):
        """Review M2: every path the plan names is absolute; the written files lie in plan['folder']."""
        for c, build in ((5, "underwear_world"), (8, "leon")):
            if c == 5:
                w = self.underwear_world()
            else:
                w = PlanWorld(os.path.join(self.tmp, "leon"), 8)
                w.leon()
            plan, blobs = w.plan(pivots=LEON_PIVOTS)
            paths = [plan["folder"]] + [p[k] for p in plan["parts"] for k in ("tpr", "cat")]
            paths += [b[k] for o in plan["outfits"] for b in o["bodies"] for k in ("tpr", "cat", "eyes") if b[k]]
            paths += [p["tpr"] for p in plan["packages"]] + [v for p in plan["packages"] for v in p["roles"].values()]
            self.assertTrue(len(paths) > 10, (build, len(paths)))
            self.assertEqual([p for p in paths if not os.path.isabs(p)], [], build)
            self.assertEqual(sorted(blobs), sorted(set(b[k] for o in plan["outfits"] for b in o["bodies"]
                                                       for k in ("cat", "eyes") if b[k]) |
                                                   {p["cat"] for p in plan["parts"]}))
            path = split.write_plan(plan, blobs, plan["folder"])
            self.assertTrue(all(os.path.isfile(p) for p in blobs) and os.path.isfile(path))

    def test_apply_fail_outfit_one_whole_costume(self):
        w = PlanWorld(self.tmp, 5)
        w.standard()
        w.table["recipes"]["k21"]["candidates"]["objects"].append(99)   # k21 (outfit 1 slot 1) no longer matches
        w.table["recipes"]["k21"]["cat_sha256"] = "0" * 64
        plan, blobs = w.plan()
        o = outfit_of(plan, 1)
        self.assertEqual((o["U"], o["parts"]), (1, ["none"]))
        self.assertEqual([(b["recipe"], b["cut"]) for b in o["bodies"]], [("k00", "whole")])
        self.assertEqual(o["bodies"][0]["cat_sha1"], sha1(w.recipes[("k00", "editor")]["cat"]))
        self.assertTrue(report_has(plan, 1, "k21", "candidate objects"), plan["report"])
        self.assertEqual(len(rows_of(plan, 3)), 3)                          # outfit 3 is untouched

    def test_part_failed_rows_shrink(self):
        w = PlanWorld(self.tmp, 5)
        w.standard(broken=("k20",))      # base h1 fails: h1 (and its fitted variant k22) leave every outfit
        plan, _ = w.plan()
        self.assertEqual(rows_of(plan, 1), [("hair", "k00", None), ("hair", "k40", None)])
        self.assertEqual(rows_of(plan, 3), [("hair", "k00", None), ("hair", "k40", None)])
        self.assertTrue(report_has(plan, None, "k20", "cut failed"), plan["report"])
        w2 = PlanWorld(os.path.join(self.tmp, "w2"), 5)
        w2.standard(broken=("k22",))     # only the fitted variant fails: outfit 3 loses h1 (no base k20 there)
        plan, _ = w2.plan()
        self.assertEqual(rows_of(plan, 1), [("hair", "k00", None), ("hair", "k20", None), ("hair", "k40", None)])
        self.assertEqual(rows_of(plan, 3), [("hair", "k00", None), ("hair", "k40", None)])
        self.assertTrue(report_has(plan, None, "k22", "cut failed"), plan["report"])

    def test_part_and_body_share_tpr_one_package(self):
        w = PlanWorld(self.tmp, 5)
        w.standard()
        plan, _ = w.plan()
        k00 = w.recipes[("k00", "editor")]["tpr"]
        body = outfit_of(plan, 1)["bodies"][0]
        part = next(p for p in plan["parts"] if p["source"] == "k00")
        self.assertEqual((body["tpr"], part["tpr"]), (k00, k00))
        self.assertEqual([p["tpr"] for p in plan["packages"]].count(k00), 1)
        self.assertEqual(len(plan["packages"]), len({p["tpr"] for p in plan["packages"]}))
        pkg = next(p for p in plan["packages"] if p["tpr"] == k00)
        self.assertEqual((pkg["route"], sorted(pkg["roles"])), ("editor", ["surface"]))
        self.assertEqual((body["tpr_sha1"], body["tpr_size"]), (sha1(b"tpr k00 editor"), len(b"tpr k00 editor")))

    def test_fitted_variant_replaces_base_row_for_its_outfits(self):
        w = PlanWorld(self.tmp, 5)
        w.standard()
        plan, _ = w.plan()
        self.assertEqual(rows_of(plan, 1), [("hair", "k00", None), ("hair", "k20", None), ("hair", "k40", None)])
        self.assertEqual(rows_of(plan, 3), [("hair", "k00", None), ("hair", "k22", 1), ("hair", "k40", None)])
        self.assertEqual(sorted(((p["h"], p["variant"]) for p in plan["parts"]), key=lambda x: (x[0], x[1] or 0)),
                         [(0, None), (1, None), (1, 1), (2, None)])

    def test_leon_glasses_colours_by_texture(self):
        for bound in (False, True):   # the real shape (row only, review M5) and a bound variant
            with self.subTest(bound=bound):
                self.leon_glasses(bound)

    def leon_glasses(self, bound):
        w = PlanWorld(os.path.join(self.tmp, "b%d" % bound), 8)
        w.leon(bound=bound)
        plan, blobs = w.plan(pivots=LEON_PIVOTS)
        gcat = heads.read_cat(blobs[next(p for p in plan["parts"] if p["role"] == "glasses")["cat"]])
        self.assertEqual([r["kind"] for r in gcat["rows"]], ["knock"])          # the part keeps the knock-off row
        self.assertEqual([o for _, o, _ in gcat["binds"]], [34] if bound else [])
        glasses = [p for p in plan["parts"] if p["role"] == "glasses"]
        self.assertEqual([p["source"] for p in glasses], ["L2", "L1"])    # group 1, group 2 (NOT COS order L1, L2)
        for cos in (1, 2, 3, 4):
            self.assertEqual(rows_of(plan, cos), ["none", ("glasses", "L2", None), ("glasses", "L1", None)])
            self.assertEqual(outfit_of(plan, cos)["U"], 1)
        g = glasses[0]
        self.assertEqual((g["objects"], g["rows"]), ([34], [2]))
        l1 = heads.read_cat(blobs[outfit_of(plan, 2)["bodies"][0]["cat"]])
        self.assertNotIn(34, [o for _, o, _ in l1["binds"]])              # the body of a glasses outfit drops them
        self.assertNotIn("knock", [r["kind"] for r in l1["rows"]])
        l0 = outfit_of(plan, 1)["bodies"][0]
        self.assertEqual((l0["cut"], blobs[l0["cat"]]), ("body", w.recipes[("L0", "pivot")]["cat"]))

    def test_glasses_part_tpr_from_editor_route(self):
        w = PlanWorld(self.tmp, 8)
        w.leon()
        plan, _ = w.plan(pivots=LEON_PIVOTS)
        for p in plan["parts"]:
            self.assertEqual(p["tpr"], w.recipes[(p["source"], "editor")]["tpr"])
        for cos, asset in ((2, "L1"), (3, "L2")):
            self.assertEqual(outfit_of(plan, cos)["bodies"][0]["tpr"], w.recipes[(asset, "pivot")]["tpr"])
        pk = {p["tpr"]: p for p in plan["packages"]}
        for p in plan["parts"]:
            self.assertEqual((pk[p["tpr"]]["route"], "eyes" in pk[p["tpr"]]["roles"]), ("editor", False))
        for o in plan["outfits"]:
            self.assertEqual((pk[o["bodies"][0]["tpr"]]["route"], "eyes" in pk[o["bodies"][0]["tpr"]]["roles"]),
                             ("pivot", True))

    def test_eyes_file_bytes(self):
        data = split.eyes_file(8, (0.5, -0.25, 0.125), (-0.5, 0.25, 0.0))
        # D2EYE1, character, eye 17 x y z then eye 21 x y z as float32 LE (game ParseFile, doa4_doa2u_eyes.cpp:17-33);
        # 0.5 = 3f000000, -0.25 = be800000, 0.125 = 3e000000, -0.5 = bf000000, 0.25 = 3e800000.
        self.assertEqual(data.hex(), "443245594531" "08" "0000003f" "000080be" "0000003e" "000000bf" "0000803e"
                                     "00000000")
        self.assertEqual(len(data), 31)
        for args, why in (((25, (0.0,) * 3, (0.0,) * 3), "character 25"), ((-1, (0.0,) * 3, (0.0,) * 3), "character -1"),
                          ((8, (float("nan"), 0.0, 0.0), (0.0,) * 3), "not finite"),
                          ((8, (0.0,) * 3, (0.0, 0.5000001, 0.0)), "outside"),
                          ((8, (1e300, 0.0, 0.0), (0.0,) * 3), "outside"),   # past float32: ValueError (review M3)
                          ((8, (0.0, 0.0), (0.0,) * 3), "three")):
            with self.assertRaisesRegex(ValueError, why):
                split.eyes_file(*args)
        # the player's xbe rows: pointer at 0x6978e0 + character * 4, rows at dim + bone * 16 (engine body writer :107,
        # :125); a one-section synthetic xbe, base 0x10000, section va 0x690000 at file 0x1000.
        raw = bytearray(0x11000)
        struct.pack_into("<I", raw, 0x104, 0x10000)
        struct.pack_into("<II", raw, 0x11C, 1, 0x10200)
        struct.pack_into("<5I", raw, 0x200, 0, 0x690000, 0x10000, 0x1000, 0x10000)
        struct.pack_into("<I", raw, 0x1000 + 0x78e0 + 8 * 4, 0x696800)
        struct.pack_into("<3f", raw, 0x1000 + 0x6800 + 17 * 16, 0.5, -0.25, 0.125)
        struct.pack_into("<3f", raw, 0x1000 + 0x6800 + 21 * 16, -0.5, 0.25, 0.0)
        self.assertEqual(split.xbe_pivots(bytes(raw), 8), ((0.5, -0.25, 0.125), (-0.5, 0.25, 0.0)))

    SHIFT_MODULE = (
        "class Box:\n"
        "    def __init__(self):\n"
        "        self.value = 10\n"
        "    def __getitem__(self, key):\n"
        "        return self.value\n"
        "    def __setitem__(self, key, value):\n"
        "        self.value = value\n"
        "RESULT = {}\n"
        "def main():\n"
        "    verts = Box(); before = 1\n"
        "    # verts[:, :3] += delta  (a comment is not code)\n"
        "    note = 'verts[:, :3] += delta'\n"
        "    if True:\n"
        "        delta = 5; verts[:, :3] += delta; after = 2\n"
        "    RESULT.update(value=verts.value, before=before, after=after, delta=delta, note=note)\n")

    def test_pivot_wrapper_refuses_zero_or_two_anchors(self):
        src = self.SHIFT_MODULE
        self.assertIsNotNone(pivot_worker.patch_source(src))
        zero = src.replace("delta = 5; verts[:, :3] += delta; after = 2", "delta = 5; after = 2")
        self.assertIn("'verts[:, :3] += delta'", zero)                     # only the string and the comment remain
        two = src.replace("after = 2\n", "after = 2\n        verts[:, :3] += delta\n")
        outside = zero + "def other():\n    verts[:, :3] += delta\n"
        for text, why in ((zero, "found 0"), (two, "found 2"), (outside, "outside def main")):
            with self.assertRaisesRegex(pivot_worker.PivotRefused, why):
                pivot_worker.patch_source(text)

    def test_pivot_wrapper_disables_only_the_shift(self):
        ns = {}
        exec(compile(self.SHIFT_MODULE, "shift", "exec"), ns)
        ns["main"]()
        self.assertEqual(ns["RESULT"]["value"], 15)                         # control: the shift runs unpatched
        ns = {}
        exec(pivot_worker.patch_source(self.SHIFT_MODULE), ns)
        ns["main"]()
        self.assertEqual(ns["RESULT"], {"value": 10, "before": 1, "after": 2, "delta": 5, "note": "verts[:, :3] += delta"})

    # ---- morph records (split fix Task 1): parts keep the face records (2, 3), Kasumi/Lei bodies hands + bust (0, 1, 4)
    def test_morph_pattern(self):
        self.assertIsNone(split.morph_pattern(build_cat(HEAD_CAT_BINDS, HEAD_CAT_ROWS)))
        self.assertEqual(split.morph_pattern(rcat(11, 60)), "XXXXX")
        self.assertEqual(split.morph_pattern(build_cat(HEAD_CAT_BINDS, HEAD_CAT_ROWS, mpv=[3, 3, None, None])), "XX..")

    def test_keep_records_zeroes_only_dropped_offsets(self):
        c = rcat(11, 60)
        m = u32(c, 0xC)
        words = {i: range(m + 36 + 4 * i, m + 40 + 4 * i) for i in range(5)}
        self.assertTrue(all(u32(c, words[i][0]) for i in range(5)))               # precondition: all five present
        out = split.cut(c, lambda o: True, lambda i: True, False, keep_records={2, 3})[0]
        self.assertEqual(split.morph_pattern(out), "..XX.")                       # NOT "XX..X" (kept zeroed instead)
        self.assertEqual(len(out), len(c))
        changed = [i for i in range(len(c)) if out[i] != c[i]]
        dropped = set(words[0]) | set(words[1]) | set(words[4])
        self.assertTrue(changed)
        self.assertLessEqual(set(changed), dropped)                               # nothing else moved (N1)
        self.assertEqual([u32(out, words[i][0]) for i in (0, 1, 4)], [0, 0, 0])
        for i in (2, 3):
            self.assertEqual(out[words[i][0]:words[i][-1] + 1], c[words[i][0]:words[i][-1] + 1])
        self.assertEqual(out[:m + 36], c[:m + 36])
        self.assertEqual(out[m + 56:], c[m + 56:])                                # the records themselves stay

    def test_cut_default_leaves_container(self):
        c = rcat(11, 60)
        self.assertNotEqual(u32(c, 0xC), 0)                                       # precondition: a container
        self.assertEqual(split.cut(c, lambda o: True, lambda i: True, False)[0], c)
        self.assertEqual(split.cut(c, lambda o: True, lambda i: True, False, keep_records=None)[0], c)

    def test_keep_records_no_container(self):
        c = build_cat(HEAD_CAT_BINDS, HEAD_CAT_ROWS)
        self.assertEqual(u32(c, 0xC), 0)
        head, hrows = {0, 1, 2, 31, 35}, {0, 2, 4}
        keep_b, keep_r = (lambda o: o in head), (lambda i: i in hrows)
        self.assertEqual(split.cut(c, keep_b, keep_r, True, keep_records={2, 3}), split.cut(c, keep_b, keep_r, True))
        self.assertNotEqual(split.cut(c, keep_b, keep_r, True)[0], c)             # the cut did cut something

    def test_keep_records_short_container(self):
        c = build_cat(HEAD_CAT_BINDS, HEAD_CAT_ROWS, mpv=[3, 3, 0, 1])
        self.assertEqual(split.morph_pattern(c), "XXXX")
        out = split.cut(c, lambda o: True, lambda i: True, False, keep_records={0, 1, 4})[0]
        self.assertEqual(split.morph_pattern(out), "XX..")

    def test_keep_records_refusals(self):
        c = rcat(11, 60)
        m, n = u32(c, 0xC), len(c)
        o2 = u32(c, m + 36 + 8)
        self.assertEqual(c[m + o2:m + o2 + 4], b"MPP\0")
        split.part_cat(c, [0, 1, 2, 60], [0])                                     # control: the unchanged cat cuts
        # each case names its own guard (review I1): with that guard removed the next one would refuse the same poke
        # with the same "morph container" prefix, so the prefix alone pins nothing
        rec2 = r"record 2 at \+0x[0-9a-f]+ is not an MPP record"
        cases = [("MPV magic", m, b"MPX\0", r"magic"), ("record 2's MPP magic", m + o2, b"MPQ\0", rec2),
                 ("count", m + 32, struct.pack(">I", 0x10000), r"the offset table of 65536 records runs past the end"),
                 ("record 2's offset", m + 44, struct.pack(">I", n - m), rec2),
                 ("container offset", 0xC, struct.pack(">I", n - 8), r"its header runs past the end")]
        for name, at, new, guard in cases:
            with self.subTest(case=name):
                bad = poke(c, at, new)
                self.assertNotEqual(bad, c)
                with self.assertRaisesRegex(ValueError, r"\Amorph container at 0x[0-9a-f]+: " + guard):
                    split.part_cat(bad, [0, 1, 2, 60], [0])
        # cuts that keep the magic intact, so only the bound itself can refuse them
        o4 = u32(c, m + 36 + 16)
        self.assertEqual((c[m:m + 4], c[m + o4:m + o4 + 4]), (b"MPV\0", b"MPP\0"))
        short = [("header cut short", c[:m + 32], r"its header runs past the end"),     # count word not in the data
                 ("record 4 cut short", c[:m + o4 + 12], r"record 4 at \+0x[0-9a-f]+ is not an MPP record")]
        e = build_cat(HEAD_CAT_BINDS, HEAD_CAT_ROWS, mpv=[None] * 5)
        me = u32(e, 0xC)
        self.assertEqual(len(e), me + 0x40)                       # no records: the words past the table are zero
        short.append(("count, zeros to the end", poke(e, me + 32, struct.pack(">I", 0x10000)),
                      r"the offset table of 65536 records runs past the end"))
        for name, bad, guard in short:
            with self.subTest(case=name):
                with self.assertRaisesRegex(ValueError, r"\Amorph container at 0x[0-9a-f]+: " + guard):
                    split.part_cat(bad, [0, 1, 2, 31, 35, 60], [0])

    def test_plan_morph_layout(self):
        w = PlanWorld(self.tmp, 5)
        w.standard()
        plan, blobs = w.plan()
        self.assertEqual(sorted(p["id"] for p in plan["parts"]), ["h0", "h1", "h1v1", "h2"])
        for p in plan["parts"]:
            self.assertEqual(split.morph_pattern(blobs[p["cat"]]), "..XX.", p["id"])
            src = w.recipes[(p["source"], p["route"])]["cat"]
            self.assertEqual(blobs[p["cat"]], split.part_cat(src, p["objects"], p["rows"]), p["id"])
        self.assertEqual(next(p for p in plan["parts"] if p["id"] == "h1v1")["source"], "k22")
        bodies = [b for o in plan["outfits"] for b in o["bodies"] if b["cut"] == "body"]
        self.assertEqual(sorted(b["recipe"] for b in bodies), ["k00", "k02"])
        for b in bodies:
            self.assertEqual(split.morph_pattern(blobs[b["cat"]]), "XX..X", b["recipe"])
        uw = self.underwear_world()
        plan, blobs = uw.plan()
        o = outfit_of(plan, 5)
        self.assertEqual([b["cut"] for b in o["bodies"]], ["body", "body", "body"])
        for b in o["bodies"]:
            self.assertEqual(split.morph_pattern(blobs[b["cat"]]), "XX..X", b["recipe"])   # u > 0 too (N6)

    def test_broken_container_body_one_costume(self):
        w = PlanWorld(self.tmp, 5)
        w.standard()
        good = rcat(w.n + 1, 64)
        bad = poke(good, u32(good, 0xC), b"MPX\0")
        w.add("kb", 64, cos=7, cat=bad)
        w.outfit(7, {0: "kb"}, [("kb", ["kb"])])
        plan, blobs = w.plan()
        o = outfit_of(plan, 7)
        self.assertEqual((o["U"], o["parts"], [(b["recipe"], b["cut"]) for b in o["bodies"]]),
                         (1, ["none"], [("kb", "whole")]))
        self.assertTrue(report_has(plan, 7, "kb", "body 0 kb: cut failed (morph container"), plan["report"])

    def face_less_world(self, mpv_of):
        """The standard world plus hair row h3 = k60 (outfits 1 and 3), its cat's morph records mpv_of(body)."""
        w = PlanWorld(self.tmp, 5)
        w.standard()
        b = w.n + 1
        w.add("k60", 64, cat=rcat(b, 64, mpv=mpv_of(b)))
        w.hair(3, "k60", [1, 3], 64)
        return w

    def test_part_without_face_records_each_arm(self):
        """Each arm of add_part's report rule (final review F1): no container, record 2 absent, record 3 absent."""
        for name, mpv_of, pattern in (("no container", lambda b: None, None),
                                      ("record 3 absent", lambda b: [b, b, 0, None], "..X."),
                                      ("record 2 absent", lambda b: [b, b, None, 1], "...X")):
            with self.subTest(case=name):
                plan, blobs = self.face_less_world(mpv_of).plan()
                part = [p for p in plan["parts"] if p["source"] == "k60"]
                self.assertEqual(len(part), 1)                                    # kept
                self.assertEqual(split.morph_pattern(blobs[part[0]["cat"]]), pattern)
                self.assertTrue(report_has(plan, None, "k60", "k60: part has no face morph records (2, 3)"),
                                plan["report"])

    def test_part_without_face_records_count2(self):
        plan, blobs = self.face_less_world(lambda b: [b, b]).plan()
        part = [p for p in plan["parts"] if p["source"] == "k60"]
        self.assertEqual(len(part), 1)                                            # kept
        self.assertEqual(split.morph_pattern(blobs[part[0]["cat"]]), "..")
        self.assertIn(("hair", "k60", None), rows_of(plan, 1))
        self.assertTrue(report_has(plan, None, "k60", "k60: part has no face morph records (2, 3)"), plan["report"])

    def test_plan_leon_morph_layout(self):
        w = PlanWorld(self.tmp, 8)
        w.leon()
        plan, blobs = w.plan(pivots=LEON_PIVOTS)
        self.assertEqual(sorted(o["cos"] for o in plan["outfits"]), [1, 2, 3, 4])
        seen = []
        for o in plan["outfits"]:
            b = o["bodies"][0]
            src = w.recipes[(b["recipe"], b["route"])]["cat"]
            knock = w.table["recipes"][b["recipe"]]["knock_off"]
            self.assertEqual(b["cut"], "body")
            self.assertEqual(blobs[b["cat"]], split.body_cat(src, [k["object"] for k in knock],
                                                             [k["row"] for k in knock]), b["recipe"])
            seen.append((b["recipe"], split.morph_pattern(blobs[b["cat"]]), split.morph_pattern(src)))
        self.assertEqual(sorted(seen), [("L0", "XXXXX", "XXXXX"), ("L1", "XXXX.", "XXXX."), ("L2", "XXXX.", "XXXX."),
                                        ("L3", "XXXX.", "XXXX.")])
        glasses = [p for p in plan["parts"] if p["role"] == "glasses"]
        self.assertEqual(len(glasses), 2)
        for p in glasses:
            self.assertEqual(split.morph_pattern(blobs[p["cat"]]), "..XX.", p["id"])

    def test_plan_whole_bodies_untouched(self):
        w = PlanWorld(self.tmp, 5)
        w.standard()
        w.table["recipes"]["k21"]["candidates"]["objects"].append(99)   # outfit 1: k21 fails apply -> one costume
        w.table["recipes"]["k21"]["cat_sha256"] = "0" * 64
        plan, blobs = w.plan(marks={"5": [3]})                              # outfit 3: no hairstyle choice
        for cos, asset, fallback in ((1, "k00", "one costume"), (3, "k02", "no hairstyle choice")):
            o = outfit_of(plan, cos)
            self.assertEqual((o["fallback"], [(b["recipe"], b["cut"]) for b in o["bodies"]]),
                             (fallback, [(asset, "whole")]))
            self.assertEqual(blobs[o["bodies"][0]["cat"]], w.recipes[(asset, "editor")]["cat"], cos)

    def test_part_without_face_records_reported(self):
        plan, blobs = self.face_less_world(lambda b: [b, b, None, None, b]).plan()
        part = [p for p in plan["parts"] if p["source"] == "k60"]
        self.assertEqual(len(part), 1)                                            # kept (in plan["parts"])
        self.assertEqual(split.morph_pattern(blobs[part[0]["cat"]]), ".....")
        self.assertTrue(report_has(plan, None, "k60", "part has no face morph records (2, 3)"), plan["report"])
        # the standard world's own parts carry face records: no such line for them
        self.assertFalse([r for r in plan["report"] if "face morph" in r["reason"] and r["recipe"] != "k60"])

    def test_broken_container_part_row_leaves(self):
        w = PlanWorld(self.tmp, 5)
        w.standard()
        good = rcat(w.n + 1, 64)
        w.add("k61", 64, cat=poke(good, u32(good, 0xC), b"MPX\0"))
        w.hair(3, "k61", [1, 3], 64)
        plan, _ = w.plan()
        self.assertFalse([p for p in plan["parts"] if p["source"] == "k61"])
        self.assertTrue(report_has(plan, None, "k61", "part cut failed (morph container"), plan["report"])
        self.assertEqual(rows_of(plan, 1), [("hair", "k00", None), ("hair", "k20", None), ("hair", "k40", None)])


class PlanWholeTests(TempCase):
    def recipes(self, specs, route, folder):
        """plan_whole's recipes for [(asset, cos)]: made-up tpr and surface files, an uncut cat, the recipe's cos."""
        out = {}
        for asset, cos in specs:
            tpr = self.write("%s/%s-%s.tpr" % (folder, asset, route), ("tpr %s %s" % (asset, route)).encode())
            surface = self.write("%s/%s-%s-surface.bin" % (folder, asset, route), ("surface %s" % asset).encode())
            out[(asset, route)] = {"tpr": tpr, "cat": ("cat %s %s" % (asset, route)).encode(),
                                   "files": {"runtime/doa2u-surface.bin": surface}, "cos": cos}
        return out

    def test_plan_whole_routes_and_order(self):
        """Task 13b Q13b.8 (ledger Q13.3): one whole outfit per asset that has a body-route conversion, ordered by (cos
        None last, cos, asset); eyes on every body package of a pivot character; a conversion only for the other route
        is left out and reported; a character of data/head_sets.json is refused; write_plan takes the result."""
        o13 = os.path.join(self.tmp, "o13")
        rec = self.recipes([("hit09", None), ("hit02", 2), ("hit01", 2), ("hit00", 1)], "editor", "c13")
        plan, blobs = split.plan_whole(13, rec, out_dir=o13)        # 13: zero delta, editor route, no eyes
        self.assertEqual([(o["cos"], o["bodies"][0]["recipe"]) for o in plan["outfits"]],
                         [(1, "hit00"), (2, "hit01"), (2, "hit02"), (None, "hit09")])   # NOT cos None first
        for o in plan["outfits"]:
            b = o["bodies"][0]
            r = rec[(b["recipe"], "editor")]
            self.assertEqual(o, {"cos": r["cos"], "U": 1, "parts": ["none"], "bodies": [b], "fallback": None})
            self.assertEqual((b["cut"], b["route"], b["eyes"], b["tpr"]), ("whole", "editor", None, r["tpr"]))
            self.assertEqual(blobs[b["cat"]], r["cat"])               # whole: the conversion's .cat as it is
            self.assertEqual((b["cat_sha1"], b["cat_size"]), (sha1(r["cat"]), len(r["cat"])))
        self.assertEqual((plan["character"], plan["parts"], plan["report"]), (13, [], []))
        self.assertEqual([sorted(p["roles"]) for p in plan["packages"]], [["surface"]] * 4)
        self.assertEqual(sorted(os.path.basename(n) for n in blobs),
                         ["hit00.whole.cat", "hit01.whole.cat", "hit02.whole.cat", "hit09.whole.cat"])
        split.write_plan(plan, blobs, o13)
        with open(os.path.join(o13, "plan.json"), encoding="utf-8") as f:
            self.assertEqual(json.load(f), plan)
        # 6: a pivot character with pivot rows; gen07 has only an editor-route conversion
        o6 = os.path.join(self.tmp, "o6")
        rec = self.recipes([("gen04", 5), ("gen00", 1)], "pivot", "c6")
        rec.update(self.recipes([("gen07", 3)], "editor", "c6"))
        plan, blobs = split.plan_whole(6, rec, LEON_PIVOTS, out_dir=o6)
        eyes = os.path.join(o6, "eyes-6.bin")
        self.assertEqual([o["bodies"][0]["recipe"] for o in plan["outfits"]], ["gen00", "gen04"])
        self.assertEqual([o["bodies"][0]["eyes"] for o in plan["outfits"]], [eyes, eyes])
        self.assertEqual([p["roles"].get("eyes") for p in plan["packages"]], [eyes, eyes])
        self.assertEqual(blobs[eyes], split.eyes_file(6, *LEON_PIVOTS))
        self.assertEqual(plan["report"], [{"outfit": 3, "recipe": "gen07", "grain": "outfit",
                                           "reason": "outfit left out: gen07: no pivot-route conversion"}])
        # the same character without pivot rows: its bodies take the editor route, so the pivot-only recipes leave
        plan, blobs = split.plan_whole(6, rec, out_dir=os.path.join(self.tmp, "o6b"))
        self.assertEqual([(o["bodies"][0]["recipe"], o["bodies"][0]["route"], o["bodies"][0]["eyes"])
                          for o in plan["outfits"]], [("gen07", "editor", None)])
        self.assertEqual([(r["recipe"], r["reason"]) for r in plan["report"]], [
            (None, "eyes: no pivot rows read from the player's xbe; bodies use the editor-route conversions, no eyes "
                   "file"),
            ("gen00", "outfit left out: gen00: no editor-route conversion"),
            ("gen04", "outfit left out: gen04: no editor-route conversion")])
        self.assertFalse([n for n in blobs if "eye" in os.path.basename(n)])
        for c in (5, 12, 8):   # plan_character owns the characters of the head table
            with self.assertRaisesRegex(ValueError, r"\Acharacter %d is in data/head_sets.json: plan it with "
                                                    r"plan_character\Z" % c):
                split.plan_whole(c, rec, out_dir=os.path.join(self.tmp, "o%d" % c))


# ------------------------------------------------------------------------------------ fix 4 Task 1: neck role (D2NECK1)
NECK_ROW8 = (-0.03125, 0.25, 0.0625)   # synthetic row 1 (binary fractions, exact in float32); no character's real row


class NeckTests(TempCase):
    def test_neck_characters_pinned(self):
        # LEDGER LK56 (fix 4 Task 0, measured): the characters whose DOA2U row 1 differs from DOA4's by more than
        # 0.001 m: Zack, Jann Lee, Ein, Ryu, Gen Fu, Leon, Bass, Bayman (split.py's numbering).
        self.assertEqual(split.NECK_CHARACTERS, (0, 2, 3, 4, 6, 8, 9, 24))

    def test_neck_file_layout(self):
        row = (0.01, 0.27, -0.02)
        data = split.neck_file(2, row)
        self.assertEqual(data, b"D2NECK1" + bytes([2]) + struct.pack("<3f", *row))
        self.assertEqual(len(data), 20)
        self.assertEqual(data[:7], split.NECK_MAGIC)
        self.assertEqual(split.NECK_MAGIC, b"D2NECK1")
        # an independent pin: 0.5 = 3f000000, -0.25 = be800000, 0.125 = 3e000000 (float32 LE); character 24 = 0x18
        self.assertEqual(split.neck_file(24, (0.5, -0.25, 0.125)).hex(),
                         "44324e45434b31" "18" "0000003f" "000080be" "0000003e")
        self.assertEqual(split.neck_file(0, (-0.5, 0.5, 0))[7:], b"\x00" + struct.pack("<3f", -0.5, 0.5, 0.0))

    def test_neck_file_refusals(self):
        z = (0.0, 0.0, 0.0)
        for args, why in (((25, z), r"\Aneck: character 25 is outside 0\.\.24\Z"),
                          ((-1, z), r"\Aneck: character -1 is outside 0\.\.24\Z"),
                          ((True, z), r"\Aneck: character True is outside 0\.\.24\Z"),
                          ((8, (float("nan"), 0.0, 0.0)), r"\Aneck: x = nan is not finite\Z"),
                          ((8, (0.0, float("inf"), 0.0)), r"\Aneck: y = inf is not finite\Z"),
                          ((8, (0.0, 0.5000001, 0.0)), r"\Aneck: y = 0\.5000001 is outside -0\.5\.\.0\.5\Z"),
                          ((8, (0.0, 0.0, -0.6)), r"\Aneck: z = -0\.6 is outside -0\.5\.\.0\.5\Z"),
                          ((8, (1e300, 0.0, 0.0)), r"\Aneck: x = 1e\+300 is outside -0\.5\.\.0\.5\Z"),   # past float32
                          ((8, (0.0, 0.0)), r"\Aneck: the row needs three values, got 2\Z"),
                          ((8, (0.0,) * 4), r"\Aneck: the row needs three values, got 4\Z")):
            with self.assertRaisesRegex(ValueError, why):
                split.neck_file(*args)

    def test_xbe_neck_reads_row_1(self):
        # the xbe_pivots fixture (test_eyes_file_bytes): pointer at 0x6978e0 + character * 4, row r at dim + r * 16
        raw = bytearray(0x11000)
        struct.pack_into("<I", raw, 0x104, 0x10000)
        struct.pack_into("<II", raw, 0x11C, 1, 0x10200)
        struct.pack_into("<5I", raw, 0x200, 0, 0x690000, 0x10000, 0x1000, 0x10000)
        struct.pack_into("<I", raw, 0x1000 + 0x78e0 + 8 * 4, 0x696800)
        rows = {0: (0.0078125, 0.015625, 0.03125), 1: NECK_ROW8, 2: (0.125, -0.125, 0.375), 17: LEON_PIVOTS[0],
                21: LEON_PIVOTS[1]}
        self.assertEqual(len(set(rows.values())), 5)   # all distinct: a row-0, row-2 or row-17 read fails
        for r, v in rows.items():
            struct.pack_into("<3f", raw, 0x1000 + 0x6800 + r * 16, *v)
        self.assertEqual(split.xbe_neck(bytes(raw), 8), NECK_ROW8)
        self.assertEqual(split.xbe_pivots(bytes(raw), 8), (LEON_PIVOTS[0], LEON_PIVOTS[1]))   # one address mapping
        with self.assertRaisesRegex(ValueError, r"\Axbe: no section holds 0x10\Z"):   # no pointer: dim 0, row 1 at 0x10
            split.xbe_neck(bytes(raw), 2)

    def test_neck_role_on_bodies(self):
        # plan_character: Leon (8); bodies on the pivot route, glasses parts on the editor route (part-only packages)
        w = PlanWorld(os.path.join(self.tmp, "w8"), 8)
        w.leon()
        plan0, blobs0 = w.plan(pivots=LEON_PIVOTS)                 # the default: no row, no neck
        plan, blobs = w.plan(pivots=LEON_PIVOTS, neck_row=NECK_ROW8)
        neck = os.path.join(self.tmp, "w8", "out", "neck-8.bin")
        self.assertEqual(blobs[neck], split.neck_file(8, NECK_ROW8))
        body_tprs = {b["tpr"] for o in plan["outfits"] for b in o["bodies"] if b["tpr"]}
        part_only = {p["tpr"] for p in plan["parts"]} - body_tprs
        self.assertTrue(body_tprs and part_only)                   # the fixture has both kinds of package
        self.assertEqual(sorted(p["tpr"] for p in plan["packages"]), sorted(body_tprs | part_only))
        for p in plan["packages"]:
            self.assertEqual(p["roles"].get("neck"), neck if p["tpr"] in body_tprs else None, p["tpr"])
        self.assertFalse([b for o in plan["outfits"] for b in o["bodies"] if "neck" in b])   # R11: roles only
        self.assertEqual((plan["outfits"], plan["parts"], plan["report"]),
                         (plan0["outfits"], plan0["parts"], plan0["report"]))
        self.assertFalse([p for p in plan0["packages"] if "neck" in p["roles"]])
        self.assertEqual(sorted(blobs), sorted(list(blobs0) + [neck]))
        # plan_whole: Gen Fu (6), as test_plan_whole_routes_and_order plans him
        o6 = os.path.join(self.tmp, "o6")
        rec = PlanWholeTests.recipes(self, [("gen04", 5), ("gen00", 1)], "pivot", "c6")
        plan, blobs = split.plan_whole(6, rec, LEON_PIVOTS, neck_row=NECK_ROW8, out_dir=o6)
        neck = os.path.join(o6, "neck-6.bin")
        self.assertEqual(blobs[neck], split.neck_file(6, NECK_ROW8))
        self.assertEqual([p["roles"].get("neck") for p in plan["packages"]], [neck, neck])
        self.assertEqual(plan["report"], [])
        # characters outside the tuple given a row: no neck role, no neck file
        rec = PlanWholeTests.recipes(self, [("hit00", 1)], "editor", "c13")
        w5 = PlanWorld(os.path.join(self.tmp, "w5"), 5)
        w5.standard()
        for plan, blobs in (split.plan_whole(13, rec, neck_row=NECK_ROW8, out_dir=os.path.join(self.tmp, "o13")),
                            w5.plan(neck_row=NECK_ROW8)):
            self.assertTrue(plan["packages"])
            self.assertFalse([p for p in plan["packages"] if "neck" in p["roles"]], plan["character"])
            self.assertFalse([n for n in blobs if "neck" in os.path.basename(n)], plan["character"])

    def test_planner_refused_neck_row_noted(self):
        """R7: a row neck_file refuses gives one `neck` note, no file, no role, and the plan as without a row."""
        w = PlanWorld(os.path.join(self.tmp, "w8"), 8)
        w.leon()
        plan0, blobs0 = w.plan(pivots=LEON_PIVOTS)
        plan, blobs = w.plan(pivots=LEON_PIVOTS, neck_row=(0.75, 0.0, 0.0))
        self.assertEqual([r for r in plan["report"] if r["grain"] == "neck"], [
            {"outfit": None, "recipe": None, "grain": "neck",
             "reason": "neck: x = 0.75 is outside -0.5..0.5; no neck file: its head is drawn at DOA4's height"}])
        self.assertEqual([r for r in plan["report"] if r["grain"] != "neck"], plan0["report"])
        self.assertEqual((plan["outfits"], plan["parts"], plan["packages"]),
                         (plan0["outfits"], plan0["parts"], plan0["packages"]))
        self.assertEqual(sorted(blobs), sorted(blobs0))

    def test_neck_without_eyes(self):
        """Every real neck character is also a pivot character, so the tuple is patched to Tina (1, editor route, no
        eyes): her body packages get neck and nothing gets eyes; the package her h0 part shares with COS 1's body (one
        tpr) carries neck; part-only packages do not."""
        self.assertNotIn(1, split.PIVOT_CHARACTERS)
        w = PlanWorld(os.path.join(self.tmp, "w1"), 1)
        w.standard()
        with mock.patch.object(split, "NECK_CHARACTERS", (1,)):
            plan, blobs = w.plan(neck_row=NECK_ROW8)
        neck = os.path.join(self.tmp, "w1", "out", "neck-1.bin")
        self.assertEqual(blobs[neck], split.neck_file(1, NECK_ROW8))
        self.assertFalse([n for n in blobs if os.path.basename(n).startswith("eyes")])
        self.assertFalse([p for p in plan["packages"] if "eyes" in p["roles"]])
        body_tprs = {b["tpr"] for o in plan["outfits"] for b in o["bodies"] if b["tpr"]}
        h0 = next(p for p in plan["parts"] if p["id"] == "h0")
        self.assertIn(h0["tpr"], body_tprs)                         # the fixture's shared package
        self.assertTrue({p["tpr"] for p in plan["parts"]} - body_tprs)
        for p in plan["packages"]:
            self.assertEqual(p["roles"].get("neck"), neck if p["tpr"] in body_tprs else None, p["tpr"])
        plan, blobs = w.plan(neck_row=NECK_ROW8)                    # control: 1 is outside the real tuple
        self.assertFalse([p for p in plan["packages"] if "neck" in p["roles"]])


# ------------------------------------------------------------------------------------------ fix 2 Task 3: layer cuts
LAYER_OBJ = 90   # the hair layer object rcat(layer=) draws by a tag-3 row on bone 1 (row 1); no other value uses 90


def layer_table(*entries):
    """A format-1 layer table from (asset, route, cat, rows[, sha256]): the cat's own sha unless one is given."""
    t = {"format": 1, "entries": {}, "kept": []}
    for e in entries:
        asset, route, cat, rows = e[:4]
        t["entries"].setdefault(asset, {})[route] = {"cat_sha256": e[4] if len(e) > 4 else sha256(cat),
                                                     "rows": list(rows), "objects": [LAYER_OBJ] * len(rows)}
    return t


def dir_span(cat):
    """[start, end) of the cat's directory (its rows and the terminator): the only span a layer cut may change."""
    c = heads.read_cat(cat)
    return c["directory"], c["directory"] + 8 * (len(c["rows"]) + 1)


def layer_lines(plan):
    return [r for r in plan["report"] if r["grain"] == "layer"]


def without_layer_lines(plan):
    return dict(plan, report=[r for r in plan["report"] if r["grain"] != "layer"])


class LayerCutPlanTests(TempCase):
    """fix 2 Task 3 (P5): the planner cuts the hair layer rows data/layer_cuts.json lists, per (asset, route) of the
    recipe each cat comes from."""

    def test_layer_cut_part(self):
        w = PlanWorld(self.tmp, 5)
        k00 = w.add("k00", 60, layer=LAYER_OBJ)
        k20 = w.add("k20", 61, layer=LAYER_OBJ)
        w.outfit(1, {0: "k00"}, [("k00", ["k00"])])
        w.hair(0, "k00", [1], 60, rows=[0, 1])
        w.hair(1, "k20", [1], 61, rows=[0, 1])
        today, today_blobs = w.plan()
        plan, blobs = w.plan(layer_cuts=layer_table(("k20", "editor", k20, [1])))
        parts, tparts = {p["id"]: p for p in plan["parts"]}, {p["id"]: p for p in today["parts"]}
        objs = [0, 1, 2, 61]
        before = split.part_cat(k20, objs, [0, 1])
        self.assertIn(LAYER_OBJ, [r["object"] for r in heads.read_cat(before)["rows"]])   # control: today keeps it
        self.assertEqual(today_blobs[tparts["h1"]["cat"]], before)
        after = blobs[parts["h1"]["cat"]]
        self.assertNotIn(LAYER_OBJ, [r["object"] for r in heads.read_cat(after)["rows"]])
        self.assertEqual(parts["h1"]["rows"], [0])
        self.assertEqual(after, split.part_cat(k20, objs, [0]))
        self.assertEqual(after, split.part_cat(k20, objs, [0, 1], drop_rows=[1]))
        a, b = dir_span(k20)
        self.assertNotEqual(after, before)
        self.assertEqual((after[:a], after[b:]), (before[:a], before[b:]))   # only the directory span differs
        self.assertEqual((parts["h1"]["cat_sha1"], parts["h1"]["cat_size"]), (sha1(after), len(after)))
        # k00 (no entry): its part and body are today's
        self.assertEqual(parts["h0"]["rows"], [0, 1])
        self.assertEqual(blobs[parts["h0"]["cat"]], today_blobs[tparts["h0"]["cat"]])
        self.assertEqual(outfit_of(plan, 1), outfit_of(today, 1))
        self.assertEqual(layer_lines(plan), [])
        self.assertEqual(plan["report"], today["report"])

    def test_layer_cut_body_and_own_part(self):
        w = PlanWorld(self.tmp, 5)
        w.add("k00", 60)
        w.hair(0, "k00", [1, 13], 60)
        b1 = w.add("b1", 60, layer=LAYER_OBJ)
        w.outfit(1, {0: "b1"}, [("b1", ["b1"])])
        own = [0, 1, 2, 64]
        m0 = w.add("m0", 64, cos=13, verdict="MISMATCH", layer=LAYER_OBJ,
                   classes={"OWN HEAD": {"objects": own, "rows": [0, 1]}, "OUTFIT": {"objects": [w.n + 1], "rows": [2]}})
        w.outfit(13, {0: "m0"}, [("m0", ["m0"])], verdict="MISMATCH")
        today, _ = w.plan()
        plan, blobs = w.plan(layer_cuts=layer_table(("b1", "editor", b1, [1]), ("m0", "editor", m0, [1])))
        part = next(p for p in plan["parts"] if p["role"] == "original")
        tpart = next(p for p in today["parts"] if p["role"] == "original")
        self.assertEqual((tpart["rows"], part["rows"]), ([0, 1], [0]))
        self.assertEqual(blobs[part["cat"]], split.part_cat(m0, own, [0]))
        self.assertNotEqual(part["cat_sha1"], tpart["cat_sha1"])
        body, tbody = outfit_of(plan, 1)["bodies"][0], outfit_of(today, 1)["bodies"][0]
        want = split.body_cat(b1, [0, 1, 2, 60], [0, 1], keep_records=split.BODY_RECORDS)
        self.assertEqual([r["tag"] for r in heads.read_cat(want)["rows"]], [1])   # only the body chain is left
        self.assertEqual(blobs[body["cat"]], want)
        self.assertEqual(blobs[body["cat"]],
                         split.body_cat(b1, [0, 1, 2, 60], [0], keep_records=split.BODY_RECORDS, drop_rows=[1]))
        self.assertEqual(body["cat_sha1"], sha1(want))
        self.assertNotEqual(body["cat_sha1"], tbody["cat_sha1"])
        # m0's body drops its own head rows [0, 1] already: the entry changes nothing there
        self.assertEqual(outfit_of(plan, 13)["bodies"], outfit_of(today, 13)["bodies"])
        self.assertEqual(rows_of(plan, 13), rows_of(today, 13))
        self.assertEqual(plan["report"], today["report"])

    def test_layer_cut_fallback_whole(self):
        w = PlanWorld(self.tmp, 5)
        w.add("k00", 60)
        w.hair(0, "k00", [1], 60)
        w.outfit(1, {0: "k00"}, [("k00", ["k00"])])
        o0 = w.add("o0", 66, cos=2, layer=LAYER_OBJ, table_cat=rcat(99, 66))   # apply() 'own-head': one costume
        w.outfit(2, {0: "o0"}, [("o0", ["o0"])])
        today, today_blobs = w.plan()
        plan, blobs = w.plan(layer_cuts=layer_table(("o0", "editor", o0, [1])))
        o, to = outfit_of(plan, 2), outfit_of(today, 2)
        self.assertEqual((o["fallback"], to["fallback"]), ("one costume", "one costume"))
        self.assertEqual(today_blobs[to["bodies"][0]["cat"]], o0)              # today: the recipe cat as it is
        got = blobs[o["bodies"][0]["cat"]]
        self.assertEqual(got, split.whole_cat(o0, [1]))
        src_rows = heads.read_cat(o0)["rows"]
        self.assertEqual([(r["tag"], r["offset"]) for r in heads.read_cat(got)["rows"]],
                         [(r["tag"], r["offset"]) for r in src_rows if r["index"] != 1])
        self.assertEqual(len(src_rows), 3)              # the body chain after the layer row is kept (not truncated)
        a, b = dir_span(o0)
        self.assertEqual((got[:a], got[b:]), (o0[:a], o0[b:]))   # twist setting and morph container untouched
        self.assertEqual((o["bodies"][0]["cat_sha1"], o["bodies"][0]["cat_size"]), (sha1(got), len(got)))
        self.assertEqual(plan["report"], today["report"])
        # plan_whole: the whole cat is cut; no entry -> byte-equal to the recipe cat (today)
        cat = rcat(11, 60, layer=LAYER_OBJ)
        tpr = self.write("c13/hit01-editor.tpr", b"tpr hit01 editor")
        rec = {("hit01", "editor"): {"tpr": tpr, "cat": cat, "files": {}, "cos": 1}}
        p1, b1 = split.plan_whole(13, rec, out_dir=os.path.join(self.tmp, "w1"),
                                  layer_cuts=layer_table(("hit01", "editor", cat, [1])))
        self.assertEqual(b1[p1["outfits"][0]["bodies"][0]["cat"]], split.whole_cat(cat, [1]))
        self.assertNotEqual(split.whole_cat(cat, [1]), cat)
        for kw in ({}, {"layer_cuts": layer_table(("hit02", "editor", cat, [1]))}, {"layer_cuts": None}):
            p2, b2 = split.plan_whole(13, rec, out_dir=os.path.join(self.tmp, "w2"), **kw)
            self.assertEqual(b2[p2["outfits"][0]["bodies"][0]["cat"]], cat)
            self.assertEqual(p2["report"], [])

    def test_layer_sha_mismatch_uncut_named(self):
        w = PlanWorld(self.tmp, 5)
        k00 = w.add("k00", 60, layer=LAYER_OBJ)
        w.hair(0, "k00", [1], 60, rows=[0, 1])               # k00 feeds a part (h0) and a body (outfit 1)
        w.outfit(1, {0: "k00"}, [("k00", ["k00"])])
        today, today_blobs = w.plan()
        self.assertIn(LAYER_OBJ, [r["object"] for r in heads.read_cat(
            today_blobs[outfit_of(today, 1)["bodies"][0]["cat"]])["rows"]])   # control: today's body keeps it
        plan, blobs = w.plan(layer_cuts=layer_table(("k00", "editor", k00, [1], "0" * 64)))
        self.assertEqual(blobs, today_blobs)
        self.assertEqual(without_layer_lines(plan), today)
        self.assertEqual(layer_lines(plan), [{
            "outfit": None, "recipe": "k00", "grain": "layer",
            "reason": "k00 (editor route): the converted .cat is not the one data/layer_cuts.json was made from: "
                      "hair layer rows [1] left in"}])

    def test_layer_route_specific(self):
        w = PlanWorld(self.tmp, 2)                              # a pivot character: bodies take the pivot route
        k00 = w.add("k00", 60, layer=LAYER_OBJ)
        w.add("k00", 60, route="editor", cat=k00)               # the hair part's editor-route conversion (same bytes)
        w.hair(0, "k00", [1, 13], 60, rows=[0, 1])
        w.outfit(1, {0: "k00"}, [("k00", ["k00"])])
        own = [0, 1, 2, 64]
        m0 = w.add("m0", 64, cos=13, verdict="MISMATCH", layer=LAYER_OBJ,
                   classes={"OWN HEAD": {"objects": own, "rows": [0, 1]}, "OUTFIT": {"objects": [w.n + 1], "rows": [2]}})
        w.outfit(13, {0: "m0"}, [("m0", ["m0"])], verdict="MISMATCH")
        today, today_blobs = w.plan(pivots=LEON_PIVOTS)
        tpart = next(p for p in today["parts"] if p["role"] == "hair")
        tbody = outfit_of(today, 1)["bodies"][0]
        self.assertEqual((tpart["route"], tbody["route"]), ("editor", "pivot"))
        for route in ("editor", "pivot"):
            with self.subTest(route=route):
                plan, blobs = w.plan(pivots=LEON_PIVOTS, layer_cuts=layer_table(("k00", route, k00, [1]),
                                                                                ("m0", "pivot", m0, [1])))
                part = next(p for p in plan["parts"] if p["role"] == "hair")
                body = outfit_of(plan, 1)["bodies"][0]
                if route == "editor":
                    self.assertEqual(part["rows"], [0])
                    self.assertEqual(blobs[part["cat"]], split.part_cat(k00, [0, 1, 2, 60], [0]))
                    self.assertEqual(body, tbody)
                else:
                    self.assertEqual(part, tpart)
                    self.assertEqual(blobs[body["cat"]], split.body_cat(k00, [0, 1, 2, 60], [0, 1],
                                                                        keep_records=split.BODY_RECORDS))
                    self.assertNotEqual(body["cat_sha1"], tbody["cat_sha1"])
                # the own-head part is cut from the body (pivot) route: it takes m0's pivot entry
                own_part = next(p for p in plan["parts"] if p["role"] == "original")
                self.assertEqual((own_part["route"], own_part["rows"]), ("pivot", [0]))
                self.assertEqual(blobs[own_part["cat"]], split.part_cat(m0, own, [0]))
                self.assertEqual(layer_lines(plan), [])

    def test_check_layer_cuts_refuses(self):
        def good():
            return {"format": 1, "note": "extra key", "kept": [
                        {"asset": "a00", "route": "pivot", "row": 3, "object": 4, "reason": "not an overlay"}],
                    "entries": {"a00": {"editor": {"cat_sha256": "ab" * 32, "rows": [6, 9], "objects": [33, 33]}}}}
        self.assertEqual(split.check_layer_cuts(good()), good())   # two rows on one object (lei24), a `note` key
        self.assertEqual(split.check_layer_cuts(split.EMPTY_LAYER_CUTS), {"format": 1, "entries": {}, "kept": []})

        def entry(t):
            return t["entries"]["a00"]["editor"]
        E = r"\Alayer table entry a00 \(editor\): "
        K = r"\Alayer table kept item 0: "
        cases = [
            (lambda t: t.update(format=2), r"\Alayer table format 2: this importer reads format 1\Z"),
            (lambda t: t.update(format=True), r"\Alayer table format True: this importer reads format 1\Z"),
            (lambda t: t.pop("format"), r"\Alayer table format None: this importer reads format 1\Z"),
            (lambda t: t.update(entries=[]), r"\Alayer table: entries is not an object\Z"),
            (lambda t: t.update(kept={}), r"\Alayer table: kept is not a list\Z"),
            (lambda t: t["entries"]["a00"].update(x=entry(t)), r"\Alayer table entry a00: route 'x' is not editor "
                                                                r"or pivot\Z"),
            (lambda t: t["entries"].update(a01=[]), r"\Alayer table entry a01: not an object of routes\Z"),
            (lambda t: t["entries"]["a00"].update(editor=[]), E + r"not an object\Z"),
            (lambda t: entry(t).update(objects=[33]), E + r"2 rows but 1 objects\Z"),
            (lambda t: entry(t).update(rows=[6, "9"]), E + r"rows \[6, '9'\]: not a list of non-negative ints\Z"),
            (lambda t: entry(t).update(rows=[6, 9.0]), E + r"rows \[6, 9\.0\]: not a list of non-negative ints\Z"),
            (lambda t: entry(t).update(rows=[True, 9]), E + r"rows \[True, 9\]: not a list of non-negative ints\Z"),
            (lambda t: entry(t).update(rows=[-1, 9]), E + r"rows \[-1, 9\]: not a list of non-negative ints\Z"),
            (lambda t: entry(t).update(rows=(6, 9)), E + r"rows \(6, 9\): not a list of non-negative ints\Z"),
            (lambda t: entry(t).update(rows=[9, 9]), E + r"rows \[9, 9\]: not ascending and unique\Z"),
            (lambda t: entry(t).update(rows=[9, 6]), E + r"rows \[9, 6\]: not ascending and unique\Z"),
            (lambda t: entry(t).update(objects=[33, -1]), E + r"objects \[33, -1\]: not a list of non-negative "
                                                              r"ints\Z"),
            (lambda t: entry(t).update(objects=[33, "33"]), E + r"objects \[33, '33'\]: not a list of non-negative "
                                                                r"ints\Z"),
            (lambda t: entry(t).update(cat_sha256="ab" * 31), E + r"cat_sha256 '(ab){31}' is not 64 lower-case hex "
                                                                  r"digits\Z"),
            (lambda t: entry(t).update(cat_sha256="AB" * 32), E + r"cat_sha256 '(AB){32}' is not 64 lower-case hex "
                                                                  r"digits\Z"),
            (lambda t: entry(t).update(cat_sha256="ab" * 31 + "ag"), E + r"cat_sha256 '(ab){31}ag' is not 64 "
                                                                         r"lower-case hex digits\Z"),
            (lambda t: entry(t).pop("cat_sha256"), E + r"cat_sha256 None is not 64 lower-case hex digits\Z"),
            (lambda t: t["kept"].append("x"), r"\Alayer table kept item 1: not an object\Z"),
            (lambda t: t["kept"][0].update(row=-1), K + r"row -1 is not a non-negative int\Z"),
            (lambda t: t["kept"][0].update(object="4"), K + r"object '4' is not a non-negative int\Z"),
            (lambda t: t["kept"][0].update(row=False), K + r"row False is not a non-negative int\Z"),
            (lambda t: t["kept"][0].pop("reason"), K + r"reason None is not a string\Z"),
            (lambda t: t["kept"][0].update(asset=3), K + r"asset 3 is not a string\Z"),
            (lambda t: t["kept"][0].update(route=None), K + r"route None is not a string\Z"),
        ]
        for change, msg in cases:
            t = good()
            change(t)
            with self.subTest(msg=msg):
                with self.assertRaisesRegex(ValueError, msg):
                    split.check_layer_cuts(t)
        with self.assertRaisesRegex(ValueError, r"\Alayer table is not an object\Z"):
            split.check_layer_cuts([])

    def test_shipped_layer_table_loads(self):
        """R12: the loader reads the real data/layer_cuts.json and the check accepts it."""
        with open(os.path.join(PACKAGE_DIR, "data", "layer_cuts.json"), encoding="utf-8") as f:
            raw = json.load(f)
        t = split.load_layer_cuts()
        self.assertEqual(t, raw)
        self.assertIs(split.check_layer_cuts(t), t)
        # fix 2b Task 4: the table shipped with the alternate binding cuts nothing (fix 2's kas40 / lei24 entries are
        # gone: their layers are moved now); what the loader reads is the empty entries and the zac kept rows
        self.assertEqual(t["entries"], {})
        self.assertEqual(sorted({k["asset"] for k in t["kept"]}), ["zac01", "zac05"])
        self.assertIn("note", t)
        self.assertTrue(t["kept"])

    def test_whole_cat_cuts_listed_rigid_rows_only(self):
        """R14: whole_cat drops exactly the listed rows (no twist drop, container untouched); a listed row outside the
        directory or not a tag-3 row on bone 1 is refused, by whole_cat and by the part and body cuts alike."""
        cat = build_cat(HEAD_CAT_BINDS, HEAD_CAT_ROWS, mpv=[3, 3, 0, 1, 3])
        self.assertEqual(split.whole_cat(cat, []), cat)
        self.assertIs(type(split.whole_cat(bytearray(cat), [])), bytes)
        got = split.whole_cat(cat, [2])
        self.assertEqual(got, split.cut(cat, lambda o: True, lambda i: i != 2, False)[0])
        src_rows = heads.read_cat(cat)["rows"]
        self.assertEqual([(r["tag"], r["offset"]) for r in heads.read_cat(got)["rows"]],
                         [(r["tag"], r["offset"]) for r in src_rows if r["index"] != 2])
        self.assertEqual(len(heads.read_cat(got)["rows"]), 6)
        a, b = dir_span(cat)
        self.assertEqual((got[:a], got[b:]), (cat[:a], cat[b:]))
        self.assertEqual(split.morph_pattern(got), "XXXXX")
        self.assertIn(0x300, heads.read_cat(got)["settings"])
        head, hrows = [0, 1, 2, 31, 35], [0, 4]
        self.assertEqual(split.part_cat(cat, head, hrows + [2], drop_rows=[2]), split.part_cat(cat, head, hrows))
        self.assertEqual(split.body_cat(cat, head, hrows, drop_rows=[2]), split.body_cat(cat, head, hrows + [2]))
        for bad, msg in (([3], r"\Ahair layer row 3 is a tag-3 row on bone 2, not a tag-3 row on bone 1\Z"),
                         ([0], r"\Ahair layer row 0 is a tag-1 row on bone 1, not a tag-3 row on bone 1\Z"),
                         ([2, 7], r"\Ahair layer row 7 is outside the directory \(7 rows\)\Z"),
                         ([-1], r"\Ahair layer row -1 is outside the directory \(7 rows\)\Z")):
            with self.subTest(bad=bad):
                for fn in (lambda: split.whole_cat(cat, bad), lambda: split.part_cat(cat, head, hrows, drop_rows=bad),
                           lambda: split.body_cat(cat, head, hrows, drop_rows=bad)):
                    with self.assertRaisesRegex(ValueError, msg):
                        fn()

    def test_layer_cut_failure_keeps_costume(self):
        w = PlanWorld(self.tmp, 5)
        k00 = w.add("k00", 60, layer=LAYER_OBJ)
        w.hair(0, "k00", [1], 60, rows=[0, 1])               # k00 feeds a part (h0) and a body (outfit 1)
        w.outfit(1, {0: "k00"}, [("k00", ["k00"])])
        o0 = w.add("o0", 66, cos=2, layer=LAYER_OBJ, table_cat=rcat(99, 66))   # one costume: a whole body
        w.outfit(2, {0: "o0"}, [("o0", ["o0"])])
        today, today_blobs = w.plan()
        for bad, why in (([0], "hair layer row 0 is a tag-1 row on bone 1, not a tag-3 row on bone 1"),
                         ([1, 9], "hair layer row 9 is outside the directory (3 rows)")):
            with self.subTest(bad=bad):
                plan, blobs = w.plan(layer_cuts=layer_table(("k00", "editor", k00, bad), ("o0", "editor", o0, bad)))
                self.assertEqual(blobs, today_blobs)                  # every cat uncut: today's bytes
                self.assertEqual(without_layer_lines(plan), today)    # every outfit and row still offered
                self.assertEqual(layer_lines(plan), [
                    {"outfit": None, "recipe": a, "grain": "layer",
                     "reason": "%s (editor route): hair layer cut failed (%s): hair layer rows %s left in"
                               % (a, why, bad)} for a in ("k00", "o0")])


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


# ------------------------------------------------------------- one-pick import Task 1: slots, refusal codes (S4, S14)
GIB = 1024 ** 3


class SlotRuleTests(unittest.TestCase):
    """The slot rule (spec 4.7a, plan-check S14, controller ruling R1): slots = max(1, min(cores - 2, floor(free RAM x
    0.5 / worker peak), MAX_SLOTS)), worker peak 660 MiB (Task 0). Expected values derived by hand from the formula:
    floor(free x 0.5 / 692060160) = 3 at 4 GiB, 6 at 8 GiB, 24 at 32 GiB; cores - 2 = 0, 2, 6, 14."""

    def setUp(self):
        import importlib
        self.cv = importlib.import_module("tools.doa2u_importer.convert")

    def test_slot_count_rule(self):
        cv = self.cv
        self.assertEqual((cv.MAX_PARALLEL, cv.MAX_SLOTS, cv.WORKER_PEAK, cv.CORE_RESERVE, cv.RAM_SHARE),
                         (2, 16, 320 * 1024 * 1024, 1, 0.6))
        table = {2: (1, 3, 3, 3, 3), 4: (1, 3, 7, 7, 7), 8: (1, 3, 7, 15, 15), 32: (1, 3, 7, 15, 16)}
        for ram, row in table.items():
            for cores, want in zip((2, 4, 8, 16, 20), row):
                with self.subTest(cores=cores, ram_gib=ram):
                    self.assertEqual(cv.slot_count(cores, ram * GIB, cv.WORKER_PEAK), want)
        # the four named cells, one assertion each (R1): a mutant that drops one term fails its own cell
        self.assertEqual(cv.slot_count(8, 2 * GIB, cv.WORKER_PEAK), 3, "RAM limits (cores alone would give 7)")
        self.assertEqual(cv.slot_count(8, 32 * GIB, cv.WORKER_PEAK), 7, "cores limit (RAM alone would give 61)")
        self.assertEqual(cv.slot_count(20, 32 * GIB, cv.WORKER_PEAK), 16, "the cap (cores 19, RAM 61)")
        self.assertEqual(cv.slot_count(2, 32 * GIB, cv.WORKER_PEAK), 1, "the floor of 1 (cores - 1 = 1)")
        self.assertEqual(cv.slot_count(1, 0, cv.WORKER_PEAK), 1)               # below the floor on both terms

    @unittest.skipUnless(os.name == "nt", "GlobalMemoryStatusEx is Windows only")
    def test_machine_reads_cores_and_free_ram(self):
        cores, free = self.cv.machine()
        self.assertEqual(cores, os.cpu_count())
        self.assertIsInstance(free, int)
        self.assertGreater(free, 64 * 1024 * 1024)                             # this PC has more than 64 MiB free


class FromGameConvertTests(TempCase):
    """convert() under the --from-game cap (plan-check B3) and its per-job callback (S5), over the suite's fake
    worker (ConvertTests' fixture, rebuilt here so ConvertTests' own tests do not run twice)."""

    def setUp(self):
        super().setUp()
        import importlib
        self.cv = importlib.import_module("tools.doa2u_importer.convert")
        t = self.tmp
        self.engine = os.path.join(t, "editor")
        for rel in ("editor/DOA4CharacterEditor.exe", "editor/_internal/python/python.exe", "editor/_internal/worker.py"):
            self.write(rel, b"stand-in")
        self.game = os.path.join(t, "game")
        self.write("game/default.xex", b"synthetic default.xex")
        self.write("game/chrtwo.afs", b"afs")
        self.pins = {sha256(b"synthetic default.xex"): dict(key="retail", label="DOA4 original",
                                                             templates_verified=False)}
        self.doa2u = os.path.join(t, "doa2u")
        for name in ("datadvd.afs", "datahdd.afs", "datahdd2.afs"):
            self.write("doa2u/DOA2/" + name, b"afs")
        self.xbe = self.write("xbe/DOA2.xbe", b"restored xbe")
        self.records = os.path.join(t, "records")
        os.makedirs(self.records)
        self.plan_path = self.write("plan.json", b"{}")
        self.env = dict(os.environ, FAKE_D2U_RECORD=self.records, FAKE_D2U_PLAN=self.plan_path)

    def run_convert(self, recipes, cache, **kw):
        args = dict(engine_dir=self.engine, cache_dir=os.path.join(self.tmp, cache), game_dir=self.game,
                    doa2u_dir=self.doa2u, source_executable=self.xbe,
                    worker_command=lambda python, worker_py: [sys.executable, "-B", FAKE_WORKER], env=self.env,
                    doa4_pins=self.pins, timeout=60)
        args.update(kw)
        return self.cv.convert(recipes, **args)

    def runs(self):
        out = []
        for name in os.listdir(self.records):
            if name.endswith(".json"):
                with open(os.path.join(self.records, name), encoding="utf-8") as f:
                    out.append(json.load(f))
        return out

    def test_from_game_slot_cap(self):
        cv = self.cv
        recs = [recipe("kas%02d" % i, 5, "kas01") for i in range(5)]
        self.env["FAKE_D2U_HOLD"] = "1.0"
        slots = cv.slot_count(5, 32 * GIB, cv.WORKER_PEAK)
        self.assertEqual(slots, 4)                                    # above MAX_PARALLEL, so the cap must be lifted
        rep = self.run_convert(recs, "c1", max_parallel=slots, slot_cap=cv.MAX_SLOTS)
        self.assertEqual([e["status"] for e in rep["recipes"]], ["ok"] * 5)
        runs = self.runs()
        overlap = max(sum(1 for o in runs if o["start"] <= r["start"] < o["end"]) for r in runs)
        self.assertEqual(overlap, slots)
        with self.assertRaises(ImportRefused) as cm:
            self.run_convert(recs, "c2", max_parallel=cv.MAX_SLOTS + 1, slot_cap=cv.MAX_SLOTS)
        self.assertEqual((cm.exception.path, cm.exception.reason),
                         ("max_parallel=%d" % (cv.MAX_SLOTS + 1), "at most %d conversions at once (the slot cap)" % cv.MAX_SLOTS))
        with self.assertRaises(ImportRefused) as cm:
            self.run_convert(recs, "c3", max_parallel=2, slot_cap=cv.MAX_SLOTS + 1)
        self.assertEqual((cm.exception.path, cm.exception.reason),
                         ("slot_cap=%d" % (cv.MAX_SLOTS + 1), "is not 1 to %d (MAX_SLOTS)" % cv.MAX_SLOTS))
        with self.assertRaises(ImportRefused) as cm:                  # without the flag the cap is still 2
            self.run_convert(recs, "c4", max_parallel=3)
        self.assertEqual(cm.exception.reason, "at most 2 conversions at once (the editor's MAX_CONVERSIONS)")
        self.assertEqual(len(self.runs()), 5)                         # no refused call started a worker

    def test_progress_called_after_each_job(self):
        recs = [recipe("kas%02d" % i, 5, "kas01") for i in range(3)]
        seen = []
        rep = self.run_convert(recs, "c1", progress=seen.append)
        self.assertEqual(sorted(e["asset"] for e in seen), ["kas00", "kas01", "kas02"])
        self.assertEqual([e["status"] for e in seen], ["ok"] * 3)    # called with the finished entry
        self.assertEqual(sorted(id(e) for e in seen), sorted(id(e) for e in rep["recipes"]))


class RefusalCodeTests(TempCase):
    """ImportRefused.code at each raise site that maps to a game outcome (plan-check S4, N7): one fixture per site,
    where only that site's guard refuses; each asserts the code AND the reason that names the guard (#0810)."""
    AFS = Doa2uTests.AFS
    disc = Doa2uTests.disc
    check = Doa2uTests.check
    make_game = TemplateTests.make_game

    def code_of(self, fn, *a, **kw):
        with self.assertRaises(ImportRefused) as cm:
            fn(*a, **kw)
        return cm.exception.code, cm.exception.reason

    def test_default_code_and_unknown_code(self):
        self.assertEqual(ImportRefused("p", "why").code, "other")
        self.assertEqual(ImportRefused("p", "why", code="locked").code, "locked")
        with self.assertRaises(ValueError):
            ImportRefused("p", "why", code="no-such-code")

    def test_wrong_doa2u_sites(self):
        work = os.path.join(self.tmp, "work")
        cases = [
            ("no datadvd", lambda: self.disc("a", missing=("datadvd.afs",)), "not found here or in its DOA2 subfolder"),
            ("no datahdd", lambda: self.disc("b", missing=("datahdd.afs",)), "not found beside datadvd.afs"),
            ("no xbe", lambda: self.disc("c/d/e"), "DOA2.xbe (or default.xbe) not found"),
        ]
        for name, make, reason in cases:
            with self.subTest(name):
                folder = make()
                code, why = self.code_of(self.check, folder, work)
                self.assertIn(reason, why)
                self.assertEqual(code, "wrong-doa2u")
        xbes = [("cert outside", build_xbe(USER_MEDIA, USER_REGION, cert_addr=XBE_BASE + 0x3000),
                 "certificate at 0x3000 lies outside the file"),
                ("section digest", build_xbe(USER_MEDIA, USER_REGION, corrupt_section=1), "section 1 .data: digest"),
                ("unreadable", PINNED_XBE[:0x200], "not a readable XBE"),
                ("outside named fields", build_xbe(gap_flip=True), "outside the named fields"),
                ("span differs", build_xbe(USER_MEDIA, USER_REGION, version=2), "in certificate version")]
        for i, (name, data, reason) in enumerate(xbes):
            with self.subTest(name):
                folder = self.disc("x%d" % i)
                self.write("x%d/DOA2.xbe" % i, data)
                code, why = self.code_of(self.check, folder, os.path.join(self.tmp, "w%d" % i))
                self.assertIn(reason, why)
                self.assertEqual(code, "wrong-doa2u")

    def test_doa2u_read_error_site(self):
        folder = self.disc("r")
        xbe = self.write("r/DOA2.xbe", PINNED_XBE)
        with mock.patch.object(sources, "_sha256_file", side_effect=OSError(5, "Input/output error")):
            with self.assertRaises(ImportRefused) as cm:
                self.check(folder, os.path.join(self.tmp, "work"))
        self.assertEqual((cm.exception.code, cm.exception.path, cm.exception.reason),
                         ("read-error", xbe, "could not be read ([Errno 5] Input/output error)"))

    def test_restored_copy_write_is_no_write(self):
        folder = self.disc("f")
        self.write("f/DOA2.xbe", build_xbe(USER_MEDIA, USER_REGION))
        self.write("work/DOA2.xbe/squat.txt", b"a folder in the way")
        code, why = self.code_of(self.check, folder, os.path.join(self.tmp, "work"))
        self.assertIn("could not write the restored copy", why)
        self.assertEqual(code, "no-write")

    def test_doa4_sites(self):
        for name, kw, reason in (("xex missing", dict(with_xex=False), "not found (choose the DOA4 folder"),
                                 ("not pinned", dict(pinned=False), "is not a supported DOA4 version"),
                                 ("afs missing", dict(with_afs=False), "not found beside default.xex")):
            with self.subTest(name):
                shutil.rmtree(os.path.join(self.tmp, "game"), True)    # each row starts from no game folder
                game, pins, _, _ = self.make_game(**kw)
                code, why = self.code_of(sources.check_doa4, game, pins=pins)
                self.assertIn(reason, why)
                self.assertEqual(code, "doa4-files-differ")

    def test_template_mismatch_codes(self):
        """N7: a mismatch on the unverified 'retail' profile is doa4-files-differ; on the verified 'rev1' profile (the
        xex pin already proved the game bytes) it is other."""
        game, pins, expected, sha = self.make_game()
        retail = {sha: {"key": "retail", "label": "DOA4 original", "templates_verified": False}}
        code, why = self.code_of(templates.derive_templates, game, os.path.join(self.tmp, "d1"), pins=retail,
                                 template_map=template_map(expected))
        self.assertIn("unverified", why)
        self.assertEqual(code, "doa4-files-differ")
        code, why = self.code_of(templates.derive_templates, game, os.path.join(self.tmp, "d2"), pins=pins,
                                 template_map=template_map(expected, wrong=("native-82c434b0.bin",)))
        self.assertIn("differ from the editor's for profile rev1", why)
        self.assertEqual(code, "other")

    def test_template_afs_mismatch_on_rev1_is_differ(self):
        """Fix round 1, Important 1: model-template.tpr comes from chrtwo.afs, which no pin covers, so on rev1 a
        mismatch of that file alone says the DOA4 files differ (the natives-only rev1 row above stays other)."""
        game, pins, expected, _ = self.make_game()
        code, why = self.code_of(templates.derive_templates, game, os.path.join(self.tmp, "d1"), pins=pins,
                                 template_map=template_map(expected, wrong=("model-template.tpr",)))
        self.assertIn("for profile rev1", why)
        self.assertIn("model-template.tpr", why)
        self.assertEqual(code, "doa4-files-differ")

    def test_template_afs_refusal_is_differ(self):
        """Fix round 1, Important 1: afs.read_entry's refusals reached through build_templates carry DOA4_DIFFER."""
        game, pins, expected, _ = self.make_game()
        self.write("game/chrtwo.afs", b"not an AFS archive at all")
        code, why = self.code_of(templates.derive_templates, game, os.path.join(self.tmp, "d1"), pins=pins,
                                 template_map=template_map(expected))
        self.assertIn("not an AFS archive", why)
        self.assertEqual(code, "doa4-files-differ")

    def test_template_write_is_no_write(self):
        game, pins, expected, _ = self.make_game()
        self.write("data/native-82c2b2b0.bin/squat.txt", b"a folder in the way")
        code, why = self.code_of(templates.derive_templates, game, os.path.join(self.tmp, "data"), pins=pins,
                                 template_map=template_map(expected))
        self.assertIn("could not be written", why)
        self.assertEqual(code, "no-write")


# ------------------------------------------- fix 2b Task 4 (ruling R25): census.chain_content keys word 24 on its block
class CensusAlternateSlotTests(unittest.TestCase):
    """census.chain_content on a chain record whose word 24 (+0x60) points at an alternate block (alt_worker
    add_alternates / write_binding): the key is the block's content made relative, never the offset. The block sits in
    a LATER directory row (as in the converted cats, where alt_worker appends it at the end of the physics block), so
    the word points outside the chain row's own span."""

    @staticmethod
    def block(rel, obj, offsets, lead=0, mapping=(4, 9, 0xFFFFFFFF), normal=True, seed=1.5):
        """A raw row (at directory-relative `rel`) holding `lead` zero bytes, then the regions alt_worker appends, each
        16-aligned from the row start: pattern (-2, obj), offsets (rows of '>4f' + a 999 sentinel), mapping, an
        optional normal program ('>2H5I' header -> positions, seeds, faces, destinations), then the five-word block.
        Returns (bytes, the block's directory-relative offset)."""
        out = bytearray(lead)

        def put(raw):
            while len(out) % 16:
                out.append(0)
            at = rel + len(out)
            out.extend(raw)
            return at
        p = put(struct.pack(">hH", -2, obj))
        o = put(b"".join(struct.pack(">4f", *v, 0.0) for v in offsets) + struct.pack(">4f", 999.0, 0.0, 0.0, 0.0))
        m = put(struct.pack(">%dI" % len(mapping), *mapping))
        n = 0
        if normal:
            n = put(struct.pack(">2H5I", 2, 0, 0, 0, 0, 0, 0))
            hdr = n - rel
            pos = put(struct.pack(">2I", 3, 5))
            seeds = put(struct.pack(">H2x3f4x", 0, seed, 0.25, -0.5) + bytes((0xFF, 0xFF, 0, 0)))
            faces = put(struct.pack(">5I", 1, 0, 0, 1, 2) + bytes(4))
            dests = put(struct.pack(">2I", 1, 7))
            struct.pack_into(">4I", out, hdr + 4, pos, seeds, faces, dests)
        w = put(struct.pack(">5I", p, o, m, 0, n))
        return bytes(out), w

    def content(self, obj=31, offsets=((1.0, 2.0, 3.0), (0.5, 0.25, 0.125)), lead=0, word=None, **kw):
        """chain_content of row 0 = a full chain record (count 6, mode 1) whose word 24 points at row 1's block."""
        made = {}

        def raw(rel):
            data, made["w"] = self.block(rel, obj, offsets, lead=lead, **kw)
            return data
        data = bytearray(build_cat([(1, 0, 0)], [("chain", 1, 0, 0.5, 6, 1), ("raw", 2, raw)]))
        ph = struct.unpack_from(">I", data, 8)[0]
        at = ph + struct.unpack_from(">I", data, ph + 4)[0]
        struct.pack_into(">I", data, at + 0x60, made["w"] if word is None else word(len(data) - ph))
        cat = heads.read_cat(bytes(data))
        row = cat["rows"][0]
        if word is None:   # the fixture's precondition: the word points outside the chain row's own span
            self.assertFalse(row["offset"] <= made["w"] < row["end"])
        return census.chain_content(bytes(data), ph, row)

    @staticmethod
    def item(c):
        return {"tag": "chain1", "shape": c[0], "floats": c[1]}

    def same(self, a, b):
        return census.equal(self.item(a), self.item(b))

    def test_alt_block_at_other_offsets_same_key(self):
        a, b = self.content(), self.content(lead=48, obj=32)       # another offset AND another converted object
        self.assertNotEqual(a[0][25], ("x", 0))
        self.assertTrue(self.same(a, b))
        self.assertEqual(a, b)
        # without a normal program too
        self.assertTrue(self.same(self.content(normal=False), self.content(normal=False, lead=16)))

    def test_alt_block_float_beyond_eps_differs(self):
        a = self.content()
        b = self.content(offsets=((1.0, 2.0, 3.001), (0.5, 0.25, 0.125)))
        self.assertEqual(a[0], b[0])                                 # same structure: the float decides
        self.assertFalse(self.same(a, b))
        self.assertFalse(self.same(a, self.content(seed=1.501)))    # a normal-program float counts too
        self.assertFalse(self.same(a, self.content(mapping=(4, 11, 0xFFFFFFFF))))   # a mapping word is exact
        self.assertFalse(self.same(a, self.content(normal=False)))

    def test_alt_block_float_within_eps_same_key(self):
        a = self.content()
        b = self.content(offsets=((1.0, 2.0, 3.00001), (0.5, 0.25, 0.125)), lead=32)
        self.assertNotEqual(a[1], b[1])                              # precondition: the floats do differ
        self.assertLess(census._dist(a[1], b[1]), census.EPS)
        self.assertTrue(self.same(a, b))

    def test_word24_zero_key_unchanged(self):
        # BASE (6fb6e6f..0c15c16) chain_content of this record, pinned before the change: a cat without alternates
        # keys byte-identically
        data = build_cat([(1, 0, 0)], [("chain", 1, 0, 0.5, 6, 1), ("grid",)])
        cat = heads.read_cat(data)
        got = census.chain_content(data, cat["directory"], cat["rows"][0])
        self.assertEqual(got[0][25], ("x", 0))
        self.assertEqual(hashlib.sha256(repr(got).encode()).hexdigest(),
                         "d5aa6117a742872673fb8d36af3cc5bd40d5cf70fcf14cd22dc7a249c837708f")

    def test_alt_block_unreadable_refused(self):
        with self.assertRaisesRegex(ValueError, r"^alternate block at 0x[0-9a-f]+ \(\+0x60\): past the end"):
            self.content(word=lambda n: n - 8)
        with self.assertRaisesRegex(ValueError, r"\(\+0x60\): header .* out of order"):
            self.content(word=lambda n: 0x40)                        # inside the chain record: not a block header
        with self.assertRaisesRegex(ValueError, r"normal program pointer"):
            self.bad_normal()

    def bad_normal(self):
        """A block whose normal-program header points outside [n, w)."""
        made = {}

        def raw(rel):
            data, made["w"] = self.block(rel, 31, ((1.0, 2.0, 3.0),))
            data = bytearray(data)
            p, o, m, z, n = struct.unpack_from(">5I", data, made["w"] - rel)
            struct.pack_into(">I", data, n - rel + 4, 0x10)          # positions pointer -> before the program
            made["rel"] = rel
            return bytes(data)
        data = bytearray(build_cat([(1, 0, 0)], [("chain", 1, 0, 0.5, 6, 1), ("raw", 2, raw)]))
        ph = struct.unpack_from(">I", data, 8)[0]
        at = ph + struct.unpack_from(">I", data, ph + 4)[0]
        struct.pack_into(">I", data, at + 0x60, made["w"])
        cat = heads.read_cat(bytes(data))
        return census.chain_content(bytes(data), ph, cat["rows"][0])


# ---------------------------------------------------- fix 2 (hair layer) Task 1: the layer census (layer_census.py)
def _sha256_of(data):
    return hashlib.sha256(data).hexdigest()


class LayerCensusTests(TempCase):
    """layer_census.classify / build_table / write_table on synthetic cats. The CUT fixture: converted rows [0 = chain
    on bone 1 moving object 60, 1 = rigid object 31 on bone 1, mode 2]; source facts: tag-3 row 14 = object 28, mode 2,
    bone 1; chain row 7 bound first to [-2, 0] (object 0 is in the draw bank) and second (the alternate) to [-2, 28];
    120 vertices on both sides. Every other fixture differs from it in ONE property, so each condition has the input
    that turns it off (T2). Fix 2b Task 4 (P7): the converted chain row carries the source chain's count 6 and mode 1
    (the pairing's corroboration) and a zero +0x60 (no alternate written), so the CUT fixture is still a cut."""

    CHAIN = ("chain", 1, 60, 0.5, 6, 1)         # bone 1, moves 60, count 6, mode 1, +0x60 = 0
    ROWS = [CHAIN, ("rigid", 31, 1)]
    BINDS = [(1, 0, 0)]
    NONE = {"cut": [], "kept": []}
    CUT = {"cut": [(1, 31, 28)], "kept": []}

    def setUp(self):
        super().setUp()
        from tools.doa2u_importer import layer_census   # here, not at module level: a missing module errors this class
        self.lc = layer_census

    @staticmethod
    def facts(tag3=None, chains=None, bank=None, vertices=None):
        return {"tag3": [[14, 28, 2, 1]] if tag3 is None else tag3,
                "chains": [[7, 1, 1, 6, [-2, 0], [-2, 28], 2]] if chains is None else chains,
                "bank_objects": [0] if bank is None else bank,
                "vertices": {"28": 120} if vertices is None else vertices}

    def classify(self, rows=None, binds=None, conv=None, **facts):
        cat = build_cat(self.BINDS if binds is None else binds, self.ROWS if rows is None else rows)
        return self.lc.classify(cat, self.facts(**facts), {31: 120} if conv is None else conv)

    def unmapped(self, **kw):
        with self.assertRaises(ValueError) as cm:
            self.classify(**kw)
        return str(cm.exception)

    def test_layer_cut_overlay(self):
        self.assertEqual(self.classify(), self.CUT)
        # an anchored (-1) alternate is an alternate too (C2 names kinds -2 and -1) ...
        self.assertEqual(self.classify(chains=[[7, 1, 1, 6, [-2, 0], [-1, 28], 2]]), self.CUT)
        # ... and an anchored first binding an overlay's first binding (D3 names kinds -2 and -1)
        self.assertEqual(self.classify(chains=[[7, 1, 1, 6, [-1, 0], [-2, 28], 2]]), self.CUT)

    def test_layer_not_tag3(self):
        # C1 off: the bone-1 row is a knock-off row. The source's tag-3 row sits in group (bone 1, mode 0), the mode
        # byte a knock-off record holds at +2, so a classifier that paired knock-off rows like tag-3 rows would cut it.
        # A source group with no converted row is not a refusal (the kas12 shape below has one).
        self.assertEqual(self.classify(rows=[self.CHAIN, ("knock", 31, 1)], tag3=[[14, 28, 0, 1]]), self.NONE)

    def test_layer_not_alternate(self):
        # C2 off: no second binding; a second binding of another kind (a rigid list, kind >= 0); one on another object
        self.assertEqual(self.classify(chains=[[7, 1, 1, 6, [-2, 0], None, 1]]), self.NONE)
        self.assertEqual(self.classify(chains=[[7, 1, 1, 6, [-2, 0], [3, 28], 2]]), self.NONE)
        self.assertEqual(self.classify(chains=[[7, 1, 1, 6, [-2, 0], [-2, 29], 2]]), self.NONE)

    def test_layer_bone0(self):
        # C3 off: the rigid row (and its source row) on bone 0
        rows, tag3 = [self.CHAIN, ("rigid", 31, 0)], [[14, 28, 2, 0]]
        self.assertEqual(self.classify(rows=rows, tag3=tag3), self.NONE)
        # off bone 1 the vertex counts are not read (R1: only rows C1 + C3 let through need them)
        self.assertEqual(self.classify(rows=rows, tag3=tag3, conv={}, vertices={}), self.NONE)

    def test_layer_not_overlay(self):
        def kept(reason):
            return {"cut": [], "kept": [(1, 31, 28, "not an overlay: " + reason)]}
        # the zac shape: the first binding is the layer itself
        self.assertEqual(self.classify(chains=[[7, 1, 1, 6, [-2, 28], [-2, 28], 2]]),
                         kept("chain row 7 (first binding [-2, 28])"))
        # ... with the layer in the draw bank too, so only "a DIFFERENT object" decides
        self.assertEqual(self.classify(chains=[[7, 1, 1, 6, [-2, 28], [-2, 28], 2]], bank=[0, 28]),
                         kept("chain row 7 (first binding [-2, 28])"))
        # the first binding's object is not in the draw bank
        self.assertEqual(self.classify(chains=[[7, 1, 1, 6, [-2, 5], [-2, 28], 2]]),
                         kept("chain row 7 (first binding [-2, 5])"))
        # the first binding is not a direct or anchored one; there is none
        self.assertEqual(self.classify(chains=[[7, 1, 1, 6, [3, 0], [-2, 28], 2]]),
                         kept("chain row 7 (first binding [3, 0])"))
        self.assertEqual(self.classify(chains=[[7, 1, 1, 6, None, [-2, 28], 2]]),
                         kept("chain row 7 (first binding None)"))
        # EVERY chain whose alternate targets the layer must be an overlay: chain 7 is, chain 9 is not
        two = [[7, 1, 1, 6, [-2, 0], [-2, 28], 2], [9, 1, 1, 6, [-2, 28], [-2, 28], 2]]
        self.assertEqual(self.classify(chains=two), kept("chain row 9 (first binding [-2, 28])"))

    def test_layer_unmapped(self):
        self.assertEqual(self.unmapped(rows=self.ROWS + [("rigid", 32, 1)], conv={31: 120, 32: 120}),
                         "unmapped: group (bone 1, mode 2) has 2 converted and 1 source rows")
        # a count difference in a group off bone 1 is no refusal: no row there can be cut
        self.assertEqual(self.classify(rows=self.ROWS + [("rigid", 40, 5), ("rigid", 41, 5)],
                                       tag3=[[14, 28, 2, 1], [15, 50, 2, 5]]), self.CUT)

    def test_layer_pairs_within_mode(self):
        # the kas12 shape: source bone-1 rows [object 27 mode 4, object 28 mode 2], converted only the mode-2 one
        tag3 = [[14, 27, 4, 1], [15, 28, 2, 1]]
        self.assertEqual(self.classify(tag3=tag3, vertices={"27": 120, "28": 120}), self.CUT)
        # both converted, the mode-2 row first: pairing in order on the bone alone would give 31 the mode-4 row (27)
        # and 30 the layer (28), so it would cut row 2 instead of row 1
        rows = [self.CHAIN, ("rigid", 31, 1, 2), ("rigid", 30, 1, 4)]
        self.assertEqual(self.classify(rows=rows, tag3=tag3, vertices={"27": 120, "28": 120}, conv={31: 120, 30: 120}),
                         self.CUT)

    def test_layer_vertex_count_disagrees(self):
        base = "unmapped: row 1 object 31 (source object 28): vertex counts "
        self.assertEqual(self.unmapped(conv={31: 119}), base + "120 (source), 119 (converted)")
        self.assertEqual(self.unmapped(conv={31: None}), base + "120 (source), None (converted)")
        self.assertEqual(self.unmapped(conv={}), base + "120 (source), None (converted)")
        self.assertEqual(self.unmapped(vertices={}), base + "None (source), 120 (converted)")
        # every paired bone-1 tag-3 row is checked (R1), an alternate target or not
        self.assertEqual(self.unmapped(chains=[[7, 1, 1, 6, [-2, 0], None, 1]], conv={31: 119}),
                         base + "120 (source), 119 (converted)")

    def test_layer_referenced_kept(self):
        def kept(reason):
            return {"cut": [], "kept": [(1, 31, 28, "referenced by " + reason)]}
        self.assertEqual(self.classify(binds=[(1, 0, 0), (7, 31, 0)]), kept("a 0x90 bind on bone 7"))
        self.assertEqual(self.classify(rows=self.ROWS + [("copy", 31, 70)]), kept("copy row 2 (source)"))
        self.assertEqual(self.classify(rows=self.ROWS + [("copy", 70, 31)]), kept("copy row 2 (destination)"))
        self.assertEqual(self.classify(rows=self.ROWS + [("chain", 1, 31)]), kept("chain row 2 (moved object)"))
        self.assertEqual(self.classify(rows=self.ROWS + [("knock", 31, 5)]), kept("knock-off row 2"))
        # R4: the source group holds as many rows as the converted one, so the mapping pairs 31 -> 28 and 31 -> 29 and
        # the reference census is what keeps row 1 (row 2's source 29 is no alternate target)
        self.assertEqual(self.classify(rows=self.ROWS + [("rigid", 31, 1)], tag3=[[14, 28, 2, 1], [15, 29, 2, 1]],
                                       vertices={"28": 120, "29": 120}), kept("tag-3 row 2"))
        # a chain's rigid draw list (engine doa2u_chain_bindings.rigid_objects: per node, words with bit 0x8000 = more
        # follow; doa2u_chain_writer writes (flag | object)): one node [0x8000 | 61, 31], the layer as the SECOND word
        cat = bytearray(build_cat(self.BINDS, self.ROWS + [("chain", 1, 61)]))
        ph = struct.unpack_from(">I", cat, 8)[0]
        at = ph + struct.unpack_from(">I", cat, ph + 2 * 8 + 4)[0]
        self.assertEqual(ph + struct.unpack_from(">I", cat, at + 0x4c)[0], at + 0x44)   # the poke's precondition
        cat[at] = 1
        struct.pack_into(">HH", cat, at + 0x44, 0x8000 | 61, 31)
        self.assertEqual(self.lc.classify(bytes(cat), self.facts(), {31: 120}), kept("chain row 2 (rigid list)"))

    def test_layer_drawn_twice_cut(self):
        # Task 2 ruling 3 (lei24): the source draws the layer 28 by two tag-3 rows (bone 1, mode 2), the conversion by
        # two rows on 31; each row is a candidate, so the other is not a reference and both are cut
        rows, twice = self.ROWS + [("rigid", 31, 1)], [[8, 28, 2, 1], [13, 28, 2, 1]]
        self.assertEqual(self.classify(rows=rows, tag3=twice), {"cut": [(1, 31, 28), (2, 31, 28)], "kept": []})
        # control: the second row's source (29) is no alternate target, so it is not a candidate and still keeps row 1
        self.assertEqual(self.classify(rows=rows, tag3=[[8, 28, 2, 1], [13, 29, 2, 1]],
                                       vertices={"28": 120, "29": 120}),
                         {"cut": [], "kept": [(1, 31, 28, "referenced by tag-3 row 2")]})
        # every other reference still keeps both candidates
        self.assertEqual(self.classify(rows=rows, tag3=twice, binds=[(1, 0, 0), (7, 31, 0)]),
                         {"cut": [], "kept": [(1, 31, 28, "referenced by a 0x90 bind on bone 7"),
                                              (2, 31, 28, "referenced by a 0x90 bind on bone 7")]})

    @staticmethod
    def rec(size, *fields):
        """A raw record of `size` zero bytes with (offset, struct format, value) fields packed in."""
        b = bytearray(size)
        for off, fmt, value in fields:
            struct.pack_into(fmt, b, off, value)
        return bytes(b)

    def test_layer_writer_fields_kept(self):
        # fix round 1 (I1): every object field the converter writes into a directory row of the other tags (engine
        # writers, cited beside each field in layer_census._named). Each fixture adds ONE row (row 2) to the CUT
        # fixture naming the layer object 31 in that field; the same row naming 32 instead leaves the cut alone.
        def kept(reason):
            return {"cut": [], "kept": [(1, 31, 28, "referenced by " + reason)]}
        rec = self.rec
        makers = [
            (2, lambda o: rec(0x60, (4, ">H", o)), "grid row 2"),
            (5, lambda o: rec(0x34, (2, ">H", o)), "soft row 2"),
            # pointer at +20 to six objects, the first three twice; the layer is the SECOND
            (7, lambda o: lambda rel: rec(0x20, (20, ">I", rel + 0x20)) + struct.pack(">6H", 5, o, 6, 5, o, 6),
             "tag-7 row 2 (+20 list)"),
            (8, lambda o: rec(0x40, (2, ">H", o), (26, ">H", 5), (50, ">H", 5)), "tag-8 row 2 (+2)"),
            (8, lambda o: rec(0x40, (2, ">H", 5), (26, ">H", o), (50, ">H", 5)), "tag-8 row 2 (+26)"),
            (8, lambda o: rec(0x40, (2, ">H", 5), (26, ">H", 5), (50, ">H", o)), "tag-8 row 2 (+50)"),
            (9, lambda o: rec(8, (0, ">I", o)), "tag-9 row 2"),
            # life 3 at byte +2, pointer at +64 to the frames; the layer is the LAST frame
            (12, lambda o: lambda rel: rec(0x60, (2, ">B", 3), (64, ">I", rel + 0x60)) + struct.pack(">3H", 5, 6, o),
             "tag-12 row 2 (+64 frame list)"),
            (14, lambda o: rec(0x38, (4, ">I", o)), "tag-14 row 2"),
            (251, lambda o: rec(8, (0, ">H", o)), "tag-251 row 2"),
        ]
        for tag, make, reason in makers:
            self.assertEqual(self.classify(rows=self.ROWS + [("raw", tag, make(31))]), kept(reason), reason)
            self.assertEqual(self.classify(rows=self.ROWS + [("raw", tag, make(32))]), self.CUT, reason)

    def test_layer_chain_anchor_kept(self):
        # a chain's byte +2 is its vertex-anchor object when the u32 at +0x44 (the anchor offset) is set
        # (doa2u_chain_writer.py:69-72); without that mark the byte is the source's own and names no object
        def cat(anchor_offset):
            c = bytearray(build_cat(self.BINDS, self.ROWS + [("chain", 1)]))
            ph = struct.unpack_from(">I", c, 8)[0]
            at = ph + struct.unpack_from(">I", c, ph + 2 * 8 + 4)[0]
            self.assertEqual(struct.unpack_from(">2I", c, at + 0x48)[1], 0)   # precondition: no binding record
            c[at + 2] = 31
            struct.pack_into(">I", c, at + 0x44, anchor_offset)
            return bytes(c)
        self.assertEqual(self.lc.classify(cat(0x40), self.facts(), {31: 120}),
                         {"cut": [], "kept": [(1, 31, 28, "referenced by chain row 2 (anchor object)")]})
        self.assertEqual(self.lc.classify(cat(0), self.facts(), {31: 120}), self.CUT)

    def test_layer_unread_tag_kept(self):
        # fail closed: a row of a tag the census does not read keeps EVERY candidate row of the cat
        why = "referenced by an unread tag-6 row (directory row %d)"
        self.assertEqual(self.classify(rows=self.ROWS + [("raw", 6, bytes(8))]),
                         {"cut": [], "kept": [(1, 31, 28, why % 2)]})
        # the tag-6 row follows THREE_ROWS' six rows (P7 added chains 8 and 9 at rows 4 and 5): directory row 6
        cat = build_cat(self.BINDS, self.THREE_ROWS + [("raw", 6, bytes(8))])
        self.assertEqual(self.lc.classify(cat, self.THREE_FACTS, {31: 120, 33: 120, 35: 120}),
                         {"cut": [], "kept": [(1, 31, 28, why % 6), (2, 33, 29, why % 6), (3, 35, 30, why % 6)]})

    def test_layer_unreadable_field_kept(self):
        # fail closed: a field the census cannot read (past the end of the data, a list without its end) keeps the
        # row. Chain cases: row 2 = the chain whose +0x4c pointer is poked; row 3 = a grid row ending the data.
        def kept(cat, what):
            self.assertEqual(self.lc.classify(cat, self.facts(), {31: 120}),
                             {"cut": [], "kept": [(1, 31, 28, "referenced by an unreadable " + what)]})

        def poked(ref, tail=b"", end=b""):
            cat = bytearray(build_cat(self.BINDS, self.ROWS + [("chain", 1, 61), ("grid",)]) + tail)
            ph = struct.unpack_from(">I", cat, 8)[0]
            at = ph + struct.unpack_from(">I", cat, ph + 2 * 8 + 4)[0]
            cat[len(cat) - len(end):] = end
            struct.pack_into(">I", cat, at + 0x4c, ref(len(cat) - ph))
            return bytes(cat)
        kept(poked(lambda n: n - 2), "chain row 2 (binding record) past the end")   # '>hH' needs 4 bytes, 2 are left
        # a rigid list (first word not -2 / -1) whose words all say "more follow" up to the end of the data
        kept(poked(lambda n: n - 4, end=struct.pack(">HH", 0x8000 | 61, 0x8000 | 62)),
             "chain row 2 (rigid draw list) past the end")
        # ... and one longer than the reader's bound (4096 words for a node)
        kept(poked(lambda n: n - 2 * 4100, tail=struct.pack(">H", 0x8001) * 4100),
             "chain row 2 (rigid draw list) not terminated")
        rec = self.rec
        # a pointed list past the end; a list longer than the data; a direct field of a short record (the last row)
        kept(build_cat(self.BINDS, self.ROWS + [("raw", 7, lambda rel: rec(0x20, (20, ">I", rel + 0x1000)))]),
             "tag-7 row 2 (+20 list) past the end")
        def frames(rel):   # life 200, three frames
            return rec(0x60, (2, ">B", 200), (64, ">I", rel + 0x60)) + struct.pack(">3H", 5, 6, 7)
        kept(build_cat(self.BINDS, self.ROWS + [("raw", 12, frames)]), "tag-12 row 2 (+64 frame list) past the end")
        kept(build_cat(self.BINDS, self.ROWS + [("raw", 8, rec(8, (2, ">H", 5)))]), "tag-8 row 2 (+26) past the end")

    # ---- fix 2b Task 4, P7: a chain whose alternate was written moves the layer, so the layer is not cut
    @staticmethod
    def written(alt, count=6, bone=1, mode=1, moved=60):
        """A converted chain row: count, bone, mode, moving `moved`, its +0x60 pointing at a block whose pattern object is
        `alt` (None: +0x60 = 0)."""
        return ("chain", bone, moved, 0.5, count, mode, alt)

    def slots(self, cat):
        """[(+0x60 word, the block's pattern object or None)] of each tag-1 row in directory order, read from the bytes
        (the fixture's precondition, independent of layer_census)."""
        ph, out, i = struct.unpack_from(">I", cat, 8)[0], [], 0
        while cat[ph + 8 * i] != 255:
            if cat[ph + 8 * i] == 1:
                at = ph + struct.unpack_from(">I", cat, ph + 8 * i + 4)[0]
                word = struct.unpack_from(">I", cat, at + 0x60)[0]
                pattern = struct.unpack_from(">I", cat, ph + word)[0] if word else None
                out.append((word, struct.unpack_from(">hH", cat, ph + pattern)[1] if word else None))
            i += 1
        return out

    def test_layer_alternate_written_not_cut(self):
        # the CUT fixture with the chain's alternate written at +0x60, its pattern object the layer's converted object 31
        rows = [self.written(31), ("rigid", 31, 1)]
        cat = build_cat(self.BINDS, rows)
        self.assertEqual([obj for _word, obj in self.slots(cat)], [31])            # precondition: the block is there
        self.assertEqual(self.lc.classify(cat, self.facts(), {31: 120}), self.NONE)  # not cut, not kept: clean
        # the layer drawn twice (lei24's shape) with the alternate written: neither row is cut
        twice = rows + [("rigid", 31, 1)]
        self.assertEqual(self.classify(rows=twice, tag3=[[8, 28, 2, 1], [13, 28, 2, 1]]), self.NONE)

    def test_layer_alternate_missing_cut(self):
        # +0x60 = 0 on a full (0x64) record whose count, bone and mode corroborate the pairing: cut as before P7
        cat = build_cat(self.BINDS, self.ROWS)
        self.assertEqual(self.slots(cat), [(0, None)])                              # precondition
        self.assertEqual(self.lc.classify(cat, self.facts(), {31: 120}), self.CUT)

    def test_layer_alternate_wrong_object_cut(self):
        # a block is written but its pattern object is another mesh (32, a converted object of its own): it moves
        # nothing visible of the layer (T2.7), so the layer is cut
        cat = build_cat(self.BINDS, [self.written(32), ("rigid", 31, 1)])
        self.assertEqual([obj for _word, obj in self.slots(cat)], [32])             # precondition
        self.assertEqual(self.lc.classify(cat, self.facts(), {31: 120}), self.CUT)

    def test_layer_two_chains_one_missing_cut(self):
        # the layer 28 is the alternate of chains 7 and 9; one has a block on 31, the other none: SOME chain leaves it
        # stiff, so it is cut (both orders, so neither "the first chain decides" nor "the last" passes)
        two = [[7, 1, 1, 6, [-2, 0], [-2, 28], 2], [9, 1, 1, 6, [-2, 0], [-2, 28], 2]]
        for first, second in ((31, None), (None, 31)):
            rows = [self.written(first), self.written(second), ("rigid", 31, 1)]
            self.assertEqual(self.classify(rows=rows, chains=two), {"cut": [(2, 31, 28)], "kept": []},
                             (first, second))
        # control: both written -> clean
        self.assertEqual(self.classify(rows=[self.written(31), self.written(31), ("rigid", 31, 1)], chains=two),
                         self.NONE)

    def test_layer_pairing_skips_tag254(self):
        # source directory: 0 = a tag-254 row (no facts row: costume_physics drops it, doa2u_chain_writer.py:29),
        # 1 = chain A (count 6, its alternate the layer 28), 2 = chain B (count 5, no alternate), 14 = the layer.
        # converted: 0 = chain A (count 6, block on 31), 1 = chain B (count 5, +0x60 = 0), 2 = the layer.
        # Paired by tag-1 ordinal A -> converted row 0: written, so clean. Paired by directory index A (1) -> converted
        # row 1 = chain B, whose count 5 is not A's 6.
        chains = [[1, 1, 1, 6, [-2, 0], [-2, 28], 2], [2, 1, 1, 5, [-2, 0], None, 1]]
        rows = [self.written(31), self.written(None, count=5), ("rigid", 31, 1)]
        self.assertEqual(self.classify(rows=rows, chains=chains), self.NONE)
        # control: chain A's block missing -> cut (the pairing reached the right record and read it)
        rows = [self.written(None), self.written(31, count=5), ("rigid", 31, 1)]
        self.assertEqual(self.classify(rows=rows, chains=chains), {"cut": [(2, 31, 28)], "kept": []})

    def test_layer_chain_pairing_corroborated(self):
        # the converted record paired with source chain 7 (count 6, bone 1, mode 1) must hold the same count (+0),
        # bone (+1) and mode (+3), as doa2u_import_package.py:119 asserts; one field off -> unmapped, each on its own
        base = ("unmapped: source chain row 7 (tag-1 ordinal 0, the alternate of row 1 object 31) pairs with converted "
                "chain row 0: count, bone, mode 6, 1, 1 (source), %s (converted)")
        for kw, got in (({"count": 5}, "5, 1, 1"), ({"bone": 2}, "6, 2, 1"), ({"mode": 3}, "6, 1, 3")):
            for alt in (31, None):     # whether or not a block is written
                self.assertEqual(self.unmapped(rows=[self.written(alt, **kw), ("rigid", 31, 1)]), base % got,
                                 (kw, alt))
        # no k-th converted tag-1 row at all: the source's second chain has nothing to pair with
        two = [[7, 1, 1, 6, [-2, 0], None, 1], [9, 1, 1, 6, [-2, 0], [-2, 28], 2]]
        self.assertEqual(self.unmapped(chains=two),
                         "unmapped: source chain row 9 (tag-1 ordinal 1, the alternate of row 1 object 31) has no "
                         "converted tag-1 row (1 in the converted cat)")

    def test_layer_alternate_block_unreadable_unmapped(self):
        # +0x60 points past the data, or at a block whose pattern pointer does: the census cannot tell whether the
        # layer moves, so the pair is refused (unmapped), never guessed
        def poked(word_at_slot=None, pattern=None):
            cat = bytearray(build_cat(self.BINDS, [self.written(31), ("rigid", 31, 1)]))
            ph = struct.unpack_from(">I", cat, 8)[0]
            at = ph + struct.unpack_from(">I", cat, ph + 4)[0]
            if word_at_slot is not None:
                struct.pack_into(">I", cat, at + 0x60, word_at_slot(len(cat) - ph))
            if pattern is not None:
                struct.pack_into(">I", cat, ph + struct.unpack_from(">I", cat, at + 0x60)[0], pattern(len(cat) - ph))
            return bytes(cat)
        why = "unmapped: source chain row 7 (tag-1 ordinal 0, the alternate of row 1 object 31): converted chain row 0's "
        for cat, what in ((poked(word_at_slot=lambda n: n - 8), "alternate block (+0x60) past the end"),
                          (poked(pattern=lambda n: n - 2), "alternate pattern past the end")):
            with self.assertRaises(ValueError) as cm:
                self.lc.classify(cat, self.facts(), {31: 120})
            self.assertEqual(str(cm.exception), why + what)

    def test_layer_alternate_written_not_overlay_kept(self):
        # the zac shape (D3 false: the first binding is the layer itself) with a block written on 31: D3 decides
        # first, so the row stays kept "not an overlay" exactly as before P7
        self.assertEqual(self.classify(rows=[self.written(31), ("rigid", 31, 1)],
                                       chains=[[7, 1, 1, 6, [-2, 28], [-2, 28], 2]]),
                         {"cut": [], "kept": [(1, 31, 28, "not an overlay: chain row 7 (first binding [-2, 28])")]})

    # ---- build_table / write_table
    # chains 8 and 9 of THREE_FACTS are the 2nd and 3rd converted tag-1 rows (P7's ordinal pairing), directory rows 4
    # and 5, placed after the rigid rows so those keep directory indices 1-3 (they name no object: no reference)
    THREE_ROWS = [CHAIN, ("rigid", 31, 1, 2), ("rigid", 33, 1, 4), ("rigid", 35, 1, 2),
                  ("chain", 1, None, 0.5, 6, 1), ("chain", 1, None, 0.5, 6, 1)]
    THREE_FACTS = {"tag3": [[14, 28, 2, 1], [15, 29, 4, 1], [16, 30, 2, 1]],
                   "chains": [[7, 1, 1, 6, [-2, 0], [-2, 28], 2], [8, 1, 1, 6, [-2, 0], [-2, 29], 2],
                              [9, 1, 1, 6, [-2, 0], [-2, 30], 2]],
                   "bank_objects": [0], "vertices": {"28": 120, "29": 120, "30": 120}}

    @staticmethod
    def expected_of(conversions):
        out = {}
        for (asset, route), c in conversions.items():
            out.setdefault(asset, {})[route] = {"runtime/x%s.cat" % asset: _sha256_of(c["cat"]),
                                                "runtime/x%s.tpr" % asset: "0" * 64}
        return {"format": 2, "outputs": out}

    def test_build_table_pins_and_refusals(self):
        three = {"cat": build_cat(self.BINDS, self.THREE_ROWS), "vertices": {31: 120, 33: 120, 35: 120}}
        one = {"cat": build_cat(self.BINDS, self.ROWS), "vertices": {31: 120}}
        not_overlay = self.facts(chains=[[7, 1, 1, 6, [-2, 28], [-2, 28], 2]])
        # groups (1, 2) = rows 1, 3 and (1, 4) = row 2: classify's order of discovery is 1, 3, 2
        self.assertEqual(self.lc.classify(three["cat"], self.THREE_FACTS, three["vertices"]),
                         {"cut": [(1, 31, 28), (2, 33, 29), (3, 35, 30)], "kept": []})
        conversions = {("kas03", "pivot"): one, ("kas02", "editor"): one, ("kas01", "editor"): one,
                       ("kas00", "editor"): three}
        facts = {"kas00": self.THREE_FACTS, "kas01": self.facts(chains=[[7, 1, 1, 6, [-2, 0], None, 1]]),
                 "kas02": not_overlay, "kas03": not_overlay}
        expected = self.expected_of(conversions)
        table = self.lc.build_table(expected, conversions, facts, "the note")
        reason = "not an overlay: chain row 7 (first binding [-2, 28])"
        self.assertEqual(table, {
            "format": 1, "note": "the note",
            "entries": {"kas00": {"editor": {"cat_sha256": _sha256_of(three["cat"]), "rows": [1, 2, 3],
                                             "objects": [31, 33, 35]}}},
            "kept": [{"asset": "kas02", "route": "editor", "row": 1, "object": 31, "reason": reason},
                     {"asset": "kas03", "route": "pivot", "row": 1, "object": 31, "reason": reason}]})

        def refused(conversions, facts, expected=None):
            with self.assertRaises(ValueError) as cm:
                self.lc.build_table(self.expected_of(conversions) if expected is None else expected, conversions,
                                    facts, "n")
            return str(cm.exception)
        cut = {("kas00", "editor"): one}
        sha = _sha256_of(one["cat"])
        wrong = self.expected_of(cut)
        wrong["outputs"]["kas00"]["editor"]["runtime/xkas00.cat"] = "0" * 64
        self.assertEqual(refused(cut, {"kas00": self.facts()}, wrong),
                         "kas00 editor: cat_sha256 %s differs from the expected %s" % (sha, "0" * 64))
        self.assertEqual(refused(cut, {"kas00": self.facts()}, {"format": 2, "outputs": {}}),
                         "kas00 editor: the expected outputs hold no single .cat sha256 (0 found)")
        self.assertEqual(refused(cut, {}), "kas00 editor: no source facts")
        self.assertEqual(refused(cut, {"kas00": {"error": "decode: x"}}), "kas00 editor: no source facts (decode: x)")
        two = {("kas00", "editor"): {"cat": build_cat(self.BINDS, self.ROWS + [("rigid", 32, 1)]),
                                     "vertices": {31: 120, 32: 120}}}
        self.assertEqual(refused(two, {"kas00": self.facts()}),
                         "kas00 editor: unmapped: group (bone 1, mode 2) has 2 converted and 1 source rows")
        # P4's cut-check: split.cut cannot fail on a cat heads.read_cat accepts when every bind is kept and no twist is
        # dropped, so its failures are injected (a guard, not a reachable path)
        cat = one["cat"]
        for result, why in ((ValueError("injected"), "injected"),
                            ((cat, [0], [0, 1]), "kept rows [0, 1], want [0]"),
                            ((cat + b"\0", [0], [0]), "size %d -> %d" % (len(cat), len(cat) + 1)),
                            ((cat, [0], [0]), "the cut cat's directory is not the listed rows removed")):
            kw = {"side_effect": result} if isinstance(result, Exception) else {"return_value": result}
            with mock.patch.object(self.lc.split, "cut", **kw):
                self.assertEqual(refused(cut, {"kas00": self.facts()}), "kas00 editor: cut-check failed: " + why)

    def test_write_table(self):
        table = {"note": "n", "format": 1, "kept": [],
                 "entries": {"b": {"editor": {"rows": [1], "cat_sha256": "a" * 64, "objects": [31]}}}}
        folder = os.path.join(self.tmp, "out")
        os.makedirs(folder)
        path = os.path.join(folder, "layer_cuts.json")
        self.lc.write_table(table, path)
        with open(path, encoding="utf-8") as f:
            text = f.read()
        self.assertEqual(text, json.dumps(table, indent=1, sort_keys=True) + "\n")
        self.assertTrue(text.startswith('{\n "entries"'))   # sorted keys, indent 1
        self.assertEqual(os.listdir(folder), ["layer_cuts.json"])
        with mock.patch.object(self.lc.os, "replace", side_effect=OSError("injected rename failure")):
            with self.assertRaisesRegex(OSError, "injected rename failure"):
                self.lc.write_table(dict(table, note="second"), path)
        self.assertEqual(os.listdir(folder), ["layer_cuts.json"])   # no temporary file left
        with open(path, encoding="utf-8") as f:
            self.assertEqual(f.read(), text)

    def test_write_table_lf(self):
        # Task 2 R9: LF on disk on every system (text mode would write CRLF on Windows)
        path = os.path.join(self.tmp, "layer_cuts.json")
        self.lc.write_table({"format": 1, "note": "n", "entries": {}, "kept": []}, path)
        with open(path, "rb") as f:
            data = f.read()
        self.assertIn(b"\n", data)
        self.assertNotIn(b"\r", data)

    UNMAPPED = "unmapped: group (bone 1, mode 2) has 2 converted and 1 source rows"

    def test_collect_refusals_and_unmapped_modes(self):
        # Task 2 R8: every refusal is collected (not the first only), each naming its kind; --unmapped-to-kept turns
        # only the unmapped refusal into kept rows, each C1 + C3 row with classify's message as its reason
        # rows: 0 = chain on bone 1 (not tag 3: never kept), 1 and 2 = rigid on bone 1 (the unmapped group), 3 = rigid
        # on bone 0 (not C3: never kept)
        two = {"cat": build_cat(self.BINDS, self.ROWS + [("rigid", 32, 1), ("rigid", 40, 0)]),
               "vertices": {31: 120, 32: 120}}
        one = {"cat": build_cat(self.BINDS, self.ROWS), "vertices": {31: 120}}
        conversions = {("kas00", "editor"): two, ("kas01", "editor"): one,
                       ("kas02", "editor"): {"error": "no conversion in the store with cat sha256 x"}}
        expected = self.expected_of({k: v for k, v in conversions.items() if "error" not in v})
        facts = {"kas00": self.facts()}
        others = [("no facts", "kas01 editor: no source facts"),
                  ("conversion", "kas02 editor: no conversion in the store with cat sha256 x")]
        table, refusals = self.lc.collect_table(expected, conversions, facts, "n")
        self.assertEqual(refusals, [("unmapped", "kas00 editor: " + self.UNMAPPED)] + others)
        self.assertEqual((table["entries"], table["kept"]), ({}, []))
        table, refusals = self.lc.collect_table(expected, conversions, facts, "n", unmapped_to_kept=True)
        self.assertEqual(refusals, others)
        self.assertEqual(table["entries"], {})
        self.assertEqual(table["kept"], [
            {"asset": "kas00", "route": "editor", "row": 1, "object": 31, "reason": self.UNMAPPED},
            {"asset": "kas00", "route": "editor", "row": 2, "object": 32, "reason": self.UNMAPPED}])
        # a vertex-count refusal is unmapped too, and kept under the flag with its own message
        diff = {("kas00", "editor"): {"cat": one["cat"], "vertices": {31: 119}}}
        table, refusals = self.lc.collect_table(self.expected_of(diff), diff, facts, "n", unmapped_to_kept=True)
        self.assertEqual((refusals, [k["reason"] for k in table["kept"]]), ([], [
            "unmapped: row 1 object 31 (source object 28): vertex counts 120 (source), 119 (converted)"]))

    def report_world(self, conversions, sources):
        """A reuse store, expected outputs and facts file for `layer_census.py report` (main)."""
        import contextlib
        import io
        store = os.path.join(self.tmp, "store")
        converted, outputs = {}, {}
        for (asset, route), (cat, vertices) in conversions.items():
            rel = "%s%s/runtime/x%s.cat" % (asset, route, asset)
            self.write("store/" + rel, cat)
            converted["%s|%s" % (asset, route)] = {"store_cat": rel, "vertices": vertices}
            outputs.setdefault(asset, {})[route] = {"runtime/x%s.cat" % asset: _sha256_of(cat)}
        facts = self.write("facts.json", json.dumps({"format": 1, "sources": sources,
                                                     "converted": converted}).encode())
        expected = self.write("expected.json", json.dumps({"format": 2, "outputs": outputs}).encode())

        def run(name):
            out, text = os.path.join(self.tmp, name + ".json"), os.path.join(self.tmp, name + ".txt")
            with contextlib.redirect_stdout(io.StringIO()):
                code = self.lc.main(["report", "--facts", facts, "--store", store, "--expected", expected,
                                     "--out", out, "--text", text])
            with open(text, encoding="utf-8") as f:
                return code, out, f.read()
        return run

    def test_report_cli(self):
        # R10: a 0x91 (weighted) bind on the cut object is invisible to heads.read_cat (0x90 only), so the row is CUT
        # and the report must list it; R11: a kept row behind an unread tag-6 row is counted per tag
        cat = bytearray(build_cat(self.BINDS + [(1, 31, 0)], self.ROWS))
        at = bytes(cat).index(bytes((0x90, 1, 31)))
        cat[at] = 0x91
        unread = build_cat(self.BINDS, self.ROWS + [("raw", 6, bytes(8))])
        good = {("kas00", "editor"): (bytes(cat), {"31": 120}), ("kas02", "editor"): (unread, {"31": 120})}
        sources = {"kas00": self.facts(), "kas02": self.facts()}
        code, out, text = self.report_world(good, sources)("ok")
        self.assertEqual(code, 0)
        with open(out, encoding="utf-8") as f:
            table = json.load(f)
        self.assertEqual(table["entries"], {"kas00": {"editor": {"cat_sha256": _sha256_of(bytes(cat)), "rows": [1],
                                                                 "objects": [31]}}})
        self.assertIn("R10 cut rows with a bind op (0x90/0x91) on their object: 1\n"
                      "  kas00 editor row 1 object 31: 0x91 bone 1\n", text)
        self.assertIn("R11 kept rows referenced by an unread tag-N row, per tag: tag 6: 1\n", text)
        self.assertIn("  KEPT    kas02 editor row 1 object 31: referenced by an unread tag-6 row (directory row 2)",
                      text)
        # R8: any refusal -> exit 2, the table NOT written, every refusal in the text with its kind
        bad = dict(good)
        bad[("kas01", "editor")] = (unread, {"31": 120})
        code, out, text = self.report_world(bad, sources)("refused")
        self.assertEqual(code, 2)
        self.assertFalse(os.path.exists(out))
        self.assertIn("REFUSED: 1 (layer_cuts.json not written)\n  [no facts] kas01 editor: no source facts\n", text)

    def test_shipped_table(self):
        # Task 2: data/layer_cuts.json as shipped, against data/expected_outputs.json and the known cases
        with open(os.path.join(PACKAGE_DIR, "data", "layer_cuts.json"), encoding="utf-8") as f:
            table = json.load(f)
        with open(os.path.join(PACKAGE_DIR, "data", "expected_outputs.json"), encoding="utf-8") as f:
            expected = json.load(f)["outputs"]
        self.assertEqual(table["format"], 1)
        self.assertEqual(sorted(table), ["entries", "format", "kept", "note"])
        entries = table["entries"]
        for asset, routes in entries.items():
            for route, e in routes.items():
                rows, objects = e["rows"], e["objects"]
                self.assertTrue(rows and len(rows) == len(objects), (asset, route))
                self.assertTrue(all(type(v) is int for v in rows + objects), (asset, route))
                self.assertEqual(rows, sorted(set(rows)), (asset, route))
                self.assertRegex(e["cat_sha256"], r"^[0-9a-f]{64}$")
                cats = [v for k, v in expected[asset][route].items() if k.endswith(".cat")]
                self.assertEqual(cats, [e["cat_sha256"]], (asset, route))
        for k in table["kept"]:
            self.assertIn(k["route"], expected[k["asset"]])
        # fix 2b Task 4 Step 6: with the alternate binding written (P7), no hair layer is cut. The per-entry loop above
        # is vacuous on this table, so the empty table is asserted outright, and its population is pinned: the census
        # examines every (asset, route) of the expected list (layer_census.py report, 255 conversions, 0 refusals),
        # and every listed asset is among them.
        self.assertEqual(entries, {})
        with open(os.path.join(PACKAGE_DIR, "data", "alternate_assets.json"), encoding="utf-8") as f:
            listed = json.load(f)["assets"]
        self.assertEqual(sum(len(routes) for routes in expected.values()), 255)
        # R27: the table names the expected list it examined (its note, written by `layer_census.py report --note`):
        # the sha256 of expected_outputs.json's bytes with CR removed (an autocrlf checkout = the LF blob). A
        # regenerated expected list without a new layer census fails here.
        with open(os.path.join(PACKAGE_DIR, "data", "expected_outputs.json"), "rb") as f:
            expected_sha = _sha256_of(f.read().replace(bytes([13]), b""))
        self.assertIn("(fix 2b", table["note"])
        self.assertEqual(re.findall(r"expected_outputs\.json sha256 ([0-9a-f]{64})", table["note"]), [expected_sha])
        # the fix 2 known cases (kas00, kas20, kas40, kas60, lei20, lei03, ein00, lei24, kas12 were cut; kas07 kept
        # object 35) are all listed: their layers are moved by the written alternate now, not cut
        known = ("kas00", "kas20", "kas40", "kas60", "lei20", "lei03", "ein00", "lei24", "kas12", "kas07")
        self.assertEqual([a for a in known if a not in listed], [])
        # P7 leaves only D3-false rows kept, "not an overlay" (the zac shape)
        self.assertEqual(sorted({k["asset"] for k in table["kept"]}), ["zac01", "zac05"])
        self.assertTrue(all(k["reason"].startswith("not an overlay: ") for k in table["kept"]))
        for asset in ("zac01", "zac05"):
            self.assertTrue([k for k in table["kept"] if k["asset"] == asset], asset)

    # final review F2: the shipped table is tied to the library_version it shipped with. An installed library is
    # re-made only when library_version moves, so a regenerated table without a bump would leave old libraries with
    # the old cuts. The sha256 is over the file's bytes with CR bytes removed (an autocrlf checkout = the LF blob).
    LAYER_CUTS_PIN = ("ade52acede584d6998783330ad89238823401df4706d9f3325ccb4487af1bb71", 6)   # Kasumi C13 Santa hat fix

    def test_shipped_table_pinned_to_library_version(self):
        with open(os.path.join(PACKAGE_DIR, "data", "layer_cuts.json"), "rb") as f:
            data = f.read().replace(bytes([13]), b"")
        with open(os.path.join(PACKAGE_DIR, "data", "version.json"), encoding="utf-8") as f:
            library_version = json.load(f)["library_version"]
        self.assertEqual((_sha256_of(data), library_version), self.LAYER_CUTS_PIN,
                         "data/layer_cuts.json changed: bump library_version in data/version.json and update this "
                         "pin (players must re-import to get the new cuts)")


# ---------------------------------------- fix 2b Task 2: the alternate-binding list (data/alternate_assets.json, P5)
class AlternateListTests(TempCase):
    """convert.load_alternate_assets (P5: a broken list is refused by name, never read as empty), the shipped list, and
    `layer_census.py alternates`, which makes it from the source facts."""

    LIST = "the alternate-binding list"

    def setUp(self):
        super().setUp()
        import importlib
        self.cv = importlib.import_module("tools.doa2u_importer.convert")
        from tools.doa2u_importer import layer_census   # here: a missing module errors this class only
        self.lc = layer_census

    def test_load_alternate_assets_refuses(self):
        good = self.write("good/alternate_assets.json",
                          json.dumps({"format": 1, "note": "n", "assets": ["kas00", "lei20"]}).encode())
        got = self.cv.load_alternate_assets(good)                          # control: a good list loads
        self.assertEqual((type(got), got), (frozenset, frozenset({"kas00", "lei20"})))
        missing = os.path.join(self.tmp, "no-such", "alternate_assets.json")
        with self.assertRaises(ImportRefused) as cm:
            self.cv.load_alternate_assets(missing)
        self.assertEqual(cm.exception.path, missing)
        self.assertTrue(str(cm.exception).startswith("%s: %s cannot be read (" % (missing, self.LIST)),
                        str(cm.exception))
        shape = '%s is not {"format": 1, "note": ..., "assets": [sorted asset names]}' % self.LIST
        not_list = '%s: "assets" is not a list of asset names' % self.LIST
        not_sorted = '%s: "assets" is not sorted without repeats' % self.LIST
        cases = [(b"{not json", None), (b"[]", shape),
                 ({"format": 2, "assets": ["kas00"]}, "%s is format 2, not 1" % self.LIST),
                 ({"assets": ["kas00"]}, "%s is format null, not 1" % self.LIST),
                 ({"format": "1", "assets": ["kas00"]}, '%s is format "1", not 1' % self.LIST),
                 ({"format": True, "assets": ["kas00"]}, "%s is format true, not 1" % self.LIST),
                 ({"format": 1}, not_list), ({"format": 1, "assets": "kas00"}, not_list),
                 ({"format": 1, "assets": ["kas00", 7]}, not_list),
                 ({"format": 1, "assets": ["lei20", "kas00"]}, not_sorted),
                 ({"format": 1, "assets": ["kas00", "kas00"]}, not_sorted),
                 ({"format": 1, "note": "n", "assets": []}, "%s lists no assets" % self.LIST)]   # review Minor 3
        for i, (content, reason) in enumerate(cases):
            with self.subTest(case=i, reason=reason):
                data = content if isinstance(content, bytes) else json.dumps(content).encode()
                path = self.write("bad%d/alternate_assets.json" % i, data)
                with self.assertRaises(ImportRefused) as cm:
                    self.cv.load_alternate_assets(path)
                self.assertEqual(cm.exception.path, path)
                if reason is None:
                    self.assertTrue(str(cm.exception).startswith("%s: %s does not parse (" % (path, self.LIST)),
                                    str(cm.exception))
                else:
                    self.assertEqual(str(cm.exception), "%s: %s" % (path, reason))

    def test_shipped_alternate_list(self):
        """data/alternate_assets.json as shipped, loaded the way the importer loads it (no path). Count: the
        2026-11-30 census of np_runs/d2u2lk/fix2/t2/facts.json (np_runs/d2u2lk/fix2b/t2/facts_census.py): 175 of 252
        source assets have a chain with an alternate; their expected_outputs pairs are 165 editor + 10 pivot (P9)."""
        self.assertEqual(self.cv.ALTERNATE_ASSETS, os.path.join(PACKAGE_DIR, "data", "alternate_assets.json"))
        got = self.cv.load_alternate_assets()
        self.assertIsInstance(got, frozenset)
        self.assertEqual(len(got), 175)
        for asset in ("kas40", "lei20", "zac01", "ein00"):
            self.assertIn(asset, got)
        self.assertEqual([a for a in got if a[:3] in ("bas", "leo", "tng")], [])
        with open(os.path.join(PACKAGE_DIR, "data", "expected_outputs.json"), encoding="utf-8") as f:
            outputs = json.load(f)["outputs"]
        self.assertEqual(sorted(a for a in got if a not in outputs), [])
        pairs = [(a, r) for a in sorted(got) for r in outputs[a]]
        self.assertEqual((sum(r == "editor" for _, r in pairs), sum(r == "pivot" for _, r in pairs)), (165, 10))
        with open(self.cv.ALTERNATE_ASSETS, "rb") as f:
            data = f.read().replace(bytes([13]), b"")
        doc = json.loads(data.decode("utf-8"))
        self.assertEqual(sorted(doc), ["assets", "format", "note"])
        self.assertIn("layer_census.py alternates --facts", doc["note"])
        self.assertEqual(data, (json.dumps(doc, indent=1, sort_keys=True) + "\n").encode("utf-8"))

    def facts_world(self, sources):
        facts = self.write("facts.json", json.dumps({"format": 1, "sources": sources, "converted": {}}).encode())
        out = os.path.join(self.tmp, "out", "alternate_assets.json")
        os.makedirs(os.path.dirname(out), exist_ok=True)
        return facts, out

    def run_alternates(self, facts, out):
        with contextlib.redirect_stdout(io.StringIO()) as printed:
            code = self.lc.main(["alternates", "--facts", facts, "--out", out])
        return code, printed.getvalue()

    def test_alternates_subcommand(self):
        """`layer_census.py alternates`: the sorted source assets with at least one chain row whose alt (row[5]) is not
        None (kas40's alternate sits on its SECOND chain row); P5's file (indent 1, sorted keys, LF, a newline at the
        end, through a temp file), which load_alternate_assets accepts."""
        def src(chains):
            return {"tag3": [], "bank_objects": [], "vertices": {}, "chains": chains}
        no_alt = [1, 1, 1, 6, [-2, 31], None, 1]
        sources = {"lei20": src([[1, 1, 1, 5, [-2, 33], [-2, 32], 2]]), "bas00": src([no_alt]),
                   "kas40": src([no_alt, [2, 1, 1, 7, [-2, 31], [-2, 30], 2]]), "aya00": src([])}
        facts, out = self.facts_world(sources)
        code, printed = self.run_alternates(facts, out)
        self.assertEqual(code, 0)
        self.assertEqual(sorted(os.listdir(os.path.dirname(out))), ["alternate_assets.json"])   # no temp left
        with open(out, "rb") as f:
            data = f.read()
        doc = json.loads(data.decode("utf-8"))
        self.assertEqual((doc["format"], doc["assets"]), (1, ["kas40", "lei20"]))
        self.assertEqual(sorted(doc), ["assets", "format", "note"])
        self.assertIn("layer_census.py alternates --facts", doc["note"])
        self.assertEqual(data, (json.dumps(doc, indent=1, sort_keys=True) + "\n").encode("utf-8"))
        self.assertEqual(self.cv.load_alternate_assets(out), frozenset({"kas40", "lei20"}))
        self.assertIn("alternates: 2 of 4 source assets", printed)
        # a source whose facts hold an error cannot be judged: refused by name, nothing written
        sources["bas00"] = {"error": "synthetic read error"}
        facts, out2 = self.facts_world(sources)[0], os.path.join(self.tmp, "out2.json")
        with self.assertRaisesRegex(ValueError, r"\Abas00: the source facts hold an error \(synthetic read error\)"):
            self.run_alternates(facts, out2)
        self.assertFalse(os.path.exists(out2))


# ------------------------------------------------------- fix 3 Task 2: the solid-material list (data/solid_assets.json)
class SolidListTests(TempCase):
    """convert.load_solid_assets (P3; ruling F3-R8: every refusal of load_alternate_assets, one test each, each naming
    the solid list, never the alternate one) and the shipped list loaded the way the importer loads it."""

    LIST = "the solid-material list"

    def setUp(self):
        super().setUp()
        import importlib
        self.cv = importlib.import_module("tools.doa2u_importer.convert")

    def bad(self, content):
        data = content if isinstance(content, bytes) else json.dumps(content).encode()
        path = self.write("bad/solid_assets.json", data)
        with self.assertRaises(ImportRefused) as cm:
            self.cv.load_solid_assets(path)
        self.assertEqual(cm.exception.path, path)
        return path, str(cm.exception)

    def assert_refused(self, content, reason):
        path, text = self.bad(content)
        self.assertEqual(text, "%s: %s" % (path, reason))

    def test_load_solid_assets_good(self):   # the control: a good list loads, as a frozenset
        good = self.write("good/solid_assets.json",
                          json.dumps({"format": 1, "note": "n", "assets": ["aya00", "kas04"]}).encode())
        got = self.cv.load_solid_assets(good)
        self.assertEqual((type(got), got), (frozenset, frozenset({"aya00", "kas04"})))

    def test_load_solid_assets_missing(self):
        missing = os.path.join(self.tmp, "no-such", "solid_assets.json")
        with self.assertRaises(ImportRefused) as cm:
            self.cv.load_solid_assets(missing)
        self.assertEqual(cm.exception.path, missing)
        self.assertTrue(str(cm.exception).startswith("%s: %s cannot be read (" % (missing, self.LIST)),
                        str(cm.exception))

    def test_load_solid_assets_unparsable(self):
        for i, data in enumerate((b"{not json", bytes([0xff, 0xfe]) + b"{}")):   # bad JSON, bad UTF-8
            with self.subTest(case=i):
                path, text = self.bad(data)
                self.assertTrue(text.startswith("%s: %s does not parse (" % (path, self.LIST)), text)

    def test_load_solid_assets_shape(self):
        self.assert_refused(b"[]", '%s is not {"format": 1, "note": ..., "assets": [sorted asset names]}' % self.LIST)

    def test_load_solid_assets_format(self):
        for value, shown in ((2, "2"), (None, "null"), ("1", '"1"'), (True, "true")):
            with self.subTest(format=shown):
                doc = {"assets": ["kas04"]} if value is None else {"format": value, "assets": ["kas04"]}
                self.assert_refused(doc, "%s is format %s, not 1" % (self.LIST, shown))

    def test_load_solid_assets_not_list(self):
        for doc in ({"format": 1}, {"format": 1, "assets": "kas04"}, {"format": 1, "assets": ["kas04", 7]}):
            with self.subTest(doc=doc):
                self.assert_refused(doc, '%s: "assets" is not a list of asset names' % self.LIST)

    def test_load_solid_assets_unsorted(self):
        self.assert_refused({"format": 1, "assets": ["kas04", "aya00"]},
                            '%s: "assets" is not sorted without repeats' % self.LIST)

    def test_load_solid_assets_duplicate(self):
        self.assert_refused({"format": 1, "assets": ["aya00", "kas04", "kas04"]},
                            '%s: "assets" is not sorted without repeats' % self.LIST)

    def test_load_solid_assets_empty(self):
        self.assert_refused({"format": 1, "note": "n", "assets": []}, "%s lists no assets" % self.LIST)

    def test_load_solid_assets_shipped(self):
        """No path: the shipped data/solid_assets.json (SOLID_ASSETS), its 18 names (Task 1's census)."""
        path = os.path.join(PACKAGE_DIR, "data", "solid_assets.json")
        self.assertEqual(self.cv.SOLID_ASSETS, path)
        with open(path, encoding="utf-8") as f:
            names = json.load(f)["assets"]
        self.assertEqual(len(names), 18)
        self.assertEqual(self.cv.load_solid_assets(), frozenset(names))


# ------------------------------------------------- fix 2b Task 1: alt_worker writes each chain's alternate binding
# append/put are the engine's own semantics, re-written here over a bytearray (doa3_resource_writer.py:23-26):
#     def put(b,o,v):struct.pack_into('>I',b,o,v)
#     def align(n,a=16):return (n+a-1)&~(a-1)
#     def append(b,raw,a=16):
#         b.extend(bytes(align(len(b),a)-len(b)));p=len(b);b.extend(raw);return p
def _engine_append(b, raw, a=16):
    b.extend(bytes(((len(b) + a - 1) & ~(a - 1)) - len(b)))
    at = len(b)
    b.extend(raw)
    return at


def _engine_put(b, o, v):
    struct.pack_into(">I", b, o, v)


AW_REC = 0x40     # the chain record's offset in the converted block; a 0x64-byte record ends at 0xA4
AW_LEN = 0xA4     # ruling R1: the block reaches the record's +0x60 slot; 0xA4 % 16 == 4, so the first append pads
AW_SRC = 0x300    # the chain's source offset
AW_IDS = {2: 0, 5: 9, 7: 3, 8: 4, 9: 1}   # source object -> converted id; the alternate 7 -> 3, the main 5 -> 9; no 6
AW_MAIN = (0x10, 0x60, 0x70, None, None)  # the main binding: its '<hH' pattern (tag -2, object 5) is at cat.data 0x10
AW_GROUPS = {   # per pattern pointer: (offset groups, destination runs) that mapped_destinations returns
    0x10: ([[(-1.0, -2.0, -3.0)]], [[160]]),
    0x20: ([[(1.0, 2.0, 3.0)], [(4.0, 5.0, 6.0), (7.0, 8.0, 9.0)]], [[32, 64], [], [96]]),
    0x30: ([[(1.0, 1.0, 1.0)]], [[0]]),
    0x40: ([[(2.0, 2.0, 2.0)]], [[32]]),
    0x50: ([[(3.0, 3.0, 3.0)]], [[64]]),
}


class _AwChain:
    def __init__(self, source_offset, mode=1):
        self.source_offset = source_offset
        self.mode = mode


class _AwCat:
    def __init__(self, patterns, directory=()):
        data = bytearray(0x100)
        for at, (tag, obj) in patterns.items():
            struct.pack_into("<hH", data, at, tag, obj)
        self.data = bytes(data)
        self.directory = [dict(tag=t, offset=o) for t, o in directory]


class _AwEngine:
    """The engine namespace alt_worker reads, faked. Each member's contract, from the engine source it stands for:
      bindings(cat, chain): chain_mesh.py:16-22, the main five-pointer binding then the source+60 alternate (the real
        one returns at most 2; this fake can return 3 to reach the defensive branch); here the tuples given per
        chain.source_offset.
      Chain.read(cat, offset): physics.py:37-49, the type-1 record at that source offset; here the chain given.
      mapped_destinations(cat, chain, binding): doa3_chain_writer.py:15-24, (groups, destinations, pins) read through
        binding[1] and binding[2]; here the values given per binding[0], so the main binding and the alternate differ.
      normal_program(block, cat, pointer, basis): doa2u_normal_writer.py:54-57, appends the program with the engine's
        append and returns its offset; here 8 bytes naming the pointer, every call recorded.
    Every argument is read: the cat must be the fixture's, the binding one of the chain's."""

    def __init__(self, cat, chains, binds):
        self.cat, self.chains, self.binds = cat, chains, binds
        self.append, self.put, self.eye3 = _engine_append, _engine_put, object()
        self.Chain = types.SimpleNamespace(read=self._read)
        self.normal_calls = []
        self.chain_writer = types.SimpleNamespace()
        self.layout = types.SimpleNamespace()

    def _read(self, cat, offset):
        assert cat is self.cat, "Chain.read got another cat"
        return self.chains[offset]

    def bindings(self, cat, chain):
        assert cat is self.cat, "bindings got another cat"
        return list(self.binds[chain.source_offset])

    def mapped_destinations(self, cat, chain, binding):
        assert cat is self.cat and binding in self.binds[chain.source_offset], "mapped_destinations: foreign binding"
        groups, destinations = AW_GROUPS[binding[0]]
        return groups, destinations, []

    def normal_program(self, block, cat, pointer, basis):
        assert cat is self.cat, "normal_program got another cat"
        self.normal_calls.append((pointer, basis))
        return _engine_append(block, struct.pack(">2I", 0x4E4F524D, pointer))


def _aw_block(length, slots):
    """A block of bytes the writer never writes (every byte odd, so non-zero), with each +0x60 slot zero as
    costume_physics leaves it (doa2u_chain_writer.py:72 zeroes record +0x48..+0x64)."""
    block = bytearray(((i * 37 + 11) & 0xFF) | 1 for i in range(length))
    for record in slots:
        block[record + 0x60:record + 0x64] = bytes(4)
    return bytes(block)


class _AwPivot:
    """Stands for pivot_worker as alt_worker loads it (pivot_worker.py): _bootstrap() returns (internal, engine.zip) or
    raises PivotRefused when the interpreter is not the editor's; step_mode(argv) patches the body writer and runs the
    editor main. Every call recorded, step_mode with the costume_physics installed at that moment."""

    class PivotRefused(Exception):
        pass

    def __init__(self, engine_zip):
        self.engine_zip, self.calls = engine_zip, []

    def _bootstrap(self):
        self.calls.append("bootstrap")
        return os.path.dirname(self.engine_zip), self.engine_zip

    def step_mode(self, argv):
        self.calls.append(("step_mode", list(argv),
                           getattr(sys.modules.get("doa2u_chain_writer"), "costume_physics", None)))


class AlternateWriterTests(TempCase):
    # pivot_worker.py (updated for issue #30 -X utf8 -E -s -B isolation), sha256 with CR bytes removed
    PIVOT_WORKER_SHA256 = "fc403ff7506a33d8fd2af3fb34dbfb945fdbf8f245c786e7411717e2edc6cb70"

    def setUp(self):
        super().setUp()
        from tools.doa2u_importer import alt_worker
        self.aw = alt_worker

    def world(self, alt=(-2, 7), mode=1, ids=None, nbind=2, normal=None, pattern=0x20):
        """The WRITE fixture: one chain row (record at AW_REC in an AW_LEN-byte block, +0x60 zero), its second binding
        tag -2 object 7 (id 3). Each refusal fixture changes exactly one property of it."""
        cat = _AwCat({0x10: (-2, 5), 0x20: alt, 0x50: (-2, 2)})
        binds = [AW_MAIN, (pattern, 0x80, 0x90, None, normal), (0x50, 0xA0, 0xB0, None, None)][:nbind]
        eng = _AwEngine(cat, {AW_SRC: _AwChain(AW_SRC, mode)}, {AW_SRC: binds})
        rows = [dict(kind=1, source_offset=AW_SRC, record_offset=AW_REC)]
        return cat, eng, _aw_block(AW_LEN, [AW_REC]), rows, dict(AW_IDS if ids is None else ids)

    def test_alternate_written(self):
        cat, eng, block, rows, ids = self.world()
        self.assertEqual((len(block), len(block) % 16, block[0xA0:0xA4]), (0xA4, 4, bytes(4)))   # preconditions
        out, report = self.aw.add_alternates(block, rows, cat, ids, eng)
        self.assertIsInstance(out, bytes)
        at = struct.unpack_from(">I", out, AW_REC + 0x60)[0]
        self.assertEqual(report, [dict(source_offset=AW_SRC, record_offset=AW_REC, object=7, status="written",
                                       reason=None, block_at=at)])
        words = struct.unpack_from(">5I", out, at)
        # by hand from append's 16-byte alignment: pattern 0xA4 -> 0xB0 (4 bytes), offsets 0xC0 (80), mapping 0x110
        # (16), the five words 0x120 (20) -> end 0x134
        self.assertEqual((words, at, len(out)), ((0xB0, 0xC0, 0x110, 0, 0), 0x120, 0x134))
        self.assertEqual(out[0xB0:0xB4], struct.pack(">hH", -2, 3))       # NOT (-2, 9): the main binding's object
        self.assertEqual(out[0xC0:0x110], struct.pack(">20f", 1, 2, 3, 0, 999, 0, 0, 0,
                                                      4, 5, 6, 0, 7, 8, 9, 0, 999, 0, 0, 0))
        self.assertEqual(out[0x110:0x120], struct.pack(">4I", 33, 64, 0xFFFFFFFF, 96))
        self.assertEqual([w % 16 for w in words if w] + [at % 16], [0, 0, 0, 0])
        self.assertEqual(out[:0xA0], block[:0xA0])       # the first 0xA4 bytes equal the input except the slot
        self.assertEqual(eng.normal_calls, [])

    def test_alternate_anchored(self):
        cat, eng, block, rows, ids = self.world(alt=(-1, 7))
        out, report = self.aw.add_alternates(block, rows, cat, ids, eng)
        self.assertEqual([(r["status"], r["object"]) for r in report], [("written", 7)])
        self.assertEqual(struct.unpack_from(">I", out, AW_REC + 0x60)[0], 0x120)
        self.assertEqual(out[0xB0:0xB4], struct.pack(">hH", -1, 3))

    def test_alternate_normal_program(self):
        cat, eng, block, rows, ids = self.world(normal=0xC8)
        out, report = self.aw.add_alternates(block, rows, cat, ids, eng)
        at = struct.unpack_from(">I", out, AW_REC + 0x60)[0]
        self.assertEqual((struct.unpack_from(">5I", out, at), at), ((0xB0, 0xC0, 0x110, 0, 0x120), 0x130))
        self.assertEqual(out[0x120:0x128], struct.pack(">2I", 0x4E4F524D, 0xC8))
        self.assertEqual(len(eng.normal_calls), 1)
        self.assertEqual(eng.normal_calls[0][0], 0xC8)
        self.assertIs(eng.normal_calls[0][1], eng.eye3)                  # np.eye(3), as doa2u_chain_writer.py:85
        self.assertEqual(report[0]["block_at"], 0x130)

    def assert_refused(self, reason, **change):
        cat, eng, block, rows, ids = self.world(**change)
        out, report = self.aw.add_alternates(block, rows, cat, ids, eng)
        self.assertEqual(out, block)                     # every byte and the length: nothing written or appended
        self.assertEqual(report, [dict(source_offset=AW_SRC, record_offset=AW_REC, object=7, status="refused",
                                       reason=reason, block_at=None)])

    def test_alternate_refused_no_mapped_id(self):
        self.assert_refused("object 7 has no mapped id", ids={k: v for k, v in AW_IDS.items() if k != 7})

    def test_alternate_refused_rigid_tag(self):
        self.assert_refused("alternate tag 5 is not a direct/anchored binding", alt=(5, 7))

    def test_alternate_refused_chain_mode(self):
        self.assert_refused("chain mode 3", mode=3)

    def test_alternate_refused_three_bindings(self):
        # defensive, fake-only: the engine's bindings() returns at most 2 entries (chain_mesh.py:16-22)
        self.assert_refused("more than one alternate", nbind=3)

    def test_alternate_refused_no_pattern(self):
        # review Minor 2: a zero pattern pointer (bindings() gives None, chain_mesh.py:21) is a refused line, not a
        # TypeError; the report's object is None and the wrapper prints it
        cat, eng, block, rows, ids = self.world(pattern=None)
        out, report = self.aw.add_alternates(block, rows, cat, ids, eng)
        self.assertEqual(out, block)
        self.assertEqual(report, [dict(source_offset=AW_SRC, record_offset=AW_REC, object=None, status="refused",
                                       reason="alternate has no pattern", block_at=None)])
        cat.directory = [dict(tag=1, offset=AW_SRC)]
        self.assertEqual(self.aw.alternate_targets(cat, ids, eng), set())
        eng.chain_writer.costume_physics = lambda cat_, ids_, *a, **k: (block, rows)
        eng.layout.layout = lambda source, cat_, full_physics=True: dict(ids=ids, dynamic=[2])
        printed = io.StringIO()
        with contextlib.redirect_stdout(printed):
            self.aw.install(eng)
            self.assertEqual(eng.chain_writer.costume_physics(cat, ids), (block, rows))
        self.assertEqual(printed.getvalue().splitlines()[1:],
                         ["alternate: 0x300 object None refused: alternate has no pattern"])

    def test_alternate_single_binding_no_report(self):
        cat, eng, block, rows, ids = self.world(nbind=1)
        self.assertEqual(self.aw.add_alternates(block, rows, cat, ids, eng), (block, []))

    def test_alternate_slot_not_zero(self):
        cat, eng, block, rows, ids = self.world()
        block = block[:AW_REC + 0x60] + struct.pack(">I", 0x10)
        with self.assertRaisesRegex(ValueError, r"0x40: \+0x60 already holds 0x10"):
            self.aw.add_alternates(block, rows, cat, ids, eng)

    def test_targets_match_blocks(self):
        cat = _AwCat({0x10: (-2, 5), 0x20: (-2, 7), 0x30: (-2, 6), 0x40: (-2, 8), 0x50: (5, 8)},
                     directory=[(1, 0x300), (1, 0x400), (1, 0x500), (3, 0x600), (1, 0x700), (1, 0x800)])
        binds = {0x300: [AW_MAIN, (0x20, 0x80, 0x90, None, None)],   # written: object 7 has id 3
                 0x400: [AW_MAIN, (0x30, 0x80, 0x90, None, None)],   # refused: object 6 has no mapped id
                 0x500: [AW_MAIN],                                   # no alternate
                 0x600: [AW_MAIN, (0x40, 0x80, 0x90, None, None)],   # a tag-3 row: neither user may read it as a chain
                 0x700: [AW_MAIN, (0x40, 0x80, 0x90, None, None)],   # review: refused, chain mode 3 (object 8 mapped)
                 0x800: [AW_MAIN, (0x50, 0x80, 0x90, None, None)]}   # review: refused, tag 5 (object 8 mapped)
        chains = {o: _AwChain(o) for o in binds}
        chains[0x700] = _AwChain(0x700, mode=3)
        eng = _AwEngine(cat, chains, binds)
        records = [0x40, 0xA4, 0x108, 0x16C, 0x1D0, 0x234]   # the tag-3 row gets a zero slot of its own (0x16C):
        rows = [dict(kind=1, source_offset=o, record_offset=r)   # read as a chain, it would be written, not refused
                for o, r in zip((0x300, 0x400, 0x500), records)]
        rows.append(dict(kind=3, source_offset=0x600, record_offset=0x16C))
        rows += [dict(kind=1, source_offset=0x700, record_offset=0x1D0), dict(kind=1, source_offset=0x800,
                                                                             record_offset=0x234)]
        out, report = self.aw.add_alternates(_aw_block(0x298, records), rows, cat, AW_IDS, eng)
        self.assertEqual([(r["source_offset"], r["status"], r["reason"]) for r in report],
                         [(0x300, "written", None), (0x400, "refused", "object 6 has no mapped id"),
                          (0x700, "refused", "chain mode 3"),
                          (0x800, "refused", "alternate tag 5 is not a direct/anchored binding")])
        written = {r["object"] for r in report if r["status"] == "written"}
        self.assertEqual(written, {7})                   # non-empty: the agreement below is not between two empties
        self.assertEqual(self.aw.alternate_targets(cat, AW_IDS, eng), written)

    def install_world(self, alternates=True):
        """An engine whose chain writer and layout are fakes of the originals (their real signatures,
        doa2u_chain_writer.py:21 and doa2u_layout.py:21), each recording what it received."""
        cat = _AwCat({0x10: (-2, 5), 0x20: (-2, 7), 0x40: (5, 8)}, directory=[(1, 0x300), (1, 0x400), (3, 0x600)])
        binds = {0x300: [AW_MAIN, (0x20, 0x80, 0x90, None, None)] if alternates else [AW_MAIN],
                 0x400: [AW_MAIN, (0x40, 0x80, 0x90, None, None)] if alternates else [AW_MAIN],  # tag 5: refused,
                 0x600: [AW_MAIN]}                                                             # its object 8 has an id
        eng = _AwEngine(cat, {o: _AwChain(o) for o in binds}, binds)
        block = _aw_block(0x108, [0x40, 0xA4])
        rows = [dict(kind=1, source_offset=0x300, record_offset=0x40), dict(kind=1, source_offset=0x400, record_offset=0xA4)]
        calls = []

        def costume_physics(cat_, ids_, selected=None, include_soft=True, include_copies=True):
            calls.append(("physics", cat_, ids_, selected, include_soft, include_copies))
            return block, rows

        def layout(source, cat_, full_physics=True):
            calls.append(("layout", source, cat_, full_physics))
            return dict(ids=dict(AW_IDS), dynamic=[2, 9] if full_physics else [2], fitted={"x": 1})

        eng.chain_writer.costume_physics = costume_physics
        eng.layout.layout = layout
        return cat, eng, block, rows, calls

    def test_install_wraps_both(self):
        cat, eng, block, rows, calls = self.install_world()
        originals = (eng.chain_writer.costume_physics, eng.layout.layout)
        printed = io.StringIO()
        with contextlib.redirect_stdout(printed):
            self.assertIsNone(self.aw.install(eng))
            got_block, got_rows = eng.chain_writer.costume_physics(cat, AW_IDS)
        self.assertIsNot(eng.chain_writer.costume_physics, originals[0])
        self.assertIsNot(eng.layout.layout, originals[1])
        want_block, want_report = self.aw.add_alternates(block, rows, cat, AW_IDS, eng)
        self.assertEqual(got_block, want_block)
        self.assertGreater(len(got_block), len(block))
        self.assertNotEqual(got_block[0xA0:0xA4], bytes(4))              # the written chain's slot
        self.assertEqual(got_block[0x104:0x108], bytes(4))               # the refused chain's slot stays 0
        self.assertIs(got_rows, rows)
        self.assertEqual(calls, [("physics", cat, AW_IDS, None, True, True)])
        self.assertEqual(printed.getvalue().splitlines(), [
            "alternate: writer installed (pid %d, base None)" % os.getpid(),
            "alternate: 0x300 object 7 written at 0x%x" % want_report[0]["block_at"],
            "alternate: 0x400 object 8 refused: alternate tag 5 is not a direct/anchored binding"])
        # selected, include_soft and include_copies reach the original unchanged, positional or by keyword
        del calls[:]
        with contextlib.redirect_stdout(io.StringIO()):
            eng.chain_writer.costume_physics(cat, AW_IDS, {0x300}, False, False)
            eng.chain_writer.costume_physics(cat, AW_IDS, selected={0x400}, include_soft=False, include_copies=False)
        self.assertEqual([c[3:] for c in calls], [({0x300}, False, False), ({0x400}, False, False)])
        # the layout: full physics adds the alternate target 7 (sorted in), never the refused chain's 8
        del calls[:]
        full = dict(ids=AW_IDS, dynamic=[2, 7, 9], fitted={"x": 1})
        self.assertEqual(eng.layout.layout("SRC", cat), full)
        self.assertEqual(eng.layout.layout("SRC", cat, True), full)
        self.assertEqual(eng.layout.layout("SRC", cat, full_physics=True), full)
        # full_physics False, positional as doa2u_body_writer.py:82 passes it, and by keyword: the original's result
        stiff = dict(ids=AW_IDS, dynamic=[2], fitted={"x": 1})
        self.assertEqual(eng.layout.layout("SRC", cat, False), stiff)
        self.assertEqual(eng.layout.layout("SRC", cat, full_physics=False), stiff)
        self.assertEqual([(c[1], c[3]) for c in calls], [("SRC", True)] * 3 + [("SRC", False)] * 2)
        # no alternate: both return what the originals return
        cat, eng, block, rows, calls = self.install_world(alternates=False)
        with contextlib.redirect_stdout(io.StringIO()):
            self.aw.install(eng)
            self.assertEqual(eng.chain_writer.costume_physics(cat, AW_IDS), (block, rows))
        self.assertEqual(eng.layout.layout("SRC", cat), dict(ids=AW_IDS, dynamic=[2, 9], fitted={"x": 1}))

    # ---- the process shape (P4): argv, the two modes, and the three refusals before anything runs
    def engine_modules(self, engine_zip, origin=None):
        """sys.modules entries standing for the engine modules step mode reaches through importlib; `seen` records each
        run of the editor worker's main with its argv and the costume_physics installed at that moment."""
        seen = []

        def module(name, **attrs):
            m = types.ModuleType(name)
            m.__dict__.update(attrs)
            return m

        body = module("doa2u_body_writer")
        body.__spec__ = importlib.machinery.ModuleSpec(
            "doa2u_body_writer", None, origin=origin or os.path.join(engine_zip, "doa2u_body_writer.py"))
        mods = {
            "doa2u_body_writer": body,
            "doa2u_chain_writer": module("doa2u_chain_writer", costume_physics=lambda *a, **k: None,
                                         bindings=lambda cat, chain: [], Chain=types.SimpleNamespace(read=None),
                                         mapped_destinations=lambda *a: None, append=_engine_append, put=_engine_put),
            "doa2u_layout": module("doa2u_layout", layout=lambda *a, **k: None),
            "doa2u_normal_writer": module("doa2u_normal_writer", normal_program=lambda *a: 0),
            "numpy": module("numpy", eye=lambda n: ("eye", n)),
            "tools.character_editor_app.worker": module("tools.character_editor_app.worker", main=lambda: seen.append(
                (list(sys.argv[1:]), sys.modules["doa2u_chain_writer"].costume_physics))),
        }
        return mods, seen

    def run_main(self, argv, pivot, mods):
        out, err = io.StringIO(), io.StringIO()
        with mock.patch.object(self.aw, "_pivot", lambda: pivot), mock.patch.dict(sys.modules, mods), \
                mock.patch.object(sys, "argv", ["alt_worker.py"] + argv), \
                contextlib.redirect_stdout(out), contextlib.redirect_stderr(err):
            code = self.aw.main(argv)
        return code, out.getvalue(), err.getvalue()

    def test_argv(self):
        pivot = _AwPivot(os.path.join(self.tmp, "engine.zip"))
        mods, seen = self.engine_modules(pivot.engine_zip)
        executed = []
        cli = types.ModuleType("tools.doa2u_resources.cli")
        cli.script = lambda name, config, log, mode=None: executed.append(("original", name, config, log, mode))
        cli.execute = lambda command, log: executed.append(("execute", list(command), log))
        mods["tools.doa2u_resources.cli"] = cli
        # top mode: --alt-base X leaves argv before the editor main; the body writer step runs as the step command
        code, _, err = self.run_main(["--build", "r.json", "--alt-base", "pivot", "--output", "out"], pivot, mods)
        self.assertEqual((code, err), (0, ""))
        self.assertEqual([s[0] for s in seen], [["--build", "r.json", "--output", "out"]])
        self.assertEqual(pivot.calls, ["bootstrap"])
        cli.script("research/doa2u_body_writer.py", "cfg.json", "log.txt", "basic")
        cli.script("research/doa2u_body_writer.py", "cfg2.json", "log2.txt")
        cli.script("research/fit_doa2u_conversion.py", "cfg3.json", "log3.txt", "prepare")
        me = os.path.abspath(self.aw.__file__)
        step = [sys.executable, "-X", "utf8", "-E", "-s", "-B", me, "--alt-step", "--alt-base", "pivot", "--step",
                "doa2u_body_writer"]
        self.assertEqual(executed, [("execute", step + ["basic", "--config", "cfg.json"], "log.txt"),
                                    ("execute", step + ["--config", "cfg2.json"], "log2.txt"),
                                    ("original", "research/fit_doa2u_conversion.py", "cfg3.json", "log3.txt",
                                     "prepare")])
        # step mode, base editor: the wrapper is installed, then the editor main runs with the alt flags removed
        del seen[:]
        pivot = _AwPivot(pivot.engine_zip)
        original = mods["doa2u_chain_writer"].costume_physics
        code, out, err = self.run_main(["--alt-step", "--alt-base", "editor", "--step", "doa2u_body_writer", "basic",
                                        "--config", "c.json"], pivot, mods)
        self.assertEqual((code, err), (0, ""))
        self.assertEqual(len(seen), 1)
        self.assertEqual(seen[0][0], ["--step", "doa2u_body_writer", "basic", "--config", "c.json"])
        self.assertIsNot(seen[0][1], original)
        self.assertEqual(pivot.calls, ["bootstrap"])
        self.assertIn("alternate: writer installed (pid %d, base editor)" % os.getpid(), out.splitlines())
        # step mode, base pivot: pivot_worker.step_mode gets the same argv, the wrapper already installed
        mods, seen = self.engine_modules(pivot.engine_zip)
        pivot = _AwPivot(pivot.engine_zip)
        original = mods["doa2u_chain_writer"].costume_physics
        code, out, err = self.run_main(["--alt-step", "--alt-base", "pivot", "--step", "doa2u_body_writer",
                                        "--config", "c.json"], pivot, mods)
        self.assertEqual((code, err, seen), (0, "", []))
        self.assertEqual(pivot.calls[0], "bootstrap")
        self.assertEqual(pivot.calls[1][:2], ("step_mode", ["--step", "doa2u_body_writer", "--config", "c.json"]))
        self.assertEqual(len(pivot.calls), 2)
        self.assertIsNotNone(pivot.calls[1][2])
        self.assertIsNot(pivot.calls[1][2], original)
        self.assertIn("alternate: writer installed (pid %d, base pivot)" % os.getpid(), out.splitlines())
        # a missing or unknown base: exit 3 with the reason, nothing run
        for argv, reason in ((["--build", "r.json"], "no --alt-base given (editor or pivot)"),
                             (["--alt-step", "--step", "doa2u_body_writer"], "no --alt-base given (editor or pivot)"),
                             (["--alt-base", "eye", "--build", "r.json"], "unknown --alt-base 'eye' (editor or pivot)"),
                             (["--build", "r.json", "--alt-base"], "unknown --alt-base None (editor or pivot)")):
            pivot = _AwPivot(pivot.engine_zip)
            mods, seen = self.engine_modules(pivot.engine_zip)
            code, out, err = self.run_main(argv, pivot, mods)
            self.assertEqual((code, err, out, pivot.calls, seen), (3, "alternate: refused: %s\n" % reason, "", [], []),
                             argv)

    def test_refused_without_engine_zip(self):
        # the real pivot_worker (loaded by file path) under this interpreter, which is not the editor's
        mods, seen = self.engine_modules(os.path.join(self.tmp, "engine.zip"))
        out, err = io.StringIO(), io.StringIO()
        argv = ["--alt-step", "--alt-base", "editor", "--step", "doa2u_body_writer", "--config", "c.json"]
        path, environ = list(sys.path), os.environ.get("DOA4_EDITOR_BUNDLE")
        with mock.patch.dict(sys.modules, mods), contextlib.redirect_stdout(out), contextlib.redirect_stderr(err):
            code = self.aw.main(argv)
        self.assertEqual(code, 3)
        self.assertRegex(err.getvalue(), r"^alternate: refused: .* is not the editor's embedded Python "
                                         r"\(no engine\.zip / worker\.py in .*\)\n$")
        self.assertEqual((out.getvalue(), seen, list(sys.path), os.environ.get("DOA4_EDITOR_BUNDLE")),
                         ("", [], path, environ))
        self.assertEqual(os.path.normcase(self.aw._pivot().__file__),
                         os.path.normcase(os.path.join(PACKAGE_DIR, "pivot_worker.py")))

    def test_refused_without_body_writer(self):
        engine_zip = os.path.join(self.tmp, "engine.zip")
        for origin, where in ((None, "None"), (os.path.join(self.tmp, "elsewhere", "doa2u_body_writer.py"), "elsewhere")):
            pivot = _AwPivot(engine_zip)
            mods, seen = self.engine_modules(engine_zip, origin)
            original = mods["doa2u_chain_writer"].costume_physics
            if origin is None:
                del mods["doa2u_body_writer"]            # not importable at all (nothing on sys.path provides it)
            code, out, err = self.run_main(["--alt-step", "--alt-base", "editor", "--step", "doa2u_body_writer",
                                            "--config", "c.json"], pivot, mods)
            self.assertEqual((code, out, seen, pivot.calls), (3, "", [], ["bootstrap"]), where)
            self.assertRegex(err, r"^alternate: refused: doa2u_body_writer not found in .*engine\.zip \(found .*%s.*\)\n$"
                             % where, where)
            self.assertIs(mods["doa2u_chain_writer"].costume_physics, original)

    def test_refused_wrapped_attribute_missing(self):
        engine_zip = os.path.join(self.tmp, "engine.zip")
        for module, name in (("doa2u_chain_writer", "costume_physics"), ("doa2u_layout", "layout")):
            pivot = _AwPivot(engine_zip)
            mods, seen = self.engine_modules(engine_zip)
            delattr(mods[module], name)
            kept = {m: dict(vars(mods[m])) for m in ("doa2u_chain_writer", "doa2u_layout")}
            for base in ("editor", "pivot"):
                code, out, err = self.run_main(["--alt-step", "--alt-base", base, "--step", "doa2u_body_writer",
                                                "--config", "c.json"], pivot, mods)
                self.assertEqual((code, out, err, seen), (3, "", "alternate: refused: %s has no %s\n" % (module, name),
                                                          []), (module, base))
                self.assertEqual({m: dict(vars(mods[m])) for m in kept}, kept)   # nothing installed half-way
            self.assertEqual(pivot.calls, ["bootstrap", "bootstrap"])

    def test_refused_engine_name_missing(self):
        # the other names the writer reads (load_engine): a missing one, or a module that cannot be imported at all
        # (nothing on this sys.path provides doa2u_layout), refuses the same way, before anything is installed
        engine_zip = os.path.join(self.tmp, "engine.zip")
        for module, name, reason in (("doa2u_chain_writer", "bindings", "doa2u_chain_writer has no bindings"),
                                     ("doa2u_normal_writer", "normal_program",
                                      "doa2u_normal_writer has no normal_program"),
                                     ("doa2u_layout", None, "cannot import doa2u_layout: ")):
            pivot = _AwPivot(engine_zip)
            mods, seen = self.engine_modules(engine_zip)
            original = mods["doa2u_chain_writer"].costume_physics
            if name:
                delattr(mods[module], name)
            else:
                del mods[module]
            code, out, err = self.run_main(["--alt-step", "--alt-base", "editor", "--step", "doa2u_body_writer",
                                            "--config", "c.json"], pivot, mods)
            self.assertEqual((code, out, seen, pivot.calls), (3, "", [], ["bootstrap"]), reason)
            self.assertTrue(err.startswith("alternate: refused: " + reason), err)
            self.assertIs(mods["doa2u_chain_writer"].costume_physics, original)

    def test_refused_pivot_worker_unloadable(self):
        # review Minor 3: pivot_worker.py that cannot be loaded is a refusal (exit 3), never a traceback
        missing = os.path.join(self.tmp, "gone", "pivot_worker.py")
        mods, seen = self.engine_modules(os.path.join(self.tmp, "engine.zip"))
        for argv in (["--alt-step", "--alt-base", "editor", "--step", "doa2u_body_writer", "--config", "c.json"],
                     ["--alt-base", "pivot", "--build", "r.json"]):
            out, err = io.StringIO(), io.StringIO()
            with mock.patch.object(self.aw, "PIVOT_WORKER", missing), mock.patch.dict(sys.modules, mods), \
                    contextlib.redirect_stdout(out), contextlib.redirect_stderr(err):
                code = self.aw.main(argv)
            self.assertEqual((code, out.getvalue(), seen), (3, "", []), argv)
            self.assertTrue(err.getvalue().startswith("alternate: refused: cannot load %s (FileNotFoundError: " % missing),
                            err.getvalue())

    def test_pivot_worker_unchanged(self):
        # pivot_worker.py's SHA-256 is in every pivot reuse key (design D3): it may not change at all; alt_worker runs
        # its _bootstrap on both bases and its step_mode on base pivot
        with open(os.path.join(PACKAGE_DIR, "pivot_worker.py"), "rb") as f:
            data = f.read().replace(bytes([13]), b"")
        self.assertEqual(_sha256_of(data), self.PIVOT_WORKER_SHA256)


# ------------------------------------------- fix 3 Task 1: solid_worker.py, DOA2U direct-route materials solid (P1, P2)
# The rule statement as the engine writes it (doa2u_body_writer.py:155, the second of its two statements), the decoy
# with the identical right-hand side OUTSIDE main (defined first, so a first-match patch takes the decoy), the comment
# that is no code, and the per-draw flag that follows the blend (:158 `int(blend)`, :172 `8 if s[0] else 2`).
SW_LINE_155 = "route=m.flags&7;blend=route in (1,3,4) or opacity<1"
SW_FIXTURE = (
    "class _M:\n"
    "    def __init__(self, flags):\n"
    "        self.flags = flags\n"
    "def decoy(route, opacity):\n"
    "    blend=route in (1,3,4) or opacity<1\n"
    "    return blend\n"
    "def main(cases=()):\n"
    "    out = []\n"
    "    # " + SW_LINE_155 + "  (a comment is not code)\n"
    "    for oi in (0,):\n"
    "        for flags, opacity in cases:\n"
    "            m = _M(flags)\n"
    "            " + SW_LINE_155 + "\n"
    "            state = (int(blend), 6)\n"
    "            out.append((route, blend, 8 if state[0] else 2))\n"
    "    return out\n")
SW_P1_TEXT = "blend=route in (1,3,4) or (opacity<1 and route not in (0,2,6,7))"   # P1, verbatim
SW_OPACITIES = (1.0, 0.9, 0.5, 0.0)


class _SwOut(io.StringIO):
    """stdout that records, per write, the module sys.modules holds for the body writer at that moment."""

    def __init__(self):
        super().__init__()
        self.at = []

    def write(self, s):
        self.at.append((s, sys.modules.get("doa2u_body_writer")))
        return super().write(s)


class SolidWorkerTests(TempCase):
    # alt_worker.py (updated for issue #30 -X utf8 -E -s -B isolation), sha256 with CR bytes removed
    ALT_WORKER_SHA256 = "a38eb1ae86a38a185a59340c2ab27c1590dbcf3de1092e90b49f7ceb95e2b730"

    def setUp(self):
        super().setUp()
        from tools.doa2u_importer import solid_worker
        self.sw = solid_worker
        self.engine_zip = os.path.join(self.tmp, "engine.zip")

    # ---- P1: the rule (one statement, in main only) and the predicate
    def test_patch_rewrites_one_statement(self):
        self.assertEqual(SW_FIXTURE.count(SW_LINE_155), 2)                 # precondition: the code line + the comment
        before = ast.parse(SW_FIXTURE)
        after = self.sw.patch_tree(SW_FIXTURE, "fx.py")
        old, new = ast.unparse(before).splitlines(), ast.unparse(after).splitlines()
        self.assertEqual(len(old), len(new))
        changed = [i for i in range(len(old)) if old[i] != new[i]]
        self.assertEqual(len(changed), 1, changed)                             # exactly one rewrite
        self.assertEqual(new[changed[0]].strip(), ast.unparse(ast.parse(SW_P1_TEXT)))
        decoy = next(n for n in after.body if isinstance(n, ast.FunctionDef) and n.name == "decoy")
        self.assertEqual(ast.unparse(decoy.body[0]), "blend = route in (1, 3, 4) or opacity < 1")   # untouched
        main = next(n for n in after.body if isinstance(n, ast.FunctionDef) and n.name == "main")
        rules = [n for n in ast.walk(main) if isinstance(n, ast.Assign) and ast.unparse(n.targets[0]) == "blend"]
        self.assertEqual([ast.unparse(n) for n in rules], [ast.unparse(ast.parse(SW_P1_TEXT))])
        ns = {}
        exec(self.sw.patch_source(SW_FIXTURE, "fx.py"), ns)                    # the compiled form behaves the same
        self.assertEqual((ns["decoy"](0, 0.5), ns["main"]([(0, 0.5)])), (True, [(0, False, 2)]))

    def test_rule_table(self):
        ns = {}
        exec(self.sw.patch_source(SW_FIXTURE, "fx.py"), ns)
        cases = [(route, opacity) for route in range(8) for opacity in SW_OPACITIES]
        # flags carry bits above the route (0x28) so only `flags & 7` decides
        got = ns["main"]([(route | 0x28, opacity) for route, opacity in cases])
        self.assertEqual(len(got), 32)
        want = [(route, route in (1, 3, 4) or (opacity < 1 and route == 5),
                 8 if route in (1, 3, 4) or (opacity < 1 and route == 5) else 2) for route, opacity in cases]
        self.assertEqual(got, want)
        # NOT the editor's rule: exactly the 12 cases route 0/2/6/7 x opacity < 1 differ from it
        plain = {}
        exec(compile(SW_FIXTURE, "fx.py", "exec"), plain)
        old = plain["main"]([(route | 0x28, opacity) for route, opacity in cases])
        self.assertEqual(sorted(c for c, a, b in zip(cases, old, got) if a != b),
                         [(r, o) for r in (0, 2, 6, 7) for o in (0.0, 0.5, 0.9)])

    def test_solid_predicate(self):
        self.assertEqual(self.sw.SOLID_ROUTES, (0, 2, 6, 7))
        self.assertIs(self.sw.solid(0, 0.9), True)
        self.assertIs(self.sw.solid(1, 0.5), False)
        self.assertIs(self.sw.solid(5, 0.5), False)
        self.assertIs(self.sw.solid(2, 1.0), False)
        plain, patched = {}, {}
        exec(compile(SW_FIXTURE, "fx.py", "exec"), plain)
        exec(self.sw.patch_source(SW_FIXTURE, "fx.py"), patched)
        for route in range(8):
            for opacity in SW_OPACITIES:
                self.assertEqual(self.sw.solid(route, opacity), route in (0, 2, 6, 7) and opacity < 1, (route, opacity))
                # solid() names exactly the materials the patch turns: blended before, solid after
                turned = plain["main"]([(route, opacity)])[0][1] and not patched["main"]([(route, opacity)])[0][1]
                self.assertEqual(self.sw.solid(route, opacity), turned, (route, opacity))

    def test_alt_worker_unchanged(self):
        # alt_worker.py's SHA-256 is in 175 alternate keys (reuse.py:157-164) and solid_worker runs its main in both
        # modes: it may not change at all (pivot_worker.py is pinned by AlternateWriterTests.test_pivot_worker_unchanged)
        with open(os.path.join(PACKAGE_DIR, "alt_worker.py"), "rb") as f:
            data = f.read().replace(bytes([13]), b"")
        self.assertEqual(_sha256_of(data), self.ALT_WORKER_SHA256)

    def test_list_shape(self):
        """data/solid_assets.json as shipped (P3). Count: the Task 1 census (np_runs/d2u2lk/fix3/t1/census.py +
        census_list.py over the 251 recipe assets, 2026-12-01): 18 assets. The repo holds no asset -> character table;
        expected_outputs.json records each asset's route(s) = convert.route_for(character), so a listed asset whose
        routes are exactly ['editor'] has a character outside split.PIVOT_CHARACTERS."""
        from tools.doa2u_importer import convert
        path = os.path.join(PACKAGE_DIR, "data", "solid_assets.json")
        with open(path, "rb") as f:
            data = f.read().replace(bytes([13]), b"")
        doc = json.loads(data.decode("utf-8"))
        self.assertEqual(sorted(doc), ["assets", "format", "note"])
        self.assertEqual(doc["format"], 1)
        assets = doc["assets"]
        self.assertTrue(assets and all(isinstance(a, str) for a in assets))
        self.assertEqual(assets, sorted(set(assets)))
        self.assertEqual(len(assets), 18)
        self.assertEqual(data, (json.dumps(doc, indent=1, sort_keys=True) + "\n").encode("utf-8"))
        with open(os.path.join(PACKAGE_DIR, "data", "expected_outputs.json"), encoding="utf-8") as f:
            outputs = json.load(f)["outputs"]
        self.assertEqual([a for a in assets if a not in outputs], [])           # every name in the recipe list
        self.assertEqual({a: sorted(outputs[a]) for a in assets if sorted(outputs[a]) != ["editor"]}, {})
        self.assertEqual(sorted(set(convert.route_for(c) for c in split.PIVOT_CHARACTERS)), ["pivot"])
        alternates = convert.load_alternate_assets()
        self.assertEqual([a for a in assets if a not in alternates], [])        # every name on alternate_assets.json

    # ---- P2: the process shape (argv, the two modes, the refusals before anything runs)
    def modules(self, source=SW_FIXTURE):
        """sys.modules entries for the engine modules both workers reach through importlib (as AlternateWriterTests
        .engine_modules), the body writer with a spec whose loader returns `source`; `seen` records each run of the
        editor worker's main: its argv, the costume_physics and the body writer module installed at that moment."""
        seen, sources = [], []

        def module(name, **attrs):
            m = types.ModuleType(name)
            m.__dict__.update(attrs)
            return m

        def get_source(name):
            sources.append(name)
            return source

        body = module("doa2u_body_writer")
        body.__spec__ = importlib.machinery.ModuleSpec(
            "doa2u_body_writer", types.SimpleNamespace(get_source=get_source),
            origin=os.path.join(self.engine_zip, "doa2u_body_writer.py"))
        mods = {
            "doa2u_body_writer": body,
            "doa2u_chain_writer": module("doa2u_chain_writer", costume_physics=lambda *a, **k: None,
                                         bindings=lambda cat, chain: [], Chain=types.SimpleNamespace(read=None),
                                         mapped_destinations=lambda *a: None, append=_engine_append, put=_engine_put),
            "doa2u_layout": module("doa2u_layout", layout=lambda *a, **k: None),
            "doa2u_normal_writer": module("doa2u_normal_writer", normal_program=lambda *a: 0),
            "numpy": module("numpy", eye=lambda n: ("eye", n)),
            "tools.character_editor_app.worker": module("tools.character_editor_app.worker", main=lambda: seen.append(
                (list(sys.argv[1:]), sys.modules["doa2u_chain_writer"].costume_physics,
                 sys.modules.get("doa2u_body_writer")))),
        }
        return mods, seen, sources

    def run_main(self, argv, pivot, mods):
        """solid.main(argv) with each alt module loaded through the real _alt() seam, its _pivot returning `pivot`
        (and counting the calls: alt.main's first act is _pivot()). (code, stdout stream, stderr text, alt modules,
        alt.main runs)."""
        loaded, alt_runs = [], []
        real = self.sw._alt

        def alt():
            a = real()
            a._pivot = lambda: (alt_runs.append(a), pivot)[1]
            loaded.append(a)
            return a

        out, err = _SwOut(), io.StringIO()
        with mock.patch.object(self.sw, "_alt", alt), mock.patch.dict(sys.modules, mods), \
                mock.patch.object(sys, "argv", ["solid_worker.py"] + argv), \
                contextlib.redirect_stdout(out), contextlib.redirect_stderr(err):
            code = self.sw.main(argv)
        return code, out, err.getvalue(), loaded, alt_runs

    def test_argv(self):
        me = os.path.abspath(self.sw.__file__)
        self.assertEqual(os.path.normcase(os.path.dirname(me)), os.path.normcase(PACKAGE_DIR))
        self.assertEqual((self.sw.STEP_FLAG, self.sw.REFUSED_EXIT), ("--solid-step", 3))
        # top mode: alt's top mode runs (its bootstrap, the editor main without --alt-base); the body writer step runs
        # as P2's command, every other step through the original script; the rule is not installed in this process
        pivot = _AwPivot(self.engine_zip)
        mods, seen, sources = self.modules()
        executed = []
        cli = types.ModuleType("tools.doa2u_resources.cli")
        cli.script = lambda name, config, log, mode=None: executed.append(("original", name, config, log, mode))
        cli.execute = lambda command, log: executed.append(("execute", list(command), log))
        mods["tools.doa2u_resources.cli"] = cli
        code, out, err, loaded, runs = self.run_main(["--build", "r.json", "--alt-base", "editor", "--output", "out"],
                                                     pivot, mods)
        self.assertEqual((code, err, out.getvalue(), sources), (0, "", "", []))
        self.assertEqual((len(loaded), runs), (1, loaded))                      # one fresh alt, its main ran once
        self.assertEqual(os.path.normcase(loaded[0].__file__), os.path.normcase(os.path.join(PACKAGE_DIR, "alt_worker.py")))
        self.assertEqual(pivot.calls, ["bootstrap"])
        self.assertEqual([(s[0], s[2]) for s in seen], [(["--build", "r.json", "--output", "out"],
                                                         mods["doa2u_body_writer"])])
        cli.script("research/doa2u_body_writer.py", "cfg.json", "log.txt", "basic")
        cli.script("research/doa2u_body_writer.py", "cfg2.json", "log2.txt")
        cli.script("research/fit_doa2u_conversion.py", "cfg3.json", "log3.txt", "prepare")
        step = [sys.executable, "-X", "utf8", "-E", "-s", "-B", me, "--solid-step", "--alt-step", "--alt-base",
                "editor", "--step", "doa2u_body_writer"]
        self.assertEqual(executed, [("execute", step + ["basic", "--config", "cfg.json"], "log.txt"),
                                    ("execute", step + ["--config", "cfg2.json"], "log2.txt"),
                                    ("original", "research/fit_doa2u_conversion.py", "cfg3.json", "log3.txt",
                                     "prepare")])
        # step mode: the rule is installed (patched module in sys.modules, MARK) inside alt's install, before alt's
        # writer; then alt runs the editor main with --solid-step, --alt-step and --alt-base editor removed
        pivot = _AwPivot(self.engine_zip)
        mods, seen, sources = self.modules()
        body, original = mods["doa2u_body_writer"], mods["doa2u_chain_writer"].costume_physics
        code, out, err, loaded, runs = self.run_main(
            ["--solid-step", "--alt-step", "--alt-base", "editor", "--step", "doa2u_body_writer", "basic", "--config",
             "c.json"], pivot, mods)
        self.assertEqual((code, err, sources), (0, "", ["doa2u_body_writer"]))
        self.assertEqual((len(loaded), runs, pivot.calls), (1, loaded, ["bootstrap"]))
        self.assertEqual(len(seen), 1)
        argv, physics, writer = seen[0]
        self.assertEqual(argv, ["--step", "doa2u_body_writer", "basic", "--config", "c.json"])
        self.assertIsNot(physics, original)                                    # alt's wrapper, from this alt module
        self.assertEqual((physics.__module__, physics.__qualname__), (loaded[0].__name__, "install.<locals>.costume_physics"))
        self.assertIsNot(writer, body)                                         # the patched module, under its name
        self.assertEqual(writer.__name__, "doa2u_body_writer")
        self.assertEqual((writer.main([(0, 0.5)]), writer.main([(5, 0.5)]), writer.decoy(0, 0.5)),
                         ([(0, False, 2)], [(5, True, 8)], True))
        lines = out.getvalue().splitlines()
        mark = self.sw.MARK % os.getpid()
        self.assertEqual(mark, "solid: rule installed in doa2u_body_writer (pid %d)" % os.getpid())
        installed = "alternate: writer installed (pid %d, base editor)" % os.getpid()
        self.assertEqual((lines.count(mark), lines.count(installed)), (1, 1))
        self.assertLess(lines.index(mark), lines.index(installed))
        self.assertEqual([w for s, w in out.at if s.startswith("solid: rule installed")], [writer])   # MARK after the patch

    def test_refuses_no_match(self):
        line = "            " + SW_LINE_155 + "\n"
        no_rule = SW_FIXTURE.replace(line, "            route=m.flags&7;blend=route in (1,3,4)\n")
        no_main = SW_FIXTURE.replace("def main(", "def other(")
        self.assertEqual((no_rule.count(line), no_main.count(line)), (0, 1))  # the decoy (and comment) stay in both
        origin = os.path.join(self.engine_zip, "doa2u_body_writer.py")
        for source, reason in (
                (no_rule, "%s: found 0 statements 'blend = route in (1, 3, 4) or opacity < 1' in def main, expected "
                          "exactly 1" % origin),
                (no_main, "%s: found 0 top-level 'def main', expected 1" % origin)):
            self.assert_refused(source, reason)

    def test_refuses_two_matches(self):
        line = "            " + SW_LINE_155 + "\n"
        two = SW_FIXTURE.replace(line, line + "            if oi:\n                pass\n            else:\n"
                                              "                blend=route in (1,3,4) or opacity<1\n")
        self.assertEqual(two.count("blend=route in (1,3,4) or opacity<1"), 4)   # decoy, comment, rule, the second
        self.assert_refused(two, "%s: found 2 statements 'blend = route in (1, 3, 4) or opacity < 1' in def main, "
                                 "expected exactly 1" % os.path.join(self.engine_zip, "doa2u_body_writer.py"))

    def assert_refused(self, source, reason):
        """Step mode over `source`: solid's own refusal (stderr names it; exit 3 alone is not evidence, alt's
        bootstrap refusal under this interpreter also gives 3), nothing installed, the editor main never ran."""
        pivot = _AwPivot(self.engine_zip)
        mods, seen, sources = self.modules(source)
        original = mods["doa2u_chain_writer"].costume_physics
        code, out, err, loaded, runs = self.run_main(
            ["--solid-step", "--alt-step", "--alt-base", "editor", "--step", "doa2u_body_writer", "--config",
             "c.json"], pivot, mods)
        self.assertEqual((code, err), (3, "solid: refused: %s\n" % reason))
        self.assertEqual((out.getvalue(), seen, sources, pivot.calls), ("", [], ["doa2u_body_writer"], ["bootstrap"]))
        self.assertIs(mods["doa2u_chain_writer"].costume_physics, original)

    def test_refuses_alt_worker_unloadable(self):
        # alt_worker.py that cannot be loaded is solid's refusal (exit 3), never a traceback, in both modes
        missing = os.path.join(self.tmp, "gone", "alt_worker.py")
        for argv in (["--solid-step", "--alt-step", "--alt-base", "editor", "--step", "doa2u_body_writer", "--config",
                      "c.json"], ["--alt-base", "editor", "--build", "r.json"]):
            mods, seen, sources = self.modules()
            out, err = io.StringIO(), io.StringIO()
            with mock.patch.object(self.sw, "ALT_WORKER", missing), mock.patch.dict(sys.modules, mods), \
                    contextlib.redirect_stdout(out), contextlib.redirect_stderr(err):
                code = self.sw.main(argv)
            self.assertEqual((code, out.getvalue(), seen, sources), (3, "", [], []), argv)
            self.assertTrue(err.getvalue().startswith("solid: refused: cannot load %s (FileNotFoundError: " % missing),
                            err.getvalue())

    def test_refuses_body_writer_without_source(self):
        # a body writer spec alt's check accepts (origin in engine.zip) but with no loader to read the source from
        pivot = _AwPivot(self.engine_zip)
        mods, seen, sources = self.modules()
        origin = mods["doa2u_body_writer"].__spec__.origin
        mods["doa2u_body_writer"].__spec__.loader = None
        original = mods["doa2u_chain_writer"].costume_physics
        code, out, err, loaded, runs = self.run_main(
            ["--solid-step", "--alt-step", "--alt-base", "editor", "--step", "doa2u_body_writer", "--config",
             "c.json"], pivot, mods)
        self.assertEqual((code, err), (3, "solid: refused: doa2u_body_writer not found or without a source loader "
                                          "(found %s)\n" % origin))
        self.assertEqual((out.getvalue(), seen, sources, pivot.calls), ("", [], [], ["bootstrap"]))
        self.assertIs(mods["doa2u_chain_writer"].costume_physics, original)

    def test_failed_module_not_left_installed(self):
        # the patched module raising while it executes is no refusal (it propagates, as in pivot_worker.step_mode), and
        # leaves no half-run module under the body writer's name for anything that imports it later
        pivot = _AwPivot(self.engine_zip)
        mods, seen, sources = self.modules(SW_FIXTURE + "raise RuntimeError('module body failed')\n")
        loaded = []
        real = self.sw._alt

        def alt():
            a = real()
            a._pivot = lambda: pivot
            loaded.append(a)
            return a

        out, err = io.StringIO(), io.StringIO()
        with mock.patch.object(self.sw, "_alt", alt), mock.patch.dict(sys.modules, mods), \
                contextlib.redirect_stdout(out), contextlib.redirect_stderr(err):
            with self.assertRaisesRegex(RuntimeError, "module body failed"):
                self.sw.main(["--solid-step", "--alt-step", "--alt-base", "editor", "--step", "doa2u_body_writer",
                              "--config", "c.json"])
            self.assertNotIn("doa2u_body_writer", sys.modules)
        self.assertEqual((out.getvalue(), err.getvalue(), seen, sources), ("", "", [], ["doa2u_body_writer"]))

    def test_pivot_base_refused(self):
        reason = ("base pivot: pivot_worker's step mode re-patches doa2u_body_writer from source and would drop the "
                  "solid rule")
        for argv in (["--alt-base", "pivot", "--build", "r.json"],
                     ["--solid-step", "--alt-step", "--alt-base", "pivot", "--step", "doa2u_body_writer", "--config",
                      "c.json"]):
            pivot = _AwPivot(self.engine_zip)
            mods, seen, sources = self.modules()
            code, out, err, loaded, runs = self.run_main(argv, pivot, mods)
            self.assertEqual((code, err), (3, "solid: refused: %s\n" % reason), argv)
            self.assertEqual((out.getvalue(), seen, sources, runs, pivot.calls), ("", [], [], [], []), argv)


# ---------------------------------------- fix 3 ruling F3-R14: the notices name our literal bytes in kinds 3 and 4
class ShaderNoticeTests(unittest.TestCase):
    """Fix 3 (Task 5) changed literal bytes of the kind 3 and kind 4 material shader recipes; those bytes are DOA4
    Online's own (MIT). The header's opening notice and THIRD_PARTY_NOTICES.md's DOA2U import patch section both say
    the literal bytes are the patch author's changes, so each must also name that exception (one sentence each)."""

    @staticmethod
    def _words(text):
        return " ".join(text.replace("//", " ").split())

    def test_header_notice_names_fix3_literal_bytes(self):
        with open(os.path.join(ROOT, "src", "doa2u_material_shaders.h"), encoding="utf-8") as f:
            text = f.read()
        self.assertEqual(text.count("#pragma once"), 1)
        notice = self._words(text.split("#pragma once")[0])      # the opening comment only, not the recipe comments
        self.assertIn("which are the patch authors' own changes", notice)            # the old text stays
        self.assertIn("Fix 3 (DOA4 Online, MIT): the kind 3 and kind 4 recipes' literal bytes also hold DOA4 Online's "
                      "own changed bytes", notice)

    def test_third_party_notice_names_fix3_literal_bytes(self):
        with open(os.path.join(ROOT, "THIRD_PARTY_NOTICES.md"), encoding="utf-8") as f:
            text = f.read()
        head = "### DOA2U import patch: the DOA2U costume runtime"
        self.assertEqual(text.count(head), 1)
        section = self._words(text.split(head)[1].split("\n### ")[0])
        self.assertIn("its author's own changed bytes are the literal bytes in those two headers", section)
        self.assertIn("Fix 3 is the exception: the literal bytes of the kind 3 and kind 4 material shader recipes in "
                      "`src/doa2u_material_shaders.h` also hold DOA4 Online's own changed bytes (MIT)", section)


class WorkerIsolationTests(TempCase):
    """Issue #30: worker and grandchild step processes run with -X utf8 -E -s -B so Windows Registry PythonPath and
    PYTHON* environment variables from another Python 3.12 installation cannot leak into the bundled Python."""

    def test_isolate_cli_wraps_python_and_leaves_native_tools_alone(self):
        from tools.doa2u_importer import pivot_worker
        seen = []
        cli = types.ModuleType("tools.doa2u_resources.cli")
        cli.execute = lambda command, log: seen.append((list(command), log))
        pivot_worker.isolate_cli(cli)
        # engine.zip's cli.script passes [sys.executable, "-B", worker.py, "--step", ...]
        cli.execute([sys.executable, "-B", "worker.py", "--step", "fit_doa2u_conversion", "--config", "c.json"], "l1")
        # already-isolated step command is not double-wrapped
        cli.execute([sys.executable, "-X", "utf8", "-E", "-s", "-B", "pivot_worker.py", "--step-mode"], "l2")
        # native helper executables pass through untouched
        cli.execute(["doa4_costume_probe.exe", "game", "in", "out", "--skeleton-batch"], "l3")
        self.assertEqual(seen, [
            ([sys.executable, "-X", "utf8", "-E", "-s", "-B", "worker.py", "--step", "fit_doa2u_conversion",
              "--config", "c.json"], "l1"),
            ([sys.executable, "-X", "utf8", "-E", "-s", "-B", "pivot_worker.py", "--step-mode"], "l2"),
            (["doa4_costume_probe.exe", "game", "in", "out", "--skeleton-batch"], "l3"),
        ])

    def test_editor_worker_isolates_cli_and_runs_worker_main(self):
        from tools.doa2u_importer import editor_worker, pivot_worker
        seen, main_calls = [], []
        cli = types.ModuleType("tools.doa2u_resources.cli")
        cli.execute = lambda command, log: seen.append((list(command), log))
        worker_mod = types.ModuleType("tools.character_editor_app.worker")
        worker_mod.main = lambda: main_calls.append("main")
        fake_pivot = types.SimpleNamespace(
            PivotRefused=pivot_worker.PivotRefused,
            _bootstrap=lambda: ("internal", "engine.zip"),
            isolate_cli=pivot_worker.isolate_cli,
        )
        mods = {"tools.doa2u_resources.cli": cli, "tools.character_editor_app.worker": worker_mod}
        with mock.patch.object(editor_worker, "_pivot", return_value=fake_pivot), \
                mock.patch.dict(sys.modules, mods):
            code = editor_worker.main()
        self.assertEqual((code, main_calls), (0, ["main"]))
        cli.execute([sys.executable, "-B", "worker.py", "--step", "prepare_doa2u_conversion"], "log")
        self.assertEqual(seen, [([sys.executable, "-X", "utf8", "-E", "-s", "-B", "worker.py", "--step",
                                  "prepare_doa2u_conversion"], "log")])

    def test_editor_worker_refuses_non_editor_python(self):
        from tools.doa2u_importer import editor_worker, pivot_worker
        def fail():
            raise pivot_worker.PivotRefused("not embedded python")
        fake_pivot = types.SimpleNamespace(PivotRefused=pivot_worker.PivotRefused, _bootstrap=fail,
                                           isolate_cli=pivot_worker.isolate_cli)
        err = io.StringIO()
        with mock.patch.object(editor_worker, "_pivot", return_value=fake_pivot), \
                mock.patch.object(sys, "stderr", err):
            code = editor_worker.main()
        self.assertEqual(code, editor_worker.REFUSED_EXIT)
        self.assertEqual(err.getvalue(), "editor: refused: not embedded python\n")


if __name__ == "__main__":
    unittest.main(verbosity=2)
