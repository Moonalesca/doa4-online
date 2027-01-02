"""Frozen Peaks (both levels) with upscaled pictures: what the upscaler gets, and what is made of its answers."""
import struct
from types import SimpleNamespace

import numpy as np
from PIL import Image

from . import hd_bc as bhd
from .doa4_stage import _clamp_f16, _pack_hend3n_vec, _subdivide_strip_loop, _unpack_sh20_verts, _unswizzle_xbox1


# Textures that stay 1024px wide/tall (hero floors, primary cliffs, icicle walls, skies)
GL1_HERO_1024 = {129, 130, 132, 133, 138, 149, 152, 159}
GL2_HERO_1024 = {129, 130, 137, 142, 160, 165}

# Seamless tiling textures (wrap-padded before Real-ESRGAN so zero tiling seams ever appear)
GL1_TILING = {129, 131, 132, 135, 138, 139, 140, 141, 143, 144, 145, 146, 147, 148, 149, 150, 151, 152, 153, 155, 156, 157}
GL2_TILING = {129, 130, 131, 132, 133, 134, 137, 138, 139, 140, 142, 157, 158, 159, 160, 161, 162, 163, 164, 165, 166}

# Soft shadow decals / flat solid colors: skip heavy Real-ESRGAN hallucination
GL1_SKIP = {101, 102, 103, 104, 113, 114, 128, 160, 162}
GL2_SKIP = {144}
GL2_LANCZOS = {99, 100}

def plan(made):
    """`sent`: name -> picture for the upscaler; the rest is what _pack needs to put the answers back."""
    dedup_tex, (map1, map2) = made.textures, made.maps
    used_dedup_tids = sorted({m[3]['tex0'] for m in made.meshes if m[3]['tex0'] < len(dedup_tex)})
    # Map deduplicated texture indices back to hero/tiling/skip metadata
    hero_dedup = {map1[t] for t in GL1_HERO_1024 if t < len(map1)} | {map2[t] for t in GL2_HERO_1024 if t < len(map2)}
    tiling_dedup = {map1[t] for t in GL1_TILING if t < len(map1)} | {map2[t] for t in GL2_TILING if t < len(map2)}
    skip_dedup = {map1[t] for t in GL1_SKIP if t < len(map1)} | {map2[t] for t in GL2_SKIP if t < len(map2)}
    lanczos_dedup = {map2[t] for t in GL2_LANCZOS if t < len(map2)}
    # Never skip a texture that is ALSO used as a real non-skip texture in the other tier
    skip_dedup -= (hero_dedup | tiling_dedup)

    decoded = {}
    pad_info = {}
    sent = {}
    for tid in used_dedup_tids:
        fmt, w, h, data = dedup_tex[tid]
        if isinstance(data, list) or w < 16 or h < 16:
            continue
        # Only upscale real XPR0 stage textures (skip procedural white/snowflake/breath/footprint/flare)
        if w == 512 and h == 512 and fmt == 0x06:
            # White rabbit (pdg01) 512x512 BGRA atlas -> crisp 2x Real-ESRGAN to 1024x1024?
            # Actually pdg01 is already linear BGRA (not Xbox1 swizzled!), skip swizzled decode here.
            continue
        rgba = bhd.decode_doa2u_tex(fmt, w, h, data, _unswizzle_xbox1)
        decoded[tid] = (fmt, w, h, rgba)
        if tid in skip_dedup or tid in lanczos_dedup:
            continue

        cap = 1024 if tid in hero_dedup else 512
        tw = min(cap, max(w * 2, min(cap, w * 4)))
        th = min(cap, max(h * 2, min(cap, h * 4)))
        # Keep power-of-two dimensions cleanly
        tw = 1 << int(round(np.log2(max(16, tw))))
        th = 1 << int(round(np.log2(max(16, th))))

        has_alpha = (fmt in (0x0E, 0x0F)) or (fmt == 0x06 and int(rgba[:, :, 3].min()) < 250)
        work_rgb = bhd._inpaint_alpha_rgb(rgba) if has_alpha else rgba[:, :, :3]
        if tid in tiling_dedup:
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
    return SimpleNamespace(sent=sent, decoded=decoded, pad_info=pad_info, skip_dedup=skip_dedup, lanczos_dedup=lanczos_dedup,
                           blended=bhd.blended_numbers(made.meshes))


def _pack(p, pictures, log):
    """{number: new picture} from a plan and the finished pictures."""
    new = {}
    for tid, (fmt, w, h, rgba) in p.decoded.items():
        if tid in p.skip_dedup:
            continue
        if tid in p.lanczos_dedup:
            tw, th = min(512, w * 2), min(512, h * 2)
            r_rgb = np.array(Image.fromarray(bhd._inpaint_alpha_rgb(rgba), 'RGB').resize((tw, th), Image.Resampling.LANCZOS), dtype=np.uint8)
            r_a = np.array(Image.fromarray(rgba[:, :, 3], 'L').resize((tw, th), Image.Resampling.LANCZOS), dtype=np.uint8)
            up = np.dstack([r_rgb, r_a])
            new[tid] = bhd.encode_rgba_mips(up, fmt, max_mips=4)
            continue

        points = bhd.finished_points(p, pictures, tid, log)
        if points is None:
            continue
        _, _, tw, _, has_alpha = p.pad_info[tid]
        # Sky textures (0x06 opaque) encode compactly as DXT1 (0x0C) at 1024x512 -> crisp & 4x smaller!
        enc_fmt = 0x0C if (fmt == 0x06 and not has_alpha and tw >= 256) else fmt
        new[tid] = bhd.encode_rgba_mips(points, enc_fmt, max_mips=4)
    return new


def _rounder(mesh):
    """A part of the upper level's snowman with crease-preserving Loop subdivision for round snowballs, in the same material."""
    vb, nv, idxs, mat = mesh
    verts, idxs = _subdivide_strip_loop(_unpack_sh20_verts(vb, nv), idxs, smooth_strength=0.78)
    vb = b''.join(struct.pack('>3fI2e', x, y, z, _pack_hend3n_vec(nx, ny, nz), _clamp_f16(u), _clamp_f16(v))
                  for x, y, z, nx, ny, nz, u, v in verts)
    return vb, len(verts), idxs, mat


def remaster(made, pictures, log):
    """Puts Frozen Peaks' upscaled pictures in and makes the snowman rounder. All other meshes and all materials stay the original
    set's: panels of snow and rock that meet are lit alike there, so that no seam shows."""
    new = _pack(plan(made), pictures, log)
    for tid, picture in new.items():
        made.textures[tid] = picture
    # its parts with other shaders have a colour where _rounder reads a normal
    snowman = [i for i, (_, nv, _, mat) in enumerate(made.meshes) if mat.get('custom_tag') == 0xD2F80001 and mat.get('shader') == 0x20
               and nv < 1500 and not mat.get('dedicated_vb')]
    for i in snowman:
        made.meshes[i] = _rounder(made.meshes[i])
    log(f"  [GL] {len(new)} upscaled pictures, {len(snowman)} parts of the snowman rounder")
