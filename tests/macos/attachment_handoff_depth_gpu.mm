// Exact depth/stencil handoff (cross 1x/2x and same 2x), mixed canonical
// remainder, real captured geometry. Run from project root.
// clang++ -std=c++17 -O2 -fobjc-arc -Iout/sdk-source/rexglue-sdk/include tests/macos/attachment_handoff_depth_gpu.mm -framework Metal -framework Foundation -o /tmp/attachment_handoff_depth_gpu && /tmp/attachment_handoff_depth_gpu
#import <Foundation/Foundation.h>
#import <Metal/Metal.h>
#include <rex/graphics/metal/metal_edram_msl.h>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <fstream>
#include <iterator>
#include <string>
#include <vector>

int main(){@autoreleasepool {
 constexpr uint32_t tw=240*48,total_tiles=1472,words=total_tiles*tw;
 id<MTLDevice> dev=MTLCreateSystemDefaultDevice();if(!dev)return 77;
 id<MTLCommandQueue> queue=[dev newCommandQueue];NSError* err=nil;
 NSString* src=[@"#define XE_EDRAM_TILE_WIDTH_SAMPLES 240u\n#define XE_EDRAM_TILE_HEIGHT_SAMPLES 48u\n" stringByAppendingString:[NSString stringWithUTF8String:rex::graphics::metal::kEdramMsl]];
 // Include the real production 1x range pack/materialize adapter verbatim;
 // the rest (native 2x range, handoff, uniform clear) lives in kEdramMsl.
 std::ifstream f("out/sdk-source/rexglue-sdk/src/gpu/xenos/metal/metal_render_target_cache.mm");
 std::string file((std::istreambuf_iterator<char>(f)),{});const std::string prefix="static const char* kShadowAdapterMsl = R\"MSL(";
 auto begin=file.find(prefix);if(begin==std::string::npos)return 1;begin+=prefix.size();auto finish=file.find(")MSL\";",begin);if(finish==std::string::npos)return 1;
 const std::string adapter=file.substr(begin,finish-begin);src=[src stringByAppendingString:[NSString stringWithUTF8String:adapter.c_str()]];
 src=[src stringByAppendingString:@R"MSL(
fragment DepthStencilFragOut handoff_depth_sentinel(DepthVOut in [[stage_in]],uint sample [[sample_id]]) {
 uint x=uint(in.pos.x),y=uint(in.pos.y),rnd=(x*31337u+y*313579u+sample*787311u)&0xffffffu;
 return DepthStencilFragOut{(x%17u==0u)?0.0f:(x%17u==1u)?1.0f:float(rnd)/16777215.0f,
                            (x*17u+y*43u+sample*137u)&255u};
}
kernel void inspect_depth_1x(depth2d<float,access::read> d [[texture(0)]],
 texture2d<uint,access::read> s [[texture(1)]],device uint2* out [[buffer(0)]],uint2 p [[thread_position_in_grid]]) {
 out[p.y*d.get_width()+p.x]=uint2(as_type<uint>(d.read(p)),s.read(p).r);
}
kernel void inspect_depth_2x(depth2d_ms<float,access::read> d [[texture(0)]],
 texture2d_ms<uint,access::read> s [[texture(1)]],device uint2* out [[buffer(0)]],uint3 p [[thread_position_in_grid]]) {
 out[(p.y*d.get_width()+p.x)*2u+p.z]=uint2(as_type<uint>(d.read(p.xy,p.z)),s.read(p.xy,p.z).r);
}
)MSL"];
 id<MTLLibrary> lib=[dev newLibraryWithSource:src options:nil error:&err];if(!lib){fprintf(stderr,"%s\n",err.localizedDescription.UTF8String);return 1;}
 auto render=[&](NSString* name,unsigned samples){auto* d=[MTLRenderPipelineDescriptor new];d.vertexFunction=[lib newFunctionWithName:@"xe_depth_vs"];d.fragmentFunction=[lib newFunctionWithName:name];d.rasterSampleCount=samples;d.depthAttachmentPixelFormat=MTLPixelFormatDepth32Float_Stencil8;d.stencilAttachmentPixelFormat=MTLPixelFormatDepth32Float_Stencil8;return [dev newRenderPipelineStateWithDescriptor:d error:&err];};
 auto compute=[&](NSString* name){return [dev newComputePipelineStateWithFunction:[lib newFunctionWithName:name] error:&err];};
 id<MTLRenderPipelineState> sent[2]={render(@"handoff_depth_sentinel",1),render(@"handoff_depth_sentinel",2)};
 id<MTLRenderPipelineState> materialize[2]={render(@"materialize_depth_sten_range_fs",1),render(@"materialize_depth_sten_ms_range_fs",2)};
 id<MTLRenderPipelineState> direct[3]={render(@"handoff_d24s8_2x_to_1x_fs",1),render(@"handoff_d24s8_1x_to_2x_fs",2),render(@"handoff_d24s8_2x_to_2x_fs",2)};
 id<MTLComputePipelineState> pack[2]={compute(@"pack_depth_range"),compute(@"pack_depth_ms_range_px")};
 id<MTLComputePipelineState> inspect[2]={compute(@"inspect_depth_1x"),compute(@"inspect_depth_2x")};
 auto* ud=[MTLRenderPipelineDescriptor new];ud.vertexFunction=[lib newFunctionWithName:@"xe_uniform_depth_2x_vs"];ud.rasterSampleCount=2;ud.depthAttachmentPixelFormat=MTLPixelFormatDepth32Float_Stencil8;ud.stencilAttachmentPixelFormat=MTLPixelFormatDepth32Float_Stencil8;
 id<MTLRenderPipelineState> uniform=[dev newRenderPipelineStateWithDescriptor:ud error:&err];
 for(unsigned i=0;i<2;++i)if(!sent[i]||!materialize[i]||!pack[i]||!inspect[i]){fprintf(stderr,"%s\n",err.localizedDescription.UTF8String);return 1;}
 for(unsigned i=0;i<3;++i)if(!direct[i]){fprintf(stderr,"%s\n",err.localizedDescription.UTF8String);return 1;}
 if(!uniform){fprintf(stderr,"%s\n",err.localizedDescription.UTF8String);return 1;}
 auto* ds=[MTLDepthStencilDescriptor new];ds.depthCompareFunction=MTLCompareFunctionAlways;ds.depthWriteEnabled=YES;
 auto* ss=[MTLStencilDescriptor new];ss.stencilCompareFunction=MTLCompareFunctionAlways;ss.depthStencilPassOperation=MTLStencilOperationReplace;ss.writeMask=255;ds.frontFaceStencil=ss;ds.backFaceStencil=ss;
 id<MTLDepthStencilState> state=[dev newDepthStencilStateWithDescriptor:ds];if(!state)return 1;
 struct Surface {uint32_t base,pitch,ms,height;};
 struct Test {Surface s,d;uint32_t first,end,mat_first,mat_end;bool uniform_remainder;};
 const Test cases[]={
  {{720,16,0,2160},{736,8,1,2208},736,1440,736,1472,false},
  {{736,8,1,2208},{720,16,0,2160},736,1440,720,1440,false},
  {{720,8,1,1296},{736,8,1,2208},808,1152,736,1152,true},
  {{736,8,1,2208},{720,8,1,1296},736,1152,720,1152,false},
  {{736,8,1,2208},{720,16,0,2160},739,1437,739,1437,false}
 };
 auto texture=[&](Surface x){auto* d=[MTLTextureDescriptor new];d.textureType=x.ms?MTLTextureType2DMultisample:MTLTextureType2D;d.pixelFormat=MTLPixelFormatDepth32Float_Stencil8;d.sampleCount=x.ms?2:1;d.width=x.pitch*240;d.height=x.height;d.mipmapLevelCount=1;d.storageMode=MTLStorageModePrivate;d.usage=MTLTextureUsageRenderTarget|MTLTextureUsageShaderRead|MTLTextureUsagePixelFormatView;return [dev newTextureWithDescriptor:d];};
 auto pass=[&](id<MTLTexture> t,MTLLoadAction load){auto* p=[MTLRenderPassDescriptor renderPassDescriptor];p.depthAttachment.texture=t;p.stencilAttachment.texture=t;p.depthAttachment.loadAction=load;p.stencilAttachment.loadAction=load;p.depthAttachment.clearDepth=0.25;p.stencilAttachment.clearStencil=91;p.depthAttachment.storeAction=MTLStoreActionStore;p.stencilAttachment.storeAction=MTLStoreActionStore;if(t.sampleCount==2&&dev.areProgrammableSamplePositionsSupported){MTLSamplePosition positions[2]={{0.75f,0.25f},{0.25f,0.75f}};[p setSamplePositions:positions count:2];}return p;};
 auto bounds=[](Surface x,uint32_t first,uint32_t end){uint32_t h=48u>>x.ms;return MTLScissorRect{0,NSUInteger(first-x.base)/x.pitch*h,NSUInteger(x.pitch)*240,NSUInteger((end-x.base+x.pitch-1)/x.pitch-(first-x.base)/x.pitch)*h};};
 id<MTLBuffer> canonical=[dev newBufferWithLength:words*4ull options:MTLResourceStorageModeShared],later=[dev newBufferWithLength:words*4ull options:MTLResourceStorageModeShared],lane=[dev newBufferWithLength:256 options:MTLResourceStorageModeShared];if(!canonical||!later||!lane)return 1;
 auto encode_pack=[&](id<MTLCommandBuffer> cb,id<MTLTexture> t,id<MTLTexture> sv,id<MTLBuffer> output,Surface surf,uint32_t first,uint32_t end){uint32_t p[]={surf.base,surf.pitch,surf.ms,1,0,words},r[]={first,end},zero=0;id<MTLComputeCommandEncoder> e=[cb computeCommandEncoder];[e setComputePipelineState:pack[surf.ms]];[e setTexture:t atIndex:0];[e setTexture:sv atIndex:1];[e setBuffer:output offset:0 atIndex:0];[e setBytes:p length:sizeof(p) atIndex:1];[e setBytes:r length:sizeof(r) atIndex:2];[e setBytes:&zero length:4 atIndex:3];[e setBuffer:lane offset:0 atIndex:4];[e setBytes:&zero length:4 atIndex:surf.ms?5:7];[e dispatchThreads:MTLSizeMake(t.width,t.height,1) threadsPerThreadgroup:MTLSizeMake(16,4,1)];[e endEncoding];};
 auto encode_materialize=[&](id<MTLRenderCommandEncoder> e,Surface surf,uint32_t first,uint32_t end){uint32_t p[]={surf.base,surf.pitch,surf.ms,1,0,words},r[]={first,end},zero=0;[e setRenderPipelineState:materialize[surf.ms]];[e setDepthStencilState:state];[e setStencilReferenceValue:0];[e setFragmentBuffer:canonical offset:0 atIndex:0];[e setFragmentBytes:p length:sizeof(p) atIndex:1];[e setFragmentBytes:r length:sizeof(r) atIndex:2];[e setFragmentBytes:&zero length:4 atIndex:3];[e setFragmentBuffer:lane offset:0 atIndex:4];[e setScissorRect:bounds(surf,first,end)];[e drawPrimitives:MTLPrimitiveTypeTriangle vertexStart:0 vertexCount:3];};
 auto read=[&](id<MTLCommandBuffer> cb,id<MTLTexture> t,id<MTLTexture> sv,id<MTLBuffer> result,Surface surf){id<MTLComputeCommandEncoder> e=[cb computeCommandEncoder];[e setComputePipelineState:inspect[surf.ms]];[e setTexture:t atIndex:0];[e setTexture:sv atIndex:1];[e setBuffer:result offset:0 atIndex:0];[e dispatchThreads:MTLSizeMake(t.width,t.height,surf.ms?2:1) threadsPerThreadgroup:MTLSizeMake(16,4,1)];[e endEncoding];};
 for(auto test:cases){@autoreleasepool {
 const auto s=test.s,d=test.d;uint32_t first=test.first,end=test.end,mat_first=test.mat_first,mat_end=test.mat_end;
 id<MTLTexture> a=texture(s),b=texture(d),c=texture(d);id<MTLTexture> av=[a newTextureViewWithPixelFormat:MTLPixelFormatX32_Stencil8],bv=[b newTextureViewWithPixelFormat:MTLPixelFormatX32_Stencil8],cv=[c newTextureViewWithPixelFormat:MTLPixelFormatX32_Stencil8];
 size_t sample_words=b.width*b.height*(d.ms?2u:1u)*2ull;
 id<MTLBuffer> rb=[dev newBufferWithLength:sample_words*4 options:MTLResourceStorageModeShared],rc=[dev newBufferWithLength:sample_words*4 options:MTLResourceStorageModeShared];if(!a||!b||!c||!av||!bv||!cv||!rb||!rc)return 1;
 std::memset(canonical.contents,0xa7,canonical.length);std::memset(later.contents,0xa7,later.length);
 auto* raw=(uint32_t*)canonical.contents;const uint32_t clear_word=0xffffff5bu;
 // The independently packed/canonical remainder is unrelated to source
 // attachment. For menu uniform prefix, use exact clear raw value.
 for(uint32_t w=mat_first*tw;w<mat_end*tw;++w)if(w<first*tw||w>=end*tw)raw[w]=test.uniform_remainder?clear_word:w*0x9e3779b9u+0x817bc01u;
 id<MTLCommandBuffer> cb=[queue commandBuffer];id<MTLRenderCommandEncoder> re=[cb renderCommandEncoderWithDescriptor:pass(a,MTLLoadActionClear)];[re setRenderPipelineState:sent[s.ms]];[re setDepthStencilState:state];[re setStencilReferenceValue:0];[re drawPrimitives:MTLPrimitiveTypeTriangle vertexStart:0 vertexCount:3];[re endEncoding];
 [[cb renderCommandEncoderWithDescriptor:pass(b,MTLLoadActionClear)]endEncoding];[[cb renderCommandEncoderWithDescriptor:pass(c,MTLLoadActionClear)]endEncoding];
 encode_pack(cb,a,av,canonical,s,first,end);
 re=[cb renderCommandEncoderWithDescriptor:pass(b,MTLLoadActionLoad)];encode_materialize(re,d,mat_first,mat_end);[re endEncoding];
 const bool full=mat_first==d.base&&mat_end==d.base+d.height/(48u>>d.ms)*d.pitch;
 re=[cb renderCommandEncoderWithDescriptor:pass(c,full?MTLLoadActionDontCare:MTLLoadActionLoad)];
 auto remainder=[&](uint32_t lo,uint32_t hi){if(lo>=hi)return;if(test.uniform_remainder){float dep=1.0f;[re setRenderPipelineState:uniform];[re setDepthStencilState:state];[re setStencilReferenceValue:clear_word&255u];[re setVertexBytes:&dep length:4 atIndex:0];[re setScissorRect:bounds(d,lo,hi)];[re drawPrimitives:MTLPrimitiveTypeTriangle vertexStart:0 vertexCount:3];}else encode_materialize(re,d,lo,hi);};
 remainder(mat_first,first);remainder(end,mat_end);
 unsigned route=s.ms?(d.ms?2u:0u):1u;uint32_t params[]={s.base,s.pitch,s.ms,d.base,d.pitch,d.ms,first,end,0u};
 [re setRenderPipelineState:direct[route]];[re setDepthStencilState:state];[re setStencilReferenceValue:0];[re setFragmentTexture:a atIndex:0];[re setFragmentTexture:av atIndex:1];[re setFragmentBytes:params length:sizeof(params) atIndex:0];[re setScissorRect:bounds(d,first,end)];[re drawPrimitives:MTLPrimitiveTypeTriangle vertexStart:0 vertexCount:3];[re endEncoding];
 // A later canonical reader must pack the new destination authority.
 encode_pack(cb,c,cv,later,d,first,end);read(cb,b,bv,rb,d);read(cb,c,cv,rc,d);[cb commit];[cb waitUntilCompleted];if(cb.status!=MTLCommandBufferStatusCompleted){fprintf(stderr,"%s\n",cb.error.localizedDescription.UTF8String);return 1;}
 const auto* lr=(const uint32_t*)later.contents;const auto* r1=(const uint32_t*)rb.contents;const auto* r2=(const uint32_t*)rc.contents;
 size_t bad_raw=0,bad_native=0,bad_guard=0;for(uint32_t w=0;w<words;++w){if(w>=first*tw&&w<end*tw)bad_raw+=lr[w]!=raw[w];else bad_guard+=lr[w]!=0xa7a7a7a7u;}
 for(uint32_t y=0;y<c.height;++y)for(uint32_t x=0;x<c.width;++x)for(uint32_t sm=0;sm<(1u<<d.ms);++sm){size_t i=((y*c.width+x)*(1u<<d.ms)+sm)*2u;bad_native+=(r1[i]!=r2[i])||(r1[i+1]!=r2[i+1]);uint32_t tile=d.base+(y/(48u>>d.ms))*d.pitch+x/240u;if(tile<mat_first||tile>=mat_end)bad_guard+=(r2[i]!=0x3e800000u)||(r2[i+1]!=91u);}
 printf("D24S8 %ux base%u->%ux base%u [%u,%u) mat[%u,%u): %zu raw, %zu native, %zu guard mismatches (%u words)\n",1u<<s.ms,s.base,1u<<d.ms,d.base,first,end,mat_first,mat_end,bad_raw,bad_native,bad_guard,(end-first)*tw);if(bad_raw||bad_native||bad_guard)return 1;
 }}
 return 0;
}}
