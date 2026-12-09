// Thread-safe mid-body copies for Story-mode stage variants (src/doa4_stage_tiers_copies.cpp).
// Called by their REX_HOOK_RAW wrappers in src/doa4_stage_tiers_hooks.cpp only when a Story stage
// variant is active outside real Story Mode. Never mutates shared guest globals (DAT_83035CC0,
// DAT_82FCCC43, DAT_830ACFCD), preventing data races between the 5 parallel stage worker threads
// (sub_825689E8 -> sub_825FFB30) and the main thread (fight_FighterTask / HUD / Sparring AI).
#pragma once
#include <cstdint>

#include "doa4_stage_tiers.h"

struct PPCContext;

namespace doa4::stage_tiers_copy {
void CopyOf_sub_826D4530(PPCContext& __restrict ctx, uint8_t* base, const doa4::stage_tiers::StorySpoofParams& spoof);
void CopyOf_sub_825F9400(PPCContext& __restrict ctx, uint8_t* base, const doa4::stage_tiers::StorySpoofParams& spoof);
void CopyOf_sub_825F9518(PPCContext& __restrict ctx, uint8_t* base, const doa4::stage_tiers::StorySpoofParams& spoof);
void CopyOf_sub_82606F18(PPCContext& __restrict ctx, uint8_t* base, const doa4::stage_tiers::StorySpoofParams& spoof);
void CopyOf_sub_825F4410(PPCContext& __restrict ctx, uint8_t* base, const doa4::stage_tiers::StorySpoofParams& spoof);
void CopyOf_sub_825FDBA8(PPCContext& __restrict ctx, uint8_t* base, const doa4::stage_tiers::StorySpoofParams& spoof);
void CopyOf_sub_825FF0A8(PPCContext& __restrict ctx, uint8_t* base, const doa4::stage_tiers::StorySpoofParams& spoof);
void CopyOf_sub_825FFB30(PPCContext& __restrict ctx, uint8_t* base, const doa4::stage_tiers::StorySpoofParams& spoof);
void CopyOf_sub_82600288(PPCContext& __restrict ctx, uint8_t* base, const doa4::stage_tiers::StorySpoofParams& spoof);
void CopyOf_sub_82604538(PPCContext& __restrict ctx, uint8_t* base, const doa4::stage_tiers::StorySpoofParams& spoof);
void CopyOf_sub_826051C0(PPCContext& __restrict ctx, uint8_t* base, const doa4::stage_tiers::StorySpoofParams& spoof);
void CopyOf_sub_826056A8(PPCContext& __restrict ctx, uint8_t* base, const doa4::stage_tiers::StorySpoofParams& spoof);
void CopyOf_sub_82606440(PPCContext& __restrict ctx, uint8_t* base, const doa4::stage_tiers::StorySpoofParams& spoof);
}  // namespace doa4::stage_tiers_copy
