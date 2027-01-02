#include "rex/graphics/metal/metal_proven_second_strip.h"
#include <cassert>
#include <cstdio>
#include <limits>
using namespace rex::graphics::metal;
int main(){
 ProvenSecondStrip p;
 // Exact strong result from the z20 combined Kyoto trial. A single trial
 // preserves its own win, without polling the slower arm every 600 frames.
 assert(!p.Admit(2000,31,31,17.127*31,18.906*31,true,true));
 assert(!p.Admit(2000,32,23,17.127*32,18.906*32,true,true));
 assert(!p.Admit(2000,32,32,17.127*32,17.4*32,true,true));
 assert(!p.Admit(2000,32,32,17.127*32,18.906*32,false,true));
 assert(!p.Admit(2000,32,32,17.127*32,18.906*32,true,false));
 assert(!p.Admit(1400,32,32,17.127*32,18.906*32,true,true));
 assert(p.Admit(2000,32,32,17.127*32,18.906*32,true,true));
 assert(p.Matches(1616)&&p.Matches(2384)&&!p.Matches(1615)&&!p.Matches(2385));
 for(unsigned i=0;i<1800;++i) assert(p.Observe(1950+i%100,16.8+(i%3)*0.1,true));
 assert(p.frames_left==2296&&p.active()); // speedup cannot clear proof
 for(unsigned i=0;i<11;++i) assert(p.Observe(2000,19.0,true));
 assert(p.regressions==11&&p.Observe(2000,17.1,true)&&p.regressions==0);
 for(unsigned i=0;i<11;++i) assert(p.Observe(2000,19.0,true));
 assert(!p.Observe(2000,19.0,true)&&!p.active());
 auto rearm=[&]{assert(p.Admit(2000,32,32,17.127*32,18.906*32,true,true));};
 rearm();assert(!p.Observe(1600,17.1,true));
 ProvenSecondStrip kyoto; assert(kyoto.Admit(1966,32,31,17.084*32,18.829*32,true,true));
 assert(kyoto.Observe(1770,17.308,true));assert(kyoto.Observe(1591,16.8,true));
 assert(!kyoto.Observe(1581,16.8,true));
 rearm();assert(!p.Observe(2000,17.1,false));
 rearm();assert(!p.Observe(2000,55,true));
 rearm();assert(!p.Observe(2000,std::numeric_limits<double>::quiet_NaN(),true));
 rearm();for(unsigned i=0;i<4095;++i)assert(p.Observe(2000,17.1,true));
 assert(!p.Observe(2000,17.1,true)&&!p.active());
 puts("proven second-strip policy: strong measured admission, stable 1800-frame hysteresis, no re-trial until expiry/workload/fault/regression, 4096 bounded frames passed");
}
