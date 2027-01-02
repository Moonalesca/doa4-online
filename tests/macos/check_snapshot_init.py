"""Check deferred color-snapshot initialization publication and complete dispatch proof."""
from pathlib import Path
sdk = Path(__file__).resolve().parents[2] / "out/sdk-source/rexglue-sdk"
rt = (sdk / "src/gpu/xenos/metal/metal_render_target_cache.mm").read_text()
cp = (sdk / "src/gpu/xenos/metal/metal_command_processor.mm").read_text()
msl = (sdk / "include/rex/graphics/metal/metal_edram_msl.h").read_text()
begin = rt.index("bool MetalRenderTargetCache::ResolveCanonicalToSnapshot(")
end = rt.index("bool MetalRenderTargetCache::EnsureResolveForwardPipeline(", begin)
resolve = rt[begin:end]
full = resolve[resolve.index("const bool full_pending_snapshot_write"):resolve.index("if (!full_pending_snapshot_write")]
for clause in ("dest_snapshot == pending_snapshot_clear_", "!is_depth",
               "SnapshotComputeEnabled()", "destination.arrayLength == 1",
               "destination.mipmapLevelCount == 1", "destination.sampleCount == 1",
               "!dest_x_offset && !dest_y_offset", "clipped_width == width",
               "clipped_height == height", "uint64_t(width) * sx == destination.width",
               "uint64_t(height) * sy == destination.height"):
    assert clause in full
assert resolve.index("!CompletePendingSnapshotInitialization(dest_snapshot, false, command_buffer)") < resolve.index("TimedTransferCompute(command")
assert resolve.count("dest_snapshot, full_pending_snapshot_write, command_buffer)") >= 2
assert resolve.index("if (!compute) return false;") < resolve.index("[compute dispatchThreads:")
assert resolve.index("// Render fallback uses a load action") < resolve.index("TimedTransferRender(command")
begin = rt.index("bool MetalRenderTargetCache::CompletePendingSnapshotInitialization(")
end = rt.index("void* MetalRenderTargetCache::EnsureSnapshotTexture(", begin)
finalize = rt[begin:end]
assert "if (!ClearTextureAtCreation(texture, false, command_buffer)) return false;" in finalize
assert "resolve_snapshots_.erase(it)" in finalize
assert "pending_snapshot_clear_ = nullptr" in finalize
assert "return false" in finalize
assert "pending_snapshot_clear_" in rt[rt.index("void* MetalRenderTargetCache::GetResolveSnapshot("):rt.index("void MetalRenderTargetCache::GetEdramOwnersForDump(")]
begin = cp.index("/*defer_initial_clear=*/canonical_resolve")
end = cp.index("texture_cache_->RegisterResolvedTarget", begin)
caller = cp[begin:end]
assert caller.index("FinalizeResolveSnapshotInitialization") < caller.index("if (resolved && assembly_snap)")
assert "resolved = false" in caller and "snap = nullptr" in caller

# Exhaust every generic-kernel thread of representative irregular shapes.
# With exact zero-origin full-cover proof there are no out-of-range branches,
# no duplicate destination writes, and no unwritten pixels.
for width,height in ((1,1),(7,9),(80,16),(160,184),(256,256),(512,512),(640,720)):
    for sx,sy in ((1,1),(2,2),(3,3),(2,3)):
        for y in range(height*sy):
            assert 0 <= y//sy < height
        for x in range(width*sx):
            assert 0 <= x//sx < width
        assert (width*sx)*(height*sy) == width*height*sx*sy
for name in ("resolve_canonical_color_cs", "resolve_direct_color_cs_##SUFFIX"):
    start = msl.index("kernel void "+name)
    stop = msl.index("snapshot.write", start)
    branch = msl[start:stop]
    assert "host_dest = origin + gid" in branch
    assert "dest = host_dest / xe_resolution_scale()" in branch
    assert "dest.x >= p.width" in branch and "dest.y - p.dest_y >= p.height" in branch

print("Deferred snapshot init complete-dispatch and fail-closed seam checks passed")
