// Isolated exact packed RGB565 parity and snapshot-elision timing.
// Both arms use production direct packed scatter/forward; only the 3x RGBA8
// snapshot dispatch is omitted. No claim about guest consumers of omitted
// snapshots: eligibility and retirement are proven separately by the backend.
// clang++ -std=c++17 -fobjc-arc -framework Foundation -framework Metal \
// -Iout/sdk-source/rexglue-sdk/include tests/macos/skip_565_snapshot_gpu.mm \
// -o /tmp/skip-565-snapshot-gpu
#import <Foundation/Foundation.h>
#import <Metal/Metal.h>
#include <rex/graphics/metal/metal_edram_msl.h>
#include <rex/graphics/metal/metal_in_pass_resolve_msl.h>
#include <algorithm>
#include <vector>
#include <array>
#include <cstdio>
#include <cstring>
int main(){
 @autoreleasepool {
  id<MTLDevice> dev=MTLCreateSystemDefaultDevice();
  if(!dev||![dev supportsFamily:MTLGPUFamilyApple1]) return 77;
  auto queue=[dev newCommandQueue];NSError* err=nil;
  NSString* code=[@"#define XE_EDRAM_TILE_WIDTH_SAMPLES 240u\n#define XE_EDRAM_TILE_HEIGHT_SAMPLES 48u\n"
    stringByAppendingString:[NSString stringWithUTF8String:rex::graphics::metal::kEdramMsl]];
  code=[code stringByAppendingString:[NSString stringWithUTF8String:rex::graphics::metal::kInPassResolveMsl]];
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
   auto dd=[MTLDepthStencilDescriptor new];dd.depthCompareFunction=MTLCompareFunctionAlways;dd.depthWriteEnabled=YES;
   auto write_depth=[dev newDepthStencilStateWithDescriptor:dd];
   if(!pattern||!blend||!write_depth)return 1;
   constexpr int reps=20;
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
       [a endEncoding];
       if(arm!=1){
         auto b=[cb computeCommandEncoder];[b setComputePipelineState:strip];
         [b setTexture:snap atIndex:0];[b setTexture:src atIndex:1];[b setBytes:zero length:sizeof(zero) atIndex:0];
         [b dispatchThreads:MTLSizeMake(sw,sh,1) threadsPerThreadgroup:MTLSizeMake(16,8,1)];[b endEncoding];
       }
       auto b=[cb computeCommandEncoder];[b setComputePipelineState:pack];
       [b setTexture:src atIndex:0];[b setBuffer:guest offset:0 atIndex:1];
       [b setBytes:p length:sizeof(p) atIndex:2];[b setBytes:&rt_fmt length:4 atIndex:3];[b setBytes:f length:sizeof(f) atIndex:5];
       [b setTexture:fwd atIndex:2];
       [b dispatchThreads:MTLSizeMake(w,h,1) threadsPerThreadgroup:MTLSizeMake(16,8,1)];[b endEncoding];
       a=begin(MTLLoadActionLoad);
       draw(a,0x99AAu+i,true,MTLScissorRect{128,256,720,789});[a endEncoding];
     }
     [cb commit];[cb waitUntilCompleted];
     if(cb.status!=MTLCommandBufferStatusCompleted){fprintf(stderr,"GPU fault: %s\n",cb.error.localizedDescription.UTF8String);return -1;}
     return (cb.GPUEndTime-cb.GPUStartTime)*1000.0/reps;
    }
   };
   std::array<std::vector<double>,2> times;
   for(int i=0;i<12;++i)for(int j=0;j<2;++j){
      int arm=(i+j)%2;double dt=run(arm);
      if(dt<0)return 1;
      if(i)times[arm].push_back(dt);
   }
   for(int arm=0;arm<2;++arm){
     auto &v=times[arm];std::sort(v.begin(),v.end());
     printf("mode=%u arm=%s GPU ms/sequence min=%.4f median=%.4f max=%.4f\n",mode,
       arm==0?"snapshot+pack":"pack-only",v.front(),v[v.size()/2],v.back());
   }
   if(mode==1) {
     // A single rendered source is reused by both paths. Compare the full
     // B5G6R5 native texture and entire guest buffer including sentinels.
     constexpr uint32_t base=4096, bytes=base+extent+4096;
     for(uint32_t endian:{0u,1u})for(uint32_t fetch_endian:{0u,1u}) @autoreleasepool {
       id<MTLBuffer> packed[2],readback[2];id<MTLTexture> forward[2];
       for(int i=0;i<2;++i){
         packed[i]=[dev newBufferWithLength:bytes options:MTLResourceStorageModeShared];
         readback[i]=[dev newBufferWithLength:extent options:MTLResourceStorageModeShared];
         forward[i]=tex(MTLPixelFormatB5G6R5Unorm,w,h,false,MTLTextureUsageShaderRead|MTLTextureUsageShaderWrite);
         if(!packed[i]||!readback[i]||!forward[i])return 1;
         memset(packed[i].contents,0xA5,bytes);memset(readback[i].contents,0xA5,extent);
       }
       uint32_t params[28];memcpy(params,p,sizeof(params));
       params[21]=base;params[18]=endian;
       uint32_t fwd_params[5]={4,fetch_endian,w,h,0};
       auto cb=[queue commandBuffer];
       for(int i=0;i<2;++i){
         if(i==0){
           auto e=[cb computeCommandEncoder];[e setComputePipelineState:strip];
           [e setTexture:snap atIndex:0];[e setTexture:src atIndex:1];
           [e setBytes:zero length:sizeof(zero) atIndex:0];
           [e dispatchThreads:MTLSizeMake(sw,sh,1) threadsPerThreadgroup:MTLSizeMake(16,8,1)];[e endEncoding];
         }
         auto e=[cb computeCommandEncoder];[e setComputePipelineState:pack];
         [e setTexture:src atIndex:0];[e setBuffer:packed[i] offset:0 atIndex:1];
         [e setBytes:params length:sizeof(params) atIndex:2];[e setBytes:&rt_fmt length:4 atIndex:3];
         [e setBytes:fwd_params length:sizeof(fwd_params) atIndex:5];[e setTexture:forward[i] atIndex:2];
         [e dispatchThreads:MTLSizeMake(w,h,1) threadsPerThreadgroup:MTLSizeMake(16,8,1)];[e endEncoding];
       }
       auto blit=[cb blitCommandEncoder];
       for(int i=0;i<2;++i)
         [blit copyFromTexture:forward[i] sourceSlice:0 sourceLevel:0 sourceOrigin:MTLOriginMake(0,0,0)
           sourceSize:MTLSizeMake(w,h,1) toBuffer:readback[i] destinationOffset:0
           destinationBytesPerRow:w*2 destinationBytesPerImage:extent];
       [blit endEncoding];[cb commit];[cb waitUntilCompleted];
       if(cb.status!=MTLCommandBufferStatusCompleted){fprintf(stderr,"parity GPU failure: %s\n",cb.error.localizedDescription.UTF8String);return 1;}
       const auto* a=static_cast<const uint8_t*>(packed[0].contents);
       const auto* b=static_cast<const uint8_t*>(packed[1].contents);
       const auto* x=static_cast<const uint8_t*>(readback[0].contents);
       const auto* y=static_cast<const uint8_t*>(readback[1].contents);
       size_t bad=0,bad_fwd=0,changed=0,guard=0;
       for(size_t i=0;i<bytes;++i){
         bad+=a[i]!=b[i];
         if(i<base||i>=base+extent)guard+=(a[i]!=0xA5)||(b[i]!=0xA5);
         else changed+=b[i]!=0xA5;
       }
       for(size_t i=0;i<extent;++i)bad_fwd+=x[i]!=y[i];
       printf("parity resolve endian=%u fetch endian=%u guest mismatch=%zu forward mismatch=%zu guard=%zu changed=%zu\n",
          endian,fetch_endian,bad,bad_fwd,guard,changed);
       if(bad||bad_fwd||guard||!changed)return 1;
     }
   }
  }
 }
}
