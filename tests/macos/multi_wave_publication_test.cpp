#include "rex/graphics/metal/metal_publication_components.h"
#include <cassert>
#include <cstdio>
#include <set>
using namespace rex::graphics::metal;
static PendingProducer rec(uint32_t start,uint32_t bytes,uint64_t tag,uint64_t seq,TransitState state=TransitState::kGpuCurrentShared){return {*GuestRange::FromBaseLength(start,bytes),state,tag,seq};}
int main(){
 ConsumerDecision d;d.consumer=ConsumerKind::kHostCpuRead;
 // A/C/E overlap through page-rounded transitive edges despite their
 // chronology. B and D are independent, though they precede a late A/E.
 d.selected={rec(0x1000,0x1000,1,1),rec(0x400000,0x200000,2,2),rec(0xf000,0x2000,3,3),rec(0x800000,0x100000,4,4),rec(0x10000,0x1000,5,5)};
 auto p=BuildPublicationComponents(d,5);assert(p.valid&&p.groups.size()==3);
 assert((p.groups[0].members==std::vector<size_t>{0,2,4})&&p.groups[0].page_first==0&&p.groups[0].page_end==2&&p.groups[0].final_tag==5);
 assert(ReadyPublicationComponents(p,2).groups==1&&ReadyPublicationComponents(p,2).bytes==0x200000);
 assert(PublicationComponentWakeup(p,0,5)==2&&PublicationComponentWakeup(p,2,5)==0);
 assert(CompletedResolvePrefix(d,2)==0); // prefix blocked by later same-page writers
 auto split=SplitPublicationComponents(d,p,2,5);
 assert(split.valid&&split.ready.size()==1&&split.ready[0].sequence==2&&split.remaining.size()==4);
 assert(split.remaining[0].sequence==1&&split.remaining[1].sequence==3&&split.remaining[2].sequence==4&&split.remaining[3].sequence==5);
 assert(!SplitPublicationComponents(d,p,0,5).valid&&!SplitPublicationComponents(d,p,5,5).valid);
 // A stop on failure may retire only the preceding successful records in the
 // selected batch, and cannot subsequently publish the untouched remainder.
 auto batches=SplitPublicationComponents(d,p,4,5);assert(batches.valid&&batches.ready.size()==2);
 ConsumerDecision ready;ready.consumer=d.consumer;ready.selected=batches.ready;
 unsigned calls=0;auto report=DrainSelectedProducers(ready,[&](const PendingProducer&){ProducerDrainOutcome o;if(++calls==1)o.drained_records=1;return o;});
 assert(calls==2&&report.drained_records==1&&!ConsumerPublicationComplete(ready,report));
 // Exhaust patterned intervals to prove no component pair overlaps pages
 // and every chronological index occurs once.
 for(unsigned mask=0;mask<1024;++mask){d.selected.clear();for(unsigned i=0;i<5;++i){unsigned a=(mask>>(i*2))&3;d.selected.push_back(rec(a*0x10000+(i&1?0xff00:0x100),i&1?0x200:0x400,i+1,i+1));}p=BuildPublicationComponents(d,5);assert(p.valid);std::set<size_t> seen;uint32_t prev=0;for(const auto& g:p.groups){assert(g.page_first>=prev);prev=g.page_end;size_t prior=0;bool first=true;uint64_t final=0;for(size_t i:g.members){assert(first||i>prior);first=false;prior=i;assert(seen.insert(i).second);const auto& r=d.selected[i];assert((r.range.start()>>16)>=g.page_first&&((r.range.end()-1)>>16)<g.page_end);final=std::max(final,r.submission);}assert(final==g.final_tag);}assert(seen.size()==5);}
 d.selected={rec(0x1000,0x1000,1,1),rec(0x20000,0x1000,2,2,TransitState::kPendingMemexport)};assert(!BuildPublicationComponents(d,2).valid);
 d.selected[1]=rec(0x20000,0x1000,0,2);assert(!BuildPublicationComponents(d,2).valid);
 d.selected[1]=rec(0x20000,0x1000,1,1);assert(!BuildPublicationComponents(d,2).valid);
 // Two 4KiB-aligned overlapping depth records in a 16KiB host page:
 // ordinary RAM publication is allowed at the component cut, but foreign
 // GPU buffer head/tail writes must be deferred until later GPU readers end.
 DeferredPublicationFragments queued;
 std::vector<uint8_t> ram(0x10000,0x11),gpu(0x10000,0x22);
 assert(queued.Begin(12));
 queued.Add(0,0x1000);queued.Add(0x3000,0x1000);queued.Add(0,0x1000);
 queued.Seal();assert(queued.tag()==12&&!queued.Begin(13));
 unsigned flushes=0;auto apply=[&](const auto& rs){++flushes;assert(rs.size()==3&&rs[0].start==0&&rs[1].start==0x3000&&rs[2].start==0);for(auto r:rs)std::copy_n(ram.begin()+r.start,r.length,gpu.begin()+r.start);return true;};
 assert(!queued.Flush(10,apply)&&flushes==0&&gpu[0]==0x22&&queued.tag()==12);
 assert(!queued.Flush(12,[&](const auto&){return false;})&&queued.tag()==12&&gpu[0]==0x22);
 // Source is read at real completion/retry, not captured from stale RAM.
 ram[0]=0x33;ram[0x3000]=0x44;assert(queued.Flush(12,apply)&&flushes==1&&queued.tag()==0);
 assert(gpu[0]==0x33&&gpu[0x3000]==0x44&&gpu[0x1000]==0x22&&gpu[0x2000]==0x22);
 assert(queued.Begin(13));queued.Seal();assert(queued.tag()==0&&queued.Flush(0,apply)&&flushes==1);
 // Rebuild the plan after each complete disjoint cohort, preserving the
 // final requirement and no duplicates. Recorded heavy combat shape:
 // 14.4MiB depth early, 1MiB auxiliary middle, 5.5MiB late effects,
 // and 14.2MiB final color. No need to copy the final color early.
 d.selected={rec(0xB630000,0x396000,2,1),rec(0xE5D0000,0x40000,5,2),
             rec(0xE610000,0xC0000,5,3),rec(0xB290000,0x2E9000,8,4),
             rec(0x8E60000,0x390000,10,5)};
 auto cut=PublicationComponentCut(BuildPublicationComponents(d,10),0,10,0x200000);
 assert(cut==2);
 auto wave1=SplitPublicationComponents(d,BuildPublicationComponents(d,10),cut,10);
 assert(wave1.valid&&wave1.ready.size()==1&&wave1.ready[0].sequence==1);
 d.selected=wave1.remaining;
 cut=PublicationComponentCut(BuildPublicationComponents(d,10),4,10,0x100000);
 assert(cut==5);
 auto wave2=SplitPublicationComponents(d,BuildPublicationComponents(d,10),cut,10);
 assert(wave2.valid&&wave2.ready.size()==2&&wave2.ready[0].sequence==2&&wave2.ready[1].sequence==3);
 d.selected=wave2.remaining;
 cut=PublicationComponentCut(BuildPublicationComponents(d,10),5,10,0x100000);
 assert(cut==8);
 auto wave3=SplitPublicationComponents(d,BuildPublicationComponents(d,10),cut,10);
 assert(wave3.valid&&wave3.ready.size()==1&&wave3.ready[0].sequence==4);
 d.selected=wave3.remaining;
 assert(d.selected.size()==1&&d.selected[0].sequence==5);
 assert(!PublicationComponentCut(BuildPublicationComponents(d,10),8,10,0x100000));
 assert(!PublicationComponentCut(BuildPublicationComponents(d,10),10,10,0x100000));
 // The fragment queue can collect across multiple independent waves, but
 // cannot physically reassert any fragment while earlier waves wait.
 DeferredPublicationFragments waves;assert(waves.Begin(10));
 waves.Add(0x1000,0x1000);assert(!waves.Flush(10,[&](const auto&){return true;}));
 waves.Add(0x3000,0x1000);waves.Seal();
 assert(!waves.Flush(8,[&](const auto&){return true;}));
 assert(waves.Flush(10,[&](const auto& rs){return rs.size()==2&&rs[0].start==0x1000&&rs[1].start==0x3000;}));
 puts("multi-wave publication: exact three independent cohorts, final color gate, no duplicate retirements, fragment collection across waves passed");
 puts("publication components: 1024 transitive page-layouts, exact chronology partition, early independent wake, deferred shared fragment timeout/retry and source refresh passed");
}
