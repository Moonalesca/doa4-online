"""Exercise the Metal submission predicates and a two-strip fight frame."""
from pathlib import Path
import subprocess
import tempfile

sdk = Path(__file__).resolve().parents[2] / "out/sdk-source/rexglue-sdk"
src = (sdk / "src/gpu/xenos/metal/metal_command_processor.mm").read_text()
def extract(start, stop):
    i = src.index(start)
    return src[i:src.index(stop, i)]


# Compile the actual pure submission predicates, not the unrelated
# environment policy helpers inserted between them.
code = "#include <cstdint>\n#include <cassert>\n" + \
    extract("bool Doa4EffectMap(", "bool Doa4ProvenSecondStripEnabled(") + \
    extract("uint32_t Doa4RightTarget(", "bool Doa4PostLeftPairEnabled(") + \
    extract("bool Doa4CompactStrip(", "}  // namespace") + """
int main() {
  for (unsigned mask=0;mask<4;++mask)
    for (unsigned late : {0u,1u,128u,129u,255u})
      for (unsigned prior : {895u,896u,1300u})
        for (unsigned n : {127u,128u,240u,241u})
          assert(Doa4LeadUnmappedScene(prior,n,n,640,late,mask&1,mask&2)
            == (mask==2 && late>=129 && prior>=896 && n>=128 && n<=240));
  assert(!Doa4LeadUnmappedScene(1200,128,129,640,255,false,true));
  assert(!Doa4LeadUnmappedScene(1200,128,128,1280,255,false,true));
  unsigned batch_draws=0, leads=0;
  for (unsigned n=1;n<=1100;++n) {
    ++batch_draws;
    if (batch_draws%16==0 && Doa4LeadUnmappedScene(1100,n,batch_draws,640,3,false,true)) {
      ++leads;
      batch_draws=0;
    }
  }
  assert(leads==1);
  // Exact opt-in parsing and original fallback.
  assert(Doa4UnmappedLeadMinimum(nullptr) == 128);
  assert(Doa4UnmappedLeadMinimum("128") == 128);
  assert(Doa4UnmappedLeadMinimum("64") == 64);
  assert(Doa4UnmappedLeadMinimum("96") == 96);
  for (const char* invalid : {"", "6", "9", "064", "64 ", "64x", "960", "32", "192"})
    assert(Doa4UnmappedLeadMinimum(invalid) == 128);
  // Exhaust every candidate frame/batch combination at the supported minima,
  // both completion histories, query/pass gates and one-shot sent state.
  for (unsigned minimum : {64u, 96u, 128u}) {
    for (unsigned previous : {895u, 896u, 1500u})
      for (unsigned frame : {minimum-1, minimum, 240u, 241u})
        for (unsigned batch : {minimum-1, minimum, frame, frame+1})
          for (unsigned late : {0u, 128u, 129u, 255u})
            for (unsigned pitch : {640u, 1280u})
              for (unsigned flag=0; flag<8; ++flag) {
                bool query=flag&1, pass=flag&2, sent=flag&4;
                bool expected=!sent && previous>=896 && batch>=minimum &&
                  batch<=frame && frame<=240 && pitch==640 && !query && pass &&
                  __builtin_popcount(late)>=2;
                assert(Doa4LeadUnmappedScene(previous,frame,batch,pitch,late,
                    query,pass,minimum,sent)==expected);
              }
    // Simulate two swaps with ordinary resolves that reset the batch counter.
    // Lead once even when 64+64+64 draws fit before draw 240.
    for (int swap=0; swap<2; ++swap) {
      unsigned batch=0, count=0;
      bool sent=false;
      for (unsigned n=1; n<=1500; ++n) {
        ++batch;
        if (batch%16==0 && Doa4LeadUnmappedScene(1500,n,batch,640,255,false,true,minimum,sent)) {
          assert(n==minimum);
          sent=true;
          ++count;
          batch=0;
        }
        if (n==144 || n==208) batch=0;
      }
      assert(count==1);
    }
  }
  for (unsigned mask=0; mask<64; ++mask)
    for (unsigned prior : {895u,896u,1500u})
      for (unsigned n : {0u,15u,16u,32u,64u,65u})
        assert(Doa4LeadMaps(mask&1,mask&2,mask&4,mask&8,mask&16,mask&32,prior,n)
               == (mask==13 && prior>=896 && n>=16 && n<=64));
  for (unsigned mask=0; mask<32; ++mask) {
    for (unsigned n : {0u,1u,64u,65u,128u}) {
      bool effect = Doa4EffectMap(mask&1,mask&2,256,256,256,mask&8,mask&16);
      bool defer = Doa4BatchMap(effect,mask&4,n);
      assert(defer == (mask==25 && n>0 && n<=64));
    }
  }
  for (unsigned dim=0;dim<3;dim++) {
    unsigned whp[]={256,256,256};
    whp[dim]=320;
    assert(!Doa4EffectMap(true,false,whp[0],whp[1],whp[2],true,true));
  }
  // RGB565 batching is independently opt-in (strict 2, 3, or 4), only
  // applies with outstanding GPU work, and refuses every ordinary barrier.
  assert(Doa4Batch565Limit(nullptr)==0);
  assert(Doa4Batch565Limit("2")==2 && Doa4Batch565Limit("3")==3 &&
         Doa4Batch565Limit("4")==4);
  for (const char* invalid : {"", "1", "5", "02", "2 ", "2x", "40"})
    assert(Doa4Batch565Limit(invalid)==0);
  for (unsigned limit : {0u,1u,2u,3u,4u,5u})
    for (unsigned deferred=0; deferred<=4; ++deferred)
      for (unsigned draws : {0u,1u,16u,32u,33u,128u})
        for (unsigned flag=0; flag<32; ++flag) {
          bool exact=flag&1, queued=flag&2, query=flag&4,
               draw_limit=flag&8, async=flag&16;
          bool expected=limit>=2 && limit<=4 && deferred<limit-1 &&
              draws>0 && draws<=32 && exact && queued && !query &&
              !draw_limit && async;
          assert(Doa4Batch565Resolve(limit,deferred,draws,exact,queued,
              query,draw_limit,async)==expected);
        }
  // Every commit, including a normal hazard, resets the local budget.
  for (unsigned limit : {2u,3u,4u}) {
    unsigned deferred=0;
    for (unsigned group=0; group<3; ++group) {
      unsigned skipped=0;
      for (unsigned draws=6; draws<=32; draws+=6) {
        if (!Doa4Batch565Resolve(limit,deferred,draws,true,true,false,false,true))
          break;
        ++deferred;
        ++skipped;
      }
      assert(skipped==limit-1 && deferred==limit-1);
      assert(!Doa4Batch565Resolve(limit,deferred,6,true,true,false,false,true));
      deferred=0;
    }
  }
  assert(!Doa4StartScene(true,192,640,true));
  assert(!Doa4StartScene(true,192,1280,false));
  assert(!Doa4StartScene(false,192,640,false));
  assert(!Doa4StartScene(true,191,640,false));
  // Four short effects followed by one larger map. Keep the fifth
  // submission and allow the next strip to overlap without a second flush.
  unsigned batch = 0;
  for (unsigned n : {10u,10u,10u,10u,85u}) {
    batch += n;
    assert(Doa4BatchMap(true,false,batch) == (batch < 125));
  }
  for (unsigned flags=0;flags<32;flags++) {
    assert(Doa4SceneAfterMap(flags&1,flags&2,(flags&4)?640:256,flags&8,flags&16)
           == (flags==5));
  }
  assert(Doa4SubmitFirstStrip(1250,192,640,false,true));
  assert(!Doa4SubmitFirstStrip(1250,192,640,false,false));
  bool pending=false,started=false;
  unsigned draws=0, early=0;
  for(int i=0;i<3;i++) {
    draws+=11;
    pending=Doa4BatchMap(Doa4EffectMap(true,started,256,256,256,true,true),false,draws);
    assert(pending);
  }
  for(int half=0;half<2;half++) {
    for(int i=0;i<890;i++) {
      if(Doa4StartScene(pending,draws,640,false)) {
        assert(half==0 && i==159);
        pending=false;
        started=true;
        draws=0;
        ++early;
      }
      ++draws;
    }
    draws=0;
  }
  assert(early==1);
}
"""
with tempfile.TemporaryDirectory() as tmp:
    exe = Path(tmp) / "scene_batch"
    subprocess.run(["clang++", "-std=c++17", "-include", "initializer_list",
                    "-x", "c++", "-", "-o", exe], input=code, text=True, check=True)
    subprocess.run([exe], check=True)
print("Map batching and early scene submission checks passed")
