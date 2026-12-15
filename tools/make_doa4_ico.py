#!/usr/bin/env python3
"""Builds assets/doa4.ico (and optionally a high-res PNG) from assets/doa4_icon.svg.

Original vector artwork only: no game files or copyrighted assets are read or copied.
Standard library only (uses headless Edge/Chrome to rasterize the SVG onto RGBA canvases
at exact pixel sizes, then packs the 10 PNG frames into a standard Windows ICO file).

Usage:
  python tools/make_doa4_ico.py                      writes assets/doa4.ico
  python tools/make_doa4_ico.py --png out.png        also writes a 512x512 RGBA PNG
  python tools/make_doa4_ico.py --verify             validates assets/doa4.ico structure
"""
import argparse
import base64
import json
import os
import re
import shutil
import struct
import subprocess
import sys
import tempfile
import zlib
from pathlib import Path

sys.dont_write_bytecode = True

ROOT = Path(__file__).resolve().parent.parent
SVG_PATH = ROOT / "assets" / "doa4_icon.svg"
ICO_PATH = ROOT / "assets" / "doa4.ico"
ICO_SIZES = (16, 20, 24, 32, 40, 48, 64, 96, 128, 256)


def find_browser():
    candidates = [
        r"C:\Program Files (x86)\Microsoft\Edge\Application\msedge.exe",
        r"C:\Program Files\Microsoft\Edge\Application\msedge.exe",
        r"C:\Program Files\Google\Chrome\Application\chrome.exe",
        r"C:\Program Files (x86)\Google\Chrome\Application\chrome.exe",
    ]
    for path in candidates:
        if os.path.isfile(path):
            return path
    for name in ("msedge", "google-chrome", "chromium", "chromium-browser", "chrome"):
        found = shutil.which(name)
        if found:
            return found
    raise RuntimeError("No Chromium/Edge browser found to rasterize SVG")


def parse_png_info(data):
    if data[:8] != b"\x89PNG\r\n\x1a\n":
        raise ValueError("not a PNG")
    pos = 8
    width = height = bit_depth = color_type = None
    idat = bytearray()
    while pos < len(data):
        length = struct.unpack_from(">I", data, pos)[0]
        ctype = data[pos + 4 : pos + 8]
        chunk = data[pos + 8 : pos + 8 + length]
        pos += 12 + length
        if ctype == b"IHDR":
            width, height, bit_depth, color_type, comp, filt, interlace = struct.unpack(">IIBBBBB", chunk)
            if comp != 0 or filt != 0 or interlace != 0:
                raise ValueError(f"unexpected PNG flags: comp={comp} filt={filt} interlace={interlace}")
        elif ctype == b"IDAT":
            idat.extend(chunk)
        elif ctype == b"IEND":
            break
    if width is None:
        raise ValueError("PNG missing IHDR")
    # Reconstruct top-left corner and center pixel RGBA to verify transparency & content.
    if bit_depth != 8 or color_type != 6:
        raise ValueError(f"expected 8-bit RGBA PNG, got bit_depth={bit_depth} color_type={color_type}")
    raw = zlib.decompress(bytes(idat))
    stride = width * 4
    rows = []
    for y in range(height):
        row_start = y * (stride + 1)
        f = raw[row_start]
        src = bytearray(raw[row_start + 1 : row_start + 1 + stride])
        prev = rows[y - 1] if y > 0 else bytes(stride)
        if f == 0:
            pass
        elif f == 1:
            for i in range(4, stride):
                src[i] = (src[i] + src[i - 4]) & 0xFF
        elif f == 2:
            for i in range(stride):
                src[i] = (src[i] + prev[i]) & 0xFF
        elif f == 3:
            for i in range(stride):
                left = src[i - 4] if i >= 4 else 0
                src[i] = (src[i] + ((left + prev[i]) >> 1)) & 0xFF
        elif f == 4:
            for i in range(stride):
                a = src[i - 4] if i >= 4 else 0
                b = prev[i]
                c = prev[i - 4] if i >= 4 else 0
                p = a + b - c
                pa, pb, pc = abs(p - a), abs(p - b), abs(p - c)
                pr = a if (pa <= pb and pa <= pc) else (b if pb <= pc else c)
                src[i] = (src[i] + pr) & 0xFF
        else:
            raise ValueError(f"unknown PNG filter {f}")
        rows.append(bytes(src))
    tl = tuple(rows[0][0:4])
    cx = (width // 2) * 4
    center = tuple(rows[height // 2][cx : cx + 4])
    return width, height, bit_depth, color_type, tl, center


def rasterize_svg(svg_bytes, sizes):
    browser = find_browser()
    svg_b64 = base64.b64encode(svg_bytes).decode("ascii")
    sizes_json = json.dumps(list(sizes))
    html = f"""<!DOCTYPE html>
<html><head><meta charset="utf-8"></head><body>
<pre id="out">PENDING</pre>
<script>
(async () => {{
  const sizes = {sizes_json};
  const img = new Image();
  img.src = "data:image/svg+xml;base64,{svg_b64}";
  await new Promise((resolve, reject) => {{
    img.onload = resolve;
    img.onerror = (e) => reject(new Error("SVG load failed"));
  }});
  const result = {{}};
  for (const s of sizes) {{
    const c = document.createElement("canvas");
    c.width = s;
    c.height = s;
    const ctx = c.getContext("2d");
    ctx.clearRect(0, 0, s, s);
    ctx.imageSmoothingEnabled = true;
    ctx.imageSmoothingQuality = "high";
    ctx.drawImage(img, 0, 0, s, s);
    const url = c.toDataURL("image/png");
    result[String(s)] = url.split(",")[1];
  }}
  document.getElementById("out").textContent = "OK:" + JSON.stringify(result);
}})().catch(err => {{
  document.getElementById("out").textContent = "ERR:" + String(err);
}});
</script>
</body></html>
"""
    with tempfile.TemporaryDirectory(prefix="doa4_ico_") as td:
        html_path = Path(td) / "render.html"
        profile_dir = Path(td) / "profile"
        html_path.write_text(html, encoding="utf-8")
        cmd = [
            browser,
            "--headless=new",
            "--disable-gpu",
            "--no-sandbox",
            "--allow-file-access-from-files",
            f"--user-data-dir={profile_dir}",
            "--virtual-time-budget=5000",
            "--dump-dom",
            html_path.as_uri(),
        ]
        proc = subprocess.run(cmd, capture_output=True, text=True, timeout=30)
        if proc.returncode != 0:
            raise RuntimeError(f"browser failed ({proc.returncode}): {proc.stderr.strip()}")
        m = re.search(r'<pre id="out">(.*?)</pre>', proc.stdout, re.S)
        if not m:
            raise RuntimeError("renderer output element not found in DOM dump")
        payload = m.group(1)
        if not payload.startswith("OK:"):
            raise RuntimeError(f"renderer error: {payload[:400]}")
        raw_map = json.loads(payload[3:])
        pngs = {}
        for s in sizes:
            data = base64.b64decode(raw_map[str(s)])
            w, h, bpp, ctype, tl, center = parse_png_info(data)
            if (w, h) != (s, s):
                raise ValueError(f"size {s}: got {w}x{h}")
            if tl[3] != 0:
                raise ValueError(f"size {s}: top-left corner is not transparent (RGBA={tl})")
            if center[3] != 255:
                raise ValueError(f"size {s}: center pixel is not opaque (RGBA={center})")
            pngs[s] = data
        return pngs


def pack_ico(png_map, sizes=ICO_SIZES):
    header = struct.pack("<HHH", 0, 1, len(sizes))
    offset = 6 + 16 * len(sizes)
    entries = bytearray()
    payload = bytearray()
    for s in sizes:
        png = png_map[s]
        w_byte = 0 if s == 256 else s
        h_byte = 0 if s == 256 else s
        entries.extend(struct.pack("<BBBBHHII", w_byte, h_byte, 0, 0, 1, 32, len(png), offset))
        payload.extend(png)
        offset += len(png)
    ico_bytes = bytes(header) + bytes(entries) + bytes(payload)
    verify_ico_bytes(ico_bytes, expected_sizes=sizes)
    return ico_bytes


def verify_ico_bytes(data, expected_sizes=ICO_SIZES):
    if len(data) < 6:
        raise ValueError("ICO too small")
    reserved, typ, count = struct.unpack_from("<HHH", data, 0)
    if (reserved, typ) != (0, 1):
        raise ValueError(f"invalid ICO header: reserved={reserved} type={typ}")
    if count != len(expected_sizes):
        raise ValueError(f"expected {len(expected_sizes)} entries, got {count}")
    seen = []
    for i in range(count):
        w, h, colors, res, planes, bpp, size, offset = struct.unpack_from("<BBBBHHII", data, 6 + i * 16)
        w = 256 if w == 0 else w
        h = 256 if h == 0 else h
        if offset + size > len(data):
            raise ValueError(f"entry {i} out of bounds")
        png = data[offset : offset + size]
        pw, ph, _, ctype, tl, center = parse_png_info(png)
        if (w, h) != (pw, ph) or bpp != 32 or ctype != 6:
            raise ValueError(f"entry {i}: mismatch dir={w}x{h} bpp={bpp} vs png={pw}x{ph} ctype={ctype}")
        if tl[3] != 0 or center[3] != 255:
            raise ValueError(f"entry {i} ({w}x{h}): unexpected alpha tl={tl} center={center}")
        seen.append(w)
    if tuple(seen) != tuple(expected_sizes):
        raise ValueError(f"ICO sizes {seen} != expected {list(expected_sizes)}")
    return seen


def write_atomic(path, data):
    path = Path(path)
    path.parent.mkdir(parents=True, exist_ok=True)
    tmp = path.with_suffix(path.suffix + ".tmp")
    tmp.write_bytes(data)
    os.replace(tmp, path)


def main(argv=None):
    ap = argparse.ArgumentParser(description="Generate assets/doa4.ico from assets/doa4_icon.svg")
    ap.add_argument("--svg", type=Path, default=SVG_PATH)
    ap.add_argument("--ico", type=Path, default=ICO_PATH)
    ap.add_argument("--png", type=Path, help="optional standalone PNG export path (e.g. for Discord)")
    ap.add_argument("--png-size", type=int, default=512, help="size in px for --png (default: 512)")
    ap.add_argument("--verify", action="store_true", help="validate existing --ico without rebuilding")
    args = ap.parse_args(argv)

    if args.verify:
        data = args.ico.read_bytes()
        sizes = verify_ico_bytes(data)
        print(f"OK: {args.ico} ({len(data)} bytes, {len(sizes)} RGBA PNG frames: {sizes})")
        return 0

    svg_bytes = args.svg.read_bytes()
    sizes = list(ICO_SIZES)
    if args.png and args.png_size not in sizes:
        sizes.append(args.png_size)

    pngs = rasterize_svg(svg_bytes, sizes)
    ico_bytes = pack_ico(pngs, ICO_SIZES)
    write_atomic(args.ico, ico_bytes)
    print(f"wrote {args.ico} ({len(ico_bytes)} bytes, {len(ICO_SIZES)} RGBA PNG frames)")

    if args.png:
        png_bytes = pngs[args.png_size]
        write_atomic(args.png, png_bytes)
        print(f"wrote {args.png} ({len(png_bytes)} bytes, {args.png_size}x{args.png_size} RGBA)")
    return 0


if __name__ == "__main__":
    sys.exit(main())
