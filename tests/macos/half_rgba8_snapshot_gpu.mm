// Compare production half and float RGBA8 snapshot-only kernels.
// All 256 codes in each channel, arbitrary source/destination origins and
// untouched pixels, random map copies, both columns of a full 4K scene.
// clang++ -std=c++17 -fobjc-arc -framework Foundation -framework Metal \
//   -Iout/sdk-source/rexglue-sdk/include tests/macos/half_rgba8_snapshot_gpu.mm -o /tmp/half-rgba8-check
#import <Foundation/Foundation.h>
#import <Metal/Metal.h>
#include <rex/graphics/metal/metal_edram_msl.h>
#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <vector>
#include <cstring>

int main() {
  @autoreleasepool {
    id<MTLDevice> device=MTLCreateSystemDefaultDevice();
    if (!device) return 77;
    id<MTLCommandQueue> queue=[device newCommandQueue];
    NSError* error=nil;
    NSString* shader=[@"#define XE_EDRAM_TILE_WIDTH_SAMPLES 240u\n#define XE_EDRAM_TILE_HEIGHT_SAMPLES 48u\n"
        stringByAppendingString:[NSString stringWithUTF8String:rex::graphics::metal::kEdramMsl]];
    id<MTLLibrary> lib=[device newLibraryWithSource:shader options:nil error:&error];
    if(!lib){fprintf(stderr,"%s\n",error.localizedDescription.UTF8String);return 1;}
    auto pipeline=[&](NSString* name) -> id<MTLComputePipelineState> {
      id<MTLFunction> f=[lib newFunctionWithName:name];
      id<MTLComputePipelineState> p=f?[device newComputePipelineStateWithFunction:f error:&error]:nil;
      if(!p)fprintf(stderr,"%s: %s\n",name.UTF8String,error.localizedDescription.UTF8String);
      return p;
    };
    id<MTLComputePipelineState> sf=pipeline(@"resolve_rgba8_strip"),sh=pipeline(@"resolve_rgba8_strip_half");
    id<MTLComputePipelineState> df=pipeline(@"resolve_rgba8_scene"),dh=pipeline(@"resolve_rgba8_scene_half");
    if(!sf||!sh||!df||!dh)return 1;
    struct Shape {uint32_t w,h;};
    size_t total_bytes=0,total_bad=0;
    for(Shape shape:{Shape{256,8},Shape{768,768},Shape{1920,2160}}) {
      @autoreleasepool {
        uint32_t w=shape.w,h=shape.h,srcw=w+32,srch=h+16;
        uint32_t ox=5,oy=3,dx=7,dy=9;
        auto* sd=[MTLTextureDescriptor texture2DDescriptorWithPixelFormat:MTLPixelFormatRGBA8Unorm width:srcw height:srch mipmapped:NO];
        sd.storageMode=MTLStorageModeShared;sd.usage=MTLTextureUsageShaderRead;
        id<MTLTexture> src=[device newTextureWithDescriptor:sd];
        std::vector<uint32_t> pixels(size_t(srcw)*srch);
        uint32_t rng=0xa32b3475u;
        for(auto& v:pixels){rng^=rng<<13;rng^=rng>>17;rng^=rng<<5;v=rng;}
        // Every possible code in each RGBA channel, with distinct swizzles.
        for(uint32_t i=0;i<256;++i)
          pixels[size_t(oy)*srcw+ox+i]=i|(((i*17u)&255u)<<8u)|((255u-i)<<16u)|(((i*73u)&255u)<<24u);
        [src replaceRegion:MTLRegionMake2D(0,0,srcw,srch) mipmapLevel:0 withBytes:pixels.data() bytesPerRow:srcw*4];
        auto make_dst=[&](uint32_t dw,uint32_t dheight) {
          MTLTextureDescriptor* d=[MTLTextureDescriptor new];
          d.textureType=MTLTextureType2DArray;d.arrayLength=1;d.mipmapLevelCount=1;
          d.pixelFormat=MTLPixelFormatRGBA8Unorm;d.width=dw;d.height=dheight;
          d.storageMode=MTLStorageModeShared;d.usage=MTLTextureUsageShaderRead|MTLTextureUsageShaderWrite;
          id<MTLTexture> t=[device newTextureWithDescriptor:d];
          std::vector<uint32_t> sentinel(size_t(dw)*dheight,0xa53c91d7u);
          [t replaceRegion:MTLRegionMake2D(0,0,dw,dheight) mipmapLevel:0 slice:0
              withBytes:sentinel.data() bytesPerRow:dw*4 bytesPerImage:dw*dheight*4];
          return t;
        };
        auto compare=[&](id<MTLTexture> a,id<MTLTexture> b,const char* label,bool check_codes) {
          uint32_t dw=uint32_t(a.width),height=uint32_t(a.height);
          std::vector<uint32_t> av(size_t(dw)*height),bv(av.size());
          MTLRegion region=MTLRegionMake2D(0,0,dw,height);
          [a getBytes:av.data() bytesPerRow:dw*4 bytesPerImage:dw*height*4
              fromRegion:region mipmapLevel:0 slice:0];
          [b getBytes:bv.data() bytesPerRow:dw*4 bytesPerImage:dw*height*4
              fromRegion:region mipmapLevel:0 slice:0];
          const uint8_t* aa=reinterpret_cast<const uint8_t*>(av.data());
          const uint8_t* bb=reinterpret_cast<const uint8_t*>(bv.data());
          size_t bad=0;
          for(size_t i=0;i<av.size()*4;++i)bad+=aa[i]!=bb[i];
          if(check_codes)for(uint32_t i=0;i<256;++i) {
            uint32_t v=pixels[size_t(oy)*srcw+ox+i];
            uint32_t expected=(v&0xff00ff00u)|((v&0xffu)<<16u)|((v>>16u)&0xffu);
            bad+=av[size_t(dy)*dw+dx+i]!=expected;
          }
          total_bytes+=av.size()*4;total_bad+=bad;
          printf("%ux%u %s: %zu mismatches / %zu bytes\n",w,h,label,bad,av.size()*4);
        };
        id<MTLTexture> a=make_dst(w+16,h+18),b=make_dst(w+16,h+18);
        if(!src||!a||!b)return 1;
        id<MTLCommandBuffer> cb=[queue commandBuffer];
        auto dispatch=[&](id<MTLComputePipelineState> p,id<MTLTexture> dst,id<MTLTexture> scene,
                          uint32_t x,uint32_t y,uint32_t destx,uint32_t desty,uint32_t scene_x) {
          uint32_t origins[4]={x,y,destx,desty};
          id<MTLComputeCommandEncoder> enc=[cb computeCommandEncoder];
          [enc setComputePipelineState:p];[enc setTexture:dst atIndex:0];[enc setTexture:src atIndex:1];
          [enc setBytes:origins length:sizeof(origins) atIndex:0];
          if(scene){[enc setTexture:scene atIndex:2];[enc setBytes:&scene_x length:4 atIndex:1];}
          NSUInteger tw=p.threadExecutionWidth,th=std::max<NSUInteger>(1,std::min<NSUInteger>(8,p.maxTotalThreadsPerThreadgroup/tw));
          [enc dispatchThreads:MTLSizeMake(w,h,1) threadsPerThreadgroup:MTLSizeMake(tw,th,1)];
          [enc endEncoding];
        };
        dispatch(sf,a,nil,ox,oy,dx,dy,0);dispatch(sh,b,nil,ox,oy,dx,dy,0);
        [cb commit];[cb waitUntilCompleted];
        if(cb.status!=MTLCommandBufferStatusCompleted){fprintf(stderr,"%s\n",cb.error.localizedDescription.UTF8String);return 1;}
        compare(a,b,"strip incl. untouched padding",true);
        a=make_dst(w,h);b=make_dst(w,h);
        id<MTLTexture> scene0=make_dst(w*2,h),scene1=make_dst(w*2,h);
        if(!a||!b||!scene0||!scene1)return 1;
        cb=[queue commandBuffer];
        dispatch(df,a,scene0,ox,oy,0,0,0);dispatch(dh,b,scene1,ox,oy,0,0,0);
        dispatch(df,a,scene0,ox+3,oy+2,0,0,w);dispatch(dh,b,scene1,ox+3,oy+2,0,0,w);
        [cb commit];[cb waitUntilCompleted];
        if(cb.status!=MTLCommandBufferStatusCompleted){fprintf(stderr,"%s\n",cb.error.localizedDescription.UTF8String);return 1;}
        compare(a,b,"dual output strip",false);compare(scene0,scene1,"dual assembly both columns",false);
      }
    }
    printf("Half RGBA8 parity: %zu mismatches over %zu bytes\n",total_bad,total_bytes);
    return total_bad?1:0;
  }
}
