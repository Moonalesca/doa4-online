// True 2x MSAA dual scene + guest scatter fusion, actual kEdramMsl.
// Uses a real 2x rendered texture whose each channel is a different function
// of pixel and sample index. Compares old dual scene + packed resolve versus
// production fusion and independent CPU integer Xenos sample average,
// verifies both 640x720 columns, non-updated column, guest padding and guards,
// optional native forward. Optional --timing is indicative only.
// clang++ -O2 -std=c++17 -fobjc-arc -framework Foundation -framework Metal \
// -Iout/sdk-source/rexglue-sdk/include tests/macos/msaa_scene_fused_gpu.mm \
// -o /tmp/msaa-scene-fused-gpu
#import <Foundation/Foundation.h>
#import <Metal/Metal.h>
#include <rex/graphics/metal/metal_edram_msl.h>
#include <algorithm>
#include <vector>
#include <array>
#include <cstdio>
#include <cstring>
static uint32_t tiled(uint32_t x,uint32_t y,uint32_t pitch){
 uint32_t oi=(((((y>>5)*(pitch>>5))+(x>>5))<<6)|(((y>>1)&7)<<3)|(x&7))<<2;
 uint32_t bank=(y>>4)&1,pipe=((x>>3)&3)^(((y>>3)&1)<<1);
 return ((y&1)<<4)|(pipe<<6)|(bank<<11)|(oi&15)|(((oi>>4)&1)<<5)|(((oi>>5)&7)<<8)|((oi>>8)<<12);
}
static uint32_t avg(uint32_t a,uint32_t b){a&=255;b&=255;return (((a+b)<<2)+(a>>6)+(b>>6))>>3;}
static uint32_t pattern(uint32_t x,uint32_t y){
 return avg(x+y,13*x+17*y)|(avg(y,x)<<8)|(avg(x,y)<<16)|(avg(3*x+7*y,7*x+3*y)<<24);
}
int main(int argc,const char**argv){@autoreleasepool{
 id<MTLDevice> dev=MTLCreateSystemDefaultDevice();if(!dev||![dev supportsTextureSampleCount:2])return 77;
 auto queue=[dev newCommandQueue];NSError* err=nil;
 static const char* kFixture=R"MSL(
struct P2VertexOut {float4 position [[position]];};
vertex P2VertexOut p2_vs(uint vid [[vertex_id]]) {
 const float2 xy[3]={{-1,-1},{3,-1},{-1,3}};
 return {float4(xy[vid],0,1)};
}
fragment float4 p2_pattern(P2VertexOut in [[stage_in]], uint sample [[sample_id]]) {
  uint2 p=uint2(in.position.xy);
  uint4 bytes=(sample==0u ? uint4(p.x,p.y,p.x+p.y,3u*p.x+7u*p.y)
                          : uint4(p.y,p.x,13u*p.x+17u*p.y,7u*p.x+3u*p.y))&255u;
  return float4(bytes)/255.0f;
}
)MSL";
 NSString* code=[@"#define XE_EDRAM_TILE_WIDTH_SAMPLES 240u\n#define XE_EDRAM_TILE_HEIGHT_SAMPLES 48u\n#define XE_PAIR_HALF 1\n"
  stringByAppendingString:[NSString stringWithUTF8String:rex::graphics::metal::kEdramMsl]];
 code=[code stringByAppendingString:[NSString stringWithUTF8String:kFixture]];
 auto lib=[dev newLibraryWithSource:code options:nil error:&err];
 if(!lib){fprintf(stderr,"%s\n",err.localizedDescription.UTF8String);return 1;}
 auto cp=[&](NSString* n){auto p=[dev newComputePipelineStateWithFunction:[lib newFunctionWithName:n] error:&err];if(!p)fprintf(stderr,"%s: %s\n",n.UTF8String,err.localizedDescription.UTF8String);return p;};
 auto dual=cp(@"resolve_rgba8_scene_2x"),pack=cp(@"resolve_strip_packed"),packf=cp(@"resolve_pair_packed_fwd");
 id<MTLComputePipelineState> fused[2]={cp(@"resolve_msaa_scene_fused_2x"),cp(@"resolve_msaa_scene_fused_fwd_2x")};
 if(!dual||!pack||!packf||!fused[0]||!fused[1])return 1;
 constexpr uint32_t w=640,h=720,sw=1920,sh=2160,pitch=1280,offset=4096,scene_w=2*sw;
 uint32_t extent=0;
 for(unsigned y=0;y<h;y++)for(unsigned x=0;x<w;x++)extent=std::max(extent,tiled(x,y,pitch)+4u);
 const uint32_t bytes=offset+extent+4096;
 auto tex=[&](MTLPixelFormat fmt,NSUInteger width,NSUInteger height,bool array,MTLTextureUsage usage,MTLStorageMode storage){
   auto d=[MTLTextureDescriptor texture2DDescriptorWithPixelFormat:fmt width:width height:height mipmapped:NO];d.usage=usage;d.storageMode=storage;
   if(array){d.textureType=MTLTextureType2DArray;d.arrayLength=1;}
   return [dev newTextureWithDescriptor:d];
 };
 auto msd=[MTLTextureDescriptor texture2DDescriptorWithPixelFormat:MTLPixelFormatRGBA8Unorm width:sw height:sh+48 mipmapped:NO];
 msd.textureType=MTLTextureType2DMultisample;msd.sampleCount=2;msd.usage=MTLTextureUsageRenderTarget|MTLTextureUsageShaderRead;msd.storageMode=MTLStorageModePrivate;
 auto src=[dev newTextureWithDescriptor:msd];
 id<MTLTexture> strip[2],scene[2],fwd[2];id<MTLBuffer> guest[2];
 for(int i=0;i<2;i++){
  strip[i]=tex(MTLPixelFormatRGBA8Unorm,sw,sh,true,MTLTextureUsageShaderRead|MTLTextureUsageShaderWrite,MTLStorageModeShared);
  scene[i]=tex(MTLPixelFormatRGBA8Unorm,scene_w,sh,true,MTLTextureUsageShaderRead|MTLTextureUsageShaderWrite,MTLStorageModeShared);
  fwd[i]=tex(MTLPixelFormatRGBA8Uint,w,h,false,MTLTextureUsageShaderWrite,MTLStorageModeShared);
  guest[i]=[dev newBufferWithLength:bytes options:MTLResourceStorageModeShared];
  if(!strip[i]||!scene[i]||!fwd[i]||!guest[i])return 1;
 }
 if(!src)return 1;
 auto desc=[MTLRenderPipelineDescriptor new];desc.vertexFunction=[lib newFunctionWithName:@"p2_vs"];desc.fragmentFunction=[lib newFunctionWithName:@"p2_pattern"];desc.rasterSampleCount=2;desc.colorAttachments[0].pixelFormat=MTLPixelFormatRGBA8Unorm;
 auto gen=[dev newRenderPipelineStateWithDescriptor:desc error:&err];if(!gen){fprintf(stderr,"%s\n",err.localizedDescription.UTF8String);return 1;}
 auto fill=[queue commandBuffer];auto pd=[MTLRenderPassDescriptor renderPassDescriptor];pd.colorAttachments[0].texture=src;pd.colorAttachments[0].loadAction=MTLLoadActionClear;pd.colorAttachments[0].clearColor=MTLClearColorMake(0,0,0,0);pd.colorAttachments[0].storeAction=MTLStoreActionStore;
 auto r=[fill renderCommandEncoderWithDescriptor:pd];[r setRenderPipelineState:gen];[r setViewport:MTLViewport{0,0,sw,sh,0,1}];[r setScissorRect:MTLScissorRect{0,0,sw,sh}];[r drawPrimitives:MTLPrimitiveTypeTriangle vertexStart:0 vertexCount:3];[r endEncoding];[fill commit];[fill waitUntilCompleted];
 if(fill.status!=MTLCommandBufferStatusCompleted){fprintf(stderr,"fill fault %s\n",fill.error.localizedDescription.UTF8String);return 1;}
 uint32_t p[28]={};float neutral=1;memcpy(p+13,&neutral,4);
 p[2]=1;p[9]=4;p[11]=1;p[14]=w;p[15]=h;p[16]=6;p[17]=2;p[20]=1;p[21]=offset;p[22]=pitch;p[25]=extent;
 const uint32_t origins[4]={},rt=0;uint32_t sx=0,f[5]={1,0,w,h,0};
 auto encode=[&](id<MTLCommandBuffer> cb,int arm,int fw,int group){
  if(!arm){
   auto s=[cb computeCommandEncoder];[s setComputePipelineState:dual];[s setTexture:strip[0] atIndex:0];[s setTexture:src atIndex:1];[s setTexture:scene[0] atIndex:2];[s setBytes:origins length:sizeof(origins) atIndex:0];[s setBytes:&sx length:4 atIndex:1];
   NSUInteger tw=dual.threadExecutionWidth,th=std::min<NSUInteger>(8,dual.maxTotalThreadsPerThreadgroup/tw);
   [s dispatchThreads:MTLSizeMake(sw,sh,1) threadsPerThreadgroup:MTLSizeMake(tw,th,1)];[s endEncoding];
   auto k=[cb computeCommandEncoder];[k setComputePipelineState:fw?packf:pack];[k setTexture:(fw?src:strip[0]) atIndex:0];[k setBuffer:guest[0] offset:0 atIndex:1];[k setBytes:p length:sizeof(p) atIndex:2];
   if(fw){[k setTexture:fwd[0] atIndex:2];[k setBytes:f length:sizeof(f) atIndex:5];}
   [k dispatchThreadgroups:MTLSizeMake(w/8,h/8,1) threadsPerThreadgroup:MTLSizeMake(8,8,1)];[k endEncoding];
  }else{
   auto k=[cb computeCommandEncoder];auto ps=fused[fw];[k setComputePipelineState:ps];[k setTexture:strip[1] atIndex:0];[k setTexture:src atIndex:1];[k setTexture:scene[1] atIndex:2];[k setBuffer:guest[1] offset:0 atIndex:0];[k setBytes:p length:sizeof(p) atIndex:1];[k setBytes:&sx length:4 atIndex:2];
   if(fw){[k setTexture:fwd[1] atIndex:3];[k setBytes:f length:sizeof(f) atIndex:5];}
   NSUInteger tw=group?group:ps.threadExecutionWidth,th=std::min<NSUInteger>(8,ps.maxTotalThreadsPerThreadgroup/tw);
   [k dispatchThreads:MTLSizeMake(w,sh,1) threadsPerThreadgroup:MTLSizeMake(tw,th,1)];[k endEncoding];
  }
 };
 std::vector<uint32_t> sentinel(scene_w*sh,0xa5a5a5a5u),cpu_strip(sw*sh),cpu_fwd(w*h),oracle(bytes/4,0xa5a5a5a5u);
 for(unsigned y=0;y<sh;y++)for(unsigned x=0;x<sw;x++)cpu_strip[y*sw+x]=pattern(x,y);
 for(unsigned y=0;y<h;y++)for(unsigned x=0;x<w;x++){auto word=cpu_strip[(3*y+1)*sw+3*x+1];cpu_fwd[y*w+x]=word;oracle[(offset+tiled(x,y,pitch))/4]=word;}
 for(int fw=0;fw<2;fw++)for(auto shift:{0u,sw}){
  sx=shift;
  for(int i=0;i<2;i++){memset(guest[i].contents,0xa5,bytes);[scene[i] replaceRegion:MTLRegionMake2D(0,0,scene_w,sh) mipmapLevel:0 slice:0 withBytes:sentinel.data() bytesPerRow:scene_w*4 bytesPerImage:scene_w*sh*4];}
  auto cb=[queue commandBuffer];for(int a=0;a<2;a++)encode(cb,a,fw,0);
  [cb commit];[cb waitUntilCompleted];if(cb.status!=MTLCommandBufferStatusCompleted){fprintf(stderr,"fault %s\n",cb.error.localizedDescription.UTF8String);return 1;}
  for(int a=0;a<2;a++){
   std::vector<uint32_t> s(sw*sh),c(scene_w*sh),nf(w*h);
   [strip[a] getBytes:s.data() bytesPerRow:sw*4 bytesPerImage:sw*sh*4 fromRegion:MTLRegionMake2D(0,0,sw,sh) mipmapLevel:0 slice:0];
   [scene[a] getBytes:c.data() bytesPerRow:scene_w*4 bytesPerImage:scene_w*sh*4 fromRegion:MTLRegionMake2D(0,0,scene_w,sh) mipmapLevel:0 slice:0];
   if(s!=cpu_strip){for(size_t i=0;i<s.size();i++)if(s[i]!=cpu_strip[i]){fprintf(stderr,"strip mismatch a%d i%zu actual=%08x exp=%08x\n",a,i,s[i],cpu_strip[i]);break;}return 1;}
   for(unsigned y=0;y<sh;y++)for(unsigned x=0;x<scene_w;x++){auto wanted=(x>=sx&&x<sx+sw)?cpu_strip[y*sw+x-sx]:0xa5a5a5a5u;if(c[y*scene_w+x]!=wanted){fprintf(stderr,"scene mismatch shift%u x%u y%u\n",sx,x,y);return 1;}}
   if(memcmp(oracle.data(),guest[a].contents,bytes)){fprintf(stderr,"guest mismatch\n");return 1;}
   if(fw){[fwd[a] getBytes:nf.data() bytesPerRow:w*4 fromRegion:MTLRegionMake2D(0,0,w,h) mipmapLevel:0];if(nf!=cpu_fwd){fprintf(stderr,"forward mismatch\n");return 1;}}
  }
 }
 printf("pair fusion parity PASS true 2x MSAA, both scene columns, optional forward, full output/unaltered column/guest padding and independent Xenos integer sample average\n");fflush(stdout);
 if(argc>1)for(int fw=0;fw<2;fw++){
  sx=0;
  std::array<std::array<std::vector<double>,2>,2> t;
  for(int round=0;round<9;round++)for(int i=0;i<2;i++){int a=(round+i)%2;for(int g=0;g<2;g++){@autoreleasepool {
    if(!a&&g)continue;
    auto cb=[queue commandBuffer];for(int n=0;n<10;n++)encode(cb,a,fw,g?8:0);[cb commit];[cb waitUntilCompleted];if(cb.status!=MTLCommandBufferStatusCompleted)return 1;
    if(round>1)t[a][g].push_back((cb.GPUEndTime-cb.GPUStartTime)*1000.0/10.);
  }}}
  for(int a=0;a<2;a++)for(int g=0;g<2;g++){auto &v=t[a][g];if(v.empty())continue;std::sort(v.begin(),v.end());printf("msaa pair forward=%d arm=%d group=%d median=%.5f min=%.5f max=%.5f ms\n",fw,a,g,v[v.size()/2],v.front(),v.back());}
 }
 return 0;
}}
