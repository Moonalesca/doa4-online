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
// Called only at the two maintained pre-loop insertion points. Environment
// queries, source eligibility and native emission remain the caller's owners.
NativeHeadChain EvaluateNativeHeadChain(PPCContext&,uint8_t* base,uint32_t descriptor,bool reset);
void CommitNativeHeadChain(uint8_t* base,const NativeHeadChain&);
void WriteNativeHeadChainSample(const std::filesystem::path&,const NativeHeadChain&,uint32_t frame,uint32_t call);
}
