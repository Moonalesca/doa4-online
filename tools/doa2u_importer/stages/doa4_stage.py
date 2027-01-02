"""DOA4's stage format: stage.tp for the slot of DOA4's own aquarium (stage_AQU), Xbox 360 byte order.

Pictures in the 360's tiled order with their small levels, points as DOA4's shaders take them, materials, and the file itself.
Obj 0 is drawn once a frame at the middle of the world, Obj 1 holds what fighters throw shadows on, and Obj 2 is a tiny hidden
dummy, so that the game's 10 x 10 tiling loop draws nothing.
"""
import math
import struct

# ---- pictures: the Xbox 360's tiling ----
# From the Blender script for DOA4's models credited in THIRD_PARTY_NOTICES.md (sheikproject, XeNTaX).


def _align(v, a=0x1000):
    return (v + a - 1) & ~(a - 1)


def _tile360_chunks(texel_pitch, width, height):
    v12 = 1 << ((texel_pitch >> 4) - (texel_pitch >> 2) + 3)
    v51 = (texel_pitch >> 2) + (texel_pitch >> 1 >> (texel_pitch >> 2))
    v36 = ~(v12 - 1) & v12
    v42 = ~(v12 - 1) & width
    rect_w = width if width < v36 else v36

    for i in range(height):
        v47 = (((width + 0x1F) & 0xFFFFFFE0) >> 5) * (i >> 5)
        v44 = (i >> 4) & 1
        v46 = 16 * (i & 1) + (((i >> 3) & 1) << (v51 + 6))
        v41 = 4 * (i & 6)
        v45 = 0xFF & (2 * ((i >> 3) & 1))
        v22 = (
            v46
            + (((v41 << (v51 + 6)) >> 6) & 0xF)
            + 2 * (
                ((v41 << (v51 + 6)) >> 6 & 0xFFFFFFF0)
                + ((v47 << (v51 + 6)) & 0x1FFFFFFF)
            )
        )
        yield 8 * (
            (v22 & 0xFFFFFE00)
            + 4 * (
                ((v44 + 2 * (v45 & 3)) & 0xFFFFFFFE)
                + 8 * (
                    ((v22 >> 6) & 7)
                    + 8 * (((0xFF & v44) + 2 * (v45 & 3)) & 1)
                )
            )
        ) + (v22 & 0x3F), rect_w << v51

        v48 = v36
        while v48 < v42:
            v25 = ((v41 + (v48 & 7)) << (v51 + 6)) >> 6
            v26 = v46 + (v25 & 0xF) + 2 * (
                (v25 & 0xFFFFFFF0)
                + (((v47 + (v48 >> 5)) << (v51 + 6)) & 0x1FFFFFFF)
            )
            v27 = v44 + 2 * ((v45 + (0xFF & (v48 >> 3))) & 3)
            v28 = ((v26 >> 6) & 7) + 8 * (
                ((0xFF & v44) + 2 * ((v45 + (0xFF & (v48 >> 3))) & 3)) & 1
            )
            yield 8 * (
                (v26 & 0xFFFFFE00) + 4 * ((v27 & 0xFFFFFFFE) + 8 * v28)
            ) + (v26 & 0x3F), v12 << v51
            v48 += v12

        if v48 < width:
            v31 = v44 + 2 * ((v45 + (0xFF & (v48 >> 3))) & 3)
            v32 = (
                v46
                + (((v41 + (v48 & 7)) << (v51 + 6) >> 6) & 0xF)
                + 2 * (
                    (((v41 + (v48 & 7)) << (v51 + 6) >> 6) & 0xFFFFFFF0)
                    + (((v47 + (v48 >> 5)) << (v51 + 6)) & 0x1FFFFFFF)
                )
            )
            yield 8 * (
                (v32 & 0xFFFFFE00)
                + 4 * (
                    (v31 & 0xFFFFFFFE)
                    + 8 * (((v32 >> 6) & 7) + 8 * (v31 & 1))
                )
            ) + (v32 & 0x3F), (width - v48) << v51


def _xbox_swap(data, pitch):
    if pitch == 4:
        out = bytearray(len(data))
        out[0::4] = data[3::4]
        out[1::4] = data[2::4]
        out[2::4] = data[1::4]
        out[3::4] = data[0::4]
        return bytes(out)
    elif pitch != 1:
        out = bytearray(len(data))
        out[0::2] = data[1::2]
        out[1::2] = data[0::2]
        return bytes(out)
    return data


def _unswizzle_xbox1(src, w, h, bpp=4):
    out = bytearray(w * h * bpp)
    mask_x = 0
    mask_y = 0
    bit = 1
    mx, my = w, h
    while mx > 1 or my > 1:
        if mx > 1:
            mask_x |= bit
            bit <<= 1
            mx >>= 1
        if my > 1:
            mask_y |= bit
            bit <<= 1
            my >>= 1
    x_bits = []
    y_bits = []
    for x in range(w):
        v = 0; tx = x; m = mask_x
        while m:
            lsb = m & -m
            if tx & 1: v |= lsb
            tx >>= 1
            m &= ~lsb
        x_bits.append(v)
    for y in range(h):
        v = 0; ty = y; m = mask_y
        while m:
            lsb = m & -m
            if ty & 1: v |= lsb
            ty >>= 1
            m &= ~lsb
        y_bits.append(v)
    for y in range(h):
        yb = y_bits[y]
        row_off = y * w * bpp
        for x in range(w):
            si = (yb | x_bits[x]) * bpp
            di = row_off + x * bpp
            out[di:di+bpp] = src[si:si+bpp]
    return bytes(out)


def tile_texture_360(linear_data, d3d8_fmt, w, h, already_linear=False):
    if d3d8_fmt == 0x0C:      # DXT1
        x360_fmt, pitch, fnc = 0x52, 8, 4
    elif d3d8_fmt == 0x0E:    # DXT3
        x360_fmt, pitch, fnc = 0x53, 16, 4
    elif d3d8_fmt == 0x0F:    # DXT5
        x360_fmt, pitch, fnc = 0x54, 16, 4
    elif d3d8_fmt in (0x06, 0x07):  # A8R8G8B8 / X8R8G8B8
        x360_fmt, pitch, fnc = 0x86, 4, 1
        if not already_linear:
            linear_data = _unswizzle_xbox1(linear_data, w, h, 4)
    else:
        raise ValueError(f"Unsupported D3D8 format 0x{d3d8_fmt:02X}")

    tw, th = max(1, (w + fnc - 1) // fnc), max(1, (h + fnc - 1) // fnc)
    need_linear = tw * th * pitch
    if len(linear_data) < need_linear:
        linear_data = linear_data + b'\x00' * (need_linear - len(linear_data))

    chunks = list(_tile360_chunks(pitch, tw, th))
    end = max(o + s for o, s in chunks)
    padded = _align(tw, 32) * _align(th, 32) * pitch
    total_sz = _align(max(end, padded), 0x1000)

    tiled = bytearray(total_sz)
    pos = 0
    for off, sz in chunks:
        tiled[off:off+sz] = _xbox_swap(linear_data[pos:pos+sz], pitch)
        pos += sz
    return bytes(tiled), x360_fmt


def make_tx2d_desc(x360_fmt, w, h, data_off, max_mip=0, mip_off=0):
    dxt = x360_fmt in (0x52, 0x53, 0x54, 0x71)
    pitch = _align(w, 128 if dxt else 32) // 32
    f4 = ((max_mip & 0xF) << 6) if max_mip > 0 else 0
    f5 = ((mip_off & 0xFFFFF000) | 0x00000200) if max_mip > 0 else 0x00000200
    return struct.pack(
        '>10I',
        0x00030001, 0, 0xFFFF0000, 0xFFFF0000,
        0x80000002 | (pitch << 22),
        (data_off & 0xFFFFF000) | x360_fmt,
        (w - 1) | ((h - 1) << 13),
        0x0D10 if dxt else 0x0C14,
        f4,
        f5,
    )


# ---- points: half floats, packed normals, rounder meshes ----


def _clamp_f16(v):
    if not math.isfinite(v):
        return 0.0
    if v > 65000.0: return 65000.0
    if v < -65000.0: return -65000.0
    return v


def _pack_hend3n_vec(nx, ny, nz):
    l = math.sqrt(nx * nx + ny * ny + nz * nz)
    if l > 1e-6:
        nx /= l; ny /= l; nz /= l
    else:
        nx, ny, nz = 0.0, 1.0, 0.0
    ix = max(-1023, min(1023, int(round(nx * 1023.0)))) & 0x7FF
    iy = max(-1023, min(1023, int(round(ny * 1023.0)))) & 0x7FF
    iz = max(-511,  min(511,  int(round(nz * 511.0))))  & 0x3FF
    return ix | (iy << 11) | (iz << 22)


def _unpack_hend3n_vec(p):
    ix = p & 0x7FF
    if ix & 0x400: ix -= 0x800
    iy = (p >> 11) & 0x7FF
    if iy & 0x400: iy -= 0x800
    iz = (p >> 22) & 0x3FF
    if iz & 0x200: iz -= 0x400
    return (ix / 1023.0, iy / 1023.0, iz / 511.0)


def _unpack_sh20_verts(vb, nv):
    out = []
    for vi in range(nv):
        x, y, z, npk, u, v = struct.unpack_from('>3fI2e', vb, vi * 20)
        nx, ny, nz = _unpack_hend3n_vec(npk)
        out.append((x, y, z, nx, ny, nz, float(u), float(v)))
    return out


def _subdivide_strip_loop(verts_xyz_n_uv, strip_idxs, smooth_strength=0.80):
    """Crease-preserving 1-level Loop subdivision on a triangle strip.
    - Spatial adjacency is welded by quantized (x, y, z) so UV seams stay watertight & smoothly shaded!
    - True geometric boundary edges (only 1 adjacent triangle, e.g. rubber duck eye sockets) stay pinned!
    Input:  verts_xyz_n_uv = list of (x, y, z, nx, ny, nz, u, v), strip_idxs = list of int
    Output: (new_verts_xyz_n_uv, new_strip_idxs)"""
    tris = []
    for k in range(len(strip_idxs) - 2):
        a, b, c = strip_idxs[k], strip_idxs[k + 1], strip_idxs[k + 2]
        if a == b or b == c or a == c:
            continue
        if k & 1:
            tris.append((a, c, b))
        else:
            tris.append((a, b, c))
    if not tris:
        return verts_xyz_n_uv, strip_idxs

    # Spatial position welding table (0.1 mm quantization)
    pos_key = {}
    pos_list = []
    v_to_pid = []
    for x, y, z, nx, ny, nz, u, v in verts_xyz_n_uv:
        key = (int(round(x * 10000.0)), int(round(y * 10000.0)), int(round(z * 10000.0)))
        pid = pos_key.get(key)
        if pid is None:
            pid = len(pos_list)
            pos_key[key] = pid
            pos_list.append((x, y, z))
        v_to_pid.append(pid)

    # Spatial edge -> list of opposite spatial vertex IDs
    edge_opp = {}
    adj_pids = [set() for _ in range(len(pos_list))]
    for a, b, c in tris:
        pa, pb, pc = v_to_pid[a], v_to_pid[b], v_to_pid[c]
        if pa == pb or pb == pc or pa == pc:
            continue
        adj_pids[pa].add(pb); adj_pids[pa].add(pc)
        adj_pids[pb].add(pa); adj_pids[pb].add(pc)
        adj_pids[pc].add(pa); adj_pids[pc].add(pb)
        for u_p, v_p, o_p in ((pa, pb, pc), (pb, pc, pa), (pc, pa, pb)):
            ek = (u_p, v_p) if u_p < v_p else (v_p, u_p)
            edge_opp.setdefault(ek, []).append(o_p)

    # Boundary spatial vertices (incident to any edge with != 2 incident tris) stay pinned!
    boundary_pids = set()
    for (u_p, v_p), opps in edge_opp.items():
        if len(opps) != 2:
            boundary_pids.add(u_p)
            boundary_pids.add(v_p)

    # 1. Compute smoothed "even" spatial positions (Loop weights blended by smooth_strength)
    even_pos = list(pos_list)
    for pid, (x, y, z) in enumerate(pos_list):
        if pid in boundary_pids:
            continue
        nbrs = adj_pids[pid]
        n = len(nbrs)
        if n < 3:
            continue
        beta = (3.0 / 16.0) if n == 3 else (3.0 / (8.0 * n))
        sx = sy = sz = 0.0
        for npid in nbrs:
            nx0, ny0, nz0 = pos_list[npid]
            sx += nx0; sy += ny0; sz += nz0
        w_self = 1.0 - n * beta
        lx = w_self * x + beta * sx
        ly = w_self * y + beta * sy
        lz = w_self * z + beta * sz
        even_pos[pid] = (
            x + (lx - x) * smooth_strength,
            y + (ly - y) * smooth_strength,
            z + (lz - z) * smooth_strength,
        )

    # 2. Compute smoothed "odd" edge midpoint spatial positions
    odd_pos = {}
    for ek, opps in edge_opp.items():
        p0 = pos_list[ek[0]]
        p1 = pos_list[ek[1]]
        mx = 0.5 * (p0[0] + p1[0]); my = 0.5 * (p0[1] + p1[1]); mz = 0.5 * (p0[2] + p1[2])
        if len(opps) == 2 and ek[0] not in boundary_pids and ek[1] not in boundary_pids:
            o0 = pos_list[opps[0]]; o1 = pos_list[opps[1]]
            lx = 0.375 * (p0[0] + p1[0]) + 0.125 * (o0[0] + o1[0])
            ly = 0.375 * (p0[1] + p1[1]) + 0.125 * (o0[1] + o1[1])
            lz = 0.375 * (p0[2] + p1[2]) + 0.125 * (o0[2] + o1[2])
            odd_pos[ek] = (
                mx + (lx - mx) * smooth_strength,
                my + (ly - my) * smooth_strength,
                mz + (lz - mz) * smooth_strength,
            )
        else:
            odd_pos[ek] = (mx, my, mz)

    # 3. Emit subdivided vertices & 4 sub-triangles per original triangle (preserving per-UV-island seams!)
    new_verts = []
    for vi, (x, y, z, nx, ny, nz, u, v) in enumerate(verts_xyz_n_uv):
        ex, ey, ez = even_pos[v_to_pid[vi]]
        new_verts.append([ex, ey, ez, 0.0, 0.0, 0.0, u, v])

    mid_cache = {}
    def get_mid(ia, ib):
        key = (ia, ib) if ia < ib else (ib, ia)
        mi = mid_cache.get(key)
        if mi is not None:
            return mi
        pa, pb = v_to_pid[ia], v_to_pid[ib]
        ek = (pa, pb) if pa < pb else (pb, pa)
        mx, my, mz = odd_pos.get(ek, (
            0.5 * (new_verts[ia][0] + new_verts[ib][0]),
            0.5 * (new_verts[ia][1] + new_verts[ib][1]),
            0.5 * (new_verts[ia][2] + new_verts[ib][2]),
        ))
        ua, va = verts_xyz_n_uv[ia][6], verts_xyz_n_uv[ia][7]
        ub, vb = verts_xyz_n_uv[ib][6], verts_xyz_n_uv[ib][7]
        mi = len(new_verts)
        new_verts.append([mx, my, mz, 0.0, 0.0, 0.0, 0.5 * (ua + ub), 0.5 * (va + vb)])
        mid_cache[key] = mi
        return mi

    new_tris = []
    for a, b, c in tris:
        mab = get_mid(a, b)
        mbc = get_mid(b, c)
        mca = get_mid(c, a)
        new_tris.append((a, mab, mca))
        new_tris.append((mab, b, mbc))
        new_tris.append((mca, mbc, c))
        new_tris.append((mab, mbc, mca))

    # 4. Recompute smooth area-weighted vertex normals welded across UV seams!
    norm_accum = {}
    v_nkey = []
    for vi, vtx in enumerate(new_verts):
        nk = (int(round(vtx[0] * 10000.0)), int(round(vtx[1] * 10000.0)), int(round(vtx[2] * 10000.0)))
        v_nkey.append(nk)
        if nk not in norm_accum:
            norm_accum[nk] = [0.0, 0.0, 0.0]

    for a, b, c in new_tris:
        pa, pb, pc = new_verts[a], new_verts[b], new_verts[c]
        e1x, e1y, e1z = pb[0] - pa[0], pb[1] - pa[1], pb[2] - pa[2]
        e2x, e2y, e2z = pc[0] - pa[0], pc[1] - pa[1], pc[2] - pa[2]
        fnx = e1y * e2z - e1z * e2y
        fny = e1z * e2x - e1x * e2z
        fnz = e1x * e2y - e1y * e2x
        for vi in (a, b, c):
            acc = norm_accum[v_nkey[vi]]
            acc[0] += fnx; acc[1] += fny; acc[2] += fnz

    out_verts = []
    for vi, vtx in enumerate(new_verts):
        nx, ny, nz = norm_accum[v_nkey[vi]]
        nl = math.sqrt(nx * nx + ny * ny + nz * nz)
        if nl > 1e-8:
            nx /= nl; ny /= nl; nz /= nl
        else:
            nx, ny, nz = 0.0, 1.0, 0.0
        out_verts.append((vtx[0], vtx[1], vtx[2], nx, ny, nz, vtx[6], vtx[7]))

    # 5. Pack triangles back into an indexed triangle strip with parity-preserving degenerate joins
    out_strip = []
    for a, b, c in new_tris:
        if out_strip:
            out_strip.append(out_strip[-1])
            out_strip.append(a)
            if len(out_strip) & 1:
                out_strip.append(a)
        out_strip.extend((a, b, c))
    return out_verts, out_strip


# ---- meshes, materials and the whole file ----

LOD_BIAS = -1.5         # nearly every material of DOA4's own stages has this one


def _pack_chunks(meshes, max_verts=30000, max_indices=60000):
    chunks = []
    cur_vb = bytearray(); cur_nv = 0
    cur_ib = bytearray(); cur_ni = 0
    cur_mats = []
    cur_shader = None
    for vb_bytes, nv, idxs, mat in meshes:
        sh = mat.get('shader', 0x04)
        if mat.get('dedicated_vb'):
            if cur_nv > 0:
                chunks.append((bytes(cur_vb), cur_nv, bytes(cur_ib), cur_ni, cur_mats, cur_shader))
                cur_vb = bytearray(); cur_nv = 0
                cur_ib = bytearray(); cur_ni = 0
                cur_mats = []
            ib = b''.join(struct.pack('>H', idx) for idx in idxs)
            chunks.append((vb_bytes, nv, ib, len(idxs), [(0, len(idxs), mat)], sh))
            continue
        if cur_nv > 0 and (sh != cur_shader or cur_nv + nv > max_verts or cur_ni + len(idxs) > max_indices):
            chunks.append((bytes(cur_vb), cur_nv, bytes(cur_ib), cur_ni, cur_mats, cur_shader))
            cur_vb = bytearray(); cur_nv = 0
            cur_ib = bytearray(); cur_ni = 0
            cur_mats = []
        cur_shader = sh
        base_v = cur_nv
        start_i = cur_ni
        cur_vb.extend(vb_bytes)
        cur_nv += nv
        for idx in idxs:
            cur_ib.extend(struct.pack('>H', base_v + idx))
        cur_ni += len(idxs)
        cur_mats.append((start_i, len(idxs), mat))
    if cur_nv > 0:
        chunks.append((bytes(cur_vb), cur_nv, bytes(cur_ib), cur_ni, cur_mats, cur_shader))
    return chunks


def _build_geodecl(chunks, vbuf_start_idx, ibuf_start_idx):
    n = len(chunks)
    tbl_sz = _align(n * 4, 0x10)
    sub_start = 0x30 + tbl_sz
    sub_sz = 0xA0
    stride_off = 0x90
    total_sz = sub_start + n * sub_sz
    buf = bytearray(total_sz)
    buf[0:8] = b'GeoDecl\x00'
    struct.pack_into('>I', buf, 0x08, 0xFF000100)
    struct.pack_into('>I', buf, 0x0C, 0x30)
    struct.pack_into('>I', buf, 0x10, total_sz)
    struct.pack_into('>I', buf, 0x14, n)
    struct.pack_into('>I', buf, 0x18, n)
    struct.pack_into('>I', buf, 0x20, 0x30)
    for k, (vb, nv, ib, ni, mats, sh) in enumerate(chunks):
        so = sub_start + k * sub_sz
        struct.pack_into('>I', buf, 0x30 + k * 4, so)
        struct.pack_into('>7I', buf, so, stride_off, 1, ibuf_start_idx + k, ni, 4, nv, 1)
        elems = [(0x00, 0x002A23B9, 0, 0)]  # POS0 (FLOAT3)
        if sh in (0x20, 0x01):
            elems.extend([
                (0x0C, 0x002A2190, 3, 0),  # NORM0 (HEND3N)
                (0x10, 0x002C235F, 5, 0),  # TEX0 (FLOAT16_2)
            ])
            vstride = 0x14
        else:
            elems.extend([
                (0x0C, 0x00182886, 10, 0), # COLOR0 (D3DCOLOR)
                (0x10, 0x002C235F, 5, 0),  # TEX0 (FLOAT16_2)
            ])
            vstride = 0x14
        ep = so + 0x30
        for eoff, etype, euse, euidx in elems:
            struct.pack_into('>HHIBBBB', buf, ep, 0, eoff, etype, 0, euse, euidx, 0)
            ep += 12
        struct.pack_into('>HHII', buf, ep, 0x00FF, 0x0000, 0xFFFFFFFF, 0)
        struct.pack_into('>4I', buf, so + stride_off, vbuf_start_idx + k, vstride, 0, 0)
    return bytes(buf)


def _build_mat_block(mat_idx, decl_idx, start_i, count_i, mat):
    """Exact DOA4 Xbox 360 material block: supports 0x04, 0x01 and 0x20 (lit + live shadows)."""
    sh = mat.get('shader', 0x04)
    ntex = 2 if sh == 0x20 else 1
    b = bytearray(0xC0 + ntex * 0x40)
    lod_bias = mat.get('lod_bias', LOD_BIAS)
    alpha_mode = mat.get('alpha_mode', 2 if mat.get('alpha') else 0)
    cull_mode = mat.get('cull', 2)
    zwrite_override = mat.get('zwrite', None)
    fade_a, fade_b = mat.get('fade_tag', (0, 0))
    tier = mat.get('tier', 0) & 0xFF
    if 'custom_tag' in mat:
        fade_word = mat['custom_tag']
    elif tier or fade_a:
        fade_word = 0xD2000000 | (tier << 16) | ((fade_a & 0xFF) << 8) | (fade_b & 0xFF)
    else:
        fade_word = 0
    struct.pack_into('>I', b, 0x00, mat_idx)
    struct.pack_into('>I', b, 0x04, fade_word) # 0 normally, or 0xD2TTaabb (TT=tier, aa/bb=fade groups), or 0xD2F9xxxx dynamic particles
    struct.pack_into('>I', b, 0x08, decl_idx)
    struct.pack_into('>I', b, 0x10, start_i)
    struct.pack_into('>I', b, 0x14, count_i)
    struct.pack_into('>I', b, 0x18, ntex)
    struct.pack_into('>I', b, 0x1C, 0xC0)      # layer 0 offset
    struct.pack_into('>I', b, 0x20, 0x80)      # color block offset
    struct.pack_into('>I', b, 0x30, sh)
    struct.pack_into('>I', b, 0x34, 1)
    struct.pack_into('>I', b, 0x3C, 0xFFFFFFFF)
    # Render states (+0x50 blend, +0x54 src, +0x58 dst, +0x60 atest, +0x64 aref, +0x68 zwrite, +0x70 cull)
    if alpha_mode == 1:  # Cutout foliage (palm fronds): alpha test ON + Z-write ON
        struct.pack_into('>I', b, 0x50, 1)
        struct.pack_into('>I', b, 0x54, 6)     # D3DBLEND_SRCALPHA
        struct.pack_into('>I', b, 0x58, 7)     # D3DBLEND_INVSRCALPHA
        struct.pack_into('>I', b, 0x60, 1)     # alpha test ON
        struct.pack_into('>I', b, 0x64, 0x50)  # alpha ref = 80
        struct.pack_into('>I', b, 0x68, 1)     # Z-write ON
    elif alpha_mode == 2:  # Standard translucent alpha blend (water, foam, clouds, snow edges, ice shells, fadeable swimmers)
        struct.pack_into('>I', b, 0x50, 1)
        struct.pack_into('>I', b, 0x54, 6)     # D3DBLEND_SRCALPHA
        struct.pack_into('>I', b, 0x58, 7)     # D3DBLEND_INVSRCALPHA
        struct.pack_into('>I', b, 0x60, 0)
        struct.pack_into('>I', b, 0x64, 0)
        struct.pack_into('>I', b, 0x68, 1 if zwrite_override is True else 0)
    elif alpha_mode == 3:  # Additive glow
        struct.pack_into('>I', b, 0x50, 1)
        struct.pack_into('>I', b, 0x54, 6)     # D3DBLEND_SRCALPHA
        struct.pack_into('>I', b, 0x58, 1)     # D3DBLEND_ONE
        struct.pack_into('>I', b, 0x60, 0)
        struct.pack_into('>I', b, 0x68, 0)
    else:  # Opaque
        struct.pack_into('>I', b, 0x50, 0)
        struct.pack_into('>I', b, 0x54, 6)
        struct.pack_into('>I', b, 0x58, 7)
        struct.pack_into('>I', b, 0x68, 0 if zwrite_override is False else 1)
    struct.pack_into('>I', b, 0x70, cull_mode)
    if sh in (0x20, 0x01):
        lit = mat.get('lit', {'diff': (1.0, 1.0, 1.0), 'spec': (0.25, 0.25, 0.25), 'amb': (0.72, 0.74, 0.78), 'shin': 6.0})
        struct.pack_into('>3f', b, 0x80, *lit['diff'])
        struct.pack_into('>3f', b, 0x90, *lit['spec'])
        struct.pack_into('>3f', b, 0xA0, *lit['amb'])
        struct.pack_into('>f',  b, 0xB0, lit['shin'])
        # Layer 0 (+0xC0): Albedo diffuse map (mapType = 0)
        struct.pack_into('>I', b, 0xC0, 0)
        struct.pack_into('>I', b, 0xC4, 0)
        struct.pack_into('>I', b, 0xC8, mat['tex0'])
        if mat.get('clamp'):
            struct.pack_into('>II', b, 0xD0, 2, 2)
        struct.pack_into('>f', b, 0xE4, lod_bias)
        if sh == 0x20:
            # Layer 1 (+0x100): DOA4 Live Real-Time Fighter Shadow Map (idx=1, mapType=1, texId=0xFFFFFFFF)
            struct.pack_into('>I', b, 0x100, 1)
            struct.pack_into('>I', b, 0x104, 1)
            struct.pack_into('>I', b, 0x108, 0xFFFFFFFF)
            struct.pack_into('>f', b, 0x124, 0.0)
    else:
        struct.pack_into('>3f', b, 0x80, 1.0, 1.0, 1.0)
        struct.pack_into('>3f', b, 0x90, 1.0, 1.0, 1.0)
        struct.pack_into('>3f', b, 0xA0, 1.0, 1.0, 1.0)
        # Layer 0 (+0xC0): Unlit vertex-colored diffuse map (mapType = 2, matches stage_AQU ObjGeo[0])
        struct.pack_into('>I', b, 0xC4, 2)
        struct.pack_into('>I', b, 0xC8, mat['tex0'])
        if mat.get('clamp'):
            struct.pack_into('>II', b, 0xD0, 2, 2)
        struct.pack_into('>f', b, 0xE4, lod_bias)
    return bytes(b)


def _build_objgeo(chunks, vbuf_start_idx, ibuf_start_idx, obj_id=0):
    geodecl = _build_geodecl(chunks, vbuf_start_idx, ibuf_start_idx)
    mats_all = []
    for ci, (vb, nv, ib, ni, mats, sh) in enumerate(chunks):
        for start_i, count_i, mat in mats:
            mats_all.append((ci, start_i, count_i, mat))
    n_mat = len(mats_all)
    mat_tbl_off = 0x40
    mat_tbl_sz = _align(n_mat * 4, 0x10)
    gd_off = mat_tbl_off + mat_tbl_sz
    mats_start = gd_off + len(geodecl)
    mat_blobs = [_build_mat_block(mi, ci, start_i, count_i, mat) for mi, (ci, start_i, count_i, mat) in enumerate(mats_all)]
    total_sz = mats_start + sum(len(mb) for mb in mat_blobs)

    buf = bytearray(total_sz)
    buf[0:8] = b'ObjGeo\x00\x00'
    struct.pack_into('>I', buf, 0x08, 0xFF000100)
    struct.pack_into('>I', buf, 0x0C, 0x30)
    struct.pack_into('>I', buf, 0x10, total_sz)
    struct.pack_into('>I', buf, 0x14, n_mat)
    struct.pack_into('>I', buf, 0x18, n_mat)
    struct.pack_into('>I', buf, 0x20, mat_tbl_off)
    struct.pack_into('>I', buf, 0x28, gd_off)
    struct.pack_into('>I', buf, 0x30, 0x00020000)
    struct.pack_into('>I', buf, 0x34, obj_id)

    buf[gd_off:gd_off+len(geodecl)] = geodecl
    mo = mats_start
    for mi, mb in enumerate(mat_blobs):
        struct.pack_into('>I', buf, mat_tbl_off + mi * 4, mo)
        buf[mo:mo+len(mb)] = mb
        mo += len(mb)
    return bytes(buf), n_mat


def _build_objinfo(n_mat):
    hdr_sz = 0x90
    tbl_sz = _align(n_mat * 4, 0x10)
    entries_start = hdr_sz + tbl_sz
    total_sz = entries_start + n_mat * 0x50
    buf = bytearray(total_sz)
    buf[0:8] = b'ObjInfo\x00'
    struct.pack_into('>I', buf, 0x08, 0xFF000100)
    struct.pack_into('>I', buf, 0x0C, 0x30)
    struct.pack_into('>I', buf, 0x10, total_sz)
    struct.pack_into('>I', buf, 0x14, n_mat)
    struct.pack_into('>I', buf, 0x18, n_mat)
    struct.pack_into('>I', buf, 0x20, hdr_sz)
    struct.pack_into('>I', buf, 0x30, 0x00010001)
    struct.pack_into('>I', buf, 0x40, 1)
    struct.pack_into('>I', buf, 0x4C, 2)
    struct.pack_into('>4f', buf, 0x60, 0.0, 0.0, 0.0, 5000.0)
    struct.pack_into('>4f', buf, 0x70, 0.0, 0.0, 0.0, 1.0)
    struct.pack_into('>3f', buf, 0x80, 5000.0, 5000.0, 5000.0)
    for mi in range(n_mat):
        eo = entries_start + mi * 0x50
        struct.pack_into('>I', buf, hdr_sz + mi * 4, eo)
        struct.pack_into('>I', buf, eo + 0x00, mi)
        struct.pack_into('>I', buf, eo + 0x04, 1)
        struct.pack_into('>I', buf, eo + 0x08, 2)
        struct.pack_into('>4f', buf, eo + 0x20, 0.0, 0.0, 0.0, 5000.0)
        struct.pack_into('>4f', buf, eo + 0x30, 0.0, 0.0, 0.0, 1.0)
        struct.pack_into('>3f', buf, eo + 0x40, 5000.0, 5000.0, 5000.0)
    return bytes(buf)


def build_doa4_stage_tp(aqu_template_raw, textures, merged_meshes):
    rtype3, roff3, rsz3, _ = struct.unpack_from('>4sIII', aqu_template_raw, 0x10 + 3*16)
    hie_bytes = aqu_template_raw[0x0C + roff3 : 0x0C + roff3 + rsz3]
    if aqu_template_raw[:4] != b'XPR2' or rtype3 != b'USER' or not hie_bytes or len(hie_bytes) != rsz3:
        raise ValueError("stage_AQU.tp is damaged")

    # Tiny degenerate dummy triangle far below the stage for unused Obj 1 and tiled Obj 2
    dummy_vb = struct.pack('>3fI2e', 0.0, -500.0, 0.0, 0xFFFFFFFF, 0.0, 0.0) * 3
    dummy_mat = {'tex0': 0, 'alpha': False}
    dummy_list = [(dummy_vb, 3, [0, 0, 0], dummy_mat)]

    # Split meshes: ObjGeo[0] = shader 0x04 / 0x01;
    # ObjGeo[1] = shader 0x20 (opaque lit arena floor/walls/props with LIVE FIGHTER SHADOWS via 0x8229BB10!).
    obj0_meshes = [m for m in merged_meshes if m[3].get('shader', 0x04) != 0x20] or dummy_list
    obj1_meshes = [m for m in merged_meshes if m[3].get('shader', 0x04) == 0x20] or dummy_list

    chunks0 = _pack_chunks(obj0_meshes)    # Obj 0: sky + alpha + cutout + Slot 1
    chunks1 = _pack_chunks(obj1_meshes)    # Obj 1: opaque lit arena geometry + LIVE SHADOWS!
    chunks2 = _pack_chunks(dummy_list)     # Obj 2: unused dummy

    all_chunks = chunks0 + chunks1 + chunks2
    n_vb = len(all_chunks)
    n_ib = len(all_chunks)
    n_tex = len(textures)

    og0, nm0 = _build_objgeo(chunks0, 0, 0, obj_id=0)
    og1, nm1 = _build_objgeo(chunks1, len(chunks0), len(chunks0), obj_id=1)
    og2, nm2 = _build_objgeo(chunks2, len(chunks0)+len(chunks1), len(chunks0)+len(chunks1), obj_id=2)

    o0 = 0x40
    o1 = o0 + len(og0)
    o2 = o1 + len(og1)
    mgeo_sz = o2 + len(og2)
    mgeo = bytearray(mgeo_sz)
    mgeo[0:8] = b'MdlGeo\x00\x00'
    struct.pack_into('>I', mgeo, 0x08, 0xFF000100)
    struct.pack_into('>I', mgeo, 0x0C, 0x30)
    struct.pack_into('>I', mgeo, 0x10, mgeo_sz)
    struct.pack_into('>I', mgeo, 0x14, 3)
    struct.pack_into('>I', mgeo, 0x18, 3)
    struct.pack_into('>I', mgeo, 0x20, 0x30)
    struct.pack_into('>3I', mgeo, 0x30, o0, o1, o2)
    mgeo[o0:o0+len(og0)] = og0
    mgeo[o1:o1+len(og1)] = og1
    mgeo[o2:o2+len(og2)] = og2

    oi0 = _build_objinfo(nm0)
    oi1 = _build_objinfo(nm1)
    oi2 = _build_objinfo(nm2)
    i0 = 0x40
    i1 = i0 + len(oi0)
    i2 = i1 + len(oi1)
    minfo_sz = i2 + len(oi2)
    minfo = bytearray(minfo_sz)
    minfo[0:8] = b'MdlInfo\x00'
    struct.pack_into('>I', minfo, 0x08, 0xFF000100)
    struct.pack_into('>I', minfo, 0x0C, 0x30)
    struct.pack_into('>I', minfo, 0x10, minfo_sz)
    struct.pack_into('>I', minfo, 0x14, 3)
    struct.pack_into('>I', minfo, 0x18, 3)
    struct.pack_into('>I', minfo, 0x20, 0x30)
    struct.pack_into('>3I', minfo, 0x30, i0, i1, i2)
    minfo[i0:i0+len(oi0)] = oi0
    minfo[i1:i1+len(oi1)] = oi1
    minfo[i2:i2+len(oi2)] = oi2

    pool = bytearray()
    tx2d_descs = []
    for d3d8_fmt, tw, th, raw_tex in textures:
        data_off = len(pool)
        if isinstance(raw_tex, list):
            # A picture with small levels ([mip0, mip1, ...], already linear BGRA for 0x06). Each level has pages of its own: without
            # the packed-levels bit neither the game's loader nor the GPU code has a smallest size, so 1 x 1 is fine too.
            tiled0, x360_fmt = tile_texture_360(raw_tex[0], d3d8_fmt, tw, th, already_linear=True)
            pool.extend(tiled0)
            max_mip = len(raw_tex) - 1
            mip_off = len(pool) if max_mip > 0 else 0
            for lvl in range(1, len(raw_tex)):
                mw = max(1, tw >> lvl)
                mh = max(1, th >> lvl)
                tiled_m, _ = tile_texture_360(raw_tex[lvl], d3d8_fmt, mw, mh, already_linear=True)
                pool.extend(tiled_m)
            tx2d_descs.append(make_tx2d_desc(x360_fmt, tw, th, data_off, max_mip=max_mip, mip_off=mip_off))
        else:
            tiled, x360_fmt = tile_texture_360(raw_tex, d3d8_fmt, tw, th)
            pool.extend(tiled)
            tx2d_descs.append(make_tx2d_desc(x360_fmt, tw, th, data_off))

    vbuf_descs = []
    for vb, nv, ib, ni, mats, sh in all_chunks:
        data_off = len(pool)
        pool.extend(vb)
        pool.extend(b'\x00' * (_align(len(pool), 0x1000) - len(pool)))
        vbuf_descs.append(struct.pack('>5I', 0x00010001, 0, 0xFFFF0000, data_off | 3, (len(vb) & ~3) | 2))

    ibuf_descs = []
    for vb, nv, ib, ni, mats, sh in all_chunks:
        data_off = len(pool)
        pool.extend(ib)
        pool.extend(b'\x00' * (_align(len(pool), 0x1000) - len(pool)))
        ibuf_descs.append(struct.pack('>5I', 0x00020001, 0, 0xFFFF0000, data_off, _align(len(ib), 16)))

    tex_start = 4
    vb_start = tex_start + n_tex
    ib_start = vb_start + n_vb
    user0 = struct.pack('>12I', 7, 4, n_tex, tex_start, n_vb, vb_start, n_ib, ib_start, 1, 2, 3, 0x10)

    resources = (
        [(b'USER', user0), (b'USER', bytes(mgeo)), (b'USER', bytes(minfo)), (b'USER', hie_bytes)]
        + [(b'TX2D', d) for d in tx2d_descs]
        + [(b'VBUF', d) for d in vbuf_descs]
        + [(b'IBUF', d) for d in ibuf_descs]
    )
    n_res = len(resources)
    table_end = 4 + n_res * 16
    name_off = table_end
    # XPR2 file header is 0x0C bytes, so header-relative offsets must be 4 mod 16 to make
    # (0x0C + off) 16-byte aligned in guest RAM for VMX lvx128 (sub_827831A0 material colors)!
    payload_start = _align(0x0C + table_end + 4, 16) - 0x0C

    hdr = bytearray(payload_start)
    struct.pack_into('>I', hdr, 0, n_res)
    cur_off = payload_start
    for i, (rtype, payload) in enumerate(resources):
        struct.pack_into('>4sIII', hdr, 4 + i * 16, rtype, cur_off, len(payload), name_off)
        hdr.extend(payload)
        cur_off += len(payload)

    total_hdr_file = _align(0x0C + len(hdr), 0x1000)
    hdr_sz_field = total_hdr_file - 0x0C
    hdr.extend(b'\x00' * (hdr_sz_field - len(hdr)))

    out = bytearray()
    out.extend(struct.pack('>4sII', b'XPR2', hdr_sz_field, len(pool)))
    out.extend(hdr)
    out.extend(pool)
    return bytes(out), {
        'n_tex': n_tex, 'n_vb': n_vb, 'n_ib': n_ib,
        'obj0_mats': nm0, 'obj1_mats': nm1, 'hdr_sz': total_hdr_file, 'data_sz': len(pool), 'total_sz': len(out),
    }
