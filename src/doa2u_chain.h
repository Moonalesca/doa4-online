// Third-party code: DOA2U import patch (2026-11-04), used in DOA4 Online with its authors' permission; see THIRD_PARTY_NOTICES.md.
#pragma once
#include <array>
#include <cstdint>
#include <span>
#include <vector>

namespace doa4::doa2u {
using ChainVector=std::array<float,3>;
using ChainMatrix=std::array<float,16>;
struct ChainConfig {
  float length,gravity,displacement,retention,rest_decay,alignment,wind_scale,step_cap;
  bool enabled=true;
};
// Preserve each record's four unused W lanes while updating the source-owned
// anchor, direction, retained velocity and prior displacement XYZ fields.
using ChainNode=std::array<float,16>;
struct ChainConstraint {
  ChainMatrix world,inverse;
  std::array<float,6> values;
  uint32_t bone=1,shape=2; // supported source families: rounded box, capsule, sphere
};
using HeadCapsule=ChainConstraint;
struct ChainEnvironment {
  ChainVector anchor,rest,wind;
  float floor; // already includes the source chain's .003 ground margin
  std::span<const ChainConstraint> capsules;
};
// Ordered source bone-local constraints; unsupported shape families reject.
// No guest pointers, frame advancement, rendering or shared mutable state.
std::vector<ChainNode> ResetChain(const ChainConfig&,std::span<const ChainNode>,const ChainEnvironment&);
std::vector<ChainNode> StepChain(const ChainConfig&,std::span<const ChainNode>,const ChainEnvironment&);
} // namespace doa4::doa2u
