#!/usr/bin/env python3
"""Makes alpha152_dimensions.bin from your own decrypted copy of Dead or Alive Dimensions.

Converts Alpha-152's Dead or Alive Dimensions moveset (/bin/alpha.bin) and animations
(/bin/alpha.mot, slots < 1000) wholesale into a relocatable DOA4 big-endian bundle
(magic A152DIM2). Put alpha152_dimensions.bin beside dead_or_alive_4.exe. The image
is only read. The output is game data: never commit it or share it.

    python tools/alpha152_dimensions.py doad.cci alpha152_dimensions.bin
"""
import argparse
import os
import struct
import sys

MAGIC = b"A152DIM2"
CHANNELS = 44
NONE = 0xFFFFFFFF
LOCAL_ANIM_LIMIT = 1000
DOA4_BASE_MOVES = 842
DOAD_EXPECTED_MOVES = 878

# 16 of 20 reaction slots in DOAD attack rows that correspond to DOA4's 16 slots.
REACTION_SLOTS = (0, 1, 2, 3, 4, 7, 8, 9, 10, 11, 14, 15, 16, 17, 18, 19)

# Exact DOA4 move script opcode lengths in 16-bit words (verified 0/12,790 errors across all 24 DOA4 fighters).
SCRIPT_OP_WORDS = {i: 1 for i in range(160)}
SCRIPT_OP_WORDS.update({
    0x00: 3, 0x01: 2, 0x02: 2, 0x03: 2, 0x08: 2, 0x0a: 2, 0x0c: 2, 0x0d: 3,
    0x11: 2, 0x12: 2, 0x14: 2, 0x15: 2, 0x1f: 2, 0x20: 2, 0x21: 2, 0x22: 2,
    0x24: 2, 0x25: 2, 0x26: 2, 0x27: 2, 0x28: 2, 0x29: 2, 0x2a: 2, 0x2d: 2,
    0x2e: 3, 0x31: 2, 0x32: 2, 0x35: 2, 0x36: 2, 0x37: 2, 0x38: 2, 0x3b: 2,
    0x3c: 2, 0x3d: 2, 0x3e: 2, 0x3f: 2, 0x41: 3, 0x42: 2, 0x45: 3, 0x46: 2,
    0x47: 2, 0x49: 2, 0x4a: 2, 0x4b: 2, 0x4c: 4, 0x4d: 3, 0x51: 2, 0x52: 2,
    0x53: 3, 0x55: 2, 0x56: 2, 0x57: 2, 0x58: 2, 0x59: 2, 0x5a: 2, 0x5b: 2,
    0x5e: 2, 0x62: 2, 0x63: 2, 0x64: 2, 0x65: 3, 0x67: 2, 0x68: 2, 0x6a: 3,
    0x6b: 2, 0x74: 3, 0x75: 4, 0x79: 2, 0x7a: 2, 0x7b: 2, 0x7d: 2, 0x85: 3,
    0x86: 3, 0x87: 4, 0x89: 3, 0x8a: 3, 0x8b: 3, 0x8c: 3, 0x8d: 3, 0x8f: 4,
    0x90: 2, 0x91: 2, 0x95: 2, 0x96: 3, 0x97: 2, 0x9a: 2, 0x9b: 4, 0x9c: 2,
    0x9e: 3, 0x9f: 2,
})
SCRIPT_HIGH_WORDS = {
    0x6800: 2, 0x6801: 2, 0x6802: 1, 0x6803: 1, 0x6804: 3, 0x6805: 3,
    0x6900: 2, 0x6901: 1, 0x6902: 1, 0x6903: 1,
}

# Verified DOAD -> DOA4 SFX ID maps for move script opcodes 0x03, 0x22 (hit SFX), 0x2d (guard SFX).
SFX_MAP_03 = {
    0x1005: 0x1007, 0x1009: 0x1008, 0x100b: 0x100a, 0x100e: 0x1015,
    0x100f: 0x1016, 0x1010: 0x100d, 0x1011: 0x100c, 0x1012: 0x100d,
    0x1013: 0x1010, 0x1014: 0x1011, 0x1015: 0x1017, 0x1016: 0x1018,
    0x1017: 0x1019, 0x1018: 0x101e, 0x101a: 0x1020, 0x101b: 0x102d,
    0x101c: 0x1015, 0x101d: 0x1019, 0x101e: 0x101a, 0x101f: 0x101b,
    0x1020: 0x101c, 0x1024: 0x1027, 0x1025: 0x1028, 0x1026: 0x1024,
    0x1027: 0x1025, 0x1028: 0x1026, 0x102a: 0x102b, 0x102b: 0x1031,
    0x1037: 0x1034, 0x105a: 0x0004, 0x1061: 0x0010, 0x1065: 0x0034,
    0x106b: 0x0038, 0x106e: 0x003a, 0x1076: 0x0062, 0x1078: 0x0064,
    0x107b: 0x00a6, 0x107c: 0x00ad, 0x107e: 0x00b8, 0x107f: 0x0032,
    0x1082: 0x1018, 0x1084: 0x105f, 0x1088: 0x1028, 0x108f: 0x1014,
    0x1092: 0x1028, 0x1093: 0x1038, 0x1094: 0x1058, 0x5003: 0x500c,
    0x5005: 0x5004,
}
SFX_MAP_22 = {0x107b: 0x00ac, 0x107c: 0x00ad}
SFX_MAP_2D = {0x107b: 0x00a6}

# Exact backward command program arg byte counts (verified 0 errors, 0 overlaps across all DOA4 + DOAD Alpha programs).
CMD_ARGS = {
    0x00: 1, 0x01: 1, 0x02: 2, 0x03: 2, 0x04: 2, 0x05: 2, 0x06: 1, 0x07: 2,
    0x08: 2, 0x09: 1, 0x0a: 1, 0x0b: 1, 0x0c: 1, 0x0d: 2, 0x0e: 1, 0x0f: 1,
    0x10: 2, 0x11: 2, 0x12: 2, 0x13: 2, 0x14: 2, 0x15: 2, 0x16: 0, 0x17: 0,
    0x18: 0, 0x19: 0, 0x1a: 0, 0x1b: 0, 0x1c: 0, 0x1d: 0, 0x1e: 2, 0x1f: 0,
    0x20: 0, 0x21: 0, 0x22: 2, 0x23: 0, 0x24: 0, 0x25: 0,
}
CMD_MOVE_OPS = (0x12, 0x13, 0x14, 0x22)

# Default Xbox 360 hit-spark/SFX tail (+0x34..+0x3F) for new attack rows (rows 0..200 inherit DOA4's live tails at runtime).
DEFAULT_HEAVY_ATK_TAIL = bytes.fromhex("000003e803eb000203ee0000")


def fail(text):
    sys.exit("error: " + text)


def read_at(f, offset, size):
    f.seek(offset)
    data = f.read(size)
    if len(data) != size:
        fail("the file ends too early (offset %#x)" % offset)
    return data


def find_in_romfs(f, wanted):
    """Offset and size of a file (a path such as /bin/alpha.mot) in the RomFS of an NCSD image's first partition."""
    def u32(data, at):
        return struct.unpack_from("<I", data, at)[0]

    head = read_at(f, 0, 0x200)
    if head[0x100:0x104] != b"NCSD":
        fail("not an NCSD (.cci/.3ds) image")
    unit = 0x200 << head[0x18E]
    ncch = u32(head, 0x120) * unit
    part = read_at(f, ncch, 0x200)
    if part[0x100:0x104] != b"NCCH":
        fail("the first partition is not an NCCH")
    if not part[0x18F] & 4:
        fail("the image is encrypted; a decrypted one is needed")
    romfs = ncch + u32(part, 0x1B0) * unit
    ivfc = read_at(f, romfs, 0x60)
    if ivfc[:4] != b"IVFC":
        fail("no readable RomFS")
    block = 1 << u32(ivfc, 0x4C)
    level3 = romfs + (0x60 + u32(ivfc, 8) + block - 1) // block * block
    h = struct.unpack("<10I", read_at(f, level3, 40))
    dirs, files = read_at(f, level3 + h[3], h[4]), read_at(f, level3 + h[7], h[8])
    parts = wanted.strip("/").split("/")
    at = 0
    for name in parts[:-1]:
        child = struct.unpack_from("<6I", dirs, at)[2]
        while child != NONE:
            _, sibling, _, _, _, length = struct.unpack_from("<6I", dirs, child)
            if dirs[child + 24:child + 24 + length].decode("utf-16-le") == name:
                break
            child = sibling
        if child == NONE:
            fail("no folder %s in the RomFS" % name)
        at = child
    entry = struct.unpack_from("<6I", dirs, at)[3]
    while entry != NONE:
        _, sibling, offset, size, _, length = struct.unpack_from("<IIQQII", files, entry)
        if files[entry + 32:entry + 32 + length].decode("utf-16-le") == parts[-1]:
            return level3 + h[9] + offset, size
        entry = sibling
    fail("no file %s in the RomFS" % wanted)


def build_move_map():
    """Bijection DOAD move id (0..877) -> DOA4-aligned move id (0..878).

    Every DOAD move with a DOA4 counterpart stays at its exact DOA4 move id (0..841),
    preserving all engine-hardcoded IDs (0..284), AI combo IDs, and multi-hit 0x48 chains.
    Every brand-new DOAD move is placed sequentially at 842..878 (keeping thrower/thrown
    pairs adjacent so sub_82504418 finds the throw row).
    """
    m = {}
    nxt_new = DOA4_BASE_MOVES

    def map_range(d_start, d_end, delta):
        for d in range(d_start, d_end + 1):
            m[d] = d + delta

    def alloc_new(d_start, d_end):
        nonlocal nxt_new
        for d in range(d_start, d_end + 1):
            m[d] = nxt_new
            nxt_new += 1

    map_range(0, 216, 0)
    alloc_new(217, 217)       # 842: new grab anim 765
    map_range(218, 220, -1)
    alloc_new(221, 221)       # 843: new grab anim 765
    map_range(222, 224, -2)
    alloc_new(225, 225)       # 844: new grab anim 765
    map_range(226, 227, -3)
    alloc_new(228, 228)       # 845: new grab anim 240
    map_range(229, 288, -4)
    alloc_new(289, 304)       # 846..861: DOAD tag/system moves (300/301 stay adjacent)
    map_range(305, 506, -20)  # -> 285..486 (487 was removed in DOAD; left as idle stub)
    map_range(507, 555, -19)  # -> 488..536
    alloc_new(556, 556)       # 862: 6KKKK finisher
    map_range(557, 595, -20)  # -> 537..575
    alloc_new(596, 598)       # 863..865: kick chain enders
    map_range(599, 631, -23)  # -> 576..608
    alloc_new(632, 637)       # 866..871: D.I.V.E. (632..635) + W.A.R.P. F-drop (636..637)
    map_range(638, 652, -29)  # -> 609..623
    alloc_new(653, 653)       # 872: C.L.A.S.H. crouching grab (row 17)
    map_range(654, 745, -30)  # -> 624..715
    alloc_new(746, 751)       # 873..878: B.R.E.A.K. (746/747, 748/749) + C.L.A.S.H. (750/751)
    map_range(752, 877, -36)  # -> 716..841

    assert len(m) == DOAD_EXPECTED_MOVES
    assert len(set(m.values())) == DOAD_EXPECTED_MOVES
    assert nxt_new == 879
    return m, nxt_new


def remap_move_id(mid, move_map):
    if mid in (0xFFFF, 0xFFFE, 0xFFFC, 0x3FFF):
        return mid
    if mid & 0x8000:
        base = mid & 0x7FFF
        if base in move_map:
            return 0x8000 | move_map[base]
        return mid
    if 0x4000 <= mid < 0x8000:
        return map_reaction(mid)
    if mid in move_map:
        return move_map[mid]
    return mid


def map_reaction(rid):
    if rid == 0xFFFF or rid < 0x4000:
        return rid
    if rid == 0x40F6:
        return 0x4044  # DOAD new knockdown anim 0x23a5 (replaces 0x4044 across DOAD)
    if rid == 0x4100:
        return 0x4009  # DOAD new crouching hit anim 0x23ac (replaces 0x4009)
    if rid < 0x40F0:
        return rid
    if 0x42E4 <= rid <= 0x434F:
        return rid - 114
    if 0x4350 <= rid <= 0x44FF:
        return rid - 116
    if 0x4500 <= rid <= 0x45FF:
        return rid - 151
    fail("unexpected DOAD reaction id %#06x" % rid)


def convert_script(words):
    """Parse DOAD move script, strip 3DS-only opcodes (0x00a0, 0x00a1, 0x00a3, 0x00a7),
    and map DOAD SFX IDs (opcodes 0x0003, 0x0022, 0x002d) to DOA4."""
    out = []
    pos = 0
    while pos < len(words):
        op = words[pos]
        if op == 0xFFFF:
            out.append(0xFFFF)
            return out
        elif op < 160:
            w = SCRIPT_OP_WORDS[op]
            args = list(words[pos + 1:pos + w])
            if op == 0x03 and args:
                args[0] = SFX_MAP_03.get(args[0], args[0])
            elif op == 0x22 and args:
                args[0] = SFX_MAP_22.get(args[0], args[0])
            elif op == 0x2D and args:
                args[0] = SFX_MAP_2D.get(args[0], args[0])
            out.append(op)
            out.extend(args)
            pos += w
        elif op in SCRIPT_HIGH_WORDS:
            w = SCRIPT_HIGH_WORDS[op]
            out.extend(words[pos:pos + w])
            pos += w
        elif op in (0x00A3, 0x00A7):
            pos += 1
        elif op == 0x00A0:
            cnt = words[pos + 1] & 0xFF
            pos += 2 * cnt + 5
        elif op == 0x00A1:
            cnt = words[pos + 1] & 0xFF
            pos += 2 * cnt + 1
        else:
            fail("unknown DOAD script opcode %#06x" % op)
    fail("DOAD move script missing 0xFFFF terminator")


def parse_and_remap_command_program(data, end_off, move_map):
    """Parse a DOAD command program backwards from `end_off` to its 0x22 terminator,
    remapping move IDs in opcodes 0x12, 0x13, 0x14, 0x22. Returns converted bytes."""
    pos = end_off
    edits = []
    start = None
    while pos >= 0:
        op = data[pos]
        if op == 0x22:
            if pos < 2:
                fail("truncated command program at %#x" % end_off)
            mid = struct.unpack_from("<H", data, pos - 2)[0]
            edits.append((pos - 2, remap_move_id(mid, move_map)))
            start = pos - 2
            break
        elif op in CMD_ARGS:
            n = CMD_ARGS[op]
            if pos < n:
                fail("truncated command program op %#x at %#x" % (op, end_off))
            if op in CMD_MOVE_OPS:
                mid = struct.unpack_from("<H", data, pos - 2)[0]
                edits.append((pos - 2, remap_move_id(mid, move_map)))
            pos -= 1 + n
        else:
            fail("unknown command program op %#x at %#x (prog %#x)" % (op, pos, end_off))
    if start is None:
        fail("command program %#x has no 0x22 terminator" % end_off)
    buf = bytearray(data[start:end_off + 1])
    for abs_off, new_mid in edits:
        struct.pack_into("<H", buf, abs_off - start, new_mid)
    return bytes(buf)


def convert_pack(dd):
    """Convert DOAD /bin/alpha.bin wholesale into a relocatable DOA4 big-endian fighter pack."""
    if len(dd) < 132:
        fail("alpha.bin is too small")
    hd = struct.unpack_from("<33I", dd, 0)
    if hd[0] != 0x88:
        fail("unexpected alpha.bin header")
    n_moves_d = (hd[2] - hd[0]) // 10
    if n_moves_d != DOAD_EXPECTED_MOVES:
        fail("expected %d moves in DOAD alpha.bin, got %d" % (DOAD_EXPECTED_MOVES, n_moves_d))

    move_map, n_moves_out = build_move_map()

    out = bytearray(0x88)  # 33-entry header + 4-byte pad (matches DOA4 hdr[0] == 0x88)
    hdr = [0] * 33

    def align4():
        while len(out) % 4 != 0:
            out.append(0)

    # ------------------------------------------------------------------
    # hdr[0]: Moves table (n_moves_out x 10 bytes)
    # ------------------------------------------------------------------
    align4()
    hdr[0] = len(out)
    moves_out = [None] * n_moves_out
    timings_out = [None] * n_moves_out
    for d_id in range(n_moves_d):
        anim, nxt, mtype, row, b6, b7, b8, b9 = struct.unpack_from("<HHBB4B", dd, hd[0] + d_id * 10)
        tim = struct.unpack_from("<8H", dd, hd[20] + d_id * 16)
        o_id = move_map[d_id]
        moves_out[o_id] = (anim, remap_move_id(nxt, move_map), mtype, row, b6, b7, b8, b9)
        timings_out[o_id] = tim
    # Slot 487 (removed in DOAD): harmless idle stub so 488..841 stay aligned.
    assert moves_out[487] is None
    moves_out[487] = moves_out[0]
    timings_out[487] = timings_out[0]
    for m in moves_out:
        out += struct.pack(">HHBB4B", *m)
    align4()

    # ------------------------------------------------------------------
    # hdr[2]: Attack rows (203 x 64 bytes)
    # ------------------------------------------------------------------
    n_atks = (hd[3] - hd[2]) // 64
    hdr[2] = len(out)
    for i in range(n_atks):
        off = hd[2] + i * 64
        r20 = struct.unpack_from("<20H", dd, off)
        r16 = [map_reaction(r20[k]) for k in REACTION_SLOTS]
        hold, height, u23, hnext, u26, gadv, hadv, u29, u2a, dmg, push, f30 = struct.unpack_from(
            "<HBBHBbbBBBff", dd, off + 0x28
        )
        hnext = remap_move_id(hnext, move_map)
        out += struct.pack(">16H", *r16)
        out += struct.pack(">HBBHBbbBBBff", hold, height, u23, hnext, u26, gadv, hadv, u29, u2a, dmg, push, f30)
        out += DEFAULT_HEAVY_ATK_TAIL
    align4()

    # ------------------------------------------------------------------
    # hdr[3]: Hold rows (11 x 24 bytes)
    # ------------------------------------------------------------------
    hdr[3] = len(out)
    for i in range(11):
        row = list(struct.unpack_from("<12H", dd, hd[3] + i * 24))
        row = [remap_move_id(x, move_map) for x in row]
        # Keep DOA4's 4-point hold rule on hold[6] (4F = Mid Punch only; 6F hold[7] catches Mid Kick).
        if i == 6:
            row[3] = 0xFFFF
            row[9] = 0xFFFF
        out += struct.pack(">12H", *row)
    align4()

    # ------------------------------------------------------------------
    # hdr[32]: Grab rows (18 x 38 bytes)
    # ------------------------------------------------------------------
    n_grabs = (hd[4] - hd[32]) // 38
    hdr[32] = len(out)
    for i in range(n_grabs):
        row = list(struct.unpack_from("<19H", dd, hd[32] + i * 38))
        for col in range(16):
            row[col] = remap_move_id(row[col], move_map)
        out += struct.pack(">19H", *row)
    align4()

    # ------------------------------------------------------------------
    # hdr[4]: Special/wall/air throw records (32 bytes each, ptr at +4, terminated by -1)
    # Layout: 4B flags, u32 hitlist_ptr, 3f vec, u32 pad, u16 move_a, u16 move_b, 4B tail = 32 bytes.
    # ------------------------------------------------------------------
    h4_recs = []
    pos = hd[4]
    while True:
        b0, b1, b2, b3, ptr, f0, f1, f2, u20, m0, m1, t0, t1, t2, t3 = struct.unpack_from("<4BIfffIHH4B", dd, pos)
        h4_recs.append((b0, b1, b2, b3, ptr, f0, f1, f2, u20, m0, m1, t0, t1, t2, t3))
        pos += 32
        if ptr == NONE:
            break
    # Copy hitlists pointed to by hdr[4]
    h4_hit_offs = {}
    for rec in h4_recs:
        ptr = rec[4]
        if ptr != NONE and ptr not in h4_hit_offs:
            align4()
            h4_hit_offs[ptr] = len(out)
            end = ptr
            while dd[end] != 0xFF:
                end += 1
            out += dd[ptr:end + 1]
    align4()
    hdr[4] = len(out)
    for b0, b1, b2, b3, ptr, f0, f1, f2, u20, m0, m1, t0, t1, t2, t3 in h4_recs:
        new_ptr = NONE if ptr == NONE else h4_hit_offs[ptr]
        out += struct.pack(
            ">4BIfffIHH4B",
            b0, b1, b2, b3, new_ptr, f0, f1, f2, u20,
            remap_move_id(m0, move_map), remap_move_id(m1, move_map),
            t0, t1, t2, t3,
        )
    align4()

    # ------------------------------------------------------------------
    # hdr[5] & hdr[6]: Throw hit lists and throw records (24 bytes each, ptr at +8, terminated by -1)
    # ------------------------------------------------------------------
    h6_recs = []
    pos = hd[6]
    while True:
        dist, b4, b5, b6, b7, ptr, b12, b13, b14, b15, f16, f20 = struct.unpack_from("<f4BI4BfI", dd, pos)
        h6_recs.append((dist, b4, b5, b6, b7, ptr, b12, b13, b14, b15, f16, f20))
        pos += 24
        if ptr == NONE:
            break
    hdr[5] = len(out)
    h6_hit_offs = {}
    for rec in h6_recs:
        ptr = rec[5]
        if ptr != NONE and ptr not in h6_hit_offs:
            align4()
            h6_hit_offs[ptr] = len(out)
            end = ptr
            while dd[end] != 0xFF:
                end += 1
            out += dd[ptr:end + 1]
    align4()
    hdr[6] = len(out)
    for dist, b4, b5, b6, b7, ptr, b12, b13, b14, b15, f16, f20 in h6_recs:
        new_ptr = NONE if ptr == NONE else h6_hit_offs[ptr]
        out += struct.pack(">f4BI4BfI", dist, b4, b5, b6, b7, new_ptr, b12, b13, b14, b15, f16, f20)
    align4()

    # ------------------------------------------------------------------
    # hdr[7]: Counter/hold records (24 bytes each, ptr at +8, terminated by -1)
    # ------------------------------------------------------------------
    h7_recs = []
    pos = hd[7]
    while True:
        dist, b4, b5, b6, b7, ptr, b12, b13, b14, b15, f16, f20 = struct.unpack_from("<f4BI4BfI", dd, pos)
        h7_recs.append((dist, b4, b5, b6, b7, ptr, b12, b13, b14, b15, f16, f20))
        pos += 24
        if ptr == NONE:
            break
    h7_hit_offs = {}
    for rec in h7_recs:
        ptr = rec[5]
        if ptr != NONE and ptr not in h7_hit_offs:
            align4()
            h7_hit_offs[ptr] = len(out)
            end = ptr
            while dd[end] != 0xFF:
                end += 1
            out += dd[ptr:end + 1]
    align4()
    hdr[7] = len(out)
    for dist, b4, b5, b6, b7, ptr, b12, b13, b14, b15, f16, f20 in h7_recs:
        new_ptr = NONE if ptr == NONE else h7_hit_offs[ptr]
        out += struct.pack(">f4BI4BfI", dist, b4, b5, b6, b7, new_ptr, b12, b13, b14, b15, f16, f20)
    align4()

    # ------------------------------------------------------------------
    # hdr[8]: Common/misc reaction table (68 x 16 bytes + 4 bytes = 1092 bytes)
    # ------------------------------------------------------------------
    h8_size = min(x for x in hd if x > hd[8]) - hd[8]
    hdr[8] = len(out)
    for i in range(0, h8_size - (h8_size % 16), 16):
        anim, nxt, b4, b5, u6, u8, b12, b13, b14, b15 = struct.unpack_from("<HHBBHI4B", dd, hd[8] + i)
        nxt = remap_move_id(nxt, move_map)
        out += struct.pack(">HHBBHI4B", anim, nxt, b4, b5, u6, u8, b12, b13, b14, b15)
    if h8_size % 16:
        out += dd[hd[8] + h8_size - (h8_size % 16):hd[8] + h8_size]
    align4()

    # ------------------------------------------------------------------
    # hdr[31], hdr[25], hdr[1]: Command programs, command lists, and list table (all 59 lists!)
    # ------------------------------------------------------------------
    n_cmd_lists = 59
    raw_lists = []
    unique_progs = set()
    for cl in range(n_cmd_lists):
        lo = struct.unpack_from("<I", dd, hd[1] + cl * 4)[0]
        progs = []
        if lo != 0:
            p = lo
            while True:
                po = struct.unpack_from("<I", dd, p)[0]
                if po == 0:
                    break
                progs.append(po)
                unique_progs.add(po)
                p += 4
        raw_lists.append(progs)

    hdr[31] = len(out)
    prog_end_map = {}
    for po in sorted(unique_progs):
        pbytes = parse_and_remap_command_program(dd, po, move_map)
        out += pbytes
        prog_end_map[po] = len(out) - 1
    align4()

    hdr[25] = len(out)
    list_offs = []
    for progs in raw_lists:
        align4()
        list_offs.append(len(out))
        for po in progs:
            out += struct.pack(">I", prog_end_map[po])
        out += struct.pack(">I", 0)
    align4()

    hdr[1] = len(out)
    for lo in list_offs:
        out += struct.pack(">I", lo)
    out += struct.pack(">I", 0)  # null-terminated array for sub_823FB900
    align4()

    # ------------------------------------------------------------------
    # hdr[27] (4 bytes) & hdr[28] (15 x 8 bytes = 120 bytes)
    # ------------------------------------------------------------------
    hdr[27] = len(out)
    out += b"\x00\x00\x00\x00"
    hdr[28] = len(out)
    for i in range(15):
        b0, b1, b2, b3, f4 = struct.unpack_from("<4Bf", dd, hd[28] + i * 8)
        out += struct.pack(">4Bf", b0, b1, b2, b3, f4)
    align4()

    # ------------------------------------------------------------------
    # hdr[30]: 16 pairs of (grab_move_id, escape_move_id)
    # ------------------------------------------------------------------
    hdr[30] = len(out)
    for i in range(16):
        m_a, m_b = struct.unpack_from("<HH", dd, hd[30] + i * 4)
        out += struct.pack(">HH", remap_move_id(m_a, move_map), remap_move_id(m_b, move_map))
    align4()

    # ------------------------------------------------------------------
    # hdr[20]: Move timings (n_moves_out x 16 bytes)
    # ------------------------------------------------------------------
    hdr[20] = len(out)
    for tim in timings_out:
        out += struct.pack(">8H", *tim)
    align4()

    # ------------------------------------------------------------------
    # hdr[21]: Move scripts (1024 pointers + converted script bodies)
    # ------------------------------------------------------------------
    base_s = hd[21]
    ptrs_d = [struct.unpack_from("<I", dd, base_s + i * 4)[0] for i in range(1024)]
    uniq_s = sorted(set(p for p in ptrs_d if p != 0))
    end_s = min([x for x in hd if x > base_s] + [len(dd)])

    hdr[21] = len(out)
    script_table_off = len(out)
    out += bytearray(1024 * 4)
    script_off_map = {}
    for idx, off in enumerate(uniq_s):
        nxt = uniq_s[idx + 1] if idx + 1 < len(uniq_s) else end_s
        raw = dd[off:nxt]
        words = struct.unpack_from("<%dH" % (len(raw) // 2), raw, 0)
        conv = convert_script(words)
        align4()
        script_off_map[off] = len(out)
        out += struct.pack(">%dH" % len(conv), *conv)
    align4()
    for i, p in enumerate(ptrs_d):
        if p != 0:
            struct.pack_into(">I", out, script_table_off + i * 4, script_off_map[p])

    # Write final 33-entry big-endian header
    struct.pack_into(">33I", out, 0, *hdr)
    return bytes(out), {
        "moves": n_moves_out,
        "attacks": n_atks,
        "grabs": n_grabs,
        "throws": len(h6_recs) - 1,
        "programs": len(unique_progs),
        "scripts": len(uniq_s),
    }


def convert_animation(mot, animation):
    """One animation's block and its table's offset in it: 16-bit key data, then 44 channel offsets from the block's
    start (NONE = no such channel), all big-endian. Returns None when the slot is empty."""
    empty = struct.unpack_from("<I", mot, 0)[0]
    table = struct.unpack_from("<I", mot, 4 * animation)[0]
    if table == empty or table == 0 or table + 4 * CHANNELS > len(mot):
        return None
    channels = struct.unpack_from("<%dI" % CHANNELS, mot, table)
    used = [c for c in channels if c != 0]
    if not used:
        return None
    start = min(used)
    size = table - start
    if not 0 < size < 0x40000 or size % 4 or max(used) >= table or any((c - start) % 2 for c in used):
        fail("animation %d has an unexpected layout (size=%#x)" % (animation, size))
    block = struct.pack(">%dH" % (size // 2), *struct.unpack_from("<%dH" % (size // 2), mot, start))
    block += struct.pack(">%dI" % CHANNELS, *(c - start if c else NONE for c in channels))
    return block, size


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("image", help="your decrypted Dimensions image (.cci/.3ds)")
    parser.add_argument("output", help="the file to write")
    args = parser.parse_args()
    if os.path.exists(args.output) and os.path.samefile(args.image, args.output):
        fail("input and output are the same file")

    with open(args.image, "rb") as f:
        bin_off, bin_sz = find_in_romfs(f, "/bin/alpha.bin")
        dd = read_at(f, bin_off, bin_sz)
        mot_off, mot_sz = find_in_romfs(f, "/bin/alpha.mot")
        mot = read_at(f, mot_off, mot_sz)

    pack, stats = convert_pack(dd)
    anims = []
    for anim_id in range(LOCAL_ANIM_LIMIT):
        conv = convert_animation(mot, anim_id)
        if conv is not None:
            block, table = conv
            anims.append((anim_id, block, table))

    out = bytearray(MAGIC)
    out += struct.pack(">II", len(pack), len(anims))
    out += pack
    for anim_id, block, table in anims:
        out += struct.pack(">3I", anim_id, len(block), table) + block

    with open(args.output, "wb") as f:
        f.write(out)

    print(
        "%s: %d bytes (pack %d bytes: %d moves, %d attacks, %d grabs, %d throws, %d programs, %d scripts; %d animations)"
        % (
            args.output,
            len(out),
            len(pack),
            stats["moves"],
            stats["attacks"],
            stats["grabs"],
            stats["throws"],
            stats["programs"],
            stats["scripts"],
            len(anims),
        )
    )


if __name__ == "__main__":
    main()
