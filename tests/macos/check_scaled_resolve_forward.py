"""Prove the strict 3x guest-sized resolve forwarding eligibility predicate."""
from pathlib import Path
import subprocess
import tempfile

sdk = Path(__file__).resolve().parents[2] / "out/sdk-source/rexglue-sdk"
source = (sdk / "src/gpu/xenos/metal/metal_shared_texture_cache.mm").read_text()
start = source.index("static bool FullScaledResolveForwardCoverage(")
end = source.index("\n}\n", start) + 3
helper = source[start:end]
# Fail if the helper becomes disconnected from the actual forwarding seam.
find = source[source.index("bool MetalSharedTextureCache::FindResolveForward("):
              source.index("void MetalSharedTextureCache::CompleteResolveForward(")]
assert "if (scaled_source || kind == 4u)" in find
assert "FullScaledResolveForwardCoverage(" in find
assert "key.scaled_resolve" in find
assert "level.host_level || level.pz" in find
assert "host.textureType != MTLTextureType2D" in find

complete = source[source.index("void MetalSharedTextureCache::CompleteResolveForward("):
                  source.index("void MetalSharedTextureCache::OnSubmissionsFaulted(")]
assert complete.index("uint64_t(base) + size >") < complete.index("IsRangeValid(")
assert complete.index("AcquireLock()") < complete.index("IsRangeValid(")
assert complete.index("IsRangeValid(") < complete.index("texture->UpdateAndWatch(")
assert complete.index("texture->UpdateAndWatch(") < complete.index("++census_forwarded_")

code = r"""
#include <cassert>
#include <cstdint>
#include <limits>
""" + helper + r"""
int main() {
  constexpr uint32_t limit = 0x20000000u;
  constexpr uint32_t base = 0x01234000u;
  constexpr uint32_t bytes = 0x00040000u;
  auto check = [&](bool scaled = false, uint32_t size = bytes,
                   uint32_t tw = 256, uint32_t th = 256,
                   uint32_t db = base, uint32_t pitch = 256,
                   uint32_t ox = 0, uint32_t oy = 0,
                   uint32_t w = 256, uint32_t h = 256,
                   uint32_t extent = bytes, uint32_t begin = base,
                   uint32_t end = base + bytes) {
    return FullScaledResolveForwardCoverage(scaled,base,size,tw,th,
        db,pitch,ox,oy,w,h,extent,begin,end,limit);
  };
  assert(check());
  // Same full-cover contract for native 16bpp (kind 4).
  assert(check(false, 256*256*2, 256, 256, base, 256, 0, 0,
      256, 256, 256*256*2, base, base+256*256*2));
  assert(!check(false, 256*256*2, 256, 256, base, 256, 0, 0,
      256, 256, 256*256*2-1, base, base+256*256*2));
  assert(check(false,bytes,256,256,base,288));
  assert(!check(true)); // never claim a high-resolution snapshot is current
  assert(!check(false,0));
  assert(!check(false,bytes,255));
  assert(!check(false,bytes,256,255));
  assert(!check(false,bytes,256,256,base+1));
  assert(!check(false,bytes,256,256,base,255));
  assert(!check(false,bytes,256,256,base,257));
  assert(!check(false,bytes,256,256,base,256,1));
  assert(!check(false,bytes,256,256,base,256,0,1));
  assert(!check(false,bytes,256,256,base,256,0,0,255));
  assert(!check(false,bytes,256,256,base,256,0,0,257));
  assert(!check(false,bytes,256,256,base,256,0,0,256,255));
  assert(!check(false,bytes,256,256,base,256,0,0,256,257));
  assert(!check(false,bytes,256,256,base,256,0,0,256,256,bytes-1));
  assert(!check(false,bytes,256,256,base,256,0,0,256,256,bytes,base-1));
  assert(!check(false,bytes,256,256,base,256,0,0,256,256,bytes,base,base));
  assert(!check(false,bytes,256,256,base,256,0,0,256,256,bytes,base,base+bytes+1));
  assert(!FullScaledResolveForwardCoverage(false,0x1FFFF000,0x3000,
      32,32,0x1FFFF000,32,0,0,32,32,0x3000,
      0x1FFFF000,0x20000000,limit));
  assert(!FullScaledResolveForwardCoverage(false,0xFFFFF000,0x4000,
      32,32,0xFFFFF000,32,0,0,32,32,0x4000,
      0xFFFFF000,0xFFFFFFFF,std::numeric_limits<uint32_t>::max()));
}
"""
with tempfile.TemporaryDirectory() as tmp:
    exe = Path(tmp) / "forward"
    subprocess.run(["clang++", "-std=c++17", "-O2", "-x", "c++", "-", "-o", exe],
                   input=code, text=True, check=True)
    subprocess.run([exe], check=True)
print("Scaled resolve-forward full-cover tests passed")
