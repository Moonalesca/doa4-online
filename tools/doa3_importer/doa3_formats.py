"""DOA3 binary format parsers: XBE path table, XPR0/MDL0/OBJ0 models, and CAT records.

Standard library only; zero game bytes. Interfaces (`Doa3Xpr`, `Doa3Cat`, dataclasses,
and helpers) mirror `tools/doa2u_resources/formats.py` so DOA3 assets plug cleanly into
downstream layout and native conversion pipelines.
"""
from dataclasses import dataclass
import math
import struct

_MAGIC_DIV7 = 0x24924925

_SUPPORTED_TEXTURE_FORMATS = (0x06, 0x0C, 0x0E, 0x0F)
_SUPPORTED_PHYS_TAGS = frozenset({0, 1, 2, 3, 4, 5, 9, 11, 13, 14, 250, 251, 252, 253, 254})

# Exact 0x049534 bytecode jump-index table for bytes 0xE0..0xFF in setup op 1 (0x049410).
# Cases: 0=literal 0xFF, 1=literal 0xFE, 2..8=select buffer (see _OP1_CASE_TO_BUF), 9=end, 10=literal byte.
_OP1_BYTE_CASE = (
    0, 1, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10,
    10, 10, 10, 10, 10, 10, 2, 3, 4, 5, 10, 6, 10, 7, 8, 9,
)
_OP1_BUF_SIZES = {1: 15, 2: 2, 3: 4, 4: 15, 5: 4, 6: 2, 7: 15}
_OP1_CASE_TO_BUF = {8: 1, 7: 2, 2: 3, 4: 4, 3: 5, 6: 6, 5: 7}


def unpack(data: bytes, offset: int, fmt: str) -> tuple:
    """Bounds-checked little-endian struct unpack raising ValueError on out-of-range reads."""
    size = struct.calcsize("<" + fmt)
    if offset < 0 or offset + size > len(data):
        raise ValueError(f"Out-of-range {fmt} at {offset:#x} (len={len(data):#x})")
    return struct.unpack_from("<" + fmt, data, offset)


def word(data: bytes, offset: int) -> int:
    """Read an unsigned little-endian 32-bit integer at `offset`."""
    return unpack(data, offset, "I")[0]


def _next_cat_key(k: int) -> int:
    """Exact 32-bit unsigned `(5 * k) // 7` PRNG step via Magic `0x24924925` (`0x049560`)."""
    t = (k * 5) & 0xFFFFFFFF
    mulhi = (t * _MAGIC_DIV7) >> 32
    return ((((t - mulhi) & 0xFFFFFFFF) >> 1) + mulhi) >> 2


@dataclass
class Stream:
    """Vertex/index stream descriptor for a DOA3 mesh object."""

    slot: int
    count: int
    vertex_offset: int
    index_count: int
    index_offset: int
    stride: int
    resource_offset: int
    descriptor: int
    weight_kind: int


@dataclass
class Material:
    """DOA3 OBJ material packet and draw-batch list."""

    offset: int
    size: int
    flags: int
    textures: list
    draws: list
    state: int
    colors: tuple
    selectors: list
    hide_flag: int = 0
    cull_flag: int = 0
    shader_mode: int = 0
    texture_flags: list | None = None
    batch_flags: int = 0


@dataclass
class MeshObject:
    """Parsed DOA3 `OBJ\\0` block."""

    index: int
    offset: int
    streams: list
    materials: list
    weight_kind: int


@dataclass
class Texture:
    """Parsed DOA3 Xbox D3D texture header."""

    index: int
    header_offset: int
    data_offset: int
    format: int
    width: int
    height: int
    mipmaps: int
    xbox_format: int = 0
    size_word: int = 0


@dataclass
class KnockoffRecord:
    """Parsed 0x34-byte Tag-0 physics knock-off prop record (`0x040BF0`)."""

    offset: int
    mode: int
    bone: int
    b2: int
    b3: int
    v0: tuple
    v1: tuple
    v2: tuple
    rot: tuple
    obj_idx: int


def read_xbe_path_table(xbe_bytes: bytes, table_va: int = 0x3001E0, count: int = 1174) -> list[str]:
    """Read `count` ASCII NUL-terminated path strings from an XBE `const char*` array at `table_va`."""
    if count < 0:
        raise ValueError(f"Negative path count {count}")
    if len(xbe_bytes) < 0x124 or xbe_bytes[:4] != b"XBEH":
        raise ValueError("Invalid or truncated XBEH header")

    base = word(xbe_bytes, 0x104)
    sec_cnt, sec_tbl_va = unpack(xbe_bytes, 0x11C, "2I")
    sec_tbl_off = sec_tbl_va - base
    if sec_tbl_off < 0 or sec_tbl_off + 56 * sec_cnt > len(xbe_bytes):
        raise ValueError("XBE section header table out of range")

    secs = []
    for i in range(sec_cnt):
        _, va, _, raddr, rsize, _ = unpack(xbe_bytes, sec_tbl_off + 56 * i, "6I")
        if rsize:
            if raddr > len(xbe_bytes) or raddr + rsize > len(xbe_bytes):
                raise ValueError(f"XBE section {i} raw range out of bounds")
            secs.append((va, raddr, rsize))

    def va_to_span(va: int) -> tuple[int, int]:
        for sva, raddr, rsize in secs:
            if sva <= va < sva + rsize:
                return raddr + (va - sva), raddr + rsize
        raise ValueError(f"Unmapped XBE virtual address {va:#x}")

    if count == 0:
        return []

    table_off, table_sec_end = va_to_span(table_va)
    if table_off + 4 * count > table_sec_end:
        raise ValueError(f"XBE pointer table at {table_va:#x} exceeds section bounds")

    ptrs = unpack(xbe_bytes, table_off, f"{count}I")
    paths: list[str] = []
    for ptr in ptrs:
        str_off, sec_end = va_to_span(ptr)
        nul = xbe_bytes.find(b"\x00", str_off, sec_end)
        if nul < 0:
            raise ValueError(f"Unterminated string at XBE VA {ptr:#x}")
        try:
            paths.append(xbe_bytes[str_off:nul].decode("ascii"))
        except UnicodeDecodeError as exc:
            raise ValueError(f"Non-ASCII string at XBE VA {ptr:#x}") from exc
    return paths


def decode_doa3_cat_header(raw: bytes, *, char_id: int | None = None) -> tuple[int, int, int, int, int]:
    """Decode a DOA3 `.cat` 20-byte header (`0x049560`) and optionally verify `char_id` (`0x0496D0`)."""
    if len(raw) < 20:
        raise ValueError(f"Truncated DOA3 CAT header ({len(raw)} bytes)")
    w0, w1, w2, w3, w4 = unpack(raw, 0, "5I")

    if char_id is not None:
        id_val = (w0 >> 4) & 0xFFFFFF
        if id_val != 0 and (id_val % 0x25) != char_id:
            raise ValueError(f"CAT char_id mismatch: header {id_val % 0x25}, expected {char_id}")

    k1 = 0 if w1 == 0x14 else (w0 >> 5) & 0xFFFFFFFF
    setup_off = w1 ^ k1
    k2 = _next_cat_key(k1)
    phys_off = w2 ^ k2
    k3 = _next_cat_key(k2)
    morph_off = w3 ^ k3
    k4 = _next_cat_key(k3)
    joint_off = w4 ^ k4

    offsets = (setup_off, phys_off, morph_off, joint_off)
    if not any(offsets):
        raise ValueError("Corrupt CAT header: all section offsets decode to zero")
    for name, off in zip(("setup", "physics", "morph", "joint"), offsets):
        if off != 0 and not (20 <= off < len(raw)):
            raise ValueError(f"Decoded CAT {name} offset {off:#x} out of range (len={len(raw):#x})")
    return (w0, setup_off, phys_off, morph_off, joint_off)


def normalize_doa3_cat_bytes(raw: bytes, *, char_id: int | None = None) -> bytes:
    """Return a copy of `raw` with decoded `(1, setup_off, phys_off, morph_off, joint_off)` in bytes 0..20."""
    _, setup_off, phys_off, morph_off, joint_off = decode_doa3_cat_header(raw, char_id=char_id)
    return struct.pack("<5I", 1, setup_off, phys_off, morph_off, joint_off) + bytes(raw[20:])


def _swizzled_rgba_to_linear(swizzled: bytes, width: int, height: int) -> bytes:
    """Unswizzle Xbox Morton-ordered A8R8G8B8 bytes into linear RGBA bytes (matching tools/doa2u_resources/textures.py)."""
    raw = bytearray(width * height * 4)

    def spread(value: int, axis: int) -> int:
        index = 0
        bit = 1
        dst = 1
        while bit < max(width, height):
            for idx_axis, extent in ((0, width), (1, height)):
                if bit < extent:
                    if idx_axis == axis and (value & bit):
                        index |= dst
                    dst <<= 1
            bit <<= 1
        return index

    xs = [spread(x, 0) for x in range(width)]
    ys = [spread(y, 1) for y in range(height)]
    for y in range(height):
        for x in range(width):
            p = (xs[x] | ys[y]) * 4
            b, g, r, a = swizzled[p:p + 4]
            q = (y * width + x) * 4
            raw[q:q + 4] = bytes((r, g, b, a))
    return bytes(raw)


def _texture_level_size(fmt: int, width: int, height: int) -> int:
    if fmt == 0x06:
        return width * height * 4
    if fmt == 0x0C:
        return ((width + 3) // 4) * ((height + 3) // 4) * 8
    if fmt in (0x0E, 0x0F):
        return ((width + 3) // 4) * ((height + 3) // 4) * 16
    raise ValueError(f"Unsupported source texture format {fmt:#x}")


def _dds_fallback(source: "Doa3Xpr", tex: Texture) -> bytes:
    """Pure-Python Xbox texture-to-DDS decoder matching `tools/doa2u_resources/textures.py`."""
    w, h = tex.width, tex.height
    if w <= 0 or h <= 0 or (w & (w - 1)) or (h & (h - 1)) or not (1 <= tex.mipmaps <= max(w, h).bit_length()):
        raise ValueError("Unsupported source texture dimensions/mip count")

    at = tex.data_offset
    images = []
    for level in range(tex.mipmaps):
        lw, lh = max(1, w >> level), max(1, h >> level)
        size = _texture_level_size(tex.format, lw, lh)
        if at < 0 or at + size > len(source.data):
            raise ValueError("Texture level outside resource")
        chunk = source.data[at:at + size]
        raw = _swizzled_rgba_to_linear(chunk, lw, lh) if tex.format == 0x06 else chunk
        images.append(raw)
        at += size

    compressed = tex.format != 0x06
    pitch = _texture_level_size(tex.format, w, h) if compressed else w * 4
    flags = 0x1007 | (0x80000 if compressed else 8) | (0x20000 if tex.mipmaps > 1 else 0)
    header = struct.pack("<7I", 124, flags, h, w, pitch, 0, tex.mipmaps) + bytes(44)
    if compressed:
        fourcc = {0x0C: b"DXT1", 0x0E: b"DXT3", 0x0F: b"DXT5"}[tex.format]
        header += struct.pack("<II4s5I", 32, 4, fourcc, 0, 0, 0, 0, 0)
    else:
        header += struct.pack("<8I", 32, 0x41, 0, 32, 0xFF, 0xFF00, 0xFF0000, 0xFF000000)
    header += struct.pack("<5I", 0x401008 if tex.mipmaps > 1 else 0x1000, 0, 0, 0, 0)
    return b"DDS " + header + b"".join(images)


class Doa3Xpr:
    """DOA3 `XPR0`/`MDL\\0`/`OBJ\\0` parser compatible with `tools.doa2u_resources.formats.Xpr`."""

    def __init__(self, data: bytes):
        self.data = bytes(data)
        if self.data[:4] != b"XPR0":
            raise ValueError("Expected an Xbox XPR0 resource")
        self.total_size, self.payload = unpack(self.data, 4, "2I")
        self.header_size = self.payload
        if not 0x14 <= self.payload <= self.total_size <= len(self.data):
            raise ValueError("Invalid XPR0 extents")

        self.vertex_headers: list[int] = []
        self.texture_headers: list[int] = []
        users: list[tuple[int, int]] = []
        p = 12
        while True:
            if p + 4 > self.payload:
                raise ValueError("XPR0 resource list lacks 0xFFFFFFFF terminator")
            common = word(self.data, p)
            if common == 0xFFFFFFFF:
                break
            if common in (0x80000000, 0x80000001):
                csz = word(self.data, p + 4)
                users.append((p + 8, csz))
                p += 8 + csz
            else:
                rtype = (common >> 16) & 7
                if rtype == 0:
                    self.vertex_headers.append(p)
                    p += 12
                elif rtype == 4:
                    self.texture_headers.append(p)
                    p += 20
                elif rtype == 3:
                    p += 12
                else:
                    raise ValueError(f"Unsupported XPR0 resource type {common:#x} at {p:#x}")
            if p >= self.payload:
                raise ValueError("XPR0 resource list exceeds header")

        mdl = next((up for up, _ in users if self.data[up:up + 4] == b"MDL\0"), None)
        if mdl is None:
            raise ValueError("Missing MDL\\0 user block in DOA3 XPR0")
        self.mdl = mdl
        self.base = self.mdl - 20

        self.objects: list[MeshObject] = []
        self.textures: list[Texture] = []
        self._parse_textures()
        self._parse_objects()

    def _parse_textures(self) -> None:
        for i, p in enumerate(self.texture_headers):
            _, rel, _, fmt, size_word = unpack(self.data, p, "5I")
            code = (fmt >> 8) & 0xFF
            if code not in _SUPPORTED_TEXTURE_FORMATS:
                raise ValueError(f"Unsupported texture format {code:#x} at {p:#x}")
            if size_word:
                w = (size_word & 0xFFF) + 1
                h = ((size_word >> 12) & 0xFFF) + 1
            else:
                w = 1 << ((fmt >> 20) & 0xF)
                h = 1 << ((fmt >> 24) & 0xF)
            mips = max(1, (fmt >> 16) & 0xF)
            if w <= 0 or h <= 0 or (w & (w - 1)) or (h & (h - 1)) or mips > max(w, h).bit_length():
                raise ValueError(f"Invalid texture dimensions {w}x{h} mips={mips} at {p:#x}")
            data_off = self.payload + rel
            need = sum(_texture_level_size(code, max(1, w >> lvl), max(1, h >> lvl)) for lvl in range(mips))
            if data_off < self.payload or data_off + need > len(self.data):
                raise ValueError(f"Texture {i} data out of bounds")
            self.textures.append(Texture(i, p, data_off, code, w, h, mips, fmt, size_word))

    def _parse_objects(self) -> None:
        n_vbh, n_txh, _, n_obj = unpack(self.data, self.mdl + 4, "4I")
        if self.mdl + 20 + 4 * n_obj > self.payload:
            raise ValueError("MDL object pointer table exceeds header")
        if n_vbh != len(self.vertex_headers) or n_txh != len(self.texture_headers):
            raise ValueError("MDL resource counts disagree with XPR0 headers")

        obj_ptrs = unpack(self.data, self.mdl + 20, f"{n_obj}I")
        vbindex = 0
        for i, raw_off in enumerate(obj_ptrs):
            o = self.base + raw_off
            if o < 0 or o + 0x64 > self.payload or self.data[o:o + 4] != b"OBJ\0":
                raise ValueError(f"Invalid OBJ\\0 marker for object {i} at {o:#x}")
            if unpack(self.data, o + 4, "2I") != (0, 0):
                raise ValueError(f"Unsupported DOA3 weight_kind on object {i}")

            streams: list[Stream] = []
            for slot in range(4):
                desc = o + 0x10 + slot * 16
                n_verts, _, n_indices, ib_rel = unpack(self.data, desc, "4I")
                if slot > 0:
                    if n_verts or n_indices:
                        raise ValueError(f"Unsupported secondary stream slot {slot} on object {i}")
                    continue
                if not n_verts:
                    continue
                if vbindex >= len(self.vertex_headers):
                    raise ValueError("Missing vertex header for object stream")
                header = self.vertex_headers[vbindex]
                vbindex += 1
                vb_off = self.payload + word(self.data, header + 4)
                ib_off = self.base + ib_rel
                if vb_off < self.payload or vb_off + n_verts * 32 > len(self.data):
                    raise ValueError(f"Vertex buffer out of bounds on object {i}")
                if ib_off < 0 or ib_off + n_indices * 2 > len(self.data):
                    raise ValueError(f"Index buffer out of bounds on object {i}")
                streams.append(Stream(slot, n_verts, vb_off, n_indices, ib_off, 32, header, desc, 0))

            materials = self._parse_materials(i, o + 0x60, streams[0] if streams else None)
            self.objects.append(MeshObject(i, o, streams, materials, 0))

        if vbindex != len(self.vertex_headers):
            raise ValueError("Unused vertex descriptor in XPR0")

    def _parse_materials(self, obj_idx: int, mp: int, stream: Stream | None) -> list[Material]:
        materials: list[Material] = []
        indices = unpack(self.data, stream.index_offset, f"{stream.index_count}H") if stream else ()
        while True:
            if mp + 4 > self.payload:
                raise ValueError(f"Material list exceeds header on object {obj_idx}")
            flags = word(self.data, mp)
            if flags == 0:
                break
            next_dwords = word(self.data, mp + 4)
            size = next_dwords * 4
            if size < 0x6C or mp + size > self.payload:
                raise ValueError(f"Invalid material packet size {size:#x} at {mp:#x}")

            hide_flag, cull_flag = unpack(self.data, mp + 8, "2H")
            state = word(self.data, mp + 0x0C)
            shader_mode = unpack(self.data, mp + 0x20, "i")[0]
            colors = unpack(self.data, mp + 0x24, "17f")
            nt = word(self.data, mp + 0x68)
            if nt > 4 or 0x6C + nt * 16 > size:
                raise ValueError(f"Invalid material texture count {nt} at {mp:#x}")

            textures: list[int] = []
            selectors: list[int] = []
            texture_flags: list[tuple[int, int]] = []
            for t in range(nt):
                t_idx, t_stage, t_sel, t_pad = unpack(self.data, mp + 0x6C + t * 16, "4I")
                if t_idx != 0x888 and t_idx >= len(self.texture_headers):
                    raise ValueError(f"Material texture index {t_idx} out of range at {mp:#x}")
                textures.append(t_idx)
                selectors.append(t_sel)
                texture_flags.append((t_stage, t_pad))

            dp = mp + 0x6C + nt * 16
            end_mp = mp + size
            draws: list[tuple[int, int, int, int]] = []
            batch_flags = 0
            while dp < end_mp:
                if dp + 8 > end_mp:
                    raise ValueError(f"Truncated draw batch header at {dp:#x}")
                n_strips, batch_flags = unpack(self.data, dp, "2I")
                dp += 8
                if n_strips == 0:
                    if dp == end_mp:
                        break
                    raise ValueError(f"Unexpected trailing bytes in material packet at {dp:#x}")
                if dp + n_strips * 16 > end_mp:
                    raise ValueError(f"Truncated draw strip records at {dp:#x}")
                for j in range(n_strips):
                    _, st_start, st_tri, st_flg = unpack(self.data, dp + j * 16, "4I")
                    draws.append((0, st_start, st_tri + 2, st_flg))
                dp += n_strips * 16
            if dp != end_mp:
                raise ValueError(f"Material packet misalignment at {mp:#x}")

            if draws and stream is not None:
                start = draws[0][1]
                total_len = draws[0][2] + sum(d[2] + 2 + (d[3] == 2) for d in draws[1:])
                if start + total_len > stream.index_count:
                    raise ValueError(f"Draw indices exceed stream on object {obj_idx}")
                if total_len and max(indices[start:start + total_len]) >= stream.count:
                    raise ValueError(f"Draw vertex index exceeds vertex count on object {obj_idx}")

            materials.append(Material(
                offset=mp,
                size=size,
                flags=flags,
                textures=textures,
                draws=draws,
                state=state,
                colors=colors,
                selectors=selectors,
                hide_flag=hide_flag,
                cull_flag=cull_flag,
                shader_mode=shader_mode,
                texture_flags=texture_flags,
                batch_flags=batch_flags,
            ))
            mp = end_mp
        return materials

    def vertices(self, stream: Stream) -> list[tuple[tuple, tuple, tuple]]:
        """Decode rigid 32-byte vertices `(pos, normal, uv)` from stream 0."""
        if stream.slot != 0:
            raise ValueError("DOA3 vertex decoding supports stream slot 0 only")
        result = []
        for i in range(stream.count):
            p = stream.vertex_offset + i * stream.stride
            pos = unpack(self.data, p, "3f")
            normal = unpack(self.data, p + 12, "3f")
            uv = unpack(self.data, p + 24, "2f")
            if not all(map(math.isfinite, pos + normal + uv)):
                raise ValueError(f"Non-finite vertex at {p:#x}")
            result.append((pos, normal, uv))
        return result

    def faces(self, obj: MeshObject, stream: Stream) -> tuple[list[tuple[int, int, int]], list[int]]:
        """Extract triangle faces and material indices with DOA3 concatenated strip parity."""
        indices = unpack(self.data, stream.index_offset, f"{stream.index_count}H")
        faces: list[tuple[int, int, int]] = []
        materials: list[int] = []
        for mi, material in enumerate(obj.materials):
            if not material.draws or material.draws[0][0] != stream.slot:
                continue
            start = material.draws[0][1]
            total_len = material.draws[0][2] + sum(d[2] + 2 + (d[3] == 2) for d in material.draws[1:])
            if start + total_len > len(indices):
                raise ValueError("Draw extends beyond index buffer")
            for k in range(total_len - 2):
                a, b, c = indices[start + k:start + k + 3]
                if k & 1:
                    a, b = b, a
                if max(a, b, c) >= stream.count:
                    raise ValueError(f"Object {obj.index}: vertex index out of bounds")
                if len({a, b, c}) == 3:
                    faces.append((a, b, c))
                    materials.append(mi)
        return faces, materials

    def texture_dds(self, tex: Texture) -> bytes:
        """Convert `tex` to a standard DDS byte buffer (via `tools.doa2u_resources.textures` or stdlib fallback)."""
        try:
            from tools.doa2u_resources.textures import dds as engine_dds
        except ImportError:
            return _dds_fallback(self, tex)
        return engine_dds(self, tex)


class Doa3Cat:
    """DOA3 `.cat` parser with automatic PRNG header decode and DOA2U-compatible attributes."""

    def __init__(self, data: bytes, *, char_id: int | None = None):
        self.data = bytes(data)
        self.w0, self.setup, self.physics, self.apv, self.joint = decode_doa3_cat_header(self.data, char_id=char_id)
        self.morph = self.apv
        self.has_lnk = bool(
            self.apv and self.apv + 4 <= len(self.data) and self.data[self.apv:self.apv + 4] == b"LNK\0"
        )
        self.setup_flags = 0
        self.commands: list[dict] = []
        self.op1_buffers: dict[int, list[int]] = {}
        self.banks: list[dict] = []
        self.material_rules: list[dict] = []
        self.directory: list[dict] = []
        self.knockoffs: list[KnockoffRecord] = []
        self.joints: list[dict] = []

        self._parse_setup()
        self._parse_physics()
        self._parse_joints()

    def _parse_setup(self) -> None:
        if not self.setup:
            return
        self.setup_flags = word(self.data, self.setup)
        p = self.setup + 4
        limit = self.physics if self.physics and self.physics > self.setup else len(self.data)
        while True:
            if p + 4 > limit:
                raise ValueError("CAT setup exceeds section without 0 terminator")
            opcode = word(self.data, p)
            p += 4
            if opcode == 0:
                break
            if opcode > 18:
                raise ValueError(f"Unsupported CAT setup opcode {opcode} at {p - 4:#x}")
            operand = None
            payload = None
            if opcode in (1, 3, 4):
                if p + 4 > limit:
                    raise ValueError(f"Truncated operand for CAT setup opcode {opcode}")
                operand = word(self.data, p)
                p += 4
                payload = self.setup + operand if operand else 0
                if payload and not (self.setup <= payload < len(self.data)):
                    raise ValueError(f"CAT setup opcode {opcode} payload {payload:#x} out of range")
            self.commands.append(dict(opcode=opcode, operand=operand, payload=payload))
            if opcode == 1 and payload:
                self._decode_op1_banks(payload)
            elif opcode == 3 and payload:
                self._decode_material_rules(payload)

    def _decode_op1_banks(self, offset: int) -> None:
        bufs = {bid: [-1] * sz for bid, sz in _OP1_BUF_SIZES.items()}
        cur = 1
        pos = 0
        p = offset
        while p < len(self.data):
            b = self.data[p]
            p += 1
            if b >= 0xE0:
                case = _OP1_BYTE_CASE[b - 0xE0]
                if case == 9:
                    break
                if case in _OP1_CASE_TO_BUF:
                    cur = _OP1_CASE_TO_BUF[case]
                    pos = 0
                    continue
                if case == 0:
                    b = 0xFF
                elif case == 1:
                    b = 0xFE
            if pos < len(bufs[cur]):
                bufs[cur][pos] = b
                pos += 1
        else:
            raise ValueError(f"Unterminated op 1 bone-map bytecode at {offset:#x}")

        self.op1_buffers = bufs
        ordinary_pairs = []
        for bone, obj in enumerate(bufs[1]):
            if 0 <= obj < 0xF0:
                ordinary_pairs.append(dict(kind=1, selector=bone, object=obj))
        for bone, obj in zip((17, 21), bufs[2]):
            if 0 <= obj < 0xF0:
                ordinary_pairs.append(dict(kind=1, selector=bone, object=obj))
        for bone, obj in zip((24, 25), bufs[6]):
            if 0 <= obj < 0xF0:
                ordinary_pairs.append(dict(kind=1, selector=bone, object=obj))
        if ordinary_pairs:
            self.banks.append(dict(opcode=1, pairs=ordinary_pairs))

        # DOA3 op1 buffer 4 holds 1-meter extruded OG Xbox stencil shadow-volume prisms (z in [-1, 0], UV=(0,0));
        # op1 buffer 7 holds the genuine 15-bone textured low-poly 3D body proxy (matching DOA2U opcode=9 & DOA4 Sec 2/4).
        shadow_pairs = [
            dict(kind=1, selector=bone, object=obj)
            for bone, obj in enumerate(bufs[7])
            if 0 <= obj < 0xF0
        ]
        if shadow_pairs:
            self.banks.append(dict(opcode=9, pairs=shadow_pairs))

    def _decode_material_rules(self, offset: int) -> None:
        p = offset
        while p < len(self.data):
            mode = self.data[p]
            if mode == 0xFF:
                break
            if p + 0x4C > len(self.data):
                raise ValueError(f"Truncated op 3 material rule at {p:#x}")
            mode, flag, obj_idx, mat_idx, shader_mode, b7 = unpack(self.data, p, "2B2HbB")
            colors = unpack(self.data, p + 8, "17f")
            self.material_rules.append(dict(
                offset=p,
                mode=mode,
                flag=flag,
                object=obj_idx,
                material=mat_idx,
                shader_mode=shader_mode,
                extra_flag=b7,
                colors=colors,
            ))
            p += 0x4C
        else:
            raise ValueError(f"Unterminated op 3 material rule list at {offset:#x}")

    def _parse_physics(self) -> None:
        if not self.physics:
            return
        p = self.physics
        prev_tag: int | None = None
        while p < len(self.data):
            raw_tag = self.data[p]
            if raw_tag == 0xFF:
                break
            if p + 8 > len(self.data):
                raise ValueError(f"Truncated CAT physics directory entry at {p:#x}")
            rel = unpack(self.data, p + 4, "i")[0]
            p += 8
            if raw_tag == 0xFE:
                if prev_tag is None:
                    raise ValueError("CAT physics 0xFE repeat without preceding tag")
                if rel == -1:
                    continue
                # 0xFE (254) marks a mutually exclusive alternative descriptor for the preceding
                # primary physics entry (e.g. Kasumi's left-hand drawn sword & string variants on
                # kas00/kas01, or alternate Tag-2 skirt grids / Tag-0 knock-offs). Preserve tag=254
                # so downstream layout/writers match DOA2U and select only the primary descriptor.
                tag = 0xFE
                is_repeat = True
            else:
                tag = raw_tag
                prev_tag = raw_tag
                is_repeat = False
            if tag not in _SUPPORTED_PHYS_TAGS:
                raise ValueError(f"Unsupported CAT physics tag {tag} at {p - 8:#x}")
            abs_off = self.physics + rel if rel != 0 else 0
            if abs_off != 0 and not (self.physics <= abs_off < len(self.data)):
                raise ValueError(f"CAT physics tag {tag} pointer {abs_off:#x} out of range")
            self.directory.append(dict(tag=tag, offset=abs_off, raw_tag=raw_tag, is_repeat=is_repeat))
            if tag == 0 and abs_off != 0:
                if abs_off + 0x34 > len(self.data):
                    raise ValueError(f"Truncated Tag-0 knock-off record at {abs_off:#x}")
                mode, bone, b2, b3 = unpack(self.data, abs_off, "4B")
                v0 = unpack(self.data, abs_off + 0x04, "3f")
                v1 = unpack(self.data, abs_off + 0x10, "3f")
                v2 = unpack(self.data, abs_off + 0x1C, "3f")
                if not all(map(math.isfinite, v0 + v1 + v2)):
                    raise ValueError(f"Non-finite Tag-0 knock-off vector at {abs_off:#x}")
                rx, ry, rz, obj_idx = unpack(self.data, abs_off + 0x2C, "3hH")
                self.knockoffs.append(KnockoffRecord(
                    offset=abs_off,
                    mode=mode,
                    bone=bone,
                    b2=b2,
                    b3=b3,
                    v0=v0,
                    v1=v1,
                    v2=v2,
                    rot=(rx, ry, rz),
                    obj_idx=obj_idx,
                ))
        else:
            raise ValueError("CAT physics directory lacks 0xFF terminator")

    def _parse_joints(self) -> None:
        if not self.joint:
            return
        for i in range(16):
            ptr_off = self.joint + 4 * i
            if ptr_off + 4 > len(self.data):
                raise ValueError(f"Truncated CAT joint pointer table at {ptr_off:#x}")
            rel = word(self.data, ptr_off)
            if rel == 0:
                break
            rec_off = self.joint + rel
            if rec_off < self.joint or rec_off + 0x14 > len(self.data):
                raise ValueError(f"CAT joint record {rec_off:#x} out of range")
            pat_rel, verts_rel, obj_idx, bone1, raw_bone2, flags = unpack(self.data, rec_off, "2I4B")
            bone2 = raw_bone2 ^ 7 if flags == 0 and raw_bone2 in (0x13, 0x14) else raw_bone2
            pat = self.joint + pat_rel if pat_rel else 0
            verts = self.joint + verts_rel if verts_rel else 0
            if (pat and not (self.joint <= pat < len(self.data))) or (
                verts and not (self.joint <= verts < len(self.data))
            ):
                raise ValueError(f"CAT joint sub-pointer out of range at {rec_off:#x}")
            self.joints.append(dict(
                offset=rec_off,
                pattern=pat,
                vertices=verts,
                object=obj_idx,
                bone1=bone1,
                bone2=bone2,
                raw_bone2=raw_bone2,
                flags=flags,
            ))
