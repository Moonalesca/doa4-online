"""Exercise the production padding guard and tile tracker without Metal."""
from pathlib import Path
import subprocess
import tempfile

sdk = Path(__file__).resolve().parents[2] / "out/sdk-source/rexglue-sdk"
cache = (sdk / "src/gpu/xenos/metal/metal_render_target_cache.mm").read_text()
header = (sdk / "include/rex/graphics/metal/metal_edram_authority.h").read_text()
tracker = header[header.index("class MetalEdramAuthorityTracker {"):]
tracker = tracker[:tracker.index("\n};") + 3]
guard = cache[cache.index("static bool ScenePaddingBacked("):cache.index(
    "bool MetalRenderTargetCache::PerformAttachmentColorResolveClear(")]
invalidate = cache.split("if (used_native_clear) {", 1)[1].split("++strip_native_clears_;", 1)[0]
code = """
#include <algorithm>
#include <array>
#include <cassert>
#include <cstdint>
#include <vector>
namespace xenos { constexpr uint32_t kEDRAMTileCount = 2048; }
""" + tracker + guard + """
int main() {
  using T = MetalEdramAuthorityTracker;
  constexpr uint64_t attachment = 1;
  for (unsigned samples : {1u,2u}) {
    const unsigned first=360*samples, end=368*samples, padding=end-first;
    for (unsigned t=first;t<end;++t) {
      T tr;
      tr.MarkCanonical(first,t,1);
      tr.MarkCanonical(t+1,end,1);
      assert(!ScenePaddingBacked(tr,attachment,samples));
      tr.MarkAttachment(attachment,t,t+1,2);
      assert(!ScenePaddingBacked(tr,attachment,samples));
      tr.MarkAttachment(2,t,t+1,3);
      assert(ScenePaddingBacked(tr,attachment,samples));
    }
    // All combinations of canonical copies and another texture's dirty tiles.
    for (unsigned mask=0;mask<(1u<<padding);++mask) {
      T canonical_authority_;
      auto& tr=canonical_authority_;
      uint64_t canonical_authority_order_=10;
      tr.MarkCanonical(first,end+1,1);
      tr.SynchronizeAttachment(attachment,first,end+1,2);
      for(unsigned i=0;i<padding;++i)
        if(mask & (1u<<i)) tr.MarkAttachment(2,first+i,first+i+1,3);
      assert(ScenePaddingBacked(tr,attachment,samples));
      tr.MarkAttachment(attachment,0,first,4);
  """ + invalidate + """
      assert(tr.tile(end).clean_attachment==attachment);
      assert(tr.tile(first-1).authority_attachment==attachment);
      for(unsigned i=0;i<padding;++i){
        auto& state=tr.tile(i+first);
        assert(state.clean_attachment!=attachment);
        assert(state.authority_attachment==((mask & (1u<<i)) ? 2 : 0));
      }
      unsigned restored=0;
      for(auto op:tr.SynchronizeAttachment(attachment,first,end,100)){
        if(op.kind==T::SyncKind::kMaterializeFromCanonical)
          restored+=op.end_tiles-op.start_tiles;
      }
      assert(restored==padding);
    }
  }
  // Exercise every subset of the sixteen MSAA padding tiles. Only a
  // single run can be packed without touching unrelated owners.
  for (unsigned mask=0;mask<65536;++mask) {
    T tr;
    tr.MarkAttachment(2,719,737,1);
    unsigned runs=0, owned=0;
    for(unsigned i=0;i<16;++i) if(mask & (1u<<i)) {
      tr.MarkAttachment(attachment,720+i,721+i,2);
      ++owned;
      if(!i || !(mask & (1u<<(i-1)))) ++runs;
    }
    unsigned first,end;
    assert(ScenePaddingRun(tr,attachment,2,first,end)==(runs==1));
    if(runs!=1) continue;
    assert(first>=720 && end<=736 && end-first==owned);
    assert(!ScenePaddingBacked(tr,attachment,2));
    auto ops=tr.SynchronizeCanonical(first,end,3);
    assert(ops.size()==1 && ops[0].attachment==attachment);
    assert(ops[0].start_tiles==first && ops[0].end_tiles==end);
    assert(ScenePaddingBacked(tr,attachment,2));
    for(unsigned t=719;t<=736;++t)
      if(t<first || t>=end) assert(tr.tile(t).authority_attachment==2);
  }
  for(unsigned t=720;t<736;++t) {
    T tr;
    tr.MarkAttachment(attachment,720,t,1);
    tr.MarkAttachment(attachment,t+1,736,1);
    unsigned first,end;
    assert(!ScenePaddingRun(tr,attachment,2,first,end));
    tr.MarkCanonical(t,t+1,2);
    assert(ScenePaddingRun(tr,attachment,2,first,end)==(t==720 || t==735));
  }
  // The 1x scene has eight padding tiles. Exhaustively test runs and
  // unknown ownership without touching its 360 useful tiles or neighbors.
  for (unsigned mask=0;mask<256;++mask) {
    T tr;
    tr.MarkAttachment(2,359,369,1);
    unsigned runs=0, owned=0;
    for(unsigned i=0;i<8;++i) if(mask & (1u<<i)) {
      tr.MarkAttachment(attachment,360+i,361+i,2);
      ++owned;
      if(!i || !(mask & (1u<<(i-1)))) ++runs;
    }
    unsigned first,end;
    assert(ScenePaddingRun(tr,attachment,1,first,end)==(runs==1));
    if(runs!=1) continue;
    assert(first>=360 && end<=368 && end-first==owned);
    auto ops=tr.SynchronizeCanonical(first,end,3);
    assert(ops.size()==1 && ops[0].attachment==attachment);
    assert(ScenePaddingBacked(tr,attachment,1));
    assert(tr.tile(359).authority_attachment==2 && tr.tile(368).authority_attachment==2);
  }
  for(unsigned hole=360;hole<368;++hole) {
    T tr;
    tr.MarkAttachment(attachment,360,hole,1);
    tr.MarkAttachment(attachment,hole+1,368,1);
    unsigned first,end;
    assert(!ScenePaddingRun(tr,attachment,1,first,end));
    tr.MarkCanonical(hole,hole+1,2);
    assert(ScenePaddingRun(tr,attachment,1,first,end)==(hole==360 || hole==367));
  }
  // Compare batched updates with row-at-a-time updates, including neighbors.
  for(unsigned pitch : {8u,16u}) {
    T rows, batch;
    for(unsigned i=0;i<45;++i) rows.MarkCanonical(i*pitch,(i+1)*pitch,i+1);
    batch.MarkCanonical(0,45*pitch,1);
    for(unsigned i=0;i<2048;++i)
      assert(rows.tile(i).location==batch.tile(i).location);
  }
}
"""
with tempfile.TemporaryDirectory() as tmp:
    exe = Path(tmp) / "strip"
    subprocess.run(["clang++", "-std=c++17", "-O2", "-x", "c++", "-", "-o", exe],
                   input=code, text=True, check=True)
    subprocess.run([exe], check=True)
print("Strip padding ownership, restoration and batched span tests passed")
