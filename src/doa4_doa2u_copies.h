// The DOA2U runtime's seven mid-body copies (src/doa4_doa2u_copies.cpp), called by their REX_HOOK_RAW wrappers in
// src/doa4_doa2u_hooks.cpp only when doa2u::Active().
#pragma once
#include <cstdint>

struct PPCContext;

namespace doa4::doa2u_copy {
void CopyOf_sub_82337CB0(PPCContext& __restrict ctx, uint8_t* base);
void CopyOf_sub_82338668(PPCContext& __restrict ctx, uint8_t* base);
void CopyOf_sub_82338C30(PPCContext& __restrict ctx, uint8_t* base);
void CopyOf_sub_8233B8B8(PPCContext& __restrict ctx, uint8_t* base);
void CopyOf_sub_82342408(PPCContext& __restrict ctx, uint8_t* base);
void CopyOf_sub_82350598(PPCContext& __restrict ctx, uint8_t* base);
void CopyOf_sub_82783700(PPCContext& __restrict ctx, uint8_t* base);
}  // namespace doa4::doa2u_copy
