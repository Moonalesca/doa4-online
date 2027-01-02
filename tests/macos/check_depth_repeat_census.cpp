#include "rex/graphics/metal/metal_depth_repeat_census.h"
#include <cassert>
#include <cstdio>
using namespace rex::graphics::metal;
int main(){
 DepthRepeatObservation a{};a.valid=true;a.frame=16;a.copy=1;a.geometry=100;a.draw=224;a.tag=321;a.sequence=17;
 a.source=0x1000;a.shared=0x2000;a.shared_mirror=true;a.authority={77,123,11};
 a.shape={0x0B631000,0x0B631000,3686400,640,720,1280,0,0,736,8,1,0,0,0,0,2,22,1};
 auto b=a;b.copy=2;b.sequence=18;b.previous_pending=true;assert(ClassifyDepthRepeat(a,b).strict_candidate);
 b.clear_depth=true;assert(ClassifyDepthRepeat(a,b).strict_candidate); // clear follows this copy
 auto x=a;x.clear_depth=true;assert(!ClassifyDepthRepeat(x,b).strict_candidate);x=a;x.clear_color=true;assert(!ClassifyDepthRepeat(x,b).strict_candidate);
 x=b;x.geometry++;assert(!ClassifyDepthRepeat(a,x).strict_candidate);x=b;x.draw++;assert(!ClassifyDepthRepeat(a,x).strict_candidate);
 x=b;x.copy++;assert(!ClassifyDepthRepeat(a,x).adjacent);x=b;x.frame++;assert(!ClassifyDepthRepeat(a,x).adjacent);
 x=b;x.authority.max_order++;assert(!ClassifyDepthRepeat(a,x).strict_candidate);x=b;x.authority.version++;assert(!ClassifyDepthRepeat(a,x).strict_candidate);
 x=b;x.source++;assert(!ClassifyDepthRepeat(a,x).strict_candidate);x=b;x.shape.base+=0x14000;assert(!ClassifyDepthRepeat(a,x).strict_candidate);
 x=b;x.tag++;assert(!ClassifyDepthRepeat(a,x).strict_candidate);x=b;x.sequence++;assert(!ClassifyDepthRepeat(a,x).strict_candidate);
 x=b;x.previous_pending=false;assert(!ClassifyDepthRepeat(a,x).strict_candidate);x=b;x.uploaded_pages=1;assert(!ClassifyDepthRepeat(a,x).strict_candidate);
 x=b;x.shared_mirror=false;assert(!ClassifyDepthRepeat(a,x).strict_candidate);x=b;x.forward=1;x.forward_encoded=true;assert(!ClassifyDepthRepeat(a,x).strict_candidate);

 // A genuine kernel plus two same-CB logical resolves: preserve real anchor.
 a.shape.height_aligned=736;a.shape.extent_length=a.shape.extent_bytes;
 a.clear_color=a.clear_depth=false;b=a;b.copy=2;b.sequence=18;b.previous_pending=true;
 DepthRepeatDispatchContext first{0x1234,true,true,false};
 DepthRepeatDispatchContext next{0x1234,true,true,true};
 DepthRepeatDispatchState s;
 s.Copy(a.frame);assert(s.copy==1);
 assert(IsExactDepthRepeatStrip(a.shape));assert(!s.CanSkip(a,first));
 s.Record(a,first,true);assert(s.anchor_sequence==17);
 s.Copy(a.frame);assert(s.CanSkip(b,next));
 s.Record(b,next,false);assert(s.anchor_sequence==17&&s.previous.sequence==18);
 auto c=b;c.copy=3;c.sequence=19;s.Copy(a.frame);assert(s.CanSkip(c,next));
 s.Record(c,next,false);assert(s.anchor_sequence==17&&s.previous.sequence==19);
 // The dispatch context is part of the proof, not inferred from equal shape.
 auto d=c;d.copy=4;d.sequence=20;auto bad=next;bad.anchor_pending=false;
 assert(!s.CanSkip(d,bad));bad=next;bad.open_unenqueued=false;
 assert(!s.CanSkip(d,bad));bad=next;bad.no_intervening_writers=false;
 assert(!s.CanSkip(d,bad));bad=next;bad.command_buffer++;
 assert(!s.CanSkip(d,bad));
 auto wrong=d;wrong.previous_pending=false;assert(!s.CanSkip(wrong,next));
 wrong=d;wrong.shape.height_aligned+=32;assert(!s.CanSkip(wrong,next));
 wrong=d;wrong.shape.extent_length-=4;assert(!s.CanSkip(wrong,next));
 wrong=d;wrong.shape.source_base=720;assert(!s.CanSkip(wrong,next));
 wrong=d;wrong.shape.source_msaa=0;assert(!s.CanSkip(wrong,next));
 // Previous actual dispatch failed, no registration: no anchor.
 DepthRepeatDispatchState fail;fail.Copy(a.frame);fail.Copy(a.frame);
 assert(!fail.CanSkip(b,next));fail.Record(b,next,false);
 assert(!fail.anchor_sequence);
 // Unrelated/failed copy, geometry, independently invalidated staged writer,
 // new frame/CB; each prevents a logical skip.
 fail.Record(a,first,true);wrong=b;wrong.copy=3;
 assert(!fail.CanSkip(wrong,next));
 fail.Geometry(a.frame);assert(!fail.CanSkip(b,next));
 fail.Record(a,first,true);fail.Invalidate();assert(!fail.CanSkip(b,next));
 fail.Record(a,first,true);fail.Copy(a.frame+1);assert(!fail.CanSkip(b,next));
 // A following clear still runs; that logical record cannot seed next skip.
 fail.Record(a,first,true);wrong=b;wrong.clear_depth=true;
 assert(fail.CanSkip(wrong,next));fail.Record(wrong,next,false);
 assert(!fail.CanSkip(c,next));
 // A later real dispatch resets the chain, including fallback after context
 // rejection. Shape whitelist and no real anchor are fail-closed.
 fail.Record(b,next,true);assert(fail.anchor_sequence==18);
 assert(fail.CanSkip(c,next));wrong=b;wrong.shape.base=0x0B630000;
 fail.Record(wrong,next,true);assert(!fail.anchor_sequence);
 puts("depth repeat census + dispatch chain: exact shape, real kernel anchor, same CB, no writers, pending records and clear gates passed");
}
