"""DOA3 (JP 3.1) `Default.xbe` native x86 emulator adapter and 17-fighter ID translation.

Mirrors the `doa2u_native.Machine` contract using Unicorn x86_32 with DOA3's
verified `Default.xbe` VAs and twin Xbox physical/uncached memory layout
(`< 0x04000000` aliased at `+0x80000000`).

`unicorn` is imported lazily inside `Machine.__init__` after build and SHA-256
validation so pure-Python helpers (`BUILD_PROFILES`, ID tables, `read_dim_rows`,
`read_bone_row`) work under standard Python without Unicorn installed.
"""

from __future__ import annotations

import ctypes
import hashlib
import math
import os
from pathlib import Path
import struct

from tools.doa3_importer.doa3_formats import (
    Doa3Cat,
    Doa3Xpr,
    decode_doa3_cat_header,
    normalize_doa3_cat_bytes,
    unpack,
    word,
)

BUILD_PROFILES: dict[str, dict] = {
    "jp31": {
        "xbe_sha256": "469cb086048020d04fbc45b05fd5c470b479f06013d77d736c0ea11df5de85df",
        "image_base": 0x00010000,
        "dim_table_va": 0x002DC578,
        "path_table_va": 0x003001E0,
        "path_count": 1174,
        "costume_table_va": 0x00301640,
        "costume_slots": 17,
        "char_slots": 25,
        "name_table_va": 0x002FF718,
        "compact_map_va": 0x002FF868,
        "compact_inv_va": 0x002FF884,
        # CAT decode, validation, and material setup
        "cat_decode_va": 0x00049560,
        "cat_setup_reloc_va": 0x00049640,
        "cat_phys_reloc_va": 0x00045710,
        "cat_char_check_va": 0x000496D0,
        "bind_va": 0x00086F90,
        "bind_obj_va": 0x00087100,
        "bind_mat_va": 0x00087310,
        "cat_setup_va": 0x000491D0,
        "cat_setup_op1_va": 0x00049410,
        "mat_reset_va": 0x0004C490,
        "mat_rules_va": 0x0004C1A0,
        "costume_lookup_va": 0x000840D0,
        # Xbox D3D resource DMA & lock
        "d3d_dma_va": 0x001E0900,
        "d3d_ib_bind_va": 0x001F1200,
        "d3d_lock_va": 0x001DDDC0,
        "d3d_phys_va": 0x001E0740,
        # Joints, morphs, physics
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
        "soft_mesh_reset_end_va": 0x000439A5,
        "soft_scatter0_va": 0x00043CC0,
        "soft_scatter1_va": 0x00043D80,
        "soft_tag4_ctor_va": 0x00043E90,
        "soft_tag4_step_va": 0x00044150,
        "soft_tag4_scatter_va": 0x00044270,
        "chain_ctor_va": 0x00045D10,
        # Pose & skeleton
        "pose_init_dims_va": 0x00093DA0,
        "pose_init_slot_va": 0x00094010,
        "pose_solve_va": 0x00097D30,
        "pose_torso_va": 0x000986A0,
        "pose_pole_va": 0x00098180,
        "pose_eyes_va": 0x00098620,
        "pose_limbs_va": 0x0009B000,
        "pose_inv_va": 0x0004A3B0,
        "pose_no_terrain_flag_va": 0x009B26BC,
        # Globals / runtime tables
        "pushbuf_ptr_va": 0x001EDE80,
        "slot_phys_inv_ptr_va": 0x004E0750,
        "slot_phys_objs_ptr_va": 0x004E0754,
        "slot_phys_buf_va": 0x004E0758,
        "normals_scratch_va": 0x00568BE8,
        "normals_scratch_size": 0x1900,
        "phys_world_ptr_va": 0x0056CD9C,
        "morph_bone_map_va": 0x0058428C,
        "slot_joint_tbl_va": 0x00588030,
        "slot_joint_cnt_va": 0x00588830,
        "pose_mats_va": 0x00590850,
        "phys_pause_flag_va": 0x00596AA5,
        "pose_stage_mode_va": 0x00598E80,
        "pose_freeze_flag_va": 0x00596A37,
        "slot_xpr_objs_va": 0x0059C670,
        "slot_char_state_va": 0x0059CF58,
        "slot_cat_ptrs_va": 0x005A0CF8,
        "pose_inv_mats_va": 0x005A0ED0,
        "slot_xpr_txhs_va": 0x005B31C0,
        "slot_xpr_vbhs_va": 0x005B41C0,
        "pose_struct_ptrs_va": 0x005CC6D0,
        "world_mat_top_va": 0x00A49220,
    },
}

# Verified 17 playable fighters (DOA3 -> DOA4).
# Hitomi (14 -> 21, prefix "kor") is the only numeric ID change.
# Excludes unmapped/stub slots: Genra (18/bni), Chin (23/chi), Tengu (17/tng), and Kokoro (DOA4 10).
DOA3_TO_DOA4_CHAR: dict[int, int] = {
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
DOA4_TO_DOA3_CHAR: dict[int, int] = {v: k for k, v in DOA3_TO_DOA4_CHAR.items()}

PREFIX_TO_CHAR: dict[str, tuple[int, int]] = {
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

# DOA4 IDs requiring neck/pivot dim reconciliation (> 1.0 mm delta vs DOA4).
NECK_CHARACTERS: tuple[int, ...] = (0, 2, 3, 4, 6, 8, 9, 11, 19, 24)
PIVOT_CHARACTERS: tuple[int, ...] = (0, 2, 3, 4, 5, 6, 8, 9, 11, 12, 19, 20, 24)

_DIM_ROW_MAP: dict[int, int] = {**{i: i for i in range(15)}, 17: 15, 21: 16}
_DIM_BLOCK_ROWS = 17
_COSTUME_EXTS = ("cat", "xpr", "apv", "sup", "acs")
_POSE_ANGLE_CHANNELS = (*range(3, 12), *(s + j for s in (12, 20, 28, 36) for j in range(3, 8)))
_IDENT_MAT = (1.0, 0.0, 0.0, 0.0, 0.0, 1.0, 0.0, 0.0, 0.0, 0.0, 1.0, 0.0, 0.0, 0.0, 0.0, 1.0)
_ZERO_MAT = (0.0,) * 16
# DOA3 CAT LNK\0 + 0x20 channel slots -> (pos_slot, nrm_slot, op1_bone_idx)
_LNK_CHANNEL_SPEC: dict[int, tuple[int, int | None, int]] = {
    1: (1, None, 1),   # head eyes/brows -> bone 1
    3: (3, None, 1),   # head mouth -> bone 1
    4: (4, None, 0),   # chest -> bone 0
    6: (6, 8, 5),      # hand A (pos=6, nrm=8) -> bone 5
    7: (7, 9, 11),     # hand B (pos=7, nrm=9) -> bone 11
}

# Fixed Unicorn guest VA layout (< 64 MB physical Xbox address space + 0x80000000 mirror).
_XPR_BASE = 0x01800000
_XPR_SIZE = 0x00800000
_XPR_MIRROR_BASE = 0x81800000
_CAT_BASE = 0x02000000
_CAT_MAX_SIZE = 0x00400000
_GRID_RT_VA = 0x02600000
_GRID_POOL_PTR_VA = 0x02610000
_GRID_POOL_VA = 0x02620000
_OBJ_STUB_VA = 0x02700000
_VBH_STUB_VA = 0x02701000
_OBJ_TBL_VA = 0x02702000
_PUSHBUF_VA = 0x02810000
_SCRATCH_STATE_VA = 0x03000000
_SCRATCH_DESC_VA = 0x03010000
_SCRATCH_MATS_VA = 0x03020000
_SCRATCH_INV_VA = 0x03030000
_SCRATCH_JDESC_VA = 0x03040000
_SCRATCH_POINTS_VA = 0x03050000
_SP_TOP = 0x030E0000
_HALT_VA = 0x030F0000


def _require_int_id(value: int, label: str) -> int:
    if isinstance(value, bool) or not isinstance(value, int):
        raise ValueError(f"Expected integer {label}, got {value!r}")
    return value


def _get_profile(build: str) -> dict:
    if build not in BUILD_PROFILES:
        raise ValueError(f"Unsupported DOA3 build profile {build!r}; expected one of {sorted(BUILD_PROFILES)}")
    return BUILD_PROFILES[build]


def translate_doa4_to_doa3(character: int) -> int:
    """Translate a DOA4 playable fighter ID into its JP DOA3.1 equivalent."""
    char_id = _require_int_id(character, "DOA4 character ID")
    if char_id not in DOA4_TO_DOA3_CHAR:
        raise ValueError(f"Unsupported DOA4 character ID for DOA3 import: {char_id}")
    return DOA4_TO_DOA3_CHAR[char_id]


def translate_doa3_to_doa4(character: int) -> int:
    """Translate a JP DOA3.1 playable fighter ID into its DOA4 equivalent."""
    char_id = _require_int_id(character, "DOA3 character ID")
    if char_id not in DOA3_TO_DOA4_CHAR:
        raise ValueError(f"Unsupported DOA3 playable character ID: {char_id}")
    return DOA3_TO_DOA4_CHAR[char_id]


def _xbe_sections(xbe_bytes: bytes) -> list[tuple[int, int, int, int, int]]:
    """Parse XBEH section headers `(flags, vaddr, vsize, raddr, rsize)` with bounds validation."""
    if len(xbe_bytes) < 0x124 or xbe_bytes[:4] != b"XBEH":
        raise ValueError("Invalid or truncated XBEH header")
    base = word(xbe_bytes, 0x104)
    sec_cnt, sec_tbl_va = unpack(xbe_bytes, 0x11C, "2I")
    sec_tbl_off = sec_tbl_va - base
    if sec_cnt == 0 or sec_tbl_off < 0 or sec_tbl_off + 56 * sec_cnt > len(xbe_bytes):
        raise ValueError("XBE section header table out of range")
    secs: list[tuple[int, int, int, int, int]] = []
    for i in range(sec_cnt):
        flags, va, vs, ra, rs = unpack(xbe_bytes, sec_tbl_off + 56 * i, "5I")
        if rs and (ra > len(xbe_bytes) or ra + rs > len(xbe_bytes)):
            raise ValueError(f"XBE section {i} raw range [{ra:#x}, {ra + rs:#x}) out of bounds")
        secs.append((flags, va, vs, ra, rs))
    return secs


def _va_to_raw(secs: list[tuple[int, int, int, int, int]], va: int, size: int) -> int:
    """Resolve virtual address span `[va, va + size)` to raw file offset in `secs`."""
    for _, sva, _, sra, srs in secs:
        if sra and sva <= va and va + size <= sva + srs:
            return sra + (va - sva)
    raise ValueError(f"Unmapped or truncated XBE VA range [{va:#x}, {va + size:#x})")


def read_dim_rows(
    xbe_bytes: bytes,
    doa3_char: int,
    build: str = "jp31",
) -> list[tuple[float, float, float, float]]:
    """Read the 17 `vec4` bone dimension rows for `doa3_char` from a DOA3 XBE binary."""
    profile = _get_profile(build)
    char_id = _require_int_id(doa3_char, "DOA3 character ID")
    if not (0 <= char_id < profile["char_slots"]):
        raise ValueError(f"DOA3 character ID {char_id} outside [0, {profile['char_slots']})")
    secs = _xbe_sections(xbe_bytes)
    ptr_off = _va_to_raw(secs, profile["dim_table_va"] + char_id * 4, 4)
    block_va = word(xbe_bytes, ptr_off)
    if block_va == 0:
        raise ValueError(f"Null dim table pointer for DOA3 character {char_id}")
    block_off = _va_to_raw(secs, block_va, _DIM_BLOCK_ROWS * 16)
    rows: list[tuple[float, float, float, float]] = []
    for row_idx in range(_DIM_BLOCK_ROWS):
        vec = unpack(xbe_bytes, block_off + row_idx * 16, "4f")
        if not all(map(math.isfinite, vec)):
            raise ValueError(f"Non-finite dim vector at char {char_id} row {row_idx}")
        rows.append(vec)
    return rows


def read_bone_row(
    xbe_bytes: bytes,
    doa3_char: int,
    bone: int,
    build: str = "jp31",
) -> tuple[float, float, float, float]:
    """Read a single `vec4` bone dimension row (`0..14`, `17` eye17, `21` eye21) for `doa3_char`."""
    bone_id = _require_int_id(bone, "bone index")
    if bone_id not in _DIM_ROW_MAP:
        raise ValueError(f"Invalid bone index {bone_id}; expected 0..14, 17, or 21")
    rows = read_dim_rows(xbe_bytes, doa3_char, build=build)
    return rows[_DIM_ROW_MAP[bone_id]]


def _resolve_xbe_path(xbe_path: str | Path | None) -> Path:
    if xbe_path is not None:
        return Path(xbe_path)
    env_path = os.environ.get("DOA3_SOURCE_XBE") or os.environ.get("DOA2U_SOURCE_XBE")
    if env_path:
        return Path(env_path)
    repo_root = Path(__file__).resolve().parents[2]
    for root in (repo_root, repo_root.parent):
        candidate = root / "doa3_work" / "doa3_source" / "Default.xbe"
        if candidate.is_file():
            return candidate
    return repo_root / "doa3_work" / "doa3_source" / "Default.xbe"


def _obj_field(obj, key, default=None):
    if isinstance(obj, dict):
        return obj.get(key, default)
    return getattr(obj, key, default)


def _validate_lnk_map(data: bytes, map_start: int, vertex_count: int, kind: str) -> None:
    """Validate every vertex index in a DOA3 LNK scatter map before invoking native code."""
    p = map_start
    while True:
        count = unpack(data, p, "h")[0]
        p += 2
        if count == 0:
            break
        if count < 0:
            raise ValueError(f"Invalid negative vertex-run count {count} in LNK {kind} map at {p - 2:#x}")
        indices = unpack(data, p, f"{count}h")
        p += count * 2
        for v_idx in indices:
            if not (0 <= v_idx < vertex_count):
                raise ValueError(
                    f"LNK {kind} map vertex index {v_idx} out of bounds for vertex count {vertex_count}"
                )


class Machine:
    """Execute verified JP DOA3.1 `Default.xbe` native routines inside private Unicorn RAM."""

    def __init__(self, xbe_path: str | Path | None = None, build: str = "jp31"):
        self.build = build
        self.profile = _get_profile(build)
        self.xbe_path = _resolve_xbe_path(xbe_path)
        self.raw = self.xbe_path.read_bytes()
        digest = hashlib.sha256(self.raw).hexdigest()
        if digest != self.profile["xbe_sha256"]:
            raise ValueError(
                f"DOA3 executable SHA-256 mismatch for {build!r}: {digest} != {self.profile['xbe_sha256']}"
            )

        self._secs = _xbe_sections(self.raw)

        import unicorn as un  # noqa: PLC0415 - lazy import required so host Python needs no Unicorn
        from unicorn import x86_const as reg  # noqa: PLC0415

        self._un = un
        self._reg = reg
        self.u = un.Uc(un.UC_ARCH_X86, un.UC_MODE_32)

        # Twin Xbox memory layout: XPR window < 64 MB aliased to uncached mirror (+0x80000000).
        self.u.mem_map(0, _XPR_BASE)
        self._xpr_buf = (ctypes.c_uint8 * _XPR_SIZE)()
        self._last_xpr_len = 0
        self.u.mem_map_ptr(_XPR_BASE, _XPR_SIZE, un.UC_PROT_ALL, ctypes.addressof(self._xpr_buf))
        self.u.mem_map(_XPR_BASE + _XPR_SIZE, 0x04000000 - (_XPR_BASE + _XPR_SIZE))
        self.u.mem_map_ptr(_XPR_MIRROR_BASE, _XPR_SIZE, un.UC_PROT_ALL, ctypes.addressof(self._xpr_buf))

        self._writable_snapshots: list[tuple[int, bytes]] = []
        for flags, va, vs, ra, rs in self._secs:
            if rs:
                self.u.mem_write(va, self.raw[ra:ra + rs])
            if (flags & 1) or vs > rs:
                span = max(vs, rs)
                if span > 0:
                    self._writable_snapshots.append((va, bytes(self.u.mem_read(va, span))))

        cr0 = self.u.reg_read(reg.UC_X86_REG_CR0)
        self.u.reg_write(reg.UC_X86_REG_CR0, (cr0 & ~(1 << 2)) | (1 << 1))
        cr4 = self.u.reg_read(reg.UC_X86_REG_CR4)
        self.u.reg_write(reg.UC_X86_REG_CR4, cr4 | (1 << 9) | (1 << 10))
        self._reset_fpu()
        self._reset_pushbuffer()

    def _reset_fpu(self) -> None:
        self.u.reg_write(self._reg.UC_X86_REG_MXCSR, 0x1F80)
        self.u.reg_write(self._reg.UC_X86_REG_FPCW, 0x27F)
        self.u.reg_write(self._reg.UC_X86_REG_FPTAG, 0xFFFF)

    def _reset_pushbuffer(self) -> None:
        self.put(self.profile["pushbuf_ptr_va"], _PUSHBUF_VA)
        self.put(_PUSHBUF_VA, _PUSHBUF_VA + 0x100, _PUSHBUF_VA + 0x10000)

    def _reset_ram(self) -> None:
        for va, snapshot in self._writable_snapshots:
            self.u.mem_write(va, snapshot)
        self._reset_fpu()
        self._reset_pushbuffer()

    def put(self, addr: int, *values: int) -> None:
        """Write unsigned 32-bit little-endian integers at guest VA `addr`."""
        self.u.mem_write(addr, struct.pack("<" + "I" * len(values), *values))

    def run(
        self,
        address: int,
        args: tuple[int, ...] | list[int] = (),
        limit: int = 8_000_000,
        *,
        eax: int | None = None,
        ecx: int | None = None,
        edx: int | None = None,
        ebx: int | None = None,
        esi: int | None = None,
        edi: int | None = None,
        halt: int = _HALT_VA,
    ) -> int:
        """Execute guest routine at `address` with return sentinel `halt` and return `EAX`."""
        reg = self._reg
        self.put(_SP_TOP, halt, *args)
        self.u.reg_write(reg.UC_X86_REG_ESP, _SP_TOP)
        for reg_id, val in (
            (reg.UC_X86_REG_EAX, eax),
            (reg.UC_X86_REG_ECX, ecx),
            (reg.UC_X86_REG_EDX, edx),
            (reg.UC_X86_REG_EBX, ebx),
            (reg.UC_X86_REG_ESI, esi),
            (reg.UC_X86_REG_EDI, edi),
        ):
            if val is not None:
                self.u.reg_write(reg_id, val)
        self.u.emu_start(address, halt, count=limit)
        eip = self.u.reg_read(reg.UC_X86_REG_EIP)
        if eip != halt:
            raise RuntimeError(f"DOA3 routine {address:#x} stopped at {eip:#x} instead of {halt:#x}")
        return self.u.reg_read(reg.UC_X86_REG_EAX)

    def _load_xpr(self, data: bytes) -> None:
        if len(data) > _XPR_SIZE:
            raise ValueError(f"XPR size {len(data):#x} exceeds twin XPR window {_XPR_SIZE:#x}")
        clear_len = min(_XPR_SIZE, max(len(data) + 64, self._last_xpr_len))
        ctypes.memset(ctypes.addressof(self._xpr_buf), 0, clear_len)
        ctypes.memmove(ctypes.addressof(self._xpr_buf), data, len(data))
        self._last_xpr_len = len(data)

    def _load_cat(self, data: bytes) -> None:
        if len(data) > _CAT_MAX_SIZE:
            raise ValueError(f"CAT size {len(data):#x} exceeds CAT buffer {_CAT_MAX_SIZE:#x}")
        self.u.mem_write(_CAT_BASE, data)

    def _verify_native_bind(self, model: Doa3Xpr, xpr_bound: bytes) -> None:
        """Verify 0x086F90/0x087100/0x087310 XPR header, stream, and material texture patches."""
        for p in model.vertex_headers + model.texture_headers:
            exp_val = (_XPR_BASE + model.payload + word(model.data, p + 4)) & 0x03FFFFFF
            act_val = word(xpr_bound, p + 4)
            if act_val != exp_val:
                raise AssertionError(f"0x086F90 header offset mismatch at {p:#x}: {act_val:#x} != {exp_val:#x}")

        vb_idx = 0
        for obj in model.objects:
            for s in obj.streams:
                act_vbh = word(xpr_bound, s.descriptor + 4)
                exp_vbh = _XPR_BASE + model.vertex_headers[vb_idx]
                if act_vbh != exp_vbh:
                    raise AssertionError(
                        f"0x087100 stream VBH mismatch at obj {obj.index}: {act_vbh:#x} != {exp_vbh:#x}"
                    )
                vb_idx += 1
            for m in obj.materials:
                for i, t_idx in enumerate(m.textures):
                    act_tex = word(xpr_bound, m.offset + 0x6C + i * 16)
                    exp_tex = (
                        0
                        if t_idx == 0x888 or t_idx >= 0x80000000
                        else _XPR_BASE + model.texture_headers[t_idx]
                    )
                    if act_tex != exp_tex:
                        raise AssertionError(
                            f"0x087310 material tex[{i}] mismatch at obj {obj.index}: {act_tex:#x} != {exp_tex:#x}"
                        )

    def _run_bind_pipeline(
        self,
        model: Doa3Xpr,
        cat: Doa3Cat,
        doa3_char: int,
        *,
        slot: int = 0,
        mode: int = 0,
        verify: bool = False,
    ) -> bytes:
        """Bind `model` XPR and run `0x049560`/`0x0496D0`/`0x04C490`/`0x0491D0` in Unicorn."""
        prof = self.profile
        self._load_xpr(model.data)
        self._load_cat(cat.data)
        self.put(prof["slot_cat_ptrs_va"] + slot * 0x1C, _CAT_BASE)
        self.u.mem_write(prof["slot_char_state_va"] + slot * 0x68 + 1, bytes([doa3_char]))
        self.run(prof["bind_va"], (slot, mode), eax=_XPR_BASE)
        if verify:
            self._verify_native_bind(model, bytes(self.u.mem_read(_XPR_BASE, len(model.data))))
        self.run(prof["cat_decode_va"], eax=slot)
        valid = self.run(prof["cat_char_check_va"], (0, doa3_char), eax=slot)
        if valid != 1:
            raise ValueError(f"CAT charId validation (0x0496D0) rejected DOA3 char {doa3_char}")
        self.run(prof["mat_reset_va"])
        self.run(prof["cat_setup_va"], eax=0, ebx=slot)
        return bytes(self.u.mem_read(_XPR_BASE, len(model.data)))

    def _prepare_stub_vbh(self, vb_bytes: bytes, obj_idx: int | None = None) -> tuple[int, int]:
        """Load `vb_bytes` into twin XPR buffer and prepare a standalone VBH/OBJ stub."""
        self._load_xpr(vb_bytes)
        self.u.mem_write(_OBJ_STUB_VA, bytes(0x60))
        self.put(_OBJ_STUB_VA + 0x14, _VBH_STUB_VA)
        self.put(_VBH_STUB_VA, 0x00800001, _XPR_BASE, 0)
        if obj_idx is not None:
            self.put(_OBJ_TBL_VA + obj_idx * 4, _OBJ_STUB_VA)
            self.put(self.profile["slot_phys_objs_ptr_va"], _OBJ_TBL_VA)
        return _OBJ_STUB_VA, len(vb_bytes)

    def _install_ret_hook(self, va: int, pop_bytes: int = 0):
        un = self._un
        reg = self._reg

        def _skip(uc, _addr, _size, _data):
            sp = uc.reg_read(reg.UC_X86_REG_ESP)
            ret_addr = word(bytes(uc.mem_read(sp, 4)), 0)
            uc.reg_write(reg.UC_X86_REG_ESP, sp + 4 + pop_bytes)
            uc.reg_write(reg.UC_X86_REG_EIP, ret_addr)

        return self.u.hook_add(un.UC_HOOK_CODE, _skip, begin=va, end=va)

    def decode(self, raw: bytes, kind: str) -> bytes:
        """Decode or validate DOA3 `xpr` or PRNG-encoded `cat` bytes."""
        data = bytes(raw)
        if kind == "xpr":
            if len(data) < 20 or data[:4] != b"XPR0":
                raise ValueError("Invalid DOA3 XPR0 asset header")
            return data
        if kind != "cat":
            raise ValueError(f"Unsupported decode kind {kind!r}; expected 'xpr' or 'cat'")

        # Validate structure via pure parser, then execute 0x049560 header decode natively
        # with relocator callees skipped so raw section-only bytes without full tables succeed.
        _, setup_py, phys_py, morph_py, joint_py = decode_doa3_cat_header(data)
        self._reset_ram()
        self._load_cat(data)
        self.put(self.profile["slot_cat_ptrs_va"], _CAT_BASE)
        h_setup = self._install_ret_hook(self.profile["cat_setup_reloc_va"])
        h_phys = self._install_ret_hook(self.profile["cat_phys_reloc_va"])
        try:
            self.run(self.profile["cat_decode_va"], eax=0)
        finally:
            self.u.hook_del(h_setup)
            self.u.hook_del(h_phys)

        base_ptr, phys_ptr, morph_ptr, joint_ptr, setup_ptr = struct.unpack(
            "<5I", self.u.mem_read(self.profile["slot_cat_ptrs_va"], 20)
        )
        setup_emu = (setup_ptr - _CAT_BASE) if setup_ptr else 0
        phys_emu = (phys_ptr - _CAT_BASE) if phys_ptr else 0
        morph_emu = (morph_ptr - _CAT_BASE) if morph_ptr else 0
        joint_emu = (joint_ptr - _CAT_BASE) if joint_ptr else 0
        if (setup_emu, phys_emu, morph_emu, joint_emu) != (setup_py, phys_py, morph_py, joint_py):
            raise RuntimeError("Native CAT PRNG decode mismatch against DOA3 header")
        return normalize_doa3_cat_bytes(data)

    def bind(self, model: Doa3Xpr, cat: Doa3Cat, character: int = 13) -> tuple[bytes, dict]:
        """Bind `model` + `cat` in Unicorn and return `(resolved_xpr_bytes, stats)`."""
        doa3_char = translate_doa4_to_doa3(character)
        self._reset_ram()
        self._run_bind_pipeline(model, cat, doa3_char, verify=True)

        resolved = bytearray(model.data)
        changed = 0
        for obj in model.objects:
            for m in obj.materials:
                # 0x04C1A0 writes mat+0x20 (shader_mode) + 17 D3DMATERIAL8 floats at mat+0x24..0x68 (72B total).
                block = bytes(self.u.mem_read(_XPR_BASE + m.offset + 0x20, 72))
                if block != resolved[m.offset + 0x20:m.offset + 0x68]:
                    changed += 1
                resolved[m.offset + 0x20:m.offset + 0x68] = block
        return bytes(resolved), {
            "native_header_and_payload_equal": True,
            "checked_bytes": len(model.data),
            "material_blocks_changed": changed,
        }

    def costume_resource(self, character: int, index: int) -> dict:
        """Look up AFS costume archive indices and original paths at `0x00301640`."""
        doa3_char = translate_doa4_to_doa3(character)
        slot_idx = _require_int_id(index, "costume index")
        prof = self.profile
        if not (0 <= slot_idx < prof["costume_slots"]):
            raise ValueError(f"Costume index {slot_idx} outside [0, {prof['costume_slots']})")
        addr = prof["costume_table_va"] + (slot_idx * prof["char_slots"] + doa3_char) * 10
        ids = struct.unpack("<5H", self.u.mem_read(addr, 10))  # (cat, xpr, apv, sup, acs)

        by_kind: dict[str, dict] = {}
        for kind, entry_id in zip(_COSTUME_EXTS, ids):
            path_str = None
            if entry_id < prof["path_count"]:
                str_va = word(bytes(self.u.mem_read(prof["path_table_va"] + entry_id * 4, 4)), 0)
                if str_va:
                    path_str = bytes(self.u.mem_read(str_va, 128)).split(b"\x00", 1)[0].decode("ascii", "replace")
            by_kind[kind] = {
                "kind": kind,
                "logical_id": entry_id,
                "archive": 0,
                "entry": None if entry_id == 0xFFFF else entry_id,
                "path": path_str,
            }
        # Order xpr, cat first (matching DOA2U model-before-cat resource order), then apv, sup, acs.
        resources = [by_kind[k] for k in ("xpr", "cat", "apv", "sup", "acs")]
        return {
            "character": character,
            "doa3_character": doa3_char,
            "costume_index": slot_idx,
            "pair_address": hex(addr),
            "entries": list(ids),
            "resources": resources,
        }

    def palette(self, character: int, recipe: int, matrices) -> tuple[float, ...]:
        """Unsupported on DOA3: all DOA3 mesh objects use rigid single-bone streams."""
        raise NotImplementedError("DOA3 uses rigid single-bone objects only (no skinning palette)")

    def joint(self, model: Doa3Xpr, cat: Doa3Cat, joint: dict, relative) -> bytes:
        """Execute `0x052046` on a single CAT joint record with 4x4 `relative` matrix."""
        if len(relative) != 16:
            raise ValueError(f"Expected 16-float relative matrix, got {len(relative)}")
        prof = self.profile
        obj_idx = _obj_field(joint, "object")
        pat_off = _obj_field(joint, "pattern")
        verts_off = _obj_field(joint, "vertices")
        stream = model.objects[obj_idx].streams[0]

        self._reset_ram()
        self._load_xpr(model.data)
        self._load_cat(cat.data)
        self.run(prof["bind_va"], (0, 0), eax=_XPR_BASE)
        obj_va = word(bytes(self.u.mem_read(prof["slot_xpr_objs_va"] + obj_idx * 4, 4)), 0)
        b1 = int(_obj_field(joint, "bone1", 0)) & 0xFF
        b2 = int(_obj_field(joint, "bone2", 0)) & 0xFF
        flags = int(_obj_field(joint, "flags", 1)) & 0xFF

        self.u.mem_write(prof["world_mat_top_va"], struct.pack("<16f", *relative))
        pat_va = _CAT_BASE + pat_off if pat_off else 0
        verts_va = _CAT_BASE + verts_off if verts_off else 0
        self.u.mem_write(
            _SCRATCH_JDESC_VA,
            struct.pack("<3I3Bx4I", obj_va, pat_va, verts_va, b1, b2, flags, 0, 0, 0, 0),
        )
        self.run(prof["joint_step_va"], eax=_SCRATCH_JDESC_VA)
        return bytes(self._xpr_buf[stream.vertex_offset:stream.vertex_offset + stream.count * stream.stride])

    def joint_eval(self, model: Doa3Xpr, cat: Doa3Cat, matrices, inv_matrices, character: int = 5) -> bytes:
        """Run full `0x051F00` + `0x051FFB` joint evaluation across all CAT seams."""
        doa3_char = translate_doa4_to_doa3(character)
        flat_mats = [v for row in matrices for v in row] if matrices and isinstance(matrices[0], (list, tuple)) else list(matrices)
        flat_inv = [v for row in inv_matrices for v in row] if inv_matrices and isinstance(inv_matrices[0], (list, tuple)) else list(inv_matrices)
        if len(flat_mats) < 23 * 16 or len(flat_inv) < 23 * 16:
            raise ValueError("Expected at least 23 4x4 matrices for joint_eval")
        if len(flat_mats) * 4 > 0x10000 or len(flat_inv) * 4 > 0x10000:
            raise ValueError("Matrix bank exceeds 64 KB scratch window (0x10000 bytes)")

        self._reset_ram()
        self._run_bind_pipeline(model, cat, doa3_char)
        self.u.mem_write(_SCRATCH_MATS_VA, struct.pack(f"<{len(flat_mats)}f", *flat_mats))
        self.u.mem_write(_SCRATCH_INV_VA, struct.pack(f"<{len(flat_inv)}f", *flat_inv))
        self.run(self.profile["joint_eval_va"], (_SCRATCH_MATS_VA, _SCRATCH_INV_VA), eax=0)
        return bytes(self._xpr_buf[:len(model.data)])

    def joint_frame_flags(self, character: int, cat: Doa3Cat) -> int:
        """DOA3 has no per-frame joint bitmask helper; returns 0 after validating character."""
        translate_doa4_to_doa3(character)
        return 0

    def _apply_morph_target(
        self,
        cat_data: bytes,
        map_off: int,
        base_off: int,
        delta_off: int | None,
        obj_va: int,
        vertex_count: int,
        weight: float,
        v1_va: int,
        v2_va: int,
        desc_va: int,
        kind: str,
    ) -> None:
        """Validate LNK scatter indices against `vertex_count` and execute base or weighted delta scatter."""
        _validate_lnk_map(cat_data, map_off, vertex_count, kind)
        if base_off < 0 or base_off >= len(cat_data):
            raise ValueError(f"LNK {kind} base offset {base_off:#x} out of range")
        if delta_off is None:
            self.u.mem_write(desc_va, struct.pack("<5I", 0, _CAT_BASE + map_off, _CAT_BASE + base_off, 0, obj_va))
            self.run(v1_va, eax=desc_va)
            return
        if delta_off < 0 or delta_off >= len(cat_data):
            raise ValueError(f"LNK {kind} delta offset {delta_off:#x} out of range")
        self.u.mem_write(
            desc_va,
            struct.pack("<5If", 0, _CAT_BASE + map_off, _CAT_BASE + base_off, _CAT_BASE + delta_off, obj_va, float(weight)),
        )
        self.run(v2_va, eax=desc_va)

    def morph(self, model: Doa3Xpr, cat: Doa3Cat, channel, sample: int | None, *, weight: float = 1.0) -> bytes:
        """Execute native DOA3 LNK morph scatter (`0x04B050`/`0x04B110` pos, `0x04B6A0`/`0x04B760` nrm).

        `channel` may be a DOA3 LNK slot ID (`1`=eyes/brows, `3`=mouth, `4`=chest, `6`=hand A, `7`=hand B)
        or a structured channel mapping/object providing `object_index`, `map_offsets`, and block `origin`/`table`.
        Pass `sample=None` to scatter the neutral `base` state or an integer index for weighted delta evaluation.
        """
        if not cat.has_lnk:
            raise ValueError("CAT asset does not contain a LNK\\0 morph table")
        prof = self.profile

        if isinstance(channel, int) and not isinstance(channel, bool):
            if channel not in _LNK_CHANNEL_SPEC:
                supported = tuple(sorted(_LNK_CHANNEL_SPEC))
                raise ValueError(f"Unsupported DOA3 LNK morph channel {channel}; expected one of {supported}")
            pos_slot, nrm_slot, bone_idx = _LNK_CHANNEL_SPEC[channel]
            lnk_base = cat.morph + 0x20
            lnk_ptrs = unpack(cat.data, lnk_base, "10i")
            pos_rel = lnk_ptrs[pos_slot]
            if pos_rel <= 0:
                raise ValueError(f"Morph channel {channel} absent in CAT LNK table")
            op1 = cat.op1_buffers.get(1)
            if not op1 or not (0 <= bone_idx < len(op1)) or op1[bone_idx] < 0:
                raise ValueError(f"CAT op1[1] bone {bone_idx} unmapped for morph channel {channel}")
            obj_idx = op1[bone_idx]
            targets: list[tuple[int, int, int | None, int, int, int, str]] = []
            for slot, v1_key, v2_key, desc_off, kind in (
                (pos_slot, "morph_vtx1_va", "morph_vtx2_va", 0x00, "position"),
                (nrm_slot, "morph_nrm1_va", "morph_nrm2_va", 0x40, "normal"),
            ):
                if slot is None or lnk_ptrs[slot] <= 0:
                    continue
                blk = lnk_base + lnk_ptrs[slot]
                n_s, map_rel, base_rel = unpack(cat.data, blk, "3I")
                if sample is None:
                    delta_off = None
                else:
                    if slot == pos_slot and not (0 <= sample < n_s):
                        raise ValueError(f"Morph sample {sample} out of range (n={n_s})")
                    if slot != pos_slot and not (0 <= sample < n_s):
                        continue
                    delta_off = blk + word(cat.data, blk + 0x0C + sample * 4)
                targets.append((blk + map_rel, blk + base_rel, delta_off, prof[v1_key], prof[v2_key], desc_off, kind))
        else:
            obj_idx = _require_int_id(int(_obj_field(channel, "object_index")), "object_index")
            table_off = _obj_field(channel, "table")
            nrm_table_off = _obj_field(channel, "nrm_table")
            map_offsets = _obj_field(channel, "map_offsets")
            if not map_offsets:
                raise ValueError("Structured morph channel requires non-empty 'map_offsets'")
            base_offsets = _obj_field(channel, "base_offsets")
            pos_origin = _obj_field(channel, "origin")
            if pos_origin is None:
                pos_origin = _obj_field(channel, "pos_origin")
            if pos_origin is None:
                pos_origin = _obj_field(channel, "offset")
            if pos_origin is None:
                pos_origin = (table_off - 0x0C) if table_off is not None and table_off >= 0x0C else cat.morph
            nrm_origin = _obj_field(channel, "nrm_origin")
            if nrm_origin is None:
                nrm_origin = pos_origin
            table_stride = int(_obj_field(channel, "table_stride", 4))

            targets = []
            for idx, (orig, v1_key, v2_key, desc_off, kind) in enumerate((
                (pos_origin, "morph_vtx1_va", "morph_vtx2_va", 0x00, "position"),
                (nrm_origin, "morph_nrm1_va", "morph_nrm2_va", 0x40, "normal"),
            )):
                if idx >= len(map_offsets) or not map_offsets[idx]:
                    continue
                map_off = int(map_offsets[idx])
                if base_offsets is not None and idx < len(base_offsets) and base_offsets[idx] is not None:
                    base_off = int(base_offsets[idx])
                else:
                    base_off = int(orig) + word(cat.data, int(orig) + 8)
                if sample is None:
                    delta_off = None
                else:
                    if sample < 0:
                        raise ValueError(f"Morph sample {sample} out of range")
                    tbl = table_off if idx == 0 or nrm_table_off is None else nrm_table_off
                    if tbl is None:
                        raise ValueError("Structured morph channel requires 'table' when sample is given")
                    entry_off = tbl + sample * table_stride + (4 if idx == 1 and nrm_table_off is None and table_stride == 8 else 0)
                    delta_off = int(orig) + word(cat.data, entry_off)
                targets.append((map_off, base_off, delta_off, prof[v1_key], prof[v2_key], desc_off, kind))

        if not (0 <= obj_idx < len(model.objects)) or not model.objects[obj_idx].streams:
            raise ValueError(f"Morph target object {obj_idx} missing vertex stream")
        stream = model.objects[obj_idx].streams[0]
        if stream.stride != 32:
            raise ValueError(f"Expected 32-byte vertex stream on object {obj_idx}, got stride {stream.stride}")
        for map_off, base_off, delta_off, _, _, _, kind in targets:
            _validate_lnk_map(cat.data, map_off, stream.count, kind)
            if base_off < 0 or base_off >= len(cat.data):
                raise ValueError(f"LNK {kind} base offset {base_off:#x} out of range")
            if delta_off is not None and (delta_off < 0 or delta_off >= len(cat.data)):
                raise ValueError(f"LNK {kind} delta offset {delta_off:#x} out of range")

        self._reset_ram()
        self._load_xpr(model.data)
        self._load_cat(cat.data)
        self.run(prof["bind_va"], (0, 0), eax=_XPR_BASE)
        obj_va = word(bytes(self.u.mem_read(prof["slot_xpr_objs_va"] + obj_idx * 4, 4)), 0)
        for map_off, base_off, delta_off, v1_va, v2_va, desc_off, kind in targets:
            self._apply_morph_target(
                cat.data,
                map_off,
                base_off,
                delta_off,
                obj_va,
                stream.count,
                weight,
                v1_va,
                v2_va,
                _SCRATCH_DESC_VA + desc_off,
                kind,
            )
        return bytes(self._xpr_buf[stream.vertex_offset:stream.vertex_offset + stream.count * stream.stride])

    def soft_mesh(self, cat: Doa3Cat, config, translation, nodes: bytes, initial: bytes) -> tuple[bytes, bytes]:
        """Execute Tag-5 `soft_mesh` reset (`0x0438C0`) and point scatter (`0x043CC0`/`0x043D80`)."""
        prof = self.profile
        src_off = _obj_field(config, "source_offset")
        ptrs = _obj_field(config, "pointers")
        bind_pts = _obj_field(config, "bind_points")
        mesh_idx = _obj_field(config, "mesh")
        bone_idx = _obj_field(config, "bone")

        self._reset_ram()
        raw = bytearray(cat.data)
        for i, p in enumerate(ptrs):
            struct.pack_into("<I", raw, src_off + 0x1C + 4 * i, _CAT_BASE + p if p else 0)
        self._load_cat(bytes(raw))
        obj_va, vb_len = self._prepare_stub_vbh(initial, obj_idx=mesh_idx)
        self.u.mem_write(_SCRATCH_POINTS_VA, bytes(len(nodes)))
        self.put(_SCRATCH_DESC_VA, len(bind_pts), _CAT_BASE + src_off, _SCRATCH_POINTS_VA)

        self.put(prof["phys_world_ptr_va"], _SCRATCH_MATS_VA)
        self.put(prof["slot_phys_inv_ptr_va"], _SCRATCH_INV_VA)
        self.u.mem_write(prof["phys_pause_flag_va"], b"\x00")
        for bank, sign in ((_SCRATCH_MATS_VA, 1.0), (_SCRATCH_INV_VA, -1.0)):
            t = [float(v) * sign for v in translation]
            self.u.mem_write(bank + bone_idx * 64, struct.pack("<16f", 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, *t, 1))

        # 0x0438C0 writes initialized nodes before soft_mesh_reset_end_va (0x0439A5), then calls 0x03CF50.
        reset_end_va = prof["soft_mesh_reset_end_va"]
        self.put(_SP_TOP, _HALT_VA, _SCRATCH_DESC_VA)
        self.u.reg_write(self._reg.UC_X86_REG_ESP, _SP_TOP)
        self.u.emu_start(prof["soft_step_va"], reset_end_va, count=8_000_000)
        eip = self.u.reg_read(self._reg.UC_X86_REG_EIP)
        if eip != reset_end_va:
            raise RuntimeError(f"soft_mesh reset stopped at {eip:#x} instead of {reset_end_va:#x}")
        reset = bytes(self.u.mem_read(_SCRATCH_POINTS_VA, len(nodes)))

        self.u.mem_write(_SCRATCH_POINTS_VA, nodes)
        hook_np = self._install_ret_hook(prof["mesh_normals_va"])
        try:
            if len(ptrs) > 1 and ptrs[1]:
                self.run(prof["soft_scatter1_va"], (_SCRATCH_DESC_VA, obj_va))
            else:
                self.run(prof["soft_scatter0_va"], (obj_va,), eax=_SCRATCH_DESC_VA)
        finally:
            self.u.hook_del(hook_np)
        return reset, bytes(self._xpr_buf[:vb_len])

    def mesh_normals(
        self,
        cat: Doa3Cat,
        pointer: int,
        initial: bytes,
        *,
        scratch=None,
        preserve_scratch: bool = False,
    ) -> bytes:
        """Execute native `0x03CF50` smooth vertex-normal reconstruction on `initial` VB."""
        prof = self.profile
        cnt, _res, *ptrs = unpack(cat.data, pointer, "2H5I")
        scratch_size = prof["normals_scratch_size"]
        if cnt * 16 > scratch_size:
            raise ValueError(f"NormalProgram count {cnt} exceeds scratch capacity ({scratch_size // 16})")
        saved_scratch = (
            bytes(self.u.mem_read(prof["normals_scratch_va"], scratch_size))
            if preserve_scratch
            else None
        )
        self._reset_ram()
        self._load_cat(cat.data)
        obj_va, vb_len = self._prepare_stub_vbh(initial)
        # In raw DOA3 .cat files, NormalProgram pointers resolve relative to cat.physics (if < cat len).
        phys_origin = _CAT_BASE + cat.physics
        for i, p in enumerate(ptrs):
            self.put(_CAT_BASE + pointer + 4 + i * 4, phys_origin + p if p else 0)
        if saved_scratch is not None:
            self.u.mem_write(prof["normals_scratch_va"], saved_scratch)
        else:
            for i in range(cnt):
                xyz = (0.0, 0.0, 0.0) if scratch is None else scratch[i]
                self.u.mem_write(prof["normals_scratch_va"] + i * 16, struct.pack("<4f", *xyz, 1.0))

        self.run(prof["mesh_normals_va"], (obj_va, _CAT_BASE + pointer))
        return bytes(self._xpr_buf[:vb_len])

    def grid_mesh(self, cat: Doa3Cat, grid, columns, initial: bytes, *, inverse=None) -> bytes:
        """Execute Tag-2 `0x03E1F0` constructor and direct/offset writer (`0x03DC80`/`0x03DE90`)."""
        prof = self.profile
        src_off = _obj_field(grid, "source_offset")
        hdr = _obj_field(grid, "header")
        ptrs = _obj_field(grid, "pointers")
        offset_mesh = bool(_obj_field(grid, "offset_mesh", hdr[8] & 0x80))

        self._reset_ram()
        raw = bytearray(cat.data)
        for i, p in enumerate(ptrs):
            struct.pack_into("<I", raw, src_off + 0x34 + 4 * i, _CAT_BASE + p if p else 0)
        self._load_cat(bytes(raw))
        obj_va, vb_len = self._prepare_stub_vbh(initial)

        self.u.mem_write(_GRID_RT_VA, bytes(0x280))
        self.put(_GRID_POOL_PTR_VA, _GRID_POOL_VA)
        self.run(prof["grid_ctor_va"], (_GRID_POOL_VA,), eax=_CAT_BASE + src_off, esi=_GRID_RT_VA)

        for i, col in enumerate(columns):
            nodes_va = word(bytes(self.u.mem_read(_GRID_RT_VA + 0x58 + i * 0x1C, 4)), 0)
            for j, point in enumerate(col):
                self.u.mem_write(nodes_va + j * 64, struct.pack("<3f", *point))

        inv_data = struct.pack("<16f", *(_IDENT_MAT if inverse is None else inverse))
        self.put(prof["slot_phys_inv_ptr_va"], _SCRATCH_INV_VA)
        self.u.mem_write(_SCRATCH_INV_VA + hdr[2] * 64, inv_data)
        self.u.mem_write(prof["phys_pause_flag_va"], b"\x00")
        self.u.mem_write(_SCRATCH_MATS_VA, struct.pack("<16f", *_IDENT_MAT))

        if offset_mesh:
            self.run(prof["grid_offset_va"], (_GRID_RT_VA, _SCRATCH_MATS_VA, obj_va, 0))
        else:
            self.run(prof["grid_direct_va"], (_GRID_RT_VA,), eax=obj_va)
        return bytes(self._xpr_buf[:vb_len])

    def chain_mesh(self, *args, **kwargs) -> bytes:
        """Unsupported on DOA3 character assets: 0 Tag-14 chain records exist on disc."""
        raise NotImplementedError("DOA3 character .cat files contain 0 Tag-14 chain instances")

    def pose(
        self,
        character: int,
        sample,
        model_mode: int = 2,
        joint_flags: int = 0,
        *,
        angle_units=None,
    ) -> list[list[float]]:
        """Execute native DOA3 pose solver (`0x093DA0`->`0x097D30`->`0x04A3B0`) returning 32 matrices."""
        doa3_char = translate_doa4_to_doa3(character)
        if len(sample) < 44:
            raise ValueError(f"Expected at least 44 pose channels, got {len(sample)}")
        if angle_units is not None:
            if len(angle_units) != 44:
                raise ValueError(f"Expected 44 channel angle-unit entries, got {len(angle_units)}")
            for idx in _POSE_ANGLE_CHANNELS:
                v = angle_units[idx]
                if type(v) is not int or not (0 <= v <= 65535):
                    raise ValueError(f"Expected unsigned 16-bit int at angle_units[{idx}], got {v!r}")

        def _units(idx: int) -> int:
            if angle_units is not None:
                return angle_units[idx]
            return int(sample[idx] * 65536.0 / (2.0 * math.pi)) & 0xFFFF

        _ = model_mode, joint_flags  # retained for signature compatibility with doa2u_native.Machine.pose
        prof = self.profile
        self._reset_ram()
        self.run(prof["pose_init_dims_va"], eax=doa3_char, ecx=0)
        self.run(prof["pose_init_slot_va"], eax=0)

        pose_ptr = word(bytes(self.u.mem_read(prof["pose_struct_ptrs_va"], 4)), 0)
        self.u.mem_write(pose_ptr, bytes(0x2B8))

        # DOA3 slot 0 actor state: root translation at +0x04 (+0x59CF5C) = (0, sample[1], 0).
        actor_base = prof["slot_char_state_va"]
        self.u.mem_write(actor_base, bytes(0x68))
        self.u.mem_write(actor_base + 1, bytes([doa3_char]))
        self.u.mem_write(actor_base + 4, struct.pack("<3f", 0.0, float(sample[1]), 0.0))
        self.u.mem_write(0x005CB4C8 + 0x59, b"\xFF")
        self.u.mem_write(prof["pose_stage_mode_va"], b"\x01")
        self.u.mem_write(0x005CB688, b"\x00")
        self.u.mem_write(prof["pose_freeze_flag_va"], b"\x00")
        self.u.mem_write(prof["pose_no_terrain_flag_va"], b"\x01")
        self.u.mem_write(0x00C59862, b"\x00")
        self.u.mem_write(0x0059D068, struct.pack("<f", 1.0))

        # Torso hierarchy: pelvis (sample[3:6] -> +0x30), chest (sample[6:9] -> +0x10), head (sample[9:12] -> +0x20).
        for offset, start in ((0x30, 3), (0x10, 6), (0x20, 9)):
            self.u.mem_write(pose_ptr + offset, struct.pack("<3i", *(_units(i) for i in range(start, start + 3))))

        pelvis_y = float(sample[1])
        for limb_idx, start in enumerate((12, 20, 28, 36)):
            limb_va = pose_ptr + 0x40 + limb_idx * 0x28
            self.u.mem_write(
                limb_va,
                struct.pack("<3f", float(sample[start]), float(sample[start + 1]) - pelvis_y, float(sample[start + 2])),
            )
            self.u.mem_write(
                limb_va + 0x10,
                struct.pack("<3i", *(_units(j) for j in range(start + 3, start + 6))),
            )
            self.u.mem_write(limb_va + 0x20, struct.pack("<2i", _units(start + 6), _units(start + 7)))

        self.u.mem_write(prof["pose_mats_va"], bytes(23 * 64))
        self.run(prof["pose_solve_va"], edi=0)
        self.run(prof["pose_inv_va"], (0,))

        raw_mats = self.u.mem_read(prof["pose_mats_va"], 23 * 64)
        matrices: list[list[float]] = []
        for i in range(23):
            mat = struct.unpack_from("<16f", raw_mats, i * 64)
            if mat == _ZERO_MAT:
                matrices.append(list(_IDENT_MAT))
            else:
                matrices.append(list(mat))
        while len(matrices) < 32:
            matrices.append(list(_IDENT_MAT))

        if not all(math.isfinite(v) for m in matrices for v in m):
            raise AssertionError("Non-finite value in solved DOA3 pose skeleton")
        for i in range(15):
            m = matrices[i]
            err = max(abs(sum(m[a * 4 + k] * m[b * 4 + k] for k in range(3)) - (a == b)) for a in range(3) for b in range(3))
            if err > 0.002:
                raise AssertionError(f"Non-orthogonal DOA3 source bone rotation {i} (err={err:.6f}): {m}")
        return matrices
