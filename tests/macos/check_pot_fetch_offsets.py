#!/usr/bin/env python3
"""Validate exact Metal normalized 2D offset proofs and pattern limits."""
from pathlib import Path
import subprocess
import tempfile

root = Path(__file__).resolve().parents[2]
include = root / "out/sdk-source/rexglue-sdk/include"
source = r"""
#include <cassert>
#include <cmath>
#include <cstring>
#include <cstdint>
#include <set>
#include <rex/graphics/metal/metal_fetch_static_info.h>
using namespace rex::graphics::metal;
static uint32_t bits(float value) {
  uint32_t result;
  std::memcpy(&result, &value, sizeof(result));
  return result;
}
int main() {
  static_assert(sizeof(MetalFetchStaticInfo)==8, "unchanged persistent pattern record");
  std::set<uint32_t> keys;
  for(unsigned wx=0;wx<=13;++wx) for(unsigned hy=0;hy<=13;++hy) {
    uint32_t w=1u<<wx, h=1u<<hy;
    const auto packed=PackMetalFetchPow2Dimensions(w,h);
    assert(packed & kMetalFetchStaticDimensions);
    assert(!(packed & kMetalFetchZeroLodBias));
    assert(MetalFetchWidthExponent(packed)==wx);
    assert(MetalFetchHeightExponent(packed)==hy);
    // Same flags subfield that enters the durable FetchPatternContentHash.
    assert(keys.insert(uint32_t(packed)<<8).second);
    assert(keys.insert(uint32_t(packed|kMetalFetchZeroLodBias)<<8).second);
    assert(((packed|kMetalFetchZeroLodBias) & kMetalFetchZeroLodBias)==1);
    for(int n=-32;n<=31;++n) {
      float offset = float(n)*0.5f + 1.5f/1024.0f;
      const float offsets[] = {offset, offset-0.5f, 0.0f, -0.0f};
      for(float x: offsets) {
        assert(bits(x / float(w)) == bits(std::ldexp(x, -int(wx))));
        assert(bits(x / float(h)) == bits(std::ldexp(x, -int(hy))));
      }
    }
  }
  assert(!PackMetalFetchPow2Dimensions(0,1));
  assert(!PackMetalFetchPow2Dimensions(1,0));
  assert(!PackMetalFetchPow2Dimensions(320,720));
  assert(!PackMetalFetchPow2Dimensions(1024,720));
  assert(!PackMetalFetchPow2Dimensions(16384,1));
  for(unsigned total=0;total<=16;++total)
    for(unsigned specialized=0;specialized<=total;++specialized) {
      assert(CanAddMetalFetchPattern(total,specialized,false)==(total<15));
      assert(CanAddMetalFetchPattern(total,specialized,true)==(total<11 && specialized<3));
    }
  // A full dimensions budget must still admit ordinary sign/scale patterns.
  assert(!CanAddMetalFetchPattern(6,3,true));
  assert(CanAddMetalFetchPattern(6,3,false));
  assert(!CanAddMetalFetchPattern(11,1,true));
  assert(CanAddMetalFetchPattern(14,3,false));
}
"""
with tempfile.TemporaryDirectory(prefix="doa4-pot-offsets-") as td:
    test = Path(td) / "check.cpp"
    binary = Path(td) / "check"
    test.write_text(source)
    subprocess.run(["clang++", "-std=c++17", "-O2", "-I", str(include),
                    str(test), "-o", str(binary)], check=True)
    subprocess.run([str(binary)], check=True)
print("POT normalized offsets: bit packing, exact dyadic division, baseline capacity passed")
