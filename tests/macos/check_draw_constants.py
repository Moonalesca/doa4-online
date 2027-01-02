"""Compare the grouped allocation against the SDK's individual ring allocations."""
from pathlib import Path
import subprocess
import tempfile

sdk = Path(__file__).resolve().parents[2] / "out/sdk-source/rexglue-sdk"
arena = (sdk / "src/gpu/xenos/metal/metal_upload_arena.mm").read_text()
# Substitute a host byte array for the Apple GPU buffer and omit Metal logging.
methods = arena[arena.index("void MetalUploadArena::Reset()"):arena.index("}  // namespace metal")]
source = r"""
#include "rex/graphics/metal/metal_upload_arena.h"
#include <cassert>
#include <cstdio>
#include <random>
#define REXLOG_WARN(...) ((void)0)
namespace rex {
uint32_t align(uint32_t n, uint32_t a) { return (n+a-1)&~(a-1); }
namespace graphics::metal {
MetalUploadArena::MetalUploadArena(void* data, uint32_t size)
    : size_(size), buffer_(data), contents_(static_cast<uint8_t*>(data)), gpu_base_(1ull<<36) {}
MetalUploadArena::~MetalUploadArena() = default;
""" + methods + r"""
}}
using namespace rex::graphics::metal;
int main() {
  uint8_t bytes[65536];
  MetalUploadArena ref(bytes, sizeof(bytes)), opt(bytes, sizeof(bytes));
  std::mt19937 rng(42);
  unsigned hits=0, misses=0;
  for (unsigned iteration=1; iteration<=100000; ++iteration) {
    uint32_t sizes[]={512,16u*(1u+uint32_t(rng()%256)),
                      16u*uint32_t(rng()%257),160,768};
    MetalUploadAllocation a[5]{}, b[5]{};
    bool grouped=opt.TryDrawConstants(sizes[0],sizes[1],sizes[2],sizes[3],sizes[4],
                                      b[0],b[1],b[2],b[3],b[4]);
    if(grouped) ++hits;
    else {
      ++misses;
      assert(opt.open_bytes()==ref.open_bytes());
      for (auto& v:b) assert(!v.cpu_ptr);
    }
    for(int k=0;k<5;++k){
      if(!sizes[k]) { assert(!b[k].cpu_ptr); continue; }
      bool first=ref.Allocate(sizes[k],256,&a[k]);
      bool second=grouped || opt.Allocate(sizes[k],256,&b[k]);
      assert(first==second);
      if(!first) break;
      assert(a[k].buffer==b[k].buffer && a[k].cpu_ptr==b[k].cpu_ptr);
      assert(a[k].offset==b[k].offset && a[k].gpu_address==b[k].gpu_address);
    }
    assert(opt.open_bytes()==ref.open_bytes());
    MetalUploadAllocation x,y;
    uint32_t extra=1+rng()%512;
    assert(opt.Allocate(extra,16,&x)==ref.Allocate(extra,16,&y));
    assert(x.offset==y.offset);
    ref.MarkSubmission(iteration); opt.MarkSubmission(iteration);
    if(iteration>12) { ref.Reclaim(iteration-12); opt.Reclaim(iteration-12); }
  }
  assert(hits && misses);
  printf("%u grouped draws and %u fallback draws matched\n",hits,misses);
}
"""
with tempfile.TemporaryDirectory() as temp:
    binary = Path(temp) / "arena"
    subprocess.run(["clang++", "-std=c++20", "-O2", "-I", sdk / "include", "-x", "c++",
                    "-", "-o", binary], input=source, text=True, check=True)
    subprocess.run([binary], check=True)
