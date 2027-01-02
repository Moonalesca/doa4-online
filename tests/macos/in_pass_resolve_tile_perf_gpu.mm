// Isolated timing probe, not a substitute for game benchmark.
// clang++ -std=c++17 -fobjc-arc -framework Foundation -framework Metal \
// -Iout/sdk-source/rexglue-sdk/include tests/macos/in_pass_resolve_perf_gpu.mm \
// -o /tmp/in-pass-resolve-perf-gpu
#import <Foundation/Foundation.h>
#import <Metal/Metal.h>
#include <rex/graphics/metal/metal_edram_msl.h>
#include <rex/graphics/metal/metal_in_pass_resolve_msl.h>
#include <algorithm>
#include <vector>
#include <array>
#include <cstdio>
#include <cstring>
static const char* kTile=R"MSL(#include <metal_imageblocks>
struct TileColor { float4 value [[color(0)]]; };
kernel void proto_tile_resolve(imageblock<TileColor,imageblock_layout_implicit> image,
    ushort2 local [[thread_position_in_threadgroup]],
    ushort2 group [[threadgroup_position_in_grid]],
    ushort2 threads [[threads_per_threadgroup]],
    device uchar* guest [[buffer(0)]],
    constant CanonicalResolveParams& p [[buffer(1)]],
    constant XeResolveForward& f [[buffer(2)]],
    texture2d_array<float,access::write> snap [[texture(0)]],
    texture2d<float,access::write> forward [[texture(1)]]) {
  uint2 host=uint2(group)*uint2(threads)+uint2(local);
  uint2 scale=xe_resolution_scale();
  uint2 texel=host/scale;
  if (texel.x >= p.width || texel.y >= p.height) return;
  float4 color=image.read(local).value;
  snap.write(color.bgra,host,0u);
  if (all(host % scale == (scale>>1u))) {
    uint off=xe_tiled2d_offset(texel.x,texel.y,p.dest_pitch_aligned,1u);
    if (!p.dest_extent_bytes || off+2u<=p.dest_extent_bytes) {
      float4 value=xe_resolve_color_finish(
          xe_unpack_color32(xe_pack_color32_working(color,0u),p.color_format),p);
      xe_resolve_store_565_fwd(forward,f,guest,p.dest_base+off,texel,value,p);
    }
  }
}
)MSL";
int main(){
 @autoreleasepool {
  id<MTLDevice> dev=MTLCreateSystemDefaultDevice();
  if(!dev||![dev supportsFamily:MTLGPUFamilyApple1]) return 77;
  auto queue=[dev newCommandQueue];NSError* err=nil;
  NSString* code=[@"#define XE_EDRAM_TILE_WIDTH_SAMPLES 240u\n#define XE_EDRAM_TILE_HEIGHT_SAMPLES 48u\n"
    stringByAppendingString:[NSString stringWithUTF8String:rex::graphics::metal::kEdramMsl]];
  code=[code stringByAppendingString:[NSString stringWithUTF8String:rex::graphics::metal::kInPassResolveMsl]];
  code=[code stringByAppendingString:[NSString stringWithUTF8String:kTile]];
  auto lib=[dev newLibraryWithSource:code options:nil error:&err];
  if(!lib){fprintf(stderr,"%s\n",err.localizedDescription.UTF8String);return 1;}
  auto cp=[&](NSString* name){return [dev newComputePipelineStateWithFunction:[lib newFunctionWithName:name] error:&err];};
  auto strip=cp(@"resolve_rgba8_strip"),pack=cp(@"resolve_direct_color_packed_fwd_565_1x");
  if(!strip||!pack)return 1;
  constexpr uint32_t w=512,h=512,sw=1536,sh=1536,srcw=1680,srch=1536,extent=w*h*2;
  auto tex=[&](MTLPixelFormat fmt,NSUInteger width,NSUInteger height,bool array,MTLTextureUsage usage){
    auto d=[MTLTextureDescriptor texture2DDescriptorWithPixelFormat:fmt width:width height:height mipmapped:NO];
    d.storageMode=MTLStorageModePrivate;d.usage=usage;
    if(array){d.textureType=MTLTextureType2DArray;d.arrayLength=1;}
    return [dev newTextureWithDescriptor:d];
  };
  auto src=tex(MTLPixelFormatRGBA8Unorm,srcw,srch,false,MTLTextureUsageRenderTarget|MTLTextureUsageShaderRead);
  auto depth=tex(MTLPixelFormatDepth32Float_Stencil8,srcw,srch,false,MTLTextureUsageRenderTarget);
  auto snap=tex(MTLPixelFormatRGBA8Unorm,sw,sh,true,MTLTextureUsageShaderRead|MTLTextureUsageShaderWrite);
  auto fwd=tex(MTLPixelFormatB5G6R5Unorm,w,h,false,MTLTextureUsageShaderRead|MTLTextureUsageShaderWrite);
  auto guest=[dev newBufferWithLength:extent options:MTLResourceStorageModeShared];
  if(!src||!depth||!snap||!fwd||!guest)return 77;
  uint32_t p[28]={};float bias=1.0f;memcpy(p+13,&bias,4);
  p[11]=1;p[14]=w;p[15]=h;p[16]=4;p[17]=1;p[18]=1;
  p[20]=1;p[22]=w;p[25]=extent;
  const uint32_t zero[4]={},rt_fmt=0,f[5]={4,1,w,h,0};
  // Timing uses the same 1680x1536 small-map targets, DC0 and DSC0 planes,
  // same draw work for every arm. All command buffers include several
  // repeats to amortize fixed queue/timestamp overhead.
  for(uint32_t mode:{1u,2u}){
   auto rp=[&](NSString* name,bool blend,bool mask_none){
     auto d=[MTLRenderPipelineDescriptor new];
     d.vertexFunction=[lib newFunctionWithName:@"proto_vs"];
     d.fragmentFunction=[lib newFunctionWithName:name];
     d.colorAttachments[0].pixelFormat=MTLPixelFormatRGBA8Unorm;
     d.depthAttachmentPixelFormat=MTLPixelFormatDepth32Float_Stencil8;
     if(mode==2)d.stencilAttachmentPixelFormat=MTLPixelFormatDepth32Float_Stencil8;
     if(mask_none)d.colorAttachments[0].writeMask=MTLColorWriteMaskNone;
     if(blend){d.colorAttachments[0].blendingEnabled=YES;
       d.colorAttachments[0].sourceRGBBlendFactor=MTLBlendFactorSourceAlpha;
       d.colorAttachments[0].destinationRGBBlendFactor=MTLBlendFactorOneMinusSourceAlpha;}
     return [dev newRenderPipelineStateWithDescriptor:d error:&err];
   };
   auto pattern=rp(@"proto_pattern",false,false),blend=rp(@"proto_pattern",true,false);
   auto fetch=rp(@"proto_resolve",false,false),fetch_mask=rp(@"proto_resolve",false,true);
   MTLTileRenderPipelineDescriptor* td=[MTLTileRenderPipelineDescriptor new];
   td.tileFunction=[lib newFunctionWithName:@"proto_tile_resolve"];
   td.colorAttachments[0].pixelFormat=MTLPixelFormatRGBA8Unorm;
   td.rasterSampleCount=1;td.threadgroupSizeMatchesTileSize=YES;
   id<MTLRenderPipelineState> tile=[dev newRenderPipelineStateWithTileDescriptor:td options:0 reflection:nil error:&err];
   if(!tile){fprintf(stderr,"tile PSO: %s\n",err.localizedDescription.UTF8String);return 1;}
   auto dd=[MTLDepthStencilDescriptor new];dd.depthCompareFunction=MTLCompareFunctionAlways;dd.depthWriteEnabled=YES;
   auto write_depth=[dev newDepthStencilStateWithDescriptor:dd];
   dd=[MTLDepthStencilDescriptor new];dd.depthCompareFunction=MTLCompareFunctionAlways;
   auto no_depth=[dev newDepthStencilStateWithDescriptor:dd];
   if(!pattern||!blend||!fetch||!fetch_mask||!write_depth||!no_depth)return 1;
   constexpr int reps=12;
   auto run=[&](int arm)->double {
    @autoreleasepool {
     auto cb=[queue commandBuffer];
     auto begin=[&](MTLLoadAction load){
       auto d=[MTLRenderPassDescriptor renderPassDescriptor];
       d.colorAttachments[0].texture=src;d.colorAttachments[0].loadAction=load;
       d.colorAttachments[0].clearColor=MTLClearColorMake(.1,.2,.3,.4);
       d.colorAttachments[0].storeAction=MTLStoreActionStore;
       d.depthAttachment.texture=depth;d.depthAttachment.loadAction=load;
       d.depthAttachment.clearDepth=0.9;d.depthAttachment.storeAction=MTLStoreActionStore;
       if(mode==2){d.stencilAttachment.texture=depth;d.stencilAttachment.loadAction=load;d.stencilAttachment.storeAction=MTLStoreActionStore;}
       if(arm==2){d.tileWidth=16;d.tileHeight=16;}
       return [cb renderCommandEncoderWithDescriptor:d];
     };
     auto draw=[&](id<MTLRenderCommandEncoder> e,uint32_t seed,bool alpha,MTLScissorRect rect){
       [e setRenderPipelineState:alpha?blend:pattern];[e setDepthStencilState:write_depth];
       [e setViewport:MTLViewport{0,0,srcw,srch,.25,1}];[e setScissorRect:rect];
       [e setFragmentBytes:&seed length:4 atIndex:0];
       [e drawPrimitives:MTLPrimitiveTypeTriangle vertexStart:0 vertexCount:3];
     };
     for(int i=0;i<reps;++i){
       auto a=begin(MTLLoadActionClear);
       draw(a,0x12345u+i,false,MTLScissorRect{0,0,srcw,srch});
       draw(a,0x84399u+i,true,MTLScissorRect{1,2,1400,1255});
       if(arm==0){
         [a endEncoding];
         auto b=[cb computeCommandEncoder];[b setComputePipelineState:strip];
         [b setTexture:snap atIndex:0];[b setTexture:src atIndex:1];[b setBytes:zero length:sizeof(zero) atIndex:0];
         [b dispatchThreads:MTLSizeMake(sw,sh,1) threadsPerThreadgroup:MTLSizeMake(16,8,1)];[b endEncoding];
         b=[cb computeCommandEncoder];[b setComputePipelineState:pack];
         [b setTexture:src atIndex:0];[b setBuffer:guest offset:0 atIndex:1];
         [b setBytes:p length:sizeof(p) atIndex:2];[b setBytes:&rt_fmt length:4 atIndex:3];[b setBytes:f length:sizeof(f) atIndex:5];
         [b setTexture:fwd atIndex:2];
         [b dispatchThreads:MTLSizeMake(w,h,1) threadsPerThreadgroup:MTLSizeMake(16,8,1)];[b endEncoding];
         a=begin(MTLLoadActionLoad);
       } else if(arm==2) {
         [a setRenderPipelineState:tile];
         [a setTileBuffer:guest offset:0 atIndex:0];[a setTileBytes:p length:sizeof(p) atIndex:1];
         [a setTileBytes:f length:sizeof(f) atIndex:2];
         [a setTileTexture:snap atIndex:0];[a setTileTexture:fwd atIndex:1];
         [a dispatchThreadsPerTile:MTLSizeMake(a.tileWidth,a.tileHeight,1)];
       } else {
         [a setRenderPipelineState:fetch];[a setDepthStencilState:no_depth];
         [a setViewport:MTLViewport{0,0,sw,sh,0,1}];[a setScissorRect:MTLScissorRect{0,0,sw,sh}];
         [a setFragmentBuffer:guest offset:0 atIndex:0];[a setFragmentBytes:p length:sizeof(p) atIndex:1];
         [a setFragmentBytes:f length:sizeof(f) atIndex:2];[a setFragmentTexture:snap atIndex:0];[a setFragmentTexture:fwd atIndex:1];
         [a drawPrimitives:MTLPrimitiveTypeTriangle vertexStart:0 vertexCount:3];
       }
       draw(a,0x99AAu+i,true,MTLScissorRect{128,256,720,789});[a endEncoding];
     }
     [cb commit];[cb waitUntilCompleted];
     if(cb.status!=MTLCommandBufferStatusCompleted){fprintf(stderr,"GPU fault: %s\n",cb.error.localizedDescription.UTF8String);return -1;}
     return (cb.GPUEndTime-cb.GPUStartTime)*1000.0/reps;
    }
   };
   std::array<std::vector<double>,3> times;
   for(int i=0;i<8;++i)for(int j=0;j<3;++j){
      int arm=(i+j)%3;double dt=run(arm);
      if(dt<0)return 1;
      if(i)times[arm].push_back(dt);
   }
   for(int arm=0;arm<3;++arm){
     auto &v=times[arm];std::sort(v.begin(),v.end());
     printf("mode=%u arm=%s GPU ms/sequence min=%.4f median=%.4f max=%.4f\n",mode,
       arm==0?"compute":arm==1?"fragment":"tile",v.front(),v[v.size()/2],v.back());
   }
  }
 }
}
