"""Makes a stage of DOA4 (stage.tp and stage_dat.bin) from the player's own DOA2U files.

    build_stage("03_aquarium_sea", StageSources(datahdd, datadvd, stg, xbe))

doa2u_stage reads a stage model, moving adds the parts that move, floor makes stage_dat.bin, doa4_stage writes stage.tp, and
hd_gl, hd_bc and hd_sea put upscaled pictures in. This file names the game files and puts each stage together.
"""
import contextlib
import hashlib
import math
import os
import struct
from typing import NamedTuple

import numpy as np
from PIL import Image

from . import FAILED, GAME_FILES, LOCKED, MISSING_FILE, StageError, hd_bc, hd_gl, hd_sea, kept
from .doa2u_stage import _extract_floor_points, parse_doa2u_stage, read_small_levels
from .doa4_stage import _unswizzle_xbox1, build_doa4_stage_tp
from .floor import build_doa4_coll_dat
from .moving import (_build_dynamic_bc_cloud_refl, _build_dynamic_bc_foam_meshes, _build_dynamic_bc_gulls_mesh,
                     _build_dynamic_bc_instanced_prop, _build_dynamic_bc_palm_fronds, _build_dynamic_bc_sails,
                     _build_dynamic_bc_water_obj, _build_dynamic_debris_pack, _build_dynamic_gl1_rabbit_mesh,
                     _build_dynamic_gl2_waterfalls, _build_dynamic_quad_mesh, _build_dynamic_sea_godrays, _build_dynamic_sea_kelp,
                     _build_dynamic_sea_swimmer_pack, _build_dynamic_sea_uv_obj, _build_gl2_planar_refl_mesh,
                     _build_sky_dome, _make_alpine_flare_tex, _make_breath_vapor_tex,
                     _make_flat_normal_tex, _make_footprint_tex, _make_reflection_tex, _make_rt_target_tex,
                     _make_snowflake_tex, _make_solid_white_tex)
from .tables import Xpr, read_tables

STAGES = ("01_frozen_peaks", "02_new_zack_island_bc", "03_aquarium_sea")
LARGEST_STAGE = 44564480        # the most bytes the game can load as this slot's stage.tp
DOA2U_LOD_BIAS = -2.0           # what DOA2U draws nearly every picture of these stages with


class StageSources:
    """The player's files that the stages are made from; the only place that knows their paths. The converter asks for entries with
    doa2u and doa4, and for the number tables. Each file of DOA2U is read once and held (32 MB in all): what is kept afterwards is
    what the stages were made from, whatever has happened to the folder.

    datahdd, datadvd: DOA2U's archives; stg: DOA4's stg.afs; xbe: DOA2U's DOA2.xbe, restored to the original."""

    def __init__(self, datahdd, datadvd, stg, xbe):
        self._doa2u, self._doa4, self._xbe = (datahdd, datadvd), (stg,), xbe
        self._files, self._lists, self._tables = {}, {}, None

    @staticmethod
    @contextlib.contextmanager
    def _open(path):
        name = os.path.basename(path)
        try:
            with open(path, "rb") as f:
                yield f
        except (FileNotFoundError, NotADirectoryError) as e:
            raise StageError(MISSING_FILE, name) from e
        except PermissionError as e:
            raise StageError(LOCKED, name) from e
        except OSError as e:
            raise StageError(FAILED, "%s: %s" % (name, e.strerror)) from e

    @staticmethod
    def _part(f, path, at, size):
        f.seek(0, 2)
        if at + size > f.tell():
            raise StageError(GAME_FILES, os.path.basename(path))
        f.seek(at)
        return f.read(size)

    def _list(self, path):
        """{name: (place, size)} of an archive. The list of names stands behind the last entry, 48 bytes a name."""
        if path not in self._lists:
            with self._open(path) as f:
                mark, count = struct.unpack("<4sI", self._part(f, path, 0, 8))
                if mark != b"AFS\0":
                    raise StageError(GAME_FILES, os.path.basename(path))
                places = list(struct.iter_unpack("<II", self._part(f, path, 8, 8 * count + 8)))
                names = self._part(f, path, places[count][0], 48 * count)
            found = {}
            for i in range(count):
                found.setdefault(names[48 * i:48 * i + 32].split(b"\0")[0].decode("latin-1"), places[i])
            self._lists[path] = found
        return self._lists[path]

    def _entry(self, paths, name):
        for path in paths:
            if name in self._list(path):
                with self._open(path) as f:
                    return self._part(f, path, *self._list(path)[name])
        raise StageError(MISSING_FILE, name)

    def doa2u(self, name):
        """An entry of DOA2U's archives."""
        if name not in self._files:
            self._files[name] = self._entry(self._doa2u, name)
        return self._files[name]

    def doa4(self, name):
        """An entry of DOA4's stg.afs."""
        return self._entry(self._doa4, name)

    def xbe(self):
        """DOA2U's program."""
        if kept.XBE not in self._files:
            with self._open(self._xbe) as f:
                self._files[kept.XBE] = f.read()
        return self._files[kept.XBE]

    def tables(self):
        """tables.read_tables of these files, read once."""
        if self._tables is None:
            self._tables = read_tables(
                xbe=self.xbe(), bri_dat=self.doa4("sBRI_dat.bin"), sea_xpr=self.doa2u("stage_SEA.xpr"), sea_dat=self.doa2u("sSEA_dat.bin"),
                gl1_xpr=self.doa2u("stage_GL1.xpr"), gl1_dat=self.doa2u("sGL1_dat.bin"), gl2_xpr=self.doa2u("stage_GL2.xpr"),
                pdg_cat=self.doa2u("pdg01.cat"), pdg_xpr=self.doa2u("pdg01.xpr"))
        return self._tables


class KeptSources(StageSources):
    """The same with DOA2U's files from an earlier run. files: {name: bytes}, as kept.read gives them."""

    def __init__(self, files, stg):
        super().__init__(None, None, stg, None)
        self._files = files

    def doa2u(self, name):
        if name not in self._files:
            raise StageError(MISSING_FILE, name)
        return self._files[name]

    def xbe(self):
        return self._files[kept.XBE]


class Made(NamedTuple):
    """A stage before it is written: pictures, meshes, Frozen Peaks' two lists from DOA2U's picture numbers to `textures`,
    the game's number tables, what makes stage_dat.bin, and DOA2U's small levels of `textures` for the original set."""
    textures: list
    meshes: list
    maps: tuple
    tables: dict
    floor: object
    small_levels: dict


def _quiet(_):
    pass


def _make_dxt5_opaque(data):
    """Force every 16-byte DXT5 block's alpha channel to 255 while keeping its exact RGB color block intact."""
    if len(data) < 16 or (len(data) & 15):
        return data
    out = bytearray(data)
    opaque = b'\xff\xff\x00\x00\x00\x00\x00\x00'
    for off in range(0, len(out), 16):
        out[off:off + 8] = opaque
    return bytes(out)


def _smooth_gl2_collar_tex(collar_tex, shaft_tex, small_levels):
    """Smoothly match the top band of GL2 crystal snow collar (tex 99) to the bottom snow of the crystal shaft
    (tex 129) so the shared polygon ring has zero brightness or grain step while preserving the feathered skirt."""
    fmt99, w99, h99, data99 = collar_tex
    fmt129, w129, h129, data129 = shaft_tex
    if fmt99 != 0x0F or fmt129 != 0x0C or h99 < 64 or h129 < 64 or isinstance(data99, list) or isinstance(data129, list):
        return collar_tex, small_levels
    r99 = hd_bc.decode_doa2u_tex(fmt99, w99, h99, data99, _unswizzle_xbox1)
    r129 = hd_bc.decode_doa2u_tex(fmt129, w129, h129, data129, _unswizzle_xbox1)
    target_rgb = r129[-4:, :, :3].mean(axis=(0, 1))
    band = max(1, int(round(h99 * 0.28)))
    ys = np.arange(band, dtype=np.float32)
    w = (0.5 * (1.0 + np.cos(math.pi * ys / band)))[:, None, None]
    out = r99.copy()
    blended = r99[:band, :, :3].astype(np.float32) * (1.0 - w) + target_rgb[None, None, :] * w
    out[:band, :, :3] = np.clip(np.round(blended), 0, 255).astype(np.uint8)
    out[:max(1, h99 // 16), :, 3] = 255
    new_tex = (fmt99, w99, h99, hd_bc.encode_dxt5_blocks(out))
    if not small_levels:
        return new_tex, small_levels
    img_rgb = Image.fromarray(hd_bc._inpaint_alpha_rgb(out), 'RGB')
    img_a = Image.fromarray(out[:, :, 3], 'L')
    new_small = []
    for lvl in range(1, len(small_levels) + 1):
        mw, mh = max(1, w99 >> lvl), max(1, h99 >> lvl)
        r_rgb = np.array(img_rgb.resize((mw, mh), Image.Resampling.LANCZOS), dtype=np.uint8)
        r_a = np.array(img_a.resize((mw, mh), Image.Resampling.LANCZOS), dtype=np.uint8)
        new_small.append(hd_bc.encode_dxt5_blocks(np.dstack([r_rgb, r_a])))
    return new_tex, new_small


def _one_model(sources, code, sky, least_pictures, upscaled, tables, log):
    """(model file, its dat file, pictures, their small levels, meshes) of a stage that is one model, with a smooth outer sky dome
    behind DOA2U's."""
    raw2u, doa2u_dat = sources.doa2u(f'stage_{code}.xpr'), sources.doa2u(f's{code}_dat.bin')
    textures, merged_meshes = parse_doa2u_stage(raw2u, stage_code=code, doa2u_dat_raw=doa2u_dat, tables=tables, log=log,
                                                own_bias=not upscaled)
    if len(textures) < least_pictures:
        raise ValueError(f"only {len(textures)} pictures")
    white_idx = len(textures)
    textures.append(_make_solid_white_tex())
    # Smooth outer backdrop dome (r=750m) behind DOA2U's real textured sky/clouds so no black gaps can appear
    merged_meshes.insert(0, _build_sky_dome(white_idx, sky_mode=sky, radius=750.0))
    return raw2u, doa2u_dat, textures, {} if upscaled else read_small_levels(raw2u, f'stage_{code}.xpr', log), merged_meshes


def _one_floor(raw2u, doa2u_dat, code, tables, log):
    data, stats = build_doa4_coll_dat(doa2u_dat, floor_pts=_extract_floor_points(raw2u), stage_code=code, tables=tables)
    log(f"  floor: {stats}")
    return data


def _snowman(raw):
    """x and z of the middle of Frozen Peaks' snowman (part 152)"""
    points = Xpr(raw).points(152)
    return [round(v, 2) for v in ((points.min(0) + points.max(0)) / 2).tolist()[::2]]


# ---- the three stages ----
# `upscaled`: for upscaled pictures; otherwise the stage takes DOA2U's small levels and LOD bias over

def _frozen_peaks(sources, upscaled, log):
    """Both levels in one stage: the pictures of both without doubles, every material with its level (tier), and what moves."""
    tables = sources.tables()
    raw1 = sources.doa2u('stage_GL1.xpr')
    dat1 = sources.doa2u('sGL1_dat.bin')
    raw2 = sources.doa2u('stage_GL2.xpr')
    dat2 = sources.doa2u('sGL2_dat.bin')

    tex1, meshes1 = parse_doa2u_stage(raw1, stage_code='GL1', doa2u_dat_raw=dat1, tables=tables, log=log, own_bias=not upscaled)
    tex2, meshes2 = parse_doa2u_stage(raw2, stage_code='GL2', doa2u_dat_raw=dat2, tables=tables, log=log, own_bias=not upscaled)

    # Deduplicate textures across GL1 + GL2 + white backdrop so total stays compact
    dedup_tex = []
    tex_key_map = {}
    def add_tex(t):
        d3d8_fmt, tw, th, data = t
        k = (d3d8_fmt, tw, th, hashlib.md5(data).digest())
        idx = tex_key_map.get(k)
        if idx is None:
            idx = len(dedup_tex)
            tex_key_map[k] = idx
            dedup_tex.append(t)
        return idx

    map1 = [add_tex(t) for t in tex1]
    map2 = [add_tex(t) for t in tex2]
    small = {}
    for raw, file, numbers in () if upscaled else ((raw1, 'stage_GL1.xpr', map1), (raw2, 'stage_GL2.xpr', map2)):
        for idx, levels in read_small_levels(raw, file, log).items():
            small.setdefault(numbers[idx], levels)
    if len(map2) > 129:
        c_idx, s_idx = map2[99], map2[129]
        dedup_tex[c_idx], new_small = _smooth_gl2_collar_tex(dedup_tex[c_idx], dedup_tex[s_idx], small.get(c_idx))
        if new_small is not None and c_idx in small:
            small[c_idx] = new_small
    white_idx = add_tex(_make_solid_white_tex())
    snow_tex_idx = add_tex(_make_snowflake_tex())
    breath_tex_idx = add_tex(_make_breath_vapor_tex())
    foot_tex_idx = add_tex(_make_footprint_tex())
    refl_tex_idx = add_tex(_make_reflection_tex())
    alpine_flare_tex_idx = add_tex(_make_alpine_flare_tex())
    gl2_refl_rt_idx = len(dedup_tex)
    dedup_tex.append(_make_rt_target_tex(256, 256))
    flat_norm_idx = len(dedup_tex)
    dedup_tex.append(_make_flat_normal_tex())

    combined_meshes = []
    # Tier 1 (GL1 Upper): Blizzard sky backdrop (0xD2F80030) + Clear Alpine sky backdrop (0xD2F80031) + GL1 meshes
    combined_meshes.append(_build_sky_dome(white_idx, sky_mode='winter', radius=745.0, tier=1, custom_tag=0xD2F80030))
    combined_meshes.append(_build_sky_dome(white_idx, sky_mode='alpine_clear', radius=745.0, tier=1, custom_tag=0xD2F80031))
    for vb, nv, idxs, mat in meshes1:
        m = dict(mat)
        m['tex0'] = map1[m['tex0']]
        m['tier'] = 1
        combined_meshes.append((vb, nv, idxs, m))
    # Tier 2 (GL2 Lower): cavern sky backdrop (r=520m, well inside DOA4 far clip even looking straight up!) + GL2 meshes
    combined_meshes.append(_build_sky_dome(white_idx, sky_mode='cavern', radius=520.0, tier=2))
    for vb, nv, idxs, mat in meshes2:
        m = dict(mat)
        m['tex0'] = map2[m['tex0']]
        m['tier'] = 2
        combined_meshes.append((vb, nv, idxs, m))
    # GL2 Blue Cave real-time planar mirror reflection overlay (0xD2F80041) + hidden flat-normal anchor (0xD2F80042)
    dummy_anchor_vb = struct.pack('>3fI2e', 0.0, -500.0, 0.0, 0x00000000, 0.0, 0.0) * 3
    combined_meshes.append((dummy_anchor_vb, 3, [0, 0, 0], {
        'tex0': flat_norm_idx, 'alpha_mode': 0, 'shader': 0x04, 'cull': 0, 'zwrite': False,
        'custom_tag': 0xD2F80042,
    }))
    combined_meshes.append(_build_gl2_planar_refl_mesh(raw2, gl2_refl_rt_idx, custom_tag=0xD2F80041))
    # Dynamic VBUFs for Frozen Peaks:
    # 1. Shared 3D falling snowflakes (1400 quads for DOA2U-density driving blizzard, 0xD2F90001)
    combined_meshes.append(_build_dynamic_quad_mesh(snow_tex_idx, 1400, alpha_mode=2, custom_tag=0xD2F90001))
    # 2. GL1 destructible snowman debris: ALL 65 DOA2U snow chunks (obj[87..151], 0xD2F90010, alpha_base=0x80) + winter hat (obj[86], 0xD2F90015)
    combined_meshes.append(_build_dynamic_debris_pack(raw1, list(range(87, 152)), 142, map1[142], 0xD2F90010, n_banks=1, alpha_base=0x80))
    combined_meshes.append(_build_dynamic_debris_pack(raw1, [86], 141, map1[141], 0xD2F90015, n_banks=1, alpha_base=0xF0))
    # 3. GL1 live snow footprints & knockdown craters (96 quads, 0xD2F90013)
    combined_meshes.append(_build_dynamic_quad_mesh(foot_tex_idx, 96, alpha_mode=2, custom_tag=0xD2F90013))
    # 4. GL2 destructible ice-crystal shards (11 real DOA2U shards obj[82..92] x 2 concurrent bursts, 0xD2F90011)
    combined_meshes.append(_build_dynamic_debris_pack(raw2, list(range(82, 93)), 129, map2[129], 0xD2F90011, n_banks=2, alpha_base=0xD0, color_rgb=(0.94, 0.98, 1.00), scale=0.68, ambient=0.86))
    # 5. GL2 animated scrolling waterfall / icicle light-shafts (obj[177..183], tex 146, 0xD2F90012)
    combined_meshes.append(_build_dynamic_gl2_waterfalls(raw2, map2, custom_tag=0xD2F90012))
    # 6. GL2 live mirrored fighter ice-floor reflections (8 quads, 0xD2F90014)
    combined_meshes.append(_build_dynamic_quad_mesh(refl_tex_idx, 8, alpha_mode=2, custom_tag=0xD2F90014))
    # 7. Shared GL1 + GL2 fighter cold-breath translucent white vapor puffs (64 quads, 0xD2F90018)
    combined_meshes.append(_build_dynamic_quad_mesh(breath_tex_idx, 64, alpha_mode=2, custom_tag=0xD2F90018))
    # 8. Authentic DOA2U White-Furred Snow Rabbit (pdg01.xpr + pdg01.cat, 512x512 atlas, 0xD2F9001A) on GL1 Upper!
    rabbit_tex_idx = len(dedup_tex)
    rabbit_tex, rabbit_mesh = _build_dynamic_gl1_rabbit_mesh(sources.doa2u('pdg01.xpr'), sources.doa2u('pdg01.cat'), rabbit_tex_idx,
                                                             custom_tag=0xD2F9001A, tables=tables, log=log)
    dedup_tex.append(rabbit_tex)
    combined_meshes.append(rabbit_mesh)
    # 9. GL1/GL2 Clear Alpine Sun Glare & Lens Flare (DOA2U 0x6FED88 / 0x7007D8, 12 quads, additive, 0xD2F90036!)
    combined_meshes.append(_build_dynamic_quad_mesh(alpine_flare_tex_idx, 12, alpha_mode=3, custom_tag=0xD2F90036))
    # 10. GL2 300 Plane-Bouncing Diamond-Dust Ice Motes (DOA2U 0x1AAE80/0x1AD0F0) + GL1 50-slot Snowman Powder Burst (0xD2F90037!)
    combined_meshes.append(_build_dynamic_quad_mesh(snow_tex_idx, 300, alpha_mode=3, custom_tag=0xD2F90037))
    # 11. GL2 160-Quad Colored Ice-Crystal Shatter Sparkle & Shard-Bounce Trail Pool (DOA2U 0x7009A0/0x1AD0F0, 0xD2F90038!)
    combined_meshes.append(_build_dynamic_quad_mesh(snow_tex_idx, 160, alpha_mode=3, custom_tag=0xD2F90038))

    def floor():
        # Build dual-tier D2UC stage_dat.bin (GL1 block + 16-byte align + GL2 nested D2UC block)
        fpts1 = _extract_floor_points(raw1)
        d1, cs1 = build_doa4_coll_dat(dat1, floor_pts=fpts1, stage_code='GL1', tables=tables, snowman=_snowman(raw1))
        fpts2 = _extract_floor_points(raw2)
        d2, cs2 = build_doa4_coll_dat(dat2, floor_pts=fpts2, stage_code='GL2', tables=tables)

        d1_aligned = bytearray(d1)
        if len(d1_aligned) & 15:
            d1_aligned.extend(b'\x00' * (16 - (len(d1_aligned) & 15)))
        tier1_off = len(d1_aligned)
        struct.pack_into('>II', d1_aligned, 0x34, tier1_off, 1)  # tier1_off, stage_kind=1 (Frozen Peaks Dual)
        log(f"  floor: {cs1}, lower level at {tier1_off}: {cs2}")
        return bytes(d1_aligned) + d2

    return Made(dedup_tex, combined_meshes, (map1, map2), tables, floor, small)


def _new_zack_island(sources, upscaled, log):
    """The upscaled set has rounder coconuts and ducks too."""
    tables = sources.tables()
    raw2u, doa2u_dat, textures, small, merged_meshes = _one_model(sources, 'BC', 'tropical', 156, upscaled, tables, log)
    refl_tex_idx = len(textures)
    textures.append(_make_reflection_tex())
    sandprint_tex_idx = len(textures)
    textures.append(_make_footprint_tex())
    # 1. Dynamic 3-pose morph-target seagulls (20 gulls x 122 verts from obj[165/176/184], tex 21, 0xD2F90005 — exact DOA2U 0x1678D0 flock count!)
    merged_meshes.append(_build_dynamic_bc_gulls_mesh(raw2u, n_gulls=20, custom_tag=0xD2F90005))
    # 2. Real-time tropical wind-swaying hero palm fronds (obj[236..243], tex 29/30, 0xD2F9000A/B)
    merged_meshes.extend(_build_dynamic_bc_palm_fronds(raw2u, tables=tables))
    # 3. 12 kickable rolling/bouncing beach coconuts (11 canopy-held on hero palms + 1 beach, obj[216], tex 156, 0xD2F90009)
    merged_meshes.append(_build_dynamic_bc_instanced_prop(raw2u, 216, 156, 12, 0xD2F90009, scale=1.00, ambient_boost=0.58, subdivide=upscaled))
    # 4. 4 kickable & shoreline-bobbing Zack Island yellow rubber ducks (obj[0]: body/head tex 126 + eyes tex 127 + beak tex 128)
    duck_body_mesh = _build_dynamic_bc_instanced_prop(raw2u, 0, 126, 4, 0xD2F9000D, scale=1.12, ambient_boost=0.68, subdivide=upscaled)
    merged_meshes.append(duck_body_mesh)
    merged_meshes.append(_build_dynamic_bc_instanced_prop(raw2u, 0, 127, 4, 0xD2F9000E, scale=1.12, ambient_boost=0.68, subdivide=False, color_match_mesh=duck_body_mesh))
    merged_meshes.append(_build_dynamic_bc_instanced_prop(raw2u, 0, 128, 4, 0xD2F9000F, scale=1.12, ambient_boost=0.68, subdivide=upscaled))
    # 5. Dynamic scrolling + 3D multi-axis wave ocean shimmer layers (obj[279] tex 35 & obj[280] tex 6, 0xD2F90003/4)
    merged_meshes.append(_build_dynamic_bc_water_obj(raw2u, 279, extra_y=0.012, custom_tag=0xD2F90003,
                                                     alpha_mode=3, vcolor_mult=1.35, own_bias=not upscaled, log=log))
    merged_meshes.append(_build_dynamic_bc_water_obj(raw2u, 280, extra_y=0.026, custom_tag=0xD2F90004,
                                                     alpha_mode=3, vcolor_mult=1.35, own_bias=not upscaled, log=log))
    # 6. Drifting ocean sky/cloud reflection layer (tex 15 from obj[77,79,81], 0xD2F90016)
    merged_meshes.append(_build_dynamic_bc_cloud_refl(15, custom_tag=0xD2F90016))
    # 7. Dynamic lapping shoreline surf foam rings (obj[285,289,...,325] tex 7/8/9, 0xD2F90006/7/8)
    merged_meshes.extend(_build_dynamic_bc_foam_meshes(raw2u))
    # 8. High-density 640-quad sparkling lagoon sun-glints VBUF (BC tex 101, additive, 0xD2F90002 — DOA2U 0x169B20!)
    merged_meshes.append(_build_dynamic_quad_mesh(101, 640, alpha_mode=3, custom_tag=0xD2F90002))
    # 9. Dual water splash pools: Pool A droplets/spray (192 quads, tex 33, 0xD2F9000C) + Pool B expanding ripple rings (96 quads, tex 104, 0xD2F90034)!
    merged_meshes.append(_build_dynamic_quad_mesh(33, 192, alpha_mode=2, custom_tag=0xD2F9000C))
    merged_meshes.append(_build_dynamic_quad_mesh(104, 96, alpha_mode=3, custom_tag=0xD2F90034))
    # 10. Live mirrored fighter shallow-water reflections (8 quads, 0xD2F90014)
    merged_meshes.append(_build_dynamic_quad_mesh(refl_tex_idx, 8, alpha_mode=2, custom_tag=0xD2F90014))
    # 11. Real-time beach sand footprint & knockdown crater decals (96 quads, 0xD2F90031 — pairs with deformable obj[266]!)
    merged_meshes.append(_build_dynamic_quad_mesh(sandprint_tex_idx, 96, alpha_mode=2, custom_tag=0xD2F90031))
    # 12. Dynamic view-dependent sun glare + 14-element tropical lens flare chain (DOA2U 0x169F30/0x16A250/0x6ED720!)
    #     tex 26 is DOA2U's full centered 256x256 radial lens-flare glow (tex 22..25 are 1-quadrant corner textures)
    merged_meshes.append(_build_dynamic_quad_mesh(36, 4, alpha_mode=3, custom_tag=0xD2F90032))
    merged_meshes.append(_build_dynamic_quad_mesh(26, 14, alpha_mode=3, custom_tag=0xD2F90035))
    # 13. Real-time wind-billowing catamaran sails (obj[265] at rec[138..139], DOA2U 0x167EC0 / 0x6EDD10, 0xD2F90033!)
    merged_meshes.append(_build_dynamic_bc_sails(raw2u, doa2u_dat, custom_tag=0xD2F90033))
    return Made(textures, merged_meshes, (), tables, lambda: _one_floor(raw2u, doa2u_dat, 'BC', tables, log), small)


def _aquarium(sources, upscaled, log):
    tables = sources.tables()
    raw2u, doa2u_dat, textures, small, merged_meshes = _one_model(sources, 'SEA', 'aquarium', 154, upscaled, tables, log)
    # 1:1 DOA2U Aquarium (stage_SEA) parity:
    # - 63 hidden texture-anchor materials so C++ captures exact D3DBaseTexture* pointers for
    #   DOA2U's 32-frame caustic flipbook (0x77ECC0) & 31-frame water-surface flipbook (0x77ED00)!
    caustic_seq1 = tables['CausticSeq1'].tolist()
    caustic_seq2 = tables['CausticSeq2'].tolist()
    # Overhead ocean ceiling flipbook (CausticSeq2, obj[3, 13]) blends via vertex alpha only in DOA2U;
    # frame 8 (tex 75) is DXT5 with a non-opacity ripple mask in alpha, which otherwise flashes the top half
    # of the screen transparent every cycle. Force all DXT5 frames in CausticSeq2 to opaque alpha=255.
    for tid in caustic_seq2:
        if 0 <= tid < len(textures) and textures[tid][0] == 0x0F and not isinstance(textures[tid][3], list):
            fmt, w, h, data = textures[tid]
            if w >= 64 and h >= 64:
                textures[tid] = (fmt, w, h, _make_dxt5_opaque(data))
                if tid in small:
                    small[tid] = [_make_dxt5_opaque(lv) for lv in small[tid]]
    dummy_vb = struct.pack('>3fI2e', 0.0, -500.0, 0.0, 0x00000000, 0.0, 0.0) * 3
    for ci_f, tid in enumerate(caustic_seq1):
        merged_meshes.append((dummy_vb, 3, [0, 0, 0], {
            'tex0': tid, 'alpha_mode': 3, 'shader': 0x04, 'cull': 0, 'zwrite': False,
            'custom_tag': 0xD2F90040 + ci_f,
        }))
    for ci_f, tid in enumerate(caustic_seq2):
        merged_meshes.append((dummy_vb, 3, [0, 0, 0], {
            'tex0': tid, 'alpha_mode': 2, 'shader': 0x04, 'cull': 0, 'zwrite': False,
            'custom_tag': 0xD2F90060 + ci_f,
        }))
    # 1. ALL 18 authentic DOA2U fish species (557 fish across all 38 DOA2.xbe 0x780378 spline schools!)
    #    Tags 0xD2F90080..0xD2F90091 match the FishSpeciesObjIds table of motion.bin!
    for sp_idx, (sp_oid, sp_cnt, is_bb) in enumerate(tables['SeaFishKinds'].tolist()):
        merged_meshes.append(_build_dynamic_sea_swimmer_pack(
            raw2u, sp_oid, sp_cnt, 0xD2F90080 + sp_idx, scale=1.0,
            alpha_mode=2, zwrite=(not is_bb), vcolor_boost=(1.15 if not is_bb else 1.25),
        ))
    # 2. 8 UV-scrolling volumetric underwater god-ray curtains (obj[4..11], tex 33, additive)
    merged_meshes.append(_build_dynamic_sea_godrays(raw2u, custom_tag=0xD2F90024))
    # 3. Rippling overhead ocean water surface (obj[12], tex 34, additive)
    merged_meshes.append(_build_dynamic_sea_uv_obj(raw2u, 12, extra_y=0.0, custom_tag=0xD2F90025, alpha_mode=3, vcolor_mult=0.95,
                                                   own_bias=not upscaled, log=log))
    # 4. 32-frame animated seafloor caustics (obj[15], tex 35 -> 30 Hz flipbook 0x77ECC0, lifted +0.012m)
    merged_meshes.append(_build_dynamic_sea_uv_obj(raw2u, 15, extra_y=0.012, custom_tag=0xD2F90026, alpha_mode=3, vcolor_mult=0.95,
                                                   own_bias=not upscaled, log=log))
    # 5. 4 interactive hanging steel chains (obj[16] x 7 links x 4 chains = 28 links, exact DOA2U 0x7804E0)
    merged_meshes.append(_build_dynamic_sea_swimmer_pack(raw2u, 16, 28, 0xD2F90027, scale=1.0, alpha_mode=0, vcolor_boost=1.10))
    # 6. ALL 4 Big Swimmers (5-pose APV morphs + sightline fade) + 4 Additive Projected Caustic Dorsal Overlays (32-frame 30Hz!):
    #    Match DOA2U FUN_00226800 cool underwater lighting + seamless edge-faded dorsal caustics!
    #    White Dolphin: obj[34] (tex 98, 0xD2F90028) + obj[113] caustic (0xD2F9003C)
    #    Grey Dolphin1: obj[36] (tex 99, 0xD2F90029) + obj[115] caustic (0xD2F9003D)
    #    Grey Dolphin2: obj[38] (tex 99, 0xD2F9003A) + obj[117] caustic (0xD2F9003E)
    #    Great White:   obj[47] (tex 106, 0xD2F9002A) + obj[119] caustic (0xD2F9003F)
    merged_meshes.append(_build_dynamic_sea_swimmer_pack(raw2u, 34, 1, 0xD2F90028, scale=1.0, alpha_mode=2, zwrite=True, vcolor_boost=0.88, tint_rgb=(0.86, 0.91, 0.97)))
    merged_meshes.append(_build_dynamic_sea_swimmer_pack(raw2u, 36, 1, 0xD2F90029, scale=1.0, alpha_mode=2, zwrite=True, vcolor_boost=0.92, tint_rgb=(0.88, 0.92, 0.98)))
    merged_meshes.append(_build_dynamic_sea_swimmer_pack(raw2u, 38, 1, 0xD2F9003A, scale=1.0, alpha_mode=2, zwrite=True, vcolor_boost=0.92, tint_rgb=(0.88, 0.92, 0.98)))
    merged_meshes.append(_build_dynamic_sea_swimmer_pack(raw2u, 47, 1, 0xD2F9002A, scale=1.0, alpha_mode=2, zwrite=True, vcolor_boost=0.96, tint_rgb=(0.90, 0.94, 0.98)))
    merged_meshes.append(_build_dynamic_sea_swimmer_pack(raw2u, 113, 1, 0xD2F9003C, scale=1.0, alpha_mode=3, zwrite=False, vcolor_boost=0.92, tex_override=35, fade_boundary=True))
    merged_meshes.append(_build_dynamic_sea_swimmer_pack(raw2u, 115, 1, 0xD2F9003D, scale=1.0, alpha_mode=3, zwrite=False, vcolor_boost=0.92, tex_override=35, fade_boundary=True))
    merged_meshes.append(_build_dynamic_sea_swimmer_pack(raw2u, 117, 1, 0xD2F9003E, scale=1.0, alpha_mode=3, zwrite=False, vcolor_boost=0.92, tex_override=35, fade_boundary=True))
    merged_meshes.append(_build_dynamic_sea_swimmer_pack(raw2u, 119, 1, 0xD2F9003F, scale=1.0, alpha_mode=3, zwrite=False, vcolor_boost=0.92, tex_override=35, fade_boundary=True))
    # 7. 10 pulsing additive jellyfish (obj[40] inner core tex 46 + outer bell tex 47 + trailing tentacles tex 48 at exact DOA2U 0x780440 positions)
    #    Keep tentacles (tex 48, inherently dimmer rgb_max=131 / a_max=181) unlit at full 0xFF alpha matching DOA2U 0x224CA0 (1.0f),
    #    so outward/downward cylinder normals and the 0xD8 cap don't dim distant jellyfish tentacles into the dark water.
    merged_meshes.append(_build_dynamic_sea_swimmer_pack(raw2u, 40, 10, 0xD2F9002B, scale=1.35, alpha_mode=3, sub_tex_filter=46, vcolor_boost=1.18))
    merged_meshes.append(_build_dynamic_sea_swimmer_pack(raw2u, 40, 10, 0xD2F9002F, scale=1.35, alpha_mode=3, sub_tex_filter=47, vcolor_boost=1.15))
    merged_meshes.append(_build_dynamic_sea_swimmer_pack(raw2u, 40, 10, 0xD2F90092, scale=1.35, alpha_mode=3, sub_tex_filter=48, vcolor_boost=1.0, unlit=True, alpha_byte=0xFF))
    # 8. 5 swaying underwater kelp/coral clusters (obj[88] at exact DOA2U 0x77EDF0 positions)
    merged_meshes.append(_build_dynamic_sea_kelp(raw2u, custom_tag=0xD2F9002C, tables=tables))
    # 9. Special swimmer (obj[50], tex 107, 424 verts — 16-state AI + 11-pose APV morph targets!)
    merged_meshes.append(_build_dynamic_sea_swimmer_pack(raw2u, 50, 1, 0xD2F9002D, scale=1.0, alpha_mode=2, zwrite=True, vcolor_boost=1.14))
    # 10. Rising underwater air bubbles (96 quads, stage_SEA tex 32 bubble sprite, additive)
    merged_meshes.append(_build_dynamic_quad_mesh(32, 96, alpha_mode=3, custom_tag=0xD2F9002E))
    # 11. Interactive chain/arch hit spark & bubble burst particles (48 quads, tex 32, additive, DOA2U 0x371/0x372!)
    merged_meshes.append(_build_dynamic_quad_mesh(32, 48, alpha_mode=3, custom_tag=0xD2F90039))
    return Made(textures, merged_meshes, (), tables, lambda: _one_floor(raw2u, doa2u_dat, 'SEA', tables, log), small)


def _far_as_in_doa2u(made):
    """What DOA2U draws of a picture that is far away: its own small levels, chosen with its LOD bias. (A picture drawn on so many
    points of the screen then has the same level as in DOA2U: both games' GPUs add the bias to the level the size asks for.)"""
    for idx, levels in made.small_levels.items():
        fmt, w, h, first = made.textures[idx]
        levels = [first, *levels]
        if fmt in (0x06, 0x07):
            levels = [_unswizzle_xbox1(data, max(1, w >> k), max(1, h >> k)) for k, data in enumerate(levels)]
        made.textures[idx] = (fmt, w, h, levels)
    for _, _, _, mat in made.meshes:
        mat.setdefault('lod_bias', DOA2U_LOD_BIAS)


# ---- what the rest of the importer calls ----

_ASSEMBLE = dict(zip(STAGES, (_frozen_peaks, _new_zack_island, _aquarium)))
_UPSCALED = dict(zip(STAGES, (hd_gl, hd_bc, hd_sea)))


@contextlib.contextmanager
def _named_errors(name, log):
    """What a damaged file does to the code that reads it comes out as one named error. `log` gets what it was, since a fault of
    our own would look the same."""
    if name not in STAGES:
        raise ValueError("no stage %r" % (name,))
    try:
        yield
    except (struct.error, LookupError, ValueError, TypeError, ArithmeticError) as e:
        log(f"  {name}: {type(e).__name__}: {e}")
        raise StageError(GAME_FILES, name) from e


def pictures_to_upscale(name, sources, log=None):
    """{name: picture} for the upscaler, which must make each four times as wide and high. `tex_NNN_rgb` is the colour of
    picture NNN and `tex_NNN_a` its alpha, where it has one; a picture that repeats has a rim of itself around it."""
    log = log or _quiet
    with _named_errors(name, log):
        return _UPSCALED[name].plan(_ASSEMBLE[name](sources, True, log)).sent


def build_stage(name, sources, pictures=None, log=None):
    """(stage.tp, stage_dat.bin) of one of STAGES. Without `pictures` it has DOA2U's own; `pictures` are the finished ones of
    pictures_to_upscale, by the same names, and one that is missing stays as DOA2U has it. `log` gets lines of text."""
    log = log or _quiet
    with _named_errors(name, log):
        made = _ASSEMBLE[name](sources, pictures is not None, log)
        if pictures is None:
            _far_as_in_doa2u(made)
        else:
            _UPSCALED[name].remaster(made, pictures, log)
        stage, stats = build_doa4_stage_tp(sources.doa4('stage_AQU.tp'), made.textures, made.meshes)
        log(f"  {name}: {stats}")
        if len(stage) > LARGEST_STAGE:
            raise StageError(FAILED, "stage.tp of %s has %d bytes, the game takes %d at most" % (name, len(stage), LARGEST_STAGE))
        return stage, made.floor()
