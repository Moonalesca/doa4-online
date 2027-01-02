// Exact comparison of incumbent 2x scissored scene clear + pack versus
// deferred raw canonical fill and the full-size 1x alias native clear.
// clang++ -std=c++17 -O2 -fobjc-arc -Iout/sdk-source/rexglue-sdk/include tests/macos/lazy_scene_color_gpu.mm -framework Metal -framework Foundation -o /tmp/lazy_scene_color_gpu && /tmp/lazy_scene_color_gpu
#import <Foundation/Foundation.h>
#import <Metal/Metal.h>
#include <rex/graphics/metal/metal_edram_msl.h>
#include <cstdint>
#include <cstdio>
#include <initializer_list>

int main(){ @autoreleasepool {
 const NSUInteger tile_words=240*48, tiles=736, scene_tiles=720;
 const NSUInteger word_count=tiles*tile_words, scene_words=scene_tiles*tile_words;
 id<MTLDevice> dev=MTLCreateSystemDefaultDevice();if(!dev)return 77;
 id<MTLCommandQueue> queue=[dev newCommandQueue];NSError* err=nil;
 NSString* src=[@"#define XE_EDRAM_TILE_WIDTH_SAMPLES 240u\n#define XE_EDRAM_TILE_HEIGHT_SAMPLES 48u\n" stringByAppendingString:[NSString stringWithUTF8String:rex::graphics::metal::kEdramMsl]];
 src=[src stringByAppendingString:@R"MSL(
fragment float4 sample_sentinel(ColorVOut in [[stage_in]], uint sample [[sample_id]]) {
 uint x=uint(in.pos.x), y=uint(in.pos.y);
 uint4 v=uint4(x*53u+y*31u+sample*127u,x*17u+y*7u+sample*191u,
               x*11u+y*19u+sample*61u,x*5u+y*13u+sample*89u)&255u;
 return float4(v)/255.0f;
}
)MSL"];
 id<MTLLibrary> lib=[dev newLibraryWithSource:src options:nil error:&err];
 if(!lib){fprintf(stderr,"%s\n",err.localizedDescription.UTF8String);return 1;}
 auto render=[&](NSString* name){MTLRenderPipelineDescriptor* d=[MTLRenderPipelineDescriptor new];
 d.vertexFunction=[lib newFunctionWithName:@"xe_color_vs"];d.fragmentFunction=[lib newFunctionWithName:name];d.rasterSampleCount=2;
 d.colorAttachments[0].pixelFormat=MTLPixelFormatRGBA8Unorm;
 return [dev newRenderPipelineStateWithDescriptor:d error:&err];};
 auto compute=[&](NSString* name){return [dev newComputePipelineStateWithFunction:[lib newFunctionWithName:name] error:&err];};
 id<MTLRenderPipelineState> sentinel=render(@"sample_sentinel"), clear=render(@"clear_color_attachment_fs");
 id<MTLComputePipelineState> pack2=compute(@"pack_color_ms_range_px"),pack1=compute(@"pack_color_range"),fill=compute(@"resolve_whole_scene_clear");
 if(!sentinel||!clear||!pack2||!pack1||!fill){fprintf(stderr,"%s\n",err.localizedDescription.UTF8String);return 1;}
 auto texture=[&](NSUInteger w,NSUInteger h,bool ms){MTLTextureDescriptor* d=[MTLTextureDescriptor new];
 d.textureType=ms?MTLTextureType2DMultisample:MTLTextureType2D;d.pixelFormat=MTLPixelFormatRGBA8Unorm;
 d.width=w;d.height=h;d.sampleCount=ms?2:1;d.mipmapLevelCount=1;d.storageMode=MTLStorageModePrivate;
 d.usage=MTLTextureUsageRenderTarget|MTLTextureUsageShaderRead;return [dev newTextureWithDescriptor:d];};
 id<MTLTexture> source=texture(1920,2208,true),alias=texture(3840,2160,false);
 id<MTLBuffer> before=[dev newBufferWithLength:word_count*4 options:MTLResourceStorageModeShared];
 id<MTLBuffer> incumbent=[dev newBufferWithLength:word_count*4 options:MTLResourceStorageModeShared];
 id<MTLBuffer> lazy=[dev newBufferWithLength:word_count*4 options:MTLResourceStorageModeShared];
 id<MTLBuffer> native=[dev newBufferWithLength:word_count*4 options:MTLResourceStorageModeShared];
 if(!source||!alias||!before||!incumbent||!lazy||!native)return 1;
 auto pack=[&](id<MTLCommandBuffer> cb,id<MTLTexture> t,id<MTLBuffer> buf,bool ms){
 uint32_t sp[]={0u,ms?8u:16u,ms?1u:0u,0u,0u,uint32_t(word_count)},fmt=0,
 range[]={0u,ms?736u:720u},row=0;id<MTLComputeCommandEncoder> e=[cb computeCommandEncoder];
 [e setComputePipelineState:ms?pack2:pack1];[e setTexture:t atIndex:0];[e setBuffer:buf offset:0 atIndex:0];
 [e setBytes:sp length:sizeof(sp) atIndex:1];[e setBytes:&fmt length:4 atIndex:2];[e setBytes:range length:sizeof(range) atIndex:3];[e setBytes:&row length:4 atIndex:7];
 [e dispatchThreads:MTLSizeMake(t.width,t.height,1) threadsPerThreadgroup:MTLSizeMake(16,4,1)];[e endEncoding];};
 for(uint32_t word:{0u,0x7e31df21u,0xffffffffu,0x01927fe4u}){
 id<MTLCommandBuffer> cb=[queue commandBuffer];MTLRenderPassDescriptor* pass=[MTLRenderPassDescriptor renderPassDescriptor];
 pass.colorAttachments[0].texture=source;pass.colorAttachments[0].loadAction=MTLLoadActionDontCare;pass.colorAttachments[0].storeAction=MTLStoreActionStore;
 MTLSamplePosition positions[2]={{0.75f,0.25f},{0.25f,0.75f}};
 if(dev.areProgrammableSamplePositionsSupported)[pass setSamplePositions:positions count:2];
 id<MTLRenderCommandEncoder> re=[cb renderCommandEncoderWithDescriptor:pass];[re setRenderPipelineState:sentinel];[re drawPrimitives:MTLPrimitiveTypeTriangle vertexStart:0 vertexCount:3];[re endEncoding];pack(cb,source,before,true);
 id<MTLBlitCommandEncoder> blit=[cb blitCommandEncoder];[blit copyFromBuffer:before sourceOffset:0 toBuffer:lazy destinationOffset:0 size:before.length];[blit copyFromBuffer:before sourceOffset:0 toBuffer:native destinationOffset:0 size:before.length];[blit endEncoding];
 pass.colorAttachments[0].loadAction=MTLLoadActionLoad;re=[cb renderCommandEncoderWithDescriptor:pass];[re setRenderPipelineState:clear];
 uint32_t values[]={word,word,0,0};[re setFragmentBytes:values length:sizeof(values) atIndex:0];[re setScissorRect:MTLScissorRect{0,0,1920,2160}];[re drawPrimitives:MTLPrimitiveTypeTriangle vertexStart:0 vertexCount:3];[re endEncoding];pack(cb,source,incumbent,true);
 id<MTLComputeCommandEncoder> ce=[cb computeCommandEncoder];[ce setComputePipelineState:fill];[ce setBuffer:lazy offset:0 atIndex:0];[ce setBytes:&word length:4 atIndex:1];[ce dispatchThreads:MTLSizeMake(scene_words/4,1,1) threadsPerThreadgroup:MTLSizeMake(256,1,1)];[ce endEncoding];
 MTLRenderPassDescriptor* p1=[MTLRenderPassDescriptor renderPassDescriptor];p1.colorAttachments[0].texture=alias;p1.colorAttachments[0].loadAction=MTLLoadActionClear;p1.colorAttachments[0].storeAction=MTLStoreActionStore;
 p1.colorAttachments[0].clearColor=MTLClearColorMake(double(word&255u)/255.0,double((word>>8)&255u)/255.0,double((word>>16)&255u)/255.0,double(word>>24)/255.0);
 [[cb renderCommandEncoderWithDescriptor:p1]endEncoding];pack(cb,alias,native,false);
 [cb commit];[cb waitUntilCompleted];if(cb.status!=MTLCommandBufferStatusCompleted){fprintf(stderr,"%s\n",cb.error.localizedDescription.UTF8String);return 1;}
 auto* b=(const uint32_t*)before.contents;auto* i=(const uint32_t*)incumbent.contents;auto* l=(const uint32_t*)lazy.contents;auto* n=(const uint32_t*)native.contents;
 size_t bad_raw=0,bad_alias=0,bad_pad=0;
 for(NSUInteger x=0;x<word_count;++x){uint32_t expected=x<scene_words?word:b[x];bad_raw+=i[x]!=l[x]||l[x]!=expected;bad_alias+=n[x]!=expected;if(x>=scene_words)bad_pad+=(i[x]!=b[x])||(l[x]!=b[x])||(n[x]!=b[x]);}
 printf("clear %08x: %zu raw mismatches; %zu native alias mismatches; %zu padding mismatches (%lu scene sample words, %lu padding sample words)\n",word,bad_raw,bad_alias,bad_pad,scene_words,word_count-scene_words);
 if(bad_raw||bad_alias||bad_pad)return 1;
 }
 return 0;
}}
