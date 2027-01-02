#import <Metal/Metal.h>
#import <Foundation/Foundation.h>
#include <rex/xenos/register.h>
namespace reg=rex::xenos::reg;
#include "rex/graphics/metal/metal_direct_gamma_lut8.h"
#include "rex/graphics/metal/metal_present_swizzle_shader.h"
#include <vector>
#include <cstdio>
#include <cstdlib>
#include <cmath>
using namespace rex::graphics::metal;
using rex::xenos::reg::DC_LUT_30_COLOR;
static NSString* const original=@R"MSL(
fragment float4 doa4_direct_gamma(XeSwzVOut in [[stage_in]],
                                  texture2d_array<float> src [[texture(0)]],
                                  const device uint* ramp [[buffer(0)]]) {
  float4 c = xe_swz_apply(src.read(uint2(in.pos.xy), 0, 0), 0xA0Au);
  uint3 idx = uint3(c.rgb * 255.0f + 0.5f);
  return float4(float((ramp[idx.r] >> 20) & 1023u) / 1023.0f,
                float((ramp[idx.g] >> 10) & 1023u) / 1023.0f,
                float(ramp[idx.b] & 1023u) / 1023.0f, 1.0f);
}
)MSL";
static constexpr unsigned W=256,H=1024;
static void MakeRamp(DC_LUT_30_COLOR* ramp,unsigned y) {
 for(unsigned i=0;i<256;++i){
   unsigned r=(i*4u+y)&1023u,g=(i*7u+y*3u)&1023u,b=(i*13u+y*5u)&1023u;
   ramp[i].value=(r<<20)|(g<<10)|b;
 }
}
static unsigned Quantize(float v) { return unsigned(std::round(v*255.0f)); }
static bool CPUProof() {
 for(unsigned i=0;i<256;++i) {
   _Float16 src=_Float16(float(i)/255.0f);
   _Float16 non_fma=_Float16(_Float16(src*_Float16(255.0f))+_Float16(0.5f));
   _Float16 fused=_Float16(std::fma(float(src),255.0f,0.5f));
   if(unsigned(non_fma)!=i||unsigned(fused)!=i)return false;
 }
 for(unsigned y=0;y<1024;++y){DC_LUT_30_COLOR ramp[256];MakeRamp(ramp,y);auto lut=BuildDirectGammaLut8(ramp);
  for(unsigned i=0;i<256;++i)for(unsigned c=0;c<3;++c){
   unsigned v=GammaRampLookup10(ramp,i,c);
   if(Quantize(float(lut[c*256+i]))!=Quantize(float(v)/1023.0f))return false;
  }
 }
 puts("CPU: all 256 source codes (FMA and two-round), every 10-bit value at every input index/channel passed");return true;
}
int main(int argc,char** argv){ @autoreleasepool {
 if(!CPUProof())return 1;
 if(argc>1)return 0;
 id<MTLDevice> dev=MTLCreateSystemDefaultDevice();if(!dev)return 2;
 id<MTLCommandQueue> queue=[dev newCommandQueue];NSError* error=nil;
 auto pipeline=[&](NSString *shader,NSString* fs){
   id<MTLLibrary> lib=[dev newLibraryWithSource:[kMetalPresentSwizzleShader stringByAppendingString:shader] options:nil error:&error];
   if(!lib){fprintf(stderr,"%s\n",error.localizedDescription.UTF8String);return (id<MTLRenderPipelineState>)nil;}
   MTLRenderPipelineDescriptor* desc=[MTLRenderPipelineDescriptor new];desc.vertexFunction=[lib newFunctionWithName:@"xe_swz_vs"];desc.fragmentFunction=[lib newFunctionWithName:fs];desc.colorAttachments[0].pixelFormat=MTLPixelFormatRGBA8Unorm;
   auto p=[dev newRenderPipelineStateWithDescriptor:desc error:&error];if(!p)fprintf(stderr,"%s\n",error.localizedDescription.UTF8String);return p;
 };
 auto old=pipeline(original,@"doa4_direct_gamma"),next=pipeline(kDirectGammaLut8Shader,@"doa4_direct_gamma_lut8");if(!old||!next)return 3;
 auto tex=[&](bool source){
  MTLTextureDescriptor* desc=[MTLTextureDescriptor texture2DDescriptorWithPixelFormat:MTLPixelFormatRGBA8Unorm width:W height:H mipmapped:NO];
  desc.textureType=source?MTLTextureType2DArray:MTLTextureType2D;desc.arrayLength=1;desc.storageMode=MTLStorageModeShared;desc.usage=source?MTLTextureUsageShaderRead:MTLTextureUsageRenderTarget;return [dev newTextureWithDescriptor:desc];
 };auto src=tex(true),baseline=tex(false),proposed=tex(false);if(!src||!baseline||!proposed)return 4;
 std::vector<uint8_t> data(W*H*4),a(data.size()),b(data.size());
 for(unsigned y=0;y<H;++y)for(unsigned x=0;x<W;++x){size_t i=(y*W+x)*4;data[i]=(x*13u+7u)&255u;data[i+1]=(x*9u+1u)&255u;data[i+2]=x;data[i+3]=(x+y)&255u;}
 [src replaceRegion:MTLRegionMake2D(0,0,W,H) mipmapLevel:0 slice:0 withBytes:data.data() bytesPerRow:W*4 bytesPerImage:data.size()];
 auto encode=[&](id<MTLTexture> dest,id<MTLRenderPipelineState> p,bool use_new){
   id<MTLCommandBuffer> cb=[queue commandBuffer];auto* pass=[MTLRenderPassDescriptor renderPassDescriptor];pass.colorAttachments[0].texture=dest;pass.colorAttachments[0].loadAction=MTLLoadActionDontCare;pass.colorAttachments[0].storeAction=MTLStoreActionStore;
   auto enc=[cb renderCommandEncoderWithDescriptor:pass];[enc setRenderPipelineState:p];[enc setFragmentTexture:src atIndex:0];
   for(unsigned y=0;y<H;++y){DC_LUT_30_COLOR ramp[256];MakeRamp(ramp,y);[enc setScissorRect:MTLScissorRect{0,y,W,1}];
    if(use_new){auto lut=BuildDirectGammaLut8(ramp);[enc setFragmentBytes:lut.data() length:sizeof(lut) atIndex:0];}
    else [enc setFragmentBytes:ramp length:sizeof(ramp) atIndex:0];
    [enc drawPrimitives:MTLPrimitiveTypeTriangle vertexStart:0 vertexCount:3];
   }
   [enc endEncoding];[cb commit];[cb waitUntilCompleted];if(cb.status!=MTLCommandBufferStatusCompleted){fprintf(stderr,"%s\n",cb.error.localizedDescription.UTF8String);return false;}return true;
 };
 if(!encode(baseline,old,false)||!encode(proposed,next,true))return 5;
 [baseline getBytes:a.data() bytesPerRow:W*4 fromRegion:MTLRegionMake2D(0,0,W,H) mipmapLevel:0];
 [proposed getBytes:b.data() bytesPerRow:W*4 fromRegion:MTLRegionMake2D(0,0,W,H) mipmapLevel:0];
 unsigned diff=0,oracle=0;
 for(unsigned y=0;y<H;++y){DC_LUT_30_COLOR ramp[256];MakeRamp(ramp,y);
  for(unsigned x=0;x<W;++x){size_t i=(y*W+x)*4;auto expected=ApplyGammaRampOracle(ramp,data[i+2],data[i+1],data[i]);
   bool mismatch=false;for(unsigned c=0;c<4;++c)mismatch|=(a[i+c]!=b[i+c]);diff+=mismatch;
   oracle+=(b[i]!=expected.r||b[i+1]!=expected.g||b[i+2]!=expected.b||b[i+3]!=255);
  }
 }
 printf("GPU original direct shader vs LUT8: %u differing pixels; %u oracle mismatches, %u RGBA8 pixels, complete 256x1024 combinations per channel\n",diff,oracle,W*H);return (diff||oracle)?6:0;
}}
