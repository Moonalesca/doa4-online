#!/usr/bin/env python3
"""CPU-only classifier key and actual descriptor-route decision equivalence."""
from pathlib import Path
import subprocess
import tempfile
import os

root=Path(__file__).resolve().parents[2]
sdk=root/"out/sdk-source/rexglue-sdk"
cp=(sdk/"src/gpu/xenos/metal/metal_command_processor.mm").read_text()
helper_start=cp.index("bool SharedRouteSignedCorridorRequired(")
helper_end=cp.index("\n}\n",helper_start)+3
elig_start=cp.index("bool MetalCommandProcessor::SharedRouteEligible(")
elig_end=cp.index("\nbool MetalCommandProcessor::FetchOverlapsPendingGpuCurrent",elig_start)
serve_start=cp.index("          bool route_masked;",cp.index("auto marshal_desc_indices"))
serve_end=cp.index("          if (route_masked) {\n            routed_slot =",serve_start)
code=r'''
#include "rex/graphics/metal/metal_resolved_service_memo.h"
#include <algorithm>
#include <cassert>
#include <cstdlib>
using namespace rex::graphics::metal;
namespace xenos {
enum class TextureFormat:uint32_t { k_8_8_8_8=0, k_8_8_8_8_AS_16_16_16_16=1 };
enum class DataDimension:uint32_t { k1D,k2DOrStacked,k3D,kCube };
struct TextureFetch {
  TextureFormat format;
  DataDimension dimension;
  unsigned mip_min_level=0,mip_max_level=0;
  bool tiled=false,stacked=false;
};
void GetSubresourcesFromFetchConstant(const TextureFetch&,void*,void*,void*,void*,void*,
                                     uint32_t* min,uint32_t* max) { *min=0;*max=0; }
}
namespace rex { namespace xenos = ::xenos; }
namespace metal {
bool family=true;
bool SharedRouteLinearEnabled(){return family;}
bool SharedRouteCubeEnabled(){return family;}
bool SharedRouteVolumeEnabled(){return family;}
bool SharedRouteStackedEnabled(){return family;}
#define STUB(name) bool name(const xenos::TextureFetch& f,bool,uint32_t w,uint32_t h,uint32_t p) { return w&&h&&p&&p>=w&&f.tiled; }
STUB(IsSharedRouteMipEligible)
STUB(IsStrictRgba8RouteEligible)
STUB(IsStrictRgba8MipRouteEligible)
STUB(IsSharedRouteEligible)
bool IsStrictRgba8SignedRouteEligible(const xenos::TextureFetch& f,uint32_t w,uint32_t h,uint32_t p) {
 return w&&h&&p&&p>=w&&f.tiled;
}
}
''' + cp[helper_start:helper_end] + cp[elig_start:elig_end].replace("MetalCommandProcessor::","") + r'''
enum class ResolvedFetchService { kRamContent,kNotResolveBacked,kBridgeSnapshot,kExactCoverSnapshot,kScaledCoverSnapshot };
struct Cache {
  ResolvedFetchService service;
  ResolvedFetchService ClassifyFetchService(const xenos::TextureFetch&,bool){return service;}
};
static bool overlaps;
static uint32_t fw,fh,fp;
static uint32_t fetch_width_serve(const xenos::TextureFetch&){return fw;}
static uint32_t fetch_height_serve(const xenos::TextureFetch&){return fh;}
static uint32_t fetch_pitch_serve(const xenos::TextureFetch&){return fp;}
static bool FetchOverlapsPendingGpuCurrent(const xenos::TextureFetch&){return overlaps;}
static bool route(bool s_cheap_route,const xenos::TextureFetch& fetch,bool sign,unsigned bits,
                  ResolvedFetchService service) {
  struct Bind{bool is_signed;uint32_t fetch_constant;};
  Bind binding{sign,(bits&64)?31u:0u};
  bool shared_texture_cache_=bits&1,s_serve_signed=bits&2;
  uint32_t draw_shared_route_mask_=(bits&4)?(1u<<binding.fetch_constant):0u;
  uint32_t draw_resolution_scale_x_=(bits&8)?3u:1u;
  uint32_t draw_resolution_scale_y_=(bits&16)?3u:1u;
  Cache cache{service};Cache* texture_cache_=(bits&32)?&cache:nullptr;
''' + cp[serve_start:serve_end] + r'''
  return route_masked;
}
int main(){
  int a=0,b=0;
  MetalResolvedServiceMemoKey k{{1,2,3,4,5,6},&a,7,8,3,3,true};
  assert(k==k);
  for(unsigned i=0;i<12;++i) {
    auto v=k;
    if(i<6) ++v.fetch[i];
    else if(i==6) v.owner=&b;
    else if(i==7) ++v.registry_epoch;
    else if(i==8) ++v.binding_generation;
    else if(i==9) ++v.scale_x;
    else if(i==10) ++v.scale_y;
    else v.is_signed=false;
    assert(!(k==v));
  }
  const char* env=std::getenv("XE_METAL_TEX_ROUTE_SIGNED_ALL");
  bool signed_all=!(env&&env[0]=='0'&&!env[1]);
  for(unsigned f=0;f<64;++f) for(unsigned d=0;d<4;++d)
    for(unsigned flags=0;flags<16;++flags) for(unsigned shape=0;shape<5;++shape) {
      xenos::TextureFetch fetch{static_cast<xenos::TextureFormat>(f),
        static_cast<xenos::DataDimension>(d), (flags&1)?4u:0u,(flags&1)?0u:3u,
        bool(flags&2),bool(flags&4)};
      bool signed_ = flags&8; metal::family=shape&1;
      fw=shape==0?0:1280; fh=shape==1?0:720; fp=shape==2?0:shape==3?32:1280;
      bool corridor=false;
      SharedRouteEligible(fetch,signed_,fw,fh,fp,&corridor);
      // Shape rejects, inverted mip normalization, stacked/cube/3D paths
      // must never change the original corridor output.
      assert(corridor==(!signed_all && signed_ && f<2));
      for(unsigned mask=0;mask<128;++mask) for(unsigned sv=0;sv<5;++sv) {
        overlaps=!!(shape&1);
        auto service=static_cast<ResolvedFetchService>(sv);
        assert(route(false,fetch,signed_,mask,service)==route(true,fetch,signed_,mask,service));
      }
    }
}
'''
with tempfile.TemporaryDirectory() as tmp:
    exe=Path(tmp)/"service_route"
    subprocess.run(["clang++","-std=c++17","-O2","-I",str(sdk/"include"),
                    "-x","c++","-","-o",exe],input=code,text=True,check=True)
    for value in ("0","1"):
        subprocess.run([exe],env={**os.environ,"XE_METAL_TEX_ROUTE_SIGNED_ALL":value},check=True)
print("All 12 exact-key fields, 40,960 shape/format/corridor cases and 26,214,400 old/new route decisions passed")
