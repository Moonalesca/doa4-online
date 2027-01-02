// Compare actual upstream embedded texture_load_depth_unorm_cs scratch+blit
// to the exact production direct R32Float kernel. Actual scene size, every
// Endian32 mode and exhaustive 24-bit depth codes (nonzero guest offset).
// clang++ -std=c++20 -O2 -fobjc-arc -framework Foundation -framework Metal
//   -Iout/sdk-source/rexglue-sdk/include tests/macos/depth22_direct_load_gpu.mm
//   -o /tmp/depth22_direct_load_gpu && /tmp/depth22_direct_load_gpu
#import <Foundation/Foundation.h>
#import <Metal/Metal.h>
#include <dispatch/dispatch.h>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include "rex/graphics/metal/metal_depth22_direct_load.h"
#include "rex/graphics/metal/metal_load_shader_pipelines.h"
#include "rex/graphics/shaders/bytecode/metal/texture_load_depth_unorm_cs.h"
using namespace rex::graphics::metal;
static uint32_t Endian(uint32_t w,uint32_t e){
 if(e==1||e==2)w=((w&0x00FF00FFu)<<8)|((w&0xFF00FF00u)>>8);
 if(e==2||e==3)w=(w<<16)|(w>>16);
 return w;
}
// Independent Xenos CPU tiled address oracle for 32bpp.
static uint32_t Tile(uint32_t x,uint32_t y,uint32_t pitch){
 const uint32_t macro=((x>>5)+(y>>5)*(pitch>>5))<<9;
 const uint32_t micro=((x&7)+((y&14)<<2))<<2;
 const uint32_t off=macro+((micro&~15u)<<1)+(micro&15u)+((y&1)<<4);
 return ((off&~511u)<<3)+((y&16)<<7)+((off&448u)<<2)+
       (((((y&8)>>2)+(x>>3))&3)<<6)+(off&63u);
}
static bool Run(id<MTLDevice> device,id<MTLCommandQueue> queue,
                id<MTLComputePipelineState> family,id<MTLComputePipelineState> direct,
                uint32_t w,uint32_t h,uint32_t endian,bool exhaustive) {
 @autoreleasepool {
  const uint32_t pitch=w,rows=(h+31u)&~31u,upper=pitch*rows*4u;
  const uint32_t offset=4096u,row=w*4u,bytes=row*h;
  id<MTLBuffer> source=[device newBufferWithLength:uint64_t(offset)+upper options:MTLResourceStorageModeShared];
  id<MTLBuffer> scratch=[device newBufferWithLength:uint64_t(bytes)+256u options:MTLResourceStorageModePrivate];
  id<MTLBuffer> fa=[device newBufferWithLength:bytes options:MTLResourceStorageModeShared];
  id<MTLBuffer> dr=[device newBufferWithLength:bytes options:MTLResourceStorageModeShared];
  auto* desc=[MTLTextureDescriptor texture2DDescriptorWithPixelFormat:MTLPixelFormatR32Float width:w height:h mipmapped:NO];
  desc.storageMode=MTLStorageModePrivate;
  desc.usage=MTLTextureUsageShaderRead|MTLTextureUsageShaderWrite;
  id<MTLTexture> ft=[device newTextureWithDescriptor:desc],dt=[device newTextureWithDescriptor:desc];
  if(!source||!scratch||!fa||!dr||!ft||!dt)return false;
  auto* words=reinterpret_cast<uint32_t*>(static_cast<uint8_t*>(source.contents)+offset);
  uint32_t s=0x2E37A521u;
  for(uint32_t i=0;i<upper/4u;++i){
   s^=s<<13;s^=s>>17;s^=s<<5;
   const uint32_t n=exhaustive?i:(s&0xFFFFFFu);
   words[i]=Endian((n<<8)|(s>>24),endian);
  }
  MetalLoadShaderPipelines::LoadConstants c{};
  c.is_tiled_3d_endian_scale=1u|(endian<<2);
  c.guest_offset=offset;c.guest_pitch_aligned=pitch;
  c.size_blocks[0]=w;c.size_blocks[1]=h;c.size_blocks[2]=1;
  c.host_pitch=row;c.height_texels=h;
  const uint32_t params[4]={offset,pitch,endian,upper};
  id<MTLCommandBuffer> cb=[queue commandBuffer];
  id<MTLComputeCommandEncoder> e=[cb computeCommandEncoder];
  if(!e)return false;
  [e setComputePipelineState:family];[e setBytes:&c length:sizeof(c) atIndex:0];
  [e setBuffer:scratch offset:0 atIndex:1];[e setBuffer:source offset:0 atIndex:2];
  // Upstream depth family loads eight horizontal blocks per thread.
  [e dispatchThreadgroups:MTLSizeMake((w+31u)/32u,(h+31u)/32u,1)
      threadsPerThreadgroup:MTLSizeMake(4,32,1)];
  [e endEncoding];
  id<MTLBlitCommandEncoder> blit=[cb blitCommandEncoder];
  if(!blit)return false;
  [blit copyFromBuffer:scratch sourceOffset:0 sourceBytesPerRow:row
      sourceBytesPerImage:bytes sourceSize:MTLSizeMake(w,h,1) toTexture:ft
      destinationSlice:0 destinationLevel:0 destinationOrigin:MTLOriginMake(0,0,0)];
  [blit endEncoding];
  e=[cb computeCommandEncoder];if(!e)return false;
  [e setComputePipelineState:direct];[e setBuffer:source offset:0 atIndex:0];
  [e setBytes:&params length:sizeof(params) atIndex:1];[e setTexture:dt atIndex:0];
  [e dispatchThreads:MTLSizeMake(w,h,1) threadsPerThreadgroup:MTLSizeMake(8,8,1)];
  [e endEncoding];
  blit=[cb blitCommandEncoder];if(!blit)return false;
  [blit copyFromTexture:ft sourceSlice:0 sourceLevel:0 sourceOrigin:MTLOriginMake(0,0,0)
       sourceSize:MTLSizeMake(w,h,1) toBuffer:fa destinationOffset:0
       destinationBytesPerRow:row destinationBytesPerImage:bytes];
  [blit copyFromTexture:dt sourceSlice:0 sourceLevel:0 sourceOrigin:MTLOriginMake(0,0,0)
       sourceSize:MTLSizeMake(w,h,1) toBuffer:dr destinationOffset:0
       destinationBytesPerRow:row destinationBytesPerImage:bytes];
  [blit endEncoding];[cb commit];[cb waitUntilCompleted];
  if(cb.status!=MTLCommandBufferStatusCompleted){
    fprintf(stderr,"GPU failure: %s\n",cb.error.localizedDescription.UTF8String);return false;
  }
  const auto* a=static_cast<const uint32_t*>(fa.contents);
  const auto* b=static_cast<const uint32_t*>(dr.contents);
  uint64_t differences=0,cpu_diffs=0;
  for(uint32_t y=0;y<h;++y)for(uint32_t x=0;x<w;++x){
   const uint32_t i=y*w+x,tile=Tile(x,y,pitch);
   if(tile+4u>upper)return false;
   const uint32_t n=Endian(words[tile/4u],endian)>>8;
   const float expected=float(n+(n>>23))*5.9604644775390625e-8f;
   uint32_t exp_bits;std::memcpy(&exp_bits,&expected,4);
   differences+=a[i]!=b[i];
   cpu_diffs+=b[i]!=exp_bits;
  }
  printf("Depth22 %ux%u endian=%u exhaustive=%d family-v-direct=%llu CPU-v-direct=%llu /%u\n",
     w,h,endian,int(exhaustive),(unsigned long long)differences,(unsigned long long)cpu_diffs,w*h);
  return !differences&&!cpu_diffs;
 }
}
int main(){
 @autoreleasepool {
  id<MTLDevice> device=MTLCreateSystemDefaultDevice();if(!device)return 77;
  NSError* error=nil;
  dispatch_data_t data=dispatch_data_create(texture_load_depth_unorm_cs_metallib,
      sizeof(texture_load_depth_unorm_cs_metallib),nullptr, ^{});
  id<MTLLibrary> lib=[device newLibraryWithData:data error:&error];
  if(!lib){fprintf(stderr,"family library: %s\n",error.localizedDescription.UTF8String);return 1;}
  id<MTLComputePipelineState> family=[device newComputePipelineStateWithFunction:
      [lib newFunctionWithName:@"entry_xe"] error:&error];
  id<MTLLibrary> msl=[device newLibraryWithSource:
      [NSString stringWithUTF8String:kMetalDepth22DirectLoadMSL] options:nil error:&error];
  if(!msl){fprintf(stderr,"direct library: %s\n",error.localizedDescription.UTF8String);return 1;}
  id<MTLComputePipelineState> direct=[device newComputePipelineStateWithFunction:
      [msl newFunctionWithName:@"load_depth22_direct"] error:&error];
  if(!family||!direct){fprintf(stderr,"pipeline: %s\n",error.localizedDescription.UTF8String);return 1;}
  id<MTLCommandQueue> queue=[device newCommandQueue];if(!queue)return 1;
  bool ok=true;
  for(uint32_t e=0;e<4;++e)ok=Run(device,queue,family,direct,1280,720,e,false)&&ok;
  // A fully tiled 4096² resource covers all 2^24 possible depth codes.
  ok=Run(device,queue,family,direct,4096,4096,2,true)&&ok;
  return ok?0:1;
 }
}
