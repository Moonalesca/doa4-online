"""Synthetic unit tests for `tools.doa3_importer.doa3_native` (zero game bytes)."""

import builtins
import ctypes
import hashlib
import importlib.util
import math
import os
import struct
import sys
import tempfile
import types
import unittest
from contextlib import contextmanager
from pathlib import Path
from unittest import mock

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
            "pose_no_terrain_flag_va": 0x009B26BC,
            "soft_mesh_reset_end_va": 0x000439A5,
            "normals_scratch_size": 0x1900,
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


def _build_mock_xbe_image(
    *,
    costume_entries: dict[tuple[int, int], tuple[int, int, int, int, int]] | None = None,
) -> bytes:
    """Build a synthetic multi-section XBEH image for mock `Machine` unit tests."""
    base_va = 0x00010000
    sec_hdr_va = base_va + 0x200
    rdata_va = 0x002D0000
    rdata_vsize = 0x40000  # covers 0x2D0000..0x310000 (dim_table_va & costume_table_va)
    rdata_raw_off = 0x1000
    # Keep .data as zero-initialized virtual space (raw_size = 0) so synthetic file stays tiny.
    data_va = 0x004E0000
    data_vsize = 0x00780000

    buf = bytearray(rdata_raw_off + rdata_vsize)
    buf[0:4] = b"XBEH"
    struct.pack_into("<I", buf, 0x104, base_va)
    struct.pack_into("<2I", buf, 0x11C, 2, sec_hdr_va)

    buf[0x280:0x287] = b".rdata\x00"
    buf[0x290:0x296] = b".data\x00"
    struct.pack_into("<6I", buf, sec_hdr_va - base_va, 0x2, rdata_va, rdata_vsize, rdata_raw_off, rdata_vsize, base_va + 0x280)
    struct.pack_into("<6I", buf, sec_hdr_va - base_va + 0x38, 0x3, data_va, data_vsize, 0, 0, base_va + 0x290)

    if costume_entries:
        for (char_id, cost_idx), vals in costume_entries.items():
            off = rdata_raw_off + (0x00301640 - rdata_va) + (cost_idx * 25 + char_id) * 10
            struct.pack_into("<5H", buf, off, *vals)
    return bytes(buf)


def _build_synthetic_xpr_for_morph(obj_vcounts: list[int]) -> bytes:
    """Construct a valid DOA3 `XPR0` model with N unweighted objects of arbitrary vertex counts."""
    n_obj = len(obj_vcounts)
    mdl_size = 20 + 4 * n_obj + n_obj * 0x64
    raw_hdr = 12 + n_obj * 12 + 8 + mdl_size + 4
    payload = (raw_hdr + 0x7FF) & ~0x7FF
    vb_total = sum(v * 32 for v in obj_vcounts)
    buf = bytearray(payload + vb_total)

    struct.pack_into("<4s2I", buf, 0, b"XPR0", payload + vb_total, payload)
    vb_cursor = 0
    for i, vc in enumerate(obj_vcounts):
        struct.pack_into("<3I", buf, 12 + i * 12, 1, vb_cursor, 0)
        vb_cursor += vc * 32

    mdl_user = 12 + n_obj * 12
    struct.pack_into("<2I", buf, mdl_user, 0x80000001, mdl_size)
    mdl = mdl_user + 8
    struct.pack_into("<4s4I", buf, mdl, b"MDL\0", n_obj, 0, 0, n_obj)
    base = mdl - 20
    obj_start = mdl + 20 + 4 * n_obj
    for i, vc in enumerate(obj_vcounts):
        o = obj_start + i * 0x64
        struct.pack_into("<I", buf, mdl + 20 + i * 4, o - base)
        struct.pack_into("<4s2I", buf, o, b"OBJ\0", 0, 0)
        struct.pack_into("<4I", buf, o + 0x10, vc, 0, 0, 0)
        struct.pack_into("<I", buf, o + 0x60, 0)  # material terminator

    struct.pack_into("<I", buf, mdl + mdl_size, 0xFFFFFFFF)
    return bytes(buf)


def _build_synthetic_cat_lnk(
    char_id: int,
    op1_bone_objs: dict[int, int],
    lnk_slots: dict[int, tuple[list[int], tuple[int, int, int], tuple[int, int, int]]],
) -> bytes:
    """Build a synthetic DOA3 CAT with normalized header, `op1[1]` bone map, and `LNK\\0` morph data."""
    setup_off = 0x20
    # Setup: flags=0, op 1 payload=0x10, end=0. Op 1 table has 15 byte entries then 0xFF terminator (0xE0+31).
    op1_bytes = bytearray(16)
    for idx in range(15):
        obj_idx = op1_bone_objs.get(idx, -1)
        op1_bytes[idx] = 0xE0 if obj_idx < 0 else obj_idx  # 0xE0 maps to 0xFF (-1) in CAT op1 bytecode
    op1_bytes[15] = 0xFF  # case 9 end

    phys_off = 0x50  # 0xFF terminator only
    morph_off = 0x60
    lnk_base = morph_off + 0x20

    # Assemble LNK sub-blocks sequentially starting after 10i directory
    blk_cursor = 10 * 4
    dirs = [0] * 10
    blk_chunks: list[tuple[int, bytes]] = []
    for slot, (v_indices, base_i16, delta_i16) in sorted(lnk_slots.items()):
        dirs[slot] = blk_cursor
        map_off = 0x10
        map_bytes = struct.pack(f"<{len(v_indices) + 2}h", len(v_indices), *v_indices, 0)
        base_off = map_off + len(map_bytes)
        base_bytes = struct.pack("<3h", *base_i16) * len(v_indices)
        delta_off = base_off + len(base_bytes)
        delta_bytes = struct.pack("<3h", *delta_i16) * len(v_indices)
        blk = bytearray(delta_off + len(delta_bytes))
        struct.pack_into("<4I", blk, 0, 1, map_off, base_off, delta_off)
        blk[map_off:base_off] = map_bytes
        blk[base_off:delta_off] = base_bytes
        blk[delta_off:] = delta_bytes
        blk_chunks.append((blk_cursor, bytes(blk)))
        blk_cursor += (len(blk) + 3) & ~3

    total_len = lnk_base + blk_cursor + 16
    cat_buf = bytearray(total_len)
    struct.pack_into("<5I", cat_buf, 0, 1, setup_off, phys_off, morph_off, 0)
    struct.pack_into("<4I", cat_buf, setup_off, 0, 1, 0x10, 0)
    cat_buf[setup_off + 0x10:setup_off + 0x20] = op1_bytes
    cat_buf[phys_off] = 0xFF
    cat_buf[morph_off:morph_off + 4] = b"LNK\0"
    struct.pack_into("<10i", cat_buf, lnk_base, *dirs)
    for rel, chunk in blk_chunks:
        cat_buf[lnk_base + rel:lnk_base + rel + len(chunk)] = chunk
    return bytes(cat_buf)


class _SparseUc:
    """Minimal sparse x86 memory + register mock matching Machine's Unicorn API usage."""

    def __init__(self, x86_const_mod, on_emu_start=None):
        self._reg = x86_const_mod
        self._on_emu_start = on_emu_start
        self.regs: dict[int, int] = {
            self._reg.UC_X86_REG_CR0: 0,
            self._reg.UC_X86_REG_CR4: 0,
            self._reg.UC_X86_REG_EAX: 0,
            self._reg.UC_X86_REG_ECX: 0,
            self._reg.UC_X86_REG_EDX: 0,
            self._reg.UC_X86_REG_EBX: 0,
            self._reg.UC_X86_REG_ESI: 0,
            self._reg.UC_X86_REG_EDI: 0,
            self._reg.UC_X86_REG_ESP: 0,
            self._reg.UC_X86_REG_EIP: 0,
        }
        self._pages: dict[int, bytearray] = {}
        self._ptr_regions: list[tuple[int, int, object]] = []
        self._hooks: dict[int, tuple[int, int, object]] = {}
        self._next_hook = 1
        self.calls: list[dict] = []

    def mem_map(self, address: int, size: int) -> None:
        _ = address, size

    def mem_map_ptr(self, address: int, size: int, perms: int, ptr: int) -> None:
        _ = perms
        buf = (ctypes.c_uint8 * size).from_address(ptr)
        self._ptr_regions.append((address, address + size, buf))

    def _find_ptr_region(self, address: int):
        for start, end, buf in self._ptr_regions:
            if start <= address < end:
                return start, end, buf
        return None

    def mem_write(self, address: int, data: bytes) -> None:
        pos = 0
        n = len(data)
        while pos < n:
            cur = address + pos
            reg_hit = self._find_ptr_region(cur)
            if reg_hit is not None:
                start, end, buf = reg_hit
                chunk = min(n - pos, end - cur)
                ctypes.memmove(ctypes.addressof(buf) + (cur - start), data[pos:pos + chunk], chunk)
                pos += chunk
                continue
            page = cur & ~0xFFF
            off = cur & 0xFFF
            chunk = min(n - pos, 0x1000 - off)
            pg = self._pages.setdefault(page, bytearray(0x1000))
            pg[off:off + chunk] = data[pos:pos + chunk]
            pos += chunk

    def mem_read(self, address: int, size: int) -> bytearray:
        out = bytearray(size)
        pos = 0
        while pos < size:
            cur = address + pos
            reg_hit = self._find_ptr_region(cur)
            if reg_hit is not None:
                start, end, buf = reg_hit
                chunk = min(size - pos, end - cur)
                tmp = (ctypes.c_uint8 * chunk).from_buffer_copy(bytes(buf[cur - start:cur - start + chunk]))
                out[pos:pos + chunk] = bytes(tmp)
                pos += chunk
                continue
            page = cur & ~0xFFF
            off = cur & 0xFFF
            chunk = min(size - pos, 0x1000 - off)
            pg = self._pages.get(page)
            if pg is not None:
                out[pos:pos + chunk] = pg[off:off + chunk]
            pos += chunk
        return out

    def reg_read(self, reg_id: int) -> int:
        return self.regs.get(reg_id, 0)

    def reg_write(self, reg_id: int, val: int) -> None:
        self.regs[reg_id] = int(val)

    def hook_add(self, hook_type: int, cb, begin: int = 0, end: int = 0) -> int:
        _ = hook_type
        hid = self._next_hook
        self._next_hook += 1
        self._hooks[hid] = (begin, end, cb)
        return hid

    def hook_del(self, hid: int) -> None:
        self._hooks.pop(hid, None)

    def emu_start(self, begin: int, until: int, timeout: int = 0, count: int = 0) -> None:
        _ = timeout, count
        rec = {
            "begin": begin,
            "until": until,
            "regs": dict(self.regs),
        }
        self.calls.append(rec)
        if self._on_emu_start is not None:
            handled = self._on_emu_start(self, begin, until, rec)
            if handled:
                return
        self.regs[self._reg.UC_X86_REG_EIP] = until


@contextmanager
def _mock_machine_ctx(*, costume_entries=None, on_emu_start=None):
    xbe_bytes = _build_mock_xbe_image(costume_entries=costume_entries)
    sha = hashlib.sha256(xbe_bytes).hexdigest()

    fake_x86_const = types.ModuleType("unicorn.x86_const")
    for idx, name in enumerate((
        "UC_X86_REG_CR0",
        "UC_X86_REG_CR4",
        "UC_X86_REG_MXCSR",
        "UC_X86_REG_FPCW",
        "UC_X86_REG_FPTAG",
        "UC_X86_REG_ESP",
        "UC_X86_REG_EIP",
        "UC_X86_REG_EAX",
        "UC_X86_REG_ECX",
        "UC_X86_REG_EDX",
        "UC_X86_REG_EBX",
        "UC_X86_REG_ESI",
        "UC_X86_REG_EDI",
    ), start=1):
        setattr(fake_x86_const, name, idx)

    created_ucs: list[_SparseUc] = []

    def make_uc(arch, mode):
        _ = arch, mode
        uc = _SparseUc(fake_x86_const, on_emu_start=on_emu_start)
        created_ucs.append(uc)
        return uc

    fake_unicorn = types.ModuleType("unicorn")
    fake_unicorn.UC_ARCH_X86 = 4
    fake_unicorn.UC_MODE_32 = 4
    fake_unicorn.UC_PROT_ALL = 7
    fake_unicorn.UC_HOOK_CODE = 16
    fake_unicorn.Uc = make_uc
    fake_unicorn.x86_const = fake_x86_const

    from tools.doa3_importer import doa3_native

    with tempfile.TemporaryDirectory() as tmpdir:
        xbe_file = Path(tmpdir) / "Default.xbe"
        xbe_file.write_bytes(xbe_bytes)
        with (
            mock.patch.dict(sys.modules, {"unicorn": fake_unicorn, "unicorn.x86_const": fake_x86_const}),
            mock.patch.dict(doa3_native.BUILD_PROFILES["jp31"], {"xbe_sha256": sha}),
        ):
            machine = doa3_native.Machine(xbe_path=str(xbe_file), build="jp31")
            yield doa3_native, machine, created_ucs[-1], xbe_file


class TestDoa3NativeMachineMock(unittest.TestCase):
    """Offline mock tests for all `Machine` methods runnable under `py -3 -I -B` without Unicorn."""

    def test_palette_and_chain_mesh_raise_not_implemented(self) -> None:
        with _mock_machine_ctx() as (_mod, machine, _uc, _xbe):
            with self.assertRaises(NotImplementedError):
                machine.palette(5, {}, [])
            with self.assertRaises(NotImplementedError):
                machine.chain_mesh(None, {}, [], b"")

    def test_resolve_xbe_path_prefers_doa3_and_falls_back_to_doa2u(self) -> None:
        from tools.doa3_importer.doa3_native import _resolve_xbe_path

        with mock.patch.dict(os.environ, {"DOA3_SOURCE_XBE": "A.xbe", "DOA2U_SOURCE_XBE": "B.xbe"}, clear=False):
            self.assertEqual(_resolve_xbe_path(None), Path("A.xbe"))
        with mock.patch.dict(os.environ, {"DOA2U_SOURCE_XBE": "B.xbe"}, clear=False):
            os.environ.pop("DOA3_SOURCE_XBE", None)
            self.assertEqual(_resolve_xbe_path(None), Path("B.xbe"))

    def test_costume_resource_reads_table_and_translates_hitomi(self) -> None:
        entries = {(14, 2): (777, 778, 0xFFFF, 0xFFFF, 0xFFFF)}  # Hitomi DOA3=14, DOA4=21
        with _mock_machine_ctx(costume_entries=entries) as (_mod, machine, _uc, _xbe):
            res = machine.costume_resource(21, 2)
            self.assertEqual(res["character"], 21)
            self.assertEqual(res["doa3_character"], 14)
            self.assertEqual(res["costume_index"], 2)
            self.assertEqual(res["entries"], [777, 778, 0xFFFF, 0xFFFF, 0xFFFF])
            self.assertEqual(res["resources"][0]["kind"], "xpr")
            self.assertEqual(res["resources"][0]["entry"], 778)
            self.assertEqual(res["resources"][1]["kind"], "cat")
            self.assertEqual(res["resources"][1]["entry"], 777)

    def test_decode_xpr_and_cat_normalize(self) -> None:
        with _mock_machine_ctx() as (_mod, machine, _uc, _xbe):
            xpr = b"XPR0" + b"\x00" * 32
            self.assertEqual(machine.decode(xpr, "xpr"), xpr)
            with self.assertRaises(ValueError):
                machine.decode(b"BAD!", "xpr")
            with self.assertRaises(ValueError):
                machine.decode(xpr, "unknown")

    def test_load_xpr_zeroes_trailing_bytes_after_larger_asset(self) -> None:
        with _mock_machine_ctx() as (_mod, machine, _uc, _xbe):
            machine._load_xpr(b"\xAA" * 1024)
            self.assertEqual(bytes(machine._xpr_buf[:1024]), b"\xAA" * 1024)
            machine._load_xpr(b"\x55" * 128)
            self.assertEqual(bytes(machine._xpr_buf[:128]), b"\x55" * 128)
            self.assertEqual(bytes(machine._xpr_buf[128:1024]), b"\x00" * (1024 - 128))

    def test_joint_packs_zero_seams_and_nullable_offsets(self) -> None:
        with _mock_machine_ctx() as (mod, machine, uc, _xbe):
            from tools.doa3_importer.doa3_formats import Doa3Cat, Doa3Xpr

            xpr = Doa3Xpr(_build_synthetic_xpr_for_morph([2]))
            cat = Doa3Cat(_build_synthetic_cat_lnk(5, {0: 0}, {}))
            joint = {"object": 0, "pattern": 0, "vertices": 0, "bone1": 2, "bone2": 3, "flags": 5}
            rel = [1.0, 0.0, 0.0, 0.0] * 4
            machine.joint(xpr, cat, joint, rel)

            desc = uc.mem_read(mod._SCRATCH_JDESC_VA, 0x20)
            obj_va, pat_va, verts_va, b1, b2, flg, seam0, seam1, seam2, seam3 = struct.unpack("<3I3Bx4I", desc)
            self.assertEqual((pat_va, verts_va), (0, 0))
            self.assertEqual((b1, b2, flg), (2, 3, 5))
            self.assertEqual((seam0, seam1, seam2, seam3), (0, 0, 0, 0))

    def test_joint_eval_rejects_oversized_matrix_bank(self) -> None:
        with _mock_machine_ctx() as (_mod, machine, _uc, _xbe):
            from tools.doa3_importer.doa3_formats import Doa3Cat, Doa3Xpr

            xpr = Doa3Xpr(_build_synthetic_xpr_for_morph([2]))
            cat = Doa3Cat(_build_synthetic_cat_lnk(5, {0: 0}, {}))
            too_many = [0.0] * (0x10000 // 4 + 16)
            valid = [0.0] * (23 * 16)
            with self.assertRaises(ValueError):
                machine.joint_eval(xpr, cat, too_many, valid, character=5)
            with self.assertRaises(ValueError):
                machine.joint_eval(xpr, cat, valid, too_many, character=5)

    def test_soft_mesh_verifies_reset_end_va(self) -> None:
        def wrong_eip_on_soft(uc, begin, until, _rec):
            if begin == 0x000438C0:
                uc.regs[uc._reg.UC_X86_REG_EIP] = begin + 4  # simulate hitting instruction budget before end
                return True
            return False

        with _mock_machine_ctx(on_emu_start=wrong_eip_on_soft) as (_mod, machine, _uc, _xbe):
            from tools.doa3_importer.doa3_formats import Doa3Cat

            cat = Doa3Cat(_build_synthetic_cat_lnk(5, {0: 0}, {}))
            cfg = {"source_offset": 0x50, "pointers": [0], "bind_points": [0], "mesh": 0, "bone": 0}
            with self.assertRaises(RuntimeError):
                machine.soft_mesh(cat, cfg, (0.0, 0.0, 0.0), b"\x00", bytes(32))

    def test_mesh_normals_preserve_scratch_restores_across_reset(self) -> None:
        captured: dict[str, bytes] = {}

        def capture_scratch(uc, begin, until, _rec):
            if begin == 0x0003CF50:
                captured["scratch"] = bytes(uc.mem_read(0x00568BE8, 32))
            return False

        with _mock_machine_ctx(on_emu_start=capture_scratch) as (_mod, machine, uc, _xbe):
            from tools.doa3_importer.doa3_formats import Doa3Cat

            # Append NormalProgram (cnt=2, res=0, 5 zero ptrs) after the valid CAT payload
            cat_raw = bytearray(_build_synthetic_cat_lnk(5, {0: 0}, {}))
            prog_off = len(cat_raw)
            cat_raw.extend(struct.pack("<2H5I", 2, 0, 0, 0, 0, 0, 0))
            cat = Doa3Cat(bytes(cat_raw))

            sentinel = struct.pack("<4f", 1.25, -2.5, 3.75, 1.0)
            uc.mem_write(0x00568BE8, sentinel)
            machine.mesh_normals(cat, prog_off, bytes(64), preserve_scratch=True)
            self.assertEqual(captured["scratch"][:16], sentinel)

    def test_pose_writes_no_terrain_flag_rot_at_plus10_and_subtracts_pelvis_y(self) -> None:
        observed: dict = {}

        def on_emu(uc, begin, until, rec):
            prof_pose_ptr = 0x02800000
            if begin == 0x00094010:  # pose_init_slot_va
                uc.mem_write(0x005CC6D0, struct.pack("<I", prof_pose_ptr))
            elif begin == 0x00097D30:  # pose_solve_va
                observed["no_terrain_flag"] = uc.mem_read(0x009B26BC, 1)[0]
                observed["limb0_target"] = struct.unpack("<3f", uc.mem_read(prof_pose_ptr + 0x40, 12))
                observed["limb0_at_0c"] = struct.unpack("<3i", uc.mem_read(prof_pose_ptr + 0x40 + 0x0C, 12))
                observed["limb0_at_10"] = struct.unpack("<3i", uc.mem_read(prof_pose_ptr + 0x40 + 0x10, 12))
                ident = struct.pack("<16f", 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1)
                uc.mem_write(0x00590850, ident * 23)
            return False

        with _mock_machine_ctx(on_emu_start=on_emu) as (_mod, machine, _uc, _xbe):
            sample = [0.0] * 44
            sample[1] = 0.05
            sample[12:18] = (-0.4, 0.35, 0.1, math.pi / 4, -math.pi / 6, math.pi / 3)
            machine.pose(1, sample)

            self.assertEqual(observed["no_terrain_flag"], 1)
            self.assertAlmostEqual(observed["limb0_target"][1], 0.30, places=5)
            # +0x0C must remain untouched (0) while +0x10..+0x18 holds (Rx, Ry, Rz)
            self.assertEqual(observed["limb0_at_0c"][0], 0)
            self.assertEqual(observed["limb0_at_10"], (8192, (-5461) & 0xFFFF, 10922))

    def test_morph_lnk_slot_mapping_delta_vtx2_and_bounds_check(self) -> None:
        recorded_runs: list[tuple[int, bytes]] = []

        def on_emu(uc, begin, until, _rec):
            if begin == 0x00086F90:  # bind_va: map obj 0 -> 0x01800100, obj 1 -> 0x01800200
                uc.mem_write(0x0059C670, struct.pack("<2I", 0x01800100, 0x01800200))
            elif begin in (0x0004B050, 0x0004B110, 0x0004B6A0, 0x0004B760):
                eax = uc.reg_read(uc._reg.UC_X86_REG_EAX)
                recorded_runs.append((begin, bytes(uc.mem_read(eax, 24))))
            return False

        with _mock_machine_ctx(on_emu_start=on_emu) as (mod, machine, _uc, _xbe):
            from tools.doa3_importer.doa3_formats import Doa3Cat, Doa3Xpr

            # obj 0 = head (4 verts), obj 1 = hand.L (2 verts)
            xpr = Doa3Xpr(_build_synthetic_xpr_for_morph([4, 2]))
            cat = Doa3Cat(_build_synthetic_cat_lnk(
                5,
                {1: 0, 5: 1},
                {
                    3: ([0, 1], (1000, 2000, 3000), (10, 20, 30)),
                    6: ([0, 1], (500, -500, 200), (5, -5, 2)),
                    8: ([0, 1], (0, 32767, 0), (100, -100, 0)),
                },
            ))

            # Invalid DOA3 channel integers (e.g. 0, 2) must raise ValueError cleanly
            for bad_ch in (0, 2, 99):
                with self.assertRaises(ValueError):
                    machine.morph(xpr, cat, bad_ch, 0)

            # Channel 6 sample 0 -> bone 5 (obj 1) + slot 6 (vtx2 0x04B110) + slot 8 (nrm2 0x04B760)
            recorded_runs.clear()
            machine.morph(xpr, cat, 6, 0)
            self.assertEqual([r[0] for r in recorded_runs], [0x0004B110, 0x0004B760])
            _, map_va, base_va, delta_va, obj_va, weight = struct.unpack("<5If", recorded_runs[0][1])
            self.assertEqual(obj_va, 0x01800200)
            self.assertAlmostEqual(weight, 1.0, places=6)
            self.assertLess(base_va, delta_va)

            # sample=None -> base neutral via morph_vtx1_va (0x04B050) + morph_nrm1_va (0x04B6A0)
            recorded_runs.clear()
            machine.morph(xpr, cat, 6, None)
            self.assertEqual([r[0] for r in recorded_runs], [0x0004B050, 0x0004B6A0])

            # Structured DOA3 channel dict targeting slot 6 + 8
            recorded_runs.clear()
            lnk_base = cat.morph + 0x20
            dirs = struct.unpack_from("<10i", cat.data, lnk_base)
            pblk = lnk_base + dirs[6]
            nblk = lnk_base + dirs[8]
            _, pmap, pbase = struct.unpack_from("<3I", cat.data, pblk)
            _, nmap, nbase = struct.unpack_from("<3I", cat.data, nblk)
            ch_dict = {
                "object_index": 1,
                "origin": pblk,
                "nrm_origin": nblk,
                "table": pblk + 0x0C,
                "nrm_table": nblk + 0x0C,
                "map_offsets": [pblk + pmap, nblk + nmap],
                "base_offsets": [pblk + pbase, nblk + nbase],
            }
            machine.morph(xpr, cat, ch_dict, 0)
            self.assertEqual([r[0] for r in recorded_runs], [0x0004B110, 0x0004B760])

            # Out-of-bounds vertex map index must raise ValueError before mutating memory
            oob_cat = Doa3Cat(_build_synthetic_cat_lnk(
                5,
                {5: 1},
                {6: ([0, 2], (500, 0, 0), (1, 0, 0))},  # index 2 >= obj 1 vertex count 2!
            ))
            with self.assertRaises(ValueError):
                machine.morph(xpr, oob_cat, 6, 0)


def _can_run_live_unicorn() -> bool:
    if importlib.util.find_spec("unicorn") is None:
        return False
    source_dir = _REPO_ROOT.parent / "doa3_work" / "doa3_source"
    return (source_dir / "Default.xbe").is_file() and (source_dir / "loadfile.afs").is_file()


@unittest.skipUnless(_can_run_live_unicorn(), "Requires Unicorn runtime + local Default.xbe/loadfile.afs")
class TestDoa3NativeLiveUnicorn(unittest.TestCase):
    """Live JP DOA3.1 Default.xbe integration guards (skipped cleanly when Unicorn/assets absent)."""

    machine = None
    afs_bytes: dict[str, bytes] = {}

    @classmethod
    def setUpClass(cls) -> None:
        from tools.doa3_importer.doa3_formats import read_xbe_path_table
        from tools.doa3_importer.doa3_native import Machine

        source_dir = _REPO_ROOT.parent / "doa3_work" / "doa3_source"
        cls.machine = Machine(str(source_dir / "Default.xbe"), build="jp31")
        paths = read_xbe_path_table(cls.machine.raw)
        wanted = {
            f"{pfx}.{ext}"
            for pfx in ("kas00", "aya00", "kor00", "gok00", "sui00", "nin00", "bas02")
            for ext in ("xpr", "cat")
        }
        with open(source_dir / "loadfile.afs", "rb") as af:
            _, n_afs = struct.unpack("<4sI", af.read(8))
            toc = [struct.unpack("<2I", af.read(8)) for _ in range(n_afs)]
            for idx, rel_path in enumerate(paths):
                bn = rel_path.replace("\\", "/").split("/")[-1].lower()
                if bn in wanted and idx < len(toc):
                    af.seek(toc[idx][0])
                    cls.afs_bytes[bn] = af.read(toc[idx][1])

    def _asset_pair(self, prefix: str):
        from tools.doa3_importer.doa3_formats import Doa3Cat, Doa3Xpr

        return Doa3Xpr(self.afs_bytes[f"{prefix}.xpr"]), Doa3Cat(self.afs_bytes[f"{prefix}.cat"])

    def test_pose_zero_and_low_y_all_17_fighters(self) -> None:
        from tools.doa3_importer.doa3_native import DOA4_TO_DOA3_CHAR

        zero_sample = [0.0] * 44
        low_sample = [0.0] * 44
        low_sample[1] = 0.05
        for start in (12, 20, 28, 36):
            low_sample[start:start + 3] = (0.15 if start in (20, 36) else -0.15, -0.3, 0.05)

        for doa4_char in sorted(DOA4_TO_DOA3_CHAR):
            for tag, sample in (("zero", zero_sample), ("low_y", low_sample)):
                mats = self.machine.pose(doa4_char, sample)
                self.assertEqual(len(mats), 32, msg=f"char={doa4_char} ({tag})")
                self.assertTrue(
                    all(math.isfinite(v) for row in mats for v in row),
                    msg=f"Non-finite pose output for char={doa4_char} ({tag})",
                )

    def test_pose_tina_nonzero_pelvis_y_and_limb_rotations(self) -> None:
        sample = [0.0] * 44
        sample[1] = 0.05
        sample[3:6] = (0.1, -0.2, 0.05)
        sample[6:9] = (-0.05, 0.15, 0.1)
        sample[9:12] = (0.04, -0.08, 0.03)
        sample[12:15] = (-0.42, 0.40, 0.12)
        sample[15:20] = (0.3, -0.4, 0.25, 0.0, -math.pi / 2)
        sample[20:23] = (0.42, 0.40, 0.12)
        sample[23:28] = (0.3, -0.4, 0.25, 0.0, math.pi / 2)
        sample[28:31] = (-0.12, -0.70, 0.05)
        sample[36:39] = (0.12, -0.70, 0.05)

        mats = self.machine.pose(1, sample)
        for bone_idx, start in ((11, 12), (5, 20), (9, 28), (3, 36)):
            for axis in range(3):
                self.assertAlmostEqual(
                    mats[bone_idx][12 + axis],
                    sample[start + axis],
                    places=4,
                    msg=f"Tina bone {bone_idx} axis {axis}",
                )

        def _rx(a):
            c, s = math.cos(a), math.sin(a)
            return [[1.0, 0.0, 0.0], [0.0, c, s], [0.0, -s, c]]

        def _ry(a):
            c, s = math.cos(a), math.sin(a)
            return [[c, 0.0, -s], [0.0, 1.0, 0.0], [s, 0.0, c]]

        def _rz(a):
            c, s = math.cos(a), math.sin(a)
            return [[c, s, 0.0], [-s, c, 0.0], [0.0, 0.0, 1.0]]

        def _mm3(a, b):
            return [[sum(a[i][k] * b[k][j] for k in range(3)) for j in range(3)] for i in range(3)]

        def _quant(x):
            return (int(x * 65536.0 / (2.0 * math.pi)) & 0xFFFF) * (2.0 * math.pi / 65536.0)

        ax, ay, az = (_quant(v) for v in sample[23:26])
        expected_hand_l = _mm3(_rx(ax), _mm3(_ry(ay), _rz(az)))
        actual_hand_l = [mats[5][0:3], mats[5][4:7], mats[5][8:11]]
        rot_err = max(abs(a - b) for r1, r2 in zip(expected_hand_l, actual_hand_l) for a, b in zip(r1, r2))
        self.assertLess(rot_err, 5e-4, msg=f"Tina hand.L rotation error {rot_err:.6f}")

    def test_morph_kas00_all_lnk_channels_neutral_bounds_and_kor00_error(self) -> None:
        kas_x, kas_c = self._asset_pair("kas00")
        op1 = kas_c.op1_buffers[1]
        for ch, bone_idx, has_nrm in ((1, 1, False), (3, 1, False), (4, 0, False), (6, 5, True), (7, 11, True)):
            obj_idx = op1[bone_idx]
            st = kas_x.objects[obj_idx].streams[0]
            orig_vb = kas_x.data[st.vertex_offset:st.vertex_offset + st.count * st.stride]

            for smp in (None, 0):
                morphed_vb = self.machine.morph(kas_x, kas_c, ch, smp)
                self.assertEqual(len(morphed_vb), len(orig_vb))

                # Ensure every OTHER object's VB inside Twin XPR RAM was completely untouched (no OOB writes)
                for other_i, other_obj in enumerate(kas_x.objects):
                    if other_i == obj_idx or not other_obj.streams:
                        continue
                    ost = other_obj.streams[0]
                    before_other = kas_x.data[ost.vertex_offset:ost.vertex_offset + ost.count * ost.stride]
                    after_other = bytes(self.machine._xpr_buf[ost.vertex_offset:ost.vertex_offset + ost.count * ost.stride])
                    self.assertEqual(
                        after_other,
                        before_other,
                        msg=f"OOB corruption on object {other_i} during channel={ch} sample={smp}",
                    )

                max_disp = 0.0
                changed = 0
                for vi in range(st.count):
                    p0 = struct.unpack_from("<3f", orig_vb, vi * 32)
                    p1 = struct.unpack_from("<3f", morphed_vb, vi * 32)
                    if orig_vb[vi * 32:vi * 32 + 24] != morphed_vb[vi * 32:vi * 32 + 24]:
                        changed += 1
                    disp = math.sqrt(sum((a - b) ** 2 for a, b in zip(p0, p1)))
                    max_disp = max(max_disp, disp)
                    if has_nrm:
                        nx, ny, nz = struct.unpack_from("<3f", morphed_vb, vi * 32 + 12)
                        nlen = math.sqrt(nx * nx + ny * ny + nz * nz)
                        if smp is None:
                            self.assertAlmostEqual(nlen, 1.0, places=3, msg=f"Bad base normal len ch={ch} v={vi}")
                        else:
                            # Native 0x04B760 linearly adds clamped int16 delta (base + w*delta); ~99% stay ~1.0.
                            self.assertGreater(nlen, 0.1, msg=f"Collapsed delta normal len ch={ch} v={vi}")
                            self.assertLess(nlen, 1.2, msg=f"Exploded delta normal len ch={ch} v={vi}")
                if has_nrm and smp is not None:
                    unit_count = sum(
                        1
                        for vi in range(st.count)
                        if abs(math.sqrt(sum(c * c for c in struct.unpack_from("<3f", morphed_vb, vi * 32 + 12))) - 1.0)
                        < 0.05
                    )
                    self.assertGreater(unit_count / st.count, 0.95, msg=f"Too many non-unit normals ch={ch}")
                self.assertGreater(changed, 0, msg=f"Expected vertex changes for ch={ch} smp={smp}")
                self.assertLess(max_disp, 0.25, msg=f"Suspicious large displacement ch={ch} smp={smp}: {max_disp}")

        kor_x, kor_c = self._asset_pair("kor00")
        with self.assertRaises(ValueError):
            self.machine.morph(kor_x, kor_c, 3, 0)

    def test_mesh_normals_aya00_preserve_scratch(self) -> None:
        aya_x, aya_c = self._asset_pair("aya00")
        # 0x9898 is a real 88-point aya00 NormalProgram whose vertex map reads scratch slot 0 for seam positions.
        vb_in = bytearray()
        for i in range(300):
            ang = i * 0.1
            vb_in += struct.pack("<6f2I", math.cos(ang), i * 0.01, math.sin(ang), 0.0, 1.0, 0.0, 0, 0)
        vb_bytes = bytes(vb_in)

        scratch_pts = [(10.0, 20.0, 30.0) for _ in range(88)]
        seeded = self.machine.mesh_normals(aya_c, 0x9898, vb_bytes, scratch=scratch_pts, preserve_scratch=False)
        out_preserved = self.machine.mesh_normals(aya_c, 0x9898, vb_bytes, preserve_scratch=True)
        out_wiped = self.machine.mesh_normals(aya_c, 0x9898, vb_bytes, preserve_scratch=False)
        self.assertEqual(out_preserved, seeded)
        self.assertNotEqual(out_preserved, out_wiped)

    def test_bind_costume_joint_smoke_core_fighters(self) -> None:
        from tools.doa3_importer.doa3_native import PREFIX_TO_CHAR

        for pfx in ("kas00", "kor00", "gok00", "sui00", "nin00", "bas02"):
            xpr, cat = self._asset_pair(pfx)
            _doa3_id, doa4_id = PREFIX_TO_CHAR[pfx[:3]]
            bound_bytes, stats = self.machine.bind(xpr, cat, character=doa4_id)
            self.assertEqual(len(bound_bytes), len(xpr.data))
            self.assertTrue(stats["native_header_and_payload_equal"])
            self.assertEqual(stats["checked_bytes"], len(xpr.data))
            res = self.machine.costume_resource(doa4_id, 0)
            self.assertEqual(res["character"], doa4_id)
            if cat.joints:
                j0 = cat.joints[0]
                vb = self.machine.joint(xpr, cat, j0, [1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1])
                st = xpr.objects[j0["object"]].streams[0]
                self.assertEqual(len(vb), st.count * st.stride)


if __name__ == "__main__":
    unittest.main()
