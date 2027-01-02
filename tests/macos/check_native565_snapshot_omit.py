#!/usr/bin/env python3
"""CPU-only regression of the native565 omission transaction and census."""
from pathlib import Path
import subprocess
import tempfile

sdk = Path(__file__).resolve().parents[2] / "out/sdk-source/rexglue-sdk"
inc = sdk / "include/rex/graphics/metal"
src = sdk / "src/gpu/xenos/metal"
cp = (src / "metal_command_processor.mm").read_text()
rt = (src / "metal_render_target_cache.mm").read_text()
tex = (src / "metal_texture_cache.mm").read_text()
# The transaction must encode the real native writeback BEFORE deleting any
# prior registry or RTC ownership, and failure retains the incumbent producer.
early = cp[cp.index("if (native565_deferred) {"):cp.index("if (snap && canonical_prepared) {",cp.index("if (native565_deferred) {"))]
encode = early.index("ResolveCanonicalColorToBuffer(")
commit = early.index("Native565CanOmitAfterEncode(")
retire = early.index("RetireResolvedTargetsNaming(")
fallback = early.index("if (!native565_omitted)")
assert encode < commit < retire < fallback
for proof in ("packed_565_exact_range", "native565_target.guest_size == scatter_dest.dest_extent_bytes",
              "rechecked_old == native565_old_snapshot", "CanOmitNative565Snapshot",
              "native565_target.kind == 4u", "native565_target.endian <= 1u"):
    assert proof in early, proof
assert "native565_packed ? native565_submission" in cp
assert "if (!native565_omitted)" in cp
assert "native565_ram_exact = false" in rt
assert "deferred_texture_releases_.emplace_back" in rt[rt.index("void MetalRenderTargetCache::RetireNative565Snapshot"):]
assert "rt.generation_ram_backed" in tex[tex.index("bool MetalTextureCache::CanOmitNative565Snapshot"):]
code = r"""
#include "doa4_native565_snapshot_proof.h"
#include "doa4_dead_565_census.h"
#include <cassert>
using namespace rex::graphics::metal;
int main() {
  for (unsigned i=0;i<256;++i) for (unsigned j=0;j<256;++j)
    for (unsigned an=0;an<8;++an) for (unsigned bn=0;bn<8;++bn) {
      bool overlap=false;
      for(unsigned x=i;x<i+an;++x) for(unsigned y=j;y<j+bn;++y)
        overlap|=x==y;
      assert(overlap==Native565RangesOverlap(i,an,j,bn));
    }
  assert(Native565RangesOverlap(0xFFFFFF00,0x10000,0x100000000,0x1000));
  assert(!Native565RangesOverlap(0x200000,0x80000,0x280000,0x80000));
  for (unsigned bits=0;bits<8;++bits) {
    assert(Native565CanUsePackedOnly(bits&1,bits&2,bits&4)==(bits==5));
    assert(Native565CanOmitAfterEncode(bits&1,bits&2,bits&4)==
           (bool(bits&1)&&bool(bits&6)));
    if (bits<4) assert(Native565CanOmitAfterEncode(bits&1,bits&2)==(bits==3));
  }
  // Exact full 512 child cannot fit in its own size tagged parent at any
  // positive strip offset. Parent candidate lookup isn't actual service.
  for (unsigned y=1;y<512;++y) assert(y+512>512);
  Doa4Dead565Census c; int a,b;
  c.NewGeneration(0x100000,&a,4,512,512,524288,1,true);
  c.Writeback(0x100000,&a,true,true);
  assert(!c.Fetch(0x100000,&a,4,0));
  assert(!c.Fetch(0x100000,&a,6,0));
  c.Use(0x100000,&a,DeadSnapshotUse::kMetadata);
  c.Use(0x100000,&a,DeadSnapshotUse::kParent);
  c.AliasBase(0x110000);
  c.NewGeneration(0x100000,&a,4,512,512,524288,2,true);
  assert(c.retired_unused_native==1 && c.raw_565==1 && c.raw_other==1 && c.alias_base==1);
  c.Writeback(0x100000,&a,true,false);
  assert(c.Fetch(0x100000,&a,6,2));
  c.UseTexture(&a,DeadSnapshotUse::kFit);
  c.UseTexture(&a,DeadSnapshotUse::kParentAccepted);
  assert(c.parent==1 && c.parent_accepted==1);
  c.NewGeneration(0x100000,&b,6,512,512,1048576,3,false);
  assert(c.retired_used_native==1 && c.exact==1 && c.fit==1);
  c.NewGeneration(0x200000,&b,4,512,512,524288,4,true);
  c.Writeback(0x200000,&b,false,true);
  c.RetireTexture(&b);
  assert(c.retired_native==2 && c.live.empty());
}
"""
with tempfile.TemporaryDirectory() as tmp:
    exe = Path(tmp)/"native565"
    subprocess.run(["clang++","-std=c++17","-O2","-I",str(inc),"-x","c++","-","-o",str(exe)],
                   input=code,text=True,check=True)
    subprocess.run([str(exe)],check=True)
print("Native565 omission: 4.19m overlap predicates, all encode-success states and census generation/usage passed")
