#!/usr/bin/env python3
"""Exact old-false-branch equivalence for certified unscaled 2D fetches."""
from pathlib import Path
import subprocess
import tempfile

root=Path(__file__).resolve().parents[2]
sdk=root/"out/sdk-source/rexglue-sdk"
fetch=(sdk/"src/gpu/xenos/pipeline/shader/dxbc_translator_fetch.cpp").read_text()
shader=(sdk/"include/rex/graphics/metal/metal_shader.h").read_text()
pipeline=(sdk/"src/gpu/xenos/metal/metal_pipeline_cache.mm").read_text()
cp=(sdk/"src/gpu/xenos/metal/metal_command_processor.mm").read_text()
proof_start=fetch.index("  if (revert_resolution_scale_axes &&")
proof_end=fetch.index("\n#endif",proof_start)
mask_start=fetch.index("    u32 normalized_components_with_offsets =")
mask_end=fetch.index("    u32 normalized_components_without_offsets =",mask_start)
# The normalized branch computes/divides offsets before this section. Its
# unscaled Add and old conditional's false branch must be identical.
norm_start=fetch.index("if (static_coordinate_offsets) {",mask_end)
emit_start=fetch.index("        if (normalized_components_with_scaled_offsets) {",norm_start)
emit_end=fetch.index("      if (normalized_components_without_offsets & 0b011)",emit_start)
assert "OpDiv" in fetch[norm_start:emit_start]
assert "uint32_t(p.info[i].zero_lod_bias) << 8" in shader
assert "modification.pixel.fetch_plain_pattern = 0;" in pipeline
assert "const uint64_t material_identity[2] = {modification.value, pattern_hash};" in pipeline
assert "identity.present |= 0x08000000u;" in pipeline
assert "IsUnregisteredResolveBase(f.base_address << 12)" in cp
code=r'''
#include "rex/graphics/metal/metal_fetch_static_info.h"
#include <cassert>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <random>
using u32=uint32_t;
using f32=float;
using namespace rex::graphics::metal;
namespace xenos { enum class FetchOpDimension {k1D,k2D,k3DOrStacked,kCube}; }
struct Instruction {xenos::FetchOpDimension dimension;struct {bool unnormalized_coordinates;} attributes;};
struct SystemConstants {
  enum class Index{kTexturesResolutionScaled};
  uint32_t textures_resolution_scaled;
};
namespace dxbc {
static f32 reg[2][4];
struct Dest {
  u32 reg,mask;
  static Dest R(u32 r,u32 m) {return {r,m};}
};
struct Src {
  static constexpr u32 kXXXX=0,kWWWW=255;
  u32 reg,swizzle;f32 value[4];
  static Src R(u32 r,u32 sw=0xe4){return {r,sw,{}};}
  static Src LF(f32 x,f32 y,f32 z,f32 w){return {2,0xe4,{x,y,z,w}};}
  static Src LU(u32 x){return {2,0,{float(x),float(x),float(x),float(x)}};}
  f32 get(u32 i)const {
    return reg<2 ? dxbc::reg[reg][(swizzle>>(i*2))&3] : value[(swizzle>>(i*2))&3];
  }
};
}
struct A {
  bool scaled, active=true; unsigned conditions=0, fused=0;
  void OpAnd(dxbc::Dest,dxbc::Src,dxbc::Src){}
  void OpIf(bool,dxbc::Src){active=scaled;++conditions;}
  void OpElse(){active=!scaled;}
  void OpEndIf(){active=true;}
  void OpAdd(dxbc::Dest d,dxbc::Src a,dxbc::Src b){
    if(!active)return;
    float out[4]{};
    for(u32 i=0;i<4;++i)if(d.mask&(1u<<i))out[i]=a.get(i)+b.get(i);
    for(u32 i=0;i<4;++i)if(d.mask&(1u<<i))dxbc::reg[d.reg][i]=out[i];
  }
  void OpMAd(dxbc::Dest d,dxbc::Src a,dxbc::Src b,dxbc::Src c){
    if(!active)return;
    ++fused;
    float out[4]{};
    for(u32 i=0;i<4;++i)if(d.mask&(1u<<i))out[i]=std::fma(a.get(i),b.get(i),c.get(i));
    for(u32 i=0;i<4;++i)if(d.mask&(1u<<i))dxbc::reg[d.reg][i]=out[i];
  }
};
static dxbc::Src LoadSystemConstant(SystemConstants::Index,size_t,u32){return dxbc::Src::LU(0);}
static u32 bits(float f){u32 u;std::memcpy(&u,&f,4);return u;}
struct Result {u32 values[2],conditions,fused;};
static Result run(uint16_t fetch_proof_flags,bool scaled,u32 axes,float x,float y,float offx,float offy) {
  const Instruction instr{xenos::FetchOpDimension::k2D,{false}};
  const u32 slot_bit=1, tfetch_index=0,coord_and_sampler_temp=0;
  u32 metal_static_unscaled_offsets_=0;
  u32 revert_resolution_scale_axes=axes, normalized_components=3, offsets_not_zero=3;
  const u32 draw_resolution_scale_x_=3, draw_resolution_scale_y_=3;
  const auto coord_operand=dxbc::Src::R(1);
  dxbc::reg[0][0]=offx;dxbc::reg[0][1]=offy;
  dxbc::reg[1][0]=x;dxbc::reg[1][1]=y;
  A a_{scaled};
''' + fetch[proof_start:proof_end] + fetch[mask_start:mask_end] + fetch[emit_start:emit_end].rsplit("      }\n",1)[0] + r'''
  return {{bits(dxbc::reg[0][0]),bits(dxbc::reg[0][1])},a_.conditions,a_.fused};
}
int main() {
  for(unsigned flags=0;flags<=65535;++flags) {
    assert(MetalFetchHasUnscaledProof(flags,true)==bool(flags&(1u<<10)));
    assert(!MetalFetchHasUnscaledProof(flags,false));
  }
  for(unsigned total=0;total<=16;++total)for(unsigned dims=0;dims<=total;++dims) {
    assert(CanAddMetalFetchPatternWithUnscaled(total,dims,0,false,false)==CanAddMetalFetchPattern(total,dims,false));
    assert(CanAddMetalFetchPatternWithUnscaled(total,dims,0,true,false)==CanAddMetalFetchPattern(total,dims,true));
    assert(CanAddMetalFetchPatternWithUnscaled(total,dims,0,true,true)==(total<12));
    assert(!CanAddMetalFetchPatternWithUnscaled(total,dims,1,true,true));
  }
  assert((PackMetalFetchPow2Dimensions(1024,1024)&kMetalFetchStaticUnscaled)==0);
  assert(((uint32_t(kMetalFetchStaticUnscaled)<<8)&0xFF)==0);
  std::mt19937 rng(0xd0a4);
  for(unsigned i=0;i<1000000;++i) {
    float x=float(int(rng()%10000)-5000)/512.0f;
    float y=float(int(rng()%10000)-5000)/512.0f;
    float a=(float(int(rng()%64)-32)*0.5f+1.5f/1024.0f)/float(1+rng()%8192);
    float b=(float(int(rng()%64)-32)*0.5f+1.5f/1024.0f)/float(1+rng()%8192);
    unsigned axes=1+rng()%3;
    auto old=run(0,false,axes,x,y,a,b);
    auto proof=run(kMetalFetchStaticUnscaled,false,axes,x,y,a,b);
    assert(old.values[0]==proof.values[0]&&old.values[1]==proof.values[1]);
    assert(old.conditions==1&&proof.conditions==0&&proof.fused==0);
    // Snapshot path has no proof and still uses original MAd when scaled.
    assert(run(0,true,axes,x,y,a,b).fused==1);
  }
}
'''
with tempfile.TemporaryDirectory() as tmp:
    exe=Path(tmp)/"static_unscaled"
    subprocess.run(["clang++","-std=c++17","-O2","-I",str(sdk/"include"),
                    "-x","c++","-","-o",exe],input=code,text=True,check=True)
    subprocess.run([exe],check=True)
print("65536 proof words, independent cache budget/key, 1m exact unscaled shader-coordinate cases passed")
