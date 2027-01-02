#include <initializer_list>

#include "rex/graphics/metal/metal_seeded_heavy_second.h"
#include <cassert>
#include <cstdio>
using namespace rex::graphics::metal;
int main() {
 SeededHeavySecond s;
 assert(!s.Admit(1439,11,0,true,true));
 assert(!s.Admit(1476,10,0,true,true));
 assert(!s.Admit(1476,11,1,true,true));
 assert(!s.Admit(1476,11,0,false,true));
 assert(s.Admit(1476,11,0,true)); assert(!s.Matches(1428,11));
 assert(!s.Observe(1428,11,14.815,true,true));
 s.Reset();assert(s.Admit(1476,11,0,true,true));assert(s.continuation_floor==1360);
 for(unsigned i=0;i<16;++i)assert(s.Observe(1460,11,16.7,true,true));
 for(unsigned draws : {1476u,1428u,1500u,1429u,1422u,1360u,1439u,1440u}) {
   assert(s.ContinuePrefix(draws,11,0));
   assert(!s.ContinuePrefix(draws,10,0)&&!s.ContinuePrefix(draws,11,1));
   assert(s.Observe(draws,11,16.7,true,true));
 }
 assert(!s.Matches(1359,11)&&!s.Matches(2305,11));
 assert(!s.Observe(1428,10,16.7,true,true));assert(s.blocked&&s.continuation_floor==1360);
 for(unsigned i=0;i<16;++i) assert(!s.Observe(1428,11,16.7,true,true));
 assert(s.blocked&&!s.Admit(1476,11,0,true,true));
 for(unsigned i=0;i<8;++i)assert(!s.Observe(1200,11,16.7,true,true));
 assert(!s.blocked&&s.Admit(1476,11,0,true,true));
 assert(!s.Observe(1428,11,16.7,true,false));
 puts("Coliseum seed continuation: original default/admission intact, exact 11/0 proof, 1360 floor, release and cooldown passed");
}
