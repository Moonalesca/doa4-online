// Compare the production specialized EDRAM pack kernels with the generic
// color kernel and CPU depth/stencil words, including untouched tile guards.
// clang++ -std=c++17 -fobjc-arc -framework Foundation -framework Metal \\
//   -Iout/sdk-source/rexglue-sdk/include tests/macos/fast_tile_pack_gpu.mm ...
#import <Foundation/Foundation.h>
#import <Metal/Metal.h>
#include <rex/graphics/metal/metal_edram_msl.h>
#include <cassert>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <vector>

int main() {
  @autoreleasepool {
    id<MTLDevice> dev = MTLCreateSystemDefaultDevice();
    if (!dev) return 77;
    id<MTLCommandQueue> queue = [dev newCommandQueue];
    NSError* err = nil;
    NSString* src = [@"#define XE_EDRAM_TILE_WIDTH_SAMPLES 240u\n#define XE_EDRAM_TILE_HEIGHT_SAMPLES 48u\n"
      stringByAppendingString:[NSString stringWithUTF8String:rex::graphics::metal::kEdramMsl]];
    id<MTLLibrary> lib = [dev newLibraryWithSource:src options:nil error:&err];
    if (!lib) { fprintf(stderr,"%s\n",err.localizedDescription.UTF8String); return 1; }
    auto pipeline = [&](NSString* name) {
      id<MTLComputePipelineState> p = [dev newComputePipelineStateWithFunction:[lib newFunctionWithName:name] error:nil];
      assert(p); return p;
    };
    auto fast_color = pipeline(@"fast_tile_pack_rgba8");
    auto fast_depth = pipeline(@"fast_tile_pack_d24s8");
    auto generic = pipeline(@"pack_color_range");
    constexpr unsigned w=1920,h=144,base=3,pitch=8,start=9,end=21,tiles=40,tile_words=240*48;
    constexpr size_t bytes=tiles*tile_words*sizeof(uint32_t);
    auto* td = [MTLTextureDescriptor texture2DDescriptorWithPixelFormat:MTLPixelFormatRGBA8Unorm width:w height:h mipmapped:NO];
    td.storageMode=MTLStorageModeShared; td.usage=MTLTextureUsageShaderRead;
    id<MTLTexture> color=[dev newTextureWithDescriptor:td];
    std::vector<uint32_t> pixels(w*h);
    uint32_t rng=0x2359147;
    for(auto& pixel:pixels){rng ^= rng<<13; rng ^= rng>>17; rng ^= rng<<5; pixel=rng;}
    [color replaceRegion:MTLRegionMake2D(0,0,w,h) mipmapLevel:0 withBytes:pixels.data() bytesPerRow:w*4];
    auto make_buffer = [&]() {
      id<MTLBuffer> b = [dev newBufferWithLength:bytes options:MTLResourceStorageModeShared];
      memset(b.contents,0xA5,bytes); return b;
    };
    id<MTLBuffer> reference=make_buffer(), packed=make_buffer(), dep=make_buffer();
    td=[MTLTextureDescriptor texture2DDescriptorWithPixelFormat:MTLPixelFormatDepth32Float_Stencil8 width:w height:h mipmapped:NO];
    td.storageMode=MTLStorageModePrivate;
    td.usage=MTLTextureUsageRenderTarget|MTLTextureUsageShaderRead|MTLTextureUsagePixelFormatView;
    id<MTLTexture> depth=[dev newTextureWithDescriptor:td];
    id<MTLTexture> stencil=[depth newTextureViewWithPixelFormat:MTLPixelFormatX32_Stencil8];
    assert(color&&depth&&stencil);
    const uint32_t fast_params[3]={base,3,start};
    id<MTLCommandBuffer> cb=[queue commandBuffer];
    auto fast = [&](id<MTLComputePipelineState> p,id<MTLTexture> tex,id<MTLTexture> sten,id<MTLBuffer> buf) {
      id<MTLComputeCommandEncoder> e=[cb computeCommandEncoder];
      [e setComputePipelineState:p];[e setTexture:tex atIndex:0];
      if(sten) [e setTexture:sten atIndex:1];
      [e setBuffer:buf offset:0 atIndex:0];[e setBytes:fast_params length:sizeof(fast_params) atIndex:1];
      [e dispatchThreadgroups:MTLSizeMake(15,6,end-start) threadsPerThreadgroup:MTLSizeMake(16,8,1)];
      [e endEncoding];
    };
    fast(fast_color,color,nil,packed);
    id<MTLComputeCommandEncoder> ge=[cb computeCommandEncoder];
    const uint32_t sp[6]={base,pitch,0,0,0,tiles*tile_words},range[2]={start,end},zero=0;
    [ge setComputePipelineState:generic];[ge setTexture:color atIndex:0];[ge setBuffer:reference offset:0 atIndex:0];
    [ge setBytes:sp length:sizeof(sp) atIndex:1];[ge setBytes:&zero length:4 atIndex:2];
    [ge setBytes:range length:sizeof(range) atIndex:3];[ge setBytes:&zero length:4 atIndex:7];
    [ge dispatchThreads:MTLSizeMake(w,h,1) threadsPerThreadgroup:MTLSizeMake(16,8,1)];[ge endEncoding];
    auto* pass=[MTLRenderPassDescriptor renderPassDescriptor];
    pass.depthAttachment.texture=depth;pass.depthAttachment.loadAction=MTLLoadActionClear;
    pass.depthAttachment.clearDepth=0.25;pass.depthAttachment.storeAction=MTLStoreActionStore;
    pass.stencilAttachment.texture=depth;pass.stencilAttachment.loadAction=MTLLoadActionClear;
    pass.stencilAttachment.clearStencil=0x12;pass.stencilAttachment.storeAction=MTLStoreActionStore;
    [[cb renderCommandEncoderWithDescriptor:pass] endEncoding];
    // Distinct stencil/depth values in a rectangle crossing each tile's 120px
    // depth-swapped half. The second half and untouched guards must survive.
    pass.depthAttachment.loadAction=MTLLoadActionLoad;
    pass.stencilAttachment.loadAction=MTLLoadActionLoad;
    auto* pd=[[MTLRenderPipelineDescriptor alloc] init];
    pd.vertexFunction=[lib newFunctionWithName:@"xe_color_vs"];
    pd.depthAttachmentPixelFormat=depth.pixelFormat;pd.stencilAttachmentPixelFormat=depth.pixelFormat;
    id<MTLRenderPipelineState> rp=[dev newRenderPipelineStateWithDescriptor:pd error:&err];
    assert(rp);
    auto* ds=[[MTLDepthStencilDescriptor alloc] init];ds.depthCompareFunction=MTLCompareFunctionAlways;ds.depthWriteEnabled=YES;
    auto* st=[[MTLStencilDescriptor alloc] init];st.stencilCompareFunction=MTLCompareFunctionAlways;
    st.depthStencilPassOperation=MTLStencilOperationReplace;st.writeMask=0xFF;ds.frontFaceStencil=st;ds.backFaceStencil=st;
    id<MTLRenderCommandEncoder> re=[cb renderCommandEncoderWithDescriptor:pass];
    [re setRenderPipelineState:rp];[re setDepthStencilState:[dev newDepthStencilStateWithDescriptor:ds]];
    [re setViewport:MTLViewport{0,0,w,h,1,1}];[re setStencilReferenceValue:91];
    [re setScissorRect:MTLScissorRect{140,35,980,64}];
    [re drawPrimitives:MTLPrimitiveTypeTriangle vertexStart:0 vertexCount:3];[re endEncoding];
    fast(fast_depth,depth,stencil,dep);
    // Fused pack+alias materialization, with a different pitch and base.
    constexpr unsigned aw=3840,ah=96,abase=1,apitch=16;
    std::vector<uint32_t> alias_init(aw*ah,0xB6B6B6B6u), alias_expected=alias_init;
    for(unsigned tile=start;tile<end;++tile)
      for(unsigned y=0;y<48;++y) for(unsigned x=0;x<240;++x) {
        unsigned sr=tile-base,dr=tile-abase;
        alias_expected[((dr/apitch)*48+y)*aw+(dr%apitch)*240+x]=
            pixels[((sr/pitch)*48+y)*w+(sr%pitch)*240+x];
      }
    auto alias_texture=[&](bool writable){
      auto* d=[MTLTextureDescriptor texture2DDescriptorWithPixelFormat:MTLPixelFormatRGBA8Unorm width:aw height:ah mipmapped:NO];
      d.storageMode=MTLStorageModeShared;
      d.usage=MTLTextureUsageRenderTarget|MTLTextureUsageShaderRead|
          (writable?MTLTextureUsageShaderWrite:MTLTextureUsageUnknown);
      id<MTLTexture> t=[dev newTextureWithDescriptor:d];
      [t replaceRegion:MTLRegionMake2D(0,0,aw,ah) mipmapLevel:0 withBytes:alias_init.data() bytesPerRow:aw*4];
      return t;
    };
    id<MTLTexture> alias_c=alias_texture(true),alias_r=alias_texture(false);
    id<MTLBuffer> alias_cb=make_buffer(),alias_rb=make_buffer();
    const uint32_t alias_params[6]={base,3,abase,4,start,end};
    id<MTLComputeCommandEncoder> ce=[cb computeCommandEncoder];
    [ce setComputePipelineState:pipeline(@"fused_rgba8_alias")];
    [ce setTexture:color atIndex:0];[ce setTexture:alias_c atIndex:1];
    [ce setBuffer:alias_cb offset:0 atIndex:0];[ce setBytes:alias_params length:sizeof(alias_params) atIndex:1];
    [ce dispatchThreadgroups:MTLSizeMake(15,6,end-start) threadsPerThreadgroup:MTLSizeMake(16,8,1)];[ce endEncoding];
    auto* cp=[[MTLRenderPipelineDescriptor alloc] init];
    cp.vertexFunction=[lib newFunctionWithName:@"xe_color_vs"];
    cp.fragmentFunction=[lib newFunctionWithName:@"fused_rgba8_alias_fs"];
    cp.colorAttachments[0].pixelFormat=MTLPixelFormatRGBA8Unorm;
    id<MTLRenderPipelineState> alias_ps=[dev newRenderPipelineStateWithDescriptor:cp error:&err];
    if(!alias_ps){fprintf(stderr,"%s\n",err.localizedDescription.UTF8String);return 1;}
    auto* alias_pass=[MTLRenderPassDescriptor renderPassDescriptor];
    alias_pass.colorAttachments[0].texture=alias_r;
    alias_pass.colorAttachments[0].loadAction=MTLLoadActionLoad;
    alias_pass.colorAttachments[0].storeAction=MTLStoreActionStore;
    id<MTLRenderCommandEncoder> ar=[cb renderCommandEncoderWithDescriptor:alias_pass];
    [ar setRenderPipelineState:alias_ps];[ar setFragmentTexture:color atIndex:0];
    [ar setFragmentBuffer:alias_rb offset:0 atIndex:0];[ar setFragmentBytes:alias_params length:sizeof(alias_params) atIndex:1];
    [ar drawPrimitives:MTLPrimitiveTypeTriangle vertexStart:0 vertexCount:3];[ar endEncoding];
    // The depth alias emits both quantized D24 and exact stencil, while the
    // canonical address uses the inverse half-tile swizzle.
    auto* ad=[MTLTextureDescriptor texture2DDescriptorWithPixelFormat:MTLPixelFormatDepth32Float_Stencil8 width:aw height:ah mipmapped:NO];
    ad.storageMode=MTLStorageModePrivate;
    ad.usage=MTLTextureUsageRenderTarget|MTLTextureUsageShaderRead|MTLTextureUsagePixelFormatView;
    id<MTLTexture> alias_d=[dev newTextureWithDescriptor:ad];
    id<MTLTexture> alias_s=[alias_d newTextureViewWithPixelFormat:MTLPixelFormatX32_Stencil8];
    id<MTLBuffer> alias_db=make_buffer(),alias_read=make_buffer();
    auto* dp=[MTLRenderPipelineDescriptor new];
    dp.vertexFunction=[lib newFunctionWithName:@"xe_depth_vs"];
    dp.fragmentFunction=[lib newFunctionWithName:@"fused_d24s8_alias_fs"];
    dp.depthAttachmentPixelFormat=alias_d.pixelFormat;
    dp.stencilAttachmentPixelFormat=alias_d.pixelFormat;
    id<MTLRenderPipelineState> alias_depth_ps=[dev newRenderPipelineStateWithDescriptor:dp error:&err];
    if(!alias_depth_ps){fprintf(stderr,"%s\n",err.localizedDescription.UTF8String);return 1;}
    auto* ap=[MTLRenderPassDescriptor renderPassDescriptor];
    ap.depthAttachment.texture=alias_d;ap.depthAttachment.loadAction=MTLLoadActionClear;
    ap.depthAttachment.clearDepth=0.5;ap.depthAttachment.storeAction=MTLStoreActionStore;
    ap.stencilAttachment.texture=alias_d;ap.stencilAttachment.loadAction=MTLLoadActionClear;
    ap.stencilAttachment.clearStencil=13;ap.stencilAttachment.storeAction=MTLStoreActionStore;
    [[cb renderCommandEncoderWithDescriptor:ap] endEncoding];
    ap.depthAttachment.loadAction=MTLLoadActionLoad;ap.stencilAttachment.loadAction=MTLLoadActionLoad;
    id<MTLRenderCommandEncoder> de=[cb renderCommandEncoderWithDescriptor:ap];
    [de setRenderPipelineState:alias_depth_ps];
    [de setDepthStencilState:[dev newDepthStencilStateWithDescriptor:ds]];
    [de setStencilReferenceValue:0];
    [de setFragmentTexture:depth atIndex:0];[de setFragmentTexture:stencil atIndex:1];
    [de setFragmentBuffer:alias_db offset:0 atIndex:0];[de setFragmentBytes:alias_params length:sizeof(alias_params) atIndex:1];
    [de drawPrimitives:MTLPrimitiveTypeTriangle vertexStart:0 vertexCount:3];[de endEncoding];
    const uint32_t dest_params[3]={abase,4,abase};
    id<MTLComputeCommandEncoder> read=[cb computeCommandEncoder];
    [read setComputePipelineState:fast_depth];[read setTexture:alias_d atIndex:0];[read setTexture:alias_s atIndex:1];
    [read setBuffer:alias_read offset:0 atIndex:0];[read setBytes:dest_params length:sizeof(dest_params) atIndex:1];
    [read dispatchThreadgroups:MTLSizeMake(15,6,ah/48*apitch) threadsPerThreadgroup:MTLSizeMake(16,8,1)];[read endEncoding];
    [cb commit];[cb waitUntilCompleted];
    if(cb.status!=MTLCommandBufferStatusCompleted){fprintf(stderr,"%s\n",cb.error.localizedDescription.UTF8String);return 1;}
    if(memcmp(reference.contents,packed.contents,bytes)){puts("RGBA pack mismatch");return 1;}
    const auto* words=static_cast<const uint32_t*>(dep.contents);
    for(unsigned tile=0;tile<tiles;++tile) for(unsigned y=0;y<48;++y) for(unsigned x=0;x<240;++x){
      uint32_t expected=0xA5A5A5A5u;
      if(tile>=start&&tile<end){
        unsigned local=tile-base;
        unsigned sx=(local%pitch)*240+((x+120)%240),sy=(local/pitch)*48+y;
        expected=(sx>=140&&sx<1120&&sy>=35&&sy<99)?0xFFFFFF5Bu:0x40000012u;
      }
      unsigned idx=tile*tile_words+y*240+x;
      if(words[idx]!=expected){fprintf(stderr,"depth idx %u: %08X expected %08X\n",idx,words[idx],expected);return 1;}
    }
    for (id<MTLBuffer> b in @[alias_cb,alias_rb]) {
      if(memcmp(reference.contents,b.contents,bytes)){puts("Fused alias canonical mismatch");return 1;}
    }
    std::vector<uint32_t> result(aw*ah);
    for (id<MTLTexture> t in @[alias_c,alias_r]) {
      [t getBytes:result.data() bytesPerRow:aw*4 fromRegion:MTLRegionMake2D(0,0,aw,ah) mipmapLevel:0];
      if(result!=alias_expected){puts("Fused alias texture mismatch");return 1;}
    }
    puts("Fast tile pack: exact RGBA8 generic parity and D24S8 swapped-half parity; untouched guards preserved");
    puts("Fused compute and raster alias transfers: exact canonical bytes, remapped destination, untouched guards");
    if(memcmp(dep.contents,alias_db.contents,bytes)){puts("Fused depth alias canonical mismatch");return 1;}
    const uint32_t* actual=static_cast<const uint32_t*>(alias_read.contents);
    for(unsigned tile=0;tile<tiles;++tile) for(unsigned i=0;i<tile_words;++i) {
      unsigned index=tile*tile_words+i;
      uint32_t expected=0xA5A5A5A5u;
      if(tile>=abase && tile<abase+ah/48*apitch)
        expected=(tile>=start&&tile<end)?words[index]:0x8000000Du;
      if(actual[index]!=expected){fprintf(stderr,"depth alias dst %u: %08X expected %08X\n",index,actual[index],expected);return 1;}
    }
    puts("Fused depth/stencil alias: exact canonical bytes, remapped depth/stencil, untouched guards");
  }
}
