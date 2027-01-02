// Isolated runtime proof; no project/game state.
// clang++ -std=c++17 -fobjc-arc -framework Foundation -framework Metal \
//   -Iout/sdk-source/rexglue-sdk/include tests/macos/in_pass_resolve_gpu.mm \
//   -o /tmp/in-pass-resolve-gpu
// Run only on a coordinated idle Apple GPU; returns 77 if unsupported.
#import <Foundation/Foundation.h>
#import <Metal/Metal.h>
#include <rex/graphics/metal/metal_edram_msl.h>
#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <rex/graphics/metal/metal_in_pass_resolve_msl.h>

static const char* kTile=R"MSL(#include <metal_imageblocks>
struct TileColor { float4 value [[color(0)]]; };
kernel void proto_tile_resolve(imageblock<TileColor,imageblock_layout_implicit> image,
    ushort2 local [[thread_position_in_threadgroup]],
    ushort2 group [[threadgroup_position_in_grid]],
    ushort2 threads [[threads_per_threadgroup]],
    device uchar* guest [[buffer(0)]],
    constant CanonicalResolveParams& p [[buffer(1)]],
    constant XeResolveForward& f [[buffer(2)]],
    texture2d_array<float,access::write> snap [[texture(0)]],
    texture2d<float,access::write> forward [[texture(1)]]) {
  uint2 host=uint2(group)*uint2(threads)+uint2(local);
  uint2 scale=xe_resolution_scale();
  uint2 texel=host/scale;
  if (texel.x >= p.width || texel.y >= p.height) return;
  float4 color=image.read(local).value;
  snap.write(color.bgra,host,0u);
  if (all(host % scale == (scale>>1u))) {
    uint off=xe_tiled2d_offset(texel.x,texel.y,p.dest_pitch_aligned,1u);
    if (!p.dest_extent_bytes || off+2u<=p.dest_extent_bytes) {
      float4 value=xe_resolve_color_finish(
          xe_unpack_color32(xe_pack_color32_working(color,0u),p.color_format),p);
      xe_resolve_store_565_fwd(forward,f,guest,p.dest_base+off,texel,value,p);
    }
  }
}
)MSL";
int main() {
 @autoreleasepool {
  id<MTLDevice> dev=MTLCreateSystemDefaultDevice();
  if (!dev || ![dev supportsFamily:MTLGPUFamilyApple1]) return 77;
  id<MTLCommandQueue> queue=[dev newCommandQueue];
  NSError* err=nil;
  NSString* code=[@"#define XE_EDRAM_TILE_WIDTH_SAMPLES 240u\n#define XE_EDRAM_TILE_HEIGHT_SAMPLES 48u\n"
      stringByAppendingString:[NSString stringWithUTF8String:rex::graphics::metal::kEdramMsl]];
  code=[code stringByAppendingString:[NSString stringWithUTF8String:rex::graphics::metal::kInPassResolveMsl]];
  code=[code stringByAppendingString:[NSString stringWithUTF8String:kTile]];
  id<MTLLibrary> lib=[dev newLibraryWithSource:code options:nil error:&err];
  if(!lib){fprintf(stderr,"MSL compile: %s\n",err.localizedDescription.UTF8String);return 1;}
  auto compute=[&](NSString* name)->id<MTLComputePipelineState>{
    auto p=[dev newComputePipelineStateWithFunction:[lib newFunctionWithName:name] error:&err];
    if(!p) fprintf(stderr,"compute %s: %s\n",name.UTF8String,err.localizedDescription.UTF8String);
    return p;
  };
  auto render=[&](NSString* name,uint32_t mode,bool blend,bool no_write=false)->id<MTLRenderPipelineState>{
    MTLRenderPipelineDescriptor* d=[MTLRenderPipelineDescriptor new];
    d.vertexFunction=[lib newFunctionWithName:@"proto_vs"];
    d.fragmentFunction=[lib newFunctionWithName:name];
    d.colorAttachments[0].pixelFormat=MTLPixelFormatRGBA8Unorm;
    if(mode) d.depthAttachmentPixelFormat=MTLPixelFormatDepth32Float_Stencil8;
    if(mode==2) d.stencilAttachmentPixelFormat=MTLPixelFormatDepth32Float_Stencil8;
    if(no_write)d.colorAttachments[0].writeMask=MTLColorWriteMaskNone;
    if(blend){
      d.colorAttachments[0].blendingEnabled=YES;
      d.colorAttachments[0].sourceRGBBlendFactor=MTLBlendFactorSourceAlpha;
      d.colorAttachments[0].destinationRGBBlendFactor=MTLBlendFactorOneMinusSourceAlpha;
      d.colorAttachments[0].sourceAlphaBlendFactor=MTLBlendFactorSourceAlpha;
      d.colorAttachments[0].destinationAlphaBlendFactor=MTLBlendFactorOneMinusSourceAlpha;
    }
    auto p=[dev newRenderPipelineStateWithDescriptor:d error:&err];
    if(!p) fprintf(stderr,"render %s: %s\n",name.UTF8String,err.localizedDescription.UTF8String);
    return p;
  };
  auto strip=compute(@"resolve_rgba8_strip");
  auto pack=compute(@"resolve_direct_color_packed_fwd_565_1x");
  if(!strip||!pack) return 1;
  constexpr uint32_t w=512,h=512,sw=3*w,sh=3*h,srcw=1680,srch=1584;
  constexpr uint32_t base=4096,extent=w*h*2,bytes=base+extent+4096;
  auto texture=[&](MTLPixelFormat fmt,NSUInteger tw,NSUInteger th,bool array,
                   MTLTextureUsage usage)->id<MTLTexture>{
    MTLTextureDescriptor* d=[MTLTextureDescriptor texture2DDescriptorWithPixelFormat:fmt width:tw height:th mipmapped:NO];
    d.storageMode=MTLStorageModePrivate;d.usage=usage;
    if(array){d.textureType=MTLTextureType2DArray;d.arrayLength=1;}
    return [dev newTextureWithDescriptor:d];
  };
  auto buffer=[&](size_t n)->id<MTLBuffer>{
    auto b=[dev newBufferWithLength:n options:MTLResourceStorageModeShared];
    if(b)memset(b.contents,0xA5,n);return b;
  };
  // One pair for each resolve and fetch endian, including asymmetric cases.
  for(bool no_write:{true})for(uint32_t mode:{0u,1u,2u}) {
    auto pattern=render(@"proto_pattern",mode,false), blended=render(@"proto_pattern",mode,true);
    auto epilogue=render(@"proto_resolve",mode,false,no_write);
    MTLTileRenderPipelineDescriptor* td=[MTLTileRenderPipelineDescriptor new];
    td.tileFunction=[lib newFunctionWithName:@"proto_tile_resolve"];
    td.colorAttachments[0].pixelFormat=MTLPixelFormatRGBA8Unorm;
    td.rasterSampleCount=1;td.threadgroupSizeMatchesTileSize=YES;
    id<MTLRenderPipelineState> tile=[dev newRenderPipelineStateWithTileDescriptor:td options:0 reflection:nil error:&err];
    if(!pattern||!blended||!tile){fprintf(stderr,"tile PSO: %s\n",err.localizedDescription.UTF8String);return 1;}
    MTLDepthStencilDescriptor* pd=[MTLDepthStencilDescriptor new];
    pd.depthCompareFunction=MTLCompareFunctionAlways;pd.depthWriteEnabled=YES;
    if(mode==2){
      MTLStencilDescriptor* sd=[MTLStencilDescriptor new];
      sd.stencilCompareFunction=MTLCompareFunctionAlways;
      sd.depthStencilPassOperation=MTLStencilOperationReplace;
      pd.frontFaceStencil=sd;pd.backFaceStencil=sd;
    }
    auto writer=[dev newDepthStencilStateWithDescriptor:pd];
    pd=[MTLDepthStencilDescriptor new];
    pd.depthCompareFunction=MTLCompareFunctionAlways;pd.depthWriteEnabled=NO;
    auto disabled=[dev newDepthStencilStateWithDescriptor:pd];
    if(!writer||!disabled)return 1;
    for(uint32_t endian:{0u,1u})for(uint32_t fe:{0u,1u}) @autoreleasepool {
    id<MTLTexture> src[2],snap[2],fwd[2],ds[2];id<MTLBuffer> guest[2],rs[2],rf[2],ra[2],rd[2],rst[2];
    NSUInteger ps=(sw*4+255)&~255u, pf=(w*2+255)&~255u, pa=(srcw*4+255)&~255u, pst=(srcw+255)&~255u;
    for(int i=0;i<2;++i){
      src[i]=texture(MTLPixelFormatRGBA8Unorm,srcw,srch,false,MTLTextureUsageRenderTarget|MTLTextureUsageShaderRead);
      snap[i]=texture(MTLPixelFormatRGBA8Unorm,sw,sh,true,MTLTextureUsageShaderWrite|MTLTextureUsageShaderRead);
      fwd[i]=texture(MTLPixelFormatB5G6R5Unorm,w,h,false,MTLTextureUsageShaderWrite|MTLTextureUsageShaderRead);
      guest[i]=buffer(bytes);rs[i]=buffer(ps*sh);rf[i]=buffer(pf*h);ra[i]=buffer(pa*srch);
      if(mode){
        ds[i]=texture(MTLPixelFormatDepth32Float_Stencil8,srcw,srch,false,MTLTextureUsageRenderTarget|MTLTextureUsageShaderRead);
        rd[i]=buffer(pa*srch);
        if(mode==2)rst[i]=buffer(pst*srch);
      }
      if(!src[i]||!snap[i]||!fwd[i]||!guest[i]||!rs[i]||!rf[i]||!ra[i]||
          (mode&&(!ds[i]||!rd[i]))||(mode==2&&!rst[i]))return 77;
    }
    uint32_t p[28]={};
    p[10]=0;p[11]=1;float exp=1;memcpy(&p[13],&exp,4);
    p[14]=w;p[15]=h;p[16]=4;p[17]=1;p[18]=endian;
    p[20]=1;p[21]=base;p[22]=w;p[25]=extent;
    // The layout mirrors production XeResolveForward.
    uint32_t f[4]={4,fe,w,h}; uint32_t fv[5]={f[0],f[1],f[2],f[3],0};
    uint32_t zero[4]={},rt_fmt=0,seed=0xABC0123,after=0x9A83B4C;
    auto cb=[queue commandBuffer];
    auto begin=[&](int i,MTLLoadAction load){
      auto d=[MTLRenderPassDescriptor renderPassDescriptor];
      d.colorAttachments[0].texture=src[i];d.colorAttachments[0].loadAction=load;
      d.colorAttachments[0].storeAction=MTLStoreActionStore;
      d.colorAttachments[0].clearColor=MTLClearColorMake(.1,.2,.3,.4);
      if(mode){
        d.depthAttachment.texture=ds[i];d.depthAttachment.loadAction=load;
        d.depthAttachment.storeAction=MTLStoreActionStore;d.depthAttachment.clearDepth=0.9;
      }
      if(mode==2){
        d.stencilAttachment.texture=ds[i];d.stencilAttachment.loadAction=load;
        d.stencilAttachment.storeAction=MTLStoreActionStore;d.stencilAttachment.clearStencil=0x53;
      }
      if(i==1){d.tileWidth=16;d.tileHeight=16;}
      return [cb renderCommandEncoderWithDescriptor:d];
    };
    auto draw=[&](id<MTLRenderCommandEncoder> e,uint32_t val,MTLScissorRect sc,
                  bool blend,double z,uint32_t stencil){
      [e setRenderPipelineState:blend?blended:pattern];[e setFragmentBytes:&val length:4 atIndex:0];
      if(mode)[e setDepthStencilState:writer];
      if(mode==2)[e setStencilReferenceValue:stencil];
      [e setViewport:MTLViewport{0,0,srcw,srch,z,1}];[e setScissorRect:sc];
      [e drawPrimitives:MTLPrimitiveTypeTriangle vertexStart:0 vertexCount:3];
    };
    // Reference: close after producer, production compute resolve both paths,
    // reopen on same attachment for a later overwrite.
    auto a=begin(0,MTLLoadActionClear);
    draw(a,seed,MTLScissorRect{0,0,srcw,srch},false,.21,0x11);
    draw(a,seed^0x7654321u,MTLScissorRect{1,2,1400,1255},true,.63,0xE7);
    [a endEncoding];
    auto b=[cb computeCommandEncoder];[b setComputePipelineState:strip];
    [b setTexture:snap[0] atIndex:0];[b setTexture:src[0] atIndex:1];
    [b setBytes:zero length:sizeof(zero) atIndex:0];
    [b dispatchThreads:MTLSizeMake(sw,sh,1) threadsPerThreadgroup:MTLSizeMake(16,8,1)];
    [b endEncoding];
    b=[cb computeCommandEncoder];[b setComputePipelineState:pack];
    [b setTexture:src[0] atIndex:0];[b setBuffer:guest[0] offset:0 atIndex:1];
    [b setBytes:p length:sizeof(p) atIndex:2];[b setBytes:&rt_fmt length:4 atIndex:3];
    [b setBytes:fv length:sizeof(fv) atIndex:5];[b setTexture:fwd[0] atIndex:2];
    [b dispatchThreads:MTLSizeMake(w,h,1) threadsPerThreadgroup:MTLSizeMake(16,8,1)];
    [b endEncoding];
    a=begin(0,MTLLoadActionLoad);
    draw(a,after,MTLScissorRect{128,256,720,789},true,.48,0x9A);[a endEncoding];
    // Candidate: exactly same render draw order, one pass, no intermediate
    // texture store/read. No GPU consumer of packet outputs until end.
    a=begin(1,MTLLoadActionClear);
    draw(a,seed,MTLScissorRect{0,0,srcw,srch},false,.21,0x11);
    draw(a,seed^0x7654321u,MTLScissorRect{1,2,1400,1255},true,.63,0xE7);
    [a setRenderPipelineState:tile];
    [a setTileBuffer:guest[1] offset:0 atIndex:0];[a setTileBytes:p length:sizeof(p) atIndex:1];
    [a setTileBytes:fv length:sizeof(fv) atIndex:2];
    [a setTileTexture:snap[1] atIndex:0];[a setTileTexture:fwd[1] atIndex:1];
    [a dispatchThreadsPerTile:MTLSizeMake(a.tileWidth,a.tileHeight,1)];
    draw(a,after,MTLScissorRect{128,256,720,789},true,.48,0x9A);[a endEncoding];
    auto blit=[cb blitCommandEncoder];
    auto read=[&](id<MTLTexture> t,id<MTLBuffer> o,NSUInteger tw,NSUInteger th,NSUInteger pitch){
      [blit copyFromTexture:t sourceSlice:0 sourceLevel:0 sourceOrigin:MTLOriginMake(0,0,0)
        sourceSize:MTLSizeMake(tw,th,1) toBuffer:o destinationOffset:0
        destinationBytesPerRow:pitch destinationBytesPerImage:pitch*th];
    };
    for(int i=0;i<2;++i){
      read(snap[i],rs[i],sw,sh,ps);read(fwd[i],rf[i],w,h,pf);read(src[i],ra[i],srcw,srch,pa);
      if(mode)[blit copyFromTexture:ds[i] sourceSlice:0 sourceLevel:0 sourceOrigin:MTLOriginMake(0,0,0)
        sourceSize:MTLSizeMake(srcw,srch,1) toBuffer:rd[i] destinationOffset:0
        destinationBytesPerRow:pa destinationBytesPerImage:pa*srch options:MTLBlitOptionDepthFromDepthStencil];
      if(mode==2)[blit copyFromTexture:ds[i] sourceSlice:0 sourceLevel:0 sourceOrigin:MTLOriginMake(0,0,0)
        sourceSize:MTLSizeMake(srcw,srch,1) toBuffer:rst[i] destinationOffset:0
        destinationBytesPerRow:pst destinationBytesPerImage:pst*srch options:MTLBlitOptionStencilFromDepthStencil];
    }
    [blit endEncoding];[cb commit];[cb waitUntilCompleted];
    if(cb.status!=MTLCommandBufferStatusCompleted){fprintf(stderr,"GPU fault: %s\n",cb.error.localizedDescription.UTF8String);return 1;}
    auto compare=[&](id<MTLBuffer> a,id<MTLBuffer> b,size_t n){
      const auto* x=static_cast<const uint8_t*>(a.contents);
      const auto* y=static_cast<const uint8_t*>(b.contents);
      size_t bad=0;for(size_t i=0;i<n;++i)bad+=x[i]!=y[i];return bad;
    };
    size_t g=compare(guest[0],guest[1],bytes),s=compare(rs[0],rs[1],ps*sh);
    size_t fw=compare(rf[0],rf[1],pf*h),att=compare(ra[0],ra[1],pa*srch);
    const uint8_t* out=static_cast<const uint8_t*>(guest[1].contents);
    size_t changed=0,guard=0;
    for(size_t i=0;i<bytes;++i) {
      if(i>=base && i<base+extent)changed+=out[i]!=0xA5;
      else guard+=out[i]!=0xA5;
    }
    size_t depth=mode?compare(rd[0],rd[1],pa*srch):0;
    size_t stencil=mode==2?compare(rst[0],rst[1],pst*srch):0;
    printf("no_write=%d mode=%u resolve endian=%u fetch endian=%u: guest=%zu snapshot=%zu forward=%zu attachment=%zu depth=%zu stencil=%zu guard=%zu changed=%zu\n",no_write,mode,endian,fe,g,s,fw,att,depth,stencil,guard,changed);
    if(g||s||fw||att||depth||stencil||guard||!changed)return 1;
    }
  }
  puts("in-pass framebuffer fetch parity: PASS (consumer after end only)");
 }
}
