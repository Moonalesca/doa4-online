// Production 2x uniform D24S8 vertex-only materialization, both samples and
// untouched tile rows. Compile on macOS with ARC, Foundation and Metal.
#import <Foundation/Foundation.h>
#import <Metal/Metal.h>
#include <rex/graphics/metal/metal_edram_msl.h>
#include <cstdint>
#include <initializer_list>
#include <cstdio>

int main() {
  @autoreleasepool {
    id<MTLDevice> dev=MTLCreateSystemDefaultDevice();
    if (!dev) return 77;
    id<MTLCommandQueue> queue=[dev newCommandQueue];
    NSError* err=nil;
    NSString* source=[@"#define XE_EDRAM_TILE_WIDTH_SAMPLES 240u\n#define XE_EDRAM_TILE_HEIGHT_SAMPLES 48u\n"
        stringByAppendingString:[NSString stringWithUTF8String:rex::graphics::metal::kEdramMsl]];
    source=[source stringByAppendingString:
        @"\nkernel void inspect_2x(depth2d_ms<float,access::read> d [[texture(0)]],"
         "texture2d_ms<uint,access::read> st [[texture(1)]],device uint2* out [[buffer(0)]],"
         "uint3 p [[thread_position_in_grid]]) {"
         "out[(p.y*d.get_width()+p.x)*2+p.z]=uint2(as_type<uint>(d.read(p.xy,p.z)),st.read(p.xy,p.z).r);}\n"];
    id<MTLLibrary> lib=[dev newLibraryWithSource:source options:nil error:&err];
    if(!lib){fprintf(stderr,"%s\n",err.localizedDescription.UTF8String);return 1;}
    auto* td=[MTLTextureDescriptor new];td.textureType=MTLTextureType2DMultisample;
    td.width=240;td.height=72;td.sampleCount=2;td.mipmapLevelCount=1;
    td.pixelFormat=MTLPixelFormatDepth32Float_Stencil8;td.storageMode=MTLStorageModePrivate;
    td.usage=MTLTextureUsageRenderTarget|MTLTextureUsageShaderRead|MTLTextureUsagePixelFormatView;
    id<MTLTexture> tex=[dev newTextureWithDescriptor:td];
    id<MTLTexture> stencil=[tex newTextureViewWithPixelFormat:MTLPixelFormatX32_Stencil8];
    if(!tex||!stencil)return 1;
    auto* pd=[MTLRenderPipelineDescriptor new];
    pd.vertexFunction=[lib newFunctionWithName:@"xe_uniform_depth_2x_vs"];
    pd.depthAttachmentPixelFormat=tex.pixelFormat;pd.stencilAttachmentPixelFormat=tex.pixelFormat;
    pd.rasterSampleCount=2;
    id<MTLRenderPipelineState> native=[dev newRenderPipelineStateWithDescriptor:pd error:&err];
    id<MTLComputePipelineState> inspect=[dev newComputePipelineStateWithFunction:[lib newFunctionWithName:@"inspect_2x"] error:&err];
    if(!native||!inspect){fprintf(stderr,"%s\n",err.localizedDescription.UTF8String);return 1;}
    auto* ds=[MTLDepthStencilDescriptor new];ds.depthCompareFunction=MTLCompareFunctionAlways;ds.depthWriteEnabled=YES;
    auto* ss=[MTLStencilDescriptor new];ss.stencilCompareFunction=MTLCompareFunctionAlways;
    ss.depthStencilPassOperation=MTLStencilOperationReplace;ss.writeMask=255;ds.frontFaceStencil=ss;ds.backFaceStencil=ss;
    id<MTLDepthStencilState> state=[dev newDepthStencilStateWithDescriptor:ds];
    if(!state)return 1;
    for(uint32_t endpoint:{0u,1u}) for(uint32_t s:{0u,91u,255u}) {
      auto* pass=[MTLRenderPassDescriptor renderPassDescriptor];
      pass.depthAttachment.texture=tex;pass.depthAttachment.loadAction=MTLLoadActionClear;
      pass.depthAttachment.clearDepth=0.25;pass.depthAttachment.storeAction=MTLStoreActionStore;
      pass.stencilAttachment.texture=tex;pass.stencilAttachment.loadAction=MTLLoadActionClear;
      pass.stencilAttachment.clearStencil=7;pass.stencilAttachment.storeAction=MTLStoreActionStore;
      MTLSamplePosition positions[2]={{0.75f,0.25f},{0.25f,0.75f}};
      if(dev.areProgrammableSamplePositionsSupported)[pass setSamplePositions:positions count:2];
      id<MTLCommandBuffer> cb=[queue commandBuffer];
      [[cb renderCommandEncoderWithDescriptor:pass] endEncoding];
      pass.depthAttachment.loadAction=MTLLoadActionLoad;pass.stencilAttachment.loadAction=MTLLoadActionLoad;
      id<MTLRenderCommandEncoder> re=[cb renderCommandEncoderWithDescriptor:pass];
      [re setRenderPipelineState:native];[re setDepthStencilState:state];[re setStencilReferenceValue:s];
      float d=float(endpoint);[re setVertexBytes:&d length:sizeof(d) atIndex:0];
      [re setScissorRect:MTLScissorRect{0,24,240,24}];
      [re drawPrimitives:MTLPrimitiveTypeTriangle vertexStart:0 vertexCount:3];[re endEncoding];
      id<MTLBuffer> result=[dev newBufferWithLength:240*72*2*8 options:MTLResourceStorageModeShared];
      id<MTLComputeCommandEncoder> ce=[cb computeCommandEncoder];
      [ce setComputePipelineState:inspect];[ce setTexture:tex atIndex:0];[ce setTexture:stencil atIndex:1];[ce setBuffer:result offset:0 atIndex:0];
      [ce dispatchThreads:MTLSizeMake(240,72,2) threadsPerThreadgroup:MTLSizeMake(8,8,1)];[ce endEncoding];
      [cb commit];[cb waitUntilCompleted];
      if(cb.status!=MTLCommandBufferStatusCompleted){fprintf(stderr,"%s\n",cb.error.localizedDescription.UTF8String);return 1;}
      auto* words=static_cast<const uint32_t*>(result.contents);
      size_t bad=0;
      for(unsigned y=0;y<72;++y)for(unsigned x=0;x<240;++x)for(unsigned sample=0;sample<2;++sample){
        const bool inside=y>=24&&y<48;size_t i=((y*240+x)*2+sample)*2;
        bad+=words[i]!=(inside?(endpoint?0x3f800000u:0u):0x3e800000u);
        bad+=words[i+1]!=(inside?s:7u);
      }
      printf("2x depth=%u stencil=%u: %zu mismatched depth/stencil words; 11520 modified samples, 23040 untouched\n",endpoint,s,bad);
      if(bad)return 1;
    }
    return 0;
  }
}
