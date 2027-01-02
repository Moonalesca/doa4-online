"""Check both production kernel bodies with CPU textures and scaled coordinates."""
from pathlib import Path
import subprocess
import tempfile

root = Path(__file__).resolve().parents[2]
msl = (root / "out/sdk-source/rexglue-sdk/include/rex/graphics/metal/metal_edram_msl.h").read_text()


def body(name):
    text = msl.split("kernel void " + name + "(", 1)[1].split("{", 1)[1].split("}", 1)[0]
    return text.replace("uint2(scene_x, 0u)", "uint2{scene_x, 0u}")


source = """
#include <cassert>
#include <vector>
using uint = unsigned;
using uint2 = uint __attribute__((ext_vector_type(2)));
using uint4 = uint __attribute__((ext_vector_type(4)));
using float4 = float __attribute__((ext_vector_type(4)));
struct Input {
  float4 read(uint2 p) {
    return float4{float(p.x), float(p.y), float(p.x ^ p.y), float(p.x & 255)};
  }
};
struct Target {
  uint x, width, height;
  float4 color{};
  unsigned writes=0;
  void write(float4 v, uint2 p, unsigned slice) {
    assert(!slice && p.x < width && p.y < height);
    assert(p.x == x && p.y == y);
    assert(++writes == 1);
    color=v;
  }
  uint y=0;
};
int main() {
  Input src;
  for (unsigned scale : {2u,3u,4u,5u}) {
    unsigned w=640*scale,h=720*scale;
    for (unsigned scene_x : {0u,w}) {
      uint4 origins={8*scale,16*scale,0,0};
      for (unsigned y : {0u,h/2,h-1}) for (unsigned x=0;x<w;++x) {
        uint2 gid={x,y};
        Target scene{scene_x+x,2*w,h}, dst{x,w,h};
        scene.y=dst.y=y;
""" + body("resolve_rgba8_strip") + """
        assert(dst.writes==1);
        float4 expected=dst.color;
        dst.writes=0;
""" + body("resolve_rgba8_scene") + """
        assert(scene.writes==1 && dst.writes==1);
        for(unsigned i=0;i<4;++i)
          assert(dst.color[i]==expected[i] && scene.color[i]==expected[i]);
      }
    }
  }
}
"""
with tempfile.TemporaryDirectory() as temp:
    binary = Path(temp) / "scene"
    subprocess.run(["clang++", "-std=c++20", "-O2", "-x", "c++", "-", "-o", binary],
                   input=source, text=True, check=True)
    subprocess.run([binary], check=True)
print("Dual scene outputs matched the original for both halves at 2x through 5x")
