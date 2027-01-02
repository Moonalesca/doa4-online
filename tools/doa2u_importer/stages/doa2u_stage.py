"""Reads a stage model of DOA2U (stage_*.xpr): its pictures, and its parts as meshes of DOA4 points, merged by material.

What each part becomes (left out, layer, lift, blending, light) was chosen by hand for the three stages; the game's own number
tables come in as `tables` (tables.read_tables).
"""
import math
import struct

from .doa4_stage import _clamp_f16

# ---- colours, turns, pictures ----


def _boost_vcolor(col, mult=2.0):
    """Xbox 1 DOA2U stages use D3DTOP_MODULATE2X on vertex colors (0x80 = 1.0)."""
    a = (col >> 24) & 0xFF
    r = min(255, int(round(((col >> 16) & 0xFF) * mult)))
    g = min(255, int(round(((col >> 8) & 0xFF) * mult)))
    b = min(255, int(round((col & 0xFF) * mult)))
    return (a << 24) | (r << 16) | (g << 8) | b


def _bake_lit_color(nx, ny, nz, diff):
    """Bake crisp directional daylight + cool sky ambient into D3DCOLOR (0xAARRGGBB)
    so sculpted snow/sand floor contours remain clearly readable."""
    l = math.sqrt(nx*nx + ny*ny + nz*nz)
    if l > 1e-6:
        nx /= l; ny /= l; nz /= l
    else:
        nx, ny, nz = 0.0, 1.0, 0.0
    # Directional sun at ~45 deg elevation so snow/sand slopes show strong shading contrast
    ndotl = max(0.0, nx * 0.48 + ny * 0.72 + nz * 0.50)
    sr = min(1.0, 0.46 + 0.54 * ndotl)
    sg = min(1.0, 0.50 + 0.50 * ndotl)
    sb = min(1.0, 0.57 + 0.43 * ndotl)
    r = max(0, min(255, int(round(diff[0] * sr * 255.0))))
    g = max(0, min(255, int(round(diff[1] * sg * 255.0))))
    b = max(0, min(255, int(round(diff[2] * sb * 255.0))))
    a = max(0, min(255, int(round(diff[3] * 255.0))))
    return (a << 24) | (r << 16) | (g << 8) | b


def _euler_yxz_matrix(rx, ry, rz):
    """Build 3x3 rotation matrix R = R_y(ry) * R_x(rx) * R_z(rz) (standard D3DX YawPitchRoll)."""
    cx, sx = math.cos(rx), math.sin(rx)
    cy, sy = math.cos(ry), math.sin(ry)
    cz, sz = math.cos(rz), math.sin(rz)
    # R_x * R_z
    a00, a01, a02 = cz, -sz, 0.0
    a10, a11, a12 = cx * sz, cx * cz, -sx
    a20, a21, a22 = sx * sz, sx * cz, cx
    # R_y * (R_x * R_z)
    return (
        ( cy * a00 + sy * a20,  cy * a01 + sy * a21,  cy * a02 + sy * a22),
        ( a10,                  a11,                  a12),
        (-sy * a00 + cy * a20, -sy * a01 + cy * a21, -sy * a02 + cy * a22),
    )


def _euler_zyx_matrix(rx, ry, rz):
    """Build 3x3 rotation matrix R = R_z(rz) * R_y(ry) * R_x(rx) (exact DOA2U FUN_002657c0 order)."""
    cx, sx = math.cos(rx), math.sin(rx)
    cy, sy = math.cos(ry), math.sin(ry)
    cz, sz = math.cos(rz), math.sin(rz)
    # R_y * R_x
    b00, b01, b02 = cy, sy * sx, sy * cx
    b10, b11, b12 = 0.0, cx, -sx
    b20, b21, b22 = -sy, cy * sx, cy * cx
    # R_z * (R_y * R_x)
    return (
        (cz * b00 - sz * b10, cz * b01 - sz * b11, cz * b02 - sz * b12),
        (sz * b00 + cz * b10, sz * b01 + cz * b11, sz * b02 + cz * b12),
        (b20,                 b21,                 b22),
    )


def _mat3_mul(A, B):
    return tuple(
        tuple(A[r][0]*B[0][c] + A[r][1]*B[1][c] + A[r][2]*B[2][c] for c in range(3))
        for r in range(3)
    )


def _mat3_vec(M, x, y, z):
    return (
        M[0][0]*x + M[0][1]*y + M[0][2]*z,
        M[1][0]*x + M[1][1]*y + M[1][2]*z,
        M[2][0]*x + M[2][1]*y + M[2][2]*z,
    )


def _tex_is_dark_solid_dxt1(tex):
    """Detect 16x16 dark solid DXT1 shadow/fog curtains (e.g. GL1 tex=128/154, GL2 tex=143)."""
    fmt, tw, th, data = tex
    if fmt != 0x0C or max(tw, th) > 16:
        return False
    nb = max(1, len(data) // 8)
    rs = gs = bs = 0
    for bi in range(nb):
        c0, c1, _ = struct.unpack_from('<HHI', data, bi * 8)
        rs += (((c0 >> 11) & 31) * 8 + ((c1 >> 11) & 31) * 8) // 2
        gs += (((c0 >> 5) & 63) * 4 + ((c1 >> 5) & 63) * 4) // 2
        bs += ((c0 & 31) * 8 + (c1 & 31) * 8) // 2
    return (rs // nb) < 48 and (gs // nb) < 48 and (bs // nb) < 56


def _tex_has_real_alpha(tex):
    """Return False for A8R8G8B8 sky textures whose alpha is 100% 255."""
    fmt, tw, th, data = tex
    if fmt in (0x0E, 0x0F):
        return True
    if fmt == 0x06:
        n = len(data) // 4
        step = max(1, n // 128)
        for i in range(0, n, step):
            if data[i * 4 + 3] < 250:
                return True
        return False
    return False


# ---- New Zack Island's palms and boats ----

_BC_PALM69_OBJS = [217, 218, 219, 220, 221]


def hero_palms(tables):
    """[(part, (x, y, z), (three turns in radians))] of the 6 hero beach palms"""
    return [(int(part), (x, y, z), (rx, ry, rz)) for part, x, y, z, rx, ry, rz in tables['HeroPalms'].tolist()]


def hero_crowns(tables):
    """({trunk part: (x, y, z) of its crown}, [(height, pitch, yaw, scale)] of the crown's 12 fronds)"""
    return dict(zip((244, 245), map(tuple, tables['HeroCrownPos'].tolist()))), tables['HeroFrondRing'].tolist()


def _parse_sbc_instances(doa2u_dat_raw, tables):
    """Extract (obj_idx, pos, rot_rad, scale) instances from sBC_dat.bin sec[0] + DOA2.xbe hero palms."""
    instances = []
    palm_kinds = tables['ShorePalmKinds'].tolist()
    p0 = struct.unpack_from('<I', doa2u_dat_raw, 0)[0]
    hdr = struct.unpack_from('<16I', doa2u_dat_raw, p0)
    if (hdr[0], hdr[5], hdr[8], hdr[11]) != (3, 69, 69, 2):
        raise ValueError("another list of palms and boats")
    # 69 upright shoreline palm trees (rec[0..68]) — exact DOA2U FUN_002657c0 ZYX rotation order!
    for ri in range(69):
        ro = p0 + 0x40 + ri * 0x40
        px, py, pz, rx, ry, rz, sx, sy, sz = struct.unpack_from('<9f', doa2u_dat_raw, ro)
        obj_id = _BC_PALM69_OBJS[palm_kinds[ri]]
        rmat = _euler_zyx_matrix(math.radians(rx), math.radians(ry), math.radians(rz))
        instances.append((obj_id, (px, py, pz), rmat, (sx, sy, sz), True))
    # 2 beach catamaran sailboats (rec[138..139] -> obj[62] hull; obj[265] sails built dynamically below!)
    for ri in (138, 139):
        ro = p0 + 0x40 + ri * 0x40
        px, py, pz, rx, ry, rz, sx, sy, sz = struct.unpack_from('<9f', doa2u_dat_raw, ro)
        rmat = _euler_zyx_matrix(math.radians(rx), math.radians(ry), math.radians(rz))
        instances.append((62, (px, py, pz), rmat, (sx, sy, sz), False))

    # 6 hero beach palm trees + their 12-frond crowns (from DOA2.xbe)
    crowns, ring = hero_crowns(tables)
    for trunk_obj, tpos, trot in hero_palms(tables):
        instances.append((trunk_obj, tpos, trot, (1.0, 1.0, 1.0), False))
        cx, cy, cz = crowns[trunk_obj]
        t_mat = _euler_yxz_matrix(*trot)
        for fi, (dy, pitch, yaw, fsc) in enumerate(ring):
            # Transform local crown attachment into world space
            lx, ly, lz = _mat3_vec(t_mat, cx, cy + dy, cz)
            fpos = (tpos[0] + lx, tpos[1] + ly, tpos[2] + lz)
            f_mat = _mat3_mul(t_mat, _euler_yxz_matrix(pitch, yaw, 0.0))
            frond_set = (236, 237, 238, 239) if (fi & 1) == 0 else (240, 241, 242, 243)
            for fobj in frond_set:
                instances.append((fobj, fpos, f_mat, (fsc, fsc, fsc), True))
    return instances


# ---- the stage ----

def _fade_groups(table):
    """{part: (group, second group or 0)} of one of the game's tables of parts that fade when they hide the fighters"""
    return {part: (first, second) for part, first, second in table.tolist()}


def _picture_list(raw, pos, hdr_sz):
    """[(place, format, width, height, how many levels)] of the pictures whose list starts at `pos` and ends with the head"""
    tex_list = []
    while pos + 4 <= hdr_sz:
        w = struct.unpack_from('<I', raw, pos)[0]
        if w == 0xFFFFFFFF or w == 0xADADADAD:
            break
        rtype = (w >> 16) & 7
        if rtype == 0:
            pos += 12
        elif rtype == 4:
            _, doff, _, fmt, sz = struct.unpack_from('<5I', raw, pos)
            d3dfmt = (fmt >> 8) & 0xFF
            tw = 1 << ((fmt >> 20) & 0xF)
            th = 1 << ((fmt >> 24) & 0xF)
            tex_list.append((hdr_sz + doff, d3dfmt, tw, th, (fmt >> 16) & 0xF))
            pos += 20
        else:
            break
    return tex_list


def _level_size(d3dfmt, w, h):
    """Bytes of one level of a picture; None for a format that no stage has"""
    if d3dfmt in (0x06, 0x07):
        return w * h * 4
    if d3dfmt in (0x0C, 0x0E, 0x0F):
        return max(1, (w + 3) // 4) * max(1, (h + 3) // 4) * (8 if d3dfmt == 0x0C else 16)
    return None


def read_pictures(raw, pos, hdr_sz, count):
    """[(format, width, height, bytes)] of the pictures whose list starts at `pos` and ends with the head; `count` as the model says."""
    tex_list = _picture_list(raw, pos, hdr_sz)
    if len(tex_list) != count:
        raise ValueError(f"{len(tex_list)} of {count} pictures")
    textures = []
    for idx, (fo, d3dfmt, tw, th, _) in enumerate(tex_list):
        nbytes = _level_size(d3dfmt, tw, th)
        if nbytes is None:
            raise ValueError(f"Tex {idx}: unsupported fmt 0x{d3dfmt:02X}")
        if fo + nbytes > len(raw):
            raise ValueError(f"picture {idx} is cut off")
        textures.append((d3dfmt, tw, th, raw[fo:fo+nbytes]))
    return textures


def read_small_levels(raw, file, log):
    """{picture: [level 1, level 2, ...]} of the pictures of a stage model that have small levels, as they stand in the file: each
    half as wide and high as the one before, down to 1 point, and right behind it. A picture whose levels are not all there or run
    into the next picture, or whose number of levels its size does not allow, is left out with a line for `log`; `file` is the
    model's name for it."""
    hdr_sz, = struct.unpack_from('<I', raw, 8)
    usz, = struct.unpack_from('<I', raw, 0x10)
    pictures = _picture_list(raw, 0x14 + usz, hdr_sz)
    starts = sorted({fo for fo, *_ in pictures} | {len(raw)})
    following = dict(zip(starts, starts[1:]))
    found = {}
    for idx, (fo, d3dfmt, w, h, count) in enumerate(pictures):
        if not 1 <= count <= max(w, h).bit_length():
            log(f"  {file}, picture {idx}: {count} levels for {w} x {h} points, so it gets one")
            continue
        at, levels = fo + _level_size(d3dfmt, w, h), []
        for k in range(1, count):
            size = _level_size(d3dfmt, max(1, w >> k), max(1, h >> k))
            levels.append(raw[at:at + size])
            at += size
        if levels and at > following[fo]:
            log(f"  {file}, picture {idx}: its small levels run into what comes next in the file, so it gets one level")
        elif levels:
            found[idx] = levels
    return found


def _sharper(mdl, record, where, log):
    """By how many half levels DOA2U draws a material's first picture sharper than its size asks for: its LOD bias is -0.5 times
    this byte (DOA2.xbe 0x286D30). DOA4 keeps 32 times the bias in ten bits with a sign, so a byte over 32 can only be damage: the
    material then gets the usual 4 and `log` a line; `where` names the material for it."""
    steps = mdl[record + 0x79]
    if steps > 32:
        log(f"  {where}: a LOD bias of {-0.5 * steps}, which cannot be, so it gets -2")
        return 4
    return steps


def parse_doa2u_stage(raw, y_offset=0.0, z_offset=0.0, skip_local_props=True,
                      skip_sky_domes=False, skip_slot1_lightmaps=True,
                      max_strip_indices=6000, max_strip_verts=3000, x_offset=0.0,
                      stage_code='', doa2u_dat_raw=None, yaw_deg=0.0, *, tables, log, own_bias=False):
    """(pictures, meshes) of a stage model. `own_bias`: the materials get DOA2U's LOD bias, and those that differ in it stay apart."""
    stage_cy = math.cos(math.radians(yaw_deg))
    stage_sy = math.sin(math.radians(yaw_deg))
    has_yaw = abs(yaw_deg) > 1e-6
    magic, total_sz, hdr_sz = struct.unpack_from('<4sII', raw, 0)
    if magic != b'XPR0':
        raise ValueError("not a stage model")
    common0, usz = struct.unpack_from('<II', raw, 0x0C)
    mdl = raw[0x14:0x14+usz]
    if mdl[:4] != b'MDL\x00':
        raise ValueError("a stage model without its list of parts")
    n_obj, n_tex, w3, n_vb = struct.unpack_from('<4I', mdl, 4)
    obj_ptrs = struct.unpack_from(f'<{n_obj}I', mdl, 0x14)

    textures = read_pictures(raw, 0x14 + usz, hdr_sz, n_tex)
    dark_dxt1_texs = {i for i, t in enumerate(textures) if _tex_is_dark_solid_dxt1(t)}
    alpha_texs = {i for i, t in enumerate(textures) if _tex_has_real_alpha(t)}
    # Foliage / coral / kelp cutout textures (crisp alpha-tested leaves/coral/kelp with Z-write ON)
    if stage_code.upper() == 'BC':
        # Include shoreline jungle treeline strips (tex 0, 1) so hardware alpha-test + Z-write ON prevents
        # distant clouds & behind-the-bushes mountain overlays from bleeding over foreground jungle foliage!
        cutout_texs = {0, 1, 27, 29, 30}
    elif stage_code.upper() == 'SEA':
        # All stage_SEA DXT1 1-bit punch-through alpha textures (coral, arch filigree, billboard fish, seaweed/kelp)
        cutout_texs = set(tables['SeaCutoutTextures'].tolist())
    else:
        cutout_texs = set()

    # Group all submeshes by (tex0, alpha_mode) so draw calls stay low & properly sorted!
    # alpha_mode: 0='opaque', 1='cutout', 2='blend', 3='add'
    groups = {}
    skipped_local = 0
    skipped_sky = 0
    skipped_dup = 0
    total_submeshes = 0
    seen_small_bboxes = []  # (bb6, tot_nv, obj_texs) for breakable pillar clone deduplication

    # Pre-scan underwater/reflection dome textures so we skip tiny sky-env probe cubes (e.g. BC obj[93])
    refl_dome_texs = set()
    for oi, ptr in enumerate(obj_ptrs):
        nxt_ptr = (obj_ptrs[oi+1] - 0x14) if oi + 1 < n_obj else len(mdl)
        slots = [struct.unpack_from('<4I', mdl, ptr + 0x0C + s * 16) for s in range(8)]
        xs, ys, zs = [], [], []
        for s, st in [(0, 32), (1, 24)]:
            nv, fo = slots[s][0], slots[s][1]
            for vi in range(0, nv, max(1, nv // 10)):
                x, y, z = struct.unpack_from('<3f', raw, fo + vi * st)
                xs.append(x); ys.append(y); zs.append(z)
        if not xs:
            continue
        max_r = max(abs(min(xs)), abs(max(xs)), abs(min(zs)), abs(max(zs)))
        dy = max(ys) - min(ys)
        if max_r > 650.0 and dy > 150.0 and max(ys) <= 0.5:
            p = ptr + 0x90
            while p + 4 <= nxt_ptr:
                sz = struct.unpack_from('<I', mdl, p)[0]
                if sz == 0x12345678 or sz == 0:
                    break
                if struct.unpack_from('<I', mdl, p + 0x60)[0] >= 1:
                    refl_dome_texs.add(struct.unpack_from('<I', mdl, p + 0x6C)[0])
                p += sz

    # Stage-specific unplaced local template objects or alternate weather domes to skip
    bc_instanced_templates = set()
    if stage_code.upper() == 'BC':
        bc_instanced_templates = (
            {53, 55, 57, 59, 61, 62, 65, 66, 70, 216, 244, 245, 265,
             267, 269, 271, 273, 275, 279, 280, 283, 329, 330, 331}
            | set(range(163, 207))
            | set(range(217, 228))    # 217..221 palm templates + 222..227 non-drawn sand overlays
            | set(range(231, 244))
            # obj[285..328] are shoreline wave-foam rings (emitted as live animated dynamic VBUFs!)
            | set(range(285, 329))
        )
    elif stage_code.upper() == 'GL1':
        # obj[248] is DOA2U's overcast snowy blizzard sky dome (matching the Frozen Peaks reference video);
        # skip obj[246] (clear sunny sky), obj[247], obj[249];
        # skip coplanar Slot 1 snow/rock/ice-glaze overlays (obj[84,85,223..226,231..234,
        # 236..242,244,251]) that Z-fight with cliffs/mountains without Xbox 1 D3DRS_ZBIAS,
        # plus underwater reflection mirrors (obj[254..256]) and void floor quads (obj[257..260]).
        # NOTE: KEEP obj[166,167,168,203,204,205] (DOA2.xbe 0x6F35E0 permanent snow cutaway floors
        # sitting underneath fadeable walls obj[75..78] & boulders obj[80..82] so fading a foreground
        # cliff wall never exposes empty sky/chasm underneath obj[165]!).
        bc_instanced_templates = {
            84, 85, 223, 224, 225, 226,
            231, 232, 233, 234, 236, 237, 238, 239, 240, 241, 242, 244,
            247, 249, 251, 253, 254, 255, 256, 257, 258, 259, 260,
        }
    elif stage_code.upper() == 'GL2':
        # obj[214]: 8.5m origin-centered vertical camera-effect quad that blocks the camera;
        # obj[151..164]: flat tex-130 cross-section cut-away / backing curtains (159, 161 are cutaway caps shown only when faded);
        # obj[170]: alternate-lighting sky dome (mutually exclusive with obj[169] in DOA2U 0x1B0210);
        # obj[184]: low-res reflection-pass cave proxy shell conflicting with 512x256 walls obj[203..211];
        # obj[177..183]: waterfall/icicle light-shaft strips (now emitted in animated scrolling VBUF 0xD2F90012!);
        # obj[185..189]: cracked ice-crystal clones overlapping intact crystals obj[122..126];
        # obj[106..114]: coplanar Slot-1 inner-glow shells sharing 63..127 exact verts with crystals obj[122..126] & stalactites obj[127..130];
        # obj[144,145,147,148,167,168,174,175,176]: coplanar wall/ceiling Z-fight decals & overlapping flare quads.
        # NOTE: obj[75..79] (broken crystal stumps) ARE emitted with tags 0xD2F80020..24 and shown ONLY when shattered!
        bc_instanced_templates = (
            {106, 107, 108, 109, 110, 111, 112, 113, 114,
             144, 145, 147, 148, 167, 168, 170, 174, 175, 176,
             177, 178, 179, 180, 181, 182, 183,
             184, 185, 186, 187, 188, 189, 214}
            | set(range(151, 165))
        )
    elif stage_code.upper() == 'SEA':
        # DOA2U Aquarium (stage_SEA, 0x77E170):
        # - obj[0,1,2,86,127,131,135]: 4-vert texture-holder dummy quads
        # - obj[4..11]: 8 underwater volumetric light shafts -> emitted in UV-scrolling VBUF 0xD2F90024
        # - obj[12]: overhead ocean water surface -> emitted in rippling VBUF 0xD2F90025
        # - obj[15]: seafloor caustic overlay -> emitted in 32-frame caustic VBUF 0xD2F90026 (+0.055m, zero Z-fight)
        # - obj[16]: chain-link local template -> emitted in 4 interactive hanging chains VBUF 0xD2F90027
        # - obj[28..81, 113..121]: all 18 fish species, 4 big swimmers + 4 caustic overlays, jellyfish, special swimmer
        # - obj[88]: swaying kelp cluster template -> emitted as 5 live instances at 0x77EDF0 in VBUF 0xD2F9002C
        # - obj[109..112]: unused god-ray clones overlapping obj[4..7]
        # - obj[126]: KEPT as translucent glass-floor reflection overlay (0x2288A0 stgMdl_SetBlendClass!)
        # - obj[132, 134, 137]: unused render-target proxies not in 0x77E170
        bc_instanced_templates = (
            {0, 1, 2, 4, 5, 6, 7, 8, 9, 10, 11, 12, 15, 16, 86, 88,
             109, 110, 111, 112, 127, 131, 132, 134, 135, 137}
            | set(range(28, 82))
            | set(range(113, 122))
        )

    # Per-object camera-occluder fade group mapping (matches DOA2U DOA2.xbe fade tables!)
    # fade_tag = (group_a, group_b) where group_a/b are 1-based indices into the FADE footer (0 = none).
    sc_upper = stage_code.upper()
    obj_fade_map = {}
    gl2_wall_spheres = []  # 10 (cx, cy, cz, r) raw spheres for splitting GL2 obj[184] wall overlays
    gl1_wall_spheres = []  # 10 (cx, cy, cz, r) raw spheres for splitting GL1 backing cliffs obj[157,158]
    if sc_upper == 'GL2':
        # The game's table (groups 1..10 = PVX[2..11] cave walls, with the seams that fade with either wall), and our own
        # groups 11..15 = 5 ice crystals and their glow, 16..17 = PVX[0..1] high hanging stalactites
        obj_fade_map.update(_fade_groups(tables['Gl2FadeParts']))
        obj_fade_map.update({first + k: (11 + k, 0) for first in (106, 122) for k in range(5)})
        obj_fade_map.update(dict.fromkeys((111, 112, 113, 127, 128, 129), (16, 0)))
        obj_fade_map.update(dict.fromkeys((114, 130), (17, 0)))
        # Upper ice-cavern overhang walls & ceiling rim (Group 18: fades automatically when camera/fighters are high,
        # e.g. during Ryu's Izuna Drop or cliff-drop plunges from Upper -> Lower!);
        # obj[196] (behind obj[209]) joins Group 8 (PVX[9]) so ground-level 360 wall fades never expose it.
        obj_fade_map.update(dict.fromkeys((167, 190, 191, 192, 198, 199, 200, *range(131, 146)), (18, 0)))
        obj_fade_map[196] = (8, 0)
        if doa2u_dat_raw and len(doa2u_dat_raw) >= 16:
            s1_off = struct.unpack_from('<I', doa2u_dat_raw, 4)[0]
            if s1_off and s1_off + 0x18 <= len(doa2u_dat_raw) and doa2u_dat_raw[s1_off:s1_off+4] == b'PVX\x00':
                pvx_cnt = struct.unpack_from('<I', doa2u_dat_raw, s1_off + 0x10)[0]
                if pvx_cnt >= 12:
                    for pi in range(2, 12):
                        moff = struct.unpack_from('<I', doa2u_dat_raw, s1_off + 0x14 + pi * 4)[0]
                        gl2_wall_spheres.append(struct.unpack_from('<4f', doa2u_dat_raw, s1_off + moff + 0x10))
    elif sc_upper == 'GL1':
        # The game's table, mapped to sGL1_dat.bin sec_offs[2] PVX[0..9] -> 1-based fade groups 1..10. Snowman obj[152] stays
        # permanently solid!
        obj_fade_map.update(_fade_groups(tables['Gl1FadeParts']))
        # Ours: obj[243] is the pure-black (tex 114) ground cast-shadow decal directly underneath
        # Group 9 (obj[82,83,85]) and Group 5 (obj[78]) -> MUST fade with them so its jagged
        # under-pillar cutout is never left exposed on the snow when the wall fades!
        obj_fade_map[243] = (9, 5)
        # Ours: dark rock base skirt obj[228] beneath obj[83] fades in lockstep with Group 9;
        # permanent snow cutaway floors obj[166,167,168,203,204,205] stay solid (DOA2.xbe 0x6F35E0).
        obj_fade_map.update({228: (9, 0), 238: (7, 4), 244: (9, 0)})
        if doa2u_dat_raw and len(doa2u_dat_raw) >= 16:
            s2_off = struct.unpack_from('<I', doa2u_dat_raw, 8)[0]
            if s2_off and s2_off + 0x18 <= len(doa2u_dat_raw) and doa2u_dat_raw[s2_off:s2_off+4] == b'PVX\x00':
                pvx_cnt = struct.unpack_from('<I', doa2u_dat_raw, s2_off + 0x10)[0]
                if pvx_cnt >= 10:
                    for pi in range(10):
                        moff = struct.unpack_from('<I', doa2u_dat_raw, s2_off + 0x14 + pi * 4)[0]
                        gl1_wall_spheres.append(struct.unpack_from('<4f', doa2u_dat_raw, s2_off + moff + 0x10))
    elif sc_upper == 'SEA':
        # The game's table -> sSEA_dat.bin sec[1] PVX[0..16] (1-based 1..17): the outer left reef, the tunnel's walls and
        # arch, and the glass/steel pillars around the circular aquarium!
        obj_fade_map.update(_fade_groups(tables['SeaFadeParts']))

    # Pre-scan max sky radius so all sky domes & cloud billboards scale uniformly (preserving depth layering!)
    global_max_sky_r = 0.0
    for oi, ptr in enumerate(obj_ptrs):
        if oi in bc_instanced_templates:
            continue
        slots = [struct.unpack_from('<4I', mdl, ptr + 0x0C + s * 16) for s in range(8)]
        xs, ys, zs = [], [], []
        for s, st in [(0, 32), (1, 24)]:
            nv, fo = slots[s][0], slots[s][1]
            for vi in range(0, nv, max(1, nv // 10)):
                x, y, z = struct.unpack_from('<3f', raw, fo + vi * st)
                xs.append(x); ys.append(y); zs.append(z)
        if not xs:
            continue
        mr = max(abs(min(xs)), abs(max(xs)), abs(min(zs)), abs(max(zs)))
        if mr > 650.0 and (max(ys) - min(ys)) > 50.0 and max(ys) > 0.5:
            global_max_sky_r = max(global_max_sky_r, mr)
    # Scale sky domes comfortably inside DOA4 stage_AQU's far clip plane (~800-900m) while staying
    # well behind each stage's non-sky terrain (GL2 max terrain=183m -> sky<=480m; GL1 max terrain=628m -> sky<=720m).
    sky_r_cap = 480.0 if sc_upper == 'GL2' else (720.0 if sc_upper == 'GL1' else 720.0)
    sky_uniform_scale = (sky_r_cap / global_max_sky_r) if global_max_sky_r > sky_r_cap else 1.0

    def _pack_hend3n(nx, ny, nz):
        L = math.sqrt(nx * nx + ny * ny + nz * nz)
        if L > 1e-6:
            nx /= L; ny /= L; nz /= L
        else:
            nx, ny, nz = 0.0, 1.0, 0.0
        ix = max(-1023, min(1023, int(round(nx * 1023.0)))) & 0x7FF
        iy = max(-1023, min(1023, int(round(ny * 1023.0)))) & 0x7FF
        iz = max(-511,  min(511,  int(round(nz * 511.0))))  & 0x3FF
        return ix | (iy << 11) | (iz << 22)

    STAGE_LIT_PARAMS = {
        'GL1': {'diff': (1.02, 1.04, 1.08), 'spec': (0.26, 0.28, 0.32), 'amb': (0.98, 1.02, 1.06), 'shin': 6.0},
        'GL2': {'diff': (0.96, 1.00, 1.04), 'spec': (0.54, 0.60, 0.68), 'amb': (0.80, 0.90, 1.00), 'shin': 14.0},
        'BC':  {'diff': (1.36, 1.35, 1.30), 'spec': (0.24, 0.24, 0.22), 'amb': (1.30, 1.29, 1.24), 'shin': 5.0},
        'SEA': {'diff': (0.98, 1.06, 1.12), 'spec': (0.55, 0.68, 0.78), 'amb': (0.82, 0.94, 1.06), 'shin': 16.0},
    }
    GL2_ICE_PILLAR_LIT = {'diff': (1.04, 1.08, 1.14), 'spec': (0.68, 0.74, 0.82), 'amb': (0.88, 0.94, 1.02), 'shin': 16.0}
    GL2_ICE_FLOOR_LIT = {'diff': (1.26, 1.34, 1.42), 'spec': (0.64, 0.72, 0.82), 'amb': (0.44, 0.54, 0.66), 'shin': 16.0}
    BC_SAND_LIT = {'diff': (1.62, 1.60, 1.52), 'spec': (0.28, 0.28, 0.24), 'amb': (1.58, 1.56, 1.48), 'shin': 5.0}
    lit_params = STAGE_LIT_PARAMS.get(stage_code.upper(), {'diff': (1.0, 1.0, 1.0), 'spec': (0.25, 0.25, 0.25), 'amb': (0.72, 0.74, 0.78), 'shin': 6.0})

    def _emit_strip_chunk(s_idx, raw_vb_fo, raw_idxs_list, used, tex0, diff, base_mode, cull_mode,
                          use_shader_20, rot_mat, tx, ty, tz, sx, sy, sz_s, obj_scale, clamp_r,
                          is_sky_obj, oi, fade_tag=(0, 0), extra_y=0.0, sort_override=None,
                          double_alpha=False, force_opaque_vcol=False, vcolor_mult=2.0, lit_tag=0,
                          normal_push=0.0, normal_push_xz=False, custom_tag=0, sharper=0):
        nonlocal total_submeshes
        remap = {old: new for new, old in enumerate(used)}
        new_idxs = [remap[x] for x in raw_idxs_list]
        sub_mode = base_mode
        shader_id = 0x20 if use_shader_20 else 0x04

        # First pass: compute world positions & find integer UV offset near world origin so float16
        # packing keeps full sub-texel precision even on meshes with UVs in 750..3000 (e.g. BC water/seabed!).
        verts_tmp = []
        best_r2 = 1e30
        u_ref = 0.0
        v_ref = 0.0
        if s_idx == 0:
            for old_vi in used:
                x, y, z, nx, ny, nz, u, v = struct.unpack_from('<8f', raw, raw_vb_fo + old_vi * 32)
                if rot_mat is not None:
                    x, y, z = _mat3_vec(rot_mat, x * sx, y * sy, z * sz_s)
                    x += tx; y += ty; z += tz
                    nx, ny, nz = _mat3_vec(rot_mat, nx, ny, nz)
                if normal_push != 0.0:
                    if normal_push_xz:
                        nh = math.hypot(nx, nz)
                        if nh > 1e-6:
                            x += (nx / nh) * normal_push
                            z += (nz / nh) * normal_push
                    else:
                        nl = math.sqrt(nx * nx + ny * ny + nz * nz)
                        if nl > 1e-6:
                            x += (nx / nl) * normal_push
                            y += (ny / nl) * normal_push
                            z += (nz / nl) * normal_push
                px = (x + x_offset) * obj_scale
                py = (y + y_offset + extra_y) * obj_scale
                pz = (z + z_offset) * obj_scale
                if has_yaw:
                    px, pz = px * stage_cy + pz * stage_sy, -px * stage_sy + pz * stage_cy
                    nx, nz = nx * stage_cy + nz * stage_sy, -nx * stage_sy + nz * stage_cy
                if clamp_r > 0.0:
                    r = math.hypot(px, pz)
                    if r > clamp_r:
                        f = clamp_r / r
                        px *= f; pz *= f
                r2 = px * px + pz * pz
                if r2 < best_r2:
                    best_r2 = r2; u_ref = u; v_ref = v
                verts_tmp.append((px, py, pz, nx, ny, nz, u, v))
        else:
            for old_vi in used:
                x, y, z, col, u, v = struct.unpack_from('<3fI2f', raw, raw_vb_fo + old_vi * 24)
                if rot_mat is not None:
                    x, y, z = _mat3_vec(rot_mat, x * sx, y * sy, z * sz_s)
                    x += tx; y += ty; z += tz
                px = (x + x_offset) * obj_scale
                py = (y + y_offset + extra_y) * obj_scale
                pz = (z + z_offset) * obj_scale
                if has_yaw:
                    px, pz = px * stage_cy + pz * stage_sy, -px * stage_sy + pz * stage_cy
                if clamp_r > 0.0:
                    r = math.hypot(px, pz)
                    if r > clamp_r:
                        f = clamp_r / r
                        px *= f; pz *= f
                if not force_opaque_vcol and sub_mode == 0 and ((col >> 24) & 0xFF) < 0xF0:
                    sub_mode = 2
                r2 = px * px + pz * pz
                if r2 < best_r2:
                    best_r2 = r2; u_ref = u; v_ref = v
                verts_tmp.append((px, py, pz, col, u, v))

        u_shift = float(math.floor(u_ref)) if abs(u_ref) > 16.0 else 0.0
        v_shift = float(math.floor(v_ref)) if abs(v_ref) > 16.0 else 0.0

        vbuf = bytearray(len(used) * 20)
        if s_idx == 0:
            is_gl2_collar = (sc_upper == 'GL2' and tex0 == 99)
            for ni, (px, py, pz, nx, ny, nz, u, v) in enumerate(verts_tmp):
                uu = _clamp_f16(u - u_shift)
                if is_gl2_collar:
                    # GL2 crystal base collar tex 99 has v in [-0.992, -0.008] (white snow at top v=0, alpha=0 at bottom v=1).
                    # Shift into [0,1) and clamp cleanly inside [0.012, 0.988] so bilinear wrap NEVER cuts a transparent slit
                    # while keeping the top ring flush on the seamlessly matched snow transition!
                    v_norm = (v - v_shift) % 1.0
                    vv = _clamp_f16(max(0.012, min(0.988, v_norm)))
                else:
                    vv = _clamp_f16(v - v_shift)
                if use_shader_20:
                    packed_n = _pack_hend3n(nx, ny, nz)
                    struct.pack_into('>3fI2e', vbuf, ni * 20, px, py, pz, packed_n, uu, vv)
                else:
                    col = 0xFFFFFFFF if is_sky_obj else _bake_lit_color(nx, ny, nz, diff)
                    if sc_upper == 'GL1' and oi == 202:
                        # Fade distant frozen lake plane (y=-15, z=100..900) smoothly into horizon mist so
                        # it never creates a sharp dark horizontal stripe behind the Moai statues!
                        fog_a = max(0.0, min(1.0, 1.0 - max(0.0, (pz - 135.0) / 165.0)))
                        col = (int(round(fog_a * ((col >> 24) & 0xFF))) << 24) | (col & 0x00FFFFFF)
                    elif sc_upper == 'GL2' and 122 <= oi <= 126 and tex0 == 99:
                        # Match snow mound collar brightness to the crystal bottom & snow floor seamlessly
                        col = 0xFFF2F6FA
                    struct.pack_into('>3fI2e', vbuf, ni * 20, px, py, pz, col, uu, vv)
        else:
            for ni, (px, py, pz, col, u, v) in enumerate(verts_tmp):
                uu = _clamp_f16(u - u_shift)
                vv = _clamp_f16(v - v_shift)
                bcol = _boost_vcolor(col, vcolor_mult)
                if double_alpha:
                    a = min(255, ((bcol >> 24) & 0xFF) * 2)
                    bcol = (a << 24) | (bcol & 0x00FFFFFF)
                elif force_opaque_vcol:
                    bcol = 0xFF000000 | (bcol & 0x00FFFFFF)
                struct.pack_into('>3fI2e', vbuf, ni * 20, px, py, pz, bcol, uu, vv)

        # Order sky domes (-2) -> sky clouds (-1) -> opaque (0) -> cutout/moss (1) -> water (2,3) -> foam (4)
        if sort_override is not None:
            sort_bucket = sort_override
        elif is_sky_obj:
            sort_bucket = -2 if sub_mode == 0 else -1
        else:
            sort_bucket = sub_mode
        groups.setdefault((sort_bucket, shader_id, tex0, sub_mode, cull_mode, fade_tag, lit_tag, custom_tag, sharper), []).append((bytes(vbuf), len(used), new_idxs))
        total_submeshes += 1

    sharper_of = {}

    def emit_object(oi, transform=None, obj_scale=1.0, clamp_r=0.0, is_sky_obj=False, force_cutout=False, fade_tag=None):
        ptr = obj_ptrs[oi]
        nxt_ptr = (obj_ptrs[oi+1] - 0x14) if oi + 1 < n_obj else len(mdl)
        slots = [struct.unpack_from('<4I', mdl, ptr + 0x0C + s * 16) for s in range(8)]
        if fade_tag is None:
            fade_tag = obj_fade_map.get(oi, (0, 0))

        rot_mat = None
        tx = ty = tz = 0.0
        sx = sy = sz_s = 1.0
        if transform is not None:
            pos3, rot_or_mat, sc3 = transform
            tx, ty, tz = pos3
            sx, sy, sz_s = sc3
            if len(rot_or_mat) == 3 and isinstance(rot_or_mat[0], tuple):
                rot_mat = rot_or_mat
            else:
                rot_mat = _euler_yxz_matrix(*rot_or_mat)

        # BC water layering & tropical color gradient tuning + GL2 frosted ice pillars:
        # - BC obj[71, 72] (ocean seabed, tex 144): keep opaque + 1.12x RGB so the DOA2U vertex colors
        #   (ivory-white shallow lagoon -> electric turquoise mid-ocean -> deep royal blue horizon) stay vibrant!
        # - BC obj[279] (tex 35) & obj[280] (tex 6): DOA2U uses w2=0x5 (additive shimmer SRCALPHA, ONE),
        #   so render them additive (alpha_mode=3) with 1.0x alpha + 1.25x RGB to avoid darkening the shallow lagoon!
        # - BC obj[282] (warm golden sun halo, tex 36): additive glow (alpha_mode=3, sort 5, double-sided).
        # - BC obj[285..328] (white surf foam): sort 4 cleanly on top of water layers.
        # - GL2 obj[122..126] (5 ice crystals): bright frosted ice lit preset (lit_tag=1).
        # - GL2 obj[106..110] (5 inner ice glows): additive glow (alpha_mode=3).
        extra_y = 0.0
        normal_push = 0.0
        sort_override = None
        double_alpha = False
        force_opaque_vcol = False
        force_mode = None
        vcolor_mult = 2.0
        lit_tag = 0
        custom_tag = 0
        if sc_upper == 'BC':
            if oi == 71:
                # Shallow lagoon seabed stitches vertex-for-vertex to obj[266,268,270,272,274] & obj[72] at y=-0.140!
                # Zero vertical shift seals all underwater sandbar seams cleanly (zero flat-y=-0.140 overlap).
                extra_y = 0.000
                force_opaque_vcol = True
                vcolor_mult = 1.12
                sort_override = 0
            elif oi == 72:
                # Outer ocean seabed has a clean cutout hole stitching vertex-for-vertex to obj[71] at y=-0.140!
                extra_y = 0.000
                force_opaque_vcol = True
                vcolor_mult = 1.12
                sort_override = 0
            elif oi in (67, 68):
                # Boat shadow/skid decals coplanar with obj[266] beach sand & wet-sand tex 150 -> lift cleanly above both!
                extra_y = 0.028
                sort_override = 3
            elif oi == 69:
                # DOA2U DL2 beach alpha decal -> lift cleanly above obj[67,68]
                extra_y = 0.032
                sort_override = 3
            elif oi in (51, 139, 156):
                # DOA2U DrawList op=1/4 (ADD_OPAQUE / ADD_ALPHA) water-caustic overlays on distant rocks/islands!
                force_mode = 3
                normal_push = 0.050
                vcolor_mult = 1.05
                sort_override = 3
            elif oi in (52, 54, 56, 58, 60):
                extra_y = 0.048
                sort_override = 4
            elif oi == 282:
                sort_override = 5
                force_mode = 3
                vcolor_mult = 1.35
            elif oi == 265:
                vcolor_mult = 1.25
                force_opaque_vcol = True
            elif oi in (25, 157, 160, 208, 210):
                # Jungle hillside moss overlay (tex 136): draw right after opaque rock & cutout treeline (zwrite=True)
                # so foreground jungle bushes cleanly occlude the hillside behind them!
                sort_override = 1
            elif oi == 266:
                # Main combat beach sandbar -> real-time 3D deformable sand footprints & knockdown craters (DOA2U 0x1673A0)!
                custom_tag = 0xD2F90030
            elif oi in range(98, 140, 4):
                # 11 DOA2U underwater mirrored rock reflections hanging below y=-0.14 (clean under-water alpha sort!)
                extra_y = -0.028
                force_mode = 2
                vcolor_mult = 0.72
                sort_override = 1
            elif oi in range(99, 140, 4):
                # 11 DOA2U additive rock-waterline caustic shimmer overlays (5.5cm normal push -> zero Z-fighting!)
                normal_push = 0.055
                force_mode = 3
                vcolor_mult = 0.92
                sort_override = 3
        elif sc_upper == 'GL1':
            if oi == 152:
                # Destructible DOA2U snowman -> tagged 0xD2F80001 so C++ hides it when smashed into debris!
                custom_tag = 0xD2F80001
            elif oi == 165:
                # Real-time 3D deformable deep-snow arena floor (DOA2U FUN_00273CB0) -> tagged 0xD2F90019!
                custom_tag = 0xD2F90019
            elif oi == 248:
                # DOA2U Blizzard sky dome (shown when !g_gl1_clear_weather)
                custom_tag = 0xD2F80030
            elif oi == 246:
                # DOA2U Clear alpine sunny sky dome (shown when g_gl1_clear_weather)
                custom_tag = 0xD2F80031
            elif oi == 243:
                # Pure-black ground shadow decal (tex 114) under obj[82,83,85]/obj[78] (fades via group (9,5)).
                # Keep tiny 8mm/4mm offset above obj[165] (no Z-fight, never floats up across obj[228]'s rock base!).
                normal_push = 0.008
                extra_y = 0.004
                sort_override = 2
            elif oi in (166, 167, 168, 203, 204, 205):
                # Permanent DOA2U snow cutaway floors (DOA2.xbe 0x6F35E0) beneath fadeable walls obj[75..78] &
                # boulders obj[80..82]. Raw Slot-1 vcols are already bright snow (0xA8A8B2..0xFFF5F5FF), so use
                # 0.94x vcolor_mult (not 2x), force opaque alpha (fixes obj[166]'s single 0xFE vert), and lower
                # 1.5cm to avoid any coplanar seam with obj[165]/obj[81].
                force_opaque_vcol = True
                vcolor_mult = 0.94
                extra_y = -0.015
                sort_override = 0
        elif sc_upper == 'GL2':
            if 122 <= oi <= 126:
                lit_tag = 1
            elif 75 <= oi <= 79:
                # DOA2U broken ice-crystal base stumps (shown ONLY after corresponding crystal 0..4 shatters!)
                custom_tag = 0xD2F80020 + (oi - 75)
                lit_tag = 1
                extra_y = 0.004
            # GL2 ice floor stacking order (bottom -> top) with full sh=0x20 live fighter shadows on obj[118,119,146]:
            # 1) obj[118] solid opaque base ice floor (y=0.000, sh=0x20, lit_tag=3, zwrite=1)
            # 2) planar mirror reflection overlay (0xD2F80041 at y=+0.004 in ObjGeo[0], occluded by opaque snow patches)
            # 3) obj[119] opaque snow/rock patches (y=+0.009) & translucent ice sheen (y=+0.014, sh=0x20, lit_tag=3)
            # 4) obj[146] snow drift edge overlay (y=+0.019, sh=0x20, lit_tag=3)
            # 5) obj[150] opaque outer snow cutaway curb/ground behind fadeable cave walls (s=1, vcols already bright snow)
            # Note: obj[149] (stencil glare quad) is skipped to eliminate its sharp diagonal seam & 233 dup tris!
            elif oi == 118:
                extra_y = 0.000
                sort_override = 0
                lit_tag = 3
                custom_tag = 0xD2F80040
            elif oi == 119:
                extra_y = 0.014
                sort_override = 2
                lit_tag = 3
                custom_tag = 0xD2F80040
            elif oi == 146:
                extra_y = 0.019
                sort_override = 3
                lit_tag = 3
                custom_tag = 0xD2F80040
            elif oi == 149:
                return
            elif oi == 150:
                force_opaque_vcol = True
                vcolor_mult = 1.05
                extra_y = -0.008
                sort_override = 0
                force_mode = 0
        elif sc_upper == 'SEA':
            if oi == 84:
                # DOA2U 0x77E170[64]: additive glass dome & tunnel sheen (zero Z-fighting with normal_push)
                force_mode = 3
                normal_push = 0.016
                sort_override = 4
                vcolor_mult = 0.85
            elif oi == 133:
                # DOA2U 0x77E170[63]: additive inner arena floor accent glow
                force_mode = 3
                extra_y = 0.018
                sort_override = 4
                vcolor_mult = 0.92
            elif oi == 126:
                # DOA2U 0x2288A0: translucent glossy glass-floor reflection / sheen overlay across arena & tunnel
                force_mode = 3
                extra_y = 0.014
                sort_override = 4
                vcolor_mult = 0.42
            elif oi in (3, 13):
                # DOA2U 0x77E170[11,12] (light_id=0 @ 0x77EC9C + 31-frame 0x77ED00 animated water ceiling dome!)
                force_mode = 2
                sort_override = 2
                vcolor_mult = 1.05
                custom_tag = 0xD2F9003B
            elif oi == 23:
                # Inner glass/tile floor overlay slightly above obj[21] to prevent coplanar floor flicker
                extra_y = 0.008
                sort_override = 2

        pos = ptr + 0x90
        mats = []
        while pos + 4 <= nxt_ptr:
            sz = struct.unpack_from('<I', mdl, pos)[0]
            if sz == 0x12345678 or sz == 0 or pos + sz > nxt_ptr:
                break
            mats.append((pos, sz))
            pos += sz

        for mpos, msz in mats:
            slot_stride = struct.unpack_from('<I', mdl, mpos + msz - 0x14)[0]
            s_idx = (slot_stride >> 16) & 0xFFFF
            istart, icnt, flg, unk = struct.unpack_from('<4I', mdl, mpos + msz - 0x10)
            if s_idx not in (0, 1) or slots[s_idx][0] == 0 or icnt == 0:
                continue
            nv, vb_fo, total_nidx, idx_off = slots[s_idx]
            n_idx = icnt + 2
            if istart + n_idx > total_nidx:
                continue
            raw_idxs = struct.unpack_from(f'<{n_idx}H', raw, idx_off + istart * 2)
            w2 = struct.unpack_from('<I', mdl, mpos + 8)[0]
            diff = struct.unpack_from('<4f', mdl, mpos + 0x20)
            ntex = struct.unpack_from('<I', mdl, mpos + 0x60)[0]
            if ntex == 0:
                continue
            tex0 = struct.unpack_from('<I', mdl, mpos + 0x6C)[0]
            if tex0 >= len(textures):
                continue
            if own_bias and mpos not in sharper_of:                 # a part that stands in several places is emitted several times
                sharper_of[mpos] = _sharper(mdl, mpos, f"stage_{stage_code}.xpr, part {oi}", log)
            sharper = sharper_of.get(mpos, 0)
            # Skip ONLY 16x16 dark solid DXT1 Slot 1 shadow/fog curtains (keeps ALL real 32x32..512x512 geometry!).
            # On SEA, TEX[77] is the dark teal-steel structural frame used on pillars/mullions -> keep it!
            if skip_slot1_lightmaps and sc_upper != 'SEA' and s_idx == 1 and tex0 in dark_dxt1_texs:
                continue

            # Separate coplanar wet-sand shoreline transition (tex 150) & shallow skirt (tex 144) on BC sandbars,
            # plus push coplanar Slot-0 wall/cliff/snowman alpha-blend seam decals cleanly outward along their 3D vertex normals!
            sub_extra_y = extra_y
            sub_normal_push = normal_push
            sub_normal_push_xz = False
            sub_sort = sort_override
            sub_force_mode = force_mode
            sub_lit_tag = lit_tag
            if sc_upper == 'BC' and oi in (266, 268, 270, 272, 274):
                if tex0 == 153:
                    sub_lit_tag = 2  # Bright sunlit DOA2U tropical ivory beach sand
                elif tex0 == 150:
                    sub_extra_y = extra_y + 0.014
                    sub_sort = 2
                    sub_force_mode = 2
            elif sc_upper == 'GL1' and s_idx == 0:
                if tex0 in (98, 99, 110, 113):
                    sub_normal_push = max(sub_normal_push, 0.055)
                elif oi == 152 and tex0 in (100, 101, 102, 103, 104):
                    sub_normal_push = max(sub_normal_push, 0.032)
            elif sc_upper == 'GL2' and s_idx == 0:
                if 122 <= oi <= 126 and tex0 == 99:
                    # Snow mound collar at the base of each ice crystal: keep flush (zero outward gap!) and lit via sh=0x20
                    # so its shared vertex ring merges seamlessly with the crystal shaft (tex 129)!
                    sub_normal_push = 0.0
                elif oi == 119 and tex0 in (130, 138, 139):
                    sub_extra_y = 0.009
                    sub_sort = 0
                elif tex0 == 110 and oi not in (118, 119, 146, 149, 150):
                    # Wall-base snow skirt (obj[195,203..211]): bottom ring has upward ny=0.85..0.95 copied from the floor,
                    # so push horizontally only (no vertical lift!), match obj[146]'s +0.019m Y & GL2_ICE_FLOOR_LIT lighting
                    # so the wall base sits completely flush on the floor snow border with zero gap!
                    sub_normal_push = max(sub_normal_push, 0.012)
                    sub_normal_push_xz = True
                    sub_extra_y = 0.019
                    sub_sort = 3
                    sub_lit_tag = 3
                elif tex0 in (111, 119) and oi not in (118, 119, 146, 149, 150):
                    sub_normal_push = max(sub_normal_push, 0.048)
                elif tex0 == 108 and 131 <= oi <= 143:
                    sub_normal_push = max(sub_normal_push, 0.045)
            if sc_upper == 'GL2' and oi == 81 and tex0 == 100:
                # GL2 obj[81] (Slot 1, tex 100): vertical cyan cavern ambient glow curtain (0xFF000000 top -> 0xFF7CE6EA bottom).
                # Must be ADDITIVE (SRCALPHA, ONE) so its 0xFF000000 upper vertices fade invisibly to zero instead
                # of painting a solid pitch-black wall across the sky when looking up during air throws!
                sub_force_mode = 3

            # Determine DOA4 render mode: 0=opaque, 1=cutout, 2=blend, 3=add
            has_tex_alpha = tex0 in alpha_texs
            if sub_force_mode is not None:
                base_mode = sub_force_mode
            elif force_opaque_vcol:
                base_mode = 0
            elif (force_cutout and has_tex_alpha) or (tex0 in cutout_texs):
                base_mode = 1
            elif is_sky_obj and not has_tex_alpha:
                base_mode = 0
            elif diff[3] < 0.99 or has_tex_alpha:
                base_mode = 2
            else:
                base_mode = 0

            # Native DOA4 cull mode: 0 = D3DCULL_NONE (double-sided for DOA2U flg == 0), 2 = front-facing cull
            cull_mode = 0 if (flg == 0) else 2
            if sc_upper == 'BC' and ((oi == 62 and tex0 == 143) or oi in (175, 265, 282)):
                cull_mode = 0
            elif sc_upper == 'GL2' and 122 <= oi <= 126 and tex0 == 99:
                cull_mode = 0
                vcolor_mult = 2.15
            elif sc_upper == 'SEA' and oi in (3, 13, 84, 89, 90, 91, 92, 126, 133):
                cull_mode = 0
            eff_max_idx = max_strip_indices

            # Use DOA4 shader 0x20 (HEND3N normal + real-time lighting + LIVE FIGHTER SHADOW MAP)
            # for all opaque Slot 0 arena geometry + GL2 crystal snow collars (tex 99) + GL2 wall-base snow (tex 110) + GL2 ice floor overlays (obj[118,119,146]).
            use_shader_20 = (s_idx == 0 and not is_sky_obj and (base_mode == 0 or (sc_upper == 'GL2' and (tex0 in (99, 110) or oi in (118, 119, 146)))))

            # Split perimeter backing/overlay meshes to their nearest wall fade group (1..10):
            # - GL2 obj[184] wall sheen overlay -> gl2_wall_spheres
            # - GL1 obj[157, 158] outer snow-rock cliffs behind obj[75..78] -> active gl1_wall_spheres
            #   (skip duplicate unused GL1 PVX slots 1 & 7 so backing cliffs fade in exact lockstep with obj[75,81]!)
            split_spheres = None
            split_skip_gi = ()
            if sc_upper == 'GL2' and oi == 184 and len(gl2_wall_spheres) == 10:
                split_spheres = gl2_wall_spheres
            elif sc_upper == 'GL1' and oi in (157, 158) and len(gl1_wall_spheres) == 10:
                split_spheres = gl1_wall_spheres
                split_skip_gi = (1, 7)
            if split_spheres is not None:
                vstride = 32 if s_idx == 0 else 24
                per_g = {}
                for k in range(len(raw_idxs) - 2):
                    i0, i1, i2 = raw_idxs[k], raw_idxs[k + 1], raw_idxs[k + 2]
                    if i0 == i1 or i1 == i2 or i0 == i2:
                        continue
                    if k & 1:
                        i1, i2 = i2, i1
                    x0_, y0_, z0_ = struct.unpack_from('<3f', raw, vb_fo + i0 * vstride)
                    x1_, y1_, z1_ = struct.unpack_from('<3f', raw, vb_fo + i1 * vstride)
                    x2_, y2_, z2_ = struct.unpack_from('<3f', raw, vb_fo + i2 * vstride)
                    cx_ = (x0_ + x1_ + x2_) / 3.0
                    cy_ = (y0_ + y1_ + y2_) / 3.0
                    cz_ = (z0_ + z1_ + z2_) / 3.0
                    best_g = 1
                    best_d = 1e30
                    for gi, (sx_, sy_, sz_, sr_) in enumerate(split_spheres):
                        if gi in split_skip_gi:
                            continue
                        dd = math.sqrt((cx_ - sx_) ** 2 + (cy_ - sy_) ** 2 + (cz_ - sz_) ** 2) - sr_
                        if dd < best_d:
                            best_d = dd
                            best_g = gi + 1
                    per_g.setdefault(best_g, []).append((i0, i1, i2))
                for gi, tris in per_g.items():
                    strip = []
                    for a_, b_, c_ in tris:
                        if strip:
                            strip.append(strip[-1])
                            strip.append(a_)
                            if len(strip) & 1:
                                strip.append(a_)
                        strip.extend((a_, b_, c_))
                    # Chunk stitched strip if needed
                    s_off = 0
                    while s_off < len(strip) - 2:
                        chunk_len = min(len(strip) - s_off, eff_max_idx)
                        while chunk_len > 6:
                            sub_i = strip[s_off : s_off + chunk_len]
                            used = sorted(set(sub_i))
                            if len(used) <= max_strip_verts:
                                break
                            chunk_len = max(6, (chunk_len // 2) & ~1)
                        else:
                            sub_i = strip[s_off : s_off + chunk_len]
                            used = sorted(set(sub_i))
                        if len(sub_i) < 3:
                            break
                        _emit_strip_chunk(s_idx, vb_fo, sub_i, used, tex0, diff, base_mode, cull_mode,
                                          use_shader_20, rot_mat, tx, ty, tz, sx, sy, sz_s, obj_scale, clamp_r,
                                          is_sky_obj, oi, fade_tag=(gi, 0), extra_y=extra_y,
                                          sort_override=sort_override, double_alpha=double_alpha,
                                          force_opaque_vcol=force_opaque_vcol, vcolor_mult=vcolor_mult, lit_tag=lit_tag,
                                          sharper=sharper)
                        if s_off + chunk_len >= len(strip):
                            break
                        s_off += max(2, (chunk_len - 2) & ~1)
                continue

            s_off = 0
            while s_off < len(raw_idxs) - 2:
                chunk_len = min(len(raw_idxs) - s_off, eff_max_idx)
                while chunk_len > 6:
                    sub_idxs = raw_idxs[s_off : s_off + chunk_len]
                    used = sorted(set(sub_idxs))
                    if len(used) <= max_strip_verts:
                        break
                    chunk_len = max(6, (chunk_len // 2) & ~1)
                else:
                    sub_idxs = raw_idxs[s_off : s_off + chunk_len]
                    used = sorted(set(sub_idxs))
                if len(sub_idxs) < 3:
                    break
                sub_custom_tag = custom_tag if (custom_tag != 0xD2F90030 or (use_shader_20 and tex0 == 153)) else 0
                _emit_strip_chunk(s_idx, vb_fo, sub_idxs, used, tex0, diff, base_mode, cull_mode,
                                  use_shader_20, rot_mat, tx, ty, tz, sx, sy, sz_s, obj_scale, clamp_r,
                                  is_sky_obj, oi, fade_tag=fade_tag, extra_y=sub_extra_y,
                                  sort_override=sub_sort, double_alpha=double_alpha,
                                  force_opaque_vcol=force_opaque_vcol, vcolor_mult=vcolor_mult, lit_tag=sub_lit_tag,
                                  normal_push=sub_normal_push, normal_push_xz=sub_normal_push_xz,
                                  custom_tag=sub_custom_tag, sharper=sharper)
                if s_off + chunk_len >= len(raw_idxs):
                    break
                step = max(2, (chunk_len - 2) & ~1)
                s_off += step

    for oi, ptr in enumerate(obj_ptrs):
        if oi in bc_instanced_templates:
            skipped_local += 1
            continue
        nxt_ptr = (obj_ptrs[oi+1] - 0x14) if oi + 1 < n_obj else len(mdl)
        slots = [struct.unpack_from('<4I', mdl, ptr + 0x0C + s * 16) for s in range(8)]

        xs, ys, zs = [], [], []
        for s, st in [(0, 32), (1, 24)]:
            nv, fo = slots[s][0], slots[s][1]
            for vi in range(0, nv, max(1, nv // 12)):
                x, y, z = struct.unpack_from('<3f', raw, fo + vi * st)
                xs.append(x); ys.append(y); zs.append(z)
        if not xs:
            continue
        minx, maxx = min(xs), max(xs)
        miny, maxy = min(ys), max(ys)
        minz, maxz = min(zs), max(zs)
        dx, dy, dz = maxx - minx, maxy - miny, maxz - minz
        mx, mz = (minx + maxx) * 0.5, (minz + maxz) * 0.5
        tot_nv = slots[0][0] + slots[1][0]
        max_r = max(abs(minx), abs(maxx), abs(minz), abs(maxz))

        # Skip true origin-centered particle quads, shatter debris, and camera wind cones (GL1/GL2 obj[0,1])
        # WITHOUT deleting real near-origin arena objects like GL2 obj[123] pillar or obj[149] center floor!
        if skip_local_props:
            is_flat_quad = (tot_nv == 121 and dz < 0.01) or (tot_nv == 16 and (dz < 0.01 or dy < 0.01))
            is_origin_debris = abs(mx) < 0.35 and abs(mz) < 0.35 and max(dx, dy, dz) < 6.5
            is_origin_billboard = tot_nv <= 16 and abs(mx) < 1.5 and abs(mz) < 1.5 and min(dx, dy, dz) <= 1.1
            is_wind_cone = oi in (0, 1) and stage_code.upper() in ('GL1', 'GL2') and max_r < 5.0
            if is_flat_quad or is_origin_debris or is_origin_billboard or is_wind_cone:
                skipped_local += 1
                continue

        # Skip huge completely-flat under-snow footprint buffer planes (GL1 obj[250]: 7056 verts at flat y=0)
        if dy < 0.001 and slots[0][0] > 5000 and max(dx, dz) > 40.0:
            skipped_dup += 1
            continue

        pos = ptr + 0x90
        obj_texs = set()
        obj_w2s = set()
        while pos + 4 <= nxt_ptr:
            sz = struct.unpack_from('<I', mdl, pos)[0]
            if sz == 0x12345678 or sz == 0 or pos + sz > nxt_ptr:
                break
            obj_w2s.add(struct.unpack_from('<I', mdl, pos + 8)[0])
            if struct.unpack_from('<I', mdl, pos + 0x60)[0] >= 1:
                obj_texs.add(struct.unpack_from('<I', mdl, pos + 0x6C)[0])
            pos += sz

        # Skip untextured collision/trigger/stencil masks (e.g. GL2 obj[80], GL1 obj[245])
        if not obj_texs:
            skipped_local += 1
            continue

        # Skip tiny reflection-probe cubes sharing only reflection dome textures (e.g. BC obj[93])
        if refl_dome_texs and tot_nv <= 32 and obj_texs.issubset(refl_dome_texs):
            skipped_sky += 1
            continue

        # Skip BC sub-horizon underwater mountain/island reflection meshes (rendered only behind stencil water in DOA2U)
        if stage_code.upper() == 'BC' and miny < -3.0 and maxy <= 0.25 and max_r > 20.0:
            skipped_sky += 1
            continue

        # Classify distant sky domes & cloud billboards (r > 650, dy > 50)
        is_sky_obj = (max_r > 650.0 and dy > 50.0)
        if is_sky_obj:
            # Always skip underwater/sub-horizon inverted reflection domes & clouds (maxy <= 0.5)
            if maxy <= 0.5 or skip_sky_domes:
                skipped_sky += 1
                continue
            # Scale ALL sky dome & cloud objects uniformly to preserve DOA2U depth layering inside DOA4 far clip!
            emit_object(oi, obj_scale=sky_uniform_scale, is_sky_obj=True)
            continue

        # Skip high-altitude additive sun-flare quads (GL1 obj[252,253], GL2 obj[175]),
        # EXCEPT BC obj[282] which is the warm tropical sun halo visible in the sky!
        if 0x5 in obj_w2s and max_r > 150.0 and maxy > 80.0 and tot_nv <= 64 and not (sc_upper == 'BC' and oi == 282):
            skipped_sky += 1
            continue

        # Deduplicate ONLY small breakable prop clones (e.g. GL2 cracked/intact pillar pairs obj[185..189] vs obj[122..126]);
        # keep GL2 broken crystal stumps obj[75..79] which are tagged mutually-exclusive (0xD2F80020..24)!
        bb = (minx, maxx, miny, maxy, minz, maxz)
        if max(dx, dy, dz) < 6.0 and not (sc_upper == 'GL2' and 75 <= oi <= 79):
            is_dup = False
            for prev_bb, prev_nv, prev_texs in seen_small_bboxes:
                if abs(tot_nv - prev_nv) <= max(4, int(prev_nv * 0.05)) and all(abs(bb[k] - prev_bb[k]) <= 0.30 for k in range(6)) and (obj_texs & prev_texs):
                    is_dup = True
                    break
            if is_dup:
                skipped_dup += 1
                continue
            seen_small_bboxes.append((bb, tot_nv, obj_texs))

        # Keep near/mid terrain & water at EXACT 1:1 scale; only clamp far ocean verts beyond r=740m radially!
        clamp_r = 740.0 if max_r > 740.0 else 0.0
        emit_object(oi, clamp_r=clamp_r)

    # Emit stage-specific instanced props (New Zack Island: 69 shoreline palms + 6 hero beach palm trunks + 2 sailboats;
    # hero palm fronds obj[236..243] are emitted in live wind-swaying dynamic VBUFs 0xD2F9000A/B!)
    inst_count = 0
    if stage_code.upper() == 'BC':
        hero_palm_idx = 0
        for obj_id, ipos, irot, isc, fcut in _parse_sbc_instances(doa2u_dat_raw, tables):
            if obj_id < n_obj:
                if 236 <= obj_id <= 243:
                    continue
                ftag = (0, 0)
                if obj_id in (244, 245):
                    hero_palm_idx += 1
                    ftag = (hero_palm_idx, 0)
                emit_object(obj_id, transform=(ipos, irot, isc), force_cutout=fcut, fade_tag=ftag)
                inst_count += 1

    # Merge each (sort_bucket, shader_id, tex0, alpha_mode, cull_mode, fade_tag, lit_tag, custom_tag, sharper) group
    # Draw order: sky (-1) -> opaque (0) -> cutout foliage (1) -> alpha blend/water (2,3) -> foam (4) -> sun halo (5)
    merged_meshes = []
    for key in sorted(groups.keys()):
        sort_bucket, shader_id, tex0, alpha_mode, cull_mode, fade_tag, lit_tag, custom_tag, sharper = key
        mat = {'tex0': tex0, 'alpha_mode': alpha_mode, 'shader': shader_id, 'cull': cull_mode, 'fade_tag': fade_tag}
        if sort_bucket < 0:
            # Sky domes (-2) & sky clouds (-1) draw first with Z-write OFF so distant terrain/lakes never slice through sky,
            # and sky clouds can never paint over foreground jungle foliage or mountains!
            mat['zwrite'] = False
        if custom_tag:
            mat['custom_tag'] = custom_tag
        if own_bias:
            mat['lod_bias'] = -0.5 * sharper
        is_dyn_snow_floor = (custom_tag in (0xD2F90019, 0xD2F90030))
        if is_dyn_snow_floor:
            mat['dedicated_vb'] = True
        if shader_id in (0x20, 0x01):
            if sc_upper == 'GL2' and lit_tag == 1:
                mat['lit'] = GL2_ICE_PILLAR_LIT
            elif sc_upper == 'GL2' and lit_tag == 3:
                mat['lit'] = GL2_ICE_FLOOR_LIT
            elif sc_upper == 'BC' and lit_tag == 2:
                mat['lit'] = BC_SAND_LIT
            else:
                mat['lit'] = lit_params
        def _emit_chunk(vb_bytes, nv_cnt, idx_list):
            if is_dyn_snow_floor:
                # Prepend 1 unused sentinel vertex (0xD250CAFE) so ResolveDynamicVbufAddr locates each chunk cleanly
                sv = struct.pack('>3fI2e', 0.0, -500.0, 0.0, 0xD250CAFE, 0.0, 0.0)
                merged_meshes.append((sv + vb_bytes, nv_cnt + 1, [x + 1 for x in idx_list], dict(mat)))
            else:
                merged_meshes.append((vb_bytes, nv_cnt, idx_list, mat))
        cur_vb = bytearray()
        cur_nv = 0
        cur_idxs = []
        for vb_b, nv, idxs in groups[key]:
            if cur_nv > 0 and (cur_nv + nv > max_strip_verts or len(cur_idxs) + len(idxs) + 3 > max_strip_indices):
                _emit_chunk(bytes(cur_vb), cur_nv, cur_idxs)
                cur_vb = bytearray(); cur_nv = 0; cur_idxs = []
            base_v = cur_nv
            cur_vb.extend(vb_b)
            cur_nv += nv
            if cur_idxs:
                cur_idxs.append(cur_idxs[-1])
                cur_idxs.append(base_v + idxs[0])
                if len(cur_idxs) & 1:
                    cur_idxs.append(base_v + idxs[0])
            cur_idxs.extend(base_v + x for x in idxs)
        if cur_nv > 0:
            _emit_chunk(bytes(cur_vb), cur_nv, cur_idxs)

    log(f"  Skipped {skipped_local} local/templates, {skipped_sky} sky/refl, {skipped_dup} clones; instanced {inst_count} props; merged {total_submeshes} submeshes -> {len(merged_meshes)} draw calls")
    return textures, merged_meshes


def _extract_floor_points(raw, y_offset=0.0, z_offset=0.0, x_offset=0.0, yaw_deg=0.0):
    """Extract upward-facing playable terrain vertices (Slot 0 ny > 0.70 within playable arena Y)."""
    common0, usz = struct.unpack_from('<II', raw, 0x0C)
    mdl = raw[0x14:0x14+usz]
    n_obj = struct.unpack_from('<I', mdl, 4)[0]
    obj_ptrs = struct.unpack_from(f'<{n_obj}I', mdl, 0x14)
    cy = math.cos(math.radians(yaw_deg))
    sy = math.sin(math.radians(yaw_deg))
    has_yaw = abs(yaw_deg) > 1e-6
    pts = []
    for ptr in obj_ptrs:
        slots = [struct.unpack_from('<4I', mdl, ptr + 0x0C + s * 16) for s in range(8)]
        # Slot 0 has explicit normals -> filter ny > 0.70 and playable Y range!
        nv0, fo0 = slots[0][0], slots[0][1]
        for vi in range(nv0):
            x, y, z, nx, ny, nz = struct.unpack_from('<6f', raw, fo0 + vi * 32)
            xx = x + x_offset
            yy = y + y_offset
            zz = z + z_offset
            if has_yaw:
                xx, zz = xx * cy + zz * sy, -xx * sy + zz * cy
            if ny > 0.70 and -5.5 <= yy <= 0.8 and abs(xx) < 35.0 and abs(zz) < 35.0:
                pts.append((xx, yy, zz))
    return pts
