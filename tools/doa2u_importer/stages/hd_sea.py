"""The Aquarium with upscaled pictures: what the upscaler gets, and what is made of its answers."""
from types import SimpleNamespace

import numpy as np
from PIL import Image, ImageFilter

from . import hd_bc as bhd
from .doa4_stage import _unswizzle_xbox1


# Hero large textures allowed up to 1024px wide (sharks, whale, big reef, coral, carpet)
SEA_HERO_1024 = {36, 37, 62, 63, 80, 84, 98, 99, 106, 107, 113, 122}

# Seamless tiling textures (wrap-padded before Real-ESRGAN so zero seams ever appear)
SEA_TILING = {33, 34, 40, 79, 80, 81, 84, 85, 86, 87, 88, 90, 113, 115, 116, 118, 119, 120, 121, 122, 123}

# Flat solid colors / tiny un-textured masks: skip Real-ESRGAN
SEA_SKIP = {41, 45, 60, 66, 77, 78, 83, 89, 91, 114, 117}

# Soft radial glows / light cones / bubbles / jellyfish: smooth 2x-4x Lanczos keeps them silky artifact-free
SEA_LANCZOS = {32, 42, 43, 44, 46, 47, 48, 74}

def plan(made):
    """`sent`: name -> picture for the upscaler; the rest is what _pack needs to put the answers back."""
    textures = made.textures
    used_tids = sorted({m[3]['tex0'] for m in made.meshes if m[3]['tex0'] < len(textures)})
    # Animated 30Hz flipbooks: use temporally coherent 2x Lanczos + crisp unsharp mask (zero frame-to-frame flicker!)
    # tex 76 is in neither of the game's two orders; it is treated like them.
    flipbooks = {*made.tables['CausticSeq1'].tolist(), *made.tables['CausticSeq2'].tolist(), 76}
    decoded = {}
    pad_info = {}
    sent = {}
    for tid in used_tids:
        if tid >= len(textures):
            continue
        fmt, w, h, data = textures[tid]
        if isinstance(data, list) or w < 16 or h < 16:
            continue
        rgba = bhd.decode_doa2u_tex(fmt, w, h, data, _unswizzle_xbox1)
        decoded[tid] = (fmt, w, h, rgba)
        if tid in SEA_SKIP or tid in SEA_LANCZOS or tid in flipbooks:
            continue

        cap = 1024 if tid in SEA_HERO_1024 else 512
        tw = min(cap, w * 4)
        th = min(cap, h * 4)
        tw = 1 << int(round(np.log2(max(16, tw))))
        th = 1 << int(round(np.log2(max(16, th))))

        # Detect true alpha (DXT5/DXT3 OR DXT1 1-bit punch-through cutouts like coral/kelp/fish!)
        has_alpha = (fmt in (0x0E, 0x0F)) or (int(rgba[:, :, 3].min()) < 250)
        work_rgb = bhd._inpaint_alpha_rgb(rgba) if has_alpha else rgba[:, :, :3]
        if tid in SEA_TILING:
            px = min(32, max(8, w // 4))
            py = min(32, max(8, h // 4))
            padded_rgb = np.pad(work_rgb, ((py, py), (px, px), (0, 0)), mode='wrap')
            sent[f'tex_{tid:03d}_rgb'] = Image.fromarray(padded_rgb, 'RGB')
            if has_alpha:
                padded_a = np.pad(rgba[:, :, 3], ((py, py), (px, px)), mode='wrap')
                sent[f'tex_{tid:03d}_a'] = Image.fromarray(padded_a, 'L')
            pad_info[tid] = (px, py, tw, th, has_alpha)
        else:
            sent[f'tex_{tid:03d}_rgb'] = Image.fromarray(work_rgb, 'RGB')
            if has_alpha:
                sent[f'tex_{tid:03d}_a'] = Image.fromarray(rgba[:, :, 3], 'L')
            pad_info[tid] = (0, 0, tw, th, has_alpha)
    return SimpleNamespace(sent=sent, decoded=decoded, pad_info=pad_info, flipbooks=flipbooks,
                           blended=bhd.blended_numbers(made.meshes))


def _pack(p, pictures, log):
    """{number: new picture} from a plan and the finished pictures."""
    new = {}
    for tid, (fmt, w, h, rgba) in p.decoded.items():
        if tid in SEA_SKIP:
            continue
        if tid in p.flipbooks:
            # Temporally coherent 2x Lanczos with full mip chain (down to 16x16) so grazing-angle 30Hz overhead
            # water ripples (obj[3, 13]) stay silky smooth with zero aliasing shimmer!
            tw, th = min(256, w * 2), min(256, h * 2)
            im = Image.fromarray(rgba, 'RGBA').resize((tw, th), Image.Resampling.LANCZOS)
            rgb_s = im.convert('RGB').filter(ImageFilter.UnsharpMask(radius=1.0, percent=55, threshold=3))
            up = np.dstack([np.array(rgb_s, dtype=np.uint8), np.array(im.getchannel('A'), dtype=np.uint8)])
            new[tid] = bhd.encode_rgba_mips(up, fmt, max_mips=4)
            continue
        if tid in SEA_LANCZOS:
            tw, th = min(256, w * 4), min(256, h * 4)
            up = np.array(Image.fromarray(rgba, 'RGBA').resize((tw, th), Image.Resampling.LANCZOS), dtype=np.uint8)
            new[tid] = bhd.encode_rgba_mips(up, fmt, max_mips=2)
            continue

        points = bhd.finished_points(p, pictures, tid, log)
        if points is None:
            continue
        # CRITICAL: DXT1 1-bit punch-through cutouts (coral, kelp, fish) have real alpha!
        # Encode cutouts with alpha as DXT5 (0x0F) so alpha-test edges stay silky-clean without losing alpha!
        has_alpha = p.pad_info[tid][-1]
        new[tid] = bhd.encode_rgba_mips(points, 0x0F if (has_alpha and fmt == 0x0C) else fmt, max_mips=4)
    return new


def remaster(made, pictures, log):
    """Puts the Aquarium's upscaled pictures in. The meshes and materials stay the original set's."""
    new = _pack(plan(made), pictures, log)
    for tid, picture in new.items():
        made.textures[tid] = picture
    log(f"  [SEA] {len(new)} upscaled pictures")
