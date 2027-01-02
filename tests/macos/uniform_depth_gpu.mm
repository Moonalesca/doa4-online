// Hardware validation of the uniform depth / stencil rectangle used by the
// Metal backend. The 4-row padding must retain both of its original planes.
// clang++ -std=c++17 -fobjc-arc -framework Foundation -framework Metal ...
#import <Foundation/Foundation.h>
#import <Metal/Metal.h>
#include <cassert>
#include <cstdint>
#include <cstdio>

int main() {
  @autoreleasepool {
    id<MTLDevice> device = MTLCreateSystemDefaultDevice();
    if (!device) return 77;
    id<MTLCommandQueue> queue = [device newCommandQueue];
    auto* td = [MTLTextureDescriptor texture2DDescriptorWithPixelFormat:MTLPixelFormatDepth32Float_Stencil8
      width:16 height:16 mipmapped:NO];
    td.storageMode = MTLStorageModePrivate;
    td.usage = MTLTextureUsageRenderTarget | MTLTextureUsageShaderRead | MTLTextureUsagePixelFormatView;
    id<MTLTexture> tex = [device newTextureWithDescriptor:td];
    id<MTLTexture> stencil = [tex newTextureViewWithPixelFormat:MTLPixelFormatX32_Stencil8];
    assert(tex && stencil);
    NSError* error = nil;
    NSString* shader = @"#include <metal_stdlib>\nusing namespace metal;\n"
      "vertex float4 clear_uniform_depth(uint i [[vertex_id]], constant float& d [[buffer(0)]]) {"
      "float2 p = float2(float((i << 1) & 2), float(i & 2)) * 2.0f - 1.0f;"
      "return float4(p, d, 1.0f); }\n"
      "kernel void inspect(depth2d<float, access::read> d [[texture(0)]],"
      "texture2d<uint,access::read> s [[texture(1)]],device uint2* out [[buffer(0)]],"
      "uint2 p [[thread_position_in_grid]]) { out[p.y*16+p.x]=uint2(as_type<uint>(d.read(p)),s.read(p).r); }";
    id<MTLLibrary> lib = [device newLibraryWithSource:shader options:nil error:&error];
    if (!lib) { fprintf(stderr,"%s\n",error.localizedDescription.UTF8String); return 1; }
    auto* pd = [[MTLRenderPipelineDescriptor alloc] init];
    pd.vertexFunction = [lib newFunctionWithName:@"clear_uniform_depth"];
    pd.depthAttachmentPixelFormat = tex.pixelFormat;
    pd.stencilAttachmentPixelFormat = tex.pixelFormat;
    pd.rasterSampleCount = 1;
    id<MTLRenderPipelineState> pipeline = [device newRenderPipelineStateWithDescriptor:pd error:&error];
    if (!pipeline) { fprintf(stderr,"%s\n",error.localizedDescription.UTF8String); return 1; }
    auto* ds = [[MTLDepthStencilDescriptor alloc] init];
    ds.depthCompareFunction = MTLCompareFunctionAlways;
    ds.depthWriteEnabled = YES;
    auto* ss = [[MTLStencilDescriptor alloc] init];
    ss.stencilCompareFunction = MTLCompareFunctionAlways;
    ss.depthStencilPassOperation = MTLStencilOperationReplace;
    ss.writeMask = 0xFF;
    ds.frontFaceStencil = ss; ds.backFaceStencil = ss;
    id<MTLDepthStencilState> state = [device newDepthStencilStateWithDescriptor:ds];
    id<MTLComputePipelineState> inspect = [device newComputePipelineStateWithFunction:[lib newFunctionWithName:@"inspect"] error:&error];
    assert(state && inspect);
    auto* pass = [MTLRenderPassDescriptor renderPassDescriptor];
    pass.depthAttachment.texture = tex;
    pass.depthAttachment.loadAction = MTLLoadActionClear;
    pass.depthAttachment.clearDepth = 0.25;
    pass.depthAttachment.storeAction = MTLStoreActionStore;
    pass.stencilAttachment.texture = tex;
    pass.stencilAttachment.loadAction = MTLLoadActionClear;
    pass.stencilAttachment.clearStencil = 7;
    pass.stencilAttachment.storeAction = MTLStoreActionStore;
    id<MTLCommandBuffer> cb = [queue commandBuffer];
    [[cb renderCommandEncoderWithDescriptor:pass] endEncoding];
    pass.depthAttachment.loadAction = MTLLoadActionLoad;
    pass.stencilAttachment.loadAction = MTLLoadActionLoad;
    id<MTLRenderCommandEncoder> enc = [cb renderCommandEncoderWithDescriptor:pass];
    [enc setRenderPipelineState:pipeline];
    [enc setDepthStencilState:state];
    [enc setStencilReferenceValue:91];
    float d = 1.0f;
    [enc setVertexBytes:&d length:sizeof(d) atIndex:0];
    [enc setScissorRect:MTLScissorRect{0,0,16,12}];
    [enc drawPrimitives:MTLPrimitiveTypeTriangle vertexStart:0 vertexCount:3];
    [enc endEncoding];
    id<MTLBuffer> result = [device newBufferWithLength:16*16*8 options:MTLResourceStorageModeShared];
    id<MTLComputeCommandEncoder> compute = [cb computeCommandEncoder];
    [compute setComputePipelineState:inspect];
    [compute setTexture:tex atIndex:0];
    [compute setTexture:stencil atIndex:1];
    [compute setBuffer:result offset:0 atIndex:0];
    [compute dispatchThreads:MTLSizeMake(16,16,1) threadsPerThreadgroup:MTLSizeMake(8,8,1)];
    [compute endEncoding];
    [cb commit]; [cb waitUntilCompleted];
    if (cb.status != MTLCommandBufferStatusCompleted) {
      fprintf(stderr,"%s\n",cb.error.localizedDescription.UTF8String); return 1;
    }
    const uint32_t* words = static_cast<const uint32_t*>(result.contents);
    for (unsigned i=0; i<256; ++i) {
      bool changed = i/16 < 12;
      if (words[2*i] != (changed ? 0x3F800000u : 0x3E800000u) || words[2*i+1] != (changed ? 91u : 7u)) {
        fprintf(stderr,"pixel %u got depth %08X stencil %u\n",i,words[2*i],words[2*i+1]); return 1;
      }
    }
    puts("Metal uniform depth and stencil: 192 exact pixels, 64 padding pixels preserved");
  }
}
