#!/usr/bin/env python3
"""CPU-only proof/key test for the narrow Seaside Beach reflection variant."""
from pathlib import Path
import tempfile, subprocess
sdk=Path(__file__).resolve().parents[2]/"out/sdk-source/rexglue-sdk"
inc=sdk/"include/rex/graphics/metal"
cp=(sdk/"src/gpu/xenos/metal/metal_command_processor.mm").read_text()
dx=(sdk/"src/gpu/xenos/pipeline/shader/dxbc_translator.cpp").read_text()
pc=(sdk/"src/gpu/xenos/metal/metal_pipeline_cache.mm").read_text()
assert "Doa4BeachProjectionEligible(proof)" in cp
assert "XE_METAL_FORCE_FLOAT" in cp[cp.index("const metal::Doa4BeachProjectionInputs proof"):cp.index("const bool admitted = metal::Doa4BeachProjectionEligible")]
assert "shader_modification.pixel.rt0_blend_a_factor_for_premult)))" in dx
assert "kLinearNoPerspectiveCentroid" in dx
assert "key_bytes.pad |= 0x08000000u" in pc and "identity.present |= 0x00800000u" in pc
assert "Doa4BeachSnormCorrectionEligible(" in cp and "if (apply) published=0;" in cp
assert "texture_integer_scale_bits[10]" in cp
abi=(sdk/"include/rex/graphics/texture_sign.h").read_text()
producer=(sdk/"include/rex/graphics/texture_integer_scale.h").read_text()
legacy=(sdk/"src/gpu/xenos/pipeline/shader/dxbc_translator_fetch.cpp").read_text()
assert "kIntegerScaleBitsPerComponent = 6" in abi
assert "kIntegerScaleNormalizedBit = UINT32_C(1) << 24" in abi
assert "scale_bits |= component_scale << (i * texture_util::kIntegerScaleBitsPerComponent)" in producer
assert "dxbc::Src::LU(5), dxbc::Src::LU(0, 5, 10, 15)" in legacy
code=r"""
#include "doa4_beach_projection.h"
#include "metal_alpha_nomask.h"
#include <cassert>
using namespace rex::graphics::metal;
int main() {
  Doa4BeachProjectionInputs p{true,kDoa4BeachWaterVS,kDoa4BeachWaterPS,
    0x3f800000,0x3f000000,0xf,0xf,UINT32_MAX,1,true,true,true,true,false,false};
  assert(Doa4BeachProjectionEligible(p));
  static_assert(kDoa4BeachSnormPacked==0x010005D7u);
  static_assert(Doa4BeachLegacyIntegerMultiplier(kDoa4BeachSnormPacked,0)==127u);
  static_assert(Doa4BeachLegacyIntegerMultiplier(kDoa4BeachSnormPacked,1)==32767u);
  assert(Doa4BeachSnormCorrectionEligible(kDoa4BeachWaterVS,kDoa4BeachWaterPS,
                                        true,false,kDoa4BeachSnormPacked,kDoa4BeachSnormPacked));
  for(unsigned i=0;i<6;++i) {
    assert(!Doa4BeachSnormCorrectionEligible(kDoa4BeachWaterVS^(i==0),
        kDoa4BeachWaterPS^(i==1),i!=2,i==3,
        kDoa4BeachSnormPacked^(i==4),kDoa4BeachSnormPacked^(i==5)));
  }
  // Two's-complement byte64 is approximately 0.5 as already returned by
  // RG8Snorm, never 64 or thousands. Source range 37..89 stays normalized.
  for(unsigned n=37;n<=89;++n) {
    const float signed_sample=float(n)/127.0f;
    assert(signed_sample>=0.29f && signed_sample<=0.701f);
    assert(signed_sample*32767.0f>9000.0f);
  }
  for (unsigned i=0;i<32;++i) {
    auto q=p;q.alpha_key=i;
    assert(Doa4BeachProjectionEligible(q)==(i==1));
    assert(IsDoa4BeachProjectionKey(kDoa4BeachWaterPS,i)==(i==24));
    assert(!IsDoa4BeachProjectionKey(kDoa4BeachWaterPS^1,i));
    assert(IsDoa4BeachUVProbeKey(kDoa4BeachWaterPS,i)==(i==25));
    assert(IsDoa4BeachCoverageKey(kDoa4BeachWaterPS,i)==(i==26));
    assert(!IsDoa4BeachUVProbeKey(kDoa4BeachWaterPS^1,i));
    assert(!IsDoa4BeachCoverageKey(kDoa4BeachWaterPS^1,i));
    if (i>=24) assert(!IsMetalStaticAlphaNoMaskKey(i));
  }
  for(unsigned i=0;i<16;++i)
    assert(Doa4BeachReflectionInvalid(float(i&1),float(i&2),float(i&4),float(i&8))==(i==0));
  assert(!Doa4BeachReflectionInvalid(0,0,0,1.0f/255.0f));
  assert(!Doa4BeachReflectionInvalid(1.0f/255.0f,0,0,0));
  for(unsigned i=0;i<16;++i) {
    auto q=p;
    switch(i) {
      case 0:q.enabled=false;break;case 1:q.vs^=1;break;case 2:q.ps^=1;break;
      case 3:q.c254x^=1;break;case 4:q.c255y^=1;break;
      case 5:q.interpolator_mask &=~2u;break;case 6:q.vs_writes&=~2u;break;
      case 7:q.param_gen=1;break;case 8:q.alpha_key=6;break;
      case 9:q.ordinary_raster=false;break;case 10:q.clip_xy_not_divided=false;break;
      case 11:q.clip_w_not_reciprocal=false;break;case 12:q.texture_shape=false;break;
      case 13:q.force_float=true;break;case 14:q.dynamic_ps=true;break;
      case 15:q.c255y=0x7fc00000;break;
    }
    assert(!Doa4BeachProjectionEligible(q));
  }
}
"""
with tempfile.TemporaryDirectory() as tmp:
    exe=Path(tmp)/"beach"
    subprocess.run(["clang++","-std=c++17","-I",str(inc),"-x","c++","-","-o",str(exe)],
                   input=code,text=True,check=True)
    subprocess.run([str(exe)],check=True)
print("Beach reflection: exact hashes/constant bits, all rejection gates and disjoint key passed")
