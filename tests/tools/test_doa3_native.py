"""Synthetic unit tests for `tools.doa3_importer.doa3_native` (zero game bytes)."""

import builtins
import struct
import sys
import tempfile
import unittest
from pathlib import Path

_REPO_ROOT = Path(__file__).resolve().parents[2]
if str(_REPO_ROOT) not in sys.path:
    sys.path.insert(0, str(_REPO_ROOT))


def _build_synthetic_xbe(
    dim_rows_by_char: dict[int, list[tuple[float, float, float, float]]],
    dim_table_va: int = 0x002DC578,
    base_va: int = 0x00010000,
) -> bytes:
    """Build a minimal synthetic XBEH container with `.rdata` hosting `dim_table_va` + dim blocks."""
    rdata_va = 0x002D0000
    rdata_raw_off = 0x1000
    sec_hdr_va = base_va + 0x200
    block_stride = 17 * 16  # 0x110 bytes per character dim table
    ptr_table_rel = dim_table_va - rdata_va
    data_start_rel = ptr_table_rel + 25 * 4 + 16
    total_rdata = data_start_rel + len(dim_rows_by_char) * block_stride + 64

    buf = bytearray(rdata_raw_off + total_rdata)
    buf[0:4] = b"XBEH"
    struct.pack_into("<I", buf, 0x104, base_va)
    struct.pack_into("<2I", buf, 0x11C, 1, sec_hdr_va)

    sec_name_va = base_va + 0x280
    buf[0x280:0x287] = b".rdata\x00"
    # Section header: flags, vaddr, vsize, raddr, rsize, name_va
    struct.pack_into(
        "<6I",
        buf,
        sec_hdr_va - base_va,
        0x2,
        rdata_va,
        total_rdata,
        rdata_raw_off,
        total_rdata,
        sec_name_va,
    )

    cursor = data_start_rel
    for doa3_char, rows in sorted(dim_rows_by_char.items()):
        if len(rows) != 17:
            raise ValueError("Synthetic dim block requires 17 vec4 rows")
        struct.pack_into("<I", buf, rdata_raw_off + ptr_table_rel + doa3_char * 4, rdata_va + cursor)
        for row_idx, vec in enumerate(rows):
            struct.pack_into("<4f", buf, rdata_raw_off + cursor + row_idx * 16, *vec)
        cursor += block_stride
    return bytes(buf)


class TestDoa3Native(unittest.TestCase):
    """Tests runnable under standard Python without Unicorn installed."""

    def test_import_and_helpers_lazy_import_unicorn(self) -> None:
        saved = sys.modules.get("unicorn", ...)
        orig_import = builtins.__import__

        def blocking_import(name, globals=None, locals=None, fromlist=(), level=0):
            if name == "unicorn" or name.startswith("unicorn."):
                raise AssertionError("unicorn must only be imported lazily inside Machine.__init__")
            return orig_import(name, globals, locals, fromlist, level)

        sys.modules.pop("unicorn", None)
        sys.modules.pop("tools.doa3_importer.doa3_native", None)
        builtins.__import__ = blocking_import
        try:
            import tools.doa3_importer.doa3_native as mod
            self.assertIn("jp31", mod.BUILD_PROFILES)
            self.assertEqual(mod.translate_doa4_to_doa3(21), 14)
            self.assertEqual(mod.translate_doa3_to_doa4(14), 21)
        finally:
            builtins.__import__ = orig_import
            if saved is ...:
                sys.modules.pop("unicorn", None)
            else:
                sys.modules["unicorn"] = saved

    def test_doa3_character_id_translation_all_17(self) -> None:
        from tools.doa3_importer.doa3_native import (
            DOA3_TO_DOA4_CHAR,
            DOA4_TO_DOA3_CHAR,
            NECK_CHARACTERS,
            PIVOT_CHARACTERS,
            PREFIX_TO_CHAR,
            translate_doa3_to_doa4,
            translate_doa4_to_doa3,
        )

        expected_map = {
            0: 0,
            1: 1,
            2: 2,
            3: 3,
            4: 4,
            5: 5,
            6: 6,
            7: 7,
            8: 8,
            9: 9,
            11: 11,
            12: 12,
            13: 13,
            14: 21,
            19: 19,
            20: 20,
            24: 24,
        }
        self.assertEqual(len(DOA3_TO_DOA4_CHAR), 17)
        self.assertEqual(len(DOA4_TO_DOA3_CHAR), 17)
        self.assertEqual(DOA3_TO_DOA4_CHAR, expected_map)
        self.assertEqual(DOA4_TO_DOA3_CHAR, {v: k for k, v in expected_map.items()})

        for d3, d4 in DOA3_TO_DOA4_CHAR.items():
            self.assertEqual(DOA4_TO_DOA3_CHAR[d4], d3)
            self.assertEqual(translate_doa3_to_doa4(d3), d4)
            self.assertEqual(translate_doa4_to_doa3(d4), d3)
            self.assertNotIn(d4, {10, 16, 17, 18, 22, 23})

        # Specific R0-1 / rig.json checks
        self.assertEqual(DOA3_TO_DOA4_CHAR[14], 21)  # Hitomi (NOT 10 Kokoro)
        self.assertNotIn(10, DOA4_TO_DOA3_CHAR)
        self.assertEqual(DOA3_TO_DOA4_CHAR[8], 8)    # Leon (bay)
        self.assertEqual(DOA3_TO_DOA4_CHAR[24], 24)  # Bayman (sam)
        self.assertEqual(DOA3_TO_DOA4_CHAR[19], 19)  # Brad Wong (sui)
        self.assertEqual(DOA3_TO_DOA4_CHAR[20], 20)  # Christie (gok)
        self.assertEqual(DOA3_TO_DOA4_CHAR[11], 11)  # Hayate (nin)
        self.assertEqual(DOA3_TO_DOA4_CHAR[3], 3)    # Ein (kte)
        for excluded in (17, 18, 23):
            self.assertNotIn(excluded, DOA3_TO_DOA4_CHAR)

        expected_prefixes = {
            "zac": (0, 0),
            "tin": (1, 1),
            "jan": (2, 2),
            "kte": (3, 3),
            "ryu": (4, 4),
            "kas": (5, 5),
            "gen": (6, 6),
            "hik": (7, 7),
            "bay": (8, 8),
            "bas": (9, 9),
            "nin": (11, 11),
            "lei": (12, 12),
            "aya": (13, 13),
            "kor": (14, 21),
            "sui": (19, 19),
            "gok": (20, 20),
            "sam": (24, 24),
        }
        self.assertEqual(PREFIX_TO_CHAR, expected_prefixes)
        for excluded_prefix in ("bni", "chi", "tng"):
            self.assertNotIn(excluded_prefix, PREFIX_TO_CHAR)

        self.assertEqual(tuple(NECK_CHARACTERS), (0, 2, 3, 4, 6, 8, 9, 11, 19, 24))
        self.assertEqual(tuple(PIVOT_CHARACTERS), (0, 2, 3, 4, 5, 6, 8, 9, 11, 12, 19, 20, 24))

        with self.assertRaises(ValueError):
            translate_doa4_to_doa3(10)
        with self.assertRaises(ValueError):
            translate_doa3_to_doa4(18)

    def test_build_profiles_jp31_has_required_vas(self) -> None:
        from tools.doa3_importer.doa3_native import BUILD_PROFILES

        self.assertIn("jp31", BUILD_PROFILES)
        prof = BUILD_PROFILES["jp31"]
        self.assertEqual(
            prof["xbe_sha256"],
            "469cb086048020d04fbc45b05fd5c470b479f06013d77d736c0ea11df5de85df",
        )
        self.assertEqual(prof["dim_table_va"], 0x002DC578)
        self.assertEqual(prof["path_table_va"], 0x003001E0)
        self.assertEqual(prof["costume_table_va"], 0x00301640)
        self.assertEqual(prof["path_count"], 1174)
        self.assertEqual(prof["costume_slots"], 17)
        self.assertEqual(prof["char_slots"], 25)
        required_vas = {
            "cat_decode_va": 0x00049560,
            "cat_setup_reloc_va": 0x00049640,
            "cat_phys_reloc_va": 0x00045710,
            "cat_char_check_va": 0x000496D0,
            "bind_va": 0x00086F90,
            "bind_obj_va": 0x00087100,
            "bind_mat_va": 0x00087310,
            "cat_setup_va": 0x000491D0,
            "mat_reset_va": 0x0004C490,
            "mat_rules_va": 0x0004C1A0,
            "costume_lookup_va": 0x000840D0,
            "joint_parse_va": 0x00051F00,
            "joint_eval_va": 0x00051FFB,
            "joint_step_va": 0x00052046,
            "morph_eval_va": 0x0004E3B0,
            "morph_vtx1_va": 0x0004B050,
            "morph_vtx2_va": 0x0004B110,
            "morph_nrm1_va": 0x0004B6A0,
            "morph_nrm2_va": 0x0004B760,
            "phys_setup_va": 0x0003B120,
            "mesh_normals_va": 0x0003CF50,
            "grid_ctor_va": 0x0003E1F0,
            "grid_step_va": 0x0003E520,
            "grid_writer_va": 0x0003EC90,
            "grid_direct_va": 0x0003DC80,
            "grid_offset_va": 0x0003DE90,
            "soft_step_va": 0x000438C0,
            "soft_scatter0_va": 0x00043CC0,
            "soft_scatter1_va": 0x00043D80,
            "pose_init_dims_va": 0x00093DA0,
            "pose_init_slot_va": 0x00094010,
            "pose_solve_va": 0x00097D30,
            "pose_torso_va": 0x000986A0,
            "pose_pole_va": 0x00098180,
            "pose_limbs_va": 0x0009B000,
            "pose_inv_va": 0x0004A3B0,
        }
        for key, expected_va in required_vas.items():
            self.assertEqual(prof[key], expected_va, msg=f"Mismatch for {key}")

    def test_read_dim_rows_synthetic_xbe(self) -> None:
        from tools.doa3_importer.doa3_native import read_bone_row, read_dim_rows

        kas_rows = [(float(i), float(i) * 0.25, -float(i) * 0.5, 0.0) for i in range(15)]
        kas_rows.append((0.031, 0.111, 0.075, 0.0))   # index 15 (+0xF0 eye17)
        kas_rows.append((-0.031, 0.111, 0.075, 0.0))  # index 16 (+0x100 eye21)

        kor_rows = [(float(i) + 10.0, 0.125, 0.25, 0.0) for i in range(17)]
        xbe = _build_synthetic_xbe({5: kas_rows, 14: kor_rows})

        got_kas = read_dim_rows(xbe, 5)
        self.assertEqual(len(got_kas), 17)
        for expected, actual in zip(kas_rows, got_kas):
            for a, b in zip(expected, actual):
                self.assertAlmostEqual(a, b, places=6)

        got_kor = read_dim_rows(xbe, 14)
        for expected, actual in zip(kor_rows, got_kor):
            for a, b in zip(expected, actual):
                self.assertAlmostEqual(a, b, places=6)

        for bone in range(15):
            row = read_bone_row(xbe, 5, bone)
            for a, b in zip(kas_rows[bone], row):
                self.assertAlmostEqual(a, b, places=6)

        for bone, idx in ((17, 15), (21, 16)):
            row = read_bone_row(xbe, 5, bone)
            for a, b in zip(kas_rows[idx], row):
                self.assertAlmostEqual(a, b, places=6)

        with self.assertRaises(ValueError):
            read_dim_rows(xbe, -1)
        with self.assertRaises(ValueError):
            read_dim_rows(xbe, 25)
        with self.assertRaises(ValueError):
            read_dim_rows(xbe, 10)  # Null dim pointer in synthetic XBE
        with self.assertRaises(ValueError):
            read_dim_rows(xbe, 5, build="unknown")
        with self.assertRaises(ValueError):
            read_dim_rows(b"NOT_XBE", 5)
        for bad_bone in (-1, 15, 16, 18, 22):
            with self.assertRaises(ValueError):
                read_bone_row(xbe, 5, bad_bone)

    def test_machine_rejects_unknown_build_and_wrong_sha(self) -> None:
        from tools.doa3_importer.doa3_native import Machine

        with self.assertRaises(ValueError):
            Machine(xbe_path="unused.xbe", build="us10")

        with tempfile.TemporaryDirectory() as tmpdir:
            bad_xbe = Path(tmpdir) / "bad_default.xbe"
            bad_xbe.write_bytes(b"XBEH" + b"\x00" * 512)
            with self.assertRaises(ValueError):
                Machine(xbe_path=str(bad_xbe), build="jp31")

            missing = Path(tmpdir) / "missing.xbe"
            with self.assertRaises(FileNotFoundError):
                Machine(xbe_path=str(missing), build="jp31")


if __name__ == "__main__":
    unittest.main()
