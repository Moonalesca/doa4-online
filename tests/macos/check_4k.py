"""Run the actual Metal 3x eligibility checks without requiring a GPU."""
from pathlib import Path
import subprocess
import tempfile

root = Path(__file__).resolve().parents[2]
src = (root / "out/sdk-source/rexglue-sdk/src/gpu/xenos/metal/metal_command_processor.mm").read_text()


def extract(start, stop):
    i = src.index(start)
    return src[i:src.index(stop, i)]


# Keep the real pure predicate blocks; skip unrelated environment policy
# helpers inserted between them.
code = """
#include <cassert>
#include <cstdint>
#include <initializer_list>
bool Doa4Use4K(uint32_t x, uint32_t y, bool enabled = true) {
""" + extract("return enabled && x == 3", "// Only combine short effect") + """
bool Doa4MapBatchEnabled() { return true; }
bool AsyncSubmissionEnabled() { return true; }
""" + extract("bool Doa4StartScene(", "bool Doa4ProvenSecondStripEnabled(") + \
    extract("uint32_t Doa4RightTarget(", "bool Doa4PostLeftPairEnabled(") + \
    extract("bool Doa4CompactStrip(", "}  // namespace") + """
int main() {
  for(unsigned prior : {799u,800u,859u,895u,896u})
    for(unsigned draws : {191u,192u,193u})
      for(unsigned mask=0;mask<8;++mask)
        for(unsigned msaa : {0u,1u,2u})
          for(unsigned done : {8u,9u,10u,11u})
            for(unsigned late : {31u,63u,255u})
              assert(Doa4CompactStrip(prior,draws,mask&1 ? 1280 : 640,msaa,
                         mask&2,mask&4,late,10,done)==
                     (prior>=800 && prior<896 && draws==192 && mask==4 &&
                      msaa==1 && (done==9 || done==10) && late!=31));
  for (unsigned mask=0;mask<8;++mask)
    for(unsigned done : {7u,8u,9u,10u,11u})
      for(unsigned prior : {1179u,1180u,1439u,1440u,1945u})
        for(unsigned draws : {287u,288u,289u,319u,320u,321u})
          assert(Doa4SecondStrip(prior,draws,mask&1 ? 1280 : 640,mask&2,mask&4,10,done)
                 == (mask==4 && prior>=1180 && draws==(prior>=1440 ? 320u : 288u) && (done==9 || done==10)));
  for (unsigned flags=0; flags<16; ++flags)
    for (unsigned prior : {1439u,1440u,1900u})
      for (unsigned n : {288u,289u,304u,320u,432u,448u,464u})
        for (unsigned done : {8u,9u,10u,11u})
          for (unsigned lead : {0u,8u,9u,10u})
            assert(Doa4LateSceneStrip(10,done,lead,prior,n,
                flags&1 ? 1280 : 640,flags&2,flags&4,flags&8) ==
                (flags==12 && prior>=1440 && n>=304 && n<=448 &&
                 (done==9 || done==10) && lead==9));
  assert(!Doa4LateSceneStrip(1,0,0,1900,320,640,false,true,true));
  assert(!Doa4LateSceneStrip(10,9,9,1900,305,640,false,true,true));
  for (unsigned flags=0;flags<8;++flags)
    for (unsigned prior : {1439u,1440u,1972u})
      for (unsigned n : {192u,223u,224u,256u,288u,289u})
        for (unsigned done : {7u,8u,9u,10u,11u})
          for (unsigned lead : {0u,8u,9u,10u})
            for (unsigned target : {160u,224u,272u})
              assert(Doa4QueueBehindMapPair(10,done,lead,prior,n,
                  flags&1 ? 1280 : 640,flags&2,flags&4,target) ==
                  (flags==4 && prior>=1440 && n>=224 && n>=target && n<=288 &&
                   done==8 && lead==9));
  assert(!Doa4QueueBehindMapPair(0,UINT64_MAX-1,UINT64_MAX,1700,256,640,false,true,192));
  for (unsigned flags=0;flags<8;++flags)
    for (unsigned prior : {895u,896u,1400u})
      for (unsigned n : {191u,192u,256u,288u,289u})
        for (unsigned done : {8u,9u,10u,11u})
          for (unsigned history : {0u,1u,128u,129u,255u})
            assert(Doa4QueueScene(10,done,history,prior,n,
                    flags&1 ? 1280 : 640,flags&2,flags&4) ==
                   (flags==4 && prior>=896 && n>=192 && n<=288 &&
                    done==9 && history>=129));
  assert(!Doa4QueueScene(0,UINT64_MAX,255,1200,192,640,false,true));
  for (uint32_t base : {0x08E62000u,0x0920C000u,0x08688000u,0x1F90F000u,0x12345678u}) {
    bool ordinary = base != 0x1F90F000u && base != 0x12345678u;
    for (uint32_t x = 0; x <= 1280; x += 32) {
      assert(Doa4FuseSceneColumn(base,x,base) == (ordinary && x==0));
      assert(Doa4FuseSceneColumn(base,x,base+0x14000) == (ordinary && x==640));
      assert(!Doa4FuseSceneColumn(base,x,base+0x15000));
    }
  }
  int votes=0;
  unsigned samples=0, target=128;
  auto gap=[&](double before,double after){
    target=Doa4BalanceStrip(target,votes,samples,before,after);
  };
  gap(0.006,0); gap(0,-0.001);
  assert(!votes && !samples);
  for(unsigned i=0;i<8;i++) gap(i%2 ? 0.001 : 0, i%2 ? 0 : 0.001);
  assert(target==128 && !samples);
  for(unsigned i=0;i<7;i++) gap(0.0008,0);
  assert(target==128);
  gap(0.0008,0);
  assert(target==112);
  for(unsigned i=0;i<80;i++) gap(0.0008,0);
  assert(target==64);
  for(unsigned i=0;i<80;i++) gap(0,0.001);
  assert(target==192);
  // Wider feedback must saturate, then reverse when the gap moves.
  for(unsigned i=0;i<64;i++)
    target=Doa4BalanceStrip(target,votes,samples,0,0.001,true);
  assert(target==288);
  for(unsigned i=0;i<8;i++)
    target=Doa4BalanceStrip(target,votes,samples,0.001,0,true);
  assert(target==272);
  for(unsigned i=0;i<96;i++)
    target=Doa4BalanceStrip(target,votes,samples,0,0.001,true,true);
  assert(target==384);
  for(unsigned i=0;i<8;i++)
    target=Doa4BalanceStrip(target,votes,samples,0.001,0,true,true);
  assert(target==368);
  for(unsigned t=304;t<=400;t+=16) {
    for(unsigned n=288;n<=448;n+=16) {
      bool eligible = n==t && t<=384;
      assert(Doa4QueueScene(10,9,255,1440,n,640,false,true,t)==eligible);
      assert(Doa4SubmitFirstStrip(1440,n,640,false,true,true,t)==eligible);
      assert(!Doa4SubmitFirstStrip(1439,n,640,false,true,true,t));
      assert(!Doa4SubmitFirstStrip(1440,n,640,true,true,true,t));
      assert(!Doa4SubmitFirstStrip(1440,n,1280,false,true,true,t));
    }
  }
  for(unsigned t=64;t<=288;t+=16) {
    for(unsigned n=0;n<=320;n+=16) {
      assert(Doa4QueueScene(10,9,255,1200,n,640,false,true,t)
             == (n>=192 && n>=t && n<=288));
      assert(!Doa4QueueScene(10,8,255,1200,n,640,false,true,t));
      assert(Doa4SubmitFirstStrip(1200,n,640,false,true,true,t)==(n>=t && n<=288));
      assert(!Doa4SubmitFirstStrip(1200,n,640,true,true,true,t));
      assert(!Doa4SubmitFirstStrip(1200,n,640,false,false,true,t));
      assert(Doa4SubmitFirstStrip(1200,n,640,false,true,false,t)==(n>=192 && n<=288));
    }
  }
  uint8_t history=0;
  bool lag=false;
  for (unsigned i=0;i<5;i++) assert(!Doa4UpdateLag(history, false, 19.0));
  lag=Doa4UpdateLag(history, false, 19.0);
  assert(lag);
  for (unsigned i=0;i<5;i++) assert(Doa4UpdateLag(history,true,17.5));
  assert(!Doa4UpdateLag(history,true,16.67));
  history=255;
  assert(!Doa4UpdateLag(history,true,50.0) && history==0);
  for (unsigned prior : {0u,895u,896u,1151u,1152u,1500u})
    for (unsigned n : {127u,128u,191u,192u,288u,289u})
      for (unsigned flags=0;flags<8;flags++) {
        bool eligible=prior>=896 && n>=128 && n<=288 && flags==4;
        assert(Doa4SubmitFirstStrip(prior,n,(flags&1)?1280:640,flags&2,flags&4,true)
               == eligible);
      }
  for (unsigned prior : {0u, 1151u, 1152u, 1500u})
    for (unsigned n : {191u, 192u, 224u, 288u, 289u})
      for (unsigned flags=0; flags<8; ++flags) {
        bool expected = prior>=1152 && n>=192 && n<=288 && flags==4;
        assert(Doa4SubmitFirstStrip(prior,n,(flags&1)?1280:640,flags&2,flags&4)
               == expected);
      }
  for (unsigned scale=1; scale<=5; ++scale) {
    unsigned draw_resolution_scale_x_=scale, draw_resolution_scale_y_=scale;
    assert(!Doa4Use4K(scale, scale, false));
    assert(!Doa4Use4K(scale, scale+1));
    for (unsigned flags=0; flags<32; ++flags) {
      bool doa4_scene_started_=flags&1, doa4_maps_pending_=flags&2;
      bool prefer_boundary=flags&4, query=flags&8, pass=flags&16;
""" + extract("const bool boundary_only = prefer_boundary", "  const bool proven_second") + \
    extract("const bool allow_kickoff = doa4_maps_pending_", "  static const bool overlap_strip") + """
      for (unsigned draws : {0u,1u,64u,191u,192u,512u}) {
        bool expected = (scale==3 && prefer_boundary)
            ? (doa4_maps_pending_ && draws && !pass)
            : ((doa4_maps_pending_ || (scale==3 && !doa4_scene_started_)) && draws>=192);
        assert(Doa4StartScene(allow_kickoff,draws,640,query,boundary_only,
                              doa4_maps_pending_,pass) == (expected && !query));
        assert(!Doa4StartScene(allow_kickoff,draws,1280,query,boundary_only,
                               doa4_maps_pending_,pass));
      }
    }
    for (bool light_guard : {true,false})
      for (unsigned present_width : {3840u,2560u})
        for (unsigned frontbuffer_ptr : {0x0920C000u,0x1F90F000u,0x12345678u}) {
          unsigned present_height=2160;
""" + extract("const bool ordinary = frontbuffer_ptr", "bool direct_done = false;") + """
          assert(direct_4k == (scale==3 && !light_guard && present_width==3840 &&
                              frontbuffer_ptr!=0x12345678u));
        }
  }
}
"""
with tempfile.TemporaryDirectory() as tmp:
    exe = Path(tmp) / "check_4k"
    subprocess.run(["clang++", "-std=c++17", "-x", "c++", "-", "-o", exe],
                   input=code, text=True, check=True)
    subprocess.run([exe], check=True)
print("4K scale, kickoff and framebuffer checks passed")
