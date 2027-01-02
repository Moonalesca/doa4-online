"""Compare complete 3x tile fills with per-pixel color and depth addressing."""
from pathlib import Path
import subprocess
import tempfile

sdk = Path(__file__).resolve().parents[2] / "out/sdk-source/rexglue-sdk"
cache = (sdk / "src/gpu/xenos/metal/metal_render_target_cache.mm").read_text()
msl = (sdk / "include/rex/graphics/metal/metal_edram_msl.h").read_text()
guard = cache[cache.index("static bool WholeSceneClear("):cache.index(
    "bool MetalRenderTargetCache::PerformCanonicalResolveClear(")]
swap = msl[msl.index("inline uint xe_edram_depth_swap_x("):]
swap = swap[:swap.index("}") + 1]
fill = msl.split("kernel void resolve_whole_scene_clear(", 1)[1].split("{", 1)[1].split("}", 1)[0]
code = """
#include <cassert>
#include <cstdint>
#include <vector>
using uint = uint32_t;
using uint4 = uint __attribute__((ext_vector_type(4)));
""" + guard + swap + """
void fill_word(uint4* tiles, uint value, uint i) {
""" + fill + """
}
int main() {
  assert(!WholeSceneClear(3,3,0,16,90,16,0,16,1,false,0,0,1280,720,2048));
  for (uint samples : {1u,2u}) for (uint pitch : {8u,16u}) {
    if (pitch==16 && samples==2) continue;
    const uint width=pitch*80, rows=45*samples, count=rows*pitch;
    for (uint base : {0u,736u,2048u-count}) {
      uint args[]={3,3,base,pitch,rows,pitch,base,pitch,samples-1,0,0,0,width,720,2048};
      auto accept=[&] {
        auto& [sx,sy,span,len,r,p,b,sp,m,w,x,y,dx,dy,total]=args;
        return WholeSceneClear(sx,sy,span,len,r,p,b,sp,m,w,x,y,dx,dy,total);
      };
      assert(accept());
      for(unsigned i=0;i<14;++i) {
        ++args[i];
        assert(!accept());
        --args[i];
      }
      args[2]=args[6]=2049-count;
      assert(!accept());
      args[2]=args[6]=UINT32_MAX;
      assert(!accept());
    }
    constexpr uint tile_words=240*48;
    const uint words=count*tile_words;
    assert((736ull*tile_words*4)%256==0 && words%4==0);
    for(bool depth : {false,true}) {
      const uint value=depth ? 0xffffff02u : 0xdeadbeefu;
      std::vector<uint4> fast(words/4+2,uint4(0));
      std::vector<uint> reference(words);
      for(uint i=0;i<words/4;++i) fill_word(fast.data()+1,value,i);
      for(uint y=0;y<2160*samples;++y) for(uint x=0;x<3*width;++x) {
        uint t=(y/48)*pitch + x/240;
        uint col=depth ? xe_edram_depth_swap_x(x%240,240) : x%240;
        uint idx=t*tile_words + y%48*240 + col;
        assert(idx<words && !reference[idx]);
        reference[idx]=value;
      }
      for(uint i=0;i<words;++i) assert(reference[i]==fast[1+i/4][i%4]);
      for(uint i=0;i<4;++i) assert(!fast.front()[i] && !fast.back()[i]);
    }
  }
}
"""
with tempfile.TemporaryDirectory() as tmp:
    exe = Path(tmp) / "check"
    subprocess.run(["clang++", "-std=c++17", "-O2", "-x", "c++", "-", "-o", exe],
                   input=code, text=True, check=True)
    subprocess.run([exe], check=True)
print("Whole clear eligibility, depth permutations, color and guard words passed")
