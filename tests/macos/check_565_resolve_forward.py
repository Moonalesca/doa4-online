# Host-only strict native packed 565 forwarding and endian checks.
from pathlib import Path
import struct

sdk = Path(__file__).resolve().parents[2] / "out/sdk-source/rexglue-sdk"
shared = (sdk / "src/gpu/xenos/metal/metal_shared_texture_cache.mm").read_text()
rt = (sdk / "src/gpu/xenos/metal/metal_render_target_cache.mm").read_text()
msl = (sdk / "include/rex/graphics/metal/metal_edram_msl.h").read_text()
assert "XE_METAL_DOA4_565_RESOLVE_FORWARD" in shared
assert "uint32_t(key.endianness) <= 1u" in shared
assert "if (scaled_source || kind == 4u)" in shared
assert "host.pixelFormat != MTLPixelFormatB5G6R5Unorm" in shared
assert "id<MTLTexture> view = best_kind == 4u ? texture" in shared
start = rt.index("const bool eligible_565 =")
end = rt.index("  // Specialize only", start)
gate = rt[start:end]
for required in (
    "!raw_copy", "dest_bpp_log2 == 1u", "dest_format == 4u",
    "dest_endian <= 1u", "forward->endian <= 1u", "!forward->origin_y",
    "!scatter->dest_offset_x", "!scatter->dest_offset_y",
    "forward_texture.pixelFormat == MTLPixelFormatB5G6R5Unorm",
    "forward_texture.width == width", "forward_texture.height == height",
    "BindResolveForward",
):
    assert required in gate
start = msl.index("inline void xe_resolve_store_565_fwd(")
end = msl.index("// The snapshot", start)
kernel = msl[start:end]
for required in (
    "xe_resolve_pack_16bpp(value, p.dest_format, p.dest_number), p.dest_endian",
    "*reinterpret_cast<device ushort*>(destination + offset) = word",
    "xe_resolve_565_swap(word, f.endian)",
    "float((w >> 11u) & 31u) / 31.0f",
    "float((w >> 5u) & 63u) / 63.0f",
    "float(w & 31u) / 31.0f",
):
    assert required in kernel

def swap(w):
    return ((w << 8) | (w >> 8)) & 0xFFFF

def f32(x):
    return struct.unpack("f", struct.pack("f", x))[0]

def native_float_roundtrip(w):
    r = f32(((w >> 11) & 31) / 31.0)
    g = f32(((w >> 5) & 63) / 63.0)
    b = f32((w & 31) / 31.0)
    return (round(r * 31) << 11) | (round(g * 63) << 5) | round(b * 31)

for w in range(65536):
    for dest_endian in (0, 1):
        # The original resolve writes the guest halfword before forwarding.
        guest = swap(w) if dest_endian else w
        for fetch_endian in (0, 1):
            loaded = swap(guest) if fetch_endian else guest
            assert native_float_roundtrip(loaded) == loaded
print("Native packed-565 resolve-forward host checks passed (262144 cases)")
