"""DOA4's stage_dat.bin of a DOA2U stage: walls, floor, and the shapes that decide which walls fade in front of the camera.

The game checks every offset and count of the file before it lists the stage (src/doa4_doa2u_stage_data.h, which has the
layout). Whoever changes the layout changes that check as well, and the set's stages_version rises: see motion.py.
"""
import math
import struct

from .doa2u_stage import _parse_sbc_instances, hero_palms

# stage: (row of the FloorHmaps table, section of s*_dat.bin that holds the height map, how far our floor lies above it).
# The lift is ours, measured against what is seen:
# BC: the height map lies about 8 cm below obj[266]'s sand; the lift keeps the fighters' shoes cleanly on top of the dunes.
# GL1: it lies about 10 cm below obj[165]'s snow; -0.040 gives boots about 14 cm deep in the snow, as in DOA2U's Frozen Peaks.
FLOOR_HMAPS = {'BC': (0, 1, 0.082), 'GL1': (1, 0, -0.040), 'GL2': (2, 0, 0.005), 'SEA': (3, 0, 0.004)}

# The most metres the walls' corners may lie apart. The widest stage has 144 (New Zack Island), the others less than 50.
LARGEST_SPAN = 512.0


def _find_doa2u_coll_section(doa2u_dat_raw):
    """Scan all sections of a DOA2U s*_dat.bin for the w0 == 0x18 collision section."""
    cnt = struct.unpack_from('<I', doa2u_dat_raw, 0)[0] // 4
    offs = [struct.unpack_from('<I', doa2u_dat_raw, 4 * i)[0] for i in range(cnt)]
    used = sorted(o for o in offs if 0 < o < len(doa2u_dat_raw))
    for o in offs:
        if not (0 < o < len(doa2u_dat_raw)):
            continue
        nxt = next((u for u in used if u > o), len(doa2u_dat_raw))
        if nxt - o < 16:
            continue
        w0, w1, w2, w3 = struct.unpack_from('<4I', doa2u_dat_raw, o)
        if w0 == 0x18 and w1 < w2 <= w3 <= nxt - o and (w2 - w1) >= 36:
            return o, w0, w1, w2, w3
    raise ValueError("No 0x18 collision section found in DOA2U dat file")


def _sample_sloped_heights(floor_pts, x0, z0, cell, nx, nz):
    """Build an (nx+1) x (nz+1) heightfield from upward-facing stage floor points."""
    # Accumulate floor point Ys into nearest grid vertex bins
    bins = [[[] for _ in range(nz + 1)] for _ in range(nx + 1)]
    r_max = cell * 0.65
    for x, y, z in floor_pts:
        ix = int(round((x - x0) / cell))
        iz = int(round((z - z0) / cell))
        if 0 <= ix <= nx and 0 <= iz <= nz:
            gx = x0 + ix * cell
            gz = z0 + iz * cell
            if abs(x - gx) <= r_max and abs(z - gz) <= r_max:
                bins[ix][iz].append(y)

    grid_y = [[None for _ in range(nz + 1)] for _ in range(nx + 1)]
    known = []
    for ix in range(nx + 1):
        for iz in range(nz + 1):
            ys = bins[ix][iz]
            if ys:
                ys.sort()
                # 55th percentile tracks exact snow/ice/sand surface without floating over nearby cliffs
                v = ys[min(len(ys) - 1, int(len(ys) * 0.55))]
                grid_y[ix][iz] = v
                known.append((ix, iz, v))

    # Fill any empty cells from nearest known cell
    for ix in range(nx + 1):
        for iz in range(nz + 1):
            if grid_y[ix][iz] is None:
                if known:
                    best = min(known, key=lambda k: (k[0] - ix) ** 2 + (k[1] - iz) ** 2)
                    grid_y[ix][iz] = best[2]
                else:
                    grid_y[ix][iz] = 0.0
    return grid_y


def _sample_doa2u_heightmap(doa2u_dat_raw, stage_code, x0, z0, cell, nx, nz, x_offset=0.0, y_offset=0.0, z_offset=0.0, fallback_grid=None, arena_edges=None, *, tables):
    """Sample DOA2U's exact u16 12-bit floor heightmap (FUN_00146E90) onto the DOA4 (nx+1)x(nz+1) grid."""
    row, sec_idx, bias = FLOOR_HMAPS[stage_code.upper()]
    c_u, s_u, yb_u, xm_u, zm_u, h_nx, h_nz = tables['FloorHmaps'][row].tolist()
    (rim_x, rim_z), (mid_x, mid_z), (low_x, low_z) = [[round(v, 2) for v in corner] for corner in tables['Gl1SlopeEdge'].tolist()]
    h_cell, h_scale, h_ybase, h_xmin, h_zmin = [
        struct.unpack('<f', struct.pack('<I', v))[0] for v in (c_u, s_u, yb_u, xm_u, zm_u)
    ]
    blk = struct.unpack_from('<I', doa2u_dat_raw, sec_idx * 4)[0]
    if blk == 0 or blk + 12 > len(doa2u_dat_raw):
        raise ValueError("the stage's height map is cut off")
    h_rel, w1_rel, _ = struct.unpack_from('<3I', doa2u_dat_raw, blk)
    hm_off = blk + h_rel
    if w1_rel - h_rel < h_nx * h_nz * 2 or (w1_rel - h_rel) > h_nx * h_nz * 2 + 16 or hm_off + h_nx * h_nz * 2 > len(doa2u_dat_raw):
        raise ValueError("the stage's height map is cut off")

    sc_up = stage_code.upper()
    is_gl1 = (sc_up == 'GL1' and bool(arena_edges))
    is_gl2 = (sc_up == 'GL2')

    def _point_in_arena(px, pz):
        inside = False
        for x1_, z1_, x2_, z2_ in arena_edges:
            if (z1_ > pz) != (z2_ > pz):
                xi = x1_ + (pz - z1_) * (x2_ - x1_) / (z2_ - z1_)
                if px < xi:
                    inside = not inside
        return inside

    def _dist_to_arena_edge(px, pz):
        best2 = 1e30
        for x1_, z1_, x2_, z2_ in arena_edges:
            dx_ = x2_ - x1_; dz_ = z2_ - z1_
            l2 = dx_ * dx_ + dz_ * dz_
            t = 0.0 if l2 < 1e-9 else max(0.0, min(1.0, ((px - x1_) * dx_ + (pz - z1_) * dz_) / l2))
            qx = x1_ + t * dx_ - px; qz = z1_ + t * dz_ - pz
            d2 = qx * qx + qz * qz
            if d2 < best2:
                best2 = d2
        return math.sqrt(best2)

    def raw_sample(ix, iz):
        ix = max(0, min(h_nx - 1, ix))
        iz = max(0, min(h_nz - 1, iz))
        val = struct.unpack_from('<H', doa2u_dat_raw, hm_off + (h_nz * ix + iz) * 2)[0]
        return (val >> 12), ((val & 0x0FFF) / h_scale + h_ybase), val

    grid_y = [[0.0 for _ in range(nz + 1)] for _ in range(nx + 1)]
    grid_a = [[0 for _ in range(nz + 1)] for _ in range(nx + 1)]
    for ix in range(nx + 1):
        wx = x0 + ix * cell
        for iz in range(nz + 1):
            wz = z0 + iz * cell
            ux = wx - x_offset
            uz = wz - z_offset
            fx = (ux - h_xmin) / h_cell
            hx = max(0, min(h_nx - 2, int(math.floor(fx))))
            tx = max(0.0, min(1.0, fx - hx))
            fz = (uz - h_zmin) / h_cell
            hz = max(0, min(h_nz - 2, int(math.floor(fz))))
            tz = max(0.0, min(1.0, fz - hz))
            a00, h00, v00 = raw_sample(hx, hz)
            a01, h01, v01 = raw_sample(hx, hz + 1)
            a10, h10, v10 = raw_sample(hx + 1, hz)
            a11, h11, v11 = raw_sample(hx + 1, hz + 1)
            # Nearest-cell attribute for surface sound/splash classification
            na, _, _ = raw_sample(int(round(fx)), int(round(fz)))
            grid_a[ix][iz] = na
            # On GL1, keep the floor 100% solid snow INSIDE the arena outline (where walking fighters stay,
            # stopped ~0.35m inside by the 0x2121/0x1616 cliff rim edges). Immediately OUTSIDE the cliff rim (wz > 5.0):
            # - Left/center (DOA2U 0x21 snowy slope, x <= gl1_slope_max_x(wz)): drop along obj[165]'s real snowy
            #   mountainside (y=0 -> -4.55m, marked 0x2188 -> 0x0788 at bottom shelf).
            # - Right side (DOA2U 0x16 sheer cliff, x > gl1_slope_max_x(wz)): NO snow slope exists visually in
            #   stage_GL1.xpr (drops straight to y=-21m), so drop directly into the sheer chasm (-10.0m, 0x0788)
            #   while keeping a 0.15m/0.50m smooth lip just outside the rim so walking fighters never sink!
            if is_gl1 and wz > 5.0 and (not _point_in_arena(wx, wz)):
                d_out = _dist_to_arena_edge(wx, wz)
                if wz <= rim_z:
                    slope_max_x = rim_x
                elif wz <= mid_z:
                    slope_max_x = rim_x + (mid_x - rim_x) * ((wz - rim_z) / (mid_z - rim_z))
                elif wz <= low_z:
                    slope_max_x = mid_x + (low_x - mid_x) * ((wz - mid_z) / (low_z - mid_z))
                else:
                    slope_max_x = low_x - 1.50 * (wz - low_z)
                if wx <= slope_max_x:
                    # Real snowy mountainside slope (obj[165])
                    grid_a[ix][iz] = 7 if d_out >= 5.60 else 0x21
                    if d_out >= 6.90:
                        grid_y[ix][iz] = -4.55 + y_offset + bias
                    else:
                        slope_y = max(-4.55, -d_out * 0.64)
                        grid_y[ix][iz] = slope_y + y_offset + bias
                else:
                    # Sheer vertical cliff drop (DOA2U 0x16: no snow slope exists here!)
                    grid_a[ix][iz] = 0 if d_out < 0.15 else 7
                    chasm_y = max(-10.0, -d_out * 2.5) if d_out < 0.50 else -10.0
                    grid_y[ix][iz] = chasm_y + y_offset + bias
            elif is_gl1:
                grid_a[ix][iz] = 0
                y = (
                    (1.0 - tx) * (1.0 - tz) * h00
                    + (1.0 - tx) * tz * h01
                    + tx * (1.0 - tz) * h10
                    + tx * tz * h11
                )
                grid_y[ix][iz] = y + y_offset + bias
            elif is_gl2:
                # GL2's interior ice cavern floor strictly stays in [-0.102, +0.138]; outside wall cells (attr 0xF)
                # ramp up to +0.70m and vis_grid contains cave wall ledges. Clamp EVERY GL2 vertex to <= 0.14m
                # so border triangles NEVER ramp upward across walls and fighters NEVER stand up on cave walls!
                y = (
                    (1.0 - tx) * (1.0 - tz) * min(h00, 0.14)
                    + (1.0 - tx) * tz * min(h01, 0.14)
                    + tx * (1.0 - tz) * min(h10, 0.14)
                    + tx * tz * min(h11, 0.14)
                )
                grid_y[ix][iz] = min(y, 0.14) + y_offset + bias
            elif sc_up == 'SEA':
                # SEA's raised tunnel floor (z < -9) uses mat=0xF with real height 0xF400 (y=+1.0m);
                # ONLY raw 0xF000 is empty out-of-bounds.
                if all(v == 0xF000 for v in (v00, v01, v10, v11)):
                    grid_y[ix][iz] = fallback_grid[ix][iz] if fallback_grid is not None else (y_offset + bias)
                else:
                    y = (
                        (1.0 - tx) * (1.0 - tz) * h00
                        + (1.0 - tx) * tz * h01
                        + tx * (1.0 - tz) * h10
                        + tx * tz * h11
                    )
                    grid_y[ix][iz] = y + y_offset + bias
            elif all(a in (0xE, 0xF) for a in (a00, a01, a10, a11)):
                if fallback_grid is not None:
                    grid_y[ix][iz] = fallback_grid[ix][iz]
                else:
                    grid_y[ix][iz] = h00 + y_offset + bias
            else:
                y = (
                    (1.0 - tx) * (1.0 - tz) * h00
                    + (1.0 - tx) * tz * h01
                    + tx * (1.0 - tz) * h10
                    + tx * tz * h11
                )
                grid_y[ix][iz] = y + y_offset + bias
    return grid_y, grid_a


def build_doa4_coll_dat(doa2u_dat_raw, y_offset=0.0, z_offset=0.0, floor_pts=None, x_offset=0.0, stage_code='', yaw_deg=0.0, *, tables, snowman=None):
    """Convert DOA2U s*_dat.bin outline walls + sloped 3D floor into a DOA4
    collision dat with a 48-byte D2UC header at +0x04 and a 0x28 section at +0x40."""
    o0, w0, w1, w2, w3 = _find_doa2u_coll_section(doa2u_dat_raw)
    nv_o = (w2 - w1) // 12
    ne_o = (w3 - w2) // 8
    cy = math.cos(math.radians(yaw_deg))
    sy = math.sin(math.radians(yaw_deg))
    has_yaw = abs(yaw_deg) > 1e-6
    yaw_u16 = int(round(yaw_deg * 65536.0 / 360.0)) & 0xFFFF
    overts = []
    for k in range(nv_o):
        x, y, z = struct.unpack_from('<3f', doa2u_dat_raw, o0 + w1 + k * 12)
        px, py, pz = x + x_offset, y + y_offset, z + z_offset
        if has_yaw:
            px, pz = px * cy + pz * sy, -px * sy + pz * cy
        overts.append((px, py, pz))
    for axis in zip(*overts):
        if not all(map(math.isfinite, axis)) or max(axis) - min(axis) > LARGEST_SPAN:
            raise ValueError("the stage's walls are damaged")
    oedges = []
    fighter_xs, fighter_zs = [], []
    flipped_cnt = 0
    for k in range(ne_o):
        a, b, ang, typ = struct.unpack_from('<4H', doa2u_dat_raw, o0 + w2 + k * 8)
        if has_yaw:
            ang = (ang + yaw_u16) & 0xFFFF
        if a < nv_o and b < nv_o:
            va, vb = overts[a], overts[b]
            dx, dz = vb[0] - va[0], vb[2] - va[2]
            # DOA4 wall side is strictly determined by a->b with inward normal (atan2(dx, dz) + 16384) & 0xFFFF.
            # DOA2U stores the true inward normal in `ang` even when (a, b) is reversed -> swap (a, b) to match `ang`!
            if dx * dx + dz * dz > 1e-8:
                doa4_ang = (int(round(math.atan2(dx, dz) * 65536.0 / (2.0 * math.pi))) + 16384) & 0xFFFF
                diff = ((doa4_ang - ang + 32768) & 0xFFFF) - 32768
                if abs(diff) > 16384:
                    a, b = b, a
                    flipped_cnt += 1
            if typ != 0xFE:
                fighter_xs.extend((va[0], vb[0]))
                fighter_zs.extend((va[2], vb[2]))
            oedges.append((a, b, ang, typ))

    # Collect closed outer arena polygon edges (before interior prop cylinders) for exact cliff boundary classification
    arena_edges = [
        (overts[a][0], overts[a][2], overts[b][0], overts[b][2])
        for a, b, ang, typ in oedges if typ != 0xFE
    ]

    # Add solid 6-sided wall-splat collision cylinders (type 0x12) around modeled in-arena props
    # that DOA2U handles dynamically in stage scripts instead of static s*_dat.bin outline edges!
    def _add_prop_cylinder(cx, cz, radius, y_top=2.2, typ=0x12, sides=6):
        base = len(overts)
        for k in range(sides):
            th = 2.0 * math.pi * k / sides
            overts.append((cx + radius * math.cos(th), y_top, cz + radius * math.sin(th)))
        for k in range(sides):
            a = base + k
            b = base + ((k + 1) % sides)
            va, vb = overts[a], overts[b]
            dx, dz = vb[0] - va[0], vb[2] - va[2]
            # DOA4 interior obstacle edge a->b must match BC sailboat loops: (mid - center) x (vb - va) < 0
            # (i.e. mx * dz - mz * dx < 0 keeps fighters OUTSIDE the obstacle!)
            mx, mz = 0.5 * (va[0] + vb[0]) - cx, 0.5 * (va[2] + vb[2]) - cz
            if mx * dz - mz * dx > 0.0:
                a, b = b, a
                dx, dz = -dx, -dz
            ang = (int(round(math.atan2(dx, dz) * 65536.0 / (2.0 * math.pi))) + 16384) & 0xFFFF
            oedges.append((a, b, ang, typ))

    def _xform_raw_xz(rx, rz):
        px, pz = rx + x_offset, rz + z_offset
        if has_yaw:
            px, pz = px * cy + pz * sy, -px * sy + pz * cy
        return px, pz

    sc_up = stage_code.upper()
    prop_cyls = 0
    if sc_up == 'GL1':
        # Snowman obj[152] (compact 0.50m radius so hits reliably shatter it)
        px, pz = _xform_raw_xz(*snowman)
        _add_prop_cylinder(px, pz, 0.50, y_top=2.2, typ=0x12)
        prop_cyls += 1
    elif sc_up == 'GL2':
        # 5 Ice Crystals obj[122..126] in raw GL2 coordinates (compact radii so fighter impacts reliably trigger shattering)
        for (rx, rz, _), rad in zip(tables['CrystalBoxes'].tolist(), (0.68, 0.68, 0.74, 0.88, 0.76)):
            px, pz = _xform_raw_xz(rx, rz)
            _add_prop_cylinder(px, pz, rad, y_top=2.6, typ=0x12)
            prop_cyls += 1
    elif sc_up == 'BC':
        # Instanced hero palm trunks (obj[244, 245]) placed inside playable beach bounds
        fminx, fmaxx = (min(fighter_xs), max(fighter_xs)) if fighter_xs else (-54.0, 54.0)
        fminz, fmaxz = (min(fighter_zs), max(fighter_zs)) if fighter_zs else (-48.0, 27.0)
        for oid, (tx, ty, tz), rot, sc, fcut in _parse_sbc_instances(doa2u_dat_raw, tables):
            if oid in (244, 245):
                px, pz = _xform_raw_xz(tx, tz)
                if fminx + 1.0 <= px <= fmaxx - 1.0 and fminz + 1.0 <= pz <= fmaxz - 1.0:
                    _add_prop_cylinder(px, pz, 0.48, y_top=2.4, typ=0x12)
                    prop_cyls += 1

    # Bound the sloped heightfield to fighter walls (excluding the oversized 0xFE camera-only outer ring!)
    xs = fighter_xs if fighter_xs else ([v[0] for v in overts] if overts else [-25.0, 25.0])
    zs = fighter_zs if fighter_zs else ([v[2] for v in overts] if overts else [-25.0, 25.0])
    x0 = math.floor(min(xs)) - 2.0
    x1 = math.ceil(max(xs)) + 2.0
    z0 = math.floor(min(zs)) - 2.0
    z1 = math.ceil(max(zs)) + 2.0
    if sc_up == 'GL1':
        # Extend GL1's collision heightfield over the ENTIRE visual snowy cliffside slope + bottom shelf (z=6.5..21.0m)
        # so knocked/thrown fighters visibly bounce & roll down the snowy mountainside into Blue Cave (GL2)!
        z1 = max(z1, 21.0)

    if sc_up == 'BC':
        # Tight rectangular high-res heightfield fitted to BC's beach & shallow lagoon (~113m x 81m @ 0.75m cell)
        # Keeps len(grid_lists) = nx*nz*4 <= 65535 (uint16 offset limit!) while following sand dunes to <1cm!
        span_x = x1 - x0
        span_z = z1 - z0
        cell = 0.75
        while True:
            nx = max(1, int(math.ceil(span_x / cell)))
            nz = max(1, int(math.ceil(span_z / cell)))
            if nx * nz * 4 <= 65000 and (nx + 1) * (nz + 1) <= 65000:
                break
            cell += 0.0625
    else:
        # High-resolution full-arena heightfield (56x56 for GL1 cliffside, 48x48 for GL2/SEA)
        span = max(x1 - x0, z1 - z0)
        nx = 64 if span > 35.0 else (56 if sc_up == 'GL1' else (48 if sc_up in ('GL2', 'SEA') else 24))
        nz = nx
        cell = max(0.375 if sc_up in ('GL1', 'SEA') else 0.5, math.ceil((span / nx) * 16.0) / 16.0)
    vis_grid = _sample_sloped_heights(floor_pts, x0, z0, cell, nx, nz) if floor_pts else None
    grid_y, grid_a = _sample_doa2u_heightmap(doa2u_dat_raw, stage_code, x0, z0, cell, nx, nz,
                                             x_offset=x_offset, y_offset=y_offset, z_offset=z_offset,
                                             fallback_grid=vis_grid, arena_edges=arena_edges, tables=tables)

    def _tri_surface_flag(va, vb, vc):
        # Encode DOA4 StageEdgeTriangle material byte (low 7 bits of fl, read by StageEdgeWorld::vtable[+0x40]):
        #   0x0603 (mat=3) -> DOA4 native shallow water splash SFX!
        #   0x0008 (mat=8) -> DOA4 native sand / soft snow crunch SFX!
        #   0x0088 (mat=8 + bit 0x80) -> DOA4 native steep roll-down slope / stairs (sMK / sKYO)!
        #   0x000D (mat=13)-> DOA4 native cavern ice / wet rock SFX!
        if sc_up == 'BC':
            ats = (grid_a[va[0]][va[1]], grid_a[vb[0]][vb[1]], grid_a[vc[0]][vc[1]])
            # DOA2U sBC_dat.bin marks shallow turquoise water pools with attr 6 and wet tide channels with attr 8
            if sum(1 for a in ats if a in (6, 8)) >= 2:
                return 0x0603
            return 0x0008
        if sc_up == 'GL1':
            # Match DOA4 Seaside Market (sMK_dat.bin sec1 + sec0) using exact outside-rim polygon flags in grid_a:
            #   Inside upper snow arena (grid_a == 0): ALWAYS 0x0008 (never leaks 0x2188 drop-zone inside the rim!)
            #   Outside cliff rim (d_out >= 5.6m, grid_a == 7): 0x0788 -> triggers native Call 2 plunge into GL2!
            #   Outside cliff rim (0 < d_out < 5.6m, grid_a == 0x21): 0x2188 -> snowy slope bounce/roll & 0x0F drop!
            ats = (grid_a[va[0]][va[1]], grid_a[vb[0]][vb[1]], grid_a[vc[0]][vc[1]])
            if any(a == 7 for a in ats):
                return 0x0788
            if any(a == 0x21 for a in ats):
                return 0x2188
            return 0x0008
        return 0x000D

    fverts = []
    for ix in range(nx + 1):
        for iz in range(nz + 1):
            fverts.append((x0 + ix * cell, grid_y[ix][iz], z0 + iz * cell))
    ftris = []
    grid_tbl = bytearray()
    grid_lists = bytearray()
    # DOA4 cell index = ix * nz + iz
    for ix in range(nx):
        for iz in range(nz):
            v00 = ix * (nz + 1) + iz
            v10 = (ix + 1) * (nz + 1) + iz
            v11 = (ix + 1) * (nz + 1) + (iz + 1)
            v01 = ix * (nz + 1) + (iz + 1)
            fl0 = _tri_surface_flag((ix, iz), (ix, iz + 1), (ix + 1, iz + 1))
            fl1 = _tri_surface_flag((ix, iz), (ix + 1, iz + 1), (ix + 1, iz))
            t0 = len(ftris)
            ftris.append((v00, v01, v11, fl0))
            t1 = len(ftris)
            ftris.append((v00, v11, v10, fl1))
            off = len(grid_lists)
            grid_tbl.extend(struct.pack('>HH', off, 2 | 0x8000))
            grid_lists.extend(struct.pack('>HH', t0, t1))
    grid_bytes = bytes(grid_tbl) + bytes(grid_lists)

    p0 = 0x28
    b_fv = b''.join(struct.pack('>3fI', x, y, z, 0) for x, y, z in fverts)
    p1 = p0 + len(b_fv)
    b_ft = b''.join(struct.pack('>4H', a, b, c, fl) for a, b, c, fl in ftris)
    p2 = p1 + len(b_ft)
    p3 = p2 + len(grid_bytes)
    b_ov = b''.join(struct.pack('>3f', x, y, z) for x, y, z in overts)
    p4 = p3 + len(b_ov)
    # Map DOA2U wall types to DOA4's exact wall mechanics (proven from DOA4 stage_IsWallMaterialId 0x824F6488):
    # - High solid rock/snow/ice walls (0x12, 0x17, 0x1A, 0x1F) -> 0x12 (or 0x1F): triggers authentic DOA4 wall-splat!
    # - Open cliffs / low boat hulls / deep ocean ring (0x10, 0x16, 0x1C, 0x21) -> 0x10: solid movement stop, NO phantom wall-splat!
    # - Camera-only outer ring (0xFE) -> 0xFE (ignored by fighters).
    def _doa4_wall_class(typ):
        if typ == 0xFE:
            return 0xFEFE, 0x7F010100
        if typ in (0x12, 0x17, 0x1A):
            return 0x1212, 0x7F000100
        if typ == 0x1F:
            return 0x1F1F, 0x7F000100
        # Match DOA2U & DOA4's exact two-part Frozen Peaks Upper (GL1) cliff rim:
        # - Left/center DOA2U 0x21 snowy slope -> 0x2121:
        #     blocks normal walking, enables all 23 characters' 0x21 slope throws (825005F8), and rolls knocked
        #     fighters down obj[165]'s visible snowy mountainside!
        # - Right-hand DOA2U 0x16 sheer vertical cliff -> 0x1616:
        #     blocks normal walking (824FA808), allows knockbacks/launchers & cliff-plunge throws (8250A390)
        #     straight down the sheer chasm into Blue Cave, and NEVER triggers slope-ride throws in midair!
        if sc_up == 'GL1' and typ == 0x21:
            return 0x2121, 0x7F000100
        if sc_up == 'GL1' and typ == 0x16:
            return 0x1616, 0x7F000100
        return 0x1010, 0x7F000100

    b_oe = b''.join(
        struct.pack('>HHHHI', a, b, ang, *_doa4_wall_class(typ))
        for a, b, ang, typ in oedges
    )

    sec = bytearray()
    sec.extend(struct.pack('>10I', p0, p1, p2, p3, p4, 0, 0, 0, 0, 0))
    sec.extend(b_fv)
    sec.extend(b_ft)
    sec.extend(grid_bytes)
    sec.extend(b_ov)
    sec.extend(b_oe)

    # Build camera-occluder FADE footer (appended after collision section, referenced at D2UC + 0x30)
    # Each group g (1-based fade_id = g + 1) has bounding sphere (cx,cy,cz,r) + exact triangle list in DOA4 world space.
    def _xform_raw_xyz(rx, ry, rz):
        px, py, pz = rx + x_offset, ry + y_offset, rz + z_offset
        if has_yaw:
            px, pz = px * cy + pz * sy, -px * sy + pz * cy
        return (px, py, pz)

    def _box_tris(x0_, y0_, z0_, x1_, y1_, z1_):
        v = [
            (x0_, y0_, z0_), (x1_, y0_, z0_), (x1_, y0_, z1_), (x0_, y0_, z1_),
            (x0_, y1_, z0_), (x1_, y1_, z0_), (x1_, y1_, z1_), (x0_, y1_, z1_),
        ]
        faces = [
            (0,1,2),(0,2,3), (4,6,5),(4,7,6),
            (0,4,5),(0,5,1), (2,6,7),(2,7,3),
            (0,3,7),(0,7,4), (1,5,6),(1,6,2),
        ]
        tris = [(v[a], v[b], v[c]) for a, b, c in faces]
        cx_ = 0.5 * (x0_ + x1_); cy_ = 0.5 * (y0_ + y1_); cz_ = 0.5 * (z0_ + z1_)
        r_ = math.sqrt((x1_ - cx_)**2 + (y1_ - cy_)**2 + (z1_ - cz_)**2)
        return (cx_, cy_, cz_, r_, tris)

    def _raw_box_group(rx0, ry0, rz0, rx1, ry1, rz1):
        pts = [_xform_raw_xyz(rx, ry, rz)
               for rx in (rx0, rx1) for ry in (ry0, ry1) for rz in (rz0, rz1)]
        return _box_tris(
            min(p[0] for p in pts), min(p[1] for p in pts), min(p[2] for p in pts),
            max(p[0] for p in pts), max(p[1] for p in pts), max(p[2] for p in pts),
        )

    fade_groups = []
    if sc_up == 'GL2':
        # Groups 1..10: exact Team Ninja DOA2U PVX[2..11] cave wall occluder meshes from sGL2_dat.bin sec[1]
        s1_off = struct.unpack_from('<I', doa2u_dat_raw, 4)[0]
        pvx_list = []
        if s1_off and s1_off + 0x18 <= len(doa2u_dat_raw) and doa2u_dat_raw[s1_off:s1_off+4] == b'PVX\x00':
            pvx_cnt = struct.unpack_from('<I', doa2u_dat_raw, s1_off + 0x10)[0]
            for pi in range(min(pvx_cnt, 12)):
                moff = struct.unpack_from('<I', doa2u_dat_raw, s1_off + 0x14 + pi * 4)[0]
                m = s1_off + moff
                voff, toff = struct.unpack_from('<2I', doa2u_dat_raw, m + 8)
                scx, scy, scz, sr = struct.unpack_from('<4f', doa2u_dat_raw, m + 0x10)
                wcx, wcy, wcz = _xform_raw_xyz(scx, scy, scz)
                nv_m = struct.unpack_from('<I', doa2u_dat_raw, m + voff)[0]
                nt_m = struct.unpack_from('<I', doa2u_dat_raw, m + toff)[0]
                mverts = [_xform_raw_xyz(*struct.unpack_from('<3f', doa2u_dat_raw, m + voff + 4 + vi * 12)) for vi in range(nv_m)]
                mtris = []
                for ti in range(nt_m):
                    a_, b_, c_ = struct.unpack_from('<3I', doa2u_dat_raw, m + toff + 4 + ti * 12)
                    if a_ < nv_m and b_ < nv_m and c_ < nv_m:
                        mtris.append((mverts[a_], mverts[b_], mverts[c_]))
                if pi >= 2 and mtris:
                    # Strip DOA2U's 8..17m outward radial side-fins from GL2 cave wall PVX[2..11] meshes:
                    # those fins sweep across the backs of neighboring walls and cause the OPPOSITE wall to fade
                    # when the camera nears a perimeter wall. Keeping faces with max edge <= 7.8m retains 100% of
                    # the inner cave walls while removing all cross-arena fins.
                    inner_tris = [
                        (va, vb, vc) for (va, vb, vc) in mtris
                        if max(math.dist(va, vb), math.dist(vb, vc), math.dist(vc, va)) <= 7.8
                    ]
                    if inner_tris:
                        mtris = inner_tris
                        pts = [p for t in mtris for p in t]
                        wcx = 0.5 * (min(p[0] for p in pts) + max(p[0] for p in pts))
                        wcy = 0.5 * (min(p[1] for p in pts) + max(p[1] for p in pts))
                        wcz = 0.5 * (min(p[2] for p in pts) + max(p[2] for p in pts))
                        sr = max(math.dist((wcx, wcy, wcz), p) for p in pts)
                pvx_list.append((wcx, wcy, wcz, sr, mtris))
        if len(pvx_list) >= 12:
            fade_groups.extend(pvx_list[2:12])  # Groups 1..10: cave walls
        # Groups 11..15: 5 in-arena ice crystals
        for (rx, rz, htop), rad in zip(tables['CrystalBoxes'].tolist(), (0.85, 0.90, 0.90, 1.10, 0.95)):
            fade_groups.append(_raw_box_group(rx - rad, 0.0, rz - rad, rx + rad, htop, rz + rad))
        # Groups 16..17: PVX[0..1] high hanging stalactites
        if len(pvx_list) >= 12:
            fade_groups.extend(pvx_list[0:2])
        # Group 18: Upper cavern rim / overhang (fades whenever camera or fighters rise high, e.g. Izuna Drop!)
        fade_groups.append(_raw_box_group(-24.0, 5.0, -24.0, 28.0, 26.0, 42.0))
    elif sc_up == 'GL1':
        # Groups 1..10: exact Team Ninja DOA2U PVX[0..9] snow-cliff occluders from sGL1_dat.bin sec_offs[2] (0x1A8590)!
        s2_off = struct.unpack_from('<I', doa2u_dat_raw, 8)[0]
        if s2_off and s2_off + 0x18 <= len(doa2u_dat_raw) and doa2u_dat_raw[s2_off:s2_off+4] == b'PVX\x00':
            pvx_cnt = struct.unpack_from('<I', doa2u_dat_raw, s2_off + 0x10)[0]
            for pi in range(min(pvx_cnt, 10)):
                moff = struct.unpack_from('<I', doa2u_dat_raw, s2_off + 0x14 + pi * 4)[0]
                m = s2_off + moff
                voff, toff = struct.unpack_from('<2I', doa2u_dat_raw, m + 8)
                scx, scy, scz, sr = struct.unpack_from('<4f', doa2u_dat_raw, m + 0x10)
                wcx, wcy, wcz = _xform_raw_xyz(scx, scy, scz)
                nv_m = struct.unpack_from('<I', doa2u_dat_raw, m + voff)[0]
                nt_m = struct.unpack_from('<I', doa2u_dat_raw, m + toff)[0]
                mverts = [_xform_raw_xyz(*struct.unpack_from('<3f', doa2u_dat_raw, m + voff + 4 + vi * 12)) for vi in range(nv_m)]
                mtris = []
                for ti in range(nt_m):
                    a_, b_, c_ = struct.unpack_from('<3I', doa2u_dat_raw, m + toff + 4 + ti * 12)
                    if a_ < nv_m and b_ < nv_m and c_ < nv_m:
                        mtris.append((mverts[a_], mverts[b_], mverts[c_]))
                fade_groups.append((wcx, wcy, wcz, sr, mtris))
    elif sc_up == 'BC':
        # Groups 1..6: 6 hero beach palm trunks & crowns
        for _, (tx_, ty_, tz_), _ in hero_palms(tables):
            fade_groups.append(_raw_box_group(tx_ - 0.85, ty_ - 0.5, tz_ - 0.85, tx_ + 0.85, ty_ + 8.5, tz_ + 0.85))
    elif sc_up == 'SEA':
        # Groups 1..17: exact Team Ninja DOA2U PVX[0..16] occluders from sSEA_dat.bin sec_offs[1]
        # (PVX[0] left reef, PVX[1..3] tunnel walls/arch, PVX[4..16] all 13 circular perimeter pillars!)
        s1_off = struct.unpack_from('<I', doa2u_dat_raw, 4)[0]
        if s1_off and s1_off + 0x18 <= len(doa2u_dat_raw) and doa2u_dat_raw[s1_off:s1_off+4] == b'PVX\x00':
            pvx_cnt = struct.unpack_from('<I', doa2u_dat_raw, s1_off + 0x10)[0]
            for pi in range(min(pvx_cnt, 17)):
                moff = struct.unpack_from('<I', doa2u_dat_raw, s1_off + 0x14 + pi * 4)[0]
                m = s1_off + moff
                voff, toff = struct.unpack_from('<2I', doa2u_dat_raw, m + 8)
                scx, scy, scz, sr = struct.unpack_from('<4f', doa2u_dat_raw, m + 0x10)
                wcx, wcy, wcz = _xform_raw_xyz(scx, scy, scz)
                nv_m = struct.unpack_from('<I', doa2u_dat_raw, m + voff)[0]
                nt_m = struct.unpack_from('<I', doa2u_dat_raw, m + toff)[0]
                mverts = [_xform_raw_xyz(*struct.unpack_from('<3f', doa2u_dat_raw, m + voff + 4 + vi * 12)) for vi in range(nv_m)]
                mtris = []
                for ti in range(nt_m):
                    a_, b_, c_ = struct.unpack_from('<3I', doa2u_dat_raw, m + toff + 4 + ti * 12)
                    if a_ < nv_m and b_ < nv_m and c_ < nv_m:
                        mtris.append((mverts[a_], mverts[b_], mverts[c_]))
                fade_groups.append((wcx, wcy, wcz, sr, mtris))

    fade_blob = bytearray()
    fade_off = 0
    if fade_groups:
        # Align collision section to 4 bytes before appending FADE footer
        if len(sec) & 3:
            sec.extend(b'\x00' * (4 - (len(sec) & 3)))
        fade_off = 0x40 + len(sec)
        n_fg = len(fade_groups)
        hdr_len = 8 + n_fg * 24  # magic(4) + count(4) + n_fg * (4f sphere + u32 tri_off + u32 tri_cnt)
        fade_blob.extend(struct.pack('>4sI', b'FADE', n_fg))
        tri_cur = hdr_len
        tri_chunks = []
        for cx_, cy_, cz_, r_, tris in fade_groups:
            fade_blob.extend(struct.pack('>4fII', cx_, cy_, cz_, r_, tri_cur, len(tris)))
            tbytes = bytearray(len(tris) * 36)
            for ti, (v0_, v1_, v2_) in enumerate(tris):
                struct.pack_into('>9f', tbytes, ti * 36,
                                 v0_[0], v0_[1], v0_[2],
                                 v1_[0], v1_[1], v1_[2],
                                 v2_[0], v2_[1], v2_[2])
            tri_chunks.append(bytes(tbytes))
            tri_cur += len(tbytes)
        for tb in tri_chunks:
            fade_blob.extend(tb)

    hdr = bytearray(0x40)
    struct.pack_into('>I', hdr, 0x00, 0x40)
    hdr[0x04:0x08] = b'D2UC'
    struct.pack_into('>6I4f', hdr, 0x08,
                     0x40, len(fverts), len(ftris), len(oedges), nx, nz,
                     float(x0), float(z0), float(cell), 0.0)
    struct.pack_into('>I', hdr, 0x30, fade_off)
    stage_kind = 1 if sc_up in ('GL1', 'GL2') else (2 if sc_up == 'BC' else (3 if sc_up == 'SEA' else 0))
    struct.pack_into('>II', hdr, 0x34, 0, stage_kind)
    out = bytes(hdr) + bytes(sec) + bytes(fade_blob)
    return out, {'nv': len(fverts), 'nt': len(ftris), 'ne': len(oedges), 'flipped': flipped_cnt, 'nx': nx, 'nz': nz, 'cell': cell, 'fade_groups': len(fade_groups), 'size': len(out)}
