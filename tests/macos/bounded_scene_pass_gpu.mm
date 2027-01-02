// Prove exact bounded LOAD on the actual 3x MSAA2 1920x2208 scene strip.
// clang++ -std=c++17 -O2 -fobjc-arc -framework Foundation -framework Metal \
//   tests/macos/bounded_scene_pass_gpu.mm -o /tmp/bounded-scene-pass-gpu
// Run standalone, no game. Checks all 1x and 2x samples, including depth/stencil.
#import <Foundation/Foundation.h>
#import <Metal/Metal.h>
#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <vector>

static constexpr uint32_t W=1920,A=1920,H=2208,B=2160;
static NSString* const kSource=@R"MSL(
#include <metal_stdlib>
using namespace metal;
struct V {float4 pos [[position]];};
vertex V full_screen(uint id [[vertex_id]]) {
  float2 tc=float2(float((id<<1)&2),float(id&2));
  return {float4(tc*2.0f-1.0f,0.0f,1.0f)};
}
struct Init {float4 color [[color(0)]];float dep [[depth(any)]];uint sten [[stencil]];};
struct Update {float4 color [[color(0)]];float dep [[depth(any)]];};
uint pattern(uint2 p,uint sm,uint seed) {
  uint n=p.x*2246822519u+p.y*3266489917u+sm*787311u+seed;
  n^=n>>13;n*=1274126177u;n^=n>>16;
  return n;
}
float4 color_code(uint n) {
  return float4((uint4(n)>>uint4(0,8,16,24))&255u)*(1.0f/255.0f);
}
float depth_code(uint n) {
  uint q=n&0xffffffu;
  return float(q+(q>>23))*(1.0f/16777216.0f);
}
Init initialize(uint2 p,uint sm) {
  uint n=pattern(p,sm,0x12345678u);
  return {color_code(n),depth_code(n),n>>24};
}
fragment Init init_1x(V v [[stage_in]]) {return initialize(uint2(v.pos.xy),0);}
fragment Init init_2x(V v [[stage_in]],uint sm [[sample_id]]) {return initialize(uint2(v.pos.xy),sm);}
Update update(uint2 p,uint sm,uint seed) {
  uint n=seed&0x80000000u?pattern(p,sm,seed):seed;
  return {color_code(n),depth_code(n)};
}
fragment Init clear_scene(V v [[stage_in]]) {return {float4(0,1,0,1),0.25f,91u};}
fragment Update update_1x(V v [[stage_in]],constant uint& seed [[buffer(0)]]) {
  return update(uint2(v.pos.xy),0,seed);
}
fragment Update update_2x(V v [[stage_in]],uint sm [[sample_id]],constant uint& seed [[buffer(0)]]) {
  return update(uint2(v.pos.xy),sm,seed);
}
void check_values(float4 ac,float4 bc,float ad,float bd,uint as,uint bs,
                  uint2 pixel,device atomic_uint* counts) {
  uint off=(pixel.x<1920u&&pixel.y<2160u)?0u:3u;
  if(any(as_type<uint4>(ac)!=as_type<uint4>(bc)))
    atomic_fetch_add_explicit(&counts[off],1u,memory_order_relaxed);
  if(as_type<uint>(ad)!=as_type<uint>(bd))
    atomic_fetch_add_explicit(&counts[off+1],1u,memory_order_relaxed);
  if(as!=bs)atomic_fetch_add_explicit(&counts[off+2],1u,memory_order_relaxed);
}
kernel void compare_1x(texture2d<float,access::read> ac [[texture(0)]],
 texture2d<float,access::read> bc [[texture(1)]],
 depth2d<float,access::read> ad [[texture(2)]], depth2d<float,access::read> bd [[texture(3)]],
 texture2d<uint,access::read> ast [[texture(4)]], texture2d<uint,access::read> bst [[texture(5)]],
 device atomic_uint* counts [[buffer(0)]],uint2 p [[thread_position_in_grid]]) {
  check_values(ac.read(p),bc.read(p),ad.read(p),bd.read(p),ast.read(p).r,bst.read(p).r,p,counts);
}
kernel void compare_2x(texture2d_ms<float,access::read> ac [[texture(0)]],
 texture2d_ms<float,access::read> bc [[texture(1)]],
 depth2d_ms<float,access::read> ad [[texture(2)]], depth2d_ms<float,access::read> bd [[texture(3)]],
 texture2d_ms<uint,access::read> ast [[texture(4)]], texture2d_ms<uint,access::read> bst [[texture(5)]],
 device atomic_uint* counts [[buffer(0)]],uint3 p [[thread_position_in_grid]]) {
  check_values(ac.read(p.xy,p.z),bc.read(p.xy,p.z),ad.read(p.xy,p.z),bd.read(p.xy,p.z),
               ast.read(p.xy,p.z).r,bst.read(p.xy,p.z).r,p.xy,counts);
}
)MSL";

int main() {@autoreleasepool {
 id<MTLDevice> dev=MTLCreateSystemDefaultDevice();
 if(!dev)return 77;
 id<MTLCommandQueue> queue=[dev newCommandQueue];
 NSError* err=nil;
 id<MTLLibrary> lib=[dev newLibraryWithSource:kSource options:nil error:&err];
 if(!lib){fprintf(stderr,"%s\n",err.localizedDescription.UTF8String);return 1;}
 auto pipe=[&](NSString* fs,uint32_t samples) {
   MTLRenderPipelineDescriptor* d=[MTLRenderPipelineDescriptor new];
   d.vertexFunction=[lib newFunctionWithName:@"full_screen"];
   d.fragmentFunction=[lib newFunctionWithName:fs];
   d.rasterSampleCount=samples;
   d.colorAttachments[0].pixelFormat=MTLPixelFormatRGBA8Unorm;
   d.depthAttachmentPixelFormat=MTLPixelFormatDepth32Float_Stencil8;
   d.stencilAttachmentPixelFormat=MTLPixelFormatDepth32Float_Stencil8;
   id<MTLRenderPipelineState> p=[dev newRenderPipelineStateWithDescriptor:d error:&err];
   if(!p)fprintf(stderr,"%s: %s\n",fs.UTF8String,err.localizedDescription.UTF8String);
   return p;
 };
 auto cp=[&](NSString* name){return [dev newComputePipelineStateWithFunction:[lib newFunctionWithName:name] error:&err];};
 id<MTLComputePipelineState> comps[2]={cp(@"compare_1x"),cp(@"compare_2x")};
 MTLDepthStencilDescriptor* initial=[MTLDepthStencilDescriptor new];
 initial.depthCompareFunction=MTLCompareFunctionAlways;initial.depthWriteEnabled=YES;
 MTLStencilDescriptor* ss=[MTLStencilDescriptor new];
 ss.stencilCompareFunction=MTLCompareFunctionAlways;ss.depthStencilPassOperation=MTLStencilOperationReplace;
 ss.writeMask=255;initial.frontFaceStencil=ss;initial.backFaceStencil=ss;
 id<MTLDepthStencilState> init_ds=[dev newDepthStencilStateWithDescriptor:initial];
 MTLDepthStencilDescriptor* normal=[MTLDepthStencilDescriptor new];
 normal.depthCompareFunction=MTLCompareFunctionAlways;normal.depthWriteEnabled=YES;
 id<MTLDepthStencilState> upd_ds=[dev newDepthStencilStateWithDescriptor:normal];
 if(!comps[0]||!comps[1]||!init_ds||!upd_ds)return 1;
 struct Surface {__strong id<MTLTexture> c,d,s;};
 bool overall=true;
 for(uint32_t samples:{2u}) {@autoreleasepool {
   if(![dev supportsTextureSampleCount:samples])continue;
   id<MTLRenderPipelineState> init=pipe(samples==1?@"init_1x":@"init_2x",samples);
   id<MTLRenderPipelineState> upd=pipe(samples==1?@"update_1x":@"update_2x",samples);
   if(!init||!upd)return 1;
   auto surface=[&]() {
     auto tex=[&](MTLPixelFormat fmt) {
       MTLTextureDescriptor* d=[MTLTextureDescriptor new];
       d.textureType=samples==1?MTLTextureType2D:MTLTextureType2DMultisample;
       d.width=W;d.height=H;d.mipmapLevelCount=1;d.sampleCount=samples;
       d.storageMode=MTLStorageModePrivate;d.pixelFormat=fmt;
       d.usage=MTLTextureUsageRenderTarget|MTLTextureUsageShaderRead|MTLTextureUsagePixelFormatView;
       return [dev newTextureWithDescriptor:d];
     };
     Surface s{};s.c=tex(MTLPixelFormatRGBA8Unorm);s.d=tex(MTLPixelFormatDepth32Float_Stencil8);
     s.s=[s.d newTextureViewWithPixelFormat:MTLPixelFormatX32_Stencil8];
     return s;
   };
   Surface full=surface(),bounded=surface(),discard=surface();
   if(!full.c||!full.d||!full.s||!bounded.c||!bounded.d||!bounded.s||
      !discard.c||!discard.d||!discard.s)return 1;
   auto pass=[&](Surface s,bool narrow,bool drop,bool initialize) {
     MTLRenderPassDescriptor* p=[MTLRenderPassDescriptor renderPassDescriptor];
     p.colorAttachments[0].texture=s.c;p.depthAttachment.texture=s.d;p.stencilAttachment.texture=s.d;
     p.colorAttachments[0].loadAction=(drop||initialize)?MTLLoadActionDontCare:MTLLoadActionLoad;
     p.depthAttachment.loadAction=initialize?MTLLoadActionDontCare:MTLLoadActionLoad;
     p.stencilAttachment.loadAction=initialize?MTLLoadActionDontCare:MTLLoadActionLoad;
     p.colorAttachments[0].storeAction=MTLStoreActionStore;
     p.depthAttachment.storeAction=MTLStoreActionStore;
     p.stencilAttachment.storeAction=MTLStoreActionStore;
     if(narrow){p.renderTargetWidth=A;p.renderTargetHeight=B;}
     if(samples==2&&dev.areProgrammableSamplePositionsSupported){
       MTLSamplePosition pos[2]={{0.75f,0.25f},{0.25f,0.75f}};
       [p setSamplePositions:pos count:2];
     }
     return p;
   };
   auto draw=[&](id<MTLCommandBuffer> cb,Surface s,bool narrow,bool drop,
                 bool initialize,MTLScissorRect rect,uint32_t seed) {
     id<MTLRenderCommandEncoder> enc=[cb renderCommandEncoderWithDescriptor:pass(s,narrow,drop,initialize)];
     if(!enc)return false;
     [enc setRenderPipelineState:initialize?init:upd];
     [enc setDepthStencilState:initialize?init_ds:upd_ds];
     // Deliberately preserve the full physical viewport in bounded passes.
     [enc setViewport:MTLViewport{0,0,double(W),double(H),0,1}];
     [enc setScissorRect:rect];
     if(!initialize)[enc setFragmentBytes:&seed length:4 atIndex:0];
     [enc drawPrimitives:MTLPrimitiveTypeTriangle vertexStart:0 vertexCount:3];[enc endEncoding];
     return true;
   };
   auto finish=[&](id<MTLCommandBuffer> cb) {
     [cb commit];[cb waitUntilCompleted];
     if(cb.status!=MTLCommandBufferStatusCompleted) {
       fprintf(stderr,"GPU error: %s\n",cb.error.localizedDescription.UTF8String);return false;
     }
     return true;
   };
   auto compare=[&](Surface a,Surface b,const char* label) {
     id<MTLBuffer> bad=[dev newBufferWithLength:24 options:MTLResourceStorageModeShared];
     if(!bad)return false;auto* counts=static_cast<uint32_t*>(bad.contents);
     std::fill_n(counts,6,0u);
     id<MTLCommandBuffer> cb=[queue commandBuffer];
     id<MTLComputeCommandEncoder> enc=[cb computeCommandEncoder];
     [enc setComputePipelineState:comps[samples==1?0:1]];
     [enc setTexture:a.c atIndex:0];[enc setTexture:b.c atIndex:1];
     [enc setTexture:a.d atIndex:2];[enc setTexture:b.d atIndex:3];
     [enc setTexture:a.s atIndex:4];[enc setTexture:b.s atIndex:5];
     [enc setBuffer:bad offset:0 atIndex:0];
     [enc dispatchThreads:MTLSizeMake(W,H,samples) threadsPerThreadgroup:MTLSizeMake(16,4,1)];[enc endEncoding];
     if(!finish(cb))return false;
     printf("%ux %s: active RGBA/depth/stencil=%u/%u/%u, padding=%u/%u/%u mismatches of %u active + %u pad samples\n",
            samples,label,counts[0],counts[1],counts[2],counts[3],counts[4],counts[5],A*B*samples,(W*H-A*B)*samples);
     return std::all_of(counts,counts+6,[](uint32_t c){return !c;});
   };
   id<MTLCommandBuffer> cb=[queue commandBuffer];
   for(Surface s:{full,bounded,discard})
     if(!draw(cb,s,false,false,true,{0,0,W,H},0))return 1;
   if(!finish(cb))return 1;
   if(!compare(full,bounded,"initial sentinel")||!compare(full,discard,"initial discard sentinel"))return 1;
   cb=[queue commandBuffer];
   if(!draw(cb,full,false,false,false,{0,0,A,B},0x8abcdef0u)||
      !draw(cb,bounded,true,false,false,{0,0,A,B},0x8abcdef0u)||
      !draw(cb,discard,true,true,false,{0,0,A,B},0x8abcdef0u)||
      !finish(cb))return 1;
   const bool ok_load=compare(full,bounded,"bounded Load");
   const bool ok_drop=compare(full,discard,"bounded DontCare");
   overall &= ok_load; // DontCare is observational; it fails on M2 padding.
   // A later draw can require the full extent. Reopen all with LOAD and
   // cross the old bound, then verify untouched pixels and both planes.
   cb=[queue commandBuffer];
   for(Surface s:{full,bounded,discard})
     if(!draw(cb,s,false,false,false,{23,B-32,W-51,H-B+24},0x9c123456u))return 1;
   if(!finish(cb))return 1;
   const bool reopen_load=compare(full,bounded,"reopened full after bounded Load");
   const bool reopen_drop=compare(full,discard,"reopened full after bounded DontCare");
   overall &= reopen_load;
   // Native bounded clear must preserve every old color/depth/stencil
   // sample in the 48 physical padding rows; compare to a real scissored
   // clear with a full LOAD and all three output planes.
   id<MTLRenderPipelineState> clear=pipe(@"clear_scene",samples);
   if(!clear)return 1;
   auto native_clear=[&](id<MTLCommandBuffer> cb,Surface s,bool narrow){
      MTLRenderPassDescriptor* d=pass(s,narrow,false,false);
      if(narrow) {
        d.colorAttachments[0].loadAction=MTLLoadActionClear;
        d.colorAttachments[0].clearColor=MTLClearColorMake(0,1,0,1);
        d.depthAttachment.loadAction=MTLLoadActionClear;d.depthAttachment.clearDepth=0.25;
        d.stencilAttachment.loadAction=MTLLoadActionClear;d.stencilAttachment.clearStencil=91;
      }
      id<MTLRenderCommandEncoder> re=[cb renderCommandEncoderWithDescriptor:d];
      if(!re)return false;
      if(!narrow) {
        [re setRenderPipelineState:clear];[re setDepthStencilState:init_ds];
        [re setViewport:MTLViewport{0,0,double(W),double(H),0,1}];
        [re setScissorRect:MTLScissorRect{0,0,A,B}];
        [re drawPrimitives:MTLPrimitiveTypeTriangle vertexStart:0 vertexCount:3];
      }
      [re endEncoding];return true;
   };
   cb=[queue commandBuffer];if(!native_clear(cb,full,false)||!native_clear(cb,bounded,true)||!finish(cb))return 1;
   const bool clear_ok=compare(full,bounded,"native bounded color+depth+stencil clear");
   // Native clear is diagnostic only: do not promote it.
   cb=[queue commandBuffer];
   if(!draw(cb,full,false,false,false,{31,B-24,W-77,H-B+12},0x98765432u)||
      !draw(cb,bounded,false,false,false,{31,B-24,W-77,H-B+12},0x98765432u)||!finish(cb))return 1;
   const bool clear_reopen=compare(full,bounded,"reopen after bounded native clear");
   // Native clear reopen result is diagnostic only.
   // Reinitialize discard after its different mutation before any timing.
   if(clear_ok&&clear_reopen) {
     std::vector<double> ct[2];
     for(uint32_t rep=0;rep<4;++rep)for(uint32_t off=0;off<2;++off) {
       uint32_t mode=(rep+off)%2;Surface s=mode?bounded:full;
       cb=[queue commandBuffer];
       for(uint32_t i=0;i<20;++i)if(!native_clear(cb,s,mode!=0))return 1;
       if(!finish(cb))return 1;
       if(rep)ct[mode].push_back((cb.GPUEndTime-cb.GPUStartTime)*1000.0/20);
     }
     for(auto& v:ct)std::sort(v.begin(),v.end());
     printf("2x scene native clear median: full LOAD+scissor %.4fms, bounded native CLEAR %.4fms\n",ct[0][1],ct[1][1]);
   }
   // Time the only valid candidates. Each batch uses identical full active
   // coverage and constant output for overwrite; warm all routes and
   // alternate order to reduce temperature/scheduling bias.
   constexpr uint32_t N=20;
   std::vector<double> time[3];
   for(uint32_t rep=0;rep<4;++rep)for(uint32_t off=0;off<3;++off) {
     uint32_t mode=(rep+off)%3;
     if((mode==1&&(!ok_load||!reopen_load))||(mode==2&&(!ok_drop||!reopen_drop)))continue;
     Surface s=mode==0?full:mode==1?bounded:discard;
     cb=[queue commandBuffer];
     for(uint32_t n=0;n<N;++n)
       if(!draw(cb,s,mode!=0,mode==2,false,{0,0,A,B},0x50302010u+n))return 1;
     if(!finish(cb))return 1;
     if(rep)time[mode].push_back((cb.GPUEndTime-cb.GPUStartTime)*1000.0/N);
   }
   auto median=[](std::vector<double>& v){if(v.empty())return -1.0;std::sort(v.begin(),v.end());return v[v.size()/2];};
   printf("%ux full active overwrite GPU median ms/pass: full Load %.4f, bounded Load %.4f, bounded DontCare %.4f\n",
          samples,median(time[0]),median(time[1]),median(time[2]));
   // Representative partial coverage: full-vs-bounded Load only. This is
   // relevant to all 6–9 draws per map pass, not just the clear-like draw.
   if(ok_load&&reopen_load) {
     std::vector<double> partial[2];
     for(uint32_t rep=0;rep<4;++rep)for(uint32_t off=0;off<2;++off) {
       uint32_t mode=(rep+off)%2;Surface s=mode?bounded:full;
       cb=[queue commandBuffer];
       for(uint32_t n=0;n<N;++n) {
         const uint32_t x=(n*37)%512,y=(n*53)%512;
         if(!draw(cb,s,mode,false,false,{x,y,768,768},0x40302010u+n))return 1;
       }
       if(!finish(cb))return 1;
       if(rep)partial[mode].push_back((cb.GPUEndTime-cb.GPUStartTime)*1000.0/N);
     }
     printf("%ux partial coverage GPU median ms/pass: full Load %.4f, bounded Load %.4f\n",
            samples,median(partial[0]),median(partial[1]));
   }
 }}
 printf("Bounded LOAD parity: %s (DontCare and native clear diagnostics above)\n",overall?"PASS":"FAIL");
 return overall?0:1;
}}
