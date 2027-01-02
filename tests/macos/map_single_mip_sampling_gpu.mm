// Exactness and timing of explicit LOD0 vs gradient sample on one-level
// native textures. Build/run only when the local Metal GPU is available.
// clang++ -std=c++17 -O2 -fobjc-arc -framework Foundation -framework Metal \
//   tests/macos/map_single_mip_sampling_gpu.mm -o /tmp/map_single_mip && /tmp/map_single_mip
#import <Foundation/Foundation.h>
#import <Metal/Metal.h>
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>
#include <simd/simd.h>

struct Params {
  simd_float2 step, origin, inv_source;
  uint32_t operation, tap;
  float gradient_scale; uint32_t pad;
};
static_assert(sizeof(Params) == 40);
static NSString* shader = @R"MSL(
#include <metal_stdlib>
using namespace metal;
struct Params { float2 step, origin, inv_source; uint operation, tap; float gradient_scale; uint pad; };
struct V { float4 position [[position]]; };
vertex V vs(uint i [[vertex_id]]) {
  return {float4(i == 1 ? 3.0f : -1.0f, i == 2 ? -3.0f : 1.0f, 0, 1)};
}
template<bool L>
float4 Tap(texture2d_array<float> t, sampler s, float2 uv, float gradient_scale) {
  if (L) return t.sample(s, uv, 0, level(0.0f));
  return t.sample(s, uv, 0, gradient2d(dfdx(uv)*gradient_scale, dfdy(uv)*gradient_scale));
}
template<bool L>
float4 run(V in, texture2d_array<float> t, sampler s,
           constant Params &p) {
  // Same calculation and addition order in both functions. DOA4's five
  // observed map shaders are repeated t0 samples from r0.xy+c27..c30,
  // with the translator's universal rounding offset (1.5/1024) / size.
  const float2 u = in.position.xy * p.step + p.origin;
  const float2 r = 1.5f / 1024.0f * p.inv_source;
  float4 a = Tap<L>(t,s,u+r,p.gradient_scale);
  float4 b = Tap<L>(t,s,(u+float2(p.inv_source.x,0))+r,p.gradient_scale);
  float4 c = Tap<L>(t,s,(u-float2(p.inv_source.x,0))+r,p.gradient_scale);
  float4 d = Tap<L>(t,s,(u+float2(0,p.inv_source.y))+r,p.gradient_scale);
  float4 e = Tap<L>(t,s,(u-float2(0,p.inv_source.y))+r,p.gradient_scale);
  // Raw per-tap equivalence and representative arithmetic from actual
  // 4/5-tap map filters: ordered sum, edge squared, zero-neighbour count,
  // deterministic compare/select. No reassociation of the guest filter.
  if (p.operation == 0) {
    switch(p.tap) { case 0: return a; case 1: return b; case 2: return c;
      case 3: return d; default: return e; }
  }
  if (p.operation == 1) {
    float3 sum = a.xyz+b.xyz; sum+=c.xyz; sum+=d.xyz; sum+=e.xyz;
    return float4(sum * 0.2f, 1.0f);
  }
  if (p.operation == 2) {
    float3 x = b.xyz-c.xyz, y=d.xyz-e.xyz;
    float z = dot(x,x)+dot(y+y,y+y);
    return float4(z,z,z,1.0f);
  }
  if (p.operation == 3) {
    float q = dot(a.xyz,a.xyz)==0.0f ? 1.0f : 0.0f;
    if (dot(b.xyz,b.xyz)==0.0f) q+=1.0f;
    if (dot(c.xyz,c.xyz)==0.0f) q+=1.0f;
    if (dot(d.xyz,d.xyz)==0.0f) q+=1.0f;
    if (dot(e.xyz,e.xyz)==0.0f) q+=1.0f;
    return float4(q*0.2f,q*0.2f,q*0.2f,1.0f);
  }
  // Exact same comparisons/tie ordering between both versions.
  float3 rgb = dot(a.xyz,a.xyz)<dot(b.xyz,b.xyz) ? a.xyz:b.xyz;
  rgb = dot(rgb,rgb)<dot(c.xyz,c.xyz)?rgb:c.xyz;
  rgb = dot(rgb,rgb)<dot(d.xyz,d.xyz)?rgb:d.xyz;
  rgb = dot(rgb,rgb)<dot(e.xyz,e.xyz)?rgb:e.xyz;
  return float4(rgb,1.0f);
}
fragment float4 p_grad(V in [[stage_in]], texture2d_array<float> t [[texture(0)]],
                      sampler s [[sampler(0)]], constant Params &p [[buffer(0)]]) {
  return run<false>(in,t,s,p);
}
fragment float4 p_lod(V in [[stage_in]], texture2d_array<float> t [[texture(0)]],
                     sampler s [[sampler(0)]], constant Params &p [[buffer(0)]]) {
  return run<true>(in,t,s,p);
}
// The post filter consumes six affine UV pairs and six additional affine
// offsets, with no coordinate taken from any earlier sample result. Sample
// each independently and preserve the arithmetic order in the reduction.
template<bool L>
float4 run12(V in, texture2d_array<float> t, sampler s, constant Params &p) {
  const float2 u=in.position.xy*p.step+p.origin;
  const float2 r=1.5f/1024.0f*p.inv_source;
  float4 a[12];
  for (uint i=0;i<12;++i) {
    // Distinct coordinates and both signs of offsets, including repeat and
    // edge boundaries. The guest programs use uniform affine offsets.
    const float2 o=float2(int(i%4)-2,int(i/4)-1)*p.inv_source;
    a[i]=Tap<L>(t,s,(u+o)+r,p.gradient_scale);
  }
  if (p.operation==0) return a[p.tap%12];
  float3 sum=a[0].xyz;
  for (uint i=1;i<12;++i) sum+=a[i].xyz*float(i+1)*0.015625f;
  if (p.operation==1) return float4(sum*0.125f,1.0f);
  if (p.operation==2) return float4(dot(sum,sum),sum.x-sum.y,sum.z,1.0f);
  return float4(select(sum,-sum,sum < float3(0.0f)),1.0f);
}
fragment float4 p_grad12(V in [[stage_in]], texture2d_array<float> t [[texture(0)]],
                        sampler s [[sampler(0)]], constant Params &p [[buffer(0)]]) {
  return run12<false>(in,t,s,p);
}
fragment float4 p_lod12(V in [[stage_in]], texture2d_array<float> t [[texture(0)]],
                       sampler s [[sampler(0)]], constant Params &p [[buffer(0)]]) {
  return run12<true>(in,t,s,p);
}
)MSL";

static id<MTLTexture> texture(id<MTLDevice> dev, MTLPixelFormat fmt,
                             uint32_t w, uint32_t h, bool output, bool timing=false) {
  MTLTextureDescriptor* d = [MTLTextureDescriptor texture2DDescriptorWithPixelFormat:fmt
      width:w height:h mipmapped:NO];
  d.textureType = output ? MTLTextureType2D : MTLTextureType2DArray;
  d.arrayLength = 1;
  d.usage = output ? (MTLTextureUsageRenderTarget | MTLTextureUsageShaderRead) : MTLTextureUsageShaderRead;
  d.storageMode = timing ? MTLStorageModePrivate : MTLStorageModeShared;
  return [dev newTextureWithDescriptor:d];
}
static id<MTLTexture> source(id<MTLDevice> dev, MTLPixelFormat fmt, uint32_t w, uint32_t h) {
  id<MTLTexture> t=texture(dev,fmt,w,h,false);
  if (!t) return nil;
  const uint32_t bpp=fmt==MTLPixelFormatB5G6R5Unorm ? 2:4;
  std::vector<uint8_t> bytes(size_t(w)*h*bpp);
  uint32_t x=0xAC1377;
  for (size_t i=0;i<bytes.size();++i) {
    x=x*1664525u+1013904223u; bytes[i]=uint8_t(x>>24);
    if ((i/bpp)%13==0) bytes[i]=0;
    if ((i/bpp)%19==0) bytes[i]=255;
  }
  [t replaceRegion:MTLRegionMake2D(0,0,w,h) mipmapLevel:0 slice:0
      withBytes:bytes.data() bytesPerRow:size_t(w)*bpp bytesPerImage:bytes.size()];
  return t;
}
static id<MTLRenderPipelineState> pipeline(id<MTLDevice> dev,id<MTLLibrary> lib,
                                           NSString* fn, MTLPixelFormat fmt) {
  MTLRenderPipelineDescriptor* d=[[MTLRenderPipelineDescriptor alloc] init];
  d.vertexFunction=[lib newFunctionWithName:@"vs"];
  d.fragmentFunction=[lib newFunctionWithName:fn];
  d.colorAttachments[0].pixelFormat=fmt;
  NSError* err=nil;
  id<MTLRenderPipelineState> p=[dev newRenderPipelineStateWithDescriptor:d error:&err];
  if(!p) fprintf(stderr,"pipeline: %s\n",err.localizedDescription.UTF8String);
  return p;
}
static bool encode(id<MTLCommandBuffer> cb,id<MTLRenderPipelineState> p,
                   id<MTLTexture> output,id<MTLTexture> input,id<MTLSamplerState> s,
                   const Params& params) {
  MTLRenderPassDescriptor* d=[MTLRenderPassDescriptor renderPassDescriptor];
  d.colorAttachments[0].texture=output;
  d.colorAttachments[0].loadAction=MTLLoadActionDontCare;
  d.colorAttachments[0].storeAction=MTLStoreActionStore;
  id<MTLRenderCommandEncoder> enc=[cb renderCommandEncoderWithDescriptor:d];
  if (!enc) return false;
  [enc setRenderPipelineState:p];
  [enc setFragmentTexture:input atIndex:0];
  [enc setFragmentSamplerState:s atIndex:0];
  [enc setFragmentBytes:&params length:sizeof(params) atIndex:0];
  [enc drawPrimitives:MTLPrimitiveTypeTriangle vertexStart:0 vertexCount:3];
  [enc endEncoding];
  return true;
}
static bool done(id<MTLCommandBuffer> cb) {
  [cb commit]; [cb waitUntilCompleted];
  if(cb.error || cb.status!=MTLCommandBufferStatusCompleted) {
    fprintf(stderr,"GPU failure %s\n",cb.error.localizedDescription.UTF8String);
    return false;
  }
  return true;
}
static id<MTLSamplerState> makeSampler(id<MTLDevice> device, bool linear,
                  MTLSamplerAddressMode addr, MTLSamplerBorderColor border,
                  bool mip_linear, bool base_map) {
  MTLSamplerDescriptor* d=[[MTLSamplerDescriptor alloc]init];
  d.minFilter=d.magFilter=linear?MTLSamplerMinMagFilterLinear:MTLSamplerMinMagFilterNearest;
  d.mipFilter=mip_linear?MTLSamplerMipFilterLinear:MTLSamplerMipFilterNearest;
  d.maxAnisotropy=1;
  d.sAddressMode=addr;d.tAddressMode=addr;
  d.rAddressMode=MTLSamplerAddressModeClampToEdge;
  d.borderColor=border;
  d.lodMinClamp=0.0f;
  if(base_map){d.lodMaxClamp=0.25f;d.mipFilter=MTLSamplerMipFilterNearest;}
  d.supportArgumentBuffers=YES;
  return [device newSamplerStateWithDescriptor:d];
}
int main() { @autoreleasepool {
  id<MTLDevice> dev=MTLCreateSystemDefaultDevice();
  if(!dev){fprintf(stderr,"no Metal device\n");return 2;}
  id<MTLCommandQueue> queue=[dev newCommandQueue];
  NSError* error=nil;
  MTLCompileOptions* opts=[[MTLCompileOptions alloc]init];
  // Match the conservative precise computation in both shader arms.
  // Existing pipeline may optimize; this benchmark requires actual equality.
  opts.fastMathEnabled=NO;
  id<MTLLibrary> lib=[dev newLibraryWithSource:shader options:opts error:&error];
  if(!queue||!lib){fprintf(stderr,"compile: %s\n",error.localizedDescription.UTF8String);return 2;}
  const uint32_t w=257,h=193;
  const std::array<MTLPixelFormat,2> inputs={MTLPixelFormatRGBA8Unorm,MTLPixelFormatB5G6R5Unorm};
  const std::array<MTLPixelFormat,2> outputs={MTLPixelFormatRGBA32Float,MTLPixelFormatRGBA8Unorm};
  const std::array<MTLSamplerAddressMode,5> addresses={MTLSamplerAddressModeClampToEdge,
    MTLSamplerAddressModeRepeat,MTLSamplerAddressModeMirrorRepeat,
    MTLSamplerAddressModeMirrorClampToEdge,MTLSamplerAddressModeClampToBorderColor};
  const std::array<MTLSamplerBorderColor,3> borders={MTLSamplerBorderColorTransparentBlack,
    MTLSamplerBorderColorOpaqueBlack,MTLSamplerBorderColorOpaqueWhite};
  uint64_t cases=0,pixels=0;
  for(MTLPixelFormat in:inputs) for(MTLPixelFormat out:outputs) {
    id<MTLTexture> tex=source(dev,in,64,32);
    id<MTLTexture> ga=texture(dev,out,w,h,true), lo=texture(dev,out,w,h,true);
    id<MTLRenderPipelineState> gp=pipeline(dev,lib,@"p_grad",out), lp=pipeline(dev,lib,@"p_lod",out);
    if(!tex||!ga||!lo||!gp||!lp){fprintf(stderr,"unsupported format %lu/%lu\n",(unsigned long)in,(unsigned long)out);return 2;}
    uint32_t bpp=out==MTLPixelFormatRGBA32Float?16:4;
    std::vector<uint8_t> a(size_t(w)*h*bpp),b(a.size());
    for(bool linear:{false,true})for(auto addr:addresses)for(auto border:borders) {
      if(addr!=MTLSamplerAddressModeClampToBorderColor && border!=borders[0])continue;
      for(int mipcase=0;mipcase<3;++mipcase){
        id<MTLSamplerState> s=makeSampler(dev,linear,addr,border,mipcase==1,mipcase==2);
        if(!s){fprintf(stderr,"sampler unsupported\n");return 2;}
        for(float scale:{0.25f,1.0f,3.5f}) for(float grad_scale:{1.0f,0.5f}) {
          Params p{simd_make_float2(scale/64.0f,scale/32.0f),
                   simd_make_float2(-0.375f,-0.625f),simd_make_float2(1.0f/64.0f,1.0f/32.0f),0,0,grad_scale,0};
          for(int op=0;op<9;++op) {
            p.operation=op<5?0:uint32_t(op-4);p.tap=uint32_t(op%5);
            id<MTLCommandBuffer> cb=[queue commandBuffer];
            if(!cb||!encode(cb,gp,ga,tex,s,p)||!encode(cb,lp,lo,tex,s,p)||!done(cb))return 2;
            auto region=MTLRegionMake2D(0,0,w,h);
            [ga getBytes:a.data() bytesPerRow:size_t(w)*bpp fromRegion:region mipmapLevel:0];
            [lo getBytes:b.data() bytesPerRow:size_t(w)*bpp fromRegion:region mipmapLevel:0];
            if(a!=b) {
              size_t first=0,diff=0;while(first<a.size()&&a[first]==b[first])++first;
              for(size_t i=0;i<a.size();++i)diff+=a[i]!=b[i];
              fprintf(stderr,"FAIL src=%lu dst=%lu filter=%d addr=%lu border=%lu mipcase=%d scale=%g grad_scale=%g op=%u tap=%u pixel=(%zu,%zu) diffBytes=%zu\n",
                      (unsigned long)in,(unsigned long)out,int(linear),(unsigned long)addr,(unsigned long)border,mipcase,scale,grad_scale,p.operation,p.tap,(first/bpp)%w,(first/bpp)/w,diff);
              return 1;
            }
            ++cases;pixels+=uint64_t(w)*h;
          }
        }
      }
    }
  }
  for(auto out:outputs) {
    auto tex=source(dev,MTLPixelFormatB5G6R5Unorm,512,512);
    auto ga=texture(dev,out,w,h,true),lo=texture(dev,out,w,h,true);
    auto gp=pipeline(dev,lib,@"p_grad",out),lp=pipeline(dev,lib,@"p_lod",out);
    auto s=makeSampler(dev,true,MTLSamplerAddressModeClampToBorderColor,
                       MTLSamplerBorderColorTransparentBlack,false,true);
    if(!tex||!ga||!lo||!gp||!lp||!s)return 2;
    const uint32_t bpp=out==MTLPixelFormatRGBA32Float?16:4;
    std::vector<uint8_t> a(size_t(w)*h*bpp),b(a.size());
    for(float scale:{0.f,1.f/3.f,1.f,3.5f,16.f}) {
      Params p{simd_make_float2(scale/512.f,scale/512.f),
               simd_make_float2(-0.125f,0.875f),simd_make_float2(1.f/512,1.f/512),0,0,0.5f,0};
      for(int op=0;op<9;++op) {
        p.operation=op<5?0:uint32_t(op-4);p.tap=uint32_t(op%5);
        auto cb=[queue commandBuffer];
        if(!cb||!encode(cb,gp,ga,tex,s,p)||!encode(cb,lp,lo,tex,s,p)||!done(cb))return 2;
        auto region=MTLRegionMake2D(0,0,w,h);
        [ga getBytes:a.data() bytesPerRow:size_t(w)*bpp fromRegion:region mipmapLevel:0];
        [lo getBytes:b.data() bytesPerRow:size_t(w)*bpp fromRegion:region mipmapLevel:0];
        if(a!=b){fprintf(stderr,"FAIL actual 565 case scale=%g op=%d dst=%lu\n",scale,op,(unsigned long)out);return 1;}
        ++cases;pixels+=uint64_t(w)*h;
      }
    }
  }
  printf("PASS: %llu cases, %llu pixels per arm byte-identical (native RGBA8/B5G6R5 -> RGBA32F/RGBA8)\n",
         (unsigned long long)cases,(unsigned long long)pixels);
  // Observed post shaders: one-level RGBA8Unorm/RGBA8Snorm (including
  // signed fallback view), actual gradient bias -48/32=-1.5 and -32/32=-1,
  // or zero, effective linear clamp-to-edge/repeat and nearest mip with
  // either lodMax=FLT_MAX or 0.25. Exercise all 12 individual taps and
  // representative arithmetic, comparing raw float and packed output.
  uint64_t post_cases=0,post_pixels=0;
  for(auto in:{MTLPixelFormatRGBA8Unorm,MTLPixelFormatRGBA8Snorm})
    for(auto out:outputs) {
      auto ga=texture(dev,out,w,h,true),lo=texture(dev,out,w,h,true);
      auto gp=pipeline(dev,lib,@"p_grad12",out),lp=pipeline(dev,lib,@"p_lod12",out);
      if(!ga||!lo||!gp||!lp)return 2;
      const uint32_t bpp=out==MTLPixelFormatRGBA32Float?16:4;
      std::vector<uint8_t> a(size_t(w)*h*bpp),b(a.size());
      const std::array<std::array<uint32_t,2>,6> shapes={{{32,32},{160,90},{160,180},{320,720},{1280,720},{3840,2160}}};
      for(auto dims:shapes) { @autoreleasepool {
        auto tex=source(dev,in,dims[0],dims[1]);
        if(!tex)return 2;
        for(bool base:{false,true}) {
          auto s=makeSampler(dev,true,base?MTLSamplerAddressModeRepeat:MTLSamplerAddressModeClampToEdge,
                            MTLSamplerBorderColorTransparentBlack,false,base);
          if(!s)return 2;
          for(float grad:{1.0f,0.5f,std::exp2(-1.5f)})
            for(float scale:{0.0f,1.0f/3.0f,1.0f,3.5f,16.0f}) {
              Params p{simd_make_float2(scale/float(dims[0]),scale/float(dims[1])),
                       simd_make_float2(-0.125f,0.875f),
                       simd_make_float2(1.f/float(dims[0]),1.f/float(dims[1])),0,0,grad,0};
              for(unsigned op=0;op<15;++op) {
                p.operation=op<12?0u:op-11u;p.tap=op%12u;
                @autoreleasepool {
                  auto cb=[queue commandBuffer];
                  if(!cb||!encode(cb,gp,ga,tex,s,p)||!encode(cb,lp,lo,tex,s,p)||!done(cb))return 2;
                  auto region=MTLRegionMake2D(0,0,w,h);
                  [ga getBytes:a.data() bytesPerRow:size_t(w)*bpp fromRegion:region mipmapLevel:0];
                  [lo getBytes:b.data() bytesPerRow:size_t(w)*bpp fromRegion:region mipmapLevel:0];
                  if(a!=b){fprintf(stderr,"FAIL post srcfmt=%lu dstfmt=%lu size=%ux%u biasScale=%g coordScale=%g base=%d op=%u\n",
                      (unsigned long)in,(unsigned long)out,dims[0],dims[1],grad,scale,int(base),op);return 1;}
                }
                ++post_cases;post_pixels+=uint64_t(w)*h;
              }
            }
        }
      }}
    }
  printf("PASS post: %llu cases, %llu pixels per arm byte-identical (RGBA8Unorm/Snorm actual post dimensions, 12 taps, bias -48/-32/0)\n",
          (unsigned long long)post_cases,(unsigned long long)post_pixels);
  // Time the 12-tap downsample separately at the two actual post pitches,
  // scaled by 3 like the title. These are diagnostic GPU costs, not FPS.
  for(auto shape:std::array<std::array<uint32_t,4>,2>{{{3840,2160,960,540},{320,720,480,270}}}) {
    auto tex=source(dev,MTLPixelFormatRGBA8Unorm,shape[0],shape[1]);
    auto dest=texture(dev,MTLPixelFormatRGBA8Unorm,shape[2],shape[3],true,true);
    auto gp=pipeline(dev,lib,@"p_grad12",MTLPixelFormatRGBA8Unorm);
    auto lp=pipeline(dev,lib,@"p_lod12",MTLPixelFormatRGBA8Unorm);
    auto s=makeSampler(dev,true,MTLSamplerAddressModeClampToEdge,
                       MTLSamplerBorderColorTransparentBlack,false,false);
    if(!tex||!dest||!gp||!lp||!s)return 2;
    Params p{simd_make_float2(1.f/shape[2],1.f/shape[3]),simd_make_float2(0,0),
             simd_make_float2(1.f/shape[0],1.f/shape[1]),1,0,std::exp2(-1.5f),0};
    std::array<std::vector<double>,2> times;
    for(int i=0;i<18;++i)for(int j=0;j<2;++j) {
      int arm=(j+i)%2;auto cb=[queue commandBuffer];
      for(int k=0;k<8;++k)if(!encode(cb,arm?lp:gp,dest,tex,s,p))return 2;
      if(!done(cb))return 2;
      if(i>=2)times[arm].push_back((cb.GPUEndTime-cb.GPUStartTime)*1000/8);
    }
    for(auto& t:times)std::sort(t.begin(),t.end());
    printf("Timing post src=%ux%u dst=%ux%u 12 taps median ms/pass gradient %.4f LOD0 %.4f\n",
           shape[0],shape[1],shape[2],shape[3],times[0][times[0].size()/2],times[1][times[1].size()/2]);
  }
  // Warm and time equivalent 1536x1536 five-tap map output, a distinct
  // diagnostic—not proof of whole-game performance.
  for(auto fmt:inputs) {
    auto tex=source(dev,fmt,512,512);
    auto dest=texture(dev,MTLPixelFormatRGBA8Unorm,1536,1536,true,true);
    auto gp=pipeline(dev,lib,@"p_grad",MTLPixelFormatRGBA8Unorm);
    auto lp=pipeline(dev,lib,@"p_lod",MTLPixelFormatRGBA8Unorm);
    auto s=makeSampler(dev,true,MTLSamplerAddressModeClampToBorderColor,
                       MTLSamplerBorderColorTransparentBlack,false,true);
    if(!tex||!dest||!gp||!lp||!s)return 2;
    Params p{simd_make_float2(1.f/1536,1.f/1536),simd_make_float2(0,0),
             simd_make_float2(1.f/512,1.f/512),1,0,0.5f,0};
    std::array<std::vector<double>,2> times;
    for(int i=0;i<18;++i)for(int j=0;j<2;++j) {
      int arm=(j+i)%2;auto cb=[queue commandBuffer];
      for(int k=0;k<8;++k)if(!encode(cb,arm?lp:gp,dest,tex,s,p))return 2;
      if(!done(cb))return 2;
      if(i>=2)times[arm].push_back((cb.GPUEndTime-cb.GPUStartTime)*1000/8);
    }
    for(auto& t:times)std::sort(t.begin(),t.end());
    printf("Timing native fmt=%lu five taps median ms/pass gradient %.4f LOD0 %.4f\n",
            (unsigned long)fmt,times[0][times[0].size()/2],times[1][times[1].size()/2]);
  }
  return 0;
} }
