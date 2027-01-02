#!/usr/bin/env python3
from pathlib import Path
import subprocess
import tempfile
root=Path(__file__).resolve().parents[2]
sdk=root/"out/sdk-source/rexglue-sdk"
p=sdk/"include/rex/graphics/metal"
cp=(sdk/"src/gpu/xenos/metal/metal_command_processor.mm").read_text()
rt=(sdk/"src/gpu/xenos/metal/metal_render_target_cache.mm").read_text()
assert "Doa4SceneEncoderMayReuse(" in cp
assert "BeginFrameEncoder(bounded_scene_draw)" in cp
assert "encoder_bounded_scene_load_=false;" in cp
assert "pass.renderTargetHeight=metal::kDoa4SceneStripActiveHeight;" in cp
assert "pass.colorAttachments[0].loadAction==MTLLoadActionLoad" in cp
assert "pass.depthAttachment.loadAction==MTLLoadActionLoad" in cp
assert "pass.stencilAttachment.loadAction==MTLLoadActionLoad" in cp
assert "d.base_tiles==736u && c.base_tiles==0u" in rt
code=r"""
#include "doa4_bounded_scene_pass.h"
#include <cassert>
#include <cstdint>
using namespace rex::graphics::metal;
int main() {
  for(unsigned y=0;y<2048;++y)for(unsigned h=0;h<2048;++h) {
    assert(Doa4SceneScissorFits(y,h,3)==(h&&y+h<=720));
    assert(!Doa4SceneScissorFits(y,h,1));
  }
  assert(!Doa4SceneScissorFits(UINT32_MAX,UINT32_MAX,3));
  for(unsigned mask=0;mask<8;++mask) {
    bool same=mask&1,bounded=mask&2,fits=mask&4;
    assert(Doa4SceneEncoderMayReuse(same,bounded,fits)==(same&&(!bounded||fits)));
  }
}
"""
with tempfile.TemporaryDirectory() as tmp:
    exe=Path(tmp)/"bounded_scene"
    subprocess.run(["clang++","-std=c++17","-O2","-I",str(p),"-x","c++","-","-o",str(exe)],
                   input=code,text=True,check=True)
    subprocess.run([str(exe)],check=True)
print("Bounded scene: 4.19m scissor bounds and all reuse/reopen transitions passed")
