"""Compare the production 565 direct MSL tile formula to the guest CPU oracle."""
from pathlib import Path
import subprocess
import tempfile

sdk = Path(__file__).resolve().parents[2] / "out/sdk-source/rexglue-sdk"
shared = (sdk / "src/gpu/xenos/metal/metal_shared_texture_cache.mm").read_text()
layout = (sdk / "src/xenos/texture_layout.cpp").read_text()
def extract(text, name):
    start = text.index(name)
    return text[start:text.index("\n}", start) + 2]
msl = extract(shared, "inline uint xe_load565_offset(")
cpu = extract(layout, "i32 GetTiledOffset2D(")
upper_bound = extract(layout, "u32 GetTiledAddressUpperBound2D(")
begin = shared.index("bool MetalSharedTextureCache::LoadLevelDirect565(")
end = shared.index("bool SharedRevalidateEnabled()", begin)
seam = shared[begin:end]
for pattern in (
    "XE_METAL_DOA4_565_DIRECT_LOAD", "key.mip_max_level",
    "uint32_t(key.endianness) > 1u", "p.px || p.py || p.pz",
    "GetTiledAddressUpperBound2D", "upper > family_bytes",
    "upper > texture.GetGuestBaseSize()", "source.length",
    "params.z == 1u", "dest.pixelFormat != MTLPixelFormatB5G6R5Unorm",
):
    assert pattern in seam
assert "!LoadLevelDirect565(texture, *entry, plan)" in shared

code = r"""
#include <algorithm>
#include <cassert>
#include <cstdint>
#include <cstdio>
#include <vector>
#include <unordered_set>
using uint = uint32_t;
using i32 = int32_t;
using u32 = uint32_t;
namespace rex {
constexpr uint32_t RoundUpPow2(uint32_t v, uint32_t align) {
  return (v + align - 1u) & ~(align - 1u);
}
}
namespace xenos {
constexpr uint32_t kTextureTileWidthHeight = 32;
}
""" + cpu + "\n" + upper_bound + "\n" + msl + r"""
int main() {
  uint64_t samples = 0;
  for (uint pitch : {32u,64u,96u,128u,256u,512u,1024u,1280u,1920u,4096u}) {
    for (uint w : {1u,15u,32u,33u,64u,97u,128u,255u,256u,511u,512u,640u,1280u}) {
      if (w > pitch) continue;
      for (uint h : {1u,16u,31u,32u,33u,64u,65u,128u,256u,512u,720u}) {
        uint bound = GetTiledAddressUpperBound2D(w,h,pitch,1u);
        for (uint y=0;y<h;++y) for (uint x=0;x<w;++x) {
          uint m = xe_load565_offset(x,y,pitch);
          uint c = uint(GetTiledOffset2D(x,y,pitch,1u));
          assert(m == c);
          assert((m & 1u) == 0);
          assert(m + 2u <= bound);
          ++samples;
        }
      }
    }
  }
  printf("565 direct tile formulas and actual-range bound: %llu samples OK\n",
         (unsigned long long)samples);
}
"""
with tempfile.TemporaryDirectory() as tmp:
    exe = Path(tmp) / "offset"
    subprocess.run(["clang++", "-std=c++17", "-O2", "-x", "c++", "-", "-o", exe],
                   input=code, text=True, check=True)
    subprocess.run([exe], check=True)
