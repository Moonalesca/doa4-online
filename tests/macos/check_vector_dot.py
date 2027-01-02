#!/usr/bin/env python3
"""Exact semantic trace comparison for vectorized, precise guest dot products."""
from pathlib import Path
import subprocess
import tempfile

root = Path(__file__).resolve().parents[2]
sdk = root / "out/sdk-source/rexglue-sdk"
alu = (sdk / "src/gpu/xenos/pipeline/shader/dxbc_translator_alu.cpp").read_text()
fmt = (sdk / "src/gpu/xenos/format/dxbc.h").read_text()
begin = alu.index("        const u32 mask = (1u << component_count) - 1u;")
end = alu.index("        break;\n      }\n#endif", begin)
old_begin = alu.index("      for (u32 i = 0; i < component_count; ++i) {", end)
old_end = alu.index("    } break;", old_begin)
token_begin = fmt.index("constexpr u32 PreciseValueMaskToken(")
token_end = fmt.index("\n}\n", token_begin) + 3
assert fmt.count("code_[token] |= PreciseValueMaskToken(dest.GetMask());") == 2
code = r'''
#include <algorithm>
#include <array>
#include <bit>
#include <cassert>
#include <cmath>
#include <cstdint>
#include <random>
using u32=uint32_t;
''' + fmt[token_begin:token_end] + r'''
namespace dxbc {
static float regs[5][4];
static float ftz(float x) {
  return std::fpclassify(x)==FP_SUBNORMAL ? std::copysign(0.0f,x) : x;
}
struct Dest {
  u32 reg, mask;
  static Dest R(u32 r,u32 m=15) {return {r,m};}
};
struct Src {
  static constexpr u32 kXXXX=0,kYYYY=0b01010101,kZZZZ=0b10101010;
  u32 reg,swizzle; float literal; bool abs=false;
  static Src R(u32 r,u32 sw=0xe4) {return {r,sw,0};}
  static Src LF(float v) {return {5,0,v};}
  Src Abs()const {auto x=*this;x.abs=true;return x;}
  Src Select(u32 i)const {auto x=*this;x.swizzle=i*0x55u;return x;}
  Src SelectFromSwizzled(u32 i)const {return Select((swizzle>>(2*i))&3);}
  float get(u32 component)const {
    float v=reg==5?literal:regs[reg][(swizzle>>(2*component))&3];
    return abs?std::fabs(v):v;
  }
};
}
struct A {
  template<class F> void binary(dxbc::Dest d,dxbc::Src a,dxbc::Src b,F f) {
    float out[4]{};
    for(u32 i=0;i<4;++i) if(d.mask&(1u<<i)) out[i]=f(a.get(i),b.get(i));
    for(u32 i=0;i<4;++i) if(d.mask&(1u<<i)) dxbc::regs[d.reg][i]=out[i];
  }
  void OpMul(dxbc::Dest d,dxbc::Src a,dxbc::Src b) {
    binary(d,a,b,[](float x,float y){volatile float r=x*y;return r;});
  }
  void OpMulPrecise(dxbc::Dest d,dxbc::Src a,dxbc::Src b){OpMul(d,a,b);}
  void OpAdd(dxbc::Dest d,dxbc::Src a,dxbc::Src b) {
    binary(d,a,b,[](float x,float y){volatile float r=x+y;return r;});
  }
  void OpAddPrecise(dxbc::Dest d,dxbc::Src a,dxbc::Src b){OpAdd(d,a,b);}
  void OpMin(dxbc::Dest d,dxbc::Src a,dxbc::Src b) {
    binary(d,a,b,[](float x,float y){return std::fmin(x,y);});
  }
  void OpEq(dxbc::Dest d,dxbc::Src a,dxbc::Src b) {
    binary(d,a,b,[](float x,float y){return float(dxbc::ftz(x)==dxbc::ftz(y));});
  }
  void OpMovC(dxbc::Dest d,dxbc::Src t,dxbc::Src nz,dxbc::Src z) {
    float out[4]{};
    for(u32 i=0;i<4;++i) if(d.mask&(1u<<i)) out[i]=t.get(i)!=0?nz.get(i):z.get(i);
    for(u32 i=0;i<4;++i) if(d.mask&(1u<<i)) dxbc::regs[d.reg][i]=out[i];
  }
};
static u32 PushSystemTemp(){return 1;}
static void PopSystemTemp(){}
static float run(bool vectorize,u32 component_count,u32 different) {
  const u32 system_temp_result_=0;
  dxbc::Src operands[]={dxbc::Src::R(2),dxbc::Src::R(3),dxbc::Src::R(4)};
  std::fill_n(dxbc::regs[0],4,0.0f);
  std::fill_n(dxbc::regs[1],4,0.0f);
  A a_;
  if(vectorize) {
''' + alu[begin:end] + r'''
  } else {
''' + alu[old_begin:old_end] + r'''
  }
  return dxbc::regs[0][0];
}
static void check(u32 count,u32 different) {
  float a=run(false,count,different), b=run(true,count,different);
  // DXBC doesn't prescribe NaN payload; finite values and signed zero
  // are bit-for-bit identical, with both separate rounding steps retained.
  assert(std::bit_cast<u32>(a)==std::bit_cast<u32>(b) ||
         (std::isnan(a)&&std::isnan(b)));
}
int main(){
  for(u32 mask=0;mask<64;++mask)
    assert(PreciseValueMaskToken(mask)==((mask<<19)&0x00780000u));
  const u32 bits[]={0,0x80000000,1,0x80000001,0x007fffff,0x807fffff,0x00800000,
    0x80800000,0x3f800000,0xbf800000,0x3f7fffff,0x3f800001,0x7f800000,
    0xff800000,0x7fc00000,0xffc00000,0x7f800001,0xff800001,0x7f7fffff,0xff7fffff};
  std::mt19937 rng(0xD0A4);
  for(u32 count=2;count<=4;++count) for(u32 different=0;different<(1u<<count);++different) {
    for(u32 a:bits) for(u32 b:bits) {
      for(u32 i=0;i<4;++i) {
        dxbc::regs[2][i]=std::bit_cast<float>(a);
        dxbc::regs[3][i]=std::bit_cast<float>(b);
        dxbc::regs[4][i]=std::bit_cast<float>(bits[(i+3)%20]);
      }
      check(count,different);
    }
    for(u32 k=0;k<20000;++k) {
      for(u32 r=2;r<5;++r) for(u32 i=0;i<4;++i)
        dxbc::regs[r][i]=std::bit_cast<float>(u32(rng()));
      check(count,different);
    }
  }
}
'''
with tempfile.TemporaryDirectory() as tmp:
    exe=Path(tmp)/"vector_dot"
    subprocess.run(["clang++","-std=c++20","-O2","-fno-fast-math","-ffp-contract=off",
                    "-x","c++","-","-o",exe],input=code,text=True,check=True)
    subprocess.run([exe],check=True)
print("28 component/mask variants, 64 precise-token masks, 11,200 exceptional cases and 560,000 random dot products passed")
