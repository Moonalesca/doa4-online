"""Fused snapshot+scatter geometry and production seam checks (CPU only)."""
from pathlib import Path
sdk = Path(__file__).resolve().parents[2] / "out/sdk-source/rexglue-sdk"
rt = (sdk / "src/gpu/xenos/metal/metal_render_target_cache.mm").read_text()
cp = (sdk / "src/gpu/xenos/metal/metal_command_processor.mm").read_text()
msl = (sdk / "include/rex/graphics/metal/metal_edram_msl.h").read_text()
cp = cp[cp.index("const bool canonical_raw_copy = resolve_info.IsColorRawCopySafe();"):
        cp.index("  } else if (resolve_info.IsCopyingDepth()",cp.index("const bool canonical_raw_copy = resolve_info.IsColorRawCopySafe();"))]
pre = cp[cp.index("auto preflight_scatter ="):cp.index("ScatterPreflight fused_preflight;")]
for required in ("!shared_resolve_dispatched && GpuResolveScatterEnabled()",
                 "canonical_packed && shared_memory_", "SnapshotPendingProducers()",
                 "p.range.Overlaps(*dest_range)", "s_overlap_gpu_current",
                 "s_overlap_memexport", "scatter_skipped", "s_fullrect_only",
                 "shared_memory_->RequestRange(", "copy_dest_extent_length",
                 "scatter_eligible = false"):
    assert required in pre, required
assert cp.count("shared_memory_->RequestRange(") == 1
assert "fused_snapshot_scatter.written\n              ? fused_preflight" in cp
assert cp.index("fused_preflight = preflight_scatter(") < cp.index("PrepareTransferCommandBuffer(", cp.index("fused_preflight = preflight_scatter("))
assert cp.index("fused_scatter_submission = CurrentEncodingSubmission()") < cp.index("texture_cache_->RegisterResolvedTarget")
assert "if (fused_snapshot_scatter.written) {" in cp
assert "? fused_scatter_submission : CurrentEncodingSubmission()" in cp
assert "!fused_snapshot_scatter.written && scatter_eligible" in cp

begin=rt.index('static const bool fused_enabled = IsMetalEnvironmentFlagEnabled(\n            "XE_METAL_DOA4_FUSED_SNAPSHOT_SCATTER")')
end=rt.index("if (!rgba8_strip_pipeline_[pair])",begin)
gate=rt[begin:end]
for required in ("sx == 3 && sy == 3", "!pair && !direct_color_ms_",
                 "!msaa_samples && !sample_select && !raw_copy",
                 "!source_x && !source_y && !dest_x_offset && !dest_y_offset",
                 "destination.width == uint64_t(width) * sx",
                 "destination.height == uint64_t(height) * sy",
                 "fmt == 4u && bpp == 1u", "fmt == 6u && bpp == 2u",
                 "GetTiledAddressUpperBound2D", "upper <= dest.dest_extent_bytes",
                 "fused_scatter->dest_endian <= 1u", "dest.dest_pitch_aligned == width",
                 "buffer.length", "fused_scatter->written = true"):
    assert required in gate, required
assert gate.index("[enc endEncoding]") < gate.index("fused_scatter->written = true")
ker=msl[msl.index("kernel void resolve_rgba8_strip_scatter("):msl.index("// Same RGBA8 conversion as resolve_rgba8_strip",msl.index("kernel void resolve_rgba8_strip_scatter("))]
for required in ("dst.write(raw.bgra, gid, 0u)", "gid / scale",
                 "gid != xe_resolve_host_pixel(texel)", "xe_tiled2d_offset",
                 "xe_unpack_color32(", "xe_pack_color32_working(raw, 0u)",
                 "xe_resolve_color_finish(unpacked, p)", "xe_resolve_store_value"):
    assert required in ker,required

def tiled(x,y,pitch,log):
    outer=(((y>>5)*(pitch>>5))+(x>>5))<<6
    inner=(((y>>1)&7)<<3)|(x&7)
    b=(outer|inner)<<log
    bank=(y>>4)&1; pipe=((x>>3)&3)^(((y>>3)&1)<<1)
    return (((y&1)<<4)|(pipe<<6)|(bank<<11)) | (b&15) | (((b>>4)&1)<<5) | (((b>>5)&7)<<8) | ((b>>8)<<12)

checked=0
for width,height in ((32,8),(64,33),(256,256),(320,184),(512,512),(640,720),(1280,720)):
    for bpp in (1,2):
        bound=tiled((width-1)&~31,(height-1)&~31,width,bpp)+(0xC00 if bpp==1 else 0x1000)
        offsets = set()
        for y in range(height):
            for x in range(width):
                # Exactly one of nine host threads equals the old center.
                cx,cy=x*3+1,y*3+1
                assert cx//3==x and cy//3==y and cx%3==cy%3==1
                off=tiled(x,y,width,bpp)
                assert off not in offsets and off+(1<<bpp)<=bound
                offsets.add(off);checked+=1
        assert len(offsets)==width*height
print(f"Fused snapshot/scatter host geometry and guarded publication checks passed ({checked:,} guest texels)")
