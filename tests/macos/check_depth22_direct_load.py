"""CPU parity of production fmt22 tiled-address/endian/strict range gate."""
from pathlib import Path
import subprocess
import tempfile
sdk=Path(__file__).resolve().parents[2]/"out/sdk-source/rexglue-sdk"
hdr=(sdk/"include/rex/graphics/metal/metal_depth22_direct_load.h").read_text()
source=(sdk/"src/gpu/xenos/metal/metal_shared_texture_cache.mm").read_text()
layout=(sdk/"src/xenos/texture_layout.cpp").read_text()
def extract(text,name):
    start=text.index(name)
    return text[start:text.index("\n}",start)+2]
cpu=extract(layout,"i32 GetTiledOffset2D(")
bound=extract(layout,"u32 GetTiledAddressUpperBound2D(")
offset=extract(hdr,"inline uint xe_depth22_offset(")
endian=extract(hdr,"inline uint xe_depth22_endian(")
seam=source[source.index("bool MetalSharedTextureCache::LoadLevelDirectDepth22("):source.index("bool SharedRevalidateEnabled()")]
for marker in ("XE_METAL_DOA4_DEPTH22_DIRECT_LOAD","key.scaled_resolve","key.mip_max_level",
               "p.px||p.py||p.pz","kDepthUnormToR32","MTLPixelFormatR32Float",
               "GetTiledAddressUpperBound2D","ExactDepth22SceneLoadRange",
               "prepare_transfer_(side_load_)","NoteRecentLoad"):
    assert marker in seam
assert "!LoadLevelDirectDepth22(texture,*entry,plan)" in source
code=r"""
#include <cassert>
#include <cstdint>
#include <cstdio>
using uint=uint32_t;using u32=uint32_t;using i32=int32_t;
namespace rex {constexpr uint32_t RoundUpPow2(uint32_t n,uint32_t a){return (n+a-1)&~(a-1);}}
namespace xenos {constexpr uint32_t kTextureTileWidthHeight=32;}
#include "rex/graphics/metal/metal_depth22_direct_load.h"
""" + cpu + "\n" + bound + "\n" + offset + "\n" + endian + r"""
int main(){
 using rex::graphics::metal::ExactDepth22SceneLoadRange;
 uint32_t upper=GetTiledAddressUpperBound2D(1280,720,1280,2);
 assert(upper==3768320u);
 for(uint y=0;y<720;++y)for(uint x=0;x<1280;++x){
  uint v=xe_depth22_offset(x,y,1280);
  assert(v==uint(GetTiledOffset2D(x,y,1280,2))&&!(v&3u)&&v+4u<=upper);
 }
 for(uint i=0;i<4;++i)
  assert(ExactDepth22SceneLoadRange(0x0B631000,1280,720,1280,i,upper,upper,1ull<<29,1ull<<29));
 assert(xe_depth22_endian(0x12345678,0)==0x12345678);
 assert(xe_depth22_endian(0x12345678,1)==0x34127856);
 assert(xe_depth22_endian(0x12345678,2)==0x78563412);
 assert(xe_depth22_endian(0x12345678,3)==0x56781234);
 for(uint e=0;e<4;++e)for(uint n=0;n<65536;++n){
  uint w=(n*0x10001u)^0xA58F3B37u;
  assert(xe_depth22_endian(xe_depth22_endian(w,e),e)==w);
 }
 const uint base=0x0B631000;
 assert(!ExactDepth22SceneLoadRange(base+4096,1280,720,1280,2,upper,upper,1ull<<29,1ull<<29));
 assert(!ExactDepth22SceneLoadRange(base,1280,719,1280,2,upper,upper,1ull<<29,1ull<<29));
 assert(!ExactDepth22SceneLoadRange(base,1280,720,1312,2,upper,upper,1ull<<29,1ull<<29));
 assert(!ExactDepth22SceneLoadRange(base,1280,720,1280,4,upper,upper,1ull<<29,1ull<<29));
 assert(!ExactDepth22SceneLoadRange(base,1280,720,1280,2,upper,upper-4,1ull<<29,1ull<<29));
 assert(!ExactDepth22SceneLoadRange(base,1280,720,1280,2,upper,upper,base+upper-4,1ull<<29));
 assert(!ExactDepth22SceneLoadRange(base,1280,720,1280,2,upper,upper,1ull<<29,base+upper-4));
 printf("fmt22 exact 1280x720 tiled addresses, %u-byte watched bound, endian + fail-closed gates passed\n",upper);
}
"""
with tempfile.TemporaryDirectory(prefix="doa4-depth22-cpu-") as d:
    p=Path(d)/"test.cpp";p.write_text(code);exe=Path(d)/"test"
    subprocess.run(["clang++","-std=c++20","-O2","-I"+str(sdk/"include"),str(p),"-o",str(exe)],check=True)
    subprocess.run([str(exe)],check=True)
