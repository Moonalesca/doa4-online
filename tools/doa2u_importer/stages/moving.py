"""The parts of the stages that the game's stage code moves, each in a point buffer of its own, and what is made by formula.

A buffer's material carries a tag (custom_tag), and its first point is a mark (colour 0xD250CAFE) by which
src/doa4_doa2u_stages.cpp finds the buffer in the game's memory. Pictures and sky domes made by formula stand at the end.
"""
import math
import struct

from .doa2u_stage import (_bake_lit_color, _boost_vcolor, _euler_yxz_matrix, _euler_zyx_matrix, _mat3_mul, _mat3_vec, hero_crowns,
                          _sharper, hero_palms, read_pictures)
from .doa4_stage import _clamp_f16, _subdivide_strip_loop
from .tables import RABBIT_NODES, unscramble

# ---- particles and debris ----


def _build_dynamic_quad_mesh(tex_idx, n_quads, alpha_mode, custom_tag):
    """Build a dedicated dynamic particle VBUF (n_quads * 4 verts) updated every frame in C++.
    Vertex 0 carries sentinel color 0xD250CAFE so runtime code verifies the exact guest VBUF RAM address."""
    vb = bytearray(n_quads * 4 * 20)
    idxs = []
    uvs = [(0.0, 1.0), (0.0, 0.0), (1.0, 1.0), (1.0, 0.0)]
    for q in range(n_quads):
        b = q * 4
        for vi in range(4):
            col = 0xD250CAFE if (q == 0 and vi == 0) else 0x00FFFFFF
            u, v = uvs[vi]
            struct.pack_into('>3fI2e', vb, (b + vi) * 20, 0.0, -500.0, 0.0, col, u, v)
        if q > 0:
            idxs.append(idxs[-1])
            idxs.append(b)
        idxs.extend((b, b + 1, b + 2, b + 3))
    mat = {
        'tex0': tex_idx,
        'alpha_mode': alpha_mode,
        'shader': 0x04,
        'cull': 0,
        'zwrite': False,
        'dedicated_vb': True,
        'custom_tag': custom_tag,
    }
    return (bytes(vb), n_quads * 4, idxs, mat)


def _build_dynamic_debris_pack(raw, piece_ois, target_tex, mapped_tex, custom_tag,
                               n_banks=1, alpha_base=0xE0, color_rgb=(1.0, 1.0, 1.0),
                               scale=1.0, ambient=0.65):
    """Pack multiple local DOA2U debris meshes (e.g. GL1 snowman chunks obj[87..104] or GL2 crystal shards
    obj[82..92]) into ONE dedicated dynamic VBUF with piece_id encoded in initial alpha byte (alpha_base + id)."""
    common0, usz = struct.unpack_from('<II', raw, 0x0C)
    mdl = raw[0x14:0x14 + usz]
    n_obj = struct.unpack_from('<I', mdl, 4)[0]
    obj_ptrs = struct.unpack_from(f'<{n_obj}I', mdl, 0x14)

    pieces = []
    for oi in piece_ois:
        ptr = obj_ptrs[oi]
        nxt_ptr = (obj_ptrs[oi + 1] - 0x14) if oi + 1 < n_obj else len(mdl)
        slots = [struct.unpack_from('<4I', mdl, ptr + 0x0C + s * 16) for s in range(8)]
        nv, vb_fo, total_nidx, idx_off = slots[0]
        combined_idxs = []
        pos = ptr + 0x90
        while pos + 4 <= nxt_ptr:
            sz = struct.unpack_from('<I', mdl, pos)[0]
            if sz == 0x12345678 or sz == 0 or pos + sz > nxt_ptr:
                break
            istart, icnt, _, _ = struct.unpack_from('<4I', mdl, pos + sz - 0x10)
            ntex = struct.unpack_from('<I', mdl, pos + 0x60)[0]
            tex0 = struct.unpack_from('<I', mdl, pos + 0x6C)[0] if ntex else -1
            pos += sz
            if tex0 != target_tex or icnt == 0 or istart + icnt + 2 > total_nidx:
                continue
            sub = struct.unpack_from(f'<{icnt + 2}H', raw, idx_off + istart * 2)
            if combined_idxs:
                combined_idxs.append(combined_idxs[-1])
                combined_idxs.append(sub[0])
                if len(combined_idxs) & 1:
                    combined_idxs.append(sub[0])
            combined_idxs.extend(sub)
        if not combined_idxs:
            continue
        used = sorted(set(combined_idxs))
        remap = {old: new for new, old in enumerate(used)}
        local_idxs = [remap[x] for x in combined_idxs]
        verts = []
        for old_vi in used:
            x, y, z, nx, ny, nz, u, v = struct.unpack_from('<8f', raw, vb_fo + old_vi * 32)
            ndotl = max(0.0, nx * 0.45 + ny * 0.72 + nz * 0.50)
            lum = min(1.0, ambient + (1.0 - ambient) * ndotl)
            r8 = min(255, int(round(lum * color_rgb[0] * 255.0)))
            g8 = min(255, int(round(lum * color_rgb[1] * 255.0)))
            b8 = min(255, int(round(lum * color_rgb[2] * 255.0)))
            verts.append((x * scale, y * scale, z * scale, (r8 << 16) | (g8 << 8) | b8, _clamp_f16(u), _clamp_f16(v)))
        pieces.append((verts, local_idxs))

    vlist = []
    idxs = []
    piece_idx = 0
    for _bank in range(n_banks):
        for verts, local_idxs in pieces:
            base_v = 1 + len(vlist)
            tag_a = min(255, alpha_base + piece_idx)
            for x, y, z, rgb, u, v in verts:
                vlist.append((x, y, z, (tag_a << 24) | rgb, u, v))
            mapped = [base_v + idx for idx in local_idxs]
            if idxs:
                idxs.append(idxs[-1])
                idxs.append(mapped[0])
                if len(idxs) & 1:
                    idxs.append(mapped[0])
            idxs.extend(mapped)
            piece_idx += 1

    out_nv = 1 + len(vlist)
    vb = bytearray(out_nv * 20)
    struct.pack_into('>3fI2e', vb, 0, 0.0, -500.0, 0.0, 0xD250CAFE, 0.0, 0.0)
    for vi, (px, py, pz, col, u, v) in enumerate(vlist):
        struct.pack_into('>3fI2e', vb, (vi + 1) * 20, px, py, pz, col, u, v)
    mat = {
        'tex0': mapped_tex,
        'alpha_mode': 0,
        'shader': 0x04,
        'cull': 0,
        'zwrite': True,
        'dedicated_vb': True,
        'custom_tag': custom_tag,
    }
    return (bytes(vb), out_nv, idxs, mat)


# ---- Frozen Peaks ----


def _build_dynamic_gl2_waterfalls(raw2, map2, custom_tag=0xD2F90012):
    """Build a dedicated dynamic VBUF for GL2's 7 waterfall/icicle light-shafts (obj[177..183], tex 146)
    so C++ scrolls their V coordinates continuously downward like DOA2U 0x1AC850."""
    common0, usz = struct.unpack_from('<II', raw2, 0x0C)
    mdl = raw2[0x14:0x14 + usz]
    n_obj = struct.unpack_from('<I', mdl, 4)[0]
    obj_ptrs = struct.unpack_from(f'<{n_obj}I', mdl, 0x14)

    vlist = []
    idxs = []
    for oi in range(177, 184):
        ptr = obj_ptrs[oi]
        slots = [struct.unpack_from('<4I', mdl, ptr + 0x0C + s * 16) for s in range(8)]
        nv, vb_fo, total_nidx, idx_off = slots[1]
        pos = ptr + 0x90
        sz = struct.unpack_from('<I', mdl, pos)[0]
        istart, icnt, _, _ = struct.unpack_from('<4I', mdl, pos + sz - 0x10)
        raw_idxs = struct.unpack_from(f'<{icnt + 2}H', raw2, idx_off + istart * 2)
        base_v = 1 + len(vlist)
        for vi in range(nv):
            x, y, z, col, u, v = struct.unpack_from('<3fI2f', raw2, vb_fo + vi * 24)
            bcol = _boost_vcolor(col, 1.45)
            a = min(255, int(round(((bcol >> 24) & 0xFF) * 1.15)))
            bcol = (a << 24) | (bcol & 0x00FFFFFF)
            vlist.append((x, y, z, bcol, _clamp_f16(u), _clamp_f16(v)))
        mapped = [base_v + idx for idx in raw_idxs]
        if idxs:
            idxs.append(idxs[-1])
            idxs.append(mapped[0])
            if len(idxs) & 1:
                idxs.append(mapped[0])
        idxs.extend(mapped)

    out_nv = 1 + len(vlist)
    vb = bytearray(out_nv * 20)
    struct.pack_into('>3fI2e', vb, 0, 0.0, -500.0, 0.0, 0xD250CAFE, 0.0, 0.0)
    for vi, (px, py, pz, col, u, v) in enumerate(vlist):
        struct.pack_into('>3fI2e', vb, (vi + 1) * 20, px, py, pz, col, u, v)
    mat = {
        'tex0': map2[146],
        'alpha_mode': 3,
        'shader': 0x04,
        'cull': 0,
        'zwrite': False,
        'dedicated_vb': True,
        'custom_tag': custom_tag,
    }
    return (bytes(vb), out_nv, idxs, mat)


def _build_gl2_planar_refl_mesh(raw2, refl_rt_tex_idx, custom_tag=0xD2F80041):
    """Build GL2 Blue Cave's real-time planar mirror reflection overlay from obj[118]'s glossy ice floor (tex0==137).
    Drawn in ObjGeo[0] with DOA4's native ScreenBlend shader (0x821E3418/0x821E37D8) at y+0.004m so bare ice reflects
    mirrored cave geometry + fighters while opaque snow drifts (obj[119] at y+0.009m) naturally occlude the reflection."""
    common0, usz = struct.unpack_from('<II', raw2, 0x0C)
    mdl = raw2[0x14:0x14 + usz]
    n_obj = struct.unpack_from('<I', mdl, 4)[0]
    obj_ptrs = struct.unpack_from(f'<{n_obj}I', mdl, 0x14)
    ptr = obj_ptrs[118]
    nxt_ptr = (obj_ptrs[119] - 0x14) if 119 < n_obj else len(mdl)
    slots = [struct.unpack_from('<4I', mdl, ptr + 0x0C + s * 16) for s in range(8)]
    nv, vb_fo, total_nidx, idx_off = slots[0]

    combined_idxs = []
    pos = ptr + 0x90
    while pos + 4 <= nxt_ptr:
        sz = struct.unpack_from('<I', mdl, pos)[0]
        if sz == 0x12345678 or sz == 0 or pos + sz > nxt_ptr:
            break
        istart, icnt, _, _ = struct.unpack_from('<4I', mdl, pos + sz - 0x10)
        ntex = struct.unpack_from('<I', mdl, pos + 0x60)[0]
        tex0 = struct.unpack_from('<I', mdl, pos + 0x6C)[0] if ntex else -1
        pos += sz
        if tex0 != 137 or icnt == 0 or istart + icnt + 2 > total_nidx:
            continue
        sub = struct.unpack_from(f'<{icnt + 2}H', raw2, idx_off + istart * 2)
        if combined_idxs:
            combined_idxs.append(combined_idxs[-1])
            combined_idxs.append(sub[0])
            if len(combined_idxs) & 1:
                combined_idxs.append(sub[0])
        combined_idxs.extend(sub)

    used = sorted(set(combined_idxs))
    remap = {old: new for new, old in enumerate(used)}
    idxs = [remap[x] for x in combined_idxs]
    vb = bytearray(len(used) * 20)
    for ni, old_vi in enumerate(used):
        x, y, z, _nx, _ny, _nz, u, v = struct.unpack_from('<8f', raw2, vb_fo + old_vi * 32)
        # Cool ice tint; full alpha so ScreenBlendPS c30.x directly controls reflection opacity (~0.30).
        struct.pack_into('>3fI2e', vb, ni * 20, x, y + 0.004, z, 0xFFEAF6FF, _clamp_f16(u), _clamp_f16(v))
    mat = {
        'tex0': refl_rt_tex_idx,
        'alpha_mode': 2,
        'shader': 0x04,
        'cull': 2,
        'zwrite': False,
        'custom_tag': custom_tag,
    }
    return (bytes(vb), len(used), idxs, mat)


def _decode_dxt1_rgba(data, w, h):
    """Decode DXT1 (BC1) bytes into linear w*h BGRA bytes (for Xbox 360 D3D8 fmt 0x06 atlas)."""
    out = bytearray(w * h * 4)
    bx_cnt = max(1, w // 4)
    by_cnt = max(1, h // 4)
    off = 0
    for by in range(by_cnt):
        for bx in range(bx_cnt):
            if off + 8 > len(data):
                break
            c0, c1, bits = struct.unpack_from('<HHI', data, off)
            off += 8
            r0 = ((c0 >> 11) & 31) * 255 // 31
            g0 = ((c0 >> 5) & 63) * 255 // 63
            b0 = (c0 & 31) * 255 // 31
            r1 = ((c1 >> 11) & 31) * 255 // 31
            g1 = ((c1 >> 5) & 63) * 255 // 63
            b1 = (c1 & 31) * 255 // 31
            if c0 > c1:
                pal = [
                    (b0, g0, r0, 255),
                    (b1, g1, r1, 255),
                    ((2 * b0 + b1) // 3, (2 * g0 + g1) // 3, (2 * r0 + r1) // 3, 255),
                    ((b0 + 2 * b1) // 3, (g0 + 2 * g1) // 3, (r0 + 2 * r1) // 3, 255),
                ]
            else:
                pal = [
                    (b0, g0, r0, 255),
                    (b1, g1, r1, 255),
                    ((b0 + b1) // 2, (g0 + g1) // 2, (r0 + r1) // 2, 255),
                    (0, 0, 0, 255),
                ]
            for py in range(4):
                yy = by * 4 + py
                if yy >= h:
                    continue
                for px in range(4):
                    xx = bx * 4 + px
                    if xx >= w:
                        continue
                    code = (bits >> ((py * 4 + px) * 2)) & 3
                    b_, g_, r_, a_ = pal[code]
                    di = (yy * w + xx) * 4
                    out[di + 0] = b_
                    out[di + 1] = g_
                    out[di + 2] = r_
                    out[di + 3] = a_
    return out


def _build_dynamic_gl1_rabbit_mesh(xpr_raw, cat_raw, tex_idx_out, custom_tag=0xD2F9001A, *, tables, log):
    """Extract and assemble Team Ninja's authentic DOA2U White Snow Rabbit (pdg01.xpr + pdg01.cat)
    from datadvd.afs into a single 512x512 BGRA32 texture atlas + 1 articulated dynamic VBUF!
    Vertex alpha encodes animation group (0xD0=body/tail, 0xD1=head+ears, 0xD2=front paws, 0xD3=hind legs)."""
    seed = struct.unpack_from('<I', xpr_raw, 0)[0] ^ 0x30525058
    tsz, hsz = struct.unpack_from('<II', xpr_raw, 4)
    xpr_raw = unscramble(xpr_raw, 0x0C, tsz - 0x0C, seed)
    cat_raw = unscramble(cat_raw, 0x14, struct.unpack_from('<I', cat_raw, 0x10)[0], seed)

    common0, usz = struct.unpack_from('<II', xpr_raw, 0x0C)
    mdl = xpr_raw[0x14:0x14 + usz]
    n_obj, n_tex, _, _ = struct.unpack_from('<4I', mdl, 4)
    obj_ptrs = struct.unpack_from(f'<{n_obj}I', mdl, 0x14)

    # Unpack all 15 DXT1 rabbit textures and pack them into one 512x512 BGRA32 atlas
    raw_texs = []
    for d3dfmt, tw, th, data in read_pictures(xpr_raw, 0x14 + usz, hsz, n_tex):
        if d3dfmt != 0x0C:
            raise ValueError("a picture of the rabbit is not DXT1")
        raw_texs.append((tw, th, _decode_dxt1_rgba(data, tw, th)))

    atlas_w, atlas_h = 512, 512
    atlas = bytearray(atlas_w * atlas_h * 4)
    for k in range(0, len(atlas), 4):
        atlas[k:k + 4] = b'\xe8\xe8\xec\xff'

    # Simple shelf-packer sorted by height descending (15 small textures fit easily inside 512x512!)
    order = sorted(range(len(raw_texs)), key=lambda i: (-raw_texs[i][1], -raw_texs[i][0]))
    uv_rect = {}
    sx, sy, shelf_h = 0, 0, 0
    for ti in order:
        tw, th, bgra = raw_texs[ti]
        if sx + tw > atlas_w:
            sx = 0
            sy += shelf_h
            shelf_h = 0
        if tw > atlas_w or sy + th > atlas_h:
            raise ValueError("the rabbit's pictures do not fit into 512 x 512")
        for py in range(th):
            dst = ((sy + py) * atlas_w + sx) * 4
            src = (py * tw) * 4
            atlas[dst:dst + tw * 4] = bgra[src:src + tw * 4]
        # Inset by half texel so bilinear filtering never bleeds across atlas cells
        u0 = (sx + 0.5) / atlas_w
        v0 = (sy + 0.5) / atlas_h
        u1 = (sx + tw - 0.5) / atlas_w
        v1 = (sy + th - 0.5) / atlas_h
        uv_rect[ti] = (u0, v0, u1, v1)
        sx += tw
        shelf_h = max(shelf_h, th)

    # Exact 0.000mm seam-verified 29-bone rest skeleton from pdg01.cat (0x13C, 24x16B bone rows)
    rows = [struct.unpack_from('<3f', cat_raw, 0x13C + i * 16) for i in range(24)]
    def _vadd(a, b):
        return (a[0] + b[0], a[1] + b[1], a[2] + b[2])

    # Build crouched cute snow-rabbit pose using hierarchical bone rotations:
    # Pelvis (obj[2]) sits low at (0, 0.14, -0.05); torso pitches forward +52 deg;
    # head stays level/alert (+4 deg) with tall ears; front arms reach down/forward to snow;
    # hind thighs & big fluffy bunny feet sit firmly on the snow!
    def _rot_x(a):
        c, s = math.cos(a), math.sin(a)
        return ((1.0, 0.0, 0.0), (0.0, c, -s), (0.0, s, c))
    def _rot_y(a):
        c, s = math.cos(a), math.sin(a)
        return ((c, 0.0, s), (0.0, 1.0, 0.0), (-s, 0.0, c))
    def _rot_z(a):
        c, s = math.cos(a), math.sin(a)
        return ((c, -s, 0.0), (s, c, 0.0), (0.0, 0.0, 1.0))
    def _mm(A, B):
        return tuple(
            tuple(sum(A[r][k] * B[k][c] for k in range(3)) for c in range(3))
            for r in range(3)
        )
    def _mv(M, v):
        return (
            M[0][0] * v[0] + M[0][1] * v[1] + M[0][2] * v[2],
            M[1][0] * v[0] + M[1][1] * v[1] + M[1][2] * v[2],
            M[2][0] * v[0] + M[2][1] * v[1] + M[2][2] * v[2],
        )

    M_pelvis = _rot_x(math.radians(48.0))
    P_pelvis = (0.0, 0.135, -0.05)

    M_torso = _mm(M_pelvis, _rot_x(math.radians(22.0)))
    P_torso = _vadd(P_pelvis, _mv(M_pelvis, rows[0]))

    M_head = _rot_x(math.radians(-6.0))
    P_head = _vadd(P_torso, _mv(M_torso, rows[1]))

    # Right & Left front arms (tucked neatly down & forward onto the snow under its chin)
    def _arm_chain(sgn, row_sh, row_ua, row_fa):
        P_sh = _vadd(P_torso, _mv(M_torso, row_sh))
        M_ua = _mm(_rot_y(sgn * math.radians(-32.0)), _rot_z(sgn * math.radians(-72.0)))
        P_el = _vadd(P_sh, _mv(M_ua, row_ua))
        M_fa = _mm(_rot_x(math.radians(46.0)), _rot_z(sgn * math.radians(-82.0)))
        P_wr = _vadd(P_el, _mv(M_fa, row_fa))
        M_hd = _mm(_rot_x(math.radians(18.0)), _rot_z(sgn * math.radians(-80.0)))
        return (P_sh, M_ua), (P_el, M_fa), (P_wr, M_hd)

    (P_rsh, M_rua), (P_rel, M_rfa), (P_rwr, M_rhd) = _arm_chain(+1.0, rows[8], rows[4], rows[5])
    (P_lsh, M_lua), (P_lel, M_lfa), (P_lwr, M_lhd) = _arm_chain(-1.0, rows[14], rows[10], rows[11])

    # Right & Left hind legs (crouched ready to spring, big bunny feet flat on ground!)
    def _leg_chain(sgn, row_hip, row_th, row_sh):
        P_hp = _vadd(P_pelvis, _mv(M_pelvis, row_hip))
        M_th = _mm(_rot_y(sgn * math.radians(10.0)), _rot_x(math.radians(-50.0)))
        P_kn = _vadd(P_hp, _mv(M_th, row_th))
        M_sh = _mm(_rot_y(sgn * math.radians(10.0)), _rot_x(math.radians(44.0)))
        P_an = _vadd(P_kn, _mv(M_sh, row_sh))
        M_ft = _rot_y(sgn * math.radians(10.0))
        return (P_hp, M_th), (P_kn, M_sh), (P_an, M_ft)

    (P_rhp, M_rth), (P_rkn, M_rsh), (P_ran, M_rft) = _leg_chain(+1.0, rows[6], rows[7], rows[3])
    (P_lhp, M_lth), (P_lkn, M_lsh), (P_lan, M_lft) = _leg_chain(-1.0, rows[12], rows[13], rows[9])

    # Map all 29 pdg01 objects -> (sit_mat_for_lighting, exact DOA4 sBRI bone_id 0..14):
    #   0=Pelvis, 1=Torso, 2=Head+Ears,
    #   3/4/5=Left Hind Thigh/Shin/Foot, 6/7/8=Right Hind Thigh/Shin/Foot,
    #   9/10/11=Left Front UpperArm/Forearm/Paw, 12/13/14=Right Front UpperArm/Forearm/Paw
    # 15 objects are rigid bone meshes; the other 14 are two-bone joint-sleeve meshes bridging
    # every parent->child joint with 0.000mm rest-pose vertex seams.
    bone_mats = (M_pelvis, M_torso, M_head, M_lth, M_lsh, M_lft, M_rth, M_rsh, M_rft, M_lua, M_lfa, M_lhd, M_rua, M_rfa, M_rhd)
    bone_xf = {part: (bone_mats[b], b) for part, b in tables['RabbitPartBones'].tolist()}
    # bone: (its rigid part, parent bone or None, place in the parent)
    rigid_bone_meta = {
        b: (part, None, (0.0, 0.0, 0.0)) if parent < 0 else (part, parent, rows[RABBIT_NODES[b]])
        for b, (part, parent) in enumerate(tables['RabbitBones'].tolist())
    }
    sleeve_pair = {part: (parent, child) for part, parent, child in tables['RabbitSleevePairs'].tolist()}
    rest_bpos = {}
    for b in range(15):
        _, par, off = rigid_bone_meta[b]
        rest_bpos[b] = (0.0, 0.0, 0.0) if par is None else _vadd(rest_bpos[par], off)

    rigid_world_verts = {}
    for b, (roi, _, _) in rigid_bone_meta.items():
        rptr = obj_ptrs[roi]
        rnv, rvb_fo, _, _ = struct.unpack_from('<4I', mdl, rptr + 0x0C)
        bp = rest_bpos[b]
        rigid_world_verts[b] = [
            _vadd(struct.unpack_from('<3f', xpr_raw, rvb_fo + vi * 32), bp)
            for vi in range(rnv)
        ]

    scale = 0.72
    vlist = []
    ilist = []
    for oi in range(n_obj):
        if oi not in bone_xf:
            continue
        bmat, bid = bone_xf[oi]
        is_sleeve = oi in sleeve_pair
        if is_sleeve:
            sp_par, sp_ch = sleeve_pair[oi]
            par_verts = rigid_world_verts[sp_par]
            ch_verts = rigid_world_verts[sp_ch]
            ch_bpos = rest_bpos[sp_ch]
        ptr = obj_ptrs[oi]
        nxt_ptr = (obj_ptrs[oi + 1] - 0x14) if oi + 1 < n_obj else len(mdl)
        slots = [struct.unpack_from('<4I', mdl, ptr + 0x0C + s * 16) for s in range(8)]
        nv, vb_fo, total_nidx, idx_off = slots[0]
        if nv == 0 or total_nidx == 0:
            continue
        pos = ptr + 0x90
        while pos + 4 <= nxt_ptr:
            sz = struct.unpack_from('<I', mdl, pos)[0]
            if sz == 0x12345678 or sz == 0 or pos + sz > nxt_ptr:
                break
            istart, icnt, _, _ = struct.unpack_from('<4I', mdl, pos + sz - 0x10)
            ntex = struct.unpack_from('<I', mdl, pos + 0x60)[0]
            t0 = struct.unpack_from('<I', mdl, pos + 0x6C)[0] if ntex else 0
            pos += sz
            if icnt == 0 or istart + icnt + 2 > total_nidx:
                continue
            sub = struct.unpack_from(f'<{icnt + 2}H', xpr_raw, idx_off + istart * 2)
            u0, v0, u1, v1 = uv_rect[t0]
            used = sorted(set(sub))
            base_v = 1 + len(vlist)
            remap = {}
            for old_vi in used:
                x, y, z, nx, ny, nz, u, v = struct.unpack_from('<8f', xpr_raw, vb_fo + old_vi * 32)
                # Store exact bone-local coordinates (scaled) so C++ drives full 15-bone FK
                # + 2-bone SLERP joint-sleeve skinning from DOA4's Waterfall bunny keyframes!
                lx, ly, lz = x * scale, y * scale, z * scale
                if is_sleeve:
                    wx_r = x + ch_bpos[0]
                    wy_r = y + ch_bpos[1]
                    wz_r = z + ch_bpos[2]
                    dp = min(math.sqrt((wx_r - px)**2 + (wy_r - py)**2 + (wz_r - pz)**2) for px, py, pz in par_verts)
                    dc = min(math.sqrt((wx_r - cx)**2 + (wy_r - cy)**2 + (wz_r - cz)**2) for cx, cy, cz in ch_verts)
                    if dp < 0.001:
                        w4 = 0
                    elif dc < 0.001:
                        w4 = 15
                    else:
                        w4 = max(1, min(14, int(round((dp / (dp + dc)) * 15.0))))
                else:
                    w4 = 15
                wnx, wny, wnz = _mv(bmat, (nx, ny, nz))
                ndotl = max(0.0, wnx * 0.35 + wny * 0.80 + wnz * 0.45)
                lum = min(1.0, 0.74 + 0.26 * ndotl)
                c8 = int(round(lum * 255.0))
                # Alpha byte packs (w4 << 4) | bid (w4=0..15 child weight, bid=0..14 -> 0x00..0xFE)
                col = (((w4 << 4) | bid) << 24) | (c8 << 16) | (c8 << 8) | c8
                # Wrap UV into [0,1] then map into texture's atlas rect
                uf = u - math.floor(u)
                vf = v - math.floor(v)
                au = u0 + uf * (u1 - u0)
                av = v0 + vf * (v1 - v0)
                remap[old_vi] = base_v + len(remap)
                vlist.append([lx, ly, lz, col, _clamp_f16(au), _clamp_f16(av)])
            mapped = [remap[x] for x in sub]
            if ilist:
                ilist.append(ilist[-1])
                ilist.append(mapped[0])
                if len(ilist) & 1:
                    ilist.append(mapped[0])
            ilist.extend(mapped)

    out_nv = 1 + len(vlist)
    vb = bytearray(out_nv * 20)
    struct.pack_into('>3fI2e', vb, 0, 0.0, -500.0, 0.0, 0xD250CAFE, 0.0, 0.0)
    for vi, (px, py, pz, col, u, v) in enumerate(vlist):
        struct.pack_into('>3fI2e', vb, (vi + 1) * 20, px, py, pz, col, u, v)

    atlas_tex = (0x06, atlas_w, atlas_h, _swizzle_xbox1_a8r8g8b8(atlas, atlas_w, atlas_h))
    mat = {
        'tex0': tex_idx_out,
        'alpha_mode': 0,
        'shader': 0x04,
        'cull': 0,
        'zwrite': True,
        'dedicated_vb': True,
        'tier': 1,
        'custom_tag': custom_tag,
    }
    log(f"  Built authentic DOA2U White Snow Rabbit (pdg01): {out_nv} verts, {len(ilist)} idxs, 512x512 atlas")
    return atlas_tex, (bytes(vb), out_nv, ilist, mat)


# ---- New Zack Island ----


def _build_dynamic_bc_water_obj(raw, oi, extra_y, custom_tag, alpha_mode=3, vcolor_mult=1.35,
                                x_offset=0.0, y_offset=0.0, z_offset=0.0, yaw_deg=0.0, clamp_r=740.0, *, own_bias, log):
    """Build a dedicated dynamic Slot-1 water mesh (e.g. BC obj[279]/obj[280]) with permanent
    vertex-0 sentinel 0xD250CAFE so C++ scrolls UVs and ripples waves live every frame.
    `own_bias`: with DOA2U's LOD bias, which is another one for obj[279] than for the rest of the stage."""
    common0, usz = struct.unpack_from('<II', raw, 0x0C)
    mdl = raw[0x14:0x14 + usz]
    n_obj = struct.unpack_from('<I', mdl, 4)[0]
    obj_ptrs = struct.unpack_from(f'<{n_obj}I', mdl, 0x14)
    ptr = obj_ptrs[oi]
    nxt_ptr = (obj_ptrs[oi + 1] - 0x14) if oi + 1 < n_obj else len(mdl)
    slots = [struct.unpack_from('<4I', mdl, ptr + 0x0C + s * 16) for s in range(8)]
    nv, vb_fo, total_nidx, idx_off = slots[1]

    pos = ptr + 0x90
    sz = struct.unpack_from('<I', mdl, pos)[0]
    istart, icnt, flg, _ = struct.unpack_from('<4I', mdl, pos + sz - 0x10)
    tex0 = struct.unpack_from('<I', mdl, pos + 0x6C)[0]
    raw_idxs = struct.unpack_from(f'<{icnt + 2}H', raw, idx_off + istart * 2)

    cy = math.cos(math.radians(yaw_deg))
    sy = math.sin(math.radians(yaw_deg))
    has_yaw = abs(yaw_deg) > 1e-6

    verts_tmp = []
    best_r2 = 1e30
    u_ref = v_ref = 0.0
    for vi in range(nv):
        x, y, z, col, u, v = struct.unpack_from('<3fI2f', raw, vb_fo + vi * 24)
        px = x + x_offset
        py = y + y_offset + extra_y
        pz = z + z_offset
        if has_yaw:
            px, pz = px * cy + pz * sy, -px * sy + pz * cy
        if clamp_r > 0.0:
            r = math.hypot(px, pz)
            if r > clamp_r:
                f = clamp_r / r
                px *= f; pz *= f
        r2 = px * px + pz * pz
        if r2 < best_r2:
            best_r2 = r2; u_ref = u; v_ref = v
        verts_tmp.append((px, py, pz, col, u, v))

    u_shift = float(math.floor(u_ref)) if abs(u_ref) > 16.0 else 0.0
    v_shift = float(math.floor(v_ref)) if abs(v_ref) > 16.0 else 0.0

    # Vertex 0 is permanent sentinel 0xD250CAFE; vertices 1..nv are the animated ocean mesh
    out_nv = nv + 1
    vb = bytearray(out_nv * 20)
    struct.pack_into('>3fI2e', vb, 0, 0.0, -500.0, 0.0, 0xD250CAFE, 0.0, 0.0)
    for vi, (px, py, pz, col, u, v) in enumerate(verts_tmp):
        bcol = _boost_vcolor(col, vcolor_mult)
        uu = _clamp_f16(u - u_shift)
        vv = _clamp_f16(v - v_shift)
        struct.pack_into('>3fI2e', vb, (vi + 1) * 20, px, py, pz, bcol, uu, vv)

    idxs = [idx + 1 for idx in raw_idxs]
    mat = {
        'tex0': tex0,
        'alpha_mode': alpha_mode,
        'shader': 0x04,
        'cull': 0,
        'zwrite': False,
        'dedicated_vb': True,
        'custom_tag': custom_tag,
    }
    if own_bias:
        mat['lod_bias'] = -0.5 * _sharper(mdl, pos, f"stage_BC.xpr, part {oi}", log)
    return (bytes(vb), out_nv, idxs, mat)


def _build_dynamic_bc_foam_meshes(raw, x_offset=0.0, y_offset=0.0, z_offset=0.0, yaw_deg=0.0):
    """Build dedicated dynamic VBUFs for BC shoreline surf foam (obj[285,289,...,325] grouped by tex 7,8,9)
    with separated inner/outer Y heights (zero Z-fighting!) and sentinel vertex 0 so C++ animates wave lapping."""
    common0, usz = struct.unpack_from('<II', raw, 0x0C)
    mdl = raw[0x14:0x14 + usz]
    n_obj = struct.unpack_from('<I', mdl, 4)[0]
    obj_ptrs = struct.unpack_from(f'<{n_obj}I', mdl, 0x14)
    cy = math.cos(math.radians(yaw_deg))
    sy = math.sin(math.radians(yaw_deg))
    has_yaw = abs(yaw_deg) > 1e-6

    # Inner rings (285, 293, 301, 309, 317, 325) at +0.030m, outer rings (289, 297, 305, 313, 321) at +0.038m
    ring_ois = [oi for oi in range(285, 329, 4)]
    outer_set = {289, 297, 305, 313, 321}
    per_tex = {7: ([], []), 8: ([], []), 9: ([], [])}  # tex -> (verts_list, idxs_list)

    for oi in ring_ois:
        ptr = obj_ptrs[oi]
        nxt_ptr = (obj_ptrs[oi + 1] - 0x14) if oi + 1 < n_obj else len(mdl)
        slots = [struct.unpack_from('<4I', mdl, ptr + 0x0C + s * 16) for s in range(8)]
        nv, vb_fo, total_nidx, idx_off = slots[0]
        extra_y = 0.042 if oi in outer_set else 0.036
        pos = ptr + 0x90
        while pos + 4 <= nxt_ptr:
            sz = struct.unpack_from('<I', mdl, pos)[0]
            if sz == 0x12345678 or sz == 0 or pos + sz > nxt_ptr:
                break
            istart, icnt, flg, _ = struct.unpack_from('<4I', mdl, pos + sz - 0x10)
            diff = struct.unpack_from('<4f', mdl, pos + 0x20)
            ntex = struct.unpack_from('<I', mdl, pos + 0x60)[0]
            tex0 = struct.unpack_from('<I', mdl, pos + 0x6C)[0] if ntex else -1
            pos += sz
            if tex0 not in per_tex or icnt == 0 or istart + icnt + 2 > total_nidx:
                continue
            raw_idxs = struct.unpack_from(f'<{icnt + 2}H', raw, idx_off + istart * 2)
            used = sorted(set(raw_idxs))
            vlist, ilist = per_tex[tex0]
            base_v = 1 + len(vlist)  # +1 for permanent sentinel vertex 0
            remap = {old: base_v + k for k, old in enumerate(used)}
            for old_vi in used:
                x, y, z, nx, ny, nz, u, v = struct.unpack_from('<8f', raw, vb_fo + old_vi * 32)
                px = x + x_offset
                py = y + y_offset + extra_y
                pz = z + z_offset
                if has_yaw:
                    px, pz = px * cy + pz * sy, -px * sy + pz * cy
                col = _bake_lit_color(nx, ny, nz, diff)
                # Keep shoreline foam crisp white with gentle transparency
                col = (0xE8 << 24) | (col & 0x00FFFFFF)
                vlist.append((px, py, pz, col, _clamp_f16(u), _clamp_f16(v)))
            mapped = [remap[x] for x in raw_idxs]
            if ilist:
                ilist.append(ilist[-1])
                ilist.append(mapped[0])
                if len(ilist) & 1:
                    ilist.append(mapped[0])
            ilist.extend(mapped)

    tag_map = {7: 0xD2F90006, 8: 0xD2F90007, 9: 0xD2F90008}
    out = []
    for tex0 in (7, 8, 9):
        vlist, ilist = per_tex[tex0]
        if not vlist or not ilist:
            continue
        out_nv = 1 + len(vlist)
        vb = bytearray(out_nv * 20)
        struct.pack_into('>3fI2e', vb, 0, 0.0, -500.0, 0.0, 0xD250CAFE, 0.0, 0.0)
        for vi, (px, py, pz, col, u, v) in enumerate(vlist):
            struct.pack_into('>3fI2e', vb, (vi + 1) * 20, px, py, pz, col, u, v)
        mat = {
            'tex0': tex0,
            'alpha_mode': 2,
            'shader': 0x04,
            'cull': 0,
            'zwrite': False,
            'dedicated_vb': True,
            'custom_tag': tag_map[tex0],
        }
        out.append((bytes(vb), out_nv, ilist, mat))
    return out


def _build_dynamic_bc_gulls_mesh(raw, n_gulls=10, custom_tag=0xD2F90005):
    """Build a dedicated dynamic VBUF containing n_gulls copies of DOA2U's 3 exact morph-target seagull
    frames (obj[165] UP, obj[176] LEVEL, obj[184] DOWN — all 122 verts & identical 328 indices, tex 21).
    Vertex 0 is permanent sentinel 0xD250CAFE; copies 0/1/2 store exact local UP/LEVEL/DOWN poses so C++
    snapshots all 3 morph targets once and smoothly interpolates real DOA2U wing flaps on all 10 gulls!"""
    common0, usz = struct.unpack_from('<II', raw, 0x0C)
    mdl = raw[0x14:0x14 + usz]
    n_obj = struct.unpack_from('<I', mdl, 4)[0]
    obj_ptrs = struct.unpack_from(f'<{n_obj}I', mdl, 0x14)

    pose_ois = (165, 176, 184)
    poses = []
    raw_idxs = None
    tex0 = 21
    nv = 0
    for oi in pose_ois:
        ptr = obj_ptrs[oi]
        slots = [struct.unpack_from('<4I', mdl, ptr + 0x0C + s * 16) for s in range(8)]
        p_nv, vb_fo, _, idx_off = slots[0]
        if raw_idxs is None:
            pos = ptr + 0x90
            sz = struct.unpack_from('<I', mdl, pos)[0]
            istart, icnt, _, _ = struct.unpack_from('<4I', mdl, pos + sz - 0x10)
            tex0 = struct.unpack_from('<I', mdl, pos + 0x6C)[0]
            raw_idxs = struct.unpack_from(f'<{icnt + 2}H', raw, idx_off + istart * 2)
            nv = p_nv
        if p_nv != nv:
            raise ValueError(f"gull pose obj[{oi}] has {p_nv} points, not {nv}")
        verts = []
        for vi in range(nv):
            x, y, z, nx, ny, nz, u, v = struct.unpack_from('<8f', raw, vb_fo + vi * 32)
            lum = max(0.76, min(1.0, 0.84 + 0.16 * ny))
            c8 = int(round(lum * 255.0))
            col = (0xFF << 24) | (c8 << 16) | (c8 << 8) | c8
            verts.append((x, y, z, col, _clamp_f16(u), _clamp_f16(v)))
        # Append 2 tiny domed 6-sided 3D circular eye beads (+14 verts -> 136 verts/gull) right onto
        # the left & right upper-side head triangles tri(25,27,38) & tri(91,92,98), sampling the crisp
        # glossy eye swatch in the unused bottom-left corner of tex 21 (px (48, 464), r=24px).
        # This keeps the underside chin 100% pure white with zero planar-UV projection!
        raw_xyz = [struct.unpack_from('<3f', raw, vb_fo + vi * 32) for vi in range(nv)]
        for side_sgn, (ia, ib, ic) in ((-1.0, (25, 27, 38)), (+1.0, (91, 92, 98))):
            pa, pb, pc = raw_xyz[ia], raw_xyz[ib], raw_xyz[ic]
            # Centroid slightly closer to brow v27/v92, facing outward-and-upward
            cx_ = 0.28 * pa[0] + 0.42 * pb[0] + 0.30 * pc[0]
            cy_ = 0.28 * pa[1] + 0.42 * pb[1] + 0.30 * pc[1]
            cz_ = 0.28 * pa[2] + 0.42 * pb[2] + 0.30 * pc[2]
            e1 = (pb[0] - pa[0], pb[1] - pa[1], pb[2] - pa[2])
            e2 = (pc[0] - pa[0], pc[1] - pa[1], pc[2] - pa[2])
            # Outward head normal (ensure sign matches side_sgn on X!)
            nx_ = e1[1] * e2[2] - e1[2] * e2[1]
            ny_ = e1[2] * e2[0] - e1[0] * e2[2]
            nz_ = e1[0] * e2[1] - e1[1] * e2[0]
            if nx_ * side_sgn < 0.0:
                nx_, ny_, nz_ = -nx_, -ny_, -nz_
            nl = math.sqrt(nx_ * nx_ + ny_ * ny_ + nz_ * nz_) or 1.0
            nx_, ny_, nz_ = nx_ / nl, ny_ / nl, nz_ / nl
            # Orthonormal tangent axes on eye plane: u_axis ~ forward (+Z), v_axis ~ up (+Y)
            # Project (0, 0, 1) onto plane perpendicular to N
            dz = nz_
            ux, uy, uz = -dz * nx_, -dz * ny_, 1.0 - dz * nz_
            ul = math.sqrt(ux * ux + uy * uy + uz * uz) or 1.0
            ux, uy, uz = ux / ul, uy / ul, uz / ul
            vx = ny_ * uz - nz_ * uy
            vy = nz_ * ux - nx_ * uz
            vz = nx_ * uy - ny_ * ux
            if vy < 0.0:
                vx, vy, vz = -vx, -vy, -vz
            eye_r = 0.0155
            uv_cx, uv_cy, uv_r = 48.0 / 512.0, 464.0 / 512.0, 22.0 / 512.0
            # Center vertex (domed +6mm proud of cheek)
            verts.append((
                cx_ + nx_ * 0.006, cy_ + ny_ * 0.006, cz_ + nz_ * 0.006,
                0xFFFFFFFF, _clamp_f16(uv_cx), _clamp_f16(uv_cy),
            ))
            # 6 rim vertices (+2.5mm proud of cheek, flush against head)
            for ri in range(6):
                ang = ri * (2.0 * math.pi / 6.0)
                ca, sa = math.cos(ang), math.sin(ang)
                px_ = cx_ + nx_ * 0.0025 + (ux * ca + vx * sa) * eye_r
                py_ = cy_ + ny_ * 0.0025 + (uy * ca + vy * sa) * eye_r
                pz_ = cz_ + nz_ * 0.0025 + (uz * ca + vz * sa) * eye_r
                # Map rim to circular swatch edge (flip U on right side so catchlight faces forward on both eyes!)
                eu = uv_cx + (-ca * uv_r)
                ev = uv_cy + (-sa * uv_r)
                verts.append((px_, py_, pz_, 0xFFFFFFFF, _clamp_f16(eu), _clamp_f16(ev)))
        poses.append(verts)

    # Append degenerate-bridged triangle strips for the 2 6-sided eye beads (verts nv..nv+6 and nv+7..nv+13)
    full_idxs = list(raw_idxs)
    for eye_base in (nv, nv + 7):
        for ri in range(6):
            tri = (eye_base, eye_base + 1 + ri, eye_base + 1 + ((ri + 1) % 6))
            full_idxs.append(full_idxs[-1])
            full_idxs.append(tri[0])
            if len(full_idxs) & 1:
                full_idxs.append(tri[0])
            full_idxs.extend(tri)
    nv_total = nv + 14

    out_nv = 1 + n_gulls * nv_total
    vb = bytearray(out_nv * 20)
    struct.pack_into('>3fI2e', vb, 0, 0.0, -500.0, 0.0, 0xD250CAFE, 0.0, 0.0)
    idxs = []
    for gi in range(n_gulls):
        base_v = 1 + gi * nv_total
        src_verts = poses[gi] if gi < 3 else poses[1]
        for vi, (x, y, z, col, u, v) in enumerate(src_verts):
            # Copies 0/1/2 store exact local UP/LEVEL/DOWN poses; copies 3..n_gulls-1 start parked below stage
            py = y if gi < 3 else -500.0
            struct.pack_into('>3fI2e', vb, (base_v + vi) * 20, x, py, z, col, u, v)
        if idxs:
            idxs.append(idxs[-1])
            idxs.append(base_v + full_idxs[0])
            if len(idxs) & 1:
                idxs.append(base_v + full_idxs[0])
        idxs.extend(base_v + x for x in full_idxs)

    mat = {
        'tex0': tex0,
        'alpha_mode': 0,
        'shader': 0x04,
        'cull': 0,
        'zwrite': True,
        'dedicated_vb': True,
        'custom_tag': custom_tag,
    }
    return (bytes(vb), out_nv, idxs, mat)


def _build_dynamic_bc_palm_fronds(raw, x_offset=0.0, y_offset=0.0, z_offset=0.0, yaw_deg=0.0, *, tables):
    """Build 2 dedicated dynamic cutout VBUFs (tex 29 tag 0xD2F9000A, tex 30 tag 0xD2F9000B) for all
    6 BC hero beach palm crowns (obj[236..243]) so C++ sways fronds smoothly in tropical trade winds."""
    common0, usz = struct.unpack_from('<II', raw, 0x0C)
    mdl = raw[0x14:0x14 + usz]
    n_obj = struct.unpack_from('<I', mdl, 4)[0]
    obj_ptrs = struct.unpack_from(f'<{n_obj}I', mdl, 0x14)
    cy = math.cos(math.radians(yaw_deg))
    sy = math.sin(math.radians(yaw_deg))
    has_yaw = abs(yaw_deg) > 1e-6

    # Pre-read local frond meshes obj[236..243]
    frond_cache = {}
    for oi in range(236, 244):
        ptr = obj_ptrs[oi]
        slots = [struct.unpack_from('<4I', mdl, ptr + 0x0C + s * 16) for s in range(8)]
        nv, vb_fo, _, idx_off = slots[0]
        pos = ptr + 0x90
        sz = struct.unpack_from('<I', mdl, pos)[0]
        istart, icnt, _, _ = struct.unpack_from('<4I', mdl, pos + sz - 0x10)
        diff = struct.unpack_from('<4f', mdl, pos + 0x20)
        tex0 = struct.unpack_from('<I', mdl, pos + 0x6C)[0]
        raw_idxs = struct.unpack_from(f'<{icnt + 2}H', raw, idx_off + istart * 2)
        verts = [struct.unpack_from('<8f', raw, vb_fo + vi * 32) for vi in range(nv)]
        frond_cache[oi] = (verts, raw_idxs, diff, tex0)

    per_tex = {29: ([], []), 30: ([], [])}
    crowns, ring = hero_crowns(tables)
    for palm_i, (trunk_obj, tpos, trot) in enumerate(hero_palms(tables)):
        cx, cy_, cz = crowns[trunk_obj]
        t_mat = _euler_yxz_matrix(*trot)
        for fi, (dy, pitch, yaw, fsc) in enumerate(ring):
            lx, ly, lz = _mat3_vec(t_mat, cx, cy_ + dy, cz)
            fpos = (tpos[0] + lx, tpos[1] + ly, tpos[2] + lz)
            f_mat = _mat3_mul(t_mat, _euler_yxz_matrix(pitch, yaw, 0.0))
            frond_set = (236, 237, 238, 239) if (fi & 1) == 0 else (240, 241, 242, 243)
            for fobj in frond_set:
                verts, raw_idxs, diff, tex0 = frond_cache[fobj]
                vlist, ilist = per_tex[tex0]
                base_v = 1 + len(vlist)
                for x, y, z, nx, ny, nz, u, v in verts:
                    wx, wy, wz = _mat3_vec(f_mat, x * fsc, y * fsc, z * fsc)
                    wx += fpos[0] + x_offset
                    wy += fpos[1] + y_offset
                    wz += fpos[2] + z_offset
                    wnx, wny, wnz = _mat3_vec(f_mat, nx, ny, nz)
                    if has_yaw:
                        wx, wz = wx * cy + wz * sy, -wx * sy + wz * cy
                        wnx, wnz = wnx * cy + wnz * sy, -wnx * sy + wnz * cy
                    col = _bake_lit_color(wnx, wny, wnz, diff)
                    # Encode palm_i (0..5) in top alpha bits (0xF0 + palm_i); C++ restores 0xFF on snapshot!
                    col = ((0xF0 + palm_i) << 24) | (col & 0x00FFFFFF)
                    vlist.append((wx, wy, wz, col, _clamp_f16(u), _clamp_f16(v)))
                mapped = [base_v + idx for idx in raw_idxs]
                if ilist:
                    ilist.append(ilist[-1])
                    ilist.append(mapped[0])
                    if len(ilist) & 1:
                        ilist.append(mapped[0])
                ilist.extend(mapped)

    out = []
    for tex0, ctag in ((29, 0xD2F9000A), (30, 0xD2F9000B)):
        vlist, ilist = per_tex[tex0]
        if not vlist or not ilist:
            continue
        out_nv = 1 + len(vlist)
        vb = bytearray(out_nv * 20)
        struct.pack_into('>3fI2e', vb, 0, 0.0, -500.0, 0.0, 0xD250CAFE, 0.0, 0.0)
        for vi, (px, py, pz, col, u, v) in enumerate(vlist):
            struct.pack_into('>3fI2e', vb, (vi + 1) * 20, px, py, pz, col, u, v)
        mat = {
            'tex0': tex0,
            'alpha_mode': 1,
            'shader': 0x04,
            'cull': 0,
            'zwrite': True,
            'dedicated_vb': True,
            'custom_tag': ctag,
        }
        out.append((bytes(vb), out_nv, ilist, mat))
    return out


def _build_dynamic_bc_instanced_prop(raw, oi, target_tex, n_copies, custom_tag, scale=1.0, ambient_boost=0.58, subdivide=False, color_match_mesh=None):
    """Build a dedicated dynamic VBUF with n_copies of a local BC prop (e.g. obj[216] coconut or obj[0] rubber duck).
    Copy 0 stores exact local vertices; copies 1..n_copies-1 start parked at y=-500 until C++ animates them."""
    common0, usz = struct.unpack_from('<II', raw, 0x0C)
    mdl = raw[0x14:0x14 + usz]
    n_obj = struct.unpack_from('<I', mdl, 4)[0]
    obj_ptrs = struct.unpack_from(f'<{n_obj}I', mdl, 0x14)
    ptr = obj_ptrs[oi]
    nxt_ptr = (obj_ptrs[oi + 1] - 0x14) if oi + 1 < n_obj else len(mdl)
    slots = [struct.unpack_from('<4I', mdl, ptr + 0x0C + s * 16) for s in range(8)]
    nv, vb_fo, total_nidx, idx_off = slots[0]

    combined_idxs = []
    pos = ptr + 0x90
    while pos + 4 <= nxt_ptr:
        sz = struct.unpack_from('<I', mdl, pos)[0]
        if sz == 0x12345678 or sz == 0 or pos + sz > nxt_ptr:
            break
        istart, icnt, _, _ = struct.unpack_from('<4I', mdl, pos + sz - 0x10)
        ntex = struct.unpack_from('<I', mdl, pos + 0x60)[0]
        tex0 = struct.unpack_from('<I', mdl, pos + 0x6C)[0] if ntex else -1
        pos += sz
        if tex0 != target_tex or icnt == 0 or istart + icnt + 2 > total_nidx:
            continue
        sub = struct.unpack_from(f'<{icnt + 2}H', raw, idx_off + istart * 2)
        if combined_idxs:
            combined_idxs.append(combined_idxs[-1])
            combined_idxs.append(sub[0])
            if len(combined_idxs) & 1:
                combined_idxs.append(sub[0])
        combined_idxs.extend(sub)

    used = sorted(set(combined_idxs))
    remap = {old: new for new, old in enumerate(used)}
    local_idxs = [remap[x] for x in combined_idxs]
    raw_verts = []
    for old_vi in used:
        x, y, z, nx, ny, nz, u, v = struct.unpack_from('<8f', raw, vb_fo + old_vi * 32)
        raw_verts.append((x * scale, y * scale, z * scale, nx, ny, nz, u, v))

    if subdivide:
        raw_verts, local_idxs = _subdivide_strip_loop(raw_verts, local_idxs, smooth_strength=0.82)

    ref_verts = []
    if color_match_mesh is not None:
        rvb, rnv, _, _ = color_match_mesh
        # Copy 0 of the reference prop starts at vertex 1 (vertex 0 is sentinel)
        per_copy = (rnv - 1) // n_copies if n_copies > 0 else (rnv - 1)
        for ri in range(1, 1 + per_copy):
            rx_, ry_, rz_, rcol_, _, _ = struct.unpack_from('>3fI2e', rvb, ri * 20)
            ref_verts.append((rx_, ry_, rz_, rcol_))

    local_verts = []
    for x, y, z, nx, ny, nz, u, v in raw_verts:
        ndotl = max(0.0, nx * 0.45 + ny * 0.75 + nz * 0.48)
        lum = min(1.0, ambient_boost + (1.0 - ambient_boost) * ndotl)
        c8 = int(round(lum * 255.0))
        col = (0xFF << 24) | (c8 << 16) | (c8 << 8) | c8
        if ref_verts:
            best_d2 = 1e9
            best_c = col
            for rx_, ry_, rz_, rcol_ in ref_verts:
                d2 = (rx_ - x) ** 2 + (ry_ - y) ** 2 + (rz_ - z) ** 2
                if d2 < best_d2:
                    best_d2 = d2
                    best_c = rcol_
            if best_d2 < 1e-4:
                col = best_c
        local_verts.append((x, y, z, col, _clamp_f16(u), _clamp_f16(v)))

    unv = len(local_verts)
    out_nv = 1 + n_copies * unv
    vb = bytearray(out_nv * 20)
    struct.pack_into('>3fI2e', vb, 0, 0.0, -500.0, 0.0, 0xD250CAFE, 0.0, 0.0)
    idxs = []
    for ci in range(n_copies):
        base_v = 1 + ci * unv
        for vi, (x, y, z, col, u, v) in enumerate(local_verts):
            py = y if ci == 0 else -500.0
            struct.pack_into('>3fI2e', vb, (base_v + vi) * 20, x, py, z, col, u, v)
        if idxs:
            idxs.append(idxs[-1])
            idxs.append(base_v + local_idxs[0])
            if len(idxs) & 1:
                idxs.append(base_v + local_idxs[0])
        idxs.extend(base_v + x for x in local_idxs)

    mat = {
        'tex0': target_tex,
        'alpha_mode': 0,
        'shader': 0x04,
        'cull': 0,
        'zwrite': True,
        'dedicated_vb': True,
        'custom_tag': custom_tag,
    }
    return (bytes(vb), out_nv, idxs, mat)


def _build_dynamic_bc_sails(raw, doa2u_dat_raw, custom_tag=0xD2F90033,
                            x_offset=0.0, y_offset=0.0, z_offset=0.0, yaw_deg=0.0):
    """Build a dedicated dynamic VBUF for BC's 2 catamaran sails (obj[265] at rec[138..139]) so C++
    animates them with DOA2U's exact 0x167EC0 (0x6EDD10) traveling breeze wave & random gust surge!
    Encodes normalized sail flex weight (0 at mast -> 1 at trailing edge) in alpha byte."""
    common0, usz = struct.unpack_from('<II', raw, 0x0C)
    mdl = raw[0x14:0x14 + usz]
    n_obj = struct.unpack_from('<I', mdl, 4)[0]
    obj_ptrs = struct.unpack_from(f'<{n_obj}I', mdl, 0x14)
    ptr = obj_ptrs[265]
    slots = [struct.unpack_from('<4I', mdl, ptr + 0x0C + s * 16) for s in range(8)]
    nv, vb_fo, total_nidx, idx_off = slots[1]
    pos = ptr + 0x90
    sz = struct.unpack_from('<I', mdl, pos)[0]
    istart, icnt, _, _ = struct.unpack_from('<4I', mdl, pos + sz - 0x10)
    ntex = struct.unpack_from('<I', mdl, pos + 0x60)[0]
    tex0 = struct.unpack_from('<I', mdl, pos + 0x6C)[0] if ntex else 11
    raw_i = struct.unpack_from(f'<{icnt + 2}H', raw, idx_off + istart * 2)
    used = sorted(set(raw_i))
    remap = {old: new for new, old in enumerate(used)}
    local_idxs = [remap[x] for x in raw_i]

    cy = math.cos(math.radians(yaw_deg))
    sy = math.sin(math.radians(yaw_deg))
    sail_local_rot = _mat3_mul(_euler_yxz_matrix(0.0, math.pi, 0.0), _euler_yxz_matrix(0.0, 0.0, math.pi * 0.5))
    p0 = struct.unpack_from('<I', doa2u_dat_raw, 0)[0]

    vlist = []
    idxs = []
    for si, ri in enumerate((138, 139)):
        ro = p0 + 0x40 + ri * 0x40
        px, py, pz, rx, ry, rz, sx, sy_s, sz_s = struct.unpack_from('<9f', doa2u_dat_raw, ro)
        bmat = _euler_zyx_matrix(math.radians(rx), math.radians(ry), math.radians(rz))
        ox, oy, oz = _mat3_vec(bmat, 0.0 * sx, 3.38 * sy_s, 0.25 * sz_s)
        smat = _mat3_mul(bmat, sail_local_rot)
        base_v = 1 + len(vlist)
        for old_vi in used:
            lx, ly, lz, col_raw, u, v = struct.unpack_from('<3fI2f', raw, vb_fo + old_vi * 24)
            # Local sail z runs 0 (luff/mast) -> 2.2 (leech/trailing edge); encode (si<<7 | flex7) in alpha!
            flex = max(0.0, min(1.0, lz / 2.2))
            a8 = ((si & 1) << 7) | min(127, int(round(flex * 127.0)))
            wx0, wy0, wz0 = _mat3_vec(smat, lx * sx, ly * sy_s, lz * sz_s)
            wx = px + ox + wx0
            wy = py + oy + wy0 + y_offset
            wz = pz + oz + wz0
            rxp = wx * cy + wz * sy + x_offset
            rzp = -wx * sy + wz * cy + z_offset
            bcol = _boost_vcolor(col_raw, 1.25)
            col = (a8 << 24) | (bcol & 0x00FFFFFF)
            vlist.append((rxp, wy, rzp, col, _clamp_f16(u), _clamp_f16(v)))
        mapped = [base_v + x for x in local_idxs]
        if idxs:
            idxs.append(idxs[-1])
            idxs.append(mapped[0])
            if len(idxs) & 1:
                idxs.append(mapped[0])
        idxs.extend(mapped)

    out_nv = 1 + len(vlist)
    vb = bytearray(out_nv * 20)
    struct.pack_into('>3fI2e', vb, 0, 0.0, -500.0, 0.0, 0xD250CAFE, 0.0, 0.0)
    for vi, (px, py, pz, col, u, v) in enumerate(vlist):
        struct.pack_into('>3fI2e', vb, (vi + 1) * 20, px, py, pz, col, u, v)
    mat = {
        'tex0': tex0,
        'alpha_mode': 0,
        'shader': 0x04,
        'cull': 0,
        'zwrite': True,
        'dedicated_vb': True,
        'custom_tag': custom_tag,
    }
    return (bytes(vb), out_nv, idxs, mat)


def _build_dynamic_bc_cloud_refl(tex_idx=15, custom_tag=0xD2F90016):
    """Build a soft drifting ocean sky/cloud reflection ring on BC water (y=+0.020m, tex 15 from obj[77,79,81])."""
    rings = [(26.0, 0x00), (55.0, 0x42), (140.0, 0x48), (340.0, 0x00)]
    segs = 24
    vlist = []
    for r, alpha in rings:
        for si in range(segs + 1):
            ang = 2.0 * math.pi * (si / segs)
            px = math.cos(ang) * r
            pz = math.sin(ang) * r
            u = px * 0.0045
            v = pz * 0.0045
            col = (alpha << 24) | 0xDDEEFF
            vlist.append((px, 0.020, pz, col, _clamp_f16(u), _clamp_f16(v)))
    stride = segs + 1
    idxs = []
    for ri in range(len(rings) - 1):
        first_v = 1 + (ri + 1) * stride
        if idxs:
            idxs.append(idxs[-1])
            idxs.append(first_v)
            if len(idxs) & 1:
                idxs.append(first_v)
        for si in range(segs + 1):
            idxs.append(1 + (ri + 1) * stride + si)
            idxs.append(1 + ri * stride + si)
    out_nv = 1 + len(vlist)
    vb = bytearray(out_nv * 20)
    struct.pack_into('>3fI2e', vb, 0, 0.0, -500.0, 0.0, 0xD250CAFE, 0.0, 0.0)
    for vi, (px, py, pz, col, u, v) in enumerate(vlist):
        struct.pack_into('>3fI2e', vb, (vi + 1) * 20, px, py, pz, col, u, v)
    mat = {
        'tex0': tex_idx,
        'alpha_mode': 2,
        'shader': 0x04,
        'cull': 0,
        'zwrite': False,
        'dedicated_vb': True,
        'custom_tag': custom_tag,
    }
    return (bytes(vb), out_nv, idxs, mat)


# ---- Aquarium ----


def _build_dynamic_sea_swimmer_pack(raw, oi, n_copies, custom_tag, scale=1.0, alpha_mode=0,
                                    sub_tex_filter=None, vcolor_boost=1.0, tint_rgb=(1.0, 1.0, 1.0),
                                    zwrite=None, tex_override=None, fade_boundary=False,
                                    unlit=False, alpha_byte=None):
    """Pack n_copies of a real DOA2U stage_SEA.xpr animated creature or chain-link model (Slot 0 or Slot 1)
    into a dedicated dynamic VBUF. Vertex 0 is permanent sentinel 0xD250CAFE; copy 0 stores exact local
    coordinates so C++ snapshots it once and animates all n_copies with smooth spline swimming / morphs."""
    common0, usz = struct.unpack_from('<II', raw, 0x0C)
    mdl = raw[0x14:0x14 + usz]
    n_obj = struct.unpack_from('<I', mdl, 4)[0]
    obj_ptrs = struct.unpack_from(f'<{n_obj}I', mdl, 0x14)
    ptr = obj_ptrs[oi]
    nxt_ptr = (obj_ptrs[oi + 1] - 0x14) if oi + 1 < n_obj else len(mdl)
    slots = [struct.unpack_from('<4I', mdl, ptr + 0x0C + s * 16) for s in range(8)]
    s_idx = 0 if slots[0][0] > 0 else 1
    nv, vb_fo, total_nidx, idx_off = slots[s_idx]

    sub_idxs = []
    tex0 = -1
    diff = (1.0, 1.0, 1.0, 1.0)
    pos = ptr + 0x90
    while pos + 4 <= nxt_ptr:
        sz = struct.unpack_from('<I', mdl, pos)[0]
        if sz == 0x12345678 or sz == 0 or pos + sz > nxt_ptr:
            break
        istart, icnt, _, _ = struct.unpack_from('<4I', mdl, pos + sz - 0x10)
        d_ = struct.unpack_from('<4f', mdl, pos + 0x20)
        ntex = struct.unpack_from('<I', mdl, pos + 0x60)[0]
        t0 = struct.unpack_from('<I', mdl, pos + 0x6C)[0] if ntex else -1
        pos += sz
        if t0 < 0 or icnt == 0 or istart + icnt + 2 > total_nidx:
            continue
        if sub_tex_filter is not None and t0 != sub_tex_filter:
            continue
        if tex0 < 0:
            tex0 = t0
            diff = d_
        elif t0 != tex0:
            continue
        raw_i = struct.unpack_from(f'<{icnt + 2}H', raw, idx_off + istart * 2)
        if sub_idxs:
            sub_idxs.append(sub_idxs[-1])
            sub_idxs.append(raw_i[0])
            if len(sub_idxs) & 1:
                sub_idxs.append(raw_i[0])
        sub_idxs.extend(raw_i)

    used = sorted(set(sub_idxs))
    remap = {old: new for new, old in enumerate(used)}
    local_idxs = [remap[x] for x in sub_idxs]
    unit_nv = len(used)
    boundary_local = set()
    if fade_boundary:
        edge_cnt = {}
        for k in range(len(local_idxs) - 2):
            a_, b_, c_ = local_idxs[k], local_idxs[k + 1], local_idxs[k + 2]
            if a_ == b_ or b_ == c_ or a_ == c_:
                continue
            for u_, v_ in ((a_, b_), (b_, c_), (c_, a_)):
                e_ = (min(u_, v_), max(u_, v_))
                edge_cnt[e_] = edge_cnt.get(e_, 0) + 1
        for (u_, v_), cnt_ in edge_cnt.items():
            if cnt_ == 1:
                boundary_local.add(u_)
                boundary_local.add(v_)
    unit_verts = []
    tr, tg, tb = tint_rgb
    for new_vi, old_vi in enumerate(used):
        if s_idx == 0:
            x, y, z, nx, ny, nz, u, v = struct.unpack_from('<8f', raw, vb_fo + old_vi * 32)
            if unlit:
                lum = min(1.0, vcolor_boost)
            else:
                # Crisp aquatic top-down lighting (bright dorsal back, cooler shadowed belly)
                ndotl = max(0.0, nx * 0.25 + ny * 0.85 + nz * 0.35)
                lum = min(1.0, (0.56 + 0.44 * ndotl) * vcolor_boost)
            r8 = min(255, int(round(lum * tr * 255.0)))
            g8 = min(255, int(round(lum * tg * 255.0)))
            b8 = min(255, int(round(lum * tb * 255.0)))
            a8 = (0xD8 if alpha_mode == 3 else 0xFF) if alpha_byte is None else alpha_byte
            col = (a8 << 24) | (r8 << 16) | (g8 << 8) | b8
        else:
            x, y, z, col_raw, u, v = struct.unpack_from('<3fI2f', raw, vb_fo + old_vi * 24)
            col = _boost_vcolor(col_raw, 1.35 * vcolor_boost)
            if alpha_mode == 0:
                col = 0xFF000000 | (col & 0x00FFFFFF)
            if fade_boundary and new_vi in boundary_local:
                col = col & 0x00FFFFFF  # Zero alpha on all open caustic-shell edges so zero hard seams ever show!
        unit_verts.append((x * scale, y * scale, z * scale, col, _clamp_f16(u), _clamp_f16(v)))

    out_nv = 1 + n_copies * unit_nv
    vb = bytearray(out_nv * 20)
    struct.pack_into('>3fI2e', vb, 0, 0.0, -500.0, 0.0, 0xD250CAFE, 0.0, 0.0)
    idxs = []
    for ci in range(n_copies):
        base_v = 1 + ci * unit_nv
        for vi, (lx, ly, lz, col, u, v) in enumerate(unit_verts):
            # Copy 0 stores pristine local coords; copies 1..n-1 start parked offscreen
            py = ly if ci == 0 else -500.0
            struct.pack_into('>3fI2e', vb, (base_v + vi) * 20, lx, py, lz, col, u, v)
        if idxs:
            idxs.append(idxs[-1])
            idxs.append(base_v + local_idxs[0])
            if len(idxs) & 1:
                idxs.append(base_v + local_idxs[0])
        idxs.extend(base_v + x for x in local_idxs)

    mat = {
        'tex0': tex0 if tex_override is None else tex_override,
        'alpha_mode': alpha_mode,
        'shader': 0x04,
        'cull': 0,
        'zwrite': (alpha_mode == 0) if zwrite is None else zwrite,
        'dedicated_vb': True,
        'custom_tag': custom_tag,
    }
    return (bytes(vb), out_nv, idxs, mat)


def _build_dynamic_sea_godrays(raw, custom_tag=0xD2F90024):
    """Pack DOA2U Aquarium's 8 scrolling underwater volumetric light shafts (obj[4..11], tex 33, additive)
    into one dedicated dynamic VBUF with per-curtain piece tag (alpha = 0xE0 + k) for exact 0x77ED48 UV scroll."""
    common0, usz = struct.unpack_from('<II', raw, 0x0C)
    mdl = raw[0x14:0x14 + usz]
    n_obj = struct.unpack_from('<I', mdl, 4)[0]
    obj_ptrs = struct.unpack_from(f'<{n_obj}I', mdl, 0x14)
    vlist = []
    idxs = []
    for k, oi in enumerate(range(4, 12)):
        ptr = obj_ptrs[oi]
        slots = [struct.unpack_from('<4I', mdl, ptr + 0x0C + s * 16) for s in range(8)]
        nv, vb_fo, _, idx_off = slots[1]
        pos = ptr + 0x90
        sz = struct.unpack_from('<I', mdl, pos)[0]
        istart, icnt, _, _ = struct.unpack_from('<4I', mdl, pos + sz - 0x10)
        raw_i = struct.unpack_from(f'<{icnt + 2}H', raw, idx_off + istart * 2)
        base_v = 1 + len(vlist)
        tag_a = 0xE0 + k
        for vi in range(nv):
            x, y, z, col, u, v = struct.unpack_from('<3fI2f', raw, vb_fo + vi * 24)
            # Scale RGB by original alpha so the tag byte in alpha doesn't blow out brightness
            orig_a = ((col >> 24) & 0xFF) / 255.0
            bcol = _boost_vcolor(col, 0.85 * max(0.25, orig_a))
            bcol = (tag_a << 24) | (bcol & 0x00FFFFFF)
            vlist.append((x, y, z, bcol, _clamp_f16(u), _clamp_f16(v)))
        mapped = [base_v + x for x in raw_i]
        if idxs:
            idxs.append(idxs[-1])
            idxs.append(mapped[0])
            if len(idxs) & 1:
                idxs.append(mapped[0])
        idxs.extend(mapped)

    out_nv = 1 + len(vlist)
    vb = bytearray(out_nv * 20)
    struct.pack_into('>3fI2e', vb, 0, 0.0, -500.0, 0.0, 0xD250CAFE, 0.0, 0.0)
    for vi, (px, py, pz, col, u, v) in enumerate(vlist):
        struct.pack_into('>3fI2e', vb, (vi + 1) * 20, px, py, pz, col, u, v)
    mat = {
        'tex0': 33,
        'alpha_mode': 3,
        'shader': 0x04,
        'cull': 0,
        'zwrite': False,
        'dedicated_vb': True,
        'custom_tag': custom_tag,
    }
    return (bytes(vb), out_nv, idxs, mat)


def _build_dynamic_sea_uv_obj(raw, oi, extra_y, custom_tag, alpha_mode=3, vcolor_mult=1.0, *, own_bias, log):
    """Pack a single stage_SEA Slot-1 water/caustic mesh (obj[12] surface or obj[15] seafloor caustics)
    into a dedicated dynamic VBUF with clean Y lift so C++ smoothly animates its UVs with zero Z-fighting.
    `own_bias`: with DOA2U's LOD bias, which is another one for obj[12] than for most of the stage."""
    common0, usz = struct.unpack_from('<II', raw, 0x0C)
    mdl = raw[0x14:0x14 + usz]
    n_obj = struct.unpack_from('<I', mdl, 4)[0]
    obj_ptrs = struct.unpack_from(f'<{n_obj}I', mdl, 0x14)
    ptr = obj_ptrs[oi]
    nxt_ptr = (obj_ptrs[oi + 1] - 0x14) if oi + 1 < n_obj else len(mdl)
    slots = [struct.unpack_from('<4I', mdl, ptr + 0x0C + s * 16) for s in range(8)]
    nv, vb_fo, total_nidx, idx_off = slots[1]

    vlist = []
    idxs = []
    tex0 = -1
    pos = ptr + 0x90
    while pos + 4 <= nxt_ptr:
        sz = struct.unpack_from('<I', mdl, pos)[0]
        if sz == 0x12345678 or sz == 0 or pos + sz > nxt_ptr:
            break
        istart, icnt, _, _ = struct.unpack_from('<4I', mdl, pos + sz - 0x10)
        ntex = struct.unpack_from('<I', mdl, pos + 0x60)[0]
        t0 = struct.unpack_from('<I', mdl, pos + 0x6C)[0] if ntex else -1
        pos += sz
        if t0 < 0 or icnt == 0 or istart + icnt + 2 > total_nidx:
            continue
        if tex0 < 0:
            tex0, first = t0, pos - sz
        raw_i = struct.unpack_from(f'<{icnt + 2}H', raw, idx_off + istart * 2)
        used = sorted(set(raw_i))
        base_v = 1 + len(vlist)
        remap = {old: base_v + k for k, old in enumerate(used)}
        for old_vi in used:
            x, y, z, col, u, v = struct.unpack_from('<3fI2f', raw, vb_fo + old_vi * 24)
            bcol = _boost_vcolor(col, vcolor_mult)
            vlist.append((x, y + extra_y, z, bcol, _clamp_f16(u), _clamp_f16(v)))
        mapped = [remap[x] for x in raw_i]
        if idxs:
            idxs.append(idxs[-1])
            idxs.append(mapped[0])
            if len(idxs) & 1:
                idxs.append(mapped[0])
        idxs.extend(mapped)

    out_nv = 1 + len(vlist)
    vb = bytearray(out_nv * 20)
    struct.pack_into('>3fI2e', vb, 0, 0.0, -500.0, 0.0, 0xD250CAFE, 0.0, 0.0)
    for vi, (px, py, pz, col, u, v) in enumerate(vlist):
        struct.pack_into('>3fI2e', vb, (vi + 1) * 20, px, py, pz, col, u, v)
    mat = {
        'tex0': tex0,
        'alpha_mode': alpha_mode,
        'shader': 0x04,
        'cull': 0,
        'zwrite': False,
        'dedicated_vb': True,
        'custom_tag': custom_tag,
    }
    if own_bias and tex0 >= 0:
        mat['lod_bias'] = -0.5 * _sharper(mdl, first, f"stage_SEA.xpr, part {oi}", log)
    return (bytes(vb), out_nv, idxs, mat)


def _build_dynamic_sea_kelp(raw, custom_tag=0xD2F9002C, *, tables):
    """Place DOA2U Aquarium's 5 swaying underwater kelp/coral clusters (obj[88], tex 62) at exact
    DOA2.xbe 0x77EDF0 world coordinates so C++ sways them gently in underwater currents."""
    common0, usz = struct.unpack_from('<II', raw, 0x0C)
    mdl = raw[0x14:0x14 + usz]
    n_obj = struct.unpack_from('<I', mdl, 4)[0]
    obj_ptrs = struct.unpack_from(f'<{n_obj}I', mdl, 0x14)
    ptr = obj_ptrs[88]
    nxt_ptr = obj_ptrs[89] - 0x14
    slots = [struct.unpack_from('<4I', mdl, ptr + 0x0C + s * 16) for s in range(8)]
    nv, vb_fo, total_nidx, idx_off = slots[1]

    sub_idxs = []
    pos = ptr + 0x90
    while pos + 4 <= nxt_ptr:
        sz = struct.unpack_from('<I', mdl, pos)[0]
        if sz == 0x12345678 or sz == 0 or pos + sz > nxt_ptr:
            break
        istart, icnt, _, _ = struct.unpack_from('<4I', mdl, pos + sz - 0x10)
        pos += sz
        if icnt == 0 or istart + icnt + 2 > total_nidx:
            continue
        raw_i = struct.unpack_from(f'<{icnt + 2}H', raw, idx_off + istart * 2)
        if sub_idxs:
            sub_idxs.append(sub_idxs[-1])
            sub_idxs.append(raw_i[0])
            if len(sub_idxs) & 1:
                sub_idxs.append(raw_i[0])
        sub_idxs.extend(raw_i)

    used = sorted(set(sub_idxs))
    remap = {old: new for new, old in enumerate(used)}
    local_idxs = [remap[x] for x in sub_idxs]
    unit_verts = []
    for old_vi in used:
        x, y, z, col, u, v = struct.unpack_from('<3fI2f', raw, vb_fo + old_vi * 24)
        bcol = _boost_vcolor(col, 1.40)
        unit_verts.append((x, y, z, bcol, _clamp_f16(u), _clamp_f16(v)))

    # Exact DOA2.xbe 0x77EDF0 positions; height (slightly below the glass floor / surrounding tank) and turn are ours
    ky = -0.04
    vlist = []
    idxs = []
    for (kx, kz), yaw in zip(tables['KelpSpots'].tolist(), (0.0, 1.25, 2.50, 3.75, 5.00)):
        cy, sy = math.cos(yaw), math.sin(yaw)
        base_v = 1 + len(vlist)
        for lx, ly, lz, col, u, v in unit_verts:
            wx = kx + lx * cy + lz * sy
            wy = ky + ly
            wz = kz - lx * sy + lz * cy
            vlist.append((wx, wy, wz, col, u, v))
        mapped = [base_v + x for x in local_idxs]
        if idxs:
            idxs.append(idxs[-1])
            idxs.append(mapped[0])
            if len(idxs) & 1:
                idxs.append(mapped[0])
        idxs.extend(mapped)

    out_nv = 1 + len(vlist)
    vb = bytearray(out_nv * 20)
    struct.pack_into('>3fI2e', vb, 0, 0.0, -500.0, 0.0, 0xD250CAFE, 0.0, 0.0)
    for vi, (px, py, pz, col, u, v) in enumerate(vlist):
        struct.pack_into('>3fI2e', vb, (vi + 1) * 20, px, py, pz, col, u, v)
    mat = {
        'tex0': 62,
        'alpha_mode': 1,
        'shader': 0x04,
        'cull': 0,
        'zwrite': True,
        'dedicated_vb': True,
        'custom_tag': custom_tag,
    }
    return (bytes(vb), out_nv, idxs, mat)


# ---- pictures and sky domes made by formula ----


def _make_solid_white_tex():
    """16x16 solid white DXT1 texture for sky dome / vertex-colored geometry."""
    # DXT1 4x4 blocks: 4x4 blocks = 16 blocks, each 8 bytes: c0=0xFFFF, c1=0xFFFF, bits=0
    return (0x0C, 16, 16, struct.pack('<2HI', 0xFFFF, 0xFFFF, 0) * 16)


def _swizzle_xbox1_a8r8g8b8(linear_rgba, w, h):
    """Swizzle linear A8R8G8B8 bytes into Xbox 1 Morton order so tile_texture_360 unswizzles them cleanly."""
    out = bytearray(w * h * 4)
    mask_x = mask_y = 0
    bit = 1
    mx, my = w, h
    while mx > 1 or my > 1:
        if mx > 1:
            mask_x |= bit; bit <<= 1; mx >>= 1
        if my > 1:
            mask_y |= bit; bit <<= 1; my >>= 1
    for y in range(h):
        yv = 0; ty = y; m = mask_y
        while m:
            lsb = m & -m
            if ty & 1: yv |= lsb
            ty >>= 1; m &= ~lsb
        for x in range(w):
            xv = 0; tx = x; m = mask_x
            while m:
                lsb = m & -m
                if tx & 1: xv |= lsb
                tx >>= 1; m &= ~lsb
            di = (yv | xv) * 4
            si = (y * w + x) * 4
            out[di:di+4] = linear_rgba[si:si+4]
    return bytes(out)


def _make_snowflake_tex():
    """32x32 pure-white soft radial Gaussian snowflake (A8R8G8B8) with zero dark outline."""
    w = h = 32
    lin = bytearray(w * h * 4)
    for y in range(h):
        dy = (y + 0.5) / h * 2.0 - 1.0
        for x in range(w):
            dx = (x + 0.5) / w * 2.0 - 1.0
            r2 = dx * dx + dy * dy
            a = 0 if r2 >= 1.0 else int(round(255.0 * math.exp(-4.2 * r2)))
            # Xbox 1 A8R8G8B8 little-endian byte order: B, G, R, A
            o = (y * w + x) * 4
            lin[o + 0] = 255
            lin[o + 1] = 255
            lin[o + 2] = 255
            lin[o + 3] = a
    return (0x06, w, h, _swizzle_xbox1_a8r8g8b8(lin, w, h))


def _make_breath_vapor_tex():
    """32x32 soft organic cloudy translucent white vapor puff (A8R8G8B8) for fighter cold breath."""
    w = h = 32
    lin = bytearray(w * h * 4)
    for y in range(h):
        dy = (y + 0.5) / h * 2.0 - 1.0
        for x in range(w):
            dx = (x + 0.5) / w * 2.0 - 1.0
            # Multi-lobe soft cloud silhouette (so puffs look like wispy steam, not hard circles)
            d0 = dx * dx + dy * dy
            d1 = (dx - 0.24) ** 2 + (dy + 0.14) ** 2
            d2 = (dx + 0.22) ** 2 + (dy - 0.16) ** 2
            d3 = (dx + 0.10) ** 2 + (dy + 0.24) ** 2
            cloud = (
                0.55 * math.exp(-3.4 * d0)
                + 0.24 * math.exp(-5.2 * d1)
                + 0.22 * math.exp(-5.0 * d2)
                + 0.18 * math.exp(-5.6 * d3)
            )
            edge_fade = max(0.0, 1.0 - max(0.0, math.sqrt(d0) - 0.55) / 0.45)
            a = 0 if d0 >= 1.0 else min(255, int(round(235.0 * cloud * edge_fade)))
            o = (y * w + x) * 4
            lin[o + 0] = 255
            lin[o + 1] = 252
            lin[o + 2] = 248
            lin[o + 3] = a
    return (0x06, w, h, _swizzle_xbox1_a8r8g8b8(lin, w, h))


def _make_footprint_tex():
    """32x32 soft oval snow boot-imprint texture (A8R8G8B8) with feathered edges for GL1 snow trails."""
    w = h = 32
    lin = bytearray(w * h * 4)
    for y in range(h):
        dy = (y + 0.5) / h * 2.0 - 1.0
        for x in range(w):
            dx = (x + 0.5) / w * 2.0 - 1.0
            r2 = (dx * 1.25) ** 2 + (dy * 0.92) ** 2
            a = 0 if r2 >= 1.0 else int(round(195.0 * math.exp(-3.1 * r2)))
            # Crisp recessed snow-shadow blue-grey (Xbox 1 A8R8G8B8 LE: B, G, R, A)
            o = (y * w + x) * 4
            lin[o + 0] = 98
            lin[o + 1] = 72
            lin[o + 2] = 52
            lin[o + 3] = min(255, int(round(a * 1.25)))
    return (0x06, w, h, _swizzle_xbox1_a8r8g8b8(lin, w, h))


def _make_reflection_tex():
    """32x64 soft vertical silhouette-reflection texture (A8R8G8B8) for GL2 ice & BC shallow water."""
    w, h = 32, 64
    lin = bytearray(w * h * 4)
    for y in range(h):
        # v=0 near feet (stronger), v=1 stretched head tip (fades smoothly to 0)
        vy = (y + 0.5) / h
        dy = (vy - 0.36) * 1.55
        for x in range(w):
            dx = (x + 0.5) / w * 2.0 - 1.0
            # Narrower near head/feet, slightly wider at torso
            width_scale = 0.72 + 0.28 * math.sin(min(1.0, vy) * math.pi)
            r2 = (dx / max(0.25, width_scale)) ** 2 + dy * dy
            taper = max(0.0, 1.0 - vy) ** 0.75 * min(1.0, vy * 5.0)
            a = 0 if r2 >= 1.15 else int(round(165.0 * math.exp(-2.8 * r2) * taper))
            o = (y * w + x) * 4
            lin[o + 0] = 255
            lin[o + 1] = 255
            lin[o + 2] = 255
            lin[o + 3] = a
    return (0x06, w, h, _swizzle_xbox1_a8r8g8b8(lin, w, h))


def _make_alpine_flare_tex():
    """64x64 soft centered circular alpine sun-glow & lens-flare bokeh texture (A8R8G8B8, zero hard edges)."""
    w, h = 64, 64
    lin = bytearray(w * h * 4)
    for y in range(h):
        dy = (y + 0.5) / h * 2.0 - 1.0
        for x in range(w):
            dx = (x + 0.5) / w * 2.0 - 1.0
            r = math.sqrt(dx * dx + dy * dy)
            if r >= 0.98:
                a = 0
            else:
                core = math.exp(-4.8 * r * r)
                ring = 0.28 * math.exp(-32.0 * (r - 0.62) ** 2)
                edge_fade = max(0.0, 1.0 - max(0.0, (r - 0.78) / 0.20))
                a = int(round(255.0 * min(1.0, (core + ring) * edge_fade)))
            o = (y * w + x) * 4
            lin[o + 0] = 255
            lin[o + 1] = 255
            lin[o + 2] = 255
            lin[o + 3] = a
    return (0x06, w, h, _swizzle_xbox1_a8r8g8b8(lin, w, h))


def _make_rt_target_tex(w=256, h=256):
    """256x256 A8R8G8B8 render-target resolve texture (1-element linear list: max_mip=0, skipped by HD upscalers)."""
    return (0x06, w, h, [bytes(w * h * 4)])


def _make_flat_normal_tex():
    """16x16 flat tangent normal map (BGRA=0xFF,0x80,0x80,0xFF) for ScreenBlend planar mirror reflection."""
    return (0x06, 16, 16, [bytes([0xFF, 0x80, 0x80, 0xFF]) * (16 * 16)])


def _build_sky_dome(white_tex_idx, sky_mode='winter', radius=720.0, tier=0, custom_tag=0):
    """Build a smooth gradient sky dome (no black sky clear gaps!)."""
    if sky_mode == 'tropical':
        c_top = (35, 130, 235)
        c_mid = (115, 195, 248)
        c_hor = (210, 238, 255)
        c_bot = (28, 95, 160)
    elif sky_mode == 'alpine_clear':
        c_top = (42, 110, 206)
        c_mid = (112, 172, 236)
        c_hor = (204, 228, 248)
        c_bot = (138, 164, 194)
    elif sky_mode == 'cavern':
        c_top = (88, 118, 148)
        c_mid = (120, 152, 180)
        c_hor = (158, 184, 206)
        c_bot = (78, 108, 136)
    elif sky_mode == 'aquarium':
        c_top = (56, 168, 212)
        c_mid = (16, 92, 148)
        c_hor = (8, 56, 104)
        c_bot = (4, 22, 46)
    else:  # winter blizzard (Frozen Peaks Upper overcast sky)
        c_top = (135, 148, 162)
        c_mid = (162, 170, 180)
        c_hor = (188, 194, 202)
        c_bot = (155, 164, 175)

    def lerp_c(a, b, t):
        t = max(0.0, min(1.0, t))
        r = int(round(a[0] + (b[0] - a[0]) * t))
        g = int(round(a[1] + (b[1] - a[1]) * t))
        bl = int(round(a[2] + (b[2] - a[2]) * t))
        return (0xFF << 24) | (r << 16) | (g << 8) | bl

    rings = 10
    segs = 24
    vb = bytearray()
    for ri in range(rings + 1):
        # elev from -0.35*pi to +0.5*pi
        elev = -0.35 * math.pi + (0.85 * math.pi) * (ri / rings)
        y = math.sin(elev) * radius
        rr = math.cos(elev) * radius
        if elev < 0.0:
            col = lerp_c(c_bot, c_hor, (elev + 0.35 * math.pi) / (0.35 * math.pi))
        elif elev < 0.18 * math.pi:
            col = lerp_c(c_hor, c_mid, elev / (0.18 * math.pi))
        else:
            col = lerp_c(c_mid, c_top, (elev - 0.18 * math.pi) / (0.32 * math.pi))
        for si in range(segs + 1):
            ang = 2.0 * math.pi * (si / segs)
            x = math.cos(ang) * rr
            z = math.sin(ang) * rr
            vb.extend(struct.pack('>3fI2e', x, y, z, col, 0.5, 0.5))

    idxs = []
    stride = segs + 1
    for ri in range(rings):
        first_v = (ri + 1) * stride
        if idxs:
            idxs.append(idxs[-1])
            idxs.append(first_v)
            if len(idxs) & 1:
                idxs.append(first_v)
        for si in range(segs + 1):
            idxs.append((ri + 1) * stride + si)
            idxs.append(ri * stride + si)
    nv = (rings + 1) * (segs + 1)
    mat = {'tex0': white_tex_idx, 'alpha_mode': 0, 'shader': 0x04, 'cull': 0, 'zwrite': False, 'tier': tier}
    if custom_tag:
        mat['custom_tag'] = custom_tag
    return (bytes(vb), nv, idxs, mat)
