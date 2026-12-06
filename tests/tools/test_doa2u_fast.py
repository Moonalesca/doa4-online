"""Tests for DOA2U importer speedup work (Task 1: BLAS thread pins & parallel reuse/library I/O).

Every fixture is synthetic (in-memory/temp-dir bytes only).

Run: py -3 -I tests/tools/test_doa2u_fast.py
"""
import ast
import concurrent.futures
import importlib
import importlib.util
import os
import random
import shutil
import struct
import subprocess
import sys
import tempfile
import time
import types
import unittest
from unittest import mock

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
if ROOT not in sys.path:
    sys.path.insert(0, ROOT)

from tools.doa2u_importer import ImportRefused, convert, library, reuse  # noqa: E402


def _load(name):
    path = os.path.join(ROOT, "tests", "tools", name + ".py")
    spec = importlib.util.spec_from_file_location(name + "_fixtures_fast", path)
    module = importlib.util.module_from_spec(spec)
    keep, sys.dont_write_bytecode = sys.dont_write_bytecode, True
    try:
        spec.loader.exec_module(module)
    finally:
        sys.dont_write_bytecode = keep
    return module


def _put(path, data):
    os.makedirs(os.path.dirname(path), exist_ok=True)
    with open(path, "wb") as f:
        f.write(data)
    return path


class Task1EnvAndParallelIOTests(unittest.TestCase):
    def setUp(self):
        self.tmp = tempfile.mkdtemp(prefix="t_d2u_fast_")
        self.addCleanup(shutil.rmtree, self.tmp, True)

    def test_worker_environment_pins_blas_threads(self):
        base = {
            "openblas_num_threads": "16",
            "OMP_NUM_THREADS": "8",
            "mkl_num_threads": "4",
            "NumExpr_Num_Threads": "2",
            "PATH": "x",
        }
        env = convert.worker_environment(base, editor_exe="C:/editor/DOA4CharacterEditor.exe", cache_dir="C:/cache")
        for var in ("OPENBLAS_NUM_THREADS", "OMP_NUM_THREADS", "MKL_NUM_THREADS", "NUMEXPR_NUM_THREADS"):
            self.assertEqual(env[var], "1")
            matches = [k for k in env if k.upper() == var]
            self.assertEqual(matches, [var])
        self.assertEqual(env["PATH"], "x")
        self.assertEqual(env["DOA4_EDITOR_EXE"], "C:/editor/DOA4CharacterEditor.exe")
        self.assertEqual(env["DOA4_EDITOR_CACHE"], "C:/cache")
        self.assertEqual(env["PYTHONNOUSERSITE"], "1")
        self.assertEqual(env["PYTHONUTF8"], "1")

    def test_parallel_engine_fingerprint_and_input_pins_match_serial(self):
        self.assertEqual(reuse.HASH_WORKERS, min(8, os.cpu_count() or 1))
        engine = os.path.join(self.tmp, "editor")
        internal = os.path.join(engine, "_internal")
        _put(os.path.join(internal, "package.json"), b'{"format": 1}')
        _put(os.path.join(internal, "engine.zip"), b"engine-zip-bytes")
        for i in range(38):
            sub = ("data", "native", "python")[i % 3]
            _put(os.path.join(internal, sub, "file_%02d.bin" % i), ("payload-%02d" % i).encode("ascii") * (i + 1))
        # Ignored files must remain ignored under parallel walk
        _put(os.path.join(internal, "stray.pyc"), b"pyc")
        _put(os.path.join(internal, "data", "leftover.tmp123"), b"tmp")
        _put(os.path.join(internal, "__pycache__", "a.py"), b"pycache")

        # max_workers=1 must run serially without constructing a ThreadPoolExecutor
        with mock.patch.object(concurrent.futures, "ThreadPoolExecutor", side_effect=AssertionError("spawned pool")):
            serial_fp = reuse.engine_fingerprint(engine, max_workers=1)

        pool_calls = []
        real_pool = concurrent.futures.ThreadPoolExecutor

        def spy_pool(*a, **kw):
            pool_calls.append(kw.get("max_workers", a[0] if a else None))
            return real_pool(*a, **kw)

        with mock.patch.object(concurrent.futures, "ThreadPoolExecutor", side_effect=spy_pool):
            parallel_fp = reuse.engine_fingerprint(engine, max_workers=4)
        self.assertEqual(parallel_fp, serial_fp)
        self.assertEqual(reuse.engine_fingerprint(engine), serial_fp)
        self.assertEqual(len(pool_calls), 1)

        # Synthetic 8 input pin files
        xbe = _put(os.path.join(self.tmp, "doa2u", "DOA2.xbe"), b"xbe-bytes")
        game_dir = os.path.join(self.tmp, "doa4")
        for name in reuse.GAME_FILES:
            _put(os.path.join(game_dir, name), ("game-" + name).encode("ascii"))
        afs_dir = os.path.join(self.tmp, "doa2u")
        for name in reuse.AFS_FILES:
            _put(os.path.join(afs_dir, name), ("afs-" + name).encode("ascii"))

        with mock.patch.object(concurrent.futures, "ThreadPoolExecutor", side_effect=AssertionError("spawned pool")):
            serial_pins = reuse.input_pins(xbe, game_dir, afs_dir, max_workers=1)
        pool_calls.clear()
        with mock.patch.object(concurrent.futures, "ThreadPoolExecutor", side_effect=spy_pool):
            parallel_pins = reuse.input_pins(xbe, game_dir, afs_dir, max_workers=4)
        self.assertEqual(parallel_pins, serial_pins)
        self.assertEqual(list(parallel_pins.keys()), list(serial_pins.keys()))
        self.assertEqual(len(pool_calls), 1)

        # Deterministic first error in sorted/key order even if a later file fails faster
        # Both file_00.bin and file_30.bin sit in data/, so data/file_00.bin sorts before data/file_30.bin.
        real_sha = reuse._sha256

        def failing_sha(path):
            base = os.path.basename(path)
            if base == "file_00.bin":
                time.sleep(0.03)
                raise PermissionError(13, "denied", path)
            if base == "file_30.bin":
                raise PermissionError(13, "denied", path)
            return real_sha(path)

        with mock.patch.object(reuse, "_sha256", side_effect=failing_sha):
            with self.assertRaises(OSError) as cm:
                reuse.engine_fingerprint(engine, max_workers=4)
        self.assertEqual(os.path.basename(cm.exception.filename), "file_00.bin")

        # Missing pin file propagates FileNotFoundError for the earliest key in order
        os.remove(os.path.join(game_dir, "default.xex"))
        os.remove(os.path.join(afs_dir, "datahdd2.afs"))
        with self.assertRaises(FileNotFoundError) as cm:
            reuse.input_pins(xbe, game_dir, afs_dir, max_workers=4)
        self.assertEqual(os.path.basename(cm.exception.filename), "default.xex")

        # Missing engine.zip propagates FileNotFoundError
        os.remove(os.path.join(internal, "engine.zip"))
        with self.assertRaises(FileNotFoundError) as cm:
            reuse.engine_fingerprint(engine, max_workers=4)
        self.assertEqual(os.path.basename(cm.exception.filename), "engine.zip")

    def test_parallel_library_build_preserves_seams_and_deterministic_errors(self):
        self.assertEqual(library.IO_WORKERS, min(8, os.cpu_count() or 1))
        tl = _load("test_doa2u_library")

        def make_plan(name):
            b = tl.Builder(self.tmp, 5, name)
            b.part("h0", "kas50", h=0)
            b.part("h1", "kas51", h=1)
            b.outfit(1, [b.body("kas01")], ["none", "h0"])
            b.outfit(2, [b.body("kas02")], ["none", "h1"])
            return b.save()

        plan_p = make_plan("par")
        out_p = os.path.join(self.tmp, "out_parallel")
        pool_calls = []
        real_pool = concurrent.futures.ThreadPoolExecutor

        def spy_pool(*a, **kw):
            pool_calls.append(kw.get("max_workers", a[0] if a else None))
            return real_pool(*a, **kw)

        with mock.patch.object(concurrent.futures, "ThreadPoolExecutor", side_effect=spy_pool):
            rep_p = library.build([plan_p], out_p)
        self.assertEqual(rep_p["check"]["result"], "ok")
        # Expect pool usage in _hash_sources, copy loop, and _check stage (c)
        self.assertEqual(len(pool_calls), 3)

        # Identical manifest.txt and check result compared against serial IO_WORKERS=1
        out_s = os.path.join(self.tmp, "out_serial")
        with mock.patch.object(library, "IO_WORKERS", 1):
            rep_s = library.build([plan_p], out_s)
        self.assertEqual(rep_p["check"], rep_s["check"])
        self.assertEqual(tl.read(os.path.join(out_p, "manifest.txt")), tl.read(os.path.join(out_s, "manifest.txt")))

        # Corrupted _write_copy seam on two files: lexicographically first bad file wins even if second fails faster
        plan_wc = make_plan("wc")
        out_wc = os.path.join(self.tmp, "out_wc")
        real_write_copy = library._write_copy

        def flip_two_copies(path, data):
            base = os.path.basename(path)
            if base == "kas01-ed.tpr":
                time.sleep(0.03)
                data = bytes([data[0] ^ 1]) + data[1:]
            elif base == "kas02-ed.tpr":
                data = bytes([data[0] ^ 1]) + data[1:]
            real_write_copy(path, data)

        with mock.patch.object(library, "_write_copy", flip_two_copies):
            with self.assertRaises(ImportRefused) as cm:
                library.build([plan_wc], out_wc)
        self.assertEqual(os.path.basename(cm.exception.path), "kas01-ed.tpr")
        self.assertIn("reads back other bytes", cm.exception.reason)

        # Corrupted files via _after_manifest seam on two files: check (c) re-read names lexicographically first bad file
        plan_c = make_plan("chk")
        out_c = os.path.join(self.tmp, "out_c")
        real_read = library._read

        def flip_after(out_dir):
            for fname in ("kas02-ed.tpr", "kas01-ed.tpr"):
                p = os.path.join(out_dir, fname)
                buf = bytearray(tl.read(p))
                buf[0] ^= 1
                _put(p, bytes(buf))

        def delayed_read(path):
            if os.path.basename(path) == "kas01-ed.tpr" and os.path.dirname(path) == out_c:
                time.sleep(0.03)
            return real_read(path)

        with mock.patch.object(library, "_after_manifest", flip_after), mock.patch.object(library, "_read", delayed_read):
            with self.assertRaises(ImportRefused) as cm:
                library.build([plan_c], out_c)
        self.assertEqual(cm.exception.path, out_c)
        self.assertTrue(cm.exception.reason.startswith("check (c) re-read: kas01-ed.tpr is "), cm.exception.reason)

        # Missing sources during _hash_sources: lexicographically first missing file wins
        plan_hs = make_plan("hs")
        out_hs = os.path.join(self.tmp, "out_hs")
        os.remove(plan_hs["outfits"][0]["bodies"][0]["tpr"])   # kas01-ed.tpr
        os.remove(plan_hs["outfits"][1]["bodies"][0]["tpr"])   # kas02-ed.tpr
        with self.assertRaises(ImportRefused) as cm:
            library.build([plan_hs], out_hs)
        self.assertEqual(cm.exception.path, plan_hs["outfits"][0]["bodies"][0]["tpr"])
        self.assertTrue(cm.exception.reason.startswith("missing (named by "), cm.exception.reason)


_HAS_NUMPY = importlib.util.find_spec("numpy") is not None
_TX2D_FORMATS = {
    6: (1, 4), 18: (4, 8), 19: (4, 16), 20: (4, 16),
    50: (1, 4), 51: (4, 8), 52: (4, 16), 53: (4, 16),
}


class _RefFormatError(ValueError):
    pass


def _ref_require(cond, msg):
    if not cond:
        raise _RefFormatError(msg)


def _ref_rgb565(v):
    r, g, b = v >> 11, (v >> 5) & 63, v & 31
    return ((r << 3) | (r >> 2), (g << 2) | (g >> 4), (b << 3) | (b >> 2))


def _ref_bc_colors(block, transparent=False):
    a, b, bits = struct.unpack("<HHI", block)
    c0, c1 = _ref_rgb565(a), _ref_rgb565(b)
    palette = [(*c0, 255), (*c1, 255)]
    if a > b or not transparent:
        palette += [
            tuple((2 * x + y) // 3 for x, y in zip(c0, c1)) + (255,),
            tuple((x + 2 * y) // 3 for x, y in zip(c0, c1)) + (255,),
        ]
    else:
        palette += [
            tuple((x + y) // 2 for x, y in zip(c0, c1)) + (255,),
            (0, 0, 0, 0),
        ]
    return [palette[(bits >> (2 * i)) & 3] for i in range(16)]


def _ref_bc_alpha(block):
    a, b = block[:2]
    if a > b:
        table = [a, b] + [((7 - i) * a + i * b) // 7 for i in range(1, 7)]
    else:
        table = [a, b] + [((5 - i) * a + i * b) // 5 for i in range(1, 5)] + [0, 255]
    bits = int.from_bytes(block[2:], "little")
    return [table[(bits >> (3 * i)) & 7] for i in range(16)]


def _ref_block_pixels(data, fmt):
    fmt = {50: 6, 51: 18, 52: 19, 53: 20}.get(fmt, fmt)
    if fmt in (18, 19, 20):
        pixels = _ref_bc_colors(data[-8:], fmt == 18)
        if fmt != 18:
            alpha = (
                [(int.from_bytes(data[:8], "little") >> (4 * i) & 15) * 17 for i in range(16)]
                if fmt == 19 else _ref_bc_alpha(data[:8])
            )
            pixels = [p[:3] + (a,) for p, a in zip(pixels, alpha)]
        return pixels
    if fmt == 6:
        return [tuple(data)]
    _ref_require(False, f"Unsupported texture format {fmt}")


def _ref_rgba_level(width, height, raw, fmt):
    fmt_norm = {50: 6, 51: 18, 52: 19, 53: 20}.get(fmt, fmt)
    if fmt_norm == 6:
        return bytearray(raw)
    bpp = 8 if fmt_norm == 18 else 16
    bw = (width + 3) // 4
    output = bytearray(width * height * 4)
    for y in range((height + 3) // 4):
        for x in range(bw):
            pixels = _ref_block_pixels(raw[(y * bw + x) * bpp:(y * bw + x + 1) * bpp], fmt_norm)
            for dy in range(min(4, height - y * 4)):
                for dx in range(min(4, width - x * 4)):
                    p = ((y * 4 + dy) * width + x * 4 + dx) * 4
                    output[p:p + 4] = bytes(pixels[dy * 4 + dx])
    return output


def _ref_tiled_offset(x, y, pitch, bytes_per_block):
    lg = bytes_per_block.bit_length() - 1
    macro = ((x >> 5) + (y >> 5) * ((pitch + 31) >> 5)) << (lg + 7)
    micro = ((x & 7) + ((y & 6) << 2)) << lg
    offset = macro + ((micro & ~15) << 1) + (micro & 15) + ((y & 8) << (3 + lg)) + ((y & 1) << 4)
    return ((offset & ~511) << 3) + ((offset & 448) << 2) + (offset & 63) + ((y & 16) << 7) + (
        (((y & 8) >> 2) + (x >> 3) & 3) << 6
    )


def _ref_swap_bytes(data, mode):
    if not mode:
        return data
    size = 2 if mode == 1 else 4
    _ref_require(len(data) % size == 0, "Invalid texture endian unit")
    order = (1, 0) if mode == 1 else (3, 2, 1, 0) if mode == 2 else (2, 3, 0, 1)
    return bytes(data[p + i] for p in range(0, len(data), size) for i in order)


def _ref_decode_tx2d(native, index):
    entries = native.tagged("TX2D")
    _ref_require(0 <= index < len(entries), "Texture index out of bounds")
    entry = entries[index]
    _ref_require(entry.size >= 40, "Truncated texture descriptor")
    _ref_require(
        0 <= entry.offset <= len(native.data) and 40 <= len(native.data) - entry.offset,
        f"Out of bounds: {entry.offset:#x} + {40:#x} (file {len(native.data):#x})",
    )
    w = struct.unpack_from(">10I", native.data, entry.offset)
    fmt, endian = w[5] & 63, (w[5] >> 6) & 3
    _ref_require(fmt in _TX2D_FORMATS, f"Unsupported TX2D format {fmt}")
    _ref_require(not (w[5] & (1 << 10)), "Stacked TX2D preview is unsupported")
    width, height = (w[6] & 8191) + 1, ((w[6] >> 13) & 8191) + 1
    _ref_require(width * height <= 16777216, "Texture preview exceeds 16 million pixels")
    block, bpp = _TX2D_FORMATS[fmt]
    bw, bh = (width + block - 1) // block, (height + block - 1) // block
    pitch = ((w[4] >> 22) & 511) * 32 // block
    _ref_require(pitch >= bw, "Texture pitch shorter than width")
    tiled = bool(w[4] >> 31)
    ox = oy = 0
    if w[9] & (1 << 11) and min(width, height) <= 16:
        if (width - 1).bit_length() > (height - 1).bit_length():
            oy = 16 // block
        else:
            ox = 16 // block
    address = native.payload + (w[5] & 0xFFFFF000)
    swizzle = tuple((w[7] >> (1 + 3 * i)) & 7 for i in range(4))
    _ref_require(all(i < 6 for i in swizzle), "Unsupported texture swizzle")
    rgba = bytearray(width * height * 4)
    for by in range(bh):
        for bx in range(bw):
            offset = _ref_tiled_offset(bx + ox, by + oy, pitch, bpp) if tiled else ((by + oy) * pitch + bx + ox) * bpp
            addr = address + offset
            _ref_require(
                0 <= addr <= len(native.data) and bpp <= len(native.data) - addr,
                f"Out of bounds: {addr:#x} + {bpp:#x} (file {len(native.data):#x})",
            )
            source = _ref_swap_bytes(native.data[addr:addr + bpp], endian)
            pixels = _ref_block_pixels(source, fmt)
            for y in range(min(block, height - by * block)):
                for x in range(min(block, width - bx * block)):
                    components = pixels[y * block + x] + (0, 255)
                    p = ((by * block + y) * width + bx * block + x) * 4
                    rgba[p:p + 4] = bytes(components[c] for c in swizzle)
    return width, height, bytes(rgba)


def _ref_align(n, a=16):
    return (n + a - 1) & ~(a - 1)


def _ref_append(b, raw, a=16):
    b.extend(bytes(_ref_align(len(b), a) - len(b)))
    p = len(b)
    b.extend(raw)
    return p


def _ref_u32(b, o):
    return struct.unpack_from(">I", b, o)[0]


def _ref_put(b, o, v):
    struct.pack_into(">I", b, o, v)


def _ref_layout(width, height, fmt):
    block, bpp = (1, 4) if fmt == 6 else (4, 8 if fmt == 18 else 16)
    bw, bh = (width + block - 1) // block, (height + block - 1) // block
    pitch = _ref_align(_ref_align(bw, 32) * bpp, 256)
    return dict(block=block, bpp=bpp, bw=bw, bh=bh, pitch=pitch, stride=_ref_align(pitch * _ref_align(bh, 32), 4096))


def _ref_texture(source, tex, template, payload, levels_fn, opacity=1.0, force_opaque=False):
    assert 0 <= opacity <= 1
    fmt = {6: 6, 12: 18, 14: 19, 15: 20}[tex.format]
    images = levels_fn(source, tex)
    if opacity != 1.0 or force_opaque:
        converted = []
        for w, h, raw in images:
            rgba = _ref_rgba_level(w, h, raw, fmt)
            for i in range(3, len(rgba), 4):
                rgba[i] = round((255 if force_opaque else rgba[i]) * opacity)
            converted.append((w, h, bytes(rgba)))
        images = converted
        fmt = 6
    encoded = []
    layouts = []
    for w, h, raw in images:
        desc = _ref_layout(w, h, fmt)
        data = bytearray(desc["pitch"] * desc["bh"])
        row = desc["bw"] * desc["bpp"]
        for y in range(desc["bh"]):
            data[y * desc["pitch"]:y * desc["pitch"] + row] = raw[y * row:(y + 1) * row]
        encoded.append(data)
        layouts.append(desc)
    base = _ref_append(payload, encoded[0], 4096)
    mips = 0
    if len(images) > 1:
        mipdata = bytearray()
        for i, data in enumerate(encoded[1:], 1):
            mipdata += data
            if i < len(images) - 1:
                mipdata += bytes(layouts[i]["stride"] - len(data))
        mips = _ref_append(payload, mipdata, 4096)
    out = bytearray(template)
    pitch_texels = layouts[0]["pitch"] // layouts[0]["bpp"] * layouts[0]["block"]
    _ref_put(out, 16, (_ref_u32(out, 16) & ~(0x80000000 | 0x1FF << 22)) | ((pitch_texels // 32) << 22))
    _ref_put(out, 20, base | fmt)
    _ref_put(out, 24, (tex.width - 1) | ((tex.height - 1) << 13))
    _ref_put(out, 32, (_ref_u32(out, 32) & ~0x3FC) | ((len(images) - 1) << 6))
    _ref_put(out, 36, mips | 0x200)
    return out


def _build_synthetic_xpr2(specs):
    """Build a synthetic XPR2 native object from descriptor specs.
    Each spec: (fmt, width, height, tiled, endian, swizzle, packed_base, pitch_blocks, fill_bytes_fn)
    or raw_desc_override dict.
    """
    payload = bytearray()
    descs = []
    for spec in specs:
        fmt = spec["fmt"]
        width = spec["width"]
        height = spec["height"]
        tiled = spec.get("tiled", False)
        endian = spec.get("endian", 0)
        swizzle = spec.get("swizzle", (0, 1, 2, 3))
        packed_base = spec.get("packed_base", False)
        stacked = spec.get("stacked", False)
        block, bpp = _TX2D_FORMATS.get(fmt, (4, 8))
        bw = (width + block - 1) // block
        bh = (height + block - 1) // block
        default_pitch = ((bw * block + 31) // 32) * 32 // block
        pitch = spec.get("pitch", default_pitch)
        ox = oy = 0
        if packed_base and min(width, height) <= 16:
            if (width - 1).bit_length() > (height - 1).bit_length():
                oy = 16 // block
            else:
                ox = 16 // block
        # Align payload start to 4096 as XPR2 TX2D w[5] & 0xfffff000 requires
        payload.extend(bytes(_ref_align(len(payload), 4096) - len(payload)))
        rel_addr = len(payload)
        raw_blocks = spec["raw_blocks"]  # dict (bx+ox, by+oy) -> bytes(bpp) or flat bytes
        # Determine required payload extent
        max_end = 0
        for by in range(bh):
            for bx in range(bw):
                off = _ref_tiled_offset(bx + ox, by + oy, pitch, bpp) if tiled else ((by + oy) * pitch + bx + ox) * bpp
                if off + bpp > max_end:
                    max_end = off + bpp
        buf = bytearray(max_end)
        for by in range(bh):
            for bx in range(bw):
                off = _ref_tiled_offset(bx + ox, by + oy, pitch, bpp) if tiled else ((by + oy) * pitch + bx + ox) * bpp
                blk = raw_blocks(bx, by, bpp)
                buf[off:off + bpp] = _ref_swap_bytes(blk, endian) if spec.get("preswap_for_endian", True) else blk
        if spec.get("truncate_payload"):
            buf = buf[:-spec["truncate_payload"]]
        payload.extend(buf)
        pitch_texels = pitch * block
        desc = bytearray(spec.get("desc_size", 40))
        if len(desc) >= 40:
            _ref_put(desc, 16, (int(tiled) << 31) | ((pitch_texels // 32) << 22))
            _ref_put(desc, 20, (rel_addr & 0xFFFFF000) | (int(stacked) << 10) | ((endian & 3) << 6) | (fmt & 63))
            _ref_put(desc, 24, (width - 1) | ((height - 1) << 13))
            _ref_put(desc, 28, sum((s & 7) << (1 + 3 * i) for i, s in enumerate(swizzle)))
            _ref_put(desc, 36, (1 << 11) if packed_base else 0)
        descs.append(bytes(desc))

    header_len = _ref_align(16 + 16 * len(descs) + sum(len(d) for d in descs), 4096)
    blob = bytearray(header_len)
    blob[0:4] = b"XPR2"
    _ref_put(blob, 4, header_len - 12)
    _ref_put(blob, 8, len(payload))
    _ref_put(blob, 12, len(descs))
    cursor = 16 + 16 * len(descs)
    first_off = cursor
    entries = []
    for i, d in enumerate(descs):
        blob[cursor:cursor + len(d)] = d
        struct.pack_into(">4sIII", blob, 16 + i * 16, b"TX2D", cursor - 12, len(d), first_off - 12)
        entries.append(types.SimpleNamespace(tag="TX2D", offset=cursor, size=len(d)))
        cursor += len(d)
    blob.extend(payload)
    return types.SimpleNamespace(
        data=bytes(blob),
        payload=header_len,
        tagged=lambda tag: entries if tag == "TX2D" else [],
    )


class FastTexturesTests(unittest.TestCase):
    def test_stdlib_only_import(self):
        path = os.path.join(ROOT, "tools", "doa2u_importer", "fast_textures.py")
        with open(path, encoding="utf-8") as f:
            tree = ast.parse(f.read(), path)
        for node in ast.walk(tree):
            if isinstance(node, ast.Import):
                mods = [a.name.split(".")[0] for a in node.names]
            elif isinstance(node, ast.ImportFrom):
                if node.level:
                    continue
                mods = [node.module.split(".")[0]]
            else:
                continue
            for mod in mods:
                self.assertIn(mod, sys.stdlib_module_names, f"fast_textures.py imports non-stdlib module {mod!r}")

        # Importing fast_textures in an isolated interpreter must NOT load numpy
        code = (
            "import sys; sys.path.insert(0, %r); "
            "import tools.doa2u_importer.fast_textures; "
            "assert 'numpy' not in sys.modules, 'numpy eagerly imported'"
        ) % (ROOT,)
        res = subprocess.run([sys.executable, "-X", "utf8", "-E", "-s", "-B", "-c", code], capture_output=True, text=True)
        self.assertEqual(res.returncode, 0, res.stderr or res.stdout)

    @unittest.skipUnless(_HAS_NUMPY, "NumPy unavailable in host Python; verified under bundled Python")
    def test_rgba_level_matches_reference_all_formats(self):
        from tools.doa2u_importer import fast_textures

        rng = random.Random(20261205)
        sizes = [(4, 4), (16, 16), (13, 7), (64, 32)]
        for fmt in (6, 18, 19, 20, 50, 51, 52, 53):
            norm = {50: 6, 51: 18, 52: 19, 53: 20}.get(fmt, fmt)
            for w, h in sizes:
                if norm == 6:
                    raw = rng.randbytes(w * h * 4)
                else:
                    bw, bh = (w + 3) // 4, (h + 3) // 4
                    bpp = 8 if norm == 18 else 16
                    blocks = bytearray()
                    for idx in range(bw * bh):
                        if norm == 18:
                            # Alternate a > b, a < b, a == b, and random
                            c0 = rng.randrange(0, 65536)
                            c1 = rng.randrange(0, 65536)
                            if idx % 3 == 0 and c0 <= c1:
                                c0, c1 = max(c0, c1) | 1, min(c0, c1) & 0xFFFE
                            elif idx % 3 == 1 and c0 > c1:
                                c0, c1 = c1, c0
                            elif idx % 3 == 2:
                                c1 = c0
                            bits = rng.randrange(0, 1 << 32)
                            blocks += struct.pack("<HHI", c0, c1, bits)
                        elif norm == 19:
                            blocks += rng.randbytes(16)
                        else:
                            a0 = rng.randrange(0, 256)
                            a1 = rng.randrange(0, 256)
                            if idx % 3 == 0 and a0 <= a1:
                                a0, a1 = max(a0, a1, 1), min(a0, a1, 254)
                                if a0 == a1:
                                    a0 = min(255, a1 + 1)
                            elif idx % 3 == 1 and a0 > a1:
                                a0, a1 = a1, a0
                            elif idx % 3 == 2:
                                a1 = a0
                            abits = rng.randbytes(6)
                            c0, c1 = rng.randrange(0, 65536), rng.randrange(0, 65536)
                            cbits = rng.randrange(0, 1 << 32)
                            blocks += bytes((a0, a1)) + abits + struct.pack("<HHI", c0, c1, cbits)
                    raw = bytes(blocks)

                expected = _ref_rgba_level(w, h, raw, fmt)
                with self.subTest(fmt=fmt, w=w, h=h):
                    got = fast_textures.decode_dxt_blocks(raw, w, h, fmt)
                    self.assertIsInstance(got, bytearray)
                    self.assertEqual(got, expected)
                    # Confirm no dangling NumPy buffer export prevents bytearray resizing
                    got.extend(b"\x00")
                    self.assertEqual(len(got), len(expected) + 1)
                    # Also verify bytearray and unaligned memoryview inputs
                    mv = memoryview(b"\xaa" + raw + b"\xbb")[1:-1]
                    self.assertEqual(fast_textures.decode_dxt_blocks(mv, w, h, fmt), expected)
                    self.assertEqual(fast_textures.decode_dxt_blocks(bytearray(raw), w, h, fmt), expected)

    @unittest.skipUnless(_HAS_NUMPY, "NumPy unavailable in host Python; verified under bundled Python")
    def test_bake_alpha_matches_python_round_exact(self):
        from tools.doa2u_importer import fast_textures

        for opacity in (0.0, 0.25, 0.5, 1.0 / 3.0, 0.7, 1.0):
            for force_opaque in (False, True):
                with self.subTest(opacity=opacity, force_opaque=force_opaque):
                    base = bytearray(256 * 4 + 3)
                    for i in range(256):
                        base[i * 4 + 0] = (i * 3) & 0xFF
                        base[i * 4 + 1] = (i * 5) & 0xFF
                        base[i * 4 + 2] = (i * 7) & 0xFF
                        base[i * 4 + 3] = i
                    base[-3:] = b"\x11\x22\x33"
                    expected = bytearray(base)
                    for p in range(3, len(expected), 4):
                        expected[p] = round((255 if force_opaque else expected[p]) * opacity)

                    got = fast_textures.bake_alpha(base, opacity, force_opaque)
                    self.assertIs(got, base)
                    self.assertEqual(got, expected)

    @unittest.skipUnless(_HAS_NUMPY, "NumPy unavailable in host Python; verified under bundled Python")
    def test_decode_tx2d_matches_reference(self):
        from tools.doa2u_importer import fast_textures

        rng = random.Random(20261206)

        def make_block_fn(seed):
            r = random.Random(seed)
            cache = {}

            def fn(bx, by, bpp):
                key = (bx, by, bpp)
                if key not in cache:
                    cache[key] = r.randbytes(bpp)
                return cache[key]
            return fn

        specs = []
        # Cover formats 6,18,19,20,50,51,52,53 x linear/tiled x endian 0..3 x swizzles
        for idx, fmt in enumerate((6, 18, 19, 20, 50, 51, 52, 53)):
            for tiled in (False, True):
                endian = (idx + int(tiled)) % 4
                swizzle = (0, 1, 2, 3) if idx % 2 == 0 else (2, 1, 0, 5)
                w, h = (13, 7) if fmt != 6 and idx % 3 == 0 else (20, 12)
                specs.append(dict(
                    fmt=fmt, width=w, height=h, tiled=tiled, endian=endian,
                    swizzle=swizzle, packed_base=False,
                    raw_blocks=make_block_fn(1000 + idx * 10 + int(tiled)),
                ))
        # Cover small packed base w[9] & (1 << 11) with both width>height and width<=height
        for fmt in (6, 18, 20):
            for (w, h) in ((16, 8), (8, 16), (8, 8), (1, 1)):
                for tiled in (False, True):
                    specs.append(dict(
                        fmt=fmt, width=w, height=h, tiled=tiled, endian=1,
                        swizzle=(3, 0, 1, 4), packed_base=True,
                        raw_blocks=make_block_fn(5000 + fmt * 100 + w * 10 + h + int(tiled)),
                    ))

        native = _build_synthetic_xpr2(specs)
        for i in range(len(specs)):
            with self.subTest(index=i, fmt=specs[i]["fmt"], tiled=specs[i]["tiled"], packed=specs[i]["packed_base"]):
                expected = _ref_decode_tx2d(native, i)
                actual = fast_textures.decode_tx2d(native, i)
                self.assertEqual(actual, expected)

        # Validation / error parity checks
        bad_specs = [
            dict(fmt=7, width=4, height=4, raw_blocks=make_block_fn(1)),                 # unsupported fmt
            dict(fmt=18, width=4, height=4, stacked=True, raw_blocks=make_block_fn(2)), # stacked
            dict(fmt=18, width=4097, height=4097, raw_blocks=lambda bx, by, bpp: bytes(bpp)),  # >16M pixels
            dict(fmt=18, width=64, height=4, pitch=8, raw_blocks=make_block_fn(3)),     # pitch < bw
            dict(fmt=18, width=4, height=4, swizzle=(0, 1, 2, 6), raw_blocks=make_block_fn(4)),  # bad swizzle
            dict(fmt=18, width=4, height=4, desc_size=32, raw_blocks=make_block_fn(5)), # truncated desc
            dict(fmt=18, width=8, height=8, truncate_payload=2, raw_blocks=make_block_fn(6)),  # oob block
        ]
        # Build descriptor-only for the >16M pixel case without allocating 16M pixels
        bad_specs[2] = dict(fmt=18, width=4, height=4, raw_blocks=make_block_fn(7))
        bad_native = _build_synthetic_xpr2(bad_specs)
        # Patch descriptor 2's dimensions to 4097x4097 in-place
        bad_buf = bytearray(bad_native.data)
        _ref_put(bad_buf, bad_native.tagged("TX2D")[2].offset + 24, 4096 | (4096 << 13))
        bad_native.data = bytes(bad_buf)
        for i in [-1, len(bad_specs), *range(len(bad_specs))]:
            with self.subTest(bad_index=i):
                with self.assertRaises(_RefFormatError) as ref_err:
                    _ref_decode_tx2d(bad_native, i)
                with self.assertRaises(ValueError) as act_err:
                    fast_textures.decode_tx2d(bad_native, i)
                self.assertEqual(str(act_err.exception), str(ref_err.exception))

    @unittest.skipUnless(_HAS_NUMPY, "NumPy unavailable in host Python; verified under bundled Python")
    def test_source_rgba_cache_isolation_and_hit(self):
        from tools.doa2u_importer import fast_textures

        raw_dxt1 = bytes((0xFF, 0xFF, 0x00, 0x00, 0x55, 0x55, 0x55, 0x55)) * 4
        source = types.SimpleNamespace(data=b"source-blob-A")
        tex = types.SimpleNamespace(index=3, format=12, width=8, height=8)
        calls = 0

        def levels_fn(src, tx):
            nonlocal calls
            calls += 1
            return [(tx.width, tx.height, raw_dxt1)]

        cache = fast_textures.TextureCache()
        first = cache.source_rgba(source, tex, levels_fn)
        self.assertIsInstance(first, bytearray)
        self.assertEqual(calls, 1)
        self.assertEqual(cache.hits, 0)
        snapshot = bytes(first)

        # Mutate returned bytearray in-place like doa2u_body_writer.py:193
        for i in range(3, len(first), 4):
            first[i] = 17

        second = cache.source_rgba(source, tex, levels_fn)
        self.assertEqual(calls, 1)
        self.assertEqual(cache.hits, 1)
        self.assertIsNot(second, first)
        self.assertEqual(bytes(second), snapshot)

        # clear() forces re-decode
        cache.clear()
        third = cache.source_rgba(source, tex, levels_fn)
        self.assertEqual(calls, 2)
        self.assertEqual(bytes(third), snapshot)

    def test_install_and_restore_and_fail_closed(self):
        from tools.doa2u_importer import fast_textures

        # Build mock modules and verify atomic fail-closed before patching
        def orig_rgba_level(w, h, raw, fmt):
            return b"orig-rgba-level"

        def orig_source_rgba(src, tex):
            return b"orig-source-rgba"

        def orig_texture(src, tex, tmpl, payload, opacity=1.0, force_opaque=False):
            return b"orig-texture"

        def orig_doa4_decode(native, idx):
            return b"orig-doa4-decode"

        def orig_doa3_decode(native, idx):
            return b"orig-doa3-decode"

        raw_dxt1 = bytes((0x00, 0xF8, 0x1F, 0x00, 0xE4, 0xE4, 0xE4, 0xE4)) * 4
        raw_mip = bytes((0x00, 0xF8, 0x1F, 0x00, 0xE4, 0xE4, 0xE4, 0xE4))
        raw_mip2 = bytes((0x00, 0xF8, 0x1F, 0x00, 0x1B, 0x1B, 0x1B, 0x1B))

        def mock_levels(src, tx):
            return [(8, 8, raw_dxt1), (4, 4, raw_mip), (2, 2, raw_mip2)]

        def make_modules():
            tex_writer = types.SimpleNamespace(
                rgba_level=orig_rgba_level,
                source_rgba=orig_source_rgba,
                texture=orig_texture,
                layout=_ref_layout,
                append=_ref_append,
                put=_ref_put,
                u32=_ref_u32,
                align=_ref_align,
                levels=mock_levels,
            )
            doa4_textures = types.SimpleNamespace(decode=orig_doa4_decode)
            doa3_writer = types.SimpleNamespace(
                decode=orig_doa3_decode,
                append=_ref_append,
                put=_ref_put,
                u32=_ref_u32,
                align=_ref_align,
            )
            doa2u_textures = types.SimpleNamespace(levels=mock_levels)
            return {
                "doa2u_texture_writer": tex_writer,
                "tools.doa4_resources.textures": doa4_textures,
                "doa3_resource_writer": doa3_writer,
                "tools.doa2u_resources.textures": doa2u_textures,
            }

        # Missing attribute on any module raises FastHookError without partial patching
        for mod_name, attr in (
            ("doa2u_texture_writer", "rgba_level"),
            ("doa2u_texture_writer", "source_rgba"),
            ("doa2u_texture_writer", "texture"),
            ("tools.doa4_resources.textures", "decode"),
            ("doa3_resource_writer", "decode"),
            ("tools.doa2u_resources.textures", "levels"),
        ):
            mods = make_modules()
            delattr(mods[mod_name], attr)
            with self.subTest(missing=(mod_name, attr)):
                with self.assertRaises(fast_textures.FastHookError):
                    fast_textures.install(modules=mods)
                # Ensure no partial patching occurred
                if hasattr(mods["doa2u_texture_writer"], "rgba_level"):
                    self.assertIs(mods["doa2u_texture_writer"].rgba_level, orig_rgba_level)
                if hasattr(mods["doa2u_texture_writer"], "source_rgba"):
                    self.assertIs(mods["doa2u_texture_writer"].source_rgba, orig_source_rgba)
                if hasattr(mods["doa2u_texture_writer"], "texture"):
                    self.assertIs(mods["doa2u_texture_writer"].texture, orig_texture)
                if hasattr(mods["tools.doa4_resources.textures"], "decode"):
                    self.assertIs(mods["tools.doa4_resources.textures"].decode, orig_doa4_decode)
                if hasattr(mods["doa3_resource_writer"], "decode"):
                    self.assertIs(mods["doa3_resource_writer"].decode, orig_doa3_decode)

        # Install, execute patched functions, and restore
        mods = make_modules()
        cache = fast_textures.TextureCache()
        restore = fast_textures.install(cache, modules=mods)
        tw = mods["doa2u_texture_writer"]
        d4 = mods["tools.doa4_resources.textures"]
        d3 = mods["doa3_resource_writer"]
        self.assertIsNot(tw.rgba_level, orig_rgba_level)
        self.assertIsNot(tw.source_rgba, orig_source_rgba)
        self.assertIsNot(tw.texture, orig_texture)
        self.assertIsNot(d4.decode, orig_doa4_decode)
        self.assertIsNot(d3.decode, orig_doa3_decode)

        if _HAS_NUMPY:
            src = types.SimpleNamespace(data=b"src-install")
            tx = types.SimpleNamespace(index=0, format=12, width=8, height=8)
            self.assertEqual(tw.rgba_level(8, 8, raw_dxt1, 18), _ref_rgba_level(8, 8, raw_dxt1, 18))
            got1 = tw.source_rgba(src, tx)
            self.assertEqual(got1, _ref_rgba_level(8, 8, raw_dxt1, 18))
            got2 = tw.source_rgba(src, tx)
            self.assertEqual(cache.hits, 1)
            self.assertEqual(got2, got1)

            template = bytearray(40)
            _ref_put(template, 28, (0 << 1) | (1 << 4) | (2 << 7) | (3 << 10))
            for opacity, opaque in ((1.0, False), (0.5, False), (0.7, True)):
                p_ref = bytearray(b"hdr")
                p_fast = bytearray(b"hdr")
                out_ref = _ref_texture(src, tx, template, p_ref, mock_levels, opacity, force_opaque=opaque)
                out_fast = tw.texture(src, tx, template, p_fast, opacity, force_opaque=opaque)
                self.assertEqual(out_fast, out_ref)
                self.assertEqual(p_fast, p_ref)

            native = _build_synthetic_xpr2([dict(
                fmt=18, width=8, height=8, tiled=True, endian=2, swizzle=(0, 1, 2, 3),
                raw_blocks=lambda bx, by, bpp: raw_dxt1[(by * 2 + bx) * bpp:(by * 2 + bx + 1) * bpp],
            )])
            self.assertEqual(d4.decode(native, 0), _ref_decode_tx2d(native, 0))
            self.assertEqual(d3.decode(native, 0), _ref_decode_tx2d(native, 0))

        restore()
        self.assertIs(tw.rgba_level, orig_rgba_level)
        self.assertIs(tw.source_rgba, orig_source_rgba)
        self.assertIs(tw.texture, orig_texture)
        self.assertIs(d4.decode, orig_doa4_decode)
        self.assertIs(d3.decode, orig_doa3_decode)


def _ref_neutral_fit(palette, source, train):
    """Exact copy of tools.doa2u_resources.native_fit.neutral_fit for parity tests."""
    import numpy as np

    nv = source.shape[1]
    nweights = palette.shape[1]
    assert nweights in (2, 3)

    def evaluate(weights):
        blend = np.einsum("vk,tkij->tvij", weights, palette)
        neutral = blend[0, :, :3, :3]
        valid = np.abs(np.linalg.det(neutral)) > 1e-5
        local = np.zeros((nv, 4))
        local[:, 3] = 1
        local[valid, :3] = np.linalg.solve(neutral[valid], (source[0] - blend[0, :, :3, 3])[valid, :, None])[..., 0]
        prediction = np.einsum("tvij,vj->tvi", blend, local)[..., :3]
        cost = np.sum((prediction[train] - source[train]) ** 2, axis=(0, 2))
        cost[~valid] = np.inf
        return cost, local

    best = np.full(nv, np.inf)
    weights = np.zeros((nv, nweights))
    for a in range(11):
        for b in (range(11 - a) if nweights == 3 else [10 - a]):
            candidate = np.tile(([a / 10, b / 10, 1 - (a + b) / 10] if nweights == 3 else [a / 10, b / 10]), (nv, 1))
            cost, _ = evaluate(candidate)
            improve = cost < best
            weights[improve] = candidate[improve]
            best[improve] = cost[improve]
    directions = [np.eye(nweights)[i] - np.eye(nweights)[j] for i in range(nweights) for j in range(nweights) if i != j]
    step = 0.05
    while step > 1e-5:
        for _ in range(8):
            changed = False
            for direction in directions:
                candidate = weights + step * direction
                valid = np.all(candidate >= -1e-10, axis=1)
                candidate[~valid] = weights[~valid]
                cost, _ = evaluate(candidate)
                improve = cost < best - 1e-16
                if improve.any():
                    changed = True
                weights[improve] = candidate[improve]
                best[improve] = cost[improve]
            if not changed:
                break
        step *= 0.5
    return weights, evaluate(weights)[1]


def _make_synthetic_fit_case(seed, nposes, nweights, nv, noise=0.015, near_singular_pose0=False):
    import numpy as np

    rng = np.random.default_rng(seed)
    palette = np.zeros((nposes, nweights, 4, 4), dtype=np.float64)
    palette[:, :, 3, 3] = 1.0
    for t in range(nposes):
        for k in range(nweights):
            # Build orthogonal rotation via QR + realistic scale/translation
            q, _ = np.linalg.qr(rng.normal(size=(3, 3)))
            if np.linalg.det(q) < 0:
                q[:, 0] *= -1.0
            if near_singular_pose0 and t == 0:
                # Near-singular pose 0 where opposing weights drive det(neutral) close to 1e-5
                if k == 0:
                    q = np.diag([1.0, 1.0, 1.0])
                elif k == 1:
                    q = np.diag([-1.0 + 3e-5, 1.0, 1.0])
                else:
                    q = np.diag([0.0, 1.0, 1.0])
            palette[t, k, :3, :3] = q
            palette[t, k, :3, 3] = rng.normal(scale=0.5, size=3)

    true_w = rng.dirichlet(np.ones(nweights), size=nv)
    # Force explicit boundary weights (0.0 and 1.0) on leading vertices
    boundary = (
        [[1.0, 0.0, 0.0], [0.0, 1.0, 0.0], [0.0, 0.0, 1.0], [0.5, 0.5, 0.0], [0.0, 0.35, 0.65], [0.7, 0.0, 0.3]]
        if nweights == 3
        else [[1.0, 0.0], [0.0, 1.0], [0.25, 0.75], [0.5, 0.5]]
    )
    for i, bw in enumerate(boundary):
        if i < nv:
            true_w[i] = bw

    local_true = np.ones((nv, 4), dtype=np.float64)
    local_true[:, :3] = rng.normal(scale=0.8, size=(nv, 3))
    blend = np.einsum("vk,tkij->tvij", true_w, palette)
    source = np.einsum("tvij,vj->tvi", blend, local_true)[..., :3].copy()
    if noise > 0.0:
        source[1:] += rng.normal(scale=noise, size=source[1:].shape)
    return palette, source


class FastFitTests(unittest.TestCase):
    def test_stdlib_only_import(self):
        path = os.path.join(ROOT, "tools", "doa2u_importer", "fast_fit.py")
        with open(path, encoding="utf-8") as f:
            tree = ast.parse(f.read(), path)
        for node in ast.walk(tree):
            if isinstance(node, ast.Import):
                mods = [a.name.split(".")[0] for a in node.names]
            elif isinstance(node, ast.ImportFrom):
                if node.level:
                    continue
                mods = [node.module.split(".")[0]]
            else:
                continue
            for mod in mods:
                self.assertIn(mod, sys.stdlib_module_names, f"fast_fit.py imports non-stdlib module {mod!r}")

        code = (
            "import sys; sys.path.insert(0, %r); "
            "import tools.doa2u_importer.fast_fit; "
            "assert 'numpy' not in sys.modules, 'numpy eagerly imported'"
        ) % (ROOT,)
        res = subprocess.run([sys.executable, "-X", "utf8", "-E", "-s", "-B", "-c", code], capture_output=True, text=True)
        self.assertEqual(res.returncode, 0, res.stderr or res.stdout)

    @unittest.skipUnless(_HAS_NUMPY, "NumPy unavailable in host Python; verified under bundled Python")
    def test_neutral_fit_3weight_and_2weight_match_reference(self):
        import numpy as np
        from tools.doa2u_importer import fast_fit

        train = [0, 1, 2, 3, 4, 5, 6]
        cases = [
            ("3w_realistic", 3, 300, False),
            ("2w_realistic", 2, 300, False),
            ("2w_chunk_boundary", 2, 2055, False),
            ("3w_near_singular", 3, 60, True),
            ("2w_near_singular", 2, 60, True),
            ("3w_empty", 3, 0, False),
        ]
        for label, nweights, nv, near_sing in cases:
            with self.subTest(case=label):
                palette, source = _make_synthetic_fit_case(
                    20261206 + nweights + int(near_sing) * 100,
                    nposes=9,
                    nweights=nweights,
                    nv=nv,
                    noise=0.02,
                    near_singular_pose0=near_sing,
                )
                ref_w, ref_local = _ref_neutral_fit(palette, source, train)
                fast_w, fast_local = fast_fit.neutral_fit(palette, source, train)

                self.assertEqual(fast_w.shape, ref_w.shape)
                self.assertEqual(fast_local.shape, ref_local.shape)
                np.testing.assert_array_equal(fast_w.astype(np.float32), ref_w.astype(np.float32))
                np.testing.assert_array_equal(fast_local.astype(np.float32), ref_local.astype(np.float32))
                self.assertTrue(np.allclose(fast_w, ref_w, atol=1e-12, rtol=0.0))
                self.assertTrue(np.allclose(fast_local, ref_local, atol=1e-12, rtol=0.0))

    @unittest.skipUnless(_HAS_NUMPY, "NumPy unavailable in host Python; verified under bundled Python")
    def test_neutral_fit_singular_grid_point(self):
        import numpy as np
        from tools.doa2u_importer import fast_fit

        train = [0, 1, 2, 3, 4, 5, 6]
        # Construct 3-weight palette where w0 == w1 (e.g. (0.5,0.5,0.0), (0.4,0.4,0.2), (0.3,0.3,0.4))
        # has det(neutral) == 0 because row 0 of blend[0, :3, :3] cancels to zero.
        rng = np.random.default_rng(777)
        palette = np.zeros((9, 3, 4, 4), dtype=np.float64)
        palette[:, :, 3, 3] = 1.0
        for t in range(9):
            for k in range(3):
                q, _ = np.linalg.qr(rng.normal(size=(3, 3)))
                if np.linalg.det(q) < 0:
                    q[:, 0] *= -1.0
                palette[t, k, :3, :3] = q
                palette[t, k, :3, 3] = rng.normal(scale=0.3, size=3)
        palette[0, 0, :3, :3] = np.diag([1.0, 1.0, 1.0])
        palette[0, 1, :3, :3] = np.diag([-1.0, 1.0, 1.0])
        palette[0, 2, :3, :3] = np.diag([0.0, 1.0, 1.0])

        nv = 40
        true_w = np.tile(np.array([0.4, 0.4, 0.2]), (nv, 1))
        true_w[:10] = [0.7, 0.2, 0.1]
        true_w[10:20] = [0.1, 0.6, 0.3]
        local_true = np.ones((nv, 4), dtype=np.float64)
        local_true[:, :3] = rng.normal(scale=0.5, size=(nv, 3))
        blend = np.einsum("vk,tkij->tvij", true_w, palette)
        source = np.einsum("tvij,vj->tvi", blend, local_true)[..., :3].copy()
        source[1:] += rng.normal(scale=0.01, size=source[1:].shape)

        ref_w, ref_local = _ref_neutral_fit(palette, source, train)
        fast_w, fast_local = fast_fit.neutral_fit(palette, source, train)
        np.testing.assert_array_equal(fast_w.astype(np.float32), ref_w.astype(np.float32))
        np.testing.assert_array_equal(fast_local.astype(np.float32), ref_local.astype(np.float32))
        self.assertTrue(np.allclose(fast_w, ref_w, atol=1e-12, rtol=0.0))
        self.assertTrue(np.allclose(fast_local, ref_local, atol=1e-12, rtol=0.0))

        # 2-weight singular grid point (0.5, 0.5)
        pal2 = palette[:, :2].copy()
        ref_w2, ref_local2 = _ref_neutral_fit(pal2, source, train)
        fast_w2, fast_local2 = fast_fit.neutral_fit(pal2, source, train)
        np.testing.assert_array_equal(fast_w2.astype(np.float32), ref_w2.astype(np.float32))
        np.testing.assert_array_equal(fast_local2.astype(np.float32), ref_local2.astype(np.float32))
        self.assertTrue(np.allclose(fast_w2, ref_w2, atol=1e-12, rtol=0.0))
        self.assertTrue(np.allclose(fast_local2, ref_local2, atol=1e-12, rtol=0.0))

        # All grid points singular at pose 0
        pal_all_sing = palette.copy()
        pal_all_sing[0, :, :3, :3] = 0.0
        ref_ws, ref_ls = _ref_neutral_fit(pal_all_sing, source[:, :5], train)
        fast_ws, fast_ls = fast_fit.neutral_fit(pal_all_sing, source[:, :5], train)
        np.testing.assert_array_equal(fast_ws.astype(np.float32), ref_ws.astype(np.float32))
        np.testing.assert_array_equal(fast_ls.astype(np.float32), ref_ls.astype(np.float32))

    def test_install_and_restore_fail_closed(self):
        from tools.doa2u_importer import fast_fit

        def orig_neutral_fit(palette, source, train):
            return "orig-weights", "orig-local"

        # Missing attribute -> FastHookError without modifying module
        missing_mod = types.SimpleNamespace()
        with self.assertRaises(fast_fit.FastHookError):
            fast_fit.install(module=missing_mod)

        # Non-callable attribute -> FastHookError without overwriting original attribute
        bad_mod = types.SimpleNamespace(neutral_fit=12345)
        with self.assertRaises(fast_fit.FastHookError):
            fast_fit.install(module=bad_mod)
        self.assertEqual(bad_mod.neutral_fit, 12345)

        # Unresolvable default import raises FastHookError cleanly
        with mock.patch.object(fast_fit.importlib, "import_module", side_effect=ImportError("no engine")):
            with self.assertRaises(fast_fit.FastHookError):
                fast_fit.install()

        # Valid install -> patches neutral_fit, executes, and restore() puts original back
        fake_mod = types.SimpleNamespace(neutral_fit=orig_neutral_fit)
        restore = fast_fit.install(module=fake_mod)
        self.assertIsNot(fake_mod.neutral_fit, orig_neutral_fit)
        self.assertIs(fake_mod.neutral_fit, fast_fit.neutral_fit)

        if _HAS_NUMPY:
            import numpy as np

            palette, source = _make_synthetic_fit_case(999, nposes=9, nweights=3, nv=16, noise=0.01)
            train = [0, 1, 2, 3, 4, 5, 6]
            ref_w, ref_local = _ref_neutral_fit(palette, source, train)
            got_w, got_local = fake_mod.neutral_fit(palette, source, train)
            np.testing.assert_array_equal(got_w.astype(np.float32), ref_w.astype(np.float32))
            np.testing.assert_array_equal(got_local.astype(np.float32), ref_local.astype(np.float32))

        restore()
        self.assertIs(fake_mod.neutral_fit, orig_neutral_fit)
        self.assertEqual(fake_mod.neutral_fit(None, None, None), ("orig-weights", "orig-local"))


def _build_afs_with_names(entries_with_names, order, include_dir=True):
    """Build a synthetic AFS archive with optional trailing 48-byte filename directory table."""
    count = len(entries_with_names)
    head = 8 + 8 * count + (8 if include_dir else 0)
    pos = (head + 0x7FF) & ~0x7FF
    offsets = [0] * count
    blob = bytearray()
    for idx in order:
        _, payload = entries_with_names[idx]
        offsets[idx] = pos + len(blob)
        blob += payload + bytes(-len(payload) % 0x800)
    dir_off = pos + len(blob) if include_dir else 0
    dir_size = 48 * count if include_dir else 0
    header = bytearray(b"AFS\0" + struct.pack("<I", count))
    for i, (_, payload) in enumerate(entries_with_names):
        header += struct.pack("<II", offsets[i], len(payload))
    if include_dir:
        header += struct.pack("<II", dir_off, dir_size)
    header += bytes(pos - len(header))
    tail = bytearray()
    if include_dir:
        for name, _ in entries_with_names:
            raw_name = name.encode("ascii")
            rec = bytearray(48)
            rec[:min(32, len(raw_name))] = raw_name[:32]
            tail += rec
    return bytes(header + blob + tail)


def _build_synthetic_runtime_xbe(data_init=b"\x11\x22\x33\x44" * 16):
    """Build a minimal synthetic XBE with a read-only .text section and a writable .data+BSS section."""
    base = 0x10000
    sec_tab = 0x180
    text_off, text_va, text_vsize = 0x400, 0x11000, 0x100
    data_off, data_va, data_vsize = 0x600, 0x500000, 0x400
    total = data_off + len(data_init)
    raw = bytearray(total)
    raw[0:4] = b"XBEH"
    struct.pack_into("<I", raw, 0x104, base)
    struct.pack_into("<II", raw, 0x11C, 2, base + sec_tab)
    # Section 0: .text (read-only/executable, flags=0x16)
    struct.pack_into("<5I", raw, sec_tab, 0x16, text_va, text_vsize, text_off, text_vsize)
    raw[text_off:text_off + text_vsize] = b"\x90" * text_vsize
    # Section 1: .data (writable + BSS, flags=0x7)
    struct.pack_into("<5I", raw, sec_tab + 56, 0x7, data_va, data_vsize, data_off, len(data_init))
    raw[data_off:data_off + len(data_init)] = data_init
    return bytes(raw)


class FastRuntimeTests(unittest.TestCase):
    def setUp(self):
        self.tmp = tempfile.mkdtemp(prefix="t_d2u_fast_rt_")
        self.addCleanup(shutil.rmtree, self.tmp, True)

    def test_stdlib_only_import(self):
        path = os.path.join(ROOT, "tools", "doa2u_importer", "fast_runtime.py")
        with open(path, encoding="utf-8") as f:
            tree = ast.parse(f.read(), path)
        for node in ast.walk(tree):
            if isinstance(node, ast.Import):
                mods = [a.name.split(".")[0] for a in node.names]
            elif isinstance(node, ast.ImportFrom):
                if node.level:
                    continue
                mods = [node.module.split(".")[0]]
            else:
                continue
            for mod in mods:
                self.assertIn(mod, sys.stdlib_module_names, f"fast_runtime.py imports non-stdlib module {mod!r}")

        code = "\n".join((
            "import sys",
            f"sys.path.insert(0, {ROOT!r})",
            "import tools.doa2u_importer.fast_runtime",
            "for mod in ('numpy', 'unicorn', 'PIL'):",
            "    assert mod not in sys.modules, f'{mod} eagerly imported'",
        ))
        res = subprocess.run([sys.executable, "-X", "utf8", "-E", "-s", "-B", "-c", code], capture_output=True, text=True)
        self.assertEqual(res.returncode, 0, res.stderr or res.stdout)

    def test_extract_afs_entries_writes_indexed_names_and_rejects_traversal(self):
        from tools.doa2u_importer import fast_runtime

        entries = [
            ("kas00.xpr", b"XPR-PAYLOAD-0" * 5),
            ("skip.bin", b"SHOULD-NOT-EXTRACT"),
            ("kas00.cat", b"CAT-PAYLOAD-2" * 3),
        ]
        afs_path = _put(os.path.join(self.tmp, "datadvd.afs"), _build_afs_with_names(entries, order=[2, 0, 1]))
        out_dir = os.path.join(self.tmp, "out")
        written = fast_runtime.extract_afs_entries(afs_path, out_dir, [2, 0])
        self.assertEqual(
            [os.path.basename(p) for p in written],
            ["0002_kas00.cat", "0000_kas00.xpr"],
        )
        self.assertEqual(sorted(os.listdir(out_dir)), ["0000_kas00.xpr", "0002_kas00.cat"])
        with open(os.path.join(out_dir, "0002_kas00.cat"), "rb") as f:
            self.assertEqual(f.read(), entries[2][1])
        with open(os.path.join(out_dir, "0000_kas00.xpr"), "rb") as f:
            self.assertEqual(f.read(), entries[0][1])

        # Archive without trailing directory table falls back to <index:04d>.bin
        nodir_path = _put(os.path.join(self.tmp, "nodir.afs"), _build_afs_with_names(entries, order=[0, 1, 2], include_dir=False))
        nodir_out = os.path.join(self.tmp, "out_nodir")
        written_nodir = fast_runtime.extract_afs_entries(nodir_path, nodir_out, [1])
        self.assertEqual([os.path.basename(p) for p in written_nodir], ["0001.bin"])
        with open(written_nodir[0], "rb") as f:
            self.assertEqual(f.read(), entries[1][1])

        # Path traversal names must be rejected
        for bad_name in ("../evil.xpr", "sub/evil.xpr", "sub\\evil.xpr", "C:evil.xpr", ""):
            bad_afs = _put(
                os.path.join(self.tmp, f"bad_{abs(hash(bad_name))}.afs"),
                _build_afs_with_names([(bad_name, b"evil")], order=[0]),
            )
            bad_out = os.path.join(self.tmp, "bad_out")
            with self.subTest(bad_name=bad_name):
                with self.assertRaises(ValueError):
                    fast_runtime.extract_afs_entries(bad_afs, bad_out, [0])

    def test_machine_cache_resets_dirty_memory_and_registers_between_acquires(self):
        from tools.doa2u_importer import fast_runtime

        data_init = b"\xAB\xCD\xEF\x01" * 16
        xbe_bytes = _build_synthetic_runtime_xbe(data_init)
        xbe_path = _put(os.path.join(self.tmp, "DOA2.xbe"), xbe_bytes)
        xbe_path2 = _put(os.path.join(self.tmp, "DOA2_other.xbe"), xbe_bytes)

        init_calls = 0

        class MockUc:
            def __init__(self):
                self.mem = bytearray(0x4000000)
                self.regs = {}
                self.reg_writes = []

            def mem_map(self, addr, size):
                pass

            def mem_read(self, addr, size):
                return bytes(self.mem[addr:addr + size])

            def mem_write(self, addr, data):
                self.mem[addr:addr + len(data)] = data

            def reg_write(self, reg_id, val):
                self.regs[reg_id] = val
                self.reg_writes.append((reg_id, val))

        class MockMachine:
            def __init__(self):
                nonlocal init_calls
                init_calls += 1
                with open(os.environ["DOA2U_SOURCE_XBE"], "rb") as f:
                    self.raw = f.read()
                self.u = MockUc()
                self.u.mem_map(0, 0x4000000)
                base = struct.unpack_from("<I", self.raw, 0x104)[0]
                count, table = struct.unpack_from("<II", self.raw, 0x11C)
                for i in range(count):
                    _, va, _, off, n = struct.unpack_from("<5I", self.raw, table - base + 56 * i)
                    if n:
                        self.u.mem_write(va, self.raw[off:off + n])
                self.u.reg_write(249, 0x1F80)
                self.u.reg_write(246, 0x27F)
                self.u.reg_write(247, 0xFFFF)

        cache = fast_runtime.MachineCache(MockMachine)
        with mock.patch.dict(os.environ, {"DOA2U_SOURCE_XBE": xbe_path}):
            m1 = cache.acquire()
            self.assertEqual(init_calls, 1)
            # Dirty writable .data, .data BSS, scratch regions, and FPU/SSE control registers
            m1.u.mem_write(0x500004, b"\xDE\xAD\xBE\xEF")
            m1.u.mem_write(0x500280, b"\x99" * 32)
            m1.u.mem_write(0x1600040, b"\x77" * 64)
            m1.u.mem_write(0x1700400, b"\x55" * 16)
            m1.u.reg_writes.clear()
            m1.u.reg_write(249, 0)
            m1.u.reg_write(246, 0)
            m1.u.reg_write(247, 0)

            m2 = cache.acquire()
            self.assertIs(m2, m1)
            self.assertEqual(init_calls, 1)
            self.assertEqual(m2.u.mem_read(0x500000, len(data_init)), data_init)
            self.assertEqual(m2.u.mem_read(0x500280, 32), bytes(32))
            self.assertEqual(m2.u.mem_read(0x1600040, 64), bytes(64))
            self.assertEqual(m2.u.mem_read(0x1700400, 16), bytes(16))
            self.assertEqual(m2.u.regs[249], 0x1F80)
            self.assertEqual(m2.u.regs[246], 0x27F)
            self.assertEqual(m2.u.regs[247], 0xFFFF)

            # Updating XBE mtime/size invalidates cached Machine
            st = os.stat(xbe_path)
            os.utime(xbe_path, ns=(st.st_atime_ns, st.st_mtime_ns + 5_000_000))
            m3 = cache.acquire()
            self.assertIsNot(m3, m1)
            self.assertEqual(init_calls, 2)

        # Changing XBE path invalidates cached Machine
        with mock.patch.dict(os.environ, {"DOA2U_SOURCE_XBE": xbe_path2}):
            m4 = cache.acquire()
            self.assertIsNot(m4, m3)
            self.assertEqual(init_calls, 3)

    def test_skeleton_cache_hit_miss_and_concurrent_race(self):
        import threading
        from tools.doa2u_importer import fast_runtime

        cache_root = os.path.join(self.tmp, "skel_cache")
        cache = fast_runtime.SkeletonCache(cache_root)
        k1 = cache.key(5, 2, 3, [5, 4], "a" * 64, "retail")
        k2 = cache.key(5, 2, 3, [5, 5], "a" * 64, "retail")
        self.assertEqual(len(k1), 64)
        self.assertNotEqual(k1, k2)

        miss_dir = os.path.join(self.tmp, "miss_skel")
        miss_log = os.path.join(self.tmp, "miss_logs", "skeleton-native.log")
        self.assertFalse(cache.try_restore(k1, miss_dir, miss_log))

        src_skel = os.path.join(self.tmp, "src_skel")
        src_log = os.path.join(self.tmp, "src_logs", "skeleton-native.log")
        files = {
            "manifest.json": b'{"source_poses": [1, 2]}\n',
            "skeleton-native.bin": b"\x00\x01\x02\x03" * 64,
            "axis-mapping.json": b'[{"bone": 0}]\n',
        }
        for name, payload in files.items():
            _put(os.path.join(src_skel, name), payload)
        log_bytes = b"PASS: write new probe result\nRESULT failures=0 mode=--skeleton-batch\n"
        _put(src_log, log_bytes)

        cache.store(k1, src_skel, src_log)

        hit_dir = os.path.join(self.tmp, "hit_skel")
        hit_log = os.path.join(self.tmp, "hit_logs", "skeleton-native.log")
        self.assertTrue(cache.try_restore(k1, hit_dir, hit_log))
        for name, payload in files.items():
            with open(os.path.join(hit_dir, name), "rb") as f:
                self.assertEqual(f.read(), payload)
        with open(hit_log, "rb") as f:
            self.assertEqual(f.read(), log_bytes)

        # Truncated/corrupt cached file must fail closed (return False)
        with open(os.path.join(cache_root, k1, "skeleton-native.bin"), "wb") as f:
            f.write(b"truncated")
        self.assertFalse(cache.try_restore(k1, os.path.join(self.tmp, "bad_skel"), os.path.join(self.tmp, "bad.log")))

        # Concurrent 4-thread race on the same key
        race_key = cache.key(6, 2, 1, [4, 4], "b" * 64, "rev1")
        barrier = threading.Barrier(4)
        errors = []

        def worker():
            try:
                barrier.wait(timeout=5)
                cache.store(race_key, src_skel, src_log)
            except BaseException as exc:
                errors.append(exc)

        threads = [threading.Thread(target=worker) for _ in range(4)]
        for t in threads:
            t.start()
        for t in threads:
            t.join(timeout=10)
        self.assertEqual(errors, [])
        self.assertTrue(cache.try_restore(race_key, os.path.join(self.tmp, "race_skel"), os.path.join(self.tmp, "race.log")))
        self.assertEqual([n for n in os.listdir(cache_root) if n.startswith(".tmp-")], [])

        # Transient Windows PermissionError on os.rename retries cleanly and recovers
        retry_key = cache.key(7, 2, 1, [4, 4], "c" * 64, "rev1")
        real_rename = os.rename
        rename_attempts = 0

        def flaky_rename(src, dst):
            nonlocal rename_attempts
            rename_attempts += 1
            if rename_attempts == 1:
                raise PermissionError(5, "transient lock")
            return real_rename(src, dst)

        with mock.patch("os.rename", side_effect=flaky_rename), mock.patch("time.sleep"):
            cache.store(retry_key, src_skel, src_log)
        self.assertEqual(rename_attempts, 2)
        self.assertTrue(cache.try_restore(retry_key, os.path.join(self.tmp, "retry_skel"), os.path.join(self.tmp, "retry.log")))
        self.assertEqual([n for n in os.listdir(cache_root) if n.startswith(".tmp-")], [])

        # PermissionError when winner already created ready.json returns cleanly without temp leaks
        win_key = cache.key(8, 2, 1, [4, 4], "d" * 64, "rev1")
        win_entry = os.path.join(cache_root, win_key)

        def race_lost_rename(src, dst):
            os.makedirs(win_entry, exist_ok=True)
            _put(os.path.join(win_entry, "ready.json"), b'{"format": 1}')
            raise PermissionError(5, "winner holds dir")

        with mock.patch("os.rename", side_effect=race_lost_rename):
            cache.store(win_key, src_skel, src_log)
        self.assertEqual([n for n in os.listdir(cache_root) if n.startswith(".tmp-")], [])

    def test_source_inspection_skips_textures_png_and_writes_inspection_json(self):
        import contextlib
        import io
        import json
        from pathlib import Path
        from tools.doa2u_importer import fast_runtime

        out = Path(self.tmp) / "build"
        logs = out / "logs"
        out.mkdir(parents=True)
        logs.mkdir(parents=True)

        physics_calls = []
        roll_calls = []

        def fake_save(path, value):
            p = Path(path)
            p.parent.mkdir(parents=True, exist_ok=True)
            p.write_text(json.dumps(value, indent=2) + "\n", encoding="utf-8")

        def fake_script(name, config, log, mode=None):
            src_dir = out / "source"
            src_dir.mkdir(parents=True, exist_ok=True)
            (src_dir / "kas00-resolved.xpr").write_bytes(b"XPR0-bytes")
            (src_dir / "kas00.cat").write_bytes(b"CAT-bytes")
            (src_dir / "source.json").write_text(
                json.dumps({
                    "inputs": [{"name": "kas00.xpr", "input_sha256": "e" * 64}],
                    "source_slot": {"character": 5, "costume_index": 0},
                }),
                encoding="utf-8",
            )

        def fake_orig_source_inspection(spec, o, l):
            raise AssertionError("original source_inspection should be replaced")

        cli_mod = types.SimpleNamespace(
            ROOT=Path(self.tmp),
            save=fake_save,
            script=fake_script,
            execute=lambda cmd, log: None,
            source_inspection=fake_orig_source_inspection,
            build=lambda spec, o, validation="full": None,
        )
        mods = {
            "doa2u_native": types.SimpleNamespace(Machine=lambda: None),
            "tools.doa2u_resources.cli": cli_mod,
            "tools.editor_paths": types.SimpleNamespace(afs_command=lambda: ["DOA4CharacterEditor.exe"]),
            "prepare_doa2u_conversion": types.SimpleNamespace(subprocess=types.SimpleNamespace(run=lambda *a, **kw: None)),
            "prepare_doa2u_arm_skeleton": types.SimpleNamespace(main=lambda: None),
        }

        class FakeXpr:
            def __init__(self, data):
                self.data = data
                self.textures = [types.SimpleNamespace(index=0)]

            def texture_dds(self, tex):
                raise AssertionError("texture_dds should not be called when skipping textures.png")

        class FakeCat:
            def __init__(self, data):
                self.data = data

        fake_formats = types.ModuleType("tools.doa2u_resources.formats")
        fake_formats.Xpr = FakeXpr
        fake_formats.Cat = FakeCat
        fake_layout = types.ModuleType("doa2u_layout")
        fake_layout.layout = lambda x, c: {"ids": {0: 0}, "fitted": {0: {"bone": 8}}}
        fake_roll = types.ModuleType("doa2u_arm_roll_package")
        fake_roll.derive_rules = lambda x, c, p: (roll_calls.append((x, c, p)) or [{"upper": 8}])
        fake_chain = types.ModuleType("doa2u_chain_writer")
        fake_chain.costume_physics = lambda c, ids: (physics_calls.append((c, ids)) or (b"", []))

        class PoisonPIL:
            def __getattr__(self, name):
                raise AssertionError(f"PIL.{name} must not be accessed")

        stub_sys = {
            "tools.doa2u_resources.formats": fake_formats,
            "doa2u_layout": fake_layout,
            "doa2u_arm_roll_package": fake_roll,
            "doa2u_chain_writer": fake_chain,
            "PIL": PoisonPIL(),
            "PIL.Image": PoisonPIL(),
            "PIL.ImageDraw": PoisonPIL(),
        }

        spec = {
            "source": {"asset": "kas00", "character": 5, "internal_index": 0, "xpr_sha256": "e" * 64},
            "visual_description": "test kas00",
        }
        handle = fast_runtime.install_runtime_hooks(modules=mods)
        try:
            stdout_buf = io.StringIO()
            with mock.patch.dict(sys.modules, stub_sys), contextlib.redirect_stdout(stdout_buf):
                ret = cli_mod.source_inspection(spec, out, logs)
            self.assertEqual(ret, out / "source")
            self.assertIn("Inspected kas00:", stdout_buf.getvalue())
            self.assertEqual(len(physics_calls), 1)
            self.assertEqual(len(roll_calls), 1)
            self.assertFalse((out / "textures.png").exists())
            insp = json.loads((out / "inspection.json").read_text(encoding="utf-8"))
            self.assertEqual(insp["layout"], {"ids": {"0": 0}, "fitted": {"0": {"bone": 8}}})
            self.assertEqual(insp["arm_roll_preflight"], [{"upper": 8}])
            self.assertEqual(insp["native_lookup"], {"character": 5, "costume_index": 0})
        finally:
            handle.restore()

    def test_install_runtime_hooks_set_skel_cache_restore_and_fail_closed(self):
        from pathlib import Path
        from tools.doa2u_importer import fast_runtime

        def orig_machine():
            return "orig-machine"

        def orig_execute(cmd, log):
            return ("orig-execute", cmd, log)

        def orig_source_inspection(spec, out, logs):
            return "orig-inspection"

        def orig_build(spec, out, validation="full"):
            return "orig-build"

        def orig_afs_command():
            return ["DOA4CharacterEditor.exe"]

        def orig_subproc_run(*a, **kw):
            return subprocess.CompletedProcess(a[0], 0, stdout="passthrough")

        def orig_skel_main():
            return "orig-skel"

        def make_mods():
            return {
                "doa2u_native": types.SimpleNamespace(Machine=orig_machine),
                "tools.doa2u_resources.cli": types.SimpleNamespace(
                    ROOT=Path(self.tmp),
                    execute=orig_execute,
                    source_inspection=orig_source_inspection,
                    build=orig_build,
                ),
                "tools.editor_paths": types.SimpleNamespace(afs_command=orig_afs_command),
                "prepare_doa2u_conversion": types.SimpleNamespace(
                    Machine=orig_machine,
                    subprocess=types.SimpleNamespace(run=orig_subproc_run),
                ),
                "prepare_doa2u_arm_skeleton": types.SimpleNamespace(
                    Machine=orig_machine,
                    main=orig_skel_main,
                ),
            }

        # Atomic fail-closed on any missing required attribute
        for mod_name, attr in (
            ("doa2u_native", "Machine"),
            ("tools.doa2u_resources.cli", "execute"),
            ("tools.doa2u_resources.cli", "source_inspection"),
            ("tools.doa2u_resources.cli", "build"),
            ("tools.editor_paths", "afs_command"),
            ("prepare_doa2u_conversion", "subprocess"),
            ("prepare_doa2u_arm_skeleton", "main"),
        ):
            mods = make_mods()
            delattr(mods[mod_name], attr)
            with self.subTest(missing=(mod_name, attr)):
                with self.assertRaises(fast_runtime.FastHookError):
                    fast_runtime.install_runtime_hooks(modules=mods)
                if hasattr(mods["doa2u_native"], "Machine"):
                    self.assertIs(mods["doa2u_native"].Machine, orig_machine)
                if hasattr(mods["tools.doa2u_resources.cli"], "execute"):
                    self.assertIs(mods["tools.doa2u_resources.cli"].execute, orig_execute)
                if hasattr(mods["prepare_doa2u_conversion"], "subprocess"):
                    self.assertIs(mods["prepare_doa2u_conversion"].subprocess.run, orig_subproc_run)

        # Also fail closed if prepare_doa2u_conversion.subprocess.run is missing
        mods_bad_run = make_mods()
        delattr(mods_bad_run["prepare_doa2u_conversion"].subprocess, "run")
        with self.assertRaises(fast_runtime.FastHookError):
            fast_runtime.install_runtime_hooks(modules=mods_bad_run)
        self.assertIs(mods_bad_run["doa2u_native"].Machine, orig_machine)

        # Valid install: patches Machine (Ruling P3 on step modules too), AFS hooks, set_skel_cache, restore
        mods = make_mods()
        already_loaded_step = types.ModuleType("fit_doa2u_conversion")
        already_loaded_step.Machine = orig_machine
        with mock.patch.dict(sys.modules, {"fit_doa2u_conversion": already_loaded_step}):
            handle = fast_runtime.install_runtime_hooks(modules=mods)
            self.assertIsInstance(handle.machine_cache, fast_runtime.MachineCache)
            self.assertIsNone(handle.skel_cache)
            sc_dir = os.path.join(self.tmp, "sc")
            handle.set_skel_cache(sc_dir)
            self.assertIsInstance(handle.skel_cache, fast_runtime.SkeletonCache)
            self.assertEqual(os.path.normcase(str(handle.skel_cache.root)), os.path.normcase(sc_dir))
            handle.set_skel_cache(None)
            self.assertIsNone(handle.skel_cache)

            self.assertIsNot(mods["doa2u_native"].Machine, orig_machine)
            self.assertIs(mods["prepare_doa2u_conversion"].Machine, mods["doa2u_native"].Machine)
            self.assertIs(mods["prepare_doa2u_arm_skeleton"].Machine, mods["doa2u_native"].Machine)
            self.assertIs(already_loaded_step.Machine, mods["doa2u_native"].Machine)
            self.assertIsNot(mods["tools.doa2u_resources.cli"].execute, orig_execute)
            self.assertIsNot(mods["tools.doa2u_resources.cli"].source_inspection, orig_source_inspection)
            self.assertIsNot(mods["tools.doa2u_resources.cli"].build, orig_build)
            self.assertIsNot(mods["prepare_doa2u_conversion"].subprocess.run, orig_subproc_run)

            # AFS --extract interception vs non-AFS passthrough in subprocess.run & cli.execute
            afs_file = _put(os.path.join(self.tmp, "chrtwo.afs"), _build_afs_with_names([("aya00.tpr", b"TPR0"), ("aya00.cat", b"CAT0")], order=[1, 0]))
            ext_out = os.path.join(self.tmp, "ext_sub")
            cp = mods["prepare_doa2u_conversion"].subprocess.run(
                ["DOA4CharacterEditor.exe", "--extract", afs_file, ext_out, "0"], check=True
            )
            self.assertEqual(cp.returncode, 0)
            self.assertEqual(os.listdir(ext_out), ["0000_aya00.tpr"])

            probe_cp = mods["prepare_doa2u_conversion"].subprocess.run(["doa4_costume_probe.exe", "--skeleton-batch"], check=True)
            self.assertEqual(probe_cp.stdout, "passthrough")

            ext_cli_out = os.path.join(self.tmp, "ext_cli")
            cli_log = Path(self.tmp) / "logs" / "ext.log"
            mods["tools.doa2u_resources.cli"].execute(
                ["DOA4CharacterEditor.exe", "--extract", afs_file, ext_cli_out, "1"], cli_log
            )
            self.assertEqual(os.listdir(ext_cli_out), ["0001_aya00.cat"])
            self.assertTrue(cli_log.is_file())
            self.assertEqual(
                mods["tools.doa2u_resources.cli"].execute(["doa4_costume_probe.exe", "--palette-batch"], cli_log),
                ("orig-execute", ["doa4_costume_probe.exe", "--palette-batch"], cli_log),
            )

            handle.restore()
            self.assertIs(mods["doa2u_native"].Machine, orig_machine)
            self.assertIs(mods["prepare_doa2u_conversion"].Machine, orig_machine)
            self.assertIs(mods["prepare_doa2u_arm_skeleton"].Machine, orig_machine)
            self.assertIs(already_loaded_step.Machine, orig_machine)
            self.assertIs(mods["tools.doa2u_resources.cli"].execute, orig_execute)
            self.assertIs(mods["tools.doa2u_resources.cli"].source_inspection, orig_source_inspection)
            self.assertIs(mods["tools.doa2u_resources.cli"].build, orig_build)
            self.assertIs(mods["prepare_doa2u_conversion"].subprocess.run, orig_subproc_run)

    def test_build_hook_uses_skeleton_cache_miss_and_hit(self):
        import contextlib
        import io
        import json
        from pathlib import Path
        from tools.doa2u_importer import fast_runtime

        cal_path = Path(self.tmp) / "calibration.json"
        cal_path.write_text('{"source_poses": []}\n', encoding="utf-8")
        skel_cache_dir = Path(self.tmp) / "skel_cache"

        calls = []

        class StubCat:
            def __init__(self, data):
                self.data = data
                self.commands = [{"opcode": -1, "operand": 2, "payload": None}]

        class StubMachine:
            def __init__(self):
                self.raw = b""
                self.u = types.SimpleNamespace(
                    mem_read=lambda addr, size: b"\x00" * size,
                    mem_write=lambda addr, data: None,
                    reg_write=lambda reg, val: None,
                )

            def joint_frame_flags(self, character, cat):
                return 3

        def stub_save(path, value):
            p = Path(path)
            p.parent.mkdir(parents=True, exist_ok=True)
            p.write_text(json.dumps(value, indent=2) + "\n", encoding="utf-8")

        def stub_script(name, config, log, mode=None):
            calls.append(("script", Path(name).stem, mode, str(config)))
            cfg = json.loads(Path(config).read_text(encoding="utf-8"))
            out_dir = Path(self.tmp) / cfg["output"]
            out_dir.mkdir(parents=True, exist_ok=True)
            if Path(name).stem == "prepare_doa2u_arm_skeleton" and mode == "prepare":
                (out_dir / "manifest.json").write_text('{"source_poses": [99]}\n', encoding="utf-8")
            elif Path(name).stem == "prepare_doa2u_arm_skeleton" and mode == "analyze":
                (out_dir / "axis-mapping.json").write_text('[{"bone": 0}]\n', encoding="utf-8")

        def stub_execute(cmd, log):
            cmd_list = [str(x) for x in cmd]
            calls.append(("execute", cmd_list))
            Path(log).parent.mkdir(parents=True, exist_ok=True)
            if "--skeleton-batch" in cmd_list:
                skel_dir = Path(cmd_list[2])
                skel_dir.mkdir(parents=True, exist_ok=True)
                (skel_dir / "skeleton-native.bin").write_bytes(b"NATIVE-SKEL-BIN")
                Path(log).write_text("RESULT failures=0 mode=--skeleton-batch\n", encoding="utf-8")
            else:
                Path(log).write_text("RESULT failures=0\n", encoding="utf-8")

        def stub_build(spec, out, validation="full"):
            out = Path(out)
            logs = out / "logs"
            (out / "source").mkdir(parents=True, exist_ok=True)
            (out / "source" / f"{spec['source']['asset']}.cat").write_bytes(b"CAT-DATA")
            cli_mod.save(out / "game-version.json", {"key": "retail", "label": "DOA4 original"})
            cfg = out / "skeleton-settings.json"
            cli_mod.save(cfg, {
                "character": spec["source"]["character"],
                "source_cat": str(out / "source" / f"{spec['source']['asset']}.cat"),
                "calibration": str(cal_path),
                "target_twist_bytes": spec["target_twist_bytes"],
                "output": str(out / "skeleton"),
            })
            cli_mod.script("research/prepare_doa2u_arm_skeleton.py", cfg, logs / "skeleton-prepare.log", "prepare")
            cli_mod.execute(["doa4_costume_probe.exe", "game", out / "skeleton", out / "native-state/skeleton", "--skeleton-batch"], logs / "skeleton-native.log")
            cli_mod.script("research/prepare_doa2u_arm_skeleton.py", cfg, logs / "skeleton-analyze.log", "analyze")
            fit_cfg = out / "fit-settings.json"
            cli_mod.save(fit_cfg, {"output": str(out / "fit")})
            cli_mod.script("research/fit_doa2u_conversion.py", fit_cfg, logs / "fit-prepare.log", "prepare")

        cli_mod = types.SimpleNamespace(
            ROOT=Path(self.tmp),
            save=stub_save,
            script=stub_script,
            execute=stub_execute,
            source_inspection=lambda spec, out, logs: None,
            build=stub_build,
        )
        mods = {
            "doa2u_native": types.SimpleNamespace(Machine=StubMachine),
            "tools.doa2u_resources.cli": cli_mod,
            "tools.editor_paths": types.SimpleNamespace(afs_command=lambda: ["DOA4CharacterEditor.exe"]),
            "prepare_doa2u_conversion": types.SimpleNamespace(subprocess=types.SimpleNamespace(run=lambda *a, **kw: None)),
            "prepare_doa2u_arm_skeleton": types.SimpleNamespace(main=lambda: None),
        }
        fake_formats = types.ModuleType("tools.doa2u_resources.formats")
        fake_formats.Cat = StubCat

        handle = fast_runtime.install_runtime_hooks(skel_cache_dir, modules=mods)
        try:
            with mock.patch.dict(sys.modules, {"tools.doa2u_resources.formats": fake_formats}):
                # 1st build -> cache miss: runs prepare, --skeleton-batch, analyze, and populates cache
                out1 = Path(self.tmp) / "build1"
                cli_mod.build({"source": {"asset": "kas00", "character": 5}, "target_twist_bytes": [5, 4]}, out1)
                self.assertEqual(
                    [c[0:3] if c[0] == "script" else (c[0], "--skeleton-batch" in c[1]) for c in calls],
                    [
                        ("script", "prepare_doa2u_arm_skeleton", "prepare"),
                        ("execute", True),
                        ("script", "prepare_doa2u_arm_skeleton", "analyze"),
                        ("script", "fit_doa2u_conversion", "prepare"),
                    ],
                )

                # 2nd build (different asset, same character/mode/flags/twist) -> cache hit: skips skeleton trio!
                calls.clear()
                out2 = Path(self.tmp) / "build2"
                cli_mod.build({"source": {"asset": "kas02", "character": 5}, "target_twist_bytes": [5, 4]}, out2)
                self.assertEqual(
                    [c[0:3] if c[0] == "script" else (c[0], "--skeleton-batch" in c[1]) for c in calls],
                    [("script", "fit_doa2u_conversion", "prepare")],
                )
                self.assertTrue((out2 / "skeleton-settings.json").is_file())
                self.assertEqual((out2 / "skeleton" / "manifest.json").read_text(encoding="utf-8"), '{"source_poses": [99]}\n')
                self.assertEqual((out2 / "skeleton" / "skeleton-native.bin").read_bytes(), b"NATIVE-SKEL-BIN")
                self.assertEqual((out2 / "skeleton" / "axis-mapping.json").read_text(encoding="utf-8"), '[{"bone": 0}]\n')
                self.assertIn("RESULT failures=0", (out2 / "logs" / "skeleton-native.log").read_text(encoding="utf-8"))

                # Disable skeleton cache via set_skel_cache(None) -> runs trio again
                calls.clear()
                handle.set_skel_cache(None)
                out3 = Path(self.tmp) / "build3"
                cli_mod.build({"source": {"asset": "kas03", "character": 5}, "target_twist_bytes": [5, 4]}, out3)
                self.assertEqual(len(calls), 4)
        finally:
            handle.restore()


if __name__ == "__main__":
    unittest.main(verbosity=2)
