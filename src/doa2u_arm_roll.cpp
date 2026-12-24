// Third-party code: DOA2U import patch (2026-11-04), used in DOA4 Online with its authors' permission; see THIRD_PARTY_NOTICES.md.
#include "doa2u_arm_roll.h"
#include <algorithm>
#include <bit>
#include <cmath>
#include <cstring>
#include <limits>
#include <numbers>
#include <set>
#include <stdexcept>
namespace doa4::doa2u {
namespace {
void require(bool v,const char* m){if(!v)throw std::runtime_error(m);}
const Object& object(const Surface& surface,uint32_t id){const auto i=std::find_if(surface.objects.begin(),surface.objects.end(),[&](const auto& o){return o.source_object==id;});require(i!=surface.objects.end(),"Arm roll source object missing");return *i;}
Matrix roll(double a){auto m=Identity();m[5]=m[10]=std::cos(a);m[6]=std::sin(a);m[9]=-m[6];return m;}
void normalize(Vec3& n){double l=0;for(double x:n)l+=x*x;require(std::isfinite(l),"Invalid rolled normal");if(l<=1e-24){n={1,0,0};return;}for(auto& x:n)x/=std::sqrt(l);}
void warp(std::vector<Vertex>& values,double start,double end,double a,double b){
  require(std::isfinite(start)&&std::isfinite(end)&&std::abs(end-start)>.001,"Degenerate roll interval");
  for(auto& v:values){const double t=std::clamp((v.position[0]-start)/(end-start),0.,1.);
    const double theta=a+(b-a)*t*t*(3-2*t),derivative=(b-a)*6*t*(1-t)/(end-start),c=std::cos(theta),s=std::sin(theta);
    const auto p=v.position,n=v.normal;v.position[1]=c*p[1]-s*p[2];v.position[2]=s*p[1]+c*p[2];
    v.normal[1]=c*n[1]-s*n[2];v.normal[2]=s*n[1]+c*n[2];
    v.normal[0]-=derivative*(-v.position[2]*v.normal[1]+v.position[1]*v.normal[2]);normalize(v.normal);
  }
}
}
ArmRollRules ReadArmRoll(std::span<const uint8_t> bytes,std::span<const uint8_t,32> hash,const Surface& surface){
  require(bytes.size()>=44&&bytes.size()<4096&&(std::memcmp(bytes.data(),"D2ROLL1\0",8)==0||std::memcmp(bytes.data(),"D2ROLL2\0",8)==0)&&std::equal(hash.begin(),hash.end(),bytes.begin()+8),"Invalid arm roll package identity");
  const bool version2=bytes[6]=='2';
  size_t at=40;auto word=[&](){require(at+4<=bytes.size(),"Truncated arm roll package");uint32_t w=0;for(unsigned j=0;j<4;++j)w|=uint32_t(bytes[at++])<<(8*j);return w;};
  auto scalar=[&](){const double f=std::bit_cast<float>(word());require(std::isfinite(f),"Nonfinite arm collar");return f;};
  const auto count=word();require(count==2,"Arm roll requires two humanoid sides");ArmRollRules rules;std::set<uint32_t> owned;
  for(unsigned i=0;i<count;++i){ArmRollRule r{};r.upper=word();r.forearm=word();r.raw=word();r.aligned=word();r.shoulder=word();r.elbow=word();r.arm=word();r.lower=word();r.wrist=word();r.native_input=word();
    r.upper_start=scalar();r.upper_end=scalar();r.lower_start=scalar();const auto n=word();require(n>=1&&n<=2,"Invalid forearm piece count");
    require(r.upper==(i?14u:8u)&&r.forearm==(i?10u:4u)&&r.raw==(i?31u:30u)&&r.aligned==(i?27u:26u),"Invalid roll frame ownership");
    require(std::abs(r.upper_end-r.upper_start)>.01&&(r.native_input==UINT32_MAX||r.native_input<256),"Invalid roll collar/input");
    for(auto id:{r.arm,r.lower,r.wrist})object(surface,id);
    if(r.shoulder!=UINT32_MAX)object(surface,r.shoulder);else require(version2,"Missing legacy shoulder");
    if(r.elbow!=UINT32_MAX){require(object(surface,r.elbow).bone1==r.forearm&&object(surface,r.elbow).bone2==r.upper,"Incompatible elbow surface");require(owned.insert(r.elbow).second,"Overlapping elbow ownership");}else require(version2,"Missing legacy elbow");
    require(object(surface,r.arm).kind==0,"Incompatible upper arm surface");
    require(owned.insert(r.arm).second,"Overlapping arm ownership");
    if(r.native_input!=UINT32_MAX)r.native_inputs.emplace(r.arm,r.native_input);
    for(unsigned j=0;j<n;++j){auto id=word();const auto& o=object(surface,id);require(owned.insert(id).second,"Overlapping forearm ownership");r.lower_parts.push_back(id);
      if(version2){auto input=word();if(input!=UINT32_MAX){require(input<256&&o.kind==0,"Invalid native forearm input");r.native_inputs.emplace(id,input);}}
    }
    require(r.lower_parts.front()==r.lower,"Missing primary forearm");rules.arms.push_back(r);
  }
  require(at==bytes.size(),"Trailing arm roll package data");return rules;
}
double PoseArmRoll(double principal){
  require(std::isfinite(principal),"Nonfinite arm roll phase");
  // Do not unwrap against a previous frame. A retained 2*pi becomes a real
  // twist between the fixed shoulder and wrist, even after the bones return.
  const auto angle=std::remainder(principal,2*std::numbers::pi);
  return angle==-std::numbers::pi?std::numbers::pi:angle;
}
ArmRollFrame PrepareArmRoll(const ArmRollRules& rules,const Surface& surface,const BoneBank& source){
  ArmRollFrame frame{};frame.raw=source;for(const auto& r:rules.arms)frame.raw[r.upper]=source[r.raw];
  for(size_t i=0;i<rules.arms.size();++i){const auto& r=rules.arms[i];const auto delta=Multiply(InverseAffine(frame.raw[r.upper]),source[r.aligned]);
    const auto angle=PoseArmRoll(std::atan2(delta[6],delta[5]));
    const auto wrist=Evaluate(object(surface,r.wrist),frame.raw,frame.raw[r.forearm]);
    const double direction=r.upper_end>r.upper_start?1.:-1.;double lower_end=std::numeric_limits<double>::infinity();
    for(const auto& v:wrist)lower_end=std::min(lower_end,direction*v.position[0]);
    for(auto part:r.lower_parts){const auto lower=Evaluate(object(surface,part),frame.raw,frame.raw[r.forearm]);
      for(const auto& w:wrist){double distance=std::numeric_limits<double>::infinity(),x=0;
        for(const auto& v:lower){double d=0;for(unsigned j=0;j<3;++j)d+=(v.position[j]-w.position[j])*(v.position[j]-w.position[j]);if(d<distance){distance=d;x=v.position[0];}}
        lower_end=std::min(lower_end,direction*x);
      }
    }
    lower_end*=direction;const double length=std::abs(lower_end-r.lower_start),upper_length=std::abs(r.upper_end-r.upper_start);
    if(!std::isfinite(length)||length<=.01||direction*(lower_end-r.lower_start)<=0){
      // Extreme arm/wrist fold: forearm interval collapsed past lower_start. Keep full roll on the upper arm
      // (which is guaranteed valid by ReadArmRoll) and leave elbow/forearm unrolled so draws never reject/flicker.
      frame.angles.push_back(angle);
      frame.lower_ends.push_back(r.lower_start+direction*.01);
      frame.elbow_angles.push_back(0.);
      continue;
    }
    frame.angles.push_back(angle);frame.lower_ends.push_back(lower_end);frame.elbow_angles.push_back(angle*length/(upper_length+length));
  }
  return frame;
}
std::vector<Vertex> EvaluateArmRoll(const ArmRollRules& rules,const ArmRollFrame& frame,const Object& o,const BoneBank& source,const Matrix& draw,std::span<const Vertex> native_input){
  for(size_t i=0;i<rules.arms.size();++i){const auto& r=rules.arms[i];
    if(o.source_object==r.elbow){auto bank=frame.raw;bank[r.upper]=Multiply(bank[r.upper],roll(frame.elbow_angles[i]));bank[r.forearm]=Multiply(bank[r.forearm],roll(frame.elbow_angles[i]));return Evaluate(o,bank,draw);}
    const bool arm=o.source_object==r.arm,lower=std::find(r.lower_parts.begin(),r.lower_parts.end(),o.source_object)!=r.lower_parts.end();
    if(!arm&&!lower)continue;const auto& base=frame.raw[arm?r.upper:r.forearm];std::vector<Vertex> values;
    if(r.native_inputs.contains(o.source_object)){require(native_input.size()==o.rest.size(),"Missing native sleeve input");values.assign(native_input.begin(),native_input.end());
      if(!arm){const auto to_base=Multiply(InverseAffine(base),frame.raw[o.bone1]);for(auto& v:values){v.position=Transform(to_base,v.position,true);v.normal=Transform(to_base,v.normal,false);}}
    }
    else values=Evaluate(o,frame.raw,base);
    warp(values,arm?r.upper_start:r.lower_start,arm?r.upper_end:frame.lower_ends[i],arm?frame.angles[i]:frame.elbow_angles[i],arm?frame.elbow_angles[i]:0.);
    const auto to_draw=Multiply(InverseAffine(draw),base);for(auto& v:values){v.position=Transform(to_draw,v.position,true);v.normal=Transform(to_draw,v.normal,false);}return values;
  }
  require(native_input.empty(),"Unowned native sleeve input");return Evaluate(o,source,draw);
}
} // namespace doa4::doa2u
