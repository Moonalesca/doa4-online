#include "rex/graphics/metal/metal_color_repeat_census.h"
#include <cassert>
#include <cstdio>
using namespace rex::graphics::metal;
int main() {
 ColorRepeatObservation a{};
 a.common={true,false,false,false,true,false,32,1,170,740,321,10,
            0x100,0x200,0,0,{71,13,42},
            {0x08E62000,0x08E62000,3768320,1280,720,1280,0,0,
             0,16,0,0,0,0,0,0,6,1,736,3768320}};
 a.params={0,16,45,16,1,0,0,0,0,0,0,false,false};
 a.kind=ClassifyColorRepeatShape(a.common.shape,a.params);
 assert(a.kind==ColorRepeatClass::kScene);
 a.snapshot=0x300;a.snapshot_cb=a.scatter_cb=0x400;a.snapshot_generation=20;
 a.snapshot_tag=321;a.writer_epoch=99;a.open_unenqueued=true;
 a.no_writers=a.complete_snapshot=true;
 auto b=a;b.common.copy++;b.common.sequence++;b.common.previous_pending=true;
 b.snapshot_generation++;
 assert(ClassifyColorRepeat(a,b).strict_no_forward);
 // Every clear/geometry/source/writer/authority/CB/generation failure rejects.
 auto x=a;x.common.clear_color=true;assert(!ClassifyColorRepeat(x,b).strict_no_forward);
 x=a;x.common.clear_depth=true;assert(!ClassifyColorRepeat(x,b).strict_no_forward);
 x=b;x.common.draw++;assert(!ClassifyColorRepeat(a,x).strict_no_forward);
 x=b;x.common.geometry++;assert(!ClassifyColorRepeat(a,x).strict_no_forward);
 x=b;x.common.copy++;assert(!ClassifyColorRepeat(a,x).strict_no_forward);
 x=b;x.common.frame++;assert(!ClassifyColorRepeat(a,x).strict_no_forward);
 x=b;x.common.authority.version++;assert(!ClassifyColorRepeat(a,x).strict_no_forward);
 x=b;x.common.source++;assert(!ClassifyColorRepeat(a,x).strict_no_forward);
 x=b;x.snapshot++;assert(!ClassifyColorRepeat(a,x).strict_no_forward);
 x=b;x.snapshot_generation++;assert(!ClassifyColorRepeat(a,x).strict_no_forward);
 x=b;x.complete_snapshot=false;assert(!ClassifyColorRepeat(a,x).strict_no_forward);
 x=b;x.snapshot_cb++;assert(!ClassifyColorRepeat(a,x).strict_no_forward);
 x=b;x.scatter_cb++;assert(!ClassifyColorRepeat(a,x).strict_no_forward);
 x=b;x.snapshot_tag++;assert(!ClassifyColorRepeat(a,x).strict_no_forward);
 x=b;x.open_unenqueued=false;assert(!ClassifyColorRepeat(a,x).strict_no_forward);
 x=b;x.common.tag++;assert(!ClassifyColorRepeat(a,x).strict_no_forward);
 x=b;x.common.sequence++;assert(!ClassifyColorRepeat(a,x).strict_no_forward);
 x=b;x.writer_epoch++;assert(!ClassifyColorRepeat(a,x).strict_no_forward);
 x=b;x.no_writers=false;assert(!ClassifyColorRepeat(a,x).strict_no_forward);
 x=b;x.common.previous_pending=false;assert(!ClassifyColorRepeat(a,x).strict_no_forward);
 x=b;x.common.uploaded_pages=1;assert(!ClassifyColorRepeat(a,x).strict_no_forward);
 x=b;x.common.shared++;assert(!ClassifyColorRepeat(a,x).strict_no_forward);
 x=b;x.params.raw=true;assert(!ClassifyColorRepeat(a,x).strict_no_forward);
 // All exact forward metadata must match; this remains a separate observation.
 auto fa=a,fb=b;fa.common.forward=fb.common.forward=0x500;
 fa.common.forward_encoded=fb.common.forward_encoded=true;
 fa.forward=fb.forward={0x600,0x500,1,0,1280,720,0,0x08E62000,3768320,true,true};
 auto v=ClassifyColorRepeat(fa,fb);assert(!v.strict_no_forward&&v.identical_forward_candidate);
 fb.forward.endian++;assert(!ClassifyColorRepeat(fa,fb).identical_forward_candidate);
 fb.forward=fa.forward;fb.forward.full_cover=false;
 assert(!ClassifyColorRepeat(fa,fb).identical_forward_candidate);
 auto s=a.common.shape;auto p=a.params;s.base=s.extent_start=0x1F90F000;
 assert(ClassifyColorRepeatShape(s,p)==ColorRepeatClass::kScene);
 s.source_msaa=1;assert(ClassifyColorRepeatShape(s,p)==ColorRepeatClass::kNone);
 s=a.common.shape;s.base=s.extent_start=0x1C78A000;
 s.extent_bytes=s.extent_length=262144;s.width=s.height=s.pitch=s.height_aligned=256;
 s.source_base=1440;s.source_pitch=4;s.endian=2;
 p.span_base=1440;p.span_row_length=p.span_pitch=4;p.span_rows=16;
 assert(ClassifyColorRepeatShape(s,p)==ColorRepeatClass::kMap);
 p.raw=true;assert(ClassifyColorRepeatShape(s,p)==ColorRepeatClass::kMap);
 s.extent_bytes--;assert(ClassifyColorRepeatShape(s,p)==ColorRepeatClass::kNone);
 puts("color repeat census: exact scene/maps, source, generation, CB, writers, clear and forward candidates passed");
}
