"""Exercise the SDK's Metal constant packer with synthetic register banks."""
from pathlib import Path
import subprocess
import tempfile

sdk = Path(__file__).resolve().parents[2] / "out/sdk-source/rexglue-sdk"
header = (sdk / "include/rex/graphics/metal/metal_binding_layout.h").read_text()
packer = header[header.index("inline uint32_t GetMetalPackedFloatConstantCount("):
                header.index("// Translator limits:", header.index("inline bool PackMetalFloatConstants("))]
source = r"""
#include <algorithm>
#include <array>
#include <bit>
#include <cassert>
#include <cstdint>
#include <cstring>
#include <random>
using RegisterFile = std::array<uint32_t, 2048>;
namespace rex {
bool bit_scan_forward(uint64_t bits, uint32_t* index) {
  *index = std::countr_zero(bits);
  return bits != 0;
}
namespace gpu::Shader {
struct ConstantRegisterMap {uint64_t float_bitmap[4];};
}
}
""" + packer + r"""
int main() {
  RegisterFile regs;
  std::mt19937_64 rng(42);
  for (auto& x : regs) x = rng();
  auto check = [&](rex::gpu::Shader::ConstantRegisterMap map) {
    std::array<uint32_t, 1028> expected, output;
    uint32_t base = (rng() & 1) * 1024;
    expected.fill(0xdeadbeef);
    output = expected;
    size_t n = 0;
    for (unsigned i=0; i<256; ++i) {
      if ((map.float_bitmap[i/64] >> (i%64)) & 1)
        for (unsigned c=0; c<4; ++c) expected[n++] = regs[base+i*4+c];
    }
    if (!n) { std::fill_n(expected.begin(), 4, 0); n=4; }
    assert(!PackMetalFloatConstants(regs,map,base,output.data(),n*4-1));
    assert(output[0]==0xdeadbeef);
    assert(PackMetalFloatConstants(regs,map,base,output.data(),n*4));
    assert(output==expected);
  };
  check({});
  check({~0ull,~0ull,~0ull,~0ull});
  for (unsigned i=0; i<64; ++i)
    for (unsigned len=1; len<=64-i; ++len) {
      uint64_t mask = (~0ull >> (64-len)) << i;
      check({mask,0,mask,mask});
      check({rng(),mask,~mask,rng()});
    }
  for (unsigned i=0; i<10000; ++i) check({rng(),rng(),rng(),rng()});
}
"""
with tempfile.TemporaryDirectory() as tmp:
    binary = Path(tmp) / "pack"
    subprocess.run(["clang++", "-std=c++20", "-O2", "-x", "c++", "-", "-o", binary],
                   input=source, text=True, check=True)
    subprocess.run([binary], check=True)
print("14,162 Metal register packing cases passed")
