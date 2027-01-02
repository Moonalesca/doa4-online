"""Half RGBA8 normalized copy proof; production byte parity runs on Metal."""
from pathlib import Path
import struct

sdk = Path(__file__).resolve().parents[2] / "out/sdk-source/rexglue-sdk"
msl = (sdk/"include/rex/graphics/metal/metal_edram_msl.h").read_text()
rt = (sdk/"src/gpu/xenos/metal/metal_render_target_cache.mm").read_text()
max_error=0.0
for code in range(256):
    normalized=code/255.0
    half=struct.unpack("e",struct.pack("e",normalized))[0]
    max_error=max(max_error,abs(half-normalized))
    assert round(half * 255)==code
assert max_error < 0.5/255
assert "XE_METAL_DOA4_HALF_RGBA8_SNAPSHOT" in rt
for name in ("resolve_rgba8_strip_half","resolve_rgba8_scene_half"):
    start=msl.index("kernel void "+name+"(")
    end=msl.index("\n}",start)+2
    kernel=msl[start:end]
    assert "texture2d<half, access::read>" in kernel
    assert "texture2d_array<half, access::write>" in kernel
    assert "src.read(origins.xy + gid).bgra" in kernel
    assert "guest" not in kernel and "pack" not in kernel
    assert f'@"{name}"' in rt
assert 'MetalHalfRGBA8Snapshot: strip half unavailable; using float' in rt
assert 'MetalHalfRGBA8Snapshot: scene half unavailable; using float' in rt
print(f"All 256 RGBA8 channel codes round-trip through binary16, max normalized error {max_error:.8f}")
