// Exact fused snapshot + scatter + RGBA8 forwarding regression.
// Compares the actual production kEdramMsl kernels to the original two
// dispatches and an independent CPU tiled-address + endian + swizzle oracle.
// Test both raw/numeric resolve paths, all endian combinations, full guard
// and alignment padding; optional --timing is indicative, not a correctness gate.
// clang++ -O2 -std=c++17 -fobjc-arc -framework Foundation -framework Metal \
// -Iout/sdk-source/rexglue-sdk/include tests/macos/fused_rgba8_forward_gpu.mm \
// -o /tmp/fused-rgba8-forward-gpu
#import <Foundation/Foundation.h>
#import <Metal/Metal.h>
#include <rex/graphics/metal/metal_edram_msl.h>
#include <algorithm>
#include <vector>
#include <array>
#include <cstdio>
#include <cstring>
#include <cstdlib>

static uint32_t tiled(uint32_t x,uint32_t y,uint32_t pitch){
 uint32_t oi=(((((y>>5)*(pitch>>5))+(x>>5))<<6)|(((y>>1)&7)<<3)|(x&7))<<2;
 uint32_t bank=(y>>4)&1,pipe=((x>>3)&3)^(((y>>3)&1)<<1);
 return ((y&1)<<4)|(pipe<<6)|(bank<<11)|(oi&15)|(((oi>>4)&1)<<5)|(((oi>>5)&7)<<8)|((oi>>8)<<12);
}
static uint32_t endian(uint32_t w,unsigned e) {
 if(e==1||e==2) w=((w&0xff00ff)<<8)|((w&0xff00ff00)>>8);
 if(e==2||e==3) w=(w<<16)|(w>>16);
 return w;
}
static uint32_t byteswap(uint32_t q){return ((q&255)<<16)|((q>>16)&255)|(q&0xff00ff00);}
int main(int argc,char const**argv){@autoreleasepool{
 id<MTLDevice> dev=MTLCreateSystemDefaultDevice();
 if(!dev||![dev supportsFamily:MTLGPUFamilyApple1]) return 77;
 auto queue=[dev newCommandQueue];NSError* err=nil;
 NSString* code=[@"#define XE_EDRAM_TILE_WIDTH_SAMPLES 240u\n#define XE_EDRAM_TILE_HEIGHT_SAMPLES 48u\n#define XE_PAIR_HALF 1\n"
  stringByAppendingString:[NSString stringWithUTF8String:rex::graphics::metal::kEdramMsl]];
 auto lib=[dev newLibraryWithSource:code options:nil error:&err];
 if(!lib){fprintf(stderr,"%s\n",err.localizedDescription.UTF8String);return 1;}
 auto cp=[&](NSString* n){auto p=[dev newComputePipelineStateWithFunction:[lib newFunctionWithName:n] error:&err];if(!p)fprintf(stderr,"%s: %s\n",n.UTF8String,err.localizedDescription.UTF8String); return p;};
 auto copy=cp(@"resolve_rgba8_strip"), pack=cp(@"resolve_direct_color_packed_fwd_1x");
 auto alt=cp(@"resolve_rgba8_strip_scatter_forward_3x");
 if(!copy||!pack||!alt)return 1;
 bool timing=argc>1&&!strcmp(argv[1],"--timing");
 for(auto shape: {std::pair<uint32_t,uint32_t>{256,256},{1280,720}}){
  uint32_t w=shape.first,h=shape.second,sw=3*w,sh=3*h,pitch=w,base=4096,extent=0;
  for(uint32_t y=0;y<h;y++)for(uint32_t x=0;x<w;x++)extent=std::max(extent,tiled(x,y,pitch)+4u);
  uint32_t bytes=base+extent+4096;
  auto tex=[&](MTLPixelFormat fmt,NSUInteger width,NSUInteger height,bool array,MTLTextureUsage usage,MTLStorageMode mode){
    auto d=[MTLTextureDescriptor texture2DDescriptorWithPixelFormat:fmt width:width height:height mipmapped:NO];
    d.storageMode=mode;d.usage=usage;
    if(array){d.textureType=MTLTextureType2DArray;d.arrayLength=1;}
    return [dev newTextureWithDescriptor:d];
  };
  auto src=tex(MTLPixelFormatRGBA8Unorm,sw+48,sh+48,false,MTLTextureUsageShaderRead,MTLStorageModeShared);
  id<MTLTexture> snap[2],fwd[2]; id<MTLBuffer> guest[2];
  for(int i=0;i<2;i++){
    snap[i]=tex(MTLPixelFormatRGBA8Unorm,sw,sh,true,MTLTextureUsageShaderRead|MTLTextureUsageShaderWrite,MTLStorageModeShared);
    fwd[i]=tex(MTLPixelFormatRGBA8Uint,w,h,false,MTLTextureUsageShaderWrite,MTLStorageModeShared);
    guest[i]=[dev newBufferWithLength:bytes options:MTLResourceStorageModeShared];
    if(!snap[i]||!fwd[i]||!guest[i])return 1;
  }
  if(!src)return 1;
  std::vector<uint32_t> orig((sw+48)*(sh+48)); uint32_t state=0x12345678u;
  for(auto &v:orig){ state^=state<<13;state^=state>>17;state^=state<<5;v=state;}
  // Dense exhaustive sweeps along all lanes; random alpha/color correlations.
  for(uint32_t v=0;v<256;v++)orig[(v%w*3+1)+(v/w*3+1)*(sw+48)]=v*0x01010101u;
  [src replaceRegion:MTLRegionMake2D(0,0,sw+48,sh+48) mipmapLevel:0 withBytes:orig.data() bytesPerRow:(sw+48)*4u];
  uint32_t p[28]={};float bias=1.0f;memcpy(p+13,&bias,4);
  p[11]=1;p[14]=w;p[15]=h;p[16]=6;p[17]=2;p[20]=1;p[21]=base;p[22]=pitch;p[25]=extent;
  uint32_t f[5]={1,0,w,h,0},rt=0,origins[4]={};
  auto encode=[&](id<MTLCommandBuffer> cb,int arm,int group,bool bench){
    if(arm==0){
      auto s=[cb computeCommandEncoder];[s setComputePipelineState:copy];[s setTexture:snap[arm] atIndex:0];[s setTexture:src atIndex:1];[s setBytes:origins length:sizeof(origins) atIndex:0];
      auto tw=copy.threadExecutionWidth, th=std::min<NSUInteger>(8,copy.maxTotalThreadsPerThreadgroup/tw);
      [s dispatchThreads:MTLSizeMake(sw,sh,1) threadsPerThreadgroup:MTLSizeMake(tw,th,1)];[s endEncoding];
      auto k=[cb computeCommandEncoder];[k setComputePipelineState:pack];
      [k setTexture:src atIndex:0];[k setBuffer:guest[arm] offset:0 atIndex:1];[k setBytes:p length:sizeof(p) atIndex:2];[k setBytes:&rt length:4 atIndex:3];[k setBytes:f length:sizeof(f) atIndex:5];[k setTexture:fwd[arm] atIndex:2];
      [k dispatchThreadgroups:MTLSizeMake((w+7)/8,(h+7)/8,1) threadsPerThreadgroup:MTLSizeMake(8,8,1)];[k endEncoding];
    }else{
      auto k=[cb computeCommandEncoder];auto pip=alt;[k setComputePipelineState:pip];
      [k setTexture:snap[arm] atIndex:0];[k setTexture:src atIndex:1];[k setTexture:fwd[arm] atIndex:2];
      [k setBuffer:guest[arm] offset:0 atIndex:0];[k setBytes:p length:sizeof(p) atIndex:1];[k setBytes:f length:sizeof(f) atIndex:5];
      auto tw=group?group:pip.threadExecutionWidth, th=std::min<NSUInteger>(8,pip.maxTotalThreadsPerThreadgroup/tw);
      auto shape=MTLSizeMake(w,sh,1);
      [k dispatchThreads:shape threadsPerThreadgroup:MTLSizeMake(tw,th,1)];[k endEncoding];
    }
  };
  for(uint32_t raw:{0u,1u})for(uint32_t de=0;de<4;de++)for(uint32_t fe=0;fe<4;fe++){
    p[19]=raw;p[18]=de;f[1]=fe;
    for(int i=0;i<2;i++)memset(guest[i].contents,0xa5,bytes);
    auto cb=[queue commandBuffer];for(int i=0;i<2;i++)encode(cb,i,0,false);[cb commit];[cb waitUntilCompleted];
    if(cb.status!=MTLCommandBufferStatusCompleted){fprintf(stderr,"fault %s\n",cb.error.localizedDescription.UTF8String);return 1;}
    std::vector<uint32_t> snbase(sw*sh),fnbase(w*h),other_snap(sw*sh),other_fwd(w*h),oracle(bytes/4,0xa5a5a5a5u);
    for(uint32_t y=0;y<h;y++)for(uint32_t x=0;x<w;x++){
      uint32_t wanted=byteswap(orig[(y*3+1)*(sw+48)+x*3+1]);
      oracle[(base+tiled(x,y,pitch))/4]=endian(wanted,de);
    }
    [snap[0] getBytes:snbase.data() bytesPerRow:sw*4 bytesPerImage:sw*sh*4 fromRegion:MTLRegionMake2D(0,0,sw,sh) mipmapLevel:0 slice:0];
    [fwd[0] getBytes:fnbase.data() bytesPerRow:w*4 fromRegion:MTLRegionMake2D(0,0,w,h) mipmapLevel:0];
    for(uint32_t y=0;y<sh;y++)for(uint32_t x=0;x<sw;x++)if(snbase[y*sw+x]!=byteswap(orig[y*(sw+48)+x])){fprintf(stderr,"snapshot oracle mismatch\n");return 1;}
    for(uint32_t y=0;y<h;y++)for(uint32_t x=0;x<w;x++)if(fnbase[y*w+x]!=endian(endian(byteswap(orig[(y*3+1)*(sw+48)+x*3+1]),de),fe)){fprintf(stderr,"forward oracle mismatch\n");return 1;}
    if(memcmp(oracle.data(),guest[0].contents,bytes)){fprintf(stderr,"guest oracle mismatch w%u h%u raw=%u dest=%u fetch=%u\n",w,h,raw,de,fe);return 1;}
    for(int i=1;i<2;i++){
      [snap[i] getBytes:other_snap.data() bytesPerRow:sw*4 bytesPerImage:sw*sh*4 fromRegion:MTLRegionMake2D(0,0,sw,sh) mipmapLevel:0 slice:0];
      [fwd[i] getBytes:other_fwd.data() bytesPerRow:w*4 fromRegion:MTLRegionMake2D(0,0,w,h) mipmapLevel:0];
      if(memcmp(guest[0].contents,guest[i].contents,bytes)||other_snap!=snbase||other_fwd!=fnbase){fprintf(stderr,"candidate mismatch w%u h%u raw=%u dest=%u fetch=%u i=%d\n",w,h,raw,de,fe,i);return 1;}
    }
  }
  printf("parity PASS %ux%u raw and convert, all 16 endian combinations, production fused variant, all snapshot and fwd pixels + guest guard/padding\n",w,h);fflush(stdout);
  if(timing){
    p[19]=0;p[18]=0;f[1]=0;
    std::array<std::array<std::vector<double>,2>,2> t;
    constexpr int reps=5;
    for(int round=0;round<7;round++){
      for(int a=0;a<2;a++){int arm=(a+round)%2;
        for(int g=0;g<2;g++){@autoreleasepool{
          if(!arm&&g)continue;
          auto cb=[queue commandBuffer];for(int r=0;r<reps;r++)encode(cb,arm,g?8:0,true);
          [cb commit];[cb waitUntilCompleted];
          if(cb.status!=MTLCommandBufferStatusCompleted)return 1;
          double time=(cb.GPUEndTime-cb.GPUStartTime)*1e3/reps;
          if(round)t[arm][g].push_back(time);
        }}
      }
    }
    for(int a=0;a<2;a++)for(int g=0;g<2;g++){auto&v=t[a][g];if(v.empty())continue;std::sort(v.begin(),v.end());printf("timing %ux%u arm=%d group=%d median=%.5f min=%.5f max=%.5f ms\n",w,h,a,g,v[v.size()/2],v.front(),v.back());}
  }
 }
 return 0;
}}
