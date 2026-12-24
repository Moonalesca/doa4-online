"""Vectorized NumPy texture decoding and per-recipe source_rgba cache (Task 2).

Stdlib-only at import time: NumPy and third-party engine modules are loaded
lazily via importlib so tools/doa2u_importer stays standard-library only on host
Python and leaves third-party engine.zip untouched.
"""
from functools import lru_cache
import importlib
import struct

_DXT_ALIASES = {50: 6, 51: 18, 52: 19, 53: 20}
_TX2D_FORMATS = {
    6: (1, 4),
    18: (4, 8),
    19: (4, 16),
    20: (4, 16),
    50: (1, 4),
    51: (4, 8),
    52: (4, 16),
    53: (4, 16),
}
_SOURCE_TO_XPR2_FMT = {6: 6, 12: 18, 14: 19, 15: 20}
_REQUIRED_ATTRS = (
    ("doa2u_texture_writer", ("rgba_level", "source_rgba", "texture")),
    ("tools.doa4_resources.textures", ("decode",)),
    ("doa3_resource_writer", ("decode",)),
    ("tools.doa2u_resources.textures", ("levels",)),
)


def _swap_endian_blocks(np, blocks, bpp, mode):
    nblocks = blocks.shape[0]
    if mode == 1:
        swapped = blocks.reshape(nblocks, bpp // 2, 2)[:, :, ::-1]
    elif mode == 2:
        swapped = blocks.reshape(nblocks, bpp // 4, 4)[:, :, ::-1]
    else:
        swapped = blocks.reshape(nblocks, bpp // 4, 2, 2)[:, :, ::-1, :]
    return np.ascontiguousarray(swapped).reshape(nblocks, bpp)


class FastHookError(Exception):
    """Raised when fast texture hooks cannot validate or bind target engine modules."""


def _np():
    return importlib.import_module("numpy")


def _require(condition, message):
    if not condition:
        try:
            formats = importlib.import_module("tools.doa4_resources.formats")
        except ImportError:
            raise ValueError(message) from None
        formats.require(False, message)


def _rgb565(np, v):
    r = (v >> 11) & 31
    g = (v >> 5) & 63
    b = v & 31
    out = np.empty((v.shape[0], 3), dtype=np.int32)
    out[:, 0] = (r << 3) | (r >> 2)
    out[:, 1] = (g << 2) | (g >> 4)
    out[:, 2] = (b << 3) | (b >> 2)
    return out


def _decode_dxt_array(np, blocks, fmt):
    """Decode contiguous uint8 (nblocks, bpp) DXT1/3/5 blocks to (nblocks, 4, 4, 4) uint8 RGBA."""
    if not blocks.flags.c_contiguous:
        blocks = np.ascontiguousarray(blocks)
    nblocks = blocks.shape[0]
    u16 = blocks.view("<u2")
    u32 = blocks.view("<u4")
    a = u16[:, -4].astype(np.int32)
    b = u16[:, -3].astype(np.int32)
    cbits = u32[:, -1]

    c0 = _rgb565(np, a)
    c1 = _rgb565(np, b)
    palette = np.empty((nblocks, 4, 4), dtype=np.uint8)
    palette[:, 0, :3] = c0
    palette[:, 0, 3] = 255
    palette[:, 1, :3] = c1
    palette[:, 1, 3] = 255

    if fmt == 18:
        opaque = a > b
        palette[:, 2, :3] = np.where(opaque[:, None], (2 * c0 + c1) // 3, (c0 + c1) // 2)
        palette[:, 2, 3] = 255
        palette[:, 3, :3] = np.where(opaque[:, None], (c0 + 2 * c1) // 3, 0)
        palette[:, 3, 3] = np.where(opaque, 255, 0)
    else:
        palette[:, 2, :3] = (2 * c0 + c1) // 3
        palette[:, 2, 3] = 255
        palette[:, 3, :3] = (c0 + 2 * c1) // 3
        palette[:, 3, 3] = 255

    c_shifts = np.arange(0, 32, 2, dtype=np.uint32)
    c_idx = (cbits[:, None] >> c_shifts[None, :]) & np.uint32(3)
    row_idx = np.arange(nblocks, dtype=np.int32)[:, None]
    pixels = palette[row_idx, c_idx]

    if fmt == 19:
        ab = blocks[:, :8]
        alpha = np.empty((nblocks, 16), dtype=np.uint8)
        alpha[:, 0::2] = (ab & np.uint8(0x0F)) * np.uint8(17)
        alpha[:, 1::2] = (ab >> np.uint8(4)) * np.uint8(17)
        pixels[:, :, 3] = alpha
    elif fmt == 20:
        a0 = blocks[:, 0].astype(np.int32)
        a1 = blocks[:, 1].astype(np.int32)
        gt = a0 > a1
        atable = np.empty((nblocks, 8), dtype=np.uint8)
        atable[:, 0] = a0
        atable[:, 1] = a1
        for i in range(1, 5):
            atable[:, i + 1] = np.where(gt, ((7 - i) * a0 + i * a1) // 7, ((5 - i) * a0 + i * a1) // 5)
        atable[:, 6] = np.where(gt, (2 * a0 + 5 * a1) // 7, 0)
        atable[:, 7] = np.where(gt, (a0 + 6 * a1) // 7, 255)
        u64 = blocks.view("<u8")[:, 0]
        a_shifts = np.arange(16, 64, 3, dtype=np.uint64)
        a_idx = (u64[:, None] >> a_shifts[None, :]) & np.uint64(7)
        pixels[:, :, 3] = atable[row_idx, a_idx]

    return pixels.reshape(nblocks, 4, 4, 4)


def decode_dxt_blocks(raw, width, height, fmt):
    """Vectorized NumPy replacement for doa2u_texture_writer.rgba_level(width, height, raw, fmt)."""
    fmt = _DXT_ALIASES.get(fmt, fmt)
    if fmt == 6:
        return bytearray(raw)
    if fmt not in (18, 19, 20):
        _require(False, f"Unsupported texture format {fmt}")
    if width <= 0 or height <= 0:
        return bytearray()

    np = _np()
    bw = (width + 3) // 4
    bh = (height + 3) // 4
    bpp = 8 if fmt == 18 else 16
    nblocks = bw * bh
    needed = nblocks * bpp

    mv = memoryview(raw)
    if mv.ndim != 1 or not mv.c_contiguous or mv.format != "B":
        mv = memoryview(mv.tobytes())
    if len(mv) < needed:
        raise ValueError(f"Truncated DXT buffer: need {needed} bytes, got {len(mv)}")

    blocks = np.frombuffer(mv, dtype=np.uint8, count=needed).reshape(nblocks, bpp)
    decoded = _decode_dxt_array(np, blocks, fmt)
    img = decoded.reshape(bh, bw, 4, 4, 4).transpose(0, 2, 1, 3, 4).reshape(bh * 4, bw * 4, 4)
    out = bytearray(width * height * 4)
    np.frombuffer(out, dtype=np.uint8).reshape(height, width, 4)[...] = img[:height, :width, :]
    return out


@lru_cache(maxsize=64)
def _alpha_lut_bytes(opacity_type, opacity):
    return bytes(round(i * opacity) for i in range(256))


def bake_alpha(rgba, opacity, force_opaque):
    """Mutate rgba alpha bytes in-place to match Python round((255 if force_opaque else a) * opacity)."""
    if not isinstance(rgba, bytearray):
        rgba = bytearray(rgba)
    if len(rgba) < 4:
        return rgba
    np = _np()
    arr = np.frombuffer(rgba, dtype=np.uint8)
    if force_opaque:
        arr[3::4] = round(255 * opacity)
    elif opacity != 1.0:
        try:
            lut_bytes = _alpha_lut_bytes(type(opacity), opacity)
        except TypeError:
            lut_bytes = bytes(round(i * opacity) for i in range(256))
        lut = np.frombuffer(lut_bytes, dtype=np.uint8)
        arr[3::4] = lut[arr[3::4]]
    return rgba


def _tiled_offsets(np, x, y, pitch, bytes_per_block):
    lg = bytes_per_block.bit_length() - 1
    macro = ((x >> 5) + (y >> 5) * ((pitch + 31) >> 5)) << (lg + 7)
    micro = ((x & 7) + ((y & 6) << 2)) << lg
    offset = macro + (((micro >> 4) << 4) << 1) + (micro & 15) + ((y & 8) << (3 + lg)) + ((y & 1) << 4)
    return (
        (((offset >> 9) << 9) << 3)
        + ((offset & 448) << 2)
        + (offset & 63)
        + ((y & 16) << 7)
        + (((((y & 8) >> 2) + (x >> 3)) & 3) << 6)
    )


def decode_tx2d(native, index):
    """Vectorized NumPy replacement for tools.doa4_resources.textures.decode(native, index)."""
    entries = native.tagged("TX2D")
    _require(0 <= index < len(entries), "Texture index out of bounds")
    data = native.data
    data_len = len(data)
    entry = entries[index]
    _require(entry.size >= 40, "Truncated texture descriptor")
    _require(
        0 <= entry.offset <= data_len and 40 <= data_len - entry.offset,
        f"Out of bounds: {entry.offset:#x} + {40:#x} (file {data_len:#x})",
    )
    w = struct.unpack_from(">10I", data, entry.offset)
    fmt, endian = w[5] & 63, (w[5] >> 6) & 3
    _require(fmt in _TX2D_FORMATS, f"Unsupported TX2D format {fmt}")
    _require(not (w[5] & (1 << 10)), "Stacked TX2D preview is unsupported")
    width, height = (w[6] & 8191) + 1, ((w[6] >> 13) & 8191) + 1
    _require(width * height <= 16777216, "Texture preview exceeds 16 million pixels")
    block, bpp = _TX2D_FORMATS[fmt]
    bw, bh = (width + block - 1) // block, (height + block - 1) // block
    pitch = ((w[4] >> 22) & 511) * 32 // block
    _require(pitch >= bw, "Texture pitch shorter than width")
    tiled = bool(w[4] >> 31)
    ox = oy = 0
    if w[9] & (1 << 11) and min(width, height) <= 16:
        if (width - 1).bit_length() > (height - 1).bit_length():
            oy = 16 // block
        else:
            ox = 16 // block
    address = native.payload + (w[5] & 0xFFFFF000)
    swizzle = tuple((w[7] >> (1 + 3 * i)) & 7 for i in range(4))
    _require(all(i < 6 for i in swizzle), "Unsupported texture swizzle")

    np = _np()
    x = np.arange(ox, ox + bw, dtype=np.int64)[None, :]
    y = np.arange(oy, oy + bh, dtype=np.int64)[:, None]
    offsets = _tiled_offsets(np, x, y, pitch, bpp) if tiled else (y * pitch + x) * bpp
    addrs = address + offsets

    min_addr = int(addrs.min())
    max_addr = int(addrs.max())
    if min_addr < 0 or max_addr > data_len - bpp:
        bad_mask = (addrs < 0) | (addrs > data_len - bpp)
        bad_flat = int(np.flatnonzero(bad_mask.ravel())[0])
        bad_addr = int(addrs.ravel()[bad_flat])
        _require(False, f"Out of bounds: {bad_addr:#x} + {bpp:#x} (file {data_len:#x})")

    mv = memoryview(data)
    if mv.ndim != 1 or not mv.c_contiguous or mv.format != "B":
        mv = memoryview(mv.tobytes())
    data_u8 = np.frombuffer(mv, dtype=np.uint8)
    lg = bpp.bit_length() - 1
    block_slice = data_u8[min_addr:max_addr + bpp].reshape(-1, bpp)
    blocks = block_slice[((addrs - min_addr) >> lg).ravel()]

    if endian:
        blocks = _swap_endian_blocks(np, blocks, bpp, endian)

    norm_fmt = _DXT_ALIASES.get(fmt, fmt)
    if norm_fmt == 6:
        img = blocks.reshape(height, width, 4)
    else:
        decoded = _decode_dxt_array(np, blocks, norm_fmt)
        img = decoded.reshape(bh, bw, 4, 4, 4).transpose(0, 2, 1, 3, 4).reshape(bh * 4, bw * 4, 4)[:height, :width, :]

    if swizzle == (0, 1, 2, 3):
        return width, height, np.ascontiguousarray(img).tobytes()
    out = np.empty((height, width, 4), dtype=np.uint8)
    for dst_ch, src_ch in enumerate(swizzle):
        if src_ch == 4:
            out[:, :, dst_ch] = 0
        elif src_ch == 5:
            out[:, :, dst_ch] = 255
        else:
            out[:, :, dst_ch] = img[:, :, src_ch]
    return width, height, out.tobytes()


class TextureCache:
    """Per-recipe cache of decoded base RGBA levels keyed by (id(source.data), tex.index)."""

    def __init__(self):
        self._entries = {}
        self.hits = 0
        self.misses = 0

    def clear(self):
        """Clear cached decoded base levels between recipes."""
        self._entries.clear()

    def _get_or_decode_base(self, source, tex, width, height, raw, fmt):
        key = (id(source.data), tex.index)
        cached = self._entries.get(key)
        if cached is not None:
            return bytearray(cached)
        rgba = decode_dxt_blocks(raw, width, height, fmt)
        self._entries[key] = bytes(rgba)
        return rgba

    def source_rgba(self, source, tex, levels_fn):
        """Return a fresh mutable bytearray of decoded base-level RGBA for (source, tex)."""
        key = (id(source.data), tex.index)
        cached = self._entries.get(key)
        if cached is not None:
            self.hits += 1
            return bytearray(cached)
        self.misses += 1
        width, height, raw = levels_fn(source, tex)[0]
        fmt = _SOURCE_TO_XPR2_FMT[tex.format]
        rgba = decode_dxt_blocks(raw, width, height, fmt)
        self._entries[key] = bytes(rgba)
        return rgba


def _align(n, a=16):
    return (n + a - 1) & ~(a - 1)


def _u32(b, o):
    return struct.unpack_from(">I", b, o)[0]


def _put(b, o, v):
    struct.pack_into(">I", b, o, v)


def _append(b, raw, a=16):
    b.extend(bytes(_align(len(b), a) - len(b)))
    p = len(b)
    b.extend(raw)
    return p


def _layout(width, height, fmt):
    block, bpp = (1, 4) if fmt == 6 else (4, 8 if fmt == 18 else 16)
    bw, bh = (width + block - 1) // block, (height + block - 1) // block
    pitch = _align(_align(bw, 32) * bpp, 256)
    return dict(block=block, bpp=bpp, bw=bw, bh=bh, pitch=pitch, stride=_align(pitch * _align(bh, 32), 4096))


def _pack_level(raw, desc, np_mod):
    """Copy a mip level's packed rows into pitch-aligned linear storage."""
    pitch = desc["pitch"]
    bh = desc["bh"]
    row = desc["bw"] * desc["bpp"]
    if pitch == row and len(raw) == bh * row:
        return bytearray(raw), np_mod
    data = bytearray(pitch * bh)
    if bh > 0 and row > 0 and len(raw) == bh * row:
        if np_mod is None:
            try:
                np_mod = _np()
            except ImportError:
                np_mod = False
        if np_mod:
            dst = np_mod.frombuffer(data, dtype=np_mod.uint8).reshape(bh, pitch)
            src = np_mod.frombuffer(raw, dtype=np_mod.uint8).reshape(bh, row)
            dst[:, :row] = src
            return data, np_mod
    for y in range(bh):
        data[y * pitch:y * pitch + row] = raw[y * row:(y + 1) * row]
    return data, np_mod


def _make_fast_texture(cache, tex_writer, doa3_writer, doa2u_textures):
    def fast_texture(source, tex, template, payload, opacity=1.0, force_opaque=False):
        assert 0 <= opacity <= 1
        levels_fn = getattr(tex_writer, "levels", doa2u_textures.levels)
        layout_fn = getattr(tex_writer, "layout", _layout)
        append_fn = getattr(tex_writer, "append", getattr(doa3_writer, "append", _append))
        put_fn = getattr(tex_writer, "put", getattr(doa3_writer, "put", _put))
        u32_fn = getattr(tex_writer, "u32", getattr(doa3_writer, "u32", _u32))

        fmt = _SOURCE_TO_XPR2_FMT[tex.format]
        images = levels_fn(source, tex)
        if opacity != 1.0 or force_opaque:
            converted = []
            can_cache = cache is not None and hasattr(source, "data") and hasattr(tex, "index")
            for level_idx, (w, h, raw) in enumerate(images):
                if level_idx == 0 and can_cache:
                    rgba = cache._get_or_decode_base(source, tex, w, h, raw, fmt)
                else:
                    rgba = decode_dxt_blocks(raw, w, h, fmt)
                bake_alpha(rgba, opacity, force_opaque)
                converted.append((w, h, bytes(rgba)))
            images = converted
            fmt = 6

        encoded = []
        layouts = []
        np_mod = None
        for w, h, raw in images:
            desc = layout_fn(w, h, fmt)
            data, np_mod = _pack_level(raw, desc, np_mod)
            encoded.append(data)
            layouts.append(desc)

        base = append_fn(payload, encoded[0], 4096)
        mips = 0
        if len(images) > 1:
            mipdata = bytearray()
            for i, data in enumerate(encoded[1:], 1):
                mipdata += data
                if i < len(images) - 1:
                    mipdata += bytes(layouts[i]["stride"] - len(data))
            mips = append_fn(payload, mipdata, 4096)

        out = bytearray(template)
        pitch_texels = layouts[0]["pitch"] // layouts[0]["bpp"] * layouts[0]["block"]
        put_fn(out, 16, (u32_fn(out, 16) & ~(0x80000000 | 0x1FF << 22)) | ((pitch_texels // 32) << 22))
        put_fn(out, 20, base | fmt)
        put_fn(out, 24, (tex.width - 1) | ((tex.height - 1) << 13))
        put_fn(out, 32, (u32_fn(out, 32) & ~0x3FC) | ((len(images) - 1) << 6))
        put_fn(out, 36, mips | 0x200)
        return out

    return fast_texture


def install(cache=None, *, modules=None):
    """Install fast texture decoding hooks onto engine modules; return restore() callable."""
    if cache is None:
        cache = TextureCache()

    loaded = {}
    for mod_name, _attrs in _REQUIRED_ATTRS:
        if modules is None:
            try:
                loaded[mod_name] = importlib.import_module(mod_name)
            except ImportError as exc:
                raise FastHookError(f"cannot import {mod_name}: {exc}") from exc
        else:
            if mod_name not in modules or modules[mod_name] is None:
                raise FastHookError(f"missing module {mod_name!r}")
            loaded[mod_name] = modules[mod_name]

    for mod_name, attrs in _REQUIRED_ATTRS:
        mod = loaded[mod_name]
        for attr in attrs:
            if not callable(getattr(mod, attr, None)):
                raise FastHookError(f"{mod_name} missing required callable attribute {attr!r}")

    tex_writer = loaded["doa2u_texture_writer"]
    doa4_textures = loaded["tools.doa4_resources.textures"]
    doa3_writer = loaded["doa3_resource_writer"]
    doa2u_textures = loaded["tools.doa2u_resources.textures"]

    originals = (
        (tex_writer, "rgba_level", tex_writer.rgba_level),
        (tex_writer, "source_rgba", tex_writer.source_rgba),
        (tex_writer, "texture", tex_writer.texture),
        (doa4_textures, "decode", doa4_textures.decode),
        (doa3_writer, "decode", doa3_writer.decode),
    )

    def fast_rgba_level(width, height, raw, fmt):
        return decode_dxt_blocks(raw, width, height, fmt)

    def fast_source_rgba(source, tex):
        levels_fn = getattr(tex_writer, "levels", doa2u_textures.levels)
        return cache.source_rgba(source, tex, levels_fn)

    tex_writer.rgba_level = fast_rgba_level
    tex_writer.source_rgba = fast_source_rgba
    tex_writer.texture = _make_fast_texture(cache, tex_writer, doa3_writer, doa2u_textures)
    doa4_textures.decode = decode_tx2d
    doa3_writer.decode = decode_tx2d

    def restore():
        for mod, attr, orig in originals:
            setattr(mod, attr, orig)

    return restore
