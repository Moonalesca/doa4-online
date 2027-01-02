"""Host-only regression of the fail-closed renderer capture comparator."""
from pathlib import Path
import argparse
import csv
import sys
import tempfile
import unittest
from unittest import mock

sys.path.insert(0, str(Path(__file__).resolve().parents[2] / "tools"))
import macos_render_parity as p


def trace(path, *, corrupt=False, altered=False):
    with path.open("w", newline="") as f:
        writer = csv.writer(f)
        writer.writerow(p.DRAW_FIELDS)
        for n, swap in enumerate((0, 1, 1, 2, 2, 3)):
            writer.writerow((n if not corrupt or n != 3 else 8, 3, 6, 0, 0, 15, 0, 1, 1, 4,
                             "AA345678" if altered and n == 2 else "12345678",
                             swap, "11223344", "00000000", "0000AAAA"))


def manifest(mode):
    return dict(version=1, complete=True, mode=mode, swaps=[1,2], save_sha256="save",
                config_sha256="config", launcher_sha256="launch", game_data="/game",
                xex_sha256="xex", recording_sha256="rec", settings={"msaa": True}, script_sha256="script",
                binary_sha256={"exe": "same"}, renderer_env={}, allow_build_mismatch=False)


def files(folder, *, altered=False, bad_trace=False, bad_hash=False, truncated=False):
    (folder / "run/out").mkdir(parents=True)
    (folder / "raw").mkdir()
    logs = []
    for swap in (1,2):
        raw = bytes((20,21,22,23,24,25,26,27))
        if altered and swap == 2:
            raw = bytes((20,21,22,23,24,25,26,29))
        if truncated and swap == 2:
            raw = raw[:-1]
        (folder / "raw" / f"swap-{swap}.raw").write_bytes(raw)
        logs += [f"MetalGuestHash swap={swap} size=2x1 fmt=80 hash=0000000000000001",
                 f"MetalGuestDump swap={swap} bytes=8"]
    if bad_hash:
        logs += ["MetalGuestHash swap=1 size=2x1 fmt=80 hash=0000000000000001"]
    (folder / "run/game.log").write_text("\n".join(logs) + "\n")
    (folder / "run/out/run_result.txt").write_text("status ok\n")
    (folder / "run/out/np_log.txt").write_text("quit\n")
    trace(folder / "draw.metal.entries", corrupt=bad_trace)


class TestParity(unittest.TestCase):
    def setUp(self):
        self.temp = tempfile.TemporaryDirectory()
        self.root = Path(self.temp.name)

    def tearDown(self):
        self.temp.cleanup()

    def test_swap_parser(self):
        self.assertEqual(p.parse_swaps("12,0,2"), (0,2,12))
        for invalid in ["", "1,1", "-1", "1,,2", "4294967296", ",".join(map(str, range(13)))]:
            with self.assertRaises(argparse.ArgumentTypeError):
                p.parse_swaps(invalid)

    def test_hash_and_raw_fail_closed(self):
        for name, options in [("duplicate", {"bad_hash": True}), ("truncated", {"truncated": True}),
                              ("draw_gap", {"bad_trace": True})]:
            folder = self.root / name
            files(folder, **options)
            with self.assertRaises(p.InvalidCapture):
                p.snapshot_files(folder, (1,2))

    def test_required_swap_is_not_intersection(self):
        folder = self.root / "a"
        files(folder)
        with self.assertRaises(p.InvalidCapture):
            p.snapshot_files(folder, (1,2,3))
        with self.assertRaises(p.InvalidCapture):
            p.read_draws(folder / "draw.metal.entries", (1,4))
        log = folder / "run/game.log"
        with log.open("a") as f:
            f.write("MetalGuestDump swap=1: FAILED exclusive output open\n")
        with self.assertRaises(p.InvalidCapture):
            p.read_mailboxes(log, (1,2))

    def test_raw_byte_compare_not_hash(self):
        a,b = self.root / "a", self.root / "b"
        files(a)
        files(b, altered=True)
        aa = a / "raw/swap-2.raw"
        bb = b / "raw/swap-2.raw"
        self.assertEqual(p.compare_bytes(aa, bb), (1,2,7))
        self.assertEqual(p.compare_bytes(aa, aa), (0,0,None))
        ma, da, _ = p.snapshot_files(a, (1,2))
        mb, db, _ = p.snapshot_files(b, (1,2))
        with mock.patch("macos_render_parity.subprocess.run") as np_compare:
            np_compare.return_value.returncode = 0
            self.assertEqual(p.compare_frames(a,b,(manifest("record"),ma,da),
                                              (manifest("replay"),mb,db), repeat=False), 1)
            np_compare.return_value.returncode = 1
            with self.assertRaisesRegex(p.InvalidCapture, "guest state diverged"):
                p.compare_frames(a,b,(manifest("record"),ma,da),
                                  (manifest("replay"),mb,db), repeat=False)

    def test_draw_signature_order_must_match(self):
        a,b = self.root / "a", self.root / "b"
        files(a)
        files(b)
        trace(b / "draw.metal.entries", altered=True)
        ma, da, _ = p.snapshot_files(a, (1,2))
        mb, db, _ = p.snapshot_files(b, (1,2))
        with mock.patch("macos_render_parity.subprocess.run") as np_compare:
            np_compare.return_value.returncode = 0
            with self.assertRaisesRegex(p.InvalidCapture, "signature differs at local draw 1"):
                p.compare_frames(a,b,(manifest("record"),ma,da),
                                  (manifest("replay"),mb,db), repeat=False)

    def test_provenance_and_metadata(self):
        a,b = manifest("record"), manifest("replay")
        p.validate_pairing(a,b,repeat=True)
        b["renderer_env"] = {"XE_METAL_PASS_ATTACHMENTS": "1"}
        with self.assertRaises(p.InvalidCapture):
            p.validate_pairing(a,b,repeat=True)
        p.validate_pairing(a,b,repeat=False)
        b["recording_sha256"] = "other seed/inputs"
        with self.assertRaises(p.InvalidCapture):
            p.validate_pairing(a,b,repeat=False)
        folder = self.root / "a"
        files(folder)
        _, _, digests = p.snapshot_files(folder, (1,2))
        meta = manifest("replay")
        meta["raw_sha256"] = digests
        p.write_json(folder / "manifest.json", meta)
        p.load_capture(folder)
        (folder / "run/out/np_log.txt").write_text("replaying anyway (DOA4_NP_ALLOW_MISMATCH=1): guest 0 vs 1\n")
        with self.assertRaises(p.InvalidCapture):
            p.load_capture(folder)

    def test_no_identity_or_external_symlink(self):
        src, dst = self.root / "save", self.root / "copy"
        src.mkdir()
        (src/"keep").write_bytes(b"save")
        for name in ("online", "cache", "doa4_save_backups"):
            (src/name).mkdir()
            (src/name/"private").write_bytes(b"exclude")
        p.snapshot_save(src,dst)
        self.assertEqual(list(dst.iterdir()), [dst/"keep"])
        (src/"link").symlink_to(dst/"keep")
        with self.assertRaises(p.InvalidCapture):
            p.snapshot_save(src,self.root/"copy2")


if __name__ == "__main__":
    unittest.main()
