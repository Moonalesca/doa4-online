// Third-party code: DOA2U import patch (2026-11-04), used in DOA4 Online with its authors' permission; see THIRD_PARTY_NOTICES.md.
#include "doa2u_guest_accessory.h"
#include "doa2u_surface.h"
#include "generated/default/dead_or_alive_4_funcs.h"
#include "rollback/rb_announce.h"
#include <array>
#include <algorithm>
#include <bit>
#include <cstring>
#include <stdexcept>
namespace doa4::doa2u {
std::vector<uint8_t> AccessorySignature(uint8_t* base,uint32_t descriptor,uint32_t kind){
 if(kind==7){auto s=descriptor+4;auto n=REX_LOAD_U16(s+10);if(n<61||n>256)return {};std::vector<uint8_t> out{base[s+10],base[s+11]};for(auto pair:{std::array<uint32_t,2>{56,18},{44,n*6u},{48,n*6u},{52,n*6u},{60,6},{64,48}}){auto p=REX_LOAD_U32(s+pair[0]);if(!p)return {};out.insert(out.end(),base+p,base+p+pair[1]);}return out;}
 if(kind==9){std::vector<uint8_t> out(8);out[2]=REX_LOAD_U8(descriptor+8);out[3]=REX_LOAD_U8(descriptor+9);return out;}
 if(kind==12){auto p=REX_LOAD_U32(descriptor+60);if(!p)return {};auto n=REX_LOAD_U8(p+2);auto map=REX_LOAD_U32(p+64);if(!n||!map)return {};std::vector<uint8_t> out(base+p,base+p+92);std::fill_n(out.begin()+64,4,0);out.insert(out.end(),base+map,base+map+n*2);return out;}
 if(kind==8){auto p=REX_LOAD_U32(descriptor+16);if(!p)return {};return {base+p,base+p+64};}
 if(kind==0){std::vector<uint8_t> out(52);std::memcpy(out.data()+1,base+descriptor+2,3);std::memcpy(out.data()+4,base+descriptor+36,24);std::memcpy(out.data()+28,base+descriptor+64,12);std::memcpy(out.data()+44,base+descriptor+12,6);std::memcpy(out.data()+50,base+descriptor+10,2);return out;}
 return {};
}
void EmitAccessoryDraw(PPCContext& ctx,uint8_t* base,uint32_t descriptor,uint32_t kind,uint32_t stage){
 if((kind!=0 && kind!=8) || (kind==8 && (stage>=3 || REX_LOAD_U8(descriptor)!=8)))throw std::runtime_error("unsupported source accessory draw");
 if(kind==0 && (!REX_LOAD_U8(descriptor+1) || REX_LOAD_U8(descriptor)==3))return;
 const auto saved=ctx;const auto host=ctx.fpscr.GetCSR();std::array<uint8_t,64> matrix{};std::memcpy(matrix.data(),base+0x8319F2C0,64);
 struct Restore {PPCContext& ctx;PPCContext saved;uint32_t host;uint8_t* base;std::array<uint8_t,64>& matrix;
  ~Restore(){ctx=saved;ctx.fpscr.SetCSR(host);DOA4_RB_ANNOUNCE(base+0x8319F2C0,64);std::memcpy(base+0x8319F2C0,matrix.data(),64);}} restore{ctx,saved,host,base,matrix};
 // DOA4 Online: the patch stored SourceMatrixAngles(descriptor+144) into the guest descriptor's angles at +18/+20/+22
 // here (kind 0, stage 0). Removed (DOA2U phase 2 deviation 5): no host code reads them, and the draw below takes the
 // +144 matrix itself.
 const auto owner=REX_LOAD_U32(descriptor+(kind==0?128:72)),part=REX_LOAD_U32(descriptor+(kind==0?132:76));
 if(!owner || part>1)throw std::runtime_error("invalid source accessory ownership");
 const auto holder=REX_LOAD_U32(owner+0x38708+part*4);if(!holder)throw std::runtime_error("missing accessory model");
 static constexpr uint32_t offsets[]={2,26,50};
 if(kind==0){DOA4_RB_ANNOUNCE(base+0x8319F2C0,64);std::memcpy(base+0x8319F2C0,base+descriptor+144,64);}
 ctx.r1.u64-=256;REX_STORE_U32(ctx.r1.u32,saved.r1.u32);
 DOA4_RB_ANNOUNCE(base+ctx.r1.u32+80,16);
 std::memcpy(base+ctx.r1.u32+80,base+0x8319F2F0,16);
 REX_STORE_U32(ctx.r1.u32+100,REX_LOAD_U32(owner+0x3872c));REX_STORE_U32(ctx.r1.u32+108,REX_LOAD_U8(owner+0x38740));
 ctx.r3.u64=holder;ctx.r4.u64=kind==0?REX_LOAD_U16(descriptor+10):REX_LOAD_U16(REX_LOAD_U32(descriptor+16)+offsets[stage]);
 ctx.r5.u64=REX_LOAD_U64(0x8319F2C0);ctx.r6.u64=REX_LOAD_U64(0x8319F2C8);
 ctx.r7.u64=REX_LOAD_U64(0x8319F2D0);ctx.r8.u64=REX_LOAD_U64(0x8319F2D8);
 ctx.r9.u64=REX_LOAD_U64(0x8319F2E0);ctx.r10.u64=REX_LOAD_U64(0x8319F2E8);
 sub_82334FE8(ctx,base);
}
}
