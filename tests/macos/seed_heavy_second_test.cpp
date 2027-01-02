#include "rex/graphics/metal/metal_seeded_heavy_second.h"
#include <cassert>
#include <cstdio>
using namespace rex::graphics::metal;
int main(){
 SeededHeavySecond p;
 assert(!p.Admit(1966,10,0,true));assert(!p.Admit(1966,11,11,true));assert(!p.Admit(1966,11,1,true));
 assert(!p.Admit(1966,11,0,false));assert(!p.Admit(1400,11,0,true));
 assert(!p.Admit(2500,11,0,true));
 assert(p.Admit(1966,11,0,true));assert(!p.Admit(1966,11,0,true));
 assert(p.Matches(1591,11)&&!p.Matches(1581,11)&&!p.Matches(1966,12));
 for(unsigned i=0;i<16;++i) assert(p.Observe(1960,11,17.1,true,true));
 assert(p.warm_samples==16);
 for(unsigned i=0;i<1600;++i)assert(p.Observe(1591+i%400,11,16.8,true,true));
 for(unsigned i=0;i<11;++i)assert(p.Observe(1960,11,19.0,true,true));
 assert(!p.Observe(1960,11,19.0,true,true));assert(!p.Admit(1966,11,0,true));
 for(unsigned i=0;i<8;++i)assert(!p.Observe(1200,0,16.7,false,true));
 assert(p.Admit(1966,11,0,true));
 for(unsigned i=0;i<7;++i)assert(p.Observe(1960,11,17.1,false,true));
 assert(!p.Observe(1960,11,17.1,false,true));assert(p.blocked);
 p.Reset();assert(p.Admit(1966,11,0,true));assert(!p.Observe(1960,10,17.1,true,true));assert(p.blocked);
 p.Reset();assert(p.Admit(1966,11,0,true));assert(!p.Observe(1960,11,17.1,true,false));
 p.Reset();assert(p.Admit(1966,11,0,true));for(unsigned i=0;i<4095;++i)assert(p.Observe(1960,11,17.1,true,true));assert(!p.Observe(1960,11,17.1,true,true));
 puts("seeded 11-map heavy policy: strict shape, learned split-only baseline, bounded hysteresis, misses/regression/fault cooldown, expiry passed");
}
