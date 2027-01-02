#include <rex/graphics/metal/metal_in_pass_resolve.h>
#include <cassert>
#include <cstdio>
using namespace in_pass_resolve;
static Shape shape() {
  Shape s;
  s.apple_1x=s.open_render=s.single_owner=s.direct_rgba8=
      s.no_pending_materialize=s.scatter_preflight=s.resident_resources=
      s.snapshot_exact=s.forward_exact=s.source_swapped=true;
  s.host_scale=3;s.samples=1;s.width=s.height=s.pitch=512;
  s.source_host_w=1680;s.source_host_h=1536;
  s.format=4;s.bpp_log2=1;s.exp_bias=1;
  s.guest={0x10000,0x90000};s.attached_source=s.owner_source=1;
  s.snapshot=2;s.forward=3;
  return s;
}
int main() {
  Shape s=shape(); assert(Eligible(s));
#define REJECT(field,value) {Shape b=s;b.field=value;assert(!Eligible(b));}
  REJECT(apple_1x,false);REJECT(open_render,false);REJECT(single_owner,false);
  REJECT(direct_rgba8,false);REJECT(no_pending_materialize,false);
  REJECT(scatter_preflight,false);REJECT(resident_resources,false);
  REJECT(snapshot_exact,false);REJECT(forward_exact,false);
  REJECT(query_open,true);REJECT(clear_color,true);REJECT(clear_depth,true);
  REJECT(raw_copy,true);REJECT(verify,true);REJECT(array_or_layer,true);
  REJECT(source_swapped,false);REJECT(host_scale,2);REJECT(samples,2);
  REJECT(sample,1);REJECT(width,513);REJECT(height,511);REJECT(pitch,544);
  REJECT(source_x,8);REJECT(source_y,8);REJECT(dest_x,8);REJECT(dest_y,8);
  REJECT(source_host_w,1535);REJECT(source_host_h,1535);
  REJECT(format,6);REJECT(bpp_log2,2);REJECT(dest_number,1);
  REJECT(dest_endian,2);REJECT(fetch_endian,2);REJECT(exp_bias,2.0f);
  REJECT(owner_source,7);REJECT(snapshot,1);REJECT(forward,2);
#undef REJECT
  {Shape b=s;b.guest.begin++;b.guest.end++;assert(!Eligible(b));}
  Planner p;
  p.NotePriorRange({0x20000,0x20004});assert(!p.CanEncode(s));p.EndPass();
  // Guest bytes disjoint but bridge coverage overlaps.
  p.NotePriorRange({0xA0000,0xA1000});assert(!p.CanEncode(s));p.EndPass();
  p.NotePriorResource(s.forward);assert(!p.CanEncode(s));p.EndPass();
  p.NotePriorResource(s.snapshot);assert(!p.CanEncode(s));p.EndPass();
  p.NotePriorUnknown();assert(!p.CanEncode(s));p.EndPass();
  p.NotePriorRange({0x120000,0x130000});
  p.NotePriorResource(0xAA00);assert(p.CanEncode(s));p.EndPass();
  assert(p.NoteEncoded(s));
  assert(p.Before(Access{{0x90000,0xA0000}})==Boundary::KeepPass);
  assert(p.BeforeTexture({0x90000,0xA0000})==Boundary::EndPass);
  assert(p.BeforeTexture({0x110000,0x120000})==Boundary::KeepPass);
  assert(p.Before(Access{{0x8FFFF,0x90001}})==Boundary::EndPass);
  assert(p.Before(Access{{0x10000,0x10001},0,true})==Boundary::CommitAndWait);
  assert(p.Before(Access{{},2})==Boundary::EndPass);
  assert(p.Before(Access{{},3})==Boundary::EndPass);
  assert(p.Before(Access{{},1})==Boundary::KeepPass); // source later draw
  assert(p.Before(Access{{},0,false,true})==Boundary::EndPass);
  assert(p.Before(Access{{},0,true,false,true})==Boundary::CommitAndWait);
  assert(p.Before(Access{{},0,false,false,false,true})==Boundary::EndPass);
  assert(p.Before(Access{{},0,false,false,false,false,true})==Boundary::EndPass);
  assert(!p.NoteEncoded(s));
  Shape t=s;t.guest={0x90000,0x110000};t.snapshot=4;t.forward=5;
  assert(p.NoteEncoded(t));
  t.guest={0x110000,0x190000};t.snapshot=3;t.forward=7;
  assert(!p.NoteEncoded(t)); // alias allocation across roles
  p.EndPass(); assert(p.NoteEncoded(s));
  p.EndPass();
  for(size_t i=0;i<Planner::kCapacity;++i) {
    t=s;t.guest={0x10000+i*0x80000,0x90000+i*0x80000};
    t.snapshot=10+i*2;t.forward=t.snapshot+1;assert(p.NoteEncoded(t));
  }
  t.guest={0x2100000,0x2180000};t.snapshot=1024;t.forward=1025;
  assert(!p.NoteEncoded(t));
  puts("in-pass resolve eligibility and dependency model: PASS");
}
