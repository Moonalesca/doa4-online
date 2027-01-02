#include "rex/graphics/metal/metal_gpu_timing_window.h"
#include <cassert>
#include <cstdio>
#include <limits>
#include <initializer_list>
using namespace rex::graphics::metal;
int main() {
 for(unsigned n : {125u,126u,127u,128u,129u,130u,131u}) {
  GpuTimingWindowCoverage c;
  for(unsigned f=100;f<100+n;++f)
   for(unsigned s=0;s<11;++s)c.Note(f,true);
  assert(c.frames==n && c.submissions==11*n);
  assert(c.Valid(128,2.13,1.92)==(n>=126&&n<=130));
 }
 GpuTimingWindowCoverage c;
 for(unsigned f=0;f<128;++f)c.Note(f,true);
 assert(c.Valid(128,2.13,1.92));
 assert(!c.Valid(128,7.0,1.92));
 assert(!c.Valid(128,2.13,0.0));
 assert(!c.Valid(128,2.13,2.5));
 assert(!c.Valid(128,2.13,std::numeric_limits<double>::infinity()));
 assert(!c.Valid(128,std::numeric_limits<double>::quiet_NaN(),1.92));
 c.Note(127,false);assert(!c.Valid(128,2.13,1.92));
 c={};for(unsigned f=0;f<128;++f)c.Note(f+(f>=64),true);assert(c.frames==128&&!c.Valid(128,2.13,1.92));
 c={};for(unsigned f=0;f<128;++f)c.Note(f,true);c.Note(125,true);assert(!c.Valid(128,2.13,1.92));
 c={};assert(!c.Valid(128,2.13,0.01));
 puts("Native Metal timing validity checks passed: complete/edge windows, repeated CBs, missing/misordered/failed timestamps and invalid wall/busy totals");
}
