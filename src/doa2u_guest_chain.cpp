// Third-party code: DOA2U import patch (2026-11-04), used in DOA4 Online with its authors' permission; see THIRD_PARTY_NOTICES.md.
#include "generated/default/dead_or_alive_4_funcs.h"
#include "doa2u_guest_chain.h"
#include <bit>
#include <cmath>
#include <stdexcept>
#include <fstream>

#pragma clang fp contract(off)
namespace doa4::doa2u {
namespace {
void require(bool ok,const char* text) {if(!ok)throw std::runtime_error(text);}
float value(uint8_t* base,uint32_t address) {return std::bit_cast<float>(REX_LOAD_U32(address));}
ChainVector vector(uint8_t* base,uint32_t address) {return {value(base,address),value(base,address+4),value(base,address+8)};}
ChainMatrix matrix(uint8_t* base,uint32_t address) {
  ChainMatrix m;for(unsigned i=0;i<16;++i)m[i]=value(base,address+4*i);return m;
}
ChainConstraint constraint(uint8_t* base,uint32_t address,uint32_t world,uint32_t inverse) {
  ChainConstraint result;result.bone=REX_LOAD_U8(address);result.shape=REX_LOAD_U8(address+1);
  for(unsigned i=0;i<6;++i)result.values[i]=value(base,address+4+i*4);
  if(result.bone<32) {result.world=matrix(base,world+result.bone*64);result.inverse=matrix(base,inverse+result.bone*64);}
  else {
    require(result.bone>=130 && result.bone<=137,"unsupported source auxiliary collision selector");
    constexpr uint32_t physical[8]={6,7,8,4,12,13,14,10};
    // Exact signed-axis rotations from original 4B920 / 4B8A0. Physics banks
    // precede the draw-only upper-arm twist policy; do not substitute 30/31.
    constexpr int columns[8][3]={{3,-1,-2},{-3,-1,2},{-3,2,1},{3,2,-1},
                                  {-3,1,-2},{3,1,2},{3,2,-1},{-3,2,1}};
    const auto index=result.bone-130;
    const auto w=matrix(base,world+physical[index]*64),inv=matrix(base,inverse+physical[index]*64);
    result.world=w;result.inverse=inv;
    for(unsigned axis=0;axis<3;++axis) {
      const int code=columns[index][axis];const auto source=unsigned(std::abs(code)-1);const float sign=code<0?-1.f:1.f;
      for(unsigned row=0;row<4;++row)result.world[axis*4+row]=sign*w[source*4+row];
      for(unsigned col=0;col<4;++col)result.inverse[col*4+axis]=sign*inv[col*4+source];
    }
  }
  return result;
}
}
bool HeadChainOutputSupported(uint16_t pattern_tag,uint16_t object,uint32_t main_normal,[[maybe_unused]] uint32_t alternate) {
  // DOA4's sub_823391D0 applies the alternate after the step; the hook never reads it (fix 2b, D4).
  return pattern_tag==0xfffe && object<256 && main_normal==0;
}
NativeHeadChain EvaluateNativeHeadChain(PPCContext& ctx,uint8_t* base,uint32_t descriptor,bool reset,
                                        const HeadChainTuning* tuning) {
  NativeHeadChain out{};out.descriptor=descriptor;out.reset=reset;
  out.owner=REX_LOAD_U32(descriptor+0x68);out.resource_index=REX_LOAD_U32(descriptor+0x6c);
  out.bone=REX_LOAD_U8(descriptor+1);
  const uint32_t count=REX_LOAD_U8(descriptor),binding=REX_LOAD_U32(descriptor+0x50),body=REX_LOAD_U32(descriptor+0x4c);
  require(count>0 && count<=32 && out.bone<=1 && REX_LOAD_U8(descriptor+2)==1 &&
      REX_LOAD_U32(descriptor+0x44)==0 && out.owner && out.resource_index<2 && binding && body,
      "unsupported source head-chain descriptor");
  require(HeadChainOutputSupported(REX_LOAD_U16(binding),REX_LOAD_U16(binding+2),
      REX_LOAD_U32(descriptor+0x60),REX_LOAD_U32(descriptor+0x64)),
      "source head chain requires direct head output without an extra normal program");
  const auto world=REX_LOAD_U32(out.owner+0x38700),inverse=REX_LOAD_U32(out.owner+0x38704);
  require(world && inverse,"source head-chain physical banks missing");
  out.world=matrix(base,world+out.bone*64);out.inverse=matrix(base,inverse+out.bone*64);
  for(unsigned i=0;i<64;++i) {
    if(REX_LOAD_U8(body+i*28+1)==255)break;
    out.constraints.push_back(constraint(base,body+i*28,world,inverse));
  }
  require(!out.constraints.empty() && REX_LOAD_U8(body+uint32_t(out.constraints.size())*28+1)==255,"unterminated source body constraints");
  out.timestep=value(base,out.owner+0x38730);
  require(std::isfinite(out.timestep) && out.timestep>=0 && out.timestep<=4,"unsupported source head-chain timestep");
  auto& c=out.config;
  c={value(base,descriptor+4),value(base,descriptor+8),value(base,descriptor+12),value(base,descriptor+16),
     value(base,descriptor+52)*out.timestep,value(base,descriptor+56)*out.timestep,
     1.f,value(base,descriptor+64)*out.timestep,true};
  if(tuning && tuning->override_dynamics) {
    c.displacement=tuning->displacement;
    c.retention=tuning->retention;
  }
  // Keep the target's effective timestep scaling. Canonical dt=1 is original
  // source behavior; nonunit dt is an explicit DOA4 environment adaptation.
  if(!reset)c.gravity*=out.timestep;
  out.anchor=vector(base,ctx.r1.u32+5664);
  if(reset) {
    out.rest=vector(base,ctx.r1.u32+5648);out.wind={0,0,0};out.floor=float(ctx.f23.f64);
  } else {
    const auto rest=vector(base,descriptor+36);const auto& m=out.world;
    for(unsigned i=0;i<3;++i)out.rest[i]=rest[0]*m[i]+(rest[1]*m[4+i]+rest[2]*m[8+i]);
    // Native 8256B518 has already supplied and scaled wind before this hook.
    out.wind=vector(base,out.owner+0x386f0);out.floor=value(base,ctx.r1.u32+5680);
  }
  if(tuning && (tuning->override_local_rest_x || tuning->override_local_rest_z)) {
    auto rest=vector(base,descriptor+36);
    if(tuning->override_local_rest_x) rest[0]=tuning->local_rest_x;
    if(tuning->override_local_rest_z) rest[2]=tuning->local_rest_z;
    const auto& m=out.world;
    for(unsigned i=0;i<3;++i)out.rest[i]=rest[0]*m[i]+(rest[1]*m[4+i]+rest[2]*m[8+i]);
  }
  out.nodes_address=REX_LOAD_U32(descriptor+0x48);require(out.nodes_address,"source head-chain nodes missing");
  out.before.resize(count);
  for(unsigned i=0;i<count;++i)for(unsigned k=0;k<16;++k)out.before[i][k]=value(base,out.nodes_address+i*64+k*4);
  const ChainEnvironment environment{out.anchor,out.rest,out.wind,out.floor,out.constraints};
  out.after=reset?ResetChain(c,out.before,environment):StepChain(c,out.before,environment);
  return out;
}
void CommitNativeHeadChain(uint8_t* base,const NativeHeadChain& state) {
  require(state.before.size()==state.after.size() && !state.after.empty(),"invalid source chain commit");
  for(unsigned i=0;i<state.after.size();++i)for(unsigned k=0;k<16;++k)if(k%4!=3)
    REX_STORE_U32(state.nodes_address+i*64+k*4,std::bit_cast<uint32_t>(state.after[i][k]));
}
void WriteNativeHeadChainSample(const std::filesystem::path& path,const NativeHeadChain& s,uint32_t frame,uint32_t call) {
  std::ofstream f(path,std::ios::binary);require(bool(f),"cannot open native chain capture");
  const auto integer=[&](uint32_t v){for(unsigned i=0;i<4;++i)f.put(char(v>>(8*i)));};
  const auto scalar=[&](float v){integer(std::bit_cast<uint32_t>(v));};
  const auto values=[&](const auto& array){for(float v:array)scalar(v);};
  f.write("D2GCH2\0",8);
  for(auto v:{uint32_t(s.before.size()),uint32_t(s.reset),s.descriptor,s.owner,s.resource_index,frame,call,
      std::bit_cast<uint32_t>(s.timestep),s.bone,s.nodes_address,uint32_t(s.constraints.size())})integer(v);
  const auto& c=s.config;
  values(std::array{c.length,c.gravity,c.displacement,c.retention,c.rest_decay,c.alignment,c.wind_scale,c.step_cap});
  values(s.anchor);values(s.rest);values(s.wind);scalar(s.floor);
  values(s.world);values(s.inverse);
  for(const auto& c:s.constraints){integer(c.bone);integer(c.shape);values(c.world);values(c.inverse);values(c.values);}
  for(const auto& node:s.before)values(node);
  for(const auto& node:s.after)values(node);
  require(bool(f),"cannot write native chain capture");
}
}
