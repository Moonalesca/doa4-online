"""Physical tile/sample bijection and actual planner handoff authority model."""
from pathlib import Path
import subprocess,tempfile
sdk=Path(__file__).resolve().parents[2]/"out/sdk-source/rexglue-sdk"
auth=(sdk/"include/rex/graphics/metal/metal_edram_authority.h").read_text()
tracker=auth[auth.index("class MetalEdramAuthorityTracker {"):auth.index("}  // namespace metal")]
rt=(sdk/"src/gpu/xenos/metal/metal_render_target_cache.mm").read_text()
pack=rt[rt.index("static constexpr bool CanonicalPackCoversWholeTiles("):rt.index("bool MetalRenderTargetCache::EncodeCanonicalAuthorityOperation(")]
for clause in ("operations.size() == 2u && materialize_first == 1u", "TryDirectCanonicalColorHandoff(cb, operations[0],operations[1])", "materialize_first+1u!=operations.size()", "op.start_tiles<previous", "largest<128u", "MetalSelectTwoSourceIntersections(two_source_records_,dk.key,mat.start_tiles,mat.end_tiles)", "i!=selected&&!EncodeCanonicalAuthorityOperation", "canonical_authority_.MarkAttachment(mat.attachment,first,end", "remainder(mat.start_tiles,first,pre_uniform)"):
    assert "".join(clause.split()) in "".join(rt.split()),clause
code=r'''
#include <algorithm>
#include <array>
#include <cassert>
#include <cstdint>
#include <cstdio>
#include <vector>
namespace rex::xenos {constexpr uint32_t kEDRAMTileCount=2048;}
namespace xenos=rex::xenos;
'''+tracker+pack+r'''
int main(){
 using T=MetalEdramAuthorityTracker;const uint64_t a=1,b=2,unrelated=3;
 for(uint32_t first:{0u,3u,16u}){
  uint32_t end=first==3u?713u:720u; T tracker;
  tracker.MarkCanonical(0,736,1);tracker.MarkAttachment(a,first,end,2);
  tracker.MarkAttachment(unrelated,720,736,3);
  auto ops=tracker.SynchronizeAttachment(b,first,end,4);
  assert(ops.size()==2&&ops[0].kind==T::SyncKind::kPackToCanonical&&ops[0].attachment==a);
  assert(ops[1].kind==T::SyncKind::kMaterializeFromCanonical&&ops[1].attachment==b);
  assert(ops[0].start_tiles==first&&ops[1].start_tiles==first&&ops[0].end_tiles==end&&ops[1].end_tiles==end);
  // The planner publishes exactly this optimistic state. On refusal the
  // original operations are still available; on direct transfer success the
  // destination becomes authoritative, so no stale canonical bytes are read.
  for(uint32_t t=first;t<end;++t)assert(tracker.tile(t).location==T::Location::kCanonical&&tracker.tile(t).clean_attachment==b);
  auto fallback=tracker;assert(fallback.SynchronizeCanonical(first,end,5).empty());
  tracker.MarkAttachment(b,first,end,5);
  assert(tracker.SynchronizeAttachment(b,first,end,6).empty());
  auto raw=tracker.SynchronizeCanonical(first,end,7);
  assert(raw.size()==1&&raw[0].kind==T::SyncKind::kPackToCanonical&&raw[0].attachment==b);
  assert(raw[0].start_tiles==first&&raw[0].end_tiles==end);
  for(uint32_t t=720;t<736;++t)assert(tracker.tile(t).authority_attachment==unrelated);
  // Mixed-owner inputs generate more than one pack, so the single-pair
  // fast path refuses and the exact planner path remains unmodified.
  T mixed;mixed.MarkAttachment(a,first,first+8,1);mixed.MarkAttachment(unrelated,first+8,end,2);
  assert(mixed.SynchronizeAttachment(b,first,end,3).size()==3);
 }
 // Actual combat mixed-owner group: only the direct depth interval hands
 // off; the separately packed padding remains canonical and clean.
 {T t;t.MarkAttachment(a,736,1440,1);t.MarkAttachment(unrelated,1440,1472,2);
  auto ops=t.SynchronizeAttachment(b,736,1472,3);
  assert(ops.size()==3&&ops[0].attachment==a&&ops[0].start_tiles==736&&ops[0].end_tiles==1440);
  assert(ops[1].attachment==unrelated&&ops[1].start_tiles==1440&&ops[1].end_tiles==1472);
  assert(ops[2].attachment==b&&ops[2].start_tiles==736&&ops[2].end_tiles==1472);
  t.MarkAttachment(b,736,1440,4);
  for(uint32_t j=1440;j<1472;++j)assert(t.tile(j).location==T::Location::kCanonical&&t.tile(j).clean_attachment==b);
  const auto reads=t.SynchronizeCanonical(736,1472,5);
  assert(reads.size()==1&&reads[0].attachment==b&&reads[0].start_tiles==736&&reads[0].end_tiles==1440);
 }
 // Actual menu partial materialization: raw canonical uniform prefix is
 // not reclassified as dirty or canceled when its suffix hands off.
 {T t;t.MarkCanonical(736,808,1);t.MarkAttachment(a,808,1152,2);
  auto ops=t.SynchronizeAttachment(b,736,1152,3);assert(ops.size()==2);
  assert(ops[0].start_tiles==808&&ops[0].end_tiles==1152&&ops[1].start_tiles==736&&ops[1].end_tiles==1152);
  t.MarkAttachment(b,808,1152,4);
  for(uint32_t j=736;j<808;++j)assert(t.tile(j).location==T::Location::kCanonical&&t.tile(j).clean_attachment==b);
  auto reads=t.SynchronizeCanonical(736,1152,5);assert(reads.size()==1&&reads[0].start_tiles==808&&reads[0].end_tiles==1152);
 }
 uint64_t checked=0;
 for(uint32_t dst_ms:{0u,1u}){
  uint32_t src_ms=dst_ms^1u,dp=dst_ms?8u:16u,sp=src_ms?8u:16u;
  assert(CanonicalPackCoversWholeTiles(0,dp,0,720,dp*240,2160,240,48u>>dst_ms));
  assert(CanonicalPackCoversWholeTiles(0,sp,0,720,sp*240,2160,240,48u>>src_ms));
  for(uint32_t tile:{0u,7u,8u,15u,16u,719u}){
   std::array<bool,240*48> visited{};
   for(uint32_t y=0;y<(48u>>dst_ms);++y)for(uint32_t x=0;x<240;++x)for(uint32_t sample=0;sample<(1u<<dst_ms);++sample){
    uint32_t dy=(tile/dp)*(48u>>dst_ms)+y,dx=(tile%dp)*240+x;
    uint32_t raw_y=(dy<<dst_ms)+(dst_ms?(sample^1u):0u);
    uint32_t dst_tile=raw_y/48u*dp+dx/240u;
    uint32_t src_raw_y=(dst_tile/sp)*48u+raw_y%48u;
    uint32_t sx=(dst_tile%sp)*240u+dx%240u,sy=src_raw_y>>src_ms;
    uint32_t sm=src_ms?((src_raw_y&1u)^1u):0u;
    uint32_t sr=(sy<<src_ms)+(src_ms?(sm^1u):0u);
    uint32_t src_tile=sr/48u*sp+sx/240u;
    assert(src_tile==dst_tile&&dst_tile==tile);
    uint32_t word=(sr%48u)*240u+sx%240u;
    assert(word==raw_y%48u*240u+dx%240u&&!visited[word]);visited[word]=true;++checked;
   }
   for(bool v:visited)assert(v);
  }
 }
 // The D24S8 decode/encode raw roundtrip used by the separate depth handoff
 // is invertible for every 24-bit code, including the 0.5 split and max.
 for(uint32_t d=0;d<=0xffffffu;++d){float v=float(d+(d>>23))*(1.0f/16777216.0f);uint32_t t=uint32_t(v*16777216.0f);assert(((t>8388608u?t-1u:t)&0xffffffu)==d);}
 printf("direct handoff: planner fallback/authority/guards and %llu representative full-tile sample mappings; all D24 codes roundtrip\n",(unsigned long long)checked);
}
'''
with tempfile.TemporaryDirectory() as tmp:
    exe=Path(tmp)/"authority-handoff"
    subprocess.run(["clang++","-std=c++17","-O2","-x","c++","-","-o",exe],input=code,text=True,check=True)
    subprocess.run([exe],check=True)
