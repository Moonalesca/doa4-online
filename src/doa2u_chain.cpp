// Third-party code: DOA2U import patch (2026-11-04), used in DOA4 Online with its authors' permission; see THIRD_PARTY_NOTICES.md.
#include "doa2u_chain.h"
#include <algorithm>
#include <cmath>
#include <stdexcept>

#pragma clang fp contract(off)
namespace doa4::doa2u {
namespace {
void require(bool value,const char* text) { if(!value) throw std::runtime_error(text); }
template<class T> bool finite(const T& values) {
  return std::all_of(values.begin(),values.end(),[](float x){return std::isfinite(x);});
}
bool finite_node(const ChainNode& values) {
  for(size_t i=0;i<values.size();++i)if(i%4!=3 && !std::isfinite(values[i]))return false;
  return true;
}
void validate(const ChainConfig& c,std::span<const ChainNode> nodes,const ChainEnvironment& e) {
  require(!nodes.empty() && nodes.size()<=256,"invalid source chain length");
  require(finite(std::array{c.length,c.gravity,c.displacement,c.retention,c.rest_decay,c.alignment,c.wind_scale,c.step_cap})
      && c.length>0 && c.step_cap>=0,"invalid source chain coefficients");
  require(finite(e.anchor) && finite(e.rest) && finite(e.wind) && std::isfinite(e.floor),"invalid source chain environment");
  for(const auto& n:nodes) require(finite_node(n),"invalid source chain history");
  require(e.capsules.size()<=64,"too many source body constraints");
  for(size_t i=0;i<e.capsules.size();++i) {
    const auto& capsule=e.capsules[i];const auto& v=capsule.values;
    require(finite(capsule.world) && finite(capsule.inverse) && finite(v) && capsule.bone<256,
            "invalid source body constraint");
    require(capsule.shape>=1 && capsule.shape<=3,"unsupported source body constraint shape");
    if(capsule.shape==1)require(v[0]<=v[1] && v[2]<=v[3] && v[4]<=v[5],"invalid source rounded box");
    // A capsule segment may run backwards (v[4] > v[5]): DOA2U's own data holds such records (doa2u/lei20's head
    // capsule), and constrain_point projects in DOA2U's order, which is defined for them (DOA4 Online change).
    else if(capsule.shape==2) require(v[0]>=0 && v[0]<=2 && std::trunc(v[0])==v[0] && v[3]>=0,"invalid source capsule");
    else require(v[3]>=0,"invalid source sphere");
    if(i && capsule.bone==e.capsules[i-1].bone)
      require(capsule.world==e.capsules[i-1].world && capsule.inverse==e.capsules[i-1].inverse,"inconsistent source collision group frames");
  }
}
ChainVector load(const ChainNode& n,size_t at) { return {n[at],n[at+1],n[at+2]}; }
void store(ChainNode& n,size_t at,const ChainVector& v) { std::copy(v.begin(),v.end(),n.begin()+at); }
float square(const ChainVector& v) { return (v[0]*v[0]+v[1]*v[1])+v[2]*v[2]; }
ChainVector normalized(ChainVector v,float length) {
  const float q=square(v);
  if(q>0) { const double scale=double(length)/std::sqrt(double(q));for(auto& x:v)x=float(x*scale); }
  return v;
}
ChainVector point(const ChainVector& p,const ChainMatrix& m) {
  ChainVector out;
  for(size_t i=0;i<3;++i) out[i]=(p[0]*m[i]+p[1]*m[4+i])+(p[2]*m[8+i]+m[12+i]);
  return out;
}
bool constrain_point(ChainVector& p,const ChainConstraint& c) {
  const auto& v=c.values;std::array<double,3> d{};float radius;double magnitude;
  if(c.shape==2) {
    const int axis=int(v[0]);constexpr int cross[3][2]={{2,1},{0,2},{0,1}};
    const int u=cross[axis][0],w=cross[axis][1];
    // DOA2U 4C506's projection order: past the end -> end, else before the start -> start, else the point. Equal to
    // std::clamp(p,v[4],v[5]) when v[4] <= v[5]; also defined for a backwards segment, where std::clamp is not.
    const float along=p[axis]>v[5] ? v[5] : v[4]>p[axis] ? v[4] : p[axis];
    d[axis]=p[axis]-along;d[u]=p[u]-v[1];d[w]=double(p[w])-v[2];
    radius=v[3];magnitude=std::sqrt((d[axis]*d[axis]+d[w]*d[w])+d[u]*d[u]);
  } else {
    if(c.shape==1) {
      for(size_t i=0;i<3;++i)if(!(v[2*i]<p[i] && p[i]<v[2*i+1]))return false;
      radius=float((double(v[5])-v[4])*.5);
      for(size_t i=0;i<2;++i) d[i]=p[i]>double(v[2*i+1])-radius ? float(p[i]-(double(v[2*i+1])-radius)) :
          p[i]<double(v[2*i])+radius ? float(p[i]-(double(v[2*i])+radius)) : 0.;
      d[2]=p[2]-(double(v[4])+radius);
    } else {d[0]=p[0]-v[0];d[1]=p[1]-v[1];d[2]=double(p[2])-v[2];radius=v[3];}
    magnitude=std::sqrt((d[2]*d[2]+d[1]*d[1])+d[0]*d[0]);
  }
  if((c.shape==2?double(float(magnitude)):magnitude)>=radius)return false;
  const float stored=float(magnitude);const double factor=stored ? (double(radius)-stored)/stored : 1.;
  for(size_t i=0;i<3;++i)p[i]=float(p[i]+d[i]*factor);
  return true;
}
ChainVector body(const ChainVector& anchor,ChainVector direction,std::span<const ChainConstraint> capsules) {
  if(capsules.empty()) return direction;
  ChainVector end;for(size_t i=0;i<3;++i)end[i]=anchor[i]+direction[i];
  ChainVector local{};bool changed=false;
  for(size_t i=0;i<capsules.size();++i) {
    const auto& capsule=capsules[i];
    if(!i || capsule.bone!=capsules[i-1].bone) {local=point(end,capsule.inverse);changed=false;}
    changed=constrain_point(local,capsule)||changed;
    if(i+1==capsules.size() || (capsules[i+1].bone!=capsule.bone && changed))end=point(local,capsule.world);
  }
  // Original 4BFE0 does not restore the authored segment length after collision.
  for(size_t i=0;i<3;++i)direction[i]=end[i]-anchor[i];
  return direction;
}
ChainVector floor_segment(float anchor,float floor,float length,ChainVector v) {
  v[1]=std::clamp(v[1],-length,length);
  if(anchor+v[1]>=floor)return v;
  const float gap=floor-anchor;
  if(anchor<floor && gap>length)return {0,length,0};
  v[1]=0;if(v[0]==0 && v[2]==0)v[0]=1;
  v=normalized(v,float(std::sqrt(std::abs(length*length-gap*gap))));v[1]=gap;return v;
}
}
std::vector<ChainNode> ResetChain(const ChainConfig& c,std::span<const ChainNode> input,const ChainEnvironment& e) {
  validate(c,input,e);std::vector<ChainNode> out(input.begin(),input.end());
  auto anchor=e.anchor,rest=e.rest,prior=rest;
  float velocity=0.f-c.gravity*.5f;
  if(c.retention>=0 && c.retention<1)velocity/=1.f-c.retention;
  for(auto& node:out) {
    store(node,8,{0,velocity,0});store(node,12,{0,0,0});
    ChainVector v{rest[0],rest[1]+velocity,rest[2]};
    for(size_t i=0;i<3;++i) {v[i]=(prior[i]-v[i])*c.alignment+v[i];rest[i]*=c.rest_decay;}
    v=normalized(v,c.length);v=body(anchor,v,e.capsules);v=floor_segment(anchor[1],e.floor,c.length,v);
    store(node,0,anchor);store(node,4,v);
    for(size_t i=0;i<3;++i)anchor[i]+=v[i];prior=v;
    require(finite_node(node),"nonfinite source chain reset result");
  }
  return out;
}
std::vector<ChainNode> StepChain(const ChainConfig& c,std::span<const ChainNode> input,const ChainEnvironment& e) {
  validate(c,input,e);std::vector<ChainNode> out(input.begin(),input.end());if(!c.enabled)return out;
  auto anchor=e.anchor,rest=e.rest,wind=e.wind;for(auto& v:wind)v*=c.wind_scale;
  ChainVector prior{};bool first=true;
  for(auto& node:out) {
    auto old=load(node,0),direction=load(node,4),velocity=load(node,8),history=load(node,12);
    ChainVector delta,force;
    for(size_t i=0;i<3;++i) {
      delta[i]=(old[i]-anchor[i])+wind[i];
      velocity[i]=((velocity[i]+delta[i])-history[i])*c.retention;
    }
    velocity[1]-=c.gravity*.5f;store(node,8,velocity);store(node,12,delta);
    for(size_t i=0;i<3;++i) {force[i]=rest[i]+(delta[i]*c.displacement+velocity[i]);rest[i]*=c.rest_decay;}
    if(first)prior=rest;
    for(size_t i=0;i<3;++i)force[i]=(prior[i]-direction[i])*c.alignment+force[i];
    const float magnitude=std::sqrt(square(force));
    if(magnitude>c.step_cap) {const float scale=c.step_cap/magnitude;for(auto& v:force)v*=scale;}
    for(size_t i=0;i<3;++i)direction[i]+=force[i];
    direction=normalized(direction,c.length);direction=body(anchor,direction,e.capsules);
    direction=floor_segment(anchor[1],e.floor,c.length,direction);
    store(node,0,anchor);store(node,4,direction);
    for(size_t i=0;i<3;++i)anchor[i]+=direction[i];prior=direction;first=false;
    require(finite_node(node),"nonfinite source chain update result");
  }
  return out;
}
} // namespace doa4::doa2u
