#!/usr/bin/env python3
"""CPU-only static SM3 uniform control-flow specialization proof."""
from pathlib import Path
import subprocess
import tempfile

root=Path(__file__).resolve().parents[2]
sdk=root/"out/sdk-source/rexglue-sdk"
shader=(sdk/"include/rex/graphics/metal/metal_shader.h").read_text()
header=(sdk/"include/rex/graphics/metal/metal_fetch_static_info.h").read_text()
trans=(sdk/"src/gpu/xenos/pipeline/shader/dxbc_translator.h").read_text()
pipeline=(sdk/"src/gpu/xenos/metal/metal_pipeline_cache.mm").read_text()
cp=(sdk/"src/gpu/xenos/metal/metal_command_processor.mm").read_text()
assert 'regs[XE_GPU_REG_SHADER_CONSTANT_BOOL_000_031 + 4]' in cp
assert '!std::getenv("XE_METAL_FORCE_BOOL")' in cp
assert '!std::getenv("XE_METAL_FORCE_BOOL")' in pipeline
assert 'if (!UseDoa4StaticBool() ||' in pipeline
assert 'pattern.ClearStaticBoolWord();' in pipeline
assert 'UseDoa4StaticBoolBaseline()' in pipeline
assert 'identity.present |= 0x04000000u;' in pipeline
pattern=shader[shader.index("  struct FetchPattern {"):shader.index("  uint32_t GetFetchPlainPattern(")]
cond=trans[trans.index("  void SetMetalStaticBoolWord("):trans.index("  u32 MetalDirectGradientCount()")]
code=header+r"""
#include <cassert>
#include <cstring>
#include <mutex>
#include <vector>
#include <random>
#include <iostream>
using namespace rex::graphics::metal;
using u32=uint32_t;
using FetchStaticInfo=MetalFetchStaticInfo;
static uint64_t XXH3_64bits(const void* p, size_t n) {
  auto* b=static_cast<const unsigned char*>(p);
  uint64_t h=1469598103934665603ULL;
  for(size_t i=0;i<n;++i) h=(h^b[i])*1099511628211ULL;
  return h;
}
struct Shader {
"""+pattern+r"""
  std::mutex translate_mutex_;
  std::vector<FetchPattern> fetch_patterns_;
};
struct Translator {
  bool pixel=true,structured=true;
  u32 metal_static_bool_mask_=0,metal_static_bool_value_=0;
  mutable u32 metal_static_bool_conditions_=0;
  bool IsPixelShader()const{return pixel;}
  bool StructuredControlFlowUsed()const{return structured;}
"""+cond+r"""
};
int main(){
  using P=Shader::FetchPattern;
  static_assert(sizeof(P)==260);
  uint32_t bm[8]={};
  for(unsigned i=0;i<8;++i)for(unsigned j=0;j<32;++j) {
    bm[i]=1u<<j;
    assert(MetalStaticBoolWord4Mask(bm)==(i==4?bm[i]:0u));
    bm[i]=0;
  }
  bm[4]=0xffffffff;bm[7]=1;
  assert(MetalStaticBoolWord4Mask(bm)==0);
  std::mt19937 rng(0xd0a4);
  for(unsigned i=0;i<100000;++i){
    uint32_t mask=rng(),raw=rng();
    Translator x;x.SetMetalStaticBoolWord(mask,raw);
    for(unsigned j=0;j<32;++j) {
      bool value=false;
      assert(x.GetMetalStaticBoolCondition(j+128,value)==bool(mask&(1u<<j)));
      if(mask&(1u<<j))assert(value==bool(raw&(1u<<j)));
      x.structured=false;
      assert(!x.GetMetalStaticBoolCondition(j+128,value));
      x.structured=true;
      x.pixel=false;
      assert(!x.GetMetalStaticBoolCondition(j+128,value));
      assert(x.GetMetalStaticBoolCondition(j,value)==bool(mask&(1u<<j)));
      if(mask&(1u<<j))assert(value==bool(raw&(1u<<j)));
      x.pixel=true;
    }
  }
  Shader sh;P base{};base.fetch_mask=3;
  base.info[0].zero_lod_bias=PackMetalFetchPow2Dimensions(1024,512);
  auto old=sh.FindOrAddFetchPatternWithOffsets(base);
  assert(old && old==2);
  auto base_hash=sh.FetchPatternContentHash(old);
  P tagged=base;tagged.SetStaticBoolWord(0x1234);
  assert(tagged.HasStaticBoolWord()&&tagged.fetch_mask==base.fetch_mask);
  auto id=sh.FindOrAddFetchPatternWithOffsets(tagged);
  assert(id!=old&&id==3);
  assert(sh.FetchPatternContentHash(id)!=base_hash);
  assert(sh.FindOrAddFetchPatternWithOffsets(tagged)==id);
  tagged.SetStaticBoolWord(0x1235);
  assert(sh.FindOrAddFetchPatternWithOffsets(tagged)==old);
  tagged.ClearStaticBoolWord();
  assert(tagged==base&&sh.FetchPatternContentHash(old)==base_hash);
  Shader canon;
  P title=base;title.SetStaticBoolWord(0x10);
  const auto title_index=canon.FindOrAddFetchPatternWithOffsets(title,true);
  assert(title_index==3);
  assert(canon.GetFetchPattern(title_index)->HasStaticBoolWord());
  assert(!canon.GetFetchPattern(title_index)->HasStaticDimensions());
  assert(!canon.GetFetchPattern(title_index)->HasStaticUnscaled());
  P other=title;
  other.info[0].zero_lod_bias=PackMetalFetchPow2Dimensions(512,512)|
                            kMetalFetchStaticUnscaled;
  assert(canon.FindOrAddFetchPatternWithOffsets(other,true)==title_index);
  P value2=other;value2.SetStaticBoolWord(0x11);
  auto id2=canon.FindOrAddFetchPatternWithOffsets(value2,true);
  assert(id2!=title_index&&canon.GetFetchPattern(id2)->HasStaticBoolWord());
  assert(canon.FetchPatternContentHash(id2)!=canon.FetchPatternContentHash(title_index));
  P value3=other;value3.SetStaticBoolWord(0x12);
  auto fall=canon.FindOrAddFetchPatternWithOffsets(value3,true);
  assert(fall&& !canon.GetFetchPattern(fall)->HasStaticBoolWord());
  assert(canon.GetFetchPattern(fall)->HasStaticDimensions());
  P real31{};real31.fetch_mask=0x80000000u;
  real31.info[31].integer_scale_bits=0x87654321;
  const P before=real31;
  real31.SetStaticBoolWord(42);real31.ClearStaticBoolWord();
  assert(real31==before&&!real31.HasStaticBoolWord());
  // No kind of real texture proof is lost; a full pattern table cannot
  // exceed its original 15 entries.
  for(unsigned i=0;i<32;++i) {
    P b=base;b.info[0].integer_scale_bits=i;
    sh.FindOrAddFetchPatternWithOffsets(b);
    assert(sh.fetch_patterns_.size()<=15);
  }
  std::cout<<"Static bool 3.2m branch decisions, 256 mask positions, exact slot31 guard, distinct hash and bounded cache passed\n";
}

"""
with tempfile.TemporaryDirectory() as tmp:
    exe=Path(tmp)/"static_bool"
    subprocess.run(["clang++","-std=c++17","-O2","-x","c++","-","-o",str(exe)],input=code,text=True,check=True)
    subprocess.run([str(exe)],check=True)
