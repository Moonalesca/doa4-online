"""Production full-key scaled RGBA8 superset proof with actual Xenos tile bounds."""
from pathlib import Path
import subprocess,tempfile
sdk=Path(__file__).resolve().parents[2]/"out/sdk-source/rexglue-sdk"
src=(sdk/"src/gpu/xenos/metal/metal_shared_texture_cache.mm").read_text()
layout=(sdk/"src/xenos/texture_layout.cpp").read_text()
msl=(sdk/"include/rex/graphics/metal/metal_edram_msl.h").read_text()
def func(text,name):
    start=text.index(name)
    return text[start:text.index("\n}",start)+2]
exact=func(src,"static bool FullScaledResolveForwardCoverage(")
superset=func(src,"static bool FullScaledResolveForwardSupersetCoverage(")
cpu=func(layout,"i32 GetTiledOffset2D(")+"\n"+func(layout,"u32 GetTiledAddressUpperBound2D(")
find=src[src.index("bool MetalSharedTextureCache::FindResolveForward("):
         src.index("void MetalSharedTextureCache::CompleteResolveForward(")]
for clause in ("!exact_cover && scaled_source && kind == 1u",
               "ScaledResolveForwardSupersetEnabled()", "!delta && !offset_x && !offset_y",
               "GetTiledAddressUpperBound2D(\n            key.GetWidth(), key.GetHeight(), dest_pitch, 2u)",
               "plan[0].pitch_blocks * 4u != pitch_bytes", "level.host_level || level.pz",
               "host.width != expected_width", "host.pixelFormat != MTLPixelFormatRGBA8Unorm"):
    assert clause in find
store=func(msl,"inline void xe_resolve_forward_store(")
assert "texel.x >= f.width || texel.y >= f.height" in store
code=r"""
#include <algorithm>
#include <cassert>
#include <cstdint>
#include <cstdio>
using i32=int32_t;using u32=uint32_t;
namespace rex {constexpr uint32_t RoundUpPow2(uint32_t x,uint32_t m){return (x+m-1u)&~(m-1u);}}
namespace xenos {constexpr uint32_t kTextureTileWidthHeight=32;}
"""+cpu+"\n"+exact+"\n"+superset+r"""
int main(){
 constexpr uint32_t base=0x0B299000,limit=0x20000000;
 struct Shape {uint32_t tw,th,w,h,pitch;} cases[]={
   {160,90,160,184,160},{160,90,160,96,160},
   {224,127,256,256,256},{256,128,256,256,256}};
 uint64_t tested=0;
 for(auto c:cases) {
   uint32_t key=GetTiledAddressUpperBound2D(c.tw,c.th,c.pitch,2u);
   uint32_t extent=GetTiledAddressUpperBound2D(c.w,c.h,c.pitch,2u);
   auto prove=[&](bool scaled,uint32_t size,uint32_t db,uint32_t pitch,uint32_t ox,
                  uint32_t oy,uint32_t w,uint32_t h,uint32_t len,uint32_t end,uint32_t upper){
     return FullScaledResolveForwardSupersetCoverage(scaled,base,size,c.tw,c.th,
       db,pitch,ox,oy,w,h,len,base,end,upper,limit);
   };
   auto ok=[&](){return prove(false,key,base,c.pitch,0,0,c.w,c.h,extent,base+key,key);};
   assert(ok());
   assert(!prove(true,key,base,c.pitch,0,0,c.w,c.h,extent,base+key,key));
   assert(!prove(false,key,base+1,c.pitch,0,0,c.w,c.h,extent,base+key,key));
   assert(!prove(false,key,base,c.pitch-1,0,0,c.w,c.h,extent,base+key,key));
   assert(!prove(false,key,base,c.pitch,1,0,c.w,c.h,extent,base+key,key));
   assert(!prove(false,key,base,c.pitch,0,1,c.w,c.h,extent,base+key,key));
   assert(!prove(false,key,base,c.pitch,0,0,c.tw-1,c.h,extent,base+key,key));
   assert(!prove(false,key,base,c.pitch,0,0,c.w,c.th-1,extent,base+key,key));
   assert(!prove(false,key,base,c.pitch,0,0,c.tw,c.th,extent,base+key,key)); // exact path separate
   assert(!prove(false,key,base,c.pitch,0,0,c.w,c.h,key-1,base+key,key));
   assert(!prove(false,key,base,c.pitch,0,0,c.w,c.h,extent,base+extent+1,key));
   assert(!prove(false,key-1,base,c.pitch,0,0,c.w,c.h,extent,base+key,key));
   for(uint32_t y=0;y<c.th;++y) for(uint32_t x=0;x<c.tw;++x){
     uint32_t address=uint32_t(GetTiledOffset2D(x,y,c.pitch,2u));
     assert(address+4<=key && address+4<=extent);
     assert(x<c.w && y<c.h);++tested;
   }
 }
 printf("RGBA8 superset proof: %llu exact guest texel addresses, guarded real tiled bounds\\n",(unsigned long long)tested);
}
"""
with tempfile.TemporaryDirectory() as tmp:
    exe=Path(tmp)/"superset"
    subprocess.run(["clang++","-std=c++17","-O2","-x","c++","-","-o",exe],input=code,text=True,check=True)
    subprocess.run([exe],check=True)
