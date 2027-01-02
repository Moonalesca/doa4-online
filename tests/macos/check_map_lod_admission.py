#!/usr/bin/env python3
"""Fail-closed exact single-mip map admission and durable proof-bit check."""
from pathlib import Path
import subprocess
import tempfile

root=Path(__file__).resolve().parents[2]
sdk=root/'out/sdk-source/rexglue-sdk'
cp=(sdk/'src/gpu/xenos/metal/metal_command_processor.mm').read_text()
shader=(sdk/'include/rex/graphics/metal/metal_shader.h').read_text()
cache=(sdk/'src/gpu/xenos/metal/metal_pipeline_cache.mm').read_text()
translator=(sdk/'src/gpu/xenos/pipeline/shader/dxbc_translator_fetch.cpp').read_text()
assert cp.index('map_lod_eligible_this_draw = eligible;') < cp.index('const auto finite_input_proof') < cp.index('// --- Bind. ---')
assert 'if (pattern->HasMapLod0() || pattern->HasPostLod0()) return;' in cache
assert 'pattern.ClearMapLod0();' in cache and 'pattern.ClearPostLod0();' in cache
assert 'if (post_lod0) identity.present |= 0x01000000u;' in cache
assert cp.index('post_lod_proven_mask=required;') < cp.index('const bool post_lod_route') < cp.index('// --- Bind. ---')
assert 'if (map_lod0) identity.present |= 0x02000000u;' in cache
assert '(uint32_t(p.info[i].zero_lod_bias) << 8)' in shader
assert 'use_computed_lod ? instr.attributes.aniso_filter' in translator
assert 'if (map_lod0 || post_lod0) {' in translator
assert 'else if (direct_gradients)' in translator
code=r'''
#include <cassert>
#include <limits>
#include "rex/graphics/metal/metal_map_lod_admission.h"
#include "rex/graphics/metal/metal_fetch_static_info.h"
using namespace rex::graphics::metal;
int main() {
  static_assert(sizeof(MetalFetchStaticInfo)==8);
  static_assert(!(kMetalFetchMapLod0 & (kMetalFetchZeroLodBias|kMetalFetchDimensionProofBits|
      kMetalFetchStaticUnscaled|kMetalFetchBoolWordTag)));
  for(unsigned f=0;f<kMetalFetchMapLod0;++f) assert((f|kMetalFetchMapLod0)!=f);
  MapLodTextureInfo t{512,512,1,1,1,40,true,true};
  MapLodSamplerInfo s{1,1,1,1,5,5,0,0,0.25f,true};
  assert(MapLodObservedTexture(t)); assert(MapLodObservedSampler(s));
  for(uint32_t i=0;i<6;++i) { auto q=t;
    switch(i){case 0:q.width++;break;case 1:q.height++;break;case 2:q.levels++;break;
      case 3:q.layers++;break;case 4:q.samples++;break;case 5:q.format=70;break;}
    assert(!MapLodObservedTexture(q));
  }
  {auto q=t;q.rgba8_or_565=false;assert(!MapLodObservedTexture(q));}
  {auto q=t;q.array2d=false;assert(!MapLodObservedTexture(q));}
  for(uint32_t i=0;i<7;++i) { auto q=s;
    switch(i){case 0:q.min_filter++;break;case 1:q.mag_filter--;break;
      case 2:q.mip_filter++;break;case 3:q.aniso++;break;case 4:q.addr_s++;break;
      case 5:q.addr_t--;break;case 6:q.border++;break;}
    assert(!MapLodObservedSampler(q));
  }
  {auto q=s;q.lod_min=0.125f;assert(!MapLodObservedSampler(q));}
  {auto q=s;q.lod_max=std::numeric_limits<float>::infinity();assert(!MapLodObservedSampler(q));}
  {auto q=s;q.lod_max=std::numeric_limits<float>::quiet_NaN();assert(!MapLodObservedSampler(q));}
  {auto q=s;q.valid=false;assert(!MapLodObservedSampler(q));}
  for(int i=-512;i<=511;++i) assert(MapLodObservedBias(i)==(i==-32||i==0));
  assert(IsDoa4MapLodShader(0x3A182AA6CA79D3E6ULL));
  assert(IsDoa4MapLodVertex(0x2721589F5BB02CD6ULL));
  assert(!IsDoa4MapLodVertex(0x3A182AA6CA79D3E6ULL));
  assert(!IsDoa4MapLodShader(0x957419AE534C19D6ULL));
  assert(!IsDoa4MapLodShader(0));
  static_assert(!(kMetalFetchPostLod0 & (kMetalFetchMapLod0|kMetalFetchZeroLodBias|
      kMetalFetchDimensionProofBits|kMetalFetchStaticUnscaled|kMetalFetchBoolWordTag)));
  constexpr uint64_t mix=0x03E3A300A4318F08ULL, blur=0x707AEA0C12A2332BULL;
  constexpr uint64_t copy=0x697E71D8E1360BA9ULL, exposure=0xDFA4E0829A1514EFULL;
  constexpr uint64_t small=0x80CF35E7C2F7C188ULL;
  assert(Doa4PostLodMask(mix)==7 && Doa4PostLodMask(blur)==1 && Doa4PostLodMask(0)==0);
  assert(IsDoa4PostLodVertex(mix,0x2721589F5BB02CD6ULL));
  assert(IsDoa4PostLodVertex(blur,0xB9DBDE27146CA776ULL));
  assert(IsDoa4PostLodVertex(copy,0x84E84A34660A2FD1ULL));
  assert(!IsDoa4PostLodVertex(blur,0x2721589F5BB02CD6ULL));
  assert(!IsDoa4PostLodVertex(copy,0xB9DBDE27146CA776ULL));
  assert(PostLodObservedTexture(mix,0,false,t));
  assert(PostLodObservedTexture(mix,1,true,t));
  assert(!PostLodObservedTexture(mix,2,true,t));
  MapLodTextureInfo noise{32,32,1,1,1,70,true,true};
  assert(PostLodObservedTexture(mix,2,false,noise));
  assert(!PostLodObservedTexture(mix,2,true,noise));
  noise.format=72; noise.rgba8_or_565=false;
  assert(PostLodObservedTexture(mix,2,true,noise));
  noise.levels=2; assert(!PostLodObservedTexture(mix,2,true,noise));
  MapLodTextureInfo scene{3840,2160,1,1,1,70,true,true};
  MapLodTextureInfo signed_scene{1280,720,1,1,1,72,false,true};
  assert(PostLodObservedTexture(copy,0,false,scene));
  assert(PostLodObservedTexture(exposure,0,true,signed_scene));
  assert(PostLodObservedTexture(blur,0,false,scene));
  assert(PostLodObservedTexture(blur,0,true,signed_scene));
  assert(!PostLodObservedTexture(copy,0,true,scene));
  assert(!PostLodObservedTexture(small,0,false,scene));
  scene.width=160;scene.height=90;
  assert(PostLodObservedTexture(small,0,false,scene));
  assert(PostLodObservedTexture(blur,0,false,scene));
  s.addr_s=s.addr_t=2;
  assert(PostLodObservedSampler(mix,0,-32,s));
  assert(!PostLodObservedSampler(mix,0,0,s));
  assert(PostLodObservedSampler(mix,2,0,s));
  assert(PostLodObservedSampler(mix,2,-32,s));
  for(int i=-512;i<=511;++i) {
    assert(PostLodObservedSampler(mix,2,i,s,false)==(i==-32||i==0));
    assert(PostLodObservedSampler(mix,2,i,s,true)==(i==-48||i==-32||i==0));
  }
  assert(!PostLodObservedSampler(mix,0,-48,s,true));
  { auto q=s;q.addr_s=0;assert(!PostLodObservedSampler(mix,2,-48,q,true)); }
  { auto q=s;q.aniso=2;assert(!PostLodObservedSampler(mix,2,-48,q,true)); }
  { auto q=s;q.lod_max=0.0f;assert(!PostLodObservedSampler(mix,2,-48,q,true)); }
  { auto q=s;q.mag_filter=0;assert(!PostLodObservedSampler(mix,2,-48,q,true)); }
  assert(!PostLodObservedSampler(copy,0,-48,s,true));
  assert(!PostLodObservedSampler(mix,1,0,s));
  s.addr_s=s.addr_t=0;
  assert(PostLodObservedSampler(mix,1,0,s));
  assert(!PostLodObservedSampler(blur,0,-48,s));
  s.lod_max=std::numeric_limits<float>::max();
  assert(PostLodObservedSampler(blur,0,-48,s));
  assert(PostLodObservedSampler(copy,0,-48,s));
  assert(!PostLodObservedSampler(copy,0,-32,s));
  s.aniso=2; assert(!PostLodObservedSampler(blur,0,-48,s));
}
'''
with tempfile.TemporaryDirectory(prefix='doa4-map-lod-') as tmp:
    exe=Path(tmp)/'proof'
    subprocess.run(['clang++','-std=c++17','-O2','-I',str(sdk/'include'),'-x','c++','-','-o',str(exe)],input=code,text=True,check=True)
    subprocess.run([str(exe)],check=True)
print('Exact actual-view and sampler admission, bias range, independent proof bit, late binding and no persisted proof checks passed')
