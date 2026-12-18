"""Tests for DOA2U importer speedup work (Task 1: BLAS thread pins & parallel reuse/library I/O).

Every fixture is synthetic (in-memory/temp-dir bytes only).

Run: py -3 -I tests/tools/test_doa2u_fast.py
"""
import ast
import concurrent.futures
import contextlib
from dataclasses import dataclass
import hashlib
import importlib
import importlib.util
import io
import json
import math
import os
import random
import shutil
import struct
import subprocess
import sys
import tempfile
import threading
import time
import types
import unittest
from pathlib import Path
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
        self.assertEqual(reuse.HASH_WORKERS, min(16, os.cpu_count() or 1))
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
        self.assertEqual(library.IO_WORKERS, min(16, os.cpu_count() or 1))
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

        with mock.patch.object(library, "IO_WORKERS", 4), \
                mock.patch.object(concurrent.futures, "ThreadPoolExecutor", side_effect=spy_pool):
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
                    # Also verify bytearray, unaligned 1D, and 2D memoryview inputs
                    mv = memoryview(b"\xaa" + raw + b"\xbb")[1:-1]
                    self.assertEqual(fast_textures.decode_dxt_blocks(mv, w, h, fmt), expected)
                    self.assertEqual(fast_textures.decode_dxt_blocks(bytearray(raw), w, h, fmt), expected)
                    if norm != 6:
                        mv2d = memoryview(raw).cast("B", shape=(bw * bh, bpp))
                        self.assertEqual(fast_textures.decode_dxt_blocks(mv2d, w, h, fmt), expected)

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
            # Descriptor-only placeholder patched in-place to 4097x4097 (>16M pixels) below without allocating 16M pixels
            dict(fmt=18, width=4, height=4, raw_blocks=make_block_fn(7)),
            dict(fmt=18, width=64, height=4, pitch=8, raw_blocks=make_block_fn(3)),     # pitch < bw
            dict(fmt=18, width=4, height=4, swizzle=(0, 1, 2, 6), raw_blocks=make_block_fn(4)),  # bad swizzle
            dict(fmt=18, width=4, height=4, desc_size=32, raw_blocks=make_block_fn(5)), # truncated desc
            dict(fmt=18, width=8, height=8, truncate_payload=2, raw_blocks=make_block_fn(6)),  # oob block
        ]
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

    @unittest.skipUnless(_HAS_NUMPY, "NumPy unavailable in host Python; verified under bundled Python")
    def test_neutral_fit_degenerate_duplicate_palette_matches_bit_exact(self):
        import numpy as np
        from tools.doa2u_importer import fast_fit

        train = [0, 1, 2, 3, 4, 5, 6]
        rng = np.random.default_rng(20261207)
        palette = np.zeros((9, 3, 4, 4), dtype=np.float64)
        palette[:, :, 3, 3] = 1.0
        for t in range(9):
            for k in (0, 2):
                q, _ = np.linalg.qr(rng.normal(size=(3, 3)))
                if np.linalg.det(q) < 0:
                    q[:, 0] *= -1.0
                palette[t, k, :3, :3] = q
                palette[t, k, :3, 3] = rng.normal(scale=0.5, size=3)
            if t in train:
                palette[t, 1] = palette[t, 0]
            else:
                q, _ = np.linalg.qr(rng.normal(size=(3, 3)))
                if np.linalg.det(q) < 0:
                    q[:, 0] *= -1.0
                palette[t, 1, :3, :3] = q
                palette[t, 1, :3, 3] = rng.normal(scale=0.5, size=3)

        nv = 80
        true_w = rng.dirichlet([1.0, 1.0, 1.0], size=nv)
        local_true = np.ones((nv, 4), dtype=np.float64)
        local_true[:, :3] = rng.normal(scale=0.8, size=(nv, 3))
        blend = np.einsum("vk,tkij->tvij", true_w, palette)
        source = np.einsum("tvij,vj->tvi", blend, local_true)[..., :3].copy()
        source[1:] += rng.normal(scale=0.01, size=source[1:].shape)

        w_ref, l_ref = _ref_neutral_fit(palette, source, train)
        w_fast, l_fast = fast_fit.neutral_fit(palette, source, train)
        self.assertEqual(w_fast.dtype, np.float64)
        self.assertEqual(l_fast.dtype, np.float64)
        self.assertTrue(np.array_equal(w_fast, w_ref))
        self.assertTrue(np.array_equal(l_fast, l_ref))

    @unittest.skipUnless(_HAS_NUMPY, "NumPy unavailable in host Python; verified under bundled Python")
    def test_neutral_fit_nan_cost_and_single_grid_point_match_reference(self):
        import numpy as np
        from tools.doa2u_importer import fast_fit

        train = [0, 1, 2, 3, 4, 5, 6]
        palette, source = _make_synthetic_fit_case(20261208, nposes=9, nweights=3, nv=12, noise=0.01)
        # NaN on vertex 3 must not win argmin or emit inf-inf RuntimeWarnings under -W error.
        source[:, 3, :] = np.nan
        w_ref, l_ref = _ref_neutral_fit(palette, source, train)
        w_fast, l_fast = fast_fit.neutral_fit(palette, source, train)
        self.assertTrue(np.array_equal(w_fast, w_ref))
        self.assertTrue(np.array_equal(l_fast, l_ref, equal_nan=True))

        # Single valid grid point (G_v == 1): only [0.0, 0.0, 1.0] has |det(n0)| > 1e-5.
        pal_single = palette.copy()
        pal_single[0, 0, :3, :3] = 0.0
        pal_single[0, 1, :3, :3] = 0.0
        diag_scale = (1.2e-5) ** (1.0 / 3.0)
        pal_single[0, 2, :3, :3] = np.diag([diag_scale, diag_scale, diag_scale])
        _, src_single = _make_synthetic_fit_case(20261209, nposes=9, nweights=3, nv=10, noise=0.01)
        w_ref_s, l_ref_s = _ref_neutral_fit(pal_single, src_single, train)
        w_fast_s, l_fast_s = fast_fit.neutral_fit(pal_single, src_single, train)
        self.assertTrue(np.array_equal(w_fast_s, w_ref_s))
        self.assertTrue(np.array_equal(l_fast_s, l_ref_s))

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


def _write_synthetic_serve_worker(path):
    """Write a minimal --serve JSON-lines worker script for WorkerPool tests."""
    code = '''import json, os, subprocess, sys, time
for raw in sys.stdin:
    line = raw.strip()
    if not line:
        continue
    req = json.loads(line)
    mode = req.get("mode", "ok")
    if mode == "pid":
        rec_dir = req.get("pid_dir")
        if rec_dir:
            os.makedirs(rec_dir, exist_ok=True)
            with open(os.path.join(rec_dir, f"{req.get('id')}.txt"), "w", encoding="utf-8") as f:
                f.write(str(os.getpid()))
        sys.stdout.write(json.dumps({"exit_code": 0, "error": None}) + "\\n")
        sys.stdout.flush()
    elif mode == "sleep":
        beat = req["heartbeat"]
        child_code = (
            "import time\\n"
            f"p = {beat!r}\\n"
            "while True:\\n"
            "    with open(p, 'a', encoding='utf-8') as f:\\n"
            "        f.write('tick\\\\n')\\n"
            "    time.sleep(0.05)\\n"
        )
        subprocess.Popen([sys.executable, "-B", "-c", child_code])
        pid_file = req.get("pid_file")
        if pid_file:
            with open(pid_file, "w", encoding="utf-8") as f:
                f.write(str(os.getpid()))
        time.sleep(30.0)
        sys.stdout.write(json.dumps({"exit_code": 0, "error": None}) + "\\n")
        sys.stdout.flush()
    elif mode == "crash":
        sys.exit(7)
    elif mode == "bad_json":
        sys.stdout.write("{not-valid-json\\n")
        sys.stdout.flush()
    elif mode == "silent_exit0":
        sys.exit(0)
    else:
        sys.stdout.write(json.dumps({"exit_code": 0, "error": None}) + "\\n")
        sys.stdout.flush()
'''
    _put(path, code.encode("utf-8"))
    return path


def _write_synthetic_batch_serve_worker(path):
    """Write a synthetic batch_worker --serve script for convert_routes pool tests."""
    code = '''import json, os, sys, time
from pathlib import Path

for raw in sys.stdin:
    line = raw.strip()
    if not line:
        continue
    req = json.loads(line)
    if req.get("solid") and req.get("route") == "pivot":
        sys.stdout.write(json.dumps({"exit_code": 3, "error": "solid: refused: base pivot"}) + "\\n")
        sys.stdout.flush()
        continue
    spec = json.loads(Path(req["recipe_path"]).read_text(encoding="utf-8"))
    asset = spec["source"]["asset"]
    target = spec["target"]["asset"]
    build = Path(req["build_dir"])
    runtime = build / "runtime"
    runtime.mkdir(parents=True, exist_ok=True)
    (runtime / "package.json").write_text(json.dumps({"upper_arm_frame": "whole_arm"}), encoding="utf-8")
    tag = f"{asset}:{req['route']}:{os.getpid()}".encode("utf-8")
    (runtime / f"{target}.tpr").write_bytes(b"TPR-" + tag)
    (runtime / f"{target}.cat").write_bytes(b"CAT-" + tag)
    (runtime / "doa2u-surface.bin").write_bytes(b"SRF-" + tag)
    log_path = Path(req["log_path"])
    log_path.parent.mkdir(parents=True, exist_ok=True)
    log_path.write_text(f"ok {asset}\\n", encoding="utf-8")
    rec_dir = os.environ.get("FAKE_BATCH_RECORD")
    if rec_dir:
        os.makedirs(rec_dir, exist_ok=True)
        rec = {
            "asset": asset,
            "character": spec["source"]["character"],
            "route": req["route"],
            "pid": os.getpid(),
            "skel_cache": req.get("skel_cache"),
            "alternate": req.get("alternate"),
            "solid": req.get("solid"),
        }
        lock_dir = os.path.join(rec_dir, ".lock")
        for _ in range(2500):
            try:
                os.mkdir(lock_dir)
                break
            except (FileExistsError, PermissionError):
                time.sleep(0.002)
        else:
            raise TimeoutError("timed out waiting for events.jsonl lock")
        try:
            with open(os.path.join(rec_dir, "events.jsonl"), "a", encoding="utf-8") as f:
                f.write(json.dumps(rec) + "\\n")
        finally:
            os.rmdir(lock_dir)
    sys.stdout.write(json.dumps({"exit_code": 0, "error": None}) + "\\n")
    sys.stdout.flush()
'''
    _put(path, code.encode("utf-8"))
    return path


class WorkerPoolAndBatchTests(unittest.TestCase):
    def setUp(self):
        self.tmp = tempfile.mkdtemp(prefix="t_d2u_fast_pool_")
        self.addCleanup(shutil.rmtree, self.tmp, True)

    def test_stdlib_only_imports_batch_and_pool(self):
        for rel in ("batch_worker.py", "worker_pool.py"):
            path = os.path.join(ROOT, "tools", "doa2u_importer", rel)
            self.assertTrue(os.path.isfile(path), f"missing {path}")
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
                    self.assertIn(mod, sys.stdlib_module_names, f"{rel} imports non-stdlib module {mod!r}")

    def test_worker_pool_reuses_processes_across_jobs(self):
        from tools.doa2u_importer.worker_pool import WorkerPool

        script = _write_synthetic_serve_worker(os.path.join(self.tmp, "serve.py"))
        pid_dir = os.path.join(self.tmp, "pids")
        os.makedirs(pid_dir, exist_ok=True)
        cmd = [sys.executable, "-B", script]
        with WorkerPool(cmd, cwd=self.tmp, env=dict(os.environ), max_workers=2) as pool:
            with concurrent.futures.ThreadPoolExecutor(max_workers=2) as ex:
                results = list(
                    ex.map(
                        lambda i: pool.run({"mode": "pid", "id": i, "pid_dir": pid_dir}, timeout=10.0),
                        range(10),
                    )
                )
        self.assertEqual(results, [(0, None)] * 10)
        files = sorted(os.listdir(pid_dir))
        self.assertEqual(len(files), 10)
        pids = {int(Path(pid_dir, fn).read_text(encoding="utf-8")) for fn in files}
        self.assertGreaterEqual(len(pids), 1)
        self.assertLessEqual(len(pids), 2)

    def test_worker_pool_timeout_kills_tree_and_respawns(self):
        from tools.doa2u_importer.worker_pool import WorkerPool

        script = _write_synthetic_serve_worker(os.path.join(self.tmp, "serve.py"))
        heartbeat = os.path.join(self.tmp, "heartbeat.txt")
        sleep_pid = os.path.join(self.tmp, "sleep_pid.txt")
        pid_dir = os.path.join(self.tmp, "pids")
        cmd = [sys.executable, "-B", script]
        with WorkerPool(cmd, cwd=self.tmp, env=dict(os.environ), max_workers=1) as pool:
            rc, err = pool.run({"mode": "sleep", "heartbeat": heartbeat, "pid_file": sleep_pid}, timeout=0.8)
            self.assertIsNone(rc)
            self.assertEqual(err, "timeout after 0.8 s")
            # Confirm grandchild process tree is dead (heartbeat stops updating).
            self.assertTrue(os.path.isfile(heartbeat))
            first = Path(heartbeat).read_text(encoding="utf-8")
            time.sleep(0.4)
            self.assertEqual(Path(heartbeat).read_text(encoding="utf-8"), first)

            # Follow-up job on the same pool succeeds on a fresh worker PID.
            rc2, err2 = pool.run({"mode": "pid", "id": 1, "pid_dir": pid_dir}, timeout=10.0)
            self.assertEqual((rc2, err2), (0, None))
            timed_out_pid = int(Path(sleep_pid).read_text(encoding="utf-8"))
            fresh_pid = int(Path(pid_dir, "1.txt").read_text(encoding="utf-8"))
            self.assertNotEqual(fresh_pid, timed_out_pid)

    def test_worker_pool_crash_recovers_on_next_job(self):
        from tools.doa2u_importer.worker_pool import WorkerPool

        script = _write_synthetic_serve_worker(os.path.join(self.tmp, "serve.py"))
        pid_dir = os.path.join(self.tmp, "pids")
        cmd = [sys.executable, "-B", script]
        with WorkerPool(cmd, cwd=self.tmp, env=dict(os.environ), max_workers=1) as pool:
            rc1, err1 = pool.run({"mode": "crash"}, timeout=10.0)
            self.assertEqual(rc1, 7)
            self.assertIsNotNone(err1)
            rc2, err2 = pool.run({"mode": "pid", "id": 1, "pid_dir": pid_dir}, timeout=10.0)
            self.assertEqual((rc2, err2), (0, None))

            # Malformed JSON and silent exit-0 mid-request must also fail & recover.
            rc3, err3 = pool.run({"mode": "bad_json"}, timeout=10.0)
            self.assertIsNotNone(err3)
            rc4, err4 = pool.run({"mode": "pid", "id": 2, "pid_dir": pid_dir}, timeout=10.0)
            self.assertEqual((rc4, err4), (0, None))

            rc5, err5 = pool.run({"mode": "silent_exit0"}, timeout=10.0)
            self.assertIsNotNone(err5)
            rc6, err6 = pool.run({"mode": "pid", "id": 3, "pid_dir": pid_dir}, timeout=10.0)
            self.assertEqual((rc6, err6), (0, None))

    def test_worker_pool_non_serializable_request_does_not_leak_slot(self):
        from tools.doa2u_importer.worker_pool import WorkerPool

        script = _write_synthetic_serve_worker(os.path.join(self.tmp, "serve.py"))
        pid_dir = os.path.join(self.tmp, "pids")
        cmd = [sys.executable, "-B", script]
        with WorkerPool(cmd, cwd=self.tmp, env=dict(os.environ), max_workers=1) as pool:
            with self.assertRaises(TypeError):
                pool.run({"bad": object()}, timeout=5.0)
            self.assertEqual(pool._slots, set())
            self.assertTrue(pool._idle.empty())
            self.assertEqual(pool._sem._value, 1)

            rc1, err1 = pool.run({"mode": "pid", "id": 1, "pid_dir": pid_dir}, timeout=10.0)
            self.assertEqual((rc1, err1), (0, None))
            pid1 = int(Path(pid_dir, "1.txt").read_text(encoding="utf-8"))

            # Also verify with a warm idle slot already in the pool: slot & semaphore permit stay intact.
            with self.assertRaises(TypeError):
                pool.run({"bad": {1, 2}}, timeout=5.0)
            self.assertEqual(len(pool._slots), 1)
            self.assertFalse(pool._idle.empty())
            self.assertEqual(pool._sem._value, 1)

            rc2, err2 = pool.run({"mode": "pid", "id": 2, "pid_dir": pid_dir}, timeout=10.0)
            self.assertEqual((rc2, err2), (0, None))
            pid2 = int(Path(pid_dir, "2.txt").read_text(encoding="utf-8"))
            self.assertEqual(pid2, pid1)

    def test_worker_pool_stdin_value_error_discards_slot_without_leaking(self):
        from tools.doa2u_importer.worker_pool import WorkerPool

        script = _write_synthetic_serve_worker(os.path.join(self.tmp, "serve.py"))
        pid_dir = os.path.join(self.tmp, "pids")
        cmd = [sys.executable, "-B", script]
        with WorkerPool(cmd, cwd=self.tmp, env=dict(os.environ), max_workers=1) as pool:
            rc0, err0 = pool.run({"mode": "pid", "id": 0, "pid_dir": pid_dir}, timeout=10.0)
            self.assertEqual((rc0, err0), (0, None))
            pid0 = int(Path(pid_dir, "0.txt").read_text(encoding="utf-8"))

            slot = pool._idle.queue[-1]
            real_stdin = slot.proc.stdin

            class _ClosingStdin:
                def write(self, data):
                    real_stdin.close()
                    raise ValueError("write to closed file")

                def flush(self):
                    pass

                def close(self):
                    real_stdin.close()

            slot.proc.stdin = _ClosingStdin()
            rc, reason = pool.run({"mode": "pid", "id": 1, "pid_dir": pid_dir}, timeout=10.0)
            self.assertEqual(rc, 0)
            self.assertIsNotNone(reason)
            self.assertIn("worker pipe closed", reason)
            self.assertIn("write to closed file", reason)
            self.assertNotIn(slot, pool._slots)
            self.assertTrue(pool._idle.empty())
            self.assertEqual(pool._sem._value, 1)

            rc2, err2 = pool.run({"mode": "pid", "id": 2, "pid_dir": pid_dir}, timeout=10.0)
            self.assertEqual((rc2, err2), (0, None))
            pid2 = int(Path(pid_dir, "2.txt").read_text(encoding="utf-8"))
            self.assertNotEqual(pid2, pid0)

    def test_pooled_worker_crash_preserves_stderr_and_log_tail(self):
        from tools.doa2u_importer.worker_pool import WorkerPool

        imp_tests = _load("test_doa2u_importer")
        crash_script = os.path.join(self.tmp, "crash_serve.py")
        _put(crash_script, (
            "import json, pathlib, sys\n"
            "for raw in sys.stdin:\n"
            "    line = raw.strip()\n"
            "    if not line:\n"
            "        continue\n"
            "    req = json.loads(line)\n"
            "    log_p = pathlib.Path(req['log_path'])\n"
            "    log_p.parent.mkdir(parents=True, exist_ok=True)\n"
            "    log_p.write_text('import step 1 ok\\nimport step 2 failed\\n', encoding='utf-8')\n"
            "    sys.stderr.write('native crash stderr detail\\n')\n"
            "    sys.stderr.flush()\n"
            "    sys.exit(9)\n"
        ).encode("utf-8"))

        cache_dir = os.path.join(self.tmp, "cache")
        os.makedirs(cache_dir, exist_ok=True)
        cmd = [sys.executable, "-B", crash_script]
        with WorkerPool(cmd, cwd=self.tmp, env=dict(os.environ), max_workers=1) as pool:
            job = {
                "cache": cache_dir,
                "spec": imp_tests.recipe("kas04", 5, "kas01"),
                "pool": pool,
                "route": "editor",
                "timeout": 10.0,
                "target": "kas01",
            }
            folder = os.path.join(cache_dir, "kas04-1-crash")
            run = convert._run_attempt(job, folder)

        self.assertEqual(run["exit_code"], 9)
        self.assertIsNotNone(run["reason"])
        self.assertTrue(run["reason"].startswith("worker exit code 9 ("), run["reason"])
        self.assertIn("native crash stderr detail", run["reason"])
        self.assertIn("import step 1 ok", run["reason"])
        self.assertIn("import step 2 failed", run["reason"])
        self.assertIn("(step logs:", run["reason"])

        # Also verify err-already-in-log (legacy format), missing log + empty err, and missing log + err.
        class _StubPool:
            def __init__(self, rc, err, write_log=None):
                self.rc = rc
                self.err = err
                self.write_log = write_log

            def run(self, req, timeout):
                if self.write_log is not None:
                    Path(req["log_path"]).write_text(self.write_log, encoding="utf-8")
                return self.rc, self.err

        job_base = {
            "cache": cache_dir,
            "spec": imp_tests.recipe("kas04", 5, "kas01"),
            "route": "editor",
            "timeout": 10.0,
            "target": "kas01",
        }
        with mock.patch.object(convert, "_log_tail", wraps=convert._log_tail) as spy_tail:
            f_dup = os.path.join(cache_dir, "kas04-2-dup")
            r_dup = convert._run_attempt(dict(job_base, pool=_StubPool(3, "solid: refused: x", "solid: refused: x\n")), f_dup)
            self.assertEqual(spy_tail.call_count, 1)
            self.assertTrue(r_dup["reason"].startswith("worker exit code 3; last lines of "), r_dup["reason"])

            spy_tail.reset_mock()
            f_miss = os.path.join(cache_dir, "kas04-3-miss")
            r_miss = convert._run_attempt(dict(job_base, pool=_StubPool(5, None, None)), f_miss)
            self.assertEqual(spy_tail.call_count, 0)
            self.assertEqual(
                r_miss["reason"],
                "worker exit code 5; %s missing (step logs: %s)"
                % (os.path.join(f_miss, "import.log"), os.path.join(f_miss, "build", "logs")),
            )

            f_err_only = os.path.join(cache_dir, "kas04-4-erronly")
            r_err_only = convert._run_attempt(dict(job_base, pool=_StubPool(5, "stderr only", None)), f_err_only)
            self.assertEqual(spy_tail.call_count, 0)
            self.assertEqual(r_err_only["reason"], "worker exit code 5 (stderr only)")

    def test_batch_worker_route_isolation_across_jobs(self):
        from tools.doa2u_importer import alt_worker, batch_worker, pivot_worker, solid_worker

        body_writer_source = '''import json, sys
from pathlib import Path

TRACE_LIST = []

class _Arr:
    def __init__(self):
        self.shifted = False
    def __getitem__(self, key):
        return self
    def __setitem__(self, key, value):
        self.shifted = True
    def __iadd__(self, other):
        self.shifted = True
        return self

def main():
    verts = _Arr()
    delta = 1
    verts[:, :3] += delta
    route = 0
    opacity = 0.5
    blend = route in (1, 3, 4) or opacity < 1
    from doa2u_chain_writer import costume_physics
    from doa2u_layout import layout
    class _Cat:
        directory = [{"tag": 1, "offset": 0}]
        data = bytes([0xFE, 0xFF, 0x02, 0x00])
    cat = _Cat()
    plan = layout(None, cat, True)
    block, rows = costume_physics(cat, {1: 1, 2: 2})
    TRACE_LIST.append({
        "eye_shift_ran": verts.shifted,
        "solid_rule_applied": not blend,
        "dynamic": list(plan["dynamic"]),
        "alt_block": block,
    })
'''
        job_traces = []
        layout_calls = []
        physics_calls = []

        def orig_costume_physics(cat, ids, *a, **kw):
            physics_calls.append(dict(ids))
            return b"ORIG-BLOCK", [{"kind": 99, "source_offset": 0, "record_offset": 0}]

        def orig_layout(source, cat, full_physics=True):
            layout_calls.append(full_physics)
            return {"ids": {1: 1, 2: 2}, "dynamic": [1]}

        stub_cw = types.ModuleType("doa2u_chain_writer")
        stub_cw.costume_physics = orig_costume_physics
        stub_cw.bindings = lambda cat, chain: [(0, 0, 0, 0, 0), (0, 0, 0, 0, 0)]
        stub_cw.Chain = types.SimpleNamespace(read=lambda cat, off: types.SimpleNamespace(mode=1))
        stub_cw.mapped_destinations = lambda cat, chain, binding: ([], [], None)
        stub_cw.append = lambda b, raw: len(b)
        stub_cw.put = lambda b, off, val: None

        stub_layout = types.ModuleType("doa2u_layout")
        stub_layout.layout = orig_layout

        alt_engine = types.SimpleNamespace(
            chain_writer=stub_cw,
            layout=stub_layout,
            bindings=stub_cw.bindings,
            Chain=stub_cw.Chain,
            mapped_destinations=stub_cw.mapped_destinations,
            append=stub_cw.append,
            put=stub_cw.put,
            normal_program=lambda *a: 0,
            eye3=None,
        )
        # Ensure alternate_targets skips tag 1 rows cleanly (no alternate binding) while add_alternates skips kind != 1.
        variants = batch_worker.build_body_writer_variants(
            body_writer_source,
            "doa2u_body_writer.py",
            pivot_mod=pivot_worker,
            solid_mod=solid_worker,
        )
        for v in variants.values():
            v.TRACE_LIST = job_traces

        clear_calls = []
        skel_calls = []
        step_calls = []

        class SpyTexCache:
            def clear(self):
                clear_calls.append(True)

        class SpyRuntimeHandle:
            def set_skel_cache(self, path):
                skel_calls.append(path)

        def stub_recipe(path):
            return json.loads(Path(path).read_text(encoding="utf-8"))

        def stub_save(path, val):
            Path(path).parent.mkdir(parents=True, exist_ok=True)
            Path(path).write_text(json.dumps(val), encoding="utf-8")

        def stub_build(spec, out, validation="basic"):
            os.environ["DOA2U_SOURCE_XBE"] = spec["source_executable"]
            logs = Path(out) / "logs"
            cfg = Path(out) / "body-settings.json"
            stub_save(cfg, {"asset": spec["source"]["asset"]})
            cli.script("research/prepare_doa2u_conversion.py", cfg, logs / "prepare.log")
            cli.script("research/doa2u_body_writer.py", cfg, logs / "doa2u_body_writer.log")

        cli = types.SimpleNamespace(
            recipe=stub_recipe,
            save=stub_save,
            build=stub_build,
            script=lambda *a, **kw: None,
        )

        stub_prep = types.SimpleNamespace(main=lambda: step_calls.append(list(sys.argv)))
        compiled = []

        def stub_compile(out, spec):
            compiled.append((str(out), spec["source"]["asset"]))

        with mock.patch.dict(
            sys.modules,
            {"doa2u_chain_writer": stub_cw, "doa2u_layout": stub_layout},
        ):
            runner = batch_worker.BatchRunner(
                cli=cli,
                compile_package=stub_compile,
                variants=variants,
                alt_engine=alt_engine,
                alt_mod=alt_worker,
                pivot_mod=pivot_worker,
                solid_mod=solid_worker,
                tex_cache=SpyTexCache(),
                runtime_handle=SpyRuntimeHandle(),
                step_modules={"prepare_doa2u_conversion": stub_prep},
            )
            seq = [
                ("pivot", False, False),
                ("editor", True, True),
                ("editor", False, False),
                ("pivot", True, False),
                ("pivot", False, True),
            ]
            prev_xbe = os.environ.get("DOA2U_SOURCE_XBE")
            os.environ["DOA2U_SOURCE_XBE"] = "BEFORE_BATCH"
            try:
                results = []
                logs = []
                for idx, (route, alt, solid) in enumerate(seq):
                    job_dir = Path(self.tmp) / f"job_{idx}"
                    job_dir.mkdir()
                    rec_path = job_dir / "recipe.json"
                    rec_path.write_text(
                        json.dumps({
                            "source": {"asset": f"a{idx}", "character": 5},
                            "target": {"asset": "kas00", "character": 5},
                            "source_executable": f"XBE_{idx}",
                        }),
                        encoding="utf-8",
                    )
                    build_dir = job_dir / "build"
                    log_path = job_dir / "import.log"
                    resp = runner.run_job({
                        "recipe_path": str(rec_path),
                        "build_dir": str(build_dir),
                        "log_path": str(log_path),
                        "route": route,
                        "alternate": alt,
                        "solid": solid,
                        "skel_cache": f"SKEL_{idx}",
                    })
                    results.append(resp)
                    bw_log = build_dir / "logs" / "doa2u_body_writer.log"
                    logs.append(bw_log.read_text(encoding="utf-8") if bw_log.is_file() else "")
                    # Cross-job isolation: env var, sys.modules, and wrapped engine hooks MUST be restored!
                    self.assertEqual(os.environ.get("DOA2U_SOURCE_XBE"), "BEFORE_BATCH")
                    self.assertNotIn("doa2u_body_writer", sys.modules)
                    self.assertIs(stub_cw.costume_physics, orig_costume_physics)
                    self.assertIs(stub_layout.layout, orig_layout)
            finally:
                if prev_xbe is None:
                    os.environ.pop("DOA2U_SOURCE_XBE", None)
                else:
                    os.environ["DOA2U_SOURCE_XBE"] = prev_xbe

        self.assertEqual(results[:4], [{"exit_code": 0, "error": None}] * 4)
        self.assertEqual(results[4]["exit_code"], 3)
        self.assertIn("solid: refused: base pivot", results[4]["error"])

        # Traces for jobs 1-4:
        # Job 0 (pivot): eye shift removed, no solid, no alt
        self.assertFalse(job_traces[0]["eye_shift_ran"])
        self.assertFalse(job_traces[0]["solid_rule_applied"])
        self.assertEqual(job_traces[0]["dynamic"], [1])
        self.assertNotIn("alternate: writer installed", logs[0])
        self.assertIn("pivot: shift removed in doa2u_body_writer", logs[0])
        # Job 1 (editor+alt+solid): eye shift kept, alt installed, solid rule installed
        self.assertTrue(job_traces[1]["eye_shift_ran"])
        self.assertTrue(job_traces[1]["solid_rule_applied"])
        self.assertEqual(job_traces[1]["dynamic"], [1, 2])
        self.assertIn("solid: rule installed in doa2u_body_writer", logs[1])
        self.assertIn("alternate: writer installed", logs[1])
        # Job 2 (editor): eye shift kept, NO alt, NO solid (zero leakage!)
        self.assertTrue(job_traces[2]["eye_shift_ran"])
        self.assertFalse(job_traces[2]["solid_rule_applied"])
        self.assertEqual(job_traces[2]["dynamic"], [1])
        self.assertNotIn("solid:", logs[2])
        self.assertNotIn("alternate:", logs[2])
        self.assertNotIn("pivot:", logs[2])
        # Job 3 (pivot+alt): eye shift removed, alt installed, NO solid
        self.assertFalse(job_traces[3]["eye_shift_ran"])
        self.assertFalse(job_traces[3]["solid_rule_applied"])
        self.assertEqual(job_traces[3]["dynamic"], [1, 2])
        self.assertIn("alternate: writer installed", logs[3])
        self.assertIn("pivot: shift removed in doa2u_body_writer", logs[3])
        self.assertNotIn("solid:", logs[3])

        self.assertEqual(len(clear_calls), 4)
        self.assertEqual(skel_calls, ["SKEL_0", "SKEL_1", "SKEL_2", "SKEL_3"])
        self.assertEqual([c[1] for c in compiled], ["a0", "a1", "a2", "a3"])

        # Step error + serve() protocol check: step raises -> traceback to step log, tail to job log, runner recovers.
        def failing_step():
            print("step diagnostic line")
            raise RuntimeError("boom in step")

        stub_prep_fail = types.SimpleNamespace(main=failing_step)
        with mock.patch.dict(
            sys.modules,
            {"doa2u_chain_writer": stub_cw, "doa2u_layout": stub_layout},
        ):
            runner2 = batch_worker.BatchRunner(
                cli=cli,
                compile_package=stub_compile,
                variants=variants,
                alt_engine=alt_engine,
                alt_mod=alt_worker,
                pivot_mod=pivot_worker,
                solid_mod=solid_worker,
                tex_cache=SpyTexCache(),
                runtime_handle=SpyRuntimeHandle(),
                step_modules={"prepare_doa2u_conversion": stub_prep_fail},
            )
            fail_dir = Path(self.tmp) / "job_fail"
            fail_dir.mkdir()
            (fail_dir / "recipe.json").write_text(
                json.dumps({
                    "source": {"asset": "afail", "character": 5},
                    "target": {"asset": "kas00", "character": 5},
                    "source_executable": "XBE_FAIL",
                }),
                encoding="utf-8",
            )
            in_buf = io.StringIO(
                "{bad json\n"
                + json.dumps({
                    "recipe_path": str(fail_dir / "recipe.json"),
                    "build_dir": str(fail_dir / "build"),
                    "log_path": str(fail_dir / "import.log"),
                    "route": "editor",
                    "alternate": False,
                    "solid": False,
                    "skel_cache": None,
                }) + "\n"
            )
            out_buf = io.StringIO()
            self.assertEqual(batch_worker.serve(runner2, in_buf, out_buf), 0)
            resps = [json.loads(ln) for ln in out_buf.getvalue().splitlines()]
            self.assertEqual(len(resps), 2)
            self.assertEqual(resps[0]["exit_code"], 1)
            self.assertIn("invalid request JSON", resps[0]["error"])
            self.assertEqual(resps[1]["exit_code"], 1)
            self.assertIn("Step failed", resps[1]["error"])
            self.assertIn("boom in step", (fail_dir / "build" / "logs" / "prepare.log").read_text(encoding="utf-8"))
            self.assertIn("step diagnostic line", (fail_dir / "import.log").read_text(encoding="utf-8"))

    def test_convert_routes_shared_pool_reports_and_sweep_cleans_skel_cache(self):
        from tools.doa2u_importer import importer, reuse, split
        from tools.doa2u_importer.worker_pool import WorkerPool

        imp_tests = _load("test_doa2u_importer")
        ir_tests = _load("test_doa2u_import_run")

        # Build synthetic engine/game/doa2u/ud layout
        ud = os.path.join(self.tmp, "ud")
        os.makedirs(ud)
        engine = os.path.join(self.tmp, "engine")
        _put(os.path.join(engine, "DOA4CharacterEditor.exe"), b"exe")
        _put(os.path.join(engine, "_internal", "python", "python.exe"), b"py")
        _put(os.path.join(engine, "_internal", "worker.py"), b"w")
        _put(os.path.join(engine, "_internal", "package.json"), b'{"format":1}')
        _put(os.path.join(engine, "_internal", "engine.zip"), b"zip")
        _put(os.path.join(engine, "_internal", "data", "expected_outputs.json"), b'{"format":2,"outputs":{}}')
        game = os.path.join(self.tmp, "game")
        xex_bytes = b"synthetic default.xex"
        _put(os.path.join(game, "default.xex"), xex_bytes)
        _put(os.path.join(game, "chrtwo.afs"), b"afs")
        _put(os.path.join(game, "chrone.afs"), b"afs")
        _put(os.path.join(game, "chrthree.afs"), b"afs")
        pins = {imp_tests.sha256(xex_bytes): dict(key="retail", label="DOA4 original", templates_verified=False)}
        doa2u = os.path.join(self.tmp, "doa2u")
        for name in ("datadvd.afs", "datahdd.afs", "datahdd2.afs"):
            _put(os.path.join(doa2u, "DOA2", name), b"afs")
        xbe = _put(os.path.join(self.tmp, "xbe", "DOA2.xbe"), b"restored xbe")

        batch_script = _write_synthetic_batch_serve_worker(os.path.join(self.tmp, "fake_batch.py"))
        rec_dir = os.path.join(self.tmp, "records")
        env = dict(os.environ, FAKE_BATCH_RECORD=rec_dir)

        editor_recs = [
            imp_tests.recipe("tin01", 1, "tin00"),
            imp_tests.recipe("kas04", 5, "kas01"),
            imp_tests.recipe("leo01", 8, "leo00"),
            imp_tests.recipe("kas05", 5, "kas01"),
        ]
        pivot_recs = [
            imp_tests.recipe("jan01", 2, "jan00"),
            imp_tests.recipe("leo01", 8, "leo00"),
            imp_tests.recipe("leo03", 8, "leo00"),
        ]
        cache_root = os.path.join(ud, "costumes_work", "doa2u-cache")
        progress_seen = []
        pool_spawns = []
        real_pool = WorkerPool

        def spy_pool(command, **kw):
            pool_spawns.append((list(command), kw))
            return real_pool(command, **kw)

        with mock.patch.object(convert, "default_batch_command", lambda py: [sys.executable, "-B", batch_script]), \
                mock.patch.object(convert, "WorkerPool", spy_pool):
            reports = convert.convert_routes(
                {"editor": editor_recs, "pivot": pivot_recs},
                engine_dir=engine,
                cache_root=cache_root,
                game_dir=game,
                doa2u_dir=doa2u,
                source_executable=xbe,
                expected=None,
                max_parallel=2,
                slot_cap=2,
                env=env,
                doa4_pins=pins,
                progress=progress_seen.append,
                alternate_assets=frozenset({"kas04"}),
                solid_assets=frozenset({"tin01"}),
            )

        # Exactly one shared WorkerPool created for both routes
        self.assertEqual(len(pool_spawns), 1)
        self.assertEqual(sorted(reports), ["editor", "pivot"])
        self.assertEqual([e["asset"] for e in reports["editor"]["recipes"]], ["tin01", "kas04", "leo01", "kas05"])
        self.assertEqual([e["asset"] for e in reports["pivot"]["recipes"]], ["jan01", "leo01", "leo03"])
        self.assertEqual([e["route"] for e in reports["editor"]["recipes"]], ["editor"] * 4)
        self.assertEqual([e["route"] for e in reports["pivot"]["recipes"]], ["pivot"] * 3)
        self.assertEqual(len(progress_seen), 7)

        for route in ("editor", "pivot"):
            rep_path = os.path.join(cache_root, route, "conversion-report.json")
            self.assertTrue(os.path.isfile(rep_path))
            with open(rep_path, encoding="utf-8") as f:
                saved = json.load(f)
            self.assertEqual(saved["format"], 1)
            self.assertEqual(saved["cache"], os.path.join(cache_root, route))
            self.assertEqual(saved["totals"]["ok"], len(saved["recipes"]))

        events = [json.loads(ln) for ln in Path(rec_dir, "events.jsonl").read_text(encoding="utf-8").splitlines()]
        self.assertEqual(len(events), 7)
        expected_skel = os.path.join(cache_root, "_skeleton_cache")
        self.assertTrue(all(ev["skel_cache"] == expected_skel for ev in events))
        self.assertLessEqual(len({ev["pid"] for ev in events}), 2)

        # Verify solid-on-pivot refusal happens upfront before spawning any pool
        pool_spawns.clear()
        with mock.patch.object(convert, "default_batch_command", lambda py: [sys.executable, "-B", batch_script]), \
                mock.patch.object(convert, "WorkerPool", spy_pool):
            with self.assertRaises(ImportRefused):
                convert.convert_routes(
                    {"editor": editor_recs, "pivot": pivot_recs},
                    engine_dir=engine,
                    cache_root=os.path.join(self.tmp, "c_refused"),
                    game_dir=game,
                    doa2u_dir=doa2u,
                    source_executable=xbe,
                    doa4_pins=pins,
                    solid_assets=frozenset({"jan01"}),
                )
        self.assertEqual(pool_spawns, [])

        # Verify importer._Run.sweep() deletes <cache>/_skeleton_cache while keeping both conversion-report.json files
        _put(os.path.join(expected_skel, "abcd", "ready.json"), b"{}")
        run = importer._Run(
            ud, engine, game, doa2u, cache=None, expected=None,
            clock=lambda: ir_tests.T1, game_running=lambda: False, convert_fn=None, from_game=True,
        )
        run.reports = reports
        run.reuse_state = "off: test"
        run.sweep()
        self.assertFalse(os.path.exists(expected_skel))
        self.assertTrue(os.path.isfile(os.path.join(cache_root, "editor", "conversion-report.json")))
        self.assertTrue(os.path.isfile(os.path.join(cache_root, "pivot", "conversion-report.json")))

    def test_convert_routes_scheduling_order_reuse_and_importer_dispatch(self):
        from tools.doa2u_importer import importer, reuse
        from tools.doa2u_importer.worker_pool import WorkerPool

        imp_tests = _load("test_doa2u_importer")
        ir_tests = _load("test_doa2u_import_run")

        engine = os.path.join(self.tmp, "engine")
        _put(os.path.join(engine, "DOA4CharacterEditor.exe"), b"exe")
        _put(os.path.join(engine, "_internal", "python", "python.exe"), b"py")
        _put(os.path.join(engine, "_internal", "worker.py"), b"w")
        _put(os.path.join(engine, "_internal", "package.json"), b'{"format":1}')
        _put(os.path.join(engine, "_internal", "engine.zip"), b"zip")
        game = os.path.join(self.tmp, "game")
        xex_bytes = b"synthetic default.xex"
        _put(os.path.join(game, "default.xex"), xex_bytes)
        for name in ("chrone.afs", "chrtwo.afs", "chrthree.afs"):
            _put(os.path.join(game, name), b"afs")
        pins = {imp_tests.sha256(xex_bytes): dict(key="retail", label="DOA4 original", templates_verified=False)}
        doa2u = os.path.join(self.tmp, "doa2u")
        for name in ("datadvd.afs", "datahdd.afs", "datahdd2.afs"):
            _put(os.path.join(doa2u, "DOA2", name), b"afs")
        xbe = _put(os.path.join(self.tmp, "xbe", "DOA2.xbe"), b"restored xbe")

        batch_script = _write_synthetic_batch_serve_worker(os.path.join(self.tmp, "fake_batch.py"))
        rec_dir = os.path.join(self.tmp, "records")
        env = dict(os.environ, FAKE_BATCH_RECORD=rec_dir)

        # Char 1 has 1 recipe, Char 5 has 3 recipes -> with max_parallel=1, Char 5 MUST run first.
        editor_recs = [
            imp_tests.recipe("tin01", 1, "tin00"),
            imp_tests.recipe("kas04", 5, "kas01"),
            imp_tests.recipe("kas05", 5, "kas01"),
        ]
        pivot_recs = [
            imp_tests.recipe("kas06", 5, "kas01"),
            imp_tests.recipe("jan01", 2, "jan00"),
        ]
        store = reuse.Store(os.path.join(self.tmp, "reuse_store"))
        reuse_ctx = dict(
            store=store,
            conversion_version=1,
            engine_hashes={"_internal": reuse.engine_fingerprint(engine)},
            input_pins=reuse.input_pins(xbe, game, os.path.join(doa2u, "DOA2")),
        )
        run_calls = []
        real_pool = WorkerPool

        class SpyPool(real_pool):
            def run(self, request, timeout):
                run_calls.append(request["route"])
                return super().run(request, timeout)

        with mock.patch.object(convert, "default_batch_command", lambda py: [sys.executable, "-B", batch_script]), \
                mock.patch.object(convert, "WorkerPool", SpyPool):
            rep1 = convert.convert_routes(
                {"editor": editor_recs, "pivot": pivot_recs},
                engine_dir=engine,
                cache_root=os.path.join(self.tmp, "c1"),
                game_dir=game,
                doa2u_dir=doa2u,
                source_executable=xbe,
                max_parallel=1,
                slot_cap=1,
                env=env,
                doa4_pins=pins,
                reuse=reuse_ctx,
            )
            events = [json.loads(ln) for ln in Path(rec_dir, "events.jsonl").read_text(encoding="utf-8").splitlines()]
            self.assertEqual([ev["asset"] for ev in events], ["kas04", "kas05", "kas06", "tin01", "jan01"])
            # Output order preserves input order per route:
            self.assertEqual([e["asset"] for e in rep1["editor"]["recipes"]], ["tin01", "kas04", "kas05"])
            self.assertEqual([e["asset"] for e in rep1["pivot"]["recipes"]], ["kas06", "jan01"])
            self.assertEqual(len(run_calls), 5)

            # Second run with same reuse store: 100% cache hit -> ZERO pool.run calls!
            run_calls.clear()
            rep2 = convert.convert_routes(
                {"editor": editor_recs, "pivot": pivot_recs},
                engine_dir=engine,
                cache_root=os.path.join(self.tmp, "c2"),
                game_dir=game,
                doa2u_dir=doa2u,
                source_executable=xbe,
                max_parallel=1,
                slot_cap=1,
                env=env,
                doa4_pins=pins,
                reuse=reuse_ctx,
            )
            self.assertEqual(run_calls, [])
            self.assertEqual(rep2["editor"]["totals"]["reused"], 3)
            self.assertEqual(rep2["pivot"]["totals"]["reused"], 2)

            # convert() auto-enables pool when use_pool=None and no custom commands, and skips when use_pool=False.
            run_calls.clear()
            rep3 = convert.convert(
                [imp_tests.recipe("tin01", 1, "tin00")],
                engine_dir=engine,
                cache_dir=os.path.join(self.tmp, "c3"),
                game_dir=game,
                doa2u_dir=doa2u,
                source_executable=xbe,
                env=env,
                doa4_pins=pins,
                reuse=reuse_ctx,
            )
            self.assertEqual(rep3["totals"]["reused"], 1)  # reuse key parity with convert_routes!
            self.assertEqual(run_calls, [])

            rep4 = convert.convert(
                [imp_tests.recipe("tin01", 1, "tin00")],
                engine_dir=engine,
                cache_dir=os.path.join(self.tmp, "c4"),
                game_dir=game,
                doa2u_dir=doa2u,
                source_executable=xbe,
                env=env,
                doa4_pins=pins,
            )
            self.assertEqual(len(run_calls), 1)
            self.assertEqual(rep4["totals"]["ok"], 1)

            with mock.patch.object(convert, "WorkerPool", side_effect=AssertionError("pool must not be created")):
                with mock.patch.object(convert, "_run_attempt", return_value={
                    "folder": os.path.join(self.tmp, "c5", "tin01-1-00000000"),
                    "exit_code": 0, "seconds": 0.0, "reason": "forced", "comparison": None,
                }):
                    rep5 = convert.convert(
                        [imp_tests.recipe("tin01", 1, "tin00")],
                        engine_dir=engine,
                        cache_dir=os.path.join(self.tmp, "c5"),
                        game_dir=game,
                        doa2u_dir=doa2u,
                        source_executable=xbe,
                        env=env,
                        doa4_pins=pins,
                        use_pool=False,
                    )
                    self.assertEqual(rep5["totals"]["failed"], 1)

        # Verify importer._Run.conversions uses convert_routes by default, and 2-call seam when convert.convert is patched.
        ud = os.path.join(self.tmp, "ud_imp")
        os.makedirs(ud)
        run = importer._Run(
            ud, engine, game, doa2u, cache=None, expected=None,
            clock=lambda: ir_tests.T1, game_running=lambda: False, convert_fn=None,
        )
        run.xbe = xbe
        run.pivot_rows = {2: ((0.0, 0.0, 0.0), (0.0, 0.0, 0.0))}
        table = {"format": 2, "recipes": {}, "outfits": {}, "hairstyles": {}}
        with contextlib.redirect_stdout(io.StringIO()):
            with mock.patch.object(convert, "convert_routes", return_value={"editor": rep1["editor"], "pivot": rep1["pivot"]}) as cr:
                run.conversions(editor_recs + [imp_tests.recipe("jan01", 2, "jan00")], [], table, frozenset(), frozenset())
        cr.assert_called_once()
        patched_calls = []
        with contextlib.redirect_stdout(io.StringIO()), \
                mock.patch.object(convert, "convert", lambda recs, **kw: patched_calls.append(kw["route"]) or rep1[kw["route"]]):
            run2 = importer._Run(
                ud, engine, game, doa2u, cache=None, expected=None,
                clock=lambda: ir_tests.T1, game_running=lambda: False, convert_fn=None,
            )
            run2.xbe = xbe
            run2.pivot_rows = {2: ((0.0, 0.0, 0.0), (0.0, 0.0, 0.0))}
            run2.conversions(editor_recs + [imp_tests.recipe("jan01", 2, "jan00")], [], table, frozenset(), frozenset())
        self.assertEqual(patched_calls, ["editor", "pivot"])

        # Custom convert_fn preserves legacy per-route log sequencing when the editor route fails.
        def fail_editor(recs, **kw):
            if kw["route"] == "editor":
                raise ImportRefused("editor", "boom")
            return rep1[kw["route"]]

        buf_seq = io.StringIO()
        with contextlib.redirect_stdout(buf_seq):
            run3 = importer._Run(
                ud, engine, game, doa2u, cache=None, expected=None,
                clock=lambda: ir_tests.T1, game_running=lambda: False, convert_fn=fail_editor,
            )
            run3.xbe = xbe
            run3.pivot_rows = {2: ((0.0, 0.0, 0.0), (0.0, 0.0, 0.0))}
            with self.assertRaises(ImportRefused):
                run3.conversions(editor_recs + [imp_tests.recipe("jan01", 2, "jan00")], [], table, frozenset(), frozenset())
        seq_out = buf_seq.getvalue()
        self.assertIn("(editor route)", seq_out)
        self.assertNotIn("(pivot route)", seq_out)


def _ref_unpack(data, offset, fmt):
    size = struct.calcsize("<" + fmt)
    if offset < 0 or offset + size > len(data):
        raise ValueError(f"Out-of-range {fmt} at {offset:#x}")
    return struct.unpack_from("<" + fmt, data, offset)


def _ref_word(data, offset):
    return _ref_unpack(data, offset, "I")[0]


@dataclass
class _RefMorphChannel:
    index: int
    offset: int
    object_index: int
    stream: int
    mirror: bool
    table: int
    maps: list
    map_offsets: list
    samples: list


def _ref_morph_channels(cat, model):
    data = cat.data
    root = cat.apv
    if data[root:root + 4] != b"apv\0":
        raise ValueError("Expected decoded serialized APV")
    result = []
    for index in range(_ref_word(data, root + 4)):
        off = _ref_word(data, root + 8 + 4 * index)
        if not off:
            continue
        p = root + off
        n, packed, np_, nn, table, pm, nm = _ref_unpack(data, p, "7I")
        obj = packed & 255
        slot = (packed >> 16) & 15
        stream = next(s for s in model.objects[obj].streams if s.slot == slot)
        if slot != 0 or stream.stride != 32:
            raise ValueError("Only unweighted 32-byte APV streams are supported")
        maps = [list(_ref_unpack(data, root + mp, f"{count}I")) for mp, count in ((pm, np_), (nm, nn))]
        for kind, mapping in enumerate(maps):
            if any(v % 32 != 12 * kind or v + 12 > stream.count * 32 for v in mapping):
                raise ValueError("Invalid APV destination")
        samples = []
        for i in range(n):
            arrays = []
            for k, mp in enumerate(maps):
                q = root + _ref_word(data, root + table + i * 8 + 4 * k)
                arrays.append([_ref_unpack(data, q + j * 12, "3f") for j in range(len(mp))])
            samples.append(arrays)
        result.append(
            _RefMorphChannel(index, p, obj, slot, bool(packed >> 31), root + table, maps, [root + pm, root + nm], samples)
        )
    return result


def _ref_strip_faces(indices):
    prev = []
    parity = 0
    result = []
    for value in indices:
        if value == 0xFFFF:
            prev.clear()
            parity = 0
            continue
        if len(prev) == 2:
            a, b = prev
            tri = (a, b, value) if parity % 2 == 0 else (a, value, b)
            if len(set(tri)) == 3:
                result.append(tri)
            prev = [b, value]
            parity += 1
        else:
            prev.append(value)
    return result


class _RefXpr:
    def __init__(self, data):
        self.data = bytes(data)

    def vertices(self, stream):
        if stream.slot != 0:
            raise ValueError("Vertex decoding currently supports slot 0 only")
        result = []
        for i in range(stream.count):
            p = stream.vertex_offset + i * stream.stride
            pos = _ref_unpack(self.data, p, "3f")
            normal = _ref_unpack(self.data, p + 12 + 4 * stream.weight_kind, "3f")
            uv = _ref_unpack(self.data, p + 24 + 4 * stream.weight_kind, "2f")
            if not all(map(math.isfinite, pos + normal + uv)):
                raise ValueError("Non-finite vertex")
            result.append((pos, normal, uv))
        return result


def _build_synthetic_apv_cat(
    *,
    channels_spec,
    prefix=b"HDR!",
    truncate_sample_tail=0,
    bad_magic=False,
):
    """Build synthetic CAT bytes containing an APV block at offset len(prefix)."""
    root = len(prefix)
    slot_count = len(channels_spec)
    apv = bytearray(8 + 4 * slot_count)
    apv[:4] = b"bad\0" if bad_magic else b"apv\0"
    struct.pack_into("<I", apv, 4, slot_count)

    for idx, ch in enumerate(channels_spec):
        if ch is None:
            continue
        ch_off = len(apv)
        struct.pack_into("<I", apv, 8 + 4 * idx, ch_off)
        apv.extend(bytes(28))

        pm_off = len(apv)
        pos_map = ch["pos_map"]
        apv.extend(struct.pack(f"<{len(pos_map)}I", *pos_map))

        nm_off = len(apv)
        norm_map = ch["norm_map"]
        apv.extend(struct.pack(f"<{len(norm_map)}I", *norm_map))

        samples = ch["samples"]
        table_off = len(apv)
        apv.extend(bytes(8 * len(samples)))

        for si, (p_vecs, n_vecs) in enumerate(samples):
            p_off = len(apv)
            for v in p_vecs:
                apv.extend(struct.pack("<3f", *v))
            n_off = len(apv)
            for v in n_vecs:
                apv.extend(struct.pack("<3f", *v))
            if ch.get("oob_sample") == si:
                p_off = len(apv) + 64
            struct.pack_into("<2I", apv, table_off + si * 8, p_off, n_off)

        packed = (ch["obj"] & 255) | ((ch["slot"] & 15) << 16) | ((1 if ch.get("mirror") else 0) << 31)
        struct.pack_into(
            "<7I",
            apv,
            ch_off,
            len(samples),
            packed,
            len(pos_map),
            len(norm_map),
            table_off,
            pm_off,
            nm_off,
        )

    blob = prefix + bytes(apv)
    if truncate_sample_tail:
        blob = blob[:-truncate_sample_tail]
    return types.SimpleNamespace(data=blob, apv=root)


class FastRuntimeHotspotTests(unittest.TestCase):
    def setUp(self):
        self.tmp = tempfile.mkdtemp(prefix="t_d2u_fast_hot_")
        self.addCleanup(shutil.rmtree, self.tmp, True)

    def _base_mods(self, *, data_fn=None, extra=None):
        mods = {
            "doa2u_native": types.SimpleNamespace(Machine=lambda: None),
            "tools.doa2u_resources.cli": types.SimpleNamespace(
                ROOT=Path(self.tmp),
                execute=lambda cmd, log: None,
                source_inspection=lambda spec, out, logs: None,
                build=lambda spec, out, validation="full": None,
            ),
            "tools.editor_paths": types.SimpleNamespace(
                afs_command=lambda: ["DOA4CharacterEditor.exe"],
                **({"data": data_fn} if data_fn is not None else {}),
            ),
            "prepare_doa2u_conversion": types.SimpleNamespace(
                subprocess=types.SimpleNamespace(run=lambda *a, **kw: None)
            ),
            "prepare_doa2u_arm_skeleton": types.SimpleNamespace(main=lambda: None),
        }
        if extra:
            mods.update(extra)
        return mods

    def test_targets_catalog_and_resolve_cached_with_mutation_isolation(self):
        from tools.doa2u_importer import fast_runtime

        data_dir = Path(self.tmp) / "data"
        data_dir.mkdir()
        for fname, payload in (
            ("costumes.json", b'[{"c": 5}]'),
            ("inventory.json", b"[]"),
            ("native-82c4d000.bin", b"\x00" * 16),
            ("native-82c2b2b0.bin", b"\x00" * 16),
            ("menus.json", b'[{"character": 5}]'),
        ):
            (data_dir / fname).write_bytes(payload)

        def data_fn(name):
            return data_dir / name

        catalog_calls = 0
        resolve_calls = 0

        def stub_catalog():
            nonlocal catalog_calls
            catalog_calls += 1
            extra_tag = json.loads((data_dir / "costumes.json").read_text(encoding="utf-8"))[0]["c"]
            return [
                {
                    "character": extra_tag,
                    "costume": 0,
                    "asset": "kas00",
                    "archive": "chrone.afs",
                    "entries": [1, 2],
                    "nested": {"flags": [1, 2]},
                }
            ]

        def stub_resolve(target):
            nonlocal resolve_calls
            resolve_calls += 1
            if set(target) - {"character", "costume", "asset", "isolation"} or not {"character", "costume", "asset"} <= set(target):
                raise ValueError("Target requires character, costume and asset; optional isolation")
            rows = targets_mod.catalog()
            row = next((r for r in rows if r["character"] == target["character"] and r["costume"] == target["costume"]), None)
            if row is None or row["asset"] != target["asset"]:
                raise ValueError("Target not found")
            row["resolved"] = True
            return row

        targets_mod = types.SimpleNamespace(data=data_fn, catalog=stub_catalog, resolve=stub_resolve)
        mods = self._base_mods(data_fn=data_fn, extra={"tools.doa2u_resources.targets": targets_mod})
        handle = fast_runtime.install_runtime_hooks(modules=mods)
        try:
            self.assertIsNot(targets_mod.catalog, stub_catalog)
            self.assertIsNot(targets_mod.resolve, stub_resolve)

            # First catalog() computes once; subsequent calls hit cache.
            rows1 = targets_mod.catalog()
            rows2 = targets_mod.catalog()
            self.assertEqual(catalog_calls, 1)
            self.assertEqual(rows1, rows2)

            # Mutating returned catalog rows must NOT poison cache.
            rows1[0]["asset"] = "POISONED"
            rows1[0]["nested"]["flags"].append(999)
            rows1.append({"evil": True})
            rows3 = targets_mod.catalog()
            self.assertEqual(catalog_calls, 1)
            self.assertEqual(len(rows3), 1)
            self.assertEqual(rows3[0]["asset"], "kas00")
            self.assertEqual(rows3[0]["nested"]["flags"], [1, 2])

            # resolve() hits cache and isolates mutations.
            req = {"character": 5, "costume": 0, "asset": "kas00"}
            res1 = targets_mod.resolve(req)
            res2 = targets_mod.resolve(dict(req))
            self.assertEqual(resolve_calls, 1)
            self.assertEqual(catalog_calls, 1)
            self.assertEqual(res1, res2)
            res1["asset"] = "MUTATED"
            res1["nested"]["flags"].append(77)
            res3 = targets_mod.resolve(req)
            self.assertEqual(resolve_calls, 1)
            self.assertEqual(res3["asset"], "kas00")
            self.assertEqual(res3["nested"]["flags"], [1, 2])

            # Invalid target still raises ValueError and is not cached.
            for _ in range(2):
                with self.assertRaises(ValueError):
                    targets_mod.resolve({"character": 5, "costume": 99, "asset": "bad"})
            self.assertEqual(resolve_calls, 3)

            # Changing menus.json invalidates resolve() cache without invalidating catalog().
            menus_p = data_dir / "menus.json"
            menus_p.write_bytes(b'[{"character": 5, "v": 2}]')
            st_m = menus_p.stat()
            os.utime(menus_p, ns=(st_m.st_atime_ns, st_m.st_mtime_ns + 5_000_000))
            targets_mod.resolve(req)
            self.assertEqual(resolve_calls, 4)
            self.assertEqual(catalog_calls, 1)

            # Changing costumes.json invalidates both catalog() and resolve() caches.
            cost_p = data_dir / "costumes.json"
            cost_p.write_bytes(b'[{"c": 6}]')
            st_c = cost_p.stat()
            os.utime(cost_p, ns=(st_c.st_atime_ns, st_c.st_mtime_ns + 5_000_000))
            rows4 = targets_mod.catalog()
            self.assertEqual(catalog_calls, 2)
            self.assertEqual(rows4[0]["character"], 6)
            res4 = targets_mod.resolve({"character": 6, "costume": 0, "asset": "kas00"})
            self.assertEqual(res4["character"], 6)
            self.assertEqual(resolve_calls, 5)
        finally:
            handle.restore()

        self.assertIs(targets_mod.catalog, stub_catalog)
        self.assertIs(targets_mod.resolve, stub_resolve)

    def test_game_version_identify_cached_and_invalidates_on_change(self):
        from tools.doa2u_importer import fast_runtime

        game_dir = Path(self.tmp) / "game"
        game_dir.mkdir()
        xex = game_dir / "default.xex"
        valid_a = b"RETAIL-XEX-PAYLOAD"
        valid_b = b"REV1-XEX-PAYLOAD-NEW"
        bad_xex = b"UNSUPPORTED-XEX"
        xex.write_bytes(valid_a)

        calls = 0

        def stub_identify(root):
            nonlocal calls
            calls += 1
            p = Path(root) / "default.xex"
            if not p.is_file():
                raise ValueError("DOA2U conversion needs default.xex in the opened game folder.")
            raw = p.read_bytes()
            sha = hashlib.sha256(raw).hexdigest()
            if raw == valid_a:
                return {"key": "retail", "label": "DOA4 original", "sha256": sha}
            if raw == valid_b:
                return {"key": "rev1", "label": "DOA4 Rev 1 (DOA4.1)", "sha256": sha}
            raise ValueError("Unsupported SHA-256: " + sha)

        gv_mod = types.SimpleNamespace(identify=stub_identify)
        mods = self._base_mods(extra={"tools.character_editor_app.game_version": gv_mod})
        handle = fast_runtime.install_runtime_hooks(modules=mods)
        try:
            self.assertIsNot(gv_mod.identify, stub_identify)

            p1 = gv_mod.identify(game_dir)
            p2 = gv_mod.identify(str(game_dir))
            self.assertEqual(calls, 1)
            self.assertEqual(p1, p2)
            p1["key"] = "mutated"
            p3 = gv_mod.identify(game_dir)
            self.assertEqual(p3["key"], "retail")
            self.assertEqual(calls, 1)

            # Updating default.xex invalidates cache.
            xex.write_bytes(valid_b)
            st = xex.stat()
            os.utime(xex, ns=(st.st_atime_ns, st.st_mtime_ns + 5_000_000))
            p4 = gv_mod.identify(game_dir)
            self.assertEqual(calls, 2)
            self.assertEqual(p4["key"], "rev1")

            # Unsupported default.xex raises ValueError and is not cached.
            xex.write_bytes(bad_xex)
            st = xex.stat()
            os.utime(xex, ns=(st.st_atime_ns, st.st_mtime_ns + 10_000_000))
            with self.assertRaises(ValueError):
                gv_mod.identify(game_dir)
            with self.assertRaises(ValueError):
                gv_mod.identify(game_dir)
            self.assertEqual(calls, 4)

            # Missing default.xex raises ValueError.
            xex.unlink()
            with self.assertRaises(ValueError):
                gv_mod.identify(game_dir)
        finally:
            handle.restore()

        self.assertIs(gv_mod.identify, stub_identify)

    def test_fast_morph_channels_matches_reference_and_clears_per_job(self):
        from tools.doa2u_importer import fast_runtime

        model = types.SimpleNamespace(
            data=b"MODEL-BLOB-1",
            objects=[
                types.SimpleNamespace(streams=[types.SimpleNamespace(slot=0, stride=32, count=5)]),
                types.SimpleNamespace(streams=[types.SimpleNamespace(slot=0, stride=32, count=4)]),
                types.SimpleNamespace(streams=[types.SimpleNamespace(slot=1, stride=32, count=4)]),
                types.SimpleNamespace(streams=[types.SimpleNamespace(slot=0, stride=36, count=4)]),
            ],
        )
        cat = _build_synthetic_apv_cat(
            channels_spec=[
                {
                    "obj": 0,
                    "slot": 0,
                    "mirror": False,
                    "pos_map": [0, 64],
                    "norm_map": [12, 108],
                    "samples": [
                        ([(1.0, 2.0, 3.0), (-0.5, 0.25, 4.0)], [(0.0, 1.0, 0.0), (0.0, 0.0, -1.0)]),
                        ([(0.0, -1.0, 2.5), (3.0, 4.0, 5.0)], [(1.0, 0.0, 0.0), (0.0, -1.0, 0.0)]),
                    ],
                },
                None,
                {
                    "obj": 1,
                    "slot": 0,
                    "mirror": True,
                    "pos_map": [32],
                    "norm_map": [],
                    "samples": [([(0.125, -0.25, 0.5)], [])],
                },
            ]
        )

        ref_channels = _ref_morph_channels(cat, model)
        channel_calls = 0
        orig_ch_init = _RefMorphChannel.__init__

        def tracked_init(self_ch, *args, **kwargs):
            nonlocal channel_calls
            channel_calls += 1
            return orig_ch_init(self_ch, *args, **kwargs)

        morph_mod = types.SimpleNamespace(Channel=_RefMorphChannel, channels=_ref_morph_channels)
        consumer_mod = types.ModuleType("fake_doa2u_layout")
        consumer_mod.channels = _ref_morph_channels
        mods = self._base_mods(extra={"tools.doa2u_resources.morph": morph_mod})

        with mock.patch.dict(sys.modules, {"fake_doa2u_layout": consumer_mod}), \
                mock.patch.object(_RefMorphChannel, "__init__", tracked_init):
            handle = fast_runtime.install_runtime_hooks(modules=mods)
            try:
                self.assertIsNot(morph_mod.channels, _ref_morph_channels)
                self.assertIs(consumer_mod.channels, morph_mod.channels)

                got1 = morph_mod.channels(cat, model)
                self.assertEqual(got1, ref_channels)
                self.assertEqual(channel_calls, 2)

                # Cache hit on second call returns cached list without reconstructing Channels.
                got2 = morph_mod.channels(cat, model)
                self.assertIs(got2, got1)
                self.assertEqual(channel_calls, 2)

                # clear_job_caches() clears per-job morph cache.
                handle.clear_job_caches()
                got3 = morph_mod.channels(cat, model)
                self.assertIsNot(got3, got1)
                self.assertEqual(got3, ref_channels)
                self.assertEqual(channel_calls, 4)

                # Error parity checks:
                bad_oob_sample = _build_synthetic_apv_cat(
                    channels_spec=[
                        {
                            "obj": 0,
                            "slot": 0,
                            "mirror": False,
                            "pos_map": [0],
                            "norm_map": [],
                            "samples": [([(1.0, 2.0, 3.0)], [])],
                            "oob_sample": 0,
                        }
                    ]
                )
                bad_truncated = _build_synthetic_apv_cat(
                    channels_spec=[
                        {
                            "obj": 0,
                            "slot": 0,
                            "mirror": False,
                            "pos_map": [0],
                            "norm_map": [],
                            "samples": [([(1.0, 2.0, 3.0)], [])],
                        }
                    ],
                    truncate_sample_tail=4,
                )
                bad_dest = _build_synthetic_apv_cat(
                    channels_spec=[
                        {
                            "obj": 0,
                            "slot": 0,
                            "mirror": False,
                            "pos_map": [12],
                            "norm_map": [],
                            "samples": [([(1.0, 2.0, 3.0)], [])],
                        }
                    ]
                )
                bad_stride = _build_synthetic_apv_cat(
                    channels_spec=[
                        {
                            "obj": 3,
                            "slot": 0,
                            "mirror": False,
                            "pos_map": [0],
                            "norm_map": [],
                            "samples": [([(1.0, 2.0, 3.0)], [])],
                        }
                    ]
                )
                bad_magic = _build_synthetic_apv_cat(channels_spec=[], bad_magic=True)
                for idx, bad_cat in enumerate((bad_oob_sample, bad_truncated, bad_dest, bad_stride, bad_magic)):
                    with self.subTest(bad_idx=idx):
                        with self.assertRaises(ValueError):
                            morph_mod.channels(bad_cat, model)
            finally:
                handle.restore()

        self.assertIs(morph_mod.channels, _ref_morph_channels)
        self.assertIs(consumer_mod.channels, _ref_morph_channels)

    def test_fast_xpr_vertices_matches_reference(self):
        from tools.doa2u_importer import fast_runtime

        # Build synthetic XPR buffer with 32-byte (wk=0), 36-byte (wk=1), and 40-byte (wk=2) streams at unaligned offset.
        buf = bytearray(b"\xAA\xBB\xCC")
        off0 = len(buf)
        verts0 = [
            ((1.0, -0.0, 3.5), (0.0, 1.0, 0.0), (0.25, 0.75)),
            ((-2.5, 0.125, 4.0), (0.0, 0.0, -1.0), (0.5, 0.5)),
            ((0.0, 0.0, 1e-38), (-1.0, 0.0, 0.0), (1.0, 0.0)),
        ]
        for p, n, uv in verts0:
            buf.extend(struct.pack("<3f3f2f", *p, *n, *uv))

        off1 = len(buf)
        verts1 = [
            ((10.0, 20.0, -30.0), (0.5, 0.5, 0.5), (0.1, 0.9)),
            ((-0.0, 1.25, 0.0), (0.0, -1.0, 0.0), (0.9, 0.1)),
        ]
        for idx, (p, n, uv) in enumerate(verts1):
            buf.extend(struct.pack("<3f1f3f2f", *p, 0.25 + 0.5 * idx, *n, *uv))

        off2 = len(buf)
        verts2 = [
            ((4.0, -5.0, 6.0), (0.0, 0.0, 1.0), (0.3, 0.7)),
            ((-0.0, 0.5, -1.25), (1.0, 0.0, 0.0), (0.6, 0.4)),
        ]
        # Place non-float/NaN-bit-pattern weight bytes (0xFFFFFFFF, 0x7FC00000) in the 8 skipped mid bytes.
        for p, n, uv in verts2:
            buf.extend(struct.pack("<3f2I3f2f", *p, 0xFFFFFFFF, 0x7FC00000, *n, *uv))

        xpr = _RefXpr(bytes(buf))
        s0 = types.SimpleNamespace(slot=0, count=len(verts0), vertex_offset=off0, stride=32, weight_kind=0)
        s1 = types.SimpleNamespace(slot=0, count=len(verts1), vertex_offset=off1, stride=36, weight_kind=1)
        s2 = types.SimpleNamespace(slot=0, count=len(verts2), vertex_offset=off2, stride=40, weight_kind=2)
        s_empty = types.SimpleNamespace(slot=0, count=0, vertex_offset=off0, stride=32, weight_kind=0)
        s_slot1 = types.SimpleNamespace(slot=1, count=1, vertex_offset=off0, stride=32, weight_kind=0)
        s_oob = types.SimpleNamespace(slot=0, count=10, vertex_offset=off0, stride=32, weight_kind=0)

        expected0 = xpr.vertices(s0)
        expected1 = xpr.vertices(s1)
        expected2 = xpr.vertices(s2)

        formats_mod = types.SimpleNamespace(Xpr=_RefXpr)
        mods = self._base_mods(extra={"tools.doa2u_resources.formats": formats_mod})
        orig_vertices = _RefXpr.vertices
        handle = fast_runtime.install_runtime_hooks(modules=mods)
        try:
            self.assertIsNot(_RefXpr.vertices, orig_vertices)
            got0 = xpr.vertices(s0)
            got1 = xpr.vertices(s1)
            got2 = xpr.vertices(s2)
            self.assertEqual(got0, expected0)
            self.assertEqual(got1, expected1)
            self.assertEqual(got2, expected2)
            self.assertEqual(math.copysign(1.0, got0[0][0][1]), -1.0)
            self.assertEqual(math.copysign(1.0, got1[1][0][0]), -1.0)
            self.assertEqual(math.copysign(1.0, got2[1][0][0]), -1.0)
            self.assertEqual(xpr.vertices(s_empty), [])

            with self.assertRaises(ValueError):
                xpr.vertices(s_slot1)
            with self.assertRaises(ValueError):
                xpr.vertices(s_oob)

            for bad_val in (float("nan"), float("inf"), float("-inf")):
                bad_buf = bytearray(struct.pack("<3f3f2f", 1.0, 2.0, 3.0, bad_val, 0.0, 1.0, 0.0, 0.0))
                bad_xpr = _RefXpr(bytes(bad_buf))
                bad_stream = types.SimpleNamespace(slot=0, count=1, vertex_offset=0, stride=32, weight_kind=0)
                with self.subTest(bad_val=bad_val):
                    with self.assertRaises(ValueError):
                        bad_xpr.vertices(bad_stream)
        finally:
            handle.restore()

        self.assertIs(_RefXpr.vertices, orig_vertices)

    def test_fast_strip_faces_matches_reference_with_restarts_and_degenerates(self):
        from tools.doa2u_importer import fast_runtime

        formats_mod = types.SimpleNamespace(strip_faces=_ref_strip_faces)
        consumer_mod = types.ModuleType("fake_doa4_consumer")
        consumer_mod.strip_faces = _ref_strip_faces
        mods = self._base_mods(extra={"tools.doa4_resources.formats": formats_mod})

        cases = [
            [],
            [1],
            [1, 2],
            [0xFFFF, 0xFFFF, 0xFFFF],
            [0, 1, 2],
            [0, 1, 2, 3, 4, 5, 6],
            # Degenerates MUST still advance parity!
            [0, 1, 1, 2, 3, 4],
            [0, 1, 2, 2, 3, 3, 4, 5, 6],
            # Multiple 0xffff restart markers + short segments between restarts
            [0xFFFF, 0, 1, 2, 3, 0xFFFF, 4, 5, 0xFFFF, 6, 7, 8, 9, 0xFFFF, 10],
            (i for i in [10, 11, 12, 13, 0xFFFF, 14, 15, 16]),
        ]
        expected = [_ref_strip_faces(list(c) if not isinstance(c, (list, tuple)) else c) for c in cases]
        cases_eval = [
            [],
            [1],
            [1, 2],
            [0xFFFF, 0xFFFF, 0xFFFF],
            [0, 1, 2],
            [0, 1, 2, 3, 4, 5, 6],
            [0, 1, 1, 2, 3, 4],
            [0, 1, 2, 2, 3, 3, 4, 5, 6],
            [0xFFFF, 0, 1, 2, 3, 0xFFFF, 4, 5, 0xFFFF, 6, 7, 8, 9, 0xFFFF, 10],
            (i for i in [10, 11, 12, 13, 0xFFFF, 14, 15, 16]),
        ]

        with mock.patch.dict(sys.modules, {"fake_doa4_consumer": consumer_mod}):
            handle = fast_runtime.install_runtime_hooks(modules=mods)
            try:
                self.assertIsNot(formats_mod.strip_faces, _ref_strip_faces)
                self.assertIs(consumer_mod.strip_faces, formats_mod.strip_faces)
                for idx, (inp, exp) in enumerate(zip(cases_eval, expected)):
                    with self.subTest(case=idx):
                        self.assertEqual(formats_mod.strip_faces(inp), exp)
            finally:
                handle.restore()

        self.assertIs(formats_mod.strip_faces, _ref_strip_faces)
        self.assertIs(consumer_mod.strip_faces, _ref_strip_faces)

    def test_cached_data_path_is_path_and_caches_reads(self):
        from tools.doa2u_importer import fast_runtime

        data_dir = Path(self.tmp) / "static_data"
        data_dir.mkdir()
        sample = data_dir / "sample.txt"
        sample.write_bytes(b"line1\r\nline2\n")

        def orig_data(name):
            return data_dir / name

        mods = self._base_mods(data_fn=orig_data)
        mods["tools.doa2u_resources.cli"].data = orig_data
        mods["prepare_doa2u_conversion"].input_data = orig_data

        handle = fast_runtime.install_runtime_hooks(modules=mods)
        try:
            ep = mods["tools.editor_paths"]
            self.assertIsNot(ep.data, orig_data)
            self.assertIs(mods["tools.doa2u_resources.cli"].data, ep.data)
            self.assertIs(mods["prepare_doa2u_conversion"].input_data, ep.data)

            p = ep.data("sample.txt")
            self.assertIsInstance(p, Path)
            self.assertEqual(str(p), str(sample))
            self.assertEqual(os.fspath(p), os.fspath(sample))
            self.assertEqual(str(p.parent / "other.bin"), str(data_dir / "other.bin"))

            base_path_cls = type(Path())
            orig_cls_read_bytes = base_path_cls.read_bytes
            disk_reads = 0

            def spy_read_bytes(self_path):
                nonlocal disk_reads
                disk_reads += 1
                return orig_cls_read_bytes(self_path)

            with mock.patch.object(base_path_cls, "read_bytes", spy_read_bytes):
                self.assertEqual(ep.data("sample.txt").read_bytes(), b"line1\r\nline2\n")
                self.assertEqual(ep.data("sample.txt").read_bytes(), b"line1\r\nline2\n")
                self.assertEqual(ep.data("sample.txt").read_text(encoding="utf-8"), "line1\nline2\n")
                self.assertEqual(disk_reads, 1)

                # Modifying file content & mtime_ns invalidates cache.
                sample.write_bytes(b"updated\r\n")
                st = sample.stat()
                os.utime(sample, ns=(st.st_atime_ns, st.st_mtime_ns + 5_000_000))
                self.assertEqual(ep.data("sample.txt").read_bytes(), b"updated\r\n")
                self.assertEqual(ep.data("sample.txt").read_text(encoding="utf-8"), "updated\n")
                self.assertEqual(disk_reads, 2)
        finally:
            handle.restore()

        self.assertIs(mods["tools.editor_paths"].data, orig_data)
        self.assertIs(mods["tools.doa2u_resources.cli"].data, orig_data)
        self.assertIs(mods["prepare_doa2u_conversion"].input_data, orig_data)

    def test_pep562_module_safety_and_first_acquire_fpu_reset(self):
        from tools.doa2u_importer import fast_runtime

        pep562_mod = types.ModuleType("fake_pep562_mod")
        getattr_calls = []

        def _pep562_getattr(name):
            getattr_calls.append(name)
            raise AssertionError(f"PEP-562 __getattr__ unexpectedly triggered for {name!r}")

        pep562_mod.__getattr__ = _pep562_getattr
        mods = self._base_mods(data_fn=lambda name: Path(self.tmp) / name)
        with mock.patch.dict(sys.modules, {"fake_pep562_mod": pep562_mod}):
            handle = fast_runtime.install_runtime_hooks(modules=mods)
            handle.restore()
        self.assertEqual(getattr_calls, [])

        # Verify MachineCache._init_pose_if_needed resets MXCSR/FPCW/FPTAG after 0x283730/0x2841a0 on first acquire.
        xbe_path = _put(os.path.join(self.tmp, "DOA2.xbe"), _build_synthetic_runtime_xbe())

        class UcFirstAcquire:
            def __init__(self):
                self.regs = {249: 0, 246: 0, 247: 0}

            def mem_read(self, addr, size):
                if addr == 0x283730:
                    return b"\x55\x8B\xEC\x90"
                return b"\x00" * size

            def mem_write(self, addr, data):
                pass

            def reg_write(self, reg_id, val):
                self.regs[reg_id] = val

            def hook_add(self, *a, **kw):
                return 1

        class MachineFirstAcquire:
            def __init__(self):
                self.raw = b""
                self.u = UcFirstAcquire()

            def run(self, addr, args, limit=0):
                # Simulate init routine leaving FPU/SSE control registers dirty.
                self.u.regs[249] = 0x1234
                self.u.regs[246] = 0x111
                self.u.regs[247] = 0x2222

        fake_un = types.ModuleType("unicorn")
        fake_un.UC_HOOK_CODE = 1
        fake_reg = types.ModuleType("unicorn.x86_const")
        fake_reg.UC_X86_REG_ESP = 1
        fake_reg.UC_X86_REG_EIP = 2
        fake_reg.UC_X86_REG_MXCSR = 249
        fake_reg.UC_X86_REG_FPCW = 246
        fake_reg.UC_X86_REG_FPTAG = 247

        cache = fast_runtime.MachineCache(MachineFirstAcquire, reg_const=fake_reg)
        with mock.patch.dict(os.environ, {"DOA2U_SOURCE_XBE": xbe_path}), \
                mock.patch.dict(sys.modules, {"unicorn": fake_un, "unicorn.x86_const": fake_reg}):
            m1 = cache.acquire()
        self.assertEqual(m1.u.regs[249], 0x1F80)
        self.assertEqual(m1.u.regs[246], 0x27F)
        self.assertEqual(m1.u.regs[247], 0xFFFF)

    def test_batch_runner_calls_clear_job_caches_start_and_end(self):
        from tools.doa2u_importer import alt_worker, batch_worker, pivot_worker, solid_worker

        events = []

        class SpyRuntimeHandle:
            def set_skel_cache(self, path):
                events.append(("set_skel_cache", path))

            def clear_job_caches(self):
                events.append(("clear_job_caches",))

        stub_cw = types.ModuleType("doa2u_chain_writer")
        stub_cw.costume_physics = lambda cat, ids: (b"", [])
        stub_layout = types.ModuleType("doa2u_layout")
        stub_layout.layout = lambda src, cat, full=True: {"ids": {}, "dynamic": []}
        alt_engine = types.SimpleNamespace(chain_writer=stub_cw, layout=stub_layout)
        cli = types.SimpleNamespace(
            recipe=lambda p: {"source": {"asset": "kas00", "character": 5}, "target": {"asset": "kas00", "character": 5}},
            save=lambda p, v: None,
            build=lambda spec, out, validation="basic": None,
            script=lambda *a, **kw: None,
        )
        variants = batch_worker.build_body_writer_variants(
            "def main():\n    verts[:, :3] += delta\n    blend = route in (1, 3, 4) or opacity < 1\n",
            "doa2u_body_writer.py",
            pivot_mod=pivot_worker,
            solid_mod=solid_worker,
        )
        runner = batch_worker.BatchRunner(
            cli=cli,
            compile_package=lambda out, spec: None,
            variants=variants,
            alt_engine=alt_engine,
            alt_mod=alt_worker,
            pivot_mod=pivot_worker,
            solid_mod=solid_worker,
            runtime_handle=SpyRuntimeHandle(),
        )
        job_dir = Path(self.tmp) / "j1"
        job_dir.mkdir()
        rec_path = job_dir / "recipe.json"
        rec_path.write_text("{}", encoding="utf-8")
        resp = runner.run_job({
            "recipe_path": str(rec_path),
            "build_dir": str(job_dir / "build"),
            "log_path": str(job_dir / "job.log"),
            "route": "editor",
            "alternate": False,
            "solid": False,
            "skel_cache": None,
        })
        self.assertEqual(resp, {"exit_code": 0, "error": None})
        self.assertEqual(events, [("clear_job_caches",), ("set_skel_cache", None), ("clear_job_caches",)])

        # Also verifies finally clears caches even if build raises an error.
        events.clear()
        cli.build = lambda *a, **kw: (_ for _ in ()).throw(RuntimeError("boom"))
        resp_err = runner.run_job({
            "recipe_path": str(rec_path),
            "build_dir": str(job_dir / "build_err"),
            "log_path": str(job_dir / "job_err.log"),
            "route": "editor",
            "alternate": False,
            "solid": False,
            "skel_cache": None,
        })
        self.assertEqual(resp_err["exit_code"], 1)
        self.assertEqual(events, [("clear_job_caches",), ("set_skel_cache", None), ("clear_job_caches",)])


class TestProbeClientAndFastRuntimeV2(unittest.TestCase):
    """Unit tests for headless ProbeClient, skip_binding_probe, fast_decode_doa2u, and fast_xpr_faces."""

    def setUp(self):
        self.tmp = tempfile.mkdtemp(prefix="doa2u_probe_test_")

    def tearDown(self):
        shutil.rmtree(self.tmp, ignore_errors=True)

    def test_probe_client_binary_rpc_and_restart(self):
        from tools.doa2u_importer import probe_client

        # Tiny mock probe server speaking the exact DOA4PRB1 binary protocol.
        mock_srv = Path(self.tmp) / "mock_probe.py"
        mock_srv.write_text(
            "import struct, sys\n"
            "out = sys.stdout.buffer\n"
            "inp = sys.stdin.buffer\n"
            "out.write(b'early log line\\n' + b'DOA4PRB1')\n"
            "out.flush()\n"
            "while True:\n"
            "    hdr = inp.read(8)\n"
            "    if len(hdr) < 8: break\n"
            "    op, ln = struct.unpack('<II', hdr)\n"
            "    if op == 0: break\n"
            "    body = inp.read(ln)\n"
            "    if op == 1:\n"
            "        rep = b'SKEL:' + body\n"
            "    elif op == 2:\n"
            "        rep = b'PAL:' + body\n"
            "    else:\n"
            "        out.write(struct.pack('<II', 1, 3) + b'bad'); out.flush(); continue\n"
            "    out.write(struct.pack('<II', 0, len(rep)) + rep)\n"
            "    out.flush()\n",
            encoding="utf-8",
        )
        # Launch via a tiny wrapper script/bat or monkeypatch Popen cmd to use sys.executable.
        orig_popen = probe_client.subprocess.Popen

        def fake_popen(cmd, **kw):
            # cmd = [exe, "--costume-probe-server", "--game-root", game_root]
            return orig_popen([sys.executable, str(mock_srv), *cmd[1:]], **kw)

        probe_client.subprocess.Popen = fake_popen
        try:
            client = probe_client.ProbeClient(str(mock_srv), self.tmp)
            try:
                self.assertEqual(client.skeleton_batch(b"abc"), b"SKEL:abc")
                self.assertEqual(client.palette_batch(b"xyz"), b"PAL:xyz")
                # Force unexpected server death and verify transparent auto-restart.
                client._proc.kill()
                client._proc.wait(timeout=5)
                self.assertEqual(client.palette_batch(b"123"), b"PAL:123")
            finally:
                client.close()
        finally:
            probe_client.subprocess.Popen = orig_popen

    def test_resolve_probe_exe_env_and_sibling(self):
        from tools.doa2u_importer import probe_client

        exe_name = "dead_or_alive_4.exe" if os.name == "nt" else "dead_or_alive_4"
        game_dir = Path(self.tmp) / "install"
        engine_dir = game_dir / "doa2u" / "engine"
        engine_dir.mkdir(parents=True)
        exe_file = game_dir / exe_name
        exe_file.write_bytes(b"stub")

        prev = os.environ.pop("DOA4_COSTUME_PROBE_EXE", None)
        try:
            got = probe_client.resolve_probe_exe(engine_dir=str(engine_dir))
            self.assertEqual(os.path.normcase(got), os.path.normcase(str(exe_file.resolve())))
            os.environ["DOA4_COSTUME_PROBE_EXE"] = str(exe_file)
            self.assertEqual(
                os.path.normcase(probe_client.resolve_probe_exe()),
                os.path.normcase(str(exe_file.resolve())),
            )
            os.environ["DOA4_COSTUME_PROBE_EXE"] = str(game_dir / "missing_exe")
            with self.assertRaises(probe_client.ProbeError):
                probe_client.resolve_probe_exe()
        finally:
            if prev is None:
                os.environ.pop("DOA4_COSTUME_PROBE_EXE", None)
            else:
                os.environ["DOA4_COSTUME_PROBE_EXE"] = prev

    def test_skip_binding_probe_and_lean_hooks(self):
        from tools.doa2u_importer import fast_runtime

        exec_calls = []
        verify_calls = []
        expected_calls = []

        class FakeMachine:
            pass

        def orig_execute(cmd, log):
            exec_calls.append((list(map(str, cmd)), str(log)))

        def orig_afs():
            raise ValueError("missing DOA4CharacterEditor.exe")

        def orig_helper(name, profile):
            raise ValueError("missing helper " + name)

        def orig_expected(data):
            expected_calls.append(data)
            return b"orig", 1, 1

        def orig_verify(pair):
            verify_calls.append(pair)

        def orig_digest(path):
            return hashlib.sha256(Path(path).read_bytes()).hexdigest()

        fake_probe = Path(self.tmp) / "fake_doa4.exe"
        fake_probe.write_bytes(b"fake-exe")

        cli_mod = types.SimpleNamespace(
            execute=orig_execute,
            source_inspection=lambda *a, **kw: None,
            build=lambda *a, **kw: None,
            digest=orig_digest,
            verify=orig_verify,
        )
        gv_mod = types.SimpleNamespace(identify=lambda root: {"key": "rev1"}, helper=orig_helper)
        nb_mod = types.SimpleNamespace(expected=orig_expected)
        ep_mod = types.SimpleNamespace(afs_command=orig_afs)
        mods = {
            "doa2u_native": types.SimpleNamespace(Machine=FakeMachine),
            "tools.doa2u_resources.cli": cli_mod,
            "tools.editor_paths": ep_mod,
            "prepare_doa2u_conversion": types.SimpleNamespace(
                subprocess=types.SimpleNamespace(run=lambda *a, **kw: None)
            ),
            "prepare_doa2u_arm_skeleton": types.SimpleNamespace(main=lambda: None),
            "tools.character_editor_app.game_version": gv_mod,
            "tools.doa2u_resources.native_binding": nb_mod,
        }

        handle = fast_runtime.install_runtime_hooks(
            None, modules=mods, probe_exe=str(fake_probe), skip_binding_probe=True
        )
        try:
            # Lean afs_command & helper work without legacy binaries on disk.
            self.assertEqual(ep_mod.afs_command(), ["DOA4CharacterEditor.exe"])
            self.assertEqual(gv_mod.helper("doa4_costume_probe.exe", {"key": "rev1"}), fake_probe.resolve())
            self.assertEqual(nb_mod.expected(b"dummy"), (b"", 0, 0))
            self.assertEqual(expected_calls, [])
            cli_mod.verify(Path(self.tmp))
            self.assertEqual(verify_calls, [])
            # Binding probe execute is skipped and writes RESULT failures=0.
            log = Path(self.tmp) / "resource-native.log"
            cli_mod.execute([str(fake_probe), self.tmp, self.tmp, self.tmp], log)
            self.assertIn("RESULT failures=0", log.read_text(encoding="utf-8"))
            self.assertEqual(exec_calls, [])
        finally:
            handle.restore()
        self.assertIs(nb_mod.expected, orig_expected)
        self.assertIs(cli_mod.verify, orig_verify)
        self.assertIs(gv_mod.helper, orig_helper)
        self.assertIs(ep_mod.afs_command, orig_afs)

    @unittest.skipUnless(_HAS_NUMPY, "NumPy required for fast_decode_doa2u test")
    def test_fast_decode_doa2u_xpr_and_cat(self):
        import numpy as np
        from tools.doa2u_importer import fast_runtime

        # Synthesize an encrypted XPR and CAT using the exact MT19937 keystream and verify round-trip.
        key = 0x12345678
        state = np.empty(624, dtype=np.uint32)
        s = key
        state[0] = s
        for i in range(1, 624):
            s = (1812433253 * (s ^ (s >> 30)) + i) & 0xFFFFFFFF
            state[i] = s
        bg = np.random.MT19937()
        bg.state = {"bit_generator": "MT19937", "state": {"key": state, "pos": 624}, "has_gauss": 0, "cached_gaussian": 0.0}
        ks = np.random.Generator(bg).integers(0, 0x100000000, size=16, dtype=np.uint32) + np.uint32(0x31415926)

        plain_body = np.arange(16, dtype="<u4") * np.uint32(0x01020304)
        enc_body = (plain_body ^ ks).tobytes()

        # XPR: [magic^key, total_len=12+64, hdr2=0] + enc_body
        enc_xpr = struct.pack("<3I", 0x30525058 ^ key, 12 + 64, 0) + enc_body
        dec_xpr = fast_runtime.fast_decode_doa2u(enc_xpr, "xpr")
        self.assertEqual(dec_xpr, struct.pack("<3I", 0x30525058, 12 + 64, 0) + plain_body.tobytes())
        # Already-decoded XPR returns unchanged.
        self.assertEqual(fast_runtime.fast_decode_doa2u(dec_xpr, "xpr"), dec_xpr)

        # CAT: [0x20^key, 0, 0, 0, byte_len=64] + enc_body
        enc_cat = struct.pack("<5I", 0x20 ^ key, 0, 0, 0, 64) + enc_body
        dec_cat = fast_runtime.fast_decode_doa2u(enc_cat, "cat")
        self.assertEqual(dec_cat, struct.pack("<5I", 0x20, 0, 0, 0, 64) + plain_body.tobytes())
        self.assertEqual(fast_runtime.fast_decode_doa2u(dec_cat, "cat"), dec_cat)

    def test_free_ram_linux_meminfo_and_engine_python(self):
        from tools.doa2u_importer import convert

        meminfo = os.path.join(self.tmp, "meminfo")
        _put(meminfo, b"MemTotal:       32000000 kB\nMemFree:         2000000 kB\nMemAvailable:   16000000 kB\n")
        self.assertEqual(convert._free_ram_linux(meminfo), 16000000 * 1024)

        _put(meminfo, b"MemTotal:       32000000 kB\nMemFree:         2000000 kB\nCached:          3000000 kB\nBuffers:          500000 kB\n")
        self.assertEqual(convert._free_ram_linux(meminfo), 5500000 * 1024)

        _put(meminfo, b"SwapTotal: 0 kB\n")
        with self.assertRaises(OSError):
            convert._free_ram_linux(meminfo)

    def test_fast_engine_fingerprint_with_importer_json_and_stat_cache(self):
        from tools.doa2u_importer import reuse

        doa2u_root = os.path.join(self.tmp, "doa2u")
        engine = os.path.join(doa2u_root, "engine")
        internal = os.path.join(engine, "_internal")
        _put(os.path.join(internal, "package.json"), b'{"v":1}')
        _put(os.path.join(internal, "engine.zip"), b"ZIPDATA")
        _put(os.path.join(internal, "data", "model-template.tpr"), b"TPL1")
        _put(os.path.join(internal, "python", "big_static.bin"), b"X" * 1024)
        _put(os.path.join(doa2u_root, "importer.json"), json.dumps({"content_id": "a" * 64}).encode("utf-8"))

        hashed = []
        orig_sha = reuse._sha256
        try:
            def spy(p):
                hashed.append(os.path.basename(p))
                return orig_sha(p)
            reuse._sha256 = spy
            fp1 = reuse.engine_fingerprint(engine)
        finally:
            reuse._sha256 = orig_sha
        self.assertNotIn("big_static.bin", hashed)
        self.assertIn("engine.zip", hashed)
        self.assertIn("model-template.tpr", hashed)
        _put(os.path.join(internal, "data", "model-template.tpr"), b"TPL2")
        self.assertNotEqual(reuse.engine_fingerprint(engine), fp1)

        xbe = os.path.join(self.tmp, "DOA2.xbe")
        gdir = os.path.join(self.tmp, "game")
        adir = os.path.join(self.tmp, "afs")
        _put(xbe, b"XBE")
        for f in ("default.xex", "chrone.afs", "chrtwo.afs", "chrthree.afs"):
            _put(os.path.join(gdir, f), f.encode())
        for f in ("datadvd.afs", "datahdd.afs", "datahdd2.afs"):
            _put(os.path.join(adir, f), f.encode())
        cache_file = os.path.join(self.tmp, ".pin-cache.json")
        pins1 = reuse.input_pins(xbe, gdir, adir, stat_cache_path=cache_file)
        calls = []
        try:
            reuse._sha256 = lambda p: (calls.append(p), orig_sha(p))[1]
            pins2 = reuse.input_pins(xbe, gdir, adir, stat_cache_path=cache_file)
            self.assertEqual(pins1, pins2)
            self.assertEqual(calls, [])
            _put(xbe, b"XBE_MODIFIED")
            pins3 = reuse.input_pins(xbe, gdir, adir, stat_cache_path=cache_file)
            self.assertNotEqual(pins3["xbe"], pins1["xbe"])
            self.assertEqual(len(calls), 1)
        finally:
            reuse._sha256 = orig_sha

    def test_store_is_empty(self):
        from tools.doa2u_importer import reuse

        root = os.path.join(self.tmp, "empty_store")
        st = reuse.Store(root)
        self.assertTrue(st.is_empty())
        os.makedirs(os.path.join(root, "not-a-key"))
        self.assertTrue(st.is_empty())
        os.makedirs(os.path.join(root, "b" * 64))
        self.assertFalse(st.is_empty())

    def test_fast_object_info_and_doa4_xpr_cache_and_binding_skip_hooks(self):
        import math
        from pathlib import Path
        import numpy as np
        from tools.doa2u_importer import fast_runtime

        class FakeReader:
            def __init__(self, data):
                self.data = data

            def children(self, off):
                return [144]

        def put(buf, off, val):
            struct.pack_into(">I", buf, off, val)

        def section(template, subs, hdr):
            return bytearray(template[:hdr]) + b"".join(subs)

        def ref_object_info(template, index, vertices, draws, indices, pass_classes=None):
            r = FakeReader(template)
            first = r.children(0)[0]
            subtemplate = template[first : first + 80]

            def bounds(b, offset, points):
                lo = [min(p[k] for p in points) for k in range(3)]
                hi = [max(p[k] for p in points) for k in range(3)]
                center = [(a + c) * 0.5 for a, c in zip(lo, hi)]
                ext = [(c - a) * 0.5 for a, c in zip(lo, hi)]
                radius = max(math.sqrt(sum((p[k] - center[k]) ** 2 for k in range(3))) for p in points)
                struct.pack_into(">12f", b, offset, *center, radius, *center, 1.0, *ext, 0.0)

            subs = []
            for i, (start, count, _) in enumerate(draws):
                sub = bytearray(subtemplate)
                put(sub, 4, i)
                if pass_classes is not None:
                    assert pass_classes[i] in (2, 8)
                    put(sub, 8, pass_classes[i])
                    put(sub, 16, 0)
                bounds(sub, 32, [vertices[j] for j in indices[start : start + count]])
                subs.append(sub)
            out = section(template, subs, 144)
            put(out, 52, index)
            bounds(out, 96, vertices)
            if pass_classes is not None:
                assert len(pass_classes) == len(draws)
                put(out, 0x48, 0)
                put(out, 0x4C, sum(set(pass_classes)))
                put(out, 0x50, 0)
            return out

        xpr_init_calls = []

        class FakeDoa4Xpr:
            def __init__(self, data, geometry=True):
                xpr_init_calls.append((len(data), geometry))
                self.data = bytes(data)
                self.payload = 64
                self.entries = ["e0"]
                self.meshes = ["m0"] if geometry else []

        rw_mod = types.SimpleNamespace(Reader=FakeReader, put=put, section=section, object_info=ref_object_info)
        f4_mod = types.SimpleNamespace(strip_faces=lambda idx: [], Xpr=FakeDoa4Xpr)
        mods = {
            "doa2u_native": types.SimpleNamespace(Machine=lambda: None),
            "tools.doa2u_resources.cli": types.SimpleNamespace(
                execute=lambda cmd, log: None,
                source_inspection=lambda spec, out, logs: None,
                build=lambda spec, out, validation="full": None,
            ),
            "tools.editor_paths": types.SimpleNamespace(afs_command=lambda: ["DOA4CharacterEditor.exe"]),
            "prepare_doa2u_conversion": types.SimpleNamespace(subprocess=types.SimpleNamespace(run=lambda *a, **kw: None)),
            "prepare_doa2u_arm_skeleton": types.SimpleNamespace(main=lambda: None),
            "tools.doa4_resources.formats": f4_mod,
            "doa3_resource_writer": rw_mod,
        }

        handle = fast_runtime.install_runtime_hooks(modules=mods, skip_binding_probe=True)
        try:
            # 1. fast_object_info matches reference bytes bit-for-bit.
            tpl = bytes(range(224))
            verts = [(0.125, -0.375, 1.25), (-0.75, 0.5, -0.125), (0.3333333, 0.7777777, -0.9999991), (1.1, -2.2, 3.3)]
            draws = [(0, 3, 0), (1, 3, 1)]
            indices = [0, 1, 2, 3]
            self.assertEqual(
                bytes(rw_mod.object_info(tpl, 7, verts, draws, indices, pass_classes=None)),
                bytes(ref_object_info(tpl, 7, verts, draws, indices, pass_classes=None)),
            )
            self.assertEqual(
                bytes(rw_mod.object_info(tpl, 9, verts, draws, indices, pass_classes=[2, 8])),
                bytes(ref_object_info(tpl, 9, verts, draws, indices, pass_classes=[2, 8])),
            )
            verts_np = np.array(verts, dtype=np.float32)
            self.assertEqual(
                bytes(rw_mod.object_info(tpl, 9, verts_np, draws, indices, pass_classes=[2, 8])),
                bytes(ref_object_info(tpl, 9, verts_np, draws, indices, pass_classes=[2, 8])),
            )

            # 2. fast_doa4_xpr_init caches by content+geometry and isolates list mutations.
            a = FakeDoa4Xpr(b"XPR2DATA", geometry=True)
            b = FakeDoa4Xpr(b"XPR2DATA", geometry=True)
            c = FakeDoa4Xpr(b"XPR2DATA", geometry=False)
            self.assertEqual(len(xpr_init_calls), 2)
            a.entries.append("mutated")
            self.assertEqual(b.entries, ["e0"])
            self.assertEqual(c.meshes, [])

            # 3. fast_json_dumps is scoped strictly inside cli.build() (untouched outside).
            self.assertIn("\n", json.dumps({"a": 1}, indent=2))
            seen_inside = []

            def fake_build(spec, out, validation="full"):
                seen_inside.append(json.dumps({"a": 1}, indent=2))
                seen_inside.append(json.dumps({"b": 1, "a": 2}, indent=2, sort_keys=True))

            orig_cli_build_ref = mods["tools.doa2u_resources.cli"].build
            # Invoke via installed fast_build wrapper by re-installing with fake_build.
            handle.restore()
            mods["tools.doa2u_resources.cli"].build = fake_build
            handle = fast_runtime.install_runtime_hooks(modules=mods, skip_binding_probe=True)
            mods["tools.doa2u_resources.cli"].build({}, self.tmp)
            self.assertEqual(seen_inside[0], '{"a":1}')
            self.assertIn("\n", seen_inside[1])
            self.assertIn("\n", json.dumps({"a": 1}, indent=2))
        finally:
            handle.restore()

        # Restored cleanly.
        self.assertIn("\n", json.dumps({"a": 1}, indent=2))
        self.assertIs(rw_mod.object_info, ref_object_info)

    def test_probe_client_bounds_stderr_and_timeouts(self):
        from pathlib import Path
        from tools.doa2u_importer import probe_client

        # Helper script simulating a probe server with heavy stderr, oversized reply, or hang.
        script = Path(self.tmp) / "fake_probe.py"
        script.write_text(
            "import os, struct, sys, time\n"
            "mode = os.environ.get('FAKE_PROBE_MODE', 'ok')\n"
            "if mode == 'heavy_stderr':\n"
            "    sys.stderr.buffer.write(b'E' * 200000 + b'\\n')\n"
            "    sys.stderr.buffer.flush()\n"
            "    sys.stdout.buffer.write(b'DOA4PRB1')\n"
            "    sys.stdout.buffer.flush()\n"
            "    hdr = sys.stdin.buffer.read(8)\n"
            "    op, n = struct.unpack('<II', hdr)\n"
            "    if n: sys.stdin.buffer.read(n)\n"
            "    sys.stdout.buffer.write(struct.pack('<II', 0, 0))\n"
            "    sys.stdout.buffer.flush()\n"
            "elif mode == 'oversized':\n"
            "    sys.stdout.buffer.write(b'DOA4PRB1')\n"
            "    sys.stdout.buffer.flush()\n"
            "    hdr = sys.stdin.buffer.read(8)\n"
            "    op, n = struct.unpack('<II', hdr)\n"
            "    if n: sys.stdin.buffer.read(n)\n"
            "    sys.stdout.buffer.write(struct.pack('<II', 0, 200 * 1024 * 1024))\n"
            "    sys.stdout.buffer.flush()\n"
            "elif mode == 'hang_start':\n"
            "    time.sleep(30)\n",
            encoding="utf-8",
        )
        # Launch using python as exe via monkeypatching Popen cmd to [sys.executable, script].
        orig_popen = probe_client.subprocess.Popen

        def fake_popen(cmd, **kw):
            return orig_popen([sys.executable, str(script)], **kw)

        with mock.patch.object(probe_client.subprocess, "Popen", side_effect=fake_popen):
            with mock.patch.dict(os.environ, {"FAKE_PROBE_MODE": "heavy_stderr"}):
                c = probe_client.ProbeClient(str(script), self.tmp, start_timeout=5.0, rpc_timeout=5.0)
                try:
                    self.assertEqual(c.palette_batch(b""), b"")
                finally:
                    c.close()

            with mock.patch.dict(os.environ, {"FAKE_PROBE_MODE": "oversized"}):
                c = probe_client.ProbeClient(str(script), self.tmp, start_timeout=5.0, rpc_timeout=5.0)
                try:
                    with self.assertRaisesRegex(probe_client.ProbeError, "exceeds limit"):
                        c.palette_batch(b"")
                finally:
                    c.close()

            with mock.patch.dict(os.environ, {"FAKE_PROBE_MODE": "hang_start"}):
                c = probe_client.ProbeClient(str(script), self.tmp, start_timeout=0.3, rpc_timeout=5.0)
                try:
                    with self.assertRaisesRegex(probe_client.ProbeError, "timed out"):
                        c.palette_batch(b"")
                finally:
                    c.close()

    def test_strip_postbuild_verify_matches_and_falls_back(self):
        from tools.doa2u_importer import fast_runtime

        sample = (
            "def main():\n"
            "    converted = rebuild()\n"
            "    parsed = Xpr(converted)\n"
            "    cc = make_cat()\n"
            "    canonical = lambda f: f\n"
            "    bank = MorphBank(cc, parsed)\n"
            "    target_asset = 'aya05'\n"
            "    write_out(converted, cc)\n"
            "    fixtures = out / 'binding'\n"
            "    (fixtures / 'converted-morph-acquire.bin').write_bytes(b'')\n"
            "    report = dict(ok=True)\n"
            "    return len(bank.channels)\n"
        )
        stripped = fast_runtime.strip_postbuild_verify(sample)
        self.assertNotIn("Xpr(converted)", stripped)
        self.assertNotIn("MorphBank", stripped)
        self.assertNotIn("converted-morph-acquire.bin", stripped)
        self.assertIn("write_out(converted, cc)", stripped)
        self.assertIn("report = dict(ok=True)", stripped)
        # Non-matching source returns unchanged.
        other = "def main():\n    return 42\n"
        self.assertEqual(fast_runtime.strip_postbuild_verify(other), other)

    def test_bootstrap_supports_posix_bin_python3_layout(self):
        from pathlib import Path
        from tools.doa2u_importer import batch_worker, pivot_worker
        from tools.doa3_importer import doa3_worker

        internal = Path(self.tmp) / "engine" / "_internal"
        _put(str(internal / "engine.zip"), b"PK\x05\x06" + b"\x00" * 18)
        _put(str(internal / "worker.py"), b"# stub\n")
        fake_py = internal / "python" / "bin" / "python3"
        _put(str(fake_py), b"#!/bin/sh\n")

        orig_path = sys.path[:]
        orig_bundle = os.environ.get("DOA4_EDITOR_BUNDLE")
        try:
            os.environ.pop("DOA4_EDITOR_BUNDLE", None)
            with mock.patch.object(sys, "executable", str(fake_py)):
                got_int, got_zip = batch_worker._bootstrap_internal(pivot_worker)
                self.assertEqual(got_int, internal.resolve())
                self.assertEqual(got_zip, (internal / "engine.zip").resolve())
                os.environ.pop("DOA4_EDITOR_BUNDLE", None)
                got_d3 = doa3_worker._bootstrap()
                self.assertEqual(got_d3, internal.resolve())
        finally:
            sys.path[:] = orig_path
            if orig_bundle is None:
                os.environ.pop("DOA4_EDITOR_BUNDLE", None)
            else:
                os.environ["DOA4_EDITOR_BUNDLE"] = orig_bundle


if __name__ == "__main__":
    unittest.main(verbosity=2)
