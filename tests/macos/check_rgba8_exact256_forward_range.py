"""Exact 256² RGBA8 forwarding-only range, not loader/hazard change."""
from pathlib import Path
import subprocess, tempfile

sdk = Path(__file__).resolve().parents[2] / "out/sdk-source/rexglue-sdk"
src = (sdk / "src/gpu/xenos/metal/metal_shared_texture_cache.mm").read_text()
layout = (sdk / "src/xenos/texture_layout.cpp").read_text()

def func(text, name):
    start = text.index(name)
    return text[start:text.index("\n}", start) + 2]

coverage = func(src, "static bool FullScaledResolveForwardCoverage(")
actual = func(src, "static bool ExactRGBA8Forward256Range(")
tiling = func(layout, "i32 GetTiledOffset2D(") + "\n" + func(layout, "u32 GetTiledAddressUpperBound2D(")
find = src[src.index("bool MetalSharedTextureCache::FindResolveForward("):src.index("void MetalSharedTextureCache::CompleteResolveForward(")]
for clause in ("scaled_source && kind == 1u && ResolveRGBA8Exact256RangeEnabled()",
               "!delta && !offset_x && !offset_y",
               "width == 256u && height == 256u && dest_pitch == 256u",
               "!level.px && !level.py && !level.pz",
               "host.pixelFormat == MTLPixelFormatRGBA8Unorm",
               "host.sampleCount == 1u && host.arrayLength == 1u",
               "cover_begin = base", "cover_end = real_end",
               "plan[0].pitch_blocks * 4u != pitch_bytes",
               "host.mipmapLevelCount != 1",
               "host.textureType != MTLTextureType2D"):
    assert clause in find, clause
assert 'XE_METAL_DOA4_RGBA8_FORWARD_EXACT_256' in src
assert "key.depth_or_array_size_minus_1 != 0 || key.mip_max_level != 0" in src
assert "GetSharedMemory().IsRangeValid(watch_guard, base, size)" in src
assert "texture->UpdateAndWatch(watch_guard)" in src

code = r"""
#include <algorithm>
#include <cassert>
#include <cstdint>
#include <cstdio>
using i32=int32_t;using u32=uint32_t;
namespace rex {constexpr uint32_t RoundUpPow2(uint32_t v,uint32_t p){return (v+p-1u)&~(p-1u);}}
namespace xenos {constexpr uint32_t kTextureTileWidthHeight=32;}
""" + tiling + "\n" + coverage + "\n" + actual + r"""
int main(){
 constexpr uint32_t limit=0x20000000,w=256,h=256,pitch=256,extent=0x40000;
 uint32_t upper=GetTiledAddressUpperBound2D(w,h,pitch,2u);
 assert(upper==extent);
 // Planner clamps zero Y origin to 1, but the actual logical texture
 // starts at (0,0). Check the conservative shifted group envelope.
 uint32_t min_group=UINT32_MAX,max_group=0;
 for(uint32_t y=1;y<=h;++y)for(uint32_t x=0;x<w;x+=4){
   uint32_t off=uint32_t(GetTiledOffset2D(x,y,pitch,2u));
   min_group=std::min(min_group,off);max_group=std::max(max_group,off+16);
 }
 assert(min_group==0x10u && max_group==0x470f0u);
 for(uint32_t base:{0x1C78A000u,0x1C7CA000u,0x156D2000u}){
   assert(!FullScaledResolveForwardCoverage(false,base,extent,w,h,base,pitch,0,0,w,h,extent,
        base+min_group,base+max_group,limit));
   uint32_t end=0;
   assert(ExactRGBA8Forward256Range(false,base,extent,w,h,base,pitch,0,0,w,h,extent,upper,limit,&end));
   assert(end==base+extent);
   assert(FullScaledResolveForwardCoverage(false,base,extent,w,h,base,pitch,0,0,w,h,extent,
        base,end,limit));
   bool visited[w*h]={};
   // Every guest word written exactly once: contiguous native 32bpp
   // extent, no holes, collisions, or overwritten guard/neighbor bytes.
   for(uint32_t y=0;y<h;++y)for(uint32_t x=0;x<w;++x){
     uint32_t off=uint32_t(GetTiledOffset2D(x,y,pitch,2u));
     assert((off&3u)==0 && off+4u<=upper && !visited[off/4]);
     visited[off/4]=true;
   }
   for(bool v:visited) assert(v);
   // All invalid variants must refuse and never publish a range.
   auto reject=[&](bool scaled,uint32_t b,uint32_t sz,uint32_t tw,uint32_t th,
       uint32_t d,uint32_t p,uint32_t x,uint32_t y,uint32_t rw,uint32_t rh,
       uint32_t bytes,uint32_t bound,uint32_t lim){
     uint32_t untouched=0xDEADBEEF;
     assert(!ExactRGBA8Forward256Range(scaled,b,sz,tw,th,d,p,x,y,rw,rh,bytes,bound,lim,&untouched));
     assert(untouched==0xDEADBEEF);
   };
   reject(true,base,extent,w,h,base,pitch,0,0,w,h,extent,upper,limit);
   reject(false,base+4,extent,w,h,base+4,pitch,0,0,w,h,extent,upper,limit);
   reject(false,base,extent-4,w,h,base,pitch,0,0,w,h,extent,upper,limit);
   reject(false,base,extent+4,w,h,base,pitch,0,0,w,h,extent,upper,limit);
   reject(false,base,extent,w+1,h,base,pitch,0,0,w,h,extent,upper,limit);
   reject(false,base,extent,w,h,base+0x1000,pitch,0,0,w,h,extent,upper,limit);
   reject(false,base,extent,w,h,base-0x1000,pitch,0,0,w,h,extent,upper,limit);
   reject(false,base,extent,w,h,base,pitch+32,0,0,w,h,extent,upper,limit);
   reject(false,base,extent,w,h,base,pitch,1,0,w,h,extent,upper,limit);
   reject(false,base,extent,w,h,base,pitch,0,1,w,h,extent,upper,limit);
   reject(false,base,extent,w,h,base,pitch,0,0,w-1,h,extent,upper,limit);
   reject(false,base,extent,w,h,base,pitch,0,0,w,h-1,extent,upper,limit);
   reject(false,base,extent,w,h,base,pitch,0,0,w,h,extent-4,upper,limit);
   reject(false,base,extent,w,h,base,pitch,0,0,w,h,extent+4,upper,limit);
   reject(false,base,extent,w,h,base,pitch,0,0,w,h,extent,0,limit);
   reject(false,base,extent,w,h,base,pitch,0,0,w,h,extent,upper+4,limit);
   reject(false,limit-0x1000,extent,w,h,limit-0x1000,pitch,0,0,w,h,extent,upper,limit);
 }
 printf("256x256 RGBA8 planner 0x%X..0x%X; actual 0..0x%X; all 65536 guest words exactly once; strict rejection cases passed\n", min_group,max_group,upper);
}
"""
with tempfile.TemporaryDirectory() as tmp:
    exe = Path(tmp) / "rgba8-exact256"
    subprocess.run(["clang++", "-std=c++17", "-O2", "-x", "c++", "-", "-o", exe],
                   input=code, text=True, check=True)
    subprocess.run([exe], check=True)
