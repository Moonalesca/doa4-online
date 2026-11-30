// Third-party code: DOA2U import patch (2026-11-04), used in DOA4 Online with its authors' permission; see THIRD_PARTY_NOTICES.md.
#include "doa2u_grid.h"
#include <algorithm>
#include <cstring>
#include <stdexcept>
namespace doa4::doa2u {
namespace {
void require(bool ok,const char* message){if(!ok)throw std::runtime_error(message);}
uint32_t le(std::span<const uint8_t> b,size_t at){require(at+4<=b.size(),"Truncated grid rules");return uint32_t(b[at])|uint32_t(b[at+1])<<8|uint32_t(b[at+2])<<16|uint32_t(b[at+3])<<24;}
}
std::array<uint8_t,56> GridSignature(std::span<const uint8_t> header){
  require(header.size()>=56,"Truncated grid header");std::array<uint8_t,56> result;
  std::copy_n(header.begin(),56,result.begin());result[0]=result[1]=0;
  std::fill(result.begin()+8,result.begin()+12,0);return result;
}
GridRules ReadGridRules(std::span<const uint8_t> bytes){
  require(bytes.size()>=44 && (std::memcmp(bytes.data(),"D2GRID1\0",8)==0 || std::memcmp(bytes.data(),"D2GRID2\0",8)==0),"Invalid source grid header");
  const bool extended=bytes[6]=='2';const auto count=le(bytes,40);require(count>0 && count<=32 && bytes.size()<=4*1024*1024,"Invalid source grid rule extent");
  GridRules out;std::copy_n(bytes.begin()+8,32,out.resource_hash.begin());
  size_t cursor=44;
  for(size_t i=0;i<count;++i){
    require(cursor<=bytes.size() && bytes.size()-cursor>=60,"Truncated grid rule");
    GridRule rule;rule.source=le(bytes,cursor);std::copy_n(bytes.begin()+cursor+4,56,rule.header.begin());cursor+=60;
    if(extended){
      auto map_size=le(bytes,cursor),offset_size=le(bytes,cursor+4);cursor+=8;
      require(map_size && map_size<=65536 && map_size%4==0 && offset_size && offset_size<=1048576 && offset_size%16==0 && cursor<=bytes.size() && bytes.size()-cursor>=map_size+offset_size,"Invalid grid payload identity");
      rule.mapping.assign(bytes.begin()+cursor,bytes.begin()+cursor+map_size);cursor+=map_size;
      rule.offsets.assign(bytes.begin()+cursor,bytes.begin()+cursor+offset_size);cursor+=offset_size;
    }
    const auto& h=rule.header;const unsigned object=unsigned(h[4])*256+h[5];
    require(rule.source && h==GridSignature(h) && (h[2]<32 || h[2]==128) && object<256 && h[6]>0 && h[6]<=28 && h[7]>=2 && h[7]<=24 && (h[14]&1),"Unsupported source grid rule");
    require(std::none_of(out.records.begin(),out.records.end(),[&](const auto& previous){return previous.source==rule.source || (previous.header==h && previous.mapping==rule.mapping && previous.offsets==rule.offsets);}),"Duplicate source grid rule");
    out.records.push_back(rule);
  }
  require(cursor==bytes.size(),"Unexpected grid rule tail");return out;
}
const GridRule* MatchGrid(const GridRules& rules,std::span<const uint8_t> header,const uint8_t* mapping,const uint8_t* offsets){
  const auto signature=GridSignature(header);
  const auto found=std::find_if(rules.records.begin(),rules.records.end(),[&](const auto& r){return r.header==signature &&
    (r.mapping.empty() || (mapping && offsets && std::memcmp(mapping,r.mapping.data(),r.mapping.size())==0 && std::memcmp(offsets,r.offsets.data(),r.offsets.size())==0));});
  return found==rules.records.end()?nullptr:&*found;
}
}
