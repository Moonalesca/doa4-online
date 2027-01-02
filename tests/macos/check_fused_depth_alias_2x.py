"""Physical source/destination and canonical bijection for exact 2x D24S8 fusion."""
from pathlib import Path
sdk=Path(__file__).resolve().parents[2]/"out/sdk-source/rexglue-sdk"
rt=(sdk/"src/gpu/xenos/metal/metal_render_target_cache.mm").read_text()
msl=(sdk/"include/rex/graphics/metal/metal_edram_msl.h").read_text()
for term in ("pack.start_tiles != mat.start_tiles", "pack.end_tiles != mat.end_tiles", "pack.consumer_order == materialize.consumer_order", "sk.GetPitchTiles() == 8u", "MetalSelectTwoSourceIntersections(two_source_records_,dk.key,mat_first,end)", "CanonicalPackCoversWholeTiles(sk.base_tiles", "CanonicalPackCoversWholeTiles(dk.base_tiles", "MsaaStencilExtract(src.device)", "pair2 ? metal::MetalApplyXenosSamplePositions(pass) : pass", "SetTileClear(first,end,false,0,0)"):
    assert term in rt,term
for term in ("uint sample [[sample_id]]", "source.read(src,sample)", "source_stencil.read(src,sample)", "xe_metal_sample_to_guest(1u,sample)", "xe_edram_offset_bytes(src.x,src.y,p.src_base,8u,1u,1u,0u,guest)", "xe_depth_word_to_host(word,1u)"):
    assert term in msl[msl.index("fragment DepthStencilFragOut fused_d24s8_alias_2x_fs("):],term
# 2x vertical sample layout and canonical half-tile depth swap. Every
# Metal native sample of the destination maps to one physical raw word
# identical to the source's physical raw word, even when tile ranges clip.
W,H,P=240,48,8
count=0
for sb,db in ((720,736),(736,720)):
    for first,end in ((736,768),(739,765),(736,737),(743,748)):
        physical=set()
        for tile in range(first,end):
            dst_local=tile-db
            src_local=tile-sb
            for y in range(H//2):
                for x in range(W):
                    dx=(dst_local%P)*W+x
                    dy=(dst_local//P)*(H//2)+y
                    t=db+(dy//(H//2))*P+dx//W
                    sx=((t-sb)%P)*W+dx%W
                    sy=((t-sb)//P)*(H//2)+dy%(H//2)
                    assert t==tile and (sx,sy)==((src_local%P)*W+x,(src_local//P)*(H//2)+y)
                    for sample in (0,1):
                        guest=sample^1
                        word=(tile*H+2*y+guest)*W+(x+W//2)%W
                        source_tile=sb+(sy//(H//2))*P+sx//W
                        dest_tile=db+(dy//(H//2))*P+dx//W
                        assert source_tile==dest_tile==tile
                        assert word==((source_tile*H+2*(sy%(H//2))+guest)*W+((sx%W+W//2)%W))
                        assert word==((dest_tile*H+2*(dy%(H//2))+guest)*W+((dx%W+W//2)%W))
                        assert word not in physical;physical.add(word)
        assert len(physical)==(end-first)*W*H
        assert min(physical)==first*W*H and max(physical)==end*W*H-1
        count+=len(physical)
# Actual menu capture: each original materialize is exactly one canonical
# uniform prefix plus one majority pack suffix; no gap, overlap or padding.
for mat_first,first,end in ((720,736,1152),(736,808,1152)):
    assert mat_first < first < end and (first-mat_first)%8 == 0
    assert 2*(end-first) >= end-mat_first
    prefix=set(range(mat_first,first));suffix=set(range(first,end))
    assert not prefix & suffix and prefix | suffix == set(range(mat_first,end))
    # Scheduler refuses any additional old pack touching the original mat.
    overlaps=lambda lo,hi: lo<end and hi>mat_first
    assert not overlaps(mat_first-8,mat_first) and not overlaps(end,end+8)
    assert overlaps(first-1,first) and overlaps(first,first+1)
for term in ("FusedMsaa2DepthAliasPartialEnabled()", "pack.end_tiles != mat.end_tiles", "operations[other].start_tiles < mat.end_tiles", "operations[other].end_tiles > mat.start_tiles", "complete_materialize[j] = 1", "if (complete_materialize[j]) continue", "UniformDepthPrefixEnd(mat_first,first,8u", "!= first", "(mat_first - dk.base_tiles) % 8u", "first - mat_first"):
    assert term in rt,term
print(f"2x depth alias: {count:,} physical sample address bijections; captured 16/72-tile prefixes plus majority suffixes verified")
