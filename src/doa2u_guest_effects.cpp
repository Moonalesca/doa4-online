// Third-party code: DOA2U import patch (2026-11-04), used in DOA4 Online with its authors' permission; see THIRD_PARTY_NOTICES.md.
#include "doa2u_guest_effects.h"
#include "generated/default/dead_or_alive_4_funcs.h"
#include "rollback/rb_announce.h"
#include <algorithm>
#include <array>
#include <bit>
#include <cmath>
#include <cstring>
#include <stdexcept>
#pragma clang fp contract(off)
namespace doa4::doa2u {
namespace {
using V=std::array<float,3>;using M=std::array<float,16>;
void require(bool v,const char* text){if(!v)throw std::runtime_error(text);}
float get(uint8_t* base,uint32_t p){return std::bit_cast<float>(REX_LOAD_U32(p));}
void put(uint8_t* base,uint32_t p,float v){REX_STORE_U32(p,std::bit_cast<uint32_t>(v));}
V vector(uint8_t* base,uint32_t p){return {get(base,p),get(base,p+4),get(base,p+8)};}
void vector(uint8_t* base,uint32_t p,const V& v){for(unsigned k=0;k<3;++k)put(base,p+k*4,v[k]);}
M matrix(uint8_t* base,uint32_t p){M m;for(unsigned k=0;k<16;++k)m[k]=get(base,p+k*4);return m;}
M identity(){M m{};m[0]=m[5]=m[10]=m[15]=1;return m;}
V transform(const M& m,const V& v,bool point){V out;for(unsigned k=0;k<3;++k)out[k]=((m[k]*v[0]+m[k+4]*v[1])+m[k+8]*v[2])+(point?m[k+12]:0.f);return out;}
uint32_t frame(uint8_t* base,uint32_t owner,uint8_t bone,bool inverse){require(bone<32 || bone==128,"effect parent frame");return bone==128?owner+(inverse?0x38430:0x381b0):REX_LOAD_U32(owner+(inverse?0x38704:0x38700))+bone*64;}
uint32_t random(uint8_t* base,uint32_t slot){auto seed=REX_LOAD_U32(slot);if(!seed)seed=1;seed=seed*214013u+2531011u;REX_STORE_U32(slot,seed);return (seed>>16)&32767;}
float sine(uint16_t angle){return float(std::sin(double(angle)*0.00009587379924285257));}
float cosine(uint16_t angle){return sine(uint16_t(angle+16384));}
M billboard(uint8_t* base){
 const auto y=uint16_t(REX_LOAD_U32(0x83031414)),x=uint16_t(-REX_LOAD_U32(0x83035CCC));
 const auto sy=sine(y),cy=cosine(y),sx=sine(x),cx=cosine(x);auto m=identity();
 m[0]=cy;m[2]=-sy;m[4]=sy*sx;m[5]=cx;m[6]=cy*sx;m[8]=sy*cx;m[9]=-sx;m[10]=cy*cx;return m;
}
void draw(PPCContext& ctx,uint8_t* base,uint32_t owner,uint32_t part,uint32_t object,const M& orientation,const V& position,float scale,float alpha){
 auto m=orientation;for(unsigned k=0;k<12;++k)m[k]*=scale;for(unsigned k=0;k<3;++k)m[k+12]=position[k];m[15]=1;
 for(unsigned k=0;k<16;++k)put(base,0x8319F2C0+k*4,m[k]);
 const auto saved=ctx;ctx.r1.u64-=256;REX_STORE_U32(ctx.r1.u32,saved.r1.u32);
 DOA4_RB_ANNOUNCE(base+ctx.r1.u32+80,16);
 std::memcpy(base+ctx.r1.u32+80,base+0x8319F2F0,16);
 REX_STORE_U32(ctx.r1.u32+108,REX_LOAD_U32(owner+0x3872c));REX_STORE_U32(ctx.r1.u32+116,REX_LOAD_U8(owner+0x38740));
 ctx.r3.u64=REX_LOAD_U32(owner+0x38708+part*4);ctx.r4.u64=object;ctx.f1.f64=alpha;
 ctx.r5.u64=REX_LOAD_U64(0x8319F2C0);ctx.r6.u64=REX_LOAD_U64(0x8319F2C8);ctx.r7.u64=REX_LOAD_U64(0x8319F2D0);ctx.r8.u64=REX_LOAD_U64(0x8319F2D8);ctx.r9.u64=REX_LOAD_U64(0x8319F2E0);ctx.r10.u64=REX_LOAD_U64(0x8319F2E8);
 sub_82335418(ctx,base);ctx=saved;
}
bool capsule(V& p,const std::array<float,6>& c){
 const int axis=int(c[0]);require(axis>=0&&axis<=2,"particle capsule axis");const int a=axis==0?2:0,b=axis==1?2:1;
 V delta{};delta[a]=p[a]-c[1];delta[b]=p[b]-c[2];delta[axis]=p[axis]>c[5]?p[axis]-c[5]:p[axis]<c[4]?p[axis]-c[4]:0;
 const auto length=std::sqrt((delta[axis]*delta[axis]+delta[b]*delta[b])+delta[a]*delta[a]);if(length>=c[3])return false;
 const auto scale=length==0?1.f:(c[3]-length)/length;for(unsigned k=0;k<3;++k)p[k]+=delta[k]*scale;return true;
}
void trail(PPCContext& ctx,uint8_t* base,uint32_t d,uint32_t owner,uint32_t part){
 const auto s=d+4,pool=REX_LOAD_U32(s+16);require(pool,"trail pool");const auto phase=REX_LOAD_U8(owner+0x38748);const bool enabled=phase==1;
 REX_STORE_U8(s,enabled);if(enabled&&phase!=REX_LOAD_U8(owner+2))REX_STORE_U16(s+2,0);
 if(!REX_LOAD_U32(owner+0x38738)){
  const auto count=REX_LOAD_U8(owner+16);require(count>0&&count<=32,"trail chain count");
  const auto nodes=REX_LOAD_U32(owner+88);require(nodes,"trail chain nodes");auto cursor=REX_LOAD_U8(s+1)&31u,p=pool+cursor*32;
  const auto tip=nodes+uint32_t(count-1)*64u;
  auto pos=vector(base,tip),segment=vector(base,tip+16);for(unsigned k=0;k<3;++k)pos[k]+=segment[k];vector(base,p,pos);
  if(enabled){static constexpr float sizes[]={1,2,3,2.3f,2,1.8f,1.7f,1.65f,1.61f,1.58f,1.55f};auto age=REX_LOAD_U16(s+2);float size;
   if(age<11){size=sizes[age];REX_STORE_U16(s+2,age+1);}else size=(float(random(base,s+52))*(1.f/32768.f))*.5f+1.f;
   put(base,p+20,size);put(base,p+16,std::bit_cast<float>(0x3f7fbe77u));
  }else for(auto off:{16u,20u}){auto value=get(base,pool+((cursor-1)&31)*32+off);if(value>0){value*=.8f;if(value<.001f)value=0;}put(base,p+off,value);}
  REX_STORE_U32(p+24,REX_LOAD_U16(s+4));REX_STORE_U8(s+1,(cursor+1)&31);
  const auto player=REX_LOAD_U8(owner+0x3873e);require(player<2,"trail player index");const auto hp=int16_t(REX_LOAD_U16(0x83029060+player*2));const auto step=.5f/float(std::clamp((int(hp)*32)/120,1,32));
  auto prior=(cursor-1)&31;for(auto off:{16u,20u})put(base,pool+prior*32+off,get(base,pool+prior*32+off)*.5f);
  for(unsigned i=0;i<31;++i){auto q=pool+((prior-i)&31)*32;for(auto off:{16u,20u})put(base,q+off,std::max(0.f,get(base,q+off)-step));}
 }
 const auto rotation=billboard(base);auto index=(REX_LOAD_U8(s+1)-1)&31;
 for(unsigned i=0;i<32;++i){auto p=pool+index*32,q=pool+((index-1)&31)*32;index=(index-1)&31;auto alpha=get(base,p+16),scale=get(base,p+20);if(alpha<=0||scale<=0)continue;
  auto pos=vector(base,p);draw(ctx,base,owner,part,REX_LOAD_U16(s+4),rotation,pos,scale,alpha);
  if(i!=31){auto other=vector(base,q);for(unsigned k=0;k<3;++k)pos[k]=(pos[k]+other[k])*.5f;draw(ctx,base,owner,part,REX_LOAD_U16(s+4),rotation,pos,(scale+get(base,q+20))*.5f,(alpha+get(base,q+16))*.5f);}
 }
}
void particles(PPCContext& ctx,uint8_t* base,uint32_t d,uint32_t owner,uint32_t part){
 const auto s=d+4,h=REX_LOAD_U32(s+56),pool=REX_LOAD_U32(s+60),objects=REX_LOAD_U32(s+64);require(h&&pool&&objects,"particle storage");
 const auto bone=REX_LOAD_U8(h),mode=REX_LOAD_U8(h+1),life=REX_LOAD_U8(h+2);require((mode==0||mode==2)&&life,"particle descriptor");
 const auto world=matrix(base,frame(base,owner,bone,false)),inverse=matrix(base,frame(base,owner,bone,true));const auto origin=transform(world,vector(base,h+48),true);
 const bool enabled=REX_LOAD_U8(owner+0x38748)==1,entered=enabled&&!REX_LOAD_U8(s);REX_STORE_U8(s,enabled);
 if(entered){put(base,s+8,0);for(unsigned i=0;i<16;++i)REX_STORE_U8(pool+i*48,0);}
 if(!REX_LOAD_U32(owner+0x38738)){
  std::array<float,6> bounds;for(unsigned k=0;k<6;++k)bounds[k]=get(base,h+68+k*4);
  for(unsigned i=0;i<16;++i){auto p=pool+i*48;if(!REX_LOAD_U8(p))continue;
   auto age=get(base,p+4)+get(base,s+4);put(base,p+4,age);if(uint16_t(int(age))>=life){if(!REX_LOAD_U8(h+3)){REX_STORE_U8(p,0);continue;}put(base,p+4,age-float(life));}
   auto alpha=get(base,p+8)+get(base,s+24),scale=get(base,p+12)+get(base,s+20);put(base,p+8,alpha);if(alpha<0){REX_STORE_U8(p,0);continue;}put(base,p+12,scale);if(scale<0){REX_STORE_U8(p,0);continue;}
   auto pos=vector(base,p+16),velocity=vector(base,p+32);for(unsigned k=0;k<3;++k)pos[k]+=velocity[k];auto local=transform(inverse,pos,true);if(capsule(local,bounds))pos=transform(world,local,true);vector(base,p+16,pos);
   velocity[1]+=get(base,s+16);const auto length=std::sqrt((velocity[2]*velocity[2]+velocity[1]*velocity[1])+velocity[0]*velocity[0]);
   if(length!=0){auto damping=std::max(0.f,1.f-get(base,s+28)/length);for(auto& v:velocity)v*=damping;}vector(base,p+32,velocity);
  }
  if(enabled){auto elapsed=get(base,s+8)+1.f;put(base,s+8,elapsed);if(elapsed>=get(base,s+12)){
   put(base,s+8,std::max(0.f,elapsed-get(base,s+12)));auto cursor=REX_LOAD_U8(s+1);require(cursor<16,"particle cursor");auto p=pool+cursor*48;
   if(!REX_LOAD_U8(p)){REX_STORE_U8(p,1);put(base,p+4,0);put(base,p+8,get(base,h+24));put(base,p+12,get(base,h+16));REX_STORE_U8(s+1,(cursor+1)%16);
    const auto spread=REX_LOAD_U16(h+44);require(spread,"particle random spread");auto a=uint16_t(int(random(base,s+52)%spread)-spread/2+REX_LOAD_U16(h+40)),b=uint16_t(int(random(base,s+52)%spread)-spread/2+REX_LOAD_U16(h+42));const auto speed=get(base,h+32);
    V velocity{(cosine(a)*sine(b))*speed,sine(a)*speed,(cosine(a)*cosine(b))*speed};velocity=transform(world,velocity,false);vector(base,p+16,origin);put(base,p+28,1.f);
    if(!entered)for(unsigned k=0;k<3;++k)velocity[k]+=(get(base,s+40+k*4)-origin[k])*get(base,s+36);vector(base,p+32,velocity);
   }
  }}vector(base,s+40,origin);
 }
 const auto orientation=mode==0?billboard(base):world;
 for(unsigned i=0;i<16;++i){auto p=pool+i*48;if(!REX_LOAD_U8(p))continue;const auto age=int(get(base,p+4));require(age>=0&&age<life,"particle frame extent");draw(ctx,base,owner,part,REX_LOAD_U16(objects+age*2),orientation,vector(base,p+16),get(base,p+12),get(base,p+8));}
}
}
void EvaluateSourceEffect(PPCContext& ctx,uint8_t* base,uint32_t descriptor,uint32_t kind){
 const auto saved=ctx;const auto host=ctx.fpscr.GetCSR();std::array<uint8_t,64> old;std::memcpy(old.data(),base+0x8319F2C0,64);
 struct Restore{PPCContext& c;PPCContext saved;uint32_t host;uint8_t* base;std::array<uint8_t,64>& m;~Restore(){c=saved;c.fpscr.SetCSR(host);DOA4_RB_ANNOUNCE(base+0x8319F2C0,64);std::memcpy(base+0x8319F2C0,m.data(),64);}} restore{ctx,saved,host,base,old};
 const auto owner=REX_LOAD_U32(descriptor+72),part=REX_LOAD_U32(descriptor+76);require(owner&&part<2,"effect ownership");
 if(kind==9)trail(ctx,base,descriptor,owner,part);else if(kind==12)particles(ctx,base,descriptor,owner,part);else throw std::runtime_error("effect family");
}
}
