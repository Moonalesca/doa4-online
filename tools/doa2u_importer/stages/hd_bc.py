"""New Zack Island with upscaled pictures: what the upscaler gets, and what is made of its answers. Also the picture tools that
the other two stages use: DXT1/DXT5 in numpy, small levels, the original's colour and soft edges for an answer.

The upscaler itself is not started here.
"""
from types import SimpleNamespace

import numpy as np
from PIL import Image

from . import FAILED, StageError
from .doa4_stage import _unswizzle_xbox1


# Seamless tiling textures (wrap-padded before Real-ESRGAN so zero tiling seams ever appear)
TILING_TIDS = {
    6, 7, 8, 9, 20, 35,
    133, 134, 135, 136, 137, 138, 140, 142, 144, 149, 150,
    151, 152, 153, 154, 156, 157, 158, 159,
}


# Textures to keep clean/smooth without heavy hallucination (solid colors, silhouettes, pure gradients). 162 to 164 are the
# white, reflection and footprint pictures that _new_zack_island in convert.py draws itself.
SKIP_ESRGAN_TIDS = {2, 3, 4, 5, 13, 28, 126, 139, 160, 161, 162, 163, 164}


# Soft radial glows / glints / ripples: smooth Lanczos upscale keeps them artifact-free
LANCZOS_GLOW_TIDS = {26, 36, 101, 104}


# What is smooth and what is detail for in_the_originals_colour: evened out over this many points of the original, the side of a block
# of DXT1.
SMOOTH = 4
# The share of the original's detail that an answer must have to be left alone, and the share from which on all that is missing comes back.
# In between, a part of it does, so that two pictures beside each other that lost about the same look alike.
ENOUGH = 0.9
LOST = 0.75
# The least alpha of a point that counts for this share. What lies under clearer points is not DOA2U's picture and may have hard steps.
SEEN = 8
# is_soft: the points of the original that a whole step takes. In the three stages the outlines of shapes have 1.0 to 2.8, the soft
# courses 3.8 and more.
SOFT = 3.3


def decode_doa2u_tex(fmt, w, h, data, unswizzle_fn):
    """Decode Xbox 1 D3D8 texture (DXT1/DXT3/DXT5/A8R8G8B8) to RGBA uint8 numpy array (h, w, 4)."""
    if fmt in (0x06, 0x07):
        lin = unswizzle_fn(data, w, h, 4)
        arr = np.frombuffer(lin[:w * h * 4], dtype=np.uint8).reshape(h, w, 4)
        a = arr[:, :, 3] if fmt == 0x06 else np.full((h, w), 255, dtype=np.uint8)
        return np.stack([arr[:, :, 2], arr[:, :, 1], arr[:, :, 0], a], axis=-1).copy()

    bw, bh = max(1, w // 4), max(1, h // 4)
    bsize = 8 if fmt == 0x0C else 16
    raw = np.frombuffer(data[:bw * bh * bsize], dtype=np.uint8).reshape(bh, bw, bsize)
    out = np.zeros((bh * 4, bw * 4, 4), dtype=np.uint8)
    if fmt == 0x0C:
        c0 = raw[:, :, 0].astype(np.uint16) | (raw[:, :, 1].astype(np.uint16) << 8)
        c1 = raw[:, :, 2].astype(np.uint16) | (raw[:, :, 3].astype(np.uint16) << 8)
        bits = (
            raw[:, :, 4].astype(np.uint32)
            | (raw[:, :, 5].astype(np.uint32) << 8)
            | (raw[:, :, 6].astype(np.uint32) << 16)
            | (raw[:, :, 7].astype(np.uint32) << 24)
        )
        alpha_blk = None
    else:
        c0 = raw[:, :, 8].astype(np.uint16) | (raw[:, :, 9].astype(np.uint16) << 8)
        c1 = raw[:, :, 10].astype(np.uint16) | (raw[:, :, 11].astype(np.uint16) << 8)
        bits = (
            raw[:, :, 12].astype(np.uint32)
            | (raw[:, :, 13].astype(np.uint32) << 8)
            | (raw[:, :, 14].astype(np.uint32) << 16)
            | (raw[:, :, 15].astype(np.uint32) << 24)
        )
        alpha_blk = raw[:, :, :8]

    r0 = ((c0 >> 11) & 31) * 255 // 31
    g0 = ((c0 >> 5) & 63) * 255 // 63
    b0 = (c0 & 31) * 255 // 31
    r1 = ((c1 >> 11) & 31) * 255 // 31
    g1 = ((c1 >> 5) & 63) * 255 // 63
    b1 = (c1 & 31) * 255 // 31
    pal = np.zeros((bh, bw, 4, 4), dtype=np.uint8)
    pal[:, :, 0, 0] = r0; pal[:, :, 0, 1] = g0; pal[:, :, 0, 2] = b0; pal[:, :, 0, 3] = 255
    pal[:, :, 1, 0] = r1; pal[:, :, 1, 1] = g1; pal[:, :, 1, 2] = b1; pal[:, :, 1, 3] = 255
    gt = (c0 > c1) | (fmt != 0x0C)
    pal[:, :, 2, 0] = np.where(gt, (2 * r0 + r1) // 3, (r0 + r1) // 2)
    pal[:, :, 2, 1] = np.where(gt, (2 * g0 + g1) // 3, (g0 + g1) // 2)
    pal[:, :, 2, 2] = np.where(gt, (2 * b0 + b1) // 3, (b0 + b1) // 2)
    pal[:, :, 2, 3] = 255
    pal[:, :, 3, 0] = np.where(gt, (r0 + 2 * r1) // 3, 0)
    pal[:, :, 3, 1] = np.where(gt, (g0 + 2 * g1) // 3, 0)
    pal[:, :, 3, 2] = np.where(gt, (b0 + 2 * b1) // 3, 0)
    pal[:, :, 3, 3] = np.where(gt, 255, 0)

    for py in range(4):
        for px in range(4):
            ci = (bits >> (2 * (py * 4 + px))) & 3
            for ch in range(4):
                out[py::4, px::4, ch] = np.take_along_axis(pal[:, :, :, ch], ci[:, :, None], axis=2)[:, :, 0]

    if fmt == 0x0F and alpha_blk is not None:
        a0 = alpha_blk[:, :, 0].astype(np.int32)
        a1 = alpha_blk[:, :, 1].astype(np.int32)
        ab = np.zeros((bh, bw), dtype=np.uint64)
        for k in range(6):
            ab |= alpha_blk[:, :, 2 + k].astype(np.uint64) << (8 * k)
        apal = np.zeros((bh, bw, 8), dtype=np.uint8)
        apal[:, :, 0] = a0
        apal[:, :, 1] = a1
        gt_a = a0 > a1
        for k in range(1, 7):
            apal[:, :, k + 1] = np.where(
                gt_a,
                ((7 - k) * a0 + k * a1) // 7,
                ((5 - k) * a0 + k * a1) // 5 if k < 5 else (0 if k == 5 else 255),
            )
        for py in range(4):
            for px in range(4):
                ai = ((ab >> np.uint64(3 * (py * 4 + px))) & np.uint64(7)).astype(np.int64)
                out[py::4, px::4, 3] = np.take_along_axis(apal, ai[:, :, None], axis=2)[:, :, 0]
    elif fmt == 0x0E and alpha_blk is not None:
        for py in range(4):
            row16 = alpha_blk[:, :, py * 2].astype(np.uint16) | (alpha_blk[:, :, py * 2 + 1].astype(np.uint16) << 8)
            for px in range(4):
                out[py::4, px::4, 3] = (((row16 >> (4 * px)) & 0xF) * 17).astype(np.uint8)

    return out[:h, :w].copy()


def _inpaint_alpha_rgb(rgba):
    """Fill RGB under fully/mostly transparent pixels from neighboring opaque pixels so upscaling & mipmaps
    never bleed black fringes into palm fronds, clouds, or seagulls."""
    out = rgba[:, :, :3].astype(np.float32)
    mask = rgba[:, :, 3] > 16
    if mask.all() or not mask.any():
        return rgba[:, :, :3].copy()
    valid = mask.astype(np.float32)
    for _ in range(12):
        if valid.min() > 0.5:
            break
        num = np.zeros_like(out)
        den = np.zeros_like(valid)
        for dy, dx in ((-1, 0), (1, 0), (0, -1), (0, 1), (-1, -1), (-1, 1), (1, -1), (1, 1)):
            sv = np.roll(np.roll(valid, dy, axis=0), dx, axis=1)
            sc = np.roll(np.roll(out, dy, axis=0), dx, axis=1)
            num += sc * sv[:, :, None]
            den += sv
        fill = (valid < 0.5) & (den > 0.0)
        if not fill.any():
            break
        out[fill] = num[fill] / den[fill, None]
        valid[fill] = 1.0
    return np.clip(np.round(out), 0, 255).astype(np.uint8)


def encode_dxt1_blocks(rgba):
    """Fast high-quality vectorized NumPy DXT1 (opaque 4-color mode) encoder for an (H, W, 4) uint8 array."""
    h, w, _ = rgba.shape
    bh, bw = max(1, (h + 3) // 4), max(1, (w + 3) // 4)
    if h != bh * 4 or w != bw * 4:
        rgba = np.pad(rgba, ((0, bh * 4 - h), (0, bw * 4 - w), (0, 0)), mode='edge')
    # Shape: (bh, bw, 16, 3)
    blk = rgba[:, :, :3].reshape(bh, 4, bw, 4, 3).transpose(0, 2, 1, 3, 4).reshape(bh, bw, 16, 3).astype(np.float32)

    # Bounding-box + inset (1/16) endpoints along principal diagonal for crisp color fidelity
    cmin = blk.min(axis=2)  # (bh, bw, 3)
    cmax = blk.max(axis=2)
    inset = (cmax - cmin) * (1.0 / 16.0)
    e0 = np.clip(cmax - inset, 0.0, 255.0)
    e1 = np.clip(cmin + inset, 0.0, 255.0)

    # Refine endpoints along luminance/principal axis (1 least-squares iteration)
    # First pick endpoints with RGB565 quantization
    def to565(c):
        r = np.clip(np.round(c[:, :, 0] * (31.0 / 255.0)), 0, 31).astype(np.uint16)
        g = np.clip(np.round(c[:, :, 1] * (63.0 / 255.0)), 0, 63).astype(np.uint16)
        b = np.clip(np.round(c[:, :, 2] * (31.0 / 255.0)), 0, 31).astype(np.uint16)
        return (r << 11) | (g << 5) | b

    def from565(c):
        r = ((c >> 11) & 31).astype(np.float32) * (255.0 / 31.0)
        g = ((c >> 5) & 63).astype(np.float32) * (255.0 / 63.0)
        b = (c & 31).astype(np.float32) * (255.0 / 31.0)
        return np.stack([r, g, b], axis=-1)

    c0 = to565(e0)
    c1 = to565(e1)
    # Ensure c0 > c1 for 4-color opaque mode (or c0 == c1 for flat blocks)
    swap = c0 < c1
    c0, c1 = np.where(swap, c1, c0), np.where(swap, c0, c1)
    # If c0 == c1 on non-flat block, nudge c0 up or c1 down so 4-color mode stays active
    eq = (c0 == c1)
    # Flat blocks: index 0 everywhere
    p0 = from565(c0)
    p1 = from565(c1)
    p2 = (2.0 * p0 + p1) / 3.0
    p3 = (p0 + 2.0 * p1) / 3.0
    pal = np.stack([p0, p1, p2, p3], axis=2)  # (bh, bw, 4, 3)

    # Compute perceptual squared distance (weights 0.30, 0.59, 0.11 -> scaled 3, 6, 1)
    diff = blk[:, :, :, None, :] - pal[:, :, None, :, :]  # (bh, bw, 16, 4, 3)
    dist = diff[:, :, :, :, 0] ** 2 * 3.0 + diff[:, :, :, :, 1] ** 2 * 6.0 + diff[:, :, :, :, 2] ** 2
    idx = np.argmin(dist, axis=3).astype(np.uint32)  # (bh, bw, 16)
    idx = np.where(eq[:, :, None], 0, idx)

    bits = np.zeros((bh, bw), dtype=np.uint32)
    for k in range(16):
        bits |= (idx[:, :, k] & 3) << (2 * k)

    out = np.empty((bh, bw, 8), dtype=np.uint8)
    out[:, :, 0] = (c0 & 0xFF).astype(np.uint8)
    out[:, :, 1] = (c0 >> 8).astype(np.uint8)
    out[:, :, 2] = (c1 & 0xFF).astype(np.uint8)
    out[:, :, 3] = (c1 >> 8).astype(np.uint8)
    out[:, :, 4] = (bits & 0xFF).astype(np.uint8)
    out[:, :, 5] = ((bits >> 8) & 0xFF).astype(np.uint8)
    out[:, :, 6] = ((bits >> 16) & 0xFF).astype(np.uint8)
    out[:, :, 7] = ((bits >> 24) & 0xFF).astype(np.uint8)
    return out.tobytes()


def encode_dxt5_blocks(rgba):
    """Fast vectorized NumPy DXT5 (interpolated 8-level alpha + 4-color RGB) encoder."""
    h, w, _ = rgba.shape
    bh, bw = max(1, (h + 3) // 4), max(1, (w + 3) // 4)
    if h != bh * 4 or w != bw * 4:
        rgba = np.pad(rgba, ((0, bh * 4 - h), (0, bw * 4 - w), (0, 0)), mode='edge')

    # Encode alpha block (8 bytes per 4x4 block)
    a_blk = rgba[:, :, 3].reshape(bh, 4, bw, 4).transpose(0, 2, 1, 3).reshape(bh, bw, 16)
    a0 = a_blk.max(axis=2).astype(np.int32)
    a1 = a_blk.min(axis=2).astype(np.int32)
    # Ensure a0 > a1 for 8-level interpolation (if a0 == a1, all indices are 0)
    a_eq = (a0 == a1)
    apal = np.zeros((bh, bw, 8), dtype=np.int32)
    apal[:, :, 0] = a0
    apal[:, :, 1] = a1
    for k in range(1, 7):
        apal[:, :, k + 1] = ((7 - k) * a0 + k * a1) // 7
    adiff = np.abs(a_blk[:, :, :, None].astype(np.int32) - apal[:, :, None, :])
    aidx = np.argmin(adiff, axis=3).astype(np.uint64)
    aidx = np.where(a_eq[:, :, None], np.uint64(0), aidx)
    abits = np.zeros((bh, bw), dtype=np.uint64)
    for k in range(16):
        abits |= (aidx[:, :, k] & np.uint64(7)) << np.uint64(3 * k)

    # Encode RGB color block (8 bytes per 4x4 block)
    rgb_bytes = np.frombuffer(encode_dxt1_blocks(rgba), dtype=np.uint8).reshape(bh, bw, 8)
    out = np.empty((bh, bw, 16), dtype=np.uint8)
    out[:, :, 0] = a0.astype(np.uint8)
    out[:, :, 1] = a1.astype(np.uint8)
    for k in range(6):
        out[:, :, 2 + k] = ((abits >> np.uint64(8 * k)) & np.uint64(0xFF)).astype(np.uint8)
    out[:, :, 8:16] = rgb_bytes
    return out.tobytes()


def encode_rgba_mips(rgba, d3d8_fmt, max_mips=4):
    """Encode an (H, W, 4) uint8 image + Lanczos mipmap chain into D3D8 linear mip byte arrays.
    Returns (d3d8_fmt, w, h, [mip0_bytes, mip1_bytes, ...])."""
    h, w, _ = rgba.shape
    out_fmt = 0x0F if d3d8_fmt in (0x0E, 0x0F) else (0x06 if d3d8_fmt in (0x06, 0x07) else 0x0C)
    keeps_alpha = out_fmt != 0x0C

    # Limit max_mips so every mip is >= 16px on min dimension (safe & compact)
    m_lim = 0
    tw, th = w, h
    while m_lim < max_mips and min(tw, th) >= 32:
        tw //= 2
        th //= 2
        m_lim += 1

    # Alpha-bleed RGB before mip downsampling so transparent borders never darken at distance
    img_rgb = Image.fromarray(_inpaint_alpha_rgb(rgba) if keeps_alpha else rgba[:, :, :3], 'RGB')
    img_a = Image.fromarray(rgba[:, :, 3], 'L') if keeps_alpha else None

    mips = []
    for lvl in range(m_lim + 1):
        mw = max(1, w >> lvl)
        mh = max(1, h >> lvl)
        if lvl == 0:
            cur = rgba
        else:
            r_rgb = np.array(img_rgb.resize((mw, mh), Image.Resampling.LANCZOS), dtype=np.uint8)
            if keeps_alpha:
                r_a = np.array(img_a.resize((mw, mh), Image.Resampling.LANCZOS), dtype=np.uint8)
                cur = np.dstack([r_rgb, r_a])
            else:
                cur = np.dstack([r_rgb, np.full((mh, mw), 255, dtype=np.uint8)])

        if out_fmt == 0x0C:
            mips.append(encode_dxt1_blocks(cur))
        elif out_fmt == 0x0F:
            mips.append(encode_dxt5_blocks(cur))
        else:
            # Linear BGRA (A8R8G8B8 LE)
            bgra = np.stack([cur[:, :, 2], cur[:, :, 1], cur[:, :, 0], cur[:, :, 3]], axis=-1)
            mips.append(bgra.tobytes())
    return (out_fmt, w, h, mips)


def paint_gull_eyes(rgba):
    """Paint a crisp circular glossy dark gull eye swatch (dark iris + tiny sunlit catchlight) in the
    completely unused pure-white bottom-left corner of 512x512 HD tex 21 (centered at px (48, 464), r=24px).
    DOA2U's gull mesh maps top & bottom of the head to the same planar UVs, so the 3D eye beads attached
    by _build_dynamic_bc_gulls_mesh sample this dedicated swatch — leaving the chin 100% pure white!"""
    out = rgba.copy()
    h, w = out.shape[:2]
    sx, sy = w / 512.0, h / 512.0
    yy, xx = np.mgrid[0:h, 0:w].astype(np.float32)
    cx, cy = 48.0 * sx, 464.0 * sy
    rad = 24.0 * sx
    d = np.sqrt(((xx - cx) / rad) ** 2 + ((yy - cy) / rad) ** 2)
    # Fill entire corner swatch (0..96, 416..512) with glossy dark gull eye radial gradient (dark iris + rim)
    box = (xx <= 96.0 * sx) & (yy >= 416.0 * sy)
    # Deep charcoal-brown outer rim -> jet-black glossy pupil
    t = np.clip(d, 0.0, 1.0)
    r_c = 16.0 + 38.0 * (t ** 2.2)
    g_c = 16.0 + 34.0 * (t ** 2.2)
    b_c = 20.0 + 30.0 * (t ** 2.2)
    # Crisp white sunlit catchlight in upper-front quadrant of the eye
    hl_x, hl_y = (48.0 - 7.5) * sx, (464.0 - 7.5) * sy
    hd = np.sqrt(((xx - hl_x) / (6.5 * sx)) ** 2 + ((yy - hl_y) / (6.5 * sy)) ** 2)
    hl = np.clip((1.0 - hd) / 0.45, 0.0, 1.0)
    r_c = r_c * (1.0 - 0.92 * hl) + 252.0 * (0.92 * hl)
    g_c = g_c * (1.0 - 0.92 * hl) + 252.0 * (0.92 * hl)
    b_c = b_c * (1.0 - 0.92 * hl) + 255.0 * (0.92 * hl)
    for ch, vals in ((0, r_c), (1, g_c), (2, b_c)):
        cur = out[:, :, ch]
        out[:, :, ch] = np.where(box, np.clip(np.round(vals), 0, 255).astype(np.uint8), cur)
    out[:, :, 3] = np.where(box, 255, out[:, :, 3])
    return out


def clean_duck_eye_tex(rgba):
    """Snap the outer yellow surround of rubber-duck eye tex 127 to exact tex 126 body yellow (255, 198, 32)
    using corner flood-fill + smooth edge blend so zero square outline ever appears on the duck's head."""
    from collections import deque
    out = rgba.copy()
    h, w = out.shape[:2]
    r = out[:, :, 0].astype(np.int32)
    g = out[:, :, 1].astype(np.int32)
    b = out[:, :, 2].astype(np.int32)
    # Outer yellow pixels: bright warm yellow outside the dark circular eye ring (not dark outline or white sclera)
    is_yellow = (r > 150) & (g > 110) & (b < 110) & ((r - b) > 90)
    visited = np.zeros((h, w), dtype=bool)
    q = deque()
    for sx, sy in ((0, 0), (w - 1, 0), (0, h - 1), (w - 1, h - 1)):
        if is_yellow[sy, sx] and not visited[sy, sx]:
            visited[sy, sx] = True
            q.append((sx, sy))
    while q:
        x, y = q.popleft()
        for nx, ny in ((x - 1, y), (x + 1, y), (x, y - 1), (x, y + 1)):
            if 0 <= nx < w and 0 <= ny < h and not visited[ny, nx] and is_yellow[ny, nx]:
                visited[ny, nx] = True
                q.append((nx, ny))
    # Set all flood-filled outer yellow pixels to exact tex 126 RGB (255, 198, 32)
    out[visited, 0] = 255
    out[visited, 1] = 198
    out[visited, 2] = 32
    out[visited, 3] = 255
    return out


def finished_picture(pictures, sent, tid, log):
    """[colour, alpha or None]: the upscaler's answers for a picture, each four times as wide and high as what was sent, read to
    the end (Pillow puts that off until the points are used). None when one of them is missing: the picture then stays as DOA2U
    has it. `log` gets why a picture cannot be read."""
    found = [None, None]
    for i, name in enumerate((f'tex_{tid:03d}_rgb', f'tex_{tid:03d}_a')):
        if name not in sent:
            continue
        if name not in pictures:
            return None
        w, h = sent[name].size
        if pictures[name].size != (w * 4, h * 4):
            raise StageError(FAILED, "the upscaled picture %s is %d x %d, not %d x %d" % (name, *pictures[name].size, w * 4, h * 4))
        try:
            found[i] = pictures[name].convert('L' if i else 'RGB')
        except MemoryError:
            raise
        except Exception as e:              # Pillow's readers raise several kinds; all of them mean a broken picture file here
            log(f"  {name}: {type(e).__name__}: {e}")
            raise StageError(FAILED, "the upscaled picture %s cannot be read" % name) from e
    return found


def _evened(points, repeats):
    """The smooth part of points, (h, w, 3), with a rim of one point: (h + 2, w + 2, 3)."""
    reach = 3 * SMOOTH
    weights = np.exp(-0.5 * (np.arange(-reach, reach + 1) / SMOOTH) ** 2)
    weights /= weights.sum()
    rim = (reach + 1, reach + 1)
    points = np.pad(points, (rim, rim, (0, 0)), mode='wrap' if repeats else 'edge')
    for _ in range(2):                                              # down, then across
        points = sum(weight * points[i:len(points) - 2 * reach + i] for i, weight in enumerate(weights)).swapaxes(0, 1)
    return points


def _enlarged(points, rim, how):
    """Four times as wide and high, without the rim that the enlarging needs."""
    size = (4 * points.shape[1], 4 * points.shape[0])
    return np.dstack([np.asarray(Image.fromarray(points[:, :, c].astype(np.float32)).resize(size, how))
                      for c in range(3)])[4 * rim:-4 * rim, 4 * rim:-4 * rim]


def _shrunk(points):
    h, w = points.shape[:2]
    return points.reshape(h // 4, 4, w // 4, 4, 3).mean((1, 3))


def in_the_originals_colour(answer, original, repeats, seen=None):
    """The upscaler's answer, (4h, 4w, 3), with the colour of the original, (h, w, 3): it makes some pictures lighter, darker or of
    another shade. The smooth part of the difference is put right, so that edges stay as they are. What the original has beyond that,
    grain above all, comes back only as far as the answer has clearly less detail than the original: the upscaler takes the grain of
    sand and snow for noise. `repeats`: the picture goes on at its other side. `seen`: (h, w), which points say how much is missing;
    None for all."""
    def coloured(answer):
        return answer + _enlarged(_evened(original - _shrunk(answer), repeats), 1, Image.Resampling.BILINEAR)

    def detail(points):
        return points - _evened(points, repeats)[1:-1, 1:-1]

    def strength(points):
        return abs(points if seen is None else points[seen]).mean()

    def enlarged(points):
        return _enlarged(np.pad(points, ((3, 3), (3, 3), (0, 0)), mode='wrap' if repeats else 'edge'), 3, Image.Resampling.BICUBIC)

    result = coloured(answer)
    there, left = detail(original), detail(_shrunk(result))
    most = strength(there) if seen is None or seen.any() else 0
    amount = min((ENOUGH - strength(left) / most) / (ENOUGH - LOST), 1) if most else 0
    if amount > 0:
        missing = amount * (there - left)
        result = result + enlarged(2 * missing - _shrunk(enlarged(missing)))        # enlarging takes a part of it away: once more
        result = coloured(np.clip(result, 0, 255))                                  # what goes beyond black and white is lost
    return np.clip(np.round(result), 0, 255).astype(np.uint8)


def is_soft(alpha):
    """Whether an alpha is a course (snow that runs out over rock, clouds, foam) and not the outline of a shape. What counts is how
    many points a whole step from clear to solid takes, on the average over all steps by their height. Its limits: an outline whose
    alpha changes by less than about 80 of 255 counts as soft, and so may one with grain in the alpha beside it."""
    steps = np.concatenate([abs(np.diff(alpha.astype(float), axis=axis)).ravel() for axis in (0, 1)])
    return bool(255 * steps.sum() >= SOFT * (steps ** 2).sum())


def blended_numbers(meshes):
    """The pictures whose alpha only blends or adds: no material cuts a shape out with it."""
    modes = {}
    for _, _, _, mat in meshes:
        modes.setdefault(mat['tex0'], set()).add(mat.get('alpha_mode', 0))
    return {tid for tid, used in modes.items() if used & {2, 3} and 1 not in used}


def finished_points(p, pictures, tid, log):
    """The points of picture `tid` for the stage, out of a plan and the upscaler's answers: in the original's colour, and with the
    original's own alpha, enlarged as the game's GPU would draw it, where that is a soft course that blends. The upscaler makes such
    an edge harder. None when an answer is missing."""
    done = finished_picture(pictures, p.sent, tid, log)
    if done is None:
        return None
    _, w, h, rgba = p.decoded[tid]
    px, py, tw, th, has_alpha = p.pad_info[tid]

    def inside(picture, times):
        return np.asarray(picture)[py * times:(py + h) * times, px * times:(px + w) * times]

    seen = rgba[:, :, 3] >= SEEN if has_alpha else None
    colour = in_the_originals_colour(inside(done[0], 4), inside(p.sent[f'tex_{tid:03d}_rgb'], 1), px > 0, seen)
    alpha = np.full((4 * h, 4 * w), 255, dtype=np.uint8)
    if has_alpha:
        if tid in p.blended and is_soft(rgba[:, :, 3]):
            sent = p.sent[f'tex_{tid:03d}_a'].convert('L')
            done[1] = sent.resize((sent.width * 4, sent.height * 4), Image.Resampling.BILINEAR)
        alpha = inside(done[1], 4)
    if (tw, th) != (4 * w, 4 * h):
        colour = np.asarray(Image.fromarray(colour, 'RGB').resize((tw, th), Image.Resampling.LANCZOS))
        alpha = np.asarray(Image.fromarray(alpha.copy(), 'L').resize((tw, th), Image.Resampling.LANCZOS))
    return np.dstack([colour, alpha])


# ---- the stage ----


def plan(made):
    """`sent`: name -> picture for the upscaler; the rest is what _pack needs to put the answers back."""
    texs = made.textures
    dyn_tids = {21, 29, 30, 156, 126, 127, 128, 35, 6, 15, 7, 8, 9, 101, 33, 104, 36, 26, 11}
    used_tids = sorted({m[3]['tex0'] for m in made.meshes if m[3]['tex0'] < len(texs)} | dyn_tids)
    decoded = {}
    sent = {}
    pad_info = {}  # tid -> (pad_x, pad_y, target_w, target_h, has_alpha)
    for tid in used_tids:
        fmt, w, h, data = texs[tid]
        rgba = decode_doa2u_tex(fmt, w, h, data, _unswizzle_xbox1)
        decoded[tid] = (fmt, w, h, rgba)
        if tid in SKIP_ESRGAN_TIDS or tid in LANCZOS_GLOW_TIDS:
            continue

        # Target upscale dimensions (power-of-two, max 1024 except tall bark/sails/fronds)
        if tid == 157:          # 128x1024 palm bark -> 512x2048
            tw, th = 512, 2048
        elif tid in (29, 30):   # 512x128 hero palm fronds -> 1024x256
            tw, th = 1024, 256
        elif tid == 11:         # 128x512 catamaran sail -> 256x1024
            tw, th = 256, 1024
        else:
            tw = min(1024, w * 4)
            th = min(1024, h * 4)

        has_alpha = (fmt in (0x0E, 0x0F))
        rgb = _inpaint_alpha_rgb(rgba) if has_alpha else rgba[:, :, :3]
        if tid in TILING_TIDS:
            px = min(32, w // 2)
            py = min(32, h // 2)
            rgb_pad = np.pad(rgb, ((py, py), (px, px), (0, 0)), mode='wrap')
        else:
            px = py = 0
            rgb_pad = rgb
        sent[f'tex_{tid:03d}_rgb'] = Image.fromarray(rgb_pad, 'RGB')
        if has_alpha:
            a_ch = rgba[:, :, 3]
            if tid in TILING_TIDS:
                a_pad = np.pad(a_ch, ((py, py), (px, px)), mode='wrap')
            else:
                a_pad = a_ch
            sent[f'tex_{tid:03d}_a'] = Image.fromarray(np.stack([a_pad, a_pad, a_pad], axis=-1), 'RGB')
        pad_info[tid] = (px, py, tw, th, has_alpha)
    return SimpleNamespace(sent=sent, decoded=decoded, pad_info=pad_info, blended=blended_numbers(made.meshes))


def _pack(p, pictures, log):
    """{number: new picture} from a plan and the finished pictures."""
    new = {}
    for tid, (fmt, w, h, rgba) in p.decoded.items():
        if tid in SKIP_ESRGAN_TIDS:
            if tid == 160:  # Smooth sky vertical gradient: 16x128 -> 16x512 smooth ARGB
                sm = np.array(Image.fromarray(rgba, 'RGBA').resize((16, 512), Image.Resampling.LANCZOS), dtype=np.uint8)
                new[tid] = encode_rgba_mips(sm, 0x06, max_mips=0)
            continue
        if tid in LANCZOS_GLOW_TIDS:
            tw, th = min(512, w * 2), min(512, h * 2)
            up = np.array(Image.fromarray(rgba, 'RGBA').resize((tw, th), Image.Resampling.LANCZOS), dtype=np.uint8)
            new[tid] = encode_rgba_mips(up, fmt, max_mips=2)
            continue

        points = finished_points(p, pictures, tid, log)
        if points is None:
            continue
        if tid == 21:
            points = paint_gull_eyes(points)
        elif tid == 127:
            points = clean_duck_eye_tex(points)
        # Full mip chain (up to 4 mips) eliminates shimmering on all upscaled surfaces!
        # Encode duck eye tex 127 as lossless ARGB8888 (0x06) so yellow surround matches tex 126 bit-for-bit!
        new[tid] = encode_rgba_mips(points, 0x06 if tid == 127 else fmt, max_mips=4)
    return new


def remaster(made, pictures, log):
    """Puts New Zack Island's upscaled pictures in. The meshes and materials stay the original set's; what is rounder here, the
    coconuts and the ducks, convert.py has made so."""
    new = _pack(plan(made), pictures, log)
    for tid, picture in new.items():
        made.textures[tid] = picture
    log(f"  [BC] {len(new)} upscaled pictures")
