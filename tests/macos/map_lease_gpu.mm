// Immutable map lease feasibility, NOT an enabled game renderer path.
// Compile from repo root:
// clang++ -std=c++17 -fobjc-arc -framework Foundation -framework Metal \
//   -Iout/sdk-source/rexglue-sdk/include tests/macos/map_lease_gpu.mm -o /tmp/map-lease-gpu
// Run /tmp/map-lease-gpu (ordinary compact backing) and separately
// /tmp/map-lease-gpu --linear (wide raster / cropped linear-buffer alias).
#import <Foundation/Foundation.h>
#import <Metal/Metal.h>
#include <rex/graphics/metal/metal_edram_msl.h>
#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <cstring>

static constexpr uint32_t kActive=1536,kWide=1680,kHeight=1536;
static constexpr uint32_t kSamples=65536;
static NSString* const kTestSource=@R"METAL(
#include <metal_stdlib>
using namespace metal;
struct VOut { float4 pos [[position]]; };
vertex VOut lease_vs(uint id [[vertex_id]]) {
  float2 uv=float2(float((id<<1)&2),float(id&2));
  return {float4(uv*2.0-1.0,0.0,1.0)};
}
fragment float4 lease_fs(VOut v [[stage_in]],constant uint& seed [[buffer(0)]]) {
  uint2 p=uint2(v.pos.xy);
  uint n=p.x*2246822519u+p.y*3266489917u+seed;
  n^=n>>13;n*=1274126177u;n^=n>>16;
  uint4 c=(uint4(n)>>uint4(0u,8u,16u,24u))&255u;
  return float4(c)*(1.0f/255.0f);
}
kernel void lease_sample(texture2d_array<float> a [[texture(0)]],
                         texture2d_array<float> b [[texture(1)]],
                         sampler s [[sampler(0)]],
                         device atomic_uint* bad [[buffer(0)]],
                         uint i [[thread_position_in_grid]]) {
  uint h=i*2654435761u; h^=h>>16;
  float2 uv=float2(float(h&65535u),float(h>>16))*(4.0f/65535.0f)-1.5f;
  // Include exact edges, pixel-center and half-pixel samples. An incorrect
  // 1680-vs-1536 width, clamp, repeat, or border choice must be observable.
  if((i&15u)<4u) {
    const float edge[4]={-0.5f/1536.0f,0.0f,1.0f,1.0f+0.5f/1536.0f};
    uv.x=edge[i&3u];
  } else if((i&15u)<8u) {
    uv.y=float2(0.0f,1.0f)[i&1u];
    uv.x=(float((h>>4)%1536u)+float(i&1u)*0.5f)/1536.0f;
  }
  float4 x,y;
  if(i&1u) {
    const float dx=float(1u<<((i>>1)&3u))/1536.0f;
    const float dy=float(1u<<((i>>3)&3u))/1536.0f;
    x=a.sample(s,uv,0u,gradient2d(float2(dx,0),float2(0,dy)));
    y=b.sample(s,uv,0u,gradient2d(float2(dx,0),float2(0,dy)));
  } else {
    const float lod=float(int((i>>2)%5u)-2);
    x=a.sample(s,uv,0u,level(lod)); y=b.sample(s,uv,0u,level(lod));
  }
  if(any(as_type<uint4>(x)!=as_type<uint4>(y)))
    atomic_fetch_add_explicit(bad,1u,memory_order_relaxed);
}
kernel void lease_padding(texture2d<float,access::read> old [[texture(0)]],
                          texture2d<float,access::read> next [[texture(1)]],
                          device atomic_uint* bad [[buffer(0)]],
                          uint2 gid [[thread_position_in_grid]]) {
  uint2 p=gid+uint2(1536u,0u);
  if(any(as_type<uint4>(old.read(p))!=as_type<uint4>(next.read(p))))
    atomic_fetch_add_explicit(bad,1u,memory_order_relaxed);
}
)METAL";

int main(int argc,char** argv) {
  @autoreleasepool {
    const bool linear=argc>1&&!std::strcmp(argv[1],"--linear");
    id<MTLDevice> dev=MTLCreateSystemDefaultDevice();
    if(!dev)return 77;
    id<MTLCommandQueue> queue=[dev newCommandQueue];
    NSError* err=nil;
    id<MTLLibrary> test=[dev newLibraryWithSource:kTestSource options:nil error:&err];
    if(!test){fprintf(stderr,"test library: %s\n",err.localizedDescription.UTF8String);return 1;}
    NSString* source=[@"#define XE_EDRAM_TILE_WIDTH_SAMPLES 240u\n#define XE_EDRAM_TILE_HEIGHT_SAMPLES 48u\n"
        stringByAppendingString:[NSString stringWithUTF8String:rex::graphics::metal::kEdramMsl]];
    id<MTLLibrary> prod=[dev newLibraryWithSource:source options:nil error:&err];
    if(!prod){fprintf(stderr,"prod library: %s\n",err.localizedDescription.UTF8String);return 1;}
    auto cs=[&](id<MTLLibrary> lib,NSString* name) {
      id<MTLComputePipelineState> p=[dev newComputePipelineStateWithFunction:[lib newFunctionWithName:name] error:&err];
      if(!p)fprintf(stderr,"%s pipeline: %s\n",name.UTF8String,err.localizedDescription.UTF8String);
      return p;
    };
    id<MTLComputePipelineState> strip=cs(prod,@"resolve_rgba8_strip");
    id<MTLComputePipelineState> sample=cs(test,@"lease_sample");
    id<MTLComputePipelineState> pad=cs(test,@"lease_padding");
    MTLRenderPipelineDescriptor* rp=[MTLRenderPipelineDescriptor new];
    rp.vertexFunction=[test newFunctionWithName:@"lease_vs"];
    rp.fragmentFunction=[test newFunctionWithName:@"lease_fs"];
    rp.colorAttachments[0].pixelFormat=MTLPixelFormatRGBA8Unorm;
    id<MTLRenderPipelineState> render=[dev newRenderPipelineStateWithDescriptor:rp error:&err];
    if(!strip||!sample||!pad||!render)return 1;
    struct Backing { __strong id<MTLBuffer> bytes; __strong id<MTLTexture> raster; __strong id<MTLTexture> crop; };
    auto allocate=[&]() -> Backing {
      Backing b{};
      auto desc=[&](uint32_t width) {
        MTLTextureDescriptor* d=[MTLTextureDescriptor texture2DDescriptorWithPixelFormat:MTLPixelFormatRGBA8Unorm width:width height:kHeight mipmapped:NO];
        d.storageMode=MTLStorageModePrivate;
        d.usage=MTLTextureUsageShaderRead|MTLTextureUsageRenderTarget|MTLTextureUsagePixelFormatView;
        return d;
      };
      if(!linear) {
        b.crop=b.raster=[dev newTextureWithDescriptor:desc(kActive)];
      } else {
        const NSUInteger align=std::max<NSUInteger>(1,[dev minimumLinearTextureAlignmentForPixelFormat:MTLPixelFormatRGBA8Unorm]);
        const NSUInteger row=(kWide*4+align-1)/align*align;
        b.bytes=[dev newBufferWithLength:row*kHeight options:MTLResourceStorageModePrivate];
        // Exact same row pitch and offset; wide raster retains each tile's
        // independent 48-guest-pixel padding; crop alters only dimensions.
        if(b.bytes) {
          b.raster=[b.bytes newTextureWithDescriptor:desc(kWide) offset:0 bytesPerRow:row];
          b.crop=[b.bytes newTextureWithDescriptor:desc(kActive) offset:0 bytesPerRow:row];
        }
        printf("linear backing row=%lu align=%lu raster=%d crop=%d\n",(unsigned long)row,(unsigned long)align,b.raster!=nil,b.crop!=nil);
      }
      return b;
    };
    Backing old=allocate();
    if(!old.raster||!old.crop) {
      fprintf(stderr,"Unsupported %s raster/crop allocation\n",linear?"linear":"private");return 2;
    }
    auto make_reference=[&]() {
      MTLTextureDescriptor* d=[MTLTextureDescriptor new]; d.textureType=MTLTextureType2DArray;
      d.pixelFormat=MTLPixelFormatRGBA8Unorm;d.width=kActive;d.height=kHeight;
      d.arrayLength=1;d.mipmapLevelCount=1;d.storageMode=MTLStorageModePrivate;
      d.usage=MTLTextureUsageShaderRead|MTLTextureUsageShaderWrite|MTLTextureUsagePixelFormatView;
      return [dev newTextureWithDescriptor:d];
    };
    auto view=[&](id<MTLTexture> t,MTLTextureSwizzleChannels swizzle) {
      return [t newTextureViewWithPixelFormat:MTLPixelFormatRGBA8Unorm
          textureType:MTLTextureType2DArray levels:NSMakeRange(0,1) slices:NSMakeRange(0,1) swizzle:swizzle];
    };
    const auto rb=MTLTextureSwizzleChannelsMake(MTLTextureSwizzleBlue,MTLTextureSwizzleGreen,MTLTextureSwizzleRed,MTLTextureSwizzleAlpha);
    const auto guest=MTLTextureSwizzleChannelsMake(MTLTextureSwizzleGreen,MTLTextureSwizzleRed,MTLTextureSwizzleOne,MTLTextureSwizzleBlue);
    const auto composed=MTLTextureSwizzleChannelsMake(MTLTextureSwizzleGreen,MTLTextureSwizzleBlue,MTLTextureSwizzleOne,MTLTextureSwizzleRed);
    id<MTLTexture> alias=view(old.crop,rb),reference=make_reference();
    id<MTLTexture> alias_guest=view(old.crop,composed),ref_guest=view(reference,guest);
    id<MTLTexture> nested=view(alias,guest);
    if(!alias||!reference||!alias_guest||!ref_guest) {
      fprintf(stderr,"Unsupported cropped 2DArray or swizzle view\n");return 2;
    }
    if(alias.width!=kActive||alias.height!=kHeight||alias.arrayLength!=1||alias.mipmapLevelCount!=1)return 1;
    auto finish=[&](id<MTLCommandBuffer> cb,const char* label) {
      [cb commit];[cb waitUntilCompleted];
      if(cb.status!=MTLCommandBufferStatusCompleted){fprintf(stderr,"%s: %s\n",label,cb.error.localizedDescription.UTF8String);return false;}
      printf("%s GPU %.3f ms\n",label,(cb.GPUEndTime-cb.GPUStartTime)*1000.0);
      return true;
    };
    auto draw=[&](id<MTLCommandBuffer> cb,id<MTLTexture> dst,uint32_t width,uint32_t seed,bool load) {
      MTLRenderPassDescriptor* d=[MTLRenderPassDescriptor renderPassDescriptor];
      d.colorAttachments[0].texture=dst;
      d.colorAttachments[0].loadAction=load?MTLLoadActionLoad:MTLLoadActionDontCare;
      d.colorAttachments[0].storeAction=MTLStoreActionStore;
      id<MTLRenderCommandEncoder> e=[cb renderCommandEncoderWithDescriptor:d];
      if(!e)return false;
      [e setRenderPipelineState:render];[e setFragmentBytes:&seed length:4 atIndex:0];
      [e setViewport:MTLViewport{0,0,double(dst.width),double(dst.height),0,1}];
      [e setScissorRect:MTLScissorRect{0,0,width,kHeight}];
      [e drawPrimitives:MTLPrimitiveTypeTriangle vertexStart:0 vertexCount:3];[e endEncoding];
      return true;
    };
    id<MTLCommandBuffer> cb=[queue commandBuffer];
    if(!draw(cb,old.raster,uint32_t(old.raster.width),0x12345678u,false)||!finish(cb,"initial raster"))return 1;
    cb=[queue commandBuffer];
    id<MTLComputeCommandEncoder> e=[cb computeCommandEncoder];
    uint32_t origins[4]={};
    [e setComputePipelineState:strip];[e setTexture:old.raster atIndex:1];[e setTexture:reference atIndex:0];
    [e setBytes:origins length:16 atIndex:0];
    [e dispatchThreads:MTLSizeMake(kActive,kHeight,1) threadsPerThreadgroup:MTLSizeMake(16,8,1)];[e endEncoding];
    if(!finish(cb,"production strip reference"))return 1;
    auto compare=[&](id<MTLTexture> a,id<MTLTexture> b,const char* label) {
      if(!a||!b)return UINT64_MAX;
      uint64_t total=0,checks=0;
      for(MTLSamplerAddressMode mode:{MTLSamplerAddressModeClampToEdge,MTLSamplerAddressModeRepeat,
                                    MTLSamplerAddressModeMirrorRepeat,MTLSamplerAddressModeClampToZero,
                                    MTLSamplerAddressModeClampToBorderColor})
        for(MTLSamplerMinMagFilter f:{MTLSamplerMinMagFilterNearest,MTLSamplerMinMagFilterLinear})
          for(MTLSamplerMipFilter mip:{MTLSamplerMipFilterNotMipmapped,MTLSamplerMipFilterNearest,MTLSamplerMipFilterLinear}) {
            for(uint32_t aniso:{1u,4u}) {
              if(aniso!=1&&f!=MTLSamplerMinMagFilterLinear)continue;
              MTLSamplerDescriptor* sd=[MTLSamplerDescriptor new];
              sd.minFilter=f;sd.magFilter=f;sd.mipFilter=mip;sd.maxAnisotropy=aniso;
              sd.sAddressMode=mode;sd.tAddressMode=mode;sd.borderColor=MTLSamplerBorderColorOpaqueWhite;
              id<MTLSamplerState> s=[dev newSamplerStateWithDescriptor:sd];
              if(!s){fprintf(stderr,"Sampler unsupported\n");return UINT64_MAX;}
              id<MTLBuffer> bad=[dev newBufferWithLength:4 options:MTLResourceStorageModeShared];
              *static_cast<uint32_t*>(bad.contents)=0;
              id<MTLCommandBuffer> cmd=[queue commandBuffer];
              id<MTLComputeCommandEncoder> enc=[cmd computeCommandEncoder];
              [enc setComputePipelineState:sample];[enc setTexture:a atIndex:0];[enc setTexture:b atIndex:1];
              [enc setSamplerState:s atIndex:0];[enc setBuffer:bad offset:0 atIndex:0];
              [enc dispatchThreads:MTLSizeMake(kSamples,1,1) threadsPerThreadgroup:MTLSizeMake(64,1,1)];
              [enc endEncoding];[cmd commit];[cmd waitUntilCompleted];
              if(cmd.status!=MTLCommandBufferStatusCompleted)return UINT64_MAX;
              total+=*static_cast<uint32_t*>(bad.contents);checks+=kSamples;
            }
          }
      printf("%s: %llu mismatched of %llu samples\n",label,(unsigned long long)total,(unsigned long long)checks);
      return total;
    };
    if(compare(reference,alias,"production B/R copy vs leased swizzle")||
       compare(ref_guest,alias_guest,"guest swizzle composed explicitly"))return 1;
    // Nested swizzle may be defined relative to raw storage, not another
    // swizzled view; report independently, explicit composition is required.
    const auto nested_bad=compare(ref_guest,nested,"nested guest view diagnostic");
    printf("Nested view result: %s\n",nested_bad?"compose from raw backing":"identical on this device");
    Backing next=allocate();
    if(!next.raster||!next.crop)return 2;
    cb=[queue commandBuffer];
    if(linear) {
      id<MTLBlitCommandEncoder> blit=[cb blitCommandEncoder];
      [blit copyFromTexture:old.raster sourceSlice:0 sourceLevel:0
          sourceOrigin:MTLOriginMake(kActive,0,0) sourceSize:MTLSizeMake(kWide-kActive,kHeight,1)
          toTexture:next.raster destinationSlice:0 destinationLevel:0 destinationOrigin:MTLOriginMake(kActive,0,0)];
      [blit endEncoding];
    }
    if(!draw(cb,next.raster,kActive,0xdeadbeefu,linear)||!finish(cb,"rotated successor raster"))return 1;
    if(linear) {
      id<MTLBuffer> bad=[dev newBufferWithLength:4 options:MTLResourceStorageModeShared];
      *static_cast<uint32_t*>(bad.contents)=0;cb=[queue commandBuffer];e=[cb computeCommandEncoder];
      [e setComputePipelineState:pad];[e setTexture:old.raster atIndex:0];[e setTexture:next.raster atIndex:1];
      [e setBuffer:bad offset:0 atIndex:0];
      [e dispatchThreads:MTLSizeMake(kWide-kActive,kHeight,1) threadsPerThreadgroup:MTLSizeMake(16,8,1)];[e endEncoding];
      if(!finish(cb,"padding comparison")||*static_cast<uint32_t*>(bad.contents))return 1;
      printf("Padding equality: %u preserved host pixels\n",(kWide-kActive)*kHeight);
    }
    if(compare(reference,alias,"old lease unchanged after successor render"))return 1;
    printf("Map lease %s parity passed\n",linear?"wide/cropped linear alias":"compact private");
    return 0;
  }
}
