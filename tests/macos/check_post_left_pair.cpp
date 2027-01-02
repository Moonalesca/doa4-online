#include "rex/graphics/metal/metal_post_left_pair.h"
#include <cassert>
#include <cstdio>
#include <initializer_list>
using namespace rex::graphics::metal;
static PostLeftResolveShape Shape(bool depth) {
 PostLeftResolveShape r{};r.depth=depth;r.base=r.extent_start=depth?0x0B631000:0x08E62000;
 r.extent_bytes=3686400;r.width=640;r.height=720;r.pitch=1280;r.source_base=depth?736:0;
 r.source_pitch=8;r.source_msaa=1;r.format=depth?22:6;r.endian=depth?2:0;r.sample=depth?0:4;r.swap=depth?0:1;return r;
}
int main(){
 const auto D=PostLeftPart::kDepth,C=PostLeftPart::kColor,N=PostLeftPart::kNone;
 assert(ClassifyPostLeftResolve(Shape(true))==D&&ClassifyPostLeftResolve(Shape(false))==C);
 auto r=Shape(false);r.base+=0x14000;r.extent_start=r.base;assert(ClassifyPostLeftResolve(r)==N);
 r=Shape(false);r.base=r.extent_start=0x1F90F000;assert(ClassifyPostLeftResolve(r)==N&&ClassifyPostLeftResolve(r,true)==C);
 r.base=r.extent_start=0x1F923000;assert(ClassifyPostLeftResolve(r,true)==N);
 r=Shape(false);r.base=r.extent_start=0x1F90F000;r.sample=0;assert(ClassifyPostLeftResolve(r,true)==N);
 r=Shape(true);r.source_msaa=0;assert(ClassifyPostLeftResolve(r)==N);r=Shape(false);r.dest_y=1;assert(ClassifyPostLeftResolve(r)==N);
 r=Shape(false);r.endian=2;assert(ClassifyPostLeftResolve(r)==N);r=Shape(true);r.extent_bytes--;assert(ClassifyPostLeftResolve(r)==N);
 for(bool order:{false,true}){PostLeftPair p;p.Arm(100);auto a=order?D:C,b=order?C:D;
   assert(p.Begin(a,101,800,20));assert(p.Finish(a,102,800,21,true)&&p.waiting_second());
   assert(p.Begin(b,102,800,21));assert(p.Finish(b,102,800,22,true)&&p.ready());
   assert(p.ConsumeReady(102,800,22)&&!p.active()&&!p.ConsumeReady(102,800,22));}
 PostLeftPair p;auto first=[&]{p.Arm(100);assert(p.Begin(D,101,800,20));assert(p.Finish(D,102,800,21,true));};
 // D,D,C is the observed combat sequence; both depth records must be
 // successfully registered at monotonically successive exact authority ids.
 first();assert(p.Begin(D,102,800,21));assert(p.Finish(D,102,800,22,true));
 assert(p.waiting_second()&&p.depth_count()==2&&!p.ready());
 assert(p.Begin(C,102,800,22));assert(p.Finish(C,102,800,23,true));
 assert(p.ready()&&p.ConsumeReady(102,800,23)&&!p.active());
 first();assert(p.Begin(D,102,800,21));assert(p.Finish(D,102,800,22,true));
 assert(!p.Begin(D,102,800,22)&&!p.active()); // third duplicate depth
 first();assert(!p.Begin(D,103,800,21)); // duplicate across tags
 first();assert(!p.Begin(D,102,801,21)); // intervening draw
 first();assert(!p.Begin(D,102,800,22)); // intervening writer
 first();assert(p.Begin(D,102,800,21));assert(!p.Finish(D,102,800,22,false));
 first();assert(p.Begin(D,102,800,21));assert(!p.Finish(D,102,800,23,true)); // missing seq
 p.Arm(100);assert(p.Begin(C,101,800,20));assert(p.Finish(C,102,800,21,true));
 assert(!p.Begin(C,102,800,21)&&!p.active()); // duplicate color
 first();assert(!p.Begin(C,103,800,21));
 first();assert(!p.Begin(C,102,801,21));first();assert(!p.Begin(C,102,800,22));
 first();assert(p.Begin(C,102,800,21));assert(!p.Finish(C,102,800,22,false)&&!p.active());
 first();assert(p.Begin(C,102,800,21));assert(!p.Finish(C,103,800,22,true)&&!p.active());
 first();assert(p.Begin(C,102,800,21));assert(p.Finish(C,102,800,22,true));assert(!p.ConsumeReady(103,800,22));
 // Mapped (effect-map kickoff) admission is independent of unmapped;
 // all safety/workload guards are mandatory, and a live trial wins.
 MappedPostLeftGate g{true,true,true,true,true,false,false,true,false,false,false,1600};
 assert(CanArmMappedPostLeft(g));auto bad=g;bad.enabled=false;assert(!CanArmMappedPostLeft(bad));
 bad=g;bad.boundary=false;assert(!CanArmMappedPostLeft(bad));bad=g;bad.overlap=false;assert(!CanArmMappedPostLeft(bad));
 bad=g;bad.async=false;assert(!CanArmMappedPostLeft(bad));bad=g;bad.lagging=false;assert(!CanArmMappedPostLeft(bad));
 bad=g;bad.query=true;assert(!CanArmMappedPostLeft(bad));bad=g;bad.fault=true;assert(!CanArmMappedPostLeft(bad));
 bad=g;bad.tagged=false;assert(!CanArmMappedPostLeft(bad));bad=g;bad.armed=true;assert(!CanArmMappedPostLeft(bad));
 bad=g;bad.right_pending=true;assert(!CanArmMappedPostLeft(bad));bad=g;bad.trial_busy=true;assert(!CanArmMappedPostLeft(bad));
 bad=g;bad.previous_draws=1439;assert(!CanArmMappedPostLeft(bad));
 assert(PostLeftTrialAllowsCommit(false,true)&&!PostLeftTrialAllowsCommit(true,true)&&PostLeftTrialAllowsCommit(true,false));
 bool left=true,right=true;assert(!ReplaceMappedRightSplit(false,true,left,right)&&left&&right);
 assert(!ReplaceMappedRightSplit(true,false,left,right)&&left&&right);
 assert(ReplaceMappedRightSplit(true,true,left,right)&&!left&&!right);
 assert(!ReplaceMappedRightSplit(true,true,left,right)&&!left&&!right);
 p.Arm(100,true);assert(p.mapped()&&p.Begin(D,101,800,20)&&p.Finish(D,102,800,21,true));
 assert(p.mapped()&&p.Begin(D,102,800,21)&&p.Finish(D,102,800,22,true));
 assert(p.Begin(C,102,800,22)&&p.Finish(C,102,800,23,true)&&p.ready()&&p.mapped());
 assert(p.ConsumeReady(102,800,23)&&!p.mapped()&&!p.active());p.Arm(100);assert(!p.mapped());
 puts("post-left pair: exact shape, DDC, chronology, one-shot, mapped gate/trial and no-stacked-split replacement passed");
}
