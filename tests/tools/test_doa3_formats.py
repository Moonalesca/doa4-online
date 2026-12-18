"""Tests for DOA3 binary format parsers (tools/doa3_importer/doa3_formats.py).

Every fixture here is synthetic: zero game bytes are read or embedded.

Run: py -3 -I tests/tools/test_doa3_formats.py -v
"""
import hashlib
import math
import os
import struct
import sys
import unittest
from unittest import mock

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
if ROOT not in sys.path:
    sys.path.insert(0, ROOT)

from tools.doa3_importer import doa3_formats  # noqa: E402


def _morton_index(x, y, width, height):
    """Independent reference Xbox Morton/Z-order swizzle index for A8R8G8B8."""
    idx = 0
    bit = 1
    dst = 1
    while bit < max(width, height):
        if bit < width:
            if x & bit:
                idx |= dst
            dst <<= 1
        if bit < height:
            if y & bit:
                idx |= dst
            dst <<= 1
        bit <<= 1
    return idx


def _build_synthetic_xpr(*, bad_magic=False, non_zero_weight_kind=False, slot1_active=False,
                         nan_vertex=False, oob_index=False, truncate_at=None):
    """Construct a complete valid synthetic DOA3 XPR0 buffer (2 objects, 3 textures)."""
    # Textures:
    #   tex0: format 0x06 (A8R8G8B8 swizzled), 4x2 (non-square), 1 mip
    #   tex1: format 0x0C (DXT1), 4x4, 1 mip (8 bytes)
    #   tex2: format 0x0F (DXT5), 8x8, 3 mips (64 + 16 + 16 = 96 bytes)
    tex0_w, tex0_h = 4, 2
    tex0_rgba_expected = []
    tex0_swizzled = bytearray(tex0_w * tex0_h * 4)
    for y in range(tex0_h):
        for x in range(tex0_w):
            r, g, b, a = (10 + x * 20, 40 + y * 50, 100 + x + y, 200 + x)
            tex0_rgba_expected.extend((r, g, b, a))
            p = _morton_index(x, y, tex0_w, tex0_h) * 4
            tex0_swizzled[p:p + 4] = bytes((b, g, r, a))  # Xbox BGRA in memory

    tex1_raw = bytes(range(0x10, 0x18))  # 8 bytes for 4x4 DXT1
    tex2_raw = bytes((0xA0 + (i % 48)) for i in range(64 + 16 + 16))  # 8x8 -> 4x4 -> 2x2 DXT5

    # Vertex buffers (32 bytes each: 3f pos, 3f normal, 2f uv):
    # obj0: 6 vertices (used for two-strip draw batch with parity bridge st_flg==2)
    obj0_verts = [
        ((0.0, 0.0, 0.0), (0.0, 0.0, 1.0), (0.0, 0.0)),
        ((1.0, 0.0, 0.0), (0.0, 0.0, 1.0), (1.0, 0.0)),
        ((0.0, 1.0, 0.0), (0.0, 0.0, 1.0), (0.0, 1.0)),
        ((1.0, 1.0, 0.0), (0.0, 0.0, 1.0), (1.0, 1.0)),
        ((2.0, 0.0, 0.0), (0.0, 1.0, 0.0), (0.5, 0.0)),
        ((2.0, 1.0, 0.0), (0.0, 1.0, 0.0), (0.5, 1.0)),
    ]
    # obj1: 3 vertices (1 simple triangle strip)
    obj1_verts = [
        ((-1.0, 0.0, 0.5), (0.0, 1.0, 0.0), (0.25, 0.75)),
        ((-2.0, 0.0, 0.5), (0.0, 1.0, 0.0), (0.50, 0.75)),
        ((-1.5, 1.0, 0.5), (0.0, 1.0, 0.0), (0.375, 0.25)),
    ]
    if nan_vertex:
        obj1_verts[1] = ((float("nan"), 0.0, 0.5), (0.0, 1.0, 0.0), (0.5, 0.75))

    def pack_verts(vlist):
        buf = bytearray()
        for pos, nrm, uv in vlist:
            buf += struct.pack("<3f3f2f", *pos, *nrm, *uv)
        return bytes(buf)

    vb0_bytes = pack_verts(obj0_verts)
    vb1_bytes = pack_verts(obj1_verts)

    # Index buffers:
    # obj0 concatenated strip across 2 strip records in 1 batch:
    #   strip 0: start=0, st_tri=2 -> 4 indices [0, 1, 2, 3] (2 tris: (0,1,2), (2,1,3))
    #   bridge: 3 indices (because st_flg == 2! total_idx = 4 + (1 + 4 + 1) = 10): [3, 3, 4]
    #   strip 1: st_tri=1, st_flg=2 -> [4, 5, 0]? Wait: bridge adds 2+1=3 + (st_tri+2)=3 = 6 = st_tri+4+1!
    #   Indices: [0, 1, 2, 3,  3, 3, 4,  4, 5, 1] (length = 10)
    #   At k=0: (0,1,2)
    #   At k=1: (2,1,3)
    #   At k=2..5: degenerate because repeated 3 or 4
    #   At k=6 (even? wait k=6 is even!): [4, 5, 1] -> non-degenerate!
    obj0_indices = [0, 1, 2, 3, 3, 3, 4, 4, 5, 1]
    if oob_index:
        obj0_indices[1] = 99
    obj1_indices = [0, 1, 2]

    # Layout header region:
    # 0x00..0x14: XPR0 header (20B)
    # 0x14..0x3C: MDL\0 (20B) + 2*u32 obj_ptrs (8B) = 28B -> csz = 28? Wait: plus OBJ\0 blocks and IBs!
    # In DOA3, csz covers MDL\0 + obj_ptrs + all OBJ\0 + all IBs! Let's build MDL + OBJ0 + OBJ1 + IBs inside user chunk.
    # Start assembling user chunk at offset 0x14:
    n_obj = 2
    n_vbh = 2
    n_txh = 3

    def build_material(mat_flags, hide_flag, cull_flag, state_u32, shader_mode, colors, tex_slots, strips):
        nt = len(tex_slots)
        size = 0x6C + nt * 16 + 8 + len(strips) * 16
        assert size % 4 == 0
        m = bytearray(size)
        struct.pack_into("<IIHHI", m, 0, mat_flags, size // 4, hide_flag, cull_flag, state_u32)
        struct.pack_into("<4f", m, 0x10, 0.0, 0.0, 0.0, 1.0)  # bounding sphere
        struct.pack_into("<i", m, 0x20, shader_mode)
        struct.pack_into("<17f", m, 0x24, *colors)
        struct.pack_into("<I", m, 0x68, nt)
        for ti, (t_idx, t_stage, t_sel, t_pad) in enumerate(tex_slots):
            struct.pack_into("<4I", m, 0x6C + ti * 16, t_idx, t_stage, t_sel, t_pad)
        dp = 0x6C + nt * 16
        struct.pack_into("<2I", m, dp, len(strips), 0)
        for si, (b0, st_start, st_tri, st_flg) in enumerate(strips):
            struct.pack_into("<4I", m, dp + 8 + si * 16, b0, st_start, st_tri, st_flg)
        return bytes(m)

    mat0_colors = (
        0.8, 0.7, 0.6, 0.9,  # diffuse + opacity
        0.2, 0.2, 0.2, 1.0,  # ambient
        0.5, 0.5, 0.5, 1.0,  # specular
        0.1, 0.0, 0.0, 0.0,  # emissive
        32.0,                # power
    )
    mat1_colors = (
        1.0, 1.0, 1.0, 1.0,
        0.3, 0.3, 0.3, 1.0,
        0.0, 0.0, 0.0, 1.0,
        0.0, 0.0, 0.0, 0.0,
        10.0,
    )

    obj0_mat0 = build_material(
        0x80000000, 0, 2, 0, 4, mat0_colors,
        [(0, 0, 3, 0x400), (1, 1, 4, 0x1000400), (0x888, 0, 5, 0x400)],
        [(128, 0, 2, 0x901), (96, 4, 1, 2)],
    )
    obj1_mat0 = build_material(
        0x80000000, 1, 0, 1, 6, mat1_colors,
        [(2, 1, 1, 0x400)],
        [(96, 0, 1, 0)],
    )

    # Calculate exact file offsets starting at 0x14
    mdl_off = 0x14
    obj0_off = mdl_off + 20 + n_obj * 4
    # Align obj0 material list + 4B terminator
    obj0_size = 0x60 + len(obj0_mat0) + 4
    ib0_off = obj0_off + obj0_size
    ib0_bytes = struct.pack(f"<{len(obj0_indices)}H", *obj0_indices)
    if len(ib0_bytes) % 4:
        ib0_bytes += b"\x00\x00"

    obj1_off = ib0_off + len(ib0_bytes)
    obj1_size = 0x60 + len(obj1_mat0) + 4
    ib1_off = obj1_off + obj1_size
    ib1_bytes = struct.pack(f"<{len(obj1_indices)}H", *obj1_indices)
    if len(ib1_bytes) % 4:
        ib1_bytes += b"\x00\x00"

    res_table_off = ib1_off + len(ib1_bytes)
    csz = res_table_off - 0x14

    def pack_obj(nv, placeholder_vb, ni, ib_off, mat_bytes, wk_nonzero=False, extra_slot=False):
        buf = bytearray(0x60)
        buf[0:4] = b"OBJ\0"
        if wk_nonzero:
            struct.pack_into("<I", buf, 4, 1)
        struct.pack_into("<4I", buf, 0x10, nv, placeholder_vb, ni, ib_off)
        if extra_slot:
            struct.pack_into("<4I", buf, 0x20, 1, 0, 0, 0)
        struct.pack_into("<4f", buf, 0x50, 0.0, 0.5, 0.0, 1.5)
        return bytes(buf) + mat_bytes + b"\x00\x00\x00\x00"

    # Intentionally put non-zero exporter placeholder values in OBJ+0x14!
    obj0_bytes = pack_obj(len(obj0_verts), 0x12340, len(obj0_indices), ib0_off, obj0_mat0,
                          wk_nonzero=non_zero_weight_kind, extra_slot=slot1_active)
    obj1_bytes = pack_obj(len(obj1_verts), 0x56780, len(obj1_indices), ib1_off, obj1_mat0)

    # Resource table: 2 VBH (12B each) + 3 TXH (20B each) + 4B 0xFFFFFFFF + pad to 16B
    payload_rel_vb0 = 0
    payload_rel_vb1 = len(vb0_bytes)
    payload_rel_tx0 = payload_rel_vb1 + len(vb1_bytes)
    payload_rel_tx1 = payload_rel_tx0 + len(tex0_swizzled)
    payload_rel_tx2 = payload_rel_tx1 + len(tex1_raw)

    res_bytes = bytearray()
    # VBH 0, 1: cmn = 0x00800001
    res_bytes += struct.pack("<3I", 0x00800001, payload_rel_vb0, 0)
    res_bytes += struct.pack("<3I", 0x00800001, payload_rel_vb1, 0)
    # TXH 0 (fmt 0x06, 4x2 -> log2(4)=2, log2(2)=1, 1 mip): cmn=0x00040001
    fmt0 = (0x06 << 8) | (1 << 16) | (2 << 20) | (1 << 24)
    res_bytes += struct.pack("<5I", 0x00040001, payload_rel_tx0, 0, fmt0, 0)
    # TXH 1 (fmt 0x0C, 4x4 via size_word=(3 | (3<<12)), 1 mip)
    fmt1 = (0x0C << 8) | (1 << 16) | (2 << 20) | (2 << 24)
    sz1 = (4 - 1) | ((4 - 1) << 12)
    res_bytes += struct.pack("<5I", 0x00040001, payload_rel_tx1, 0, fmt1, sz1)
    # TXH 2 (fmt 0x0F, 8x8 -> log2=3, 3 mips)
    fmt2 = (0x0F << 8) | (3 << 16) | (3 << 20) | (3 << 24)
    res_bytes += struct.pack("<5I", 0x00040001, payload_rel_tx2, 0, fmt2, 0)
    res_bytes += struct.pack("<I", 0xFFFFFFFF)

    raw_hdr_end = res_table_off + len(res_bytes)
    header_size = (raw_hdr_end + 15) & ~15
    pad_hdr = b"\xAD" * (header_size - raw_hdr_end)

    payload_bytes = vb0_bytes + vb1_bytes + tex0_swizzled + tex1_raw + tex2_raw
    total_size = header_size + len(payload_bytes)

    out = bytearray()
    out += b"BAD0" if bad_magic else b"XPR0"
    out += struct.pack("<4I", total_size, header_size, 0x80000000, csz)
    out += struct.pack("<4s4I", b"MDL\0", n_vbh, n_txh, 0, n_obj)
    out += struct.pack("<2I", obj0_off, obj1_off)
    out += obj0_bytes + ib0_bytes
    out += obj1_bytes + ib1_bytes
    out += res_bytes + pad_hdr + payload_bytes
    assert len(out) == total_size
    if truncate_at is not None:
        out = out[:truncate_at]
    return bytes(out), {
        "header_size": header_size,
        "obj0_off": obj0_off,
        "obj1_off": obj1_off,
        "obj0_verts": obj0_verts,
        "obj1_verts": obj1_verts,
        "tex0_rgba": bytes(tex0_rgba_expected),
        "tex1_raw": tex1_raw,
        "tex2_raw": tex2_raw,
        "mat0_colors": mat0_colors,
        "mat1_colors": mat1_colors,
    }


def _next_key(k):
    t = (k * 5) & 0xFFFFFFFF
    mulhi = (t * 0x24924925) >> 32
    return ((((t - mulhi) & 0xFFFFFFFF) >> 1) + mulhi) >> 2


def _encode_cat_header(w0, setup_off, phys_off, morph_off, joint_off):
    k1 = 0 if setup_off == 0x14 and w0 == 1 else ((w0 >> 5) & 0xFFFFFFFF)
    if setup_off == 0x14 and w0 != 1:
        # Note: in real DOA3 files with w0 != 1, w1 != 0x14 because w1 = 0x14 ^ (w0 >> 5).
        k1 = (w0 >> 5) & 0xFFFFFFFF
    k2 = _next_key(k1)
    k3 = _next_key(k2)
    k4 = _next_key(k3)
    return struct.pack("<5I", w0, setup_off ^ k1, phys_off ^ k2, morph_off ^ k3, joint_off ^ k4)


def _build_synthetic_cat(*, w0=1, has_lnk=True, include_fe_repeat=True):
    """Build a synthetic DOA3 .cat with setup (op1/op3/op4/op17), physics (Tag0/Tag1/0xFE/250/251), apv, joints."""
    # Section 1: setup at 0x14
    # 0x14: flags = 0x100
    # 0x18: (1, op1_rel), (3, op3_rel), (4, op4_rel), (17,), (0,) -> 4 + 3*8 + 4 + 4 = 36 bytes -> end at 0x38
    setup_off = 0x14
    op1_rel = 0x24  # relative to setup_off -> file offset 0x38
    # op1 bytecode:
    #   0xFE (buf1 body 15B): 0..13, 0xE1 (0xFE skip marker at bone 14)
    #   0xFD (buf2 eyes 2B): 15, 16
    #   0xFB (buf6 twist 2B): 17, 18
    #   0xF8 (buf4 shadow 15B): 19, 20, 0xE0 (0xFF skip at slot 2)
    #   0xF9 (buf7 alt 15B): 21
    #   0xF7 (buf5 expr 4B): 22
    #   0xF6 (buf3 handR 4B): 23
    #   0xFF (quit)
    op1_bytes = bytes([
        0xFE, *range(14), 0xE1,
        0xFD, 15, 16,
        0xFB, 17, 18,
        0xF8, 19, 20, 0xE0,
        0xF9, 21,
        0xF7, 22,
        0xF6, 23,
        0xFF,
    ])
    while (len(op1_bytes)) % 4:
        op1_bytes += b"\x00"

    op3_rel = op1_rel + len(op1_bytes)
    rule_colors = (
        0.5, 0.4, 0.3, 1.0,
        0.1, 0.1, 0.1, 1.0,
        0.2, 0.2, 0.2, 1.0,
        0.0, 0.0, 0.0, 0.0,
        25.0,
    )
    op3_bytes = bytearray(0x4C + 4)
    struct.pack_into("<BBHHbB17f", op3_bytes, 0, 3, 0, 5, 2, 4, 0, *rule_colors)
    op3_bytes[0x4C] = 0xFF

    op4_rel = op3_rel + len(op3_bytes)
    op4_bytes = struct.pack("<I", 777)

    setup_blob = bytearray()
    setup_blob += struct.pack("<I", 0x100)
    setup_blob += struct.pack("<II", 1, op1_rel)
    setup_blob += struct.pack("<II", 3, op3_rel)
    setup_blob += struct.pack("<II", 4, op4_rel)
    setup_blob += struct.pack("<I", 17)
    setup_blob += struct.pack("<I", 0)
    assert len(setup_blob) == op1_rel
    setup_blob += op1_bytes + op3_bytes + op4_bytes

    # Section 2: physics directory
    phys_off = setup_off + len(setup_blob)
    # Directory entries:
    #   [0]: Tag 0 -> knock0_rel
    #   [1]: Tag 1 -> tag1_rel
    #   [2]: 0xFE -> -1 (dummy repeat slot) [if include_fe_repeat]
    #   [3]: 0xFE -> tag1b_rel (valid repeat of Tag 1!) [if include_fe_repeat]
    #   [4]: Tag 250 -> tag250_rel
    #   [5]: Tag 251 -> tag251_rel
    #   [6]: Tag 0xFF (end)
    n_dir = 7 if include_fe_repeat else 5
    dir_size = n_dir * 8
    knock0_rel = dir_size
    tag0_rec = bytearray(0x34)
    struct.pack_into("<4B3f3f3f", tag0_rec, 0, 1, 1, 0, 40,
                     0.1, 0.2, 0.3,  0.4, 0.5, 0.6,  -0.1, 0.0, 0.2)
    struct.pack_into("<3hH", tag0_rec, 0x2C, -32768, 120, -45, 20)

    tag1_rel = knock0_rel + len(tag0_rec)
    tag1_rec = b"\x01\x02\x00\x00" + b"\x00" * 12
    tag1b_rel = tag1_rel + len(tag1_rec)
    tag1b_rec = b"\x01\x03\x00\x00" + b"\x00" * 12
    tag250_rel = tag1b_rel + len(tag1b_rec)
    tag250_rec = struct.pack("<4HI", 0xFFFF, 1, 0, 0, 0)
    tag251_rel = tag250_rel + len(tag250_rec)
    tag251_rec = struct.pack("<2I", 5, 0)

    phys_blob = bytearray()
    phys_blob += struct.pack("<Ii", 0, knock0_rel)
    phys_blob += struct.pack("<Ii", 1, tag1_rel)
    if include_fe_repeat:
        phys_blob += struct.pack("<Ii", 0xFE, -1)
        phys_blob += struct.pack("<Ii", 0xFE, tag1b_rel)
    phys_blob += struct.pack("<Ii", 250, tag250_rel)
    phys_blob += struct.pack("<Ii", 251, tag251_rel)
    phys_blob += struct.pack("<Ii", 0xFF, 0)
    assert len(phys_blob) == dir_size
    phys_blob += tag0_rec + tag1_rec + tag1b_rec + tag250_rec + tag251_rec

    # Section 3: apv / morph
    morph_off = phys_off + len(phys_blob)
    if has_lnk:
        morph_blob = b"LNK\0" + b"0100" + struct.pack("<4I", 0x10, 0x20, 0, 0)
    else:
        # kor00 quirk: raw u32 count=7 followed by -1 entries, no LNK\0 magic
        morph_blob = struct.pack("<I7i", 7, *([-1] * 7))

    # Section 4: joints
    joint_off = morph_off + len(morph_blob)
    # 3 joint entries + 0 terminator -> 16 bytes pointer table
    j0_rel = 16
    j1_rel = j0_rel + 0x14
    j2_rel = j1_rel + 0x14
    joint_blob = bytearray()
    joint_blob += struct.pack("<4I", j0_rel, j1_rel, j2_rel, 0)
    # j0: flags=0, bone2=0x13 -> XOR 7 -> 0x14
    joint_blob += struct.pack("<2I4B2I", 0x60, 0x80, 15, 5, 0x13, 0, 0, 0)
    # j1: flags=0, bone2=0x14 -> XOR 7 -> 0x13
    joint_blob += struct.pack("<2I4B2I", 0x70, 0x90, 28, 11, 0x14, 0, 0, 0)
    # j2: flags=1, bone2=0x13 -> stays 0x13 (XOR 7 only when flags == 0!)
    joint_blob += struct.pack("<2I4B2I", 0xA0, 0xB0, 29, 1, 0x13, 1, 0, 0)
    joint_blob += b"\x00" * 0x80  # room for synthetic pattern/vertex sub-tables (up to rel 0xCC > 0xB0)

    hdr = _encode_cat_header(w0, setup_off, phys_off, morph_off, joint_off)
    raw = hdr + bytes(setup_blob) + bytes(phys_blob) + morph_blob + bytes(joint_blob)
    return raw, {
        "setup_off": setup_off,
        "phys_off": phys_off,
        "morph_off": morph_off,
        "joint_off": joint_off,
        "knock_off": phys_off + knock0_rel,
        "rule_colors": rule_colors,
    }


def _build_synthetic_xbe(paths, *, table_va=0x3001E0, bad_magic=False, bad_ptr=False,
                         unterminated=False, truncate_at=None):
    """Build a synthetic Xbox XBEH image mapping VAs across .rdata and .data sections."""
    base = 0x10000
    sec_cnt = 2
    sec_tbl_off = 0x200
    sec_names_off = sec_tbl_off + 56 * sec_cnt

    # Section 0 (.rdata): VA 0x300000, raw 0x1000 -> holds pointer table at table_va
    # Section 1 (.data):  VA 0x400000, raw 0x2000 -> holds ASCII NUL-terminated path strings
    s0_va, s0_off = 0x300000, 0x1000
    s1_va, s1_off = 0x400000, 0x2000

    str_blob = bytearray()
    str_vas = []
    for p in paths:
        str_vas.append(s1_va + len(str_blob))
        str_blob += p.encode("ascii")
        if not unterminated:
            str_blob += b"\x00"
    if bad_ptr and str_vas:
        str_vas[-1] = 0xDEAD0000

    ptr_rel = table_va - s0_va
    s0_size = max(0x400, ptr_rel + 4 * len(paths))
    s1_size = len(str_blob) if unterminated else max(0x200, len(str_blob))

    total_len = s1_off + s1_size
    buf = bytearray(total_len)
    buf[0:4] = b"BADX" if bad_magic else b"XBEH"
    struct.pack_into("<I", buf, 0x104, base)
    struct.pack_into("<II", buf, 0x11C, sec_cnt, base + sec_tbl_off)

    for idx, (nm, va, roff, rsz) in enumerate((
        (b".rdata\0", s0_va, s0_off, s0_size),
        (b".data\0", s1_va, s1_off, s1_size),
    )):
        nm_off = sec_names_off + idx * 16
        buf[nm_off:nm_off + len(nm)] = nm
        struct.pack_into("<6I", buf, sec_tbl_off + idx * 56, 0, va, rsz, roff, rsz, base + nm_off)

    for idx, ptr in enumerate(str_vas):
        struct.pack_into("<I", buf, s0_off + ptr_rel + idx * 4, ptr)
    buf[s1_off:s1_off + len(str_blob)] = str_blob

    if truncate_at is not None:
        buf = buf[:truncate_at]
    return bytes(buf)


class Doa3FormatsTests(unittest.TestCase):
    def test_doa3_xpr_parses_single_stream_obj_and_faces(self):
        raw, meta = _build_synthetic_xpr()
        xpr = doa3_formats.Doa3Xpr(raw)

        self.assertEqual(xpr.payload, meta["header_size"])
        self.assertEqual(xpr.mdl, 0x14)
        self.assertEqual(xpr.base, 0)
        self.assertEqual(len(xpr.vertex_headers), 2)
        self.assertEqual(len(xpr.texture_headers), 3)
        self.assertEqual(len(xpr.objects), 2)
        self.assertEqual(len(xpr.textures), 3)

        # Object 0: single stream 0, 6 rigid 32B vertices, multi-strip batch with st_flg==2 bridge
        obj0 = xpr.objects[0]
        self.assertEqual(obj0.offset, meta["obj0_off"])
        self.assertEqual(obj0.weight_kind, 0)
        self.assertEqual(len(obj0.streams), 1)
        s0 = obj0.streams[0]
        self.assertEqual(s0.slot, 0)
        self.assertEqual(s0.count, 6)
        self.assertEqual(s0.stride, 32)
        self.assertEqual(s0.vertex_offset, meta["header_size"])

        verts0 = xpr.vertices(s0)
        self.assertEqual(len(verts0), 6)
        for got, exp in zip(verts0, meta["obj0_verts"]):
            for gvec, evec in zip(got, exp):
                for gv, ev in zip(gvec, evec):
                    self.assertAlmostEqual(gv, ev, places=6)

        faces0, f_mats0 = xpr.faces(obj0, s0)
        # Strip indices [0,1,2,3, 3,3,4, 4,5,1] (len=10 -> k in 0..7):
        #   k=0 (even): (0,1,2); k=1 (odd): (2,1,3); k=2..6: degenerate; k=7 (odd): (5,4,1)
        self.assertEqual(faces0, [(0, 1, 2), (2, 1, 3), (5, 4, 1)])
        self.assertEqual(f_mats0, [0, 0, 0])

        mat0 = obj0.materials[0]
        self.assertEqual(mat0.hide_flag, 0)
        self.assertEqual(mat0.shader_mode, 4)
        self.assertEqual(mat0.textures, [0, 1, 0x888])
        self.assertEqual(mat0.selectors, [3, 4, 5])
        for gv, ev in zip(mat0.colors, meta["mat0_colors"]):
            self.assertAlmostEqual(gv, ev, places=6)

        # Object 1: hidden material (hide_flag=1), shader_mode=6, 1 triangle
        obj1 = xpr.objects[1]
        self.assertEqual(obj1.materials[0].hide_flag, 1)
        self.assertEqual(obj1.materials[0].shader_mode, 6)
        faces1, f_mats1 = xpr.faces(obj1, obj1.streams[0])
        self.assertEqual(faces1, [(0, 1, 2)])
        self.assertEqual(f_mats1, [0])

        # Textures: 0x06 (unswizzled 4x2), 0x0C (DXT1 4x4), 0x0F (DXT5 8x8 3 mips)
        t0, t1, t2 = xpr.textures
        self.assertEqual((t0.format, t0.width, t0.height, t0.mipmaps), (0x06, 4, 2, 1))
        self.assertEqual((t1.format, t1.width, t1.height, t1.mipmaps), (0x0C, 4, 4, 1))
        self.assertEqual((t2.format, t2.width, t2.height, t2.mipmaps), (0x0F, 8, 8, 3))

        # Test pure-Python DDS builder explicitly (without tools.doa2u_resources on sys.path)
        with mock.patch.dict(sys.modules, {"tools.doa2u_resources": None, "tools.doa2u_resources.textures": None}):
            dds0 = xpr.texture_dds(t0)
            dds1 = xpr.texture_dds(t1)
            dds2 = xpr.texture_dds(t2)

        self.assertEqual(dds0[:4], b"DDS ")
        self.assertEqual(len(dds0), 128 + 4 * 2 * 4)
        self.assertEqual(dds0[128:], meta["tex0_rgba"])

        self.assertEqual(dds1[:4], b"DDS ")
        self.assertEqual(dds1[84:88], b"DXT1")
        self.assertEqual(dds1[128:], meta["tex1_raw"])

        self.assertEqual(dds2[:4], b"DDS ")
        self.assertEqual(dds2[84:88], b"DXT5")
        self.assertEqual(struct.unpack_from("<I", dds2, 28)[0], 3)
        self.assertEqual(dds2[128:], meta["tex2_raw"])

        # Reject invalid/corrupt XPR inputs
        for label, bad_raw in (
            ("bad_magic", _build_synthetic_xpr(bad_magic=True)[0]),
            ("weight_kind", _build_synthetic_xpr(non_zero_weight_kind=True)[0]),
            ("slot1_active", _build_synthetic_xpr(slot1_active=True)[0]),
            ("oob_index", _build_synthetic_xpr(oob_index=True)[0]),
            ("truncated", _build_synthetic_xpr(truncate_at=64)[0]),
        ):
            with self.subTest(bad_xpr=label):
                with self.assertRaises(ValueError):
                    doa3_formats.Doa3Xpr(bad_raw)

        nan_xpr = doa3_formats.Doa3Xpr(_build_synthetic_xpr(nan_vertex=True)[0])
        with self.assertRaises(ValueError):
            nan_xpr.vertices(nan_xpr.objects[1].streams[0])

    def test_doa3_cat_parses_version_1_header_setup_physics_joints(self):
        raw, meta = _build_synthetic_cat(w0=1, has_lnk=True, include_fe_repeat=True)
        cat = doa3_formats.Doa3Cat(raw)

        self.assertEqual(cat.data, raw)
        self.assertEqual(cat.setup, meta["setup_off"])
        self.assertEqual(cat.physics, meta["phys_off"])
        self.assertEqual(cat.apv, meta["morph_off"])
        self.assertEqual(cat.joint, meta["joint_off"])
        self.assertTrue(cat.has_lnk)

        # Commands: op 1, op 3, op 4, op 17
        self.assertEqual([c["opcode"] for c in cat.commands], [1, 3, 4, 17])

        # Normalized banks: opcode 1 holds body (0..13), eyes (17, 21), twist (24, 25); opcode 9 holds shadows
        ord_bank = next(b for b in cat.banks if b["opcode"] == 1)
        shd_bank = next(b for b in cat.banks if b["opcode"] == 9)
        ord_map = {row["selector"]: row["object"] for row in ord_bank["pairs"]}
        shd_map = {row["selector"]: row["object"] for row in shd_bank["pairs"]}
        for bone in range(14):
            self.assertEqual(ord_map[bone], bone)
        self.assertNotIn(14, ord_map)  # 0xE1 -> 0xFE skipped
        self.assertEqual(ord_map[17], 15)
        self.assertEqual(ord_map[21], 16)
        self.assertEqual(ord_map[24], 17)
        self.assertEqual(ord_map[25], 18)
        self.assertEqual(shd_map, {0: 21})  # op1 buffer 7 (low-poly 3D proxy), not buffer 4 (stencil prism)

        # Setup op 3 material override rule
        self.assertEqual(len(cat.material_rules), 1)
        rule = cat.material_rules[0]
        self.assertEqual((rule["mode"], rule["object"], rule["material"], rule["shader_mode"]), (3, 5, 2, 4))
        for gv, ev in zip(rule["colors"], meta["rule_colors"]):
            self.assertAlmostEqual(gv, ev, places=6)

        # Physics directory: Tag 0, Tag 1, 0xFE (-1 skipped, alternate kept as tag 254), 250, 251, stopped at 0xFF
        self.assertEqual([e["tag"] for e in cat.directory], [0, 1, 0xFE, 250, 251])
        self.assertTrue(cat.directory[2]["is_repeat"])
        self.assertEqual(cat.directory[2]["raw_tag"], 0xFE)

        # Tag-0 0x34-byte knock-off record
        self.assertEqual(len(cat.knockoffs), 1)
        ko = cat.knockoffs[0]
        self.assertEqual((ko.mode, ko.bone, ko.b2, ko.b3, ko.obj_idx), (1, 1, 0, 40, 20))
        self.assertEqual(ko.rot, (-32768, 120, -45))
        self.assertAlmostEqual(ko.v0[0], 0.1, places=6)
        self.assertAlmostEqual(ko.v1[1], 0.5, places=6)
        self.assertAlmostEqual(ko.v2[2], 0.2, places=6)

        # Joints: 0x13 <-> 0x14 XOR 7 when flags == 0, untouched when flags != 0
        self.assertEqual(len(cat.joints), 3)
        self.assertEqual((cat.joints[0]["object"], cat.joints[0]["bone1"], cat.joints[0]["bone2"], cat.joints[0]["flags"]),
                         (15, 5, 0x14, 0))
        self.assertEqual((cat.joints[1]["object"], cat.joints[1]["bone1"], cat.joints[1]["bone2"], cat.joints[1]["flags"]),
                         (28, 11, 0x13, 0))
        self.assertEqual((cat.joints[2]["object"], cat.joints[2]["bone1"], cat.joints[2]["bone2"], cat.joints[2]["flags"]),
                         (29, 1, 0x13, 1))

    def test_doa3_formats_decodes_all_header_variants(self):
        # 1. w0 == 1 unencrypted variant (char_id check always passes because id_val == 0)
        raw_v1, meta_v1 = _build_synthetic_cat(w0=1, has_lnk=True)
        w0, s_off, p_off, m_off, j_off = doa3_formats.decode_doa3_cat_header(raw_v1, char_id=5)
        self.assertEqual((w0, s_off, p_off, m_off, j_off),
                         (1, meta_v1["setup_off"], meta_v1["phys_off"], meta_v1["morph_off"], meta_v1["joint_off"]))

        # 2. PRNG-encoded w0 != 1 (bas02 style: w0 = 0x3bcfa1 -> id_val = 0x3bcfa = 244986, 244986 % 37 == 9)
        w0_enc = 0x3BCFA1
        self.assertEqual(((w0_enc >> 4) & 0xFFFFFF) % 0x25, 9)
        raw_enc, meta_enc = _build_synthetic_cat(w0=w0_enc, has_lnk=True)
        # Verify the first 20 bytes really are PRNG-scrambled (w1 != 0x14)
        self.assertNotEqual(struct.unpack_from("<I", raw_enc, 4)[0], 0x14)

        dec = doa3_formats.decode_doa3_cat_header(raw_enc, char_id=9)
        self.assertEqual(dec, (w0_enc, meta_enc["setup_off"], meta_enc["phys_off"], meta_enc["morph_off"], meta_enc["joint_off"]))

        # normalize_doa3_cat_bytes writes (1, setup, phys, morph, joint) and is idempotent
        norm = doa3_formats.normalize_doa3_cat_bytes(raw_enc, char_id=9)
        self.assertEqual(norm[:20], raw_v1[:20])
        self.assertEqual(norm[20:], raw_enc[20:])
        self.assertEqual(doa3_formats.normalize_doa3_cat_bytes(norm), norm)

        cat_enc = doa3_formats.Doa3Cat(raw_enc, char_id=9)
        self.assertEqual(cat_enc.setup, meta_enc["setup_off"])
        self.assertEqual(cat_enc.physics, meta_enc["phys_off"])
        self.assertEqual(len(cat_enc.knockoffs), 1)
        self.assertEqual(len(cat_enc.joints), 3)

        # Wrong char_id rejected
        with self.assertRaises(ValueError):
            doa3_formats.decode_doa3_cat_header(raw_enc, char_id=5)
        with self.assertRaises(ValueError):
            doa3_formats.Doa3Cat(raw_enc, char_id=5)

        # 3. Non-LNK\0 w3 quirk (kor00 style) accepted gracefully with has_lnk == False
        raw_kor, meta_kor = _build_synthetic_cat(w0=1, has_lnk=False)
        cat_kor = doa3_formats.Doa3Cat(raw_kor, char_id=14)
        self.assertFalse(cat_kor.has_lnk)
        self.assertEqual(cat_kor.apv, meta_kor["morph_off"])
        self.assertEqual(len(cat_kor.joints), 3)

        # 4. Corrupt / truncated / out-of-range buffers raise ValueError
        bad_oob = bytearray(raw_v1)
        struct.pack_into("<I", bad_oob, 8, len(raw_v1) + 0x100)
        bad_pre_hdr = bytearray(raw_v1)
        struct.pack_into("<I", bad_pre_hdr, 12, 8)  # non-zero offset inside 20B header
        for label, bad_buf in (
            ("empty", b""),
            ("too_short_16b_stub", b"\x77" * 16),
            ("len_19", b"\x01" * 19),
            ("all_zero_32b", b"\x00" * 32),
            ("oob_offset", bytes(bad_oob)),
            ("inside_header_offset", bytes(bad_pre_hdr)),
        ):
            with self.subTest(bad_cat=label):
                with self.assertRaises(ValueError):
                    doa3_formats.decode_doa3_cat_header(bad_buf)

    def test_read_xbe_path_table_synthetic(self):
        sample_paths = [
            r"D:\bin\comon.mot",
            r"D:\dat\char\kas00\kas00.xpr",
            r"D:\dat\char\kor00\kor00.cat",
        ]
        xbe = _build_synthetic_xbe(sample_paths, table_va=0x3001E0)
        got = doa3_formats.read_xbe_path_table(xbe, table_va=0x3001E0, count=len(sample_paths))
        self.assertEqual(got, sample_paths)

        for label, bad_xbe in (
            ("bad_magic", _build_synthetic_xbe(sample_paths, bad_magic=True)),
            ("unmapped_ptr", _build_synthetic_xbe(sample_paths, bad_ptr=True)),
            ("unterminated", _build_synthetic_xbe(sample_paths, unterminated=True)),
            ("truncated", _build_synthetic_xbe(sample_paths, truncate_at=0x100)),
        ):
            with self.subTest(bad_xbe=label):
                with self.assertRaises(ValueError):
                    doa3_formats.read_xbe_path_table(bad_xbe, table_va=0x3001E0, count=len(sample_paths))


if __name__ == "__main__":
    unittest.main()
