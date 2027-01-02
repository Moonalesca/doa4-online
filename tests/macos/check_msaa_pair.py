"""Exercise the Metal 2x RGBA8 kernels on CPU with simulated texture reads."""
from pathlib import Path
import subprocess
import tempfile

root = Path(__file__).resolve().parents[2]
msl = (root / "out/sdk-source/rexglue-sdk/include/rex/graphics/metal/metal_edram_msl.h").read_text()


def function(name, result="float4"):
    start = msl.index("inline " + result + " " + name + "(")
    return msl[start:msl.index("\n}", start) + 2]


def kernel(name):
    return msl.split("kernel void " + name + "(", 1)[1].split("{", 1)[1].split("}", 1)[0].replace(
        "uint2(scene_x, 0u)", "uint2{scene_x, 0u}")


source = """
#include <algorithm>
#include <cassert>
#include <cmath>
#include <initializer_list>
#define XE_PAIR_COLOR float4
#define XE_PAIR_READ xe_rgba8_pair
using half4 = _Float16 __attribute__((ext_vector_type(4)));
using uint = unsigned;
float clamp(float v, float lo, float hi) { return std::clamp(v,lo,hi); }
float saturate(float v) { return clamp(v, 0.f, 1.f); }
using ushort4 = unsigned short __attribute__((ext_vector_type(4)));
using uint2 = uint __attribute__((ext_vector_type(2)));
using uint4 = uint __attribute__((ext_vector_type(4)));
using float4 = float __attribute__((ext_vector_type(4)));
float4 floor(float4 v) { return __builtin_elementwise_floor(v); }
float4 round(float4 v) { return __builtin_elementwise_round(v); }
float4 saturate(float4 v) { return v; } // Inputs are already UNORM.
struct Input {
  float4 samples[2];
  uint2 pos;
  float4 read(uint2 p, uint i) {
    assert(i<2 && p.x==pos.x && p.y==pos.y);
    return samples[i];
  }
};
struct Output {
  uint2 pos;
  float4 color;
  unsigned writes=0;
  void write(float4 v, uint2 p, uint layer) {
    assert(!layer && p.x==pos.x && p.y==pos.y && ++writes==1);
    color=v;
  }
};
""" + function("xe_resolve_pack_fixed", "uint") + function("xe_resolve_pack_8888", "uint")
source += function("xe_pair_bytes", "ushort4").replace(
    "ushort4(a * 255.0f + 0.5f)", "__builtin_convertvector(a * 255.0f + 0.5f, ushort4)").replace(
    "ushort4(b * 255.0f + 0.5f)", "__builtin_convertvector(b * 255.0f + 0.5f, ushort4)")
source += function("xe_pair_word", "uint")
source += """
struct HalfInput {
  Input src;
  half4 read(uint2 p, uint i) {
    return __builtin_convertvector(src.read(p,i),half4);
  }
};
"""
for fn, result in [("xe_pair_half", "half4"), ("xe_strip_word", "uint")]:
    body = function(fn, result).replace("texture2d_ms<half, access::read>", "HalfInput")
    for value in ("src.read(px, 0u)", "src.read(px, 1u)", "color"):
        expr = value + " * 255.0h + 0.5h"
        body = body.replace("ushort4(" + expr + ")", "__builtin_convertvector(" + expr + ", ushort4)")
    source += body.replace("half4(v.bgra)", "__builtin_convertvector(v.bgra, half4)").replace(
        ".0h", ".0F16").replace("0.5h", "0.5F16") + "\n"
source += function("xe_rgba8_pair").replace("texture2d_ms<float, access::read>", "Input").replace(
    "float4(xe_pair_bytes(a, b).bgra)", "__builtin_convertvector(xe_pair_bytes(a, b).bgra, float4)") + """
int main() {
  for (uint a=0;a<256;++a) for (uint b=0;b<256;++b) {
    uint2 gid={a*7u,b*8u};
    uint4 origins={3,6,0,0};
    Input src{{float4{a/255.f,0,1,0},float4{b/255.f,0,1,1}},origins.xy+gid};
    Output dst{gid};
""" + kernel("resolve_rgba8_strip_2x") + """
    assert(dst.writes==1 && dst.color.x==1 && dst.color.y==0);
    unsigned expected = XE_RESOLVE_AVERAGE_FLOAT ? (a+b) : (4*a+a/64+4*b+b/64)/8;
    float divisor = XE_RESOLVE_AVERAGE_FLOAT ? 510.f : 255.f;
    assert(std::abs(dst.color.z-expected/divisor)<1e-6f);
    const uint packed=xe_pair_word(src.samples[0],src.samples[1]);
    assert(packed==xe_resolve_pack_8888(dst.color,0));
    if (!XE_RESOLVE_AVERAGE_FLOAT)
      assert(packed==(255u | (expected<<16) | (127u<<24)));
    if (!XE_RESOLVE_AVERAGE_FLOAT) {
      const half4 result = xe_pair_half(HalfInput{src}, src.pos);
      assert(xe_strip_word(result)==packed);
      half4 stored;
      for(unsigned i=0;i<4;++i) {
        unsigned byte = std::lround(float(result[i])*255.f);
        assert(byte==((packed>>(i*8))&255u));
        stored[i]=byte/255.f;
      }
      assert(xe_strip_word(stored)==packed);
    }
    for (uint scene_x : {0u,1920u}) {
      Output scene{uint2{scene_x+gid.x,gid.y}};
      auto strip=dst.color;
      dst.writes=0;
""" + kernel("resolve_rgba8_scene_2x") + """
      assert(dst.writes==1 && scene.writes==1);
      for(unsigned i=0;i<4;++i)
        assert(dst.color[i]==strip[i] && scene.color[i]==strip[i]);
    }
  }
}
"""
with tempfile.TemporaryDirectory() as tmp:
    binary = Path(tmp) / "pair"
    for mode in (0, 1):
        subprocess.run(["clang++", "-std=c++20", "-O2", f"-DXE_RESOLVE_AVERAGE_FLOAT={mode}",
                        "-x", "c++", "-", "-o", binary], input=source, text=True, check=True)
        subprocess.run([binary], check=True)
print("All RGBA8 channel pairs passed for both columns and averaging modes")
