"""Production authority/metadata model for optional lazy second-column color clear."""
from pathlib import Path
import subprocess,tempfile
sdk=Path(__file__).resolve().parents[2]/"out/sdk-source/rexglue-sdk"
rt=(sdk/"src/gpu/xenos/metal/metal_render_target_cache.mm").read_text()
cp=(sdk/"src/gpu/xenos/metal/metal_command_processor.mm").read_text()
auth=(sdk/"include/rex/graphics/metal/metal_edram_authority.h").read_text()
tracker=auth[auth.index("class MetalEdramAuthorityTracker {"):auth.index("}  // namespace metal")]
setter=rt[rt.index("void MetalRenderTargetCache::SetTileClear("):rt.index("bool MetalRenderTargetCache::HasDeferredCanonicalClear(")]
classifier=rt[rt.index("bool MetalRenderTargetCache::HasDeferredSceneColorClear("):rt.index("// Native clear is exact only")]
planner=rt[rt.index("template <typename TileReader>\nstatic std::pair<uint32_t,uint32_t> NextDeferredClearRun"):rt.index("bool MetalRenderTargetCache::FlushDeferredCanonicalClears(")]
pack=rt[rt.index("static constexpr bool CanonicalPackCoversWholeTiles("):rt.index("bool MetalRenderTargetCache::EncodeCanonicalAuthorityOperation(")]
shape_start=rt.index("bool MetalRenderTargetCache::GetDeferredSceneColorClearValue(")
native_start=rt.index("bool MetalRenderTargetCache::TryMaterializeDeferredSceneColor(",shape_start)
shape=rt[shape_start:native_start]
native=rt[native_start:rt.index("// Next coalescible physical clear run",native_start)]
for term in ("start_tiles != 0u", "end_tiles != 720u", "key.GetPitchTiles() != 16u", "texture.width != 3840u", "texture.height != 2160u", "tc.deferred != 2u", "tc.lo != clear || tc.hi != clear"):
    assert term in shape,term
# Both the standalone materializer and fused descriptor share this same
# shape/word proof. Check linkage and the materializer's encoder failure gate.
assert "GetDeferredSceneColorClearValue(render_target, start_tiles, end_tiles," in native
assert "if (!encoder) return false;" in native
prepare=rt[rt.index("bool MetalRenderTargetCache::PrepareCurrentRasterViews("):rt.index("bool MetalRenderTargetCache::PrepareCanonicalEdramForReadback(")]
assert "GetDeferredSceneColorClearValue(render_target, start_tiles," in prepare
for term in ("second_scene_column && padded_scene", "clear_lo == clear_hi", "rows * span_pitch == 720u", "tile_clear_[tile].deferred = 2u", "HasDeferredSceneColorClear(start_tiles, end_tiles)"):
    assert term in rt,term
assert "resolve_info.copy_dest_base - 0x14000u, 640u" in cp
code=r'''
#include <algorithm>
#include <array>
#include <cassert>
#include <cstdint>
#include <cstdio>
#include <utility>
#include <vector>
namespace rex::xenos {constexpr uint32_t kEDRAMTileCount=2048;}
namespace xenos=rex::xenos;
struct TileClear {uint32_t lo=0,hi=0;uint8_t uniform=0,deferred=0;};
struct MetalRenderTargetCache {
 std::array<TileClear,2048> tile_clear_{};uint32_t deferred_clear_tiles_=0;
 void SetTileClear(uint32_t,uint32_t,bool,uint32_t,uint32_t);
 void ForgetTileClearKnowledge();
 bool HasDeferredSceneColorClear(uint32_t,uint32_t) const;
};
'''+tracker+setter+classifier+planner+pack+r'''
int main(){
 using T=MetalEdramAuthorityTracker;constexpr uint64_t ms=1,alias=2;
 for(uint32_t word:{0u,0x7e31df21u,0xffffffffu,0x01927fe4u}){
  T a;MetalRenderTargetCache r;
  a.MarkAttachment(ms,0,736,1);
  r.SetTileClear(0,720,true,word,word);
  for(uint32_t t=0;t<720;++t){r.tile_clear_[t].deferred=2;++r.deferred_clear_tiles_;}
  a.MarkCanonical(0,720,2);
  assert(r.HasDeferredSceneColorClear(0,720)&&!r.HasDeferredSceneColorClear(720,736));
  for(uint32_t t=720;t<736;++t)assert(a.tile(t).authority_attachment==ms&&!r.tile_clear_[t].deferred);
  auto ops=a.SynchronizeAttachment(alias,0,720,3);
  assert(ops.size()==1&&ops[0].kind==T::SyncKind::kMaterializeFromCanonical&&ops[0].attachment==alias&&ops[0].start_tiles==0&&ops[0].end_tiles==720);
  // Native 1x materialization leaves canonical authority and the pending raw
  // words intact; any direct canonical reader can still publish the clear.
  assert(a.SynchronizeCanonical(0,720,4).empty());
  auto [first,end]=NextDeferredClearRun(0,736,[&](uint32_t i){return r.tile_clear_[i];});
  assert(first==0&&end==720);
  assert(CanonicalPackCoversWholeTiles(0,16,0,720,3840,2160,240,48));
  assert(!CanonicalPackCoversWholeTiles(0,16,0,721,3840,2160,240,48));
  assert(CanonicalPackCoversWholeTiles(0,8,0,720,1920,2208,240,24));
  // Once the alias draws, the old logical clear may be replaced only by a
  // complete successful pack. Before that, metadata survives failure.
  a.MarkAttachment(alias,0,720,5);
  auto packops=a.SynchronizeCanonical(0,720,6);
  assert(packops.size()==1&&packops[0].kind==T::SyncKind::kPackToCanonical&&packops[0].attachment==alias);
  auto failed=r;failed.ForgetTileClearKnowledge();a.ResetUnknown();
  assert(failed.deferred_clear_tiles_==720);
  for(uint32_t t=0;t<720;++t)assert(failed.tile_clear_[t].deferred==2&&!failed.tile_clear_[t].uniform&&failed.tile_clear_[t].lo==word);
  r.SetTileClear(0,720,false,0,0);assert(r.deferred_clear_tiles_==0);
  // A partial overwrite cancels exactly its tile range; mixed neighboring
  // deferred depth/color words coalesce only when raw values match.
  failed.SetTileClear(208,512,false,0,0);assert(failed.deferred_clear_tiles_==416);
  failed.tile_clear_[720]={word,word,1,1};++failed.deferred_clear_tiles_;
  auto [f1,e1]=NextDeferredClearRun(0,736,[&](uint32_t i){return failed.tile_clear_[i];});
  auto [f2,e2]=NextDeferredClearRun(e1,736,[&](uint32_t i){return failed.tile_clear_[i];});
  assert(f1==0&&e1==208&&f2==512&&e2==721);
  assert(!failed.HasDeferredSceneColorClear(720,736));
 }
 printf("lazy scene color: 4 raw words, exact 720-tile alias and 16-tile padding authority, failed/partial pack persistence verified\n");
}
'''
with tempfile.TemporaryDirectory() as tmp:
    exe=Path(tmp)/"lazy-scene-color"
    subprocess.run(["clang++","-std=c++17","-O2","-x","c++","-","-o",exe],input=code,text=True,check=True)
    subprocess.run([exe],check=True)
