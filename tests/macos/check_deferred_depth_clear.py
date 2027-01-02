"""Exercise the production pending-clear run planner and cancellation logic."""
from pathlib import Path
import subprocess
import tempfile

sdk = Path(__file__).resolve().parents[2] / "out/sdk-source/rexglue-sdk"
src = (sdk / "src/gpu/xenos/metal/metal_render_target_cache.mm").read_text()
setter = src[src.index("void MetalRenderTargetCache::SetTileClear("):
             src.index("bool MetalRenderTargetCache::HasDeferredCanonicalClear(")]
planner = src[src.index("template <typename TileReader>\nstatic std::pair<uint32_t,uint32_t> NextDeferredClearRun"):
              src.index("bool MetalRenderTargetCache::FlushDeferredCanonicalClears(")]
code = r"""
#include <algorithm>
#include <array>
#include <cassert>
#include <cstdint>
#include <utility>
namespace rex::xenos { constexpr uint32_t kEDRAMTileCount = 2048; }
struct TileClear { uint32_t lo=0, hi=0; uint8_t uniform=0, deferred=0; };
struct MetalRenderTargetCache {
  std::array<TileClear,2048> tile_clear_{};
  uint32_t deferred_clear_tiles_=0;
  void SetTileClear(uint32_t,uint32_t,bool,uint32_t,uint32_t);
  void ForgetTileClearKnowledge();
};
""" + setter + planner + r"""
int main() {
  for(unsigned mask=0;mask<256;++mask) for(unsigned value=0;value<256;++value) {
    MetalRenderTargetCache rt;
    for(unsigned i=0;i<8;++i) if(mask&(1<<i)) {
      unsigned word=value&(1<<i)?0xFFFFFF00:0;
      rt.tile_clear_[360+i]={word,word,1,1}; ++rt.deferred_clear_tiles_;
    }
    // Exact new canonical producer overwrites just these two old pending tiles.
    rt.SetTileClear(362,364,false,0,0);
    unsigned remaining=0;
    for(unsigned i=0;i<8;++i) remaining+=rt.tile_clear_[360+i].deferred;
    assert(remaining==rt.deferred_clear_tiles_);
    auto read=[&](unsigned i){return rt.tile_clear_[i];};
    unsigned cursor=360, count=0;
    while(cursor<368) {
      auto [first,end]=NextDeferredClearRun(cursor,368,read);
      if(first==end) break;
      assert(first>=cursor && end<=368);
      for(unsigned i=cursor;i<first;++i) assert(!read(i).deferred);
      for(unsigned i=first;i<end;++i){
        assert(read(i).deferred && read(i).lo==read(first).lo); ++count;
      }
      cursor=end;
    }
    assert(count==remaining);
    // Authority failure must invalidate knowledge without forgetting already
    // issued pending logical writes.
    auto prior=rt.tile_clear_;
    rt.ForgetTileClearKnowledge();
    assert(rt.deferred_clear_tiles_==remaining);
    for(unsigned i=360;i<368;++i) {
      assert(!rt.tile_clear_[i].uniform);
      assert(rt.tile_clear_[i].deferred==prior[i].deferred);
      if(prior[i].deferred) {
        assert(rt.tile_clear_[i].lo==prior[i].lo);
        assert(rt.tile_clear_[i].hi==prior[i].hi);
      } else {
        assert(!rt.tile_clear_[i].lo && !rt.tile_clear_[i].hi);
      }
    }
    // Cancellation by pack or overwrite leaves no pending stale word.
    rt.SetTileClear(360,368,true,0,0);
    assert(rt.deferred_clear_tiles_==0);
    auto [start,end]=NextDeferredClearRun(360,368,read);
    assert(start==368 && end==368);
  }
}
"""
with tempfile.TemporaryDirectory() as tmp:
    exe = Path(tmp) / "deferred_clear"
    subprocess.run(["clang++", "-std=c++17", "-O2", "-x", "c++", "-", "-o", exe],
                   input=code, text=True, check=True)
    subprocess.run([exe], check=True)
print("Deferred depth clear run bounds and overwrite cancellation tests passed")
