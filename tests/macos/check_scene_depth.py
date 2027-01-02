"""Check 3x Metal depth center samples against a full canonical CPU pack."""
from pathlib import Path
import subprocess
import tempfile

sdk = Path(__file__).resolve().parents[2] / "out/sdk-source/rexglue-sdk"
msl = (sdk / "include/rex/graphics/metal/metal_edram_msl.h").read_text()
cache = (sdk / "src/gpu/xenos/metal/metal_render_target_cache.mm").read_text()
function = cache.index("::TryDirectSceneDepth(")
start = cache.index("  uint64_t observed_order=0;", function)
ownership_end = cache.index("  void* attachment =", start)
ownership = cache[start:ownership_end]
# Reuse the real repeat-authority publication after the device-only checks.
publish_start = cache.index("  if (repeat_authority)\n    *repeat_authority=", ownership_end)
publish = cache[publish_start:cache.index("  return attachment;", publish_start)]
helpers = ""
for name in ("xe_metal_sample_to_guest", "xe_edram_depth_swap_x", "xe_pack_depth_stencil", "xe_f32_to_unorm24"):
    start = msl.index("inline uint " + name + "(")
    helpers += msl[start:msl.index("\n}", start) + 2] + "\n"

code = """
#include <algorithm>
#include <cassert>
#include <cstdint>
#include <cmath>
#include <vector>
using uint = uint32_t;
using std::min;
float saturate(float x) { return std::clamp(x, 0.f, 1.f); }
""" + helpers + """
enum class Location { kAttachment, kCanonical };
struct Tile {
  Location location = Location::kAttachment;
  uint authority_attachment = 3;
  uint64_t submission_order = 0;
};
constexpr uint base = 736, count = 360 * SAMPLES, owner = 3;
struct DirectDepthRepeatAuthority { uint64_t owner=0, max_order=0, version=0; };
struct Tracker {
  Tile tiles[count];
  Tile& tile(uint t) { assert(t>=base && t<base+count); return tiles[t-base]; }
  uint64_t version() const { return 19u; }
} canonical_authority_;
Tracker* eligible(DirectDepthRepeatAuthority* repeat_authority=nullptr) {
""" + ownership + publish + """
  return &canonical_authority_;
}
uint word(uint x, uint y) {
  uint value = (y*1920+x)*2654435761u;
  float d = float(value >> 8) / 16777215.f;
  return xe_pack_depth_stencil(xe_f32_to_unorm24(d), value & 255u);
}
int main() {
  assert(eligible());
  for (uint i=0; i<count; ++i)
    canonical_authority_.tiles[i].submission_order=uint64_t(i)*3u;
  DirectDepthRepeatAuthority proof{};
  assert(eligible(&proof));
  assert(proof.owner==owner && proof.max_order==uint64_t(count-1)*3u &&
         proof.version==canonical_authority_.version());
  for (auto& t : canonical_authority_.tiles) {
    const Tile saved=t;
    const auto expected=proof;
    t.location = Location::kCanonical;
    assert(!eligible());
    assert(!eligible(&proof));
    assert(proof.owner==expected.owner && proof.max_order==expected.max_order &&
           proof.version==expected.version);
    t=saved;
    ++t.authority_attachment;
    assert(!eligible());
    assert(!eligible(&proof));
    assert(proof.owner==expected.owner && proof.max_order==expected.max_order &&
           proof.version==expected.version);
    t=saved;
  }
  std::vector<uint> words(1920*2160*SAMPLES);
  for (uint y=0; y<2160; ++y) for (uint x=0; x<1920; ++x) {
    for (uint ms=0; ms<SAMPLES; ++ms) {
      uint sy = y*SAMPLES + xe_metal_sample_to_guest(SAMPLES-1,ms);
      uint tile = (sy/48)*8 + x/240;
      words.at(tile*240*48 + (sy%48)*240 + xe_edram_depth_swap_x(x%240,240)) =
          word(x,y+ms*2160);
    }
  }
  for (uint y=0; y<720; ++y) for (uint x=0; x<640; ++x) {
    uint sy = (3*y+1)*SAMPLES;
    uint tile = (sy/48)*8 + x/80;
    uint column = ((x%80 + 40)%80)*3+1;
    uint index = tile*240*48 + (sy%48)*240 + column;
    uint ms = xe_metal_sample_to_guest(SAMPLES-1,0);
    assert(ms==SAMPLES-1);
    assert(words.at(index) == word(3*x+1,3*y+1+ms*2160));
  }
}
"""
with tempfile.TemporaryDirectory() as tmp:
    exe = Path(tmp) / "check"
    for samples in (1, 2):
        subprocess.run(["clang++", "-std=c++17", "-O2", f"-DSAMPLES={samples}",
                        "-x", "c++", "-", "-o", exe], input=code, text=True, check=True)
        subprocess.run([exe], check=True)
print("3x depth pack and tile ownership checks passed at 1x and 2x MSAA")
