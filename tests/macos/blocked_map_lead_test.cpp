#include "rex/graphics/metal/metal_blocked_map_lead.h"
#include <cassert>
#include <cstdio>
using namespace rex::graphics::metal;
void arm(BlockedMapLead& p) {
 for(unsigned i=0;i<4;++i) {
  assert(!p.Eligible(1900,true));
  p.NoteCommit(850);
  assert(!p.Eligible(1900,true));
  p.Observe(1900,18.6,true);
  p.FinishFrame();
 }
 assert(p.Eligible(1900,true));
 assert(!p.Eligible(1900,false));
}
int main() {
 for(unsigned f=0;f<250;++f)for(unsigned d=0;d<=f+1;++d) {
  BlockedMapLeadGate g{f,d,640,1,true,false,false,true,false,false,true,true};
  assert(g.Closed()==(d>=4&&d<=f&&f<=64));
  g.pass_open=true;
  assert(g.Live()==(d>=96&&d<=240&&d<=f&&f<=240&&d%16==0));
 }
 BlockedMapLeadGate g{106,96,640,1,true,true,false,true,false,false,true,true};
 assert(g.Live());g.query=true;assert(!g.Live());g.query=false;g.logical_query=true;assert(!g.Live());
 g.logical_query=false;g.queue_idle=false;assert(!g.Live());g.queue_idle=true;g.safe=false;assert(!g.Live());
 g.safe=true;g.existing_kickoff=true;assert(!g.Live());g.existing_kickoff=false;
 g.live_enabled=false;assert(!g.Live());g.live_enabled=true;g.maps_pending=false;assert(!g.Live());
 g.maps_pending=true;g.msaa=0;assert(!g.Live());g.msaa=1;g.pitch=1280;assert(!g.Live());
 assert(BlockedMapLeadPrefix(nullptr)==96);
 for(const char* invalid : {"","0","096","240","256","160 ","160x","-1"})
   assert(BlockedMapLeadPrefix(invalid)==96);
 assert(BlockedMapLeadPrefix("128")==128&&BlockedMapLeadPrefix("160")==160&&
        BlockedMapLeadPrefix("192")==192&&BlockedMapLeadPrefix("224")==224);
 for(unsigned target : {96u,128u,160u,192u,224u}) {
   BlockedMapLeadGate g2{target+4,target,640,1,true,true,false,true,false,false,true,true,target};
   assert(g2.Live());g2.frame_draws=target+3;g2.batch_draws=target-1;assert(!g2.Live());
   g2.frame_draws=241;g2.batch_draws=target;assert(!g2.Live());
 }
 BlockedMapLead p;arm(p);
 p.NoteCommit(96);p.MarkLead(true);assert(p.live_committed);p.right_armed=p.right_committed=true;p.Observe(1900,16.7,true);p.FinishFrame();
 assert(!p.live_committed&&!p.right_armed&&!p.right_committed);
 assert(p.Eligible(1900,false)&&p.lease==4095);
 for(unsigned i=0;i<128;++i) {
  assert(p.Eligible(1900,false));p.NoteCommit(96);p.MarkLead();assert(!p.Eligible(1900,true));
  p.Observe(1900,16.7,true);p.FinishFrame();
 }
 assert(p.Eligible(1900,false)&&p.splits==64);
 for(unsigned i=0;i<8;++i){p.NoteCommit(850);p.Observe(1900,18.6,true);p.FinishFrame();}
 assert(p.blocked&&!p.Eligible(1900,true));
 p.Observe(900,16.7,true);p.FinishFrame();assert(!p.blocked);
 arm(p);for(unsigned i=0;i<64;++i){p.NoteCommit(96);p.MarkLead();p.Observe(1900,18.6,true);p.FinishFrame();}
 assert(p.blocked&&!p.Eligible(1900,true));
 p={};arm(p);p.NoteCommit(96);p.MarkLead();p.Observe(1900,16.7,true);p.FinishFrame();
 assert(p.Eligible(1900,false));p.FinishFrame();assert(!p.Eligible(1900,true));
 p={};arm(p);p.NoteCommit(96);p.MarkLead();p.Observe(1900,16.7,false);p.FinishFrame();assert(!p.Eligible(1900,true));
 puts("Blocked map lead: exhaustive first-prefix gate, geometry-count tolerance, one-shot, 4-frame admission, lease/miss/no-gain/fault/suppression passed");
}
