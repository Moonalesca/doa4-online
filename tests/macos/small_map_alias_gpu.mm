// Exact small-map 1x RGBA8 EDRAM layout handoff/fusion regression.
// Uses actual kEdramMsl functions. Compares original pack+materialize against
// direct attachment transfer and canonical-preserving fused transfer, both
// compute and render. Covers real base/pitch/extent, partial tile rows, output
// and canonical guard/padding, independent CPU remap. Optional --timing.
// clang++ -O2 -std=c++17 -fobjc-arc -framework Foundation -framework Metal \
// -Iout/sdk-source/rexglue-sdk/include tests/macos/small_map_alias_gpu.mm \
// -o /tmp/small-map-alias-gpu
#import <Foundation/Foundation.h>
#import <Metal/Metal.h>
#include <rex/graphics/metal/metal_edram_msl.h>
#include <algorithm>
#include <vector>
#include <array>
#include <cstdio>
#include <cstring>
struct Shape{uint32_t base,pitch,width,height;};
int main(int argc,const char**argv){@autoreleasepool{
 id<MTLDevice> dev=MTLCreateSystemDefaultDevice();if(!dev)return 77;
 auto queue=[dev newCommandQueue];NSError* err=nil;
 NSString* code=[@"#define XE_EDRAM_TILE_WIDTH_SAMPLES 240u\n#define XE_EDRAM_TILE_HEIGHT_SAMPLES 48u\n"
   stringByAppendingString:[NSString stringWithUTF8String:rex::graphics::metal::kEdramMsl]];
 auto lib=[dev newLibraryWithSource:code options:nil error:&err];if(!lib){fprintf(stderr,"%s\n",err.localizedDescription.UTF8String);return 1;}
 auto cp=[&](NSString* n){auto p=[dev newComputePipelineStateWithFunction:[lib newFunctionWithName:n] error:&err];if(!p)fprintf(stderr,"%s: %s\n",n.UTF8String,err.localizedDescription.UTF8String);return p;};
 auto pack=cp(@"pack_color_range"),mat=cp(@"materialize_color_range"),fused=cp(@"small_map_fused_cs"),direct=cp(@"small_map_handoff_cs");
 auto rp=[&](NSString* name){
   auto d=[MTLRenderPipelineDescriptor new];d.vertexFunction=[lib newFunctionWithName:@"xe_color_vs"];d.fragmentFunction=[lib newFunctionWithName:name];d.colorAttachments[0].pixelFormat=MTLPixelFormatRGBA8Unorm;
   auto p=[dev newRenderPipelineStateWithDescriptor:d error:&err];if(!p)fprintf(stderr,"%s: %s\n",name.UTF8String,err.localizedDescription.UTF8String);return p;
 };
 auto fused_render=rp(@"small_map_fused_fs"),direct_render=rp(@"small_map_handoff_fs");
 if(!pack||!mat||!fused||!direct||!fused_render||!direct_render)return 1;
 const Shape a{1440,4,960,2160},b{1472,7,1680,1536};
 constexpr uint32_t total_words=2048u*240u*48u;
 auto tex=[&](Shape s, MTLTextureUsage usage){
  auto d=[MTLTextureDescriptor texture2DDescriptorWithPixelFormat:MTLPixelFormatRGBA8Unorm width:s.width height:s.height mipmapped:NO];d.usage=usage;d.storageMode=MTLStorageModeShared;
  return [dev newTextureWithDescriptor:d];
 };
 for(int direction=0;direction<2;direction++){
   Shape srcshape=direction==0?a:b,dstshape=direction==0?b:a;
   auto src=tex(srcshape,MTLTextureUsageShaderRead);
   if(!src)return 1;
   std::vector<uint32_t> input(srcshape.width*srcshape.height);
   uint32_t rng=0xa1b2cd34;
   for(auto &v:input){rng^=rng<<13;rng^=rng>>17;rng^=rng<<5;v=rng;}
   [src replaceRegion:MTLRegionMake2D(0,0,srcshape.width,srcshape.height) mipmapLevel:0 withBytes:input.data() bytesPerRow:srcshape.width*4];
   id<MTLTexture> dst[5];id<MTLBuffer> canonical[5];
   for(int i=0;i<5;i++){
     dst[i]=tex(dstshape,MTLTextureUsageShaderWrite|MTLTextureUsageRenderTarget);
     canonical[i]=[dev newBufferWithLength:size_t(total_words)*4 options:MTLResourceStorageModeShared];
     if(!dst[i]||!canonical[i])return 1;
   }
   auto coord=[](Shape s,uint32_t tile,uint32_t x,uint32_t y){uint32_t local=tile-s.base;return ((local/s.pitch)*48u+y)*s.width+(local%s.pitch)*240u+x;};
   for(auto range:(direction==0?std::vector<std::pair<uint32_t,uint32_t>>{{1472,1620},{1481,1617}}:
                                 std::vector<std::pair<uint32_t,uint32_t>>{{1472,1556},{1479,1508}})){
     uint32_t first=range.first,end=range.second;
     std::vector<uint32_t> output(dstshape.width*dstshape.height,0xa5a5a5a5u),sentinel=output;
     std::vector<uint32_t> expected_canonical(total_words,0xa5a5a5a5u);
     for(uint32_t t=first;t<end;t++)for(uint32_t y=0;y<48;y++)for(uint32_t x=0;x<240;x++){
       uint32_t word=input[coord(srcshape,t,x,y)];
       output[coord(dstshape,t,x,y)]=word;
       expected_canonical[(t*48u+y)*240u+x]=word;
     }
     for(int i=0;i<5;i++){
       memset(canonical[i].contents,0xa5,size_t(total_words)*4);
       [dst[i] replaceRegion:MTLRegionMake2D(0,0,dstshape.width,dstshape.height) mipmapLevel:0 withBytes:sentinel.data() bytesPerRow:dstshape.width*4];
     }
     uint32_t p[6]={srcshape.base,srcshape.pitch,dstshape.base,dstshape.pitch,first,end};
     uint32_t span[2]={first,end},fmt=0;
     auto encode=[&](id<MTLCommandBuffer> cb,int arm){
       if(arm==0)for(int m=0;m<2;m++){
         const Shape s=m?dstshape:srcshape;
         uint32_t surface[6]={s.base,s.pitch,0u,0u,0u,total_words};
         uint32_t start=(first-s.base)/s.pitch*48u;
         uint32_t stop=((end-s.base+s.pitch-1u)/s.pitch)*48u;
         auto ps=m?mat:pack;auto e=[cb computeCommandEncoder];[e setComputePipelineState:ps];
         [e setTexture:m?dst[arm]:src atIndex:0];[e setBuffer:canonical[arm] offset:0 atIndex:0];[e setBytes:surface length:sizeof(surface) atIndex:1];[e setBytes:&fmt length:4 atIndex:2];[e setBytes:span length:sizeof(span) atIndex:3];[e setBytes:&start length:4 atIndex:7];
         NSUInteger tw=ps.threadExecutionWidth,th=ps.maxTotalThreadsPerThreadgroup/tw;
         [e dispatchThreads:MTLSizeMake(s.width,stop-start,1) threadsPerThreadgroup:MTLSizeMake(tw,th,1)];[e endEncoding];
       }else if(arm<=2){
         auto e=[cb computeCommandEncoder];[e setComputePipelineState:arm==1?direct:fused];[e setTexture:src atIndex:0];[e setTexture:dst[arm] atIndex:1];[e setBytes:p length:sizeof(p) atIndex:1];if(arm==2)[e setBuffer:canonical[arm] offset:0 atIndex:0];
         [e dispatchThreadgroups:MTLSizeMake(15,6,end-first) threadsPerThreadgroup:MTLSizeMake(16,8,1)];[e endEncoding];
       }else{
         auto pd=[MTLRenderPassDescriptor renderPassDescriptor];pd.colorAttachments[0].texture=dst[arm];pd.colorAttachments[0].loadAction=MTLLoadActionLoad;pd.colorAttachments[0].storeAction=MTLStoreActionStore;
         auto e=[cb renderCommandEncoderWithDescriptor:pd];[e setRenderPipelineState:arm==3?direct_render:fused_render];[e setFragmentTexture:src atIndex:0];[e setFragmentBytes:p length:sizeof(p) atIndex:1];if(arm==4)[e setFragmentBuffer:canonical[arm] offset:0 atIndex:0];
         uint32_t row=(first-dstshape.base)/dstshape.pitch*48u,bottom=((end-dstshape.base+dstshape.pitch-1u)/dstshape.pitch)*48u;
         [e setScissorRect:MTLScissorRect{0,row,dstshape.width,bottom-row}];[e drawPrimitives:MTLPrimitiveTypeTriangle vertexStart:0 vertexCount:3];[e endEncoding];
       }
     };
     auto cb=[queue commandBuffer];for(int arm=0;arm<5;arm++)encode(cb,arm);
     [cb commit];[cb waitUntilCompleted];if(cb.status!=MTLCommandBufferStatusCompleted){fprintf(stderr,"fault %s\n",cb.error.localizedDescription.UTF8String);return 1;}
     for(int arm=0;arm<5;arm++){
       std::vector<uint32_t> actual(dstshape.width*dstshape.height);
       [dst[arm] getBytes:actual.data() bytesPerRow:dstshape.width*4 fromRegion:MTLRegionMake2D(0,0,dstshape.width,dstshape.height) mipmapLevel:0];
       if(actual!=output){fprintf(stderr,"alias mismatch arm%d dir%d\n",arm,direction);return 1;}
       if(arm==1||arm==3){
         for(uint32_t i=0;i<total_words;i++)if(static_cast<const uint32_t*>(canonical[arm].contents)[i]!=0xa5a5a5a5u){fprintf(stderr,"direct touched canonical\n");return 1;}
       }else if(memcmp(expected_canonical.data(),canonical[arm].contents,size_t(total_words)*4)){fprintf(stderr,"canonical mismatch arm%d dir%d\n",arm,direction);return 1;}
     }
     printf("small map alias parity PASS direction=%d range=[%u,%u) direct/fused compute and render, all output and canonical padding\n",direction,first,end);fflush(stdout);
     if(argc>1&&range== (direction==0?std::pair<uint32_t,uint32_t>{1472,1620}:std::pair<uint32_t,uint32_t>{1472,1556})){
       std::array<std::vector<double>,5> times;
       for(int round=0;round<10;round++)for(int i=0;i<5;i++){@autoreleasepool{
         int arm=(i+round)%5;auto work=[queue commandBuffer];for(int j=0;j<10;j++)encode(work,arm);[work commit];[work waitUntilCompleted];
         if(work.status!=MTLCommandBufferStatusCompleted)return 1;
         if(round>1)times[arm].push_back((work.GPUEndTime-work.GPUStartTime)*1e3/10.);
       }}
       for(int arm=0;arm<5;arm++){auto&v=times[arm];std::sort(v.begin(),v.end());printf("small map direction=%d arm=%d median=%.5f min=%.5f max=%.5f ms\n",direction,arm,v[v.size()/2],v.front(),v.back());}
     }
   }
 }
 return 0;
}}
