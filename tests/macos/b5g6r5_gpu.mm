// Hardware conformance: shader-write every possible 16-bit B5G6R5 code,
// then blit the packed texture back, proving the float decoder's bit parity.
// clang++ -std=c++17 -fobjc-arc -framework Foundation -framework Metal ...
#import <Foundation/Foundation.h>
#import <Metal/Metal.h>
#include <cstdint>
#include <cstdio>

int main() {
  @autoreleasepool {
    id<MTLDevice> device = MTLCreateSystemDefaultDevice();
    if (!device) return 77;
    auto* desc = [MTLTextureDescriptor texture2DDescriptorWithPixelFormat:MTLPixelFormatB5G6R5Unorm
                                  width:256 height:256 mipmapped:NO];
    desc.storageMode = MTLStorageModePrivate;
    desc.usage = MTLTextureUsageShaderRead | MTLTextureUsageShaderWrite;
    id<MTLTexture> texture = [device newTextureWithDescriptor:desc];
    if (!texture) { puts("B5G6R5 shader-write unsupported"); return 77; }
    NSError* error = nil;
    NSString* source = @"#include <metal_stdlib>\nusing namespace metal;\n"
      "kernel void probe(texture2d<float,access::write> tex [[texture(0)]],uint2 p [[thread_position_in_grid]]) {"
      "uint w=p.y*256+p.x; tex.write(float4(float((w>>11)&31)/31.0f,float((w>>5)&63)/63.0f,float(w&31)/31.0f,1.0f),p);}";
    id<MTLLibrary> library = [device newLibraryWithSource:source options:nil error:&error];
    if (!library) { puts(error.localizedDescription.UTF8String); return 1; }
    id<MTLComputePipelineState> pipeline = [device newComputePipelineStateWithFunction:
        [library newFunctionWithName:@"probe"] error:&error];
    if (!pipeline) { puts(error.localizedDescription.UTF8String); return 1; }
    id<MTLCommandQueue> queue = [device newCommandQueue];
    id<MTLCommandBuffer> command = [queue commandBuffer];
    id<MTLComputeCommandEncoder> compute = [command computeCommandEncoder];
    [compute setComputePipelineState:pipeline];
    [compute setTexture:texture atIndex:0];
    [compute dispatchThreads:MTLSizeMake(256,256,1) threadsPerThreadgroup:MTLSizeMake(16,8,1)];
    [compute endEncoding];
    id<MTLBuffer> result = [device newBufferWithLength:131072 options:MTLResourceStorageModeShared];
    id<MTLBlitCommandEncoder> blit = [command blitCommandEncoder];
    [blit copyFromTexture:texture sourceSlice:0 sourceLevel:0
             sourceOrigin:MTLOriginMake(0,0,0) sourceSize:MTLSizeMake(256,256,1)
                 toBuffer:result destinationOffset:0
         destinationBytesPerRow:512 destinationBytesPerImage:131072];
    [blit endEncoding];
    [command commit]; [command waitUntilCompleted];
    if (command.status != MTLCommandBufferStatusCompleted) {
      fprintf(stderr,"%s\n",command.error.localizedDescription.UTF8String); return 1;
    }
    const uint16_t* words = static_cast<const uint16_t*>(result.contents);
    unsigned mismatches = 0;
    for (unsigned word=0; word<65536; ++word) mismatches += words[word] != word;
    printf("B5G6R5 shader-write packed parity: %u mismatches /65536\n",mismatches);
    return mismatches ? 1 : 0;
  }
}
