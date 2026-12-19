"""Isolated DOA3 costume conversion worker with read-only engine.zip bootstrap and shims."""
import argparse
import ast
import copy
import hashlib
import importlib
import importlib.util
import io
import json
import math
import os
from pathlib import Path
import struct
import sys

sys.dont_write_bytecode = True

IMPORTER_ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
WORKER_PATH = os.path.abspath(__file__)
SUPPORTED_STEPS = (
    "prepare_doa2u_conversion",
    "prepare_doa2u_arm_skeleton",
    "fit_doa2u_conversion",
    "doa2u_body_writer",
)
DOA3_TO_DOA4_JOINT_BONES = {19: 24, 20: 25}
DOA3_UNSUPPORTED_PHYS_TAGS = (4, 11)
DIM_TABLE_VA = 0x6978E0
DIM_SYNTH_BASE = 0x7F000000
DIM_STRIDE = 0x200
_MORPH_SCALE = struct.unpack("<f", bytes.fromhex("00010038"))[0]
# DOA4 MPV channel 0 is bone 11 (left hand) and channel 1 is bone 5 (right hand),
# matching DOA4 retail (`chr*.afs`) and DOA2U; DOA3 LNK slots 7/9 target bone 11
# and slots 6/8 target bone 5.
_LNK_SLOTS = (
    (0, 7, 9, 11),
    (1, 6, 8, 5),
    (2, 1, None, 1),
    (3, 3, None, 1),
    (4, 4, None, 0),
)
_EYE_SHIFT_BONE_DIM = {0: 0, 1: 1, 2: 2, 3: 3, 4: 4, 5: 5, 6: 6, 7: 7, 8: 8, 9: 9, 10: 10, 11: 11, 12: 12, 13: 13, 14: 14, 17: 15, 21: 16}
_CROSS_PLANES = {0: (2, 1), 1: (0, 2), 2: (0, 1)}
# Fallback DOA3 bone-local rest gravity vectors (`wm[:3, :3] @ [0, -1, 0]`) when pose matrices are not supplied.
_FALLBACK_DIRECT_GRAV = {
    4: (-0.70710678, 0.0, -0.70710678),
    6: (0.0, 0.0, 1.0),
    7: (0.0, 0.0, 1.0),
    8: (-0.70710678, 0.0, -0.70710678),
    10: (0.70710678, 0.0, -0.70710678),
    12: (0.0, 0.0, 1.0),
    13: (0.0, 0.0, 1.0),
    14: (0.70710678, 0.0, -0.70710678),
}
_PIVOT_FUNCTION = "main"
_PIVOT_TARGET = "verts[:, :3]"
_PIVOT_VALUE = "delta"
REFUSED_EXIT = 3
_DOA3_SPECULAR_SCALE = 0.5
_DOA3_CHROME_SPEC_FLOOR = 0.35
_DOA3_CHROME_SPEC_TARGET = 8.99
_DOA3_CHROME_POWER_MIN = 50.0
_NEAR_ONE_OPACITY = 0.999
# Unfinished/cut DOA3 costumes whose head mesh (`op1[1][1]` + optional `op1[7][1]` proxy) was authored
# offset from the character's shared head/eye bone height:
# `bas01` head (`obj=2`) was authored 2.15 cm lower in Y than `bas00/02/03/04` and DOA2U `bas00`
# (`nose Y=0.1645` vs `0.1860`), sinking Bass's chin into his shirt collar and misaligning his eye
# sockets from his centered eye bones. Raising the head mesh by +2.15 cm aligns head, collar, and
# centered eye rotation with all other Bass costumes.
_ASSET_HEAD_LOCAL_OFFSETS = {
    "bas01": (0.0, 0.0215, 0.0),
}
# Per-asset hair chain collider / physics polish for DOA3 Hitomi costumes:
# - `kor02`, `kor04`, `kor05`, `kor11` use 100% authentic DOA3 retail physics & colliders (matching DOA2U).
# - `kor07` (snorkel) shipped in DOA3 with prototype `gravity=0` and one shared `zmax=0.083` box across all
#   four long strands (`h[12..15]`); restore exact DOA2U `kor07` / standard DOA3 Hitomi physics and separate
#   front (`h[12..13]`, `zmax=0.142`) vs side-shoulder (`h[14..15]`, `zmax=0.090`) collider blocks.
# - `kor09` (blue jacket) & `kor10` (orange jacket): leave front chest strands (`h[12..13]`) at authentic
#   untouched DOA3 colliders so the front hair drapes identically to DOA3/DOA2U; only apply minimal jacket
#   collar/shoulder clearance on side-shoulder strands (`h[14..15]`) and back hood/collar strands (`h[9..11]`).
_HITOMI_DOA2U_LONG_COLLIDERS = {
    "front": (
        (0, 1, (-0.255, 0.255, -0.054, 0.295, -0.193, 0.142)),
        (1, 2, (1.000, 0.000, 0.048, 0.061, -0.066, 0.146)),
    ),
    "side_l": (
        (0, 1, (-0.231, 0.231, -0.066, 0.298, -0.200, 0.090)),
        (1, 2, (1.000, -0.075, 0.017, 0.142, 0.041, 0.146)),
    ),
    "side_r": (
        (0, 1, (-0.222, 0.222, -0.066, 0.298, -0.200, 0.090)),
        (1, 2, (1.000, 0.075, 0.017, 0.142, 0.077, 0.146)),
    ),
}
_ASSET_HAIR_COLLIDER_POLISH = {
    "kor07": dict(
        fix_gravity_rest=True,
        replace_long_colliders=_HITOMI_DOA2U_LONG_COLLIDERS,
    ),
    "kor09": dict(
        side=dict(ymax=0.305, zmax=0.095),
        back=dict(ymin=-0.069, ymax=0.325, zmin=-0.170, zmax=0.080),
    ),
    "kor10": dict(
        side=dict(ymax=0.315, zmax=0.100),
        back=dict(ymin=-0.069, ymax=0.330, zmin=-0.145, zmax=0.070),
    ),
}


class PivotRefused(RuntimeError):
    """Raised when `doa2u_body_writer.py` does not match the expected AST for eye-shift patching."""

# Exact det=+1 orthogonal basis permutations mapping DOA3 bone-local coordinates -> DOA4 bone-local coordinates.
_BONE_BASIS_ROWS = {
    4: ((0.0, 0.0, -1.0), (0.0, 1.0, 0.0), (1.0, 0.0, 0.0)),
    6: ((0.0, -1.0, 0.0), (0.0, 0.0, -1.0), (1.0, 0.0, 0.0)),
    7: ((0.0, -1.0, 0.0), (0.0, 0.0, 1.0), (-1.0, 0.0, 0.0)),
    8: ((0.0, 0.0, 1.0), (0.0, 1.0, 0.0), (-1.0, 0.0, 0.0)),
    10: ((0.0, 0.0, 1.0), (0.0, 1.0, 0.0), (-1.0, 0.0, 0.0)),
    12: ((0.0, 1.0, 0.0), (0.0, 0.0, -1.0), (-1.0, 0.0, 0.0)),
    13: ((0.0, 1.0, 0.0), (0.0, 0.0, 1.0), (1.0, 0.0, 0.0)),
    14: ((0.0, 0.0, -1.0), (0.0, 1.0, 0.0), (1.0, 0.0, 0.0)),
    24: ((0.0, 0.0, -1.0), (0.0, 1.0, 0.0), (1.0, 0.0, 0.0)),
    25: ((0.0, 0.0, 1.0), (0.0, 1.0, 0.0), (-1.0, 0.0, 0.0)),
}


def _bone_basis_map():
    import numpy as np

    return {b: np.array(rows, dtype=np.float32) for b, rows in _BONE_BASIS_ROWS.items()}


def _is_shift(node):
    return (
        isinstance(node, ast.AugAssign)
        and isinstance(node.op, ast.Add)
        and ast.unparse(node.target) == _PIVOT_TARGET
        and ast.unparse(node.value) == _PIVOT_VALUE
    )


def _patch_tree(source_text, filename="doa2u_body_writer.py"):
    """Parse `doa2u_body_writer` and replace its single `verts[:, :3] += delta` inside `def main` with `pass`."""
    tree = ast.parse(source_text, filename)
    shifts = [n for n in ast.walk(tree) if _is_shift(n)]
    if len(shifts) != 1:
        raise PivotRefused(
            f"{filename}: found {len(shifts)} statements '{_PIVOT_TARGET} += {_PIVOT_VALUE}', expected exactly 1"
        )
    mains = [n for n in tree.body if isinstance(n, ast.FunctionDef) and n.name == _PIVOT_FUNCTION]
    if len(mains) != 1:
        raise PivotRefused(f"{filename}: found {len(mains)} top-level 'def {_PIVOT_FUNCTION}', expected 1")
    shift = shifts[0]
    replaced = 0
    for parent in ast.walk(mains[0]):
        for field in ("body", "orelse", "finalbody"):
            block = getattr(parent, field, None)
            if isinstance(block, list):
                for i, node in enumerate(block):
                    if node is shift:
                        block[i] = ast.copy_location(ast.Pass(), shift)
                        replaced += 1
    if replaced != 1:
        raise PivotRefused(
            f"{filename}: the statement '{_PIVOT_TARGET} += {_PIVOT_VALUE}' (line {shift.lineno}) lies outside def {_PIVOT_FUNCTION}"
        )
    ast.fix_missing_locations(tree)
    return tree


def _patch_reflection_tree(tree, filename="doa2u_body_writer.py"):
    """Emit Section 2 (0x02) reflection commands right before Section 4 (0x04) in `doa2u_body_writer.py`."""
    mains = [n for n in tree.body if isinstance(n, ast.FunctionDef) and n.name == _PIVOT_FUNCTION]
    if len(mains) != 1:
        raise PivotRefused(f"{filename}: found {len(mains)} top-level 'def {_PIVOT_FUNCTION}', expected 1")
    patched = 0
    for node in ast.walk(mains[0]):
        if isinstance(node, ast.If) and ast.unparse(node.test) == "shadows":
            if (len(node.body) == 2
                    and ast.unparse(node.body[0]) == "commands.append(4)"
                    and isinstance(node.body[1], ast.For)):
                sec2_marker = ast.parse("commands.append(2)").body[0]
                sec2_loop = copy.deepcopy(node.body[1])
                node.body = [sec2_marker, sec2_loop, *node.body]
                patched += 1
    if patched != 1:
        raise PivotRefused(f"{filename}: found {patched} 'if shadows:' blocks, expected 1")
    ast.fix_missing_locations(tree)
    return tree


def patch_source(source_text, filename="doa2u_body_writer.py"):
    """Return compiled `doa2u_body_writer` code with eye-bone vertex shift removed inside top-level `def main`."""
    tree = _patch_tree(source_text, filename)
    return compile(tree, filename, "exec", dont_inherit=True)


def _bootstrap(output_dir=None):
    """Add read-only engine.zip and IMPORTER_ROOT cleanly without mutating engine files."""
    if os.environ.get("DOA4_EDITOR_BUNDLE"):
        internal_dir = Path(os.environ["DOA4_EDITOR_BUNDLE"]).resolve()
    else:
        candidates = []
        for exe_path in (Path(os.path.abspath(sys.executable)), Path(sys.executable).resolve()):
            if len(exe_path.parents) >= 2:
                candidates.append(exe_path.parents[1])
            if len(exe_path.parents) >= 3:
                candidates.append(exe_path.parents[2])
        internal_dir = next((c for c in candidates if (c / "engine.zip").is_file()), candidates[0])
        if not (internal_dir / "engine.zip").is_file():
            raise FileNotFoundError(f"Packaged engine.zip not found next to interpreter: {internal_dir}")
        os.environ["DOA4_EDITOR_BUNDLE"] = str(internal_dir)

    if output_dir is not None and not os.environ.get("DOA4_EDITOR_CACHE"):
        os.environ["DOA4_EDITOR_CACHE"] = str(Path(output_dir).resolve().parent)

    ezip = str(internal_dir / "engine.zip")
    if ezip not in sys.path:
        sys.path.insert(0, ezip)
    if IMPORTER_ROOT not in sys.path:
        sys.path.append(IMPORTER_ROOT)
    return internal_dir


def _build_dim_table(xbe_raw):
    """Build DOA4-indexed synthetic dim pointer & block buffers from DOA3 Default.xbe."""
    if __package__:
        from .doa3_native import DOA4_TO_DOA3_CHAR, read_dim_rows, translate_doa4_to_doa3
    else:
        from doa3_importer.doa3_native import DOA4_TO_DOA3_CHAR, read_dim_rows, translate_doa4_to_doa3

    ptrs = {}
    blocks = {}
    for doa4_char in sorted(DOA4_TO_DOA3_CHAR):
        doa3_char = translate_doa4_to_doa3(doa4_char)
        rows = read_dim_rows(xbe_raw, doa3_char)
        buf = bytearray(DIM_STRIDE)
        for doa4_bone, doa3_row in _EYE_SHIFT_BONE_DIM.items():
            if doa3_row < len(rows):
                x, y, z = rows[doa3_row][:3]
                struct.pack_into("<3f", buf, doa4_bone * 16, x, y, z)
        addr = DIM_SYNTH_BASE + doa4_char * DIM_STRIDE
        ptrs[doa4_char] = struct.pack("<I", addr)
        blocks[doa4_char] = bytes(buf)
    return ptrs, blocks


class _MemoryProxy:
    """Proxy wrapping Unicorn `u` so reads to `0x6978e0` return DOA3 dim rows indexed by DOA4 bone."""

    def __init__(self, inner_u, ptrs, blocks):
        self._u = inner_u
        self._ptrs = ptrs
        self._blocks = blocks

    def mem_read(self, address, size):
        end = address + size
        if DIM_TABLE_VA <= address and end <= DIM_TABLE_VA + 25 * 4:
            out = bytearray()
            for off in range(address, end, 4):
                char_id = (off - DIM_TABLE_VA) // 4
                out.extend(self._ptrs.get(char_id, struct.pack("<I", DIM_SYNTH_BASE + char_id * DIM_STRIDE)))
            return bytes(out[:size])
        if DIM_SYNTH_BASE <= address and end <= DIM_SYNTH_BASE + 25 * DIM_STRIDE:
            char_id = (address - DIM_SYNTH_BASE) // DIM_STRIDE
            rel = (address - DIM_SYNTH_BASE) % DIM_STRIDE
            blk = self._blocks.get(char_id, bytes(DIM_STRIDE))
            return blk[rel:rel + size]
        return self._u.mem_read(address, size)

    def __getattr__(self, name):
        return getattr(self._u, name)


def _read_lnk_run_map(data, offset):
    """Parse DOA3 `[count, v0, ..., 0]` run-length vertex index list."""
    groups = []
    flat = []
    seen = set()
    unique = []
    p = offset
    while p + 2 <= len(data):
        cnt = struct.unpack_from("<H", data, p)[0]
        p += 2
        if cnt == 0:
            break
        if p + cnt * 2 > len(data):
            raise ValueError(f"Truncated DOA3 LNK run map at {p:#x}")
        dests = list(struct.unpack_from(f"<{cnt}H", data, p))
        p += cnt * 2
        groups.append(dests)
        flat.extend(dests)
        for vi in dests:
            if vi not in seen:
                seen.add(vi)
                unique.append(vi)
    return groups, flat, unique


def _decode_lnk_block(data, blk):
    """Read `(n_s, groups, flat, unique, base_i16, delta_i16_list)` for one DOA3 LNK block."""
    n_s, map_rel, base_rel = struct.unpack_from("<3I", data, blk)
    groups, flat, unique = _read_lnk_run_map(data, blk + map_rel)
    n_groups = len(groups)
    base_off = blk + base_rel
    base_i16 = [struct.unpack_from("<3h", data, base_off + i * 6) for i in range(n_groups)]
    deltas = []
    for si in range(n_s):
        d_off = blk + struct.unpack_from("<I", data, blk + 12 + si * 4)[0]
        deltas.append([struct.unpack_from("<3h", data, d_off + i * 6) for i in range(n_groups)])
    return n_s, groups, flat, unique, base_i16, deltas


def _scatter_lnk_component(buf, offset_in_vert, groups, base_i16, delta_i16):
    """Mirror `0x04B050`/`0x04B110`/`0x04B6A0`/`0x04B760` bit-for-bit into vertex buffer bytes."""
    import numpy as np

    scale = np.float32(_MORPH_SCALE)
    for gi, dests in enumerate(groups):
        bx, by, bz = base_i16[gi]
        if delta_i16 is None:
            fx = float(np.float32(bx) * scale)
            fy = float(np.float32(by) * scale)
            fz = float(np.float32(bz) * scale)
        else:
            dx, dy, dz = delta_i16[gi]
            fx = float((np.float32(dx) + np.float32(bx)) * scale)
            fy = float((np.float32(dy) + np.float32(by)) * scale)
            fz = float((np.float32(dz) + np.float32(bz)) * scale)
        packed = struct.pack("<3f", fx, fy, fz)
        for vi in dests:
            at = vi * 32 + offset_in_vert
            buf[at:at + 12] = packed


class _Channel:
    """DOA2U-compatible Channel wrapper carrying DOA3 LNK group scatter data."""

    def __init__(self, index, offset, object_index, stream, mirror, maps, samples, _spec):
        self.index = index
        self.offset = offset
        self.object_index = object_index
        self.stream = stream
        self.mirror = mirror
        self.table = offset
        self.maps = maps
        self.map_offsets = [0, 0]
        self.samples = samples
        self._spec = _spec


def _lnk_slot_sample_counts(data, lnk):
    """Return `{slot: n_s}` for active DOA3 `LNK\\0` morph slots."""
    lnk_base = lnk + 0x20
    ptrs = struct.unpack_from("<10i", data, lnk_base)
    counts = {}
    for slot in (1, 3, 4, 6, 7):
        if ptrs[slot] > 0:
            counts[slot] = struct.unpack_from("<I", data, lnk_base + ptrs[slot])[0]
        else:
            counts[slot] = 0
    return counts


def _read_p14_tables(data, lnk):
    """Parse DOA3 `LNK+0x14` request tables (`0`=eyes, `1`=mouth, `2`=R hand, `3`=L hand)."""
    hdr = struct.unpack_from("<8I", data, lnk)
    p14 = lnk + hdr[5]
    cnt = struct.unpack_from("<I", data, p14)[0]
    ptrs = struct.unpack_from(f"<{cnt}I", data, p14 + 4)

    face = {}
    hands = {}
    for idx in range(min(cnt, 4)):
        off = p14 + ptrs[idx]
        if idx < 2:
            n_s, n_req = struct.unpack_from("<2i", data, off)
            n_req = min(max(n_req, 0), 24)
            vals = struct.unpack_from(f"<{n_req}i", data, off + 8)
            face[idx] = (n_s, [(r, v) for r, v in enumerate(vals) if v != -1])
        else:
            n_s, n_req = struct.unpack_from("<2I", data, off)
            pairs = [struct.unpack_from("<2I", data, off + 8 + j * 8) for j in range(n_req)]
            seqs = []
            for r, (req_len, rel) in enumerate(pairs):
                if req_len > 0:
                    seq = struct.unpack_from(f"<{req_len}i", data, off + rel)
                    seqs.append((r, seq))
            hands[idx] = (n_s, seqs)
    return face, hands


def _select_hand_plan(slot_counts, hands_p14):
    """Align DOA3 L/R hand channels (`pos_slot=6,7`) with DOA4's single shared `apa[0]` table."""
    ns6 = slot_counts.get(6, 0)
    ns7 = slot_counts.get(7, 0)
    h2 = hands_p14.get(2)
    h3 = hands_p14.get(3)

    # Kasumi costumes (`kas00..05`) have 14 left-hand deltas (`pos_slot=7`, `ch 0`, `p14[2]`, which
    # inserts one extra pose at delta 9 for req 8/9) and 13 right-hand deltas (`pos_slot=6`, `ch 1`,
    # `p14[3]`). Pad channel 1 to 15 poses by repeating its req 8/9 endpoint (`delta[2]`) at slot 9
    # so both hands share `p14[2]` cleanly.
    if ns6 == 13 and ns7 == 14 and h2 is not None and h2[0] == 14 and h3 is not None and h3[0] == 13:
        ch0_keys = [None, *range(14)]
        ch1_keys = [None, 0, 1, 2, 3, 4, 5, 6, 7, 8, 2, 9, 10, 11, 12]
        return ch0_keys, ch1_keys, h2, 14

    ch0_keys = [None, *range(ns7)]
    ch1_keys = [None, *range(ns6)]
    aligned_ns = min(ns6, ns7) if (ns6 > 0 and ns7 > 0) else max(ns6, ns7)
    if h2 is not None and (h2[0] <= aligned_ns or h3 is None):
        chosen = h2
    elif h3 is not None and h3[0] <= aligned_ns:
        chosen = h3
    else:
        chosen = h2 if h2 is not None else h3
    return ch0_keys, ch1_keys, chosen, aligned_ns


def _channels(cat, model):
    """Extract DOA2U-shape morph channels (`0..4`) from DOA3 `LNK\\0` (or `[]` when absent)."""
    if not getattr(cat, "has_lnk", False):
        return []
    raw_cat = getattr(cat, "_raw", cat)
    data = raw_cat.data
    lnk = raw_cat.morph
    lnk_base = lnk + 0x20
    ptrs = struct.unpack_from("<10i", data, lnk_base)
    op1 = raw_cat.op1_buffers.get(1) or []
    slot_counts = _lnk_slot_sample_counts(data, lnk)
    _, hands_p14 = _read_p14_tables(data, lnk)
    ch0_keys, ch1_keys, _, _ = _select_hand_plan(slot_counts, hands_p14)
    result = []

    for out_idx, pos_slot, nrm_slot, bone_idx in _LNK_SLOTS:
        if ptrs[pos_slot] <= 0 or not (0 <= bone_idx < len(op1)) or op1[bone_idx] < 0:
            continue
        obj_idx = op1[bone_idx]
        stream = next(s for s in model.objects[obj_idx].streams if s.slot == 0)
        pos_blk = lnk_base + ptrs[pos_slot]
        p_ns, p_groups, _, p_unique, p_base, p_deltas = _decode_lnk_block(data, pos_blk)

        has_nrm = nrm_slot is not None and ptrs[nrm_slot] > 0
        if has_nrm:
            nrm_blk = lnk_base + ptrs[nrm_slot]
            n_ns, n_groups, _, n_unique, n_base, n_deltas = _decode_lnk_block(data, nrm_blk)
        else:
            n_ns, n_groups, n_unique, n_base, n_deltas = 0, [], [], [], []

        pos_map = [vi * 32 for vi in p_unique]
        nrm_map = [vi * 32 + 12 for vi in n_unique] if has_nrm else []

        # DOA4 always treats pose 0 as the neutral rest pose (open eyes, closed mouth, open hands,
        # neutral chest). DOA3 stores that rest state in `base` (`skey = None`) and deformed poses
        # in `deltas[0..p_ns-1]`.
        if out_idx == 4:
            sample_keys = [None, 0, 1][:1 + p_ns]
            while len(sample_keys) < 3:
                sample_keys.append(None)
        elif out_idx == 0:
            sample_keys = list(ch0_keys)
        elif out_idx == 1:
            sample_keys = list(ch1_keys)
        else:
            sample_keys = [None, *range(p_ns)]

        spec = {
            "pos_slot": pos_slot,
            "nrm_slot": nrm_slot,
            "p_groups": p_groups,
            "p_base": p_base,
            "p_deltas": p_deltas,
            "has_nrm": has_nrm,
            "n_groups": n_groups,
            "n_base": n_base,
            "n_deltas": n_deltas,
            "sample_keys": sample_keys,
        }
        samples = [([], []) for _ in sample_keys]
        result.append(
            _Channel(
                out_idx,
                pos_blk,
                obj_idx,
                stream,
                False,
                [pos_map, nrm_map],
                samples,
                spec,
            )
        )
    return result


def _scatter(initial, channel, sample):
    """Scatter one DOA3 `LNK` sample cleanly into a copy of `initial` VB."""
    spec = channel._spec
    skey = spec["sample_keys"][sample]
    out = bytearray(initial)
    p_delta = None if skey is None else spec["p_deltas"][skey]
    _scatter_lnk_component(out, 0, spec["p_groups"], spec["p_base"], p_delta)
    if spec["has_nrm"]:
        if skey is None:
            _scatter_lnk_component(out, 12, spec["n_groups"], spec["n_base"], None)
        elif skey < len(spec["n_deltas"]):
            _scatter_lnk_component(out, 12, spec["n_groups"], spec["n_base"], spec["n_deltas"][skey])
    return bytes(out)


def _signed_i8(val):
    if -128 <= val <= 127:
        return val
    return -1


def _requests(cat):
    """Translate DOA3 `LNK+0x14` request tables into DOA4's 3-entry `apa\\0` (`[hands, eyes, mouth]`)."""
    if not getattr(cat, "has_lnk", False):
        return []
    raw_cat = getattr(cat, "_raw", cat)
    data = raw_cat.data
    lnk = raw_cat.morph
    slot_counts = _lnk_slot_sample_counts(data, lnk)
    face_p14, hands_p14 = _read_p14_tables(data, lnk)
    _, _, chosen_hand, aligned_hand_ns = _select_hand_plan(slot_counts, hands_p14)

    # apa[0]: Hands — pose 0 is neutral `base`, delta `d` is pose `d + 1`.
    hand_mapping = [(0, 0)]
    hand_rule_rows = []
    seen_targets = set()
    start_poses = [0]
    if chosen_hand is not None and aligned_hand_ns > 0:
        _, hand_seqs = chosen_hand
        for req_id, seq in hand_seqs:
            if not seq or any(not (0 <= p < aligned_hand_ns) or p + 1 >= 32 for p in seq):
                continue
            target = seq[-1] + 1
            hand_mapping.append((_signed_i8(req_id), _signed_i8(target)))
            if len(seq) == 2 and target not in seen_targets:
                seen_targets.add(target)
                hand_rule_rows.append((_signed_i8(target), 1, _signed_i8(seq[0] + 1), 0))
            elif len(seq) >= 3 and target not in seen_targets:
                seen_targets.add(target)
                hand_rule_rows.append((_signed_i8(target), 2, _signed_i8(seq[0] + 1), _signed_i8(seq[-2] + 1)))
            if req_id == 10 and len(seq) == 1 and target not in start_poses:
                start_poses.append(target)
    hand_rules = [(st, list(hand_rule_rows)) for st in start_poses] if hand_rule_rows else []

    # apa[1]: Eyes — pose 0 is neutral open eyes (`v == p_ns`), delta `v` is pose `v + 1`.
    eye_mapping = [(0, 0)]
    ns_eyes = slot_counts.get(1, 0)
    if 0 in face_p14 and ns_eyes > 0:
        eye_pns, eye_entries = face_p14[0]
        eye_by_req = dict(eye_entries)

        def _eye_pose(v):
            if v == eye_pns:
                return 0
            if 0 <= v < ns_eyes:
                return v + 1
            return None

        if 1 in eye_by_req:
            p1 = _eye_pose(eye_by_req[1])
            if p1 is not None:
                eye_mapping.append((1, _signed_i8(p1)))
                eye_mapping.append((2, _signed_i8(p1)))
        if 9 in eye_by_req:
            p9 = _eye_pose(eye_by_req[9])
            if p9 is not None:
                eye_mapping.append((101, _signed_i8(p9)))
        if 8 in eye_by_req:
            p8 = _eye_pose(eye_by_req[8])
            if p8 is not None:
                eye_mapping.append((102, _signed_i8(p8)))

    # apa[2]: Mouth — pose 0 is neutral closed mouth (`v == p_ns`), delta `v` is pose `v + 1`.
    mouth_mapping = [(0, 0), (1, 0)]
    ns_mouth = slot_counts.get(3, 0)
    if 1 in face_p14 and ns_mouth > 0:
        mouth_pns, mouth_entries = face_p14[1]

        def _mouth_pose(v):
            if v == mouth_pns:
                return 0
            if 0 <= v < ns_mouth:
                return v + 1
            return None

        for req_id, val in mouth_entries:
            if req_id in (0, 1):
                continue
            pose = _mouth_pose(val)
            if pose is None:
                continue
            if 2 <= req_id <= 7:
                mouth_mapping.append((_signed_i8(req_id), _signed_i8(pose)))
            elif req_id == 8:
                mouth_mapping.append((101, _signed_i8(pose)))
            elif req_id == 9:
                mouth_mapping.append((102, _signed_i8(pose)))

    return [
        dict(mapping=hand_mapping, rules=hand_rules),
        dict(mapping=eye_mapping, rules=[]),
        dict(mapping=mouth_mapping, rules=[]),
    ]


class _XprAdapter:
    """Non-mutating wrapper around `Doa3Xpr` adapting DOA3 materials, blend/zwrite flags, and specular power."""

    def __init__(self, xpr):
        self._raw = xpr
        self.data = xpr.data
        self.payload = xpr.payload
        self.header_size = xpr.header_size
        self.vertex_headers = xpr.vertex_headers
        self.texture_headers = xpr.texture_headers
        self.textures = xpr.textures
        objs = []
        for obj in xpr.objects:
            mats = []
            for m in obj.materials:
                mc = copy.copy(m)
                if mc.selectors == [5] and mc.textures == [0x888]:
                    mc.selectors = []
                    mc.textures = []
                elif len(mc.selectors) > 1 and mc.selectors[-1] == 5 and len(mc.textures) >= len(mc.selectors) and mc.textures[-1] == 0x888:
                    # Keep multi-stage `[3, 4, 5]` selector signature expected by `materials.plan`.
                    pass
                # DOA3 `hide_flag == 1` (`mp+8`) marks alpha-blended transparent passes (e.g. DXT5 hair cards);
                # translate to DOA2U `route = 1` (`flags & 7 == 1`) so `doa2u_body_writer` enables alpha blending
                # instead of hard binary alpha-test cutouts.
                if getattr(mc, "hide_flag", 0) == 1:
                    mc.flags = (mc.flags & ~7) | 1
                # DOA3 `state & 3 == 1` enables culling while storing front-face winding in `draws[0][3]`:
                # `0x900` (NV2A GL_CW) maps to DOA2U state 1 (DOA4 cull=2); `0x901` (NV2A GL_CCW, reversed
                # winding used by Ein's/Jann Lee's hair and ~900 submeshes) maps to DOA2U state 2 (DOA4 cull=1).
                draws = getattr(mc, "draws", None)
                if (mc.state & 3) == 1 and draws and draws[0][3] == 0x901:
                    mc.state = (mc.state & ~3) | 2
                # DOA3 `cull_flag == 2` (`mp+10`) marks depth-write-disabled outer hair/veil shells
                # matching DOA2U `state & 8` (`zwrite = 0`).
                if getattr(mc, "cull_flag", 0) == 2:
                    mc.state |= 8
                # Snap near-1.0 floating-point rounding opacity from DOA3 `0x04C1A0` bind (`gen01`, `gok01`, `lei04`)
                # back to exact 1.0 so opaque skin/body materials stay `blend=0`, `pass_class=2`, DXT1.
                cols = getattr(mc, "colors", None)
                if cols is not None and len(cols) >= 4 and _NEAR_ONE_OPACITY <= cols[3] < 1.0:
                    cols = (*cols[:3], 1.0, *cols[4:])
                    mc.colors = cols
                # Direct3D 8 treats `D3DMATERIAL8.Power == 0.0` as specular disabled, whereas DOA4's
                # Xbox 360 HLSL evaluates `pow(NdotH, 0.0) == 1.0`, flooding the entire surface with
                # `specular` RGB. Zero out specular and set a safe exponent for any `power <= 0.0`.
                if cols is not None and len(cols) >= 17 and cols[16] <= 0.0:
                    mc.colors = (*cols[:8], 0.0, 0.0, 0.0, 0.0, *cols[12:16], 1.0)
                mats.append(mc)
            oc = copy.copy(obj)
            oc.materials = mats
            objs.append(oc)
        self.objects = objs

    def vertices(self, stream):
        return self._raw.vertices(stream)

    def faces(self, obj, stream):
        return self._raw.faces(obj, stream)

    def texture_dds(self, tex):
        return self._raw.texture_dds(tex)

    def __getattr__(self, name):
        return getattr(self._raw, name)


class _CatAdapter:
    """Non-mutating wrapper around `Doa3Cat` normalizing DOA3 bones, flags, commands, and tags."""

    def __init__(self, cat):
        self._raw = cat
        self.data = cat.data
        self.setup = getattr(cat, "setup", 0)
        self.physics = cat.physics
        self.morph = cat.morph
        self.apv = cat.apv
        self.joint = cat.joint
        self.has_lnk = cat.has_lnk
        self.op1_buffers = cat.op1_buffers
        self.banks = cat.banks
        self.offsets = [0, cat.physics]

        cmds = list(cat.commands)
        if not any(c.get("opcode") == -1 for c in cmds):
            cmds.append({"opcode": -1, "operand": int(cat.setup_flags), "payload": 0})
        self.commands = cmds

        norm_joints = []
        for j in cat.joints:
            jc = dict(j)
            jc["_raw_joint"] = j
            jc["bone2"] = DOA3_TO_DOA4_JOINT_BONES.get(j["bone2"], j["bone2"])
            jc["flags"] = 1
            norm_joints.append(jc)
        self.joints = norm_joints

        # Exclude DOA3-only tags (4=VariableCloth, 11=no-op), disabled mode-0 Tag-1 chains,
        # external-table Tag-3 records (`raw_obj & 0xF000 != 0`), and Tag-250 copies targeting op1[7] proxy meshes.
        raw_data = self.data
        primary_objs = {
            o
            for bid in (1, 2, 4, 5, 6)
            for o in (cat.op1_buffers.get(bid) or [])
            if 0 <= o < 0xF0
        }
        primary_objs.update(j["object"] for j in cat.joints)
        for e in cat.directory:
            if e["tag"] == 3 and e["offset"] + 2 <= len(raw_data):
                raw_obj = struct.unpack_from("<H", raw_data, e["offset"])[0]
                if not (raw_obj & 0xF000):
                    primary_objs.add(raw_obj)
        lod_objs = {o for o in (cat.op1_buffers.get(7) or []) if 0 <= o < 0xF0} - primary_objs
        filtered = []
        for e in cat.directory:
            t, o = e["tag"], e["offset"]
            if t in DOA3_UNSUPPORTED_PHYS_TAGS:
                continue
            if t == 1 and o + 4 <= len(raw_data) and raw_data[o + 3] == 0:
                continue
            if t == 3 and o + 2 <= len(raw_data):
                raw_obj = struct.unpack_from("<H", raw_data, o)[0]
                if raw_obj & 0xF000:
                    continue
            if t == 250 and o + 6 <= len(raw_data):
                dst_obj = struct.unpack_from("<H", raw_data, o + 4)[0]
                if dst_obj in lod_objs:
                    continue
            filtered.append(dict(e))
        self.directory = filtered

    def __getattr__(self, name):
        return getattr(self._raw, name)


class _Doa3MachineShim:
    """Drop-in replacement for `doa2u_native.Machine` backed by `doa3_native.Machine`."""

    _instance = None

    def __init__(self):
        from doa3_importer.doa3_native import Machine as Doa3Machine

        xbe = os.environ.get("DOA2U_SOURCE_XBE")
        if not xbe:
            raise RuntimeError("DOA2U_SOURCE_XBE not set for DOA3 worker")
        xbe_abs = os.path.abspath(xbe)
        if _Doa3MachineShim._instance is None or _Doa3MachineShim._instance[2] != xbe_abs:
            inner = Doa3Machine(xbe_abs, build="jp31")
            ptrs, blocks = _build_dim_table(inner.raw)
            _Doa3MachineShim._instance = (inner, _MemoryProxy(inner.u, ptrs, blocks), xbe_abs)
        inner, u_proxy, xbe_abs = _Doa3MachineShim._instance
        self._inner = inner
        self.u = u_proxy
        self._xbe = xbe_abs
        self.raw = inner.raw

    def decode(self, raw, kind):
        return self._inner.decode(raw, kind)

    def bind(self, model, cat, character=13):
        raw_xpr = getattr(model, "_raw", model)
        raw_cat = getattr(cat, "_raw", cat)
        return self._inner.bind(raw_xpr, raw_cat, character)

    def costume_resource(self, character, index):
        return self._inner.costume_resource(character, index)

    def joint_frame_flags(self, character, cat):
        raw_cat = getattr(cat, "_raw", cat)
        return self._inner.joint_frame_flags(character, raw_cat)

    def pose(self, character, sample, model_mode=2, joint_flags=0):
        import numpy as np

        mats = self._inner.pose(character, sample, model_mode=model_mode, joint_flags=joint_flags)
        out = [list(row) for row in mats]
        # Translate DOA3 pose slots (15,16 = eyes; 19,20 = forearm roll) to DOA4 bank indices (17,21; 24,25).
        out[17] = list(mats[15])
        out[21] = list(mats[16])
        out[24] = list(mats[19])
        out[25] = list(mats[20])
        basis = _bone_basis_map()
        for bone_idx, rot in basis.items():
            # `mats` are column-vector row-major flat (M.T): right-multiplying world matrix by diag(rot.T, 1)
            # rotates local axes into canonical DOA4 bone space.
            m = np.array(out[bone_idx], dtype=np.float64).reshape(4, 4).T
            m[:3, :3] = m[:3, :3] @ rot.astype(np.float64).T
            out[bone_idx] = [float(v) for v in m.T.reshape(-1)]
        return out

    def joint(self, model, cat, joint, relative):
        raw_xpr = getattr(model, "_raw", model)
        raw_cat = getattr(cat, "_raw", cat)
        raw_joint = joint.get("_raw_joint", joint) if isinstance(joint, dict) else joint
        return self._inner.joint(raw_xpr, raw_cat, raw_joint, relative)

    def palette(self, character, recipe, matrices):
        return self._inner.palette(character, recipe, matrices)

    def morph(self, model, cat, channel, sample):
        raw_xpr = getattr(model, "_raw", model)
        raw_cat = getattr(cat, "_raw", cat)
        if isinstance(channel, _Channel):
            slot = channel._spec["pos_slot"]
            skey = channel._spec["sample_keys"][sample]
            return self._inner.morph(raw_xpr, raw_cat, slot, skey)
        return self._inner.morph(raw_xpr, raw_cat, channel, sample)

    def mesh_normals(self, *args, **kwargs):
        return self._inner.mesh_normals(*args, **kwargs)

    def grid_mesh(self, *args, **kwargs):
        return self._inner.grid_mesh(*args, **kwargs)


def _materials_plan_doa3(source, material):
    """Wrap `materials.plan` cleanly using DOA3 `0x6C` (`108`) texture-stage header stride."""
    selectors = material.selectors
    opacity = material.colors[3]
    if material.draws[0][0] != 0:
        raise ValueError("Unsupported material vertex stream")
    kind = 0
    indices = material.textures[:1]
    opaque = False
    approximation = False
    if selectors in ([], [0], [1]):
        pass
    elif selectors in ([2], [3]):
        kind = 1
        opaque = selectors == [2]
    elif selectors == [1, 10]:
        kind = 2
    elif selectors in ([3, 4, 5], [3, 4, 4, 5]):
        count = len(selectors) - 1
        # DOA3 texture descriptor array starts at mp + 0x6C (108), not DOA2U mp + 112.
        tflags = getattr(material, "texture_flags", None)
        if tflags is not None and len(tflags) >= count:
            coords = [(tflags[i][1] >> 24) & 0xFF for i in range(count)]
        else:
            coords = [source.data[material.offset + 108 + 16 * i + 15] for i in range(count)]
        if any(coords):
            if selectors != [3, 4, 5]:
                raise ValueError("Unmapped layered texture coordinate generation")
            approximation = True
        else:
            kind = 3 if count == 2 else 4
            indices = material.textures[:count]
    else:
        raise ValueError(f"Unsupported material selectors {selectors}")
    if not selectors:
        indices = [None]
    for index in indices:
        if index is not None and not (0 <= index < len(source.textures)):
            raise ValueError("Sampled source texture outside resource")
    bindings = [
        dict(texture=index, opacity=opacity ** (2 if kind >= 3 and stage == 0 else 1), opaque=opaque)
        for stage, index in enumerate(indices)
    ]
    return dict(
        shader=kind,
        bindings=bindings,
        layered_approximation=approximation,
        layer_factor="draw opacity" if kind >= 3 else None,
    )


def _deduplicate_d2acc1_bytes(data: bytes, modes_by_source: dict[int, int] | None = None):
    """Deduplicate D2ACC1 rules by `source` and `signature`, preferring non-`mode == 3` Tag-0 rows."""
    if len(data) < 44 or data[:8] != b"D2ACC1\0\0":
        raise ValueError("Expected D2ACC1 header")
    count = struct.unpack_from("<I", data, 40)[0]
    pos = 44
    kept = []
    idx_by_src = {}
    idx_by_sig = {}
    for _ in range(count):
        if pos + 12 > len(data):
            raise ValueError("Truncated D2ACC1 rule header")
        kind, src, size = struct.unpack_from("<3I", data, pos)
        pos += 12
        if pos + size > len(data):
            raise ValueError("Truncated D2ACC1 rule payload")
        sig = data[pos:pos + size]
        pos += size
        prefer = not (kind == 0 and modes_by_source is not None and modes_by_source.get(src) == 3)
        rec = {"kind": kind, "source": src, "sig": sig, "prefer": prefer}
        if src in idx_by_src:
            old_i = idx_by_src[src]
            if not kept[old_i]["prefer"] and prefer:
                del idx_by_sig[kept[old_i]["sig"]]
                kept[old_i] = rec
                idx_by_sig[sig] = old_i
            continue
        if sig in idx_by_sig:
            old_i = idx_by_sig[sig]
            if not kept[old_i]["prefer"] and prefer:
                del idx_by_src[kept[old_i]["source"]]
                kept[old_i] = rec
                idx_by_src[src] = old_i
            continue
        i = len(kept)
        kept.append(rec)
        idx_by_src[src] = i
        idx_by_sig[sig] = i
    if pos != len(data):
        raise ValueError("Unexpected D2ACC1 trailing bytes")
    out = bytearray(data[:40])
    out.extend(struct.pack("<I", len(kept)))
    meta = []
    for rec in kept:
        out.extend(struct.pack("<3I", rec["kind"], rec["source"], len(rec["sig"])))
        out.extend(rec["sig"])
        meta.append((rec["kind"], rec["source"]))
    return bytes(out), meta


def _deduplicate_runtime_accessories(build, out, spec):
    """Deduplicate `runtime/doa2u-accessories.bin` and sync `package.json` if present."""
    acc_path = out / "doa2u-accessories.bin"
    if not acc_path.is_file():
        return
    modes = {}
    manifest_path = build / "body" / "manifest.json"
    cat_path = out / (spec["target"]["asset"] + ".cat")
    if manifest_path.is_file() and cat_path.is_file():
        cat_bytes = cat_path.read_bytes()
        physics = struct.unpack_from(">I", cat_bytes, 8)[0]
        manifest = json.loads(manifest_path.read_text(encoding="utf-8"))
        for row in manifest.get("cat", {}).get("head_chains", ()):
            if row.get("source_draw_supplement") and row.get("kind") == 0:
                modes[row["source_offset"]] = cat_bytes[physics + row["record_offset"]]
    orig = acc_path.read_bytes()
    deduped, meta = _deduplicate_d2acc1_bytes(orig, modes or None)
    if deduped != orig:
        acc_path.write_bytes(deduped)
        pkg_path = out / "package.json"
        if pkg_path.is_file():
            pkg = json.loads(pkg_path.read_text(encoding="utf-8"))
            pkg["source_accessories"] = [{"kind": k, "source_offset": s} for k, s in meta]
            if "artifact_sha256" in pkg:
                pkg["artifact_sha256"]["doa2u-accessories.bin"] = hashlib.sha256(deduped).hexdigest()
            pkg_path.write_text(json.dumps(pkg, indent=2) + "\n", encoding="utf-8")


def _wrap_import_package_module():
    """Wrap `doa2u_import_package.compile_package` to enforce `ReadPackage` D2ACC1 uniqueness."""
    pkg_mod = importlib.import_module("doa2u_import_package")
    if getattr(pkg_mod, "_doa3_wrapped", False):
        return pkg_mod
    orig_compile = pkg_mod.compile_package

    def compile_package_doa3(build, spec):
        out = orig_compile(build, spec)
        _deduplicate_runtime_accessories(build, out, spec)
        return out

    pkg_mod.compile_package = compile_package_doa3
    pkg_mod._doa3_wrapped = True
    return pkg_mod


def _wrap_arm_roll_module():
    """Adapt `doa2u_arm_roll_package` for DOA3 costumes that omit `(5, 24)`/`(11, 25)` wrist joints."""
    arm_mod = importlib.import_module("doa2u_arm_roll_package")
    if getattr(arm_mod, "_doa3_wrapped", False):
        return arm_mod
    import numpy as np

    ArmRollUnsupported = arm_mod.ArmRollUnsupported
    from tools.doa2u_resources.deformation import joint_groups

    def derive_rules_doa3(source, cat, plan):
        by_bones = {}
        ordinary = {}
        for j in cat.joints:
            k = j["bone1"], j["bone2"]
            if k in by_bones and k in ((8, 0), (14, 0), (4, 8), (10, 14), (5, 24), (11, 25), (4, 28), (10, 29)):
                raise ArmRollUnsupported("Multiple arm joints use the same bone pair")
            by_bones[k] = j
        for oi, b in plan["ordinary"].items():
            if b in ordinary and b in (8, 14, 4, 10, 24, 25, 5, 11):
                raise ArmRollUnsupported("Multiple ordinary arm pieces use one frame")
            ordinary[b] = oi

        def vertices(oi):
            return np.array([p for p, n, uv in source.vertices(source.objects[oi].streams[0])])

        def fixed(j, other):
            stream = source.objects[j["object"]].streams[0]
            _, groups = joint_groups(cat.data, j, stream)
            if other:
                return np.array([p for weight, records in groups if weight == 16 for _, p, _ in records]).reshape(-1, 3)
            used = {offset // stream.stride for weight, records in groups for destinations, _, _ in records for _, offset in destinations}
            return np.array([p for i, p in enumerate(vertices(j["object"])) if i not in used]).reshape(-1, 3)

        rules = []
        for u, f, h, a, w, raw, aligned in [(8, 4, 5, 24, 28, 30, 26), (14, 10, 11, 25, 29, 31, 27)]:
            try:
                sh = by_bones.get((u, 0))
                elbow = by_bones.get((f, u))
                wrist_joint = by_bones.get((h, a)) or by_bones.get((h, f))
                wrist_oi = wrist_joint["object"] if wrist_joint is not None else ordinary[h]
                arm = ordinary[u]
                lower = by_bones[f, w]["object"] if (f, w) in by_bones else ordinary[f]
            except KeyError as exc:
                raise ArmRollUnsupported("Missing arm surface/frame " + str(exc)) from exc

            lower_parts = [lower] + ([ordinary[a]] if a in ordinary else [])
            for oi in [arm, *lower_parts]:
                obj = source.objects[oi]
                stream = obj.streams[0]
                values = np.array([(*p, *n) for p, n, uv in source.vertices(stream)])
                zero = set(np.where(np.linalg.norm(values[:, 3:6], axis=1) < 1e-12)[0])
                for face in source.faces(obj, stream)[0]:
                    if zero.intersection(face) and np.linalg.norm(np.cross(values[face[1], :3] - values[face[0], :3], values[face[2], :3] - values[face[0], :3])) > 1e-12:
                        raise ArmRollUnsupported("Zero source normal on a nondegenerate arm triangle")

            needed = [j for j in (sh, elbow, wrist_joint) if j] + ([by_bones[f, w]] if (f, w) in by_bones else [])
            if any(j["flags"] != 1 or j["object"] in plan["dynamic"] for j in needed):
                raise ArmRollUnsupported("Arm joint has an unsupported frame or dynamic owner")

            arm_rest = vertices(arm)
            bounds = []
            for points in (fixed(sh, False) if sh else None, fixed(elbow, True) if elbow else None):
                if points is None or not len(points):
                    bounds.append(None)
                    continue
                dists = np.linalg.norm(points[:, None] - arm_rest[None], axis=2)
                _, ix = np.where(dists < 1e-4)
                if not len(ix):
                    _, ix = np.where(dists < 1e-3)
                if not len(ix):
                    raise ArmRollUnsupported("No shared shoulder/upper-arm or elbow/upper-arm collar")
                bounds.append(arm_rest[ix, 0])

            direction = 1.0 if u == 8 else -1.0
            start = float((direction * bounds[0]).max()) * direction if bounds[0] is not None else float((direction * arm_rest[:, 0]).min()) * direction
            end = float((direction * bounds[1]).min()) * direction if bounds[1] is not None else float((direction * arm_rest[:, 0]).max()) * direction
            if abs(end - start) <= 0.01:
                raise ArmRollUnsupported("Upper-arm collars overlap or have no span")

            lower_rest = vertices(lower)
            if elbow:
                elb_pts = fixed(elbow, False)
                if not len(elb_pts):
                    lower_start = float((direction * lower_rest[:, 0]).min()) * direction
                else:
                    _, ix = np.where(np.linalg.norm(elb_pts[:, None] - lower_rest[None], axis=2) < 1e-4)
                    if not len(ix):
                        raise ArmRollUnsupported("No shared elbow/forearm collar")
                    lower_start = float((direction * lower_rest[ix, 0]).max()) * direction
            else:
                lower_start = float((direction * lower_rest[:, 0]).min()) * direction

            native_input = plan["ids"][arm] if arm in plan["dynamic"] else 0xFFFFFFFF
            rules.append(
                dict(
                    upper=u,
                    forearm=f,
                    raw=raw,
                    aligned=aligned,
                    shoulder=sh["object"] if sh else 0xFFFFFFFF,
                    elbow=elbow["object"] if elbow else 0xFFFFFFFF,
                    arm=arm,
                    lower=lower,
                    wrist=wrist_oi,
                    wrist_is_hand_ref=wrist_joint is None,
                    native_input=native_input,
                    upper_start=start,
                    upper_end=end,
                    lower_start=lower_start,
                    lower_parts=lower_parts,
                    lower_native_inputs=[plan["ids"][oi] if oi in plan["dynamic"] else 0xFFFFFFFF for oi in lower_parts],
                )
            )
        return rules

    def compile_whole_arm_doa3(build, spec):
        from doa2u_import_package import compile_package
        from tools.doa4_resources.formats import Xpr, Reader
        from tools.doa4_resources.character import Cat as TargetCat
        from tools.doa2u_resources.cli import digest, save
        from doa2u_native import Machine
        from doa3_resource_writer import append, rebuild, put
        from tools.doa2u_resources.surface_package import package

        formats_mod = importlib.import_module("tools.doa2u_resources.formats")
        Source = formats_mod.Xpr
        Cat = formats_mod.Cat
        asset = spec["source"]["asset"]
        target = spec["target"]["asset"]
        source = Source((build / "source" / (asset + "-resolved.xpr")).read_bytes())
        cat = Cat((build / "source" / (asset + ".cat")).read_bytes())
        layout = importlib.import_module("doa2u_layout").layout
        plan = layout(source, cat)
        rules = derive_rules_doa3(source, cat, plan)
        out = compile_package(build, {**spec, "upper_arm_frame": "aligned", "_whole_arm_package": True})
        report = json.loads((out / "package.json").read_text())
        machine = Machine()
        joints = {j["object"]: j for j in cat.joints}
        mappings = {r["source_object"]: r for r in report["source_surfaces"]}
        rows = {}
        extra_rows = []
        hand_ref_ois = {r["wrist"] for r in rules if r.get("wrist_is_hand_ref")}
        dim = struct.unpack("<I", machine.u.mem_read(0x6978E0 + 4 * spec["source"]["character"], 4))[0]

        def row(oi):
            if oi in joints:
                j = joints[oi]
                assert j["flags"] == 1
                return dict(source_object=oi, bone1=j["bone1"], bone2=j["bone2"], joint=j)
            if oi in plan["fitted"]:
                recipe = plan["fitted"][oi]["weighted_recipe"]
                b, p = {6: (6, 2), 7: (12, 2), 8: (7, 6), 9: (13, 12)}[recipe]
                return dict(
                    source_object=oi,
                    bone1=b,
                    bone2=p,
                    weighted_recipe=recipe,
                    parent_offset=struct.unpack("<3f", machine.u.mem_read(dim + b * 16, 12)),
                )
            b = plan["ordinary"][oi]
            return dict(source_object=oi, bone1=b, bone2=b)

        for rule in rules:
            for oi in [rule["shoulder"], rule["elbow"], rule["arm"], *rule["lower_parts"], rule["wrist"]]:
                if oi == 0xFFFFFFFF:
                    continue
                if oi not in mappings:
                    extra_rows.append(row(oi))
        for oi in mappings:
            rows[oi] = row(oi)
        for r in extra_rows:
            rows[r["source_object"]] = r

        tpr = (out / (target + ".tpr")).read_bytes()
        x = Xpr(tpr)
        reader = Reader(tpr)
        geos = reader.children(x.tagged("USER")[1].offset)
        infos = reader.children(x.tagged("USER")[2].offset)
        payload = bytearray(tpr[x.payload:])
        vbs = []
        replacements = {}
        extras = []
        redirects = {}
        next_virtual_target = 255
        rebound_extra_rows = []

        for r in extra_rows:
            oi = r["source_object"]
            if oi in hand_ref_ois:
                # Reference-only hand geometry for PrepareArmRoll wrist extents; leave rendered hand on MPV/MPP.
                while next_virtual_target in {m["target_object"] for m in mappings.values()}:
                    next_virtual_target -= 1
                v = np.array([(*p, *n, *uv) for p, n, uv in source.vertices(source.objects[oi].streams[0])], dtype=">f4")
                mappings[oi] = dict(source_object=oi, target_object=next_virtual_target, draw_bone=r["bone1"], vertices=len(v))
                next_virtual_target -= 1
                continue
            rebound_extra_rows.append(r)
            old_target = plan["ids"][oi]
            g = geos[old_target]
            decl = reader.children(g + reader.u32(g + 40))[0]
            geo = bytearray(tpr[g:g + reader.u32(g + 16)])
            info = bytearray(tpr[infos[old_target]:infos[old_target] + reader.u32(infos[old_target] + 16)])
            rel = decl - g
            stream = rel + reader.u32(decl)
            put(geo, rel + 16, 4)
            geo[rel + 84:rel + 96] = struct.pack(">HHIBBBB", 255, 0, 0xFFFFFFFF, 0, 0, 0, 0)
            put(geo, rel + 32, 1)
            put(geo, rel + 36, 0)
            put(geo, 56, 0)
            v = np.array([(*p, *n, *uv) for p, n, uv in source.vertices(source.objects[oi].streams[0])], dtype=">f4")
            put(geo, stream, len(x.tagged("VBUF")) + len(vbs))
            put(geo, stream + 4, 32)
            for _ in range(3):
                at = append(payload, v.tobytes(), 256)
                vbs.append(struct.pack(">5I", 0x10001, 0, 0xFFFF0000, at | 3, len(v) * 32 | 2))
            if oi in plan["dynamic"]:
                assert r["bone1"] in (8, 14, 4, 10, 24, 25)
                ti = len(geos) + len(extras)
                assert ti < 256
                put(geo, 52, ti)
                put(info, 52, ti)
                extras.append((geo, info))
                redirects[old_target] = ti
            else:
                ti = old_target
                replacements[ti] = (geo, info)
            mappings[oi] = dict(
                source_object=oi,
                target_object=ti,
                draw_bone={8: 26, 14: 27, 24: 4, 25: 10}.get(r["bone1"], r["bone1"]),
                vertices=len(v),
            )

        ibs = []
        if asset.lower() in _LEIFANG_BRAID_TIP_ASSETS and 1 in plan["ids"]:
            _double_leifang_braid_tip_strips(
                tpr, x, reader, geos, infos, plan["ids"][1], replacements, payload, ibs, append, put
            )

        candidate = rebuild(tpr, replacements, payload, [], vbs, ibs, extra_objects=extras)
        resource_hash = hashlib.sha256(candidate).digest()
        catdata = bytearray((out / (target + ".cat")).read_bytes())
        cursor = TargetCat(catdata).settings[0x200][0]
        draw_targets = {plan["ids"][r["source_object"]]: mappings[r["source_object"]] for r in rebound_extra_rows}
        changed = []
        while catdata[cursor]:
            op = catdata[cursor]
            count = (op >> 6) + 1
            if op in (0x90, 0x91) and catdata[cursor + 2] in draw_targets:
                m = draw_targets[catdata[cursor + 2]]
                catdata[cursor:cursor + 3] = bytes((0x90, m["draw_bone"], m["target_object"]))
                changed.append(cursor)
            cursor += count
        assert len(changed) >= len(rebound_extra_rows) and {m["target_object"] for m in draw_targets.values()} <= {catdata[i + 2] for i in changed}

        ordered = [rows[i] for i in sorted(rows)]
        ordered_map = [mappings[i] for i in sorted(rows)]
        old_live = (out / "doa2u-surface.bin").read_bytes()
        n, _sz = struct.unpack_from("<2I", old_live, 44)
        cur = 52
        for _ in range(n):
            cnt = struct.unpack_from("<I", old_live, cur + 16)[0]
            cur += 20 + 4 * cnt
        old_surface = old_live[cur:]
        version = old_surface[6]
        offset = 16 if version == ord("3") else 12
        n_alias = struct.unpack_from("<I", old_surface, offset)[0]
        aliases = list(struct.iter_unpack("<2I", old_surface[offset + 4:offset + 4 + n_alias * 8]))
        surface = package(source, cat, ordered, aliases, report["source_joint_frame_flags"] if report["source_forearm_frames"] else None)
        live = (
            b"D2LIVE2\0"
            + struct.pack("<I", len(candidate))
            + resource_hash
            + struct.pack("<2I", len(ordered_map), len(surface))
            + b"".join(struct.pack("<5I", m["source_object"], m["target_object"], m["draw_bone"], m["vertices"], 0) for m in ordered_map)
            + surface
        )
        roll_rules = [{k: v for k, v in r.items() if k != "wrist_is_hand_ref"} for r in rules]
        roll = b"D2ROLL2\0" + resource_hash + struct.pack("<I", 2)
        for r in roll_rules:
            roll += struct.pack(
                "<10I3fI",
                *[r[k] for k in ("upper", "forearm", "raw", "aligned", "shoulder", "elbow", "arm", "lower", "wrist", "native_input")],
                r["upper_start"],
                r["upper_end"],
                r["lower_start"],
                len(r["lower_parts"]),
            ) + b"".join(struct.pack("<2I", oi, ni) for oi, ni in zip(r["lower_parts"], r["lower_native_inputs"]))

        (out / (target + ".tpr")).write_bytes(candidate)
        (out / (target + ".cat")).write_bytes(catdata)
        (out / "doa2u-surface.bin").write_bytes(live)
        (out / "doa2u-arm-roll.bin").write_bytes(roll)
        for name in ("doa2u-chains.bin", "doa2u-head-chains.bin", "doa2u-grids.bin", "doa2u-accessories.bin"):
            path = out / name
            if path.exists():
                data_bytes = bytearray(path.read_bytes())
                data_bytes[8:40] = resource_hash
                path.write_bytes(data_bytes)
        manifest = json.loads((build / "body/manifest.json").read_text())
        parsed = Xpr(candidate)
        reader = Reader(candidate)
        geos_new = reader.children(parsed.tagged("USER")[1].offset)
        materials = []
        for obj in manifest["objects"]:
            targets = [obj["target_object"]] + ([redirects[obj["target_object"]]] if obj["target_object"] in redirects else [])
            for ti in targets:
                subs = reader.children(geos_new[ti])
                for i, m in enumerate(obj["materials"]):
                    if m.get("source_material_shader", 0):
                        materials.append((subs[i], m["source_material_shader"]))
        if materials:
            (out / "doa2u-materials.bin").write_bytes(
                b"D2MAT1\0\0" + resource_hash + struct.pack("<I", len(materials)) + b"".join(struct.pack("<2I", *m) for m in materials)
            )
        report.update(
            upper_arm_frame="whole_arm",
            source_surfaces=ordered_map,
            arm_roll=roll_rules,
            native_arm_render_redirects=redirects,
            source_materials=[dict(offset=o, kind=k) for o, k in materials],
            arm_frame_policy_scope="Full-arm render deformation. Native sleeve writers retain their original meshes; independent render copies consume their current positions/normals. Current-pose bounded roll with no accumulated turn history; wrist/hand unchanged.",
        )
        report["artifact_sha256"] = {p.name: digest(p) for p in out.iterdir() if p.is_file() and p.name != "package.json"}
        save(out / "package.json", report)
        print("Whole-arm roll:", len(ordered_map), "surfaces,", len(redirects), "independent native-sleeve render copies", flush=True)
        return out

    arm_mod.derive_rules = derive_rules_doa3
    arm_mod.compile_whole_arm = compile_whole_arm_doa3
    arm_mod._doa3_wrapped = True
    return arm_mod


def _wrap_soft_writer_module():
    """Extend `doa3_soft_writer.append_soft` to pack DOA3 Tag-5 `NormalProgram` (`pointers[3]`)."""
    soft_mod = importlib.import_module("doa3_soft_writer")
    if getattr(soft_mod, "_doa3_wrapped", False):
        return soft_mod

    import dataclasses
    orig_append_soft = soft_mod.append_soft
    soft_cls = soft_mod.SoftPoints

    def append_soft_doa3(block, cat, offset, bases, object_map):
        put = importlib.import_module("doa3_resource_writer").put
        normal_program = importlib.import_module("doa2u_normal_writer").normal_program
        c = soft_cls.read(cat, offset)
        p3 = c.pointers[3]
        if p3 is None:
            return orig_append_soft(block, cat, offset, bases, object_map)
        masked = dataclasses.replace(c, pointers=(*c.pointers[:3], None, *c.pointers[4:]))

        class _MaskedSoftPoints:
            @staticmethod
            def read(_cat, _offset):
                return masked

        soft_mod.SoftPoints = _MaskedSoftPoints
        try:
            row = orig_append_soft(block, cat, offset, bases, object_map)
        finally:
            soft_mod.SoftPoints = soft_cls
        np_off = normal_program(
            block,
            cat,
            p3,
            bases[c.bone],
            32,
            retained_positions=range(len(c.bind_points)),
        )
        put(block, row["record_offset"] + 0x28, np_off)
        row["normal_program"] = p3
        return row

    soft_mod.append_soft = append_soft_doa3
    soft_mod._doa3_wrapped = True
    return soft_mod


def _wrap_chain_bindings_module():
    """Extend `doa2u_chain_bindings.rigid_objects` and `doa2u_layout` for mode-4 chains and `-3` (`0xFFFD`)."""
    bind_mod = importlib.import_module("doa2u_chain_bindings")
    if getattr(bind_mod, "_doa3_wrapped", False):
        return bind_mod

    def rigid_objects_doa3(cat, chain, binding):
        if chain.mode not in (1, 3, 4):
            raise ValueError(f"Unsupported rigid chain mode {chain.mode}")
        pointer = binding[0]
        words = []
        objects = []
        for _ in range(chain.count):
            for _ in range(4096):
                word = struct.unpack_from("<H", cat.data, pointer)[0]
                pointer += 2
                if word == 0xFFFD:
                    words.append(word)
                    continue
                if ((chain.mode in (3, 4) and word & 0xF000) or (chain.mode == 1 and word & 0x7000)):
                    raise ValueError("Unsupported rigid draw flags")
                words.append(word)
                objects.append(word & 0xFFF)
                if not (word & 0x8000):
                    break
            else:
                raise ValueError("Unterminated rigid draw list")
        return words, objects

    bind_mod.rigid_objects = rigid_objects_doa3
    bind_mod._doa3_wrapped = True

    spec = importlib.util.find_spec("doa2u_layout")
    if spec is not None and spec.loader is not None and hasattr(spec.loader, "get_source"):
        src = spec.loader.get_source("doa2u_layout")
        if "elif kind>=0:" in src or "elif kind >= 0:" in src:
            patched_src = src.replace("elif kind>=0:", "elif kind>=0 or kind==-3:").replace(
                "elif kind >= 0:", "elif kind >= 0 or kind == -3:"
            )
            # Also mark secondary direct Tag-1 chain bindings (e.g. translucent hair shells) as dynamic.
            _alt_hook = (
                "            row.update(object=oi,bone=chain.bone,"
                "binding='direct' if kind==-2 else 'anchored' if kind==-1 else 'rigid')"
            )
            if _alt_hook in patched_src:
                patched_src = patched_src.replace(
                    _alt_hook,
                    "            for _ab in bindings(cat,chain)[1:]:\n"
                    "                _ak,_aoi=struct.unpack_from('<hH',cat.data,_ab[0])\n"
                    "                if _ak in (-2,-1):\n"
                    "                    dynamic.add(_aoi)\n"
                    "                    if _ak==-1:extras[_aoi]=chain.bone\n"
                    + _alt_hook,
                )
            layout_mod = importlib.import_module("doa2u_layout")
            if not getattr(layout_mod, "_doa3_wrapped", False):
                exec(compile(patched_src, "doa2u_layout.py", "exec", dont_inherit=True), layout_mod.__dict__)
                layout_mod._doa3_wrapped = True
    if "doa2u_layout" in sys.modules:
        sys.modules["doa2u_layout"].rigid_objects = rigid_objects_doa3
    return bind_mod


def _wrap_grid_writer_module():
    """Allow DOA3 `offset_mesh` grids whose `NormalProgram` reads `positions[i] == 0` seeded into grid scratch."""
    grid_mod = importlib.import_module("doa2u_grid_writer")
    if getattr(grid_mod, "_doa3_wrapped", False):
        return grid_mod

    orig_append_grid = grid_mod.append_grid
    norm_mod = importlib.import_module("doa2u_normal_writer")
    grid_cls = grid_mod.Grid

    def append_grid_doa3(block, cat, offset, ids):
        c = grid_cls.read(cat, offset)
        if not (c.offset_mesh and c.pointers[6]):
            return orig_append_grid(block, cat, offset, ids)
        orig_np = norm_mod.normal_program

        def _retained_normal_program(blk, ct, ptr, basis, stride=32, retained_positions=()):
            retained = range(c.columns * c.segments) if not retained_positions else retained_positions
            return orig_np(blk, ct, ptr, basis, stride, retained_positions=retained)

        norm_mod.normal_program = _retained_normal_program
        try:
            return orig_append_grid(block, cat, offset, ids)
        finally:
            norm_mod.normal_program = orig_np

    grid_mod.append_grid = append_grid_doa3
    grid_mod._doa3_wrapped = True
    return grid_mod


def _wrap_chain_writer_module():
    """Extend `doa2u_chain_writer.costume_physics` for DOA3 mode-3 direct, mode-4 rigid, and `0xFFFD` Tag-1 chains."""
    cw_mod = importlib.import_module("doa2u_chain_writer")
    if getattr(cw_mod, "_doa3_wrapped", False):
        return cw_mod

    import numpy as np
    from doa3_chain_writer import Chain, bindings, collider_values, collision_records, mapped_destinations
    from doa3_resource_writer import append, put

    def costume_physics_doa3(cat, ids, selected=None, include_soft=True, include_copies=True):
        cat.offsets = [0, cat.physics]
        entries = [
            e
            for e in cat.directory
            if e["tag"] in (0, 1, 2, 3, 5, 7, 8, 9, 12, 14, 250, 251)
            and (selected is None or e["offset"] in selected)
            and (e["tag"] != 5 or include_soft)
            and (e["tag"] != 250 or include_copies)
        ]
        block = bytearray((len(entries) + 1) * 8)
        block[-8] = 255
        rows = []
        bases = {i: np.eye(3) for i in range(256)}
        for index, e in enumerate(entries):
            tag_id = e["tag"]
            if tag_id == 2:
                append_grid = importlib.import_module("doa2u_grid_writer").append_grid
                row = append_grid(block, cat, e["offset"], ids)
                at = row["record_offset"]
            elif tag_id == 5:
                append_soft = importlib.import_module("doa3_soft_writer").append_soft
                row = append_soft(block, cat, e["offset"], bases, ids)
                at = row["record_offset"]
            elif tag_id == 250:
                o = e["offset"]
                flag, src, dst, res, ptr = struct.unpack_from("<4HI", cat.data, o)
                assert flag == 65535 and src in ids and dst in ids and res == 0
                p = cat.physics + ptr
                words = []
                while True:
                    source = struct.unpack_from("<I", cat.data, p)[0]
                    p += 4
                    words.append(source)
                    if source == 0xFFFFFFFF:
                        break
                    while True:
                        target = struct.unpack_from("<I", cat.data, p)[0]
                        p += 4
                        words.append(target)
                        if target == 0xFFFFFFFF or not (target & 1):
                            break
                at = append(block, struct.pack(">4HI", flag, ids[src], ids[dst], res, 0))
                put(block, at + 8, append(block, struct.pack(">" + str(len(words)) + "I", *words)))
                row = dict(
                    kind=250,
                    source_offset=o,
                    record_offset=at,
                    source_object=src,
                    target_object=ids[dst],
                    copy_words=len(words),
                )
            elif tag_id == 251:
                nw = importlib.import_module("doa2u_normal_writer")
                oi, pointer = nw.standalone(cat, e["offset"])
                at = append(block, struct.pack(">2HI", ids[oi], 0, 0))
                put(block, at + 4, nw.normal_program(block, cat, pointer, np.eye(3)))
                row = dict(
                    kind=251,
                    source_offset=e["offset"],
                    record_offset=at,
                    source_object=oi,
                    target_object=ids[oi],
                    normal_program=pointer,
                )
            elif tag_id in (0, 3, 7, 8, 9, 12, 14):
                append_accessory = importlib.import_module("doa2u_accessory_writer").append_accessory
                row = append_accessory(block, cat, tag_id, e["offset"], ids)
                at = row["record_offset"]
            else:
                c = Chain.read(cat, e["offset"])
                if c.mode not in (1, 3, 4):
                    raise ValueError(f"Unsupported chain mode {c.mode}")
                all_bindings = bindings(cat, c)
                binding = all_bindings[0]
                tag, oi = struct.unpack_from("<hH", cat.data, binding[0])
                raw = cat.data[c.source_offset:c.source_offset + 0x64]
                record = bytearray(raw[:4] + b"".join(raw[p:p + 4][::-1] for p in range(4, 0x64, 4)))
                if c.anchor_vertex_offset:
                    if c.anchor_vertex_offset % 32:
                        raise ValueError("Unsupported chain anchor stream offset")
                    record[2] = ids[raw[2]]
                record[0x48:] = bytes(0x1C)
                at = append(block, record)
                if tag in (-2, -1):
                    if c.mode not in (1, 3):
                        raise ValueError("Unverified direct chain mode")
                    groups, destinations, _ = mapped_destinations(cat, c, binding)
                    put(block, at + 0x4C, append(block, struct.pack(">hH", tag, ids[oi])))
                    offsets = b"".join(
                        b"".join(struct.pack(">4f", *v, 0.0) for v in group) + struct.pack(">4f", 999.0, 0.0, 0.0, 0.0)
                        for group in groups
                    )
                    put(block, at + 0x50, append(block, offsets))
                    mapping = []
                    for run in destinations:
                        if not run:
                            mapping.append(0xFFFFFFFF)
                        else:
                            mapping.extend(v | int(i < len(run) - 1) for i, v in enumerate(run))
                    put(block, at + 0x54, append(block, struct.pack(">" + str(len(mapping)) + "I", *mapping)))
                    if binding[4]:
                        normal_mod = importlib.import_module("doa2u_normal_writer")
                        prog = importlib.import_module("mesh_normals").NormalProgram.read(cat, binding[4])
                        retained = {s[0] for s in prog.seeds}
                        if prog.positions and prog.positions[0] == 0:
                            retained.add(0)
                        put(
                            block,
                            at + 0x5C,
                            normal_mod.normal_program(block, cat, binding[4], np.eye(3), retained_positions=retained),
                        )
                    count = sum(map(len, destinations))
                    mode = "direct" if tag == -2 else "anchored"
                else:
                    rigid_objects = importlib.import_module("doa2u_chain_bindings").rigid_objects
                    if tag < 0 and tag != -3:
                        raise ValueError("Unsupported rigid binding")
                    words, objects = rigid_objects(cat, c, binding)
                    oi = objects[0]
                    obj_iter = iter(objects)
                    mapped = [
                        0xFFFD if w == 0xFFFD else ((w & 0x8000) | ids[next(obj_iter)])
                        for w in words
                    ]
                    put(block, at + 0x4C, append(block, struct.pack(">" + str(len(mapped)) + "H", *mapped)))
                    count = 0
                    mode = "rigid"
                colliders = collision_records(cat, c.pointers[0])
                data = bytearray()
                for col in colliders:
                    data += bytes((col["bone"], col["shape"], *col["reserved"])) + struct.pack(">6f", *collider_values(col, bases))
                data += bytes((0, 255, 0, 0))
                put(block, at + 0x48, append(block, data))
                # Write DOA4 Tag-1 alternate binding block at record +0x60 (matches DOA2U alt_worker.py Fix 2b).
                alt_block_at = None
                alt_oi = None
                omitted_alt = False
                if len(all_bindings) == 2 and all_bindings[1][0] is not None:
                    ab = all_bindings[1]
                    atag, aoi = struct.unpack_from("<hH", cat.data, ab[0])
                    if atag in (-2, -1) and c.mode in (1, 3) and aoi in ids:
                        alt_groups, alt_dests, _ = mapped_destinations(cat, c, ab)
                        alt_pat_at = append(block, struct.pack(">hH", atag, ids[aoi]))
                        alt_offs = b"".join(
                            b"".join(struct.pack(">4f", *v, 0.0) for v in group) + struct.pack(">4f", 999.0, 0.0, 0.0, 0.0)
                            for group in alt_groups
                        )
                        alt_offs_at = append(block, alt_offs)
                        alt_map = []
                        for run in alt_dests:
                            if not run:
                                alt_map.append(0xFFFFFFFF)
                            else:
                                alt_map.extend(v | int(i < len(run) - 1) for i, v in enumerate(run))
                        alt_map_at = append(block, struct.pack(">" + str(len(alt_map)) + "I", *alt_map))
                        alt_norm_at = 0
                        if ab[4]:
                            normal_mod = importlib.import_module("doa2u_normal_writer")
                            prog = importlib.import_module("mesh_normals").NormalProgram.read(cat, ab[4])
                            retained = {s[0] for s in prog.seeds}
                            if prog.positions and prog.positions[0] == 0:
                                retained.add(0)
                            alt_norm_at = normal_mod.normal_program(
                                block, cat, ab[4], np.eye(3), retained_positions=retained
                            )
                        alt_block_at = append(block, struct.pack(">5I", alt_pat_at, alt_offs_at, alt_map_at, 0, alt_norm_at))
                        put(block, at + 0x60, alt_block_at)
                        alt_oi = aoi
                    else:
                        omitted_alt = True
                elif len(all_bindings) > 1:
                    omitted_alt = True
                row = dict(
                    kind=1,
                    source_offset=c.source_offset,
                    record_offset=at,
                    source_object=oi,
                    target_object=ids[oi],
                    count=c.count,
                    binding=mode,
                    destinations=count,
                    collider_bones=[v["bone"] for v in colliders],
                    omitted_alternate=omitted_alt,
                )
                if alt_block_at is not None:
                    row["alternate_object"] = alt_oi
                    row["alternate_target_object"] = ids[alt_oi]
                    row["alternate_block_offset"] = alt_block_at
                if mode == "rigid":
                    row["rigid_objects"] = objects
                    row["dormant_direct_payloads"] = [p for p in binding[1:] if p]
                if c.anchor_vertex_offset:
                    row["vertex_anchor"] = dict(
                        source_object=raw[2], target_object=record[2], offset=c.anchor_vertex_offset
                    )
            block[index * 8] = tag_id
            put(block, index * 8 + 4, at)
            rows.append(row)
        return bytes(block), rows

    cw_mod.costume_physics = costume_physics_doa3
    cw_mod._doa3_wrapped = True
    return cw_mod


def _sync_coplanar_pass8_sort_centers(replacements, *, max_center_delta=1e-4):
    """Sync `ObjInfo + 0x60` (+0x70) sort centers for coplanar Pass-8 transparent object pairs.

    DOA4 sorts Pass-8 transparent entries descending by camera-space Z of `ObjInfo + 0x60`
    (`sub_824F15B0`). Paired two-layer DOA3 hair (`OBJ 1` inner hair + `tag=3` outer hair shell,
    e.g. `kte00..02` `dy = +67.1 nm`, `gok00..04` `dx = -14.9 nm`) can differ by a few ULPs from
    AABB midpoint rounding, flipping their Pass-8 draw order on ~12.5% of frames as the head sways
    across float32 ULP boundaries. Copying the canonical lower-index center onto any Pass-8 twin
    within `max_center_delta` makes their sort keys bit-for-bit identical.
    """
    pass8 = []
    for ti in sorted(replacements):
        geo, info = replacements[ti]
        if len(info) < 124:
            continue
        if (struct.unpack_from(">I", info, 0x4C)[0] & 8) == 0:
            continue
        c_bytes = bytes(info[96:108])
        c = struct.unpack(">3f", c_bytes)
        pass8.append((ti, c_bytes, c))
    if len(pass8) < 2:
        return replacements

    patched = None
    canonical = {}
    for ti, c_bytes, c in pass8:
        match = None
        for ref_bytes, ref_c in canonical.values():
            if ref_bytes == c_bytes:
                match = ref_bytes
                break
            dx = c[0] - ref_c[0]
            dy = c[1] - ref_c[1]
            dz = c[2] - ref_c[2]
            if dx * dx + dy * dy + dz * dz < max_center_delta * max_center_delta:
                match = ref_bytes
                break
        if match is None:
            canonical[ti] = (c_bytes, c)
            continue
        if match != c_bytes:
            if patched is None:
                patched = dict(replacements)
            geo, info = patched[ti]
            new_info = bytearray(info)
            new_info[96:108] = match
            new_info[112:124] = match
            patched[ti] = (geo, bytes(new_info))
    return patched if patched is not None else replacements


def _wrap_resource_writer_module():
    """Wrap `doa3_resource_writer.rebuild` to sync coplanar Pass-8 hair sort centers."""
    rw_mod = importlib.import_module("doa3_resource_writer")
    if getattr(rw_mod, "_doa3_wrapped", False):
        return rw_mod

    orig_rebuild = rw_mod.rebuild

    def rebuild_doa3(target, replacements, payload, new_textures, new_vbs, new_ibs, *args, **kwargs):
        synced = _sync_coplanar_pass8_sort_centers(replacements)
        return orig_rebuild(target, synced, payload, new_textures, new_vbs, new_ibs, *args, **kwargs)

    rw_mod.rebuild = rebuild_doa3
    rw_mod._doa3_wrapped = True
    return rw_mod


def _isolate_cli(cli_mod, pivot=False):
    """Redirect `cli.script` to this worker `--step-mode` and allow DOA3/DOA4 cross-prefix recipes."""
    from doa3_importer.doa3_native import PREFIX_TO_CHAR

    orig_recipe = cli_mod.recipe

    def _doa3_recipe(path):
        value = json.loads(Path(path).read_text(encoding="utf-8"))
        src = value["source"]
        tgt = value["target"]
        src_pfx = src["asset"][:3].lower()
        if src_pfx not in PREFIX_TO_CHAR:
            raise ValueError(f"Unsupported DOA3 asset prefix: {src['asset']!r}")
        if PREFIX_TO_CHAR[src_pfx][1] != src["character"]:
            raise ValueError(f"Source asset {src['asset']!r} does not match DOA4 character {src['character']}")
        if src["character"] != tgt["character"]:
            raise ValueError("Only same-character conversion is supported")

        if src["asset"][:3] == tgt["asset"][:3]:
            return orig_recipe(path)

        # Normalize temporary asset prefix only for DOA2U `cli.recipe` prefix check, keeping real asset name.
        patched_value = copy.deepcopy(value)
        real_asset = src["asset"]
        patched_value["source"]["asset"] = tgt["asset"][:3] + real_asset[3:]
        tmp_path = Path(path)
        checked = None
        orig_read_text = Path.read_text

        def _fake_read_text(self, *args, **kwargs):
            if self == tmp_path:
                return json.dumps(patched_value)
            return orig_read_text(self, *args, **kwargs)

        try:
            Path.read_text = _fake_read_text
            checked = orig_recipe(tmp_path)
        finally:
            Path.read_text = orig_read_text
        checked["source"]["asset"] = real_asset
        return checked

    def _step_script(name, config, log, mode=None):
        step_name = Path(name).stem
        cmd = [sys.executable, "-X", "utf8", "-E", "-s", "-B", WORKER_PATH]
        if pivot:
            cmd.append("--pivot")
        cmd.extend(["--step-mode", "--step", step_name])
        if mode:
            cmd.append(mode)
        cli_mod.execute([*cmd, "--config", config], log)

    cli_mod.recipe = _doa3_recipe
    cli_mod.script = _step_script


def _install_shims(*, pivot=False):
    """Install DOA3 format, native machine, morph, material, and arm-roll shims."""
    from doa3_importer.doa3_formats import Doa3Cat, Doa3Xpr, Material, MeshObject, Stream, Texture, unpack, word

    formats_mod = importlib.import_module("tools.doa2u_resources.formats")
    formats_mod.Stream = Stream
    formats_mod.Material = Material
    formats_mod.MeshObject = MeshObject
    formats_mod.Texture = Texture
    formats_mod.unpack = unpack
    formats_mod.word = word
    formats_mod.Xpr = lambda data: _XprAdapter(Doa3Xpr(data))
    formats_mod.Cat = lambda data: _CatAdapter(Doa3Cat(data))

    morph_mod = importlib.import_module("tools.doa2u_resources.morph")
    morph_mod.Channel = _Channel
    morph_mod.channels = _channels
    morph_mod.scatter = _scatter
    morph_mod.requests = _requests

    materials_mod = importlib.import_module("tools.doa2u_resources.materials")
    materials_mod.plan = _materials_plan_doa3

    native_mod = importlib.import_module("doa2u_native")
    native_mod.Machine = _Doa3MachineShim

    _wrap_chain_bindings_module()
    _wrap_soft_writer_module()
    _wrap_grid_writer_module()
    _wrap_chain_writer_module()
    _wrap_resource_writer_module()
    _wrap_arm_roll_module()
    _wrap_import_package_module()

    cli_mod = importlib.import_module("tools.doa2u_resources.cli")
    _isolate_cli(cli_mod, pivot=pivot)
    return cli_mod


def _transform_collider_values(shape, values, rot):
    """Transform DOA3 bone-local collider bounds/axes into canonical `(new_shape, values)` in DOA4 coordinates."""
    import numpy as np

    r64 = rot.astype(np.float64)
    vals = list(values)
    if shape in (0, 1, 5):
        lo = r64 @ np.array([vals[0], vals[2], vals[4]], dtype=np.float64)
        hi = r64 @ np.array([vals[1], vals[3], vals[5]], dtype=np.float64)
        return shape, (
            float(min(lo[0], hi[0])),
            float(max(lo[0], hi[0])),
            float(min(lo[1], hi[1])),
            float(max(lo[1], hi[1])),
            float(min(lo[2], hi[2])),
            float(max(lo[2], hi[2])),
        )
    if shape in (2, 6):
        axis = int(vals[0])
        cross = _CROSS_PLANES[axis]
        a = np.zeros(3, dtype=np.float64)
        a[list(cross)] = vals[1:3]
        a[axis] = vals[4]
        b = a.copy()
        b[axis] = vals[5]
        a = r64 @ a
        b = r64 @ b
        new_axis = int(np.abs(r64[:, axis]).argmax())
        nc = _CROSS_PLANES[new_axis]
        return shape, (
            float(new_axis),
            float(a[nc[0]]),
            float(a[nc[1]]),
            float(vals[3]),
            float(min(a[new_axis], b[new_axis])),
            float(max(a[new_axis], b[new_axis])),
        )
    if shape == 7:
        # DOA3 shape 7 is a Z-axis tapered capsule `(cx, cy, r_lo, r_hi, z_lo, z_hi)`.
        # DOA4 `shape 7` is hardcoded Z-only; when Z maps to X or Y convert cleanly to uniform capsule `shape 2`.
        p_lo = r64 @ np.array([vals[0], vals[1], vals[4]], dtype=np.float64)
        p_hi = r64 @ np.array([vals[0], vals[1], vals[5]], dtype=np.float64)
        new_axis = int(np.abs(r64[:, 2]).argmax())
        if new_axis == 2:
            r_lo, r_hi = (vals[3], vals[2]) if p_lo[2] > p_hi[2] else (vals[2], vals[3])
            return 7, (
                float(p_lo[0]),
                float(p_lo[1]),
                float(r_lo),
                float(r_hi),
                float(min(p_lo[2], p_hi[2])),
                float(max(p_lo[2], p_hi[2])),
            )
        nc = _CROSS_PLANES[new_axis]
        return 2, (
            float(new_axis),
            float(p_lo[nc[0]]),
            float(p_lo[nc[1]]),
            float(0.5 * (vals[2] + vals[3])),
            float(min(p_lo[new_axis], p_hi[new_axis])),
            float(max(p_lo[new_axis], p_hi[new_axis])),
        )
    if shape == 3:
        p = r64 @ np.array(vals[:3], dtype=np.float64)
        return shape, (float(p[0]), float(p[1]), float(p[2]), float(vals[3]), float(vals[4]), float(vals[5]))
    if shape == 4:
        p = r64 @ np.array(vals[:3], dtype=np.float64)
        radii = np.abs(r64) @ np.array(vals[3:6], dtype=np.float64)
        return shape, (float(p[0]), float(p[1]), float(p[2]), float(radii[0]), float(radii[1]), float(radii[2]))
    raise ValueError(f"Unsupported rotated collider shape {shape}")


def _orient_col_matrix(direction):
    """Return 3x3 column-vector rotation matrix matching `chain_mesh.orient(IDENTITY, direction)`."""
    import numpy as np
    from chain_mesh import IDENTITY, orient

    m = np.array(orient(IDENTITY, [float(v) for v in direction]), dtype=np.float64).reshape(4, 4)
    return m[:3, :3].T


def _direct_chain_twist(bone, rot, pose_mats=None):
    """Return 3x3 correction matrix `Q_grav = R4(rb @ d)^T @ rb @ R3(d)` compensating Euler twist on rotated bones."""
    import numpy as np

    if pose_mats is not None and 0 <= bone < len(pose_mats):
        wm3 = np.array(pose_mats[bone], dtype=np.float64).reshape(4, 4)
        d_grav = wm3[:3, :3] @ np.array([0.0, -1.0, 0.0], dtype=np.float64)
    else:
        d_grav = np.array(_FALLBACK_DIRECT_GRAV.get(bone, (0.0, -1.0, 0.0)), dtype=np.float64)
    norm = float(np.linalg.norm(d_grav))
    if norm < 1e-6:
        return rot.astype(np.float64)
    d_grav = d_grav / norm
    r64 = rot.astype(np.float64)
    return _orient_col_matrix(r64 @ d_grav).T @ r64 @ _orient_col_matrix(d_grav)


def _rotate_normal_seeds(cb, cat, pointer, rot, seen_ptrs):
    """Rotate `NormalProgram` initial vertex seed vectors in place."""
    from mesh_normals import NormalProgram

    if not pointer or pointer in seen_ptrs:
        return
    seen_ptrs.add(pointer)
    cat.offsets = [0, cat.physics]
    prog = NormalProgram.read(cat, pointer)
    p = prog.pointers[1]
    if not p:
        return
    for _ in prog.seeds:
        idx = struct.unpack_from("<H", cb, p)[0]
        if idx == 0xFFFF:
            break
        v = struct.unpack_from("<3f", cb, p + 4)
        import numpy as np

        nv = rot.astype(np.float64) @ np.array(v, dtype=np.float64)
        struct.pack_into("<3f", cb, p + 4, float(nv[0]), float(nv[1]), float(nv[2]))
        p += 20


def _rotate_offset_groups(cb, pointer, n_groups, rot, seen_ptrs):
    """Rotate `offset_groups` 3-float offset entries terminated by sentinel `999.`."""
    import numpy as np

    if not pointer or pointer in seen_ptrs:
        return
    seen_ptrs.add(pointer)
    r64 = rot.astype(np.float64)
    p = pointer
    for _ in range(n_groups):
        while True:
            x, y, z = struct.unpack_from("<3f", cb, p)
            if x == 999.0:
                p += 16
                break
            nv = r64 @ np.array([x, y, z], dtype=np.float64)
            struct.pack_into("<3f", cb, p, float(nv[0]), float(nv[1]), float(nv[2]))
            p += 16


def _normalize_eye_specular_power(xb, xpr, cat, default_power=50.0):
    """Restore cornea specular exponent on DOA3 `op1[2]` eye objects whose `D3DMATERIAL8.Power == 0.0`.

    In DOA3, 11 of 17 characters leave `shader_mode == 4` and `Power == 0.0` on eye meshes while
    authoring glossy eye specular RGB (`0.6..1.0`); DOA3's `kas00` `op3` override and DOA2U eyes
    use `Power = 40..60` (sharp cornea catchlight). Setting `50.0` at `mat+0x64` prevents DOA4's
    `pow(NdotH, 0.0) == 1.0` full-eyeball white glow while keeping natural eye catchlights.
    """
    eye_objs = {oi for oi in (cat.op1_buffers.get(2) or ()) if oi >= 0}
    if not eye_objs:
        return
    for obj in xpr.objects:
        if obj.index not in eye_objs:
            continue
        for mat in obj.materials:
            if len(mat.colors) >= 17 and mat.colors[16] <= 0.0 and any(c > 0.0 for c in mat.colors[8:11]):
                struct.pack_into("<f", xb, mat.offset + 0x64, float(default_power))


def _normalize_doa3_material_colors(
    xb,
    xpr,
    cat,
    *,
    default_eye_power=50.0,
    specular_scale=_DOA3_SPECULAR_SCALE,
):
    """Normalize DOA3 `0x04C1A0` bound material colors for DOA4's ~2x brighter lighting.

    - Restores `Power = 50.0` on `op1[2]` eye materials with `Power <= 0.0`.
    - Snaps near-1.0 rounding opacity (`>= 0.999`, e.g. `gen01`/`gok01`/`lei04`) back to exact `1.0`.
    - Clamps over-bright `ambient` RGB (`> 1.0`, e.g. Christie `1.30`) to `1.0` matching DOA2U.
    - Scales non-eye `specular` RGB by `0.5` (matching `diffuse_scale = 0.5`) to eliminate plastic/oily
      sheen on DOA3 skin while preserving crisp eye catchlights.
    """
    _normalize_eye_specular_power(xb, xpr, cat, default_power=default_eye_power)
    eye_objs = {oi for oi in (cat.op1_buffers.get(2) or ()) if oi >= 0}
    for obj in xpr.objects:
        is_eye = obj.index in eye_objs
        for mat in obj.materials:
            if len(mat.colors) < 17:
                continue
            cols = list(struct.unpack_from("<17f", xb, mat.offset + 0x24))
            changed = False
            if _NEAR_ONE_OPACITY <= cols[3] < 1.0:
                cols[3] = 1.0
                changed = True
            for i in (4, 5, 6):
                if cols[i] > 1.0:
                    cols[i] = 1.0
                    changed = True
            if not is_eye:
                tflags = getattr(mat, "texture_flags", None)
                is_stage0_envmap = bool(tflags and ((tflags[0][1] >> 24) & 0xFF) != 0)
                if is_stage0_envmap:
                    # DOA3 stage-0 `coordgen != 0` materials use fixed-function sphere-mapped chrome envmaps
                    # (`zac02` alien suit authored `spec=0.01..0.32, pow=20..30`). Skip the 0.5x specular
                    # halving and boost near-zero-specular chrome into DOA4's metallic Phong range
                    # (matching DOA2U `zac02`: `spec=8.99, pow=50.0`).
                    if cols[16] > 0.0 and max(cols[8], cols[9], cols[10]) < _DOA3_CHROME_SPEC_FLOOR:
                        cols[8] = _DOA3_CHROME_SPEC_TARGET
                        cols[9] = _DOA3_CHROME_SPEC_TARGET
                        cols[10] = _DOA3_CHROME_SPEC_TARGET
                        if cols[16] < _DOA3_CHROME_POWER_MIN:
                            cols[16] = _DOA3_CHROME_POWER_MIN
                        changed = True
                elif specular_scale != 1.0:
                    for i in (8, 9, 10):
                        if cols[i] != 0.0:
                            cols[i] = float(cols[i] * specular_scale)
                            changed = True
            if changed:
                struct.pack_into("<17f", xb, mat.offset + 0x24, *cols)


def _normalize_tag1_extra_frame_bone(cb, cat):
    """Remap DOA3 `Tag 1` extra-frame sentinel `bone == 255` (`0xFF`) to DOA4 extra-frame 0 (`128`/`0x80`).

    DOA3 `gen01` encodes bamboo-hat tassel/finial chains as `bone=0xFF` (attached to the preceding Tag-0
    accessory frame); DOA4's `Tag 1` evaluator (`sub_82338754`) expects `bone=128` (`(bone-64)*64 = 0x1000`)
    and reads 8 KB out of bounds on `0xFF`.
    """
    for e in cat.directory:
        if e["tag"] == 1:
            o = e["offset"]
            if o + 4 <= len(cb) and cb[o + 1] == 0xFF:
                cb[o + 1] = 128


def _apply_asset_head_offset(xb, cb, xpr, cat, asset):
    """Apply per-asset local-space vertex shift to bone-1 head meshes (`op1[1][1]` and `op1[7][1]`).

    Also shifts any active bone-1 `LNK\\0` morph position `base` blocks so facial morphs stay aligned.
    """
    offset = _ASSET_HEAD_LOCAL_OFFSETS.get((asset or "").lower())
    if offset is None:
        return
    head_objs = set()
    for buf_key in (1, 7):
        buf = cat.op1_buffers.get(buf_key) or ()
        if len(buf) > 1 and buf[1] >= 0:
            head_objs.add(buf[1])
    if not head_objs:
        return
    dx, dy, dz = offset
    for obj in xpr.objects:
        if obj.index not in head_objs or not obj.streams:
            continue
        st = obj.streams[0]
        stride = st.stride
        for vi in range(st.count):
            at = st.vertex_offset + vi * stride
            x, y, z = struct.unpack_from("<3f", xb, at)
            struct.pack_into("<3f", xb, at, x + dx, y + dy, z + dz)
    if cb is not None and getattr(cat, "has_lnk", False) and getattr(cat, "morph", 0):
        lnk_base = cat.morph + 0x20
        if lnk_base + 40 <= len(cb):
            ptrs = struct.unpack_from("<10i", cb, lnk_base)
            qdx = round(dx / _MORPH_SCALE)
            qdy = round(dy / _MORPH_SCALE)
            qdz = round(dz / _MORPH_SCALE)
            for _, pos_slot, _, bone_idx in _LNK_SLOTS:
                if bone_idx != 1 or ptrs[pos_slot] <= 0:
                    continue
                pos_blk = lnk_base + ptrs[pos_slot]
                _, map_rel, base_rel = struct.unpack_from("<3I", cb, pos_blk)
                groups, _, _ = _read_lnk_run_map(cb, pos_blk + map_rel)
                base_off = pos_blk + base_rel
                for gi in range(len(groups)):
                    bx, by, bz = struct.unpack_from("<3h", cb, base_off + gi * 6)
                    nx = max(-32768, min(32767, bx + qdx))
                    ny = max(-32768, min(32767, by + qdy))
                    nz = max(-32768, min(32767, bz + qdz))
                    struct.pack_into("<3h", cb, base_off + gi * 6, nx, ny, nz)


def _append_collider_list(cb, cat_physics, records):
    """Append a 16-byte-aligned DOA3 collider list (`28 B/rec + 00 ff terminator`) to `cb` and return physics-relative offset."""
    if len(cb) & 15:
        cb.extend(bytes(16 - (len(cb) & 15)))
    off = len(cb)
    for bone, shape, vals in records:
        cb.extend(struct.pack("<4B6f", bone, shape, 0, 0, *vals))
    cb.extend(struct.pack("<4B6f", 0, 0xFF, 0, 0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0))
    return off - cat_physics


def _apply_asset_hair_collider_polish(cb, cat, asset):
    """Apply natural Hitomi DOA3 hair physics/collider fixes (`kor07` DOA2U match; `kor09`/`kor10` jacket collar/hood)."""
    cfg = _ASSET_HAIR_COLLIDER_POLISH.get((asset or "").lower())
    if cfg is None:
        return
    from doa2u_chain_writer import Chain, collision_records

    seen_ptrs = set()
    replace_tables = cfg.get("replace_long_colliders")
    replaced_offs = {}
    front_cfg = cfg.get("front")
    side_cfg = cfg.get("side")
    back_cfg = cfg.get("back")
    for e in cat.directory:
        if e["tag"] != 1:
            continue
        o = e["offset"]
        if o + 0x64 > len(cb) or cb[o + 3] == 0:
            continue
        ch = Chain.read(cat, o)
        if ch.bone != 1:
            continue
        if ch.count >= 9:
            is_front = ch.anchor[2] > 0.05
            if cfg.get("fix_gravity_rest"):
                # Match DOA2U `kor07` / standard DOA3 Hitomi long-strand physics (`gravity=0.007`,
                # `rest=(+-0.003, -0.036, -0.001)`, `rest_decay=0.4/0.6`, `alignment=0.0`).
                sx = -0.003 if ch.anchor[0] >= 0.0 else 0.003
                is_front_right = ch.anchor[0] < 0.0 and is_front
                struct.pack_into("<f", cb, o + 0x08, 0.007)
                struct.pack_into("<3f", cb, o + 0x24, sx, -0.036, -0.001)
                struct.pack_into("<f", cb, o + 0x34, 0.6 if is_front_right else 0.4)
                struct.pack_into("<f", cb, o + 0x38, 0.0)
            if replace_tables is not None:
                key = "front" if is_front else ("side_l" if ch.anchor[0] >= 0.0 else "side_r")
                if key not in replaced_offs:
                    replaced_offs[key] = _append_collider_list(cb, cat.physics, replace_tables[key])
                struct.pack_into("<I", cb, o + 0x48, replaced_offs[key])
                continue
            box_cfg = front_cfg if is_front else side_cfg
            if box_cfg is None:
                continue
        elif ch.count == 6 and ch.anchor[2] < 0.0 and back_cfg is not None:
            box_cfg = back_cfg
        else:
            continue
        ptr = ch.pointers[0]
        if ptr and ptr not in seen_ptrs:
            seen_ptrs.add(ptr)
            for col in collision_records(cat, ptr):
                if col["bone"] == 0 and col["shape"] == 1:
                    v = list(col["values"])
                    if "xmin" in box_cfg:
                        v[0] = min(v[0], box_cfg["xmin"])
                    if "xmax" in box_cfg:
                        v[1] = max(v[1], box_cfg["xmax"])
                    if "ymin" in box_cfg:
                        v[2] = min(v[2], box_cfg["ymin"])
                    if "ymax" in box_cfg:
                        v[3] = max(v[3], box_cfg["ymax"])
                    if "zmin" in box_cfg:
                        v[4] = min(v[4], box_cfg["zmin"])
                    if "zmax" in box_cfg:
                        v[5] = max(v[5], box_cfg["zmax"])
                    struct.pack_into("<6f", cb, col["offset"] + 4, *v)


def _materialize_bone2_seam_copies(xb, cb, xpr, cat):
    """Materialize DOA3 `flags & 0x20` (`bone2` copied-seam) tables into explicit `weight == 16` spline groups.

    Must run AFTER `xb` object vertices have been rotated into DOA4 bone-local space so copied `(pos, nrm)`
    are already in canonical `bone2`-local coordinates. Prepends `weight == 16` ahead of existing `< 16`
    groups because `deformation.joint_groups()` initializes `last = 16` and only updates `last` when
    `weight < 16`.
    """
    for j in cat.joints:
        if not (j["flags"] & 0x20):
            continue
        c32_rel = struct.unpack_from("<I", cb, j["offset"] + 16)[0]
        if not c32_rel:
            continue
        q = cat.joint + c32_rel
        src_obj = struct.unpack_from("<I", cb, q)[0]
        q += 4
        if not (0 <= src_obj < len(xpr.objects)) or not xpr.objects[src_obj].streams:
            continue
        src_stream = next(s for s in xpr.objects[src_obj].streams if s.slot == 0)
        dst_stream = next(s for s in xpr.objects[j["object"]].streams if s.slot == 0)

        c32_recs = []
        while True:
            off_v = struct.unpack_from("<I", cb, q)[0]
            q += 4
            if off_v == 0xFFFFFFFF:
                break
            pos_only = bool(off_v & 1)
            src_byte = off_v & ~1
            targets = []
            while True:
                t = struct.unpack_from("<I", cb, q)[0]
                q += 4
                if t == 0xFFFFFFFF:
                    break
                targets.append(t)
            if not targets:
                continue
            p = struct.unpack_from("<3f", xb, src_stream.vertex_offset + src_byte)
            if pos_only:
                n = struct.unpack_from("<3f", xb, dst_stream.vertex_offset + targets[0] + 12)
            else:
                n = struct.unpack_from("<3f", xb, src_stream.vertex_offset + src_byte + 12)
            c32_recs.append((targets, p, n))
        if not c32_recs:
            continue

        p_cur = j["pattern"]
        first_w = struct.unpack_from("<I", cb, p_cur)[0]
        if first_w == 16:
            continue
        n_existing_recs = 0
        while True:
            w = struct.unpack_from("<I", cb, p_cur)[0]
            p_cur += 4
            if not w:
                break
            while True:
                if struct.unpack_from("<I", cb, p_cur)[0] == 0xFFFFFFFF:
                    p_cur += 4
                    break
                while struct.unpack_from("<I", cb, p_cur)[0] != 0xFFFFFFFF:
                    p_cur += 4
                p_cur += 4
                n_existing_recs += 1
        pat_end = p_cur

        existing_hdr = bytes(cb[j["vertices"]:j["vertices"] + 160])
        existing_recs = bytes(cb[j["vertices"] + 160:j["vertices"] + 160 + n_existing_recs * 32])
        existing_pat = bytes(cb[j["pattern"]:pat_end])

        if len(cb) & 15:
            cb.extend(bytes(16 - (len(cb) & 15)))
        new_verts_off = len(cb)
        cb.extend(existing_hdr)
        for _, p, n in c32_recs:
            cb.extend(struct.pack("<3fI3fI", p[0], p[1], p[2], 0, n[0], n[1], n[2], 0))
        cb.extend(existing_recs)

        if len(cb) & 15:
            cb.extend(bytes(16 - (len(cb) & 15)))
        new_pat_off = len(cb)
        cb.extend(struct.pack("<I", 16))
        for targets, _, _ in c32_recs:
            cb.extend(struct.pack(f"<{len(targets)}I", *targets))
            cb.extend(struct.pack("<I", 0xFFFFFFFF))
        cb.extend(struct.pack("<I", 0xFFFFFFFF))
        cb.extend(existing_pat)

        struct.pack_into("<2I", cb, j["offset"], new_pat_off - cat.joint, new_verts_off - cat.joint)
        cb[j["offset"] + 11] &= ~0x20
        struct.pack_into("<I", cb, j["offset"] + 16, 0)



def _dxt1_rgb565_to_rgb888(c565):
    """Expand uint16 RGB565 array to float32 `(..., 3)` in `[0, 255]` matching Xbox DXT1 decode."""
    import numpy as np

    r = ((c565 >> 11) & 31).astype(np.int32)
    g = ((c565 >> 5) & 63).astype(np.int32)
    b = (c565 & 31).astype(np.int32)
    r8 = (r << 3) | (r >> 2)
    g8 = (g << 2) | (g >> 4)
    b8 = (b << 3) | (b >> 2)
    return np.stack([r8, g8, b8], axis=-1).astype(np.float32)


def _dxt1_rgb888_to_rgb565(rgb):
    """Quantize `(..., 3)` float32 RGB in `[0, 255]` to uint16 RGB565."""
    import numpy as np

    r = np.clip(np.round(rgb[..., 0] * (31.0 / 255.0)), 0, 31).astype(np.uint16)
    g = np.clip(np.round(rgb[..., 1] * (63.0 / 255.0)), 0, 63).astype(np.uint16)
    b = np.clip(np.round(rgb[..., 2] * (31.0 / 255.0)), 0, 31).astype(np.uint16)
    return (r << 11) | (g << 5) | b


def _decode_dxt1_rgba(raw, width, height):
    """Decode opaque/1-bit-alpha DXT1 bytes into a `(height, width, 4)` uint8 RGBA NumPy array."""
    import numpy as np

    bw = (width + 3) // 4
    bh = (height + 3) // 4
    dt = np.dtype([("c0", "<u2"), ("c1", "<u2"), ("bits", "<u4")])
    blks = np.frombuffer(raw, dtype=dt, count=bw * bh)
    c0 = blks["c0"]
    c1 = blks["c1"]
    bits = blks["bits"]

    p0 = _dxt1_rgb565_to_rgb888(c0)
    p1 = _dxt1_rgb565_to_rgb888(c1)
    opaque = (c0 > c1)[:, None]
    p2 = np.where(opaque, np.floor((2.0 * p0 + p1 + 1.0) / 3.0), np.floor((p0 + p1) * 0.5))
    p3 = np.where(opaque, np.floor((p0 + 2.0 * p1 + 1.0) / 3.0), 0.0)
    a3 = np.where(c0 > c1, np.float32(255.0), np.float32(0.0))

    pal = np.empty((bw * bh, 4, 4), dtype=np.uint8)
    pal[:, 0, :3] = p0.astype(np.uint8)
    pal[:, 1, :3] = p1.astype(np.uint8)
    pal[:, 2, :3] = p2.astype(np.uint8)
    pal[:, 3, :3] = p3.astype(np.uint8)
    pal[:, 0:3, 3] = 255
    pal[:, 3, 3] = a3.astype(np.uint8)

    shifts = (np.arange(16, dtype=np.uint32) * 2)[None, :]
    idx = (bits[:, None] >> shifts) & np.uint32(3)
    pixels = pal[np.arange(bw * bh)[:, None], idx]
    img = pixels.reshape(bh, bw, 4, 4, 4).transpose(0, 2, 1, 3, 4).reshape(bh * 4, bw * 4, 4)
    return img[:height, :width].copy()


def _encode_dxt1_blocks(blocks_rgb):
    """Deterministically encode `(N, 16, 3)` float32 RGB blocks in `[0, 255]` to opaque 4-color DXT1."""
    import numpy as np

    n = blocks_rgb.shape[0]
    if n == 0:
        return b""

    mean = blocks_rgb.mean(axis=1, keepdims=True)
    centered = blocks_rgb - mean
    axis = blocks_rgb.max(axis=1) - blocks_rgb.min(axis=1)
    norm = np.linalg.norm(axis, axis=1, keepdims=True)
    cov = np.einsum("npi,npj->nij", centered, centered)
    v = np.where(norm > 1e-4, axis / np.maximum(norm, 1e-4), np.array([[1.0, 1.0, 1.0]], dtype=np.float32))
    for _ in range(4):
        v_next = np.einsum("nij,nj->ni", cov, v)
        vn = np.linalg.norm(v_next, axis=1, keepdims=True)
        v = np.where(vn > 1e-6, v_next / np.maximum(vn, 1e-6), v)

    proj = np.einsum("npi,ni->np", centered, v)
    idx_n = np.arange(n)
    ep0 = blocks_rgb[idx_n, np.argmax(proj, axis=1)].copy()
    ep1 = blocks_rgb[idx_n, np.argmin(proj, axis=1)].copy()
    inset = (ep0 - ep1) * (1.0 / 16.0)
    ep0 = np.clip(ep0 - inset, 0.0, 255.0)
    ep1 = np.clip(ep1 + inset, 0.0, 255.0)

    weights = np.array([1.0, 0.0, 2.0 / 3.0, 1.0 / 3.0], dtype=np.float32)
    for _ in range(3):
        c0_16 = _dxt1_rgb888_to_rgb565(ep0)
        c1_16 = _dxt1_rgb888_to_rgb565(ep1)
        swap = c0_16 < c1_16
        c0_16, c1_16 = np.where(swap, c1_16, c0_16), np.where(swap, c0_16, c1_16)
        p0 = _dxt1_rgb565_to_rgb888(c0_16)
        p1 = _dxt1_rgb565_to_rgb888(c1_16)
        pal = np.stack([p0, p1, (2.0 * p0 + p1) / 3.0, (p0 + 2.0 * p1) / 3.0], axis=1)
        diff = blocks_rgb[:, :, None, :] - pal[:, None, :, :]
        best = np.argmin((diff * diff).sum(axis=-1), axis=-1)

        a = weights[best]
        b = 1.0 - a
        aa = (a * a).sum(axis=1)
        bb = (b * b).sum(axis=1)
        ab = (a * b).sum(axis=1)
        det = aa * bb - ab * ab
        ax = np.einsum("np,npc->nc", a, blocks_rgb)
        bx = np.einsum("np,npc->nc", b, blocks_rgb)
        valid = det > 1e-4
        det_safe = np.where(valid, det, 1.0)[:, None]
        ep0 = np.where(valid[:, None], np.clip((bb[:, None] * ax - ab[:, None] * bx) / det_safe, 0.0, 255.0), ep0)
        ep1 = np.where(valid[:, None], np.clip((aa[:, None] * bx - ab[:, None] * ax) / det_safe, 0.0, 255.0), ep1)

    c0_16 = _dxt1_rgb888_to_rgb565(ep0)
    c1_16 = _dxt1_rgb888_to_rgb565(ep1)
    swap = c0_16 < c1_16
    c0_16, c1_16 = np.where(swap, c1_16, c0_16), np.where(swap, c0_16, c1_16)
    eq = c0_16 == c1_16
    p0 = _dxt1_rgb565_to_rgb888(c0_16)
    p1 = _dxt1_rgb565_to_rgb888(c1_16)
    pal = np.stack([p0, p1, (2.0 * p0 + p1) / 3.0, (p0 + 2.0 * p1) / 3.0], axis=1)
    diff = blocks_rgb[:, :, None, :] - pal[:, None, :, :]
    best = np.argmin((diff * diff).sum(axis=-1), axis=-1).astype(np.uint32)
    best = np.where(eq[:, None], np.uint32(0), best)

    shifts = (np.arange(16, dtype=np.uint32) * 2)[None, :]
    bits = np.bitwise_or.reduce(best << shifts, axis=1)
    out = np.empty((n,), dtype=np.dtype([("c0", "<u2"), ("c1", "<u2"), ("bits", "<u4")]))
    out["c0"] = c0_16
    out["c1"] = c1_16
    out["bits"] = bits
    return out.tobytes()


def _encode_dxt1_level(rgba_u8, orig_dxt1_bytes=None, touched_mask=None):
    """Encode one RGBA mip level to DXT1, preserving untouched 4x4 blocks verbatim when supplied."""
    import numpy as np

    h, w = rgba_u8.shape[:2]
    bw, bh = (w + 3) // 4, (h + 3) // 4
    pw, ph = bw * 4, bh * 4
    rgb = np.zeros((ph, pw, 3), dtype=np.float32)
    rgb[:h, :w] = rgba_u8[:, :, :3]
    if pw > w:
        rgb[:h, w:] = rgb[:h, w - 1:w]
    if ph > h:
        rgb[h:, :] = rgb[h - 1:h, :]
    blocks = rgb.reshape(bh, 4, bw, 4, 3).transpose(0, 2, 1, 3, 4).reshape(bh * bw, 16, 3)

    if orig_dxt1_bytes is None or touched_mask is None:
        return _encode_dxt1_blocks(blocks)

    tmask = np.zeros((ph, pw), dtype=bool)
    tmask[:h, :w] = touched_mask
    blk_touched = tmask.reshape(bh, 4, bw, 4).any(axis=(1, 3)).reshape(bh * bw)
    if blk_touched.all():
        return _encode_dxt1_blocks(blocks)
    out = bytearray(orig_dxt1_bytes)
    dirty_idx = np.nonzero(blk_touched)[0]
    if len(dirty_idx) > 0:
        encoded = _encode_dxt1_blocks(blocks[dirty_idx])
        for k, bi in enumerate(dirty_idx):
            out[bi * 8:bi * 8 + 8] = encoded[k * 8:k * 8 + 8]
    return bytes(out)


def _write_dxt1_with_mipmaps(xb, tex, rgba_u8, touched_mask):
    """Write modified level-0 RGBA and cleanly regenerated mipmaps back into `xb` at `tex.data_offset`."""
    import numpy as np

    at = tex.data_offset
    w, h = tex.width, tex.height
    try:
        from PIL import Image
    except ImportError:
        Image = None

    for level in range(tex.mipmaps):
        lw, lh = max(1, w >> level), max(1, h >> level)
        byte_len = ((lw + 3) // 4) * ((lh + 3) // 4) * 8
        if level == 0:
            orig_bytes = bytes(xb[at:at + byte_len])
            enc = _encode_dxt1_level(rgba_u8, orig_dxt1_bytes=orig_bytes, touched_mask=touched_mask)
        else:
            if Image is not None:
                resample = getattr(getattr(Image, "Resampling", Image), "LANCZOS")
                mip_arr = np.asarray(Image.fromarray(rgba_u8, "RGBA").resize((lw, lh), resample), dtype=np.uint8)
            else:
                step_y = max(1, h // lh)
                step_x = max(1, w // lw)
                mip_arr = (
                    rgba_u8[:lh * step_y, :lw * step_x]
                    .reshape(lh, step_y, lw, step_x, 4)
                    .mean(axis=(1, 3))
                    .round()
                    .astype(np.uint8)
                )
            enc = _encode_dxt1_level(mip_arr)
        xb[at:at + byte_len] = enc
        at += byte_len


def _apply_kas10_modesty_texture(xb, xpr):
    """Paint deterministic matte warm beige pasties and panties onto DOA3 `kas10` torso textures.

    DOA3 `kas10` maps the torso (`obj[1]` chest, `obj[41]` waist, `obj[6]` pelvis, `obj[24]` neck)
    onto two 128x256 DXT1 textures: `tex[23]` (front) and `tex[22]` (back).
    - Pasties center on the exact 15-valence nipple poles (`vi=44` at `(22.8, 76.4)` and `vi=4` at
      `(104.2, 77.4)` on `tex[23]`).
    - Panties wrap seamlessly across the front/back hip side seams (`y=178.0` waistband, `y=197.0`
      outer leg opening) and crotch gusset (`y=254..255`).
    """
    import numpy as np

    if len(xpr.textures) <= 23:
        return
    tex_back = xpr.textures[22]
    tex_front = xpr.textures[23]
    for tex in (tex_front, tex_back):
        if tex.format != 0x0C or tex.width != 128 or tex.height != 256:
            return

    def _smoothstep(edge0, edge1, x):
        t = np.clip((x - edge0) / (edge1 - edge0), 0.0, 1.0)
        return t * t * (3.0 - 2.0 * t)

    h, w = 256, 128
    xs = np.arange(w, dtype=np.float32) + 0.5
    ys = np.arange(h, dtype=np.float32) + 0.5
    gx, gy = np.meshgrid(xs, ys)

    base_beige = np.array([216.0, 184.0, 148.0], dtype=np.float32)   # #D8B894 matte warm beige
    hem_beige = np.array([188.0, 154.0, 118.0], dtype=np.float32)    # #BC9A76 elastic hem
    stitch_beige = np.array([164.0, 130.0, 96.0], dtype=np.float32)  # #A48260 subtle edge shadow
    grain = (((np.floor(gx).astype(np.int32) + np.floor(gy).astype(np.int32)) & 1) * 2 - 1).astype(np.float32) * 1.2

    def _shaded_fabric(orig_rgba, base_col):
        rgb = orig_rgba[:, :, :3].astype(np.float32)
        luma = 0.299 * rgb[:, :, 0] + 0.587 * rgb[:, :, 1] + 0.114 * rgb[:, :, 2]
        shade = 0.65 + 0.35 * np.clip(luma / 200.0, 0.78, 1.08)
        return np.clip(base_col[None, None, :] * shade[:, :, None] + grain[:, :, None], 0.0, 255.0)

    # 1. Front torso (`tex[23]`): matte beige pasties + front panties
    f_size = (w // 4) * (h // 4) * 8
    f_orig = _decode_dxt1_rgba(bytes(xb[tex_front.data_offset:tex_front.data_offset + f_size]), w, h)
    f_out = f_orig.astype(np.float32)
    f_base = _shaded_fabric(f_orig, base_beige)
    f_hem = _shaded_fabric(f_orig, hem_beige)
    f_st = _shaded_fabric(f_orig, stitch_beige)

    pastie_alpha = np.zeros((h, w), dtype=np.float32)
    pastie_rim = np.zeros((h, w), dtype=np.float32)
    for cx, cy, rx, ry in (
        (23.1, 77.2, 11.0, 11.4),
        (103.9, 78.2, 11.0, 11.4),
    ):
        r = np.hypot((gx - cx) / rx, (gy - cy) / ry)
        a = 1.0 - _smoothstep(0.92, 1.03, r)
        rim = _smoothstep(0.77, 0.94, r) * a
        pastie_alpha = np.maximum(pastie_alpha, a)
        pastie_rim = np.maximum(pastie_rim, rim)

    pastie_col = f_base * (1.0 - 0.55 * pastie_rim[:, :, None]) + f_hem * (0.55 * pastie_rim[:, :, None])
    f_out[:, :, :3] = f_out[:, :, :3] * (1.0 - pastie_alpha[:, :, None]) + pastie_col * pastie_alpha[:, :, None]

    dx_f = np.abs(gx - 64.0)
    t_hip_f = np.clip(dx_f / 56.0, 0.0, 1.0)
    y_waist_f = 185.5 - 7.5 * (0.5 - 0.5 * np.cos(math.pi * t_hip_f))

    front_leg_x = np.array([0.0, 7.5, 11.0, 16.0, 22.0, 29.0, 37.0, 46.0, 55.0, 62.0, 64.0], dtype=np.float32)
    front_leg_y = np.array([258.0, 256.5, 248.5, 235.5, 221.5, 209.0, 202.0, 198.8, 197.4, 197.0, 196.8], dtype=np.float32)
    y_bot_f = np.interp(dx_f, front_leg_x, front_leg_y)
    slope_f = np.interp(dx_f, front_leg_x, np.gradient(front_leg_y, front_leg_x))
    inv_norm_f = 1.0 / np.sqrt(1.0 + slope_f * slope_f)

    d_waist_f = gy - y_waist_f
    d_bot_f = (y_bot_f - gy) * inv_norm_f
    fp_alpha = _smoothstep(-0.75, 0.75, d_waist_f) * _smoothstep(-0.75, 0.75, d_bot_f)

    fp_waist_trim = (1.0 - _smoothstep(2.5, 3.7, d_waist_f)) * fp_alpha
    fp_waist_line = np.exp(-0.5 * ((d_waist_f - 3.2) / 0.65) ** 2) * fp_alpha
    not_crotch_f = _smoothstep(7.0, 13.0, dx_f)
    fp_leg_trim = (1.0 - _smoothstep(2.3, 3.5, d_bot_f)) * fp_alpha * not_crotch_f
    fp_leg_line = np.exp(-0.5 * ((d_bot_f - 3.0) / 0.65) ** 2) * fp_alpha * not_crotch_f

    fp_trim = np.maximum(fp_waist_trim, fp_leg_trim)
    fp_line = np.maximum(fp_waist_line, fp_leg_line)
    fp_col = f_base * (1.0 - fp_trim[:, :, None]) + f_hem * fp_trim[:, :, None]
    fp_col = fp_col * (1.0 - 0.55 * fp_line[:, :, None]) + f_st * (0.55 * fp_line[:, :, None])
    f_out[:, :, :3] = f_out[:, :, :3] * (1.0 - fp_alpha[:, :, None]) + fp_col * fp_alpha[:, :, None]
    f_mask = (pastie_alpha > 0.005) | (fp_alpha > 0.005)
    _write_dxt1_with_mipmaps(xb, tex_front, np.clip(np.round(f_out), 0, 255).astype(np.uint8), f_mask)

    # 2. Back torso (`tex[22]`): matching back panties seamlessly aligned at hip side seams & crotch
    b_size = (w // 4) * (h // 4) * 8
    b_orig = _decode_dxt1_rgba(bytes(xb[tex_back.data_offset:tex_back.data_offset + b_size]), w, h)
    b_out = b_orig.astype(np.float32)
    b_base = _shaded_fabric(b_orig, base_beige)
    b_hem = _shaded_fabric(b_orig, hem_beige)
    b_st = _shaded_fabric(b_orig, stitch_beige)

    dx_b = np.abs(gx - 64.0)
    t_hip_b = np.clip(dx_b / 56.0, 0.0, 1.0)
    y_waist_b = 180.5 - 2.5 * (0.5 - 0.5 * np.cos(math.pi * t_hip_b))

    back_leg_x = np.array([0.0, 14.0, 22.0, 32.0, 44.0, 54.0, 62.0, 64.0], dtype=np.float32)
    back_leg_y = np.array([258.0, 257.0, 251.5, 243.0, 230.0, 214.0, 197.0, 196.5], dtype=np.float32)
    y_bot_b = np.interp(dx_b, back_leg_x, back_leg_y)
    slope_b = np.interp(dx_b, back_leg_x, np.gradient(back_leg_y, back_leg_x))
    inv_norm_b = 1.0 / np.sqrt(1.0 + slope_b * slope_b)

    d_waist_b = gy - y_waist_b
    d_bot_b = (y_bot_b - gy) * inv_norm_b
    bp_alpha = _smoothstep(-0.75, 0.75, d_waist_b) * _smoothstep(-0.75, 0.75, d_bot_b)

    bp_waist_trim = (1.0 - _smoothstep(2.6, 3.8, d_waist_b)) * bp_alpha
    bp_waist_line = np.exp(-0.5 * ((d_waist_b - 3.3) / 0.65) ** 2) * bp_alpha
    not_crotch_b = _smoothstep(12.0, 20.0, dx_b)
    bp_leg_trim = (1.0 - _smoothstep(2.4, 3.6, d_bot_b)) * bp_alpha * not_crotch_b
    bp_leg_line = np.exp(-0.5 * ((d_bot_b - 3.1) / 0.65) ** 2) * bp_alpha * not_crotch_b

    bp_trim = np.maximum(bp_waist_trim, bp_leg_trim)
    bp_line = np.maximum(bp_waist_line, bp_leg_line)
    bp_col = b_base * (1.0 - bp_trim[:, :, None]) + b_hem * bp_trim[:, :, None]
    bp_col = bp_col * (1.0 - 0.55 * bp_line[:, :, None]) + b_st * (0.55 * bp_line[:, :, None])
    b_out[:, :, :3] = b_out[:, :, :3] * (1.0 - bp_alpha[:, :, None]) + bp_col * bp_alpha[:, :, None]
    b_mask = bp_alpha > 0.005
    _write_dxt1_with_mipmaps(xb, tex_back, np.clip(np.round(b_out), 0, 255).astype(np.uint8), b_mask)


_AYANE_NECK_BLEND_ASSETS = frozenset({"aya00", "aya01", "aya02", "aya03", "aya04"})


def _apply_ayane_neck_seam_blend(xb, xpr, cat):
    """Feather the upper band of DOA3 Ayane's neck texture into her head's upper-neck skin tone.

    In DOA3 (`aya00`–`aya04`), Ayane's head skin textures (`obj[2]` face and `mat[1]` under-chin/neck
    cap) are cooler/darker beige while her separate `J(1,0)` neck texture (`256x128` DXT1) stays
    uniformly bright warm peach all the way to the `HEAD <-> NECK` seam, producing a sharp ring
    across her throat. DOA2U fixed this by painting a curved darker transition band along the
    `HEAD <-> NECK` UV seam that feathers smoothly down into the chest tone below.

    This pass reproduces DOA2U's smooth transition procedurally from DOA3's own textures and UVs:
    it derives the exact periodic `v_top(u)` seam curve by matching `J(1,0)` neck vertices against
    the head mesh in bone-1 space, reads the seam skin delta directly from `head mat[1]` vs. the
    neck texture, and applies a smooth Hermite color shift across the upper ~50% of the neck span
    while leaving the lower neck and `NECK <-> CHEST` seam DXT1 blocks untouched.
    """
    import numpy as np

    neck_joints = [j for j in cat.joints if j.get("bone1") == 1 and j.get("bone2") == 0]
    if not neck_joints:
        return
    neck_oi = neck_joints[0]["object"]
    head_oi = None
    for bank in cat.banks:
        for pair in bank["pairs"]:
            if pair["selector"] == 1:
                head_oi = pair["object"]
                break
        if head_oi is not None:
            break
    if head_oi is None or neck_oi >= len(xpr.objects) or head_oi >= len(xpr.objects):
        return

    neck_obj = xpr.objects[neck_oi]
    head_obj = xpr.objects[head_oi]
    if not neck_obj.materials or not neck_obj.materials[0].textures or not neck_obj.streams:
        return
    if len(head_obj.materials) < 2 or not head_obj.materials[1].textures or not head_obj.streams:
        return

    neck_tex_idx = neck_obj.materials[0].textures[0]
    head_tex_idx = head_obj.materials[1].textures[0]
    if neck_tex_idx >= len(xpr.textures) or head_tex_idx >= len(xpr.textures):
        return
    tex_neck = xpr.textures[neck_tex_idx]
    tex_head = xpr.textures[head_tex_idx]
    if tex_neck.format != 0x0C or tex_head.format != 0x0C:
        return
    if tex_neck.width < 4 or tex_neck.height < 4 or tex_head.width < 4 or tex_head.height < 4:
        return

    neck_verts = xpr.vertices(neck_obj.streams[0])
    head_verts = xpr.vertices(head_obj.streams[0])
    if not neck_verts or not head_verts:
        return

    n_pos = np.asarray([v[0] for v in neck_verts], dtype=np.float32)
    n_uv = np.asarray([v[2] for v in neck_verts], dtype=np.float32)
    h_pos = np.asarray([v[0] for v in head_verts], dtype=np.float32)
    h_uv = np.asarray([v[2] for v in head_verts], dtype=np.float32)

    # Match each neck vertex to its nearest head vertex in shared bone-1 local space (seam <= 2mm).
    diff = n_pos[:, None, :] - h_pos[None, :, :]
    dists = np.linalg.norm(diff, axis=2)
    nearest_h = np.argmin(dists, axis=1)
    min_d = dists[np.arange(len(n_pos)), nearest_h]
    seam_idx = np.flatnonzero(min_d < 0.002)
    if len(seam_idx) < 4:
        return

    neck_bytes = bytes(xb[tex_neck.data_offset:tex_neck.data_offset + (tex_neck.width * tex_neck.height) // 2])
    head_bytes = bytes(xb[tex_head.data_offset:tex_head.data_offset + (tex_head.width * tex_head.height) // 2])
    neck_rgba = _decode_dxt1_rgba(neck_bytes, tex_neck.width, tex_neck.height).astype(np.float32)
    head_rgba = _decode_dxt1_rgba(head_bytes, tex_head.width, tex_head.height).astype(np.float32)

    def _sample_rgb(img, uvs):
        ih, iw = img.shape[:2]
        px = np.clip(np.round((uvs[:, 0] % 1.0) * (iw - 1)).astype(np.int32), 0, iw - 1)
        py = np.clip(np.round((uvs[:, 1] % 1.0) * (ih - 1)).astype(np.int32), 0, ih - 1)
        return img[py, px, :3]

    head_rgb = np.median(_sample_rgb(head_rgba, h_uv[nearest_h[seam_idx]]), axis=0)
    neck_top_rgb = np.median(_sample_rgb(neck_rgba, n_uv[seam_idx]), axis=0)
    delta_rgb = head_rgb - neck_top_rgb
    if float(np.linalg.norm(delta_rgb)) < 1.0:
        return

    # Build periodic piecewise-linear v_top(u) curve from the matched HEAD<->NECK seam vertices.
    u_wrapped = n_uv[seam_idx, 0] % 1.0
    v_seam = n_uv[seam_idx, 1]
    bins = {}
    for u_val, v_val in zip(u_wrapped.tolist(), v_seam.tolist()):
        key = round(u_val, 3) % 1.0
        bins.setdefault(key, []).append(v_val)
    knots = sorted((u_k, float(np.mean(vs))) for u_k, vs in bins.items())
    if len(knots) < 2:
        return
    u_pts = [knots[-1][0] - 1.0] + [k[0] for k in knots] + [knots[0][0] + 1.0]
    v_pts = [knots[-1][1]] + [k[1] for k in knots] + [knots[0][1]]

    h, w = tex_neck.height, tex_neck.width
    u_grid = (np.arange(w, dtype=np.float32) + 0.5) / float(w)
    v_grid = (np.arange(h, dtype=np.float32) + 0.5) / float(h)
    v_top = np.interp(u_grid, u_pts, v_pts).astype(np.float32)

    # Hold full head-seam tone through +0.10 UV (~13px past seam, covering DXT1 4x4 block, bilinear
    # tap, and the first upper-neck polygon ring), then feather smoothly via Hermite smoothstep out
    # to +0.46 UV (~59px, keeping all w=16 chest-seam vertices at dv >= 0.53 untouched).
    # Blending directly toward `head_rgb` also softens the brighter baked neck highlight patch on
    # the side-front of DOA3's texture (`u ≈ 0.25/0.75, y ≈ 32..64`), matching DOA2U's neck gradient.
    dv = v_grid[:, None] - v_top[None, :]
    t = np.clip((dv - 0.10) / (0.46 - 0.10), 0.0, 1.0)
    alpha = 1.0 - (t * t * (3.0 - 2.0 * t))

    out = neck_rgba.copy()
    out[:, :, :3] = np.clip(
        out[:, :, :3] * (1.0 - alpha[:, :, None]) + head_rgb[None, None, :] * alpha[:, :, None],
        0.0,
        255.0,
    )
    touched = alpha > 0.005
    out_u8 = np.clip(np.round(out), 0, 255).astype(np.uint8)
    _write_dxt1_with_mipmaps(xb, tex_neck, out_u8, touched)

    # For uniform top-band blocks matching `head_rgb`, use standard 2/3-1/3 DXT1 endpoint bracketing
    # (c0 = ceil RGB565, c1 = floor RGB565) so non-RGB565 seam tones like (244, 193, 162) hit exact
    # dRGB=(0,0,0) across the HEAD<->NECK seam instead of snapping to the nearest single RGB565 step.
    r_f, g_f, b_f = (float(head_rgb[0]), float(head_rgb[1]), float(head_rgb[2]))
    r0, g0, b0 = min(31, int(math.ceil(r_f * 31.0 / 255.0))), min(63, int(math.ceil(g_f * 63.0 / 255.0))), min(31, int(math.ceil(b_f * 31.0 / 255.0)))
    r1, g1, b1 = max(0, int(math.floor(r_f * 31.0 / 255.0))), max(0, int(math.floor(g_f * 63.0 / 255.0))), max(0, int(math.floor(b_f * 31.0 / 255.0)))
    c0 = (r0 << 11) | (g0 << 5) | b0
    c1 = (r1 << 11) | (g1 << 5) | b1
    if c0 > c1:
        p0 = _dxt1_rgb565_to_rgb888(np.array([c0], dtype=np.uint16))[0]
        p1 = _dxt1_rgb565_to_rgb888(np.array([c1], dtype=np.uint16))[0]
        pal = np.stack([p0, p1, (2.0 * p0 + p1) / 3.0, (p0 + 2.0 * p1) / 3.0], axis=0)
        best_i = int(np.argmin(((pal - head_rgb[None, :]) ** 2).sum(axis=-1)))
        mask32 = 0
        for px_i in range(16):
            mask32 |= best_i << (2 * px_i)
        solid_blk = struct.pack("<HHI", c0, c1, mask32)
        bw, bh = w // 4, h // 4
        alpha_blk = alpha.reshape(bh, 4, bw, 4).transpose(0, 2, 1, 3)
        rgb_blk = out_u8[:, :, :3].reshape(bh, 4, bw, 4, 3).transpose(0, 2, 1, 3, 4)
        for by in range(bh):
            for bx in range(bw):
                if float(alpha_blk[by, bx].min()) >= 0.999 and float(np.max(np.abs(rgb_blk[by, bx].astype(np.float32) - head_rgb))) <= 0.6:
                    off = tex_neck.data_offset + (by * bw + bx) * 8
                    xb[off:off + 8] = solid_blk


_AYANE_NECK_SPLINE_POLISH = {
    # aya00..aya02 share the 65-vert neck mesh whose front-throat ring sits 7.3mm below the w=0
    # chin seam with w=13 (81% chest), folding behind the jaw on chin-down/yaw poses, and whose
    # single interior ring tilts strongly upward (ny=+0.17..+0.18 vs DOA2U's +0.02).
    "aya00": ({8: 5, 13: 6}, {1: 0.10, 8: 0.15, 13: 0.08}),
    "aya01": ({8: 5, 13: 6}, {1: 0.10, 8: 0.15, 13: 0.08}),
    "aya02": ({8: 5, 13: 6}, {1: 0.10, 8: 0.15, 13: 0.08}),
    # aya03..aya04 share the 64-vert neck mesh (w=6, 9, 10); soften similarly for deep pitch/yaw.
    "aya03": ({6: 5, 9: 6, 10: 7}, {6: 0.10, 9: 0.08}),
    "aya04": ({6: 5, 9: 6, 10: 7}, {6: 0.10, 9: 0.08}),
}


def _eval_spline_frame(raw, rel_mat, weight):
    """Evaluate DOA3/DOA2U quadratic spline frame as a 4x4 row-vector-column-basis matrix."""
    import numpy as np

    if weight == 16:
        return rel_mat.copy()
    t = float(weight if weight <= 8 else 16 - weight) / 8.0
    a = 1.0 - 1.5 * t + 0.5 * t * t
    b = 0.5 * t * (t - 1.0)
    c = t * (2.0 - t)
    coeffs = (a, b, c) if weight <= 8 else (b, a, c)

    axes = []
    for i in range(3):
        first = raw[2 * i]
        second = rel_mat[:3, :3] @ raw[2 * i + 1]
        mid = first + second
        mid = mid / max(1e-12, float(np.linalg.norm(mid)))
        axes.append(coeffs[0] * first + coeffs[1] * second + coeffs[2] * mid)
    x, y, z = axes
    z = z / max(1e-12, float(np.linalg.norm(z)))
    y = y - float(np.dot(y, z)) * z
    y = y / max(1e-12, float(np.linalg.norm(y)))
    x = x - float(np.dot(x, z)) * z - float(np.dot(x, y)) * y
    x = x / max(1e-12, float(np.linalg.norm(x)))

    tr0 = raw[6]
    tr1 = rel_mat[:3, :3] @ raw[7] + rel_mat[:3, 3]
    trm = 0.5 * (rel_mat[:3, :3] @ raw[8] + rel_mat[:3, 3] + raw[9])
    tr = coeffs[0] * tr0 + coeffs[1] * tr1 + coeffs[2] * trm

    mat = np.eye(4, dtype=np.float64)
    mat[:3, 0] = x
    mat[:3, 1] = y
    mat[:3, 2] = z
    mat[:3, 3] = tr
    return mat


def _apply_ayane_neck_spline_polish(xb, cb, xpr, cat, asset):
    """Re-weight DOA3 Ayane's J(1,0) neck spline groups and soften interior-ring normals.

    In DOA3 `aya00`–`aya02`, the front-throat vertices 7.3mm below the `w=0` chin seam carry
    `w=13` (81% chest), causing the chin seam to dive below and fold over the throat under
    normal head pitch/yaw (producing a sharp occlusion shelf under her chin). Additionally,
    because DOA3 has only one interior ring between the chin (`ny=-0.32..-0.39`) and the
    upward-facing collarbone (`ny=+0.44..+0.48`), that ring's rest normals tilt sharply upward
    (`ny=+0.17..+0.18` vs DOA2U's `+0.02`), creating a bright shading cliff.

    This pass remaps interior spline weights to match DOA2U's smoother head-to-chest falloff,
    re-expresses every remapped group's `(p0, n0)` records in the new weight's rest spline frame
    so rest-pose positions remain exact (`0.000mm` error), and gently damps interior-ring `ny`
    while leaving both `w=0` (HEAD seam) and `w=16` (CHEST seam) vertices completely untouched.
    """
    import numpy as np

    cfg = _AYANE_NECK_SPLINE_POLISH.get((asset or "").lower())
    if cfg is None:
        return
    weight_map, nrm_damp = cfg

    neck_joints = [j for j in cat.joints if j.get("bone1") == 1 and j.get("bone2") == 0]
    if not neck_joints:
        return
    j = neck_joints[0]
    neck_oi = j["object"]
    if not (0 <= neck_oi < len(xpr.objects)) or not xpr.objects[neck_oi].streams:
        return
    st = xpr.objects[neck_oi].streams[0]
    if st.slot != 0 or st.stride != 32:
        return

    raw = [np.array(struct.unpack_from("<3f", cb, j["vertices"] + 16 * i), dtype=np.float64) for i in range(10)]

    # Parse pattern & record offsets directly from cb so we can patch weights and (p0, n0) in place.
    p = j["pattern"]
    v = j["vertices"] + 160
    groups = []
    last = 16
    while True:
        w_off = p
        raw_w = struct.unpack_from("<I", cb, p)[0]
        p += 4
        if not raw_w:
            break
        if raw_w > 16:
            return
        if raw_w < 16:
            last = raw_w
        recs = []
        while True:
            if struct.unpack_from("<I", cb, p)[0] == 0xFFFFFFFF:
                p += 4
                break
            targets = []
            while True:
                target = struct.unpack_from("<I", cb, p)[0]
                p += 4
                if target == 0xFFFFFFFF:
                    break
                if target % st.stride or target + 24 > st.count * st.stride:
                    return
                targets.append(target)
            pos_off = v
            nrm_off = v + 16
            p0 = np.array(struct.unpack_from("<3f", cb, pos_off), dtype=np.float64)
            n0 = np.array(struct.unpack_from("<3f", cb, nrm_off), dtype=np.float64)
            v += 32
            recs.append((pos_off, nrm_off, targets, p0, n0))
        groups.append((w_off, raw_w, last, recs))

    # Recover exact rest-pose relative translation `t_rest` (bone2 origin in bone1 space) from the
    # w=16 group where F(rel_rest, 16) = translate(t_rest), i.e. rest_pos = p0 + t_rest.
    t_samples = []
    for _, _, gw, recs in groups:
        if gw != 16:
            continue
        for _, _, targets, p0, _ in recs:
            for target in targets:
                rp = np.array(struct.unpack_from("<3f", xb, st.vertex_offset + target), dtype=np.float64)
                t_samples.append(rp - p0)
    if not t_samples:
        return
    t_rest = np.median(np.asarray(t_samples, dtype=np.float64), axis=0)
    rel_rest = np.eye(4, dtype=np.float64)
    rel_rest[:3, 3] = t_rest

    for w_off, raw_w, gw, recs in groups:
        if gw in (0, 16) or raw_w != gw:
            continue
        new_gw = weight_map.get(gw, gw)
        ny_bias = nrm_damp.get(gw, 0.0)
        if new_gw == gw and ny_bias == 0.0:
            continue
        f_old = _eval_spline_frame(raw, rel_rest, gw)
        f_new = _eval_spline_frame(raw, rel_rest, new_gw)
        m_fix = np.linalg.inv(f_new) @ f_old
        if new_gw != gw:
            struct.pack_into("<I", cb, w_off, int(new_gw))
        for pos_off, nrm_off, targets, p0, n0 in recs:
            p0_new = m_fix[:3, :3] @ p0 + m_fix[:3, 3]
            n0_adj = n0.copy()
            if ny_bias != 0.0:
                n0_adj[1] -= ny_bias
                n0_adj = n0_adj / max(1e-12, float(np.linalg.norm(n0_adj)))
            n0_new = m_fix[:3, :3] @ n0_adj
            n0_new = n0_new / max(1e-12, float(np.linalg.norm(n0_new)))
            struct.pack_into("<3f", cb, pos_off, float(p0_new[0]), float(p0_new[1]), float(p0_new[2]))
            struct.pack_into("<3f", cb, nrm_off, float(n0_new[0]), float(n0_new[1]), float(n0_new[2]))
            if ny_bias != 0.0:
                n_rest = f_new[:3, :3] @ n0_new
                n_rest = n_rest / max(1e-12, float(np.linalg.norm(n_rest)))
                for target in targets:
                    struct.pack_into(
                        "<3f",
                        xb,
                        st.vertex_offset + target + 12,
                        float(n_rest[0]),
                        float(n_rest[1]),
                        float(n_rest[2]),
                    )


def _aabb_center_from_xpr_bytes(xb, obj):
    """Return `(cx, cy, cz)` AABB midpoint of `obj.streams[0]` vertices in `xb`, or `None` if empty."""
    if not obj.streams:
        return None
    st = obj.streams[0]
    if st.count <= 0:
        return None
    x0, y0, z0 = struct.unpack_from("<3f", xb, st.vertex_offset)
    min_x = max_x = x0
    min_y = max_y = y0
    min_z = max_z = z0
    stride = st.stride
    base = st.vertex_offset
    for vi in range(1, st.count):
        x, y, z = struct.unpack_from("<3f", xb, base + vi * stride)
        if x < min_x:
            min_x = x
        elif x > max_x:
            max_x = x
        if y < min_y:
            min_y = y
        elif y > max_y:
            max_y = y
        if z < min_z:
            min_z = z
        elif z > max_z:
            max_z = z
    return ((min_x + max_x) * 0.5, (min_y + max_y) * 0.5, (min_z + max_z) * 0.5)


def _normalize_paired_hair_culling(xb, xpr, cat, *, chain_cls=None, bindings_fn=None, max_center_delta=1e-3):
    """Force double-sided culling (preserving `zwrite = 1`) on inner hair paired with a coplanar outer shell.

    In DOA3/DOA2U two-layer Pass-8 hair (`kas*`, `kor*`, `kte00..02`, `gok00..04`, `nin00..03`,
    `lei05`, `ryu03`), the inner head hair (`MAIN`, `hide_flag == 1, cull_flag == 0`) MUST keep
    `zwrite = 1` so back-of-head strands cannot bleed through front bangs and eyelashes, while the
    coplanar outer shell (`ALT`, `cull_flag == 2`) renders second with `zwrite = 0, cull = 0`
    (guaranteed draw order via `_sync_coplanar_pass8_sort_centers`).

    On `kte00..02` and `gok03..04` only, the inner hair materials have `state & 3 == 1` with mixed
    `0x901` (CCW) and `0x900` (CW) strips inside the same material, causing one-sided hardware
    culling to punch holes through half the inner hair while the outer shell renders double-sided.
    Clearing `state & 3` (`mp + 0x0C`) on paired coplanar inner `hide_flag == 1` hair restores
    `cull = 0` matching DOA2U `ein00` and DOA3 `gok00..02` without disabling `zwrite`.
    """
    if chain_cls is None or bindings_fn is None:
        from doa2u_chain_writer import Chain, bindings
        chain_cls = chain_cls or Chain
        bindings_fn = bindings_fn or bindings

    paired = set()
    centers = {}
    for e in cat.directory:
        if e["tag"] != 1:
            continue
        o = e["offset"]
        if cat.data[o + 3] == 0:
            continue
        ch = chain_cls.read(cat, o)
        if ch.mode not in (1, 3):
            continue
        all_b = bindings_fn(cat, ch)
        if len(all_b) < 2 or all_b[1][0] is None:
            continue
        mtag, main_oi = struct.unpack_from("<hH", cat.data, all_b[0][0])
        atag, alt_oi = struct.unpack_from("<hH", cat.data, all_b[1][0])
        if mtag not in (-2, -1) or atag not in (-2, -1) or main_oi == alt_oi:
            continue
        if not (0 <= main_oi < len(xpr.objects) and 0 <= alt_oi < len(xpr.objects)):
            continue
        alt_obj = xpr.objects[alt_oi]
        if not any(getattr(m, "cull_flag", 0) == 2 for m in alt_obj.materials):
            continue
        if main_oi not in centers:
            centers[main_oi] = _aabb_center_from_xpr_bytes(xb, xpr.objects[main_oi])
        if alt_oi not in centers:
            centers[alt_oi] = _aabb_center_from_xpr_bytes(xb, alt_obj)
        mc, ac = centers[main_oi], centers[alt_oi]
        if mc is None or ac is None:
            continue
        dx = mc[0] - ac[0]
        dy = mc[1] - ac[1]
        dz = mc[2] - ac[2]
        if dx * dx + dy * dy + dz * dz < max_center_delta * max_center_delta:
            paired.add((main_oi, alt_oi))

    patched_mains = {m_oi for m_oi, _ in paired}
    for main_oi in sorted(patched_mains):
        for mat in xpr.objects[main_oi].materials:
            if getattr(mat, "hide_flag", 0) == 1 and getattr(mat, "cull_flag", 0) == 0:
                state_word = struct.unpack_from("<I", xb, mat.offset + 0x0C)[0]
                if state_word & 3:
                    struct.pack_into("<I", xb, mat.offset + 0x0C, state_word & ~3)
    return paired


_LEIFANG_BRAID_TIP_ASSETS = frozenset({"lei00", "lei01", "lei02", "lei03", "lei06"})


def _reorder_strip_outward_winding(xb, st, seg, draws):
    """Reorder concatenated sub-strips in-place so all non-degenerate triangles wind outward (`+dot(fn, vn)`).

    Returns the reordered index list of exact length `len(seg)` if all triangles achieve consistent
    outward winding, or `None` if the strip cannot be re-stitched cleanly without changing length.
    """
    if any(d[3] == 2 for d in draws[1:]):
        return None
    cursor = 0
    raw_strips = []
    for di, d in enumerate(draws):
        if di > 0:
            cursor += 2
        st_len = d[2]
        if cursor + st_len > len(seg):
            return None
        raw_strips.append(list(seg[cursor:cursor + st_len]))
        cursor += st_len
    if cursor != len(seg):
        return None

    def _strip_wind(strip, start_parity):
        pc = 0
        nc = 0
        for k in range(len(strip) - 2):
            a, b, c = strip[k], strip[k + 1], strip[k + 2]
            if a == b or b == c or a == c:
                continue
            if (start_parity + k) & 1:
                b, c = c, b
            pa = struct.unpack_from("<3f", xb, st.vertex_offset + a * st.stride)
            pb = struct.unpack_from("<3f", xb, st.vertex_offset + b * st.stride)
            pc_ = struct.unpack_from("<3f", xb, st.vertex_offset + c * st.stride)
            ex1, ey1, ez1 = pb[0] - pa[0], pb[1] - pa[1], pb[2] - pa[2]
            ex2, ey2, ez2 = pc_[0] - pa[0], pc_[1] - pa[1], pc_[2] - pa[2]
            fnx = ey1 * ez2 - ez1 * ey2
            fny = ez1 * ex2 - ex1 * ez2
            fnz = ex1 * ey2 - ey1 * ex2
            if fnx * fnx + fny * fny + fnz * fnz < 1e-24:
                continue
            na = struct.unpack_from("<3f", xb, st.vertex_offset + a * st.stride + 12)
            nb = struct.unpack_from("<3f", xb, st.vertex_offset + b * st.stride + 12)
            nc_ = struct.unpack_from("<3f", xb, st.vertex_offset + c * st.stride + 12)
            dot = fnx * (na[0] + nb[0] + nc_[0]) + fny * (na[1] + nb[1] + nc_[1]) + fnz * (na[2] + nb[2] + nc_[2])
            if dot >= 0.0:
                pc += 1
            else:
                nc += 1
        return pc, nc

    even_p0 = []
    even_p1 = []
    odd_strips = []
    for s in raw_strips:
        if len(s) & 1:
            odd_strips.append(s)
        else:
            p0, n0 = _strip_wind(s, 0)
            if p0 > 0 and n0 > 0:
                return None
            if p0 >= n0:
                even_p0.append(s)
            else:
                even_p1.append(s)

    if even_p1 and not odd_strips:
        return None
    if even_p1:
        ordered = even_p0 + [odd_strips[0]] + even_p1 + odd_strips[1:]
    else:
        ordered = even_p0 + odd_strips

    out = []
    for si, s in enumerate(ordered):
        if si > 0:
            out.extend((out[-1], s[0]))
        parity = len(out) & 1
        p, n = _strip_wind(s, parity)
        if n > p:
            if not (len(s) & 1):
                return None
            s = list(reversed(s))
            if si > 0:
                out[-1] = s[0]
        out.extend(s)
    if len(out) != len(seg):
        return None
    fp, fn = _strip_wind(out, 0)
    if fp == 0 or fn != 0:
        return None
    return out


def _make_back_then_front_strip(out_indices):
    """Build a single triangle strip drawing inward-wound back faces strictly before outward-wound front faces.

    Given an outward-wound strip `out_indices` starting at even parity (0), prepending `out_indices[0]`
    inverts parity for all triangles (rendering only the back wall under hardware `cull = 2`), followed by
    a degenerate stitch back to even parity and `out_indices` itself (rendering the front wall on top).
    """
    if len(out_indices) < 3:
        return None
    in_seg = [out_indices[0]] + list(out_indices)
    if len(in_seg) & 1:
        stitch = [in_seg[-1], out_indices[0], out_indices[0]]
    else:
        stitch = [in_seg[-1], out_indices[0]]
    return in_seg + stitch + list(out_indices)


def _double_leifang_braid_tip_strips(tpr, x, reader, geos, infos, head_ti, replacements, payload, ibs, append_fn, put_fn):
    """Emit back-wall-first + front-wall-second index strips on DOA3 Leifang's braid-tip submeshes.

    Matches DOA2U Leifang (`lei00` `sub[17]`+`sub[22]` / `sub[40]`+`sub[45]`) volumetric hair density
    without duplicating vertices, so all Tag-1 hair physics chains stay in lockstep across both walls.
    """
    if head_ti < 0 or head_ti >= len(geos) or head_ti in replacements:
        return 0
    g = geos[head_ti]
    inf = infos[head_ti]
    subs = reader.children(g)
    isubs = reader.children(inf)
    if not subs or len(subs) != len(isubs):
        return 0
    decl = reader.children(g + reader.u32(g + 40))[0]
    ibi = reader.u32(decl + 8)
    nidx = reader.u32(decl + 12)
    ib_entries = x.tagged("IBUF")
    if ibi >= len(ib_entries) or nidx <= 0:
        return 0
    ib_hdr = struct.unpack(">5I", tpr[ib_entries[ibi].offset : ib_entries[ibi].offset + 20])
    ib_off = x.payload + (ib_hdr[3] & ~3)
    old_indices = list(struct.unpack_from(f">{nidx}H", tpr, ib_off))

    targets = []
    for s, isub in zip(subs, isubs):
        if reader.u32(isub + 8) != 8:
            continue
        cy = struct.unpack_from(">f", tpr, isub + 36)[0]
        ey = struct.unpack_from(">f", tpr, isub + 68)[0]
        zwrite = reader.u32(s + 0x68)
        cull = reader.u32(s + 0x70)
        if zwrite == 0 and cull == 2 and (cy + ey) < 0.03:
            start = reader.u32(s + 16)
            cnt = reader.u32(s + 20)
            if 0 <= start and start + cnt <= len(old_indices) and cnt >= 3:
                targets.append((s - g, start, cnt))
    if not targets:
        return 0

    geo = bytearray(tpr[g : g + reader.u32(g + 16)])
    info = bytearray(tpr[inf : inf + reader.u32(inf + 16)])
    new_indices = list(old_indices)
    for s_rel, start, cnt in targets:
        doubled = _make_back_then_front_strip(old_indices[start : start + cnt])
        if doubled is None:
            continue
        new_start = len(new_indices)
        new_indices.extend(doubled)
        put_fn(geo, s_rel + 16, new_start)
        put_fn(geo, s_rel + 20, len(doubled))

    if len(new_indices) == len(old_indices):
        return 0
    rel_decl = decl - g
    io = append_fn(payload, struct.pack(f">{len(new_indices)}H", *new_indices), 256)
    new_ibi = len(ib_entries) + len(ibs)
    ibs.append(struct.pack(">5I", 0x20001, 0, 0xFFFF0000, io, len(new_indices) * 2))
    put_fn(geo, rel_decl + 8, new_ibi)
    put_fn(geo, rel_decl + 12, len(new_indices))
    replacements[head_ti] = (geo, info)
    return len(targets)


def _normalize_leifang_braid_tip_zwrite(xb, xpr, cat, asset):
    """Disable depth writes (`cull_flag = 2`) and cull inner backfaces on DOA3 Leifang's braid-tip cones.

    DOA3 renders each braid tip (`lei00/01/02/03/06` head mesh `mat[11]`/`mat[14]`, `Y <= +0.02`) as
    a single double-sided Pass-8 draw with `zwrite = 1` and mixed strip parity (`30` CW / `60` CCW).
    With `zwrite = 1`, the semi-transparent feathered tips Z-cull the hair behind them against her
    shoulder skin. Simply disabling `zwrite` while staying double-sided (`cull = 0`) lets the dark
    shadowed inner wall of the closed cone overdraw the lit outer wall. Reordering the 9 sub-strips
    in-place to consistent outward winding (`90/90` CW) and enabling back-face culling (`state |= 1`,
    DOA4 `cull = 2`) alongside `cull_flag = 2` (`zwrite = 0`) gives smooth lit tips with clean fades.
    """
    if (asset or "").lower() not in _LEIFANG_BRAID_TIP_ASSETS:
        return 0
    op1 = cat.op1_buffers.get(1) if hasattr(cat, "op1_buffers") else None
    if not op1 or len(op1) <= 1 or op1[1] < 0 or op1[1] >= len(xpr.objects):
        return 0
    head_obj = xpr.objects[op1[1]]
    if not head_obj.streams:
        return 0
    st = head_obj.streams[0]
    if st.count <= 0 or st.index_count <= 0:
        return 0
    indices = struct.unpack_from(f"<{st.index_count}H", xb, st.index_offset)
    patched = 0
    for mat in head_obj.materials:
        if getattr(mat, "hide_flag", 0) != 1 or getattr(mat, "cull_flag", 0) != 0:
            continue
        if not mat.draws:
            continue
        s0 = mat.draws[0][1]
        tot = mat.draws[0][2] + sum(d[2] + 2 + (d[3] == 2) for d in mat.draws[1:])
        if s0 < 0 or s0 + tot > len(indices):
            continue
        used = set(indices[s0:s0 + tot])
        if not used:
            continue
        max_y = max(struct.unpack_from("<f", xb, st.vertex_offset + vi * st.stride + 4)[0] for vi in used)
        if max_y < 0.03:
            struct.pack_into("<H", xb, mat.offset + 10, 2)
            reordered = _reorder_strip_outward_winding(xb, st, indices[s0:s0 + tot], mat.draws)
            if reordered is not None:
                struct.pack_into(f"<{tot}H", xb, st.index_offset + s0 * 2, *reordered)
                state_word = struct.unpack_from("<I", xb, mat.offset + 0x0C)[0]
                struct.pack_into("<I", xb, mat.offset + 0x0C, (state_word & ~3) | 1)
            patched += 1
    return patched


def _canonicalize_pair_bytes(xpr_bytes, cat_bytes, pose_mats=None, asset=None):
    """Return `(xpr_canon_bytes, cat_canon_bytes)` normalized to DOA4 bone axes & record tags."""
    import numpy as np
    from doa3_importer.doa3_formats import Doa3Cat, Doa3Xpr
    from tools.doa2u_resources.deformation import joint_groups
    from tools.doa2u_resources.physics import Grid
    from cloth import regular_bias
    from doa2u_chain_writer import Chain, bindings, collision_records
    from doa2u_chain_bindings import rigid_objects
    from doa2u_accessory_writer import objects as acc_objects
    from doa2u_normal_writer import standalone as norm_standalone
    from soft_points import SoftPoints

    xpr = Doa3Xpr(xpr_bytes)
    cat = Doa3Cat(cat_bytes)
    cat.offsets = [0, cat.physics]
    basis = _bone_basis_map()
    ident = np.eye(3, dtype=np.float32)
    xb = bytearray(xpr_bytes)
    cb = bytearray(cat_bytes)
    _normalize_doa3_material_colors(xb, xpr, cat)
    _normalize_paired_hair_culling(xb, xpr, cat, chain_cls=Chain, bindings_fn=bindings)
    _normalize_leifang_braid_tip_zwrite(xb, xpr, cat, asset)
    _normalize_tag1_extra_frame_bone(cb, cat)
    _apply_asset_head_offset(xb, cb, xpr, cat, asset)
    _apply_asset_hair_collider_polish(cb, cat, asset)
    asset_lc = (asset or "").lower()
    if asset_lc == "kas10":
        _apply_kas10_modesty_texture(xb, xpr)
    elif asset_lc in _AYANE_NECK_BLEND_ASSETS:
        _apply_ayane_neck_seam_blend(xb, xpr, cat)

    obj_bone = {}
    for bank in cat.banks:
        for pair in bank["pairs"]:
            sel = pair["selector"]
            if sel < 32:
                obj_bone.setdefault(pair["object"], sel)
    for j in cat.joints:
        obj_bone[j["object"]] = j["bone1"]
    for e in cat.directory:
        t, o = e["tag"], e["offset"]
        if t in DOA3_UNSUPPORTED_PHYS_TAGS:
            continue
        if t == 1:
            if cat.data[o + 3] == 0:
                continue
            ch = Chain.read(cat, o)
            if ch.mode == 0:
                continue
            b = bindings(cat, ch)[0]
            tag_b, oi = struct.unpack_from("<hH", cat.data, b[0])
            if tag_b >= 0 or tag_b == -3:
                _, objs = rigid_objects(cat, ch, b)
                for r_oi in objs:
                    if 0 <= r_oi < len(xpr.objects):
                        obj_bone.setdefault(r_oi, ch.bone)
            elif 0 <= oi < len(xpr.objects):
                obj_bone.setdefault(oi, ch.bone)
        elif t == 2:
            g = Grid.read(cat, o)
            obj_bone.setdefault(g.header[4], g.header[2])
        elif t == 5:
            sp = SoftPoints.read(cat, o)
            obj_bone.setdefault(sp.mesh, sp.bone)
        elif t in (0, 3, 7, 8, 9, 12, 14):
            if t == 3 and (struct.unpack_from("<H", cat.data, o)[0] & 0xF000):
                continue
            for oi, bn in acc_objects(cat, t, o):
                if bn < 32 and 0 <= oi < len(xpr.objects):
                    obj_bone.setdefault(oi, bn)

    for oi, bone_idx in obj_bone.items():
        rot = basis.get(bone_idx)
        if rot is None or not (0 <= oi < len(xpr.objects)) or not xpr.objects[oi].streams:
            continue
        st = xpr.objects[oi].streams[0]
        arr = np.frombuffer(xb, dtype="<f4", count=st.count * 8, offset=st.vertex_offset).reshape(-1, 8).copy()
        arr[:, :3] = arr[:, :3] @ rot.T
        arr[:, 3:6] = arr[:, 3:6] @ rot.T
        xb[st.vertex_offset:st.vertex_offset + st.count * 32] = arr.astype("<f4").tobytes()

    for j in cat.joints:
        b1 = j["bone1"]
        b2 = DOA3_TO_DOA4_JOINT_BONES.get(j["bone2"], j["bone2"])
        r1 = basis.get(b1, ident)
        r2 = basis.get(b2, ident)
        if b1 not in basis and b2 not in basis:
            continue
        for ir in range(10):
            v = np.array(struct.unpack_from("<3f", cb, j["vertices"] + 16 * ir), dtype=np.float32)
            mat = r2 if ir in (1, 3, 5, 7, 8) else r1
            nv = mat @ v
            struct.pack_into("<3f", cb, j["vertices"] + 16 * ir, float(nv[0]), float(nv[1]), float(nv[2]))
        st = xpr.objects[j["object"]].streams[0]
        _, gs = joint_groups(cat.data, j, st)
        rec_off = j["vertices"] + 160
        for weight, recs in gs:
            if weight == 16:
                for k in range(len(recs)):
                    at = rec_off + k * 32
                    pv = r2 @ np.array(struct.unpack_from("<3f", cb, at), dtype=np.float32)
                    nv = r2 @ np.array(struct.unpack_from("<3f", cb, at + 16), dtype=np.float32)
                    struct.pack_into("<3f", cb, at, float(pv[0]), float(pv[1]), float(pv[2]))
                    struct.pack_into("<3f", cb, at + 16, float(nv[0]), float(nv[1]), float(nv[2]))
            rec_off += len(recs) * 32

    _apply_ayane_neck_spline_polish(xb, cb, xpr, cat, asset)
    _materialize_bone2_seam_copies(xb, cb, xpr, cat)

    seen_ptrs = set()
    for e in cat.directory:
        t, o = e["tag"], e["offset"]
        if t in DOA3_UNSUPPORTED_PHYS_TAGS:
            continue
        if t == 250:
            struct.pack_into("<H", cb, o, 0xFFFF)
        elif t == 251:
            oi, ptr = norm_standalone(cat, o)
            bn = obj_bone.get(oi)
            if bn in basis:
                _rotate_normal_seeds(cb, cat, ptr, basis[bn], seen_ptrs)
        elif t == 1:
            if cat.data[o + 3] == 0:
                continue
            ch = Chain.read(cat, o)
            if ch.mode == 0:
                continue
            if ch.pointers[0] and ch.pointers[0] not in seen_ptrs:
                seen_ptrs.add(ch.pointers[0])
                for col in collision_records(cat, ch.pointers[0]):
                    if col["bone"] in basis:
                        new_shape, nv = _transform_collider_values(col["shape"], col["values"], basis[col["bone"]])
                        cb[col["offset"] + 1] = new_shape
                        struct.pack_into("<6f", cb, col["offset"] + 4, *nv)
            if ch.bone in basis:
                rb = basis[ch.bone]
                field_offs = (0x14,) if ch.mode in (0, 4) else (0x14, 0x24)
                for field_off in field_offs:
                    v = np.array(struct.unpack_from("<3f", cb, o + field_off), dtype=np.float32)
                    nv = rb @ v
                    struct.pack_into("<3f", cb, o + field_off, float(nv[0]), float(nv[1]), float(nv[2]))
                b = bindings(cat, ch)[0]
                tag_b, _ = struct.unpack_from("<hH", cat.data, b[0])
                if tag_b in (-2, -1):
                    q_grav = _direct_chain_twist(ch.bone, rb, pose_mats=pose_mats)
                    _rotate_offset_groups(cb, b[1], ch.count, q_grav, seen_ptrs)
                    if b[4]:
                        _rotate_normal_seeds(cb, cat, b[4], rb, seen_ptrs)
        elif t == 2:
            g = Grid.read(cat, o)
            # Clear DOA3-only 0x40 bit at offset +8 (ignored by DOA4 runtime but rejected by `doa2u_grid_writer`).
            struct.pack_into("<I", cb, o + 8, g.header[8] & ~0x40)
            if g.pointers[5] and g.pointers[5] not in seen_ptrs:
                seen_ptrs.add(g.pointers[5])
                for col in collision_records(cat, g.pointers[5]):
                    if col["bone"] in basis:
                        new_shape, nv = _transform_collider_values(col["shape"], col["values"], basis[col["bone"]])
                        cb[col["offset"] + 1] = new_shape
                        struct.pack_into("<6f", cb, col["offset"] + 4, *nv)
            if g.header[2] in basis:
                rb = basis[g.header[2]]
                bias_old = regular_bias(cat, g)[0] if (g.pointers[2] and g.pointers[2] not in seen_ptrs) else None
                axis_old = cb[o + 1]
                axis_new = axis_old
                if axis_old in (0, 1, 2):
                    axis_new = int(np.abs(rb[:, axis_old]).argmax())
                    cb[o + 1] = axis_new
                    c5 = struct.unpack_from("<f", cb, o + 0x0C + 5 * 4)[0]
                    struct.pack_into("<f", cb, o + 0x0C + 5 * 4, float(c5 * float(rb[axis_new, axis_old])))
                if bias_old is not None:
                    seen_ptrs.add(g.pointers[2])
                    r64 = rb.astype(np.float64)
                    new_angles = []
                    for vec in bias_old:
                        rv = r64 @ np.array(vec, dtype=np.float64)
                        y, x = (rv[1], rv[2]) if axis_new == 0 else ((rv[2], rv[0]) if axis_new == 1 else (rv[1], rv[0]))
                        ang = round(math.atan2(y, x) * 65536.0 / math.tau) - (0x4000 if axis_new else 0)
                        new_angles.append(((ang + 0x8000) & 0xFFFF) - 0x8000)
                    struct.pack_into(f"<{len(new_angles)}i", cb, g.pointers[2], *new_angles)
                if g.pointers[8] and g.pointers[8] not in seen_ptrs:
                    seen_ptrs.add(g.pointers[8])
                    p8_ax, cx, cy, limit, mn, mx, _a, _b, _pmin, _pmax, step, unused, _mult = struct.unpack_from(
                        "<I2fi2f2B6x5f", cb, g.pointers[8]
                    )
                    if p8_ax in (0, 1, 2):
                        p8_new_ax = int(np.abs(rb[:, p8_ax]).argmax())
                        pt = np.zeros(3, dtype=np.float64)
                        pt[list(_CROSS_PLANES[p8_ax])] = (cx, cy)
                        pt = rb.astype(np.float64) @ pt
                        nc = _CROSS_PLANES[p8_new_ax]
                        step_new = float(step * float(rb[p8_new_ax, p8_ax]))
                        struct.pack_into(
                            "<I2fi2f2B6x5f",
                            cb,
                            g.pointers[8],
                            p8_new_ax,
                            float(pt[nc[0]]),
                            float(pt[nc[1]]),
                            limit,
                            mn,
                            mx,
                            0,
                            0,
                            1000.0,
                            1001.0,
                            step_new,
                            unused,
                            0.0,
                        )
                if g.pointers[3] and g.pointers[3] not in seen_ptrs:
                    seen_ptrs.add(g.pointers[3])
                    for ci in range(g.columns):
                        at = g.pointers[3] + ci * 16
                        v = np.array(struct.unpack_from("<3f", cb, at), dtype=np.float32)
                        nv = rb @ v
                        struct.pack_into("<3f", cb, at, float(nv[0]), float(nv[1]), float(nv[2]))
                if g.offset_mesh and g.pointers[9]:
                    _rotate_offset_groups(cb, g.pointers[9], g.columns * g.segments, rb, seen_ptrs)
                if g.pointers[6]:
                    _rotate_normal_seeds(cb, cat, g.pointers[6], rb, seen_ptrs)
        elif t == 5:
            sp = SoftPoints.read(cat, o)
            if sp.bone in basis and sp.pointers[0] and sp.pointers[0] not in seen_ptrs:
                seen_ptrs.add(sp.pointers[0])
                rb = basis[sp.bone]
                for pi in range(len(sp.bind_points)):
                    at = sp.pointers[0] + pi * 16
                    v = np.array(struct.unpack_from("<3f", cb, at), dtype=np.float32)
                    nv = rb @ v
                    struct.pack_into("<3f", cb, at, float(nv[0]), float(nv[1]), float(nv[2]))
            norm_bone = obj_bone.get(sp.mesh, sp.bone)
            if sp.pointers[3] and norm_bone in basis:
                _rotate_normal_seeds(cb, cat, sp.pointers[3], basis[norm_bone], seen_ptrs)

    return bytes(xb), bytes(cb)


_PATH_TABLE_CACHE: dict[str, list[str]] = {}
_AFS_TOC_CACHE: dict[tuple[str, int, int], list[tuple[int, int]]] = {}


def _get_cached_doa3_machine(xbe_path: str):
    """Return a cached `(Doa3Machine, path_table)` pair for `xbe_path`, reusing `_Doa3MachineShim`."""
    from doa3_importer.doa3_formats import read_xbe_path_table
    from doa3_importer.doa3_native import Machine

    xbe_abs = os.path.abspath(xbe_path)
    inst = _Doa3MachineShim._instance
    if inst is not None and inst[2] == xbe_abs:
        machine = inst[0]
    else:
        machine = Machine(xbe_abs, build="jp31")
        ptrs, blocks = _build_dim_table(machine.raw)
        _Doa3MachineShim._instance = (machine, _MemoryProxy(machine.u, ptrs, blocks), xbe_abs)
    path_table = _PATH_TABLE_CACHE.get(xbe_abs)
    if path_table is None:
        path_table = read_xbe_path_table(machine.raw)
        _PATH_TABLE_CACHE[xbe_abs] = path_table
    return machine, path_table


def _get_cached_afs_toc(afs_path: str, af) -> list[tuple[int, int]]:
    st = os.fstat(af.fileno())
    key = (os.path.normcase(os.path.abspath(afs_path)), st.st_size, st.st_mtime_ns)
    toc = _AFS_TOC_CACHE.get(key)
    if toc is not None:
        return toc
    hdr = af.read(8)
    if len(hdr) != 8:
        raise ValueError(f"Truncated AFS header in {afs_path}")
    magic, n_afs = struct.unpack("<4sI", hdr)
    if magic != b"AFS\0":
        raise ValueError(f"Invalid AFS magic in {afs_path}")
    if n_afs > 100000:
        raise ValueError(f"Unreasonable AFS entry count {n_afs} in {afs_path}")
    toc_raw = af.read(8 * n_afs)
    if len(toc_raw) != 8 * n_afs:
        raise ValueError(f"Truncated AFS TOC in {afs_path}")
    toc = list(struct.iter_unpack("<2I", toc_raw))
    _AFS_TOC_CACHE[key] = toc
    return toc


def _prepare_doa3_conversion(config_path):
    """Extract, decode, bind, and summarize a DOA3 costume from `loadfile.afs` into `cfg['output']`."""
    from tools.editor_paths import is_build_output
    from doa3_importer import sources
    from doa3_importer.doa3_formats import Doa3Cat, Doa3Xpr

    cfg = json.loads(Path(config_path).read_text(encoding="utf-8"))
    out = Path(cfg["output"]).resolve()
    if not is_build_output(out):
        raise ValueError(f"Output must live under DOA4_EDITOR_CACHE: {out}")
    out.mkdir(parents=True, exist_ok=False)

    doa3_root = sources.resolve_doa3_folder(cfg["source_directory"])
    xbe_path = os.path.abspath(os.environ["DOA2U_SOURCE_XBE"])
    afs_path = sources._find_entry_ci(doa3_root, sources.AFS_FILE.lower(), preferred=(sources.AFS_FILE,)) or os.path.join(
        doa3_root, sources.AFS_FILE
    )

    machine, path_table = _get_cached_doa3_machine(xbe_path)

    identity = machine.costume_resource(cfg["character"], cfg["costume_index"])
    entry_by_kind = {r["kind"]: r for r in identity["resources"]}
    asset = cfg["asset"]

    decoded = {}
    inputs = []
    with open(afs_path, "rb") as af:
        toc = _get_cached_afs_toc(afs_path, af)
        for ext in ("xpr", "cat"):
            res = entry_by_kind[ext]
            entry_idx = res["entry"]
            if entry_idx is None or not (0 <= entry_idx < len(toc)):
                raise ValueError(f"Missing {ext.upper()} entry for character={cfg['character']} index={cfg['costume_index']}")
            rel_name = path_table[entry_idx].replace("\\", "/").split("/")[-1].lower()
            expected_name = f"{asset}.{ext}".lower()
            if rel_name != expected_name:
                raise ValueError(f"AFS entry {entry_idx} is {rel_name!r}, expected {expected_name!r}")
            off, size = toc[entry_idx]
            af.seek(off)
            raw = af.read(size)
            in_sha = hashlib.sha256(raw).hexdigest()
            data_bytes = machine.decode(raw, ext)
            decoded[ext] = data_bytes
            (out / f"{asset}.{ext}").write_bytes(data_bytes)
            inputs.append(
                dict(
                    name=f"{asset}.{ext}",
                    archive=sources.AFS_FILE,
                    entry=entry_idx,
                    size=size,
                    input_sha256=in_sha,
                    decoded_sha256=hashlib.sha256(data_bytes).hexdigest(),
                )
            )

    xpr = Doa3Xpr(decoded["xpr"])
    cat = Doa3Cat(decoded["cat"])
    basis_bones = set(_BONE_BASIS_ROWS)
    pose_mats = None
    if any(
        e["tag"] == 1 and cat.data[e["offset"] + 3] != 0 and cat.data[e["offset"] + 1] in basis_bones
        for e in cat.directory
    ):
        pose_res = machine.pose(cfg["character"], [0.0] * 44)
        pose_mats = pose_res["matrices"] if isinstance(pose_res, dict) else pose_res
    resolved, validation = machine.bind(xpr, cat, cfg["character"])
    canon_xpr, canon_cat = _canonicalize_pair_bytes(resolved, decoded["cat"], pose_mats=pose_mats, asset=asset)
    (out / f"{asset}.xpr").write_bytes(canon_xpr)
    (out / f"{asset}-resolved.xpr").write_bytes(canon_xpr)
    (out / f"{asset}.cat").write_bytes(canon_cat)
    xpr = Doa3Xpr(canon_xpr)
    cat = Doa3Cat(canon_cat)

    objects = []
    for obj in xpr.objects:
        streams = []
        for s in obj.streams:
            if s.slot != 0:
                streams.append(dict(slot=s.slot, vertices=s.count, stride=s.stride))
                continue
            verts = xpr.vertices(s)
            faces, _ = xpr.faces(obj, s)
            streams.append(
                dict(
                    slot=s.slot,
                    vertices=s.count,
                    stride=s.stride,
                    triangles=len(faces),
                    min=[min(v[0][k] for v in verts) for k in range(3)],
                    max=[max(v[0][k] for v in verts) for k in range(3)],
                )
            )
        objects.append(
            dict(
                index=obj.index,
                weight_kind=obj.weight_kind,
                streams=streams,
                materials=[dict(textures=m.textures, selectors=m.selectors, state=m.state, flags=m.flags) for m in obj.materials],
            )
        )

    norm_cat = _CatAdapter(cat)
    report = dict(
        settings=cfg,
        inputs=inputs,
        source_native=validation,
        source_slot=identity,
        source_menu=None,
        objects=objects,
        textures=[vars(t) for t in xpr.textures],
        commands=norm_cat.commands,
        banks=norm_cat.banks,
        joints=norm_cat.joints,
        physics=norm_cat.directory,
        limits=["DOA3 loadfile.afs extraction and native JP 3.1 Unicorn bind verification only."],
    )
    (out / "source.json").write_text(json.dumps(report, indent=2) + "\n", encoding="utf-8")
    print(
        json.dumps(
            dict(
                output=str(out),
                inputs=inputs,
                native=validation,
                objects=len(xpr.objects),
                textures=len(xpr.textures),
                joints=len(norm_cat.joints),
                source_slot=identity,
            ),
            indent=2,
        ),
        flush=True,
    )


def _run_body_writer_patched(remaining, pivot):
    """Execute `doa2u_body_writer.py`, stripping eye-bone vertex shift when `pivot=True`."""
    spec = importlib.util.find_spec("doa2u_body_writer")
    loader = spec.loader if spec is not None else None
    if loader is None or not hasattr(loader, "get_source"):
        raise RuntimeError("Could not locate doa2u_body_writer source in engine.zip")
    source_text = loader.get_source("doa2u_body_writer")
    try:
        tree = _patch_tree(source_text, "doa2u_body_writer.py") if pivot else ast.parse(source_text, "doa2u_body_writer.py")
        tree = _patch_reflection_tree(tree, "doa2u_body_writer.py")
        code = compile(tree, "doa2u_body_writer.py", "exec", dont_inherit=True)
    except PivotRefused as exc:
        sys.stderr.write(f"{exc}\n")
        sys.exit(REFUSED_EXIT)
    if pivot:
        print("pivot: shift removed on eyes (17, 21) via AST patch", flush=True)
    mod = importlib.util.module_from_spec(importlib.machinery.ModuleSpec("doa2u_body_writer", loader=None))
    mod.__file__ = "doa2u_body_writer.py"
    sys.modules["doa2u_body_writer"] = mod
    sys.argv = ["doa2u_body_writer", *remaining]
    exec(code, mod.__dict__)
    mod.main()


def main(argv=None):
    parser = argparse.ArgumentParser()
    parser.add_argument("--build", type=Path)
    parser.add_argument("--output", type=Path)
    parser.add_argument("--pivot", action="store_true")
    parser.add_argument("--step-mode", action="store_true")
    parser.add_argument("--step", choices=SUPPORTED_STEPS)
    args, remaining = parser.parse_known_args(argv)

    if args.step_mode:
        if not args.step:
            parser.error("--step-mode requires --step")
        _bootstrap()
        _install_shims(pivot=args.pivot)
        if args.step == "prepare_doa2u_conversion":
            cfg_parser = argparse.ArgumentParser()
            cfg_parser.add_argument("--config", type=Path, required=True)
            cfg_args, _ = cfg_parser.parse_known_args(remaining)
            _prepare_doa3_conversion(cfg_args.config)
            return
        if args.step == "doa2u_body_writer":
            _run_body_writer_patched(remaining, pivot=args.pivot)
            return
        sys.argv = [args.step, *remaining]
        importlib.import_module(args.step).main()
        return

    if not args.build or not args.output:
        parser.error("Expected --build and --output (or --step-mode --step ...)")

    _bootstrap(args.output)
    spec_data = json.loads(args.build.read_text(encoding="utf-8"))
    if spec_data.get("source_executable"):
        os.environ["DOA2U_SOURCE_XBE"] = str(Path(spec_data["source_executable"]).resolve())

    cli = _install_shims(pivot=args.pivot)
    compile_package = importlib.import_module("doa2u_import_package").compile_package

    spec = cli.recipe(args.build)
    args.output.mkdir(parents=True, exist_ok=False)
    cli.save(args.output / "recipe.json", spec)
    cli.build(spec, args.output, validation="basic")
    compile_package(args.output, spec)


if __name__ == "__main__":
    main()
