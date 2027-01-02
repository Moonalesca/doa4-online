#!/usr/bin/env python3
"""CPU-only equivalence tests for exact fixed alpha-test/no-mask specialization."""
from pathlib import Path
import subprocess
import tempfile

root = Path(__file__).resolve().parents[2]
sdk = root / "out/sdk-source/rexglue-sdk"
shader = (sdk / "src/gpu/xenos/pipeline/shader/dxbc_translator_om.cpp").read_text()
start = shader.index("void DXBCShaderTranslator::CompletePixelShaderStaticAlphaTest()")
switch_start = shader.index("  switch (compare) {", start)
switch_end = shader.index("  a_.OpDiscard(false, pass);", switch_start)
assert "if (compare == xenos::CompareFunction::kAlways) return;" in shader[start:switch_start]
assert "a_.OpDiscard(true, dxbc::Src::LU(UINT32_MAX));" in shader[start:switch_start]
code = r'''
#include "rex/graphics/metal/metal_alpha_nomask.h"
#include <cassert>
#include <bit>
#include <cstdint>
#include <random>
#include <vector>
#define REX_ASSERT(x) assert(x)
using namespace rex::graphics::metal;
namespace xenos {
enum class CompareFunction : uint32_t {
  kNever, kLess, kEqual, kLessEqual, kGreater, kNotEqual, kGreaterEqual, kAlways
};
}
struct A {
  void OpLT(bool& d,float a,float b) { d=a<b; }
  void OpEq(bool& d,float a,float b) { d=a==b; }
  void OpNE(bool& d,float a,float b) { d=a!=b; }
  void OpGE(bool& d,float a,float b) { d=a>=b; }
};
static bool original(float a,float r,unsigned func) {
  if(func==7) return true;
  if(func==5) return a!=r;
  unsigned mask=(a<r?1u:0u)|(a==r?2u:0u)|(r<a?4u:0u);
  return (mask&func)!=0;
}
static bool emit(float alpha,float reference,unsigned func) {
  if(func==7) return true;
  if(func==0) return false;
  const auto compare=static_cast<xenos::CompareFunction>(func);
  A a_;bool dest=false;
''' + shader[switch_start:switch_end] + r'''
  return dest;
}
int main() {
  for(unsigned mask=0;mask<256;++mask) for(unsigned compare=0;compare<16;++compare) {
    bool ms=mask&1,coverage=mask&2,color=mask&4,a2m=mask&8,
      kill=mask&16,depth=mask&32,mem=mask&64,f24=mask&128;
    uint32_t key=MetalStaticAlphaNoMaskKey(ms,coverage,color,a2m,kill,depth,mem,f24,compare);
    bool good=ms&&coverage&&color&&!a2m&&!depth&&!mem&&!f24&&compare<8&&(compare!=7||kill);
    assert(IsMetalStaticAlphaNoMaskKey(key)==good);
    if(good) assert((key&7)==compare && key>=16 && key<=23);
  }
  // Legacy CP fields only ever hold kOne=1 or kSrcAlpha=6.
  assert(!IsMetalStaticAlphaNoMaskKey(1));
  assert(!IsMetalStaticAlphaNoMaskKey(6));
  std::vector<uint32_t> bits={0u,0x80000000u,1u,0x80000001u,0x007fffffu,
    0x807fffffu,0x00800000u,0x80800000u,0x3f800000u,0xbf800000u,
    0x3f7fffffu,0x3f800001u,0x7f800000u,0xff800000u,
    0x7fc00000u,0xffc00000u,0x7f800001u,0xff800001u,0x7f7fffffu,0xff7fffffu};
  auto check=[](float a,float r) {
    for(unsigned func=0;func<8;++func) assert(original(a,r,func)==emit(a,r,func));
  };
  for(auto a:bits) for(auto r:bits) check(std::bit_cast<float>(a),std::bit_cast<float>(r));
  std::mt19937 rng(0xd0a4);
  for(unsigned i=0;i<2000000;++i)
    check(std::bit_cast<float>(uint32_t(rng())),std::bit_cast<float>(uint32_t(rng())));
}
'''
with tempfile.TemporaryDirectory() as tmp:
    exe = Path(tmp) / "alpha_nomask"
    subprocess.run(["clang++", "-std=c++20", "-O2", "-I", str(sdk / "include"),
                    "-x", "c++", "-", "-o", str(exe)], input=code, text=True, check=True)
    subprocess.run([str(exe)], check=True)
print("4096 proof/key combinations, all 8 compare functions, NaN/Inf/signed-zero/denormal and 2m random float pairs passed")
