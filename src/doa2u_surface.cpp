// Third-party code: DOA2U import patch (2026-11-04), used in DOA4 Online with its authors' permission; see THIRD_PARTY_NOTICES.md.
#include "doa2u_surface.h"

#include <algorithm>
#include <bit>
#include <cmath>
#include <cstring>
#include <limits>
#include <stdexcept>

namespace doa4::doa2u {
namespace {
void Require(bool condition, const char* message) {
  if (!condition) throw std::runtime_error(message);
}
bool Finite(const Vec3& v) {
  return std::all_of(v.begin(), v.end(), [](double x) { return std::isfinite(x); });
}
double Dot(const Vec3& a, const Vec3& b) {
  return a[0]*b[0] + a[1]*b[1] + a[2]*b[2];
}
Vec3 Normalize(Vec3 v) {
  const double length = std::sqrt(Dot(v, v));
  Require(Finite(v) && std::isfinite(length) && length >= 1e-12,
          "DOA2U degenerate spline axis");
  for (auto& x : v) x /= length;
  return v;
}
void CheckMatrix(const Matrix& m) {
  Require(std::all_of(m.begin(), m.end(), [](double x) { return std::isfinite(x); }),
          "DOA2U nonfinite frame");
  Require(std::abs(m[3]) < 1e-6 && std::abs(m[7]) < 1e-6 &&
          std::abs(m[11]) < 1e-6 && std::abs(m[15]-1) < 1e-6,
          "DOA2U frame is not affine");
}
class Reader {
 public:
  explicit Reader(std::span<const uint8_t> b) : bytes(b) {}
  uint32_t Word() {
    Require(at <= bytes.size() && bytes.size()-at >= 4, "Truncated DOA2U surface");
    const auto* p = bytes.data()+at; at += 4;
    return uint32_t(p[0]) | uint32_t(p[1])<<8 | uint32_t(p[2])<<16 | uint32_t(p[3])<<24;
  }
  Vec3 Vector() {
    Vec3 v{std::bit_cast<float>(Word()), std::bit_cast<float>(Word()),
           std::bit_cast<float>(Word())};
    Require(Finite(v), "Nonfinite DOA2U authored value");
    return v;
  }
  std::span<const uint8_t> bytes;
  size_t at = 8;
};
}  // namespace

Surface ReadSurface(std::span<const uint8_t> bytes) {
  Require(bytes.size() >= 12 && bytes.size() <= 64*1024*1024 &&
          (std::memcmp(bytes.data(), "D2SURF1\0", 8) == 0 ||
           std::memcmp(bytes.data(), "D2SURF2\0", 8) == 0 ||
           std::memcmp(bytes.data(), "D2SURF3\0", 8) == 0), "Invalid DOA2U surface header");
  const bool version2=bytes[6]>='2',version3=bytes[6]=='3';
  Reader r(bytes);
  const auto count = r.Word();
  Require(count > 0 && count <= 256, "Invalid DOA2U object count");
  Surface result;
  if(version3) {
    result.forearm_frames=true;
    result.joint_frame_flags=r.Word();
    Require(result.joint_frame_flags<=3,"Invalid DOA2U joint frame flags");
  }
  if(version2) {
    result.native_aliases.clear();
    const auto aliases=r.Word();
    Require(aliases<=32,"Invalid DOA2U alias count");
    for(uint32_t i=0;i<aliases;++i) {
      std::array<uint32_t,2> alias{r.Word(),r.Word()};
      Require(alias[0]<32 && alias[1]<32 && std::none_of(result.native_aliases.begin(),result.native_aliases.end(),
              [&](const auto& previous){return previous[0]==alias[0];}),"Invalid DOA2U native alias");
      Require(!version3 || (alias[0]!=24 && alias[0]!=25 && alias[0]!=28 && alias[0]!=29),
              "Copy alias conflicts with source forearm frames");
      result.native_aliases.push_back(alias);
    }
  }
  for (uint32_t i = 0; i < count; ++i) {
    Object o{};
    o.source_object=r.Word(); o.bone1=r.Word(); o.bone2=r.Word(); o.kind=r.Word();
    const auto vertices=r.Word(), groups=r.Word();
    Require(o.bone1<32 && o.bone2<32 && o.kind<=(version2?2u:1u) && vertices>0 && vertices<=100000 &&
            groups<=256 && (o.kind==1 || groups==0), "Unsupported DOA2U object layout");
    Require(std::none_of(result.objects.begin(), result.objects.end(), [&](const Object& other) {
      return other.source_object == o.source_object;
    }), "Duplicate DOA2U source object");
    for (auto& control : o.controls) control=r.Vector();
    for (uint32_t j=0; j<vertices; ++j) o.rest.push_back({r.Vector(), r.Vector()});
    if(o.kind==2) for(uint32_t j=0;j<vertices;++j) {
      const auto weight=std::bit_cast<float>(r.Word());
      Require(std::isfinite(weight) && weight>=0 && weight<=1,"Invalid source skin weight");
      o.weights.push_back(weight);
    }
    for (uint32_t j=0; j<groups; ++j) {
      Group g{r.Word(), {}};
      const auto records=r.Word();
      Require(g.weight>=1 && g.weight<=16 && records<=100000, "Invalid DOA2U spline group");
      for (uint32_t k=0; k<records; ++k) {
        Record record{{r.Vector(), r.Vector()}, {}};
        const auto destinations=r.Word();
        Require(destinations<=vertices, "Invalid DOA2U destination count");
        for (uint32_t n=0; n<destinations; ++n) {
          const auto destination=r.Word();
          Require(destination<vertices, "DOA2U destination outside object");
          record.destinations.push_back(destination);
        }
        g.records.push_back(std::move(record));
      }
      o.groups.push_back(std::move(g));
    }
    result.objects.push_back(std::move(o));
  }
  Require(r.at==bytes.size(), "Trailing DOA2U surface data");
  return result;
}

Matrix Identity() { return {1,0,0,0, 0,1,0,0, 0,0,1,0, 0,0,0,1}; }
Vec3 Transform(const Matrix& m, const Vec3& v, bool point) {
  Vec3 out{};
  for (size_t i=0; i<3; ++i)
    out[i]=m[i]*v[0]+m[4+i]*v[1]+m[8+i]*v[2]+(point?m[12+i]:0);
  return out;
}
Matrix Multiply(const Matrix& a, const Matrix& b) {
  Matrix out{};
  for (size_t col=0; col<4; ++col)
    for (size_t row=0; row<4; ++row)
      for (size_t k=0; k<4; ++k) out[col*4+row]+=a[k*4+row]*b[col*4+k];
  return out;
}
Matrix InverseAffine(const Matrix& m) {
  CheckMatrix(m);
  const double a=m[0], b=m[4], c=m[8], d=m[1], e=m[5], f=m[9],
               g=m[2], h=m[6], i=m[10];
  const double determinant=a*(e*i-f*h)-b*(d*i-f*g)+c*(d*h-e*g);
  Require(std::isfinite(determinant) && std::abs(determinant)>1e-12,
          "DOA2U singular frame");
  Matrix out{e*i-f*h,f*g-d*i,d*h-e*g,0, c*h-b*i,a*i-c*g,b*g-a*h,0,
             b*f-c*e,c*d-a*f,a*e-b*d,0, 0,0,0,1};
  for (size_t col=0; col<3; ++col)
    for (size_t row=0; row<3; ++row) out[col*4+row]/=determinant;
  const auto t=Transform(out, {-m[12],-m[13],-m[14]}, false);
  std::copy(t.begin(),t.end(),out.begin()+12);
  return out;
}
Matrix SplineFrame(const std::array<Vec3,10>& raw, const Matrix& relative, uint32_t weight) {
  Require(weight>=1 && weight<=16, "Invalid DOA2U spline weight");
  CheckMatrix(relative);
  if (weight==16) return relative;
  const double t=double(weight<=8?weight:16-weight)/8;
  const double a=1-1.5*t+.5*t*t, b=.5*t*(t-1), c=t*(2-t);
  const std::array<double,3> coefficients=weight<=8?std::array{a,b,c}:std::array{b,a,c};
  auto blend=[&](const Vec3& first,const Vec3& second,const Vec3& middle) {
    Vec3 v{};
    for (size_t i=0;i<3;++i)
      v[i]=coefficients[0]*first[i]+coefficients[1]*second[i]+coefficients[2]*middle[i];
    return v;
  };
  std::array<Vec3,3> axes;
  for (size_t i=0;i<3;++i) {
    const auto second=Transform(relative,raw[2*i+1],false);
    Vec3 middle;
    for(size_t j=0;j<3;++j) middle[j]=raw[2*i][j]+second[j];
    axes[i]=blend(raw[2*i],second,Normalize(middle));
  }
  auto& x=axes[0]; auto& y=axes[1]; auto& z=axes[2];
  z=Normalize(z);
  const auto yz=Dot(y,z);
  for(size_t i=0;i<3;++i) y[i]-=yz*z[i];
  y=Normalize(y);
  const auto xz=Dot(x,z), xy=Dot(x,y);
  for(size_t i=0;i<3;++i) x[i]-=xz*z[i]+xy*y[i];
  x=Normalize(x);
  auto middle=Transform(relative,raw[8],true);
  for(size_t i=0;i<3;++i) middle[i]=(middle[i]+raw[9][i])*.5;
  const auto translation=blend(raw[6],Transform(relative,raw[7],true),middle);
  Matrix out=Identity();
  for(size_t i=0;i<3;++i) {
    out[i]=x[i]; out[4+i]=y[i]; out[8+i]=z[i]; out[12+i]=translation[i];
  }
  return out;
}
std::vector<Vertex> Evaluate(const Object& o,const BoneBank& physical,const Matrix& draw) {
  Require(o.bone1<physical.size() && o.bone2<physical.size() && o.kind<=2,
          "Unsupported DOA2U object");
  CheckMatrix(physical[o.bone1]); CheckMatrix(physical[o.bone2]);
  const auto to_draw=Multiply(InverseAffine(draw),physical[o.bone1]);
  auto result=o.rest;
  if(o.kind==2) {
    Require(o.groups.empty() && o.weights.size()==result.size(),"Invalid weighted source object");
    auto offset=Identity();std::copy(o.controls[0].begin(),o.controls[0].end(),offset.begin()+12);
    const auto second=Multiply(InverseAffine(draw),Multiply(physical[o.bone2],offset));
    for(size_t i=0;i<result.size();++i) {
      const auto weight=o.weights[i];
      Require(std::isfinite(weight) && weight>=0 && weight<=1,"Invalid source skin weight");
      const auto ap=Transform(to_draw,o.rest[i].position,true),an=Transform(to_draw,o.rest[i].normal,false);
      const auto bp=Transform(second,o.rest[i].position,true),bn=Transform(second,o.rest[i].normal,false);
      for(size_t j=0;j<3;++j) {
        result[i].position[j]=weight*ap[j]+(1-double(weight))*bp[j];
        result[i].normal[j]=weight*an[j]+(1-double(weight))*bn[j];
      }
      Require(Finite(result[i].position) && Finite(result[i].normal),"Nonfinite source skin output");
    }
    return result;
  }
  if(o.kind==1) {
    const auto relative=Multiply(InverseAffine(physical[o.bone1]),physical[o.bone2]);
    for(const auto& group:o.groups) {
      const auto frame=SplineFrame(o.controls,relative,group.weight);
      for(const auto& record:group.records) {
        const Vertex value{Transform(frame,record.value.position,true),
                           Transform(frame,record.value.normal,false)};
        for(const auto destination:record.destinations) {
          Require(destination<result.size(), "DOA2U destination outside object");
          result[destination]=value;
        }
      }
    }
  } else Require(o.groups.empty(), "Rigid DOA2U object has spline records");
  for(auto& vertex:result) {
    vertex.position=Transform(to_draw,vertex.position,true);
    vertex.normal=Transform(to_draw,vertex.normal,false);
    Require(Finite(vertex.position) && Finite(vertex.normal), "Nonfinite DOA2U output");
  }
  return result;
}
void WriteVertices(std::span<uint8_t> stream,size_t stride,size_t po,size_t no,
                   std::span<const Vertex> vertices) {
  Require(stride>=24 && stride<=4096 && po<=stride-12 && no<=stride-12 &&
          (po+12<=no || no+12<=po) && vertices.size()<=stream.size()/stride,
          "Invalid DOA2U destination stream");
  for(const auto& vertex:vertices)
    for(const auto& vector:{vertex.position,vertex.normal})
      for(double v:vector) Require(std::isfinite(v) && std::abs(v)<=std::numeric_limits<float>::max(),
                                   "DOA2U output does not fit F32");
  for(size_t i=0;i<vertices.size();++i) {
    const auto& v=vertices[i];
    for(size_t component=0;component<6;++component) {
      const auto bits=std::bit_cast<uint32_t>(float(component<3?v.position[component]:v.normal[component-3]));
      auto* p=stream.data()+i*stride+(component<3?po:no)+4*(component%3);
      p[0]=uint8_t(bits>>24); p[1]=uint8_t(bits>>16); p[2]=uint8_t(bits>>8); p[3]=uint8_t(bits);
    }
  }
}
}  // namespace doa4::doa2u
