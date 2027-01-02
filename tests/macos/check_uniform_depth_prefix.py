"""Prove the exact row-limited canonical depth materialization plan."""
from pathlib import Path
import subprocess
import tempfile

sdk = Path(__file__).resolve().parents[2] / "out/sdk-source/rexglue-sdk"
source = (sdk / "src/gpu/xenos/metal/metal_render_target_cache.mm").read_text()
start = source.index("template <typename TileReader>\nstatic uint32_t UniformDepthPrefixEnd")
# Stop at the helper's closing brace; later definitions may use Metal types.
helper = source[start:source.index("\n}\n", start) + 2]
code = r"""
#include <cassert>
#include <cstdint>
#include <array>
struct Tile { uint32_t lo, hi; bool uniform; };
""" + helper + r"""
int main() {
  std::array<Tile, 2048> tiles{};
  constexpr uint32_t start = 736;
  auto read = [&](uint32_t i) { assert(i < tiles.size()); return tiles[i]; };
  for (uint32_t pitch : {8u,16u}) {
    for (uint32_t count : {360u,368u,720u,736u}) {
      for (uint32_t stop = 0; stop <= count; ++stop) {
        tiles.fill({0xFFFFFF00u,0xFFFFFF00u,true});
        if(stop < count) tiles[start+stop].uniform = false;
        assert(UniformDepthPrefixEnd(start,start+count,pitch,read) ==
               start + stop/pitch*pitch);
        if(stop < count) tiles[start+stop] = {0xFFFFFF01u,0xFFFFFF01u,true};
        assert(UniformDepthPrefixEnd(start,start+count,pitch,read) ==
               start + stop/pitch*pitch);
      }
    }
  }
  tiles.fill({0,0,true});
  assert(UniformDepthPrefixEnd(start,start+360,8,read)==start+360);
  tiles[start].hi=1;
  assert(UniformDepthPrefixEnd(start,start+360,8,read)==start);
  tiles.fill({0x12345600u,0x12345600u,true});
  assert(UniformDepthPrefixEnd(start,start+360,8,read)==start);
  assert(UniformDepthPrefixEnd(start,start,8,read)==start);
  assert(UniformDepthPrefixEnd(start,start+360,0,read)==start);
}
"""
with tempfile.TemporaryDirectory() as tmp:
    exe = Path(tmp) / "depth"
    subprocess.run(["clang++", "-std=c++17", "-O2", "-x", "c++", "-", "-o", exe],
                   input=code, text=True, check=True)
    subprocess.run([exe], check=True)
print("Uniform depth tile-prefix tests passed")
