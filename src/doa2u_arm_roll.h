// Third-party code: DOA2U import patch (2026-11-04), used in DOA4 Online with its authors' permission; see THIRD_PARTY_NOTICES.md.
#pragma once
#include "doa2u_surface.h"
#include <map>

namespace doa4::doa2u {
struct ArmRollRule {
  uint32_t upper,forearm,raw,aligned,shoulder,elbow,arm,lower,wrist;
  double upper_start,upper_end,lower_start;
  std::vector<uint32_t> lower_parts;
  uint32_t native_input=UINT32_MAX; // Separate physics-owned mesh; never overwritten.
  std::map<uint32_t,uint32_t> native_inputs;
};
struct ArmRollRules { std::vector<ArmRollRule> arms; };
struct ArmRollFrame {
  BoneBank raw;
  std::vector<double> angles,elbow_angles,lower_ends;
};
ArmRollRules ReadArmRoll(std::span<const uint8_t> bytes,std::span<const uint8_t,32> hash,const Surface& surface);
// Skinning must depend on the current pose, not an unwrapped rotation history.
// Whole turns are equivalent at a bone endpoint but not after spatial blending.
// Use (-pi, pi], choosing +pi consistently at the exact half-turn boundary.
double PoseArmRoll(double principal);
ArmRollFrame PrepareArmRoll(const ArmRollRules&,const Surface&,const BoneBank& source);
std::vector<Vertex> EvaluateArmRoll(const ArmRollRules&,const ArmRollFrame&,const Object&,const BoneBank& source,const Matrix& draw,std::span<const Vertex> native_input={});
} // namespace doa4::doa2u
