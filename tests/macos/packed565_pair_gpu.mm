// Exact direct RGB565 packed-pair regression using production kEdramMsl.
// Independent CPU integer quantization and tiled address oracle; exercises
// every native 565 word represented as exact input RGBA8, every channel byte,
// randomized color correlations, forwarding and writeback-only, all endian
// pairs, all guard/padding. Optional --timing is indicative only.
// clang++ -O2 -std=c++17 -fobjc-arc -framework Foundation -framework Metal \
// -Iout/sdk-source/rexglue-sdk/include tests/macos/packed565_pair_gpu.mm \
// -o /tmp/packed565-pair-gpu
#import <Foundation/Foundation.h>
#import <Metal/Metal.h>
#include <rex/graphics/metal/metal_edram_msl.h>
#include <algorithm>
#include <vector>
#include <array>
#include <cstdio>
#include <cstring>
static uint32_t tiled(uint32_t x,uint32_t y,uint32_t pitch){
 uint32_t oi=(((((y>>5)*(pitch>>5))+(x>>5))<<6)|(((y>>1)&7)<<3)|(x&7))<<1;
 uint32_t bank=(y>>4)&1,pipe=((x>>3)&3)^(((y>>3)&1)<<1);
 return ((y&1)<<4)|(pipe<<6)|(bank<<11)|(oi&15)|(((oi>>4)&1)<<5)|(((oi>>5)&7)<<8)|((oi>>8)<<12);
}
static uint16_t endian(uint16_t w,unsigned e){return e?uint16_t((w<<8)|(w>>8)):w;}
static uint16_t pack565(uint32_t src){
 uint32_t r=src&255u,g=(src>>8)&255u,b=(src>>16)&255u;
 return uint16_t(((b*31+127)/255)|(((g*63+127)/255)<<5)|(((r*31+127)/255)<<11));
}
int main(int argc,const char**argv){@autoreleasepool{
 id<MTLDevice> dev=MTLCreateSystemDefaultDevice();if(!dev)return 77;
 auto queue=[dev newCommandQueue];NSError* err=nil;
 NSString* code=[@"#define XE_EDRAM_TILE_WIDTH_SAMPLES 240u\n#define XE_EDRAM_TILE_HEIGHT_SAMPLES 48u\n"
  stringByAppendingString:[NSString stringWithUTF8String:rex::graphics::metal::kEdramMsl]];
 auto lib=[dev newLibraryWithSource:code options:nil error:&err];
 if(!lib){fprintf(stderr,"%s\n",err.localizedDescription.UTF8String);return 1;}
 auto cp=[&](NSString* n){auto p=[dev newComputePipelineStateWithFunction:[lib newFunctionWithName:n] error:&err];if(!p)fprintf(stderr,"%s: %s\n",n.UTF8String,err.localizedDescription.UTF8String);return p;};
 id<MTLComputePipelineState> base[2]={cp(@"resolve_direct_color_packed_1x"),cp(@"resolve_direct_color_packed_fwd_565_1x")};
 id<MTLComputePipelineState> alt[2]={cp(@"resolve_direct_565_pair_1x"),cp(@"resolve_direct_565_pair_fwd_1x")};
 if(!base[0]||!base[1]||!alt[0]||!alt[1])return 1;
 constexpr uint32_t w=512,h=512,sw=3*w+144,sh=3*h,extent=w*h*2,offset=4096,bytes=offset+extent+4096;
 for(uint32_t y=0;y<h;y++)for(uint32_t x=0;x<w;x+=4){
   uint32_t off=tiled(x,y,w);
   if((off&7)||tiled(x+1,y,w)!=off+2||tiled(x+2,y,w)!=off+4||tiled(x+3,y,w)!=off+6){fprintf(stderr,"contiguous tile proof failed\n");return 1;}
 }
 auto tex=[&](MTLPixelFormat fmt,NSUInteger width,NSUInteger height,MTLTextureUsage usage){
  auto d=[MTLTextureDescriptor texture2DDescriptorWithPixelFormat:fmt width:width height:height mipmapped:NO];d.usage=usage;d.storageMode=MTLStorageModeShared;
  return [dev newTextureWithDescriptor:d];
 };
 auto src=tex(MTLPixelFormatRGBA8Unorm,sw,sh,MTLTextureUsageShaderRead);
 id<MTLBuffer> guest[2];id<MTLTexture> fwd[2];
 for(int i=0;i<2;i++){guest[i]=[dev newBufferWithLength:bytes options:MTLResourceStorageModeShared];fwd[i]=tex(MTLPixelFormatB5G6R5Unorm,w,h,MTLTextureUsageShaderWrite);if(!guest[i]||!fwd[i])return 1;}
 if(!src)return 1;
 std::vector<uint32_t> colors(sw*sh);uint32_t s=0xe79276a9;
 for(auto &v:colors){s^=s<<13;s^=s>>17;s^=s<<5;v=s;}
 // Every possible RGB565 code and all input 8-bit channel levels plus
 // independently randomized alpha on the sampled center.
 for(uint32_t i=0;i<65536;i++){
  uint32_t r=(i>>11)&31,g=(i>>5)&63,b=i&31;
  uint32_t a=(i*197)&255;
  colors[(i/w*3+1)*sw+(i%w*3+1)]=((r*255+15)/31)|(((g*255+31)/63)<<8)|(((b*255+15)/31)<<16)|(a<<24);
 }
 for(uint32_t i=65536;i<65536+256;i++){
  uint32_t c=i-65536;colors[(i/w*3+1)*sw+(i%w*3+1)]=c*0x01010101u;
 }
 [src replaceRegion:MTLRegionMake2D(0,0,sw,sh) mipmapLevel:0 withBytes:colors.data() bytesPerRow:sw*4];
 uint32_t p[28]={};float neutral=1;memcpy(p+13,&neutral,4);
 p[11]=1;p[14]=w;p[15]=h;p[16]=4;p[17]=1;p[20]=1;p[21]=offset;p[22]=w;p[25]=extent;
 uint32_t f[5]={4,0,w,h,0},rt=0;
 auto encode=[&](id<MTLCommandBuffer> cb,int a,int fw,int group){
  auto k=[cb computeCommandEncoder];
  auto ps=a?alt[fw]:base[fw];[k setComputePipelineState:ps];
  [k setTexture:src atIndex:0];[k setBuffer:guest[a] offset:0 atIndex:1];[k setBytes:p length:sizeof(p) atIndex:2];
  if(!a)[k setBytes:&rt length:4 atIndex:3];
  if(fw){[k setBytes:f length:sizeof(f) atIndex:5];[k setTexture:fwd[a] atIndex:2];}
  if(!a)[k dispatchThreadgroups:MTLSizeMake(w/8,h/8,1) threadsPerThreadgroup:MTLSizeMake(8,8,1)];
  else {
   NSUInteger tw=group?group:ps.threadExecutionWidth,th=std::min<NSUInteger>(8,ps.maxTotalThreadsPerThreadgroup/tw);
   [k dispatchThreads:MTLSizeMake(w/2,h,1) threadsPerThreadgroup:MTLSizeMake(tw,th,1)];
  }
  [k endEncoding];
 };
 for(int fw=0;fw<2;fw++)for(uint32_t de=0;de<2;de++)for(uint32_t fe=0;fe<(fw?2u:1u);fe++){
  p[18]=de;f[1]=fe;
  for(auto g:guest)memset(g.contents,0xa5,bytes);
  auto cb=[queue commandBuffer];for(int a=0;a<2;a++)encode(cb,a,fw,0);
  [cb commit];[cb waitUntilCompleted];
  if(cb.status!=MTLCommandBufferStatusCompleted){fprintf(stderr,"fault %s\n",cb.error.localizedDescription.UTF8String);return 1;}
  std::vector<uint16_t> oracle(bytes/2,0xa5a5u),forwarded(w*h);
  for(uint32_t y=0;y<h;y++)for(uint32_t x=0;x<w;x++){
   auto word=endian(pack565(colors[(y*3+1)*sw+(x*3+1)]),de);
   oracle[(offset+tiled(x,y,w))/2]=word;
   forwarded[y*w+x]=endian(word,fe);
  }
  for(int a=0;a<2;a++){
   if(memcmp(oracle.data(),guest[a].contents,bytes)){fprintf(stderr,"guest mismatch f%d d%u f%u a%d\n",fw,de,fe,a);return 1;}
   if(!fw)continue;
   std::vector<uint16_t> actual(w*h);
   [fwd[a] getBytes:actual.data() bytesPerRow:w*2 fromRegion:MTLRegionMake2D(0,0,w,h) mipmapLevel:0];
   if(actual!=forwarded){for(uint32_t i=0;i<w*h;i++)if(actual[i]!=forwarded[i]){fprintf(stderr,"forward mismatch at %u actual=%04x expected=%04x f%d d%u fe%u a%d\n",i,actual[i],forwarded[i],fw,de,fe,a);break;}return 1;}
  }
 }
 printf("exact parity PASS 565 both writeback-only and forward; 262144 random/exhaustive colors, all endian pairs, full guest guards, 2 positions per thread\n"); fflush(stdout);
 if(argc>1)for(int fw=0;fw<2;fw++){
  p[18]=1;f[1]=0;
  std::array<std::array<std::vector<double>,2>,2> t;
  for(int round=0;round<10;round++)for(int i=0;i<2;i++){int a=(round+i)%2;
   for(int g=0;g<2;g++){@autoreleasepool {
    if(!a&&g)continue;
    auto cb=[queue commandBuffer];for(int r=0;r<20;r++)encode(cb,a,fw,g?8:0);
    [cb commit];[cb waitUntilCompleted];if(cb.status!=MTLCommandBufferStatusCompleted)return 1;
    if(round>1)t[a][g].push_back((cb.GPUEndTime-cb.GPUStartTime)*1000.0/20.);
   }}
  }
  for(int a=0;a<2;a++)for(int g=0;g<2;g++){auto&v=t[a][g];if(v.empty())continue;std::sort(v.begin(),v.end());printf("565 forward=%d arm=%d group=%d median=%.5f min=%.5f max=%.5f ms\n",fw,a,g,v[v.size()/2],v.front(),v.back());}
 }
 return 0;
}}
