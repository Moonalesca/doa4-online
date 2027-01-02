#include "rex/graphics/metal/metal_memory_authority.h"
#include <cassert>
#include <cstdio>
#include <random>

using namespace rex::graphics::metal;
int main() {
  ConsumerDecision d;
  d.consumer = ConsumerKind::kHostCpuRead;
  auto add = [&](uint32_t address, uint32_t length, uint64_t tag) {
    d.selected.push_back({*GuestRange::FromExactBaseLength(address, length),
                          TransitState::kGpuCurrentShared, tag, d.selected.size()+1});
  };
  add(0, 65536, 1);
  add(65536, 64, 2);
  add(131072, 64, 3);
  assert(CompletedResolvePrefix(d, 0) == 0);
  assert(CompletedResolvePrefix(d, 1) == 1);
  assert(CompletedResolvePrefix(d, 2) == 2);
  assert(CompletedResolvePrefix(d, 3) == 0);
  d.consumer = ConsumerKind::kTexture;
  assert(!CompletedResolvePrefix(d, 2));
  d.consumer = ConsumerKind::kHostCpuRead;
  d.selected[2].submission = 0;
  assert(!CompletedResolvePrefix(d, 2));
  d.selected[2].submission = 3;
  d.selected[2].state = TransitState::kPendingMemexport;
  assert(!CompletedResolvePrefix(d, 2));
  d.selected[2].state = TransitState::kGpuCurrentShared;
  add(66000, 1, 4); // Disjoint bytes but same tracking page as second.
  assert(CompletedResolvePrefix(d, 2) == 1);
  add(65535, 2, 4); // Overlap both older writers.
  assert(!CompletedResolvePrefix(d, 2));
  d.selected.clear();
  add(0,1,1);
  add(65536,1,2);
  d.selected.back().sequence = 1;
  assert(!CompletedResolvePrefix(d, 1));
  d.selected.clear();
  add(0, 1<<20, 1);
  add(1<<20, 1<<20, 2);
  add(2<<20, 1<<20, 3);
  add(3<<20, 1<<20, 4);
  assert(ResolveWakeup(d, 0, 4)==2);
  assert(ResolveWakeup(d, 1, 4)==3);
  assert(!ResolveWakeup(d, 3, 4));
  assert(!ResolveWakeup(d, 0, 5));
  d.selected.back().state = TransitState::kPendingMemexport;
  assert(!ResolveWakeup(d, 0, 4));
  d.selected.back().state = TransitState::kGpuCurrentShared;
  d.selected[2].submission = 1;
  assert(!ResolveWakeup(d, 0, 4));
  d.selected.clear();
  add(0, (1<<20)+1, 1);
  add((1<<20)+2, 16, 2);
  assert(!ResolveWakeup(d, 0, 2));  // Last tracking page is shared.
  add(2<<20, 64, 3);
  assert(ResolveWakeup(d, 0, 3)==2);
  std::mt19937 g(8);
  for (int n=0; n<10000; ++n) {
    d.selected.clear();
    unsigned count = 2 + g()%20;
    unsigned done = 1 + g()%(count-1);
    bool occupied[128] = {};
    for (unsigned i=0; i<count; ++i) {
      unsigned start = g()%(120*65536);
      unsigned size = 1+g()%131072;
      add(start,size,i+1);
      if (i>=done)
        for (unsigned j=start/65536; j<=(start+size-1)/65536; ++j) occupied[j]=true;
    }
    unsigned expected = done;
    for (unsigned i=0; i<expected; ++i) {
      auto r=d.selected[i].range;
      for (unsigned j=r.start()/65536; j<=(r.end()-1)/65536; ++j)
        if (occupied[j]) expected=i;
    }
    assert(CompletedResolvePrefix(d, done)==expected);
    const auto wake = ResolveWakeup(d, done, count);
    if (wake) {
      assert(wake > done && wake < count);
      assert(CompletedResolvePrefix(d, wake)==wake);
      for (size_t j=0; j<wake; ++j) {
        auto a=d.selected[j].range;
        for (size_t k=wake; k<count; ++k) {
          auto b=d.selected[k].range;
          assert((a.end()-1)/65536 < b.start()/65536 ||
                 (b.end()-1)/65536 < a.start()/65536);
        }
      }
    }
  }
  puts("Publication overlap boundary and 10,000 randomized cases passed");
}
