"""Exercise the Metal scene watch decision without a GPU."""
from pathlib import Path
import subprocess
import tempfile

sdk = Path(__file__).resolve().parents[2] / "out/sdk-source/rexglue-sdk"
header = (sdk / "include/rex/graphics/metal/metal_shared_memory.h").read_text()
source = (sdk / "src/gpu/xenos/metal/metal_texture_cache.mm").read_text()
provider = header[header.index("  bool HasPendingSceneTail"):header.index("  // Frame-trace recording: called with every upload")]
guard = source[source.index("    constexpr uint32_t scene = 0x1F90F000;"):]
guard = guard[:guard.index("    for (auto it = resolved_targets_")]
code = """
#include <cassert>
#include <cstdint>
#include <vector>
#include <functional>
#include <map>
#define REXLOG_INFO(...) ((void)0)
using Spans = std::vector<std::pair<uint32_t,uint32_t>>;
struct MetalSharedMemory {
  std::function<void(uint32_t,uint32_t,Spans*)> gpu_current_span_provider_;
  unsigned GetPageSizeLog2() const {return 14;}
""" + provider + """
};
enum class InvalidationScope {kCpuWatch, kAllRepresentations};
bool IsDrawResolutionScaled(){return true;}
int main(){
  MetalSharedMemory memory, *shared_memory_=&memory;
  std::map<uint32_t,int> resolved_targets_;
  struct Pair {
    bool texture;
    unsigned last_swap, width, height, covered_width, extent_start, extent_length;
  };
  std::map<uint32_t,Pair> scaled_assemblies_;
  unsigned scene_swap_=825;
  bool protect_tail=true;
  uint32_t base=0x1FCA4000, length=16384;
  auto scope=InvalidationScope::kCpuWatch;
  auto keep=[&](uint32_t address, uint32_t w, uint32_t h){
""" + guard + """
    return preserve(address,w,h);
  };
  constexpr uint32_t fb=0x1F90F000;
  assert(!keep(fb,1280,720));
  Spans spans={{fb,3768320}};
  memory.gpu_current_span_provider_=[&](uint32_t p,uint32_t len,Spans* out){
    assert((p==0x1FCA4000 && len==12288) ||
           (p==0x1FC94000 && len==0x13000));
    *out=spans;
  };
  assert(keep(fb,1280,720));
  assert(!keep(fb,1280,360));
  assert(!keep(fb+4096,640,720));
  spans={{fb+0x14000,3686400}};
  assert(keep(fb,640,720) && keep(fb+0x14000,640,720));
  scope=InvalidationScope::kAllRepresentations;
  assert(!keep(fb,1280,720));
  scope=InvalidationScope::kCpuWatch;
  base-=16384;
  assert(!keep(fb,1280,720));
  base+=16384;
  spans[0].second-=4096;
  assert(!keep(fb,1280,720));
  base=0x1FC94000;
  length=0x6C000;
  assert(!keep(fb,1280,720)); // partial right strip
  spans={{fb+0x14000,3686400}};
  assert(keep(fb,1280,720));
  scope=InvalidationScope::kAllRepresentations;
  assert(!keep(fb,1280,720));
  scope=InvalidationScope::kCpuWatch;
  spans.clear();
  assert(!keep(fb,1280,720));
  base=0x1FCA4000;
  length=0x5C000;
  auto& pair=scaled_assemblies_[fb];
  pair={true,825,1280,720,1280,fb,3768320};
  assert(keep(fb,1280,720));
  assert(!keep(fb+0x14000,640,720));
  pair.covered_width=640;
  assert(!keep(fb,1280,720));
  pair.covered_width=1280;
  scope=InvalidationScope::kAllRepresentations;
  assert(!keep(fb,1280,720));
  scope=InvalidationScope::kCpuWatch;
  length=16384;
  assert(!keep(fb,1280,720));
  length=0x5C000;
  ++scene_swap_;
  assert(!keep(fb,1280,720));
}
"""
with tempfile.TemporaryDirectory() as tmp:
    binary = Path(tmp) / "scene-tail"
    subprocess.run(["clang++", "-std=c++17", "-x", "c++", "-", "-o", binary],
                   input=code, text=True, check=True)
    subprocess.run([binary], check=True)
print("Scene tail watch checks passed")
