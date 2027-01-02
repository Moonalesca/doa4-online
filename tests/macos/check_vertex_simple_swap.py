#!/usr/bin/env python3
"""Check the actual emitted masked byte-swap ALU sequence on CPU."""
from pathlib import Path
import subprocess
import tempfile

root = Path(__file__).resolve().parents[2]
fetch = (root / "out/sdk-source/rexglue-sdk/src/gpu/xenos/pipeline/shader/dxbc_translator_fetch.cpp").read_text()
start = fetch.index("        // Canonical bswap32 as two disjoint byte permutations")
stop = fetch.index("      } else {", start)
code = r'''
#include <cassert>
#include <cstdint>
#include <random>
#include <array>
namespace dxbc {
struct Src {
  uint32_t* ptr;
  uint32_t literal;
  static Src LU(uint32_t x) { return {nullptr,x}; }
  uint32_t get(unsigned i) const { return ptr ? ptr[i] : literal; }
};
struct Dest { uint32_t* ptr; unsigned mask; };
}
struct A {
  template<class F> void binary(dxbc::Dest out, dxbc::Src x, dxbc::Src y,F f) {
    for(unsigned i=0;i<4;++i)
      if (out.mask&(1u<<i)) out.ptr[i]=f(x.get(i),y.get(i));
  }
  void OpAnd(dxbc::Dest d,dxbc::Src x,dxbc::Src y) {
    binary(d,x,y,[](uint32_t a,uint32_t b){return a&b;});
  }
  void OpOr(dxbc::Dest d,dxbc::Src x,dxbc::Src y) {
    binary(d,x,y,[](uint32_t a,uint32_t b){return a|b;});
  }
  void OpIShL(dxbc::Dest d,dxbc::Src x,dxbc::Src y) {
    binary(d,x,y,[](uint32_t a,uint32_t b){return a<<b;});
  }
  void OpUShR(dxbc::Dest d,dxbc::Src x,dxbc::Src y) {
    binary(d,x,y,[](uint32_t a,uint32_t b){return a>>b;});
  }
};
static uint32_t baseline(uint32_t x) {
  x = ((x & 0x00FF00FFu) * 256u) + ((x >> 8) & 0x00FF00FFu);
  // BFI(dst,width=16,offset=16,insert=x,base=x>>16).
  return (x << 16) | (x >> 16);
}
static void check(std::array<uint32_t,4> in, unsigned mask) {
  auto result=in;
  uint32_t temp[4]={0xdeadbeefu,0x11111111u,0x87654321u,0xfedcba98u};
  const dxbc::Dest work{temp,mask};
  const dxbc::Dest dst{result.data(),mask};
  const dxbc::Src saved{temp,0};
  const dxbc::Src result_src{result.data(),0};
  A a_;
''' + fetch[start:stop] + r'''
  for (unsigned i=0;i<4;++i) {
    if(mask & (1u<<i)) {
      assert(result[i] == baseline(in[i]));
      assert(result[i] == __builtin_bswap32(in[i]));
    } else assert(result[i]==in[i]);
  }
}
int main() {
  std::mt19937 rng(0xD0A4);
  for(unsigned mask=1;mask<16;++mask) {
    check({0,~0u,0x01020304u,0x89abcdefu},mask);
    for(unsigned bit=0;bit<32;++bit) {
      check({1u<<bit,~(1u<<bit),1u<<((bit+8)&31),1u<<((bit+16)&31)},mask);
      for(unsigned other=0;other<32;++other)
        check({(1u<<bit)|(1u<<other),~((1u<<bit)|(1u<<other)),0xff00ff00u,0x00ff00ffu},mask);
    }
    for(unsigned sample=0;sample<100000;++sample)
      check({uint32_t(rng()),uint32_t(rng()),uint32_t(rng()),uint32_t(rng())},mask);
  }
}
'''
with tempfile.TemporaryDirectory() as tmp:
    binary = str(Path(tmp) / "simple_swap")
    subprocess.run(["clang++", "-std=c++17", "-O2", "-x", "c++", "-", "-o", binary],
                   input=code, text=True, check=True)
    subprocess.run([binary], check=True)
print("15 write masks, basis/two-bit patterns and 1.5 million randomized 4-word tuples passed")
