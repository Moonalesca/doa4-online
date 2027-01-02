// Direct RGBA8 attachment authority handoff across real 1x/2x scene layouts.
// Compare later canonical pack with incumbent pack+materialize, including
// unclipped/partial tile ranges and every untouched/padding word.
// clang++ -std=c++17 -O2 -fobjc-arc -Iout/sdk-source/rexglue-sdk/include tests/macos/attachment_handoff_color_gpu.mm -framework Metal -framework Foundation -o /tmp/attachment_handoff_color_gpu && /tmp/attachment_handoff_color_gpu
#import <Foundation/Foundation.h>
#import <Metal/Metal.h>
#include <rex/graphics/metal/metal_edram_msl.h>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <initializer_list>

int main(){@autoreleasepool {
 const uint32_t tile_words=240*48,words=736*tile_words;
 const uint32_t sentinel=0x19df7b2fu;
 id<MTLDevice> dev=MTLCreateSystemDefaultDevice();if(!dev)return 77;
 id<MTLCommandQueue> queue=[dev newCommandQueue];NSError* err=nil;
 NSString* src=[@"#define XE_EDRAM_TILE_WIDTH_SAMPLES 240u\n#define XE_EDRAM_TILE_HEIGHT_SAMPLES 48u\n" stringByAppendingString:[NSString stringWithUTF8String:rex::graphics::metal::kEdramMsl]];
 src=[src stringByAppendingString:@R"MSL(
fragment float4 handoff_color_sentinel(ColorVOut in [[stage_in]],uint sample [[sample_id]]) {
 uint x=uint(in.pos.x),y=uint(in.pos.y);
 uint4 v=uint4(x*53u+y*31u+sample*127u,x*17u+y*7u+sample*191u,
               x*11u+y*19u+sample*61u,x*5u+y*13u+sample*89u)&255u;
 return float4(v)/255.0f;
}
)MSL"];
 id<MTLLibrary> lib=[dev newLibraryWithSource:src options:nil error:&err];if(!lib){fprintf(stderr,"%s\n",err.localizedDescription.UTF8String);return 1;}
 auto render=[&](NSString* name,unsigned samples){auto* d=[MTLRenderPipelineDescriptor new];d.vertexFunction=[lib newFunctionWithName:@"xe_color_vs"];d.fragmentFunction=[lib newFunctionWithName:name];d.rasterSampleCount=samples;d.colorAttachments[0].pixelFormat=MTLPixelFormatRGBA8Unorm;return [dev newRenderPipelineStateWithDescriptor:d error:&err];};
 auto compute=[&](NSString* name){return [dev newComputePipelineStateWithFunction:[lib newFunctionWithName:name] error:&err];};
 id<MTLRenderPipelineState> fill1=render(@"handoff_color_sentinel",1),fill2=render(@"handoff_color_sentinel",2),mat2=render(@"materialize_color_ms_range_fs",2),direct1=render(@"handoff_rgba8_2x_to_1x_fs",1),direct2=render(@"handoff_rgba8_1x_to_2x_fs",2);
 id<MTLComputePipelineState> mat1=compute(@"materialize_color_range"),pack1=compute(@"pack_color_range"),pack2=compute(@"pack_color_ms_range_px"),direct_cs=compute(@"handoff_rgba8_2x_to_1x_cs");
 if(!fill1||!fill2||!mat2||!direct1||!direct2||!mat1||!pack1||!pack2||!direct_cs){fprintf(stderr,"%s\n",err.localizedDescription.UTF8String);return 1;}
 auto texture=[&](bool ms){auto* d=[MTLTextureDescriptor new];d.textureType=ms?MTLTextureType2DMultisample:MTLTextureType2D;d.pixelFormat=MTLPixelFormatRGBA8Unorm;d.width=ms?1920:3840;d.height=ms?2208:2160;d.sampleCount=ms?2:1;d.mipmapLevelCount=1;d.storageMode=MTLStorageModePrivate;d.usage=MTLTextureUsageRenderTarget|MTLTextureUsageShaderRead|(ms?0:MTLTextureUsageShaderWrite);return [dev newTextureWithDescriptor:d];};
 id<MTLBuffer> canonical=[dev newBufferWithLength:words*4ull options:MTLResourceStorageModeShared],ref=[dev newBufferWithLength:words*4ull options:MTLResourceStorageModeShared],result=[dev newBufferWithLength:words*4ull options:MTLResourceStorageModeShared];
 if(!canonical||!ref||!result)return 1;
 auto pass=[&](id<MTLTexture> t,MTLLoadAction load){auto* p=[MTLRenderPassDescriptor renderPassDescriptor];p.colorAttachments[0].texture=t;p.colorAttachments[0].loadAction=load;p.colorAttachments[0].storeAction=MTLStoreActionStore;p.colorAttachments[0].clearColor=MTLClearColorMake(double(sentinel&255u)/255.0,double((sentinel>>8)&255u)/255.0,double((sentinel>>16)&255u)/255.0,double(sentinel>>24)/255.0);if(t.sampleCount==2&&dev.areProgrammableSamplePositionsSupported){MTLSamplePosition positions[2]={{0.75f,0.25f},{0.25f,0.75f}};[p setSamplePositions:positions count:2];}return p;};
 auto pack=[&](id<MTLCommandBuffer> cb,id<MTLTexture> t,id<MTLBuffer> buf,uint32_t first,uint32_t end){bool ms=t.sampleCount==2;uint32_t sp[]={0u,ms?8u:16u,ms?1u:0u,0u,0u,words},range[]={first,end},zero=0;id<MTLComputeCommandEncoder> e=[cb computeCommandEncoder];[e setComputePipelineState:ms?pack2:pack1];[e setTexture:t atIndex:0];[e setBuffer:buf offset:0 atIndex:0];[e setBytes:sp length:sizeof(sp) atIndex:1];[e setBytes:&zero length:4 atIndex:2];[e setBytes:range length:sizeof(range) atIndex:3];[e setBytes:&zero length:4 atIndex:7];[e dispatchThreads:MTLSizeMake(t.width,t.height,1) threadsPerThreadgroup:MTLSizeMake(16,4,1)];[e endEncoding];};
 for(unsigned direction:{0u,1u,2u}){@autoreleasepool { // 0:2x→1x CS, 1:2x→1x FS, 2:1x→2x FS
 const bool source_ms=direction!=2u,dest_ms=!source_ms;
 id<MTLTexture> a=texture(source_ms),b=texture(dest_ms),c=texture(dest_ms);if(!a||!b||!c)return 1;
 for(unsigned clip:{0u,3u,16u}){
  uint32_t first=clip,end=clip==3?713u:720u;
  uint32_t dph[]={0u,dest_ms?8u:16u,dest_ms?1u:0u,0u,0u,words},range[]={first,end},zero=0;
  uint32_t row=(first/dph[1])*(dest_ms?24u:48u),bottom=((end+dph[1]-1u)/dph[1])*(dest_ms?24u:48u);
  uint32_t handoff[]={0u,source_ms?8u:16u,source_ms?1u:0u,0u,dph[1],dph[2],first,end,row};
  std::memset(canonical.contents,0xa7,canonical.length);std::memset(ref.contents,0xa7,ref.length);std::memset(result.contents,0xa7,result.length);
  id<MTLCommandBuffer> cb=[queue commandBuffer];id<MTLRenderCommandEncoder> re=[cb renderCommandEncoderWithDescriptor:pass(a,MTLLoadActionDontCare)];[re setRenderPipelineState:source_ms?fill2:fill1];[re drawPrimitives:MTLPrimitiveTypeTriangle vertexStart:0 vertexCount:3];[re endEncoding];
  [[cb renderCommandEncoderWithDescriptor:pass(b,MTLLoadActionClear)]endEncoding];[[cb renderCommandEncoderWithDescriptor:pass(c,MTLLoadActionClear)]endEncoding];pack(cb,a,canonical,first,end);
  // Incumbent canonical materialization, independently from direct handoff.
  if(dest_ms){re=[cb renderCommandEncoderWithDescriptor:pass(b,MTLLoadActionLoad)];[re setRenderPipelineState:mat2];[re setFragmentBuffer:canonical offset:0 atIndex:0];[re setFragmentBytes:dph length:sizeof(dph) atIndex:1];[re setFragmentBytes:&zero length:4 atIndex:2];[re setFragmentBytes:range length:sizeof(range) atIndex:3];[re setScissorRect:MTLScissorRect{0,row,b.width,bottom-row}];[re drawPrimitives:MTLPrimitiveTypeTriangle vertexStart:0 vertexCount:3];[re endEncoding];}
  else{id<MTLComputeCommandEncoder> ce=[cb computeCommandEncoder];[ce setComputePipelineState:mat1];[ce setBuffer:canonical offset:0 atIndex:0];[ce setTexture:b atIndex:0];[ce setBytes:dph length:sizeof(dph) atIndex:1];[ce setBytes:&zero length:4 atIndex:2];[ce setBytes:range length:sizeof(range) atIndex:3];[ce setBytes:&row length:4 atIndex:7];[ce dispatchThreads:MTLSizeMake(b.width,bottom-row,1) threadsPerThreadgroup:MTLSizeMake(16,4,1)];[ce endEncoding];}
  // Direct handoff has no canonical buffer binding.
  if(direction==0){id<MTLComputeCommandEncoder> ce=[cb computeCommandEncoder];[ce setComputePipelineState:direct_cs];[ce setTexture:a atIndex:0];[ce setTexture:c atIndex:1];[ce setBytes:handoff length:sizeof(handoff) atIndex:0];[ce dispatchThreads:MTLSizeMake(c.width,bottom-row,1) threadsPerThreadgroup:MTLSizeMake(16,4,1)];[ce endEncoding];}
  else{const bool full=!dest_ms&&first==0&&end==720;re=[cb renderCommandEncoderWithDescriptor:pass(c,full?MTLLoadActionDontCare:MTLLoadActionLoad)];[re setRenderPipelineState:dest_ms?direct2:direct1];[re setFragmentTexture:a atIndex:0];[re setFragmentBytes:handoff length:sizeof(handoff) atIndex:0];[re setScissorRect:MTLScissorRect{0,row,c.width,bottom-row}];[re drawPrimitives:MTLPrimitiveTypeTriangle vertexStart:0 vertexCount:3];[re endEncoding];}
  const uint32_t dest_tiles=dest_ms?736u:720u;pack(cb,b,ref,0,dest_tiles);pack(cb,c,result,0,dest_tiles);
  [cb commit];[cb waitUntilCompleted];if(cb.status!=MTLCommandBufferStatusCompleted){fprintf(stderr,"%s\n",cb.error.localizedDescription.UTF8String);return 1;}
  const auto* original=(const uint32_t*)canonical.contents;const auto* incumbent=(const uint32_t*)ref.contents;const auto* direct=(const uint32_t*)result.contents;
  size_t bad=0,guard=0;for(uint32_t w=0;w<words;++w){uint32_t tile=w/tile_words;
   if(tile>=first&&tile<end)bad+=(incumbent[w]!=direct[w])||(direct[w]!=original[w]);
   else{uint32_t expected=tile<dest_tiles?sentinel:0xa7a7a7a7u;guard+=(incumbent[w]!=expected)||(direct[w]!=expected);}}
  printf("RGBA8 %s [%u,%u): %zu raw mismatches, %zu guard mismatches (%u changed words)\n",direction==0?"2x->1x compute":direction==1?"2x->1x render":"1x->2x render",first,end,bad,guard,(end-first)*tile_words);if(bad||guard)return 1;
 }
 }}
 return 0;
}}
