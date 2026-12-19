// Third-party code: DOA2U import patch (2026-11-04), used in DOA4 Online with its authors' permission; see THIRD_PARTY_NOTICES.md.
#pragma once
#include "doa2u_chain.h"
#include <cstdint>
#include <filesystem>
struct PPCContext;
namespace doa4::doa2u {
struct NativeHeadChain {
  uint32_t descriptor,owner,resource_index,nodes_address;
  float timestep,floor;
  bool reset;
  ChainConfig config;
  ChainVector anchor,rest,wind;
  ChainMatrix world,inverse;
  uint32_t bone;
  std::vector<ChainConstraint> constraints;
  std::vector<ChainNode> before,after;
};
struct HeadChainTuning {
  bool override_local_rest_x = false;
  float local_rest_x = 0.0f;
  bool override_local_rest_z = false;
  float local_rest_z = 0.0f;
  bool override_dynamics = false;
  float displacement = 0.0f;
  float retention = 0.0f;
};
// Source head-chain output rule (fix 2b, D4): the main binding writes the head pattern (tag 0xfffe, object < 256)
// with no extra normal program (descriptor +0x60). A filled alternate slot (+0x64) is accepted: DOA4's sub_823391D0
// applies the alternate after the step; the hook never reads it.
bool HeadChainOutputSupported(uint16_t pattern_tag,uint16_t object,uint32_t main_normal,[[maybe_unused]] uint32_t alternate);
// Called only at the two maintained pre-loop insertion points. Environment
// queries, source eligibility and native emission remain the caller's owners.
NativeHeadChain EvaluateNativeHeadChain(PPCContext&,uint8_t* base,uint32_t descriptor,bool reset,
                                        const HeadChainTuning* tuning = nullptr);
void CommitNativeHeadChain(uint8_t* base,const NativeHeadChain&);
void WriteNativeHeadChainSample(const std::filesystem::path&,const NativeHeadChain&,uint32_t frame,uint32_t call);
}
