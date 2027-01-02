// Exact 4K clear/load fusion with destination blending and partial coverage.
// clang++ -std=c++17 -O2 -fobjc-arc -framework Foundation -framework Metal \
//   tests/macos/native_scene_clear_fusion_gpu.mm -o /tmp/native-scene-clear-fusion-gpu
#import <Foundation/Foundation.h>
#import <Metal/Metal.h>
#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>

static constexpr NSUInteger W=3840,H=2160,ROW=W*4,BYTES=ROW*H;
static void die(NSString* why) {
  fprintf(stderr,"FAIL %s\n",why.UTF8String); exit(1);
}
static id<MTLTexture> color(id<MTLDevice> dev) {
  MTLTextureDescriptor* d=[MTLTextureDescriptor
    texture2DDescriptorWithPixelFormat:MTLPixelFormatRGBA8Unorm width:W
    height:H mipmapped:NO];
  d.storageMode=MTLStorageModePrivate;
  d.usage=MTLTextureUsageRenderTarget|MTLTextureUsageShaderRead;
  id<MTLTexture> t=[dev newTextureWithDescriptor:d];
  if(!t) die(@"color texture"); return t;
}
static id<MTLTexture> depth(id<MTLDevice> dev) {
  MTLTextureDescriptor* d=[MTLTextureDescriptor
    texture2DDescriptorWithPixelFormat:MTLPixelFormatDepth32Float_Stencil8 width:W
    height:H mipmapped:NO];
  d.storageMode=MTLStorageModePrivate;
  d.usage=MTLTextureUsageRenderTarget;
  id<MTLTexture> t=[dev newTextureWithDescriptor:d];
  if(!t) die(@"depth texture"); return t;
}
static MTLRenderPassDescriptor* pass(id<MTLTexture> c,id<MTLTexture> ds,
                                    bool with_stencil,bool clear,
                                    uint32_t word) {
  auto* d=[MTLRenderPassDescriptor renderPassDescriptor];
  d.colorAttachments[0].texture=c;
  d.colorAttachments[0].loadAction=clear?MTLLoadActionClear:MTLLoadActionLoad;
  d.colorAttachments[0].storeAction=MTLStoreActionStore;
  d.colorAttachments[0].clearColor=MTLClearColorMake(
      (word&255u)/255.0,((word>>8)&255u)/255.0,
      ((word>>16)&255u)/255.0,(word>>24)/255.0);
  if(ds) {
    d.depthAttachment.texture=ds;
    d.depthAttachment.loadAction=MTLLoadActionClear;
    d.depthAttachment.storeAction=MTLStoreActionStore;
    d.depthAttachment.clearDepth=0.625;
    if(with_stencil) {
      d.stencilAttachment.texture=ds;
      d.stencilAttachment.loadAction=MTLLoadActionClear;
      d.stencilAttachment.storeAction=MTLStoreActionStore;
      d.stencilAttachment.clearStencil=0x5A;
    }
  }
  return d;
}
static void route(id<MTLCommandBuffer> cb, id<MTLTexture> c,id<MTLTexture> ds,
                  bool with_stencil,bool fused,uint32_t word,
                  id<MTLRenderPipelineState> pipe,
                  id<MTLDepthStencilState> z) {
  if(!fused) {
    auto e=[cb renderCommandEncoderWithDescriptor:pass(c,nil,false,true,word)];
    if(!e) die(@"empty clear-only encoder");
    [e endEncoding];
  }
  auto e=[cb renderCommandEncoderWithDescriptor:pass(c,ds,with_stencil,fused,word)];
  if(!e) die(@"body encoder");
  [e setRenderPipelineState:pipe]; if(z) [e setDepthStencilState:z];
  if(with_stencil) [e setStencilReferenceValue:0x5A];
  // Partial-coverage destination-dependent blending plus depth test. Untouched
  // areas retain exact clear bytes; overlapping draws test stored destination.
  [e setViewport:MTLViewport{0,0,double(W),double(H),0,1}];
  [e setScissorRect:MTLScissorRect{17,29,W-78,H-100}];
  [e drawPrimitives:MTLPrimitiveTypeTriangle vertexStart:0 vertexCount:3];
  [e setScissorRect:MTLScissorRect{W/2,0,W/2,H/2}];
  [e drawPrimitives:MTLPrimitiveTypeTriangle vertexStart:0 vertexCount:3];
  [e endEncoding];
}
static void readback(id<MTLCommandBuffer> cb,id<MTLTexture> tex,id<MTLBuffer> buffer) {
  auto b=[cb blitCommandEncoder];
  [b copyFromTexture:tex sourceSlice:0 sourceLevel:0 sourceOrigin:MTLOriginMake(0,0,0)
    sourceSize:MTLSizeMake(W,H,1) toBuffer:buffer destinationOffset:0
    destinationBytesPerRow:ROW destinationBytesPerImage:BYTES];
  [b endEncoding];
}
static void finish(id<MTLCommandBuffer> cb) {
  [cb commit]; [cb waitUntilCompleted];
  if(cb.status != MTLCommandBufferStatusCompleted) die(cb.error.localizedDescription?:@"GPU failure");
}
int main(int argc,char** argv) { @autoreleasepool {
  id<MTLDevice> dev=MTLCreateSystemDefaultDevice();
  if(!dev) die(@"no Metal device");
  auto q=[dev newCommandQueue];
  NSError* err=nil;
  auto lib=[dev newLibraryWithSource:@"#include <metal_stdlib>\nusing namespace metal;\n"
    "vertex float4 v(uint i [[vertex_id]]) {float2 p=float2((i<<1)&2,i&2)*2.0-1.0;return float4(p,0.25,1);}"
    "fragment float4 f(){return float4(0.125,0.5,0.75,0.375);}" options:nil error:&err];
  if(!lib) die(err.localizedDescription);
  auto A=color(dev),B=color(dev); auto DA=depth(dev),DB=depth(dev);
  auto BA=[dev newBufferWithLength:BYTES options:MTLResourceStorageModeShared];
  auto BB=[dev newBufferWithLength:BYTES options:MTLResourceStorageModeShared];
  if(!BA || !BB) die(@"readback alloc");
  uint64_t compared=0;
  for(unsigned mode=0;mode<3;++mode) {
    auto p=[[MTLRenderPipelineDescriptor alloc]init];
    p.vertexFunction=[lib newFunctionWithName:@"v"];
    p.fragmentFunction=[lib newFunctionWithName:@"f"];
    auto ca=p.colorAttachments[0]; ca.pixelFormat=MTLPixelFormatRGBA8Unorm;
    ca.blendingEnabled=YES;
    ca.sourceRGBBlendFactor=MTLBlendFactorSourceAlpha;
    ca.destinationRGBBlendFactor=MTLBlendFactorOneMinusSourceAlpha;
    ca.sourceAlphaBlendFactor=MTLBlendFactorOne;
    ca.destinationAlphaBlendFactor=MTLBlendFactorOneMinusSourceAlpha;
    if(mode) p.depthAttachmentPixelFormat=MTLPixelFormatDepth32Float_Stencil8;
    if(mode==2) p.stencilAttachmentPixelFormat=MTLPixelFormatDepth32Float_Stencil8;
    auto pipe=[dev newRenderPipelineStateWithDescriptor:p error:&err];
    if(!pipe) die(err.localizedDescription);
    id<MTLDepthStencilState> z=nil;
    if(mode){
      auto zd=[[MTLDepthStencilDescriptor alloc]init];
      zd.depthCompareFunction=MTLCompareFunctionLessEqual;
      zd.depthWriteEnabled=YES;
      if(mode==2){
        auto sd=[[MTLStencilDescriptor alloc]init];
        sd.stencilCompareFunction=MTLCompareFunctionEqual;
        sd.depthStencilPassOperation=MTLStencilOperationKeep;
        sd.readMask=255;sd.writeMask=0;
        zd.frontFaceStencil=sd;zd.backFaceStencil=sd;
      }
      z=[dev newDepthStencilStateWithDescriptor:zd];
    }
    for(uint32_t word:{0xFF000000u,0x00FF1273u,0x641A2C80u,0xFFFFFFFFu}){
      auto cb=[q commandBuffer];
      route(cb,A,mode?DA:nil,mode==2,false,word,pipe,z);
      route(cb,B,mode?DB:nil,mode==2,true,word,pipe,z);
      readback(cb,A,BA);readback(cb,B,BB);finish(cb);
      auto a=(uint32_t*)BA.contents,b=(uint32_t*)BB.contents;
      if(a[0]!=word||b[0]!=word) die(@"untouched clear byte mismatch");
      if(a[W*H-1]!=word||b[W*H-1]!=word) die(@"untouched tail mismatch");
      if(a[W*100+100]==word) die(@"body did not draw");
      if(std::memcmp(a,b,BYTES)) {
        uint64_t n=0;for(uint64_t i=0;i<W*H;++i) n+=a[i]!=b[i];
        fprintf(stderr,"mode=%u word=%08X mismatches=%llu\n",mode,word,(unsigned long long)n); return 1;
      }
      compared+=W*H;
      printf("mode=%u clear=%08X %lux%lu color pixels equal\n",mode,word,W,H);
    }
    if(argc>1){
      std::vector<double> timings[2];
      for(unsigned i=0;i<16;++i) for(unsigned k=0;k<2;++k){
        unsigned fused=(i&1)?1-k:k;
        auto cb=[q commandBuffer];
        route(cb,fused?B:A,mode?(fused?DB:DA):nil,mode==2,fused,0xFF000000u,pipe,z);
        finish(cb); if(i>=3)timings[fused].push_back((cb.GPUEndTime-cb.GPUStartTime)*1000);
      }
      for(auto& t:timings)std::sort(t.begin(),t.end());
      printf("timing mode=%u baseline %.3f ms fused %.3f ms\n",mode,timings[0][timings[0].size()/2],timings[1][timings[1].size()/2]);
    }
  }
  printf("PASS %llu exact color words\n",(unsigned long long)compared);
} }
