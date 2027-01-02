"""Actual 16bpp vs generic 32bpp-group envelope for packed-565 forwarding."""
from pathlib import Path
import subprocess,tempfile

sdk=Path(__file__).resolve().parents[2]/"out/sdk-source/rexglue-sdk"
src=(sdk/"src/gpu/xenos/metal/metal_shared_texture_cache.mm").read_text()
rt=(sdk/"src/gpu/xenos/metal/metal_render_target_cache.mm").read_text()
layout=(sdk/"src/xenos/texture_layout.cpp").read_text()
def func(text,name):
    start=text.index(name)
    return text[start:text.index("\n}",start)+2]
coverage=func(src,"static bool FullScaledResolveForwardCoverage(")
actual=func(src,"static bool Exact565ResolveForwardRange(")
tiling=func(layout,"i32 GetTiledOffset2D(")+"\n"+func(layout,"u32 GetTiledAddressUpperBound2D(")
find=src[src.index("bool MetalSharedTextureCache::FindResolveForward("):src.index("void MetalSharedTextureCache::CompleteResolveForward(")]
for clause in ("kind == 4u && Resolve565ExactRangeEnabled()",
               "!delta && !offset_x && !offset_y",
               "width == key.GetWidth() && height == key.GetHeight()",
               "plan[0].pitch_blocks * 4u != pitch_bytes",
               "cover_begin = base", "cover_end = real_end",
               "host.pixelFormat != MTLPixelFormatB5G6R5Unorm"):
    assert clause in find,clause
assert "uint32_t(key.endianness) <= 1u" in src
assert "!raw_copy && dest_bpp_log2 == 1u && dest_format == 4u" in rt
assert "dest_endian <= 1u && forward->endian <= 1u" in rt
assert "GetSharedMemory().IsRangeValid(watch_guard, base, size)" in src
assert "texture->UpdateAndWatch(watch_guard)" in src

code=r"""
#include <algorithm>
#include <cassert>
#include <cstdint>
#include <cstdio>
using i32=int32_t;using u32=uint32_t;
namespace rex {constexpr uint32_t RoundUpPow2(uint32_t v,uint32_t p){return (v+p-1u)&~(p-1u);}}
namespace xenos {constexpr uint32_t kTextureTileWidthHeight=32;}
"""+tiling+"\n"+coverage+"\n"+actual+r"""
int main(){
 constexpr uint32_t base=0x0B299000,limit=0x20000000,w=512,h=512,pitch=512;
 uint32_t upper=GetTiledAddressUpperBound2D(w,h,pitch,1u);
 assert(upper==0x80000u);
 // The production planner maps sub-4B formats into 4-byte scan groups.
 // Its nonzero-size clamping also shifts the zero origin to (1,1).
 uint32_t min_group=UINT32_MAX,max_group=0;
 for(uint32_t y=1;y<513;++y)for(uint32_t x=1;x<257;x+=4){
   uint32_t off=uint32_t(GetTiledOffset2D(x,y,256,2u));
   min_group=std::min(min_group,off);max_group=std::max(max_group,off+16);
 }
 assert(min_group==0x14u && max_group==0x870f4u);
 assert(!FullScaledResolveForwardCoverage(false,base,upper,w,h,base,pitch,0,0,w,h,upper,
        base+min_group,base+max_group,limit));
 uint32_t end=0;
 assert(Exact565ResolveForwardRange(base,upper,upper,upper,limit,&end));
 assert(end==base+upper);
 assert(FullScaledResolveForwardCoverage(false,base,upper,w,h,base,pitch,0,0,w,h,upper,
        base,end,limit));
 for(uint32_t y=0;y<h;++y)for(uint32_t x=0;x<w;++x){
   uint32_t off=uint32_t(GetTiledOffset2D(x,y,pitch,1u));
   assert((off&1u)==0 && off+2u<=upper);
 }
 assert(!Exact565ResolveForwardRange(base+1,upper,upper,upper,limit,&end));
 assert(!Exact565ResolveForwardRange(base,upper-1,upper,upper,limit,&end));
 assert(!Exact565ResolveForwardRange(base,upper,upper-1,upper,limit,&end));
 assert(!Exact565ResolveForwardRange(base,upper,upper,0,limit,&end));
 assert(!Exact565ResolveForwardRange(limit-4096,upper,upper,upper,limit,&end));
 assert(!Exact565ResolveForwardRange(base,upper,0xffffffffu,upper,limit,&end));
 printf("512x512 565: planner 0x%X..0x%X, actual 0..0x%X; all 262144 addresses covered\n",min_group,max_group,upper);
}
"""
with tempfile.TemporaryDirectory() as tmp:
    exe=Path(tmp)/"565-exact-range"
    subprocess.run(["clang++","-std=c++17","-O2","-x","c++","-","-o",exe],input=code,text=True,check=True)
    subprocess.run([exe],check=True)
