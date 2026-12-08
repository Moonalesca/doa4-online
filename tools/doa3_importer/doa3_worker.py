"""Isolated DOA3 costume conversion worker with read-only engine.zip bootstrap and shims."""
import argparse
import ast
import copy
import hashlib
import importlib
import importlib.util
import io
import json
import os
from pathlib import Path
import pkgutil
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
_LNK_SLOTS = (
    (0, 6, 8, 5, True),
    (1, 7, 9, 11, True),
    (2, 1, None, 1, False),
    (3, 3, None, 1, False),
    (4, 4, None, 0, False),
)
_EYE_SHIFT_BONE_DIM = {0: 0, 1: 1, 2: 2, 3: 3, 4: 4, 5: 5, 6: 6, 7: 7, 8: 8, 9: 9, 10: 10, 11: 11, 12: 12, 13: 13, 14: 14, 17: 15, 21: 16}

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


def _strip_eye_shift_from_tree(tree):
    """AST-remove `verts[:, :3] += delta` inside `if bone in (17, 21):` in body writer."""
    removed = 0
    for node in ast.walk(tree):
        if not isinstance(node, ast.If):
            continue
        new_body = []
        for stmt in node.body:
            if (
                isinstance(stmt, ast.AugAssign)
                and isinstance(stmt.op, ast.Add)
                and isinstance(stmt.target, ast.Subscript)
                and isinstance(stmt.target.value, ast.Name)
                and stmt.target.value.id == "verts"
                and isinstance(stmt.value, ast.Name)
                and stmt.value.id == "delta"
            ):
                removed += 1
                continue
            new_body.append(stmt)
        if len(new_body) != len(node.body):
            node.body = new_body or [ast.Pass()]
    return removed


def patch_source(source_text):
    """Return `doa2u_body_writer` source with eye-bone vertex translation removed via AST."""
    tree = ast.parse(source_text)
    removed = _strip_eye_shift_from_tree(tree)
    if not removed:
        raise RuntimeError("Could not find eye-shift assignment (`verts[:, :3] += delta`) to remove in doa2u_body_writer")
    ast.fix_missing_locations(tree)
    return ast.unparse(tree)


def _bootstrap(output_dir=None):
    """Add read-only engine.zip and IMPORTER_ROOT cleanly without mutating engine files."""
    if os.environ.get("DOA4_EDITOR_BUNDLE"):
        internal_dir = Path(os.environ["DOA4_EDITOR_BUNDLE"]).resolve()
    else:
        internal_dir = Path(sys.executable).resolve().parents[1]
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


def _channels(cat, model):
    """Extract DOA2U-shape morph channels (`0..4`) from DOA3 `LNK\\0` (or `[]` when absent)."""
    if not getattr(cat, "has_lnk", False):
        return []
    raw_cat = getattr(cat, "_raw", cat)
    data = raw_cat.data
    lnk_base = raw_cat.morph + 0x20
    ptrs = struct.unpack_from("<10i", data, lnk_base)
    op1 = raw_cat.op1_buffers.get(1) or []
    result = []

    for out_idx, pos_slot, nrm_slot, bone_idx, mirror in _LNK_SLOTS:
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

        # Slot 4 (chest) in DOA3 stores neutral in `base` (`sample=None`) and 2 endpoints in `0, 1`,
        # whereas DOA2U `doa2u_body_writer` expects 3 poses `[neutral, endpointA, endpointB]`.
        if out_idx == 4:
            sample_keys = [None, 0, 1][:1 + p_ns]
            while len(sample_keys) < 3:
                sample_keys.append(None)
        else:
            sample_keys = list(range(p_ns))

        # Order chest endpoints cleanly `[neutral, negative/down, positive/up]` before writer's `(0, 2, 1)` swap?
        # Keep raw `[None, 0, 1]` and check native delta signs; native slot 4 `0` (+Y) and `1` (-Y) already match DOA2U!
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
    """Translate DOA3 `LNK+0x14` request tables into DOA2U `apa\\0` descriptor dicts."""
    if not getattr(cat, "has_lnk", False):
        return []
    raw_cat = getattr(cat, "_raw", cat)
    data = raw_cat.data
    lnk = raw_cat.morph
    hdr = struct.unpack_from("<8I", data, lnk)
    p14 = lnk + hdr[5]
    cnt = struct.unpack_from("<I", data, p14)[0]
    ptrs = struct.unpack_from(f"<{cnt}I", data, p14 + 4)

    result = []
    # DOA3 p14[2], p14[3] hold left/right hand animation request maps of 28 slots each.
    for idx in range(min(cnt, 4)):
        if idx < 2:
            continue
        off = p14 + ptrs[idx]
        n_samples, n_req = struct.unpack_from("<2I", data, off)
        pairs = [struct.unpack_from("<2I", data, off + 8 + j * 8) for j in range(n_req)]
        seq_rules = {}
        mapping = []
        rules = []
        for req_len, abs_rel in pairs:
            if req_len == 0:
                mapping.append((-1, -1))
                continue
            seq_off = p14 + abs_rel
            poses = tuple(struct.unpack_from(f"<{req_len}i", data, seq_off))
            first_pose = _signed_i8(poses[0]) if poses else -1
            rule_idx = seq_rules.get(poses)
            if rule_idx is None:
                rule_idx = len(rules)
                seq_rules[poses] = rule_idx
                # Encode DOA2U APA transitions `(pose, op in 0..2, duration, 0)`.
                steps = []
                for step_i, pval in enumerate(poses):
                    op = 0 if step_i == 0 else 1
                    steps.append((_signed_i8(pval), op, 2, 0))
                rules.append((0, steps))
            mapping.append((first_pose, _signed_i8(rule_idx)))
        result.append(dict(mapping=mapping, rules=rules))
    return result


class _XprAdapter:
    """Non-mutating wrapper around `Doa3Xpr` adapting DOA3 `[5]`/`0x888` untextured materials."""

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
        self.setup = cat.setup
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
        # and Tag-250 copies targeting undrawn op1[7] LOD meshes.
        raw_data = self.data
        primary_objs = {
            o
            for bid in (1, 2, 4, 5, 6)
            for o in (cat.op1_buffers.get(bid) or [])
            if 0 <= o < 0xF0
        }
        primary_objs.update(j["object"] for j in cat.joints)
        primary_objs.update(struct.unpack_from("<H", raw_data, e["offset"])[0] for e in cat.directory if e["tag"] == 3)
        lod_objs = {o for o in (cat.op1_buffers.get(7) or []) if 0 <= o < 0xF0} - primary_objs
        filtered = []
        for e in cat.directory:
            t, o = e["tag"], e["offset"]
            if t in DOA3_UNSUPPORTED_PHYS_TAGS:
                continue
            if t == 1 and o + 4 <= len(raw_data) and raw_data[o + 3] == 0:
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
            ci = channel.index
            slot = {0: 6, 1: 7, 2: 1, 3: 3, 4: 4}[ci]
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


def _wrap_arm_roll_module():
    """Adapt `doa2u_arm_roll_package` for DOA3 costumes that omit `(5, 24)`/`(11, 25)` wrist joints."""
    arm_mod = importlib.import_module("doa2u_arm_roll_package")
    if getattr(arm_mod, "_doa3_wrapped", False):
        return arm_mod
    import numpy as np

    ArmRollUnsupported = arm_mod.ArmRollUnsupported
    from tools.doa2u_resources.formats import Cat, Xpr as Source
    from tools.doa2u_resources.deformation import joint_groups
    from doa2u_layout import layout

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
                _, ix = np.where(np.linalg.norm(points[:, None] - arm_rest[None], axis=2) < 1e-4)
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

        asset = spec["source"]["asset"]
        target = spec["target"]["asset"]
        source = Source((build / "source" / (asset + "-resolved.xpr")).read_bytes())
        cat = Cat((build / "source" / (asset + ".cat")).read_bytes())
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

        candidate = rebuild(tpr, replacements, payload, [], vbs, [], extra_objects=extras)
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
    put = importlib.import_module("doa3_resource_writer").put
    normal_program = importlib.import_module("doa2u_normal_writer").normal_program
    soft_cls = soft_mod.SoftPoints

    def append_soft_doa3(block, cat, offset, bases, object_map):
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

    _wrap_arm_roll_module()
    _wrap_soft_writer_module()

    cli_mod = importlib.import_module("tools.doa2u_resources.cli")
    _isolate_cli(cli_mod, pivot=pivot)
    return cli_mod


def _transform_collider_values(shape, values, rot):
    """Transform DOA3 bone-local collider bounds/axes into canonical DOA4 bone coordinates."""
    import numpy as np

    r64 = rot.astype(np.float64)
    vals = list(values)
    if shape in (0, 1, 5):
        lo = r64 @ np.array([vals[0], vals[2], vals[4]], dtype=np.float64)
        hi = r64 @ np.array([vals[1], vals[3], vals[5]], dtype=np.float64)
        return (
            float(min(lo[0], hi[0])),
            float(max(lo[0], hi[0])),
            float(min(lo[1], hi[1])),
            float(max(lo[1], hi[1])),
            float(min(lo[2], hi[2])),
            float(max(lo[2], hi[2])),
        )
    if shape in (2, 6):
        axis = int(vals[0])
        cross = {0: (2, 1), 1: (0, 2), 2: (0, 1)}[axis]
        a = np.zeros(3, dtype=np.float64)
        a[list(cross)] = vals[1:3]
        a[axis] = vals[4]
        b = a.copy()
        b[axis] = vals[5]
        a = r64 @ a
        b = r64 @ b
        new_axis = int(np.abs(r64[:, axis]).argmax())
        nc = {0: (2, 1), 1: (0, 2), 2: (0, 1)}[new_axis]
        return (
            float(new_axis),
            float(a[nc[0]]),
            float(a[nc[1]]),
            float(vals[3]),
            float(min(a[new_axis], b[new_axis])),
            float(max(a[new_axis], b[new_axis])),
        )
    if shape == 3:
        p = r64 @ np.array(vals[:3], dtype=np.float64)
        return (float(p[0]), float(p[1]), float(p[2]), float(vals[3]), float(vals[4]), float(vals[5]))
    if shape == 4:
        p = r64 @ np.array(vals[:3], dtype=np.float64)
        radii = np.abs(r64) @ np.array(vals[3:6], dtype=np.float64)
        return (float(p[0]), float(p[1]), float(p[2]), float(radii[0]), float(radii[1]), float(radii[2]))
    raise ValueError(f"Unsupported rotated collider shape {shape}")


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


def _canonicalize_pair_bytes(xpr_bytes, cat_bytes):
    """Return `(xpr_canon_bytes, cat_canon_bytes)` normalized to DOA4 bone axes & record tags."""
    import numpy as np
    from doa3_importer.doa3_formats import Doa3Cat, Doa3Xpr
    from tools.doa2u_resources.deformation import joint_groups
    from tools.doa2u_resources.physics import Grid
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
            ch = Chain.read(cat, o)
            if ch.mode == 0:
                continue
            b = bindings(cat, ch)[0]
            tag_b, oi = struct.unpack_from("<hH", cat.data, b[0])
            if tag_b >= 0:
                _, objs = rigid_objects(cat, ch, b)
                for r_oi in objs:
                    obj_bone.setdefault(r_oi, ch.bone)
            else:
                obj_bone.setdefault(oi, ch.bone)
        elif t == 2:
            g = Grid.read(cat, o)
            obj_bone.setdefault(g.header[4], g.header[2])
        elif t == 5:
            sp = SoftPoints.read(cat, o)
            obj_bone.setdefault(sp.mesh, sp.bone)
        elif t in (0, 3, 7, 8, 9, 12, 14):
            for oi, bn in acc_objects(cat, t, o):
                if bn < 32:
                    obj_bone.setdefault(oi, bn)

    for oi, bone_idx in obj_bone.items():
        rot = basis.get(bone_idx)
        if rot is None or not xpr.objects[oi].streams:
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
            ch = Chain.read(cat, o)
            if ch.mode == 0:
                continue
            if ch.pointers[0] and ch.pointers[0] not in seen_ptrs:
                seen_ptrs.add(ch.pointers[0])
                for col in collision_records(cat, ch.pointers[0]):
                    if col["bone"] in basis:
                        nv = _transform_collider_values(col["shape"], col["values"], basis[col["bone"]])
                        struct.pack_into("<6f", cb, col["offset"] + 4, *nv)
            if ch.bone in basis:
                rb = basis[ch.bone]
                for field_off in (0x14, 0x24):
                    v = np.array(struct.unpack_from("<3f", cb, o + field_off), dtype=np.float32)
                    nv = rb @ v
                    struct.pack_into("<3f", cb, o + field_off, float(nv[0]), float(nv[1]), float(nv[2]))
                b = bindings(cat, ch)[0]
                tag_b, _ = struct.unpack_from("<hH", cat.data, b[0])
                if tag_b in (-2, -1):
                    _rotate_offset_groups(cb, b[1], ch.count, rb, seen_ptrs)
                    if b[4]:
                        _rotate_normal_seeds(cb, cat, b[4], rb, seen_ptrs)
        elif t == 2:
            g = Grid.read(cat, o)
            if g.pointers[5] and g.pointers[5] not in seen_ptrs:
                seen_ptrs.add(g.pointers[5])
                for col in collision_records(cat, g.pointers[5]):
                    if col["bone"] in basis:
                        nv = _transform_collider_values(col["shape"], col["values"], basis[col["bone"]])
                        struct.pack_into("<6f", cb, col["offset"] + 4, *nv)
            if g.header[2] in basis:
                rb = basis[g.header[2]]
                axis_old = cb[o + 1]
                if axis_old in (0, 1, 2):
                    axis_new = int(np.abs(rb[:, axis_old]).argmax())
                    cb[o + 1] = axis_new
                    c5 = struct.unpack_from("<f", cb, o + 0x0C + 5 * 4)[0]
                    struct.pack_into("<f", cb, o + 0x0C + 5 * 4, float(c5 * float(rb[axis_new, axis_old])))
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


def _prepare_doa3_conversion(config_path):
    """Extract, decode, bind, and summarize a DOA3 costume from `loadfile.afs` into `cfg['output']`."""
    from tools.editor_paths import is_build_output
    from doa3_importer import sources
    from doa3_importer.doa3_formats import Doa3Cat, Doa3Xpr, read_xbe_path_table
    from doa3_importer.doa3_native import Machine

    cfg = json.loads(Path(config_path).read_text(encoding="utf-8"))
    out = Path(cfg["output"]).resolve()
    if not is_build_output(out):
        raise ValueError(f"Output must live under DOA4_EDITOR_CACHE: {out}")
    out.mkdir(parents=True, exist_ok=False)

    doa3_root = sources.resolve_doa3_folder(cfg["source_directory"])
    xbe_path = os.path.abspath(os.environ["DOA2U_SOURCE_XBE"])
    afs_path = os.path.join(doa3_root, sources.AFS_FILE)

    xbe_bytes = Path(xbe_path).read_bytes()
    path_table = read_xbe_path_table(xbe_bytes)
    machine = Machine(xbe_path, build="jp31")

    identity = machine.costume_resource(cfg["character"], cfg["costume_index"])
    entry_by_kind = {r["kind"]: r for r in identity["resources"]}
    asset = cfg["asset"]

    decoded = {}
    inputs = []
    with open(afs_path, "rb") as af:
        magic, n_afs = struct.unpack("<4sI", af.read(8))
        if magic != b"AFS\0":
            raise ValueError(f"Invalid AFS magic in {afs_path}")
        toc = [struct.unpack("<2I", af.read(8)) for _ in range(n_afs)]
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
    resolved, validation = machine.bind(xpr, cat, cfg["character"])
    canon_xpr, canon_cat = _canonicalize_pair_bytes(resolved, decoded["cat"])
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
    loader = pkgutil.get_loader("doa2u_body_writer")
    if loader is None or not hasattr(loader, "get_source"):
        raise RuntimeError("Could not locate doa2u_body_writer source in engine.zip")
    source_text = loader.get_source("doa2u_body_writer")
    if pivot:
        source_text = patch_source(source_text)
        print("pivot: shift removed on eyes (17, 21) via AST patch", flush=True)
    mod = importlib.util.module_from_spec(importlib.machinery.ModuleSpec("doa2u_body_writer", loader=None))
    mod.__file__ = "doa2u_body_writer.py"
    sys.modules["doa2u_body_writer"] = mod
    sys.argv = ["doa2u_body_writer", *remaining]
    exec(compile(source_text, "doa2u_body_writer.py", "exec"), mod.__dict__)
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
