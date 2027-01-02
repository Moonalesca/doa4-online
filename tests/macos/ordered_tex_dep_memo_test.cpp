// Portable CPU regression for the exact ordered texture dependency memo.
// Run against applied SDK header (or isolated candidate for review):
// clang++ -std=c++23 -DREX_PHYSICAL_OFFSET_IN_CODE=1 -O2 -I "$SDK/include" \
//   -I "$SDK/src" -I . \
//   ordered_tex_dep_memo_test.cpp -o ordered_tex_dep_memo_test
// ./ordered_tex_dep_memo_test
#if __has_include("rex/graphics/metal/metal_ordered_texture_dependency_memo.h")
#include "rex/graphics/metal/metal_ordered_texture_dependency_memo.h"
#else
#include "metal_ordered_texture_dependency_memo.h"
#endif
#include <cstdlib>
#include <iostream>

using namespace rex::graphics::metal;
namespace {
size_t tests=0;
void expect(bool actual, bool wanted, const char* name) {
  ++tests;
  if (actual != wanted) {
    std::cerr << "FAIL " << name << " actual=" << actual << " wanted=" << wanted << '\n';
    std::exit(1);
  }
}
GuestRange range(uint32_t base,uint32_t size) {
  return *GuestRange::FromExactBaseLength(base,size);
}
void stamp_tests() {
  const OrderedTextureDependencyStamp stamp{1,2,7,6,5,4,3,0,3,3,false,false};
  expect(stamp.eligible(),true,"eligible");
  expect(OrderedTextureDependencyReusable(stamp,stamp),true,"identical");
  auto mutation=[&](auto member,auto value,const char*name) {
    auto changed=stamp; changed.*member=value;
    expect(OrderedTextureDependencyReusable(stamp,changed),false,name);
  };
  using S=OrderedTextureDependencyStamp;
  mutation(&S::texture_cache,uintptr_t(100),"texture cache identity");
  mutation(&S::shared_texture_cache,uintptr_t(300),"shared cache identity");
  mutation(&S::authority_sequence,uint64_t(8),"new producer same count");
  mutation(&S::registry_epoch,uint64_t(7),"registry update");
  mutation(&S::binding_generation,uint64_t(6),"binding retired");
  mutation(&S::encoding_submission,uint64_t(5),"submission boundary");
  mutation(&S::writebacks,size_t(2),"partial drain");
  mutation(&S::memexports,size_t(1),"memexport producer");
  mutation(&S::scale_x,uint32_t(2),"scale X");
  mutation(&S::scale_y,uint32_t(2),"scale Y");
  mutation(&S::allow_invalid_fetch,true,"invalid fetch policy");
  mutation(&S::invalidations,true,"queued invalidation");
  auto bad=stamp;
  bad.texture_cache=0; expect(bad.eligible(),false,"missing texture cache");
  bad=stamp; bad.shared_texture_cache=0; expect(bad.eligible(),false,"missing shared cache");
  bad=stamp; bad.encoding_submission=0; expect(bad.eligible(),false,"untagged encoding");
  bad=stamp; bad.writebacks=0; expect(bad.eligible(),false,"nothing to order");
  bad=stamp; bad.memexports=1; expect(bad.eligible(),false,"memexport barrier");
  bad=stamp; bad.invalidations=true; expect(bad.eligible(),false,"pending invalidations");
  expect(OrderedTextureDependencyReusable(bad,bad),false,"never reuse invalid state even identical");
}
void decision_tests() {
  GuestRangeSet request_range;
  request_range.Add(range(0x2800,0x800));
  auto request=ConsumerRequest::Uniform(request_range);
  request.access=ConsumerAccess::kSharedBuffer;
  std::vector<PendingProducer> records{{range(0x1000,0x1800),TransitState::kGpuCurrentShared,3,1},
      {range(0x2000,0x1000),TransitState::kGpuCurrentShared,4,2},
      {range(0x5000,0x1000),TransitState::kGpuCurrentShared,5,3}};
  auto decide=[&](uint64_t completed=0,ConsumerKind consumer=ConsumerKind::kTexture){return DecideConsumer(consumer,request,records,completed);};
  auto ordered=decide();
  expect(ordered.selected.size()==2,true,"overlap closure");
  expect(CanMemoizeOrderedTextureDependency(ordered),true,"pure ordered texture");
  for(uint64_t completed=0;completed<=6;++completed) expect(CanMemoizeOrderedTextureDependency(decide(completed)),true,"completion-independent");
  expect(CanMemoizeOrderedTextureDependency(decide(0,ConsumerKind::kVertex)),false,"not texture");
  request.access=ConsumerAccess::kGuestRam;
  expect(CanMemoizeOrderedTextureDependency(decide()),false,"guest RAM must await");
  expect(CanMemoizeOrderedTextureDependency(decide(6)),false,"guest RAM must drain");
  request.access=ConsumerAccess::kSharedBuffer;
  records[0].state=TransitState::kPendingResolve;
  expect(CanMemoizeOrderedTextureDependency(decide()),false,"older mixed predecessor");
  records[0].state=TransitState::kPendingMemexport;
  request.order_memexport_producers=true;
  expect(decide().action==AuthorityAction::kOrderAgainstGpuProducers,true,"actual orderable mixed memexport");
  expect(CanMemoizeOrderedTextureDependency(decide()),false,"must preserve memexport in-pass barrier");
  records[0].state=TransitState::kGpuCurrentShared;
  records[0].submission=0;
  expect(CanMemoizeOrderedTextureDependency(decide()),false,"untagged selected producer");
  records[0].submission=3;
  records[0].sequence=0;
  expect(CanMemoizeOrderedTextureDependency(decide()),false,"unregistered selected producer");
  records[0].sequence=1;
  auto malformed=ordered;
  malformed.await=true;expect(CanMemoizeOrderedTextureDependency(malformed),false,"await side effect");
  malformed=ordered;malformed.drain=true;expect(CanMemoizeOrderedTextureDependency(malformed),false,"drain side effect");
  malformed=ordered;malformed.max_wait_submission=4;expect(CanMemoizeOrderedTextureDependency(malformed),false,"wait tag");
  malformed=ordered;malformed.requires_gpu_ordering=false;expect(CanMemoizeOrderedTextureDependency(malformed),false,"ordering false");
  malformed=ordered;malformed.max_order_submission=6;expect(CanMemoizeOrderedTextureDependency(malformed),false,"bad max order tag");
  malformed=ordered;malformed.selected.clear();expect(CanMemoizeOrderedTextureDependency(malformed),false,"empty selection");
  records.clear();expect(CanMemoizeOrderedTextureDependency(decide()),false,"no dependency preserves negative memo");
}
// Stress the actual production decision with a deterministic mixture of
// ordered resolves, plain resolves, memexports and transitive overlaps. A
// positive memo may drop the completed watermark because it cannot change
// any effect of this decision. The selected sequences and max queue tag
// must still match on recomputation, even across multiple completed tags.
void randomized_completion_test() {
  uint32_t rng=0xACE12923u;
  auto next=[&](){rng^=rng<<13; rng^=rng>>17; rng^=rng<<5; return rng;};
  size_t positive=0, negative=0;
  for(uint32_t i=0;i<4096;++i) {
    std::vector<PendingProducer> records;
    unsigned count=1+next()%12;
    for(unsigned j=0;j<count;++j) {
      auto kind=next()%8;
      auto state=kind<6 ? TransitState::kGpuCurrentShared :
          kind==6 ? TransitState::kPendingResolve : TransitState::kPendingMemexport;
      // Tag zero exercises the rollback refusal, including a selected zero
      // together with a nonzero max tag.
      uint64_t tag=(next()%13==0)?0:1+j/3;
      records.push_back({range(0x1000+(next()%24)*0x100,0x100*(1+next()%5)),state,tag,j+1});
    }
    GuestRangeSet ranges;
    ranges.Add(range(0x1000+(next()%24)*0x100,0x100*(1+next()%7)));
    if(next()%2) ranges.Add(range(0x1000+(next()%24)*0x100,0x100*(1+next()%7)));
    auto request=ConsumerRequest::Uniform(ranges);
    request.access=(next()%4)?ConsumerAccess::kSharedBuffer:ConsumerAccess::kGuestRam;
    request.order_memexport_producers=next()%2;
    auto d=DecideConsumer(ConsumerKind::kTexture,request,records,0);
    bool admission=CanMemoizeOrderedTextureDependency(d);
    if(!admission) { ++negative; continue; }
    ++positive;
    for(uint64_t completed: {uint64_t(1),uint64_t(3),uint64_t(16)}) {
      auto live=DecideConsumer(ConsumerKind::kTexture,request,records,completed);
      expect(CanMemoizeOrderedTextureDependency(live),true,"random positive completion invariance");
      expect(live.max_order_submission==d.max_order_submission,true,"random unchanged tag");
      expect(live.selected.size()==d.selected.size(),true,"random unchanged selected count");
      for(size_t n=0;n<d.selected.size();++n)
        expect(live.selected[n].sequence==d.selected[n].sequence,true,"random unchanged selected identity");
    }
  }
  expect(positive>64,true,"random positive coverage");
  expect(negative>64,true,"random refused coverage");
  std::cout<<"random layouts: "<<positive<<" admitted / "<<negative<<" refused\n";
}
}
int main(){stamp_tests();decision_tests();randomized_completion_test();std::cout<<tests<<" exact stamp/decision gates passed\n";}
