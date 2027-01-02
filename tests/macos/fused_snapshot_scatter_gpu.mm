// Full production Metal source parity: old RGBA8 strip + direct guest scatter
// versus new fused kernel, including untouched guest alignment/padding bytes.
// clang++ -std=c++17 -fobjc-arc -framework Foundation -framework Metal \
//   -Iout/sdk-source/rexglue-sdk/include tests/macos/fused_snapshot_scatter_gpu.mm -o /tmp/fused-snapshot-check
#import <Foundation/Foundation.h>
#import <Metal/Metal.h>
#include <rex/graphics/metal/metal_edram_msl.h>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <algorithm>
#include <vector>

static uint32_t tiled(uint32_t x, uint32_t y, uint32_t pitch, uint32_t l) {
  uint32_t b=((((y>>5)*(pitch>>5)+(x>>5))<<6)|(((y>>1)&7)<<3)|(x&7))<<l;
  uint32_t bank=(y>>4)&1,pipe=((x>>3)&3)^(((y>>3)&1)<<1);
  return (((y&1)<<4)|(pipe<<6)|(bank<<11))|
         (b&15)|(((b>>4)&1)<<5)|(((b>>5)&7)<<8)|((b>>8)<<12);
}
int main() {
  @autoreleasepool {
    id<MTLDevice> dev=MTLCreateSystemDefaultDevice();
    if (!dev) return 77;
    id<MTLCommandQueue> queue=[dev newCommandQueue];
    NSError* err=nil;
    NSString* code=[@"#define XE_EDRAM_TILE_WIDTH_SAMPLES 240u\n#define XE_EDRAM_TILE_HEIGHT_SAMPLES 48u\n"
        stringByAppendingString:[NSString stringWithUTF8String:rex::graphics::metal::kEdramMsl]];
    id<MTLLibrary> lib=[dev newLibraryWithSource:code options:nil error:&err];
    if (!lib) {fprintf(stderr,"%s\n",err.localizedDescription.UTF8String);return 1;}
    auto pipeline=[&](NSString* name) -> id<MTLComputePipelineState> {
      id<MTLFunction> f=[lib newFunctionWithName:name];
      id<MTLComputePipelineState> p=f?[dev newComputePipelineStateWithFunction:f error:&err]:nil;
      if (!p) fprintf(stderr,"pipeline %s: %s\n",name.UTF8String,err.localizedDescription.UTF8String);
      return p;
    };
    id<MTLComputePipelineState> strip=pipeline(@"resolve_rgba8_strip");
    id<MTLComputePipelineState> packed=pipeline(@"resolve_direct_color_packed_1x");
    id<MTLComputePipelineState> fused=pipeline(@"resolve_rgba8_strip_scatter");
    if (!strip || !packed || !fused) return 1;
    struct Shape {uint32_t w,h;};
    for (Shape sh : {Shape{256,256},Shape{320,184},Shape{512,512}}) {
      uint32_t w=sh.w,h=sh.h,sw=w*3,hh=h*3,srcw=sw+48,srch=hh+48;
      MTLTextureDescriptor* sd=[MTLTextureDescriptor texture2DDescriptorWithPixelFormat:MTLPixelFormatRGBA8Unorm width:srcw height:srch mipmapped:NO];
      sd.storageMode=MTLStorageModeShared;sd.usage=MTLTextureUsageShaderRead;
      id<MTLTexture> src=[dev newTextureWithDescriptor:sd];
      std::vector<uint32_t> pixels(size_t(srcw)*srch);
      uint32_t rng=0x925fc823u;
      for (auto& px:pixels) {rng^=rng<<13;rng^=rng>>17;rng^=rng<<5;px=rng;}
      [src replaceRegion:MTLRegionMake2D(0,0,srcw,srch) mipmapLevel:0 withBytes:pixels.data() bytesPerRow:srcw*4];
      auto make_snapshot=[&]() {
        MTLTextureDescriptor* d=[MTLTextureDescriptor new];d.textureType=MTLTextureType2DArray;
        d.width=sw;d.height=hh;d.arrayLength=1;d.mipmapLevelCount=1;
        d.pixelFormat=MTLPixelFormatRGBA8Unorm;d.storageMode=MTLStorageModePrivate;
        d.usage=MTLTextureUsageShaderRead|MTLTextureUsageShaderWrite;return [dev newTextureWithDescriptor:d];
      };
      for (uint32_t fmt:{4u,6u}) for(uint32_t endian:{0u,1u}) {
        uint32_t bpp=fmt==4?1u:2u;
        uint32_t extent=tiled((w-1)&~31u,(h-1)&~31u,w,bpp)+(fmt==4?0xC00u:0x1000u);
        constexpr uint32_t base=4096;
        size_t guest_bytes=base+extent+4096;
        auto make_buffer=[&](size_t bytes) {
          id<MTLBuffer> b=[dev newBufferWithLength:bytes options:MTLResourceStorageModeShared];
          if (b) memset(b.contents,0xA5,bytes);return b;
        };
        id<MTLTexture> dst0=make_snapshot(),dst1=make_snapshot();
        id<MTLBuffer> guest0=make_buffer(guest_bytes),guest1=make_buffer(guest_bytes);
        NSUInteger pitch=(sw*4+255u)&~255u, image=pitch*hh;
        id<MTLBuffer> image0=make_buffer(image),image1=make_buffer(image);
        if(!src||!dst0||!dst1||!guest0||!guest1||!image0||!image1)return 1;
        // CanonicalResolveParams (28 words), exact CP fused eligibility.
        uint32_t p[28]={};
        p[10]=0; p[11]=1; p[14]=w; p[15]=h;
        float exp=1.0f;memcpy(&p[13],&exp,4);
        p[16]=fmt;p[17]=bpp;p[18]=endian;p[20]=1;p[21]=base;p[22]=w;p[25]=extent;
        uint32_t origins[4]={},rt_fmt=0;
        id<MTLCommandBuffer> cb=[queue commandBuffer];
        id<MTLComputeCommandEncoder> a=[cb computeCommandEncoder];
        [a setComputePipelineState:strip];[a setTexture:dst0 atIndex:0];[a setTexture:src atIndex:1];
        [a setBytes:origins length:sizeof(origins) atIndex:0];
        [a dispatchThreads:MTLSizeMake(sw,hh,1) threadsPerThreadgroup:MTLSizeMake(16,8,1)];[a endEncoding];
        id<MTLComputeCommandEncoder> b=[cb computeCommandEncoder];
        [b setComputePipelineState:packed];[b setTexture:src atIndex:0];
        [b setBuffer:guest0 offset:0 atIndex:1];[b setBytes:p length:sizeof(p) atIndex:2];
        [b setBytes:&rt_fmt length:4 atIndex:3];
        [b dispatchThreadgroups:MTLSizeMake((w+7)/8,(h+7)/8,1) threadsPerThreadgroup:MTLSizeMake(8,8,1)];[b endEncoding];
        id<MTLComputeCommandEncoder> c=[cb computeCommandEncoder];
        [c setComputePipelineState:fused];[c setTexture:dst1 atIndex:0];[c setTexture:src atIndex:1];
        [c setBuffer:guest1 offset:0 atIndex:0];[c setBytes:p length:sizeof(p) atIndex:1];
        NSUInteger tw=fused.threadExecutionWidth,th=std::max<NSUInteger>(1,std::min<NSUInteger>(8,fused.maxTotalThreadsPerThreadgroup/tw));
        [c dispatchThreads:MTLSizeMake(sw,hh,1) threadsPerThreadgroup:MTLSizeMake(tw,th,1)];[c endEncoding];
        id<MTLBlitCommandEncoder> blit=[cb blitCommandEncoder];
        auto read=[&](id<MTLTexture> t,id<MTLBuffer> o){
          [blit copyFromTexture:t sourceSlice:0 sourceLevel:0 sourceOrigin:MTLOriginMake(0,0,0)
             sourceSize:MTLSizeMake(sw,hh,1) toBuffer:o destinationOffset:0 destinationBytesPerRow:pitch destinationBytesPerImage:image];
        };
        read(dst0,image0);read(dst1,image1);[blit endEncoding];[cb commit];[cb waitUntilCompleted];
        if(cb.status!=MTLCommandBufferStatusCompleted){fprintf(stderr,"%s\n",cb.error.localizedDescription.UTF8String);return 1;}
        const uint8_t* x=static_cast<const uint8_t*>(guest0.contents);
        const uint8_t* y=static_cast<const uint8_t*>(guest1.contents);
        size_t bad_guest=0,changed=0,bad_image=0;
        for(size_t i=0;i<guest_bytes;++i){bad_guest+=x[i]!=y[i];changed+=x[i]!=0xA5;}
        x=static_cast<const uint8_t*>(image0.contents);y=static_cast<const uint8_t*>(image1.contents);
        for(size_t i=0;i<image;++i)bad_image+=x[i]!=y[i];
        printf("%ux%u fmt%u endian%u: guest mismatch=%zu snapshot mismatch=%zu changed=%zu\n",w,h,fmt,endian,bad_guest,bad_image,changed);
        if(bad_guest||bad_image||!changed)return 1;
      }
    }
  }
}
