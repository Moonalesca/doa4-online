// Exact fused native D24S8 depth/stencil prefix of the 1920x2208 2x scene.
// clang++ -std=c++17 -O2 -fobjc-arc -framework Foundation -framework Metal \
//   -Iout/sdk-source/rexglue-sdk/include tests/macos/native_scene_depth_prefix_fusion_gpu.mm \
//   -o /tmp/native-scene-depth-prefix-fusion-gpu
// Run standalone, no game. Checks all samples including padded rows.
#import <Foundation/Foundation.h>
#import <Metal/Metal.h>
#include <algorithm>
#include <rex/graphics/metal/metal_edram_msl.h>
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
 NSString* source = [NSString stringWithFormat:@"#define XE_EDRAM_TILE_WIDTH_SAMPLES 240u\n#define XE_EDRAM_TILE_HEIGHT_SAMPLES 48u\n%s\n%@",rex::graphics::metal::kEdramMsl,kSource];
 id<MTLLibrary> lib=[dev newLibraryWithSource:source options:nil error:&err];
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
 normal.depthCompareFunction=MTLCompareFunctionLessEqual;normal.depthWriteEnabled=YES;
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

   id<MTLRenderPipelineState> native[2];
   for(unsigned fused=0;fused<2;++fused) {
      auto d=[MTLRenderPipelineDescriptor new];
      d.vertexFunction=[lib newFunctionWithName:@"xe_uniform_depth_2x_vs"];
      d.rasterSampleCount=2;
      d.depthAttachmentPixelFormat=MTLPixelFormatDepth32Float_Stencil8;
      d.stencilAttachmentPixelFormat=MTLPixelFormatDepth32Float_Stencil8;
      if(fused) {
        d.colorAttachments[0].pixelFormat=MTLPixelFormatRGBA8Unorm;
        d.colorAttachments[0].writeMask=MTLColorWriteMaskNone;
      }
      native[fused]=[dev newRenderPipelineStateWithDescriptor:d error:&err];
      if(!native[fused]){fprintf(stderr,"pipeline %u: %s\n",fused,err.localizedDescription.UTF8String);return 1;}
   }
   auto route=[&](id<MTLCommandBuffer> cb, Surface s,bool fused,float dep,uint32_t st){
     MTLRenderPassDescriptor* d=pass(s,false,false,false);
     if(!fused)d.colorAttachments[0].texture=nil;
     id<MTLRenderCommandEncoder> e=[cb renderCommandEncoderWithDescriptor:d];
     if(!e)return false;
     [e setRenderPipelineState:native[fused?1:0]];
     [e setDepthStencilState:init_ds];
     [e setStencilReferenceValue:st];
     [e setVertexBytes:&dep length:sizeof(dep) atIndex:0];
     [e setViewport:MTLViewport{0,0,double(W),double(H),0,1}];
     [e setScissorRect:MTLScissorRect{0,0,W,B}];
     [e drawPrimitives:MTLPrimitiveTypeTriangle vertexStart:0 vertexCount:3];
     if(!fused){
       [e endEncoding];
       e=[cb renderCommandEncoderWithDescriptor:pass(s,false,false,false)];
       if(!e)return false;
     }
     [e setRenderPipelineState:upd];[e setDepthStencilState:upd_ds];
     // Repeated draw state changes after preamble; one overlaps its edge.
     [e setViewport:MTLViewport{0,0,double(W),double(H),0,1}];
     [e setScissorRect:MTLScissorRect{17,32,W-67,B-109}];
     uint32_t seed=0x8abcdef0u;
     [e setFragmentBytes:&seed length:4 atIndex:0];
     [e drawPrimitives:MTLPrimitiveTypeTriangle vertexStart:0 vertexCount:3];
     [e setScissorRect:MTLScissorRect{31,B-27,W-77,H-B+22}];
     seed=0x98765432u;
     [e setFragmentBytes:&seed length:4 atIndex:0];
     [e drawPrimitives:MTLPrimitiveTypeTriangle vertexStart:0 vertexCount:3];
     [e endEncoding];return true;
   };
   for(float dep:{0.0f,1.0f})for(uint32_t st:{0u,91u,255u}) {
      auto cb=[queue commandBuffer];
      for(Surface s:{full,bounded})if(!draw(cb,s,false,false,true,{0,0,W,H},0))return 1;
      if(!route(cb,full,false,dep,st)||!route(cb,bounded,true,dep,st)||!finish(cb))return 1;
      char label[64];snprintf(label,sizeof(label),"fused prepass depth=%.0f stencil=%u",dep,st);
      if(!compare(full,bounded,label))return 1;
   }
   std::vector<double> timings[2];
   for(unsigned rep=0;rep<20;++rep)for(unsigned i=0;i<2;++i) {
      bool fused=(rep&1)?1-i:i;
      auto cb=[queue commandBuffer];
      if(!route(cb,fused?bounded:full,fused,1.0f,91u)||!finish(cb))return 1;
      if(rep>=3)timings[fused].push_back((cb.GPUEndTime-cb.GPUStartTime)*1000);
   }
   for(auto& t:timings)std::sort(t.begin(),t.end());
   printf("timing baseline %.3f ms fused %.3f ms\n",timings[0][timings[0].size()/2],timings[1][timings[1].size()/2]);
 }}
 return 0;
}}
