#include "rex/graphics/metal/metal_seeded_heavy_second.h"
#include <cassert>
#include <limits>
#include <cstdio>
using namespace rex::graphics::metal;
static void proof_arm(ProvenSecondStrip& p) {
  assert(p.Admit(2000,32,31,16.257*32,17.880*32,true,true));
}
static void seed_arm(SeededHeavySecond& p) {
  assert(p.Admit(1501,11,0,true));
  // Actual observed entry ramp 1501 -> 1895 in 28 frames, then full heavy.
  for(unsigned i=0;i<28;++i) assert(p.Observe(1501+14*i,11,16.7+0.012*i,true,true));
  assert(p.Observe(1895,11,17.1,true,true));assert(p.active());
  for(unsigned i=0;i<16;++i) assert(p.Observe(1910,11,17.1,true,true));
  assert(p.warm_samples==16);
}
int main() {
  // Window alignment doesn't turn a 12-frame moderate spike into two
  // bad independent windows. Exhaust all 32 alignments of the spike.
  for(unsigned offset=0;offset<32;++offset) {
    ProvenSecondStrip p;proof_arm(p);
    for(unsigned i=0;i<offset;++i) assert(p.Observe(2000,16.257,true));
    for(unsigned i=0;i<12;++i) assert(p.Observe(2000,20.364,true));
    for(unsigned i=0;i<128;++i) assert(p.Observe(2000,16.257,true));
    assert(p.active());
  }
  for(unsigned offset=0;offset<32;++offset) {
    ProvenSecondStrip p;proof_arm(p);
    for(unsigned i=0;i<offset;++i) assert(p.Observe(2000,16.257,true));
    // Persistent moderate slowdown is eventually rejected, not learned away.
    bool live=true;unsigned count=0;
    for(;live&&count<97;++count) live=p.Observe(2000,18.2,true);
    assert(!live && count<=96 && count>=48);
  }
  ProvenSecondStrip p;proof_arm(p);
  for(unsigned i=0;i<3;++i)assert(p.Observe(2000,25.0,true));
  assert(!p.Observe(2000,25.0,true));
  proof_arm(p);for(unsigned i=0;i<31;++i)assert(p.Observe(2000,20.6,true));
  assert(!p.Observe(2000,20.6,true));
  proof_arm(p);assert(!p.Observe(2000,16.7,false));
  proof_arm(p);assert(!p.Observe(2000,55,true));
  proof_arm(p);assert(!p.Observe(2000,std::numeric_limits<double>::quiet_NaN(),true));
  proof_arm(p);assert(!p.Observe(1615,16.7,true));
  proof_arm(p);for(unsigned i=0;i<4095;++i)assert(p.Observe(1950,16.7,true));
  assert(!p.Observe(1950,16.7,true));
  SeededHeavySecond s;
  assert(!s.Admit(1501,10,0,true)&&!s.Admit(1501,11,11,true));
  assert(!s.Admit(1501,11,1,true)&&!s.Admit(1501,11,0,false));
  assert(!s.Admit(1400,11,0,true)&&!s.Admit(2500,11,0,true));
  seed_arm(s);assert(s.Matches(1440,11)&&s.Matches(2304,11));
  assert(!s.Matches(1439,11)&&!s.Matches(2305,11)&&!s.Matches(1910,12));
  for(unsigned i=0;i<12;++i)assert(s.Observe(1910,11,20.0,true,true));
  for(unsigned i=0;i<128;++i)assert(s.Observe(1910,11,17.1,true,true));
  // Relearn a genuinely shifted draw count; do not reset the lease.
  auto remaining=s.frames_left;
  for(unsigned i=0;i<16;++i)assert(s.Observe(2180,11,18.0,true,true));
  assert(s.anchor==2180&&s.warm_samples==16&&s.frames_left==remaining-16);
  for(unsigned i=0;i<63;++i)assert(s.Observe(2180,11,20.0,true,true));
  assert(!s.Observe(2180,11,20.0,true,true)&&s.blocked);
  assert(!s.Admit(1501,11,0,true));for(unsigned i=0;i<8;++i)assert(!s.Observe(1000,0,16.7,false,true));
  seed_arm(s);assert(!s.Observe(1910,10,16.7,true,true));
  s.Reset();seed_arm(s);assert(!s.Observe(1910,11,16.7,true,false));
  s.Reset();seed_arm(s);for(unsigned i=0;i<7;++i)assert(s.Observe(1910,11,17.1,false,true));assert(!s.Observe(1910,11,17.1,false,true));
  s.Reset();seed_arm(s);
  for(unsigned i=0;i<8;++i) {
    if(!s.active()) break;
    const auto target=s.anchor<1900?2200u:1500u;
    s.Observe(target,11,17.1,true,true);
  }
  assert(!s.active()&&s.blocked); // bound repeated whole workload shifts
  s.Reset();seed_arm(s);remaining=s.frames_left;
  for(unsigned i=0;i<remaining-1;++i)assert(s.Observe(1910,11,17.1,true,true));
  assert(!s.Observe(1910,11,17.1,true,true));
  puts("seed/proof regression: all 32 spike alignments retained, persistent/severe regressions released, entry ramp/relearning bounded, hard gates and expiry passed");
}
