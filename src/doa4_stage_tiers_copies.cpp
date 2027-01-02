// Thread-safe mid-body copies for Story-mode stage variants.
// Follows the same CopyOf_ pattern as src/doa4_doa2u_copies.cpp: generated/ is never edited.
// Each function is copied verbatim from generated/default/dead_or_alive_4_recomp.<n>.cpp with
// only its DAT_83035CC0 (mode), DAT_82FCCC43 (bout), and DAT_830ACFCD (char) register loads
// replaced with local reads from `spoof` (marked with `// story-stage`).
//
// Because guest RAM is never written, concurrent stage worker threads (sub_825689E8) and the
// main thread (fight_FighterTask, Sparring dummy AI, HUD, etc.) never race on DAT_83035CC0.

#include <cstdint>

#include <rex/ppc/context.h>

#include "doa4_stage_tiers_copies.h"
#include "generated/default/dead_or_alive_4_funcs.h"

namespace doa4::stage_tiers_copy {

void CopyOf_sub_826D4530(PPCContext& __restrict ctx, uint8_t* base, const doa4::stage_tiers::StorySpoofParams& spoof) {
	REX_FUNC_PROLOGUE();
	PPCRegister temp{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02de4
	ctx.lr = 0x826D4538;
	__savegprlr_23(ctx, base);
	// stfd f31,-88(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + -88, ctx.f31.u64);
	// stwu r1,-192(r1)
	ea = -192 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lis r24,-31997
	ctx.r24.s64 = -2096955392;
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// lis r23,-31974
	ctx.r23.s64 = -2095448064;
	// lwz r11,13800(r24)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r24.u32 + 13800);
	// cmpwi cr6,r11,0
	ctx.cr6.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// beq cr6,0x826d4578
	if (ctx.cr6.eq) goto loc_826D4578;
	// lwz r11,25428(r23)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r23.u32 + 25428);
	// cmpwi cr6,r11,0
	ctx.cr6.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// beq cr6,0x826d4578
	if (ctx.cr6.eq) goto loc_826D4578;
	// lis r11,-32015
	ctx.r11.s64 = -2098135040;
	// addi r4,r11,-7184
	ctx.r4.s64 = ctx.r11.s64 + -7184;
	// lis r11,-32025
	ctx.r11.s64 = -2098790400;
	// addi r3,r11,-4464
	ctx.r3.s64 = ctx.r11.s64 + -4464;
	// bl 0x8247e3b0
	ctx.lr = 0x826D4578;
	sub_8247E3B0(ctx, base);
loc_826D4578:
	// lis r11,-31997
	ctx.r11.s64 = -2096955392;
	// lis r25,-31997
	ctx.r25.s64 = -2096955392;
	// addi r27,r11,27184
	ctx.r27.s64 = ctx.r11.s64 + 27184;
	// lbz r11,0(r27)
	ctx.r11.u64 = REX_LOAD_U8(ctx.r27.u32 + 0);
	// cmplwi cr6,r11,1
	ctx.cr6.Compare<u32>(ctx.r11.u32, 1, ctx.xer);
	// bne cr6,0x826d45ac
	if (!ctx.cr6.eq) goto loc_826D45AC;
	// li r3,7
	ctx.r3.s64 = 7;
	// bl 0x826c8a28
	ctx.lr = 0x826D4598;
	sub_826C8A28(ctx, base);
	// cmpwi cr6,r3,0
	ctx.cr6.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// bne cr6,0x826d45ac
	if (!ctx.cr6.eq) goto loc_826D45AC;
	// lis r11,-32068
	ctx.r11.s64 = -2101608448;
	// addi r3,r11,6056
	ctx.r3.s64 = ctx.r11.s64 + 6056;
	// b 0x826d45c0
	goto loc_826D45C0;
loc_826D45AC:
	// lbz r10,23744(r25)
	ctx.r10.u64 = spoof.mode;  // story-stage
	// cmplwi cr6,r10,3
	ctx.cr6.Compare<u32>(ctx.r10.u32, 3, ctx.xer);
	// bne cr6,0x826d45c4
	if (!ctx.cr6.eq) goto loc_826D45C4;
	// lis r11,-32068
	ctx.r11.s64 = -2101608448;
	// addi r3,r11,6096
	ctx.r3.s64 = ctx.r11.s64 + 6096;
loc_826D45C0:
	// bl 0x8245f048
	ctx.lr = 0x826D45C4;
	sub_8245F048(ctx, base);
loc_826D45C4:
	// lis r11,-31984
	ctx.r11.s64 = -2096103424;
	// lbz r11,7995(r11)
	ctx.r11.u64 = REX_LOAD_U8(ctx.r11.u32 + 7995);
	// cmplwi cr6,r11,0
	ctx.cr6.Compare<u32>(ctx.r11.u32, 0, ctx.xer);
	// bne cr6,0x826d45e8
	if (!ctx.cr6.eq) goto loc_826D45E8;
	// lis r10,-32061
	ctx.r10.s64 = -2101149696;
	// lfs f13,724(r31)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 724);
	ctx.f13.f64 = f64(temp.f32);
	// lfs f0,-24724(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -24724);
	ctx.f0.f64 = f64(temp.f32);
	// fadds f12,f0,f13
	ctx.f12.f64 = f64(f32(ctx.f0.f64 + ctx.f13.f64));
	// stfs f12,724(r31)
	temp.f32 = f32(ctx.f12.f64);
	REX_STORE_U32(ctx.r31.u32 + 724, temp.u32);
loc_826D45E8:
	// cmplwi cr6,r11,0
	ctx.cr6.Compare<u32>(ctx.r11.u32, 0, ctx.xer);
	// lis r30,-31974
	ctx.r30.s64 = -2095448064;
	// bne cr6,0x826d4644
	if (!ctx.cr6.eq) goto loc_826D4644;
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// lfs f1,724(r31)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r31.u32 + 724);
	ctx.f1.f64 = f64(temp.f32);
	// lfd f2,-14112(r11)
	ctx.f2.u64 = REX_LOAD_U64(ctx.r11.u32 + -14112);
	// bl 0x82a005d8
	ctx.lr = 0x826D4604;
	sub_82A005D8(ctx, base);
	// frsp f11,f1
	ctx.fpscr.DisableFlushMode();
	ctx.f11.f64 = f64(f32(ctx.f1.f64));
	// lis r11,-32232
	ctx.r11.s64 = -2112356352;
	// lfs f0,-11580(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -11580);
	ctx.f0.f64 = f64(temp.f32);
	// fcmpu cr6,f11,f0
	ctx.cr6.Compare(ctx.f11.f64, ctx.f0.f64);
	// bne cr6,0x826d4644
	if (!ctx.cr6.eq) goto loc_826D4644;
	// lwz r11,30316(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 30316);
	// lis r9,-3856
	ctx.r9.s64 = -252706816;
	// ori r8,r9,61681
	ctx.r8.u64 = ctx.r9.u64 | 61681;
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// mulhwu r7,r11,r8
	ctx.r7.u64 = (static_cast<u64>(ctx.r11.u32) * static_cast<u64>(ctx.r8.u32)) >> 32;
	// rlwinm r10,r7,28,4,31
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r7.u32 | (ctx.r7.u64 << 32), 28) & 0xFFFFFFF;
	// rlwinm r9,r10,4,0,27
	ctx.r9.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 4) & 0xFFFFFFF0;
	// add r6,r9,r10
	ctx.r6.u64 = ctx.r9.u64 + ctx.r10.u64;
	// subf r11,r6,r11
	ctx.r11.u64 = ctx.r11.u64 - ctx.r6.u64;
	// stw r11,30316(r30)
	REX_STORE_U32(ctx.r30.u32 + 30316, ctx.r11.u32);
	// b 0x826d4648
	goto loc_826D4648;
loc_826D4644:
	// lwz r11,30316(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 30316);
loc_826D4648:
	// lwz r8,40(r31)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r31.u32 + 40);
	// lis r10,-32068
	ctx.r10.s64 = -2101608448;
	// rlwinm r5,r11,2,0,29
	ctx.r5.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 2) & 0xFFFFFFFC;
	// addi r10,r10,2888
	ctx.r10.s64 = ctx.r10.s64 + 2888;
	// lwz r9,0(r8)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r8.u32 + 0);
	// lwzx r7,r5,r10
	ctx.r7.u64 = REX_LOAD_U32(ctx.r5.u32 + ctx.r10.u32);
	// lwz r11,0(r9)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r9.u32 + 0);
	// lwz r10,36(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 36);
	// add r11,r10,r11
	ctx.r11.u64 = ctx.r10.u64 + ctx.r11.u64;
	// lwz r4,32(r11)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r11.u32 + 32);
	// cmplwi cr6,r4,312
	ctx.cr6.Compare<u32>(ctx.r4.u32, 312, ctx.xer);
	// bgt cr6,0x826d4680
	if (ctx.cr6.gt) goto loc_826D4680;
	// li r11,0
	ctx.r11.s64 = 0;
	// b 0x826d4688
	goto loc_826D4688;
loc_826D4680:
	// lwz r3,44(r11)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r11.u32 + 44);
	// lwz r11,1248(r3)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32 + 1248);
loc_826D4688:
	// lwz r10,20(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 20);
	// cmplwi cr6,r10,0
	ctx.cr6.Compare<u32>(ctx.r10.u32, 0, ctx.xer);
	// bgt cr6,0x826d469c
	if (ctx.cr6.gt) goto loc_826D469C;
	// li r11,0
	ctx.r11.s64 = 0;
	// b 0x826d46a4
	goto loc_826D46A4;
loc_826D469C:
	// lwz r6,32(r11)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r11.u32 + 32);
	// lwz r11,0(r6)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r6.u32 + 0);
loc_826D46A4:
	// lwz r10,28(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 28);
	// cmplwi cr6,r10,0
	ctx.cr6.Compare<u32>(ctx.r10.u32, 0, ctx.xer);
	// beq cr6,0x826d46c0
	if (ctx.cr6.eq) goto loc_826D46C0;
	// lwz r5,24(r11)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r11.u32 + 24);
	// add r6,r10,r11
	ctx.r6.u64 = ctx.r10.u64 + ctx.r11.u64;
	// cmplwi cr6,r5,0
	ctx.cr6.Compare<u32>(ctx.r5.u32, 0, ctx.xer);
	// bgt cr6,0x826d46c4
	if (ctx.cr6.gt) goto loc_826D46C4;
loc_826D46C0:
	// li r6,0
	ctx.r6.s64 = 0;
loc_826D46C4:
	// cmplwi cr6,r8,0
	ctx.cr6.Compare<u32>(ctx.r8.u32, 0, ctx.xer);
	// bne cr6,0x826d46d4
	if (!ctx.cr6.eq) goto loc_826D46D4;
	// li r11,0
	ctx.r11.s64 = 0;
	// b 0x826d46fc
	goto loc_826D46FC;
loc_826D46D4:
	// lwz r11,0(r9)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r9.u32 + 0);
	// lwz r10,20(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 20);
	// add r4,r10,r11
	ctx.r4.u64 = ctx.r10.u64 + ctx.r11.u64;
	// lwz r10,24(r4)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r4.u32 + 24);
	// add r3,r10,r7
	ctx.r3.u64 = ctx.r10.u64 + ctx.r7.u64;
	// rlwinm r10,r3,4,0,27
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r3.u32 | (ctx.r3.u64 << 32), 4) & 0xFFFFFFF0;
	// add r10,r10,r11
	ctx.r10.u64 = ctx.r10.u64 + ctx.r11.u64;
	// lwz r10,20(r10)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r10.u32 + 20);
	// add r11,r10,r11
	ctx.r11.u64 = ctx.r10.u64 + ctx.r11.u64;
	// addi r11,r11,12
	ctx.r11.s64 = ctx.r11.s64 + 12;
loc_826D46FC:
	// lis r26,-31974
	ctx.r26.s64 = -2095448064;
	// stw r11,12(r6)
	REX_STORE_U32(ctx.r6.u32 + 12, ctx.r11.u32);
	// lwz r10,24504(r26)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r26.u32 + 24504);
	// cmpwi cr6,r10,0
	ctx.cr6.Compare<i32>(ctx.r10.s32, 0, ctx.xer);
	// bne cr6,0x826d49d4
	if (!ctx.cr6.eq) goto loc_826D49D4;
	// li r4,1
	ctx.r4.s64 = 1;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x826dda70
	ctx.lr = 0x826D471C;
	sub_826DDA70(ctx, base);
	// lhz r9,6(r27)
	ctx.r9.u64 = REX_LOAD_U16(ctx.r27.u32 + 6);
	// cmplwi cr6,r9,38
	ctx.cr6.Compare<u32>(ctx.r9.u32, 38, ctx.xer);
	// bne cr6,0x826d4800
	if (!ctx.cr6.eq) goto loc_826D4800;
	// lbz r7,0(r27)
	ctx.r7.u64 = REX_LOAD_U8(ctx.r27.u32 + 0);
	// cmplwi cr6,r7,1
	ctx.cr6.Compare<u32>(ctx.r7.u32, 1, ctx.xer);
	// bne cr6,0x826d4800
	if (!ctx.cr6.eq) goto loc_826D4800;
	// lis r11,-31912
	ctx.r11.s64 = -2091384832;
	// addi r30,r11,-11784
	ctx.r30.s64 = ctx.r11.s64 + -11784;
	// lwz r9,4(r30)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r30.u32 + 4);
	// lwz r10,0(r30)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r30.u32 + 0);
	// lwz r29,8(r30)
	ctx.r29.u64 = REX_LOAD_U32(ctx.r30.u32 + 8);
	// add r6,r10,r9
	ctx.r6.u64 = ctx.r10.u64 + ctx.r9.u64;
	// lwz r9,12(r30)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r30.u32 + 12);
	// addi r11,r29,31
	ctx.r11.s64 = ctx.r29.s64 + 31;
	// addi r9,r9,32
	ctx.r9.s64 = ctx.r9.s64 + 32;
	// cmplw cr6,r11,r6
	ctx.cr6.Compare<u32>(ctx.r11.u32, ctx.r6.u32, ctx.xer);
	// stw r9,12(r30)
	REX_STORE_U32(ctx.r30.u32 + 12, ctx.r9.u32);
	// bge cr6,0x826d4770
	if (!ctx.cr6.lt) goto loc_826D4770;
	// cmplw cr6,r11,r10
	ctx.cr6.Compare<u32>(ctx.r11.u32, ctx.r10.u32, ctx.xer);
	// li r11,1
	ctx.r11.s64 = 1;
	// bge cr6,0x826d4774
	if (!ctx.cr6.lt) goto loc_826D4774;
loc_826D4770:
	// li r11,0
	ctx.r11.s64 = 0;
loc_826D4774:
	// clrlwi r4,r11,24
	ctx.r4.u64 = ctx.r11.u32 & 0xFF;
	// cmplwi cr6,r4,0
	ctx.cr6.Compare<u32>(ctx.r4.u32, 0, ctx.xer);
	// beq cr6,0x826d4834
	if (ctx.cr6.eq) goto loc_826D4834;
	// addi r11,r29,32
	ctx.r11.s64 = ctx.r29.s64 + 32;
	// cmplwi cr6,r29,0
	ctx.cr6.Compare<u32>(ctx.r29.u32, 0, ctx.xer);
	// stw r11,8(r30)
	REX_STORE_U32(ctx.r30.u32 + 8, ctx.r11.u32);
	// beq cr6,0x826d4834
	if (ctx.cr6.eq) goto loc_826D4834;
	// li r4,1
	ctx.r4.s64 = 1;
	// addi r3,r30,96
	ctx.r3.s64 = ctx.r30.s64 + 96;
	// bl 0x8234ec40
	ctx.lr = 0x826D479C;
	sub_8234EC40(ctx, base);
	// cmplwi cr6,r3,0
	ctx.cr6.Compare<u32>(ctx.r3.u32, 0, ctx.xer);
	// beq cr6,0x826d47e0
	if (ctx.cr6.eq) goto loc_826D47E0;
	// lis r11,-32147
	ctx.r11.s64 = -2106785792;
	// stw r29,0(r3)
	REX_STORE_U32(ctx.r3.u32 + 0, ctx.r29.u32);
	// li r10,-1
	ctx.r10.s64 = -1;
	// stw r31,8(r29)
	REX_STORE_U32(ctx.r29.u32 + 8, ctx.r31.u32);
	// addi r11,r11,-18048
	ctx.r11.s64 = ctx.r11.s64 + -18048;
	// li r8,0
	ctx.r8.s64 = 0;
	// addi r9,r29,16
	ctx.r9.s64 = ctx.r29.s64 + 16;
	// sth r10,12(r29)
	REX_STORE_U16(ctx.r29.u32 + 12, ctx.r10.u16);
	// stw r11,4(r29)
	REX_STORE_U32(ctx.r29.u32 + 4, ctx.r11.u32);
	// lis r11,-31997
	ctx.r11.s64 = -2096955392;
	// sth r8,14(r29)
	REX_STORE_U16(ctx.r29.u32 + 14, ctx.r8.u16);
	// addi r11,r11,15152
	ctx.r11.s64 = ctx.r11.s64 + 15152;
	// lvx128 v0,r0,r11
	ea = (ctx.r11.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// stvx v0,r0,r9
	ea = (ctx.r9.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// b 0x826d4834
	goto loc_826D4834;
loc_826D47E0:
	// lwz r11,8(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 8);
	// lwz r10,0(r30)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r30.u32 + 0);
	// addi r11,r11,-32
	ctx.r11.s64 = ctx.r11.s64 + -32;
	// cmplw cr6,r11,r10
	ctx.cr6.Compare<u32>(ctx.r11.u32, ctx.r10.u32, ctx.xer);
	// bge cr6,0x826d47f8
	if (!ctx.cr6.lt) goto loc_826D47F8;
	// mr r11,r10
	ctx.r11.u64 = ctx.r10.u64;
loc_826D47F8:
	// stw r11,8(r30)
	REX_STORE_U32(ctx.r30.u32 + 8, ctx.r11.u32);
	// b 0x826d4834
	goto loc_826D4834;
loc_826D4800:
	// li r30,0
	ctx.r30.s64 = 0;
	// lis r28,-31974
	ctx.r28.s64 = -2095448064;
	// lis r29,-31974
	ctx.r29.s64 = -2095448064;
loc_826D480C:
	// lwz r11,-25604(r29)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r29.u32 + -25604);
	// lwz r4,30308(r28)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r28.u32 + 30308);
	// add r3,r30,r11
	ctx.r3.u64 = ctx.r30.u64 + ctx.r11.u64;
	// lwz r7,0(r3)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r3.u32 + 0);
	// lwz r6,28(r7)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r7.u32 + 28);
	// mtctr r6
	ctx.ctr.u64 = ctx.r6.u64;
	// bctrl 
	ctx.lr = 0x826D4828;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// addi r30,r30,104
	ctx.r30.s64 = ctx.r30.s64 + 104;
	// cmplwi cr6,r30,208
	ctx.cr6.Compare<u32>(ctx.r30.u32, 208, ctx.xer);
	// blt cr6,0x826d480c
	if (ctx.cr6.lt) goto loc_826D480C;
loc_826D4834:
	// bl 0x826cb9c8
	ctx.lr = 0x826D4838;
	sub_826CB9C8(ctx, base);
	// cmpwi cr6,r3,0
	ctx.cr6.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// beq cr6,0x826d49d4
	if (ctx.cr6.eq) goto loc_826D49D4;
	// lbz r4,0(r27)
	ctx.r4.u64 = REX_LOAD_U8(ctx.r27.u32 + 0);
	// cmplwi cr6,r4,1
	ctx.cr6.Compare<u32>(ctx.r4.u32, 1, ctx.xer);
	// beq cr6,0x826d48e8
	if (ctx.cr6.eq) goto loc_826D48E8;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x826d5310
	ctx.lr = 0x826D4854;
	sub_826D5310(ctx, base);
	// lis r11,-32014
	ctx.r11.s64 = -2098069504;
	// cmpwi cr6,r3,0
	ctx.cr6.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// li r30,2
	ctx.r30.s64 = 2;
	// addi r29,r11,-26576
	ctx.r29.s64 = ctx.r11.s64 + -26576;
	// beq cr6,0x826d48a8
	if (ctx.cr6.eq) goto loc_826D48A8;
loc_826D4868:
	// ld r11,472(r31)
	ctx.r11.u64 = REX_LOAD_U64(ctx.r31.u32 + 472);
	// mr r3,r29
	ctx.r3.u64 = ctx.r29.u64;
	// ld r4,416(r31)
	ctx.r4.u64 = REX_LOAD_U64(ctx.r31.u32 + 416);
	// ld r5,424(r31)
	ctx.r5.u64 = REX_LOAD_U64(ctx.r31.u32 + 424);
	// ld r6,432(r31)
	ctx.r6.u64 = REX_LOAD_U64(ctx.r31.u32 + 432);
	// ld r7,440(r31)
	ctx.r7.u64 = REX_LOAD_U64(ctx.r31.u32 + 440);
	// ld r8,448(r31)
	ctx.r8.u64 = REX_LOAD_U64(ctx.r31.u32 + 448);
	// ld r9,456(r31)
	ctx.r9.u64 = REX_LOAD_U64(ctx.r31.u32 + 456);
	// ld r10,464(r31)
	ctx.r10.u64 = REX_LOAD_U64(ctx.r31.u32 + 464);
	// std r11,88(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 88, ctx.r11.u64);
	// bl 0x826cbd60
	ctx.lr = 0x826D4894;
	sub_826CBD60(ctx, base);
	// addi r30,r30,-1
	ctx.r30.s64 = ctx.r30.s64 + -1;
	// addi r29,r29,128
	ctx.r29.s64 = ctx.r29.s64 + 128;
	// cmplwi cr6,r30,0
	ctx.cr6.Compare<u32>(ctx.r30.u32, 0, ctx.xer);
	// bne cr6,0x826d4868
	if (!ctx.cr6.eq) goto loc_826D4868;
	// b 0x826d4930
	goto loc_826D4930;
loc_826D48A8:
	// ld r11,408(r31)
	ctx.r11.u64 = REX_LOAD_U64(ctx.r31.u32 + 408);
	// mr r3,r29
	ctx.r3.u64 = ctx.r29.u64;
	// ld r4,352(r31)
	ctx.r4.u64 = REX_LOAD_U64(ctx.r31.u32 + 352);
	// ld r5,360(r31)
	ctx.r5.u64 = REX_LOAD_U64(ctx.r31.u32 + 360);
	// ld r6,368(r31)
	ctx.r6.u64 = REX_LOAD_U64(ctx.r31.u32 + 368);
	// ld r7,376(r31)
	ctx.r7.u64 = REX_LOAD_U64(ctx.r31.u32 + 376);
	// ld r8,384(r31)
	ctx.r8.u64 = REX_LOAD_U64(ctx.r31.u32 + 384);
	// ld r9,392(r31)
	ctx.r9.u64 = REX_LOAD_U64(ctx.r31.u32 + 392);
	// ld r10,400(r31)
	ctx.r10.u64 = REX_LOAD_U64(ctx.r31.u32 + 400);
	// std r11,88(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 88, ctx.r11.u64);
	// bl 0x826cbd60
	ctx.lr = 0x826D48D4;
	sub_826CBD60(ctx, base);
	// addi r30,r30,-1
	ctx.r30.s64 = ctx.r30.s64 + -1;
	// addi r29,r29,128
	ctx.r29.s64 = ctx.r29.s64 + 128;
	// cmplwi cr6,r30,0
	ctx.cr6.Compare<u32>(ctx.r30.u32, 0, ctx.xer);
	// bne cr6,0x826d48a8
	if (!ctx.cr6.eq) goto loc_826D48A8;
	// b 0x826d4930
	goto loc_826D4930;
loc_826D48E8:
	// lis r11,-32014
	ctx.r11.s64 = -2098069504;
	// li r30,4
	ctx.r30.s64 = 4;
	// addi r29,r11,-26576
	ctx.r29.s64 = ctx.r11.s64 + -26576;
loc_826D48F4:
	// ld r11,472(r31)
	ctx.r11.u64 = REX_LOAD_U64(ctx.r31.u32 + 472);
	// mr r3,r29
	ctx.r3.u64 = ctx.r29.u64;
	// ld r4,416(r31)
	ctx.r4.u64 = REX_LOAD_U64(ctx.r31.u32 + 416);
	// ld r5,424(r31)
	ctx.r5.u64 = REX_LOAD_U64(ctx.r31.u32 + 424);
	// ld r6,432(r31)
	ctx.r6.u64 = REX_LOAD_U64(ctx.r31.u32 + 432);
	// ld r7,440(r31)
	ctx.r7.u64 = REX_LOAD_U64(ctx.r31.u32 + 440);
	// ld r8,448(r31)
	ctx.r8.u64 = REX_LOAD_U64(ctx.r31.u32 + 448);
	// ld r9,456(r31)
	ctx.r9.u64 = REX_LOAD_U64(ctx.r31.u32 + 456);
	// ld r10,464(r31)
	ctx.r10.u64 = REX_LOAD_U64(ctx.r31.u32 + 464);
	// std r11,88(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 88, ctx.r11.u64);
	// bl 0x826cbd60
	ctx.lr = 0x826D4920;
	sub_826CBD60(ctx, base);
	// addi r30,r30,-1
	ctx.r30.s64 = ctx.r30.s64 + -1;
	// addi r29,r29,128
	ctx.r29.s64 = ctx.r29.s64 + 128;
	// cmplwi cr6,r30,0
	ctx.cr6.Compare<u32>(ctx.r30.u32, 0, ctx.xer);
	// bne cr6,0x826d48f4
	if (!ctx.cr6.eq) goto loc_826D48F4;
loc_826D4930:
	// lbz r10,0(r27)
	ctx.r10.u64 = REX_LOAD_U8(ctx.r27.u32 + 0);
	// cmplwi cr6,r10,1
	ctx.cr6.Compare<u32>(ctx.r10.u32, 1, ctx.xer);
	// beq cr6,0x826d49d4
	if (ctx.cr6.eq) goto loc_826D49D4;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x826d5310
	ctx.lr = 0x826D4944;
	sub_826D5310(ctx, base);
	// lis r11,-32014
	ctx.r11.s64 = -2098069504;
	// cmpwi cr6,r3,0
	ctx.cr6.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// li r30,2
	ctx.r30.s64 = 2;
	// addi r29,r11,-26064
	ctx.r29.s64 = ctx.r11.s64 + -26064;
	// beq cr6,0x826d4998
	if (ctx.cr6.eq) goto loc_826D4998;
loc_826D4958:
	// ld r11,536(r31)
	ctx.r11.u64 = REX_LOAD_U64(ctx.r31.u32 + 536);
	// mr r3,r29
	ctx.r3.u64 = ctx.r29.u64;
	// ld r4,480(r31)
	ctx.r4.u64 = REX_LOAD_U64(ctx.r31.u32 + 480);
	// ld r5,488(r31)
	ctx.r5.u64 = REX_LOAD_U64(ctx.r31.u32 + 488);
	// ld r6,496(r31)
	ctx.r6.u64 = REX_LOAD_U64(ctx.r31.u32 + 496);
	// ld r7,504(r31)
	ctx.r7.u64 = REX_LOAD_U64(ctx.r31.u32 + 504);
	// ld r8,512(r31)
	ctx.r8.u64 = REX_LOAD_U64(ctx.r31.u32 + 512);
	// ld r9,520(r31)
	ctx.r9.u64 = REX_LOAD_U64(ctx.r31.u32 + 520);
	// ld r10,528(r31)
	ctx.r10.u64 = REX_LOAD_U64(ctx.r31.u32 + 528);
	// std r11,88(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 88, ctx.r11.u64);
	// bl 0x826cbd60
	ctx.lr = 0x826D4984;
	sub_826CBD60(ctx, base);
	// addi r30,r30,-1
	ctx.r30.s64 = ctx.r30.s64 + -1;
	// addi r29,r29,128
	ctx.r29.s64 = ctx.r29.s64 + 128;
	// cmplwi cr6,r30,0
	ctx.cr6.Compare<u32>(ctx.r30.u32, 0, ctx.xer);
	// bne cr6,0x826d4958
	if (!ctx.cr6.eq) goto loc_826D4958;
	// b 0x826d49d4
	goto loc_826D49D4;
loc_826D4998:
	// ld r11,472(r31)
	ctx.r11.u64 = REX_LOAD_U64(ctx.r31.u32 + 472);
	// mr r3,r29
	ctx.r3.u64 = ctx.r29.u64;
	// ld r4,416(r31)
	ctx.r4.u64 = REX_LOAD_U64(ctx.r31.u32 + 416);
	// ld r5,424(r31)
	ctx.r5.u64 = REX_LOAD_U64(ctx.r31.u32 + 424);
	// ld r6,432(r31)
	ctx.r6.u64 = REX_LOAD_U64(ctx.r31.u32 + 432);
	// ld r7,440(r31)
	ctx.r7.u64 = REX_LOAD_U64(ctx.r31.u32 + 440);
	// ld r8,448(r31)
	ctx.r8.u64 = REX_LOAD_U64(ctx.r31.u32 + 448);
	// ld r9,456(r31)
	ctx.r9.u64 = REX_LOAD_U64(ctx.r31.u32 + 456);
	// ld r10,464(r31)
	ctx.r10.u64 = REX_LOAD_U64(ctx.r31.u32 + 464);
	// std r11,88(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 88, ctx.r11.u64);
	// bl 0x826cbd60
	ctx.lr = 0x826D49C4;
	sub_826CBD60(ctx, base);
	// addi r30,r30,-1
	ctx.r30.s64 = ctx.r30.s64 + -1;
	// addi r29,r29,128
	ctx.r29.s64 = ctx.r29.s64 + 128;
	// cmplwi cr6,r30,0
	ctx.cr6.Compare<u32>(ctx.r30.u32, 0, ctx.xer);
	// bne cr6,0x826d4998
	if (!ctx.cr6.eq) goto loc_826D4998;
loc_826D49D4:
	// addi r28,r31,416
	ctx.r28.s64 = ctx.r31.s64 + 416;
	// li r5,0
	ctx.r5.s64 = 0;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// mr r4,r28
	ctx.r4.u64 = ctx.r28.u64;
	// bl 0x826d2d10
	ctx.lr = 0x826D49E8;
	sub_826D2D10(ctx, base);
	// li r3,15
	ctx.r3.s64 = 15;
	// bl 0x826c8a28
	ctx.lr = 0x826D49F0;
	sub_826C8A28(ctx, base);
	// cmpwi cr6,r3,0
	ctx.cr6.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// bne cr6,0x826d4a44
	if (!ctx.cr6.eq) goto loc_826D4A44;
	// li r3,16
	ctx.r3.s64 = 16;
	// bl 0x826c8a28
	ctx.lr = 0x826D4A00;
	sub_826C8A28(ctx, base);
	// cmpwi cr6,r3,0
	ctx.cr6.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// bne cr6,0x826d4a44
	if (!ctx.cr6.eq) goto loc_826D4A44;
	// lhz r30,6(r27)
	ctx.r30.u64 = REX_LOAD_U16(ctx.r27.u32 + 6);
	// lbz r29,0(r27)
	ctx.r29.u64 = REX_LOAD_U8(ctx.r27.u32 + 0);
	// cmplwi cr6,r30,33
	ctx.cr6.Compare<u32>(ctx.r30.u32, 33, ctx.xer);
	// bne cr6,0x826d4a24
	if (!ctx.cr6.eq) goto loc_826D4A24;
	// clrlwi r9,r29,24
	ctx.r9.u64 = ctx.r29.u32 & 0xFF;
	// cmplwi cr6,r9,1
	ctx.cr6.Compare<u32>(ctx.r9.u32, 1, ctx.xer);
	// beq cr6,0x826d4a54
	if (ctx.cr6.eq) goto loc_826D4A54;
loc_826D4A24:
	// li r3,25
	ctx.r3.s64 = 25;
	// bl 0x826c8a28
	ctx.lr = 0x826D4A2C;
	sub_826C8A28(ctx, base);
	// cmpwi cr6,r3,0
	ctx.cr6.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// bne cr6,0x826d4a54
	if (!ctx.cr6.eq) goto loc_826D4A54;
	// li r3,10
	ctx.r3.s64 = 10;
	// bl 0x826c8a28
	ctx.lr = 0x826D4A3C;
	sub_826C8A28(ctx, base);
	// cmpwi cr6,r3,0
	ctx.cr6.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// bne cr6,0x826d4a54
	if (!ctx.cr6.eq) goto loc_826D4A54;
loc_826D4A44:
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x826d3c30
	ctx.lr = 0x826D4A4C;
	sub_826D3C30(ctx, base);
	// lhz r30,6(r27)
	ctx.r30.u64 = REX_LOAD_U16(ctx.r27.u32 + 6);
	// lbz r29,0(r27)
	ctx.r29.u64 = REX_LOAD_U8(ctx.r27.u32 + 0);
loc_826D4A54:
	// li r3,9
	ctx.r3.s64 = 9;
	// bl 0x826c8a28
	ctx.lr = 0x826D4A5C;
	sub_826C8A28(ctx, base);
	// cmpwi cr6,r3,0
	ctx.cr6.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// beq cr6,0x826d4aa0
	if (ctx.cr6.eq) goto loc_826D4AA0;
	// li r3,2
	ctx.r3.s64 = 2;
	// bl 0x826c8a28
	ctx.lr = 0x826D4A6C;
	sub_826C8A28(ctx, base);
	// cmpwi cr6,r3,0
	ctx.cr6.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// beq cr6,0x826d4acc
	if (ctx.cr6.eq) goto loc_826D4ACC;
	// clrlwi r8,r29,24
	ctx.r8.u64 = ctx.r29.u32 & 0xFF;
	// cmplwi cr6,r8,1
	ctx.cr6.Compare<u32>(ctx.r8.u32, 1, ctx.xer);
	// bne cr6,0x826d4aa0
	if (!ctx.cr6.eq) goto loc_826D4AA0;
	// clrlwi r7,r30,16
	ctx.r7.u64 = ctx.r30.u32 & 0xFFFF;
	// cmplwi cr6,r7,80
	ctx.cr6.Compare<u32>(ctx.r7.u32, 80, ctx.xer);
	// bne cr6,0x826d4aa0
	if (!ctx.cr6.eq) goto loc_826D4AA0;
	// lwz r11,16(r27)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r27.u32 + 16);
	// cmpwi cr6,r11,1342
	ctx.cr6.Compare<i32>(ctx.r11.s32, 1342, ctx.xer);
	// blt cr6,0x826d4aa0
	if (ctx.cr6.lt) goto loc_826D4AA0;
	// cmpwi cr6,r11,1370
	ctx.cr6.Compare<i32>(ctx.r11.s32, 1370, ctx.xer);
	// ble cr6,0x826d4acc
	if (!ctx.cr6.gt) goto loc_826D4ACC;
loc_826D4AA0:
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x826d5310
	ctx.lr = 0x826D4AA8;
	sub_826D5310(ctx, base);
	// cmpwi cr6,r3,0
	ctx.cr6.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// bne cr6,0x826d4abc
	if (!ctx.cr6.eq) goto loc_826D4ABC;
	// bl 0x826cc368
	ctx.lr = 0x826D4AB4;
	sub_826CC368(ctx, base);
	// cmpwi cr6,r3,0
	ctx.cr6.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// beq cr6,0x826d4acc
	if (ctx.cr6.eq) goto loc_826D4ACC;
loc_826D4ABC:
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x826d4008
	ctx.lr = 0x826D4AC4;
	sub_826D4008(ctx, base);
	// lhz r30,6(r27)
	ctx.r30.u64 = REX_LOAD_U16(ctx.r27.u32 + 6);
	// lbz r29,0(r27)
	ctx.r29.u64 = REX_LOAD_U8(ctx.r27.u32 + 0);
loc_826D4ACC:
	// li r3,15
	ctx.r3.s64 = 15;
	// bl 0x826c8a28
	ctx.lr = 0x826D4AD4;
	sub_826C8A28(ctx, base);
	// cmpwi cr6,r3,0
	ctx.cr6.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// bne cr6,0x826d4b04
	if (!ctx.cr6.eq) goto loc_826D4B04;
	// li r3,16
	ctx.r3.s64 = 16;
	// bl 0x826c8a28
	ctx.lr = 0x826D4AE4;
	sub_826C8A28(ctx, base);
	// cmpwi cr6,r3,0
	ctx.cr6.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// bne cr6,0x826d4b04
	if (!ctx.cr6.eq) goto loc_826D4B04;
	// clrlwi r6,r30,16
	ctx.r6.u64 = ctx.r30.u32 & 0xFFFF;
	// cmplwi cr6,r6,33
	ctx.cr6.Compare<u32>(ctx.r6.u32, 33, ctx.xer);
	// bne cr6,0x826d4b04
	if (!ctx.cr6.eq) goto loc_826D4B04;
	// clrlwi r5,r29,24
	ctx.r5.u64 = ctx.r29.u32 & 0xFF;
	// cmplwi cr6,r5,1
	ctx.cr6.Compare<u32>(ctx.r5.u32, 1, ctx.xer);
	// beq cr6,0x826d4b28
	if (ctx.cr6.eq) goto loc_826D4B28;
loc_826D4B04:
	// clrlwi r4,r30,16
	ctx.r4.u64 = ctx.r30.u32 & 0xFFFF;
	// cmplwi cr6,r4,38
	ctx.cr6.Compare<u32>(ctx.r4.u32, 38, ctx.xer);
	// bne cr6,0x826d4b1c
	if (!ctx.cr6.eq) goto loc_826D4B1C;
	// clrlwi r3,r29,24
	ctx.r3.u64 = ctx.r29.u32 & 0xFF;
	// cmplwi cr6,r3,1
	ctx.cr6.Compare<u32>(ctx.r3.u32, 1, ctx.xer);
	// beq cr6,0x826d4b28
	if (ctx.cr6.eq) goto loc_826D4B28;
loc_826D4B1C:
	// li r4,8
	ctx.r4.s64 = 8;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x826d7bf0
	ctx.lr = 0x826D4B28;
	sub_826D7BF0(ctx, base);
loc_826D4B28:
	// li r4,0
	ctx.r4.s64 = 0;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x826d7bf0
	ctx.lr = 0x826D4B34;
	sub_826D7BF0(ctx, base);
	// bl 0x826cc818
	ctx.lr = 0x826D4B38;
	sub_826CC818(ctx, base);
	// cmpwi cr6,r3,0
	ctx.cr6.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// beq cr6,0x826d4b6c
	if (ctx.cr6.eq) goto loc_826D4B6C;
	// li r4,0
	ctx.r4.s64 = 0;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x826da7e0
	ctx.lr = 0x826D4B4C;
	sub_826DA7E0(ctx, base);
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x826d8880
	ctx.lr = 0x826D4B54;
	sub_826D8880(ctx, base);
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x826d9858
	ctx.lr = 0x826D4B5C;
	sub_826D9858(ctx, base);
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x826db260
	ctx.lr = 0x826D4B64;
	sub_826DB260(ctx, base);
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x826dbd88
	ctx.lr = 0x826D4B6C;
	sub_826DBD88(ctx, base);
loc_826D4B6C:
	// li r3,9
	ctx.r3.s64 = 9;
	// bl 0x826c8a28
	ctx.lr = 0x826D4B74;
	sub_826C8A28(ctx, base);
	// cmpwi cr6,r3,0
	ctx.cr6.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// bne cr6,0x826d4b8c
	if (!ctx.cr6.eq) goto loc_826D4B8C;
	// li r3,10
	ctx.r3.s64 = 10;
	// bl 0x826c8a28
	ctx.lr = 0x826D4B84;
	sub_826C8A28(ctx, base);
	// cmpwi cr6,r3,0
	ctx.cr6.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// beq cr6,0x826d4b98
	if (ctx.cr6.eq) goto loc_826D4B98;
loc_826D4B8C:
	// lis r11,-32014
	ctx.r11.s64 = -2098069504;
	// addi r3,r11,-26752
	ctx.r3.s64 = ctx.r11.s64 + -26752;
	// bl 0x82545d70
	ctx.lr = 0x826D4B98;
	sub_82545D70(ctx, base);
loc_826D4B98:
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x826d8958
	ctx.lr = 0x826D4BA0;
	sub_826D8958(ctx, base);
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x826d9930
	ctx.lr = 0x826D4BA8;
	sub_826D9930(ctx, base);
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x826deb00
	ctx.lr = 0x826D4BB0;
	sub_826DEB00(ctx, base);
	// lis r11,-32015
	ctx.r11.s64 = -2098135040;
	// addi r30,r11,-6752
	ctx.r30.s64 = ctx.r11.s64 + -6752;
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// bl 0x826cb300
	ctx.lr = 0x826D4BC0;
	sub_826CB300(ctx, base);
	// addi r3,r30,224
	ctx.r3.s64 = ctx.r30.s64 + 224;
	// bl 0x826cb300
	ctx.lr = 0x826D4BC8;
	sub_826CB300(ctx, base);
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x826d5310
	ctx.lr = 0x826D4BD0;
	sub_826D5310(ctx, base);
	// lis r11,-32251
	ctx.r11.s64 = -2113601536;
	// cmpwi cr6,r3,0
	ctx.cr6.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// lfs f31,-400(r11)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -400);
	ctx.f31.f64 = f64(temp.f32);
	// bne cr6,0x826d4c50
	if (!ctx.cr6.eq) goto loc_826D4C50;
	// bl 0x826cc368
	ctx.lr = 0x826D4BE4;
	sub_826CC368(ctx, base);
	// cmpwi cr6,r3,0
	ctx.cr6.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// bne cr6,0x826d4c50
	if (!ctx.cr6.eq) goto loc_826D4C50;
	// ld r11,408(r31)
	ctx.r11.u64 = REX_LOAD_U64(ctx.r31.u32 + 408);
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// ld r4,352(r31)
	ctx.r4.u64 = REX_LOAD_U64(ctx.r31.u32 + 352);
	// fmr f1,f31
	ctx.fpscr.DisableFlushMode();
	ctx.f1.f64 = ctx.f31.f64;
	// ld r5,360(r31)
	ctx.r5.u64 = REX_LOAD_U64(ctx.r31.u32 + 360);
	// ld r6,368(r31)
	ctx.r6.u64 = REX_LOAD_U64(ctx.r31.u32 + 368);
	// ld r7,376(r31)
	ctx.r7.u64 = REX_LOAD_U64(ctx.r31.u32 + 376);
	// ld r8,384(r31)
	ctx.r8.u64 = REX_LOAD_U64(ctx.r31.u32 + 384);
	// ld r9,392(r31)
	ctx.r9.u64 = REX_LOAD_U64(ctx.r31.u32 + 392);
	// ld r10,400(r31)
	ctx.r10.u64 = REX_LOAD_U64(ctx.r31.u32 + 400);
	// std r11,88(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 88, ctx.r11.u64);
	// bl 0x826cb510
	ctx.lr = 0x826D4C1C;
	sub_826CB510(ctx, base);
	// ld r11,408(r31)
	ctx.r11.u64 = REX_LOAD_U64(ctx.r31.u32 + 408);
	// addi r3,r30,224
	ctx.r3.s64 = ctx.r30.s64 + 224;
	// ld r4,352(r31)
	ctx.r4.u64 = REX_LOAD_U64(ctx.r31.u32 + 352);
	// fmr f1,f31
	ctx.fpscr.DisableFlushMode();
	ctx.f1.f64 = ctx.f31.f64;
	// ld r5,360(r31)
	ctx.r5.u64 = REX_LOAD_U64(ctx.r31.u32 + 360);
	// ld r6,368(r31)
	ctx.r6.u64 = REX_LOAD_U64(ctx.r31.u32 + 368);
	// ld r7,376(r31)
	ctx.r7.u64 = REX_LOAD_U64(ctx.r31.u32 + 376);
	// ld r8,384(r31)
	ctx.r8.u64 = REX_LOAD_U64(ctx.r31.u32 + 384);
	// ld r9,392(r31)
	ctx.r9.u64 = REX_LOAD_U64(ctx.r31.u32 + 392);
	// ld r10,400(r31)
	ctx.r10.u64 = REX_LOAD_U64(ctx.r31.u32 + 400);
	// std r11,88(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 88, ctx.r11.u64);
	// bl 0x826cb510
	ctx.lr = 0x826D4C4C;
	sub_826CB510(ctx, base);
	// b 0x826d4cd0
	goto loc_826D4CD0;
loc_826D4C50:
	// li r3,3
	ctx.r3.s64 = 3;
	// bl 0x826c8a28
	ctx.lr = 0x826D4C58;
	sub_826C8A28(ctx, base);
	// cmpwi cr6,r3,0
	ctx.cr6.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// bne cr6,0x826d4cd0
	if (!ctx.cr6.eq) goto loc_826D4CD0;
	// li r3,5
	ctx.r3.s64 = 5;
	// bl 0x826c8a28
	ctx.lr = 0x826D4C68;
	sub_826C8A28(ctx, base);
	// cmpwi cr6,r3,0
	ctx.cr6.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// bne cr6,0x826d4cd0
	if (!ctx.cr6.eq) goto loc_826D4CD0;
	// ld r11,56(r28)
	ctx.r11.u64 = REX_LOAD_U64(ctx.r28.u32 + 56);
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// ld r4,0(r28)
	ctx.r4.u64 = REX_LOAD_U64(ctx.r28.u32 + 0);
	// fmr f1,f31
	ctx.fpscr.DisableFlushMode();
	ctx.f1.f64 = ctx.f31.f64;
	// ld r5,8(r28)
	ctx.r5.u64 = REX_LOAD_U64(ctx.r28.u32 + 8);
	// ld r6,16(r28)
	ctx.r6.u64 = REX_LOAD_U64(ctx.r28.u32 + 16);
	// ld r7,24(r28)
	ctx.r7.u64 = REX_LOAD_U64(ctx.r28.u32 + 24);
	// ld r8,32(r28)
	ctx.r8.u64 = REX_LOAD_U64(ctx.r28.u32 + 32);
	// ld r9,40(r28)
	ctx.r9.u64 = REX_LOAD_U64(ctx.r28.u32 + 40);
	// ld r10,48(r28)
	ctx.r10.u64 = REX_LOAD_U64(ctx.r28.u32 + 48);
	// std r11,88(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 88, ctx.r11.u64);
	// bl 0x826cb510
	ctx.lr = 0x826D4CA0;
	sub_826CB510(ctx, base);
	// ld r11,56(r28)
	ctx.r11.u64 = REX_LOAD_U64(ctx.r28.u32 + 56);
	// addi r3,r30,224
	ctx.r3.s64 = ctx.r30.s64 + 224;
	// ld r4,0(r28)
	ctx.r4.u64 = REX_LOAD_U64(ctx.r28.u32 + 0);
	// fmr f1,f31
	ctx.fpscr.DisableFlushMode();
	ctx.f1.f64 = ctx.f31.f64;
	// ld r5,8(r28)
	ctx.r5.u64 = REX_LOAD_U64(ctx.r28.u32 + 8);
	// ld r6,16(r28)
	ctx.r6.u64 = REX_LOAD_U64(ctx.r28.u32 + 16);
	// ld r7,24(r28)
	ctx.r7.u64 = REX_LOAD_U64(ctx.r28.u32 + 24);
	// ld r8,32(r28)
	ctx.r8.u64 = REX_LOAD_U64(ctx.r28.u32 + 32);
	// ld r9,40(r28)
	ctx.r9.u64 = REX_LOAD_U64(ctx.r28.u32 + 40);
	// ld r10,48(r28)
	ctx.r10.u64 = REX_LOAD_U64(ctx.r28.u32 + 48);
	// std r11,88(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 88, ctx.r11.u64);
	// bl 0x826cb510
	ctx.lr = 0x826D4CD0;
	sub_826CB510(ctx, base);
loc_826D4CD0:
	// lhz r10,6(r27)
	ctx.r10.u64 = REX_LOAD_U16(ctx.r27.u32 + 6);
	// cmplwi cr6,r10,26
	ctx.cr6.Compare<u32>(ctx.r10.u32, 26, ctx.xer);
	// bne cr6,0x826d4d10
	if (!ctx.cr6.eq) goto loc_826D4D10;
	// lbz r8,0(r27)
	ctx.r8.u64 = REX_LOAD_U8(ctx.r27.u32 + 0);
	// cmplwi cr6,r8,1
	ctx.cr6.Compare<u32>(ctx.r8.u32, 1, ctx.xer);
	// bne cr6,0x826d4d10
	if (!ctx.cr6.eq) goto loc_826D4D10;
	// lis r11,-32017
	ctx.r11.s64 = -2098266112;
	// fmr f1,f31
	ctx.fpscr.DisableFlushMode();
	ctx.f1.f64 = ctx.f31.f64;
	// li r10,32
	ctx.r10.s64 = 32;
	// addi r11,r11,-17616
	ctx.r11.s64 = ctx.r11.s64 + -17616;
	// li r5,0
	ctx.r5.s64 = 0;
	// addi r3,r11,3640
	ctx.r3.s64 = ctx.r11.s64 + 3640;
	// sth r10,3652(r11)
	REX_STORE_U16(ctx.r11.u32 + 3652, ctx.r10.u16);
	// li r10,0
	ctx.r10.s64 = 0;
	// stw r10,3656(r11)
	REX_STORE_U32(ctx.r11.u32 + 3656, ctx.r10.u32);
	// bl 0x8254c9c0
	ctx.lr = 0x826D4D10;
	sub_8254C9C0(ctx, base);
loc_826D4D10:
	// lis r11,-31974
	ctx.r11.s64 = -2095448064;
	// lbz r6,0(r27)
	ctx.r6.u64 = REX_LOAD_U8(ctx.r27.u32 + 0);
	// addi r10,r11,-25600
	ctx.r10.s64 = ctx.r11.s64 + -25600;
	// lis r11,-31974
	ctx.r11.s64 = -2095448064;
	// cmplwi cr6,r6,1
	ctx.cr6.Compare<u32>(ctx.r6.u32, 1, ctx.xer);
	// addi r9,r11,-25008
	ctx.r9.s64 = ctx.r11.s64 + -25008;
	// beq cr6,0x826d4d60
	if (ctx.cr6.eq) goto loc_826D4D60;
	// lbz r5,23744(r25)
	ctx.r5.u64 = spoof.mode;  // story-stage
	// cmplwi cr6,r5,3
	ctx.cr6.Compare<u32>(ctx.r5.u32, 3, ctx.xer);
	// beq cr6,0x826d4d60
	if (ctx.cr6.eq) goto loc_826D4D60;
	// lis r11,-32234
	ctx.r11.s64 = -2112487424;
	// li r4,-16
	ctx.r4.s64 = -16;
	// addi r11,r11,21872
	ctx.r11.s64 = ctx.r11.s64 + 21872;
	// lvx128 v0,r4,r11
	ea = (ctx.r4.u32 + ctx.r11.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vor v13,v0,v0
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_load_si128((simde__m128i*)ctx.v0.u8));
	// stvx v13,r0,r9
	ea = (ctx.r9.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v13.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lvx128 v13,r0,r11
	ea = (ctx.r11.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vor v12,v13,v13
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_load_si128((simde__m128i*)ctx.v13.u8));
	// stvx v12,r0,r10
	ea = (ctx.r10.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v12.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// b 0x826d4d68
	goto loc_826D4D68;
loc_826D4D60:
	// lvx128 v0,r0,r9
	ea = (ctx.r9.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lvx128 v13,r0,r10
	ea = (ctx.r10.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
loc_826D4D68:
	// lwz r11,24504(r26)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r26.u32 + 24504);
	// cmpwi cr6,r11,0
	ctx.cr6.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// bne cr6,0x826d4dc8
	if (!ctx.cr6.eq) goto loc_826D4DC8;
	// lwz r11,13800(r24)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r24.u32 + 13800);
	// cmpwi cr6,r11,0
	ctx.cr6.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// beq cr6,0x826d4d8c
	if (ctx.cr6.eq) goto loc_826D4D8C;
	// lwz r11,25428(r23)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r23.u32 + 25428);
	// cmpwi cr6,r11,0
	ctx.cr6.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// bne cr6,0x826d4dc8
	if (!ctx.cr6.eq) goto loc_826D4DC8;
loc_826D4D8C:
	// lis r10,-32229
	ctx.r10.s64 = -2112159744;
	// lis r11,-31988
	ctx.r11.s64 = -2096365568;
	// li r6,0
	ctx.r6.s64 = 0;
	// addi r11,r11,23488
	ctx.r11.s64 = ctx.r11.s64 + 23488;
	// li r5,0
	ctx.r5.s64 = 0;
	// lfs f0,28908(r10)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + 28908);
	ctx.f0.f64 = f64(temp.f32);
	// li r10,2
	ctx.r10.s64 = 2;
	// li r4,0
	ctx.r4.s64 = 0;
	// li r3,0
	ctx.r3.s64 = 0;
	// stvx v0,r0,r11
	ea = (ctx.r11.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// li r12,16
	ctx.r12.s64 = 16;
	// stvx v13,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v13.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// stfs f0,36(r11)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r11.u32 + 36, temp.u32);
	// stw r10,32(r11)
	REX_STORE_U32(ctx.r11.u32 + 32, ctx.r10.u32);
	// bl 0x824597d0
	ctx.lr = 0x826D4DC8;
	sub_824597D0(ctx, base);
loc_826D4DC8:
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x826d6378
	ctx.lr = 0x826D4DD0;
	sub_826D6378(ctx, base);
	// addi r1,r1,192
	ctx.r1.s64 = ctx.r1.s64 + 192;
	// lfd f31,-88(r1)
	ctx.f31.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -88);
	// b 0x82a02e34
	__restgprlr_23(ctx, base);
	return;
}

void CopyOf_sub_825F9400(PPCContext& __restrict ctx, uint8_t* base, const doa4::stage_tiers::StorySpoofParams& spoof) {
	REX_FUNC_PROLOGUE();
	// lis r11,-31997
	ctx.r11.s64 = -2096955392;
	// lbz r11,23744(r11)
	ctx.r11.u64 = spoof.mode;  // story-stage
	// cmplwi cr6,r11,3
	ctx.cr6.Compare<u32>(ctx.r11.u32, 3, ctx.xer);
	// bne cr6,0x825f9468
	if (!ctx.cr6.eq) goto loc_825F9468;
	// lis r11,-31989
	ctx.r11.s64 = -2096431104;
	// lis r10,-32003
	ctx.r10.s64 = -2097348608;
	// addi r11,r11,-12340
	ctx.r11.s64 = ctx.r11.s64 + -12340;
	// lbz r10,-13245(r10)
	ctx.r10.u64 = spoof.bout;  // story-stage
	// lbz r11,1(r11)
	ctx.r11.u64 = spoof.ch;  // story-stage
	// cmplwi cr6,r11,24
	ctx.cr6.Compare<u32>(ctx.r11.u32, 24, ctx.xer);
	// bne cr6,0x825f9438
	if (!ctx.cr6.eq) goto loc_825F9438;
	// clrlwi r9,r10,24
	ctx.r9.u64 = ctx.r10.u32 & 0xFF;
	// cmplwi cr6,r9,6
	ctx.cr6.Compare<u32>(ctx.r9.u32, 6, ctx.xer);
	// beq cr6,0x825f9460
	if (ctx.cr6.eq) goto loc_825F9460;
loc_825F9438:
	// cmplwi cr6,r11,0
	ctx.cr6.Compare<u32>(ctx.r11.u32, 0, ctx.xer);
	// bne cr6,0x825f944c
	if (!ctx.cr6.eq) goto loc_825F944C;
	// clrlwi r8,r10,24
	ctx.r8.u64 = ctx.r10.u32 & 0xFF;
	// cmplwi cr6,r8,6
	ctx.cr6.Compare<u32>(ctx.r8.u32, 6, ctx.xer);
	// beq cr6,0x825f9460
	if (ctx.cr6.eq) goto loc_825F9460;
loc_825F944C:
	// cmplwi cr6,r11,7
	ctx.cr6.Compare<u32>(ctx.r11.u32, 7, ctx.xer);
	// bne cr6,0x825f9468
	if (!ctx.cr6.eq) goto loc_825F9468;
	// clrlwi r7,r10,24
	ctx.r7.u64 = ctx.r10.u32 & 0xFF;
	// cmplwi cr6,r7,6
	ctx.cr6.Compare<u32>(ctx.r7.u32, 6, ctx.xer);
	// bne cr6,0x825f9468
	if (!ctx.cr6.eq) goto loc_825F9468;
loc_825F9460:
	// li r3,1
	ctx.r3.s64 = 1;
	// blr 
	return;
loc_825F9468:
	// lis r11,-31997
	ctx.r11.s64 = -2096955392;
	// addi r11,r11,27184
	ctx.r11.s64 = ctx.r11.s64 + 27184;
	// lhz r6,6(r11)
	ctx.r6.u64 = REX_LOAD_U16(ctx.r11.u32 + 6);
	// cmplwi cr6,r6,50
	ctx.cr6.Compare<u32>(ctx.r6.u32, 50, ctx.xer);
	// bne cr6,0x825f948c
	if (!ctx.cr6.eq) goto loc_825F948C;
	// lbz r5,0(r11)
	ctx.r5.u64 = REX_LOAD_U8(ctx.r11.u32 + 0);
	// li r3,1
	ctx.r3.s64 = 1;
	// cmplwi cr6,r5,1
	ctx.cr6.Compare<u32>(ctx.r5.u32, 1, ctx.xer);
	// beqlr cr6
	if (ctx.cr6.eq) return;
loc_825F948C:
	// li r3,0
	ctx.r3.s64 = 0;
	// blr 
	return;
}

void CopyOf_sub_825F9518(PPCContext& __restrict ctx, uint8_t* base, const doa4::stage_tiers::StorySpoofParams& spoof) {
	REX_FUNC_PROLOGUE();
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02df8
	ctx.lr = 0x825F9520;
	__savegprlr_28(ctx, base);
	// lis r11,-31997
	ctx.r11.s64 = -2096955392;
	// li r29,0
	ctx.r29.s64 = 0;
	// lbz r10,23744(r11)
	ctx.r10.u64 = spoof.mode;  // story-stage
	// lis r11,-31989
	ctx.r11.s64 = -2096431104;
	// addi r11,r11,-12340
	ctx.r11.s64 = ctx.r11.s64 + -12340;
	// cmplwi cr6,r10,3
	ctx.cr6.Compare<u32>(ctx.r10.u32, 3, ctx.xer);
	// lbz r9,1(r11)
	ctx.r9.u64 = spoof.ch;  // story-stage
	// bne cr6,0x825f9560
	if (!ctx.cr6.eq) goto loc_825F9560;
	// clrlwi r11,r9,24
	ctx.r11.u64 = ctx.r9.u32 & 0xFF;
	// cmplwi cr6,r11,24
	ctx.cr6.Compare<u32>(ctx.r11.u32, 24, ctx.xer);
	// beq cr6,0x825f9554
	if (ctx.cr6.eq) goto loc_825F9554;
	// cmplwi cr6,r11,0
	ctx.cr6.Compare<u32>(ctx.r11.u32, 0, ctx.xer);
	// bne cr6,0x825f9558
	if (!ctx.cr6.eq) goto loc_825F9558;
loc_825F9554:
	// li r29,1
	ctx.r29.s64 = 1;
loc_825F9558:
	// cmplwi cr6,r10,3
	ctx.cr6.Compare<u32>(ctx.r10.u32, 3, ctx.xer);
	// beq cr6,0x825f9568
	if (ctx.cr6.eq) goto loc_825F9568;
loc_825F9560:
	// li r30,1
	ctx.r30.s64 = 1;
	// b 0x825f956c
	goto loc_825F956C;
loc_825F9568:
	// li r30,0
	ctx.r30.s64 = 0;
loc_825F956C:
	// cmplwi cr6,r10,3
	ctx.cr6.Compare<u32>(ctx.r10.u32, 3, ctx.xer);
	// bne cr6,0x825f9598
	if (!ctx.cr6.eq) goto loc_825F9598;
	// clrlwi r11,r9,24
	ctx.r11.u64 = ctx.r9.u32 & 0xFF;
	// cmplwi cr6,r11,11
	ctx.cr6.Compare<u32>(ctx.r11.u32, 11, ctx.xer);
	// bne cr6,0x825f9598
	if (!ctx.cr6.eq) goto loc_825F9598;
	// lis r11,-32003
	ctx.r11.s64 = -2097348608;
	// lbz r10,-13245(r11)
	ctx.r10.u64 = spoof.bout;  // story-stage
	// cmplwi cr6,r10,4
	ctx.cr6.Compare<u32>(ctx.r10.u32, 4, ctx.xer);
	// bne cr6,0x825f9598
	if (!ctx.cr6.eq) goto loc_825F9598;
loc_825F9590:
	// li r3,1
	ctx.r3.s64 = 1;
	// b 0x82a02e48
	__restgprlr_28(ctx, base);
	return;
loc_825F9598:
	// lis r11,-31967
	ctx.r11.s64 = -2094989312;
	// lis r10,-32003
	ctx.r10.s64 = -2097348608;
	// addi r31,r11,-12016
	ctx.r31.s64 = ctx.r11.s64 + -12016;
	// lis r11,-32028
	ctx.r11.s64 = -2098987008;
	// li r3,0
	ctx.r3.s64 = 0;
	// addi r7,r11,-30952
	ctx.r7.s64 = ctx.r11.s64 + -30952;
	// lis r11,-31997
	ctx.r11.s64 = -2096955392;
	// lbz r4,-13977(r10)
	ctx.r4.u64 = REX_LOAD_U8(ctx.r10.u32 + -13977);
	// addi r6,r31,3868
	ctx.r6.s64 = ctx.r31.s64 + 3868;
	// addi r5,r11,23748
	ctx.r5.s64 = ctx.r11.s64 + 23748;
loc_825F95C0:
	// cmpwi cr6,r3,0
	ctx.cr6.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// blt cr6,0x825f9630
	if (ctx.cr6.lt) goto loc_825F9630;
	// cmpwi cr6,r3,5
	ctx.cr6.Compare<i32>(ctx.r3.s32, 5, ctx.xer);
	// bge cr6,0x825f9630
	if (!ctx.cr6.lt) goto loc_825F9630;
	// lbz r9,-32(r6)
	ctx.r9.u64 = REX_LOAD_U8(ctx.r6.u32 + -32);
	// cmplwi cr6,r9,0
	ctx.cr6.Compare<u32>(ctx.r9.u32, 0, ctx.xer);
	// beq cr6,0x825f9630
	if (ctx.cr6.eq) goto loc_825F9630;
	// lbz r8,-29(r6)
	ctx.r8.u64 = REX_LOAD_U8(ctx.r6.u32 + -29);
	// cmplwi cr6,r8,3
	ctx.cr6.Compare<u32>(ctx.r8.u32, 3, ctx.xer);
	// bne cr6,0x825f9630
	if (!ctx.cr6.eq) goto loc_825F9630;
	// clrlwi r11,r4,24
	ctx.r11.u64 = ctx.r4.u32 & 0xFF;
	// addi r9,r7,4
	ctx.r9.s64 = ctx.r7.s64 + 4;
	// li r10,0
	ctx.r10.s64 = 0;
	// lbzx r11,r11,r5
	ctx.r11.u64 = REX_LOAD_U8(ctx.r11.u32 + ctx.r5.u32);
	// rotlwi r11,r11,3
	ctx.r11.u64 = __builtin_rotateleft32(ctx.r11.u32, 3);
	// lwzx r9,r11,r9
	ctx.r9.u64 = REX_LOAD_U32(ctx.r11.u32 + ctx.r9.u32);
	// cmpwi cr6,r9,0
	ctx.cr6.Compare<i32>(ctx.r9.s32, 0, ctx.xer);
	// ble cr6,0x825f9630
	if (!ctx.cr6.gt) goto loc_825F9630;
	// lwz r8,0(r6)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r6.u32 + 0);
	// lwzx r11,r11,r7
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + ctx.r7.u32);
loc_825F9610:
	// lhz r28,0(r11)
	ctx.r28.u64 = REX_LOAD_U16(ctx.r11.u32 + 0);
	// extsh r28,r28
	ctx.r28.s64 = ctx.r28.s16;
	// cmpw cr6,r8,r28
	ctx.cr6.Compare<i32>(ctx.r8.s32, ctx.r28.s32, ctx.xer);
	// beq cr6,0x825f972c
	if (ctx.cr6.eq) goto loc_825F972C;
	// addi r10,r10,1
	ctx.r10.s64 = ctx.r10.s64 + 1;
	// addi r11,r11,2
	ctx.r11.s64 = ctx.r11.s64 + 2;
	// cmpw cr6,r10,r9
	ctx.cr6.Compare<i32>(ctx.r10.s32, ctx.r9.s32, ctx.xer);
	// blt cr6,0x825f9610
	if (ctx.cr6.lt) goto loc_825F9610;
loc_825F9630:
	// addi r6,r6,4336
	ctx.r6.s64 = ctx.r6.s64 + 4336;
	// addi r8,r31,25548
	ctx.r8.s64 = ctx.r31.s64 + 25548;
	// addi r3,r3,1
	ctx.r3.s64 = ctx.r3.s64 + 1;
	// cmpw cr6,r6,r8
	ctx.cr6.Compare<i32>(ctx.r6.s32, ctx.r8.s32, ctx.xer);
	// blt cr6,0x825f95c0
	if (ctx.cr6.lt) goto loc_825F95C0;
	// cmpwi cr6,r29,0
	ctx.cr6.Compare<i32>(ctx.r29.s32, 0, ctx.xer);
	// bne cr6,0x825f972c
	if (!ctx.cr6.eq) goto loc_825F972C;
	// cmpwi cr6,r30,0
	ctx.cr6.Compare<i32>(ctx.r30.s32, 0, ctx.xer);
	// bne cr6,0x825f972c
	if (!ctx.cr6.eq) goto loc_825F972C;
	// lis r11,-31997
	ctx.r11.s64 = -2096955392;
	// addi r11,r11,27184
	ctx.r11.s64 = ctx.r11.s64 + 27184;
	// lhz r10,6(r11)
	ctx.r10.u64 = REX_LOAD_U16(ctx.r11.u32 + 6);
	// lbz r11,0(r11)
	ctx.r11.u64 = REX_LOAD_U8(ctx.r11.u32 + 0);
	// cmpwi cr6,r10,50
	ctx.cr6.Compare<i32>(ctx.r10.s32, 50, ctx.xer);
	// bne cr6,0x825f9678
	if (!ctx.cr6.eq) goto loc_825F9678;
	// clrlwi r7,r11,24
	ctx.r7.u64 = ctx.r11.u32 & 0xFF;
	// cmplwi cr6,r7,1
	ctx.cr6.Compare<u32>(ctx.r7.u32, 1, ctx.xer);
	// beq cr6,0x825f972c
	if (ctx.cr6.eq) goto loc_825F972C;
loc_825F9678:
	// cmpwi cr6,r10,67
	ctx.cr6.Compare<i32>(ctx.r10.s32, 67, ctx.xer);
	// bne cr6,0x825f968c
	if (!ctx.cr6.eq) goto loc_825F968C;
	// clrlwi r6,r11,24
	ctx.r6.u64 = ctx.r11.u32 & 0xFF;
	// cmplwi cr6,r6,1
	ctx.cr6.Compare<u32>(ctx.r6.u32, 1, ctx.xer);
	// beq cr6,0x825f972c
	if (ctx.cr6.eq) goto loc_825F972C;
loc_825F968C:
	// cmpwi cr6,r10,64
	ctx.cr6.Compare<i32>(ctx.r10.s32, 64, ctx.xer);
	// bne cr6,0x825f96a0
	if (!ctx.cr6.eq) goto loc_825F96A0;
	// clrlwi r5,r11,24
	ctx.r5.u64 = ctx.r11.u32 & 0xFF;
	// cmplwi cr6,r5,1
	ctx.cr6.Compare<u32>(ctx.r5.u32, 1, ctx.xer);
	// beq cr6,0x825f972c
	if (ctx.cr6.eq) goto loc_825F972C;
loc_825F96A0:
	// cmpwi cr6,r10,56
	ctx.cr6.Compare<i32>(ctx.r10.s32, 56, ctx.xer);
	// bne cr6,0x825f96b4
	if (!ctx.cr6.eq) goto loc_825F96B4;
	// clrlwi r4,r11,24
	ctx.r4.u64 = ctx.r11.u32 & 0xFF;
	// cmplwi cr6,r4,1
	ctx.cr6.Compare<u32>(ctx.r4.u32, 1, ctx.xer);
	// beq cr6,0x825f972c
	if (ctx.cr6.eq) goto loc_825F972C;
loc_825F96B4:
	// cmpwi cr6,r10,46
	ctx.cr6.Compare<i32>(ctx.r10.s32, 46, ctx.xer);
	// bne cr6,0x825f96c8
	if (!ctx.cr6.eq) goto loc_825F96C8;
	// clrlwi r3,r11,24
	ctx.r3.u64 = ctx.r11.u32 & 0xFF;
	// cmplwi cr6,r3,1
	ctx.cr6.Compare<u32>(ctx.r3.u32, 1, ctx.xer);
	// beq cr6,0x825f972c
	if (ctx.cr6.eq) goto loc_825F972C;
loc_825F96C8:
	// cmpwi cr6,r10,49
	ctx.cr6.Compare<i32>(ctx.r10.s32, 49, ctx.xer);
	// bne cr6,0x825f96dc
	if (!ctx.cr6.eq) goto loc_825F96DC;
	// clrlwi r9,r11,24
	ctx.r9.u64 = ctx.r11.u32 & 0xFF;
	// cmplwi cr6,r9,1
	ctx.cr6.Compare<u32>(ctx.r9.u32, 1, ctx.xer);
	// beq cr6,0x825f972c
	if (ctx.cr6.eq) goto loc_825F972C;
loc_825F96DC:
	// cmpwi cr6,r10,35
	ctx.cr6.Compare<i32>(ctx.r10.s32, 35, ctx.xer);
	// bne cr6,0x825f96f0
	if (!ctx.cr6.eq) goto loc_825F96F0;
	// clrlwi r8,r11,24
	ctx.r8.u64 = ctx.r11.u32 & 0xFF;
	// cmplwi cr6,r8,1
	ctx.cr6.Compare<u32>(ctx.r8.u32, 1, ctx.xer);
	// beq cr6,0x825f972c
	if (ctx.cr6.eq) goto loc_825F972C;
loc_825F96F0:
	// cmpwi cr6,r10,29
	ctx.cr6.Compare<i32>(ctx.r10.s32, 29, ctx.xer);
	// bne cr6,0x825f9704
	if (!ctx.cr6.eq) goto loc_825F9704;
	// clrlwi r7,r11,24
	ctx.r7.u64 = ctx.r11.u32 & 0xFF;
	// cmplwi cr6,r7,1
	ctx.cr6.Compare<u32>(ctx.r7.u32, 1, ctx.xer);
	// beq cr6,0x825f972c
	if (ctx.cr6.eq) goto loc_825F972C;
loc_825F9704:
	// cmpwi cr6,r10,60
	ctx.cr6.Compare<i32>(ctx.r10.s32, 60, ctx.xer);
	// bne cr6,0x825f9718
	if (!ctx.cr6.eq) goto loc_825F9718;
	// clrlwi r6,r11,24
	ctx.r6.u64 = ctx.r11.u32 & 0xFF;
	// cmplwi cr6,r6,1
	ctx.cr6.Compare<u32>(ctx.r6.u32, 1, ctx.xer);
	// beq cr6,0x825f972c
	if (ctx.cr6.eq) goto loc_825F972C;
loc_825F9718:
	// cmpwi cr6,r10,34
	ctx.cr6.Compare<i32>(ctx.r10.s32, 34, ctx.xer);
	// bne cr6,0x825f9590
	if (!ctx.cr6.eq) goto loc_825F9590;
	// clrlwi r5,r11,24
	ctx.r5.u64 = ctx.r11.u32 & 0xFF;
	// cmplwi cr6,r5,1
	ctx.cr6.Compare<u32>(ctx.r5.u32, 1, ctx.xer);
	// bne cr6,0x825f9590
	if (!ctx.cr6.eq) goto loc_825F9590;
loc_825F972C:
	// li r3,0
	ctx.r3.s64 = 0;
	// b 0x82a02e48
	__restgprlr_28(ctx, base);
	return;
}

void CopyOf_sub_82606F18(PPCContext& __restrict ctx, uint8_t* base, const doa4::stage_tiers::StorySpoofParams& spoof) {
	REX_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-31997
	ctx.r11.s64 = -2096955392;
	// lbz r11,23744(r11)
	ctx.r11.u64 = spoof.mode;  // story-stage
	// cmplwi cr6,r11,3
	ctx.cr6.Compare<u32>(ctx.r11.u32, 3, ctx.xer);
	// lis r11,-31997
	ctx.r11.s64 = -2096955392;
	// addi r11,r11,27184
	ctx.r11.s64 = ctx.r11.s64 + 27184;
	// lbz r10,0(r11)
	ctx.r10.u64 = REX_LOAD_U8(ctx.r11.u32 + 0);
	// bne cr6,0x82606f84
	if (!ctx.cr6.eq) goto loc_82606F84;
	// clrlwi r9,r10,24
	ctx.r9.u64 = ctx.r10.u32 & 0xFF;
	// cmplwi cr6,r9,1
	ctx.cr6.Compare<u32>(ctx.r9.u32, 1, ctx.xer);
	// beq cr6,0x82606f84
	if (ctx.cr6.eq) goto loc_82606F84;
	// lis r11,-32251
	ctx.r11.s64 = -2113601536;
	// lis r10,-31974
	ctx.r10.s64 = -2095448064;
	// addi r11,r11,-400
	ctx.r11.s64 = ctx.r11.s64 + -400;
	// lfs f0,164(r11)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 164);
	ctx.f0.f64 = f64(temp.f32);
	// stfs f0,-10312(r10)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r10.u32 + -10312, temp.u32);
	// lis r10,-32214
	ctx.r10.s64 = -2111176704;
	// lfs f0,-19184(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -19184);
	ctx.f0.f64 = f64(temp.f32);
	// lis r10,-31974
	ctx.r10.s64 = -2095448064;
	// stfs f0,-10356(r10)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r10.u32 + -10356, temp.u32);
	// lfs f0,0(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 0);
	ctx.f0.f64 = f64(temp.f32);
	// lis r11,-31974
	ctx.r11.s64 = -2095448064;
	// stfs f0,-10316(r11)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r11.u32 + -10316, temp.u32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// lfs f0,-14576(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -14576);
	ctx.f0.f64 = f64(temp.f32);
	// lis r11,-31974
	ctx.r11.s64 = -2095448064;
	// stfs f0,-10308(r11)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r11.u32 + -10308, temp.u32);
	// blr 
	return;
loc_82606F84:
	// lhz r11,6(r11)
	ctx.r11.u64 = REX_LOAD_U16(ctx.r11.u32 + 6);
	// cmpwi cr6,r11,46
	ctx.cr6.Compare<i32>(ctx.r11.s32, 46, ctx.xer);
	// bne cr6,0x82606f9c
	if (!ctx.cr6.eq) goto loc_82606F9C;
	// clrlwi r8,r10,24
	ctx.r8.u64 = ctx.r10.u32 & 0xFF;
	// cmplwi cr6,r8,1
	ctx.cr6.Compare<u32>(ctx.r8.u32, 1, ctx.xer);
	// beq cr6,0x82606fe0
	if (ctx.cr6.eq) goto loc_82606FE0;
loc_82606F9C:
	// cmpwi cr6,r11,49
	ctx.cr6.Compare<i32>(ctx.r11.s32, 49, ctx.xer);
	// bne cr6,0x82606fb0
	if (!ctx.cr6.eq) goto loc_82606FB0;
	// clrlwi r7,r10,24
	ctx.r7.u64 = ctx.r10.u32 & 0xFF;
	// cmplwi cr6,r7,1
	ctx.cr6.Compare<u32>(ctx.r7.u32, 1, ctx.xer);
	// beq cr6,0x82606fe0
	if (ctx.cr6.eq) goto loc_82606FE0;
loc_82606FB0:
	// lis r11,-32251
	ctx.r11.s64 = -2113601536;
	// lis r10,-31974
	ctx.r10.s64 = -2095448064;
	// addi r11,r11,-400
	ctx.r11.s64 = ctx.r11.s64 + -400;
	// lfs f0,160(r11)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 160);
	ctx.f0.f64 = f64(temp.f32);
	// stfs f0,-10312(r10)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r10.u32 + -10312, temp.u32);
	// lfs f0,164(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 164);
	ctx.f0.f64 = f64(temp.f32);
	// lis r11,-31974
	ctx.r11.s64 = -2095448064;
	// stfs f0,-10356(r11)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r11.u32 + -10356, temp.u32);
	// lis r11,-32225
	ctx.r11.s64 = -2111897600;
	// addi r11,r11,-32604
	ctx.r11.s64 = ctx.r11.s64 + -32604;
	// lfs f0,124(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 124);
	ctx.f0.f64 = f64(temp.f32);
	// b 0x82607008
	goto loc_82607008;
loc_82606FE0:
	// lis r11,-32229
	ctx.r11.s64 = -2112159744;
	// lfs f0,29464(r11)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 29464);
	ctx.f0.f64 = f64(temp.f32);
	// lis r11,-31974
	ctx.r11.s64 = -2095448064;
	// stfs f0,-10312(r11)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r11.u32 + -10312, temp.u32);
	// lis r11,-32214
	ctx.r11.s64 = -2111176704;
	// lfs f0,-19184(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -19184);
	ctx.f0.f64 = f64(temp.f32);
	// lis r11,-31974
	ctx.r11.s64 = -2095448064;
	// stfs f0,-10356(r11)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r11.u32 + -10356, temp.u32);
	// lis r11,-32225
	ctx.r11.s64 = -2111897600;
	// lfs f0,-32604(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -32604);
	ctx.f0.f64 = f64(temp.f32);
loc_82607008:
	// lis r11,-31974
	ctx.r11.s64 = -2095448064;
	// stfs f0,-10316(r11)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r11.u32 + -10316, temp.u32);
	// lis r11,-32234
	ctx.r11.s64 = -2112487424;
	// lfs f0,-7524(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -7524);
	ctx.f0.f64 = f64(temp.f32);
	// lis r11,-31974
	ctx.r11.s64 = -2095448064;
	// stfs f0,-10308(r11)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r11.u32 + -10308, temp.u32);
	// blr 
	return;
}

void CopyOf_sub_825F4410(PPCContext& __restrict ctx, uint8_t* base, const doa4::stage_tiers::StorySpoofParams& spoof) {
	REX_FUNC_PROLOGUE();
	PPCRegister temp{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02df8
	ctx.lr = 0x825F4418;
	__savegprlr_28(ctx, base);
	// stwu r1,-160(r1)
	ea = -160 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lis r11,-31984
	ctx.r11.s64 = -2096103424;
	// lbz r11,7995(r11)
	ctx.r11.u64 = REX_LOAD_U8(ctx.r11.u32 + 7995);
	// cmplwi cr6,r11,0
	ctx.cr6.Compare<u32>(ctx.r11.u32, 0, ctx.xer);
	// lis r11,-31929
	ctx.r11.s64 = -2092498944;
	// addi r9,r11,-18208
	ctx.r9.s64 = ctx.r11.s64 + -18208;
	// bne cr6,0x825f4448
	if (!ctx.cr6.eq) goto loc_825F4448;
	// lis r11,-32061
	ctx.r11.s64 = -2101149696;
	// lfs f0,4(r9)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r9.u32 + 4);
	ctx.f0.f64 = f64(temp.f32);
	// lfs f13,-24724(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -24724);
	ctx.f13.f64 = f64(temp.f32);
	// fadds f0,f0,f13
	ctx.f0.f64 = f64(f32(ctx.f0.f64 + ctx.f13.f64));
	// stfs f0,4(r9)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r9.u32 + 4, temp.u32);
loc_825F4448:
	// lwz r6,12(r9)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r9.u32 + 12);
	// li r5,0
	ctx.r5.s64 = 0;
	// mr r30,r5
	ctx.r30.u64 = ctx.r5.u64;
	// cmplwi cr6,r6,0
	ctx.cr6.Compare<u32>(ctx.r6.u32, 0, ctx.xer);
	// beq cr6,0x825f457c
	if (ctx.cr6.eq) goto loc_825F457C;
	// lis r11,-31997
	ctx.r11.s64 = -2096955392;
	// lis r8,-32232
	ctx.r8.s64 = -2112356352;
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// mr r7,r5
	ctx.r7.u64 = ctx.r5.u64;
	// lbz r4,23744(r11)
	ctx.r4.u64 = spoof.mode;  // story-stage
	// lis r11,-31997
	ctx.r11.s64 = -2096955392;
	// lfs f13,-11580(r8)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r8.u32 + -11580);
	ctx.f13.f64 = f64(temp.f32);
	// lwz r8,0(r9)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r9.u32 + 0);
	// lfs f12,-14700(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -14700);
	ctx.f12.f64 = f64(temp.f32);
	// addi r31,r11,27184
	ctx.r31.s64 = ctx.r11.s64 + 27184;
loc_825F4484:
	// lwz r11,8(r9)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r9.u32 + 8);
	// cmplwi cr6,r4,3
	ctx.cr6.Compare<u32>(ctx.r4.u32, 3, ctx.xer);
	// add r10,r7,r11
	ctx.r10.u64 = ctx.r7.u64 + ctx.r11.u64;
	// addi r11,r1,96
	ctx.r11.s64 = ctx.r1.s64 + 96;
	// lwz r3,0(r10)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r10.u32 + 0);
	// lwz r29,4(r10)
	ctx.r29.u64 = REX_LOAD_U32(ctx.r10.u32 + 4);
	// lwz r28,8(r10)
	ctx.r28.u64 = REX_LOAD_U32(ctx.r10.u32 + 8);
	// lwz r10,12(r10)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r10.u32 + 12);
	// stw r3,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r3.u32);
	// stw r29,4(r11)
	REX_STORE_U32(ctx.r11.u32 + 4, ctx.r29.u32);
	// stw r28,8(r11)
	REX_STORE_U32(ctx.r11.u32 + 8, ctx.r28.u32);
	// stw r10,12(r11)
	REX_STORE_U32(ctx.r11.u32 + 12, ctx.r10.u32);
	// beq cr6,0x825f44c4
	if (ctx.cr6.eq) goto loc_825F44C4;
	// bl 0x8237de98
	ctx.lr = 0x825F44BC;
	sub_8237DE98(ctx, base);
	// cmpwi cr6,r3,0
	ctx.cr6.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// beq cr6,0x825f456c
	if (ctx.cr6.eq) goto loc_825F456C;
loc_825F44C4:
	// lhz r10,96(r1)
	ctx.r10.u64 = REX_STACK_LOAD_U16(ctx.r1.u32 + 96);
	// cmpwi cr6,r8,-1
	ctx.cr6.Compare<i32>(ctx.r8.s32, -1, ctx.xer);
	// bne cr6,0x825f44f0
	if (!ctx.cr6.eq) goto loc_825F44F0;
	// clrlwi r11,r10,16
	ctx.r11.u64 = ctx.r10.u32 & 0xFFFF;
	// lfs f8,4(r9)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r9.u32 + 4);
	ctx.f8.f64 = f64(temp.f32);
	// std r11,80(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 80, ctx.r11.u64);
	// lfd f11,80(r1)
	ctx.f11.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + 80);
	// fcfid f10,f11
	ctx.f10.f64 = f64(ctx.f11.s64);
	// frsp f9,f10
	ctx.f9.f64 = f64(f32(ctx.f10.f64));
	// fcmpu cr6,f8,f9
	ctx.cr6.Compare(ctx.f8.f64, ctx.f9.f64);
	// beq cr6,0x825f4518
	if (ctx.cr6.eq) goto loc_825F4518;
loc_825F44F0:
	// bl 0x8237de98
	ctx.lr = 0x825F44F4;
	sub_8237DE98(ctx, base);
	// cmpwi cr6,r3,0
	ctx.cr6.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// beq cr6,0x825f456c
	if (ctx.cr6.eq) goto loc_825F456C;
	// lhz r11,6(r31)
	ctx.r11.u64 = REX_LOAD_U16(ctx.r31.u32 + 6);
	// cmplw cr6,r11,r8
	ctx.cr6.Compare<u32>(ctx.r11.u32, ctx.r8.u32, ctx.xer);
	// bne cr6,0x825f456c
	if (!ctx.cr6.eq) goto loc_825F456C;
	// lwz r3,16(r31)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r31.u32 + 16);
	// clrlwi r10,r10,16
	ctx.r10.u64 = ctx.r10.u32 & 0xFFFF;
	// cmpw cr6,r10,r3
	ctx.cr6.Compare<i32>(ctx.r10.s32, ctx.r3.s32, ctx.xer);
	// bne cr6,0x825f456c
	if (!ctx.cr6.eq) goto loc_825F456C;
loc_825F4518:
	// lwz r8,100(r1)
	ctx.r8.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 100);
	// lwz r11,16(r9)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r9.u32 + 16);
	// mulli r8,r8,68
	ctx.r8.s64 = static_cast<i64>(ctx.r8.u64 * static_cast<u64>(68));
	// lbz r10,106(r1)
	ctx.r10.u64 = REX_STACK_LOAD_U8(ctx.r1.u32 + 106);
	// lbz r3,104(r1)
	ctx.r3.u64 = REX_STACK_LOAD_U8(ctx.r1.u32 + 104);
	// add r11,r8,r11
	ctx.r11.u64 = ctx.r8.u64 + ctx.r11.u64;
	// lbz r6,105(r1)
	ctx.r6.u64 = REX_STACK_LOAD_U8(ctx.r1.u32 + 105);
	// cmplwi cr6,r10,0
	ctx.cr6.Compare<u32>(ctx.r10.u32, 0, ctx.xer);
	// stfs f13,20(r11)
	ctx.fpscr.DisableFlushMode();
	temp.f32 = f32(ctx.f13.f64);
	REX_STORE_U32(ctx.r11.u32 + 20, temp.u32);
	// stw r3,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r3.u32);
	// stw r6,4(r11)
	REX_STORE_U32(ctx.r11.u32 + 4, ctx.r6.u32);
	// stw r10,28(r11)
	REX_STORE_U32(ctx.r11.u32 + 28, ctx.r10.u32);
	// beq cr6,0x825f4554
	if (ctx.cr6.eq) goto loc_825F4554;
	// fmr f0,f13
	ctx.f0.f64 = ctx.f13.f64;
	// b 0x825f4558
	goto loc_825F4558;
loc_825F4554:
	// fmr f0,f12
	ctx.f0.f64 = ctx.f12.f64;
loc_825F4558:
	// stfs f0,24(r11)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r11.u32 + 24, temp.u32);
	// sth r5,64(r11)
	REX_STORE_U16(ctx.r11.u32 + 64, ctx.r5.u16);
	// sth r5,66(r11)
	REX_STORE_U16(ctx.r11.u32 + 66, ctx.r5.u16);
	// lwz r6,12(r9)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r9.u32 + 12);
	// lwz r8,0(r9)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r9.u32 + 0);
loc_825F456C:
	// addi r30,r30,1
	ctx.r30.s64 = ctx.r30.s64 + 1;
	// addi r7,r7,16
	ctx.r7.s64 = ctx.r7.s64 + 16;
	// cmplw cr6,r30,r6
	ctx.cr6.Compare<u32>(ctx.r30.u32, ctx.r6.u32, ctx.xer);
	// blt cr6,0x825f4484
	if (ctx.cr6.lt) goto loc_825F4484;
loc_825F457C:
	// addi r1,r1,160
	ctx.r1.s64 = ctx.r1.s64 + 160;
	// b 0x82a02e48
	__restgprlr_28(ctx, base);
	return;
}

void CopyOf_sub_825FDBA8(PPCContext& __restrict ctx, uint8_t* base, const doa4::stage_tiers::StorySpoofParams& spoof) {
	REX_FUNC_PROLOGUE();
	PPCRegister temp{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02df0
	ctx.lr = 0x825FDBB0;
	__savegprlr_26(ctx, base);
	// stfd f31,-64(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + -64, ctx.f31.u64);
	// stwu r1,-144(r1)
	ea = -144 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// li r11,-1
	ctx.r11.s64 = -1;
	// lis r6,-31974
	ctx.r6.s64 = -2095448064;
	// lis r9,-32067
	ctx.r9.s64 = -2101542912;
	// lis r8,-32067
	ctx.r8.s64 = -2101542912;
	// li r27,0
	ctx.r27.s64 = 0;
	// addi r30,r6,27504
	ctx.r30.s64 = ctx.r6.s64 + 27504;
	// mr r10,r11
	ctx.r10.u64 = ctx.r11.u64;
	// addi r9,r9,20360
	ctx.r9.s64 = ctx.r9.s64 + 20360;
	// addi r8,r8,20368
	ctx.r8.s64 = ctx.r8.s64 + 20368;
	// mr r6,r27
	ctx.r6.u64 = ctx.r27.u64;
	// lis r7,-32021
	ctx.r7.s64 = -2098528256;
	// mr r26,r3
	ctx.r26.u64 = ctx.r3.u64;
	// addi r7,r7,-5824
	ctx.r7.s64 = ctx.r7.s64 + -5824;
	// stw r11,0(r9)
	REX_STORE_U32(ctx.r9.u32 + 0, ctx.r11.u32);
	// stw r10,0(r8)
	REX_STORE_U32(ctx.r8.u32 + 0, ctx.r10.u32);
	// li r29,4
	ctx.r29.s64 = 4;
	// stw r6,0(r30)
	REX_STORE_U32(ctx.r30.u32 + 0, ctx.r6.u32);
	// addi r31,r7,24
	ctx.r31.s64 = ctx.r7.s64 + 24;
	// stw r11,4(r9)
	REX_STORE_U32(ctx.r9.u32 + 4, ctx.r11.u32);
	// li r28,1
	ctx.r28.s64 = 1;
	// stw r10,4(r8)
	REX_STORE_U32(ctx.r8.u32 + 4, ctx.r10.u32);
	// stw r6,4(r30)
	REX_STORE_U32(ctx.r30.u32 + 4, ctx.r6.u32);
loc_825FDC10:
	// lwz r4,-12(r31)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r31.u32 + -12);
	// cmplwi cr6,r4,0
	ctx.cr6.Compare<u32>(ctx.r4.u32, 0, ctx.xer);
	// beq cr6,0x825fdc44
	if (ctx.cr6.eq) goto loc_825FDC44;
	// addi r3,r31,-24
	ctx.r3.s64 = ctx.r31.s64 + -24;
	// lwz r9,4(r31)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r31.u32 + 4);
	// lwz r8,0(r31)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// lwz r7,-4(r31)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r31.u32 + -4);
	// lwz r6,-8(r31)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r31.u32 + -8);
	// lwz r5,24(r31)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r31.u32 + 24);
	// lwz r11,0(r3)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32 + 0);
	// lwz r10,4(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 4);
	// mtctr r10
	ctx.ctr.u64 = ctx.r10.u64;
	// bctrl 
	ctx.lr = 0x825FDC44;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
loc_825FDC44:
	// addi r29,r29,-1
	ctx.r29.s64 = ctx.r29.s64 + -1;
	// stw r27,16(r31)
	REX_STORE_U32(ctx.r31.u32 + 16, ctx.r27.u32);
	// stw r28,20(r31)
	REX_STORE_U32(ctx.r31.u32 + 20, ctx.r28.u32);
	// stw r27,12(r31)
	REX_STORE_U32(ctx.r31.u32 + 12, ctx.r27.u32);
	// cmplwi cr6,r29,0
	ctx.cr6.Compare<u32>(ctx.r29.u32, 0, ctx.xer);
	// stw r27,8(r31)
	REX_STORE_U32(ctx.r31.u32 + 8, ctx.r27.u32);
	// addi r31,r31,96
	ctx.r31.s64 = ctx.r31.s64 + 96;
	// bne cr6,0x825fdc10
	if (!ctx.cr6.eq) goto loc_825FDC10;
	// lis r11,-31929
	ctx.r11.s64 = -2092498944;
	// li r31,24
	ctx.r31.s64 = 24;
	// addi r29,r11,240
	ctx.r29.s64 = ctx.r11.s64 + 240;
loc_825FDC70:
	// mr r3,r29
	ctx.r3.u64 = ctx.r29.u64;
	// bl 0x82565198
	ctx.lr = 0x825FDC78;
	sub_82565198(ctx, base);
	// addi r31,r31,-1
	ctx.r31.s64 = ctx.r31.s64 + -1;
	// addi r29,r29,128
	ctx.r29.s64 = ctx.r29.s64 + 128;
	// cmplwi cr6,r31,0
	ctx.cr6.Compare<u32>(ctx.r31.u32, 0, ctx.xer);
	// bne cr6,0x825fdc70
	if (!ctx.cr6.eq) goto loc_825FDC70;
	// mr r11,r27
	ctx.r11.u64 = ctx.r27.u64;
	// li r10,255
	ctx.r10.s64 = 255;
	// stw r11,0(r30)
	REX_STORE_U32(ctx.r30.u32 + 0, ctx.r11.u32);
	// stw r11,4(r30)
	REX_STORE_U32(ctx.r30.u32 + 4, ctx.r11.u32);
	// lis r11,-32067
	ctx.r11.s64 = -2101542912;
	// lis r30,-32003
	ctx.r30.s64 = -2097348608;
	// addi r11,r11,20376
	ctx.r11.s64 = ctx.r11.s64 + 20376;
	// stw r10,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r10.u32);
	// stw r10,4(r11)
	REX_STORE_U32(ctx.r11.u32 + 4, ctx.r10.u32);
	// lis r11,-31989
	ctx.r11.s64 = -2096431104;
	// lwz r11,-12060(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + -12060);
	// cmpwi cr6,r11,1
	ctx.cr6.Compare<i32>(ctx.r11.s32, 1, ctx.xer);
	// lis r11,-31997
	ctx.r11.s64 = -2096955392;
	// addi r31,r11,27184
	ctx.r31.s64 = ctx.r11.s64 + 27184;
	// lis r11,-32232
	ctx.r11.s64 = -2112356352;
	// lfs f31,-11580(r11)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -11580);
	ctx.f31.f64 = f64(temp.f32);
	// bne cr6,0x825fdd0c
	if (!ctx.cr6.eq) goto loc_825FDD0C;
	// lis r11,-31997
	ctx.r11.s64 = -2096955392;
	// lbz r9,6395(r11)
	ctx.r9.u64 = REX_LOAD_U8(ctx.r11.u32 + 6395);
	// cmplwi cr6,r9,1
	ctx.cr6.Compare<u32>(ctx.r9.u32, 1, ctx.xer);
	// beq cr6,0x825fdd0c
	if (ctx.cr6.eq) goto loc_825FDD0C;
	// lbz r8,0(r31)
	ctx.r8.u64 = REX_LOAD_U8(ctx.r31.u32 + 0);
	// cmplwi cr6,r8,1
	ctx.cr6.Compare<u32>(ctx.r8.u32, 1, ctx.xer);
	// beq cr6,0x825fdd0c
	if (ctx.cr6.eq) goto loc_825FDD0C;
	// lbz r11,-13998(r30)
	ctx.r11.u64 = REX_LOAD_U8(ctx.r30.u32 + -13998);
	// cmplwi cr6,r11,4
	ctx.cr6.Compare<u32>(ctx.r11.u32, 4, ctx.xer);
	// beq cr6,0x825fdd98
	if (ctx.cr6.eq) goto loc_825FDD98;
	// cmplwi cr6,r11,6
	ctx.cr6.Compare<u32>(ctx.r11.u32, 6, ctx.xer);
	// bne cr6,0x825fdd0c
	if (!ctx.cr6.eq) goto loc_825FDD0C;
	// lis r11,-32003
	ctx.r11.s64 = -2097348608;
	// lbz r7,-14106(r11)
	ctx.r7.u64 = REX_LOAD_U8(ctx.r11.u32 + -14106);
	// cmplwi cr6,r7,4
	ctx.cr6.Compare<u32>(ctx.r7.u32, 4, ctx.xer);
	// beq cr6,0x825fdd98
	if (ctx.cr6.eq) goto loc_825FDD98;
loc_825FDD0C:
	// bl 0x823ec050
	ctx.lr = 0x825FDD10;
	sub_823EC050(ctx, base);
	// cmpwi cr6,r3,0
	ctx.cr6.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// bne cr6,0x825fdd98
	if (!ctx.cr6.eq) goto loc_825FDD98;
	// lis r11,-32003
	ctx.r11.s64 = -2097348608;
	// lbz r6,-14061(r11)
	ctx.r6.u64 = REX_LOAD_U8(ctx.r11.u32 + -14061);
	// cmplwi cr6,r6,0
	ctx.cr6.Compare<u32>(ctx.r6.u32, 0, ctx.xer);
	// bne cr6,0x825fdd98
	if (!ctx.cr6.eq) goto loc_825FDD98;
	// lbz r5,-13998(r30)
	ctx.r5.u64 = REX_LOAD_U8(ctx.r30.u32 + -13998);
	// cmplwi cr6,r5,5
	ctx.cr6.Compare<u32>(ctx.r5.u32, 5, ctx.xer);
	// beq cr6,0x825fdd98
	if (ctx.cr6.eq) goto loc_825FDD98;
	// stfs f31,480(r26)
	ctx.fpscr.DisableFlushMode();
	temp.f32 = f32(ctx.f31.f64);
	REX_STORE_U32(ctx.r26.u32 + 480, temp.u32);
	// bl 0x825f9400
	ctx.lr = 0x825FDD3C;
	sub_825F9400(ctx, base);
	// cmpwi cr6,r3,0
	ctx.cr6.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// beq cr6,0x825fdd98
	if (ctx.cr6.eq) goto loc_825FDD98;
	// lis r11,-32225
	ctx.r11.s64 = -2111897600;
	// lfs f0,-32596(r11)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -32596);
	ctx.f0.f64 = f64(temp.f32);
	// stfs f0,480(r26)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r26.u32 + 480, temp.u32);
	// lhz r11,6(r31)
	ctx.r11.u64 = REX_LOAD_U16(ctx.r31.u32 + 6);
	// lbz r10,0(r31)
	ctx.r10.u64 = REX_LOAD_U8(ctx.r31.u32 + 0);
	// cmpwi cr6,r11,49
	ctx.cr6.Compare<i32>(ctx.r11.s32, 49, ctx.xer);
	// bne cr6,0x825fdd6c
	if (!ctx.cr6.eq) goto loc_825FDD6C;
	// clrlwi r4,r10,24
	ctx.r4.u64 = ctx.r10.u32 & 0xFF;
	// cmplwi cr6,r4,1
	ctx.cr6.Compare<u32>(ctx.r4.u32, 1, ctx.xer);
	// beq cr6,0x825fdd94
	if (ctx.cr6.eq) goto loc_825FDD94;
loc_825FDD6C:
	// cmpwi cr6,r11,46
	ctx.cr6.Compare<i32>(ctx.r11.s32, 46, ctx.xer);
	// bne cr6,0x825fdd80
	if (!ctx.cr6.eq) goto loc_825FDD80;
	// clrlwi r3,r10,24
	ctx.r3.u64 = ctx.r10.u32 & 0xFF;
	// cmplwi cr6,r3,1
	ctx.cr6.Compare<u32>(ctx.r3.u32, 1, ctx.xer);
	// beq cr6,0x825fdd94
	if (ctx.cr6.eq) goto loc_825FDD94;
loc_825FDD80:
	// cmpwi cr6,r11,64
	ctx.cr6.Compare<i32>(ctx.r11.s32, 64, ctx.xer);
	// bne cr6,0x825fdd98
	if (!ctx.cr6.eq) goto loc_825FDD98;
	// clrlwi r11,r10,24
	ctx.r11.u64 = ctx.r10.u32 & 0xFF;
	// cmplwi cr6,r11,1
	ctx.cr6.Compare<u32>(ctx.r11.u32, 1, ctx.xer);
	// bne cr6,0x825fdd98
	if (!ctx.cr6.eq) goto loc_825FDD98;
loc_825FDD94:
	// stfs f31,480(r26)
	temp.f32 = f32(ctx.f31.f64);
	REX_STORE_U32(ctx.r26.u32 + 480, temp.u32);
loc_825FDD98:
	// lis r11,-31974
	ctx.r11.s64 = -2095448064;
	// stfs f31,456(r26)
	ctx.fpscr.DisableFlushMode();
	temp.f32 = f32(ctx.f31.f64);
	REX_STORE_U32(ctx.r26.u32 + 456, temp.u32);
	// mr r10,r27
	ctx.r10.u64 = ctx.r27.u64;
	// lbz r9,0(r31)
	ctx.r9.u64 = REX_LOAD_U8(ctx.r31.u32 + 0);
	// cmplwi cr6,r9,1
	ctx.cr6.Compare<u32>(ctx.r9.u32, 1, ctx.xer);
	// stfs f31,27524(r11)
	temp.f32 = f32(ctx.f31.f64);
	REX_STORE_U32(ctx.r11.u32 + 27524, temp.u32);
	// lis r11,-31977
	ctx.r11.s64 = -2095644672;
	// addi r11,r11,1064
	ctx.r11.s64 = ctx.r11.s64 + 1064;
	// stw r10,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r10.u32);
	// stw r10,4(r11)
	REX_STORE_U32(ctx.r11.u32 + 4, ctx.r10.u32);
	// beq cr6,0x825fde9c
	if (ctx.cr6.eq) goto loc_825FDE9C;
	// lis r11,-31997
	ctx.r11.s64 = -2096955392;
	// lis r10,-32003
	ctx.r10.s64 = -2097348608;
	// lbz r9,23744(r11)
	ctx.r9.u64 = spoof.mode;  // story-stage
	// lis r11,-31989
	ctx.r11.s64 = -2096431104;
	// lbz r10,-13245(r10)
	ctx.r10.u64 = spoof.bout;  // story-stage
	// addi r11,r11,-12340
	ctx.r11.s64 = ctx.r11.s64 + -12340;
	// cmplwi cr6,r9,3
	ctx.cr6.Compare<u32>(ctx.r9.u32, 3, ctx.xer);
	// lbz r11,1(r11)
	ctx.r11.u64 = spoof.ch;  // story-stage
	// bne cr6,0x825fde9c
	if (!ctx.cr6.eq) goto loc_825FDE9C;
	// clrlwi r8,r10,24
	ctx.r8.u64 = ctx.r10.u32 & 0xFF;
	// cmplwi cr6,r8,6
	ctx.cr6.Compare<u32>(ctx.r8.u32, 6, ctx.xer);
	// bne cr6,0x825fde48
	if (!ctx.cr6.eq) goto loc_825FDE48;
	// clrlwi r7,r11,24
	ctx.r7.u64 = ctx.r11.u32 & 0xFF;
	// cmplwi cr6,r7,7
	ctx.cr6.Compare<u32>(ctx.r7.u32, 7, ctx.xer);
	// bne cr6,0x825fde48
	if (!ctx.cr6.eq) goto loc_825FDE48;
	// lis r11,-31929
	ctx.r11.s64 = -2092498944;
	// li r30,3
	ctx.r30.s64 = 3;
	// addi r31,r11,10720
	ctx.r31.s64 = ctx.r11.s64 + 10720;
loc_825FDE0C:
	// mr r4,r31
	ctx.r4.u64 = ctx.r31.u64;
	// li r3,482
	ctx.r3.s64 = 482;
	// bl 0x8257e060
	ctx.lr = 0x825FDE18;
	sub_8257E060(ctx, base);
	// mr r4,r31
	ctx.r4.u64 = ctx.r31.u64;
	// li r3,483
	ctx.r3.s64 = 483;
	// bl 0x8257e060
	ctx.lr = 0x825FDE24;
	sub_8257E060(ctx, base);
	// addi r30,r30,-1
	ctx.r30.s64 = ctx.r30.s64 + -1;
	// addi r31,r31,48
	ctx.r31.s64 = ctx.r31.s64 + 48;
	// cmplwi cr6,r30,0
	ctx.cr6.Compare<u32>(ctx.r30.u32, 0, ctx.xer);
	// bne cr6,0x825fde0c
	if (!ctx.cr6.eq) goto loc_825FDE0C;
	// mr r3,r26
	ctx.r3.u64 = ctx.r26.u64;
	// bl 0x82606f18
	ctx.lr = 0x825FDE3C;
	sub_82606F18(ctx, base);
	// addi r1,r1,144
	ctx.r1.s64 = ctx.r1.s64 + 144;
	// lfd f31,-64(r1)
	ctx.f31.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -64);
	// b 0x82a02e40
	__restgprlr_26(ctx, base);
	return;
loc_825FDE48:
	// cmplwi cr6,r9,3
	ctx.cr6.Compare<u32>(ctx.r9.u32, 3, ctx.xer);
	// bne cr6,0x825fde9c
	if (!ctx.cr6.eq) goto loc_825FDE9C;
	// clrlwi r6,r10,24
	ctx.r6.u64 = ctx.r10.u32 & 0xFF;
	// cmplwi cr6,r6,6
	ctx.cr6.Compare<u32>(ctx.r6.u32, 6, ctx.xer);
	// bne cr6,0x825fde9c
	if (!ctx.cr6.eq) goto loc_825FDE9C;
	// clrlwi r5,r11,24
	ctx.r5.u64 = ctx.r11.u32 & 0xFF;
	// cmplwi cr6,r5,0
	ctx.cr6.Compare<u32>(ctx.r5.u32, 0, ctx.xer);
	// bne cr6,0x825fde9c
	if (!ctx.cr6.eq) goto loc_825FDE9C;
	// lis r11,-31929
	ctx.r11.s64 = -2092498944;
	// li r30,18
	ctx.r30.s64 = 18;
	// addi r31,r11,11104
	ctx.r31.s64 = ctx.r11.s64 + 11104;
loc_825FDE74:
	// mr r4,r31
	ctx.r4.u64 = ctx.r31.u64;
	// li r3,482
	ctx.r3.s64 = 482;
	// bl 0x8257e060
	ctx.lr = 0x825FDE80;
	sub_8257E060(ctx, base);
	// mr r4,r31
	ctx.r4.u64 = ctx.r31.u64;
	// li r3,483
	ctx.r3.s64 = 483;
	// bl 0x8257e060
	ctx.lr = 0x825FDE8C;
	sub_8257E060(ctx, base);
	// addi r30,r30,-1
	ctx.r30.s64 = ctx.r30.s64 + -1;
	// addi r31,r31,48
	ctx.r31.s64 = ctx.r31.s64 + 48;
	// cmplwi cr6,r30,0
	ctx.cr6.Compare<u32>(ctx.r30.u32, 0, ctx.xer);
	// bne cr6,0x825fde74
	if (!ctx.cr6.eq) goto loc_825FDE74;
loc_825FDE9C:
	// mr r3,r26
	ctx.r3.u64 = ctx.r26.u64;
	// bl 0x82606f18
	ctx.lr = 0x825FDEA4;
	sub_82606F18(ctx, base);
	// addi r1,r1,144
	ctx.r1.s64 = ctx.r1.s64 + 144;
	// lfd f31,-64(r1)
	ctx.f31.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -64);
	// b 0x82a02e40
	__restgprlr_26(ctx, base);
	return;
}

void CopyOf_sub_825FF0A8(PPCContext& __restrict ctx, uint8_t* base, const doa4::stage_tiers::StorySpoofParams& spoof) {
	REX_FUNC_PROLOGUE();
	PPCRegister temp{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02de8
	ctx.lr = 0x825FF0B0;
	__savegprlr_24(ctx, base);
	// stfd f31,-80(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + -80, ctx.f31.u64);
	// stwu r1,-192(r1)
	ea = -192 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lis r11,-31929
	ctx.r11.s64 = -2092498944;
	// mr r24,r3
	ctx.r24.u64 = ctx.r3.u64;
	// addi r11,r11,240
	ctx.r11.s64 = ctx.r11.s64 + 240;
	// li r31,24
	ctx.r31.s64 = 24;
	// addi r30,r11,16
	ctx.r30.s64 = ctx.r11.s64 + 16;
loc_825FF0CC:
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// bl 0x82561ff8
	ctx.lr = 0x825FF0D4;
	sub_82561FF8(ctx, base);
	// addi r31,r31,-1
	ctx.r31.s64 = ctx.r31.s64 + -1;
	// addi r30,r30,128
	ctx.r30.s64 = ctx.r30.s64 + 128;
	// cmplwi cr6,r31,0
	ctx.cr6.Compare<u32>(ctx.r31.u32, 0, ctx.xer);
	// bne cr6,0x825ff0cc
	if (!ctx.cr6.eq) goto loc_825FF0CC;
	// lis r9,-31997
	ctx.r9.s64 = -2096955392;
	// lis r11,-31952
	ctx.r11.s64 = -2094006272;
	// addi r29,r9,15152
	ctx.r29.s64 = ctx.r9.s64 + 15152;
	// lis r9,-31977
	ctx.r9.s64 = -2095644672;
	// lis r10,-31930
	ctx.r10.s64 = -2092564480;
	// addi r9,r9,1328
	ctx.r9.s64 = ctx.r9.s64 + 1328;
	// addi r11,r11,15680
	ctx.r11.s64 = ctx.r11.s64 + 15680;
	// lvx128 v0,r0,r29
	ea = (ctx.r29.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r10,r10,32400
	ctx.r10.s64 = ctx.r10.s64 + 32400;
	// stvx v0,r0,r9
	ea = (ctx.r9.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// li r9,8
	ctx.r9.s64 = 8;
	// mtctr r9
	ctx.ctr.u64 = ctx.r9.u64;
loc_825FF114:
	// ld r9,0(r11)
	ctx.r9.u64 = REX_LOAD_U64(ctx.r11.u32 + 0);
	// addi r11,r11,8
	ctx.r11.s64 = ctx.r11.s64 + 8;
	// std r9,0(r10)
	REX_STORE_U64(ctx.r10.u32 + 0, ctx.r9.u64);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// bdnz 0x825ff114
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_825FF114;
	// bl 0x825f9518
	ctx.lr = 0x825FF12C;
	sub_825F9518(ctx, base);
	// cmpwi cr6,r3,0
	ctx.cr6.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// beq cr6,0x825ff164
	if (ctx.cr6.eq) goto loc_825FF164;
	// lis r11,-32066
	ctx.r11.s64 = -2101477376;
	// li r31,3
	ctx.r31.s64 = 3;
	// addi r30,r11,-31008
	ctx.r30.s64 = ctx.r11.s64 + -31008;
loc_825FF140:
	// lwz r3,0(r30)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r30.u32 + 0);
	// lwz r8,0(r3)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r3.u32 + 0);
	// lwz r7,32(r8)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r8.u32 + 32);
	// mtctr r7
	ctx.ctr.u64 = ctx.r7.u64;
	// bctrl 
	ctx.lr = 0x825FF154;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// addi r31,r31,-1
	ctx.r31.s64 = ctx.r31.s64 + -1;
	// addi r30,r30,4
	ctx.r30.s64 = ctx.r30.s64 + 4;
	// cmplwi cr6,r31,0
	ctx.cr6.Compare<u32>(ctx.r31.u32, 0, ctx.xer);
	// bne cr6,0x825ff140
	if (!ctx.cr6.eq) goto loc_825FF140;
loc_825FF164:
	// lis r11,-32067
	ctx.r11.s64 = -2101542912;
	// li r10,255
	ctx.r10.s64 = 255;
	// addi r11,r11,20376
	ctx.r11.s64 = ctx.r11.s64 + 20376;
	// stw r10,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r10.u32);
	// stw r10,4(r11)
	REX_STORE_U32(ctx.r11.u32 + 4, ctx.r10.u32);
	// lis r11,-31930
	ctx.r11.s64 = -2092564480;
	// addi r10,r11,17296
	ctx.r10.s64 = ctx.r11.s64 + 17296;
	// lwz r11,36(r24)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r24.u32 + 36);
	// rlwinm r9,r11,1,0,30
	ctx.r9.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 1) & 0xFFFFFFFE;
	// add r6,r11,r9
	ctx.r6.u64 = ctx.r11.u64 + ctx.r9.u64;
	// rlwinm r11,r6,3,0,28
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r6.u32 | (ctx.r6.u64 << 32), 3) & 0xFFFFFFF8;
	// add r3,r11,r10
	ctx.r3.u64 = ctx.r11.u64 + ctx.r10.u64;
	// bl 0x82581570
	ctx.lr = 0x825FF198;
	sub_82581570(ctx, base);
	// lis r27,-31984
	ctx.r27.s64 = -2096103424;
	// lis r31,-31974
	ctx.r31.s64 = -2095448064;
	// lbz r5,7995(r27)
	ctx.r5.u64 = REX_LOAD_U8(ctx.r27.u32 + 7995);
	// cmplwi cr6,r5,0
	ctx.cr6.Compare<u32>(ctx.r5.u32, 0, ctx.xer);
	// bne cr6,0x825ff1cc
	if (!ctx.cr6.eq) goto loc_825FF1CC;
	// lwz r11,27512(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 27512);
	// xori r9,r11,1
	ctx.r9.u64 = ctx.r11.u64 ^ 1;
	// lis r11,-31974
	ctx.r11.s64 = -2095448064;
	// stw r9,27512(r31)
	REX_STORE_U32(ctx.r31.u32 + 27512, ctx.r9.u32);
	// lwz r10,27516(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 27516);
	// xori r10,r10,1
	ctx.r10.u64 = ctx.r10.u64 ^ 1;
	// stw r10,27516(r11)
	REX_STORE_U32(ctx.r11.u32 + 27516, ctx.r10.u32);
	// b 0x825ff1d0
	goto loc_825FF1D0;
loc_825FF1CC:
	// lwz r9,27512(r31)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r31.u32 + 27512);
loc_825FF1D0:
	// lis r10,-32025
	ctx.r10.s64 = -2098790400;
	// lis r11,-31929
	ctx.r11.s64 = -2092498944;
	// addi r3,r10,26592
	ctx.r3.s64 = ctx.r10.s64 + 26592;
	// addi r11,r11,5904
	ctx.r11.s64 = ctx.r11.s64 + 5904;
	// lwz r10,0(r3)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r3.u32 + 0);
	// lwz r8,8(r10)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r10.u32 + 8);
	// rlwinm r10,r9,6,0,25
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r9.u32 | (ctx.r9.u64 << 32), 6) & 0xFFFFFFC0;
	// add r4,r10,r11
	ctx.r4.u64 = ctx.r10.u64 + ctx.r11.u64;
	// mtctr r8
	ctx.ctr.u64 = ctx.r8.u64;
	// bctrl 
	ctx.lr = 0x825FF1F8;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// lis r11,-31929
	ctx.r11.s64 = -2092498944;
	// addi r30,r11,-27008
	ctx.r30.s64 = ctx.r11.s64 + -27008;
	// lwz r11,27512(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 27512);
	// rlwinm r10,r11,6,0,25
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 6) & 0xFFFFFFC0;
	// lis r11,-32025
	ctx.r11.s64 = -2098790400;
	// add r4,r10,r30
	ctx.r4.u64 = ctx.r10.u64 + ctx.r30.u64;
	// addi r3,r11,26512
	ctx.r3.s64 = ctx.r11.s64 + 26512;
	// lwz r11,0(r3)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32 + 0);
	// lwz r7,8(r11)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r11.u32 + 8);
	// mtctr r7
	ctx.ctr.u64 = ctx.r7.u64;
	// bctrl 
	ctx.lr = 0x825FF224;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// lis r11,-31997
	ctx.r11.s64 = -2096955392;
	// lvx128 v0,r0,r29
	ea = (ctx.r29.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lis r8,-31997
	ctx.r8.s64 = -2096955392;
	// addi r10,r11,26256
	ctx.r10.s64 = ctx.r11.s64 + 26256;
	// lwz r11,27512(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 27512);
	// lis r9,-31977
	ctx.r9.s64 = -2095644672;
	// addi r26,r8,27184
	ctx.r26.s64 = ctx.r8.s64 + 27184;
	// rlwinm r7,r11,4,0,27
	ctx.r7.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 4) & 0xFFFFFFF0;
	// addi r9,r9,2208
	ctx.r9.s64 = ctx.r9.s64 + 2208;
	// lvx128 v13,r0,r10
	ea = (ctx.r10.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vsubfp v12,v13,v0
	ctx.fpscr.SetFlushMode(ctx.vscr.nj);
	simde_mm_store_ps(ctx.v12.f32, simde_mm_sub_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_load_ps(ctx.v0.f32)));
	// lhz r6,6(r26)
	ctx.r6.u64 = REX_LOAD_U16(ctx.r26.u32 + 6);
	// cmplwi cr6,r6,46
	ctx.cr6.Compare<u32>(ctx.r6.u32, 46, ctx.xer);
	// stvx128 v12,r7,r9
	ea = (ctx.r7.u32 + ctx.r9.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v12.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// bne cr6,0x825ff280
	if (!ctx.cr6.eq) goto loc_825FF280;
	// lbz r5,0(r26)
	ctx.r5.u64 = REX_LOAD_U8(ctx.r26.u32 + 0);
	// cmplwi cr6,r5,1
	ctx.cr6.Compare<u32>(ctx.r5.u32, 1, ctx.xer);
	// bne cr6,0x825ff280
	if (!ctx.cr6.eq) goto loc_825FF280;
	// lwz r4,452(r24)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r24.u32 + 452);
	// xori r3,r4,1
	ctx.r3.u64 = ctx.r4.u64 ^ 1;
	// stw r3,452(r24)
	REX_STORE_U32(ctx.r24.u32 + 452, ctx.r3.u32);
	// lvx128 v0,r0,r29
	ea = (ctx.r29.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lvx128 v13,r0,r10
	ea = (ctx.r10.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
loc_825FF280:
	// lis r10,-31915
	ctx.r10.s64 = -2091581440;
	// rlwinm r11,r11,6,0,25
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 6) & 0xFFFFFFC0;
	// addi r10,r10,6800
	ctx.r10.s64 = ctx.r10.s64 + 6800;
	// add r8,r11,r30
	ctx.r8.u64 = ctx.r11.u64 + ctx.r30.u64;
	// add r10,r11,r10
	ctx.r10.u64 = ctx.r11.u64 + ctx.r10.u64;
	// li r9,8
	ctx.r9.s64 = 8;
	// mr r11,r8
	ctx.r11.u64 = ctx.r8.u64;
	// mtctr r9
	ctx.ctr.u64 = ctx.r9.u64;
loc_825FF2A0:
	// ld r6,0(r11)
	ctx.r6.u64 = REX_LOAD_U64(ctx.r11.u32 + 0);
	// addi r11,r11,8
	ctx.r11.s64 = ctx.r11.s64 + 8;
	// std r6,0(r10)
	REX_STORE_U64(ctx.r10.u32 + 0, ctx.r6.u64);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// bdnz 0x825ff2a0
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_825FF2A0;
	// lis r11,-31974
	ctx.r11.s64 = -2095448064;
	// lis r10,-31974
	ctx.r10.s64 = -2095448064;
	// addi r11,r11,-10272
	ctx.r11.s64 = ctx.r11.s64 + -10272;
	// addi r10,r10,-10352
	ctx.r10.s64 = ctx.r10.s64 + -10352;
	// li r31,0
	ctx.r31.s64 = 0;
	// lis r28,-31977
	ctx.r28.s64 = -2095644672;
	// stvx128 v13,r7,r11
	ea = (ctx.r7.u32 + ctx.r11.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v13.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// stvx128 v0,r7,r10
	ea = (ctx.r7.u32 + ctx.r10.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
loc_825FF2D4:
	// lwz r11,1004(r28)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r28.u32 + 1004);
	// add r3,r31,r11
	ctx.r3.u64 = ctx.r31.u64 + ctx.r11.u64;
	// lwz r5,0(r3)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r3.u32 + 0);
	// lwz r4,24(r5)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r5.u32 + 24);
	// mtctr r4
	ctx.ctr.u64 = ctx.r4.u64;
	// bctrl 
	ctx.lr = 0x825FF2EC;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// addi r31,r31,104
	ctx.r31.s64 = ctx.r31.s64 + 104;
	// cmplwi cr6,r31,312
	ctx.cr6.Compare<u32>(ctx.r31.u32, 312, ctx.xer);
	// blt cr6,0x825ff2d4
	if (ctx.cr6.lt) goto loc_825FF2D4;
	// li r3,0
	ctx.r3.s64 = 0;
	// bl 0x825eea30
	ctx.lr = 0x825FF300;
	sub_825EEA30(ctx, base);
	// lis r11,-32010
	ctx.r11.s64 = -2097807360;
	// cmpwi cr6,r3,0
	ctx.cr6.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// lis r25,-32225
	ctx.r25.s64 = -2111897600;
	// addi r31,r11,7872
	ctx.r31.s64 = ctx.r11.s64 + 7872;
	// beq cr6,0x825ff34c
	if (ctx.cr6.eq) goto loc_825FF34C;
	// lwz r3,1004(r28)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r28.u32 + 1004);
	// mr r4,r31
	ctx.r4.u64 = ctx.r31.u64;
	// lwz r11,0(r3)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32 + 0);
	// lwz r10,12(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 12);
	// mtctr r10
	ctx.ctr.u64 = ctx.r10.u64;
	// bctrl 
	ctx.lr = 0x825FF32C;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// lwz r3,1004(r28)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r28.u32 + 1004);
	// li r4,0
	ctx.r4.s64 = 0;
	// lwz r9,0(r3)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r3.u32 + 0);
	// lwz r8,44(r9)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r9.u32 + 44);
	// mtctr r8
	ctx.ctr.u64 = ctx.r8.u64;
	// bctrl 
	ctx.lr = 0x825FF344;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// lfs f0,-32596(r25)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r25.u32 + -32596);
	ctx.f0.f64 = f64(temp.f32);
	// stfs f0,480(r24)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r24.u32 + 480, temp.u32);
loc_825FF34C:
	// li r3,1
	ctx.r3.s64 = 1;
	// bl 0x825eea30
	ctx.lr = 0x825FF354;
	sub_825EEA30(ctx, base);
	// cmpwi cr6,r3,0
	ctx.cr6.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// beq cr6,0x825ff39c
	if (ctx.cr6.eq) goto loc_825FF39C;
	// lwz r11,1004(r28)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r28.u32 + 1004);
	// addi r4,r31,144
	ctx.r4.s64 = ctx.r31.s64 + 144;
	// addi r3,r11,104
	ctx.r3.s64 = ctx.r11.s64 + 104;
	// lwz r7,0(r3)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r3.u32 + 0);
	// lwz r6,12(r7)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r7.u32 + 12);
	// mtctr r6
	ctx.ctr.u64 = ctx.r6.u64;
	// bctrl 
	ctx.lr = 0x825FF378;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// lwz r11,1004(r28)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r28.u32 + 1004);
	// li r4,0
	ctx.r4.s64 = 0;
	// addi r3,r11,104
	ctx.r3.s64 = ctx.r11.s64 + 104;
	// lwz r5,0(r3)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r3.u32 + 0);
	// lwz r11,44(r5)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r5.u32 + 44);
	// mtctr r11
	ctx.ctr.u64 = ctx.r11.u64;
	// bctrl 
	ctx.lr = 0x825FF394;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// lfs f0,-32596(r25)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r25.u32 + -32596);
	ctx.f0.f64 = f64(temp.f32);
	// stfs f0,480(r24)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r24.u32 + 480, temp.u32);
loc_825FF39C:
	// li r3,2
	ctx.r3.s64 = 2;
	// bl 0x825eea30
	ctx.lr = 0x825FF3A4;
	sub_825EEA30(ctx, base);
	// cmpwi cr6,r3,0
	ctx.cr6.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// beq cr6,0x825ff3ec
	if (ctx.cr6.eq) goto loc_825FF3EC;
	// lwz r11,1004(r28)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r28.u32 + 1004);
	// addi r4,r31,288
	ctx.r4.s64 = ctx.r31.s64 + 288;
	// addi r3,r11,208
	ctx.r3.s64 = ctx.r11.s64 + 208;
	// lwz r10,0(r3)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r3.u32 + 0);
	// lwz r9,12(r10)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r10.u32 + 12);
	// mtctr r9
	ctx.ctr.u64 = ctx.r9.u64;
	// bctrl 
	ctx.lr = 0x825FF3C8;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// lwz r11,1004(r28)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r28.u32 + 1004);
	// li r4,0
	ctx.r4.s64 = 0;
	// addi r3,r11,208
	ctx.r3.s64 = ctx.r11.s64 + 208;
	// lwz r8,0(r3)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r3.u32 + 0);
	// lwz r7,44(r8)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r8.u32 + 44);
	// mtctr r7
	ctx.ctr.u64 = ctx.r7.u64;
	// bctrl 
	ctx.lr = 0x825FF3E4;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// lfs f0,-32596(r25)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r25.u32 + -32596);
	ctx.f0.f64 = f64(temp.f32);
	// stfs f0,480(r24)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r24.u32 + 480, temp.u32);
loc_825FF3EC:
	// li r3,30
	ctx.r3.s64 = 30;
	// bl 0x825eea30
	ctx.lr = 0x825FF3F4;
	sub_825EEA30(ctx, base);
	// lis r11,-32010
	ctx.r11.s64 = -2097807360;
	// cmpwi cr6,r3,0
	ctx.cr6.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// addi r31,r11,4080
	ctx.r31.s64 = ctx.r11.s64 + 4080;
	// beq cr6,0x825ff43c
	if (ctx.cr6.eq) goto loc_825FF43C;
	// lwz r3,1004(r28)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r28.u32 + 1004);
	// mr r4,r31
	ctx.r4.u64 = ctx.r31.u64;
	// lwz r6,0(r3)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r3.u32 + 0);
	// lwz r5,12(r6)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r6.u32 + 12);
	// mtctr r5
	ctx.ctr.u64 = ctx.r5.u64;
	// bctrl 
	ctx.lr = 0x825FF41C;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// lwz r3,1004(r28)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r28.u32 + 1004);
	// li r4,0
	ctx.r4.s64 = 0;
	// lwz r11,0(r3)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32 + 0);
	// lwz r10,44(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 44);
	// mtctr r10
	ctx.ctr.u64 = ctx.r10.u64;
	// bctrl 
	ctx.lr = 0x825FF434;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// lfs f0,-32596(r25)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r25.u32 + -32596);
	ctx.f0.f64 = f64(temp.f32);
	// stfs f0,480(r24)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r24.u32 + 480, temp.u32);
loc_825FF43C:
	// li r3,31
	ctx.r3.s64 = 31;
	// bl 0x825eea30
	ctx.lr = 0x825FF444;
	sub_825EEA30(ctx, base);
	// cmpwi cr6,r3,0
	ctx.cr6.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// beq cr6,0x825ff48c
	if (ctx.cr6.eq) goto loc_825FF48C;
	// lwz r11,1004(r28)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r28.u32 + 1004);
	// addi r4,r31,144
	ctx.r4.s64 = ctx.r31.s64 + 144;
	// addi r3,r11,104
	ctx.r3.s64 = ctx.r11.s64 + 104;
	// lwz r9,0(r3)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r3.u32 + 0);
	// lwz r8,12(r9)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r9.u32 + 12);
	// mtctr r8
	ctx.ctr.u64 = ctx.r8.u64;
	// bctrl 
	ctx.lr = 0x825FF468;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// lwz r11,1004(r28)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r28.u32 + 1004);
	// li r4,0
	ctx.r4.s64 = 0;
	// addi r3,r11,104
	ctx.r3.s64 = ctx.r11.s64 + 104;
	// lwz r7,0(r3)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r3.u32 + 0);
	// lwz r6,44(r7)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r7.u32 + 44);
	// mtctr r6
	ctx.ctr.u64 = ctx.r6.u64;
	// bctrl 
	ctx.lr = 0x825FF484;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// lfs f0,-32596(r25)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r25.u32 + -32596);
	ctx.f0.f64 = f64(temp.f32);
	// stfs f0,480(r24)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r24.u32 + 480, temp.u32);
loc_825FF48C:
	// li r3,32
	ctx.r3.s64 = 32;
	// bl 0x825eea30
	ctx.lr = 0x825FF494;
	sub_825EEA30(ctx, base);
	// cmpwi cr6,r3,0
	ctx.cr6.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// beq cr6,0x825ff4dc
	if (ctx.cr6.eq) goto loc_825FF4DC;
	// lwz r11,1004(r28)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r28.u32 + 1004);
	// addi r4,r31,288
	ctx.r4.s64 = ctx.r31.s64 + 288;
	// addi r3,r11,208
	ctx.r3.s64 = ctx.r11.s64 + 208;
	// lwz r5,0(r3)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r3.u32 + 0);
	// lwz r11,12(r5)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r5.u32 + 12);
	// mtctr r11
	ctx.ctr.u64 = ctx.r11.u64;
	// bctrl 
	ctx.lr = 0x825FF4B8;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// lwz r11,1004(r28)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r28.u32 + 1004);
	// li r4,0
	ctx.r4.s64 = 0;
	// addi r3,r11,208
	ctx.r3.s64 = ctx.r11.s64 + 208;
	// lwz r10,0(r3)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r3.u32 + 0);
	// lwz r9,44(r10)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r10.u32 + 44);
	// mtctr r9
	ctx.ctr.u64 = ctx.r9.u64;
	// bctrl 
	ctx.lr = 0x825FF4D4;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// lfs f0,-32596(r25)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r25.u32 + -32596);
	ctx.f0.f64 = f64(temp.f32);
	// stfs f0,480(r24)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r24.u32 + 480, temp.u32);
loc_825FF4DC:
	// li r3,42
	ctx.r3.s64 = 42;
	// bl 0x825eea30
	ctx.lr = 0x825FF4E4;
	sub_825EEA30(ctx, base);
	// lis r11,-32010
	ctx.r11.s64 = -2097807360;
	// cmpwi cr6,r3,0
	ctx.cr6.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// addi r31,r11,7440
	ctx.r31.s64 = ctx.r11.s64 + 7440;
	// beq cr6,0x825ff52c
	if (ctx.cr6.eq) goto loc_825FF52C;
	// lwz r3,1004(r28)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r28.u32 + 1004);
	// mr r4,r31
	ctx.r4.u64 = ctx.r31.u64;
	// lwz r8,0(r3)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r3.u32 + 0);
	// lwz r7,12(r8)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r8.u32 + 12);
	// mtctr r7
	ctx.ctr.u64 = ctx.r7.u64;
	// bctrl 
	ctx.lr = 0x825FF50C;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// lwz r3,1004(r28)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r28.u32 + 1004);
	// li r4,1
	ctx.r4.s64 = 1;
	// lwz r6,0(r3)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r3.u32 + 0);
	// lwz r5,44(r6)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r6.u32 + 44);
	// mtctr r5
	ctx.ctr.u64 = ctx.r5.u64;
	// bctrl 
	ctx.lr = 0x825FF524;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// lfs f0,-32596(r25)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r25.u32 + -32596);
	ctx.f0.f64 = f64(temp.f32);
	// stfs f0,480(r24)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r24.u32 + 480, temp.u32);
loc_825FF52C:
	// li r3,43
	ctx.r3.s64 = 43;
	// bl 0x825eea30
	ctx.lr = 0x825FF534;
	sub_825EEA30(ctx, base);
	// cmpwi cr6,r3,0
	ctx.cr6.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// beq cr6,0x825ff57c
	if (ctx.cr6.eq) goto loc_825FF57C;
	// lwz r11,1004(r28)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r28.u32 + 1004);
	// addi r4,r31,144
	ctx.r4.s64 = ctx.r31.s64 + 144;
	// addi r3,r11,104
	ctx.r3.s64 = ctx.r11.s64 + 104;
	// lwz r11,0(r3)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32 + 0);
	// lwz r10,12(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 12);
	// mtctr r10
	ctx.ctr.u64 = ctx.r10.u64;
	// bctrl 
	ctx.lr = 0x825FF558;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// lwz r11,1004(r28)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r28.u32 + 1004);
	// li r4,0
	ctx.r4.s64 = 0;
	// addi r3,r11,104
	ctx.r3.s64 = ctx.r11.s64 + 104;
	// lwz r9,0(r3)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r3.u32 + 0);
	// lwz r8,44(r9)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r9.u32 + 44);
	// mtctr r8
	ctx.ctr.u64 = ctx.r8.u64;
	// bctrl 
	ctx.lr = 0x825FF574;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// lfs f0,-32596(r25)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r25.u32 + -32596);
	ctx.f0.f64 = f64(temp.f32);
	// stfs f0,480(r24)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r24.u32 + 480, temp.u32);
loc_825FF57C:
	// li r3,44
	ctx.r3.s64 = 44;
	// bl 0x825eea30
	ctx.lr = 0x825FF584;
	sub_825EEA30(ctx, base);
	// cmpwi cr6,r3,0
	ctx.cr6.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// beq cr6,0x825ff5cc
	if (ctx.cr6.eq) goto loc_825FF5CC;
	// lwz r11,1004(r28)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r28.u32 + 1004);
	// addi r4,r31,288
	ctx.r4.s64 = ctx.r31.s64 + 288;
	// addi r3,r11,208
	ctx.r3.s64 = ctx.r11.s64 + 208;
	// lwz r7,0(r3)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r3.u32 + 0);
	// lwz r6,12(r7)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r7.u32 + 12);
	// mtctr r6
	ctx.ctr.u64 = ctx.r6.u64;
	// bctrl 
	ctx.lr = 0x825FF5A8;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// lwz r11,1004(r28)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r28.u32 + 1004);
	// li r4,1
	ctx.r4.s64 = 1;
	// addi r3,r11,208
	ctx.r3.s64 = ctx.r11.s64 + 208;
	// lwz r5,0(r3)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r3.u32 + 0);
	// lwz r11,44(r5)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r5.u32 + 44);
	// mtctr r11
	ctx.ctr.u64 = ctx.r11.u64;
	// bctrl 
	ctx.lr = 0x825FF5C4;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// lfs f0,-32596(r25)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r25.u32 + -32596);
	ctx.f0.f64 = f64(temp.f32);
	// stfs f0,480(r24)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r24.u32 + 480, temp.u32);
loc_825FF5CC:
	// li r3,42
	ctx.r3.s64 = 42;
	// bl 0x825ef778
	ctx.lr = 0x825FF5D4;
	sub_825EF778(ctx, base);
	// cmpwi cr6,r3,0
	ctx.cr6.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// beq cr6,0x825ff5f0
	if (ctx.cr6.eq) goto loc_825FF5F0;
	// lwz r3,1004(r28)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r28.u32 + 1004);
	// lwz r10,0(r3)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r3.u32 + 0);
	// lwz r9,16(r10)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r10.u32 + 16);
	// mtctr r9
	ctx.ctr.u64 = ctx.r9.u64;
	// bctrl 
	ctx.lr = 0x825FF5F0;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
loc_825FF5F0:
	// li r3,43
	ctx.r3.s64 = 43;
	// bl 0x825ef778
	ctx.lr = 0x825FF5F8;
	sub_825EF778(ctx, base);
	// cmpwi cr6,r3,0
	ctx.cr6.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// beq cr6,0x825ff634
	if (ctx.cr6.eq) goto loc_825FF634;
	// lwz r11,1004(r28)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r28.u32 + 1004);
	// addi r3,r11,104
	ctx.r3.s64 = ctx.r11.s64 + 104;
	// lwz r8,0(r3)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r3.u32 + 0);
	// lwz r7,16(r8)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r8.u32 + 16);
	// mtctr r7
	ctx.ctr.u64 = ctx.r7.u64;
	// bctrl 
	ctx.lr = 0x825FF618;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// lwz r11,1004(r28)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r28.u32 + 1004);
	// li r4,0
	ctx.r4.s64 = 0;
	// addi r3,r11,104
	ctx.r3.s64 = ctx.r11.s64 + 104;
	// lwz r6,0(r3)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r3.u32 + 0);
	// lwz r5,44(r6)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r6.u32 + 44);
	// mtctr r5
	ctx.ctr.u64 = ctx.r5.u64;
	// bctrl 
	ctx.lr = 0x825FF634;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
loc_825FF634:
	// li r3,44
	ctx.r3.s64 = 44;
	// bl 0x825ef778
	ctx.lr = 0x825FF63C;
	sub_825EF778(ctx, base);
	// cmpwi cr6,r3,0
	ctx.cr6.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// beq cr6,0x825ff65c
	if (ctx.cr6.eq) goto loc_825FF65C;
	// lwz r11,1004(r28)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r28.u32 + 1004);
	// addi r3,r11,208
	ctx.r3.s64 = ctx.r11.s64 + 208;
	// lwz r4,0(r3)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r3.u32 + 0);
	// lwz r11,16(r4)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r4.u32 + 16);
	// mtctr r11
	ctx.ctr.u64 = ctx.r11.u64;
	// bctrl 
	ctx.lr = 0x825FF65C;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
loc_825FF65C:
	// lis r10,-32061
	ctx.r10.s64 = -2101149696;
	// lbz r27,7995(r27)
	ctx.r27.u64 = REX_LOAD_U8(ctx.r27.u32 + 7995);
	// lis r11,-31997
	ctx.r11.s64 = -2096955392;
	// cmplwi cr6,r27,0
	ctx.cr6.Compare<u32>(ctx.r27.u32, 0, ctx.xer);
	// lfs f31,-24724(r10)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -24724);
	ctx.f31.f64 = f64(temp.f32);
	// lbz r30,23744(r11)
	ctx.r30.u64 = spoof.mode;  // story-stage
	// bne cr6,0x825ff7e4
	if (!ctx.cr6.eq) goto loc_825FF7E4;
	// lis r11,-31967
	ctx.r11.s64 = -2094989312;
	// lis r10,-32003
	ctx.r10.s64 = -2097348608;
	// addi r31,r11,-12016
	ctx.r31.s64 = ctx.r11.s64 + -12016;
	// lis r11,-32028
	ctx.r11.s64 = -2098987008;
	// li r3,0
	ctx.r3.s64 = 0;
	// addi r7,r11,-30952
	ctx.r7.s64 = ctx.r11.s64 + -30952;
	// lis r11,-31997
	ctx.r11.s64 = -2096955392;
	// lbz r4,-13977(r10)
	ctx.r4.u64 = REX_LOAD_U8(ctx.r10.u32 + -13977);
	// addi r6,r31,3839
	ctx.r6.s64 = ctx.r31.s64 + 3839;
	// addi r5,r11,23748
	ctx.r5.s64 = ctx.r11.s64 + 23748;
loc_825FF6A0:
	// cmpwi cr6,r3,0
	ctx.cr6.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// blt cr6,0x825ff710
	if (ctx.cr6.lt) goto loc_825FF710;
	// cmpwi cr6,r3,5
	ctx.cr6.Compare<i32>(ctx.r3.s32, 5, ctx.xer);
	// bge cr6,0x825ff710
	if (!ctx.cr6.lt) goto loc_825FF710;
	// lbz r10,-3(r6)
	ctx.r10.u64 = REX_LOAD_U8(ctx.r6.u32 + -3);
	// cmplwi cr6,r10,0
	ctx.cr6.Compare<u32>(ctx.r10.u32, 0, ctx.xer);
	// beq cr6,0x825ff710
	if (ctx.cr6.eq) goto loc_825FF710;
	// lbz r9,0(r6)
	ctx.r9.u64 = REX_LOAD_U8(ctx.r6.u32 + 0);
	// cmplwi cr6,r9,3
	ctx.cr6.Compare<u32>(ctx.r9.u32, 3, ctx.xer);
	// bne cr6,0x825ff710
	if (!ctx.cr6.eq) goto loc_825FF710;
	// clrlwi r8,r4,24
	ctx.r8.u64 = ctx.r4.u32 & 0xFF;
	// addi r9,r7,4
	ctx.r9.s64 = ctx.r7.s64 + 4;
	// li r10,0
	ctx.r10.s64 = 0;
	// lbzx r11,r8,r5
	ctx.r11.u64 = REX_LOAD_U8(ctx.r8.u32 + ctx.r5.u32);
	// rotlwi r11,r11,3
	ctx.r11.u64 = __builtin_rotateleft32(ctx.r11.u32, 3);
	// lwzx r9,r11,r9
	ctx.r9.u64 = REX_LOAD_U32(ctx.r11.u32 + ctx.r9.u32);
	// cmpwi cr6,r9,0
	ctx.cr6.Compare<i32>(ctx.r9.s32, 0, ctx.xer);
	// ble cr6,0x825ff710
	if (!ctx.cr6.gt) goto loc_825FF710;
	// lwz r8,29(r6)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r6.u32 + 29);
	// lwzx r11,r11,r7
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + ctx.r7.u32);
loc_825FF6F0:
	// lhz r29,0(r11)
	ctx.r29.u64 = REX_LOAD_U16(ctx.r11.u32 + 0);
	// extsh r29,r29
	ctx.r29.s64 = ctx.r29.s16;
	// cmpw cr6,r8,r29
	ctx.cr6.Compare<i32>(ctx.r8.s32, ctx.r29.s32, ctx.xer);
	// beq cr6,0x825ff7e4
	if (ctx.cr6.eq) goto loc_825FF7E4;
	// addi r10,r10,1
	ctx.r10.s64 = ctx.r10.s64 + 1;
	// addi r11,r11,2
	ctx.r11.s64 = ctx.r11.s64 + 2;
	// cmpw cr6,r10,r9
	ctx.cr6.Compare<i32>(ctx.r10.s32, ctx.r9.s32, ctx.xer);
	// blt cr6,0x825ff6f0
	if (ctx.cr6.lt) goto loc_825FF6F0;
loc_825FF710:
	// addi r6,r6,4336
	ctx.r6.s64 = ctx.r6.s64 + 4336;
	// addi r8,r31,25519
	ctx.r8.s64 = ctx.r31.s64 + 25519;
	// addi r3,r3,1
	ctx.r3.s64 = ctx.r3.s64 + 1;
	// cmpw cr6,r6,r8
	ctx.cr6.Compare<i32>(ctx.r6.s32, ctx.r8.s32, ctx.xer);
	// blt cr6,0x825ff6a0
	if (ctx.cr6.lt) goto loc_825FF6A0;
	// clrlwi r7,r30,24
	ctx.r7.u64 = ctx.r30.u32 & 0xFF;
	// cmplwi cr6,r7,3
	ctx.cr6.Compare<u32>(ctx.r7.u32, 3, ctx.xer);
	// beq cr6,0x825ff73c
	if (ctx.cr6.eq) goto loc_825FF73C;
	// lbz r6,0(r26)
	ctx.r6.u64 = REX_LOAD_U8(ctx.r26.u32 + 0);
	// cmplwi cr6,r6,1
	ctx.cr6.Compare<u32>(ctx.r6.u32, 1, ctx.xer);
	// bne cr6,0x825ff7e4
	if (!ctx.cr6.eq) goto loc_825FF7E4;
loc_825FF73C:
	// lis r11,-31929
	ctx.r11.s64 = -2092498944;
	// addi r3,r11,-18208
	ctx.r3.s64 = ctx.r11.s64 + -18208;
	// bl 0x825f4410
	ctx.lr = 0x825FF748;
	sub_825F4410(ctx, base);
	// lis r11,-31930
	ctx.r11.s64 = -2092564480;
	// li r10,12
	ctx.r10.s64 = 12;
	// addi r11,r11,24688
	ctx.r11.s64 = ctx.r11.s64 + 24688;
	// addi r11,r11,88
	ctx.r11.s64 = ctx.r11.s64 + 88;
loc_825FF758:
	// addi r9,r11,-68
	ctx.r9.s64 = ctx.r11.s64 + -68;
	// lfs f0,0(r11)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 0);
	ctx.f0.f64 = f64(temp.f32);
	// addi r8,r11,68
	ctx.r8.s64 = ctx.r11.s64 + 68;
	// fadds f13,f0,f31
	ctx.f13.f64 = f64(f32(ctx.f0.f64 + ctx.f31.f64));
	// addi r7,r11,136
	ctx.r7.s64 = ctx.r11.s64 + 136;
	// stfs f13,0(r11)
	temp.f32 = f32(ctx.f13.f64);
	REX_STORE_U32(ctx.r11.u32 + 0, temp.u32);
	// addi r6,r11,204
	ctx.r6.s64 = ctx.r11.s64 + 204;
	// addi r5,r11,272
	ctx.r5.s64 = ctx.r11.s64 + 272;
	// addi r4,r11,340
	ctx.r4.s64 = ctx.r11.s64 + 340;
	// lfs f12,0(r9)
	temp.u32 = REX_LOAD_U32(ctx.r9.u32 + 0);
	ctx.f12.f64 = f64(temp.f32);
	// addi r3,r11,408
	ctx.r3.s64 = ctx.r11.s64 + 408;
	// lfs f11,0(r8)
	temp.u32 = REX_LOAD_U32(ctx.r8.u32 + 0);
	ctx.f11.f64 = f64(temp.f32);
	// lfs f9,0(r7)
	temp.u32 = REX_LOAD_U32(ctx.r7.u32 + 0);
	ctx.f9.f64 = f64(temp.f32);
	// addi r10,r10,-1
	ctx.r10.s64 = ctx.r10.s64 + -1;
	// lfs f7,0(r6)
	temp.u32 = REX_LOAD_U32(ctx.r6.u32 + 0);
	ctx.f7.f64 = f64(temp.f32);
	// fadds f10,f12,f31
	ctx.f10.f64 = f64(f32(ctx.f12.f64 + ctx.f31.f64));
	// lfs f5,0(r5)
	temp.u32 = REX_LOAD_U32(ctx.r5.u32 + 0);
	ctx.f5.f64 = f64(temp.f32);
	// fadds f8,f11,f31
	ctx.f8.f64 = f64(f32(ctx.f11.f64 + ctx.f31.f64));
	// lfs f3,0(r4)
	temp.u32 = REX_LOAD_U32(ctx.r4.u32 + 0);
	ctx.f3.f64 = f64(temp.f32);
	// fadds f6,f9,f31
	ctx.f6.f64 = f64(f32(ctx.f9.f64 + ctx.f31.f64));
	// lfs f1,0(r3)
	temp.u32 = REX_LOAD_U32(ctx.r3.u32 + 0);
	ctx.f1.f64 = f64(temp.f32);
	// fadds f4,f31,f7
	ctx.f4.f64 = f64(f32(ctx.f31.f64 + ctx.f7.f64));
	// fadds f2,f5,f31
	ctx.f2.f64 = f64(f32(ctx.f5.f64 + ctx.f31.f64));
	// stfs f10,0(r9)
	temp.f32 = f32(ctx.f10.f64);
	REX_STORE_U32(ctx.r9.u32 + 0, temp.u32);
	// fadds f0,f3,f31
	ctx.f0.f64 = f64(f32(ctx.f3.f64 + ctx.f31.f64));
	// stfs f8,0(r8)
	temp.f32 = f32(ctx.f8.f64);
	REX_STORE_U32(ctx.r8.u32 + 0, temp.u32);
	// fadds f13,f1,f31
	ctx.f13.f64 = f64(f32(ctx.f1.f64 + ctx.f31.f64));
	// stfs f6,0(r7)
	temp.f32 = f32(ctx.f6.f64);
	REX_STORE_U32(ctx.r7.u32 + 0, temp.u32);
	// stfs f4,0(r6)
	temp.f32 = f32(ctx.f4.f64);
	REX_STORE_U32(ctx.r6.u32 + 0, temp.u32);
	// addi r11,r11,544
	ctx.r11.s64 = ctx.r11.s64 + 544;
	// stfs f2,0(r5)
	temp.f32 = f32(ctx.f2.f64);
	REX_STORE_U32(ctx.r5.u32 + 0, temp.u32);
	// cmplwi cr6,r10,0
	ctx.cr6.Compare<u32>(ctx.r10.u32, 0, ctx.xer);
	// stfs f0,0(r4)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r4.u32 + 0, temp.u32);
	// stfs f13,0(r3)
	temp.f32 = f32(ctx.f13.f64);
	REX_STORE_U32(ctx.r3.u32 + 0, temp.u32);
	// bne cr6,0x825ff758
	if (!ctx.cr6.eq) goto loc_825FF758;
loc_825FF7E4:
	// li r31,-1
	ctx.r31.s64 = -1;
	// li r29,0
	ctx.r29.s64 = 0;
	// bl 0x825f9290
	ctx.lr = 0x825FF7F0;
	sub_825F9290(ctx, base);
	// cmpwi cr6,r3,0
	ctx.cr6.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// beq cr6,0x825ffb20
	if (ctx.cr6.eq) goto loc_825FFB20;
	// cmplwi cr6,r27,0
	ctx.cr6.Compare<u32>(ctx.r27.u32, 0, ctx.xer);
	// bne cr6,0x825ffb20
	if (!ctx.cr6.eq) goto loc_825FFB20;
	// lis r11,-31974
	ctx.r11.s64 = -2095448064;
	// lis r10,-32003
	ctx.r10.s64 = -2097348608;
	// clrlwi r9,r30,24
	ctx.r9.u64 = ctx.r30.u32 & 0xFF;
	// cmplwi cr6,r9,3
	ctx.cr6.Compare<u32>(ctx.r9.u32, 3, ctx.xer);
	// lfs f0,27524(r11)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 27524);
	ctx.f0.f64 = f64(temp.f32);
	// fadds f0,f0,f31
	ctx.f0.f64 = f64(f32(ctx.f0.f64 + ctx.f31.f64));
	// stfs f0,27524(r11)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r11.u32 + 27524, temp.u32);
	// lis r11,-31989
	ctx.r11.s64 = -2096431104;
	// lbz r10,-13245(r10)
	ctx.r10.u64 = spoof.bout;  // story-stage
	// addi r11,r11,-12340
	ctx.r11.s64 = ctx.r11.s64 + -12340;
	// lbz r11,1(r11)
	ctx.r11.u64 = spoof.ch;  // story-stage
	// bne cr6,0x825ff970
	if (!ctx.cr6.eq) goto loc_825FF970;
	// clrlwi r5,r10,24
	ctx.r5.u64 = ctx.r10.u32 & 0xFF;
	// cmplwi cr6,r5,6
	ctx.cr6.Compare<u32>(ctx.r5.u32, 6, ctx.xer);
	// bne cr6,0x825ff950
	if (!ctx.cr6.eq) goto loc_825FF950;
	// clrlwi r4,r11,24
	ctx.r4.u64 = ctx.r11.u32 & 0xFF;
	// cmplwi cr6,r4,7
	ctx.cr6.Compare<u32>(ctx.r4.u32, 7, ctx.xer);
	// bne cr6,0x825ff950
	if (!ctx.cr6.eq) goto loc_825FF950;
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// lfs f13,-6560(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -6560);
	ctx.f13.f64 = f64(temp.f32);
	// fcmpu cr6,f0,f13
	ctx.cr6.Compare(ctx.f0.f64, ctx.f13.f64);
	// bne cr6,0x825ff85c
	if (!ctx.cr6.eq) goto loc_825FF85C;
	// li r31,0
	ctx.r31.s64 = 0;
loc_825FF85C:
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// lfs f13,-9676(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -9676);
	ctx.f13.f64 = f64(temp.f32);
	// fcmpu cr6,f0,f13
	ctx.cr6.Compare(ctx.f0.f64, ctx.f13.f64);
	// bne cr6,0x825ff874
	if (!ctx.cr6.eq) goto loc_825FF874;
	// li r31,1
	ctx.r31.s64 = 1;
	// li r29,0
	ctx.r29.s64 = 0;
loc_825FF874:
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// lfs f13,-6564(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -6564);
	ctx.f13.f64 = f64(temp.f32);
	// fcmpu cr6,f0,f13
	ctx.cr6.Compare(ctx.f0.f64, ctx.f13.f64);
	// bne cr6,0x825ff88c
	if (!ctx.cr6.eq) goto loc_825FF88C;
	// li r31,2
	ctx.r31.s64 = 2;
	// li r29,0
	ctx.r29.s64 = 0;
loc_825FF88C:
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// lfs f13,-6568(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -6568);
	ctx.f13.f64 = f64(temp.f32);
	// fcmpu cr6,f0,f13
	ctx.cr6.Compare(ctx.f0.f64, ctx.f13.f64);
	// bne cr6,0x825ff8a4
	if (!ctx.cr6.eq) goto loc_825FF8A4;
	// li r31,5
	ctx.r31.s64 = 5;
	// li r29,0
	ctx.r29.s64 = 0;
loc_825FF8A4:
	// lis r11,-32009
	ctx.r11.s64 = -2097741824;
	// lfs f13,-23096(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -23096);
	ctx.f13.f64 = f64(temp.f32);
	// fcmpu cr6,f0,f13
	ctx.cr6.Compare(ctx.f0.f64, ctx.f13.f64);
	// bne cr6,0x825ff8bc
	if (!ctx.cr6.eq) goto loc_825FF8BC;
	// li r31,6
	ctx.r31.s64 = 6;
	// li r29,0
	ctx.r29.s64 = 0;
loc_825FF8BC:
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// lfs f13,-6572(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -6572);
	ctx.f13.f64 = f64(temp.f32);
	// fcmpu cr6,f0,f13
	ctx.cr6.Compare(ctx.f0.f64, ctx.f13.f64);
	// bne cr6,0x825ff8d4
	if (!ctx.cr6.eq) goto loc_825FF8D4;
	// li r31,7
	ctx.r31.s64 = 7;
	// li r29,0
	ctx.r29.s64 = 0;
loc_825FF8D4:
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// lfs f13,-6576(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -6576);
	ctx.f13.f64 = f64(temp.f32);
	// fcmpu cr6,f0,f13
	ctx.cr6.Compare(ctx.f0.f64, ctx.f13.f64);
	// bne cr6,0x825ff8ec
	if (!ctx.cr6.eq) goto loc_825FF8EC;
	// li r31,8
	ctx.r31.s64 = 8;
	// li r29,0
	ctx.r29.s64 = 0;
loc_825FF8EC:
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// lfs f13,-6580(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -6580);
	ctx.f13.f64 = f64(temp.f32);
	// fcmpu cr6,f0,f13
	ctx.cr6.Compare(ctx.f0.f64, ctx.f13.f64);
	// bne cr6,0x825ff904
	if (!ctx.cr6.eq) goto loc_825FF904;
	// li r31,9
	ctx.r31.s64 = 9;
	// li r29,0
	ctx.r29.s64 = 0;
loc_825FF904:
	// lis r11,-32233
	ctx.r11.s64 = -2112421888;
	// li r10,5
	ctx.r10.s64 = 5;
	// addi r11,r11,20544
	ctx.r11.s64 = ctx.r11.s64 + 20544;
	// addi r11,r11,192
	ctx.r11.s64 = ctx.r11.s64 + 192;
	// addi r11,r11,96
	ctx.r11.s64 = ctx.r11.s64 + 96;
loc_825FF918:
	// lwz r9,4(r11)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r11.u32 + 4);
	// std r9,80(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 80, ctx.r9.u64);
	// lfd f12,80(r1)
	ctx.f12.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + 80);
	// fcfid f11,f12
	ctx.fpscr.DisableFlushMode();
	ctx.f11.f64 = f64(ctx.f12.s64);
	// frsp f10,f11
	ctx.f10.f64 = f64(f32(ctx.f11.f64));
	// fcmpu cr6,f10,f0
	ctx.cr6.Compare(ctx.f10.f64, ctx.f0.f64);
	// bne cr6,0x825ff93c
	if (!ctx.cr6.eq) goto loc_825FF93C;
	// lwz r31,0(r11)
	ctx.r31.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// lwz r29,8(r11)
	ctx.r29.u64 = REX_LOAD_U32(ctx.r11.u32 + 8);
loc_825FF93C:
	// addi r10,r10,-1
	ctx.r10.s64 = ctx.r10.s64 + -1;
	// addi r11,r11,12
	ctx.r11.s64 = ctx.r11.s64 + 12;
	// cmplwi cr6,r10,0
	ctx.cr6.Compare<u32>(ctx.r10.u32, 0, ctx.xer);
	// bne cr6,0x825ff918
	if (!ctx.cr6.eq) goto loc_825FF918;
	// b 0x825ffa1c
	goto loc_825FFA1C;
loc_825FF950:
	// cmplwi cr6,r9,3
	ctx.cr6.Compare<u32>(ctx.r9.u32, 3, ctx.xer);
	// bne cr6,0x825ff970
	if (!ctx.cr6.eq) goto loc_825FF970;
	// clrlwi r8,r10,24
	ctx.r8.u64 = ctx.r10.u32 & 0xFF;
	// cmplwi cr6,r8,6
	ctx.cr6.Compare<u32>(ctx.r8.u32, 6, ctx.xer);
	// bne cr6,0x825ff970
	if (!ctx.cr6.eq) goto loc_825FF970;
	// clrlwi r7,r11,24
	ctx.r7.u64 = ctx.r11.u32 & 0xFF;
	// cmplwi cr6,r7,0
	ctx.cr6.Compare<u32>(ctx.r7.u32, 0, ctx.xer);
	// beq cr6,0x825ffb20
	if (ctx.cr6.eq) goto loc_825FFB20;
loc_825FF970:
	// lis r11,-32233
	ctx.r11.s64 = -2112421888;
	// li r10,4
	ctx.r10.s64 = 4;
	// addi r11,r11,20544
	ctx.r11.s64 = ctx.r11.s64 + 20544;
loc_825FF97C:
	// lwz r5,4(r11)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r11.u32 + 4);
	// std r5,80(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 80, ctx.r5.u64);
	// lfd f9,80(r1)
	ctx.f9.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + 80);
	// fcfid f8,f9
	ctx.fpscr.DisableFlushMode();
	ctx.f8.f64 = f64(ctx.f9.s64);
	// frsp f7,f8
	ctx.f7.f64 = f64(f32(ctx.f8.f64));
	// fcmpu cr6,f7,f0
	ctx.cr6.Compare(ctx.f7.f64, ctx.f0.f64);
	// bne cr6,0x825ff9a0
	if (!ctx.cr6.eq) goto loc_825FF9A0;
	// lwz r31,0(r11)
	ctx.r31.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// lwz r29,8(r11)
	ctx.r29.u64 = REX_LOAD_U32(ctx.r11.u32 + 8);
loc_825FF9A0:
	// lwz r3,16(r11)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r11.u32 + 16);
	// std r3,88(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 88, ctx.r3.u64);
	// lfd f6,88(r1)
	ctx.f6.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + 88);
	// fcfid f5,f6
	ctx.f5.f64 = f64(ctx.f6.s64);
	// frsp f4,f5
	ctx.f4.f64 = f64(f32(ctx.f5.f64));
	// fcmpu cr6,f4,f0
	ctx.cr6.Compare(ctx.f4.f64, ctx.f0.f64);
	// bne cr6,0x825ff9c4
	if (!ctx.cr6.eq) goto loc_825FF9C4;
	// lwz r31,12(r11)
	ctx.r31.u64 = REX_LOAD_U32(ctx.r11.u32 + 12);
	// lwz r29,20(r11)
	ctx.r29.u64 = REX_LOAD_U32(ctx.r11.u32 + 20);
loc_825FF9C4:
	// lwz r8,28(r11)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r11.u32 + 28);
	// std r8,96(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 96, ctx.r8.u64);
	// lfd f3,96(r1)
	ctx.f3.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + 96);
	// fcfid f2,f3
	ctx.f2.f64 = f64(ctx.f3.s64);
	// frsp f1,f2
	ctx.f1.f64 = f64(f32(ctx.f2.f64));
	// fcmpu cr6,f1,f0
	ctx.cr6.Compare(ctx.f1.f64, ctx.f0.f64);
	// bne cr6,0x825ff9e8
	if (!ctx.cr6.eq) goto loc_825FF9E8;
	// lwz r31,24(r11)
	ctx.r31.u64 = REX_LOAD_U32(ctx.r11.u32 + 24);
	// lwz r29,32(r11)
	ctx.r29.u64 = REX_LOAD_U32(ctx.r11.u32 + 32);
loc_825FF9E8:
	// lwz r6,40(r11)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r11.u32 + 40);
	// std r6,104(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 104, ctx.r6.u64);
	// lfd f13,104(r1)
	ctx.f13.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + 104);
	// fcfid f12,f13
	ctx.f12.f64 = f64(ctx.f13.s64);
	// frsp f11,f12
	ctx.f11.f64 = f64(f32(ctx.f12.f64));
	// fcmpu cr6,f11,f0
	ctx.cr6.Compare(ctx.f11.f64, ctx.f0.f64);
	// bne cr6,0x825ffa0c
	if (!ctx.cr6.eq) goto loc_825FFA0C;
	// lwz r31,36(r11)
	ctx.r31.u64 = REX_LOAD_U32(ctx.r11.u32 + 36);
	// lwz r29,44(r11)
	ctx.r29.u64 = REX_LOAD_U32(ctx.r11.u32 + 44);
loc_825FFA0C:
	// addi r10,r10,-1
	ctx.r10.s64 = ctx.r10.s64 + -1;
	// addi r11,r11,48
	ctx.r11.s64 = ctx.r11.s64 + 48;
	// cmplwi cr6,r10,0
	ctx.cr6.Compare<u32>(ctx.r10.u32, 0, ctx.xer);
	// bne cr6,0x825ff97c
	if (!ctx.cr6.eq) goto loc_825FF97C;
loc_825FFA1C:
	// cmpwi cr6,r31,-1
	ctx.cr6.Compare<i32>(ctx.r31.s32, -1, ctx.xer);
	// beq cr6,0x825ffb20
	if (ctx.cr6.eq) goto loc_825FFB20;
	// rlwinm r10,r31,1,0,30
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r31.u32 | (ctx.r31.u64 << 32), 1) & 0xFFFFFFFE;
	// lis r11,-31929
	ctx.r11.s64 = -2092498944;
	// add r5,r31,r10
	ctx.r5.u64 = ctx.r31.u64 + ctx.r10.u64;
	// addi r11,r11,11104
	ctx.r11.s64 = ctx.r11.s64 + 11104;
	// rlwinm r10,r5,4,0,27
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r5.u32 | (ctx.r5.u64 << 32), 4) & 0xFFFFFFF0;
	// li r3,480
	ctx.r3.s64 = 480;
	// add r30,r10,r11
	ctx.r30.u64 = ctx.r10.u64 + ctx.r11.u64;
	// mr r4,r30
	ctx.r4.u64 = ctx.r30.u64;
	// bl 0x8257e060
	ctx.lr = 0x825FFA48;
	sub_8257E060(ctx, base);
	// mr r4,r30
	ctx.r4.u64 = ctx.r30.u64;
	// li r3,481
	ctx.r3.s64 = 481;
	// bl 0x8257e060
	ctx.lr = 0x825FFA54;
	sub_8257E060(ctx, base);
	// mr r4,r30
	ctx.r4.u64 = ctx.r30.u64;
	// li r3,482
	ctx.r3.s64 = 482;
	// bl 0x8257e060
	ctx.lr = 0x825FFA60;
	sub_8257E060(ctx, base);
	// mr r4,r30
	ctx.r4.u64 = ctx.r30.u64;
	// li r3,483
	ctx.r3.s64 = 483;
	// bl 0x8257e060
	ctx.lr = 0x825FFA6C;
	sub_8257E060(ctx, base);
	// lwz r3,1004(r28)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r28.u32 + 1004);
	// rlwinm r10,r31,3,0,28
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r31.u32 | (ctx.r31.u64 << 32), 3) & 0xFFFFFFF8;
	// lis r11,-32010
	ctx.r11.s64 = -2097807360;
	// add r8,r31,r10
	ctx.r8.u64 = ctx.r31.u64 + ctx.r10.u64;
	// addi r11,r11,4512
	ctx.r11.s64 = ctx.r11.s64 + 4512;
	// lwz r4,0(r3)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r3.u32 + 0);
	// rlwinm r10,r8,4,0,27
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r8.u32 | (ctx.r8.u64 << 32), 4) & 0xFFFFFFF0;
	// lwz r9,12(r4)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r4.u32 + 12);
	// add r4,r10,r11
	ctx.r4.u64 = ctx.r10.u64 + ctx.r11.u64;
	// mtctr r9
	ctx.ctr.u64 = ctx.r9.u64;
	// bctrl 
	ctx.lr = 0x825FFA98;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// lwz r3,1004(r28)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r28.u32 + 1004);
	// li r4,1
	ctx.r4.s64 = 1;
	// lwz r7,0(r3)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r3.u32 + 0);
	// lwz r6,44(r7)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r7.u32 + 44);
	// mtctr r6
	ctx.ctr.u64 = ctx.r6.u64;
	// bctrl 
	ctx.lr = 0x825FFAB0;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// lfs f0,-32596(r25)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r25.u32 + -32596);
	ctx.f0.f64 = f64(temp.f32);
	// stfs f0,480(r24)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r24.u32 + 480, temp.u32);
	// cmpwi cr6,r29,0
	ctx.cr6.Compare<i32>(ctx.r29.s32, 0, ctx.xer);
	// beq cr6,0x825ffb20
	if (ctx.cr6.eq) goto loc_825FFB20;
	// lis r10,-31929
	ctx.r10.s64 = -2092498944;
	// rlwinm r11,r31,6,0,25
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r31.u32 | (ctx.r31.u64 << 32), 6) & 0xFFFFFFC0;
	// addi r10,r10,8480
	ctx.r10.s64 = ctx.r10.s64 + 8480;
	// lis r5,1
	ctx.r5.s64 = 65536;
	// addi r9,r10,32
	ctx.r9.s64 = ctx.r10.s64 + 32;
	// add r28,r11,r10
	ctx.r28.u64 = ctx.r11.u64 + ctx.r10.u64;
	// add r29,r11,r9
	ctx.r29.u64 = ctx.r11.u64 + ctx.r9.u64;
	// lis r11,-31977
	ctx.r11.s64 = -2095644672;
	// li r31,0
	ctx.r31.s64 = 0;
	// addi r27,r11,996
	ctx.r27.s64 = ctx.r11.s64 + 996;
	// ori r30,r5,30464
	ctx.r30.u64 = ctx.r5.u64 | 30464;
loc_825FFAEC:
	// lwz r4,36(r24)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r24.u32 + 36);
	// mr r5,r29
	ctx.r5.u64 = ctx.r29.u64;
	// rlwinm r3,r4,2,0,29
	ctx.r3.u64 = __builtin_rotateleft64(ctx.r4.u32 | (ctx.r4.u64 << 32), 2) & 0xFFFFFFFC;
	// mr r4,r28
	ctx.r4.u64 = ctx.r28.u64;
	// lwzx r11,r3,r27
	ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32 + ctx.r27.u32);
	// add r3,r11,r31
	ctx.r3.u64 = ctx.r11.u64 + ctx.r31.u64;
	// lwz r11,0(r3)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32 + 0);
	// lwz r10,24(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 24);
	// mtctr r10
	ctx.ctr.u64 = ctx.r10.u64;
	// bctrl 
	ctx.lr = 0x825FFB14;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// addi r31,r31,240
	ctx.r31.s64 = ctx.r31.s64 + 240;
	// cmplw cr6,r31,r30
	ctx.cr6.Compare<u32>(ctx.r31.u32, ctx.r30.u32, ctx.xer);
	// blt cr6,0x825ffaec
	if (ctx.cr6.lt) goto loc_825FFAEC;
loc_825FFB20:
	// addi r1,r1,192
	ctx.r1.s64 = ctx.r1.s64 + 192;
	// lfd f31,-80(r1)
	ctx.f31.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -80);
	// b 0x82a02e38
	__restgprlr_24(ctx, base);
	return;
}

void CopyOf_sub_825FFB30(PPCContext& __restrict ctx, uint8_t* base, const doa4::stage_tiers::StorySpoofParams& spoof) {
	REX_FUNC_PROLOGUE();
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02dec
	ctx.lr = 0x825FFB38;
	__savegprlr_25(ctx, base);
	// stwu r1,-144(r1)
	ea = -144 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// mr r25,r3
	ctx.r25.u64 = ctx.r3.u64;
	// cmplwi cr6,r4,2
	ctx.cr6.Compare<u32>(ctx.r4.u32, 2, ctx.xer);
	// beq cr6,0x825ffd74
	if (ctx.cr6.eq) goto loc_825FFD74;
	// cmplwi cr6,r4,3
	ctx.cr6.Compare<u32>(ctx.r4.u32, 3, ctx.xer);
	// bne cr6,0x825ffdf4
	if (!ctx.cr6.eq) goto loc_825FFDF4;
	// bl 0x825fbd48
	ctx.lr = 0x825FFB54;
	sub_825FBD48(ctx, base);
	// lis r11,-31929
	ctx.r11.s64 = -2092498944;
	// li r30,24
	ctx.r30.s64 = 24;
	// addi r11,r11,240
	ctx.r11.s64 = ctx.r11.s64 + 240;
	// addi r31,r11,16
	ctx.r31.s64 = ctx.r11.s64 + 16;
loc_825FFB64:
	// lwz r11,0(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// lwz r10,20(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 20);
	// mtctr r10
	ctx.ctr.u64 = ctx.r10.u64;
	// bctrl 
	ctx.lr = 0x825FFB78;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// addi r30,r30,-1
	ctx.r30.s64 = ctx.r30.s64 + -1;
	// addi r31,r31,128
	ctx.r31.s64 = ctx.r31.s64 + 128;
	// cmplwi cr6,r30,0
	ctx.cr6.Compare<u32>(ctx.r30.u32, 0, ctx.xer);
	// bne cr6,0x825ffb64
	if (!ctx.cr6.eq) goto loc_825FFB64;
	// li r4,3
	ctx.r4.s64 = 3;
	// mr r3,r25
	ctx.r3.u64 = ctx.r25.u64;
	// bl 0x826056a8
	ctx.lr = 0x825FFB94;
	sub_826056A8(ctx, base);
	// lis r26,-31974
	ctx.r26.s64 = -2095448064;
	// lis r11,-31977
	ctx.r11.s64 = -2095644672;
	// li r7,0
	ctx.r7.s64 = 0;
	// addi r28,r11,1064
	ctx.r28.s64 = ctx.r11.s64 + 1064;
	// lis r11,-31997
	ctx.r11.s64 = -2096955392;
	// lwz r27,27512(r26)
	ctx.r27.u64 = REX_LOAD_U32(ctx.r26.u32 + 27512);
	// rlwinm r9,r27,2,0,29
	ctx.r9.u64 = __builtin_rotateleft64(ctx.r27.u32 | (ctx.r27.u64 << 32), 2) & 0xFFFFFFFC;
	// lbz r8,23744(r11)
	ctx.r8.u64 = spoof.mode;  // story-stage
	// cmplwi cr6,r8,3
	ctx.cr6.Compare<u32>(ctx.r8.u32, 3, ctx.xer);
	// stwx r7,r9,r28
	REX_STORE_U32(ctx.r9.u32 + ctx.r28.u32, ctx.r7.u32);
	// bne cr6,0x825ffcd0
	if (!ctx.cr6.eq) goto loc_825FFCD0;
	// lis r11,-31967
	ctx.r11.s64 = -2094989312;
	// lis r10,-32003
	ctx.r10.s64 = -2097348608;
	// addi r31,r11,-12016
	ctx.r31.s64 = ctx.r11.s64 + -12016;
	// lis r11,-32028
	ctx.r11.s64 = -2098987008;
	// li r3,0
	ctx.r3.s64 = 0;
	// addi r7,r11,-30952
	ctx.r7.s64 = ctx.r11.s64 + -30952;
	// lis r11,-31997
	ctx.r11.s64 = -2096955392;
	// lbz r4,-13977(r10)
	ctx.r4.u64 = REX_LOAD_U8(ctx.r10.u32 + -13977);
	// addi r6,r31,3868
	ctx.r6.s64 = ctx.r31.s64 + 3868;
	// addi r5,r11,23748
	ctx.r5.s64 = ctx.r11.s64 + 23748;
loc_825FFBE8:
	// cmpwi cr6,r3,0
	ctx.cr6.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// blt cr6,0x825ffc58
	if (ctx.cr6.lt) goto loc_825FFC58;
	// cmpwi cr6,r3,5
	ctx.cr6.Compare<i32>(ctx.r3.s32, 5, ctx.xer);
	// bge cr6,0x825ffc58
	if (!ctx.cr6.lt) goto loc_825FFC58;
	// lbz r11,-32(r6)
	ctx.r11.u64 = REX_LOAD_U8(ctx.r6.u32 + -32);
	// cmplwi cr6,r11,0
	ctx.cr6.Compare<u32>(ctx.r11.u32, 0, ctx.xer);
	// beq cr6,0x825ffc58
	if (ctx.cr6.eq) goto loc_825FFC58;
	// lbz r10,-29(r6)
	ctx.r10.u64 = REX_LOAD_U8(ctx.r6.u32 + -29);
	// cmplwi cr6,r10,3
	ctx.cr6.Compare<u32>(ctx.r10.u32, 3, ctx.xer);
	// bne cr6,0x825ffc58
	if (!ctx.cr6.eq) goto loc_825FFC58;
	// clrlwi r9,r4,24
	ctx.r9.u64 = ctx.r4.u32 & 0xFF;
	// addi r8,r7,4
	ctx.r8.s64 = ctx.r7.s64 + 4;
	// li r10,0
	ctx.r10.s64 = 0;
	// lbzx r11,r9,r5
	ctx.r11.u64 = REX_LOAD_U8(ctx.r9.u32 + ctx.r5.u32);
	// rotlwi r11,r11,3
	ctx.r11.u64 = __builtin_rotateleft32(ctx.r11.u32, 3);
	// lwzx r9,r11,r8
	ctx.r9.u64 = REX_LOAD_U32(ctx.r11.u32 + ctx.r8.u32);
	// cmpwi cr6,r9,0
	ctx.cr6.Compare<i32>(ctx.r9.s32, 0, ctx.xer);
	// ble cr6,0x825ffc58
	if (!ctx.cr6.gt) goto loc_825FFC58;
	// lwz r8,0(r6)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r6.u32 + 0);
	// lwzx r11,r11,r7
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + ctx.r7.u32);
loc_825FFC38:
	// lhz r30,0(r11)
	ctx.r30.u64 = REX_LOAD_U16(ctx.r11.u32 + 0);
	// extsh r30,r30
	ctx.r30.s64 = ctx.r30.s16;
	// cmpw cr6,r8,r30
	ctx.cr6.Compare<i32>(ctx.r8.s32, ctx.r30.s32, ctx.xer);
	// beq cr6,0x825ffcd0
	if (ctx.cr6.eq) goto loc_825FFCD0;
	// addi r10,r10,1
	ctx.r10.s64 = ctx.r10.s64 + 1;
	// addi r11,r11,2
	ctx.r11.s64 = ctx.r11.s64 + 2;
	// cmpw cr6,r10,r9
	ctx.cr6.Compare<i32>(ctx.r10.s32, ctx.r9.s32, ctx.xer);
	// blt cr6,0x825ffc38
	if (ctx.cr6.lt) goto loc_825FFC38;
loc_825FFC58:
	// addi r6,r6,4336
	ctx.r6.s64 = ctx.r6.s64 + 4336;
	// addi r11,r31,25548
	ctx.r11.s64 = ctx.r31.s64 + 25548;
	// addi r3,r3,1
	ctx.r3.s64 = ctx.r3.s64 + 1;
	// cmpw cr6,r6,r11
	ctx.cr6.Compare<i32>(ctx.r6.s32, ctx.r11.s32, ctx.xer);
	// blt cr6,0x825ffbe8
	if (ctx.cr6.lt) goto loc_825FFBE8;
	// lis r11,-31983
	ctx.r11.s64 = -2096037888;
	// lwz r11,-18556(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + -18556);
	// cmpwi cr6,r11,0
	ctx.cr6.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// bne cr6,0x825ffcd0
	if (!ctx.cr6.eq) goto loc_825FFCD0;
	// lis r11,-31977
	ctx.r11.s64 = -2095644672;
	// lis r10,1
	ctx.r10.s64 = 65536;
	// li r31,0
	ctx.r31.s64 = 0;
	// addi r29,r11,996
	ctx.r29.s64 = ctx.r11.s64 + 996;
	// ori r30,r10,30464
	ctx.r30.u64 = ctx.r10.u64 | 30464;
loc_825FFC90:
	// lwz r9,36(r25)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r25.u32 + 36);
	// rlwinm r8,r9,2,0,29
	ctx.r8.u64 = __builtin_rotateleft64(ctx.r9.u32 | (ctx.r9.u64 << 32), 2) & 0xFFFFFFFC;
	// lwzx r11,r8,r29
	ctx.r11.u64 = REX_LOAD_U32(ctx.r8.u32 + ctx.r29.u32);
	// add r3,r11,r31
	ctx.r3.u64 = ctx.r11.u64 + ctx.r31.u64;
	// lwz r7,0(r3)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r3.u32 + 0);
	// lwz r6,12(r7)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r7.u32 + 12);
	// mtctr r6
	ctx.ctr.u64 = ctx.r6.u64;
	// bctrl 
	ctx.lr = 0x825FFCB0;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// lwz r27,27512(r26)
	ctx.r27.u64 = REX_LOAD_U32(ctx.r26.u32 + 27512);
	// addi r31,r31,240
	ctx.r31.s64 = ctx.r31.s64 + 240;
	// rlwinm r11,r27,2,0,29
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r27.u32 | (ctx.r27.u64 << 32), 2) & 0xFFFFFFFC;
	// cmplw cr6,r31,r30
	ctx.cr6.Compare<u32>(ctx.r31.u32, ctx.r30.u32, ctx.xer);
	// lwzx r10,r11,r28
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + ctx.r28.u32);
	// add r5,r10,r3
	ctx.r5.u64 = ctx.r10.u64 + ctx.r3.u64;
	// stwx r5,r11,r28
	REX_STORE_U32(ctx.r11.u32 + ctx.r28.u32, ctx.r5.u32);
	// blt cr6,0x825ffc90
	if (ctx.cr6.lt) goto loc_825FFC90;
loc_825FFCD0:
	// lis r7,-31984
	ctx.r7.s64 = -2096103424;
	// lis r9,-32067
	ctx.r9.s64 = -2101542912;
	// li r11,-1
	ctx.r11.s64 = -1;
	// lis r8,-32067
	ctx.r8.s64 = -2101542912;
	// addi r9,r9,20360
	ctx.r9.s64 = ctx.r9.s64 + 20360;
	// lbz r4,7995(r7)
	ctx.r4.u64 = REX_LOAD_U8(ctx.r7.u32 + 7995);
	// lis r7,-31974
	ctx.r7.s64 = -2095448064;
	// mr r10,r11
	ctx.r10.u64 = ctx.r11.u64;
	// addi r8,r8,20368
	ctx.r8.s64 = ctx.r8.s64 + 20368;
	// addi r7,r7,27504
	ctx.r7.s64 = ctx.r7.s64 + 27504;
	// li r6,0
	ctx.r6.s64 = 0;
	// stw r11,0(r9)
	REX_STORE_U32(ctx.r9.u32 + 0, ctx.r11.u32);
	// stw r11,4(r9)
	REX_STORE_U32(ctx.r9.u32 + 4, ctx.r11.u32);
	// cmplwi cr6,r4,0
	ctx.cr6.Compare<u32>(ctx.r4.u32, 0, ctx.xer);
	// stw r10,0(r8)
	REX_STORE_U32(ctx.r8.u32 + 0, ctx.r10.u32);
	// stw r10,4(r8)
	REX_STORE_U32(ctx.r8.u32 + 4, ctx.r10.u32);
	// stw r6,0(r7)
	REX_STORE_U32(ctx.r7.u32 + 0, ctx.r6.u32);
	// stw r6,4(r7)
	REX_STORE_U32(ctx.r7.u32 + 4, ctx.r6.u32);
	// bne cr6,0x825ffdf4
	if (!ctx.cr6.eq) goto loc_825FFDF4;
	// li r3,8
	ctx.r3.s64 = 8;
	// bl 0x825eda28
	ctx.lr = 0x825FFD24;
	sub_825EDA28(ctx, base);
	// cmpwi cr6,r3,0
	ctx.cr6.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// beq cr6,0x825ffd48
	if (ctx.cr6.eq) goto loc_825FFD48;
	// lis r11,-32021
	ctx.r11.s64 = -2098528256;
	// mr r4,r27
	ctx.r4.u64 = ctx.r27.u64;
	// addi r3,r11,-6704
	ctx.r3.s64 = ctx.r11.s64 + -6704;
	// lwz r11,0(r3)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32 + 0);
	// lwz r11,12(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 12);
	// mtctr r11
	ctx.ctr.u64 = ctx.r11.u64;
	// bctrl 
	ctx.lr = 0x825FFD48;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
loc_825FFD48:
	// li r3,9
	ctx.r3.s64 = 9;
	// bl 0x825eda28
	ctx.lr = 0x825FFD50;
	sub_825EDA28(ctx, base);
	// cmpwi cr6,r3,0
	ctx.cr6.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// beq cr6,0x825ffd64
	if (ctx.cr6.eq) goto loc_825FFD64;
	// lis r11,-32021
	ctx.r11.s64 = -2098528256;
	// addi r3,r11,-6624
	ctx.r3.s64 = ctx.r11.s64 + -6624;
	// bl 0x825f7290
	ctx.lr = 0x825FFD64;
	sub_825F7290(ctx, base);
loc_825FFD64:
	// mr r3,r25
	ctx.r3.u64 = ctx.r25.u64;
	// bl 0x82606be0
	ctx.lr = 0x825FFD6C;
	sub_82606BE0(ctx, base);
	// addi r1,r1,144
	ctx.r1.s64 = ctx.r1.s64 + 144;
	// b 0x82a02e3c
	__restgprlr_25(ctx, base);
	return;
loc_825FFD74:
	// lwz r11,36(r25)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r25.u32 + 36);
	// lis r10,-31930
	ctx.r10.s64 = -2092564480;
	// rlwinm r9,r11,1,0,30
	ctx.r9.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 1) & 0xFFFFFFFE;
	// addi r10,r10,17296
	ctx.r10.s64 = ctx.r10.s64 + 17296;
	// add r9,r11,r9
	ctx.r9.u64 = ctx.r11.u64 + ctx.r9.u64;
	// rlwinm r11,r9,3,0,28
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r9.u32 | (ctx.r9.u64 << 32), 3) & 0xFFFFFFF8;
	// add r3,r11,r10
	ctx.r3.u64 = ctx.r11.u64 + ctx.r10.u64;
	// bl 0x82581500
	ctx.lr = 0x825FFD94;
	sub_82581500(ctx, base);
	// lis r11,-32021
	ctx.r11.s64 = -2098528256;
	// addi r31,r11,-13392
	ctx.r31.s64 = ctx.r11.s64 + -13392;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x82549e10
	ctx.lr = 0x825FFDA4;
	sub_82549E10(ctx, base);
	// li r4,0
	ctx.r4.s64 = 0;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x82549a30
	ctx.lr = 0x825FFDB0;
	sub_82549A30(ctx, base);
	// lis r11,-31984
	ctx.r11.s64 = -2096103424;
	// lbz r8,7995(r11)
	ctx.r8.u64 = REX_LOAD_U8(ctx.r11.u32 + 7995);
	// cmplwi cr6,r8,0
	ctx.cr6.Compare<u32>(ctx.r8.u32, 0, ctx.xer);
	// bne cr6,0x825ffdf4
	if (!ctx.cr6.eq) goto loc_825FFDF4;
	// li r31,0
	ctx.r31.s64 = 0;
	// lis r29,-31974
	ctx.r29.s64 = -2095448064;
	// lis r30,-31977
	ctx.r30.s64 = -2095644672;
loc_825FFDCC:
	// lwz r11,1004(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 1004);
	// lwz r4,27512(r29)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r29.u32 + 27512);
	// add r3,r31,r11
	ctx.r3.u64 = ctx.r31.u64 + ctx.r11.u64;
	// lwz r7,0(r3)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r3.u32 + 0);
	// lwz r6,20(r7)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r7.u32 + 20);
	// mtctr r6
	ctx.ctr.u64 = ctx.r6.u64;
	// bctrl 
	ctx.lr = 0x825FFDE8;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// addi r31,r31,104
	ctx.r31.s64 = ctx.r31.s64 + 104;
	// cmplwi cr6,r31,312
	ctx.cr6.Compare<u32>(ctx.r31.u32, 312, ctx.xer);
	// blt cr6,0x825ffdcc
	if (ctx.cr6.lt) goto loc_825FFDCC;
loc_825FFDF4:
	// addi r1,r1,144
	ctx.r1.s64 = ctx.r1.s64 + 144;
	// b 0x82a02e3c
	__restgprlr_25(ctx, base);
	return;
}

void CopyOf_sub_82600288(PPCContext& __restrict ctx, uint8_t* base, const doa4::stage_tiers::StorySpoofParams& spoof) {
	REX_FUNC_PROLOGUE();
	PPCRegister temp{};
	PPCVRegister vTemp{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02dc0
	ctx.lr = 0x82600290;
	__savegprlr_14(ctx, base);
	// addi r12,r1,-152
	ctx.r12.s64 = ctx.r1.s64 + -152;
	// bl 0x82a03a78
	ctx.lr = 0x82600298;
	__savefpr_28(ctx, base);
	// addi r12,r1,-192
	ctx.r12.s64 = ctx.r1.s64 + -192;
	// bl 0x82a03f64
	ctx.lr = 0x826002A0;
	__savevmx_124(ctx, base);
	// stwu r1,-2816(r1)
	ea = -2816 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lis r10,-31974
	ctx.r10.s64 = -2095448064;
	// lis r11,-31997
	ctx.r11.s64 = -2096955392;
	// addi r23,r10,25428
	ctx.r23.s64 = ctx.r10.s64 + 25428;
	// lis r10,-32022
	ctx.r10.s64 = -2098593792;
	// addi r25,r11,13800
	ctx.r25.s64 = ctx.r11.s64 + 13800;
	// addi r22,r10,20808
	ctx.r22.s64 = ctx.r10.s64 + 20808;
	// lis r10,-32232
	ctx.r10.s64 = -2112356352;
	// li r20,0
	ctx.r20.s64 = 0;
	// addi r21,r10,-11580
	ctx.r21.s64 = ctx.r10.s64 + -11580;
	// lis r10,-32251
	ctx.r10.s64 = -2113601536;
	// lwz r11,0(r25)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r25.u32 + 0);
	// mr r24,r3
	ctx.r24.u64 = ctx.r3.u64;
	// addi r19,r10,-400
	ctx.r19.s64 = ctx.r10.s64 + -400;
	// lis r10,-31912
	ctx.r10.s64 = -2091384832;
	// stw r20,96(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 96, ctx.r20.u32);
	// lfs f31,0(r21)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r21.u32 + 0);
	ctx.f31.f64 = f64(temp.f32);
	// li r14,1
	ctx.r14.s64 = 1;
	// addi r15,r10,-25560
	ctx.r15.s64 = ctx.r10.s64 + -25560;
	// lis r10,-31912
	ctx.r10.s64 = -2091384832;
	// lfs f28,1460(r19)
	temp.u32 = REX_LOAD_U32(ctx.r19.u32 + 1460);
	ctx.f28.f64 = f64(temp.f32);
	// cmpwi cr6,r11,0
	ctx.cr6.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// lfs f30,0(r19)
	temp.u32 = REX_LOAD_U32(ctx.r19.u32 + 0);
	ctx.f30.f64 = f64(temp.f32);
	// lis r26,-31997
	ctx.r26.s64 = -2096955392;
	// addi r16,r10,-22160
	ctx.r16.s64 = ctx.r10.s64 + -22160;
	// beq cr6,0x8260034c
	if (ctx.cr6.eq) goto loc_8260034C;
	// lwz r10,0(r23)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r23.u32 + 0);
	// cmpwi cr6,r10,0
	ctx.cr6.Compare<i32>(ctx.r10.s32, 0, ctx.xer);
	// beq cr6,0x8260033c
	if (ctx.cr6.eq) goto loc_8260033C;
	// lwz r10,36(r24)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r24.u32 + 36);
	// lis r11,-31929
	ctx.r11.s64 = -2092498944;
	// lis r9,-32025
	ctx.r9.s64 = -2098790400;
	// addi r11,r11,5328
	ctx.r11.s64 = ctx.r11.s64 + 5328;
	// mulli r10,r10,176
	ctx.r10.s64 = static_cast<i64>(ctx.r10.u64 * static_cast<u64>(176));
	// addi r3,r9,-4464
	ctx.r3.s64 = ctx.r9.s64 + -4464;
	// add r4,r10,r11
	ctx.r4.u64 = ctx.r10.u64 + ctx.r11.u64;
	// bl 0x8247e3b0
	ctx.lr = 0x82600334;
	sub_8247E3B0(ctx, base);
	// lwz r11,0(r25)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r25.u32 + 0);
	// lwz r10,0(r23)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r23.u32 + 0);
loc_8260033C:
	// cmpwi cr6,r11,0
	ctx.cr6.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// beq cr6,0x8260034c
	if (ctx.cr6.eq) goto loc_8260034C;
	// cmpwi cr6,r10,0
	ctx.cr6.Compare<i32>(ctx.r10.s32, 0, ctx.xer);
	// bne cr6,0x82600570
	if (!ctx.cr6.eq) goto loc_82600570;
loc_8260034C:
	// lis r11,-32067
	ctx.r11.s64 = -2101542912;
	// lbz r30,26682(r26)
	ctx.r30.u64 = REX_LOAD_U8(ctx.r26.u32 + 26682);
	// li r28,7
	ctx.r28.s64 = 7;
	// addi r31,r11,21760
	ctx.r31.s64 = ctx.r11.s64 + 21760;
	// lis r11,-32214
	ctx.r11.s64 = -2111176704;
	// addi r29,r11,-16944
	ctx.r29.s64 = ctx.r11.s64 + -16944;
loc_82600364:
	// clrlwi r9,r30,24
	ctx.r9.u64 = ctx.r30.u32 & 0xFF;
	// cmplwi cr6,r9,0
	ctx.cr6.Compare<u32>(ctx.r9.u32, 0, ctx.xer);
	// bne cr6,0x8260037c
	if (!ctx.cr6.eq) goto loc_8260037C;
	// bl 0x825f9498
	ctx.lr = 0x82600374;
	sub_825F9498(ctx, base);
	// cmpwi cr6,r3,0
	ctx.cr6.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// beq cr6,0x826003b0
	if (ctx.cr6.eq) goto loc_826003B0;
loc_8260037C:
	// lhz r11,0(r31)
	ctx.r11.u64 = REX_LOAD_U16(ctx.r31.u32 + 0);
	// cmplwi cr6,r11,319
	ctx.cr6.Compare<u32>(ctx.r11.u32, 319, ctx.xer);
	// beq cr6,0x82600448
	if (ctx.cr6.eq) goto loc_82600448;
	// cmplwi cr6,r11,320
	ctx.cr6.Compare<u32>(ctx.r11.u32, 320, ctx.xer);
	// beq cr6,0x82600448
	if (ctx.cr6.eq) goto loc_82600448;
	// cmplwi cr6,r11,321
	ctx.cr6.Compare<u32>(ctx.r11.u32, 321, ctx.xer);
	// beq cr6,0x82600448
	if (ctx.cr6.eq) goto loc_82600448;
	// cmplwi cr6,r11,458
	ctx.cr6.Compare<u32>(ctx.r11.u32, 458, ctx.xer);
	// beq cr6,0x82600448
	if (ctx.cr6.eq) goto loc_82600448;
	// cmplwi cr6,r11,378
	ctx.cr6.Compare<u32>(ctx.r11.u32, 378, ctx.xer);
	// beq cr6,0x82600448
	if (ctx.cr6.eq) goto loc_82600448;
	// cmplwi cr6,r11,379
	ctx.cr6.Compare<u32>(ctx.r11.u32, 379, ctx.xer);
	// beq cr6,0x82600448
	if (ctx.cr6.eq) goto loc_82600448;
loc_826003B0:
	// lhz r11,0(r31)
	ctx.r11.u64 = REX_LOAD_U16(ctx.r31.u32 + 0);
	// li r5,0
	ctx.r5.s64 = 0;
	// addi r4,r1,192
	ctx.r4.s64 = ctx.r1.s64 + 192;
	// stw r20,192(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 192, ctx.r20.u32);
	// rotlwi r10,r11,2
	ctx.r10.u64 = __builtin_rotateleft32(ctx.r11.u32, 2);
	// stw r20,196(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 196, ctx.r20.u32);
	// add r8,r11,r10
	ctx.r8.u64 = ctx.r11.u64 + ctx.r10.u64;
	// rlwinm r11,r8,3,0,28
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r8.u32 | (ctx.r8.u64 << 32), 3) & 0xFFFFFFF8;
	// add r3,r11,r22
	ctx.r3.u64 = ctx.r11.u64 + ctx.r22.u64;
	// bl 0x8254d1f8
	ctx.lr = 0x826003D8;
	sub_8254D1F8(ctx, base);
	// li r3,8
	ctx.r3.s64 = 8;
	// bl 0x827819a0
	ctx.lr = 0x826003E0;
	sub_827819A0(ctx, base);
	// cmplwi cr6,r3,0
	ctx.cr6.Compare<u32>(ctx.r3.u32, 0, ctx.xer);
	// beq cr6,0x826003f8
	if (ctx.cr6.eq) goto loc_826003F8;
	// mr r11,r3
	ctx.r11.u64 = ctx.r3.u64;
	// stw r20,4(r3)
	REX_STORE_U32(ctx.r3.u32 + 4, ctx.r20.u32);
	// stw r29,0(r3)
	REX_STORE_U32(ctx.r3.u32 + 0, ctx.r29.u32);
	// b 0x826003fc
	goto loc_826003FC;
loc_826003F8:
	// mr r11,r20
	ctx.r11.u64 = ctx.r20.u64;
loc_826003FC:
	// lwz r7,192(r1)
	ctx.r7.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 192);
	// cmplwi cr6,r7,0
	ctx.cr6.Compare<u32>(ctx.r7.u32, 0, ctx.xer);
	// beq cr6,0x82600414
	if (ctx.cr6.eq) goto loc_82600414;
	// lwz r6,196(r1)
	ctx.r6.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 196);
	// stw r11,4(r6)
	REX_STORE_U32(ctx.r6.u32 + 4, ctx.r11.u32);
	// b 0x82600418
	goto loc_82600418;
loc_82600414:
	// stw r11,192(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 192, ctx.r11.u32);
loc_82600418:
	// stw r11,196(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 196, ctx.r11.u32);
	// addi r4,r1,192
	ctx.r4.s64 = ctx.r1.s64 + 192;
	// lhz r11,0(r31)
	ctx.r11.u64 = REX_LOAD_U16(ctx.r31.u32 + 0);
	// rotlwi r10,r11,2
	ctx.r10.u64 = __builtin_rotateleft32(ctx.r11.u32, 2);
	// add r5,r11,r10
	ctx.r5.u64 = ctx.r11.u64 + ctx.r10.u64;
	// rlwinm r11,r5,3,0,28
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r5.u32 | (ctx.r5.u64 << 32), 3) & 0xFFFFFFF8;
	// add r3,r11,r22
	ctx.r3.u64 = ctx.r11.u64 + ctx.r22.u64;
	// bl 0x8254a8f8
	ctx.lr = 0x82600438;
	sub_8254A8F8(ctx, base);
	// lwz r4,96(r1)
	ctx.r4.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 96);
	// lbz r30,26682(r26)
	ctx.r30.u64 = REX_LOAD_U8(ctx.r26.u32 + 26682);
	// add r3,r3,r4
	ctx.r3.u64 = ctx.r3.u64 + ctx.r4.u64;
	// stw r3,96(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 96, ctx.r3.u32);
loc_82600448:
	// addi r28,r28,-1
	ctx.r28.s64 = ctx.r28.s64 + -1;
	// addi r31,r31,2
	ctx.r31.s64 = ctx.r31.s64 + 2;
	// cmplwi cr6,r28,0
	ctx.cr6.Compare<u32>(ctx.r28.u32, 0, ctx.xer);
	// bne cr6,0x82600364
	if (!ctx.cr6.eq) goto loc_82600364;
	// li r3,62
	ctx.r3.s64 = 62;
	// bl 0x825eda28
	ctx.lr = 0x82600460;
	sub_825EDA28(ctx, base);
	// cmpwi cr6,r3,0
	ctx.cr6.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// bne cr6,0x82600570
	if (!ctx.cr6.eq) goto loc_82600570;
	// li r3,70
	ctx.r3.s64 = 70;
	// bl 0x825eda28
	ctx.lr = 0x82600470;
	sub_825EDA28(ctx, base);
	// cmpwi cr6,r3,0
	ctx.cr6.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// bne cr6,0x82600570
	if (!ctx.cr6.eq) goto loc_82600570;
	// clrlwi r11,r30,24
	ctx.r11.u64 = ctx.r30.u32 & 0xFF;
	// cmplwi cr6,r11,0
	ctx.cr6.Compare<u32>(ctx.r11.u32, 0, ctx.xer);
	// bne cr6,0x82600554
	if (!ctx.cr6.eq) goto loc_82600554;
	// bl 0x825f9498
	ctx.lr = 0x82600488;
	sub_825F9498(ctx, base);
	// cmpwi cr6,r3,0
	ctx.cr6.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// bne cr6,0x82600554
	if (!ctx.cr6.eq) goto loc_82600554;
	// lwz r11,40(r24)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r24.u32 + 40);
	// cmplwi cr6,r11,0
	ctx.cr6.Compare<u32>(ctx.r11.u32, 0, ctx.xer);
	// bne cr6,0x826004a4
	if (!ctx.cr6.eq) goto loc_826004A4;
	// mr r4,r20
	ctx.r4.u64 = ctx.r20.u64;
	// b 0x826004d0
	goto loc_826004D0;
loc_826004A4:
	// lwz r11,0(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// lwz r11,0(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// lwz r10,20(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 20);
	// add r10,r10,r11
	ctx.r10.u64 = ctx.r10.u64 + ctx.r11.u64;
	// lwz r10,24(r10)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r10.u32 + 24);
	// addi r10,r10,351
	ctx.r10.s64 = ctx.r10.s64 + 351;
	// rlwinm r10,r10,4,0,27
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 4) & 0xFFFFFFF0;
	// add r9,r10,r11
	ctx.r9.u64 = ctx.r10.u64 + ctx.r11.u64;
	// lwz r10,20(r9)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r9.u32 + 20);
	// add r11,r10,r11
	ctx.r11.u64 = ctx.r10.u64 + ctx.r11.u64;
	// addi r4,r11,12
	ctx.r4.s64 = ctx.r11.s64 + 12;
loc_826004D0:
	// lis r10,-31974
	ctx.r10.s64 = -2095448064;
	// fmr f4,f31
	ctx.fpscr.DisableFlushMode();
	ctx.f4.f64 = ctx.f31.f64;
	// lis r11,-31977
	ctx.r11.s64 = -2095644672;
	// fmr f1,f28
	ctx.f1.f64 = ctx.f28.f64;
	// addi r11,r11,1600
	ctx.r11.s64 = ctx.r11.s64 + 1600;
	// lwz r10,27520(r10)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r10.u32 + 27520);
	// rlwinm r8,r10,2,0,29
	ctx.r8.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 2) & 0xFFFFFFFC;
	// lis r10,-32251
	ctx.r10.s64 = -2113601536;
	// lwzx r3,r8,r11
	ctx.r3.u64 = REX_LOAD_U32(ctx.r8.u32 + ctx.r11.u32);
	// lfs f3,1116(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + 1116);
	ctx.f3.f64 = f64(temp.f32);
	// fmr f2,f3
	ctx.f2.f64 = ctx.f3.f64;
	// bl 0x824511c0
	ctx.lr = 0x82600500;
	sub_824511C0(ctx, base);
	// mr r11,r20
	ctx.r11.u64 = ctx.r20.u64;
	// li r5,1
	ctx.r5.s64 = 1;
	// li r4,40
	ctx.r4.s64 = 40;
	// mr r3,r15
	ctx.r3.u64 = ctx.r15.u64;
	// stw r11,2516(r16)
	REX_STORE_U32(ctx.r16.u32 + 2516, ctx.r11.u32);
	// stw r11,2520(r16)
	REX_STORE_U32(ctx.r16.u32 + 2520, ctx.r11.u32);
	// bl 0x82766248
	ctx.lr = 0x8260051C;
	sub_82766248(ctx, base);
	// li r5,0
	ctx.r5.s64 = 0;
	// fmr f1,f30
	ctx.fpscr.DisableFlushMode();
	ctx.f1.f64 = ctx.f30.f64;
	// addi r3,r22,18200
	ctx.r3.s64 = ctx.r22.s64 + 18200;
	// bl 0x8254c9c0
	ctx.lr = 0x8260052C;
	sub_8254C9C0(ctx, base);
	// lwz r7,96(r1)
	ctx.r7.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 96);
	// mr r11,r3
	ctx.r11.u64 = ctx.r3.u64;
	// mr r3,r15
	ctx.r3.u64 = ctx.r15.u64;
	// add r6,r11,r7
	ctx.r6.u64 = ctx.r11.u64 + ctx.r7.u64;
	// stw r6,96(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 96, ctx.r6.u32);
	// bl 0x82766328
	ctx.lr = 0x82600544;
	sub_82766328(ctx, base);
	// mr r11,r14
	ctx.r11.u64 = ctx.r14.u64;
	// stw r11,2516(r16)
	REX_STORE_U32(ctx.r16.u32 + 2516, ctx.r11.u32);
	// stw r11,2520(r16)
	REX_STORE_U32(ctx.r16.u32 + 2520, ctx.r11.u32);
	// b 0x82600570
	goto loc_82600570;
loc_82600554:
	// li r5,0
	ctx.r5.s64 = 0;
	// fmr f1,f30
	ctx.fpscr.DisableFlushMode();
	ctx.f1.f64 = ctx.f30.f64;
	// addi r3,r22,18240
	ctx.r3.s64 = ctx.r22.s64 + 18240;
	// bl 0x8254c9c0
	ctx.lr = 0x82600564;
	sub_8254C9C0(ctx, base);
	// lwz r5,96(r1)
	ctx.r5.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 96);
	// add r4,r3,r5
	ctx.r4.u64 = ctx.r3.u64 + ctx.r5.u64;
	// stw r4,96(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 96, ctx.r4.u32);
loc_82600570:
	// lis r11,-32067
	ctx.r11.s64 = -2101542912;
	// li r28,13
	ctx.r28.s64 = 13;
	// addi r29,r11,21776
	ctx.r29.s64 = ctx.r11.s64 + 21776;
	// lis r11,-32214
	ctx.r11.s64 = -2111176704;
	// addi r27,r11,-16980
	ctx.r27.s64 = ctx.r11.s64 + -16980;
loc_82600584:
	// bl 0x8237de98
	ctx.lr = 0x82600588;
	sub_8237DE98(ctx, base);
	// mr r30,r3
	ctx.r30.u64 = ctx.r3.u64;
	// cmpwi cr6,r30,0
	ctx.cr6.Compare<i32>(ctx.r30.s32, 0, ctx.xer);
	// bne cr6,0x826005b0
	if (!ctx.cr6.eq) goto loc_826005B0;
	// lhz r11,0(r29)
	ctx.r11.u64 = REX_LOAD_U16(ctx.r29.u32 + 0);
	// cmplwi cr6,r11,227
	ctx.cr6.Compare<u32>(ctx.r11.u32, 227, ctx.xer);
	// beq cr6,0x826006e0
	if (ctx.cr6.eq) goto loc_826006E0;
	// cmplwi cr6,r11,228
	ctx.cr6.Compare<u32>(ctx.r11.u32, 228, ctx.xer);
	// beq cr6,0x826006e0
	if (ctx.cr6.eq) goto loc_826006E0;
	// cmplwi cr6,r11,229
	ctx.cr6.Compare<u32>(ctx.r11.u32, 229, ctx.xer);
	// beq cr6,0x826006e0
	if (ctx.cr6.eq) goto loc_826006E0;
loc_826005B0:
	// li r3,62
	ctx.r3.s64 = 62;
	// bl 0x825eda28
	ctx.lr = 0x826005B8;
	sub_825EDA28(ctx, base);
	// cmpwi cr6,r3,0
	ctx.cr6.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// bne cr6,0x826005d0
	if (!ctx.cr6.eq) goto loc_826005D0;
	// li r3,70
	ctx.r3.s64 = 70;
	// bl 0x825eda28
	ctx.lr = 0x826005C8;
	sub_825EDA28(ctx, base);
	// cmpwi cr6,r3,0
	ctx.cr6.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// beq cr6,0x826005dc
	if (ctx.cr6.eq) goto loc_826005DC;
loc_826005D0:
	// lhz r3,0(r29)
	ctx.r3.u64 = REX_LOAD_U16(ctx.r29.u32 + 0);
	// cmplwi cr6,r3,228
	ctx.cr6.Compare<u32>(ctx.r3.u32, 228, ctx.xer);
	// beq cr6,0x826006e0
	if (ctx.cr6.eq) goto loc_826006E0;
loc_826005DC:
	// lhz r31,0(r29)
	ctx.r31.u64 = REX_LOAD_U16(ctx.r29.u32 + 0);
	// cmplwi cr6,r31,676
	ctx.cr6.Compare<u32>(ctx.r31.u32, 676, ctx.xer);
	// beq cr6,0x8260065c
	if (ctx.cr6.eq) goto loc_8260065C;
	// cmplwi cr6,r31,677
	ctx.cr6.Compare<u32>(ctx.r31.u32, 677, ctx.xer);
	// beq cr6,0x8260065c
	if (ctx.cr6.eq) goto loc_8260065C;
	// cmplwi cr6,r31,362
	ctx.cr6.Compare<u32>(ctx.r31.u32, 362, ctx.xer);
	// beq cr6,0x8260065c
	if (ctx.cr6.eq) goto loc_8260065C;
	// cmplwi cr6,r31,363
	ctx.cr6.Compare<u32>(ctx.r31.u32, 363, ctx.xer);
	// beq cr6,0x8260065c
	if (ctx.cr6.eq) goto loc_8260065C;
	// cmplwi cr6,r31,364
	ctx.cr6.Compare<u32>(ctx.r31.u32, 364, ctx.xer);
	// beq cr6,0x8260065c
	if (ctx.cr6.eq) goto loc_8260065C;
	// cmplwi cr6,r31,329
	ctx.cr6.Compare<u32>(ctx.r31.u32, 329, ctx.xer);
	// beq cr6,0x8260065c
	if (ctx.cr6.eq) goto loc_8260065C;
	// cmpwi cr6,r30,0
	ctx.cr6.Compare<i32>(ctx.r30.s32, 0, ctx.xer);
	// bne cr6,0x82600630
	if (!ctx.cr6.eq) goto loc_82600630;
	// li r3,-1
	ctx.r3.s64 = -1;
	// bl 0x8231efb8
	ctx.lr = 0x82600620;
	sub_8231EFB8(ctx, base);
	// cmpwi cr6,r3,0
	ctx.cr6.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// bne cr6,0x82600630
	if (!ctx.cr6.eq) goto loc_82600630;
	// cmplwi cr6,r31,369
	ctx.cr6.Compare<u32>(ctx.r31.u32, 369, ctx.xer);
	// beq cr6,0x826006e0
	if (ctx.cr6.eq) goto loc_826006E0;
loc_82600630:
	// rlwinm r11,r31,2,0,29
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r31.u32 | (ctx.r31.u64 << 32), 2) & 0xFFFFFFFC;
	// fmr f1,f30
	ctx.fpscr.DisableFlushMode();
	ctx.f1.f64 = ctx.f30.f64;
	// li r5,0
	ctx.r5.s64 = 0;
	// add r11,r31,r11
	ctx.r11.u64 = ctx.r31.u64 + ctx.r11.u64;
	// rlwinm r11,r11,3,0,28
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 3) & 0xFFFFFFF8;
	// add r3,r11,r22
	ctx.r3.u64 = ctx.r11.u64 + ctx.r22.u64;
	// bl 0x8254c9c0
	ctx.lr = 0x8260064C;
	sub_8254C9C0(ctx, base);
	// lwz r10,96(r1)
	ctx.r10.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 96);
	// add r9,r3,r10
	ctx.r9.u64 = ctx.r3.u64 + ctx.r10.u64;
	// stw r9,96(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 96, ctx.r9.u32);
	// b 0x826006e0
	goto loc_826006E0;
loc_8260065C:
	// rlwinm r11,r31,2,0,29
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r31.u32 | (ctx.r31.u64 << 32), 2) & 0xFFFFFFFC;
	// stw r20,200(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 200, ctx.r20.u32);
	// li r5,0
	ctx.r5.s64 = 0;
	// stw r20,204(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 204, ctx.r20.u32);
	// add r8,r31,r11
	ctx.r8.u64 = ctx.r31.u64 + ctx.r11.u64;
	// addi r4,r1,200
	ctx.r4.s64 = ctx.r1.s64 + 200;
	// rlwinm r11,r8,3,0,28
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r8.u32 | (ctx.r8.u64 << 32), 3) & 0xFFFFFFF8;
	// add r3,r11,r22
	ctx.r3.u64 = ctx.r11.u64 + ctx.r22.u64;
	// bl 0x8254d1f8
	ctx.lr = 0x82600680;
	sub_8254D1F8(ctx, base);
	// li r3,8
	ctx.r3.s64 = 8;
	// bl 0x827819a0
	ctx.lr = 0x82600688;
	sub_827819A0(ctx, base);
	// cmplwi cr6,r3,0
	ctx.cr6.Compare<u32>(ctx.r3.u32, 0, ctx.xer);
	// beq cr6,0x826006a0
	if (ctx.cr6.eq) goto loc_826006A0;
	// mr r11,r3
	ctx.r11.u64 = ctx.r3.u64;
	// stw r20,4(r3)
	REX_STORE_U32(ctx.r3.u32 + 4, ctx.r20.u32);
	// stw r27,0(r3)
	REX_STORE_U32(ctx.r3.u32 + 0, ctx.r27.u32);
	// b 0x826006a4
	goto loc_826006A4;
loc_826006A0:
	// mr r11,r20
	ctx.r11.u64 = ctx.r20.u64;
loc_826006A4:
	// lwz r7,200(r1)
	ctx.r7.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 200);
	// cmplwi cr6,r7,0
	ctx.cr6.Compare<u32>(ctx.r7.u32, 0, ctx.xer);
	// beq cr6,0x826006bc
	if (ctx.cr6.eq) goto loc_826006BC;
	// lwz r6,204(r1)
	ctx.r6.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 204);
	// stw r11,4(r6)
	REX_STORE_U32(ctx.r6.u32 + 4, ctx.r11.u32);
	// b 0x826006c0
	goto loc_826006C0;
loc_826006BC:
	// stw r11,200(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 200, ctx.r11.u32);
loc_826006C0:
	// stw r11,204(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 204, ctx.r11.u32);
	// addi r4,r1,200
	ctx.r4.s64 = ctx.r1.s64 + 200;
	// lhz r11,0(r29)
	ctx.r11.u64 = REX_LOAD_U16(ctx.r29.u32 + 0);
	// rotlwi r10,r11,2
	ctx.r10.u64 = __builtin_rotateleft32(ctx.r11.u32, 2);
	// add r5,r11,r10
	ctx.r5.u64 = ctx.r11.u64 + ctx.r10.u64;
	// rlwinm r11,r5,3,0,28
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r5.u32 | (ctx.r5.u64 << 32), 3) & 0xFFFFFFF8;
	// add r3,r11,r22
	ctx.r3.u64 = ctx.r11.u64 + ctx.r22.u64;
	// bl 0x8254a8f8
	ctx.lr = 0x826006E0;
	sub_8254A8F8(ctx, base);
loc_826006E0:
	// addi r28,r28,-1
	ctx.r28.s64 = ctx.r28.s64 + -1;
	// addi r29,r29,2
	ctx.r29.s64 = ctx.r29.s64 + 2;
	// cmplwi cr6,r28,0
	ctx.cr6.Compare<u32>(ctx.r28.u32, 0, ctx.xer);
	// bne cr6,0x82600584
	if (!ctx.cr6.eq) goto loc_82600584;
	// lis r11,-32067
	ctx.r11.s64 = -2101542912;
	// li r30,13
	ctx.r30.s64 = 13;
	// addi r31,r11,20212
	ctx.r31.s64 = ctx.r11.s64 + 20212;
loc_826006FC:
	// li r3,29
	ctx.r3.s64 = 29;
	// bl 0x826e1e60
	ctx.lr = 0x82600704;
	sub_826E1E60(ctx, base);
	// cmpwi cr6,r3,0
	ctx.cr6.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// bne cr6,0x8260071c
	if (!ctx.cr6.eq) goto loc_8260071C;
	// li r3,35
	ctx.r3.s64 = 35;
	// bl 0x826e1e60
	ctx.lr = 0x82600714;
	sub_826E1E60(ctx, base);
	// cmpwi cr6,r3,0
	ctx.cr6.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// beq cr6,0x82600740
	if (ctx.cr6.eq) goto loc_82600740;
loc_8260071C:
	// lhz r11,0(r31)
	ctx.r11.u64 = REX_LOAD_U16(ctx.r31.u32 + 0);
	// cmplwi cr6,r11,223
	ctx.cr6.Compare<u32>(ctx.r11.u32, 223, ctx.xer);
	// beq cr6,0x826007a8
	if (ctx.cr6.eq) goto loc_826007A8;
	// cmplwi cr6,r11,222
	ctx.cr6.Compare<u32>(ctx.r11.u32, 222, ctx.xer);
	// beq cr6,0x826007a8
	if (ctx.cr6.eq) goto loc_826007A8;
	// cmplwi cr6,r11,659
	ctx.cr6.Compare<u32>(ctx.r11.u32, 659, ctx.xer);
	// beq cr6,0x826007a8
	if (ctx.cr6.eq) goto loc_826007A8;
	// cmplwi cr6,r11,660
	ctx.cr6.Compare<u32>(ctx.r11.u32, 660, ctx.xer);
	// beq cr6,0x826007a8
	if (ctx.cr6.eq) goto loc_826007A8;
loc_82600740:
	// lbz r3,26682(r26)
	ctx.r3.u64 = REX_LOAD_U8(ctx.r26.u32 + 26682);
	// cmplwi cr6,r3,0
	ctx.cr6.Compare<u32>(ctx.r3.u32, 0, ctx.xer);
	// bne cr6,0x82600758
	if (!ctx.cr6.eq) goto loc_82600758;
	// bl 0x825f9498
	ctx.lr = 0x82600750;
	sub_825F9498(ctx, base);
	// cmpwi cr6,r3,0
	ctx.cr6.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// beq cr6,0x8260077c
	if (ctx.cr6.eq) goto loc_8260077C;
loc_82600758:
	// lhz r11,0(r31)
	ctx.r11.u64 = REX_LOAD_U16(ctx.r31.u32 + 0);
	// cmplwi cr6,r11,429
	ctx.cr6.Compare<u32>(ctx.r11.u32, 429, ctx.xer);
	// beq cr6,0x826007a8
	if (ctx.cr6.eq) goto loc_826007A8;
	// cmplwi cr6,r11,430
	ctx.cr6.Compare<u32>(ctx.r11.u32, 430, ctx.xer);
	// beq cr6,0x826007a8
	if (ctx.cr6.eq) goto loc_826007A8;
	// cmplwi cr6,r11,380
	ctx.cr6.Compare<u32>(ctx.r11.u32, 380, ctx.xer);
	// beq cr6,0x826007a8
	if (ctx.cr6.eq) goto loc_826007A8;
	// cmplwi cr6,r11,377
	ctx.cr6.Compare<u32>(ctx.r11.u32, 377, ctx.xer);
	// beq cr6,0x826007a8
	if (ctx.cr6.eq) goto loc_826007A8;
loc_8260077C:
	// lhz r11,0(r31)
	ctx.r11.u64 = REX_LOAD_U16(ctx.r31.u32 + 0);
	// li r5,0
	ctx.r5.s64 = 0;
	// lfs f1,64(r24)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r24.u32 + 64);
	ctx.f1.f64 = f64(temp.f32);
	// rotlwi r10,r11,2
	ctx.r10.u64 = __builtin_rotateleft32(ctx.r11.u32, 2);
	// add r11,r11,r10
	ctx.r11.u64 = ctx.r11.u64 + ctx.r10.u64;
	// rlwinm r11,r11,3,0,28
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 3) & 0xFFFFFFF8;
	// add r3,r11,r22
	ctx.r3.u64 = ctx.r11.u64 + ctx.r22.u64;
	// bl 0x8254c9c0
	ctx.lr = 0x8260079C;
	sub_8254C9C0(ctx, base);
	// lwz r10,96(r1)
	ctx.r10.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 96);
	// add r9,r3,r10
	ctx.r9.u64 = ctx.r3.u64 + ctx.r10.u64;
	// stw r9,96(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 96, ctx.r9.u32);
loc_826007A8:
	// addi r30,r30,-1
	ctx.r30.s64 = ctx.r30.s64 + -1;
	// addi r31,r31,2
	ctx.r31.s64 = ctx.r31.s64 + 2;
	// cmplwi cr6,r30,0
	ctx.cr6.Compare<u32>(ctx.r30.u32, 0, ctx.xer);
	// bne cr6,0x826006fc
	if (!ctx.cr6.eq) goto loc_826006FC;
	// lis r11,-32067
	ctx.r11.s64 = -2101542912;
	// li r30,3
	ctx.r30.s64 = 3;
	// addi r31,r11,21856
	ctx.r31.s64 = ctx.r11.s64 + 21856;
	// li r17,2
	ctx.r17.s64 = 2;
loc_826007C8:
	// li r3,62
	ctx.r3.s64 = 62;
	// bl 0x825eda28
	ctx.lr = 0x826007D0;
	sub_825EDA28(ctx, base);
	// cmpwi cr6,r3,0
	ctx.cr6.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// bne cr6,0x826007e8
	if (!ctx.cr6.eq) goto loc_826007E8;
	// li r3,70
	ctx.r3.s64 = 70;
	// bl 0x825eda28
	ctx.lr = 0x826007E0;
	sub_825EDA28(ctx, base);
	// cmpwi cr6,r3,0
	ctx.cr6.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// beq cr6,0x826007fc
	if (ctx.cr6.eq) goto loc_826007FC;
loc_826007E8:
	// lhz r11,0(r31)
	ctx.r11.u64 = REX_LOAD_U16(ctx.r31.u32 + 0);
	// cmplwi cr6,r11,537
	ctx.cr6.Compare<u32>(ctx.r11.u32, 537, ctx.xer);
	// beq cr6,0x82600838
	if (ctx.cr6.eq) goto loc_82600838;
	// cmplwi cr6,r11,589
	ctx.cr6.Compare<u32>(ctx.r11.u32, 589, ctx.xer);
	// beq cr6,0x82600838
	if (ctx.cr6.eq) goto loc_82600838;
loc_826007FC:
	// lhz r11,0(r31)
	ctx.r11.u64 = REX_LOAD_U16(ctx.r31.u32 + 0);
	// li r5,0
	ctx.r5.s64 = 0;
	// rotlwi r9,r11,2
	ctx.r9.u64 = __builtin_rotateleft32(ctx.r11.u32, 2);
	// add r8,r11,r9
	ctx.r8.u64 = ctx.r11.u64 + ctx.r9.u64;
	// rlwinm r11,r8,3,0,28
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r8.u32 | (ctx.r8.u64 << 32), 3) & 0xFFFFFFF8;
	// add r11,r11,r22
	ctx.r11.u64 = ctx.r11.u64 + ctx.r22.u64;
	// sth r17,12(r11)
	REX_STORE_U16(ctx.r11.u32 + 12, ctx.r17.u16);
	// stw r20,16(r11)
	REX_STORE_U32(ctx.r11.u32 + 16, ctx.r20.u32);
	// lfs f1,64(r24)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r24.u32 + 64);
	ctx.f1.f64 = f64(temp.f32);
	// lhz r11,0(r31)
	ctx.r11.u64 = REX_LOAD_U16(ctx.r31.u32 + 0);
	// rotlwi r9,r11,2
	ctx.r9.u64 = __builtin_rotateleft32(ctx.r11.u32, 2);
	// add r7,r11,r9
	ctx.r7.u64 = ctx.r11.u64 + ctx.r9.u64;
	// rlwinm r11,r7,3,0,28
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r7.u32 | (ctx.r7.u64 << 32), 3) & 0xFFFFFFF8;
	// add r3,r11,r22
	ctx.r3.u64 = ctx.r11.u64 + ctx.r22.u64;
	// bl 0x8254c9c0
	ctx.lr = 0x82600838;
	sub_8254C9C0(ctx, base);
loc_82600838:
	// addi r30,r30,-1
	ctx.r30.s64 = ctx.r30.s64 + -1;
	// addi r31,r31,2
	ctx.r31.s64 = ctx.r31.s64 + 2;
	// cmplwi cr6,r30,0
	ctx.cr6.Compare<u32>(ctx.r30.u32, 0, ctx.xer);
	// bne cr6,0x826007c8
	if (!ctx.cr6.eq) goto loc_826007C8;
	// mr r3,r24
	ctx.r3.u64 = ctx.r24.u64;
	// bl 0x82603f00
	ctx.lr = 0x82600850;
	sub_82603F00(ctx, base);
	// lwz r6,96(r1)
	ctx.r6.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 96);
	// mr r11,r3
	ctx.r11.u64 = ctx.r3.u64;
	// li r3,21
	ctx.r3.s64 = 21;
	// add r5,r11,r6
	ctx.r5.u64 = ctx.r11.u64 + ctx.r6.u64;
	// stw r5,96(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 96, ctx.r5.u32);
	// bl 0x825eda28
	ctx.lr = 0x82600868;
	sub_825EDA28(ctx, base);
	// cmpwi cr6,r3,0
	ctx.cr6.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// beq cr6,0x82600874
	if (ctx.cr6.eq) goto loc_82600874;
	// bl 0x82604060
	ctx.lr = 0x82600874;
	sub_82604060(ctx, base);
loc_82600874:
	// mr r3,r24
	ctx.r3.u64 = ctx.r24.u64;
	// bl 0x82606e00
	ctx.lr = 0x8260087C;
	sub_82606E00(ctx, base);
	// lwz r11,0(r25)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r25.u32 + 0);
	// cmpwi cr6,r11,0
	ctx.cr6.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// beq cr6,0x82600894
	if (ctx.cr6.eq) goto loc_82600894;
	// lwz r11,0(r23)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r23.u32 + 0);
	// cmpwi cr6,r11,0
	ctx.cr6.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// bne cr6,0x82600898
	if (!ctx.cr6.eq) goto loc_82600898;
loc_82600894:
	// bl 0x82604140
	ctx.lr = 0x82600898;
	sub_82604140(ctx, base);
loc_82600898:
	// mr r3,r24
	ctx.r3.u64 = ctx.r24.u64;
	// bl 0x825fbac0
	ctx.lr = 0x826008A0;
	sub_825FBAC0(ctx, base);
	// lis r11,-31997
	ctx.r11.s64 = -2096955392;
	// lis r3,0
	ctx.r3.s64 = 0;
	// addi r18,r11,27184
	ctx.r18.s64 = ctx.r11.s64 + 27184;
	// lis r11,-31912
	ctx.r11.s64 = -2091384832;
	// ori r23,r3,65535
	ctx.r23.u64 = ctx.r3.u64 | 65535;
	// addi r25,r11,-11784
	ctx.r25.s64 = ctx.r11.s64 + -11784;
	// lbz r4,0(r18)
	ctx.r4.u64 = REX_LOAD_U8(ctx.r18.u32 + 0);
	// cmplwi cr6,r4,1
	ctx.cr6.Compare<u32>(ctx.r4.u32, 1, ctx.xer);
	// lwz r31,8(r25)
	ctx.r31.u64 = REX_LOAD_U32(ctx.r25.u32 + 8);
	// lwz r27,0(r25)
	ctx.r27.u64 = REX_LOAD_U32(ctx.r25.u32 + 0);
	// bne cr6,0x826009b8
	if (!ctx.cr6.eq) goto loc_826009B8;
	// lwz r10,4(r25)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r25.u32 + 4);
	// addi r11,r31,15
	ctx.r11.s64 = ctx.r31.s64 + 15;
	// add r9,r27,r10
	ctx.r9.u64 = ctx.r27.u64 + ctx.r10.u64;
	// lwz r10,12(r25)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r25.u32 + 12);
	// addi r8,r10,16
	ctx.r8.s64 = ctx.r10.s64 + 16;
	// cmplw cr6,r11,r9
	ctx.cr6.Compare<u32>(ctx.r11.u32, ctx.r9.u32, ctx.xer);
	// stw r8,12(r25)
	REX_STORE_U32(ctx.r25.u32 + 12, ctx.r8.u32);
	// bge cr6,0x826008f8
	if (!ctx.cr6.lt) goto loc_826008F8;
	// cmplw cr6,r11,r27
	ctx.cr6.Compare<u32>(ctx.r11.u32, ctx.r27.u32, ctx.xer);
	// mr r11,r14
	ctx.r11.u64 = ctx.r14.u64;
	// bge cr6,0x826008fc
	if (!ctx.cr6.lt) goto loc_826008FC;
loc_826008F8:
	// mr r11,r20
	ctx.r11.u64 = ctx.r20.u64;
loc_826008FC:
	// clrlwi r6,r11,24
	ctx.r6.u64 = ctx.r11.u32 & 0xFF;
	// cmplwi cr6,r6,0
	ctx.cr6.Compare<u32>(ctx.r6.u32, 0, ctx.xer);
	// beq cr6,0x826009b8
	if (ctx.cr6.eq) goto loc_826009B8;
	// mr r11,r31
	ctx.r11.u64 = ctx.r31.u64;
	// addi r31,r31,16
	ctx.r31.s64 = ctx.r31.s64 + 16;
	// cmplwi cr6,r11,0
	ctx.cr6.Compare<u32>(ctx.r11.u32, 0, ctx.xer);
	// stw r31,8(r25)
	REX_STORE_U32(ctx.r25.u32 + 8, ctx.r31.u32);
	// beq cr6,0x826009b8
	if (ctx.cr6.eq) goto loc_826009B8;
	// lwz r10,52(r25)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r25.u32 + 52);
	// rlwinm r8,r10,2,0,29
	ctx.r8.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 2) & 0xFFFFFFFC;
	// lwz r10,60(r25)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r25.u32 + 60);
	// addi r10,r10,1
	ctx.r10.s64 = ctx.r10.s64 + 1;
	// stw r10,60(r25)
	REX_STORE_U32(ctx.r25.u32 + 60, ctx.r10.u32);
	// lwz r9,48(r25)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r25.u32 + 48);
	// lwz r10,56(r25)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r25.u32 + 56);
	// add r5,r8,r9
	ctx.r5.u64 = ctx.r8.u64 + ctx.r9.u64;
	// cmplw cr6,r10,r5
	ctx.cr6.Compare<u32>(ctx.r10.u32, ctx.r5.u32, ctx.xer);
	// bge cr6,0x82600950
	if (!ctx.cr6.lt) goto loc_82600950;
	// cmplw cr6,r10,r9
	ctx.cr6.Compare<u32>(ctx.r10.u32, ctx.r9.u32, ctx.xer);
	// mr r9,r14
	ctx.r9.u64 = ctx.r14.u64;
	// bge cr6,0x82600954
	if (!ctx.cr6.lt) goto loc_82600954;
loc_82600950:
	// mr r9,r20
	ctx.r9.u64 = ctx.r20.u64;
loc_82600954:
	// clrlwi r3,r9,24
	ctx.r3.u64 = ctx.r9.u32 & 0xFF;
	// cmplwi cr6,r3,0
	ctx.cr6.Compare<u32>(ctx.r3.u32, 0, ctx.xer);
	// beq cr6,0x826009a0
	if (ctx.cr6.eq) goto loc_826009A0;
	// mr r9,r10
	ctx.r9.u64 = ctx.r10.u64;
	// addi r10,r10,4
	ctx.r10.s64 = ctx.r10.s64 + 4;
	// cmplwi cr6,r9,0
	ctx.cr6.Compare<u32>(ctx.r9.u32, 0, ctx.xer);
	// stw r10,56(r25)
	REX_STORE_U32(ctx.r25.u32 + 56, ctx.r10.u32);
	// beq cr6,0x826009a0
	if (ctx.cr6.eq) goto loc_826009A0;
	// lis r10,-32160
	ctx.r10.s64 = -2107637760;
	// stw r11,0(r9)
	REX_STORE_U32(ctx.r9.u32 + 0, ctx.r11.u32);
	// sth r23,12(r11)
	REX_STORE_U16(ctx.r11.u32 + 12, ctx.r23.u16);
	// addi r10,r10,30392
	ctx.r10.s64 = ctx.r10.s64 + 30392;
	// sth r20,14(r11)
	REX_STORE_U16(ctx.r11.u32 + 14, ctx.r20.u16);
	// stw r20,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r20.u32);
	// stw r24,8(r11)
	REX_STORE_U32(ctx.r11.u32 + 8, ctx.r24.u32);
	// stw r10,4(r11)
	REX_STORE_U32(ctx.r11.u32 + 4, ctx.r10.u32);
	// lwz r31,8(r25)
	ctx.r31.u64 = REX_LOAD_U32(ctx.r25.u32 + 8);
	// lwz r27,0(r25)
	ctx.r27.u64 = REX_LOAD_U32(ctx.r25.u32 + 0);
	// b 0x826009b8
	goto loc_826009B8;
loc_826009A0:
	// addi r11,r31,-16
	ctx.r11.s64 = ctx.r31.s64 + -16;
	// cmplw cr6,r11,r27
	ctx.cr6.Compare<u32>(ctx.r11.u32, ctx.r27.u32, ctx.xer);
	// bge cr6,0x826009b0
	if (!ctx.cr6.lt) goto loc_826009B0;
	// mr r11,r27
	ctx.r11.u64 = ctx.r27.u64;
loc_826009B0:
	// mr r31,r11
	ctx.r31.u64 = ctx.r11.u64;
	// stw r31,8(r25)
	REX_STORE_U32(ctx.r25.u32 + 8, ctx.r31.u32);
loc_826009B8:
	// lis r11,-32003
	ctx.r11.s64 = -2097348608;
	// lis r10,-31997
	ctx.r10.s64 = -2096955392;
	// addi r10,r10,23748
	ctx.r10.s64 = ctx.r10.s64 + 23748;
	// lbz r11,-13977(r11)
	ctx.r11.u64 = REX_LOAD_U8(ctx.r11.u32 + -13977);
	// lbzx r10,r11,r10
	ctx.r10.u64 = REX_LOAD_U8(ctx.r11.u32 + ctx.r10.u32);
	// cmplwi cr6,r10,50
	ctx.cr6.Compare<u32>(ctx.r10.u32, 50, ctx.xer);
	// bgt cr6,0x826009f0
	if (ctx.cr6.gt) goto loc_826009F0;
	// rlwinm r9,r10,1,0,30
	ctx.r9.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 1) & 0xFFFFFFFE;
	// lis r10,-32061
	ctx.r10.s64 = -2101149696;
	// add r9,r9,r11
	ctx.r9.u64 = ctx.r9.u64 + ctx.r11.u64;
	// addi r10,r10,-22792
	ctx.r10.s64 = ctx.r10.s64 + -22792;
	// rlwinm r8,r9,2,0,29
	ctx.r8.u64 = __builtin_rotateleft64(ctx.r9.u32 | (ctx.r9.u64 << 32), 2) & 0xFFFFFFFC;
	// lwzx r30,r8,r10
	ctx.r30.u64 = REX_LOAD_U32(ctx.r8.u32 + ctx.r10.u32);
	// b 0x82600a00
	goto loc_82600A00;
loc_826009F0:
	// lis r10,-32061
	ctx.r10.s64 = -2101149696;
	// rlwinm r7,r11,2,0,29
	ctx.r7.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 2) & 0xFFFFFFFC;
	// addi r10,r10,-22792
	ctx.r10.s64 = ctx.r10.s64 + -22792;
	// lwzx r30,r7,r10
	ctx.r30.u64 = REX_LOAD_U32(ctx.r7.u32 + ctx.r10.u32);
loc_82600A00:
	// li r3,8
	ctx.r3.s64 = 8;
	// bl 0x825eda28
	ctx.lr = 0x82600A08;
	sub_825EDA28(ctx, base);
	// cmpwi cr6,r3,0
	ctx.cr6.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// beq cr6,0x82600a28
	if (ctx.cr6.eq) goto loc_82600A28;
	// lis r11,-32021
	ctx.r11.s64 = -2098528256;
	// lfs f1,456(r30)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r30.u32 + 456);
	ctx.f1.f64 = f64(temp.f32);
	// addi r3,r11,-6704
	ctx.r3.s64 = ctx.r11.s64 + -6704;
	// bl 0x825f5b40
	ctx.lr = 0x82600A20;
	sub_825F5B40(ctx, base);
	// lwz r31,8(r25)
	ctx.r31.u64 = REX_LOAD_U32(ctx.r25.u32 + 8);
	// lwz r27,0(r25)
	ctx.r27.u64 = REX_LOAD_U32(ctx.r25.u32 + 0);
loc_82600A28:
	// lwz r10,4(r25)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r25.u32 + 4);
	// addi r11,r31,15
	ctx.r11.s64 = ctx.r31.s64 + 15;
	// add r6,r27,r10
	ctx.r6.u64 = ctx.r27.u64 + ctx.r10.u64;
	// lwz r10,12(r25)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r25.u32 + 12);
	// addi r28,r10,16
	ctx.r28.s64 = ctx.r10.s64 + 16;
	// cmplw cr6,r11,r6
	ctx.cr6.Compare<u32>(ctx.r11.u32, ctx.r6.u32, ctx.xer);
	// stw r28,12(r25)
	REX_STORE_U32(ctx.r25.u32 + 12, ctx.r28.u32);
	// bge cr6,0x82600a54
	if (!ctx.cr6.lt) goto loc_82600A54;
	// cmplw cr6,r11,r27
	ctx.cr6.Compare<u32>(ctx.r11.u32, ctx.r27.u32, ctx.xer);
	// mr r11,r14
	ctx.r11.u64 = ctx.r14.u64;
	// bge cr6,0x82600a58
	if (!ctx.cr6.lt) goto loc_82600A58;
loc_82600A54:
	// mr r11,r20
	ctx.r11.u64 = ctx.r20.u64;
loc_82600A58:
	// clrlwi r4,r11,24
	ctx.r4.u64 = ctx.r11.u32 & 0xFF;
	// li r26,-100
	ctx.r26.s64 = -100;
	// cmplwi cr6,r4,0
	ctx.cr6.Compare<u32>(ctx.r4.u32, 0, ctx.xer);
	// beq cr6,0x82600b04
	if (ctx.cr6.eq) goto loc_82600B04;
	// mr r11,r31
	ctx.r11.u64 = ctx.r31.u64;
	// addi r31,r31,16
	ctx.r31.s64 = ctx.r31.s64 + 16;
	// cmplwi cr6,r11,0
	ctx.cr6.Compare<u32>(ctx.r11.u32, 0, ctx.xer);
	// stw r31,8(r25)
	REX_STORE_U32(ctx.r25.u32 + 8, ctx.r31.u32);
	// beq cr6,0x82600b04
	if (ctx.cr6.eq) goto loc_82600B04;
	// lwz r10,92(r25)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r25.u32 + 92);
	// lwz r3,84(r25)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r25.u32 + 84);
	// addi r10,r10,1
	ctx.r10.s64 = ctx.r10.s64 + 1;
	// rlwinm r9,r3,2,0,29
	ctx.r9.u64 = __builtin_rotateleft64(ctx.r3.u32 | (ctx.r3.u64 << 32), 2) & 0xFFFFFFFC;
	// stw r10,92(r25)
	REX_STORE_U32(ctx.r25.u32 + 92, ctx.r10.u32);
	// lwz r29,80(r25)
	ctx.r29.u64 = REX_LOAD_U32(ctx.r25.u32 + 80);
	// lwz r30,88(r25)
	ctx.r30.u64 = REX_LOAD_U32(ctx.r25.u32 + 88);
	// add r9,r9,r29
	ctx.r9.u64 = ctx.r9.u64 + ctx.r29.u64;
	// cmplw cr6,r30,r9
	ctx.cr6.Compare<u32>(ctx.r30.u32, ctx.r9.u32, ctx.xer);
	// bge cr6,0x82600ab0
	if (!ctx.cr6.lt) goto loc_82600AB0;
	// cmplw cr6,r30,r29
	ctx.cr6.Compare<u32>(ctx.r30.u32, ctx.r29.u32, ctx.xer);
	// mr r10,r14
	ctx.r10.u64 = ctx.r14.u64;
	// bge cr6,0x82600ab4
	if (!ctx.cr6.lt) goto loc_82600AB4;
loc_82600AB0:
	// mr r10,r20
	ctx.r10.u64 = ctx.r20.u64;
loc_82600AB4:
	// clrlwi r7,r10,24
	ctx.r7.u64 = ctx.r10.u32 & 0xFF;
	// cmplwi cr6,r7,0
	ctx.cr6.Compare<u32>(ctx.r7.u32, 0, ctx.xer);
	// beq cr6,0x82600bf0
	if (ctx.cr6.eq) goto loc_82600BF0;
	// mr r9,r30
	ctx.r9.u64 = ctx.r30.u64;
	// addi r30,r30,4
	ctx.r30.s64 = ctx.r30.s64 + 4;
	// cmplwi cr6,r9,0
	ctx.cr6.Compare<u32>(ctx.r9.u32, 0, ctx.xer);
	// stw r30,88(r25)
	REX_STORE_U32(ctx.r25.u32 + 88, ctx.r30.u32);
	// beq cr6,0x82600bf0
	if (ctx.cr6.eq) goto loc_82600BF0;
	// lis r10,-32160
	ctx.r10.s64 = -2107637760;
	// stw r11,0(r9)
	REX_STORE_U32(ctx.r9.u32 + 0, ctx.r11.u32);
	// addi r5,r1,96
	ctx.r5.s64 = ctx.r1.s64 + 96;
	// sth r23,12(r11)
	REX_STORE_U16(ctx.r11.u32 + 12, ctx.r23.u16);
	// addi r6,r10,-30944
	ctx.r6.s64 = ctx.r10.s64 + -30944;
	// sth r20,14(r11)
	REX_STORE_U16(ctx.r11.u32 + 14, ctx.r20.u16);
	// stw r26,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r26.u32);
	// stw r5,8(r11)
	REX_STORE_U32(ctx.r11.u32 + 8, ctx.r5.u32);
	// stw r6,4(r11)
	REX_STORE_U32(ctx.r11.u32 + 4, ctx.r6.u32);
	// lwz r28,12(r25)
	ctx.r28.u64 = REX_LOAD_U32(ctx.r25.u32 + 12);
	// lwz r31,8(r25)
	ctx.r31.u64 = REX_LOAD_U32(ctx.r25.u32 + 8);
	// lwz r27,0(r25)
	ctx.r27.u64 = REX_LOAD_U32(ctx.r25.u32 + 0);
loc_82600B04:
	// lwz r29,80(r25)
	ctx.r29.u64 = REX_LOAD_U32(ctx.r25.u32 + 80);
	// lwz r30,88(r25)
	ctx.r30.u64 = REX_LOAD_U32(ctx.r25.u32 + 88);
loc_82600B0C:
	// li r3,57
	ctx.r3.s64 = 57;
	// bl 0x825eda28
	ctx.lr = 0x82600B14;
	sub_825EDA28(ctx, base);
	// cmpwi cr6,r3,0
	ctx.cr6.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// bne cr6,0x82600b2c
	if (!ctx.cr6.eq) goto loc_82600B2C;
	// li r3,58
	ctx.r3.s64 = 58;
	// bl 0x825eda28
	ctx.lr = 0x82600B24;
	sub_825EDA28(ctx, base);
	// cmpwi cr6,r3,0
	ctx.cr6.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// beq cr6,0x82600c20
	if (ctx.cr6.eq) goto loc_82600C20;
loc_82600B2C:
	// lwz r10,4(r25)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r25.u32 + 4);
	// addi r11,r31,15
	ctx.r11.s64 = ctx.r31.s64 + 15;
	// add r4,r27,r10
	ctx.r4.u64 = ctx.r27.u64 + ctx.r10.u64;
	// addi r10,r28,16
	ctx.r10.s64 = ctx.r28.s64 + 16;
	// cmplw cr6,r11,r4
	ctx.cr6.Compare<u32>(ctx.r11.u32, ctx.r4.u32, ctx.xer);
	// stw r10,12(r25)
	REX_STORE_U32(ctx.r25.u32 + 12, ctx.r10.u32);
	// bge cr6,0x82600b54
	if (!ctx.cr6.lt) goto loc_82600B54;
	// cmplw cr6,r11,r27
	ctx.cr6.Compare<u32>(ctx.r11.u32, ctx.r27.u32, ctx.xer);
	// mr r11,r14
	ctx.r11.u64 = ctx.r14.u64;
	// bge cr6,0x82600b58
	if (!ctx.cr6.lt) goto loc_82600B58;
loc_82600B54:
	// mr r11,r20
	ctx.r11.u64 = ctx.r20.u64;
loc_82600B58:
	// clrlwi r11,r11,24
	ctx.r11.u64 = ctx.r11.u32 & 0xFF;
	// cmplwi cr6,r11,0
	ctx.cr6.Compare<u32>(ctx.r11.u32, 0, ctx.xer);
	// beq cr6,0x82600c20
	if (ctx.cr6.eq) goto loc_82600C20;
	// addi r8,r31,16
	ctx.r8.s64 = ctx.r31.s64 + 16;
	// mr r11,r31
	ctx.r11.u64 = ctx.r31.u64;
	// cmplwi cr6,r11,0
	ctx.cr6.Compare<u32>(ctx.r11.u32, 0, ctx.xer);
	// stw r8,8(r25)
	REX_STORE_U32(ctx.r25.u32 + 8, ctx.r8.u32);
	// beq cr6,0x82600c20
	if (ctx.cr6.eq) goto loc_82600C20;
	// lwz r10,84(r25)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r25.u32 + 84);
	// rlwinm r9,r10,2,0,29
	ctx.r9.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 2) & 0xFFFFFFFC;
	// lwz r10,92(r25)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r25.u32 + 92);
	// addi r10,r10,1
	ctx.r10.s64 = ctx.r10.s64 + 1;
	// add r9,r9,r29
	ctx.r9.u64 = ctx.r9.u64 + ctx.r29.u64;
	// cmplw cr6,r30,r9
	ctx.cr6.Compare<u32>(ctx.r30.u32, ctx.r9.u32, ctx.xer);
	// stw r10,92(r25)
	REX_STORE_U32(ctx.r25.u32 + 92, ctx.r10.u32);
	// bge cr6,0x82600ba4
	if (!ctx.cr6.lt) goto loc_82600BA4;
	// cmplw cr6,r30,r29
	ctx.cr6.Compare<u32>(ctx.r30.u32, ctx.r29.u32, ctx.xer);
	// mr r10,r14
	ctx.r10.u64 = ctx.r14.u64;
	// bge cr6,0x82600ba8
	if (!ctx.cr6.lt) goto loc_82600BA8;
loc_82600BA4:
	// mr r10,r20
	ctx.r10.u64 = ctx.r20.u64;
loc_82600BA8:
	// clrlwi r6,r10,24
	ctx.r6.u64 = ctx.r10.u32 & 0xFF;
	// cmplwi cr6,r6,0
	ctx.cr6.Compare<u32>(ctx.r6.u32, 0, ctx.xer);
	// beq cr6,0x82600c0c
	if (ctx.cr6.eq) goto loc_82600C0C;
	// addi r9,r30,4
	ctx.r9.s64 = ctx.r30.s64 + 4;
	// mr r10,r30
	ctx.r10.u64 = ctx.r30.u64;
	// cmplwi cr6,r10,0
	ctx.cr6.Compare<u32>(ctx.r10.u32, 0, ctx.xer);
	// stw r9,88(r25)
	REX_STORE_U32(ctx.r25.u32 + 88, ctx.r9.u32);
	// beq cr6,0x82600c0c
	if (ctx.cr6.eq) goto loc_82600C0C;
	// lis r9,-32160
	ctx.r9.s64 = -2107637760;
	// stw r11,0(r10)
	REX_STORE_U32(ctx.r10.u32 + 0, ctx.r11.u32);
	// addi r4,r1,96
	ctx.r4.s64 = ctx.r1.s64 + 96;
	// sth r23,12(r11)
	REX_STORE_U16(ctx.r11.u32 + 12, ctx.r23.u16);
	// addi r5,r9,28712
	ctx.r5.s64 = ctx.r9.s64 + 28712;
	// sth r20,14(r11)
	REX_STORE_U16(ctx.r11.u32 + 14, ctx.r20.u16);
	// stw r26,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r26.u32);
	// stw r4,8(r11)
	REX_STORE_U32(ctx.r11.u32 + 8, ctx.r4.u32);
	// stw r5,4(r11)
	REX_STORE_U32(ctx.r11.u32 + 4, ctx.r5.u32);
	// b 0x82600c20
	goto loc_82600C20;
loc_82600BF0:
	// addi r11,r31,-16
	ctx.r11.s64 = ctx.r31.s64 + -16;
	// cmplw cr6,r11,r27
	ctx.cr6.Compare<u32>(ctx.r11.u32, ctx.r27.u32, ctx.xer);
	// bge cr6,0x82600c00
	if (!ctx.cr6.lt) goto loc_82600C00;
	// mr r11,r27
	ctx.r11.u64 = ctx.r27.u64;
loc_82600C00:
	// mr r31,r11
	ctx.r31.u64 = ctx.r11.u64;
	// stw r31,8(r25)
	REX_STORE_U32(ctx.r25.u32 + 8, ctx.r31.u32);
	// b 0x82600b0c
	goto loc_82600B0C;
loc_82600C0C:
	// addi r11,r8,-16
	ctx.r11.s64 = ctx.r8.s64 + -16;
	// cmplw cr6,r11,r27
	ctx.cr6.Compare<u32>(ctx.r11.u32, ctx.r27.u32, ctx.xer);
	// bge cr6,0x82600c1c
	if (!ctx.cr6.lt) goto loc_82600C1C;
	// mr r11,r27
	ctx.r11.u64 = ctx.r27.u64;
loc_82600C1C:
	// stw r11,8(r25)
	REX_STORE_U32(ctx.r25.u32 + 8, ctx.r11.u32);
loc_82600C20:
	// lwz r11,36(r24)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r24.u32 + 36);
	// lis r10,-31930
	ctx.r10.s64 = -2092564480;
	// rlwinm r9,r11,1,0,30
	ctx.r9.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 1) & 0xFFFFFFFE;
	// addi r10,r10,17296
	ctx.r10.s64 = ctx.r10.s64 + 17296;
	// add r3,r11,r9
	ctx.r3.u64 = ctx.r11.u64 + ctx.r9.u64;
	// rlwinm r11,r3,3,0,28
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r3.u32 | (ctx.r3.u64 << 32), 3) & 0xFFFFFFF8;
	// add r3,r11,r10
	ctx.r3.u64 = ctx.r11.u64 + ctx.r10.u64;
	// bl 0x825f9228
	ctx.lr = 0x82600C40;
	sub_825F9228(ctx, base);
	// lwz r9,96(r1)
	ctx.r9.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 96);
	// lbz r11,0(r18)
	ctx.r11.u64 = REX_LOAD_U8(ctx.r18.u32 + 0);
	// lis r10,-31974
	ctx.r10.s64 = -2095448064;
	// add r8,r3,r9
	ctx.r8.u64 = ctx.r3.u64 + ctx.r9.u64;
	// cmplwi cr6,r11,1
	ctx.cr6.Compare<u32>(ctx.r11.u32, 1, ctx.xer);
	// addi r26,r10,27516
	ctx.r26.s64 = ctx.r10.s64 + 27516;
	// stw r8,96(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 96, ctx.r8.u32);
	// beq cr6,0x82600c94
	if (ctx.cr6.eq) goto loc_82600C94;
	// mr r31,r20
	ctx.r31.u64 = ctx.r20.u64;
	// lis r30,-31977
	ctx.r30.s64 = -2095644672;
loc_82600C68:
	// lwz r11,1004(r30)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 1004);
	// lwz r4,0(r26)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r26.u32 + 0);
	// add r3,r31,r11
	ctx.r3.u64 = ctx.r31.u64 + ctx.r11.u64;
	// lwz r7,0(r3)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r3.u32 + 0);
	// lwz r6,28(r7)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r7.u32 + 28);
	// mtctr r6
	ctx.ctr.u64 = ctx.r6.u64;
	// bctrl 
	ctx.lr = 0x82600C84;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// addi r31,r31,104
	ctx.r31.s64 = ctx.r31.s64 + 104;
	// cmplwi cr6,r31,312
	ctx.cr6.Compare<u32>(ctx.r31.u32, 312, ctx.xer);
	// blt cr6,0x82600c68
	if (ctx.cr6.lt) goto loc_82600C68;
	// lbz r11,0(r18)
	ctx.r11.u64 = REX_LOAD_U8(ctx.r18.u32 + 0);
loc_82600C94:
	// lhz r5,6(r18)
	ctx.r5.u64 = REX_LOAD_U16(ctx.r18.u32 + 6);
	// cmplwi cr6,r5,29
	ctx.cr6.Compare<u32>(ctx.r5.u32, 29, ctx.xer);
	// bne cr6,0x82600cac
	if (!ctx.cr6.eq) goto loc_82600CAC;
	// clrlwi r4,r11,24
	ctx.r4.u64 = ctx.r11.u32 & 0xFF;
	// cmplwi cr6,r4,1
	ctx.cr6.Compare<u32>(ctx.r4.u32, 1, ctx.xer);
	// beq cr6,0x82600cb0
	if (ctx.cr6.eq) goto loc_82600CB0;
loc_82600CAC:
	// bl 0x82606440
	ctx.lr = 0x82600CB0;
	sub_82606440(ctx, base);
loc_82600CB0:
	// li r28,16
	ctx.r28.s64 = 16;
	// lbz r3,14113(r22)
	ctx.r3.u64 = REX_LOAD_U8(ctx.r22.u32 + 14113);
	// mr r4,r14
	ctx.r4.u64 = ctx.r14.u64;
	// mr r11,r28
	ctx.r11.u64 = ctx.r28.u64;
	// sth r11,14092(r22)
	REX_STORE_U16(ctx.r22.u32 + 14092, ctx.r11.u16);
	// ori r11,r3,1
	ctx.r11.u64 = ctx.r3.u64 | 1;
	// clrlwi r10,r11,31
	ctx.r10.u64 = ctx.r11.u32 & 0x1;
	// cmplwi cr6,r10,0
	ctx.cr6.Compare<u32>(ctx.r10.u32, 0, ctx.xer);
	// stb r11,14113(r22)
	REX_STORE_U8(ctx.r22.u32 + 14113, ctx.r11.u8);
	// mr r11,r20
	ctx.r11.u64 = ctx.r20.u64;
	// stw r11,14096(r22)
	REX_STORE_U32(ctx.r22.u32 + 14096, ctx.r11.u32);
	// bne cr6,0x82600ce4
	if (!ctx.cr6.eq) goto loc_82600CE4;
	// mr r4,r20
	ctx.r4.u64 = ctx.r20.u64;
loc_82600CE4:
	// li r5,-1
	ctx.r5.s64 = -1;
	// addi r3,r22,14080
	ctx.r3.s64 = ctx.r22.s64 + 14080;
	// bl 0x8254d740
	ctx.lr = 0x82600CF0;
	sub_8254D740(ctx, base);
	// li r5,0
	ctx.r5.s64 = 0;
	// addi r3,r22,14080
	ctx.r3.s64 = ctx.r22.s64 + 14080;
	// fmr f1,f30
	ctx.fpscr.DisableFlushMode();
	ctx.f1.f64 = ctx.f30.f64;
	// bl 0x8254c9c0
	ctx.lr = 0x82600D00;
	sub_8254C9C0(ctx, base);
	// lwz r9,96(r1)
	ctx.r9.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 96);
	// mr r11,r3
	ctx.r11.u64 = ctx.r3.u64;
	// li r3,34
	ctx.r3.s64 = 34;
	// add r8,r11,r9
	ctx.r8.u64 = ctx.r11.u64 + ctx.r9.u64;
	// stw r8,96(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 96, ctx.r8.u32);
	// bl 0x825eda28
	ctx.lr = 0x82600D18;
	sub_825EDA28(ctx, base);
	// cmpwi cr6,r3,0
	ctx.cr6.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// beq cr6,0x82601154
	if (ctx.cr6.eq) goto loc_82601154;
	// li r4,0
	ctx.r4.s64 = 0;
	// li r3,3
	ctx.r3.s64 = 3;
	// bl 0x8234ad68
	ctx.lr = 0x82600D2C;
	sub_8234AD68(ctx, base);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// addi r7,r1,380
	ctx.r7.s64 = ctx.r1.s64 + 380;
	// stfs f31,364(r1)
	ctx.fpscr.DisableFlushMode();
	temp.f32 = f32(ctx.f31.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 364, temp.u32);
	// addi r6,r1,372
	ctx.r6.s64 = ctx.r1.s64 + 372;
	// fmr f29,f31
	ctx.f29.f64 = ctx.f31.f64;
	// addi r5,r1,460
	ctx.r5.s64 = ctx.r1.s64 + 460;
	// addi r4,r1,364
	ctx.r4.s64 = ctx.r1.s64 + 364;
	// lfs f0,-6584(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -6584);
	ctx.f0.f64 = f64(temp.f32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// stfs f0,460(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 460, temp.u32);
	// addi r10,r1,504
	ctx.r10.s64 = ctx.r1.s64 + 504;
	// addi r9,r1,528
	ctx.r9.s64 = ctx.r1.s64 + 528;
	// addi r8,r1,532
	ctx.r8.s64 = ctx.r1.s64 + 532;
	// addi r30,r1,388
	ctx.r30.s64 = ctx.r1.s64 + 388;
	// lfs f0,-9016(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -9016);
	ctx.f0.f64 = f64(temp.f32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// stfs f0,372(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 372, temp.u32);
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// cmplwi cr6,r31,0
	ctx.cr6.Compare<u32>(ctx.r31.u32, 0, ctx.xer);
	// lfs f13,-6588(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -6588);
	ctx.f13.f64 = f64(temp.f32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// stfs f13,380(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 380, temp.u32);
	// lvlx v0,0,r7
	temp.u32 = ctx.r7.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v10,0,r6
	temp.u32 = ctx.r6.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v10.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v13,0,r5
	temp.u32 = ctx.r5.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v0,v10,4,3
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v10.f32), 57), 4));
	// lfs f13,-6592(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -6592);
	ctx.f13.f64 = f64(temp.f32);
	// lis r11,-32232
	ctx.r11.s64 = -2112356352;
	// lvlx v9,0,r4
	temp.u32 = ctx.r4.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v9.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// stfs f13,532(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 532, temp.u32);
	// vrlimi128 v13,v9,4,3
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v9.f32), 57), 4));
	// stfs f31,388(r1)
	temp.f32 = f32(ctx.f31.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 388, temp.u32);
	// stfs f0,504(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 504, temp.u32);
	// lfs f13,31236(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 31236);
	ctx.f13.f64 = f64(temp.f32);
	// stfs f13,528(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 528, temp.u32);
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// lvlx v12,0,r10
	temp.u32 = ctx.r10.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v8,0,r9
	temp.u32 = ctx.r9.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v8.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v11,0,r8
	temp.u32 = ctx.r8.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v12,v8,4,3
	simde_mm_store_ps(ctx.v12.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v8.f32), 57), 4));
	// lvlx v7,0,r30
	temp.u32 = ctx.r30.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v7.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vor128 v127,v0,v0
	simde_mm_store_si128((simde__m128i*)ctx.v127.u8, simde_mm_load_si128((simde__m128i*)ctx.v0.u8));
	// vrlimi128 v11,v7,4,3
	simde_mm_store_ps(ctx.v11.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v11.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v7.f32), 57), 4));
	// vrlimi128 v12,v11,3,2
	simde_mm_store_ps(ctx.v12.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v11.f32), 78), 3));
	// vor128 v126,v12,v12
	simde_mm_store_si128((simde__m128i*)ctx.v126.u8, simde_mm_load_si128((simde__m128i*)ctx.v12.u8));
	// beq cr6,0x82600e8c
	if (ctx.cr6.eq) goto loc_82600E8C;
	// lwz r11,27280(r22)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r22.u32 + 27280);
	// addi r3,r22,27280
	ctx.r3.s64 = ctx.r22.s64 + 27280;
	// lwz r7,4(r11)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r11.u32 + 4);
	// mr r11,r17
	ctx.r11.u64 = ctx.r17.u64;
	// sth r11,27292(r22)
	REX_STORE_U16(ctx.r22.u32 + 27292, ctx.r11.u16);
	// mr r11,r20
	ctx.r11.u64 = ctx.r20.u64;
	// stw r11,27296(r22)
	REX_STORE_U32(ctx.r22.u32 + 27296, ctx.r11.u32);
	// mtctr r7
	ctx.ctr.u64 = ctx.r7.u64;
	// bctrl 
	ctx.lr = 0x82600E08;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// lhz r11,27310(r22)
	ctx.r11.u64 = REX_LOAD_U16(ctx.r22.u32 + 27310);
	// addi r9,r1,128
	ctx.r9.s64 = ctx.r1.s64 + 128;
	// extsh r4,r11
	ctx.r4.s64 = ctx.r11.s16;
	// mr r10,r31
	ctx.r10.u64 = ctx.r31.u64;
	// li r11,8
	ctx.r11.s64 = 8;
	// mtctr r11
	ctx.ctr.u64 = ctx.r11.u64;
loc_82600E20:
	// ld r6,0(r10)
	ctx.r6.u64 = REX_LOAD_U64(ctx.r10.u32 + 0);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// std r6,0(r9)
	REX_STORE_U64(ctx.r9.u32 + 0, ctx.r6.u64);
	// addi r9,r9,8
	ctx.r9.s64 = ctx.r9.s64 + 8;
	// bdnz 0x82600e20
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_82600E20;
	// lwz r11,0(r3)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32 + 0);
	// addi r3,r11,80
	ctx.r3.s64 = ctx.r11.s64 + 80;
	// bl 0x8277f4c0
	ctx.lr = 0x82600E40;
	sub_8277F4C0(ctx, base);
	// li r4,0
	ctx.r4.s64 = 0;
	// bl 0x8277f988
	ctx.lr = 0x82600E48;
	sub_8277F988(ctx, base);
	// addi r11,r1,128
	ctx.r11.s64 = ctx.r1.s64 + 128;
	// mr r10,r3
	ctx.r10.u64 = ctx.r3.u64;
	// stb r20,128(r3)
	REX_STORE_U8(ctx.r3.u32 + 128, ctx.r20.u8);
	// li r9,8
	ctx.r9.s64 = 8;
	// mtctr r9
	ctx.ctr.u64 = ctx.r9.u64;
loc_82600E5C:
	// ld r5,0(r11)
	ctx.r5.u64 = REX_LOAD_U64(ctx.r11.u32 + 0);
	// addi r11,r11,8
	ctx.r11.s64 = ctx.r11.s64 + 8;
	// std r5,0(r10)
	REX_STORE_U64(ctx.r10.u32 + 0, ctx.r5.u64);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// bdnz 0x82600e5c
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_82600E5C;
	// li r5,0
	ctx.r5.s64 = 0;
	// fmr f1,f30
	ctx.fpscr.DisableFlushMode();
	ctx.f1.f64 = ctx.f30.f64;
	// addi r3,r22,27280
	ctx.r3.s64 = ctx.r22.s64 + 27280;
	// bl 0x8254c9c0
	ctx.lr = 0x82600E80;
	sub_8254C9C0(ctx, base);
	// lwz r4,96(r1)
	ctx.r4.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 96);
	// add r3,r3,r4
	ctx.r3.u64 = ctx.r3.u64 + ctx.r4.u64;
	// stw r3,96(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 96, ctx.r3.u32);
loc_82600E8C:
	// li r4,1
	ctx.r4.s64 = 1;
	// li r3,3
	ctx.r3.s64 = 3;
	// bl 0x8234ad68
	ctx.lr = 0x82600E98;
	sub_8234AD68(ctx, base);
	// cmplwi cr6,r3,0
	ctx.cr6.Compare<u32>(ctx.r3.u32, 0, ctx.xer);
	// beq cr6,0x82601154
	if (ctx.cr6.eq) goto loc_82601154;
	// mr r11,r17
	ctx.r11.u64 = ctx.r17.u64;
	// addi r10,r1,1728
	ctx.r10.s64 = ctx.r1.s64 + 1728;
	// li r9,8
	ctx.r9.s64 = 8;
	// sth r11,27252(r22)
	REX_STORE_U16(ctx.r22.u32 + 27252, ctx.r11.u16);
	// mr r11,r20
	ctx.r11.u64 = ctx.r20.u64;
	// stw r11,27256(r22)
	REX_STORE_U32(ctx.r22.u32 + 27256, ctx.r11.u32);
	// mr r11,r3
	ctx.r11.u64 = ctx.r3.u64;
	// mtctr r9
	ctx.ctr.u64 = ctx.r9.u64;
loc_82600EC0:
	// ld r9,0(r11)
	ctx.r9.u64 = REX_LOAD_U64(ctx.r11.u32 + 0);
	// addi r11,r11,8
	ctx.r11.s64 = ctx.r11.s64 + 8;
	// std r9,0(r10)
	REX_STORE_U64(ctx.r10.u32 + 0, ctx.r9.u64);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// bdnz 0x82600ec0
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_82600EC0;
	// lwz r11,16(r18)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r18.u32 + 16);
	// cmpwi cr6,r11,585
	ctx.cr6.Compare<i32>(ctx.r11.s32, 585, ctx.xer);
	// blt cr6,0x82600f24
	if (ctx.cr6.lt) goto loc_82600F24;
	// addi r8,r11,-585
	ctx.r8.s64 = ctx.r11.s64 + -585;
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// extsw r7,r8
	ctx.r7.s64 = ctx.r8.s32;
	// lfd f13,-14904(r10)
	ctx.f13.u64 = REX_LOAD_U64(ctx.r10.u32 + -14904);
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// std r7,272(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 272, ctx.r7.u64);
	// lfd f12,-14936(r10)
	ctx.f12.u64 = REX_LOAD_U64(ctx.r10.u32 + -14936);
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// lfd f0,272(r1)
	ctx.f0.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + 272);
	// fcfid f11,f0
	ctx.fpscr.DisableFlushMode();
	ctx.f11.f64 = f64(ctx.f0.s64);
	// lfs f0,-6596(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -6596);
	ctx.f0.f64 = f64(temp.f32);
	// frsp f10,f11
	ctx.f10.f64 = f64(f32(ctx.f11.f64));
	// fmuls f0,f10,f0
	ctx.f0.f64 = f64(f32(ctx.f10.f64 * ctx.f0.f64));
	// fsubs f9,f30,f0
	ctx.f9.f64 = f64(f32(ctx.f30.f64 - ctx.f0.f64));
	// fsel f0,f9,f0,f13
	ctx.f0.f64 = ctx.f9.f64 >= 0.0 ? ctx.f0.f64 : ctx.f13.f64;
	// fneg f8,f0
	ctx.f8.u64 = ctx.f0.u64 ^ 0x8000000000000000;
	// fsel f29,f8,f12,f0
	ctx.f29.f64 = ctx.f8.f64 >= 0.0 ? ctx.f12.f64 : ctx.f0.f64;
loc_82600F24:
	// cmpwi cr6,r11,661
	ctx.cr6.Compare<i32>(ctx.r11.s32, 661, ctx.xer);
	// bgt cr6,0x826010e0
	if (ctx.cr6.gt) goto loc_826010E0;
	// addi r6,r1,296
	ctx.r6.s64 = ctx.r1.s64 + 296;
	// vspltisw v0,0
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_set1_epi32(int(0x0)));
	// addi r5,r1,480
	ctx.r5.s64 = ctx.r1.s64 + 480;
	// stfs f29,296(r1)
	ctx.fpscr.DisableFlushMode();
	temp.f32 = f32(ctx.f29.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 296, temp.u32);
	// addi r4,r1,592
	ctx.r4.s64 = ctx.r1.s64 + 592;
	// fsubs f7,f30,f29
	ctx.f7.f64 = f64(f32(ctx.f30.f64 - ctx.f29.f64));
	// addi r10,r1,2304
	ctx.r10.s64 = ctx.r1.s64 + 2304;
	// addi r11,r1,544
	ctx.r11.s64 = ctx.r1.s64 + 544;
	// lvlx v13,0,r6
	temp.u32 = ctx.r6.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// li r9,8
	ctx.r9.s64 = 8;
	// stfs f7,480(r1)
	temp.f32 = f32(ctx.f7.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 480, temp.u32);
	// vspltw v13,v13,0
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), 0xFF));
	// lvlx v12,0,r5
	temp.u32 = ctx.r5.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// stvx v0,r0,r4
	ea = (ctx.r4.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vupkd3d128 v0,v0,4
	vTemp.s32[3] = ctx.v0.s16[1] == -32768 ? 0x7FC00000 : 0x40400000 + ctx.v0.s16[1];
	vTemp.s32[2] = ctx.v0.s16[0] == -32768 ? 0x7FC00000 : 0x40400000 + ctx.v0.s16[0];
	vTemp.f32[1] = 0.0f;
	vTemp.f32[0] = 1.0f;
	ctx.v0 = vTemp;
	// vspltw v12,v12,0
	simde_mm_store_si128((simde__m128i*)ctx.v12.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v12.u32), 0xFF));
	// addi r8,r1,592
	ctx.r8.s64 = ctx.r1.s64 + 592;
	// vmulfp128 v13,v126,v13
	ctx.fpscr.SetFlushMode(ctx.vscr.nj);
	simde_mm_store_ps(ctx.v13.f32, simde_mm_mul_ps(simde_mm_load_ps(ctx.v126.f32), simde_mm_load_ps(ctx.v13.f32)));
	// vpermwi128 v11,v0,234
	simde_mm_store_si128((simde__m128i*)ctx.v11.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), 0x15));
	// vmulfp128 v12,v127,v12
	simde_mm_store_ps(ctx.v12.f32, simde_mm_mul_ps(simde_mm_load_ps(ctx.v127.f32), simde_mm_load_ps(ctx.v12.f32)));
	// vpermwi128 v9,v0,186
	simde_mm_store_si128((simde__m128i*)ctx.v9.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), 0x45));
	// vpermwi128 v8,v0,174
	simde_mm_store_si128((simde__m128i*)ctx.v8.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), 0x51));
	// stvx v0,r0,r8
	ea = (ctx.r8.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r7,r1,544
	ctx.r7.s64 = ctx.r1.s64 + 544;
	// stvx v11,r0,r7
	ea = (ctx.r7.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v11.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r6,r1,560
	ctx.r6.s64 = ctx.r1.s64 + 560;
	// vaddfp v13,v12,v13
	simde_mm_store_ps(ctx.v13.f32, simde_mm_add_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_load_ps(ctx.v13.f32)));
	// stvx v9,r0,r6
	ea = (ctx.r6.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v9.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r5,r1,576
	ctx.r5.s64 = ctx.r1.s64 + 576;
	// stvx v8,r0,r5
	ea = (ctx.r5.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v8.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r4,r1,592
	ctx.r4.s64 = ctx.r1.s64 + 592;
	// vrlimi128 v0,v13,14,0
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 228), 14));
	// stvx v0,r0,r4
	ea = (ctx.r4.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// mtctr r9
	ctx.ctr.u64 = ctx.r9.u64;
loc_82600FB4:
	// ld r9,0(r11)
	ctx.r9.u64 = REX_LOAD_U64(ctx.r11.u32 + 0);
	// addi r11,r11,8
	ctx.r11.s64 = ctx.r11.s64 + 8;
	// std r9,0(r10)
	REX_STORE_U64(ctx.r10.u32 + 0, ctx.r9.u64);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// bdnz 0x82600fb4
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_82600FB4;
	// addi r10,r1,208
	ctx.r10.s64 = ctx.r1.s64 + 208;
	// mr r11,r3
	ctx.r11.u64 = ctx.r3.u64;
	// li r9,8
	ctx.r9.s64 = 8;
	// mtctr r9
	ctx.ctr.u64 = ctx.r9.u64;
loc_82600FD8:
	// ld r8,0(r11)
	ctx.r8.u64 = REX_LOAD_U64(ctx.r11.u32 + 0);
	// addi r11,r11,8
	ctx.r11.s64 = ctx.r11.s64 + 8;
	// std r8,0(r10)
	REX_STORE_U64(ctx.r10.u32 + 0, ctx.r8.u64);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// bdnz 0x82600fd8
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_82600FD8;
	// vmrghw v13,v11,v8
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v8.u32), simde_mm_load_si128((simde__m128i*)ctx.v11.u32)));
	// addi r7,r1,208
	ctx.r7.s64 = ctx.r1.s64 + 208;
	// vmrghw v12,v9,v0
	simde_mm_store_si128((simde__m128i*)ctx.v12.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), simde_mm_load_si128((simde__m128i*)ctx.v9.u32)));
	// addi r6,r1,224
	ctx.r6.s64 = ctx.r1.s64 + 224;
	// vmrglw v7,v9,v0
	simde_mm_store_si128((simde__m128i*)ctx.v7.u32, simde_mm_unpacklo_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), simde_mm_load_si128((simde__m128i*)ctx.v9.u32)));
	// addi r5,r1,240
	ctx.r5.s64 = ctx.r1.s64 + 240;
	// vmrglw v11,v11,v8
	simde_mm_store_si128((simde__m128i*)ctx.v11.u32, simde_mm_unpacklo_epi32(simde_mm_load_si128((simde__m128i*)ctx.v8.u32), simde_mm_load_si128((simde__m128i*)ctx.v11.u32)));
	// addi r4,r1,256
	ctx.r4.s64 = ctx.r1.s64 + 256;
	// addi r3,r1,1248
	ctx.r3.s64 = ctx.r1.s64 + 1248;
	// vmrghw v0,v13,v12
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v12.u32), simde_mm_load_si128((simde__m128i*)ctx.v13.u32)));
	// lvx128 v10,r0,r7
	ea = (ctx.r7.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v10.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vmrglw v13,v13,v12
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_unpacklo_epi32(simde_mm_load_si128((simde__m128i*)ctx.v12.u32), simde_mm_load_si128((simde__m128i*)ctx.v13.u32)));
	// lvx128 v9,r0,r6
	ea = (ctx.r6.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v9.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vmrghw v12,v11,v7
	simde_mm_store_si128((simde__m128i*)ctx.v12.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v7.u32), simde_mm_load_si128((simde__m128i*)ctx.v11.u32)));
	// lvx128 v8,r0,r5
	ea = (ctx.r5.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v8.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vmrglw v11,v11,v7
	simde_mm_store_si128((simde__m128i*)ctx.v11.u32, simde_mm_unpacklo_epi32(simde_mm_load_si128((simde__m128i*)ctx.v7.u32), simde_mm_load_si128((simde__m128i*)ctx.v11.u32)));
	// addi r10,r1,1728
	ctx.r10.s64 = ctx.r1.s64 + 1728;
	// vmsum4fp128 v7,v10,v0
	ctx.fpscr.SetFlushMode(ctx.vscr.nj);
	simde_mm_store_ps(ctx.v7.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v0.f32), ctx.vscr.nj));
	// addi r11,r1,1248
	ctx.r11.s64 = ctx.r1.s64 + 1248;
	// vmsum4fp128 v6,v10,v13
	simde_mm_store_ps(ctx.v6.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v13.f32), ctx.vscr.nj));
	// li r9,8
	ctx.r9.s64 = 8;
	// vmsum4fp128 v3,v10,v12
	simde_mm_store_ps(ctx.v3.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v12.f32), ctx.vscr.nj));
	// vmsum4fp128 v2,v10,v11
	simde_mm_store_ps(ctx.v2.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v11.f32), ctx.vscr.nj));
	// lvx128 v10,r0,r4
	ea = (ctx.r4.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v10.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vmsum4fp128 v4,v9,v13
	simde_mm_store_ps(ctx.v4.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v9.f32), simde_mm_load_ps(ctx.v13.f32), ctx.vscr.nj));
	// vmsum4fp128 v5,v9,v0
	simde_mm_store_ps(ctx.v5.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v9.f32), simde_mm_load_ps(ctx.v0.f32), ctx.vscr.nj));
	// vmsum4fp128 v1,v9,v12
	simde_mm_store_ps(ctx.v1.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v9.f32), simde_mm_load_ps(ctx.v12.f32), ctx.vscr.nj));
	// vmsum4fp128 v9,v9,v11
	simde_mm_store_ps(ctx.v9.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v9.f32), simde_mm_load_ps(ctx.v11.f32), ctx.vscr.nj));
	// vmsum4fp128 v30,v8,v12
	simde_mm_store_ps(ctx.v30.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v8.f32), simde_mm_load_ps(ctx.v12.f32), ctx.vscr.nj));
	// vmsum4fp128 v28,v10,v0
	simde_mm_store_ps(ctx.v28.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v0.f32), ctx.vscr.nj));
	// vmsum4fp128 v12,v10,v12
	simde_mm_store_ps(ctx.v12.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v12.f32), ctx.vscr.nj));
	// vmsum4fp128 v31,v8,v0
	simde_mm_store_ps(ctx.v31.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v8.f32), simde_mm_load_ps(ctx.v0.f32), ctx.vscr.nj));
	// vmsum4fp128 v29,v8,v13
	simde_mm_store_ps(ctx.v29.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v8.f32), simde_mm_load_ps(ctx.v13.f32), ctx.vscr.nj));
	// vmsum4fp128 v8,v8,v11
	simde_mm_store_ps(ctx.v8.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v8.f32), simde_mm_load_ps(ctx.v11.f32), ctx.vscr.nj));
	// vmsum4fp128 v27,v10,v13
	simde_mm_store_ps(ctx.v27.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v13.f32), ctx.vscr.nj));
	// vmsum4fp128 v26,v10,v11
	simde_mm_store_ps(ctx.v26.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v11.f32), ctx.vscr.nj));
	// vmrghw v0,v7,v3
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v3.u32), simde_mm_load_si128((simde__m128i*)ctx.v7.u32)));
	// vmrghw v13,v6,v2
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v2.u32), simde_mm_load_si128((simde__m128i*)ctx.v6.u32)));
	// vmrghw v11,v5,v1
	simde_mm_store_si128((simde__m128i*)ctx.v11.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v1.u32), simde_mm_load_si128((simde__m128i*)ctx.v5.u32)));
	// vmrghw v13,v0,v13
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), simde_mm_load_si128((simde__m128i*)ctx.v0.u32)));
	// vmrghw v10,v4,v9
	simde_mm_store_si128((simde__m128i*)ctx.v10.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v9.u32), simde_mm_load_si128((simde__m128i*)ctx.v4.u32)));
	// vmrghw v0,v28,v12
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v12.u32), simde_mm_load_si128((simde__m128i*)ctx.v28.u32)));
	// vmrghw v9,v31,v30
	simde_mm_store_si128((simde__m128i*)ctx.v9.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v30.u32), simde_mm_load_si128((simde__m128i*)ctx.v31.u32)));
	// vmrghw v12,v11,v10
	simde_mm_store_si128((simde__m128i*)ctx.v12.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v10.u32), simde_mm_load_si128((simde__m128i*)ctx.v11.u32)));
	// vmrghw v8,v29,v8
	simde_mm_store_si128((simde__m128i*)ctx.v8.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v8.u32), simde_mm_load_si128((simde__m128i*)ctx.v29.u32)));
	// stvx v13,r0,r3
	ea = (ctx.r3.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v13.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r8,r1,1264
	ctx.r8.s64 = ctx.r1.s64 + 1264;
	// vmrghw v13,v27,v26
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v26.u32), simde_mm_load_si128((simde__m128i*)ctx.v27.u32)));
	// vmrghw v11,v9,v8
	simde_mm_store_si128((simde__m128i*)ctx.v11.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v8.u32), simde_mm_load_si128((simde__m128i*)ctx.v9.u32)));
	// stvx v12,r0,r8
	ea = (ctx.r8.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v12.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r7,r1,1280
	ctx.r7.s64 = ctx.r1.s64 + 1280;
	// vmrghw v10,v0,v13
	simde_mm_store_si128((simde__m128i*)ctx.v10.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), simde_mm_load_si128((simde__m128i*)ctx.v0.u32)));
	// stvx v11,r0,r7
	ea = (ctx.r7.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v11.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r6,r1,1296
	ctx.r6.s64 = ctx.r1.s64 + 1296;
	// stvx v10,r0,r6
	ea = (ctx.r6.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v10.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// mtctr r9
	ctx.ctr.u64 = ctx.r9.u64;
loc_826010CC:
	// ld r5,0(r11)
	ctx.r5.u64 = REX_LOAD_U64(ctx.r11.u32 + 0);
	// addi r11,r11,8
	ctx.r11.s64 = ctx.r11.s64 + 8;
	// std r5,0(r10)
	REX_STORE_U64(ctx.r10.u32 + 0, ctx.r5.u64);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// bdnz 0x826010cc
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_826010CC;
loc_826010E0:
	// lwz r11,27240(r22)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r22.u32 + 27240);
	// addi r3,r22,27240
	ctx.r3.s64 = ctx.r22.s64 + 27240;
	// lwz r4,4(r11)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r11.u32 + 4);
	// mtctr r4
	ctx.ctr.u64 = ctx.r4.u64;
	// bctrl 
	ctx.lr = 0x826010F4;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// lhz r11,27270(r22)
	ctx.r11.u64 = REX_LOAD_U16(ctx.r22.u32 + 27270);
	// extsh r4,r11
	ctx.r4.s64 = ctx.r11.s16;
	// lwz r11,0(r3)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32 + 0);
	// addi r3,r11,80
	ctx.r3.s64 = ctx.r11.s64 + 80;
	// bl 0x8277f4c0
	ctx.lr = 0x82601108;
	sub_8277F4C0(ctx, base);
	// li r4,0
	ctx.r4.s64 = 0;
	// bl 0x8277f988
	ctx.lr = 0x82601110;
	sub_8277F988(ctx, base);
	// addi r10,r1,1728
	ctx.r10.s64 = ctx.r1.s64 + 1728;
	// mr r9,r3
	ctx.r9.u64 = ctx.r3.u64;
	// stb r20,128(r3)
	REX_STORE_U8(ctx.r3.u32 + 128, ctx.r20.u8);
	// li r11,8
	ctx.r11.s64 = 8;
	// mtctr r11
	ctx.ctr.u64 = ctx.r11.u64;
loc_82601124:
	// ld r3,0(r10)
	ctx.r3.u64 = REX_LOAD_U64(ctx.r10.u32 + 0);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// std r3,0(r9)
	REX_STORE_U64(ctx.r9.u32 + 0, ctx.r3.u64);
	// addi r9,r9,8
	ctx.r9.s64 = ctx.r9.s64 + 8;
	// bdnz 0x82601124
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_82601124;
	// li r5,0
	ctx.r5.s64 = 0;
	// fmr f1,f30
	ctx.fpscr.DisableFlushMode();
	ctx.f1.f64 = ctx.f30.f64;
	// addi r3,r22,27240
	ctx.r3.s64 = ctx.r22.s64 + 27240;
	// bl 0x8254c9c0
	ctx.lr = 0x82601148;
	sub_8254C9C0(ctx, base);
	// lwz r11,96(r1)
	ctx.r11.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 96);
	// add r10,r3,r11
	ctx.r10.u64 = ctx.r3.u64 + ctx.r11.u64;
	// stw r10,96(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 96, ctx.r10.u32);
loc_82601154:
	// li r3,35
	ctx.r3.s64 = 35;
	// bl 0x825eda28
	ctx.lr = 0x8260115C;
	sub_825EDA28(ctx, base);
	// lis r11,-31984
	ctx.r11.s64 = -2096103424;
	// cmpwi cr6,r3,0
	ctx.cr6.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// addi r30,r11,7995
	ctx.r30.s64 = ctx.r11.s64 + 7995;
	// beq cr6,0x82601558
	if (ctx.cr6.eq) goto loc_82601558;
	// lwz r9,16(r18)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r18.u32 + 16);
	// cmpwi cr6,r9,881
	ctx.cr6.Compare<i32>(ctx.r9.s32, 881, ctx.xer);
	// blt cr6,0x82601558
	if (ctx.cr6.lt) goto loc_82601558;
	// lbz r8,0(r30)
	ctx.r8.u64 = REX_LOAD_U8(ctx.r30.u32 + 0);
	// cmplwi cr6,r8,0
	ctx.cr6.Compare<u32>(ctx.r8.u32, 0, ctx.xer);
	// bne cr6,0x826014bc
	if (!ctx.cr6.eq) goto loc_826014BC;
	// vspltisw v25,0
	simde_mm_store_si128((simde__m128i*)ctx.v25.u32, simde_mm_set1_epi32(int(0x0)));
	// addi r7,r24,288
	ctx.r7.s64 = ctx.r24.s64 + 288;
	// addi r6,r1,912
	ctx.r6.s64 = ctx.r1.s64 + 912;
	// addi r10,r1,1984
	ctx.r10.s64 = ctx.r1.s64 + 1984;
	// addi r11,r1,864
	ctx.r11.s64 = ctx.r1.s64 + 864;
	// vupkd3d128 v0,v25,4
	vTemp.s32[3] = ctx.v25.s16[1] == -32768 ? 0x7FC00000 : 0x40400000 + ctx.v25.s16[1];
	vTemp.s32[2] = ctx.v25.s16[0] == -32768 ? 0x7FC00000 : 0x40400000 + ctx.v25.s16[0];
	vTemp.f32[1] = 0.0f;
	vTemp.f32[0] = 1.0f;
	ctx.v0 = vTemp;
	// li r9,8
	ctx.r9.s64 = 8;
	// lvx128 v13,r0,r7
	ea = (ctx.r7.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// stvx v25,r0,r6
	ea = (ctx.r6.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v25.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r5,r1,912
	ctx.r5.s64 = ctx.r1.s64 + 912;
	// vpermwi128 v11,v0,234
	simde_mm_store_si128((simde__m128i*)ctx.v11.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), 0x15));
	// vpermwi128 v9,v0,186
	simde_mm_store_si128((simde__m128i*)ctx.v9.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), 0x45));
	// vpermwi128 v8,v0,174
	simde_mm_store_si128((simde__m128i*)ctx.v8.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), 0x51));
	// stvx v0,r0,r5
	ea = (ctx.r5.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r4,r1,864
	ctx.r4.s64 = ctx.r1.s64 + 864;
	// vrlimi128 v0,v13,14,0
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 228), 14));
	// stvx v11,r0,r4
	ea = (ctx.r4.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v11.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r3,r1,880
	ctx.r3.s64 = ctx.r1.s64 + 880;
	// stvx v9,r0,r3
	ea = (ctx.r3.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v9.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r8,r1,896
	ctx.r8.s64 = ctx.r1.s64 + 896;
	// stvx v8,r0,r8
	ea = (ctx.r8.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v8.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r6,r1,912
	ctx.r6.s64 = ctx.r1.s64 + 912;
	// stvx v0,r0,r6
	ea = (ctx.r6.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// mtctr r9
	ctx.ctr.u64 = ctx.r9.u64;
loc_826011E4:
	// ld r5,0(r11)
	ctx.r5.u64 = REX_LOAD_U64(ctx.r11.u32 + 0);
	// addi r11,r11,8
	ctx.r11.s64 = ctx.r11.s64 + 8;
	// std r5,0(r10)
	REX_STORE_U64(ctx.r10.u32 + 0, ctx.r5.u64);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// bdnz 0x826011e4
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_826011E4;
	// addi r9,r24,160
	ctx.r9.s64 = ctx.r24.s64 + 160;
	// addi r10,r1,208
	ctx.r10.s64 = ctx.r1.s64 + 208;
	// li r8,8
	ctx.r8.s64 = 8;
	// mr r11,r9
	ctx.r11.u64 = ctx.r9.u64;
	// mtctr r8
	ctx.ctr.u64 = ctx.r8.u64;
loc_8260120C:
	// ld r4,0(r11)
	ctx.r4.u64 = REX_LOAD_U64(ctx.r11.u32 + 0);
	// addi r11,r11,8
	ctx.r11.s64 = ctx.r11.s64 + 8;
	// std r4,0(r10)
	REX_STORE_U64(ctx.r10.u32 + 0, ctx.r4.u64);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// bdnz 0x8260120c
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_8260120C;
	// vmrghw v13,v11,v8
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v8.u32), simde_mm_load_si128((simde__m128i*)ctx.v11.u32)));
	// addi r3,r1,208
	ctx.r3.s64 = ctx.r1.s64 + 208;
	// vmrghw v12,v9,v0
	simde_mm_store_si128((simde__m128i*)ctx.v12.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), simde_mm_load_si128((simde__m128i*)ctx.v9.u32)));
	// addi r11,r1,224
	ctx.r11.s64 = ctx.r1.s64 + 224;
	// vmrglw v7,v9,v0
	simde_mm_store_si128((simde__m128i*)ctx.v7.u32, simde_mm_unpacklo_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), simde_mm_load_si128((simde__m128i*)ctx.v9.u32)));
	// addi r10,r1,240
	ctx.r10.s64 = ctx.r1.s64 + 240;
	// vmrglw v11,v11,v8
	simde_mm_store_si128((simde__m128i*)ctx.v11.u32, simde_mm_unpacklo_epi32(simde_mm_load_si128((simde__m128i*)ctx.v8.u32), simde_mm_load_si128((simde__m128i*)ctx.v11.u32)));
	// addi r8,r1,256
	ctx.r8.s64 = ctx.r1.s64 + 256;
	// addi r6,r1,992
	ctx.r6.s64 = ctx.r1.s64 + 992;
	// vmrghw v0,v13,v12
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v12.u32), simde_mm_load_si128((simde__m128i*)ctx.v13.u32)));
	// lvx128 v10,r0,r3
	ea = (ctx.r3.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v10.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vmrglw v13,v13,v12
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_unpacklo_epi32(simde_mm_load_si128((simde__m128i*)ctx.v12.u32), simde_mm_load_si128((simde__m128i*)ctx.v13.u32)));
	// lvx128 v9,r0,r11
	ea = (ctx.r11.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v9.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vmrghw v12,v11,v7
	simde_mm_store_si128((simde__m128i*)ctx.v12.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v7.u32), simde_mm_load_si128((simde__m128i*)ctx.v11.u32)));
	// lvx128 v8,r0,r10
	ea = (ctx.r10.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v8.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vmrglw v11,v11,v7
	simde_mm_store_si128((simde__m128i*)ctx.v11.u32, simde_mm_unpacklo_epi32(simde_mm_load_si128((simde__m128i*)ctx.v7.u32), simde_mm_load_si128((simde__m128i*)ctx.v11.u32)));
	// mr r10,r9
	ctx.r10.u64 = ctx.r9.u64;
	// vmsum4fp128 v7,v10,v0
	ctx.fpscr.SetFlushMode(ctx.vscr.nj);
	simde_mm_store_ps(ctx.v7.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v0.f32), ctx.vscr.nj));
	// addi r11,r1,992
	ctx.r11.s64 = ctx.r1.s64 + 992;
	// vmsum4fp128 v6,v10,v13
	simde_mm_store_ps(ctx.v6.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v13.f32), ctx.vscr.nj));
	// li r9,8
	ctx.r9.s64 = 8;
	// vmsum4fp128 v3,v10,v12
	simde_mm_store_ps(ctx.v3.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v12.f32), ctx.vscr.nj));
	// vmsum4fp128 v2,v10,v11
	simde_mm_store_ps(ctx.v2.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v11.f32), ctx.vscr.nj));
	// lvx128 v10,r0,r8
	ea = (ctx.r8.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v10.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vmsum4fp128 v5,v9,v0
	simde_mm_store_ps(ctx.v5.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v9.f32), simde_mm_load_ps(ctx.v0.f32), ctx.vscr.nj));
	// vmsum4fp128 v4,v9,v13
	simde_mm_store_ps(ctx.v4.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v9.f32), simde_mm_load_ps(ctx.v13.f32), ctx.vscr.nj));
	// vmsum4fp128 v1,v9,v12
	simde_mm_store_ps(ctx.v1.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v9.f32), simde_mm_load_ps(ctx.v12.f32), ctx.vscr.nj));
	// vmsum4fp128 v9,v9,v11
	simde_mm_store_ps(ctx.v9.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v9.f32), simde_mm_load_ps(ctx.v11.f32), ctx.vscr.nj));
	// vmsum4fp128 v31,v8,v0
	simde_mm_store_ps(ctx.v31.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v8.f32), simde_mm_load_ps(ctx.v0.f32), ctx.vscr.nj));
	// vmsum4fp128 v30,v8,v12
	simde_mm_store_ps(ctx.v30.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v8.f32), simde_mm_load_ps(ctx.v12.f32), ctx.vscr.nj));
	// vmsum4fp128 v29,v8,v13
	simde_mm_store_ps(ctx.v29.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v8.f32), simde_mm_load_ps(ctx.v13.f32), ctx.vscr.nj));
	// vmsum4fp128 v8,v8,v11
	simde_mm_store_ps(ctx.v8.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v8.f32), simde_mm_load_ps(ctx.v11.f32), ctx.vscr.nj));
	// vmsum4fp128 v28,v10,v0
	simde_mm_store_ps(ctx.v28.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v0.f32), ctx.vscr.nj));
	// vmsum4fp128 v27,v10,v13
	simde_mm_store_ps(ctx.v27.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v13.f32), ctx.vscr.nj));
	// vmsum4fp128 v26,v10,v11
	simde_mm_store_ps(ctx.v26.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v11.f32), ctx.vscr.nj));
	// vmsum4fp128 v12,v10,v12
	simde_mm_store_ps(ctx.v12.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v12.f32), ctx.vscr.nj));
	// vmrghw v0,v7,v3
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v3.u32), simde_mm_load_si128((simde__m128i*)ctx.v7.u32)));
	// vmrghw v13,v6,v2
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v2.u32), simde_mm_load_si128((simde__m128i*)ctx.v6.u32)));
	// vmrghw v11,v5,v1
	simde_mm_store_si128((simde__m128i*)ctx.v11.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v1.u32), simde_mm_load_si128((simde__m128i*)ctx.v5.u32)));
	// vmrghw v7,v0,v13
	simde_mm_store_si128((simde__m128i*)ctx.v7.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), simde_mm_load_si128((simde__m128i*)ctx.v0.u32)));
	// vmrghw v10,v4,v9
	simde_mm_store_si128((simde__m128i*)ctx.v10.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v9.u32), simde_mm_load_si128((simde__m128i*)ctx.v4.u32)));
	// vmrghw v9,v31,v30
	simde_mm_store_si128((simde__m128i*)ctx.v9.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v30.u32), simde_mm_load_si128((simde__m128i*)ctx.v31.u32)));
	// vmrghw v8,v29,v8
	simde_mm_store_si128((simde__m128i*)ctx.v8.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v8.u32), simde_mm_load_si128((simde__m128i*)ctx.v29.u32)));
	// vmrghw v6,v11,v10
	simde_mm_store_si128((simde__m128i*)ctx.v6.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v10.u32), simde_mm_load_si128((simde__m128i*)ctx.v11.u32)));
	// stvx v7,r0,r6
	ea = (ctx.r6.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v7.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r5,r1,1008
	ctx.r5.s64 = ctx.r1.s64 + 1008;
	// vmrghw v5,v9,v8
	simde_mm_store_si128((simde__m128i*)ctx.v5.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v8.u32), simde_mm_load_si128((simde__m128i*)ctx.v9.u32)));
	// vmrghw v0,v28,v12
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v12.u32), simde_mm_load_si128((simde__m128i*)ctx.v28.u32)));
	// vmrghw v13,v27,v26
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v26.u32), simde_mm_load_si128((simde__m128i*)ctx.v27.u32)));
	// stvx v6,r0,r5
	ea = (ctx.r5.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v6.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r4,r1,1024
	ctx.r4.s64 = ctx.r1.s64 + 1024;
	// vmrghw v4,v0,v13
	simde_mm_store_si128((simde__m128i*)ctx.v4.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), simde_mm_load_si128((simde__m128i*)ctx.v0.u32)));
	// stvx v5,r0,r4
	ea = (ctx.r4.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v5.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r3,r1,1040
	ctx.r3.s64 = ctx.r1.s64 + 1040;
	// stvx v4,r0,r3
	ea = (ctx.r3.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v4.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// mtctr r9
	ctx.ctr.u64 = ctx.r9.u64;
loc_82601300:
	// ld r9,0(r11)
	ctx.r9.u64 = REX_LOAD_U64(ctx.r11.u32 + 0);
	// addi r11,r11,8
	ctx.r11.s64 = ctx.r11.s64 + 8;
	// std r9,0(r10)
	REX_STORE_U64(ctx.r10.u32 + 0, ctx.r9.u64);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// bdnz 0x82601300
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_82601300;
	// addi r8,r1,848
	ctx.r8.s64 = ctx.r1.s64 + 848;
	// lvx128 v13,r0,r7
	ea = (ctx.r7.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vupkd3d128 v0,v25,4
	vTemp.s32[3] = ctx.v25.s16[1] == -32768 ? 0x7FC00000 : 0x40400000 + ctx.v25.s16[1];
	vTemp.s32[2] = ctx.v25.s16[0] == -32768 ? 0x7FC00000 : 0x40400000 + ctx.v25.s16[0];
	vTemp.f32[1] = 0.0f;
	vTemp.f32[0] = 1.0f;
	ctx.v0 = vTemp;
	// addi r10,r1,2176
	ctx.r10.s64 = ctx.r1.s64 + 2176;
	// addi r11,r1,800
	ctx.r11.s64 = ctx.r1.s64 + 800;
	// li r9,8
	ctx.r9.s64 = 8;
	// stvx v25,r0,r8
	ea = (ctx.r8.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v25.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r6,r1,848
	ctx.r6.s64 = ctx.r1.s64 + 848;
	// vpermwi128 v11,v0,234
	simde_mm_store_si128((simde__m128i*)ctx.v11.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), 0x15));
	// vpermwi128 v9,v0,186
	simde_mm_store_si128((simde__m128i*)ctx.v9.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), 0x45));
	// vpermwi128 v8,v0,174
	simde_mm_store_si128((simde__m128i*)ctx.v8.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), 0x51));
	// stvx v0,r0,r6
	ea = (ctx.r6.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r5,r1,800
	ctx.r5.s64 = ctx.r1.s64 + 800;
	// vrlimi128 v0,v13,14,0
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 228), 14));
	// stvx v11,r0,r5
	ea = (ctx.r5.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v11.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r4,r1,816
	ctx.r4.s64 = ctx.r1.s64 + 816;
	// stvx v9,r0,r4
	ea = (ctx.r4.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v9.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r3,r1,832
	ctx.r3.s64 = ctx.r1.s64 + 832;
	// stvx v8,r0,r3
	ea = (ctx.r3.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v8.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r8,r1,848
	ctx.r8.s64 = ctx.r1.s64 + 848;
	// stvx v0,r0,r8
	ea = (ctx.r8.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// mtctr r9
	ctx.ctr.u64 = ctx.r9.u64;
loc_8260136C:
	// ld r6,0(r11)
	ctx.r6.u64 = REX_LOAD_U64(ctx.r11.u32 + 0);
	// addi r11,r11,8
	ctx.r11.s64 = ctx.r11.s64 + 8;
	// std r6,0(r10)
	REX_STORE_U64(ctx.r10.u32 + 0, ctx.r6.u64);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// bdnz 0x8260136c
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_8260136C;
	// addi r9,r24,224
	ctx.r9.s64 = ctx.r24.s64 + 224;
	// addi r10,r1,208
	ctx.r10.s64 = ctx.r1.s64 + 208;
	// li r8,8
	ctx.r8.s64 = 8;
	// mr r11,r9
	ctx.r11.u64 = ctx.r9.u64;
	// mtctr r8
	ctx.ctr.u64 = ctx.r8.u64;
loc_82601394:
	// ld r5,0(r11)
	ctx.r5.u64 = REX_LOAD_U64(ctx.r11.u32 + 0);
	// addi r11,r11,8
	ctx.r11.s64 = ctx.r11.s64 + 8;
	// std r5,0(r10)
	REX_STORE_U64(ctx.r10.u32 + 0, ctx.r5.u64);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// bdnz 0x82601394
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_82601394;
	// vmrghw v13,v11,v8
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v8.u32), simde_mm_load_si128((simde__m128i*)ctx.v11.u32)));
	// addi r4,r1,208
	ctx.r4.s64 = ctx.r1.s64 + 208;
	// vmrghw v12,v9,v0
	simde_mm_store_si128((simde__m128i*)ctx.v12.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), simde_mm_load_si128((simde__m128i*)ctx.v9.u32)));
	// addi r3,r1,224
	ctx.r3.s64 = ctx.r1.s64 + 224;
	// vmrglw v7,v9,v0
	simde_mm_store_si128((simde__m128i*)ctx.v7.u32, simde_mm_unpacklo_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), simde_mm_load_si128((simde__m128i*)ctx.v9.u32)));
	// addi r11,r1,240
	ctx.r11.s64 = ctx.r1.s64 + 240;
	// vmrglw v11,v11,v8
	simde_mm_store_si128((simde__m128i*)ctx.v11.u32, simde_mm_unpacklo_epi32(simde_mm_load_si128((simde__m128i*)ctx.v8.u32), simde_mm_load_si128((simde__m128i*)ctx.v11.u32)));
	// addi r10,r1,256
	ctx.r10.s64 = ctx.r1.s64 + 256;
	// addi r8,r1,1376
	ctx.r8.s64 = ctx.r1.s64 + 1376;
	// vmrghw v0,v13,v12
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v12.u32), simde_mm_load_si128((simde__m128i*)ctx.v13.u32)));
	// lvx128 v10,r0,r4
	ea = (ctx.r4.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v10.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vmrglw v13,v13,v12
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_unpacklo_epi32(simde_mm_load_si128((simde__m128i*)ctx.v12.u32), simde_mm_load_si128((simde__m128i*)ctx.v13.u32)));
	// lvx128 v9,r0,r3
	ea = (ctx.r3.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v9.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vmrghw v12,v11,v7
	simde_mm_store_si128((simde__m128i*)ctx.v12.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v7.u32), simde_mm_load_si128((simde__m128i*)ctx.v11.u32)));
	// lvx128 v8,r0,r11
	ea = (ctx.r11.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v8.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vmrglw v11,v11,v7
	simde_mm_store_si128((simde__m128i*)ctx.v11.u32, simde_mm_unpacklo_epi32(simde_mm_load_si128((simde__m128i*)ctx.v7.u32), simde_mm_load_si128((simde__m128i*)ctx.v11.u32)));
	// addi r11,r1,1376
	ctx.r11.s64 = ctx.r1.s64 + 1376;
	// vmsum4fp128 v7,v10,v0
	ctx.fpscr.SetFlushMode(ctx.vscr.nj);
	simde_mm_store_ps(ctx.v7.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v0.f32), ctx.vscr.nj));
	// vmsum4fp128 v6,v10,v13
	simde_mm_store_ps(ctx.v6.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v13.f32), ctx.vscr.nj));
	// vmsum4fp128 v3,v10,v12
	simde_mm_store_ps(ctx.v3.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v12.f32), ctx.vscr.nj));
	// vmsum4fp128 v2,v10,v11
	simde_mm_store_ps(ctx.v2.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v11.f32), ctx.vscr.nj));
	// lvx128 v10,r0,r10
	ea = (ctx.r10.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v10.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vmsum4fp128 v5,v9,v0
	simde_mm_store_ps(ctx.v5.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v9.f32), simde_mm_load_ps(ctx.v0.f32), ctx.vscr.nj));
	// mr r10,r9
	ctx.r10.u64 = ctx.r9.u64;
	// vmsum4fp128 v4,v9,v13
	simde_mm_store_ps(ctx.v4.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v9.f32), simde_mm_load_ps(ctx.v13.f32), ctx.vscr.nj));
	// li r9,8
	ctx.r9.s64 = 8;
	// vmsum4fp128 v1,v9,v12
	simde_mm_store_ps(ctx.v1.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v9.f32), simde_mm_load_ps(ctx.v12.f32), ctx.vscr.nj));
	// vmsum4fp128 v9,v9,v11
	simde_mm_store_ps(ctx.v9.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v9.f32), simde_mm_load_ps(ctx.v11.f32), ctx.vscr.nj));
	// vmsum4fp128 v31,v8,v0
	simde_mm_store_ps(ctx.v31.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v8.f32), simde_mm_load_ps(ctx.v0.f32), ctx.vscr.nj));
	// vmsum4fp128 v30,v8,v12
	simde_mm_store_ps(ctx.v30.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v8.f32), simde_mm_load_ps(ctx.v12.f32), ctx.vscr.nj));
	// vmsum4fp128 v29,v8,v13
	simde_mm_store_ps(ctx.v29.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v8.f32), simde_mm_load_ps(ctx.v13.f32), ctx.vscr.nj));
	// vmsum4fp128 v8,v8,v11
	simde_mm_store_ps(ctx.v8.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v8.f32), simde_mm_load_ps(ctx.v11.f32), ctx.vscr.nj));
	// vmsum4fp128 v28,v10,v0
	simde_mm_store_ps(ctx.v28.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v0.f32), ctx.vscr.nj));
	// vmsum4fp128 v27,v10,v13
	simde_mm_store_ps(ctx.v27.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v13.f32), ctx.vscr.nj));
	// vmsum4fp128 v26,v10,v11
	simde_mm_store_ps(ctx.v26.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v11.f32), ctx.vscr.nj));
	// vmsum4fp128 v12,v10,v12
	simde_mm_store_ps(ctx.v12.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v12.f32), ctx.vscr.nj));
	// vmrghw v0,v7,v3
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v3.u32), simde_mm_load_si128((simde__m128i*)ctx.v7.u32)));
	// vmrghw v13,v6,v2
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v2.u32), simde_mm_load_si128((simde__m128i*)ctx.v6.u32)));
	// vmrghw v11,v5,v1
	simde_mm_store_si128((simde__m128i*)ctx.v11.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v1.u32), simde_mm_load_si128((simde__m128i*)ctx.v5.u32)));
	// vmrghw v3,v0,v13
	simde_mm_store_si128((simde__m128i*)ctx.v3.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), simde_mm_load_si128((simde__m128i*)ctx.v0.u32)));
	// vmrghw v10,v4,v9
	simde_mm_store_si128((simde__m128i*)ctx.v10.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v9.u32), simde_mm_load_si128((simde__m128i*)ctx.v4.u32)));
	// vmrghw v9,v31,v30
	simde_mm_store_si128((simde__m128i*)ctx.v9.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v30.u32), simde_mm_load_si128((simde__m128i*)ctx.v31.u32)));
	// vmrghw v8,v29,v8
	simde_mm_store_si128((simde__m128i*)ctx.v8.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v8.u32), simde_mm_load_si128((simde__m128i*)ctx.v29.u32)));
	// vmrghw v2,v11,v10
	simde_mm_store_si128((simde__m128i*)ctx.v2.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v10.u32), simde_mm_load_si128((simde__m128i*)ctx.v11.u32)));
	// stvx v3,r0,r8
	ea = (ctx.r8.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v3.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r6,r1,1392
	ctx.r6.s64 = ctx.r1.s64 + 1392;
	// vmrghw v1,v9,v8
	simde_mm_store_si128((simde__m128i*)ctx.v1.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v8.u32), simde_mm_load_si128((simde__m128i*)ctx.v9.u32)));
	// vmrghw v0,v28,v12
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v12.u32), simde_mm_load_si128((simde__m128i*)ctx.v28.u32)));
	// vmrghw v13,v27,v26
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v26.u32), simde_mm_load_si128((simde__m128i*)ctx.v27.u32)));
	// stvx v2,r0,r6
	ea = (ctx.r6.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v2.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r5,r1,1408
	ctx.r5.s64 = ctx.r1.s64 + 1408;
	// vmrghw v31,v0,v13
	simde_mm_store_si128((simde__m128i*)ctx.v31.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), simde_mm_load_si128((simde__m128i*)ctx.v0.u32)));
	// stvx v1,r0,r5
	ea = (ctx.r5.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v1.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r4,r1,1424
	ctx.r4.s64 = ctx.r1.s64 + 1424;
	// stvx v31,r0,r4
	ea = (ctx.r4.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v31.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// mtctr r9
	ctx.ctr.u64 = ctx.r9.u64;
loc_82601488:
	// ld r3,0(r11)
	ctx.r3.u64 = REX_LOAD_U64(ctx.r11.u32 + 0);
	// addi r11,r11,8
	ctx.r11.s64 = ctx.r11.s64 + 8;
	// std r3,0(r10)
	REX_STORE_U64(ctx.r10.u32 + 0, ctx.r3.u64);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// bdnz 0x82601488
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_82601488;
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// lfs f6,0(r7)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r7.u32 + 0);
	ctx.f6.f64 = f64(temp.f32);
	// lfs f0,-11536(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -11536);
	ctx.f0.f64 = f64(temp.f32);
	// fmuls f5,f6,f0
	ctx.f5.f64 = f64(f32(ctx.f6.f64 * ctx.f0.f64));
	// stfs f5,0(r7)
	temp.f32 = f32(ctx.f5.f64);
	REX_STORE_U32(ctx.r7.u32 + 0, temp.u32);
	// lfs f4,296(r24)
	temp.u32 = REX_LOAD_U32(ctx.r24.u32 + 296);
	ctx.f4.f64 = f64(temp.f32);
	// fmuls f3,f4,f0
	ctx.f3.f64 = f64(f32(ctx.f4.f64 * ctx.f0.f64));
	// stfs f3,296(r24)
	temp.f32 = f32(ctx.f3.f64);
	REX_STORE_U32(ctx.r24.u32 + 296, temp.u32);
loc_826014BC:
	// lwz r11,27240(r22)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r22.u32 + 27240);
	// addi r3,r22,27240
	ctx.r3.s64 = ctx.r22.s64 + 27240;
	// lwz r11,4(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 4);
	// mtctr r11
	ctx.ctr.u64 = ctx.r11.u64;
	// bctrl 
	ctx.lr = 0x826014D0;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// lhz r11,27270(r22)
	ctx.r11.u64 = REX_LOAD_U16(ctx.r22.u32 + 27270);
	// addi r9,r24,224
	ctx.r9.s64 = ctx.r24.s64 + 224;
	// extsh r4,r11
	ctx.r4.s64 = ctx.r11.s16;
	// mr r11,r9
	ctx.r11.u64 = ctx.r9.u64;
	// addi r10,r1,128
	ctx.r10.s64 = ctx.r1.s64 + 128;
	// li r9,8
	ctx.r9.s64 = 8;
	// mtctr r9
	ctx.ctr.u64 = ctx.r9.u64;
loc_826014EC:
	// ld r8,0(r11)
	ctx.r8.u64 = REX_LOAD_U64(ctx.r11.u32 + 0);
	// addi r11,r11,8
	ctx.r11.s64 = ctx.r11.s64 + 8;
	// std r8,0(r10)
	REX_STORE_U64(ctx.r10.u32 + 0, ctx.r8.u64);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// bdnz 0x826014ec
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_826014EC;
	// lwz r11,0(r3)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32 + 0);
	// addi r3,r11,80
	ctx.r3.s64 = ctx.r11.s64 + 80;
	// bl 0x8277f4c0
	ctx.lr = 0x8260150C;
	sub_8277F4C0(ctx, base);
	// li r4,0
	ctx.r4.s64 = 0;
	// bl 0x8277f988
	ctx.lr = 0x82601514;
	sub_8277F988(ctx, base);
	// addi r11,r1,128
	ctx.r11.s64 = ctx.r1.s64 + 128;
	// mr r10,r3
	ctx.r10.u64 = ctx.r3.u64;
	// stb r20,128(r3)
	REX_STORE_U8(ctx.r3.u32 + 128, ctx.r20.u8);
	// li r9,8
	ctx.r9.s64 = 8;
	// mtctr r9
	ctx.ctr.u64 = ctx.r9.u64;
loc_82601528:
	// ld r7,0(r11)
	ctx.r7.u64 = REX_LOAD_U64(ctx.r11.u32 + 0);
	// addi r11,r11,8
	ctx.r11.s64 = ctx.r11.s64 + 8;
	// std r7,0(r10)
	REX_STORE_U64(ctx.r10.u32 + 0, ctx.r7.u64);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// bdnz 0x82601528
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_82601528;
	// li r5,0
	ctx.r5.s64 = 0;
	// fmr f1,f30
	ctx.fpscr.DisableFlushMode();
	ctx.f1.f64 = ctx.f30.f64;
	// addi r3,r22,27240
	ctx.r3.s64 = ctx.r22.s64 + 27240;
	// bl 0x8254c9c0
	ctx.lr = 0x8260154C;
	sub_8254C9C0(ctx, base);
	// lwz r6,96(r1)
	ctx.r6.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 96);
	// add r5,r3,r6
	ctx.r5.u64 = ctx.r3.u64 + ctx.r6.u64;
	// stw r5,96(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 96, ctx.r5.u32);
loc_82601558:
	// li r3,35
	ctx.r3.s64 = 35;
	// bl 0x825eea30
	ctx.lr = 0x82601560;
	sub_825EEA30(ctx, base);
	// lis r11,-32229
	ctx.r11.s64 = -2112159744;
	// cmpwi cr6,r3,0
	ctx.cr6.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// addi r27,r11,28908
	ctx.r27.s64 = ctx.r11.s64 + 28908;
	// lis r11,-31912
	ctx.r11.s64 = -2091384832;
	// addi r31,r11,-7232
	ctx.r31.s64 = ctx.r11.s64 + -7232;
	// beq cr6,0x82601be4
	if (ctx.cr6.eq) goto loc_82601BE4;
	// lwz r11,0(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// lis r10,-31912
	ctx.r10.s64 = -2091384832;
	// clrlwi r4,r11,31
	ctx.r4.u64 = ctx.r11.u32 & 0x1;
	// addi r9,r10,-7248
	ctx.r9.s64 = ctx.r10.s64 + -7248;
	// cmplwi cr6,r4,0
	ctx.cr6.Compare<u32>(ctx.r4.u32, 0, ctx.xer);
	// bne cr6,0x826015e0
	if (!ctx.cr6.eq) goto loc_826015E0;
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// stfs f31,520(r1)
	ctx.fpscr.DisableFlushMode();
	temp.f32 = f32(ctx.f31.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 520, temp.u32);
	// ori r11,r11,1
	ctx.r11.u64 = ctx.r11.u64 | 1;
	// stfs f31,304(r1)
	temp.f32 = f32(ctx.f31.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 304, temp.u32);
	// addi r3,r1,488
	ctx.r3.s64 = ctx.r1.s64 + 488;
	// stfs f31,488(r1)
	temp.f32 = f32(ctx.f31.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 488, temp.u32);
	// addi r8,r1,312
	ctx.r8.s64 = ctx.r1.s64 + 312;
	// addi r7,r1,304
	ctx.r7.s64 = ctx.r1.s64 + 304;
	// addi r6,r1,520
	ctx.r6.s64 = ctx.r1.s64 + 520;
	// lfs f0,-14336(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -14336);
	ctx.f0.f64 = f64(temp.f32);
	// stfs f0,312(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 312, temp.u32);
	// stw r11,0(r31)
	REX_STORE_U32(ctx.r31.u32 + 0, ctx.r11.u32);
	// lvlx v0,0,r3
	temp.u32 = ctx.r3.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v12,0,r8
	temp.u32 = ctx.r8.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v13,0,r7
	temp.u32 = ctx.r7.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v0,v12,4,3
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v12.f32), 57), 4));
	// lvlx v11,0,r6
	temp.u32 = ctx.r6.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v13,v11,4,3
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v11.f32), 57), 4));
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// stvx v0,r0,r9
	ea = (ctx.r9.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
loc_826015E0:
	// addi r5,r24,144
	ctx.r5.s64 = ctx.r24.s64 + 144;
	// addi r4,r24,288
	ctx.r4.s64 = ctx.r24.s64 + 288;
	// addi r3,r24,288
	ctx.r3.s64 = ctx.r24.s64 + 288;
	// addi r11,r24,432
	ctx.r11.s64 = ctx.r24.s64 + 432;
	// li r8,8
	ctx.r8.s64 = 8;
	// lvx128 v30,r0,r5
	ea = (ctx.r5.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v30.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r10,r24,224
	ctx.r10.s64 = ctx.r24.s64 + 224;
	// stvx v30,r0,r4
	ea = (ctx.r4.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v30.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lvx128 v0,r0,r3
	ea = (ctx.r3.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// stvx v0,r0,r11
	ea = (ctx.r11.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r11,r24,80
	ctx.r11.s64 = ctx.r24.s64 + 80;
	// mtctr r8
	ctx.ctr.u64 = ctx.r8.u64;
loc_82601610:
	// ld r8,0(r11)
	ctx.r8.u64 = REX_LOAD_U64(ctx.r11.u32 + 0);
	// addi r11,r11,8
	ctx.r11.s64 = ctx.r11.s64 + 8;
	// std r8,0(r10)
	REX_STORE_U64(ctx.r10.u32 + 0, ctx.r8.u64);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// bdnz 0x82601610
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_82601610;
	// addi r7,r24,288
	ctx.r7.s64 = ctx.r24.s64 + 288;
	// lfs f0,-5980(r27)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r27.u32 + -5980);
	ctx.f0.f64 = f64(temp.f32);
	// addi r6,r1,320
	ctx.r6.s64 = ctx.r1.s64 + 320;
	// vspltisw v12,1
	simde_mm_store_si128((simde__m128i*)ctx.v12.u32, simde_mm_set1_epi32(int(0x1)));
	// addi r11,r24,272
	ctx.r11.s64 = ctx.r24.s64 + 272;
	// vspltisw v8,0
	simde_mm_store_si128((simde__m128i*)ctx.v8.u32, simde_mm_set1_epi32(int(0x0)));
	// addi r5,r1,512
	ctx.r5.s64 = ctx.r1.s64 + 512;
	// addi r4,r1,396
	ctx.r4.s64 = ctx.r1.s64 + 396;
	// lvx128 v13,r0,r7
	ea = (ctx.r7.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r7,r24,288
	ctx.r7.s64 = ctx.r24.s64 + 288;
	// stfs f0,320(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 320, temp.u32);
	// addi r3,r1,336
	ctx.r3.s64 = ctx.r1.s64 + 336;
	// lvlx v0,0,r6
	temp.u32 = ctx.r6.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r6,r24,432
	ctx.r6.s64 = ctx.r24.s64 + 432;
	// vspltw v0,v0,0
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), 0xFF));
	// lvx128 v29,r0,r11
	ea = (ctx.r11.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v29.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r10,r1,496
	ctx.r10.s64 = ctx.r1.s64 + 496;
	// vcfsx v9,v12,1
	ctx.fpscr.SetFlushMode(ctx.vscr.nj);
	simde_mm_store_ps(ctx.v9.f32, simde_mm_mul_ps(simde_mm_cvtepi32_ps(simde_mm_load_si128((simde__m128i*)ctx.v12.u32)), simde_mm_castsi128_ps(simde_mm_set1_epi32(int(0x3F000000)))));
	// addi r8,r1,328
	ctx.r8.s64 = ctx.r1.s64 + 328;
	// vcfsx v7,v12,1
	simde_mm_store_ps(ctx.v7.f32, simde_mm_mul_ps(simde_mm_cvtepi32_ps(simde_mm_load_si128((simde__m128i*)ctx.v12.u32)), simde_mm_castsi128_ps(simde_mm_set1_epi32(int(0x3F000000)))));
	// vmulfp128 v0,v13,v0
	simde_mm_store_ps(ctx.v0.f32, simde_mm_mul_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_load_ps(ctx.v0.f32)));
	// vaddfp v28,v29,v0
	simde_mm_store_ps(ctx.v28.f32, simde_mm_add_ps(simde_mm_load_ps(ctx.v29.f32), simde_mm_load_ps(ctx.v0.f32)));
	// stvx v28,r0,r11
	ea = (ctx.r11.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v28.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r11,r24,272
	ctx.r11.s64 = ctx.r24.s64 + 272;
	// lvx128 v0,r0,r9
	ea = (ctx.r9.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lvx128 v27,r0,r11
	ea = (ctx.r11.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v27.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vaddfp v26,v27,v0
	simde_mm_store_ps(ctx.v26.f32, simde_mm_add_ps(simde_mm_load_ps(ctx.v27.f32), simde_mm_load_ps(ctx.v0.f32)));
	// stvx v26,r0,r11
	ea = (ctx.r11.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v26.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lis r11,-32234
	ctx.r11.s64 = -2112487424;
	// lfs f0,4788(r11)
	ctx.fpscr.DisableFlushModeUnconditional();
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 4788);
	ctx.f0.f64 = f64(temp.f32);
	// addi r11,r24,288
	ctx.r11.s64 = ctx.r24.s64 + 288;
	// stfs f0,512(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 512, temp.u32);
	// lvlx v0,0,r5
	temp.u32 = ctx.r5.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r5,r24,240
	ctx.r5.s64 = ctx.r24.s64 + 240;
	// vspltw v0,v0,0
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), 0xFF));
	// lvx128 v13,r0,r11
	ea = (ctx.r11.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vmulfp128 v25,v13,v0
	ctx.fpscr.SetFlushMode(ctx.vscr.nj);
	simde_mm_store_ps(ctx.v25.f32, simde_mm_mul_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_load_ps(ctx.v0.f32)));
	// stvx v25,r0,r11
	ea = (ctx.r11.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v25.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r11,r24,240
	ctx.r11.s64 = ctx.r24.s64 + 240;
	// lvx128 v0,r0,r7
	ea = (ctx.r7.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// stvx v0,r0,r6
	ea = (ctx.r6.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lfs f0,19308(r21)
	ctx.fpscr.DisableFlushModeUnconditional();
	temp.u32 = REX_LOAD_U32(ctx.r21.u32 + 19308);
	ctx.f0.f64 = f64(temp.f32);
	// stfs f30,328(r1)
	temp.f32 = f32(ctx.f30.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 328, temp.u32);
	// stfs f0,496(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 496, temp.u32);
	// stfs f30,336(r1)
	temp.f32 = f32(ctx.f30.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 336, temp.u32);
	// stfs f0,396(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 396, temp.u32);
	// lvlx v11,0,r3
	temp.u32 = ctx.r3.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r3,r24,256
	ctx.r3.s64 = ctx.r24.s64 + 256;
	// lvlx v0,0,r4
	temp.u32 = ctx.r4.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r4,r24,224
	ctx.r4.s64 = ctx.r24.s64 + 224;
	// lvlx v10,0,r8
	temp.u32 = ctx.r8.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v10.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v0,v11,4,3
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v11.f32), 57), 4));
	// lvlx v13,0,r10
	temp.u32 = ctx.r10.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v13,v10,4,3
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v10.f32), 57), 4));
	// lvx128 v24,r0,r11
	ea = (ctx.r11.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v24.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// vmulfp128 v23,v24,v0
	ctx.fpscr.SetFlushMode(ctx.vscr.nj);
	simde_mm_store_ps(ctx.v23.f32, simde_mm_mul_ps(simde_mm_load_ps(ctx.v24.f32), simde_mm_load_ps(ctx.v0.f32)));
	// stvx v23,r0,r11
	ea = (ctx.r11.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v23.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r11,r24,240
	ctx.r11.s64 = ctx.r24.s64 + 240;
	// lvx128 v11,r0,r11
	ea = (ctx.r11.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vmsum3fp128 v0,v11,v11
	simde_mm_store_ps(ctx.v0.f32, rex::ppc::simd::DotProduct3(simde_mm_load_ps(ctx.v11.f32), simde_mm_load_ps(ctx.v11.f32), ctx.vscr.nj));
	// vrsqrtefp v13,v0
	simde_mm_store_ps(ctx.v13.f32, rex::ppc::simd::ReciprocalSqrtEstimate(simde_mm_load_ps(ctx.v0.f32), ctx.vscr.nj));
	// vmulfp128 v6,v0,v9
	simde_mm_store_ps(ctx.v6.f32, simde_mm_mul_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v9.f32)));
	// vcmpeqfp v10,v0,v8
	simde_mm_store_ps(ctx.v10.f32, simde_mm_cmpeq_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v8.f32)));
	// vmulfp128 v5,v13,v13
	simde_mm_store_ps(ctx.v5.f32, simde_mm_mul_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_load_ps(ctx.v13.f32)));
	// vnmsubfp v9,v6,v5,v9
	simde_mm_store_ps(ctx.v9.f32, rex::ppc::simd::NegativeMultiplySubtract(simde_mm_load_ps(ctx.v6.f32), simde_mm_load_ps(ctx.v5.f32), simde_mm_load_ps(ctx.v9.f32), ctx.vscr.nj));
	// vmaddfp v13,v13,v9,v13
	simde_mm_store_ps(ctx.v13.f32, rex::ppc::simd::MultiplyAdd(simde_mm_load_ps(ctx.v13.f32), simde_mm_load_ps(ctx.v9.f32), simde_mm_load_ps(ctx.v13.f32), ctx.vscr.nj));
	// vmulfp128 v13,v11,v13
	simde_mm_store_ps(ctx.v13.f32, simde_mm_mul_ps(simde_mm_load_ps(ctx.v11.f32), simde_mm_load_ps(ctx.v13.f32)));
	// vsel v10,v13,v0,v10
	simde_mm_store_si128((simde__m128i*)ctx.v10.u8, simde_mm_or_si128(simde_mm_andnot_si128(simde_mm_load_si128((simde__m128i*)ctx.v10.u8), simde_mm_load_si128((simde__m128i*)ctx.v13.u8)), simde_mm_and_si128(simde_mm_load_si128((simde__m128i*)ctx.v10.u8), simde_mm_load_si128((simde__m128i*)ctx.v0.u8))));
	// stvx v10,r0,r11
	ea = (ctx.r11.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v10.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lvx128 v0,r0,r5
	ea = (ctx.r5.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lvx128 v13,r0,r4
	ea = (ctx.r4.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vpermwi128 v10,v0,135
	simde_mm_store_si128((simde__m128i*)ctx.v10.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), 0x78));
	// vpermwi128 v11,v13,99
	simde_mm_store_si128((simde__m128i*)ctx.v11.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), 0x9C));
	// vpermwi128 v9,v0,99
	simde_mm_store_si128((simde__m128i*)ctx.v9.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), 0x9C));
	// vpermwi128 v13,v13,135
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), 0x78));
	// vmulfp128 v0,v11,v10
	simde_mm_store_ps(ctx.v0.f32, simde_mm_mul_ps(simde_mm_load_ps(ctx.v11.f32), simde_mm_load_ps(ctx.v10.f32)));
	// vnmsubfp v11,v13,v9,v0
	simde_mm_store_ps(ctx.v11.f32, rex::ppc::simd::NegativeMultiplySubtract(simde_mm_load_ps(ctx.v13.f32), simde_mm_load_ps(ctx.v9.f32), simde_mm_load_ps(ctx.v0.f32), ctx.vscr.nj));
	// vor v9,v7,v7
	simde_mm_store_si128((simde__m128i*)ctx.v9.u8, simde_mm_load_si128((simde__m128i*)ctx.v7.u8));
	// vmsum3fp128 v0,v11,v11
	simde_mm_store_ps(ctx.v0.f32, rex::ppc::simd::DotProduct3(simde_mm_load_ps(ctx.v11.f32), simde_mm_load_ps(ctx.v11.f32), ctx.vscr.nj));
	// vrsqrtefp v13,v0
	simde_mm_store_ps(ctx.v13.f32, rex::ppc::simd::ReciprocalSqrtEstimate(simde_mm_load_ps(ctx.v0.f32), ctx.vscr.nj));
	// vmulfp128 v6,v13,v13
	simde_mm_store_ps(ctx.v6.f32, simde_mm_mul_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_load_ps(ctx.v13.f32)));
	// addi r11,r24,256
	ctx.r11.s64 = ctx.r24.s64 + 256;
	// vmulfp128 v7,v0,v7
	simde_mm_store_ps(ctx.v7.f32, simde_mm_mul_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v7.f32)));
	// addi r10,r24,240
	ctx.r10.s64 = ctx.r24.s64 + 240;
	// vcmpeqfp v10,v0,v8
	simde_mm_store_ps(ctx.v10.f32, simde_mm_cmpeq_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v8.f32)));
	// addi r9,r24,224
	ctx.r9.s64 = ctx.r24.s64 + 224;
	// vcfsx v12,v12,1
	simde_mm_store_ps(ctx.v12.f32, simde_mm_mul_ps(simde_mm_cvtepi32_ps(simde_mm_load_si128((simde__m128i*)ctx.v12.u32)), simde_mm_castsi128_ps(simde_mm_set1_epi32(int(0x3F000000)))));
	// vnmsubfp v9,v7,v6,v9
	simde_mm_store_ps(ctx.v9.f32, rex::ppc::simd::NegativeMultiplySubtract(simde_mm_load_ps(ctx.v7.f32), simde_mm_load_ps(ctx.v6.f32), simde_mm_load_ps(ctx.v9.f32), ctx.vscr.nj));
	// vmaddfp v13,v13,v9,v13
	simde_mm_store_ps(ctx.v13.f32, rex::ppc::simd::MultiplyAdd(simde_mm_load_ps(ctx.v13.f32), simde_mm_load_ps(ctx.v9.f32), simde_mm_load_ps(ctx.v13.f32), ctx.vscr.nj));
	// vmulfp128 v13,v11,v13
	simde_mm_store_ps(ctx.v13.f32, simde_mm_mul_ps(simde_mm_load_ps(ctx.v11.f32), simde_mm_load_ps(ctx.v13.f32)));
	// vsel v10,v13,v0,v10
	simde_mm_store_si128((simde__m128i*)ctx.v10.u8, simde_mm_or_si128(simde_mm_andnot_si128(simde_mm_load_si128((simde__m128i*)ctx.v10.u8), simde_mm_load_si128((simde__m128i*)ctx.v13.u8)), simde_mm_and_si128(simde_mm_load_si128((simde__m128i*)ctx.v10.u8), simde_mm_load_si128((simde__m128i*)ctx.v0.u8))));
	// stvx v10,r0,r3
	ea = (ctx.r3.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v10.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lvx128 v0,r0,r11
	ea = (ctx.r11.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// li r11,8
	ctx.r11.s64 = 8;
	// lvx128 v13,r0,r10
	ea = (ctx.r10.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vpermwi128 v11,v0,135
	simde_mm_store_si128((simde__m128i*)ctx.v11.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), 0x78));
	// vpermwi128 v10,v13,99
	simde_mm_store_si128((simde__m128i*)ctx.v10.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), 0x9C));
	// addi r10,r24,224
	ctx.r10.s64 = ctx.r24.s64 + 224;
	// vpermwi128 v9,v0,99
	simde_mm_store_si128((simde__m128i*)ctx.v9.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), 0x9C));
	// vpermwi128 v13,v13,135
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), 0x78));
	// vmulfp128 v0,v10,v11
	simde_mm_store_ps(ctx.v0.f32, simde_mm_mul_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v11.f32)));
	// vnmsubfp v11,v13,v9,v0
	simde_mm_store_ps(ctx.v11.f32, rex::ppc::simd::NegativeMultiplySubtract(simde_mm_load_ps(ctx.v13.f32), simde_mm_load_ps(ctx.v9.f32), simde_mm_load_ps(ctx.v0.f32), ctx.vscr.nj));
	// vmsum3fp128 v0,v11,v11
	simde_mm_store_ps(ctx.v0.f32, rex::ppc::simd::DotProduct3(simde_mm_load_ps(ctx.v11.f32), simde_mm_load_ps(ctx.v11.f32), ctx.vscr.nj));
	// vrsqrtefp v13,v0
	simde_mm_store_ps(ctx.v13.f32, rex::ppc::simd::ReciprocalSqrtEstimate(simde_mm_load_ps(ctx.v0.f32), ctx.vscr.nj));
	// vmulfp128 v9,v0,v12
	simde_mm_store_ps(ctx.v9.f32, simde_mm_mul_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v12.f32)));
	// vcmpeqfp v10,v0,v8
	simde_mm_store_ps(ctx.v10.f32, simde_mm_cmpeq_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v8.f32)));
	// vmulfp128 v7,v13,v13
	simde_mm_store_ps(ctx.v7.f32, simde_mm_mul_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_load_ps(ctx.v13.f32)));
	// vnmsubfp v12,v9,v7,v12
	simde_mm_store_ps(ctx.v12.f32, rex::ppc::simd::NegativeMultiplySubtract(simde_mm_load_ps(ctx.v9.f32), simde_mm_load_ps(ctx.v7.f32), simde_mm_load_ps(ctx.v12.f32), ctx.vscr.nj));
	// vmaddfp v13,v13,v12,v13
	simde_mm_store_ps(ctx.v13.f32, rex::ppc::simd::MultiplyAdd(simde_mm_load_ps(ctx.v13.f32), simde_mm_load_ps(ctx.v12.f32), simde_mm_load_ps(ctx.v13.f32), ctx.vscr.nj));
	// vmulfp128 v13,v11,v13
	simde_mm_store_ps(ctx.v13.f32, simde_mm_mul_ps(simde_mm_load_ps(ctx.v11.f32), simde_mm_load_ps(ctx.v13.f32)));
	// vsel v10,v13,v0,v10
	simde_mm_store_si128((simde__m128i*)ctx.v10.u8, simde_mm_or_si128(simde_mm_andnot_si128(simde_mm_load_si128((simde__m128i*)ctx.v10.u8), simde_mm_load_si128((simde__m128i*)ctx.v13.u8)), simde_mm_and_si128(simde_mm_load_si128((simde__m128i*)ctx.v10.u8), simde_mm_load_si128((simde__m128i*)ctx.v0.u8))));
	// stvx v10,r0,r9
	ea = (ctx.r9.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v10.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r9,r24,368
	ctx.r9.s64 = ctx.r24.s64 + 368;
	// stfs f31,268(r24)
	ctx.fpscr.DisableFlushModeUnconditional();
	temp.f32 = f32(ctx.f31.f64);
	REX_STORE_U32(ctx.r24.u32 + 268, temp.u32);
	// stfs f31,252(r24)
	temp.f32 = f32(ctx.f31.f64);
	REX_STORE_U32(ctx.r24.u32 + 252, temp.u32);
	// stfs f31,236(r24)
	temp.f32 = f32(ctx.f31.f64);
	REX_STORE_U32(ctx.r24.u32 + 236, temp.u32);
	// mtctr r11
	ctx.ctr.u64 = ctx.r11.u64;
loc_826017FC:
	// ld r8,0(r10)
	ctx.r8.u64 = REX_LOAD_U64(ctx.r10.u32 + 0);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// std r8,0(r9)
	REX_STORE_U64(ctx.r9.u32 + 0, ctx.r8.u64);
	// addi r9,r9,8
	ctx.r9.s64 = ctx.r9.s64 + 8;
	// bdnz 0x826017fc
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_826017FC;
	// addi r11,r24,224
	ctx.r11.s64 = ctx.r24.s64 + 224;
	// addi r10,r24,304
	ctx.r10.s64 = ctx.r24.s64 + 304;
	// li r9,8
	ctx.r9.s64 = 8;
	// mtctr r9
	ctx.ctr.u64 = ctx.r9.u64;
loc_82601820:
	// ld r7,0(r11)
	ctx.r7.u64 = REX_LOAD_U64(ctx.r11.u32 + 0);
	// addi r11,r11,8
	ctx.r11.s64 = ctx.r11.s64 + 8;
	// std r7,0(r10)
	REX_STORE_U64(ctx.r10.u32 + 0, ctx.r7.u64);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// bdnz 0x82601820
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_82601820;
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// stfs f31,400(r1)
	ctx.fpscr.DisableFlushMode();
	temp.f32 = f32(ctx.f31.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 400, temp.u32);
	// addi r6,r1,408
	ctx.r6.s64 = ctx.r1.s64 + 408;
	// stfs f31,344(r1)
	temp.f32 = f32(ctx.f31.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 344, temp.u32);
	// addi r5,r1,352
	ctx.r5.s64 = ctx.r1.s64 + 352;
	// stfs f31,408(r1)
	temp.f32 = f32(ctx.f31.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 408, temp.u32);
	// addi r4,r1,344
	ctx.r4.s64 = ctx.r1.s64 + 344;
	// addi r3,r1,400
	ctx.r3.s64 = ctx.r1.s64 + 400;
	// lfs f0,-12976(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -12976);
	ctx.f0.f64 = f64(temp.f32);
	// addi r11,r24,352
	ctx.r11.s64 = ctx.r24.s64 + 352;
	// stfs f0,352(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 352, temp.u32);
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// lvlx v12,0,r5
	temp.u32 = ctx.r5.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r5,r24,288
	ctx.r5.s64 = ctx.r24.s64 + 288;
	// lvlx v0,0,r6
	temp.u32 = ctx.r6.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r9,r1,424
	ctx.r9.s64 = ctx.r1.s64 + 424;
	// lvlx v11,0,r3
	temp.u32 = ctx.r3.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v0,v12,4,3
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v12.f32), 57), 4));
	// lvlx v13,0,r4
	temp.u32 = ctx.r4.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r8,r1,368
	ctx.r8.s64 = ctx.r1.s64 + 368;
	// vrlimi128 v13,v11,4,3
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v11.f32), 57), 4));
	// lvx128 v22,r0,r11
	ea = (ctx.r11.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v22.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r7,r1,416
	ctx.r7.s64 = ctx.r1.s64 + 416;
	// addi r6,r1,360
	ctx.r6.s64 = ctx.r1.s64 + 360;
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// vaddfp v21,v22,v0
	ctx.fpscr.SetFlushMode(ctx.vscr.nj);
	simde_mm_store_ps(ctx.v21.f32, simde_mm_add_ps(simde_mm_load_ps(ctx.v22.f32), simde_mm_load_ps(ctx.v0.f32)));
	// stvx v21,r0,r11
	ea = (ctx.r11.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v21.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lis r11,-31977
	ctx.r11.s64 = -2095644672;
	// lvx128 v0,r0,r5
	ea = (ctx.r5.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r11,r11,1344
	ctx.r11.s64 = ctx.r11.s64 + 1344;
	// lfs f0,-13960(r10)
	ctx.fpscr.DisableFlushModeUnconditional();
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -13960);
	ctx.f0.f64 = f64(temp.f32);
	// stfs f0,368(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 368, temp.u32);
	// lis r10,-32225
	ctx.r10.s64 = -2111897600;
	// stfs f31,360(r1)
	temp.f32 = f32(ctx.f31.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 360, temp.u32);
	// stfs f31,416(r1)
	temp.f32 = f32(ctx.f31.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 416, temp.u32);
	// stfs f31,424(r1)
	temp.f32 = f32(ctx.f31.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 424, temp.u32);
	// stvx v0,r0,r11
	ea = (ctx.r11.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lvlx v0,0,r9
	temp.u32 = ctx.r9.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v12,0,r8
	temp.u32 = ctx.r8.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v13,0,r7
	temp.u32 = ctx.r7.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v0,v12,4,3
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v12.f32), 57), 4));
	// lvlx v11,0,r6
	temp.u32 = ctx.r6.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v13,v11,4,3
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v11.f32), 57), 4));
	// lfs f0,-32604(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -32604);
	ctx.f0.f64 = f64(temp.f32);
	// stfs f0,32(r11)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r11.u32 + 32, temp.u32);
	// lis r10,-31952
	ctx.r10.s64 = -2094006272;
	// addi r10,r10,6464
	ctx.r10.s64 = ctx.r10.s64 + 6464;
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// li r12,16
	ctx.r12.s64 = 16;
	// stvx v0,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lwz r11,448(r24)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r24.u32 + 448);
	// cmpwi cr6,r11,0
	ctx.cr6.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// blt cr6,0x82601928
	if (ctx.cr6.lt) goto loc_82601928;
	// rlwinm r9,r11,1,0,30
	ctx.r9.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 1) & 0xFFFFFFFE;
	// add r4,r11,r9
	ctx.r4.u64 = ctx.r11.u64 + ctx.r9.u64;
	// rlwinm r11,r4,6,0,25
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r4.u32 | (ctx.r4.u64 << 32), 6) & 0xFFFFFFC0;
	// add r11,r11,r10
	ctx.r11.u64 = ctx.r11.u64 + ctx.r10.u64;
	// lwz r3,128(r11)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r11.u32 + 128);
	// cmplwi cr6,r3,0
	ctx.cr6.Compare<u32>(ctx.r3.u32, 0, ctx.xer);
	// beq cr6,0x82601928
	if (ctx.cr6.eq) goto loc_82601928;
	// stw r14,168(r11)
	REX_STORE_U32(ctx.r11.u32 + 168, ctx.r14.u32);
loc_82601928:
	// lwz r11,448(r24)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r24.u32 + 448);
	// cmpwi cr6,r11,0
	ctx.cr6.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// blt cr6,0x8260194c
	if (ctx.cr6.lt) goto loc_8260194C;
	// rlwinm r9,r11,1,0,30
	ctx.r9.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 1) & 0xFFFFFFFE;
	// addi r8,r24,304
	ctx.r8.s64 = ctx.r24.s64 + 304;
	// add r7,r11,r9
	ctx.r7.u64 = ctx.r11.u64 + ctx.r9.u64;
	// rlwinm r11,r7,6,0,25
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r7.u32 | (ctx.r7.u64 << 32), 6) & 0xFFFFFFC0;
	// add r11,r11,r10
	ctx.r11.u64 = ctx.r11.u64 + ctx.r10.u64;
	// stw r8,140(r11)
	REX_STORE_U32(ctx.r11.u32 + 140, ctx.r8.u32);
loc_8260194C:
	// vupkd3d128 v0,v8,4
	vTemp.s32[3] = ctx.v8.s16[1] == -32768 ? 0x7FC00000 : 0x40400000 + ctx.v8.s16[1];
	vTemp.s32[2] = ctx.v8.s16[0] == -32768 ? 0x7FC00000 : 0x40400000 + ctx.v8.s16[0];
	vTemp.f32[1] = 0.0f;
	vTemp.f32[0] = 1.0f;
	ctx.v0 = vTemp;
	// addi r6,r1,928
	ctx.r6.s64 = ctx.r1.s64 + 928;
	// addi r10,r1,2432
	ctx.r10.s64 = ctx.r1.s64 + 2432;
	// addi r11,r1,928
	ctx.r11.s64 = ctx.r1.s64 + 928;
	// li r9,8
	ctx.r9.s64 = 8;
	// vpermwi128 v20,v0,234
	simde_mm_store_si128((simde__m128i*)ctx.v20.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), 0x15));
	// vpermwi128 v19,v0,186
	simde_mm_store_si128((simde__m128i*)ctx.v19.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), 0x45));
	// vpermwi128 v18,v0,174
	simde_mm_store_si128((simde__m128i*)ctx.v18.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), 0x51));
	// vpermwi128 v17,v0,171
	simde_mm_store_si128((simde__m128i*)ctx.v17.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), 0x54));
	// stvx v20,r0,r6
	ea = (ctx.r6.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v20.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r5,r1,944
	ctx.r5.s64 = ctx.r1.s64 + 944;
	// stvx v19,r0,r5
	ea = (ctx.r5.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v19.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r4,r1,960
	ctx.r4.s64 = ctx.r1.s64 + 960;
	// stvx v18,r0,r4
	ea = (ctx.r4.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v18.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r3,r1,976
	ctx.r3.s64 = ctx.r1.s64 + 976;
	// stvx v17,r0,r3
	ea = (ctx.r3.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v17.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// mtctr r9
	ctx.ctr.u64 = ctx.r9.u64;
loc_82601990:
	// ld r9,0(r11)
	ctx.r9.u64 = REX_LOAD_U64(ctx.r11.u32 + 0);
	// addi r11,r11,8
	ctx.r11.s64 = ctx.r11.s64 + 8;
	// std r9,0(r10)
	REX_STORE_U64(ctx.r10.u32 + 0, ctx.r9.u64);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// bdnz 0x82601990
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_82601990;
	// addi r10,r24,160
	ctx.r10.s64 = ctx.r24.s64 + 160;
	// addi r11,r1,928
	ctx.r11.s64 = ctx.r1.s64 + 928;
	// li r9,8
	ctx.r9.s64 = 8;
	// mtctr r9
	ctx.ctr.u64 = ctx.r9.u64;
loc_826019B4:
	// ld r8,0(r11)
	ctx.r8.u64 = REX_LOAD_U64(ctx.r11.u32 + 0);
	// addi r11,r11,8
	ctx.r11.s64 = ctx.r11.s64 + 8;
	// std r8,0(r10)
	REX_STORE_U64(ctx.r10.u32 + 0, ctx.r8.u64);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// bdnz 0x826019b4
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_826019B4;
	// lwz r11,0(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// lis r10,-31912
	ctx.r10.s64 = -2091384832;
	// rlwinm r7,r11,0,30,30
	ctx.r7.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 0) & 0x2;
	// addi r9,r10,-7264
	ctx.r9.s64 = ctx.r10.s64 + -7264;
	// cmplwi cr6,r7,0
	ctx.cr6.Compare<u32>(ctx.r7.u32, 0, ctx.xer);
	// bne cr6,0x82601a44
	if (!ctx.cr6.eq) goto loc_82601A44;
	// ori r11,r11,2
	ctx.r11.u64 = ctx.r11.u64 | 2;
	// lfs f0,160(r19)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r19.u32 + 160);
	ctx.f0.f64 = f64(temp.f32);
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// stfs f0,376(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 376, temp.u32);
	// addi r6,r1,440
	ctx.r6.s64 = ctx.r1.s64 + 440;
	// stfs f30,432(r1)
	temp.f32 = f32(ctx.f30.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 432, temp.u32);
	// addi r5,r1,384
	ctx.r5.s64 = ctx.r1.s64 + 384;
	// addi r4,r1,376
	ctx.r4.s64 = ctx.r1.s64 + 376;
	// stw r11,0(r31)
	REX_STORE_U32(ctx.r31.u32 + 0, ctx.r11.u32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// addi r3,r1,432
	ctx.r3.s64 = ctx.r1.s64 + 432;
	// lfs f0,-14684(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -14684);
	ctx.f0.f64 = f64(temp.f32);
	// stfs f0,384(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 384, temp.u32);
	// lfs f0,-14432(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -14432);
	ctx.f0.f64 = f64(temp.f32);
	// stfs f0,440(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 440, temp.u32);
	// lvlx v0,0,r6
	temp.u32 = ctx.r6.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v12,0,r5
	temp.u32 = ctx.r5.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v13,0,r4
	temp.u32 = ctx.r4.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v0,v12,4,3
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v12.f32), 57), 4));
	// lvlx v11,0,r3
	temp.u32 = ctx.r3.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v13,v11,4,3
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v11.f32), 57), 4));
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// vor128 v127,v0,v0
	simde_mm_store_si128((simde__m128i*)ctx.v127.u8, simde_mm_load_si128((simde__m128i*)ctx.v0.u8));
	// stvx128 v127,r0,r9
	ea = (ctx.r9.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v127.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// b 0x82601a48
	goto loc_82601A48;
loc_82601A44:
	// lvx128 v127,r0,r9
	ea = (ctx.r9.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v127.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
loc_82601A48:
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// addi r3,r1,2048
	ctx.r3.s64 = ctx.r1.s64 + 2048;
	// lfs f1,-6600(r11)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -6600);
	ctx.f1.f64 = f64(temp.f32);
	// bl 0x82312428
	ctx.lr = 0x82601A58;
	sub_82312428(ctx, base);
	// mr r11,r3
	ctx.r11.u64 = ctx.r3.u64;
	// addi r9,r1,2112
	ctx.r9.s64 = ctx.r1.s64 + 2112;
	// li r8,8
	ctx.r8.s64 = 8;
	// mr r10,r11
	ctx.r10.u64 = ctx.r11.u64;
	// mtctr r8
	ctx.ctr.u64 = ctx.r8.u64;
loc_82601A6C:
	// ld r8,0(r10)
	ctx.r8.u64 = REX_LOAD_U64(ctx.r10.u32 + 0);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// std r8,0(r9)
	REX_STORE_U64(ctx.r9.u32 + 0, ctx.r8.u64);
	// addi r9,r9,8
	ctx.r9.s64 = ctx.r9.s64 + 8;
	// bdnz 0x82601a6c
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_82601A6C;
	// addi r8,r24,160
	ctx.r8.s64 = ctx.r24.s64 + 160;
	// addi r10,r1,208
	ctx.r10.s64 = ctx.r1.s64 + 208;
	// li r9,8
	ctx.r9.s64 = 8;
	// mtctr r9
	ctx.ctr.u64 = ctx.r9.u64;
loc_82601A90:
	// ld r7,0(r11)
	ctx.r7.u64 = REX_LOAD_U64(ctx.r11.u32 + 0);
	// addi r11,r11,8
	ctx.r11.s64 = ctx.r11.s64 + 8;
	// std r7,0(r10)
	REX_STORE_U64(ctx.r10.u32 + 0, ctx.r7.u64);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// bdnz 0x82601a90
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_82601A90;
	// addi r10,r1,128
	ctx.r10.s64 = ctx.r1.s64 + 128;
	// mr r11,r8
	ctx.r11.u64 = ctx.r8.u64;
	// li r9,8
	ctx.r9.s64 = 8;
	// mtctr r9
	ctx.ctr.u64 = ctx.r9.u64;
loc_82601AB4:
	// ld r6,0(r11)
	ctx.r6.u64 = REX_LOAD_U64(ctx.r11.u32 + 0);
	// addi r11,r11,8
	ctx.r11.s64 = ctx.r11.s64 + 8;
	// std r6,0(r10)
	REX_STORE_U64(ctx.r10.u32 + 0, ctx.r6.u64);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// bdnz 0x82601ab4
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_82601AB4;
	// addi r5,r1,240
	ctx.r5.s64 = ctx.r1.s64 + 240;
	// addi r4,r1,208
	ctx.r4.s64 = ctx.r1.s64 + 208;
	// addi r3,r1,256
	ctx.r3.s64 = ctx.r1.s64 + 256;
	// addi r11,r1,224
	ctx.r11.s64 = ctx.r1.s64 + 224;
	// addi r10,r1,128
	ctx.r10.s64 = ctx.r1.s64 + 128;
	// lvx128 v0,r0,r5
	ea = (ctx.r5.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r9,r1,144
	ctx.r9.s64 = ctx.r1.s64 + 144;
	// lvx128 v11,r0,r4
	ea = (ctx.r4.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r7,r1,160
	ctx.r7.s64 = ctx.r1.s64 + 160;
	// lvx128 v9,r0,r3
	ea = (ctx.r3.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v9.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vmrghw v13,v11,v0
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), simde_mm_load_si128((simde__m128i*)ctx.v11.u32)));
	// lvx128 v8,r0,r11
	ea = (ctx.r11.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v8.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vmrglw v11,v11,v0
	simde_mm_store_si128((simde__m128i*)ctx.v11.u32, simde_mm_unpacklo_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), simde_mm_load_si128((simde__m128i*)ctx.v11.u32)));
	// vmrghw v12,v8,v9
	simde_mm_store_si128((simde__m128i*)ctx.v12.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v9.u32), simde_mm_load_si128((simde__m128i*)ctx.v8.u32)));
	// lvx128 v10,r0,r10
	ea = (ctx.r10.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v10.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vmrglw v7,v8,v9
	simde_mm_store_si128((simde__m128i*)ctx.v7.u32, simde_mm_unpacklo_epi32(simde_mm_load_si128((simde__m128i*)ctx.v9.u32), simde_mm_load_si128((simde__m128i*)ctx.v8.u32)));
	// lvx128 v9,r0,r9
	ea = (ctx.r9.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v9.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r6,r1,176
	ctx.r6.s64 = ctx.r1.s64 + 176;
	// lvx128 v8,r0,r7
	ea = (ctx.r7.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v8.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r5,r1,1504
	ctx.r5.s64 = ctx.r1.s64 + 1504;
	// vmrghw v0,v13,v12
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v12.u32), simde_mm_load_si128((simde__m128i*)ctx.v13.u32)));
	// mr r10,r8
	ctx.r10.u64 = ctx.r8.u64;
	// vmrglw v13,v13,v12
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_unpacklo_epi32(simde_mm_load_si128((simde__m128i*)ctx.v12.u32), simde_mm_load_si128((simde__m128i*)ctx.v13.u32)));
	// addi r11,r1,1504
	ctx.r11.s64 = ctx.r1.s64 + 1504;
	// vmrghw v12,v11,v7
	simde_mm_store_si128((simde__m128i*)ctx.v12.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v7.u32), simde_mm_load_si128((simde__m128i*)ctx.v11.u32)));
	// li r9,8
	ctx.r9.s64 = 8;
	// vmrglw v11,v11,v7
	simde_mm_store_si128((simde__m128i*)ctx.v11.u32, simde_mm_unpacklo_epi32(simde_mm_load_si128((simde__m128i*)ctx.v7.u32), simde_mm_load_si128((simde__m128i*)ctx.v11.u32)));
	// vmsum4fp128 v7,v10,v0
	ctx.fpscr.SetFlushMode(ctx.vscr.nj);
	simde_mm_store_ps(ctx.v7.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v0.f32), ctx.vscr.nj));
	// vmsum4fp128 v6,v10,v13
	simde_mm_store_ps(ctx.v6.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v13.f32), ctx.vscr.nj));
	// vmsum4fp128 v3,v10,v12
	simde_mm_store_ps(ctx.v3.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v12.f32), ctx.vscr.nj));
	// vmsum4fp128 v2,v10,v11
	simde_mm_store_ps(ctx.v2.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v11.f32), ctx.vscr.nj));
	// lvx128 v10,r0,r6
	ea = (ctx.r6.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v10.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vmsum4fp128 v5,v9,v0
	simde_mm_store_ps(ctx.v5.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v9.f32), simde_mm_load_ps(ctx.v0.f32), ctx.vscr.nj));
	// vmsum4fp128 v4,v9,v13
	simde_mm_store_ps(ctx.v4.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v9.f32), simde_mm_load_ps(ctx.v13.f32), ctx.vscr.nj));
	// vmsum4fp128 v1,v9,v12
	simde_mm_store_ps(ctx.v1.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v9.f32), simde_mm_load_ps(ctx.v12.f32), ctx.vscr.nj));
	// vmsum4fp128 v9,v9,v11
	simde_mm_store_ps(ctx.v9.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v9.f32), simde_mm_load_ps(ctx.v11.f32), ctx.vscr.nj));
	// vmsum4fp128 v31,v8,v0
	simde_mm_store_ps(ctx.v31.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v8.f32), simde_mm_load_ps(ctx.v0.f32), ctx.vscr.nj));
	// vmsum4fp128 v30,v8,v12
	simde_mm_store_ps(ctx.v30.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v8.f32), simde_mm_load_ps(ctx.v12.f32), ctx.vscr.nj));
	// vmsum4fp128 v29,v8,v13
	simde_mm_store_ps(ctx.v29.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v8.f32), simde_mm_load_ps(ctx.v13.f32), ctx.vscr.nj));
	// vmsum4fp128 v8,v8,v11
	simde_mm_store_ps(ctx.v8.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v8.f32), simde_mm_load_ps(ctx.v11.f32), ctx.vscr.nj));
	// vmsum4fp128 v28,v10,v0
	simde_mm_store_ps(ctx.v28.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v0.f32), ctx.vscr.nj));
	// vmsum4fp128 v27,v10,v13
	simde_mm_store_ps(ctx.v27.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v13.f32), ctx.vscr.nj));
	// vmsum4fp128 v26,v10,v11
	simde_mm_store_ps(ctx.v26.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v11.f32), ctx.vscr.nj));
	// vmsum4fp128 v12,v10,v12
	simde_mm_store_ps(ctx.v12.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v12.f32), ctx.vscr.nj));
	// vmrghw v0,v7,v3
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v3.u32), simde_mm_load_si128((simde__m128i*)ctx.v7.u32)));
	// vmrghw v13,v6,v2
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v2.u32), simde_mm_load_si128((simde__m128i*)ctx.v6.u32)));
	// vmrghw v11,v5,v1
	simde_mm_store_si128((simde__m128i*)ctx.v11.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v1.u32), simde_mm_load_si128((simde__m128i*)ctx.v5.u32)));
	// vmrghw v16,v0,v13
	simde_mm_store_si128((simde__m128i*)ctx.v16.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), simde_mm_load_si128((simde__m128i*)ctx.v0.u32)));
	// vmrghw v10,v4,v9
	simde_mm_store_si128((simde__m128i*)ctx.v10.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v9.u32), simde_mm_load_si128((simde__m128i*)ctx.v4.u32)));
	// vmrghw v9,v31,v30
	simde_mm_store_si128((simde__m128i*)ctx.v9.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v30.u32), simde_mm_load_si128((simde__m128i*)ctx.v31.u32)));
	// vmrghw v8,v29,v8
	simde_mm_store_si128((simde__m128i*)ctx.v8.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v8.u32), simde_mm_load_si128((simde__m128i*)ctx.v29.u32)));
	// vmrghw v15,v11,v10
	simde_mm_store_si128((simde__m128i*)ctx.v15.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v10.u32), simde_mm_load_si128((simde__m128i*)ctx.v11.u32)));
	// stvx v16,r0,r5
	ea = (ctx.r5.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v16.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r4,r1,1520
	ctx.r4.s64 = ctx.r1.s64 + 1520;
	// vmrghw v14,v9,v8
	simde_mm_store_si128((simde__m128i*)ctx.v14.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v8.u32), simde_mm_load_si128((simde__m128i*)ctx.v9.u32)));
	// vmrghw v0,v28,v12
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v12.u32), simde_mm_load_si128((simde__m128i*)ctx.v28.u32)));
	// vmrghw v13,v27,v26
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v26.u32), simde_mm_load_si128((simde__m128i*)ctx.v27.u32)));
	// stvx v15,r0,r4
	ea = (ctx.r4.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v15.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r3,r1,1536
	ctx.r3.s64 = ctx.r1.s64 + 1536;
	// vmrghw128 v63,v0,v13
	simde_mm_store_si128((simde__m128i*)ctx.v63.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), simde_mm_load_si128((simde__m128i*)ctx.v0.u32)));
	// stvx v14,r0,r3
	ea = (ctx.r3.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v14.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r8,r1,1552
	ctx.r8.s64 = ctx.r1.s64 + 1552;
	// stvx128 v63,r0,r8
	ea = (ctx.r8.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// mtctr r9
	ctx.ctr.u64 = ctx.r9.u64;
loc_82601BC8:
	// ld r7,0(r11)
	ctx.r7.u64 = REX_LOAD_U64(ctx.r11.u32 + 0);
	// addi r11,r11,8
	ctx.r11.s64 = ctx.r11.s64 + 8;
	// std r7,0(r10)
	REX_STORE_U64(ctx.r10.u32 + 0, ctx.r7.u64);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// bdnz 0x82601bc8
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_82601BC8;
	// addi r6,r24,208
	ctx.r6.s64 = ctx.r24.s64 + 208;
	// stvx128 v127,r0,r6
	ea = (ctx.r6.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v127.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
loc_82601BE4:
	// li r3,36
	ctx.r3.s64 = 36;
	// bl 0x825eda28
	ctx.lr = 0x82601BEC;
	sub_825EDA28(ctx, base);
	// cmpwi cr6,r3,0
	ctx.cr6.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// beq cr6,0x82602688
	if (ctx.cr6.eq) goto loc_82602688;
	// lbz r5,0(r30)
	ctx.r5.u64 = REX_LOAD_U8(ctx.r30.u32 + 0);
	// cmplwi cr6,r5,0
	ctx.cr6.Compare<u32>(ctx.r5.u32, 0, ctx.xer);
	// bne cr6,0x82602450
	if (!ctx.cr6.eq) goto loc_82602450;
	// vspltisw v5,0
	simde_mm_store_si128((simde__m128i*)ctx.v5.u32, simde_mm_set1_epi32(int(0x0)));
	// addi r7,r24,288
	ctx.r7.s64 = ctx.r24.s64 + 288;
	// addi r4,r1,784
	ctx.r4.s64 = ctx.r1.s64 + 784;
	// addi r10,r1,2240
	ctx.r10.s64 = ctx.r1.s64 + 2240;
	// addi r11,r1,736
	ctx.r11.s64 = ctx.r1.s64 + 736;
	// vupkd3d128 v0,v5,4
	vTemp.s32[3] = ctx.v5.s16[1] == -32768 ? 0x7FC00000 : 0x40400000 + ctx.v5.s16[1];
	vTemp.s32[2] = ctx.v5.s16[0] == -32768 ? 0x7FC00000 : 0x40400000 + ctx.v5.s16[0];
	vTemp.f32[1] = 0.0f;
	vTemp.f32[0] = 1.0f;
	ctx.v0 = vTemp;
	// li r9,8
	ctx.r9.s64 = 8;
	// lvx128 v13,r0,r7
	ea = (ctx.r7.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// stvx v5,r0,r4
	ea = (ctx.r4.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v5.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r3,r1,784
	ctx.r3.s64 = ctx.r1.s64 + 784;
	// vpermwi128 v11,v0,234
	simde_mm_store_si128((simde__m128i*)ctx.v11.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), 0x15));
	// vpermwi128 v9,v0,186
	simde_mm_store_si128((simde__m128i*)ctx.v9.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), 0x45));
	// vpermwi128 v8,v0,174
	simde_mm_store_si128((simde__m128i*)ctx.v8.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), 0x51));
	// stvx v0,r0,r3
	ea = (ctx.r3.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r8,r1,736
	ctx.r8.s64 = ctx.r1.s64 + 736;
	// vrlimi128 v0,v13,14,0
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 228), 14));
	// stvx v11,r0,r8
	ea = (ctx.r8.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v11.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r6,r1,752
	ctx.r6.s64 = ctx.r1.s64 + 752;
	// stvx v9,r0,r6
	ea = (ctx.r6.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v9.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r5,r1,768
	ctx.r5.s64 = ctx.r1.s64 + 768;
	// stvx v8,r0,r5
	ea = (ctx.r5.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v8.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r4,r1,784
	ctx.r4.s64 = ctx.r1.s64 + 784;
	// stvx v0,r0,r4
	ea = (ctx.r4.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// mtctr r9
	ctx.ctr.u64 = ctx.r9.u64;
loc_82601C60:
	// ld r3,0(r11)
	ctx.r3.u64 = REX_LOAD_U64(ctx.r11.u32 + 0);
	// addi r11,r11,8
	ctx.r11.s64 = ctx.r11.s64 + 8;
	// std r3,0(r10)
	REX_STORE_U64(ctx.r10.u32 + 0, ctx.r3.u64);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// bdnz 0x82601c60
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_82601C60;
	// addi r9,r24,224
	ctx.r9.s64 = ctx.r24.s64 + 224;
	// addi r10,r1,128
	ctx.r10.s64 = ctx.r1.s64 + 128;
	// li r8,8
	ctx.r8.s64 = 8;
	// mr r11,r9
	ctx.r11.u64 = ctx.r9.u64;
	// mtctr r8
	ctx.ctr.u64 = ctx.r8.u64;
loc_82601C88:
	// ld r8,0(r11)
	ctx.r8.u64 = REX_LOAD_U64(ctx.r11.u32 + 0);
	// addi r11,r11,8
	ctx.r11.s64 = ctx.r11.s64 + 8;
	// std r8,0(r10)
	REX_STORE_U64(ctx.r10.u32 + 0, ctx.r8.u64);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// bdnz 0x82601c88
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_82601C88;
	// vmrghw v13,v11,v8
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v8.u32), simde_mm_load_si128((simde__m128i*)ctx.v11.u32)));
	// addi r6,r1,128
	ctx.r6.s64 = ctx.r1.s64 + 128;
	// vmrghw v12,v9,v0
	simde_mm_store_si128((simde__m128i*)ctx.v12.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), simde_mm_load_si128((simde__m128i*)ctx.v9.u32)));
	// addi r5,r1,144
	ctx.r5.s64 = ctx.r1.s64 + 144;
	// vmrglw v7,v9,v0
	simde_mm_store_si128((simde__m128i*)ctx.v7.u32, simde_mm_unpacklo_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), simde_mm_load_si128((simde__m128i*)ctx.v9.u32)));
	// addi r4,r1,160
	ctx.r4.s64 = ctx.r1.s64 + 160;
	// vmrglw v11,v11,v8
	simde_mm_store_si128((simde__m128i*)ctx.v11.u32, simde_mm_unpacklo_epi32(simde_mm_load_si128((simde__m128i*)ctx.v8.u32), simde_mm_load_si128((simde__m128i*)ctx.v11.u32)));
	// addi r3,r1,176
	ctx.r3.s64 = ctx.r1.s64 + 176;
	// addi r8,r1,1056
	ctx.r8.s64 = ctx.r1.s64 + 1056;
	// vmrghw v0,v13,v12
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v12.u32), simde_mm_load_si128((simde__m128i*)ctx.v13.u32)));
	// lvx128 v10,r0,r6
	ea = (ctx.r6.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v10.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vmrglw v13,v13,v12
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_unpacklo_epi32(simde_mm_load_si128((simde__m128i*)ctx.v12.u32), simde_mm_load_si128((simde__m128i*)ctx.v13.u32)));
	// lvx128 v9,r0,r5
	ea = (ctx.r5.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v9.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vmrghw v12,v11,v7
	simde_mm_store_si128((simde__m128i*)ctx.v12.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v7.u32), simde_mm_load_si128((simde__m128i*)ctx.v11.u32)));
	// lvx128 v8,r0,r4
	ea = (ctx.r4.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v8.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vmrglw v11,v11,v7
	simde_mm_store_si128((simde__m128i*)ctx.v11.u32, simde_mm_unpacklo_epi32(simde_mm_load_si128((simde__m128i*)ctx.v7.u32), simde_mm_load_si128((simde__m128i*)ctx.v11.u32)));
	// mr r10,r9
	ctx.r10.u64 = ctx.r9.u64;
	// vmsum4fp128 v7,v10,v0
	ctx.fpscr.SetFlushMode(ctx.vscr.nj);
	simde_mm_store_ps(ctx.v7.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v0.f32), ctx.vscr.nj));
	// addi r11,r1,1056
	ctx.r11.s64 = ctx.r1.s64 + 1056;
	// vmsum4fp128 v6,v10,v13
	simde_mm_store_ps(ctx.v6.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v13.f32), ctx.vscr.nj));
	// li r9,8
	ctx.r9.s64 = 8;
	// vmsum4fp128 v2,v10,v12
	simde_mm_store_ps(ctx.v2.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v12.f32), ctx.vscr.nj));
	// vmsum4fp128 v1,v10,v11
	simde_mm_store_ps(ctx.v1.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v11.f32), ctx.vscr.nj));
	// lvx128 v10,r0,r3
	ea = (ctx.r3.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v10.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vmsum4fp128 v4,v9,v0
	simde_mm_store_ps(ctx.v4.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v9.f32), simde_mm_load_ps(ctx.v0.f32), ctx.vscr.nj));
	// vmsum4fp128 v3,v9,v13
	simde_mm_store_ps(ctx.v3.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v9.f32), simde_mm_load_ps(ctx.v13.f32), ctx.vscr.nj));
	// vmsum4fp128 v31,v9,v12
	simde_mm_store_ps(ctx.v31.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v9.f32), simde_mm_load_ps(ctx.v12.f32), ctx.vscr.nj));
	// vmsum4fp128 v9,v9,v11
	simde_mm_store_ps(ctx.v9.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v9.f32), simde_mm_load_ps(ctx.v11.f32), ctx.vscr.nj));
	// vmsum4fp128 v30,v8,v0
	simde_mm_store_ps(ctx.v30.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v8.f32), simde_mm_load_ps(ctx.v0.f32), ctx.vscr.nj));
	// vmsum4fp128 v29,v8,v12
	simde_mm_store_ps(ctx.v29.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v8.f32), simde_mm_load_ps(ctx.v12.f32), ctx.vscr.nj));
	// vmsum4fp128 v28,v8,v13
	simde_mm_store_ps(ctx.v28.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v8.f32), simde_mm_load_ps(ctx.v13.f32), ctx.vscr.nj));
	// vmsum4fp128 v8,v8,v11
	simde_mm_store_ps(ctx.v8.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v8.f32), simde_mm_load_ps(ctx.v11.f32), ctx.vscr.nj));
	// vmsum4fp128 v27,v10,v0
	simde_mm_store_ps(ctx.v27.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v0.f32), ctx.vscr.nj));
	// vmsum4fp128 v26,v10,v13
	simde_mm_store_ps(ctx.v26.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v13.f32), ctx.vscr.nj));
	// vmsum4fp128 v25,v10,v11
	simde_mm_store_ps(ctx.v25.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v11.f32), ctx.vscr.nj));
	// vmsum4fp128 v12,v10,v12
	simde_mm_store_ps(ctx.v12.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v12.f32), ctx.vscr.nj));
	// vmrghw v0,v7,v2
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v2.u32), simde_mm_load_si128((simde__m128i*)ctx.v7.u32)));
	// vmrghw v13,v6,v1
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v1.u32), simde_mm_load_si128((simde__m128i*)ctx.v6.u32)));
	// vmrghw v11,v4,v31
	simde_mm_store_si128((simde__m128i*)ctx.v11.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v31.u32), simde_mm_load_si128((simde__m128i*)ctx.v4.u32)));
	// vmrghw128 v62,v0,v13
	simde_mm_store_si128((simde__m128i*)ctx.v62.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), simde_mm_load_si128((simde__m128i*)ctx.v0.u32)));
	// vmrghw v10,v3,v9
	simde_mm_store_si128((simde__m128i*)ctx.v10.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v9.u32), simde_mm_load_si128((simde__m128i*)ctx.v3.u32)));
	// vmrghw v9,v30,v29
	simde_mm_store_si128((simde__m128i*)ctx.v9.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v29.u32), simde_mm_load_si128((simde__m128i*)ctx.v30.u32)));
	// vmrghw v8,v28,v8
	simde_mm_store_si128((simde__m128i*)ctx.v8.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v8.u32), simde_mm_load_si128((simde__m128i*)ctx.v28.u32)));
	// vmrghw128 v61,v11,v10
	simde_mm_store_si128((simde__m128i*)ctx.v61.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v10.u32), simde_mm_load_si128((simde__m128i*)ctx.v11.u32)));
	// stvx128 v62,r0,r8
	ea = (ctx.r8.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v62.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r6,r1,1072
	ctx.r6.s64 = ctx.r1.s64 + 1072;
	// vmrghw128 v60,v9,v8
	simde_mm_store_si128((simde__m128i*)ctx.v60.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v8.u32), simde_mm_load_si128((simde__m128i*)ctx.v9.u32)));
	// vmrghw v0,v27,v12
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v12.u32), simde_mm_load_si128((simde__m128i*)ctx.v27.u32)));
	// vmrghw v13,v26,v25
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v25.u32), simde_mm_load_si128((simde__m128i*)ctx.v26.u32)));
	// stvx128 v61,r0,r6
	ea = (ctx.r6.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v61.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r5,r1,1088
	ctx.r5.s64 = ctx.r1.s64 + 1088;
	// vmrghw128 v59,v0,v13
	simde_mm_store_si128((simde__m128i*)ctx.v59.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), simde_mm_load_si128((simde__m128i*)ctx.v0.u32)));
	// stvx128 v60,r0,r5
	ea = (ctx.r5.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v60.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r4,r1,1104
	ctx.r4.s64 = ctx.r1.s64 + 1104;
	// stvx128 v59,r0,r4
	ea = (ctx.r4.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v59.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// mtctr r9
	ctx.ctr.u64 = ctx.r9.u64;
loc_82601D7C:
	// ld r3,0(r11)
	ctx.r3.u64 = REX_LOAD_U64(ctx.r11.u32 + 0);
	// addi r11,r11,8
	ctx.r11.s64 = ctx.r11.s64 + 8;
	// std r3,0(r10)
	REX_STORE_U64(ctx.r10.u32 + 0, ctx.r3.u64);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// bdnz 0x82601d7c
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_82601D7C;
	// addi r8,r1,656
	ctx.r8.s64 = ctx.r1.s64 + 656;
	// lvx128 v13,r0,r7
	ea = (ctx.r7.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vupkd3d128 v0,v5,4
	vTemp.s32[3] = ctx.v5.s16[1] == -32768 ? 0x7FC00000 : 0x40400000 + ctx.v5.s16[1];
	vTemp.s32[2] = ctx.v5.s16[0] == -32768 ? 0x7FC00000 : 0x40400000 + ctx.v5.s16[0];
	vTemp.f32[1] = 0.0f;
	vTemp.f32[0] = 1.0f;
	ctx.v0 = vTemp;
	// addi r10,r1,2368
	ctx.r10.s64 = ctx.r1.s64 + 2368;
	// addi r11,r1,608
	ctx.r11.s64 = ctx.r1.s64 + 608;
	// li r9,8
	ctx.r9.s64 = 8;
	// stvx v5,r0,r8
	ea = (ctx.r8.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v5.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r6,r1,656
	ctx.r6.s64 = ctx.r1.s64 + 656;
	// vpermwi128 v11,v0,234
	simde_mm_store_si128((simde__m128i*)ctx.v11.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), 0x15));
	// vpermwi128 v9,v0,186
	simde_mm_store_si128((simde__m128i*)ctx.v9.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), 0x45));
	// vpermwi128 v8,v0,174
	simde_mm_store_si128((simde__m128i*)ctx.v8.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), 0x51));
	// stvx v0,r0,r6
	ea = (ctx.r6.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r5,r1,608
	ctx.r5.s64 = ctx.r1.s64 + 608;
	// vrlimi128 v0,v13,14,0
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 228), 14));
	// stvx v11,r0,r5
	ea = (ctx.r5.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v11.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r4,r1,624
	ctx.r4.s64 = ctx.r1.s64 + 624;
	// stvx v9,r0,r4
	ea = (ctx.r4.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v9.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r3,r1,640
	ctx.r3.s64 = ctx.r1.s64 + 640;
	// stvx v8,r0,r3
	ea = (ctx.r3.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v8.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r8,r1,656
	ctx.r8.s64 = ctx.r1.s64 + 656;
	// stvx v0,r0,r8
	ea = (ctx.r8.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// mtctr r9
	ctx.ctr.u64 = ctx.r9.u64;
loc_82601DE8:
	// ld r6,0(r11)
	ctx.r6.u64 = REX_LOAD_U64(ctx.r11.u32 + 0);
	// addi r11,r11,8
	ctx.r11.s64 = ctx.r11.s64 + 8;
	// std r6,0(r10)
	REX_STORE_U64(ctx.r10.u32 + 0, ctx.r6.u64);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// bdnz 0x82601de8
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_82601DE8;
	// addi r9,r24,368
	ctx.r9.s64 = ctx.r24.s64 + 368;
	// addi r10,r1,128
	ctx.r10.s64 = ctx.r1.s64 + 128;
	// li r8,8
	ctx.r8.s64 = 8;
	// mr r11,r9
	ctx.r11.u64 = ctx.r9.u64;
	// mtctr r8
	ctx.ctr.u64 = ctx.r8.u64;
loc_82601E10:
	// ld r5,0(r11)
	ctx.r5.u64 = REX_LOAD_U64(ctx.r11.u32 + 0);
	// addi r11,r11,8
	ctx.r11.s64 = ctx.r11.s64 + 8;
	// std r5,0(r10)
	REX_STORE_U64(ctx.r10.u32 + 0, ctx.r5.u64);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// bdnz 0x82601e10
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_82601E10;
	// vmrghw v13,v11,v8
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v8.u32), simde_mm_load_si128((simde__m128i*)ctx.v11.u32)));
	// addi r4,r1,128
	ctx.r4.s64 = ctx.r1.s64 + 128;
	// vmrghw v12,v9,v0
	simde_mm_store_si128((simde__m128i*)ctx.v12.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), simde_mm_load_si128((simde__m128i*)ctx.v9.u32)));
	// addi r3,r1,144
	ctx.r3.s64 = ctx.r1.s64 + 144;
	// vmrglw v7,v9,v0
	simde_mm_store_si128((simde__m128i*)ctx.v7.u32, simde_mm_unpacklo_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), simde_mm_load_si128((simde__m128i*)ctx.v9.u32)));
	// addi r11,r1,160
	ctx.r11.s64 = ctx.r1.s64 + 160;
	// vmrglw v11,v11,v8
	simde_mm_store_si128((simde__m128i*)ctx.v11.u32, simde_mm_unpacklo_epi32(simde_mm_load_si128((simde__m128i*)ctx.v8.u32), simde_mm_load_si128((simde__m128i*)ctx.v11.u32)));
	// addi r10,r1,176
	ctx.r10.s64 = ctx.r1.s64 + 176;
	// addi r8,r1,1184
	ctx.r8.s64 = ctx.r1.s64 + 1184;
	// vmrghw v0,v13,v12
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v12.u32), simde_mm_load_si128((simde__m128i*)ctx.v13.u32)));
	// lvx128 v10,r0,r4
	ea = (ctx.r4.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v10.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vmrglw v13,v13,v12
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_unpacklo_epi32(simde_mm_load_si128((simde__m128i*)ctx.v12.u32), simde_mm_load_si128((simde__m128i*)ctx.v13.u32)));
	// lvx128 v9,r0,r3
	ea = (ctx.r3.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v9.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vmrghw v12,v11,v7
	simde_mm_store_si128((simde__m128i*)ctx.v12.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v7.u32), simde_mm_load_si128((simde__m128i*)ctx.v11.u32)));
	// lvx128 v8,r0,r11
	ea = (ctx.r11.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v8.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vmrglw v11,v11,v7
	simde_mm_store_si128((simde__m128i*)ctx.v11.u32, simde_mm_unpacklo_epi32(simde_mm_load_si128((simde__m128i*)ctx.v7.u32), simde_mm_load_si128((simde__m128i*)ctx.v11.u32)));
	// addi r11,r1,1184
	ctx.r11.s64 = ctx.r1.s64 + 1184;
	// vmsum4fp128 v7,v10,v0
	ctx.fpscr.SetFlushMode(ctx.vscr.nj);
	simde_mm_store_ps(ctx.v7.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v0.f32), ctx.vscr.nj));
	// vmsum4fp128 v6,v10,v13
	simde_mm_store_ps(ctx.v6.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v13.f32), ctx.vscr.nj));
	// vmsum4fp128 v2,v10,v12
	simde_mm_store_ps(ctx.v2.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v12.f32), ctx.vscr.nj));
	// vmsum4fp128 v1,v10,v11
	simde_mm_store_ps(ctx.v1.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v11.f32), ctx.vscr.nj));
	// lvx128 v10,r0,r10
	ea = (ctx.r10.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v10.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vmsum4fp128 v4,v9,v0
	simde_mm_store_ps(ctx.v4.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v9.f32), simde_mm_load_ps(ctx.v0.f32), ctx.vscr.nj));
	// mr r10,r9
	ctx.r10.u64 = ctx.r9.u64;
	// vmsum4fp128 v3,v9,v13
	simde_mm_store_ps(ctx.v3.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v9.f32), simde_mm_load_ps(ctx.v13.f32), ctx.vscr.nj));
	// li r9,8
	ctx.r9.s64 = 8;
	// vmsum4fp128 v31,v9,v12
	simde_mm_store_ps(ctx.v31.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v9.f32), simde_mm_load_ps(ctx.v12.f32), ctx.vscr.nj));
	// vmsum4fp128 v9,v9,v11
	simde_mm_store_ps(ctx.v9.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v9.f32), simde_mm_load_ps(ctx.v11.f32), ctx.vscr.nj));
	// vmsum4fp128 v30,v8,v0
	simde_mm_store_ps(ctx.v30.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v8.f32), simde_mm_load_ps(ctx.v0.f32), ctx.vscr.nj));
	// vmsum4fp128 v29,v8,v12
	simde_mm_store_ps(ctx.v29.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v8.f32), simde_mm_load_ps(ctx.v12.f32), ctx.vscr.nj));
	// vmsum4fp128 v28,v8,v13
	simde_mm_store_ps(ctx.v28.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v8.f32), simde_mm_load_ps(ctx.v13.f32), ctx.vscr.nj));
	// vmsum4fp128 v8,v8,v11
	simde_mm_store_ps(ctx.v8.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v8.f32), simde_mm_load_ps(ctx.v11.f32), ctx.vscr.nj));
	// vmsum4fp128 v27,v10,v0
	simde_mm_store_ps(ctx.v27.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v0.f32), ctx.vscr.nj));
	// vmsum4fp128 v26,v10,v13
	simde_mm_store_ps(ctx.v26.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v13.f32), ctx.vscr.nj));
	// vmsum4fp128 v25,v10,v11
	simde_mm_store_ps(ctx.v25.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v11.f32), ctx.vscr.nj));
	// vmsum4fp128 v12,v10,v12
	simde_mm_store_ps(ctx.v12.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v12.f32), ctx.vscr.nj));
	// vmrghw v0,v7,v2
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v2.u32), simde_mm_load_si128((simde__m128i*)ctx.v7.u32)));
	// vmrghw v13,v6,v1
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v1.u32), simde_mm_load_si128((simde__m128i*)ctx.v6.u32)));
	// vmrghw v11,v4,v31
	simde_mm_store_si128((simde__m128i*)ctx.v11.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v31.u32), simde_mm_load_si128((simde__m128i*)ctx.v4.u32)));
	// vmrghw128 v58,v0,v13
	simde_mm_store_si128((simde__m128i*)ctx.v58.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), simde_mm_load_si128((simde__m128i*)ctx.v0.u32)));
	// vmrghw v10,v3,v9
	simde_mm_store_si128((simde__m128i*)ctx.v10.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v9.u32), simde_mm_load_si128((simde__m128i*)ctx.v3.u32)));
	// vmrghw v9,v30,v29
	simde_mm_store_si128((simde__m128i*)ctx.v9.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v29.u32), simde_mm_load_si128((simde__m128i*)ctx.v30.u32)));
	// vmrghw v8,v28,v8
	simde_mm_store_si128((simde__m128i*)ctx.v8.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v8.u32), simde_mm_load_si128((simde__m128i*)ctx.v28.u32)));
	// vmrghw128 v57,v11,v10
	simde_mm_store_si128((simde__m128i*)ctx.v57.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v10.u32), simde_mm_load_si128((simde__m128i*)ctx.v11.u32)));
	// stvx128 v58,r0,r8
	ea = (ctx.r8.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v58.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r6,r1,1200
	ctx.r6.s64 = ctx.r1.s64 + 1200;
	// vmrghw128 v56,v9,v8
	simde_mm_store_si128((simde__m128i*)ctx.v56.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v8.u32), simde_mm_load_si128((simde__m128i*)ctx.v9.u32)));
	// vmrghw v0,v27,v12
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v12.u32), simde_mm_load_si128((simde__m128i*)ctx.v27.u32)));
	// vmrghw v13,v26,v25
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v25.u32), simde_mm_load_si128((simde__m128i*)ctx.v26.u32)));
	// stvx128 v57,r0,r6
	ea = (ctx.r6.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v57.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r5,r1,1216
	ctx.r5.s64 = ctx.r1.s64 + 1216;
	// vmrghw128 v55,v0,v13
	simde_mm_store_si128((simde__m128i*)ctx.v55.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), simde_mm_load_si128((simde__m128i*)ctx.v0.u32)));
	// stvx128 v56,r0,r5
	ea = (ctx.r5.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v56.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r4,r1,1232
	ctx.r4.s64 = ctx.r1.s64 + 1232;
	// stvx128 v55,r0,r4
	ea = (ctx.r4.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v55.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// mtctr r9
	ctx.ctr.u64 = ctx.r9.u64;
loc_82601F04:
	// ld r3,0(r11)
	ctx.r3.u64 = REX_LOAD_U64(ctx.r11.u32 + 0);
	// addi r11,r11,8
	ctx.r11.s64 = ctx.r11.s64 + 8;
	// std r3,0(r10)
	REX_STORE_U64(ctx.r10.u32 + 0, ctx.r3.u64);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// bdnz 0x82601f04
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_82601F04;
	// addi r8,r24,432
	ctx.r8.s64 = ctx.r24.s64 + 432;
	// vupkd3d128 v0,v5,4
	vTemp.s32[3] = ctx.v5.s16[1] == -32768 ? 0x7FC00000 : 0x40400000 + ctx.v5.s16[1];
	vTemp.s32[2] = ctx.v5.s16[0] == -32768 ? 0x7FC00000 : 0x40400000 + ctx.v5.s16[0];
	vTemp.f32[1] = 0.0f;
	vTemp.f32[0] = 1.0f;
	ctx.v0 = vTemp;
	// addi r6,r1,720
	ctx.r6.s64 = ctx.r1.s64 + 720;
	// addi r10,r1,2496
	ctx.r10.s64 = ctx.r1.s64 + 2496;
	// addi r11,r1,672
	ctx.r11.s64 = ctx.r1.s64 + 672;
	// vpermwi128 v11,v0,234
	simde_mm_store_si128((simde__m128i*)ctx.v11.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), 0x15));
	// li r9,8
	ctx.r9.s64 = 8;
	// lvx128 v13,r0,r8
	ea = (ctx.r8.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vpermwi128 v9,v0,186
	simde_mm_store_si128((simde__m128i*)ctx.v9.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), 0x45));
	// stvx v5,r0,r6
	ea = (ctx.r6.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v5.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r5,r1,720
	ctx.r5.s64 = ctx.r1.s64 + 720;
	// vpermwi128 v8,v0,174
	simde_mm_store_si128((simde__m128i*)ctx.v8.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), 0x51));
	// stvx v0,r0,r5
	ea = (ctx.r5.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r4,r1,672
	ctx.r4.s64 = ctx.r1.s64 + 672;
	// vrlimi128 v0,v13,14,0
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 228), 14));
	// stvx v11,r0,r4
	ea = (ctx.r4.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v11.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r3,r1,688
	ctx.r3.s64 = ctx.r1.s64 + 688;
	// stvx v9,r0,r3
	ea = (ctx.r3.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v9.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r8,r1,704
	ctx.r8.s64 = ctx.r1.s64 + 704;
	// stvx v8,r0,r8
	ea = (ctx.r8.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v8.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r6,r1,720
	ctx.r6.s64 = ctx.r1.s64 + 720;
	// stvx v0,r0,r6
	ea = (ctx.r6.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// mtctr r9
	ctx.ctr.u64 = ctx.r9.u64;
loc_82601F74:
	// ld r5,0(r11)
	ctx.r5.u64 = REX_LOAD_U64(ctx.r11.u32 + 0);
	// addi r11,r11,8
	ctx.r11.s64 = ctx.r11.s64 + 8;
	// std r5,0(r10)
	REX_STORE_U64(ctx.r10.u32 + 0, ctx.r5.u64);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// bdnz 0x82601f74
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_82601F74;
	// addi r9,r24,304
	ctx.r9.s64 = ctx.r24.s64 + 304;
	// addi r10,r1,128
	ctx.r10.s64 = ctx.r1.s64 + 128;
	// li r8,8
	ctx.r8.s64 = 8;
	// mr r11,r9
	ctx.r11.u64 = ctx.r9.u64;
	// mtctr r8
	ctx.ctr.u64 = ctx.r8.u64;
loc_82601F9C:
	// ld r4,0(r11)
	ctx.r4.u64 = REX_LOAD_U64(ctx.r11.u32 + 0);
	// addi r11,r11,8
	ctx.r11.s64 = ctx.r11.s64 + 8;
	// std r4,0(r10)
	REX_STORE_U64(ctx.r10.u32 + 0, ctx.r4.u64);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// bdnz 0x82601f9c
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_82601F9C;
	// vmrghw v13,v11,v8
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v8.u32), simde_mm_load_si128((simde__m128i*)ctx.v11.u32)));
	// addi r3,r1,128
	ctx.r3.s64 = ctx.r1.s64 + 128;
	// vmrghw v12,v9,v0
	simde_mm_store_si128((simde__m128i*)ctx.v12.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), simde_mm_load_si128((simde__m128i*)ctx.v9.u32)));
	// addi r11,r1,144
	ctx.r11.s64 = ctx.r1.s64 + 144;
	// vmrglw v7,v9,v0
	simde_mm_store_si128((simde__m128i*)ctx.v7.u32, simde_mm_unpacklo_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), simde_mm_load_si128((simde__m128i*)ctx.v9.u32)));
	// addi r10,r1,160
	ctx.r10.s64 = ctx.r1.s64 + 160;
	// vmrglw v11,v11,v8
	simde_mm_store_si128((simde__m128i*)ctx.v11.u32, simde_mm_unpacklo_epi32(simde_mm_load_si128((simde__m128i*)ctx.v8.u32), simde_mm_load_si128((simde__m128i*)ctx.v11.u32)));
	// addi r8,r1,176
	ctx.r8.s64 = ctx.r1.s64 + 176;
	// addi r6,r1,1312
	ctx.r6.s64 = ctx.r1.s64 + 1312;
	// vmrghw v0,v13,v12
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v12.u32), simde_mm_load_si128((simde__m128i*)ctx.v13.u32)));
	// lvx128 v10,r0,r3
	ea = (ctx.r3.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v10.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vmrglw v13,v13,v12
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_unpacklo_epi32(simde_mm_load_si128((simde__m128i*)ctx.v12.u32), simde_mm_load_si128((simde__m128i*)ctx.v13.u32)));
	// lvx128 v9,r0,r11
	ea = (ctx.r11.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v9.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vmrghw v12,v11,v7
	simde_mm_store_si128((simde__m128i*)ctx.v12.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v7.u32), simde_mm_load_si128((simde__m128i*)ctx.v11.u32)));
	// lvx128 v8,r0,r10
	ea = (ctx.r10.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v8.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vmrglw v11,v11,v7
	simde_mm_store_si128((simde__m128i*)ctx.v11.u32, simde_mm_unpacklo_epi32(simde_mm_load_si128((simde__m128i*)ctx.v7.u32), simde_mm_load_si128((simde__m128i*)ctx.v11.u32)));
	// mr r10,r9
	ctx.r10.u64 = ctx.r9.u64;
	// vmsum4fp128 v7,v10,v0
	ctx.fpscr.SetFlushMode(ctx.vscr.nj);
	simde_mm_store_ps(ctx.v7.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v0.f32), ctx.vscr.nj));
	// addi r11,r1,1312
	ctx.r11.s64 = ctx.r1.s64 + 1312;
	// vmsum4fp128 v6,v10,v13
	simde_mm_store_ps(ctx.v6.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v13.f32), ctx.vscr.nj));
	// li r9,8
	ctx.r9.s64 = 8;
	// vmsum4fp128 v2,v10,v12
	simde_mm_store_ps(ctx.v2.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v12.f32), ctx.vscr.nj));
	// vmsum4fp128 v1,v10,v11
	simde_mm_store_ps(ctx.v1.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v11.f32), ctx.vscr.nj));
	// lvx128 v10,r0,r8
	ea = (ctx.r8.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v10.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vmsum4fp128 v4,v9,v0
	simde_mm_store_ps(ctx.v4.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v9.f32), simde_mm_load_ps(ctx.v0.f32), ctx.vscr.nj));
	// vmsum4fp128 v3,v9,v13
	simde_mm_store_ps(ctx.v3.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v9.f32), simde_mm_load_ps(ctx.v13.f32), ctx.vscr.nj));
	// vmsum4fp128 v31,v9,v12
	simde_mm_store_ps(ctx.v31.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v9.f32), simde_mm_load_ps(ctx.v12.f32), ctx.vscr.nj));
	// vmsum4fp128 v9,v9,v11
	simde_mm_store_ps(ctx.v9.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v9.f32), simde_mm_load_ps(ctx.v11.f32), ctx.vscr.nj));
	// vmsum4fp128 v30,v8,v0
	simde_mm_store_ps(ctx.v30.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v8.f32), simde_mm_load_ps(ctx.v0.f32), ctx.vscr.nj));
	// vmsum4fp128 v29,v8,v12
	simde_mm_store_ps(ctx.v29.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v8.f32), simde_mm_load_ps(ctx.v12.f32), ctx.vscr.nj));
	// vmsum4fp128 v28,v8,v13
	simde_mm_store_ps(ctx.v28.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v8.f32), simde_mm_load_ps(ctx.v13.f32), ctx.vscr.nj));
	// vmsum4fp128 v8,v8,v11
	simde_mm_store_ps(ctx.v8.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v8.f32), simde_mm_load_ps(ctx.v11.f32), ctx.vscr.nj));
	// vmsum4fp128 v27,v10,v0
	simde_mm_store_ps(ctx.v27.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v0.f32), ctx.vscr.nj));
	// vmsum4fp128 v26,v10,v13
	simde_mm_store_ps(ctx.v26.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v13.f32), ctx.vscr.nj));
	// vmsum4fp128 v25,v10,v11
	simde_mm_store_ps(ctx.v25.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v11.f32), ctx.vscr.nj));
	// vmsum4fp128 v12,v10,v12
	simde_mm_store_ps(ctx.v12.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v12.f32), ctx.vscr.nj));
	// vmrghw v0,v7,v2
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v2.u32), simde_mm_load_si128((simde__m128i*)ctx.v7.u32)));
	// vmrghw v13,v6,v1
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v1.u32), simde_mm_load_si128((simde__m128i*)ctx.v6.u32)));
	// vmrghw v11,v4,v31
	simde_mm_store_si128((simde__m128i*)ctx.v11.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v31.u32), simde_mm_load_si128((simde__m128i*)ctx.v4.u32)));
	// vmrghw128 v54,v0,v13
	simde_mm_store_si128((simde__m128i*)ctx.v54.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), simde_mm_load_si128((simde__m128i*)ctx.v0.u32)));
	// vmrghw v10,v3,v9
	simde_mm_store_si128((simde__m128i*)ctx.v10.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v9.u32), simde_mm_load_si128((simde__m128i*)ctx.v3.u32)));
	// vmrghw v9,v30,v29
	simde_mm_store_si128((simde__m128i*)ctx.v9.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v29.u32), simde_mm_load_si128((simde__m128i*)ctx.v30.u32)));
	// vmrghw v8,v28,v8
	simde_mm_store_si128((simde__m128i*)ctx.v8.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v8.u32), simde_mm_load_si128((simde__m128i*)ctx.v28.u32)));
	// vmrghw128 v53,v11,v10
	simde_mm_store_si128((simde__m128i*)ctx.v53.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v10.u32), simde_mm_load_si128((simde__m128i*)ctx.v11.u32)));
	// stvx128 v54,r0,r6
	ea = (ctx.r6.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v54.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r5,r1,1328
	ctx.r5.s64 = ctx.r1.s64 + 1328;
	// vmrghw128 v52,v9,v8
	simde_mm_store_si128((simde__m128i*)ctx.v52.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v8.u32), simde_mm_load_si128((simde__m128i*)ctx.v9.u32)));
	// vmrghw v0,v27,v12
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v12.u32), simde_mm_load_si128((simde__m128i*)ctx.v27.u32)));
	// vmrghw v13,v26,v25
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v25.u32), simde_mm_load_si128((simde__m128i*)ctx.v26.u32)));
	// stvx128 v53,r0,r5
	ea = (ctx.r5.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v53.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r4,r1,1344
	ctx.r4.s64 = ctx.r1.s64 + 1344;
	// vmrghw128 v51,v0,v13
	simde_mm_store_si128((simde__m128i*)ctx.v51.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), simde_mm_load_si128((simde__m128i*)ctx.v0.u32)));
	// stvx128 v52,r0,r4
	ea = (ctx.r4.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v52.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r3,r1,1360
	ctx.r3.s64 = ctx.r1.s64 + 1360;
	// stvx128 v51,r0,r3
	ea = (ctx.r3.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v51.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// mtctr r9
	ctx.ctr.u64 = ctx.r9.u64;
loc_82602090:
	// ld r9,0(r11)
	ctx.r9.u64 = REX_LOAD_U64(ctx.r11.u32 + 0);
	// addi r11,r11,8
	ctx.r11.s64 = ctx.r11.s64 + 8;
	// std r9,0(r10)
	REX_STORE_U64(ctx.r10.u32 + 0, ctx.r9.u64);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// bdnz 0x82602090
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_82602090;
	// lis r11,-32009
	ctx.r11.s64 = -2097741824;
	// addi r8,r1,392
	ctx.r8.s64 = ctx.r1.s64 + 392;
	// addi r11,r11,-20780
	ctx.r11.s64 = ctx.r11.s64 + -20780;
	// addi r6,r1,448
	ctx.r6.s64 = ctx.r1.s64 + 448;
	// addi r10,r24,432
	ctx.r10.s64 = ctx.r24.s64 + 432;
	// addi r5,r1,412
	ctx.r5.s64 = ctx.r1.s64 + 412;
	// addi r4,r1,464
	ctx.r4.s64 = ctx.r1.s64 + 464;
	// lfs f0,0(r11)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 0);
	ctx.f0.f64 = f64(temp.f32);
	// addi r3,r1,404
	ctx.r3.s64 = ctx.r1.s64 + 404;
	// stfs f0,392(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 392, temp.u32);
	// addi r29,r1,456
	ctx.r29.s64 = ctx.r1.s64 + 456;
	// lvlx v0,0,r8
	temp.u32 = ctx.r8.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// li r9,8
	ctx.r9.s64 = 8;
	// vspltw v0,v0,0
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), 0xFF));
	// lvx128 v13,r0,r7
	ea = (ctx.r7.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r8,r1,128
	ctx.r8.s64 = ctx.r1.s64 + 128;
	// vmulfp128 v50,v13,v0
	ctx.fpscr.SetFlushMode(ctx.vscr.nj);
	simde_mm_store_ps(ctx.v50.f32, simde_mm_mul_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_load_ps(ctx.v0.f32)));
	// stvx128 v50,r0,r7
	ea = (ctx.r7.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v50.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lfs f0,0(r11)
	ctx.fpscr.DisableFlushModeUnconditional();
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 0);
	ctx.f0.f64 = f64(temp.f32);
	// stfs f0,448(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 448, temp.u32);
	// lvlx v0,0,r6
	temp.u32 = ctx.r6.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vspltw v0,v0,0
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), 0xFF));
	// lvx128 v13,r0,r10
	ea = (ctx.r10.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vmulfp128 v49,v13,v0
	ctx.fpscr.SetFlushMode(ctx.vscr.nj);
	simde_mm_store_ps(ctx.v49.f32, simde_mm_mul_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_load_ps(ctx.v0.f32)));
	// stvx128 v49,r0,r10
	ea = (ctx.r10.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v49.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lis r10,-32009
	ctx.r10.s64 = -2097741824;
	// lfs f2,292(r24)
	ctx.fpscr.DisableFlushModeUnconditional();
	temp.u32 = REX_LOAD_U32(ctx.r24.u32 + 292);
	ctx.f2.f64 = f64(temp.f32);
	// addi r10,r10,-20784
	ctx.r10.s64 = ctx.r10.s64 + -20784;
	// lfs f0,0(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + 0);
	ctx.f0.f64 = f64(temp.f32);
	// fsubs f1,f2,f0
	ctx.f1.f64 = f64(f32(ctx.f2.f64 - ctx.f0.f64));
	// stfs f1,292(r24)
	temp.f32 = f32(ctx.f1.f64);
	REX_STORE_U32(ctx.r24.u32 + 292, temp.u32);
	// lfs f0,0(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + 0);
	ctx.f0.f64 = f64(temp.f32);
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// lfs f13,436(r24)
	temp.u32 = REX_LOAD_U32(ctx.r24.u32 + 436);
	ctx.f13.f64 = f64(temp.f32);
	// fsubs f12,f13,f0
	ctx.f12.f64 = f64(f32(ctx.f13.f64 - ctx.f0.f64));
	// stfs f12,436(r24)
	temp.f32 = f32(ctx.f12.f64);
	REX_STORE_U32(ctx.r24.u32 + 436, temp.u32);
	// stfs f31,456(r1)
	temp.f32 = f32(ctx.f31.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 456, temp.u32);
	// stfs f31,412(r1)
	temp.f32 = f32(ctx.f31.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 412, temp.u32);
	// lfs f0,-14256(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -14256);
	ctx.f0.f64 = f64(temp.f32);
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// stfs f0,404(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 404, temp.u32);
	// lfs f13,-14576(r10)
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -14576);
	ctx.f13.f64 = f64(temp.f32);
	// addi r10,r24,224
	ctx.r10.s64 = ctx.r24.s64 + 224;
	// stfs f13,464(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 464, temp.u32);
	// lvlx v12,0,r4
	temp.u32 = ctx.r4.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v0,0,r5
	temp.u32 = ctx.r5.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v13,0,r3
	temp.u32 = ctx.r3.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v0,v12,4,3
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v12.f32), 57), 4));
	// lvlx v11,0,r29
	temp.u32 = ctx.r29.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v13,v11,4,3
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v11.f32), 57), 4));
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// vor v12,v0,v0
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_load_si128((simde__m128i*)ctx.v0.u8));
	// mtctr r9
	ctx.ctr.u64 = ctx.r9.u64;
loc_82602178:
	// ld r9,0(r10)
	ctx.r9.u64 = REX_LOAD_U64(ctx.r10.u32 + 0);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// std r9,0(r8)
	REX_STORE_U64(ctx.r8.u32 + 0, ctx.r9.u64);
	// addi r8,r8,8
	ctx.r8.s64 = ctx.r8.s64 + 8;
	// bdnz 0x82602178
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_82602178;
	// addi r8,r1,428
	ctx.r8.s64 = ctx.r1.s64 + 428;
	// lfs f12,0(r11)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 0);
	ctx.f12.f64 = f64(temp.f32);
	// addi r7,r1,476
	ctx.r7.s64 = ctx.r1.s64 + 476;
	// stfs f30,420(r1)
	temp.f32 = f32(ctx.f30.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 420, temp.u32);
	// stfs f12,468(r1)
	temp.f32 = f32(ctx.f12.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 468, temp.u32);
	// addi r6,r1,468
	ctx.r6.s64 = ctx.r1.s64 + 468;
	// stfs f30,476(r1)
	temp.f32 = f32(ctx.f30.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 476, temp.u32);
	// addi r5,r1,420
	ctx.r5.s64 = ctx.r1.s64 + 420;
	// stfs f12,428(r1)
	temp.f32 = f32(ctx.f12.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 428, temp.u32);
	// addi r4,r1,176
	ctx.r4.s64 = ctx.r1.s64 + 176;
	// lvlx v0,0,r8
	temp.u32 = ctx.r8.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r3,r1,160
	ctx.r3.s64 = ctx.r1.s64 + 160;
	// lvlx v10,0,r7
	temp.u32 = ctx.r7.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v10.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vspltw v8,v12,2
	simde_mm_store_si128((simde__m128i*)ctx.v8.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v12.u32), 0x55));
	// vrlimi128 v0,v10,4,3
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v10.f32), 57), 4));
	// lvlx v13,0,r6
	temp.u32 = ctx.r6.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v9,0,r5
	temp.u32 = ctx.r5.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v9.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vspltw v7,v12,1
	simde_mm_store_si128((simde__m128i*)ctx.v7.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v12.u32), 0xAA));
	// vspltw v6,v12,0
	simde_mm_store_si128((simde__m128i*)ctx.v6.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v12.u32), 0xFF));
	// vrlimi128 v13,v9,4,3
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v9.f32), 57), 4));
	// addi r11,r24,240
	ctx.r11.s64 = ctx.r24.s64 + 240;
	// lvx128 v4,r0,r4
	ea = (ctx.r4.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v4.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vor v12,v0,v0
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_load_si128((simde__m128i*)ctx.v0.u8));
	// lvx128 v3,r0,r3
	ea = (ctx.r3.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v3.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vmaddfp v10,v3,v8,v4
	ctx.fpscr.SetFlushMode(ctx.vscr.nj);
	simde_mm_store_ps(ctx.v10.f32, rex::ppc::simd::MultiplyAdd(simde_mm_load_ps(ctx.v3.f32), simde_mm_load_ps(ctx.v8.f32), simde_mm_load_ps(ctx.v4.f32), ctx.vscr.nj));
	// addi r10,r1,144
	ctx.r10.s64 = ctx.r1.s64 + 144;
	// addi r9,r1,128
	ctx.r9.s64 = ctx.r1.s64 + 128;
	// vspltisw v11,1
	simde_mm_store_si128((simde__m128i*)ctx.v11.u32, simde_mm_set1_epi32(int(0x1)));
	// addi r8,r24,240
	ctx.r8.s64 = ctx.r24.s64 + 240;
	// vrlimi128 v12,v13,3,2
	simde_mm_store_ps(ctx.v12.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// lvx128 v31,r0,r11
	ea = (ctx.r11.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v31.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r7,r24,224
	ctx.r7.s64 = ctx.r24.s64 + 224;
	// lvx128 v2,r0,r10
	ea = (ctx.r10.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v2.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vcfsx v0,v11,1
	simde_mm_store_ps(ctx.v0.f32, simde_mm_mul_ps(simde_mm_cvtepi32_ps(simde_mm_load_si128((simde__m128i*)ctx.v11.u32)), simde_mm_castsi128_ps(simde_mm_set1_epi32(int(0x3F000000)))));
	// lvx128 v1,r0,r9
	ea = (ctx.r9.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v1.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vcfsx v8,v11,1
	simde_mm_store_ps(ctx.v8.f32, simde_mm_mul_ps(simde_mm_cvtepi32_ps(simde_mm_load_si128((simde__m128i*)ctx.v11.u32)), simde_mm_castsi128_ps(simde_mm_set1_epi32(int(0x3F000000)))));
	// vmulfp128 v30,v31,v12
	simde_mm_store_ps(ctx.v30.f32, simde_mm_mul_ps(simde_mm_load_ps(ctx.v31.f32), simde_mm_load_ps(ctx.v12.f32)));
	// addi r6,r24,256
	ctx.r6.s64 = ctx.r24.s64 + 256;
	// addi r4,r24,240
	ctx.r4.s64 = ctx.r24.s64 + 240;
	// addi r5,r24,256
	ctx.r5.s64 = ctx.r24.s64 + 256;
	// vmaddfp v13,v7,v2,v10
	simde_mm_store_ps(ctx.v13.f32, rex::ppc::simd::MultiplyAdd(simde_mm_load_ps(ctx.v7.f32), simde_mm_load_ps(ctx.v2.f32), simde_mm_load_ps(ctx.v10.f32), ctx.vscr.nj));
	// vor v29,v8,v8
	simde_mm_store_si128((simde__m128i*)ctx.v29.u8, simde_mm_load_si128((simde__m128i*)ctx.v8.u8));
	// stvx v30,r0,r11
	ea = (ctx.r11.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v30.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r11,r24,240
	ctx.r11.s64 = ctx.r24.s64 + 240;
	// lvx128 v10,r0,r11
	ea = (ctx.r11.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v10.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vmaddfp v4,v6,v1,v13
	simde_mm_store_ps(ctx.v4.f32, rex::ppc::simd::MultiplyAdd(simde_mm_load_ps(ctx.v6.f32), simde_mm_load_ps(ctx.v1.f32), simde_mm_load_ps(ctx.v13.f32), ctx.vscr.nj));
	// vmsum3fp128 v13,v10,v10
	simde_mm_store_ps(ctx.v13.f32, rex::ppc::simd::DotProduct3(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v10.f32), ctx.vscr.nj));
	// vrsqrtefp v12,v13
	simde_mm_store_ps(ctx.v12.f32, rex::ppc::simd::ReciprocalSqrtEstimate(simde_mm_load_ps(ctx.v13.f32), ctx.vscr.nj));
	// vmulfp128 v7,v13,v0
	simde_mm_store_ps(ctx.v7.f32, simde_mm_mul_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_load_ps(ctx.v0.f32)));
	// vcmpeqfp v9,v13,v5
	simde_mm_store_ps(ctx.v9.f32, simde_mm_cmpeq_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_load_ps(ctx.v5.f32)));
	// vmulfp128 v6,v12,v12
	simde_mm_store_ps(ctx.v6.f32, simde_mm_mul_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_load_ps(ctx.v12.f32)));
	// vnmsubfp v0,v7,v6,v0
	simde_mm_store_ps(ctx.v0.f32, rex::ppc::simd::NegativeMultiplySubtract(simde_mm_load_ps(ctx.v7.f32), simde_mm_load_ps(ctx.v6.f32), simde_mm_load_ps(ctx.v0.f32), ctx.vscr.nj));
	// vmaddfp v0,v12,v0,v12
	simde_mm_store_ps(ctx.v0.f32, rex::ppc::simd::MultiplyAdd(simde_mm_load_ps(ctx.v12.f32), simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v12.f32), ctx.vscr.nj));
	// vmulfp128 v0,v10,v0
	simde_mm_store_ps(ctx.v0.f32, simde_mm_mul_ps(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v0.f32)));
	// vsel v9,v0,v13,v9
	simde_mm_store_si128((simde__m128i*)ctx.v9.u8, simde_mm_or_si128(simde_mm_andnot_si128(simde_mm_load_si128((simde__m128i*)ctx.v9.u8), simde_mm_load_si128((simde__m128i*)ctx.v0.u8)), simde_mm_and_si128(simde_mm_load_si128((simde__m128i*)ctx.v9.u8), simde_mm_load_si128((simde__m128i*)ctx.v13.u8))));
	// stvx v9,r0,r11
	ea = (ctx.r11.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v9.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lvx128 v0,r0,r8
	ea = (ctx.r8.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lvx128 v13,r0,r7
	ea = (ctx.r7.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vpermwi128 v10,v0,135
	simde_mm_store_si128((simde__m128i*)ctx.v10.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), 0x78));
	// vpermwi128 v12,v13,99
	simde_mm_store_si128((simde__m128i*)ctx.v12.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), 0x9C));
	// vpermwi128 v9,v0,99
	simde_mm_store_si128((simde__m128i*)ctx.v9.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), 0x9C));
	// vpermwi128 v13,v13,135
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), 0x78));
	// vmulfp128 v0,v12,v10
	simde_mm_store_ps(ctx.v0.f32, simde_mm_mul_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_load_ps(ctx.v10.f32)));
	// vnmsubfp v12,v13,v9,v0
	simde_mm_store_ps(ctx.v12.f32, rex::ppc::simd::NegativeMultiplySubtract(simde_mm_load_ps(ctx.v13.f32), simde_mm_load_ps(ctx.v9.f32), simde_mm_load_ps(ctx.v0.f32), ctx.vscr.nj));
	// vmsum3fp128 v0,v12,v12
	simde_mm_store_ps(ctx.v0.f32, rex::ppc::simd::DotProduct3(simde_mm_load_ps(ctx.v12.f32), simde_mm_load_ps(ctx.v12.f32), ctx.vscr.nj));
	// vrsqrtefp v13,v0
	simde_mm_store_ps(ctx.v13.f32, rex::ppc::simd::ReciprocalSqrtEstimate(simde_mm_load_ps(ctx.v0.f32), ctx.vscr.nj));
	// vmulfp128 v9,v0,v29
	simde_mm_store_ps(ctx.v9.f32, simde_mm_mul_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v29.f32)));
	// vcmpeqfp v10,v0,v5
	simde_mm_store_ps(ctx.v10.f32, simde_mm_cmpeq_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v5.f32)));
	// vmulfp128 v7,v13,v13
	simde_mm_store_ps(ctx.v7.f32, simde_mm_mul_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_load_ps(ctx.v13.f32)));
	// vnmsubfp v8,v9,v7,v8
	simde_mm_store_ps(ctx.v8.f32, rex::ppc::simd::NegativeMultiplySubtract(simde_mm_load_ps(ctx.v9.f32), simde_mm_load_ps(ctx.v7.f32), simde_mm_load_ps(ctx.v8.f32), ctx.vscr.nj));
	// vcfsx v9,v11,1
	simde_mm_store_ps(ctx.v9.f32, simde_mm_mul_ps(simde_mm_cvtepi32_ps(simde_mm_load_si128((simde__m128i*)ctx.v11.u32)), simde_mm_castsi128_ps(simde_mm_set1_epi32(int(0x3F000000)))));
	// vmaddfp v13,v13,v8,v13
	simde_mm_store_ps(ctx.v13.f32, rex::ppc::simd::MultiplyAdd(simde_mm_load_ps(ctx.v13.f32), simde_mm_load_ps(ctx.v8.f32), simde_mm_load_ps(ctx.v13.f32), ctx.vscr.nj));
	// vor v28,v9,v9
	simde_mm_store_si128((simde__m128i*)ctx.v28.u8, simde_mm_load_si128((simde__m128i*)ctx.v9.u8));
	// vmulfp128 v13,v12,v13
	simde_mm_store_ps(ctx.v13.f32, simde_mm_mul_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_load_ps(ctx.v13.f32)));
	// vsel v10,v13,v0,v10
	simde_mm_store_si128((simde__m128i*)ctx.v10.u8, simde_mm_or_si128(simde_mm_andnot_si128(simde_mm_load_si128((simde__m128i*)ctx.v10.u8), simde_mm_load_si128((simde__m128i*)ctx.v13.u8)), simde_mm_and_si128(simde_mm_load_si128((simde__m128i*)ctx.v10.u8), simde_mm_load_si128((simde__m128i*)ctx.v0.u8))));
	// stvx v10,r0,r6
	ea = (ctx.r6.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v10.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lvx128 v13,r0,r4
	ea = (ctx.r4.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lvx128 v0,r0,r5
	ea = (ctx.r5.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vpermwi128 v11,v13,99
	simde_mm_store_si128((simde__m128i*)ctx.v11.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), 0x9C));
	// vpermwi128 v12,v0,135
	simde_mm_store_si128((simde__m128i*)ctx.v12.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), 0x78));
	// vpermwi128 v13,v13,135
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), 0x78));
	// vpermwi128 v10,v0,99
	simde_mm_store_si128((simde__m128i*)ctx.v10.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), 0x9C));
	// vmulfp128 v0,v11,v12
	simde_mm_store_ps(ctx.v0.f32, simde_mm_mul_ps(simde_mm_load_ps(ctx.v11.f32), simde_mm_load_ps(ctx.v12.f32)));
	// addi r3,r24,224
	ctx.r3.s64 = ctx.r24.s64 + 224;
	// addi r8,r24,352
	ctx.r8.s64 = ctx.r24.s64 + 352;
	// li r9,8
	ctx.r9.s64 = 8;
	// addi r11,r24,224
	ctx.r11.s64 = ctx.r24.s64 + 224;
	// addi r10,r24,304
	ctx.r10.s64 = ctx.r24.s64 + 304;
	// vnmsubfp v12,v13,v10,v0
	simde_mm_store_ps(ctx.v12.f32, rex::ppc::simd::NegativeMultiplySubtract(simde_mm_load_ps(ctx.v13.f32), simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v0.f32), ctx.vscr.nj));
	// vmsum3fp128 v0,v12,v12
	simde_mm_store_ps(ctx.v0.f32, rex::ppc::simd::DotProduct3(simde_mm_load_ps(ctx.v12.f32), simde_mm_load_ps(ctx.v12.f32), ctx.vscr.nj));
	// vrsqrtefp v13,v0
	simde_mm_store_ps(ctx.v13.f32, rex::ppc::simd::ReciprocalSqrtEstimate(simde_mm_load_ps(ctx.v0.f32), ctx.vscr.nj));
	// vmulfp128 v10,v0,v28
	simde_mm_store_ps(ctx.v10.f32, simde_mm_mul_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v28.f32)));
	// vcmpeqfp v11,v0,v5
	simde_mm_store_ps(ctx.v11.f32, simde_mm_cmpeq_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v5.f32)));
	// vmulfp128 v8,v13,v13
	simde_mm_store_ps(ctx.v8.f32, simde_mm_mul_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_load_ps(ctx.v13.f32)));
	// vnmsubfp v9,v10,v8,v9
	simde_mm_store_ps(ctx.v9.f32, rex::ppc::simd::NegativeMultiplySubtract(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v8.f32), simde_mm_load_ps(ctx.v9.f32), ctx.vscr.nj));
	// vmaddfp v13,v13,v9,v13
	simde_mm_store_ps(ctx.v13.f32, rex::ppc::simd::MultiplyAdd(simde_mm_load_ps(ctx.v13.f32), simde_mm_load_ps(ctx.v9.f32), simde_mm_load_ps(ctx.v13.f32), ctx.vscr.nj));
	// vmulfp128 v13,v12,v13
	simde_mm_store_ps(ctx.v13.f32, simde_mm_mul_ps(simde_mm_load_ps(ctx.v12.f32), simde_mm_load_ps(ctx.v13.f32)));
	// vsel v11,v13,v0,v11
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_or_si128(simde_mm_andnot_si128(simde_mm_load_si128((simde__m128i*)ctx.v11.u8), simde_mm_load_si128((simde__m128i*)ctx.v13.u8)), simde_mm_and_si128(simde_mm_load_si128((simde__m128i*)ctx.v11.u8), simde_mm_load_si128((simde__m128i*)ctx.v0.u8))));
	// stvx v11,r0,r3
	ea = (ctx.r3.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v11.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// stfs f31,268(r24)
	ctx.fpscr.DisableFlushModeUnconditional();
	temp.f32 = f32(ctx.f31.f64);
	REX_STORE_U32(ctx.r24.u32 + 268, temp.u32);
	// stfs f31,252(r24)
	temp.f32 = f32(ctx.f31.f64);
	REX_STORE_U32(ctx.r24.u32 + 252, temp.u32);
	// stfs f31,236(r24)
	temp.f32 = f32(ctx.f31.f64);
	REX_STORE_U32(ctx.r24.u32 + 236, temp.u32);
	// lvx128 v0,r0,r8
	ea = (ctx.r8.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// mtctr r9
	ctx.ctr.u64 = ctx.r9.u64;
loc_8260232C:
	// ld r7,0(r11)
	ctx.r7.u64 = REX_LOAD_U64(ctx.r11.u32 + 0);
	// addi r11,r11,8
	ctx.r11.s64 = ctx.r11.s64 + 8;
	// std r7,0(r10)
	REX_STORE_U64(ctx.r10.u32 + 0, ctx.r7.u64);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// bdnz 0x8260232c
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_8260232C;
	// addi r6,r24,352
	ctx.r6.s64 = ctx.r24.s64 + 352;
	// addi r5,r24,416
	ctx.r5.s64 = ctx.r24.s64 + 416;
	// li r9,8
	ctx.r9.s64 = 8;
	// addi r11,r24,224
	ctx.r11.s64 = ctx.r24.s64 + 224;
	// addi r10,r24,368
	ctx.r10.s64 = ctx.r24.s64 + 368;
	// stvx v0,r0,r6
	ea = (ctx.r6.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lvx128 v0,r0,r5
	ea = (ctx.r5.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// mtctr r9
	ctx.ctr.u64 = ctx.r9.u64;
loc_82602360:
	// ld r4,0(r11)
	ctx.r4.u64 = REX_LOAD_U64(ctx.r11.u32 + 0);
	// addi r11,r11,8
	ctx.r11.s64 = ctx.r11.s64 + 8;
	// std r4,0(r10)
	REX_STORE_U64(ctx.r10.u32 + 0, ctx.r4.u64);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// bdnz 0x82602360
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_82602360;
	// addi r3,r24,416
	ctx.r3.s64 = ctx.r24.s64 + 416;
	// addi r11,r1,444
	ctx.r11.s64 = ctx.r1.s64 + 444;
	// addi r8,r1,492
	ctx.r8.s64 = ctx.r1.s64 + 492;
	// addi r7,r1,436
	ctx.r7.s64 = ctx.r1.s64 + 436;
	// addi r6,r1,484
	ctx.r6.s64 = ctx.r1.s64 + 484;
	// stvx v0,r0,r3
	ea = (ctx.r3.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r10,r1,128
	ctx.r10.s64 = ctx.r1.s64 + 128;
	// stfs f31,484(r1)
	ctx.fpscr.DisableFlushMode();
	temp.f32 = f32(ctx.f31.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 484, temp.u32);
	// li r9,8
	ctx.r9.s64 = 8;
	// stfs f0,436(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 436, temp.u32);
	// stfs f13,492(r1)
	temp.f32 = f32(ctx.f13.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 492, temp.u32);
	// stfs f31,444(r1)
	temp.f32 = f32(ctx.f31.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 444, temp.u32);
	// lvlx v0,0,r11
	temp.u32 = ctx.r11.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// addi r11,r24,224
	ctx.r11.s64 = ctx.r24.s64 + 224;
	// lvlx v12,0,r8
	temp.u32 = ctx.r8.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v13,0,r7
	temp.u32 = ctx.r7.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v0,v12,4,3
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v12.f32), 57), 4));
	// lvlx v11,0,r6
	temp.u32 = ctx.r6.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v13,v11,4,3
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v11.f32), 57), 4));
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// mtctr r9
	ctx.ctr.u64 = ctx.r9.u64;
loc_826023C8:
	// ld r5,0(r11)
	ctx.r5.u64 = REX_LOAD_U64(ctx.r11.u32 + 0);
	// addi r11,r11,8
	ctx.r11.s64 = ctx.r11.s64 + 8;
	// std r5,0(r10)
	REX_STORE_U64(ctx.r10.u32 + 0, ctx.r5.u64);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// bdnz 0x826023c8
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_826023C8;
	// addi r4,r1,176
	ctx.r4.s64 = ctx.r1.s64 + 176;
	// vspltw v13,v0,2
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), 0x55));
	// addi r3,r1,160
	ctx.r3.s64 = ctx.r1.s64 + 160;
	// vspltw v12,v0,1
	simde_mm_store_si128((simde__m128i*)ctx.v12.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), 0xAA));
	// addi r10,r1,144
	ctx.r10.s64 = ctx.r1.s64 + 144;
	// vspltw v0,v0,0
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), 0xFF));
	// addi r9,r1,128
	ctx.r9.s64 = ctx.r1.s64 + 128;
	// addi r8,r1,112
	ctx.r8.s64 = ctx.r1.s64 + 112;
	// lvx128 v27,r0,r4
	ea = (ctx.r4.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v27.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r11,r24,272
	ctx.r11.s64 = ctx.r24.s64 + 272;
	// lvx128 v26,r0,r3
	ea = (ctx.r3.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v26.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vmaddfp v13,v26,v13,v27
	ctx.fpscr.SetFlushMode(ctx.vscr.nj);
	simde_mm_store_ps(ctx.v13.f32, rex::ppc::simd::MultiplyAdd(simde_mm_load_ps(ctx.v26.f32), simde_mm_load_ps(ctx.v13.f32), simde_mm_load_ps(ctx.v27.f32), ctx.vscr.nj));
	// lvx128 v25,r0,r10
	ea = (ctx.r10.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v25.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lvx128 v24,r0,r9
	ea = (ctx.r9.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v24.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vmaddfp v13,v12,v25,v13
	simde_mm_store_ps(ctx.v13.f32, rex::ppc::simd::MultiplyAdd(simde_mm_load_ps(ctx.v12.f32), simde_mm_load_ps(ctx.v25.f32), simde_mm_load_ps(ctx.v13.f32), ctx.vscr.nj));
	// vmaddfp v0,v0,v24,v13
	simde_mm_store_ps(ctx.v0.f32, rex::ppc::simd::MultiplyAdd(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v24.f32), simde_mm_load_ps(ctx.v13.f32), ctx.vscr.nj));
	// stvx v0,r0,r8
	ea = (ctx.r8.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vsubfp v0,v0,v4
	simde_mm_store_ps(ctx.v0.f32, simde_mm_sub_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v4.f32)));
	// lvx128 v23,r0,r11
	ea = (ctx.r11.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v23.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vsubfp v22,v23,v0
	simde_mm_store_ps(ctx.v22.f32, simde_mm_sub_ps(simde_mm_load_ps(ctx.v23.f32), simde_mm_load_ps(ctx.v0.f32)));
	// stvx v22,r0,r11
	ea = (ctx.r11.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v22.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r11,r24,352
	ctx.r11.s64 = ctx.r24.s64 + 352;
	// lvx128 v21,r0,r11
	ea = (ctx.r11.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v21.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vsubfp v20,v21,v0
	simde_mm_store_ps(ctx.v20.f32, simde_mm_sub_ps(simde_mm_load_ps(ctx.v21.f32), simde_mm_load_ps(ctx.v0.f32)));
	// stvx v20,r0,r11
	ea = (ctx.r11.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v20.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r11,r24,416
	ctx.r11.s64 = ctx.r24.s64 + 416;
	// lvx128 v19,r0,r11
	ea = (ctx.r11.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v19.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vsubfp v18,v19,v0
	simde_mm_store_ps(ctx.v18.f32, simde_mm_sub_ps(simde_mm_load_ps(ctx.v19.f32), simde_mm_load_ps(ctx.v0.f32)));
	// stvx v18,r0,r11
	ea = (ctx.r11.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v18.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
loc_82602450:
	// li r4,0
	ctx.r4.s64 = 0;
	// lwz r3,448(r24)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r24.u32 + 448);
	// bl 0x82370270
	ctx.lr = 0x8260245C;
	sub_82370270(ctx, base);
	// li r4,0
	ctx.r4.s64 = 0;
	// lwz r3,448(r24)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r24.u32 + 448);
	// bl 0x82370408
	ctx.lr = 0x82602468;
	sub_82370408(ctx, base);
	// lwz r11,0(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// lis r10,-31912
	ctx.r10.s64 = -2091384832;
	// rlwinm r7,r11,0,29,29
	ctx.r7.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 0) & 0x4;
	// addi r10,r10,-7280
	ctx.r10.s64 = ctx.r10.s64 + -7280;
	// cmplwi cr6,r7,0
	ctx.cr6.Compare<u32>(ctx.r7.u32, 0, ctx.xer);
	// bne cr6,0x826024dc
	if (!ctx.cr6.eq) goto loc_826024DC;
	// ori r11,r11,4
	ctx.r11.u64 = ctx.r11.u64 | 4;
	// stfs f31,452(r1)
	ctx.fpscr.DisableFlushMode();
	temp.f32 = f32(ctx.f31.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 452, temp.u32);
	// lis r9,-32212
	ctx.r9.s64 = -2111045632;
	// stfs f31,500(r1)
	temp.f32 = f32(ctx.f31.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 500, temp.u32);
	// addi r6,r1,284
	ctx.r6.s64 = ctx.r1.s64 + 284;
	// addi r5,r1,508
	ctx.r5.s64 = ctx.r1.s64 + 508;
	// addi r4,r1,500
	ctx.r4.s64 = ctx.r1.s64 + 500;
	// stw r11,0(r31)
	REX_STORE_U32(ctx.r31.u32 + 0, ctx.r11.u32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// addi r3,r1,452
	ctx.r3.s64 = ctx.r1.s64 + 452;
	// lfs f0,-12988(r9)
	temp.u32 = REX_LOAD_U32(ctx.r9.u32 + -12988);
	ctx.f0.f64 = f64(temp.f32);
	// stfs f0,508(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 508, temp.u32);
	// lfs f0,-14752(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -14752);
	ctx.f0.f64 = f64(temp.f32);
	// stfs f0,284(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 284, temp.u32);
	// lvlx v0,0,r6
	temp.u32 = ctx.r6.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v12,0,r5
	temp.u32 = ctx.r5.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v13,0,r4
	temp.u32 = ctx.r4.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v0,v12,4,3
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v12.f32), 57), 4));
	// lvlx v11,0,r3
	temp.u32 = ctx.r3.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v13,v11,4,3
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v11.f32), 57), 4));
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// stvx v0,r0,r10
	ea = (ctx.r10.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// b 0x826024e0
	goto loc_826024E0;
loc_826024DC:
	// lvx128 v0,r0,r10
	ea = (ctx.r10.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
loc_826024E0:
	// lbz r11,0(r30)
	ctx.r11.u64 = REX_LOAD_U8(ctx.r30.u32 + 0);
	// cmplwi cr6,r11,0
	ctx.cr6.Compare<u32>(ctx.r11.u32, 0, ctx.xer);
	// bne cr6,0x826024fc
	if (!ctx.cr6.eq) goto loc_826024FC;
	// addi r11,r24,208
	ctx.r11.s64 = ctx.r24.s64 + 208;
	// lvx128 v17,r0,r11
	ea = (ctx.r11.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v17.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vaddfp v16,v17,v0
	ctx.fpscr.SetFlushMode(ctx.vscr.nj);
	simde_mm_store_ps(ctx.v16.f32, simde_mm_add_ps(simde_mm_load_ps(ctx.v17.f32), simde_mm_load_ps(ctx.v0.f32)));
	// stvx v16,r0,r11
	ea = (ctx.r11.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v16.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
loc_826024FC:
	// addi r11,r24,304
	ctx.r11.s64 = ctx.r24.s64 + 304;
	// addi r8,r24,160
	ctx.r8.s64 = ctx.r24.s64 + 160;
	// addi r10,r1,128
	ctx.r10.s64 = ctx.r1.s64 + 128;
	// li r9,8
	ctx.r9.s64 = 8;
	// mtctr r9
	ctx.ctr.u64 = ctx.r9.u64;
loc_82602510:
	// ld r9,0(r11)
	ctx.r9.u64 = REX_LOAD_U64(ctx.r11.u32 + 0);
	// addi r11,r11,8
	ctx.r11.s64 = ctx.r11.s64 + 8;
	// std r9,0(r10)
	REX_STORE_U64(ctx.r10.u32 + 0, ctx.r9.u64);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// bdnz 0x82602510
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_82602510;
	// addi r10,r1,208
	ctx.r10.s64 = ctx.r1.s64 + 208;
	// mr r11,r8
	ctx.r11.u64 = ctx.r8.u64;
	// li r9,8
	ctx.r9.s64 = 8;
	// mtctr r9
	ctx.ctr.u64 = ctx.r9.u64;
loc_82602534:
	// ld r8,0(r11)
	ctx.r8.u64 = REX_LOAD_U64(ctx.r11.u32 + 0);
	// addi r11,r11,8
	ctx.r11.s64 = ctx.r11.s64 + 8;
	// std r8,0(r10)
	REX_STORE_U64(ctx.r10.u32 + 0, ctx.r8.u64);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// bdnz 0x82602534
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_82602534;
	// addi r7,r1,160
	ctx.r7.s64 = ctx.r1.s64 + 160;
	// addi r6,r1,128
	ctx.r6.s64 = ctx.r1.s64 + 128;
	// addi r5,r1,176
	ctx.r5.s64 = ctx.r1.s64 + 176;
	// addi r4,r1,144
	ctx.r4.s64 = ctx.r1.s64 + 144;
	// addi r3,r1,208
	ctx.r3.s64 = ctx.r1.s64 + 208;
	// lvx128 v0,r0,r7
	ea = (ctx.r7.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r11,r1,224
	ctx.r11.s64 = ctx.r1.s64 + 224;
	// lvx128 v11,r0,r6
	ea = (ctx.r6.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r10,r1,240
	ctx.r10.s64 = ctx.r1.s64 + 240;
	// lvx128 v9,r0,r5
	ea = (ctx.r5.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v9.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vmrghw v13,v11,v0
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), simde_mm_load_si128((simde__m128i*)ctx.v11.u32)));
	// lvx128 v8,r0,r4
	ea = (ctx.r4.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v8.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vmrglw v11,v11,v0
	simde_mm_store_si128((simde__m128i*)ctx.v11.u32, simde_mm_unpacklo_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), simde_mm_load_si128((simde__m128i*)ctx.v11.u32)));
	// vmrghw v12,v8,v9
	simde_mm_store_si128((simde__m128i*)ctx.v12.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v9.u32), simde_mm_load_si128((simde__m128i*)ctx.v8.u32)));
	// lvx128 v10,r0,r3
	ea = (ctx.r3.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v10.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vmrglw v7,v8,v9
	simde_mm_store_si128((simde__m128i*)ctx.v7.u32, simde_mm_unpacklo_epi32(simde_mm_load_si128((simde__m128i*)ctx.v9.u32), simde_mm_load_si128((simde__m128i*)ctx.v8.u32)));
	// lvx128 v9,r0,r11
	ea = (ctx.r11.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v9.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r9,r1,256
	ctx.r9.s64 = ctx.r1.s64 + 256;
	// lvx128 v8,r0,r10
	ea = (ctx.r10.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v8.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r8,r1,1440
	ctx.r8.s64 = ctx.r1.s64 + 1440;
	// vmrghw v0,v13,v12
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v12.u32), simde_mm_load_si128((simde__m128i*)ctx.v13.u32)));
	// addi r10,r1,1792
	ctx.r10.s64 = ctx.r1.s64 + 1792;
	// vmrglw v13,v13,v12
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_unpacklo_epi32(simde_mm_load_si128((simde__m128i*)ctx.v12.u32), simde_mm_load_si128((simde__m128i*)ctx.v13.u32)));
	// addi r11,r1,1440
	ctx.r11.s64 = ctx.r1.s64 + 1440;
	// vmrghw v12,v11,v7
	simde_mm_store_si128((simde__m128i*)ctx.v12.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v7.u32), simde_mm_load_si128((simde__m128i*)ctx.v11.u32)));
	// vmrglw v11,v11,v7
	simde_mm_store_si128((simde__m128i*)ctx.v11.u32, simde_mm_unpacklo_epi32(simde_mm_load_si128((simde__m128i*)ctx.v7.u32), simde_mm_load_si128((simde__m128i*)ctx.v11.u32)));
	// vmsum4fp128 v7,v10,v0
	ctx.fpscr.SetFlushMode(ctx.vscr.nj);
	simde_mm_store_ps(ctx.v7.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v0.f32), ctx.vscr.nj));
	// vmsum4fp128 v6,v10,v13
	simde_mm_store_ps(ctx.v6.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v13.f32), ctx.vscr.nj));
	// vmsum4fp128 v3,v10,v12
	simde_mm_store_ps(ctx.v3.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v12.f32), ctx.vscr.nj));
	// vmsum4fp128 v2,v10,v11
	simde_mm_store_ps(ctx.v2.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v11.f32), ctx.vscr.nj));
	// lvx128 v10,r0,r9
	ea = (ctx.r9.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v10.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vmsum4fp128 v5,v9,v0
	simde_mm_store_ps(ctx.v5.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v9.f32), simde_mm_load_ps(ctx.v0.f32), ctx.vscr.nj));
	// li r9,8
	ctx.r9.s64 = 8;
	// vmsum4fp128 v4,v9,v13
	simde_mm_store_ps(ctx.v4.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v9.f32), simde_mm_load_ps(ctx.v13.f32), ctx.vscr.nj));
	// vmsum4fp128 v1,v9,v12
	simde_mm_store_ps(ctx.v1.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v9.f32), simde_mm_load_ps(ctx.v12.f32), ctx.vscr.nj));
	// vmsum4fp128 v9,v9,v11
	simde_mm_store_ps(ctx.v9.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v9.f32), simde_mm_load_ps(ctx.v11.f32), ctx.vscr.nj));
	// vmsum4fp128 v31,v8,v0
	simde_mm_store_ps(ctx.v31.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v8.f32), simde_mm_load_ps(ctx.v0.f32), ctx.vscr.nj));
	// vmsum4fp128 v30,v8,v12
	simde_mm_store_ps(ctx.v30.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v8.f32), simde_mm_load_ps(ctx.v12.f32), ctx.vscr.nj));
	// vmsum4fp128 v29,v8,v13
	simde_mm_store_ps(ctx.v29.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v8.f32), simde_mm_load_ps(ctx.v13.f32), ctx.vscr.nj));
	// vmsum4fp128 v8,v8,v11
	simde_mm_store_ps(ctx.v8.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v8.f32), simde_mm_load_ps(ctx.v11.f32), ctx.vscr.nj));
	// vmsum4fp128 v28,v10,v0
	simde_mm_store_ps(ctx.v28.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v0.f32), ctx.vscr.nj));
	// vmsum4fp128 v27,v10,v13
	simde_mm_store_ps(ctx.v27.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v13.f32), ctx.vscr.nj));
	// vmsum4fp128 v26,v10,v11
	simde_mm_store_ps(ctx.v26.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v11.f32), ctx.vscr.nj));
	// vmsum4fp128 v12,v10,v12
	simde_mm_store_ps(ctx.v12.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v12.f32), ctx.vscr.nj));
	// vmrghw v0,v7,v3
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v3.u32), simde_mm_load_si128((simde__m128i*)ctx.v7.u32)));
	// vmrghw v13,v6,v2
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v2.u32), simde_mm_load_si128((simde__m128i*)ctx.v6.u32)));
	// vmrghw v11,v5,v1
	simde_mm_store_si128((simde__m128i*)ctx.v11.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v1.u32), simde_mm_load_si128((simde__m128i*)ctx.v5.u32)));
	// vmrghw v15,v0,v13
	simde_mm_store_si128((simde__m128i*)ctx.v15.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), simde_mm_load_si128((simde__m128i*)ctx.v0.u32)));
	// vmrghw v10,v4,v9
	simde_mm_store_si128((simde__m128i*)ctx.v10.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v9.u32), simde_mm_load_si128((simde__m128i*)ctx.v4.u32)));
	// vmrghw v9,v31,v30
	simde_mm_store_si128((simde__m128i*)ctx.v9.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v30.u32), simde_mm_load_si128((simde__m128i*)ctx.v31.u32)));
	// vmrghw v8,v29,v8
	simde_mm_store_si128((simde__m128i*)ctx.v8.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v8.u32), simde_mm_load_si128((simde__m128i*)ctx.v29.u32)));
	// vmrghw v14,v11,v10
	simde_mm_store_si128((simde__m128i*)ctx.v14.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v10.u32), simde_mm_load_si128((simde__m128i*)ctx.v11.u32)));
	// stvx v15,r0,r8
	ea = (ctx.r8.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v15.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r7,r1,1456
	ctx.r7.s64 = ctx.r1.s64 + 1456;
	// vmrghw128 v63,v9,v8
	simde_mm_store_si128((simde__m128i*)ctx.v63.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v8.u32), simde_mm_load_si128((simde__m128i*)ctx.v9.u32)));
	// vmrghw v0,v28,v12
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v12.u32), simde_mm_load_si128((simde__m128i*)ctx.v28.u32)));
	// vmrghw v13,v27,v26
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v26.u32), simde_mm_load_si128((simde__m128i*)ctx.v27.u32)));
	// stvx v14,r0,r7
	ea = (ctx.r7.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v14.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r6,r1,1472
	ctx.r6.s64 = ctx.r1.s64 + 1472;
	// vmrghw128 v62,v0,v13
	simde_mm_store_si128((simde__m128i*)ctx.v62.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), simde_mm_load_si128((simde__m128i*)ctx.v0.u32)));
	// stvx128 v63,r0,r6
	ea = (ctx.r6.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r5,r1,1488
	ctx.r5.s64 = ctx.r1.s64 + 1488;
	// stvx128 v62,r0,r5
	ea = (ctx.r5.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v62.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// mtctr r9
	ctx.ctr.u64 = ctx.r9.u64;
loc_82602648:
	// ld r4,0(r11)
	ctx.r4.u64 = REX_LOAD_U64(ctx.r11.u32 + 0);
	// addi r11,r11,8
	ctx.r11.s64 = ctx.r11.s64 + 8;
	// std r4,0(r10)
	REX_STORE_U64(ctx.r10.u32 + 0, ctx.r4.u64);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// bdnz 0x82602648
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_82602648;
	// li r5,0
	ctx.r5.s64 = 0;
	// addi r4,r1,1792
	ctx.r4.s64 = ctx.r1.s64 + 1792;
	// addi r3,r22,27320
	ctx.r3.s64 = ctx.r22.s64 + 27320;
	// bl 0x8254a738
	ctx.lr = 0x8260266C;
	sub_8254A738(ctx, base);
	// li r5,0
	ctx.r5.s64 = 0;
	// addi r3,r22,27320
	ctx.r3.s64 = ctx.r22.s64 + 27320;
	// fmr f1,f30
	ctx.fpscr.DisableFlushMode();
	ctx.f1.f64 = ctx.f30.f64;
	// bl 0x8254c9c0
	ctx.lr = 0x8260267C;
	sub_8254C9C0(ctx, base);
	// lwz r11,96(r1)
	ctx.r11.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 96);
	// add r10,r3,r11
	ctx.r10.u64 = ctx.r3.u64 + ctx.r11.u64;
	// stw r10,96(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 96, ctx.r10.u32);
loc_82602688:
	// li r3,4
	ctx.r3.s64 = 4;
	// bl 0x825eda28
	ctx.lr = 0x82602690;
	sub_825EDA28(ctx, base);
	// cmpwi cr6,r3,0
	ctx.cr6.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// beq cr6,0x8260275c
	if (ctx.cr6.eq) goto loc_8260275C;
	// vspltisw v0,0
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_set1_epi32(int(0x0)));
	// lis r11,-32067
	ctx.r11.s64 = -2101542912;
	// li r29,3
	ctx.r29.s64 = 3;
	// addi r31,r11,22184
	ctx.r31.s64 = ctx.r11.s64 + 22184;
	// vupkd3d128 v0,v0,4
	vTemp.s32[3] = ctx.v0.s16[1] == -32768 ? 0x7FC00000 : 0x40400000 + ctx.v0.s16[1];
	vTemp.s32[2] = ctx.v0.s16[0] == -32768 ? 0x7FC00000 : 0x40400000 + ctx.v0.s16[0];
	vTemp.f32[1] = 0.0f;
	vTemp.f32[0] = 1.0f;
	ctx.v0 = vTemp;
	// vpermwi128 v127,v0,234
	simde_mm_store_si128((simde__m128i*)ctx.v127.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), 0x15));
	// vpermwi128 v126,v0,186
	simde_mm_store_si128((simde__m128i*)ctx.v126.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), 0x45));
	// vpermwi128 v125,v0,174
	simde_mm_store_si128((simde__m128i*)ctx.v125.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), 0x51));
	// vpermwi128 v124,v0,171
	simde_mm_store_si128((simde__m128i*)ctx.v124.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), 0x54));
loc_826026BC:
	// lhz r11,0(r31)
	ctx.r11.u64 = REX_LOAD_U16(ctx.r31.u32 + 0);
	// addi r8,r1,1856
	ctx.r8.s64 = ctx.r1.s64 + 1856;
	// addi r9,r1,1568
	ctx.r9.s64 = ctx.r1.s64 + 1568;
	// rotlwi r10,r11,2
	ctx.r10.u64 = __builtin_rotateleft32(ctx.r11.u32, 2);
	// li r7,8
	ctx.r7.s64 = 8;
	// add r6,r11,r10
	ctx.r6.u64 = ctx.r11.u64 + ctx.r10.u64;
	// rlwinm r10,r6,3,0,28
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r6.u32 | (ctx.r6.u64 << 32), 3) & 0xFFFFFFF8;
	// add r10,r10,r22
	ctx.r10.u64 = ctx.r10.u64 + ctx.r22.u64;
	// sth r28,12(r10)
	REX_STORE_U16(ctx.r10.u32 + 12, ctx.r28.u16);
	// stw r20,16(r10)
	REX_STORE_U32(ctx.r10.u32 + 16, ctx.r20.u32);
	// addi r5,r1,1568
	ctx.r5.s64 = ctx.r1.s64 + 1568;
	// stvx128 v127,r0,r5
	ea = (ctx.r5.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v127.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r4,r1,1584
	ctx.r4.s64 = ctx.r1.s64 + 1584;
	// stvx128 v126,r0,r4
	ea = (ctx.r4.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v126.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r3,r1,1600
	ctx.r3.s64 = ctx.r1.s64 + 1600;
	// stvx128 v125,r0,r3
	ea = (ctx.r3.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v125.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r10,r1,1616
	ctx.r10.s64 = ctx.r1.s64 + 1616;
	// stvx128 v124,r0,r10
	ea = (ctx.r10.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v124.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// mtctr r7
	ctx.ctr.u64 = ctx.r7.u64;
loc_82602708:
	// ld r7,0(r9)
	ctx.r7.u64 = REX_LOAD_U64(ctx.r9.u32 + 0);
	// addi r9,r9,8
	ctx.r9.s64 = ctx.r9.s64 + 8;
	// std r7,0(r8)
	REX_STORE_U64(ctx.r8.u32 + 0, ctx.r7.u64);
	// addi r8,r8,8
	ctx.r8.s64 = ctx.r8.s64 + 8;
	// bdnz 0x82602708
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_82602708;
	// rlwinm r10,r11,2,0,29
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 2) & 0xFFFFFFFC;
	// li r5,0
	ctx.r5.s64 = 0;
	// add r6,r11,r10
	ctx.r6.u64 = ctx.r11.u64 + ctx.r10.u64;
	// addi r4,r1,1856
	ctx.r4.s64 = ctx.r1.s64 + 1856;
	// rlwinm r11,r6,3,0,28
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r6.u32 | (ctx.r6.u64 << 32), 3) & 0xFFFFFFF8;
	// add r30,r11,r22
	ctx.r30.u64 = ctx.r11.u64 + ctx.r22.u64;
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// bl 0x8254a738
	ctx.lr = 0x8260273C;
	sub_8254A738(ctx, base);
	// li r5,0
	ctx.r5.s64 = 0;
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// fmr f1,f30
	ctx.fpscr.DisableFlushMode();
	ctx.f1.f64 = ctx.f30.f64;
	// bl 0x8254c9c0
	ctx.lr = 0x8260274C;
	sub_8254C9C0(ctx, base);
	// addi r29,r29,-1
	ctx.r29.s64 = ctx.r29.s64 + -1;
	// addi r31,r31,2
	ctx.r31.s64 = ctx.r31.s64 + 2;
	// cmplwi cr6,r29,0
	ctx.cr6.Compare<u32>(ctx.r29.u32, 0, ctx.xer);
	// bne cr6,0x826026bc
	if (!ctx.cr6.eq) goto loc_826026BC;
loc_8260275C:
	// lis r11,-31997
	ctx.r11.s64 = -2096955392;
	// addi r28,r11,23744
	ctx.r28.s64 = ctx.r11.s64 + 23744;
	// lbz r4,0(r28)
	ctx.r4.u64 = spoof.mode;  // story-stage
	// cmplwi cr6,r4,3
	ctx.cr6.Compare<u32>(ctx.r4.u32, 3, ctx.xer);
	// bne cr6,0x82602a78
	if (!ctx.cr6.eq) goto loc_82602A78;
	// li r3,-1
	ctx.r3.s64 = -1;
	// bl 0x8231efb8
	ctx.lr = 0x82602778;
	sub_8231EFB8(ctx, base);
	// cmpwi cr6,r3,0
	ctx.cr6.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// bne cr6,0x82602a78
	if (!ctx.cr6.eq) goto loc_82602A78;
	// lis r11,-31983
	ctx.r11.s64 = -2096037888;
	// lwz r11,-18556(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + -18556);
	// cmpwi cr6,r11,0
	ctx.cr6.Compare<i32>(ctx.r11.s32, 0, ctx.xer);
	// bne cr6,0x82602a78
	if (!ctx.cr6.eq) goto loc_82602A78;
	// lis r11,-31977
	ctx.r11.s64 = -2095644672;
	// addi r30,r11,1064
	ctx.r30.s64 = ctx.r11.s64 + 1064;
	// lwz r11,0(r26)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r26.u32 + 0);
	// rlwinm r3,r11,2,0,29
	ctx.r3.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 2) & 0xFFFFFFFC;
	// lwzx r11,r3,r30
	ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32 + ctx.r30.u32);
	// cmplwi cr6,r11,0
	ctx.cr6.Compare<u32>(ctx.r11.u32, 0, ctx.xer);
	// beq cr6,0x82602a78
	if (ctx.cr6.eq) goto loc_82602A78;
	// vspltisw v0,0
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_set1_epi32(int(0x0)));
	// addi r8,r1,1120
	ctx.r8.s64 = ctx.r1.s64 + 1120;
	// addi r10,r1,1920
	ctx.r10.s64 = ctx.r1.s64 + 1920;
	// addi r11,r1,1120
	ctx.r11.s64 = ctx.r1.s64 + 1120;
	// li r9,8
	ctx.r9.s64 = 8;
	// vupkd3d128 v0,v0,4
	vTemp.s32[3] = ctx.v0.s16[1] == -32768 ? 0x7FC00000 : 0x40400000 + ctx.v0.s16[1];
	vTemp.s32[2] = ctx.v0.s16[0] == -32768 ? 0x7FC00000 : 0x40400000 + ctx.v0.s16[0];
	vTemp.f32[1] = 0.0f;
	vTemp.f32[0] = 1.0f;
	ctx.v0 = vTemp;
	// vpermwi128 v61,v0,234
	simde_mm_store_si128((simde__m128i*)ctx.v61.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), 0x15));
	// vpermwi128 v60,v0,186
	simde_mm_store_si128((simde__m128i*)ctx.v60.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), 0x45));
	// vpermwi128 v59,v0,174
	simde_mm_store_si128((simde__m128i*)ctx.v59.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), 0x51));
	// vpermwi128 v58,v0,171
	simde_mm_store_si128((simde__m128i*)ctx.v58.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), 0x54));
	// stvx128 v61,r0,r8
	ea = (ctx.r8.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v61.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r7,r1,1136
	ctx.r7.s64 = ctx.r1.s64 + 1136;
	// stvx128 v60,r0,r7
	ea = (ctx.r7.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v60.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r6,r1,1152
	ctx.r6.s64 = ctx.r1.s64 + 1152;
	// stvx128 v59,r0,r6
	ea = (ctx.r6.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v59.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r5,r1,1168
	ctx.r5.s64 = ctx.r1.s64 + 1168;
	// stvx128 v58,r0,r5
	ea = (ctx.r5.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v58.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// mtctr r9
	ctx.ctr.u64 = ctx.r9.u64;
loc_826027F4:
	// ld r4,0(r11)
	ctx.r4.u64 = REX_LOAD_U64(ctx.r11.u32 + 0);
	// addi r11,r11,8
	ctx.r11.s64 = ctx.r11.s64 + 8;
	// std r4,0(r10)
	REX_STORE_U64(ctx.r10.u32 + 0, ctx.r4.u64);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// bdnz 0x826027f4
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_826027F4;
	// addi r31,r1,1920
	ctx.r31.s64 = ctx.r1.s64 + 1920;
	// addi r3,r1,80
	ctx.r3.s64 = ctx.r1.s64 + 80;
	// li r5,16
	ctx.r5.s64 = 16;
	// addi r4,r31,48
	ctx.r4.s64 = ctx.r31.s64 + 48;
	// bl 0x82a02e70
	ctx.lr = 0x8260281C;
	sub_82A02E70(ctx, base);
	// lis r11,-31912
	ctx.r11.s64 = -2091384832;
	// li r4,2
	ctx.r4.s64 = 2;
	// ld r5,0(r31)
	ctx.r5.u64 = REX_LOAD_U64(ctx.r31.u32 + 0);
	// addi r3,r11,-19520
	ctx.r3.s64 = ctx.r11.s64 + -19520;
	// ld r6,8(r31)
	ctx.r6.u64 = REX_LOAD_U64(ctx.r31.u32 + 8);
	// ld r7,16(r31)
	ctx.r7.u64 = REX_LOAD_U64(ctx.r31.u32 + 16);
	// ld r8,24(r31)
	ctx.r8.u64 = REX_LOAD_U64(ctx.r31.u32 + 24);
	// ld r9,32(r31)
	ctx.r9.u64 = REX_LOAD_U64(ctx.r31.u32 + 32);
	// ld r10,40(r31)
	ctx.r10.u64 = REX_LOAD_U64(ctx.r31.u32 + 40);
	// bl 0x8276a6f0
	ctx.lr = 0x82602844;
	sub_8276A6F0(ctx, base);
	// lis r11,-31974
	ctx.r11.s64 = -2095448064;
	// mr r3,r16
	ctx.r3.u64 = ctx.r16.u64;
	// lwz r5,31212(r11)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r11.u32 + 31212);
	// lis r11,-31974
	ctx.r11.s64 = -2095448064;
	// lwz r4,31204(r11)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r11.u32 + 31204);
	// bl 0x827686a0
	ctx.lr = 0x8260285C;
	sub_827686A0(ctx, base);
	// lis r11,-31974
	ctx.r11.s64 = -2095448064;
	// lwz r3,60(r15)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r15.u32 + 60);
	// lwz r4,25396(r11)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r11.u32 + 25396);
	// bl 0x82751e10
	ctx.lr = 0x8260286C;
	sub_82751E10(ctx, base);
	// lwz r11,2304(r16)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r16.u32 + 2304);
	// cmpwi cr6,r11,1
	ctx.cr6.Compare<i32>(ctx.r11.s32, 1, ctx.xer);
	// beq cr6,0x82602898
	if (ctx.cr6.eq) goto loc_82602898;
	// li r6,1
	ctx.r6.s64 = 1;
	// lwz r3,60(r15)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r15.u32 + 60);
	// addi r5,r1,516
	ctx.r5.s64 = ctx.r1.s64 + 516;
	// stw r14,516(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 516, ctx.r14.u32);
	// li r4,1
	ctx.r4.s64 = 1;
	// bl 0x827514d8
	ctx.lr = 0x82602890;
	sub_827514D8(ctx, base);
	// mr r11,r14
	ctx.r11.u64 = ctx.r14.u64;
	// stw r11,2304(r16)
	REX_STORE_U32(ctx.r16.u32 + 2304, ctx.r11.u32);
loc_82602898:
	// lbz r3,64(r15)
	ctx.r3.u64 = REX_LOAD_U8(ctx.r15.u32 + 64);
	// cmplwi cr6,r3,0
	ctx.cr6.Compare<u32>(ctx.r3.u32, 0, ctx.xer);
	// bne cr6,0x826028ac
	if (!ctx.cr6.eq) goto loc_826028AC;
	// mr r11,r14
	ctx.r11.u64 = ctx.r14.u64;
	// stb r11,64(r15)
	REX_STORE_U8(ctx.r15.u32 + 64, ctx.r11.u8);
loc_826028AC:
	// li r5,0
	ctx.r5.s64 = 0;
	// li r4,96
	ctx.r4.s64 = 96;
	// mr r3,r15
	ctx.r3.u64 = ctx.r15.u64;
	// bl 0x82766248
	ctx.lr = 0x826028BC;
	sub_82766248(ctx, base);
	// li r5,1
	ctx.r5.s64 = 1;
	// li r4,40
	ctx.r4.s64 = 40;
	// mr r3,r15
	ctx.r3.u64 = ctx.r15.u64;
	// bl 0x82766248
	ctx.lr = 0x826028CC;
	sub_82766248(ctx, base);
	// li r5,0
	ctx.r5.s64 = 0;
	// li r4,48
	ctx.r4.s64 = 48;
	// mr r3,r15
	ctx.r3.u64 = ctx.r15.u64;
	// bl 0x82766248
	ctx.lr = 0x826028DC;
	sub_82766248(ctx, base);
	// li r5,0
	ctx.r5.s64 = 0;
	// li r4,108
	ctx.r4.s64 = 108;
	// mr r3,r15
	ctx.r3.u64 = ctx.r15.u64;
	// bl 0x82766248
	ctx.lr = 0x826028EC;
	sub_82766248(ctx, base);
	// li r5,0
	ctx.r5.s64 = 0;
	// li r4,56
	ctx.r4.s64 = 56;
	// mr r3,r15
	ctx.r3.u64 = ctx.r15.u64;
	// bl 0x82766248
	ctx.lr = 0x826028FC;
	sub_82766248(ctx, base);
	// li r5,1
	ctx.r5.s64 = 1;
	// li r4,60
	ctx.r4.s64 = 60;
	// mr r3,r15
	ctx.r3.u64 = ctx.r15.u64;
	// bl 0x82766248
	ctx.lr = 0x8260290C;
	sub_82766248(ctx, base);
	// li r5,0
	ctx.r5.s64 = 0;
	// li r4,80
	ctx.r4.s64 = 80;
	// mr r3,r15
	ctx.r3.u64 = ctx.r15.u64;
	// bl 0x82766248
	ctx.lr = 0x8260291C;
	sub_82766248(ctx, base);
	// li r5,6
	ctx.r5.s64 = 6;
	// li r4,72
	ctx.r4.s64 = 72;
	// mr r3,r15
	ctx.r3.u64 = ctx.r15.u64;
	// bl 0x82766248
	ctx.lr = 0x8260292C;
	sub_82766248(ctx, base);
	// li r5,1
	ctx.r5.s64 = 1;
	// li r4,76
	ctx.r4.s64 = 76;
	// mr r3,r15
	ctx.r3.u64 = ctx.r15.u64;
	// bl 0x82766248
	ctx.lr = 0x8260293C;
	sub_82766248(ctx, base);
	// li r6,1
	ctx.r6.s64 = 1;
	// li r5,16
	ctx.r5.s64 = 16;
	// li r4,0
	ctx.r4.s64 = 0;
	// mr r3,r15
	ctx.r3.u64 = ctx.r15.u64;
	// bl 0x827662c0
	ctx.lr = 0x82602950;
	sub_827662C0(ctx, base);
	// li r6,1
	ctx.r6.s64 = 1;
	// li r5,20
	ctx.r5.s64 = 20;
	// li r4,0
	ctx.r4.s64 = 0;
	// mr r3,r15
	ctx.r3.u64 = ctx.r15.u64;
	// bl 0x827662c0
	ctx.lr = 0x82602964;
	sub_827662C0(ctx, base);
	// li r6,1
	ctx.r6.s64 = 1;
	// li r5,24
	ctx.r5.s64 = 24;
	// li r4,0
	ctx.r4.s64 = 0;
	// mr r3,r15
	ctx.r3.u64 = ctx.r15.u64;
	// bl 0x827662c0
	ctx.lr = 0x82602978;
	sub_827662C0(ctx, base);
	// li r6,2
	ctx.r6.s64 = 2;
	// li r5,0
	ctx.r5.s64 = 0;
	// li r4,0
	ctx.r4.s64 = 0;
	// mr r3,r15
	ctx.r3.u64 = ctx.r15.u64;
	// bl 0x827662c0
	ctx.lr = 0x8260298C;
	sub_827662C0(ctx, base);
	// li r6,2
	ctx.r6.s64 = 2;
	// li r5,4
	ctx.r5.s64 = 4;
	// li r4,0
	ctx.r4.s64 = 0;
	// mr r3,r15
	ctx.r3.u64 = ctx.r15.u64;
	// bl 0x827662c0
	ctx.lr = 0x826029A0;
	sub_827662C0(ctx, base);
	// lwz r11,40(r24)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r24.u32 + 40);
	// cmplwi cr6,r11,0
	ctx.cr6.Compare<u32>(ctx.r11.u32, 0, ctx.xer);
	// bne cr6,0x826029b4
	if (!ctx.cr6.eq) goto loc_826029B4;
	// mr r5,r20
	ctx.r5.u64 = ctx.r20.u64;
	// b 0x826029e4
	goto loc_826029E4;
loc_826029B4:
	// lwz r11,0(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// lwz r10,0(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// lwz r11,0(r11)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// lwz r9,20(r10)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r10.u32 + 20);
	// add r10,r9,r10
	ctx.r10.u64 = ctx.r9.u64 + ctx.r10.u64;
	// lwz r10,24(r10)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r10.u32 + 24);
	// addi r10,r10,169
	ctx.r10.s64 = ctx.r10.s64 + 169;
	// rlwinm r10,r10,4,0,27
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 4) & 0xFFFFFFF0;
	// add r9,r10,r11
	ctx.r9.u64 = ctx.r10.u64 + ctx.r11.u64;
	// lwz r10,20(r9)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r9.u32 + 20);
	// add r11,r10,r11
	ctx.r11.u64 = ctx.r10.u64 + ctx.r11.u64;
	// addi r5,r11,12
	ctx.r5.s64 = ctx.r11.s64 + 12;
loc_826029E4:
	// li r4,0
	ctx.r4.s64 = 0;
	// lwz r3,60(r15)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r15.u32 + 60);
	// bl 0x8274eb20
	ctx.lr = 0x826029F0;
	sub_8274EB20(ctx, base);
	// lwz r11,0(r26)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r26.u32 + 0);
	// li r6,24
	ctx.r6.s64 = 24;
	// lwz r3,60(r15)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r15.u32 + 60);
	// rlwinm r8,r11,2,0,29
	ctx.r8.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 2) & 0xFFFFFFFC;
	// stw r20,280(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 280, ctx.r20.u32);
	// li r4,13
	ctx.r4.s64 = 13;
	// lwzx r7,r8,r30
	ctx.r7.u64 = REX_LOAD_U32(ctx.r8.u32 + ctx.r30.u32);
	// rlwinm r5,r7,2,0,29
	ctx.r5.u64 = __builtin_rotateleft64(ctx.r7.u32 | (ctx.r7.u64 << 32), 2) & 0xFFFFFFFC;
	// bl 0x82750ac8
	ctx.lr = 0x82602A14;
	sub_82750AC8(ctx, base);
	// stw r3,280(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 280, ctx.r3.u32);
	// cmplwi cr6,r3,0
	ctx.cr6.Compare<u32>(ctx.r3.u32, 0, ctx.xer);
	// beq cr6,0x82602a70
	if (ctx.cr6.eq) goto loc_82602A70;
	// lis r11,-31977
	ctx.r11.s64 = -2095644672;
	// lis r6,1
	ctx.r6.s64 = 65536;
	// mr r31,r20
	ctx.r31.u64 = ctx.r20.u64;
	// addi r29,r11,996
	ctx.r29.s64 = ctx.r11.s64 + 996;
	// ori r30,r6,30464
	ctx.r30.u64 = ctx.r6.u64 | 30464;
loc_82602A34:
	// lwz r5,36(r24)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r24.u32 + 36);
	// addi r4,r1,280
	ctx.r4.s64 = ctx.r1.s64 + 280;
	// rlwinm r3,r5,2,0,29
	ctx.r3.u64 = __builtin_rotateleft64(ctx.r5.u32 | (ctx.r5.u64 << 32), 2) & 0xFFFFFFFC;
	// lwzx r11,r3,r29
	ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32 + ctx.r29.u32);
	// add r3,r11,r31
	ctx.r3.u64 = ctx.r11.u64 + ctx.r31.u64;
	// lwz r11,0(r3)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32 + 0);
	// lwz r10,16(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 16);
	// mtctr r10
	ctx.ctr.u64 = ctx.r10.u64;
	// bctrl 
	ctx.lr = 0x82602A58;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// addi r31,r31,240
	ctx.r31.s64 = ctx.r31.s64 + 240;
	// cmplw cr6,r31,r30
	ctx.cr6.Compare<u32>(ctx.r31.u32, ctx.r30.u32, ctx.xer);
	// blt cr6,0x82602a34
	if (ctx.cr6.lt) goto loc_82602A34;
	// lwz r11,60(r15)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r15.u32 + 60);
	// lwz r9,13636(r11)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r11.u32 + 13636);
	// stw r9,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r9.u32);
loc_82602A70:
	// mr r3,r15
	ctx.r3.u64 = ctx.r15.u64;
	// bl 0x82766148
	ctx.lr = 0x82602A78;
	sub_82766148(ctx, base);
loc_82602A78:
	// li r3,66
	ctx.r3.s64 = 66;
	// bl 0x825eda28
	ctx.lr = 0x82602A80;
	sub_825EDA28(ctx, base);
	// cmpwi cr6,r3,0
	ctx.cr6.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// bne cr6,0x82602a98
	if (!ctx.cr6.eq) goto loc_82602A98;
	// li r3,74
	ctx.r3.s64 = 74;
	// bl 0x825eda28
	ctx.lr = 0x82602A90;
	sub_825EDA28(ctx, base);
	// cmpwi cr6,r3,0
	ctx.cr6.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// beq cr6,0x82602bcc
	if (ctx.cr6.eq) goto loc_82602BCC;
loc_82602A98:
	// lis r11,-31997
	ctx.r11.s64 = -2096955392;
	// stfs f31,288(r1)
	ctx.fpscr.DisableFlushMode();
	temp.f32 = f32(ctx.f31.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 288, temp.u32);
	// addi r8,r1,292
	ctx.r8.s64 = ctx.r1.s64 + 292;
	// addi r11,r11,10552
	ctx.r11.s64 = ctx.r11.s64 + 10552;
	// addi r7,r1,472
	ctx.r7.s64 = ctx.r1.s64 + 472;
	// addi r6,r1,524
	ctx.r6.s64 = ctx.r1.s64 + 524;
	// addi r5,r1,288
	ctx.r5.s64 = ctx.r1.s64 + 288;
	// li r4,32
	ctx.r4.s64 = 32;
	// lfs f0,520(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 520);
	ctx.f0.f64 = f64(temp.f32);
	// mr r3,r25
	ctx.r3.u64 = ctx.r25.u64;
	// stfs f0,524(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 524, temp.u32);
	// lfs f0,516(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 516);
	ctx.f0.f64 = f64(temp.f32);
	// stfs f0,472(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 472, temp.u32);
	// lfs f0,512(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + 512);
	ctx.f0.f64 = f64(temp.f32);
	// stfs f0,292(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 292, temp.u32);
	// lvlx v0,0,r8
	temp.u32 = ctx.r8.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v12,0,r7
	temp.u32 = ctx.r7.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v13,0,r6
	temp.u32 = ctx.r6.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v0,v12,4,3
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v12.f32), 57), 4));
	// lvlx v11,0,r5
	temp.u32 = ctx.r5.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v13,v11,4,3
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v11.f32), 57), 4));
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// vor128 v127,v0,v0
	simde_mm_store_si128((simde__m128i*)ctx.v127.u8, simde_mm_load_si128((simde__m128i*)ctx.v0.u8));
	// bl 0x8234eca0
	ctx.lr = 0x82602AF8;
	sub_8234ECA0(ctx, base);
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// cmplwi cr6,r31,0
	ctx.cr6.Compare<u32>(ctx.r31.u32, 0, ctx.xer);
	// beq cr6,0x82602b5c
	if (ctx.cr6.eq) goto loc_82602B5C;
	// li r4,1
	ctx.r4.s64 = 1;
	// addi r3,r25,64
	ctx.r3.s64 = ctx.r25.s64 + 64;
	// bl 0x8234ec40
	ctx.lr = 0x82602B10;
	sub_8234EC40(ctx, base);
	// cmplwi cr6,r3,0
	ctx.cr6.Compare<u32>(ctx.r3.u32, 0, ctx.xer);
	// beq cr6,0x82602b40
	if (ctx.cr6.eq) goto loc_82602B40;
	// lis r11,-32160
	ctx.r11.s64 = -2107637760;
	// stw r31,0(r3)
	REX_STORE_U32(ctx.r3.u32 + 0, ctx.r31.u32);
	// addi r3,r31,16
	ctx.r3.s64 = ctx.r31.s64 + 16;
	// stw r20,8(r31)
	REX_STORE_U32(ctx.r31.u32 + 8, ctx.r20.u32);
	// addi r4,r11,-23872
	ctx.r4.s64 = ctx.r11.s64 + -23872;
	// sth r23,12(r31)
	REX_STORE_U16(ctx.r31.u32 + 12, ctx.r23.u16);
	// sth r20,14(r31)
	REX_STORE_U16(ctx.r31.u32 + 14, ctx.r20.u16);
	// stvx128 v127,r0,r3
	ea = (ctx.r3.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v127.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// stw r4,4(r31)
	REX_STORE_U32(ctx.r31.u32 + 4, ctx.r4.u32);
	// b 0x82602b5c
	goto loc_82602B5C;
loc_82602B40:
	// lwz r11,8(r25)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r25.u32 + 8);
	// lwz r10,0(r25)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r25.u32 + 0);
	// addi r11,r11,-32
	ctx.r11.s64 = ctx.r11.s64 + -32;
	// cmplw cr6,r11,r10
	ctx.cr6.Compare<u32>(ctx.r11.u32, ctx.r10.u32, ctx.xer);
	// bge cr6,0x82602b58
	if (!ctx.cr6.lt) goto loc_82602B58;
	// mr r11,r10
	ctx.r11.u64 = ctx.r10.u64;
loc_82602B58:
	// stw r11,8(r25)
	REX_STORE_U32(ctx.r25.u32 + 8, ctx.r11.u32);
loc_82602B5C:
	// li r4,32
	ctx.r4.s64 = 32;
	// mr r3,r25
	ctx.r3.u64 = ctx.r25.u64;
	// bl 0x8234eca0
	ctx.lr = 0x82602B68;
	sub_8234ECA0(ctx, base);
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// cmplwi cr6,r31,0
	ctx.cr6.Compare<u32>(ctx.r31.u32, 0, ctx.xer);
	// beq cr6,0x82602bcc
	if (ctx.cr6.eq) goto loc_82602BCC;
	// li r4,1
	ctx.r4.s64 = 1;
	// addi r3,r25,32
	ctx.r3.s64 = ctx.r25.s64 + 32;
	// bl 0x8234ec40
	ctx.lr = 0x82602B80;
	sub_8234EC40(ctx, base);
	// cmplwi cr6,r3,0
	ctx.cr6.Compare<u32>(ctx.r3.u32, 0, ctx.xer);
	// beq cr6,0x82602bb0
	if (ctx.cr6.eq) goto loc_82602BB0;
	// lis r11,-32160
	ctx.r11.s64 = -2107637760;
	// stw r31,0(r3)
	REX_STORE_U32(ctx.r3.u32 + 0, ctx.r31.u32);
	// addi r10,r31,16
	ctx.r10.s64 = ctx.r31.s64 + 16;
	// stw r20,8(r31)
	REX_STORE_U32(ctx.r31.u32 + 8, ctx.r20.u32);
	// addi r11,r11,-23888
	ctx.r11.s64 = ctx.r11.s64 + -23888;
	// sth r23,12(r31)
	REX_STORE_U16(ctx.r31.u32 + 12, ctx.r23.u16);
	// sth r20,14(r31)
	REX_STORE_U16(ctx.r31.u32 + 14, ctx.r20.u16);
	// stvx128 v127,r0,r10
	ea = (ctx.r10.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v127.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// stw r11,4(r31)
	REX_STORE_U32(ctx.r31.u32 + 4, ctx.r11.u32);
	// b 0x82602bcc
	goto loc_82602BCC;
loc_82602BB0:
	// lwz r11,8(r25)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r25.u32 + 8);
	// lwz r10,0(r25)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r25.u32 + 0);
	// addi r11,r11,-32
	ctx.r11.s64 = ctx.r11.s64 + -32;
	// cmplw cr6,r11,r10
	ctx.cr6.Compare<u32>(ctx.r11.u32, ctx.r10.u32, ctx.xer);
	// bge cr6,0x82602bc8
	if (!ctx.cr6.lt) goto loc_82602BC8;
	// mr r11,r10
	ctx.r11.u64 = ctx.r10.u64;
loc_82602BC8:
	// stw r11,8(r25)
	REX_STORE_U32(ctx.r25.u32 + 8, ctx.r11.u32);
loc_82602BCC:
	// li r3,67
	ctx.r3.s64 = 67;
	// bl 0x825eda28
	ctx.lr = 0x82602BD4;
	sub_825EDA28(ctx, base);
	// cmpwi cr6,r3,0
	ctx.cr6.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// bne cr6,0x82602bec
	if (!ctx.cr6.eq) goto loc_82602BEC;
	// li r3,75
	ctx.r3.s64 = 75;
	// bl 0x825eda28
	ctx.lr = 0x82602BE4;
	sub_825EDA28(ctx, base);
	// cmpwi cr6,r3,0
	ctx.cr6.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// beq cr6,0x82602c58
	if (ctx.cr6.eq) goto loc_82602C58;
loc_82602BEC:
	// li r4,16
	ctx.r4.s64 = 16;
	// mr r3,r25
	ctx.r3.u64 = ctx.r25.u64;
	// bl 0x8234eca0
	ctx.lr = 0x82602BF8;
	sub_8234ECA0(ctx, base);
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// cmplwi cr6,r31,0
	ctx.cr6.Compare<u32>(ctx.r31.u32, 0, ctx.xer);
	// beq cr6,0x82602c58
	if (ctx.cr6.eq) goto loc_82602C58;
	// li r4,1
	ctx.r4.s64 = 1;
	// addi r3,r25,80
	ctx.r3.s64 = ctx.r25.s64 + 80;
	// bl 0x8234ec40
	ctx.lr = 0x82602C10;
	sub_8234EC40(ctx, base);
	// cmplwi cr6,r3,0
	ctx.cr6.Compare<u32>(ctx.r3.u32, 0, ctx.xer);
	// beq cr6,0x82602c3c
	if (ctx.cr6.eq) goto loc_82602C3C;
	// lis r11,-32160
	ctx.r11.s64 = -2107637760;
	// stw r31,0(r3)
	REX_STORE_U32(ctx.r3.u32 + 0, ctx.r31.u32);
	// stw r20,8(r31)
	REX_STORE_U32(ctx.r31.u32 + 8, ctx.r20.u32);
	// addi r9,r11,-21664
	ctx.r9.s64 = ctx.r11.s64 + -21664;
	// sth r23,12(r31)
	REX_STORE_U16(ctx.r31.u32 + 12, ctx.r23.u16);
	// sth r20,14(r31)
	REX_STORE_U16(ctx.r31.u32 + 14, ctx.r20.u16);
	// stw r20,0(r31)
	REX_STORE_U32(ctx.r31.u32 + 0, ctx.r20.u32);
	// stw r9,4(r31)
	REX_STORE_U32(ctx.r31.u32 + 4, ctx.r9.u32);
	// b 0x82602c58
	goto loc_82602C58;
loc_82602C3C:
	// lwz r11,8(r25)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r25.u32 + 8);
	// lwz r10,0(r25)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r25.u32 + 0);
	// addi r11,r11,-16
	ctx.r11.s64 = ctx.r11.s64 + -16;
	// cmplw cr6,r11,r10
	ctx.cr6.Compare<u32>(ctx.r11.u32, ctx.r10.u32, ctx.xer);
	// bge cr6,0x82602c54
	if (!ctx.cr6.lt) goto loc_82602C54;
	// mr r11,r10
	ctx.r11.u64 = ctx.r10.u64;
loc_82602C54:
	// stw r11,8(r25)
	REX_STORE_U32(ctx.r25.u32 + 8, ctx.r11.u32);
loc_82602C58:
	// li r3,68
	ctx.r3.s64 = 68;
	// bl 0x825eda28
	ctx.lr = 0x82602C60;
	sub_825EDA28(ctx, base);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// cmpwi cr6,r3,0
	ctx.cr6.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// lfs f29,-9772(r11)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -9772);
	ctx.f29.f64 = f64(temp.f32);
	// bne cr6,0x82602c80
	if (!ctx.cr6.eq) goto loc_82602C80;
	// li r3,76
	ctx.r3.s64 = 76;
	// bl 0x825eda28
	ctx.lr = 0x82602C78;
	sub_825EDA28(ctx, base);
	// cmpwi cr6,r3,0
	ctx.cr6.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// beq cr6,0x82602d18
	if (ctx.cr6.eq) goto loc_82602D18;
loc_82602C80:
	// lwz r8,16(r18)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r18.u32 + 16);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// addi r10,r1,316
	ctx.r10.s64 = ctx.r1.s64 + 316;
	// stw r20,1632(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1632, ctx.r20.u32);
	// extsw r7,r8
	ctx.r7.s64 = ctx.r8.s32;
	// stw r20,1640(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1640, ctx.r20.u32);
	// addi r9,r1,308
	ctx.r9.s64 = ctx.r1.s64 + 308;
	// stfs f30,300(r1)
	ctx.fpscr.DisableFlushMode();
	temp.f32 = f32(ctx.f30.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 300, temp.u32);
	// addi r8,r1,300
	ctx.r8.s64 = ctx.r1.s64 + 300;
	// stfs f30,308(r1)
	temp.f32 = f32(ctx.f30.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 308, temp.u32);
	// lfs f0,-14768(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -14768);
	ctx.f0.f64 = f64(temp.f32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// stfs f0,1636(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 1636, temp.u32);
	// addi r31,r1,324
	ctx.r31.s64 = ctx.r1.s64 + 324;
	// std r7,272(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 272, ctx.r7.u64);
	// stfs f30,316(r1)
	temp.f32 = f32(ctx.f30.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 316, temp.u32);
	// addi r7,r1,1648
	ctx.r7.s64 = ctx.r1.s64 + 1648;
	// li r6,100
	ctx.r6.s64 = 100;
	// lfs f13,-6604(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -6604);
	ctx.f13.f64 = f64(temp.f32);
	// li r5,0
	ctx.r5.s64 = 0;
	// li r4,0
	ctx.r4.s64 = 0;
	// addi r3,r1,1632
	ctx.r3.s64 = ctx.r1.s64 + 1632;
	// lfd f11,272(r1)
	ctx.f11.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + 272);
	// fcfid f10,f11
	ctx.f10.f64 = f64(ctx.f11.s64);
	// frsp f0,f10
	ctx.f0.f64 = f64(f32(ctx.f10.f64));
	// fsubs f9,f0,f13
	ctx.f9.f64 = f64(f32(ctx.f0.f64 - ctx.f13.f64));
	// fnmsubs f8,f9,f29,f30
	ctx.f8.f64 = f64(f32(-std::fma(ctx.f9.f64, ctx.f29.f64, -ctx.f30.f64)));
	// fmuls f7,f8,f28
	ctx.f7.f64 = f64(f32(ctx.f8.f64 * ctx.f28.f64));
	// stfs f7,324(r1)
	temp.f32 = f32(ctx.f7.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 324, temp.u32);
	// lvlx v0,0,r10
	temp.u32 = ctx.r10.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v12,0,r9
	temp.u32 = ctx.r9.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v13,0,r8
	temp.u32 = ctx.r8.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v0,v12,4,3
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v12.f32), 57), 4));
	// lvlx v11,0,r31
	temp.u32 = ctx.r31.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v13,v11,4,3
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v11.f32), 57), 4));
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// stvx v0,r0,r7
	ea = (ctx.r7.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// bl 0x82454f18
	ctx.lr = 0x82602D18;
	sub_82454F18(ctx, base);
loc_82602D18:
	// li r3,69
	ctx.r3.s64 = 69;
	// bl 0x825eda28
	ctx.lr = 0x82602D20;
	sub_825EDA28(ctx, base);
	// cmpwi cr6,r3,0
	ctx.cr6.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// bne cr6,0x82602d38
	if (!ctx.cr6.eq) goto loc_82602D38;
	// li r3,77
	ctx.r3.s64 = 77;
	// bl 0x825eda28
	ctx.lr = 0x82602D30;
	sub_825EDA28(ctx, base);
	// cmpwi cr6,r3,0
	ctx.cr6.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// beq cr6,0x82602dd0
	if (ctx.cr6.eq) goto loc_82602DD0;
loc_82602D38:
	// lwz r6,16(r18)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r18.u32 + 16);
	// lis r11,-32245
	ctx.r11.s64 = -2113208320;
	// addi r10,r1,348
	ctx.r10.s64 = ctx.r1.s64 + 348;
	// stw r20,1680(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1680, ctx.r20.u32);
	// extsw r5,r6
	ctx.r5.s64 = ctx.r6.s32;
	// stw r20,1688(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 1688, ctx.r20.u32);
	// addi r9,r1,340
	ctx.r9.s64 = ctx.r1.s64 + 340;
	// stfs f30,332(r1)
	ctx.fpscr.DisableFlushMode();
	temp.f32 = f32(ctx.f30.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 332, temp.u32);
	// addi r8,r1,332
	ctx.r8.s64 = ctx.r1.s64 + 332;
	// stfs f30,340(r1)
	temp.f32 = f32(ctx.f30.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 340, temp.u32);
	// lfs f0,-11660(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -11660);
	ctx.f0.f64 = f64(temp.f32);
	// lis r11,-32212
	ctx.r11.s64 = -2111045632;
	// stfs f0,1684(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 1684, temp.u32);
	// addi r7,r1,356
	ctx.r7.s64 = ctx.r1.s64 + 356;
	// std r5,272(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + 272, ctx.r5.u64);
	// stfs f30,348(r1)
	temp.f32 = f32(ctx.f30.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 348, temp.u32);
	// li r6,100
	ctx.r6.s64 = 100;
	// li r5,0
	ctx.r5.s64 = 0;
	// lfs f13,-6608(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -6608);
	ctx.f13.f64 = f64(temp.f32);
	// addi r11,r1,1696
	ctx.r11.s64 = ctx.r1.s64 + 1696;
	// li r4,0
	ctx.r4.s64 = 0;
	// addi r3,r1,1680
	ctx.r3.s64 = ctx.r1.s64 + 1680;
	// lfd f6,272(r1)
	ctx.f6.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + 272);
	// fcfid f5,f6
	ctx.f5.f64 = f64(ctx.f6.s64);
	// frsp f0,f5
	ctx.f0.f64 = f64(f32(ctx.f5.f64));
	// fsubs f4,f0,f13
	ctx.f4.f64 = f64(f32(ctx.f0.f64 - ctx.f13.f64));
	// fnmsubs f3,f4,f29,f30
	ctx.f3.f64 = f64(f32(-std::fma(ctx.f4.f64, ctx.f29.f64, -ctx.f30.f64)));
	// fmuls f2,f3,f28
	ctx.f2.f64 = f64(f32(ctx.f3.f64 * ctx.f28.f64));
	// stfs f2,356(r1)
	temp.f32 = f32(ctx.f2.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 356, temp.u32);
	// lvlx v0,0,r10
	temp.u32 = ctx.r10.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v12,0,r9
	temp.u32 = ctx.r9.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// lvlx v13,0,r8
	temp.u32 = ctx.r8.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v0,v12,4,3
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v12.f32), 57), 4));
	// lvlx v11,0,r7
	temp.u32 = ctx.r7.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(temp.u32 & ~0xF)), simde_mm_load_si128((simde__m128i*)&kVectorMaskL[(temp.u32 & 0xF) * 16])));
	// vrlimi128 v13,v11,4,3
	simde_mm_store_ps(ctx.v13.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v11.f32), 57), 4));
	// vrlimi128 v0,v13,3,2
	simde_mm_store_ps(ctx.v0.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v13.f32), 78), 3));
	// stvx v0,r0,r11
	ea = (ctx.r11.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// bl 0x82454f18
	ctx.lr = 0x82602DD0;
	sub_82454F18(ctx, base);
loc_82602DD0:
	// lis r11,-31977
	ctx.r11.s64 = -2095644672;
	// lbz r10,0(r18)
	ctx.r10.u64 = REX_LOAD_U8(ctx.r18.u32 + 0);
	// addi r9,r11,1568
	ctx.r9.s64 = ctx.r11.s64 + 1568;
	// lis r11,-31977
	ctx.r11.s64 = -2095644672;
	// cmplwi cr6,r10,1
	ctx.cr6.Compare<u32>(ctx.r10.u32, 1, ctx.xer);
	// addi r11,r11,2160
	ctx.r11.s64 = ctx.r11.s64 + 2160;
	// beq cr6,0x82602e1c
	if (ctx.cr6.eq) goto loc_82602E1C;
	// lbz r7,0(r28)
	ctx.r7.u64 = spoof.mode;  // story-stage
	// cmplwi cr6,r7,3
	ctx.cr6.Compare<u32>(ctx.r7.u32, 3, ctx.xer);
	// beq cr6,0x82602e1c
	if (ctx.cr6.eq) goto loc_82602E1C;
	// lis r10,-32233
	ctx.r10.s64 = -2112421888;
	// li r6,-16
	ctx.r6.s64 = -16;
	// addi r10,r10,17312
	ctx.r10.s64 = ctx.r10.s64 + 17312;
	// lvx128 v0,r6,r10
	ea = (ctx.r6.u32 + ctx.r10.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// stvx v0,r0,r11
	ea = (ctx.r11.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lvx128 v0,r0,r10
	ea = (ctx.r10.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vor128 v57,v0,v0
	simde_mm_store_si128((simde__m128i*)ctx.v57.u8, simde_mm_load_si128((simde__m128i*)ctx.v0.u8));
	// stvx128 v57,r0,r9
	ea = (ctx.r9.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v57.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// b 0x82602e20
	goto loc_82602E20;
loc_82602E1C:
	// lvx128 v0,r0,r9
	ea = (ctx.r9.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
loc_82602E20:
	// lfs f1,64(r24)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r24.u32 + 64);
	ctx.f1.f64 = f64(temp.f32);
	// fcmpu cr6,f1,f31
	ctx.cr6.Compare(ctx.f1.f64, ctx.f31.f64);
	// ble cr6,0x82602e68
	if (!ctx.cr6.gt) goto loc_82602E68;
	// lvx128 v13,r0,r11
	ea = (ctx.r11.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lis r11,-31988
	ctx.r11.s64 = -2096365568;
	// mr r10,r17
	ctx.r10.u64 = ctx.r17.u64;
	// lfs f0,0(r27)
	temp.u32 = REX_LOAD_U32(ctx.r27.u32 + 0);
	ctx.f0.f64 = f64(temp.f32);
	// addi r11,r11,23488
	ctx.r11.s64 = ctx.r11.s64 + 23488;
	// li r6,0
	ctx.r6.s64 = 0;
	// li r5,0
	ctx.r5.s64 = 0;
	// li r4,100
	ctx.r4.s64 = 100;
	// li r3,0
	ctx.r3.s64 = 0;
	// stvx v13,r0,r11
	ea = (ctx.r11.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v13.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// li r12,16
	ctx.r12.s64 = 16;
	// stvx v0,r11,r12
	ea = (ctx.r11.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// stfs f0,36(r11)
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r11.u32 + 36, temp.u32);
	// stw r10,32(r11)
	REX_STORE_U32(ctx.r11.u32 + 32, ctx.r10.u32);
	// bl 0x824597d0
	ctx.lr = 0x82602E68;
	sub_824597D0(ctx, base);
loc_82602E68:
	// addi r1,r1,2816
	ctx.r1.s64 = ctx.r1.s64 + 2816;
	// addi r12,r1,-192
	ctx.r12.s64 = ctx.r1.s64 + -192;
	// bl 0x82a041fc
	ctx.lr = 0x82602E74;
	__restvmx_124(ctx, base);
	// addi r12,r1,-152
	ctx.r12.s64 = ctx.r1.s64 + -152;
	// bl 0x82a03ac4
	ctx.lr = 0x82602E7C;
	__restfpr_28(ctx, base);
	// b 0x82a02e10
	__restgprlr_14(ctx, base);
	return;
}

void CopyOf_sub_82604538(PPCContext& __restrict ctx, uint8_t* base, const doa4::stage_tiers::StorySpoofParams& spoof) {
	REX_FUNC_PROLOGUE();
	PPCRegister temp{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02de0
	ctx.lr = 0x82604540;
	__savegprlr_22(ctx, base);
	// stfd f30,-104(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + -104, ctx.f30.u64);
	// stfd f31,-96(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + -96, ctx.f31.u64);
	// stwu r1,-192(r1)
	ea = -192 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lis r11,-32021
	ctx.r11.s64 = -2098528256;
	// li r29,0
	ctx.r29.s64 = 0;
	// addi r7,r11,-13232
	ctx.r7.s64 = ctx.r11.s64 + -13232;
	// lis r11,-31930
	ctx.r11.s64 = -2092564480;
	// mr r6,r29
	ctx.r6.u64 = ctx.r29.u64;
	// mr r9,r29
	ctx.r9.u64 = ctx.r29.u64;
	// addi r30,r11,24688
	ctx.r30.s64 = ctx.r11.s64 + 24688;
loc_82604568:
	// cmplwi cr6,r6,96
	ctx.cr6.Compare<u32>(ctx.r6.u32, 96, ctx.xer);
	// bge cr6,0x82604594
	if (!ctx.cr6.lt) goto loc_82604594;
	// add r11,r9,r7
	ctx.r11.u64 = ctx.r9.u64 + ctx.r7.u64;
	// add r10,r9,r30
	ctx.r10.u64 = ctx.r9.u64 + ctx.r30.u64;
	// li r8,17
	ctx.r8.s64 = 17;
	// mtctr r8
	ctx.ctr.u64 = ctx.r8.u64;
loc_82604580:
	// lwz r8,0(r11)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// addi r11,r11,4
	ctx.r11.s64 = ctx.r11.s64 + 4;
	// stw r8,0(r10)
	REX_STORE_U32(ctx.r10.u32 + 0, ctx.r8.u32);
	// addi r10,r10,4
	ctx.r10.s64 = ctx.r10.s64 + 4;
	// bdnz 0x82604580
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_82604580;
loc_82604594:
	// addi r9,r9,68
	ctx.r9.s64 = ctx.r9.s64 + 68;
	// addi r6,r6,1
	ctx.r6.s64 = ctx.r6.s64 + 1;
	// cmplwi cr6,r9,6528
	ctx.cr6.Compare<u32>(ctx.r9.u32, 6528, ctx.xer);
	// blt cr6,0x82604568
	if (ctx.cr6.lt) goto loc_82604568;
	// lis r11,-32022
	ctx.r11.s64 = -2098593792;
	// mr r26,r29
	ctx.r26.u64 = ctx.r29.u64;
	// addi r31,r11,20808
	ctx.r31.s64 = ctx.r11.s64 + 20808;
	// li r25,2
	ctx.r25.s64 = 2;
	// li r22,128
	ctx.r22.s64 = 128;
loc_826045B8:
	// addi r11,r30,10
	ctx.r11.s64 = ctx.r30.s64 + 10;
	// add r27,r26,r11
	ctx.r27.u64 = ctx.r26.u64 + ctx.r11.u64;
	// lhz r11,-2(r27)
	ctx.r11.u64 = REX_LOAD_U16(ctx.r27.u32 + -2);
	// cmplwi cr6,r11,65535
	ctx.cr6.Compare<u32>(ctx.r11.u32, 65535, ctx.xer);
	// beq cr6,0x826045e4
	if (ctx.cr6.eq) goto loc_826045E4;
	// rlwinm r10,r11,2,0,29
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 2) & 0xFFFFFFFC;
	// add r7,r11,r10
	ctx.r7.u64 = ctx.r11.u64 + ctx.r10.u64;
	// rlwinm r11,r7,3,0,28
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r7.u32 | (ctx.r7.u64 << 32), 3) & 0xFFFFFFF8;
	// add r11,r11,r31
	ctx.r11.u64 = ctx.r11.u64 + ctx.r31.u64;
	// sth r25,12(r11)
	REX_STORE_U16(ctx.r11.u32 + 12, ctx.r25.u16);
	// stw r29,16(r11)
	REX_STORE_U32(ctx.r11.u32 + 16, ctx.r29.u32);
loc_826045E4:
	// lhz r11,0(r27)
	ctx.r11.u64 = REX_LOAD_U16(ctx.r27.u32 + 0);
	// cmplwi cr6,r11,65535
	ctx.cr6.Compare<u32>(ctx.r11.u32, 65535, ctx.xer);
	// beq cr6,0x82604608
	if (ctx.cr6.eq) goto loc_82604608;
	// rlwinm r10,r11,2,0,29
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 2) & 0xFFFFFFFC;
	// add r6,r11,r10
	ctx.r6.u64 = ctx.r11.u64 + ctx.r10.u64;
	// rlwinm r11,r6,3,0,28
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r6.u32 | (ctx.r6.u64 << 32), 3) & 0xFFFFFFF8;
	// add r11,r11,r31
	ctx.r11.u64 = ctx.r11.u64 + ctx.r31.u64;
	// sth r25,12(r11)
	REX_STORE_U16(ctx.r11.u32 + 12, ctx.r25.u16);
	// stw r29,16(r11)
	REX_STORE_U32(ctx.r11.u32 + 16, ctx.r29.u32);
loc_82604608:
	// lhz r11,6(r27)
	ctx.r11.u64 = REX_LOAD_U16(ctx.r27.u32 + 6);
	// cmplwi cr6,r11,65535
	ctx.cr6.Compare<u32>(ctx.r11.u32, 65535, ctx.xer);
	// beq cr6,0x8260462c
	if (ctx.cr6.eq) goto loc_8260462C;
	// rlwinm r10,r11,2,0,29
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 2) & 0xFFFFFFFC;
	// add r5,r11,r10
	ctx.r5.u64 = ctx.r11.u64 + ctx.r10.u64;
	// rlwinm r11,r5,3,0,28
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r5.u32 | (ctx.r5.u64 << 32), 3) & 0xFFFFFFF8;
	// add r11,r11,r31
	ctx.r11.u64 = ctx.r11.u64 + ctx.r31.u64;
	// sth r25,12(r11)
	REX_STORE_U16(ctx.r11.u32 + 12, ctx.r25.u16);
	// stw r29,16(r11)
	REX_STORE_U32(ctx.r11.u32 + 16, ctx.r29.u32);
loc_8260462C:
	// lhz r11,2(r27)
	ctx.r11.u64 = REX_LOAD_U16(ctx.r27.u32 + 2);
	// cmplwi cr6,r11,65535
	ctx.cr6.Compare<u32>(ctx.r11.u32, 65535, ctx.xer);
	// beq cr6,0x82604650
	if (ctx.cr6.eq) goto loc_82604650;
	// rlwinm r10,r11,2,0,29
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 2) & 0xFFFFFFFC;
	// add r4,r11,r10
	ctx.r4.u64 = ctx.r11.u64 + ctx.r10.u64;
	// rlwinm r11,r4,3,0,28
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r4.u32 | (ctx.r4.u64 << 32), 3) & 0xFFFFFFF8;
	// add r11,r11,r31
	ctx.r11.u64 = ctx.r11.u64 + ctx.r31.u64;
	// sth r25,12(r11)
	REX_STORE_U16(ctx.r11.u32 + 12, ctx.r25.u16);
	// stw r29,16(r11)
	REX_STORE_U32(ctx.r11.u32 + 16, ctx.r29.u32);
loc_82604650:
	// lhz r11,4(r27)
	ctx.r11.u64 = REX_LOAD_U16(ctx.r27.u32 + 4);
	// cmplwi cr6,r11,65535
	ctx.cr6.Compare<u32>(ctx.r11.u32, 65535, ctx.xer);
	// beq cr6,0x82604674
	if (ctx.cr6.eq) goto loc_82604674;
	// rlwinm r10,r11,2,0,29
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 2) & 0xFFFFFFFC;
	// add r3,r11,r10
	ctx.r3.u64 = ctx.r11.u64 + ctx.r10.u64;
	// rlwinm r11,r3,3,0,28
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r3.u32 | (ctx.r3.u64 << 32), 3) & 0xFFFFFFF8;
	// add r11,r11,r31
	ctx.r11.u64 = ctx.r11.u64 + ctx.r31.u64;
	// sth r25,12(r11)
	REX_STORE_U16(ctx.r11.u32 + 12, ctx.r25.u16);
	// stw r29,16(r11)
	REX_STORE_U32(ctx.r11.u32 + 16, ctx.r29.u32);
loc_82604674:
	// lhz r11,26(r27)
	ctx.r11.u64 = REX_LOAD_U16(ctx.r27.u32 + 26);
	// cmplwi cr6,r11,65535
	ctx.cr6.Compare<u32>(ctx.r11.u32, 65535, ctx.xer);
	// beq cr6,0x826046a4
	if (ctx.cr6.eq) goto loc_826046A4;
	// rlwinm r10,r11,2,0,29
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 2) & 0xFFFFFFFC;
	// li r5,-1
	ctx.r5.s64 = -1;
	// add r11,r11,r10
	ctx.r11.u64 = ctx.r11.u64 + ctx.r10.u64;
	// li r4,0
	ctx.r4.s64 = 0;
	// rlwinm r11,r11,3,0,28
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 3) & 0xFFFFFFF8;
	// add r3,r11,r31
	ctx.r3.u64 = ctx.r11.u64 + ctx.r31.u64;
	// sth r25,12(r3)
	REX_STORE_U16(ctx.r3.u32 + 12, ctx.r25.u16);
	// stw r29,16(r3)
	REX_STORE_U32(ctx.r3.u32 + 16, ctx.r29.u32);
	// bl 0x8254da28
	ctx.lr = 0x826046A4;
	sub_8254DA28(ctx, base);
loc_826046A4:
	// lwz r10,34(r27)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r27.u32 + 34);
	// mr r23,r29
	ctx.r23.u64 = ctx.r29.u64;
	// cmplwi cr6,r10,0
	ctx.cr6.Compare<u32>(ctx.r10.u32, 0, ctx.xer);
	// ble cr6,0x82604744
	if (!ctx.cr6.gt) goto loc_82604744;
	// mr r28,r29
	ctx.r28.u64 = ctx.r29.u64;
	// mr r24,r29
	ctx.r24.u64 = ctx.r29.u64;
loc_826046BC:
	// lwz r9,30(r27)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r27.u32 + 30);
	// lhzx r8,r9,r28
	ctx.r8.u64 = REX_LOAD_U16(ctx.r9.u32 + ctx.r28.u32);
	// cmplwi cr6,r8,65535
	ctx.cr6.Compare<u32>(ctx.r8.u32, 65535, ctx.xer);
	// beq cr6,0x8260472c
	if (ctx.cr6.eq) goto loc_8260472C;
	// addi r7,r30,48
	ctx.r7.s64 = ctx.r30.s64 + 48;
	// stw r22,80(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 80, ctx.r22.u32);
	// addi r3,r1,80
	ctx.r3.s64 = ctx.r1.s64 + 80;
	// lwzx r6,r26,r7
	ctx.r6.u64 = REX_LOAD_U32(ctx.r26.u32 + ctx.r7.u32);
	// stwx r29,r6,r24
	REX_STORE_U32(ctx.r6.u32 + ctx.r24.u32, ctx.r29.u32);
	// bl 0x8276b818
	ctx.lr = 0x826046E4;
	sub_8276B818(ctx, base);
	// addi r11,r30,66
	ctx.r11.s64 = ctx.r30.s64 + 66;
	// lwz r10,30(r27)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r27.u32 + 30);
	// li r5,-1
	ctx.r5.s64 = -1;
	// li r4,0
	ctx.r4.s64 = 0;
	// sthx r3,r26,r11
	REX_STORE_U16(ctx.r26.u32 + ctx.r11.u32, ctx.r3.u16);
	// lhzx r11,r10,r28
	ctx.r11.u64 = REX_LOAD_U16(ctx.r10.u32 + ctx.r28.u32);
	// rotlwi r9,r11,2
	ctx.r9.u64 = __builtin_rotateleft32(ctx.r11.u32, 2);
	// add r8,r11,r9
	ctx.r8.u64 = ctx.r11.u64 + ctx.r9.u64;
	// rlwinm r11,r8,3,0,28
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r8.u32 | (ctx.r8.u64 << 32), 3) & 0xFFFFFFF8;
	// add r11,r11,r31
	ctx.r11.u64 = ctx.r11.u64 + ctx.r31.u64;
	// sth r25,12(r11)
	REX_STORE_U16(ctx.r11.u32 + 12, ctx.r25.u16);
	// stw r29,16(r11)
	REX_STORE_U32(ctx.r11.u32 + 16, ctx.r29.u32);
	// lhzx r11,r10,r28
	ctx.r11.u64 = REX_LOAD_U16(ctx.r10.u32 + ctx.r28.u32);
	// rotlwi r10,r11,2
	ctx.r10.u64 = __builtin_rotateleft32(ctx.r11.u32, 2);
	// add r7,r11,r10
	ctx.r7.u64 = ctx.r11.u64 + ctx.r10.u64;
	// rlwinm r11,r7,3,0,28
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r7.u32 | (ctx.r7.u64 << 32), 3) & 0xFFFFFFF8;
	// add r3,r11,r31
	ctx.r3.u64 = ctx.r11.u64 + ctx.r31.u64;
	// bl 0x8254da28
	ctx.lr = 0x8260472C;
	sub_8254DA28(ctx, base);
loc_8260472C:
	// lwz r6,34(r27)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r27.u32 + 34);
	// addi r23,r23,1
	ctx.r23.s64 = ctx.r23.s64 + 1;
	// addi r24,r24,4
	ctx.r24.s64 = ctx.r24.s64 + 4;
	// addi r28,r28,2
	ctx.r28.s64 = ctx.r28.s64 + 2;
	// cmplw cr6,r23,r6
	ctx.cr6.Compare<u32>(ctx.r23.u32, ctx.r6.u32, ctx.xer);
	// blt cr6,0x826046bc
	if (ctx.cr6.lt) goto loc_826046BC;
loc_82604744:
	// lwz r5,46(r27)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r27.u32 + 46);
	// mr r23,r29
	ctx.r23.u64 = ctx.r29.u64;
	// cmplwi cr6,r5,0
	ctx.cr6.Compare<u32>(ctx.r5.u32, 0, ctx.xer);
	// ble cr6,0x826047e4
	if (!ctx.cr6.gt) goto loc_826047E4;
	// mr r28,r29
	ctx.r28.u64 = ctx.r29.u64;
	// mr r24,r29
	ctx.r24.u64 = ctx.r29.u64;
loc_8260475C:
	// lwz r4,42(r27)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r27.u32 + 42);
	// lhzx r3,r4,r28
	ctx.r3.u64 = REX_LOAD_U16(ctx.r4.u32 + ctx.r28.u32);
	// cmplwi cr6,r3,65535
	ctx.cr6.Compare<u32>(ctx.r3.u32, 65535, ctx.xer);
	// beq cr6,0x826047cc
	if (ctx.cr6.eq) goto loc_826047CC;
	// addi r11,r30,60
	ctx.r11.s64 = ctx.r30.s64 + 60;
	// stw r22,80(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 80, ctx.r22.u32);
	// addi r3,r1,80
	ctx.r3.s64 = ctx.r1.s64 + 80;
	// lwzx r10,r26,r11
	ctx.r10.u64 = REX_LOAD_U32(ctx.r26.u32 + ctx.r11.u32);
	// stwx r29,r10,r24
	REX_STORE_U32(ctx.r10.u32 + ctx.r24.u32, ctx.r29.u32);
	// bl 0x8276b818
	ctx.lr = 0x82604784;
	sub_8276B818(ctx, base);
	// addi r9,r30,64
	ctx.r9.s64 = ctx.r30.s64 + 64;
	// lwz r10,42(r27)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r27.u32 + 42);
	// li r5,-1
	ctx.r5.s64 = -1;
	// li r4,0
	ctx.r4.s64 = 0;
	// sthx r3,r26,r9
	REX_STORE_U16(ctx.r26.u32 + ctx.r9.u32, ctx.r3.u16);
	// lhzx r11,r10,r28
	ctx.r11.u64 = REX_LOAD_U16(ctx.r10.u32 + ctx.r28.u32);
	// rotlwi r9,r11,2
	ctx.r9.u64 = __builtin_rotateleft32(ctx.r11.u32, 2);
	// add r7,r11,r9
	ctx.r7.u64 = ctx.r11.u64 + ctx.r9.u64;
	// rlwinm r11,r7,3,0,28
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r7.u32 | (ctx.r7.u64 << 32), 3) & 0xFFFFFFF8;
	// add r11,r11,r31
	ctx.r11.u64 = ctx.r11.u64 + ctx.r31.u64;
	// sth r25,12(r11)
	REX_STORE_U16(ctx.r11.u32 + 12, ctx.r25.u16);
	// stw r29,16(r11)
	REX_STORE_U32(ctx.r11.u32 + 16, ctx.r29.u32);
	// lhzx r11,r10,r28
	ctx.r11.u64 = REX_LOAD_U16(ctx.r10.u32 + ctx.r28.u32);
	// rotlwi r10,r11,2
	ctx.r10.u64 = __builtin_rotateleft32(ctx.r11.u32, 2);
	// add r6,r11,r10
	ctx.r6.u64 = ctx.r11.u64 + ctx.r10.u64;
	// rlwinm r11,r6,3,0,28
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r6.u32 | (ctx.r6.u64 << 32), 3) & 0xFFFFFFF8;
	// add r3,r11,r31
	ctx.r3.u64 = ctx.r11.u64 + ctx.r31.u64;
	// bl 0x8254da28
	ctx.lr = 0x826047CC;
	sub_8254DA28(ctx, base);
loc_826047CC:
	// lwz r5,46(r27)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r27.u32 + 46);
	// addi r23,r23,1
	ctx.r23.s64 = ctx.r23.s64 + 1;
	// addi r24,r24,4
	ctx.r24.s64 = ctx.r24.s64 + 4;
	// addi r28,r28,2
	ctx.r28.s64 = ctx.r28.s64 + 2;
	// cmplw cr6,r23,r5
	ctx.cr6.Compare<u32>(ctx.r23.u32, ctx.r5.u32, ctx.xer);
	// blt cr6,0x8260475c
	if (ctx.cr6.lt) goto loc_8260475C;
loc_826047E4:
	// addi r26,r26,68
	ctx.r26.s64 = ctx.r26.s64 + 68;
	// cmplwi cr6,r26,6528
	ctx.cr6.Compare<u32>(ctx.r26.u32, 6528, ctx.xer);
	// blt cr6,0x826045b8
	if (ctx.cr6.lt) goto loc_826045B8;
	// lis r11,-31997
	ctx.r11.s64 = -2096955392;
	// lis r10,-32232
	ctx.r10.s64 = -2112356352;
	// addi r23,r11,27184
	ctx.r23.s64 = ctx.r11.s64 + 27184;
	// lis r11,-32233
	ctx.r11.s64 = -2112421888;
	// li r24,1
	ctx.r24.s64 = 1;
	// addi r28,r11,20528
	ctx.r28.s64 = ctx.r11.s64 + 20528;
	// lis r11,-31929
	ctx.r11.s64 = -2092498944;
	// lfs f31,-11580(r10)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -11580);
	ctx.f31.f64 = f64(temp.f32);
	// lbz r27,0(r23)
	ctx.r27.u64 = REX_LOAD_U8(ctx.r23.u32 + 0);
	// li r25,-1
	ctx.r25.s64 = -1;
	// addi r31,r11,-18208
	ctx.r31.s64 = ctx.r11.s64 + -18208;
	// lis r11,-32225
	ctx.r11.s64 = -2111897600;
	// cmplwi cr6,r27,1
	ctx.cr6.Compare<u32>(ctx.r27.u32, 1, ctx.xer);
	// lfs f30,-32596(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -32596);
	ctx.f30.f64 = f64(temp.f32);
	// beq cr6,0x82604a00
	if (ctx.cr6.eq) goto loc_82604A00;
	// lis r11,-31997
	ctx.r11.s64 = -2096955392;
	// lis r10,-32003
	ctx.r10.s64 = -2097348608;
	// lbz r9,23744(r11)
	ctx.r9.u64 = spoof.mode;  // story-stage
	// lis r11,-31989
	ctx.r11.s64 = -2096431104;
	// lbz r10,-13245(r10)
	ctx.r10.u64 = spoof.bout;  // story-stage
	// addi r11,r11,-12340
	ctx.r11.s64 = ctx.r11.s64 + -12340;
	// cmplwi cr6,r9,3
	ctx.cr6.Compare<u32>(ctx.r9.u32, 3, ctx.xer);
	// lbz r11,1(r11)
	ctx.r11.u64 = spoof.ch;  // story-stage
	// bne cr6,0x826049c0
	if (!ctx.cr6.eq) goto loc_826049C0;
	// clrlwi r3,r10,24
	ctx.r3.u64 = ctx.r10.u32 & 0xFF;
	// cmplwi cr6,r3,6
	ctx.cr6.Compare<u32>(ctx.r3.u32, 6, ctx.xer);
	// bne cr6,0x82604910
	if (!ctx.cr6.eq) goto loc_82604910;
	// clrlwi r8,r11,24
	ctx.r8.u64 = ctx.r11.u32 & 0xFF;
	// cmplwi cr6,r8,7
	ctx.cr6.Compare<u32>(ctx.r8.u32, 7, ctx.xer);
	// bne cr6,0x82604910
	if (!ctx.cr6.eq) goto loc_82604910;
	// mr r10,r25
	ctx.r10.u64 = ctx.r25.u64;
	// stfs f31,4(r31)
	temp.f32 = f32(ctx.f31.f64);
	REX_STORE_U32(ctx.r31.u32 + 4, temp.u32);
	// addi r9,r28,-1664
	ctx.r9.s64 = ctx.r28.s64 + -1664;
	// stfs f30,5396(r30)
	temp.f32 = f32(ctx.f30.f64);
	REX_STORE_U32(ctx.r30.u32 + 5396, temp.u32);
	// stfs f30,5464(r30)
	temp.f32 = f32(ctx.f30.f64);
	REX_STORE_U32(ctx.r30.u32 + 5464, temp.u32);
	// lis r11,-31929
	ctx.r11.s64 = -2092498944;
	// stfs f30,5532(r30)
	temp.f32 = f32(ctx.f30.f64);
	REX_STORE_U32(ctx.r30.u32 + 5532, temp.u32);
	// li r26,3
	ctx.r26.s64 = 3;
	// addi r27,r11,10720
	ctx.r27.s64 = ctx.r11.s64 + 10720;
	// stw r10,0(r31)
	REX_STORE_U32(ctx.r31.u32 + 0, ctx.r10.u32);
	// li r10,93
	ctx.r10.s64 = 93;
	// stw r9,8(r31)
	REX_STORE_U32(ctx.r31.u32 + 8, ctx.r9.u32);
	// stw r10,12(r31)
	REX_STORE_U32(ctx.r31.u32 + 12, ctx.r10.u32);
	// li r10,96
	ctx.r10.s64 = 96;
	// stw r30,16(r31)
	REX_STORE_U32(ctx.r31.u32 + 16, ctx.r30.u32);
	// stw r10,20(r31)
	REX_STORE_U32(ctx.r31.u32 + 20, ctx.r10.u32);
	// mr r10,r24
	ctx.r10.u64 = ctx.r24.u64;
	// stw r10,5372(r30)
	REX_STORE_U32(ctx.r30.u32 + 5372, ctx.r10.u32);
	// stw r10,5440(r30)
	REX_STORE_U32(ctx.r30.u32 + 5440, ctx.r10.u32);
	// stw r10,5508(r30)
	REX_STORE_U32(ctx.r30.u32 + 5508, ctx.r10.u32);
	// stw r10,5400(r30)
	REX_STORE_U32(ctx.r30.u32 + 5400, ctx.r10.u32);
	// stw r10,5468(r30)
	REX_STORE_U32(ctx.r30.u32 + 5468, ctx.r10.u32);
	// stw r10,5536(r30)
	REX_STORE_U32(ctx.r30.u32 + 5536, ctx.r10.u32);
	// mr r10,r29
	ctx.r10.u64 = ctx.r29.u64;
	// sth r10,5436(r30)
	REX_STORE_U16(ctx.r30.u32 + 5436, ctx.r10.u16);
	// sth r10,5504(r30)
	REX_STORE_U16(ctx.r30.u32 + 5504, ctx.r10.u16);
	// sth r10,5572(r30)
	REX_STORE_U16(ctx.r30.u32 + 5572, ctx.r10.u16);
	// sth r10,5438(r30)
	REX_STORE_U16(ctx.r30.u32 + 5438, ctx.r10.u16);
	// sth r10,5506(r30)
	REX_STORE_U16(ctx.r30.u32 + 5506, ctx.r10.u16);
	// sth r10,5574(r30)
	REX_STORE_U16(ctx.r30.u32 + 5574, ctx.r10.u16);
loc_826048E0:
	// mr r4,r27
	ctx.r4.u64 = ctx.r27.u64;
	// li r3,482
	ctx.r3.s64 = 482;
	// bl 0x8257e060
	ctx.lr = 0x826048EC;
	sub_8257E060(ctx, base);
	// mr r4,r27
	ctx.r4.u64 = ctx.r27.u64;
	// li r3,483
	ctx.r3.s64 = 483;
	// bl 0x8257e060
	ctx.lr = 0x826048F8;
	sub_8257E060(ctx, base);
	// addi r26,r26,-1
	ctx.r26.s64 = ctx.r26.s64 + -1;
	// addi r27,r27,48
	ctx.r27.s64 = ctx.r27.s64 + 48;
	// cmplwi cr6,r26,0
	ctx.cr6.Compare<u32>(ctx.r26.u32, 0, ctx.xer);
	// bne cr6,0x826048e0
	if (!ctx.cr6.eq) goto loc_826048E0;
	// lbz r27,0(r23)
	ctx.r27.u64 = REX_LOAD_U8(ctx.r23.u32 + 0);
	// b 0x82604a00
	goto loc_82604A00;
loc_82604910:
	// cmplwi cr6,r9,3
	ctx.cr6.Compare<u32>(ctx.r9.u32, 3, ctx.xer);
	// bne cr6,0x826049c0
	if (!ctx.cr6.eq) goto loc_826049C0;
	// clrlwi r7,r10,24
	ctx.r7.u64 = ctx.r10.u32 & 0xFF;
	// cmplwi cr6,r7,6
	ctx.cr6.Compare<u32>(ctx.r7.u32, 6, ctx.xer);
	// bne cr6,0x826049c0
	if (!ctx.cr6.eq) goto loc_826049C0;
	// clrlwi r6,r11,24
	ctx.r6.u64 = ctx.r11.u32 & 0xFF;
	// cmplwi cr6,r6,0
	ctx.cr6.Compare<u32>(ctx.r6.u32, 0, ctx.xer);
	// bne cr6,0x826049c0
	if (!ctx.cr6.eq) goto loc_826049C0;
	// mr r11,r25
	ctx.r11.u64 = ctx.r25.u64;
	// stfs f31,4(r31)
	temp.f32 = f32(ctx.f31.f64);
	REX_STORE_U32(ctx.r31.u32 + 4, temp.u32);
	// addi r10,r28,-48
	ctx.r10.s64 = ctx.r28.s64 + -48;
	// stw r11,0(r31)
	REX_STORE_U32(ctx.r31.u32 + 0, ctx.r11.u32);
	// mr r11,r24
	ctx.r11.u64 = ctx.r24.u64;
	// stw r10,8(r31)
	REX_STORE_U32(ctx.r31.u32 + 8, ctx.r10.u32);
	// li r10,96
	ctx.r10.s64 = 96;
	// stw r11,12(r31)
	REX_STORE_U32(ctx.r31.u32 + 12, ctx.r11.u32);
	// li r11,96
	ctx.r11.s64 = 96;
	// stw r30,16(r31)
	REX_STORE_U32(ctx.r31.u32 + 16, ctx.r30.u32);
	// stw r11,20(r31)
	REX_STORE_U32(ctx.r31.u32 + 20, ctx.r11.u32);
	// addi r11,r30,28
	ctx.r11.s64 = ctx.r30.s64 + 28;
loc_82604960:
	// addi r10,r10,-1
	ctx.r10.s64 = ctx.r10.s64 + -1;
	// stfs f30,-4(r11)
	ctx.fpscr.DisableFlushMode();
	temp.f32 = f32(ctx.f30.f64);
	REX_STORE_U32(ctx.r11.u32 + -4, temp.u32);
	// stw r24,-28(r11)
	REX_STORE_U32(ctx.r11.u32 + -28, ctx.r24.u32);
	// stw r24,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r24.u32);
	// cmplwi cr6,r10,0
	ctx.cr6.Compare<u32>(ctx.r10.u32, 0, ctx.xer);
	// sth r29,36(r11)
	REX_STORE_U16(ctx.r11.u32 + 36, ctx.r29.u16);
	// sth r29,38(r11)
	REX_STORE_U16(ctx.r11.u32 + 38, ctx.r29.u16);
	// addi r11,r11,68
	ctx.r11.s64 = ctx.r11.s64 + 68;
	// bne cr6,0x82604960
	if (!ctx.cr6.eq) goto loc_82604960;
	// lis r11,-31929
	ctx.r11.s64 = -2092498944;
	// li r26,18
	ctx.r26.s64 = 18;
	// addi r27,r11,11104
	ctx.r27.s64 = ctx.r11.s64 + 11104;
loc_82604990:
	// mr r4,r27
	ctx.r4.u64 = ctx.r27.u64;
	// li r3,482
	ctx.r3.s64 = 482;
	// bl 0x8257e060
	ctx.lr = 0x8260499C;
	sub_8257E060(ctx, base);
	// mr r4,r27
	ctx.r4.u64 = ctx.r27.u64;
	// li r3,483
	ctx.r3.s64 = 483;
	// bl 0x8257e060
	ctx.lr = 0x826049A8;
	sub_8257E060(ctx, base);
	// addi r26,r26,-1
	ctx.r26.s64 = ctx.r26.s64 + -1;
	// addi r27,r27,48
	ctx.r27.s64 = ctx.r27.s64 + 48;
	// cmplwi cr6,r26,0
	ctx.cr6.Compare<u32>(ctx.r26.u32, 0, ctx.xer);
	// bne cr6,0x82604990
	if (!ctx.cr6.eq) goto loc_82604990;
	// lbz r27,0(r23)
	ctx.r27.u64 = REX_LOAD_U8(ctx.r23.u32 + 0);
	// b 0x82604a00
	goto loc_82604A00;
loc_826049C0:
	// bl 0x825f9290
	ctx.lr = 0x826049C4;
	sub_825F9290(ctx, base);
	// mr r11,r25
	ctx.r11.u64 = ctx.r25.u64;
	// stfs f31,4(r31)
	ctx.fpscr.DisableFlushMode();
	temp.f32 = f32(ctx.f31.f64);
	REX_STORE_U32(ctx.r31.u32 + 4, temp.u32);
	// cmpwi cr6,r3,0
	ctx.cr6.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// stw r11,0(r31)
	REX_STORE_U32(ctx.r31.u32 + 0, ctx.r11.u32);
	// beq cr6,0x826049e4
	if (ctx.cr6.eq) goto loc_826049E4;
	// addi r10,r28,-3200
	ctx.r10.s64 = ctx.r28.s64 + -3200;
	// li r11,96
	ctx.r11.s64 = 96;
	// b 0x826049ec
	goto loc_826049EC;
loc_826049E4:
	// addi r10,r28,-176
	ctx.r10.s64 = ctx.r28.s64 + -176;
	// mr r11,r24
	ctx.r11.u64 = ctx.r24.u64;
loc_826049EC:
	// stw r10,8(r31)
	REX_STORE_U32(ctx.r31.u32 + 8, ctx.r10.u32);
	// stw r11,12(r31)
	REX_STORE_U32(ctx.r31.u32 + 12, ctx.r11.u32);
	// li r11,96
	ctx.r11.s64 = 96;
	// stw r30,16(r31)
	REX_STORE_U32(ctx.r31.u32 + 16, ctx.r30.u32);
	// stw r11,20(r31)
	REX_STORE_U32(ctx.r31.u32 + 20, ctx.r11.u32);
loc_82604A00:
	// lhz r9,6(r23)
	ctx.r9.u64 = REX_LOAD_U16(ctx.r23.u32 + 6);
	// cmpwi cr6,r9,50
	ctx.cr6.Compare<i32>(ctx.r9.s32, 50, ctx.xer);
	// bne cr6,0x82604a68
	if (!ctx.cr6.eq) goto loc_82604A68;
	// clrlwi r5,r27,24
	ctx.r5.u64 = ctx.r27.u32 & 0xFF;
	// cmplwi cr6,r5,1
	ctx.cr6.Compare<u32>(ctx.r5.u32, 1, ctx.xer);
	// bne cr6,0x82604a68
	if (!ctx.cr6.eq) goto loc_82604A68;
	// addi r11,r28,-48
	ctx.r11.s64 = ctx.r28.s64 + -48;
	// stfs f31,4(r31)
	ctx.fpscr.DisableFlushMode();
	temp.f32 = f32(ctx.f31.f64);
	REX_STORE_U32(ctx.r31.u32 + 4, temp.u32);
	// stw r25,0(r31)
	REX_STORE_U32(ctx.r31.u32 + 0, ctx.r25.u32);
	// li r10,96
	ctx.r10.s64 = 96;
	// stw r11,8(r31)
	REX_STORE_U32(ctx.r31.u32 + 8, ctx.r11.u32);
	// mr r11,r24
	ctx.r11.u64 = ctx.r24.u64;
	// stw r11,12(r31)
	REX_STORE_U32(ctx.r31.u32 + 12, ctx.r11.u32);
	// li r11,96
	ctx.r11.s64 = 96;
	// stw r30,16(r31)
	REX_STORE_U32(ctx.r31.u32 + 16, ctx.r30.u32);
	// stw r11,20(r31)
	REX_STORE_U32(ctx.r31.u32 + 20, ctx.r11.u32);
	// addi r11,r30,28
	ctx.r11.s64 = ctx.r30.s64 + 28;
loc_82604A44:
	// addi r10,r10,-1
	ctx.r10.s64 = ctx.r10.s64 + -1;
	// stfs f30,-4(r11)
	ctx.fpscr.DisableFlushMode();
	temp.f32 = f32(ctx.f30.f64);
	REX_STORE_U32(ctx.r11.u32 + -4, temp.u32);
	// stw r24,-28(r11)
	REX_STORE_U32(ctx.r11.u32 + -28, ctx.r24.u32);
	// stw r24,0(r11)
	REX_STORE_U32(ctx.r11.u32 + 0, ctx.r24.u32);
	// cmplwi cr6,r10,0
	ctx.cr6.Compare<u32>(ctx.r10.u32, 0, ctx.xer);
	// sth r29,36(r11)
	REX_STORE_U16(ctx.r11.u32 + 36, ctx.r29.u16);
	// sth r29,38(r11)
	REX_STORE_U16(ctx.r11.u32 + 38, ctx.r29.u16);
	// addi r11,r11,68
	ctx.r11.s64 = ctx.r11.s64 + 68;
	// bne cr6,0x82604a44
	if (!ctx.cr6.eq) goto loc_82604A44;
loc_82604A68:
	// cmpwi cr6,r9,60
	ctx.cr6.Compare<i32>(ctx.r9.s32, 60, ctx.xer);
	// bne cr6,0x82604aa4
	if (!ctx.cr6.eq) goto loc_82604AA4;
	// clrlwi r4,r27,24
	ctx.r4.u64 = ctx.r27.u32 & 0xFF;
	// cmplwi cr6,r4,1
	ctx.cr6.Compare<u32>(ctx.r4.u32, 1, ctx.xer);
	// bne cr6,0x82604aa4
	if (!ctx.cr6.eq) goto loc_82604AA4;
	// li r11,60
	ctx.r11.s64 = 60;
	// stfs f31,4(r31)
	ctx.fpscr.DisableFlushMode();
	temp.f32 = f32(ctx.f31.f64);
	REX_STORE_U32(ctx.r31.u32 + 4, temp.u32);
	// addi r10,r28,-32
	ctx.r10.s64 = ctx.r28.s64 + -32;
	// stw r11,0(r31)
	REX_STORE_U32(ctx.r31.u32 + 0, ctx.r11.u32);
	// mr r11,r24
	ctx.r11.u64 = ctx.r24.u64;
	// stw r10,8(r31)
	REX_STORE_U32(ctx.r31.u32 + 8, ctx.r10.u32);
	// stw r11,12(r31)
	REX_STORE_U32(ctx.r31.u32 + 12, ctx.r11.u32);
	// li r11,96
	ctx.r11.s64 = 96;
	// stw r30,16(r31)
	REX_STORE_U32(ctx.r31.u32 + 16, ctx.r30.u32);
	// stw r11,20(r31)
	REX_STORE_U32(ctx.r31.u32 + 20, ctx.r11.u32);
loc_82604AA4:
	// cmpwi cr6,r9,64
	ctx.cr6.Compare<i32>(ctx.r9.s32, 64, ctx.xer);
	// bne cr6,0x82604ae0
	if (!ctx.cr6.eq) goto loc_82604AE0;
	// clrlwi r3,r27,24
	ctx.r3.u64 = ctx.r27.u32 & 0xFF;
	// cmplwi cr6,r3,1
	ctx.cr6.Compare<u32>(ctx.r3.u32, 1, ctx.xer);
	// bne cr6,0x82604ae0
	if (!ctx.cr6.eq) goto loc_82604AE0;
	// li r11,64
	ctx.r11.s64 = 64;
	// stfs f31,4(r31)
	ctx.fpscr.DisableFlushMode();
	temp.f32 = f32(ctx.f31.f64);
	REX_STORE_U32(ctx.r31.u32 + 4, temp.u32);
	// addi r10,r28,-160
	ctx.r10.s64 = ctx.r28.s64 + -160;
	// stw r11,0(r31)
	REX_STORE_U32(ctx.r31.u32 + 0, ctx.r11.u32);
	// li r11,3
	ctx.r11.s64 = 3;
	// stw r10,8(r31)
	REX_STORE_U32(ctx.r31.u32 + 8, ctx.r10.u32);
	// stw r11,12(r31)
	REX_STORE_U32(ctx.r31.u32 + 12, ctx.r11.u32);
	// li r11,96
	ctx.r11.s64 = 96;
	// stw r30,16(r31)
	REX_STORE_U32(ctx.r31.u32 + 16, ctx.r30.u32);
	// stw r11,20(r31)
	REX_STORE_U32(ctx.r31.u32 + 20, ctx.r11.u32);
loc_82604AE0:
	// cmpwi cr6,r9,49
	ctx.cr6.Compare<i32>(ctx.r9.s32, 49, ctx.xer);
	// bne cr6,0x82604b1c
	if (!ctx.cr6.eq) goto loc_82604B1C;
	// clrlwi r11,r27,24
	ctx.r11.u64 = ctx.r27.u32 & 0xFF;
	// cmplwi cr6,r11,1
	ctx.cr6.Compare<u32>(ctx.r11.u32, 1, ctx.xer);
	// bne cr6,0x82604b1c
	if (!ctx.cr6.eq) goto loc_82604B1C;
	// li r11,49
	ctx.r11.s64 = 49;
	// stfs f31,4(r31)
	ctx.fpscr.DisableFlushMode();
	temp.f32 = f32(ctx.f31.f64);
	REX_STORE_U32(ctx.r31.u32 + 4, temp.u32);
	// addi r10,r28,-64
	ctx.r10.s64 = ctx.r28.s64 + -64;
	// stw r11,0(r31)
	REX_STORE_U32(ctx.r31.u32 + 0, ctx.r11.u32);
	// mr r11,r24
	ctx.r11.u64 = ctx.r24.u64;
	// stw r10,8(r31)
	REX_STORE_U32(ctx.r31.u32 + 8, ctx.r10.u32);
	// stw r11,12(r31)
	REX_STORE_U32(ctx.r31.u32 + 12, ctx.r11.u32);
	// li r11,96
	ctx.r11.s64 = 96;
	// stw r30,16(r31)
	REX_STORE_U32(ctx.r31.u32 + 16, ctx.r30.u32);
	// stw r11,20(r31)
	REX_STORE_U32(ctx.r31.u32 + 20, ctx.r11.u32);
loc_82604B1C:
	// cmpwi cr6,r9,46
	ctx.cr6.Compare<i32>(ctx.r9.s32, 46, ctx.xer);
	// bne cr6,0x82604b58
	if (!ctx.cr6.eq) goto loc_82604B58;
	// clrlwi r10,r27,24
	ctx.r10.u64 = ctx.r27.u32 & 0xFF;
	// cmplwi cr6,r10,1
	ctx.cr6.Compare<u32>(ctx.r10.u32, 1, ctx.xer);
	// bne cr6,0x82604b58
	if (!ctx.cr6.eq) goto loc_82604B58;
	// li r11,46
	ctx.r11.s64 = 46;
	// stfs f31,4(r31)
	ctx.fpscr.DisableFlushMode();
	temp.f32 = f32(ctx.f31.f64);
	REX_STORE_U32(ctx.r31.u32 + 4, temp.u32);
	// addi r10,r28,-80
	ctx.r10.s64 = ctx.r28.s64 + -80;
	// stw r11,0(r31)
	REX_STORE_U32(ctx.r31.u32 + 0, ctx.r11.u32);
	// mr r11,r24
	ctx.r11.u64 = ctx.r24.u64;
	// stw r10,8(r31)
	REX_STORE_U32(ctx.r31.u32 + 8, ctx.r10.u32);
	// stw r11,12(r31)
	REX_STORE_U32(ctx.r31.u32 + 12, ctx.r11.u32);
	// li r11,96
	ctx.r11.s64 = 96;
	// stw r30,16(r31)
	REX_STORE_U32(ctx.r31.u32 + 16, ctx.r30.u32);
	// stw r11,20(r31)
	REX_STORE_U32(ctx.r31.u32 + 20, ctx.r11.u32);
loc_82604B58:
	// cmpwi cr6,r9,35
	ctx.cr6.Compare<i32>(ctx.r9.s32, 35, ctx.xer);
	// bne cr6,0x82604b94
	if (!ctx.cr6.eq) goto loc_82604B94;
	// clrlwi r8,r27,24
	ctx.r8.u64 = ctx.r27.u32 & 0xFF;
	// cmplwi cr6,r8,1
	ctx.cr6.Compare<u32>(ctx.r8.u32, 1, ctx.xer);
	// bne cr6,0x82604b94
	if (!ctx.cr6.eq) goto loc_82604B94;
	// li r11,35
	ctx.r11.s64 = 35;
	// stfs f31,4(r31)
	ctx.fpscr.DisableFlushMode();
	temp.f32 = f32(ctx.f31.f64);
	REX_STORE_U32(ctx.r31.u32 + 4, temp.u32);
	// addi r10,r28,-96
	ctx.r10.s64 = ctx.r28.s64 + -96;
	// stw r11,0(r31)
	REX_STORE_U32(ctx.r31.u32 + 0, ctx.r11.u32);
	// mr r11,r24
	ctx.r11.u64 = ctx.r24.u64;
	// stw r10,8(r31)
	REX_STORE_U32(ctx.r31.u32 + 8, ctx.r10.u32);
	// stw r11,12(r31)
	REX_STORE_U32(ctx.r31.u32 + 12, ctx.r11.u32);
	// li r11,96
	ctx.r11.s64 = 96;
	// stw r30,16(r31)
	REX_STORE_U32(ctx.r31.u32 + 16, ctx.r30.u32);
	// stw r11,20(r31)
	REX_STORE_U32(ctx.r31.u32 + 20, ctx.r11.u32);
loc_82604B94:
	// cmpwi cr6,r9,29
	ctx.cr6.Compare<i32>(ctx.r9.s32, 29, ctx.xer);
	// bne cr6,0x82604bd0
	if (!ctx.cr6.eq) goto loc_82604BD0;
	// clrlwi r7,r27,24
	ctx.r7.u64 = ctx.r27.u32 & 0xFF;
	// cmplwi cr6,r7,1
	ctx.cr6.Compare<u32>(ctx.r7.u32, 1, ctx.xer);
	// bne cr6,0x82604bd0
	if (!ctx.cr6.eq) goto loc_82604BD0;
	// li r11,29
	ctx.r11.s64 = 29;
	// stfs f31,4(r31)
	ctx.fpscr.DisableFlushMode();
	temp.f32 = f32(ctx.f31.f64);
	REX_STORE_U32(ctx.r31.u32 + 4, temp.u32);
	// addi r10,r28,-112
	ctx.r10.s64 = ctx.r28.s64 + -112;
	// stw r11,0(r31)
	REX_STORE_U32(ctx.r31.u32 + 0, ctx.r11.u32);
	// mr r11,r24
	ctx.r11.u64 = ctx.r24.u64;
	// stw r10,8(r31)
	REX_STORE_U32(ctx.r31.u32 + 8, ctx.r10.u32);
	// stw r11,12(r31)
	REX_STORE_U32(ctx.r31.u32 + 12, ctx.r11.u32);
	// li r11,96
	ctx.r11.s64 = 96;
	// stw r30,16(r31)
	REX_STORE_U32(ctx.r31.u32 + 16, ctx.r30.u32);
	// stw r11,20(r31)
	REX_STORE_U32(ctx.r31.u32 + 20, ctx.r11.u32);
loc_82604BD0:
	// cmpwi cr6,r9,56
	ctx.cr6.Compare<i32>(ctx.r9.s32, 56, ctx.xer);
	// bne cr6,0x82604c0c
	if (!ctx.cr6.eq) goto loc_82604C0C;
	// clrlwi r6,r27,24
	ctx.r6.u64 = ctx.r27.u32 & 0xFF;
	// cmplwi cr6,r6,1
	ctx.cr6.Compare<u32>(ctx.r6.u32, 1, ctx.xer);
	// bne cr6,0x82604c0c
	if (!ctx.cr6.eq) goto loc_82604C0C;
	// li r11,56
	ctx.r11.s64 = 56;
	// stfs f31,4(r31)
	ctx.fpscr.DisableFlushMode();
	temp.f32 = f32(ctx.f31.f64);
	REX_STORE_U32(ctx.r31.u32 + 4, temp.u32);
	// addi r10,r28,-16
	ctx.r10.s64 = ctx.r28.s64 + -16;
	// stw r11,0(r31)
	REX_STORE_U32(ctx.r31.u32 + 0, ctx.r11.u32);
	// mr r11,r24
	ctx.r11.u64 = ctx.r24.u64;
	// stw r10,8(r31)
	REX_STORE_U32(ctx.r31.u32 + 8, ctx.r10.u32);
	// stw r11,12(r31)
	REX_STORE_U32(ctx.r31.u32 + 12, ctx.r11.u32);
	// li r11,96
	ctx.r11.s64 = 96;
	// stw r30,16(r31)
	REX_STORE_U32(ctx.r31.u32 + 16, ctx.r30.u32);
	// stw r11,20(r31)
	REX_STORE_U32(ctx.r31.u32 + 20, ctx.r11.u32);
loc_82604C0C:
	// cmpwi cr6,r9,34
	ctx.cr6.Compare<i32>(ctx.r9.s32, 34, ctx.xer);
	// bne cr6,0x82604c44
	if (!ctx.cr6.eq) goto loc_82604C44;
	// clrlwi r5,r27,24
	ctx.r5.u64 = ctx.r27.u32 & 0xFF;
	// cmplwi cr6,r5,1
	ctx.cr6.Compare<u32>(ctx.r5.u32, 1, ctx.xer);
	// bne cr6,0x82604c44
	if (!ctx.cr6.eq) goto loc_82604C44;
	// li r11,34
	ctx.r11.s64 = 34;
	// stfs f31,4(r31)
	ctx.fpscr.DisableFlushMode();
	temp.f32 = f32(ctx.f31.f64);
	REX_STORE_U32(ctx.r31.u32 + 4, temp.u32);
	// stw r11,0(r31)
	REX_STORE_U32(ctx.r31.u32 + 0, ctx.r11.u32);
	// mr r11,r24
	ctx.r11.u64 = ctx.r24.u64;
	// stw r28,8(r31)
	REX_STORE_U32(ctx.r31.u32 + 8, ctx.r28.u32);
	// stw r11,12(r31)
	REX_STORE_U32(ctx.r31.u32 + 12, ctx.r11.u32);
	// li r11,96
	ctx.r11.s64 = 96;
	// stw r30,16(r31)
	REX_STORE_U32(ctx.r31.u32 + 16, ctx.r30.u32);
	// stw r11,20(r31)
	REX_STORE_U32(ctx.r31.u32 + 20, ctx.r11.u32);
loc_82604C44:
	// addi r1,r1,192
	ctx.r1.s64 = ctx.r1.s64 + 192;
	// lfd f30,-104(r1)
	ctx.f30.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -104);
	// lfd f31,-96(r1)
	ctx.f31.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -96);
	// b 0x82a02e30
	__restgprlr_22(ctx, base);
	return;
}

void CopyOf_sub_826051C0(PPCContext& __restrict ctx, uint8_t* base, const doa4::stage_tiers::StorySpoofParams& spoof) {
	REX_FUNC_PROLOGUE();
	PPCVRegister vTemp{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02dec
	ctx.lr = 0x826051C8;
	__savegprlr_25(ctx, base);
	// addi r12,r1,-64
	ctx.r12.s64 = ctx.r1.s64 + -64;
	// bl 0x82a03f5c
	ctx.lr = 0x826051D0;
	__savevmx_123(ctx, base);
	// stwu r1,-416(r1)
	ea = -416 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// mr r29,r3
	ctx.r29.u64 = ctx.r3.u64;
	// lis r11,-32021
	ctx.r11.s64 = -2098528256;
	// li r5,4
	ctx.r5.s64 = 4;
	// addi r3,r11,-6560
	ctx.r3.s64 = ctx.r11.s64 + -6560;
	// mr r4,r29
	ctx.r4.u64 = ctx.r29.u64;
	// bl 0x8270d4e0
	ctx.lr = 0x826051EC;
	sub_8270D4E0(ctx, base);
	// lis r11,-32021
	ctx.r11.s64 = -2098528256;
	// li r5,4
	ctx.r5.s64 = 4;
	// addi r3,r11,-6336
	ctx.r3.s64 = ctx.r11.s64 + -6336;
	// mr r4,r29
	ctx.r4.u64 = ctx.r29.u64;
	// bl 0x8270d4e0
	ctx.lr = 0x82605200;
	sub_8270D4E0(ctx, base);
	// lis r11,-32066
	ctx.r11.s64 = -2101477376;
	// li r30,3
	ctx.r30.s64 = 3;
	// addi r31,r11,-31008
	ctx.r31.s64 = ctx.r11.s64 + -31008;
loc_8260520C:
	// lwz r3,0(r31)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// li r5,1
	ctx.r5.s64 = 1;
	// mr r4,r29
	ctx.r4.u64 = ctx.r29.u64;
	// lwz r11,0(r3)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32 + 0);
	// lwz r10,8(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 8);
	// mtctr r10
	ctx.ctr.u64 = ctx.r10.u64;
	// bctrl 
	ctx.lr = 0x82605228;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// lwz r3,0(r31)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// li r4,0
	ctx.r4.s64 = 0;
	// lwz r9,0(r3)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r3.u32 + 0);
	// lwz r8,36(r9)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r9.u32 + 36);
	// mtctr r8
	ctx.ctr.u64 = ctx.r8.u64;
	// bctrl 
	ctx.lr = 0x82605240;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// addi r30,r30,-1
	ctx.r30.s64 = ctx.r30.s64 + -1;
	// addi r31,r31,4
	ctx.r31.s64 = ctx.r31.s64 + 4;
	// cmplwi cr6,r30,0
	ctx.cr6.Compare<u32>(ctx.r30.u32, 0, ctx.xer);
	// bne cr6,0x8260520c
	if (!ctx.cr6.eq) goto loc_8260520C;
	// lis r11,-32066
	ctx.r11.s64 = -2101477376;
	// vspltisw128 v123,0
	simde_mm_store_si128((simde__m128i*)ctx.v123.u32, simde_mm_set1_epi32(int(0x0)));
	// li r28,7
	ctx.r28.s64 = 7;
	// addi r31,r11,-31812
	ctx.r31.s64 = ctx.r11.s64 + -31812;
	// lis r11,-31987
	ctx.r11.s64 = -2096300032;
	// vupkd3d128 v0,v123,4
	vTemp.s32[3] = ctx.v123.s16[1] == -32768 ? 0x7FC00000 : 0x40400000 + ctx.v123.s16[1];
	vTemp.s32[2] = ctx.v123.s16[0] == -32768 ? 0x7FC00000 : 0x40400000 + ctx.v123.s16[0];
	vTemp.f32[1] = 0.0f;
	vTemp.f32[0] = 1.0f;
	ctx.v0 = vTemp;
	// li r29,2
	ctx.r29.s64 = 2;
	// addi r25,r11,-28352
	ctx.r25.s64 = ctx.r11.s64 + -28352;
	// lis r11,-32067
	ctx.r11.s64 = -2101542912;
	// vpermwi128 v127,v0,234
	simde_mm_store_si128((simde__m128i*)ctx.v127.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), 0x15));
	// addi r26,r11,32264
	ctx.r26.s64 = ctx.r11.s64 + 32264;
	// vpermwi128 v126,v0,186
	simde_mm_store_si128((simde__m128i*)ctx.v126.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), 0x45));
	// vpermwi128 v125,v0,174
	simde_mm_store_si128((simde__m128i*)ctx.v125.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), 0x51));
	// vpermwi128 v124,v0,171
	simde_mm_store_si128((simde__m128i*)ctx.v124.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), 0x54));
loc_82605288:
	// addi r7,r1,80
	ctx.r7.s64 = ctx.r1.s64 + 80;
	// lwz r11,0(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// addi r9,r1,144
	ctx.r9.s64 = ctx.r1.s64 + 144;
	// addi r10,r1,80
	ctx.r10.s64 = ctx.r1.s64 + 80;
	// li r8,8
	ctx.r8.s64 = 8;
	// stvx128 v127,r0,r7
	ea = (ctx.r7.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v127.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r6,r1,96
	ctx.r6.s64 = ctx.r1.s64 + 96;
	// sth r29,12(r11)
	REX_STORE_U16(ctx.r11.u32 + 12, ctx.r29.u16);
	// stw r30,16(r11)
	REX_STORE_U32(ctx.r11.u32 + 16, ctx.r30.u32);
	// stvx128 v126,r0,r6
	ea = (ctx.r6.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v126.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r5,r1,112
	ctx.r5.s64 = ctx.r1.s64 + 112;
	// stvx128 v125,r0,r5
	ea = (ctx.r5.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v125.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r4,r1,128
	ctx.r4.s64 = ctx.r1.s64 + 128;
	// stvx128 v124,r0,r4
	ea = (ctx.r4.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v124.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// mtctr r8
	ctx.ctr.u64 = ctx.r8.u64;
loc_826052C4:
	// ld r3,0(r10)
	ctx.r3.u64 = REX_LOAD_U64(ctx.r10.u32 + 0);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// std r3,0(r9)
	REX_STORE_U64(ctx.r9.u32 + 0, ctx.r3.u64);
	// addi r9,r9,8
	ctx.r9.s64 = ctx.r9.s64 + 8;
	// bdnz 0x826052c4
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_826052C4;
	// lwz r3,0(r31)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// li r5,0
	ctx.r5.s64 = 0;
	// addi r4,r1,144
	ctx.r4.s64 = ctx.r1.s64 + 144;
	// lwz r11,0(r3)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32 + 0);
	// lwz r10,24(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 24);
	// mtctr r10
	ctx.ctr.u64 = ctx.r10.u64;
	// bctrl 
	ctx.lr = 0x826052F4;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// lwz r11,0(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// cmplwi cr6,r26,0
	ctx.cr6.Compare<u32>(ctx.r26.u32, 0, ctx.xer);
	// bne cr6,0x82605308
	if (!ctx.cr6.eq) goto loc_82605308;
	// stw r25,20(r11)
	REX_STORE_U32(ctx.r11.u32 + 20, ctx.r25.u32);
	// b 0x8260530c
	goto loc_8260530C;
loc_82605308:
	// stw r26,20(r11)
	REX_STORE_U32(ctx.r11.u32 + 20, ctx.r26.u32);
loc_8260530C:
	// addi r28,r28,-1
	ctx.r28.s64 = ctx.r28.s64 + -1;
	// addi r31,r31,4
	ctx.r31.s64 = ctx.r31.s64 + 4;
	// cmplwi cr6,r28,0
	ctx.cr6.Compare<u32>(ctx.r28.u32, 0, ctx.xer);
	// bne cr6,0x82605288
	if (!ctx.cr6.eq) goto loc_82605288;
	// lis r11,-32066
	ctx.r11.s64 = -2101477376;
	// vupkd3d128 v0,v123,4
	vTemp.s32[3] = ctx.v123.s16[1] == -32768 ? 0x7FC00000 : 0x40400000 + ctx.v123.s16[1];
	vTemp.s32[2] = ctx.v123.s16[0] == -32768 ? 0x7FC00000 : 0x40400000 + ctx.v123.s16[0];
	vTemp.f32[1] = 0.0f;
	vTemp.f32[0] = 1.0f;
	ctx.v0 = vTemp;
	// li r27,7
	ctx.r27.s64 = 7;
	// addi r28,r11,-31108
	ctx.r28.s64 = ctx.r11.s64 + -31108;
	// lis r11,-32022
	ctx.r11.s64 = -2098593792;
	// vpermwi128 v127,v0,234
	simde_mm_store_si128((simde__m128i*)ctx.v127.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), 0x15));
	// addi r31,r11,20808
	ctx.r31.s64 = ctx.r11.s64 + 20808;
	// vpermwi128 v126,v0,186
	simde_mm_store_si128((simde__m128i*)ctx.v126.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), 0x45));
	// li r11,32
	ctx.r11.s64 = 32;
	// vpermwi128 v125,v0,174
	simde_mm_store_si128((simde__m128i*)ctx.v125.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), 0x51));
	// vpermwi128 v124,v0,171
	simde_mm_store_si128((simde__m128i*)ctx.v124.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), 0x54));
	// sth r11,372(r31)
	REX_STORE_U16(ctx.r31.u32 + 372, ctx.r11.u16);
	// mr r11,r30
	ctx.r11.u64 = ctx.r30.u64;
	// stw r11,376(r31)
	REX_STORE_U32(ctx.r31.u32 + 376, ctx.r11.u32);
	// li r11,32
	ctx.r11.s64 = 32;
	// sth r11,412(r31)
	REX_STORE_U16(ctx.r31.u32 + 412, ctx.r11.u16);
	// mr r11,r30
	ctx.r11.u64 = ctx.r30.u64;
	// stw r11,416(r31)
	REX_STORE_U32(ctx.r31.u32 + 416, ctx.r11.u32);
loc_82605364:
	// addi r9,r1,80
	ctx.r9.s64 = ctx.r1.s64 + 80;
	// lwz r11,0(r28)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r28.u32 + 0);
	// addi r10,r1,80
	ctx.r10.s64 = ctx.r1.s64 + 80;
	// stvx128 v127,r0,r9
	ea = (ctx.r9.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v127.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r8,r1,96
	ctx.r8.s64 = ctx.r1.s64 + 96;
	// addi r9,r1,208
	ctx.r9.s64 = ctx.r1.s64 + 208;
	// sth r29,12(r11)
	REX_STORE_U16(ctx.r11.u32 + 12, ctx.r29.u16);
	// stw r30,16(r11)
	REX_STORE_U32(ctx.r11.u32 + 16, ctx.r30.u32);
	// stvx128 v126,r0,r8
	ea = (ctx.r8.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v126.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r7,r1,112
	ctx.r7.s64 = ctx.r1.s64 + 112;
	// li r8,8
	ctx.r8.s64 = 8;
	// stvx128 v125,r0,r7
	ea = (ctx.r7.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v125.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r6,r1,128
	ctx.r6.s64 = ctx.r1.s64 + 128;
	// stvx128 v124,r0,r6
	ea = (ctx.r6.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v124.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// mtctr r8
	ctx.ctr.u64 = ctx.r8.u64;
loc_826053A0:
	// ld r5,0(r10)
	ctx.r5.u64 = REX_LOAD_U64(ctx.r10.u32 + 0);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// std r5,0(r9)
	REX_STORE_U64(ctx.r9.u32 + 0, ctx.r5.u64);
	// addi r9,r9,8
	ctx.r9.s64 = ctx.r9.s64 + 8;
	// bdnz 0x826053a0
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_826053A0;
	// lwz r3,0(r28)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r28.u32 + 0);
	// li r5,0
	ctx.r5.s64 = 0;
	// addi r4,r1,208
	ctx.r4.s64 = ctx.r1.s64 + 208;
	// lwz r11,0(r3)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32 + 0);
	// lwz r10,24(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 24);
	// mtctr r10
	ctx.ctr.u64 = ctx.r10.u64;
	// bctrl 
	ctx.lr = 0x826053D0;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// lwz r11,0(r28)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r28.u32 + 0);
	// cmplwi cr6,r26,0
	ctx.cr6.Compare<u32>(ctx.r26.u32, 0, ctx.xer);
	// bne cr6,0x826053e4
	if (!ctx.cr6.eq) goto loc_826053E4;
	// stw r25,20(r11)
	REX_STORE_U32(ctx.r11.u32 + 20, ctx.r25.u32);
	// b 0x826053e8
	goto loc_826053E8;
loc_826053E4:
	// stw r26,20(r11)
	REX_STORE_U32(ctx.r11.u32 + 20, ctx.r26.u32);
loc_826053E8:
	// addi r27,r27,-1
	ctx.r27.s64 = ctx.r27.s64 + -1;
	// addi r28,r28,4
	ctx.r28.s64 = ctx.r28.s64 + 4;
	// cmplwi cr6,r27,0
	ctx.cr6.Compare<u32>(ctx.r27.u32, 0, ctx.xer);
	// bne cr6,0x82605364
	if (!ctx.cr6.eq) goto loc_82605364;
	// li r11,32
	ctx.r11.s64 = 32;
	// li r28,1
	ctx.r28.s64 = 1;
	// sth r11,52(r31)
	REX_STORE_U16(ctx.r31.u32 + 52, ctx.r11.u16);
	// mr r11,r30
	ctx.r11.u64 = ctx.r30.u64;
	// stw r11,56(r31)
	REX_STORE_U32(ctx.r31.u32 + 56, ctx.r11.u32);
	// mr r11,r28
	ctx.r11.u64 = ctx.r28.u64;
	// sth r11,692(r31)
	REX_STORE_U16(ctx.r31.u32 + 692, ctx.r11.u16);
	// mr r11,r30
	ctx.r11.u64 = ctx.r30.u64;
	// stw r11,696(r31)
	REX_STORE_U32(ctx.r31.u32 + 696, ctx.r11.u32);
	// mr r11,r28
	ctx.r11.u64 = ctx.r28.u64;
	// sth r11,732(r31)
	REX_STORE_U16(ctx.r31.u32 + 732, ctx.r11.u16);
	// mr r11,r30
	ctx.r11.u64 = ctx.r30.u64;
	// stw r11,736(r31)
	REX_STORE_U32(ctx.r31.u32 + 736, ctx.r11.u32);
	// mr r11,r28
	ctx.r11.u64 = ctx.r28.u64;
	// sth r11,772(r31)
	REX_STORE_U16(ctx.r31.u32 + 772, ctx.r11.u16);
	// mr r11,r30
	ctx.r11.u64 = ctx.r30.u64;
	// stw r11,776(r31)
	REX_STORE_U32(ctx.r31.u32 + 776, ctx.r11.u32);
	// mr r11,r28
	ctx.r11.u64 = ctx.r28.u64;
	// sth r11,812(r31)
	REX_STORE_U16(ctx.r31.u32 + 812, ctx.r11.u16);
	// mr r11,r30
	ctx.r11.u64 = ctx.r30.u64;
	// stw r11,816(r31)
	REX_STORE_U32(ctx.r31.u32 + 816, ctx.r11.u32);
	// bl 0x825f9518
	ctx.lr = 0x82605450;
	sub_825F9518(ctx, base);
	// cmpwi cr6,r3,0
	ctx.cr6.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// beq cr6,0x82605484
	if (ctx.cr6.eq) goto loc_82605484;
	// lis r11,-31997
	ctx.r11.s64 = -2096955392;
	// lbz r9,23744(r11)
	ctx.r9.u64 = spoof.mode;  // story-stage
	// cmplwi cr6,r9,3
	ctx.cr6.Compare<u32>(ctx.r9.u32, 3, ctx.xer);
	// bne cr6,0x82605694
	if (!ctx.cr6.eq) goto loc_82605694;
	// lis r11,-31989
	ctx.r11.s64 = -2096431104;
	// addi r11,r11,-12340
	ctx.r11.s64 = ctx.r11.s64 + -12340;
	// lbz r11,1(r11)
	ctx.r11.u64 = spoof.ch;  // story-stage
	// cmplwi cr6,r11,24
	ctx.cr6.Compare<u32>(ctx.r11.u32, 24, ctx.xer);
	// beq cr6,0x82605484
	if (ctx.cr6.eq) goto loc_82605484;
	// cmplwi cr6,r11,0
	ctx.cr6.Compare<u32>(ctx.r11.u32, 0, ctx.xer);
	// bne cr6,0x82605694
	if (!ctx.cr6.eq) goto loc_82605694;
loc_82605484:
	// lis r11,-32066
	ctx.r11.s64 = -2101477376;
	// addi r11,r11,-31148
	ctx.r11.s64 = ctx.r11.s64 + -31148;
	// lhz r10,0(r11)
	ctx.r10.u64 = REX_LOAD_U16(ctx.r11.u32 + 0);
	// lhz r9,2(r11)
	ctx.r9.u64 = REX_LOAD_U16(ctx.r11.u32 + 2);
	// rotlwi r4,r10,2
	ctx.r4.u64 = __builtin_rotateleft32(ctx.r10.u32, 2);
	// lhz r8,4(r11)
	ctx.r8.u64 = REX_LOAD_U16(ctx.r11.u32 + 4);
	// lhz r7,6(r11)
	ctx.r7.u64 = REX_LOAD_U16(ctx.r11.u32 + 6);
	// add r3,r10,r4
	ctx.r3.u64 = ctx.r10.u64 + ctx.r4.u64;
	// lhz r6,8(r11)
	ctx.r6.u64 = REX_LOAD_U16(ctx.r11.u32 + 8);
	// rotlwi r4,r9,2
	ctx.r4.u64 = __builtin_rotateleft32(ctx.r9.u32, 2);
	// lhz r5,10(r11)
	ctx.r5.u64 = REX_LOAD_U16(ctx.r11.u32 + 10);
	// lhz r11,12(r11)
	ctx.r11.u64 = REX_LOAD_U16(ctx.r11.u32 + 12);
	// rlwinm r10,r3,3,0,28
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r3.u32 | (ctx.r3.u64 << 32), 3) & 0xFFFFFFF8;
	// add r9,r9,r4
	ctx.r9.u64 = ctx.r9.u64 + ctx.r4.u64;
	// add r10,r10,r31
	ctx.r10.u64 = ctx.r10.u64 + ctx.r31.u64;
	// rlwinm r27,r9,3,0,28
	ctx.r27.u64 = __builtin_rotateleft64(ctx.r9.u32 | (ctx.r9.u64 << 32), 3) & 0xFFFFFFF8;
	// rotlwi r9,r8,2
	ctx.r9.u64 = __builtin_rotateleft32(ctx.r8.u32, 2);
	// add r8,r8,r9
	ctx.r8.u64 = ctx.r8.u64 + ctx.r9.u64;
	// rotlwi r9,r7,2
	ctx.r9.u64 = __builtin_rotateleft32(ctx.r7.u32, 2);
	// sth r29,12(r10)
	REX_STORE_U16(ctx.r10.u32 + 12, ctx.r29.u16);
	// rlwinm r3,r8,3,0,28
	ctx.r3.u64 = __builtin_rotateleft64(ctx.r8.u32 | (ctx.r8.u64 << 32), 3) & 0xFFFFFFF8;
	// stw r30,16(r10)
	REX_STORE_U32(ctx.r10.u32 + 16, ctx.r30.u32);
	// add r7,r7,r9
	ctx.r7.u64 = ctx.r7.u64 + ctx.r9.u64;
	// rotlwi r9,r6,2
	ctx.r9.u64 = __builtin_rotateleft32(ctx.r6.u32, 2);
	// rlwinm r4,r7,3,0,28
	ctx.r4.u64 = __builtin_rotateleft64(ctx.r7.u32 | (ctx.r7.u64 << 32), 3) & 0xFFFFFFF8;
	// add r6,r6,r9
	ctx.r6.u64 = ctx.r6.u64 + ctx.r9.u64;
	// rotlwi r9,r5,2
	ctx.r9.u64 = __builtin_rotateleft32(ctx.r5.u32, 2);
	// rlwinm r7,r6,3,0,28
	ctx.r7.u64 = __builtin_rotateleft64(ctx.r6.u32 | (ctx.r6.u64 << 32), 3) & 0xFFFFFFF8;
	// add r5,r5,r9
	ctx.r5.u64 = ctx.r5.u64 + ctx.r9.u64;
	// rotlwi r9,r11,2
	ctx.r9.u64 = __builtin_rotateleft32(ctx.r11.u32, 2);
	// rlwinm r8,r5,3,0,28
	ctx.r8.u64 = __builtin_rotateleft64(ctx.r5.u32 | (ctx.r5.u64 << 32), 3) & 0xFFFFFFF8;
	// add r11,r11,r9
	ctx.r11.u64 = ctx.r11.u64 + ctx.r9.u64;
	// rlwinm r9,r11,3,0,28
	ctx.r9.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 3) & 0xFFFFFFF8;
	// add r11,r27,r31
	ctx.r11.u64 = ctx.r27.u64 + ctx.r31.u64;
	// add r10,r9,r31
	ctx.r10.u64 = ctx.r9.u64 + ctx.r31.u64;
	// sth r29,12(r11)
	REX_STORE_U16(ctx.r11.u32 + 12, ctx.r29.u16);
	// stw r30,16(r11)
	REX_STORE_U32(ctx.r11.u32 + 16, ctx.r30.u32);
	// add r11,r3,r31
	ctx.r11.u64 = ctx.r3.u64 + ctx.r31.u64;
	// sth r29,12(r11)
	REX_STORE_U16(ctx.r11.u32 + 12, ctx.r29.u16);
	// stw r30,16(r11)
	REX_STORE_U32(ctx.r11.u32 + 16, ctx.r30.u32);
	// add r11,r4,r31
	ctx.r11.u64 = ctx.r4.u64 + ctx.r31.u64;
	// sth r29,12(r11)
	REX_STORE_U16(ctx.r11.u32 + 12, ctx.r29.u16);
	// stw r30,16(r11)
	REX_STORE_U32(ctx.r11.u32 + 16, ctx.r30.u32);
	// add r11,r7,r31
	ctx.r11.u64 = ctx.r7.u64 + ctx.r31.u64;
	// sth r29,12(r11)
	REX_STORE_U16(ctx.r11.u32 + 12, ctx.r29.u16);
	// stw r30,16(r11)
	REX_STORE_U32(ctx.r11.u32 + 16, ctx.r30.u32);
	// add r11,r8,r31
	ctx.r11.u64 = ctx.r8.u64 + ctx.r31.u64;
	// sth r29,12(r11)
	REX_STORE_U16(ctx.r11.u32 + 12, ctx.r29.u16);
	// stw r30,16(r11)
	REX_STORE_U32(ctx.r11.u32 + 16, ctx.r30.u32);
	// lis r11,-32066
	ctx.r11.s64 = -2101477376;
	// sth r29,12(r10)
	REX_STORE_U16(ctx.r10.u32 + 12, ctx.r29.u16);
	// addi r11,r11,-31132
	ctx.r11.s64 = ctx.r11.s64 + -31132;
	// stw r30,16(r10)
	REX_STORE_U32(ctx.r10.u32 + 16, ctx.r30.u32);
	// lhz r9,0(r11)
	ctx.r9.u64 = REX_LOAD_U16(ctx.r11.u32 + 0);
	// lhz r8,2(r11)
	ctx.r8.u64 = REX_LOAD_U16(ctx.r11.u32 + 2);
	// rotlwi r3,r9,2
	ctx.r3.u64 = __builtin_rotateleft32(ctx.r9.u32, 2);
	// lhz r7,4(r11)
	ctx.r7.u64 = REX_LOAD_U16(ctx.r11.u32 + 4);
	// lhz r6,6(r11)
	ctx.r6.u64 = REX_LOAD_U16(ctx.r11.u32 + 6);
	// lis r11,-32066
	ctx.r11.s64 = -2101477376;
	// add r9,r9,r3
	ctx.r9.u64 = ctx.r9.u64 + ctx.r3.u64;
	// rotlwi r3,r8,2
	ctx.r3.u64 = __builtin_rotateleft32(ctx.r8.u32, 2);
	// addi r11,r11,-31124
	ctx.r11.s64 = ctx.r11.s64 + -31124;
	// add r8,r8,r3
	ctx.r8.u64 = ctx.r8.u64 + ctx.r3.u64;
	// rlwinm r9,r9,3,0,28
	ctx.r9.u64 = __builtin_rotateleft64(ctx.r9.u32 | (ctx.r9.u64 << 32), 3) & 0xFFFFFFF8;
	// rlwinm r27,r8,3,0,28
	ctx.r27.u64 = __builtin_rotateleft64(ctx.r8.u32 | (ctx.r8.u64 << 32), 3) & 0xFFFFFFF8;
	// rotlwi r8,r7,2
	ctx.r8.u64 = __builtin_rotateleft32(ctx.r7.u32, 2);
	// lhz r10,0(r11)
	ctx.r10.u64 = REX_LOAD_U16(ctx.r11.u32 + 0);
	// add r9,r9,r31
	ctx.r9.u64 = ctx.r9.u64 + ctx.r31.u64;
	// add r3,r7,r8
	ctx.r3.u64 = ctx.r7.u64 + ctx.r8.u64;
	// lhz r5,2(r11)
	ctx.r5.u64 = REX_LOAD_U16(ctx.r11.u32 + 2);
	// rotlwi r8,r10,2
	ctx.r8.u64 = __builtin_rotateleft32(ctx.r10.u32, 2);
	// lhz r4,4(r11)
	ctx.r4.u64 = REX_LOAD_U16(ctx.r11.u32 + 4);
	// rotlwi r7,r6,2
	ctx.r7.u64 = __builtin_rotateleft32(ctx.r6.u32, 2);
	// add r10,r10,r8
	ctx.r10.u64 = ctx.r10.u64 + ctx.r8.u64;
	// add r7,r6,r7
	ctx.r7.u64 = ctx.r6.u64 + ctx.r7.u64;
	// rlwinm r10,r10,3,0,28
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 3) & 0xFFFFFFF8;
	// rotlwi r8,r5,2
	ctx.r8.u64 = __builtin_rotateleft32(ctx.r5.u32, 2);
	// rlwinm r3,r3,3,0,28
	ctx.r3.u64 = __builtin_rotateleft64(ctx.r3.u32 | (ctx.r3.u64 << 32), 3) & 0xFFFFFFF8;
	// rlwinm r6,r7,3,0,28
	ctx.r6.u64 = __builtin_rotateleft64(ctx.r7.u32 | (ctx.r7.u64 << 32), 3) & 0xFFFFFFF8;
	// add r10,r10,r31
	ctx.r10.u64 = ctx.r10.u64 + ctx.r31.u64;
	// add r8,r5,r8
	ctx.r8.u64 = ctx.r5.u64 + ctx.r8.u64;
	// sth r28,12(r9)
	REX_STORE_U16(ctx.r9.u32 + 12, ctx.r28.u16);
	// rlwinm r7,r8,3,0,28
	ctx.r7.u64 = __builtin_rotateleft64(ctx.r8.u32 | (ctx.r8.u64 << 32), 3) & 0xFFFFFFF8;
	// stw r30,16(r9)
	REX_STORE_U32(ctx.r9.u32 + 16, ctx.r30.u32);
	// add r9,r27,r31
	ctx.r9.u64 = ctx.r27.u64 + ctx.r31.u64;
	// rotlwi r8,r4,2
	ctx.r8.u64 = __builtin_rotateleft32(ctx.r4.u32, 2);
	// add r5,r4,r8
	ctx.r5.u64 = ctx.r4.u64 + ctx.r8.u64;
	// sth r28,12(r9)
	REX_STORE_U16(ctx.r9.u32 + 12, ctx.r28.u16);
	// rlwinm r8,r5,3,0,28
	ctx.r8.u64 = __builtin_rotateleft64(ctx.r5.u32 | (ctx.r5.u64 << 32), 3) & 0xFFFFFFF8;
	// stw r30,16(r9)
	REX_STORE_U32(ctx.r9.u32 + 16, ctx.r30.u32);
	// add r9,r3,r31
	ctx.r9.u64 = ctx.r3.u64 + ctx.r31.u64;
	// add r8,r8,r31
	ctx.r8.u64 = ctx.r8.u64 + ctx.r31.u64;
	// sth r28,12(r9)
	REX_STORE_U16(ctx.r9.u32 + 12, ctx.r28.u16);
	// stw r30,16(r9)
	REX_STORE_U32(ctx.r9.u32 + 16, ctx.r30.u32);
	// add r9,r6,r31
	ctx.r9.u64 = ctx.r6.u64 + ctx.r31.u64;
	// sth r28,12(r9)
	REX_STORE_U16(ctx.r9.u32 + 12, ctx.r28.u16);
	// stw r30,16(r9)
	REX_STORE_U32(ctx.r9.u32 + 16, ctx.r30.u32);
	// sth r29,12(r10)
	REX_STORE_U16(ctx.r10.u32 + 12, ctx.r29.u16);
	// stw r30,16(r10)
	REX_STORE_U32(ctx.r10.u32 + 16, ctx.r30.u32);
	// add r10,r7,r31
	ctx.r10.u64 = ctx.r7.u64 + ctx.r31.u64;
	// lhz r9,8(r11)
	ctx.r9.u64 = REX_LOAD_U16(ctx.r11.u32 + 8);
	// lhz r7,10(r11)
	ctx.r7.u64 = REX_LOAD_U16(ctx.r11.u32 + 10);
	// sth r29,12(r10)
	REX_STORE_U16(ctx.r10.u32 + 12, ctx.r29.u16);
	// stw r30,16(r10)
	REX_STORE_U32(ctx.r10.u32 + 16, ctx.r30.u32);
	// sth r29,12(r8)
	REX_STORE_U16(ctx.r8.u32 + 12, ctx.r29.u16);
	// stw r30,16(r8)
	REX_STORE_U32(ctx.r8.u32 + 16, ctx.r30.u32);
	// rotlwi r8,r9,2
	ctx.r8.u64 = __builtin_rotateleft32(ctx.r9.u32, 2);
	// lhz r10,6(r11)
	ctx.r10.u64 = REX_LOAD_U16(ctx.r11.u32 + 6);
	// add r3,r9,r8
	ctx.r3.u64 = ctx.r9.u64 + ctx.r8.u64;
	// lhz r11,12(r11)
	ctx.r11.u64 = REX_LOAD_U16(ctx.r11.u32 + 12);
	// rotlwi r9,r7,2
	ctx.r9.u64 = __builtin_rotateleft32(ctx.r7.u32, 2);
	// rotlwi r6,r10,2
	ctx.r6.u64 = __builtin_rotateleft32(ctx.r10.u32, 2);
	// add r9,r7,r9
	ctx.r9.u64 = ctx.r7.u64 + ctx.r9.u64;
	// add r4,r10,r6
	ctx.r4.u64 = ctx.r10.u64 + ctx.r6.u64;
	// rlwinm r8,r9,3,0,28
	ctx.r8.u64 = __builtin_rotateleft64(ctx.r9.u32 | (ctx.r9.u64 << 32), 3) & 0xFFFFFFF8;
	// rotlwi r9,r11,2
	ctx.r9.u64 = __builtin_rotateleft32(ctx.r11.u32, 2);
	// rlwinm r10,r4,3,0,28
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r4.u32 | (ctx.r4.u64 << 32), 3) & 0xFFFFFFF8;
	// rlwinm r6,r3,3,0,28
	ctx.r6.u64 = __builtin_rotateleft64(ctx.r3.u32 | (ctx.r3.u64 << 32), 3) & 0xFFFFFFF8;
	// add r7,r11,r9
	ctx.r7.u64 = ctx.r11.u64 + ctx.r9.u64;
	// add r10,r10,r31
	ctx.r10.u64 = ctx.r10.u64 + ctx.r31.u64;
	// add r11,r6,r31
	ctx.r11.u64 = ctx.r6.u64 + ctx.r31.u64;
	// rlwinm r9,r7,3,0,28
	ctx.r9.u64 = __builtin_rotateleft64(ctx.r7.u32 | (ctx.r7.u64 << 32), 3) & 0xFFFFFFF8;
	// sth r29,12(r10)
	REX_STORE_U16(ctx.r10.u32 + 12, ctx.r29.u16);
	// stw r30,16(r10)
	REX_STORE_U32(ctx.r10.u32 + 16, ctx.r30.u32);
	// sth r29,12(r11)
	REX_STORE_U16(ctx.r11.u32 + 12, ctx.r29.u16);
	// stw r30,16(r11)
	REX_STORE_U32(ctx.r11.u32 + 16, ctx.r30.u32);
	// add r11,r8,r31
	ctx.r11.u64 = ctx.r8.u64 + ctx.r31.u64;
	// sth r29,12(r11)
	REX_STORE_U16(ctx.r11.u32 + 12, ctx.r29.u16);
	// stw r30,16(r11)
	REX_STORE_U32(ctx.r11.u32 + 16, ctx.r30.u32);
	// add r11,r9,r31
	ctx.r11.u64 = ctx.r9.u64 + ctx.r31.u64;
	// sth r29,12(r11)
	REX_STORE_U16(ctx.r11.u32 + 12, ctx.r29.u16);
	// stw r30,16(r11)
	REX_STORE_U32(ctx.r11.u32 + 16, ctx.r30.u32);
loc_82605694:
	// addi r1,r1,416
	ctx.r1.s64 = ctx.r1.s64 + 416;
	// addi r12,r1,-64
	ctx.r12.s64 = ctx.r1.s64 + -64;
	// bl 0x82a041f4
	ctx.lr = 0x826056A0;
	__restvmx_123(ctx, base);
	// b 0x82a02e3c
	__restgprlr_25(ctx, base);
	return;
}

void CopyOf_sub_826056A8(PPCContext& __restrict ctx, uint8_t* base, const doa4::stage_tiers::StorySpoofParams& spoof) {
	REX_FUNC_PROLOGUE();
	PPCVRegister vTemp{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02dd4
	ctx.lr = 0x826056B0;
	__savegprlr_19(ctx, base);
	// addi r12,r1,-112
	ctx.r12.s64 = ctx.r1.s64 + -112;
	// bl 0x82a03f34
	ctx.lr = 0x826056B8;
	__savevmx_118(ctx, base);
	// stwu r1,-864(r1)
	ea = -864 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// mr r28,r4
	ctx.r28.u64 = ctx.r4.u64;
	// bl 0x825f9518
	ctx.lr = 0x826056C4;
	sub_825F9518(ctx, base);
	// cmpwi cr6,r3,0
	ctx.cr6.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// beq cr6,0x82605a14
	if (ctx.cr6.eq) goto loc_82605A14;
	// lis r11,-32066
	ctx.r11.s64 = -2101477376;
	// li r29,3
	ctx.r29.s64 = 3;
	// addi r25,r11,-31008
	ctx.r25.s64 = ctx.r11.s64 + -31008;
	// lis r11,-32066
	ctx.r11.s64 = -2101477376;
	// mr r31,r25
	ctx.r31.u64 = ctx.r25.u64;
	// addi r30,r11,-31080
	ctx.r30.s64 = ctx.r11.s64 + -31080;
	// lis r11,-31977
	ctx.r11.s64 = -2095644672;
	// lis r24,-31984
	ctx.r24.s64 = -2096103424;
	// addi r27,r11,1328
	ctx.r27.s64 = ctx.r11.s64 + 1328;
	// lis r11,-31930
	ctx.r11.s64 = -2092564480;
	// addi r26,r11,32400
	ctx.r26.s64 = ctx.r11.s64 + 32400;
loc_826056F8:
	// lbz r11,7995(r24)
	ctx.r11.u64 = REX_LOAD_U8(ctx.r24.u32 + 7995);
	// cmplwi cr6,r11,0
	ctx.cr6.Compare<u32>(ctx.r11.u32, 0, ctx.xer);
	// bne cr6,0x82605738
	if (!ctx.cr6.eq) goto loc_82605738;
	// lwz r3,0(r31)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// mr r4,r28
	ctx.r4.u64 = ctx.r28.u64;
	// lwz r10,0(r3)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r3.u32 + 0);
	// lwz r9,36(r10)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r10.u32 + 36);
	// mtctr r9
	ctx.ctr.u64 = ctx.r9.u64;
	// bctrl 
	ctx.lr = 0x8260571C;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// lwz r3,0(r31)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// li r5,5
	ctx.r5.s64 = 5;
	// mr r4,r30
	ctx.r4.u64 = ctx.r30.u64;
	// lwz r8,0(r3)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r3.u32 + 0);
	// lwz r7,108(r8)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r8.u32 + 108);
	// mtctr r7
	ctx.ctr.u64 = ctx.r7.u64;
	// bctrl 
	ctx.lr = 0x82605738;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
loc_82605738:
	// lwz r3,0(r31)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// lvx128 v1,r0,r27
	ea = (ctx.r27.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v1.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// li r5,0
	ctx.r5.s64 = 0;
	// mr r6,r26
	ctx.r6.u64 = ctx.r26.u64;
	// mr r4,r28
	ctx.r4.u64 = ctx.r28.u64;
	// lwz r11,0(r3)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32 + 0);
	// lwz r10,76(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 76);
	// mtctr r10
	ctx.ctr.u64 = ctx.r10.u64;
	// bctrl 
	ctx.lr = 0x8260575C;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// lwz r3,0(r31)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// mr r4,r28
	ctx.r4.u64 = ctx.r28.u64;
	// lwz r9,0(r3)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r3.u32 + 0);
	// lwz r8,40(r9)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r9.u32 + 40);
	// mtctr r8
	ctx.ctr.u64 = ctx.r8.u64;
	// bctrl 
	ctx.lr = 0x82605774;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// addi r29,r29,-1
	ctx.r29.s64 = ctx.r29.s64 + -1;
	// addi r30,r30,20
	ctx.r30.s64 = ctx.r30.s64 + 20;
	// addi r31,r31,4
	ctx.r31.s64 = ctx.r31.s64 + 4;
	// cmplwi cr6,r29,0
	ctx.cr6.Compare<u32>(ctx.r29.u32, 0, ctx.xer);
	// bne cr6,0x826056f8
	if (!ctx.cr6.eq) goto loc_826056F8;
	// li r19,0
	ctx.r19.s64 = 0;
	// lis r11,-32022
	ctx.r11.s64 = -2098593792;
	// mr r28,r19
	ctx.r28.u64 = ctx.r19.u64;
	// li r27,2
	ctx.r27.s64 = 2;
	// addi r29,r25,4
	ctx.r29.s64 = ctx.r25.s64 + 4;
	// addi r31,r11,20808
	ctx.r31.s64 = ctx.r11.s64 + 20808;
loc_826057A0:
	// lwz r4,0(r29)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r29.u32 + 0);
	// addi r3,r1,464
	ctx.r3.s64 = ctx.r1.s64 + 464;
	// lwz r7,0(r4)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r4.u32 + 0);
	// lwz r6,104(r7)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r7.u32 + 104);
	// mtctr r6
	ctx.ctr.u64 = ctx.r6.u64;
	// bctrl 
	ctx.lr = 0x826057B8;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// lwz r11,680(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 680);
	// mr r30,r3
	ctx.r30.u64 = ctx.r3.u64;
	// addi r3,r31,680
	ctx.r3.s64 = ctx.r31.s64 + 680;
	// lwz r5,4(r11)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r11.u32 + 4);
	// mtctr r5
	ctx.ctr.u64 = ctx.r5.u64;
	// bctrl 
	ctx.lr = 0x826057D0;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// lhz r11,710(r31)
	ctx.r11.u64 = REX_LOAD_U16(ctx.r31.u32 + 710);
	// addi r10,r1,208
	ctx.r10.s64 = ctx.r1.s64 + 208;
	// extsh r4,r11
	ctx.r4.s64 = ctx.r11.s16;
	// mr r11,r30
	ctx.r11.u64 = ctx.r30.u64;
	// li r9,8
	ctx.r9.s64 = 8;
	// mtctr r9
	ctx.ctr.u64 = ctx.r9.u64;
loc_826057E8:
	// ld r9,0(r11)
	ctx.r9.u64 = REX_LOAD_U64(ctx.r11.u32 + 0);
	// addi r11,r11,8
	ctx.r11.s64 = ctx.r11.s64 + 8;
	// std r9,0(r10)
	REX_STORE_U64(ctx.r10.u32 + 0, ctx.r9.u64);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// bdnz 0x826057e8
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_826057E8;
	// lwz r11,0(r3)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32 + 0);
	// addi r3,r11,80
	ctx.r3.s64 = ctx.r11.s64 + 80;
	// bl 0x8277f4c0
	ctx.lr = 0x82605808;
	sub_8277F4C0(ctx, base);
	// mr r4,r28
	ctx.r4.u64 = ctx.r28.u64;
	// bl 0x8277f988
	ctx.lr = 0x82605810;
	sub_8277F988(ctx, base);
	// addi r11,r1,208
	ctx.r11.s64 = ctx.r1.s64 + 208;
	// li r10,8
	ctx.r10.s64 = 8;
	// stb r19,128(r3)
	REX_STORE_U8(ctx.r3.u32 + 128, ctx.r19.u8);
	// mtctr r10
	ctx.ctr.u64 = ctx.r10.u64;
loc_82605820:
	// ld r8,0(r11)
	ctx.r8.u64 = REX_LOAD_U64(ctx.r11.u32 + 0);
	// addi r11,r11,8
	ctx.r11.s64 = ctx.r11.s64 + 8;
	// std r8,0(r3)
	REX_STORE_U64(ctx.r3.u32 + 0, ctx.r8.u64);
	// addi r3,r3,8
	ctx.r3.s64 = ctx.r3.s64 + 8;
	// bdnz 0x82605820
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_82605820;
	// lwz r4,0(r29)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r29.u32 + 0);
	// addi r3,r1,464
	ctx.r3.s64 = ctx.r1.s64 + 464;
	// lwz r7,0(r4)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r4.u32 + 0);
	// lwz r6,104(r7)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r7.u32 + 104);
	// mtctr r6
	ctx.ctr.u64 = ctx.r6.u64;
	// bctrl 
	ctx.lr = 0x8260584C;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// lwz r11,720(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 720);
	// mr r30,r3
	ctx.r30.u64 = ctx.r3.u64;
	// addi r3,r31,720
	ctx.r3.s64 = ctx.r31.s64 + 720;
	// lwz r5,4(r11)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r11.u32 + 4);
	// mtctr r5
	ctx.ctr.u64 = ctx.r5.u64;
	// bctrl 
	ctx.lr = 0x82605864;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// lhz r11,750(r31)
	ctx.r11.u64 = REX_LOAD_U16(ctx.r31.u32 + 750);
	// addi r10,r1,400
	ctx.r10.s64 = ctx.r1.s64 + 400;
	// extsh r4,r11
	ctx.r4.s64 = ctx.r11.s16;
	// mr r11,r30
	ctx.r11.u64 = ctx.r30.u64;
	// li r9,8
	ctx.r9.s64 = 8;
	// mtctr r9
	ctx.ctr.u64 = ctx.r9.u64;
loc_8260587C:
	// ld r9,0(r11)
	ctx.r9.u64 = REX_LOAD_U64(ctx.r11.u32 + 0);
	// addi r11,r11,8
	ctx.r11.s64 = ctx.r11.s64 + 8;
	// std r9,0(r10)
	REX_STORE_U64(ctx.r10.u32 + 0, ctx.r9.u64);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// bdnz 0x8260587c
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_8260587C;
	// lwz r11,0(r3)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32 + 0);
	// addi r3,r11,80
	ctx.r3.s64 = ctx.r11.s64 + 80;
	// bl 0x8277f4c0
	ctx.lr = 0x8260589C;
	sub_8277F4C0(ctx, base);
	// mr r4,r28
	ctx.r4.u64 = ctx.r28.u64;
	// bl 0x8277f988
	ctx.lr = 0x826058A4;
	sub_8277F988(ctx, base);
	// addi r11,r1,400
	ctx.r11.s64 = ctx.r1.s64 + 400;
	// li r10,8
	ctx.r10.s64 = 8;
	// stb r19,128(r3)
	REX_STORE_U8(ctx.r3.u32 + 128, ctx.r19.u8);
	// mtctr r10
	ctx.ctr.u64 = ctx.r10.u64;
loc_826058B4:
	// ld r8,0(r11)
	ctx.r8.u64 = REX_LOAD_U64(ctx.r11.u32 + 0);
	// addi r11,r11,8
	ctx.r11.s64 = ctx.r11.s64 + 8;
	// std r8,0(r3)
	REX_STORE_U64(ctx.r3.u32 + 0, ctx.r8.u64);
	// addi r3,r3,8
	ctx.r3.s64 = ctx.r3.s64 + 8;
	// bdnz 0x826058b4
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_826058B4;
	// lwz r4,0(r29)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r29.u32 + 0);
	// addi r3,r1,464
	ctx.r3.s64 = ctx.r1.s64 + 464;
	// lwz r7,0(r4)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r4.u32 + 0);
	// lwz r6,104(r7)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r7.u32 + 104);
	// mtctr r6
	ctx.ctr.u64 = ctx.r6.u64;
	// bctrl 
	ctx.lr = 0x826058E0;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// lwz r11,760(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 760);
	// mr r30,r3
	ctx.r30.u64 = ctx.r3.u64;
	// addi r3,r31,760
	ctx.r3.s64 = ctx.r31.s64 + 760;
	// lwz r5,4(r11)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r11.u32 + 4);
	// mtctr r5
	ctx.ctr.u64 = ctx.r5.u64;
	// bctrl 
	ctx.lr = 0x826058F8;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// lhz r11,790(r31)
	ctx.r11.u64 = REX_LOAD_U16(ctx.r31.u32 + 790);
	// addi r10,r1,80
	ctx.r10.s64 = ctx.r1.s64 + 80;
	// extsh r4,r11
	ctx.r4.s64 = ctx.r11.s16;
	// mr r11,r30
	ctx.r11.u64 = ctx.r30.u64;
	// li r9,8
	ctx.r9.s64 = 8;
	// mtctr r9
	ctx.ctr.u64 = ctx.r9.u64;
loc_82605910:
	// ld r9,0(r11)
	ctx.r9.u64 = REX_LOAD_U64(ctx.r11.u32 + 0);
	// addi r11,r11,8
	ctx.r11.s64 = ctx.r11.s64 + 8;
	// std r9,0(r10)
	REX_STORE_U64(ctx.r10.u32 + 0, ctx.r9.u64);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// bdnz 0x82605910
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_82605910;
	// lwz r11,0(r3)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32 + 0);
	// addi r3,r11,80
	ctx.r3.s64 = ctx.r11.s64 + 80;
	// bl 0x8277f4c0
	ctx.lr = 0x82605930;
	sub_8277F4C0(ctx, base);
	// mr r4,r28
	ctx.r4.u64 = ctx.r28.u64;
	// bl 0x8277f988
	ctx.lr = 0x82605938;
	sub_8277F988(ctx, base);
	// addi r11,r1,80
	ctx.r11.s64 = ctx.r1.s64 + 80;
	// li r10,8
	ctx.r10.s64 = 8;
	// stb r19,128(r3)
	REX_STORE_U8(ctx.r3.u32 + 128, ctx.r19.u8);
	// mtctr r10
	ctx.ctr.u64 = ctx.r10.u64;
loc_82605948:
	// ld r8,0(r11)
	ctx.r8.u64 = REX_LOAD_U64(ctx.r11.u32 + 0);
	// addi r11,r11,8
	ctx.r11.s64 = ctx.r11.s64 + 8;
	// std r8,0(r3)
	REX_STORE_U64(ctx.r3.u32 + 0, ctx.r8.u64);
	// addi r3,r3,8
	ctx.r3.s64 = ctx.r3.s64 + 8;
	// bdnz 0x82605948
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_82605948;
	// lwz r4,0(r29)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r29.u32 + 0);
	// addi r3,r1,464
	ctx.r3.s64 = ctx.r1.s64 + 464;
	// lwz r7,0(r4)
	ctx.r7.u64 = REX_LOAD_U32(ctx.r4.u32 + 0);
	// lwz r6,104(r7)
	ctx.r6.u64 = REX_LOAD_U32(ctx.r7.u32 + 104);
	// mtctr r6
	ctx.ctr.u64 = ctx.r6.u64;
	// bctrl 
	ctx.lr = 0x82605974;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// lwz r11,800(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 800);
	// mr r30,r3
	ctx.r30.u64 = ctx.r3.u64;
	// addi r3,r31,800
	ctx.r3.s64 = ctx.r31.s64 + 800;
	// lwz r5,4(r11)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r11.u32 + 4);
	// mtctr r5
	ctx.ctr.u64 = ctx.r5.u64;
	// bctrl 
	ctx.lr = 0x8260598C;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// lhz r11,830(r31)
	ctx.r11.u64 = REX_LOAD_U16(ctx.r31.u32 + 830);
	// addi r10,r1,144
	ctx.r10.s64 = ctx.r1.s64 + 144;
	// extsh r4,r11
	ctx.r4.s64 = ctx.r11.s16;
	// mr r11,r30
	ctx.r11.u64 = ctx.r30.u64;
	// li r9,8
	ctx.r9.s64 = 8;
	// mtctr r9
	ctx.ctr.u64 = ctx.r9.u64;
loc_826059A4:
	// ld r9,0(r11)
	ctx.r9.u64 = REX_LOAD_U64(ctx.r11.u32 + 0);
	// addi r11,r11,8
	ctx.r11.s64 = ctx.r11.s64 + 8;
	// std r9,0(r10)
	REX_STORE_U64(ctx.r10.u32 + 0, ctx.r9.u64);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// bdnz 0x826059a4
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_826059A4;
	// lwz r11,0(r3)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32 + 0);
	// addi r3,r11,80
	ctx.r3.s64 = ctx.r11.s64 + 80;
	// bl 0x8277f4c0
	ctx.lr = 0x826059C4;
	sub_8277F4C0(ctx, base);
	// mr r4,r28
	ctx.r4.u64 = ctx.r28.u64;
	// bl 0x8277f988
	ctx.lr = 0x826059CC;
	sub_8277F988(ctx, base);
	// addi r11,r1,144
	ctx.r11.s64 = ctx.r1.s64 + 144;
	// li r10,8
	ctx.r10.s64 = 8;
	// stb r19,128(r3)
	REX_STORE_U8(ctx.r3.u32 + 128, ctx.r19.u8);
	// mtctr r10
	ctx.ctr.u64 = ctx.r10.u64;
loc_826059DC:
	// ld r8,0(r11)
	ctx.r8.u64 = REX_LOAD_U64(ctx.r11.u32 + 0);
	// addi r11,r11,8
	ctx.r11.s64 = ctx.r11.s64 + 8;
	// std r8,0(r3)
	REX_STORE_U64(ctx.r3.u32 + 0, ctx.r8.u64);
	// addi r3,r3,8
	ctx.r3.s64 = ctx.r3.s64 + 8;
	// bdnz 0x826059dc
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_826059DC;
	// addi r27,r27,-1
	ctx.r27.s64 = ctx.r27.s64 + -1;
	// addi r29,r29,4
	ctx.r29.s64 = ctx.r29.s64 + 4;
	// addi r28,r28,1
	ctx.r28.s64 = ctx.r28.s64 + 1;
	// cmplwi cr6,r27,0
	ctx.cr6.Compare<u32>(ctx.r27.u32, 0, ctx.xer);
	// bne cr6,0x826057a0
	if (!ctx.cr6.eq) goto loc_826057A0;
	// addi r1,r1,864
	ctx.r1.s64 = ctx.r1.s64 + 864;
	// addi r12,r1,-112
	ctx.r12.s64 = ctx.r1.s64 + -112;
	// bl 0x82a041cc
	ctx.lr = 0x82605A10;
	__restvmx_118(ctx, base);
	// b 0x82a02e24
	__restgprlr_19(ctx, base);
	return;
loc_82605A14:
	// lis r11,-31997
	ctx.r11.s64 = -2096955392;
	// addi r11,r11,27184
	ctx.r11.s64 = ctx.r11.s64 + 27184;
	// lhz r10,6(r11)
	ctx.r10.u64 = REX_LOAD_U16(ctx.r11.u32 + 6);
	// lbz r11,0(r11)
	ctx.r11.u64 = REX_LOAD_U8(ctx.r11.u32 + 0);
	// cmpwi cr6,r10,49
	ctx.cr6.Compare<i32>(ctx.r10.s32, 49, ctx.xer);
	// bne cr6,0x82605a38
	if (!ctx.cr6.eq) goto loc_82605A38;
	// clrlwi r7,r11,24
	ctx.r7.u64 = ctx.r11.u32 & 0xFF;
	// cmplwi cr6,r7,1
	ctx.cr6.Compare<u32>(ctx.r7.u32, 1, ctx.xer);
	// beq cr6,0x82605ebc
	if (ctx.cr6.eq) goto loc_82605EBC;
loc_82605A38:
	// cmpwi cr6,r10,46
	ctx.cr6.Compare<i32>(ctx.r10.s32, 46, ctx.xer);
	// bne cr6,0x82605a4c
	if (!ctx.cr6.eq) goto loc_82605A4C;
	// clrlwi r6,r11,24
	ctx.r6.u64 = ctx.r11.u32 & 0xFF;
	// cmplwi cr6,r6,1
	ctx.cr6.Compare<u32>(ctx.r6.u32, 1, ctx.xer);
	// beq cr6,0x82605ebc
	if (ctx.cr6.eq) goto loc_82605EBC;
loc_82605A4C:
	// lis r11,-31997
	ctx.r11.s64 = -2096955392;
	// lbz r5,23744(r11)
	ctx.r5.u64 = spoof.mode;  // story-stage
	// cmplwi cr6,r5,3
	ctx.cr6.Compare<u32>(ctx.r5.u32, 3, ctx.xer);
	// bne cr6,0x82605a78
	if (!ctx.cr6.eq) goto loc_82605A78;
	// lis r11,-31989
	ctx.r11.s64 = -2096431104;
	// addi r11,r11,-12340
	ctx.r11.s64 = ctx.r11.s64 + -12340;
	// lbz r11,1(r11)
	ctx.r11.u64 = spoof.ch;  // story-stage
	// cmplwi cr6,r11,24
	ctx.cr6.Compare<u32>(ctx.r11.u32, 24, ctx.xer);
	// beq cr6,0x82605ebc
	if (ctx.cr6.eq) goto loc_82605EBC;
	// cmplwi cr6,r11,0
	ctx.cr6.Compare<u32>(ctx.r11.u32, 0, ctx.xer);
	// beq cr6,0x82605ebc
	if (ctx.cr6.eq) goto loc_82605EBC;
loc_82605A78:
	// lis r11,-32066
	ctx.r11.s64 = -2101477376;
	// vspltisw128 v118,0
	simde_mm_store_si128((simde__m128i*)ctx.v118.u32, simde_mm_set1_epi32(int(0x0)));
	// li r19,0
	ctx.r19.s64 = 0;
	// addi r21,r11,-31148
	ctx.r21.s64 = ctx.r11.s64 + -31148;
	// lis r11,-31929
	ctx.r11.s64 = -2092498944;
	// mr r27,r19
	ctx.r27.u64 = ctx.r19.u64;
	// addi r26,r11,8256
	ctx.r26.s64 = ctx.r11.s64 + 8256;
	// lis r11,-31929
	ctx.r11.s64 = -2092498944;
	// mr r24,r19
	ctx.r24.u64 = ctx.r19.u64;
	// addi r25,r11,8368
	ctx.r25.s64 = ctx.r11.s64 + 8368;
	// lis r11,-31929
	ctx.r11.s64 = -2092498944;
	// addi r23,r11,10976
	ctx.r23.s64 = ctx.r11.s64 + 10976;
	// lis r11,-31929
	ctx.r11.s64 = -2092498944;
	// addi r22,r11,10304
	ctx.r22.s64 = ctx.r11.s64 + 10304;
	// lis r11,-32066
	ctx.r11.s64 = -2101477376;
	// addi r20,r11,-31132
	ctx.r20.s64 = ctx.r11.s64 + -31132;
	// lis r11,-32022
	ctx.r11.s64 = -2098593792;
	// addi r28,r11,20808
	ctx.r28.s64 = ctx.r11.s64 + 20808;
loc_82605AC0:
	// addi r4,r1,448
	ctx.r4.s64 = ctx.r1.s64 + 448;
	// vupkd3d128 v127,v118,4
	vTemp.s32[3] = ctx.v118.s16[1] == -32768 ? 0x7FC00000 : 0x40400000 + ctx.v118.s16[1];
	vTemp.s32[2] = ctx.v118.s16[0] == -32768 ? 0x7FC00000 : 0x40400000 + ctx.v118.s16[0];
	vTemp.f32[1] = 0.0f;
	vTemp.f32[0] = 1.0f;
	ctx.v127 = vTemp;
	// lvx128 v0,r24,r23
	ea = (ctx.r24.u32 + ctx.r23.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r3,r1,528
	ctx.r3.s64 = ctx.r1.s64 + 528;
	// lvx128 v1,r24,r22
	ea = (ctx.r24.u32 + ctx.r22.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v1.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vpermwi128 v126,v127,234
	simde_mm_store_si128((simde__m128i*)ctx.v126.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v127.u32), 0x15));
	// stvx128 v118,r0,r4
	ea = (ctx.r4.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v118.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r11,r1,448
	ctx.r11.s64 = ctx.r1.s64 + 448;
	// vpermwi128 v125,v127,186
	simde_mm_store_si128((simde__m128i*)ctx.v125.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v127.u32), 0x45));
	// vpermwi128 v124,v127,174
	simde_mm_store_si128((simde__m128i*)ctx.v124.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v127.u32), 0x51));
	// stvx128 v127,r0,r11
	ea = (ctx.r11.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v127.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r10,r1,448
	ctx.r10.s64 = ctx.r1.s64 + 448;
	// vrlimi128 v127,v0,14,0
	simde_mm_store_ps(ctx.v127.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v127.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v0.f32), 228), 14));
	// stvx128 v127,r0,r10
	ea = (ctx.r10.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v127.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// bl 0x823dd7d0
	ctx.lr = 0x82605AFC;
	sub_823DD7D0(ctx, base);
	// mr r11,r3
	ctx.r11.u64 = ctx.r3.u64;
	// addi r10,r1,272
	ctx.r10.s64 = ctx.r1.s64 + 272;
	// li r9,8
	ctx.r9.s64 = 8;
	// mtctr r9
	ctx.ctr.u64 = ctx.r9.u64;
loc_82605B0C:
	// ld r9,0(r11)
	ctx.r9.u64 = REX_LOAD_U64(ctx.r11.u32 + 0);
	// addi r11,r11,8
	ctx.r11.s64 = ctx.r11.s64 + 8;
	// std r9,0(r10)
	REX_STORE_U64(ctx.r10.u32 + 0, ctx.r9.u64);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// bdnz 0x82605b0c
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_82605B0C;
	// vmrghw128 v12,v125,v127
	simde_mm_store_si128((simde__m128i*)ctx.v12.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v127.u32), simde_mm_load_si128((simde__m128i*)ctx.v125.u32)));
	// addi r8,r1,272
	ctx.r8.s64 = ctx.r1.s64 + 272;
	// vmrghw128 v13,v126,v124
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v124.u32), simde_mm_load_si128((simde__m128i*)ctx.v126.u32)));
	// addi r7,r1,288
	ctx.r7.s64 = ctx.r1.s64 + 288;
	// vmrglw128 v7,v125,v127
	simde_mm_store_si128((simde__m128i*)ctx.v7.u32, simde_mm_unpacklo_epi32(simde_mm_load_si128((simde__m128i*)ctx.v127.u32), simde_mm_load_si128((simde__m128i*)ctx.v125.u32)));
	// addi r6,r1,304
	ctx.r6.s64 = ctx.r1.s64 + 304;
	// vmrglw128 v11,v126,v124
	simde_mm_store_si128((simde__m128i*)ctx.v11.u32, simde_mm_unpacklo_epi32(simde_mm_load_si128((simde__m128i*)ctx.v124.u32), simde_mm_load_si128((simde__m128i*)ctx.v126.u32)));
	// addi r5,r1,320
	ctx.r5.s64 = ctx.r1.s64 + 320;
	// addi r4,r1,80
	ctx.r4.s64 = ctx.r1.s64 + 80;
	// vupkd3d128 v119,v118,4
	vTemp.s32[3] = ctx.v118.s16[1] == -32768 ? 0x7FC00000 : 0x40400000 + ctx.v118.s16[1];
	vTemp.s32[2] = ctx.v118.s16[0] == -32768 ? 0x7FC00000 : 0x40400000 + ctx.v118.s16[0];
	vTemp.f32[1] = 0.0f;
	vTemp.f32[0] = 1.0f;
	ctx.v119 = vTemp;
	// vmrghw v0,v13,v12
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v12.u32), simde_mm_load_si128((simde__m128i*)ctx.v13.u32)));
	// lvx128 v10,r0,r8
	ea = (ctx.r8.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v10.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vmrglw v13,v13,v12
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_unpacklo_epi32(simde_mm_load_si128((simde__m128i*)ctx.v12.u32), simde_mm_load_si128((simde__m128i*)ctx.v13.u32)));
	// lvx128 v9,r0,r7
	ea = (ctx.r7.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v9.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vmrghw v12,v11,v7
	simde_mm_store_si128((simde__m128i*)ctx.v12.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v7.u32), simde_mm_load_si128((simde__m128i*)ctx.v11.u32)));
	// lvx128 v8,r0,r6
	ea = (ctx.r6.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v8.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vmrglw v11,v11,v7
	simde_mm_store_si128((simde__m128i*)ctx.v11.u32, simde_mm_unpacklo_epi32(simde_mm_load_si128((simde__m128i*)ctx.v7.u32), simde_mm_load_si128((simde__m128i*)ctx.v11.u32)));
	// mr r31,r19
	ctx.r31.u64 = ctx.r19.u64;
	// vmsum4fp128 v7,v10,v0
	ctx.fpscr.SetFlushMode(ctx.vscr.nj);
	simde_mm_store_ps(ctx.v7.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v0.f32), ctx.vscr.nj));
	// vpermwi128 v123,v119,234
	simde_mm_store_si128((simde__m128i*)ctx.v123.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v119.u32), 0x15));
	// vmsum4fp128 v6,v10,v13
	simde_mm_store_ps(ctx.v6.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v13.f32), ctx.vscr.nj));
	// vpermwi128 v122,v119,186
	simde_mm_store_si128((simde__m128i*)ctx.v122.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v119.u32), 0x45));
	// vmsum4fp128 v3,v10,v12
	simde_mm_store_ps(ctx.v3.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v12.f32), ctx.vscr.nj));
	// vpermwi128 v121,v119,174
	simde_mm_store_si128((simde__m128i*)ctx.v121.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v119.u32), 0x51));
	// vmsum4fp128 v2,v10,v11
	simde_mm_store_ps(ctx.v2.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v11.f32), ctx.vscr.nj));
	// lvx128 v10,r0,r5
	ea = (ctx.r5.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v10.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vmsum4fp128 v5,v9,v0
	simde_mm_store_ps(ctx.v5.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v9.f32), simde_mm_load_ps(ctx.v0.f32), ctx.vscr.nj));
	// mr r29,r21
	ctx.r29.u64 = ctx.r21.u64;
	// vmsum4fp128 v1,v9,v12
	simde_mm_store_ps(ctx.v1.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v9.f32), simde_mm_load_ps(ctx.v12.f32), ctx.vscr.nj));
	// li r30,7
	ctx.r30.s64 = 7;
	// vmsum4fp128 v31,v8,v0
	simde_mm_store_ps(ctx.v31.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v8.f32), simde_mm_load_ps(ctx.v0.f32), ctx.vscr.nj));
	// vmsum4fp128 v30,v8,v12
	simde_mm_store_ps(ctx.v30.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v8.f32), simde_mm_load_ps(ctx.v12.f32), ctx.vscr.nj));
	// vmsum4fp128 v0,v10,v0
	simde_mm_store_ps(ctx.v0.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v0.f32), ctx.vscr.nj));
	// vmsum4fp128 v12,v10,v12
	simde_mm_store_ps(ctx.v12.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v12.f32), ctx.vscr.nj));
	// vmsum4fp128 v4,v9,v13
	simde_mm_store_ps(ctx.v4.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v9.f32), simde_mm_load_ps(ctx.v13.f32), ctx.vscr.nj));
	// vmsum4fp128 v9,v9,v11
	simde_mm_store_ps(ctx.v9.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v9.f32), simde_mm_load_ps(ctx.v11.f32), ctx.vscr.nj));
	// vmsum4fp128 v29,v8,v13
	simde_mm_store_ps(ctx.v29.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v8.f32), simde_mm_load_ps(ctx.v13.f32), ctx.vscr.nj));
	// vmsum4fp128 v8,v8,v11
	simde_mm_store_ps(ctx.v8.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v8.f32), simde_mm_load_ps(ctx.v11.f32), ctx.vscr.nj));
	// vmsum4fp128 v28,v10,v13
	simde_mm_store_ps(ctx.v28.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v13.f32), ctx.vscr.nj));
	// vmsum4fp128 v27,v10,v11
	simde_mm_store_ps(ctx.v27.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v11.f32), ctx.vscr.nj));
	// vmrghw v13,v7,v3
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v3.u32), simde_mm_load_si128((simde__m128i*)ctx.v7.u32)));
	// vmrghw v11,v6,v2
	simde_mm_store_si128((simde__m128i*)ctx.v11.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v2.u32), simde_mm_load_si128((simde__m128i*)ctx.v6.u32)));
	// vmrghw v10,v5,v1
	simde_mm_store_si128((simde__m128i*)ctx.v10.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v1.u32), simde_mm_load_si128((simde__m128i*)ctx.v5.u32)));
	// vmrghw v7,v31,v30
	simde_mm_store_si128((simde__m128i*)ctx.v7.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v30.u32), simde_mm_load_si128((simde__m128i*)ctx.v31.u32)));
	// vmrghw v6,v0,v12
	simde_mm_store_si128((simde__m128i*)ctx.v6.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v12.u32), simde_mm_load_si128((simde__m128i*)ctx.v0.u32)));
	// vmrghw v0,v13,v11
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v11.u32), simde_mm_load_si128((simde__m128i*)ctx.v13.u32)));
	// vmrghw v9,v4,v9
	simde_mm_store_si128((simde__m128i*)ctx.v9.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v9.u32), simde_mm_load_si128((simde__m128i*)ctx.v4.u32)));
	// vmrghw v8,v29,v8
	simde_mm_store_si128((simde__m128i*)ctx.v8.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v8.u32), simde_mm_load_si128((simde__m128i*)ctx.v29.u32)));
	// vmrghw v13,v10,v9
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v9.u32), simde_mm_load_si128((simde__m128i*)ctx.v10.u32)));
	// vmrghw v11,v28,v27
	simde_mm_store_si128((simde__m128i*)ctx.v11.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v27.u32), simde_mm_load_si128((simde__m128i*)ctx.v28.u32)));
	// stvx v0,r0,r4
	ea = (ctx.r4.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r3,r1,96
	ctx.r3.s64 = ctx.r1.s64 + 96;
	// vmrghw v12,v7,v8
	simde_mm_store_si128((simde__m128i*)ctx.v12.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v8.u32), simde_mm_load_si128((simde__m128i*)ctx.v7.u32)));
	// vmrghw v11,v6,v11
	simde_mm_store_si128((simde__m128i*)ctx.v11.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v11.u32), simde_mm_load_si128((simde__m128i*)ctx.v6.u32)));
	// stvx v13,r0,r3
	ea = (ctx.r3.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v13.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r11,r1,112
	ctx.r11.s64 = ctx.r1.s64 + 112;
	// vmrghw v10,v0,v12
	simde_mm_store_si128((simde__m128i*)ctx.v10.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v12.u32), simde_mm_load_si128((simde__m128i*)ctx.v0.u32)));
	// vmrghw v9,v13,v11
	simde_mm_store_si128((simde__m128i*)ctx.v9.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v11.u32), simde_mm_load_si128((simde__m128i*)ctx.v13.u32)));
	// vmrglw v0,v0,v12
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_unpacklo_epi32(simde_mm_load_si128((simde__m128i*)ctx.v12.u32), simde_mm_load_si128((simde__m128i*)ctx.v0.u32)));
	// vmrglw v13,v13,v11
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_unpacklo_epi32(simde_mm_load_si128((simde__m128i*)ctx.v11.u32), simde_mm_load_si128((simde__m128i*)ctx.v13.u32)));
	// stvx v12,r0,r11
	ea = (ctx.r11.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v12.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r10,r1,128
	ctx.r10.s64 = ctx.r1.s64 + 128;
	// vmrghw128 v127,v10,v9
	simde_mm_store_si128((simde__m128i*)ctx.v127.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v9.u32), simde_mm_load_si128((simde__m128i*)ctx.v10.u32)));
	// vmrglw128 v126,v10,v9
	simde_mm_store_si128((simde__m128i*)ctx.v126.u32, simde_mm_unpacklo_epi32(simde_mm_load_si128((simde__m128i*)ctx.v9.u32), simde_mm_load_si128((simde__m128i*)ctx.v10.u32)));
	// vmrghw128 v125,v0,v13
	simde_mm_store_si128((simde__m128i*)ctx.v125.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), simde_mm_load_si128((simde__m128i*)ctx.v0.u32)));
	// vmrglw128 v124,v0,v13
	simde_mm_store_si128((simde__m128i*)ctx.v124.u32, simde_mm_unpacklo_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), simde_mm_load_si128((simde__m128i*)ctx.v0.u32)));
	// stvx v11,r0,r10
	ea = (ctx.r10.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v11.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
loc_82605C2C:
	// addi r9,r1,256
	ctx.r9.s64 = ctx.r1.s64 + 256;
	// vor128 v120,v119,v119
	simde_mm_store_si128((simde__m128i*)ctx.v120.u8, simde_mm_load_si128((simde__m128i*)ctx.v119.u8));
	// lvx128 v0,r31,r26
	ea = (ctx.r31.u32 + ctx.r26.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r3,r1,528
	ctx.r3.s64 = ctx.r1.s64 + 528;
	// lvx128 v1,r31,r25
	ea = (ctx.r31.u32 + ctx.r25.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v1.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vrlimi128 v120,v0,14,0
	simde_mm_store_ps(ctx.v120.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v120.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v0.f32), 228), 14));
	// stvx128 v118,r0,r9
	ea = (ctx.r9.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v118.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r8,r1,256
	ctx.r8.s64 = ctx.r1.s64 + 256;
	// stvx128 v119,r0,r8
	ea = (ctx.r8.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v119.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r7,r1,256
	ctx.r7.s64 = ctx.r1.s64 + 256;
	// stvx128 v120,r0,r7
	ea = (ctx.r7.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v120.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// bl 0x823dd7d0
	ctx.lr = 0x82605C5C;
	sub_823DD7D0(ctx, base);
	// mr r11,r3
	ctx.r11.u64 = ctx.r3.u64;
	// addi r10,r1,336
	ctx.r10.s64 = ctx.r1.s64 + 336;
	// li r9,8
	ctx.r9.s64 = 8;
	// mtctr r9
	ctx.ctr.u64 = ctx.r9.u64;
loc_82605C6C:
	// ld r6,0(r11)
	ctx.r6.u64 = REX_LOAD_U64(ctx.r11.u32 + 0);
	// addi r11,r11,8
	ctx.r11.s64 = ctx.r11.s64 + 8;
	// std r6,0(r10)
	REX_STORE_U64(ctx.r10.u32 + 0, ctx.r6.u64);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// bdnz 0x82605c6c
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_82605C6C;
	// vmrghw128 v12,v122,v120
	simde_mm_store_si128((simde__m128i*)ctx.v12.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v120.u32), simde_mm_load_si128((simde__m128i*)ctx.v122.u32)));
	// addi r5,r1,336
	ctx.r5.s64 = ctx.r1.s64 + 336;
	// vmrghw128 v13,v123,v121
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v121.u32), simde_mm_load_si128((simde__m128i*)ctx.v123.u32)));
	// addi r4,r1,352
	ctx.r4.s64 = ctx.r1.s64 + 352;
	// vmrglw128 v7,v122,v120
	simde_mm_store_si128((simde__m128i*)ctx.v7.u32, simde_mm_unpacklo_epi32(simde_mm_load_si128((simde__m128i*)ctx.v120.u32), simde_mm_load_si128((simde__m128i*)ctx.v122.u32)));
	// addi r3,r1,368
	ctx.r3.s64 = ctx.r1.s64 + 368;
	// vmrglw128 v11,v123,v121
	simde_mm_store_si128((simde__m128i*)ctx.v11.u32, simde_mm_unpacklo_epi32(simde_mm_load_si128((simde__m128i*)ctx.v121.u32), simde_mm_load_si128((simde__m128i*)ctx.v123.u32)));
	// addi r11,r1,384
	ctx.r11.s64 = ctx.r1.s64 + 384;
	// addi r8,r1,144
	ctx.r8.s64 = ctx.r1.s64 + 144;
	// vmrghw v0,v13,v12
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v12.u32), simde_mm_load_si128((simde__m128i*)ctx.v13.u32)));
	// lvx128 v10,r0,r5
	ea = (ctx.r5.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v10.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vmrglw v13,v13,v12
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_unpacklo_epi32(simde_mm_load_si128((simde__m128i*)ctx.v12.u32), simde_mm_load_si128((simde__m128i*)ctx.v13.u32)));
	// lvx128 v9,r0,r4
	ea = (ctx.r4.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v9.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vmrghw v12,v11,v7
	simde_mm_store_si128((simde__m128i*)ctx.v12.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v7.u32), simde_mm_load_si128((simde__m128i*)ctx.v11.u32)));
	// lvx128 v8,r0,r3
	ea = (ctx.r3.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v8.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vmrglw v11,v11,v7
	simde_mm_store_si128((simde__m128i*)ctx.v11.u32, simde_mm_unpacklo_epi32(simde_mm_load_si128((simde__m128i*)ctx.v7.u32), simde_mm_load_si128((simde__m128i*)ctx.v11.u32)));
	// addi r10,r1,464
	ctx.r10.s64 = ctx.r1.s64 + 464;
	// vmsum4fp128 v7,v10,v0
	ctx.fpscr.SetFlushMode(ctx.vscr.nj);
	simde_mm_store_ps(ctx.v7.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v0.f32), ctx.vscr.nj));
	// li r9,8
	ctx.r9.s64 = 8;
	// vmsum4fp128 v6,v10,v13
	simde_mm_store_ps(ctx.v6.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v13.f32), ctx.vscr.nj));
	// vmsum4fp128 v3,v10,v12
	simde_mm_store_ps(ctx.v3.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v12.f32), ctx.vscr.nj));
	// vmsum4fp128 v2,v10,v11
	simde_mm_store_ps(ctx.v2.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v11.f32), ctx.vscr.nj));
	// lvx128 v10,r0,r11
	ea = (ctx.r11.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v10.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vmsum4fp128 v5,v9,v0
	simde_mm_store_ps(ctx.v5.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v9.f32), simde_mm_load_ps(ctx.v0.f32), ctx.vscr.nj));
	// addi r11,r1,144
	ctx.r11.s64 = ctx.r1.s64 + 144;
	// vmsum4fp128 v1,v9,v12
	simde_mm_store_ps(ctx.v1.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v9.f32), simde_mm_load_ps(ctx.v12.f32), ctx.vscr.nj));
	// vmsum4fp128 v4,v9,v13
	simde_mm_store_ps(ctx.v4.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v9.f32), simde_mm_load_ps(ctx.v13.f32), ctx.vscr.nj));
	// vmsum4fp128 v9,v9,v11
	simde_mm_store_ps(ctx.v9.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v9.f32), simde_mm_load_ps(ctx.v11.f32), ctx.vscr.nj));
	// vmsum4fp128 v31,v8,v0
	simde_mm_store_ps(ctx.v31.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v8.f32), simde_mm_load_ps(ctx.v0.f32), ctx.vscr.nj));
	// vmsum4fp128 v30,v8,v12
	simde_mm_store_ps(ctx.v30.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v8.f32), simde_mm_load_ps(ctx.v12.f32), ctx.vscr.nj));
	// vmsum4fp128 v29,v8,v13
	simde_mm_store_ps(ctx.v29.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v8.f32), simde_mm_load_ps(ctx.v13.f32), ctx.vscr.nj));
	// vmsum4fp128 v28,v10,v0
	simde_mm_store_ps(ctx.v28.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v0.f32), ctx.vscr.nj));
	// vmsum4fp128 v27,v10,v13
	simde_mm_store_ps(ctx.v27.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v13.f32), ctx.vscr.nj));
	// vmsum4fp128 v26,v10,v11
	simde_mm_store_ps(ctx.v26.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v11.f32), ctx.vscr.nj));
	// vmsum4fp128 v8,v8,v11
	simde_mm_store_ps(ctx.v8.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v8.f32), simde_mm_load_ps(ctx.v11.f32), ctx.vscr.nj));
	// vmsum4fp128 v12,v10,v12
	simde_mm_store_ps(ctx.v12.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v12.f32), ctx.vscr.nj));
	// vmrghw v0,v7,v3
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v3.u32), simde_mm_load_si128((simde__m128i*)ctx.v7.u32)));
	// vmrghw v13,v6,v2
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v2.u32), simde_mm_load_si128((simde__m128i*)ctx.v6.u32)));
	// vmrghw v11,v5,v1
	simde_mm_store_si128((simde__m128i*)ctx.v11.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v1.u32), simde_mm_load_si128((simde__m128i*)ctx.v5.u32)));
	// vmrghw v10,v4,v9
	simde_mm_store_si128((simde__m128i*)ctx.v10.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v9.u32), simde_mm_load_si128((simde__m128i*)ctx.v4.u32)));
	// vmrghw v0,v0,v13
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), simde_mm_load_si128((simde__m128i*)ctx.v0.u32)));
	// vmrghw v9,v31,v30
	simde_mm_store_si128((simde__m128i*)ctx.v9.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v30.u32), simde_mm_load_si128((simde__m128i*)ctx.v31.u32)));
	// vmrghw v13,v11,v10
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v10.u32), simde_mm_load_si128((simde__m128i*)ctx.v11.u32)));
	// vmsum4fp128 v7,v0,v125
	simde_mm_store_ps(ctx.v7.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v125.f32), ctx.vscr.nj));
	// vmsum4fp128 v10,v0,v127
	simde_mm_store_ps(ctx.v10.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v127.f32), ctx.vscr.nj));
	// vmrghw v11,v27,v26
	simde_mm_store_si128((simde__m128i*)ctx.v11.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v26.u32), simde_mm_load_si128((simde__m128i*)ctx.v27.u32)));
	// vmrghw v8,v29,v8
	simde_mm_store_si128((simde__m128i*)ctx.v8.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v8.u32), simde_mm_load_si128((simde__m128i*)ctx.v29.u32)));
	// vmsum4fp128 v6,v0,v126
	simde_mm_store_ps(ctx.v6.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v126.f32), ctx.vscr.nj));
	// vmsum4fp128 v5,v0,v124
	simde_mm_store_ps(ctx.v5.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v124.f32), ctx.vscr.nj));
	// vmrghw v12,v28,v12
	simde_mm_store_si128((simde__m128i*)ctx.v12.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v12.u32), simde_mm_load_si128((simde__m128i*)ctx.v28.u32)));
	// vmrghw v0,v9,v8
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v8.u32), simde_mm_load_si128((simde__m128i*)ctx.v9.u32)));
	// vmsum4fp128 v9,v13,v125
	simde_mm_store_ps(ctx.v9.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v13.f32), simde_mm_load_ps(ctx.v125.f32), ctx.vscr.nj));
	// vmrghw v12,v12,v11
	simde_mm_store_si128((simde__m128i*)ctx.v12.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v11.u32), simde_mm_load_si128((simde__m128i*)ctx.v12.u32)));
	// vmsum4fp128 v8,v13,v126
	simde_mm_store_ps(ctx.v8.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v13.f32), simde_mm_load_ps(ctx.v126.f32), ctx.vscr.nj));
	// vmsum4fp128 v11,v13,v127
	simde_mm_store_ps(ctx.v11.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v13.f32), simde_mm_load_ps(ctx.v127.f32), ctx.vscr.nj));
	// vmsum4fp128 v13,v13,v124
	simde_mm_store_ps(ctx.v13.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v13.f32), simde_mm_load_ps(ctx.v124.f32), ctx.vscr.nj));
	// vmsum4fp128 v4,v0,v127
	simde_mm_store_ps(ctx.v4.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v127.f32), ctx.vscr.nj));
	// vmsum4fp128 v3,v0,v125
	simde_mm_store_ps(ctx.v3.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v125.f32), ctx.vscr.nj));
	// vmsum4fp128 v2,v0,v126
	simde_mm_store_ps(ctx.v2.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v126.f32), ctx.vscr.nj));
	// vmsum4fp128 v0,v0,v124
	simde_mm_store_ps(ctx.v0.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v124.f32), ctx.vscr.nj));
	// vmsum4fp128 v1,v12,v127
	simde_mm_store_ps(ctx.v1.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v12.f32), simde_mm_load_ps(ctx.v127.f32), ctx.vscr.nj));
	// vmsum4fp128 v31,v12,v125
	simde_mm_store_ps(ctx.v31.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v12.f32), simde_mm_load_ps(ctx.v125.f32), ctx.vscr.nj));
	// vmsum4fp128 v30,v12,v126
	simde_mm_store_ps(ctx.v30.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v12.f32), simde_mm_load_ps(ctx.v126.f32), ctx.vscr.nj));
	// vmsum4fp128 v29,v12,v124
	simde_mm_store_ps(ctx.v29.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v12.f32), simde_mm_load_ps(ctx.v124.f32), ctx.vscr.nj));
	// vmrghw v10,v10,v7
	simde_mm_store_si128((simde__m128i*)ctx.v10.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v7.u32), simde_mm_load_si128((simde__m128i*)ctx.v10.u32)));
	// vmrghw v12,v6,v5
	simde_mm_store_si128((simde__m128i*)ctx.v12.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v5.u32), simde_mm_load_si128((simde__m128i*)ctx.v6.u32)));
	// vmrghw v12,v10,v12
	simde_mm_store_si128((simde__m128i*)ctx.v12.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v12.u32), simde_mm_load_si128((simde__m128i*)ctx.v10.u32)));
	// vmrghw v11,v11,v9
	simde_mm_store_si128((simde__m128i*)ctx.v11.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v9.u32), simde_mm_load_si128((simde__m128i*)ctx.v11.u32)));
	// vmrghw v13,v8,v13
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), simde_mm_load_si128((simde__m128i*)ctx.v8.u32)));
	// vmrghw v9,v4,v3
	simde_mm_store_si128((simde__m128i*)ctx.v9.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v3.u32), simde_mm_load_si128((simde__m128i*)ctx.v4.u32)));
	// vmrghw v11,v11,v13
	simde_mm_store_si128((simde__m128i*)ctx.v11.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), simde_mm_load_si128((simde__m128i*)ctx.v11.u32)));
	// stvx v12,r0,r8
	ea = (ctx.r8.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v12.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r7,r1,160
	ctx.r7.s64 = ctx.r1.s64 + 160;
	// vmrghw v0,v2,v0
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), simde_mm_load_si128((simde__m128i*)ctx.v2.u32)));
	// vmrghw v8,v1,v31
	simde_mm_store_si128((simde__m128i*)ctx.v8.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v31.u32), simde_mm_load_si128((simde__m128i*)ctx.v1.u32)));
	// vmrghw v7,v30,v29
	simde_mm_store_si128((simde__m128i*)ctx.v7.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v29.u32), simde_mm_load_si128((simde__m128i*)ctx.v30.u32)));
	// vmrghw v10,v9,v0
	simde_mm_store_si128((simde__m128i*)ctx.v10.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), simde_mm_load_si128((simde__m128i*)ctx.v9.u32)));
	// stvx v11,r0,r7
	ea = (ctx.r7.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v11.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r6,r1,176
	ctx.r6.s64 = ctx.r1.s64 + 176;
	// vmrghw v9,v8,v7
	simde_mm_store_si128((simde__m128i*)ctx.v9.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v7.u32), simde_mm_load_si128((simde__m128i*)ctx.v8.u32)));
	// stvx v10,r0,r6
	ea = (ctx.r6.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v10.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r5,r1,192
	ctx.r5.s64 = ctx.r1.s64 + 192;
	// stvx v9,r0,r5
	ea = (ctx.r5.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v9.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// mtctr r9
	ctx.ctr.u64 = ctx.r9.u64;
loc_82605DD0:
	// ld r4,0(r11)
	ctx.r4.u64 = REX_LOAD_U64(ctx.r11.u32 + 0);
	// addi r11,r11,8
	ctx.r11.s64 = ctx.r11.s64 + 8;
	// std r4,0(r10)
	REX_STORE_U64(ctx.r10.u32 + 0, ctx.r4.u64);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// bdnz 0x82605dd0
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_82605DD0;
	// lhz r11,0(r29)
	ctx.r11.u64 = REX_LOAD_U16(ctx.r29.u32 + 0);
	// mr r5,r27
	ctx.r5.u64 = ctx.r27.u64;
	// addi r4,r1,464
	ctx.r4.s64 = ctx.r1.s64 + 464;
	// rotlwi r10,r11,2
	ctx.r10.u64 = __builtin_rotateleft32(ctx.r11.u32, 2);
	// add r3,r11,r10
	ctx.r3.u64 = ctx.r11.u64 + ctx.r10.u64;
	// rlwinm r11,r3,3,0,28
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r3.u32 | (ctx.r3.u64 << 32), 3) & 0xFFFFFFF8;
	// add r3,r11,r28
	ctx.r3.u64 = ctx.r11.u64 + ctx.r28.u64;
	// bl 0x8254a738
	ctx.lr = 0x82605E04;
	sub_8254A738(ctx, base);
	// addi r30,r30,-1
	ctx.r30.s64 = ctx.r30.s64 + -1;
	// addi r31,r31,16
	ctx.r31.s64 = ctx.r31.s64 + 16;
	// addi r29,r29,2
	ctx.r29.s64 = ctx.r29.s64 + 2;
	// cmplwi cr6,r30,0
	ctx.cr6.Compare<u32>(ctx.r30.u32, 0, ctx.xer);
	// bne cr6,0x82605c2c
	if (!ctx.cr6.eq) goto loc_82605C2C;
	// li r29,4
	ctx.r29.s64 = 4;
	// mr r30,r20
	ctx.r30.u64 = ctx.r20.u64;
loc_82605E20:
	// lhz r11,0(r30)
	ctx.r11.u64 = REX_LOAD_U16(ctx.r30.u32 + 0);
	// rotlwi r10,r11,2
	ctx.r10.u64 = __builtin_rotateleft32(ctx.r11.u32, 2);
	// add r11,r11,r10
	ctx.r11.u64 = ctx.r11.u64 + ctx.r10.u64;
	// rlwinm r11,r11,3,0,28
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 3) & 0xFFFFFFF8;
	// add r31,r11,r28
	ctx.r31.u64 = ctx.r11.u64 + ctx.r28.u64;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// lwz r10,0(r31)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// lwz r9,4(r10)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r10.u32 + 4);
	// mtctr r9
	ctx.ctr.u64 = ctx.r9.u64;
	// bctrl 
	ctx.lr = 0x82605E48;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// lhz r8,30(r31)
	ctx.r8.u64 = REX_LOAD_U16(ctx.r31.u32 + 30);
	// lwz r11,0(r3)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32 + 0);
	// extsh r4,r8
	ctx.r4.s64 = ctx.r8.s16;
	// addi r3,r11,80
	ctx.r3.s64 = ctx.r11.s64 + 80;
	// bl 0x8277f4c0
	ctx.lr = 0x82605E5C;
	sub_8277F4C0(ctx, base);
	// mr r4,r27
	ctx.r4.u64 = ctx.r27.u64;
	// bl 0x8277f988
	ctx.lr = 0x82605E64;
	sub_8277F988(ctx, base);
	// addi r10,r1,80
	ctx.r10.s64 = ctx.r1.s64 + 80;
	// mr r9,r3
	ctx.r9.u64 = ctx.r3.u64;
	// stb r19,128(r3)
	REX_STORE_U8(ctx.r3.u32 + 128, ctx.r19.u8);
	// li r11,8
	ctx.r11.s64 = 8;
	// mtctr r11
	ctx.ctr.u64 = ctx.r11.u64;
loc_82605E78:
	// ld r7,0(r10)
	ctx.r7.u64 = REX_LOAD_U64(ctx.r10.u32 + 0);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// std r7,0(r9)
	REX_STORE_U64(ctx.r9.u32 + 0, ctx.r7.u64);
	// addi r9,r9,8
	ctx.r9.s64 = ctx.r9.s64 + 8;
	// bdnz 0x82605e78
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_82605E78;
	// addi r29,r29,-1
	ctx.r29.s64 = ctx.r29.s64 + -1;
	// addi r30,r30,2
	ctx.r30.s64 = ctx.r30.s64 + 2;
	// cmplwi cr6,r29,0
	ctx.cr6.Compare<u32>(ctx.r29.u32, 0, ctx.xer);
	// bne cr6,0x82605e20
	if (!ctx.cr6.eq) goto loc_82605E20;
	// addi r24,r24,16
	ctx.r24.s64 = ctx.r24.s64 + 16;
	// addi r27,r27,1
	ctx.r27.s64 = ctx.r27.s64 + 1;
	// cmplwi cr6,r24,48
	ctx.cr6.Compare<u32>(ctx.r24.u32, 48, ctx.xer);
	// blt cr6,0x82605ac0
	if (ctx.cr6.lt) goto loc_82605AC0;
	// addi r1,r1,864
	ctx.r1.s64 = ctx.r1.s64 + 864;
	// addi r12,r1,-112
	ctx.r12.s64 = ctx.r1.s64 + -112;
	// bl 0x82a041cc
	ctx.lr = 0x82605EB8;
	__restvmx_118(ctx, base);
	// b 0x82a02e24
	__restgprlr_19(ctx, base);
	return;
loc_82605EBC:
	// lis r11,-32066
	ctx.r11.s64 = -2101477376;
	// vspltisw128 v118,0
	simde_mm_store_si128((simde__m128i*)ctx.v118.u32, simde_mm_set1_epi32(int(0x0)));
	// li r19,0
	ctx.r19.s64 = 0;
	// addi r23,r11,-31132
	ctx.r23.s64 = ctx.r11.s64 + -31132;
	// lis r11,-31929
	ctx.r11.s64 = -2092498944;
	// vupkd3d128 v123,v118,4
	vTemp.s32[3] = ctx.v118.s16[1] == -32768 ? 0x7FC00000 : 0x40400000 + ctx.v118.s16[1];
	vTemp.s32[2] = ctx.v118.s16[0] == -32768 ? 0x7FC00000 : 0x40400000 + ctx.v118.s16[0];
	vTemp.f32[1] = 0.0f;
	vTemp.f32[0] = 1.0f;
	ctx.v123 = vTemp;
	// mr r29,r19
	ctx.r29.u64 = ctx.r19.u64;
	// addi r25,r11,8176
	ctx.r25.s64 = ctx.r11.s64 + 8176;
	// lis r11,-31929
	ctx.r11.s64 = -2092498944;
	// mr r26,r19
	ctx.r26.u64 = ctx.r19.u64;
	// vpermwi128 v0,v123,234
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v123.u32), 0x15));
	// addi r24,r11,11024
	ctx.r24.s64 = ctx.r11.s64 + 11024;
	// vpermwi128 v13,v123,174
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v123.u32), 0x51));
	// lis r11,-32022
	ctx.r11.s64 = -2098593792;
	// vpermwi128 v126,v123,186
	simde_mm_store_si128((simde__m128i*)ctx.v126.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v123.u32), 0x45));
	// addi r28,r11,20808
	ctx.r28.s64 = ctx.r11.s64 + 20808;
	// vmrghw128 v125,v0,v13
	simde_mm_store_si128((simde__m128i*)ctx.v125.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), simde_mm_load_si128((simde__m128i*)ctx.v0.u32)));
	// vmrglw128 v124,v0,v13
	simde_mm_store_si128((simde__m128i*)ctx.v124.u32, simde_mm_unpacklo_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), simde_mm_load_si128((simde__m128i*)ctx.v0.u32)));
loc_82605F04:
	// addi r6,r1,256
	ctx.r6.s64 = ctx.r1.s64 + 256;
	// vor128 v127,v123,v123
	simde_mm_store_si128((simde__m128i*)ctx.v127.u8, simde_mm_load_si128((simde__m128i*)ctx.v123.u8));
	// lvx128 v0,r26,r25
	ea = (ctx.r26.u32 + ctx.r25.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r3,r1,528
	ctx.r3.s64 = ctx.r1.s64 + 528;
	// lvx128 v1,r26,r24
	ea = (ctx.r26.u32 + ctx.r24.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v1.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vrlimi128 v127,v0,14,0
	simde_mm_store_ps(ctx.v127.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v127.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v0.f32), 228), 14));
	// stvx128 v118,r0,r6
	ea = (ctx.r6.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v118.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r5,r1,256
	ctx.r5.s64 = ctx.r1.s64 + 256;
	// stvx128 v123,r0,r5
	ea = (ctx.r5.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v123.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r4,r1,256
	ctx.r4.s64 = ctx.r1.s64 + 256;
	// stvx128 v127,r0,r4
	ea = (ctx.r4.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v127.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// bl 0x823dd7d0
	ctx.lr = 0x82605F34;
	sub_823DD7D0(ctx, base);
	// mr r11,r3
	ctx.r11.u64 = ctx.r3.u64;
	// addi r10,r1,80
	ctx.r10.s64 = ctx.r1.s64 + 80;
	// li r9,8
	ctx.r9.s64 = 8;
	// mtctr r9
	ctx.ctr.u64 = ctx.r9.u64;
loc_82605F44:
	// ld r3,0(r11)
	ctx.r3.u64 = REX_LOAD_U64(ctx.r11.u32 + 0);
	// addi r11,r11,8
	ctx.r11.s64 = ctx.r11.s64 + 8;
	// std r3,0(r10)
	REX_STORE_U64(ctx.r10.u32 + 0, ctx.r3.u64);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// bdnz 0x82605f44
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_82605F44;
	// vmrghw128 v13,v126,v127
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v127.u32), simde_mm_load_si128((simde__m128i*)ctx.v126.u32)));
	// addi r11,r1,80
	ctx.r11.s64 = ctx.r1.s64 + 80;
	// vmrglw128 v11,v126,v127
	simde_mm_store_si128((simde__m128i*)ctx.v11.u32, simde_mm_unpacklo_epi32(simde_mm_load_si128((simde__m128i*)ctx.v127.u32), simde_mm_load_si128((simde__m128i*)ctx.v126.u32)));
	// addi r10,r1,96
	ctx.r10.s64 = ctx.r1.s64 + 96;
	// addi r9,r1,112
	ctx.r9.s64 = ctx.r1.s64 + 112;
	// addi r8,r1,128
	ctx.r8.s64 = ctx.r1.s64 + 128;
	// vmrghw128 v0,v125,v13
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), simde_mm_load_si128((simde__m128i*)ctx.v125.u32)));
	// addi r7,r1,144
	ctx.r7.s64 = ctx.r1.s64 + 144;
	// vmrglw128 v13,v125,v13
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_unpacklo_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), simde_mm_load_si128((simde__m128i*)ctx.v125.u32)));
	// lvx128 v10,r0,r11
	ea = (ctx.r11.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v10.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vmrghw128 v12,v124,v11
	simde_mm_store_si128((simde__m128i*)ctx.v12.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v11.u32), simde_mm_load_si128((simde__m128i*)ctx.v124.u32)));
	// lvx128 v9,r0,r10
	ea = (ctx.r10.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v9.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vmrglw128 v11,v124,v11
	simde_mm_store_si128((simde__m128i*)ctx.v11.u32, simde_mm_unpacklo_epi32(simde_mm_load_si128((simde__m128i*)ctx.v11.u32), simde_mm_load_si128((simde__m128i*)ctx.v124.u32)));
	// lvx128 v8,r0,r9
	ea = (ctx.r9.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v8.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vmsum4fp128 v6,v10,v0
	ctx.fpscr.SetFlushMode(ctx.vscr.nj);
	simde_mm_store_ps(ctx.v6.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v0.f32), ctx.vscr.nj));
	// lvx128 v7,r0,r8
	ea = (ctx.r8.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v7.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vmsum4fp128 v5,v10,v13
	simde_mm_store_ps(ctx.v5.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v13.f32), ctx.vscr.nj));
	// li r27,4
	ctx.r27.s64 = 4;
	// vmsum4fp128 v4,v10,v12
	simde_mm_store_ps(ctx.v4.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v12.f32), ctx.vscr.nj));
	// mr r30,r23
	ctx.r30.u64 = ctx.r23.u64;
	// vmsum4fp128 v10,v10,v11
	simde_mm_store_ps(ctx.v10.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v11.f32), ctx.vscr.nj));
	// vmsum4fp128 v3,v9,v0
	simde_mm_store_ps(ctx.v3.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v9.f32), simde_mm_load_ps(ctx.v0.f32), ctx.vscr.nj));
	// vmsum4fp128 v2,v9,v12
	simde_mm_store_ps(ctx.v2.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v9.f32), simde_mm_load_ps(ctx.v12.f32), ctx.vscr.nj));
	// vmsum4fp128 v1,v9,v13
	simde_mm_store_ps(ctx.v1.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v9.f32), simde_mm_load_ps(ctx.v13.f32), ctx.vscr.nj));
	// vmsum4fp128 v9,v9,v11
	simde_mm_store_ps(ctx.v9.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v9.f32), simde_mm_load_ps(ctx.v11.f32), ctx.vscr.nj));
	// vmsum4fp128 v31,v8,v0
	simde_mm_store_ps(ctx.v31.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v8.f32), simde_mm_load_ps(ctx.v0.f32), ctx.vscr.nj));
	// vmsum4fp128 v30,v8,v12
	simde_mm_store_ps(ctx.v30.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v8.f32), simde_mm_load_ps(ctx.v12.f32), ctx.vscr.nj));
	// vmsum4fp128 v29,v8,v13
	simde_mm_store_ps(ctx.v29.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v8.f32), simde_mm_load_ps(ctx.v13.f32), ctx.vscr.nj));
	// vmsum4fp128 v8,v8,v11
	simde_mm_store_ps(ctx.v8.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v8.f32), simde_mm_load_ps(ctx.v11.f32), ctx.vscr.nj));
	// vmsum4fp128 v28,v7,v13
	simde_mm_store_ps(ctx.v28.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v7.f32), simde_mm_load_ps(ctx.v13.f32), ctx.vscr.nj));
	// vmsum4fp128 v0,v7,v0
	simde_mm_store_ps(ctx.v0.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v7.f32), simde_mm_load_ps(ctx.v0.f32), ctx.vscr.nj));
	// vmsum4fp128 v12,v7,v12
	simde_mm_store_ps(ctx.v12.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v7.f32), simde_mm_load_ps(ctx.v12.f32), ctx.vscr.nj));
	// vmsum4fp128 v7,v7,v11
	simde_mm_store_ps(ctx.v7.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v7.f32), simde_mm_load_ps(ctx.v11.f32), ctx.vscr.nj));
	// vmrghw v13,v6,v4
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v4.u32), simde_mm_load_si128((simde__m128i*)ctx.v6.u32)));
	// vmrghw v11,v5,v10
	simde_mm_store_si128((simde__m128i*)ctx.v11.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v10.u32), simde_mm_load_si128((simde__m128i*)ctx.v5.u32)));
	// vmrghw v10,v3,v2
	simde_mm_store_si128((simde__m128i*)ctx.v10.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v2.u32), simde_mm_load_si128((simde__m128i*)ctx.v3.u32)));
	// vmrghw v5,v13,v11
	simde_mm_store_si128((simde__m128i*)ctx.v5.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v11.u32), simde_mm_load_si128((simde__m128i*)ctx.v13.u32)));
	// vmrghw v9,v1,v9
	simde_mm_store_si128((simde__m128i*)ctx.v9.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v9.u32), simde_mm_load_si128((simde__m128i*)ctx.v1.u32)));
	// vmrghw v6,v31,v30
	simde_mm_store_si128((simde__m128i*)ctx.v6.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v30.u32), simde_mm_load_si128((simde__m128i*)ctx.v31.u32)));
	// vmrghw v8,v29,v8
	simde_mm_store_si128((simde__m128i*)ctx.v8.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v8.u32), simde_mm_load_si128((simde__m128i*)ctx.v29.u32)));
	// vmrghw v4,v10,v9
	simde_mm_store_si128((simde__m128i*)ctx.v4.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v9.u32), simde_mm_load_si128((simde__m128i*)ctx.v10.u32)));
	// stvx v5,r0,r7
	ea = (ctx.r7.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v5.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r6,r1,160
	ctx.r6.s64 = ctx.r1.s64 + 160;
	// vmrghw v3,v6,v8
	simde_mm_store_si128((simde__m128i*)ctx.v3.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v8.u32), simde_mm_load_si128((simde__m128i*)ctx.v6.u32)));
	// vmrghw v0,v0,v12
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v12.u32), simde_mm_load_si128((simde__m128i*)ctx.v0.u32)));
	// vmrghw v13,v28,v7
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v7.u32), simde_mm_load_si128((simde__m128i*)ctx.v28.u32)));
	// stvx v4,r0,r6
	ea = (ctx.r6.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v4.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r5,r1,176
	ctx.r5.s64 = ctx.r1.s64 + 176;
	// vmrghw v2,v0,v13
	simde_mm_store_si128((simde__m128i*)ctx.v2.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), simde_mm_load_si128((simde__m128i*)ctx.v0.u32)));
	// stvx v3,r0,r5
	ea = (ctx.r5.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v3.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r4,r1,192
	ctx.r4.s64 = ctx.r1.s64 + 192;
	// stvx v2,r0,r4
	ea = (ctx.r4.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v2.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
loc_82606028:
	// lhz r11,0(r30)
	ctx.r11.u64 = REX_LOAD_U16(ctx.r30.u32 + 0);
	// rotlwi r10,r11,2
	ctx.r10.u64 = __builtin_rotateleft32(ctx.r11.u32, 2);
	// add r3,r11,r10
	ctx.r3.u64 = ctx.r11.u64 + ctx.r10.u64;
	// rlwinm r11,r3,3,0,28
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r3.u32 | (ctx.r3.u64 << 32), 3) & 0xFFFFFFF8;
	// add r31,r11,r28
	ctx.r31.u64 = ctx.r11.u64 + ctx.r28.u64;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// lwz r11,0(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// lwz r10,4(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 4);
	// mtctr r10
	ctx.ctr.u64 = ctx.r10.u64;
	// bctrl 
	ctx.lr = 0x82606050;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// lhz r9,30(r31)
	ctx.r9.u64 = REX_LOAD_U16(ctx.r31.u32 + 30);
	// lwz r11,0(r3)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32 + 0);
	// extsh r4,r9
	ctx.r4.s64 = ctx.r9.s16;
	// addi r3,r11,80
	ctx.r3.s64 = ctx.r11.s64 + 80;
	// bl 0x8277f4c0
	ctx.lr = 0x82606064;
	sub_8277F4C0(ctx, base);
	// mr r4,r29
	ctx.r4.u64 = ctx.r29.u64;
	// bl 0x8277f988
	ctx.lr = 0x8260606C;
	sub_8277F988(ctx, base);
	// addi r10,r1,144
	ctx.r10.s64 = ctx.r1.s64 + 144;
	// mr r9,r3
	ctx.r9.u64 = ctx.r3.u64;
	// stb r19,128(r3)
	REX_STORE_U8(ctx.r3.u32 + 128, ctx.r19.u8);
	// li r11,8
	ctx.r11.s64 = 8;
	// mtctr r11
	ctx.ctr.u64 = ctx.r11.u64;
loc_82606080:
	// ld r8,0(r10)
	ctx.r8.u64 = REX_LOAD_U64(ctx.r10.u32 + 0);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// std r8,0(r9)
	REX_STORE_U64(ctx.r9.u32 + 0, ctx.r8.u64);
	// addi r9,r9,8
	ctx.r9.s64 = ctx.r9.s64 + 8;
	// bdnz 0x82606080
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_82606080;
	// addi r27,r27,-1
	ctx.r27.s64 = ctx.r27.s64 + -1;
	// addi r30,r30,2
	ctx.r30.s64 = ctx.r30.s64 + 2;
	// cmplwi cr6,r27,0
	ctx.cr6.Compare<u32>(ctx.r27.u32, 0, ctx.xer);
	// bne cr6,0x82606028
	if (!ctx.cr6.eq) goto loc_82606028;
	// addi r26,r26,16
	ctx.r26.s64 = ctx.r26.s64 + 16;
	// addi r29,r29,1
	ctx.r29.s64 = ctx.r29.s64 + 1;
	// cmplwi cr6,r26,80
	ctx.cr6.Compare<u32>(ctx.r26.u32, 80, ctx.xer);
	// blt cr6,0x82605f04
	if (ctx.cr6.lt) goto loc_82605F04;
	// lis r11,-31929
	ctx.r11.s64 = -2092498944;
	// vupkd3d128 v127,v118,4
	vTemp.s32[3] = ctx.v118.s16[1] == -32768 ? 0x7FC00000 : 0x40400000 + ctx.v118.s16[1];
	vTemp.s32[2] = ctx.v118.s16[0] == -32768 ? 0x7FC00000 : 0x40400000 + ctx.v118.s16[0];
	vTemp.f32[1] = 0.0f;
	vTemp.f32[0] = 1.0f;
	ctx.v127 = vTemp;
	// addi r7,r1,256
	ctx.r7.s64 = ctx.r1.s64 + 256;
	// addi r11,r11,11984
	ctx.r11.s64 = ctx.r11.s64 + 11984;
	// addi r3,r1,528
	ctx.r3.s64 = ctx.r1.s64 + 528;
	// vpermwi128 v126,v127,234
	simde_mm_store_si128((simde__m128i*)ctx.v126.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v127.u32), 0x15));
	// vpermwi128 v125,v127,186
	simde_mm_store_si128((simde__m128i*)ctx.v125.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v127.u32), 0x45));
	// stvx128 v118,r0,r7
	ea = (ctx.r7.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v118.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r6,r1,256
	ctx.r6.s64 = ctx.r1.s64 + 256;
	// lvx128 v0,r0,r11
	ea = (ctx.r11.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lis r11,-31929
	ctx.r11.s64 = -2092498944;
	// vpermwi128 v124,v127,174
	simde_mm_store_si128((simde__m128i*)ctx.v124.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v127.u32), 0x51));
	// addi r11,r11,11968
	ctx.r11.s64 = ctx.r11.s64 + 11968;
	// stvx128 v127,r0,r6
	ea = (ctx.r6.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v127.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vrlimi128 v127,v0,14,0
	simde_mm_store_ps(ctx.v127.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v127.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v0.f32), 228), 14));
	// lvx128 v1,r0,r11
	ea = (ctx.r11.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v1.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// bl 0x823dd7d0
	ctx.lr = 0x826060F8;
	sub_823DD7D0(ctx, base);
	// mr r11,r3
	ctx.r11.u64 = ctx.r3.u64;
	// addi r10,r1,80
	ctx.r10.s64 = ctx.r1.s64 + 80;
	// li r9,8
	ctx.r9.s64 = 8;
	// mtctr r9
	ctx.ctr.u64 = ctx.r9.u64;
loc_82606108:
	// ld r5,0(r11)
	ctx.r5.u64 = REX_LOAD_U64(ctx.r11.u32 + 0);
	// addi r11,r11,8
	ctx.r11.s64 = ctx.r11.s64 + 8;
	// std r5,0(r10)
	REX_STORE_U64(ctx.r10.u32 + 0, ctx.r5.u64);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// bdnz 0x82606108
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_82606108;
	// vmrghw128 v12,v125,v127
	simde_mm_store_si128((simde__m128i*)ctx.v12.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v127.u32), simde_mm_load_si128((simde__m128i*)ctx.v125.u32)));
	// addi r4,r1,80
	ctx.r4.s64 = ctx.r1.s64 + 80;
	// vmrghw128 v13,v126,v124
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v124.u32), simde_mm_load_si128((simde__m128i*)ctx.v126.u32)));
	// addi r3,r1,96
	ctx.r3.s64 = ctx.r1.s64 + 96;
	// vmrglw128 v7,v125,v127
	simde_mm_store_si128((simde__m128i*)ctx.v7.u32, simde_mm_unpacklo_epi32(simde_mm_load_si128((simde__m128i*)ctx.v127.u32), simde_mm_load_si128((simde__m128i*)ctx.v125.u32)));
	// addi r11,r1,112
	ctx.r11.s64 = ctx.r1.s64 + 112;
	// vmrglw128 v11,v126,v124
	simde_mm_store_si128((simde__m128i*)ctx.v11.u32, simde_mm_unpacklo_epi32(simde_mm_load_si128((simde__m128i*)ctx.v124.u32), simde_mm_load_si128((simde__m128i*)ctx.v126.u32)));
	// addi r10,r1,128
	ctx.r10.s64 = ctx.r1.s64 + 128;
	// vupkd3d128 v119,v118,4
	vTemp.s32[3] = ctx.v118.s16[1] == -32768 ? 0x7FC00000 : 0x40400000 + ctx.v118.s16[1];
	vTemp.s32[2] = ctx.v118.s16[0] == -32768 ? 0x7FC00000 : 0x40400000 + ctx.v118.s16[0];
	vTemp.f32[1] = 0.0f;
	vTemp.f32[0] = 1.0f;
	ctx.v119 = vTemp;
	// mr r29,r19
	ctx.r29.u64 = ctx.r19.u64;
	// vmrghw v0,v13,v12
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v12.u32), simde_mm_load_si128((simde__m128i*)ctx.v13.u32)));
	// lvx128 v10,r0,r4
	ea = (ctx.r4.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v10.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vmrglw v13,v13,v12
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_unpacklo_epi32(simde_mm_load_si128((simde__m128i*)ctx.v12.u32), simde_mm_load_si128((simde__m128i*)ctx.v13.u32)));
	// lvx128 v9,r0,r3
	ea = (ctx.r3.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v9.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vmrghw v12,v11,v7
	simde_mm_store_si128((simde__m128i*)ctx.v12.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v7.u32), simde_mm_load_si128((simde__m128i*)ctx.v11.u32)));
	// lvx128 v8,r0,r11
	ea = (ctx.r11.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v8.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vmrglw v11,v11,v7
	simde_mm_store_si128((simde__m128i*)ctx.v11.u32, simde_mm_unpacklo_epi32(simde_mm_load_si128((simde__m128i*)ctx.v7.u32), simde_mm_load_si128((simde__m128i*)ctx.v11.u32)));
	// lis r11,-32066
	ctx.r11.s64 = -2101477376;
	// vmsum4fp128 v7,v10,v0
	ctx.fpscr.SetFlushMode(ctx.vscr.nj);
	simde_mm_store_ps(ctx.v7.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v0.f32), ctx.vscr.nj));
	// vpermwi128 v123,v119,234
	simde_mm_store_si128((simde__m128i*)ctx.v123.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v119.u32), 0x15));
	// vmsum4fp128 v5,v9,v0
	simde_mm_store_ps(ctx.v5.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v9.f32), simde_mm_load_ps(ctx.v0.f32), ctx.vscr.nj));
	// addi r30,r11,-31124
	ctx.r30.s64 = ctx.r11.s64 + -31124;
	// vmsum4fp128 v4,v9,v13
	simde_mm_store_ps(ctx.v4.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v9.f32), simde_mm_load_ps(ctx.v13.f32), ctx.vscr.nj));
	// lis r11,-31929
	ctx.r11.s64 = -2092498944;
	// vmsum4fp128 v2,v10,v11
	simde_mm_store_ps(ctx.v2.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v11.f32), ctx.vscr.nj));
	// vpermwi128 v122,v119,186
	simde_mm_store_si128((simde__m128i*)ctx.v122.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v119.u32), 0x45));
	// vmsum4fp128 v6,v10,v13
	simde_mm_store_ps(ctx.v6.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v13.f32), ctx.vscr.nj));
	// addi r27,r11,10864
	ctx.r27.s64 = ctx.r11.s64 + 10864;
	// vmsum4fp128 v3,v10,v12
	simde_mm_store_ps(ctx.v3.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v12.f32), ctx.vscr.nj));
	// lvx128 v10,r0,r10
	ea = (ctx.r10.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v10.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vmsum4fp128 v1,v9,v12
	simde_mm_store_ps(ctx.v1.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v9.f32), simde_mm_load_ps(ctx.v12.f32), ctx.vscr.nj));
	// lis r11,-31929
	ctx.r11.s64 = -2092498944;
	// vmsum4fp128 v9,v9,v11
	simde_mm_store_ps(ctx.v9.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v9.f32), simde_mm_load_ps(ctx.v11.f32), ctx.vscr.nj));
	// vpermwi128 v121,v119,174
	simde_mm_store_si128((simde__m128i*)ctx.v121.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v119.u32), 0x51));
	// vmsum4fp128 v31,v8,v0
	simde_mm_store_ps(ctx.v31.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v8.f32), simde_mm_load_ps(ctx.v0.f32), ctx.vscr.nj));
	// li r25,7
	ctx.r25.s64 = 7;
	// vmsum4fp128 v30,v8,v12
	simde_mm_store_ps(ctx.v30.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v8.f32), simde_mm_load_ps(ctx.v12.f32), ctx.vscr.nj));
	// addi r26,r11,10352
	ctx.r26.s64 = ctx.r11.s64 + 10352;
	// vmsum4fp128 v29,v8,v13
	simde_mm_store_ps(ctx.v29.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v8.f32), simde_mm_load_ps(ctx.v13.f32), ctx.vscr.nj));
	// vmsum4fp128 v28,v10,v0
	simde_mm_store_ps(ctx.v28.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v0.f32), ctx.vscr.nj));
	// vmsum4fp128 v27,v10,v13
	simde_mm_store_ps(ctx.v27.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v13.f32), ctx.vscr.nj));
	// vmsum4fp128 v26,v10,v11
	simde_mm_store_ps(ctx.v26.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v11.f32), ctx.vscr.nj));
	// vmsum4fp128 v8,v8,v11
	simde_mm_store_ps(ctx.v8.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v8.f32), simde_mm_load_ps(ctx.v11.f32), ctx.vscr.nj));
	// vmsum4fp128 v12,v10,v12
	simde_mm_store_ps(ctx.v12.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v12.f32), ctx.vscr.nj));
	// vmrghw v13,v6,v2
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v2.u32), simde_mm_load_si128((simde__m128i*)ctx.v6.u32)));
	// vmrghw v0,v7,v3
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v3.u32), simde_mm_load_si128((simde__m128i*)ctx.v7.u32)));
	// vmrghw v11,v5,v1
	simde_mm_store_si128((simde__m128i*)ctx.v11.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v1.u32), simde_mm_load_si128((simde__m128i*)ctx.v5.u32)));
	// vmrghw v10,v4,v9
	simde_mm_store_si128((simde__m128i*)ctx.v10.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v9.u32), simde_mm_load_si128((simde__m128i*)ctx.v4.u32)));
	// vmrghw v0,v0,v13
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), simde_mm_load_si128((simde__m128i*)ctx.v0.u32)));
	// vmrghw v9,v31,v30
	simde_mm_store_si128((simde__m128i*)ctx.v9.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v30.u32), simde_mm_load_si128((simde__m128i*)ctx.v31.u32)));
	// vmrghw v13,v11,v10
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v10.u32), simde_mm_load_si128((simde__m128i*)ctx.v11.u32)));
	// vmrghw v11,v27,v26
	simde_mm_store_si128((simde__m128i*)ctx.v11.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v26.u32), simde_mm_load_si128((simde__m128i*)ctx.v27.u32)));
	// vmrghw v8,v29,v8
	simde_mm_store_si128((simde__m128i*)ctx.v8.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v8.u32), simde_mm_load_si128((simde__m128i*)ctx.v29.u32)));
	// vmrghw v7,v28,v12
	simde_mm_store_si128((simde__m128i*)ctx.v7.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v12.u32), simde_mm_load_si128((simde__m128i*)ctx.v28.u32)));
	// vmrghw v12,v9,v8
	simde_mm_store_si128((simde__m128i*)ctx.v12.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v8.u32), simde_mm_load_si128((simde__m128i*)ctx.v9.u32)));
	// vmrghw v11,v7,v11
	simde_mm_store_si128((simde__m128i*)ctx.v11.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v11.u32), simde_mm_load_si128((simde__m128i*)ctx.v7.u32)));
	// vmrghw v10,v0,v12
	simde_mm_store_si128((simde__m128i*)ctx.v10.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v12.u32), simde_mm_load_si128((simde__m128i*)ctx.v0.u32)));
	// vmrghw v9,v13,v11
	simde_mm_store_si128((simde__m128i*)ctx.v9.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v11.u32), simde_mm_load_si128((simde__m128i*)ctx.v13.u32)));
	// vmrglw v0,v0,v12
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_unpacklo_epi32(simde_mm_load_si128((simde__m128i*)ctx.v12.u32), simde_mm_load_si128((simde__m128i*)ctx.v0.u32)));
	// vmrglw v13,v13,v11
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_unpacklo_epi32(simde_mm_load_si128((simde__m128i*)ctx.v11.u32), simde_mm_load_si128((simde__m128i*)ctx.v13.u32)));
	// vmrghw128 v127,v10,v9
	simde_mm_store_si128((simde__m128i*)ctx.v127.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v9.u32), simde_mm_load_si128((simde__m128i*)ctx.v10.u32)));
	// vmrglw128 v126,v10,v9
	simde_mm_store_si128((simde__m128i*)ctx.v126.u32, simde_mm_unpacklo_epi32(simde_mm_load_si128((simde__m128i*)ctx.v9.u32), simde_mm_load_si128((simde__m128i*)ctx.v10.u32)));
	// vmrghw128 v125,v0,v13
	simde_mm_store_si128((simde__m128i*)ctx.v125.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), simde_mm_load_si128((simde__m128i*)ctx.v0.u32)));
	// vmrglw128 v124,v0,v13
	simde_mm_store_si128((simde__m128i*)ctx.v124.u32, simde_mm_unpacklo_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), simde_mm_load_si128((simde__m128i*)ctx.v0.u32)));
loc_8260621C:
	// addi r9,r1,256
	ctx.r9.s64 = ctx.r1.s64 + 256;
	// vor128 v120,v119,v119
	simde_mm_store_si128((simde__m128i*)ctx.v120.u8, simde_mm_load_si128((simde__m128i*)ctx.v119.u8));
	// lvx128 v0,r29,r27
	ea = (ctx.r29.u32 + ctx.r27.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r3,r1,528
	ctx.r3.s64 = ctx.r1.s64 + 528;
	// lvx128 v1,r29,r26
	ea = (ctx.r29.u32 + ctx.r26.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v1.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vrlimi128 v120,v0,14,0
	simde_mm_store_ps(ctx.v120.f32, simde_mm_blend_ps(simde_mm_load_ps(ctx.v120.f32), simde_mm_permute_ps(simde_mm_load_ps(ctx.v0.f32), 228), 14));
	// stvx128 v118,r0,r9
	ea = (ctx.r9.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v118.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r8,r1,256
	ctx.r8.s64 = ctx.r1.s64 + 256;
	// stvx128 v119,r0,r8
	ea = (ctx.r8.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v119.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r7,r1,256
	ctx.r7.s64 = ctx.r1.s64 + 256;
	// stvx128 v120,r0,r7
	ea = (ctx.r7.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v120.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// bl 0x823dd7d0
	ctx.lr = 0x8260624C;
	sub_823DD7D0(ctx, base);
	// mr r11,r3
	ctx.r11.u64 = ctx.r3.u64;
	// addi r10,r1,80
	ctx.r10.s64 = ctx.r1.s64 + 80;
	// li r9,8
	ctx.r9.s64 = 8;
	// mtctr r9
	ctx.ctr.u64 = ctx.r9.u64;
loc_8260625C:
	// ld r6,0(r11)
	ctx.r6.u64 = REX_LOAD_U64(ctx.r11.u32 + 0);
	// addi r11,r11,8
	ctx.r11.s64 = ctx.r11.s64 + 8;
	// std r6,0(r10)
	REX_STORE_U64(ctx.r10.u32 + 0, ctx.r6.u64);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// bdnz 0x8260625c
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_8260625C;
	// vmrghw128 v12,v122,v120
	simde_mm_store_si128((simde__m128i*)ctx.v12.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v120.u32), simde_mm_load_si128((simde__m128i*)ctx.v122.u32)));
	// addi r5,r1,80
	ctx.r5.s64 = ctx.r1.s64 + 80;
	// vmrghw128 v13,v123,v121
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v121.u32), simde_mm_load_si128((simde__m128i*)ctx.v123.u32)));
	// addi r4,r1,96
	ctx.r4.s64 = ctx.r1.s64 + 96;
	// vmrglw128 v7,v122,v120
	simde_mm_store_si128((simde__m128i*)ctx.v7.u32, simde_mm_unpacklo_epi32(simde_mm_load_si128((simde__m128i*)ctx.v120.u32), simde_mm_load_si128((simde__m128i*)ctx.v122.u32)));
	// addi r3,r1,112
	ctx.r3.s64 = ctx.r1.s64 + 112;
	// vmrglw128 v11,v123,v121
	simde_mm_store_si128((simde__m128i*)ctx.v11.u32, simde_mm_unpacklo_epi32(simde_mm_load_si128((simde__m128i*)ctx.v121.u32), simde_mm_load_si128((simde__m128i*)ctx.v123.u32)));
	// addi r11,r1,128
	ctx.r11.s64 = ctx.r1.s64 + 128;
	// addi r10,r1,144
	ctx.r10.s64 = ctx.r1.s64 + 144;
	// vmrghw v0,v13,v12
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v12.u32), simde_mm_load_si128((simde__m128i*)ctx.v13.u32)));
	// lvx128 v10,r0,r5
	ea = (ctx.r5.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v10.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vmrglw v13,v13,v12
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_unpacklo_epi32(simde_mm_load_si128((simde__m128i*)ctx.v12.u32), simde_mm_load_si128((simde__m128i*)ctx.v13.u32)));
	// lvx128 v9,r0,r4
	ea = (ctx.r4.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v9.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vmrghw v12,v11,v7
	simde_mm_store_si128((simde__m128i*)ctx.v12.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v7.u32), simde_mm_load_si128((simde__m128i*)ctx.v11.u32)));
	// lvx128 v8,r0,r3
	ea = (ctx.r3.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v8.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vmrglw v11,v11,v7
	simde_mm_store_si128((simde__m128i*)ctx.v11.u32, simde_mm_unpacklo_epi32(simde_mm_load_si128((simde__m128i*)ctx.v7.u32), simde_mm_load_si128((simde__m128i*)ctx.v11.u32)));
	// vmsum4fp128 v5,v9,v0
	ctx.fpscr.SetFlushMode(ctx.vscr.nj);
	simde_mm_store_ps(ctx.v5.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v9.f32), simde_mm_load_ps(ctx.v0.f32), ctx.vscr.nj));
	// vmsum4fp128 v7,v10,v0
	simde_mm_store_ps(ctx.v7.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v0.f32), ctx.vscr.nj));
	// vmsum4fp128 v4,v9,v13
	simde_mm_store_ps(ctx.v4.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v9.f32), simde_mm_load_ps(ctx.v13.f32), ctx.vscr.nj));
	// vmsum4fp128 v3,v10,v12
	simde_mm_store_ps(ctx.v3.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v12.f32), ctx.vscr.nj));
	// vmsum4fp128 v2,v10,v11
	simde_mm_store_ps(ctx.v2.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v11.f32), ctx.vscr.nj));
	// vmsum4fp128 v1,v9,v12
	simde_mm_store_ps(ctx.v1.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v9.f32), simde_mm_load_ps(ctx.v12.f32), ctx.vscr.nj));
	// vmsum4fp128 v6,v10,v13
	simde_mm_store_ps(ctx.v6.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v13.f32), ctx.vscr.nj));
	// lvx128 v10,r0,r11
	ea = (ctx.r11.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v10.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vmsum4fp128 v9,v9,v11
	simde_mm_store_ps(ctx.v9.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v9.f32), simde_mm_load_ps(ctx.v11.f32), ctx.vscr.nj));
	// lhz r11,0(r30)
	ctx.r11.u64 = REX_LOAD_U16(ctx.r30.u32 + 0);
	// vmsum4fp128 v30,v8,v12
	simde_mm_store_ps(ctx.v30.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v8.f32), simde_mm_load_ps(ctx.v12.f32), ctx.vscr.nj));
	// vmsum4fp128 v28,v10,v0
	simde_mm_store_ps(ctx.v28.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v0.f32), ctx.vscr.nj));
	// vmsum4fp128 v27,v10,v13
	simde_mm_store_ps(ctx.v27.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v13.f32), ctx.vscr.nj));
	// vmsum4fp128 v26,v10,v11
	simde_mm_store_ps(ctx.v26.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v11.f32), ctx.vscr.nj));
	// vmsum4fp128 v12,v10,v12
	simde_mm_store_ps(ctx.v12.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v12.f32), ctx.vscr.nj));
	// vmsum4fp128 v31,v8,v0
	simde_mm_store_ps(ctx.v31.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v8.f32), simde_mm_load_ps(ctx.v0.f32), ctx.vscr.nj));
	// vmsum4fp128 v29,v8,v13
	simde_mm_store_ps(ctx.v29.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v8.f32), simde_mm_load_ps(ctx.v13.f32), ctx.vscr.nj));
	// vmsum4fp128 v8,v8,v11
	simde_mm_store_ps(ctx.v8.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v8.f32), simde_mm_load_ps(ctx.v11.f32), ctx.vscr.nj));
	// vmrghw v0,v7,v3
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v3.u32), simde_mm_load_si128((simde__m128i*)ctx.v7.u32)));
	// vmrghw v11,v5,v1
	simde_mm_store_si128((simde__m128i*)ctx.v11.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v1.u32), simde_mm_load_si128((simde__m128i*)ctx.v5.u32)));
	// vmrghw v13,v6,v2
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v2.u32), simde_mm_load_si128((simde__m128i*)ctx.v6.u32)));
	// vmrghw v10,v4,v9
	simde_mm_store_si128((simde__m128i*)ctx.v10.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v9.u32), simde_mm_load_si128((simde__m128i*)ctx.v4.u32)));
	// vmrghw v0,v0,v13
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), simde_mm_load_si128((simde__m128i*)ctx.v0.u32)));
	// vmrghw v13,v11,v10
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v10.u32), simde_mm_load_si128((simde__m128i*)ctx.v11.u32)));
	// vmrghw v12,v28,v12
	simde_mm_store_si128((simde__m128i*)ctx.v12.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v12.u32), simde_mm_load_si128((simde__m128i*)ctx.v28.u32)));
	// vmrghw v11,v27,v26
	simde_mm_store_si128((simde__m128i*)ctx.v11.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v26.u32), simde_mm_load_si128((simde__m128i*)ctx.v27.u32)));
	// vmrghw v9,v31,v30
	simde_mm_store_si128((simde__m128i*)ctx.v9.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v30.u32), simde_mm_load_si128((simde__m128i*)ctx.v31.u32)));
	// vmsum4fp128 v7,v0,v125
	simde_mm_store_ps(ctx.v7.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v125.f32), ctx.vscr.nj));
	// vmrghw v8,v29,v8
	simde_mm_store_si128((simde__m128i*)ctx.v8.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v8.u32), simde_mm_load_si128((simde__m128i*)ctx.v29.u32)));
	// vmsum4fp128 v10,v0,v127
	simde_mm_store_ps(ctx.v10.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v127.f32), ctx.vscr.nj));
	// vmsum4fp128 v6,v0,v126
	simde_mm_store_ps(ctx.v6.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v126.f32), ctx.vscr.nj));
	// vmrghw v12,v12,v11
	simde_mm_store_si128((simde__m128i*)ctx.v12.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v11.u32), simde_mm_load_si128((simde__m128i*)ctx.v12.u32)));
	// vmsum4fp128 v5,v0,v124
	simde_mm_store_ps(ctx.v5.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v124.f32), ctx.vscr.nj));
	// vmsum4fp128 v11,v13,v127
	simde_mm_store_ps(ctx.v11.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v13.f32), simde_mm_load_ps(ctx.v127.f32), ctx.vscr.nj));
	// vmrghw v0,v9,v8
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v8.u32), simde_mm_load_si128((simde__m128i*)ctx.v9.u32)));
	// vmsum4fp128 v9,v13,v125
	simde_mm_store_ps(ctx.v9.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v13.f32), simde_mm_load_ps(ctx.v125.f32), ctx.vscr.nj));
	// vmsum4fp128 v8,v13,v126
	simde_mm_store_ps(ctx.v8.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v13.f32), simde_mm_load_ps(ctx.v126.f32), ctx.vscr.nj));
	// vmsum4fp128 v13,v13,v124
	simde_mm_store_ps(ctx.v13.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v13.f32), simde_mm_load_ps(ctx.v124.f32), ctx.vscr.nj));
	// vmsum4fp128 v1,v12,v127
	simde_mm_store_ps(ctx.v1.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v12.f32), simde_mm_load_ps(ctx.v127.f32), ctx.vscr.nj));
	// vmsum4fp128 v31,v12,v125
	simde_mm_store_ps(ctx.v31.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v12.f32), simde_mm_load_ps(ctx.v125.f32), ctx.vscr.nj));
	// vmsum4fp128 v4,v0,v127
	simde_mm_store_ps(ctx.v4.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v127.f32), ctx.vscr.nj));
	// vmsum4fp128 v3,v0,v125
	simde_mm_store_ps(ctx.v3.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v125.f32), ctx.vscr.nj));
	// vmsum4fp128 v2,v0,v126
	simde_mm_store_ps(ctx.v2.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v126.f32), ctx.vscr.nj));
	// vmsum4fp128 v0,v0,v124
	simde_mm_store_ps(ctx.v0.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v124.f32), ctx.vscr.nj));
	// vmsum4fp128 v30,v12,v126
	simde_mm_store_ps(ctx.v30.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v12.f32), simde_mm_load_ps(ctx.v126.f32), ctx.vscr.nj));
	// vmsum4fp128 v29,v12,v124
	simde_mm_store_ps(ctx.v29.f32, rex::ppc::simd::DotProduct4(simde_mm_load_ps(ctx.v12.f32), simde_mm_load_ps(ctx.v124.f32), ctx.vscr.nj));
	// vmrghw v10,v10,v7
	simde_mm_store_si128((simde__m128i*)ctx.v10.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v7.u32), simde_mm_load_si128((simde__m128i*)ctx.v10.u32)));
	// vmrghw v12,v6,v5
	simde_mm_store_si128((simde__m128i*)ctx.v12.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v5.u32), simde_mm_load_si128((simde__m128i*)ctx.v6.u32)));
	// vmrghw v11,v11,v9
	simde_mm_store_si128((simde__m128i*)ctx.v11.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v9.u32), simde_mm_load_si128((simde__m128i*)ctx.v11.u32)));
	// vmrghw v13,v8,v13
	simde_mm_store_si128((simde__m128i*)ctx.v13.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), simde_mm_load_si128((simde__m128i*)ctx.v8.u32)));
	// vmrghw v8,v1,v31
	simde_mm_store_si128((simde__m128i*)ctx.v8.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v31.u32), simde_mm_load_si128((simde__m128i*)ctx.v1.u32)));
	// vmrghw v1,v10,v12
	simde_mm_store_si128((simde__m128i*)ctx.v1.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v12.u32), simde_mm_load_si128((simde__m128i*)ctx.v10.u32)));
	// vmrghw v31,v11,v13
	simde_mm_store_si128((simde__m128i*)ctx.v31.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v13.u32), simde_mm_load_si128((simde__m128i*)ctx.v11.u32)));
	// vmrghw v9,v4,v3
	simde_mm_store_si128((simde__m128i*)ctx.v9.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v3.u32), simde_mm_load_si128((simde__m128i*)ctx.v4.u32)));
	// vmrghw v0,v2,v0
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), simde_mm_load_si128((simde__m128i*)ctx.v2.u32)));
	// vmrghw v7,v30,v29
	simde_mm_store_si128((simde__m128i*)ctx.v7.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v29.u32), simde_mm_load_si128((simde__m128i*)ctx.v30.u32)));
	// stvx v1,r0,r10
	ea = (ctx.r10.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v1.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r9,r1,160
	ctx.r9.s64 = ctx.r1.s64 + 160;
	// vmrghw v30,v9,v0
	simde_mm_store_si128((simde__m128i*)ctx.v30.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v0.u32), simde_mm_load_si128((simde__m128i*)ctx.v9.u32)));
	// vmrghw v29,v8,v7
	simde_mm_store_si128((simde__m128i*)ctx.v29.u32, simde_mm_unpackhi_epi32(simde_mm_load_si128((simde__m128i*)ctx.v7.u32), simde_mm_load_si128((simde__m128i*)ctx.v8.u32)));
	// stvx v31,r0,r9
	ea = (ctx.r9.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v31.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r8,r1,176
	ctx.r8.s64 = ctx.r1.s64 + 176;
	// stvx v30,r0,r8
	ea = (ctx.r8.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v30.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// addi r7,r1,192
	ctx.r7.s64 = ctx.r1.s64 + 192;
	// stvx v29,r0,r7
	ea = (ctx.r7.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v29.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// rotlwi r10,r11,2
	ctx.r10.u64 = __builtin_rotateleft32(ctx.r11.u32, 2);
	// add r6,r11,r10
	ctx.r6.u64 = ctx.r11.u64 + ctx.r10.u64;
	// rlwinm r11,r6,3,0,28
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r6.u32 | (ctx.r6.u64 << 32), 3) & 0xFFFFFFF8;
	// add r31,r11,r28
	ctx.r31.u64 = ctx.r11.u64 + ctx.r28.u64;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// lwz r5,0(r31)
	ctx.r5.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// lwz r4,4(r5)
	ctx.r4.u64 = REX_LOAD_U32(ctx.r5.u32 + 4);
	// mtctr r4
	ctx.ctr.u64 = ctx.r4.u64;
	// bctrl 
	ctx.lr = 0x826063D8;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// lhz r11,30(r31)
	ctx.r11.u64 = REX_LOAD_U16(ctx.r31.u32 + 30);
	// extsh r4,r11
	ctx.r4.s64 = ctx.r11.s16;
	// lwz r11,0(r3)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32 + 0);
	// addi r3,r11,80
	ctx.r3.s64 = ctx.r11.s64 + 80;
	// bl 0x8277f4c0
	ctx.lr = 0x826063EC;
	sub_8277F4C0(ctx, base);
	// li r4,0
	ctx.r4.s64 = 0;
	// bl 0x8277f988
	ctx.lr = 0x826063F4;
	sub_8277F988(ctx, base);
	// addi r10,r1,144
	ctx.r10.s64 = ctx.r1.s64 + 144;
	// mr r9,r3
	ctx.r9.u64 = ctx.r3.u64;
	// stb r19,128(r3)
	REX_STORE_U8(ctx.r3.u32 + 128, ctx.r19.u8);
	// li r11,8
	ctx.r11.s64 = 8;
	// mtctr r11
	ctx.ctr.u64 = ctx.r11.u64;
loc_82606408:
	// ld r8,0(r10)
	ctx.r8.u64 = REX_LOAD_U64(ctx.r10.u32 + 0);
	// addi r10,r10,8
	ctx.r10.s64 = ctx.r10.s64 + 8;
	// std r8,0(r9)
	REX_STORE_U64(ctx.r9.u32 + 0, ctx.r8.u64);
	// addi r9,r9,8
	ctx.r9.s64 = ctx.r9.s64 + 8;
	// bdnz 0x82606408
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_82606408;
	// addi r25,r25,-1
	ctx.r25.s64 = ctx.r25.s64 + -1;
	// addi r29,r29,16
	ctx.r29.s64 = ctx.r29.s64 + 16;
	// addi r30,r30,2
	ctx.r30.s64 = ctx.r30.s64 + 2;
	// cmplwi cr6,r25,0
	ctx.cr6.Compare<u32>(ctx.r25.u32, 0, ctx.xer);
	// bne cr6,0x8260621c
	if (!ctx.cr6.eq) goto loc_8260621C;
	// addi r1,r1,864
	ctx.r1.s64 = ctx.r1.s64 + 864;
	// addi r12,r1,-112
	ctx.r12.s64 = ctx.r1.s64 + -112;
	// bl 0x82a041cc
	ctx.lr = 0x8260643C;
	__restvmx_118(ctx, base);
	// b 0x82a02e24
	__restgprlr_19(ctx, base);
	return;
}

void CopyOf_sub_82606440(PPCContext& __restrict ctx, uint8_t* base, const doa4::stage_tiers::StorySpoofParams& spoof) {
	REX_FUNC_PROLOGUE();
	PPCRegister temp{};
	u32 ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82a02de8
	ctx.lr = 0x82606448;
	__savegprlr_24(ctx, base);
	// stfd f31,-80(r1)
	REX_STACK_STORE_U64(ctx.r1.u32 + -80, ctx.f31.u64);
	// li r12,-112
	ctx.r12.s64 = -112;
	// stvx128 v126,r1,r12
	ea = (ctx.r1.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v126.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// li r12,-96
	ctx.r12.s64 = -96;
	// stvx128 v127,r1,r12
	ea = (ctx.r1.u32 + ctx.r12.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v127.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// stwu r1,-256(r1)
	ea = -256 + ctx.r1.u32;
	REX_STACK_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lis r11,-31997
	ctx.r11.s64 = -2096955392;
	// addi r11,r11,27184
	ctx.r11.s64 = ctx.r11.s64 + 27184;
	// lhz r31,6(r11)
	ctx.r31.u64 = REX_LOAD_U16(ctx.r11.u32 + 6);
	// lbz r28,0(r11)
	ctx.r28.u64 = REX_LOAD_U8(ctx.r11.u32 + 0);
	// cmpwi cr6,r31,35
	ctx.cr6.Compare<i32>(ctx.r31.s32, 35, ctx.xer);
	// bne cr6,0x82606484
	if (!ctx.cr6.eq) goto loc_82606484;
	// clrlwi r11,r28,24
	ctx.r11.u64 = ctx.r28.u32 & 0xFF;
	// cmplwi cr6,r11,1
	ctx.cr6.Compare<u32>(ctx.r11.u32, 1, ctx.xer);
	// beq cr6,0x82606bc0
	if (ctx.cr6.eq) goto loc_82606BC0;
loc_82606484:
	// bl 0x825f9498
	ctx.lr = 0x82606488;
	sub_825F9498(ctx, base);
	// cmpwi cr6,r3,0
	ctx.cr6.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// bne cr6,0x82606bc0
	if (!ctx.cr6.eq) goto loc_82606BC0;
	// lis r11,-31997
	ctx.r11.s64 = -2096955392;
	// lbz r10,26682(r11)
	ctx.r10.u64 = REX_LOAD_U8(ctx.r11.u32 + 26682);
	// cmplwi cr6,r10,0
	ctx.cr6.Compare<u32>(ctx.r10.u32, 0, ctx.xer);
	// bne cr6,0x82606bc0
	if (!ctx.cr6.eq) goto loc_82606BC0;
	// bl 0x825f9518
	ctx.lr = 0x826064A4;
	sub_825F9518(ctx, base);
	// cmpwi cr6,r3,0
	ctx.cr6.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// beq cr6,0x826066d0
	if (ctx.cr6.eq) goto loc_826066D0;
	// li r11,-1
	ctx.r11.s64 = -1;
	// vspltisw v0,1
	simde_mm_store_si128((simde__m128i*)ctx.v0.u32, simde_mm_set1_epi32(int(0x1)));
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// vspltisw128 v126,0
	simde_mm_store_si128((simde__m128i*)ctx.v126.u32, simde_mm_set1_epi32(int(0x0)));
	// li r30,0
	ctx.r30.s64 = 0;
	// li r31,0
	ctx.r31.s64 = 0;
	// vcsxwfp128 v127,v0,1
	ctx.fpscr.SetFlushMode(ctx.vscr.nj);
	simde_mm_store_ps(ctx.v127.f32, simde_mm_mul_ps(simde_mm_cvtepi32_ps(simde_mm_load_si128((simde__m128i*)ctx.v0.u32)), simde_mm_castsi128_ps(simde_mm_set1_epi32(int(0x3F000000)))));
	// stw r11,80(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 80, ctx.r11.u32);
	// stw r11,84(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 84, ctx.r11.u32);
	// lfs f0,-14700(r10)
	ctx.fpscr.DisableFlushModeUnconditional();
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -14700);
	ctx.f0.f64 = f64(temp.f32);
	// stw r11,88(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 88, ctx.r11.u32);
	// lis r11,-32066
	ctx.r11.s64 = -2101477376;
	// stfs f0,96(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 96, temp.u32);
	// addi r27,r11,-31008
	ctx.r27.s64 = ctx.r11.s64 + -31008;
	// stfs f0,100(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 100, temp.u32);
	// lis r11,-31977
	ctx.r11.s64 = -2095644672;
	// stfs f0,104(r1)
	temp.f32 = f32(ctx.f0.f64);
	REX_STACK_STORE_U32(ctx.r1.u32 + 104, temp.u32);
	// addi r29,r11,1328
	ctx.r29.s64 = ctx.r11.s64 + 1328;
loc_826064F4:
	// lwzx r4,r31,r27
	ctx.r4.u64 = REX_LOAD_U32(ctx.r31.u32 + ctx.r27.u32);
	// addi r3,r1,128
	ctx.r3.s64 = ctx.r1.s64 + 128;
	// lwz r9,0(r4)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r4.u32 + 0);
	// lwz r8,100(r9)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r9.u32 + 100);
	// mtctr r8
	ctx.ctr.u64 = ctx.r8.u64;
	// bctrl 
	ctx.lr = 0x8260650C;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// lvx128 v13,r0,r3
	ea = (ctx.r3.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lvx128 v0,r0,r29
	ea = (ctx.r29.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// vor128 v11,v127,v127
	simde_mm_store_si128((simde__m128i*)ctx.v11.u8, simde_mm_load_si128((simde__m128i*)ctx.v127.u8));
	// vsubfp v0,v13,v0
	ctx.fpscr.SetFlushMode(ctx.vscr.nj);
	simde_mm_store_ps(ctx.v0.f32, simde_mm_sub_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_load_ps(ctx.v0.f32)));
	// addi r4,r1,112
	ctx.r4.s64 = ctx.r1.s64 + 112;
	// mr r7,r30
	ctx.r7.u64 = ctx.r30.u64;
	// addi r6,r1,96
	ctx.r6.s64 = ctx.r1.s64 + 96;
	// addi r5,r1,80
	ctx.r5.s64 = ctx.r1.s64 + 80;
	// addi r30,r30,1
	ctx.r30.s64 = ctx.r30.s64 + 1;
	// stwx r7,r31,r5
	REX_STORE_U32(ctx.r31.u32 + ctx.r5.u32, ctx.r7.u32);
	// vmsum3fp128 v0,v0,v0
	simde_mm_store_ps(ctx.v0.f32, rex::ppc::simd::DotProduct3(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v0.f32), ctx.vscr.nj));
	// vrsqrtefp v13,v0
	simde_mm_store_ps(ctx.v13.f32, rex::ppc::simd::ReciprocalSqrtEstimate(simde_mm_load_ps(ctx.v0.f32), ctx.vscr.nj));
	// vmulfp128 v10,v0,v127
	simde_mm_store_ps(ctx.v10.f32, simde_mm_mul_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v127.f32)));
	// vcmpeqfp128 v12,v0,v126
	simde_mm_store_ps(ctx.v12.f32, simde_mm_cmpeq_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v126.f32)));
	// vmulfp128 v9,v13,v13
	simde_mm_store_ps(ctx.v9.f32, simde_mm_mul_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_load_ps(ctx.v13.f32)));
	// vnmsubfp v11,v10,v9,v11
	simde_mm_store_ps(ctx.v11.f32, rex::ppc::simd::NegativeMultiplySubtract(simde_mm_load_ps(ctx.v10.f32), simde_mm_load_ps(ctx.v9.f32), simde_mm_load_ps(ctx.v11.f32), ctx.vscr.nj));
	// vmaddfp v13,v13,v11,v13
	simde_mm_store_ps(ctx.v13.f32, rex::ppc::simd::MultiplyAdd(simde_mm_load_ps(ctx.v13.f32), simde_mm_load_ps(ctx.v11.f32), simde_mm_load_ps(ctx.v13.f32), ctx.vscr.nj));
	// vmulfp128 v13,v0,v13
	simde_mm_store_ps(ctx.v13.f32, simde_mm_mul_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v13.f32)));
	// vsel v12,v13,v0,v12
	simde_mm_store_si128((simde__m128i*)ctx.v12.u8, simde_mm_or_si128(simde_mm_andnot_si128(simde_mm_load_si128((simde__m128i*)ctx.v12.u8), simde_mm_load_si128((simde__m128i*)ctx.v13.u8)), simde_mm_and_si128(simde_mm_load_si128((simde__m128i*)ctx.v12.u8), simde_mm_load_si128((simde__m128i*)ctx.v0.u8))));
	// stvx v12,r0,r4
	ea = (ctx.r4.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)REX_RAW_ADDR(ea), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v12.u8), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lfs f0,112(r1)
	ctx.fpscr.DisableFlushModeUnconditional();
	temp.u32 = REX_STACK_LOAD_U32(ctx.r1.u32 + 112);
	ctx.f0.f64 = f64(temp.f32);
	// stfsx f0,r31,r6
	temp.f32 = f32(ctx.f0.f64);
	REX_STORE_U32(ctx.r31.u32 + ctx.r6.u32, temp.u32);
	// addi r31,r31,4
	ctx.r31.s64 = ctx.r31.s64 + 4;
	// cmplwi cr6,r31,12
	ctx.cr6.Compare<u32>(ctx.r31.u32, 12, ctx.xer);
	// blt cr6,0x826064f4
	if (ctx.cr6.lt) goto loc_826064F4;
	// lwz r9,88(r1)
	ctx.r9.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 88);
	// lfs f12,104(r1)
	temp.u32 = REX_STACK_LOAD_U32(ctx.r1.u32 + 104);
	ctx.f12.f64 = f64(temp.f32);
	// lwz r11,84(r1)
	ctx.r11.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 84);
	// lfs f0,100(r1)
	temp.u32 = REX_STACK_LOAD_U32(ctx.r1.u32 + 100);
	ctx.f0.f64 = f64(temp.f32);
	// lwz r8,80(r1)
	ctx.r8.u64 = REX_STACK_LOAD_U32(ctx.r1.u32 + 80);
	// lfs f11,96(r1)
	temp.u32 = REX_STACK_LOAD_U32(ctx.r1.u32 + 96);
	ctx.f11.f64 = f64(temp.f32);
	// li r7,2
	ctx.r7.s64 = 2;
loc_8260658C:
	// fcmpu cr6,f11,f0
	ctx.fpscr.DisableFlushMode();
	ctx.cr6.Compare(ctx.f11.f64, ctx.f0.f64);
	// bge cr6,0x826065ac
	if (!ctx.cr6.lt) goto loc_826065AC;
	// fmr f13,f11
	ctx.f13.f64 = ctx.f11.f64;
	// mr r10,r8
	ctx.r10.u64 = ctx.r8.u64;
	// mr r8,r11
	ctx.r8.u64 = ctx.r11.u64;
	// fmr f11,f0
	ctx.f11.f64 = ctx.f0.f64;
	// mr r11,r10
	ctx.r11.u64 = ctx.r10.u64;
	// fmr f0,f13
	ctx.f0.f64 = ctx.f13.f64;
loc_826065AC:
	// fcmpu cr6,f0,f12
	ctx.cr6.Compare(ctx.f0.f64, ctx.f12.f64);
	// bge cr6,0x826065cc
	if (!ctx.cr6.lt) goto loc_826065CC;
	// fmr f13,f0
	ctx.f13.f64 = ctx.f0.f64;
	// mr r10,r11
	ctx.r10.u64 = ctx.r11.u64;
	// mr r11,r9
	ctx.r11.u64 = ctx.r9.u64;
	// fmr f0,f12
	ctx.f0.f64 = ctx.f12.f64;
	// mr r9,r10
	ctx.r9.u64 = ctx.r10.u64;
	// fmr f12,f13
	ctx.f12.f64 = ctx.f13.f64;
loc_826065CC:
	// addi r7,r7,-1
	ctx.r7.s64 = ctx.r7.s64 + -1;
	// cmplwi cr6,r7,0
	ctx.cr6.Compare<u32>(ctx.r7.u32, 0, ctx.xer);
	// bne cr6,0x8260658c
	if (!ctx.cr6.eq) goto loc_8260658C;
	// stw r11,84(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 84, ctx.r11.u32);
	// lis r11,-32251
	ctx.r11.s64 = -2113601536;
	// stw r9,88(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 88, ctx.r9.u32);
	// addi r30,r1,80
	ctx.r30.s64 = ctx.r1.s64 + 80;
	// stw r8,80(r1)
	REX_STACK_STORE_U32(ctx.r1.u32 + 80, ctx.r8.u32);
	// li r31,3
	ctx.r31.s64 = 3;
	// lfs f31,-400(r11)
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -400);
	ctx.f31.f64 = f64(temp.f32);
loc_826065F4:
	// lwz r3,0(r30)
	ctx.r3.u64 = REX_LOAD_U32(ctx.r30.u32 + 0);
	// fmr f1,f31
	ctx.fpscr.DisableFlushMode();
	ctx.f1.f64 = ctx.f31.f64;
	// rlwinm r11,r3,2,0,29
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r3.u32 | (ctx.r3.u64 << 32), 2) & 0xFFFFFFFC;
	// lwzx r3,r11,r27
	ctx.r3.u64 = REX_LOAD_U32(ctx.r11.u32 + ctx.r27.u32);
	// lwz r10,0(r3)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r3.u32 + 0);
	// lwz r9,44(r10)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r10.u32 + 44);
	// mtctr r9
	ctx.ctr.u64 = ctx.r9.u64;
	// bctrl 
	ctx.lr = 0x82606614;
	REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// addi r31,r31,-1
	ctx.r31.s64 = ctx.r31.s64 + -1;
	// addi r30,r30,4
	ctx.r30.s64 = ctx.r30.s64 + 4;
	// cmplwi cr6,r31,0
	ctx.cr6.Compare<u32>(ctx.r31.u32, 0, ctx.xer);
	// bne cr6,0x826065f4
	if (!ctx.cr6.eq) goto loc_826065F4;
	// lis r11,-32022
	ctx.r11.s64 = -2098593792;
	// li r30,0
	ctx.r30.s64 = 0;
	// li r28,2
	ctx.r28.s64 = 2;
	// addi r31,r27,4
	ctx.r31.s64 = ctx.r27.s64 + 4;
	// addi r29,r11,20808
	ctx.r29.s64 = ctx.r11.s64 + 20808;
loc_82606638:
	// lwz r11,0(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// mr r5,r30
	ctx.r5.u64 = ctx.r30.u64;
	// addi r3,r29,680
	ctx.r3.s64 = ctx.r29.s64 + 680;
	// lwz r10,300(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 300);
	// addi r8,r10,76
	ctx.r8.s64 = ctx.r10.s64 + 76;
	// rlwinm r7,r8,2,0,29
	ctx.r7.u64 = __builtin_rotateleft64(ctx.r8.u32 | (ctx.r8.u64 << 32), 2) & 0xFFFFFFFC;
	// lfsx f1,r7,r11
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r7.u32 + ctx.r11.u32);
	ctx.f1.f64 = f64(temp.f32);
	// bl 0x8254c9c0
	ctx.lr = 0x82606658;
	sub_8254C9C0(ctx, base);
	// lwz r11,0(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// mr r5,r30
	ctx.r5.u64 = ctx.r30.u64;
	// addi r3,r29,720
	ctx.r3.s64 = ctx.r29.s64 + 720;
	// lwz r10,300(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 300);
	// addi r6,r10,76
	ctx.r6.s64 = ctx.r10.s64 + 76;
	// rlwinm r4,r6,2,0,29
	ctx.r4.u64 = __builtin_rotateleft64(ctx.r6.u32 | (ctx.r6.u64 << 32), 2) & 0xFFFFFFFC;
	// lfsx f1,r4,r11
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r4.u32 + ctx.r11.u32);
	ctx.f1.f64 = f64(temp.f32);
	// bl 0x8254c9c0
	ctx.lr = 0x82606678;
	sub_8254C9C0(ctx, base);
	// lwz r11,0(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// mr r5,r30
	ctx.r5.u64 = ctx.r30.u64;
	// addi r3,r29,760
	ctx.r3.s64 = ctx.r29.s64 + 760;
	// lwz r10,300(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 300);
	// addi r10,r10,76
	ctx.r10.s64 = ctx.r10.s64 + 76;
	// rlwinm r9,r10,2,0,29
	ctx.r9.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 2) & 0xFFFFFFFC;
	// lfsx f1,r9,r11
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r9.u32 + ctx.r11.u32);
	ctx.f1.f64 = f64(temp.f32);
	// bl 0x8254c9c0
	ctx.lr = 0x82606698;
	sub_8254C9C0(ctx, base);
	// lwz r11,0(r31)
	ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 0);
	// mr r5,r30
	ctx.r5.u64 = ctx.r30.u64;
	// addi r3,r29,800
	ctx.r3.s64 = ctx.r29.s64 + 800;
	// lwz r10,300(r11)
	ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 300);
	// addi r8,r10,76
	ctx.r8.s64 = ctx.r10.s64 + 76;
	// rlwinm r7,r8,2,0,29
	ctx.r7.u64 = __builtin_rotateleft64(ctx.r8.u32 | (ctx.r8.u64 << 32), 2) & 0xFFFFFFFC;
	// lfsx f1,r7,r11
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r7.u32 + ctx.r11.u32);
	ctx.f1.f64 = f64(temp.f32);
	// bl 0x8254c9c0
	ctx.lr = 0x826066B8;
	sub_8254C9C0(ctx, base);
	// addi r28,r28,-1
	ctx.r28.s64 = ctx.r28.s64 + -1;
	// addi r31,r31,4
	ctx.r31.s64 = ctx.r31.s64 + 4;
	// addi r30,r30,1
	ctx.r30.s64 = ctx.r30.s64 + 1;
	// cmplwi cr6,r28,0
	ctx.cr6.Compare<u32>(ctx.r28.u32, 0, ctx.xer);
	// bne cr6,0x82606638
	if (!ctx.cr6.eq) goto loc_82606638;
	// b 0x82606bc0
	goto loc_82606BC0;
loc_826066D0:
	// cmpwi cr6,r31,49
	ctx.cr6.Compare<i32>(ctx.r31.s32, 49, ctx.xer);
	// bne cr6,0x826066e4
	if (!ctx.cr6.eq) goto loc_826066E4;
	// clrlwi r6,r28,24
	ctx.r6.u64 = ctx.r28.u32 & 0xFF;
	// cmplwi cr6,r6,1
	ctx.cr6.Compare<u32>(ctx.r6.u32, 1, ctx.xer);
	// beq cr6,0x826069c0
	if (ctx.cr6.eq) goto loc_826069C0;
loc_826066E4:
	// cmpwi cr6,r31,46
	ctx.cr6.Compare<i32>(ctx.r31.s32, 46, ctx.xer);
	// bne cr6,0x826066f8
	if (!ctx.cr6.eq) goto loc_826066F8;
	// clrlwi r5,r28,24
	ctx.r5.u64 = ctx.r28.u32 & 0xFF;
	// cmplwi cr6,r5,1
	ctx.cr6.Compare<u32>(ctx.r5.u32, 1, ctx.xer);
	// beq cr6,0x826069c0
	if (ctx.cr6.eq) goto loc_826069C0;
loc_826066F8:
	// lis r11,-31997
	ctx.r11.s64 = -2096955392;
	// lbz r4,23744(r11)
	ctx.r4.u64 = spoof.mode;  // story-stage
	// cmplwi cr6,r4,3
	ctx.cr6.Compare<u32>(ctx.r4.u32, 3, ctx.xer);
	// bne cr6,0x82606724
	if (!ctx.cr6.eq) goto loc_82606724;
	// lis r11,-31989
	ctx.r11.s64 = -2096431104;
	// addi r11,r11,-12340
	ctx.r11.s64 = ctx.r11.s64 + -12340;
	// lbz r11,1(r11)
	ctx.r11.u64 = spoof.ch;  // story-stage
	// cmplwi cr6,r11,24
	ctx.cr6.Compare<u32>(ctx.r11.u32, 24, ctx.xer);
	// beq cr6,0x826069c0
	if (ctx.cr6.eq) goto loc_826069C0;
	// cmplwi cr6,r11,0
	ctx.cr6.Compare<u32>(ctx.r11.u32, 0, ctx.xer);
	// beq cr6,0x826069c0
	if (ctx.cr6.eq) goto loc_826069C0;
loc_82606724:
	// cmpwi cr6,r31,50
	ctx.cr6.Compare<i32>(ctx.r31.s32, 50, ctx.xer);
	// bne cr6,0x82606738
	if (!ctx.cr6.eq) goto loc_82606738;
	// clrlwi r3,r28,24
	ctx.r3.u64 = ctx.r28.u32 & 0xFF;
	// cmplwi cr6,r3,1
	ctx.cr6.Compare<u32>(ctx.r3.u32, 1, ctx.xer);
	// beq cr6,0x82606828
	if (ctx.cr6.eq) goto loc_82606828;
loc_82606738:
	// cmpwi cr6,r31,64
	ctx.cr6.Compare<i32>(ctx.r31.s32, 64, ctx.xer);
	// bne cr6,0x8260674c
	if (!ctx.cr6.eq) goto loc_8260674C;
	// clrlwi r11,r28,24
	ctx.r11.u64 = ctx.r28.u32 & 0xFF;
	// cmplwi cr6,r11,1
	ctx.cr6.Compare<u32>(ctx.r11.u32, 1, ctx.xer);
	// beq cr6,0x82606828
	if (ctx.cr6.eq) goto loc_82606828;
loc_8260674C:
	// lis r11,-31987
	ctx.r11.s64 = -2096300032;
	// lis r10,-32251
	ctx.r10.s64 = -2113601536;
	// addi r26,r11,-28352
	ctx.r26.s64 = ctx.r11.s64 + -28352;
	// lis r11,-32066
	ctx.r11.s64 = -2101477376;
	// li r27,0
	ctx.r27.s64 = 0;
	// addi r25,r11,-31148
	ctx.r25.s64 = ctx.r11.s64 + -31148;
	// lis r11,-32067
	ctx.r11.s64 = -2101542912;
	// lfs f31,-400(r10)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -400);
	ctx.f31.f64 = f64(temp.f32);
	// addi r30,r11,31800
	ctx.r30.s64 = ctx.r11.s64 + 31800;
	// lis r11,-32066
	ctx.r11.s64 = -2101477376;
	// addi r24,r11,-31132
	ctx.r24.s64 = ctx.r11.s64 + -31132;
	// lis r11,-32022
	ctx.r11.s64 = -2098593792;
	// addi r28,r11,20808
	ctx.r28.s64 = ctx.r11.s64 + 20808;
loc_82606780:
	// li r29,7
	ctx.r29.s64 = 7;
	// mr r31,r25
	ctx.r31.u64 = ctx.r25.u64;
loc_82606788:
	// lhz r11,0(r31)
	ctx.r11.u64 = REX_LOAD_U16(ctx.r31.u32 + 0);
	// cmplwi cr6,r30,0
	ctx.cr6.Compare<u32>(ctx.r30.u32, 0, ctx.xer);
	// rotlwi r10,r11,2
	ctx.r10.u64 = __builtin_rotateleft32(ctx.r11.u32, 2);
	// add r10,r11,r10
	ctx.r10.u64 = ctx.r11.u64 + ctx.r10.u64;
	// rlwinm r11,r10,3,0,28
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 3) & 0xFFFFFFF8;
	// add r3,r11,r28
	ctx.r3.u64 = ctx.r11.u64 + ctx.r28.u64;
	// bne cr6,0x826067ac
	if (!ctx.cr6.eq) goto loc_826067AC;
	// stw r26,20(r3)
	REX_STORE_U32(ctx.r3.u32 + 20, ctx.r26.u32);
	// b 0x826067b0
	goto loc_826067B0;
loc_826067AC:
	// stw r30,20(r3)
	REX_STORE_U32(ctx.r3.u32 + 20, ctx.r30.u32);
loc_826067B0:
	// mr r5,r27
	ctx.r5.u64 = ctx.r27.u64;
	// fmr f1,f31
	ctx.fpscr.DisableFlushMode();
	ctx.f1.f64 = ctx.f31.f64;
	// bl 0x8254c9c0
	ctx.lr = 0x826067BC;
	sub_8254C9C0(ctx, base);
	// addi r29,r29,-1
	ctx.r29.s64 = ctx.r29.s64 + -1;
	// addi r31,r31,2
	ctx.r31.s64 = ctx.r31.s64 + 2;
	// cmplwi cr6,r29,0
	ctx.cr6.Compare<u32>(ctx.r29.u32, 0, ctx.xer);
	// bne cr6,0x82606788
	if (!ctx.cr6.eq) goto loc_82606788;
	// li r29,4
	ctx.r29.s64 = 4;
	// mr r31,r24
	ctx.r31.u64 = ctx.r24.u64;
loc_826067D4:
	// lhz r11,0(r31)
	ctx.r11.u64 = REX_LOAD_U16(ctx.r31.u32 + 0);
	// cmplwi cr6,r30,0
	ctx.cr6.Compare<u32>(ctx.r30.u32, 0, ctx.xer);
	// rotlwi r10,r11,2
	ctx.r10.u64 = __builtin_rotateleft32(ctx.r11.u32, 2);
	// add r9,r11,r10
	ctx.r9.u64 = ctx.r11.u64 + ctx.r10.u64;
	// rlwinm r11,r9,3,0,28
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r9.u32 | (ctx.r9.u64 << 32), 3) & 0xFFFFFFF8;
	// add r3,r11,r28
	ctx.r3.u64 = ctx.r11.u64 + ctx.r28.u64;
	// bne cr6,0x826067f8
	if (!ctx.cr6.eq) goto loc_826067F8;
	// stw r26,20(r3)
	REX_STORE_U32(ctx.r3.u32 + 20, ctx.r26.u32);
	// b 0x826067fc
	goto loc_826067FC;
loc_826067F8:
	// stw r30,20(r3)
	REX_STORE_U32(ctx.r3.u32 + 20, ctx.r30.u32);
loc_826067FC:
	// mr r5,r27
	ctx.r5.u64 = ctx.r27.u64;
	// fmr f1,f31
	ctx.fpscr.DisableFlushMode();
	ctx.f1.f64 = ctx.f31.f64;
	// bl 0x8254c9c0
	ctx.lr = 0x82606808;
	sub_8254C9C0(ctx, base);
	// addi r29,r29,-1
	ctx.r29.s64 = ctx.r29.s64 + -1;
	// addi r31,r31,2
	ctx.r31.s64 = ctx.r31.s64 + 2;
	// cmplwi cr6,r29,0
	ctx.cr6.Compare<u32>(ctx.r29.u32, 0, ctx.xer);
	// bne cr6,0x826067d4
	if (!ctx.cr6.eq) goto loc_826067D4;
	// addi r27,r27,1
	ctx.r27.s64 = ctx.r27.s64 + 1;
	// cmplwi cr6,r27,3
	ctx.cr6.Compare<u32>(ctx.r27.u32, 3, ctx.xer);
	// blt cr6,0x82606780
	if (ctx.cr6.lt) goto loc_82606780;
	// b 0x82606bc0
	goto loc_82606BC0;
loc_82606828:
	// lis r11,-32232
	ctx.r11.s64 = -2112356352;
	// cmpwi cr6,r31,50
	ctx.cr6.Compare<i32>(ctx.r31.s32, 50, ctx.xer);
	// lfs f31,-11580(r11)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -11580);
	ctx.f31.f64 = f64(temp.f32);
	// bne cr6,0x8260684c
	if (!ctx.cr6.eq) goto loc_8260684C;
	// lis r11,-32233
	ctx.r11.s64 = -2112421888;
	// li r4,19
	ctx.r4.s64 = 19;
	// addi r11,r11,16960
	ctx.r11.s64 = ctx.r11.s64 + 16960;
	// addi r3,r11,-152
	ctx.r3.s64 = ctx.r11.s64 + -152;
	// b 0x82606860
	goto loc_82606860;
loc_8260684C:
	// cmpwi cr6,r31,64
	ctx.cr6.Compare<i32>(ctx.r31.s32, 64, ctx.xer);
	// bne cr6,0x82606868
	if (!ctx.cr6.eq) goto loc_82606868;
	// lis r11,-32233
	ctx.r11.s64 = -2112421888;
	// li r4,20
	ctx.r4.s64 = 20;
	// addi r3,r11,16960
	ctx.r3.s64 = ctx.r11.s64 + 16960;
loc_82606860:
	// bl 0x825f0530
	ctx.lr = 0x82606864;
	sub_825F0530(ctx, base);
	// fmr f31,f1
	ctx.fpscr.DisableFlushMode();
	ctx.f31.f64 = ctx.f1.f64;
loc_82606868:
	// lis r11,-32067
	ctx.r11.s64 = -2101542912;
	// fmr f1,f31
	ctx.f1.f64 = ctx.f31.f64;
	// addi r30,r11,31800
	ctx.r30.s64 = ctx.r11.s64 + 31800;
	// lis r11,-31977
	ctx.r11.s64 = -2095644672;
	// addi r5,r30,232
	ctx.r5.s64 = ctx.r30.s64 + 232;
	// addi r29,r11,1928
	ctx.r29.s64 = ctx.r11.s64 + 1928;
	// mr r4,r30
	ctx.r4.u64 = ctx.r30.u64;
	// mr r3,r29
	ctx.r3.u64 = ctx.r29.u64;
	// bl 0x8245ecb0
	ctx.lr = 0x8260688C;
	sub_8245ECB0(ctx, base);
	// addi r5,r30,244
	ctx.r5.s64 = ctx.r30.s64 + 244;
	// addi r4,r30,12
	ctx.r4.s64 = ctx.r30.s64 + 12;
	// fmr f1,f31
	ctx.fpscr.DisableFlushMode();
	ctx.f1.f64 = ctx.f31.f64;
	// bl 0x8245edd8
	ctx.lr = 0x8260689C;
	sub_8245EDD8(ctx, base);
	// li r31,0
	ctx.r31.s64 = 0;
loc_826068A0:
	// addi r10,r30,256
	ctx.r10.s64 = ctx.r30.s64 + 256;
	// addi r11,r29,24
	ctx.r11.s64 = ctx.r29.s64 + 24;
	// add r5,r31,r10
	ctx.r5.u64 = ctx.r31.u64 + ctx.r10.u64;
	// add r3,r31,r11
	ctx.r3.u64 = ctx.r31.u64 + ctx.r11.u64;
	// li r9,13
	ctx.r9.s64 = 13;
	// mr r11,r5
	ctx.r11.u64 = ctx.r5.u64;
	// mr r10,r3
	ctx.r10.u64 = ctx.r3.u64;
	// mtctr r9
	ctx.ctr.u64 = ctx.r9.u64;
loc_826068C0:
	// lwz r8,0(r11)
	ctx.r8.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// addi r11,r11,4
	ctx.r11.s64 = ctx.r11.s64 + 4;
	// stw r8,0(r10)
	REX_STORE_U32(ctx.r10.u32 + 0, ctx.r8.u32);
	// addi r10,r10,4
	ctx.r10.s64 = ctx.r10.s64 + 4;
	// bdnz 0x826068c0
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_826068C0;
	// addi r4,r5,-232
	ctx.r4.s64 = ctx.r5.s64 + -232;
	// fmr f1,f31
	ctx.fpscr.DisableFlushMode();
	ctx.f1.f64 = ctx.f31.f64;
	// bl 0x8245e898
	ctx.lr = 0x826068E0;
	sub_8245E898(ctx, base);
	// addi r31,r31,52
	ctx.r31.s64 = ctx.r31.s64 + 52;
	// cmplwi cr6,r31,208
	ctx.cr6.Compare<u32>(ctx.r31.u32, 208, ctx.xer);
	// blt cr6,0x826068a0
	if (ctx.cr6.lt) goto loc_826068A0;
	// lis r11,-31987
	ctx.r11.s64 = -2096300032;
	// lis r10,-32251
	ctx.r10.s64 = -2113601536;
	// addi r26,r11,-28352
	ctx.r26.s64 = ctx.r11.s64 + -28352;
	// lis r11,-32066
	ctx.r11.s64 = -2101477376;
	// li r27,0
	ctx.r27.s64 = 0;
	// addi r25,r11,-31148
	ctx.r25.s64 = ctx.r11.s64 + -31148;
	// lis r11,-32066
	ctx.r11.s64 = -2101477376;
	// lfs f31,-400(r10)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -400);
	ctx.f31.f64 = f64(temp.f32);
	// addi r24,r11,-31132
	ctx.r24.s64 = ctx.r11.s64 + -31132;
	// lis r11,-32022
	ctx.r11.s64 = -2098593792;
	// addi r28,r11,20808
	ctx.r28.s64 = ctx.r11.s64 + 20808;
loc_82606918:
	// li r30,7
	ctx.r30.s64 = 7;
	// mr r31,r25
	ctx.r31.u64 = ctx.r25.u64;
loc_82606920:
	// lhz r11,0(r31)
	ctx.r11.u64 = REX_LOAD_U16(ctx.r31.u32 + 0);
	// cmplwi cr6,r29,0
	ctx.cr6.Compare<u32>(ctx.r29.u32, 0, ctx.xer);
	// rotlwi r10,r11,2
	ctx.r10.u64 = __builtin_rotateleft32(ctx.r11.u32, 2);
	// add r7,r11,r10
	ctx.r7.u64 = ctx.r11.u64 + ctx.r10.u64;
	// rlwinm r11,r7,3,0,28
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r7.u32 | (ctx.r7.u64 << 32), 3) & 0xFFFFFFF8;
	// add r3,r11,r28
	ctx.r3.u64 = ctx.r11.u64 + ctx.r28.u64;
	// bne cr6,0x82606944
	if (!ctx.cr6.eq) goto loc_82606944;
	// stw r26,20(r3)
	REX_STORE_U32(ctx.r3.u32 + 20, ctx.r26.u32);
	// b 0x82606948
	goto loc_82606948;
loc_82606944:
	// stw r29,20(r3)
	REX_STORE_U32(ctx.r3.u32 + 20, ctx.r29.u32);
loc_82606948:
	// mr r5,r27
	ctx.r5.u64 = ctx.r27.u64;
	// fmr f1,f31
	ctx.fpscr.DisableFlushMode();
	ctx.f1.f64 = ctx.f31.f64;
	// bl 0x8254c9c0
	ctx.lr = 0x82606954;
	sub_8254C9C0(ctx, base);
	// addi r30,r30,-1
	ctx.r30.s64 = ctx.r30.s64 + -1;
	// addi r31,r31,2
	ctx.r31.s64 = ctx.r31.s64 + 2;
	// cmplwi cr6,r30,0
	ctx.cr6.Compare<u32>(ctx.r30.u32, 0, ctx.xer);
	// bne cr6,0x82606920
	if (!ctx.cr6.eq) goto loc_82606920;
	// li r30,4
	ctx.r30.s64 = 4;
	// mr r31,r24
	ctx.r31.u64 = ctx.r24.u64;
loc_8260696C:
	// lhz r11,0(r31)
	ctx.r11.u64 = REX_LOAD_U16(ctx.r31.u32 + 0);
	// cmplwi cr6,r29,0
	ctx.cr6.Compare<u32>(ctx.r29.u32, 0, ctx.xer);
	// rotlwi r10,r11,2
	ctx.r10.u64 = __builtin_rotateleft32(ctx.r11.u32, 2);
	// add r6,r11,r10
	ctx.r6.u64 = ctx.r11.u64 + ctx.r10.u64;
	// rlwinm r11,r6,3,0,28
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r6.u32 | (ctx.r6.u64 << 32), 3) & 0xFFFFFFF8;
	// add r3,r11,r28
	ctx.r3.u64 = ctx.r11.u64 + ctx.r28.u64;
	// bne cr6,0x82606990
	if (!ctx.cr6.eq) goto loc_82606990;
	// stw r26,20(r3)
	REX_STORE_U32(ctx.r3.u32 + 20, ctx.r26.u32);
	// b 0x82606994
	goto loc_82606994;
loc_82606990:
	// stw r29,20(r3)
	REX_STORE_U32(ctx.r3.u32 + 20, ctx.r29.u32);
loc_82606994:
	// mr r5,r27
	ctx.r5.u64 = ctx.r27.u64;
	// fmr f1,f31
	ctx.fpscr.DisableFlushMode();
	ctx.f1.f64 = ctx.f31.f64;
	// bl 0x8254c9c0
	ctx.lr = 0x826069A0;
	sub_8254C9C0(ctx, base);
	// addi r30,r30,-1
	ctx.r30.s64 = ctx.r30.s64 + -1;
	// addi r31,r31,2
	ctx.r31.s64 = ctx.r31.s64 + 2;
	// cmplwi cr6,r30,0
	ctx.cr6.Compare<u32>(ctx.r30.u32, 0, ctx.xer);
	// bne cr6,0x8260696c
	if (!ctx.cr6.eq) goto loc_8260696C;
	// addi r27,r27,1
	ctx.r27.s64 = ctx.r27.s64 + 1;
	// cmplwi cr6,r27,3
	ctx.cr6.Compare<u32>(ctx.r27.u32, 3, ctx.xer);
	// blt cr6,0x82606918
	if (ctx.cr6.lt) goto loc_82606918;
	// b 0x82606bc0
	goto loc_82606BC0;
loc_826069C0:
	// li r3,18
	ctx.r3.s64 = 18;
	// bl 0x825eda28
	ctx.lr = 0x826069C8;
	sub_825EDA28(ctx, base);
	// lis r11,-32067
	ctx.r11.s64 = -2101542912;
	// cmpwi cr6,r3,0
	ctx.cr6.Compare<i32>(ctx.r3.s32, 0, ctx.xer);
	// addi r11,r11,32264
	ctx.r11.s64 = ctx.r11.s64 + 32264;
	// addi r30,r11,232
	ctx.r30.s64 = ctx.r11.s64 + 232;
	// bne cr6,0x826069e4
	if (!ctx.cr6.eq) goto loc_826069E4;
	// addi r30,r11,464
	ctx.r30.s64 = ctx.r11.s64 + 464;
	// beq cr6,0x826069ec
	if (ctx.cr6.eq) goto loc_826069EC;
loc_826069E4:
	// addi r29,r11,232
	ctx.r29.s64 = ctx.r11.s64 + 232;
	// b 0x826069f0
	goto loc_826069F0;
loc_826069EC:
	// addi r29,r11,696
	ctx.r29.s64 = ctx.r11.s64 + 696;
loc_826069F0:
	// lis r11,-32232
	ctx.r11.s64 = -2112356352;
	// cmpwi cr6,r31,49
	ctx.cr6.Compare<i32>(ctx.r31.s32, 49, ctx.xer);
	// lfs f31,-11580(r11)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r11.u32 + -11580);
	ctx.f31.f64 = f64(temp.f32);
	// bne cr6,0x82606a20
	if (!ctx.cr6.eq) goto loc_82606A20;
	// clrlwi r5,r28,24
	ctx.r5.u64 = ctx.r28.u32 & 0xFF;
	// cmplwi cr6,r5,1
	ctx.cr6.Compare<u32>(ctx.r5.u32, 1, ctx.xer);
	// bne cr6,0x82606a20
	if (!ctx.cr6.eq) goto loc_82606A20;
	// lis r11,-32233
	ctx.r11.s64 = -2112421888;
	// li r4,24
	ctx.r4.s64 = 24;
	// addi r11,r11,16960
	ctx.r11.s64 = ctx.r11.s64 + 16960;
	// addi r3,r11,-344
	ctx.r3.s64 = ctx.r11.s64 + -344;
	// b 0x82606a44
	goto loc_82606A44;
loc_82606A20:
	// cmpwi cr6,r31,46
	ctx.cr6.Compare<i32>(ctx.r31.s32, 46, ctx.xer);
	// bne cr6,0x82606a4c
	if (!ctx.cr6.eq) goto loc_82606A4C;
	// clrlwi r4,r28,24
	ctx.r4.u64 = ctx.r28.u32 & 0xFF;
	// cmplwi cr6,r4,1
	ctx.cr6.Compare<u32>(ctx.r4.u32, 1, ctx.xer);
	// bne cr6,0x82606a4c
	if (!ctx.cr6.eq) goto loc_82606A4C;
	// lis r11,-32233
	ctx.r11.s64 = -2112421888;
	// li r4,21
	ctx.r4.s64 = 21;
	// addi r11,r11,16960
	ctx.r11.s64 = ctx.r11.s64 + 16960;
	// addi r3,r11,160
	ctx.r3.s64 = ctx.r11.s64 + 160;
loc_82606A44:
	// bl 0x825f0530
	ctx.lr = 0x82606A48;
	sub_825F0530(ctx, base);
	// fmr f31,f1
	ctx.fpscr.DisableFlushMode();
	ctx.f31.f64 = ctx.f1.f64;
loc_82606A4C:
	// lis r11,-31977
	ctx.r11.s64 = -2095644672;
	// fmr f1,f31
	ctx.f1.f64 = ctx.f31.f64;
	// mr r5,r29
	ctx.r5.u64 = ctx.r29.u64;
	// addi r28,r11,1928
	ctx.r28.s64 = ctx.r11.s64 + 1928;
	// mr r4,r30
	ctx.r4.u64 = ctx.r30.u64;
	// mr r3,r28
	ctx.r3.u64 = ctx.r28.u64;
	// bl 0x8245ecb0
	ctx.lr = 0x82606A68;
	sub_8245ECB0(ctx, base);
	// addi r5,r29,12
	ctx.r5.s64 = ctx.r29.s64 + 12;
	// addi r4,r30,12
	ctx.r4.s64 = ctx.r30.s64 + 12;
	// fmr f1,f31
	ctx.fpscr.DisableFlushMode();
	ctx.f1.f64 = ctx.f31.f64;
	// bl 0x8245edd8
	ctx.lr = 0x82606A78;
	sub_8245EDD8(ctx, base);
	// subf r27,r30,r29
	ctx.r27.u64 = ctx.r29.u64 - ctx.r30.u64;
	// addi r31,r30,24
	ctx.r31.s64 = ctx.r30.s64 + 24;
	// subf r29,r30,r28
	ctx.r29.u64 = ctx.r28.u64 - ctx.r30.u64;
	// li r30,4
	ctx.r30.s64 = 4;
loc_82606A88:
	// add r3,r29,r31
	ctx.r3.u64 = ctx.r29.u64 + ctx.r31.u64;
	// mr r11,r31
	ctx.r11.u64 = ctx.r31.u64;
	// li r9,13
	ctx.r9.s64 = 13;
	// mr r10,r3
	ctx.r10.u64 = ctx.r3.u64;
	// mtctr r9
	ctx.ctr.u64 = ctx.r9.u64;
loc_82606A9C:
	// lwz r9,0(r11)
	ctx.r9.u64 = REX_LOAD_U32(ctx.r11.u32 + 0);
	// addi r11,r11,4
	ctx.r11.s64 = ctx.r11.s64 + 4;
	// stw r9,0(r10)
	REX_STORE_U32(ctx.r10.u32 + 0, ctx.r9.u32);
	// addi r10,r10,4
	ctx.r10.s64 = ctx.r10.s64 + 4;
	// bdnz 0x82606a9c
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_82606A9C;
	// add r5,r27,r31
	ctx.r5.u64 = ctx.r27.u64 + ctx.r31.u64;
	// fmr f1,f31
	ctx.fpscr.DisableFlushMode();
	ctx.f1.f64 = ctx.f31.f64;
	// mr r4,r31
	ctx.r4.u64 = ctx.r31.u64;
	// bl 0x8245e898
	ctx.lr = 0x82606AC0;
	sub_8245E898(ctx, base);
	// addi r30,r30,-1
	ctx.r30.s64 = ctx.r30.s64 + -1;
	// addi r31,r31,52
	ctx.r31.s64 = ctx.r31.s64 + 52;
	// cmplwi cr6,r30,0
	ctx.cr6.Compare<u32>(ctx.r30.u32, 0, ctx.xer);
	// bne cr6,0x82606a88
	if (!ctx.cr6.eq) goto loc_82606A88;
	// lis r11,-31987
	ctx.r11.s64 = -2096300032;
	// lis r10,-32251
	ctx.r10.s64 = -2113601536;
	// addi r25,r11,-28352
	ctx.r25.s64 = ctx.r11.s64 + -28352;
	// lis r11,-32066
	ctx.r11.s64 = -2101477376;
	// li r27,0
	ctx.r27.s64 = 0;
	// addi r26,r11,-31132
	ctx.r26.s64 = ctx.r11.s64 + -31132;
	// lis r11,-32022
	ctx.r11.s64 = -2098593792;
	// lfs f31,-400(r10)
	ctx.fpscr.DisableFlushMode();
	temp.u32 = REX_LOAD_U32(ctx.r10.u32 + -400);
	ctx.f31.f64 = f64(temp.f32);
	// addi r29,r11,20808
	ctx.r29.s64 = ctx.r11.s64 + 20808;
loc_82606AF4:
	// li r30,4
	ctx.r30.s64 = 4;
	// mr r31,r26
	ctx.r31.u64 = ctx.r26.u64;
loc_82606AFC:
	// lhz r11,0(r31)
	ctx.r11.u64 = REX_LOAD_U16(ctx.r31.u32 + 0);
	// cmplwi cr6,r28,0
	ctx.cr6.Compare<u32>(ctx.r28.u32, 0, ctx.xer);
	// rotlwi r10,r11,2
	ctx.r10.u64 = __builtin_rotateleft32(ctx.r11.u32, 2);
	// add r8,r11,r10
	ctx.r8.u64 = ctx.r11.u64 + ctx.r10.u64;
	// rlwinm r11,r8,3,0,28
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r8.u32 | (ctx.r8.u64 << 32), 3) & 0xFFFFFFF8;
	// add r3,r11,r29
	ctx.r3.u64 = ctx.r11.u64 + ctx.r29.u64;
	// bne cr6,0x82606b20
	if (!ctx.cr6.eq) goto loc_82606B20;
	// stw r25,20(r3)
	REX_STORE_U32(ctx.r3.u32 + 20, ctx.r25.u32);
	// b 0x82606b24
	goto loc_82606B24;
loc_82606B20:
	// stw r28,20(r3)
	REX_STORE_U32(ctx.r3.u32 + 20, ctx.r28.u32);
loc_82606B24:
	// mr r5,r27
	ctx.r5.u64 = ctx.r27.u64;
	// fmr f1,f31
	ctx.fpscr.DisableFlushMode();
	ctx.f1.f64 = ctx.f31.f64;
	// bl 0x8254c9c0
	ctx.lr = 0x82606B30;
	sub_8254C9C0(ctx, base);
	// addi r30,r30,-1
	ctx.r30.s64 = ctx.r30.s64 + -1;
	// addi r31,r31,2
	ctx.r31.s64 = ctx.r31.s64 + 2;
	// cmplwi cr6,r30,0
	ctx.cr6.Compare<u32>(ctx.r30.u32, 0, ctx.xer);
	// bne cr6,0x82606afc
	if (!ctx.cr6.eq) goto loc_82606AFC;
	// addi r27,r27,1
	ctx.r27.s64 = ctx.r27.s64 + 1;
	// cmplwi cr6,r27,5
	ctx.cr6.Compare<u32>(ctx.r27.u32, 5, ctx.xer);
	// blt cr6,0x82606af4
	if (ctx.cr6.lt) goto loc_82606AF4;
	// lis r11,-32066
	ctx.r11.s64 = -2101477376;
	// li r30,7
	ctx.r30.s64 = 7;
	// addi r31,r11,-31124
	ctx.r31.s64 = ctx.r11.s64 + -31124;
loc_82606B58:
	// lhz r11,0(r31)
	ctx.r11.u64 = REX_LOAD_U16(ctx.r31.u32 + 0);
	// cmplwi cr6,r28,0
	ctx.cr6.Compare<u32>(ctx.r28.u32, 0, ctx.xer);
	// rotlwi r10,r11,2
	ctx.r10.u64 = __builtin_rotateleft32(ctx.r11.u32, 2);
	// add r7,r11,r10
	ctx.r7.u64 = ctx.r11.u64 + ctx.r10.u64;
	// rlwinm r11,r7,3,0,28
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r7.u32 | (ctx.r7.u64 << 32), 3) & 0xFFFFFFF8;
	// add r3,r11,r29
	ctx.r3.u64 = ctx.r11.u64 + ctx.r29.u64;
	// bne cr6,0x82606b7c
	if (!ctx.cr6.eq) goto loc_82606B7C;
	// stw r25,20(r3)
	REX_STORE_U32(ctx.r3.u32 + 20, ctx.r25.u32);
	// b 0x82606b80
	goto loc_82606B80;
loc_82606B7C:
	// stw r28,20(r3)
	REX_STORE_U32(ctx.r3.u32 + 20, ctx.r28.u32);
loc_82606B80:
	// li r5,0
	ctx.r5.s64 = 0;
	// fmr f1,f31
	ctx.fpscr.DisableFlushMode();
	ctx.f1.f64 = ctx.f31.f64;
	// bl 0x8254c9c0
	ctx.lr = 0x82606B8C;
	sub_8254C9C0(ctx, base);
	// addi r30,r30,-1
	ctx.r30.s64 = ctx.r30.s64 + -1;
	// addi r31,r31,2
	ctx.r31.s64 = ctx.r31.s64 + 2;
	// cmplwi cr6,r30,0
	ctx.cr6.Compare<u32>(ctx.r30.u32, 0, ctx.xer);
	// bne cr6,0x82606b58
	if (!ctx.cr6.eq) goto loc_82606B58;
	// cmplwi cr6,r28,0
	ctx.cr6.Compare<u32>(ctx.r28.u32, 0, ctx.xer);
	// bne cr6,0x82606bac
	if (!ctx.cr6.eq) goto loc_82606BAC;
	// stw r25,300(r29)
	REX_STORE_U32(ctx.r29.u32 + 300, ctx.r25.u32);
	// b 0x82606bb0
	goto loc_82606BB0;
loc_82606BAC:
	// stw r28,300(r29)
	REX_STORE_U32(ctx.r29.u32 + 300, ctx.r28.u32);
loc_82606BB0:
	// li r5,0
	ctx.r5.s64 = 0;
	// fmr f1,f31
	ctx.fpscr.DisableFlushMode();
	ctx.f1.f64 = ctx.f31.f64;
	// addi r3,r29,280
	ctx.r3.s64 = ctx.r29.s64 + 280;
	// bl 0x8254c9c0
	ctx.lr = 0x82606BC0;
	sub_8254C9C0(ctx, base);
loc_82606BC0:
	// addi r1,r1,256
	ctx.r1.s64 = ctx.r1.s64 + 256;
	// li r0,-112
	ctx.r0.s64 = -112;
	// lvx128 v126,r1,r0
	ea = (ctx.r1.u32 + ctx.r0.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v126.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// li r0,-96
	ctx.r0.s64 = -96;
	// lvx128 v127,r1,r0
	ea = (ctx.r1.u32 + ctx.r0.u32) & ~0xF;
	simde_mm_store_si128((simde__m128i*)ctx.v127.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)REX_RAW_ADDR(ea)), simde_mm_load_si128((simde__m128i*)kVectorMaskL)));
	// lfd f31,-80(r1)
	ctx.f31.u64 = REX_STACK_LOAD_U64(ctx.r1.u32 + -80);
	// b 0x82a02e38
	__restgprlr_24(ctx, base);
	return;
}

}  // namespace doa4::stage_tiers_copy
