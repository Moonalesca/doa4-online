// Third-party code: DOA2U import patch (2026-11-04), used in DOA4 Online with its authors' permission; see THIRD_PARTY_NOTICES.md.
#include "doa2u_surface.h"

#include <algorithm>
#include <bit>
#include <cmath>
#include <stdexcept>

namespace doa4::doa2u {
namespace {
using FMatrix = std::array<float,16>;
using FVec = std::array<float,3>;
float Constant(uint32_t bits) { return std::bit_cast<float>(bits); }
FMatrix Floats(const Matrix& input) {
  FMatrix out;
  for(size_t i=0;i<16;++i) {
    out[i]=float(input[i]);
    if(!std::isfinite(out[i])) throw std::runtime_error("Nonfinite DOA2U alias input");
  }
  return out;
}
Matrix Doubles(const FMatrix& input) { Matrix out; std::copy(input.begin(),input.end(),out.begin());return out; }
FMatrix RotationProduct(const FMatrix& a,const FMatrix& b) {
  auto out=a;
  // 285180: three products, two ordered SSE additions, no fused operations.
  for(size_t c=0;c<3;++c) for(size_t r=0;r<4;++r)
    out[c*4+r]=(a[r]*b[c*4]+a[4+r]*b[c*4+1])+a[8+r]*b[c*4+2];
  return out;
}
FMatrix Align(const FMatrix& hand,const FMatrix& forearm) {
  // 285840/2858E3: align the hand X axis with the forearm X axis.
  FVec v{hand[1]*forearm[2]-hand[2]*forearm[1],
         hand[2]*forearm[0]-hand[0]*forearm[2],
         hand[0]*forearm[1]-hand[1]*forearm[0]};
  const float cosine=(hand[0]*forearm[0]+hand[2]*forearm[2])+hand[1]*forearm[1];
  auto out=Floats(Identity());
  if(cosine+1.f<=Constant(0x26901d7d)) return out;
  const float reciprocal=1.f/(1.f+cosine);
  for(size_t c=0;c<3;++c) for(size_t r=0;r<3;++r)
    out[c*4+r]=(reciprocal*v[c])*v[r]+(c==r?cosine:0.f);
  // Preserve the source product order for symmetric entries.
  out[4]=out[1]=(reciprocal*v[1])*v[0];
  out[8]=out[2]=(reciprocal*v[2])*v[0];
  out[9]=out[6]=(reciprocal*v[2])*v[1];
  out[1]+=v[2];out[4]-=v[2];out[2]-=v[1];out[8]+=v[1];out[6]+=v[0];out[9]-=v[0];
  return out;
}
float SourceAtan(float value) {
  // 283370: original rational approximation and range reduction. The x86
  // oracle's reciprocal estimate is rounded division; retain that arithmetic.
  const bool inverse=std::abs(value)>1.f;
  const float x=inverse?1.f/value:value;
  const float square=x*x;
  float denominator=(1.f/(Constant(0x3fa3cf0f)+square))*Constant(0xbdbbb0f6);
  denominator+=Constant(0x400c9f34)+square;
  denominator=(1.f/denominator)*Constant(0xbfb2a61f);
  denominator+=Constant(0x40da37c2)+square;
  denominator=(1.f/denominator)*Constant(0xc2bcc9b1);
  denominator+=Constant(0x41e1a443)+square;
  const float result=(x*Constant(0x414e36d1))*(1.f/denominator);
  return inverse?std::copysign(Constant(0x3fc90fdb),value)-result:result;
}
float SourceAtan2(float y,float x) {
  float out=SourceAtan(y/x);
  if(std::signbit(x)) out+=std::copysign(Constant(0x40490fdb),y);
  return out;
}
std::array<float,2> SourceSinCos(float angle) {
  // 283110: the authored polynomial, not the C library trigonometric functions.
  const float phase=std::abs(angle)*Constant(0x3f22f983);
  auto wave=[](float phase,bool negative) {
    const auto quadrant=uint32_t(phase);
    float x=phase-float(quadrant);
    if(quadrant&1) x=1.f-x;
    if(bool(quadrant&2)!=negative) x=-x;
    const float square=x*x;
    float out=square*Constant(0xbb996966)+Constant(0x3da335e3);
    out=out*square+Constant(0xbf255de7);
    out=out*square+Constant(0x3fc90fdb);
    return out*x;
  };
  return {wave(phase,std::signbit(angle)),wave(phase+1.f,false)};
}
FMatrix HalfBlend(const FMatrix& first,const FMatrix& second) {
  // 2859C0/285B40: transpose(first) * second, axis-angle half rotation,
  // then first * rotation, with independently interpolated translation.
  auto transpose=first;
  for(size_t c=0;c<3;++c) for(size_t r=0;r<3;++r) transpose[c*4+r]=first[r*4+c];
  const auto relative=RotationProduct(transpose,second);
  FVec axis{relative[6]-relative[9],relative[8]-relative[2],relative[1]-relative[4]};
  const float square=(axis[0]*axis[0]+axis[1]*axis[1])+axis[2]*axis[2];
  float length=square;
  if(square>0.f) {
    // 282F50 applies one Newton step to rsqrtss. Rounded reciprocal sqrt
    // matches the retained original-execution oracle; preserve its step order.
    const float estimate=1.f/std::sqrt(square);
    const float inverse=estimate*1.5f-(((square*estimate)*estimate)*estimate)*.5f;
    length=float(1.0/double(inverse));
    for(auto& x:axis) x=float(double(inverse)*double(x));
  }
  const float cosine=float(((double(relative[10])+relative[5]+relative[0])-1.0)*.5);
  const float angle=SourceAtan2(length*.5f,cosine)*.5f;
  const auto trig=SourceSinCos(angle);const float sine=trig[0],c=trig[1],one=1.f-c;
  const FVec s{axis[0]*sine,axis[1]*sine,axis[2]*sine};
  auto rotation=Floats(Identity());
  for(size_t col=0;col<3;++col) for(size_t row=0;row<3;++row)
    rotation[col*4+row]=(axis[col]*one)*axis[row]+(col==row?c:0.f);
  rotation[1]+=s[2];rotation[4]-=s[2];rotation[2]-=s[1];rotation[8]+=s[1];rotation[6]+=s[0];rotation[9]-=s[0];
  auto out=RotationProduct(first,rotation);
  for(size_t i=12;i<15;++i) out[i]=(second[i]-first[i])*.5f+first[i];
  return out;
}
}  // namespace

std::array<uint16_t,3> SourceMatrixAngles(const Matrix& matrix,float singular_epsilon) {
  const auto m=Floats(matrix);
  const auto angle=[](float y,float x){const float v=SourceAtan2(y,x)*Constant(0x4622f983);return std::isfinite(v)?int32_t(v):INT32_MIN;};
  const float length=std::sqrt(m[6]*m[6]+m[10]*m[10]);
  if(length<=singular_epsilon)return {uint16_t(angle(m[2]>0?-m[4]:m[4],m[5])),uint16_t(m[2]>0?-16384:16384),0};
  return {uint16_t(angle(m[6],m[10])),uint16_t(0u-uint32_t(angle(m[2],length))),uint16_t(angle(m[1],m[0]))};
}

std::array<Matrix,2> ForearmAliases(const Matrix& final_forearm,const Matrix& hand,bool extra_blend) {
  const auto forearm=Floats(final_forearm),hand_f=Floats(hand);
  auto aligned=RotationProduct(Align(hand_f,forearm),hand_f);
  for(size_t i=12;i<16;++i) aligned[i]=forearm[i];
  auto alias=extra_blend?HalfBlend(forearm,aligned):forearm;
  for(size_t i=12;i<16;++i) aligned[i]=hand_f[i];
  return {Doubles(alias),Doubles(aligned)};
}
BoneBank AdaptPhysicalFrames(const Surface& surface,const BoneBank& native) {
  auto result=native;
  for(const auto& alias:surface.native_aliases) result[alias[0]]=native[alias[1]];
  if(surface.forearm_frames) {
    for(const auto& bones:{std::array<size_t,4>{4,5,24,28},{10,11,25,29}}) {
      const auto frames=ForearmAliases(native[bones[0]],native[bones[1]],surface.joint_frame_flags!=0);
      result[bones[2]]=frames[0];result[bones[3]]=frames[1];
    }
  }
  return result;
}
}  // namespace doa4::doa2u
