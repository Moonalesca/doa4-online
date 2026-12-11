"""Tests for DOA3 source validation and XBE pin/restore (tools/doa3_importer/sources.py).

Every fixture here is synthetic: no game file is read.

Run: py -3 -I -m unittest tests/tools/test_doa3_sources.py -v
"""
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

from tools.doa2u_importer import sources as doa2u_sources  # noqa: E402
from tools.doa3_importer import (  # noqa: E402
    DOA4_DIFFER,
    NO_WRITE,
    READ_ERROR,
    WRONG_DOA3,
    ImportRefused,
    load_data,
    sources,
)

XBE_BASE = 0x10000
CERT_OFF = 0x178
CERT_SIZE = 0x1EC
SEC_NAMES = [b".text", b".rdata", b".data"]
SEC_DATA = [random.Random(70 + i).randbytes(n) for i, n in enumerate((0x300, 0x100, 0x200))]
SEC_OFF = [0x1000, 0x1400, 0x1600]

PINNED_MEDIA = 2
PINNED_REGION = 2
USER_MEDIA = 0x400001FF
USER_REGION = 7


def sha256(data):
    return hashlib.sha256(data).hexdigest()


def build_xbe(media=PINNED_MEDIA, region=PINNED_REGION, version=1, corrupt_section=None, cert_addr=None,
              section2_flags=0, gap_flip=False):
    raw = bytearray(random.Random(60).randbytes(0x2000))
    sec_tab = CERT_OFF + CERT_SIZE
    names_off = sec_tab + 56 * len(SEC_NAMES)
    hdr_size = names_off + 16 * len(SEC_NAMES)
    raw[0:4] = b"XBEH"
    struct.pack_into("<IIII", raw, 0x104, XBE_BASE, hdr_size, 0x2000, CERT_OFF)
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


def build_afs(count=1174, entry_size=0, truncate_bytes=0):
    """Build a minimal synthetic AFS archive."""
    head = 8 + 8 * count
    if count == 0:
        out = b"AFS\0" + struct.pack("<I", 0)
    else:
        pos = (head + 0x7FF) & ~0x7FF
        out = bytearray(b"AFS\0" + struct.pack("<I", count))
        data_pos = pos
        blob = bytearray()
        for _ in range(count):
            out += struct.pack("<II", data_pos, entry_size)
            if entry_size:
                blob += b"\xAB" * entry_size
                data_pos += entry_size
        out += bytes(pos - len(out))
        out += blob
        out = bytes(out)
    if truncate_bytes:
        out = out[:-truncate_bytes]
    return out


PINNED_XBE = build_xbe()
PINNED_SHA = sha256(PINNED_XBE)
SYNTH_PINS = {"jp31": {"sha256": PINNED_SHA, "media": PINNED_MEDIA, "region": PINNED_REGION}}
SYNTH_SPANS = doa2u_sources.make_span_table(PINNED_XBE)


class Doa3SourcesTests(unittest.TestCase):
    def setUp(self):
        self.tmp = tempfile.mkdtemp(prefix="t_doa3_src_")
        self.addCleanup(shutil.rmtree, self.tmp, True)

    def write(self, rel, data):
        path = os.path.join(self.tmp, *rel.split("/"))
        os.makedirs(os.path.dirname(path), exist_ok=True)
        with open(path, "wb") as f:
            f.write(data)
        return path

    def read(self, path):
        with open(path, "rb") as f:
            return f.read()

    def snapshot(self, folder):
        if not os.path.isdir(folder):
            return None
        out = {}
        for name in sorted(os.listdir(folder)):
            with open(os.path.join(folder, name), "rb") as f:
                out[name] = f.read()
        return out

    def same_path(self, a, b):
        self.assertEqual(os.path.normcase(os.path.abspath(a)), os.path.normcase(os.path.abspath(b)))

    def test_resolve_doa3_folder_root_and_subdir(self):
        root_dir = os.path.join(self.tmp, "root")
        self.write("root/LOADFILE.AFS", build_afs())
        self.same_path(sources.resolve_doa3_folder(root_dir), root_dir)

        sub_parent = os.path.join(self.tmp, "sub")
        self.write("sub/doa3/loadfile.afs", build_afs())
        self.same_path(sources.resolve_doa3_folder(sub_parent), os.path.join(sub_parent, "doa3"))

        empty_dir = os.path.join(self.tmp, "empty")
        os.makedirs(empty_dir)
        with self.assertRaises(ImportRefused) as cm:
            sources.resolve_doa3_folder(empty_dir)
        self.assertEqual(cm.exception.code, WRONG_DOA3)
        self.assertIn("loadfile.afs", cm.exception.reason)

    def test_check_doa3_accepts_pinned_xbe_and_restores_media_region(self):
        folder = os.path.join(self.tmp, "disc_ok")
        self.write("disc_ok/loadfile.afs", build_afs())
        xbe = self.write("disc_ok/Default.xbe", PINNED_XBE)
        work = os.path.join(self.tmp, "work_ok")

        res = sources.check_doa3(folder, work, pins=SYNTH_PINS, span_table=SYNTH_SPANS)
        self.assertEqual(res["build"], "jp31")
        self.same_path(res["afs_folder"], folder)
        self.same_path(res["afs"], os.path.join(folder, "loadfile.afs"))
        self.same_path(res["xbe"], xbe)
        self.assertFalse(os.path.exists(work))

        # Altered cert media/region restores cleanly into <work_dir>/Default.xbe without mutating original.
        folder2 = os.path.join(self.tmp, "disc_patch")
        self.write("disc_patch/DOA3/loadfile.afs", build_afs())
        original = build_xbe(USER_MEDIA, USER_REGION)
        xbe2 = self.write("disc_patch/default.xbe", original)
        work2 = os.path.join(self.tmp, "work_patch")

        res2 = sources.check_doa3(folder2, work2, pins=SYNTH_PINS, span_table=SYNTH_SPANS)
        self.assertEqual(res2["build"], "jp31")
        self.same_path(res2["afs_folder"], os.path.join(folder2, "DOA3"))
        self.same_path(res2["xbe"], os.path.join(work2, "Default.xbe"))
        self.assertEqual(sha256(self.read(res2["xbe"])), PINNED_SHA)
        self.assertEqual(self.read(xbe2), original)
        self.assertEqual(os.listdir(work2), ["Default.xbe"])

        # Write failure during restore removes temp and created work_dir, raising NO_WRITE.
        work_fail = os.path.join(self.tmp, "work_write_fail")
        with mock.patch("os.replace", side_effect=OSError("injected replace failure")):
            with self.assertRaises(ImportRefused) as cm:
                sources.check_doa3(folder2, work_fail, pins=SYNTH_PINS, span_table=SYNTH_SPANS)
        self.assertEqual(cm.exception.code, NO_WRITE)
        self.assertIn("injected replace failure", cm.exception.reason)
        self.assertFalse(os.path.exists(work_fail))

    def test_check_doa3_refuses_tampered_section_and_wrong_build(self):
        # Modified section byte fails with "section <i> <name>: digest does not match" (WRONG_DOA3).
        folder = os.path.join(self.tmp, "tamper")
        self.write("tamper/loadfile.afs", build_afs())
        self.write("tamper/Default.xbe", build_xbe(USER_MEDIA, USER_REGION, corrupt_section=2))
        work = os.path.join(self.tmp, "work_tamper")
        with self.assertRaises(ImportRefused) as cm:
            sources.check_doa3(folder, work, pins=SYNTH_PINS, span_table=SYNTH_SPANS)
        self.assertEqual(cm.exception.code, WRONG_DOA3)
        self.assertIn("section 2 .data: digest does not match", cm.exception.reason)
        self.assertFalse(os.path.exists(work))

        # Different header span fails naming the first differing span; existing work_dir stays clean.
        folder2 = os.path.join(self.tmp, "wrong_build")
        self.write("wrong_build/loadfile.afs", build_afs())
        self.write("wrong_build/Default.xbe", build_xbe(USER_MEDIA, USER_REGION, version=2))
        work2 = os.path.join(self.tmp, "work_existing")
        self.write("work_existing/keep.txt", b"unchanged")
        before = self.snapshot(work2)
        with self.assertRaises(ImportRefused) as cm:
            sources.check_doa3(folder2, work2, pins=SYNTH_PINS, span_table=SYNTH_SPANS)
        self.assertEqual(cm.exception.code, WRONG_DOA3)
        self.assertIn("certificate version", cm.exception.reason)
        self.assertEqual(self.snapshot(work2), before)

        # Differing section header resolves section name from player's file; gap flip names outside named fields;
        # truncated XBE and cert-outside-file are refused cleanly.
        for label, xbe_bytes, expected_reason in (
            ("section_hdr", build_xbe(USER_MEDIA, USER_REGION, section2_flags=1), "in section 2 .data"),
            ("gap_flip", build_xbe(gap_flip=True), "outside the named fields"),
            ("truncated_xbe", PINNED_XBE[:0x200], "not a readable XBE"),
            ("cert_oob", build_xbe(USER_MEDIA, USER_REGION, cert_addr=XBE_BASE + 0x3000), "lies outside the file"),
        ):
            with self.subTest(case=label):
                self.write("wrong_build/Default.xbe", xbe_bytes)
                with self.assertRaises(ImportRefused) as cm:
                    sources.check_doa3(folder2, work2, pins=SYNTH_PINS, span_table=SYNTH_SPANS)
                self.assertEqual(cm.exception.code, WRONG_DOA3)
                self.assertIn(expected_reason, cm.exception.reason)
                self.assertEqual(self.snapshot(work2), before)

        # Missing XBE refuses with WRONG_DOA3.
        folder_no_xbe = os.path.join(self.tmp, "a/b/no_xbe")
        self.write("a/b/no_xbe/loadfile.afs", build_afs())
        with self.assertRaises(ImportRefused) as cm:
            sources.check_doa3(folder_no_xbe, work, pins=SYNTH_PINS, span_table=SYNTH_SPANS)
        self.assertEqual(cm.exception.code, WRONG_DOA3)
        self.assertIn("Default.xbe", cm.exception.reason)

        # work_dir colliding with searched XBE folder (afs_folder, parent, grandparent) is refused.
        folder3 = os.path.join(self.tmp, "parent/sub/DOA3")
        self.write("parent/sub/DOA3/loadfile.afs", build_afs())
        user_xbe = build_xbe(USER_MEDIA, USER_REGION)
        xbe3 = self.write("parent/sub/DOA3/Default.xbe", user_xbe)
        for bad_work in (
            folder3,
            os.path.join(self.tmp, "parent/sub"),
            os.path.join(self.tmp, "parent"),
        ):
            with self.subTest(bad_work=bad_work):
                with self.assertRaises(ImportRefused) as cm:
                    sources.check_doa3(folder3, bad_work, pins=SYNTH_PINS, span_table=SYNTH_SPANS)
                self.assertIn("searched in", cm.exception.reason)
                self.assertEqual(self.read(xbe3), user_xbe)

    def test_check_doa3_refuses_truncated_or_wrong_entry_count_afs(self):
        # Wrong entry count (!= 1174) -> WRONG_DOA3.
        folder = os.path.join(self.tmp, "bad_count")
        self.write("bad_count/loadfile.afs", build_afs(count=100))
        self.write("bad_count/Default.xbe", PINNED_XBE)
        work = os.path.join(self.tmp, "work_bad_count")
        with self.assertRaises(ImportRefused) as cm:
            sources.check_doa3(folder, work, pins=SYNTH_PINS, span_table=SYNTH_SPANS)
        self.assertEqual(cm.exception.code, WRONG_DOA3)
        self.assertIn("1174", cm.exception.reason)
        self.assertFalse(os.path.exists(work))

        # Truncated AFS (1174 header count, table/file truncated) -> WRONG_DOA3.
        folder_trunc = os.path.join(self.tmp, "trunc_afs")
        self.write("trunc_afs/loadfile.afs", build_afs(count=1174, entry_size=64, truncate_bytes=32))
        self.write("trunc_afs/Default.xbe", PINNED_XBE)
        with self.assertRaises(ImportRefused) as cm:
            sources.check_doa3(folder_trunc, work, pins=SYNTH_PINS, span_table=SYNTH_SPANS)
        self.assertEqual(cm.exception.code, WRONG_DOA3)
        self.assertIn("truncated", cm.exception.reason)

        # Bad magic AFS -> WRONG_DOA3.
        folder_magic = os.path.join(self.tmp, "bad_magic")
        self.write("bad_magic/loadfile.afs", b"AFX\0" + struct.pack("<I", 1174))
        self.write("bad_magic/Default.xbe", PINNED_XBE)
        with self.assertRaises(ImportRefused) as cm:
            sources.check_doa3(folder_magic, work, pins=SYNTH_PINS, span_table=SYNTH_SPANS)
        self.assertEqual(cm.exception.code, WRONG_DOA3)
        self.assertIn("not an AFS archive", cm.exception.reason)

        # Unreadable AFS -> READ_ERROR.
        folder_unreadable = os.path.join(self.tmp, "unreadable")
        self.write("unreadable/loadfile.afs", build_afs())
        self.write("unreadable/Default.xbe", PINNED_XBE)
        with mock.patch.object(sources._doa2u_afs, "read_table", side_effect=OSError("disk read failed")):
            with self.assertRaises(ImportRefused) as cm:
                sources.check_doa3(folder_unreadable, work, pins=SYNTH_PINS, span_table=SYNTH_SPANS)
        self.assertEqual(cm.exception.code, READ_ERROR)
        self.assertIn("disk read failed", cm.exception.reason)

    def test_check_doa4_delegates_with_doa4_pins(self):
        pins_data = load_data("pins.json")
        self.assertIn("doa4_xex", pins_data)
        self.assertIn("doa3_xbe", pins_data)
        self.assertIn("jp31", pins_data["doa3_xbe"])

        doa4_dir = os.path.join(self.tmp, "doa4")
        xex_bytes = b"synthetic doa4 default.xex"
        xex_path = self.write("doa4/default.xex", xex_bytes)
        afs_path = self.write("doa4/chrtwo.afs", b"synthetic chrtwo.afs")
        synth_doa4_pins = {
            sha256(xex_bytes): {"key": "rev1", "label": "DOA4 Rev 1 (DOA4.1)", "templates_verified": True}
        }
        got = sources.check_doa4(doa4_dir, pins=synth_doa4_pins)
        self.assertEqual(got["key"], "rev1")
        self.assertEqual(got["sha256"], sha256(xex_bytes))
        self.assertTrue(got["templates_verified"])
        self.same_path(got["xex"], xex_path)
        self.same_path(got["afs"], afs_path)

        # Refuses unpinned default.xex using default data/pins.json with doa3_importer.ImportRefused.
        with self.assertRaises(ImportRefused) as cm:
            sources.check_doa4(doa4_dir)
        self.assertEqual(cm.exception.code, DOA4_DIFFER)
        self.assertIn(sha256(xex_bytes), cm.exception.reason)


if __name__ == "__main__":
    unittest.main()
