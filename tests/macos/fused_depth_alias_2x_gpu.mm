// Exact 2x D24S8 fuse pack+materialize conformance. Production MSL.
// clang++ -std=c++17 -O2 -fobjc-arc -Iout/sdk-source/rexglue-sdk/include tests/macos/fused_depth_alias_2x_gpu.mm -framework Metal -framework Foundation -o /tmp/fused_depth_alias_2x_gpu && /tmp/fused_depth_alias_2x_gpu
#import <Foundation/Foundation.h>
#import <Metal/Metal.h>
#include <rex/graphics/metal/metal_edram_msl.h>
#include <cstdio>
#include <cstdint>
#include <cstring>
#include <initializer_list>

int main(){@autoreleasepool {
 constexpr uint32_t width=1920,height=1296,tile_words=240*48,total_tiles=1168,words=total_tiles*tile_words;
 id<MTLDevice> dev=MTLCreateSystemDefaultDevice();if(!dev)return 77;
 id<MTLCommandQueue> queue=[dev newCommandQueue];NSError* err=nil;
 NSString* src=[@"#define XE_EDRAM_TILE_WIDTH_SAMPLES 240u\n#define XE_EDRAM_TILE_HEIGHT_SAMPLES 48u\n" stringByAppendingString:[NSString stringWithUTF8String:rex::graphics::metal::kEdramMsl]];
 src=[src stringByAppendingString:@R"MSL(
fragment DepthStencilFragOut random_ds(DepthVOut in [[stage_in]], uint sample [[sample_id]]) {
 uint x=uint(in.pos.x),y=uint(in.pos.y);
 uint rnd=(x*31337u+y*313579u+sample*787311u)&0xffffffu;
 float d=(x%17u==0u)?0.0f:(x%17u==1u)?1.0f:float(rnd)/16777215.0f;
 return DepthStencilFragOut{d,(x*17u+y*43u+sample*137u)&255u};
}
kernel void inspect_ds(depth2d_ms<float,access::read> d [[texture(0)]],
 texture2d_ms<uint,access::read> st [[texture(1)]],device uint2* out [[buffer(0)]],
 uint3 p [[thread_position_in_grid]]) {
 out[(p.y*d.get_width()+p.x)*2u+p.z]=uint2(as_type<uint>(d.read(p.xy,p.z)),st.read(p.xy,p.z).r);
}
)MSL"];
 id<MTLLibrary> lib=[dev newLibraryWithSource:src options:nil error:&err];if(!lib){fprintf(stderr,"%s\n",err.localizedDescription.UTF8String);return 1;}
 auto render=[&](NSString* name){auto* d=[MTLRenderPipelineDescriptor new];d.vertexFunction=[lib newFunctionWithName:@"xe_depth_vs"];d.fragmentFunction=[lib newFunctionWithName:name];d.rasterSampleCount=2;d.depthAttachmentPixelFormat=MTLPixelFormatDepth32Float_Stencil8;d.stencilAttachmentPixelFormat=MTLPixelFormatDepth32Float_Stencil8;return [dev newRenderPipelineStateWithDescriptor:d error:&err];};
 auto compute=[&](NSString* name){return [dev newComputePipelineStateWithFunction:[lib newFunctionWithName:name] error:&err];};
 id<MTLRenderPipelineState> random=render(@"random_ds"),generic=render(@"materialize_depth_sten_ms_range_fs"),fused=render(@"fused_d24s8_alias_2x_fs");
 auto* ud=[MTLRenderPipelineDescriptor new];ud.vertexFunction=[lib newFunctionWithName:@"xe_uniform_depth_2x_vs"];ud.rasterSampleCount=2;
 ud.depthAttachmentPixelFormat=MTLPixelFormatDepth32Float_Stencil8;ud.stencilAttachmentPixelFormat=MTLPixelFormatDepth32Float_Stencil8;
 id<MTLRenderPipelineState> uniform=[dev newRenderPipelineStateWithDescriptor:ud error:&err];
 id<MTLComputePipelineState> pack=compute(@"pack_depth_ms_range_px"),inspect=compute(@"inspect_ds");
 if(!random||!generic||!fused||!uniform||!pack||!inspect){fprintf(stderr,"%s\n",err.localizedDescription.UTF8String);return 1;}
 auto* ds=[MTLDepthStencilDescriptor new];ds.depthCompareFunction=MTLCompareFunctionAlways;ds.depthWriteEnabled=YES;
 auto* ss=[MTLStencilDescriptor new];ss.stencilCompareFunction=MTLCompareFunctionAlways;ss.depthStencilPassOperation=MTLStencilOperationReplace;ss.writeMask=255;ds.frontFaceStencil=ss;ds.backFaceStencil=ss;
 id<MTLDepthStencilState> state=[dev newDepthStencilStateWithDescriptor:ds];
 auto texture=[&](){auto* d=[MTLTextureDescriptor new];d.textureType=MTLTextureType2DMultisample;d.pixelFormat=MTLPixelFormatDepth32Float_Stencil8;d.sampleCount=2;d.width=width;d.height=height;d.mipmapLevelCount=1;d.storageMode=MTLStorageModePrivate;d.usage=MTLTextureUsageRenderTarget|MTLTextureUsageShaderRead|MTLTextureUsagePixelFormatView;return [dev newTextureWithDescriptor:d];};
 id<MTLTexture> s=texture(),a=texture(),b=texture();id<MTLTexture> ssview=[s newTextureViewWithPixelFormat:MTLPixelFormatX32_Stencil8],aview=[a newTextureViewWithPixelFormat:MTLPixelFormatX32_Stencil8],bview=[b newTextureViewWithPixelFormat:MTLPixelFormatX32_Stencil8];
 id<MTLBuffer> ca=[dev newBufferWithLength:words*4ull options:MTLResourceStorageModeShared],cbf=[dev newBufferWithLength:words*4ull options:MTLResourceStorageModeShared];
 id<MTLBuffer> oa=[dev newBufferWithLength:width*height*2ull*8ull options:MTLResourceStorageModeShared],ob=[dev newBufferWithLength:oa.length options:MTLResourceStorageModeShared],lane=[dev newBufferWithLength:256 options:MTLResourceStorageModeShared];
 if(!state||!s||!a||!b||!ssview||!aview||!bview||!ca||!cbf||!oa||!ob||!lane)return 1;
 auto pass=[&](id<MTLTexture> t, bool load){auto* p=[MTLRenderPassDescriptor renderPassDescriptor];p.depthAttachment.texture=t;p.stencilAttachment.texture=t;p.depthAttachment.loadAction=load?MTLLoadActionLoad:MTLLoadActionClear;p.stencilAttachment.loadAction=load?MTLLoadActionLoad:MTLLoadActionClear;p.depthAttachment.clearDepth=0.25;p.stencilAttachment.clearStencil=91;p.depthAttachment.storeAction=MTLStoreActionStore;p.stencilAttachment.storeAction=MTLStoreActionStore;MTLSamplePosition positions[2]={{0.75f,0.25f},{0.25f,0.75f}};if(dev.areProgrammableSamplePositionsSupported)[p setSamplePositions:positions count:2];return p;};
 auto read=[&](id<MTLCommandBuffer> cb,id<MTLTexture> t,id<MTLTexture> st,id<MTLBuffer> out){id<MTLComputeCommandEncoder> e=[cb computeCommandEncoder];[e setComputePipelineState:inspect];[e setTexture:t atIndex:0];[e setTexture:st atIndex:1];[e setBuffer:out offset:0 atIndex:0];[e dispatchThreads:MTLSizeMake(width,height,2) threadsPerThreadgroup:MTLSizeMake(16,4,1)];[e endEncoding];};
 for(uint32_t sb:{720u,736u})for(uint32_t test:{0u,1u,2u}){
 const bool mixed=test==2u;
 const uint32_t db=sb==720u?736u:720u,clip=test==1u?3u:0u;
 // Actual captured selection ranges: 736→720 [736,1152) suffix of
 // [720,1152), and 720→736 [808,1152) suffix of [736,1152).
 const uint32_t first=mixed?(sb==720u?808u:736u):736u+clip;
 const uint32_t end=mixed?1152u:768u-clip, mat_first=mixed?db:first;
 const uint32_t clear_word=sb==720u?0xffffff5bu:0x000000abu;
 uint32_t sph[]={sb,8u,1u,1u,0u,words},dph[]={db,8u,1u,1u,0u,words},range[]={first,end},mat_range[]={mat_first,end},params[]={sb,3u,db,3u,first,end},zero=0;
 std::memset(ca.contents,0xa7,ca.length);std::memset(cbf.contents,0xa7,cbf.length);
 // Incumbent has physically published its uniform clear. Fused prefix
 // keeps the corresponding raw canonical words deliberately unpublished.
 for(uint32_t w=mat_first*tile_words;w<first*tile_words;++w)((uint32_t*)ca.contents)[w]=clear_word;
 id<MTLCommandBuffer> cb=[queue commandBuffer];
 id<MTLRenderCommandEncoder> re=[cb renderCommandEncoderWithDescriptor:pass(s,false)];[re setRenderPipelineState:random];[re setDepthStencilState:state];[re setStencilReferenceValue:0];[re drawPrimitives:MTLPrimitiveTypeTriangle vertexStart:0 vertexCount:3];[re endEncoding];
 [[cb renderCommandEncoderWithDescriptor:pass(a,false)]endEncoding];[[cb renderCommandEncoderWithDescriptor:pass(b,false)]endEncoding];
 id<MTLComputeCommandEncoder> ce=[cb computeCommandEncoder];[ce setComputePipelineState:pack];[ce setTexture:s atIndex:0];[ce setTexture:ssview atIndex:1];[ce setBuffer:ca offset:0 atIndex:0];[ce setBytes:sph length:sizeof(sph) atIndex:1];[ce setBytes:range length:sizeof(range) atIndex:2];[ce setBytes:&zero length:4 atIndex:3];[ce setBuffer:lane offset:0 atIndex:4];[ce setBytes:&zero length:4 atIndex:5];[ce dispatchThreads:MTLSizeMake(width,height,1) threadsPerThreadgroup:MTLSizeMake(16,4,1)];[ce endEncoding];
 const NSUInteger top=(first-db)/8u*24u,mat_top=(mat_first-db)/8u*24u,bottom=(end-db+7u)/8u*24u;
 re=[cb renderCommandEncoderWithDescriptor:pass(a,true)];[re setRenderPipelineState:generic];[re setDepthStencilState:state];[re setStencilReferenceValue:0];[re setScissorRect:MTLScissorRect{0,mat_top,width,bottom-mat_top}];[re setFragmentBuffer:ca offset:0 atIndex:0];[re setFragmentBytes:dph length:sizeof(dph) atIndex:1];[re setFragmentBytes:mat_range length:sizeof(mat_range) atIndex:2];[re setFragmentBytes:&zero length:4 atIndex:3];[re setFragmentBuffer:lane offset:0 atIndex:4];[re drawPrimitives:MTLPrimitiveTypeTriangle vertexStart:0 vertexCount:3];[re endEncoding];
 MTLRenderPassDescriptor* fused_pass=pass(b,true);
 if(mat_first==db&&end==db+height/24u*8u){fused_pass.depthAttachment.loadAction=MTLLoadActionDontCare;fused_pass.stencilAttachment.loadAction=MTLLoadActionDontCare;}
 re=[cb renderCommandEncoderWithDescriptor:fused_pass];
 if(mixed){float dep=(clear_word>>8)?1.0f:0.0f;[re setRenderPipelineState:uniform];[re setDepthStencilState:state];[re setStencilReferenceValue:clear_word&255u];[re setVertexBytes:&dep length:4 atIndex:0];[re setScissorRect:MTLScissorRect{0,mat_top,width,top-mat_top}];[re drawPrimitives:MTLPrimitiveTypeTriangle vertexStart:0 vertexCount:3];}
 [re setRenderPipelineState:fused];[re setDepthStencilState:state];[re setStencilReferenceValue:0];[re setScissorRect:MTLScissorRect{0,top,width,bottom-top}];[re setFragmentTexture:s atIndex:0];[re setFragmentTexture:ssview atIndex:1];[re setFragmentBuffer:cbf offset:0 atIndex:0];[re setFragmentBytes:params length:sizeof(params) atIndex:1];[re drawPrimitives:MTLPrimitiveTypeTriangle vertexStart:0 vertexCount:3];[re endEncoding];
 read(cb,a,aview,oa);read(cb,b,bview,ob);[cb commit];[cb waitUntilCompleted];
 if(cb.status!=MTLCommandBufferStatusCompleted){fprintf(stderr,"%s\n",cb.error.localizedDescription.UTF8String);return 1;}
 auto* ac=(const uint32_t*)ca.contents;auto* bc=(const uint32_t*)cbf.contents;auto* ad=(const uint32_t*)oa.contents;auto* bd=(const uint32_t*)ob.contents;
 size_t bad_raw=0,bad_ds=0,bad_guard=0,changed=0;
 for(uint32_t i=0;i<words;++i){if(i<mat_first*tile_words||i>=first*tile_words)bad_raw+=ac[i]!=bc[i];if(i<first*tile_words||i>=end*tile_words)bad_guard+=bc[i]!=0xa7a7a7a7u;else changed+=bc[i]!=0xa7a7a7a7u;}
 for(uint32_t y=0;y<height;++y)for(uint32_t x=0;x<width;++x)for(uint32_t sm=0;sm<2;++sm){size_t i=((y*width+x)*2u+sm)*2u;bad_ds+=(ad[i]!=bd[i])||(ad[i+1]!=bd[i+1]);const uint32_t tile=db+(y/24u)*8u+x/240u;if(tile<mat_first||tile>=end)bad_guard+=(bd[i]!=0x3e800000u)||(bd[i+1]!=91u);}
 printf("2x %u->%u [%u,%u) prefix=%u: %zu raw, %zu depth/stencil, %zu guard mismatches, %zu changed canonical words\n",sb,db,first,end,first-mat_first,bad_raw,bad_ds,bad_guard,changed);
 if(bad_raw||bad_ds||bad_guard||changed<(end-first)*tile_words-4)return 1;
 }
 return 0;
}}
