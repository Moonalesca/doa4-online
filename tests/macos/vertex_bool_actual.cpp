#include <cstdio>
#include <cstdint>
#include <cstdlib>
#include <fstream>
#include <vector>
#include <array>
#include <map>
#include <set>
#include <string>
#include <algorithm>
#include <cstring>
#include <iterator>
#include "gpu/xenos/pipeline/shader/dxbc.h"
#include "rex/graphics/metal/metal_fetch_static_info.h"
using namespace rex::gpu;
using namespace rex::graphics::metal;
struct MySettings : XenosSettings { MySettings():XenosSettings(){} };
static uint32_t read32(const unsigned char* p){uint32_t n;std::memcpy(&n,p,4);return n;}
static uint64_t read64(const unsigned char*p){uint64_t n;std::memcpy(&n,p,8);return n;}
static std::vector<unsigned char> read(const char* p){std::ifstream f(p,std::ios::binary);return std::vector<unsigned char>(std::istreambuf_iterator<char>(f),{});}
int main(int argc,char**argv){
 if(argc!=4){puts("usage: actual <shader.xsh> <pipeline.xpso> <out-dir>");return 2;}
 const auto s=read(argv[1]),p=read(argv[2]);if(s.size()<8||p.size()<12||(p.size()-12)%364)return 2;
 if(read32(s.data())!=0x48534558u||read32(p.data())!=0x53504558u)return 2;
 std::map<uint64_t,std::vector<uint32_t>> shaders;
 for(size_t i=8;i+12<=s.size();){uint64_t hash=read64(&s[i]);uint32_t info=read32(&s[i+8]);i+=12;uint32_t n=info&0x7fffffffu;if(!n||n>65536||uint64_t(n)*4>s.size()-i)return 2;
 if(!(info>>31)&&Doa4VertexBoolExpected(hash)){auto& raw=shaders[hash];raw.resize(n);std::memcpy(raw.data(),&s[i],n*4u);}i+=n*4u;}
 std::map<uint64_t,std::set<uint64_t>> mod_values;
 for(size_t i=12;i+364<=p.size();i+=364){uint64_t vs=read64(&p[i+8]),vm=read64(&p[i+16]),ps=read64(&p[i+24]);if(read32(&p[i+80])!=2||!Doa4VertexBoolPair(vs,ps))continue;
 DXBCShaderTranslator::Modification mod(vm);uint32_t key=mod.vertex.metal_vertex_byte_orders;if((key&(1u<<16))&& !(key&~kMetalTwoVertexOrderBits))mod_values[vs].insert(vm);}
 if(mod_values.size()!=4u){fprintf(stderr,"fixture missing one or more required VS/PS pairs\n");return 2;}
 MySettings settings;DXBCOptions opts{};opts.use_structured_control_flow=true;
 for(auto&[hash,mods]:mod_values){auto it=shaders.find(hash);if(it==shaders.end())return 2;
  DXBCShader shader(rex::xenos::ShaderType::kVertex,hash,it->second.data(),it->second.size(),std::endian::big);
  rex::string::StringBuffer buffer;shader.AnalyzeUcode(buffer,"");const auto mask=Doa4VertexBoolMask(hash,shader.GetVertexBindings().size(),shader.GetConstantRegisterMap().bool_bitmap);
  printf("shader %016llX mask %08X vertices=%zu textures=%zu mods=%zu\n",(unsigned long long)hash,mask,shader.GetVertexBindings().size(),shader.GetTextureBindings().size(),mods.size());if(!mask)return 2;
  unsigned modnum=0;
  for(auto vm:mods){if(modnum>=2)break;++modnum;DXBCShaderTranslator::Modification base(vm);
   // All-zero, all-one and a deterministic mixed word, each obeying the proof mask.
   std::vector<uint32_t> words{0u,mask,mask&0x5555u,mask&0xAAAAu};
   // Exact live Heliport Tag VS words admitted by the optional late budget.
   if(hash==0xDFA00DACD3B85296ull)words.insert(words.end(),{0x2E2u,0x2E3u,0x622u,0x662u});
   for(uint32_t word:words){
    for(bool specialize:{false,true}){
     DXBCShaderTranslator tt(settings,opts,GraphicsProvider::GPUVendorID::kApple,true,false,false,true,3,3);
     const uint8_t signs[32]={};tt.SetMetalPlainFetchSigns(0,signs);
     auto mod=base;if(specialize)mod.vertex.metal_vertex_byte_orders=EncodeDoa4VertexBoolOrderKey(base.vertex.metal_vertex_byte_orders,mask,word);
     tt.SetMetalStaticBoolWord(specialize?mask:0u,specialize?word:0u);
     auto* tr=shader.GetOrCreateTranslation(mod.value);if(!tt.TranslateAnalyzedShader(*tr)||!tr->IsValid())return 3;
     const auto&binary=tr->GetTranslatedBinary();char stem[128];snprintf(stem,sizeof(stem),"/%016llX-%u-%08X-%c.dxbc",(unsigned long long)hash,modnum,word,specialize?'b':'a');
     std::ofstream out(std::string(argv[3])+stem,std::ios::binary);out.write((const char*)binary.data(),binary.size());
     printf("mod %u value %08X variant %d bytes %zu literal branches %u structured %d\n",modnum,word,specialize,binary.size(),tt.MetalStaticBoolConditionCount(),tt.StructuredControlFlowUsed());
     if(!tt.StructuredControlFlowUsed() || (specialize && !tt.MetalStaticBoolConditionCount()))return 4;
     shader.DestroyTranslation(mod.value);
    }
   }
  }
 }
 return 0;
}
